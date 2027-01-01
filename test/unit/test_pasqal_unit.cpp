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
#include "pasqal-qdmi-device/Device.hpp"
#include "pasqal-qdmi-device/constants.h"
#include "pasqal_qdmi/constants.h"
#include "pasqal_qdmi/device.h"
#include "pasqal_qdmi/types.h"

#include "PulserPrograms.hpp"

#include "gtest/gtest.h"
#include "nlohmann/json.hpp"
#include "nlohmann/json_fwd.hpp"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using pasqal::test::ONE_ATOM_SEQUENCE;
using pasqal::test::TWO_ATOM_SEQUENCE;

int set_str(PASQAL_QDMI_Device_Session session,
            QDMI_Device_Session_Parameter param, const std::string& value) {
  return PASQAL_QDMI_device_session_set_parameter(
      session, param, value.size() + 1, value.c_str());
}

class Session : public ::testing::Test {
protected:
  PASQAL_QDMI_Device_Session session = nullptr;

  void SetUp() override {
    ASSERT_EQ(PASQAL_QDMI_device_session_alloc(&session), QDMI_SUCCESS);
    ASSERT_NE(session, nullptr);
  }

  void TearDown() override { PASQAL_QDMI_device_session_free(session); }

  void initialize_offline() {
    // Seed private state for tests that do not exercise cloud initialization.
    session->initialized = true;
    session->specs.qubits_num = 4;
  }
};

int set_shots(PASQAL_QDMI_Device_Job job, size_t shots) {
  return PASQAL_QDMI_device_job_set_parameter(
      job, QDMI_DEVICE_JOB_PARAMETER_SHOTSNUM, sizeof(size_t), &shots);
}

int set_programs(PASQAL_QDMI_Device_Job job,
                 const std::vector<std::string>& programs) {
  std::vector<size_t> sizes;
  std::vector<const void*> data;
  for (const auto& program : programs) {
    sizes.push_back(program.size() + 1);
    data.push_back(program.c_str());
  }
  return PASQAL_QDMI_device_job_set_programs(
      job, PASQAL_QDMI_PROGRAM_FORMAT_PULSER, programs.size(), sizes.data(),
      data.data());
}

class ProgramListTest : public Session {
protected:
  PASQAL_QDMI_Device_Job job = nullptr;

  void SetUp() override {
    ASSERT_NO_FATAL_FAILURE(Session::SetUp());
    initialize_offline();
    ASSERT_EQ(PASQAL_QDMI_device_session_create_device_job(session, &job),
              QDMI_SUCCESS);
    ASSERT_NE(job, nullptr);
  }

  void TearDown() override {
    PASQAL_QDMI_device_job_free(job);
    Session::TearDown();
  }

  void expect_source(size_t index, std::span<const char> expected) {
    size_t size = 0;
    ASSERT_EQ(PASQAL_QDMI_device_job_get_program(job, index, 0, nullptr, &size),
              QDMI_SUCCESS);
    ASSERT_EQ(size, expected.size());
    std::string data(size, '?');
    ASSERT_EQ(PASQAL_QDMI_device_job_get_program(job, index, size, data.data(),
                                                 nullptr),
              QDMI_SUCCESS);
    EXPECT_EQ(data, std::string_view(expected.data(), expected.size()));
  }
};

} // namespace

TEST_F(Session, NullValueProbesWithoutClearing) {
  ASSERT_EQ(set_str(session, QDMI_DEVICE_SESSION_PARAMETER_BACKEND, "EMU_FREE"),
            QDMI_SUCCESS);
  const auto probe = [this](QDMI_Device_Session_Parameter param) {
    return PASQAL_QDMI_device_session_set_parameter(session, param, 0, nullptr);
  };
  EXPECT_EQ(probe(QDMI_DEVICE_SESSION_PARAMETER_BACKEND), QDMI_SUCCESS);
  EXPECT_EQ(probe(QDMI_DEVICE_SESSION_PARAMETER_AUTHFILE), QDMI_SUCCESS);
  EXPECT_EQ(probe(QDMI_DEVICE_SESSION_PARAMETER_CHILDDEVICE),
            QDMI_ERROR_NOTSUPPORTED);
  EXPECT_EQ(probe(QDMI_DEVICE_SESSION_PARAMETER_CUSTOM1),
            QDMI_ERROR_NOTSUPPORTED);
  EXPECT_EQ(session->backend_name(), "EMU_FREE");
}

