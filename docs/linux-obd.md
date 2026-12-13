# Insight Live and the PCM tools on Linux, straight from the OBD port (13 Dec 2026)

Everything except the flash write itself now runs on Linux Mint from a cable in the OBD port. The same goes for
the bench PCM. Insight Live has an **OBD adapter** connection, and `pcm_diag.py` and `preflight.py` take the same
adapters (`tools/pcm-flash/canbus.py`).

## Which cable

| Cable | Linux | Use it for |
|---|---|---|
| **Tactrix OpenPort 2.0 (genuine)** | Yes, through the open-source [dschultzca/j2534](https://github.com/dschultzca/j2534) library (libusb, the one RomRaider uses) | Everything: diagnostics and logging on Linux, and the flash on Windows. **Recommended: one cable for both** |
| CANable (slcan or candleLight/gs_usb firmware), about £20 | Yes, built in | Diagnostics and logging only |
| The ESP32 logger board | Yes (Wi-Fi/USB, as before) | Diagnostics in diag mode, plus IMA-CAN live data and overrides, which no OBD cable can see |
| Toyota Techstream cable (Mini-VCI) | **No**: Windows-only J2534 driver. Techstream itself only runs on Linux [inside a Windows VirtualBox VM](https://priuschat.com/posts/3564828) | Not for this |
| HDS cable (HIM / MVCI clone) | **No**: Windows-only driver | Not for this |

The Mini-VCI and HDS clones only have Windows DLLs, so nothing on Linux can drive them. A Windows VM would work for
reading, but don't flash through a VM's USB passthrough or a clone cable: a dropout mid-write is the usual way to
lose a PCM.

## One-time setup on Linux Mint

```bash
sudo apt install build-essential pkg-config libusb-1.0-0-dev git python3-venv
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

## In the car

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

Wire a female OBD-II socket to the bench harness so the same cable plugs in:

| OBD pin | To |
|---|---|
| 16 | +12 V (bench supply +B; powers the adapter and gives preflight its voltage reading) |
| 4, 5 | Ground |
| 6 / 14 | PCM F-CAN H / L |
| 7, 12 | Leave for the flash step (the J2534 tool drives pin 12); same as the car |

Put 120 Ω across pins 6 and 14 at the socket: on the bench the PCM is the only other node, and the bus needs a
terminator at each end. The PCM pin numbers are still the open item in `pcm-reflash-plan.md`.

Then it's the same commands as in the car: `python -m insight_live --obd j2534`, and

```bash
cd tools/pcm-flash
python pcm_diag.py --interface j2534 ident
python pcm_diag.py --interface j2534 backup --rwd-dir ~/Desktop/Insight/rwd
python preflight.py edited.RWD --backups backups --interface j2534
```

If the PCM doesn't answer PID 0x42, preflight uses the OpenPort's own pin 16 reading.

## The flash itself

HondaReflashTool is a Windows program that writes through the Tactrix Windows driver, so the write step is the one
part that needs Windows: a native Windows install (dual boot, or another laptop), not a VM or Wine. Do everything
up to `preflight.py` on Linux, move the OpenPort to Windows for steps 5–7 of `pcm-flash-guide.md`, then come back
to Linux for step 8 onwards. Writing our own Linux flasher would mean implementing the security unlock and the write
protocol, which we've kept out of this project on purpose.
