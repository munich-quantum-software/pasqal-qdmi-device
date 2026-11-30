# Pulser connection API

`pasqal.qdmi.pulser.QDMIConnection` connects Pulser's `QPUBackend` to a Pasqal
device. See the [Pulser guide](usage.md) for a runnable example.

## Open a connection

`QDMIConnection(device_id="pasqal.emu-free", **session)` opens the selected
[catalogue device](capabilities.md#device-catalogue). It forwards the session
parameters to MQT Core's `builtin_driver.open_device`. Opening a connection
reads cloud metadata and requires [credentials](authentication.md).

`connection.device` exposes the open MQT Core device.
`connection.fetch_available_devices()` returns Pulser device specifications
keyed by cloud device type. Use the catalogue ID to select the execution
backend.

## Submit a batch

`connection.submit(sequence, job_params=job_params, wait=False)` returns Pulser
`RemoteResults` for one closed batch. Pass a nonempty list of parameter sets as
`job_params`. Each entry supplies `runs` and may supply `variables` for building
the sequence. All entries must use the same run count. The order of the entries
determines the program indices.

With `wait=True`, the call waits for the batch to finish. If waiting raises
after submission, the exception note includes the accepted batch ID. Use that ID
to
[retrieve the batch from a new connection](usage.md#retrieve-from-a-fresh-session).

`connection.supports_open_batch()` returns `False`. Passing `open=True`, an
existing `batch_id`, or other submission options raises `NotImplementedError`.
