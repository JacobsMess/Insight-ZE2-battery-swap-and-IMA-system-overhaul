// Captur E-Tech BMS (Renault LBC, 295102091R) on the private bus: keep-alive, car-frame set and UDS reads.
// Read-only: service 0x22 is the only diagnostic service this file can send.
#pragma once
#include "can.h"
#include "util.h"

typedef enum { B_CELL_MAX, B_CELL_MIN, B_CURRENT, B_PACK_V, B_CELL_SUM, B_TEMP_MIN, B_TEMP_MAX, B_SOC, B_INTERLOCK,
               B_DIS_LIMIT, B_CHG_LIMIT, B_HEALTH, B_COUNT } bms_item_t;

typedef struct {
    float v[B_COUNT];            // V, A (+ = discharge), deg C, %, W
    stamp_t t[B_COUNT];
    stamp_t t_any;               // any valid reply
    uint8_t slot, slow;          // read position
    bool awake;                  // the frame set has started
    uint32_t t_wake, n10, n100;
} captur_t;

uint8_t captur_crc8(const uint8_t *p, int n);
bool captur_rx(captur_t *b, const can_t *f);
// drive: contactors closed, ask for drive mode
void captur_tx(captur_t *b, uint32_t ms, bool precharging, bool drive);   // call every 1 ms; sends through can_send()

static inline bool captur_cells_fresh(const captur_t *b, uint32_t now, uint32_t ms)
{
    return fresh(&b->t[B_CELL_MAX], now, ms) && fresh(&b->t[B_CELL_MIN], now, ms);
}
bool captur_slow_fresh(const captur_t *b, uint32_t now, uint32_t max_ms);      // everything the power limits need
