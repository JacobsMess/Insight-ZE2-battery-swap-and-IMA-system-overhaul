// Contactor sequencing: precharge and main+ (design section 13.2). The pack's negative is hard-wired. Voltages come from the inverter (bus side)
// and the BMS (battery side). Any fault here is latched until key-off.
#pragma once
#include "util.h"

typedef enum { CT_OPEN, CT_PRECHARGE, CT_OVERLAP, CT_VERIFY, CT_CLOSED, CT_UNLOAD, CT_FALL, CT_FAULT } ct_state_t;
enum { COIL_P, COIL_PRE, COIL_COUNT };

typedef struct {
    bool close;                      // close, or stay closed
    bool drop;                       // open everything now, no sequence
    bool bus_valid, pack_valid;
    bool pack_recent;                // read within the last few polls: needed to match voltages
    float bus_v, pack_v, rpm;
    bool rpm_known;                  // the dead-bus checks mean nothing without it
    bool current_low;                // inverter and pack current near zero
    float coil_a[COIL_COUNT];
} ct_in_t;

typedef struct {
    ct_state_t state;
    uint32_t t0;
    bool coil[COIL_COUNT];
    uint32_t coil_t0[COIL_COUNT];    // when each coil last changed
    uint32_t t_on;                   // when the first coil went on, and so the coil supply
    float start_v;                   // bus voltage at the start of VERIFY or FALL
    bool weld_suspected;
    const char *why;
} contactors_t;

float ct_dead_bus_v(float rpm);      // highest bus voltage that still counts as dead at this speed
void contactors_step(contactors_t *c, const ct_in_t *in, uint32_t now);
