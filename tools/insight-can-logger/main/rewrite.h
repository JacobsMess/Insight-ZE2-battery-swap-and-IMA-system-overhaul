// Inline-mode overrides: the frames the board changes on their way between the PCM and MCM halves of IMA-CAN.
// Pure C with no ESP-IDF dependency, so it is unit tested on the host (test/test_main.c).
//
// Byte numbers are 0-based (B0 = first data byte), big-endian words, as in analysis/firmware-j-series:
//   0x231 B2B3 SOC (0.01 %)          MCM -> PCM   SOC remap, bottom of the range only
//   0x307 B2B3 SOC copy (0.01 %)      MCM -> PCM   SOC remap
//   0x141 B0B1 max, B2B3 min (0.02 Nm) MCM -> PCM  limit rewrite (B4B5 actual torque is never touched)
//   0x115 B0 mode, B1B2 request (0.02 Nm) PCM -> MCM  assist request gain, or EV cruise slider torque, mode 0x40
// Every changed frame keeps its counter and gets a fresh Honda nibble checksum.
//
// Fail-safe rule: anything unexpected (fault flag, stale input, brake, pedal, master off, host link lost) puts
// the frame back to byte-for-byte pass-through. See analysis/firmware-j-series/ev-cruise-slider.md.
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "frame.h"

#define RW_SOC_MAX 10000        // 100.00 %
#define RW_SOC_KNEE_MAX 7500    // above this the PCM's charge-stop/regen bands act: always pass through
#define RW_TORQUE_MAX 5000      // 100 Nm: the 0x261 rating and the PCM's code cap (1824C)
#define RW_GAIN_ONE 256         // request gain is in 1/256
#define RW_GAIN_MAX 333         // 1.30
#define RW_MAX_STALE_US 100000  // 0x141 older than this: no request gain
#define RW_LINK_TIMEOUT_US 1500000u   // no host keep-alive for this long: every override off (latched)

// EV cruise slider (0x115 substitution while the PCM is in all-cylinder-idle coast)
#define EVC_MIN 100             // 2 Nm: below this the slider counts as zero
#define EVC_UP_PER_S 1000       // 20 Nm/s ramp-in
#define EVC_DOWN_PER_S 5000     // 100 Nm/s when the slider is pulled back
#define EVC_RAMPOUT_US 300000u  // soft cancel: blend to the PCM's live request over 0.3 s
#define EVC_LINK_US 500000u     // GUI keep-alive older than this: soft cancel
#define EVC_STALE_US 50000u     // 10 ms frames older than this: hard cancel
#define EVC_STALE_SOC_US 120000u  // 0x231 is 40 ms
#define EVC_PEDAL_MAX 25        // 0x12F B6 (APP-like): at rest in every logged coast
#define EVC_DIS_ENTER 2000      // 0x179 B2B3 discharge allowance, W (the PCM's own 2000/1500)
#define EVC_DIS_STAY 1500
#define EVC_MCM_OK 0x01         // 0x141 B6, constant in 69 021 logged frames
#define EVC_BECM_OK 3           // 0x179 B5 BECM state, constant in the logs
#define EVC_GEAR_D 1            // 0x13D B4 bits 7:5

typedef enum { EVC_IDLE = 0, EVC_ACTIVE = 1, EVC_RAMPOUT = 2 } evc_state_t;

// Why the slider is not driving (or "ok"). Order = check order.
typedef enum {
    WHY_OK = 0, WHY_OFF, WHY_MODE, WHY_BRAKE, WHY_PEDAL, WHY_STALE, WHY_MCM, WHY_BECM,     // hard: pass through now
    WHY_DISARMED, WHY_LINK, WHY_NOCUT, WHY_EXITWARN, WHY_GEAR, WHY_SOC, WHY_DISLIM, WHY_SLIDER,  // soft: ramp out
    WHY_ZERO_FIRST, WHY_N
} evc_why_t;
#define WHY_FIRST_SOFT WHY_DISARMED

typedef struct {
    bool on;                          // master switch: false = every frame passes byte for byte
    bool soc_on;                      // bottom-only remap: (0,0)-(in_lo,out_lo)-(knee,knee), identity above knee
    uint16_t soc_in_lo, soc_out_lo, soc_knee;
    uint16_t soc_slew;                // max change of the reported value, 0.01 %/s (0 = none)
    bool lim_on;                      // 0x141 max/min replaced
    int16_t lim_max, lim_min;
    bool req_on;                      // 0x115 positive request scaled, capped at the MCM's own 0x141 max
    uint16_t req_gain;
    bool evc_on;                      // EV cruise slider armed
    int16_t evc_target;               // slider, 0.02 Nm
    int16_t evc_cap;                  // hard cap, 0.02 Nm
    uint16_t evc_soc_floor;           // 0.01 %
    uint32_t host_us;                 // last host keep-alive (set by ctrl.c, not a user setting)
} rewrite_cfg_t;

enum { IN_17D, IN_173, IN_12F, IN_13D, IN_141, IN_179, IN_231, IN_N };

typedef struct {
    int16_t mcm_max;                  // last real 0x141 max from the MCM
    uint32_t mcm_max_us;
    bool mcm_max_valid;
    // SOC slew
    bool soc_valid;
    uint16_t soc_rep;
    uint32_t soc_us;
    // EV cruise inputs: set by the caller before each frame
    bool brake_released;              // opto on the brake switch's normally-closed contact: true only if energised
    // EV cruise inputs: latest values seen on the bus (either direction)
    uint32_t seen_us[IN_N];
    uint8_t seen;                     // bit per IN_*
    bool cut, cyl_idle, exit_warn;
    uint8_t pedal, gear, mcm_flags, becm_state;
    uint16_t soc;
    int16_t dis_lim;
    // EV cruise state
    uint8_t evc_state, evc_why;
    bool evc_ready;                   // slider seen at zero while armed since the last cancel
    int16_t evc_out, evc_from;
    uint32_t evc_us, evc_t0;
} rewrite_state_t;

void rewrite_defaults(rewrite_cfg_t *c);

// NULL if usable, otherwise why not.
const char *rewrite_check(const rewrite_cfg_t *c);

// Change f in place if a rule applies. from_mcm: frame arrived on the MCM side and goes to the PCM side.
// Returns true if any byte changed.
bool rewrite_frame(const rewrite_cfg_t *c, rewrite_state_t *s, can_frame_t *f, bool from_mcm, uint32_t now_us);

// Host link watchdog: if overrides are on and the host has been silent for RW_LINK_TIMEOUT_US, switch them off
// (master and slider). Returns true if it did.
bool rewrite_watchdog(rewrite_cfg_t *c, uint32_t now_us);

// SOC the PCM should see for this real SOC (no slew).
uint16_t rewrite_map_soc(const rewrite_cfg_t *c, uint16_t real);

const char *evc_state_name(uint8_t st);
const char *evc_why_name(uint8_t why);

// Honda nibble checksum (low nibble of the last data byte) for id and data[0..len-1].
uint8_t honda_checksum(uint32_t id, const uint8_t *data, uint8_t len);
