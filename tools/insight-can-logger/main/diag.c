#include "diag.h"

#include <stddef.h>

const char *diag_bus(int bus, bool wanted, bool up, uint32_t frames, uint32_t errors, const char *fault)
{
    if (!wanted) {
        return NULL;
    }
    if (!up) {
        return fault ? fault : "controller down";
    }
    if (frames) {
        return NULL;
    }
    if (errors) {
        return bus == 0 ? "signal present but unreadable: wrong bitrate or H/L swapped"
                        : "signal present but unreadable: wrong bitrate, H/L swapped, or no crystal guess fits";
    }
    return bus == 0 ? "no CAN signal: bus 0 is the middle column, pin 5 = H, pin 2 = L"
                    : "no CAN signal at the MCP2515: check pin 6 = H, pin 3 = L, then the bus 1 transceiver "
                      "(CAN1_U1, SN65HVD230) and its solder joints";
}

osc_action_t diag_osc_step(uint32_t frames, uint32_t errors, uint32_t elapsed_ms)
{
    if (frames >= OSC_LOCK_FRAMES) {
        return OSC_LOCK;
    }
    if (elapsed_ms >= OSC_WINDOW_MS && errors > 0) {
        return OSC_NEXT;
    }
    return OSC_WAIT;   // includes a silent bus: nothing to judge the guess by
}
