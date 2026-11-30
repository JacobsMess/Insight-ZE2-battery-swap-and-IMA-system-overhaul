#include "mcp2515_timing.h"

// Bit = SYNC (1 TQ) + PRSEG (1-8) + PHSEG1 (1-8) + PHSEG2 (2-8), TQ = 2 (BRP + 1) / Fosc, BRP 0-63.
bool mcp2515_timing(uint32_t osc_hz, uint32_t bitrate, mcp2515_timing_t *t)
{
    if (bitrate == 0) {
        return false;
    }
    for (int tq = 16; tq >= 8; tq--) {   // most quanta first: finest sample-point placement
        uint32_t div = 2u * tq * bitrate;
        if (osc_hz % div != 0) {
            continue;
        }
        uint32_t brp = osc_hz / div - 1;
        if (brp > 63) {
            continue;
        }
        int ph2 = (tq * 20 + 50) / 100;   // ~20 % after the sample point
        if (ph2 < 2) {
            ph2 = 2;
        }
        int rest = tq - 1 - ph2;           // PRSEG + PHSEG1
        int ph1 = rest / 2 > 8 ? 8 : rest / 2;
        int pr = rest - ph1;
        if (pr > 8) {
            ph1 += pr - 8;
            pr = 8;
        }
        if (pr < 1 || ph1 < 1 || ph1 > 8 || ph2 > 8 || pr + ph1 < ph2) {
            continue;
        }
        t->cnf1 = (uint8_t)brp;                                          // SJW = 1 TQ
        t->cnf2 = 0x80 | (uint8_t)((ph1 - 1) << 3) | (uint8_t)(pr - 1);   // BTLMODE: PHSEG2 from CNF3
        t->cnf3 = (uint8_t)(ph2 - 1);
        t->tq = (uint8_t)tq;
        t->sample_pct = (uint8_t)(100 * (1 + pr + ph1) / tq);
        return true;
    }
    return false;
}
