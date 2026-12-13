# Insight CAN logger

Firmware for Jamie Jones' [ESP32VWMITM](https://github.com/jamiejones85/ESP32VWMITM) v1.1 board that logs two
CAN buses at once (on the Insight: F-CAN and IMA-CAN) and streams both to SavvyCAN over Wi-Fi. It runs entirely
from the ESP32 board's USB port. In the default **tap** mode it never transmits: both controllers are in
listen-only mode, so it can't acknowledge, raise error frames or upset the car.

It also serves the [Insight Live](../insight-live) GUI on a second port, and has two more modes for it:

| Mode | Bus 0 (pins 5/2) | Bus 1 (pins 6/3) | Wiring |
|---|---|---|---|
| **tap** (default) | F-CAN, listen-only | IMA-CAN, listen-only | Current backprobe |
| **diag** | F-CAN, normal mode: sends the GUI's OBD/UDS read requests | IMA-CAN, listen-only | Current backprobe |
| **inline** | IMA-CAN, PCM side | IMA-CAN, MCM side | IMA-CAN cut at the MCM; the board forwards every frame both ways and applies the overrides |

The mode is stored and survives a reset (inline must forward from power-up). Overrides are never stored, and they
switch themselves off if the GUI's 200 ms keep-alive (`hb`) stops for 1.5 s. The EV cruise slider (0x115
substitution in a coast) also reads a brake opto on **GPIO33** (low = pedal released; see
[Insight Live](../insight-live/README.md#brake-input-for-the-ev-cruise-slider)). In diag
mode the firmware lets through only OBD-II/UDS read services (plus clear-DTC and ISO-TP flow control) to the
diagnostic IDs; session control, security access, memory and routine services are refused in the firmware itself
(`diag_tx_allowed()` in `main/ctrl.c`). SavvyCAN's own transmit requests are still discarded in every mode.
Inline mode needs bus 1's crystal confirmed first (one tap-mode session with IMA-CAN connected); see
[Insight Live](../insight-live/README.md#backprobe-or-cut-wires) for the inline wiring and bypass.

## Hardware

The carrier takes an **ESP32-DevKitC V4 (38-pin, classic ESP32)**. An ESP32-S3 board won't work: the MCP2515's
MOSI is on GPIO23, which the S3 doesn't have.

| Bus | Controller | Molex 43045 pins | Insight signal | Where (MCM connector A) |
|---|---|---|---|---|
| 0 | ESP32 TWAI (GPIO17 TX, GPIO16 RX) | 5 = H, 2 = L | F-CAN | A30 CANH (WHT), A31 CANL (RED) |
| 1 | MCP2515 (SPI 18/19/23, CS 5, INT 27; crystal auto-detected) | 6 = H, 3 = L | IMA-CAN | A8 IMACANH (WHT), A9 IMACANL (RED) |
| | | 4 = GND | Ground | A4 PG1 (BLK) or body earth |
| | | 1 = +12 V | **Leave unconnected** | |

The 6-pin header is two rows of three. The columns are pins 1/4 (+12 V and GND), 2/5 (bus 0) and 3/6 (bus 1):

    row A:  1 +12V   2 CAN0_L   3 CAN1_L
    row B:  4 GND    5 CAN0_H   6 CAN1_H

Which outer column is "left" depends on which side you look from, so **find pin 4 with a meter**:

- It has continuity to a GND pin on the DevKitC.
- Its column is power and must not touch a CAN wire.
- Bus 1 is the other outer column. Its H pin (6) is in the same row as GND.

Pins from the v1.1 schematic (`Hardware/v1.1/SCH_ESP32-CanBridge_2023-02-22.json`); Insight pins from the
2010-11 ETM, p. 202-36. Both pairs at the MCM are white/red, so label them before you plug in. F-CAN is on the
TWAI bus because it has the deeper receive buffer and is likely the busier bus. F-CAN is also on the OBD port
(pins 6/14), if that's easier to reach.

- **Terminations: both solder bridges open.** The car's buses are already terminated; a third 120 ohm resistor
  takes a bus to 40 ohm and can cause errors.
- **Ground: connect pin 4 to the car.** CAN is differential, but the transceivers need a common ground (their
  common-mode range is about -2 to +7 V).
- Keep the tap leads short and twisted.

### USB power

With the DevKitC on USB and nothing on the 12 V pin, the DevKitC's own 3.3 V regulator feeds the carrier's
3.3 V rail through the DevKitC 3V3 pin. That rail runs both SN65HVD230 transceivers and the MCP2515, so the board
works without the car's 12 V. It is the same condition as flashing the board on the bench. The whole board
draws about 150 mA, with Wi-Fi peaks around 300 mA, inside a USB port's 500 mA.

## Using it

1. Flash it (below), plug the DevKitC into the laptop, and open a serial monitor at **921600** baud if you want
   the counters (the GUI's USB link shares this port).
2. Join Wi-Fi **InsightCAN**, password **insight-can** (change both in `main/config.h`).
3. SavvyCAN: Connection > Open Connection Window > Add New Device Connection > **Network Connection (GVRET)**,
   IP **192.168.4.1** (the board also announces itself, so it may already be listed). Bus 0 = F-CAN, bus 1 =
   IMA-CAN.
4. Both buses start at 500 kbit/s. Change a bus's speed in SavvyCAN's connection window if it shows no frames;
   the logger restarts that bus at once (not stored: it's back to the defaults after a reset).

Every 10 s the serial console prints a status line per bus: frames/s, bus errors, frames dropped because Wi-Fi fell behind, and frames lost inside the controller. A warning follows any bus that isn't working:

| Warning | Meaning |
|---|---|
| `no CAN signal` | Nothing is reaching that bus: wrong pins, or a lead not connected. The warning names the right column. |
| `signal present but unreadable` | Wrong bitrate, or H and L swapped. |
| `MCP2515 not answering on SPI` / `loopback self-test failed` | Bus 1's controller itself is faulty: check its solder joints, the 16 MHz crystal and the 3.3 V rail. The firmware retries every 2 s. |

At every start, bus 1 first sends one frame to itself in the MCP2515's internal loopback mode. That frame never reaches the car. It proves SPI and that the crystal oscillates. It can't prove the crystal's frequency, though: loopback runs at whatever speed the crystal gives.

So bus 1 also **finds its crystal**. The v1.1 BOM says 16 MHz, but 8 MHz parts turn up on these boards, and a wrong guess runs the controller at half or double the bitrate. Bus 1 starts on 16 MHz. If it sees bus errors and no frames for 1.5 s, it moves to 8 MHz, then 20 MHz. It locks on the first one that receives frames, and the serial log says which.

SavvyCAN also shows a bus that is down as disabled.

### Bus 1 still silent? A/B against the van sketch first

Another board from the same batch runs the van's PQ35→MQB translator, and its MCP2515 works there
([sketches](https://github.com/JacobsMess/PQ35-to-MQB-speed-translation-0x288-to-0x0FD), 16 MHz, ACAN2515).
Flash the **single-bus** sketch (`CanMITM-VW2MQB-speed-singlebus`) onto this board. It uses only the MCP2515, so it
tests bus 1's receive and transmit together without the ESP32 channel.
Connect SavvyCAN through another adapter to pins 3/6 and play 0x288 into them:

- 0x0FD comes back, and the serial log shows `RX` and `TX` counting: this unit's bus 1 hardware is fine, so the fault
  is in the logger firmware. Send the logger's serial log.
- `RX` stays at 0: this unit's bus 1 receive path is faulty. Use the bench test below to localise it.

### Bench loop test

The v1.1 copper is correct: I traced connectivity from the Gerbers, connector pins through to the transceivers, MCP2515 and DevKitC. On the bench, the board can test both channels against each other:

1. Build and flash the bench firmware: `idf.py -DBENCH=1 -B build-bench build`, or flash `insight_can_logger_BENCH_ONLY.bin` at 0x0. **It transmits. Never connect it to the car.**
2. Disconnect the car leads. Bridge pin 5 to pin 6 (H) and pin 2 to pin 3 (L). Close one termination solder bridge, or fit 120 ohm across H and L.
3. Power from USB and watch the serial log. Every 10 s it prints `bench: bus 0 -> bus 1` and `bus 1 -> bus 0` with sent and received counts and PASS or FAIL.

| Result | Meaning |
|---|---|
| Both PASS | Bus 1 hardware is fine. Recheck the car wiring, and flash the normal build back. |
| FAIL, but the self-test passed | The fault is between the MCP2515 and the connector: CAN1_U1's power, joints or the part itself (checks below), or the MCP2515's TXCAN/RXCAN pins 1 and 2. The MCP2515 reads its own bits back while sending, so a broken receive path also stops it transmitting. |

Checks on bus 1's transceiver (CAN1_U1, the SN65HVD230 next to the MCP2515), board on USB:

- Pin 3 should be 3.3 V and pin 2 should be 0 V.
- Pin 8 (Rs) should be about 0 V, through 10 k to ground. About 3.3 V means standby, and the driver is off.
- Pins 7 and 6 should beep through to connector pins 6 and 3.
- Read the marking on bus 1's crystal (16.000 or 8.000).
- If it still fails, reflow or replace CAN1_U1, then the MCP2515.

## Flashing

Prebuilt: `insight_can_logger_merged.bin` (sent with this firmware; rebuild it with `idf.py merge-bin`), written at offset 0:

    esptool.py --chip esp32 -b 460800 write_flash 0x0 insight_can_logger_merged.bin

(or in a browser with [ESP Tool](https://espressif.github.io/esptool-js/), address 0x0).

From source, with ESP-IDF 5.4:

    idf.py set-target esp32
    idf.py build flash monitor

Host tests for the GVRET protocol, the MCP2515 bit timing, the bus diagnosis, the overrides and the control
protocol: `make -C test`. Checked to build with ESP-IDF 5.4 (normal and bench builds).

## Design

- **Capture never waits on Wi-Fi.** Both capture tasks run on core 1, above everything else, and push into one
  2048-frame queue; Wi-Fi, lwIP and the GVRET server run on core 0. If the network falls behind, frames are
  dropped and counted, never delayed.
- **Timestamps** are taken when each frame is read (microseconds since boot), so both buses share one clock.
- **GVRET** is the binary protocol ESP32RET and M2RET speak (checked against SavvyCAN's `gvretserial.cpp`).
  Transmit requests from SavvyCAN are read and discarded.
- **Inline forwarding** runs inside the capture tasks: bus 1 frames go straight to the TWAI transmit queue, bus 0
  frames through a short queue to the MCP2515's three transmit buffers. The overrides are applied to the copy on
  its way; the original is what SavvyCAN and the GUI see as received, and the GUI also gets the rewritten copy.

| File | Job |
|---|---|
| `main/config.h` | pins, default bitrates, Wi-Fi name and password |
| `main/can_capture.c` | TWAI and MCP2515 capture tasks, bitrate changes, counters |
| `main/mcp2515.c`, `mcp2515_timing.c` | MCP2515 driver (loopback self-test, listen-only, both receive buffers, overflow and error counts) and bit timing |
| `main/diag.c` | the one-line warnings and the bus 1 crystal search (host tested) |
| `main/gvret.c` | GVRET encoder and command parser (no ESP-IDF code: host tested) |
| `main/net.c` | Wi-Fi access point, GVRET TCP server on port 23, discovery beacon on UDP 17222 |
| `main/ctrl.c` | GUI control protocol: commands, subscriptions, the diagnostic transmit guard (host tested) |
| `main/ctrl_net.c` | control protocol on TCP port 2323 and on the USB serial console; stored mode and crystal |
| `main/rewrite.c` | inline overrides: bottom-only SOC remap with slew, 0x141 limits, 0x115 request gain, EV cruise slider state machine, host link watchdog, Honda checksum (host tested) |
| `main/main.c` | start-up and the serial counters |
