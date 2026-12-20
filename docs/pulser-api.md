# Pulser connection API

`pasqal.qdmi.pulser.QDMIConnection` connects Pulser's `QPUBackend` to a Pasqal
device. See the [Pulser guide](usage.md) for a runnable example.

## Open a connection

`QDMIConnection(device_id="pasqal.emu-free", **session)` opens the selected
[catalogue device](device_catalog.md#device-catalogue). It forwards the session
parameters to MQT Core's `builtin_driver.open_device`. Opening a connection
reads cloud metadata and requires [credentials](authentication.md).

To reuse an existing session, pass the open QDMI device to the connection.

```python
from pasqal.qdmi import open_device
from pasqal.qdmi.pulser import QDMIConnection

device = open_device("pasqal.emu-free", request_timeout_ms=30_000)
connection = QDMIConnection(device=device)
```

The device keeps its session settings. Omit session parameters when reusing it.
If you also give a device ID, it must match the open device.

Use `connection.device` to
[submit a batch directly](#submit-directly-with-mqt-core) or inspect a job in
the same session. `connection.fetch_available_devices()` returns Pulser device
specifications keyed by cloud device type. Use the catalogue ID to select the
execution backend.

## Submit a batch

`connection.submit(sequence, job_params=job_params, wait=False)` returns Pulser
`RemoteResults` for one closed batch. Pass a nonempty list of parameter sets as
`job_params`. Each entry supplies `runs` and may supply `variables` for building
the sequence. All entries must use the same run count. The order of the entries
determines the program indices. The connection applies register mappings and
binds variables before submission. A fixed sequence with no variables or
register mapping repeats once per entry. Emulator-specific options are
unsupported.

With `wait=True`, the call waits for the batch to finish. If waiting raises
after submission, the exception note includes the accepted batch ID. Use that ID
to
[retrieve the batch from a new connection](usage.md#retrieve-from-a-fresh-session).

`connection.supports_open_batch()` returns `False`. Passing `open=True`, an
existing `batch_id`, or other submission options raises `NotImplementedError`.

## Submit directly with MQT Core

If you already have measured sequences in Pulser's abstract JSON format, you
only need `pasqal-qdmi[mqt-core]`.
[Open a device](authentication.md#device-session-parameters), put one JSON
string per program in `programs` and set `shots` to the common run count.

If you're following the [Pulser guide](usage.md#build-the-programs), reuse
`device` and build the two programs as follows. Skip `QPUBackend.run` in the
guide to avoid submitting the same batch twice.

```python
programs = []
for params in job_params:
    program = sequence.build(**params["variables"])
    programs.append(program.to_abstract_repr())
shots = job_params[0]["runs"]
```

Submit the programs together and save the batch ID.

```python
from pasqal.qdmi.constants import ProgramFormat

job = device.submit_job(programs, ProgramFormat.PULSER, num_shots=shots)
print("Batch ID:", job.id, flush=True)
```

Use `job.wait(timeout=300)` to wait up to five minutes. Once the job finishes
successfully, read the first program's counts with `job.get_counts(0)`. See
[atom ordering](usage.md#interpret-atom-ordering) before comparing the counts
with Pulser. To resume in a new session, call
`device.retrieve_job_by_id(batch_id)` with the saved ID.
