# Honda IMA BECM (1K101) battery-interface RE — FINDINGS

Ian · ISN Analysis Node, 12 Dec 2026. Analysis of Damien's owned firmware pack only.
Labels: **[C]** confirmed from the binary · **[I]** inferred · **[H]** hypothesis · **[X]** public/community source.
Main reference image: **1K101-RBJ-J550** (Insight ZE2 BECM, NiMH). Cross-checked on 136 BECM images (script output in work/becm_family_can_sets.txt).

Scope: battery/BMS CAN only. No immobiliser, seed/key, UDS 0x27 or security code was opened or decoded (see section 9).

---

## 0. TL;DR

1. **CPU:** NiMH BECM = **Renesas M32R (big-endian)** [C]. DMCM = **Renesas V850 (little-endian)** [C]. **Li-ion BECM (CR-Z Li, Civic 2012-15, RTZ) is V850, not M32R** [C].
2. **Link:** on all 0x5A-format IMA cars (ZE2, Jazz/Fit GP1, Fit Shuttle/Freed, HCH2, CR-Z), the battery ECU talks to the car over **CAN**, not the old serial/MPCS link. It sits on **two buses**: **I-CAN** (private IMA bus: ECM ↔ MCM/BECM, 500 kbit/s [X]) and **F-CAN** (main powertrain bus) [C]. HCH1/ZE1/Accord-IMA (old 0x31 format) were not decoded.
3. **Key architecture finding [C]:** in the ZE2/Jazz/CR-Z-NiMH family the BECM (M32R) is **inside the MCM box and acts as the MCM's CAN gateway**. It transmits the motor ECU's frames 0x111/0x141 (and 0x143 on F-CAN) itself, and passes the ECM commands (0x115, 0x17D, 0x318) plus **its own limit frames 0x179/0x169** to the DMCM over a **private internal link** (Honda-style 7-bit framed serial [I]), not over the CAN wire.
   - Consequence: a man-in-the-middle on I-CAN that rewrites 0x179 changes what the **ECM** sees but **not what the DMCM gets**, because the DMCM receives 0x179/0x169 internally [C dataflow].
   - So on these cars you **cannot pull the BECM out and replace it with a CAN box** the way Betty does on a Prius. It is a chip on the MCM board, and the DMCM depends on it.
4. **HCH2 (Civic Hybrid 2006-11, RMX) is different [C]:** its BCM (1K101-RMX, diag address **0x01**) is a **separate CAN node** that *receives* the MCM's 0x111/0x19C on I-CAN. It sends the same battery frames (0x169/0x179/0x231/0x261/0x307) with the same byte structure as the ZE2 [C]. **This is the most "Betty-like" target: one battery box, its own CAN frames, removable.**
5. **One map covers many cars [C]:** 43 NiMH BECM images (all RBJ, RE0, RD2, R8K, CR-Z NiMH RTW-A0xx/A1xx/A5xx/A6xx/J0xx/J1xx/J5xx/J6xx/H530, RYS) register exactly the same CAN set. The 46 main HCH2 images share one second set. Li-ion BECMs add frames (0x1E2, 0x38A, 0x53E, 0x501, RX 0x201–0x204) [C presence].

---

## 1. RWD container decode

- Files are gzip → Honda RWD "0x5A" container: magic 5A 0D 0A, 6 length-prefixed header groups, then start (u32 BE), size (u32 BE), payload, u32 file sum [C]. Header 2 byte 0 = diagnostic address (CAN 18DAxxF1): BECM ZE2/CR-Z/Li **0x03**, HCH2 BCM **0x01**, DMCM **0x04** [C].
- The payload is a simple **per-byte substitution** built from the 3 "firmware key" bytes in header 5. It is a reflash-file obfuscation, not cryptography: each byte is pushed through x → ((x XOR k2) − k0 + k1) mod 256 for these files. The right order of the three steps is picked by checking that the part number string appears in the output [C]. Public method: bouletmarc/HondaReflashTool Class_RWD.cs [X]. I reimplemented it in scripts/rwd_decode.py.
- Several byte maps keep the ASCII part number intact (they differ only in bit 7). So the decoder scores candidates by common code/fill patterns. The first, naïve version picked wrong maps for RBJ-A530/A620 and RMX-J710; the scored version decodes all 136 images in the families checked [C].
- **Plaintext check [C]:** entropy about 5.8 bits/byte, ID strings readable (e.g. 1K101-RBJ-J550BECM-B+EnergyCtrl at 0x14855), thousands of valid M32R returns (1fce). **No encrypted or signed-opaque region was found** in any image examined.
- Header 4 (per-version security-access tokens) is **parsed past but deliberately not read, printed or used** [scope rule].
- RWDs cover 0x10000 upwards only. The bootloader/base region below 0x10000 (vector table, reset code) is not in the files [C/X].

