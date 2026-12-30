// GVRET binary protocol (the one SavvyCAN speaks to ESP32RET / M2RET), device side.
// Pure C with no ESP-IDF dependency, so it is unit tested on the host (test/test_gvret.c).
//
// Host -> device: 0xE7 selects binary mode; commands are 0xF1 <cmd> [args].
// Device -> host, each received frame:
//   F1 00 <ts_us:4 LE> <id:4 LE, bit 31 = extended> <len | bus << 4> <data:len> 00
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frame.h"

#ifndef GVRET_NUM_BUSES
#define GVRET_NUM_BUSES 2     // firmware/vcu/esp32 builds this file with 3
#endif
#define GVRET_FRAME_MAX 20   // largest encoded frame: 2 + 4 + 4 + 1 + 8 + 1

typedef struct {
    uint32_t bitrate;        // requested by the host (0 = leave unchanged)
    bool enabled;
} gvret_bus_req_t;

// What the parser reports back to the application after each byte.
typedef enum {
    GVRET_EV_NONE,
    GVRET_EV_BINARY_MODE,    // host sent 0xE7: start streaming
    GVRET_EV_SETUP_BUSES,    // host sent F1 05: see gvret_t.req[]
    GVRET_EV_TX_DROPPED,     // host asked to transmit a frame: this logger never transmits
} gvret_event_t;

typedef struct {
    // state the replies are built from (owned by the application)
    uint32_t bitrate[GVRET_NUM_BUSES];
    bool enabled[GVRET_NUM_BUSES];
    bool listen_only[GVRET_NUM_BUSES];   // reported to SavvyCAN; true unless the board is in diag or inline mode
    // last setup request (valid after GVRET_EV_SETUP_BUSES)
    gvret_bus_req_t req[GVRET_NUM_BUSES];
    // parser state
    uint8_t cmd;
    int step;                // -1: idle, 0: expecting the command byte, >0: argument bytes received + 1
    int need;                // argument bytes expected for this command (-1: decided by the payload)
    uint32_t acc;
    uint8_t tx_len;
} gvret_t;

void gvret_init(gvret_t *g, const uint32_t bitrate[GVRET_NUM_BUSES]);

// Feed one byte from the host. Any reply is written to out (at least 32 bytes) and its length returned in
// *out_len (0 = none).
gvret_event_t gvret_feed(gvret_t *g, uint8_t b, uint32_t now_us, uint8_t *out, size_t *out_len);

// Encode one frame; returns its length (at most GVRET_FRAME_MAX).
size_t gvret_encode_frame(const can_frame_t *f, uint8_t *out);
