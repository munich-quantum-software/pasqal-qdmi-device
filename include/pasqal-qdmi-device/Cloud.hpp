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

// Minimal Pasqal Cloud REST client used by the Pasqal QDMI device.

#pragma once

#include "cpr/connection_pool.h"
#include "cpr/session.h"
#include "nlohmann/json_fwd.hpp"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace cpr {
class Session;
}

namespace pasqal {

/// Default Pasqal Cloud API endpoint.
inline constexpr std::string_view DEFAULT_BASE_URL =
    "https://apis.pasqal.cloud";
/// Default Pasqal Cloud token endpoint.
inline constexpr std::string_view DEFAULT_AUTH_ENDPOINT =
    "https://pasqal.eu.auth0.com/oauth/token";

/// Raised when an HTTP request fails; `status` is 0 for transport errors.
class CloudError : public std::runtime_error {
public:
  CloudError(std::int64_t http_status, const std::string& message)
      : std::runtime_error(message), status(http_status) {}
  std::int64_t status;
};

/// Raised when credentials are missing or rejected.
class AuthError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

/// Raised when a job wait's deadline expires.
class TimeoutError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

/// Raised when the cloud does not provide an optional capability.
class UnsupportedError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

using Deadline = std::optional<std::chrono::steady_clock::time_point>;

enum class ReadRetry : std::uint8_t { Once, None };

/// State of a Pasqal Cloud job.
enum class JobState : std::uint8_t {
  Pending,
  Running,
  Canceling,
  Done,
  Canceled,
  Error,
};

struct CloudJob {
  std::string batch_id;
  JobState state = JobState::Pending;
  std::string_view failure_reason;
  std::optional<std::size_t> runs;
  std::optional<std::string> sequence;
};

struct CloudBatch {
  std::vector<std::string> job_ids;
  std::optional<std::string> sequence;
};

struct CloudConfig {
  std::chrono::milliseconds request_timeout{std::chrono::seconds{60}};
  std::string base_url{DEFAULT_BASE_URL};
  std::string auth_endpoint{DEFAULT_AUTH_ENDPOINT};
  std::string device_type;
  std::string project_id;
  std::optional<std::string> token;
  std::optional<std::string> username;
  std::optional<std::string> password;
  std::optional<std::string> client_id;
  std::optional<std::string> client_secret;
};

/// Return whether an identifier can safely be used in a cloud URL path.
bool is_cloud_id(std::string_view id);

/// Return whether `token` is usable at `now` (Unix seconds): non-empty and not
/// within 10 s of its JWT expiry. Tokens without a JWT expiry are usable.
bool is_token_usable(const std::string& token, std::int64_t now);

/// Serialize calls on one client; independent clients may run in parallel.
class CloudClient {
public:
  explicit CloudClient(CloudConfig config);

  /// The device-spec entries for the configured device, as a JSON array of
  /// {"device_type", "specs"} with the specs in Pulser's abstract
  /// representation: the one device for a QPU, the real devices' public specs
  /// for an emulator.
  std::string device_spec_entries(bool is_emulator);
  /// Look up the selected backend, optionally reading its queue in parallel.
  nlohmann::json device_metadata(std::optional<std::size_t>* queue = nullptr);
  /// Submit one closed native batch and return its ID without follow-up reads.
  std::string submit_batch(const std::vector<std::string_view>& sequences,
                           std::size_t runs);
  CloudBatch batch(const std::string& batch_id,
                   Deadline deadline = std::nullopt,
                   ReadRetry retry = ReadRetry::Once);
  CloudJob job(const std::string& job_id, Deadline deadline = std::nullopt,
               ReadRetry retry = ReadRetry::Once);
  void cancel_batch(const std::string& batch_id);
  std::optional<std::size_t> queue_length();
  void cancel_job(const std::string& job_id);
  /// Measurement counts of the finished job, keyed by bitstring.
  std::map<std::string, std::size_t>
  job_counts(const std::string& job_id, Deadline deadline = std::nullopt,
             ReadRetry retry = ReadRetry::Once);

private:
  void configure(cpr::Session& session, const std::string& url,
                 Deadline deadline = std::nullopt,
                 bool authenticated = true) const;
  std::string get(const std::string& path, bool authenticated = true,
                  Deadline deadline = std::nullopt,
                  ReadRetry retry = ReadRetry::Once);
  std::string get_url(cpr::Session& session, const std::string& url,
                      bool authenticated, Deadline deadline, ReadRetry retry);
  std::string post(const std::string& path, const std::string& body);
  std::string patch(const std::string& path);
  std::string bearer(Deadline deadline = std::nullopt, bool refresh = false);

  CloudConfig config_;
  cpr::ConnectionPool connection_pool_;
  std::optional<cpr::ConnectionPool> public_pool_;
  std::string token_;
  std::optional<std::chrono::steady_clock::time_point> token_expiry_;
};

} // namespace pasqal
