# Tuned Honda MCM: design

Option 1: keep Honda's MCM, inverter (MPI), motor and wiring. Change the limits inside the MCM and take battery data from the new pack's own BMS over CAN.

**Design only.** No value here has run on a bench or a car, and nothing is to be flashed from this document. How to load the MCM is outside its scope.

**Main choice:** patch Honda's two programs instead of writing two new ones, because their motor control, PCM link, contactor sequence and safety checks already work, and only the battery inputs and limits need to change.

| Tag | Meaning |
|---|---|
| **[V]** | Confirmed: read in the firmware, or measured |
| **[I]** | Inferred or calculated |
| **[?]** | Unknown, must be measured or traced |

"Stock" values are [V]. "Proposed" values are [I] starting points. The code and value files are in [`firmware/tuned-mcm`](../firmware/tuned-mcm). Addresses are for BECM `1K101-RBJ-J060`, DMCM `1K001-RBJ-J040` and PCM `37805-RBJ-3150`. **Read the versions in the car first**: other versions use other addresses. `analysis/firmware-j-series/scripts/tuned_mcm.py` checks the stock values and prints the calculated tables.

## 1. Summary

| | 34S pack | 68S Captur |
|---|---|---|
| Voltage, 3.10 to 4.20 V/cell | 105 to 143 V | 211 to 286 V |
| Inverter | Stock MPI | MPI with 33k across its 13k sense resistor (untested) |
| DC-DC | Honda's | Separate; Honda's is disconnected |
| BECM patch | Yes | Yes |
| DMCM change | None needed | Voltage scale, power map, angle limits |
| PCM change | Optional | Needed for more than about 13 kW |
| Assist at the shaft | Stock, about 10 kW; 12 kW optional [I] | About 24 kW near full, 15 kW from 240 V resting [I] |
| Regen | Stock limits at first | Stock limits at first |
| Main blockers | Car's ECU versions, sensor range | Those, plus MPI trip, capacitor and IGBT ratings |

**Build 34S first.** It proves the translator, the BECM patch and the fault behaviour with the inverter inside its stock voltage range. The 68S build then changes limits, not the method.

## 2. How it fits together

```
pack BMS --(its own CAN)--> translator (ESP32, 2 CAN) --(IMA-CAN, 0x3A0-0x3A3)--> BECM --0x179, 0x169, 0x231--> PCM
                                                                                     \--internal serial link--> DMCM --> MPI
```

- **Translator:** one small program per pack type, all sending the same messages. The existing logger board (ESP32 plus MCP2515) has the two CAN controllers. A new pack then needs a new translator program, not new MCM firmware, if its series count matches the build.
- **Why not the cell taps:** the BECM measures NiMH blocks of 7 cells and allows 19.00 V per block [V]. A 34S pack at 4.05 V/cell is 19.67 V per seventh. A 68S pack is double that and would damage the inputs. Leave the taps and the E plug off the new pack.
- **Keep Honda's current sensor.** The pack cable must still pass through it. The BECM uses it every 10 ms for `0x169`, while the Captur's current is only read about every 80 ms. Its full-scale range is [?].

### Bus

The messages go on **IMA-CAN, 500 kbit/s**. The BECM already listens there, and the MCM has no third CAN bus.

| Check | Result |
|---|---|
| IMA-CAN load, 1 Dec logs | 28 to 34 %, 19 IDs [V] |
| Added by this set | about 111 frames/s, about 3 % [I] |
| ID clash | `0x3A0` to `0x3A4` unused on both logged buses and in our own designs [V]. Not checked at key-on, key-off or with HDS connected [?] |
| Priority | Below every Honda frame except `0x41B`, so Honda's control frames go first [V] |
| Room in the BECM | Its table takes 16 IDs on this bus and uses 11 [V] |
| Termination | The translator adds no 120 ohm resistor |

The VCU can use the same frames on its private bus. It already reads the Captur directly, so it needs the translator only for other packs.

## 3. Standard pack messages

