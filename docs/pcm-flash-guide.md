# Flashing an edited PCM calibration with HondaReflashTool, and recovering from a bad flash (12 Dec 2026)

This is the step-by-step for writing a calibration made in the Insight Live **Calibration editor** (or with `tools/pcm-flash/patch_rwd.py`) to the ZE2 PCM. It uses the open-source [HondaReflashTool](https://github.com/bouletmarc/HondaReflashTool) (HRT) and **J's green Mongoose Pro clone** (the adapter that already works with HDS) on a borrowed Windows PC. HRT lists Mongoose among the J2534 adapters it works with, clones included, but a clone is the usual cause of a dropped write, so everything is proven on the bench PCM first. It goes with [pcm-reflash-plan.md](pcm-reflash-plan.md), which covers why and what to change.

**Rule zero: every first flash goes onto the bench PCM (eBay 37820-RBJ-E76), never the car.** The car follows only after the bench steps B1–B4 pass.

## 1. What replaces what in HTS

| HTS feature | Here |
|---|---|
| Labelled tables per ROM version ("definitions") | Insight Live → **Calibration editor**. 26 labelled IMA tables (EV budget main/alternate, SOC bands, assist/regen caps, torque cap, battery caps, cruise-assist maps, auto-stop SOC permit). Opens any 1 MB J-series version (J510–J680, 3050/3060, 3150/3160) by locating each table in that version from the 3150 reference; a table whose values differ in that version is shown greyed out, never guessed |
| Edit values and axes, compare with stock, undo | Same tab: double-click to edit; changed cells turn orange with the stock value in the tooltip; "Changes from stock" lists every cell; Undo/Redo (Ctrl+Z / Ctrl+Y), Revert all. Values above stock limits are flagged as needing Open-sight |
| Checksum and build | **Export patched RWD** runs `patch_rwd.py`: stock-value exact match, calibration area only, 0x8400 balance byte, rebuild, re-decrypt and compare. A `.json` patch set is saved alongside |
| Load a map / share a tune | **Load patch set** (the presets in `tools/pcm-flash/patches/` or any exported `.json`), relocated to your version automatically |
| Datalogging | Live data tab → **Start CSV log** (every decoded IMA/F-CAN signal at 1–20 Hz, plus engine PIDs from the PCM in diag mode); **Gauges** tab |
| DTC read/clear, ECU info | Diagnostics tab (already there) |
| Flash write | Insight Live → **Flash and recover** tab → **Flash...**: runs every preflight check, then starts **HondaReflashTool + the Mongoose clone** with the file path on the clipboard (§4a). We don't write our own unlock or flashing code |
| Recovery mode | **Recover (re-flash stock backup)...** on the same tab: finds the stock backup for the PCM's calibration ID, checks it, and hands it to HondaReflashTool (§5) |
| Not brought over | VTEC, boost, launch control, fuel/ignition tuning, immobiliser bypass (removes theft protection), full ROM/RAM reads (need security unlock) |

## 2. Kit

- **Green Mongoose Pro clone** with the Windows J2534 driver it came with (the one HDS already uses). The black "Compatible HDS" clone is the spare, for recovery (§5).
- **Borrowed Windows PC** with HondaReflashTool from its [releases page](https://github.com/bouletmarc/HondaReflashTool/releases) (or `bin/debug` in the repo). On mains power; sleep, screen saver and Windows Update off for the session; in Device Manager turn off USB power saving ("Allow the computer to turn off this device") for the adapter and its USB root hub; plug the adapter straight into the PC, no hub or extension.
- **Linux laptop with the logger board** for `pcm_diag.py`, `preflight.py` and Insight Live (`--interface board`, see [linux-obd.md](linux-obd.md)). Disconnect the board's tap or switch it to tap mode before HRT connects, so only one tool talks on the bus.
- **13.5 V, ≥5 A bench supply** for the bench PCM; a **battery charger** on the car for the car flash.
- Bench harness with a female OBD socket (pinout in [linux-obd.md](linux-obd.md)); the PCM pin numbers are still the open item in the reflash plan.
- A USB stick to carry the stock backup, the edited RWD and its `.json` between the laptops.
- The stock RWD for the PCM's exact version: `insight/rwd-library/HondaCalibFiles_RBJ_and_CRZ_IMA.tar` has every J-series one.

## 2a. Wiring, CAN only

- HRT talks to the PCM over **CAN only**: ISO-TP, 29-bit IDs (18DA11F1 / 18DAF111), 500 kbit/s, on the DLC's **pin 6 (CAN-H) and pin 14 (CAN-L)**. No K-line, no serial TX/RX.
- **No write-enable pin.** The PCM's own bootloader does the write over CAN, exactly as a dealer flashes it through the DLC without opening the box. The SH7058's FWE/MD pins and its serial port only matter for boot-mode programming, the last resort if the bootloader itself were damaged, and an RWD write never touches the bootloader.
- Bench PCM: +B (constant 12 V), IG1, grounds, and F-CAN H/L to the Mongoose's pins 6/14. Put a 120 Ω across CAN-H/L at the PCM end if the bench bus has no other node terminating it.
- **PCM only.** HRT can address only the engine ECU (0x10, 0x11, 0x0E in its platform list). The CVT (0x1D) and the MCM's BECM/DMCM (0x03/0x04) are outside it, and we have no editing tooling for their RWDs. Honda's HDS "J2534 Rewrite" updates those with Honda's own stock files only.

**Clone checks before the first real write (bench):** HRT connects and reads ECU info five times in a row without an error; a stock re-flash (B1) completes twice. If either fails, try the black clone, then stop and reconsider before touching the car.

## 3. How HRT writes our file

HRT has two security unlocks. The one that matters here (0x27 0x01) is the "all 2007+ Honda" one: it can **write a firmware file (.rwd/.gz)** but can't read the ROM or write a full .bin. The other (0x27 0x41) reads and writes full ROMs but only on the ECUs HRT lists (2006–10 Civic, Ridgeline, CR-V, RDX, Freed), not RBJ. So:

- we write **.RWD files** (what the editor exports), never a .bin;
- the RWD covers 0x8000 upwards only, so **the bootloader below 0x8000 is never touched**. That's what makes recovery possible (§5);
- "Read ROM" in HRT will most likely fail on RBJ. Try it on the bench (B0); nothing depends on it.

HRT's button names change between versions. The steps below say what to do; pick the matching control in your copy (connect the J2534 device, read ECU info, write/flash a firmware .rwd file).

## 4. Procedure

### Every flash, bench or car

| # | Do | Pass |
|---|---|---|
| 1 | Logger board in diag mode, then `python pcm_diag.py --interface board ident` | VIN + calibration ID (F181) reported, 37805-RBJ-xxxx, 1 MB family |
| 2 | `python pcm_diag.py --interface board backup --rwd-dir <stock RWDs>` (once per PCM) | `backups/<VIN>_<cal>_<date>.RWD` + `.json` with SHA-256 |
| 3 | Open that same stock RWD in the Calibration editor, edit (or Load patch set), **Export patched RWD** | Export report ends "verified by re-decrypting" |
| 4 | `python preflight.py edited.RWD --backups backups --interface board --volts <meter>` | All five lines PASS and **GO** (file, backup, diff, pcm, battery) |
| 5 | Close the Linux tools and put the logger board in tap mode (or unclip it). Copy the files to the Windows PC. Plug the Mongoose into the OBD socket. Charger/PSU on, ignition ON, engine OFF, all loads off (lights, fan, radio) | |
| 6 | HRT: pick the Mongoose J2534 device, connect, read ECU info | HRT sees the PCM |
| 7 | HRT: write firmware file, choose `edited.RWD` | Completes. **Do not touch anything until it says it's done** |
| 8 | Ignition OFF for 30 s, ON again. Unplug the Mongoose. Back on Linux, board in diag mode: `pcm_diag.py --interface board ident` | Same calibration ID as step 1 |
| 9 | Insight Live: Diagnostics → DTCs on PCM and IMA, then Live data / Gauges | No new DTCs; IMA values look like before |

`preflight.py` without the board: `--cal-id <F181 from step 1> --volts <meter reading>`. It refuses (NO-GO) if the backup is missing or altered, the PCM runs a different version than the file, any byte outside the calibration area changed, or the supply is outside 12.5–14.8 V.

**Version upgrades are not edits.** If the PCM runs J540 and you want 3150's calibration, that's a Honda update (HDS or HRT with the stock 3150 file); preflight refuses an edited file whose version doesn't match the PCM. The editor edits J540 directly, so you don't need the upgrade.

### 4a. The same steps from Insight Live (Flash and recover tab)

The tab does steps 4–5 for you and points you through 6–7. HRT has no command-line options, so the hand-off is: checks, then start HRT, then paste the path.

1. Fill in once (remembered): the path to HRT's `FlashToolTest.exe`, and the `backups` folder made by `pcm_diag.py backup`. **File to flash** fills in when you export from the Calibration editor.
2. Board in diag mode → **Read from PCM** fills in the calibration ID (F181) and supply voltage (PID 0x42). Without the board, type the ID from step 1 and a meter reading.
3. **Flash...** runs `preflight.py`'s five checks and shows them. Any FAIL is NO-GO and nothing starts.
4. On GO it shows the file and the HRT steps; **OK** disconnects Insight Live from the board (so nothing of ours is on the bus during the write), puts the file's path on the clipboard and starts HRT.
5. In HRT: Scan for J2534 Devices → Select Adapter → Connect ECU → **Flash Firmware (.bin|.rwd|.gz)** → paste the path (Ctrl+V) in the Open box → Enter. Unplug the logger board/CANable from the DLC before Connect ECU.

Insight Live never sends a security-access, erase or transfer request; the write is entirely HRT's.

### Bench order (eBay PCM) before the car

| Step | File | Proves |
|---|---|---|
| B0 | (HRT "Read ROM", optional) | Whether a full read works on RBJ; save it off the laptop if it does |
| B1 | the **stock** RWD from the backup | Harness, adapter and HRT work |
| B2 | `canary` (1 cell, 8000 → 8001 W) | The PCM accepts a rebuilt file (the header-1 question) |
| B3 | your edited file | Your calibration flashes |
| B4 | the stock RWD again | **The recovery path works**; do this before ever flashing the car |

Then the car: steps 1–9 with the charger on, the car's own PCM (a swapped PCM needs immobiliser pairing), and a drive log (Start CSV log) afterwards.

## 5. Recovery: what to do if a flash fails

HTS sells a "recovery mode". HRT has no separately documented one, and doesn't need it for our case: an RWD write never touches the bootloader, so a PCM whose write was interrupted is left **in the bootloader, which still accepts a new RWD write**. Recovery means writing the stock backup again.

**If a write stops part-way (error, cable knocked, laptop crashed):**

In Insight Live: **Flash and recover** tab → enter the calibration ID the PCM reported before the flash (it's in the backup's file name; the PCM may not answer while it sits in the bootloader) and the supply voltage → **Recover (re-flash stock backup)...**. It picks the newest backup recorded for exactly that ID, re-checks its SHA-256, and hands it to HRT. By hand:

1. **Leave the PCM powered.** Don't turn the ignition off or pull the supply. Honda's advice in the [diag.net case](https://diag.net/discussion/stooitvcxf72kegdneqk4w30ht) below was the same: keep the module powered and retry.
2. Check the supply is still 12.5–14.8 V. Fix it if not.
3. Close and restart HRT. Reconnect the Mongoose (re-plug USB if Windows lost it).
4. Write the **stock backup RWD** from `backups/` (same version, SHA-256 checked by preflight), not the edited file.
5. When it completes: ignition off 30 s, on, `pcm_diag.py ident`, clear DTCs, check Live data.

**If HRT no longer identifies the PCM:**

6. Power-cycle the PCM once (bench: PSU off 10 s; car: ignition off 30 s), then retry steps 3–4. A tool that lost the session sometimes only finds the PCM again after a fresh power-up.
7. Try Honda's own tool: HDS "J2534 Rewrite" with the Mongoose (it already works with HDS) writes Honda's stock RWDs, and our backup is the exact Honda file. It uses Honda's own programming sequence, so it's the best second opinion. A Honda dealer can do the same.
8. Try the black "Compatible HDS" clone (driver installed on the Windows PC beforehand). A [diag.net thread](https://diag.net/discussion/stooitvcxf72kegdneqk4w30ht) has a bricked Honda PCM that several interfaces couldn't see, which Honda's own VCM II recovered.
9. HTS as the paid fallback: its VIP licence includes a recovery mode for RBJ PCMs (see `docs/hts-guide.md`, PR 13). Ask HTS first whether it recovers a PCM HRT left in the bootloader.

**If none of that works:**

- **Bench PCM:** that's what it's for. Set it aside (boot-mode programming of the SH7058 through its debug pins is a specialist job) and get another bench unit before going further.
- **Car PCM:** this is why B1–B4 come first. Tow/trailer to a Honda dealer for a reprogram to stock; a replacement PCM needs immobiliser pairing with HDS.

**If the car runs but misbehaves after a good flash:** write the stock backup (steps 3–9), then compare your drive log with an earlier one.

## 6. What we deliberately don't do

- No security-access (seed/key) or flashing code of our own. HRT and Honda's tool own the write path; `pcm_diag.py seed` only asks for a seed. The Flash and Recover buttons only run our checks and start HRT.
- No full ROM or live RAM reads (both need the unlock). The firmware analysis works from the RWDs.
- No immobiliser bypass on the road car.
