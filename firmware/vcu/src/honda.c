#include "honda.h"

uint8_t honda_checksum(uint32_t id, const uint8_t *d, uint8_t len)
{
    uint32_t sum = 8;
    for (; id; id >>= 4) sum += id & 15;
    for (int i = 0; i < len; i++) sum += (d[i] >> 4) + (i < len - 1 ? d[i] & 15 : 0);
    return -sum & 15;
}

// ------------------------------------------------------------------ receive
enum { C_115, C_17D, C_13D, C_158, C_17C, C_1D0, C_24F };
static const struct { uint32_t id; uint8_t bus, len; bool counter; } RX[] = {
    [C_115] = {0x115, BUS_IMA, 8, true}, [C_17D] = {0x17D, BUS_IMA, 8, true}, [C_13D] = {0x13D, BUS_IMA, 8, true},
    [C_158] = {0x158, BUS_F, 8, true},   [C_17C] = {0x17C, BUS_F, 8, true},   [C_1D0] = {0x1D0, BUS_F, 8, false},
#ifdef BOARD_DUAL
    [C_24F] = {0x24F, BUS_IMA, 3, true},
#endif
};
#define SEEN 0x80

bool honda_rx(honda_rx_t *h, const can_t *f)
{
    unsigned k = 0;
    while (k < sizeof RX / sizeof RX[0] && (RX[k].id != f->id || RX[k].bus != f->bus)) k++;
    if (k == sizeof RX / sizeof RX[0] || f->ext) return false;
    const uint8_t *d = f->d;
    if (f->len != RX[k].len || (d[f->len - 1] & 15) != honda_checksum(f->id, d, f->len)) { h->rejected++; return false; }
    if (RX[k].counter) {
        uint8_t c = SEEN | (d[f->len - 1] >> 4 & 3);
        if (h->last_ctr[k] == c) { h->rejected++; return false; }
        h->last_ctr[k] = c;
    }
    switch (k) {
    case C_115:
        h->mode = d[0];
        h->request_nm = (int16_t)be16(d + 1) * 0.02f;
        h->engine_running = d[5] & 1;
        stamp(&h->t_request, f->ms);
        break;
    case C_17D:
        h->engine_rpm = be16(d);
        h->fuel_cut = d[2] & 1;
        stamp(&h->t_engine, f->ms);
        break;
    case C_13D:
        h->ceiling_nm = be16(d + 5) * 0.02f;
        stamp(&h->t_cvt, f->ms);
        break;
    case C_158:
        h->speed_kph = be16(d) * 0.01f;
        stamp(&h->t_speed, f->ms);
        break;
    case C_17C:
        h->f_engine_rpm = be16(d + 2);
        h->brake = d[4] & 1;
        stamp(&h->t_f_engine, f->ms);
        break;
#ifdef BOARD_DUAL
    case C_24F:
        h->dcdc_v = d[0] * 0.1f;
        h->dcdc_run = d[1] >> 6 & 1;
        stamp(&h->t_dcdc, f->ms);
        break;
#endif
    case C_1D0: {   // four 15-bit values, most significant bit first
        uint64_t v = 0;
        for (int i = 0; i < 8; i++) v = v << 8 | d[i];
        for (int i = 0; i < 4; i++) h->wheel_kph[i] = (v >> (49 - 15 * i) & 0x7FFF) * 0.01f;
        stamp(&h->t_wheels, f->ms);
        break;
    }
    }
    return true;
}

// ------------------------------------------------------------------ transmit
static void put16(uint8_t *p, float x, float scale)
{
    int32_t v = (int32_t)lroundf(clampf(x / scale, -32768, 32767));
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}
static void putu16(uint8_t *p, float x, float scale)
{
    int32_t v = (int32_t)lroundf(clampf(x / scale, 0, 65535));
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}

// One message per 1 ms slot, in the stock MCM's order. The controller has only three transmit slots, so the
// messages are spread out, not sent as one burst like the MCM does.
static const struct { uint16_t id; uint8_t len, period, slot; } TX[7] = {
    {0x111, 7, 10, 0}, {0x141, 8, 10, 1}, {0x169, 8, 10, 2}, {0x179, 8, 10, 3},
    {0x231, 7, 40, 4}, {0x261, 5, 40, 5}, {0x307, 5, 100, 6},
};

bool honda_tx(const honda_tx_t *t, uint32_t ms, uint8_t ctr[7], can_t *out)
{
    unsigned k = 0;
    while (k < 7 && ms % TX[k].period != TX[k].slot) k++;
    if (k == 7) return false;
    can_t f = {.id = TX[k].id, .bus = BUS_IMA, .len = TX[k].len, .ms = ms};
    uint8_t *d = f.d;
    switch (f.id) {
    case 0x111:
        putu16(d, t->motor_rpm, 1);
        putu16(d + 2, t->bus_v, 0.01f);
        d[4] = 0x01;
        d[5] = t->engine_running ? 0x88 : 0x84;
        break;
    case 0x141:
        put16(d, t->max_nm, 0.02f);
        put16(d + 2, t->min_nm, 0.02f);
        put16(d + 4, t->actual_nm, 0.02f);
        d[6] = 0x01;
        break;
    case 0x169:
        put16(d, t->battery_w, 1);
        put16(d + 2, t->charge_target_w, 1);
        put16(d + 4, t->discharge_target_w, 1);
        d[6] = 0x04;
        break;
    case 0x179:
        put16(d, t->charge_limit_w, 1);
        put16(d + 2, t->discharge_limit_w, 1);
        d[4] = 0x40;
        d[5] = 0x03;    // R11: any other state can make the CVT ignore the reported torque
        d[6] = 0x07;
#ifdef BOARD_DUAL
        d[6] |= t->dcdc_off ? 0x10 : 0;
#endif
        break;
    case 0x231:
        d[0] = 0x30;
        putu16(d + 2, t->soc_pct, 0.01f);
        put16(d + 4, t->accessory_w, 1);
        break;
    case 0x261:
        put16(d, 100, 0.02f);
        put16(d + 2, -100, 0.02f);
        break;
    case 0x307:
        d[0] = 0x32;
        d[1] = (uint8_t)(0x80 + lroundf(clampf(t->battery_c, -40, 87)) + 40);
        putu16(d + 2, t->soc_pct, 0.01f);
        break;
    }
    d[f.len - 1] = (uint8_t)((ctr[k]++ & 3) << 4);
    d[f.len - 1] |= honda_checksum(f.id, d, f.len);
    *out = f;
    return true;
}