DBC: [`pack_can.dbc`](../analysis/firmware-j-series/pack_can.dbc). All frames are 8 bytes, high byte first. In every frame:

- **B6 low nibble:** counter, 0 to 15, up by one per frame.
- **B7:** CRC-8 SAE J1850 (polynomial 0x1D, start 0xFF, final XOR 0xFF) over the ID as two bytes, then B0 to B6.
- **All bits set** (`FFFF` or `FF`): value not available. For current, use the "current valid" bit.

| ID | Period | B0–1 | B2–3 | B4 | B5 | B6 high nibble |
|---|---|---|---|---|---|---|
| `0x3A0` PACK_FAST | 20 ms | Pack voltage, 0.01 V | Current, 0.1 A signed, + = discharge | SOC high byte, 0.01 % | SOC low byte | Contactor state |
| `0x3A1` PACK_LIMITS | 20 ms | Discharge limit, 10 W | Charge limit, 10 W, positive | Flags | Faults | 0 |
| `0x3A2` PACK_CELLS | 100 ms | Lowest cell, mV | Highest cell, mV | Coldest, °C + 40 | Hottest, °C + 40 | 0 |
| `0x3A3` PACK_ID | 1 s | B0 version = 1, B1 series cells | Capacity, 0.01 Ah | Health, % | Pack type | 0 |

`0x3A4` is reserved for a close/open command to packs that drive their own contactors. Not built until a pack needs it.

| Bit | `0x3A1` B4 flags | `0x3A1` B5 faults |
|---|---|---|
| 0 | Discharge allowed | Cell too high |
| 1 | Charge allowed | Cell too low |
| 2 | Zero torque requested | Too hot |
| 3 | Contactors to open | Too cold |
| 4 | Interlock closed | Over-current |
| 5 | Insulation OK | BMS internal or sensor fault |
| 6 | Insulation is monitored | BMS data lost |
| 7 | Current valid | Contactor welded |

Contactor state: 0 starting, 1 open, 2 precharging, 3 closed, 4 opening, 5 fault, 15 not monitored.

Example, 68S at 250.0 V, 40.0 A discharge, 55 % SOC, 21 kW out and 10 kW in allowed:

```
3A0  61 A8 01 90 15 7C 35 BA
3A1  08 34 03 E8 93 00 05 00
3A2  0E 54 0E 64 3A 3D 01 F8
3A3  01 44 01 F4 5A 02 00 AC
```

**Translator rules**

1. Never repeat old data as new. If the pack's fast data stops, stop sending `0x3A0`. If cell data is over 500 ms old or a limit over 2 s old, stop that frame.
2. Send the pack's real limits. Tapers and driving modes are applied in the BECM.
3. If a BMS gives no limits, calculate them from cell voltage and temperature using section 5, and never above the cell maker's rating.
4. Do not send "insulation OK" unless something measures it.

The MCM accepts a frame only if the CRC is right and the counter moved. It refuses to close the contactors if the version or series count does not match its build.

## 4. Values

### 4.1 Battery side (BECM, J060)

| Address | What it does | Stock | 34S | 68S |
|---|---|---:|---:|---:|
| `0x12270` | Pack over-voltage | 134.40 V | 141.0 V | 284 V |
| `0x12268` | Pack under-voltage | 84.00 V | 105.4 V | 210.8 V |
| `0x10B18` | Pack against inverter voltage, for 2 s | 10.00 V | Keep | 20 V |
| `0x10B1C`, `1E` | Voltage window for that check | 138 / 44 V | 145 / 44 V | 295 / 88 V |
| `0x1068A`, `8C` | Precharge finished, difference | 8.01 V | Keep | 12 V |
| `0x10680` | Precharge time window | 21 counts, probably 10 ms each [I] | Keep | Longer; set after measuring |
| `0x1066E` | Upper limit, diagnosis `0x27` | 165 V | Keep | 300 V |
| `0x10694` | DC link permitted | 165 V | Keep | 300 V |
| `0x10B9C` | Sets a contactor-logic flag at high voltage with the inverter off | 134.40 V | 141 V | 290 V |
| `0x10B56`, `58` | Diagnosis `0x29`, exact meaning [?] | 134.4 / 84 V | Trace first | Trace first |
| `0x106AC`, `AE` | DC-DC voltage check | 136.3 / 86.7 V | 143 / 86.7 V | Off, no Honda DC-DC |
| `0x10334`, `0x10354` | Block voltage limits | 19.00 / 10.95 V | Bypass, use `0x3A2` | Same |
| `0x102B0` to `0x10314` | NiMH power maps | 9.5 to 13 kW out, 8.7 to 10.7 kW in | Replace with `0x3A1` | Same |
| `0x10BC2`, `C4` | Forced discharge at high SOC | 74 / 70 % | Off | Off |
| `0x104B4` | Capacity used for SOC | 3.25 Ah | Unused, SOC from `0x3A0` | Same |
| `0x123B0`, `B2` | Torque request clamp | ±100 Nm | Keep | Keep |

