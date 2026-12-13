# Insight Live and the PCM tools on Linux, from the OBD port and the bench (13 Dec 2026)

Everything except the flash write runs on Linux Mint. Insight Live, `pcm_diag.py` and `preflight.py` all take the
same adapters (`tools/pcm-flash/canbus.py`), including **the logger board**, which is the Linux path with J's
current kit.

## J's kit and what each piece is for

| Adapter | Linux | Use it for |
|---|---|---|
| **ESP32 logger board** (already built) | Yes (Wi-Fi or USB) | **All the Linux work:** live IMA-CAN + F-CAN data, gauges, CSV logs, diagnostics in diag mode, and now `pcm_diag.py` / `preflight.py` with `--interface board` |
| **Green Mongoose Pro clone** (the one that works with HDS) | No: Windows-only J2534 driver | **The flash**, with HondaReflashTool on a borrowed Windows PC. Bench first, because it's a clone |
| Black "Compatible HDS" J2534 clone | No: Windows-only driver | Second adapter for recovery if the Mongoose drops out (`pcm-flash-guide.md` §5) |
| Toyota Techstream cable (Mini-VCI) | No | Not used |

Optional later, only if money allows: a genuine Tactrix OpenPort 2.0 runs on Linux too (`--interface j2534`, through
[dschultzca/j2534](https://github.com/dschultzca/j2534)) and is the safest flash cable. A CANable (about £15) is a
cheap Linux-native OBD cable for diagnostics. Neither is needed.

## Logger board: the Linux path

- **Car:** it's already backprobed on F-CAN (bus 0) and IMA-CAN (bus 1). In Insight Live, connect over Wi-Fi
  (InsightCAN, 192.168.4.1) or USB, and switch to **diag mode** for diagnostics. Live IMA data needs no OBD cable.
- **PCM tools:** with the board in diag mode,

  ```bash
  cd tools/pcm-flash
  python pcm_diag.py --interface board ident                     # Wi-Fi; or --channel /dev/ttyUSB0 for USB
  python pcm_diag.py --interface board backup --rwd-dir ~/Desktop/Insight/rwd
  python preflight.py edited.RWD --backups backups --interface board --volts 13.6   # meter reading
  ```

  The board's firmware only lets read requests out (the same rule `--interface board` relies on), so `pcm_diag.py
  seed` is refused through it; nothing in the plan needs it. Measure the supply with a meter for `--volts` if the
  PCM doesn't answer PID 0x42.
- **Bench:** wire bus 0 (pins 5/2 on the board) to the bench PCM's F-CAN H/L, or to the bench OBD socket's pins 6/14
  (below). Same commands.

## One-time setup on Linux Mint (OpenPort only; skip with the logger board)

```bash
sudo apt install build-essential pkg-config libusb-1.0-0-dev git python3-venv
# only for an OpenPort:
git clone https://github.com/dschultzca/j2534 && cd j2534/j2534 && make && sudo make install   # OpenPort only
echo 'SUBSYSTEM=="usb", ATTRS{idVendor}=="0403", ATTRS{idProduct}=="cc4d", GROUP="dialout", MODE="0666"' |
  sudo tee /etc/udev/rules.d/99-openport.rules
sudo udevadm control --reload && sudo usermod -aG dialout $USER     # log out and in once
cd ~/…/insight-ze2-battery-swap-and-ima-system-overhaul/tools/insight-live
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt python-can can-isotp
```

Take the micro-SD card out of the OpenPort first (the library's instructions say so). If the library is somewhere
else, set `J2534_LIB=/path/to/j2534.so`.

## In the car with a Linux-native OBD cable (OpenPort or CANable, if you get one)

1. OBD cable in, ignition ON (engine running is fine for logging).
2. `python -m insight_live --obd j2534` (CANable: `--obd slcan:/dev/ttyACM0`), or pick **OBD adapter** in the
   connection bar.
3. You get: F-CAN live data (speed, rpm, pedal, brake, gear, IMA gauge), Diagnostics (PIDs, DTCs, IDs, the HDS IMA
   data list with SOC, pack V/A and torque, Discover modules), CSV logging with engine PIDs, and Gauges.
4. IMA-CAN broadcast (0x141, 0x169, 0x179, 0x231 and so on) doesn't reach the OBD port. For those, use the logger
   board on its backprobe as before. The HDS IMA data list covers SOC, pack voltage, current and torque over OBD.

The adapter is held to the same read-only rule as the logger board: OBD 01/02/03/04/07/09/0A and UDS 14/19/22/3E
plus ISO-TP flow control. Session changes, security access, memory reads and writes, and routines are refused in
code (`insight_live/obd.py`, the same rules as the firmware's `diag_tx_allowed()`).

## On the bench

Wire a female OBD-II socket to the bench harness so the Mongoose (for the flash) plugs in exactly as in the car:

| OBD pin | To |
|---|---|
| 16 | +12 V (bench supply +B; powers the adapter and gives preflight its voltage reading) |
| 4, 5 | Ground |
| 6 / 14 | PCM F-CAN H / L |
| 7, 12 | Leave for the flash step (the J2534 tool drives pin 12); same as the car |

Put 120 Ω across pins 6 and 14 at the socket: on the bench the PCM is the only other node, and the bus needs a
terminator at each end. The PCM pin numbers are still the open item in `pcm-reflash-plan.md`.

The logger board's bus 0 can clip onto the same pins 6/14 for the Linux commands above.

## The flash itself

HondaReflashTool is a Windows program and both clones only have Windows drivers, so the write is done on a borrowed
Windows PC with the green Mongoose clone: [pcm-flash-guide.md](pcm-flash-guide.md) §4. Do everything up to the
preflight GO on Linux, take the stock backup and the edited RWD across on a USB stick, flash on Windows, then come
back to Linux for the checks. Writing our own Linux flasher would mean implementing the security unlock and the write
protocol, which we've kept out of this project on purpose.
