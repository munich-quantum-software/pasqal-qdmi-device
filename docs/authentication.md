---
file_format: mystnb
kernelspec:
  name: python3
language_info:
  name: python
---

# Authentication and session settings

For the global Pasqal Cloud service, use your account email, password, and the
full UUID of a project you can access. The device keeps access tokens in memory
and refreshes them automatically. For FRESNEL_SA1, see the
[regional access requirements](device_catalog.md#device-catalogue).

## Environment variables

Set these once in your application or development environment:

| Variable            | Value                              |
| ------------------- | ---------------------------------- |
| `PASQAL_EMAIL`      | Pasqal Cloud account email         |
| `PASQAL_PASSWORD`   | Account password                   |
| `PASQAL_PROJECT_ID` | Full UUID of an accessible project |

You can then open a session without repeating credentials:

```{code-cell} ipython3
:tags: [skip-execution]

from pasqal.qdmi import open_device

device = open_device("pasqal.emu-free")
```

Explicit session parameters override nonempty environment variables, which in
turn override the auth file. Empty variables do not override file values. Do not
put passwords in shell history or source files. Tests and documentation use
these same variables; see [service setup](maintenance.md#credentials).

## Device session parameters

Both `QDMIConnection` and `open_device` accept MQT Core 4.3's
[session parameters](https://mqt.readthedocs.io/projects/core/latest/qdmi/driver.html#set-session-parameters).
Use `backend` to override the
[catalogue selection](device_catalog.md#device-catalogue) and `project_id` to
choose another project. Pass the settings as keyword arguments when you open the
session. If you already have a [Pulser connection](usage.md#select-a-device),
use `connection.device` to access the same session directly.

Set `request_timeout_ms` to limit how long a request can take. The default is 60
seconds. For
[metadata and result reads](capabilities.md#submission-and-recovery), this
includes authentication and any retry. An earlier job-wait deadline still
applies. The native `QDMI_DEVICE_SESSION_PARAMETER_REQUESTTIMEOUT` accepts a
positive `uint64_t` in milliseconds.

```{code-cell} ipython3
:tags: [skip-execution]

from pasqal.qdmi import open_device

device = open_device("pasqal.emu-free", request_timeout_ms=30_000)
```

To pass credentials directly, supply `username`, `password`, and `project_id`
from a secret manager or prompt for the password with `getpass.getpass()`. The
native project parameter is `QDMI_DEVICE_SESSION_PARAMETER_PROJECTID`. Use the
full UUID, even if a dashboard shows only a prefix.

Create a new session after changing credentials. To retrieve an earlier batch,
use the same account and project. See
[submission and recovery](capabilities.md#submission-and-recovery) if you lost
the response to a submission.

## Authentication file

For applications using QDMI `AUTHFILE`, the file is a private UTF-8 `key=value`
file. Recognized keys are `username`, `password`, `project_id`, `auth_endpoint`,
`token`, `client_id`, and `client_secret`. `auth_endpoint` and `AUTHURL` require
a complete HTTPS URL. Blank lines and lines beginning with `#` or `;` are
ignored. Surrounding whitespace and quotes are trimmed; no escape syntax is
interpreted. Prefer direct `username`/`password` arguments for passwords whose
surrounding whitespace or quotes are significant.

Store the file at `~/.pasqal/config` to discover it automatically, or choose a
path with `PASQAL_AUTHFILE` or the session's `auth_file` parameter. Keep it
outside the checkout and restrict it to its owner (`chmod 600` on Unix):

```ini
username=YOUR_EMAIL
password=YOUR_PASSWORD
project_id=YOUR_PROJECT_UUID
```

```{code-cell} ipython3
:tags: [skip-execution]

from pathlib import Path

from pasqal.qdmi import open_device

auth_path = Path.home() / ".pasqal" / "config"
device = open_device("pasqal.emu-free", auth_file=auth_path)
```
