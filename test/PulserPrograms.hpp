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

#pragma once

#include <array>

namespace pasqal::test {

inline constexpr auto ONE_ATOM_SEQUENCE = std::to_array(
    R"({"version":"1","device":{},"channels":{},"variables":{},"operations":[],"measurement":"ground-rydberg","register":[{"name":"right","x":0,"y":0}]})");
inline constexpr auto TWO_ATOM_SEQUENCE = std::to_array(
    R"({"version":"1","device":{},"channels":{},"variables":{},"operations":[],"measurement":"ground-rydberg","register":[{"name":"right","x":0,"y":0},{"name":"ancilla-7","x":5,"y":0}]})");

} // namespace pasqal::test
