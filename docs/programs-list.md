# Insight project: every program, and how to run it on Linux Mint (14 Dec 2026)

> Snapshot from 14 December 2026. The VCU, inverter and tuned MCM code came later and isn't listed.

Source: repo `main` (PRs up to 17 merged) plus `project files `. Everything is free.
Checked today on a clean Linux box: Insight Live 80 tests pass (3 GUI tests only failed because the test box has no display libs), pcm-flash 29 pass.

**SAFE** = fine for a casual test run. **CAR** = writes to the car or sits inline on a bus. Not for a test run.

## One-time Mint setup

```bash
sudo apt install git python3-venv python3-pip libxcb-cursor0 build-essential
git clone https://github.com/JacobsMess/insight-ze2-battery-swap-and-ima-system-overhaul ~/insight-repo
cd ~/insight-repo
python3 -m venv .venv && . .venv/bin/activate
pip install -r tools/insight-live/requirements.txt python-can can-isotp pytest esptool pandas matplotlib
sudo usermod -aG dialout $USER      # USB serial to the logger board; log out and back in once
```

Windows: install Python 3.12 from python.org, then the same `pip install …` line in a `py -m venv .venv` / `.venv\Scripts\activate` shell. Commands below are the same with `python` instead of `python3`.

## 1. Insight Live GUI (`tools/insight-live`), Linux + Windows

Desktop app for the logger board or an OBD cable: live decode, gauges, CSV log, diagnostics, calibration editor, presets, Flash and Recover, overrides, EV cruise slider, battery, checklists.

| Run | Rating |
|---|---|
| `cd tools/insight-live && python -m insight_live --sim` (simulated car, every tab) | SAFE: start here |
| `python -m insight_live --rwd ../../firmware/stock-rwd/1_Most_important/PCM_37805/37805-RBJ-3150-M1.RWD` (calibration editor, offline, export a patched RWD) | SAFE (exporting a file touches nothing) |
| `python -m insight_live` then join Wi-Fi **InsightCAN** (192.168.4.1) or pick USB `/dev/ttyUSB0`; tap mode live data, gauges, CSV log | SAFE (listen-only) |
| Diag mode: Diagnostics tab, DID scan, PID polling | SAFE-ish: read-only requests on F-CAN. Do it parked. "Clear DTCs" writes, skip it |
| Mode and overrides, EV cruise slider, inline mode | **CAR: MITM.** Needs IMA-CAN cut and the bypass plug |
| Flash and recover tab | **CAR: flashing.** Windows + HondaReflashTool + Mongoose |

Tests: `QT_QPA_PLATFORM=offscreen python -m pytest tests`

## 2. Logger firmware (`tools/insight-can-logger`), ESP32

ESP32VWMITM v1.1 firmware: F-CAN + IMA-CAN logging, SavvyCAN on port 23, GUI on 2323; tap, diag and inline modes.
Prebuilt and current with main: `insight_can_logger_v3_merged.bin` (project files, not in this repo) (v2 is older, ignore it).

```bash
esptool.py --chip esp32 -b 460800 write_flash 0x0 insight_can_logger_v3_merged.bin   # Windows: py -m esptool … --port COM5
make -C tools/insight-can-logger/test                                                 # host tests, no board needed
```

Flashing the board itself is SAFE (desk, USB). Once on the car it's SAFE in tap mode, **CAR** in inline mode. The BENCH build (`-DBENCH=1`) transmits: never on the car. From source needs ESP-IDF 5.4 (`idf.py build flash monitor`), free but large; the .bin avoids it.

## 3. PCM tools (`tools/pcm-flash`), Linux + Windows

| Script | Does | Rating |
|---|---|---|
| `honda_rwd.py info <file.RWD>` / `decrypt` | Read and decrypt RWD files | SAFE (offline) |
| `patch_rwd.py patches/canary.json stock.RWD out.RWD` (`--ref 3150.RWD` for other versions) | Apply a patch set, rebuild, verify | SAFE (offline) |
| `pcm_diag.py --interface board ident` / `volts` / `backup --rwd-dir …` | Read VIN, cal ID, volts; save matching stock backup | SAFE-ish: read-only, board in diag mode |
| `pcm_diag.py … seed` | Requests a seed (no key) | Skip; the board blocks it anyway |
| `preflight.py edited.RWD --backups backups --interface board --volts 13.6` | GO/NO-GO before a flash | Read-only itself, but it's step 1 of a **CAR** flash |
| `canbus.py` | Adapter layer (board, j2534, slcan, socketcan, gs_usb), not run directly | n/a |

