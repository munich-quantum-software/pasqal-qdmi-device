# Capabilities and limits

Use the [Pulser guide](usage.md) to submit a measured sequence or the
[connection API](pulser-api.md) to work with batches. The native library
implements QDMI 1.4.1. End-to-end tests cover EMU_FREE. Hardware execution has
not been validated.

## Device catalogue

Choose an ID from the installed catalogue. It follows the
[official cloud offering](https://docs.pasqal.com/qpu-emulators/) and the public
device API. A listed system may be unavailable to your account.

| Installed ID                        | Cloud backend                 | Region                     |
| ----------------------------------- | ----------------------------- | -------------------------- |
| `pasqal.default`, `pasqal.emu-free` | EMU_FREE                      | Global                     |
| `pasqal.emu-fresnel`                | EMU_FRESNEL                   | Global                     |
| `pasqal.emu-mps`                    | EMU_MPS                       | Global                     |
| `pasqal.emu-sv`                     | EMU_SV                        | Global                     |
| `pasqal.emu-tn`                     | EMU_TN (deprecated by Pasqal) | Global                     |
| `pasqal.fresnel`                    | FRESNEL                       | Global                     |
| `pasqal.fresnel-can1`               | FRESNEL_CAN1                  | Global; hardware in Canada |
| `pasqal.fresnel-sa1`                | FRESNEL_SA1                   | Saudi Arabia               |

Pass `backend` to `pasqal.qdmi.open_device` or `QDMIConnection` to override the
catalogue selection. Both use `QDMI_DEVICE_SESSION_PARAMETER_BACKEND`. A native
session without a selector checks `PASQAL_QDMI_BACKEND` and defaults to
`EMU_FREE`.

Listing these IDs is offline. Opening a device reads current cloud metadata;
public visibility does not grant permission to execute. Capacity, status,
billing and account access come from the service. FRESNEL may be inactive even
while its metadata remains available to authenticated users. Retired EMU_C is
not included because it does not support the Pulser counter-result contract.

FRESNEL_SA1 selects the Saudi API endpoint. Execution there requires a bearer
token issued for that region and an authorized regional project; global
username/password authentication does not apply.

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
| Results         | Counts sum to the requested runs. Check [atom ordering](usage.md#interpret-atom-ordering) before comparing keys. Individual shots, statevectors, and probability arrays are unavailable. |
| Job retrieval   | Retrieve a batch by ID in a new session or use a cloud job ID to retrieve a single program.                                                                                              |
| Cancellation    | Check the status after a [cancellation request](#submission-and-recovery). Completed jobs retain their results.                                                                          |
| Queue           | Queue length counts waiting jobs. Queue position returns `QDMI_ERROR_NOTSUPPORTED` because a batch position does not tell you how many jobs are ahead of yours.                          |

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
