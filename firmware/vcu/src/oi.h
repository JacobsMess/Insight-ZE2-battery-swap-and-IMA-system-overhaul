// OpenInverter board on the private bus: signed current command 0x03F, replies 0x190 and 0x19A.
// Needs the modified inverter firmware (potmode 8). Little-endian. The layout must match firmware/inverter.
#pragma once
#include "can.h"
#include "util.h"

enum { OI_OFF = 0, OI_RUN = 1 };
// Status word: bits 0-3 echo the last good counter.
enum {
    OI_ENABLED = 1 << 4,     // in run mode. The outputs start switching about 1 s later
    OI_LIMITED = 1 << 5,
    OI_NOT_READY = 1 << 6,   // after a timeout, and until it has had 10 good zero-current frames in a row
    OI_HAS_FRAME = 1 << 7,
};

typedef struct {
    stamp_t t_190, t_19a, t_echo;   // t_echo: the echoed counter last moved
    uint8_t opmode, last_error;
    float bus_v, rpm, heatsink_c, motor_c;
    float iq, id;                   // A peak per phase
    uint16_t status;
    uint8_t ctr;                    // transmit counter
} oi_t;

uint32_t stm32_crc32(const uint32_t *w, int n);   // the STM32F1 CRC unit
bool oi_rx(oi_t *o, const can_t *f);
void oi_tx(oi_t *o, float amps, bool enable, can_t *out);
static inline bool oi_fresh(const oi_t *o, uint32_t now, uint32_t ms) { return fresh(&o->t_190, now, ms) && fresh(&o->t_19a, now, ms); }
