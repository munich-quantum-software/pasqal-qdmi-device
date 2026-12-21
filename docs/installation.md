---
file_format: mystnb
kernelspec:
  name: python3
language_info:
  name: python
---

# Installation

## Python package

Use Python 3.11.5 or later. To run sequences with [Pulser](usage.md), install
the `pulser` extra. It includes MQT Core 4.3.

```console
uv pip install "pasqal-qdmi[pulser]"
```

For direct QDMI access without Pulser, install `pasqal-qdmi[mqt-core]`. To
submit a job, you still need a
[serialized Pulser sequence](pulser-api.md#submit-directly-with-mqt-core).

If you only need the native library, headers, CMake files, and device catalogue,
install `pasqal-qdmi` without extras. See [Dependencies](dependencies.md) for
the complete list of requirements.

## Check the installation

Run `pasqal-qdmi --catalog_path` to locate the installed
[device catalogue](device_catalog.md). This works with the base package.

With MQT Core 4.3 in the same environment, you can also list device IDs without
credentials or network access.

```console
mqt-core compile --qdmi-list-devices
```

If you see `pasqal.emu-free`, the driver found the device definition.
[Configure access](authentication.md) before opening a remote session. If the ID
is missing, see [Troubleshooting](troubleshooting.md).

To list IDs from a custom registry, add `--qdmi-config=registry.json`. Use
[Pulser](usage.md) to submit sequences. MQT Core's `run` command and
`mlir.sample` work with gate circuits.

### Check from Python

List the [catalogue IDs](device_catalog.md#device-catalogue) in the same Python
environment where you installed the package. This reads the manifest without
loading the native library or contacting Pasqal Cloud.

```{code-cell} ipython3
from mqt.core.qdmi import builtin_driver

for name in builtin_driver.registered_device_ids():
    if name.startswith("pasqal."):
        print(name)
```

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

If you installed the Python wheel, pass
`-DCMAKE_PREFIX_PATH="$(pasqal-qdmi --cmake_dir)"` to CMake.

For a standalone installation, download the archive for your operating system
and CPU from the [Releases page] and extract `pasqal-qdmi-device_*.tar.gz`. To
configure your project, set `CMAKE_PREFIX_PATH` to the extracted
`pasqal-qdmi-device/` directory.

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

An installed consumer uses `find_package(pasqal-qdmi-device CONFIG REQUIRED)`
and links target `pasqal-qdmi-device`. Set `CMAKE_PREFIX_PATH` to the installed
prefix. Headers include `pasqal_qdmi/device.h` and
`pasqal-qdmi-device/constants.h`. The manifest sits beside the shared library
and uses a relative library filename. Check native installation with
`cmake -P test/install.cmake`.

The wheel carries the native library and manifest under `pasqal/qdmi/data/lib`
or `lib64` (`bin` on Windows), with headers and CMake metadata elsewhere under
`pasqal/qdmi/data`. `pasqal.qdmi` exposes their paths; Python applications use
the optional `mqt.core.qdmi` API.

## MQT Core integration

To use MQT Core's C++ wrapper,
[build MQT Core from source](https://mqt.readthedocs.io/projects/core/latest/installation.html#integrating-mqt-core-into-your-project)
and install the `Development` component. For an existing executable target
`my_app`, copy the driver, device library, and manifest together.

```cmake
find_package(mqt-core 4.3 CONFIG REQUIRED COMPONENTS Development)
find_package(pasqal-qdmi-device CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE MQT::CoreQDMI)
mqt_copy_qdmi_runtime(my_app pasqal-qdmi-device)
```

To load a device installed elsewhere, set `MQT_CORE_QDMI_CONFIG_FILE` to its
catalogue path. See
[native applications](https://mqt.readthedocs.io/projects/core/latest/qdmi/configuration.html#native-applications)
for driver discovery and runtime files.

[Releases page]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases
