# J-series firmware and Peter Perkins' IMAC&C: findings (9 Dec 2026)

This analysis covers the JDM RBJ images for each module:

| Module | Part no. | Images |
|---|---|---|
| PCM | 37805 | J580, J680, 3150, 3160, J040 |
| CVT | 37806 | J590, J690, J780, 3150, 3160, 3170 |
| DMCM | 1K001 | J040, J540 |
| BECM | 1K101 | J060, J550, J630 |

It also covers Peter Perkins' CR-Z forum material, which includes the IMAC&C source, the OBDIIC&C crib sheet, the checksum thread and HCH2 CAN captures. Firmware binaries and forum PDFs are not committed.

| Report | Covers |
|---|---|
| [pcm-cvt.md](pcm-cvt.md) | Image equivalence, PCM torque clamps, EV-cruise hold conditions, CVT input-torque use, what a replacement MCM must send |
| [cvt-torque-path.md](cvt-torque-path.md) | CVT input-torque estimate (engine map + max of 0x141 actual / 0x115 request + 1–8 %), what makes it fall back to a fixed motor torque map, the 0x13D B5B6 ceiling (8750 ≈ 175 Nm), why spoofing the CVT adds no power, control rules for more IMA torque |
| [mcm-dmcm-becm.md](mcm-dmcm-becm.md) | BECM gateway architecture, the BECM↔DMCM and helper-chip serial links, BECM allowance and voltage tables, DMCM voltage sense and power tables |
| [dcdc-mpi-serial-links.md](dcdc-mpi-serial-links.md) | DC-DC (A25/A26) and MPI (C20) serial links: baud, frames, faults, what happens when they stop, wiring |
| [peter-perkins-imacc.md](peter-perkins-imacc.md) | What IMAC&C does byte by byte, reported results, OBDIIC&C, the checksum, cross-check against our ZE2 decode |
| **[ima-control-overview.md](ima-control-overview.md)** | **Start here:** the complete EV and assist/regen picture, and the levers for MITM, BECM replacement, Open-sight and PCM reflash |
| [ev-full.md](ev-full.md), [ev-permits.md](ev-permits.md) | EV state machine, every permit, pedal exit, log validation |
| [ev-cruise-slider.md](ev-cruise-slider.md) | Slider-driven EV cruise with the pedal at rest: coast fuel-cut limits, no PCM torque-mismatch DTC, CVT coast ratio, `0x115` substitution plan |
| [econ-button.md](econ-button.md) | What the ECON button changes in the PCM, CVT and battery ECU |
| [pcm-maps.md](pcm-maps.md) | PCM torque modes, demand chain, assist/regen maps and limits |
| [mcm-limits.md](mcm-limits.md) | DMCM `0x141` chain (car matches J040), `0x261` from the BECM, current clamps |
| [crz-mcm-comparison.md](crz-mcm-comparison.md) | CR-Z MCM (J140 + J120, the bench spare) against the Insight versions: limits, CAN, internal link |
| [motor-model.md](motor-model.md) | IMA motor constants, torque and power limits at 130 V, back-EMF |
| [torque-power-rpm-full-system.md](torque-power-rpm-full-system.md) | Cross-ECU torque, power and rpm limits, the EV table selection and road-slope signal, and the state of the patch sets |
| `scripts/` | Disassemblers (SH, V850, M32R subsets) and table and xref tools used above |

Confidence: **verified** means read from code or data. **Inferred** means the physical meaning is a judgement.

## Headlines

1. **The BECM is the MCM's I-CAN gateway; the DMCM isn't on I-CAN** (verified).
   - The DMCM only talks F-CAN.
   - It exchanges I-CAN content with the BECM in a 60-byte UART frame (8E1, DMA, 7-bit bytes, checksum (0x100−Σ)&0x7F).
   - The BECM re-checksums and transmits `0x111`, `0x141`, `0x169`, `0x179`, `0x231`, `0x261` and `0x307`. That's why all seven share one crystal.
   - **Consequence: replacing just the BECM keeps Honda's motor control** (DMCM) while the replacement board owns the pack, the allowances and the CAN to the PCM.
