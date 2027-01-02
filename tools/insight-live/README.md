# Insight Live

Desktop GUI (Python, Qt) for the [Insight CAN logger board](../insight-can-logger) (ESP32VWMITM v1.1). It connects over
the board's Wi-Fi hotspot or its USB port, or **straight to an OBD cable** (OpenPort 2.0 via J2534, CANable,
SocketCAN; Linux included): see [docs/linux-obd.md](../../docs/linux-obd.md). With a cable it works like the board
in diag mode (F-CAN live data, diagnostics, logging, gauges), under the same read-only rule. SavvyCAN keeps working alongside it: the GUI uses its own port (2323),
and SavvyCAN still uses GVRET on port 23.

| Tab | What it does | Wiring it needs |
|---|---|---|
| Live data | Decodes every frame in the repo's DBCs (`analysis/drive-logs-2026-12-01/ima_can.dbc`, `fcan.dbc`): 0x111, 0x115, 0x141, 0x169, 0x179, 0x231, 0x261 and the rest, plus F-CAN speed, rpm, brake and gear. **Start CSV log**: one wide CSV (fixed header) of every signal matching the filter at 1–20 Hz, blank when not seen for 1 s; optionally also polls engine PIDs from the PCM (rpm, speed, load, MAP, timing, fuel trims, ECT, IAT, throttle, pedal, module voltage; only those the PCM supports) | Current backprobe (tap mode); PIDs need diag mode |
| Gauges | Nine big-number gauges with bars, each picking any decoded signal or logged PID (SOC, motor torque, request, pack power and voltage, discharge limit, speed, rpm, EV/cylinder-idle by default); choices are remembered | As Live data |
| Diagnostics | OBD-II PIDs, DTCs (stored, pending, permanent), mode 09 IDs; UDS 0x22 identifiers (F190 VIN, F181 calibration ID and others) and 0x19 DTCs on the PCM (11, and 10 as the CR-Z address), CVT (1D) and IMA (03, 04); **Discover modules**: TesterPresent to the functional 18DB33F1 and then to each 18DA00–3FF1, listing every address that answers with its F181; the HDS IMA data list (SOC, pack V and A, three battery temperatures, seven module voltages, inverter V and A, torque target and actual, MCM max/min torque; "no data" where the module sends FF); clear DTCs after a confirm; **DID scan / poll** (ported from MCMreader's `did_scan`): ReadDataByIdentifier over a DID range on the BECM 03, DMCM 04, PCM 11/10 or CVT 1D, listing every DID that answers and every refusal other than "not supported" (0x33 = needs security access), stopping after 20 timeouts in a row; poll a list of DIDs to CSV. Through the board, so no J2534 adapter is needed; still 0x22 only | Backprobe, board in diag mode |
| Calibration editor | **One-click presets**: *Stage 1 EV budget* (motor-first-stage1.json, relocated onto the open version), *Auto-stop off* (189B8 and 189C4 set to 101 %, so SOC never reaches them), *Stock* (revert everything); each is one undo step. Opens a stock PCM RWD of **any 1 MB J-series version** (J510–J680, 3050/3060, 3150/3160) and lays out the 26 labelled tables from `analysis/firmware-j-series`: EV power budgets 1BE6C/1BE80, SOC bands, EV permits, assist and regen power caps, torque and battery caps, SOC factors, cruise-assist and regen maps, auto-stop SOC permit, with axes and units. Edit values and axes (axes must stay in order), diff against stock (orange cells, "Changes from stock" list), **chart vs stock** beside the table (curves with stock dashed, stock/edited heatmaps on one scale, a difference map labelled with each change and its %, and a 3D surface over a stock wireframe), undo/redo, revert, **Load patch set** (presets in `tools/pcm-flash/patches/`), and **Export patched RWD** through `patch_rwd.py` (exact stock match, balance byte, rebuild, re-decrypt check) with the `.json` patch set alongside. Flash it with HondaReflashTool: [docs/pcm-flash-guide.md](../../docs/pcm-flash-guide.md) | None (offline) |
| Flash and recover | PCM only. **Flash...** runs every `preflight.py` check (file sums, SHA-verified stock backup of the same version, calibration-area-only diff, PCM F181 match, 12.5–14.8 V) and only on GO disconnects from the board, puts the file path on the clipboard and starts HondaReflashTool. **Recover...** does the same with the stock backup for the PCM's calibration ID. **Read from PCM** fills in F181 and PID 0x42 volts. We never unlock or write the PCM ourselves: [docs/pcm-flash-guide.md](../../docs/pcm-flash-guide.md) §4a, §5 | Diag mode for Read from PCM; OpenPort on the DLC for the write |
| Mode and overrides | Board mode, and the board's own overrides: **SOC remap, bottom of the range only** (0x231/0x307: real 30 % reported as 52 %, blending back to the real value at a 72 % knee and passing through above it, so the PCM's own charge stop and regen cut-off stay stock; slewed at 0.5 %/s from the real value so the PCM never sees a step), 0x141 limit rewrite, 0x115 assist request gain. **F12 or the red button turns every override off at once** | Inline (IMA-CAN cut), see below |
| EV cruise | **Slider EV cruise** (analysis/firmware-j-series/ev-cruise-slider.md): cap, SOC floor, ARM, slider, CANCEL (Esc). The board replaces the PCM's 0x115 request with the slider's torque only while the PCM is already in an all-cylinder-idle coast (which also enforces its own 25/22 km/h floor), in D, accelerator at rest, brake released, battery allowance > 2 kW (stay 1.5 kW), SOC above the floor, MCM/BECM status nominal. Ramps in at 20 Nm/s from the PCM's own request, capped at the cap and the MCM's 0x141 max. **Passes the PCM's request straight back in the same frame** on brake, accelerator, a status flag change, any missing input frame, a mode other than drive, or F12; **ramps out over 0.3 s** if the PCM signals it's about to refuel (0x173 B0 bit 6), leaves the cut, SOC/allowance drop, you disarm, or this window goes quiet for 0.5 s. After any cancel the slider must go back to 0 before it can drive again | Inline, plus a brake opto on GPIO33 (below) |
| Battery | The BECM's frames from the contributed J550 map: SOC (and what the PCM sees when remapped), temperature, pack V, power and current, charge/discharge allowances and their targets, headroom, the 0x261 torque limit, BECM state and flag bytes against the values seen on every logged drive (yellow = bit with a known-open meaning, red = never seen before) | Tap or inline |
| Test checklists | Bench B1–B4 (flash order), SOC MITM drive, coast time-cap run, highway coast ratio run, EV cruise slider bench-then-road. **Set up logging** switches the board to the mode the run needs, sets the signal filter and rate, and starts the CSV log; ticks and notes save to JSON | As each run says |

