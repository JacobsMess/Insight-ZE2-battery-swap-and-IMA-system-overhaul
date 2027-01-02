# Insight ZE2 CAN ID map

This covers every ID seen on the 2026-12-01 logs. The machine-readable versions are `ima_can.dbc` and `fcan.dbc`.

- Every standard frame on both buses passes the Honda nibble checksum (low nibble of the last byte).
- All of them except F-CAN 0x1D0 also carry a 2-bit counter in bits 5:4. 0x1D0 uses those bits for its fourth wheel speed.
- In the tables below:
  - "const" means the byte never changed across the whole log.
  - "temp-like" means the value drifts slowly over minutes.
  - ✔ means the signal was checked against HDS, the video, or the UDS replies.
  - ? means the signal is inferred only.

## IMA-CAN (500 kbit/s): PCM ↔ IMA

The transmitters are grouped by crystal drift against the logger:

- **PCM:** −108.5 ppm.
- **IMA_B:** −42.2 ppm. This is the MCM, or the MCM and BCM together.
- **CVT:** −148 ppm. It carries the gear position, so it is probably the CVT side of the PCM. The physical sender is unverified.

### From the PCM

| ID | Rate | Bytes |
|---|---|---|
| 0x115 | 10 ms | **D1 mode** ✔: 0x21 restart, 0x22 engine on and stopped, 0x23 auto-stop, 0x40 drive. **D2D3 torque request**, s16 × 0.02 Nm, + = assist ✔. D4/D5 const 0. **D6 bit0 = engine running** ✔. D6 bit4 is an unknown flag. D7 const 0x10. |
| 0x12F | 10 ms | D1D2 and D3D4: signed and engine-torque-like (A and B), broadly negative on overrun. The scale and the difference between A and B are unknown ?. D5/D6 const 0. D7 is load-like and reads 24 under fuel cut. |
| 0x14B | 10 ms | **D1 bit1 = fuel cut** ✔. D4D5 is s16 and goes −20 to −430 during decel fuel cut ?. D6 sits around 127. D7 reads 0 under fuel cut. |
| 0x14D | 7 B, 10 ms | **D2: 38–50 while fuelled, 0 while cut** ✔. D3 is 96–128. D5D6 is load-like and drops to about 460 under fuel cut. D7 bits 7:6 are fuel-cut flags. |
| 0x173 | 10 ms | D1 flags. **D2 bit7 = all-cylinder idle (VCM), a strong candidate**: set in 11,540 fuel-cut samples and no fuelled ones, in both motoring and overrun; valve position isn't observed directly. D2 bit2 also varies. D3: 0xEE running, 0xF3 engine stopped, plus a third value. D6D7 is s16, varies with load, and reads −32768 when stopped; no speed scale. |
| 0x17D | 10 ms | **D1D2 engine rpm** ✔. **D3 bit0 = fuel cut** ✔. **D4 = coolant temperature − 40 °C** (strong candidate). D5: 0 running, 0x0A auto-stopped, and 4/8/12/14 in transitions. |
| 0x24F | 3 B, 40 ms | **D1 DC-DC target × 0.1 V** (12.8–14.1 V), **D2 bit 6 DC-DC run request**, read from the BECM code ([links](../firmware-j-series/dcdc-mpi-serial-links.md)). |
| 0x318 | 7 B, 100 ms | D1 reads 0 under fuel cut. D2 ≈ D3 at 34–114, load or throttle-like. D4 const 0x10. D5 falls as the engine warms. **D6 = coolant** ✔. |
| 0x383 | 100 ms | D2 is 66–72, temp-like. D4 unknown. **D5D6 mirrors 0x14D D5D6.** D7 unknown. |

### From IMA_B (probably the MCM)

