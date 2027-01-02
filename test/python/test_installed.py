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

"""Exercise a wheel-installed provider through MQT Core and the official SDK."""

from __future__ import annotations

import ctypes
import importlib.metadata
import json
import runpy
import subprocess
import sys
import sysconfig
from pathlib import Path
from typing import TYPE_CHECKING

import numpy as np
import pytest
from cloud import PROGRAMS, Cloud
from pasqal_cloud.backends import RemoteMPSBackend
from pulser import Pulse, QPUBackend, Sequence
from pulser.backend import EmulationConfig
from pulser.backend.default_observables import Occupation
from pulser.backend.remote import BatchStatus, RemoteResults, RemoteResultsError
from pulser.devices import DigitalAnalogDevice
from pulser.register import RegisterLayout
from pulser.register.mappable_reg import MappableRegister
from pulser_simulation import QutipBackendV2

from pasqal import qdmi
from pasqal.qdmi import (
    _library_path,  # ruff: ignore[import-private-name] Test foreign wheel layouts.
    open_device,
)
from pasqal.qdmi.constants import DeviceProperty, ProgramFormat
from pasqal.qdmi.pulser import QDMIConnection

if TYPE_CHECKING:
    from mqt.core.typing import QDMISessionParameters
    from pulser.backend.remote import JobParams


def test_base_package_without_optional_dependencies() -> None:
    """Expose the provider helpers without loading MQT Core or an SDK."""
    script = """
import sys
for name in ("mqt", "pulser", "pasqal_cloud"):
    sys.modules[name] = None
from pasqal.qdmi import open_device
assert callable(open_device)
"""
    subprocess.run([sys.executable, "-I", "-c", script], check=True)  # ruff: ignore[subprocess-without-shell-equals-true] - fixed interpreter and source


def test_catalogue_discovery_is_offline_and_from_installed_wheel(tmp_path: Path) -> None:
    """Discover every catalogue entry without importing the provider module."""
    code = """
import sys
from mqt.core.qdmi import builtin_driver
assert 'pasqal.qdmi' not in sys.modules
expected = {
    'pasqal.default', 'pasqal.emu-free', 'pasqal.emu-fresnel', 'pasqal.emu-mps',
    'pasqal.emu-sv', 'pasqal.emu-tn', 'pasqal.fresnel', 'pasqal.fresnel-can1',
    'pasqal.fresnel-sa1',
}
assert expected <= set(builtin_driver.registered_device_ids())
assert 'pasqal.qdmi' not in sys.modules
from pasqal.qdmi import PASQAL_QDMI_CATALOG_PATH, PASQAL_QDMI_DEVICE_ID, PASQAL_QDMI_LIBRARY_PATH
assert PASQAL_QDMI_DEVICE_ID == "pasqal.default"
assert PASQAL_QDMI_DEVICE_ID in expected
assert PASQAL_QDMI_CATALOG_PATH.is_file()
assert PASQAL_QDMI_LIBRARY_PATH.is_file()
assert 'site-packages' in str(PASQAL_QDMI_LIBRARY_PATH)
"""
    subprocess.run([sys.executable, "-I", "-c", code], cwd=tmp_path, check=True)  # ruff: ignore[subprocess-without-shell-equals-true] - fixed interpreter and source


def test_windows_library(tmp_path: Path) -> None:
    """Ignore adjacent catalogue and symbol files when locating the DLL."""
    directory = tmp_path / "bin"
    directory.mkdir()
    (directory / "pasqal-qdmi-device.qdmi.json").touch()
    (directory / "pasqal-qdmi-device.pdb").touch()
    with pytest.raises(FileNotFoundError):
        _library_path(tmp_path, "win32")
    dll = directory / "pasqal-qdmi-device.dll"
    dll.touch()
    assert _library_path(tmp_path, "win32") == dll


