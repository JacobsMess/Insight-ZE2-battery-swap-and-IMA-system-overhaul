# IMA reference findings: what they unlock

9 Dec 2026. Sources: your repo `analysis/ima-firmware/` (commits 76c34fa..49797df, today), `analysis/drive-logs-2026-12-01/id_map.md` + `ima_can.dbc`, and `jamiejones85/honda-ima-reference` (`HONDA_IMA_REFERENCE.md`, `diag_tools/`). Read-only review, nothing changed.

## 1. What is now known, and how far to trust it on a ZE2

The reference is decoded mostly from **CR-Z** binaries (A220/A720 lithium, A110 NiMH), with Insight **A040** for some tables. Your car is J540-family. Where it disagrees with your own logs, your logs win.

| Item | Reference says | Your 1 Dec logs say | Verdict |
|---|---|---|---|
| Honda 4-bit checksum + 2-bit counter | Firmware-verified in both ECUs | Invariant passes on all frame types | **Solid** |
| `0x115` torque request | B1..B2 s16 BE, 0.02 Nm, + = assist | Same (your "D2D3") | **Solid** |
| `0x115` mode / enable | B0 `0x21` = active torque; B5 bit0 = enable | B0 `0x40` in drive, `0x21` at restart; B5 bit0 tracks engine running | **Differs.** Insight mode semantics aren't the CR-Z ones |
| `0x141` | three s16 words | max avail / min avail / actual, 0.02 Nm | **Solid** |
| `0x111` | flag + 15-bit word, s16 word | motor rpm, HV DC × 0.01 V | **Solid** |
| `0x17D` | rpm, 7 status bits in B2, temp+40 in B3 | rpm, fuel cut = B2 bit0, coolant | **Solid** |
| `0x179` | discharge / charge limit, 10 W/LSB (lithium) | D1D2 −7180..−8522, slow steps | **Differs.** Insight tables are 1 W/LSB, so D1D2 is very likely the **regen limit in W** (−7.2 to −8.5 kW, inside the −10 kW map). Field order also looks swapped vs lithium. Unverified |
| `0x169` | lithium-only, Insight DMCM ignores it | Present at 10 ms, D1D2 = battery power W; J540 registers it | **Reference wrong for your car** |
| DMCM envelope (Insight A040) | Assist 8.31 kW @ 84 V, **10.0 kW @ 111.7–134.4 V**; regen −10.1 to −14 kW; 90–6300 rpm; FW voltage axis 0–170 V | 8.36 kW measured vs 8.34 kW predicted from J540 at the sagged bus voltage | **Confirmed as the active clamp at peak** |
| BECM (Insight NiMH) | Cell floor 1.000 V (84 V pack); upper 1.674–2.0 V/cell (140.6–168 V); OCV 1.228–1.484 V/cell (103–125 V); charge 0 W at ≥80% SOC | consistent with your SOC/limit behaviour | Good working values |
| Motor / FOC | MTPA Id/Iq vs torque, 100 Nm clamp, ~195 A peak phase current, FW current up to 134 A @ 84 V / 6300 rpm | 0x141 advertises ~78–80 Nm max on your car | CR-Z motor numbers; **Insight equivalents still need extracting from J540** |
| Diagnostics | UDS `0x18DA03F1` (BECM) / `0x18DA04F1` (DMCM), DTC read/clear tools | your HDS decode uses the same modules | Usable now |
| Firmware packaging | RWD decrypt formula, sum-to-zero checksum, V850 DMCM / M32R BECM | matches your inventory | A modified calibration can be packaged **in principle** |

**Still open:** BECM TX `0x231 / 0x261 / 0x307`, DMCM `0x19C / 0x143`, F-CAN `0x143 / 0x166` contents (this is where pack V / SOC to PCM and dash probably live); resolver offset; Insight motor MTPA tables; PCM fuel-resume logic.

**Do not run `motor_control.py` on the car as-is.** It uses the CR-Z mode byte (`0x21`) and lithium `0x179` / `0x169` encodings, which don't match your logs (you already noted this in the repo).

## 2. Path A: Open-sight board (custom MCM)

**What it unblocks**

