// New battery logic for Honda's battery ECU: pack messages in, SOC, limits and contactor permission out.
// Whole numbers only, no library calls, no hardware access. The caller supplies Honda's own measurements.
#pragma once
#include "pack_can.h"

typedef struct { uint8_t series; uint16_t mismatch_cV, open_rpm; } becm_build_t;
extern const becm_build_t BECM_34S, BECM_68S;

typedef struct {
    uint32_t ms;
    uint16_t inverter_cV, rpm;      // from the motor ECU (0x111)
    int16_t amps_dA;                // Honda's own current sensor
    bool key_on, closed;            // closed: main contactor on, precharge finished
    bool eco, crash, commissioning; // commissioning: report a fixed 36 % SOC
} becm_in_t;

// Why torque is at zero. The first reason stays until key-off if it opened the contactors.
typedef enum { R_NONE, R_WAITING, R_STALE, R_DROPOUTS, R_WRONG_PACK, R_MISMATCH, R_REQUEST, R_PACK_FAULT,
               R_CELL, R_HOT, R_INTERLOCK, R_INSULATION, R_CRASH } becm_reason_t;

typedef struct {
    uint16_t volts_cV, soc_cpct;    // for 0x111-style pack volts, 0x231 and 0x307
    int16_t dis_W, chg_W;           // for 0x179 and 0x169: chg_W is negative, as Honda sends it
    bool may_close, open_now;       // contactor sequence
    becm_reason_t reason;
} becm_out_t;

typedef struct {
    const becm_build_t *build;
    pack_t p;
    uint32_t t[PACK_FRAMES], t_good, t_zero, t_mismatch;
    uint32_t t_soc;
    uint8_t count[PACK_FRAMES], seen, hard_cells, drops;
    bool stale, soc_started, opened, waiting;
    becm_reason_t latched;
    becm_out_t out;
} becm_t;

void becm_init(becm_t *s, const becm_build_t *b);        // at start-up and at every key-on
void becm_rx(becm_t *s, uint16_t id, const uint8_t *d, uint8_t len, uint32_t ms);
const becm_out_t *becm_step(becm_t *s, const becm_in_t *in);          // every 10 ms
int16_t becm_clamp_torque(const becm_t *s, int16_t cNm, uint16_t rpm);  // the 0x115 request on its way to the motor ECU