TEST_F(Session, BackendIdentifiersAreValidatedWithoutAnAllowlist) {
  for (const auto* backend : {"emu_tn", "FRESNEL_SA1", "EMU_FUTURE"}) {
    EXPECT_EQ(set_str(session, QDMI_DEVICE_SESSION_PARAMETER_BACKEND, backend),
              QDMI_SUCCESS);
  }
  for (const auto* backend : {"", "../devices", "EMU_FREE?query=1"}) {
    EXPECT_EQ(set_str(session, QDMI_DEVICE_SESSION_PARAMETER_BACKEND, backend),
              QDMI_ERROR_INVALIDARGUMENT);
  }
}

TEST_F(Session, CannotChangeBackendAfterInitialization) {
  initialize_offline();
  EXPECT_EQ(set_str(session, QDMI_DEVICE_SESSION_PARAMETER_BACKEND, "EMU_FREE"),
            QDMI_ERROR_BADSTATE);
}

TEST_F(ProgramListTest, UsesDefaultShotsAndEnforcesTheCloudLimit) {
  size_t shots = 0;
  ASSERT_EQ(PASQAL_QDMI_device_job_query_property(
                job, QDMI_DEVICE_JOB_PROPERTY_SHOTSNUM, sizeof(shots), &shots,
                nullptr),
            QDMI_SUCCESS);
  EXPECT_EQ(shots, 1024U);
  EXPECT_EQ(set_shots(job, 0), QDMI_ERROR_INVALIDARGUMENT);
  EXPECT_EQ(set_shots(job, static_cast<size_t>(INT32_MAX) + 1),
            QDMI_ERROR_INVALIDARGUMENT);
}

TEST_F(ProgramListTest, ExposesCachedReasonsOnlyForFailedPrograms) {
  ASSERT_EQ(
      set_programs(job, {ONE_ATOM_SEQUENCE.data(), TWO_ATOM_SEQUENCE.data()}),
      QDMI_SUCCESS);
  job->programs.at(1).failure_reason = "Execution timed out.";
  size_t size = 0;
  ASSERT_EQ(PASQAL_QDMI_device_job_query_property(
                job, PASQAL_QDMI_DEVICE_JOB_PROPERTY_FAILURE_REASONS, 0,
                nullptr, &size),
            QDMI_SUCCESS);
  std::vector<char> buffer(size);
  ASSERT_EQ(PASQAL_QDMI_device_job_query_property(
                job, PASQAL_QDMI_DEVICE_JOB_PROPERTY_FAILURE_REASONS, size,
                buffer.data(), nullptr),
            QDMI_SUCCESS);
  EXPECT_EQ(nlohmann::json::parse(buffer.data()),
            (nlohmann::json{{"1", "Execution timed out."}}));
}

