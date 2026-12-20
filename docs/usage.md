---
file_format: mystnb
kernelspec:
  name: python3
language_info:
  name: python
---

# Pulser

Run a pulse sequence on Pasqal's free cloud emulator, EMU_FREE. You'll vary the
pulse duration and compare the results of two programs in one batch.

## Install

```console
uv pip install "pasqal-qdmi[pulser]"
```

[Configure your Pasqal Cloud account and project](authentication.md).
EMU_FREE requires an account. Other emulators and hardware may consume credits.

## Select a device

Pass the [catalogue ID](device_catalog.md#device-catalogue) to `QDMIConnection`.
The connection opens a session through MQT Core 4.3. Use `connection.device` to
verify that you are on the free emulator before submitting and to retrieve the
batch later.

```{code-cell} ipython3
import json

from mqt.core.qdmi import Job

from pasqal.qdmi.constants import DeviceProperty
from pasqal.qdmi.pulser import QDMIConnection
```

```{code-cell} ipython3
:tags: [skip-execution]

settings = {"request_timeout_ms": 30_000}
connection = QDMIConnection("pasqal.emu-free", **settings)
device = connection.device
raw = device.query_custom_property(DeviceProperty.BACKEND_METADATA, str)
metadata = json.loads(raw)
if (
    metadata["device_type"] != "EMU_FREE"
    or not metadata["is_emulator"]
    or metadata["bill_usage"]
):
    raise RuntimeError("Expected the free EMU_FREE emulator")
print(f"EMU_FREE: {device.qubits_num()} atoms")
```

The [request timeout](authentication.md#device-session-parameters) limits each
HTTP request to 30 seconds. You can choose how long to wait for the batch
separately.

## Build the programs

The **connection** selects where the programs run. The **device specification**
tells Pulser which layouts and pulses it can use. Here, Pulser checks the
sequence against the constraints of FRESNEL_CAN1, but both programs run on
EMU_FREE. Choosing a hardware layout does not submit a hardware job.

Place three atoms at `(-5, 0)`, `(0, 0)`, and `(5, 0)` µm. Sweep the detuning
over 4,000 and 6,000 ns to prepare the antiferromagnetic state `101`.

```{code-cell} ipython3
import math

from pulser import Pulse, QPUBackend, Sequence
from pulser.waveforms import InterpolatedWaveform, RampWaveform
```

```{code-cell} ipython3
:tags: [skip-execution]

fresnel = connection.fetch_available_devices()["FRESNEL_CAN1"]
layout = next(
    layout
    for layout in fresnel.pre_calibrated_layouts
    if layout.number_of_traps == fresnel.min_layout_traps
)
traps = [layout.get_traps_from_coordinates((x, 0.0))[0] for x in (-5.0, 0.0, 5.0)]
register = layout.define_register(*traps, qubit_ids=["z", "a", "m"])
sequence = Sequence(register, fresnel)
sequence.declare_channel("ising", "rydberg_global")
duration = sequence.declare_variable("duration", dtype=int)
omega, delta = 2 * math.pi, 4 * math.pi
amplitude = InterpolatedWaveform(duration, [1e-9, omega, omega, 1e-9])
sequence.add(Pulse(amplitude, RampWaveform(duration, -delta, delta), 0), "ising")
sequence.measure("ground-rydberg")
job_params = [
    {"runs": 100, "variables": {"duration": value}} for value in (4000, 6000)
]
```

## Submit and wait

`QPUBackend` submits both programs in one batch, with 100 shots each. Once
submitted, the batch is closed. Save its ID so you can
[retrieve the results later](#retrieve-from-a-fresh-session).

If you already have serialized programs, you can
[submit them directly with MQT Core](pulser-api.md#submit-directly-with-mqt-core).
Use only one of the two submission methods.

```{code-cell} ipython3
:tags: [skip-execution]

results = QPUBackend(sequence, connection).run(job_params)
print("Batch ID:", results.batch_id, flush=True)
```

Wait up to five minutes. If the wait times out, the batch can still finish on
Pasqal Cloud. Use the saved ID to check again. Submitting the sequence again
creates another batch.

```{code-cell} ipython3
:tags: [skip-execution]

job = device.retrieve_job_by_id(results.batch_id)
if not job.wait(timeout=300):
    raise TimeoutError(f"Retrieve pending batch {results.batch_id} later")
if job.check() != Job.Status.DONE:
    raise RuntimeError(f"Check batch {results.batch_id} in Pasqal Cloud")
counts = [result.final_bitstrings for result in results.results]
print(counts)
```

The first counter corresponds to 4,000 ns and the second to 6,000 ns. Expect
most of the 100 shots in each counter to give `101`. Pasqal returns counts, so
you cannot reconstruct the order of the shots. See the
[Pulser connection API](pulser-api.md) for batch options and
[submission and recovery](capabilities.md#submission-and-recovery) for failures.

## Retrieve from a fresh session

Open a connection to the same backend with the same account and project. After
restarting Python, pass your saved batch ID in place of `results.batch_id`.

```{code-cell} ipython3
:tags: [skip-execution]

from pulser.backend.remote import BatchStatus, RemoteResults

from pasqal.qdmi.pulser import QDMIConnection

fresh = RemoteResults(results.batch_id, QDMIConnection("pasqal.emu-free"))
status = fresh.get_batch_status()
print(status)
if status == BatchStatus.DONE:
    for result in fresh.results:
        print(result.atom_order, result.final_bitstrings)
```

To select individual programs, pass `job_ids` to `RemoteResults`. Each ID has
the form `<batch ID>#<program index>`, starting at zero.

## Interpret atom ordering

Pulser reads atom labels from left to right in the order you added them to the
register. MQT Core puts the first atom on the right. For `("z", "a", "m")`, a
shot with only `z` excited reads `100` in Pulser and `001` in MQT Core. The
expected `101` looks the same in both orders.

`QDMIConnection` converts the keys for you. When comparing Pulser results with
`job.get_counts()` directly, reverse each key once and keep the leading zeros.

```{code-cell} ipython3
:tags: [skip-execution]

for i, counter in enumerate(counts):
    native = job.get_counts(i)
    assert {bits[::-1]: count for bits, count in native.items()} == counter
```
