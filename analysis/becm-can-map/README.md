# BECM battery CAN map: contributed analysis, checked against the 1 Dec logs

`contributed/` holds a BECM firmware analysis sent by a friend of the project on 12 Dec 2026 (written by "ISN Analysis Node", working from the firmware zip in this project). It is kept as received:

- [`contributed/CAN_MAP.md`](contributed/CAN_MAP.md): per-byte map of every BECM frame, with confidence labels.
- [`contributed/CAN_MAP.csv`](contributed/CAN_MAP.csv): the same map, machine-readable.
- [`contributed/FINDINGS.md`](contributed/FINDINGS.md): method, RWD decode, CAN registration across 136 BECM images, the BECM→DMCM internal block, and the HCH2 / Li-ion comparison.

Their reference image is BECM **1K101-RBJ-J550**. Our earlier work ([`../firmware-j-series/mcm-dmcm-becm.md`](../firmware-j-series/mcm-dmcm-becm.md), [`mcm-limits.md`](../firmware-j-series/mcm-limits.md)) mostly used **J060**, with some J550. Thanks to them for a clean, well-labelled piece of work: it gives the per-bit layout we never had.

[`verify_becm_map.py`](verify_becm_map.py) runs every check below on the raw SavvyCAN logs. Output: [`results_2026-12-01.txt`](results_2026-12-01.txt). Byte names: **B0 = first data byte** (the drive-log docs call it D1).

## Status of each item

**Confirmed (log)** = measured on the 1 Dec logs. **Confirmed (fw)** = both firmware analyses agree. **Inferred** = consistent with the log but not proven by it. **Open** = still unknown.