Tests: `cd tools/pcm-flash && python -m pytest -q tests` (add `RWD_DIR=<folder of stock RWDs>` for real-file tests).
Ready-made patched RWDs in `firmware/patched-rwd/` (canary, motor-first stage 1 and 2): **CAR: flashing**, bench PCM first.

**Third-party, Windows only:** HondaReflashTool + Mongoose clone J2534 driver, does the actual PCM write. **CAR.** Guide: `docs/pcm-flash-guide.md`.

## 4. Analysis scripts, Linux (offline, all SAFE)

| Path | Does | Needs |
|---|---|---|
| `analysis/drive-logs-2026-12-01/` `sync_signals.py`, `events.py`, `plot_drives.py`, `narration_align.py`, `hds_uds_decode.py`, `savvy_csv.py`, `hds_indicators.py` | Decode and sync the 1 Dec SavvyCAN logs, events, plots, HDS video readout | pandas, cantools, matplotlib; `hds_indicators.py` also scipy + `sudo apt install ffmpeg`. Raw logs are not in the repo |
| `analysis/becm-can-map/verify_becm_map.py <can1.csv> <can2.csv> <signals.csv>` | Checks the contributed BECM CAN map against logs | pandas |
| `analysis/pcm-firmware/` `rwd.py`, `mbx2.py`, `sh_dis.py`, `xref.py`, `can1_grid.py`, `ev_exits.py` | PCM firmware decode/disassembly, EV-exit analysis | `pip install capstone` for `sh_dis.py` |
| `analysis/firmware-j-series/scripts/` (`maps/`, `ev2/`, `mcm/`, `mcm2/`) | J-series PCM/CVT/BECM/DMCM table dumps, V850/M32R disassemblers | Firmware tars from `insight/rwd-library/` |
| `project files fw-analysis/*.py` | Earlier copies of the PCM scripts (now in `analysis/pcm-firmware`) | Use the repo versions |

## 5. Board design generators (dev only, not needed for a test run)

| Path | Does | Platform |
|---|---|---|
| `boards/mcm-replacement/generator/` | Open-sight KiCad schematic/PCB generator, checks, JLC export | Linux, KiCad 7 Python + Freerouting (Java) |
| `boards/mcm-replacement/mechanical/mcm_outline.py`, `pin_check.py` | Fit-check plates → STEP/3MF/FCStd | `pip install cadquery` |
| `boards/mcm-spoof/hw/`, `firmware/`, `tests/` | Option A spoof board: KiCad builders, ESP32-S3 firmware with QEMU sim (`sim/run_sim.sh`), pytest | ESP-IDF 5.4; `python3 -m pytest` (parked option) |

## Leftover "OpenPort 2.0" text that should say Mongoose

The flash is done with the Mongoose clone, but these still say OpenPort:
- `tools/insight-live/insight_live/flasher.py` lines 4, 32, 34, 42, 120 (the Flash and Recover steps shown in the GUI)
- `tools/insight-live/insight_live/checklists.py` line 36 (Bench B1)
- `tools/insight-live/README.md` line 15 ("OpenPort on the DLC for the write")
- `canbus.py` Windows DLL list only has the OpenPort path, so `--interface j2534` on Windows needs `J2534_LIB=<Mongoose DLL>`

The Linux `--interface j2534` mentions (README line 45, `obd.py`, `canbus.py`, `pcm_diag.py`, `app.py` tooltip, `docs/linux-obd.md`) are correct: the Mongoose has no Linux driver, so j2534 on Linux really does mean a genuine OpenPort.

## Suggested Mint test run (no car risk)
1. Setup above, then `python -m insight_live --sim` and click through every tab.
2. `--rwd` with `firmware/stock-rwd/1_Most_important/PCM_37805/37805-RBJ-3150-M1.RWD`, try the Stage 1 preset, export.
3. Flash v3 .bin to the logger, connect in tap mode on the car, watch Live data and Gauges, log a CSV.