<p align="center">
  <img src="docs/live_inline.png" width="49%" alt="Live data in inline mode: real values and what the board sent">
  <img src="docs/calibration_editor.png" width="49%" alt="Calibration editor: EV power budget 1BE6C in J540, two cells edited">
  <img src="docs/gauges.png" width="49%" alt="Gauges">
  <img src="docs/overrides.png" width="49%" alt="Mode and overrides">
  <img src="docs/diagnostics.png" width="49%" alt="HDS IMA data list over UDS">
  <img src="docs/calibration_charts.png" width="98%" alt="Calibration editor charts: Stage 1 EV budget against stock 3150 as curves, difference, 3D and heatmaps">
</p>

(Screenshots from the built-in simulator; the 1BE6C values are the real J540 file, located from the 3150 reference.)

**Other versions.** The catalog's addresses are 3150/3160/3090's. For any other version the editor finds each
table by its own bytes in a reference 3150 (or 3160) RWD, picked up automatically from the same folder, or chosen
with **Reference RWD...** (remembered). A table counts as found only if its axes and data turn up with identical
values and its descriptor points at exactly those arrays; a plain value block found only by its own bytes also has to
move by the same offset as a neighbouring table. Anything else is greyed out with the reason. On the real files the
EV budgets, torque cap and assist/regen/battery caps are found in all 16 J-series versions; older lines (J510–J550,
J610–J650) differ in a few EV-permit words, which stay unavailable there.

