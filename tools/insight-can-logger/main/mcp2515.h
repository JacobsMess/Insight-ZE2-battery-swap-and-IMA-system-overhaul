// Minimal MCP2515 driver: listen-only receive. Owned by one task (see can_capture.c).
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "frame.h"

typedef enum {
    MCP_OK = 0,
    MCP_ERR_TIMING,     // no exact bit timing for this bitrate
    MCP_ERR_NO_REPLY,   // nothing sensible on SPI after reset: chip, solder joints, 3.3 V rail
    MCP_ERR_SELFTEST,   // answers on SPI but loopback frame failed: crystal or chip
    MCP_ERR_MODE,       // would not enter listen-only mode
} mcp2515_result_t;

typedef struct {
    uint32_t overflows;    // frames lost in the MCP2515 itself (both RX buffers full)
    uint32_t error_polls;  // 100 ms windows in which the chip flagged a bus error (MERRF)
} mcp2515_stats_t;

// Reset, prove the chip with an internal loopback frame (never reaches the bus), set the bit timing for a
// crystal of osc_hz and enter listen-only mode. Safe to call again to change the bitrate or crystal guess.
mcp2515_result_t mcp2515_start(uint32_t bitrate, uint32_t osc_hz);

// Block up to timeout_ms for the INT line, then read every pending frame into out (at most max).
// Returns the number of frames read.
int mcp2515_receive(can_frame_t *out, int max, uint32_t timeout_ms);

void mcp2515_get_stats(mcp2515_stats_t *s);

// Queue one standard frame in TXB0. Only meaningful in the bench build (normal mode); false if TXB0 is busy.
bool mcp2515_send(uint16_t id, const uint8_t *data, uint8_t len);

const char *mcp2515_result_str(mcp2515_result_t r);