| Item | Answer | Status | Evidence |
|---|---|---|---|
| **0x179 word order** | **B0–1 = charge/regen limit (negative), B2–3 = discharge/assist limit.** Their order is right; jamiejones85's (CR-Z Li) order does not apply to the ZE2. | Confirmed (log) | B0–1 −8522…−7000, B2–3 +8150…+11500 throughout. |
| **0x179 scale** | **1 W/LSB.** 10 W/LSB would mean 115 kW assist. | Confirmed (log) | Battery power (0x169 B0–1) ran −6914…+9083 W and never crossed either limit (0 of 69 003 frames). It came within 633 W of the discharge limit and 187 W of the charge limit. The +8–11.5 kW range matches the DMCM assist maps. |
| 0x169 B0–1 | Battery power, W, + = discharge (their "unknown power word"). | Confirmed (log) | r = 0.988 against shaft power (0x141 actual torque × 0x111 rpm), +703 W offset (12 V DC-DC load). Already matched HDS "IMA Battery Module Power". |
| 0x169 B2–3 / B4–5 | Charge / discharge **targets**. 0x179 B0–3 are the **rate-limited** copies (~1 W/ms ramp), so 0x169 leads. | Confirmed (log) | Equal to 0x179 in 95 % / 92 % of frames; the rest are ramps where 0x169 has already stepped. |
| 0x179 B4 | 0x40: bit 6 (flag E98) set, bit 7 (EC3) clear. | Layout confirmed (log), meaning open | Constant all drive. Bit 6 is the same flag as F-CAN 0x166 B0 bit 4, also set all drive. |
| 0x179 B5 | BECM state byte = 3. | Layout confirmed (log), meaning open | Constant. Our J060 note had "W45 = 0x4003", which is B4 + B5. |
| **0x179 B6** | 7 (EC0, EC1, EC2 set); bit 3 (EBE) also set in four 25–35 s windows (log 98, 259, 391, 564 s). | Layout confirmed (log), meaning open | The windows don't line up with SOC or the 0x115 mode. |
| 0x169 B6 | 4 (EB9 set). | Layout confirmed (log), meaning open | Constant. |
| **0x231 B4–5 current scale** | **Not pack current at any scale.** Signed (−110…+1396), ~450 at zero current, r = 0.29 against current from 0x169 / 0x111. | Their hypothesis refuted (log); meaning open | Firmware clamps it to ±5000. For pack current, use 0x169 B0–1 ÷ 0x111 voltage. |
| 0x231 B0 / B1 | 0x30 / 0x00. | Layout confirmed (log) | Constant. Matches our "W01 = 0x3000". |
| **0x261 meaning** | **Torque limit, ±5000 × 0.02 Nm = ±100 Nm, int16** (not two u16 as in their map). The PCM takes min(map, 0x261, 0x141 max). A BECM special state forces B0–1 to 0 (no assist). | Confirmed (fw); scale inferred from the log | J060 0x2799c: cal ±10000 halved. The log holds 5000 / −5000 throughout, and 0x141 max torque peaks at exactly 100.0 Nm. The special state wasn't triggered, so the PCM's use of it is untested. |
| 0x307 B1 | Battery temperature, °C + 40 (bits 6–0); bit 7 = flag EDB (set). | Supported (log) | 13–18 °C on a December drive while coolant read 77–86 °C. The HDS battery temperatures (03, DID 2010) start the next log at 19 °C. The two were not logged at the same time. |
| 0x307 B0 | A whole-% value. | Open | Constant 50 while SOC moved 25–75 %. |
| 0x307 B2–3 | SOC copy, 0.01 %. | Confirmed (log) | Equal to 0x231 B2–3. |
| **0x166 period** | **10 ms**, DLC 4. | Confirmed (log) | 79 827 frames on F-CAN. |
| 0x166 B1–2 | A slow BECM value from the limit function: 4772 → 8856 in small ramps over the drive. | Open | Not SOC (it didn't jump when SOC jumped 45 → 75 %). r = 0.80 with SOC, −0.50 with coolant. B0 = 0x10. |
| Frame periods | 0x179 / 0x169 10 ms, 0x231 / 0x261 40 ms, 0x307 100 ms. | Confirmed (log) | Matches their rate dividers. |
| Counter / checksum | Bits 5:4 / 3:0 of the last byte, Honda nibble sum. | Confirmed (log) | Every frame in both logs passes. |

## Where the two firmware analyses agree and differ

- **Agree:** the BECM is the MCM's only CAN gateway. It forwards 0x115, 0x17D and 0x318 to the DMCM and relays 0x111, 0x141 and 0x143 back. The BECM→DMCM offsets (0x115 @0, 0x17D @8, 0x318 @16, 0x179 @24, 0x169 @32) match our DMCM offset table at 0x665ac exactly.
- **Internal link size:** their 40-byte block is the CAN payload area. Our 60-byte UART frame is that block plus the BECM's private bytes (b40–47: status and auxiliary-adjusted allowances) and framing. These don't conflict.
- **0x169 routing:** their J550 dispatcher sends 0x169 over CAN **and** to the DMCM. Our J060 class table had it CAN-only. The DMCM does expect 0x169 at offset 32 and uses it in a ±12 Nm PI trim, so their J550 reading fits. Treat ours as J060-specific or a misread.
- **What the DMCM does with 0x179:** per our DMCM trace, the DMCM **ignores 0x179 B0–3**, and its own shaft-power maps (+8–11.5 kW, −14 kW, ±100 Nm) are what bind. So their warning holds in practice: rewriting 0x179 on the wire changes only what the PCM sees. That matters only if the PCM is the binding limit, and its cap is min(0x169 B4–5, 0x179 B2–3, 13000).
- **0x261:** they had it as two unknown u16s. We already had it as a signed ±100 Nm torque limit from J060.

## What it changes for the plan

- **SOC MITM and slider EV cruise: no change.** 0x231 goes only to the PCM. 0x115 reaches the BECM over the wire before it is forwarded, so rewriting it inline still reaches the DMCM.
- **A BECM-only replacement must reproduce the internal block**, including the private bytes. That keeps Open-sight, or feeding the stock BECM believable cell data, ahead of it.
- **Emulator contract for 0x179 / 0x169 is now exact:** 1 W/LSB, charge then discharge, B4 = 0x40, B5 = 3, B6 = 7, 0x169 B6 = 4. The insight-live simulator already sends these values, and its decoder (the repo DBCs) now names every field.

## Still open

1. 0x179 B6 bit 3 (four 25–35 s windows): check against HDS battery current and temperature on the next drive.
2. 0x231 B4–5 and 0x166 B1–2: candidates are an internal-resistance or energy estimate. Log them alongside HDS battery data on a longer drive.
3. 0x307 B0 (constant 50).
4. 0x261's special state: what triggers it (J550 equivalent of J060 0x1ef0c).

## Reproduce

```
python3 verify_becm_map.py "Insight ZE2 can1.csv" "insight ze2 can2.csv" ../drive-logs-2026-12-01/synced/can2_fcan_hds_signals_10Hz.csv
```

The raw logs aren't in the repo (200 MB); see [`../drive-logs-2026-12-01/README.md`](../drive-logs-2026-12-01/README.md). Needs `pandas` and `numpy`.
