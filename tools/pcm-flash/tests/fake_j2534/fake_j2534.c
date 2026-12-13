/* Minimal J2534 v04.04 stand-in for tests: raw CAN loopback that echoes every write (TX_MSG_TYPE) and answers
   OBD 01 42 on 7E0 with 13.580 V. READ_VBATT reports 12.345 V. Build: gcc -shared -fPIC -o fake_j2534.so fake_j2534.c */
#include <stdint.h>
#include <string.h>

typedef struct { unsigned long ProtocolID, RxStatus, TxFlags, Timestamp, DataSize, ExtraDataIndex;
                 unsigned char Data[4128]; } PASSTHRU_MSG;

static PASSTHRU_MSG q[64];
static int qh, qt, filters, opened;

static void push(const PASSTHRU_MSG *m) { q[qt++ % 64] = *m; }

int32_t PassThruOpen(const void *name, unsigned long *dev) { (void)name; opened = 1; *dev = 1; return 0; }
int32_t PassThruClose(unsigned long dev) { (void)dev; opened = 0; return 0; }
int32_t PassThruConnect(unsigned long dev, unsigned long proto, unsigned long flags, unsigned long baud,
                        unsigned long *chan) {
    if (dev != 1 || proto != 5 || flags != 0x800 || baud != 500000) return 7;
    *chan = 5; return 0;
}
int32_t PassThruDisconnect(unsigned long chan) { (void)chan; return 0; }
int32_t PassThruStartMsgFilter(unsigned long chan, unsigned long type, const PASSTHRU_MSG *mask,
                               const PASSTHRU_MSG *pat, const PASSTHRU_MSG *fc, unsigned long *id) {
    (void)chan; (void)fc;
    if (type != 1 || mask->DataSize != 4 || pat->DataSize != 4) return 7;
    *id = ++filters; return 0;
}
int32_t PassThruWriteMsgs(unsigned long chan, const PASSTHRU_MSG *m, unsigned long *n, unsigned long t) {
    (void)chan; (void)t;
    for (unsigned long i = 0; i < *n; i++) {
        PASSTHRU_MSG e = m[i];
        e.RxStatus = 0x01 | (m[i].TxFlags & 0x100);          /* echo of our own frame */
        push(&e);
        const unsigned char *d = m[i].Data;
        if (m[i].DataSize >= 7 && d[2] == 0x07 && d[3] == 0xE0 && d[4] == 0x02 && d[5] == 0x01 && d[6] == 0x42) {
            PASSTHRU_MSG r; memset(&r, 0, sizeof r);
            r.ProtocolID = 5; r.DataSize = 12;
            unsigned char rd[12] = {0, 0, 0x07, 0xE8, 0x04, 0x41, 0x42, 0x35, 0x0C, 0, 0, 0};
            memcpy(r.Data, rd, 12);
            push(&r);
        }
    }
    return 0;
}
int32_t PassThruReadMsgs(unsigned long chan, PASSTHRU_MSG *m, unsigned long *n, unsigned long t) {
    (void)chan; (void)t;
    if (qh == qt) { *n = 0; return 16; }   /* ERR_BUFFER_EMPTY */
    *m = q[qh++ % 64]; *n = 1; return 0;
}
int32_t PassThruIoctl(unsigned long id, unsigned long ioctl, const void *in, void *out) {
    (void)id; (void)in;
    if (ioctl != 3) return 1;
    *(uint32_t *)out = 12345; return 0;
}
int32_t PassThruGetLastError(char *buf) { strcpy(buf, "fake"); return 0; }
