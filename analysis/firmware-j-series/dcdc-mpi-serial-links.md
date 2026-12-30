# DC-DC and MPI serial links

30 December 2026. Read from the battery ECU (BECM) `1K101-RBJ-J060` and the motor ECU (DMCM) `1K001-RBJ-J040`, checked against Honda's 2012 Insight service manual. Nothing here has been captured on a wire yet.

**V** = read from code, constant or manual at the address or page given. **I** = inferred.

| | DC-DC converter | MPI (inverter power stage) |
|---|---|---|
| MCM pins | A26 SCIMD (out), A25 SCIDM (in) | C20 IPUA (in only) |
| Read by | BECM, SIO3 | DMCM, UARTC0 |
| Speed | 10,417 baud (nominal 10.4k), 8 data bits, even parity, 1 stop | same |
| Frame | 12 bytes each way | 6 bytes |
| MCM sends | every 50 ms, always | nothing |
| Fault if silent | U1221 (MCM hears nothing), U1220 (DC-DC says it hears nothing), 2 s | P1634, 0.5 s |
| Does the IMA stop? | no | yes |

Both use Honda's framing: the first byte has bit 7 set, the others don't, and the sum of all bytes & 0x7F is 0. Last byte = `-sum(other bytes) & 0x7F`.

## 1. DC-DC converter

### How we know it's this link

- The SIO3 receive supervisor (0x4EE84) raises fault 8 and bit 1 of the reply raises fault 0x26. The BECM's fault table (0x15124, 0x1518C) turns these into 0xD221 and 0xD220, which are **U1221** and **U1220**, Honda's two DC-DC lost-communication codes (V). All 18 BECM images in the repo have the same SIO3 baud setting and carry both codes (V).
- That SIO3 is wired to A25/A26 follows from Honda's fault descriptions, which name SCIDM and SCIMD (V). The PCB trace hasn't been followed.
- Baud: SIO3 divider 119 (0x3EBA8, V) at a 20 MHz peripheral clock (I: 10 MHz crystal, and CAN is 500 kbit/s with BRP 4 and 16 TQ, so the core is 40 MHz).

### MCM to DC-DC (A26)

Built at 0x4F150, sent every 5th 10 ms tick by 0x55D64 (V).

| Byte | Content |
|---|---|
| 0 | 0x87 |
| 1 bits 0-5 | target voltage: `(V - 10.0) / 0.1`, 0 to 63 = 10.0 to 16.3 V |
| 1 bit 6 | **1 = off**, 0 = run |
| 2-10 | no code writes them, so 0 (I) |
| 11 | checksum |

- 13.9 V, on: `87 27 00 00 00 00 00 00 00 00 00 52`
- 13.9 V, off: `87 67 00 00 00 00 00 00 00 00 00 12`

**The PCM chooses the voltage.** IMA-CAN `0x24F` D1 is the target in 0.1 V and D2 bit 6 is the run request (0x55368, V). The 1 December logs show D1 = 128 to 141 (12.8 to 14.1 V) and D2 = 0x40. In PCM 3150 the target comes from tables covering 12.0 to 14.6 V (0x18830, 0x1883C, 0x187D4). If `0x24F` is lost the BECM uses 13.9 V (0x106B0) and treats the run request as on (0x20B30).

The run bit also needs battery state 3 or 6 (0x30B70). It isn't cleared by U1220 or U1221.

HDS "Target Voltage of DC-DC" is not this value. It's an analogue input (0x807B30), the 12 V reading that P0A94 is judged on.

### DC-DC to MCM (A25)

Decoded at 0x55A6C (V for positions, scaling and fault codes).

| Byte | Content |
|---|---|
| 0 | 0x99 |
| 1 bit 0, 2 | temperature: `(b1 bit 0 << 7 \| b2) - 40` °C |
| 1 bit 1 | DC-DC hears no commands: U1220 after 2 s |
| 1 bit 2 | temperature sensor fault: P16C3 |
| 1 bit 3 | not converting (I). Assumed 1 until a frame arrives. Passed to the PCM in `0x179` byte 6 bit 4 |
| 1 bits 4, 5 | either one pauses the P0A94 voltage check, so probably limiting or a deliberate stop (I) |
| 1 bit 6 | internal fault: P0A94 |
| 3, 9, 10 | ignored |
| 4-7 | stored, never used in J060 |
| 8 | current, 0.2 A per bit, HV side (I). Not used in J060 |
| 11 | checksum |

P0A94 also sets when the 12 V reading is 2.11 V or more under target for 60 s (0x106AA, 0x106A8). The manual gives the same figures.

### When messages stop

- **A25 cut:** after 2 s the MCM sets U1221 and tells the PCM the DC-DC isn't OK. It keeps sending the target and the run bit. The fault's severity byte is 0 (0x1530D + 4 x 8 + 2), so the IMA and contactors stay on (V).
- **A26 cut:** the DC-DC times out after 2 s and says so in its reply (manual, V). The MCM sets U1220, also severity 0, and carries on (V).
- The MCM only judges the link when the DC link is above 40 V and its own 12 V is healthy (0x4ED44).

**Can it charge with a wire removed?** J remembers a forum post saying it works with one wire removed but not both. Nothing on the MCM side stops it with either wire cut. U1220 being a separate flag from "not converting" suggests Honda expected the DC-DC to carry on without commands (I).

