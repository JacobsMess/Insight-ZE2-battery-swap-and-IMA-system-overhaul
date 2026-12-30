#include "limits.h"

#include "config.h"

const stage_t STAGES[6] = {{0, 0}, {20, 2000}, {50, 5000}, {100, 10000}, {100, 12000}, {100, 25000}};

// Power allowed by the burst timer: free until BURST_S has been used, then BURST_W until BURST_REST_S below it.
static float burst_limit(burst_t *b, float shaft_w)
{
    if (fabsf(shaft_w) > BURST_W * 1.02f) {
        b->used_s += DT;
        b->rest_s = 0;
    } else if ((b->rest_s += DT) >= BURST_REST_S) {
        b->used_s = b->rest_s = 0;
        b->resting = false;
    }
    if (b->used_s >= BURST_S) b->resting = true;
    return b->resting ? BURST_W : 1e6f;
}

static float approach(float old, float target)    // falls at once, rises slowly
{
    float up = old + LIMIT_RISE_NM_S * DT;
    return target < up ? target : up;
}

void limits_step(limits_t *l, const limits_in_t *in)
{
    const float *v = in->bms->v;
    const stage_t *st = &STAGES[in->stage];
    float w = fmaxf(in->rpm, 500) * RPM_TO_RADS;
    float burst_w = burst_limit(&l->burst, in->shaft_w);

    float hot = fade(v[B_TEMP_MAX], TEMP_FULL_C, TEMP_ZERO_C);
    float dis = fminf(v[B_DIS_LIMIT], PACK_MAX_A * v[B_PACK_V]) * hot * fade(v[B_CELL_MIN], CELL_DIS_FULL_V, CELL_DIS_ZERO_V);
    if (v[B_TEMP_MIN] < TEMP_HALF_DISCHARGE_C) dis *= 0.5f;
    float chg = fminf(v[B_CHG_LIMIT], REGEN_MAX_W) * hot * fade(v[B_CELL_MAX], CELL_CHG_FULL_V, CELL_CHG_ZERO_V);
    if (v[B_TEMP_MIN] < TEMP_MIN_CHARGE_C) chg = 0;

#ifdef BOARD_DUAL
    if (in->final) { dis = v[B_DIS_LIMIT]; chg = v[B_CHG_LIMIT]; }
#endif
    float heat = fade(in->inv->heatsink_c, INV_HOT_FULL_C, INV_HOT_ZERO_C);
    if (MOTOR_SENSOR_FITTED) heat = fminf(heat, fade(in->inv->motor_c, MOTOR_HOT_FULL_C, MOTOR_HOT_ZERO_C));

    if (!in->allowed || !in->bms_limits_ok) dis = chg = 0;
    if (!in->regen_ok) chg = 0;
    l->discharge_w = dis;
    l->charge_w = chg;

    float cap = fminf(st->torque_nm, in->torque_cap_nm) * heat * fade(in->rpm, in->max_rpm - SPEED_FADE_RPM, in->max_rpm);
    // the stage limits shaft power, so the DC-DC load doesn't eat into it
    float shaft_w = fminf(st->power_w, burst_w);
    float up = fminf(cap, fminf(fmaxf(dis - in->dcdc_w, 0) * EFFICIENCY, shaft_w) / w);
    float down = fminf(cap, fminf(chg / EFFICIENCY, shaft_w) / w);
    l->max_nm = approach(l->max_nm, up);
    l->min_nm = -approach(-l->min_nm, down);
}
