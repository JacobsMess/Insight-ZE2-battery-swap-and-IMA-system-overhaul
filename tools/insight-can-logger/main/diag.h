// Plain-language hint for a bus from its counters over one stats period. Pure C, host tested.
#pragma once
#include <stdbool.h>
#include <stdint.h>

// wanted: the bus is enabled; frames/errors: deltas over the period; fault: driver's reason a wanted bus is
// down (or NULL). Returns NULL when the bus looks healthy or is switched off.
const char *diag_bus(int bus, bool wanted, bool up, uint32_t frames, uint32_t errors, const char *fault);
