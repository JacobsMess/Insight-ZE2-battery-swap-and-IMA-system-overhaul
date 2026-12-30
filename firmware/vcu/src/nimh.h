// Honda's own NiMH pack: 84 cells in 7 blocks, no BMS. Measures current, temperature and block voltages, counts charge and works
// out what the pack allows, with the stock battery ECU's tables as the ceiling. The results go where the Captur BMS's would.
#pragma once
#include "captur.h"
#include "serial.h"

typedef struct { float normal_mv, fine_mv, temp_c[3]; } nimh_in_t;     // current sensor at the processor's pins

typedef struct {
    float zero_normal, zero_fine;       // sensor zero, learned while the contactors are open
    int zero_n;
    float soc;                          // %, on Honda's scale: 100 % = 3.25 Ah
    bool soc_started, seen_full, seen_empty;
    uint32_t t_full, t_empty, t_imbalance;
    bool imbalance;
    float cold_c, hot_c, block_min, block_max;     // block_*: volts per block
    float dis_w, chg_w;                 // both positive
} nimh_t;

// idle: every contactor has been open for a while, so no battery current can flow. Every 10 ms
void nimh_step(nimh_t *n, const nimh_in_t *in, const blocks_t *b, bool idle, captur_t *out, uint32_t now);