| ID | Rate | Bytes |
|---|---|---|
| 0x111 | 7 B, 10 ms | **D1D2 motor rpm** ✔. **D3D4 HV DC voltage × 0.01 V** ✔. D5 const 1. D6: 0x88 running, 0x84 engine stopped. |
| 0x141 | 10 ms | **D1D2 max available torque, D3D4 min available torque, D5D6 actual torque**, all × 0.02 Nm ✔. D7 const 1. |
| 0x169 | 10 ms | **D1D2 battery power, s16 W, + = discharge** ✔. **D3D4 charge-limit target, D5D6 discharge-limit target**, s16 W ✔; 0x179 ramps after them. D7 flags, const 4. See [`../becm-can-map`](../becm-can-map). |
| 0x179 | 10 ms | **BECM power limits, s16 × 1 W** ✔: **D1D2 charge/regen limit** (−8522 to −7000), **D3D4 discharge/assist limit** (8150 to 11500); battery power never crossed them. D5 = 0x40 flags, D6 = 3 BECM state, D7 = 7 or 15 fault/limit flags (bit3 meaning open). See [`../becm-can-map`](../becm-can-map). |
| 0x231 | 7 B, 40 ms | D1 flags (const 0x30), D2 state nibble (const 0). **D3D4 SOC × 0.01 %** ✔. D5D6 is signed (−110 to 1396), **not pack current**; meaning open. |
| 0x261 | 5 B, 40 ms | **Torque limits, s16 × 0.02 Nm: +5000 / −5000 = ±100 Nm**, const. BECM firmware forces the + limit to 0 in a special state; that never happened here. |
| 0x307 | 5 B, 100 ms | D1 const 50 (a whole-% value, open). **D2 bits6–0 = battery temperature − 40 °C** (13–18 °C here; HDS temperatures start can2 at 19 °C, just after this log ends at 18 °C); bit7 a flag. **D3D4 is a copy of the SOC.** |

### From the CVT side (third transmitter, stays in the car)

| ID | Rate | Bytes |
|---|---|---|
| 0x13D | 10 ms | D1D2 follows 0x12F D3D4 about 30 ms later. D3D4 is 20000, or 0xFFFF while the engine is stopped. **D5 bits 7:5 gear: 4 = P, 2 = N, 1 = D, 0 = R** ✔ (narration, ±0.5 s). D5 bits 2:0 read 5 when auto-stopped. D6/D7 change in reverse (0x14/0x82). D8 bits 7:6 are flags. |
| 0x147 | 10 ms | **D4 state:** 0xFF in reverse, 1 in P/N, standing or auto-stopped, 4 driving, 5 in transition. D5 is 0x42 in reverse, otherwise 0x02. The other bytes are const. |
| 0x41B | 3 B, 300 ms | D1 is 72–83 and climbs slowly. It looks like a temperature, but there is no reference to say which. D2 is the CVT's road-slope estimate, signed, about 512 × sin(slope), uphill positive (from firmware). In can1 it runs from −38 to +46, changes gradually and holds steady at stops, which fits. |

## F-CAN (500 kbit/s)

Names marked opendbc come from comma.ai's opendbc Honda files. The rest are this car's data.

