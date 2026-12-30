#include "gvret.h"
#include <string.h>

enum {
    CMD_BUILD_CAN_FRAME = 0x00,   // host -> device: transmit (always ignored: SavvyCAN never transmits through
                                  // this board; diag requests go through the control port's guard)
                                  // device -> host: received frame
    CMD_TIME_SYNC = 0x01,
    CMD_GET_DIG_INPUTS = 0x02,
    CMD_GET_ANALOG_INPUTS = 0x03,
    CMD_SET_DIG_OUTPUTS = 0x04,
    CMD_SETUP_CANBUS = 0x05,
    CMD_GET_CANBUS_PARAMS = 0x06,
    CMD_GET_DEVICE_INFO = 0x07,
    CMD_SET_SINGLEWIRE_MODE = 0x08,
    CMD_KEEPALIVE = 0x09,
    CMD_SET_SYSTYPE = 0x0A,
    CMD_ECHO_CAN_FRAME = 0x0B,
    CMD_GET_NUMBUSES = 0x0C,
    CMD_GET_EXT_BUSES = 0x0D,
    CMD_SET_EXT_BUSES = 0x0E,
};

#define BUILD_NUM 618   // reported to SavvyCAN as the firmware build
#define EEPROM_VER 0x20

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

void gvret_init(gvret_t *g, const uint32_t bitrate[GVRET_NUM_BUSES])
{
    memset(g, 0, sizeof(*g));
    g->step = -1;
    for (int i = 0; i < GVRET_NUM_BUSES; i++) {
        g->bitrate[i] = bitrate[i];
        g->enabled[i] = true;
        g->listen_only[i] = true;
    }
}

size_t gvret_encode_frame(const can_frame_t *f, uint8_t *out)
{
    uint8_t len = f->len > 8 ? 8 : f->len;
    out[0] = 0xF1;
    out[1] = CMD_BUILD_CAN_FRAME;
    put32(out + 2, f->ts_us);
    put32(out + 6, f->id | (f->ext ? 0x80000000u : 0));
    out[10] = len | (uint8_t)(f->bus << 4);
    memcpy(out + 11, f->data, len);
    out[11 + len] = 0;   // checksum byte: unused by SavvyCAN, always 0
    return 12 + len;
}

// Arguments each command carries; -1 = frame (length from its own header).
static int args_for(uint8_t cmd)
{
    switch (cmd) {
    case CMD_BUILD_CAN_FRAME:
    case CMD_ECHO_CAN_FRAME: return -1;
    case CMD_SETUP_CANBUS: return 8;
    case CMD_SET_EXT_BUSES: return 12;
    case CMD_SET_DIG_OUTPUTS:
    case CMD_SET_SINGLEWIRE_MODE:
    case CMD_SET_SYSTYPE: return 1;
    default: return 0;
    }
}

// 5 bytes: flags, bitrate
static size_t put_bus(const gvret_t *g, int i, uint8_t *o)
{
    memset(o, 0, 5);
    if (i < GVRET_NUM_BUSES) {
        o[0] = (g->enabled[i] ? 1 : 0) | (g->listen_only[i] ? 1 << 4 : 0);   // bit 4: listen-only
        put32(o + 1, g->bitrate[i]);
    }
    return 5;
}

// Reply for a complete, argument-less query; returns its length.
static size_t reply(const gvret_t *g, uint8_t cmd, uint32_t now_us, uint8_t *o)
{
    size_t n = 0;
    o[n++] = 0xF1;
    o[n++] = cmd;
    switch (cmd) {
    case CMD_TIME_SYNC:
        put32(o + n, now_us);
        return n + 4;
    case CMD_GET_DIG_INPUTS:
        o[n++] = 0;
        o[n++] = 0;   // checksum
        return n;
    case CMD_GET_ANALOG_INPUTS:
        memset(o + n, 0, 9);   // four 16-bit inputs + checksum
        return n + 9;
    case CMD_GET_CANBUS_PARAMS:
        n += put_bus(g, 0, o + n);
        return n + put_bus(g, 1, o + n);
    case CMD_GET_DEVICE_INFO:
        o[n++] = BUILD_NUM & 0xFF;
        o[n++] = BUILD_NUM >> 8;
        o[n++] = EEPROM_VER;
        o[n++] = 0;   // file output type: none
        o[n++] = 0;   // auto-start logging: no
        o[n++] = 0;   // single-wire mode: no
        return n;
    case CMD_KEEPALIVE:
        o[n++] = 0xDE;
        o[n++] = 0xAD;
        return n;
    case CMD_GET_NUMBUSES:
        o[n++] = GVRET_NUM_BUSES;
        return n;
    case CMD_GET_EXT_BUSES:
        for (int i = 2; i < 5; i++) {   // always three; those not fitted are zero
            n += put_bus(g, i, o + n);
        }
        return n;
    default:
        return 0;   // commands with no reply
    }
}

gvret_event_t gvret_feed(gvret_t *g, uint8_t b, uint32_t now_us, uint8_t *out, size_t *out_len)
{
    *out_len = 0;
    if (g->step < 0) {   // idle: only a command start or the binary-mode byte mean anything
        if (b == 0xF1) {
            g->step = 0;
        } else if (b == 0xE7) {
            return GVRET_EV_BINARY_MODE;
        }
        return GVRET_EV_NONE;
    }
    if (g->step == 0) {
        g->cmd = b;
        g->need = args_for(b);
        g->acc = 0;
        g->step = 1;
        if (g->need == 0) {
            *out_len = reply(g, b, now_us, out);
            g->step = -1;
        }
        return GVRET_EV_NONE;
    }

    int i = g->step - 1;   // index of this argument byte
    g->step++;
    if (g->need == -1) {   // a frame to transmit: id:4, bus:1, len:1, data:len (then an ignored 0)
        if (i == 5) {
            g->tx_len = (b & 0x0F) > 8 ? 8 : (b & 0x0F);
        }
        if (i >= 5 && i == 5 + g->tx_len) {
            g->step = -1;
            return GVRET_EV_TX_DROPPED;
        }
        return GVRET_EV_NONE;
    }

    if (g->cmd == CMD_SETUP_CANBUS) {   // two 32-bit words, one per bus
        g->acc |= (uint32_t)b << (8 * (i % 4));
        if (i % 4 == 3) {
            uint32_t w = g->acc;
            gvret_bus_req_t *r = &g->req[i / 4];
            g->acc = 0;
            if (w == 0) {
                r->enabled = false;
                r->bitrate = 0;
            } else {
                // bit 31: flags present, bit 30: enable, bit 29: listen-only (ignored: the board mode decides)
                r->enabled = (w & 0x80000000u) ? (w & 0x40000000u) != 0 : true;
                r->bitrate = w & 0xFFFFF;
                if (r->bitrate > 1000000) {
                    r->bitrate = 1000000;
                }
            }
        }
    }
    if (g->step - 1 == g->need) {
        g->step = -1;
        return g->cmd == CMD_SETUP_CANBUS ? GVRET_EV_SETUP_BUSES : GVRET_EV_NONE;
    }
    return GVRET_EV_NONE;
}
