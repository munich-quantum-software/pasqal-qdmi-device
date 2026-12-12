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

"""Aliases for Pasqal-specific QDMI values.

Use the parameter aliases as keyword keys and the property and program format
aliases as MQT Core enum members.
"""

from typing import Final

from mqt.core.qdmi import CustomProperty, ProgramFormat

from .parameters import (
    SESSION_PARAMETER_BACKEND,
    SESSION_PARAMETER_PROJECT_ID,
)

__all__ = [
    "DEVICE_PROPERTY_BACKEND_METADATA",
    "DEVICE_PROPERTY_PULSER_SPECS",
    "PROGRAM_FORMAT_PULSER",
    "SESSION_PARAMETER_BACKEND",
    "SESSION_PARAMETER_PROJECT_ID",
]

#: Pulser device specifications as JSON.
DEVICE_PROPERTY_PULSER_SPECS: Final = CustomProperty.CUSTOM1

#: Selected backend metadata as JSON.
DEVICE_PROPERTY_BACKEND_METADATA: Final = CustomProperty.CUSTOM2

#: Built Pulser sequence in abstract JSON.
PROGRAM_FORMAT_PULSER: Final = ProgramFormat.CUSTOM1