| ID | Rate | Bytes |
|---|---|---|
| 0x039 | 10 ms | All const apart from the counter. |
| 0x097 | 10 ms | D1 is 99–166. D2 bits 7:6 vary. D3 is 6–9. D4 unknown. |
| 0x136 | 10 ms | **D4 throttle-like**: equals HDS 03 p54 (r = 0.994) and rises in EV cruise, so it may be the throttle plate. D5 is nonzero only with gas pressed. D1/D2 are 0 or 2; D2 = 2 clusters around auto-stop. |
| 0x13A | 10 ms | **D2 accelerator candidate**: 8–152 with gas pressed and 0–8 without; 0 in decel fuel cut, about 53 in EV cruise. Confirm with a pedal sweep. |
| 0x13F | 10 ms | D1D2 and D3D4: signed, torque/load-like (−304…666 and −337…672 raw). They are sometimes positive under fuel cut, so a link to IMA 0x12F is unproven. D5/D6 change only sporadically. |
| 0x143 | 4 B, 10 ms | Const. |
| 0x158 | 10 ms | **D1D2 vehicle speed × 0.01 km/h** ✔. **D5D6 vehicle speed 2** ✔. **D7 odometer, 10 m per step** ✔: 444 steps over 4,452 m. |
| 0x161 | 10 ms | D1 and D7 are rpm-like. D5/D6 change at standstill and auto-stop. |
| 0x164 | 10 ms | **D1 bit2 = handbrake** ✔: "Handbrake on" at 751 s, bit set at 751.8 s. D6D7 is speed-like at 0.00936 km/h per bit. |
| 0x166 | 4 B, 10 ms | From the BECM. D1 bits7–4 flags (const 0x10). D2D3 climbs from 4772 to 8856 over the drive; a BECM limit-function value, not SOC; meaning open. |
| 0x17C | 10 ms | **D3D4 engine rpm** ✔. **D5 bit0 brake switch** ✔: it matches the HDS brake light 99.6 % and the HDS brake bit 99.7 %. D5 bit7 is gas pressed, consistent with 0x13A. D1, D2 and D6 are always 0. |
| 0x18E | 3 B, 10 ms | D1 is 0–2. D2 unknown. |
| 0x191 | 7 B, 10 ms | **D1 bits0–3 = P/R/N/D** ✔: every narrated change matches within 1 s. Bit4 is probably S (D1 = 0x50). Bit5 = L on the HCH2 (Sondair, CR-Z forum); not yet seen on the ZE2. Bit6 means a forward range is selected. D3 bit7 is forward drive. D4D5 is ratio-like. |
| 0x1A4 | 20 ms | D3 is 0x10 or 0x30. D3 bit5 matches 0x1B0 D6 bit1: both are high for five short stationary periods, a narrower condition than standstill. |
| 0x1AA | 20 ms | **D6D7 brake pressure candidate**, read as one value: 103 every time the brake is off, median 160 and up to 523 with it on. Units unknown. D1/D2 are 0x7FFF. |
| 0x1B0 | 7 B, 20 ms | D6 is 1 or 3. See 0x1A4. |
| 0x1CF | 20 ms | **D1 charge/assist gauge** ✔, centred on 0x80. **D2 bits2:0 = dash battery bars (1–6)**, and **D2 bit5 = AUTO STOP lamp** ✔. **D6 dash display mode:** 0 auto-stop, 1 or 3 assist, 2 regen, 4 engine only, 5 charging. It matches the narration, but it is a display state: mode 5 has fuel cut in 45 % of samples. |
| 0x1D0 | 20 ms | **Four wheel speeds**, 15-bit × 0.01 km/h (opendbc) ✔. |
| 0x1DC | 4 B, 20 ms | **D2D3 engine rpm** ✔, an independent copy of 0x17C (about 0.5 rpm mean difference). D1 const 2. |
| 0x21E | 7 B, 40 ms | D3 is 50–52, temp-like. The rest is const. |
| 0x221 | 3 B, 40 ms | D1 is 49–53, temp-like. D2 const 0xFD. **D3 bit7 = ECON on** ✔: the input the PCM, CVT and BECM read; `0x320` follows it. |
| 0x294 | 40 ms | D1 is 0x08, 0x28 or 0x48. D6 is 89–92, temp-like. |
| 0x305, 0x374, 0x401, 0x428, 0x454, 0x6C1, 0x3D7, 0x143 | various | Const apart from the counter. |
| 0x309 | 100 ms | **D1D2 speed at 0.015 km/h per bit; D3 and D4 speed at 1.5 km/h per bit**, measured against 0x158. |
| 0x320 | 5 B, 100 ms | **D3 bit5 = ECON on, bit4 = ECON off** ✔: "ECON mode on" at 314 s, bit set at 315.6 s. |
| 0x324 | 100 ms | **D1 coolant temperature − 40 °C** ✔: the same raw byte as HDS 03 p52, 77–86 °C here. D2–D4 unknown. Not opendbc's CRUISE layout. |
| 0x377, 0x378, 0x384, 0x385, 0x386 | 100 ms | Several slow, temp-like bytes. 0x384 D2 varies widely. |
| 0x405 | 300 ms | D3 bit5 sets 0.3 s after the handbrake bit. Probably the handbrake warning lamp. |
| 0x40C | 300 ms | **Frame number in ASCII, multiplexed by D1:** index 1 holds "ZE2-12" and index 2 holds "12520", giving ZE2-1212520. |
| 0x465 | 300 ms | D7 is 1–3. |
| 18DA03F1 / 18DAF103 and 18DA04F1 / 18DAF104 | on demand | HDS diagnostics. See `hds_uds_decode.py`. |

## HDS data list ↔ where it lives

