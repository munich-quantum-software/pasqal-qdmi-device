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

With MQT Core 4.3, both Python workflows can
[share the session opened by Pulser](pulser-api.md#open-a-connection). Pasqal
expects a measured pulse sequence. The
[Qiskit, PennyLane, and CUDA-Q adapters](https://mqt.readthedocs.io/projects/core/latest/qdmi/index.html#sdk-adapters)
work with gate circuits and cannot translate them into Pulser sequences.

## Where to start

| I want to…                                   | Start here                                      |
| -------------------------------------------- | ----------------------------------------------- |
| Install the Python package or native library | [Installation](installation.md)                 |
| Set credentials and select a project         | [Configuration](authentication.md)              |
| Choose a backend                             | [Device catalogue](device_catalog.md)           |
| Check supported inputs and results           | [Capabilities and limitations](capabilities.md) |
| Locate the installed files                   | [Python package](python_package.md)             |
| Submit a job and retrieve results            | [Pulser connection API](pulser-api.md)          |
| Diagnose a failure or recover a job          | [Troubleshooting](troubleshooting.md)           |
| Build and test the provider                  | [Development and testing](maintenance.md)       |

<!-- rumdl-disable MD040 -->

```{toctree}
:maxdepth: 1
:caption: User Guide

installation
Configuration <authentication>
Device catalogue <device_catalog>
usage
python_package
Pulser connection API <pulser-api>
capabilities
troubleshooting
```

```{toctree}
:maxdepth: 1
:caption: Developer Guide

dependencies
Development and testing <maintenance>
Contributing <development>
```

```{toctree}
:maxdepth: 1
:caption: API reference

C/C++ API reference <c-cpp-api>
Python API reference <python-api/pasqal/qdmi/index>
```

```{toctree}
:maxdepth: 1
:caption: Project information

CHANGELOG
Report a problem <https://github.com/munich-quantum-software/pasqal-qdmi-device/issues>
```

<!-- rumdl-enable MD040 -->
