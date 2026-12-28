// State of charge reported to the PCM (design section 13.5). Never used to protect the battery.
#pragma once
#include "util.h"
typedef struct { float pct; bool started; } soc_t;
float soc_map(float real_pct);
void soc_step(soc_t *s, bool commissioning, bool real_valid, float real_pct);
