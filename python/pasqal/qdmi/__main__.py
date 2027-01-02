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

"""Print package information without initializing a device."""

from __future__ import annotations

import argparse
import sys
from importlib.metadata import version

from . import (
    PASQAL_QDMI_CATALOG_PATH,
    PASQAL_QDMI_CMAKE_DIR,
    PASQAL_QDMI_INCLUDE_DIR,
    PASQAL_QDMI_LIBRARY_PATH,
)


def main() -> None:
    """Print the selected installed path or package version."""
    parser = argparse.ArgumentParser(prog="pasqal-qdmi", description=__doc__)
    options = parser.add_mutually_exclusive_group()
    options.add_argument("--version", action="version", version=version("pasqal-qdmi"))
    for option, path, resource in (
        ("--include_dir", PASQAL_QDMI_INCLUDE_DIR, "C and C++ headers"),
        ("--cmake_dir", PASQAL_QDMI_CMAKE_DIR, "CMake package directory"),
        ("--lib_path", PASQAL_QDMI_LIBRARY_PATH, "native device library"),
        ("--catalog_path", PASQAL_QDMI_CATALOG_PATH, "device catalogue"),
    ):
        options.add_argument(option, dest="path", action="store_const", const=path, help=resource)
    args = parser.parse_args()
    if args.path is None:
        parser.print_help()
    else:
        sys.stdout.write(f"{args.path}\n")


if __name__ == "__main__":
    main()
