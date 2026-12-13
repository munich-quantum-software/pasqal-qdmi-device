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

"""Names for Pasqal-specific slots that can be passed directly to MQT Core."""

from typing import Final

from mqt.core.qdmi import CustomProperty, CustomSessionParameter
from mqt.core.qdmi import ProgramFormat as QDMIProgramFormat

__all__ = ["DeviceProperty", "ProgramFormat", "SessionParameter"]


class SessionParameter:
    """Pasqal-specific QDMI session parameters."""

    #: Pasqal backend identifier for the session.
    BACKEND: Final = CustomSessionParameter.CUSTOM1


class DeviceProperty:
    """Pasqal-specific QDMI device properties."""

    #: Pulser device specifications as JSON.
    PULSER_SPECS: Final = CustomProperty.CUSTOM1

    #: Selected backend metadata as JSON.
    BACKEND_METADATA: Final = CustomProperty.CUSTOM2


class ProgramFormat:
    """Pasqal-specific QDMI program formats."""

    #: Built Pulser sequence in abstract JSON.
    PULSER: Final = QDMIProgramFormat.CUSTOM1
