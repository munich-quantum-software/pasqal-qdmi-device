# Copyright (c) 2026 - 2027 Munich Quantum Software Company GmbH
# Copyright (c) 2026 - 2027 Pasqal SAS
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

"""Python wrapper for exposing the Pasqal QDMI device library."""

# ruff: file-ignore[non-empty-init-module]

from __future__ import annotations

import sys
from importlib.metadata import distribution
from pathlib import Path
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from typing import Unpack

    from mqt.core.qdmi import Device
    from mqt.core.typing import QDMISessionParameters

__all__ = [
    "PASQAL_QDMI_CATALOG_PATH",
    "PASQAL_QDMI_CMAKE_DIR",
    "PASQAL_QDMI_DEVICE_ID",
    "PASQAL_QDMI_INCLUDE_DIR",
    "PASQAL_QDMI_LIBRARY_PATH",
    "PASQAL_QDMI_PREFIX",
    "open_device",
]

PASQAL_QDMI_DEVICE_ID = "pasqal.default"
PASQAL_QDMI_PREFIX = "PASQAL"


def __dir__() -> list[str]:
    return __all__


_TARGET = "pasqal-qdmi-device"


def _library_path(data: Path, platform: str) -> Path:
    """Find the device library in the first installed platform directory.

    Returns:
        The native library path, preferring the unversioned name.

    Raises:
        FileNotFoundError: The directory contains no matching library.
    """
    if platform == "win32":
        directory = data / "bin"
        pattern = f"*{_TARGET}.dll"
    else:
        directory = data / "lib"
        if not directory.exists():
            directory = data / "lib64"
        pattern = f"lib{_TARGET}*.dylib" if platform == "darwin" else f"lib{_TARGET}.so*"

    libraries = (path for path in directory.glob(pattern) if path.is_file())
    library = min(libraries, key=lambda path: len(path.name), default=None)
    if library is None:
        msg = f"No QDMI library found in {directory}"
        raise FileNotFoundError(msg)
    return library


_headers = distribution("pasqal-qdmi").locate_file("pasqal/qdmi/data/include/pasqal_qdmi")
PASQAL_QDMI_INCLUDE_DIR = Path(str(_headers)).resolve(strict=True).parent
_DATA = PASQAL_QDMI_INCLUDE_DIR.parent
PASQAL_QDMI_LIBRARY_PATH = _library_path(_DATA, sys.platform)
PASQAL_QDMI_CATALOG_PATH = PASQAL_QDMI_LIBRARY_PATH.with_name(f"{_TARGET}.qdmi.json").resolve(strict=True)
PASQAL_QDMI_CMAKE_DIR = (_DATA / "share" / "cmake").resolve(strict=True)


def open_device(
    device_id: str = PASQAL_QDMI_DEVICE_ID,
    **session: Unpack[QDMISessionParameters],
) -> Device:
    """Open a Pasqal device through MQT Core.

    Args:
        device_id: Installed Pasqal catalogue ID.
        **session: MQT Core session settings, including ``backend`` to select the
            Pasqal Cloud target and ``project_id`` for the project UUID.

    Returns:
        The selected Pasqal device.
    """
    from mqt.core.qdmi import builtin_driver  # ruff: ignore[import-outside-top-level] - MQT Core is optional.

    return builtin_driver.open_device(device_id, **session)