def test_lib64_fallback(tmp_path: Path) -> None:
    """Use lib64 only when lib is absent."""
    library = tmp_path / "lib64" / "libpasqal-qdmi-device.so"
    library.parent.mkdir()
    library.touch()
    assert _library_path(tmp_path, "linux") == library
    (tmp_path / "lib").mkdir()
    with pytest.raises(FileNotFoundError):
        _library_path(tmp_path, "linux")


def test_versioned_libraries(tmp_path: Path) -> None:
    """Prefer the unversioned name over the versioned macOS library."""
    library = tmp_path / "lib" / "libpasqal-qdmi-device.dylib"
    library.parent.mkdir()
    versioned = library.with_name("libpasqal-qdmi-device.1.dylib")
    versioned.touch()
    assert _library_path(tmp_path, "darwin") == versioned
    library.touch()
    assert _library_path(tmp_path, "darwin") == library


def test_installed_artifacts() -> None:
    """Verify the headers, CMake config and native entry point exported by the package."""
    assert (qdmi.PASQAL_QDMI_INCLUDE_DIR / "pasqal_qdmi" / "device.h").is_file()
    package = qdmi.PASQAL_QDMI_CMAKE_DIR / "pasqal-qdmi-device"
    assert (package / "pasqal-qdmi-device-config.cmake").is_file()
    library = ctypes.CDLL(str(qdmi.PASQAL_QDMI_LIBRARY_PATH))
    assert callable(library.PASQAL_QDMI_device_initialize)


@pytest.mark.parametrize(
    ("option", "expected"),
    [
        ("--catalog_path", qdmi.PASQAL_QDMI_CATALOG_PATH),
        ("--lib_path", qdmi.PASQAL_QDMI_LIBRARY_PATH),
        ("--include_dir", qdmi.PASQAL_QDMI_INCLUDE_DIR),
        ("--cmake_dir", qdmi.PASQAL_QDMI_CMAKE_DIR),
    ],
)
def test_installed_paths(
    option: str, expected: Path, monkeypatch: pytest.MonkeyPatch, capsys: pytest.CaptureFixture[str]
) -> None:
    """The module CLI reports the same installed paths as the Python package."""
    monkeypatch.setattr(sys, "argv", ["pasqal-qdmi", option])
    runpy.run_module("pasqal.qdmi", run_name="__main__")
    assert capsys.readouterr().out.strip() == str(expected)


def test_cli_help(monkeypatch: pytest.MonkeyPatch, capsys: pytest.CaptureFixture[str]) -> None:
    """Show the available options when called without arguments."""
    monkeypatch.setattr(sys, "argv", ["pasqal-qdmi"])
    runpy.run_module("pasqal.qdmi", run_name="__main__")
    assert "--catalog_path" in capsys.readouterr().out


def test_cli_exclusive_paths(monkeypatch: pytest.MonkeyPatch) -> None:
    """Reject requests for more than one path."""
    monkeypatch.setattr(sys, "argv", ["pasqal-qdmi", "--include_dir", "--lib_path"])
    with pytest.raises(SystemExit) as exc:
        runpy.run_module("pasqal.qdmi", run_name="__main__")
    assert exc.value.code == 2


def test_installed_cli_entry_points() -> None:
    """Both installed launchers report the package version."""
    executable = Path(sysconfig.get_path("scripts")) / ("pasqal-qdmi.exe" if sys.platform == "win32" else "pasqal-qdmi")
    for command in ([sys.executable, "-m", "pasqal.qdmi"], [str(executable)]):
        result = subprocess.run(  # ruff: ignore[subprocess-without-shell-equals-true] - fixed installed launchers
            [*command, "--version"], check=True, capture_output=True, text=True, timeout=10
        )
        assert result.stdout.strip() == importlib.metadata.version("pasqal-qdmi")


