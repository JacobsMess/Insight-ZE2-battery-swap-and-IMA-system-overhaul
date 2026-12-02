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
        return "signal present but unreadable: wrong bitrate or H/L swapped";
    }
    return bus == 0 ? "no CAN signal: bus 0 is the middle column, pin 5 = H, pin 2 = L"
                    : "no CAN signal: bus 1 is the outer column WITHOUT ground, pin 6 = H, pin 3 = L";
}