The pack over-voltage limit is a backstop. The cell limits in section 5 act first. Stock 134.4 V is only 3.95 V/cell on a 34S pack, so an unpatched BECM would cut off the top of the charge.

**What the patch replaces**

| Job | Honda code | New source |
|---|---|---|
| Pack voltage | `0x208B8`, `0x2099C` | `0x3A0`, checked against the inverter voltage |
| SOC | `0x300BC`, result `0x808DE6` | `0x3A0` through the map in section 5 |
| Limits | `0x1E8D4`, `0x1E78C` | `0x3A1` after tapers |
| Cell and temperature faults | Block and NiMH checks | `0x3A2` and the fault bits |
| Ready to close | Flag `0x80593D`, state machine `0x30B70` | Same flag, also needs fresh `0x3A0` to `0x3A3` |
| Torque relay | `0x50B80` | Same relay, with a clamp added |

- **Torque clamp.** The DMCM ignores `0x179`, and in drive it is the PCM that obeys it [V]. The BECM relays the PCM's `0x115` torque request to the DMCM [V], so it can cut that request itself. This is the backstop if the PCM does not reduce torque in time.
- **Memory.** The patch should fit in J060. See the next table.
- **16-bit limits.** Power words stop at 32,767 W, so clamp at 32,000. Voltage words of 0.01 V stop at 327.67 V, so clamp at 327 V.

**Spare memory in the BECM, J060**

| Memory | Spare | Evidence |
|---|---:|---|
| RAM | 1,372 bytes, `0x808814` to `0x808D6F` | No code or pointer refers to it, and Honda's own RAM test skips exactly this block [V] |
| Program, blank | 3,400 bytes, `0x5F2B4` to `0x5FFFB` | All `FF` [V] |
| Program, reusable | 16,908 bytes, `0x2BBBC` to `0x2FDC7` | The old SOC code. Only three calls enter it, at `0x300DC`, `0x3020C` and `0x30210`, and no pointers [V] |
| Stack | 2,048 bytes, `0x809800` to `0x809FFF` | Deepest normal path about 420 bytes, deepest interrupt about 240 [I]. Leave it alone |

- **What the patch needs:** the new logic uses 104 bytes of RAM. About 3 to 6 KB of program [I, until it is compiled for this chip]. The blank space alone may be too small, so plan to reuse the SOC code.
- The patch must clear its own RAM at start-up, because Honda's start-up skips that block. Honda's RAM test does not cover it either, so check the patch's values for corruption.
- Other code still reads the SOC results, so the patch must keep writing them.
- Two 4 KB areas (`0x805947` and `0x806957`) look empty but are diagnostic message buffers. Do not use them.
- The start-up program below `0x10000` is not in Honda's update files, so its RAM use is [?]. It should not matter once the main program runs.
- **This is for J060 only.** J550 has just 820 blank bytes and a different RAM layout, so repeat the check on the version in the car.

### 4.2 Motor side (DMCM, J040)

**34S: change nothing.** The stock limits already cover it.

