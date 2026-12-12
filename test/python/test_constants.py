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

"""Check the published aliases against the MQT Core values they name."""

from mqt.core.qdmi import CustomProperty, ProgramFormat

from pasqal.qdmi import constants


def test_custom_aliases() -> None:
    """Keep the original keyword keys and enum members behind the names."""
    assert constants.SESSION_PARAMETER_BACKEND == "custom1"
    assert constants.SESSION_PARAMETER_PROJECT_ID == "custom3"
    assert constants.DEVICE_PROPERTY_PULSER_SPECS is CustomProperty.CUSTOM1
    assert constants.DEVICE_PROPERTY_BACKEND_METADATA is CustomProperty.CUSTOM2
    assert constants.PROGRAM_FORMAT_PULSER is ProgramFormat.CUSTOM1
