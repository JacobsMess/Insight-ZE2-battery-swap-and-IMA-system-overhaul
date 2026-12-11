// Inline-mode overrides: the frames the board changes on their way between the PCM and MCM halves of IMA-CAN.
// Pure C with no ESP-IDF dependency, so it is unit tested on the host (test/test_main.c).
//
// Byte numbers are 0-based (B0 = first data byte), big-endian words, as in analysis/firmware-j-series:
//   0x231 B2B3 SOC (0.01 %)          MCM -> PCM   SOC remap
//   0x307 B2B3 SOC copy (0.01 %)      MCM -> PCM   SOC remap
//   0x141 B0B1 max, B2B3 min (0.02 Nm) MCM -> PCM  limit rewrite (B4B5 actual torque is never touched)
//   0x115 B0 mode, B1B2 request (0.02 Nm) PCM -> MCM  assist request gain, drive mode 0x40 only
// Every changed frame keeps its counter and gets a fresh Honda nibble checksum.
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "frame.h"

#define RW_SOC_MAX 10000        // 100.00 %
#define RW_TORQUE_MAX 5000      // 100 Nm: the 0x261 rating and the PCM's code cap (1824C)
#define RW_GAIN_ONE 256         // request gain is in 1/256
#define RW_GAIN_MAX 333         // 1.30
#define RW_MAX_STALE_US 100000  // 0x141 older than this: no request gain

typedef struct {
    bool on;                          // master switch: false = every frame passes byte for byte
    bool soc_on;                      // reported = map(real) from [in_lo, in_hi] onto [out_lo, out_hi], clamped
    uint16_t soc_in_lo, soc_in_hi, soc_out_lo, soc_out_hi;
    bool lim_on;                      // 0x141 max/min replaced
    int16_t lim_max, lim_min;
    bool req_on;                      // 0x115 positive request scaled, capped at the MCM's own 0x141 max
    uint16_t req_gain;
} rewrite_cfg_t;

typedef struct {
    int16_t mcm_max;                  // last real 0x141 max from the MCM
    uint32_t mcm_max_us;
    bool mcm_max_valid;
} rewrite_state_t;

void rewrite_defaults(rewrite_cfg_t *c);

// NULL if usable, otherwise why not.
const char *rewrite_check(const rewrite_cfg_t *c);

// Change f in place if a rule applies. from_mcm: frame arrived on the MCM side and goes to the PCM side.
// Returns true if any byte changed.
bool rewrite_frame(const rewrite_cfg_t *c, rewrite_state_t *s, can_frame_t *f, bool from_mcm, uint32_t now_us);

// Honda nibble checksum (low nibble of the last data byte) for id and data[0..len-1].
uint8_t honda_checksum(uint32_t id, const uint8_t *data, uint8_t len);
