#include "translator.h"

#define SERIES     68
#define PACK_TYPE  2          // Captur 68S
#define FAST_MS    200        // cell and current values are read every 80 ms
#define CELLS_MS   500
#define SLOW_MS    2000       // the rest are read every 720 ms

static uint16_t u16(float x) { return (uint16_t)clampf(x + 0.5f, 0, 65534); }

static void emit(translator_t *t, uint16_t id, const pack_t *p, pack_send_t send)
{
    uint8_t d[8];
    pack_encode(id, p, t->count[id - PACK_FAST]++, d);
    send(id, d);
}

// A frame whose source has gone quiet is not sent at all: the MCM must see silence, not old numbers.
void translator_tick(translator_t *t, const captur_t *b, uint8_t contactors, uint32_t ms, pack_send_t send)
{
    const float *v = b->v;
    pack_t p = {0};
    bool amps_ok = fresh(&b->t[B_CURRENT], ms, FAST_MS);
    if (ms % 20 == 6 && captur_cells_fresh(b, ms, FAST_MS) && fresh(&b->t[B_SOC], ms, SLOW_MS)) {
        // The BMS voltage is only read every 720 ms, so use the cells. Within 1.7 V if min and max differ by 50 mV.
        bool measured = fresh(&b->t[B_PACK_V], ms, 60);
        p.volts_cV = u16((measured ? v[B_PACK_V] : (v[B_CELL_MIN] + v[B_CELL_MAX]) * (SERIES / 2.0f)) * 100);
        p.amps_dA = amps_ok ? (int16_t)lroundf(v[B_CURRENT] * 10) : 0;
        p.soc_cpct = u16(v[B_SOC] * 100);
        p.contactors = contactors;
        emit(t, PACK_FAST, &p, send);
    }
    if (ms % 20 == 16 && fresh(&b->t[B_DIS_LIMIT], ms, SLOW_MS) && fresh(&b->t[B_CHG_LIMIT], ms, SLOW_MS) &&
        fresh(&b->t[B_INTERLOCK], ms, SLOW_MS) && fresh(&b->t_any, ms, FAST_MS)) {
        p.dis_10w = u16(v[B_DIS_LIMIT] / 10);
        p.chg_10w = u16(v[B_CHG_LIMIT] / 10);
        p.flags = (uint8_t)((p.dis_10w ? F_DISCHARGE_OK : 0) | (p.chg_10w ? F_CHARGE_OK : 0) |
                            (v[B_INTERLOCK] == 2 ? F_INTERLOCK : 0) | (amps_ok ? F_CURRENT_VALID : 0));
        emit(t, PACK_LIMITS, &p, send);          // insulation is not measured, so it is reported as not monitored
    }
    if (ms % 100 == 27 && captur_cells_fresh(b, ms, CELLS_MS) && fresh(&b->t[B_TEMP_MIN], ms, SLOW_MS) &&
        fresh(&b->t[B_TEMP_MAX], ms, SLOW_MS)) {
        p.cell_min_mV = (uint16_t)(v[B_CELL_MIN] * 1000);                  // round towards the limit
        p.cell_max_mV = (uint16_t)ceilf(v[B_CELL_MAX] * 1000);
        p.t_min = (uint8_t)clampf(floorf(v[B_TEMP_MIN]) + 40, 0, 254);
        p.t_max = (uint8_t)clampf(ceilf(v[B_TEMP_MAX]) + 40, 0, 254);
        emit(t, PACK_CELLS, &p, send);
    }
    if (ms % 1000 == 38 && fresh(&b->t_any, ms, FAST_MS)) {
        p.version = PACK_VERSION;
        p.series = SERIES;
        p.type = PACK_TYPE;
        p.cap_cAh = PACK_NA16;                    // the BMS value for this isn't decoded
        p.health = fresh(&b->t[B_HEALTH], ms, SLOW_MS) ? (uint8_t)clampf(v[B_HEALTH], 0, 100) : PACK_NA8;
        emit(t, PACK_ID, &p, send);
    }
}
