# Pasqal QDMI Device

Use [Pulser](usage.md) to run pulse sequences on Pasqal Cloud emulators and
neutral-atom processors. The Pasqal QDMI Device connects Pasqal Cloud to the
[Quantum Device Management Interface (QDMI)](https://github.com/Munich-Quantum-Software-Stack/QDMI).
Munich Quantum Software Company (MQSC) and Pasqal develop the device together.

## Choose an interface

Start with `pasqal.emu-free`. You can
[list installed devices](installation.md#check-the-installation) offline. To run
a sequence, you need a [Pasqal Cloud account and project](authentication.md),
even on the free emulator. Other emulators and hardware may consume credits.

| Interface                                               | What you can do                                |
| ------------------------------------------------------- | ---------------------------------------------- |
| [Pulser](usage.md)                                      | Build a sequence and run it with `QPUBackend`. |
| [MQT Core](pulser-api.md#submit-directly-with-mqt-core) | Submit a batch of serialized Pulser sequences. |
| [C and C++](installation.md#prebuilt-c-device)          | Use the native QDMI library without Python.    |

Both Python workflows use MQT Core 4.3 to open a session and manage jobs. Pasqal
expects a measured pulse sequence. The
[Qiskit, PennyLane, and CUDA-Q adapters](https://mqt.readthedocs.io/projects/core/latest/qdmi/index.html#sdk-adapters)
work with gate circuits and cannot translate them into Pulser sequences.

## Where to start

| I want to…                                         | Start here                                           |
| -------------------------------------------------- | ---------------------------------------------------- |
| Install the Python package or native library       | [Installation](installation.md)                      |
| Choose an emulator or processor                    | [Device catalogue](capabilities.md#device-catalogue) |
| Set credentials, the project, or a request timeout | [Session configuration](authentication.md)           |
| Check supported program formats and results        | [Capabilities and limits](capabilities.md)           |
| Recover a batch or diagnose an error               | [Troubleshooting](troubleshooting.md)                |
| Build and test the provider                        | [Maintenance](maintenance.md)                        |

```{toctree}
:maxdepth: 1
:caption: User Guide

installation
authentication
usage
capabilities
troubleshooting
```

```{toctree}
:maxdepth: 1
:caption: Developer Guide

development
maintenance
```

```{toctree}
:maxdepth: 1
:caption: API reference

pulser-api
C/C++ API reference <c-cpp-api>
Python API reference <python-api/pasqal/qdmi/index>
```
