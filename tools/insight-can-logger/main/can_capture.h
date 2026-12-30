// Capture both buses into one frame queue read by the GVRET task, and run the board mode:
//   tap     both buses listen-only (the original logger; parallel backprobe wiring)
//   diag    bus 0 (F-CAN) in normal mode so the GUI can send OBD/UDS reads; bus 1 listen-only
//   inline  IMA-CAN cut at the MCM: bus 0 = PCM side, bus 1 = MCM side, every frame forwarded both ways,
//           with the overrides in rewrite.h applied on the way
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "ctrl.h"
#include "frame.h"
#include "gvret.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "rewrite.h"

typedef struct {
    uint32_t frames[2];      // received per bus
    uint32_t dropped[2];     // queue full (network not keeping up)
    uint32_t hw_overruns[2]; // lost inside the CAN controller
    uint32_t bus_errors[2];  // bus errors seen (TWAI events; MCP2515: 100 ms windows with an error)
    bool up[GVRET_NUM_BUSES];
    uint32_t bitrate[GVRET_NUM_BUSES];
    const char *fault[2];    // why a wanted bus is down, or NULL
    uint32_t bench_tx[2];    // bench build: test frames sent by each bus
    uint32_t bench_rx[2];    // bench build: the other bus's test frames received by each bus
    uint32_t mcp_osc_hz;     // bus 1 crystal guess in use
    bool mcp_osc_locked;     // true once frames have confirmed that guess
    uint32_t fwd[2];         // inline: frames received on bus i and sent on the other bus
    uint32_t fwd_lost[2];    // inline: frames that could not be forwarded (transmit buffers full)
    uint32_t rewritten;      // inline: frames changed by an override
    uint32_t tx_diag;        // diag: requests sent for the GUI
    uint32_t ctrl_dropped;   // control-port queue full
} capture_stats_t;

// One frame for the control port: what was received ('r') or the rewritten copy sent ('w').
typedef struct {
    can_frame_t f;
    char flag;
} ctrl_item_t;

// Start both capture tasks on core 1 in the given mode (inline falls back to tap without a confirmed bus 1
// crystal). Returns the GVRET frame queue; *ctrl_q gets the control-port queue.
QueueHandle_t capture_start(uint32_t bitrate0, uint32_t bitrate1, board_mode_t mode, uint32_t mcp_osc_hz,
                            QueueHandle_t *ctrl_q);

// Ask a bus to restart at a new bitrate (0 = disable). Applied by its task within ~100 ms.
void capture_set_bus(int bus, uint32_t bitrate, bool enabled);

// GVRET frames are queued only while SavvyCAN is streaming; control-port frames only while the GUI subscribes.
void capture_set_streaming(bool on);
void capture_set_ctrl_streaming(bool on);

// Switch mode now. false: inline asked for before bus 1's crystal is confirmed.
bool capture_set_mode(board_mode_t m);
board_mode_t capture_get_mode(void);

void capture_get_cfg(rewrite_cfg_t *c);
void capture_set_cfg(const rewrite_cfg_t *c);
void capture_get_state(rewrite_state_t *s);   // snapshot for the GUI ("hb")
void capture_keepalive(uint32_t now_us);      // host keep-alive: refreshes the link watchdog

// Diag mode: send a frame on bus 0. 0 = queued.
int capture_tx(const can_frame_t *f);

void capture_get_stats(capture_stats_t *s);

// Called once bus 1's crystal is confirmed, so the caller can store it (inline mode needs it at boot).
void capture_on_osc_locked(void (*cb)(uint32_t osc_hz));
