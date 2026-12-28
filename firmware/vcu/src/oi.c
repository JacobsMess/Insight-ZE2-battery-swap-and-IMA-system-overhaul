#include "oi.h"

#include "config.h"

uint32_t stm32_crc32(const uint32_t *w, int n)
{
    uint32_t crc = 0xFFFFFFFF;
    for (int i = 0; i < n; i++) {
        crc ^= w[i];
        for (int b = 0; b < 32; b++) crc = crc & 0x80000000u ? crc << 1 ^ 0x04C11DB7u : crc << 1;
    }
    return crc;
}

bool oi_rx(oi_t *o, const can_t *f)
{
    if (f->bus != BUS_PRIV || f->ext || f->len != 8) return false;
    const uint8_t *d = f->d;
    if (f->id == 0x190) {
        o->opmode = d[0];
        o->bus_v = le16(d + 1) * 0.1f;
        o->rpm = fabsf((float)(int16_t)le16(d + 3));
        o->heatsink_c = d[5] - 40.0f;
        o->motor_c = d[6] - 40.0f;
        o->last_error = d[7];
        stamp(&o->t_190, f->ms);
        return true;
    }
    if (f->id == 0x19A) {
        o->iq = (int16_t)le16(d) * 0.1f;
        o->id = (int16_t)le16(d + 2) * 0.1f;
        uint16_t s = le16(d + 4);
        if (!o->t_echo.seen || (s & 15) != (o->status & 15)) stamp(&o->t_echo, f->ms);
        o->status = s;
        stamp(&o->t_19a, f->ms);
        return true;
    }
    return false;
}

void oi_tx(oi_t *o, float amps, bool enable, can_t *out)
{
    o->ctr = (o->ctr + 1) & 15;
    int16_t a = (int16_t)lroundf(clampf(enable ? amps : 0, -AMPS_MAX, AMPS_MAX) * 10);
    *out = (can_t){.id = 0x03F, .bus = BUS_PRIV, .len = 8,
                   .d = {(uint8_t)a, (uint8_t)(a >> 8), enable, (uint8_t)(0xA0 | o->ctr)}};
    uint32_t w[2];
    for (int i = 0; i < 2; i++)
        w[i] = out->d[4 * i] | out->d[4 * i + 1] << 8 | out->d[4 * i + 2] << 16 | (uint32_t)out->d[4 * i + 3] << 24;
    out->d[7] = (uint8_t)stm32_crc32(w, 2);
}
