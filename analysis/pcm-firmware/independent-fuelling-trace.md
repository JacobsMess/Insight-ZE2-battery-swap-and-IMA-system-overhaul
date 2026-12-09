# Independent ZE2 PCM fuelling and IMA trace

9 December 2026. This supplements the [existing fuelling analysis](pcm-fuelling-and-mitm.md) and the [1 December drive review](../drive-logs-2026-12-01/). The external [Honda IMA reference at e3d704c](https://github.com/jamiejones85/honda-ima-reference/blob/e3d704c89ea639f1cc022993c87e7b340de6e5e5/HONDA_IMA_REFERENCE.md) describes both the 1 MB split-controller and 2 MB combined PCM layouts. The addresses in this trace are for the 1 MB `37805-RBJ-3090` unless identified otherwise.

## Archive verification

The attached RAR contained 37 firmware members representing 19 distinct programs: 14 PGM-FI and five CVT. All members passed the RWD container checksum, stored image CVN and decoded byte-sum checks. Eighteen compressed/uncompressed pairs matched after decompression. Each distinct image was disassembled as big-endian SuperH using its declared base. The listings are linear sweeps, so data and padding occupy parts of each listing. The findings below come from following calls, delay slots, literal loads and stores in selected executable paths.

| Group | Verified image size and base | Versions |
|---|---|---|
| PGM-FI, early split-controller | 1,015,808 bytes at `0x8000` | 3090, 4050, A430, A560, L440, L560, T520 |
| PGM-FI, later combined PCM | 2,031,616 bytes at `0x10000` | A030, A120, L040, L130, P130, Q120, T030 |
| CVT | 491,520 bytes at `0x8000` | 3090, A430, A560, A670, T530 |

## PCM paths verified

| Signal or path | Firmware evidence | Interpretation |
|---|---|---|
| Actual fuel-cut report, I-CAN `0x17D` D3 bit 0 | PCM transmit builder loads `0xFFFF7200` at `0x4D99C–0x4D9A6`. The packer at `0x39834` normalises the Boolean and places it in bit 0. The builder writes D3 at `0x4D9CA`. J540 has the equivalent path at `0x4D3BC–0x4D3EC` with RAM address `0xFFFF71EA`. | A direct firmware anchor for the road-correlated fuel-cut bit. The complete set and clear conditions of this runtime Boolean remain open. |
| Cylinder-idle transition report, I-CAN `0x173` D1 bit 6 and D2 bit 7 | `0x4DDE0–0x4DE34` packages two different RAM flags: `0xFFFF714E` supplies D1 bit 6 and `0xFFFF7154` supplies D2 bit 7. `0x58A0E–0x58AA2` writes the first flag according to a comparison of internal states. The second flag is written in mode-selection code including `0x5919E`, `0x591C6` and `0x593B4`. | D1 bit 6 is a transition indicator. It leads fuel resume during the observed moving exits. The code does not establish that the bit uniquely means an exit or that the transmitted bit commands the change. |
| Fuel-related telemetry, I-CAN `0x14D` D2:D3 | The builder at `0x4DD38–0x4DD44` packs the word at `0xFFFF7C24` big-endian. `0x5C38A–0x5C39E` selects a zero for that word when neighbouring mode flag `0xFFFF7153` is asserted. Other paths calculate or select a nonzero value. | This is a useful fuel-resume marker in captures. Its scaling and identity as actual injector pulse width are unverified. |
| Pulse output | `0x37168` dispatches per-channel requests from the block at `0xFFFF2138`. The helper at `0x2B594` updates the channel's timer at `0xFFFFF640 + 2 × channel`, using compare state and elapsed counts. The table at `0x1F990` names the first eight down-counter addresses. | This is the hardware pulse scheduling layer. Pin-to-actuator mapping and the handoff from the high-level fuel-cut Boolean to an injector event still need tracing. |
| RPM-dependent state | `0x589B8–0x589D6` compares the crank-speed word `0xFFFF4832` with **1000** or **950** from `0xDE7C`, depending on the existing state. The same crank-speed word is transmitted through `0x17D`. | A real RPM hysteresis check exists in the surrounding state machine. It does not identify a single upper RPM threshold for electric cruise. |
| SOC | `0x231` D3:D4 feeds `0xFFFF4646`. The 3090 classifier at `0x831E0` uses the primary thresholds at `0x18286`: 80/75, 50/45 and 30/25.01 percent. A secondary path reads 80/70 and 55/45 thresholds. All 14 supplied PGM-FI binaries contain the same 20-byte table, as do separately checked J540, J650, 3150 and 3160. | This verifies the input and thresholds. The classifier's presence and the observed SOC distribution do not show that reporting mid-band SOC is sufficient to enter or hold electric cruise. |

The core routines checked for `0x17D` packing, the `0x173` transition flag, the `0x14D` zeroing gate and pulse dispatch match at the inspected locations in 3090 and 3150. J540 uses the same bit-packing design for actual fuel cut at a different address. Confirm the installed PGM-FI and CVT Program IDs before transferring finer calibration conclusions to the car.

## Road-log cross-check

I reconstructed the raw I-CAN at 10 ms intervals. A fuel-cut run qualified for inspection if it contained at least 0.5 s above 2 Nm requested torque and 500 rpm and contained cylinder-idle status. Three of eleven qualifying runs were set aside for the moving exit comparison: two ended at very low or zero RPM, and one already had negative measured motor torque before fuelling resumed. In the eight remaining runs, the final rising edge of `0x173` D1 bit 6 preceded the `0x17D` fuel-cut clear by **0.33–0.35 s**. The final fuel-cut sample had **9–47 Nm of available headroom**. The separate F-CAN/HDS drive has additional high-headroom exits documented in the [drive correlation](../ima-firmware/drive-firmware-correlation.md).

Rising demand is a useful candidate input, but the observed timing does not isolate it from pedal, speed, gear or CVT ratio, temperature, and other PCM state. Honda's ordinary closed-throttle overrun strategy is a separate comparison case. The stock car should be logged with both buses on the same clock and HDS injector duration if available to validate the combustion event independently.

## Implications for the stock-MCM project

- **Peak assist.** The verified J540 table reaches 10 kW at 1,500 rpm in the 95 V row, at 1,500–2,500 rpm in the 105 V row, and at 1,500–3,000 rpm in the 111.7 V and 134.4 V rows. The 111.7 V and 134.4 V rows are identical. At 3,500 rpm both give about 8.94 kW. The result is a two-axis envelope. A pack that sags less can recover available stock assist in part of that envelope.
- **Cruise duration.** Investigate the PCM inputs that drive the cylinder-idle transition and keep fuel, valves, CVT and requested torque coordinated. A calibration change would need a verified causal input and independent confirmation with actual injector duration. Changing report bits or raising a reported torque allowance does not establish those conditions. A voltage-limited exit and a high-headroom exit are separate useful test cases.
- **Captur integration.** Keep pack SOC and allowances tied to what the BMS actually measures. Verify the ZE2's signed `0x179` fields and status against the installed revision. The reference's CR-Z lithium sign order and scaling have not been established on the ZE2. Keep the stock measured-voltage, current, temperature and regen constraints in the comparison. A sustained power increase above the stock envelope would separately require verified hardware and thermal capability.

Sources: [Honda IMA reference](https://github.com/jamiejones85/honda-ima-reference/blob/e3d704c89ea639f1cc022993c87e7b340de6e5e5/HONDA_IMA_REFERENCE.md) · [Renesas SH7058 hardware manual](https://www.renesas.com/en/document/mah/sh-2e-sh7058-f-ztat-tm-hardware-manual) · [Honda service description of deceleration fuel cut](https://charm.li/Honda/2011/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/Powertrain%20Management/Computers%20and%20Control%20Systems/Description%20and%20Operation/Fuel%20And%20Emissions%20System%20Description%20-%20Fuel%20Supply%20System/).