TEST_F(ProgramListTest, UnsubmittedJobsRejectWaitAndResults) {
  EXPECT_EQ(PASQAL_QDMI_device_job_submit(job), QDMI_ERROR_BADSTATE);
  EXPECT_EQ(PASQAL_QDMI_device_job_wait(job, 0), QDMI_ERROR_INVALIDARGUMENT);
  QDMI_Job_Status status{};
  EXPECT_EQ(PASQAL_QDMI_device_job_get_program_status(job, 0, &status),
            QDMI_ERROR_BADSTATE);
  EXPECT_EQ(PASQAL_QDMI_device_job_set_programs(job, QDMI_PROGRAM_FORMAT_QASM3,
                                                1, nullptr, nullptr),
            QDMI_ERROR_NOTSUPPORTED);
  EXPECT_EQ(PASQAL_QDMI_device_job_set_parameter(
                job, QDMI_DEVICE_JOB_PARAMETER_CUSTOM1, 0, nullptr),
            QDMI_ERROR_NOTSUPPORTED);
  ASSERT_EQ(set_programs(job, {TWO_ATOM_SEQUENCE.data()}), QDMI_SUCCESS);
  EXPECT_EQ(PASQAL_QDMI_device_job_get_results(
                job, 0, QDMI_JOB_RESULT_HIST_KEYS, 0, nullptr, nullptr),
            QDMI_ERROR_BADSTATE);
}

TEST(Cloud, ErrorsMapToQdmiStatus) {
  const auto status_of = [](auto error) {
    try {
      throw std::move(error);
    } catch (...) {
      return pasqal::current_exception_status();
    }
  };
  EXPECT_EQ(status_of(pasqal::CloudError(404, "")), QDMI_ERROR_NOTFOUND);
  EXPECT_EQ(status_of(pasqal::CloudError(401, "")),
            QDMI_ERROR_PERMISSIONDENIED);
  EXPECT_EQ(status_of(pasqal::CloudError(403, "")),
            QDMI_ERROR_PERMISSIONDENIED);
  EXPECT_EQ(status_of(pasqal::CloudError(503, "")), QDMI_ERROR_FATAL);
  EXPECT_EQ(status_of(pasqal::CloudError(0, "connection refused")),
            QDMI_ERROR_FATAL);
  EXPECT_EQ(status_of(pasqal::AuthError("rejected")),
            QDMI_ERROR_PERMISSIONDENIED);
  EXPECT_EQ(status_of(pasqal::TimeoutError("expired")), QDMI_ERROR_TIMEOUT);
}

TEST(Cloud, TokenUsability) {
  EXPECT_FALSE(pasqal::is_token_usable("", 0));
  EXPECT_TRUE(pasqal::is_token_usable("opaque-token", 0));
  EXPECT_FALSE(pasqal::is_token_usable("h.eyJleHAiOjF9.s", 100)); // exp 1
  EXPECT_TRUE(pasqal::is_token_usable("h.eyJleHAiOjk5OTk5OTk5OTl9.s", 100));
  EXPECT_FALSE(pasqal::is_token_usable("h.eyJleHAiOiI5OTk5OTk5OTk5In0.s", 100));
  EXPECT_TRUE(pasqal::is_token_usable("h.eyJleHAiOjExMC41fQ.s", 100));
  EXPECT_FALSE(pasqal::is_token_usable("h.eyJleHAiOjExMC41fQ.s", 101));
  EXPECT_FALSE(pasqal::is_token_usable("h.eyJleHAiOjk5OTk5OTk5OTl9.s",
                                       9999999995));                // grace
  EXPECT_TRUE(pasqal::is_token_usable("h.eyJzdWIiOiJ4In0.s", 100)); // no exp
  EXPECT_FALSE(pasqal::is_token_usable("h.!!!.s", 100));
}

TEST(Cloud, ExpiredDeadlineStopsStatusRequest) {
  pasqal::CloudConfig config;
  config.base_url = "http://127.0.0.1:1";
  config.token = "token";
  pasqal::CloudClient cloud(config);
  EXPECT_THROW(cloud.job("job", std::chrono::steady_clock::now() -
                                    std::chrono::seconds(1)),
               pasqal::TimeoutError);
}

TEST(Cloud, ExpiredDeadlineStopsTokenRefresh) {
  pasqal::CloudConfig config;
  config.auth_endpoint = "http://127.0.0.1:1";
  config.username = "user";
  config.password = "password";
  pasqal::CloudClient cloud(config);
  EXPECT_THROW(cloud.job("job", std::chrono::steady_clock::now() -
                                    std::chrono::seconds(1)),
               pasqal::TimeoutError);
}

