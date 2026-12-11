# Insight Live

Desktop GUI (Python, Qt) for the [Insight CAN logger board](../insight-can-logger) (ESP32VWMITM v1.1). It connects over
the board's Wi-Fi hotspot or its USB port. SavvyCAN keeps working alongside it: the GUI uses its own port (2323),
and SavvyCAN still uses GVRET on port 23.

| Tab | What it does | Wiring it needs |
|---|---|---|
| Live data | Decodes every frame in the repo's DBCs (`analysis/drive-logs-2026-12-01/ima_can.dbc`, `fcan.dbc`): 0x111, 0x115, 0x141, 0x169, 0x179, 0x231, 0x261 and the rest, plus F-CAN speed, rpm, brake and gear | Current backprobe (tap mode) |
| Diagnostics | OBD-II PIDs, DTCs (stored, pending, permanent), mode 09 IDs; UDS 0x22 identifiers (F190 VIN, F181 calibration ID and others) and 0x19 DTCs on the PCM (11, and 10 as the CR-Z address), CVT (1D) and IMA (03, 04); **Discover modules**: TesterPresent to the functional 18DB33F1 and then to each 18DA00–3FF1, listing every address that answers with its F181; the HDS IMA data list (SOC, pack V and A, torque target and actual, MCM max/min torque); clear DTCs after a confirm | Backprobe, board in diag mode |
| Calibration | Opens a PCM RWD (read-only) and lays out the tables from `analysis/firmware-j-series`: EV power budgets 1BE6C/1BE80, SOC bands, EV permits, assist and regen power caps, SOC factors, cruise-assist and regen maps, with axes and units | None (offline) |
| Mode and overrides | Board mode, and the board's own overrides: SOC remap (0x231/0x307), 0x141 limit rewrite, 0x115 assist request gain. **F12 or the red button turns every override off at once** | Inline (IMA-CAN cut), see below |

<p align="center">
  <img src="docs/live_inline.png" width="49%" alt="Live data in inline mode: real values and what the board sent">
  <img src="docs/calibration.png" width="49%" alt="Calibration viewer: EV power budget 1BE6C from the 3150 RWD">
  <img src="docs/overrides.png" width="49%" alt="Mode and overrides">
  <img src="docs/diagnostics.png" width="49%" alt="HDS IMA data list over UDS">
</p>

(Screenshots from the built-in simulator; the 1BE6C values are the real 3150 file.)

## Run

    cd tools/insight-live
    pip install -r requirements.txt
    python -m insight_live                  # Wi-Fi: join InsightCAN, host 192.168.4.1; or pick USB and the port
    python -m insight_live --sim            # try it without the car (built-in simulated board)
    python -m insight_live --rwd /path/37805-RBJ-3150-M1.RWD

The board needs the logger firmware from this branch (`tools/insight-can-logger`, control protocol 1). USB runs at
921600 baud; the GUI opens the port without toggling DTR/RTS, so connecting never resets the board.

Tests: `python -m pytest tests` (simulated board, ISO-TP, the calibration decode against the real 3150 file when
it's on the machine, and the Python override rules checked byte for byte against the firmware's C code).

## Backprobe or cut wires?

**Live data, diagnostics and the calibration viewer all work with the current backprobe (parallel tap) wiring.**
Diag mode only switches bus 0 (F-CAN) from listen-only to normal, so it acknowledges frames and can send read
requests, like any scan tool on the OBD port.

**The overrides need IMA-CAN cut at the MCM, with the board inline.** On a parallel tap the board can only add
frames, not change them: the MCM's own 0x231 and 0x141 still reach the PCM, so the PCM gets two different copies of
the same ID every cycle. Both transmitters also collide in arbitration (same ID, different data), which turns into
bit errors and error frames. So the firmware only rewrites in inline mode, and only forwards in inline mode.

Inline wiring on this two-channel board:

- Bus 0 (pins 5/2) to the PCM side of IMA-CAN, bus 1 (pins 6/3) to the MCM side (MCM connector A8/A9).
- Use an adapter or pigtail at the MCM connector rather than cutting the loom, with a **bypass plug** that rejoins
  the halves. If the board loses power the bus is open: the PCM loses the MCM, sets the IMA light, and latches the
  MCM values to zero until the next key cycle. Power the board from something that won't drop mid-drive.
- Measure CANH-CANL on each half with the bus split: about 120 ohm means that half has lost its terminator, so close
  that channel's solder bridge; about 60 ohm means leave it open.
- Both channels go to IMA-CAN, so there is no F-CAN tap and no diagnostics through the board while inline.
- Bus 1 (MCP2515) must be receiving first: run once in tap mode on the car so the board confirms and stores its
  crystal. The board refuses inline until then, because a wrong crystal guess in normal mode would put error frames
  on the bus.

Overrides are never stored: they are off after every reset, and leaving inline mode switches them off. Inline mode
itself is stored, because the board must forward from power-up when it's wired inline.

## Files

| File | Job |
|---|---|
| `insight_live/link.py` | TCP or serial connection, command/reply, frame stream, subscriptions |
| `insight_live/decode.py` | DBC decode per bus and mode |
| `insight_live/diag.py` | ISO-TP client, OBD-II and UDS reads, HDS IMA data list decode |
| `insight_live/calib.py` | RWD read-only loader, descriptor decode, the table catalog |
| `insight_live/overrides.py` | override settings, and the Python copy of the board's rewrite rules |
| `insight_live/sim.py` | simulated board (same protocol) |
| `insight_live/app.py` | the Qt window |
