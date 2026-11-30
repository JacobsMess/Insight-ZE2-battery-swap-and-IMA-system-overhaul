// Minimal MCP2515 driver: listen-only receive into a callback. Owned by one task (see can_capture.c).
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "frame.h"

typedef struct {
    uint32_t overflows;   // frames lost in the MCP2515 itself (both RX buffers full)
} mcp2515_stats_t;

// Reset, set bit timing and enter listen-only mode. Safe to call again to change the bitrate.
bool mcp2515_start(uint32_t bitrate);

// Block up to timeout_ms for the INT line, then read every pending frame into out (at most max).
// Returns the number of frames read.
int mcp2515_receive(can_frame_t *out, int max, uint32_t timeout_ms);

void mcp2515_get_stats(mcp2515_stats_t *s);