def test_core_submit_error_does_not_retry(cloud: Cloud) -> None:
    """A lost submission response must not create a second remote batch."""
    device = open_device(
        base_url=cloud.base,
        token="token",  # ruff: ignore[hardcoded-password-argument] - local fixture credential
        project_id="project",
    )
    cloud.drop_submission = True
    with pytest.raises(RuntimeError):
        device.submit_job(PROGRAMS, ProgramFormat.PULSER, num_shots=9)
    assert len(cloud.submissions) == 1


def test_independent_pulser_oracle() -> None:
    """Verify fixture atom order independently with Pulser simulation."""
    for source, expected in zip(PROGRAMS, ([1, 0, 0], [0, 0, 1]), strict=True):
        sequence = Sequence.from_abstract_repr(source)
        assert list(sequence.register.qubit_ids) == ["z", "a", "m"]
        result = QutipBackendV2(sequence, config=EmulationConfig(observables=[Occupation()])).run()
        np.testing.assert_allclose(result.get_result("occupation", 1.0), expected, atol=1e-5)


def test_pulser_connection_round_trip(cloud: Cloud) -> None:
    """Query atom slots, build mapped programs and retrieve ordered Pulser results."""
    cloud.device["max_atom_num"] = 6
    cloud.device["device_type"] = "EMU_TN"
    cloud.specs = [{"device_type": "FRESNEL", "specs": DigitalAnalogDevice.to_abstract_repr()}]
    session: QDMISessionParameters = {
        "backend": "emu_tn",
        "base_url": cloud.base,
        "token": "token",
        "project_id": "project",
    }
    device = open_device("pasqal.emu-free", **session)
    assert ("GET", "/core-fast/api/v1/devices?device_type=EMU_TN", None) in cloud.requests
    requests = list(cloud.requests)
    connection = QDMIConnection(device=device)
    assert connection.device is device
    assert QDMIConnection(device.id, device=device, request_timeout_ms=None).device is device
    with pytest.raises(ValueError, match="different ID"):
        QDMIConnection("pasqal.emu-tn", device=device)
    with pytest.raises(ValueError, match="session settings"):
        QDMIConnection(device=device, request_timeout_ms=30_000)
    assert cloud.requests == requests
    metadata = device.query_custom_property(DeviceProperty.BACKEND_METADATA, str)
    assert metadata is not None
    assert json.loads(metadata)["device_type"] == cloud.device["device_type"]
    assert device.supported_program_formats() == [ProgramFormat.PULSER]
    assert len(device.sites()) == device.qubits_num() == 6
    assert [site.index() for site in device.regular_sites()] == list(range(6))
    assert device.sites()[0].x_coordinate() is None
    assert device.operations() == []
    layout = RegisterLayout([(x, 0) for x in range(-20, 40, 10)])
    sequence = Sequence(MappableRegister(layout, "z", "a", "m"), connection.fetch_available_devices()["FRESNEL"])
    sequence.declare_channel("local", "rydberg_local", initial_target="z")
    duration = sequence.declare_variable("duration", dtype=int)
    sequence.add(Pulse.ConstantPulse(duration, 1.0, 0, 0), "local")
    params: list[JobParams] = [
        {"runs": 9, "variables": {"duration": duration, "qubits": {"z": 0, "a": 2, "m": 5}}}
        for duration in (1000, 2000)
    ]
    results = QPUBackend(sequence, connection).run(params, wait=True)
    for submitted, param in zip(cloud.programs, params, strict=True):
        built = sequence.build(**param["variables"])
        built.measure("ground-rydberg")
        assert json.loads(submitted) == json.loads(built.to_abstract_repr())
    assert cloud.submissions[0]["project_id"] == "project"
    assert cloud.submissions[0]["jobs"] == [{"sequence": source, "runs": 9} for source in cloud.programs]
    fresh = RemoteResults(results.batch_id, QDMIConnection(**session))
    assert fresh.job_ids == ["pasqal-batch:batch-1#0", "pasqal-batch:batch-1#1"]
    assert fresh.get_batch_status() is BatchStatus.DONE
    assert [r.atom_order for r in fresh.results] == [("z", "a", "m")] * 2
    assert [r.total_duration for r in fresh.results] == [1000, 2000]
    assert [r.final_bitstrings for r in fresh.results] == list(cloud.counters.values())


