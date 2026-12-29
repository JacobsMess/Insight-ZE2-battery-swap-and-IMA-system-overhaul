#include "soc.h"

#include "config.h"

float soc_map(float real)
{
    static const float X[] = {0, 20, 30, 35, 80, 90}, Y[] = {0, 24, 42, 52, 74, 80};
    return interp(X, Y, 6, real);
}

void soc_step(soc_t *s, bool commissioning, bool real_valid, float real)
{
    if (commissioning || (!s->started && !real_valid)) { s->pct = SOC_COMMISSIONING; return; }
    if (!real_valid) return;                       // hold the last value
    float want = soc_map(real), step = SOC_SLEW_PCT_S * DT;
    s->pct = s->started ? clampf(want, s->pct - step, s->pct + step) : want;
    s->started = true;
}
