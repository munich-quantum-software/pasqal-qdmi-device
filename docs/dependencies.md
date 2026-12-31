# Dependencies

## Runtime dependencies

The native device uses the
[QDMI revision with device status snapshots](https://github.com/Munich-Quantum-Software-Stack/QDMI/pull/644).
It uses CPR and curl for HTTP requests and nlohmann/json for Pulser programs and
cloud responses. See
[certificate verification](installation.md#certificate-verification) for TLS
settings.

## Optional Python integrations

The base package requires Python 3.11.5 or later and has no Python runtime
dependencies. Install the `pulser` extra to use [`QDMIConnection`](usage.md).

| Extra      | Dependencies                         | Purpose                                                  |
| ---------- | ------------------------------------ | -------------------------------------------------------- |
| `mqt-core` | [MQT Core] 4.3                       | Open devices and submit QDMI jobs directly               |
| `pulser`   | [MQT Core] and Pulser 1.9.1 or later | Simulate locally or submit sequences with the Pasqal SDK |

## Build dependencies

A source build requires C++20 and CMake 3.28 or later. See
[native installation](installation.md#native-cmake-installation) for platform
libraries. The
[CMake configuration](https://github.com/munich-quantum-software/pasqal-qdmi-device/blob/main/cmake/ExternalDependencies.cmake)
and
[package metadata](https://github.com/munich-quantum-software/pasqal-qdmi-device/blob/main/pyproject.toml)
specify the dependency versions. The
[documentation build](maintenance.md#documentation) uses Sphinx and Doxygen.

[MQT Core]: https://mqt.readthedocs.io/projects/core/latest/qdmi/index.html
