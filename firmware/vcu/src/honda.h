// Honda IMA-CAN and F-CAN messages: pack and unpack only (design sections 12.1 to 12.3).
#pragma once
#include "can.h"
#include "util.h"

enum { MODE_START = 0x21, MODE_IDLE = 0x22, MODE_AUTOSTOP = 0x23, MODE_DRIVE = 0x40 };

typedef struct {
    // IMA-CAN
    stamp_t t_request, t_engine, t_cvt;
    uint8_t mode;
    float request_nm;            // + = assist
    bool engine_running;         // 0x115 B5 bit 0
    float engine_rpm;
    bool fuel_cut;
    float ceiling_nm;            // 0x13D B5-6
#ifdef BOARD_DUAL
    stamp_t t_dcdc;
    float dcdc_v;                // 0x24F: the PCM sets the DC-DC
    bool dcdc_run;
#endif
    // F-CAN
    stamp_t t_speed, t_f_engine, t_wheels;
    float speed_kph, f_engine_rpm, wheel_kph[4];
    bool brake;
    // rejected frames, and the last counter seen per ID
    uint32_t rejected;
    uint8_t last_ctr[8];
} honda_rx_t;

// What the seven MCM messages say
typedef struct {
    float motor_rpm, bus_v;                         // bus_v already scaled for the PCM
    bool engine_running;
    float max_nm, min_nm, actual_nm;
    float battery_w;                                // + = discharge
    float charge_target_w, discharge_target_w;      // charge values are negative
    float charge_limit_w, discharge_limit_w;
    float soc_pct, accessory_w, battery_c;
#ifdef BOARD_DUAL
    bool dcdc_off;
#endif
} honda_tx_t;

uint8_t honda_checksum(uint32_t id, const uint8_t *d, uint8_t len);   // low 4 bits of the last byte are ignored
bool honda_rx(honda_rx_t *h, const can_t *f);                         // true if the frame was accepted
// Builds the frame due in this 1 ms slot, if any. ctr is the counter store, one per message.
bool honda_tx(const honda_tx_t *t, uint32_t ms, uint8_t ctr[7], can_t *out);
