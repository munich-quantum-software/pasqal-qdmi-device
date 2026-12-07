# Copyright (c) 2026 Munich Quantum Software Company GmbH
# Copyright (c) 2026 Pasqal SAS
# All rights reserved.
#
# Licensed under the Apache License v2.0 with LLVM Exceptions (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# https://llvm.org/LICENSE.txt
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
# WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
# License for the specific language governing permissions and limitations under
# the License.
#
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

# ------------------------------------------------------------------------------
# Non-Functional Tests
# ------------------------------------------------------------------------------

generate_device_defs_executable(${QDMI_PREFIX} TARGET ${QDMI_TARGET_NAME})

# ------------------------------------------------------------------------------
# Functional Tests
# ------------------------------------------------------------------------------

set(QDMI_TEST_TARGET_NAME "${QDMI_TARGET_NAME}-test")

# Exercise the public device interface against local and live metadata.
add_executable(${QDMI_TEST_TARGET_NAME} test_pasqal_device.cpp)

target_link_libraries(
  ${QDMI_TEST_TARGET_NAME} PRIVATE GTest::gtest_main httplib::httplib qdmi::qdmi
                                   ${QDMI_TARGET_NAME} qdmi::qdmi_project_warnings)

target_compile_features(${QDMI_TEST_TARGET_NAME} PRIVATE cxx_std_20)

qdmi_add_device_conformance_tests(${QDMI_TEST_TARGET_NAME} ${QDMI_PREFIX})
add_dependencies(${QDMI_TEST_TARGET_NAME} qdmi_test_pasqal_device_defs)

if(WIN32)
  add_custom_command(
    TARGET ${QDMI_TEST_TARGET_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${QDMI_TARGET_NAME}>
            $<TARGET_FILE_DIR:${QDMI_TEST_TARGET_NAME}>)
endif()

gtest_discover_tests(
  ${QDMI_TEST_TARGET_NAME} TEST_FILTER DeviceMetadataTest.ProvidesLiveCapacity
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  PROPERTIES ENVIRONMENT "PASQAL_QDMI_BACKEND=EMU_FREE" LABELS live DISCOVERY_TIMEOUT 60)

if(NOT USE_INSTALLED_PASQAL_QDMI_DEVICE)
  add_executable(${QDMI_TARGET_NAME}-unit-test unit/test_pasqal_cloud.cpp unit/test_pasqal_unit.cpp)
  target_link_libraries(
    ${QDMI_TARGET_NAME}-unit-test PRIVATE GTest::gtest_main pasqal::qdmi_device_internals
                                          qdmi::qdmi_project_warnings)
  target_include_directories(${QDMI_TARGET_NAME}-unit-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_compile_features(${QDMI_TARGET_NAME}-unit-test PRIVATE cxx_std_20)
  gtest_discover_tests(${QDMI_TARGET_NAME}-unit-test DISCOVERY_TIMEOUT 60)

  if(ENABLE_COVERAGE)
    # Exercise cloud requests against the instrumented library and the local HTTP fixture.
    find_program(UVX_EXECUTABLE uvx REQUIRED)
    add_test(
      NAME pasqal-cloud-c-abi
      COMMAND
        ${CMAKE_COMMAND} -E env "PASQAL_QDMI_TEST_LIBRARY=$<TARGET_FILE:${QDMI_TARGET_NAME}>"
        "${UVX_EXECUTABLE}" --from "pytest>=9.1.1" pytest -o addopts=
        "${CMAKE_CURRENT_SOURCE_DIR}/python/test_native.py")
  endif()
endif()

gtest_discover_tests(
  ${QDMI_TEST_TARGET_NAME} TEST_FILTER DeviceConformanceTest.*
  PROPERTIES LABELS qdmi-conformance ENVIRONMENT "no_proxy=127.0.0.1"
  TIMEOUT 600 DISCOVERY_TIMEOUT 60)
