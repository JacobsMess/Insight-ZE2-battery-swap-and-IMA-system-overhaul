#include "rewrite.h"

#include <stddef.h>

void rewrite_defaults(rewrite_cfg_t *c)
{
    *c = (rewrite_cfg_t){
        .on = false,
        // docs/open-sight-integration.md: real 30-85 % reported as 52-72 % keeps the PCM in EV band 4
        .soc_on = false, .soc_in_lo = 3000, .soc_in_hi = 8500, .soc_out_lo = 5200, .soc_out_hi = 7200,
        .lim_on = false, .lim_max = RW_TORQUE_MAX, .lim_min = -RW_TORQUE_MAX,
        .req_on = false, .req_gain = RW_GAIN_ONE,
    };
}

const char *rewrite_check(const rewrite_cfg_t *c)
{
    if (c->soc_in_lo >= c->soc_in_hi || c->soc_in_hi > RW_SOC_MAX) {
        return "soc: need in_lo < in_hi <= 10000";
    }
    if (c->soc_out_lo > c->soc_out_hi || c->soc_out_hi > RW_SOC_MAX) {
        return "soc: need out_lo <= out_hi <= 10000";
    }
    if (c->lim_max < 0 || c->lim_max > RW_TORQUE_MAX || c->lim_min > 0 || c->lim_min < -RW_TORQUE_MAX) {
        return "lim: need 0 <= max <= 5000 and -5000 <= min <= 0";
    }
    if (c->req_gain < RW_GAIN_ONE || c->req_gain > RW_GAIN_MAX) {
        return "req: gain must be 256..333 (1.00..1.30)";
    }
    return NULL;
}

uint8_t honda_checksum(uint32_t id, const uint8_t *data, uint8_t len)
{
    unsigned s = 0;
    for (uint32_t a = id; a; a >>= 4) {
        s += a & 0xF;
    }
    for (uint8_t i = 0; i < len; i++) {
        s += data[i] >> 4;
        if (i + 1 < len) {
            s += data[i] & 0xF;
        }
    }
    return (uint8_t)((8 - s) & 0xF);
}

static uint16_t get_u16(const uint8_t *p) { return (uint16_t)(p[0] << 8 | p[1]); }
static void put_u16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }

static uint16_t map_soc(const rewrite_cfg_t *c, uint16_t real)
{
    if (real <= c->soc_in_lo) {
        return c->soc_out_lo;
    }
    if (real >= c->soc_in_hi) {
        return c->soc_out_hi;
    }
    uint32_t span_in = c->soc_in_hi - c->soc_in_lo, span_out = c->soc_out_hi - c->soc_out_lo;
    return (uint16_t)(c->soc_out_lo + ((uint32_t)(real - c->soc_in_lo) * span_out + span_in / 2) / span_in);
}

static bool seal(can_frame_t *f, const uint8_t *before)
{
    uint8_t *last = &f->data[f->len - 1];
    *last = (uint8_t)((*last & 0xF0) | honda_checksum(f->id, f->data, f->len));
    for (uint8_t i = 0; i < f->len; i++) {
        if (f->data[i] != before[i]) {
            return true;
        }
    }
    return false;
}

bool rewrite_frame(const rewrite_cfg_t *c, rewrite_state_t *s, can_frame_t *f, bool from_mcm, uint32_t now_us)
{
    if (f->ext) {
        return false;
    }
    if (from_mcm && f->id == 0x141 && f->len >= 6) {   // remember the MCM's own ceiling, overrides on or off
        s->mcm_max = (int16_t)get_u16(f->data);
        s->mcm_max_us = now_us;
        s->mcm_max_valid = true;
    }
    if (!c->on) {
        return false;
    }
    uint8_t before[8];
    for (int i = 0; i < 8; i++) {
        before[i] = f->data[i];
    }

    if (from_mcm) {
        if (c->soc_on && (f->id == 0x231 || f->id == 0x307) && f->len >= 5) {
            put_u16(&f->data[2], map_soc(c, get_u16(&f->data[2])));
            return seal(f, before);
        }
        if (c->lim_on && f->id == 0x141 && f->len >= 6) {
            put_u16(&f->data[0], (uint16_t)c->lim_max);
            put_u16(&f->data[2], (uint16_t)c->lim_min);
            return seal(f, before);
        }
        return false;
    }

    if (c->req_on && f->id == 0x115 && f->len >= 4 && f->data[0] == 0x40) {
        int16_t req = (int16_t)get_u16(&f->data[1]);
        bool fresh = s->mcm_max_valid && (uint32_t)(now_us - s->mcm_max_us) < RW_MAX_STALE_US;
        if (req <= 0 || !fresh) {
            return false;   // regen, zero, or no recent MCM ceiling: leave the PCM's request alone
        }
        int32_t v = (int32_t)req * c->req_gain / RW_GAIN_ONE;
        int32_t cap = s->mcm_max < RW_TORQUE_MAX ? s->mcm_max : RW_TORQUE_MAX;
        if (v > cap) {
            v = cap > req ? cap : req;   // never below what the PCM asked for
        }
        put_u16(&f->data[1], (uint16_t)(int16_t)v);
        return seal(f, before);
    }
    return false;
}
