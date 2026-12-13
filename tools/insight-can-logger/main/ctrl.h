// Control protocol for the desktop GUI (tools/insight-live), spoken over TCP port 2323 and over the USB serial
// console. Pure C with no ESP-IDF dependency; the hardware is reached through ctrl_hooks_t, so it is unit tested
// on the host. SavvyCAN's GVRET port 23 is separate and unchanged.
//
// One command per line, ASCII, IDs in hex without 0x. Every command gets exactly one "ok ..." or "err ..." line.
//   hello                         ok insight-can-logger proto=1 mode=<m>
//   mode                          ok mode=<m>
//   mode tap|diag|inline          switch now and keep it across resets (NVS)
//   ovr                           ok ovr on=0 soc=0,3000,5200,7200,50 lim=0,5000,-5000 req=0,256 evc=0,0,2000,3000
//   ovr on=1 soc=1,a,b,c,d ...    change any subset; checked as a whole, applied at once (also a keep-alive)
//                                 soc=on,in_lo,out_lo,knee,slew  evc=armed,target,cap,soc_floor (0.02 Nm, 0.01 %)
//   off                           instant off: master switch and slider off, frames pass byte for byte
//   hb                            keep-alive (send every 200 ms while anything is on; 1.5 s silence = all off,
//                                 0.5 s = slider ramps out). ok hb ovr=<0|1> evc=<idle|active|rampout>
//                                 why=<reason> out=<0.02 Nm> brake=<1 = braking or not wired> soc=<reported|-1>
//   sub <gap_ms> [* | id ...]     stream these IDs (or all); standard IDs below 0x700 at most once per gap_ms
//   sub                           stop streaming
//   tx <bus> <id> <hex data>      diag mode, bus 0 only, OBD/UDS read services only (see diag_tx_allowed)
//   stat                          ok stat mode=<m> ovr=<0|1> ...counters
// Streamed frames: f <ts_us> <bus> <id> <hex data> <r|w>   (r = received, w = rewritten copy the board sent)
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frame.h"
#include "rewrite.h"

#define CTRL_PROTO 2
#define CTRL_LINE_MAX 640
#define CTRL_SUB_MAX 96

typedef enum { MODE_TAP = 0, MODE_DIAG = 1, MODE_INLINE = 2 } board_mode_t;

typedef struct {
    uint32_t rx[2], fwd[2], rewritten, tx_diag, dropped, bus_errors[2];
    bool up[2];
} ctrl_stats_t;

typedef struct {
    board_mode_t (*get_mode)(void);
    bool (*set_mode)(board_mode_t m);                 // false: could not apply
    void (*get_cfg)(rewrite_cfg_t *c);
    void (*set_cfg)(const rewrite_cfg_t *c);          // atomic swap
    int (*tx)(const can_frame_t *f);                  // 0 ok, otherwise busy
    void (*get_stats)(ctrl_stats_t *s);
    void (*get_state)(rewrite_state_t *s);            // copy of the rewrite state, for "hb"
    void (*keepalive)(uint32_t now_us);               // cfg.host_us = now, atomically
} ctrl_hooks_t;

typedef struct {
    uint8_t n;
    bool all;
    uint32_t gap_us;
    uint32_t id[CTRL_SUB_MAX];
    uint32_t last_us[CTRL_SUB_MAX][2];
} ctrl_sub_t;

typedef struct {
    ctrl_sub_t sub;
    char line[CTRL_LINE_MAX];
    size_t fill;
    bool overflow;
} ctrl_session_t;

// Diagnostic transmit guard (shared by every session).
typedef struct {
    uint32_t ff_id;        // ID of the last accepted multi-frame read request
    uint32_t ff_us;
    uint8_t cf_left;       // consecutive frames still expected for it
} diag_guard_t;

void ctrl_session_init(ctrl_session_t *s);

// Feed received bytes; for each complete line, the reply is written through emit (one line, with '\n').
void ctrl_feed(ctrl_session_t *s, const ctrl_hooks_t *h, diag_guard_t *g, const char *buf, size_t n,
               uint32_t now_us, void (*emit)(void *ctx, const char *line), void *ctx);

// Handle one line (no newline). Reply (no newline) into out.
void ctrl_handle(ctrl_session_t *s, const ctrl_hooks_t *h, diag_guard_t *g, const char *line, uint32_t now_us,
                 char *out, size_t out_n);

// Should this frame go to this session now? Updates the rate limiter.
bool ctrl_want(ctrl_session_t *s, const can_frame_t *f);

// "f <ts> <bus> <id> <data> <flag>\n"; returns length.
size_t ctrl_format_frame(const can_frame_t *f, char flag, char *out, size_t n);

// Only OBD-II / UDS read services to diagnostic IDs (11-bit 7DF/7E0-7E7, 29-bit 18DB33F1/18DAxxF1), plus
// ISO-TP flow control, and clear-DTC (0x04 / 0x14). Multi-frame requests only for 0x22 (several DIDs at once,
// as HDS does). Never session control, security access, memory or routine services.
bool diag_tx_allowed(diag_guard_t *g, const can_frame_t *f, uint32_t now_us);

const char *mode_name(board_mode_t m);
