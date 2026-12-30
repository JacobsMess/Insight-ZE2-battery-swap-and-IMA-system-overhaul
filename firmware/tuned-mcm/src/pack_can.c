#include "pack_can.h"

static uint8_t crc_j1850(uint16_t id, const uint8_t *d)
{
    uint8_t crc = 0xFF;
    for (int i = -2; i < 7; i++) {
        crc ^= i == -2 ? (uint8_t)(id >> 8) : i == -1 ? (uint8_t)id : d[i];
        for (int b = 0; b < 8; b++) crc = (uint8_t)(crc & 0x80 ? crc << 1 ^ 0x1D : crc << 1);
    }
    return crc ^ 0xFF;
}

static void put16(uint8_t *d, uint16_t v) { d[0] = (uint8_t)(v >> 8); d[1] = (uint8_t)v; }
static uint16_t get16(const uint8_t *d) { return (uint16_t)(d[0] << 8 | d[1]); }

void pack_encode(uint16_t id, const pack_t *p, uint8_t counter, uint8_t d[8])
{
    uint8_t high = 0;
    switch (id) {
    case PACK_FAST:
        put16(d, p->volts_cV); put16(d + 2, (uint16_t)p->amps_dA); put16(d + 4, p->soc_cpct); high = p->contactors; break;
    case PACK_LIMITS: put16(d, p->dis_10w); put16(d + 2, p->chg_10w); d[4] = p->flags; d[5] = p->faults; break;
    case PACK_CELLS: put16(d, p->cell_min_mV); put16(d + 2, p->cell_max_mV); d[4] = p->t_min; d[5] = p->t_max; break;
    default: d[0] = p->version; d[1] = p->series; put16(d + 2, p->cap_cAh); d[4] = p->health; d[5] = p->type; break;
    }
    d[6] = (uint8_t)(high << 4 | (counter & 15));
    d[7] = crc_j1850(id, d);
}

bool pack_decode(uint16_t id, const uint8_t d[8], uint8_t len, pack_t *p, uint8_t *counter)
{
    if (id < PACK_FAST || id > PACK_ID || len != 8 || d[7] != crc_j1850(id, d)) return false;
    *counter = d[6] & 15;
    switch (id) {
    case PACK_FAST:
        p->volts_cV = get16(d); p->amps_dA = (int16_t)get16(d + 2); p->soc_cpct = get16(d + 4); p->contactors = d[6] >> 4; break;
    case PACK_LIMITS: p->dis_10w = get16(d); p->chg_10w = get16(d + 2); p->flags = d[4]; p->faults = d[5]; break;
    case PACK_CELLS: p->cell_min_mV = get16(d); p->cell_max_mV = get16(d + 2); p->t_min = d[4]; p->t_max = d[5]; break;
    default: p->version = d[0]; p->series = d[1]; p->cap_cAh = get16(d + 2); p->health = d[4]; p->type = d[5]; break;
    }
    return true;
}
