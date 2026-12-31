// Copyright (c) 2024 - 2026 QDMI Maintainers
// Copyright (c) 2026 Munich Quantum Software Company GmbH
// Copyright (c) 2026 Pasqal SAS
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

#include "pasqal-qdmi-device/constants.h"
#include "pasqal_qdmi/conformance.hpp"
#include "pasqal_qdmi/device.h"

#include "PulserPrograms.hpp"

#include "gtest/gtest.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <httplib.h>
#include <string>
#include <string_view>
#include <thread>

namespace {

class DeviceMetadataTest : public ::testing::Test {
protected:
  PASQAL_QDMI_Device_Session session = nullptr;

  void SetUp() override {
    ASSERT_EQ(PASQAL_QDMI_device_initialize(), QDMI_SUCCESS);
    ASSERT_EQ(PASQAL_QDMI_device_session_alloc(&session), QDMI_SUCCESS);
  }

  void TearDown() override {
    PASQAL_QDMI_device_session_free(session);
    EXPECT_EQ(PASQAL_QDMI_device_finalize(), QDMI_SUCCESS);
  }
};

class DeviceConformanceTest : public DeviceMetadataTest {
protected:
  void SetUp() override {
    ASSERT_NO_FATAL_FAILURE(DeviceMetadataTest::SetUp());

    const auto route = [this](const char* path, std::string_view body) {
      server_.Get(path, [body](const auto&, auto& response) {
        response.set_content(body.data(), body.size(), "application/json");
      });
    };
    route(
        "/core-fast/api/v1/devices",
        R"({"data":[{"device_type":"EMU_FREE","name":"EMU_FREE","max_atom_num":12,"is_emulator":true,"status":"UP","active":true,"availability":"ACTIVE"}]})");
    route("/core-fast/api/v1/devices/public-specs", R"({"data":[]})");
    route(
        "/core-fast/api/v1/devices/EMU_FREE/queue-size",
        R"({"data":{"device_queues":[{"number_of_jobs":2},{"number_of_jobs":3}]}})");
    server_.set_logger([this](const auto& request, const auto& response) {
      const auto authorization = request.get_header_value("Authorization");
      const auto expected =
          request.path.ends_with("/queue-size") ? "Bearer token" : "";
      if (request.method != "GET" || response.status != 200 ||
          authorization != expected) {
        unexpected_request_ = true;
      }
    });
    const auto port = server_.bind_to_any_port("127.0.0.1");
    ASSERT_GT(port, 0);
    listener_ = std::jthread([this] { server_.listen_after_bind(); });
    server_.wait_until_ready();
    ASSERT_TRUE(server_.is_running());

    const auto set_parameter = [this](QDMI_Device_Session_Parameter parameter,
                                      const std::string& value) {
      return PASQAL_QDMI_device_session_set_parameter(
          session, parameter, value.size() + 1, value.c_str());
    };
    const auto base_url = "http://127.0.0.1:" + std::to_string(port);
    ASSERT_EQ(set_parameter(QDMI_DEVICE_SESSION_PARAMETER_BASEURL, base_url),
              QDMI_SUCCESS);
    ASSERT_EQ(set_parameter(QDMI_DEVICE_SESSION_PARAMETER_AUTHURL,
                            base_url + "/auth"),
              QDMI_SUCCESS);
    for (const auto parameter : {
             QDMI_DEVICE_SESSION_PARAMETER_AUTHFILE,
             QDMI_DEVICE_SESSION_PARAMETER_USERNAME,
             QDMI_DEVICE_SESSION_PARAMETER_PASSWORD,
             QDMI_DEVICE_SESSION_PARAMETER_PROJECTID,
         }) {
      ASSERT_EQ(set_parameter(parameter, ""), QDMI_SUCCESS);
    }
    ASSERT_EQ(set_parameter(QDMI_DEVICE_SESSION_PARAMETER_TOKEN, "token"),
              QDMI_SUCCESS);
    ASSERT_EQ(set_parameter(QDMI_DEVICE_SESSION_PARAMETER_BACKEND, "EMU_FREE"),
              QDMI_SUCCESS);
    constexpr std::uint64_t timeout_ms = 5000;
    ASSERT_EQ(PASQAL_QDMI_device_session_set_parameter(
                  session, QDMI_DEVICE_SESSION_PARAMETER_REQUESTTIMEOUT,
                  sizeof(timeout_ms), &timeout_ms),
              QDMI_SUCCESS);
    ASSERT_EQ(PASQAL_QDMI_device_session_init(session), QDMI_SUCCESS);
  }

  void TearDown() override {
    DeviceMetadataTest::TearDown();
    server_.stop();
    if (listener_.joinable()) {
      listener_.join();
    }
    EXPECT_FALSE(unexpected_request_);
  }

private:
  std::atomic_bool unexpected_request_{false};
  httplib::Server server_;
  std::jthread listener_;
};

TEST_F(DeviceConformanceTest, Conforms) {
  EXPECT_EQ(
      PASQAL_QDMI_device_session_set_parameter(
          session, QDMI_DEVICE_SESSION_PARAMETER_REQUESTTIMEOUT, 0, nullptr),
      QDMI_ERROR_BADSTATE);
  qdmi::conformance::check_device(session, PASQAL_QDMI_PROGRAM_FORMAT_PULSER,
                                  pasqal::test::ONE_ATOM_SEQUENCE,
                                  pasqal::test::TWO_ATOM_SEQUENCE);
  for (const auto property : {
           QDMI_DEVICE_PROPERTY_ID,
           QDMI_DEVICE_PROPERTY_STATUS,
           QDMI_DEVICE_PROPERTY_STATUSSNAPSHOT,
           QDMI_DEVICE_PROPERTY_QUBITSNUM,
           QDMI_DEVICE_PROPERTY_SITES,
           QDMI_DEVICE_PROPERTY_QUEUELENGTH,
           QDMI_DEVICE_PROPERTY_SUPPORTEDPROGRAMFORMATS,
           PASQAL_QDMI_DEVICE_PROPERTY_PULSERSPECS,
           PASQAL_QDMI_DEVICE_PROPERTY_BACKENDMETADATA,
       }) {
    SCOPED_TRACE(property);
    EXPECT_EQ(PASQAL_QDMI_device_session_query_device_property(
                  session, property, 0, nullptr, nullptr),
              QDMI_SUCCESS);
  }
  size_t operations_size = 1;
  ASSERT_EQ(PASQAL_QDMI_device_session_query_device_property(
                session, QDMI_DEVICE_PROPERTY_OPERATIONS, 0, nullptr,
                &operations_size),
            QDMI_SUCCESS);
  EXPECT_EQ(operations_size, 0U);
  EXPECT_EQ(PASQAL_QDMI_device_session_query_device_property(
                session, QDMI_DEVICE_PROPERTY_COUPLINGMAP, 0, nullptr, nullptr),
            QDMI_ERROR_NOTSUPPORTED);
}

TEST_F(DeviceMetadataTest, ProvidesLiveCapacity) {
  ASSERT_EQ(PASQAL_QDMI_device_session_init(session), QDMI_SUCCESS);
  size_t capacity = 0;
  ASSERT_EQ(PASQAL_QDMI_device_session_query_device_property(
                session, QDMI_DEVICE_PROPERTY_QUBITSNUM, sizeof(capacity),
                &capacity, nullptr),
            QDMI_SUCCESS);
  EXPECT_GT(capacity, 0U);
}

} // namespace
