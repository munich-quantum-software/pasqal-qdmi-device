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

from mqt.core.qdmi import CustomProperty, CustomSessionParameter
from mqt.core.qdmi import ProgramFormat as QDMIProgramFormat

from pasqal.qdmi import constants


def test_custom_aliases() -> None:
    """Check that the provider aliases are MQT Core enum members."""
    assert constants.SessionParameter.BACKEND is CustomSessionParameter.CUSTOM1
    assert constants.DeviceProperty.PULSER_SPECS is CustomProperty.CUSTOM1
    assert constants.DeviceProperty.BACKEND_METADATA is CustomProperty.CUSTOM2
    assert constants.ProgramFormat.PULSER is QDMIProgramFormat.CUSTOM1
