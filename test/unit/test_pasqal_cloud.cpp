// Copyright (c) 2026 - 2027 Munich Quantum Software Company GmbH
// Copyright (c) 2026 - 2027 Pasqal SAS
// All rights reserved.
//
// Licensed under the Apache License v2.0 with LLVM Exceptions (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
// https://llvm.org/LICENSE.txt
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
// WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
// License for the specific language governing permissions and limitations under
// the License.
//
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include "pasqal-qdmi-device/Cloud.hpp"

#include "gtest/gtest.h"

#include <atomic>
#include <chrono>
#include <httplib.h>
#include <stdexcept>
#include <string>
#include <thread>

TEST(CloudValidation, RejectsCredentialUnsafeEndpoints) {
  for (const auto* url : {
           "http://api.example.com",
           "api.example.com",
           "",
           "file:///tmp/token",
           "https://user:password@example.com",
           "https://@example.com",
           "https://example.com/#fragment",
           "http://localhost.example.com",
           "http://127.0.0.1@example.com",
       }) {
    pasqal::CloudConfig config;
    config.base_url = url;
    EXPECT_THROW(pasqal::CloudClient{config}, std::invalid_argument) << url;
    config.base_url = std::string(pasqal::DEFAULT_BASE_URL);
    config.auth_endpoint = url;
    EXPECT_THROW(pasqal::CloudClient{config}, std::invalid_argument) << url;
  }
}

TEST(CloudValidation, RejectsBearerHeaderInjection) {
  pasqal::CloudConfig config;
  config.token = "token\r\nX-Leak: secret";
  EXPECT_THROW(pasqal::CloudClient{config}, std::invalid_argument);
}

TEST(CloudValidation, RejectsPathInjectionBeforeNetworkAccess) {
  pasqal::CloudConfig config;
  config.base_url = "http://127.0.0.1:1";
  config.token = "opaque";
  pasqal::CloudClient cloud(config);
  EXPECT_THROW(cloud.job("../devices"), std::invalid_argument);
  EXPECT_THROW(cloud.cancel_job("id?redirect=elsewhere"),
               std::invalid_argument);
}

TEST(CloudValidation, RejectsMalformedTokenExpiry) {
  EXPECT_FALSE(pasqal::is_token_usable("h.eyJleHAiOnRydWV9.s", 0));
  EXPECT_FALSE(pasqal::is_token_usable("h.eyJleHAiOiI5OTl4In0.s", 0));
  EXPECT_FALSE(pasqal::is_token_usable("h.eyJleHAiOjEuNX0.s", 0));
}

TEST(Cloud, JobDeadlineBoundsPresignedResultDownload) {
  using std::chrono::seconds;
  httplib::Server server;
  const auto port = server.bind_to_any_port("127.0.0.1");
  ASSERT_GT(port, 0);
  pasqal::CloudConfig config;
  config.base_url = "http://127.0.0.1:" + std::to_string(port);
  config.token = "token";
  config.request_timeout = seconds{5};
  std::atomic_int attempts{0};
  server.Get("/core-fast/api/v1/jobs/job/results_link",
             [&](const auto&, auto& response) {
               if (++attempts == 1) {
                 response.status = 503;
                 return;
               }
               response.set_content(R"({"data":{"results_link":")" +
                                        config.base_url + R"(/counts"}})",
                                    "application/json");
             });
  std::atomic_bool downloading{false};
  server.Get("/counts", [&](const auto&, auto& response) {
    downloading = true;
    std::this_thread::sleep_for(seconds{2});
    response.set_content(R"({"counter":{"0":1}})", "application/json");
  });
  pasqal::CloudClient cloud(config);
  const std::jthread listener([&] { server.listen_after_bind(); });
  server.wait_until_ready();
  EXPECT_THROW(
      cloud.job_counts("job", std::chrono::steady_clock::now() + seconds{1}),
      pasqal::TimeoutError);
  EXPECT_EQ(attempts.load(), 2);
  EXPECT_TRUE(downloading);
  server.stop();
}
