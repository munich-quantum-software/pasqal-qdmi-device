# Python package

[Install `pasqal-qdmi`](installation.md) in the environment where you run your
application. To inspect the installation without opening a session, use
`pasqal-qdmi` or `python -m pasqal.qdmi` with one of these options.

| Option           | Python constant in `pasqal.qdmi` | What you get            |
| ---------------- | -------------------------------- | ----------------------- |
| `--catalog_path` | `PASQAL_QDMI_CATALOG_PATH`       | Device manifest         |
| `--lib_path`     | `PASQAL_QDMI_LIBRARY_PATH`       | Native library          |
| `--include_dir`  | `PASQAL_QDMI_INCLUDE_DIR`        | C and C++ headers       |
| `--cmake_dir`    | `PASQAL_QDMI_CMAKE_DIR`          | CMake package directory |

Use `pasqal-qdmi --version` to check the installed version.

## Open a device

MQT Core discovers the [catalogue](device_catalog.md) automatically. After
[configuring access](authentication.md), use
[`open_device`](authentication.md#device-session-parameters) for direct QDMI
calls or [`QDMIConnection`](usage.md#select-a-device) for Pulser.

Both workflows can [reuse the same session](pulser-api.md#open-a-connection),
regardless of how you opened it.