TEST_F(ProgramListTest, RejectsInvalidProgramText) {
  const void* data = ONE_ATOM_SEQUENCE.data();
  size_t size = ONE_ATOM_SEQUENCE.size() - 1;
  EXPECT_EQ(PASQAL_QDMI_device_job_set_programs(
                job, PASQAL_QDMI_PROGRAM_FORMAT_PULSER, 1, &size, &data),
            QDMI_ERROR_INVALIDARGUMENT);
  const std::string trailing =
      ONE_ATOM_SEQUENCE.data() + std::string("\0extra", 6);
  data = trailing.c_str();
  size = trailing.size() + 1;
  EXPECT_EQ(PASQAL_QDMI_device_job_set_programs(
                job, PASQAL_QDMI_PROGRAM_FORMAT_PULSER, 1, &size, &data),
            QDMI_ERROR_INVALIDARGUMENT);
}

TEST_F(ProgramListTest, RejectsIncompleteOrUnbuiltPulserEnvelopesAtomically) {
  ASSERT_EQ(set_programs(job, {ONE_ATOM_SEQUENCE.data()}), QDMI_SUCCESS);
  for (const auto& program : {"not JSON", "{}", "[]", "null"}) {
    EXPECT_EQ(set_programs(job, {TWO_ATOM_SEQUENCE.data(), program}),
              QDMI_ERROR_INVALIDARGUMENT);
    expect_source(0, ONE_ATOM_SEQUENCE);
  }
  auto program = nlohmann::json::parse(TWO_ATOM_SEQUENCE.data());
  program.at("measurement") = nullptr;
  EXPECT_EQ(set_programs(job, {program.dump()}), QDMI_ERROR_NOTSUPPORTED);
  program.at("measurement") = "ground-rydberg";
  program.at("variables") = {{"t", {{"type", "int"}, {"value", {4}}}}};
  EXPECT_EQ(set_programs(job, {program.dump()}), QDMI_ERROR_NOTSUPPORTED);
  program.at("variables") = nlohmann::json::object();
  program.at("register").at(1).at("name") = "right";
  EXPECT_EQ(set_programs(job, {program.dump()}), QDMI_ERROR_INVALIDARGUMENT);
  program.at("register").at(1).at("name") = "different";
  program.at("register").at(1).erase("x");
  EXPECT_EQ(set_programs(job, {program.dump()}), QDMI_ERROR_NOTSUPPORTED);
  expect_source(0, ONE_ATOM_SEQUENCE);
}

TEST_F(ProgramListTest, ValidatesResultBuffersAndTerminalJobOperations) {
  ASSERT_EQ(set_programs(job, {TWO_ATOM_SEQUENCE.data()}), QDMI_SUCCESS);
  job->programs.at(0).status = QDMI_JOB_STATUS_DONE;
  job->programs.at(0).results = pasqal::Histogram{.keys = "10", .values = {7}};
  size_t count = 42;
  EXPECT_EQ(
      PASQAL_QDMI_device_job_get_results(job, 0, QDMI_JOB_RESULT_HIST_VALUES,
                                         sizeof(count) - 1, &count, nullptr),
      QDMI_ERROR_INVALIDARGUMENT);
  EXPECT_EQ(count, 42U);
  EXPECT_EQ(PASQAL_QDMI_device_job_get_results(job, 0, QDMI_JOB_RESULT_SHOTS, 0,
                                               nullptr, nullptr),
            QDMI_ERROR_NOTSUPPORTED);
  job->submission_attempted = true;
  job->status = QDMI_JOB_STATUS_DONE;
  EXPECT_EQ(set_programs(job, {ONE_ATOM_SEQUENCE.data()}), QDMI_ERROR_BADSTATE);
  EXPECT_EQ(PASQAL_QDMI_device_job_cancel(job), QDMI_ERROR_INVALIDARGUMENT);
  EXPECT_EQ(PASQAL_QDMI_device_job_wait(job, 0), QDMI_SUCCESS);
  EXPECT_EQ(
      PASQAL_QDMI_device_job_wait(job, std::numeric_limits<size_t>::max()),
      QDMI_SUCCESS);
}

TEST_F(ProgramListTest, CancelsAllUnsubmittedPrograms) {
  ASSERT_EQ(
      set_programs(job, {ONE_ATOM_SEQUENCE.data(), TWO_ATOM_SEQUENCE.data()}),
      QDMI_SUCCESS);
  ASSERT_EQ(PASQAL_QDMI_device_job_cancel(job), QDMI_SUCCESS);
  QDMI_Job_Status status{};
  for (size_t index = 0; index < 2; ++index) {
    ASSERT_EQ(PASQAL_QDMI_device_job_get_program_status(job, index, &status),
              QDMI_SUCCESS);
    EXPECT_EQ(status, QDMI_JOB_STATUS_CANCELED);
  }
  EXPECT_EQ(PASQAL_QDMI_device_job_submit(job), QDMI_ERROR_BADSTATE);
}

TEST(Specs, UsesSelectedBackendCapacityAndAvailability) {
  const auto* const metadata =
      R"({"max_atom_num":12,"status":"UP","active":true,"availability":"ACTIVE","is_emulator":true})";
  const auto specs = pasqal::DeviceSpecs::from_metadata("EMU_FREE", metadata);
  EXPECT_EQ(specs.qubits_num, 12U);
  EXPECT_EQ(specs.status, QDMI_DEVICE_STATUS_IDLE);
  EXPECT_EQ(specs.backend_metadata, metadata);
  for (const auto* capacity : {"0", "-1", "1.5", "true", "null"}) {
    const std::string invalid =
        std::string("{\"max_atom_num\":") + capacity + "}";
    EXPECT_THROW(pasqal::DeviceSpecs::from_metadata("EMU_FREE", invalid),
                 std::exception);
  }
}

TEST(Results, RejectsEmptyAndOverflowingCounters) {
  EXPECT_THROW(pasqal::make_histogram({}, 3, 9), pasqal::CloudError);
  EXPECT_THROW(pasqal::make_histogram(
                   {{"00", std::numeric_limits<size_t>::max()}, {"01", 1}}, 2,
                   std::nullopt),
               pasqal::CloudError);
}

TEST_F(ProgramListTest, RejectsOverCapacityWithoutReplacingTheProgram) {
  ASSERT_EQ(set_programs(job, {ONE_ATOM_SEQUENCE.data()}), QDMI_SUCCESS);
  auto sequence = nlohmann::json::parse(TWO_ATOM_SEQUENCE.data());
  for (size_t i = 2; i < 5; ++i) {
    sequence.at("register")
        .push_back({{"name", std::to_string(i)}, {"x", i * 5}, {"y", 0}});
  }
  EXPECT_EQ(set_programs(job, {sequence.dump()}), QDMI_ERROR_NOTSUPPORTED);
  expect_source(0, ONE_ATOM_SEQUENCE);
}

TEST_F(ProgramListTest, RejectsNullJobOutputsAndForeignOperations) {
  EXPECT_EQ(PASQAL_QDMI_device_job_get_program_status(job, 0, nullptr),
            QDMI_ERROR_INVALIDARGUMENT);
  EXPECT_EQ(PASQAL_QDMI_device_session_query_operation_property(
                session, reinterpret_cast<PASQAL_QDMI_Operation>(job), 0,
                nullptr, 0, nullptr, QDMI_OPERATION_PROPERTY_NAME, 0, nullptr,
                nullptr),
            QDMI_ERROR_INVALIDARGUMENT);
}
