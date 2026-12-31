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


_headers = distribution("pasqal-qdmi").locate_file("pasqal/qdmi/data/include/pasqal_qdmi")
PASQAL_QDMI_INCLUDE_DIR = Path(str(_headers)).resolve(strict=True).parent
_DATA = PASQAL_QDMI_INCLUDE_DIR.parent
_TARGET = "pasqal-qdmi-device"

if sys.platform == "win32":
    _lib_dir = _DATA / "bin"
    _pattern = f"*{_TARGET}.dll"
else:
    _lib_dir = _DATA / "lib"
    if not _lib_dir.exists():
        _lib_dir = _DATA / "lib64"
    _pattern = f"lib{_TARGET}*.dylib" if sys.platform == "darwin" else f"lib{_TARGET}.so*"

PASQAL_QDMI_CATALOG_PATH = (_lib_dir / f"{_TARGET}.qdmi.json").resolve(strict=True)

# Prefer the unversioned library when CMake also installs versioned aliases.
_libraries = (path for path in _lib_dir.glob(_pattern) if path.is_file())
_library = min(_libraries, key=lambda path: len(path.name), default=None)
if _library is None:
    msg = f"No QDMI library found in {_lib_dir}"
    raise FileNotFoundError(msg)
PASQAL_QDMI_LIBRARY_PATH = _library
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
