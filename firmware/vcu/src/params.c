#include "params.h"

#include <math.h>
#include <string.h>

#include "oi.h"

const params_t PARAMS_SAFE = {.magic = PARAMS_MAGIC, .stage = 0, .commissioning = 1, .report_half_volts = 1,
                              .idle_charge_w = 0, .max_rpm = 3000, .dcdc_mv_per_a = 0, .dcdc_zero_mv = 1667, .vlo_low_pct = 0,
#ifdef BOARD_DUAL
                              .mpi = 0, .nimh = 0, .mpi_v_scale = 1, .mini_full_v = 400,
                              .mini_tmp_zero = 0.6968f, .mini_tmp_per_c = 0.001162f,     // the inverter firmware's PT1000 table, snshs 4
#define G (3.3f / 16384 * 61)     // 3 M against 50 k, 14 bits over 3.3 V
                              .tap_open = {8192, 8192, 8192, 8192, 8192, 8192, 8192, 8192}, .tap_gain = {G, G, G, G, G, G, G, G},
#endif
};

bool params_load(params_t *p, const void *flash)
{
    uint32_t w[sizeof(params_t) / 4];
    memcpy(w, flash, sizeof w);
    memcpy(p, w, sizeof *p);
    bool ok = p->magic == PARAMS_MAGIC && p->crc == stm32_crc32(w, sizeof w / 4 - 1) && p->stage <= 5 &&
              p->commissioning <= 1 && p->report_half_volts <= 1 && p->idle_charge_w >= 0 && p->idle_charge_w <= 1000 &&
              p->max_rpm >= 500 && p->max_rpm <= 6500 && p->dcdc_mv_per_a >= 0 && p->dcdc_mv_per_a < 1000 &&
              p->dcdc_zero_mv >= 0 && p->dcdc_zero_mv < 3300 && p->vlo_low_pct >= 0 && p->vlo_low_pct <= 100;
#ifdef BOARD_DUAL
    // the stock pack uses the DC-DC current input, and its real voltage is what the PCM expects
    ok = ok && p->nimh <= p->mpi && !(p->nimh && (p->dcdc_mv_per_a > 0 || p->report_half_volts)) && p->mpi <= 1 && p->mpi_v_scale >= 0.9f && p->mpi_v_scale <= 1.6f && p->mini_full_v >= 200 && p->mini_full_v <= 600 &&
         p->mini_tmp_zero >= 0 && p->mini_tmp_zero <= 1 && fabsf(p->mini_tmp_per_c) <= 0.02f;
    for (int i = 0; i < 8; i++)
        ok = ok && p->tap_open[i] > 7000 && p->tap_open[i] < 9400 && p->tap_gain[i] > 0.01f && p->tap_gain[i] < 0.015f;
#endif
    if (!ok) *p = PARAMS_SAFE;
    return ok;
}
