// Plain-language bus diagnosis and the MCP2515 crystal search. Pure C, host tested.
#pragma once
#include <stdbool.h>
#include <stdint.h>

// wanted: the bus is enabled; frames/errors: deltas over the period; fault: driver's reason a wanted bus is
// down (or NULL). Returns NULL when the bus looks healthy or is switched off.
const char *diag_bus(int bus, bool wanted, bool up, uint32_t frames, uint32_t errors, const char *fault);

typedef enum {
    OSC_WAIT,   // keep listening with this crystal guess
    OSC_LOCK,   // frames are arriving: this guess is right, stop searching
    OSC_NEXT,   // errors but no frames for a whole window: wrong guess, try the next crystal
} osc_action_t;

#define OSC_WINDOW_MS 1500
#define OSC_LOCK_FRAMES 5

// frames/errors: counts since this guess started; elapsed_ms: time since it started.
osc_action_t diag_osc_step(uint32_t frames, uint32_t errors, uint32_t elapsed_ms);
