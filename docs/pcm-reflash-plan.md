# PCM reflash plan: back up, flash, and the motor-first calibration (10 Dec 2026)

Goal: motor torque first, engine tops up. The PCM already gives the motor its share first. This plan retunes the numbers that keep that share small and does it with a recoverable flash process. Tools are in [`tools/pcm-flash`](../tools/pcm-flash/README.md).

## 1. Can HDS / i-HDS flash the PCM?

**Yes.** HDS (and its successor i-HDS) has the "Control Module Update" / J2534 Rewrite function, which reprograms Honda PCMs from 2002 on over a pass-thru interface ([Honda techinfo](https://techinfo.honda.com/Rjanisis/pubs/web/RJAAI001_CHE_TOOLS_CONTROL_MODULE_UPDATE.htm)). It's sold by subscription through Honda's ServiceExpress, and it fetches Honda's own files by vehicle. It isn't designed to flash a modified file.

**For a modified file, use [HondaReflashTool](https://github.com/bouletmarc/HondaReflashTool)** (open source, Windows, any J2534 adapter such as a Tactrix OpenPort 2.0). Its status table lists, as done:
- flashing `.rwd` files after the 0x27 0x01 unlock;
- building a `.bin` back into an RWD (0x5A format);
- checksums for 1 MB Keihin SH7058 PCMs (our type).

It's work in progress and comes with no warranty. It also has a "Read ROM" function, but only after a 0x27 0x41 unlock with ECU-specific keys, and the RBJ PCM isn't confirmed for that.

**Commercial alternative:** Honda Tuning Suite (HTS) has definitions for 34 RBJ PCM versions and a supported J2534 write path with recovery. See [hts-guide.md](hts-guide.md).

So we don't need to write a flasher from scratch. Our side is building a correct modified RWD, which is the part only we can do, plus read-only identification and backup. See §6 for a self-written write path if we ever want one.

## 2. What the firmware work tells us about flashing

All of these are checked against the stock files; `tools/pcm-flash` rebuilds them byte for byte.

| Fact | Detail | Why it matters |
|---|---|---|
| What an RWD contains | The encrypted image from 0x8000 to 0xFFFFF (1 MB SH7058) | **The bootloader (0x0000–0x7FFF) is not in the file and is never rewritten.** A failed or rejected flash leaves the bootloader alive, so a stock RWD can be flashed back |
| Cipher | Byte substitution from the 3-byte key in header 5, using ^, + and − | Cracked: `build()` of an unmodified image reproduces the original file exactly |
| Image checksum | Byte sum ≡ 0 (mod 256); byte 0x8400 is Honda's balance byte | Honda's own 3150 → 3160 change does exactly this (5 bytes changed, 0x8400 −6). `patch_rwd.py` rebalances automatically |
| File checksum | u32 little-endian sum of all preceding bytes | Recomputed |
| Diagnostic address | Header 2 = 0x11 (PCM), 0x1D (CVT) | Requests to 0x18DA11F1, replies from 0x18DAF111 (29-bit, F-CAN 500 k) |
| Accepted versions | The 3150 RWD installs over J510–J550, 3050 and 3150. 3160 has its own list. J580 installs over J560–J580 | A patched 3150 still identifies as 3150, so **the stock 3150 RWD can always be flashed back over it** |
| Header 4 | 6 bytes of per-version security data | Kept verbatim |
| **Header 1** | A 32-bit tag that changes with every release (2060C858 in 3150, 2462C456 in 3160). It isn't a CRC32 or sum of the image that I could find | **The one unknown.** If the bootloader checks it against the content, it rejects a modified file. The canary flash (step T2) tests exactly this on the bench |
| PCM families | 1 MB: J5x0, J6x0, 3050, 3150, 3160 (same code). 2 MB: J040 (different code) | The patch sets are written for 3150/3160. `patch_rwd.py --ref` relocates them onto any 1 MB J-series version with identical stock tables; it refuses the 2 MB family |

## 3. Backup strategy

1. **Calibration ID first.** `pcm_diag.py ident` reads VIN (F190) and the calibration ID (F181). Read-only.
2. **Stock RWD = exact backup of everything a flash can change.** `pcm_diag.py backup --rwd-dir …` finds the RWD that installs that ID and stores it with SHA-256 in `backups/`.
   - If the car reports 3150 or 3160, we already have the exact file.
   - Any other J-series version: its exact stock RWD is in `insight/rwd-library` (HondaCalibFiles, 11 Dec), so stock means that exact file. Patch that version directly with `patch_rwd.py --ref 37805-RBJ-3150-M1.RWD …` instead of upgrading to 3150 first.
3. **Try a full read** with HondaReflashTool "Read ROM" on the bench PCM. It would also capture the bootloader. It's a bonus, and nothing depends on it.
4. **The bench PCM (eBay 37820-RBJ-E76) is the safety net.** All first flashes go onto it.

## 4. Procedure

The hands-on version, with the calibration editor, `preflight.py` safeguards and the recovery steps, is [pcm-flash-guide.md](pcm-flash-guide.md).

**Kit**
- J2534 adapter: J's green Mongoose Pro clone (works with HDS) on a borrowed Windows PC, proven on the bench first ([pcm-flash-guide.md](pcm-flash-guide.md)). A genuine Tactrix OpenPort 2.0 is the safer option if budget allows: clones can drop out mid-flash.
- Windows laptop with HondaReflashTool.
- For `pcm_diag.py` on Linux: the logger board in diag mode (`--interface board`), see [linux-obd.md](linux-obd.md).
- Bench PSU, 13.5 V, at least 5 A.
- Bench harness: +B, IG1, ground, F-CAN H/L, and whatever the J2534 drives on DLC pin 12 (it sets programming voltage there), all wired to the PCM pins those DLC pins reach in the car. **Pinout still to be taken from the ZE2 PCM connector diagram.**

**Bench (eBay PCM)**

| Step | Action | Pass criterion |
|---|---|---|
| T0 | `ident`, `backup`, `seed` | Reports 37805-RBJ-xxxx in the 1 MB family; seed returned |
| T1 | Flash the **unmodified** stock RWD for its ID | Flash completes; `ident` unchanged. Proves the harness, adapter and tool |
| T2 | Flash `canary` (1 cell 8000 → 8001 W, plus balance) | Flash completes; `ident` OK. **Proves a rebuilt file is accepted (answers the header-1 question)** |
| T3 | Flash stage 1, then the stock RWD again | Both complete. Proves the return path |

**Car** (only after T0–T3 pass)
- Connect a battery charger to the 12 V battery. Turn everything off, ignition on, engine off. Never interrupt a flash.
- Take a backup, then flash stage 1. Drive and log: EV hold should extend up to the MCM's own limit at high SOC.
- Recovery if anything misbehaves: flash the backup RWD.
- A swapped PCM needs immobiliser pairing with HDS before the engine runs, so keep the car's own PCM in the car.

## 5. The motor-first calibration

The idea is to make EV (fuel cut, motor drives) the default for as much demand as the motor and battery can cover, scaled by SOC. Assist above that comes from motor first with the engine topping up. Values are in `tools/pcm-flash/patches/`. Every patch states the stock values it expects and is refused if they don't match.

**Stage 1: safe on the stock MCM.** It only changes the EV power budget. The DMCM's own limits (~10 kW, `0x141`) still cap what the motor delivers.

| Table | Stock 3150 (W, by SOC row 40/45/60/70/80 %) | Stage 1 |
|---|---|---|
| EV budget at high SOC on a descent, 1BD66 (table 1BE6C) | 3000 / 3000 / 3000 / 6000 / 8000, the same at every speed | 3000 / 5000 / 8000 / 10000 / 12000 |
| **EV budget, normal**, 1BDCA (table 1BE80) | 3500–6000 at 10–40 km/h, 3000 above (7000 at 80 % SOC) | Same values, so the table switch causes no step |

At 45–50 % SOC, stage 1 is up to 1000 W **below** stock around 30–40 km/h.

**Stage 2: DO NOT FLASH.** Checked 28 Dec 2026: it cannot reach its targets. The efficiency maps 17E98/17EAC/17EC0 stop at 14 kW battery power in (13 kW charging) and it leaves them unchanged, so assist and EV top out at about 9–13 kW above 1000 rpm. It needs a redesign. It was meant for Open-sight only, with the MCM reporting higher limits in 0x141, 0x261, 0x169 and 0x179.

| Item | Stock | Stage 2 | Check |
|---|---|---|---|
| EV budget, both tables | as above | 3000 / 6000 / 12000 / 16000 / 20000 | Pack power and SOC drain |
| Motor torque cap 1824C (0.02 Nm) | ±5000 (100 Nm) | ±6000 (120 Nm) | The CVT's 175 Nm total ceiling (0x13D) still clamps engine + motor |
| Assist power vs rpm 1822C (500…6300 rpm) | 4974 / 9215 / 10000 / 10000 / 8939 / 6996 / 6763 / 0 | 6000 / 12000 / 18000 / 20000 / 20000 / 20000 / 20000 / 0 | ≤ 120 Nm at every rpm |
| Regen power vs rpm 1823C | −5236 … −14000 … 0 | −6000 / −12000 / −16000 / −18000 / −18000 / −14000 / −12000 / 0 | Pack charge acceptance |
| Battery discharge cap 18338 | 13000 W | 20000 W | |
| Battery charge cap 18372 | −10700 W | −15000 W | |

**Not touched yet:** the cruise-assist maps (1B2A0 vacuum map × 1B268 SOC gain) and the pedal threshold 16F78. Change those after stage 1 logs show how the budget behaves. Sustained motor-first is energy-limited: the 34S2P pack holds well under 1 kWh usable, which is why everything above is SOC-scaled.

## 6. Writing our own flasher (only if needed)

If HondaReflashTool won't flash the RBJ PCM, there's a low-risk way in:
1. Log the bus passively with the ESP32 logger while T1 (a stock flash) runs through any working tool.
2. That gives the exact session, unlock and transfer sequence.
3. Add a `flash` command to `pcm_diag.py` that replays it with our RWD, and test it only on the bench PCM.

Guessing the sequence without a capture risks leaving a PCM in boot mode, so I haven't written that part.
