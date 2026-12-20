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
[configuring access](authentication.md), open the selected backend with a
30-second request timeout.

```python
from pasqal.qdmi import open_device

device = open_device("pasqal.emu-free", request_timeout_ms=30_000)
```

To build sequences with Pulser, use [`QDMIConnection`](pulser-api.md). Its
`device` attribute exposes the same MQT Core interface.
