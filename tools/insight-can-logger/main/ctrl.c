#include "ctrl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *mode_name(board_mode_t m)
{
    switch (m) {
    case MODE_DIAG: return "diag";
    case MODE_INLINE: return "inline";
    default: return "tap";
    }
}

void ctrl_session_init(ctrl_session_t *s)
{
    memset(s, 0, sizeof *s);
}

// ---- diagnostic transmit guard ----

static bool diag_id(const can_frame_t *f)
{
    if (!f->ext) {
        return f->id == 0x7DF || (f->id >= 0x7E0 && f->id <= 0x7E7);
    }
    return f->id == 0x18DB33F1 || (f->id & 0xFFFF00FFu) == 0x18DA00F1;
}

static bool read_service(uint8_t sid)
{
    switch (sid) {
    case 0x01: case 0x02: case 0x03: case 0x07: case 0x09: case 0x0A:   // OBD-II modes: data, freeze, DTCs, info
    case 0x04:                                                         // OBD-II clear DTCs
    case 0x14:                                                         // UDS ClearDiagnosticInformation
    case 0x19:                                                         // UDS ReadDTCInformation
    case 0x22:                                                         // UDS ReadDataByIdentifier
    case 0x3E:                                                         // UDS TesterPresent
        return true;
    default:
        return false;   // 0x10 session, 0x11 reset, 0x23 memory, 0x27 security, 0x2E/0x3D writes, 0x31, 0x34-0x37
    }
}

bool diag_tx_allowed(diag_guard_t *g, const can_frame_t *f, uint32_t now_us)
{
    if (!diag_id(f) || f->len < 1) {
        return false;
    }
    uint8_t pci = f->data[0] >> 4;
    switch (pci) {
    case 0:   // single frame
        return (f->data[0] & 0xF) >= 1 && (f->data[0] & 0xF) <= 7 && f->len >= 2 && read_service(f->data[1]);
    case 1: { // first frame of a long request: ReadDataByIdentifier only
        unsigned total = (unsigned)(f->data[0] & 0xF) << 8 | (f->len > 1 ? f->data[1] : 0);
        if (f->len < 3 || f->data[2] != 0x22 || total < 8 || total > 64) {
            return false;
        }
        g->ff_id = f->id;
        g->ff_us = now_us;
        g->cf_left = (uint8_t)((total - 6 + 6) / 7);
        return true;
    }
    case 2:   // consecutive frame: only to finish the request just allowed, within 1 s
        if (g->cf_left && f->id == g->ff_id && (uint32_t)(now_us - g->ff_us) < 1000000) {
            g->cf_left--;
            return true;
        }
        return false;
    case 3:   // flow control for a long reply
        return (f->data[0] & 0xF) <= 2;
    default:
        return false;
    }
}

// ---- subscriptions ----

bool ctrl_want(ctrl_session_t *s, const can_frame_t *f)
{
    ctrl_sub_t *u = &s->sub;
    int idx = -1;
    for (int i = 0; i < u->n; i++) {
        if (u->id[i] == f->id) {
            idx = i;
            break;
        }
    }
    if (idx < 0 && !u->all) {
        return false;
    }
    if (f->ext || f->id >= 0x700 || !u->gap_us || idx < 0) {
        return true;   // diagnostics are never thinned; "all" without a listed ID isn't either
    }
    uint32_t *last = &u->last_us[idx][f->bus & 1];
    if (*last && (uint32_t)(f->ts_us - *last) < u->gap_us) {
        return false;
    }
    *last = f->ts_us ? f->ts_us : 1;
    return true;
}

size_t ctrl_format_frame(const can_frame_t *f, char flag, char *out, size_t n)
{
    int k = snprintf(out, n, "f %lu %u %lX ", (unsigned long)f->ts_us, f->bus, (unsigned long)f->id);
    for (uint8_t i = 0; i < f->len && i < 8 && k + 3 < (int)n; i++) {
        k += snprintf(out + k, n - (size_t)k, "%02X", f->data[i]);
    }
    k += snprintf(out + k, n - (size_t)k, " %c\n", flag);
    return (size_t)k < n ? (size_t)k : n - 1;
}

// ---- commands ----

static void cfg_str(const rewrite_cfg_t *c, char *out, size_t n)
{
    snprintf(out, n, "ok ovr on=%d soc=%d,%u,%u,%u,%u lim=%d,%d,%d req=%d,%u evc=%d,%d,%d,%u", c->on, c->soc_on,
             c->soc_in_lo, c->soc_out_lo, c->soc_knee, c->soc_slew, c->lim_on, c->lim_max, c->lim_min, c->req_on,
             c->req_gain, c->evc_on, c->evc_target, c->evc_cap, c->evc_soc_floor);
}

// Parse "a,b,c" into up to n longs; returns count.
static int parse_list(const char *s, long *v, int n)
{
    int k = 0;
    while (k < n && *s) {
        char *end;
        v[k++] = strtol(s, &end, 10);
        if (end == s) {
            return -1;
        }
        s = *end == ',' ? end + 1 : end;
        if (*end && *end != ',') {
            return -1;
        }
    }
    return *s ? -1 : k;
}

