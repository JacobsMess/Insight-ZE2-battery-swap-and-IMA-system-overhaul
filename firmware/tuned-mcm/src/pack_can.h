// Standard pack messages 0x3A0 to 0x3A3 (docs/tuned-mcm-design.md section 3). Shared by the translator and the BECM logic.
#pragma once
#include <stdbool.h>
#include <stdint.h>

enum { PACK_FAST = 0x3A0, PACK_LIMITS, PACK_CELLS, PACK_ID, PACK_FRAMES = 4 };
enum { PACK_VERSION = 1, PACK_NA16 = 0xFFFF, PACK_NA8 = 0xFF };
enum { F_DISCHARGE_OK = 1, F_CHARGE_OK = 2, F_ZERO_TORQUE = 4, F_OPEN = 8, F_INTERLOCK = 16, F_INSULATION_OK = 32,
       F_INSULATION_MONITORED = 64, F_CURRENT_VALID = 128 };
enum { X_CELL_HIGH = 1, X_CELL_LOW = 2, X_HOT = 4, X_COLD = 8, X_CURRENT = 16, X_BMS = 32, X_BMS_LOST = 64, X_WELDED = 128 };

typedef struct {
    uint16_t volts_cV; int16_t amps_dA; uint16_t soc_cpct; uint8_t contactors;       // 0x3A0, + = discharge
    uint16_t dis_10w, chg_10w; uint8_t flags, faults;                                // 0x3A1
    uint16_t cell_min_mV, cell_max_mV; uint8_t t_min, t_max;                         // 0x3A2, deg C + 40
    uint8_t version, series; uint16_t cap_cAh; uint8_t health, type;                 // 0x3A3
} pack_t;

void pack_encode(uint16_t id, const pack_t *p, uint8_t counter, uint8_t d[8]);
bool pack_decode(uint16_t id, const uint8_t d[8], uint8_t len, pack_t *p, uint8_t *counter);   // false: not ours, or bad CRC