## 2. Architecture / memory layout

| Module | CPU | Image window | Evidence |
|---|---|---|---|
| BECM NiMH 1K101 (RBJ/RE0/RD2/R8K/RTW-NiMH/RMX) | **M32R**, BE | 0x10000–0x5FFFF (0x50000) | 1,527–1,568 jmp lr per image; clean objdump m32r disassembly [C] |
| BECM Li-ion 1K101 (RTW-A2xx/A7xx, RTZ, RW0; R9C same size) | **V850**, LE | 0x10000–0x7FFFF (0x70000) | 0 M32R returns, 284 V850 jmp [lp] [C]. RTW-A230 vs RTZ-J530: 28 bytes differ; vs RW0-A580: 839 bytes differ → **one shared Li-ion BECM program** [C] |
| DMCM 1K001 | **V850**, LE | 0x10000–0x7BFFF (0x6C000) | V850 returns, DMCM-DriveMotorCtrl string at 0x27bd1, LE diag IDs at 0x10710 [C] |

M32R BECM (J550) peripheral use [C addresses; names I from the M32R/ECU family map]:
- 0x800000–0x803FFF: SFR area. RAM from about 0x804000.
- **CAN0 @ 0x801000** (16 message slots × 16 bytes @ 0x801100) → **I-CAN** driver about 0x3E3E0–0x3E7D8, message table 0x8077C0/0x8077C2 (14-byte entries, max 16) [C].
- **CAN1 @ 0x801400** (slots @ 0x801500) → **F-CAN** driver about 0x3A3D8–0x3B090. The UDS/ISO-TP layer (table 0x80431C) uses only 18DA03F1 (RX) and 18DAF103 (TX) on CAN1 [C].
- Both controllers get the same bit-timing word 0x9BC0 [C] → same bitrate. 500 kbit/s from Peter Perkins' MCP2515 setup [X].
- Slot ID format: byte0 = SID[10:6], byte1 = SID[5:0]. Software tables store IDs as 29-bit words with standard IDs at bit 18 [C].
- SIO channels at 0x800110/0x800130/0x800140 are set up as UARTs [C writes, I purpose]. The BECM→DMCM block is built in a buffer at 0x804078 with a header byte (bit 7 set) and a **7-bit two's-complement checksum** ((256 − Σ) & 0x7F) at 0x44EE0 [C]. That is the same family of framing as Honda's G1 METSCI/BATTSCI links [I/X].
- Diagnostic ID table at 0x1490C: 18DB33F1, 18DBEFF1, 18DB21F1, 18DA03F1, 18DB2FF1, 18DAF103 [C].

## 3. CAN message registration (who sends/receives what)

Found by scanning for the registration calls ldi r6,#DLC; ldi r5,#ID; ldi r4,#mode; bl reg (mode 2 = TX, 0 = RX, 1 = RX special) in each image (scripts/scan_can_regs.py) [C].

### 3a. NiMH IMA family (ZE2 RBJ, Jazz RE0, Shuttle/Freed RD2/R8K, CR-Z NiMH RTW, RYS) — 43 images identical
| Bus | Dir | IDs (DLC) |
|---|---|---|
| I-CAN | BECM TX | **0x169**(8), **0x179**(8), **0x231**(7), **0x261**(5), **0x307**(5), **0x111**(7)\*, **0x141**(8)\* |
| I-CAN | BECM RX | 0x115, 0x17D, 0x24F, 0x318 (ECM → IMA) |
| F-CAN | BECM TX | **0x166**(4), **0x143**(4, DLC from cal 0x152E6)\*, 0x7A1(8) |
| F-CAN | BECM RX | 0x158, 0x17C, 0x191, 0x21E, 0x221, 0x324; 0x7A0 (mode 1) |

\* = DMCM-originated data re-sent by the BECM gateway (sections 4 and 5).

### 3b. HCH2 Civic Hybrid (RMX) — 46 of 50 images identical
| Bus | Dir | IDs (DLC) |
|---|---|---|
| I-CAN | BCM TX | 0x169(8), 0x179(8), 0x231(7), 0x261(5), 0x307(5) |
| I-CAN | BCM RX | 0x111(7), 0x115(8), 0x17D(8), **0x19C**(8), 0x24F(3), 0x2D5(7), 0x2FC(7), 0x328(6) |
| F-CAN | BCM TX | 0x166(4), **0x366**(1), 0x7A1(8) |
| F-CAN | BCM RX | **0x143**(4), 0x158(8), 0x191(7), 0x21E(7), 0x294(8), 0x7A0(8) |

