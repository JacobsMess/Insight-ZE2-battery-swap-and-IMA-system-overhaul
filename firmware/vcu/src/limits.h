// What the pack, motor and inverter allow right now (design section 13.3). Called every 10 ms.
#pragma once
#include "captur.h"
#include "oi.h"

typedef struct { float torque_nm, power_w; } stage_t;
extern const stage_t STAGES[6];

typedef struct { float used_s, rest_s; bool resting; } burst_t;      // time above BURST_W

typedef struct {
    burst_t burst;
    float max_nm, min_nm;             // rate-limited upwards, + and -
    float discharge_w, charge_w;      // battery power limits, both positive
} limits_t;

typedef struct {
    const captur_t *bms;
    const oi_t *inv;
    float rpm, dcdc_w;
    float shaft_w;                    // last actual motor power, either sign
    float torque_cap_nm;              // LIMP_NM in limp, else large
    float max_rpm;                    // no torque above this
    bool bms_limits_ok;               // 900E and 900F fresh
    int stage;
    bool allowed;                     // contactors closed, inverter running, nothing at zero-torque level
#ifdef BOARD_DUAL
    bool final;                       // the pack limits already include temperature and cell voltage
#endif
    bool regen_ok;                    // no locked wheel
} limits_in_t;

void limits_step(limits_t *l, const limits_in_t *in);
