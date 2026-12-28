// Replays the 1 December IMA-CAN log (SavvyCAN CSV, not in the repo) through the real code:
//   1. every logged MCM frame is decoded and rebuilt; it must come out byte for byte the same;
//   2. the logged PCM and CVT frames drive the VCU, and its command must never pass the request or its own limits.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plant.h"

static float s16(const uint8_t *p, float k) { return (int16_t)be16(p) * k; }

static bool rebuild(uint32_t id, const uint8_t *d, int len)
{
    static const struct { uint16_t id; uint32_t slot; int k; } M[] = {{0x111, 0, 0}, {0x141, 1, 1}, {0x169, 2, 2}, {0x179, 3, 3}, {0x231, 4, 4}, {0x261, 5, 5}, {0x307, 6, 6}};
    honda_tx_t t = {0};
    int m = 0;
    while (M[m].id != id) m++;
    switch (id) {
    case 0x111: t.motor_rpm = be16(d); t.bus_v = be16(d + 2) * 0.01f; t.engine_running = d[5] == 0x88; break;
    case 0x141: t.max_nm = s16(d, 0.02f); t.min_nm = s16(d + 2, 0.02f); t.actual_nm = s16(d + 4, 0.02f); break;
    case 0x169: t.battery_w = s16(d, 1); t.charge_target_w = s16(d + 2, 1); t.discharge_target_w = s16(d + 4, 1); break;
    case 0x179: t.charge_limit_w = s16(d, 1); t.discharge_limit_w = s16(d + 2, 1); break;
    case 0x231: t.soc_pct = be16(d + 2) * 0.01f; t.accessory_w = s16(d + 4, 1); break;
    case 0x307: t.soc_pct = be16(d + 2) * 0.01f; t.battery_c = (float)(d[1] & 0x7F) - 40; break;
    }
    uint8_t ctr[7];
    memset(ctr, d[len - 1] >> 4 & 3, sizeof ctr);
    can_t f;
    return honda_tx(&t, M[m].slot, ctr, &f) && f.id == id && f.len == len && !memcmp(f.d, d, (size_t)len);
}

int main(int argc, char **argv)
{
    FILE *in = argc > 1 ? fopen(argv[1], "r") : 0;
    if (!in) { fprintf(stderr, "usage: replay <can1.csv>\n"); return 2; }
    char line[200];
    unsigned long frames = 0, same = 0, b6 = 0, over = 0, wrong_way = 0, ctl = 0, moved = 0, late = 0;
    double t0 = -1, prev = 0, wrap = 0;
    float peak = 0, low = 0;

    now = 1000;
    plant_reset(3, true, 6500);
    P.ign = true; P.rpm = 0;
    run(1000);
    P.rpm = 900;
    if (!run_until(S_RUN, 20000)) { printf("never reached RUN\n"); return 1; }
    P.drop_115 = P.drop_17d = P.drop_13d = true;           // the log takes over
    uint32_t start = now;

    if (!fgets(line, sizeof line, in)) return 2;
    while (fgets(line, sizeof line, in)) {
        double us; unsigned id, len, b[8] = {0};
        int n = sscanf(line, "%lf,%x,%*[^,],%*[^,],%*d,%u,%x,%x,%x,%x,%x,%x,%x,%x", &us, &id, &len, b, b + 1, b + 2, b + 3, b + 4, b + 5, b + 6, b + 7);
        if (n < 4 || len > 8) continue;
        uint8_t d[8];
        for (int i = 0; i < 8; i++) d[i] = (uint8_t)b[i];
        if (id == 0x111 || id == 0x141 || id == 0x169 || id == 0x179 || id == 0x231 || id == 0x261 || id == 0x307) {
            frames++;
            uint8_t e[8];
            memcpy(e, d, 8);
            if (id == 0x179 && d[6] == 0x0F) {              // meaning unknown, the VCU always sends 07
                b6++;
                e[6] = 0x07;
                e[7] = (uint8_t)((d[7] & 0x30) | honda_checksum(id, e, 8));
            }
            same += rebuild(id, e, (int)len);
        }
        // time: drop the frames logged before the clock was set, and unwrap the 32-bit microsecond counter
        if (t0 < 0 || (us < prev && ctl < 2000 && frames < 1000)) { t0 = us; start = now; wrap = 0; }
        else if (us < prev - 2e9) wrap += 4294967296.0;
        prev = us;
        uint32_t at = start + (uint32_t)((us + wrap - t0) / 1000);
        if (id == 0x17D) P.rpm = be16(d);
        while ((int32_t)(at - now) > 0) {
            step();
            if (now % 10 != 8) continue;                   // just after a control pass
            ctl++;
            bool have = now - V.car.t_request.ms <= T_REQUEST_MS && (V.car.mode == MODE_IDLE || V.car.mode == MODE_DRIVE);
            float req = have ? V.car.request_nm : 0, cmd = V.tq.cmd_nm;
            if (fabsf(cmd) > fabsf(req) + 0.001f || cmd > V.lim.max_nm + 0.001f || cmd < V.lim.min_nm - 0.001f) over++;
            if (cmd * req < 0) wrong_way++;
            if (cmd != 0) moved++;
            if (!have) late++;
            peak = fmaxf(peak, cmd); low = fminf(low, cmd);
        }
        if (id == 0x115 || id == 0x17D || id == 0x13D) {
            can_t f = {.id = id, .bus = BUS_IMA, .len = (uint8_t)len, .ms = now};
            memcpy(f.d, d, 8);
            vcu_rx(&V, &f);
        }
    }
    printf("MCM frames %lu, rebuilt identically %lu (0x179 B6 = 0F in %lu)\n", frames, same, b6);
    printf("control passes %lu, with torque %lu, no usable request %lu\n", ctl, moved, late);
    printf("over the request or limit %lu, wrong direction %lu, command %.1f to %.1f Nm, frames rejected %lu\n", over, wrong_way,
           (double)low, (double)peak, (unsigned long)V.car.rejected);
    printf("end: state %d, faults %lx\n", V.state, (unsigned long)(V.faults.active | V.faults.latched));
    return !(frames && same == frames && !over && !wrong_way && moved);
}
