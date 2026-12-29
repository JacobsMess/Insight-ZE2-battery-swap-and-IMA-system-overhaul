// Torque command, the torque reported to the car, and the check of one against the other (design section 13.4).
#pragma once
#include "util.h"

typedef struct {
    float cmd_nm;                    // + = assist
    float actual_nm;                 // what 0x141 reports
    float err_sum; int err_n;        // running average for the mismatch check
    float last_error_nm;
} torque_t;

// request is already 0 when the frame is stale or the mode doesn't allow torque
void torque_command(torque_t *t, float request_nm, float max_nm, float min_nm);
// Compares estimated torque with electrical power. Returns true for one call when a 1 s average is over the limit.
bool torque_mismatch(torque_t *t, bool usable, float rpm, float amps, float inverter_w);
// Generator drag from an inverter that has switched off at speed, from the power going into the pack. Zero or negative.
float torque_diode_drag(float charge_w, float rpm);
