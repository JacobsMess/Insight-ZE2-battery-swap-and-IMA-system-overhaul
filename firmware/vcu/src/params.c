#include "params.h"

#include <string.h>

#include "oi.h"

const params_t PARAMS_SAFE = {.magic = PARAMS_MAGIC, .stage = 0, .commissioning = 1, .report_half_volts = 1,
                              .idle_charge_w = 0, .max_rpm = 3000, .dcdc_mv_per_a = 0, .dcdc_zero_mv = 1667, .vlo_low_pct = 0};

bool params_load(params_t *p, const void *flash)
{
    uint32_t w[sizeof(params_t) / 4];
    memcpy(w, flash, sizeof w);
    memcpy(p, w, sizeof *p);
    bool ok = p->magic == PARAMS_MAGIC && p->crc == stm32_crc32(w, sizeof w / 4 - 1) && p->stage <= 5 &&
              p->commissioning <= 1 && p->report_half_volts <= 1 && p->idle_charge_w >= 0 && p->idle_charge_w <= 1000 &&
              p->max_rpm >= 500 && p->max_rpm <= 6500 && p->dcdc_mv_per_a >= 0 && p->dcdc_mv_per_a < 1000 &&
              p->dcdc_zero_mv >= 0 && p->dcdc_zero_mv < 3300 && p->vlo_low_pct >= 0 && p->vlo_low_pct <= 100;
    if (!ok) *p = PARAMS_SAFE;
    return ok;
}