- **The CAN contract is essentially closed.** Board must consume `0x115 / 0x17D / 0x318` and emit the DMCM set (`0x111 / 0x141 / 0x143 / 0x19C`) plus the BECM set (`0x169 / 0x179 / 0x231 / 0x261 / 0x307`, F-CAN `0x143 / 0x166`). With checksum/counter verified, the firmware module can be written now.
- **Test oracle for free.** Regenerate `0x111 / 0x141 / 0x169` from the decoded values in your 1 Dec logs and diff byte-for-byte. Unlabelled bytes: replay the captured constants.
- **No control strategy to invent.** The PCM keeps deciding. The board honours `0x115` torque, clamps to min(own motor map, Captur BMS limit) and reports that clamp in `0x141` max/min. That one frame is how the PCM learns your limits.
- **OI parameter seeds.** Stock tables bound the target: ~78–80 Nm max torque on your car, phase current in the ~190 A region, field-weakening up to ~134 A at 6300 rpm, 90–6300 rpm envelope. Pull the J540 equivalents rather than using CR-Z values.
- **Voltage.** Honda calibrated the Insight DMCM up to 134.4 V (assist) and 170 V (FW axis). The 34S Captur (~120–140 V) fits that range, which supports 34S. This does not prove the MPI's IGBT or capacitor ratings.

**Risks**

- The biggest one hasn't changed: FOC on the stock MPI (gate interface, current-sensor scaling, resolver offset). The reference doesn't help with the resolver.
- Unknown status bits in `0x141 / 0x143 / 0x19C` can trip the IMA lamp. Copy the captured values until they're decoded.

## 3. Path B: improve the stock IMA (less invasive)

**Key finding:** at peak, the limit is the DMCM's voltage × rpm assist table. Full 10 kW needs ≥111.7 V **under load**, but your NiMH sags to 80–91 V, which puts you in the 8.3 kW column. Regen goes up to −14 kW at 134 V. **Most of the gain available on stock firmware comes from a stiffer pack, not from software.**

| Option | Gain | Catch |
|---|---|---|
| B1. J060 BECM update + clear P0A7F | Fewer SOC corrections | Maps identical to J040, so no extra power (your finding) |
| B2. Captur pack behind the stock MCM via a "BECM gateway" | Full 10 kW / −14 kW columns, no motor-control work | **The BECM (1K101) is in the same box as the DMCM.** Your pin map puts VHB taps, ISOC and TBATT on MCM connectors, so `0x179 / 0x169` come from inside the box. A clean gateway only works if DMCM↔BECM I-CAN leaves the box through the harness and can be split. Otherwise you're back to option A spoofing, now with known numbers: the BECM expects 103–125 V OCV, cuts charge at ≥80% SOC, and P1575 trips if pack and inverter voltage differ by >10 V for 2 s. A 120–140 V pack reads as overcharged. Scaling the taps to hide that trips P1575. This is the hidden logic that parked option A |
| B3. Reflash BECM calibration for lithium (OCV, cell limits, SOC window) | Makes B2 work without spoofing | M32R code assumes 84 NiMH cells, tap groups and SOC-reset behaviour. Format and checksum are known, but this is real RE effort and carries brick risk |
| B4. Reflash DMCM assist/regen tables above 10 / 14 kW | More power | No published MPI or motor rating. The BECM `0x179` limit still caps it. Needs a recovery path before flashing |
| B5. Longer electric cruise | — | Your data shows fuel resumes with 47–63 Nm of motor headroom, so neither IMA ECU ends EV cruise. That's PCM (`37805`) logic, the hardest RE target. Park it unless it's the actual goal |

## 4. Recommendation

- The findings make **Path A cheaper** (the CAN side is basically specified, and there's a log-replay test oracle) and **Path B's ceiling clearer** (10 kW stock, gated mainly by pack voltage sag; the Captur pack fights the in-box BECM).
- For the Captur swap, **stay on Open-sight**. Before ruling out B2, do one probe: with the MCM powered and the PCM unplugged, check whether DMCM `0x111 / 0x141` and BECM `0x179` still appear on the A8/A9 I-CAN pins and whether the bus is split inside the box. If it is split, a BECM-only gateway becomes a serious low-risk alternative that keeps Honda's motor control.
- Next steps, in order:
  1. Decode the remaining BECM/DMCM frames from the 1 Dec logs.
  2. Verify `0x179` scaling and field order against the HDS limit PIDs.
  3. Write the Honda IMA CAN module with replay tests.
  4. Extract the J540 motor tables to seed OI.
