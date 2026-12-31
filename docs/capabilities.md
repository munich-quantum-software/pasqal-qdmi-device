# Capabilities and limitations

Use the [Pulser guide](usage.md) to submit a measured sequence or the
[connection API](pulser-api.md) to work with batches. End-to-end tests cover
EMU_FREE. Hardware execution has not been validated.

## Device catalogue

[Choose a backend](device_catalog.md) and check its region before opening a
session.

## QDMI capabilities

| QDMI capability | Behavior                                                                                                                                                                                 |
| --------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Discovery       | List [installed IDs](installation.md#check-the-installation) offline. `pasqal.default` selects EMU_FREE unless configured otherwise.                                                     |
| Authentication  | Set [session credentials](authentication.md) directly or use a file. The device keeps access tokens in memory.                                                                           |
| Metadata        | Query capacity and status for the selected backend. A separate property provides Pulser device specifications.                                                                           |
| Sites           | Site indices run from zero to capacity minus one. `INDEX` follows register order and `ISZONE` is false. The register supplies atom labels and positions.                                 |
| Operations      | The list is empty. Pulser channels control pulses and do not describe gates.                                                                                                             |
| Program format  | Submit built, measured Pulser abstract JSON. Bind all variables first. The device cannot execute OpenQASM or QIR.                                                                        |
| Batching        | Each submission creates one closed batch. Programs share a shot count. Query status and results by input index.                                                                          |
| Queue           | Queue length counts waiting jobs. Queue position returns `QDMI_ERROR_NOTSUPPORTED` because a batch position does not tell you how many jobs are ahead of yours.                          |
| Results         | Counts sum to the requested runs. Check [atom ordering](usage.md#interpret-atom-ordering) before comparing keys. Individual shots, statevectors, and probability arrays are unavailable. |
| Job retrieval   | Retrieve a batch by ID in a new session or use a cloud job ID to retrieve a single program.                                                                                              |
| Cancellation    | Check the status after a [cancellation request](#submission-and-recovery). Completed jobs retain their results.                                                                          |

## Device status and queue length

`device.status()` refreshes the selected backend's availability. Capacity, site
handles and the raw backend metadata describe the device when the session
opened. Use `device.queue_length()` if you only need the number of waiting jobs.

With
[MQT Core's status snapshot API](https://github.com/munich-quantum-toolkit/core/pull/4226),
you can request both observations together.

```python
snapshot = device.status_snapshot()
print(snapshot.status, snapshot.queue_length)
```

`QDMI_DEVICE_PROPERTY_STATUSSNAPSHOT` requests the public device list and the
authenticated queue size in parallel. If the device is absent from the public
list, the client then checks the account's device list. The readings can reflect
different instants. An unavailable observation is `None`. A queue length of zero
means no jobs are waiting. Authentication failures raise an error.

## Interpret the results

For three atoms, a shot with only the first atom excited reads `100` in Pulser
and `001` in MQT Core. The [Pulser connection](usage.md#interpret-atom-ordering)
handles this conversion. Keep the leading zeros when comparing counts.

See
[Run and recover a job](https://mqt.readthedocs.io/projects/core/latest/qdmi/driver.html#run-and-recover-a-job)
for the shared MQT Core workflow and
[submission and recovery](#submission-and-recovery) for Pasqal's retry rules.

## Custom field contract

| Field                               | Type and meaning                                                                                                          | Lifetime/units                                                                                                                                                                      |
| ----------------------------------- | ------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Device `CUSTOM1` / `PULSERSPECS`    | NUL-terminated UTF-8 JSON array with full Pulser device specifications                                                    | Immutable session snapshot; retain the source schema's units (e.g. duration ns, positions µm, angular frequency rad/µs), without converting them into unrelated standard properties |
| Device `CUSTOM2` / backend metadata | NUL-terminated UTF-8 JSON selected `/devices` entry: capacity, status, emulator/billing flags and other provider metadata | Immutable session snapshot; counts are dimensionless; no calibration lifetime is implied                                                                                            |
| Program format `CUSTOM1` / `PULSER` | UTF-8 JSON from a built `Sequence.to_abstract_repr()`                                                                     | Copied into job; units and measurement basis follow Pulser serialization                                                                                                            |

The job property `JobProperty.FAILURE_REASONS` (`CUSTOM1`) returns a
NUL-terminated JSON object. It maps failed program indices to fixed messages
from the latest status read. Pulser includes the diagnostic in the cause of its
result error. Inspect the job in the Pasqal Cloud portal for provider details.

The generated public headers plus `pasqal-qdmi-device/constants.h` define
symbolic aliases. Standard buffer sizing applies: first query required bytes,
then provide at least that much storage; string byte counts include the
terminating NUL. Result buffers are caller-owned. Site handles belong to their
initialized session and remain valid until it is freed. Keep a C session alive
until its jobs are freed; MQT Core owns these relationships through its
bindings. Calls on one session and all of its jobs must be serialized. Separate
sessions may run in parallel.

## Submission and recovery

The cloud API does not document an idempotency key for batch creation. The
provider never automatically repeats a POST after a lost response. If the
response is lost before a batch ID is known, Pasqal may already have accepted
the batch. Check your project's jobs in Pasqal Cloud or contact support before
trying again. MQT Core raises on failed submission and does not return the
failed job object.

Once a batch ID is known, later metadata failures do not require resubmission.
Retain that ID and retry safe reads or retrieve from a fresh session. You cannot
submit the same QDMI job twice. The Pulser connection includes an accepted batch
ID in the exception note if waiting fails.

Standalone metadata and result reads retry once after a transient connection
failure or HTTP 502, 503 or 504. The configured request timeout (60 seconds by
default) covers authentication, the retry delay and both attempts. An earlier
caller deadline still applies. The wait loop handles its own retries. A
server-supplied `Retry-After` header leaves the next attempt to the caller.

After requesting cancellation, the device checks the job status once. Confirmed
cancellation returns `QDMI_SUCCESS`. If confirmation is pending, the device
returns `QDMI_ERROR_FATAL` and MQT Core raises an exception. Poll the status to
see whether cancellation succeeded. A completed or failed job returns
`QDMI_ERROR_INVALIDARGUMENT` on cancellation. Completed results remain
available.
