# Dependencies

## Runtime dependencies

The native device implements QDMI 1.4.1. It uses CPR and curl for HTTP requests
and nlohmann/json for Pulser programs and cloud responses. See
[certificate verification](installation.md#certificate-verification) for TLS
settings.

## Optional Python integrations

The base package requires Python 3.11.5 or later and has no Python runtime
dependencies. The `pulser` extra includes everything you need to use
[`QDMIConnection`](usage.md).

| Extra      | What it provides                                                                  |
| ---------- | --------------------------------------------------------------------------------- |
| `mqt-core` | MQT Core 4.3 for device discovery, sessions, jobs, and results                    |
| `pulser`   | MQT Core and Pulser 1.9.1 or later, including local simulation and the Pasqal SDK |

## Build dependencies

A source build requires C++20 and CMake 3.28 or later. See
[native installation](installation.md#native-cmake-installation) for platform
libraries. The
[CMake configuration](https://github.com/munich-quantum-software/pasqal-qdmi-device/blob/main/cmake/ExternalDependencies.cmake)
and
[package metadata](https://github.com/munich-quantum-software/pasqal-qdmi-device/blob/main/pyproject.toml)
specify the dependency versions. The
[documentation build](maintenance.md#documentation) uses Sphinx and Doxygen.