| Address | What it does | Stock | 68S |
|---|---|---:|---:|
| `0x1A330` | Inverter voltage gain | 4259840 | 5895433 |
| `0x1A338`, `3C` | Inverter voltage offset | 2560 | 3543 |
| RAM `0x3FF4238`, `40`, `44` | Second copy of that scale, used at start-up | [?] | Must be scaled too; source not traced |
| `0x1A03C`, `40`, `44` | Under-voltage torque fade | 73.8 to 50 V | 205 to 185 V (52480, 47360, 52428) |
| `0x1890C`, `0x18924` | Assist power map and its voltage axis | Up to 134.4 V | Table below |
| `0x18B2A`, axis `0x18B10` | Upper voltage angle limit | Up to 134.4 V | Must be remade, see below |
| `0x18BEA`, axis `0x18B1C` | Lower voltage angle limit | Up to 134.4 V | Keep while regen stays stock |
| `0x1A076`, `78` | Absolute angle clamp | 4779 / −4551 | Keep |
| `0x18D14`, `16` | Torque clamp | ±100 Nm | Keep |
| `0x1A1E8` | High voltage present | 55 V | Trace before changing |
| Regen map | Regen power | −14 kW | Keep |
| Current tables, 6400 rpm overspeed | | | Keep |

The voltage gain assumes exactly 33k across 13k, a ratio of 1.384. **Use the ratio measured on the bench.** With it, the MPI reading tops out at 373 V.

**Assist map, 68S, watts at the shaft [I].** 90 % of the motor model, at most 180 A RMS, 100 Nm and 24 kW. The map has six voltage rows, matching these six.

| rpm | 180 V | 200 V | 220 V | 240 V | 260 V | 280 V |
|---:|---:|---:|---:|---:|---:|---:|
| 90 | 900 | 900 | 900 | 900 | 900 | 900 |
| 500 | 5200 | 5200 | 5200 | 5200 | 5200 | 5200 |
| 1000 | 9250 | 9250 | 9250 | 9250 | 9250 | 9250 |
| 1500 | 14100 | 14100 | 14100 | 14100 | 14100 | 14100 |
| 2000 | 17950 | 18850 | 18850 | 18850 | 18850 | 18850 |
| 2500 | 17400 | 19600 | 21900 | 23550 | 23550 | 23550 |
| 3000 | 17000 | 19150 | 21400 | 23650 | 24000 | 24000 |
| 3500 | 16750 | 18900 | 21150 | 23350 | 24000 | 24000 |
| 4000 | 16600 | 18650 | 20900 | 23000 | 24000 | 24000 |
| 4500 | 16350 | 18450 | 20550 | 22700 | 24000 | 24000 |
| 5000 | 16200 | 18200 | 20350 | 22450 | 24000 | 24000 |
| 5500 | 15950 | 18000 | 20050 | 22100 | 24000 | 24000 |
| 6000 | 15750 | 17750 | 19850 | 21850 | 23900 | 24000 |
| 6300 | 15850 | 17850 | 19900 | 21950 | 24000 | 24000 |

Start commissioning at 25 % of this table and raise it in steps.

**Voltage angle limits.** Raising the power map alone does not work. The DMCM reduces torque when its voltage angle passes these limits, and the 68S map passes them at every speed from 1000 rpm. Honda's own map stays inside them at every speed when checked the same way.

| rpm | Honda's map needs | Honda's limit | 24 kW needs | Proposed limit |
|---:|---:|---:|---:|---:|
| 1000 | 3868 | 4096 | 4218 | 4779 |
| 1500 | 3057 | 3641 | 4218 | 4779 |
| 2000 | 2446 | 2731 | 4218 | 4779 |
| 2500 | 2036 | 2731 | 3979 | 4580 |
| 3000 | 1740 | 2731 | 3498 | 4020 |
| 3500 | 1367 | 2276 | 3122 | 3590 |
| 4000 | 1158 | 2731 | 2821 | 3240 |
| 4500 | 987 | 2276 | 2573 | 2960 |
| 5000 | 848 | 1820 | 2368 | 2720 |
| 5500 | 735 | 1820 | 2190 | 2520 |
| 6000 | 641 | 1820 | 2036 | 2340 |

