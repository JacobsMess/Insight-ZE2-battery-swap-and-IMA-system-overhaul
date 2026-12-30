// Insight CAN logger: board pins and defaults.
// Board: jamiejones85/ESP32VWMITM v1.1 carrying an ESP32-DevKitC V4 (38-pin, classic ESP32; GPIO23 does not
// exist on an ESP32-S3, so an S3 board will not fit this carrier).
#pragma once

// Bus 0: ESP32 TWAI + SN65HVD230. Molex 43045 pin 5 = CAN0_H, pin 2 = CAN0_L.
#define PIN_TWAI_TX 17
#define PIN_TWAI_RX 16

// Bus 1: MCP2515 + SN65HVD230 on VSPI. Molex pin 6 = CAN1_H, pin 3 = CAN1_L.
#define PIN_SPI_SCK 18
#define PIN_SPI_MISO 19
#define PIN_SPI_MOSI 23
#define PIN_MCP_CS 5
#define PIN_MCP_INT 27
// The BOM says 16 MHz, but these boards have been built with 8 MHz parts too. Bus 1 tries each in turn until
// frames arrive without bus errors (a wrong guess runs the controller at half or double the bitrate).
#define MCP_OSC_CANDIDATES {16000000, 8000000, 20000000}
#define MCP_SPI_HZ 5000000   // well inside the MCP2515's SPI limit; one frame takes ~30 us to read

// EV cruise slider brake input (inline mode). An opto (e.g. PC817 + 2.2 k from the brake switch's NORMALLY-CLOSED
// cruise-cancel contact, 12 V when the pedal is up) pulls this pin to GND only while the pedal is released. Pull-up
// on: an unwired, broken or unpowered input reads high = "braking", so the slider can't engage without it.
#define PIN_BRAKE_OK 33

// Default bitrates; SavvyCAN can change them per bus from its connection settings (not stored).
#define BUS0_BITRATE 500000  // F-CAN (MCM A30/A31)
#define BUS1_BITRATE 500000  // IMA-CAN (MCM A8/A9)

// Wi-Fi access point the laptop joins; SavvyCAN then connects to GVRET at 192.168.4.1, port 23.
#ifndef WIFI_SSID
#define WIFI_SSID "InsightCAN"
#endif
#define WIFI_PASS "insight-can"   // at least 8 characters (WPA2)
#define WIFI_CHANNEL 6
#define GVRET_TCP_PORT 23
#define CTRL_TCP_PORT 2323        // GUI control port (tools/insight-live); also spoken on the USB serial console

// Bench loop test (idf.py -DBENCH=1 build): both controllers go to NORMAL mode and TRANSMIT. With pins 5-6 and
// 2-3 bridged and one terminator fitted, bus 0 sends 0x7E5 to bus 1 and bus 1 sends 0x7E6 to bus 0 every
// 100 ms, which proves both channels end to end. Never connect a bench build to the car.
#ifndef BENCH_LOOP_TEST
#define BENCH_LOOP_TEST 0
#endif
#define BENCH_ID_BUS0 0x7E5
#define BENCH_ID_BUS1 0x7E6

#define FRAME_QUEUE_LEN 2048      // ~0.5 s of both buses fully loaded at 500 kbit/s
#define CTRL_QUEUE_LEN 512        // frames for the GUI's control port (it subscribes to a few IDs only)
#define FWD_QUEUE_LEN 64          // inline mode: bus 0 -> bus 1 frames waiting for the MCP2515
#define TWAI_TX_QUEUE_LEN 32      // inline forwarding and diag requests on bus 0
#define STATS_PERIOD_MS 10000     // counters to the USB serial console