static const char *apply_kv(rewrite_cfg_t *c, const char *tok)
{
    long v[5];
    if (!strncmp(tok, "evc=", 4)) {
        if (parse_list(tok + 4, v, 4) != 4) return "evc needs 4 values";
        if (v[1] < 0 || v[1] > 32767 || v[2] < 0 || v[2] > 32767 || v[3] < 0 || v[3] > RW_SOC_MAX) {
            return "evc out of range";
        }
        c->evc_on = v[0] != 0;
        c->evc_target = (int16_t)v[1];
        c->evc_cap = (int16_t)v[2];
        c->evc_soc_floor = (uint16_t)v[3];
    } else if (!strncmp(tok, "on=", 3)) {
        if (parse_list(tok + 3, v, 1) != 1) return "bad on";
        c->on = v[0] != 0;
    } else if (!strncmp(tok, "soc=", 4)) {
        if (parse_list(tok + 4, v, 5) != 5) return "soc needs 5 values";
        for (int i = 1; i < 5; i++) {
            if (v[i] < 0 || v[i] > RW_SOC_MAX) return "soc out of range";
        }
        c->soc_on = v[0] != 0;
        c->soc_in_lo = (uint16_t)v[1]; c->soc_out_lo = (uint16_t)v[2];
        c->soc_knee = (uint16_t)v[3]; c->soc_slew = (uint16_t)v[4];
    } else if (!strncmp(tok, "lim=", 4)) {
        if (parse_list(tok + 4, v, 3) != 3) return "lim needs 3 values";
        if (v[1] < -32768 || v[1] > 32767 || v[2] < -32768 || v[2] > 32767) return "lim out of range";
        c->lim_on = v[0] != 0;
        c->lim_max = (int16_t)v[1];
        c->lim_min = (int16_t)v[2];
    } else if (!strncmp(tok, "req=", 4)) {
        if (parse_list(tok + 4, v, 2) != 2) return "req needs 2 values";
        if (v[1] < 0 || v[1] > 65535) return "req out of range";
        c->req_on = v[0] != 0;
        c->req_gain = (uint16_t)v[1];
    } else {
        return "unknown key";
    }
    return NULL;
}

static int hexval(char ch)
{
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return -1;
}

static bool parse_hex_data(const char *s, uint8_t *d, uint8_t *len)
{
    size_t n = strlen(s);
    if (n % 2 || n > 16) {
        return false;
    }
    for (size_t i = 0; i < n; i += 2) {
        int a = hexval(s[i]), b = hexval(s[i + 1]);
        if (a < 0 || b < 0) return false;
        d[i / 2] = (uint8_t)(a << 4 | b);
    }
    *len = (uint8_t)(n / 2);
    return true;
}

static bool parse_id(const char *s, uint32_t *id)
{
    char *end;
    unsigned long v = strtoul(s, &end, 16);
    if (end == s || *end || v > 0x1FFFFFFF) {
        return false;
    }
    *id = (uint32_t)v;
    return true;
}

