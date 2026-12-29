# PCM fuelling logic, verification, and the MITM + MCM-firmware route

9 Dec 2026. Inputs:
- The 19 PCM/CVT RWDs you uploaded, all decrypted and passing the sum-to-zero check.
- Your repo's 1 Dec synced CSVs, `events.csv` and `id_map.md`.
- `jamiejones85/honda-ima-reference`.

> **Correction (9 Dec, later):** the J-series analysis ([../firmware-j-series](../firmware-j-series/)) shows EV cruise needs about 15 permits, including an rpm window (target idle + 100 up to 3200, cal `0xDE7C`/`0xDE3C`). The low-speed exits at 1117–1157 rpm are consistent with that floor. The demand-driven exits seen elsewhere (J has held EV at 60 mph) must come from other permits, which aren't identified yet. `0x173` D1 bit 6 is the fuel-cut state-transition flag.

Addresses below refer to `37805-RBJ-3090` (PGM-FI) and `37806-RBJ-3090` (CVT) unless stated. Scripts are in this folder (`rwd.py` decrypts, `mbx2.py` traces CAN mailbox setup, `xref.py` finds RAM references, `dis.py` disassembles SH).

## 1. Verification

| Claim | Source | Check | Result |
|---|---|---|---|
| 19 IDs on IMA-CAN in three transmitter groups (PCM, MCM, CVT) | your repo | Mailbox setup tables in both images | **Confirmed exactly.** The PGM-FI CPU (fn `0x394d0`) transmits `0x115 0x12F 0x14B 0x14D 0x173 0x17D 0x24F 0x318 0x383`. It receives `0x111 0x141 0x169 0x179 0x231 0x261 0x307` (MCM) and `0x13D 0x147 0x41B` (CVT). The CVT CPU (fn `0x26c20`) transmits `0x13D 0x147 0x41B` and receives the PCM set plus **only `0x141` and `0x179`** from the MCM |
| CVT is a separate node | your repo | as above | **Confirmed.** It's a separate CPU with its own mailbox table, matching the third crystal |
| CVT reads `0x115/0x141/0x17D/0x318/0x179` | your repo | call sites `0x27d48`, `0x27fc8`, `0x286e2`, `0x2888a`, `0x2c590` | **Confirmed** |
| PCM F-CAN set | — | fn `0x3901c` | Transmits `0x136 0x13A 0x13F 0x17C 0x1CF 0x1DC 0x320 0x324 0x384 0x385 0x3D7 0x40C 0x454 0x465 0x6C1`. Receives `0x143 0x161 0x164 0x166 0x191 0x1A4 0x1AA 0x1D0 0x21E 0x221 0x294`. **The dash IMA gauge `0x1CF` comes from the PCM, and the PCM also receives the IMA battery's F-CAN `0x143/0x166`** |
| `0x141` = max / min / actual torque | both | PCM decoder `0x3eb68` | **Confirmed.** B0B1 → `FFFF4634`, B2B3 → `FFFF4636`, B4B5 → `FFFF4632`, B6 bits 5..0 → inverted flags at `FFFF6D54`. **On timeout all three are zeroed, so no assist is allowed** |
| `0x231` = SOC × 0.01 % | your repo | PCM decoder `0x3f286` | **Confirmed.** B2B3 is clamped 0..32767 → `FFFF4646`. B0 holds 7 status flags → `FFFF6D80`. B4B5 is a signed word → `FFFF4648` |
| `0x115` mode `0x21` = active | reference | your log has `0x40` in drive | **Still differs.** The reference was decoded from CR-Z. Use your log |
| `0x179` = discharge / charge limit at 10 W/LSB | reference | not in the synced CSVs (the raw logs are needed) | **Unverified** |
| EV cruise only at 51.7–72 % SOC | your repo | firmware, see §2 | **Explained** |
| Fuel resumes with 47–63 Nm of motor headroom | your repo | logs, see §2 | **Confirmed, and it points to an rpm limit, not a torque one** |

## 2. How the PCM decides on EV cruise

