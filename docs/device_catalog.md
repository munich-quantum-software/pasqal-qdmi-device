# Device catalogue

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

See [authentication and session settings](authentication.md) before opening a
device.
