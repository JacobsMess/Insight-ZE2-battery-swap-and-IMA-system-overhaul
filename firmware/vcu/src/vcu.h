// The VCU itself: inputs and outputs, the state machine and the 10 ms control pass. No hardware access.
#pragma once
#include "captur.h"
#include "contactors.h"
#include "faults.h"
#include "honda.h"
#include "limits.h"
#include "nimh.h"
#include "oi.h"
#include "params.h"
#include "serial.h"
#include "soc.h"
#include "torque.h"

typedef enum { S_OFF, S_WAKE, S_CHECK, S_PRECHARGE, S_READY, S_RUN, S_LIMP, S_SHUTDOWN, S_FAULT } state_t;

typedef struct {
    bool ignition, interlock_ok, crash_ok, brake;
    float v12, coil_supply_v, coil_a[COIL_COUNT];
    float dcdc_mv;                // DC-DC output current sensor
    float coolant_c;              // hottest coolant reading
    uint32_t ima_tx_age_ms;       // since a frame last left on IMA-CAN
#ifdef BOARD_DUAL
    nimh_in_t nimh;               // stock pack sensors
#endif
} vcu_in_t;

typedef struct {
    bool coil[COIL_COUNT], master_enable;
    bool inverter_12v, bms_12v, dcdc, cooling, hold;
    float pump, fan;              // speeds, 0-1
    float vlo_low;                // share of the time the DC-DC's voltage input is pulled low, 0-1
#ifdef BOARD_DUAL
    bool gates, mini_12v;         // MPI gate buffer, OI mini supply
    float mini_udc, mini_tmphs;   // PWM duties, 0-1
    bool dcdc_send;               // dcdc_frame is due
    uint8_t dcdc_frame[DCDC_LEN];
#endif
} vcu_out_t;

typedef enum { INV_IDLE, INV_START, INV_SETTLE, INV_ON, INV_RETRY } inv_state_t;

typedef struct { honda_tx_t msg; uint32_t ms; bool active; } snapshot_t;

typedef struct {
    params_t par;
    honda_rx_t car;
    captur_t bms;
    oi_t inv;
    contactors_t ct;
    limits_t lim;
    torque_t tq;
    soc_t soc;
    faults_t faults;

    state_t state;
    uint32_t t_state, t_ign;
    bool ign, booted, bad_reset, engine_checked, ima_armed, dcdc_ok;
    uint32_t t_dcdc, t_cell_lo, t_cell_hi, t_refused;
    inv_state_t inv_state;
    uint32_t t_inv;
    int inv_tries;
    bool enable;
    float rpm;
    stamp_t t_rpm;
    float rpm_hist[10]; float kph_hist[10]; int hist_i;
    float charge_ramp_w, discharge_ramp_w, dcdc_w;
    vcu_out_t out;

    snapshot_t snap[2];           // written by the control loop, read by the transmit interrupt
    volatile uint8_t snap_i;
    uint8_t tx_ctr[7];            // used only by the transmit interrupt
    volatile uint32_t tx_runs;
#ifdef BOARD_DUAL

    dcdc_t dcdc;
    mpi_t mpi;
    blocks_t blocks;
    nimh_t nimh;
    uint32_t t_live;              // a contactor was last on
    float mini_bus_v;             // what the OI mini says it reads
    uint32_t t_mini_bad, t_dcdc_send, t_over;
    float over_as;                        // charge taken past the stock pack's limit in this key cycle
    bool over_open;                       // so much, or so blind, that the contactors must open
#endif
} vcu_t;

// bad_reset: the processor restarted from the watchdog, software or a fault, not from power-on
void vcu_init(vcu_t *v, const void *param_flash, bool bad_reset, uint32_t now);
void vcu_rx(vcu_t *v, const can_t *f);                                // main loop, before vcu_control
void vcu_control(vcu_t *v, const vcu_in_t *in, uint32_t now);         // every 10 ms
void vcu_poll_bms(vcu_t *v, uint32_t now);                            // every 1 ms, main loop
void vcu_tx_1ms(vcu_t *v, uint32_t now);                              // every 1 ms, timer interrupt
int vcu_log_line(const vcu_t *v, char *buf, int n, uint32_t now);     // one CSV line, whole numbers
int vcu_fault_line(const fault_record_t *r, char *buf, int n);
extern const char *const VCU_LOG_HEADER;
#ifdef BOARD_DUAL

typedef enum { LINK_DCDC, LINK_MPI, LINK_BLOCKS, LINK_COUNT } link_t;
void vcu_serial(vcu_t *v, link_t link, uint8_t byte, uint32_t now);   // main loop, before vcu_control
int vcu_dual_line(const vcu_t *v, char *buf, int n, uint32_t now);
extern const char *const VCU_DUAL_HEADER;
#endif