## Run

    cd tools/insight-live
    pip install -r requirements.txt
    python -m insight_live                  # Wi-Fi: join InsightCAN, host 192.168.4.1; or pick USB and the port
    python -m insight_live --sim            # try it without the car (built-in simulated board)
    python -m insight_live --obd j2534      # OBD cable: OpenPort 2.0 (or slcan:/dev/ttyACM0, socketcan:can0)
    python -m insight_live --rwd /path/37805-RBJ-J540-M1.rwd.gz     # opens the calibration editor

The board needs the logger firmware from this branch (`tools/insight-can-logger`, control protocol 2: new `soc=`
fields, `evc=` and the `hb` keep-alive). USB runs at
921600 baud. On Linux the GUI releases RTS before DTR when it opens the port, so connecting doesn't reset the board
(checked on J's board, 1 Jan 2027; not checked on Windows). The port list shows USB devices by name, likely loggers first. Don't pick
the Mongoose cable: it is a serial port too, but not the logger. "No reply" on the right port means old firmware.

Tests: `QT_QPA_PLATFORM=offscreen python -m pytest tests` (simulated board, ISO-TP, CSV logging and PID polling, the
editor on a synthetic RWD, GUI smoke tests, and the Python override rules checked byte for byte against the
firmware's C code, including six random coast drives through the slider state machine). Presets are tested on every
J-series RWD in `RWD_DIR`. With `RWD_DIR=<folder of stock 37805 RWDs>` it also opens all 16 J-series versions, checks every
located table against 3150, and checks that loading stage 2 and exporting gives the same bytes as `patch_rwd.py --ref`.

## Backprobe or cut wires?

**Live data, gauges, logging, diagnostics and the calibration editor all work with the current backprobe (parallel tap) wiring.**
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

Overrides are never stored: they are off after every reset, and leaving inline mode switches them off. **The GUI
sends a keep-alive every 200 ms; if the board hears nothing for 1.5 s it switches every override off (latched until
the GUI writes them again), and the slider ramps out after 0.5 s.** Closing the laptop is a safe way to stop.

### Brake input for the EV cruise slider

The brake isn't on IMA-CAN, and both channels are on IMA-CAN inline, so the board reads it from a wire: a PC817 opto
(pennies) with its LED on the brake switch's **normally-closed** contact (the cruise-cancel circuit, 12 V with the
pedal up) through 2.2 kΩ, and its transistor from GPIO33 to GND. The pin has a pull-up, so the board sees
"released" only while 12 V is actually there: a broken wire, a blown fuse or nothing fitted all read as braking and
the slider can't engage. Confirm on the EV cruise tab: "released" with the pedal up, "BRAKING" when pressed. Inline mode
itself is stored, because the board must forward from power-up when it's wired inline.

## Files

| File | Job |
|---|---|
| `insight_live/link.py` | TCP or serial connection, command/reply, frame stream, subscriptions |
| `insight_live/decode.py` | DBC decode per bus and mode |
| `insight_live/diag.py` | ISO-TP client, OBD-II and UDS reads, HDS IMA data list decode |
| `insight_live/calib.py` | RWD read-only loader, descriptor decode, the table catalog, relocation onto other versions |
| `insight_live/plot.py` | calibration charts against stock (matplotlib) |
| `insight_live/editor.py` | edit session: cell writes, undo/redo, diff, patch-set import/export through `tools/pcm-flash` |
| `insight_live/flasher.py` | Flash/Recover plans (preflight gate, stock-backup lookup), F181 + volts read, HondaReflashTool launch |
| `insight_live/datalog.py` | CSV logger and PCM PID poller |
| `insight_live/obd.py` | direct OBD-cable link (same commands as the board) and the read-only transmit guard |
| `insight_live/overrides.py` | override settings, and the Python copy of the board's rewrite rules (SOC slew and the slider state machine included) |
| `insight_live/presets.py` | one-click calibration presets |
| `insight_live/battery.py` | battery panel decode and nominal-value checks |
| `insight_live/checklists.py` | test checklists and their logging setups |
| `insight_live/panels.py` | EV cruise, Battery and Test checklists tabs, DID scan box |
| `insight_live/sim.py` | simulated board (same protocol) |
| `insight_live/app.py` | the Qt window |