def test_pulser_connection_rejects_unsupported_submissions(cloud: Cloud) -> None:
    """Reject emulator overrides and empty jobs before creating a batch."""
    connection = QDMIConnection(base_url=cloud.base, token="token", project_id="project")  # ruff: ignore[hardcoded-password-argument] - fixture
    sequence = Sequence.from_abstract_repr(PROGRAMS[0])
    with pytest.raises(NotImplementedError, match="Unsupported Pulser submission arguments"):
        RemoteMPSBackend(sequence, connection).run([{"runs": 9}])
    with pytest.raises(ValueError, match="job parameter"):
        connection.submit(sequence, job_params=[])
    assert cloud.submissions == []


def test_pulser_wait_failure_preserves_batch_id(cloud: Cloud) -> None:
    """Recover an accepted batch after waiting fails without submitting again."""
    session: QDMISessionParameters = {"base_url": cloud.base, "token": "token", "project_id": "project"}
    cloud.errors["/core-fast/api/v2/jobs/job-z"] = 404
    with pytest.raises(RuntimeError) as error:
        QDMIConnection(**session).submit(
            Sequence.from_abstract_repr(PROGRAMS[0]), wait=True, job_params=[{"runs": 9}] * 2
        )
    assert "pasqal-batch:batch-1" in " ".join(error.value.__notes__)
    cloud.errors.clear()
    recovered = RemoteResults("pasqal-batch:batch-1", QDMIConnection(**session))
    assert recovered.results[0].final_bitstrings == cloud.counters["job-z"]
    assert len(cloud.submissions) == 1


@pytest.mark.parametrize(
    ("error", "reason"),
    [
        ("MemoryError: private detail", "ran out of memory"),
        ("TimeoutError: private detail", "timed out"),
        ("MemoryErrors: private detail", "Pasqal Cloud portal"),
    ],
)
def test_pulser_failed_job_diagnostic(cloud: Cloud, error: str, reason: str) -> None:
    """Report only safe categories from the failed program's cached metadata."""
    connection = QDMIConnection(base_url=cloud.base, token="token", project_id="project")  # ruff: ignore[hardcoded-password-argument] - fixture
    cloud.statuses["job-a"] = "ERROR"
    cloud.job_errors["job-a"] = [None, error]
    results = connection.submit(Sequence.from_abstract_repr(PROGRAMS[0]), job_params=[{"runs": 9}] * 2)
    selected = RemoteResults(results.batch_id, connection, [results.job_ids[1]])
    with pytest.raises(RemoteResultsError, match="Results are not available") as raised:
        _ = selected.results
    message = str(raised.value.__cause__)
    assert reason in message
    assert "private detail" not in message
    assert sum(path.endswith("/jobs/job-a") for _, path, _ in cloud.requests) == 1
    assert not any(path.endswith("/jobs/job-z") for _, path, _ in cloud.requests)


def test_pulser_selected_result_ignores_unrelated_read_failure(cloud: Cloud) -> None:
    """Read a completed program while another program's status is unavailable."""
    connection = QDMIConnection(base_url=cloud.base, token="token", project_id="project")  # ruff: ignore[hardcoded-password-argument] - fixture
    cloud.statuses = dict.fromkeys(cloud.job_ids, "RUNNING")
    results = connection.submit(Sequence.from_abstract_repr(PROGRAMS[0]), job_params=[{"runs": 9}] * 2)
    cloud.statuses["job-z"] = "DONE"
    cloud.errors["/core-fast/api/v2/jobs/job-a"] = 503
    selected = RemoteResults(results.batch_id, connection, [results.job_ids[0]])
    assert selected.results[0].final_bitstrings == cloud.counters["job-z"]
    assert not any(path.endswith("/jobs/job-a") for _, path, _ in cloud.requests)
