# Troubleshooting

## I can't find the device

[Check the installation](installation.md#check-the-installation) in the same
Python environment as your application. A source checkout alone does not
register devices. MQT Core discovers the catalogue through the
`mqt.core.qdmi.manifests` entry point. Check the file at
`pasqal.qdmi.PASQAL_QDMI_CATALOG_PATH` if no Pasqal IDs appear.

If you see the ID but the library fails to load, check the wheel's platform and
architecture. A native installation needs both the shared library and the
manifest beside it.

## I can't open a session

Check the [credentials and project](authentication.md) used by your application.
Use the full project UUID from your account's project list. Open a new session
after changing credentials. For FRESNEL_SA1, check the
[regional credentials](device_catalog.md#device-catalogue).

## My job timed out

A
[wait timeout](https://mqt.readthedocs.io/projects/core/latest/qdmi/driver.html#run-and-recover-a-job)
leaves the batch on Pasqal Cloud. If you have its ID,
[retrieve the batch](usage.md#retrieve-from-a-fresh-session) to check its
status. The [request timeout](authentication.md#device-session-parameters)
limits individual HTTP requests.

If submission failed before you received a batch ID, check your project's jobs
in Pasqal Cloud before trying again. Pasqal may have accepted the batch even if
the response never reached you. See
[submission and recovery](capabilities.md#submission-and-recovery).

## My counts look reversed

Pulser places the first atom on the left. MQT Core places it on the right. See
[atom ordering](usage.md#interpret-atom-ordering) for a comparison.

## A query returns `QDMI_ERROR_NOTSUPPORTED`

Check the [supported properties](capabilities.md#qdmi-capabilities). For
example, you can query the queue length, but you cannot determine how many jobs
are ahead of yours.

## Report a problem

[Open an issue](https://github.com/munich-quantum-software/pasqal-qdmi-device/issues)
with your platform, package versions, a minimal sequence, and the error. Mention
whether you used a local fixture or EMU_FREE. Share a batch ID with support
privately if needed. Remove credentials, tokens, and private service responses
from examples and logs.
