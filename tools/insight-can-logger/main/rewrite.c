#include "rewrite.h"

#include <stddef.h>

void rewrite_defaults(rewrite_cfg_t *c)
{
    *c = (rewrite_cfg_t){
        .on = false,
        // Bottom-only remap: real 30 % is reported as 52 % (PCM EV band 4), blending back to the real value at 72 %
        // and passing through above it, so the PCM's own high-SOC charge stop and regen cut-off stay stock.
        .soc_on = false, .soc_in_lo = 3000, .soc_out_lo = 5200, .soc_knee = 7200, .soc_slew = 50,
        .lim_on = false, .lim_max = RW_TORQUE_MAX, .lim_min = -RW_TORQUE_MAX,
        .req_on = false, .req_gain = RW_GAIN_ONE,
        .evc_on = false, .evc_target = 0, .evc_cap = 2000, .evc_soc_floor = 3000,
    };
}

const char *rewrite_check(const rewrite_cfg_t *c)
{
    if (c->soc_knee > RW_SOC_KNEE_MAX || c->soc_in_lo >= c->soc_knee) {
        return "soc: need in_lo < knee <= 7500";
    }
    if (c->soc_out_lo < c->soc_in_lo || c->soc_out_lo > c->soc_knee) {
        return "soc: need in_lo <= out_lo <= knee (raise only)";
    }
    if (c->soc_slew > 1000) {
        return "soc: slew must be 0..1000 (0.01 %/s)";
    }
    if (c->lim_max < 0 || c->lim_max > RW_TORQUE_MAX || c->lim_min > 0 || c->lim_min < -RW_TORQUE_MAX) {
        return "lim: need 0 <= max <= 5000 and -5000 <= min <= 0";
    }
    if (c->req_gain < RW_GAIN_ONE || c->req_gain > RW_GAIN_MAX) {
        return "req: gain must be 256..333 (1.00..1.30)";
    }
    if (c->evc_cap < 0 || c->evc_cap > RW_TORQUE_MAX || c->evc_target < 0 || c->evc_target > c->evc_cap) {
        return "evc: need 0 <= target <= cap <= 5000";
    }
    if (c->evc_soc_floor > RW_SOC_MAX) {
        return "evc: soc floor must be 0..10000";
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

uint16_t rewrite_map_soc(const rewrite_cfg_t *c, uint16_t real)
{
    if (real >= c->soc_knee) {
        return real;
    }
    if (real >= c->soc_in_lo) {
        uint32_t span_in = c->soc_knee - c->soc_in_lo, span_out = c->soc_knee - c->soc_out_lo;
        return (uint16_t)(c->soc_out_lo + ((uint32_t)(real - c->soc_in_lo) * span_out + span_in / 2) / span_in);
    }
    if (!c->soc_in_lo) {
        return c->soc_out_lo;
    }
    return (uint16_t)(((uint32_t)real * c->soc_out_lo + c->soc_in_lo / 2) / c->soc_in_lo);
}

static uint16_t slew_soc(const rewrite_cfg_t *c, rewrite_state_t *s, uint16_t real, uint32_t now)
{
    uint16_t target = rewrite_map_soc(c, real);
    if (!s->soc_valid) {
        s->soc_valid = true;
        s->soc_rep = c->soc_slew ? real : target;   // start from the truth: no step when switched on
        s->soc_us = now;
    }
    if (!c->soc_slew) {
        s->soc_rep = target;
        s->soc_us = now;
        return target;
    }
    uint32_t allowed = (uint32_t)((uint64_t)c->soc_slew * (uint32_t)(now - s->soc_us) / 1000000u);
    if (allowed) {
        s->soc_us = now;   // otherwise keep accumulating time, so slow slews aren't rounded away
    }
    if (target > s->soc_rep) {
        s->soc_rep = (uint16_t)((uint32_t)(target - s->soc_rep) > allowed ? s->soc_rep + allowed : target);
    } else if (target < s->soc_rep) {
        s->soc_rep = (uint16_t)((uint32_t)(s->soc_rep - target) > allowed ? s->soc_rep - allowed : target);
    }
    return s->soc_rep;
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

bool rewrite_watchdog(rewrite_cfg_t *c, uint32_t now_us)
{
    if ((c->on || c->evc_on) && (uint32_t)(now_us - c->host_us) > RW_LINK_TIMEOUT_US) {
        c->on = false;
        c->evc_on = false;
        return true;
    }
    return false;
}

// ---- EV cruise slider ----

static void note(rewrite_state_t *s, int in, uint32_t now)
{
    s->seen |= (uint8_t)(1u << in);
    s->seen_us[in] = now;
}

static void watch_inputs(rewrite_state_t *s, const can_frame_t *f, uint32_t now)
{
    const uint8_t *d = f->data;
    switch (f->id) {
    case 0x17D: if (f->len >= 3) { s->cut = d[2] & 1; note(s, IN_17D, now); } break;
    case 0x173: if (f->len >= 2) { s->exit_warn = d[0] & 0x40; s->cyl_idle = d[1] & 0x80; note(s, IN_173, now); } break;
    case 0x12F: if (f->len >= 7) { s->pedal = d[6]; note(s, IN_12F, now); } break;
    case 0x13D: if (f->len >= 5) { s->gear = d[4] >> 5; note(s, IN_13D, now); } break;
    case 0x141: if (f->len >= 7) { s->mcm_flags = d[6]; note(s, IN_141, now); } break;
    case 0x179: if (f->len >= 6) { s->dis_lim = (int16_t)get_u16(&d[2]); s->becm_state = d[5]; note(s, IN_179, now); } break;
    case 0x231: if (f->len >= 4) { s->soc = get_u16(&d[2]); note(s, IN_231, now); } break;
    default: break;
    }
}

static bool fresh(const rewrite_state_t *s, uint32_t now)
{
    for (int i = 0; i < IN_N; i++) {
        uint32_t lim = i == IN_231 ? EVC_STALE_SOC_US : EVC_STALE_US;
        if (!(s->seen & (1u << i)) || (uint32_t)(now - s->seen_us[i]) > lim) {
            return false;
        }
    }
    return true;
}

static evc_why_t evc_why(const rewrite_cfg_t *c, const rewrite_state_t *s, uint8_t mode, uint32_t now)
{
    if (!c->on) return WHY_OFF;
    if (mode != 0x40) return WHY_MODE;
    if (!s->brake_released) return WHY_BRAKE;
    if (!fresh(s, now)) return WHY_STALE;
    if (s->pedal > EVC_PEDAL_MAX) return WHY_PEDAL;
    if (s->mcm_flags != EVC_MCM_OK) return WHY_MCM;
    if (s->becm_state != EVC_BECM_OK) return WHY_BECM;
    if (!c->evc_on) return WHY_DISARMED;
    if ((uint32_t)(now - c->host_us) > EVC_LINK_US) return WHY_LINK;
    if (!s->cut || !s->cyl_idle) return WHY_NOCUT;     // also the speed floor: the PCM's own 25/22 km/h permit
    if (s->exit_warn) return WHY_EXITWARN;             // 0x173 B0 bit6: PCM leaves the cut in ~0.34 s
    if (s->gear != EVC_GEAR_D) return WHY_GEAR;
    if (s->soc < c->evc_soc_floor) return WHY_SOC;
    if (s->dis_lim < (s->evc_state == EVC_IDLE ? EVC_DIS_ENTER : EVC_DIS_STAY)) return WHY_DISLIM;
    if (c->evc_target < EVC_MIN) return WHY_SLIDER;
    if (s->evc_state == EVC_IDLE && !s->evc_ready) return WHY_ZERO_FIRST;
    return WHY_OK;
}

static int16_t clamp16(int32_t v)
{
    return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
}

// Returns true if the frame's request was substituted.
static bool evc_step(const rewrite_cfg_t *c, rewrite_state_t *s, can_frame_t *f, uint32_t now)
{
    int16_t pcm = (int16_t)get_u16(&f->data[1]);
    uint32_t dt = s->evc_state == EVC_IDLE ? 0 : (uint32_t)(now - s->evc_us);
    if (dt > 100000) {
        dt = 100000;
    }
    s->evc_us = now;
    if (!c->evc_on) {
        s->evc_ready = false;
    } else if (c->evc_target < EVC_MIN) {
        s->evc_ready = true;   // slider at zero while armed: allowed to engage once raised
    }
    evc_why_t why = evc_why(c, s, f->data[0], now);
    s->evc_why = (uint8_t)why;

    if (why != WHY_OK && why < WHY_FIRST_SOFT) {   // hard: pass through in this frame
        if (s->evc_state != EVC_IDLE) {
            s->evc_ready = false;
        }
        s->evc_state = EVC_IDLE;
        return false;
    }
    if (why != WHY_OK && s->evc_state == EVC_ACTIVE) {   // soft: blend back to the PCM's request
        s->evc_state = EVC_RAMPOUT;
        s->evc_from = s->evc_out;
        s->evc_t0 = now;
        s->evc_ready = c->evc_on && c->evc_target < EVC_MIN;
    }
    if (s->evc_state == EVC_IDLE) {
        if (why != WHY_OK) {
            return false;
        }
        s->evc_state = EVC_ACTIVE;
        s->evc_out = pcm;   // ramp in from what the PCM was asking for (regen when coasting)
    }
    int32_t out;
    if (s->evc_state == EVC_RAMPOUT) {
        uint32_t el = (uint32_t)(now - s->evc_t0);
        if (el >= EVC_RAMPOUT_US) {
            s->evc_state = EVC_IDLE;
            return false;
        }
        out = s->evc_from + (int32_t)((int64_t)(pcm - s->evc_from) * (int64_t)el / (int64_t)EVC_RAMPOUT_US);
    } else {
        int32_t goal = c->evc_target;
        if (goal > c->evc_cap) goal = c->evc_cap;
        if (goal > s->mcm_max) goal = s->mcm_max;
        if (goal < 0) goal = 0;
        out = s->evc_out;
        if (out < goal) {
            int32_t step = (int32_t)((uint64_t)EVC_UP_PER_S * dt / 1000000u);
            out = out + step > goal ? goal : out + step;
        } else if (out > goal) {
            int32_t step = (int32_t)((uint64_t)EVC_DOWN_PER_S * dt / 1000000u);
            out = out - step < goal ? goal : out - step;
        }
    }
    s->evc_out = clamp16(out);
    put_u16(&f->data[1], (uint16_t)s->evc_out);
    return true;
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
    watch_inputs(s, f, now_us);   // real values, before any rewrite
    if (!c->on) {
        s->soc_valid = false;
        if (f->id == 0x115 && !from_mcm) {
            s->evc_state = EVC_IDLE;
            s->evc_ready = false;
            s->evc_why = WHY_OFF;
        }
        return false;
    }
    uint8_t before[8];
    for (int i = 0; i < 8; i++) {
        before[i] = f->data[i];
    }

    if (from_mcm) {
        if (c->soc_on && (f->id == 0x231 || f->id == 0x307) && f->len >= 5) {
            uint16_t real = get_u16(&f->data[2]);
            if (real > RW_SOC_MAX) {
                s->soc_valid = false;   // implausible: pass through and restart the slew from the truth later
                return false;
            }
            put_u16(&f->data[2], slew_soc(c, s, real, now_us));
            return seal(f, before);
        }
        if (!c->soc_on) {
            s->soc_valid = false;
        }
        if (c->lim_on && f->id == 0x141 && f->len >= 6) {
            put_u16(&f->data[0], (uint16_t)c->lim_max);
            put_u16(&f->data[2], (uint16_t)c->lim_min);
            return seal(f, before);
        }
        return false;
    }

    if (f->id == 0x115 && f->len >= 4) {
        if (evc_step(c, s, f, now_us)) {
            return seal(f, before);
        }
        if (c->req_on && f->data[0] == 0x40) {
            int16_t req = (int16_t)get_u16(&f->data[1]);
            bool fresh_max = s->mcm_max_valid && (uint32_t)(now_us - s->mcm_max_us) < RW_MAX_STALE_US;
            if (req <= 0 || !fresh_max) {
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
    }
    return false;
}

const char *evc_state_name(uint8_t st)
{
    switch (st) {
    case EVC_ACTIVE: return "active";
    case EVC_RAMPOUT: return "rampout";
    default: return "idle";
    }
}

const char *evc_why_name(uint8_t why)
{
    static const char *const n[WHY_N] = {
        "ok", "off", "mode", "brake", "pedal", "stale", "mcm", "becm",
        "disarmed", "link", "nocut", "exitwarn", "gear", "soc", "dislim", "slider", "zero_first",
    };
    return why < WHY_N ? n[why] : "?";
}
