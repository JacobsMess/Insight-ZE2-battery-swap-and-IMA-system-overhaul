# pcm-flash: Honda RBJ PCM backup, RWD patching and rebuild

Plan, background and test procedure: [docs/pcm-reflash-plan.md](../../docs/pcm-reflash-plan.md).

| File | What it does |
|---|---|
| `honda_rwd.py` | Parse, decrypt, re-encrypt and rebuild 0x5A RWD files. `info` / `decrypt` CLI |
| `patch_rwd.py` | Apply a JSON patch set to a stock RWD. Checks the expected stock values, keeps patches inside the calibration area, rebalances byte 0x8400, rebuilds, and re-decrypts the output to verify it |
| `pcm_diag.py` | Read-only over CAN: `ident` (VIN, calibration ID), `seed` (requests a seed, sends no key), `backup` (stores the matching stock RWD plus SHA-256) |
| `patches/` | `canary` (1-cell test), `motor-first-stage1` (safe on the stock MCM), `motor-first-stage2` (Open-sight only) |

Flashing itself is done with [HondaReflashTool](https://github.com/bouletmarc/HondaReflashTool) and a J2534 adapter.

```bash
pip install python-can can-isotp pytest
python honda_rwd.py info 37805-RBJ-3150-M1.RWD
python patch_rwd.py patches/canary.json 37805-RBJ-3150-M1.RWD canary-3150.RWD
python pcm_diag.py --interface slcan --channel /dev/ttyACM0 --bitrate 500000 ident
python pcm_diag.py --interface slcan --channel /dev/ttyACM0 backup --rwd-dir ~/Desktop/Insight/rwd
RWD_DIR=~/Desktop/Insight/rwd python -m pytest -q tests     # real-file tests run only with RWD_DIR set
```

Honda firmware is not committed. The stock RWDs are in the project files (`uploads/hearth/77d4dcb5…`, a tar.gz).