### 2.1 SOC bands (firmware, verified)

Routine `0x831e0` classifies the SOC from `0x231` into bands with hysteresis. Calibration is at `0x18286`, in 0.01 % units:

| Band byte `FFFF782E` | Enter at | Drop out below |
|---|---|---|
| 8 (high) | ≥ 80.00 % | 75.00 % |
| 4 (normal) | ≥ 50.00 % | 45.00 % |
| 2 (low) | ≥ 30.00 % | 25.01 % |
| 1 (very low) | otherwise | — |

A second classifier (`gbr+43`) uses 80/70 and 55/45. Consumers:
- `0x875bc`: band 0 or 1 disables a state at `FFFF78EC`.
- `0x590ec`: band 8 blocks a function, consistent with the regen/charge cut at high SOC.
- `0x86e16` / `0x871a4`: switch between two calibration tables (`0x19ca8` vs `0x19cd0`) based on a band flag.

**The table is byte-identical in all 14 PGM-FI images you sent** (A, L, P, Q, T, 3, 4 families, at three different addresses), so it's almost certainly the same on your J-series PCM.

### 2.2 The logs match the bands

| SOC reported in `0x231` | EV samples | Light-assist fuelled samples (5–40 Nm, 1000–1700 rpm, D) |
|---|---|---|
| 25–45 % (band 2) | **0** | 3 |
| 50–75 % (band 4) | **454** | 370 |

### 2.3 Entry and exit (raw can1 at 10 ms, re-done with the raw logs)

- **Entry.** Every EV episode starts from a decel fuel cut. The pedal is re-applied while the valves are still shut (all-cylinder idle, `0x173` D2 bit7). The PCM keeps the cut and asks the motor for +12 to +46 Nm.
- **Exit sequence, identical in all 9 moving exits:**
  1. About 0.34 s before fuel returns, `0x173` D1 steps `0x10 → 0x50 → 0x44`. Bit6 is set, which is the PCM deciding to leave cylinder idle.
  2. Then D1 goes to `0x04` and D2 bit7 clears.
  3. Then `0x14B` D1 and `0x17D` fuel cut clear, and injection (`0x14D` D2) returns 20 ms later.

  **`0x173` D1 bit6 is the PCM's "leave EV" decision, readable live 0.34 s ahead of the fuel.**
- **What triggers it: rising driver demand, not rpm.**
  - Correction to my earlier note: the EV ran at up to 1349–1533 rpm in several episodes without exiting, so it isn't an rpm ceiling. Rpm at the trigger (1117–1157) is consistent only because the CVT holds it there.
  - In 7 of 9 exits, `0x12F` A (the demand-like word) and the torque request were at **their highest so far in that episode** when bit6 set.
  - The threshold itself varies (`0x12F` A from 295 to 1892 raw) and doesn't follow voltage or SOC in a simple way. My best guess is that it depends on vehicle speed, which isn't on IMA-CAN. A log of both buses at once would settle it.
- The fuel-resume decision is internal to the PCM. Nothing the MCM sends was changing at the trigger: `0x141` max torque was flat and 25–35 Nm above the request.

## 3. What a MITM between the MCM and PCM can and can't do

The MITM sits on I-CAN at the MCM connector. It must forward to **both** the PCM and the CVT, because the CVT reads `0x141` and `0x179`.

| Lever | Frame | Effect | Confidence |
|---|---|---|---|
| Hold the reported SOC inside 50–75 % | `0x231` B2B3 (+ `0x307` copy) | Keeps SOC above the EV gate (50 % enter, 45 % stay, cal 0x1BD5E). The 25–45 % stretch of your drive would have qualified | **High** for eligibility. Risk: the PCM also uses SOC for its charge target, so the real Captur/BMS SOC must be managed separately or mapped honestly (e.g. 20–90 % real → 50–75 % reported) |
| Raise max available torque | `0x141` B0B1 | The PCM would request more. The stock MCM still clamps actual torque to its V × rpm table (10 kW) | Little gain without MCM calibration changes |
| Scale the torque request | `0x115` B1B2 to the MCM | Same: the MCM clamps it | Little gain alone |
| Longer EV cruise (demand exit) | none on I-CAN | The PCM leaves EV when driver demand passes a threshold, independent of the MCM frames | Needs a PCM calibration change (the 1 MB SH7058 image, same RWD tooling), not a MITM. A MITM can read `0x173` D1 bit6 as a 0.34 s warning |

