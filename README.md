![Python](https://img.shields.io/badge/python-3.11%2B-blue?style=flat-square&logo=python)
![OS](https://img.shields.io/badge/os-linux%20%7C%20macos%20%7C%20windows-blue?style=flat-square)
[![License](https://img.shields.io/badge/license-Apache--2.0%20WITH%20LLVM--exception-blue.svg?style=flat-square)](https://github.com/munich-quantum-software/pasqal-qdmi-device/blob/main/LICENSE)
[![CI](https://img.shields.io/github/actions/workflow/status/munich-quantum-software/pasqal-qdmi-device/ci.yml?branch=main&style=flat-square&logo=github&label=ci)](https://github.com/munich-quantum-software/pasqal-qdmi-device/actions/workflows/ci.yml)
[![Documentation](https://img.shields.io/readthedocs/pasqal-qdmi-device?logo=readthedocs&style=flat-square)](https://pasqal-qdmi-device.readthedocs.io/stable/)

# Pasqal QDMI Device

An implementation of the
[Quantum Device Management Interface (QDMI)](https://github.com/Munich-Quantum-Software-Stack/QDMI)
for Pasqal neutral-atom quantum processors and emulators.

The library exposes Pasqal Cloud through the vendor-neutral QDMI C interface. It
submits [Pulser](https://pulser.readthedocs.io/) pulse sequences, queries device
capabilities and queue information, and retrieves measurement results. Python
applications can use the shared
[MQT Core](https://mqt.readthedocs.io/projects/core/latest/qdmi/index.html) QDMI
API.

<!-- rumdl-disable MD033 -->
<p align="center">
  <a href="https://www.pasqal.com/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/munich-quantum-software/pasqal-qdmi-device/refs/heads/main/docs/_static/logo-pasqal-dark.svg">
      <img src="https://raw.githubusercontent.com/munich-quantum-software/pasqal-qdmi-device/refs/heads/main/docs/_static/logo-pasqal-light.svg" width="260" alt="Pasqal">
    </picture>
  </a>
</p>
<p align="center">
  <a href="https://pasqal-qdmi-device.readthedocs.io/stable/">
  <img width="30%" src="https://img.shields.io/badge/documentation-blue?style=for-the-badge&logo=read%20the%20docs" alt="Documentation" />
  </a>
</p>
<!-- rumdl-enable MD033 -->

## Getting started

Install the Python package with Pulser and MQT Core 4.3.

```console
uv pip install "pasqal-qdmi[pulser]"
```

You can list the
[installed devices](https://pasqal-qdmi-device.readthedocs.io/stable/installation.html#check-the-installation)
offline. To run your first sequence,
[configure your Pasqal Cloud account and project](https://pasqal-qdmi-device.readthedocs.io/stable/authentication.html)
and follow the
[Pulser guide](https://pasqal-qdmi-device.readthedocs.io/stable/usage.html). It
submits two programs in one batch to `pasqal.emu-free`, the free cloud emulator.
Other emulators and hardware may consume credits.

Pasqal accepts built, measured Pulser sequences. If you have a gate circuit, you
need to express it as pulses before submitting it. The Qiskit, PennyLane, and
CUDA-Q adapters in MQT Core cannot perform this conversion.

## Where to start

| I want to…                                   | Start here                                                                                         |
| -------------------------------------------- | -------------------------------------------------------------------------------------------------- |
| Install the Python package or native library | [Installation](https://pasqal-qdmi-device.readthedocs.io/stable/installation.html)                 |
| Set credentials and select a project         | [Configuration](https://pasqal-qdmi-device.readthedocs.io/stable/authentication.html)              |
| Choose a backend                             | [Device catalogue](https://pasqal-qdmi-device.readthedocs.io/stable/device_catalog.html)           |
| Build and run a sequence                     | [Pulser](https://pasqal-qdmi-device.readthedocs.io/stable/usage.html)                              |
| Check supported inputs and results           | [Capabilities and limitations](https://pasqal-qdmi-device.readthedocs.io/stable/capabilities.html) |
| Locate the installed files                   | [Python package](https://pasqal-qdmi-device.readthedocs.io/stable/python_package.html)             |
| Submit a job and retrieve results            | [Pulser connection API](https://pasqal-qdmi-device.readthedocs.io/stable/pulser-api.html)          |
| Diagnose a failure or recover a job          | [Troubleshooting](https://pasqal-qdmi-device.readthedocs.io/stable/troubleshooting.html)           |
| Build and test the provider                  | [Development and testing](https://pasqal-qdmi-device.readthedocs.io/stable/maintenance.html)       |

## Contributors and support

The Pasqal QDMI Device is developed by [MQSC](https://mq.sc) and
[Pasqal](https://www.pasqal.com/).

Please use
[GitHub Issues](https://github.com/munich-quantum-software/pasqal-qdmi-device/issues)
for bug reports and feature requests.

## License

The project is licensed under the Apache License 2.0 with LLVM exceptions; see
[LICENSE](https://github.com/munich-quantum-software/pasqal-qdmi-device/blob/main/LICENSE).
