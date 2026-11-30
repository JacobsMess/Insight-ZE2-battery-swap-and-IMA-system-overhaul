// MCP2515 bit timing (CNF1..CNF3) for a crystal and bitrate. Pure C, unit tested on the host.
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t cnf1, cnf2, cnf3;
    uint8_t tq;            // time quanta per bit
    uint8_t sample_pct;    // sample point, % of the bit
} mcp2515_timing_t;

// Exact bitrates only; the sample point is placed as close to 80 % as the segment limits allow. SJW = 1 TQ,
// single sampling. False if the bitrate can't be made exactly from this crystal.
bool mcp2515_timing(uint32_t osc_hz, uint32_t bitrate, mcp2515_timing_t *t);
