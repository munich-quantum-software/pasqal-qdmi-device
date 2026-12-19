---
file_format: mystnb
kernelspec:
  name: python3
language_info:
  name: python
---

# Installation

## Python package

Use Python 3.11.5 or later. To follow the [Pulser guide](usage.md), install both
extras.

```console
uv pip install "pasqal-qdmi[mqt-core,pulser]"
```

The base package includes the native library and device catalogue. It has no
Python runtime dependencies.

| Extra      | What it provides                                                     |
| ---------- | -------------------------------------------------------------------- |
| `mqt-core` | MQT Core 4.3 for device discovery, sessions, jobs, and results       |
| `pulser`   | Pulser 1.9.1 or later, including local simulation and the Pasqal SDK |

## Check the installation

List the [catalogue IDs](capabilities.md#device-catalogue) in the same Python
environment where you installed the package. This reads the manifest without
loading the native library or contacting Pasqal Cloud.

```{code-cell} ipython3
from mqt.core.qdmi import builtin_driver

for name in builtin_driver.registered_device_ids():
    if name.startswith("pasqal."):
        print(name)
```

Look for `pasqal.emu-free` in the output. To open it,
[configure your account and project](authentication.md).

## Build a wheel from source

```sh
uv build
uv venv build/consumer
uv pip install --python build/consumer/bin/python dist/pasqal_qdmi-*.whl "mqt-core>=4.3"
```

On Windows, use `build/consumer/Scripts/python.exe`. Run the check above with
the Python interpreter in `build/consumer`.

## Certificate verification

Set `CURL_CA_BUNDLE` to the path of a CA bundle. If it is unset or empty, the
device checks `SSL_CERT_FILE`. If neither variable specifies a bundle, the
device searches for a readable system bundle on Linux. If it finds none, it uses
curl's default trust configuration. Depending on the TLS backend, curl may also
consult a certificate directory or the native trust store.

## Prebuilt C++ device

Download the archive for your operating system and CPU from the [Releases page]
and extract `pasqal-qdmi-device_*.tar.gz`. To configure your project, set
`CMAKE_PREFIX_PATH` to the extracted `pasqal-qdmi-device/` directory.

```cmake
find_package(pasqal-qdmi-device CONFIG REQUIRED)
target_link_libraries(my-application PRIVATE pasqal-qdmi-device)
```

On Windows, add the archive's `bin/` directory to `PATH` before running your
application. Linux archives require glibc 2.28 or newer, and macOS archives
require macOS 13.3 or newer.

## Native CMake installation

A source build needs a C++20 compiler, CMake >=3.28, and OpenSSL >=3.0
development files on Linux. For example:

```sh
# Debian / Ubuntu
sudo apt-get install libssl-dev zlib1g-dev
# Fedora / RHEL 9 or later
sudo dnf install openssl-devel zlib-devel
```

macOS and Windows need only the C++ build tools and CMake; TLS uses the
operating system. Compression libraries are optional. CMake builds pinned CPR
and curl sources, using Apple's curl on macOS, and does not build OpenSSL or
compression libraries. QDMI, JSON and test dependencies are fetched when
installed versions are unavailable.

```sh
cmake -S . -B build/native -DCMAKE_BUILD_TYPE=Release
cmake --build build/native --config Release --parallel 2
ctest --test-dir build/native -C Release --output-on-failure
cmake --install build/native --config Release --prefix "$PWD/build/install"
```

An installed consumer uses
`find_package(pasqal-qdmi-device 1.0 REQUIRED CONFIG)` and links target
`pasqal-qdmi-device`. Set `CMAKE_PREFIX_PATH` to the installed prefix. Headers
include `pasqal_qdmi/device.h` and `pasqal-qdmi-device/constants.h`. The
manifest sits beside the shared library and uses a relative library filename.
Check native installation with `cmake -P test/install.cmake`.

The wheel carries the native library and manifest under `pasqal/qdmi/data/lib`
or `lib64` (`bin` on Windows), with headers and CMake metadata elsewhere under
`pasqal/qdmi/data`. `pasqal.qdmi` exposes their paths; Python applications use
the optional `mqt.core.qdmi` API.

[Releases page]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases
