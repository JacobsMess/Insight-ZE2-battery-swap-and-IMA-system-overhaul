# Honda IMA battery CAN map (NiMH family, from BECM 1K101-RBJ-J550)

Labels: [C] confirmed from the binary · [I] inferred · [H] hypothesis · [X] public/community source. Full detail and evidence: FINDINGS.md. Machine-readable version: CAN_MAP.csv.

**Applies to** (identical CAN registration) [C]: Insight ZE2 (RBJ), Jazz/Fit GP1 (RE0), Fit Shuttle/Freed (RD2/R8K), CR-Z NiMH (RTW non-A2xx/A7xx), RYS.
**HCH2 (RMX)**: same five battery frames with the same byte structure; the BCM is a separate CAN node (diag 0x01) [C].
**Li-ion** (CR-Z Li, RTZ, Civic 2012-15, ILX): V850 BECM, superset of IDs, layouts NOT verified.

Buses: I-CAN = private IMA bus ECM ↔ MCM/BECM, 500 kbit/s [X]; F-CAN = powertrain bus. All frames: standard 11-bit IDs, big-endian words.
Last byte of every BECM frame: bits 5:4 = rolling counter 0–3, bits 3:0 = Honda checksum [C]:
s = Σ nibbles(data, checksum nibble = 0) + Σ nibbles(ID) + 8; chk = (−s) & 0xF.

## BECM → car (what a replacement must send)

| ID | Bus | DLC | Period | Bytes | Signal | Scale/units | Conf. |
|---|---|---|---|---|---|---|---|
| **0x179** | I | 8 | 10 ms | B0–1 int16 | **Charge/regen limit** (negative) | 1 W/LSB [H] (10 W [X]) | C layout, I meaning |
| | | | | B2–3 int16 | **Discharge/assist limit** (≥ B0–1) | same | C/I |
| | | | | B4 b7, b6 | ready/permit flags | bool | C bits, H meaning |
| | | | | B5 | BECM state | enum | C/H |
| | | | | B6 | 7 status/fault flags | bool | C/H |
| | | | | B7 b7..6 | 2 flags | | C |
| **0x169** | I | 8 | 10 ms | B0–1 | unknown power word | ? | C/H |
| | | | | B2–3 / B4–5 int16 | charge / discharge limit #2 | as 0x179 | C/I |
| | | | | B6 b4..0 | flags | | C/H |
| **0x231** | I | 7 | 40 ms | B0 | 8 status flags | | C/H |
| | | | | B1 low nibble | state code | | C/H |
| | | | | **B2–3 u16** | **SOC** | **0.01 %** | C layout, X+I scale |
| | | | | B4–5 int16 | pack current? (±5000 clamp) | 0.1 A? | C/H |
| **0x261** | I | 5 | 40 ms | B0–1, B2–3 u16 | **unknown** (two outputs of one routine) | ? | C layout, H |
| **0x307** | I | 5 | 100 ms | B0 b6..0 | value/100, 0..127 (SOC-type %?) | % ? | C/H |
| | | | | **B1 b6..0** | **battery temperature** | °C + 40 | C arithmetic, I |
| | | | | B1 b7 | flag | | C/H |
| | | | | **B2–3 u16** | **SOC (2nd copy)** | **0.01 %** | C/X |
| **0x166** | F | 4 | 10 ms? | B0 b7..4 flags; B1–2 u16 battery value | | ? | C layout, H meaning |
| 0x366 | F | 1 | ? | HCH2 BCM only | ? | ? | C presence |

On NiMH MCM cars the BECM also **gateways DMCM frames**: 0x111 (7 B) and 0x141 (8 B) on I-CAN, 0x143 (4 B) on F-CAN [C]. On HCH2 the MCM sends those itself.

## Car → battery (what the BECM listens to)

| ID | Bus | Use | Conf. |
|---|---|---|---|
| 0x115 | I | ECM IMA torque command (B0 mode 0x21 = active, B1–2 int16 0.02 Nm, B5 enable bits); forwarded to the DMCM | C reg / X layout |
| 0x17D | I | engine rpm (B0–1), interlocks, temperature (B3, °C+40); forwarded to the DMCM | C reg / X |
| 0x24F | I | ECM/IMA status, 3 B | C reg |
| 0x318 | I | ECM status, 7 B; forwarded to the DMCM | C reg / X |
| 0x158, 0x17C, 0x191, 0x21E, 0x221, 0x324 | F | speed, rpm/pedal, gear, status, ?, temperatures | C reg / X |
| (HCH2 only) 0x111, 0x19C, 0x2D5, 0x2FC, 0x328 on I; 0x143, 0x294 on F | | MCM/other status | C reg |

## The catch for ZE2/Jazz/CR-Z NiMH

0x179 and 0x169 are copied to the DMCM over an internal serial link inside the MCM [C]. Rewriting them on the I-CAN wire only fools the ECM. The DMCM's assist/regen limits come from the real BECM's own measurements. HCH2, with a separate BCM, is the clean emulation target.

## Open items to confirm on a live log

1. The 0x179 word order: my dataflow says B0–1 = charge and B2–3 = discharge; jamiejones85 says the opposite.
2. The limit scale (1 W vs 10 W per bit).
3. The current scale in 0x231 B4–5.
4. The meaning of 0x261.
5. The meaning of the 0x179 B4/B6 flags.
6. The 0x166 period.