RMX-E610/J130/J160/J730 and CR-Z RTW-J050/J140/J550 are M32R too, but use a different registration code pattern that the scanner does not match. Not analysed [C that they're M32R; layout unknown].

### 3c. Li-ion (V850) BECM — IDs present as immediates [C presence, not layout]
0x111, 0x115, 0x141, 0x143, 0x169, 0x179, 0x17D, 0x19C, 0x231, 0x24F, 0x261, 0x307, 0x318, 0x158, 0x191, 0x324, 0x7A0/0x7A1, plus **0x1E2, 0x38A, 0x53E, 0x501, 0x201–0x204**. These match the jamiejones85 Li-ion table [X]. Per-byte Li-ion layouts were **not** verified this session.

## 4. Cyclic transmit task (J550) [C]

The 10 ms task (0x515F8 → 0x4CF30) calls ten frame builders in order: 0x111, 0x115, 0x141, 0x169, 0x179, 0x17D, 0x231, 0x261, 0x307, 0x318.
- Each builder fills a frame, adds a 2-bit rolling counter and the Honda 4-bit checksum (0x4C074), then calls dispatcher 0x51F8C.
- The dispatcher sorts by ID (0x4CF60):
  - **Category 1** → CAN TX only: 0x111, 0x141, 0x231, 0x261, 0x307.
  - **Category 2** → internal block to DMCM only: 0x115, 0x17D, 0x318.
  - **Category 3** → CAN TX **and** internal block: 0x169, 0x179.
- The internal block is a 40-byte buffer at 0x807084 with fixed offsets: 0x115 @0, 0x17D @8, 0x318 @16, **0x179 @24, 0x169 @32** (0x4CFFC). It is sent by 0x50BB0 → 0x48500 → serial framer 0x44EE0 [C].
- Rate dividers [C]: 0x111/0x141/0x169/0x179 every call. **0x231 and 0x261 every 4th call. 0x307 every 10th call.** With Peter Perkins' timing of 10/40/100 ms for the 1xx/2xx/3xx IDs [X], the task period is 10 ms [I].
- 0x111 data is copied from 0x806E9C, which the receive handler at 0x50330 fills (it checks 0x111-style counter/flags). That is the DMCM's frame arriving over the internal link and being re-sent with a fresh counter and checksum [I, strong].

**Honda checksum [C]** (0x4C074): s = Σ nibbles of all data bytes (low nibble of the checksum byte = 0) + nibbles of the 11-bit ID + 8; checksum = (−s) & 0xF, in the low nibble of the last byte. Same as the openpilot Honda checksum [X]. Counter = bits 5:4 of the last byte, 0..3 [C].

## 5. Battery → car signal layouts (J550, NiMH)

Variable addresses are J550 RAM. Bit packing uses helper 0x5E25C: arg1 → bit 7 … arg8 → bit 0 [C]. Word helper 0x59DA0 = big-endian u16 split [C]. Clamp/min/max helpers: 0x5FA78 clamp(x, lo, hi), 0x5FA98 min, 0x5FAB0 max, 0x5FA5C saturate 0..127 [C].

### 0x179 — BECM power limits (I-CAN, 8 bytes, 10 ms, also sent to DMCM internally)
- B0–B1 int16 BE = 0x806AB0 ← 0x80468A ← 0x804680 = "limit group 2". That group goes through max(x, −2000) under a temperature/SOC-type condition and max(x, 0) on fault → a **negative-domain = charge/regen limit** [C dataflow, I meaning].
- B2–B3 int16 BE = 0x806AAE ← 0x804686 = max(group-1 value 0x804674, B0–B1 value). Group 1 goes through min(x, +2000) / min(x, 0) → **positive = discharge/assist limit**, forced ≥ the charge limit [C dataflow, I meaning].
- **This is the opposite order to jamiejones85's table** (they list B0–1 discharge, B2–3 charge) [X]. My reading comes straight from the dataflow. Confirm on a live log: during assist, B2–3 should be large and positive and B0–1 negative.
- **Scale [H]:** probably **1 W/LSB**. Evidence: the derate clamps are ±2000 (±2 kW makes sense as a cold/fault derate; ±20 kW is above the pack's 10–14 kW), and the BECM calibration holds −10700 and −1200 constants (−10700 matches the PCM's documented −10.7 kW charge cap [X]). jamiejones85 says 10 W/LSB [X]. Unresolved; a CAN log during full assist settles it.
- B4: bit 7 = 0x806EC3, bit 6 = 0x806E98 (via 0x4DBFC ← 0x806EED), bits 5–0 = 0 [C]. Meaning [H]: battery ready/permit flags.
- B5: byte 0x806EC4 (set by 0x30018, a state-machine state) [C]. Meaning [H]: BECM state/mode.
- B6: bits 7..0 = 0x806EBF, 0x806EBC, 0, 0x806EBD, 0x806EBE, 0x806EC2, 0x806EC1, 0x806EC0 [C]. Meaning [H]: fault/limit-reason flags.
- B7: bit 7 = 0x8069BE, bit 6 = 0x8069BC, bits 5:4 counter, bits 3:0 checksum [C].

### 0x169 — second limit set (I-CAN, 8 bytes, 10 ms, also sent to DMCM internally)
- B0–B1 int16 BE = 0x806AA8 ← 0x8046B8 [C]. Meaning [H].
- B2–B3 int16 BE = 0x806AAC ← 0x804682 = group-2 partner → **charge limit #2** [I].
- B4–B5 int16 BE = 0x806AAA ← max(0x804676, B2–3) → **discharge limit #2** [I].
- B6: bit 7 = 0, bit 6 = 0, bit 5 = 0, bit 4 = 0x806EB8, bit 3 = 0x806EB7, bit 2 = 0x806EB9, bit 1 = 0x806EBA, bit 0 = 0x806EB6 [C]. Meaning [H].
- B7: counter in bits 5:4, checksum in bits 3:0 [C].
- jamiejones85 calls 0x169 Li-ion-only [X]. **It is transmitted by the NiMH BECM too** [C].

### 0x231 — SOC/status (I-CAN, 7 bytes, every 4th task → 40 ms)
- B0: bit 7 = 0x806ED2, bit 6 = 0x806ECF, bit 5 = 0x806ED5, bit 4 = 0x806ECE, bit 3 = 0x806ED4, bit 2 = 0x806ED3, bit 1 = 0x806ED0, bit 0 = 0x806ED1 [C]. Status flags [H].
- B1: low nibble = 0x806ED8 & 0x0F [C]. State/mode code [H].
- B2–B3 u16 BE = 0x806AB2 ← 0x808076 (SOC module about 0x2F470) [C]. **SOC, 0.01 %/LSB** [X Peter Perkins: "1D 4C = 75.00 %"]. SOC calibration in the same image uses values like 7500/1500/4400–5800 [I supports 0.01 %].
- B4–B5 int16 BE = 0x806AB4 ← clamp(x, −5000, +5000) (0x17100) [C]. **Pack current?** [H]. Scale unknown (0.1 A would give ±500 A).
- B6: counter in bits 5:4, checksum in bits 3:0 [C].

### 0x261 — (I-CAN, 5 bytes, 40 ms)
- B0–B1 = 0x806AB6, B2–B3 = 0x806AB8, both u16 BE, the two outputs of routine 0x27A8C [C]. Meaning [H]: possibly pack voltage / min-max block value. **Unresolved.**
- B4: counter in bits 5:4, checksum in bits 3:0 [C].

### 0x307 — slow status (I-CAN, 5 bytes, every 10th task → 100 ms)
- B0 = sat0..127(0x806ABA / 100) & 0x7F, with 0x806ABA ← 0x8080B0 (SOC module) [C]. Meaning [H]: a percentage-type value (SOC/usable-SOC in whole %?).
- B1 = sat0..127((0x806ABE + 400) / 10) & 0x7F, with bit 7 = 0x806EDB [C]. 0x806ABE ← 0x8046F6 → **battery temperature, °C + 40** (source in 0.1 °C) [I, strong from the arithmetic].
- B2–B3 u16 BE = 0x806ABC ← 0x8080B2 [C]. **SOC (second/display copy), 0.01 %** [X Peter Perkins says 0x307 bytes 2–3 = SOC].
- B4: counter in bits 5:4, checksum in bits 3:0 [C].

### F-CAN: 0x166 (4 bytes) and 0x143 (4 bytes)
- **0x166**: B0 bits 7..4 = 0x806E99, 0x806E9A, 0x806E97, 0x806E98 (bit 4 is the same flag as 0x179 B4 bit 6) [C]. B1–B2 u16 BE = 0x806AA6 ← 0x804684 ← routine 0x27510, computed in the limit function [C]. B3: counter in bits 5:4, checksum in bits 3:0 [C]. Meaning [H]: battery status/gauge value read by the PCM (the PCM lists 0x166 as RX [X]).
- **0x143**: B0 = 0x806E8E, B1 = 0x806E8F, B2 = 0x806E90, B3 = (0x806E91 & 0xC0) | counter in bits 5:4 | checksum in bits 3:0 [C]. DMCM-originated (DMCM code registers 0x143 [X/I]); the BECM gateways it [I].

### Gatewayed DMCM frames (sent by the BECM, data from the DMCM) [C pass-through, X content]
- 0x111 (7 bytes): B0–B5 copied, B6 = (flags & 0xC0) | counter in bits 5:4 | checksum in bits 3:0.
- 0x141 (8 bytes).
- Content per jamiejones85 [X]: motor torque/speed/status words.

## 6. What the battery side receives / needs (permits)

- From the ECM on I-CAN: **0x115** (IMA torque command: B0 mode 0x21 = active, B1–B2 torque int16 at 0.02 Nm/LSB, B5 enable bits [X; the DMCM consumes it]), **0x17D** (engine rpm, interlock bits, temperature), **0x24F** (3 bytes), **0x318** (7 bytes) [C registration; X content].
- The BECM checks the counter/checksum and timeout of each received frame via 0x57A04 (slot numbers 5–8 for the ECM frames, 9–11 for 0x111/0x141/0x19C) [C call structure]. A missing frame most likely sets a DTC and zeroes the limits [I].
- From F-CAN: vehicle speed 0x158, rpm/pedal 0x17C, gear 0x191, 0x21E, 0x221, temperatures 0x324 [C registration; X meaning].
- **The DMCM permit path does not go over the CAN wire on NiMH cars** [C]. The DMCM gets 0x179/0x169 inside the MCM. So the assist/regen "permit" for a non-OEM pack must come from a BECM that is **happy with what it measures**.
- Precharge/contactor sequence: **not identified** in this session [H]. A search for the relay output port and the state machine at 0x30018 (feeds 0x179 B5) is the next step.

## 7. Families that share one map

| Family | BECM | CAN set | Notes |
|---|---|---|---|
| Insight ZE2 (RBJ), Jazz/Fit GP1 (RE0), Fit Shuttle/Freed (RD2/R8K), CR-Z NiMH (RTW-A0xx/A1xx/A5xx/A6xx/J0x/J1x/J5x/J6x/H530), RYS | M32R in the MCM, diag 0x03 | **Identical** (3a) | One map. The BECM is also the MCM's CAN gateway |
| Civic Hybrid HCH2 (RMX) | M32R, **separate BCM box**, diag **0x01** | 3b. Same five battery frames, same byte structure [C, checked on 0x169/0x179/0x231/0x261/0x307 builders in RMX-J630] | Best Betty-style candidate |
| CR-Z Li (RTW-A2xx/A7xx), CR-Z RTZ, Civic 2012-15 (RW0), ILX (R9C, same size) | **V850**, 0x70000, one shared program | Superset (3c) | Layouts not verified. Extra cell-module frames 0x201–0x204 [X] |
| HCH1 / ZE1 / Accord IMA | old 0x31 RWD | — | Not decoded (older serial-era cars) |

## 8. Can a non-OEM battery be emulated?

- **HCH2: yes, moderately confident (about 60–70 %).** The BCM is its own CAN node. A replacement controller that sends 0x169/0x179/0x231/0x261/0x307 (+ F-CAN 0x166/0x366) with correct counters and checksums, and plausible SOC, limit and flag values, is the direct Honda equivalent of Betty. The open questions are flag meanings and the limit scale. A 10-minute candump of a healthy car would close most of them.
- **ZE2/Jazz/CR-Z NiMH: not by CAN replacement alone.** The BECM cannot be removed: it also gateways the DMCM and feeds it limits internally. Realistic options:
  - (a) **Keep the OEM MCM and give the BECM plausible sense inputs** (block voltages, temperatures, current sensor), the LiBCM-style approach [X].
  - (b) Add an **I-CAN MITM** (Peter Perkins' IMAC&C style) only for what the ECM sees (SOC, limits) — this does **not** change the DMCM's internal limits.
  - (c) Recalibrate the BECM limit/SOC tables in the RWD. That means a reflash, so it is Damien's call; not attempted.
- **Li-ion cars:** same in-MCM structure is likely [I]. Their own V850 BECM would need a separate decode.

## 9. Deliberately left alone

- RWD header 4 (per-version security-access tokens): skipped, never printed.
- The HondaReflashTool clone (which contains seed/key material, ECUS_KEYS.txt) was used only to read Class_RWD.cs for the container transform and has been **deleted** from my folder.
- No UDS 0x27, seed/key or immobiliser code was looked for or opened. None of the CAN paths above touch one.
- No encrypted or signed-opaque region was found in any image examined.

## 10. What would close the gaps

1. A candump of I-CAN + F-CAN on a running HCH2 or ZE2 (idle, assist, regen, cold start). It settles the 0x179 order and scale, the 0x231 B4–5 current scale, and the 0x261 meaning.
2. HDS live data next to that log (SOC, battery temperature, current, voltage) to anchor the scales.
3. A follow-up trace of 0x27A8C (0x261) and the state machine at 0x30018 (0x179 B5) in J550.
4. A V850 decode of the Li-ion BECM if a Li-ion car is the target.

## Files

- scripts/rwd_decode.py — RWD 0x5A decoder (container transform only).
- scripts/scan_can_regs.py — finds CAN registration calls in M32R BECM images.
- work/becm_j550.dis, work/becm_rmx_j630.dis — M32R disassembly. work/dmcm_j540.r2.dis — V850 (radare2).
- work/scan_all_becm.json, work/becm_family_can_sets.txt — per-image CAN sets.
- bin/ — decoded images (plaintext, Damien's own).
- ext/honda-ima-reference — jamiejones85 public reference, cross-checked [X].
- Box tool added: binutils-multiarch (for the M32R disassembler).