## 4. "MCM firmware plus MITM" instead of a new logic board

- **Recalibrating, not rewriting, is realistic.** The RWD format, encryption and checksum are all known, and both reference repos decode the MCM images. Editing tables (assist/regen limits, BECM SOC and voltage windows) is achievable. Writing new V850/M32R code is not.
- **Gains available:**
  - DMCM assist table above 10 kW and regen beyond −14 kW, up to whatever the MPI and motor tolerate (no published rating).
  - The PCM side handled through MITM SOC banding.
- **The blocker is the BECM.** It sits in the same box and runs on the same crystal as the DMCM (all seven MCM IDs share −42.2 ppm). It measures the pack through NiMH taps, ISOC and TBATT. With the Captur pack you still need one of:
  - (a) analogue spoofing of those inputs, which is the parked option A board
  - (b) a BECM recalibration for a lithium 34S pack (OCV curve, cell limits, SOC model), where the M32R code still assumes 84 NiMH cells and its tap groups
  - (c) ~~intercept BECM→DMCM traffic~~ **ruled out: you confirmed the link stays inside the MCM**, which matches `0x19C` never appearing on the harness bus

  So this route removes the motor-control risk but still needs extra hardware or the hardest firmware work. It's not "no board".
- **My recommendation:** run the cheap MITM SOC experiment now on the stock car. It tests the theory and gains EV cruise today, with low risk because the NiMH BECM keeps protecting via `0x141`/`0x179`. With (c) ruled out, keep Open-sight as the Captur route. The extra chip on the battery side of the CR-Z board is worth photographing: if it's the M32R that runs `1K101`, that's the chip a BECM recalibration would target.

## 5. What I need from you / next captures

1. **Installed Program IDs from HDS** for PGM-FI `37805`, CVT `37806`, MCM `1K001` and BECM `1K101`. None of the uploaded PCM images is a J-series. The SOC table is identical across all of them, but rpm and exit calibrations may not be.
2. **The raw `can1`/`can2` SavvyCAN logs** (about 200 MB, from `~/Desktop/Insight`). The synced CSVs drop `0x179`, `0x12F`, `0x14B`, `0x173` D6D7 and `0x13D`, which are needed to separate the rpm exit from a voltage or CVT-ratio exit.
3. **Resolver offset from HDS**, as you planned.
4. **Targeted drive:** EV cruise attempts at 20, 30, 40 and 50 km/h with steady pedal, logging IMA-CAN and F-CAN at the same time (the logger's second bus needs to work).
5. **Donor IPU:** count the MCUs and CAN transceivers on the MCM board and check whether the BECM↔DMCM link leaves the board.

## 6. Reference repo re-check (commit `e3d704c`, 12:56 today)

New in the reference:
- PCM and CVT CAN tables
- UDS addresses: PCM `0x11` (1 MB) / `0x0E` (2 MB combined); CVT `0x1D`
- CPU IDs: 1 MB PCM is SH7058, CVT is SH7055
- `0x115` / `0x17D` TX builder notes (2 MB `A030`)
- `0x318` every 10 cycles, `0x24F` every 4

How it compares:
- **The CVT table matches my trace exactly.**
- **Its PCM table is for the 2 MB combined PCM+CVT** (`A030`), which only transmits `0x115 0x17D 0x318 0x24F` on I-CAN. **Your car has a separate CVT node and transmits nine PCM IDs on I-CAN**, which matches my trace of the 1 MB `3090`. So your car is on the 1 MB SH7058 family, and its J-series ID should be checked against that family.
- **Nothing in the reference covers the SOC bands or the EV state machine.** §2 is new.
