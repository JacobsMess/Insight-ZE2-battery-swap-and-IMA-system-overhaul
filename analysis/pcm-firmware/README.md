# PCM / CVT firmware and EV-cruise analysis (9 Dec 2026)

- [independent-fuelling-trace.md](independent-fuelling-trace.md): verified archive inventory, PCM fuel-cut and cylinder-idle paths, and road-log cross-check.
- [pcm-fuelling-and-mitm.md](pcm-fuelling-and-mitm.md): how the PCM gates and exits EV cruise, verification of earlier findings, and what a MCM-PCM MITM or MCM recalibration can achieve.
- [ima-reference-assessment.md](ima-reference-assessment.md): review of jamiejones85/honda-ima-reference against this car's logs.

Firmware images are not committed. Scripts (Python 3; `capstone>=6` for `sh_dis.py`, `pandas` for the log scripts):

| Script | Use |
|---|---|
| `rwd.py OUTDIR FILE...` | Decrypt Honda `Z` (0x5A) RWD/RWD.gz to `.bin`, checks file and sum-to-zero checksums |
| `sh_dis.py BIN BASE ADDR LEN` | SH-2 big-endian disassembly with PC-relative pool values |
| `mbx2.py BIN BASE START END` | Trace call arguments (r4..r7); used to find CAN mailbox setup (`0x394d0`, `0x3901c` in 37805-RBJ-3090; `0x26c20` in 37806-RBJ-3090) |
| `xref.py BIN BASE ADDR[,ADDR]` | Find code loading a RAM address (mov.l pool / movi20) |
| `can1_grid.py IN.pkl OUT.pkl` | 10 ms forward-filled grid of every IMA-CAN byte from `savvy_csv.load()` output (pickled) |
| `ev_exits.py GRID.pkl` | EV-cruise episodes and which bytes change in the 400 ms before fuel resumes |

Example: `python3 -c "import sys;sys.path.insert(0,'../drive-logs-2026-12-01');import savvy_csv;savvy_csv.load('Insight ZE2 can1.csv').to_pickle('can1.pkl')"` then `python3 can1_grid.py can1.pkl g1.pkl` and `python3 ev_exits.py g1.pkl`.