The "not both" half doesn't fit the code: the DC-DC can't tell that A25 is cut, and the MCM can't tell that A26 is cut once A25 is. With both cut, each end behaves as it does with its own receive wire cut. The post wasn't found. insightcentral.net and crzforum.com refuse automated access.

**Only a bench test can show** whether the output continues after 2 s of silence, at what voltage, and whether it starts if it has never had a frame.

**For our VCU, don't rely on it.** Sending the frame above every 50 ms is simple, and it also gives voltage control and an off command.

### Wiring

From the U1220 and U1221 tests in the manual:

- A26 reads 8-12 V with the MCM removed, so **the DC-DC pulls A26 up**. Drive it open-drain with no pull-up on our board.
- The converter's end of A25 reads about 12 V with the converter unplugged, so **the MCM pulls A25 up**. Our board must supply that pull-up to 12 V. `boards/mcm-replacement` has none.
- Idle is high on both, so an open-drain driver and an NPN receiver each invert once.
- Converter 4P plug: 1 = A25, 2 = A26, 4 = 12 V from fuse 12 (ignition on).

## 2. MPI

### How we know it's this link

- Losing UARTC0 raises fault 0x16 (0x575D0), which the DMCM's table (0x18F02, 0x18F38) turns into **P1634**, "MPI Module Signal Circuit Malfunction". Honda tests C20 for that code (V).
- The DMCM's other two UARTs are the BECM link and a debug port.
- Baud: UARTC0 has CTL1 = 3, CTL2 = 192 (V). That gives 10,417 baud from a 32 MHz base clock (I). If the base is 64 MHz it's 20,833, so check the bit width first: 96 us or 48 us.

### Frame

`type, voltage, status, data 1, data 2, checksum`. Decoded at 0x51358 (V).

Every frame carries the voltage and two status bits:

- **DC-link volts** = `(b1 * 8 + (b2 >> 4)) * 0.254 + 10`. It's a 10-bit value, so it **tops out at 270 V**.
- **b2 bit 0: short circuit.** P1437 after 31 reports, with the count reset after 25 s without one (0x18764, 0x1876A). Honda calls it the "MPI short circuit signal".
- **b2 bit 1:** a second MPI fault, meaning unknown. It feeds the same stop flag as the short-circuit bit, but has no fault code.

| Type | Data 1, data 2 |
|---|---|
| 0xF8 | Temperature = `((b3 * 2 + (b4 >> 6)) & 0xFF) - 50` °C, the one the MCM uses. b4 bit 3 = **overheating** (P0A3C). b4 bit 2 = internal fault (P0A78). b4 bits 0-1 unused |
| 0xE6 | Second temperature, same scaling, never used in J040. b4 bit 1 = internal fault (P0A78), and the voltage is then not trusted. b4 bit 0 = internal fault (P0A78) |
| 0xCB, 0xCC, 0x80, 0x87 | MPI calibration ID, two characters each, in that order. Reported in OBD service 9 |
| 0x99, 0x9E, 0xAA, 0xFF | MPI calibration checksum, one byte each: `b3 * 2 + (b4 & 1)`. 0x99 b4 bit 1 = ready |

P0A78 covers three failures: memory, temperature sensor and IGBT gate over-voltage. Which bit is which isn't visible in the code. By position, 0xF8 bit 2 is probably the temperature sensor and 0xE6 bit 1 the memory (I).

No separate MPI fault wire is listed among the C pins, so this line is probably the only fault report (I).

### When messages stop

After 0.5 s without a good frame (3 s allowed at start-up) the MCM sets P1634. Its severity is 2, the level used for faults that stop the IMA (0x18E81). The last voltage is marked not valid.

### Using it with our own controller

- **Good for:** precharge check, MPI temperature, over-temperature and short-circuit flags. The VCU can read it on a UART and pass it on.
- **Too slow for:** the OI mini's own bus voltage or over-current protection. A 6-byte frame takes about 6.3 ms and the repeat rate is unknown. Keep the analogue bus voltage and hardware over-current trip.
- **Over 270 V it reads 270 V.** A full 68S pack (about 285 V) is out of range.
- **It needs a pull-up on our side.** With the MPI unplugged, Honda expects about 5 V on the wire at the MPI, supplied by the MCM. The next step in the manual says about 12 V at C20, which disagrees. Start with 5 V (`ipua_pu`) and measure C20 on the car.
- The MPI needs its own 12 V on pin 12 of its 12P plug (through MCM relay 2, driven by A6), with ground on pin 7. The signal is pin 5.

## 3. Bench checks

1. Logic analyser on A25, A26 and C20 through dividers, stock MCM, engine running. Confirm 96 us bits and the frames above, and note the MPI frame order and rate.
2. DC-DC on the bench or in the car with HV present and the VCU sending. Change the target from 13.0 to 14.0 V and watch the output.
3. Stop sending. Watch the output for 60 s, then power up without ever sending. Do it again with A25 disconnected. This settles the forum claim.

## Sources

- Firmware in `firmware/stock-rwd`, labels in `tools/ghidra/labels`.
- 2012 Insight service manual, DTC pages for U1220, U1221, P0A94, P16C3, P1634, P1437, P0A78 and P0A3C ([charm.li](https://charm.li/Honda/2012/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/)).
- Peter Perkins on the CR-Z forum's IMAC&C thread, post 294, May 2024: "The MPI constantly sends out the temperature data in a serial data stream to the BCM/MCM".