| HDS row | UDS (can2) | IMA-CAN (can1) |
|---|---|---|
| Motor speed (MCM) | 04 p50–51 | 0x111 D1D2 |
| Battery current | 03 p83–84 s16 × 0.01 A | Not broadcast; use 0x169 power ÷ 0x111 voltage |
| SOC | 03 p8 | 0x231 D3D4 × 0.01 % |
| Fuel Cut Req / ENG SPD UP REQ | Never toggled | Never toggled |
| IDLE STOP PERMIT | Always ON | Not found |
| Brake switch | 03 p136 bit2 | Not on IMA-CAN; F-CAN 0x17C D5 bit0 |
| Total battery voltage | 03 p85–86 × 0.01 V | Not broadcast |
| DC-DC target voltage | 03 p50–51 mV | Not found |
| Motor inverter voltage | 03 p121–122 × 0.01 V | 0x111 D3D4 |
| Target and actual torque | 03 p125/p127 s16 × 0.02 Nm | 0x115 D2D3 and 0x141 D5D6 |
| Battery temperatures 1–3 | 03 p99–104, s16 × 0.1 °C | 0x307 D2 |
| Battery temperature sensor 1–3 voltages | 03 p96–98 × 0.1 V | Not found |
| Motor inverter current | 03 p123–124 s16 × 0.01 A | Not found |
| Distance since DTC clear | 03 p57–58 km | Not found |
| Battery fan speed (inferred) | 03 p87–88 ÷ 4 rpm | Not found |
| HV insulation resistance (inferred) | 03 p90–91 kΩ | Not found |
| Battery module 1–7 voltages | 03, separate request `22 2011`: p7–13 × 0.1 V. Not read in this log | Not found |
| Battery module power | 03 p129–130 s16 W | 0x169 D1D2 |
| Amount of charge and discharge | 03 p132 s8 % | Not found |
| Coolant | 03 p52 − 40 °C | 0x17D D4; F-CAN 0x324 D1 |
| Throttle | 03 p54 raw | F-CAN 0x136 D4 |
| VSS | 03 p47 km/h | Not on IMA-CAN; F-CAN 0x158 |
| MCM power source voltage | 03 p48–49 mV | Not found |
| Possible max/min torque | 04 p29–30 u16 and p31–32 s16, × 0.01 Nm | 0x141 D1D2 and D3D4, × 0.02 Nm |
| Fuel cut (actual, not the request row) | 04 p28 bit0 | 0x17D D3 bit0 |
| DTCs | `19 02` replies from 03: pending P0A7F | – |
| Engine speed | 03 p45–46 ÷ 4 | 0x17D D1D2 |

**Evidence for the rows added on 2 Jan 2027** (this log, plus HDS polling a bench CR-Z MCM, J140/J120, with no battery or sensors):

- **Battery temperatures.** They rise smoothly from 19 to about 22 °C over the drive, and each sensor voltage steps from 2.7 to 2.6 V at the same 20.7–20.8 °C. With no sensors on the bench they read −40.0 °C and 4.9 V. Not matched to an HDS screen.
- **Inverter current.** r = 0.987 with battery current, and inverter volts × amps follows motor torque × speed (r = 0.984). Battery current is about 3.4 A higher, as expected if the DC-DC takes the difference.
- **Distance.** It steps 4 → 8 km, one step per 0.97–0.99 km of integrated speed.
- **Fan speed.** It spins up about 1 s after 03 p133 goes to 28 and settles near 1525 rpm. The name and the ÷ 4 are inferred: Peter Perkins's tool shows a fan near 1650 rpm.
- **Insulation resistance.** Steady at 498–500. The name and unit come only from Peter's crib sheet, which lists this item in kΩ.
- **Module voltages.** The scale is from Peter's crib sheet. On the bench the seven add up to 37.1 V against a pack reading of 37.7 V. J's car hasn't been asked for 2011 yet.
- **FF means no data** for vehicle speed (p47) and coolant (p52): that is what the bench MCM sends.

On the bench HDS polled `22 2001 2010 2012 2013 2020` and `22 2011 1181` from 03, and `22 2101 2112 2110 2113 2120` and `22 2111` from 04. 1181, 2110, 2111 and 2120 are not decoded.