Units: 4096 = 90°. Proposed is 15 % above the need, capped at Honda's absolute clamp. These are model figures [I], so log the angle at each power step.

**Optional 34S raise to 12 kW** (`tuned_mcm.py` prints the rows). It also needs the angle limits at 1000 and 2000 rpm lifted slightly. Leave it until the stock-power 34S car has proved itself.

### 4.3 Engine ECU (PCM, 3150)

| Address | What it does | Stock | 34S | 68S |
|---|---|---:|---:|---:|
| `0x18338` | Discharge power clamp | 13 kW | 14 kW, optional | 28 kW |
| `0x1822C` | Assist power by rpm | 10 kW at 1500 to 3000, 7 kW at 6000 | Only with the 12 kW map | 24 kW from 3000 |
| `0x17E48` | Battery power axis; last three points all 14 kW | 14 / 14 / 14 kW | Keep | 14 / 20 / 28 kW |
| `0x17038`, `0x174E8`, `0x17998` | Efficiency maps on that axis | Last two rows spare | Keep | Fill the two spare rows |
| `0x1824C` | Torque clamp, 0.02 Nm units | ±100 Nm | Keep | Keep |
| `0x18372` | Regen power clamp | −10.7 kW | Keep | Keep at first |

The script prints model values for the two spare rows. The model is within about 6 % of Honda's 14 kW row at mid speeds and about 13 % low at 500 rpm. Replace it with logged data before relying on it.

The PCM uses pack voltage only as a map axis in the code labelled so far [V], so the real 68S voltage can be sent on `0x111`.

## 5. Behaviour

### Limits

Published limit = the lowest of: BMS limit, cell voltage taper, temperature taper, data-age ramp, driving mode.

| Condition | Discharge | Regen |
|---|---|---|
| Cell voltage taper | 100 % at 3.40 V to 0 at 3.10 V | 100 % at 3.95 V to 0 at 4.05 V |
| Hard cell limit | 3.00 V: open | 4.20 V: open |
| Hot | 100 % at 40 °C to 0 at 50 °C | Same |
| Too hot | 60 °C: open | 60 °C: open |
| Cold | Half below 0 °C | None below 5 °C |

- Use the lowest cell for discharge and the highest for regen.
- Limits fall at once and rise slowly, so the driver does not feel steps.
- Do not subtract DC-DC power. The PCM already does that from `0x231` [V].
- The PCM must see the new limit before the BECM clamps torque. Otherwise the engine does not make up the difference.

These are general lithium figures [I]. The pack maker's limits win where they are tighter.

### SOC shown to Honda's ECUs

| Real SOC | 20 % | 30 % | 35 % | 80 % | 90 % |
|---|---:|---:|---:|---:|---:|
| Sent on `0x231` and `0x307` | 24 % | 42 % | 52 % | 74 % | 80 % |

- Straight lines between points, moving at most 0.1 % per second.
- This keeps the car in Honda's normal assist and electric-cruise bands over 35 to 80 % real SOC.
- For the first tests send a fixed 36 %. At 36 % the PCM gives no assist above 30 km/h [V], which suits a first test.
- **Protection never uses this number.** It uses cell voltage, temperature and BMS limits.

### Performance, economy and control

| Mode | How it is chosen | Effect |
|---|---|---|
| Normal | Default | Full limits after tapers |
| Eco | Honda's ECON button, `0x221`, already received by the BECM [V] | Discharge limit 60 %, full regen |
| Reduced | Translator setting | Any lower limit, for testing or a tired pack |

No mode may exceed the BMS limit. Most of the economy gain comes from the bigger battery and full regen, not from a higher power limit.

### Lost data and faults

