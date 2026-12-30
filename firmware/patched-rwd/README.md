# Patched PCM files

Built from the stock 3150 and 3160 PCM files with `tools/pcm-flash/patch_rwd.py`. **None has been flashed or run.** Rebuilding them from the
patch sets in this repo gives identical files.

| File | Status |
|---|---|
| `canary-*.RWD` | One-cell change, to test the flashing procedure on a bench PCM |
| `motor-first-stage1-*.RWD` | Written for the stock MCM. Bench PCM first |
| `motor-first-stage2-*.RWD` | **Do not flash.** It can't reach its power targets and needs a redesign |

The number must match the version installed in the car. Read [the flashing guide](../../docs/pcm-flash-guide.md) and run `preflight.py` first.
