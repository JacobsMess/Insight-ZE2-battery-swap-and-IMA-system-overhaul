# pcm-flash: Honda RBJ PCM backup, RWD patching and rebuild

Plan, background and test procedure: [docs/pcm-reflash-plan.md](../../docs/pcm-reflash-plan.md).

| File | What it does |
|---|---|
| `honda_rwd.py` | Parse, decrypt, re-encrypt and rebuild 0x5A RWD files. `info` / `decrypt` CLI |
| `patch_rwd.py` | Apply a JSON patch set to a stock RWD. Checks the expected stock values, keeps patches inside the calibration area, rebalances byte 0x8400, rebuilds, and re-decrypts the output to verify it. With `--ref 3150.RWD` it relocates a set onto any other 1 MB J-series version (J510–J680, 3050/3060) |
| `pcm_diag.py` | Read-only over CAN: `ident` (VIN, calibration ID), `volts` (OBD PID 0x42), `seed` (requests a seed, sends no key), `backup` (stores the matching stock RWD plus SHA-256) |
| `canbus.py` | Opens the adapter for every tool: `board[:host or /dev/ttyUSB0]` (the logger board in diag mode; the Linux path with Windows-only clone cables), `j2534` (OpenPort 2.0; Linux via dschultzca/j2534), `slcan:<port>`, `socketcan:<if>`, `gs_usb`. [docs/linux-obd.md](../../docs/linux-obd.md) |
| `preflight.py` | Run right before every flash; exit 0 only on GO. Checks the file (sums, byte-exact rebuild), a SHA-verified backup of the **exact** version, that every change from that backup is in the calibration area, that the PCM's F181 is exactly that version, and 12.5–14.8 V |
| `patches/` | `canary` (1-cell test), `motor-first-stage1` (safe on the stock MCM), `motor-first-stage2` (**do not flash**: cannot reach its power targets, needs a redesign), `captur-68s` (**only with the tuned MCM and a 68S pack**, model values, never run) |

Flashing itself is done with [HondaReflashTool](https://github.com/bouletmarc/HondaReflashTool) and a J2534 adapter (J's Mongoose clone on Windows, bench first): step-by-step, bench order and recovery in [docs/pcm-flash-guide.md](../../docs/pcm-flash-guide.md). Edits are easiest in the Insight Live calibration editor, which exports through `patch_rwd.write()`.

```bash
pip install python-can can-isotp pytest
python honda_rwd.py info 37805-RBJ-3150-M1.RWD
python patch_rwd.py patches/canary.json 37805-RBJ-3150-M1.RWD canary-3150.RWD
python patch_rwd.py --ref 37805-RBJ-3150-M1.RWD patches/canary.json 37805-RBJ-J540-M1.rwd.gz canary-J540.RWD
python pcm_diag.py --interface slcan --channel /dev/ttyACM0 --bitrate 500000 ident
python pcm_diag.py --interface board ident             # logger board in diag mode (Wi-Fi)
python pcm_diag.py --interface j2534 ident             # OpenPort 2.0 on Linux
python pcm_diag.py --interface slcan --channel /dev/ttyACM0 backup --rwd-dir ~/Desktop/Insight/rwd
python preflight.py edited.RWD --backups backups --interface slcan --channel /dev/ttyACM0
RWD_DIR=~/Desktop/Insight/rwd python -m pytest -q tests     # real-file tests run only with RWD_DIR set
```

The stock PCM, CVT and MCM RWDs are in `firmware/stock-rwd/`. The originals are also in the project files (`uploads/hearth/77d4dcb5…`, a tar.gz) and every J-series version is in `insight/rwd-library/HondaCalibFiles_RBJ_and_CRZ_IMA.tar` (from bouletmarc/HondaCalibFiles).

**Relocation.** Each patch is located in the target by the reference's bytes around it (±64 down to ±4 B, first unique match wins), and patches within 0x200 of each other must move by the same offset. Anything else is refused. All three sets relocate onto J510–J550, J570/J580, J610–J650, J670/J680 and 3050/3060 (EV tables −0x3E8…+0x1260, motor/battery caps −0x150…+0x2E4). Other markets' 1 MB images (A/L/D) have different EV tables and are refused; the 2 MB family (diag 0x0E: J040, E040, N/P/Q/T) is refused as a different layout with no 0x8400 balance byte.
