// Random faults for many simulated hours: ./soak <hours> <seed>. Checks the rules that must hold whatever goes wrong.
#include <stdio.h>
#include <stdlib.h>

#include "plant.h"

static uint32_t rng;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng % n; }
static int bad;
#define MUST(c) do { if (!(c)) { if (bad++ < 5) printf("BROKEN at %lu ms, state %d ct %d faults %lx: %s\n", (unsigned long)now, V.state, V.ct.state, (unsigned long)(V.faults.active | V.faults.latched), #c); } } while (0)

int main(int argc, char **argv)
{
    double hours = argc > 1 ? atof(argv[1]) : 1;
    uint32_t seed = argc > 2 ? (uint32_t)atoi(argv[2]) : 1;
    plant_mpi = argc > 3;       // third argument: mpi or nimh
    plant_nimh = argc > 3 && argv[3][0] == 'n';
    rng = seed * 2654435761u | 1;
    now = 1000;
    plant_reset(3 + (int)(seed % 3), seed & 1, 6500);
    uint64_t end = (uint64_t)(hours * 3600e3), faults = 0, run_ms = 0;
    uint32_t next = 0, on_since = 0, last_req_ms = now, prev_close = 0, t_change = 0, t_dcdc = 0;
    static float tq[40];
    for (uint64_t ms = 0; ms < end; ms++) {
        if (ms % 200 == 0) {                        // the driver
            if (rnd(4) == 0) P.request_nm = (float)rnd(200) - 100;
            if (rnd(8) == 0) P.rpm = 800 + (float)rnd(rnd(2) ? 1000 : 5200);
            if (!P.ign || now - on_since < 1500) P.rpm = 0;
            P.mode = rnd(20) ? MODE_DRIVE : (uint8_t[]){0x21, 0x22, 0x23}[rnd(3)];
            P.kph = (float)rnd(110);
            if (rnd(V.state == S_FAULT ? 60 : P.ign ? 1500 : 30) == 0) P.ign = !P.ign;
        }
        if (ms >= next) {                           // faults come and go
            float cell = 3.3f + (float)rnd(70) * 0.01f;
            bool ign = P.ign;
            int f = (int)rnd(26);
            P.drop_115 = f == 0; P.drop_17d = f == 1; P.drop_13d = f == 2; P.drop_bms = f == 3; P.drop_cells = f == 4;
            P.drop_inv = f == 5; P.freeze_inv = f == 6; P.ima_no_ack = f == 7; P.corrupt = f == 8; P.repeat_ctr = f == 9;
            P.inv_trip = f == 10; P.interlock = f != 11; P.crash = f != 12; P.weld_p = f == 13; P.weld_pre = f == 14;
            P.p_stuck_open = f == 15; P.short_bus = f == 16; P.torque_error = f == 17 ? 0.5f : 1; P.wheel_scale0 = f == 18 ? 0.1f : 1;
            P.temp_c = f == 19 ? 62 : f == 20 ? 46 : 22; P.cell_v = f == 21 ? 4.25f : f == 22 ? 2.95f : cell; P.dcdc_dead = f == 23;
            P.soc_real = (float)rnd(100);
            P.ign = ign;
#ifdef BOARD_DUAL
            P.drop_mpi = f == 24 && ms / 60000 % 3 == 0; P.drop_dcdc = f == 24 && ms / 60000 % 3 == 1; P.mpi_short = f == 25 && ms / 60000 % 3 == 0;
            P.mpi_hot = f == 25 && ms / 60000 % 3 == 1;
            if (plant_nimh) {
                P.cell_v = f == 21 ? 1.72f : f == 22 ? 0.95f : 1.18f + (float)rnd(24) * 0.01f;
                for (int i = 0; i < 3; i++) P.batt_c[i] = P.temp_c + (float)rnd(3);
                P.drop_blocks = f == 3 || f == 4;
                for (int i = 0; i < 7; i++) P.weak_v[i] = 0;
                P.weak_v[rnd(7)] = f == 25 && ms / 60000 % 3 == 2 ? -(float)rnd(8) : 0;
                P.no_sensor_5v = f == 24 && ms / 60000 % 3 == 2; P.fine_wrong = f == 25 && ms / 60000 % 3 == 0;
                if (f == 23) P.batt_c[rnd(3)] = rnd(2) ? 140 : -273;
            }
#endif
            t_change = now;
            faults += f < (plant_mpi ? 26 : 24);
            next = (uint32_t)ms + (rnd(3) ? 50 + rnd(3000) : 20000 + rnd(40000));
        }
        step();
        bool on = V.state != S_OFF;
        if (!on) on_since = now;
        run_ms += V.state == S_RUN;

        // R1: IMA-CAN never misses a frame while awake
        if (now - on_since > 100) MUST(now - P.last_tx[0x111] <= 10 && now - P.last_tx[0x141] <= 10 && now - P.last_tx[0x179] <= 10 && now - P.last_tx[0x307] <= 100);
        MUST(P.bad_checksum == 0 && P.uds_not_read == 0 && P.sent_f_can == 0);
        // R2 and R4
        if (V.car.t_request.seen) last_req_ms = V.car.t_request.ms;
        float req = V.car.request_nm;
        if (now % 10 == 8) MUST(fabsf(V.tq.cmd_nm) <= fabsf(req) + 0.001f && V.tq.cmd_nm * req >= 0);
        if (now - last_req_ms > 50) MUST(P.cmd_a == 0 || now - P.inv_t_cmd > 40);
        MUST(V.tq.cmd_nm == 0 || V.ct.state == CT_CLOSED);
        // R3: 0x141 carries a torque the motor really had in the last 40 ms
        tq[now % 40] = motor_nm(P.id, P.iq);
        if (P.inv_run && !P.drop_inv && now - on_since > 100 && now - P.inv_t_run > 100 && now - t_change > 100) {
            float lo = 1e9f, hi = -1e9f;
            for (int i = 0; i < 40; i++) { lo = fminf(lo, tq[i]); hi = fmaxf(hi, tq[i]); }
            MUST(sent_torque() > lo - 1 && sent_torque() < hi + 1);
        }
        // R5: main+ never closes onto a bus that isn't precharged
        if (V.out.coil[COIL_P] && !prev_close && now - t_change > 1000) MUST(fabsf(P.bus_v - P.pack_v) < P.pack_v * 0.08f);
        prev_close = V.out.coil[COIL_P];
        // R11 and the hardware chain
        if (P.n_tx[0x179]) MUST(P.last[0x179].d[5] == 3);
        if (now % 10 == 8 && on) MUST((P.interlock && P.crash) || !V.out.master_enable);
        MUST(!V.out.dcdc || V.ct.state == CT_CLOSED || now % 10 != 8);
        // the DC-DC's output jumps if its supply goes before its enable does
        if (V.out.dcdc) t_dcdc = now;
#ifdef BOARD_DUAL
        // the gates never run with main+ told to open, with an MPI fault, or in Yaris mode, and only one inverter has power
        MUST(!V.out.gates || (plant_mpi && V.out.coil[COIL_P] && !fault_on(&V.faults, F_MPI_FAULT)));
        MUST(!(V.out.inverter_12v && V.out.mini_12v));
        if (plant_nimh) {
            MUST(V.lim.discharge_w <= 9500 && V.lim.charge_w <= 8700 && (V.nimh.soc > 22 || V.lim.discharge_w == 0) && (V.nimh.soc < 80 || V.lim.charge_w == 0));
            MUST(!V.out.bms_12v);
            // above 3,000 rpm main+ is told to open only for these, or if closing it just failed. The half-second unload may see a rev
            static bool was;
            static float rpm;
            if (V.ct.state != CT_UNLOAD && was) rpm = V.ct.state == CT_FALL ? rpm : V.rpm;
            if (V.ct.state == CT_UNLOAD && V.ct.t0 == now) rpm = V.rpm;
            bool main_p = V.out.coil[COIL_P];
            if (was && !main_p && rpm >= 3000 && V.ct.state != CT_FAULT)
                MUST(fault_on(&V.faults, F_CRASH) || fault_on(&V.faults, F_INTERLOCK) || fault_on(&V.faults, F_CONTACTOR) || fault_on(&V.faults, F_CELL_HIGH) ||
                     fault_on(&V.faults, F_PACK_HOT) || V.over_open);
            was = main_p;
            if (now % 10 == 8 && (P.no_sensor_5v || P.drop_blocks) && now - t_change > 600) MUST(V.tq.cmd_nm == 0);
        }
        if (plant_mpi && on && now - on_since > 100) MUST(now - P.t_dcdc_cmd <= 60);
        if (!plant_mpi)
#endif
        MUST(V.out.inverter_12v || t_dcdc == 0 || now - t_dcdc >= 10);
        if (bad > 20) break;
    }
    printf("seed %lu: %.1f h, %llu faults injected, %.1f h in RUN, %lu frames of 0x111, %d broken rules\n", (unsigned long)seed, hours,
           (unsigned long long)faults, (double)run_ms / 3600e3, (unsigned long)P.n_tx[0x111], bad);
    return bad != 0;
}
