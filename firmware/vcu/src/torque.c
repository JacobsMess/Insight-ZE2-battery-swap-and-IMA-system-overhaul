#include "torque.h"

#include "config.h"
#include "motor.h"

void torque_command(torque_t *t, float request_nm, float max_nm, float min_nm)
{
    float want = clampf(request_nm, min_nm, max_nm), now = t->cmd_nm, step = TORQUE_RISE_NM_S * DT;
    // towards zero at once; away from zero at the slew limit, starting from zero when the sign changes
    float base = want * now > 0 ? fminf(fabsf(now), fabsf(want)) : 0;
    float mag = fminf(fabsf(want), base + step);
    t->cmd_nm = want < 0 ? -mag : mag;
}

bool torque_mismatch(torque_t *t, bool usable, float rpm, float amps, float inverter_w)
{
    if (!usable || rpm < MISMATCH_MIN_RPM) { t->err_sum = 0; t->err_n = 0; return false; }
    float shaft_w = inverter_w - motor_loss_w(amps, rpm);
    t->err_sum += t->actual_nm - shaft_w / (rpm * RPM_TO_RADS);
    if (++t->err_n < MISMATCH_MS / CONTROL_MS) return false;
    t->last_error_nm = t->err_sum / t->err_n;
    t->err_sum = 0;
    t->err_n = 0;
    return fabsf(t->last_error_nm) > MISMATCH_NM;
}

float torque_diode_drag(float charge_w, float rpm)
{
    if (rpm < 500 || charge_w <= 0) return 0;
    return -charge_w / (EFFICIENCY * rpm * RPM_TO_RADS);
}
