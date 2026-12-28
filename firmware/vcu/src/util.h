#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

// Every received value carries the time it arrived. Never received, or too old, means invalid.
typedef struct { uint32_t ms; bool seen; } stamp_t;
static inline void stamp(stamp_t *s, uint32_t ms) { s->ms = ms; s->seen = true; }
static inline bool fresh(const stamp_t *s, uint32_t now, uint32_t max_ms) { return s->seen && now - s->ms <= max_ms; }

static inline float clampf(float x, float lo, float hi) { return x < lo ? lo : x > hi ? hi : x; }
// 1 at or beyond `full`, 0 at or beyond `none`, straight line between. Works in either direction.
static inline float fade(float x, float full, float none) { return clampf((x - none) / (full - none), 0, 1); }
static inline float interp(const float *xs, const float *ys, int n, float x)
{
    if (x <= xs[0]) return ys[0];
    for (int i = 1; i < n; i++)
        if (x <= xs[i]) return ys[i - 1] + (ys[i] - ys[i - 1]) * (x - xs[i - 1]) / (xs[i] - xs[i - 1]);
    return ys[n - 1];
}
#define RPM_TO_RADS 0.104720f
