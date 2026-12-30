# Full MCM emulation on the Open-sight VCU: what's known, what's missing

9 December 2026. Can one STM32/ESP32 VCU replace the stock MCM (BECM + DMCM) completely, speaking to the PCM, CVT, dash, DC-DC, MPI and HDS, while running its own power strategy? Sources: [`analysis/firmware-j-series`](../analysis/firmware-j-series/) and [`analysis/drive-logs-2026-12-01`](../analysis/drive-logs-2026-12-01/).

**Verdict: yes, it's viable.** Every interface the PCM and CVT depend on is now decoded well enough to emulate. The hard parts aren't the protocols. They are:
- motor control of the IMA motor on the stock MPI (gate interface, current sensing, resolver offset, FOC tuning);
- proving the DC-DC serial link on a wire. It is decoded from the firmware ([links](../analysis/firmware-j-series/dcdc-mpi-serial-links.md)).

HDS diagnostics are optional.

## Interface by interface

| Interface | Known | Missing | Difficulty |
|---|---|---|---|
| **IMA-CAN TX** (to PCM, CVT): `0x111 0x141 0x169 0x179 0x231 0x261 0x307` | Layouts, scaling, periods, Honda nibble checksum and counter (B7 / B6 / B4 by frame), all checked on HCH2 and CR-Z captures too. The PCM latches every MCM value to 0 after 20 bad frames or a timeout, until the next key cycle. The CVT needs `0x179` B2B3 ≥ 1500 and a truthful `0x141` actual. **If `0x141` or `0x179` stops for about 0.2 s, or `0x179` B5 = 6, the CVT ignores the reported torque and assumes a stock-size motor** ([rules](../analysis/firmware-j-series/cvt-torque-path.md#4-control-framing)). | `0x231` D5D6 meaning (replay or accessory W per pcm-maps), `0x141` D7 status bits, the key-on handshake (capture) | **Low** |
| **IMA-CAN RX** | `0x115` mode and torque request, `0x17D` fuel cut and rpm, `0x318`, `0x173`, `0x12F` demand | — | **Low** |
| **F-CAN TX** | MCM/BECM sends `0x166` (4 B, B1–2 = sustained discharge limit in W), `0x143` (constant), `0x7A1` (diagnostic response) | `0x19C` is HCH2 only. | **Low** |
| **F-CAN RX** | `0x158` speed, `0x17C` rpm/brake, `0x191`, `0x324`, `0x21E`, `0x221`, `0x7A0` (diagnostic request), `0x13A` pedal, `0x1AA` VSA/brake | `0x191`, `0x324`, `0x21E`, `0x221` meanings (not needed to run) | **Low** |
| **Captur BMS** (private CAN) | J's existing Captur BMS scripts | Real charge/discharge limits mapped into `0x179`/`0x169` | **Low** |
| **MPI gate drive** (connector C, 6 lines) | Pin map; OI-mini gate interface on the board | Input type (opto or logic, push-pull or OC), dead time handled where, MPI enable and fault lines | **Medium**: bench measurement |
| **Phase current sensing** | 12-bit ADC in the DMCM; stock tables saturate at 100 Nm ≈ 272 A Iq (units I) | Sensor gain (A/V) and offset, and the over-current trip (hardware latch) | **Medium**: bench calibration with a DC current |
| **DC-link voltage and MPI temperature** | A serial stream from the MPI (UARTC0, about 10.4 kbps, 8E1): V = raw × 0.254 + 10; temperature frames 0xE6/0xF8 | It is the IPUA line, decoded in [links](../analysis/firmware-j-series/dcdc-mpi-serial-links.md). Tops out at 270 V. Frame rate unknown | **Low**: confirm with a logic analyser |
| **Resolver** | Tamagawa AU6802N1 RDC on the stock board; OI mini has its own exciter | Winding pairing, offset. Pole pairs: motor 6, resolver 3 ([settings](oi-motor-parameters.md)) | **Medium** |
| **Motor control (FOC)** | OpenInverter firmware; stock Id/Iq vs torque tables give a starting point | Ld/Lq, flux linkage, field weakening, IMA cranking from 0 rpm, the standstill over-current behaviour that Peter hit | **High**: the real work |
| **DC-DC (SCIMD/SCIDM)** | The stock MCM commands it over serial. BECM SIO3, 12-byte 8E1 frames at 10.4k, target voltage + run bit: [links](../analysis/firmware-j-series/dcdc-mpi-serial-links.md) | Behaviour without commands; needs one bench test | **Medium until tested.** |
| **Contactors, precharge, fans, pump** | Board outputs exist | Precharge timing vs the MPI DC-link capacitance | **Low** |
| **Faults and DTCs** | PCM-side behaviour: zeroed IMA and the IMA light on timeout. `0x141` D7 status bits carry MCM faults (copied, not inverted). P0A3C is the MPI over-temperature code. | The status-bit to DTC map (pull sensors on the donor MCM and capture). The PCM sets its own IMA DTCs from these bits. | **Medium** |
| **HDS diagnostics** | Requests arrive on F-CAN `0x7A0` with responses on `0x7A1` (DMCM registration). Peter's tools use 29-bit 18DA03F1 (BCM) and 18DA04F1 (MCM). Services seen: ReadDataByID (e.g. $2011 module voltages), SecurityAccess $69 (SOC set), DTC clear, IO control (fan), rotor recalibration | Full DID list and the $69 seed/key. Honda's routines are proprietary. | **Medium to emulate a subset; low priority.** Answer ID/Program-ID, read/clear DTC and a few live-data DIDs so HDS doesn't flag a missing module; skip SecurityAccess and routines. Your own live data goes over Wi-Fi/SavvyCAN. |

## MCU choice

| Job | STM32G474 | ESP32-C6/S3 |
|---|---|---|
| CAN buses (IMA, F, private) | **3 × FDCAN native** | 1–2 TWAI; needs an MCP2518FD |
| UARTs (MPI stream, DC-DC, debug) | Plenty, hardware 8E1 | Enough |
| Deterministic 10 ms frame timing and fault latch avoidance | Yes | Yes, but Wi-Fi jitter needs care |
| Motor control | Not here: OI mini's STM32F103 does FOC | — |
| Wi-Fi logging, OTA | No | **Yes** |

**Recommendation:**
- **STM32G474 as the VCU.** It handles CAN, serial, contactors and the power strategy.
- **The OI mini's STM32F103 does the motor control,** as on the current Open-sight board.
- **An optional ESP32 is only a Wi-Fi bridge** for logging and tuning, and is never in the control path. This matches the existing STM32 board variant.

## Order of work

1. Captures:
   - key-on handshake;
   - MCM unplugged;
   - DC-DC serial (logic analyser on SCIMD/SCIDM with the MCM connected);
   - MPI serial stream.
2. Bench: gate input type, current-sensor gain, resolver pairing and offset.
3. **VCU firmware stage 1: CAN-only emulation with zero torque.** The car must run without the IMA light. This proves IMA-CAN, F-CAN, faults and DC-DC.
4. Motor control on the bench (donor MPI and motor), then crank from 0 rpm.
5. Car: staged torque, then the SOC mapping, then the EV budget. Add HDS DIDs last.