2. **The isolated helper chip sends 7 block voltages** as 12-bit values in a 25-byte frame on BECM SIO0, 8E1 (verified). That's 7 blocks × 12 cells = 84.
3. **BECM allowances** (verified tables):
   - Discharge peaks at 9.5 / 12 / 13 kW by temperature, and is 0 at SOC ≤ 22 %.
   - Charge peaks at −8.7 / −10 / −10.7 kW, and is 0 at SOC ≥ 80 %.
   - The upper cell limit is 1.685–2.0 V/cell, about 141–168 V for the pack.
   - These allowances are sent to the DMCM and PCM in `0x179` B0–B3. **`0x179` is the BECM power-limit frame.** HCH2 data agrees: −14.2 / +10.1 kW.
4. **DMCM** (verified):
   - The DC link is read over a serial stream at about 10.4 kbps (V = raw × 0.254 + 10, full scale about 530 V). So the sense path isn't what sets the ~170 V ceiling.
   - Power derates below 73.8 V and is zero at or below 50 V.
   - No high-voltage trip was found.
   - Assist is 10 kW at 95 V and above; regen is −14 kW at 134.4 V and above.
   - The overspeed trip is 6800 rpm.
   - There's no calibration equivalent of the G1 "current hack". Power is bounded by the DMCM table, then the BECM allowances, then the cell-voltage controllers.
5. **PCM torque clamp** (verified, `0x8219C`):
   - Assist ceiling = min(PCM assist map, `0x261` B0B1, `0x141` B0B1).
   - Regen floor = max(PCM regen map, `0x261` B2B3, `0x141` B2B3).
   - The EV motor target is clamped the same way.
   - The PCM's own maps cap the request regardless of what the MCM reports.
6. **EV cruise** (full detail in [ima-control-overview.md](ima-control-overview.md)): the pedal exit is driver demand above an EV power budget (normally table 1BE80: 3 kW above 50 km/h on 3150 up to 70 % SOC; 1BE6C at high SOC on a descent), and there's no upper speed limit. It also needs about 15 permits at once. One is an rpm window from about target idle + 100 (minimum 1000/950, cal `0xDE7C`) up to 3200/3000. It's one condition among many, not *the* exit: J has held EV at 60 mph on a light throttle, well inside the window. The demand-side exit is probably among the unidentified permits (`45BA` ≥ 4390, the CVT permit in `0x13D` B4 b5, `7136`/`7139`/`713C`).
   - Logged exits were at 1117–1157 rpm.
   - EV ran up to 1533 rpm without exiting, so it's a floor, not a ceiling.
   - Other permits: rpm < 3200/3000, a word ≥ 3000/2500 (possibly speed in 0.01 km/h, so 30/25 km/h), and motor target > 0.
   - None of these come from the MCM. Only a PCM calibration change moves them.
7. **The CVT uses actual torque only.** It takes the larger of |`0x141` B4B5 actual| and |`0x115` request| and adds a margin into its input-torque estimate. That estimate is almost certainly what sets belt clamping (inferred).
   - Delivering more than both figures under-clamps the belt.
   - The J-series CVT also checks `0x179` B2B3 ≥ 1500.
8. **PCM fault latch.** After 20 bad frames or a timeout, the PCM latches all MCM values to zero until the next power-up. A replacement must send all seven frames with valid checksums and live counters.
9. **SOC band table** (80/75, 50/45, 30/25) and the EV rpm calibrations are identical in every PCM image. PCM 3150/3160 have the same code as 3090. J580/J680 is a relocated build.
10. **Peter Perkins' IMAC&C** sits between the PCM and MCM on the IPU (rear) side.
    - It rewrites only `0x115` while a button is held: mode forced to 0x40, torque ramped to the ±81.9 Nm it allows.
    - No interlocks; no SOC forcing on CAN. OBDIIC&C forces SOC over diagnostics (SecurityAccess $69).
    - Reported CR-Z: assist 124 A peak, then about 109 A; regen 95 A, against about 50 A stock.
    - HCH2 (Sondair): torque injected during cruise kept fuel cut and the valves closed up to 40 mph. An offset on `0x169` biased background charging.
    - Peter says the ZE2's IMA is identical to the CR-Z ZF1's.
11. **Checksum.** Every HCH2 and CR-Z frame passes our Honda nibble checksum, with the counter in bits 5:4.

## Still open

- PCM assist/regen map contents (`0x16Fxx–0x182xx`).
- What PCM words `4B52` (possibly speed), `45BA` and the idle-target words are.
- DMCM phase-current scaling and over-current trip.
- Exact baud rates.
- The DC-DC (SCIMD/SCIDM) link. BECM SIO3, with 12-byte 8E1 frames, is a candidate.
- A J040 (2 MB) routine map.
- The installed Program IDs on J's car, from HDS.
