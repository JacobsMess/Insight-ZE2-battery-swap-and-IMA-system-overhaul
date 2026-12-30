// A simple model of the car, pack, contactors and inverter around the real control code. 1 ms steps.
#pragma once
#include "../src/config.h"
#include "../src/motor.h"
#include "../src/vcu.h"

typedef struct {
    // knobs the tests turn
    bool ign, interlock, crash;
    float v12;
    float rpm, kph, request_nm, soc_real, cell_v, cell_spread, temp_c, coolant_c;
    uint8_t mode;
    float wheel_scale0;                       // wheel 0 speed as a share of the car's
    bool weld_p, weld_pre, p_stuck_open, short_bus;
    bool drop_115, drop_17d, drop_13d, drop_bms, drop_cells, drop_inv, freeze_inv, ima_no_ack, corrupt, repeat_ctr;
    float precharge_tau, bms_dis_w, bms_chg_w, torque_error, regen_block;
    bool inv_trip, inv_wont_start, dcdc_dead;
    int inv_fail_starts;                      // refuse this many starts
    // internal state
    float bus_v, pack_v, pack_a, iq, id, cmd_a;
    bool inv_en, inv_en_seen0, inv_run; uint32_t inv_t_run, inv_t_cmd; int inv_zero; uint8_t inv_ctr; bool inv_has;
    bool latch;
    uint8_t car_ctr;
    can_t bms_q; bool bms_has; uint32_t bms_due;
    uint32_t t_ack;
    // measurements for the tests
    uint32_t n_tx[0x800], last_tx[0x800], max_gap[0x800];
    can_t last[0x800];
    uint32_t bad_checksum, bad_cmd, uds_not_read, sent_f_can;
#ifdef BOARD_DUAL
    bool drop_mpi, drop_dcdc, mpi_short, mpi_hot, blocks_on, mini_bad_cal;
    float mpi_c, dcdc_v_req, block_v;
    float weak_v[7], batt_c[3]; int gap;                                 // stock pack: volts added to a block; where the empty tap pair is
    bool drop_blocks, no_sensor_5v, fine_wrong;
    uint32_t t_gates_off, t_main_off;
    uint8_t dcdc_cmd[DCDC_LEN]; uint32_t n_dcdc, t_dcdc_cmd;
#endif
    float close_dv;                           // bus/pack difference when main+ closed
} plant_t;

extern plant_t P;
extern vcu_t V;
extern uint32_t now;
extern bool plant_nimh;    // and with Honda's own pack (set plant_mpi too)
extern bool plant_mpi;     // dual-mode board only: run with the OI mini and MPI instead of the Yaris inverter
void plant_reset(int stage, bool commissioning, float max_rpm);
void step(void);            // 1 ms
void run(uint32_t ms);
bool run_until(state_t s, uint32_t ms);
float sent_torque(void);    // 0x141 actual
