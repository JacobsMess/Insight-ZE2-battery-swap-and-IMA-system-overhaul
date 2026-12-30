// Settings kept in their own flash pages at 0x0800F000. The firmware only reads them (R9: no flash writes while driving); write them
// over SWD with params.py. A bad CRC or a value out of range loads the safe defaults: stage 0 and a fixed 36 % SOC.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef BOARD_DUAL
#define PARAMS_MAGIC 0x31444356u   // "VCD1"
#else
#define PARAMS_MAGIC 0x32554356u   // "VCU2"
#endif
typedef struct {
    uint32_t magic;
    uint32_t stage;               // 0-5
    uint32_t commissioning;       // 1: report a fixed 36 % SOC
    uint32_t report_half_volts;   // 1: 0x111 carries half the real voltage
    float idle_charge_w;          // extra accessory power reported while stopped, 0-1000
    float max_rpm;                // no torque above this until the inverter's current loop is tuned
    float dcdc_mv_per_a, dcdc_zero_mv;   // at the processor pin. 0 mV/A = no sensor fitted
    float vlo_low_pct;            // share of the time the DC-DC's voltage input is pulled low, 0-100. 0 = left alone
#ifdef BOARD_DUAL
    uint32_t mpi;                 // 0: Yaris inverter. 1: OI mini driving Honda's MPI
    uint32_t nimh;                // 1: Honda's own pack instead of the Captur. Needs mpi
    float mpi_v_scale;            // real volts per volt the MPI reports. 1 = stock, about 1.38 with its divider changed
    float mini_full_v;            // bus voltage at 100 % duty on the OI mini's udc input: sets its range, calibrate with udcgain
    float mini_tmp_zero, mini_tmp_per_c;   // duty on its tmphs input = zero + per_c x temperature
    float tap_open[8];            // block monitor: raw reading of each tap with plug E out
    float tap_gain[8];            // volts per raw count
#endif
    uint32_t crc;                 // CRC-32 as in oi.c over the words before it
} params_t;

extern const params_t PARAMS_SAFE;
bool params_load(params_t *p, const void *flash);   // false if the safe defaults were used
