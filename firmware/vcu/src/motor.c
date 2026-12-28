// Honda's Id and Iq tables, 0-100 Nm in steps of 10: 1K001-RBJ-J040 0x1A088 and 0x1A130 [read from the firmware].
// Stored there as power-invariant dq x 256; converted here to peak phase amps (x 0.8165). Checked against the
// stock file by test/check_tables.py. Not measured on the motor.
#include "motor.h"

#include "config.h"
#include "util.h"

#define N 11
static const float NM[N] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
static const float ID[N] = {0, -4.78f, -12.61f, -20.74f, -29.60f, -39.68f, -51.48f, -65.40f, -82.02f, -101.70f, -124.97f};
static const float IQ[N] = {0, 24.74f, 47.48f, 68.87f, 89.49f, 109.74f, 130.07f, 151.01f, 172.93f, 196.37f, 221.76f};
#define K_PP   9.0f          // 1.5 x 6 pole pairs
#define LD_LQ  (-138.5e-6f)  // Ld - Lq, H [model]

float motor_amps(float nm)
{
    float amps[N];
    for (int i = 0; i < N; i++) amps[i] = sqrtf(ID[i] * ID[i] + IQ[i] * IQ[i]);
    float a = interp(NM, amps, N, fabsf(nm));
    return nm < 0 ? -a : a;
}

// On Honda's current path this returns the table exactly. Off it (field weakening adds negative Id) the magnet
// value fitted at the same Iq is kept and only the reluctance part changes.
float motor_nm(float id, float iq)
{
    float q = fabsf(iq), nm;
    if (q <= IQ[N - 1]) {
        nm = interp(IQ, NM, N, q) + K_PP * LD_LQ * (id - interp(IQ, ID, N, q)) * q;
    } else {
        float flux = NM[N - 1] / (K_PP * IQ[N - 1]) - LD_LQ * ID[N - 1];
        nm = K_PP * (flux + LD_LQ * id) * q;
    }
    return iq < 0 ? -nm : nm;
}

// Close fit to Honda's loss map 0x196A4: current-squared loss plus a part that grows with speed.
float motor_loss_w(float amps, float rpm) { return 0.040f * amps * amps + 0.13f * rpm; }