| Event | Action |
|---|---|
| `0x3A0` or `0x3A1` missing or bad for 100 ms | Ramp both limits down, reaching zero by 500 ms |
| Missing for 1 s, or `0x3A3` for 2.5 s | Zero torque, then the opening sequence |
| `0x3A2` missing for 0.5 s | Ramp both limits down, reaching zero and opening at 1 s |
| Data returns before opening | 1 s of good frames at zero torque, then ramp up |
| Three dropouts in one key cycle | Stay at zero until key-off |
| Pack voltage and inverter voltage disagree for 2 s | Zero torque, then open |
| Too hot, too cold or cell at taper end | Limit to zero, contactors stay closed |
| Hard cell limit, 60 °C, interlock, insulation fault, crash | Zero torque and open, see below |
| Welded contactor | Do not close at the next key-on |

Keep `0x179` B5 at 3 for faults that only cut the limits, because 6 puts the CVT into fallback [V]. All seven MCM frames must keep going, or the PCM latches a fault. The CVT sets an internal reason code when the `0x179` limit is under 1500 W; its effect is [?].

### Opening the contactors

The motor is fixed to the engine, so it generates whenever the engine turns. Opening at high rpm lets the inverter voltage climb to 240 to 308 V at 6,000 rpm [I]. That is far over a 34S system's normal range, and over the 155 V quoted for Honda's DC-DC.

1. Request zero torque.
2. Wait for current near zero, 500 ms at most.
3. Open only below about **2,700 rpm (34S)** or **4,000 rpm (68S)** [I].
4. Above that speed, hold closed at zero torque until the revs fall.
5. Do not wait for speed on a hard cell limit, 60 °C, interlock, insulation fault or crash.

Precharge has the same problem: revving during it lifts the inverter voltage. Do not close if the inverter is above the pack.

### Contactor wiring

- **34S with Honda's junction board:** no change.
- **Captur:** its coils share +12 V and are switched to ground. Honda's MCM outputs are believed to switch +12 V [I]. If so, the pack needs two small relays between them. Measure before wiring.

## 6. What needs measuring

| # | Measure or trace | Needed for | How |
|---|---|---|---|
| 1 | Exact MCM, PCM and CVT versions in the car | Both | Read by diagnostics |
| 2 | Repeat the spare memory check if the car's BECM is not J060 | Both | Firmware work, no car |
| 3 | Honda current sensor full-scale range | Both | Known current through the sensor |
| 4 | BMS current sign and scale under load | Both | Compare with a clamp meter |
| 5 | Contactor outputs: polarity and current | Both | Spare MCM or donor loom |
| 6 | IDs at key-on, key-off and with HDS | Both | Log both buses |
| 7 | Honda DC-DC upper limit | 34S | One claim of 155 V so far |
| 8 | MPI trip voltage and scale with 33k fitted | 68S | Steps in [the MPI review](ima-inverter-forum-review.md), under 60 V first |
| 9 | MPI capacitor and IGBT ratings | 68S | **No 68S pack on the MPI until known** |
| 10 | Precharge resistor and inverter capacitance | 68S | Meter, then a low-voltage charge curve |
| 11 | Source of the start-up voltage scale | 68S | Firmware work, no car |
| 12 | Motor insulation at 68S voltage | 68S | Insulation tester, motor disconnected |
| 13 | Captur limits when warm and near full | 68S | Log the BMS; charge limit has always read 35 kW |
| 14 | PCM efficiency above 14 kW | 68S | Logged power at steady speed |

## 7. Order of work

1. Translator on the bench, sending these frames from a recorded or live BMS. Check with the DBC.
2. Translator in the unmodified car, checking for bus errors and fault codes. Honda's ECUs should ignore the frames.
3. Firmware tracing: item 11, and item 2 if the BECM is not J060.
4. BECM patch written and tested on a PC against recorded frames, including every row of the lost-data table.
5. Bench test on the spare MCM, with no high voltage. It came from a CR-Z, so check its version first.
6. 34S car at 25 % limits, then up in steps.
7. 68S only after items 8 to 12 pass.

If the finished patch does not fit at step 4, move the tapers into the translator.
