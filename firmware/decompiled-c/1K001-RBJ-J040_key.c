/* 1K001-RBJ-J040, motor ECU (MCM / DMCM), V850E, little-endian: only the functions we have identified */
#include <stdbool.h>
#include <stdint.h>
typedef uint8_t byte, undefined, undefined1;
typedef uint16_t ushort, undefined2;
typedef uint32_t uint, undefined4;
typedef uint64_t ulonglong, undefined8;
typedef int64_t longlong;
typedef int8_t sbyte;
typedef void code();
/* Look-up tables. The data and axis values are in the _calibration.c file. */
typedef struct { byte nx, type_x, type_y, pad; void *x, *y; } map1d;
typedef struct { byte nx, type_x, ny, type_y, type_z, pad[3]; void *x, *y, *z; } map2d;
/* Ghidra helpers: CONCATab(hi, lo) joins an a-byte and a b-byte value. */
#define CONCAT11(h, l) ((ushort)((byte)(h) << 8 | (byte)(l)))
#define CONCAT12(h, l) ((uint)(byte)(h) << 16 | (ushort)(l))
#define CONCAT21(h, l) ((uint)(ushort)(h) << 8 | (byte)(l))
#define CONCAT22(h, l) ((uint)(ushort)(h) << 16 | (ushort)(l))
#define CONCAT44(h, l) ((ulonglong)(uint)(h) << 32 | (uint)(l))

/* Globals. RAM unless the name starts with cal_, map or table_. */
extern void * PTR_PTR_00010000; /* 0x10000 */
extern undefined2 DAT_00010460; /* 0x10460 */
extern short sin_table[16384]; /* 0x106d0 [verified] sin(2*pi*i/16384) * 16384 */
extern sbyte cal_18700; /* 0x18700 */
extern sbyte cal_18701; /* 0x18701 */
extern sbyte cal_18708; /* 0x18708 */
extern short cal_1874e; /* 0x1874e */
extern short cal_18750; /* 0x18750 */
extern short cal_18752; /* 0x18752 */
extern short cal_18754; /* 0x18754 */
extern short cal_18762; /* 0x18762 */
extern short cal_default_temperature; /* 0x18776 [verified] 0.1 C */
extern short cal_default_hv_voltage; /* 0x18778 [verified] 0.05 V = 10 V */
extern short cal_1877a; /* 0x1877a */
extern short cal_1877c; /* 0x1877c */
extern short cal_default_rpm; /* 0x1877e [verified] */
extern short cal_18780; /* 0x18780 */
extern map1d map1d_187ac; /* 0x187ac */
extern map1d map1d_187b8; /* 0x187b8 */
extern short cal_187c6; /* 0x187c6 */
extern short cal_187d8; /* 0x187d8 */
extern short cal_187da; /* 0x187da */
extern short cal_187dc; /* 0x187dc */
extern short cal_187de; /* 0x187de */
extern short cal_187e0; /* 0x187e0 */
extern short cal_187e2; /* 0x187e2 */
extern short cal_187e4; /* 0x187e4 */
extern short cal_187e6; /* 0x187e6 */
extern map2d map_thermal_heat_vs_rpm_voltage_inf; /* 0x18854 [inferred] x = rpm, y = voltage in 0.01 V: term added to torque in the thermal index */
extern map1d map1d_188a4; /* 0x188a4 */
extern map1d map1d_188b0; /* 0x188b0 */
extern map1d map1d_188bc; /* 0x188bc */
extern short cal_thermal_index_release; /* 0x188c8 [verified] 0.2 */
extern short cal_thermal_index_trip; /* 0x188ca [verified] 0.8 */
extern short cal_thermal_limit_ramp; /* 0x188cc [verified] 0.01 Nm per tick */
extern short cal_thermal_hot_max; /* 0x188ce [verified] 0.01 Nm: limit while tripped */
extern short cal_thermal_hot_min; /* 0x188d0 [verified] 0.01 Nm: regen cut to -20 Nm while tripped */
extern short cal_thermal_ok_max; /* 0x188d2 [verified] 0.01 Nm */
extern short cal_thermal_ok_min; /* 0x188d4 [verified] 0.01 Nm */
extern short cal_188d6; /* 0x188d6 */
extern short cal_188d8; /* 0x188d8 */
extern short cal_188da; /* 0x188da */
extern short cal_188dc; /* 0x188dc */
extern short cal_188de; /* 0x188de */
extern ushort cal_188e0; /* 0x188e0 */
extern ushort cal_188e2; /* 0x188e2 */
extern ushort cal_188e4; /* 0x188e4 */
extern ushort cal_188e6; /* 0x188e6 */
extern short cal_temperature_limit_max[5]; /* 0x188e8 [verified] 0.01 Nm: hottest, hot, warm, normal, fault. No cut at any temperature in J040 */
extern short cal_temperature_limit_min[5]; /* 0x188f2 [verified] 0.01 Nm */
extern short cal_temperature_limit_ramp; /* 0x188fc [verified] 0.01 Nm per tick */
extern short cal_temperature_thresholds[6]; /* 0x188fe [verified] enter/stay pairs, 0.1 C: never reached, so the temperature limit is switched off in J040 */
extern ushort cal_1890a; /* 0x1890a */
extern short cal_assist_torque_default; /* 0x18aa4 [verified] 0.01 Nm, used when voltage or rpm is invalid */
extern short cal_regen_torque_default; /* 0x18aa6 [verified] 0.01 Nm, used when voltage or rpm is invalid */
extern map2d map_assist_power; /* 0x18ae8 [verified] W. x = motor rpm, y = HV voltage in 0.05 V. Limits assist in the drive logs */
extern map2d map_regen_power; /* 0x18afc [verified] W. x = motor rpm, y = HV voltage in 0.05 V. Limits regen in the drive logs */
extern short cal_angle_max_default; /* 0x18b28 [verified] */
extern short cal_angle_min_default; /* 0x18caa [verified] */
extern map2d map_angle_limit_max_inf; /* 0x18cec [inferred] x = motor rpm, y = HV voltage in 0.05 V: voltage-vector angle limit, 4096 = 90 degrees */
extern map2d map_angle_limit_min_inf; /* 0x18d00 [inferred] x = motor rpm, y = HV voltage in 0.05 V: voltage-vector angle limit */
extern short cal_torque_clamp_max; /* 0x18d14 [verified] 0.01 Nm = +100 Nm */
extern short cal_torque_clamp_min; /* 0x18d16 [verified] 0.01 Nm = -100 Nm */
extern int cal_cNm_to_q8_a; /* 0x18d30 [verified] 2^32/100: (x * this) >> 24 turns 0.01 Nm into Nm * 256 */
extern byte cal_18d35; /* 0x18d35 */
extern sbyte cal_18d36; /* 0x18d36 */
extern sbyte cal_18d37; /* 0x18d37 */
extern int cal_18d38; /* 0x18d38 */
extern int cal_18d3c; /* 0x18d3c */
extern int cal_18d40; /* 0x18d40 */
extern int cal_18d44; /* 0x18d44 */
extern int cal_18d48; /* 0x18d48 */
extern int cal_18d4c; /* 0x18d4c */
extern sbyte cal_18d52; /* 0x18d52 */
extern short cal_18d54; /* 0x18d54 */
extern short cal_18d56; /* 0x18d56 */
extern short cal_18d58; /* 0x18d58 */
extern int cal_18d60; /* 0x18d60 */
extern short cal_18d64; /* 0x18d64 */
extern short cal_18d66; /* 0x18d66 */
extern int cal_18d68; /* 0x18d68 */
extern int cal_cNm_to_q8_b; /* 0x18d6c [verified] 2^32/100 */
extern byte cal_18d70; /* 0x18d70 */
extern byte cal_18d72; /* 0x18d72 */
extern byte cal_18d73; /* 0x18d73 */
extern short cal_18d74; /* 0x18d74 */
extern short cal_18d76; /* 0x18d76 */
extern int cal_18d78; /* 0x18d78 */
extern int cal_18d7c; /* 0x18d7c */
extern int cal_18d88; /* 0x18d88 */
extern byte cal_18d8c; /* 0x18d8c */
extern short cal_18d8e; /* 0x18d8e */
extern ushort cal_18d90; /* 0x18d90 */
extern ushort cal_18d92; /* 0x18d92 */
extern ushort cal_18d94; /* 0x18d94 */
extern ushort cal_18d96; /* 0x18d96 */
extern byte cal_18d98; /* 0x18d98 */
extern byte cal_18d99; /* 0x18d99 */
extern byte cal_18d9a; /* 0x18d9a */
extern byte cal_18d9b; /* 0x18d9b */
extern int cal_18da0; /* 0x18da0 */
extern byte cal_18da4; /* 0x18da4 */
extern byte cal_18da5; /* 0x18da5 */
extern short cal_18da6; /* 0x18da6 */
extern ushort cal_18da8; /* 0x18da8 */
extern ushort cal_18dac; /* 0x18dac */
extern int cal_18db0; /* 0x18db0 */
extern int cal_18db4; /* 0x18db4 */
extern short cal_18db8; /* 0x18db8 */
extern short cal_18dba; /* 0x18dba */
extern ushort cal_18dbc; /* 0x18dbc */
extern ushort cal_18dbe; /* 0x18dbe */
extern byte cal_18e26; /* 0x18e26 */
extern byte cal_18e27; /* 0x18e27 */
extern short cal_1902e; /* 0x1902e */
extern int cal_19030; /* 0x19030 */
extern int cal_19034; /* 0x19034 */
extern int cal_19038; /* 0x19038 */
extern int cal_1903c; /* 0x1903c */
extern int cal_19040; /* 0x19040 */
extern int cal_19044; /* 0x19044 */
extern int cal_19048; /* 0x19048 */
extern byte cal_1904c; /* 0x1904c */
extern byte cal_1904d; /* 0x1904d */
extern int cal_19050; /* 0x19050 */
extern int cal_19054; /* 0x19054 */
extern int cal_19058; /* 0x19058 */
extern int cal_1905c; /* 0x1905c */
extern int cal_19060; /* 0x19060 */
extern byte cal_19064; /* 0x19064 */
extern int cal_19068; /* 0x19068 */
extern int cal_1906c; /* 0x1906c */
extern int cal_195b0; /* 0x195b0 */
extern int cal_195b4; /* 0x195b4 */
extern int cal_195b8; /* 0x195b8 */
extern int cal_195bc; /* 0x195bc */
extern int cal_195c0; /* 0x195c0 */
extern int cal_195c4; /* 0x195c4 */
extern int cal_195c8; /* 0x195c8 */
extern int cal_195cc; /* 0x195cc */
extern int cal_195d0; /* 0x195d0 */
extern int cal_195d4; /* 0x195d4 */
extern byte cal_195d8; /* 0x195d8 */
extern sbyte cal_195d9; /* 0x195d9 */
extern int cal_195dc; /* 0x195dc */
extern int cal_195e0; /* 0x195e0 */
extern int cal_195e4; /* 0x195e4 */
extern int cal_195e8; /* 0x195e8 */
extern int cal_195ec; /* 0x195ec */
extern int cal_195f0; /* 0x195f0 */
extern int cal_195f4; /* 0x195f4 */
extern int cal_195f8; /* 0x195f8 */
extern int cal_195fc; /* 0x195fc */
extern int cal_19600; /* 0x19600 */
extern int cal_19604; /* 0x19604 */
extern int cal_19608; /* 0x19608 */
extern int cal_1960c; /* 0x1960c */
extern int cal_19614; /* 0x19614 */
extern byte cal_19618; /* 0x19618 */
extern int cal_1961c; /* 0x1961c */
extern sbyte cal_19628; /* 0x19628 */
extern short cal_1962a; /* 0x1962a */
extern short cal_1962c; /* 0x1962c */
extern int cal_19630; /* 0x19630 */
extern sbyte cal_19634; /* 0x19634 */
extern int cal_19638; /* 0x19638 */
extern int cal_1963c; /* 0x1963c */
extern ushort cal_1a004; /* 0x1a004 */
extern map2d map2d_1a008; /* 0x1a008 */
extern map2d map2d_1a01c; /* 0x1a01c */
extern ushort cal_1a030; /* 0x1a030 */
extern short cal_gain_ramp_down; /* 0x1a032 [verified] of 16384 per tick, while the voltage angle is at its limit */
extern short cal_gain_ramp_up; /* 0x1a034 [verified] of 16384 per tick */
extern int cal_overspeed_start; /* 0x1a038 [verified] rpm * 256 = 6400 rpm: torque falls to 0 over the next 256 rpm */
extern int cal_undervoltage_start; /* 0x1a03c [verified] V * 256 = 73.8 V: full torque above */
extern int cal_undervoltage_end; /* 0x1a040 [verified] V * 256 = 50 V: no torque below */
extern int cal_undervoltage_slope; /* 0x1a044 [verified] 1 / (73.8 - 50) V scaled */
extern int cal_actual_torque_lag; /* 0x1a048 [verified] 0.1 per tick */
extern int cal_1a054; /* 0x1a054 */
extern int cal_1a058; /* 0x1a058 */
extern int cal_1a06c; /* 0x1a06c */
extern sbyte cal_1a074; /* 0x1a074 */
extern byte cal_1a075; /* 0x1a075 */
extern short cal_angle_clamp_max; /* 0x1a076 [verified] */
extern short cal_angle_clamp_min; /* 0x1a078 [verified] */
extern int table_id_positive_torque[21]; /* 0x1a088 [verified] Id reference per 10 Nm, 0 to 200 Nm, flat from 100 Nm; probably A * 256 */
extern int table_id_negative_torque[21]; /* 0x1a0dc [verified] Id reference per -10 Nm, flat from -100 Nm; probably A * 256 */
extern int table_iq_positive_torque[21]; /* 0x1a130 [verified] Iq reference per 10 Nm, flat from 100 Nm; probably A * 256 */
extern int table_iq_negative_torque[21]; /* 0x1a184 [verified] Iq reference per -10 Nm, flat from -100 Nm; probably A * 256 */
extern short cal_1a1e4; /* 0x1a1e4 */
extern short cal_1a1e6; /* 0x1a1e6 */
extern int cal_hv_present_threshold_inf; /* 0x1a1e8 [inferred] V * 256 = 55 V, precharge or enable condition */
extern int cal_1a1ec; /* 0x1a1ec */
extern int cal_1a1f0; /* 0x1a1f0 */
extern sbyte cal_1a1f4; /* 0x1a1f4 */
extern byte cal_1a1f5; /* 0x1a1f5 */
extern int cal_1a1f8; /* 0x1a1f8 */
extern int cal_1a1fc; /* 0x1a1fc */
extern sbyte cal_1a200; /* 0x1a200 */
extern sbyte cal_1a201; /* 0x1a201 */
extern sbyte cal_1a202; /* 0x1a202 */
extern sbyte cal_1a203; /* 0x1a203 */
extern sbyte cal_1a204; /* 0x1a204 */
extern sbyte cal_1a205; /* 0x1a205 */
extern sbyte cal_1a206; /* 0x1a206 */
extern short cal_1a208; /* 0x1a208 */
extern short cal_1a20a; /* 0x1a20a */
extern short cal_1a20c; /* 0x1a20c */
extern short cal_1a20e; /* 0x1a20e */
extern short cal_1a272; /* 0x1a272 */
extern byte cal_1a27c; /* 0x1a27c */
extern short cal_1a280; /* 0x1a280 */
extern short cal_1a282; /* 0x1a282 */
extern short cal_1a284; /* 0x1a284 */
extern short cal_1a28a; /* 0x1a28a */
extern short cal_1a28c; /* 0x1a28c */
extern short cal_1a28e; /* 0x1a28e */
extern short cal_1a290; /* 0x1a290 */
extern short cal_1a292; /* 0x1a292 */
extern short cal_1a294; /* 0x1a294 */
extern int cal_1a298; /* 0x1a298 */
extern byte cal_1a29c; /* 0x1a29c */
extern int cal_1a2a8; /* 0x1a2a8 */
extern sbyte cal_1a2ad; /* 0x1a2ad */
extern sbyte cal_1a2ae; /* 0x1a2ae */
extern byte cal_1a2af; /* 0x1a2af */
extern short cal_1a2b0; /* 0x1a2b0 */
extern short cal_1a2b2; /* 0x1a2b2 */
extern short cal_1a2b4; /* 0x1a2b4 */
extern short cal_1a2b6; /* 0x1a2b6 */
extern short cal_1a2b8; /* 0x1a2b8 */
extern short cal_1a2ba; /* 0x1a2ba */
extern short cal_1a2bc; /* 0x1a2bc */
extern short cal_1a2be; /* 0x1a2be */
extern int cal_1a2c0; /* 0x1a2c0 */
extern int cal_1a2c4; /* 0x1a2c4 */
extern short cal_1a2ca; /* 0x1a2ca */
extern short cal_1a2cc; /* 0x1a2cc */
extern ushort cal_1a2d0; /* 0x1a2d0 */
extern byte cal_1a2d2; /* 0x1a2d2 */
extern short cal_1a2d4; /* 0x1a2d4 */
extern short cal_1a2d6; /* 0x1a2d6 */
extern int cal_1a2d8; /* 0x1a2d8 */
extern int cal_1a2dc; /* 0x1a2dc */
extern int cal_1a2f0; /* 0x1a2f0 */
extern byte cal_1a2f4; /* 0x1a2f4 */
extern short cal_1a2f6; /* 0x1a2f6 */
extern short cal_1a2f8; /* 0x1a2f8 */
extern short cal_1a2fa; /* 0x1a2fa */
extern short cal_1a2fc; /* 0x1a2fc */
extern ushort cal_1a2fe; /* 0x1a2fe */
extern byte cal_1a314; /* 0x1a314 */
extern short cal_1a316; /* 0x1a316 */
extern int cal_1a318; /* 0x1a318 */
extern int cal_1a31c; /* 0x1a31c */
extern int cal_hv_voltage_gain; /* 0x1a330 [verified] 65.0 * 65536: raw count to V * 256 */
extern int cal_1a334; /* 0x1a334 */
extern int cal_hv_voltage_min_valid; /* 0x1a338 [verified] 10 V */
extern int cal_hv_voltage_offset; /* 0x1a33c [verified] 10 V */
extern undefined2 DAT_03fee050; /* 0x3fee050 */
extern undefined2 DAT_03fee058; /* 0x3fee058 */
extern byte hv_sense_rx_buffer_a[6]; /* 0x3ff4008 [verified] UARTC0 frame */
extern byte hv_sense_rx_buffer_b[6]; /* 0x3ff400e [verified] UARTC0 frame */
extern undefined2 DAT_03ff4016; /* 0x3ff4016 */
extern undefined1 DAT_03ff4018; /* 0x3ff4018 */
extern undefined1 DAT_03ff4019; /* 0x3ff4019 */
extern undefined1 DAT_03ff401a; /* 0x3ff401a */
extern undefined1 DAT_03ff401b; /* 0x3ff401b */
extern byte becm_uart_tx_frame[5]; /* 0x3ff40ac [verified] 0x80|seq, length 5, 0, mode, checksum */
extern undefined1 DAT_03ff40b1; /* 0x3ff40b1 */
extern undefined1 DAT_03ff40b2; /* 0x3ff40b2 */
extern undefined1 DAT_03ff40b3; /* 0x3ff40b3 */
extern undefined1 DAT_03ff4211; /* 0x3ff4211 */
extern undefined1 DAT_03ff4212; /* 0x3ff4212 */
extern undefined1 DAT_03ff4213; /* 0x3ff4213 */
extern undefined1 DAT_03ff4214; /* 0x3ff4214 */
extern undefined1 DAT_03ff4215; /* 0x3ff4215 */
extern undefined1 DAT_03ff4216; /* 0x3ff4216 */
extern undefined1 DAT_03ff4217; /* 0x3ff4217 */
extern undefined1 DAT_03ff4218; /* 0x3ff4218 */
extern undefined1 DAT_03ff4219; /* 0x3ff4219 */
extern undefined1 DAT_03ff421a; /* 0x3ff421a */
extern undefined1 DAT_03ff421b; /* 0x3ff421b */
extern undefined1 DAT_03ff421c; /* 0x3ff421c */
extern undefined1 DAT_03ff421d; /* 0x3ff421d */
extern undefined1 DAT_03ff421e; /* 0x3ff421e */
extern undefined1 DAT_03ff421f; /* 0x3ff421f */
extern undefined1 DAT_03ff4220; /* 0x3ff4220 */
extern undefined1 DAT_03ff4221; /* 0x3ff4221 */
extern undefined1 DAT_03ff4222; /* 0x3ff4222 */
extern undefined1 DAT_03ff4223; /* 0x3ff4223 */
extern undefined2 DAT_03ff4224; /* 0x3ff4224 */
extern undefined2 DAT_03ff4226; /* 0x3ff4226 */
extern undefined4 DAT_03ff4228; /* 0x3ff4228 */
extern undefined4 DAT_03ff422c; /* 0x3ff422c */
extern undefined1 DAT_03ff4230; /* 0x3ff4230 */
extern undefined4 DAT_03ff4238; /* 0x3ff4238 */
extern undefined4 DAT_03ff423c; /* 0x3ff423c */
extern undefined4 DAT_03ff4240; /* 0x3ff4240 */
extern undefined4 DAT_03ff4244; /* 0x3ff4244 */
extern undefined1 DAT_03ff4680; /* 0x3ff4680 */
extern undefined1 DAT_03ff4681; /* 0x3ff4681 */
extern undefined1 DAT_03ff4682; /* 0x3ff4682 */
extern undefined1 DAT_03ff4683; /* 0x3ff4683 */
extern undefined1 DAT_03ff4684; /* 0x3ff4684 */
extern undefined2 DAT_03ff476c; /* 0x3ff476c */
extern undefined1 DAT_03ff476e; /* 0x3ff476e */
extern undefined1 DAT_03ff476f; /* 0x3ff476f */
extern undefined1 DAT_03ff4770; /* 0x3ff4770 */
extern undefined2 DAT_03ff4772; /* 0x3ff4772 */
extern undefined1 DAT_03ff4775; /* 0x3ff4775 */
extern undefined1 DAT_03ff479f; /* 0x3ff479f */
extern undefined1 DAT_03ff47d4; /* 0x3ff47d4 */
extern undefined1 DAT_03ff47d5; /* 0x3ff47d5 */
extern undefined1 DAT_03ff47d6; /* 0x3ff47d6 */
extern undefined1 DAT_03ff47d7; /* 0x3ff47d7 */
extern undefined2 DAT_03ff47d8; /* 0x3ff47d8 */
extern undefined1 DAT_03ff47da; /* 0x3ff47da */
extern undefined4 DAT_03ff47dc; /* 0x3ff47dc */
extern undefined1 DAT_03ff47e0; /* 0x3ff47e0 */
extern undefined1 DAT_03ff47e8; /* 0x3ff47e8 */
extern undefined1 DAT_03ff47e9; /* 0x3ff47e9 */
extern undefined2 DAT_03ff47ea; /* 0x3ff47ea */
extern undefined2 DAT_03ff47ec; /* 0x3ff47ec */
extern undefined2 DAT_03ff47ee; /* 0x3ff47ee */
extern undefined2 DAT_03ff47f0; /* 0x3ff47f0 */
extern undefined1 DAT_03ff47f2; /* 0x3ff47f2 */
extern undefined1 DAT_03ff47f3; /* 0x3ff47f3 */
extern undefined1 DAT_03ff48e8; /* 0x3ff48e8 */
extern undefined1 DAT_03ff490c; /* 0x3ff490c */
extern byte temperature_limit_active; /* 0x3ff4941 [verified] */
extern undefined1 DAT_03ff4942; /* 0x3ff4942 */
extern undefined1 DAT_03ff4943; /* 0x3ff4943 */
extern undefined1 DAT_03ff4944; /* 0x3ff4944 */
extern undefined1 DAT_03ff4945; /* 0x3ff4945 */
extern undefined1 DAT_03ff4946; /* 0x3ff4946 */
extern undefined1 DAT_03ff4947; /* 0x3ff4947 */
extern undefined2 DAT_03ff4948; /* 0x3ff4948 */
extern undefined2 DAT_03ff494a; /* 0x3ff494a */
extern undefined2 DAT_03ff494c; /* 0x3ff494c */
extern undefined2 DAT_03ff494e; /* 0x3ff494e */
extern undefined2 DAT_03ff4950; /* 0x3ff4950 */
extern undefined2 DAT_03ff4952; /* 0x3ff4952 */
extern undefined2 DAT_03ff4954; /* 0x3ff4954 */
extern undefined2 DAT_03ff4956; /* 0x3ff4956 */
extern undefined2 DAT_03ff4958; /* 0x3ff4958 */
extern undefined1 DAT_03ff4961; /* 0x3ff4961 */
extern undefined1 DAT_03ff4977; /* 0x3ff4977 */
extern short hv_side_temperature; /* 0x3ff4978 [verified] 0.1 C, probably the inverter */
extern byte hv_voltage_status; /* 0x3ff497a [verified] 1 = valid */
extern short hv_voltage_limits; /* 0x3ff497c [verified] 0.05 V, input of the power maps */
extern undefined1 DAT_03ff497e; /* 0x3ff497e */
extern undefined1 DAT_03ff497f; /* 0x3ff497f */
extern undefined1 DAT_03ff4980; /* 0x3ff4980 */
extern undefined1 DAT_03ff4981; /* 0x3ff4981 */
extern undefined2 DAT_03ff4982; /* 0x3ff4982 */
extern undefined1 DAT_03ff4984; /* 0x3ff4984 */
extern undefined2 DAT_03ff4986; /* 0x3ff4986 */
extern undefined1 DAT_03ff4988; /* 0x3ff4988 */
extern byte motor_rpm_status; /* 0x3ff4989 [verified] 1 = valid */
extern short motor_rpm_limits; /* 0x3ff498a [verified] rpm, input of the power maps */
extern undefined1 DAT_03ff498c; /* 0x3ff498c */
extern undefined2 DAT_03ff498e; /* 0x3ff498e */
extern undefined2 DAT_03ff4990; /* 0x3ff4990 */
extern undefined2 DAT_03ff4992; /* 0x3ff4992 */
extern undefined2 DAT_03ff4994; /* 0x3ff4994 */
extern undefined2 DAT_03ff4996; /* 0x3ff4996 */
extern undefined2 DAT_03ff4998; /* 0x3ff4998 */
extern undefined2 DAT_03ff499a; /* 0x3ff499a */
extern undefined2 DAT_03ff499c; /* 0x3ff499c */
extern undefined2 DAT_03ff499e; /* 0x3ff499e */
extern undefined2 DAT_03ff49a0; /* 0x3ff49a0 */
extern undefined1 DAT_03ff49a2; /* 0x3ff49a2 */
extern short thermal_limit_max_ramped; /* 0x3ff49a4 [verified] 0.01 Nm */
extern short thermal_limit_min_ramped; /* 0x3ff49a6 [verified] 0.01 Nm */
extern short thermal_limit_max_target; /* 0x3ff49a8 [verified] 0.01 Nm */
extern short thermal_limit_min_target; /* 0x3ff49aa [verified] 0.01 Nm */
extern undefined1 DAT_03ff49ac; /* 0x3ff49ac */
extern undefined2 DAT_03ff49ae; /* 0x3ff49ae */
extern undefined1 DAT_03ff49b0; /* 0x3ff49b0 */
extern short temperature_limit_max_target; /* 0x3ff49b2 [verified] 0.01 Nm */
extern short temperature_limit_min_target; /* 0x3ff49b4 [verified] 0.01 Nm */
extern short temperature_limit_max; /* 0x3ff49b6 [verified] 0.01 Nm */
extern short temperature_limit_min; /* 0x3ff49b8 [verified] 0.01 Nm */
extern short hv_side_temperature_filtered; /* 0x3ff49ba [verified] 0.1 C */
extern short assist_power_limit; /* 0x3ff49bc [verified] W */
extern short regen_power_limit; /* 0x3ff49be [verified] W, negative */
extern short assist_torque_from_map; /* 0x3ff49c0 [verified] 0.01 Nm */
extern short regen_torque_from_map; /* 0x3ff49c2 [verified] 0.01 Nm */
extern short angle_limit_max_map_inf; /* 0x3ff49c4 [inferred] */
extern short angle_limit_min_map_inf; /* 0x3ff49c6 [inferred] */
extern short thermal_limit_max; /* 0x3ff49c8 [verified] 0.01 Nm */
extern short thermal_limit_min; /* 0x3ff49ca [verified] 0.01 Nm */
extern undefined1 DAT_03ff49cc; /* 0x3ff49cc */
extern undefined1 DAT_03ff49cd; /* 0x3ff49cd */
extern undefined1 DAT_03ff49ce; /* 0x3ff49ce */
extern undefined4 DAT_03ff49d0; /* 0x3ff49d0 */
extern undefined4 DAT_03ff49dc; /* 0x3ff49dc */
extern undefined4 DAT_03ff4a1c; /* 0x3ff4a1c */
extern undefined4 DAT_03ff4a5c; /* 0x3ff4a5c */
extern undefined4 DAT_03ff4a9c; /* 0x3ff4a9c */
extern undefined4 DAT_03ff4adc; /* 0x3ff4adc */
extern undefined4 DAT_03ff4b1c; /* 0x3ff4b1c */
extern undefined1 DAT_03ff4b5c; /* 0x3ff4b5c */
extern undefined1 DAT_03ff4b5d; /* 0x3ff4b5d */
extern undefined1 DAT_03ff4b5e; /* 0x3ff4b5e */
extern undefined2 DAT_03ff4b60; /* 0x3ff4b60 */
extern undefined4 DAT_03ff4b64; /* 0x3ff4b64 */
extern undefined4 DAT_03ff4b68; /* 0x3ff4b68 */
extern undefined1 DAT_03ff4b6c; /* 0x3ff4b6c */
extern undefined1 DAT_03ff4b6d; /* 0x3ff4b6d */
extern undefined4 DAT_03ff4b70; /* 0x3ff4b70 */
extern undefined1 DAT_03ff4b74; /* 0x3ff4b74 */
extern undefined1 DAT_03ff4b75; /* 0x3ff4b75 */
extern undefined1 DAT_03ff4b76; /* 0x3ff4b76 */
extern undefined2 DAT_03ff4b78; /* 0x3ff4b78 */
extern undefined2 DAT_03ff4b7a; /* 0x3ff4b7a */
extern int torque_limit_max_q8; /* 0x3ff4b7c [verified] Nm * 256, before derating */
extern int torque_limit_min_q8; /* 0x3ff4b80 [verified] Nm * 256, before derating */
extern undefined1 DAT_03ff4b85; /* 0x3ff4b85 */
extern undefined1 DAT_03ff4b87; /* 0x3ff4b87 */
extern undefined1 DAT_03ff4b88; /* 0x3ff4b88 */
extern undefined1 DAT_03ff4b8d; /* 0x3ff4b8d */
extern undefined1 DAT_03ff4b8e; /* 0x3ff4b8e */
extern short motor_rpm; /* 0x3ff4b96 [verified] rpm */
extern short hv_voltage_005v; /* 0x3ff4b9a [verified] 0.05 V */
extern undefined1 DAT_03ff4ba0; /* 0x3ff4ba0 */
extern undefined1 DAT_03ff4ba1; /* 0x3ff4ba1 */
extern undefined1 DAT_03ff4ba2; /* 0x3ff4ba2 */
extern undefined1 DAT_03ff4ba3; /* 0x3ff4ba3 */
extern undefined1 DAT_03ff4ba4; /* 0x3ff4ba4 */
extern undefined1 DAT_03ff4ba5; /* 0x3ff4ba5 */
extern undefined1 DAT_03ff4ba6; /* 0x3ff4ba6 */
extern undefined1 DAT_03ff4ba7; /* 0x3ff4ba7 */
extern undefined1 DAT_03ff4ba8; /* 0x3ff4ba8 */
extern undefined1 DAT_03ff4ba9; /* 0x3ff4ba9 */
extern undefined1 DAT_03ff4baa; /* 0x3ff4baa */
extern undefined2 DAT_03ff4bac; /* 0x3ff4bac */
extern undefined1 DAT_03ff4bae; /* 0x3ff4bae */
extern undefined1 DAT_03ff4baf; /* 0x3ff4baf */
extern undefined1 DAT_03ff4bb0; /* 0x3ff4bb0 */
extern undefined1 DAT_03ff4bb1; /* 0x3ff4bb1 */
extern undefined1 DAT_03ff4bb2; /* 0x3ff4bb2 */
extern undefined4 DAT_03ff4c30; /* 0x3ff4c30 */
extern undefined1 DAT_03ff4c34; /* 0x3ff4c34 */
extern undefined1 DAT_03ff4c35; /* 0x3ff4c35 */
extern undefined1 DAT_03ff4c36; /* 0x3ff4c36 */
extern undefined1 DAT_03ff4c37; /* 0x3ff4c37 */
extern undefined1 DAT_03ff4c38; /* 0x3ff4c38 */
extern undefined1 DAT_03ff4c39; /* 0x3ff4c39 */
extern undefined1 DAT_03ff4c3a; /* 0x3ff4c3a */
extern undefined1 DAT_03ff4c3b; /* 0x3ff4c3b */
extern undefined1 DAT_03ff4c3c; /* 0x3ff4c3c */
extern undefined2 DAT_03ff4c3e; /* 0x3ff4c3e */
extern undefined2 DAT_03ff4c40; /* 0x3ff4c40 */
extern undefined2 DAT_03ff4c42; /* 0x3ff4c42 */
extern undefined2 DAT_03ff4c44; /* 0x3ff4c44 */
extern undefined2 DAT_03ff4c46; /* 0x3ff4c46 */
extern undefined2 DAT_03ff4c48; /* 0x3ff4c48 */
extern undefined2 DAT_03ff4c4a; /* 0x3ff4c4a */
extern undefined2 DAT_03ff4c4c; /* 0x3ff4c4c */
extern undefined2 DAT_03ff4c4e; /* 0x3ff4c4e */
extern undefined2 DAT_03ff4c50; /* 0x3ff4c50 */
extern undefined2 DAT_03ff4c52; /* 0x3ff4c52 */
extern undefined2 DAT_03ff4c54; /* 0x3ff4c54 */
extern undefined4 DAT_03ff4c58; /* 0x3ff4c58 */
extern undefined4 DAT_03ff4c5c; /* 0x3ff4c5c */
extern undefined4 DAT_03ff4c60; /* 0x3ff4c60 */
extern undefined1 DAT_03ff4c64; /* 0x3ff4c64 */
extern undefined1 DAT_03ff4c65; /* 0x3ff4c65 */
extern undefined1 DAT_03ff4c66; /* 0x3ff4c66 */
extern undefined1 DAT_03ff4c67; /* 0x3ff4c67 */
extern undefined1 DAT_03ff4c68; /* 0x3ff4c68 */
extern undefined4 DAT_03ff4c6c; /* 0x3ff4c6c */
extern undefined4 DAT_03ff4c70; /* 0x3ff4c70 */
extern undefined4 DAT_03ff4c74; /* 0x3ff4c74 */
extern undefined1 DAT_03ff4c78; /* 0x3ff4c78 */
extern undefined1 DAT_03ff4c79; /* 0x3ff4c79 */
extern undefined1 DAT_03ff4c7a; /* 0x3ff4c7a */
extern undefined2 DAT_03ff4c7c; /* 0x3ff4c7c */
extern undefined2 DAT_03ff4c7e; /* 0x3ff4c7e */
extern undefined1 DAT_03ff4c83; /* 0x3ff4c83 */
extern undefined1 DAT_03ff4c86; /* 0x3ff4c86 */
extern undefined1 DAT_03ff4c87; /* 0x3ff4c87 */
extern undefined4 DAT_03ff4c88; /* 0x3ff4c88 */
extern undefined4 DAT_03ff4c8c; /* 0x3ff4c8c */
extern undefined4 DAT_03ff4c90; /* 0x3ff4c90 */
extern undefined4 DAT_03ff4c94; /* 0x3ff4c94 */
extern undefined4 DAT_03ff4c98; /* 0x3ff4c98 */
extern undefined4 DAT_03ff4c9c; /* 0x3ff4c9c */
extern undefined4 DAT_03ff4ca0; /* 0x3ff4ca0 */
extern undefined4 DAT_03ff4ca4; /* 0x3ff4ca4 */
extern undefined4 DAT_03ff4ca8; /* 0x3ff4ca8 */
extern undefined4 DAT_03ff4cac; /* 0x3ff4cac */
extern undefined1 DAT_03ff4cb0; /* 0x3ff4cb0 */
extern undefined1 DAT_03ff4cb1; /* 0x3ff4cb1 */
extern undefined1 DAT_03ff4cb2; /* 0x3ff4cb2 */
extern undefined1 DAT_03ff4cb3; /* 0x3ff4cb3 */
extern undefined1 DAT_03ff4cb4; /* 0x3ff4cb4 */
extern undefined1 DAT_03ff4cb5; /* 0x3ff4cb5 */
extern undefined1 DAT_03ff4cb6; /* 0x3ff4cb6 */
extern undefined1 DAT_03ff4cb7; /* 0x3ff4cb7 */
extern undefined1 DAT_03ff4cb8; /* 0x3ff4cb8 */
extern undefined1 DAT_03ff4cb9; /* 0x3ff4cb9 */
extern undefined1 DAT_03ff4cba; /* 0x3ff4cba */
extern undefined1 DAT_03ff4cbb; /* 0x3ff4cbb */
extern undefined1 DAT_03ff4cbc; /* 0x3ff4cbc */
extern undefined1 DAT_03ff4cbd; /* 0x3ff4cbd */
extern undefined1 DAT_03ff4cbe; /* 0x3ff4cbe */
extern undefined1 DAT_03ff4cbf; /* 0x3ff4cbf */
extern undefined1 DAT_03ff4cc0; /* 0x3ff4cc0 */
extern undefined1 DAT_03ff4cc1; /* 0x3ff4cc1 */
extern undefined2 DAT_03ff4cc2; /* 0x3ff4cc2 */
extern undefined2 DAT_03ff4cc4; /* 0x3ff4cc4 */
extern undefined2 DAT_03ff4cc6; /* 0x3ff4cc6 */
extern undefined2 DAT_03ff4cc8; /* 0x3ff4cc8 */
extern undefined4 DAT_03ff4ccc; /* 0x3ff4ccc */
extern undefined4 DAT_03ff4cd0; /* 0x3ff4cd0 */
extern int torque_command_q8; /* 0x3ff4cd4 [verified] Nm * 256, from 0x115 */
extern undefined4 DAT_03ff4cd8; /* 0x3ff4cd8 */
extern undefined1 DAT_03ff4cdc; /* 0x3ff4cdc */
extern undefined1 DAT_03ff4cdd; /* 0x3ff4cdd */
extern undefined1 DAT_03ff4cde; /* 0x3ff4cde */
extern undefined1 DAT_03ff4cdf; /* 0x3ff4cdf */
extern undefined1 DAT_03ff4ce9; /* 0x3ff4ce9 */
extern undefined1 DAT_03ff4cef; /* 0x3ff4cef */
extern undefined1 DAT_03ff4cf0; /* 0x3ff4cf0 */
extern undefined1 DAT_03ff4cf1; /* 0x3ff4cf1 */
extern undefined1 DAT_03ff4cf2; /* 0x3ff4cf2 */
extern undefined1 DAT_03ff4cf3; /* 0x3ff4cf3 */
extern undefined1 DAT_03ff4cf4; /* 0x3ff4cf4 */
extern undefined1 DAT_03ff4cf6; /* 0x3ff4cf6 */
extern undefined1 DAT_03ff4cf7; /* 0x3ff4cf7 */
extern undefined1 DAT_03ff4cf9; /* 0x3ff4cf9 */
extern undefined1 DAT_03ff4d14; /* 0x3ff4d14 */
extern undefined1 DAT_03ff4d15; /* 0x3ff4d15 */
extern undefined1 DAT_03ff4d16; /* 0x3ff4d16 */
extern undefined1 DAT_03ff4d17; /* 0x3ff4d17 */
extern undefined1 DAT_03ff4d1a; /* 0x3ff4d1a */
extern undefined1 DAT_03ff4d1c; /* 0x3ff4d1c */
extern undefined1 DAT_03ff4d1e; /* 0x3ff4d1e */
extern undefined1 DAT_03ff4d20; /* 0x3ff4d20 */
extern undefined1 DAT_03ff4d22; /* 0x3ff4d22 */
extern undefined1 DAT_03ff4d24; /* 0x3ff4d24 */
extern undefined1 DAT_03ff4d48; /* 0x3ff4d48 */
extern undefined1 DAT_03ff4d4a; /* 0x3ff4d4a */
extern undefined1 DAT_03ff4d60; /* 0x3ff4d60 */
extern undefined1 DAT_03ff4d62; /* 0x3ff4d62 */
extern undefined1 DAT_03ff4d64; /* 0x3ff4d64 */
extern undefined1 DAT_03ff4d66; /* 0x3ff4d66 */
extern undefined1 DAT_03ff4d68; /* 0x3ff4d68 */
extern undefined1 DAT_03ff4d6a; /* 0x3ff4d6a */
extern undefined1 DAT_03ff4d6c; /* 0x3ff4d6c */
extern undefined1 DAT_03ff4d6e; /* 0x3ff4d6e */
extern undefined1 DAT_03ff4d70; /* 0x3ff4d70 */
extern undefined1 DAT_03ff4d72; /* 0x3ff4d72 */
extern undefined1 DAT_03ff4d74; /* 0x3ff4d74 */
extern undefined1 DAT_03ff4d76; /* 0x3ff4d76 */
extern undefined1 DAT_03ff4d7c; /* 0x3ff4d7c */
extern undefined1 DAT_03ff4d7e; /* 0x3ff4d7e */
extern undefined1 DAT_03ff4d80; /* 0x3ff4d80 */
extern undefined1 DAT_03ff4d82; /* 0x3ff4d82 */
extern undefined2 DAT_03ff4dda; /* 0x3ff4dda */
extern undefined2 DAT_03ff4ddc; /* 0x3ff4ddc */
extern undefined1 DAT_03ff4df0; /* 0x3ff4df0 */
extern undefined2 DAT_03ff4dfc; /* 0x3ff4dfc */
extern undefined2 DAT_03ff4dfe; /* 0x3ff4dfe */
extern undefined1 DAT_03ff4e00; /* 0x3ff4e00 */
extern undefined2 DAT_03ff4e02; /* 0x3ff4e02 */
extern undefined2 DAT_03ff4e04; /* 0x3ff4e04 */
extern undefined2 DAT_03ff4e06; /* 0x3ff4e06 */
extern undefined2 DAT_03ff4e0a; /* 0x3ff4e0a */
extern undefined2 DAT_03ff4e0c; /* 0x3ff4e0c */
extern undefined1 DAT_03ff4e61; /* 0x3ff4e61 */
extern undefined1 DAT_03ff4e62; /* 0x3ff4e62 */
extern undefined1 DAT_03ff4e63; /* 0x3ff4e63 */
extern undefined1 DAT_03ff4e6c; /* 0x3ff4e6c */
extern undefined1 DAT_03ff4e72; /* 0x3ff4e72 */
extern undefined1 DAT_03ff4e73; /* 0x3ff4e73 */
extern undefined1 DAT_03ff4e74; /* 0x3ff4e74 */
extern undefined1 DAT_03ff4e75; /* 0x3ff4e75 */
extern undefined1 DAT_03ff4e76; /* 0x3ff4e76 */
extern undefined1 DAT_03ff4e77; /* 0x3ff4e77 */
extern undefined1 DAT_03ff4e79; /* 0x3ff4e79 */
extern undefined1 DAT_03ff4e7a; /* 0x3ff4e7a */
extern undefined1 DAT_03ff4e7c; /* 0x3ff4e7c */
extern undefined1 DAT_03ff4e97; /* 0x3ff4e97 */
extern undefined1 DAT_03ff4e98; /* 0x3ff4e98 */
extern undefined1 DAT_03ff4e9a; /* 0x3ff4e9a */
extern undefined1 DAT_03ff4e9c; /* 0x3ff4e9c */
extern undefined1 DAT_03ff4e9e; /* 0x3ff4e9e */
extern undefined1 DAT_03ff4e9f; /* 0x3ff4e9f */
extern undefined1 DAT_03ff4ea0; /* 0x3ff4ea0 */
extern undefined1 DAT_03ff4ea1; /* 0x3ff4ea1 */
extern undefined1 DAT_03ff4ea2; /* 0x3ff4ea2 */
extern undefined1 DAT_03ff4ea3; /* 0x3ff4ea3 */
extern undefined1 DAT_03ff4ea4; /* 0x3ff4ea4 */
extern undefined1 DAT_03ff4eac; /* 0x3ff4eac */
extern undefined4 DAT_03ff4eb0; /* 0x3ff4eb0 */
extern undefined4 DAT_03ff4eb4; /* 0x3ff4eb4 */
extern undefined4 DAT_03ff4eb8; /* 0x3ff4eb8 */
extern undefined4 DAT_03ff4ebc; /* 0x3ff4ebc */
extern undefined4 DAT_03ff4ec4; /* 0x3ff4ec4 */
extern undefined4 DAT_03ff4ed0; /* 0x3ff4ed0 */
extern undefined4 DAT_03ff4ed4; /* 0x3ff4ed4 */
extern undefined1 DAT_03ff4f24; /* 0x3ff4f24 */
extern undefined1 DAT_03ff4f25; /* 0x3ff4f25 */
extern undefined2 DAT_03ff4f26; /* 0x3ff4f26 */
extern undefined2 DAT_03ff4f28; /* 0x3ff4f28 */
extern undefined2 DAT_03ff4f2a; /* 0x3ff4f2a */
extern undefined2 DAT_03ff4f2c; /* 0x3ff4f2c */
extern undefined4 DAT_03ff4f30; /* 0x3ff4f30 */
extern undefined4 DAT_03ff4f34; /* 0x3ff4f34 */
extern undefined4 DAT_03ff4f38; /* 0x3ff4f38 */
extern undefined4 DAT_03ff4f3c; /* 0x3ff4f3c */
extern undefined4 DAT_03ff4f40; /* 0x3ff4f40 */
extern undefined4 DAT_03ff4f44; /* 0x3ff4f44 */
extern undefined4 DAT_03ff4f48; /* 0x3ff4f48 */
extern undefined4 DAT_03ff4f4c; /* 0x3ff4f4c */
extern undefined4 DAT_03ff4f50; /* 0x3ff4f50 */
extern undefined4 DAT_03ff4f54; /* 0x3ff4f54 */
extern undefined4 DAT_03ff4f58; /* 0x3ff4f58 */
extern undefined4 DAT_03ff4f5c; /* 0x3ff4f5c */
extern undefined2 DAT_03ff4f60; /* 0x3ff4f60 */
extern undefined2 DAT_03ff4f62; /* 0x3ff4f62 */
extern undefined2 DAT_03ff4f64; /* 0x3ff4f64 */
extern undefined2 DAT_03ff4f66; /* 0x3ff4f66 */
extern undefined4 DAT_03ff4f68; /* 0x3ff4f68 */
extern undefined4 DAT_03ff4f6c; /* 0x3ff4f6c */
extern undefined4 DAT_03ff4f70; /* 0x3ff4f70 */
extern undefined4 DAT_03ff4f74; /* 0x3ff4f74 */
extern undefined4 DAT_03ff4f78; /* 0x3ff4f78 */
extern undefined4 DAT_03ff4f7c; /* 0x3ff4f7c */
extern undefined4 DAT_03ff4f80; /* 0x3ff4f80 */
extern undefined4 DAT_03ff4f84; /* 0x3ff4f84 */
extern undefined4 DAT_03ff4f88; /* 0x3ff4f88 */
extern undefined4 DAT_03ff4f8c; /* 0x3ff4f8c */
extern undefined4 DAT_03ff4f90; /* 0x3ff4f90 */
extern undefined4 DAT_03ff4f94; /* 0x3ff4f94 */
extern undefined4 DAT_03ff4f98; /* 0x3ff4f98 */
extern undefined4 DAT_03ff4f9c; /* 0x3ff4f9c */
extern undefined4 DAT_03ff4fa0; /* 0x3ff4fa0 */
extern undefined4 DAT_03ff4fa4; /* 0x3ff4fa4 */
extern undefined4 DAT_03ff4fa8; /* 0x3ff4fa8 */
extern undefined4 DAT_03ff4fac; /* 0x3ff4fac */
extern undefined4 DAT_03ff4fb0; /* 0x3ff4fb0 */
extern undefined2 DAT_03ff4fc4; /* 0x3ff4fc4 */
extern undefined4 DAT_03ff4fc8; /* 0x3ff4fc8 */
extern undefined4 DAT_03ff4fcc; /* 0x3ff4fcc */
extern undefined4 DAT_03ff4fd0; /* 0x3ff4fd0 */
extern undefined4 DAT_03ff4fd4; /* 0x3ff4fd4 */
extern undefined4 DAT_03ff4fd8; /* 0x3ff4fd8 */
extern undefined4 DAT_03ff4fdc; /* 0x3ff4fdc */
extern undefined4 DAT_03ff4fe0; /* 0x3ff4fe0 */
extern undefined4 DAT_03ff4fec; /* 0x3ff4fec */
extern undefined4 DAT_03ff4ff0; /* 0x3ff4ff0 */
extern undefined4 DAT_03ff4ff4; /* 0x3ff4ff4 */
extern undefined4 DAT_03ff4ff8; /* 0x3ff4ff8 */
extern undefined4 DAT_03ff4ffc; /* 0x3ff4ffc */
extern undefined4 DAT_03ff5000; /* 0x3ff5000 */
extern undefined4 DAT_03ff5004; /* 0x3ff5004 */
extern undefined4 DAT_03ff5014; /* 0x3ff5014 */
extern undefined4 DAT_03ff5018; /* 0x3ff5018 */
extern undefined4 DAT_03ff501c; /* 0x3ff501c */
extern undefined4 DAT_03ff5020; /* 0x3ff5020 */
extern byte gain_ramp_state; /* 0x3ff5034 [verified] 2 = falling, 3 = rising */
extern undefined2 DAT_03ff5036; /* 0x3ff5036 */
extern undefined2 DAT_03ff5038; /* 0x3ff5038 */
extern undefined4 DAT_03ff503c; /* 0x3ff503c */
extern undefined4 DAT_03ff5040; /* 0x3ff5040 */
extern undefined4 DAT_03ff5044; /* 0x3ff5044 */
extern undefined4 DAT_03ff5048; /* 0x3ff5048 */
extern undefined4 DAT_03ff504c; /* 0x3ff504c */
extern undefined4 DAT_03ff5050; /* 0x3ff5050 */
extern undefined4 DAT_03ff5064; /* 0x3ff5064 */
extern undefined4 DAT_03ff5068; /* 0x3ff5068 */
extern int torque_max_final_q8; /* 0x3ff506c [verified] Nm * 256, sent as 0x141 bytes 0-1 */
extern int torque_min_final_q8; /* 0x3ff5070 [verified] Nm * 256, sent as 0x141 bytes 2-3 */
extern short derating_gain; /* 0x3ff5074 [verified] ramp * overspeed * undervoltage, 0x4000 = 1.0 */
extern short gain_ramp; /* 0x3ff5076 [verified] 0x4000 = 1.0 */
extern int undervoltage_factor; /* 0x3ff5078 [verified] */
extern int overspeed_factor; /* 0x3ff507c [verified] 0x10000 = 1.0 */
extern byte drive_mode_request_inf; /* 0x3ff5080 [inferred] 0 or 0x12 forces torque to 0 */
extern undefined2 DAT_03ff5082; /* 0x3ff5082 */
extern undefined4 DAT_03ff5084; /* 0x3ff5084 */
extern int torque_request_q8; /* 0x3ff5088 [verified] Nm * 256 */
extern undefined4 DAT_03ff508c; /* 0x3ff508c */
extern undefined4 DAT_03ff5090; /* 0x3ff5090 */
extern undefined4 DAT_03ff5094; /* 0x3ff5094 */
extern int torque_actual_q8; /* 0x3ff5098 [verified] Nm * 256: filtered request, sent as 0x141 bytes 4-5. This is a model value, not a measurement */
extern int torque_actual_copy_q8; /* 0x3ff509c [verified] Nm * 256 */
extern int torque_actual_filter_state[2]; /* 0x3ff50a0 [verified] */
extern undefined1 DAT_03ff50a8; /* 0x3ff50a8 */
extern undefined1 DAT_03ff50a9; /* 0x3ff50a9 */
extern undefined4 DAT_03ff50ac; /* 0x3ff50ac */
extern undefined4 DAT_03ff50b0; /* 0x3ff50b0 */
extern undefined4 DAT_03ff50b4; /* 0x3ff50b4 */
extern undefined4 DAT_03ff50b8; /* 0x3ff50b8 */
extern undefined4 DAT_03ff50d0; /* 0x3ff50d0 */
extern undefined4 DAT_03ff50dc; /* 0x3ff50dc */
extern undefined4 DAT_03ff50e0; /* 0x3ff50e0 */
extern undefined1 DAT_03ff50ec; /* 0x3ff50ec */
extern undefined2 DAT_03ff50ee; /* 0x3ff50ee */
extern undefined4 DAT_03ff50f0; /* 0x3ff50f0 */
extern undefined4 DAT_03ff50fc; /* 0x3ff50fc */
extern undefined4 DAT_03ff5100; /* 0x3ff5100 */
extern undefined4 DAT_03ff5104; /* 0x3ff5104 */
extern undefined4 DAT_03ff5108; /* 0x3ff5108 */
extern undefined4 DAT_03ff510c; /* 0x3ff510c */
extern undefined4 DAT_03ff5110; /* 0x3ff5110 */
extern undefined2 DAT_03ff5114; /* 0x3ff5114 */
extern undefined2 DAT_03ff5116; /* 0x3ff5116 */
extern int motor_speed_q8; /* 0x3ff5118 [verified] rpm * 256 */
extern undefined4 DAT_03ff5120; /* 0x3ff5120 */
extern undefined4 DAT_03ff5124; /* 0x3ff5124 */
extern byte control_method; /* 0x3ff5140 [verified] 0x21 = Id/Iq tables; 0x23 and 0x24 = other current control */
extern undefined2 DAT_03ff5142; /* 0x3ff5142 */
extern undefined4 DAT_03ff5144; /* 0x3ff5144 */
extern undefined4 DAT_03ff5148; /* 0x3ff5148 */
extern undefined4 DAT_03ff514c; /* 0x3ff514c */
extern undefined1 DAT_03ff5150; /* 0x3ff5150 */
extern undefined1 DAT_03ff5151; /* 0x3ff5151 */
extern undefined2 DAT_03ff5152; /* 0x3ff5152 */
extern undefined4 DAT_03ff5154; /* 0x3ff5154 */
extern undefined4 DAT_03ff5158; /* 0x3ff5158 */
extern undefined4 DAT_03ff515c; /* 0x3ff515c */
extern undefined4 DAT_03ff5160; /* 0x3ff5160 */
extern undefined4 DAT_03ff5164; /* 0x3ff5164 */
extern undefined4 DAT_03ff5168; /* 0x3ff5168 */
extern undefined4 DAT_03ff516c; /* 0x3ff516c */
extern undefined1 DAT_03ff5170; /* 0x3ff5170 */
extern undefined1 DAT_03ff5171; /* 0x3ff5171 */
extern undefined1 DAT_03ff5172; /* 0x3ff5172 */
extern byte rx_115_status; /* 0x3ff5173 [verified] */
extern byte rx_179_status; /* 0x3ff5174 [verified] */
extern byte rx_17D_status; /* 0x3ff5175 [verified] */
extern byte rx_318_status; /* 0x3ff5176 [verified] */
extern undefined1 DAT_03ff5177; /* 0x3ff5177 */
extern undefined1 DAT_03ff5178; /* 0x3ff5178 */
extern undefined1 DAT_03ff5179; /* 0x3ff5179 */
extern undefined1 DAT_03ff51a2; /* 0x3ff51a2 */
extern undefined1 DAT_03ff51aa; /* 0x3ff51aa */
extern undefined1 DAT_03ff51ab; /* 0x3ff51ab */
extern undefined1 DAT_03ff51ac; /* 0x3ff51ac */
extern undefined1 DAT_03ff51e5; /* 0x3ff51e5 */
extern undefined1 DAT_03ff51ec; /* 0x3ff51ec */
extern undefined1 DAT_03ff51f3; /* 0x3ff51f3 */
extern undefined1 DAT_03ff51f4; /* 0x3ff51f4 */
extern undefined1 DAT_03ff51f5; /* 0x3ff51f5 */
extern undefined1 DAT_03ff51f6; /* 0x3ff51f6 */
extern undefined1 DAT_03ff51f7; /* 0x3ff51f7 */
extern undefined1 DAT_03ff51f8; /* 0x3ff51f8 */
extern undefined1 DAT_03ff51f9; /* 0x3ff51f9 */
extern undefined1 DAT_03ff51fa; /* 0x3ff51fa */
extern undefined1 DAT_03ff5210; /* 0x3ff5210 */
extern undefined1 DAT_03ff5211; /* 0x3ff5211 */
extern undefined1 DAT_03ff5212; /* 0x3ff5212 */
extern undefined1 DAT_03ff5213; /* 0x3ff5213 */
extern undefined1 DAT_03ff5214; /* 0x3ff5214 */
extern undefined1 DAT_03ff5215; /* 0x3ff5215 */
extern undefined1 DAT_03ff5216; /* 0x3ff5216 */
extern undefined1 DAT_03ff5217; /* 0x3ff5217 */
extern undefined1 DAT_03ff5218; /* 0x3ff5218 */
extern undefined1 DAT_03ff5219; /* 0x3ff5219 */
extern undefined1 DAT_03ff521a; /* 0x3ff521a */
extern undefined1 DAT_03ff521b; /* 0x3ff521b */
extern undefined1 DAT_03ff521c; /* 0x3ff521c */
extern undefined1 DAT_03ff521d; /* 0x3ff521d */
extern undefined1 DAT_03ff521e; /* 0x3ff521e */
extern undefined1 DAT_03ff521f; /* 0x3ff521f */
extern undefined1 DAT_03ff5220; /* 0x3ff5220 */
extern undefined1 DAT_03ff5221; /* 0x3ff5221 */
extern undefined1 DAT_03ff5222; /* 0x3ff5222 */
extern byte rx_115_mode; /* 0x3ff5223 [verified] 0x115 byte 0 */
extern byte rx_115_mode_used; /* 0x3ff5224 [verified] */
extern undefined1 DAT_03ff5225; /* 0x3ff5225 */
extern short rx_115_torque_request; /* 0x3ff5226 [verified] 0.01 Nm (0x115 bytes 1-2 are 0.02 Nm) */
extern undefined1 DAT_03ff5228; /* 0x3ff5228 */
extern ushort vehicle_speed_inf; /* 0x3ff522a [inferred] 0x158 bytes 0-1 / 100 */
extern undefined2 DAT_03ff522c; /* 0x3ff522c */
extern undefined2 DAT_03ff522e; /* 0x3ff522e */
extern undefined1 DAT_03ff5230; /* 0x3ff5230 */
extern undefined1 DAT_03ff5231; /* 0x3ff5231 */
extern undefined1 DAT_03ff5232; /* 0x3ff5232 */
extern undefined1 DAT_03ff5233; /* 0x3ff5233 */
extern undefined1 DAT_03ff5234; /* 0x3ff5234 */
extern undefined1 DAT_03ff5235; /* 0x3ff5235 */
extern undefined1 DAT_03ff5236; /* 0x3ff5236 */
extern undefined1 DAT_03ff5237; /* 0x3ff5237 */
extern undefined1 DAT_03ff5238; /* 0x3ff5238 */
extern undefined1 DAT_03ff5239; /* 0x3ff5239 */
extern undefined1 DAT_03ff523a; /* 0x3ff523a */
extern undefined1 DAT_03ff523b; /* 0x3ff523b */
extern undefined1 DAT_03ff523c; /* 0x3ff523c */
extern undefined2 DAT_03ff523e; /* 0x3ff523e */
extern undefined2 DAT_03ff5240; /* 0x3ff5240 */
extern undefined2 DAT_03ff5242; /* 0x3ff5242 */
extern undefined1 DAT_03ff5244; /* 0x3ff5244 */
extern undefined1 DAT_03ff5245; /* 0x3ff5245 */
extern undefined1 DAT_03ff5246; /* 0x3ff5246 */
extern undefined1 DAT_03ff5247; /* 0x3ff5247 */
extern undefined1 DAT_03ff5248; /* 0x3ff5248 */
extern undefined1 DAT_03ff5249; /* 0x3ff5249 */
extern undefined1 DAT_03ff524a; /* 0x3ff524a */
extern undefined1 DAT_03ff524b; /* 0x3ff524b */
extern undefined1 DAT_03ff524c; /* 0x3ff524c */
extern short tx_111_hv_voltage; /* 0x3ff524e [verified] 0.05 V, sent x5 as 0.01 V */
extern ushort tx_111_motor_rpm; /* 0x3ff5250 [verified] rpm */
extern undefined1 DAT_03ff5252; /* 0x3ff5252 */
extern undefined1 DAT_03ff5253; /* 0x3ff5253 */
extern short tx_141_torque_max; /* 0x3ff5254 [verified] 0.01 Nm, sent /2 */
extern short tx_141_torque_min; /* 0x3ff5256 [verified] 0.01 Nm, sent /2 */
extern short tx_141_torque_actual; /* 0x3ff5258 [verified] 0.01 Nm, sent /2 */
extern undefined1 DAT_03ff525a; /* 0x3ff525a */
extern undefined1 DAT_03ff525b; /* 0x3ff525b */
extern undefined1 DAT_03ff525c; /* 0x3ff525c */
extern undefined2 DAT_03ff525e; /* 0x3ff525e */
extern undefined2 DAT_03ff5260; /* 0x3ff5260 */
extern byte becm_tunnel_tx_payload[40]; /* 0x3ff5262 [verified] 0x111 at 0, 0x141 at 8, 0x19C at 16, 0x143 at 24 */
extern undefined1 DAT_03ff528a; /* 0x3ff528a */
extern undefined1 DAT_03ff528b; /* 0x3ff528b */
extern undefined1 DAT_03ff5292; /* 0x3ff5292 */
extern undefined1 DAT_03ff5293; /* 0x3ff5293 */
extern undefined1 DAT_03ff5294; /* 0x3ff5294 */
extern undefined1 DAT_03ff5295; /* 0x3ff5295 */
extern undefined1 DAT_03ff5296; /* 0x3ff5296 */
extern undefined1 DAT_03ff5297; /* 0x3ff5297 */
extern byte hv_sense_frame[5]; /* 0x3ff5298 [verified] type byte, voltage, status, data */
extern undefined2 DAT_03ff529e; /* 0x3ff529e */
extern undefined2 DAT_03ff52a0; /* 0x3ff52a0 */
extern undefined2 DAT_03ff52a2; /* 0x3ff52a2 */
extern undefined2 DAT_03ff52a4; /* 0x3ff52a4 */
extern undefined4 DAT_03ff52c0; /* 0x3ff52c0 */
extern undefined4 DAT_03ff52c4; /* 0x3ff52c4 */
extern undefined4 DAT_03ff52c8; /* 0x3ff52c8 */
extern int motor_speed_signed_q8_inf; /* 0x3ff52cc [inferred] rpm * 256 */
extern undefined1 DAT_03ff52d0; /* 0x3ff52d0 */
extern undefined1 DAT_03ff52d2; /* 0x3ff52d2 */
extern undefined1 DAT_03ff52d3; /* 0x3ff52d3 */
extern undefined4 DAT_03ff52d4; /* 0x3ff52d4 */
extern undefined4 DAT_03ff52d8; /* 0x3ff52d8 */
extern undefined1 DAT_03ff52dc; /* 0x3ff52dc */
extern undefined1 DAT_03ff52dd; /* 0x3ff52dd */
extern undefined1 DAT_03ff52de; /* 0x3ff52de */
extern undefined1 DAT_03ff52df; /* 0x3ff52df */
extern undefined1 DAT_03ff52e0; /* 0x3ff52e0 */
extern undefined2 DAT_03ff52e2; /* 0x3ff52e2 */
extern undefined2 DAT_03ff52e4; /* 0x3ff52e4 */
extern undefined2 DAT_03ff52e6; /* 0x3ff52e6 */
extern undefined2 DAT_03ff52e8; /* 0x3ff52e8 */
extern undefined2 DAT_03ff52ea; /* 0x3ff52ea */
extern undefined2 DAT_03ff52ec; /* 0x3ff52ec */
extern undefined2 DAT_03ff52f0; /* 0x3ff52f0 */
extern undefined4 DAT_03ff52f4; /* 0x3ff52f4 */
extern undefined4 DAT_03ff52f8; /* 0x3ff52f8 */
extern undefined2 DAT_03ff52fc; /* 0x3ff52fc */
extern undefined1 DAT_03ff52fe; /* 0x3ff52fe */
extern undefined1 DAT_03ff52ff; /* 0x3ff52ff */
extern undefined1 DAT_03ff5300; /* 0x3ff5300 */
extern undefined4 DAT_03ff5304; /* 0x3ff5304 */
extern undefined1 DAT_03ff5309; /* 0x3ff5309 */
extern undefined1 DAT_03ff5350; /* 0x3ff5350 */
extern undefined1 DAT_03ff5351; /* 0x3ff5351 */
extern undefined2 DAT_03ff5352; /* 0x3ff5352 */
extern undefined2 DAT_03ff5354; /* 0x3ff5354 */
extern undefined1 DAT_03ff5356; /* 0x3ff5356 */
extern undefined1 DAT_03ff5357; /* 0x3ff5357 */
extern undefined1 DAT_03ff5358; /* 0x3ff5358 */
extern undefined1 DAT_03ff5359; /* 0x3ff5359 */
extern undefined1 DAT_03ff535a; /* 0x3ff535a */
extern undefined2 DAT_03ff535c; /* 0x3ff535c */
extern undefined4 DAT_03ff5360; /* 0x3ff5360 */
extern undefined4 DAT_03ff5364; /* 0x3ff5364 */
extern undefined4 DAT_03ff5368; /* 0x3ff5368 */
extern undefined4 DAT_03ff536c; /* 0x3ff536c */
extern undefined4 DAT_03ff5370; /* 0x3ff5370 */
extern undefined1 DAT_03ff5384; /* 0x3ff5384 */
extern undefined2 DAT_03ff5388; /* 0x3ff5388 */
extern undefined1 DAT_03ff538c; /* 0x3ff538c */
extern undefined1 DAT_03ff538f; /* 0x3ff538f */
extern undefined1 DAT_03ff5390; /* 0x3ff5390 */
extern undefined1 DAT_03ff5391; /* 0x3ff5391 */
extern undefined1 DAT_03ff5393; /* 0x3ff5393 */
extern undefined1 DAT_03ff5396; /* 0x3ff5396 */
extern undefined1 DAT_03ff5397; /* 0x3ff5397 */
extern undefined2 DAT_03ff539a; /* 0x3ff539a */
extern undefined2 DAT_03ff539c; /* 0x3ff539c */
extern undefined2 DAT_03ff539e; /* 0x3ff539e */
extern undefined2 DAT_03ff53a2; /* 0x3ff53a2 */
extern undefined2 DAT_03ff53a8; /* 0x3ff53a8 */
extern undefined2 DAT_03ff53aa; /* 0x3ff53aa */
extern undefined2 DAT_03ff53ae; /* 0x3ff53ae */
extern undefined2 DAT_03ff53b0; /* 0x3ff53b0 */
extern undefined2 DAT_03ff53b2; /* 0x3ff53b2 */
extern undefined2 DAT_03ff53b6; /* 0x3ff53b6 */
extern undefined2 DAT_03ff53bc; /* 0x3ff53bc */
extern undefined2 DAT_03ff53be; /* 0x3ff53be */
extern undefined2 DAT_03ff53c2; /* 0x3ff53c2 */
extern undefined2 DAT_03ff53c4; /* 0x3ff53c4 */
extern undefined2 DAT_03ff53c6; /* 0x3ff53c6 */
extern undefined2 DAT_03ff53ca; /* 0x3ff53ca */
extern undefined2 DAT_03ff53d0; /* 0x3ff53d0 */
extern undefined2 DAT_03ff53d2; /* 0x3ff53d2 */
extern undefined1 DAT_03ff53d4; /* 0x3ff53d4 */
extern undefined1 DAT_03ff53d5; /* 0x3ff53d5 */
extern undefined1 DAT_03ff53d6; /* 0x3ff53d6 */
extern undefined1 DAT_03ff53d7; /* 0x3ff53d7 */
extern undefined1 DAT_03ff53d8; /* 0x3ff53d8 */
extern undefined1 DAT_03ff53d9; /* 0x3ff53d9 */
extern byte hv_sense_status_bit0; /* 0x3ff53da [verified] */
extern undefined1 DAT_03ff53db; /* 0x3ff53db */
extern byte hv_sense_status_bit1; /* 0x3ff53dc [verified] */
extern undefined1 DAT_03ff53dd; /* 0x3ff53dd */
extern undefined1 DAT_03ff53de; /* 0x3ff53de */
extern undefined1 DAT_03ff53df; /* 0x3ff53df */
extern undefined1 DAT_03ff53e0; /* 0x3ff53e0 */
extern undefined1 DAT_03ff53e1; /* 0x3ff53e1 */
extern undefined1 DAT_03ff53e2; /* 0x3ff53e2 */
extern undefined1 DAT_03ff53e3; /* 0x3ff53e3 */
extern undefined1 DAT_03ff53e4; /* 0x3ff53e4 */
extern undefined1 DAT_03ff53e5; /* 0x3ff53e5 */
extern undefined1 DAT_03ff53e6; /* 0x3ff53e6 */
extern undefined1 DAT_03ff53e7; /* 0x3ff53e7 */
extern undefined1 DAT_03ff53e8; /* 0x3ff53e8 */
extern undefined2 DAT_03ff53ea; /* 0x3ff53ea */
extern undefined2 DAT_03ff53ec; /* 0x3ff53ec */
extern int hv_voltage_inverse; /* 0x3ff53f0 [verified] 0x40000000 / (hv_voltage_q8 / 4) */
extern int hv_voltage_q8; /* 0x3ff53f4 [verified] V * 256 */
extern undefined1 DAT_03ff53f8; /* 0x3ff53f8 */
extern undefined2 DAT_03ff5402; /* 0x3ff5402 */
extern undefined2 DAT_03ff5404; /* 0x3ff5404 */
extern undefined2 DAT_03ff5408; /* 0x3ff5408 */
extern undefined1 DAT_03ff5411; /* 0x3ff5411 */
extern undefined4 DAT_03ff54ac; /* 0x3ff54ac */
extern undefined1 DAT_03ff54b4; /* 0x3ff54b4 */
extern undefined1 DAT_03ff54bc; /* 0x3ff54bc */
extern undefined1 DAT_03ff5adc; /* 0x3ff5adc */
extern undefined1 DAT_03ff5add; /* 0x3ff5add */
extern undefined1 DAT_03ff5ade; /* 0x3ff5ade */
extern undefined2 DAT_03ff5b3e; /* 0x3ff5b3e */
extern undefined2 DAT_03ff5b40; /* 0x3ff5b40 */
extern undefined2 DAT_03ff5b42; /* 0x3ff5b42 */
extern undefined2 DAT_03ff5b44; /* 0x3ff5b44 */
extern undefined2 DAT_03ff5b46; /* 0x3ff5b46 */
extern undefined2 DAT_03ff5b48; /* 0x3ff5b48 */
extern undefined2 DAT_03ff5b4a; /* 0x3ff5b4a */
extern undefined2 DAT_03ff5b4c; /* 0x3ff5b4c */
extern undefined2 DAT_03ff5b4e; /* 0x3ff5b4e */
extern undefined2 DAT_03ff5b50; /* 0x3ff5b50 */
extern undefined2 DAT_03ff5b52; /* 0x3ff5b52 */
extern undefined2 DAT_03ff5b54; /* 0x3ff5b54 */
extern undefined2 DAT_03ff5b56; /* 0x3ff5b56 */
extern undefined2 DAT_03ff5b5c; /* 0x3ff5b5c */
extern undefined2 DAT_03ff5b5e; /* 0x3ff5b5e */
extern undefined2 DAT_03ff5b60; /* 0x3ff5b60 */
extern undefined2 DAT_03ff5b62; /* 0x3ff5b62 */
extern undefined2 DAT_03ff5b64; /* 0x3ff5b64 */
extern undefined2 DAT_03ff5b66; /* 0x3ff5b66 */
extern undefined2 DAT_03ff5b68; /* 0x3ff5b68 */
extern undefined2 DAT_03ff5b6a; /* 0x3ff5b6a */
extern undefined2 DAT_03ff5b6e; /* 0x3ff5b6e */
extern undefined2 DAT_03ff5b70; /* 0x3ff5b70 */
extern undefined2 DAT_03ff5b72; /* 0x3ff5b72 */
extern undefined2 DAT_03ff5b76; /* 0x3ff5b76 */
extern undefined2 DAT_03ff5b7c; /* 0x3ff5b7c */
extern undefined2 DAT_03ff5b7e; /* 0x3ff5b7e */
extern undefined2 DAT_03ff5b8c; /* 0x3ff5b8c */
extern undefined2 DAT_03ff5bb0; /* 0x3ff5bb0 */
extern undefined2 DAT_03ff5bb2; /* 0x3ff5bb2 */
extern undefined2 DAT_03ff5bb4; /* 0x3ff5bb4 */
extern undefined2 DAT_03ff5bb6; /* 0x3ff5bb6 */
extern undefined2 DAT_03ff5bb8; /* 0x3ff5bb8 */
extern undefined1 DAT_03ff5bf8; /* 0x3ff5bf8 */
extern undefined2 DAT_03ff5bfa; /* 0x3ff5bfa */
extern undefined2 DAT_03ff5bfc; /* 0x3ff5bfc */
extern undefined1 DAT_03ff5bfe; /* 0x3ff5bfe */
extern undefined1 DAT_03ff5bff; /* 0x3ff5bff */
extern undefined4 DAT_03ff5c08; /* 0x3ff5c08 */
extern undefined2 DAT_03ff5c0c; /* 0x3ff5c0c */
extern undefined2 DAT_03ff5c0e; /* 0x3ff5c0e */
extern undefined2 DAT_03ff5c10; /* 0x3ff5c10 */
extern undefined2 DAT_03ff5c12; /* 0x3ff5c12 */
extern undefined2 DAT_03ff5c14; /* 0x3ff5c14 */
extern undefined2 DAT_03ff5c16; /* 0x3ff5c16 */
extern undefined2 DAT_03ff5c18; /* 0x3ff5c18 */
extern undefined2 DAT_03ff5c1a; /* 0x3ff5c1a */
extern undefined1 DAT_03ff5cce; /* 0x3ff5cce */
extern undefined1 DAT_03ff5ccf; /* 0x3ff5ccf */
extern undefined1 DAT_03ff5cd0; /* 0x3ff5cd0 */
extern undefined1 DAT_03ff5cd1; /* 0x3ff5cd1 */
extern undefined4 DAT_03ff5cd4; /* 0x3ff5cd4 */
extern undefined4 DAT_03ff5cd8; /* 0x3ff5cd8 */
extern undefined1 DAT_03ff5d50; /* 0x3ff5d50 */
extern undefined1 DAT_03ff5d51; /* 0x3ff5d51 */
extern undefined1 DAT_03ff5d54; /* 0x3ff5d54 */
extern undefined1 DAT_03ff5d55; /* 0x3ff5d55 */
extern undefined1 DAT_03ff5d56; /* 0x3ff5d56 */
extern undefined1 DAT_03ff5d57; /* 0x3ff5d57 */
extern undefined1 DAT_03ff5d58; /* 0x3ff5d58 */
extern undefined1 DAT_03ff5d59; /* 0x3ff5d59 */
extern undefined1 DAT_03ff5d5a; /* 0x3ff5d5a */
extern undefined1 DAT_03ff5d5b; /* 0x3ff5d5b */
extern undefined1 DAT_03ff5d5c; /* 0x3ff5d5c */
extern undefined1 DAT_03ff5f88; /* 0x3ff5f88 */
extern undefined1 DAT_03ff5fb5; /* 0x3ff5fb5 */
extern undefined4 DAT_03ff6024; /* 0x3ff6024 */
extern undefined4 DAT_03ff6028; /* 0x3ff6028 */
extern undefined4 DAT_03ff602c; /* 0x3ff602c */
extern undefined1 DAT_03ff607c; /* 0x3ff607c */
extern undefined1 DAT_03ff607d; /* 0x3ff607d */
extern undefined1 DAT_03ff607e; /* 0x3ff607e */
extern undefined1 DAT_03ff607f; /* 0x3ff607f */
extern undefined4 DAT_03ff6080; /* 0x3ff6080 */
extern undefined1 DAT_03ff9000; /* 0x3ff9000 */
extern undefined1 DAT_03ff9001; /* 0x3ff9001 */
extern undefined1 DAT_03ff9002; /* 0x3ff9002 */
extern undefined2 DAT_03ff9004; /* 0x3ff9004 */
extern undefined2 DAT_03ff9006; /* 0x3ff9006 */
extern short motor_thermal_index; /* 0x3ff9066 [verified] 0x4000 = 1.0: trips at 0.8, releases at 0.2 */
extern undefined1 DAT_03ff9068; /* 0x3ff9068 */
extern undefined1 DAT_03ff9069; /* 0x3ff9069 */
extern undefined1 DAT_03ff906a; /* 0x3ff906a */
extern undefined1 DAT_03ff906b; /* 0x3ff906b */
extern undefined1 DAT_03ff906c; /* 0x3ff906c */
extern undefined1 DAT_03ff906d; /* 0x3ff906d */
extern undefined1 DAT_03ff906e; /* 0x3ff906e */
extern undefined2 DAT_03ff9070; /* 0x3ff9070 */
extern undefined2 DAT_03ff9072; /* 0x3ff9072 */
extern undefined2 DAT_03ff9074; /* 0x3ff9074 */
extern undefined1 DAT_03ff9076; /* 0x3ff9076 */
extern undefined4 DAT_03ffa7fc; /* 0x3ffa7fc */
extern undefined1 DAT_03ffa800; /* 0x3ffa800 */
extern undefined4 DAT_03ffb540; /* 0x3ffb540 */
extern undefined4 DAT_03ffbf64; /* 0x3ffbf64 */
extern undefined4 DAT_03ffbf68; /* 0x3ffbf68 */
extern undefined1 DAT_03ffbf6c; /* 0x3ffbf6c */
extern undefined1 DAT_03ffbf6e; /* 0x3ffbf6e */
extern undefined1 DAT_03ffbf6f; /* 0x3ffbf6f */
extern undefined1 DAT_03ffbf70; /* 0x3ffbf70 */
extern undefined1 DAT_03ffbf71; /* 0x3ffbf71 */
extern undefined1 DAT_03ffbf72; /* 0x3ffbf72 */
extern undefined1 DAT_03ffbf75; /* 0x3ffbf75 */
extern undefined1 DAT_03ffbf76; /* 0x3ffbf76 */
extern undefined1 DAT_03ffbf77; /* 0x3ffbf77 */
extern undefined2 DAT_03ffbf78; /* 0x3ffbf78 */
extern undefined1 DAT_03ffbf7a; /* 0x3ffbf7a */
extern undefined1 DAT_03ffbf7b; /* 0x3ffbf7b */
extern undefined1 DAT_03ffbf7c; /* 0x3ffbf7c */
extern undefined1 DAT_03ffbf7d; /* 0x3ffbf7d */
extern undefined2 DAT_fffff100; /* 0xfffff100 */
extern undefined2 DAT_fffff102; /* 0xfffff102 */
extern undefined2 DAT_fffff104; /* 0xfffff104 */
extern undefined2 DAT_fffff106; /* 0xfffff106 */
extern undefined2 DAT_fffff108; /* 0xfffff108 */
extern undefined2 DAT_fffff10a; /* 0xfffff10a */
extern undefined2 DAT_fffff10c; /* 0xfffff10c */
extern undefined2 DAT_fffff10e; /* 0xfffff10e */
extern undefined1 DAT_fffff12e; /* 0xfffff12e */
extern byte reg_fault_latch_inf; /* 0xfffff148 [inferred] bit 7 = hardware fault, switches the PWM off */
extern undefined1 DAT_fffff14a; /* 0xfffff14a */
extern undefined1 DAT_fffff166; /* 0xfffff166 */
extern undefined1 DAT_fffff16c; /* 0xfffff16c */
extern undefined1 DAT_fffff172; /* 0xfffff172 */
extern undefined1 DAT_fffff174; /* 0xfffff174 */
extern undefined1 DAT_fffff190; /* 0xfffff190 */
extern undefined1 DAT_fffff1ce; /* 0xfffff1ce */
extern undefined1 DAT_fffff1d2; /* 0xfffff1d2 */
extern undefined1 DAT_fffff1d4; /* 0xfffff1d4 */
extern undefined1 DAT_fffff1dc; /* 0xfffff1dc */
extern undefined1 DAT_fffff1de; /* 0xfffff1de */
extern undefined1 DAT_fffff1e2; /* 0xfffff1e2 */
extern undefined1 DAT_fffff1e6; /* 0xfffff1e6 */
extern undefined1 DAT_fffff1e8; /* 0xfffff1e8 */
extern undefined1 DAT_fffff1ea; /* 0xfffff1ea */
extern undefined1 DAT_fffff1ec; /* 0xfffff1ec */
extern undefined1 DAT_fffff1ee; /* 0xfffff1ee */
extern undefined2 DAT_fffff200; /* 0xfffff200 */
extern undefined1 DAT_fffff202; /* 0xfffff202 */
extern undefined2 DAT_fffff204; /* 0xfffff204 */
extern undefined2 DAT_fffff206; /* 0xfffff206 */
extern undefined2 DAT_fffff226; /* 0xfffff226 */
extern undefined2 DAT_fffff228; /* 0xfffff228 */
extern undefined2 DAT_fffff240; /* 0xfffff240 */
extern undefined1 DAT_fffff242; /* 0xfffff242 */
extern undefined2 DAT_fffff244; /* 0xfffff244 */
extern undefined2 DAT_fffff246; /* 0xfffff246 */
extern undefined2 DAT_fffff264; /* 0xfffff264 */
extern undefined2 DAT_fffff266; /* 0xfffff266 */
extern undefined2 DAT_fffff268; /* 0xfffff268 */
extern undefined2 DAT_fffff26a; /* 0xfffff26a */
extern undefined2 DAT_fffff300; /* 0xfffff300 */
extern undefined2 DAT_fffff302; /* 0xfffff302 */
extern undefined2 DAT_fffff304; /* 0xfffff304 */
extern undefined4 DAT_fffff306; /* 0xfffff306 */
extern undefined4 DAT_fffff30a; /* 0xfffff30a */
extern undefined2 DAT_fffff30e; /* 0xfffff30e */
extern undefined2 DAT_fffff310; /* 0xfffff310 */
extern undefined2 DAT_fffff312; /* 0xfffff312 */
extern undefined2 DAT_fffff314; /* 0xfffff314 */
extern undefined4 DAT_fffff316; /* 0xfffff316 */
extern undefined4 DAT_fffff31a; /* 0xfffff31a */
extern undefined2 DAT_fffff31e; /* 0xfffff31e */
extern undefined2 DAT_fffff320; /* 0xfffff320 */
extern undefined2 DAT_fffff322; /* 0xfffff322 */
extern undefined2 DAT_fffff324; /* 0xfffff324 */
extern undefined4 DAT_fffff326; /* 0xfffff326 */
extern undefined4 DAT_fffff32a; /* 0xfffff32a */
extern undefined2 DAT_fffff32e; /* 0xfffff32e */
extern undefined2 DAT_fffff330; /* 0xfffff330 */
extern undefined2 DAT_fffff332; /* 0xfffff332 */
extern undefined2 DAT_fffff334; /* 0xfffff334 */
extern undefined4 DAT_fffff336; /* 0xfffff336 */
extern undefined4 DAT_fffff33a; /* 0xfffff33a */
extern undefined2 DAT_fffff33e; /* 0xfffff33e */
extern undefined2 DAT_fffff340; /* 0xfffff340 */
extern undefined2 DAT_fffff342; /* 0xfffff342 */
extern undefined2 DAT_fffff344; /* 0xfffff344 */
extern undefined4 DAT_fffff346; /* 0xfffff346 */
extern undefined4 DAT_fffff34a; /* 0xfffff34a */
extern undefined2 DAT_fffff34e; /* 0xfffff34e */
extern undefined2 DAT_fffff350; /* 0xfffff350 */
extern undefined2 DAT_fffff352; /* 0xfffff352 */
extern undefined2 DAT_fffff35e; /* 0xfffff35e */
extern undefined2 DAT_fffff360; /* 0xfffff360 */
extern undefined2 DAT_fffff362; /* 0xfffff362 */
extern undefined2 DAT_fffff36e; /* 0xfffff36e */
extern undefined1 DAT_fffff3a0; /* 0xfffff3a0 */
extern undefined1 DAT_fffff3dd; /* 0xfffff3dd */
extern undefined1 DAT_fffff400; /* 0xfffff400 */
extern undefined1 DAT_fffff402; /* 0xfffff402 */
extern undefined1 DAT_fffff404; /* 0xfffff404 */
extern undefined1 DAT_fffff406; /* 0xfffff406 */
extern undefined1 DAT_fffff408; /* 0xfffff408 */
extern undefined1 DAT_fffff40a; /* 0xfffff40a */
extern undefined1 DAT_fffff40c; /* 0xfffff40c */
extern undefined1 DAT_fffff420; /* 0xfffff420 */
extern undefined1 DAT_fffff422; /* 0xfffff422 */
extern undefined1 DAT_fffff424; /* 0xfffff424 */
extern undefined1 DAT_fffff426; /* 0xfffff426 */
extern undefined1 DAT_fffff428; /* 0xfffff428 */
extern undefined1 DAT_fffff42a; /* 0xfffff42a */
extern undefined1 DAT_fffff42c; /* 0xfffff42c */
extern undefined1 DAT_fffff440; /* 0xfffff440 */
extern undefined1 DAT_fffff442; /* 0xfffff442 */
extern undefined1 DAT_fffff444; /* 0xfffff444 */
extern undefined1 DAT_fffff446; /* 0xfffff446 */
extern undefined1 DAT_fffff448; /* 0xfffff448 */
extern undefined1 DAT_fffff44a; /* 0xfffff44a */
extern undefined1 DAT_fffff44c; /* 0xfffff44c */
extern undefined2 DAT_fffff460; /* 0xfffff460 */
extern undefined2 DAT_fffff462; /* 0xfffff462 */
extern undefined2 DAT_fffff466; /* 0xfffff466 */
extern undefined2 DAT_fffff468; /* 0xfffff468 */
extern undefined2 DAT_fffff46a; /* 0xfffff46a */
extern undefined2 DAT_fffff46c; /* 0xfffff46c */
extern undefined1 DAT_fffff540; /* 0xfffff540 */
extern undefined1 DAT_fffff5c0; /* 0xfffff5c0 */
extern undefined1 DAT_fffff5c1; /* 0xfffff5c1 */
extern undefined2 DAT_fffff5c2; /* 0xfffff5c2 */
extern undefined1 DAT_fffff5c4; /* 0xfffff5c4 */
extern undefined1 DAT_fffff5c5; /* 0xfffff5c5 */
extern undefined1 DAT_fffff5c6; /* 0xfffff5c6 */
extern undefined1 DAT_fffff5c7; /* 0xfffff5c7 */
extern undefined1 DAT_fffff5c8; /* 0xfffff5c8 */
extern undefined1 DAT_fffff5c9; /* 0xfffff5c9 */
extern undefined2 DAT_fffff5ca; /* 0xfffff5ca */
extern undefined2 DAT_fffff5cc; /* 0xfffff5cc */
extern undefined2 DAT_fffff5ce; /* 0xfffff5ce */
extern undefined2 DAT_fffff5d0; /* 0xfffff5d0 */
extern undefined2 DAT_fffff5d2; /* 0xfffff5d2 */
extern undefined2 DAT_fffff5d4; /* 0xfffff5d4 */
extern undefined2 DAT_fffff5d6; /* 0xfffff5d6 */
extern undefined2 DAT_fffff5d8; /* 0xfffff5d8 */
extern undefined2 DAT_fffff5da; /* 0xfffff5da */
extern undefined2 DAT_fffff5dc; /* 0xfffff5dc */
extern undefined2 DAT_fffff5de; /* 0xfffff5de */
extern undefined2 DAT_fffff5e0; /* 0xfffff5e0 */
extern undefined2 DAT_fffff5e2; /* 0xfffff5e2 */
extern undefined2 DAT_fffff5e4; /* 0xfffff5e4 */
extern undefined2 DAT_fffff5e6; /* 0xfffff5e6 */
extern undefined1 DAT_fffff600; /* 0xfffff600 */
extern undefined1 DAT_fffff620; /* 0xfffff620 */
extern undefined1 DAT_fffff640; /* 0xfffff640 */
extern undefined1 DAT_fffff660; /* 0xfffff660 */
extern undefined1 DAT_fffff6c0; /* 0xfffff6c0 */
extern undefined1 DAT_fffff6e0; /* 0xfffff6e0 */
extern undefined1 DAT_fffff700; /* 0xfffff700 */
extern undefined2 DAT_fffff710; /* 0xfffff710 */
extern undefined1 DAT_fffff780; /* 0xfffff780 */
extern undefined2 DAT_fffff7e0; /* 0xfffff7e0 */
extern undefined1 DAT_fffff7e2; /* 0xfffff7e2 */
extern byte reg_pwm_output_enable_inf; /* 0xfffff7e3 [inferred] */
extern undefined2 DAT_fffff7e4; /* 0xfffff7e4 */
extern undefined2 DAT_fffff7e6; /* 0xfffff7e6 */
extern undefined1 DAT_fffff82a; /* 0xfffff82a */
extern undefined1 DAT_fffff830; /* 0xfffff830 */
extern undefined1 DAT_fffff900; /* 0xfffff900 */
extern undefined1 DAT_fffff901; /* 0xfffff901 */
extern undefined1 DAT_fffff902; /* 0xfffff902 */
extern undefined1 DAT_fffff910; /* 0xfffff910 */
extern undefined1 DAT_fffff911; /* 0xfffff911 */
extern undefined1 DAT_fffff912; /* 0xfffff912 */
extern undefined1 DAT_fffffa00; /* 0xfffffa00 */
extern undefined1 DAT_fffffa01; /* 0xfffffa01 */
extern undefined1 DAT_fffffa02; /* 0xfffffa02 */
extern undefined1 DAT_fffffa03; /* 0xfffffa03 */
extern undefined1 DAT_fffffa04; /* 0xfffffa04 */
extern undefined1 DAT_fffffa0a; /* 0xfffffa0a */
extern undefined1 DAT_fffffa10; /* 0xfffffa10 */
extern undefined1 DAT_fffffa11; /* 0xfffffa11 */
extern undefined1 DAT_fffffa12; /* 0xfffffa12 */
extern undefined1 DAT_fffffa13; /* 0xfffffa13 */
extern undefined1 DAT_fffffa14; /* 0xfffffa14 */
extern undefined2 DAT_fffffa18; /* 0xfffffa18 */
extern undefined1 DAT_fffffa1a; /* 0xfffffa1a */
extern undefined1 DAT_fffffa20; /* 0xfffffa20 */
extern undefined1 DAT_fffffa21; /* 0xfffffa21 */
extern undefined1 DAT_fffffa22; /* 0xfffffa22 */
extern undefined1 DAT_fffffa23; /* 0xfffffa23 */
extern undefined1 DAT_fffffa24; /* 0xfffffa24 */
extern undefined1 DAT_fffffa26; /* 0xfffffa26 */
extern undefined1 DAT_fffffa28; /* 0xfffffa28 */
extern undefined1 DAT_fffffa2a; /* 0xfffffa2a */
extern undefined1 DAT_fffffa30; /* 0xfffffa30 */
extern undefined2 DAT_fffffb40; /* 0xfffffb40 */
extern undefined2 DAT_fffffb42; /* 0xfffffb42 */
extern undefined2 DAT_fffffb44; /* 0xfffffb44 */
extern undefined1 DAT_fffffb46; /* 0xfffffb46 */
extern undefined1 DAT_fffffb48; /* 0xfffffb48 */
extern undefined1 DAT_fffffb4a; /* 0xfffffb4a */
extern undefined1 DAT_fffffb4c; /* 0xfffffb4c */
extern undefined1 DAT_fffffc40; /* 0xfffffc40 */
extern undefined1 DAT_fffffc42; /* 0xfffffc42 */
extern undefined1 DAT_fffffc44; /* 0xfffffc44 */
extern undefined1 DAT_fffffc46; /* 0xfffffc46 */
extern undefined1 DAT_fffffc48; /* 0xfffffc48 */
extern undefined1 DAT_fffffc4a; /* 0xfffffc4a */
extern undefined1 DAT_fffffc4c; /* 0xfffffc4c */
extern undefined1 DAT_fffffc50; /* 0xfffffc50 */
extern undefined1 DAT_fffffc52; /* 0xfffffc52 */
extern undefined1 DAT_fffffdc0; /* 0xfffffdc0 */
extern undefined1 DAT_fffffdd0; /* 0xfffffdd0 */
extern undefined DAT_000186d0;
extern undefined DAT_000186e0;
extern undefined DAT_00018dc0;
extern undefined DAT_00018dc3;
extern undefined DAT_00018dd2;
extern undefined DAT_00018dd3;
extern undefined DAT_00018dd4;
extern undefined DAT_00018dd5;
extern undefined DAT_00018dd6;
extern undefined DAT_00019070;
extern undefined DAT_00019074;
extern undefined DAT_00019078;
extern undefined DAT_0001907c;
extern undefined DAT_00019080;
extern undefined DAT_00019084;
extern undefined DAT_00019088;
extern undefined DAT_0001a210;
extern undefined DAT_0001a21e;
extern undefined DAT_0001a22c;
extern undefined DAT_0001a23a;
extern undefined DAT_0001a248;
extern undefined DAT_0001a256;
extern undefined DAT_0001a264;
extern undefined DAT_03ff4c80;
extern undefined DAT_03ff500c;
extern undefined DAT_03ff5054;
extern undefined DAT_03ff505c;
extern undefined DAT_03ff517a;
extern undefined DAT_03ff51ad;
extern undefined DAT_03ff51ae;
extern undefined DAT_03ff51b3;
extern undefined DAT_03ff51b4;
extern undefined DAT_03ff5202;
extern undefined DAT_03ff5b8e;
extern undefined DAT_03ff5b94;
extern undefined DAT_03ff5ba2;
extern undefined DAT_03ffba40;
extern undefined LAB_00051106;
extern undefined LAB_0005296a;
extern undefined LAB_0005296e;
extern undefined LAB_00052a5c;
extern undefined LAB_00052bc0;
extern undefined LAB_00052ff4;
extern undefined LAB_0005308c;
extern undefined LAB_00053138;
extern undefined LAB_000531c4;
extern undefined LAB_000539c0;
extern undefined LAB_00053f52;
extern undefined LAB_00053fac;
extern undefined LAB_00054310;
extern undefined LAB_0005448c;
extern undefined LAB_00054a34;
extern undefined LAB_00054a94;
extern undefined LAB_00054e04;
extern undefined LAB_00054f80;
extern undefined LAB_00055528;
extern undefined LAB_00055588;
extern undefined LAB_00055900;
extern undefined LAB_00068068;
extern undefined LAB_0006807e;
extern undefined UNK_0007bfff;
extern undefined _DAT_03ff4df0;
extern undefined _DAT_03ff4e00;
extern undefined bRam03ff51b7;
extern undefined bRam03ff51bd;
extern undefined bRam03ff51c2;
extern undefined bRam03ff51c7;
extern undefined bRam03ff51c8;
extern undefined bRam03ff51c9;
extern undefined bRam03ff51cc;
extern undefined bRam03ff51d9;
extern undefined bRam03ff51db;
extern undefined bRam03ff51dc;
extern undefined bRam03ff51e3;
extern undefined cRam03ff51bb;
extern undefined cRam03ff51c4;
extern undefined cRam03ff51d3;
extern undefined cRam03ff51e4;
extern undefined uRam03ff51be;
extern undefined uRam03ff51bf;
extern undefined uRam03ff51c3;
extern undefined uRam03ff51c5;
extern undefined uRam03ff51c6;
extern undefined uRam03ff51cd;
extern undefined uRam03ff51ce;
extern undefined uRam03ff51d2;
extern undefined uRam03ff51da;

/* Functions */
void app_start(void);
void app_main_inf(void);
void becm_uart_task(void);
void FUN_000282d4(void);
void hv_sense_uart_rx(void);
undefined4 hv_sense_frame_decode_early_inf(void);
void uart2_monitor_handler(void);
void FUN_00038eb8(void);
void FUN_0003c98c(void);
void FUN_0003d13c(void);
void FUN_0003f0f0(void);
void FUN_0003f948(void);
void FUN_00040ab4(void);
void FUN_00040e78(void);
void FUN_000411e0(void);
void hardware_init_inf(void);
void FUN_000456b0(void);
void FUN_000456f8(uint param_1);
void FUN_000457d8(undefined1 param_1);
void FUN_00047ad4(void);
void FUN_00047aec(void);
uint split_u16(uint param_1,undefined1 *param_2);
int FUN_00047ed4(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);
void FUN_00048250(undefined1 param_1);
void critical_exit_inf(void);
void critical_enter_inf(undefined1 param_1);
undefined8 default_irq_handler(void);
void FUN_000491c0(void);
void FUN_0004922c(void);
void FUN_00049284(void);
void FUN_00049290(void);
void FUN_00049ef0(void);
void get_supply_voltages_inf(undefined2 *param_1,undefined2 *param_2);
uint atan2_angle_inf(uint param_1,uint param_2);
void FUN_0004a084(void);
char FUN_0004a0a0(undefined2 *param_1);
undefined1 FUN_0004a0f8(undefined2 *param_1);
void FUN_0004a108(undefined2 *param_1,undefined2 *param_2);
int FUN_0004a11c(void);
void FUN_0004a124(undefined1 param_1);
int FUN_0004a134(void);
void FUN_0004a13c(char param_1,short param_2,undefined1 param_3);
void FUN_0004a1f8(void);
void FUN_0004a300(undefined2 *param_1,undefined2 *param_2,undefined2 *param_3);
int FUN_0004a36c(void);
int FUN_0004a374(void);
undefined4 hv_sense_frame_get(byte *param_1);
void FUN_0004a610(void);
void FUN_0004a678(void);
void FUN_0004a8f8(void);
void fcan_register_id(char param_1,short param_2,char param_3);
void FUN_0004ad88(void);
void FUN_0004ad94(void);
int lookup_2d(char *param_1,int param_2,int param_3);
uint lookup_1d(byte *param_1,uint param_2);
int lowpass_q16(undefined4 param_1,undefined4 param_2,uint param_3);
int FUN_0004c394(int param_1,int param_2);
int clamp(int param_1,int param_2,int param_3);
int FUN_0004c400(int param_1);
int sat_s16(int param_1);
uint abs_s32(uint param_1);
int FUN_0004c470(ushort param_1);
void FUN_0004c9a0(void);
void motor_thermal_limits(void);
void FUN_0004db9c(void);
void motor_torque_limits_from_maps(short *param_1,short *param_2,short *param_3,short *param_4);
int FUN_0004ec78(void);
void can_tx_tunnel(short param_1,char param_2,int param_3);
char FUN_0004f72c(char param_1,char param_2);
void FUN_0004f7bc(char *param_1,char param_2,char param_3,undefined1 param_4,byte param_5);
char FUN_0004fafc(short param_1,undefined1 param_2,char param_3,char param_4);
void can_rx_supervise(short param_1,uint param_2,uint param_3,char param_4,char param_5,char param_6);
byte FUN_00051130(char param_1);
undefined4 hv_sense_frame_decode(void);
void FUN_00051c30(int param_1,undefined4 *param_2,undefined4 *param_3);
void FUN_00051de8(int param_1,int *param_2,int *param_3);
void FUN_00051e80(void);
void set_drive_request(char param_1,byte param_2,int param_3,undefined4 param_4,undefined2 param_5,byte param_6,undefined1 param_7,undefined1 param_8);
void drive_mode_task(void);
void motor_control_task(void);
void can_and_limits_task(void);
void FUN_0005ce04(void);
void FUN_0005dc40(void);
void FUN_0005f65c(uint param_1);
void FUN_0005f894(uint param_1);
undefined4 tunnel_tx_offset(short param_1);
undefined4 tunnel_tx_route(short param_1);
void FUN_00060b74(undefined2 *param_1,undefined1 *param_2);
void FUN_00060b84(undefined1 *param_1,undefined1 *param_2);
void FUN_00060b94(undefined4 param_1,undefined1 *param_2);
void get_motor_rpm(short *param_1,undefined1 *param_2);
void FUN_00060bd4(undefined1 *param_1,byte *param_2);
void get_hv_voltage(short *param_1,undefined1 *param_2);
void get_hv_side_temperature(ushort *param_1,undefined1 *param_2);
void FUN_00060cd4(undefined4 param_1,undefined1 *param_2);
void FUN_00060cf0(undefined2 *param_1,undefined1 *param_2);
void FUN_00060d04(undefined4 param_1,undefined1 *param_2);
void FUN_00060d20(ushort *param_1,undefined1 *param_2);
void FUN_00060d48(undefined4 param_1,undefined1 *param_2);
void FUN_00060db4(void);
void FUN_00066214(void);
uint FUN_00067e08(char param_1,char param_2,char param_3,char param_4,char param_5,char param_6,char param_7,char param_8);
uint mul_div_s32(uint param_1,uint param_2,uint param_3);
undefined4 FUN_00068498(int param_1,int param_2,int *param_3,int *param_4);
int interpolate_q16(int param_1,int param_2,int param_3);
uint isqrt(uint param_1);
undefined4 FUN_0006852e(int param_1,int param_2,uint param_3);
undefined8 lowpass_step(int param_1,int *param_2,int param_3);
undefined4 mul_shift_round(int param_1,int param_2,uint param_3);
int mul_shift(int param_1,int param_2,uint param_3);
uint FUN_000685f8(int param_1,int param_2,uint param_3);
void sin_cos(uint param_1,short *param_2,short *param_3);
undefined2 * FUN_0006877c(void);
undefined * FUN_000687b0(void);
undefined * FUN_000688b0(void);
undefined * FUN_000688b8(void);
void FUN_00068934(int param_1);
code * FUN_00068966(void);
int FUN_000689ba(int *param_1,int *param_2,byte *param_3);
int FUN_00068a4e(undefined4 param_1);
int FUN_00068a90(int param_1);

/* ---- app_start at 0x10004, called by: nothing found */
/* WARNING: This function may have set the stack pointer */

void app_start(void)

{
  app_main_inf();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* ---- app_main_inf at 0x264f8, called by: app_start */
/* [inferred] RAM test, then the main loop */

void app_main_inf(void)

{
  int *piVar1;
  
  do {
    piVar1 = &DAT_03ffb540;
    while( true ) {
      if (piVar1 == (int *)&DAT_03ffba40) {
        hardware_init_inf();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      *piVar1 = -0x55555556;
      if ((*piVar1 != -0x55555556) || (*piVar1 = 0x55555555, *piVar1 != 0x55555555)) break;
      piVar1 = piVar1 + 1;
    }
  } while( true );
}

/* ---- becm_uart_task at 0x27350, called by: FUN_00040650, hardware_init_inf */
/* [verified] UARTC1 link to the battery ECU (BECM): 5 byte status frame and frame tunnel */

void becm_uart_task(void)

{
  bool bVar1;
  bool bVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  char cVar6;
  bool bVar7;
  uint uVar8;
  undefined *puVar9;
  undefined *puVar10;
  int iVar11;
  undefined **ppuVar12;
  undefined **ppuVar13;
  byte *pbVar14;
  undefined *puVar15;
  undefined *puVar16;
  undefined *puVar17;
  undefined *puVar18;
  undefined *puVar19;
  byte bVar20;
  undefined *puVar21;
  undefined *puVar22;
  uint uVar23;
  undefined *puVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  byte *pbVar31;
  uint uVar32;
  byte bVar33;
  int iStack_30;
  
  bVar20 = reg_fault_latch_inf;
  if ((bVar20 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar20 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar20 & 0xfd;
  }
  uVar4 = DAT_fffff710;
  iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
  if (uVar4 / 10 < (uint)DAT_03ffbf78) {
    iVar11 = iVar11 + 0x1999;
  }
  if (799 < iVar11) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar4 = DAT_fffff33e;
    if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xbf;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x40;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar4 = DAT_fffff710;
    DAT_03ffbf78 = uVar4 / 10;
  }
  bVar20 = DAT_fffffa14;
  bVar33 = (bVar20 & 1) != 0;
  if ((bVar20 & 4) != 0) {
    bVar33 = bVar33 | 2;
  }
  if ((bVar20 & 2) != 0) {
    bVar33 = bVar33 | 4;
  }
  if (bVar33 == 0) {
    if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
      uVar3 = DAT_fffff324;
      uVar4 = DAT_fffff32e;
      if ((uVar4 & 1) == 0) {
        uVar8 = 0x94;
      }
      else {
        uVar8 = 0x94 - (byte)uVar3 & 0xff;
      }
      uVar23 = (uint)(byte)DAT_03ff4016;
      if (4 < uVar8) {
        uVar8 = uVar8 - 1;
        uVar25 = uVar8 & 0xff;
        bVar1 = false;
        if ((int)uVar23 <= (int)uVar8) {
          do {
            pbVar31 = &DAT_03ff4018 + uVar8;
            if (0x7f < *pbVar31) {
              if (1 < (int)((uVar25 - uVar8) + 1)) {
                uVar26 = (uint)(byte)(&DAT_03ff4019)[uVar8];
                if (((uVar26 == 0x3c) || (uVar26 == 5)) &&
                   ((int)uVar26 <= (int)((uVar25 - uVar8) + 1))) {
                  iVar11 = 0;
                  bVar20 = 0;
                  bVar2 = false;
                  pbVar14 = pbVar31;
                  if (uVar26 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar20 = bVar20 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar11 = iVar11 + 1;
                    } while (iVar11 < (int)uVar26);
                  }
                  bVar7 = false;
                  if (((bVar20 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((*pbVar31 != DAT_03ff40b1) && (0x7f < *pbVar31)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar5 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar5 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar31;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar8];
                    DAT_03ff4016 = (short)uVar8 + (ushort)(byte)(&DAT_03ff4019)[uVar8];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar8];
                    bVar1 = true;
                  }
                }
              }
              uVar25 = uVar8 & 0xff;
            }
            uVar8 = uVar8 - 1;
          } while (((int)uVar23 <= (int)uVar8) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xdf;
    __enable_irq();
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 & 0xfffe;
    bVar20 = DAT_fffff1ce;
    DAT_fffff1ce = bVar20 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 | 1;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  iStack_30 = 0;
  ppuVar12 = (undefined **)0x0;
  uVar8 = 0;
  puVar9 = (undefined *)0x0;
  puVar10 = (undefined *)0x0;
  do {
    puVar17 = *ppuVar12;
    puVar24 = ppuVar12[1];
    puVar21 = ppuVar12[2];
    puVar19 = ppuVar12[3];
    puVar15 = ppuVar12[4];
    puVar22 = ppuVar12[5];
    ppuVar13 = ppuVar12 + 7;
    puVar18 = ppuVar12[6];
    ppuVar12 = ppuVar12 + 8;
    puVar16 = *ppuVar13;
    puVar10 = puVar16 + (int)(puVar18 +
                             (int)(puVar22 +
                                  (int)(puVar15 +
                                       (int)(puVar19 +
                                            (int)(puVar21 +
                                                 (int)(puVar24 +
                                                      (int)(puVar17 +
                                                           (int)(puVar10 +
                                                                ((uint)puVar16 >> 0x18) +
                                                                ((uint)puVar16 >> 0x10) +
                                                                ((uint)puVar16 >> 8) +
                                                                ((uint)puVar18 >> 0x18) +
                                                                ((uint)puVar18 >> 0x10) +
                                                                ((uint)puVar18 >> 8) +
                                                                ((uint)puVar22 >> 0x18) +
                                                                ((uint)puVar22 >> 0x10) +
                                                                ((uint)puVar22 >> 8) +
                                                                ((uint)puVar15 >> 0x18) +
                                                                ((uint)puVar15 >> 0x10) +
                                                                ((uint)puVar15 >> 8) +
                                                                ((uint)puVar19 >> 0x18) +
                                                                ((uint)puVar19 >> 0x10) +
                                                                ((uint)puVar19 >> 8) +
                                                                ((uint)puVar21 >> 0x18) +
                                                                ((uint)puVar21 >> 0x10) +
                                                                ((uint)puVar21 >> 8) +
                                                                ((uint)puVar24 >> 0x18) +
                                                                ((uint)puVar24 >> 0x10) +
                                                                ((uint)puVar24 >> 8) +
                                                                ((uint)puVar17 >> 0x18) +
                                                                ((uint)puVar17 >> 0x10) +
                                                                ((uint)puVar17 >> 8)))))))));
  } while (ppuVar12 < &PTR_PTR_00010000);
  bVar20 = reg_fault_latch_inf;
  if ((bVar20 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar20 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar20 & 0xfd;
  }
  uVar4 = DAT_fffff710;
  iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
  if (uVar4 / 10 < (uint)DAT_03ffbf78) {
    iVar11 = iVar11 + 0x1999;
  }
  if (799 < iVar11) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar4 = DAT_fffff33e;
    if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xbf;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x40;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar4 = DAT_fffff710;
    DAT_03ffbf78 = uVar4 / 10;
  }
  bVar20 = DAT_fffffa14;
  bVar33 = (bVar20 & 1) != 0;
  if ((bVar20 & 4) != 0) {
    bVar33 = bVar33 | 2;
  }
  if ((bVar20 & 2) != 0) {
    bVar33 = bVar33 | 4;
  }
  if (bVar33 == 0) {
    if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
      uVar3 = DAT_fffff324;
      uVar4 = DAT_fffff32e;
      if ((uVar4 & 1) == 0) {
        uVar23 = 0x94;
      }
      else {
        uVar23 = 0x94 - (byte)uVar3 & 0xff;
      }
      uVar25 = (uint)(byte)DAT_03ff4016;
      if (4 < uVar23) {
        uVar23 = uVar23 - 1;
        uVar26 = uVar23 & 0xff;
        bVar1 = false;
        if ((int)uVar25 <= (int)uVar23) {
          do {
            pbVar31 = &DAT_03ff4018 + uVar23;
            if (0x7f < *pbVar31) {
              if (1 < (int)((uVar26 - uVar23) + 1)) {
                uVar27 = (uint)(byte)(&DAT_03ff4019)[uVar23];
                if (((uVar27 == 0x3c) || (uVar27 == 5)) &&
                   ((int)uVar27 <= (int)((uVar26 - uVar23) + 1))) {
                  iVar11 = 0;
                  bVar20 = 0;
                  bVar2 = false;
                  pbVar14 = pbVar31;
                  if (uVar27 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar20 = bVar20 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar11 = iVar11 + 1;
                    } while (iVar11 < (int)uVar27);
                  }
                  bVar7 = false;
                  if (((bVar20 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((DAT_03ff40b1 != *pbVar31) && (0x7f < *pbVar31)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar5 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar5 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar31;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar23];
                    DAT_03ff4016 = (short)uVar23 + (ushort)(byte)(&DAT_03ff4019)[uVar23];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar23];
                    bVar1 = true;
                  }
                }
              }
              uVar26 = uVar23 & 0xff;
            }
            uVar23 = uVar23 - 1;
          } while (((int)uVar25 <= (int)uVar23) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xdf;
    __enable_irq();
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 & 0xfffe;
    bVar20 = DAT_fffff1ce;
    DAT_fffff1ce = bVar20 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 | 1;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  for (; ppuVar12 < &UNK_0007bfff; ppuVar12 = ppuVar12 + 8) {
    if (((uint)ppuVar12 & 0xffff) == 0) {
      (&DAT_03ff5bfe)[iStack_30] = (char)puVar10;
      iStack_30 = iStack_30 + 1;
      bVar20 = reg_fault_latch_inf;
      puVar10 = (undefined *)0x0;
      if ((bVar20 & 0x80) != 0) {
        DAT_03ffbf7b = 8;
        bVar20 = reg_pwm_output_enable_inf;
        reg_pwm_output_enable_inf = bVar20 & 0xfd;
      }
      uVar4 = DAT_fffff710;
      iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
      if (uVar4 / 10 < (uint)DAT_03ffbf78) {
        iVar11 = iVar11 + 0x1999;
      }
      if (799 < iVar11) {
        DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
        becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
        becm_uart_tx_frame[2] = 0;
        becm_uart_tx_frame[3] = DAT_03ffbf7b;
        becm_uart_tx_frame[1] = 5;
        becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
        uVar4 = DAT_fffff33e;
        if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if (!bVar1) {
          DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
        }
        __disable_irq();
        bVar20 = DAT_fffffa10;
        DAT_fffffa10 = bVar20 & 0xbf;
        __enable_irq();
        uVar4 = DAT_fffff33e;
        DAT_fffff33e = uVar4 & 0xfffe;
        DAT_fffff336 = 0xffffa18;
        DAT_fffff332 = 8;
        DAT_fffff330 = 0x4e;
        DAT_fffff33a = 0x8fff40ad;
        DAT_fffff334 = 4;
        __disable_irq();
        bVar20 = DAT_fffffa10;
        DAT_fffffa10 = bVar20 | 0x40;
        __enable_irq();
        uVar4 = DAT_fffff33e;
        DAT_fffff33e = uVar4 | 1;
        DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
        uVar4 = DAT_fffff710;
        DAT_03ffbf78 = uVar4 / 10;
      }
      bVar20 = DAT_fffffa14;
      bVar33 = (bVar20 & 1) != 0;
      if ((bVar20 & 4) != 0) {
        bVar33 = bVar33 | 2;
      }
      if ((bVar20 & 2) != 0) {
        bVar33 = bVar33 | 4;
      }
      if (bVar33 == 0) {
        if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
          uVar3 = DAT_fffff324;
          uVar4 = DAT_fffff32e;
          if ((uVar4 & 1) == 0) {
            uVar23 = 0x94;
          }
          else {
            uVar23 = 0x94 - (byte)uVar3 & 0xff;
          }
          uVar25 = (uint)(byte)DAT_03ff4016;
          if (4 < uVar23) {
            uVar23 = uVar23 - 1;
            uVar26 = uVar23 & 0xff;
            bVar1 = false;
            if ((int)uVar25 <= (int)uVar23) {
              do {
                pbVar31 = &DAT_03ff4018 + uVar23;
                if (0x7f < *pbVar31) {
                  if (1 < (int)((uVar26 - uVar23) + 1)) {
                    uVar27 = (uint)(byte)(&DAT_03ff4019)[uVar23];
                    if (((uVar27 == 0x3c) || (uVar27 == 5)) &&
                       ((int)uVar27 <= (int)((uVar26 - uVar23) + 1))) {
                      iVar11 = 0;
                      bVar20 = 0;
                      bVar2 = false;
                      pbVar14 = pbVar31;
                      if (uVar27 != 0) {
                        do {
                          if (pbVar14[1] != *pbVar14) {
                            bVar2 = true;
                          }
                          bVar20 = bVar20 + *pbVar14;
                          pbVar14 = pbVar14 + 1;
                          iVar11 = iVar11 + 1;
                        } while (iVar11 < (int)uVar27);
                      }
                      bVar7 = false;
                      if (((bVar20 & 0x7f) == 0) && (bVar2)) {
                        bVar7 = true;
                      }
                      if (bVar7) {
                        if (((DAT_03ff40b1 != *pbVar31) && (0x7f < *pbVar31)) &&
                           (DAT_03ffbf7b == 1)) {
                          sVar5 = DAT_fffff5e6;
                          DAT_fffff5d8 = sVar5 + 8000;
                        }
                        DAT_03ff40b1 = *pbVar31;
                        DAT_03ff40b2 = (&DAT_03ff401a)[uVar23];
                        DAT_03ff4016 = (short)uVar23 + (ushort)(byte)(&DAT_03ff4019)[uVar23]
                        ;
                        DAT_03ff40b3 = (&DAT_03ff401b)[uVar23];
                        bVar1 = true;
                      }
                    }
                  }
                  uVar26 = uVar23 & 0xff;
                }
                uVar23 = uVar23 - 1;
              } while (((int)uVar25 <= (int)uVar23) && (!bVar1));
            }
          }
        }
      }
      else {
        __disable_irq();
        bVar20 = DAT_fffffa10;
        DAT_fffffa10 = bVar20 & 0xdf;
        __enable_irq();
        uVar4 = DAT_fffff32e;
        DAT_fffff32e = uVar4 & 0xfffe;
        bVar20 = DAT_fffff1ce;
        DAT_fffff1ce = bVar20 & 0x7f;
        DAT_fffff32a = 0xffffa16;
        DAT_fffff322 = 0x20;
        DAT_fffff320 = 0x4d;
        DAT_fffff326 = 0x8fff4018;
        DAT_fffff324 = 0x94;
        uVar4 = DAT_fffff32e;
        DAT_fffff32e = uVar4 | 1;
        __disable_irq();
        bVar20 = DAT_fffffa10;
        DAT_fffffa10 = bVar20 | 0x20;
        __enable_irq();
        DAT_03ff4016 = 0;
      }
    }
    puVar24 = *ppuVar12;
    uVar32 = (uint)puVar24 >> 0x10;
    puVar22 = ppuVar12[1];
    uVar30 = (uint)puVar22 >> 0x10;
    puVar21 = ppuVar12[2];
    uVar29 = (uint)puVar21 >> 0x10;
    puVar19 = ppuVar12[3];
    uVar28 = (uint)puVar19 >> 0x10;
    puVar18 = ppuVar12[4];
    uVar27 = (uint)puVar18 >> 0x10;
    puVar17 = ppuVar12[5];
    uVar26 = (uint)puVar17 >> 0x10;
    puVar16 = ppuVar12[6];
    uVar25 = (uint)puVar16 >> 0x10;
    puVar15 = ppuVar12[7];
    uVar23 = (uint)puVar15 >> 0x10;
    puVar9 = puVar15 + (int)(puVar16 +
                            (int)(puVar17 +
                                 (int)(puVar18 +
                                      (int)(puVar19 +
                                           (int)(puVar21 +
                                                (int)(puVar22 +
                                                     (int)(puVar24 +
                                                          (int)(puVar9 + uVar23 + uVar25 + uVar26 + 
                                                  uVar27 + uVar28 + uVar29 + uVar30 + uVar32))))))))
    ;
    uVar8 = uVar23 ^ uVar8 ^ (uint)puVar24 ^ uVar32 ^ (uint)puVar22 ^ uVar30 ^ (uint)puVar21 ^
                     uVar29 ^ (uint)puVar19 ^ uVar28 ^ (uint)puVar18 ^ uVar27 ^ (uint)puVar17 ^
                     uVar26 ^ (uint)puVar16 ^ uVar25 ^ (uint)puVar15;
    puVar10 = puVar15 + (int)(puVar16 +
                             (int)(puVar17 +
                                  (int)(puVar18 +
                                       (int)(puVar19 +
                                            (int)(puVar21 +
                                                 (int)(puVar22 +
                                                      (int)(puVar24 +
                                                           (int)(puVar10 +
                                                                ((uint)puVar15 >> 0x18) +
                                                                uVar23 + ((uint)puVar15 >> 8) +
                                                                ((uint)puVar16 >> 0x18) +
                                                                uVar25 + ((uint)puVar16 >> 8) +
                                                                ((uint)puVar17 >> 0x18) +
                                                                uVar26 + ((uint)puVar17 >> 8) +
                                                                ((uint)puVar18 >> 0x18) +
                                                                uVar27 + ((uint)puVar18 >> 8) +
                                                                ((uint)puVar19 >> 0x18) +
                                                                uVar28 + ((uint)puVar19 >> 8) +
                                                                ((uint)puVar21 >> 0x18) +
                                                                uVar29 + ((uint)puVar21 >> 8) +
                                                                ((uint)puVar22 >> 0x18) +
                                                                uVar30 + ((uint)puVar22 >> 8) +
                                                                ((uint)puVar24 >> 0x18) +
                                                                uVar32 + ((uint)puVar24 >> 8))))))))
                             );
  }
  (&DAT_03ff5bfe)[iStack_30] = (char)puVar10;
  bVar20 = reg_fault_latch_inf;
  if ((bVar20 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar20 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar20 & 0xfd;
  }
  uVar4 = DAT_fffff710;
  iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
  if (uVar4 / 10 < (uint)DAT_03ffbf78) {
    iVar11 = iVar11 + 0x1999;
  }
  if (799 < iVar11) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar4 = DAT_fffff33e;
    if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xbf;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x40;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar4 = DAT_fffff710;
    DAT_03ffbf78 = uVar4 / 10;
  }
  bVar20 = DAT_fffffa14;
  bVar33 = (bVar20 & 1) != 0;
  if ((bVar20 & 4) != 0) {
    bVar33 = bVar33 | 2;
  }
  if ((bVar20 & 2) != 0) {
    bVar33 = bVar33 | 4;
  }
  if (bVar33 == 0) {
    if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
      uVar3 = DAT_fffff324;
      uVar4 = DAT_fffff32e;
      if ((uVar4 & 1) == 0) {
        uVar23 = 0x94;
      }
      else {
        uVar23 = 0x94 - (byte)uVar3 & 0xff;
      }
      if (4 < uVar23) {
        uVar23 = uVar23 - 1;
        bVar20 = (byte)DAT_03ff4016;
        if ((int)(uint)bVar20 <= (int)uVar23) {
          uVar25 = uVar23 & 0xff;
          bVar1 = false;
          do {
            pbVar31 = &DAT_03ff4018 + uVar23;
            if (0x7f < *pbVar31) {
              if (1 < (int)((uVar25 - uVar23) + 1)) {
                uVar26 = (uint)(byte)(&DAT_03ff4019)[uVar23];
                if (((uVar26 == 0x3c) || (uVar26 == 5)) &&
                   ((int)uVar26 <= (int)((uVar25 - uVar23) + 1))) {
                  bVar2 = false;
                  bVar33 = 0;
                  if (uVar26 != 0) {
                    iVar11 = 0;
                    pbVar14 = pbVar31;
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar33 = bVar33 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar11 = iVar11 + 1;
                    } while (iVar11 < (int)uVar26);
                  }
                  bVar7 = false;
                  if (((bVar33 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((DAT_03ff40b1 != *pbVar31) && (0x7f < *pbVar31)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar5 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar5 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar31;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar23];
                    DAT_03ff4016 = (short)uVar23 + (ushort)(byte)(&DAT_03ff4019)[uVar23];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar23];
                    bVar1 = true;
                  }
                }
              }
              uVar25 = uVar23 & 0xff;
            }
            uVar23 = uVar23 - 1;
          } while (((int)(uint)bVar20 <= (int)uVar23) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xdf;
    __enable_irq();
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 & 0xfffe;
    bVar20 = DAT_fffff1ce;
    DAT_fffff1ce = bVar20 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 | 1;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  iVar11 = 0;
  DAT_03ff5bf8 = '\0';
  do {
    DAT_03ff5bf8 = DAT_03ff5bf8 + (&DAT_03ff5bfe)[iVar11] + (&DAT_03ff5bff)[iVar11];
    iVar11 = iVar11 + 2;
  } while (iVar11 < 8);
  DAT_03ff5bfa = (short)puVar9;
  DAT_03ff5bfc = (short)uVar8;
  return;
}

/* ---- hv_sense_uart_rx at 0x284c0, called by: FUN_000319d8, FUN_000319e8 */
/* [verified] UARTC0 DMA receive into a 2 x 6 byte double buffer */

void hv_sense_uart_rx(void)

{
  bool bVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  uint uVar5;
  byte *pbVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  
  bVar3 = DAT_fffffa04;
  bVar7 = (bVar3 & 2) != 0;
  bVar8 = (bVar3 & 1) != 0;
  bVar1 = false;
  bVar9 = (bVar3 & 4) != 0;
  cVar2 = DAT_fffff1e2;
  bVar10 = ((int)cVar2 & 0x80U) != 0;
  if (bVar10) {
    bVar3 = DAT_fffff1e2;
    DAT_fffff1e2 = bVar3 & 0x7f;
  }
  uVar4 = DAT_fffff34e;
  if ((bVar10) || (DAT_03ff5cce == '\x01')) {
    DAT_03ff5ccf = 0;
  }
  else {
    DAT_03ff5ccf = DAT_03ff5ccf + 1;
  }
  if ((DAT_03ff5cce == '\x01') && (((bVar7 || bVar8) || bVar9) || bVar10)) {
    DAT_03ff5cce = '\x02';
  }
  if (DAT_03ff5cce == '\x02') {
    if (((bVar7 || bVar8) || bVar9) || (5 < DAT_03ff5ccf)) {
      DAT_03ff5cce = '\x05';
    }
    else if ((uVar4 & 1) == 0) {
      DAT_03ff5cce = '\x03';
    }
  }
  if (DAT_03ff5cce == '\x03') {
    if (DAT_03ff5cd0 == '\x01') {
      DAT_03ff5cd0 = '\x02';
      DAT_03ff5cd1 = 1;
    }
    else {
      DAT_03ff5cd1 = 2;
      DAT_03ff5cd0 = '\x01';
    }
    DAT_03ff5cce = '\x01';
    bVar1 = true;
  }
  if (DAT_03ff5cce == '\x05') {
    if ((bVar7 || bVar8) || bVar9) {
      bVar1 = true;
      if (bVar7) {
        DAT_03ff47d5 = DAT_03ff47d5 + '\x01';
      }
      else if (bVar8) {
        DAT_03ff47d6 = DAT_03ff47d6 + '\x01';
      }
      else if (bVar9) {
        DAT_03ff47d7 = DAT_03ff47d7 + '\x01';
      }
    }
    else if (5 < DAT_03ff5ccf) {
      bVar1 = true;
      DAT_03ff5cce = '\x01';
    }
  }
  if (bVar1) {
    bVar3 = DAT_fffffa00;
    DAT_fffffa00 = bVar3 & 0xdf;
    uVar4 = DAT_fffff34e;
    DAT_fffff34e = uVar4 & 0xfffe;
    uVar5 = DAT_03ff6024 + 4;
    FUN_000689ba(DAT_03ff6024,uVar5,1);
    DAT_03ff6024 = uVar5;
    if (DAT_03ff602c <= uVar5) {
      DAT_03ff6024 = DAT_03ff6028;
    }
    if (DAT_03ff5cd0 == '\x01') {
      pbVar6 = hv_sense_rx_buffer_a;
    }
    else {
      pbVar6 = hv_sense_rx_buffer_b;
    }
    DAT_fffff346 = (uint)pbVar6 | 0x8ffe0000;
    DAT_fffff344 = 6;
    uVar4 = DAT_fffff340;
    DAT_fffff340 = uVar4 & 0x7f;
    uVar4 = DAT_fffff34e;
    DAT_fffff34e = uVar4 | 1;
    bVar3 = DAT_fffffa00;
    DAT_fffffa00 = bVar3 | 0x20;
  }
  return;
}

/* ---- hv_sense_frame_decode_early_inf at 0x2e840, called by: FUN_0002be80, FUN_0002d57c, FUN_000327a4, FUN_00032870, FUN_00032b40, FUN_00034dc4 */
/* [inferred] second copy of the decoder with RAM scaling constants, probably used at start-up */

undefined4 hv_sense_frame_decode_early_inf(void)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  
  if (0x7f < DAT_03ff4680) {
    if (DAT_03ff4680 == 0xcc) {
      DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
      DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
      DAT_03ff4219 = DAT_03ff4683;
      DAT_03ff421a = DAT_03ff4684;
      iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                               DAT_03ff4238,0x10);
      DAT_03ff422c = iVar3 + DAT_03ff4244;
      if (DAT_03ff4240 < DAT_03ff422c) {
        DAT_03ff4228 =
             0x40000000 /
             ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
      }
      else {
        DAT_03ff4228 = DAT_03ff423c;
      }
      return 0;
    }
    if (DAT_03ff4680 < 0xcd) {
      if (DAT_03ff4680 == 0x9e) {
        DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
        DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
        DAT_03ff4220 = (DAT_03ff4684 & 1) + DAT_03ff4683 * '\x02';
        iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                 DAT_03ff4238,0x10);
        DAT_03ff422c = iVar3 + DAT_03ff4244;
        if (DAT_03ff4240 < DAT_03ff422c) {
          DAT_03ff4228 =
               0x40000000 /
               ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
        }
        else {
          DAT_03ff4228 = DAT_03ff423c;
        }
        return 0;
      }
      if (DAT_03ff4680 < 0x9f) {
        if (DAT_03ff4680 == 0x87) {
          DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
          DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
          DAT_03ff421d = DAT_03ff4683;
          DAT_03ff421e = DAT_03ff4684;
          iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                   DAT_03ff4238,0x10);
          DAT_03ff422c = iVar3 + DAT_03ff4244;
          if (DAT_03ff4240 < DAT_03ff422c) {
            DAT_03ff4228 =
                 0x40000000 /
                 ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            DAT_03ff4228 = DAT_03ff423c;
          }
          return 0;
        }
        if (DAT_03ff4680 < 0x88) {
          if (DAT_03ff4680 == 0x80) {
            DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
            DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
            DAT_03ff421b = DAT_03ff4683;
            DAT_03ff421c = DAT_03ff4684;
            iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                     DAT_03ff4238,0x10);
            DAT_03ff422c = iVar3 + DAT_03ff4244;
            if (DAT_03ff4240 < DAT_03ff422c) {
              DAT_03ff4228 =
                   0x40000000 /
                   ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
            }
            else {
              DAT_03ff4228 = DAT_03ff423c;
            }
            return 0;
          }
        }
        else if (DAT_03ff4680 == 0x99) {
          DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
          DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
          DAT_03ff421f = (DAT_03ff4684 & 1) + DAT_03ff4683 * '\x02';
          iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                   DAT_03ff4238,0x10);
          DAT_03ff422c = iVar3 + DAT_03ff4244;
          if (DAT_03ff4240 < DAT_03ff422c) {
            DAT_03ff4228 =
                 0x40000000 /
                 ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            DAT_03ff4228 = DAT_03ff423c;
          }
          return 0;
        }
      }
      else {
        if (DAT_03ff4680 == 0xcb) {
          DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
          DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
          DAT_03ff4217 = DAT_03ff4683;
          DAT_03ff4218 = DAT_03ff4684;
          iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                   DAT_03ff4238,0x10);
          DAT_03ff422c = iVar3 + DAT_03ff4244;
          if (DAT_03ff4240 < DAT_03ff422c) {
            DAT_03ff4228 =
                 0x40000000 /
                 ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            DAT_03ff4228 = DAT_03ff423c;
          }
          return 0;
        }
        if ((DAT_03ff4680 < 0xcc) && (DAT_03ff4680 == 0xaa)) {
          DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
          DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
          DAT_03ff4221 = (DAT_03ff4684 & 1) + DAT_03ff4683 * '\x02';
          iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                   DAT_03ff4238,0x10);
          DAT_03ff422c = iVar3 + DAT_03ff4244;
          if (DAT_03ff4240 < DAT_03ff422c) {
            DAT_03ff4228 =
                 0x40000000 /
                 ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            DAT_03ff4228 = DAT_03ff423c;
          }
          return 0;
        }
      }
    }
    else {
      if (DAT_03ff4680 == 0xf8) {
        DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
        DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
        uVar2 = (ushort)DAT_03ff4683;
        bVar1 = DAT_03ff4684 >> 6;
        DAT_03ff4213 = (DAT_03ff4684 & 8) == 8;
        DAT_03ff4215 = (DAT_03ff4684 & 4) == 4;
        DAT_03ff4223 = DAT_03ff4684 & 3;
        iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                 DAT_03ff4238,0x10);
        DAT_03ff422c = iVar3 + DAT_03ff4244;
        if (DAT_03ff4240 < DAT_03ff422c) {
          DAT_03ff4228 =
               0x40000000 /
               ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
        }
        else {
          DAT_03ff4228 = DAT_03ff423c;
        }
        DAT_03ff4226 = (uVar2 * 2 + (ushort)bVar1 & 0xff) * 10 + -500;
        return 0;
      }
      if (DAT_03ff4680 < 0xf9) {
        if (DAT_03ff4680 == 0xe6) {
          DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
          DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
          uVar2 = (ushort)DAT_03ff4683;
          bVar1 = DAT_03ff4684 >> 6;
          DAT_03ff4211 = (DAT_03ff4684 & 2) == 2;
          DAT_03ff4216 = (DAT_03ff4684 & 1) == 1;
          iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                   DAT_03ff4238,0x10);
          DAT_03ff422c = iVar3 + DAT_03ff4244;
          if (DAT_03ff4240 < DAT_03ff422c) {
            DAT_03ff4228 =
                 0x40000000 /
                 ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            DAT_03ff4228 = DAT_03ff423c;
          }
          DAT_03ff4224 = (uVar2 * 2 + (ushort)bVar1 & 0xff) * 10 + -500;
          return 0;
        }
      }
      else if (DAT_03ff4680 == 0xff) {
        DAT_03ff4214 = (DAT_03ff4682 & 2) == 2;
        DAT_03ff4212 = (DAT_03ff4682 & 1) == 1;
        DAT_03ff4222 = (DAT_03ff4684 & 1) + DAT_03ff4683 * '\x02';
        iVar3 = FUN_0006852e((uint)DAT_03ff4681 * 8 + (uint)(DAT_03ff4682 >> 4),
                                 DAT_03ff4238,0x10);
        DAT_03ff422c = iVar3 + DAT_03ff4244;
        if (DAT_03ff4240 < DAT_03ff422c) {
          DAT_03ff4228 =
               0x40000000 /
               ((int)(DAT_03ff422c + ((uint)(DAT_03ff422c >> 0x1f) >> 0x1e)) >> 2);
        }
        else {
          DAT_03ff4228 = DAT_03ff423c;
        }
        return 0;
      }
    }
  }
  DAT_03ff4230 = DAT_03ff4230 + '\x01';
  return 1;
}

/* ---- uart2_monitor_handler at 0x2fcf8, called by: FUN_000488f0 */
/* [verified] UARTC2 memory-read diagnostic protocol */

void uart2_monitor_handler(void)

{
  byte bVar1;
  undefined4 uVar2;
  byte bVar3;
  
  bVar3 = DAT_fffffa26;
  bVar1 = DAT_fffffa24;
  if (((bVar1 & 4) == 0) && (bVar1 = DAT_fffffa20, (bVar1 & 4) != 0)) {
    bVar1 = DAT_fffffa20;
    DAT_fffffa20 = bVar1 & 0xdf;
    bVar1 = DAT_fffffa20;
    DAT_fffffa20 = bVar1 & 0xbf;
    bVar1 = DAT_fffffa20;
    DAT_fffffa20 = bVar1 & 0xfb;
    bVar1 = DAT_fffffa20;
    DAT_fffffa20 = bVar1 | 0x20;
    bVar1 = DAT_fffffa20;
    DAT_fffffa20 = bVar1 | 0x40;
    DAT_03ff6080 = (byte *)(uint)bVar3;
  }
  else {
    DAT_03ff6080 = (byte *)((uint)DAT_03ff6080 | (int)(uint)bVar3 << 8);
    bVar3 = DAT_fffffa20;
    DAT_fffffa20 = bVar3 & 0xdf;
    bVar3 = DAT_fffffa20;
    DAT_fffffa20 = bVar3 & 0xbf;
    bVar3 = DAT_fffffa20;
    DAT_fffffa20 = bVar3 | 4;
    bVar3 = DAT_fffffa20;
    DAT_fffffa20 = bVar3 | 0x20;
    bVar3 = DAT_fffffa20;
    DAT_fffffa20 = bVar3 | 0x40;
    if (DAT_03ff6080 == (byte *)0x0) {
      if (DAT_03ff607f == '\0') {
        DAT_03ff607f = '\x01';
        bVar3 = DAT_03ff607c;
      }
      else if (DAT_03ff607f == '\x01') {
        DAT_03ff607f = '\x02';
        bVar3 = DAT_03ff607d;
      }
      else if (DAT_03ff607f == '\x02') {
        DAT_03ff607f = '\x03';
        bVar3 = DAT_03ff607e;
      }
      else {
        bVar3 = 0;
      }
    }
    else if ((DAT_03ff6080 < (byte *)0x4000) || ((byte *)0xbffc < DAT_03ff6080)) {
      bVar3 = 0xff;
      DAT_03ff607c = 0xff;
      DAT_03ff607d = 0xff;
      DAT_03ff607e = 0xff;
      DAT_03ff607f = '\0';
    }
    else {
      DAT_03ff6080 = (byte *)((uint)DAT_03ff6080 | 0x3ff0000);
      uVar2 = FUN_00068a90(10);
      bVar3 = *DAT_03ff6080;
      DAT_03ff607c = DAT_03ff6080[1];
      DAT_03ff607d = DAT_03ff6080[2];
      DAT_03ff607e = DAT_03ff6080[3];
      FUN_00068a90(uVar2);
      DAT_03ff607f = '\0';
    }
  }
  DAT_fffffa28 = bVar3;
  return;
}

/* ---- hardware_init_inf at 0x41524, called by: FUN_00067e70, app_main_inf */
/* WARNING: Removing unreachable block (ram,0x0004380c) */
/* WARNING: Removing unreachable block (ram,0x00043314) */
/* WARNING: Removing unreachable block (ram,0x00042094) */
/* WARNING: Removing unreachable block (ram,0x00041738) */
/* WARNING: Removing unreachable block (ram,0x00041c2c) */
/* WARNING: Removing unreachable block (ram,0x00042458) */
/* WARNING: Removing unreachable block (ram,0x00043514) */
/* WARNING: Removing unreachable block (ram,0x00041940) */
/* [inferred] peripheral set-up, called once at start */

void hardware_init_inf(void)

{
  bool bVar1;
  bool bVar2;
  ushort uVar3;
  undefined2 uVar4;
  char cVar5;
  short sVar6;
  bool bVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  undefined4 uVar12;
  uint uVar13;
  byte *pbVar14;
  byte bVar15;
  uint uVar16;
  byte *pbVar17;
  int iVar18;
  byte bVar19;
  
  DAT_03ffbf7c = 1;
  if (DAT_03ffbf72 == '\0') {
    DAT_03ffbf6e = -0x2e;
    DAT_03ffbf72 = 1;
    bVar15 = DAT_fffff12e;
    DAT_fffff12e = bVar15 | 0x40;
    bVar15 = DAT_fffff166;
    DAT_fffff166 = bVar15 | 0x40;
    bVar15 = DAT_fffff16c;
    DAT_fffff16c = bVar15 | 0x40;
    bVar15 = DAT_fffff172;
    DAT_fffff172 = bVar15 | 0x40;
    bVar15 = DAT_fffff174;
    DAT_fffff174 = bVar15 | 0x40;
    bVar15 = DAT_fffff190;
    DAT_fffff190 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d2;
    DAT_fffff1d2 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d4;
    DAT_fffff1d4 = bVar15 | 0x40;
    bVar15 = DAT_fffff1dc;
    DAT_fffff1dc = bVar15 | 0x40;
    bVar15 = DAT_fffff1de;
    DAT_fffff1de = bVar15 | 0x40;
    bVar15 = DAT_fffff1e6;
    DAT_fffff1e6 = bVar15 | 0x40;
    bVar15 = DAT_fffff1e8;
    DAT_fffff1e8 = bVar15 | 0x40;
    bVar15 = DAT_fffff1ea;
    DAT_fffff1ea = bVar15 | 0x40;
    bVar15 = DAT_fffff1ec;
    DAT_fffff1ec = bVar15 | 0x40;
    bVar15 = DAT_fffff1ee;
    DAT_fffff1ee = bVar15 | 0x40;
    if ((DAT_03ffbf7b == 8) || (DAT_03ffbf7b == 4)) {
      bVar15 = DAT_fffff404;
      DAT_fffff404 = bVar15 | 1;
    }
    else {
      bVar15 = reg_fault_latch_inf;
      if (((int)(char)bVar15 & 0x80U) == 0) {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 & 0xfe;
      }
      else {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 | 1;
        DAT_03ffbf7b = 8;
      }
    }
    bVar15 = DAT_fffff424;
    DAT_fffff424 = bVar15 & 0xfe;
    bVar15 = DAT_fffff444;
    DAT_fffff444 = bVar15 & 0xfe;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff40c;
    DAT_fffff40c = bVar15 | 0xc;
    bVar15 = DAT_fffff44c;
    DAT_fffff44c = bVar15 & 0xf3;
    DAT_fffff400 = 0xff;
    DAT_fffffc40 = 0;
    DAT_fffff460 = 0;
    DAT_fffff7e0 = 0;
    DAT_fffff420 = 0xff;
    DAT_fffff440 = 0;
    DAT_fffff402 = 0xff;
    DAT_fffffc42 = 0;
    DAT_fffff462 = 0;
    DAT_fffff7e2 = 1;
    DAT_fffff422 = 0xff;
    DAT_fffff442 = 0;
    bVar15 = DAT_fffff404;
    DAT_fffff404 = bVar15 & 0xfd;
    DAT_fffffc44 = 0;
    DAT_fffff7e4 = 0;
    DAT_fffff424 = 0xf8;
    DAT_fffff444 = 0;
    DAT_fffff406 = 0xc0;
    DAT_fffffc46 = 0;
    DAT_fffff466 = 0;
    DAT_fffff7e6 = 0;
    DAT_fffff426 = 3;
    DAT_fffff446 = 0;
    DAT_fffff408 = 0xf2;
    DAT_fffffc48 = 0;
    DAT_fffff468 = 0;
    DAT_fffff428 = 0xf2;
    DAT_fffff448 = 0;
    DAT_fffff40a = 0xff;
    DAT_fffffc4a = 0;
    DAT_fffff46a = 0;
    DAT_fffff42a = 0xff;
    DAT_fffff44a = 0;
    DAT_fffff40c = 0xff;
    DAT_fffffc4c = 0;
    DAT_fffff46c = 0x2000;
    DAT_fffff42c = 0xfd;
    DAT_fffff44c = 0x23;
    uVar3 = DAT_fffff30e;
    DAT_fffff30e = uVar3 & 0xfe;
    uVar3 = DAT_fffff31e;
    DAT_fffff31e = uVar3 & 0xfe;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfe;
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfe;
    uVar3 = DAT_fffff34e;
    DAT_fffff34e = uVar3 & 0xfe;
    uVar3 = DAT_fffff35e;
    DAT_fffff35e = uVar3 & 0xfe;
    uVar3 = DAT_fffff36e;
    DAT_fffff36e = uVar3 & 0xfe;
    bVar15 = DAT_fffffdc0;
    DAT_fffffdc0 = bVar15 & 0xef;
    bVar15 = DAT_fffffdd0;
    DAT_fffffdd0 = bVar15 & 0xef;
    bVar15 = DAT_fffff540;
    DAT_fffff540 = bVar15 & 0x7f;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff600;
    DAT_fffff600 = bVar15 & 0x7f;
    bVar15 = DAT_fffff620;
    DAT_fffff620 = bVar15 & 0x7f;
    bVar15 = DAT_fffff640;
    DAT_fffff640 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6c0;
    DAT_fffff6c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6e0;
    DAT_fffff6e0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff780;
    iVar18 = 0;
    DAT_fffff780 = bVar15 & 0x7f;
    DAT_03fee050 = 0x7f;
    do {
      uVar3 = DAT_03fee050;
      if ((uVar3 & 7) == 0) {
        iVar18 = 0x960;
      }
      else {
        FUN_00068934(2);
      }
      iVar18 = iVar18 + 1;
    } while (iVar18 < 0x960);
    FUN_00068966();
  }
  DAT_03ffbf72 = 0;
  if (DAT_03ffbf6e == -0x2a) {
    DAT_03ffbf6f = '\0';
  }
  else {
    if (DAT_03ffbf70 == '\0') {
      DAT_fffff400 = 0xff;
      DAT_fffffc40 = 0;
      DAT_fffff460 = 0;
      DAT_fffff7e0 = 0;
      DAT_fffff420 = 0xff;
      DAT_fffff440 = 0;
      DAT_fffff402 = 0;
      DAT_fffffc42 = 0;
      DAT_fffff462 = 0;
      DAT_fffff7e2 = 1;
      DAT_fffff422 = 0xff;
      DAT_fffff442 = 0;
      bVar15 = DAT_fffff404;
      DAT_fffff404 = bVar15 & 5;
      bVar15 = DAT_fffff404;
      DAT_fffff404 = bVar15 | 1;
      DAT_fffffc44 = 0;
      DAT_fffff7e4 = 0;
      DAT_fffff424 = 0xfd;
      DAT_fffff444 = 0;
      DAT_fffff406 = 0;
      DAT_fffffc46 = 0;
      DAT_fffff466 = 0;
      DAT_fffff7e6 = 0;
      DAT_fffff426 = 3;
      DAT_fffff446 = 0;
      DAT_fffff408 = 0xf2;
      DAT_fffffc48 = 0;
      DAT_fffff468 = 0;
      DAT_fffff428 = 0xf2;
      DAT_fffff448 = 0;
      DAT_fffff40a = 0;
      DAT_fffffc4a = 0;
      DAT_fffff46a = 0;
      DAT_fffff42a = 0xff;
      DAT_fffff44a = 0;
      DAT_fffff40c = 0;
      DAT_fffffc4c = 0;
      DAT_fffff46c = 0x2000;
      DAT_fffff42c = 0xff;
      DAT_fffff44c = 0x20;
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    DAT_03ffbf6f = DAT_03ffbf6e;
    DAT_03ffbf70 = DAT_03ffbf70 + -1;
  }
  DAT_03ffbf6c = 1;
  DAT_fffff830 = 0;
  DAT_fffff82a = 4;
  bVar15 = DAT_fffffc44;
  DAT_fffffc44 = bVar15 & 0xf9;
  bVar15 = DAT_fffff424;
  DAT_fffff424 = bVar15 & 0xf9;
  bVar15 = DAT_fffff444;
  DAT_fffff444 = bVar15 & 0xf9;
  bVar15 = DAT_fffff42a;
  DAT_fffff42a = bVar15 | 0x40;
  bVar15 = DAT_fffff44a;
  DAT_fffff44a = bVar15 & 0xbf;
  bVar15 = DAT_fffff40c;
  DAT_fffff40c = bVar15 | 8;
  bVar15 = DAT_fffff42c;
  DAT_fffff42c = bVar15 & 0xf7 | 4;
  bVar15 = DAT_fffff44c;
  DAT_fffff44c = bVar15 & 0xf3;
  bVar15 = reg_pwm_output_enable_inf;
  DAT_03ffbf6e = DAT_03ffbf6f;
  if ((bVar15 & 0x40) == 0) {
    FUN_00038eb8();
    DAT_03ffbf78 = 0;
    DAT_03ffbf7a = 0;
    DAT_03ffbf7b = 1;
    bVar15 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar15 | 0x40;
    bVar15 = reg_pwm_output_enable_inf;
    if ((bVar15 & 0x40) == 0) {
      DAT_03ffbf6e = -0x24;
      DAT_03ffbf72 = 1;
      bVar15 = DAT_fffff12e;
      DAT_fffff12e = bVar15 | 0x40;
      bVar15 = DAT_fffff166;
      DAT_fffff166 = bVar15 | 0x40;
      bVar15 = DAT_fffff16c;
      DAT_fffff16c = bVar15 | 0x40;
      bVar15 = DAT_fffff172;
      DAT_fffff172 = bVar15 | 0x40;
      bVar15 = DAT_fffff174;
      DAT_fffff174 = bVar15 | 0x40;
      bVar15 = DAT_fffff190;
      DAT_fffff190 = bVar15 | 0x40;
      bVar15 = DAT_fffff1d2;
      DAT_fffff1d2 = bVar15 | 0x40;
      bVar15 = DAT_fffff1d4;
      DAT_fffff1d4 = bVar15 | 0x40;
      bVar15 = DAT_fffff1dc;
      DAT_fffff1dc = bVar15 | 0x40;
      bVar15 = DAT_fffff1de;
      DAT_fffff1de = bVar15 | 0x40;
      bVar15 = DAT_fffff1e6;
      DAT_fffff1e6 = bVar15 | 0x40;
      bVar15 = DAT_fffff1e8;
      DAT_fffff1e8 = bVar15 | 0x40;
      bVar15 = DAT_fffff1ea;
      DAT_fffff1ea = bVar15 | 0x40;
      bVar15 = DAT_fffff1ec;
      DAT_fffff1ec = bVar15 | 0x40;
      bVar15 = DAT_fffff1ee;
      DAT_fffff1ee = bVar15 | 0x40;
      bVar15 = reg_fault_latch_inf;
      if (((int)(char)bVar15 & 0x80U) == 0) {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 & 0xfe;
      }
      else {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 | 1;
        DAT_03ffbf7b = 8;
      }
      bVar15 = DAT_fffff424;
      DAT_fffff424 = bVar15 & 0xfe;
      bVar15 = DAT_fffff444;
      DAT_fffff444 = bVar15 & 0xfe;
      bVar15 = DAT_fffff5c0;
      DAT_fffff5c0 = bVar15 & 0x7f;
      __disable_irq();
      bVar15 = DAT_fffffa10;
      DAT_fffffa10 = bVar15 & 0xbf;
      __enable_irq();
      uVar3 = DAT_fffff33e;
      DAT_fffff33e = uVar3 & 0xfffe;
      __disable_irq();
      bVar15 = DAT_fffffa10;
      DAT_fffffa10 = bVar15 & 0xdf;
      __enable_irq();
      uVar3 = DAT_fffff32e;
      DAT_fffff32e = uVar3 & 0xfffe;
      bVar15 = DAT_fffff40c;
      DAT_fffff40c = bVar15 | 0xc;
      bVar15 = DAT_fffff44c;
      DAT_fffff44c = bVar15 & 0xf3;
      DAT_fffff400 = 0xff;
      DAT_fffffc40 = 0;
      DAT_fffff460 = 0;
      DAT_fffff7e0 = 0;
      DAT_fffff420 = 0xff;
      DAT_fffff440 = 0;
      DAT_fffff402 = 0xff;
      DAT_fffffc42 = 0;
      DAT_fffff462 = 0;
      DAT_fffff7e2 = 1;
      DAT_fffff422 = 0xff;
      DAT_fffff442 = 0;
      bVar15 = DAT_fffff404;
      DAT_fffff404 = bVar15 & 0xfd;
      DAT_fffffc44 = 0;
      DAT_fffff7e4 = 0;
      DAT_fffff424 = 0xf8;
      DAT_fffff444 = 0;
      DAT_fffff406 = 0xc0;
      DAT_fffffc46 = 0;
      DAT_fffff466 = 0;
      DAT_fffff7e6 = 0;
      DAT_fffff426 = 3;
      DAT_fffff446 = 0;
      DAT_fffff408 = 0xf2;
      DAT_fffffc48 = 0;
      DAT_fffff468 = 0;
      DAT_fffff428 = 0xf2;
      DAT_fffff448 = 0;
      DAT_fffff40a = 0xff;
      DAT_fffffc4a = 0;
      DAT_fffff46a = 0;
      DAT_fffff42a = 0xff;
      DAT_fffff44a = 0;
      DAT_fffff40c = 0xff;
      DAT_fffffc4c = 0;
      DAT_fffff46c = 0x2000;
      DAT_fffff42c = 0xfd;
      DAT_fffff44c = 0x23;
      uVar3 = DAT_fffff30e;
      DAT_fffff30e = uVar3 & 0xfe;
      uVar3 = DAT_fffff31e;
      DAT_fffff31e = uVar3 & 0xfe;
      uVar3 = DAT_fffff32e;
      DAT_fffff32e = uVar3 & 0xfe;
      uVar3 = DAT_fffff33e;
      DAT_fffff33e = uVar3 & 0xfe;
      uVar3 = DAT_fffff34e;
      DAT_fffff34e = uVar3 & 0xfe;
      uVar3 = DAT_fffff35e;
      DAT_fffff35e = uVar3 & 0xfe;
      uVar3 = DAT_fffff36e;
      DAT_fffff36e = uVar3 & 0xfe;
      bVar15 = DAT_fffffdc0;
      DAT_fffffdc0 = bVar15 & 0xef;
      bVar15 = DAT_fffffdd0;
      DAT_fffffdd0 = bVar15 & 0xef;
      bVar15 = DAT_fffff540;
      DAT_fffff540 = bVar15 & 0x7f;
      bVar15 = DAT_fffff5c0;
      DAT_fffff5c0 = bVar15 & 0x7f;
      bVar15 = DAT_fffff600;
      DAT_fffff600 = bVar15 & 0x7f;
      bVar15 = DAT_fffff620;
      DAT_fffff620 = bVar15 & 0x7f;
      bVar15 = DAT_fffff640;
      DAT_fffff640 = bVar15 & 0x7f;
      bVar15 = DAT_fffff6c0;
      DAT_fffff6c0 = bVar15 & 0x7f;
      bVar15 = DAT_fffff6e0;
      DAT_fffff6e0 = bVar15 & 0x7f;
      bVar15 = DAT_fffff780;
      iVar18 = 0;
      DAT_fffff780 = bVar15 & 0x7f;
      DAT_03fee050 = 0x7f;
      do {
        uVar3 = DAT_03fee050;
        if ((uVar3 & 7) == 0) {
          iVar18 = 0x960;
        }
        else {
          FUN_00068934(2);
        }
        iVar18 = iVar18 + 1;
      } while (iVar18 < 0x960);
      FUN_00068966();
    }
  }
  FUN_0003f948();
  uVar12 = FUN_000688b0();
  DAT_03ff5cd8 = FUN_000688b8();
  DAT_03ff5cd4 = uVar12;
  FUN_000689ba(uVar12,DAT_03ff5cd8,1);
  uVar12 = FUN_0006877c();
  DAT_03ff5cd8 = FUN_000687b0();
  DAT_03ff5cd4 = uVar12;
  FUN_000689ba(uVar12,DAT_03ff5cd8,0);
  FUN_00068a4e();
  uVar3 = DAT_fffff30e;
  DAT_fffff30e = uVar3 & 0xfe;
  uVar3 = DAT_fffff31e;
  DAT_fffff31e = uVar3 & 0xfe;
  uVar3 = DAT_fffff32e;
  DAT_fffff32e = uVar3 & 0xfe;
  uVar3 = DAT_fffff33e;
  DAT_fffff33e = uVar3 & 0xfe;
  uVar3 = DAT_fffff34e;
  DAT_fffff34e = uVar3 & 0xfe;
  uVar3 = DAT_fffff35e;
  DAT_fffff35e = uVar3 & 0xfe;
  uVar3 = DAT_fffff36e;
  DAT_fffff36e = uVar3 & 0xfe;
  DAT_03ff5d50 = 'Z';
  DAT_fffffa18._0_1_ = 0;
  DAT_fffff326 = 0xffffa18;
  DAT_fffff32a = 0x83ff5d50;
  DAT_fffff324 = 1;
  DAT_fffff322 = 0x28;
  DAT_fffff320 = 0;
  DAT_fffff32e = 1;
  uVar3 = DAT_fffff32e;
  DAT_fffff32e = uVar3 | 2;
  FUN_00068934(7);
  cVar5 = DAT_fffffa18._0_1_;
  if (DAT_03ff5d50 != cVar5) {
    DAT_03ffbf6e = -0x26;
    DAT_03ffbf72 = 1;
    bVar15 = DAT_fffff12e;
    DAT_fffff12e = bVar15 | 0x40;
    bVar15 = DAT_fffff166;
    DAT_fffff166 = bVar15 | 0x40;
    bVar15 = DAT_fffff16c;
    DAT_fffff16c = bVar15 | 0x40;
    bVar15 = DAT_fffff172;
    DAT_fffff172 = bVar15 | 0x40;
    bVar15 = DAT_fffff174;
    DAT_fffff174 = bVar15 | 0x40;
    bVar15 = DAT_fffff190;
    DAT_fffff190 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d2;
    DAT_fffff1d2 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d4;
    DAT_fffff1d4 = bVar15 | 0x40;
    bVar15 = DAT_fffff1dc;
    DAT_fffff1dc = bVar15 | 0x40;
    bVar15 = DAT_fffff1de;
    DAT_fffff1de = bVar15 | 0x40;
    bVar15 = DAT_fffff1e6;
    DAT_fffff1e6 = bVar15 | 0x40;
    bVar15 = DAT_fffff1e8;
    DAT_fffff1e8 = bVar15 | 0x40;
    bVar15 = DAT_fffff1ea;
    DAT_fffff1ea = bVar15 | 0x40;
    bVar15 = DAT_fffff1ec;
    DAT_fffff1ec = bVar15 | 0x40;
    bVar15 = DAT_fffff1ee;
    DAT_fffff1ee = bVar15 | 0x40;
    if ((DAT_03ffbf7b == 8) || (DAT_03ffbf7b == 4)) {
      bVar15 = DAT_fffff404;
      DAT_fffff404 = bVar15 | 1;
    }
    else {
      bVar15 = reg_fault_latch_inf;
      if (((int)(char)bVar15 & 0x80U) == 0) {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 & 0xfe;
      }
      else {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 | 1;
        DAT_03ffbf7b = 8;
      }
    }
    bVar15 = DAT_fffff424;
    DAT_fffff424 = bVar15 & 0xfe;
    bVar15 = DAT_fffff444;
    DAT_fffff444 = bVar15 & 0xfe;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff40c;
    DAT_fffff40c = bVar15 | 0xc;
    bVar15 = DAT_fffff44c;
    DAT_fffff44c = bVar15 & 0xf3;
    DAT_fffff400 = 0xff;
    DAT_fffffc40 = 0;
    DAT_fffff460 = 0;
    DAT_fffff7e0 = 0;
    DAT_fffff420 = 0xff;
    DAT_fffff440 = 0;
    DAT_fffff402 = 0xff;
    DAT_fffffc42 = 0;
    DAT_fffff462 = 0;
    DAT_fffff7e2 = 1;
    DAT_fffff422 = 0xff;
    DAT_fffff442 = 0;
    bVar15 = DAT_fffff404;
    DAT_fffff404 = bVar15 & 0xfd;
    DAT_fffffc44 = 0;
    DAT_fffff7e4 = 0;
    DAT_fffff424 = 0xf8;
    DAT_fffff444 = 0;
    DAT_fffff406 = 0xc0;
    DAT_fffffc46 = 0;
    DAT_fffff466 = 0;
    DAT_fffff7e6 = 0;
    DAT_fffff426 = 3;
    DAT_fffff446 = 0;
    DAT_fffff408 = 0xf2;
    DAT_fffffc48 = 0;
    DAT_fffff468 = 0;
    DAT_fffff428 = 0xf2;
    DAT_fffff448 = 0;
    DAT_fffff40a = 0xff;
    DAT_fffffc4a = 0;
    DAT_fffff46a = 0;
    DAT_fffff42a = 0xff;
    DAT_fffff44a = 0;
    DAT_fffff40c = 0xff;
    DAT_fffffc4c = 0;
    DAT_fffff46c = 0x2000;
    DAT_fffff42c = 0xfd;
    DAT_fffff44c = 0x23;
    uVar3 = DAT_fffff30e;
    DAT_fffff30e = uVar3 & 0xfe;
    uVar3 = DAT_fffff31e;
    DAT_fffff31e = uVar3 & 0xfe;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfe;
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfe;
    uVar3 = DAT_fffff34e;
    DAT_fffff34e = uVar3 & 0xfe;
    uVar3 = DAT_fffff35e;
    DAT_fffff35e = uVar3 & 0xfe;
    uVar3 = DAT_fffff36e;
    DAT_fffff36e = uVar3 & 0xfe;
    bVar15 = DAT_fffffdc0;
    DAT_fffffdc0 = bVar15 & 0xef;
    bVar15 = DAT_fffffdd0;
    DAT_fffffdd0 = bVar15 & 0xef;
    bVar15 = DAT_fffff540;
    DAT_fffff540 = bVar15 & 0x7f;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff600;
    DAT_fffff600 = bVar15 & 0x7f;
    bVar15 = DAT_fffff620;
    DAT_fffff620 = bVar15 & 0x7f;
    bVar15 = DAT_fffff640;
    DAT_fffff640 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6c0;
    DAT_fffff6c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6e0;
    DAT_fffff6e0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff780;
    iVar18 = 0;
    DAT_fffff780 = bVar15 & 0x7f;
    DAT_03fee050 = 0x7f;
    do {
      uVar3 = DAT_03fee050;
      if ((uVar3 & 7) == 0) {
        iVar18 = 0x960;
      }
      else {
        FUN_00068934(2);
      }
      iVar18 = iVar18 + 1;
    } while (iVar18 < 0x960);
    FUN_00068966();
  }
  DAT_fffffa18._0_1_ = 0xa5;
  DAT_03ff5d51 = '\0';
  DAT_fffff336 = 0x83ff5d51;
  DAT_fffff33a = 0xffffa18;
  DAT_fffff334 = 1;
  DAT_fffff332 = 0x28;
  DAT_fffff330 = 0;
  DAT_fffff33e = 1;
  uVar3 = DAT_fffff33e;
  DAT_fffff33e = uVar3 | 2;
  FUN_00068934(7);
  cVar5 = DAT_fffffa18._0_1_;
  if (cVar5 != DAT_03ff5d51) {
    DAT_03ffbf6e = -0x26;
    DAT_03ffbf72 = 1;
    bVar15 = DAT_fffff12e;
    DAT_fffff12e = bVar15 | 0x40;
    bVar15 = DAT_fffff166;
    DAT_fffff166 = bVar15 | 0x40;
    bVar15 = DAT_fffff16c;
    DAT_fffff16c = bVar15 | 0x40;
    bVar15 = DAT_fffff172;
    DAT_fffff172 = bVar15 | 0x40;
    bVar15 = DAT_fffff174;
    DAT_fffff174 = bVar15 | 0x40;
    bVar15 = DAT_fffff190;
    DAT_fffff190 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d2;
    DAT_fffff1d2 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d4;
    DAT_fffff1d4 = bVar15 | 0x40;
    bVar15 = DAT_fffff1dc;
    DAT_fffff1dc = bVar15 | 0x40;
    bVar15 = DAT_fffff1de;
    DAT_fffff1de = bVar15 | 0x40;
    bVar15 = DAT_fffff1e6;
    DAT_fffff1e6 = bVar15 | 0x40;
    bVar15 = DAT_fffff1e8;
    DAT_fffff1e8 = bVar15 | 0x40;
    bVar15 = DAT_fffff1ea;
    DAT_fffff1ea = bVar15 | 0x40;
    bVar15 = DAT_fffff1ec;
    DAT_fffff1ec = bVar15 | 0x40;
    bVar15 = DAT_fffff1ee;
    DAT_fffff1ee = bVar15 | 0x40;
    if ((DAT_03ffbf7b == 8) || (DAT_03ffbf7b == 4)) {
      bVar15 = DAT_fffff404;
      DAT_fffff404 = bVar15 | 1;
    }
    else {
      bVar15 = reg_fault_latch_inf;
      if (((int)(char)bVar15 & 0x80U) == 0) {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 & 0xfe;
      }
      else {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 | 1;
        DAT_03ffbf7b = 8;
      }
    }
    bVar15 = DAT_fffff424;
    DAT_fffff424 = bVar15 & 0xfe;
    bVar15 = DAT_fffff444;
    DAT_fffff444 = bVar15 & 0xfe;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff40c;
    DAT_fffff40c = bVar15 | 0xc;
    bVar15 = DAT_fffff44c;
    DAT_fffff44c = bVar15 & 0xf3;
    DAT_fffff400 = 0xff;
    DAT_fffffc40 = 0;
    DAT_fffff460 = 0;
    DAT_fffff7e0 = 0;
    DAT_fffff420 = 0xff;
    DAT_fffff440 = 0;
    DAT_fffff402 = 0xff;
    DAT_fffffc42 = 0;
    DAT_fffff462 = 0;
    DAT_fffff7e2 = 1;
    DAT_fffff422 = 0xff;
    DAT_fffff442 = 0;
    bVar15 = DAT_fffff404;
    DAT_fffff404 = bVar15 & 0xfd;
    DAT_fffffc44 = 0;
    DAT_fffff7e4 = 0;
    DAT_fffff424 = 0xf8;
    DAT_fffff444 = 0;
    DAT_fffff406 = 0xc0;
    DAT_fffffc46 = 0;
    DAT_fffff466 = 0;
    DAT_fffff7e6 = 0;
    DAT_fffff426 = 3;
    DAT_fffff446 = 0;
    DAT_fffff408 = 0xf2;
    DAT_fffffc48 = 0;
    DAT_fffff468 = 0;
    DAT_fffff428 = 0xf2;
    DAT_fffff448 = 0;
    DAT_fffff40a = 0xff;
    DAT_fffffc4a = 0;
    DAT_fffff46a = 0;
    DAT_fffff42a = 0xff;
    DAT_fffff44a = 0;
    DAT_fffff40c = 0xff;
    DAT_fffffc4c = 0;
    DAT_fffff46c = 0x2000;
    DAT_fffff42c = 0xfd;
    DAT_fffff44c = 0x23;
    uVar3 = DAT_fffff30e;
    DAT_fffff30e = uVar3 & 0xfe;
    uVar3 = DAT_fffff31e;
    DAT_fffff31e = uVar3 & 0xfe;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfe;
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfe;
    uVar3 = DAT_fffff34e;
    DAT_fffff34e = uVar3 & 0xfe;
    uVar3 = DAT_fffff35e;
    DAT_fffff35e = uVar3 & 0xfe;
    uVar3 = DAT_fffff36e;
    DAT_fffff36e = uVar3 & 0xfe;
    bVar15 = DAT_fffffdc0;
    DAT_fffffdc0 = bVar15 & 0xef;
    bVar15 = DAT_fffffdd0;
    DAT_fffffdd0 = bVar15 & 0xef;
    bVar15 = DAT_fffff540;
    DAT_fffff540 = bVar15 & 0x7f;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff600;
    DAT_fffff600 = bVar15 & 0x7f;
    bVar15 = DAT_fffff620;
    DAT_fffff620 = bVar15 & 0x7f;
    bVar15 = DAT_fffff640;
    DAT_fffff640 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6c0;
    DAT_fffff6c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6e0;
    DAT_fffff6e0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff780;
    iVar18 = 0;
    DAT_fffff780 = bVar15 & 0x7f;
    DAT_03fee050 = 0x7f;
    do {
      uVar3 = DAT_03fee050;
      if ((uVar3 & 7) == 0) {
        iVar18 = 0x960;
      }
      else {
        FUN_00068934(2);
      }
      iVar18 = iVar18 + 1;
    } while (iVar18 < 0x960);
    FUN_00068966();
  }
  uVar3 = DAT_fffff30e;
  DAT_fffff30e = uVar3 & 0xfe;
  uVar3 = DAT_fffff31e;
  DAT_fffff31e = uVar3 & 0xfe;
  uVar3 = DAT_fffff32e;
  DAT_fffff32e = uVar3 & 0xfe;
  uVar3 = DAT_fffff33e;
  DAT_fffff33e = uVar3 & 0xfe;
  uVar3 = DAT_fffff34e;
  DAT_fffff34e = uVar3 & 0xfe;
  uVar3 = DAT_fffff35e;
  DAT_fffff35e = uVar3 & 0xfe;
  uVar3 = DAT_fffff36e;
  DAT_fffff36e = uVar3 & 0xfe;
  if (DAT_03ffbf7b == 1) {
    uVar12 = FUN_00068a90(10);
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    DAT_fffff5c0 = 0x17;
    DAT_fffff5c1 = 3;
    DAT_fffff5c2 = 0xc;
    DAT_fffff5c4 = 0;
    DAT_fffff5c5 = 0;
    DAT_fffff5c6 = 0;
    DAT_fffff5ca = 0;
    DAT_fffff5e0 = 0;
    DAT_fffff5e2 = 0;
    DAT_fffff5c8 = 0;
    DAT_fffff5c9 = 0;
    DAT_fffff5e4 = 0;
    DAT_fffff5c7 = 0;
    DAT_fffff5d6 = 0;
    DAT_fffff5d4 = 0;
    DAT_fffff5ce = 0;
    DAT_fffff5cc = 0;
    DAT_fffff5dc = 0;
    DAT_fffff5da = 0;
    DAT_fffff5d2 = 0;
    DAT_fffff5d0 = 0;
    bVar15 = DAT_fffff14a;
    DAT_fffff14a = bVar15 & 0x7f;
    DAT_fffff5d8 = 8000;
    DAT_fffff5de = 0;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 | 0x80;
    bVar15 = DAT_fffff5c1;
    DAT_fffff5c1 = bVar15 | 0x40;
    DAT_03ffbf7b = 1;
    FUN_00068a90(uVar12);
    iVar18 = 0;
    do {
      bVar15 = DAT_fffff14a;
      if ((bVar15 & 0x80) != 0) break;
      FUN_00068934(0xe);
      iVar18 = iVar18 + 1;
    } while (iVar18 < 10);
    uVar12 = FUN_00068a90(10);
    bVar15 = DAT_fffff444;
    DAT_fffff444 = bVar15 | 1;
    FUN_00068a90(uVar12);
  }
  else {
    uVar12 = FUN_00068a90(10);
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff404;
    DAT_fffff404 = bVar15 | 1;
    bVar15 = DAT_fffffc44;
    DAT_fffffc44 = bVar15 & 0xfe;
    bVar15 = DAT_fffff444;
    DAT_fffff444 = bVar15 & 0xfe;
    uVar3 = DAT_fffff7e4;
    DAT_fffff7e4 = uVar3 & 0xfefe;
    bVar15 = DAT_fffff424;
    DAT_fffff424 = bVar15 & 0xfe;
    if (DAT_03ffbf7b != 8) {
      DAT_03ffbf7b = 4;
    }
    FUN_00068a90(uVar12);
  }
  DAT_03ff4016 = 0;
  DAT_03ff40b2 = 0;
  DAT_03ff40b3 = 4;
  __disable_irq();
  bVar15 = DAT_fffffa10;
  DAT_fffffa10 = bVar15 & 0xbf;
  __enable_irq();
  uVar3 = DAT_fffff33e;
  DAT_fffff33e = uVar3 & 0xfffe;
  __disable_irq();
  bVar15 = DAT_fffffa10;
  DAT_fffffa10 = bVar15 & 0xdf;
  __enable_irq();
  uVar3 = DAT_fffff32e;
  DAT_fffff32e = uVar3 & 0xfffe;
  DAT_fffffa10 = 0x10;
  DAT_fffffa11 = 0x10;
  DAT_fffffa10 = 0x9e;
  DAT_fffffa12 = 0x33;
  DAT_fffffa13 = 0x14;
  DAT_fffffa1a = 0;
  DAT_fffffa14 = 0;
  bVar15 = DAT_fffff44c;
  DAT_fffff44c = bVar15 | 0xc;
  DAT_fffff32a = 0xffffa16;
  DAT_fffff322 = 0x20;
  DAT_fffff320 = 0x4d;
  DAT_fffff326 = 0x8fff4018;
  DAT_fffff324 = 0x94;
  uVar3 = DAT_fffff32e;
  DAT_fffff32e = uVar3 | 1;
  bVar15 = DAT_fffff1ce;
  DAT_fffff1ce = bVar15 & 0x7f;
  __disable_irq();
  bVar15 = DAT_fffffa10;
  DAT_fffffa10 = bVar15 | 0x20;
  __enable_irq();
  bVar15 = reg_fault_latch_inf;
  if ((bVar15 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar15 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar15 & 0xfd;
  }
  uVar3 = DAT_fffff710;
  iVar18 = uVar3 / 10 - (uint)DAT_03ffbf78;
  if (uVar3 / 10 < (uint)DAT_03ffbf78) {
    iVar18 = iVar18 + 0x1999;
  }
  if (799 < iVar18) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar3 = DAT_fffff33e;
    if (((uVar3 & 1) == 0) && (cVar5 = DAT_fffffa14, ((int)cVar5 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x40;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar3 = DAT_fffff710;
    DAT_03ffbf78 = uVar3 / 10;
  }
  bVar15 = DAT_fffffa14;
  bVar19 = (bVar15 & 1) != 0;
  if ((bVar15 & 4) != 0) {
    bVar19 = bVar19 | 2;
  }
  if ((bVar15 & 2) != 0) {
    bVar19 = bVar19 | 4;
  }
  if (bVar19 == 0) {
    if ((799 < iVar18) && (DAT_03ffbf7b != 8)) {
      uVar4 = DAT_fffff324;
      uVar3 = DAT_fffff32e;
      if ((uVar3 & 1) == 0) {
        uVar11 = 0x94;
      }
      else {
        uVar11 = 0x94 - (byte)uVar4 & 0xff;
      }
      if (4 < uVar11) {
        uVar11 = uVar11 - 1;
        bVar1 = false;
        uVar16 = uVar11 & 0xff;
        if (-1 < (int)uVar11) {
          do {
            pbVar17 = &DAT_03ff4018 + uVar11;
            if (0x7f < *pbVar17) {
              if (1 < (int)((uVar16 - uVar11) + 1)) {
                uVar13 = (uint)(byte)(&DAT_03ff4019)[uVar11];
                if (((uVar13 == 0x3c) || (uVar13 == 5)) &&
                   ((int)uVar13 <= (int)((uVar16 - uVar11) + 1))) {
                  bVar2 = false;
                  iVar18 = 0;
                  bVar15 = 0;
                  pbVar14 = pbVar17;
                  if (uVar13 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar15 = bVar15 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar18 = iVar18 + 1;
                    } while (iVar18 < (int)uVar13);
                  }
                  bVar7 = false;
                  if (((bVar15 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((*pbVar17 != DAT_03ff40b1) && (0x7f < *pbVar17)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar6 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar6 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar17;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar11];
                    DAT_03ff4016 = (short)uVar11 + (ushort)(byte)(&DAT_03ff4019)[uVar11];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar11];
                    bVar1 = true;
                  }
                }
              }
              uVar16 = uVar11 & 0xff;
            }
            uVar11 = uVar11 - 1;
          } while ((-1 < (int)uVar11) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff1ce;
    DAT_fffff1ce = bVar15 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 | 1;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  bVar15 = reg_pwm_output_enable_inf;
  if ((((bVar15 & 0x10) == 0) || (DAT_03ffa7fc != -0x55aa55ab)) || (DAT_03ffbf6e != '\0')) {
    DAT_03ffbf77 = '\0';
  }
  else {
    DAT_03ffbf77 = '\x01';
  }
  FUN_00040ab4();
  bVar15 = reg_fault_latch_inf;
  if ((bVar15 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar15 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar15 & 0xfd;
  }
  uVar3 = DAT_fffff710;
  iVar18 = uVar3 / 10 - (uint)DAT_03ffbf78;
  if (uVar3 / 10 < (uint)DAT_03ffbf78) {
    iVar18 = iVar18 + 0x1999;
  }
  if (799 < iVar18) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar3 = DAT_fffff33e;
    if (((uVar3 & 1) == 0) && (cVar5 = DAT_fffffa14, ((int)cVar5 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x40;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar3 = DAT_fffff710;
    DAT_03ffbf78 = uVar3 / 10;
  }
  bVar15 = DAT_fffffa14;
  bVar19 = (bVar15 & 1) != 0;
  if ((bVar15 & 4) != 0) {
    bVar19 = bVar19 | 2;
  }
  if ((bVar15 & 2) != 0) {
    bVar19 = bVar19 | 4;
  }
  if (bVar19 == 0) {
    if ((799 < iVar18) && (DAT_03ffbf7b != 8)) {
      uVar4 = DAT_fffff324;
      uVar3 = DAT_fffff32e;
      if ((uVar3 & 1) == 0) {
        uVar11 = 0x94;
      }
      else {
        uVar11 = 0x94 - (byte)uVar4 & 0xff;
      }
      bVar15 = (byte)DAT_03ff4016;
      if (4 < uVar11) {
        uVar11 = uVar11 - 1;
        bVar1 = false;
        uVar16 = uVar11 & 0xff;
        if ((int)(uint)bVar15 <= (int)uVar11) {
          do {
            pbVar17 = &DAT_03ff4018 + uVar11;
            if (0x7f < *pbVar17) {
              if (1 < (int)((uVar16 - uVar11) + 1)) {
                uVar13 = (uint)(byte)(&DAT_03ff4019)[uVar11];
                if (((uVar13 == 0x3c) || (uVar13 == 5)) &&
                   ((int)uVar13 <= (int)((uVar16 - uVar11) + 1))) {
                  bVar2 = false;
                  iVar18 = 0;
                  bVar19 = 0;
                  pbVar14 = pbVar17;
                  if (uVar13 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar19 = bVar19 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar18 = iVar18 + 1;
                    } while (iVar18 < (int)uVar13);
                  }
                  bVar7 = false;
                  if (((bVar19 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((DAT_03ff40b1 != *pbVar17) && (0x7f < *pbVar17)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar6 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar6 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar17;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar11];
                    DAT_03ff4016 = (short)uVar11 + (ushort)(byte)(&DAT_03ff4019)[uVar11];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar11];
                    bVar1 = true;
                  }
                }
              }
              uVar16 = uVar11 & 0xff;
            }
            uVar11 = uVar11 - 1;
          } while (((int)(uint)bVar15 <= (int)uVar11) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff1ce;
    DAT_fffff1ce = bVar15 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 | 1;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  FUN_000282d4();
  FUN_000411e0();
  DAT_fffff200 = 0x182;
  DAT_fffff240 = 0x182;
  DAT_fffff202 = 0x1c;
  DAT_fffff242 = 0x1c;
  DAT_fffff204 = 0x1e;
  DAT_fffff244 = 0x3e;
  DAT_fffff206 = 1;
  DAT_fffff246 = 1;
  uVar3 = DAT_fffff200;
  DAT_fffff200 = uVar3 | 0x8000;
  uVar3 = DAT_fffff240;
  DAT_fffff240 = uVar3 | 0x8000;
  DAT_fffff30e = 8;
  DAT_fffff306 = 0x8fff4000;
  DAT_fffff30a = 0xffff60e;
  DAT_fffff304 = 1;
  DAT_fffff302 = 0x68;
  DAT_fffff300 = 0x10;
  DAT_fffff31e = 8;
  DAT_fffff316 = 0x8fff4004;
  DAT_fffff31a = 0xffff60e;
  DAT_fffff314 = 1;
  DAT_fffff312 = 0x68;
  DAT_fffff310 = 0x27;
  DAT_fffff34e = 0;
  DAT_fffff346 = 0x8fff4008;
  DAT_fffff34a = 0xffffa06;
  DAT_fffff344 = 6;
  DAT_fffff342 = 0x20;
  DAT_fffff340 = 0x53;
  DAT_fffff352 = 0;
  DAT_fffff362 = 0;
  DAT_fffff35e = 0;
  DAT_fffff36e = 0;
  DAT_fffff350 = 0;
  DAT_fffff360 = 0;
  DAT_fffff3a0 = 0;
  DAT_fffffa20 = 0x10;
  DAT_fffffa21 = 2;
  DAT_fffffa20 = 0x9f;
  DAT_fffffa22 = 0x80;
  DAT_fffffa23 = 0x14;
  DAT_fffffa2a = 0;
  DAT_fffffa20 = 0xff;
  DAT_fffffa00 = 0x10;
  DAT_fffffa01 = 3;
  DAT_fffffa00 = 0x9e;
  DAT_fffffa02 = 0xc0;
  DAT_fffffa03 = 0x14;
  DAT_fffffa0a = 0;
  DAT_fffffa04 = 0;
  DAT_fffffa30 = 0;
  DAT_fffff900 = 0;
  DAT_fffff901 = 0;
  DAT_fffff902 = 0;
  bVar15 = DAT_fffff910;
  DAT_fffff910 = bVar15 & 0x7f;
  DAT_fffff910 = 0x20;
  DAT_fffff911 = 2;
  DAT_fffff912 = 5;
  bVar15 = reg_fault_latch_inf;
  if ((bVar15 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar15 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar15 & 0xfd;
  }
  uVar3 = DAT_fffff710;
  iVar18 = uVar3 / 10 - (uint)DAT_03ffbf78;
  if (uVar3 / 10 < (uint)DAT_03ffbf78) {
    iVar18 = iVar18 + 0x1999;
  }
  if (799 < iVar18) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar3 = DAT_fffff33e;
    if (((uVar3 & 1) == 0) && (cVar5 = DAT_fffffa14, ((int)cVar5 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x40;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar3 = DAT_fffff710;
    DAT_03ffbf78 = uVar3 / 10;
  }
  bVar15 = DAT_fffffa14;
  bVar19 = (bVar15 & 1) != 0;
  if ((bVar15 & 4) != 0) {
    bVar19 = bVar19 | 2;
  }
  if ((bVar15 & 2) != 0) {
    bVar19 = bVar19 | 4;
  }
  if (bVar19 == 0) {
    if ((799 < iVar18) && (DAT_03ffbf7b != 8)) {
      uVar4 = DAT_fffff324;
      uVar3 = DAT_fffff32e;
      if ((uVar3 & 1) == 0) {
        uVar11 = 0x94;
      }
      else {
        uVar11 = 0x94 - (byte)uVar4 & 0xff;
      }
      bVar15 = (byte)DAT_03ff4016;
      if (4 < uVar11) {
        uVar11 = uVar11 - 1;
        bVar1 = false;
        uVar16 = uVar11 & 0xff;
        if ((int)(uint)bVar15 <= (int)uVar11) {
          do {
            pbVar17 = &DAT_03ff4018 + uVar11;
            if (0x7f < *pbVar17) {
              if (1 < (int)((uVar16 - uVar11) + 1)) {
                uVar13 = (uint)(byte)(&DAT_03ff4019)[uVar11];
                if (((uVar13 == 0x3c) || (uVar13 == 5)) &&
                   ((int)uVar13 <= (int)((uVar16 - uVar11) + 1))) {
                  bVar2 = false;
                  iVar18 = 0;
                  bVar19 = 0;
                  pbVar14 = pbVar17;
                  if (uVar13 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar19 = bVar19 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar18 = iVar18 + 1;
                    } while (iVar18 < (int)uVar13);
                  }
                  bVar7 = false;
                  if (((bVar19 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((DAT_03ff40b1 != *pbVar17) && (0x7f < *pbVar17)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar6 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar6 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar17;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar11];
                    DAT_03ff4016 = (short)uVar11 + (ushort)(byte)(&DAT_03ff4019)[uVar11];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar11];
                    bVar1 = true;
                  }
                }
              }
              uVar16 = uVar11 & 0xff;
            }
            uVar11 = uVar11 - 1;
          } while (((int)(uint)bVar15 <= (int)uVar11) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff1ce;
    DAT_fffff1ce = bVar15 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 | 1;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  becm_uart_task();
  if (DAT_03ff5bf8 != '\0') {
    DAT_03ffbf6e = -0x3e;
    DAT_03ffbf72 = 1;
    bVar15 = DAT_fffff12e;
    DAT_fffff12e = bVar15 | 0x40;
    bVar15 = DAT_fffff166;
    DAT_fffff166 = bVar15 | 0x40;
    bVar15 = DAT_fffff16c;
    DAT_fffff16c = bVar15 | 0x40;
    bVar15 = DAT_fffff172;
    DAT_fffff172 = bVar15 | 0x40;
    bVar15 = DAT_fffff174;
    DAT_fffff174 = bVar15 | 0x40;
    bVar15 = DAT_fffff190;
    DAT_fffff190 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d2;
    DAT_fffff1d2 = bVar15 | 0x40;
    bVar15 = DAT_fffff1d4;
    DAT_fffff1d4 = bVar15 | 0x40;
    bVar15 = DAT_fffff1dc;
    DAT_fffff1dc = bVar15 | 0x40;
    bVar15 = DAT_fffff1de;
    DAT_fffff1de = bVar15 | 0x40;
    bVar15 = DAT_fffff1e6;
    DAT_fffff1e6 = bVar15 | 0x40;
    bVar15 = DAT_fffff1e8;
    DAT_fffff1e8 = bVar15 | 0x40;
    bVar15 = DAT_fffff1ea;
    DAT_fffff1ea = bVar15 | 0x40;
    bVar15 = DAT_fffff1ec;
    DAT_fffff1ec = bVar15 | 0x40;
    bVar15 = DAT_fffff1ee;
    DAT_fffff1ee = bVar15 | 0x40;
    if ((DAT_03ffbf7b == 8) || (DAT_03ffbf7b == 4)) {
      bVar15 = DAT_fffff404;
      DAT_fffff404 = bVar15 | 1;
    }
    else {
      bVar15 = reg_fault_latch_inf;
      if (((int)(char)bVar15 & 0x80U) == 0) {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 & 0xfe;
      }
      else {
        bVar15 = DAT_fffff404;
        DAT_fffff404 = bVar15 | 1;
        DAT_03ffbf7b = 8;
      }
    }
    bVar15 = DAT_fffff424;
    DAT_fffff424 = bVar15 & 0xfe;
    bVar15 = DAT_fffff444;
    DAT_fffff444 = bVar15 & 0xfe;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff40c;
    DAT_fffff40c = bVar15 | 0xc;
    bVar15 = DAT_fffff44c;
    DAT_fffff44c = bVar15 & 0xf3;
    DAT_fffff400 = 0xff;
    DAT_fffffc40 = 0;
    DAT_fffff460 = 0;
    DAT_fffff7e0 = 0;
    DAT_fffff420 = 0xff;
    DAT_fffff440 = 0;
    DAT_fffff402 = 0xff;
    DAT_fffffc42 = 0;
    DAT_fffff462 = 0;
    DAT_fffff7e2 = 1;
    DAT_fffff422 = 0xff;
    DAT_fffff442 = 0;
    bVar15 = DAT_fffff404;
    DAT_fffff404 = bVar15 & 0xfd;
    DAT_fffffc44 = 0;
    DAT_fffff7e4 = 0;
    DAT_fffff424 = 0xf8;
    DAT_fffff444 = 0;
    DAT_fffff406 = 0xc0;
    DAT_fffffc46 = 0;
    DAT_fffff466 = 0;
    DAT_fffff7e6 = 0;
    DAT_fffff426 = 3;
    DAT_fffff446 = 0;
    DAT_fffff408 = 0xf2;
    DAT_fffffc48 = 0;
    DAT_fffff468 = 0;
    DAT_fffff428 = 0xf2;
    DAT_fffff448 = 0;
    DAT_fffff40a = 0xff;
    DAT_fffffc4a = 0;
    DAT_fffff46a = 0;
    DAT_fffff42a = 0xff;
    DAT_fffff44a = 0;
    DAT_fffff40c = 0xff;
    DAT_fffffc4c = 0;
    DAT_fffff46c = 0x2000;
    DAT_fffff42c = 0xfd;
    DAT_fffff44c = 0x23;
    uVar3 = DAT_fffff30e;
    DAT_fffff30e = uVar3 & 0xfe;
    uVar3 = DAT_fffff31e;
    DAT_fffff31e = uVar3 & 0xfe;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfe;
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfe;
    uVar3 = DAT_fffff34e;
    DAT_fffff34e = uVar3 & 0xfe;
    uVar3 = DAT_fffff35e;
    DAT_fffff35e = uVar3 & 0xfe;
    uVar3 = DAT_fffff36e;
    DAT_fffff36e = uVar3 & 0xfe;
    bVar15 = DAT_fffffdc0;
    DAT_fffffdc0 = bVar15 & 0xef;
    bVar15 = DAT_fffffdd0;
    DAT_fffffdd0 = bVar15 & 0xef;
    bVar15 = DAT_fffff540;
    DAT_fffff540 = bVar15 & 0x7f;
    bVar15 = DAT_fffff5c0;
    DAT_fffff5c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff600;
    DAT_fffff600 = bVar15 & 0x7f;
    bVar15 = DAT_fffff620;
    DAT_fffff620 = bVar15 & 0x7f;
    bVar15 = DAT_fffff640;
    DAT_fffff640 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6c0;
    DAT_fffff6c0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff6e0;
    DAT_fffff6e0 = bVar15 & 0x7f;
    bVar15 = DAT_fffff780;
    iVar18 = 0;
    DAT_fffff780 = bVar15 & 0x7f;
    DAT_03fee050 = 0x7f;
    do {
      uVar3 = DAT_03fee050;
      if ((uVar3 & 7) == 0) {
        iVar18 = 0x960;
      }
      else {
        FUN_00068934(2);
      }
      iVar18 = iVar18 + 1;
    } while (iVar18 < 0x960);
    FUN_00068966();
  }
  FUN_0003f0f0();
  FUN_0003d13c();
  FUN_0003c98c();
  FUN_000411e0();
  DAT_fffff30e = 8;
  DAT_fffff306 = 0x8fff4000;
  DAT_fffff30a = 0xffff60e;
  DAT_fffff304 = 1;
  DAT_fffff302 = 0x68;
  DAT_fffff300 = 0x10;
  DAT_fffff31e = 8;
  DAT_fffff316 = 0x8fff4004;
  DAT_fffff31a = 0xffff60e;
  DAT_fffff314 = 1;
  DAT_fffff312 = 0x68;
  DAT_fffff310 = 0x27;
  DAT_fffff34e = 0;
  DAT_fffff346 = 0x8fff4008;
  DAT_fffff34a = 0xffffa06;
  DAT_fffff344 = 6;
  DAT_fffff342 = 0x20;
  DAT_fffff340 = 0x53;
  DAT_fffff352 = 0;
  DAT_fffff362 = 0;
  DAT_fffff35e = 0;
  DAT_fffff36e = 0;
  DAT_fffff350 = 0;
  DAT_fffff360 = 0;
  DAT_fffff3a0 = 0;
  DAT_fffff200 = 0x182;
  DAT_fffff240 = 0x182;
  DAT_fffff202 = 0x1c;
  DAT_fffff242 = 0x1c;
  DAT_fffff204 = 0x1e;
  DAT_fffff244 = 0x3e;
  DAT_fffff206 = 1;
  DAT_fffff246 = 1;
  uVar3 = DAT_fffff200;
  DAT_fffff200 = uVar3 | 0x8000;
  uVar3 = DAT_fffff240;
  DAT_fffff240 = uVar3 | 0x8000;
  DAT_fffff400 = 0xff;
  DAT_fffffc40 = 0;
  DAT_fffff460 = 0;
  DAT_fffff7e0 = 0;
  DAT_fffff420 = 1;
  DAT_fffff440 = 0;
  DAT_fffff402 = 0x8f;
  DAT_fffffc42 = 0;
  DAT_fffff462 = 0;
  DAT_fffff7e2 = 1;
  DAT_fffff422 = 0x83;
  DAT_fffff442 = 1;
  bVar15 = DAT_fffff404;
  DAT_fffff404 = bVar15 & 0xfd;
  bVar15 = DAT_fffffc44;
  DAT_fffffc44 = bVar15 & 0xfd;
  uVar3 = DAT_fffff7e4;
  DAT_fffff7e4 = uVar3 & 0xfdfd;
  bVar15 = DAT_fffff424;
  DAT_fffff424 = bVar15 & 0xfd;
  bVar15 = DAT_fffff444;
  DAT_fffff444 = bVar15 & 0xfd;
  DAT_fffff406 = 0;
  DAT_fffffc46 = 0;
  DAT_fffff466 = 0;
  DAT_fffff7e6 = 0;
  DAT_fffff426 = 3;
  DAT_fffff446 = 3;
  DAT_fffff408 = 0xf2;
  DAT_fffffc48 = 0;
  DAT_fffff468 = 0;
  DAT_fffff428 = 0xf2;
  DAT_fffff448 = 0;
  DAT_fffff40a = 0x9f;
  DAT_fffffc4a = 0;
  DAT_fffff46a = 0xc;
  DAT_fffff42a = 0x65;
  DAT_fffff44a = 0xbd;
  DAT_fffff40c = 0x4a;
  DAT_fffff42c = 0xa5;
  DAT_fffff44c = 0x2f;
  DAT_fffffb40 = 0x3333;
  DAT_fffffb42 = 0x3f3f;
  DAT_fffffb44 = 0x3f3f;
  DAT_fffffb46 = 0xff;
  DAT_fffffb48 = 0xff;
  DAT_fffffb4a = 0xff;
  DAT_fffffb4c = 0xff;
  DAT_fffffc52 = 0;
  DAT_fffffc50 = 0;
  DAT_fffff3dd = 1;
  bVar15 = reg_fault_latch_inf;
  if ((bVar15 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar15 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar15 & 0xfd;
  }
  uVar3 = DAT_fffff710;
  iVar18 = uVar3 / 10 - (uint)DAT_03ffbf78;
  if (uVar3 / 10 < (uint)DAT_03ffbf78) {
    iVar18 = iVar18 + 0x1999;
  }
  if (799 < iVar18) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar3 = DAT_fffff33e;
    if (((uVar3 & 1) == 0) && (cVar5 = DAT_fffffa14, ((int)cVar5 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x40;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar3 = DAT_fffff710;
    DAT_03ffbf78 = uVar3 / 10;
  }
  bVar15 = DAT_fffffa14;
  bVar19 = (bVar15 & 1) != 0;
  if ((bVar15 & 4) != 0) {
    bVar19 = bVar19 | 2;
  }
  if ((bVar15 & 2) != 0) {
    bVar19 = bVar19 | 4;
  }
  if (bVar19 == 0) {
    if ((799 < iVar18) && (DAT_03ffbf7b != 8)) {
      uVar4 = DAT_fffff324;
      uVar3 = DAT_fffff32e;
      if ((uVar3 & 1) == 0) {
        uVar11 = 0x94;
      }
      else {
        uVar11 = 0x94 - (byte)uVar4 & 0xff;
      }
      bVar15 = (byte)DAT_03ff4016;
      if (4 < uVar11) {
        uVar11 = uVar11 - 1;
        bVar1 = false;
        uVar16 = uVar11 & 0xff;
        if ((int)(uint)bVar15 <= (int)uVar11) {
          do {
            pbVar17 = &DAT_03ff4018 + uVar11;
            if (0x7f < *pbVar17) {
              if (1 < (int)((uVar16 - uVar11) + 1)) {
                uVar13 = (uint)(byte)(&DAT_03ff4019)[uVar11];
                if (((uVar13 == 0x3c) || (uVar13 == 5)) &&
                   ((int)uVar13 <= (int)((uVar16 - uVar11) + 1))) {
                  bVar2 = false;
                  iVar18 = 0;
                  bVar19 = 0;
                  pbVar14 = pbVar17;
                  if (uVar13 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar19 = bVar19 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar18 = iVar18 + 1;
                    } while (iVar18 < (int)uVar13);
                  }
                  bVar7 = false;
                  if (((bVar19 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((DAT_03ff40b1 != *pbVar17) && (0x7f < *pbVar17)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar6 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar6 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar17;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar11];
                    DAT_03ff4016 = (short)uVar11 + (ushort)(byte)(&DAT_03ff4019)[uVar11];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar11];
                    bVar1 = true;
                  }
                }
              }
              uVar16 = uVar11 & 0xff;
            }
            uVar11 = uVar11 - 1;
          } while (((int)(uint)bVar15 <= (int)uVar11) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff1ce;
    DAT_fffff1ce = bVar15 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 | 1;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  DAT_03ffbf76 = 0;
  DAT_03ff47f2 = DAT_03ffbf77;
  DAT_03ff47f3 = DAT_03ffbf75;
  FUN_0004922c();
  bVar15 = reg_fault_latch_inf;
  if ((bVar15 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar15 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar15 & 0xfd;
  }
  uVar3 = DAT_fffff710;
  iVar18 = uVar3 / 10 - (uint)DAT_03ffbf78;
  if (uVar3 / 10 < (uint)DAT_03ffbf78) {
    iVar18 = iVar18 + 0x1999;
  }
  if (799 < iVar18) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar3 = DAT_fffff33e;
    if (((uVar3 & 1) == 0) && (cVar5 = DAT_fffffa14, ((int)cVar5 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x40;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar3 = DAT_fffff710;
    DAT_03ffbf78 = uVar3 / 10;
  }
  bVar15 = DAT_fffffa14;
  bVar19 = (bVar15 & 1) != 0;
  if ((bVar15 & 4) != 0) {
    bVar19 = bVar19 | 2;
  }
  if ((bVar15 & 2) != 0) {
    bVar19 = bVar19 | 4;
  }
  if (bVar19 == 0) {
    if ((799 < iVar18) && (DAT_03ffbf7b != 8)) {
      uVar4 = DAT_fffff324;
      uVar3 = DAT_fffff32e;
      if ((uVar3 & 1) == 0) {
        uVar11 = 0x94;
      }
      else {
        uVar11 = 0x94 - (byte)uVar4 & 0xff;
      }
      bVar15 = (byte)DAT_03ff4016;
      if (4 < uVar11) {
        uVar11 = uVar11 - 1;
        bVar1 = false;
        uVar16 = uVar11 & 0xff;
        if ((int)(uint)bVar15 <= (int)uVar11) {
          do {
            pbVar17 = &DAT_03ff4018 + uVar11;
            if (0x7f < *pbVar17) {
              if (1 < (int)((uVar16 - uVar11) + 1)) {
                uVar13 = (uint)(byte)(&DAT_03ff4019)[uVar11];
                if (((uVar13 == 0x3c) || (uVar13 == 5)) &&
                   ((int)uVar13 <= (int)((uVar16 - uVar11) + 1))) {
                  bVar2 = false;
                  iVar18 = 0;
                  bVar19 = 0;
                  pbVar14 = pbVar17;
                  if (uVar13 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar19 = bVar19 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar18 = iVar18 + 1;
                    } while (iVar18 < (int)uVar13);
                  }
                  bVar7 = false;
                  if (((bVar19 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((DAT_03ff40b1 != *pbVar17) && (0x7f < *pbVar17)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar6 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar6 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar17;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar11];
                    DAT_03ff4016 = (short)uVar11 + (ushort)(byte)(&DAT_03ff4019)[uVar11];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar11];
                    bVar1 = true;
                  }
                }
              }
              uVar16 = uVar11 & 0xff;
            }
            uVar11 = uVar11 - 1;
          } while (((int)(uint)bVar15 <= (int)uVar11) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff1ce;
    DAT_fffff1ce = bVar15 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 | 1;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  FUN_00040e78();
  FUN_0004a610();
  DAT_03ff5cce = 1;
  DAT_03ff5cd0 = 1;
  DAT_03ff5cd1 = 4;
  FUN_0004a678();
  cVar5 = DAT_fffff40c;
  DAT_03ff47e8 = ((int)cVar5 & 0x80U) == 0x80;
  bVar15 = DAT_fffff402;
  DAT_03ff47e9 = (bVar15 & 2) != 0;
  uVar3 = DAT_fffff26a;
  DAT_03ff47f0 = (undefined2)((uint)(uVar3 >> 4) * 0x31 >> 5);
  uVar3 = DAT_fffff268;
  DAT_03ff47ee = (undefined2)((uint)(uVar3 >> 4) * 0x31 >> 5);
  uVar3 = DAT_fffff264;
  DAT_03ff47d8 = (undefined2)((uint)(uVar3 >> 4) * 5 >> 3);
  uVar3 = DAT_fffff226;
  DAT_03ff47ec = uVar3 & 0xfff0;
  uVar3 = DAT_fffff228;
  DAT_03ff47ea = uVar3 & 0xfff0;
  uVar3 = DAT_fffff266;
  DAT_03ff47dc = (int)((uint)(uVar3 >> 4) * 0x31) >> 5;
  if (DAT_03ff47da == '\0') {
    DAT_03ff47da = 0x42d < DAT_03ff47dc;
  }
  else {
    DAT_03ff47da = 800 < DAT_03ff47dc;
  }
  bVar15 = DAT_fffff40a;
  DAT_03ff47e0 = (bVar15 & 0x40) != 0;
  if (DAT_03ffbf77 == '\0') {
    FUN_0005dc40();
  }
  FUN_00047aec();
  FUN_0005ce04();
  FUN_0004a1f8();
  FUN_0004a8f8();
  DAT_03ffbf6e = 0;
  DAT_03ffa7fc = 0xaa55aa55;
  bVar15 = reg_pwm_output_enable_inf;
  reg_pwm_output_enable_inf = bVar15 | 0x10;
  bVar15 = reg_fault_latch_inf;
  if ((bVar15 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar15 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar15 & 0xfd;
  }
  uVar3 = DAT_fffff710;
  iVar18 = uVar3 / 10 - (uint)DAT_03ffbf78;
  if (uVar3 / 10 < (uint)DAT_03ffbf78) {
    iVar18 = iVar18 + 0x1999;
  }
  if (799 < iVar18) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar3 = DAT_fffff33e;
    if (((uVar3 & 1) == 0) && (cVar5 = DAT_fffffa14, ((int)cVar5 & 0x80U) == 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (!bVar1) {
      DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xbf;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x40;
    __enable_irq();
    uVar3 = DAT_fffff33e;
    DAT_fffff33e = uVar3 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar3 = DAT_fffff710;
    DAT_03ffbf78 = uVar3 / 10;
  }
  bVar15 = DAT_fffffa14;
  bVar19 = (bVar15 & 1) != 0;
  if ((bVar15 & 4) != 0) {
    bVar19 = bVar19 | 2;
  }
  if ((bVar15 & 2) != 0) {
    bVar19 = bVar19 | 4;
  }
  if (bVar19 == 0) {
    if ((799 < iVar18) && (DAT_03ffbf7b != 8)) {
      uVar4 = DAT_fffff324;
      uVar3 = DAT_fffff32e;
      if ((uVar3 & 1) == 0) {
        uVar11 = 0x94;
      }
      else {
        uVar11 = 0x94 - (byte)uVar4 & 0xff;
      }
      uVar16 = (uint)(byte)DAT_03ff4016;
      if (4 < uVar11) {
        uVar11 = uVar11 - 1;
        uVar13 = uVar11 & 0xff;
        bVar1 = false;
        if ((int)uVar16 <= (int)uVar11) {
          do {
            pbVar17 = &DAT_03ff4018 + uVar11;
            if (0x7f < *pbVar17) {
              if (1 < (int)((uVar13 - uVar11) + 1)) {
                uVar10 = (uint)(byte)(&DAT_03ff4019)[uVar11];
                if (((uVar10 == 0x3c) || (uVar10 == 5)) &&
                   ((int)uVar10 <= (int)((uVar13 - uVar11) + 1))) {
                  bVar2 = false;
                  iVar18 = 0;
                  bVar15 = 0;
                  pbVar14 = pbVar17;
                  if (uVar10 != 0) {
                    do {
                      if (pbVar14[1] != *pbVar14) {
                        bVar2 = true;
                      }
                      bVar15 = bVar15 + *pbVar14;
                      pbVar14 = pbVar14 + 1;
                      iVar18 = iVar18 + 1;
                    } while (iVar18 < (int)uVar10);
                  }
                  bVar7 = false;
                  if (((bVar15 & 0x7f) == 0) && (bVar2)) {
                    bVar7 = true;
                  }
                  if (bVar7) {
                    if (((DAT_03ff40b1 != *pbVar17) && (0x7f < *pbVar17)) &&
                       (DAT_03ffbf7b == 1)) {
                      sVar6 = DAT_fffff5e6;
                      DAT_fffff5d8 = sVar6 + 8000;
                    }
                    DAT_03ff40b1 = *pbVar17;
                    DAT_03ff40b2 = (&DAT_03ff401a)[uVar11];
                    DAT_03ff4016 = (short)uVar11 + (ushort)(byte)(&DAT_03ff4019)[uVar11];
                    DAT_03ff40b3 = (&DAT_03ff401b)[uVar11];
                    bVar1 = true;
                  }
                }
              }
              uVar13 = uVar11 & 0xff;
            }
            uVar11 = uVar11 - 1;
          } while (((int)uVar16 <= (int)uVar11) && (!bVar1));
        }
      }
    }
  }
  else {
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 & 0xdf;
    __enable_irq();
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 & 0xfffe;
    bVar15 = DAT_fffff1ce;
    DAT_fffff1ce = bVar15 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar3 = DAT_fffff32e;
    DAT_fffff32e = uVar3 | 1;
    __disable_irq();
    bVar15 = DAT_fffffa10;
    DAT_fffffa10 = bVar15 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
  }
  DAT_03ffa800 = reg_pwm_output_enable_inf;
  FUN_000282d4();
  bVar15 = DAT_fffff600;
  DAT_fffff600 = bVar15 | 0x80;
  bVar15 = DAT_fffff640;
  DAT_fffff640 = bVar15 | 0x80;
  bVar15 = DAT_fffff660;
  DAT_fffff660 = bVar15 | 0x80;
  bVar15 = DAT_fffff780;
  DAT_fffff780 = bVar15 | 0x80;
  bVar15 = DAT_fffff700;
  DAT_fffff700 = bVar15 | 0x80;
  uVar3 = DAT_fffff340;
  DAT_fffff340 = uVar3 & 0x7f;
  uVar3 = DAT_fffff30e;
  DAT_fffff30e = uVar3 | 1;
  uVar3 = DAT_fffff31e;
  DAT_fffff31e = uVar3 | 1;
  uVar3 = DAT_fffff34e;
  DAT_fffff34e = uVar3 | 1;
  bVar15 = DAT_fffffa00;
  DAT_fffffa00 = bVar15 | 0x20;
  DAT_03fee058 = 0x3f;
  DAT_03fee050 = 0x17e;
  DAT_03ffbf76 = 1;
  DAT_03ffbf6c = 0;
  __disable_irq();
  bVar15 = DAT_fffffa10;
  DAT_fffffa10 = bVar15 & 0xbf;
  __enable_irq();
  uVar3 = DAT_fffff33e;
  DAT_fffff33e = uVar3 & 0xfffe;
  __disable_irq();
  bVar15 = DAT_fffffa10;
  DAT_fffffa10 = bVar15 & 0xdf;
  __enable_irq();
  uVar3 = DAT_fffff32e;
  DAT_fffff32e = uVar3 & 0xfffe;
  DAT_03ff5d5a = DAT_03ff40b1;
  DAT_03ff5d5b = DAT_03ff40b2;
  DAT_03ff5d5c = DAT_03ff40b3;
  DAT_03ff5d54 = 0;
  DAT_03ff5d55 = 0;
  DAT_03ff5d56 = 0;
  DAT_03ff5d57 = 3;
  DAT_03ff5d58 = 0;
  DAT_fffff32a = 0xffffa16;
  DAT_fffff322 = 0x20;
  DAT_fffff320 = 0x4d;
  DAT_fffff326 = 0x8fff4014;
  DAT_fffff324 = 0x3c;
  uVar3 = DAT_fffff32e;
  DAT_fffff32e = uVar3 | 1;
  bVar15 = DAT_fffff1ce;
  DAT_fffff1ce = bVar15 & 0x7f;
  __disable_irq();
  bVar15 = DAT_fffffa10;
  DAT_fffffa10 = bVar15 | 0x20;
  __enable_irq();
  uVar11 = 0;
  do {
    iVar18 = 0;
    do {
      iVar8 = uVar11 * 8 + iVar18;
      iVar9 = uVar11 * 8 + iVar18;
      iVar18 = iVar18 + 1;
      (&DAT_03ff5c0c)[iVar8] = (&DAT_00010460)[iVar9];
    } while (iVar18 < 8);
    uVar11 = uVar11 + 1 & 0xff;
  } while (uVar11 < 0xb);
  DAT_03ff5c08 = &DAT_03ff5c0c;
  __disable_irq();
  DAT_fffff100 = DAT_03ff5c0c;
  DAT_fffff102 = DAT_03ff5c0e;
  DAT_fffff104 = DAT_03ff5c10;
  DAT_fffff106 = DAT_03ff5c12;
  DAT_fffff108 = DAT_03ff5c14;
  DAT_fffff10a = DAT_03ff5c16;
  DAT_fffff10c = DAT_03ff5c18;
  DAT_fffff10e = DAT_03ff5c1a;
  DAT_03ffbf7c = 0;
  DAT_03ffbf7d = 0;
  __enable_irq();
  bVar15 = DAT_fffff540;
  DAT_fffff540 = bVar15 | 0x80;
  bVar15 = DAT_fffff620;
  DAT_fffff620 = bVar15 | 0x80;
  FUN_000491c0();
  return;
}

/* ---- split_u16 at 0x47ec8, called by: FUN_0004b2a0, FUN_00060e48, FUN_00061244, FUN_00061480, FUN_00062dc4, FUN_00066928, FUN_000671a4, FUN_00067410, FUN_00067994, can_and_limits_task */
/* [verified] returns the high byte, stores the low byte */

uint split_u16(uint param_1,undefined1 *param_2)

{
  *param_2 = (char)(param_1 & 0xffff);
  return (param_1 & 0xffff) >> 8;
}

/* ---- critical_exit_inf at 0x48260, called by: FUN_0004f7bc, FUN_00051130, FUN_00051e80, FUN_000520c8, FUN_00052584, FUN_000566e4, FUN_0005c8f0, FUN_0005d244, FUN_0005dc9c, FUN_0005eb10, FUN_0005f194, FUN_0005f1e0 and 15 more */
/* [inferred]  */

void critical_exit_inf(void)

{
  FUN_000456b0();
  return;
}

/* ---- critical_enter_inf at 0x4826c, called by: FUN_0004f7bc, FUN_00051130, FUN_00051e80, FUN_000520c8, FUN_00052584, FUN_000566e4, FUN_0005c8f0, FUN_0005d244, FUN_0005dc9c, FUN_0005eb10, FUN_0005f194, FUN_0005f1e0 and 15 more */
/* [inferred] (level) */

void critical_enter_inf(undefined1 param_1)

{
  FUN_000456f8(param_1);
  return;
}

/* ---- default_irq_handler at 0x4830c, called by: nothing found */
/* [verified] target of every unused interrupt vector */

undefined8 default_irq_handler(void)

{
  undefined4 in_r10;
  undefined4 in_r11;
  
  DAT_03ff5fb5 = DAT_03ff5fb5 + '\x01';
  if ((((DAT_03ffbf71 == '\x01') || (DAT_03ffbf71 == 'U')) &&
      (DAT_03ffbf68 != (undefined4 *)0xaaaaaaaa)) &&
     (((DAT_03ffbf68 != (undefined4 *)0x55555555 && (((uint)DAT_03ffbf68 & 3) == 0)) &&
      (((undefined4 *)0x3ff3fff < DAT_03ffbf68 && (DAT_03ffbf68 < (undefined4 *)0x3ffc000)))
      ))) {
    *DAT_03ffbf68 = DAT_03ffbf64;
  }
  DAT_03ffbf71 = 0;
  FUN_000457d8(0xd1);
  return CONCAT44(in_r10,in_r11);
}

/* ---- get_supply_voltages_inf at 0x49f78, called by: FUN_00052584, FUN_000566e4, can_and_limits_task, drive_mode_task, motor_control_task */
/* [inferred] two filtered 16 bit readings compared with start-up thresholds */

void get_supply_voltages_inf(undefined2 *param_1,undefined2 *param_2)

{
  *param_1 = DAT_03ff47f0;
  *param_2 = DAT_03ff47ee;
  return;
}

/* ---- atan2_angle_inf at 0x49f8c, called by: FUN_00051c30, FUN_00051de8, FUN_000566e4, FUN_0005dc9c, FUN_0005e91c, FUN_0005f274, can_and_limits_task, motor_control_task */
/* [inferred] (y, x): angle, 16384 counts per turn */

uint atan2_angle_inf(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  
  if ((int)param_1 < 0) {
    uVar2 = ~param_1 + 1;
  }
  else {
    uVar2 = param_1;
  }
  if ((int)param_2 < 0) {
    uVar5 = ~param_2 + 1;
  }
  else {
    uVar5 = param_2;
  }
  if ((int)uVar2 < (int)uVar5) {
    uVar3 = uVar2;
    uVar2 = uVar5;
  }
  else {
    uVar3 = uVar5;
  }
  if (uVar3 == 0) {
    uVar3 = 0;
  }
  else if (uVar3 == uVar2) {
    uVar3 = 0x800;
  }
  else {
    if ((int)uVar3 < 0x40000) {
      iVar1 = (int)(uVar3 << 0xd) / (int)uVar2 << 3;
    }
    else {
      iVar1 = FUN_000685f8(uVar3,0x10000,uVar2);
    }
    if (iVar1 < 1) {
      uVar3 = 0;
    }
    else if (iVar1 < 0x10000) {
      iVar4 = (int)(short)(iVar1 + ((uint)(iVar1 >> 0x1f) >> 0x13) >> 0xd);
      iVar1 = *(short *)(&DAT_000186d0 + iVar4 * 2) * iVar1 +
              *(int *)(&DAT_000186e0 + iVar4 * 4);
      uVar3 = (uint)(short)(iVar1 + ((uint)(iVar1 >> 0x1f) >> 0x12) >> 0xe);
    }
    else {
      uVar3 = 0x800;
    }
    uVar3 = uVar3 & 0xfff;
  }
  if (uVar5 != uVar2) {
    uVar3 = 0x1000 - uVar3;
  }
  if ((int)param_1 < 1) {
    if ((int)param_2 < 1) {
      uVar3 = uVar3 + 0x2000;
    }
    else {
      uVar3 = 0x4000 - uVar3;
    }
  }
  else if ((int)param_2 < 1) {
    uVar3 = 0x2000 - uVar3;
  }
  return uVar3 & 0x3fff;
}

/* ---- hv_sense_frame_get at 0x4a37c, called by: motor_control_task */
/* [verified] copies the newest UARTC0 frame out of the double buffer */

undefined4 hv_sense_frame_get(byte *param_1)

{
  bool bVar1;
  undefined4 uVar2;
  byte bStack_1;
  
  bVar1 = true;
  uVar2 = 0;
  __disable_irq();
  if (DAT_03ff5cd0 == '\x02') {
    *param_1 = hv_sense_rx_buffer_a[0];
    param_1[1] = hv_sense_rx_buffer_a[1];
    param_1[2] = hv_sense_rx_buffer_a[2];
    param_1[3] = hv_sense_rx_buffer_a[3];
    param_1[4] = hv_sense_rx_buffer_a[4];
    bStack_1 = hv_sense_rx_buffer_a[5];
    DAT_03ff5cd0 = '\x04';
    __enable_irq();
  }
  else if (DAT_03ff5cd1 == '\x02') {
    *param_1 = hv_sense_rx_buffer_b[0];
    param_1[1] = hv_sense_rx_buffer_b[1];
    param_1[2] = hv_sense_rx_buffer_b[2];
    param_1[3] = hv_sense_rx_buffer_b[3];
    param_1[4] = hv_sense_rx_buffer_b[4];
    bStack_1 = hv_sense_rx_buffer_b[5];
    DAT_03ff5cd1 = '\x04';
    __enable_irq();
  }
  else {
    __enable_irq();
    bVar1 = false;
  }
  if (bVar1) {
    if (*param_1 < 0x80) {
      DAT_03ff5f88 = DAT_03ff5f88 + '\x01';
      DAT_03ff47d4 = DAT_03ff47d4 + '\x01';
    }
    else if ((byte)(param_1[1] | param_1[2] | param_1[3] | param_1[4] | bStack_1) < 0x80) {
      if ((bStack_1 + *param_1 + param_1[1] + param_1[2] + param_1[3] + param_1[4] & 0x7f) == 0) {
        uVar2 = 1;
      }
      else {
        DAT_03ff47d4 = DAT_03ff47d4 + '\x01';
      }
    }
    else {
      DAT_03ff5f88 = DAT_03ff5f88 + '\x01';
      DAT_03ff47d4 = DAT_03ff47d4 + '\x01';
    }
  }
  return uVar2;
}

/* ---- fcan_register_id at 0x4abfc, called by: FUN_0005ce04 */
/* [verified] (kind, id, option): 0 = receive, 1 = diagnostic receive, 2 = transmit */

void fcan_register_id(char param_1,short param_2,char param_3)

{
  FUN_0004a13c((int)param_1,(int)param_2,(int)param_3);
  return;
}

/* ---- lookup_2d at 0x4b6d4, called by: motor_control_task, motor_thermal_limits, motor_torque_limits_from_maps */
/* [verified] lookup_2d(&map2d, x, y) */

int lookup_2d(char *param_1,int param_2,int param_3)

{
  char cVar1;
  char cVar2;
  char cVar3;
  byte bVar4;
  short sVar5;
  ushort uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  ushort *puVar11;
  short *psVar12;
  uint uVar13;
  int iVar14;
  byte *pbVar15;
  char *pcVar16;
  int local_24;
  uint uStack_20;
  int iStack_1c;
  uint uStack_18;
  uint uStack_14;
  uint uStack_10;
  uint uStack_c;
  uint uStack_8;
  
  cVar1 = *param_1;
  iVar7 = (int)(char)(cVar1 + -1);
  cVar2 = param_1[2];
  iVar14 = (int)(char)(cVar2 + -1);
  cVar3 = param_1[1];
  if (cVar3 == '\x01') {
    pbVar15 = *(byte **)(param_1 + 8);
    if (param_2 < (int)(uint)pbVar15[iVar7]) {
      if (param_2 < (int)(uint)*pbVar15) {
        iStack_1c = 0;
        uStack_18 = 1;
        iVar7 = 0;
      }
      else {
        iVar7 = (int)(char)(cVar1 + -2);
        if (iVar7 != 0) {
          bVar4 = pbVar15[iVar7];
          while ((param_2 < (int)(uint)bVar4 && (iVar7 = (int)(char)((char)iVar7 + -1), iVar7 != 0))
                ) {
            bVar4 = pbVar15[iVar7];
          }
        }
        uVar13 = (uint)pbVar15[iVar7];
        iStack_1c = param_2 - uVar13;
        uStack_18 = (pbVar15 + iVar7)[1] - uVar13;
      }
    }
    else {
      iStack_1c = 0;
      uStack_18 = 1;
    }
  }
  else if (cVar3 == '\x02') {
    puVar11 = *(ushort **)(param_1 + 8);
    if (param_2 < (int)(uint)puVar11[iVar7]) {
      if (param_2 < (int)(uint)*puVar11) {
        iStack_1c = 0;
        uStack_18 = 1;
        iVar7 = 0;
      }
      else {
        iVar7 = (int)(char)(cVar1 + -2);
        if (iVar7 != 0) {
          uVar6 = puVar11[iVar7];
          while ((param_2 < (int)(uint)uVar6 && (iVar7 = (int)(char)((char)iVar7 + -1), iVar7 != 0))
                ) {
            uVar6 = puVar11[iVar7];
          }
        }
        uVar13 = (uint)puVar11[iVar7];
        iStack_1c = param_2 - uVar13;
        uStack_18 = (puVar11 + iVar7)[1] - uVar13;
      }
    }
    else {
      iStack_1c = 0;
      uStack_18 = 1;
    }
  }
  else if (cVar3 == 'e') {
    pcVar16 = *(char **)(param_1 + 8);
    if (param_2 < pcVar16[iVar7]) {
      if (param_2 < *pcVar16) {
        iStack_1c = 0;
        uStack_18 = 1;
        iVar7 = 0;
      }
      else {
        iVar7 = (int)(char)(cVar1 + -2);
        if (iVar7 != 0) {
          cVar3 = pcVar16[iVar7];
          while ((param_2 < cVar3 && (iVar7 = (int)(char)((char)iVar7 + -1), iVar7 != 0))) {
            cVar3 = pcVar16[iVar7];
          }
        }
        iVar8 = (int)pcVar16[iVar7];
        iStack_1c = param_2 - iVar8;
        uStack_18 = (pcVar16 + iVar7)[1] - iVar8;
      }
    }
    else {
      iStack_1c = 0;
      uStack_18 = 1;
    }
  }
  else if (cVar3 == 'f') {
    psVar12 = *(short **)(param_1 + 8);
    if (param_2 < psVar12[iVar7]) {
      if (param_2 < *psVar12) {
        iStack_1c = 0;
        uStack_18 = 1;
        iVar7 = 0;
      }
      else {
        iVar7 = (int)(char)(cVar1 + -2);
        if (iVar7 != 0) {
          sVar5 = psVar12[iVar7];
          while ((param_2 < sVar5 && (iVar7 = (int)(char)((char)iVar7 + -1), iVar7 != 0))) {
            sVar5 = psVar12[iVar7];
          }
        }
        iVar8 = (int)psVar12[iVar7];
        iStack_1c = param_2 - iVar8;
        uStack_18 = (psVar12 + iVar7)[1] - iVar8;
      }
    }
    else {
      iStack_1c = 0;
      uStack_18 = 1;
    }
  }
  cVar3 = param_1[3];
  if (cVar3 == '\x01') {
    pbVar15 = *(byte **)(param_1 + 0xc);
    if (param_3 < (int)(uint)pbVar15[iVar14]) {
      if (param_3 < (int)(uint)*pbVar15) {
        local_24 = 0;
        uStack_20 = 1;
        iVar14 = 0;
      }
      else {
        iVar14 = (int)(char)(cVar2 + -2);
        if (iVar14 != 0) {
          bVar4 = pbVar15[iVar14];
          while ((param_3 < (int)(uint)bVar4 &&
                 (iVar14 = (int)(char)((char)iVar14 + -1), iVar14 != 0))) {
            bVar4 = pbVar15[iVar14];
          }
        }
        uVar13 = (uint)pbVar15[iVar14];
        local_24 = param_3 - uVar13;
        uStack_20 = (pbVar15 + iVar14)[1] - uVar13;
      }
    }
    else {
      local_24 = 0;
      uStack_20 = 1;
    }
  }
  else if (cVar3 == '\x02') {
    puVar11 = *(ushort **)(param_1 + 0xc);
    if (param_3 < (int)(uint)puVar11[iVar14]) {
      if (param_3 < (int)(uint)*puVar11) {
        local_24 = 0;
        uStack_20 = 1;
        iVar14 = 0;
      }
      else {
        iVar14 = (int)(char)(cVar2 + -2);
        if (iVar14 != 0) {
          uVar6 = puVar11[iVar14];
          while ((param_3 < (int)(uint)uVar6 &&
                 (iVar14 = (int)(char)((char)iVar14 + -1), iVar14 != 0))) {
            uVar6 = puVar11[iVar14];
          }
        }
        uVar13 = (uint)puVar11[iVar14];
        local_24 = param_3 - uVar13;
        uStack_20 = (puVar11 + iVar14)[1] - uVar13;
      }
    }
    else {
      local_24 = 0;
      uStack_20 = 1;
    }
  }
  else if (cVar3 == 'e') {
    pcVar16 = *(char **)(param_1 + 0xc);
    if (param_3 < pcVar16[iVar14]) {
      if (param_3 < *pcVar16) {
        local_24 = 0;
        uStack_20 = 1;
        iVar14 = 0;
      }
      else {
        iVar14 = (int)(char)(cVar2 + -2);
        if (iVar14 != 0) {
          cVar2 = pcVar16[iVar14];
          while ((param_3 < cVar2 && (iVar14 = (int)(char)((char)iVar14 + -1), iVar14 != 0))) {
            cVar2 = pcVar16[iVar14];
          }
        }
        iVar8 = (int)pcVar16[iVar14];
        local_24 = param_3 - iVar8;
        uStack_20 = (pcVar16 + iVar14)[1] - iVar8;
      }
    }
    else {
      local_24 = 0;
      uStack_20 = 1;
    }
  }
  else if (cVar3 == 'f') {
    psVar12 = *(short **)(param_1 + 0xc);
    if (param_3 < psVar12[iVar14]) {
      if (param_3 < *psVar12) {
        local_24 = 0;
        uStack_20 = 1;
        iVar14 = 0;
      }
      else {
        iVar14 = (int)(char)(cVar2 + -2);
        if (iVar14 != 0) {
          sVar5 = psVar12[iVar14];
          while ((param_3 < sVar5 && (iVar14 = (int)(char)((char)iVar14 + -1), iVar14 != 0))) {
            sVar5 = psVar12[iVar14];
          }
        }
        iVar8 = (int)psVar12[iVar14];
        local_24 = param_3 - iVar8;
        uStack_20 = (psVar12 + iVar14)[1] - iVar8;
      }
    }
    else {
      local_24 = 0;
      uStack_20 = 1;
    }
  }
  iVar7 = (int)(short)iVar14 * (int)(short)cVar1 + iVar7;
  if (iStack_1c == 0) {
    iVar14 = iVar7;
  }
  else {
    iVar14 = iVar7 + 1;
  }
  if (local_24 == 0) {
    iVar8 = iVar7;
    iVar9 = iVar14;
  }
  else {
    iVar8 = cVar1 + iVar7;
    iVar9 = cVar1 + iVar14;
  }
  cVar1 = param_1[4];
  if (cVar1 == '\x01') {
    iVar10 = *(int *)(param_1 + 0x10);
    uStack_8 = (uint)*(byte *)(iVar10 + iVar7);
    uStack_c = (uint)*(byte *)(iVar10 + iVar14);
    uStack_10 = (uint)*(byte *)(iVar10 + iVar8);
    uStack_14 = (uint)*(byte *)(iVar10 + iVar9);
  }
  else if (cVar1 == '\x02') {
    iVar10 = *(int *)(param_1 + 0x10);
    uStack_8 = (uint)*(ushort *)(iVar7 * 2 + iVar10);
    uStack_c = (uint)*(ushort *)(iVar14 * 2 + iVar10);
    uStack_10 = (uint)*(ushort *)(iVar8 * 2 + iVar10);
    uStack_14 = (uint)*(ushort *)(iVar9 * 2 + iVar10);
  }
  else if (cVar1 == '\x03') {
    iVar10 = *(int *)(param_1 + 0x10);
    uStack_8 = (uint)*(byte *)(iVar10 + iVar7) << 8;
    uStack_c = (uint)*(byte *)(iVar10 + iVar14) << 8;
    uStack_10 = (uint)*(byte *)(iVar10 + iVar8) << 8;
    uStack_14 = (uint)*(byte *)(iVar10 + iVar9) << 8;
  }
  else if (cVar1 == 'e') {
    iVar10 = *(int *)(param_1 + 0x10);
    uStack_8 = (uint)*(char *)(iVar10 + iVar7);
    uStack_c = (uint)*(char *)(iVar10 + iVar14);
    uStack_10 = (uint)*(char *)(iVar10 + iVar8);
    uStack_14 = (uint)*(char *)(iVar10 + iVar9);
  }
  else if (cVar1 == 'f') {
    iVar10 = *(int *)(param_1 + 0x10);
    uStack_8 = (uint)*(short *)(iVar7 * 2 + iVar10);
    uStack_c = (uint)*(short *)(iVar14 * 2 + iVar10);
    uStack_10 = (uint)*(short *)(iVar8 * 2 + iVar10);
    uStack_14 = (uint)*(short *)(iVar9 * 2 + iVar10);
  }
  else if (cVar1 == 'g') {
    iVar10 = *(int *)(param_1 + 0x10);
    uStack_8 = (int)*(char *)(iVar10 + iVar7) << 8;
    uStack_c = (int)*(char *)(iVar10 + iVar14) << 8;
    uStack_10 = (int)*(char *)(iVar10 + iVar8) << 8;
    uStack_14 = (int)*(char *)(iVar10 + iVar9) << 8;
  }
  if ((int)uStack_8 < (int)uStack_c) {
    uVar13 = ((uStack_c - uStack_8) * iStack_1c) / uStack_18;
  }
  else {
    uVar13 = -(((uStack_8 - uStack_c) * iStack_1c) / uStack_18);
  }
  iVar7 = uVar13 + uStack_8;
  if ((int)uStack_10 < (int)uStack_14) {
    uVar13 = ((uStack_14 - uStack_10) * iStack_1c) / uStack_18;
  }
  else {
    uVar13 = -(((uStack_10 - uStack_14) * iStack_1c) / uStack_18);
  }
  iVar14 = uVar13 + uStack_10;
  if (iVar7 < iVar14) {
    uVar13 = (uint)((iVar14 - iVar7) * local_24) / uStack_20;
  }
  else {
    uVar13 = -((uint)((iVar7 - iVar14) * local_24) / uStack_20);
  }
  return uVar13 + iVar7;
}

/* ---- lookup_1d at 0x4beac, called by: motor_thermal_limits */
/* [verified] lookup_1d(&map1d, x) */

uint lookup_1d(byte *param_1,uint param_2)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  short *psVar6;
  ushort *puVar7;
  uint local_8;
  uint uStack_4;
  
  if (*param_1 == 0) {
    return param_2;
  }
  bVar1 = param_1[1];
  if (bVar1 == 1) {
    pbVar2 = *(byte **)(param_1 + 4);
    if ((int)(uint)*pbVar2 < (int)param_2) {
      if ((int)param_2 < (int)(uint)pbVar2[*param_1 - 1]) {
        uVar3 = (uint)*param_1;
        do {
          uVar3 = uVar3 - 1;
          if ((int)uVar3 < 1) break;
        } while ((int)param_2 < (int)(uint)pbVar2[uVar3]);
        uStack_4 = (uint)pbVar2[uVar3];
        local_8 = (uint)(pbVar2 + uVar3)[1];
      }
      else {
        uVar3 = *param_1 - 1;
      }
    }
    else {
      uVar3 = 0xffffffff;
    }
  }
  else if (bVar1 == 2) {
    puVar7 = *(ushort **)(param_1 + 4);
    if ((int)(uint)*puVar7 < (int)param_2) {
      if ((int)param_2 < (int)(uint)puVar7[*param_1 - 1]) {
        uVar3 = (uint)*param_1;
        do {
          uVar3 = uVar3 - 1;
          if ((int)uVar3 < 1) break;
        } while ((int)param_2 < (int)(uint)puVar7[uVar3]);
        uStack_4 = (uint)puVar7[uVar3];
        local_8 = (uint)(puVar7 + uVar3)[1];
      }
      else {
        uVar3 = *param_1 - 1;
      }
    }
    else {
      uVar3 = 0xffffffff;
    }
  }
  else if (bVar1 == 0x65) {
    pcVar5 = *(char **)(param_1 + 4);
    if ((int)*pcVar5 < (int)param_2) {
      if ((int)param_2 < (int)pcVar5[*param_1 - 1]) {
        uVar3 = (uint)*param_1;
        do {
          uVar3 = uVar3 - 1;
          if ((int)uVar3 < 1) break;
        } while ((int)param_2 < (int)pcVar5[uVar3]);
        uStack_4 = (uint)pcVar5[uVar3];
        local_8 = (uint)(pcVar5 + uVar3)[1];
      }
      else {
        uVar3 = *param_1 - 1;
      }
    }
    else {
      uVar3 = 0xffffffff;
    }
  }
  else {
    if (bVar1 != 0x66) {
      return param_2;
    }
    psVar6 = *(short **)(param_1 + 4);
    if ((int)*psVar6 < (int)param_2) {
      if ((int)param_2 < (int)psVar6[*param_1 - 1]) {
        uVar3 = (uint)*param_1;
        do {
          uVar3 = uVar3 - 1;
          if ((int)uVar3 < 1) break;
        } while ((int)param_2 < (int)psVar6[uVar3]);
        uStack_4 = (uint)psVar6[uVar3];
        local_8 = (uint)(psVar6 + uVar3)[1];
      }
      else {
        uVar3 = *param_1 - 1;
      }
    }
    else {
      uVar3 = 0xffffffff;
    }
  }
  bVar1 = param_1[2];
  if (bVar1 == 1) {
    pbVar2 = *(byte **)(param_1 + 8);
    if ((int)uVar3 < 0) {
      return (uint)*pbVar2;
    }
    if (*param_1 - 1 == uVar3) {
      return (uint)pbVar2[*param_1 - 1];
    }
    uVar4 = (uint)pbVar2[uVar3];
    uVar3 = (uint)(pbVar2 + uVar3)[1];
  }
  else if (bVar1 == 2) {
    puVar7 = *(ushort **)(param_1 + 8);
    if ((int)uVar3 < 0) {
      return (uint)*puVar7;
    }
    if (*param_1 - 1 == uVar3) {
      return (uint)puVar7[*param_1 - 1];
    }
    uVar4 = (uint)puVar7[uVar3];
    uVar3 = (uint)(puVar7 + uVar3)[1];
  }
  else if (bVar1 == 3) {
    pbVar2 = *(byte **)(param_1 + 8);
    if ((int)uVar3 < 0) {
      return (uint)*pbVar2 << 8;
    }
    if (*param_1 - 1 == uVar3) {
      return (uint)pbVar2[*param_1 - 1] << 8;
    }
    uVar4 = (uint)pbVar2[uVar3] << 8;
    uVar3 = (uint)(pbVar2 + uVar3)[1] << 8;
  }
  else if (bVar1 == 0x65) {
    pcVar5 = *(char **)(param_1 + 8);
    if ((int)uVar3 < 0) {
      return (int)*pcVar5;
    }
    if (*param_1 - 1 == uVar3) {
      return (int)pcVar5[*param_1 - 1];
    }
    uVar4 = (uint)pcVar5[uVar3];
    uVar3 = (uint)(pcVar5 + uVar3)[1];
  }
  else if (bVar1 == 0x66) {
    psVar6 = *(short **)(param_1 + 8);
    if ((int)uVar3 < 0) {
      return (int)*psVar6;
    }
    if (*param_1 - 1 == uVar3) {
      return (int)psVar6[*param_1 - 1];
    }
    uVar4 = (uint)psVar6[uVar3];
    uVar3 = (uint)(psVar6 + uVar3)[1];
  }
  else {
    if (bVar1 != 0x67) {
      return param_2;
    }
    pcVar5 = *(char **)(param_1 + 8);
    if ((int)uVar3 < 0) {
      return (int)*pcVar5 << 8;
    }
    if (*param_1 - 1 == uVar3) {
      return (int)pcVar5[*param_1 - 1] << 8;
    }
    uVar4 = (int)pcVar5[uVar3] << 8;
    uVar3 = (int)(pcVar5 + uVar3)[1] << 8;
  }
  if ((int)uVar4 < (int)uVar3) {
    uVar3 = ((uVar3 - uVar4) * (param_2 - uStack_4)) / (local_8 - uStack_4);
  }
  else {
    uVar3 = -(((uVar4 - uVar3) * (param_2 - uStack_4)) / (local_8 - uStack_4));
  }
  return uVar3 + uVar4;
}

/* ---- lowpass_q16 at 0x4c31c, called by: motor_thermal_limits */
/* [verified] (old, new, k): old + (new - old) * k / 65536, state kept x256 */

int lowpass_q16(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = mul_div_s32(param_2,param_3 & 0xffff,0x100);
  iVar2 = mul_div_s32(param_1,0x10000 - (param_3 & 0xffff),0x10000);
  return iVar1 + iVar2;
}

/* ---- clamp at 0x4c3a0, called by: FUN_0004fafc, motor_control_task, motor_thermal_limits */
/* [verified] clamp(x, lo, hi) */

int clamp(int param_1,int param_2,int param_3)

{
  if (param_2 < param_1) {
    if (param_3 <= param_1) {
      param_1 = param_3;
    }
  }
  else {
    param_1 = param_2;
  }
  return param_1;
}

/* ---- sat_s16 at 0x4c418, called by: FUN_0005c8f0, FUN_00062dc4, can_and_limits_task, motor_thermal_limits, motor_torque_limits_from_maps */
/* [verified] saturate to signed 16 bit */

int sat_s16(int param_1)

{
  if (param_1 < -0x8000) {
    param_1 = -0x8000;
  }
  else if (0x7fff < param_1) {
    param_1 = 0x7fff;
  }
  return (int)(short)param_1;
}

/* ---- abs_s32 at 0x4c450, called by: FUN_0004db9c, motor_thermal_limits */
/* [verified] saturated absolute value */

uint abs_s32(uint param_1)

{
  if ((int)param_1 < -0x7fffffff) {
    param_1 = 0x7fffffff;
  }
  else if ((int)param_1 < 0) {
    param_1 = ~param_1 + 1;
  }
  return param_1;
}

/* ---- motor_thermal_limits at 0x4cc50, called by: FUN_0005c8f0 */
/* [verified] thermal index (torque, rpm, V, temperature) and HV-side temperature, each to a ramped
   torque limit */

void motor_thermal_limits(void)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  short sVar12;
  int iVar13;
  char cVar14;
  undefined1 uVar15;
  short sStack_7e;
  char cStack_7b;
  undefined1 uStack_7a;
  char cStack_79;
  short sStack_78;
  char cStack_75;
  char cStack_74;
  byte bStack_73;
  short sStack_72;
  byte bStack_6f;
  char cStack_6e;
  char cStack_6d;
  char cStack_6c;
  char cStack_6b;
  short sStack_6a;
  char cStack_67;
  char cStack_66;
  char cStack_65;
  short local_64;
  char local_61;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  short local_50;
  short local_4e;
  short local_4c;
  byte local_4a;
  char cStack_49;
  char local_48;
  byte local_47;
  short sStack_46;
  char cStack_43;
  short local_42;
  char local_3f;
  short sStack_3e;
  char cStack_3b;
  undefined1 uStack_3a;
  char cStack_39;
  short sStack_38;
  char cStack_35;
  char cStack_34;
  byte bStack_33;
  char cStack_32;
  char cStack_31;
  short sStack_30;
  char cStack_2d;
  char cStack_2c;
  char cStack_2b;
  short local_2a;
  short local_28;
  short local_26;
  char local_23;
  char local_22;
  byte local_21;
  
  FUN_00060b74(&sStack_7e,&cStack_7b);
  if (((cStack_7b == '\b') || (cStack_7b == '\x04')) || (cStack_7b == '\x02')) {
    DAT_03ff498c = cStack_7b;
  }
  else if (cStack_7b == '\x01') {
    DAT_03ff498e = sStack_7e;
    DAT_03ff498c = cStack_7b;
  }
  else if (cStack_7b == '\0') {
    DAT_03ff498e = cal_18780;
    DAT_03ff498c = cStack_7b;
  }
  local_50 = DAT_03ff498e;
  local_48 = DAT_03ff498c;
  cStack_49 = '\x01';
  get_motor_rpm(&sStack_78,&bStack_73);
  FUN_00060b94(&cStack_79,&uStack_7a);
  switch(uStack_7a) {
  case 0:
    DAT_03ff4988 = '\0';
    break;
  case 1:
    DAT_03ff4988 = cStack_79;
    break;
  case 8:
    DAT_03ff4988 = '\0';
  }
  cVar2 = DAT_03ff4988;
  FUN_00060b84(&cStack_74,&cStack_75);
  if ((cStack_75 == '\x01') && (cVar2 != '\0')) {
    if ((cStack_74 == '\0') || (cStack_74 == '\x01')) {
      bStack_73 = 0;
    }
    else {
      bStack_73 = (cStack_74 == '\x10') * -6 + 8;
    }
  }
  if (((bStack_73 == 8) || (bStack_73 == 4)) || (bStack_73 == 2)) {
    motor_rpm_status = bStack_73;
  }
  else if (bStack_73 == 1) {
    motor_rpm_limits = sStack_78;
    motor_rpm_status = bStack_73;
  }
  else if (bStack_73 == 0) {
    motor_rpm_limits = cal_default_rpm;
    motor_rpm_status = bStack_73;
  }
  local_4c = motor_rpm_limits;
  local_47 = motor_rpm_status;
  get_hv_voltage(&sStack_72,&bStack_6f);
  if (((bStack_6f == 8) || (bStack_6f == 4)) || (bStack_6f == 2)) {
    hv_voltage_status = bStack_6f;
  }
  else if (bStack_6f == 1) {
    hv_voltage_limits = sStack_72;
    hv_voltage_status = bStack_6f;
  }
  else if (bStack_6f == 0) {
    hv_voltage_limits = cal_default_hv_voltage;
    hv_voltage_status = bStack_6f;
  }
  local_4e = hv_voltage_limits;
  local_4a = hv_voltage_status;
  DAT_03ff499a = 0;
  iVar4 = FUN_0004c470((int)local_50);
  iVar5 = FUN_0004c470((int)DAT_03ff499a);
  iVar4 = FUN_0004c400(iVar5 + iVar4);
  if (((local_48 == '\x01') && (cStack_49 == '\x01')) && ((local_47 == 1 && (local_4a == 1)))) {
    FUN_00060d04(&cStack_6d,&cStack_6e);
    if (cStack_6e == '\b') {
      DAT_03ff497f = '\x01';
    }
    else if ((cStack_6e != '\x04') && (cStack_6e != '\x02')) {
      if (cStack_6e == '\x01') {
        DAT_03ff497f = cStack_6d;
      }
      else if (cStack_6e == '\0') {
        DAT_03ff497f = '\0';
      }
    }
    cVar2 = DAT_03ff497f;
    FUN_00060d20(&sStack_6a,&cStack_67);
    FUN_00060d04(&cStack_6b,&cStack_6c);
    if (cStack_6c == '\b') {
      DAT_03ff497f = '\x01';
    }
    else if ((cStack_6c != '\x04') && (cStack_6c != '\x02')) {
      if (cStack_6c == '\x01') {
        DAT_03ff497f = cStack_6b;
      }
      else if (cStack_6c == '\0') {
        DAT_03ff497f = '\0';
      }
    }
    if ((DAT_03ff497f == '\0') && (cStack_67 != '\b')) {
      if ((cStack_67 == '\x04') || (cStack_67 == '\x02')) {
        DAT_03ff4981 = cStack_67;
      }
      else if (cStack_67 == '\x01') {
        DAT_03ff4982 = sStack_6a;
        DAT_03ff4981 = cStack_67;
      }
      else if (cStack_67 == '\0') {
        DAT_03ff4982 = cal_1877a;
        DAT_03ff4981 = cStack_67;
      }
    }
    else {
      DAT_03ff4981 = '\b';
    }
    local_64 = DAT_03ff4982;
    local_61 = DAT_03ff4981;
    FUN_00060d48(&cStack_65,&cStack_66);
    if (cStack_66 == '\b') {
      DAT_03ff497e = '\0';
    }
    else if ((cStack_66 != '\x04') && (cStack_66 != '\x02')) {
      if (cStack_66 == '\x01') {
        DAT_03ff497e = cStack_65;
      }
      else if (cStack_66 == '\0') {
        DAT_03ff497e = '\0';
      }
    }
    iVar5 = (int)motor_thermal_index;
    bVar1 = true;
    sVar12 = motor_thermal_index;
    cVar14 = DAT_03ff9069;
    if ((local_61 == '\x01') && (DAT_03ff49ac == '\0')) {
      if (DAT_03ff49ae != 0xffff) {
        DAT_03ff49ae = DAT_03ff49ae + 1;
      }
      if (DAT_03ff49ae < cal_188e0) {
        bVar1 = false;
      }
      else {
        if (cVar2 == '\0') {
          if (DAT_03ff9068 == '\0') {
            cVar14 = '\x01';
            sVar12 = motor_thermal_index;
            if (cal_188d8 <= local_64) {
              sVar12 = cal_188d6;
            }
          }
          else if (DAT_03ff9069 == '\0') {
            if (local_64 < cal_188da) {
              sVar12 = (short)((uint)cal_188e2 * iVar5 +
                               ((uint)((int)((uint)cal_188e2 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
            }
            else if (local_64 < cal_188dc) {
              sVar12 = (short)((uint)cal_188e4 * iVar5 +
                               ((uint)((int)((uint)cal_188e4 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
            }
            else {
              sVar12 = (short)((uint)cal_188e6 * iVar5 +
                               ((uint)((int)((uint)cal_188e6 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
            }
          }
          else if (local_64 < cal_188d8) {
            cVar14 = '\0';
            sVar12 = (short)((uint)cal_188e2 * iVar5 +
                             ((uint)((int)((uint)cal_188e2 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
          }
          else if (local_64 < cal_188dc) {
            sVar12 = (short)((uint)cal_188e4 * iVar5 +
                             ((uint)((int)((uint)cal_188e4 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
          }
          else {
            sVar12 = (short)((uint)cal_188e6 * iVar5 +
                             ((uint)((int)((uint)cal_188e6 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
          }
        }
        else {
          sVar12 = cal_188d6;
        }
        DAT_03ff49ac = '\x01';
        DAT_03ff9068 = '\x01';
      }
    }
    if (bVar1) {
      if (cVar2 == '\0') {
        if ((DAT_03ff497e == '\0') || (thermal_limit_min_target != cal_thermal_hot_min)) {
          if (cal_188de <= local_64) {
            cVar14 = '\0';
          }
        }
        else if (local_64 < cal_188dc) {
          cVar14 = '\x01';
        }
      }
      else {
        cVar14 = '\x01';
      }
      DAT_03ff9069 = cVar14;
    }
    sVar3 = lookup_2d(&map_thermal_heat_vs_rpm_voltage_inf,(int)local_4c,local_4e * 5);
    uVar6 = FUN_0004c400(sVar3 + iVar4);
    DAT_03ff4994 = (short)uVar6;
    iVar4 = lowpass_q16((int)DAT_03ff4772 + DAT_03ff4998 * 0x100,uVar6,cal_187c6);
    DAT_03ff4998 = (short)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8);
    DAT_03ff4772 = (short)(iVar4 % 0x100);
    DAT_03ff49a0 = lookup_1d(&map1d_188bc,(int)DAT_03ff4994);
    DAT_03ff499e = lookup_1d(&map1d_188b0,(int)DAT_03ff4994);
    DAT_03ff499c = lookup_1d(&map1d_188a4,(int)DAT_03ff4994);
    DAT_03ff4992 = lookup_1d(&map1d_187b8,(int)DAT_03ff4998);
    DAT_03ff4990 = lookup_1d(&map1d_187ac,(int)DAT_03ff4998);
    uVar6 = mul_div_s32((int)DAT_03ff49a0 * (int)DAT_03ff4992,(int)cal_187dc,0x10000000);
    uVar7 = mul_div_s32((int)DAT_03ff49a0 * (int)DAT_03ff4990,(int)cal_187de,0x10000000);
    uVar8 = mul_div_s32((int)DAT_03ff4992 * (int)DAT_03ff499e,(int)cal_187e0,0x10000000);
    uVar9 = mul_div_s32((int)DAT_03ff4990 * (int)DAT_03ff499e,(int)cal_187e2,0x10000000);
    uVar10 = mul_div_s32((int)DAT_03ff4992 * (int)DAT_03ff499c,(int)cal_187e4,0x10000000);
    uVar11 = mul_div_s32((int)DAT_03ff4990 * (int)DAT_03ff499c,(int)cal_187e6,0x10000000);
    uVar6 = FUN_00047ed4(uVar6,uVar7,uVar8,uVar9,uVar10,uVar11,0);
    iStack_54 = (int)((int)DAT_03ff4992 * (int)DAT_03ff499e +
                     ((uint)((int)DAT_03ff4992 * (int)DAT_03ff499e >> 0x1f) >> 0x12)) >> 0xe
    ;
    iStack_58 = (int)((int)DAT_03ff4990 * (int)DAT_03ff499e +
                     ((uint)((int)DAT_03ff4990 * (int)DAT_03ff499e >> 0x1f) >> 0x12)) >> 0xe
    ;
    iStack_5c = (int)((int)DAT_03ff4992 * (int)DAT_03ff499c +
                     ((uint)((int)DAT_03ff4992 * (int)DAT_03ff499c >> 0x1f) >> 0x12)) >> 0xe
    ;
    iStack_60 = (int)((int)DAT_03ff4990 * (int)DAT_03ff499c +
                     ((uint)((int)DAT_03ff4990 * (int)DAT_03ff499c >> 0x1f) >> 0x12)) >> 0xe
    ;
    uVar7 = FUN_00047ed4((int)((int)DAT_03ff49a0 * (int)DAT_03ff4992 +
                                  ((uint)((int)DAT_03ff49a0 * (int)DAT_03ff4992 >> 0x1f) >>
                                  0x12)) >> 0xe,
                             (int)((int)DAT_03ff49a0 * (int)DAT_03ff4990 +
                                  ((uint)((int)DAT_03ff49a0 * (int)DAT_03ff4990 >> 0x1f) >>
                                  0x12)) >> 0xe,iStack_54,iStack_58,iStack_5c,iStack_60,0);
    uVar6 = mul_div_s32(uVar6,0x4000,uVar7);
    iVar4 = sat_s16(uVar6);
    DAT_03ff4996 = (undefined2)iVar4;
    iVar4 = sat_s16(sVar12 + iVar4);
  }
  else {
    iVar4 = (int)motor_thermal_index;
  }
  motor_thermal_index = clamp(iVar4,(int)cal_187da,(int)cal_187d8);
  if (motor_thermal_index < cal_thermal_index_trip) {
    if (motor_thermal_index <= cal_thermal_index_release) {
      DAT_03ff49a2 = 0;
      thermal_limit_max_target = cal_thermal_ok_max;
      thermal_limit_min_target = cal_thermal_ok_min;
    }
  }
  else {
    DAT_03ff49a2 = 1;
    thermal_limit_max_target = cal_thermal_hot_max;
    thermal_limit_min_target = cal_thermal_hot_min;
  }
  iVar4 = abs_s32((int)thermal_limit_max_target - (int)thermal_limit_max_ramped);
  if (cal_thermal_limit_ramp < iVar4) {
    iVar4 = (int)thermal_limit_max_ramped;
    if (iVar4 < thermal_limit_max_target) {
      thermal_limit_max_ramped = sat_s16(cal_thermal_limit_ramp + iVar4);
    }
    else {
      thermal_limit_max_ramped = sat_s16(iVar4 - cal_thermal_limit_ramp);
    }
  }
  else {
    thermal_limit_max_ramped = thermal_limit_max_target;
  }
  iVar4 = abs_s32((int)thermal_limit_min_target - (int)thermal_limit_min_ramped);
  if (cal_thermal_limit_ramp < iVar4) {
    iVar4 = (int)thermal_limit_min_ramped;
    if (iVar4 < thermal_limit_min_target) {
      thermal_limit_min_ramped = sat_s16(cal_thermal_limit_ramp + iVar4);
    }
    else {
      thermal_limit_min_ramped = sat_s16(iVar4 - cal_thermal_limit_ramp);
    }
  }
  else {
    thermal_limit_min_ramped = thermal_limit_min_target;
  }
  thermal_limit_max = thermal_limit_max_ramped;
  thermal_limit_min = thermal_limit_min_ramped;
  get_hv_side_temperature(&sStack_46,&cStack_43);
  if (((cStack_43 == '\b') || (cStack_43 == '\x04')) || (cStack_43 == '\x02')) {
    DAT_03ff4977 = cStack_43;
  }
  else if (cStack_43 == '\x01') {
    hv_side_temperature = sStack_46;
    DAT_03ff4977 = cStack_43;
  }
  else if (cStack_43 == '\0') {
    hv_side_temperature = cal_default_temperature;
    DAT_03ff4977 = cStack_43;
  }
  local_42 = hv_side_temperature;
  local_3f = DAT_03ff4977;
  if (DAT_03ff4977 == '\b') {
    temperature_limit_max_target = cal_temperature_limit_max[4];
    temperature_limit_min_target = cal_temperature_limit_min[4];
    DAT_03ff49b0 = 0;
  }
  else if (DAT_03ff4977 == '\x01') {
    iVar4 = lowpass_q16((int)DAT_03ff476c + hv_side_temperature_filtered * 0x100,
                        (int)hv_side_temperature,cal_1890a);
    hv_side_temperature_filtered = (short)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8);
    DAT_03ff476c = (short)(iVar4 % 0x100);
    if (DAT_03ff4770 == '\0') {
      sVar12 = cal_temperature_thresholds[0];
    }
    else {
      sVar12 = cal_temperature_thresholds[1];
    }
    DAT_03ff4770 = sVar12 <= hv_side_temperature_filtered;
    if (DAT_03ff476f == '\0') {
      sVar12 = cal_temperature_thresholds[2];
    }
    else {
      sVar12 = cal_temperature_thresholds[3];
    }
    DAT_03ff476f = sVar12 <= hv_side_temperature_filtered;
    sVar12 = cal_temperature_thresholds[4];
    if (DAT_03ff476e != '\0') {
      sVar12 = cal_temperature_thresholds[5];
    }
    DAT_03ff476e = sVar12 <= hv_side_temperature_filtered;
    if ((bool)DAT_03ff4770) {
      temperature_limit_max_target = cal_temperature_limit_max[0];
      temperature_limit_min_target = cal_temperature_limit_min[0];
      DAT_03ff49b0 = 1;
    }
    else if ((bool)DAT_03ff476f) {
      temperature_limit_max_target = cal_temperature_limit_max[1];
      temperature_limit_min_target = cal_temperature_limit_min[1];
      DAT_03ff49b0 = 1;
    }
    else if ((bool)DAT_03ff476e) {
      temperature_limit_max_target = cal_temperature_limit_max[2];
      temperature_limit_min_target = cal_temperature_limit_min[2];
      DAT_03ff49b0 = 1;
    }
    else {
      temperature_limit_max_target = cal_temperature_limit_max[3];
      temperature_limit_min_target = cal_temperature_limit_min[3];
      DAT_03ff49b0 = 0;
    }
  }
  iVar4 = abs_s32((int)temperature_limit_max_target - (int)temperature_limit_max);
  if (cal_temperature_limit_ramp < iVar4) {
    iVar4 = (int)temperature_limit_max;
    if (iVar4 < temperature_limit_max_target) {
      temperature_limit_max = sat_s16(cal_temperature_limit_ramp + iVar4);
    }
    else {
      temperature_limit_max = sat_s16(iVar4 - cal_temperature_limit_ramp);
    }
  }
  else {
    temperature_limit_max = temperature_limit_max_target;
  }
  iVar4 = abs_s32((int)temperature_limit_min_target - (int)temperature_limit_min);
  if (cal_temperature_limit_ramp < iVar4) {
    iVar4 = (int)temperature_limit_min;
    if (iVar4 < temperature_limit_min_target) {
      temperature_limit_min = sat_s16(cal_temperature_limit_ramp + iVar4);
    }
    else {
      temperature_limit_min = sat_s16(iVar4 - cal_temperature_limit_ramp);
    }
  }
  else {
    temperature_limit_min = temperature_limit_min_target;
  }
  get_hv_side_temperature(&sStack_3e,&cStack_3b);
  if (((cStack_3b == '\b') || (cStack_3b == '\x04')) || (cStack_3b == '\x02')) {
    DAT_03ff4977 = cStack_3b;
  }
  else if (cStack_3b == '\x01') {
    hv_side_temperature = sStack_3e;
    DAT_03ff4977 = cStack_3b;
  }
  else if (cStack_3b == '\0') {
    hv_side_temperature = cal_default_temperature;
    DAT_03ff4977 = cStack_3b;
  }
  local_2a = hv_side_temperature;
  local_22 = DAT_03ff4977;
  get_motor_rpm(&sStack_38,&bStack_33);
  FUN_00060b94(&cStack_39,&uStack_3a);
  switch(uStack_3a) {
  case 0:
    DAT_03ff4988 = '\0';
    break;
  case 1:
    DAT_03ff4988 = cStack_39;
    break;
  case 8:
    DAT_03ff4988 = '\0';
  }
  cVar2 = DAT_03ff4988;
  FUN_00060b84(&cStack_34,&cStack_35);
  if ((cStack_35 == '\x01') && (cVar2 != '\0')) {
    if ((cStack_34 == '\0') || (cStack_34 == '\x01')) {
      bStack_33 = 0;
    }
    else {
      bStack_33 = (cStack_34 == '\x10') * -6 + 8;
    }
  }
  if (((bStack_33 == 8) || (bStack_33 == 4)) || (bStack_33 == 2)) {
    motor_rpm_status = bStack_33;
  }
  else if (bStack_33 == 1) {
    motor_rpm_limits = sStack_38;
    motor_rpm_status = bStack_33;
  }
  else if (bStack_33 == 0) {
    motor_rpm_limits = cal_default_rpm;
    motor_rpm_status = bStack_33;
  }
  local_26 = motor_rpm_limits;
  local_21 = motor_rpm_status;
  FUN_00060cf0(&sStack_30,&cStack_2d);
  FUN_00060cd4(&cStack_31,&cStack_32);
  uVar15 = DAT_03ff4942;
  if (cStack_32 == '\b') {
    DAT_03ff4980 = '\x01';
  }
  else if ((cStack_32 != '\x04') && (cStack_32 != '\x02')) {
    if (cStack_32 == '\x01') {
      DAT_03ff4980 = cStack_31;
    }
    else if (cStack_32 == '\0') {
      DAT_03ff4980 = '\0';
    }
  }
  if ((DAT_03ff4980 == '\0') && (cStack_2d != '\b')) {
    if ((cStack_2d == '\x04') || (cStack_2d == '\x02')) {
      DAT_03ff4984 = cStack_2d;
    }
    else if (cStack_2d == '\x01') {
      DAT_03ff4986 = sStack_30;
      DAT_03ff4984 = cStack_2d;
    }
    else if (cStack_2d == '\0') {
      DAT_03ff4986 = cal_1877c;
      DAT_03ff4984 = cStack_2d;
    }
  }
  else {
    DAT_03ff4984 = '\b';
  }
  local_28 = DAT_03ff4986;
  local_23 = DAT_03ff4984;
  temperature_limit_active = DAT_03ff49b0;
  DAT_03ff4956 = local_2a;
  DAT_03ff4947 = local_22;
  DAT_03ff494e = local_26;
  DAT_03ff4950 = DAT_03ff4986;
  if (((local_22 == '\x01') && (local_21 == 1)) && (DAT_03ff4984 == '\x01')) {
    if (DAT_03ff4943 == '\0') {
      DAT_03ff4958 = local_2a;
      DAT_03ff4943 = '\x01';
    }
    iVar4 = abs_s32((int)DAT_03ff4958 - (int)local_2a);
    if (cal_18754 <= iVar4) {
      uVar15 = 1;
    }
    FUN_00060bd4(&cStack_2b,&cStack_2c);
    if ((cStack_2c == '\b') || (cStack_2c == '\0')) {
      DAT_03ff490c = '\0';
    }
    else if (cStack_2c == '\x01') {
      DAT_03ff490c = cStack_2b;
    }
    if (DAT_03ff4961 == '\0') {
      if (DAT_03ff4956 < cal_18762) {
        DAT_03ff4961 = false;
      }
      else {
        DAT_03ff4961 = DAT_03ff490c != '\0';
      }
    }
    else if ((DAT_03ff4945 == '\0') || (cal_18762 < DAT_03ff4956)) {
      DAT_03ff4961 = DAT_03ff490c != '\0';
    }
    else {
      DAT_03ff4961 = false;
    }
    if ((bool)DAT_03ff4961) {
      if (((DAT_03ff494e <= cal_18750) && (DAT_03ff4950 <= cal_18752)) &&
         (DAT_03ff494a < 0x7fff)) {
        DAT_03ff494a = DAT_03ff494a + 1;
      }
      if (DAT_03ff4944 == '\0') {
        DAT_03ff4952 = DAT_03ff4956;
        DAT_03ff4944 = '\x01';
        DAT_03ff4954 = DAT_03ff4956;
      }
      iVar5 = (int)DAT_03ff4956;
      iVar4 = (int)DAT_03ff4954;
      if (DAT_03ff4954 < iVar5) {
        iVar4 = iVar5;
      }
      iVar13 = (int)DAT_03ff4952;
      if (iVar5 < DAT_03ff4952) {
        iVar13 = iVar5;
      }
      DAT_03ff4952 = (short)iVar13;
      DAT_03ff4954 = (short)iVar4;
      iVar4 = abs_s32(iVar4 - iVar13);
      if (cal_18754 < iVar4) {
        uVar15 = 1;
        if (DAT_03ff4948 < DAT_03ff494a) {
          DAT_03ff4948 = DAT_03ff4948 + 1;
          DAT_03ff494c = 0;
        }
        else {
          DAT_03ff4945 = '\x01';
          DAT_03ff4948 = 0;
          FUN_0005f65c(0xe);
        }
      }
      else if (DAT_03ff494c < DAT_03ff494a) {
        DAT_03ff4945 = '\0';
        DAT_03ff494c = DAT_03ff494c + 1;
        DAT_03ff4948 = 0;
      }
      else {
        DAT_03ff4946 = 1;
        DAT_03ff494c = 0;
        FUN_0005f894(0xe);
        uVar15 = 0;
      }
    }
    else {
      DAT_03ff494a = cal_1874e;
      DAT_03ff494c = 0;
      DAT_03ff4948 = 0;
      DAT_03ff4944 = '\0';
    }
    DAT_03ff4942 = uVar15;
  }
  else {
    DAT_03ff494a = cal_1874e;
    DAT_03ff494c = 0;
    DAT_03ff4948 = 0;
    DAT_03ff4944 = '\0';
  }
  return;
}

/* ---- motor_torque_limits_from_maps at 0x4e5d4, called by: can_and_limits_task */
/* [verified] (power map P(rpm,V) * 9549/(10*rpm)) combined with the +/-100 Nm clamp, thermal and
   temperature limits: outputs max, min (0.01 Nm) and two angle limits */

void motor_torque_limits_from_maps(short *param_1,short *param_2,short *param_3,short *param_4)

{
  char cVar1;
  short sVar2;
  int iVar3;
  short local_60;
  byte bStack_5d;
  undefined1 uStack_5c;
  char cStack_5b;
  short sStack_5a;
  char cStack_57;
  char cStack_56;
  byte bStack_55;
  short local_54;
  short local_52;
  byte local_50;
  byte local_4f;
  short sStack_4e;
  byte bStack_4b;
  undefined1 uStack_4a;
  char cStack_49;
  short sStack_48;
  char cStack_45;
  char cStack_44;
  byte bStack_43;
  short local_42;
  short local_40;
  byte local_3e;
  byte local_3d;
  
  get_hv_voltage(&local_60,&bStack_5d);
  if (((bStack_5d == 8) || (bStack_5d == 4)) || (bStack_5d == 2)) {
    hv_voltage_status = bStack_5d;
  }
  else if (bStack_5d == 1) {
    hv_voltage_limits = local_60;
    hv_voltage_status = bStack_5d;
  }
  else if (bStack_5d == 0) {
    hv_voltage_limits = cal_default_hv_voltage;
    hv_voltage_status = bStack_5d;
  }
  local_54 = hv_voltage_limits;
  local_50 = hv_voltage_status;
  get_motor_rpm(&sStack_5a,&bStack_55);
  FUN_00060b94(&cStack_5b,&uStack_5c);
  switch(uStack_5c) {
  case 0:
    DAT_03ff4988 = '\0';
    break;
  case 1:
    DAT_03ff4988 = cStack_5b;
    break;
  case 8:
    DAT_03ff4988 = '\0';
  }
  cVar1 = DAT_03ff4988;
  FUN_00060b84(&cStack_56,&cStack_57);
  if ((cStack_57 == '\x01') && (cVar1 != '\0')) {
    if ((cStack_56 == '\0') || (cStack_56 == '\x01')) {
      bStack_55 = 0;
    }
    else {
      bStack_55 = (cStack_56 == '\x10') * -6 + 8;
    }
  }
  if (((bStack_55 == 8) || (bStack_55 == 4)) || (bStack_55 == 2)) {
    motor_rpm_status = bStack_55;
  }
  else if (bStack_55 == 1) {
    motor_rpm_limits = sStack_5a;
    motor_rpm_status = bStack_55;
  }
  else if (bStack_55 == 0) {
    motor_rpm_limits = cal_default_rpm;
    motor_rpm_status = bStack_55;
  }
  local_52 = motor_rpm_limits;
  local_4f = motor_rpm_status;
  if ((local_50 == 1) && (motor_rpm_status == 1)) {
    assist_power_limit = lookup_2d(&map_assist_power,(int)motor_rpm_limits,(int)local_54);
    regen_power_limit = lookup_2d(&map_regen_power,(int)local_52,(int)local_54);
    iVar3 = (int)local_52;
    if (iVar3 == 0) {
      iVar3 = 1;
    }
    assist_torque_from_map = sat_s16((int)((uint)(assist_power_limit * 0x254d) / 10) / iVar3);
    regen_torque_from_map = sat_s16((int)((uint)(regen_power_limit * 0x254d) / 10) / iVar3);
  }
  else {
    assist_torque_from_map = cal_assist_torque_default;
    regen_torque_from_map = cal_regen_torque_default;
  }
  get_hv_voltage(&sStack_4e,&bStack_4b);
  if (((bStack_4b == 8) || (bStack_4b == 4)) || (bStack_4b == 2)) {
    hv_voltage_status = bStack_4b;
  }
  else if (bStack_4b == 1) {
    hv_voltage_limits = sStack_4e;
    hv_voltage_status = bStack_4b;
  }
  else if (bStack_4b == 0) {
    hv_voltage_limits = cal_default_hv_voltage;
    hv_voltage_status = bStack_4b;
  }
  local_42 = hv_voltage_limits;
  local_3e = hv_voltage_status;
  get_motor_rpm(&sStack_48,&bStack_43);
  FUN_00060b94(&cStack_49,&uStack_4a);
  switch(uStack_4a) {
  case 0:
    DAT_03ff4988 = '\0';
    break;
  case 1:
    DAT_03ff4988 = cStack_49;
    break;
  case 8:
    DAT_03ff4988 = '\0';
  }
  cVar1 = DAT_03ff4988;
  FUN_00060b84(&cStack_44,&cStack_45);
  if ((cStack_45 == '\x01') && (cVar1 != '\0')) {
    if ((cStack_44 == '\0') || (cStack_44 == '\x01')) {
      bStack_43 = 0;
    }
    else {
      bStack_43 = (cStack_44 == '\x10') * -6 + 8;
    }
  }
  if (((bStack_43 == 8) || (bStack_43 == 4)) || (bStack_43 == 2)) {
    motor_rpm_status = bStack_43;
  }
  else if (bStack_43 == 1) {
    motor_rpm_limits = sStack_48;
    motor_rpm_status = bStack_43;
  }
  else if (bStack_43 == 0) {
    motor_rpm_limits = cal_default_rpm;
    motor_rpm_status = bStack_43;
  }
  local_40 = motor_rpm_limits;
  local_3d = motor_rpm_status;
  if ((local_3e == 1) && (motor_rpm_status == 1)) {
    angle_limit_max_map_inf =
         lookup_2d(&map_angle_limit_max_inf,(int)motor_rpm_limits,(int)local_42);
    angle_limit_min_map_inf = lookup_2d(&map_angle_limit_min_inf,(int)local_40,(int)local_42);
  }
  else {
    angle_limit_max_map_inf = cal_angle_max_default;
    angle_limit_min_map_inf = cal_angle_min_default;
  }
  sVar2 = cal_torque_clamp_max;
  if (assist_torque_from_map < cal_torque_clamp_max) {
    sVar2 = assist_torque_from_map;
  }
  if (thermal_limit_max < sVar2) {
    sVar2 = thermal_limit_max;
  }
  if (temperature_limit_max < sVar2) {
    sVar2 = temperature_limit_max;
  }
  *param_1 = sVar2;
  sVar2 = cal_torque_clamp_min;
  if (cal_torque_clamp_min < regen_torque_from_map) {
    sVar2 = regen_torque_from_map;
  }
  if (sVar2 < thermal_limit_min) {
    sVar2 = thermal_limit_min;
  }
  if (sVar2 < temperature_limit_min) {
    sVar2 = temperature_limit_min;
  }
  *param_2 = sVar2;
  *param_3 = angle_limit_max_map_inf;
  *param_4 = angle_limit_min_map_inf;
  return;
}

/* ---- can_tx_tunnel at 0x4f508, called by: can_and_limits_task */
/* [verified] (id, length, data): puts a frame into the BECM tunnel buffer */

void can_tx_tunnel(short param_1,char param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  byte *pbVar8;
  
  iVar2 = (int)param_1;
  iVar3 = (int)param_2;
  iVar4 = tunnel_tx_route();
  if (iVar4 == 1) {
    FUN_00060db4(iVar2,iVar3,param_3);
  }
  else if (iVar4 == 2) {
    uVar5 = tunnel_tx_offset(iVar2);
    iVar2 = FUN_0004c394(uVar5,0x28);
    if (8 < iVar3) {
      iVar3 = 8;
    }
    if (0 < iVar3) {
      iVar4 = 0;
      do {
        iVar6 = iVar2 + iVar4;
        pbVar8 = (byte *)(param_3 + iVar4);
        iVar4 = iVar4 + 1;
        becm_tunnel_tx_payload[iVar6] = *pbVar8;
      } while (iVar4 < iVar3);
    }
  }
  else if (iVar4 == 3) {
    uVar5 = tunnel_tx_offset(iVar2);
    iVar6 = FUN_0004c394(uVar5,0x28);
    iVar4 = iVar3;
    if (8 < iVar3) {
      iVar4 = 8;
    }
    iVar7 = 0;
    if (0 < iVar4) {
      do {
        iVar1 = iVar6 + iVar7;
        pbVar8 = (byte *)(param_3 + iVar7);
        iVar7 = iVar7 + 1;
        becm_tunnel_tx_payload[iVar1] = *pbVar8;
      } while (iVar7 < iVar4);
    }
    FUN_00060db4(iVar2,iVar3,param_3);
  }
  return;
}

/* ---- can_rx_supervise at 0x4fd08, called by: can_and_limits_task */
/* [verified] (id, slot, bus, enabled, ...): timeout state and field decode; bus 0 = F-CAN, bus 1 =
   I-CAN tunnelled from the BECM */

void can_rx_supervise(short param_1,uint param_2,uint param_3,char param_4,char param_5,char param_6
                     )

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  char cVar4;
  ushort uVar5;
  byte bVar6;
  
  iVar1 = (int)param_1;
  param_2 = param_2 & 0xff;
  param_3 = param_3 & 0xff;
  iVar2 = (int)param_4;
  if (iVar2 == 0) {
    bVar6 = 0x11;
    goto LAB_00051106;
  }
  bVar6 = (&DAT_03ff51ec)[param_2];
  if (param_5 == '\0') {
    cVar4 = (&DAT_03ff521a)[param_3];
  }
  else {
    cVar4 = '\x05';
  }
  if (bVar6 != 1) {
    if (bVar6 == 2) {
      if (cVar4 == '\x01') {
        *(undefined2 *)(&DAT_03ff5ba2 + param_2 * 2) = 0;
        bVar6 = 0;
      }
      else if ((cVar4 == '\x02') &&
              (iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2), iVar1 == 0)) {
        if (param_3 == 0) {
          if (param_2 == 0) {
            DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
            vehicle_speed_inf = DAT_03ff522e / 100;
            DAT_03ff5228 = DAT_03ff51b3;
            DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
            DAT_03ff522c = vehicle_speed_inf;
          }
          else if (param_2 == 1) {
            DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
            DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
            DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
          }
          else if (param_2 == 6) {
            DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
            DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
          }
        }
        else if (param_2 == 2) {
          rx_115_mode = bRam03ff51bd;
          rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
          DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
          DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
          DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
          DAT_03ff5225 =
               DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
               bRam03ff51c2 & 2;
          DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
          if ((bool)DAT_03ff521e) {
            DAT_03ff5221 = 1;
          }
          else {
            DAT_03ff5221 = 0xff;
          }
          DAT_03ff521d = 0;
          DAT_03ff5222 = uRam03ff51c3;
          DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
          rx_115_mode_used = rx_115_mode;
        }
        else if (param_2 == 5) {
          DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
          DAT_03ff5234 = uRam03ff51da;
          DAT_03ff5231 = (bRam03ff51db & 8) != 0;
          DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
          DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
          DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
        }
        else if (param_2 == 3) {
          DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
          DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
          DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
          DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
          DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
          DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
          DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
          DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
          DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
          DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
          DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
          DAT_03ff5240 = DAT_03ff523e;
        }
        else if (param_2 == 4) {
          DAT_03ff5248 = uRam03ff51cd;
          DAT_03ff5247 = uRam03ff51ce;
          DAT_03ff5246 = uRam03ff51d2;
          DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
        }
      }
      goto LAB_00051106;
    }
    if (bVar6 == 4) {
      if (cVar4 == '\x01') {
        if (param_6 == '\0') {
          iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
          if (iVar1 == 0) {
            if (param_3 == 0) {
              if (param_2 == 0) {
                DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
                vehicle_speed_inf = DAT_03ff522e / 100;
                DAT_03ff5228 = DAT_03ff51b3;
                DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
                DAT_03ff522c = vehicle_speed_inf;
              }
              else if (param_2 == 1) {
                DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
                DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
                DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
              }
              else if (param_2 == 6) {
                DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
                DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
              }
            }
            else if (param_2 == 2) {
              rx_115_mode = bRam03ff51bd;
              rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
              DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
              DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
              DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
              DAT_03ff5225 =
                   DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
                   bRam03ff51c2 & 2;
              DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
              if ((bool)DAT_03ff521e) {
                DAT_03ff5221 = 1;
              }
              else {
                DAT_03ff5221 = 0xff;
              }
              DAT_03ff521d = 0;
              DAT_03ff5222 = uRam03ff51c3;
              DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
              rx_115_mode_used = rx_115_mode;
            }
            else if (param_2 == 5) {
              DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
              DAT_03ff5234 = uRam03ff51da;
              DAT_03ff5231 = (bRam03ff51db & 8) != 0;
              DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
              DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
              DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
            }
            else if (param_2 == 3) {
              DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
              DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
              DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
              DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
              DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
              DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
              DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
              DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
              DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
              DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
              DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
              DAT_03ff5240 = DAT_03ff523e;
            }
            else if (param_2 == 4) {
              DAT_03ff5248 = uRam03ff51cd;
              DAT_03ff5247 = uRam03ff51ce;
              DAT_03ff5246 = uRam03ff51d2;
              DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
            }
            iVar1 = param_2 * 2;
            *(undefined2 *)(&DAT_03ff5ba2 + iVar1) = 0;
            *(undefined2 *)(&DAT_03ff5b94 + iVar1) = 0;
            *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
            bVar6 = 1;
          }
          else {
            iVar2 = param_2 * 2;
            if (iVar1 == 1) {
              if (*(short *)(&DAT_0001a210 + iVar2) <= *(short *)(&DAT_03ff5ba2 + iVar2)) {
                (&DAT_03ff51fa)[param_2] = 1;
                bVar6 = 8;
              }
            }
            else {
              *(short *)(&DAT_03ff5ba2 + iVar2) = 0;
              uVar5 = *(ushort *)(&DAT_03ff5202 + iVar2) + 1;
              *(ushort *)(&DAT_03ff5202 + iVar2) = uVar5;
              if (iVar1 == 3) {
                if (*(ushort *)(&DAT_0001a248 + iVar2) <= uVar5) {
                  (&DAT_03ff51fa)[param_2] = 3;
                  bVar6 = 8;
                }
              }
              else if (*(ushort *)(&DAT_0001a264 + iVar2) <= uVar5) {
                (&DAT_03ff51fa)[param_2] = 2;
                bVar6 = 8;
              }
            }
          }
        }
        else {
          (&DAT_03ff51fa)[param_2] = 4;
          bVar6 = 8;
        }
      }
      else {
        bVar6 = 0x61;
      }
      goto LAB_00051106;
    }
    if (bVar6 == 8) {
      if (param_3 == 0) {
        if (param_2 == 0) {
          DAT_03ff522c = 0xff;
        }
      }
      else if (param_2 == 2) {
        rx_115_mode = 0;
        rx_115_torque_request = 0;
        DAT_03ff521e = 0;
        DAT_03ff521d = 1;
      }
      else if (((param_2 != 5) && (param_2 != 3)) && (param_2 == 4)) {
        DAT_03ff5248 = 0;
        DAT_03ff5247 = 0xff;
        DAT_03ff5246 = 0xff;
      }
      goto LAB_00051106;
    }
    if (bVar6 != 0x11) {
      if (bVar6 == 0x61) {
        switch(cVar4) {
        case '\x01':
          *(undefined2 *)(&DAT_03ff5ba2 + param_2 * 2) = 0;
          bVar6 = 0;
          break;
        default:
          if (param_3 == 0) {
            if (param_2 == 0) {
              DAT_03ff522c = 0xff;
            }
          }
          else if (param_2 == 2) {
            rx_115_mode = 0;
            rx_115_torque_request = 0;
            DAT_03ff521e = 0;
            DAT_03ff521d = 1;
          }
          else if (((param_2 != 5) && (param_2 != 3)) && (param_2 == 4)) {
            DAT_03ff5248 = 0;
            DAT_03ff5247 = 0xff;
            DAT_03ff5246 = 0xff;
          }
          bVar6 = 2;
          break;
        case '\x04':
          bVar6 = 0x61;
          break;
        case '\x05':
          bVar6 = 2;
          break;
        case '\x06':
          iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
          if (iVar1 == 0) {
            *(short *)(&DAT_03ff5ba2 + param_2 * 2) = 0;
            if (param_3 == 0) {
              if (param_2 == 0) {
                DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
                vehicle_speed_inf = DAT_03ff522e / 100;
                DAT_03ff5228 = DAT_03ff51b3;
                DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
                DAT_03ff522c = vehicle_speed_inf;
              }
              else if (param_2 == 1) {
                DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
                DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
                DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
              }
              else if (param_2 == 6) {
                DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
                DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
              }
            }
            else if (param_2 == 2) {
              rx_115_mode = bRam03ff51bd;
              rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
              DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
              DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
              DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
              DAT_03ff5225 =
                   DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
                   bRam03ff51c2 & 2;
              DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
              if ((bool)DAT_03ff521e) {
                DAT_03ff5221 = 1;
              }
              else {
                DAT_03ff5221 = 0xff;
              }
              DAT_03ff521d = 0;
              DAT_03ff5222 = uRam03ff51c3;
              DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
              rx_115_mode_used = rx_115_mode;
            }
            else if (param_2 == 5) {
              DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
              DAT_03ff5234 = uRam03ff51da;
              DAT_03ff5231 = (bRam03ff51db & 8) != 0;
              DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
              DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
              DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
            }
            else if (param_2 == 3) {
              DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
              DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
              DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
              DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
              DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
              DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
              DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
              DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
              DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
              DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
              DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
              DAT_03ff5240 = DAT_03ff523e;
            }
            else if (param_2 == 4) {
              DAT_03ff5248 = uRam03ff51cd;
              DAT_03ff5247 = uRam03ff51ce;
              DAT_03ff5246 = uRam03ff51d2;
              DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
            }
          }
          else if (*(short *)(&DAT_0001a210 + param_2 * 2) <=
                   *(short *)(&DAT_03ff5ba2 + param_2 * 2)) {
            if (param_3 == 0) {
              if (param_2 == 0) {
                DAT_03ff522c = 0xff;
              }
            }
            else if (param_2 == 2) {
              rx_115_mode = 0;
              rx_115_torque_request = 0;
              DAT_03ff521e = 0;
              DAT_03ff521d = 1;
            }
            else if (((param_2 != 5) && (param_2 != 3)) && (param_2 == 4)) {
              DAT_03ff5248 = 0;
              DAT_03ff5247 = 0xff;
              DAT_03ff5246 = 0xff;
            }
            bVar6 = 2;
          }
        }
      }
      else {
        iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
        if (iVar1 == 0) {
          if (param_3 == 0) {
            if (param_2 == 0) {
              DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
              vehicle_speed_inf = DAT_03ff522e / 100;
              DAT_03ff5228 = DAT_03ff51b3;
              DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
              DAT_03ff522c = vehicle_speed_inf;
            }
            else if (param_2 == 1) {
              DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
              DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
              DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
            }
            else if (param_2 == 6) {
              DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
              DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
            }
          }
          else if (param_2 == 2) {
            rx_115_mode = bRam03ff51bd;
            rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
            DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
            DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
            DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
            DAT_03ff5225 =
                 DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
                 bRam03ff51c2 & 2;
            DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
            if ((bool)DAT_03ff521e) {
              DAT_03ff5221 = 1;
            }
            else {
              DAT_03ff5221 = 0xff;
            }
            DAT_03ff521d = 0;
            DAT_03ff5222 = uRam03ff51c3;
            DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
            rx_115_mode_used = rx_115_mode;
          }
          else if (param_2 == 5) {
            DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
            DAT_03ff5234 = uRam03ff51da;
            DAT_03ff5231 = (bRam03ff51db & 8) != 0;
            DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
            DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
            DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
          }
          else if (param_2 == 3) {
            DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
            DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
            DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
            DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
            DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
            DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
            DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
            DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
            DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
            DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
            DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
            DAT_03ff5240 = DAT_03ff523e;
          }
          else if (param_2 == 4) {
            DAT_03ff5248 = uRam03ff51cd;
            DAT_03ff5247 = uRam03ff51ce;
            DAT_03ff5246 = uRam03ff51d2;
            DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
          }
          iVar1 = param_2 * 2;
          *(undefined2 *)(&DAT_03ff5ba2 + iVar1) = 0;
          *(undefined2 *)(&DAT_03ff5b94 + iVar1) = 0;
          *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
          bVar6 = 1;
        }
        else {
          iVar1 = param_2 * 2;
          if (*(short *)(&DAT_03ff5ba2 + iVar1) < *(short *)(&DAT_0001a22c + iVar1)) {
            bVar6 = 0;
          }
          else {
            *(short *)(&DAT_03ff5ba2 + iVar1) = 0;
            *(undefined2 *)(&DAT_03ff5b94 + iVar1) = 0;
            *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
            bVar6 = 1;
          }
        }
      }
      goto LAB_00051106;
    }
  }
  if (cVar4 == '\x01') {
    if (param_6 == '\0') {
      iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
      if (iVar1 == 0) {
        if (param_3 == 0) {
          if (param_2 == 0) {
            DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
            vehicle_speed_inf = DAT_03ff522e / 100;
            DAT_03ff5228 = DAT_03ff51b3;
            DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
            DAT_03ff522c = vehicle_speed_inf;
          }
          else if (param_2 == 1) {
            DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
            DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
            DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
          }
          else if (param_2 == 6) {
            DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
            DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
          }
        }
        else if (param_2 == 2) {
          rx_115_mode = bRam03ff51bd;
          rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
          DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
          DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
          DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
          DAT_03ff5225 =
               DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
               bRam03ff51c2 & 2;
          DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
          if ((bool)DAT_03ff521e) {
            DAT_03ff5221 = 1;
          }
          else {
            DAT_03ff5221 = 0xff;
          }
          DAT_03ff521d = 0;
          DAT_03ff5222 = uRam03ff51c3;
          DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
          rx_115_mode_used = rx_115_mode;
        }
        else if (param_2 == 5) {
          DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
          DAT_03ff5234 = uRam03ff51da;
          DAT_03ff5231 = (bRam03ff51db & 8) != 0;
          DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
          DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
          DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
        }
        else if (param_2 == 3) {
          DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
          DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
          DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
          DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
          DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
          DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
          DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
          DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
          DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
          DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
          DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
          DAT_03ff5240 = DAT_03ff523e;
        }
        else if (param_2 == 4) {
          DAT_03ff5248 = uRam03ff51cd;
          DAT_03ff5247 = uRam03ff51ce;
          DAT_03ff5246 = uRam03ff51d2;
          DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
        }
        iVar1 = param_2 * 2;
        *(undefined2 *)(&DAT_03ff5ba2 + iVar1) = 0;
        *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
        bVar6 = (*(short *)(&DAT_0001a23a + iVar1) <= *(short *)(&DAT_03ff5b94 + iVar1)) *
                '\x10' + 1;
      }
      else {
        iVar2 = param_2 * 2;
        if (iVar1 == 1) {
          if (*(short *)(&DAT_0001a21e + iVar2) <= *(short *)(&DAT_03ff5ba2 + iVar2)) {
            bVar6 = 4;
          }
        }
        else {
          *(short *)(&DAT_03ff5ba2 + iVar2) = 0;
          uVar5 = *(ushort *)(&DAT_03ff5202 + iVar2) + 1;
          *(ushort *)(&DAT_03ff5202 + iVar2) = uVar5;
          if (*(ushort *)(&DAT_0001a256 + iVar2) <= uVar5) {
            bVar6 = 4;
          }
        }
      }
    }
    else {
      bVar6 = 4;
    }
  }
  else {
    bVar6 = 0x61;
  }
LAB_00051106:
  (&DAT_03ff51ec)[param_2] = bVar6;
  uVar3 = FUN_0004f72c(bVar6 & 0xf,(&DAT_03ff51e5)[param_2]);
  (&DAT_03ff51e5)[param_2] = uVar3;
  return;
}

/* ---- hv_sense_frame_decode at 0x51358, called by: motor_control_task */
/* [verified] UARTC0 frame from the isolated HV side: DC-link voltage, status bits, temperature */

undefined4 hv_sense_frame_decode(void)

{
  byte bVar1;
  ushort uVar2;
  bool bVar3;
  int iVar4;
  
  if (0x7f < hv_sense_frame[0]) {
    if (hv_sense_frame[0] == 0xcc) {
      hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
      hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
      DAT_03ff53e2 = hv_sense_frame[3];
      DAT_03ff53e3 = hv_sense_frame[4];
      iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                              cal_hv_voltage_gain,0x10);
      hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
      if (cal_hv_voltage_min_valid < hv_voltage_q8) {
        hv_voltage_inverse =
             0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
      }
      else {
        hv_voltage_inverse = cal_1a334;
      }
      DAT_03ff53d5 = 1;
      return 0;
    }
    if (hv_sense_frame[0] < 0xcd) {
      if (hv_sense_frame[0] == 0x9e) {
        hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
        hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
        if ((DAT_03ff4ba4 == '\0' & DAT_03ff53d8 & DAT_03ff4ba1 == '\0') != 0) {
          DAT_03ff4ba6 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
          bVar3 = true;
          DAT_03ff4ba1 = '\x01';
          iVar4 = 0;
          do {
            if ((&DAT_03ff4ba0)[iVar4] == '\0') {
              bVar3 = false;
            }
            iVar4 = (int)(char)((char)iVar4 + '\x01');
          } while ((iVar4 < 4) && (bVar3));
          if (bVar3) {
            DAT_03ff906b = DAT_03ff4ba5;
            DAT_03ff906d = DAT_03ff4ba7;
            DAT_03ff906e = DAT_03ff4ba8;
            DAT_03ff906a = 1;
            DAT_03ff4ba4 = '\x01';
            DAT_03ff906c = DAT_03ff4ba6;
          }
        }
        iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                cal_hv_voltage_gain,0x10);
        hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
        if (cal_hv_voltage_min_valid < hv_voltage_q8) {
          hv_voltage_inverse =
               0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
        }
        else {
          hv_voltage_inverse = cal_1a334;
        }
        return 0;
      }
      if (hv_sense_frame[0] < 0x9f) {
        if (hv_sense_frame[0] == 0x87) {
          hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
          hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
          DAT_03ff53e6 = hv_sense_frame[3];
          DAT_03ff53e7 = hv_sense_frame[4];
          iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                  cal_hv_voltage_gain,0x10);
          hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
          if (cal_hv_voltage_min_valid < hv_voltage_q8) {
            hv_voltage_inverse =
                 0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            hv_voltage_inverse = cal_1a334;
          }
          DAT_03ff53d7 = 1;
          return 0;
        }
        if (hv_sense_frame[0] < 0x88) {
          if (hv_sense_frame[0] == 0x80) {
            hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
            hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
            DAT_03ff53e4 = hv_sense_frame[3];
            DAT_03ff53e5 = hv_sense_frame[4];
            iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                    cal_hv_voltage_gain,0x10);
            hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
            if (cal_hv_voltage_min_valid < hv_voltage_q8) {
              hv_voltage_inverse =
                   0x40000000 /
                   ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
            }
            else {
              hv_voltage_inverse = cal_1a334;
            }
            DAT_03ff53d6 = 1;
            return 0;
          }
        }
        else if (hv_sense_frame[0] == 0x99) {
          hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
          hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
          iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                  cal_hv_voltage_gain,0x10);
          hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
          if (cal_hv_voltage_min_valid < hv_voltage_q8) {
            hv_voltage_inverse =
                 0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            hv_voltage_inverse = cal_1a334;
          }
          DAT_03ff53d8 = (hv_sense_frame[4] & 2) == 2;
          if ((DAT_03ff4ba4 == '\0' && (bool)DAT_03ff53d8) && DAT_03ff4ba0 == '\0') {
            iVar4 = 0;
            DAT_03ff4ba5 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
            bVar3 = true;
            DAT_03ff4ba0 = '\x01';
            do {
              if ((&DAT_03ff4ba0)[iVar4] == '\0') {
                bVar3 = false;
              }
              iVar4 = (int)(char)((char)iVar4 + '\x01');
            } while ((iVar4 < 4) && (bVar3));
            if (bVar3) {
              DAT_03ff906c = DAT_03ff4ba6;
              DAT_03ff906d = DAT_03ff4ba7;
              DAT_03ff906e = DAT_03ff4ba8;
              DAT_03ff906a = 1;
              DAT_03ff4ba4 = '\x01';
              DAT_03ff906b = DAT_03ff4ba5;
            }
          }
          return 0;
        }
      }
      else {
        if (hv_sense_frame[0] == 0xcb) {
          hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
          hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
          DAT_03ff53e0 = hv_sense_frame[3];
          DAT_03ff53e1 = hv_sense_frame[4];
          iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                  cal_hv_voltage_gain,0x10);
          hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
          if (cal_hv_voltage_min_valid < hv_voltage_q8) {
            hv_voltage_inverse =
                 0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            hv_voltage_inverse = cal_1a334;
          }
          DAT_03ff53d4 = 1;
          return 0;
        }
        if ((hv_sense_frame[0] < 0xcc) && (hv_sense_frame[0] == 0xaa)) {
          hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
          hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
          if ((DAT_03ff4ba4 == '\0' & DAT_03ff53d8 & DAT_03ff4ba2 == '\0') != 0) {
            DAT_03ff4ba7 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
            bVar3 = true;
            DAT_03ff4ba2 = '\x01';
            iVar4 = 0;
            do {
              if ((&DAT_03ff4ba0)[iVar4] == '\0') {
                bVar3 = false;
              }
              iVar4 = (int)(char)((char)iVar4 + '\x01');
            } while ((iVar4 < 4) && (bVar3));
            if (bVar3) {
              DAT_03ff906b = DAT_03ff4ba5;
              DAT_03ff906c = DAT_03ff4ba6;
              DAT_03ff906e = DAT_03ff4ba8;
              DAT_03ff906a = 1;
              DAT_03ff4ba4 = '\x01';
              DAT_03ff906d = DAT_03ff4ba7;
            }
          }
          iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                  cal_hv_voltage_gain,0x10);
          hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
          if (cal_hv_voltage_min_valid < hv_voltage_q8) {
            hv_voltage_inverse =
                 0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            hv_voltage_inverse = cal_1a334;
          }
          return 0;
        }
      }
    }
    else {
      if (hv_sense_frame[0] == 0xf8) {
        hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
        hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
        uVar2 = (ushort)hv_sense_frame[3];
        bVar1 = hv_sense_frame[4] >> 6;
        DAT_03ff53db = (hv_sense_frame[4] & 8) == 8;
        DAT_03ff53dd = (hv_sense_frame[4] & 4) == 4;
        DAT_03ff53e8 = hv_sense_frame[4] & 3;
        iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                cal_hv_voltage_gain,0x10);
        hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
        if (cal_hv_voltage_min_valid < hv_voltage_q8) {
          hv_voltage_inverse =
               0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
        }
        else {
          hv_voltage_inverse = cal_1a334;
        }
        DAT_03ff53ec = (uVar2 * 2 + (ushort)bVar1 & 0xff) * 10 + -500;
        return 0;
      }
      if (hv_sense_frame[0] < 0xf9) {
        if (hv_sense_frame[0] == 0xe6) {
          hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
          hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
          uVar2 = (ushort)hv_sense_frame[3];
          bVar1 = hv_sense_frame[4] >> 6;
          DAT_03ff53d9 = (hv_sense_frame[4] & 2) == 2;
          DAT_03ff53de = (hv_sense_frame[4] & 1) == 1;
          iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                  cal_hv_voltage_gain,0x10);
          hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
          if (cal_hv_voltage_min_valid < hv_voltage_q8) {
            hv_voltage_inverse =
                 0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
          }
          else {
            hv_voltage_inverse = cal_1a334;
          }
          DAT_03ff53ea = (uVar2 * 2 + (ushort)bVar1 & 0xff) * 10 + -500;
          return 0;
        }
      }
      else if (hv_sense_frame[0] == 0xff) {
        hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
        hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
        if ((DAT_03ff4ba4 == '\0' & DAT_03ff53d8 & DAT_03ff4ba3 == '\0') != 0) {
          DAT_03ff4ba8 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
          bVar3 = true;
          DAT_03ff4ba3 = '\x01';
          iVar4 = 0;
          do {
            if ((&DAT_03ff4ba0)[iVar4] == '\0') {
              bVar3 = false;
            }
            iVar4 = (int)(char)((char)iVar4 + '\x01');
          } while ((iVar4 < 4) && (bVar3));
          if (bVar3) {
            DAT_03ff906b = DAT_03ff4ba5;
            DAT_03ff906c = DAT_03ff4ba6;
            DAT_03ff906d = DAT_03ff4ba7;
            DAT_03ff906a = 1;
            DAT_03ff4ba4 = '\x01';
            DAT_03ff906e = DAT_03ff4ba8;
          }
        }
        iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                                cal_hv_voltage_gain,0x10);
        hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
        if (cal_hv_voltage_min_valid < hv_voltage_q8) {
          hv_voltage_inverse =
               0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
        }
        else {
          hv_voltage_inverse = cal_1a334;
        }
        return 0;
      }
    }
  }
  DAT_03ff53df = DAT_03ff53df + '\x01';
  return 1;
}

/* ---- set_drive_request at 0x5200c, called by: drive_mode_task */
/* [verified] (on, drive mode, torque Q8 Nm, speed?, angle?, control method, ...) */

void set_drive_request(char param_1,byte param_2,int param_3,undefined4 param_4,undefined2 param_5,
                      byte param_6,undefined1 param_7,undefined1 param_8)

{
  DAT_03ff4cc4 = param_5;
  DAT_03ff4cb6 = param_6;
  DAT_03ff4cbc = param_7;
  DAT_03ff4cb7 = param_8;
  DAT_03ff4cb4 = param_1;
  DAT_03ff4cba = param_2;
  DAT_03ff4cd0 = param_4;
  DAT_03ff4cd8 = param_3;
  DAT_03ff54b4 = param_1;
  FUN_00048250();
  DAT_03ff5151 = param_7;
  control_method = param_6;
  drive_mode_request_inf = param_2;
  torque_request_q8 = param_3;
  DAT_03ff5084 = param_4;
  DAT_03ff5082 = param_5;
  DAT_03ff5384 = param_8;
  DAT_03ff5295 = param_1 != '\0';
  return;
}

/* ---- drive_mode_task at 0x5288c, called by: FUN_00031834 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [verified] mode state machine: turns the 0x115 command into a drive request */

void drive_mode_task(void)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  byte bVar7;
  ushort uVar8;
  int iVar9;
  byte bVar10;
  char cVar11;
  byte *pbVar12;
  byte *pbVar13;
  uint uVar14;
  char cVar15;
  char cVar16;
  short sVar17;
  byte bVar18;
  byte bVar19;
  byte bVar20;
  undefined1 uVar21;
  uint uVar22;
  undefined2 uStack_cc;
  short sStack_ca;
  undefined1 local_c7;
  undefined1 local_c6;
  undefined1 local_c5;
  short asStack_c4 [3];
  byte bStack_bd;
  int iStack_bc;
  int iStack_b8;
  byte bStack_b1;
  byte bStack_b0;
  byte bStack_af;
  undefined2 uStack_ae;
  ushort uStack_ac;
  ushort uStack_aa;
  undefined2 uStack_a8;
  short sStack_a6;
  int iStack_a4;
  undefined2 uStack_9e;
  undefined2 uStack_9c;
  undefined2 uStack_9a;
  int *piStack_98;
  byte bStack_94;
  byte bStack_93;
  undefined2 uStack_92;
  undefined2 uStack_90;
  byte bStack_8d;
  undefined2 uStack_8c;
  byte bStack_8a;
  char cStack_89;
  int *piStack_88;
  byte bStack_82;
  byte bStack_81;
  undefined2 uStack_80;
  undefined2 uStack_7e;
  byte bStack_7b;
  undefined2 uStack_7a;
  byte bStack_78;
  char cStack_77;
  ushort uStack_76;
  int *piStack_74;
  ushort uStack_70;
  ushort uStack_6e;
  ushort local_6c;
  undefined2 uStack_6a;
  int iStack_68;
  int local_64;
  int local_60;
  int local_5c;
  ushort uStack_56;
  ushort uStack_54;
  ushort uStack_52;
  char cStack_4f;
  char local_4e;
  char local_4d;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  undefined2 uStack_3c;
  undefined1 uStack_3a;
  byte local_39;
  byte bStack_38;
  undefined1 local_37;
  char local_35;
  int iStack_34;
  char local_2f;
  char local_2e;
  char local_2d;
  
  local_c5 = 0;
  local_c6 = 0;
  local_c7 = 0;
  uStack_cc = 0;
  sStack_ca = 0;
  critical_enter_inf(5);
  cVar16 = DAT_03ff4c64;
  local_c5 = DAT_03ff4c66;
  local_c6 = DAT_03ff4c67;
  local_c7 = DAT_03ff4c68;
  critical_exit_inf();
  get_supply_voltages_inf(&uStack_cc,&sStack_ca);
  bVar20 = DAT_03ff4d4a;
  cVar15 = DAT_03ff4d48;
  if (DAT_03ff5393 == '\x01') {
    if (sStack_ca < DAT_03ff53ca) {
      DAT_03ff5393 = '\x02';
      DAT_03ff5b76 = DAT_03ff53a2;
    }
  }
  else if (sStack_ca < DAT_03ff53b6) {
    DAT_03ff5b76 = DAT_03ff53a2;
  }
  else if (DAT_03ff5b76 == 0) {
    DAT_03ff5393 = '\x01';
  }
  if (0x24 < DAT_03ff5296) goto LAB_0005296a;
  if (DAT_03ff5296 == 0x11) {
LAB_00052a5c:
    if (DAT_03ff5293 == '\0') {
      if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
        iVar9 = FUN_0004a134();
        cVar16 = DAT_03ff4d48;
        if (iVar9 == 0) {
          if (DAT_03ff5296 != 0x11) {
            if (DAT_03ff5295 == '\x01') {
              if (cal_1a280 <= DAT_03ff5bb2) {
                bVar20 = (byte)_DAT_03ff4df0;
                if ((DAT_03ff4e6c == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0') &&
                    (&DAT_03ff4cf9)[bVar20] == '\0') {
                  bVar18 = 1;
                  DAT_03ff4e6c = '\x01';
                  critical_enter_inf(8);
                  iVar9 = 0;
                  do {
                    if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar16) {
                      bVar18 = bVar18 & (&DAT_03ff4e61)[iVar9];
                    }
                    if (cVar16 == (&DAT_03ff4d20)[iVar9 * 4]) {
                      bVar18 = bVar18 & (&DAT_03ff4e62)[iVar9];
                    }
                    if (cVar16 == (&DAT_03ff4d24)[iVar9 * 4]) {
                      bVar18 = bVar18 & (&DAT_03ff4e63)[iVar9];
                    }
                    iVar9 = iVar9 + 3;
                  } while (iVar9 < 0x1b);
                  if (bVar18 != 0) {
                    (&DAT_03ff4e7c)[bVar20] = bVar18;
                  }
                  critical_exit_inf();
                }
                DAT_03ff5296 = 0x11;
              }
            }
            else {
              DAT_03ff5bb2 = 0;
            }
          }
        }
        else {
          DAT_03ff4e9c = 1;
          if (DAT_03ff5294 != 0xff) {
            DAT_03ff5294 = DAT_03ff5294 + 1;
          }
          DAT_03ff5bb2 = 0;
          DAT_03ff5bb0 = 0;
          DAT_03ff5296 = 0x14;
        }
      }
      else {
        DAT_03ff5296 = 2;
      }
    }
    else {
      FUN_0004a124(0);
      DAT_03ff5296 = 0x12;
    }
  }
  else if (DAT_03ff5296 < 0x12) {
    if (DAT_03ff5296 == 2) {
      if (DAT_03ff5293 == '\0') {
        if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
          DAT_03ff5296 = 0;
        }
      }
      else {
        FUN_0004a124(0);
        DAT_03ff5296 = 0x12;
      }
    }
    else if (DAT_03ff5296 < 3) {
      if (DAT_03ff5296 == 1) goto LAB_00052a5c;
      if ((1 < DAT_03ff5296) || (DAT_03ff5296 != 0)) goto LAB_0005296a;
      if (DAT_03ff5293 == '\0') {
        if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
          DAT_03ff5294 = 0;
          DAT_03ff5bb2 = 0;
          FUN_0004a124(2);
          DAT_03ff5296 = 1;
        }
        else {
          DAT_03ff5296 = 2;
        }
      }
      else {
        FUN_0004a124(0);
        DAT_03ff5296 = 0x12;
      }
    }
    else {
      if (DAT_03ff5296 != 8) goto LAB_0005296a;
      if ((DAT_03ff5293 != '\0') && (DAT_03ff5292 == '\0')) {
        DAT_03ff5292 = '\x01';
        FUN_0004a124(0);
      }
    }
  }
  else if (DAT_03ff5296 == 0x14) {
LAB_00052bc0:
    if (DAT_03ff5293 == '\0') {
      if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
        if (DAT_03ff5296 == 0x14) {
          if (DAT_03ff5294 < cal_1a27c) {
            if (cal_1a284 <= DAT_03ff5bb0) {
              FUN_0004a124(2);
              DAT_03ff4e9c = 0;
              DAT_03ff5296 = 0x24;
            }
          }
          else {
            uVar6 = (uint)DAT_03ff4df0;
            DAT_03ff4d14 = DAT_03ff4d48;
            critical_enter_inf(8);
            DAT_03ff4ce9 = 1;
            (&DAT_03ff4cf9)[uVar6] = 1;
            DAT_03ff4e6c = '\0';
            (&DAT_03ff4e7c)[uVar6] = 0;
            if (DAT_03ff4cdd == '\0') {
              if (cal_18e26 == 1) {
                DAT_03ff4c98 = DAT_03ff5364;
              }
              else if (cal_18e26 == 2) {
                DAT_03ff4c98 = DAT_03ff5360;
              }
              else if (cal_18e26 == 3) {
                DAT_03ff4c98 = DAT_03ff5368;
              }
              else {
                DAT_03ff4c98 = DAT_03ff536c;
              }
              DAT_03ff4c88 = DAT_03ff5120;
              DAT_03ff4c90 = DAT_03ff5124;
              DAT_03ff4c8c = DAT_03ff5148;
              DAT_03ff4c94 = DAT_03ff514c;
              if (cal_18e27 == 0) {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff5158;
                DAT_03ff4ca8 = DAT_03ff515c;
                critical_exit_inf();
              }
              else {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff50b4;
                DAT_03ff4ca8 = DAT_03ff50b8;
                critical_exit_inf();
              }
              DAT_03ff4ca0 = torque_actual_q8;
              DAT_03ff4c9c = DAT_03ff5094;
              DAT_03ff4cac = DAT_03ff4b64;
              DAT_03ff4d16 = cVar15;
              DAT_03ff4cdd = '\x01';
            }
            DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
            if (DAT_03ff4d15 == 3) {
              DAT_03ff4d15 = 2;
            }
            critical_exit_inf();
            DAT_03ff5296 = 8;
          }
        }
        else {
          iVar9 = FUN_0004a134();
          if (iVar9 == 0) {
            if (cal_1a282 <= DAT_03ff5bb2) {
              DAT_03ff5294 = 0;
              DAT_03ff5bb2 = 0;
              DAT_03ff5296 = 1;
            }
          }
          else {
            DAT_03ff4e9c = 1;
            DAT_03ff5bb0 = 0;
            if (DAT_03ff5294 != 0xff) {
              DAT_03ff5294 = DAT_03ff5294 + 1;
            }
            DAT_03ff5296 = 0x14;
          }
        }
      }
      else {
        DAT_03ff5296 = 2;
      }
    }
    else {
      FUN_0004a124(0);
      DAT_03ff5296 = 0x12;
    }
  }
  else {
    if (DAT_03ff5296 < 0x15) {
      if (DAT_03ff5296 == 0x12) {
        if (DAT_03ff5293 == '\0') {
          if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
            DAT_03ff5296 = 0;
          }
          else {
            FUN_0004a124(2);
            DAT_03ff5296 = 2;
          }
        }
        goto LAB_0005296e;
      }
    }
    else if (DAT_03ff5296 == 0x24) goto LAB_00052bc0;
LAB_0005296a:
    DAT_03ff5296 = 0;
  }
LAB_0005296e:
  uStack_aa = 0;
  uStack_ac = 0;
  FUN_0004a108(&uStack_aa,&uStack_ac);
  asStack_c4[1] = 0;
  asStack_c4[0] = 0;
  get_supply_voltages_inf(asStack_c4 + 1,asStack_c4);
  bVar20 = DAT_03ff5391;
  if (DAT_03ff5391 == 1) {
    if (asStack_c4[0] < DAT_03ff53c6) {
      DAT_03ff5b72 = DAT_03ff539e;
      bVar20 = 2;
    }
  }
  else if (asStack_c4[0] < DAT_03ff53b2) {
    DAT_03ff5b72 = DAT_03ff539e;
  }
  else if (DAT_03ff5b72 == 0) {
    bVar20 = 1;
  }
  asStack_c4[2] = 0;
  DAT_03ff5356 = bVar20;
  DAT_03ff5391 = bVar20;
  if (DAT_03ff5357 == '\x01') {
    iVar9 = 1;
  }
  else {
    iVar9 = FUN_0004a0f8(asStack_c4 + 2);
    if (iVar9 == 1) {
      DAT_03ff5357 = '\x01';
      DAT_03ff4ea4 = 0;
      iVar9 = 1;
    }
    else {
      iVar9 = 2;
      DAT_03ff4ea4 = 1;
    }
  }
  bVar18 = DAT_03ff5351;
  if (cal_18701 == 0) {
    bVar19 = 0x11;
  }
  else {
    if (DAT_03ff5358 == 0) {
      if (bVar20 == 1) {
        DAT_03ff5bb8 = 0;
        DAT_03ff5358 = 1;
        DAT_03ff5388 = 0;
      }
      else {
        DAT_03ff5358 = 2;
      }
    }
    else if (DAT_03ff5358 == 1) {
LAB_00052ff4:
      if (bVar20 == 1) {
        if (DAT_03ff5388 < cal_1a2fe) {
          if (cal_1a2fc <= DAT_03ff5bb8) {
            if (DAT_03ff5388 == 0) {
              if (DAT_03ff5358 != 0x11) {
                DAT_03ff5358 = 0x11;
              }
            }
            else {
              DAT_03ff5bb8 = 0;
              DAT_03ff5388 = 0;
            }
          }
        }
        else {
          DAT_03ff5358 = 8;
        }
      }
      else {
        DAT_03ff5358 = 2;
      }
    }
    else if (DAT_03ff5358 == 2) {
      if (bVar20 == 1) {
        DAT_03ff5358 = 0;
      }
    }
    else if (DAT_03ff5358 != 8) {
      if (DAT_03ff5358 == 0x11) goto LAB_00052ff4;
      DAT_03ff5358 = 0;
    }
    bVar19 = DAT_03ff5358;
  }
  iVar4 = FUN_0004a11c();
  if (iVar4 != 0) {
    FUN_0004a084();
    DAT_03ff5354 = DAT_03ff5354 + 1;
    DAT_03ff5352 = FUN_0004c394(DAT_03ff5352 + 1,(int)cal_1a2f8);
  }
  if (bVar18 == 0) {
    if ((bVar20 == 2) || (iVar9 == 2)) {
      bVar18 = 2;
    }
    else {
      DAT_03ff5bb6 = 0;
      DAT_03ff5352 = 0;
      bVar18 = 1;
      DAT_03ff5350 = 0;
    }
  }
  else if (bVar18 == 1) {
LAB_0005308c:
    if ((bVar20 == 2) || (iVar9 == 2)) {
      DAT_03ff5350 = 0;
      bVar18 = 2;
    }
    else if (DAT_03ff5352 < cal_1a2f8) {
      if (cal_1a2fa <= DAT_03ff5bb6) {
        if (cal_1a2f6 < DAT_03ff5352) {
          DAT_03ff5350 = 0;
        }
        else if (DAT_03ff5350 != 0xff) {
          DAT_03ff5350 = DAT_03ff5350 + 1;
        }
        DAT_03ff5bb6 = 0;
        DAT_03ff5352 = 0;
        if ((DAT_03ff5350 == cal_1a2f4) && (bVar18 != 0x11)) {
          bVar18 = 0x11;
        }
      }
    }
    else {
      bVar18 = 8;
    }
  }
  else if (bVar18 == 2) {
    if ((bVar20 != 2) && (iVar9 != 2)) {
      bVar18 = 0;
    }
  }
  else if (bVar18 != 8) {
    if (bVar18 == 0x11) goto LAB_0005308c;
    bVar18 = 0;
  }
  bVar7 = DAT_03ff52fe;
  if (DAT_03ff52fe == 0) {
    if (DAT_03ff5b66 == 0) {
      DAT_03ff5b66 = cal_1a2cc;
      bVar7 = 1;
    }
  }
  else if (DAT_03ff52fe == 1) {
LAB_00053138:
    if (uStack_ac < cal_1a2d0) {
      DAT_03ff5b66 = cal_1a2ca;
      bVar7 = 4;
    }
    else if (DAT_03ff5b66 == 0) {
      bVar7 = 0x11;
    }
  }
  else if (DAT_03ff52fe == 4) {
    if (uStack_ac < cal_1a2d0) {
      if (DAT_03ff5b66 == 0) {
        bVar7 = 8;
      }
    }
    else {
      DAT_03ff5b66 = cal_1a2cc;
      bVar7 = 1;
    }
  }
  else if (DAT_03ff52fe != 8) {
    if (DAT_03ff52fe == 0x11) goto LAB_00053138;
    bVar7 = 0;
  }
  bStack_bd = DAT_03ff5359;
  if (DAT_03ff5359 == 0) {
    if (DAT_03ff5b68 == 0) {
      DAT_03ff5b68 = cal_1a2cc;
      bStack_bd = 1;
    }
  }
  else if (DAT_03ff5359 == 1) {
LAB_000531c4:
    if (uStack_aa < cal_1a2d0) {
      DAT_03ff5b68 = cal_1a2ca;
      bStack_bd = 4;
    }
    else if (DAT_03ff5b68 == 0) {
      bStack_bd = 0x11;
    }
  }
  else if (DAT_03ff5359 == 4) {
    if (uStack_aa < cal_1a2d0) {
      if (DAT_03ff5b68 == 0) {
        bStack_bd = 8;
      }
    }
    else {
      DAT_03ff5b68 = cal_1a2cc;
      bStack_bd = 1;
    }
  }
  else if (DAT_03ff5359 != 8) {
    if (DAT_03ff5359 == 0x11) goto LAB_000531c4;
    bStack_bd = 0;
  }
  bVar2 = bStack_bd;
  DAT_03ff5359 = bStack_bd;
  DAT_03ff52fe = bVar7;
  DAT_03ff5351 = bVar18;
  if (cal_18700 == 0) {
    bStack_af = bStack_bd;
    iStack_b8 = 0;
    iStack_bc = 0;
    bStack_b1 = bVar18;
    bStack_b0 = bVar7;
    iVar4 = FUN_0004a36c();
    if (cal_1a2d2 == 1) {
      iStack_b8 = DAT_03ff52c4;
    }
    else if (cal_1a2d2 == 2) {
      iStack_b8 = DAT_03ff52c0;
    }
    else if (cal_1a2d2 == 3) {
      iStack_b8 = DAT_03ff52c8;
    }
    else {
      iStack_b8 = motor_speed_signed_q8_inf;
    }
    iVar5 = (int)DAT_03ff5240;
    iStack_bc = iVar5 * 0x100;
    bVar10 = rx_17D_status;
    if ((rx_17D_status == 1) && (DAT_03ff5237 != '\0')) {
      bVar10 = 8;
    }
    if (((((bVar20 & 0xf) == 1) && (iVar9 == 1)) && ((bVar19 & 0xf) == 1)) &&
       ((((bStack_b1 & 0xf) == 1 && ((bStack_b0 & 0xf) == 1)) && ((bStack_af & 0xf) == 1)))) {
      DAT_03ff5300 = '\x01';
    }
    else {
      DAT_03ff5300 = '\x02';
    }
    switch(DAT_03ff52ff) {
    case '\0':
      DAT_03ff5bb4 = 0;
      DAT_03ff52ff = '\x01';
      break;
    case '\x01':
    case '\x11':
      if (DAT_03ff5300 == '\x01') {
        if (bVar10 == 1) {
          if (cal_1a2dc < iStack_bc) {
            DAT_03ff5304 = iStack_b8 + iVar5 * -0x100;
            uVar6 = DAT_03ff5304;
            if ((int)DAT_03ff5304 < 0) {
              uVar6 = ~DAT_03ff5304 + 1;
            }
            if (cal_1a2d8 < (int)uVar6) {
              DAT_03ff5bb4 = 0;
              DAT_03ff52ff = '\x04';
            }
            else if ((DAT_03ff52ff != '\x11') && (cal_1a2d6 <= DAT_03ff5bb4)) {
              DAT_03ff52ff = '\x11';
            }
          }
          else {
            DAT_03ff5bb4 = 0;
          }
        }
        else if ((bVar10 == 2) && (iVar4 == 0)) {
          DAT_03ff5bb4 = 0;
        }
        else {
          DAT_03ff52ff = '\x02';
        }
      }
      else {
        DAT_03ff52ff = '\x02';
      }
      break;
    case '\x02':
      if ((DAT_03ff5300 == '\x01') && (bVar10 == 1)) {
        DAT_03ff52ff = '\0';
      }
      break;
    default:
      DAT_03ff52ff = '\0';
      break;
    case '\x04':
      if (DAT_03ff5300 == '\x01') {
        if (bVar10 == 1) {
          if (cal_1a2dc < iStack_bc) {
            DAT_03ff5304 = iStack_b8 + iVar5 * -0x100;
            uVar6 = DAT_03ff5304;
            if ((int)DAT_03ff5304 < 0) {
              uVar6 = ~DAT_03ff5304 + 1;
            }
            if (cal_1a2d8 < (int)uVar6) {
              if (cal_1a2d4 <= DAT_03ff5bb4) {
                DAT_03ff52ff = '\b';
              }
            }
            else {
              DAT_03ff5bb4 = 0;
              DAT_03ff52ff = '\x01';
            }
          }
          else {
            DAT_03ff5bb4 = 0;
            DAT_03ff52ff = '\x01';
          }
        }
        else if ((bVar10 == 2) && (iVar4 == 0)) {
          DAT_03ff5bb4 = 0;
          DAT_03ff52ff = '\x01';
        }
        else {
          DAT_03ff52ff = '\x02';
        }
      }
      else {
        DAT_03ff52ff = '\x02';
      }
      break;
    case '\b':
      break;
    }
    cVar16 = DAT_03ff52ff;
  }
  else {
    cVar16 = '\x11';
  }
  bVar20 = DAT_03ff4d72;
  cVar15 = DAT_03ff4d70;
  if ((((bVar19 == 8) || (bVar18 == 8)) || (bVar7 == 8)) || ((bVar2 == 8 || (cVar16 == '\b')))) {
    if (DAT_03ff535a != 8) {
      uVar6 = (uint)(byte)DAT_03ff4e04;
      DAT_03ff4d14 = DAT_03ff4d70;
      critical_enter_inf(8);
      DAT_03ff4cf3 = 1;
      (&DAT_03ff4cf9)[uVar6] = 1;
      DAT_03ff4e76 = '\0';
      (&DAT_03ff4e7c)[uVar6] = 0;
      if (DAT_03ff4cdd == '\0') {
        uStack_ae = DAT_03ff535c;
        if (cal_18e26 == 1) {
          DAT_03ff4c98 = DAT_03ff5364;
        }
        else if (cal_18e26 == 2) {
          DAT_03ff4c98 = DAT_03ff5360;
        }
        else if (cal_18e26 == 3) {
          DAT_03ff4c98 = DAT_03ff5368;
        }
        else {
          DAT_03ff4c98 = DAT_03ff536c;
        }
        DAT_03ff4c88 = DAT_03ff5120;
        DAT_03ff4c90 = DAT_03ff5124;
        DAT_03ff4c8c = DAT_03ff5148;
        DAT_03ff4c94 = DAT_03ff514c;
        if (cal_18e27 == 0) {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff5158;
          DAT_03ff4ca8 = DAT_03ff515c;
          critical_exit_inf();
        }
        else {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff50b4;
          DAT_03ff4ca8 = DAT_03ff50b8;
          critical_exit_inf();
        }
        DAT_03ff4ca0 = torque_actual_q8;
        DAT_03ff4c9c = DAT_03ff5094;
        DAT_03ff4cac = DAT_03ff4b64;
        DAT_03ff4d16 = cVar15;
        DAT_03ff4cdd = '\x01';
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
      if (DAT_03ff4d15 == 3) {
        DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
      DAT_03ff535a = 8;
    }
  }
  else if (((bVar19 == 4) || (bVar18 == 4)) ||
          ((bVar7 == 4 || ((bVar2 == 4 || (cVar16 == '\x04')))))) {
    DAT_03ff535a = 4;
  }
  else if ((((bVar19 == 2) || (bVar18 == 2)) || (bVar7 == 2)) ||
          ((bVar2 == 2 || (cVar16 == '\x02')))) {
    DAT_03ff535a = 2;
  }
  else if (((bVar19 == 0) || (bVar18 == 0)) || ((bVar7 == 0 || ((bVar2 == 0 || (cVar16 == '\0'))))))
  {
    DAT_03ff535a = 0;
  }
  else if ((((bVar19 == 0x11) && (bVar18 == 0x11)) && (bVar7 == 0x11)) &&
          ((bVar2 == 0x11 && (cVar16 == '\x11')))) {
    if (DAT_03ff535a != 0x11) {
      uVar6 = (uint)(byte)DAT_03ff4e04;
      if ((DAT_03ff4e76 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4e04] == '\0') &&
          (&DAT_03ff4cf9)[(byte)DAT_03ff4e04] == '\0') {
        bVar20 = 1;
        DAT_03ff4e76 = '\x01';
        critical_enter_inf(8);
        iVar9 = 0;
        do {
          if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
            bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
          }
          if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
            bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
          }
          if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
            bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
          }
          iVar9 = iVar9 + 3;
        } while (iVar9 < 0x1b);
        if (bVar20 != 0) {
          (&DAT_03ff4e7c)[uVar6] = bVar20;
        }
        critical_exit_inf();
      }
      DAT_03ff535a = 0x11;
    }
  }
  else {
    DAT_03ff535a = 1;
  }
  FUN_0004a300(&uStack_52,&uStack_54,&uStack_56);
  get_supply_voltages_inf(&uStack_a8,&sStack_a6);
  if (DAT_03ff538f == '\x01') {
    if (sStack_a6 < DAT_03ff53c2) {
      DAT_03ff538f = '\x02';
      DAT_03ff5b6e = DAT_03ff539a;
    }
  }
  else if (sStack_a6 < DAT_03ff53ae) {
    DAT_03ff5b6e = DAT_03ff539a;
  }
  else if (DAT_03ff5b6e == 0) {
    DAT_03ff538f = '\x01';
  }
  if (DAT_03ff538f == '\x02') {
    DAT_03ff4c86 = 2;
    bVar20 = 2;
  }
  else {
    iVar9 = FUN_0004a374();
    uStack_a8 = (undefined2)iVar9;
    if (DAT_03ff5390 == 1) {
      if (iVar9 < DAT_03ff53c4) {
        DAT_03ff5390 = 2;
        DAT_03ff5b70 = DAT_03ff539c;
      }
    }
    else if (iVar9 < DAT_03ff53b0) {
      DAT_03ff5b70 = DAT_03ff539c;
    }
    else if (DAT_03ff5b70 == 0) {
      DAT_03ff5390 = 1;
    }
    DAT_03ff4c86 = DAT_03ff5390 | 0x80;
    bVar20 = DAT_03ff5390;
  }
  if (bVar20 == 1) {
    local_4d = '\x01';
    DAT_03ff4e9a = 0;
    if (DAT_03ff4cb4 == '\0') {
      if (DAT_03ff5b48 == 0) {
        if (cal_18d9b == 1) {
          iStack_a4 = DAT_03ff52c4;
        }
        else if (cal_18d9b == 2) {
          iStack_a4 = DAT_03ff52c0;
        }
        else if (cal_18d9b == 3) {
          iStack_a4 = DAT_03ff52c8;
        }
        else {
          iStack_a4 = motor_speed_signed_q8_inf;
        }
        if (((DAT_03ff535a & 0xf) == 1) && (iStack_a4 <= cal_18da0)) {
          local_4e = '\x01';
        }
        else {
          local_4e = '\x02';
        }
      }
      else {
        local_4e = '\x01';
      }
    }
    else {
      local_4e = '\x02';
    }
  }
  else {
    local_4d = '\x02';
    local_4e = '\x02';
    DAT_03ff4e9a = 1;
  }
  cVar15 = local_4d;
  cVar16 = local_4e;
  uVar14 = (uint)uStack_52;
  DAT_03ff4c79 = local_4e;
  DAT_03ff4c78 = local_4d;
  piStack_98 = &local_5c;
  uVar6 = FUN_0004c394(0,2);
  bVar20 = (&DAT_03ff4c83)[uVar6 & 0xff];
  sVar17 = *(short *)(&DAT_03ff5b8e + (uVar6 & 0xff) * 2);
  cVar11 = (cal_18dbc < uVar14) * '\x03';
  uVar6 = uVar6 & 0xff;
  cVar3 = (uVar14 < cal_18dbe) * '\x03';
  if (bVar20 == 1) {
LAB_000539c0:
    if (cVar15 == '\x01') {
      if (cVar11 == '\x03') {
        (&DAT_03ff4c80)[uVar6] = 0x34;
        bVar20 = 4;
        sVar17 = 0;
      }
      else if (cVar3 == '\x03') {
        (&DAT_03ff4c80)[uVar6] = 0x44;
        bVar20 = 4;
        sVar17 = 0;
      }
      else if ((bVar20 != 0x11) && (cal_18dba <= sVar17)) {
        uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
        if (uVar22 != 0xff) {
          bVar20 = *(byte *)(&DAT_03ff4dda + uVar22);
          if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0') &&
              (&DAT_03ff4cf9)[bVar20] == '\0') {
            bVar18 = 1;
            (&DAT_03ff4e61)[uVar22] = '\x01';
            cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
            critical_enter_inf(8);
            iVar9 = 0;
            do {
              if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
                bVar18 = bVar18 & (&DAT_03ff4e61)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
                bVar18 = bVar18 & (&DAT_03ff4e62)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
                bVar18 = bVar18 & (&DAT_03ff4e63)[iVar9];
              }
              iVar9 = iVar9 + 3;
            } while (iVar9 < 0x1b);
            if (bVar18 != 0) {
              (&DAT_03ff4e7c)[bVar20] = bVar18;
            }
            critical_exit_inf();
          }
        }
        uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
        if (uVar22 != 0xff) {
          bVar20 = *(byte *)(&DAT_03ff4dda + uVar22);
          if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0') &&
              (&DAT_03ff4cf9)[bVar20] == '\0') {
            bVar18 = 1;
            (&DAT_03ff4e61)[uVar22] = '\x01';
            cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
            critical_enter_inf(8);
            iVar9 = 0;
            do {
              if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
                bVar18 = bVar18 & (&DAT_03ff4e61)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
                bVar18 = bVar18 & (&DAT_03ff4e62)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
                bVar18 = bVar18 & (&DAT_03ff4e63)[iVar9];
              }
              iVar9 = iVar9 + 3;
            } while (iVar9 < 0x1b);
            if (bVar18 != 0) {
              (&DAT_03ff4e7c)[bVar20] = bVar18;
            }
            critical_exit_inf();
          }
        }
        bVar20 = 0x11;
      }
    }
    else {
      bVar20 = 2;
      sVar17 = 0;
    }
  }
  else if (bVar20 == 2) {
    if (cVar15 == '\x01') {
      sVar17 = 0;
      bVar20 = 0;
    }
  }
  else if (bVar20 == 4) {
    if (cVar15 == '\x01') {
      if ((&DAT_03ff4c80)[uVar6] == '4') {
        if (cVar11 == '\x03') {
          if (cal_18db8 <= sVar17) {
            uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
            if (uVar22 != 0xff) {
              cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
              bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
              bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
              DAT_03ff4d14 = cVar15;
              critical_enter_inf(8);
              (&DAT_03ff4cde)[uVar22] = 1;
              (&DAT_03ff4cf9)[bVar18] = 1;
              (&DAT_03ff4e61)[uVar22] = 0;
              (&DAT_03ff4e7c)[bVar18] = 0;
              if (DAT_03ff4cdd == '\0') {
                uStack_9e = DAT_03ff535c;
                if (cal_18e26 == 1) {
                  DAT_03ff4c98 = DAT_03ff5364;
                }
                else if (cal_18e26 == 2) {
                  DAT_03ff4c98 = DAT_03ff5360;
                }
                else if (cal_18e26 == 3) {
                  DAT_03ff4c98 = DAT_03ff5368;
                }
                else {
                  DAT_03ff4c98 = DAT_03ff536c;
                }
                DAT_03ff4c88 = DAT_03ff5120;
                DAT_03ff4c90 = DAT_03ff5124;
                DAT_03ff4c8c = DAT_03ff5148;
                DAT_03ff4c94 = DAT_03ff514c;
                if (cal_18e27 == 0) {
                  critical_enter_inf(9);
                  DAT_03ff4ca4 = DAT_03ff5158;
                  DAT_03ff4ca8 = DAT_03ff515c;
                  critical_exit_inf();
                }
                else {
                  critical_enter_inf(9);
                  DAT_03ff4ca4 = DAT_03ff50b4;
                  DAT_03ff4ca8 = DAT_03ff50b8;
                  critical_exit_inf();
                }
                DAT_03ff4ca0 = torque_actual_q8;
                DAT_03ff4c9c = DAT_03ff5094;
                DAT_03ff4cac = DAT_03ff4b64;
                DAT_03ff4cdd = '\x01';
                DAT_03ff4d16 = cVar15;
              }
              DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
              if (DAT_03ff4d15 == 3) {
                DAT_03ff4d15 = 2;
              }
              critical_exit_inf();
            }
            bVar20 = 8;
          }
        }
        else {
          bVar20 = 1;
          sVar17 = 0;
        }
      }
      else if (cVar3 == '\x03') {
        if (cal_18db8 <= sVar17) {
          uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
          if (uVar22 != 0xff) {
            cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
            bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
            bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
            DAT_03ff4d14 = cVar15;
            critical_enter_inf(8);
            (&DAT_03ff4cde)[uVar22] = 1;
            (&DAT_03ff4cf9)[bVar18] = 1;
            (&DAT_03ff4e61)[uVar22] = 0;
            (&DAT_03ff4e7c)[bVar18] = 0;
            if (DAT_03ff4cdd == '\0') {
              uStack_9c = DAT_03ff535c;
              if (cal_18e26 == 1) {
                DAT_03ff4c98 = DAT_03ff5364;
              }
              else if (cal_18e26 == 2) {
                DAT_03ff4c98 = DAT_03ff5360;
              }
              else if (cal_18e26 == 3) {
                DAT_03ff4c98 = DAT_03ff5368;
              }
              else {
                DAT_03ff4c98 = DAT_03ff536c;
              }
              DAT_03ff4c88 = DAT_03ff5120;
              DAT_03ff4c90 = DAT_03ff5124;
              DAT_03ff4c8c = DAT_03ff5148;
              DAT_03ff4c94 = DAT_03ff514c;
              if (cal_18e27 == 0) {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff5158;
                DAT_03ff4ca8 = DAT_03ff515c;
                critical_exit_inf();
              }
              else {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff50b4;
                DAT_03ff4ca8 = DAT_03ff50b8;
                critical_exit_inf();
              }
              DAT_03ff4ca0 = torque_actual_q8;
              DAT_03ff4c9c = DAT_03ff5094;
              DAT_03ff4cac = DAT_03ff4b64;
              DAT_03ff4cdd = '\x01';
              DAT_03ff4d16 = cVar15;
            }
            DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
            if (DAT_03ff4d15 == 3) {
              DAT_03ff4d15 = 2;
            }
            critical_exit_inf();
          }
          bVar20 = 8;
        }
      }
      else {
        bVar20 = 1;
        sVar17 = 0;
      }
    }
    else {
      bVar20 = 2;
      sVar17 = 0;
    }
  }
  else if (bVar20 != 8) {
    if (bVar20 == 0x11) goto LAB_000539c0;
    bVar20 = 1;
    sVar17 = 0;
  }
  (&DAT_03ff4c83)[uVar6] = bVar20;
  if (sVar17 == 0) {
    *(undefined2 *)(&DAT_03ff5b8e + uVar6 * 2) = 0;
  }
  cVar15 = DAT_03ff4c37;
  bVar18 = bVar20 & 0xf;
  if ((cVar16 == '\x01') && ((bVar20 & 0xf) == 1)) {
    iVar9 = 1;
  }
  else {
    iVar9 = 2;
  }
  if (DAT_03ff4c3a == '\x01') goto LAB_00054310;
  if (DAT_03ff4c3a == '\x02') {
    if (iVar9 == 1) {
      DAT_03ff4c3a = '\x10';
      DAT_03ff4c37 = cVar15;
    }
    else {
      DAT_03ff4c37 = cVar15;
      if (DAT_03ff5b42 == 0) {
        if (DAT_03ff4c37 == '\x01') {
          DAT_03ff4c3a = '\x01';
        }
        else {
          DAT_03ff4c3a = '!';
          DAT_03ff4c37 = '!';
        }
      }
    }
  }
  else {
    DAT_03ff4c37 = cVar15;
    if (DAT_03ff4c3a != '\b') {
      if (DAT_03ff4c3a == '\x10') {
LAB_00053fac:
        if (iVar9 == 1) {
          if (DAT_03ff4c3a == '\x10') {
            DAT_03ff4c34 = 1;
            DAT_03ff4c3a = ' ';
            DAT_03ff4c58 = uVar14;
          }
          else {
            DAT_03ff4c58 = DAT_03ff4c58 + uVar14;
            DAT_03ff4c34 = DAT_03ff4c34 + 1;
            if (DAT_03ff4c34 < cal_18d8c) {
              if (DAT_03ff5b42 == 0) {
                if (DAT_03ff4c37 == '\x01') {
                  DAT_03ff4c3a = '\x01';
                }
                else {
                  DAT_03ff4c3a = '!';
                  DAT_03ff4c37 = '!';
                }
              }
            }
            else {
              DAT_03ff4c3e = (undefined2)((uint)DAT_03ff4c44 - (uint)DAT_03ff4c4a);
              if ((int)(uint)cal_18d92 < (int)((uint)DAT_03ff4c44 - (uint)DAT_03ff4c4a)) {
                DAT_03ff4c3a = '\x10';
              }
              else {
                uVar6 = ((DAT_03ff4c58 * 10) / (uint)DAT_03ff4c34 + 5) / 10;
                uVar8 = (ushort)uVar6;
                if ((cal_18d94 < uVar6) || (uVar6 < cal_18d96)) {
                  DAT_03ff4c50 = uVar8;
                  if (DAT_03ff4c37 == '\0') {
                    uVar6 = (uint)cal_18d98;
                    if (uVar6 != 0xff) {
                      cVar16 = (&DAT_03ff4d1c)[uVar6 * 4];
                      bVar20 = (&DAT_03ff4d1e)[uVar6 * 4];
                      bVar19 = *(byte *)(&DAT_03ff4dda + uVar6);
                      DAT_03ff4d14 = cVar16;
                      critical_enter_inf(8);
                      (&DAT_03ff4cde)[uVar6] = 1;
                      (&DAT_03ff4cf9)[bVar19] = 1;
                      (&DAT_03ff4e61)[uVar6] = 0;
                      (&DAT_03ff4e7c)[bVar19] = 0;
                      if (DAT_03ff4cdd == '\0') {
                        uStack_9a = DAT_03ff535c;
                        if (cal_18e26 == 1) {
                          DAT_03ff4c98 = DAT_03ff5364;
                        }
                        else if (cal_18e26 == 2) {
                          DAT_03ff4c98 = DAT_03ff5360;
                        }
                        else if (cal_18e26 == 3) {
                          DAT_03ff4c98 = DAT_03ff5368;
                        }
                        else {
                          DAT_03ff4c98 = DAT_03ff536c;
                        }
                        DAT_03ff4c88 = DAT_03ff5120;
                        DAT_03ff4c90 = DAT_03ff5124;
                        DAT_03ff4c8c = DAT_03ff5148;
                        DAT_03ff4c94 = DAT_03ff514c;
                        if (cal_18e27 == 0) {
                          critical_enter_inf(9);
                          DAT_03ff4ca4 = DAT_03ff5158;
                          DAT_03ff4ca8 = DAT_03ff515c;
                          critical_exit_inf();
                        }
                        else {
                          critical_enter_inf(9);
                          DAT_03ff4ca4 = DAT_03ff50b4;
                          DAT_03ff4ca8 = DAT_03ff50b8;
                          critical_exit_inf();
                        }
                        DAT_03ff4ca0 = torque_actual_q8;
                        DAT_03ff4c9c = DAT_03ff5094;
                        DAT_03ff4cac = DAT_03ff4b64;
                        DAT_03ff4cdd = '\x01';
                        DAT_03ff4d16 = cVar16;
                      }
                      DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
                      if (DAT_03ff4d15 == 3) {
                        DAT_03ff4d15 = 2;
                      }
                      critical_exit_inf();
                    }
                    DAT_03ff4c3a = '\b';
                    DAT_03ff4c37 = cVar15;
                  }
                  else {
                    DAT_03ff4c3a = (DAT_03ff4c37 == '!') * ' ' + '\x01';
                  }
                }
                else {
                  DAT_03ff9070 = uVar8;
                  if (DAT_03ff4c37 == '\0') {
                    uVar6 = (uint)cal_18d98;
                    if (uVar6 != 0xff) {
                      bVar20 = *(byte *)(&DAT_03ff4dda + uVar6);
                      if (((&DAT_03ff4e61)[uVar6] == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0'
                          ) && (&DAT_03ff4cf9)[bVar20] == '\0') {
                        (&DAT_03ff4e61)[uVar6] = '\x01';
                        cVar16 = (&DAT_03ff4d1c)[uVar6 * 4];
                        critical_enter_inf(8);
                        bVar19 = 1;
                        iVar9 = 0;
                        do {
                          if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar16) {
                            bVar19 = bVar19 & (&DAT_03ff4e61)[iVar9];
                          }
                          if (cVar16 == (&DAT_03ff4d20)[iVar9 * 4]) {
                            bVar19 = bVar19 & (&DAT_03ff4e62)[iVar9];
                          }
                          if (cVar16 == (&DAT_03ff4d24)[iVar9 * 4]) {
                            bVar19 = bVar19 & (&DAT_03ff4e63)[iVar9];
                          }
                          iVar9 = iVar9 + 3;
                        } while (iVar9 < 0x1b);
                        if (bVar19 != 0) {
                          (&DAT_03ff4e7c)[bVar20] = bVar19;
                        }
                        critical_exit_inf();
                      }
                    }
                    DAT_03ff4c3a = '\x11';
                    DAT_03ff4c37 = '\x01';
                  }
                  else {
                    DAT_03ff4c3a = '\x01';
                  }
                }
              }
            }
          }
        }
        else {
          DAT_03ff4c3a = '\x02';
        }
      }
      else {
        if (DAT_03ff4c3a != '\x11') {
          if (DAT_03ff4c3a == ' ') goto LAB_00053fac;
          if (DAT_03ff4c3a != '!') {
            DAT_03ff5b42 = cal_18d8e;
            DAT_03ff4c3a = '\x10';
            DAT_03ff4c37 = '\0';
            goto LAB_00053f52;
          }
        }
LAB_00054310:
        DAT_03ff4c37 = cVar15;
        if (iVar9 == 1) {
          DAT_03ff4c3a = '\x10';
          DAT_03ff5b42 = cal_18d8e;
        }
      }
    }
  }
LAB_00053f52:
  if (DAT_03ff4c3a == '\b') {
    iVar9 = 8;
  }
  else if ((DAT_03ff4c37 == '\x01') || (DAT_03ff4c37 == '!')) {
    iVar9 = 1;
  }
  else {
    iVar9 = 0;
  }
  if ((bVar18 == 8) || (iVar9 == 8)) {
    cVar16 = '\b';
  }
  else if (bVar18 == 4) {
    cVar16 = '\x04';
  }
  else if ((bVar18 == 2) || (iVar9 == 2)) {
    cVar16 = '\x02';
  }
  else if ((bVar18 == 0) || (iVar9 == 0)) {
    cVar16 = '\0';
  }
  else {
    cVar16 = '\x01';
  }
  if ((uint)cal_18d88 < 0x80000000) {
    iVar9 = cal_18d88;
  }
  else {
    iVar9 = 0x7fffffff;
  }
  iVar9 = mul_shift_round(uVar14 - DAT_03ff9070,iVar9);
  *piStack_98 = iVar9;
  cVar15 = local_4d;
  piStack_88 = &local_60;
  uVar14 = (uint)uStack_54;
  cStack_89 = local_4e;
  uVar6 = FUN_0004c394(1,2);
  bVar20 = (&DAT_03ff4c83)[uVar6 & 0xff];
  sVar17 = *(short *)(&DAT_03ff5b8e + (uVar6 & 0xff) * 2);
  cVar11 = (cal_18dbc < uVar14) * '\x03';
  uVar6 = uVar6 & 0xff;
  cVar3 = (uVar14 < cal_18dbe) * '\x03';
  if (bVar20 == 1) {
LAB_0005448c:
    if (cVar15 == '\x01') {
      if (cVar11 == '\x03') {
        (&DAT_03ff4c80)[uVar6] = 0x34;
        bVar20 = 4;
        sVar17 = 0;
      }
      else if (cVar3 == '\x03') {
        (&DAT_03ff4c80)[uVar6] = 0x44;
        bVar20 = 4;
        sVar17 = 0;
      }
      else if ((bVar20 != 0x11) && (cal_18dba <= sVar17)) {
        uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
        if (uVar22 != 0xff) {
          bStack_94 = *(byte *)(&DAT_03ff4dda + uVar22);
          if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bStack_94] == '\0') &&
              (&DAT_03ff4cf9)[bStack_94] == '\0') {
            (&DAT_03ff4e61)[uVar22] = '\x01';
            cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
            critical_enter_inf(8);
            bVar20 = 1;
            iVar9 = 0;
            do {
              if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
                bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
              }
              iVar9 = iVar9 + 3;
            } while (iVar9 < 0x1b);
            if (bVar20 != 0) {
              (&DAT_03ff4e7c)[bStack_94] = bVar20;
            }
            critical_exit_inf();
          }
        }
        uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
        if (uVar22 != 0xff) {
          bStack_93 = *(byte *)(&DAT_03ff4dda + uVar22);
          if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bStack_93] == '\0') &&
              (&DAT_03ff4cf9)[bStack_93] == '\0') {
            bVar20 = 1;
            (&DAT_03ff4e61)[uVar22] = '\x01';
            cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
            critical_enter_inf(8);
            iVar9 = 0;
            do {
              if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
                bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
              }
              iVar9 = iVar9 + 3;
            } while (iVar9 < 0x1b);
            if (bVar20 != 0) {
              (&DAT_03ff4e7c)[bStack_93] = bVar20;
            }
            critical_exit_inf();
          }
        }
        bVar20 = 0x11;
      }
    }
    else {
      bVar20 = 2;
      sVar17 = 0;
    }
  }
  else if (bVar20 == 2) {
    if (cVar15 == '\x01') {
      sVar17 = 0;
      bVar20 = 0;
    }
  }
  else if (bVar20 == 4) {
    if (cVar15 == '\x01') {
      if ((&DAT_03ff4c80)[uVar6] == '4') {
        if (cVar11 == '\x03') {
          if (cal_18db8 <= sVar17) {
            uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
            if (uVar22 != 0xff) {
              cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
              bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
              bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
              DAT_03ff4d14 = cVar15;
              critical_enter_inf(8);
              (&DAT_03ff4cde)[uVar22] = 1;
              (&DAT_03ff4cf9)[bVar18] = 1;
              (&DAT_03ff4e61)[uVar22] = 0;
              (&DAT_03ff4e7c)[bVar18] = 0;
              if (DAT_03ff4cdd == '\0') {
                uStack_92 = DAT_03ff535c;
                if (cal_18e26 == 1) {
                  DAT_03ff4c98 = DAT_03ff5364;
                }
                else if (cal_18e26 == 2) {
                  DAT_03ff4c98 = DAT_03ff5360;
                }
                else if (cal_18e26 == 3) {
                  DAT_03ff4c98 = DAT_03ff5368;
                }
                else {
                  DAT_03ff4c98 = DAT_03ff536c;
                }
                DAT_03ff4c88 = DAT_03ff5120;
                DAT_03ff4c90 = DAT_03ff5124;
                DAT_03ff4c8c = DAT_03ff5148;
                DAT_03ff4c94 = DAT_03ff514c;
                if (cal_18e27 == 0) {
                  critical_enter_inf(9);
                  DAT_03ff4ca4 = DAT_03ff5158;
                  DAT_03ff4ca8 = DAT_03ff515c;
                  critical_exit_inf();
                }
                else {
                  critical_enter_inf(9);
                  DAT_03ff4ca4 = DAT_03ff50b4;
                  DAT_03ff4ca8 = DAT_03ff50b8;
                  critical_exit_inf();
                }
                DAT_03ff4ca0 = torque_actual_q8;
                DAT_03ff4c9c = DAT_03ff5094;
                DAT_03ff4cac = DAT_03ff4b64;
                DAT_03ff4cdd = '\x01';
                DAT_03ff4d16 = cVar15;
              }
              DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
              if (DAT_03ff4d15 == 3) {
                DAT_03ff4d15 = 2;
              }
              critical_exit_inf();
            }
            bVar20 = 8;
          }
        }
        else {
          sVar17 = 0;
          bVar20 = 1;
        }
      }
      else if (cVar3 == '\x03') {
        if (cal_18db8 <= sVar17) {
          uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
          if (uVar22 != 0xff) {
            cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
            bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
            bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
            DAT_03ff4d14 = cVar15;
            critical_enter_inf(8);
            (&DAT_03ff4cde)[uVar22] = 1;
            (&DAT_03ff4cf9)[bVar18] = 1;
            (&DAT_03ff4e61)[uVar22] = 0;
            (&DAT_03ff4e7c)[bVar18] = 0;
            if (DAT_03ff4cdd == '\0') {
              uStack_90 = DAT_03ff535c;
              if (cal_18e26 == 1) {
                DAT_03ff4c98 = DAT_03ff5364;
              }
              else if (cal_18e26 == 2) {
                DAT_03ff4c98 = DAT_03ff5360;
              }
              else if (cal_18e26 == 3) {
                DAT_03ff4c98 = DAT_03ff5368;
              }
              else {
                DAT_03ff4c98 = DAT_03ff536c;
              }
              DAT_03ff4c88 = DAT_03ff5120;
              DAT_03ff4c90 = DAT_03ff5124;
              DAT_03ff4c8c = DAT_03ff5148;
              DAT_03ff4c94 = DAT_03ff514c;
              if (cal_18e27 == 0) {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff5158;
                DAT_03ff4ca8 = DAT_03ff515c;
                critical_exit_inf();
              }
              else {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff50b4;
                DAT_03ff4ca8 = DAT_03ff50b8;
                critical_exit_inf();
              }
              DAT_03ff4ca0 = torque_actual_q8;
              DAT_03ff4c9c = DAT_03ff5094;
              DAT_03ff4cac = DAT_03ff4b64;
              DAT_03ff4cdd = '\x01';
              DAT_03ff4d16 = cVar15;
            }
            DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
            if (DAT_03ff4d15 == 3) {
              DAT_03ff4d15 = 2;
            }
            critical_exit_inf();
          }
          bVar20 = 8;
        }
      }
      else {
        sVar17 = 0;
        bVar20 = 1;
      }
    }
    else {
      bVar20 = 2;
      sVar17 = 0;
    }
  }
  else if (bVar20 != 8) {
    if (bVar20 == 0x11) goto LAB_0005448c;
    sVar17 = 0;
    bVar20 = 1;
  }
  (&DAT_03ff4c83)[uVar6] = bVar20;
  if (sVar17 == 0) {
    *(undefined2 *)(&DAT_03ff5b8e + uVar6 * 2) = 0;
  }
  cVar15 = DAT_03ff4c38;
  bVar18 = bVar20 & 0xf;
  bStack_8a = 1;
  if ((cStack_89 == '\x01') && ((bVar20 & 0xf) == 1)) {
    iVar9 = 1;
  }
  else {
    iVar9 = 2;
  }
  cVar3 = DAT_03ff4c3b;
  if (DAT_03ff4c3b == '\x01') goto LAB_00054e04;
  if (DAT_03ff4c3b == '\x02') {
    if (iVar9 == 1) {
      cVar3 = '\x10';
    }
    else if (DAT_03ff5b44 == 0) {
      if (DAT_03ff4c38 == '\x01') {
        cVar3 = '\x01';
      }
      else {
        cVar15 = '!';
        cVar3 = '!';
      }
    }
  }
  else if (DAT_03ff4c3b != '\b') {
    if (DAT_03ff4c3b == '\x10') {
LAB_00054a94:
      if (iVar9 == 1) {
        if (DAT_03ff4c3b == '\x10') {
          DAT_03ff4c35 = 1;
          DAT_03ff4c5c = uVar14;
          cVar3 = ' ';
        }
        else {
          DAT_03ff4c5c = DAT_03ff4c5c + uVar14;
          DAT_03ff4c35 = DAT_03ff4c35 + 1;
          if (DAT_03ff4c35 < cal_18d8c) {
            if (DAT_03ff5b44 == 0) {
              if (DAT_03ff4c38 == '\x01') {
                cVar3 = '\x01';
              }
              else {
                cVar15 = '!';
                cVar3 = '!';
              }
            }
          }
          else {
            DAT_03ff4c40 = (undefined2)((uint)DAT_03ff4c46 - (uint)DAT_03ff4c4c);
            if ((int)(uint)cal_18d92 < (int)((uint)DAT_03ff4c46 - (uint)DAT_03ff4c4c)) {
              cVar3 = '\x10';
            }
            else {
              uVar6 = ((DAT_03ff4c5c * 10) / (uint)DAT_03ff4c35 + 5) / 10;
              uVar8 = (ushort)uVar6;
              if ((cal_18d94 < uVar6) || (uVar6 < cal_18d96)) {
                DAT_03ff4c52 = uVar8;
                if (DAT_03ff4c38 == '\0') {
                  uVar6 = (uint)cal_18d99;
                  if (uVar6 != 0xff) {
                    cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
                    bVar20 = (&DAT_03ff4d1e)[uVar6 * 4];
                    bVar19 = *(byte *)(&DAT_03ff4dda + uVar6);
                    DAT_03ff4d14 = cVar3;
                    critical_enter_inf(8);
                    (&DAT_03ff4cde)[uVar6] = 1;
                    (&DAT_03ff4cf9)[bVar19] = 1;
                    (&DAT_03ff4e61)[uVar6] = 0;
                    (&DAT_03ff4e7c)[bVar19] = 0;
                    if (DAT_03ff4cdd == '\0') {
                      uStack_8c = DAT_03ff535c;
                      if (cal_18e26 == 1) {
                        DAT_03ff4c98 = DAT_03ff5364;
                      }
                      else if (cal_18e26 == 2) {
                        DAT_03ff4c98 = DAT_03ff5360;
                      }
                      else if (cal_18e26 == 3) {
                        DAT_03ff4c98 = DAT_03ff5368;
                      }
                      else {
                        DAT_03ff4c98 = DAT_03ff536c;
                      }
                      DAT_03ff4c88 = DAT_03ff5120;
                      DAT_03ff4c90 = DAT_03ff5124;
                      DAT_03ff4c8c = DAT_03ff5148;
                      DAT_03ff4c94 = DAT_03ff514c;
                      if (cal_18e27 == 0) {
                        critical_enter_inf(9);
                        DAT_03ff4ca4 = DAT_03ff5158;
                        DAT_03ff4ca8 = DAT_03ff515c;
                        critical_exit_inf();
                      }
                      else {
                        critical_enter_inf(9);
                        DAT_03ff4ca4 = DAT_03ff50b4;
                        DAT_03ff4ca8 = DAT_03ff50b8;
                        critical_exit_inf();
                      }
                      DAT_03ff4ca0 = torque_actual_q8;
                      DAT_03ff4c9c = DAT_03ff5094;
                      DAT_03ff4cac = DAT_03ff4b64;
                      DAT_03ff4cdd = '\x01';
                      DAT_03ff4d16 = cVar3;
                    }
                    DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
                    if (DAT_03ff4d15 == 3) {
                      DAT_03ff4d15 = 2;
                    }
                    critical_exit_inf();
                  }
                  cVar3 = '\b';
                }
                else {
                  cVar3 = (DAT_03ff4c38 == '!') * ' ' + '\x01';
                }
              }
              else {
                DAT_03ff9072 = uVar8;
                if (DAT_03ff4c38 == '\0') {
                  uVar6 = (uint)cal_18d99;
                  cVar15 = '\x01';
                  if (uVar6 != 0xff) {
                    bStack_8d = *(byte *)(&DAT_03ff4dda + uVar6);
                    if (((&DAT_03ff4e61)[uVar6] == '\0' &&
                        (&DAT_03ff4e7c)[bStack_8d] == '\0') &&
                        (&DAT_03ff4cf9)[bStack_8d] == '\0') {
                      (&DAT_03ff4e61)[uVar6] = '\x01';
                      cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
                      critical_enter_inf(8);
                      bVar20 = 1;
                      iVar9 = 0;
                      do {
                        if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar3) {
                          bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
                        }
                        if (cVar3 == (&DAT_03ff4d20)[iVar9 * 4]) {
                          bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
                        }
                        if (cVar3 == (&DAT_03ff4d24)[iVar9 * 4]) {
                          bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
                        }
                        iVar9 = iVar9 + 3;
                      } while (iVar9 < 0x1b);
                      if (bVar20 != 0) {
                        (&DAT_03ff4e7c)[bStack_8d] = bVar20;
                      }
                      critical_exit_inf();
                    }
                  }
                  cVar3 = '\x11';
                }
                else {
                  cVar3 = '\x01';
                }
              }
            }
          }
        }
      }
      else {
        cVar3 = '\x02';
      }
    }
    else {
      if (DAT_03ff4c3b != '\x11') {
        if (DAT_03ff4c3b == ' ') goto LAB_00054a94;
        if (DAT_03ff4c3b != '!') {
          DAT_03ff5b44 = cal_18d8e;
          cVar15 = '\0';
          cVar3 = '\x10';
          goto LAB_00054a34;
        }
      }
LAB_00054e04:
      if (iVar9 == 1) {
        DAT_03ff5b44 = cal_18d8e;
        cVar3 = '\x10';
      }
    }
  }
LAB_00054a34:
  (&DAT_03ff4c3a)[bStack_8a] = cVar3;
  (&DAT_03ff4c37)[bStack_8a] = cVar15;
  if (cVar3 == '\b') {
    iVar9 = 8;
  }
  else if ((cVar15 == '\x01') || (cVar15 == '!')) {
    iVar9 = 1;
  }
  else {
    iVar9 = 0;
  }
  if ((bVar18 == 8) || (iVar9 == 8)) {
    cVar15 = '\b';
  }
  else if (bVar18 == 4) {
    cVar15 = '\x04';
  }
  else if ((bVar18 == 2) || (iVar9 == 2)) {
    cVar15 = '\x02';
  }
  else if ((bVar18 == 0) || (iVar9 == 0)) {
    cVar15 = '\0';
  }
  else {
    cVar15 = '\x01';
  }
  if ((uint)cal_18d88 < 0x80000000) {
    iVar9 = cal_18d88;
  }
  else {
    iVar9 = 0x7fffffff;
  }
  iVar9 = mul_shift_round(uVar14 - DAT_03ff9072,iVar9,0x10);
  piStack_74 = &local_64;
  *piStack_88 = iVar9;
  cVar3 = local_4d;
  cStack_77 = local_4e;
  uStack_76 = uStack_56;
  cStack_4f = cVar15;
  uVar6 = FUN_0004c394(2,2);
  bVar20 = (&DAT_03ff4c83)[uVar6 & 0xff];
  sVar17 = *(short *)(&DAT_03ff5b8e + (uVar6 & 0xff) * 2);
  cVar11 = (cal_18dbc < uStack_56) * '\x03';
  uVar6 = uVar6 & 0xff;
  cVar15 = (uStack_56 < cal_18dbe) * '\x03';
  if (bVar20 == 1) {
LAB_00054f80:
    if (cVar3 == '\x01') {
      if (cVar11 == '\x03') {
        (&DAT_03ff4c80)[uVar6] = 0x34;
        bVar20 = 4;
        sVar17 = 0;
      }
      else if (cVar15 == '\x03') {
        (&DAT_03ff4c80)[uVar6] = 0x44;
        bVar20 = 4;
        sVar17 = 0;
      }
      else if ((bVar20 != 0x11) && (cal_18dba <= sVar17)) {
        uVar14 = (uint)(byte)(&DAT_00018dc0)[uVar6];
        if (uVar14 != 0xff) {
          bStack_82 = *(byte *)(&DAT_03ff4dda + uVar14);
          if (((&DAT_03ff4e61)[uVar14] == '\0' && (&DAT_03ff4e7c)[bStack_82] == '\0') &&
              (&DAT_03ff4cf9)[bStack_82] == '\0') {
            bVar20 = 1;
            (&DAT_03ff4e61)[uVar14] = '\x01';
            cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
            critical_enter_inf(8);
            iVar9 = 0;
            do {
              if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
                bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
              }
              iVar9 = iVar9 + 3;
            } while (iVar9 < 0x1b);
            if (bVar20 != 0) {
              (&DAT_03ff4e7c)[bStack_82] = bVar20;
            }
            critical_exit_inf();
          }
        }
        uVar14 = (uint)(byte)(&DAT_00018dc3)[uVar6];
        if (uVar14 != 0xff) {
          bStack_81 = *(byte *)(&DAT_03ff4dda + uVar14);
          if (((&DAT_03ff4e61)[uVar14] == '\0' && (&DAT_03ff4e7c)[bStack_81] == '\0') &&
              (&DAT_03ff4cf9)[bStack_81] == '\0') {
            bVar20 = 1;
            (&DAT_03ff4e61)[uVar14] = '\x01';
            cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
            critical_enter_inf(8);
            iVar9 = 0;
            do {
              if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
                bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
              }
              if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
                bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
              }
              iVar9 = iVar9 + 3;
            } while (iVar9 < 0x1b);
            if (bVar20 != 0) {
              (&DAT_03ff4e7c)[bStack_81] = bVar20;
            }
            critical_exit_inf();
          }
        }
        bVar20 = 0x11;
      }
    }
    else {
      sVar17 = 0;
      bVar20 = 2;
    }
  }
  else if (bVar20 == 2) {
    if (cVar3 == '\x01') {
      sVar17 = 0;
      bVar20 = 0;
    }
  }
  else if (bVar20 == 4) {
    if (cVar3 == '\x01') {
      if ((&DAT_03ff4c80)[uVar6] == '4') {
        if (cVar11 == '\x03') {
          if (cal_18db8 <= sVar17) {
            uVar14 = (uint)(byte)(&DAT_00018dc0)[uVar6];
            if (uVar14 != 0xff) {
              cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
              bVar20 = (&DAT_03ff4d1e)[uVar14 * 4];
              bVar18 = *(byte *)(&DAT_03ff4dda + uVar14);
              DAT_03ff4d14 = cVar15;
              critical_enter_inf(8);
              (&DAT_03ff4cde)[uVar14] = 1;
              (&DAT_03ff4cf9)[bVar18] = 1;
              (&DAT_03ff4e61)[uVar14] = 0;
              (&DAT_03ff4e7c)[bVar18] = 0;
              if (DAT_03ff4cdd == '\0') {
                uStack_80 = DAT_03ff535c;
                if (cal_18e26 == 1) {
                  DAT_03ff4c98 = DAT_03ff5364;
                }
                else if (cal_18e26 == 2) {
                  DAT_03ff4c98 = DAT_03ff5360;
                }
                else if (cal_18e26 == 3) {
                  DAT_03ff4c98 = DAT_03ff5368;
                }
                else {
                  DAT_03ff4c98 = DAT_03ff536c;
                }
                DAT_03ff4c88 = DAT_03ff5120;
                DAT_03ff4c90 = DAT_03ff5124;
                DAT_03ff4c8c = DAT_03ff5148;
                DAT_03ff4c94 = DAT_03ff514c;
                if (cal_18e27 == 0) {
                  critical_enter_inf(9);
                  DAT_03ff4ca4 = DAT_03ff5158;
                  DAT_03ff4ca8 = DAT_03ff515c;
                  critical_exit_inf();
                }
                else {
                  critical_enter_inf(9);
                  DAT_03ff4ca4 = DAT_03ff50b4;
                  DAT_03ff4ca8 = DAT_03ff50b8;
                  critical_exit_inf();
                }
                DAT_03ff4ca0 = torque_actual_q8;
                DAT_03ff4c9c = DAT_03ff5094;
                DAT_03ff4cac = DAT_03ff4b64;
                DAT_03ff4cdd = '\x01';
                DAT_03ff4d16 = cVar15;
              }
              DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
              if (DAT_03ff4d15 == 3) {
                DAT_03ff4d15 = 2;
              }
              critical_exit_inf();
            }
            bVar20 = 8;
          }
        }
        else {
          bVar20 = 1;
          sVar17 = 0;
        }
      }
      else if (cVar15 == '\x03') {
        if (cal_18db8 <= sVar17) {
          uVar14 = (uint)(byte)(&DAT_00018dc3)[uVar6];
          if (uVar14 != 0xff) {
            cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
            bVar20 = (&DAT_03ff4d1e)[uVar14 * 4];
            bVar18 = *(byte *)(&DAT_03ff4dda + uVar14);
            DAT_03ff4d14 = cVar15;
            critical_enter_inf(8);
            (&DAT_03ff4cde)[uVar14] = 1;
            (&DAT_03ff4cf9)[bVar18] = 1;
            (&DAT_03ff4e61)[uVar14] = 0;
            (&DAT_03ff4e7c)[bVar18] = 0;
            if (DAT_03ff4cdd == '\0') {
              uStack_7e = DAT_03ff535c;
              if (cal_18e26 == 1) {
                DAT_03ff4c98 = DAT_03ff5364;
              }
              else if (cal_18e26 == 2) {
                DAT_03ff4c98 = DAT_03ff5360;
              }
              else if (cal_18e26 == 3) {
                DAT_03ff4c98 = DAT_03ff5368;
              }
              else {
                DAT_03ff4c98 = DAT_03ff536c;
              }
              DAT_03ff4c88 = DAT_03ff5120;
              DAT_03ff4c90 = DAT_03ff5124;
              DAT_03ff4c8c = DAT_03ff5148;
              DAT_03ff4c94 = DAT_03ff514c;
              if (cal_18e27 == 0) {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff5158;
                DAT_03ff4ca8 = DAT_03ff515c;
                critical_exit_inf();
              }
              else {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff50b4;
                DAT_03ff4ca8 = DAT_03ff50b8;
                critical_exit_inf();
              }
              DAT_03ff4ca0 = torque_actual_q8;
              DAT_03ff4c9c = DAT_03ff5094;
              DAT_03ff4cac = DAT_03ff4b64;
              DAT_03ff4cdd = '\x01';
              DAT_03ff4d16 = cVar15;
            }
            DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
            if (DAT_03ff4d15 == 3) {
              DAT_03ff4d15 = 2;
            }
            critical_exit_inf();
          }
          bVar20 = 8;
        }
      }
      else {
        bVar20 = 1;
        sVar17 = 0;
      }
    }
    else {
      sVar17 = 0;
      bVar20 = 2;
    }
  }
  else if (bVar20 != 8) {
    if (bVar20 == 0x11) goto LAB_00054f80;
    bVar20 = 1;
    sVar17 = 0;
  }
  (&DAT_03ff4c83)[uVar6] = bVar20;
  if (sVar17 == 0) {
    *(undefined2 *)(&DAT_03ff5b8e + uVar6 * 2) = 0;
  }
  cVar15 = DAT_03ff4c39;
  bVar18 = bVar20 & 0xf;
  bStack_78 = 2;
  if ((cStack_77 == '\x01') && ((bVar20 & 0xf) == 1)) {
    iVar9 = 1;
  }
  else {
    iVar9 = 2;
  }
  cVar3 = DAT_03ff4c3c;
  if (DAT_03ff4c3c == '\x01') goto LAB_00055900;
  if (DAT_03ff4c3c == '\x02') {
    if (iVar9 == 1) {
      cVar3 = '\x10';
    }
    else if (DAT_03ff5b46 == 0) {
      if (DAT_03ff4c39 == '\x01') {
        cVar3 = '\x01';
      }
      else {
        cVar15 = '!';
        cVar3 = '!';
      }
    }
    goto LAB_00055528;
  }
  if (DAT_03ff4c3c == '\b') goto LAB_00055528;
  if (DAT_03ff4c3c == '\x10') {
LAB_00055588:
    if (iVar9 == 1) {
      if (DAT_03ff4c3c == '\x10') {
        DAT_03ff4c60 = (uint)uStack_76;
        DAT_03ff4c36 = 1;
        cVar3 = ' ';
      }
      else {
        DAT_03ff4c60 = uStack_76 + DAT_03ff4c60;
        DAT_03ff4c36 = DAT_03ff4c36 + 1;
        if (DAT_03ff4c36 < cal_18d8c) {
          if (DAT_03ff5b46 == 0) {
            if (DAT_03ff4c39 == '\x01') {
              cVar3 = '\x01';
            }
            else {
              cVar15 = '!';
              cVar3 = '!';
            }
          }
        }
        else {
          DAT_03ff4c42 = (undefined2)((uint)DAT_03ff4c48 - (uint)DAT_03ff4c4e);
          if ((int)(uint)cal_18d92 < (int)((uint)DAT_03ff4c48 - (uint)DAT_03ff4c4e)) {
            cVar3 = '\x10';
          }
          else {
            uVar6 = ((DAT_03ff4c60 * 10) / (uint)DAT_03ff4c36 + 5) / 10;
            uVar8 = (ushort)uVar6;
            if ((cal_18d94 < uVar6) || (uVar6 < cal_18d96)) {
              DAT_03ff4c54 = uVar8;
              if (DAT_03ff4c39 == '\0') {
                uVar6 = (uint)cal_18d9a;
                if (uVar6 != 0xff) {
                  cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
                  bVar20 = (&DAT_03ff4d1e)[uVar6 * 4];
                  bVar19 = *(byte *)(&DAT_03ff4dda + uVar6);
                  DAT_03ff4d14 = cVar3;
                  critical_enter_inf(8);
                  (&DAT_03ff4cde)[uVar6] = 1;
                  (&DAT_03ff4cf9)[bVar19] = 1;
                  (&DAT_03ff4e61)[uVar6] = 0;
                  (&DAT_03ff4e7c)[bVar19] = 0;
                  if (DAT_03ff4cdd == '\0') {
                    uStack_7a = DAT_03ff535c;
                    if (cal_18e26 == 1) {
                      DAT_03ff4c98 = DAT_03ff5364;
                    }
                    else if (cal_18e26 == 2) {
                      DAT_03ff4c98 = DAT_03ff5360;
                    }
                    else if (cal_18e26 == 3) {
                      DAT_03ff4c98 = DAT_03ff5368;
                    }
                    else {
                      DAT_03ff4c98 = DAT_03ff536c;
                    }
                    DAT_03ff4c88 = DAT_03ff5120;
                    DAT_03ff4c90 = DAT_03ff5124;
                    DAT_03ff4c8c = DAT_03ff5148;
                    DAT_03ff4c94 = DAT_03ff514c;
                    if (cal_18e27 == 0) {
                      critical_enter_inf(9);
                      DAT_03ff4ca4 = DAT_03ff5158;
                      DAT_03ff4ca8 = DAT_03ff515c;
                      critical_exit_inf();
                    }
                    else {
                      critical_enter_inf(9);
                      DAT_03ff4ca4 = DAT_03ff50b4;
                      DAT_03ff4ca8 = DAT_03ff50b8;
                      critical_exit_inf();
                    }
                    DAT_03ff4ca0 = torque_actual_q8;
                    DAT_03ff4c9c = DAT_03ff5094;
                    DAT_03ff4cac = DAT_03ff4b64;
                    DAT_03ff4cdd = '\x01';
                    DAT_03ff4d16 = cVar3;
                  }
                  DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
                  if (DAT_03ff4d15 == 3) {
                    DAT_03ff4d15 = 2;
                  }
                  critical_exit_inf();
                }
                cVar3 = '\b';
              }
              else {
                cVar3 = (DAT_03ff4c39 == '!') * ' ' + '\x01';
              }
            }
            else {
              DAT_03ff9074 = uVar8;
              if (DAT_03ff4c39 == '\0') {
                uVar6 = (uint)cal_18d9a;
                cVar15 = '\x01';
                if (uVar6 != 0xff) {
                  bStack_7b = *(byte *)(&DAT_03ff4dda + uVar6);
                  if (((&DAT_03ff4e61)[uVar6] == '\0' && (&DAT_03ff4e7c)[bStack_7b] == '\0')
                      && (&DAT_03ff4cf9)[bStack_7b] == '\0') {
                    (&DAT_03ff4e61)[uVar6] = '\x01';
                    cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
                    critical_enter_inf(8);
                    bVar20 = 1;
                    iVar9 = 0;
                    do {
                      if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar3) {
                        bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
                      }
                      if (cVar3 == (&DAT_03ff4d20)[iVar9 * 4]) {
                        bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
                      }
                      if (cVar3 == (&DAT_03ff4d24)[iVar9 * 4]) {
                        bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
                      }
                      iVar9 = iVar9 + 3;
                    } while (iVar9 < 0x1b);
                    if (bVar20 != 0) {
                      (&DAT_03ff4e7c)[bStack_7b] = bVar20;
                    }
                    critical_exit_inf();
                  }
                }
                cVar3 = '\x11';
              }
              else {
                cVar3 = '\x01';
              }
            }
          }
        }
      }
    }
    else {
      cVar3 = '\x02';
    }
  }
  else {
    if (DAT_03ff4c3c != '\x11') {
      if (DAT_03ff4c3c == ' ') goto LAB_00055588;
      if (DAT_03ff4c3c != '!') {
        DAT_03ff5b46 = cal_18d8e;
        cVar15 = '\0';
        cVar3 = '\x10';
        goto LAB_00055528;
      }
    }
LAB_00055900:
    if (iVar9 == 1) {
      DAT_03ff5b46 = cal_18d8e;
      cVar3 = '\x10';
    }
  }
LAB_00055528:
  (&DAT_03ff4c3a)[bStack_78] = cVar3;
  (&DAT_03ff4c37)[bStack_78] = cVar15;
  if (cVar3 == '\b') {
    iVar9 = 8;
  }
  else if ((cVar15 == '\x01') || (cVar15 == '!')) {
    iVar9 = 1;
  }
  else {
    iVar9 = 0;
  }
  if ((bVar18 == 8) || (iVar9 == 8)) {
    cVar15 = '\b';
  }
  else if (bVar18 == 4) {
    cVar15 = '\x04';
  }
  else if ((bVar18 == 2) || (iVar9 == 2)) {
    cVar15 = '\x02';
  }
  else if ((bVar18 == 0) || (iVar9 == 0)) {
    cVar15 = '\0';
  }
  else {
    cVar15 = '\x01';
  }
  if ((uint)cal_18d88 < 0x80000000) {
    iVar9 = cal_18d88;
  }
  else {
    iVar9 = 0x7fffffff;
  }
  iVar9 = mul_shift_round((uint)uStack_76 - (uint)DAT_03ff9074,iVar9,0x10);
  *piStack_74 = iVar9;
  cVar3 = cStack_4f;
  if (cal_18da5 == 1) {
    iStack_68 = DAT_03ff52c4;
  }
  else if (cal_18da5 == 2) {
    iStack_68 = DAT_03ff52c0;
  }
  else if (cal_18da5 == 3) {
    iStack_68 = DAT_03ff52c8;
  }
  else {
    iStack_68 = motor_speed_signed_q8_inf;
  }
  if (cal_18da4 == 0) {
    DAT_03ff4c30 = local_5c + local_60 + local_64;
    if ((int)DAT_03ff4c30 < 0) {
      uVar6 = ~DAT_03ff4c30 + 1;
    }
    else {
      uVar6 = DAT_03ff4c30;
    }
  }
  else {
    FUN_0004a300(&local_6c,&uStack_6e,&uStack_70);
    DAT_03ff4c30 =
         mul_shift_round((uint)local_6c + (uint)uStack_6e + (uint)uStack_70 + (uint)cal_18d90 * -3,
                         cal_18d88,0x10);
    if ((int)DAT_03ff4c30 < 0) {
      uVar6 = ~DAT_03ff4c30 + 1;
    }
    else {
      uVar6 = DAT_03ff4c30;
    }
  }
  bVar20 = DAT_03ff4d62;
  cVar11 = DAT_03ff4d60;
  switch(DAT_03ff4c7a) {
  case 0:
    DAT_03ff4c7c = 0;
    DAT_03ff4c7a = 1;
    DAT_03ff5b4a = cal_18da6;
    break;
  case 1:
  case 0x11:
    if (((cVar16 == '\x01') && (cVar3 == '\x01')) && (cVar15 == '\x01')) {
      if ((uint)cal_18db4 < uVar6) {
        if ((uint)DAT_03ff4c7c + (uint)cal_18da8 < 0x10000) {
          DAT_03ff4c7c = (ushort)((uint)DAT_03ff4c7c + (uint)cal_18da8);
        }
        else {
          DAT_03ff4c7c = 0xffff;
        }
        DAT_03ff4c7a = 4;
      }
      else {
        if ((int)((uint)DAT_03ff4c7c - (uint)cal_18dac) < 0) {
          uVar6 = 0;
        }
        else {
          uVar6 = (uint)DAT_03ff4c7c - (uint)cal_18dac & 0xffff;
        }
        DAT_03ff4c7c = (ushort)uVar6;
        if (cal_18db0 < iStack_68) {
          if (((uVar6 == 0) && (DAT_03ff5b4a == 0)) && (DAT_03ff4c7a != 0x11)) {
            uVar6 = (uint)(byte)DAT_03ff4dfc;
            if ((DAT_03ff4e72 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4dfc] == '\0') &&
                (&DAT_03ff4cf9)[(byte)DAT_03ff4dfc] == '\0') {
              bVar20 = 1;
              DAT_03ff4e72 = '\x01';
              critical_enter_inf(8);
              iVar9 = 0;
              do {
                if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar11) {
                  bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
                }
                if (cVar11 == (&DAT_03ff4d20)[iVar9 * 4]) {
                  bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
                }
                if (cVar11 == (&DAT_03ff4d24)[iVar9 * 4]) {
                  bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
                }
                iVar9 = iVar9 + 3;
              } while (iVar9 < 0x1b);
              if (bVar20 != 0) {
                (&DAT_03ff4e7c)[uVar6] = bVar20;
              }
              critical_exit_inf();
            }
            DAT_03ff4c7a = 0x11;
          }
        }
        else {
          DAT_03ff5b4a = cal_18da6;
        }
      }
    }
    else {
      DAT_03ff4c7a = 2;
    }
    break;
  case 2:
    if (((cVar16 == '\x01') && (cVar3 == '\x01')) && (cVar15 == '\x01')) {
      DAT_03ff4c7a = 0;
    }
    break;
  default:
    DAT_03ff4c7a = 0;
    break;
  case 4:
    if (((cVar16 == '\x01') && (cVar3 == '\x01')) && (cVar15 == '\x01')) {
      if ((uint)cal_18db4 < uVar6) {
        if ((uint)cal_18da8 + (uint)DAT_03ff4c7c < 0x10000) {
          uVar6 = (uint)cal_18da8 + (uint)DAT_03ff4c7c & 0xffff;
        }
        else {
          uVar6 = 0xffff;
        }
        DAT_03ff4c7c = (ushort)uVar6;
        if (DAT_03ff4c7e <= uVar6) {
          uVar6 = (uint)(byte)DAT_03ff4dfc;
          DAT_03ff4d14 = DAT_03ff4d60;
          critical_enter_inf(8);
          DAT_03ff4cef = 1;
          (&DAT_03ff4cf9)[uVar6] = 1;
          DAT_03ff4e72 = '\0';
          (&DAT_03ff4e7c)[uVar6] = 0;
          if (DAT_03ff4cdd == '\0') {
            uStack_6a = DAT_03ff535c;
            if (cal_18e26 == 1) {
              DAT_03ff4c98 = DAT_03ff5364;
            }
            else if (cal_18e26 == 2) {
              DAT_03ff4c98 = DAT_03ff5360;
            }
            else if (cal_18e26 == 3) {
              DAT_03ff4c98 = DAT_03ff5368;
            }
            else {
              DAT_03ff4c98 = DAT_03ff536c;
            }
            DAT_03ff4c88 = DAT_03ff5120;
            DAT_03ff4c90 = DAT_03ff5124;
            DAT_03ff4c8c = DAT_03ff5148;
            DAT_03ff4c94 = DAT_03ff514c;
            if (cal_18e27 == 0) {
              critical_enter_inf(9);
              DAT_03ff4ca4 = DAT_03ff5158;
              DAT_03ff4ca8 = DAT_03ff515c;
              critical_exit_inf();
            }
            else {
              critical_enter_inf(9);
              DAT_03ff4ca4 = DAT_03ff50b4;
              DAT_03ff4ca8 = DAT_03ff50b8;
              critical_exit_inf();
            }
            DAT_03ff4ca0 = torque_actual_q8;
            DAT_03ff4c9c = DAT_03ff5094;
            DAT_03ff4cac = DAT_03ff4b64;
            DAT_03ff4d16 = cVar11;
            DAT_03ff4cdd = '\x01';
          }
          DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
          if (DAT_03ff4d15 == 3) {
            DAT_03ff4d15 = 2;
          }
          critical_exit_inf();
          DAT_03ff4c7a = 8;
        }
      }
      else {
        if ((int)((uint)DAT_03ff4c7c - (uint)cal_18dac) < 0) {
          DAT_03ff4c7c = 0;
        }
        else {
          DAT_03ff4c7c = (ushort)((uint)DAT_03ff4c7c - (uint)cal_18dac);
        }
        DAT_03ff4c7a = 1;
        DAT_03ff5b4a = cal_18da6;
      }
    }
    else {
      DAT_03ff4c7a = 2;
    }
    break;
  case 8:
    break;
  }
  bVar20 = DAT_03ff4c7a & 0xf;
  if (((cVar16 == '\b') || (cStack_4f == '\b')) || ((cVar15 == '\b' || (bVar20 == 8)))) {
    uVar21 = 8;
  }
  else if (((cVar16 == '\x04') || (cStack_4f == '\x04')) || ((cVar15 == '\x04' || (bVar20 == 4)))) {
    uVar21 = 4;
  }
  else if ((((cVar16 == '\x02') || (cStack_4f == '\x02')) || (cVar15 == '\x02')) || (bVar20 == 2)) {
    uVar21 = 2;
  }
  else if (((cVar16 == '\0') || (cStack_4f == '\0')) || ((cVar15 == '\0' || (bVar20 == 0)))) {
    uVar21 = 0;
  }
  else {
    uVar21 = 1;
  }
  critical_enter_inf(9);
  DAT_03ff4c67 = cStack_4f;
  DAT_03ff4c6c = local_5c;
  DAT_03ff4c70 = local_60;
  DAT_03ff4c74 = local_64;
  DAT_03ff4c64 = uVar21;
  DAT_03ff4c65 = bVar20;
  DAT_03ff4c66 = cVar16;
  DAT_03ff4c68 = cVar15;
  critical_exit_inf();
  iStack_48 = hv_voltage_inverse;
  if (DAT_03ff5150 == '\x01') {
    if (hv_voltage_q8 < (short)cal_hv_present_threshold_inf) {
      DAT_03ff4ea2 = 1;
      DAT_03ff5150 = '\x12';
    }
  }
  else if (DAT_03ff5150 == '\x12') {
    if (cal_1a1e6 <= hv_voltage_q8) {
      DAT_03ff5150 = '\"';
      DAT_03ff5b4c = cal_1a1e4;
    }
  }
  else if (DAT_03ff5150 == '\"') {
    if (hv_voltage_q8 < cal_1a1e6) {
      if (hv_voltage_q8 < (short)cal_hv_present_threshold_inf) {
        DAT_03ff5150 = '\x12';
      }
    }
    else if (DAT_03ff5b4c == 0) {
      DAT_03ff4ea2 = 0;
      DAT_03ff5150 = '\x01';
    }
  }
  else if (hv_voltage_q8 < (short)cal_hv_present_threshold_inf) {
    DAT_03ff4ea2 = 1;
    DAT_03ff5150 = '\x12';
  }
  else {
    DAT_03ff4ea2 = 0;
    DAT_03ff5150 = '\x01';
  }
  iStack_4c = hv_voltage_q8;
  if (cal_hv_present_threshold_inf._2_1_ == '\x01') {
    iStack_44 = DAT_03ff52c4;
  }
  else if (cal_hv_present_threshold_inf._2_1_ == '\x02') {
    iStack_44 = DAT_03ff52c0;
  }
  else if (cal_hv_present_threshold_inf._2_1_ == '\x03') {
    iStack_44 = DAT_03ff52c8;
  }
  else {
    iStack_44 = motor_speed_signed_q8_inf;
  }
  if (DAT_03ff4775 == '\0') {
    iVar9 = cal_1a1ec;
  }
  else {
    iVar9 = cal_1a1f0;
  }
  DAT_03ff4775 = iVar9 < iStack_44;
  DAT_03ff4ea3 = DAT_03ff4775;
  if ((cal_195d9 == 1) && (control_method == 0x24)) {
    DAT_03ff4fa0 = cal_195f4;
    DAT_03ff4fa8 = cal_19600;
    DAT_03ff4f98 = cal_195e8;
    DAT_03ff4fb0 = cal_1960c;
  }
  else {
    if (cal_195d8 == 1) {
      iStack_40 = DAT_03ff5364;
    }
    else if (cal_195d8 == 2) {
      iStack_40 = DAT_03ff5360;
    }
    else if (cal_195d8 == 3) {
      iStack_40 = DAT_03ff5368;
    }
    else {
      iStack_40 = DAT_03ff536c;
    }
    uStack_3c = DAT_03ff535c;
    if (iStack_40 < cal_195dc) {
      DAT_03ff4fa0 = cal_195f0;
      DAT_03ff4fa8 = cal_195fc;
      DAT_03ff4f98 = cal_195e4;
      DAT_03ff4fb0 = cal_19608;
    }
    else if (cal_195dc + 0x100 < iStack_40) {
      DAT_03ff4fa0 = cal_195ec;
      DAT_03ff4fa8 = cal_195f8;
      DAT_03ff4f98 = cal_195e0;
      DAT_03ff4fb0 = cal_19604;
    }
    else {
      iVar4 = iStack_40 - cal_195dc;
      iVar9 = mul_shift(DAT_03ff4f9c,iVar4,8);
      DAT_03ff4fa0 = cal_195f0 + iVar9;
      iVar9 = mul_shift(DAT_03ff4fa4,iVar4,8);
      DAT_03ff4fa8 = cal_195fc + iVar9;
      iVar9 = mul_shift(DAT_03ff4f94,iVar4,8);
      DAT_03ff4f98 = cal_195e4 + iVar9;
      iVar9 = mul_shift(DAT_03ff4fac,iVar4,8);
      DAT_03ff4fb0 = cal_19608 + iVar9;
    }
  }
  if (DAT_03ff4cbe == '\0') {
    local_2f = 0;
    local_2e = 0;
    local_2d = 0;
    bVar20 = DAT_03ff535a & 0xf;
    iStack_34 = DAT_03ff52c4;
    critical_enter_inf(5);
    local_2d = DAT_03ff4c66;
    local_2e = DAT_03ff4c67;
    local_2f = DAT_03ff4c68;
    critical_exit_inf();
    if ((((local_2d != '\0') && (local_2e != '\0')) && (local_2f != '\0')) && (bVar20 != 0)) {
      DAT_03ff4cc8 = DAT_03ff9006;
      DAT_03ff4cc6 = DAT_03ff9004;
      DAT_03ff4cc1 = DAT_03ff9002;
      DAT_03ff4cb0 = DAT_03ff9000;
      DAT_03ff4cb2 = DAT_03ff9001;
      DAT_03ff52f0 = DAT_03ff9006;
      DAT_03ff4cbe = '\x01';
    }
  }
  else if (DAT_03ff4cbe == '\x01') {
    local_2f = 0;
    local_2e = 0;
    local_2d = 0;
    iStack_34 = 0;
    if ((DAT_03ff4d15 & 2) == 0) {
      pbVar12 = &DAT_03ff4e97;
      bVar20 = 0;
      iVar9 = 0;
      do {
        bVar18 = *pbVar12;
        pbVar13 = pbVar12 + 1;
        pbVar12 = pbVar12 + 2;
        bVar20 = bVar20 | bVar18 | *pbVar13;
        iVar9 = iVar9 + 2;
      } while (iVar9 < 0xe);
      DAT_03ff4cdc = bVar20;
      if (cal_18700 == 0) {
        bStack_38 = rx_115_mode_used;
        torque_command_q8 = mul_shift((int)rx_115_torque_request,cal_cNm_to_q8_a,0x18);
        local_39 = DAT_03ff5225;
        local_37 = DAT_03ff521f;
        local_35 = DAT_03ff521e;
        DAT_03ff4ccc = 0;
        DAT_03ff4cc2 = 0;
        uStack_3a = 0;
        if (DAT_03ff521e == '\0') {
          uVar8 = 0;
        }
        else if ((DAT_03ff5225 & 2) == 2) {
          uVar8 = 2;
        }
        else if ((DAT_03ff5225 & 1) == 1) {
          uVar8 = 3;
        }
        else {
          uVar8 = 1;
        }
        if (3 < uVar8) {
          uVar8 = 3;
        }
        iVar9 = (short)uVar8 * 6;
        DAT_03ff4cb9 = *(undefined1 *)(iVar9 + 0x18e0f);
        DAT_03ff4cb5 = *(char *)(iVar9 + 0x18e10);
        DAT_03ff4cbb = *(char *)(iVar9 + 0x18e11);
        DAT_03ff4cb3 = *(char *)(iVar9 + 0x18e12);
        DAT_03ff4cb8 = *(char *)(iVar9 + 0x18e13);
      }
      else {
        bVar1 = true;
        torque_command_q8 = DAT_03ff4ed4;
        DAT_03ff4ccc = DAT_03ff4ed0;
        uVar8 = 0;
        DAT_03ff4cc2 = (short)DAT_03ff4ec4;
        do {
          if ((&DAT_00018dd2)[(short)uVar8 * 6] == DAT_03ff4eac) {
            bVar1 = false;
          }
          uVar8 = uVar8 + 1 & 0xff;
        } while ((uVar8 < 10) && (bVar1));
        if (bVar1) {
          uVar8 = 0;
        }
        else {
          uVar8 = uVar8 - 1 & 0xff;
        }
        if (9 < uVar8) {
          uVar8 = 9;
        }
        iVar9 = (short)uVar8 * 6;
        DAT_03ff4cb9 = (&DAT_00018dd3)[iVar9];
        DAT_03ff4cb5 = (&DAT_00018dd4)[iVar9];
        DAT_03ff4cbb = (&DAT_00018dd5)[iVar9];
        DAT_03ff4cb3 = (&DAT_00018dd6)[iVar9];
        DAT_03ff4cb8 = *(char *)(iVar9 + 0x18dd7);
      }
      if (DAT_03ff4cbd == '\0') {
        if (bVar20 == 0) {
          set_drive_request(DAT_03ff4cb3,DAT_03ff4cb9,torque_command_q8,DAT_03ff4ccc,
                            (int)DAT_03ff4cc2,(int)DAT_03ff4cb5,(int)DAT_03ff4cbb,
                            (int)DAT_03ff4cb8);
          if (DAT_03ff4cb3 == '\x01') {
            DAT_03ff4cbd = '\x01';
          }
        }
        else {
          set_drive_request(0,0,0,0,0,0,0,0);
          DAT_03ff4cbd = '\x14';
        }
      }
      else if (DAT_03ff4cbd == '\x01') {
        if (bVar20 == 0) {
          set_drive_request(DAT_03ff4cb3,DAT_03ff4cb9,torque_command_q8,DAT_03ff4ccc,
                            (int)DAT_03ff4cc2,(int)DAT_03ff4cb5,(int)DAT_03ff4cbb,
                            (int)DAT_03ff4cb8);
          if (DAT_03ff4cb3 == '\x01') {
            if (DAT_03ff4cb8 != '\0') {
              DAT_03ff4cbd = '\x10';
            }
          }
          else {
            DAT_03ff4cbd = '\0';
          }
        }
        else {
          set_drive_request(0,0,0,0,0,0,0,0);
          DAT_03ff4cbd = '\x14';
        }
      }
      else if (DAT_03ff4cbd == '\x10') {
        if (bVar20 == 0) {
          set_drive_request(DAT_03ff4cb3,DAT_03ff4cb9,torque_command_q8,DAT_03ff4ccc,
                            (int)DAT_03ff4cc2,(int)DAT_03ff4cb5,(int)DAT_03ff4cbb,
                            (int)DAT_03ff4cb8);
          if (DAT_03ff4cb3 == '\x01') {
            if (DAT_03ff52df == '\x01') {
              cVar16 = '\x01';
            }
            else if (DAT_03ff52df == '\b') {
              cVar16 = '\0';
            }
            else if (((DAT_03ff52df == '\x10') || (DAT_03ff52df == ' ')) ||
                    (DAT_03ff52df == '1')) {
              cVar16 = '\x02';
            }
            else if (DAT_03ff52df == 'Q') {
              cVar16 = '\x03';
            }
            else {
              cVar16 = (DAT_03ff52dd == '\0') * '\x02' + '\x02';
            }
            if ((cVar16 != '\x02') && (DAT_03ff4cb8 == '\0')) {
              DAT_03ff4cbd = '\x01';
            }
          }
          else {
            DAT_03ff4cbd = '\0';
          }
        }
        else {
          set_drive_request(0,0,0,0,0,0,0,0);
          DAT_03ff4cbd = '\x14';
        }
      }
      else if (DAT_03ff4cbd == '\x14') {
        if ((((bVar20 == 0) && (torque_command_q8 == 0)) && (DAT_03ff4ccc == 0)) &&
           (DAT_03ff4cb3 == '\0')) {
          DAT_03ff4cbd = '\0';
        }
      }
      else {
        set_drive_request(0,0,0,0,0,0,0,0);
        DAT_03ff4cbd = '\0';
      }
    }
    else {
      set_drive_request(0,0,0,0,0,0,0,0);
      DAT_03ff4cbd = '\0';
      DAT_03ff4cbe = '\b';
    }
  }
  else if (DAT_03ff4cbe == '\b') {
    iStack_34 = 0;
    local_2d = 0;
    local_2e = 0;
    local_2f = 0;
    iVar9 = FUN_0004ec78();
    if (iVar9 != 0) {
      DAT_03ff5293 = '\x01';
      set_drive_request(2,0,0,0,0,0,0,0);
      DAT_03ff4cbe = '\x18';
    }
  }
  else if (DAT_03ff4cbe != '\x18') {
    DAT_03ff4cbe = '\0';
  }
  DAT_03ff5408 = DAT_03ff5408 + 1;
  return;
}

/* ---- motor_control_task at 0x575d0, called by: FUN_00031934 */
/* [verified] derating gain, final torque limits, actual torque filter, Id/Iq references and current
   control */

void motor_control_task(void)

{
  int *piVar1;
  undefined4 uVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  byte bVar12;
  short sVar13;
  char cVar14;
  uint uVar15;
  byte bVar16;
  uint uVar17;
  uint uVar18;
  bool bVar19;
  short asStack_166 [2];
  char local_161;
  short sStack_160;
  short sStack_15e;
  int iStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  int iStack_150;
  short sStack_14a;
  uint uStack_148;
  short sStack_142;
  int iStack_140;
  int iStack_13c;
  short sStack_136;
  int local_134;
  int local_130;
  int local_12c;
  int local_128;
  uint uStack_124;
  int local_120;
  int local_11c;
  short sStack_118;
  short sStack_116;
  int local_114;
  int local_110;
  int local_10c;
  short local_108;
  short local_106;
  short sStack_104;
  short local_102;
  short sStack_100;
  short sStack_fe;
  int *piStack_fc;
  int iStack_f8;
  int *piStack_f4;
  int *piStack_f0;
  int iStack_ec;
  int iStack_e8;
  int local_e4;
  int local_e0;
  int local_dc;
  short local_d6;
  int iStack_d4;
  undefined4 uStack_d0;
  int iStack_cc;
  short sStack_c6;
  short sStack_c4;
  short sStack_c2;
  int local_c0;
  int local_bc;
  undefined4 uStack_b8;
  short sStack_b4;
  short sStack_b2;
  int *piStack_b0;
  int local_ac;
  int iStack_a8;
  int iStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  int local_98;
  int iStack_94;
  int iStack_90;
  undefined4 uStack_8c;
  int iStack_88;
  int iStack_84;
  int local_80;
  short sStack_7a;
  short sStack_78;
  short local_76;
  undefined4 uStack_74;
  int iStack_70;
  int iStack_6c;
  int local_68;
  short sStack_62;
  short sStack_60;
  short local_5e;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  int iStack_54;
  int iStack_50;
  int local_4c;
  short sStack_46;
  short sStack_44;
  short local_42;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  byte bStack_34;
  undefined1 uStack_33;
  ushort uStack_32;
  ushort uStack_30;
  ushort uStack_2e;
  
  local_161 = '\0';
  asStack_166[1] = 0;
  asStack_166[0] = 0;
  iVar4 = FUN_00049284();
  if (iVar4 == 1) {
    iVar4 = FUN_00049284();
    if (iVar4 == 1) {
      local_161 = DAT_03ff51ac;
      cVar14 = DAT_03ff5179;
    }
    else {
      local_161 = '\0';
      cVar14 = '\x02';
    }
    if ((cVar14 == '\x01') && (local_161 != '\0')) {
      get_supply_voltages_inf(asStack_166 + 1,asStack_166);
      if (DAT_03ff5396 == '\x01') {
        if (asStack_166[0] < DAT_03ff53d0) {
          DAT_03ff5396 = '\x02';
          DAT_03ff5b7c = DAT_03ff53a8;
        }
      }
      else if (asStack_166[0] < DAT_03ff53bc) {
        DAT_03ff5b7c = DAT_03ff53a8;
      }
      else if (DAT_03ff5b7c == 0) {
        DAT_03ff5396 = '\x01';
      }
      bVar19 = DAT_03ff5396 == '\x02';
    }
    else {
      bVar19 = true;
    }
  }
  else {
    bVar19 = true;
  }
  iVar4 = hv_sense_frame_get(hv_sense_frame);
  bVar12 = DAT_03ff4d76;
  cVar14 = DAT_03ff4d74;
  switch(DAT_03ff5297) {
  case '\0':
    if (bVar19) {
      DAT_03ff5297 = '\x02';
    }
    else if (iVar4 == 0) {
      if (DAT_03ff5b60 == 0) {
        DAT_03ff5b5c = cal_1a28a;
        DAT_03ff5297 = '\x04';
      }
    }
    else {
      DAT_03ff5b60 = cal_1a290;
      DAT_03ff5b5e = cal_1a28c;
      hv_sense_frame_decode();
      DAT_03ff5297 = '\x01';
    }
    break;
  case '\x01':
  case '\x11':
    if (bVar19) {
      DAT_03ff5297 = '\x02';
    }
    else if (iVar4 == 0) {
      if (DAT_03ff5b60 == 0) {
        DAT_03ff5b5c = cal_1a28a;
        DAT_03ff5297 = '\x04';
      }
    }
    else {
      iVar4 = hv_sense_frame_decode();
      cVar14 = DAT_03ff4d74;
      if (iVar4 == 0) {
        DAT_03ff5b60 = cal_1a290;
        if ((DAT_03ff5b5e == 0) && (DAT_03ff5297 != '\x11')) {
          DAT_03ff5297 = '\x11';
          bVar12 = (byte)DAT_03ff4e06;
          if ((DAT_03ff4e77 == '\0' && (&DAT_03ff4e7c)[bVar12] == '\0') &&
              (&DAT_03ff4cf9)[bVar12] == '\0') {
            bVar16 = 1;
            DAT_03ff4e77 = '\x01';
            critical_enter_inf(8);
            iVar4 = 0;
            do {
              if ((&DAT_03ff4d1c)[iVar4 * 4] == cVar14) {
                bVar16 = bVar16 & (&DAT_03ff4e61)[iVar4];
              }
              if (cVar14 == (&DAT_03ff4d20)[iVar4 * 4]) {
                bVar16 = bVar16 & (&DAT_03ff4e62)[iVar4];
              }
              if (cVar14 == (&DAT_03ff4d24)[iVar4 * 4]) {
                bVar16 = bVar16 & (&DAT_03ff4e63)[iVar4];
              }
              iVar4 = iVar4 + 3;
            } while (iVar4 < 0x1b);
            if (bVar16 != 0) {
              (&DAT_03ff4e7c)[bVar12] = bVar16;
            }
            critical_exit_inf();
          }
        }
      }
      else if (DAT_03ff5b60 == 0) {
        DAT_03ff5b5c = cal_1a28a;
        DAT_03ff5297 = '\x04';
      }
    }
    break;
  case '\x02':
    if (iVar4 != 0) {
      hv_sense_frame_decode();
    }
    if (!bVar19) {
      DAT_03ff5b60 = cal_1a28e;
      DAT_03ff5297 = '\0';
    }
    break;
  case '\x04':
    if (bVar19) {
      DAT_03ff5297 = '\x02';
    }
    else if (iVar4 == 0) {
      if (DAT_03ff5b5c == 0) {
        DAT_03ff5297 = '\b';
        uVar8 = (uint)(byte)DAT_03ff4e06;
        DAT_03ff4d14 = DAT_03ff4d74;
        critical_enter_inf();
        DAT_03ff4cf4 = 1;
        (&DAT_03ff4cf9)[uVar8] = 1;
        DAT_03ff4e77 = '\0';
        (&DAT_03ff4e7c)[uVar8] = 0;
        if (DAT_03ff4cdd == '\0') {
          sStack_160 = DAT_03ff535c;
          if (cal_18e26 == 1) {
            DAT_03ff4c98 = DAT_03ff5364;
          }
          else if (cal_18e26 == 2) {
            DAT_03ff4c98 = DAT_03ff5360;
          }
          else if (cal_18e26 == 3) {
            DAT_03ff4c98 = DAT_03ff5368;
          }
          else {
            DAT_03ff4c98 = DAT_03ff536c;
          }
          DAT_03ff4c88 = DAT_03ff5120;
          DAT_03ff4c90 = DAT_03ff5124;
          DAT_03ff4c8c = DAT_03ff5148;
          DAT_03ff4c94 = DAT_03ff514c;
          if (cal_18e27 == 0) {
            critical_enter_inf(9);
            DAT_03ff4ca4 = DAT_03ff5158;
            DAT_03ff4ca8 = DAT_03ff515c;
            critical_exit_inf();
          }
          else {
            critical_enter_inf(9);
            DAT_03ff4ca4 = DAT_03ff50b4;
            DAT_03ff4ca8 = DAT_03ff50b8;
            critical_exit_inf();
          }
          DAT_03ff4ca0 = torque_actual_q8;
          DAT_03ff4c9c = DAT_03ff5094;
          DAT_03ff4cac = DAT_03ff4b64;
          DAT_03ff4d16 = cVar14;
          DAT_03ff4cdd = '\x01';
        }
        DAT_03ff4d15 = DAT_03ff4d15 | bVar12;
        if (DAT_03ff4d15 == 3) {
          DAT_03ff4d15 = 2;
        }
        critical_exit_inf();
      }
    }
    else {
      iVar4 = hv_sense_frame_decode();
      bVar12 = DAT_03ff4d76;
      cVar14 = DAT_03ff4d74;
      if (iVar4 == 0) {
        DAT_03ff5b60 = cal_1a290;
        DAT_03ff5b5e = cal_1a28c;
        DAT_03ff5297 = '\x01';
      }
      else if (DAT_03ff5b5c == 0) {
        DAT_03ff5297 = '\b';
        uVar8 = (uint)(byte)DAT_03ff4e06;
        DAT_03ff4d14 = DAT_03ff4d74;
        critical_enter_inf();
        DAT_03ff4cf4 = 1;
        (&DAT_03ff4cf9)[uVar8] = 1;
        DAT_03ff4e77 = '\0';
        (&DAT_03ff4e7c)[uVar8] = 0;
        if (DAT_03ff4cdd == '\0') {
          sStack_15e = DAT_03ff535c;
          if (cal_18e26 == 1) {
            DAT_03ff4c98 = DAT_03ff5364;
          }
          else if (cal_18e26 == 2) {
            DAT_03ff4c98 = DAT_03ff5360;
          }
          else if (cal_18e26 == 3) {
            DAT_03ff4c98 = DAT_03ff5368;
          }
          else {
            DAT_03ff4c98 = DAT_03ff536c;
          }
          DAT_03ff4c88 = DAT_03ff5120;
          DAT_03ff4c90 = DAT_03ff5124;
          DAT_03ff4c8c = DAT_03ff5148;
          DAT_03ff4c94 = DAT_03ff514c;
          if (cal_18e27 == 0) {
            critical_enter_inf(9);
            DAT_03ff4ca4 = DAT_03ff5158;
            DAT_03ff4ca8 = DAT_03ff515c;
            critical_exit_inf();
          }
          else {
            critical_enter_inf(9);
            DAT_03ff4ca4 = DAT_03ff50b4;
            DAT_03ff4ca8 = DAT_03ff50b8;
            critical_exit_inf();
          }
          DAT_03ff4ca0 = torque_actual_q8;
          DAT_03ff4c9c = DAT_03ff5094;
          DAT_03ff4cac = DAT_03ff4b64;
          DAT_03ff4d16 = cVar14;
          DAT_03ff4cdd = '\x01';
        }
        DAT_03ff4d15 = DAT_03ff4d15 | bVar12;
        if (DAT_03ff4d15 == 3) {
          DAT_03ff4d15 = 2;
        }
        critical_exit_inf();
      }
    }
  }
  DAT_03ff52c4 = mul_shift(DAT_03ff5364,cal_1a2a8,0x1c);
  motor_speed_signed_q8_inf = mul_shift(DAT_03ff536c,cal_1a2a8,0x1c);
  if ((int)DAT_03ff52c4 < 0) {
    DAT_03ff52c0 = ~DAT_03ff52c4 + 1;
  }
  else {
    DAT_03ff52c0 = DAT_03ff52c4;
  }
  if (motor_speed_signed_q8_inf < 0) {
    DAT_03ff52c8 = ~motor_speed_signed_q8_inf + 1;
  }
  else {
    DAT_03ff52c8 = motor_speed_signed_q8_inf;
  }
  iStack_150 = 0;
  sStack_14a = 0;
  if (cal_18708 != 0) {
    sStack_14a = DAT_03ff535c;
    if (cal_19064 == 1) {
      iStack_150 = DAT_03ff5364;
    }
    else if (cal_19064 == 2) {
      iStack_150 = DAT_03ff5360;
    }
    else if (cal_19064 == 3) {
      iStack_150 = DAT_03ff5368;
    }
    else {
      iStack_150 = DAT_03ff536c;
    }
    uVar10 = mul_shift_round(iStack_150,cal_195d4,0x10);
    iVar4 = mul_shift_round(DAT_03ff54ac,cal_195cc,0x18);
    DAT_03ff4f60 = (undefined2)(iVar4 * 10000);
    uVar8 = mul_shift_round(iVar4 * 10000,uVar10,0x18);
    iVar4 = mul_shift_round(uVar8,cal_195d0,0x10);
    DAT_03ff4f68 = iStack_150;
    uStack_154 = 0;
    if (iVar4 < cal_1906c) {
      iStack_15c = 0;
      uStack_158 = 0;
      iVar4 = 0;
      iVar7 = 0;
      iVar9 = 0;
      iVar11 = 0;
      iVar5 = 0;
      iVar6 = 0;
    }
    else if (iVar4 < cal_19068) {
      uVar17 = uVar8 + ((uint)((int)uVar8 >> 0x1f) >> 0x10);
      uVar18 = uVar17 >> 0x10;
      uVar15 = uVar18 + 1 & 0xffff;
      uVar8 = uVar8 & 0xff00;
      DAT_03ff4f62 = (undefined2)(uVar17 >> 0x10);
      DAT_03ff4f64 = (undefined2)(uVar18 + 1);
      DAT_03ff4f66 = (undefined2)uVar8;
      iVar5 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019070 + uVar18 * 0x1c),
                              *(undefined4 *)(&DAT_00019070 + uVar15 * 0x1c));
      iVar11 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019074 + uVar18 * 0x1c),
                               *(undefined4 *)(&DAT_00019074 + uVar15 * 0x1c));
      iVar9 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019078 + uVar18 * 0x1c),
                              *(undefined4 *)(&DAT_00019078 + uVar15 * 0x1c));
      iVar7 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_0001907c + uVar18 * 0x1c),
                              *(undefined4 *)(&DAT_0001907c + uVar15 * 0x1c));
      iVar4 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019080 + uVar18 * 0x1c),
                              *(undefined4 *)(&DAT_00019080 + uVar15 * 0x1c));
      iStack_15c = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019084 + uVar18 * 0x1c),
                                   *(undefined4 *)(&DAT_00019084 + uVar15 * 0x1c));
      uStack_158 = 0;
      iVar6 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019088 + uVar18 * 0x1c),
                              *(undefined4 *)(&DAT_00019088 + uVar15 * 0x1c));
    }
    else {
      iStack_15c = cal_195c4;
      uStack_158 = 0;
      iVar4 = cal_195c0;
      iVar7 = cal_195bc;
      iVar9 = cal_195b8;
      iVar11 = cal_195b4;
      iVar5 = cal_195b0;
      iVar6 = cal_195c8;
    }
    critical_enter_inf(10);
    DAT_03ff4f6c = uStack_154;
    DAT_03ff4f84 = 0;
    DAT_03ff4f88 = iStack_15c;
    DAT_03ff4f8c = uStack_158;
    DAT_03ff4f70 = iVar5;
    DAT_03ff4f74 = iVar11;
    DAT_03ff4f78 = iVar9;
    DAT_03ff4f7c = iVar7;
    DAT_03ff4f80 = iVar4;
    DAT_03ff4f90 = iVar6;
    critical_exit_inf();
  }
  sVar13 = DAT_03ff4f2a;
  if (0x1fff < DAT_03ff4f2a) {
    sVar13 = DAT_03ff4f2a + -0x4000;
  }
  DAT_03ff5036 = DAT_03ff5114 - cal_1962a;
  DAT_03ff5038 = DAT_03ff5116 + cal_1962c;
  if (((cal_19628 == 1) && (drive_mode_request_inf != 0)) && (cal_19630 <= motor_speed_q8)) {
    if (DAT_03ff4f24 == '\0') {
      if (((torque_request_q8 < 0) || (DAT_03ff5036 <= sVar13)) &&
         ((-1 < torque_request_q8 || (sVar13 <= DAT_03ff5038)))) {
        gain_ramp_state = 1;
      }
      else {
        gain_ramp_state = 3;
      }
    }
    else {
      gain_ramp_state = 2;
    }
  }
  else {
    gain_ramp_state = 1;
  }
  iVar4 = FUN_0004a0a0(&sStack_142);
  DAT_03ff52a2 = sStack_142 * (ushort)cal_1a29c;
  if (0x2000 < DAT_03ff52a2) {
    DAT_03ff52a2 = DAT_03ff52a2 + -0x4000;
  }
  uStack_148 = DAT_03ff52c0;
  if (cal_1a298 <= (int)DAT_03ff52c0) {
    if (iVar4 == 1) {
      bVar19 = true;
      DAT_03ff52a4 = DAT_03ff52a2;
    }
    else {
      bVar19 = true;
      if (iVar4 != 2) {
        DAT_03ff52a4 = 0;
        DAT_03ff529e = 0;
        bVar19 = false;
        DAT_03ff52a0 = 0;
      }
    }
    if (bVar19) {
      sVar13 = DAT_03ff52a4 - DAT_03ff52a0;
      if ((int)cal_1a294 < (int)sVar13) {
        sVar13 = cal_1a294;
      }
      else if ((int)sVar13 < (int)(~(int)cal_1a294 + 1U)) {
        sVar13 = ~cal_1a294 + 1;
      }
      DAT_03ff52a0 = DAT_03ff52a0 + sVar13;
      if ((int)cal_1a292 < (int)DAT_03ff52a0) {
        DAT_03ff529e = cal_1a292 - DAT_03ff52a0 & 0x3fff;
      }
      else if ((int)DAT_03ff52a0 < (int)(~(int)cal_1a292 + 1U)) {
        DAT_03ff529e = (~cal_1a292 + 1U) - DAT_03ff52a0 & 0x3fff;
      }
      else {
        DAT_03ff529e = 0;
      }
    }
  }
  sStack_136 = gain_ramp;
  if (gain_ramp_state != 1) {
    if (gain_ramp_state == 2) {
      sStack_136 = gain_ramp - cal_gain_ramp_down;
      if (sStack_136 < 1) {
        sStack_136 = 0;
      }
    }
    else {
      sStack_136 = gain_ramp + cal_gain_ramp_up;
      if (0x3fff < sStack_136) {
        sStack_136 = 0x4000;
      }
    }
  }
  gain_ramp = sStack_136;
  if (cal_overspeed_start < motor_speed_q8) {
    if (motor_speed_q8 < cal_overspeed_start + 0x10000) {
      overspeed_factor = (cal_overspeed_start + 0x10000) - motor_speed_q8;
      sStack_136 = (short)(sStack_136 * overspeed_factor +
                           ((uint)(sStack_136 * overspeed_factor >> 0x1f) >> 0x10) >> 0x10);
    }
    else {
      sStack_136 = 0;
      overspeed_factor = 0;
    }
  }
  iStack_140 = hv_voltage_q8;
  iStack_13c = hv_voltage_inverse;
  if (hv_voltage_q8 <= cal_undervoltage_start) {
    if (cal_undervoltage_end < hv_voltage_q8) {
      undervoltage_factor = (hv_voltage_q8 - cal_undervoltage_end) * cal_undervoltage_slope;
      sStack_136 = mul_shift_round(undervoltage_factor,(int)sStack_136,0x1c);
    }
    else {
      sStack_136 = 0;
      undervoltage_factor = 0;
    }
  }
  derating_gain = sStack_136;
  local_130 = 0;
  local_134 = 0;
  critical_enter_inf(8);
  local_130 = torque_limit_max_q8;
  local_134 = torque_limit_min_q8;
  critical_exit_inf();
  iVar4 = local_130 * derating_gain;
  torque_max_final_q8 = (int)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x12)) >> 0xe;
  iVar4 = local_134 * derating_gain;
  torque_min_final_q8 = (int)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x12)) >> 0xe;
  if (drive_mode_request_inf == 0x12) {
    torque_actual_filter_state[0] = 0;
    torque_actual_filter_state[1] = 0;
    local_128 = 0;
    torque_actual_q8 = 0;
    local_12c = 0;
  }
  else {
    local_12c = torque_min_final_q8;
    local_128 = torque_max_final_q8;
    if (drive_mode_request_inf == 0) {
      torque_actual_filter_state[0] = 0;
      torque_actual_q8 = 0;
      torque_actual_filter_state[1] = 0;
    }
    else {
      uVar10 = clamp(torque_request_q8,torque_min_final_q8,torque_max_final_q8);
      torque_actual_q8 = lowpass_step(uVar10,torque_actual_filter_state,cal_actual_torque_lag);
    }
  }
  DAT_03ff508c = local_128;
  DAT_03ff5090 = local_12c;
  DAT_03ff5094 = 0;
  local_108 = 0;
  local_114 = 0;
  torque_actual_copy_q8 = torque_actual_q8;
  if (control_method == 0x21) {
    local_110 = 0;
    local_10c = 0;
    if (cal_1a1f4 == 2) {
      uStack_124 = DAT_03ff4f4c + torque_actual_q8;
    }
    else {
      uStack_124 = torque_actual_q8;
    }
    uVar8 = uStack_124;
    DAT_03ff4fe0 = uStack_124;
    if ((int)uStack_124 < 0) {
      uVar15 = ~uStack_124;
      uVar8 = mul_shift(uVar15 + 1,0x19999a,0x20);
      uVar17 = uVar8 & 0xff;
      iVar4 = (uVar15 + 1 + (uVar8 & 0xff) * -0xa00) * 0x199a;
      uVar15 = iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8 & 0xffff;
      uVar8 = (uVar8 & 0xff) + 1 & 0xff;
      if (0x14 < uVar8) {
        uVar8 = 0x14;
        uVar17 = 0x14;
      }
      local_11c = interpolate_q16(uVar15,table_id_negative_torque[uVar17],
                                  table_id_negative_torque[uVar8]);
      local_120 = interpolate_q16(uVar15,table_iq_negative_torque[uVar17],
                                  table_iq_negative_torque[uVar8]);
    }
    else {
      uVar15 = mul_shift(uStack_124,0x19999a,0x20);
      uVar17 = uVar15 & 0xff;
      iVar4 = (uVar8 + (uVar15 & 0xff) * -0xa00) * 0x199a;
      uVar18 = iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8 & 0xffff;
      uVar8 = (uVar15 & 0xff) + 1 & 0xff;
      if (0x14 < uVar8) {
        uVar8 = 0x14;
        uVar17 = 0x14;
      }
      local_11c = interpolate_q16(uVar18,table_id_positive_torque[uVar17],
                                  table_id_positive_torque[uVar8]);
      local_120 = interpolate_q16(uVar18,table_iq_positive_torque[uVar17],
                                  table_iq_positive_torque[uVar8]);
    }
    DAT_03ff4fd4 = local_11c;
    DAT_03ff4fdc = local_120;
    DAT_03ff4fd0 = local_11c + DAT_03ff5014;
    DAT_03ff4fd8 = DAT_03ff5018 + local_120;
    iVar4 = DAT_03ff5160 + local_11c + DAT_03ff5014;
    iVar7 = local_120 + DAT_03ff5164 + DAT_03ff5018;
  }
  else {
    DAT_03ff4fd8 = 0;
    DAT_03ff4fd0 = 0;
    DAT_03ff4fdc = 0;
    DAT_03ff4fd4 = 0;
    if (control_method == 0x23) {
      iVar4 = DAT_03ff4eb0;
      iVar7 = DAT_03ff4eb4;
    }
    else if (control_method == 0x24) {
      iVar4 = DAT_03ff52f4;
      iVar7 = DAT_03ff52f8;
    }
    else {
      iVar4 = 0;
      iVar7 = 0;
    }
  }
  local_110 = iVar7;
  local_10c = iVar4;
  local_108 = atan2_angle_inf(iVar7,iVar4);
  sin_cos((int)local_108,&sStack_118,&sStack_116);
  iVar4 = mul_shift(iVar4,(int)sStack_116,0xd);
  iVar7 = mul_shift(iVar7,(int)sStack_118,0xd);
  local_114 = iVar4 / 2 + iVar7 / 2;
  critical_enter_inf(9);
  DAT_03ff5148 = local_10c;
  DAT_03ff514c = local_110;
  DAT_03ff5144 = local_114;
  DAT_03ff5142 = local_108;
  critical_exit_inf();
  iStack_90 = DAT_03ff501c;
  uStack_8c = DAT_03ff5020;
  local_98 = DAT_03ff4fd4;
  iStack_94 = DAT_03ff4fdc;
  uStack_a0 = DAT_03ff50b4;
  uStack_9c = DAT_03ff50b8;
  iStack_a4 = torque_actual_copy_q8;
  if (cal_1a075 == 1) {
    motor_speed_q8 = DAT_03ff52c4;
  }
  else if (cal_1a075 == 2) {
    motor_speed_q8 = DAT_03ff52c0;
  }
  else if (cal_1a075 == 3) {
    motor_speed_q8 = DAT_03ff52c8;
  }
  else {
    motor_speed_q8 = motor_speed_signed_q8_inf;
  }
  sStack_104 = 0;
  if (cal_1a074 == 1) {
    sStack_104 = (short)DAT_03ff4ebc;
    if (sStack_104 < 0x1001) {
      if (sStack_104 < -0x1000) {
        sStack_104 = -0x1000;
      }
    }
    else {
      sStack_104 = 0x1000;
    }
    local_102 = sStack_104 + 0x1000;
    local_106 = -0x1000 - sStack_104;
  }
  else {
    critical_enter_inf(8);
    local_102 = DAT_03ff4b78;
    local_106 = DAT_03ff4b7a;
    critical_exit_inf();
    if (cal_angle_clamp_max < local_102) {
      local_102 = cal_angle_clamp_max;
    }
    if (local_106 < cal_angle_clamp_min) {
      local_106 = cal_angle_clamp_min;
    }
  }
  uVar2 = uStack_8c;
  iVar4 = iStack_90;
  uVar10 = uStack_9c;
  iStack_d4 = iStack_a4;
  iStack_ec = 0;
  iStack_e8 = 0;
  local_dc = 0;
  local_d6 = 0;
  local_e4 = 0;
  local_e0 = 0;
  DAT_03ff5114 = local_102;
  DAT_03ff5116 = local_106;
  iVar9 = mul_shift_round(iStack_90,uStack_a0,8);
  iVar7 = mul_shift_round(uVar2,uVar10,8);
  iVar9 = iVar9 + iVar7;
  iStack_ec = hv_voltage_q8;
  iStack_e8 = hv_voltage_inverse;
  DAT_03ff5044 = iVar9;
  uVar10 = mul_shift_round(iVar9);
  DAT_03ff5040 = lowpass_step(uVar10,&DAT_03ff5054,cal_19638);
  piStack_fc = &local_dc;
  local_d6 = atan2_angle_inf(uVar2,iVar4);
  sin_cos((int)local_d6,&sStack_100,&sStack_fe);
  iVar4 = mul_shift(iVar4,(int)sStack_fe,0xd);
  iVar7 = mul_shift(uVar2,(int)sStack_100,0xd);
  *piStack_fc = iVar4 / 2 + iVar7 / 2;
  iVar7 = local_dc;
  iVar4 = motor_speed_q8;
  piStack_f4 = &local_e4;
  DAT_03ff503c = local_dc;
  iStack_f8 = iStack_d4;
  piStack_f0 = &local_e0;
  uVar10 = mul_shift_round(local_dc,local_dc,8);
  iVar11 = mul_shift_round(uVar10,cal_1a004);
  *piStack_f4 = iVar11;
  iVar7 = (int)(short)(iVar7 + ((uint)(iVar7 >> 0x1f) >> 0x1d) >> 3);
  iVar4 = (int)(short)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8);
  if (iStack_f8 < 0) {
    sVar13 = lookup_2d(&map2d_1a01c,iVar7,iVar4);
  }
  else {
    sVar13 = lookup_2d(&map2d_1a008,iVar7,iVar4);
  }
  *piStack_f0 = (int)sVar13 << 8;
  if (cal_19634 != 0) {
    local_e0 = mul_div_s32(DAT_03ff4eb8,0x100,1);
  }
  iVar7 = lowpass_step((iVar9 - local_e4) - local_e0,&DAT_03ff505c,cal_1963c);
  DAT_03ff504c = local_e0;
  DAT_03ff5050 = local_e4;
  DAT_03ff5048 = iVar7;
  uVar10 = mul_shift_round(iStack_a4,motor_speed_q8,8);
  DAT_03ff5068 = mul_shift_round(uVar10,cal_1a030,0x10);
  iVar4 = iStack_90;
  iVar9 = DAT_03ff5068 - iVar7;
  DAT_03ff5064 = iVar9;
  if (cal_1a1f4 == 2) {
    if (control_method == 0x21) {
      iStack_cc = DAT_03ff5368;
      sStack_c6 = DAT_03ff535c;
      iVar4 = mul_shift(iVar7,(int)DAT_03ff535c,0x18);
      uVar8 = FUN_00068498(torque_actual_copy_q8 + iVar4 * -6,cal_19044,&DAT_03ff4f50,
                               &uStack_d0);
      if (iStack_cc < cal_19040) {
        uVar15 = 0;
      }
      else if (iStack_cc < cal_19040 + 0x10000) {
        uVar15 = mul_shift(cal_19048,iStack_cc - cal_19040,0x10);
      }
      else {
        uVar15 = cal_19048;
      }
      if ((int)uVar15 < (int)(torque_actual_copy_q8 + uVar8)) {
        uVar8 = uVar15 - torque_actual_copy_q8;
        uStack_d0 = 0;
        if ((int)uVar8 < 0) {
          uVar8 = 0;
        }
      }
      else if ((int)(torque_actual_copy_q8 + uVar8) < (int)(~uVar15 + 1)) {
        uVar8 = (~uVar15 + 1) - torque_actual_copy_q8;
        uStack_d0 = 0;
        if (0 < (int)uVar8) {
          uVar8 = 0;
        }
      }
      iVar4 = mul_shift(cal_1903c,(int)sStack_c6,0x18);
      uVar15 = iVar4 * 6;
      if ((int)uVar15 < (int)uVar8) {
        uStack_d0 = 0;
        DAT_03ff4f4c = uVar15;
      }
      else {
        DAT_03ff4f4c = uVar8;
        if ((int)uVar8 < (int)(~uVar15 + 1)) {
          uStack_d0 = 0;
          DAT_03ff4f4c = ~uVar15 + 1;
        }
      }
      DAT_03ff4f54 = uStack_d0;
      DAT_03ff4f50 = DAT_03ff4f4c;
    }
    else {
      DAT_03ff4f50 = 0;
      DAT_03ff4f54 = 0;
      DAT_03ff4f4c = 0;
    }
  }
  else if (control_method == 0x21) {
    if (cal_19034 < motor_speed_q8) {
      iVar7 = mul_shift_round(uStack_8c,uStack_8c,4);
      iVar4 = mul_shift_round(iVar4 - cal_1a054,iVar4 - cal_1a054,4);
      iVar11 = isqrt(iVar4 + iVar7);
      iVar11 = mul_shift_round(iVar11 << 2,cal_19054,0x18);
      iVar4 = mul_shift_round(iVar4 + iVar7,cal_19050,0x28);
      DAT_03ff4f58 = mul_shift_round(iVar11 + iVar4,motor_speed_q8,8);
      iVar4 = (int)(DAT_03ff4f58 + ((uint)(DAT_03ff4f58 >> 0x1f) >> 0x18)) >> 8;
      if (iVar4 == 0) {
        DAT_03ff4f5c = 0;
      }
      else {
        iVar4 = 0x1000000 / iVar4;
        if (DAT_03ff4f25 == '\0') {
          uVar10 = mul_shift_round(iVar4,cal_1905c,cal_1904c);
          DAT_03ff4f5c = mul_shift_round(uVar10,cal_19058,cal_1904d);
        }
        else {
          uVar10 = mul_shift_round(iVar4,cal_19060,cal_1904c);
          DAT_03ff4f5c = mul_shift_round(uVar10,cal_19058,cal_1904d);
        }
      }
    }
    else {
      DAT_03ff4f58 = 0;
      DAT_03ff4f5c = 0;
    }
    uVar10 = DAT_03ff4f5c;
    iStack_a8 = iStack_94;
    DAT_03ff4fc8 = local_98 - cal_1a054;
    DAT_03ff4fcc = iStack_94;
    local_ac = DAT_03ff4fc8;
    iVar4 = atan2_angle_inf(iStack_94);
    sVar13 = (short)iVar4;
    uStack_b8 = 0;
    sStack_b4 = 0;
    sStack_b2 = 0;
    DAT_03ff4fc4 = sVar13;
    piStack_b0 = &local_98;
    if (cal_19034 < motor_speed_q8) {
      iVar7 = FUN_00068498(iVar9,uVar10,&DAT_03ff4f44,&uStack_b8);
      DAT_03ff4f40 = iVar7;
      if (motor_speed_q8 - cal_19034 < 0x10001) {
        iVar9 = mul_shift(motor_speed_q8 - cal_19034,cal_19030,0x10);
        if (iVar4 < 0x2000) {
          sVar3 = atan2_angle_inf(iVar9 + iStack_a8,local_ac);
          uVar8 = (uint)(short)(sVar3 - sVar13);
        }
        else {
          sVar3 = atan2_angle_inf(iStack_a8 - iVar9,local_ac);
          uVar8 = (uint)(short)(sVar13 - sVar3);
        }
      }
      else {
        uVar8 = (uint)cal_1902e;
      }
      if ((int)uVar8 < iVar7) {
        uStack_b8 = 0;
      }
      else if (iVar7 < (int)(~uVar8 + 1)) {
        uVar8 = (uint)(short)(~uVar8 + 1);
        uStack_b8 = 0;
      }
      else {
        uVar8 = (uint)(short)iVar7;
      }
      DAT_03ff4f26 = (short)uVar8;
      sVar13 = sVar13 + DAT_03ff4f26;
      uVar15 = (uint)sVar13;
      if (cal_1a1f4 == 1) {
        uVar17 = uVar15;
        if (iVar4 < 0x2001) {
          if ((int)uVar15 < 0x1001) {
            if ((int)uVar15 < -0x1000) {
              uVar17 = 0x3000;
            }
          }
          else {
            uVar17 = 0x1000;
          }
        }
        else if ((int)uVar15 < 0x3000) {
          uVar17 = 0x3000;
        }
        else if (0x5000 < (int)uVar15) {
          uVar17 = 0x1000;
        }
        DAT_03ff4f2c = (undefined2)uVar17;
        sin_cos(uVar17,&sStack_b4,&sStack_b2);
        if ((int)sStack_b2 == 0) {
          if (sStack_b4 < 1) {
            uVar17 = 0xf0000000;
          }
          else {
            uVar17 = 0x10000000;
          }
        }
        else {
          uVar17 = (uint)((int)sStack_b4 << 0xe) / (uint)(int)sStack_b2;
        }
        iVar7 = mul_shift(uVar17,local_ac,0xe);
        uVar17 = iVar7 - iStack_a8;
        DAT_03ff4f34 = uVar17;
        if (motor_speed_q8 < cal_19038) {
          if (cal_19030 < (int)uVar17) {
            iVar7 = iStack_a8 + cal_19030;
            DAT_03ff4f25 = '\x01';
            DAT_03ff4f38 = cal_19030;
          }
          else if ((int)uVar17 < (int)(~cal_19030 + 1U)) {
            iVar7 = iStack_a8 + ~cal_19030 + 1U;
            DAT_03ff4f25 = '\x01';
            DAT_03ff4f38 = ~cal_19030 + 1U;
          }
          else {
            DAT_03ff4f25 = '\0';
            DAT_03ff4f38 = uVar17;
          }
        }
        else {
          if (motor_speed_q8 - cal_19038 < 0x10001) {
            iVar9 = mul_shift(motor_speed_q8 - cal_19038,cal_19030,0x10);
            DAT_03ff4f3c = cal_19030 - iVar9;
          }
          else {
            DAT_03ff4f3c = 0;
          }
          if ((int)DAT_03ff4f3c < (int)uVar17) {
            iVar7 = iStack_a8 + DAT_03ff4f3c;
            DAT_03ff4f25 = '\x01';
            DAT_03ff4f38 = DAT_03ff4f3c;
          }
          else if ((int)uVar17 < (int)(~DAT_03ff4f3c + 1)) {
            iVar7 = iStack_a8 - DAT_03ff4f3c;
            DAT_03ff4f25 = '\x01';
            DAT_03ff4f38 = ~DAT_03ff4f3c + 1;
          }
          else {
            DAT_03ff4f25 = '\0';
            DAT_03ff4f38 = uVar17;
          }
        }
      }
      else {
        iVar7 = iStack_a8;
        DAT_03ff4f38 = 0;
      }
      if (iVar4 < 0x2000) {
        uVar17 = (uint)DAT_03ff5114;
        if ((int)uVar15 < (int)uVar17) {
          uVar17 = (uint)DAT_03ff5116;
          if ((int)uVar17 < (int)uVar15) {
            DAT_03ff4f24 = '\0';
          }
          else {
            uVar8 = uVar17 - iVar4;
            uStack_b8 = 0;
            DAT_03ff4f24 = '\x01';
            uVar15 = uVar17;
          }
        }
        else {
          uVar8 = uVar17 - iVar4;
          uStack_b8 = 0;
          DAT_03ff4f24 = '\x01';
          uVar15 = uVar17;
        }
      }
      else {
        uVar17 = (uint)DAT_03ff5116;
        if ((int)(uVar17 + 0x4000) < (int)uVar15) {
          uVar17 = (uint)DAT_03ff5114;
          if ((int)uVar15 < (int)(uVar17 + 0x4000)) {
            DAT_03ff4f24 = '\0';
          }
          else {
            uVar8 = (uVar17 - iVar4) + 0x4000;
            uStack_b8 = 0;
            DAT_03ff4f24 = '\x01';
            uVar15 = uVar17;
          }
        }
        else {
          uVar8 = (uVar17 - iVar4) + 0x4000;
          uStack_b8 = 0;
          DAT_03ff4f24 = '\x01';
          uVar15 = uVar17;
        }
      }
      DAT_03ff4f28 = sVar13;
      iVar4 = mul_shift(iVar7,iVar7,4);
      iVar7 = mul_shift(local_ac,local_ac,4);
      iVar4 = isqrt(iVar4 + iVar7);
      DAT_03ff4f30 = iVar4 << 2;
      uVar15 = uVar15 & 0x3fff;
      if (0x7fff < uVar15) {
        uVar15 = (uint)(short)uVar15;
      }
      DAT_03ff4f2a = (short)uVar15;
      DAT_03ff4f44 = uVar8;
    }
    else {
      DAT_03ff4f2a = 0;
      DAT_03ff4f30 = 0;
      DAT_03ff4f44 = 0;
      uVar15 = 0;
    }
    piVar1 = piStack_b0;
    iVar4 = DAT_03ff4f30;
    local_bc = 0;
    local_c0 = 0;
    DAT_03ff4f48 = uStack_b8;
    if (cal_19034 < motor_speed_q8) {
      sin_cos(uVar15,&sStack_c4,&sStack_c2);
      local_bc = mul_shift_round(iVar4,(int)sStack_c2,0xe);
      iVar4 = mul_shift_round(iVar4,(int)sStack_c4,0xe);
      DAT_03ff5014 = (cal_1a054 + local_bc) - *piVar1;
      DAT_03ff5018 = iVar4 - piVar1[1];
      local_c0 = DAT_03ff5018;
      local_bc = DAT_03ff5014;
    }
    else {
      DAT_03ff5014 = 0;
      DAT_03ff5018 = 0;
    }
  }
  else {
    DAT_03ff4f2a = 0;
    DAT_03ff4f44 = 0;
    DAT_03ff4f48 = 0;
    DAT_03ff5014 = 0;
    DAT_03ff5018 = 0;
  }
  if ((control_method == 0x21) || (control_method == 0x24)) {
    if (cal_1a1f5 == 0) {
      FUN_00051e80();
      iVar4 = DAT_03ff50dc;
      DAT_03ff5168 = FUN_00068498(DAT_03ff50d0,cal_1a1f8,&DAT_03ff5168,&uStack_74);
      if (DAT_03ff5168 < iVar4) {
        DAT_03ff5168 = iVar4;
        DAT_03ff516c = 0;
      }
      else if (DAT_03ff5168 < 1) {
        DAT_03ff516c = uStack_74;
      }
      else {
        DAT_03ff5168 = 0;
        DAT_03ff516c = 0;
      }
      FUN_00051de8(DAT_03ff5168,&uStack_38,&uStack_3c);
    }
    else if (cal_1a1f5 == 1) {
      local_68 = 0;
      local_5e = 0;
      iStack_6c = 0;
      iStack_70 = 0;
      if (control_method == 0x21) {
        critical_enter_inf(9);
        local_68 = DAT_03ff5154;
        local_5e = DAT_03ff5152;
        critical_exit_inf();
        iStack_70 = hv_voltage_inverse;
        iStack_6c = hv_voltage_q8;
        DAT_03ff50e0 = mul_shift_round(hv_voltage_q8,cal_1a058,0x18);
        DAT_03ff50f0 = DAT_03ff50e0 - local_68;
        DAT_03ff5100 = local_68;
        if (DAT_03ff50ec == '\0') {
          sin_cos((int)local_5e,&sStack_60,&sStack_62);
          DAT_03ff510c = (int)sStack_60;
          DAT_03ff5110 = 0;
          DAT_03ff5104 = (int)sStack_62;
          DAT_03ff5108 = 0;
          DAT_03ff50ee = local_5e;
          DAT_03ff50ec = '\x01';
        }
        else {
          sin_cos((int)local_5e,&sStack_60,&sStack_62);
          sStack_60 = lowpass_step((int)sStack_60,&DAT_03ff510c,cal_1a06c);
          sStack_62 = lowpass_step((int)sStack_62,&DAT_03ff5104,cal_1a06c);
          DAT_03ff50ee = atan2_angle_inf((int)sStack_60,(int)sStack_62);
        }
      }
      else {
        DAT_03ff50ec = '\0';
      }
      iVar4 = DAT_03ff50fc;
      DAT_03ff5168 = FUN_00068498(DAT_03ff50f0,cal_1a1fc,&DAT_03ff5168,&uStack_5c);
      if (DAT_03ff5168 < iVar4) {
        DAT_03ff5168 = iVar4;
        DAT_03ff516c = 0;
      }
      else if (DAT_03ff5168 < 1) {
        DAT_03ff516c = uStack_5c;
      }
      else {
        DAT_03ff5168 = 0;
        DAT_03ff516c = 0;
      }
      FUN_00051c30(DAT_03ff5168,&uStack_38,&uStack_3c);
    }
    else {
      uStack_33 = DAT_03ff4cb1;
      bStack_34 = DAT_03ff4cc0;
      if ((DAT_03ff4cc0 & 1) == 1) {
        FUN_00051e80();
        iVar4 = DAT_03ff50dc;
        DAT_03ff5168 = FUN_00068498(DAT_03ff50d0,cal_1a1f8,&DAT_03ff5168,&uStack_58)
        ;
        if (DAT_03ff5168 < iVar4) {
          DAT_03ff5168 = iVar4;
          DAT_03ff516c = 0;
        }
        else if (DAT_03ff5168 < 1) {
          DAT_03ff516c = uStack_58;
        }
        else {
          DAT_03ff5168 = 0;
          DAT_03ff516c = 0;
        }
        FUN_00051de8(DAT_03ff5168,&uStack_38,&uStack_3c);
      }
      else {
        local_4c = 0;
        local_42 = 0;
        iStack_50 = 0;
        iStack_54 = 0;
        if (control_method == 0x21) {
          critical_enter_inf(9);
          local_4c = DAT_03ff5154;
          local_42 = DAT_03ff5152;
          critical_exit_inf();
          iStack_54 = hv_voltage_inverse;
          iStack_50 = hv_voltage_q8;
          DAT_03ff50e0 = mul_shift_round(hv_voltage_q8,cal_1a058,0x18);
          DAT_03ff50f0 = DAT_03ff50e0 - local_4c;
          DAT_03ff5100 = local_4c;
          if (DAT_03ff50ec == '\0') {
            sin_cos((int)local_42,&sStack_44,&sStack_46);
            DAT_03ff510c = (int)sStack_44;
            DAT_03ff5110 = 0;
            DAT_03ff5104 = (int)sStack_46;
            DAT_03ff5108 = 0;
            DAT_03ff50ee = local_42;
            DAT_03ff50ec = '\x01';
          }
          else {
            sin_cos((int)local_42,&sStack_44,&sStack_46);
            sStack_44 = lowpass_step((int)sStack_44,&DAT_03ff510c,cal_1a06c);
            sStack_46 = lowpass_step((int)sStack_46,&DAT_03ff5104,cal_1a06c);
            DAT_03ff50ee = atan2_angle_inf((int)sStack_44,(int)sStack_46);
          }
        }
        else {
          DAT_03ff50ec = '\0';
        }
        iVar4 = DAT_03ff50fc;
        DAT_03ff5168 = FUN_00068498(DAT_03ff50f0,cal_1a1fc,&DAT_03ff5168,&uStack_40)
        ;
        if (DAT_03ff5168 < iVar4) {
          DAT_03ff5168 = iVar4;
          DAT_03ff516c = 0;
        }
        else if (DAT_03ff5168 < 1) {
          DAT_03ff516c = uStack_40;
        }
        else {
          DAT_03ff5168 = 0;
          DAT_03ff516c = 0;
        }
        FUN_00051c30(DAT_03ff5168,&uStack_38,&uStack_3c);
      }
    }
  }
  else {
    local_80 = 0;
    local_76 = 0;
    iStack_84 = 0;
    iStack_88 = 0;
    if (control_method == 0x21) {
      critical_enter_inf(9);
      local_80 = DAT_03ff5154;
      local_76 = DAT_03ff5152;
      critical_exit_inf();
      iStack_88 = hv_voltage_inverse;
      iStack_84 = hv_voltage_q8;
      DAT_03ff50e0 = mul_shift_round(hv_voltage_q8,cal_1a058,0x18);
      DAT_03ff50f0 = DAT_03ff50e0 - local_80;
      DAT_03ff5100 = local_80;
      if (DAT_03ff50ec == '\0') {
        sin_cos((int)local_76,&sStack_78,&sStack_7a);
        DAT_03ff510c = (int)sStack_78;
        DAT_03ff5110 = 0;
        DAT_03ff5104 = (int)sStack_7a;
        DAT_03ff5108 = 0;
        DAT_03ff50ee = local_76;
        DAT_03ff50ec = '\x01';
      }
      else {
        sin_cos((int)local_76,&sStack_78,&sStack_7a);
        sStack_78 = lowpass_step((int)sStack_78,&DAT_03ff510c,cal_1a06c);
        sStack_7a = lowpass_step((int)sStack_7a,&DAT_03ff5104,cal_1a06c);
        DAT_03ff50ee = atan2_angle_inf((int)sStack_78,(int)sStack_7a);
      }
    }
    else {
      DAT_03ff50ec = '\0';
    }
    DAT_03ff5168 = 0;
    DAT_03ff516c = 0;
    uStack_38 = 0;
    uStack_3c = 0;
  }
  critical_enter_inf(8);
  DAT_03ff5160 = uStack_38;
  DAT_03ff5164 = uStack_3c;
  critical_exit_inf();
  FUN_0004a300(&uStack_2e,&uStack_30,&uStack_32);
  if (DAT_03ff4c3a == '\x10') {
    DAT_03ff4c44 = uStack_2e;
    DAT_03ff4c4a = uStack_2e;
  }
  else if (DAT_03ff4c3a == ' ') {
    if (DAT_03ff4c44 < uStack_2e) {
      DAT_03ff4c44 = uStack_2e;
    }
    else if (uStack_2e < DAT_03ff4c4a) {
      DAT_03ff4c4a = uStack_2e;
    }
  }
  if (DAT_03ff4c3b == '\x10') {
    DAT_03ff4c46 = uStack_30;
    DAT_03ff4c4c = uStack_30;
  }
  else if (DAT_03ff4c3b == ' ') {
    if (DAT_03ff4c46 < uStack_30) {
      DAT_03ff4c46 = uStack_30;
    }
    else if (uStack_30 < DAT_03ff4c4c) {
      DAT_03ff4c4c = uStack_30;
    }
  }
  if (DAT_03ff4c3c == '\x10') {
    DAT_03ff4c48 = uStack_32;
    DAT_03ff4c4e = uStack_32;
  }
  else if (DAT_03ff4c3c == ' ') {
    if (DAT_03ff4c48 < uStack_32) {
      DAT_03ff4c48 = uStack_32;
    }
    else if (uStack_32 < DAT_03ff4c4e) {
      DAT_03ff4c4e = uStack_32;
    }
  }
  DAT_03ff5404 = DAT_03ff5404 + 1;
  return;
}

/* ---- can_and_limits_task at 0x59460, called by: FUN_00031280 */
/* WARNING: Removing unreachable block (ram,0x0005b098) */
/* WARNING: Removing unreachable block (ram,0x0005b070) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [verified] receives the tunnelled I-CAN frames, runs the torque limits, builds
   0x111/0x141/0x143/0x19C */

void can_and_limits_task(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char cVar5;
  int iVar6;
  uint uVar7;
  byte bVar8;
  short sVar9;
  undefined2 uVar10;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  byte bVar14;
  ushort uVar15;
  undefined4 uVar16;
  byte bVar17;
  int iVar18;
  uint uVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  uint uVar23;
  byte *pbVar24;
  undefined1 *puVar25;
  undefined1 *puVar26;
  char cVar27;
  char cVar28;
  uint uVar29;
  bool bVar30;
  undefined2 uStack_12a;
  short sStack_128;
  undefined2 uStack_126;
  undefined2 uStack_124;
  char cStack_122;
  char cStack_121;
  char cStack_120;
  char cStack_11f;
  char cStack_11e;
  char cStack_11d;
  char cStack_11c;
  char cStack_11b;
  char cStack_11a;
  char cStack_119;
  char cStack_118;
  char cStack_117;
  char cStack_116;
  char cStack_115;
  int iStack_114;
  int iStack_110;
  int iStack_10c;
  int iStack_108;
  int local_104;
  int local_100;
  char local_fc;
  char local_fb;
  undefined2 uStack_fa;
  undefined2 uStack_f8;
  undefined2 uStack_f6;
  undefined4 uStack_f4;
  undefined4 uStack_f0;
  ushort uStack_ec;
  char cStack_e9;
  int iStack_e8;
  int iStack_e4;
  undefined1 *puStack_e0;
  uint uStack_dc;
  int iStack_d8;
  char cStack_d3;
  byte bStack_d2;
  undefined1 local_d1;
  undefined1 local_d0;
  undefined1 local_cf;
  char cStack_ce;
  char cStack_cd;
  int iStack_cc;
  char cStack_c6;
  char cStack_c5;
  undefined2 uStack_c4;
  char local_c2;
  char local_c1;
  undefined4 local_c0;
  undefined1 local_bb;
  byte bStack_b9;
  undefined1 local_b8;
  undefined1 local_b6;
  undefined2 uStack_b4;
  int iStack_b0;
  int iStack_ac;
  short sStack_a8;
  undefined1 uStack_a5;
  int iStack_a4;
  int iStack_a0;
  undefined1 local_99 [9];
  short sStack_90;
  short local_8e;
  undefined2 uStack_8c;
  undefined2 uStack_8a;
  int iStack_88;
  int iStack_84;
  int iStack_80;
  int iStack_7c;
  int iStack_78;
  undefined4 uStack_74;
  int iStack_70;
  byte bStack_6a;
  char cStack_69;
  byte *pbStack_68;
  undefined4 uStack_64;
  int iStack_60;
  byte bStack_5a;
  undefined1 uStack_59;
  undefined1 uStack_58;
  undefined1 uStack_57;
  undefined1 uStack_56;
  undefined1 uStack_55;
  undefined1 uStack_54;
  undefined1 uStack_53;
  undefined1 uStack_52;
  byte local_50 [34];
  byte bStack_2e;
  char cStack_2d;
  
  iVar11 = FUN_0004a36c();
  if (cal_1a314 == 1) {
    iVar20 = DAT_03ff52c4;
  }
  else if (cal_1a314 == 2) {
    iVar20 = DAT_03ff52c0;
  }
  else if (cal_1a314 == 3) {
    iVar20 = DAT_03ff52c8;
  }
  else {
    iVar20 = motor_speed_signed_q8_inf;
  }
  if ((DAT_03ff535a & 0xf) != 1) {
    iVar20 = 0;
  }
  if (iVar11 == 0) {
    DAT_03ff5b6a = cal_1a316;
    if (iVar20 < cal_1a318) {
      DAT_03ff538c = '\x01';
    }
  }
  else if (((DAT_03ff538c != '\0') && (DAT_03ff5b6a == 0)) &&
          (DAT_03ff538c = '\0', iVar20 < cal_1a31c)) {
    FUN_00047ad4();
  }
  iVar11 = FUN_00049290();
  iVar20 = FUN_00049284();
  bVar8 = DAT_03ff4d22;
  cVar27 = DAT_03ff4d20;
  DAT_03ff53f8 = (byte)(iVar11 << 4) | (byte)iVar20;
  if ((iVar11 == 8) || (iVar20 == 8)) {
    uVar29 = (uint)(byte)DAT_03ff4ddc;
    DAT_03ff4d14 = DAT_03ff4d20;
    critical_enter_inf(8);
    DAT_03ff4cdf = 1;
    (&DAT_03ff4cf9)[uVar29] = 1;
    DAT_03ff4e62 = '\0';
    (&DAT_03ff4e7c)[uVar29] = 0;
    if (DAT_03ff4cdd == '\0') {
      if (cal_18e26 == 1) {
        DAT_03ff4c98 = DAT_03ff5364;
      }
      else if (cal_18e26 == 2) {
        DAT_03ff4c98 = DAT_03ff5360;
      }
      else if (cal_18e26 == 3) {
        DAT_03ff4c98 = DAT_03ff5368;
      }
      else {
        DAT_03ff4c98 = DAT_03ff536c;
      }
      DAT_03ff4c88 = DAT_03ff5120;
      DAT_03ff4c90 = DAT_03ff5124;
      DAT_03ff4c8c = DAT_03ff5148;
      DAT_03ff4c94 = DAT_03ff514c;
      if (cal_18e27 == 0) {
        critical_enter_inf(9);
        DAT_03ff4ca4 = DAT_03ff5158;
        DAT_03ff4ca8 = DAT_03ff515c;
        critical_exit_inf();
      }
      else {
        critical_enter_inf(9);
        DAT_03ff4ca4 = DAT_03ff50b4;
        DAT_03ff4ca8 = DAT_03ff50b8;
        critical_exit_inf();
      }
      DAT_03ff4ca0 = torque_actual_q8;
      DAT_03ff4c9c = DAT_03ff5094;
      DAT_03ff4cac = DAT_03ff4b64;
      DAT_03ff4d16 = cVar27;
      DAT_03ff4cdd = '\x01';
    }
    DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
    if (DAT_03ff4d15 == 3) {
      DAT_03ff4d15 = 2;
    }
    critical_exit_inf();
  }
  else if ((iVar11 == 4) || (iVar20 == 4)) {
    DAT_03ff4e98 = 1;
  }
  else {
    DAT_03ff4e98 = 0;
    uVar29 = (uint)(byte)DAT_03ff4ddc;
    if ((DAT_03ff4e62 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4ddc] == '\0') &&
        (&DAT_03ff4cf9)[(byte)DAT_03ff4ddc] == '\0') {
      bVar8 = 1;
      DAT_03ff4e62 = '\x01';
      critical_enter_inf(8);
      iVar11 = 0;
      do {
        if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
          bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
        }
        if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
          bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
        }
        if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
          bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
        }
        iVar11 = iVar11 + 3;
      } while (iVar11 < 0x1b);
      if (bVar8 != 0) {
        (&DAT_03ff4e7c)[uVar29] = bVar8;
      }
      critical_exit_inf();
    }
  }
  cVar5 = DAT_03ff5add;
  cVar28 = DAT_03ff5adc;
  iVar11 = FUN_0004ad88(&DAT_03ff517a);
  bVar8 = DAT_03ff4d66;
  cVar27 = DAT_03ff4d64;
  bVar14 = (byte)DAT_03ff4dfe;
  switch(DAT_03ff5177) {
  case 0:
    if (cVar28 == '\0' && cVar5 == '\0') {
      if (iVar11 == 0) {
        if (DAT_03ff5b50 == 0) {
          DAT_03ff5b4e = cal_1a208;
          DAT_03ff5177 = 4;
        }
      }
      else {
        DAT_03ff5b50 = cal_1a20a;
        DAT_03ff5b52 = cal_1a20c;
        DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
        DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
        DAT_03ff5177 = 1;
      }
    }
    else {
      DAT_03ff5177 = 2;
    }
    break;
  case 1:
  case 0x11:
    if (cVar28 == '\0' && cVar5 == '\0') {
      if (DAT_03ff51aa == '\0') {
        if (iVar11 == 0) {
          if (DAT_03ff5b50 == 0) {
            DAT_03ff5b4e = cal_1a208;
            DAT_03ff5177 = 4;
          }
        }
        else {
          DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
          DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
          DAT_03ff5b50 = cal_1a20a;
          if ((DAT_03ff5b52 == 0) && (DAT_03ff5177 != 0x11)) {
            DAT_03ff5177 = 0x11;
            if ((DAT_03ff4e73 == '\0' && (&DAT_03ff4e7c)[bVar14] == '\0') &&
                (&DAT_03ff4cf9)[bVar14] == '\0') {
              bVar8 = 1;
              DAT_03ff4e73 = '\x01';
              critical_enter_inf(8);
              iVar11 = 0;
              do {
                if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
                  bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
                }
                if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
                  bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
                }
                if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
                  bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
                }
                iVar11 = iVar11 + 3;
              } while (iVar11 < 0x1b);
              if (bVar8 != 0) {
                (&DAT_03ff4e7c)[bVar14] = bVar8;
              }
              critical_exit_inf();
            }
          }
        }
      }
      else {
        DAT_03ff5b4e = cal_1a208;
        DAT_03ff5177 = 4;
      }
    }
    else {
      DAT_03ff5177 = 2;
    }
    break;
  case 2:
    if (iVar11 != 0) {
      DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
      DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
    }
    if (cVar28 == '\0' && cVar5 == '\0') {
      DAT_03ff5b50 = cal_1a20e;
      DAT_03ff5177 = 0;
    }
    break;
  default:
    DAT_03ff5177 = 0;
    break;
  case 4:
    if (cVar28 == '\0' && cVar5 == '\0') {
      if (DAT_03ff51aa == '\0') {
        if (iVar11 == 0) {
          if (DAT_03ff5b4e == 0) {
            DAT_03ff5177 = 8;
            DAT_03ff4d14 = DAT_03ff4d64;
            critical_enter_inf();
            DAT_03ff4cf0 = 1;
            (&DAT_03ff4cf9)[bVar14] = 1;
            DAT_03ff4e73 = '\0';
            (&DAT_03ff4e7c)[bVar14] = 0;
            if (DAT_03ff4cdd == '\0') {
              if (cal_18e26 == 1) {
                DAT_03ff4c98 = DAT_03ff5364;
              }
              else if (cal_18e26 == 2) {
                DAT_03ff4c98 = DAT_03ff5360;
              }
              else if (cal_18e26 == 3) {
                DAT_03ff4c98 = DAT_03ff5368;
              }
              else {
                DAT_03ff4c98 = DAT_03ff536c;
              }
              DAT_03ff4c88 = DAT_03ff5120;
              DAT_03ff4c90 = DAT_03ff5124;
              DAT_03ff4c8c = DAT_03ff5148;
              DAT_03ff4c94 = DAT_03ff514c;
              if (cal_18e27 == 0) {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff5158;
                DAT_03ff4ca8 = DAT_03ff515c;
                critical_exit_inf();
              }
              else {
                critical_enter_inf(9);
                DAT_03ff4ca4 = DAT_03ff50b4;
                DAT_03ff4ca8 = DAT_03ff50b8;
                critical_exit_inf();
              }
              DAT_03ff4ca0 = torque_actual_q8;
              DAT_03ff4c9c = DAT_03ff5094;
              DAT_03ff4cac = DAT_03ff4b64;
              DAT_03ff4d16 = cVar27;
              DAT_03ff4cdd = '\x01';
            }
            DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
            if (DAT_03ff4d15 == 3) {
              DAT_03ff4d15 = 2;
            }
            critical_exit_inf();
          }
        }
        else {
          DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
          DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
          DAT_03ff5b50 = cal_1a20a;
          DAT_03ff5b52 = cal_1a20c;
          DAT_03ff5177 = 1;
        }
      }
      else {
        DAT_03ff5177 = 8;
        DAT_03ff4d14 = DAT_03ff4d64;
        critical_enter_inf();
        DAT_03ff4cf0 = 1;
        (&DAT_03ff4cf9)[bVar14] = 1;
        DAT_03ff4e73 = '\0';
        (&DAT_03ff4e7c)[bVar14] = 0;
        if (DAT_03ff4cdd == '\0') {
          if (cal_18e26 == 1) {
            DAT_03ff4c98 = DAT_03ff5364;
          }
          else if (cal_18e26 == 2) {
            DAT_03ff4c98 = DAT_03ff5360;
          }
          else if (cal_18e26 == 3) {
            DAT_03ff4c98 = DAT_03ff5368;
          }
          else {
            DAT_03ff4c98 = DAT_03ff536c;
          }
          DAT_03ff4c88 = DAT_03ff5120;
          DAT_03ff4c90 = DAT_03ff5124;
          DAT_03ff4c8c = DAT_03ff5148;
          DAT_03ff4c94 = DAT_03ff514c;
          if (cal_18e27 == 0) {
            critical_enter_inf(9);
            DAT_03ff4ca4 = DAT_03ff5158;
            DAT_03ff4ca8 = DAT_03ff515c;
            critical_exit_inf();
          }
          else {
            critical_enter_inf(9);
            DAT_03ff4ca4 = DAT_03ff50b4;
            DAT_03ff4ca8 = DAT_03ff50b8;
            critical_exit_inf();
          }
          DAT_03ff4ca0 = torque_actual_q8;
          DAT_03ff4c9c = DAT_03ff5094;
          DAT_03ff4cac = DAT_03ff4b64;
          DAT_03ff4d16 = cVar27;
          DAT_03ff4cdd = '\x01';
        }
        DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
        if (DAT_03ff4d15 == 3) {
          DAT_03ff4d15 = 2;
        }
        critical_exit_inf();
      }
    }
    else {
      DAT_03ff5177 = 2;
    }
    break;
  case 8:
    break;
  }
  DAT_03ff5179 = DAT_03ff5177 & 0xf;
  bVar8 = FUN_0004f72c(DAT_03ff5177,DAT_03ff5178);
  DAT_03ff5178 = bVar8 & 0xf;
  uStack_12a = 0;
  sStack_128 = 0;
  iVar11 = 1;
  if (cal_18700 == 0) {
    if (DAT_03ff5adc == '\0' && DAT_03ff5add == '\0') {
      iVar20 = FUN_0004a36c();
      get_supply_voltages_inf(&uStack_12a,&sStack_128);
      if (DAT_03ff5397 == '\x01') {
        if (sStack_128 < DAT_03ff53d2) {
          DAT_03ff5397 = '\x02';
          DAT_03ff5b7e = DAT_03ff53aa;
        }
      }
      else if (sStack_128 < DAT_03ff53be) {
        DAT_03ff5b7e = DAT_03ff53aa;
      }
      else if (DAT_03ff5b7e == 0) {
        DAT_03ff5397 = '\x01';
      }
      if ((iVar20 == 0) || (DAT_03ff5397 != '\x01')) {
        DAT_03ff521a = 6;
        DAT_03ff521b = 6;
      }
      else {
        if ((DAT_03ff5212 == '\b') || (DAT_03ff5212 == '\x04')) {
          DAT_03ff521a = 3;
        }
        else {
          DAT_03ff521a = 1;
        }
        if ((DAT_03ff5213 == '\b') || (DAT_03ff5213 == '\x04')) {
          DAT_03ff521b = 3;
        }
        else {
          DAT_03ff521b = 1;
        }
      }
    }
    else {
      DAT_03ff521a = 2;
      DAT_03ff521b = 2;
    }
  }
  else {
    DAT_03ff521a = 4;
    DAT_03ff521b = 4;
  }
  DAT_03ff5170 = can_rx_supervise(0x158,0,0,(int)cal_1a200,0,(int)DAT_03ff5214);
  DAT_03ff5171 = can_rx_supervise(0x191,1,0,(int)cal_1a201,0,(int)DAT_03ff5214);
  DAT_03ff5172 = can_rx_supervise(0x324,6,0,(int)cal_1a202,0,(int)DAT_03ff5214);
  if (DAT_03ff5179 == 8) {
    iVar20 = 1;
  }
  else {
    iVar11 = (int)(char)(DAT_03ff5218 | DAT_03ff51ab);
    iVar20 = (int)DAT_03ff5216;
  }
  rx_115_status = can_rx_supervise(0x115,2,1,(int)cal_1a203,0,iVar11);
  rx_17D_status = can_rx_supervise(0x17d,3,1,(int)cal_1a205,0,iVar11);
  rx_318_status = can_rx_supervise(0x318,4,1,(int)cal_1a206,0,iVar11);
  rx_179_status = can_rx_supervise(0x179,5,1,(int)cal_1a204,0,iVar20);
  cVar5 = DAT_03ff5215;
  cStack_115 = 0;
  cStack_116 = 0;
  iVar11 = FUN_0004c394(0,6);
  iVar20 = FUN_0004c394(1,6);
  iVar12 = FUN_0004c394(6,6);
  bVar14 = DAT_03ff4d82;
  cVar28 = DAT_03ff4d80;
  bVar8 = DAT_03ff4d7e;
  cVar27 = DAT_03ff4d7c;
  cStack_11d = (&DAT_03ff51ec)[iVar11];
  cStack_11e = (&DAT_03ff51ec)[iVar20];
  cStack_11f = (&DAT_03ff51ec)[iVar12];
  cStack_120 = (&DAT_03ff51fa)[iVar11];
  cStack_121 = (&DAT_03ff51fa)[iVar20];
  cStack_122 = (&DAT_03ff51fa)[iVar12];
  if (cVar5 == '\b') {
    DAT_03ff5215 = '\b';
  }
  else if (((cStack_11d == '\x02') || (cStack_11e == '\x02')) || (cStack_11f == '\x02')) {
    DAT_03ff5215 = '\x02';
  }
  else if (((cStack_11d == '\b') || (cStack_11e == '\b')) || (cStack_11f == '\b')) {
    if (((cStack_120 == '\x04') || (cStack_121 == '\x04')) || (cStack_122 == '\x04')) {
      DAT_03ff4e9f = 1;
    }
    else if (((cStack_120 == '\x01') || (cStack_121 == '\x01')) || (cStack_122 == '\x01')) {
      uVar29 = (uint)(byte)DAT_03ff4e0a;
      DAT_03ff4d14 = DAT_03ff4d7c;
      critical_enter_inf(8);
      DAT_03ff4cf6 = 1;
      (&DAT_03ff4cf9)[uVar29] = 1;
      DAT_03ff4e79 = '\0';
      (&DAT_03ff4e7c)[uVar29] = 0;
      if (DAT_03ff4cdd == '\0') {
        uStack_126 = DAT_03ff535c;
        if (cal_18e26 == 1) {
          DAT_03ff4c98 = DAT_03ff5364;
        }
        else if (cal_18e26 == 2) {
          DAT_03ff4c98 = DAT_03ff5360;
        }
        else if (cal_18e26 == 3) {
          DAT_03ff4c98 = DAT_03ff5368;
        }
        else {
          DAT_03ff4c98 = DAT_03ff536c;
        }
        DAT_03ff4c88 = DAT_03ff5120;
        DAT_03ff4c90 = DAT_03ff5124;
        DAT_03ff4c8c = DAT_03ff5148;
        DAT_03ff4c94 = DAT_03ff514c;
        if (cal_18e27 == 0) {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff5158;
          DAT_03ff4ca8 = DAT_03ff515c;
          critical_exit_inf();
        }
        else {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff50b4;
          DAT_03ff4ca8 = DAT_03ff50b8;
          critical_exit_inf();
        }
        DAT_03ff4ca0 = torque_actual_q8;
        DAT_03ff4c9c = DAT_03ff5094;
        DAT_03ff4cac = DAT_03ff4b64;
        DAT_03ff4d16 = cVar27;
        DAT_03ff4cdd = '\x01';
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
      if (DAT_03ff4d15 == 3) {
        DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
    }
    else {
      uVar29 = (uint)(byte)DAT_03ff4e0c;
      DAT_03ff4d14 = DAT_03ff4d80;
      critical_enter_inf(8);
      DAT_03ff4cf7 = 1;
      (&DAT_03ff4cf9)[uVar29] = 1;
      DAT_03ff4e7a = '\0';
      (&DAT_03ff4e7c)[uVar29] = 0;
      if (DAT_03ff4cdd == '\0') {
        uStack_124 = DAT_03ff535c;
        if (cal_18e26 == 1) {
          DAT_03ff4c98 = DAT_03ff5364;
        }
        else if (cal_18e26 == 2) {
          DAT_03ff4c98 = DAT_03ff5360;
        }
        else if (cal_18e26 == 3) {
          DAT_03ff4c98 = DAT_03ff5368;
        }
        else {
          DAT_03ff4c98 = DAT_03ff536c;
        }
        DAT_03ff4c88 = DAT_03ff5120;
        DAT_03ff4c90 = DAT_03ff5124;
        DAT_03ff4c8c = DAT_03ff5148;
        DAT_03ff4c94 = DAT_03ff514c;
        if (cal_18e27 == 0) {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff5158;
          DAT_03ff4ca8 = DAT_03ff515c;
          critical_exit_inf();
        }
        else {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff50b4;
          DAT_03ff4ca8 = DAT_03ff50b8;
          critical_exit_inf();
        }
        DAT_03ff4ca0 = torque_actual_q8;
        DAT_03ff4c9c = DAT_03ff5094;
        DAT_03ff4cac = DAT_03ff4b64;
        DAT_03ff4d16 = cVar28;
        DAT_03ff4cdd = '\x01';
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar14;
      if (DAT_03ff4d15 == 3) {
        DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
    }
    DAT_03ff5214 = '\x01';
    DAT_03ff5215 = '\b';
  }
  else if (((cStack_11d == '\x04') || (cStack_11e == '\x04')) || (cStack_11f == '\x04')) {
    DAT_03ff5215 = '\x04';
  }
  else if (((cStack_11d == '\0') || (cStack_11e == '\0')) || (cStack_11f == '\0')) {
    DAT_03ff5215 = '\0';
  }
  else if (((cStack_11d == '\x11') && (cStack_11e == '\x11')) && (cStack_11f == '\x11')) {
    if (cVar5 != '\x11') {
      uVar29 = (uint)(byte)DAT_03ff4e0a;
      if ((DAT_03ff4e79 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4e0a] == '\0') &&
          (&DAT_03ff4cf9)[(byte)DAT_03ff4e0a] == '\0') {
        bVar8 = 1;
        DAT_03ff4e79 = '\x01';
        critical_enter_inf(8);
        iVar11 = 0;
        do {
          if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
            bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
          }
          if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
            bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
          }
          if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
            bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
          }
          iVar11 = iVar11 + 3;
        } while (iVar11 < 0x1b);
        if (bVar8 != 0) {
          (&DAT_03ff4e7c)[uVar29] = bVar8;
        }
        critical_exit_inf();
      }
      cVar27 = DAT_03ff4d80;
      bVar8 = (byte)DAT_03ff4e0c;
      if ((DAT_03ff4e7a == '\0' && (&DAT_03ff4e7c)[bVar8] == '\0') &&
          (&DAT_03ff4cf9)[bVar8] == '\0') {
        bVar14 = 1;
        DAT_03ff4e7a = '\x01';
        critical_enter_inf(8);
        iVar11 = 0;
        do {
          if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
            bVar14 = bVar14 & (&DAT_03ff4e61)[iVar11];
          }
          if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
            bVar14 = bVar14 & (&DAT_03ff4e62)[iVar11];
          }
          if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
            bVar14 = bVar14 & (&DAT_03ff4e63)[iVar11];
          }
          iVar11 = iVar11 + 3;
        } while (iVar11 < 0x1b);
        if (bVar14 != 0) {
          (&DAT_03ff4e7c)[bVar8] = bVar14;
        }
        critical_exit_inf();
      }
    }
    DAT_03ff5215 = '\x11';
  }
  else {
    DAT_03ff5215 = '\x01';
  }
  cVar28 = DAT_03ff5219;
  iVar11 = FUN_0004c394(2,6);
  iVar20 = FUN_0004c394(3,6);
  iVar12 = FUN_0004c394(4,6);
  cVar27 = DAT_03ff5217;
  cStack_117 = (&DAT_03ff51ec)[iVar11];
  cStack_118 = (&DAT_03ff51ec)[iVar20];
  cStack_119 = (&DAT_03ff51ec)[iVar12];
  cStack_11a = (&DAT_03ff51fa)[iVar11];
  cStack_11b = (&DAT_03ff51fa)[iVar20];
  cStack_11c = (&DAT_03ff51fa)[iVar12];
  if (cVar28 == '\b') {
    DAT_03ff5219 = '\b';
  }
  else if (((cStack_117 == '\x02') || (cStack_118 == '\x02')) || (cStack_119 == '\x02')) {
    DAT_03ff5219 = '\x02';
  }
  else if (((cStack_117 == '\b') || (cStack_118 == '\b')) || (cStack_119 == '\b')) {
    if (((cStack_11a == '\x04') || (cStack_11b == '\x04')) || (cStack_11c == '\x04')) {
      DAT_03ff4ea0 = 1;
    }
    DAT_03ff5218 = 1;
    DAT_03ff5219 = '\b';
  }
  else if (((cStack_117 == '\x04') || (cStack_118 == '\x04')) || (cStack_119 == '\x04')) {
    DAT_03ff5219 = '\x04';
  }
  else if (((cStack_117 == '\0') || (cStack_118 == '\0')) || (cStack_119 == '\0')) {
    DAT_03ff5219 = '\0';
  }
  else if (((cStack_117 == '\x11') && (cStack_118 == '\x11')) && (cStack_119 == '\x11')) {
    DAT_03ff5219 = '\x11';
  }
  else {
    DAT_03ff5219 = '\x01';
  }
  iVar11 = FUN_0004c394(5,6);
  cVar28 = (&DAT_03ff51ec)[iVar11];
  if (cVar27 != '\b') {
    if (cVar28 == '\x02') {
      cVar27 = '\x02';
    }
    else if (cVar28 == '\b') {
      if ((&DAT_03ff51fa)[iVar11] == '\x04') {
        DAT_03ff4ea1 = 1;
      }
      DAT_03ff5216 = '\x01';
      cVar27 = '\b';
    }
    else if (cVar28 == '\x04') {
      cVar27 = '\x04';
    }
    else if (cVar28 == '\0') {
      cVar27 = '\0';
    }
    else if (cVar28 == '\x11') {
      cVar27 = '\x11';
    }
    else {
      cVar27 = '\x01';
    }
  }
  if (DAT_03ff479f == '\0') {
    if (DAT_03ff5b54 == 0) {
      DAT_03ff5210 = '\0';
    }
  }
  else {
    DAT_03ff5b54 = cal_1a272;
    DAT_03ff5210 = '\x01';
  }
  if (DAT_03ff49ce == '\0') {
    if (DAT_03ff5b56 == 0) {
      DAT_03ff5211 = '\0';
    }
  }
  else {
    DAT_03ff5b56 = cal_1a272;
    DAT_03ff5211 = '\x01';
  }
  cStack_116 = DAT_03ff5211;
  cStack_115 = DAT_03ff5210;
  DAT_03ff5217 = cVar27;
  FUN_0004f7bc(&DAT_03ff5212,(DAT_03ff5215 == '\x11') * '\x10' + '\x01',
                   (int)DAT_03ff5210,0,0x17);
  if ((DAT_03ff5219 == '\x11') && (DAT_03ff5217 == '\x11')) {
    uVar16 = 0x11;
  }
  else {
    uVar16 = 1;
  }
  FUN_0004f7bc(&DAT_03ff5213,uVar16,(int)cStack_116,1,0xff);
  iStack_108 = DAT_03ff5370;
  bVar8 = DAT_03ff535a & 0xf;
  iStack_10c = DAT_03ff5368;
  iVar11 = mul_shift(DAT_03ff5368,cal_19614,0x18);
  cVar27 = '\x01';
  if (bVar8 != 1) {
    cVar27 = '\x02';
  }
  bVar8 = DAT_03ff5297 & 0xf;
  if ((bVar8 == 1) && (DAT_03ff53d9 != '\0')) {
    bVar8 = 2;
  }
  iStack_114 = hv_voltage_inverse;
  iStack_110 = hv_voltage_q8;
  iStack_110 = mul_shift(hv_voltage_q8,0xb504f3,0x18);
  cVar28 = '\x01';
  if (bVar8 != 1) {
    cVar28 = '\x02';
  }
  critical_enter_inf(10);
  DAT_03ff50ac = iStack_110;
  DAT_03ff50a8 = cVar28;
  DAT_03ff50a9 = cVar27;
  DAT_03ff50b0 = iVar11;
  critical_exit_inf();
  critical_enter_inf(10);
  local_fc = DAT_03ff50a9;
  local_104 = DAT_03ff50b0;
  local_fb = DAT_03ff50a8;
  local_100 = DAT_03ff50ac;
  critical_exit_inf();
  bVar8 = DAT_03ff4d6a;
  cVar27 = DAT_03ff4d68;
  if ((local_fb == '\x01') && (local_fc == '\x01')) {
    local_100 = local_100 - local_104;
    DAT_03ff5309 = (local_100 < cal_1a2f0) + '\x01';
  }
  else {
    DAT_03ff5309 = '\x02';
  }
  cStack_e9 = DAT_03ff5384;
  bVar30 = DAT_03ff5384 != DAT_03ff52dd;
  DAT_03ff52dd = DAT_03ff5384;
  if (DAT_03ff52df == '\x01') {
    if (bVar30) {
      DAT_03ff52df = '\0';
    }
  }
  else if (DAT_03ff52df != '\b') {
    if ((DAT_03ff52df == '\x10') || (DAT_03ff52df == ' ')) {
      if (bVar30) {
        DAT_03ff52f0 = DAT_03ff52e2;
        DAT_03ff52f4 = 0;
        DAT_03ff52f8 = 0;
        DAT_03ff52df = '\0';
      }
      else if (DAT_03ff5b64 == 0) {
        DAT_03ff52f0 = DAT_03ff52e2;
        DAT_03ff52f4 = 0;
        DAT_03ff52f8 = 0;
        if (DAT_03ff5384 == '\x01') {
          uVar29 = (uint)DAT_03ff4e00;
          DAT_03ff4d14 = DAT_03ff4d68;
          critical_enter_inf(8);
          DAT_03ff4cf1 = 1;
          (&DAT_03ff4cf9)[uVar29] = 1;
          DAT_03ff4e74 = '\0';
          (&DAT_03ff4e7c)[uVar29] = 0;
          if (DAT_03ff4cdd == '\0') {
            uStack_f8 = DAT_03ff535c;
            if (cal_18e26 == 1) {
              DAT_03ff4c98 = DAT_03ff5364;
            }
            else if (cal_18e26 == 2) {
              DAT_03ff4c98 = DAT_03ff5360;
            }
            else if (cal_18e26 == 3) {
              DAT_03ff4c98 = DAT_03ff5368;
            }
            else {
              DAT_03ff4c98 = DAT_03ff536c;
            }
            DAT_03ff4c88 = DAT_03ff5120;
            DAT_03ff4c90 = DAT_03ff5124;
            DAT_03ff4c8c = DAT_03ff5148;
            DAT_03ff4c94 = DAT_03ff514c;
            if (cal_18e27 == 0) {
              critical_enter_inf(9);
              DAT_03ff4ca4 = DAT_03ff5158;
              DAT_03ff4ca8 = DAT_03ff515c;
              critical_exit_inf();
            }
            else {
              critical_enter_inf(9);
              DAT_03ff4ca4 = DAT_03ff50b4;
              DAT_03ff4ca8 = DAT_03ff50b8;
              critical_exit_inf();
            }
            DAT_03ff4ca0 = torque_actual_q8;
            DAT_03ff4c9c = DAT_03ff5094;
            DAT_03ff4cac = DAT_03ff4b64;
            DAT_03ff4d16 = cVar27;
            DAT_03ff4cdd = '\x01';
          }
          DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
          if (DAT_03ff4d15 == 3) {
            DAT_03ff4d15 = 2;
          }
          critical_exit_inf();
          DAT_03ff52df = '\b';
        }
        else {
          DAT_03ff52df = 'Q';
        }
      }
      else {
        uVar29 = FUN_00051130(1);
        if ((uVar29 & 1) == 1) {
          DAT_03ff52f4 = cal_1a2c0;
          DAT_03ff52f8 = cal_1a2c4;
          DAT_03ff52dc = cal_1a2ad;
          DAT_03ff5b62 = cal_1a2b2;
          DAT_03ff52df = '1';
        }
        else if (DAT_03ff52df == '\x10') {
          DAT_03ff52d0 = cal_1a2af;
          DAT_03ff52d2 = 0x10;
          DAT_03ff52df = ' ';
        }
        else if (DAT_03ff52d3 == '\x01') {
          uStack_f0 = DAT_03ff52d4;
          uStack_f4 = DAT_03ff52d8;
          sVar9 = atan2_angle_inf(DAT_03ff52d8,DAT_03ff52d4);
          bVar8 = DAT_03ff4d6a;
          cVar27 = DAT_03ff4d68;
          uStack_ec = sVar9 - 0x1000;
          iVar11 = (int)(short)uStack_ec;
          if (DAT_03ff52de == '\x10') {
            if (iVar11 < 0) {
              if (iVar11 < (int)(~(int)DAT_03ff52e4 + 1U)) {
                if (iVar11 < (int)(~(int)cal_1a2b6 + 1U)) {
                  iVar11 = (int)(short)(~cal_1a2b6 + 1);
                }
                bVar30 = false;
              }
              else {
                bVar30 = true;
              }
            }
            else if (DAT_03ff52e4 < iVar11) {
              if (cal_1a2b6 < iVar11) {
                iVar11 = (int)cal_1a2b6;
              }
              bVar30 = false;
            }
            else {
              bVar30 = true;
            }
            uStack_ec = (ushort)iVar11;
            if (bVar30) {
              DAT_03ff52e0 = 0;
              if (0x2000 < iVar11) {
                iVar11 = (int)(short)(uStack_ec + 0xc000);
              }
              DAT_03ff52e8 = (ushort)iVar11;
              DAT_03ff5b62 = 0;
              DAT_03ff52de = ' ';
              uStack_ec = DAT_03ff52e8;
            }
            else {
              DAT_03ff52f0 = DAT_03ff52f0 + uStack_ec & 0x3fff;
              DAT_03ff5b62 = cal_1a2b0;
            }
            DAT_03ff52df = '1';
          }
          else if (DAT_03ff52de == ' ') {
            if (iVar11 < 0) {
              if (iVar11 < (int)(~(int)DAT_03ff52e4 + 1U)) {
                if (iVar11 < (int)(~(int)cal_1a2b6 + 1U)) {
                  iVar11 = (int)(short)(~cal_1a2b6 + 1);
                }
                bVar30 = false;
              }
              else {
                bVar30 = true;
              }
            }
            else if (DAT_03ff52e4 < iVar11) {
              if (cal_1a2b6 < iVar11) {
                iVar11 = (int)cal_1a2b6;
              }
              bVar30 = false;
            }
            else {
              bVar30 = true;
            }
            uStack_ec = (ushort)iVar11;
            if (bVar30) {
              if (0x2000 < iVar11) {
                iVar11 = (int)(short)(uStack_ec + 0xc000);
              }
              DAT_03ff52e0 = DAT_03ff52e0 + 1;
              if (DAT_03ff52e0 < 3) {
                uStack_ec = (ushort)iVar11;
                (&DAT_03ff52e8)[DAT_03ff52e0] = uStack_ec;
                DAT_03ff5b62 = 0;
                DAT_03ff52df = '1';
              }
              else {
                iVar11 = (int)DAT_03ff52ec +
                         (int)DAT_03ff52ea + (short)DAT_03ff52e8 + iVar11;
                uVar19 = (int)(short)(iVar11 + ((uint)(iVar11 >> 0x1f) >> 0x1e) >> 2) +
                         (int)(short)DAT_03ff52f0 & 0x3fff;
                uVar29 = (int)(short)(iVar11 + ((uint)(iVar11 >> 0x1f) >> 0x1e) >> 2) +
                         (int)(short)DAT_03ff52f0 & 0x3fff;
                DAT_03ff52e6 = (undefined2)uVar29;
                uStack_ec = (ushort)uVar19;
                if (((int)uVar29 < 0x4000 - cal_1a2be) && ((int)cal_1a2be < (int)uVar19)) {
                  uVar29 = (uint)DAT_03ff4e00;
                  DAT_03ff4d14 = DAT_03ff4d68;
                  critical_enter_inf(8);
                  DAT_03ff4cf1 = 1;
                  (&DAT_03ff4cf9)[uVar29] = 1;
                  DAT_03ff4e74 = '\0';
                  (&DAT_03ff4e7c)[uVar29] = 0;
                  if (DAT_03ff4cdd == '\0') {
                    uStack_f6 = DAT_03ff535c;
                    if (cal_18e26 == 1) {
                      DAT_03ff4c98 = DAT_03ff5364;
                    }
                    else if (cal_18e26 == 2) {
                      DAT_03ff4c98 = DAT_03ff5360;
                    }
                    else if (cal_18e26 == 3) {
                      DAT_03ff4c98 = DAT_03ff5368;
                    }
                    else {
                      DAT_03ff4c98 = DAT_03ff536c;
                    }
                    DAT_03ff4c88 = DAT_03ff5120;
                    DAT_03ff4c90 = DAT_03ff5124;
                    DAT_03ff4c8c = DAT_03ff5148;
                    DAT_03ff4c94 = DAT_03ff514c;
                    if (cal_18e27 == 0) {
                      critical_enter_inf(9);
                      DAT_03ff4ca4 = DAT_03ff5158;
                      DAT_03ff4ca8 = DAT_03ff515c;
                      critical_exit_inf();
                    }
                    else {
                      critical_enter_inf(9);
                      DAT_03ff4ca4 = DAT_03ff50b4;
                      DAT_03ff4ca8 = DAT_03ff50b8;
                      critical_exit_inf();
                    }
                    DAT_03ff4ca0 = torque_actual_q8;
                    DAT_03ff4c9c = DAT_03ff5094;
                    DAT_03ff4cac = DAT_03ff4b64;
                    DAT_03ff4d16 = cVar27;
                    DAT_03ff4cdd = '\x01';
                  }
                  DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
                  if (DAT_03ff4d15 == 3) {
                    DAT_03ff4d15 = 2;
                  }
                  critical_exit_inf();
                  DAT_03ff52df = '\b';
                }
                else {
                  DAT_03ff52f0 = uStack_ec;
                  if (cStack_e9 == '\x01') {
                    DAT_03ff4cb2 = 1;
                    DAT_03ff9076 = '\x01';
                    DAT_03ff4cc1 = '\x01';
                    DAT_03ff4cb0 = 1;
                    DAT_03ff4cc6 = uStack_ec;
                    DAT_03ff4cc8 = uStack_ec;
                    DAT_03ff9000 = DAT_03ff4cb0;
                    DAT_03ff9001 = DAT_03ff4cb2;
                    DAT_03ff9002 = DAT_03ff4cc1;
                    DAT_03ff9004 = uStack_ec;
                    DAT_03ff9006 = uStack_ec;
                    FUN_00049ef0();
                    cVar27 = DAT_03ff4d68;
                    bVar8 = (byte)_DAT_03ff4e00;
                    if ((DAT_03ff4e74 == '\0' && (&DAT_03ff4e7c)[bVar8] == '\0') &&
                        (&DAT_03ff4cf9)[bVar8] == '\0') {
                      bVar14 = 1;
                      DAT_03ff4e74 = '\x01';
                      critical_enter_inf(8);
                      iVar11 = 0;
                      do {
                        if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
                          bVar14 = bVar14 & (&DAT_03ff4e61)[iVar11];
                        }
                        if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
                          bVar14 = bVar14 & (&DAT_03ff4e62)[iVar11];
                        }
                        if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
                          bVar14 = bVar14 & (&DAT_03ff4e63)[iVar11];
                        }
                        iVar11 = iVar11 + 3;
                      } while (iVar11 < 0x1b);
                      if (bVar14 != 0) {
                        (&DAT_03ff4e7c)[bVar8] = bVar14;
                      }
                      critical_exit_inf();
                    }
                    DAT_03ff52df = '\x01';
                  }
                  else {
                    uVar29 = (int)(short)DAT_03ff52e2 - uVar19 & 0x3fff;
                    if (((int)uVar29 < 0x4000 - cal_1a2bc) && ((int)cal_1a2bc < (int)uVar29)) {
                      if (cStack_e9 == '\0') {
                        DAT_03ff4cc1 = '\x04';
                        DAT_03ff4cb2 = 0;
                        uVar19 = 0;
                        DAT_03ff4cb0 = 0;
                        uVar29 = 0;
                      }
                      else {
                        DAT_03ff4cb2 = 1;
                        DAT_03ff9076 = '\x01';
                        if (cStack_e9 == '\x01') {
                          DAT_03ff4cc1 = '\x01';
                          DAT_03ff4cb0 = 1;
                          uVar29 = uVar19;
                        }
                        else {
                          DAT_03ff4cc1 = '\x02';
                          uVar29 = (uint)(short)DAT_03ff4cc6;
                        }
                      }
                      DAT_03ff4cc8 = (ushort)uVar19;
                      DAT_03ff4cc6 = (ushort)uVar29;
                      DAT_03ff9000 = DAT_03ff4cb0;
                      DAT_03ff9001 = DAT_03ff4cb2;
                      DAT_03ff9002 = DAT_03ff4cc1;
                      DAT_03ff9004 = DAT_03ff4cc6;
                      DAT_03ff9006 = DAT_03ff4cc8;
                      FUN_00049ef0();
                    }
                    else {
                      DAT_03ff52f0 = DAT_03ff52e2;
                      if (cStack_e9 == '\0') {
                        DAT_03ff4cc8 = 0;
                        DAT_03ff4cc6 = 0;
                        DAT_03ff4cc1 = '\x04';
                        DAT_03ff4cb0 = 0;
                        DAT_03ff4cb2 = 0;
                      }
                      else {
                        DAT_03ff9076 = '\x01';
                        DAT_03ff4cc8 = DAT_03ff52e2;
                        DAT_03ff4cb2 = 1;
                        if (cStack_e9 == '\x01') {
                          DAT_03ff4cc6 = DAT_03ff52e2;
                          DAT_03ff4cc1 = '\x01';
                          DAT_03ff4cb0 = 1;
                        }
                        else {
                          DAT_03ff4cc1 = '\x02';
                        }
                      }
                    }
                    cVar27 = DAT_03ff4d68;
                    bVar8 = (byte)_DAT_03ff4e00;
                    if ((DAT_03ff4e74 == '\0' && (&DAT_03ff4e7c)[bVar8] == '\0') &&
                        (&DAT_03ff4cf9)[bVar8] == '\0') {
                      bVar14 = 1;
                      DAT_03ff4e74 = '\x01';
                      critical_enter_inf(8);
                      iVar11 = 0;
                      do {
                        if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
                          bVar14 = bVar14 & (&DAT_03ff4e61)[iVar11];
                        }
                        if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
                          bVar14 = bVar14 & (&DAT_03ff4e62)[iVar11];
                        }
                        if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
                          bVar14 = bVar14 & (&DAT_03ff4e63)[iVar11];
                        }
                        iVar11 = iVar11 + 3;
                      } while (iVar11 < 0x1b);
                      if (bVar14 != 0) {
                        (&DAT_03ff4e7c)[bVar8] = bVar14;
                      }
                      critical_exit_inf();
                    }
                    DAT_03ff52df = '\x01';
                  }
                }
              }
            }
            else {
              DAT_03ff52f0 = DAT_03ff52f0 + uStack_ec & 0x3fff;
              DAT_03ff5b62 = cal_1a2b0;
              DAT_03ff52de = '\x10';
              DAT_03ff52df = '1';
            }
          }
          else {
            DAT_03ff52f0 = DAT_03ff52f0 + uStack_ec & 0x3fff;
            DAT_03ff5b62 = cal_1a2b2;
            DAT_03ff52f4 = cal_1a2c0;
            DAT_03ff52f8 = cal_1a2c4;
            DAT_03ff52dc = cal_1a2ad;
            DAT_03ff52de = '\x10';
            DAT_03ff52df = '1';
          }
        }
      }
    }
    else if (DAT_03ff52df == '1') {
      if (bVar30) {
        DAT_03ff52f0 = DAT_03ff52e2;
        DAT_03ff52f4 = 0;
        DAT_03ff52f8 = 0;
        DAT_03ff52df = '\0';
      }
      else if (DAT_03ff5b64 == 0) {
        DAT_03ff52f0 = DAT_03ff52e2;
        DAT_03ff52f4 = 0;
        DAT_03ff52f8 = 0;
        if (DAT_03ff5384 == '\x01') {
          uVar29 = (uint)DAT_03ff4e00;
          DAT_03ff4d14 = DAT_03ff4d68;
          critical_enter_inf(8);
          DAT_03ff4cf1 = 1;
          (&DAT_03ff4cf9)[uVar29] = 1;
          DAT_03ff4e74 = '\0';
          (&DAT_03ff4e7c)[uVar29] = 0;
          if (DAT_03ff4cdd == '\0') {
            uStack_fa = DAT_03ff535c;
            if (cal_18e26 == 1) {
              DAT_03ff4c98 = DAT_03ff5364;
            }
            else if (cal_18e26 == 2) {
              DAT_03ff4c98 = DAT_03ff5360;
            }
            else if (cal_18e26 == 3) {
              DAT_03ff4c98 = DAT_03ff5368;
            }
            else {
              DAT_03ff4c98 = DAT_03ff536c;
            }
            DAT_03ff4c88 = DAT_03ff5120;
            DAT_03ff4c90 = DAT_03ff5124;
            DAT_03ff4c8c = DAT_03ff5148;
            DAT_03ff4c94 = DAT_03ff514c;
            if (cal_18e27 == 0) {
              critical_enter_inf(9);
              DAT_03ff4ca4 = DAT_03ff5158;
              DAT_03ff4ca8 = DAT_03ff515c;
              critical_exit_inf();
            }
            else {
              critical_enter_inf(9);
              DAT_03ff4ca4 = DAT_03ff50b4;
              DAT_03ff4ca8 = DAT_03ff50b8;
              critical_exit_inf();
            }
            DAT_03ff4ca0 = torque_actual_q8;
            DAT_03ff4c9c = DAT_03ff5094;
            DAT_03ff4cac = DAT_03ff4b64;
            DAT_03ff4d16 = cVar27;
            DAT_03ff4cdd = '\x01';
          }
          DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
          if (DAT_03ff4d15 == 3) {
            DAT_03ff4d15 = 2;
          }
          critical_exit_inf();
          DAT_03ff52df = '\b';
        }
        else {
          DAT_03ff52df = 'Q';
        }
      }
      else {
        uVar29 = FUN_00051130(1);
        if ((uVar29 & 1) == 1) {
          DAT_03ff52f4 = cal_1a2c0;
          DAT_03ff52f8 = cal_1a2c4;
          DAT_03ff52dc = cal_1a2ad;
          DAT_03ff5b62 = cal_1a2b2;
        }
        else if (DAT_03ff52dc == 0) {
          DAT_03ff52f4 = 0;
          DAT_03ff52f8 = 0;
          if (DAT_03ff5b62 == 0) {
            DAT_03ff52df = '\x10';
          }
        }
        else {
          DAT_03ff52dc = DAT_03ff52dc + -1;
          if (cal_1a2ae != 0) {
            DAT_03ff52f4 = ~DAT_03ff52f4 + 1;
            DAT_03ff52f8 = ~DAT_03ff52f8 + 1;
          }
        }
      }
    }
    else if (DAT_03ff52df == 'Q') {
      DAT_03ff52df = '\0';
    }
    else if (DAT_03ff5384 == '\0') {
      DAT_03ff52f4 = 0;
      DAT_03ff52f8 = 0;
    }
    else {
      DAT_03ff52e2 = DAT_03ff52f0;
      DAT_03ff52f0 = 0;
      DAT_03ff52f4 = cal_1a2c0;
      DAT_03ff52f8 = cal_1a2c4;
      DAT_03ff52dc = cal_1a2ad;
      DAT_03ff5b62 = cal_1a2b2;
      FUN_00051130(0);
      DAT_03ff5b64 = cal_1a2b4;
      DAT_03ff52de = '\0';
      if (cStack_e9 == '\x01') {
        DAT_03ff52e4 = cal_1a2ba;
        DAT_03ff4cc8 = 0;
        DAT_03ff4cc6 = 0;
        DAT_03ff4cc1 = '\x04';
        DAT_03ff4cb0 = 0;
        DAT_03ff4cb2 = 0;
        DAT_03ff9006 = 0;
        DAT_03ff9004 = 0;
        DAT_03ff9002 = '\x04';
        DAT_03ff9000 = 0;
        DAT_03ff9001 = 0;
        FUN_00049ef0();
      }
      else {
        DAT_03ff52e4 = cal_1a2b8;
      }
      DAT_03ff52df = '1';
    }
  }
  if ((DAT_03ff9076 == '\0') || (DAT_03ff4cc1 == '\x04')) {
    if (DAT_03ff5309 == '\x01') {
      DAT_03ff4cb1 = '\x01';
      DAT_03ff4cc0 = 2;
    }
    else {
      DAT_03ff4cc0 = 2;
      DAT_03ff4cb1 = '\0';
    }
  }
  else {
    DAT_03ff4cc0 = 1;
    DAT_03ff4cb1 = '\0';
  }
  if (DAT_03ff52df == '\x01') {
    cVar27 = '\x01';
  }
  else if (DAT_03ff52df == '\b') {
    cVar27 = '\0';
  }
  else if (((DAT_03ff52df == '\x10') || (DAT_03ff52df == ' ')) || (DAT_03ff52df == '1'))
  {
    cVar27 = '\x02';
  }
  else if (DAT_03ff52df == 'Q') {
    cVar27 = '\x03';
  }
  else {
    cVar27 = (DAT_03ff52dd == '\0') * '\x02' + '\x02';
  }
  if (cVar27 == '\x02') {
    DAT_03ff4cc0 = DAT_03ff4cc0 | 0x14;
  }
  if (cVar27 == '\0') {
    DAT_03ff4cc0 = DAT_03ff4cc0 | 8;
  }
  iStack_e8 = 0;
  iStack_e4 = 0;
  bStack_2e = DAT_03ff4cc0;
  cStack_2d = DAT_03ff4cb1;
  critical_enter_inf(9);
  uVar4 = DAT_03ff515c;
  uVar3 = DAT_03ff5158;
  uVar2 = DAT_03ff514c;
  uVar13 = DAT_03ff5148;
  uVar1 = DAT_03ff5124;
  uVar16 = DAT_03ff5120;
  critical_exit_inf();
  if (cal_19618 == 1) {
    iStack_e4 = DAT_03ff5364;
  }
  else if (cal_19618 == 2) {
    iStack_e4 = DAT_03ff5360;
  }
  else if (cal_19618 == 3) {
    iStack_e4 = DAT_03ff5368;
  }
  else {
    iStack_e4 = DAT_03ff536c;
  }
  if (DAT_03ff5370 < 0x10000000) {
    iStack_e8 = DAT_03ff5370;
    if (DAT_03ff5370 < -0xfffffff) {
      iStack_e8 = -0xfffffff;
    }
  }
  else {
    iStack_e8 = 0xfffffff;
  }
  iVar11 = iStack_e8 * 6;
  iVar20 = mul_shift(uVar3,uVar13,8);
  iVar12 = mul_shift(uVar4,uVar2,8);
  DAT_03ff4ff0 = iVar20 + iVar12;
  uVar13 = mul_shift(DAT_03ff4ff0,iVar11,0x18);
  DAT_03ff5000 = lowpass_step(uVar13,&DAT_03ff500c,cal_1961c);
  iVar20 = mul_shift(uVar3,uVar16,8);
  iVar12 = mul_shift(uVar4,uVar1,8);
  DAT_03ff4fec = iVar20 + iVar12;
  uVar16 = mul_shift(DAT_03ff4fec,iVar11,0x18);
  DAT_03ff4ff4 = lowpass_step(uVar16,&DAT_03ff5004,cal_1961c);
  DAT_03ff4ffc = DAT_03ff5000 - DAT_03ff4ff4;
  if ((int)DAT_03ff4ffc < 0) {
    DAT_03ff4ff8 = ~DAT_03ff4ffc + 1;
  }
  else {
    DAT_03ff4ff8 = DAT_03ff4ffc;
  }
  local_c1 = 0;
  local_c2 = 0;
  local_cf = 0;
  local_d0 = 0;
  local_d1 = 0;
  bStack_d2 = 0;
  cStack_ce = 0;
  cStack_d3 = '\0';
  if (torque_actual_copy_q8 < 0) {
    if (torque_actual_copy_q8 < -0x7fffffff) {
      uVar29 = 0x80000000;
    }
    else {
      uVar29 = ~torque_actual_copy_q8 + 1;
    }
  }
  else {
    uVar29 = torque_actual_copy_q8;
  }
  uStack_dc = torque_actual_copy_q8;
  bVar8 = DAT_03ff535a & 0xf;
  if (cal_18d35 == 1) {
    iStack_d8 = DAT_03ff52c4;
  }
  else if (cal_18d35 == 2) {
    iStack_d8 = DAT_03ff52c0;
  }
  else if (cal_18d35 == 3) {
    iStack_d8 = DAT_03ff52c8;
  }
  else {
    iStack_d8 = motor_speed_signed_q8_inf;
  }
  puStack_e0 = &local_d1;
  critical_enter_inf(5);
  local_cf = DAT_03ff4c66;
  local_d0 = DAT_03ff4c67;
  *puStack_e0 = DAT_03ff4c68;
  cVar27 = DAT_03ff4c64;
  critical_exit_inf();
  bVar14 = DAT_03ff4d6e;
  cVar28 = DAT_03ff4d6c;
  cStack_ce = DAT_03ff4cb1;
  bStack_d2 = DAT_03ff4cc0;
  if ((bVar8 == 1) && (cVar27 == '\x01')) {
    if (((((int)(uStack_dc ^ DAT_03ff49d0) < 0) ||
         ((cStack_d3 != '\0' || (iStack_d8 < cal_18d44)))) || (cal_18d3c < iStack_d8)) ||
       (uVar29 < (uint)cal_18d4c)) {
      local_c1 = 'Q';
    }
    else if (cal_18d37 == 1) {
      if ((DAT_03ff4cc0 & 1) == 0) {
        local_c1 = 'Q';
      }
      else {
        local_c1 = 'A';
      }
    }
    else {
      local_c1 = 'A';
    }
    DAT_03ff49d0 = uStack_dc;
    if ((((cStack_d3 == '\0') && (cal_18d40 <= iStack_d8)) && (iStack_d8 <= cal_18d38)) &&
       ((uint)cal_18d48 <= uVar29)) {
      if (cal_18d36 == 1) {
        if ((DAT_03ff4cc0 & 1) == 0) {
          local_c2 = 'Q';
        }
        else {
          local_c2 = 'A';
        }
      }
      else {
        local_c2 = 'A';
      }
    }
    else {
      local_c2 = 'Q';
    }
  }
  else {
    local_c1 = '\x02';
    local_c2 = '\x02';
  }
  cStack_cd = DAT_03ff4b5c;
  if (DAT_03ff4b5c == '1') {
    if (local_c1 == 'A') {
      if (DAT_03ff5b3e == 0) {
        cStack_cd = 'A';
      }
    }
    else {
      cStack_cd = 'Q';
    }
  }
  else if (DAT_03ff4b5c == 'Q') {
    if (local_c1 == 'A') {
      DAT_03ff5b3e = cal_18d58;
      cStack_cd = '1';
    }
  }
  else if (local_c1 != 'A') {
    cStack_cd = 'Q';
  }
  DAT_03ff4b5c = cStack_cd;
  iVar6 = 1;
  iVar11 = DAT_03ff4a1c;
  iVar20 = DAT_03ff4a9c;
  iVar12 = DAT_03ff4b1c;
  iVar18 = DAT_03ff4adc;
  iVar21 = DAT_03ff49dc;
  iVar22 = DAT_03ff4a5c;
  if (1 < cal_18d52) {
    do {
      iVar21 = iVar21 + (&DAT_03ff49dc)[iVar6];
      iVar11 = iVar11 + (&DAT_03ff4a1c)[iVar6];
      iVar22 = iVar22 + (&DAT_03ff4a5c)[iVar6];
      iVar20 = iVar20 + (&DAT_03ff4a9c)[iVar6];
      iVar18 = iVar18 + (&DAT_03ff4adc)[iVar6];
      iVar12 = iVar12 + (&DAT_03ff4b1c)[iVar6];
      iVar6 = iVar6 + 1;
    } while (iVar6 < cal_18d52);
  }
  uVar29 = iVar21 - iVar11;
  uVar23 = iVar22 - iVar20;
  uVar19 = iVar18 - iVar12;
  if ((int)uVar29 < 0) {
    uVar29 = ~uVar29 + 1;
  }
  if ((int)uVar23 < 0) {
    uVar23 = ~uVar23 + 1;
  }
  if ((int)uVar19 < 0) {
    uVar19 = ~uVar19 + 1;
  }
  uVar7 = uVar19;
  if ((int)uVar23 < (int)uVar29) {
    if ((int)uVar29 < (int)uVar19) {
      uVar29 = uVar23;
    }
    else {
      uVar7 = uVar29;
      if ((int)uVar23 < (int)uVar19) {
        uVar29 = uVar23;
      }
      else {
        uVar29 = uVar19;
      }
    }
  }
  else if ((int)uVar23 < (int)uVar19) {
  }
  else {
    uVar7 = uVar23;
    if ((int)uVar19 < (int)uVar29) {
      uVar29 = uVar19;
    }
  }
  iVar11 = (int)(uVar7 + ((uint)((int)uVar7 >> 0x1f) >> 0x18)) >> 8;
  if (iVar11 == 0) {
    iVar11 = 1;
  }
  DAT_03ff4b64 = (int)((uVar29 & 0xffffff00) << 8) / iVar11;
  cStack_c6 = DAT_03ff4b5d;
  switch(DAT_03ff4b5d) {
  case '\0':
    DAT_03ff4b5e = 'Q';
    cStack_c6 = '\x01';
    break;
  case '\x01':
  case '\x11':
    if (local_c1 == '\x02') {
      cStack_c6 = '\x02';
    }
    else if (DAT_03ff4b68 <= (int)uVar7 && cStack_cd == 'A') {
      if (cal_18d60 < DAT_03ff4b64) {
        if (DAT_03ff4b5e == 'A') {
          if (DAT_03ff4b5d == '\x01') {
            if (DAT_03ff4b60 == 0) {
              DAT_03ff4b75 = DAT_03ff4b75 | 1;
              cStack_c6 = '\x11';
            }
            else {
              DAT_03ff4b60 = DAT_03ff4b60 + -1;
            }
          }
        }
        else {
          DAT_03ff4b60 = cal_18d56;
          DAT_03ff4b5e = 'A';
        }
      }
      else {
        DAT_03ff4b60 = cal_18d54;
        cStack_c6 = '\x04';
      }
    }
    else {
      DAT_03ff4b5e = 'Q';
      cStack_c6 = '\x01';
    }
    break;
  case '\x02':
    if (local_c1 != '\x02') {
      cStack_c6 = '\0';
    }
    break;
  default:
    cStack_c6 = '\0';
    break;
  case '\x04':
    if (local_c1 == '\x02') {
      cStack_c6 = '\x02';
    }
    else if (DAT_03ff4b68 <= (int)uVar7 && cStack_cd == 'A') {
      if (cal_18d60 < DAT_03ff4b64) {
        DAT_03ff4b60 = cal_18d56;
        DAT_03ff4b5e = 'A';
        cStack_c6 = '\x01';
      }
      else if (DAT_03ff4b60 == 0) {
        cStack_c6 = '\b';
      }
      else {
        DAT_03ff4b60 = DAT_03ff4b60 + -1;
      }
    }
    else {
      DAT_03ff4b5e = 'Q';
      cStack_c6 = '\x01';
    }
    break;
  case '\b':
    break;
  }
  DAT_03ff4b5d = cStack_c6;
  DAT_03ff4b70 = DAT_03ff4ff8;
  cStack_c5 = DAT_03ff4b6c;
  switch(DAT_03ff4b6c) {
  case '\0':
    DAT_03ff4b6d = 'Q';
    cStack_c5 = '\x01';
    break;
  case '\x01':
  case '\x11':
    if (local_c2 == '\x02') {
      cStack_c5 = '\x02';
    }
    else if (local_c2 == 'A') {
      if ((int)DAT_03ff4ff8 < cal_18d68) {
        if (DAT_03ff4b6d == 'A') {
          if ((DAT_03ff4b6c == '\x01') && (DAT_03ff5b40 == 0)) {
            DAT_03ff4b75 = DAT_03ff4b75 | 2;
            cStack_c5 = '\x11';
          }
        }
        else {
          DAT_03ff5b40 = cal_18d66;
          DAT_03ff4b6d = 'A';
        }
      }
      else {
        DAT_03ff5b40 = cal_18d64;
        cStack_c5 = '\x04';
      }
    }
    else {
      DAT_03ff4b6d = 'Q';
      cStack_c5 = '\x01';
    }
    break;
  case '\x02':
    if (local_c2 != '\x02') {
      cStack_c5 = '\0';
    }
    break;
  default:
    cStack_c5 = '\0';
    break;
  case '\x04':
    if (local_c2 == '\x02') {
      cStack_c5 = '\x02';
    }
    else if (local_c2 == 'A') {
      if ((int)DAT_03ff4ff8 < cal_18d68) {
        DAT_03ff5b40 = cal_18d66;
        DAT_03ff4b6d = 'A';
        cStack_c5 = '\x01';
      }
      else if (DAT_03ff5b40 == 0) {
        cStack_c5 = '\b';
      }
    }
    else {
      DAT_03ff4b6d = 'Q';
      cStack_c5 = '\x01';
    }
    break;
  case '\b':
    break;
  }
  DAT_03ff4b6c = cStack_c5;
  iStack_cc = DAT_03ff4b64;
  if ((cStack_c6 == '\b') || (cStack_c5 == '\b')) {
    if (DAT_03ff4b74 != '\b') {
      uVar29 = (uint)(byte)DAT_03ff4e02;
      DAT_03ff4d14 = DAT_03ff4d6c;
      critical_enter_inf(8);
      DAT_03ff4cf2 = 1;
      (&DAT_03ff4cf9)[uVar29] = 1;
      DAT_03ff4e75 = '\0';
      (&DAT_03ff4e7c)[uVar29] = 0;
      if (DAT_03ff4cdd == '\0') {
        uStack_c4 = DAT_03ff535c;
        if (cal_18e26 == 1) {
          DAT_03ff4c98 = DAT_03ff5364;
        }
        else if (cal_18e26 == 2) {
          DAT_03ff4c98 = DAT_03ff5360;
        }
        else if (cal_18e26 == 3) {
          DAT_03ff4c98 = DAT_03ff5368;
        }
        else {
          DAT_03ff4c98 = DAT_03ff536c;
        }
        DAT_03ff4c88 = DAT_03ff5120;
        DAT_03ff4c90 = DAT_03ff5124;
        DAT_03ff4c8c = DAT_03ff5148;
        DAT_03ff4c94 = DAT_03ff514c;
        if (cal_18e27 == 0) {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff5158;
          DAT_03ff4ca8 = DAT_03ff515c;
          critical_exit_inf();
        }
        else {
          critical_enter_inf(9);
          DAT_03ff4ca4 = DAT_03ff50b4;
          DAT_03ff4ca8 = DAT_03ff50b8;
          critical_exit_inf();
        }
        DAT_03ff4ca0 = torque_actual_q8;
        DAT_03ff4c9c = DAT_03ff5094;
        DAT_03ff4cac = DAT_03ff4b64;
        DAT_03ff4d16 = cVar28;
        DAT_03ff4cdd = '\x01';
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar14;
      if (DAT_03ff4d15 == 3) {
        DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
      DAT_03ff4b74 = '\b';
    }
  }
  else if ((cStack_c6 == '\x04') || (cStack_c5 == '\x04')) {
    DAT_03ff4b74 = '\x04';
  }
  else if ((cStack_c6 == '\x02') || (cStack_c5 == '\x02')) {
    DAT_03ff4b74 = '\x02';
  }
  else if (DAT_03ff4b75 == 3) {
    if (DAT_03ff4b74 != '\x11') {
      uVar29 = (uint)(byte)DAT_03ff4e02;
      if ((DAT_03ff4e75 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4e02] == '\0') &&
          (&DAT_03ff4cf9)[(byte)DAT_03ff4e02] == '\0') {
        bVar8 = 1;
        DAT_03ff4e75 = '\x01';
        critical_enter_inf(8);
        iVar11 = 0;
        do {
          if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar28) {
            bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
          }
          if (cVar28 == (&DAT_03ff4d20)[iVar11 * 4]) {
            bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
          }
          if (cVar28 == (&DAT_03ff4d24)[iVar11 * 4]) {
            bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
          }
          iVar11 = iVar11 + 3;
        } while (iVar11 < 0x1b);
        if (bVar8 != 0) {
          (&DAT_03ff4e7c)[uVar29] = bVar8;
        }
        critical_exit_inf();
      }
      DAT_03ff4b74 = '\x11';
    }
  }
  else if ((cStack_c6 == '\x01') && (cStack_c5 == '\x01')) {
    DAT_03ff4b74 = '\x01';
  }
  else {
    DAT_03ff4b74 = '\0';
  }
  bVar8 = DAT_03ff535a & 0xf;
  uStack_b4 = DAT_03ff535c;
  if (cal_18d73 == 1) {
    iStack_ac = DAT_03ff5364;
  }
  else if (cal_18d73 == 2) {
    iStack_ac = DAT_03ff5360;
  }
  else if (cal_18d73 == 3) {
    iStack_ac = DAT_03ff5368;
  }
  else {
    iStack_ac = DAT_03ff536c;
  }
  if ((bVar8 == 1) && (iStack_ac <= cal_18d78)) {
    uStack_a5 = 0;
    iStack_b0 = torque_actual_copy_q8;
    if (torque_actual_copy_q8 < cal_18d7c) {
      bVar30 = false;
    }
    else if (DAT_03ff4cbd == '\x01') {
      bStack_b9 = rx_115_mode_used;
      local_c0 = mul_shift((int)rx_115_torque_request,cal_cNm_to_q8_a,0x18);
      local_bb = DAT_03ff5225;
      local_b8 = DAT_03ff521f;
      local_b6 = DAT_03ff521e;
      if ((rx_115_status != 1) || (bVar30 = true, bStack_b9 != 0x21)) {
        bVar30 = false;
      }
      bVar8 = DAT_03ff535a & 0xf;
    }
    else {
      bVar30 = false;
    }
  }
  else {
    bVar30 = false;
  }
  if (DAT_03ff4baa == '\x01') {
    if (bVar30) {
      sStack_a8 = DAT_03ff52fc;
      uVar15 = DAT_03ff52fc - DAT_03ff4bac;
      if ((short)uVar15 < 0) {
        if ((short)uVar15 < -0x1fff) {
          uVar15 = uVar15 + 0x4000;
        }
        else {
          uVar15 = ~uVar15 + 1;
        }
      }
      else if (0x2000 < (short)uVar15) {
        uVar15 = 0x4000 - uVar15;
      }
      if (cal_18d76 < (short)uVar15) {
        DAT_03ff5b8c = 0;
        DAT_03ff4bac = DAT_03ff52fc;
      }
      else if (cal_18d74 <= DAT_03ff5b8c) {
        DAT_03ff4ba9 = '\x01';
        DAT_03ff4e9e = 1;
        DAT_03ff4baa = '\x04';
      }
    }
    else {
      DAT_03ff4baa = '\x02';
    }
  }
  else if (DAT_03ff4baa == '\x04') {
    if (!bVar30) {
      DAT_03ff4ba9 = '\0';
      DAT_03ff4e9e = 0;
      DAT_03ff4baa = '\x02';
    }
  }
  else if (bVar30) {
    DAT_03ff4bac = DAT_03ff52fc;
    DAT_03ff5b8c = 0;
    DAT_03ff4baa = '\x01';
  }
  local_99[0] = (undefined1)DAT_03ff53ec;
  local_99[1] = (undefined1)(DAT_03ff53ec >> 8);
  local_99[2] = DAT_03ff53dd != '\0';
  local_99[3] = DAT_03ff53de != '\0';
  local_99[4] = DAT_03ff53d9 != '\0';
  local_99[5] = hv_sense_status_bit0 != 0;
  local_99[6] = hv_sense_status_bit1 != 0;
  local_99[7] = DAT_03ff53db != '\0';
  local_99[8] = DAT_03ff4ba9 != '\0';
  bVar14 = DAT_03ff5297 & 0xf;
  if (cal_18d70 == 1) {
    iVar11 = DAT_03ff52c4;
  }
  else if (cal_18d70 == 2) {
    iVar11 = DAT_03ff52c0;
  }
  else if (cal_18d70 == 3) {
    iVar11 = DAT_03ff52c8;
  }
  else {
    iVar11 = motor_speed_signed_q8_inf;
  }
  bVar17 = bVar14;
  if ((bVar14 == 1) && (DAT_03ff53d9 != '\0')) {
    bVar17 = 2;
  }
  iStack_a4 = hv_voltage_q8;
  iStack_a0 = hv_voltage_inverse;
  iVar20 = (uint)cal_18d72 * hv_voltage_q8;
  critical_enter_inf(4);
  iVar12 = 0;
  DAT_03ff4b85 = bVar14;
  do {
    puVar25 = &DAT_03ff4b8d + iVar12;
    puVar26 = local_99 + iVar12;
    iVar12 = iVar12 + 1;
    *puVar25 = *puVar26;
  } while (iVar12 < 9);
  DAT_03ff4b87 = bVar8;
  DAT_03ff4b88 = bVar17;
  motor_rpm = (short)(iVar11 + ((uint)(iVar11 >> 0x1f) >> 0x18) >> 8);
  hv_voltage_005v = (short)(iVar20 + ((uint)(iVar20 >> 0x1f) >> 0x18) >> 8);
  critical_exit_inf();
  FUN_0004db9c();
  motor_torque_limits_from_maps(&local_8e,&sStack_90,&uStack_8a,&uStack_8c);
  iVar11 = mul_shift((int)local_8e,cal_cNm_to_q8_b,0x18);
  if (iVar11 < 0) {
    iVar11 = 0;
  }
  iVar20 = mul_shift((int)sStack_90,cal_cNm_to_q8_b,0x18);
  if (0 < iVar20) {
    iVar20 = 0;
  }
  critical_enter_inf(8);
  DAT_03ff4b78 = uStack_8a;
  DAT_03ff4b7a = uStack_8c;
  torque_limit_max_q8 = iVar11;
  torque_limit_min_q8 = iVar20;
  critical_exit_inf();
  FUN_00066214();
  DAT_03ff4b76 = DAT_03ff47e0;
  bVar8 = DAT_03ff5297 & 0xf;
  if ((bVar8 == 1) && (DAT_03ff53d9 != '\0')) {
    bVar8 = 2;
  }
  iStack_84 = hv_voltage_inverse;
  if (DAT_03ff4cbe == '\0') {
    bVar14 = 0;
  }
  else if (DAT_03ff4cbe == '\b') {
    bVar14 = 0x20;
  }
  else if (DAT_03ff4cbe == '\x18') {
    bVar14 = 0x21;
  }
  else if (DAT_03ff4cbd == '\x14') {
    bVar14 = 0x10;
  }
  else if (DAT_03ff4cbd == '\x10') {
    bVar14 = 0x48;
  }
  else {
    bVar14 = (DAT_03ff4cb4 == '\x01') * '\x04' + 4;
    if ((DAT_03ff4cc0 & 1) != 0) {
      bVar14 = bVar14 | 0x80;
    }
  }
  tx_111_motor_rpm = (ushort)(DAT_03ff52c8 + ((uint)(DAT_03ff52c8 >> 0x1f) >> 0x18) >> 8);
  DAT_03ff524a = (DAT_03ff535a & 0xf) != 1;
  iStack_88 = DAT_03ff52c8;
  tx_111_hv_voltage =
       (short)(hv_voltage_q8 * 0x14 + ((uint)(hv_voltage_q8 * 0x14 >> 0x1f) >> 0x18) >> 8);
  iStack_80 = hv_voltage_q8;
  DAT_03ff4cbf = bVar14;
  DAT_03ff524b = FUN_0004f72c(bVar8,DAT_03ff524b);
  cStack_69 = DAT_03ff4cb1;
  bStack_6a = DAT_03ff4cc0;
  iStack_70 = torque_actual_q8;
  uStack_74 = DAT_03ff5094;
  iStack_78 = torque_max_final_q8;
  iStack_7c = torque_min_final_q8;
  DAT_03ff5253 = DAT_03ff4cc0;
  DAT_03ff5252 = DAT_03ff4cb1;
  tx_141_torque_actual =
       (short)(torque_actual_q8 * 100 + ((uint)(torque_actual_q8 * 100 >> 0x1f) >> 0x18) >> 8);
  tx_141_torque_max =
       (short)(torque_max_final_q8 * 100 + ((uint)(torque_max_final_q8 * 100 >> 0x1f) >> 0x18) >> 8)
  ;
  tx_141_torque_min =
       (short)(torque_min_final_q8 * 100 + ((uint)(torque_min_final_q8 * 100 >> 0x1f) >> 0x18) >> 8)
  ;
  iStack_60 = DAT_03ff5040;
  uStack_64 = DAT_03ff5048;
  pbStack_68 = &bStack_5a;
  bStack_5a = (byte)DAT_03ff53ec;
  uStack_59 = (undefined1)(((int)(short)DAT_03ff53ec & 0xff00U) >> 8);
  DAT_03ff525b = DAT_03ff53dd != '\0';
  uStack_57 = DAT_03ff53de != '\0';
  uStack_56 = DAT_03ff53d9 != '\0';
  uStack_55 = hv_sense_status_bit0 != 0;
  uStack_54 = hv_sense_status_bit1 != 0;
  uStack_53 = DAT_03ff53db != '\0';
  DAT_03ff525c = DAT_03ff4ba9 != '\0';
  DAT_03ff525e =
       (short)(DAT_03ff5040 * 0x14 + ((uint)(DAT_03ff5040 * 0x14 >> 0x1f) >> 0x18) >> 8);
  DAT_03ff5260 =
       ((short)((int)(short)DAT_03ff53ec & 0xff00U) + (DAT_03ff53ec & 0xff)) * 10;
  if ((((bool)uStack_55) || ((bool)uStack_54)) || ((bool)uStack_53)) {
    DAT_03ff525a = '\x01';
  }
  else {
    DAT_03ff525a = '\0';
  }
  iVar11 = 0;
  do {
    local_50[iVar11] = 0;
    local_50[iVar11 + 1] = 0;
    iVar11 = iVar11 + 2;
  } while (iVar11 < 8);
  DAT_03ff4baf = DAT_03ff4baf + 1 & 3;
  DAT_03ff524c = bVar14;
  uStack_58 = DAT_03ff525b;
  uStack_52 = DAT_03ff525c;
  local_50[0] = split_u16(tx_111_motor_rpm & 0x7fff,local_50 + 1);
  if (DAT_03ff524a != '\0') {
    local_50[0] = local_50[0] | 0x80;
  }
  local_50[2] = split_u16(tx_111_hv_voltage * 5,local_50 + 3);
  local_50[4] = DAT_03ff524b;
  local_50[5] = DAT_03ff524c;
  if (DAT_03ff54bc != '\0') {
    local_50[6] = local_50[6] | 0x80;
  }
  if (DAT_03ff5ade != '\0') {
    local_50[6] = local_50[6] | 0x40;
  }
  iVar11 = 0;
  iVar20 = 0;
  local_50[6] = local_50[6] | (DAT_03ff4baf & 3) << 4;
  do {
    bVar8 = local_50[iVar20];
    iVar11 = iVar11 + (uint)(bVar8 >> 4) + (bVar8 & 0xf);
    iVar20 = iVar20 + 1;
  } while (iVar20 < 7);
  local_50[6] = local_50[6] | 0x10U - (char)((iVar11 + 0xb) % 0x10) & 0xf;
  can_tx_tunnel(0x111,7,local_50);
  pbVar24 = local_50 + 8;
  iVar11 = 0;
  do {
    pbVar24[iVar11] = 0;
    local_50[iVar11 + 9] = 0;
    iVar11 = iVar11 + 2;
  } while (iVar11 < 8);
  DAT_03ff4bb0 = DAT_03ff4bb0 + 1 & 3;
  uVar29 = (int)tx_141_torque_max - ((int)tx_141_torque_max >> 0x1f);
  local_50[8] = (char)(uVar29 >> 9);
  local_50[9] = (char)(uVar29 >> 1);
  uVar29 = (uint)((int)tx_141_torque_min - ((int)tx_141_torque_min >> 0x1f)) >> 1;
  local_50[10] = (char)(uVar29 >> 8);
  local_50[0xb] = (char)uVar29;
  uVar29 = (int)tx_141_torque_actual - ((int)tx_141_torque_actual >> 0x1f);
  local_50[0xc] = (char)(uVar29 >> 9);
  local_50[0xd] = (char)(uVar29 >> 1);
  if (DAT_03ff5252 != '\0') {
    local_50[0xe] = local_50[0xe] | 0x20;
  }
  iVar11 = 0;
  local_50[0xe] = local_50[0xe] | DAT_03ff5253 & 0x1f;
  iVar20 = 0;
  local_50[0xf] = local_50[0xf] | DAT_03ff4bb0 << 4;
  do {
    iVar11 = iVar11 + (uint)(pbVar24[iVar20] >> 4) + (pbVar24[iVar20] & 0xf);
    iVar20 = iVar20 + 1;
  } while (iVar20 < 8);
  local_50[0xf] = local_50[0xf] | 0x10U - (char)((iVar11 + 0xe) % 0x10) & 0xf;
  can_tx_tunnel(0x141,8,pbVar24);
  pbVar24 = local_50 + 0x10;
  iVar11 = 0;
  do {
    pbVar24[iVar11] = 0;
    local_50[iVar11 + 0x11] = 0;
    iVar11 = iVar11 + 2;
  } while (iVar11 < 8);
  DAT_03ff4bb1 = DAT_03ff4bb1 + 1 & 3;
  local_50[0x10] = split_u16(DAT_03ff5260,local_50 + 0x11);
  uVar10 = sat_s16(DAT_03ff525e * 5);
  local_50[0x12] = split_u16(uVar10,local_50 + 0x13);
  local_50[0x14] =
       split_u16((uint)((int)tx_141_torque_actual - ((int)tx_141_torque_actual >> 0x1f)) >> 1 &
                 0xffff,local_50 + 0x15);
  local_50[0x16] =
       FUN_00067e08((int)DAT_03ff525b,(int)DAT_03ff525a,(int)DAT_03ff525c,0,0,0,0,0)
  ;
  iVar11 = 0;
  iVar20 = 0;
  local_50[0x17] = local_50[0x17] | (DAT_03ff4bb1 & 3) << 4;
  do {
    iVar11 = iVar11 + (uint)(pbVar24[iVar20] >> 4) + (pbVar24[iVar20] & 0xf);
    iVar20 = iVar20 + 1;
  } while (iVar20 < 8);
  local_50[0x17] = local_50[0x17] | 0x10U - (char)((iVar11 + 0x1e) % 0x10) & 0xf;
  can_tx_tunnel(0x19c,8,pbVar24);
  DAT_03ff528a =
       FUN_00067e08(0,0,0,0,0,(int)DAT_03ff49cd,(int)DAT_03ff49cc,(int)DAT_03ff4bb2)
  ;
  DAT_03ff528b = 0;
  iVar11 = 0x2a;
  do {
    becm_tunnel_tx_payload[iVar11] = 0;
    iVar20 = iVar11 + 2;
    bVar30 = iVar11 == 0x2d;
    becm_tunnel_tx_payload[iVar11 + 1] = 0;
    iVar11 = iVar20;
  } while (iVar20 < 0x2f || bVar30);
  FUN_0004ad94(becm_tunnel_tx_payload);
  iVar11 = 0;
  do {
    (local_50 + 0x18)[iVar11] = 0;
    local_50[iVar11 + 0x19] = 0;
    iVar11 = iVar11 + 2;
  } while (iVar11 < 8);
  DAT_03ff4bae = DAT_03ff4bae + 1 & 3;
  local_50[0x18] = DAT_03ff4d1a;
  local_50[0x19] = DAT_03ff4d17;
  local_50[0x1a] = DAT_03ff5411;
  if (DAT_03ff4c87 != '\0') {
    local_50[0x1b] = local_50[0x1b] | 0x80;
  }
  if (DAT_03ff48e8 != '\0') {
    local_50[0x1b] = local_50[0x1b] | 0x40;
  }
  local_50[0x1b] = local_50[0x1b] | DAT_03ff4bae << 4;
  local_50[0x1b] =
       local_50[0x1b] |
       0x10U - (char)(((DAT_03ff4d1a & 0xf) + (uint)(DAT_03ff4d1a >> 4) +
                       (uint)(DAT_03ff4d17 >> 4) + (DAT_03ff4d17 & 0xf) +
                       (uint)(DAT_03ff5411 >> 4) + (DAT_03ff5411 & 0xf) +
                       (uint)(local_50[0x1b] >> 4) + (local_50[0x1b] & 0xf) + 0x10) % 0x10) & 0xf;
  can_tx_tunnel(0x143,4,local_50 + 0x18);
  FUN_0004c9a0();
  DAT_03ff5402 = DAT_03ff5402 + 1;
  return;
}

/* ---- tunnel_tx_offset at 0x607a8, called by: FUN_0004f4c0, can_tx_tunnel */
/* [verified] 0x111=0, 0x141=8, 0x19C=16, 0x143=24 */

undefined4 tunnel_tx_offset(short param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0x111) {
    uVar1 = 0;
  }
  else if (param_1 == 0x141) {
    uVar1 = 8;
  }
  else if (param_1 == 0x143) {
    uVar1 = 0x18;
  }
  else if (param_1 == 0x19c) {
    uVar1 = 0x10;
  }
  else {
    uVar1 = 0x20;
  }
  return uVar1;
}

/* ---- tunnel_tx_route at 0x607e8, called by: can_tx_tunnel */
/* [verified] 2 = send through the BECM tunnel */

undefined4 tunnel_tx_route(short param_1)

{
  undefined4 uVar1;
  
  if ((((param_1 == 0x111) || (param_1 == 0x141)) || (param_1 == 0x19c)) || (param_1 == 0x143)) {
    uVar1 = 2;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* ---- get_motor_rpm at 0x60bac, called by: FUN_0004ea2c, motor_thermal_limits, motor_torque_limits_from_maps */
/* [verified] (value rpm, status): status 1 = valid */

void get_motor_rpm(short *param_1,undefined1 *param_2)

{
  *param_1 = motor_rpm;
  *param_2 = DAT_03ff4b87;
  return;
}

/* ---- get_hv_voltage at 0x60c90, called by: FUN_0004eb70, motor_thermal_limits, motor_torque_limits_from_maps */
/* [verified] (value 0.05 V, status): status 1 = valid */

void get_hv_voltage(short *param_1,undefined1 *param_2)

{
  *param_1 = hv_voltage_005v;
  *param_2 = DAT_03ff4b88;
  return;
}

/* ---- get_hv_side_temperature at 0x60ca4, called by: FUN_0004ebe4, motor_thermal_limits */
/* [verified] (value 0.1 C, status): status 1 = valid */

void get_hv_side_temperature(ushort *param_1,undefined1 *param_2)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_03ff4b8e,DAT_03ff4b8d);
  if (uVar1 < 0x8000) {
    *param_1 = uVar1;
  }
  else {
    *param_1 = uVar1;
  }
  *param_2 = DAT_03ff4b85;
  return;
}

/* ---- mul_div_s32 at 0x67fc2, called by: FUN_0004c350, lowpass_q16, motor_control_task, motor_thermal_limits */
/* [verified] a * b / c, 64 bit intermediate, saturated */

uint mul_div_s32(uint param_1,uint param_2,uint param_3)

{
  bool bVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  bool bVar9;
  
  if ((param_1 == 0) || (param_2 == 0)) {
    return 0;
  }
  bVar1 = 0x7fffffff < param_1;
  if (bVar1) {
    param_1 = (param_1 ^ 0xffffffff) + 1;
  }
  if (0x7fffffff < param_2) {
    param_2 = (param_2 ^ 0xffffffff) + 1;
    bVar1 = !bVar1;
  }
  if (0x7fffffff < param_3) {
    param_3 = (param_3 ^ 0xffffffff) + 1;
    bVar1 = (bool)(bVar1 ^ 1);
  }
  if (param_3 == 0) {
    lVar2 = (ulonglong)param_2 * (ulonglong)param_1;
  }
  else {
    lVar2 = (ulonglong)param_2 * (ulonglong)param_1;
    uVar4 = (uint)lVar2;
    uVar5 = (uint)((ulonglong)lVar2 >> 0x20);
    if (param_3 != 1) {
      if (uVar5 != 0) {
        if (uVar5 / param_3 == 0) {
          uVar3 = 0;
          uVar5 = uVar5 % param_3;
          uVar7 = 0x20;
          do {
            uVar6 = uVar4 & 0x80000000;
            uVar4 = uVar4 << 1;
            uVar6 = uVar5 << 1 | (uint)(uVar6 != 0);
            if ((uVar5 & 0x80000000) == 0) {
              bVar9 = param_3 < uVar6;
              bVar8 = param_3 == uVar6;
              if (param_3 <= uVar6) {
                uVar6 = uVar6 - param_3;
                bVar9 = true;
                bVar8 = false;
              }
            }
            else {
              bVar9 = uVar6 < param_3;
              bVar8 = uVar6 == param_3;
              uVar6 = uVar6 - param_3;
            }
            uVar3 = uVar3 << 1 | (uint)(bVar9 || bVar8);
            bVar8 = 1 < uVar7;
            uVar5 = uVar6;
            uVar7 = uVar7 - 1;
          } while (bVar8);
          if (uVar3 < 0x7fffffff) {
            if (bVar1) {
              uVar3 = (uVar3 ^ 0xffffffff) + 1;
            }
            return uVar3;
          }
        }
        goto LAB_00068068;
      }
      uVar4 = uVar4 / param_3;
      goto LAB_0006807e;
    }
  }
  uVar4 = (uint)lVar2;
  if ((int)((ulonglong)lVar2 >> 0x20) != 0) {
LAB_00068068:
    uVar4 = 0x7fffffff;
    if (bVar1) {
      uVar4 = 0x80000000;
    }
    return uVar4;
  }
LAB_0006807e:
  if (bVar1) {
    uVar4 = (uVar4 ^ 0xffffffff) + 1;
  }
  return uVar4;
}

/* ---- interpolate_q16 at 0x684c0, called by: FUN_0005dc9c, motor_control_task */
/* [verified] a + (b - a) * frac / 65536: called as (frac, a, b) */

int interpolate_q16(int param_1,int param_2,int param_3)

{
  longlong lVar1;
  
  lVar1 = (longlong)(param_3 - param_2) * (longlong)param_1;
  return ((int)((ulonglong)lVar1 >> 0x20) << 0x10 | (uint)lVar1 >> 0x10) + param_2;
}

/* ---- isqrt at 0x684d0, called by: FUN_00051e80, motor_control_task */
/* [verified] integer square root */

uint isqrt(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  
  uVar1 = 0;
  if (((param_1 != 0) && (uVar1 = 1, 2 < param_1)) && (uVar1 = 2, param_1 != 3)) {
    uVar2 = 1;
    uVar1 = param_1;
    do {
      uVar1 = uVar1 >> 1;
      uVar2 = uVar2 << 2;
      if (uVar2 == 0) break;
    } while (uVar2 < param_1);
    iVar4 = 0x14;
    uVar3 = uVar1 << 1;
    do {
      bVar5 = iVar4 == 1;
      iVar4 = iVar4 + -1;
      if (bVar5) {
        return uVar2;
      }
      uVar2 = param_1 % uVar3 << 1;
      uVar1 = param_1 / uVar3 + (uint)(uVar3 <= uVar2) + uVar3;
      uVar1 = (uVar1 >> 1) + (uint)((uVar1 & 1) != 0);
      bVar5 = uVar1 < uVar3;
      uVar3 = uVar1;
    } while (bVar5);
  }
  return uVar1;
}

/* ---- lowpass_step at 0x68574, called by: FUN_0004cbb8, FUN_0005d244, FUN_0005dc9c, FUN_0005f274, can_and_limits_task, motor_control_task */
/* [verified] (target, state[2], k): first order lag */

undefined8 lowpass_step(int param_1,int *param_2,int param_3)

{
  uint uVar1;
  longlong lVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  iVar3 = __saturate(param_1 - *param_2);
  lVar2 = (longlong)iVar3 * (longlong)(param_3 << 8);
  uVar1 = (uint)lVar2;
  uVar5 = param_2[1] + uVar1;
  iVar3 = __saturate(*param_2 + (uint)CARRY4(uVar1,param_2[1]));
  iVar3 = __saturate(iVar3 + (int)((ulonglong)lVar2 >> 0x20));
  param_2[1] = uVar5;
  *param_2 = iVar3;
  uVar4 = __saturate(iVar3 + (uint)((uVar5 & 0x80000000) != 0));
  return CONCAT44(uVar4,uVar5 * 2);
}

/* ---- mul_shift_round at 0x685a0, called by: FUN_000411e0, FUN_00048058, FUN_000480e0, FUN_00051c30, FUN_00051de8, FUN_00051e80, FUN_000566e4, FUN_0005d244, FUN_0005dc9c, FUN_0005e844, FUN_0005e978, FUN_0005f274 and 5 more */
/* [verified] (a * b) >> n, rounded and saturated */

undefined4 mul_shift_round(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  uVar2 = (uint)((longlong)param_2 * (longlong)param_1);
  iVar3 = (int)((ulonglong)((longlong)param_2 * (longlong)param_1) >> 0x20);
  if (param_3 == 0x20) {
    uVar5 = __saturate(iVar3 + (uint)((int)uVar2 < 0));
    return uVar5;
  }
  if ((int)param_3 < 0x21) {
    uVar1 = param_3 & 0x1f;
    iVar4 = __saturate((uVar2 >> uVar1) +
                       (uint)((uVar2 & (uint)(uVar1 != 0) << uVar1 - 1) != 0 && uVar1 != 0));
    uVar5 = __saturate((iVar3 << (0x20 - param_3 & 0x1f)) + iVar4);
    return uVar5;
  }
  uVar2 = -(0x20 - param_3) & 0x1f;
  uVar5 = __saturate((iVar3 >> uVar2) +
                     (uint)(((uint)(uVar2 != 0) * iVar3 & 1 << uVar2 - 1) != 0 && uVar2 != 0));
  return uVar5;
}

/* ---- mul_shift at 0x685d8, called by: FUN_00051c30, FUN_000566e4, FUN_0005d244, FUN_0005dc9c, FUN_0005e91c, FUN_00060de8, can_and_limits_task, drive_mode_task, motor_control_task */
/* [verified] (a * b) >> n */

int mul_shift(int param_1,int param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = (int)((ulonglong)((longlong)param_2 * (longlong)param_1) >> 0x20);
  if (param_3 < 0x20) {
    iVar1 = __saturate((iVar1 << (0x20 - param_3 & 0x1f)) +
                       ((uint)((longlong)param_2 * (longlong)param_1) >> (param_3 & 0x1f)));
    return iVar1;
  }
  return iVar1 >> (-(0x20 - param_3) & 0x1f);
}

/* ---- sin_cos at 0x686a4, called by: FUN_00051c30, FUN_00051de8, FUN_00051e80, FUN_000566e4, FUN_0005dc9c, FUN_0005e91c, FUN_0005e978, FUN_0005f274, motor_control_task */
/* [verified] (angle, *sin, *cos): 16384 counts per turn, 0x4000 = 1.0 */

void sin_cos(uint param_1,short *param_2,short *param_3)

{
  short sVar1;
  
  sVar1 = sin_table[param_1 + 0x1000 & 0x3fff];
  *param_2 = sin_table[param_1 & 0x3fff];
  *param_3 = sVar1;
  return;
}