void ctrl_handle(ctrl_session_t *s, const ctrl_hooks_t *h, diag_guard_t *g, const char *line, uint32_t now_us,
                 char *out, size_t out_n)
{
    char buf[CTRL_LINE_MAX];
    snprintf(buf, sizeof buf, "%s", line);
    char *argv[CTRL_SUB_MAX + 3];
    int argc = 0;
    for (char *p = buf; *p && argc < (int)(sizeof argv / sizeof argv[0]);) {
        while (*p == ' ' || *p == '\t' || *p == '\r') {
            *p++ = 0;
        }
        if (!*p) {
            break;
        }
        argv[argc++] = p;
        while (*p && *p != ' ' && *p != '\t' && *p != '\r') {
            p++;
        }
    }
    if (!argc) {
        snprintf(out, out_n, "err empty");
        return;
    }
    const char *cmd = argv[0];

    if (!strcmp(cmd, "hello")) {
        snprintf(out, out_n, "ok insight-can-logger proto=%d mode=%s", CTRL_PROTO, mode_name(h->get_mode()));
    } else if (!strcmp(cmd, "mode")) {
        if (argc == 2) {
            board_mode_t m;
            if (!strcmp(argv[1], "tap")) m = MODE_TAP;
            else if (!strcmp(argv[1], "diag")) m = MODE_DIAG;
            else if (!strcmp(argv[1], "inline")) m = MODE_INLINE;
            else { snprintf(out, out_n, "err mode is tap, diag or inline"); return; }
            if (!h->set_mode(m)) { snprintf(out, out_n, "err could not switch to %s", argv[1]); return; }
        }
        snprintf(out, out_n, "ok mode=%s", mode_name(h->get_mode()));
    } else if (!strcmp(cmd, "off")) {
        rewrite_cfg_t c;
        h->get_cfg(&c);
        c.on = false;
        c.evc_on = false;
        h->set_cfg(&c);
        cfg_str(&c, out, out_n);
    } else if (!strcmp(cmd, "ovr")) {
        rewrite_cfg_t c;
        h->get_cfg(&c);
        for (int i = 1; i < argc; i++) {
            const char *e = apply_kv(&c, argv[i]);
            if (e) { snprintf(out, out_n, "err %s", e); return; }
        }
        const char *why = rewrite_check(&c);
        if (why) { snprintf(out, out_n, "err %s", why); return; }
        if (argc > 1) {
            c.host_us = now_us;   // a settings change is also a keep-alive
            h->set_cfg(&c);
        }
        cfg_str(&c, out, out_n);
    } else if (!strcmp(cmd, "hb")) {
        rewrite_cfg_t c;
        rewrite_state_t st;
        h->keepalive(now_us);
        h->get_cfg(&c);
        h->get_state(&st);
        snprintf(out, out_n, "ok hb ovr=%d evc=%s why=%s out=%d brake=%d soc=%d", c.on, evc_state_name(st.evc_state),
                 evc_why_name(st.evc_why), st.evc_state == EVC_IDLE ? 0 : st.evc_out, !st.brake_released,
                 st.soc_valid ? st.soc_rep : -1);
    } else if (!strcmp(cmd, "sub")) {
        ctrl_sub_t u = {0};
        if (argc >= 2) {
            long gap = strtol(argv[1], NULL, 10);
            u.gap_us = gap > 0 ? (uint32_t)gap * 1000 : 0;
        }
        for (int i = 2; i < argc; i++) {
            if (!strcmp(argv[i], "*")) { u.all = true; continue; }
            if (u.n >= CTRL_SUB_MAX || !parse_id(argv[i], &u.id[u.n])) {
                snprintf(out, out_n, "err bad id %s", argv[i]);
                return;
            }
            u.n++;
        }
        s->sub = u;
        snprintf(out, out_n, "ok sub n=%u all=%d gap=%lu", u.n, u.all, (unsigned long)(u.gap_us / 1000));
    } else if (!strcmp(cmd, "tx")) {
        can_frame_t f = {0};
        if (argc != 4 || !parse_id(argv[2], &f.id) || !parse_hex_data(argv[3], f.data, &f.len)) {
            snprintf(out, out_n, "err usage: tx <bus> <id> <hex>");
            return;
        }
        f.bus = (uint8_t)atoi(argv[1]);
        f.ext = f.id > 0x7FF;
        if (h->get_mode() != MODE_DIAG || f.bus != 0) {
            snprintf(out, out_n, "err tx needs diag mode, bus 0");
            return;
        }
        if (!diag_tx_allowed(g, &f, now_us)) {
            snprintf(out, out_n, "err not a permitted diagnostic read");
            return;
        }
        snprintf(out, out_n, h->tx(&f) == 0 ? "ok tx" : "err tx busy");
    } else if (!strcmp(cmd, "stat")) {
        ctrl_stats_t st;
        rewrite_cfg_t c;
        h->get_stats(&st);
        h->get_cfg(&c);
        snprintf(out, out_n,
                 "ok stat mode=%s ovr=%d up0=%d up1=%d rx0=%lu rx1=%lu fwd0=%lu fwd1=%lu rw=%lu txd=%lu drop=%lu err0=%lu err1=%lu",
                 mode_name(h->get_mode()), c.on, st.up[0], st.up[1], (unsigned long)st.rx[0], (unsigned long)st.rx[1],
                 (unsigned long)st.fwd[0], (unsigned long)st.fwd[1], (unsigned long)st.rewritten,
                 (unsigned long)st.tx_diag, (unsigned long)st.dropped, (unsigned long)st.bus_errors[0],
                 (unsigned long)st.bus_errors[1]);
    } else {
        snprintf(out, out_n, "err unknown command %s", cmd);
    }
}

void ctrl_feed(ctrl_session_t *s, const ctrl_hooks_t *h, diag_guard_t *g, const char *buf, size_t n,
               uint32_t now_us, void (*emit)(void *ctx, const char *line), void *ctx)
{
    for (size_t i = 0; i < n; i++) {
        char ch = buf[i];
        if (ch == '\n') {
            char reply[CTRL_LINE_MAX + 32];
            s->line[s->fill] = 0;
            if (s->overflow) {
                snprintf(reply, sizeof reply, "err line too long");
            } else if (s->fill == 0 || (s->fill == 1 && s->line[0] == '\r')) {
                s->fill = 0;
                continue;
            } else {
                ctrl_handle(s, h, g, s->line, now_us, reply, sizeof reply - 1);
            }
            size_t k = strlen(reply);
            reply[k] = '\n';
            reply[k + 1] = 0;
            emit(ctx, reply);
            s->fill = 0;
            s->overflow = false;
        } else if (s->fill + 1 < sizeof s->line) {
            s->line[s->fill++] = ch;
        } else {
            s->overflow = true;
        }
    }
}
