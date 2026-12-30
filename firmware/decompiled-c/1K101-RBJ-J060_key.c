/* 1K101-RBJ-J060, battery ECU (MCM / BECM), M32R, big-endian: only the functions we have identified */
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
extern map2d map_motor_heat_map_inf; /* 0x1011c [inferred] all zero */
extern map1d map_fan_level_to_duty; /* 0x101fc [verified] x %, y fan drive */
extern map1d map_dis_overheat_step_cont; /* 0x10220 [verified] W per step over (45.0 degC - temperature) */
extern map1d map_dis_overheat_step_2nd; /* 0x10238 [verified] W per step */
extern map1d map_dis_overheat_step_peak; /* 0x10250 [verified] W per step */
extern map1d map_chg_overheat_step_cont; /* 0x10268 [verified] W per step */
extern map1d map_chg_overheat_step_2nd; /* 0x10280 [verified] W per step */
extern map1d map_chg_overheat_step_peak; /* 0x10298 [verified] W per step */
extern map2d map_dis_cont; /* 0x102b0 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
extern map2d map_dis_2nd; /* 0x102c4 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
extern map2d map_dis_peak; /* 0x102d8 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
extern map2d map_chg_cont; /* 0x102ec [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
extern map2d map_chg_2nd; /* 0x10300 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
extern map2d map_chg_peak; /* 0x10314 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
extern map1d map_block_v_upper_filter; /* 0x10328 [verified] */
extern map2d map_block_v_upper; /* 0x10334 [verified] 0.01 V, x temperature 0.1 degC, y current 0.01 A */
extern map1d map_block_v_lower_filter; /* 0x10348 [verified] */
extern map2d map_block_v_lower; /* 0x10354 [verified] 0.01 V, x temperature 0.1 degC, y current 0.01 A */
extern map2d map_block_v_lower_full_range; /* 0x10368 [verified] 0.01 V, used when full_soc_range is set */
extern map1d map_dis_peak_to_2nd; /* 0x1037c [verified] share /32768 over time above the continuous limit, 10 ms counts */
extern map1d map_dis_peak_to_2nd_repeat; /* 0x10388 [verified] */
extern map1d map_dis_2nd_to_cont; /* 0x10394 [verified] */
extern map1d map_dis_2nd_to_cont_repeat; /* 0x103a0 [verified] */
extern map1d map_chg_peak_to_2nd; /* 0x103ac [verified] share /32768 over time above the continuous limit, 10 ms counts */
extern map1d map_chg_peak_to_2nd_repeat; /* 0x103b8 [verified] */
extern map1d map_chg_2nd_to_cont; /* 0x103c4 [verified] */
extern map1d map_chg_2nd_to_cont_repeat; /* 0x103d0 [verified] */
extern map1d map_heat_limit_vs_temp_inf; /* 0x103dc [inferred] */
extern int cal_103e8; /* 0x103e8 */
extern int cal_103ec; /* 0x103ec */
extern map1d map_low_block_v_share; /* 0x103f0 [verified] /32768 */
extern map2d map_low_block_v_threshold; /* 0x103fc [verified] 0.01 V, all zero = off */
extern map1d map_dis_peak_to_2nd_unheated; /* 0x10410 [verified] */
extern map1d map_dis_2nd_to_cont_unheated; /* 0x1041c [verified] */
extern map1d map_chg_peak_to_2nd_unheated; /* 0x10428 [verified] */
extern map1d map_chg_2nd_to_cont_unheated; /* 0x10434 [verified] */
extern map1d map_imbalance_delay; /* 0x10440 [verified] 10 ms counts over spread 0.01 V */
extern map2d map_mcm_regen_power; /* 0x1044c [verified] W, x rpm, y volts x20. Same table as in the motor ECU */
extern map1d map_soc_v_min_current; /* 0x10460 [verified] 0.01 A over temperature */
extern map1d map_soc_v_max_current; /* 0x1046c [verified] 0.01 A over temperature */
extern map2d map_soc_v_full; /* 0x10478 [verified] 0.01 V, x temperature 0.1 degC, y current 0.01 A */
extern map2d map_soc_v_empty; /* 0x1048c [verified] 0.01 V, x temperature 0.1 degC, y current 0.01 A */
extern map2d map_charge_efficiency; /* 0x104a0 [verified] 0.01 %, x temperature 0.1 degC, y SOC 0.01 % */
extern int cal_soc_capacity; /* 0x104b4 [verified] 0.01 A s for 100 % SOC (11700 A s = 3.25 Ah) */
extern map1d map_charge_efficiency_alt; /* 0x104b8 [verified] 0.01 % over SOC 0.01 % */
extern int cal_10538; /* 0x10538 */
extern int cal_1053c; /* 0x1053c */
extern map1d map_empty_power_share_a; /* 0x10540 [verified] /65536, 655 = 1 % */
extern map1d map_empty_power_share_b; /* 0x1054c [verified] /65536, 655 = 1 % */
extern map1d map_full_power_share; /* 0x10558 [verified] /65536, 655 = 1 % */
extern short cal_106b4; /* 0x106b4 */
extern short cal_106b6; /* 0x106b6 */
extern short cal_dcdc_power_max; /* 0x106b8 [verified] W */
extern short cal_dcdc_power_min; /* 0x106ba [verified] W */
extern ushort cal_106bc; /* 0x106bc */
extern ushort cal_106be; /* 0x106be */
extern ushort cal_106c0; /* 0x106c0 */
extern ushort cal_106c2; /* 0x106c2 */
extern short cal_106c8; /* 0x106c8 */
extern short cal_106ca; /* 0x106ca */
extern short cal_10752; /* 0x10752 */
extern short cal_10754; /* 0x10754 */
extern short cal_10756; /* 0x10756 */
extern short cal_10758; /* 0x10758 */
extern short cal_1075a; /* 0x1075a */
extern short cal_1075c; /* 0x1075c */
extern ushort cal_107f0; /* 0x107f0 */
extern ushort cal_107f2; /* 0x107f2 */
extern ushort cal_107f4; /* 0x107f4 */
extern ushort cal_10938; /* 0x10938 */
extern short cal_10a82; /* 0x10a82 */
extern short cal_10a84; /* 0x10a84 */
extern short cal_10a86; /* 0x10a86 */
extern short cal_10a88; /* 0x10a88 */
extern short cal_10a8a; /* 0x10a8a */
extern short cal_10a8c; /* 0x10a8c */
extern short cal_10a8e; /* 0x10a8e */
extern short cal_10a90; /* 0x10a90 */
extern short cal_10a92; /* 0x10a92 */
extern short cal_10a94; /* 0x10a94 */
extern short cal_10aa0; /* 0x10aa0 */
extern short cal_10aa2; /* 0x10aa2 */
extern short cal_10aa4; /* 0x10aa4 */
extern short cal_10aa6; /* 0x10aa6 */
extern short cal_10aa8; /* 0x10aa8 */
extern short cal_10aaa; /* 0x10aaa */
extern short cal_10aac; /* 0x10aac */
extern short cal_10ace; /* 0x10ace */
extern short cal_10ad0; /* 0x10ad0 */
extern short cal_10ad2; /* 0x10ad2 */
extern short cal_10ad4; /* 0x10ad4 */
extern ushort cal_10ad6; /* 0x10ad6 */
extern ushort cal_10ad8; /* 0x10ad8 */
extern ushort cal_10ada; /* 0x10ada */
extern short cal_10adc; /* 0x10adc */
extern short cal_over_temperature_dtc; /* 0x10ade [verified] 0.1 degC */
extern short cal_10ae0; /* 0x10ae0 */
extern short cal_10ae2; /* 0x10ae2 */
extern short cal_10ae4; /* 0x10ae4 */
extern short cal_10ae6; /* 0x10ae6 */
extern short cal_10ae8; /* 0x10ae8 */
extern short cal_10aea; /* 0x10aea */
extern short cal_10aec; /* 0x10aec */
extern short cal_10aee; /* 0x10aee */
extern short cal_10af0; /* 0x10af0 */
extern ushort cal_10af2; /* 0x10af2 */
extern ushort cal_10af4; /* 0x10af4 */
extern ushort cal_10af6; /* 0x10af6 */
extern ushort cal_10af8; /* 0x10af8 */
extern ushort cal_10afa; /* 0x10afa */
extern ushort cal_10afc; /* 0x10afc */
extern ushort cal_10afe; /* 0x10afe */
extern ushort cal_10b00; /* 0x10b00 */
extern short cal_10b02; /* 0x10b02 */
extern short cal_10b04; /* 0x10b04 */
extern short cal_10b06; /* 0x10b06 */
extern short cal_10b08; /* 0x10b08 */
extern short cal_10b0a; /* 0x10b0a */
extern short cal_10b0c; /* 0x10b0c */
extern ushort cal_10b0e; /* 0x10b0e */
extern ushort cal_10b10; /* 0x10b10 */
extern short cal_10b12; /* 0x10b12 */
extern short cal_10b14; /* 0x10b14 */
extern short cal_10b16; /* 0x10b16 */
extern short cal_10b18; /* 0x10b18 */
extern ushort cal_10b1a; /* 0x10b1a */
extern short cal_10b22; /* 0x10b22 */
extern short cal_10b24; /* 0x10b24 */
extern ushort cal_10b26; /* 0x10b26 */
extern ushort cal_10b28; /* 0x10b28 */
extern short cal_hot_sensor_charge_cap; /* 0x10b5c [verified] W */
extern short cal_cold_sensor_charge_cap; /* 0x10b5e [verified] W */
extern short cal_sensor_discharge_cap; /* 0x10b60 [verified] W */
extern short cal_temp_high_cap_on; /* 0x10b62 [verified] 0.1 degC */
extern short cal_temp_high_cap_off; /* 0x10b64 [verified] 0.1 degC */
extern short cal_temp_low_cap_on; /* 0x10b66 [verified] 0.1 degC */
extern short cal_temp_low_cap_off; /* 0x10b68 [verified] 0.1 degC */
extern short cal_10b76; /* 0x10b76 */
extern ushort cal_10b78; /* 0x10b78 */
extern short cal_forced_charge_max; /* 0x10b7c [verified] W */
extern short cal_10b7e; /* 0x10b7e */
extern short cal_10b80; /* 0x10b80 */
extern short cal_spread_discharge_cap; /* 0x10b82 [verified] W */
extern short cal_10b84; /* 0x10b84 */
extern short cal_10b86; /* 0x10b86 */
extern short cal_10b88; /* 0x10b88 */
extern ushort cal_10b8a; /* 0x10b8a */
extern ushort cal_10b8c; /* 0x10b8c */
extern ushort cal_10b8e; /* 0x10b8e */
extern short cal_forced_discharge_mode_22; /* 0x10ba2 [verified] W */
extern short cal_forced_discharge_other; /* 0x10ba4 [verified] W */
extern short cal_10ba6; /* 0x10ba6 */
extern short cal_10ba8; /* 0x10ba8 */
extern short cal_spread_charge_cap; /* 0x10baa [verified] W */
extern short cal_10bac; /* 0x10bac */
extern short cal_spread_charge_cap_from; /* 0x10bae [verified] 0.1 degC */
extern short cal_10bb0; /* 0x10bb0 */
extern ushort cal_10bb2; /* 0x10bb2 */
extern ushort cal_10bb4; /* 0x10bb4 */
extern ushort cal_10bb6; /* 0x10bb6 */
extern short cal_high_soc_delay_inf; /* 0x10bb8 [inferred] 10 ms counts */
extern short cal_10bba; /* 0x10bba */
extern short cal_10bbc; /* 0x10bbc */
extern short cal_high_soc_drop_end; /* 0x10bbe [verified] 0.01 % */
extern short cal_10bc0; /* 0x10bc0 */
extern short cal_high_soc_start; /* 0x10bc2 [verified] 0.01 % */
extern short cal_high_soc_end; /* 0x10bc4 [verified] 0.01 % */
extern short cal_10bc6; /* 0x10bc6 */
extern short cal_10bc8; /* 0x10bc8 */
extern ushort cal_battery_current_filter_gain; /* 0x10bca [verified] /65536 */
extern short cal_10bcc; /* 0x10bcc */
extern short cal_10bce; /* 0x10bce */
extern short cal_10bd0; /* 0x10bd0 */
extern short cal_10bd2; /* 0x10bd2 */
extern short cal_10bd4; /* 0x10bd4 */
extern short cal_10bd6; /* 0x10bd6 */
extern short cal_10bd8; /* 0x10bd8 */
extern ushort table_block_v_filter_gain[7]; /* 0x10bda [verified] /65536 */
extern short cal_imbalance_offset; /* 0x10c02 [verified] 0.01 V per cell */
extern short cal_10c04; /* 0x10c04 */
extern short cal_10c06; /* 0x10c06 */
extern short cal_10c08; /* 0x10c08 */
extern short cal_10c0a; /* 0x10c0a */
extern short cal_10c0c; /* 0x10c0c */
extern short cal_10c0e; /* 0x10c0e */
extern short cal_10c10; /* 0x10c10 */
extern short cal_10c12; /* 0x10c12 */
extern short cal_10c1a; /* 0x10c1a */
extern short cal_10c1c; /* 0x10c1c */
extern short cal_10c1e; /* 0x10c1e */
extern short cal_10c42; /* 0x10c42 */
extern short cal_dis_overheat_floor_cont; /* 0x10c44 [verified] W */
extern short cal_10c46; /* 0x10c46 */
extern short cal_dis_overheat_floor_2nd; /* 0x10c48 [verified] W */
extern short cal_10c4a; /* 0x10c4a */
extern short cal_dis_overheat_floor_peak; /* 0x10c4c [verified] W */
extern short cal_10cae; /* 0x10cae */
extern short cal_10cb0; /* 0x10cb0 */
extern short cal_10cb2; /* 0x10cb2 */
extern short cal_overheat_reference; /* 0x10cb4 [verified] 0.1 degC */
extern ushort cal_10d16; /* 0x10d16 */
extern ushort cal_10d18; /* 0x10d18 */
extern short cal_10d1a; /* 0x10d1a */
extern short cal_10d1c; /* 0x10d1c */
extern short cal_10d1e; /* 0x10d1e */
extern short cal_10d20; /* 0x10d20 */
extern short cal_10d22; /* 0x10d22 */
extern short cal_10d24; /* 0x10d24 */
extern short cal_10d86; /* 0x10d86 */
extern short cal_10d88; /* 0x10d88 */
extern short cal_10d8a; /* 0x10d8a */
extern ushort cal_10dec; /* 0x10dec */
extern ushort cal_10dee; /* 0x10dee */
extern short cal_dis_power_sensor_fault; /* 0x110f0 [verified] W */
extern short cal_temp_reference; /* 0x110f4 [verified] 0.1 degC, colder: use the coldest reading, hotter: the hottest */
extern short cal_chg_power_sensor_fault; /* 0x11486 [verified] W */
extern short cal_dis_undervoltage_max; /* 0x1151a [verified] W */
extern short cal_1151c; /* 0x1151c */
extern short cal_1151e; /* 0x1151e */
extern short cal_11520; /* 0x11520 */
extern short cal_11522; /* 0x11522 */
extern short cal_11524; /* 0x11524 */
extern short cal_11526; /* 0x11526 */
extern short cal_11528; /* 0x11528 */
extern ushort cal_1152a; /* 0x1152a */
extern ushort cal_1152c; /* 0x1152c */
extern ushort cal_1152e; /* 0x1152e */
extern short cal_chg_overvoltage_max; /* 0x11530 [verified] W */
extern short cal_11532; /* 0x11532 */
extern short cal_11534; /* 0x11534 */
extern short cal_11536; /* 0x11536 */
extern short cal_11538; /* 0x11538 */
extern short cal_1153a; /* 0x1153a */
extern short cal_1153c; /* 0x1153c */
extern short cal_1153e; /* 0x1153e */
extern ushort cal_11540; /* 0x11540 */
extern ushort cal_11542; /* 0x11542 */
extern ushort cal_11544; /* 0x11544 */
extern short cal_11546; /* 0x11546 */
extern short cal_11548; /* 0x11548 */
extern short cal_1154a; /* 0x1154a */
extern short cal_1154c; /* 0x1154c */
extern short cal_1154e; /* 0x1154e */
extern short cal_11550; /* 0x11550 */
extern ushort cal_11552; /* 0x11552 */
extern ushort cal_11554; /* 0x11554 */
extern ushort cal_11556; /* 0x11556 */
extern short cal_11558; /* 0x11558 */
extern short cal_1155a; /* 0x1155a */
extern short cal_1155c; /* 0x1155c */
extern short cal_1155e; /* 0x1155e */
extern short cal_11560; /* 0x11560 */
extern short cal_11562; /* 0x11562 */
extern ushort cal_11564; /* 0x11564 */
extern ushort cal_11566; /* 0x11566 */
extern ushort cal_11568; /* 0x11568 */
extern short cal_1156a; /* 0x1156a */
extern short cal_1156c; /* 0x1156c */
extern short cal_1156e; /* 0x1156e */
extern short cal_11570; /* 0x11570 */
extern short cal_11572; /* 0x11572 */
extern short cal_11574; /* 0x11574 */
extern ushort cal_11576; /* 0x11576 */
extern ushort cal_11578; /* 0x11578 */
extern ushort cal_1157a; /* 0x1157a */
extern short cal_block_v_upper_default; /* 0x1177c [verified] 0.01 V */
extern short cal_block_v_lower_default; /* 0x11bde [verified] 0.01 V */
extern short cal_discharge_hold_count_max_inf; /* 0x11c80 [inferred] */
extern short cal_11c82; /* 0x11c82 */
extern short cal_11c84; /* 0x11c84 */
extern short cal_11c86; /* 0x11c86 */
extern ushort cal_11c88; /* 0x11c88 */
extern ushort cal_11c8a; /* 0x11c8a */
extern ushort cal_11c8c; /* 0x11c8c */
extern ushort cal_11c8e; /* 0x11c8e */
extern short cal_11d90; /* 0x11d90 */
extern short cal_11d92; /* 0x11d92 */
extern ushort cal_11d94; /* 0x11d94 */
extern ushort cal_11d96; /* 0x11d96 */
extern ushort cal_11d98; /* 0x11d98 */
extern ushort cal_11d9a; /* 0x11d9a */
extern short cal_11e9c; /* 0x11e9c */
extern short cal_11e9e; /* 0x11e9e */
extern short cal_11ea0; /* 0x11ea0 */
extern short cal_11ea2; /* 0x11ea2 */
extern ushort cal_11ea4; /* 0x11ea4 */
extern short cal_11ea6; /* 0x11ea6 */
extern short cal_11ea8; /* 0x11ea8 */
extern short cal_11eaa; /* 0x11eaa */
extern short cal_11eac; /* 0x11eac */
extern short cal_11eae; /* 0x11eae */
extern short cal_11eb0; /* 0x11eb0 */
extern short cal_11eb2; /* 0x11eb2 */
extern short cal_11ec4; /* 0x11ec4 */
extern short cal_11ec6; /* 0x11ec6 */
extern short cal_11ec8; /* 0x11ec8 */
extern ushort cal_11eda; /* 0x11eda */
extern short cal_11edc; /* 0x11edc */
extern short cal_11ede; /* 0x11ede */
extern short cal_11ee0; /* 0x11ee0 */
extern short cal_flag_soc_low; /* 0x11ee2 [verified] 0.01 % */
extern short cal_flag_soc_high; /* 0x11ee4 [verified] 0.01 % */
extern short cal_11ee6; /* 0x11ee6 */
extern short cal_11ee8; /* 0x11ee8 */
extern short cal_11eea; /* 0x11eea */
extern ushort cal_1212c; /* 0x1212c */
extern ushort cal_1212e; /* 0x1212e */
extern ushort cal_12130; /* 0x12130 */
extern ushort cal_12132; /* 0x12132 */
extern short cal_12154; /* 0x12154 */
extern ushort cal_12156; /* 0x12156 */
extern ushort cal_12158; /* 0x12158 */
extern ushort cal_1215a; /* 0x1215a */
extern ushort cal_1215c; /* 0x1215c */
extern short cal_121de; /* 0x121de */
extern ushort cal_121e0; /* 0x121e0 */
extern ushort cal_121e2; /* 0x121e2 */
extern ushort cal_121e4; /* 0x121e4 */
extern ushort cal_121e6; /* 0x121e6 */
extern short cal_pack_v_low; /* 0x12268 [verified] 0.01 V */
extern short cal_pack_v_low_hysteresis; /* 0x1226a [verified] 0.01 V */
extern ushort cal_1226c; /* 0x1226c */
extern ushort cal_1226e; /* 0x1226e */
extern short cal_pack_v_high; /* 0x12270 [verified] 0.01 V */
extern short cal_pack_v_high_hysteresis; /* 0x12272 [verified] 0.01 V */
extern ushort cal_12274; /* 0x12274 */
extern ushort cal_12276; /* 0x12276 */
extern short cal_12278; /* 0x12278 */
extern short cal_1227a; /* 0x1227a */
extern ushort cal_1229c; /* 0x1229c */
extern ushort cal_1229e; /* 0x1229e */
extern short cal_block_v_high_hysteresis; /* 0x122a0 [verified] 0.01 V */
extern ushort cal_122a2; /* 0x122a2 */
extern ushort cal_122a4; /* 0x122a4 */
extern ushort cal_122a6; /* 0x122a6 */
extern short cal_block_v_low_hysteresis; /* 0x122a8 [verified] 0.01 V */
extern ushort cal_122aa; /* 0x122aa */
extern ushort cal_122ac; /* 0x122ac */
extern ushort cal_122ae; /* 0x122ae */
extern short cal_122b0; /* 0x122b0 */
extern short cal_regen_torque_default; /* 0x1238a [verified] halved by the code */
extern short cal_123ac; /* 0x123ac */
extern short cal_123ae; /* 0x123ae */
extern short cal_torque_max_base; /* 0x123b0 [verified] halved by the code: +100 Nm */
extern short cal_torque_min_base; /* 0x123b2 [verified] halved by the code: -100 Nm */
extern short cal_torque_min_step; /* 0x123b4 [verified] halved by the code: 0.1 Nm per 10 ms */
extern short cal_123b6; /* 0x123b6 */
extern short cal_123fa; /* 0x123fa */
extern ushort cal_128bc; /* 0x128bc */
extern ushort cal_128be; /* 0x128be */
extern ushort cal_128c0; /* 0x128c0 */
extern short cal_128c2; /* 0x128c2 */
extern ushort cal_128c6; /* 0x128c6 */
extern short cal_soc_window_max_release; /* 0x12950 [verified] 0.01 % */
extern short cal_soc_window_max; /* 0x12952 [verified] 0.01 %, count stops here until the battery was seen full */
extern short cal_soc_window_min; /* 0x12954 [verified] 0.01 %, count stops here until the battery was seen empty */
extern short cal_soc_window_min_release; /* 0x12956 [verified] 0.01 % */
extern short cal_soc_max; /* 0x12958 [verified] 0.01 % */
extern short cal_soc_min; /* 0x1295a [verified] 0.01 % */
extern short cal_129bc; /* 0x129bc */
extern short cal_129be; /* 0x129be */
extern short cal_129c0; /* 0x129c0 */
extern short cal_129c2; /* 0x129c2 */
extern short cal_129fe; /* 0x129fe */
extern short cal_12a02; /* 0x12a02 */
extern short cal_12b34; /* 0x12b34 */
extern short cal_12b36; /* 0x12b36 */
extern short cal_12b4e; /* 0x12b4e */
extern short cal_12b50; /* 0x12b50 */
extern short cal_12bb6; /* 0x12bb6 */
extern short cal_12bb8; /* 0x12bb8 */
extern short cal_12bba; /* 0x12bba */
extern ushort cal_12bbc; /* 0x12bbc */
extern short cal_12c54; /* 0x12c54 */
extern short cal_12c56; /* 0x12c56 */
extern short cal_12c58; /* 0x12c58 */
extern short cal_12c5a; /* 0x12c5a */
extern short cal_12c5c; /* 0x12c5c */
extern short cal_12c5e; /* 0x12c5e */
extern short cal_12c60; /* 0x12c60 */
extern short cal_12c62; /* 0x12c62 */
extern short cal_soc_low_detect_min_temp; /* 0x12c64 [verified] 0.1 degC */
extern ushort cal_soc_empty_power_time; /* 0x12c96 [verified] 10 ms counts */
extern ushort cal_12c98; /* 0x12c98 */
extern ushort cal_soc_full_power_time; /* 0x12c9a [verified] 10 ms counts */
extern short cal_usable_soc_width_max_inf; /* 0x12ccc [inferred] 0.01 % */
extern short cal_12cce; /* 0x12cce */
extern short cal_12cd0; /* 0x12cd0 */
extern short cal_12cd2; /* 0x12cd2 */
extern short cal_soc_preset_a; /* 0x12cd4 [verified] service command */
extern short cal_soc_preset_b; /* 0x12cd6 [verified] service command */
extern short cal_soc_preset_c; /* 0x12cd8 [verified] service command */
extern short cal_soc_initial; /* 0x12cdc [verified] 0.01 % */
extern short cal_soc_full_mark; /* 0x12cde [verified] 0.01 %, SOC is set to this when the battery is detected full */
extern short cal_soc_empty_mark; /* 0x12ce0 [verified] 0.01 %, SOC is set to this when the battery is detected empty */
extern short cal_12ce2; /* 0x12ce2 */
extern short cal_12ce4; /* 0x12ce4 */
extern short cal_12ce6; /* 0x12ce6 */
extern short cal_12ce8; /* 0x12ce8 */
extern short cal_12cea; /* 0x12cea */
extern ushort cal_1387c; /* 0x1387c */
extern ushort cal_1387e; /* 0x1387e */
extern ushort cal_13880; /* 0x13880 */
extern ushort cal_138d2; /* 0x138d2 */
extern ushort cal_138d4; /* 0x138d4 */
extern ushort cal_138d6; /* 0x138d6 */
extern ushort cal_14468; /* 0x14468 */
extern ushort cal_1446a; /* 0x1446a */
extern ushort cal_1446c; /* 0x1446c */
extern short cal_1447e; /* 0x1447e */
extern short cal_14480; /* 0x14480 */
extern short cal_14482; /* 0x14482 */
extern short cal_14484; /* 0x14484 */
extern short cal_14486; /* 0x14486 */
extern short cal_14488; /* 0x14488 */
extern short cal_1449a; /* 0x1449a */
extern short cal_1449c; /* 0x1449c */
extern ushort cal_1449e; /* 0x1449e */
extern byte cal_dcdc_power_method_inf; /* 0x144d2 [inferred] 1 = use the DC-DC current, other = battery power minus inverter power */
extern byte cal_14614; /* 0x14614 */
extern byte cal_14615; /* 0x14615 */
extern byte cal_14616; /* 0x14616 */
extern byte cal_14617; /* 0x14617 */
extern byte cal_14618; /* 0x14618 */
extern sbyte cal_1461b; /* 0x1461b */
extern sbyte cal_1461c; /* 0x1461c */
extern sbyte table_block_to_sensor[7]; /* 0x1461d [verified] temperature sensor (from 1) of each block */
extern sbyte cal_block_count_cal; /* 0x14631 [verified] */
extern sbyte table_block_to_group[7]; /* 0x14632 [verified] */
extern sbyte cal_group_count; /* 0x14646 [verified] */
extern byte cal_cells_per_block; /* 0x14647 [verified] */
extern sbyte cal_temp_sensor_count; /* 0x14648 [verified] */
extern byte cal_14649; /* 0x14649 */
extern byte cal_1464a; /* 0x1464a */
extern sbyte cal_1464b; /* 0x1464b */
extern sbyte cal_1464c; /* 0x1464c */
extern sbyte cal_1464d; /* 0x1464d */
extern byte cal_1464e; /* 0x1464e */
extern sbyte cal_1464f; /* 0x1464f */
extern sbyte cal_14650; /* 0x14650 */
extern sbyte cal_14651; /* 0x14651 */
extern sbyte cal_14652; /* 0x14652 */
extern sbyte cal_14653; /* 0x14653 */
extern sbyte cal_14654; /* 0x14654 */
extern sbyte cal_14655; /* 0x14655 */
extern sbyte cal_14656; /* 0x14656 */
extern byte cal_14657; /* 0x14657 */
extern byte cal_14658; /* 0x14658 */
extern byte cal_14659; /* 0x14659 */
extern byte cal_1465a; /* 0x1465a */
extern byte cal_1465b; /* 0x1465b */
extern byte cal_1465c; /* 0x1465c */
extern sbyte cal_1465d; /* 0x1465d */
extern sbyte cal_1465e; /* 0x1465e */
extern byte cal_1465f; /* 0x1465f */
extern byte cal_14660; /* 0x14660 */
extern sbyte cal_14661; /* 0x14661 */
extern sbyte cal_146bc; /* 0x146bc */
extern byte cal_146bd; /* 0x146bd */
extern byte cal_146be; /* 0x146be */
extern byte cal_146bf; /* 0x146bf */
extern byte cal_146c0; /* 0x146c0 */
extern byte cal_146c1; /* 0x146c1 */
extern byte cal_146c2; /* 0x146c2 */
extern byte cal_146c3; /* 0x146c3 */
extern byte cal_146c4; /* 0x146c4 */
extern byte cal_146c5; /* 0x146c5 */
extern byte cal_146c6; /* 0x146c6 */
extern byte cal_146c7; /* 0x146c7 */
extern byte cal_146c8; /* 0x146c8 */
extern byte cal_146c9; /* 0x146c9 */
extern byte cal_146ca; /* 0x146ca */
extern byte cal_146cb; /* 0x146cb */
extern byte cal_146cc; /* 0x146cc */
extern byte cal_146cd; /* 0x146cd */
extern byte cal_146ce; /* 0x146ce */
extern byte cal_146cf; /* 0x146cf */
extern byte cal_146d0; /* 0x146d0 */
extern byte cal_146d1; /* 0x146d1 */
extern byte cal_146d2; /* 0x146d2 */
extern byte cal_146d3; /* 0x146d3 */
extern byte cal_146d4; /* 0x146d4 */
extern byte cal_146d5; /* 0x146d5 */
extern byte cal_146d6; /* 0x146d6 */
extern byte cal_146d7; /* 0x146d7 */
extern byte cal_146d8; /* 0x146d8 */
extern byte cal_146d9; /* 0x146d9 */
extern byte cal_146da; /* 0x146da */
extern byte cal_146db; /* 0x146db */
extern byte cal_146dc; /* 0x146dc */
extern byte cal_146dd; /* 0x146dd */
extern byte cal_146de; /* 0x146de */
extern byte cal_146df; /* 0x146df */
extern byte cal_146e0; /* 0x146e0 */
extern byte cal_146e1; /* 0x146e1 */
extern byte cal_146e2; /* 0x146e2 */
extern byte cal_146e3; /* 0x146e3 */
extern int cal_current_gain_low; /* 0x14930 [verified] */
extern int cal_current_gain_high; /* 0x14934 [verified] */
extern short cal_current_high_range_on; /* 0x1496a [verified] 0.01 A */
extern short cal_current_high_range_off; /* 0x1496c [verified] 0.01 A */
extern short cal_15056; /* 0x15056 */
extern short cal_15058; /* 0x15058 */
extern short cal_current_range_mismatch; /* 0x1505c [verified] 0.01 A */
extern short cal_1510e; /* 0x1510e */
extern short cal_15110; /* 0x15110 */
extern short cal_1511a; /* 0x1511a */
extern short cal_1511c; /* 0x1511c */
extern byte cal_152d0; /* 0x152d0 */
extern byte cal_152d1; /* 0x152d1 */
extern byte cal_152d4; /* 0x152d4 */
extern byte cal_152e5; /* 0x152e5 */
extern byte cal_152e7; /* 0x152e7 */
extern byte cal_152e8; /* 0x152e8 */
extern byte ISIO0TXCR; /* 0x80006d SIO0 Transmit Interrupt Control register */
extern byte TOPIR1; /* 0x800231 TOP Interrupt Request Control register1 */
extern byte TOPIR2; /* 0x800232 TOP Interrupt Request Control register2 */
extern byte TIOIR0; /* 0x800234 TIO Interrupt Request Control register0 */
extern byte TIOIR1; /* 0x800235 TIO Interrupt Request Control register1 */
extern byte sio2_tx_frame[60]; /* 0x804078 [verified] to the motor ECU */
extern byte sio0_rx_a[25]; /* 0x804124 [verified] */
extern byte sio0_rx_b[25]; /* 0x80413d [verified] */
extern undefined4 DAT_008044a0; /* 0x8044a0 */
extern undefined4 DAT_008044a4; /* 0x8044a4 */
extern undefined4 DAT_008044d0; /* 0x8044d0 */
extern undefined4 DAT_008044d4; /* 0x8044d4 */
extern undefined2 DAT_0080451a; /* 0x80451a */
extern short dcdc_current_filt_inf; /* 0x80451c [inferred] 0.01 A */
extern short inverter_dc_power_filt; /* 0x80451e [verified] W */
extern short battery_power_filt2; /* 0x804520 [verified] W */
extern undefined2 DAT_00804522; /* 0x804522 */
extern undefined2 DAT_00804524; /* 0x804524 */
extern short dcdc_power; /* 0x804526 [verified] W, 0x231 B4-5 */
extern undefined2 DAT_00804528; /* 0x804528 */
extern undefined2 DAT_0080452a; /* 0x80452a */
extern undefined2 DAT_0080452e; /* 0x80452e */
extern undefined2 DAT_00804536; /* 0x804536 */
extern ushort battery_heat; /* 0x804538 [verified] */
extern undefined2 DAT_00804540; /* 0x804540 */
extern undefined2 DAT_00804542; /* 0x804542 */
extern undefined2 DAT_00804544; /* 0x804544 */
extern undefined2 DAT_00804546; /* 0x804546 */
extern undefined2 DAT_00804548; /* 0x804548 */
extern undefined2 DAT_0080454a; /* 0x80454a */
extern undefined2 DAT_0080454c; /* 0x80454c */
extern undefined2 DAT_0080454e; /* 0x80454e */
extern undefined2 DAT_00804556; /* 0x804556 */
extern short fan_request_duty; /* 0x804562 [verified] */
extern undefined2 DAT_00804564; /* 0x804564 */
extern undefined2 DAT_00804582; /* 0x804582 */
extern undefined2 DAT_00804586; /* 0x804586 */
extern undefined2 DAT_0080458c; /* 0x80458c */
extern undefined2 DAT_00804592; /* 0x804592 */
extern undefined2 DAT_0080459e; /* 0x80459e */
extern undefined2 DAT_008045a0; /* 0x8045a0 */
extern undefined2 DAT_008045a4; /* 0x8045a4 */
extern undefined2 DAT_008045a6; /* 0x8045a6 */
extern undefined2 DAT_008045a8; /* 0x8045a8 */
extern undefined2 DAT_008045aa; /* 0x8045aa */
extern undefined2 DAT_008045ac; /* 0x8045ac */
extern undefined2 DAT_008045ae; /* 0x8045ae */
extern undefined2 DAT_008045b0; /* 0x8045b0 */
extern undefined2 DAT_008045b2; /* 0x8045b2 */
extern undefined2 DAT_008045b4; /* 0x8045b4 */
extern undefined2 DAT_008045b6; /* 0x8045b6 */
extern undefined2 DAT_008045b8; /* 0x8045b8 */
extern undefined2 DAT_008045ba; /* 0x8045ba */
extern undefined2 DAT_008045bc; /* 0x8045bc */
extern undefined2 DAT_008045be; /* 0x8045be */
extern undefined2 DAT_008045c0; /* 0x8045c0 */
extern undefined2 DAT_008045c2; /* 0x8045c2 */
extern undefined2 DAT_008045c4; /* 0x8045c4 */
extern undefined2 DAT_008045c6; /* 0x8045c6 */
extern undefined2 DAT_008045c8; /* 0x8045c8 */
extern undefined2 DAT_008045ca; /* 0x8045ca */
extern short temp_sensor_checked[10]; /* 0x8045cc [verified] 0.1 degC */
extern undefined2 DAT_008045e0; /* 0x8045e0 */
extern undefined2 DAT_008045e2; /* 0x8045e2 */
extern undefined2 DAT_008045e4; /* 0x8045e4 */
extern undefined2 DAT_008045e6; /* 0x8045e6 */
extern undefined2 DAT_008045e8; /* 0x8045e8 */
extern undefined2 DAT_008045ea; /* 0x8045ea */
extern undefined2 DAT_008045ec; /* 0x8045ec */
extern undefined2 DAT_008045ee; /* 0x8045ee */
extern undefined2 DAT_00804608; /* 0x804608 */
extern undefined2 DAT_0080460a; /* 0x80460a */
extern undefined2 DAT_0080460c; /* 0x80460c */
extern undefined2 DAT_0080460e; /* 0x80460e */
extern undefined2 DAT_00804610; /* 0x804610 */
extern undefined2 DAT_00804612; /* 0x804612 */
extern undefined2 DAT_00804614; /* 0x804614 */
extern undefined2 DAT_00804616; /* 0x804616 */
extern undefined2 DAT_00804618; /* 0x804618 */
extern undefined2 DAT_0080461a; /* 0x80461a */
extern undefined2 DAT_00804628; /* 0x804628 */
extern short sensor_fault_charge_cap; /* 0x804652 [verified] W */
extern short sensor_fault_discharge_cap; /* 0x804654 [verified] W */
extern undefined2 DAT_00804656; /* 0x804656 */
extern short dis_limit_final; /* 0x80465a [verified] W */
extern short dis_target_final; /* 0x80465c [verified] W */
extern short forced_charge_ramp; /* 0x80465e [verified] W */
extern undefined2 DAT_00804660; /* 0x804660 */
extern undefined2 DAT_00804662; /* 0x804662 */
extern undefined2 DAT_00804664; /* 0x804664 */
extern short chg_limit_final; /* 0x804666 [verified] W */
extern short chg_target_final; /* 0x804668 [verified] W */
extern short dis_sustained_final; /* 0x80466a [verified] W */
extern short dis_limit_out; /* 0x80466c [verified] W, 0x179 B2-3 */
extern short dis_target_out; /* 0x80466e [verified] W, 0x169 B4-5 */
extern short chg_limit_out; /* 0x804670 [verified] W, 0x179 B0-1 */
extern short chg_target_out; /* 0x804672 [verified] W, 0x169 B2-3 */
extern short forced_discharge_ramp; /* 0x804674 [verified] W */
extern undefined2 DAT_00804676; /* 0x804676 */
extern undefined2 DAT_00804678; /* 0x804678 */
extern undefined2 DAT_0080467a; /* 0x80467a */
extern undefined2 DAT_0080467c; /* 0x80467c */
extern undefined2 DAT_0080467e; /* 0x80467e */
extern short inverter_dc_power; /* 0x804680 [verified] W */
extern short inverter_temp_inf; /* 0x804682 [inferred] */
extern short dc_link_v; /* 0x804684 [verified] 0.01 V, from the motor ECU */
extern short battery_current; /* 0x804686 [verified] 0.01 A, positive = discharge */
extern short battery_current_filt; /* 0x804688 [verified] 0.01 A, positive = discharge */
extern short pack_v; /* 0x80468c [verified] 0.01 V */
extern short battery_power_filt; /* 0x80468e [verified] W, positive = discharge */
extern short battery_power; /* 0x804690 [verified] W, positive = discharge */
extern short temp_sensor[10]; /* 0x804692 [verified] 0.1 degC, 3 used */
extern short block_temp[7]; /* 0x8046a6 [verified] 0.1 degC */
extern short battery_temp_reported; /* 0x8046ce [verified] 0.1 degC, sent in 0x307 */
extern short battery_temp_spread; /* 0x8046d0 [verified] 0.1 degC */
extern short battery_temp_max; /* 0x8046d2 [verified] 0.1 degC */
extern short battery_temp_max_slow; /* 0x8046d4 [verified] 0.1 degC */
extern short battery_temp_min; /* 0x8046d6 [verified] 0.1 degC */
extern short battery_temp_min_slow; /* 0x8046d8 [verified] 0.1 degC */
extern short block_v[7]; /* 0x8046da [verified] 0.01 V per block of 12 cells */
extern undefined2 DAT_008046e8; /* 0x8046e8 */
extern undefined2 DAT_008046ea; /* 0x8046ea */
extern undefined2 DAT_008046ec; /* 0x8046ec */
extern undefined2 DAT_008046ee; /* 0x8046ee */
extern short block_v_prev[7]; /* 0x804702 [verified] */
extern ushort block_v_filter_gain[7]; /* 0x80472a [verified] 65535 = no filter */
extern short group_v_spread[6]; /* 0x804752 [verified] 0.01 V */
extern short block_v_max; /* 0x80475e [verified] 0.01 V */
extern short group_v_max[6]; /* 0x804760 [verified] 0.01 V */
extern short block_v_min; /* 0x80476c [verified] 0.01 V */
extern short group_v_min[6]; /* 0x80476e [verified] 0.01 V */
extern short group_spread_limit[6]; /* 0x80477a [verified] 0.01 V: group max / 12 cells - 0.70 V */
extern short torque_request; /* 0x804786 [verified] 0.02 Nm, from 0x115 */
extern undefined2 DAT_0080478e; /* 0x80478e */
extern short motor_rpm; /* 0x804790 [verified] */
extern short inverter_dc_current; /* 0x804792 [verified] 0.01 A */
extern undefined2 DAT_008047c6; /* 0x8047c6 */
extern short dis_map_cont; /* 0x8047da [verified] W, continuous */
extern short dis_map_2nd; /* 0x8047dc [verified] W */
extern short dis_map_peak; /* 0x8047de [verified] W */
extern undefined2 DAT_008047e0; /* 0x8047e0 */
extern short dis_heat_cont; /* 0x8047e2 [verified] W, after the overheat reduction */
extern undefined2 DAT_008047e4; /* 0x8047e4 */
extern undefined2 DAT_008047e6; /* 0x8047e6 */
extern short dis_heat_2nd; /* 0x8047e8 [verified] W */
extern undefined2 DAT_008047ea; /* 0x8047ea */
extern undefined2 DAT_008047ec; /* 0x8047ec */
extern short dis_heat_peak; /* 0x8047ee [verified] W */
extern undefined2 DAT_008047f0; /* 0x8047f0 */
extern undefined2 DAT_008047f2; /* 0x8047f2 */
extern undefined2 DAT_008047f4; /* 0x8047f4 */
extern short chg_map_cont; /* 0x8047f6 [verified] W, negative */
extern short chg_map_2nd; /* 0x8047f8 [verified] W */
extern short chg_map_peak; /* 0x8047fa [verified] W */
extern undefined2 DAT_008047fc; /* 0x8047fc */
extern short chg_heat_cont; /* 0x8047fe [verified] W */
extern undefined2 DAT_00804800; /* 0x804800 */
extern undefined2 DAT_00804802; /* 0x804802 */
extern short chg_heat_2nd; /* 0x804804 [verified] W */
extern undefined2 DAT_00804806; /* 0x804806 */
extern undefined2 DAT_00804808; /* 0x804808 */
extern short chg_heat_peak; /* 0x80480a [verified] W */
extern undefined2 DAT_0080480c; /* 0x80480c */
extern undefined2 DAT_0080480e; /* 0x80480e */
extern undefined2 DAT_00804810; /* 0x804810 */
extern short dis_map_at_25pct_soc; /* 0x804812 [verified] W */
extern short chg_map_at_75pct_soc; /* 0x804814 [verified] W */
extern undefined2 DAT_00804816; /* 0x804816 */
extern undefined2 DAT_00804818; /* 0x804818 */
extern undefined2 DAT_0080481a; /* 0x80481a */
extern undefined2 DAT_0080481c; /* 0x80481c */
extern short dis_lim_pack_v; /* 0x80481e [verified] W */
extern undefined2 DAT_00804820; /* 0x804820 */
extern undefined2 DAT_00804822; /* 0x804822 */
extern undefined2 DAT_00804824; /* 0x804824 */
extern undefined2 DAT_00804826; /* 0x804826 */
extern undefined2 DAT_00804828; /* 0x804828 */
extern short chg_lim_pack_v; /* 0x80482a [verified] W */
extern undefined2 DAT_0080482c; /* 0x80482c */
extern undefined2 DAT_0080482e; /* 0x80482e */
extern undefined2 DAT_00804830; /* 0x804830 */
extern undefined2 DAT_00804832; /* 0x804832 */
extern short dis_lim_imbalance; /* 0x804834 [verified] W */
extern undefined2 DAT_00804836; /* 0x804836 */
extern undefined2 DAT_00804838; /* 0x804838 */
extern undefined2 DAT_0080483a; /* 0x80483a */
extern undefined2 DAT_0080483c; /* 0x80483c */
extern short chg_lim_block_v; /* 0x80483e [verified] W */
extern undefined2 DAT_00804840; /* 0x804840 */
extern undefined2 DAT_00804842; /* 0x804842 */
extern undefined2 DAT_00804844; /* 0x804844 */
extern undefined2 DAT_00804846; /* 0x804846 */
extern short dis_lim_block_v; /* 0x804848 [verified] W */
extern undefined2 DAT_0080484a; /* 0x80484a */
extern short block_v_upper_limit; /* 0x80484c [verified] 0.01 V */
extern undefined2 DAT_0080484e; /* 0x80484e */
extern undefined2 DAT_00804850; /* 0x804850 */
extern undefined2 DAT_00804852; /* 0x804852 */
extern short block_v_lower_limit; /* 0x804854 [verified] 0.01 V */
extern undefined2 DAT_00804856; /* 0x804856 */
extern undefined2 DAT_00804858; /* 0x804858 */
extern short dis_timer_limit; /* 0x80485a [verified] W, peak to continuous */
extern short dis_timer_limit_unheated; /* 0x80485c [verified] W */
extern short dis_timer_limit_low_v; /* 0x80485e [verified] W */
extern short dis_lim_undervoltage; /* 0x804860 [verified] W, lowest of the three */
extern undefined2 DAT_00804862; /* 0x804862 */
extern short dis_sustained; /* 0x804864 [verified] W, sent in 0x166 B1-2 */
extern short dis_limit_pre; /* 0x804866 [verified] W */
extern short dis_target_pre; /* 0x804868 [verified] W */
extern undefined2 DAT_0080486a; /* 0x80486a */
extern undefined2 DAT_0080486c; /* 0x80486c */
extern ushort dis_time_over_cont; /* 0x80486e [verified] 10 ms counts above the continuous limit */
extern undefined2 DAT_00804870; /* 0x804870 */
extern undefined2 DAT_00804872; /* 0x804872 */
extern short chg_timer_limit; /* 0x804874 [verified] W */
extern undefined2 DAT_00804876; /* 0x804876 */
extern undefined2 DAT_00804878; /* 0x804878 */
extern ushort chg_time_over_cont; /* 0x80487a [verified] 10 ms counts */
extern undefined2 DAT_0080487c; /* 0x80487c */
extern undefined2 DAT_0080487e; /* 0x80487e */
extern undefined2 DAT_00804880; /* 0x804880 */
extern undefined2 DAT_00804882; /* 0x804882 */
extern short battery_heat_limit_inf; /* 0x804884 [inferred] */
extern undefined2 DAT_00804886; /* 0x804886 */
extern ushort battery_heat_filt_inf; /* 0x804888 [inferred] */
extern undefined2 DAT_0080488a; /* 0x80488a */
extern short chg_timer_limit_unheated; /* 0x80488c [verified] W */
extern short chg_lim_overvoltage; /* 0x80488e [verified] W */
extern short chg_limit_pre; /* 0x804890 [verified] W */
extern short chg_target_pre; /* 0x804892 [verified] W */
extern undefined2 DAT_00804894; /* 0x804894 */
extern undefined2 DAT_00804896; /* 0x804896 */
extern undefined2 DAT_00804898; /* 0x804898 */
extern undefined2 DAT_0080489a; /* 0x80489a */
extern undefined2 DAT_0080489c; /* 0x80489c */
extern undefined2 DAT_0080489e; /* 0x80489e */
extern undefined2 DAT_008048a0; /* 0x8048a0 */
extern undefined2 DAT_008048a2; /* 0x8048a2 */
extern undefined2 DAT_008048a4; /* 0x8048a4 */
extern undefined2 DAT_008048a6; /* 0x8048a6 */
extern undefined2 DAT_008048a8; /* 0x8048a8 */
extern undefined2 DAT_008048aa; /* 0x8048aa */
extern undefined2 DAT_008048ac; /* 0x8048ac */
extern undefined2 DAT_008048ae; /* 0x8048ae */
extern undefined2 DAT_008048b0; /* 0x8048b0 */
extern undefined2 DAT_008048b2; /* 0x8048b2 */
extern undefined2 DAT_008048b4; /* 0x8048b4 */
extern undefined2 DAT_008048b6; /* 0x8048b6 */
extern undefined2 DAT_008048b8; /* 0x8048b8 */
extern undefined2 DAT_008048ba; /* 0x8048ba */
extern undefined2 DAT_008048ec; /* 0x8048ec */
extern undefined2 DAT_008048ee; /* 0x8048ee */
extern undefined2 DAT_008048f0; /* 0x8048f0 */
extern undefined2 DAT_008048f2; /* 0x8048f2 */
extern undefined2 DAT_008048f4; /* 0x8048f4 */
extern undefined2 DAT_008048f6; /* 0x8048f6 */
extern undefined2 DAT_008048fc; /* 0x8048fc */
extern short torque_max; /* 0x8048fe [verified] 0.02 Nm */
extern short torque_min; /* 0x804900 [verified] 0.02 Nm */
extern short regen_torque_limit_mcm; /* 0x804902 [verified] 0.02 Nm */
extern short soc_v_current; /* 0x804904 [verified] 0.01 A, slow filter */
extern short soc_v_temp[7]; /* 0x804906 [verified] 0.1 degC */
extern short soc_v_block[7]; /* 0x80492e [verified] 0.01 V */
extern short soc_from_v_filt[7]; /* 0x804956 [verified] 0.01 % */
extern short soc_from_v[7]; /* 0x80497e [verified] 0.01 % */
extern short soc_v_full[7]; /* 0x804a1e [verified] 0.01 V */
extern short soc_v_empty[7]; /* 0x804a6e [verified] 0.01 V */
extern undefined2 DAT_00804a96; /* 0x804a96 */
extern short soc_current; /* 0x804b10 [verified] 0.01 A */
extern undefined2 DAT_00804b12; /* 0x804b12 */
extern undefined2 DAT_00804b14; /* 0x804b14 */
extern short charge_efficiency; /* 0x804b1a [verified] 0.01 % */
extern undefined2 DAT_00804b1c; /* 0x804b1c */
extern short soc_temp[7]; /* 0x804b1e [verified] 0.1 degC */
extern short soc_block[7]; /* 0x804b46 [verified] 0.01 V */
extern undefined2 DAT_00804b6e; /* 0x804b6e */
extern undefined2 DAT_00804c16; /* 0x804c16 */
extern undefined2 DAT_00804cbe; /* 0x804cbe */
extern undefined2 DAT_00804d66; /* 0x804d66 */
extern undefined2 DAT_00804ec0; /* 0x804ec0 */
extern undefined2 DAT_0080514a; /* 0x80514a */
extern undefined2 DAT_0080514c; /* 0x80514c */
extern undefined2 DAT_0080514e; /* 0x80514e */
extern undefined2 DAT_00805150; /* 0x805150 */
extern undefined2 DAT_00805152; /* 0x805152 */
extern undefined2 DAT_00805154; /* 0x805154 */
extern undefined2 DAT_00805156; /* 0x805156 */
extern undefined2 DAT_00805158; /* 0x805158 */
extern undefined2 DAT_0080515a; /* 0x80515a */
extern undefined2 DAT_0080515c; /* 0x80515c */
extern undefined2 DAT_0080560e; /* 0x80560e */
extern undefined2 DAT_00805610; /* 0x805610 */
extern undefined1 DAT_00805651; /* 0x805651 */
extern undefined1 DAT_00805654; /* 0x805654 */
extern undefined1 DAT_00805656; /* 0x805656 */
extern undefined1 DAT_00805657; /* 0x805657 */
extern undefined1 DAT_00805661; /* 0x805661 */
extern undefined1 DAT_00805665; /* 0x805665 */
extern undefined1 DAT_00805668; /* 0x805668 */
extern undefined1 DAT_0080566a; /* 0x80566a */
extern undefined1 DAT_0080566b; /* 0x80566b */
extern undefined1 DAT_0080566e; /* 0x80566e */
extern undefined1 DAT_0080566f; /* 0x80566f */
extern undefined1 DAT_00805673; /* 0x805673 */
extern undefined1 DAT_00805677; /* 0x805677 */
extern undefined1 DAT_00805684; /* 0x805684 */
extern undefined1 DAT_00805685; /* 0x805685 */
extern undefined1 DAT_00805689; /* 0x805689 */
extern undefined1 DAT_0080568a; /* 0x80568a */
extern undefined1 DAT_0080568e; /* 0x80568e */
extern undefined1 DAT_0080568f; /* 0x80568f */
extern undefined1 DAT_00805693; /* 0x805693 */
extern undefined1 DAT_00805694; /* 0x805694 */
extern undefined1 DAT_0080569c; /* 0x80569c */
extern byte fan_request; /* 0x8056a1 [verified] % */
extern undefined1 DAT_008056a2; /* 0x8056a2 */
extern undefined1 DAT_008056a3; /* 0x8056a3 */
extern undefined1 DAT_008056a4; /* 0x8056a4 */
extern undefined1 DAT_008056a5; /* 0x8056a5 */
extern undefined1 DAT_008056a6; /* 0x8056a6 */
extern undefined1 DAT_008056a7; /* 0x8056a7 */
extern undefined1 DAT_008056a8; /* 0x8056a8 */
extern undefined1 DAT_008056a9; /* 0x8056a9 */
extern undefined1 DAT_008056aa; /* 0x8056aa */
extern undefined1 DAT_008056ab; /* 0x8056ab */
extern undefined1 DAT_008056ac; /* 0x8056ac */
extern undefined1 DAT_008056ae; /* 0x8056ae */
extern undefined1 DAT_008056af; /* 0x8056af */
extern undefined1 DAT_008056b0; /* 0x8056b0 */
extern undefined1 DAT_008056b1; /* 0x8056b1 */
extern undefined1 DAT_008056b2; /* 0x8056b2 */
extern undefined1 DAT_008056b3; /* 0x8056b3 */
extern undefined1 DAT_008056b4; /* 0x8056b4 */
extern undefined1 DAT_008056b5; /* 0x8056b5 */
extern undefined1 DAT_008056b6; /* 0x8056b6 */
extern undefined1 DAT_008056b7; /* 0x8056b7 */
extern undefined1 DAT_008056b8; /* 0x8056b8 */
extern undefined1 DAT_008056b9; /* 0x8056b9 */
extern undefined1 DAT_008056ba; /* 0x8056ba */
extern undefined1 DAT_008056bb; /* 0x8056bb */
extern undefined1 DAT_008056bc; /* 0x8056bc */
extern undefined1 DAT_008056bd; /* 0x8056bd */
extern sbyte sensor_fault_cap_active; /* 0x8056be [verified] */
extern undefined1 DAT_008056bf; /* 0x8056bf */
extern undefined1 DAT_008056c0; /* 0x8056c0 */
extern undefined1 DAT_008056cb; /* 0x8056cb */
extern undefined1 DAT_008056cc; /* 0x8056cc */
extern undefined1 DAT_008056cd; /* 0x8056cd */
extern undefined1 DAT_008056ce; /* 0x8056ce */
extern undefined1 DAT_008056cf; /* 0x8056cf */
extern undefined1 DAT_008056d0; /* 0x8056d0 */
extern undefined1 DAT_008056d1; /* 0x8056d1 */
extern undefined1 DAT_008056d2; /* 0x8056d2 */
extern undefined1 DAT_008056d3; /* 0x8056d3 */
extern undefined1 DAT_008056d4; /* 0x8056d4 */
extern undefined1 DAT_008056e1; /* 0x8056e1 */
extern undefined1 DAT_008056e2; /* 0x8056e2 */
extern undefined1 DAT_008056e3; /* 0x8056e3 */
extern undefined1 DAT_008056e4; /* 0x8056e4 */
extern undefined1 DAT_008056e5; /* 0x8056e5 */
extern undefined1 DAT_008056e6; /* 0x8056e6 */
extern undefined1 DAT_008056f7; /* 0x8056f7 */
extern undefined1 DAT_008056fa; /* 0x8056fa */
extern undefined1 DAT_008056fc; /* 0x8056fc */
extern undefined1 DAT_00805708; /* 0x805708 */
extern sbyte high_soc_forced_discharge; /* 0x805709 [verified] */
extern undefined1 DAT_0080570a; /* 0x80570a */
extern sbyte regen_block; /* 0x80570b [verified] the only thing that moves the 0x261 limits off +/-100 Nm */
extern undefined1 DAT_0080570d; /* 0x80570d */
extern undefined1 DAT_00805710; /* 0x805710 */
extern undefined1 DAT_00805711; /* 0x805711 */
extern undefined1 DAT_00805712; /* 0x805712 */
extern undefined1 DAT_00805713; /* 0x805713 */
extern undefined1 DAT_00805714; /* 0x805714 */
extern undefined1 DAT_00805715; /* 0x805715 */
extern undefined1 DAT_00805716; /* 0x805716 */
extern undefined1 DAT_00805717; /* 0x805717 */
extern undefined1 DAT_00805718; /* 0x805718 */
extern undefined1 DAT_00805719; /* 0x805719 */
extern undefined1 DAT_0080571a; /* 0x80571a */
extern undefined1 DAT_0080571b; /* 0x80571b */
extern undefined1 DAT_0080571c; /* 0x80571c */
extern undefined1 DAT_0080571d; /* 0x80571d */
extern undefined1 DAT_0080571e; /* 0x80571e */
extern undefined1 DAT_0080571f; /* 0x80571f */
extern undefined1 DAT_0080572c; /* 0x80572c */
extern undefined1 DAT_0080572d; /* 0x80572d */
extern undefined1 DAT_0080572e; /* 0x80572e */
extern undefined1 DAT_0080572f; /* 0x80572f */
extern undefined1 DAT_00805730; /* 0x805730 */
extern undefined1 DAT_00805734; /* 0x805734 */
extern undefined1 DAT_0080573e; /* 0x80573e */
extern undefined1 DAT_0080573f; /* 0x80573f */
extern undefined1 DAT_00805748; /* 0x805748 */
extern undefined1 DAT_00805749; /* 0x805749 */
extern undefined1 DAT_0080574a; /* 0x80574a */
extern undefined1 DAT_0080574b; /* 0x80574b */
extern undefined1 DAT_0080574c; /* 0x80574c */
extern undefined1 DAT_0080574d; /* 0x80574d */
extern undefined1 DAT_0080574e; /* 0x80574e */
extern undefined1 DAT_0080574f; /* 0x80574f */
extern undefined1 DAT_0080575e; /* 0x80575e */
extern byte battery_heat_level; /* 0x80575f [verified] 0 normal, 1 hold, 2 reduce */
extern undefined1 DAT_00805760; /* 0x805760 */
extern undefined1 DAT_00805761; /* 0x805761 */
extern undefined1 DAT_00805762; /* 0x805762 */
extern undefined1 DAT_00805763; /* 0x805763 */
extern byte pack_undervoltage; /* 0x805764 [verified] 0 no, 1 recovering, 2 yes */
extern undefined1 DAT_00805765; /* 0x805765 */
extern byte pack_overvoltage; /* 0x805766 [verified] 0 no, 1 recovering, 2 yes */
extern undefined1 DAT_00805767; /* 0x805767 */
extern byte block_imbalance; /* 0x805768 [verified] 0 no, 1 recovering, 2 yes */
extern undefined1 DAT_00805769; /* 0x805769 */
extern byte block_overvoltage; /* 0x80576a [verified] 0 no, 1 recovering, 2 yes */
extern undefined1 DAT_0080576b; /* 0x80576b */
extern byte block_undervoltage; /* 0x80576c [verified] 0 no, 1 recovering, 2 yes */
extern undefined1 DAT_0080576d; /* 0x80576d */
extern undefined1 DAT_0080576e; /* 0x80576e */
extern undefined1 DAT_0080576f; /* 0x80576f */
extern undefined1 DAT_00805770; /* 0x805770 */
extern undefined1 DAT_00805771; /* 0x805771 */
extern undefined1 DAT_00805772; /* 0x805772 */
extern undefined1 DAT_00805773; /* 0x805773 */
extern undefined1 DAT_00805774; /* 0x805774 */
extern undefined1 DAT_00805775; /* 0x805775 */
extern undefined1 DAT_00805778; /* 0x805778 */
extern undefined1 DAT_0080577a; /* 0x80577a */
extern undefined1 DAT_0080577b; /* 0x80577b */
extern undefined1 DAT_0080577c; /* 0x80577c */
extern undefined1 DAT_0080577d; /* 0x80577d */
extern undefined1 DAT_0080577e; /* 0x80577e */
extern undefined1 DAT_0080577f; /* 0x80577f */
extern undefined1 DAT_00805780; /* 0x805780 */
extern undefined1 DAT_00805781; /* 0x805781 */
extern undefined1 DAT_00805788; /* 0x805788 */
extern undefined1 DAT_00805789; /* 0x805789 */
extern sbyte regen_block_active; /* 0x80578f [verified] */
extern undefined1 DAT_00805790; /* 0x805790 */
extern undefined1 DAT_00805791; /* 0x805791 */
extern undefined1 DAT_00805792; /* 0x805792 */
extern undefined1 DAT_00805793; /* 0x805793 */
extern undefined1 DAT_00805794; /* 0x805794 */
extern undefined1 DAT_00805795; /* 0x805795 */
extern undefined1 DAT_00805796; /* 0x805796 */
extern undefined1 DAT_00805797; /* 0x805797 */
extern undefined1 DAT_00805798; /* 0x805798 */
extern undefined1 DAT_00805799; /* 0x805799 */
extern undefined1 DAT_0080579a; /* 0x80579a */
extern undefined1 DAT_0080579b; /* 0x80579b */
extern undefined1 DAT_0080579c; /* 0x80579c */
extern undefined1 DAT_0080579d; /* 0x80579d */
extern undefined1 DAT_0080579e; /* 0x80579e */
extern sbyte soc_corrected_at_full_inf; /* 0x80579f [inferred] */
extern byte soc_current_zone; /* 0x8057a0 [verified] 1 rest, 2 and 4 discharge, 3 and 5 charge */
extern undefined1 DAT_008057a1; /* 0x8057a1 */
extern undefined1 DAT_008057a2; /* 0x8057a2 */
extern sbyte soc_corrected_at_empty_inf; /* 0x8057a3 [inferred] */
extern undefined1 DAT_008057a4; /* 0x8057a4 */
extern undefined1 DAT_008057a5; /* 0x8057a5 */
extern undefined1 DAT_008057a6; /* 0x8057a6 */
extern undefined1 DAT_008057a7; /* 0x8057a7 */
extern undefined1 DAT_008057a8; /* 0x8057a8 */
extern undefined1 DAT_008057d1; /* 0x8057d1 */
extern undefined1 DAT_008057d2; /* 0x8057d2 */
extern undefined1 DAT_008057d3; /* 0x8057d3 */
extern undefined1 DAT_008057d4; /* 0x8057d4 */
extern undefined1 DAT_008057d5; /* 0x8057d5 */
extern undefined1 DAT_008057d6; /* 0x8057d6 */
extern undefined1 DAT_008057d7; /* 0x8057d7 */
extern undefined1 DAT_008057d9; /* 0x8057d9 */
extern undefined1 DAT_008057da; /* 0x8057da */
extern undefined1 DAT_008057db; /* 0x8057db */
extern sbyte soc_detected_full; /* 0x8057e8 [verified] */
extern undefined1 DAT_008057e9; /* 0x8057e9 */
extern sbyte soc_detected_full_power; /* 0x8057ea [verified] */
extern sbyte soc_detected_full_overvoltage; /* 0x8057eb [verified] */
extern sbyte soc_detected_empty; /* 0x8057ec [verified] */
extern undefined1 DAT_008057ed; /* 0x8057ed */
extern sbyte soc_detected_empty_power; /* 0x8057ee [verified] */
extern undefined1 DAT_008057ef; /* 0x8057ef */
extern undefined1 DAT_008057f0; /* 0x8057f0 */
extern undefined1 DAT_008057f1; /* 0x8057f1 */
extern undefined1 DAT_008057f2; /* 0x8057f2 */
extern undefined1 DAT_008057f3; /* 0x8057f3 */
extern undefined1 DAT_008057f4; /* 0x8057f4 */
extern undefined1 DAT_00805921; /* 0x805921 */
extern undefined1 DAT_00805922; /* 0x805922 */
extern undefined1 DAT_00805923; /* 0x805923 */
extern undefined1 DAT_00805924; /* 0x805924 */
extern undefined1 DAT_00805925; /* 0x805925 */
extern undefined1 DAT_00805926; /* 0x805926 */
extern undefined1 DAT_00805927; /* 0x805927 */
extern undefined1 DAT_0080592a; /* 0x80592a */
extern undefined1 DAT_0080592b; /* 0x80592b */
extern undefined1 DAT_0080592c; /* 0x80592c */
extern undefined1 DAT_0080592d; /* 0x80592d */
extern undefined1 DAT_0080592e; /* 0x80592e */
extern undefined1 DAT_00805933; /* 0x805933 */
extern undefined1 DAT_00805934; /* 0x805934 */
extern undefined1 DAT_00805935; /* 0x805935 */
extern undefined1 DAT_00805936; /* 0x805936 */
extern undefined1 DAT_00805937; /* 0x805937 */
extern undefined1 DAT_00805938; /* 0x805938 */
extern sbyte limits_to_zero; /* 0x805939 [verified] set in state 4 */
extern undefined1 DAT_0080593a; /* 0x80593a */
extern byte battery_state; /* 0x80593b [verified] 0 to 6 */
extern sbyte state_fault_request; /* 0x80593c [verified] */
extern sbyte state_battery_ready_inf; /* 0x80593d [inferred] */
extern sbyte state_ignition_on_inf; /* 0x80593e [inferred] */
extern undefined1 DAT_00805940; /* 0x805940 */
extern undefined1 DAT_00805941; /* 0x805941 */
extern undefined1 DAT_00805942; /* 0x805942 */
extern undefined1 DAT_00805943; /* 0x805943 */
extern undefined1 DAT_00805944; /* 0x805944 */
extern undefined1 DAT_00805945; /* 0x805945 */
extern undefined1 DAT_00805946; /* 0x805946 */
extern byte uds_reply_inf[256]; /* 0x805947 [inferred] the buffer is longer */
extern undefined1 DAT_00806958; /* 0x806958 */
extern byte uds_service; /* 0x806959 [verified] */
extern undefined1 DAT_00807958; /* 0x807958 */
extern undefined1 DAT_0080795a; /* 0x80795a */
extern undefined2 DAT_00807978; /* 0x807978 */
extern undefined2 DAT_0080797a; /* 0x80797a */
extern undefined2 DAT_0080797c; /* 0x80797c */
extern undefined2 DAT_0080797e; /* 0x80797e */
extern undefined2 DAT_00807980; /* 0x807980 */
extern undefined2 DAT_00807982; /* 0x807982 */
extern undefined2 DAT_008079a4; /* 0x8079a4 */
extern undefined2 DAT_008079a8; /* 0x8079a8 */
extern undefined2 DAT_008079ac; /* 0x8079ac */
extern undefined2 DAT_008079e8; /* 0x8079e8 */
extern undefined1 DAT_008079f8; /* 0x8079f8 */
extern undefined1 DAT_008079fd; /* 0x8079fd */
extern undefined1 DAT_00807a01; /* 0x807a01 */
extern undefined1 DAT_00807a1c; /* 0x807a1c */
extern undefined1 DAT_00807a21; /* 0x807a21 */
extern short rx111_dc_volts; /* 0x807a38 [verified] 0.01 V */
extern undefined2 DAT_00807a3c; /* 0x807a3c */
extern short adc_battery_current_low; /* 0x807a3e [verified] 0.01 A, low range */
extern short adc_battery_current_high; /* 0x807a40 [verified] 0.01 A, high range */
extern short adc_battery_current; /* 0x807a42 [verified] 0.01 A */
extern short supply_12v_inf; /* 0x807a46 [inferred] 0.01 V */
extern ushort tx166_sustained_discharge; /* 0x807a48 [verified] W */
extern ushort tx169_power; /* 0x807a4a [verified] W */
extern ushort tx169_discharge_target; /* 0x807a4c [verified] W */
extern ushort tx169_charge_target; /* 0x807a4e [verified] W */
extern ushort tx179_discharge_limit; /* 0x807a50 [verified] W */
extern ushort tx179_charge_limit; /* 0x807a52 [verified] W */
extern short tx231_soc; /* 0x807a54 [verified] 0.01 % */
extern ushort tx231_dcdc_power; /* 0x807a56 [verified] W */
extern ushort tx261_torque_max; /* 0x807a58 [verified] 0.02 Nm */
extern ushort tx261_torque_min; /* 0x807a5a [verified] 0.02 Nm */
extern short tx307_usable_soc_width; /* 0x807a5c [verified] 0.01 % */
extern ushort tx307_soc; /* 0x807a5e [verified] 0.01 % */
extern short tx307_temperature; /* 0x807a60 [verified] 0.1 degC */
extern undefined2 DAT_00807b12; /* 0x807b12 */
extern short rx111_rpm; /* 0x807b14 [verified] */
extern short rx19c_dc_current; /* 0x807b16 [verified] 0.01 A */
extern short rx19c_temperature_inf; /* 0x807b18 [inferred] 0.1 degC */
extern undefined2 DAT_00807b1a; /* 0x807b1a */
extern short rx115_torque_request; /* 0x807b1c [verified] 0.02 Nm */
extern short rx158_speed_kmh; /* 0x807b1e [verified] km/h */
extern undefined2 DAT_00807b20; /* 0x807b20 */
extern ushort rx158_speed; /* 0x807b22 [verified] 0.01 km/h */
extern undefined2 DAT_00807b24; /* 0x807b24 */
extern undefined2 DAT_00807b26; /* 0x807b26 */
extern undefined2 DAT_00807b28; /* 0x807b28 */
extern undefined2 DAT_00807b2a; /* 0x807b2a */
extern undefined2 DAT_00807b2c; /* 0x807b2c */
extern undefined2 DAT_00807b2e; /* 0x807b2e */
extern undefined2 DAT_00807b30; /* 0x807b30 */
extern undefined2 DAT_00807b34; /* 0x807b34 */
extern ushort block_v_raw[7]; /* 0x807b36 [verified] 0.01 V */
extern undefined2 DAT_00807b74; /* 0x807b74 */
extern undefined2 DAT_00807b76; /* 0x807b76 */
extern undefined2 DAT_00807b78; /* 0x807b78 */
extern undefined2 DAT_00807b7a; /* 0x807b7a */
extern undefined2 DAT_00807b82; /* 0x807b82 */
extern undefined2 DAT_00807b84; /* 0x807b84 */
extern undefined2 DAT_00807b86; /* 0x807b86 */
extern undefined2 DAT_00807b88; /* 0x807b88 */
extern undefined1 DAT_00807c48; /* 0x807c48 */
extern undefined1 DAT_00807c4b; /* 0x807c4b */
extern byte rx115_status; /* 0x807c4c [verified] */
extern undefined1 DAT_00807c4d; /* 0x807c4d */
extern undefined1 DAT_00807c4e; /* 0x807c4e */
extern byte rx111_status; /* 0x807c4f [verified] */
extern undefined1 DAT_00807c6b; /* 0x807c6b */
extern undefined1 DAT_00807c6c; /* 0x807c6c */
extern byte dtc_state[208]; /* 0x807c70 [verified] 4 bytes per fault */
extern undefined1 DAT_00807dae; /* 0x807dae */
extern undefined1 DAT_00807daf; /* 0x807daf */
extern undefined1 DAT_00807db0; /* 0x807db0 */
extern undefined1 DAT_00807db4; /* 0x807db4 */
extern undefined1 DAT_00807db5; /* 0x807db5 */
extern undefined1 DAT_00807db9; /* 0x807db9 */
extern undefined1 DAT_00807dbc; /* 0x807dbc */
extern byte rx143_bytes[8]; /* 0x807dbd [verified] */
extern undefined1 DAT_00807dc5; /* 0x807dc5 */
extern undefined1 DAT_00807dc6; /* 0x807dc6 */
extern undefined1 DAT_00807dc7; /* 0x807dc7 */
extern undefined1 DAT_00807dc8; /* 0x807dc8 */
extern undefined1 DAT_00807dc9; /* 0x807dc9 */
extern undefined1 DAT_00807dca; /* 0x807dca */
extern byte rx111_bytes[8]; /* 0x807dcb [verified] */
extern undefined1 DAT_00807dd3; /* 0x807dd3 */
extern byte rx115_bytes[8]; /* 0x807dd4 [verified] */
extern byte rx141_bytes[8]; /* 0x807ddc [verified] */
extern undefined1 DAT_00807de4; /* 0x807de4 */
extern undefined1 DAT_00807de5; /* 0x807de5 */
extern undefined1 DAT_00807de6; /* 0x807de6 */
extern undefined1 DAT_00807de7; /* 0x807de7 */
extern undefined1 DAT_00807de8; /* 0x807de8 */
extern undefined1 DAT_00807de9; /* 0x807de9 */
extern undefined1 DAT_00807dea; /* 0x807dea */
extern undefined1 DAT_00807deb; /* 0x807deb */
extern undefined1 DAT_00807dec; /* 0x807dec */
extern undefined1 DAT_00807ded; /* 0x807ded */
extern undefined1 DAT_00807dee; /* 0x807dee */
extern undefined1 DAT_00807def; /* 0x807def */
extern undefined1 DAT_00807df0; /* 0x807df0 */
extern undefined1 DAT_00807df1; /* 0x807df1 */
extern byte tx179_state; /* 0x807df2 [verified] */
extern undefined1 DAT_00807df3; /* 0x807df3 */
extern byte rx17d_bytes[8]; /* 0x807df4 [verified] */
extern undefined1 DAT_00807dfc; /* 0x807dfc */
extern undefined1 DAT_00807dfd; /* 0x807dfd */
extern undefined1 DAT_00807dfe; /* 0x807dfe */
extern undefined1 DAT_00807dff; /* 0x807dff */
extern undefined1 DAT_00807e00; /* 0x807e00 */
extern undefined1 DAT_00807e01; /* 0x807e01 */
extern undefined1 DAT_00807e02; /* 0x807e02 */
extern undefined1 DAT_00807e03; /* 0x807e03 */
extern undefined1 DAT_00807e04; /* 0x807e04 */
extern undefined1 DAT_00807e05; /* 0x807e05 */
extern undefined1 DAT_00807e06; /* 0x807e06 */
extern undefined1 DAT_00807e07; /* 0x807e07 */
extern undefined1 DAT_00807e08; /* 0x807e08 */
extern undefined1 DAT_00807e09; /* 0x807e09 */
extern undefined1 DAT_00807e0a; /* 0x807e0a */
extern undefined1 DAT_00807e0b; /* 0x807e0b */
extern undefined1 DAT_00807e0c; /* 0x807e0c */
extern byte rx318_bytes[8]; /* 0x807e0d [verified] */
extern undefined1 DAT_00807e1e; /* 0x807e1e */
extern undefined1 DAT_00807e23; /* 0x807e23 */
extern undefined1 DAT_00807e28; /* 0x807e28 */
extern undefined1 DAT_00807e47; /* 0x807e47 */
extern sbyte dtc_active_flags[52]; /* 0x807e4c [verified] */
extern undefined1 DAT_00807e9a; /* 0x807e9a */
extern undefined1 DAT_00807e9b; /* 0x807e9b */
extern undefined1 DAT_00807e9c; /* 0x807e9c */
extern undefined1 DAT_00807f0f; /* 0x807f0f */
extern undefined1 DAT_00807f1c; /* 0x807f1c */
extern undefined1 DAT_00807f51; /* 0x807f51 */
extern undefined1 DAT_00807f52; /* 0x807f52 */
extern undefined1 DAT_00807f7a; /* 0x807f7a */
extern undefined1 DAT_00807f7b; /* 0x807f7b */
extern undefined1 DAT_00807f7c; /* 0x807f7c */
extern undefined1 DAT_00807f7d; /* 0x807f7d */
extern undefined1 DAT_00807f7e; /* 0x807f7e */
extern undefined1 DAT_00807f7f; /* 0x807f7f */
extern undefined1 DAT_00807f80; /* 0x807f80 */
extern undefined1 DAT_00807f81; /* 0x807f81 */
extern undefined1 DAT_00807f82; /* 0x807f82 */
extern undefined1 DAT_00807f83; /* 0x807f83 */
extern undefined1 DAT_00807f84; /* 0x807f84 */
extern undefined1 DAT_00807f85; /* 0x807f85 */
extern undefined1 DAT_00807f88; /* 0x807f88 */
extern undefined1 DAT_00807f89; /* 0x807f89 */
extern byte rx111_state; /* 0x807f8a [verified] */
extern undefined1 DAT_00807f8b; /* 0x807f8b */
extern undefined1 DAT_00807f8c; /* 0x807f8c */
extern byte rx115_b6; /* 0x807f8d [verified] */
extern byte rx115_mode; /* 0x807f8e [verified] */
extern undefined1 DAT_00807f8f; /* 0x807f8f */
extern undefined1 DAT_00807f90; /* 0x807f90 */
extern undefined1 DAT_00807f91; /* 0x807f91 */
extern undefined1 DAT_00807f92; /* 0x807f92 */
extern undefined1 DAT_00807f93; /* 0x807f93 */
extern undefined1 DAT_00807f94; /* 0x807f94 */
extern undefined1 DAT_00807f95; /* 0x807f95 */
extern undefined1 DAT_00807f96; /* 0x807f96 */
extern undefined1 DAT_00807f97; /* 0x807f97 */
extern undefined1 DAT_00807f98; /* 0x807f98 */
extern undefined1 DAT_00807f99; /* 0x807f99 */
extern undefined1 DAT_00807f9a; /* 0x807f9a */
extern undefined1 DAT_00807f9b; /* 0x807f9b */
extern undefined1 DAT_00807f9c; /* 0x807f9c */
extern undefined1 DAT_00807f9d; /* 0x807f9d */
extern undefined1 DAT_00807f9e; /* 0x807f9e */
extern undefined1 DAT_00807f9f; /* 0x807f9f */
extern undefined1 DAT_00807fa1; /* 0x807fa1 */
extern undefined1 DAT_00807fa2; /* 0x807fa2 */
extern undefined1 DAT_00807fa3; /* 0x807fa3 */
extern undefined1 DAT_00807fa4; /* 0x807fa4 */
extern undefined1 DAT_00807fa5; /* 0x807fa5 */
extern undefined1 DAT_00807fa6; /* 0x807fa6 */
extern undefined1 DAT_00807fa7; /* 0x807fa7 */
extern undefined1 DAT_00807fa8; /* 0x807fa8 */
extern undefined1 DAT_00807fa9; /* 0x807fa9 */
extern byte to_mcm_frames[40]; /* 0x807faa [verified] 0x115, 0x17D, 0x318, 0x179, 8 bytes each */
extern undefined1 DAT_00807fe9; /* 0x807fe9 */
extern undefined1 DAT_00807fec; /* 0x807fec */
extern sbyte block_count; /* 0x807fed [verified] */
extern undefined1 DAT_00807fee; /* 0x807fee */
extern undefined1 DAT_00807fef; /* 0x807fef */
extern undefined1 DAT_00807ff1; /* 0x807ff1 */
extern byte block_order[20]; /* 0x80800d [verified] */
extern undefined1 DAT_00808022; /* 0x808022 */
extern undefined1 DAT_00808023; /* 0x808023 */
extern byte block_v_frame[24]; /* 0x808024 [verified] */
extern undefined1 DAT_00808209; /* 0x808209 */
extern undefined1 DAT_0080823e; /* 0x80823e */
extern undefined2 DAT_00808374; /* 0x808374 */
extern undefined2 DAT_00808378; /* 0x808378 */
extern undefined2 DAT_0080837a; /* 0x80837a */
extern undefined2 DAT_0080837c; /* 0x80837c */
extern undefined2 DAT_0080837e; /* 0x80837e */
extern undefined2 DAT_00808380; /* 0x808380 */
extern undefined2 DAT_0080839c; /* 0x80839c */
extern undefined2 DAT_008083a8; /* 0x8083a8 */
extern undefined2 DAT_0080844e; /* 0x80844e */
extern undefined2 DAT_00808454; /* 0x808454 */
extern undefined2 DAT_00808470; /* 0x808470 */
extern undefined2 DAT_00808472; /* 0x808472 */
extern undefined2 DAT_00808474; /* 0x808474 */
extern undefined2 DAT_00808476; /* 0x808476 */
extern undefined2 DAT_00808478; /* 0x808478 */
extern undefined1 DAT_008084a0; /* 0x8084a0 */
extern undefined1 DAT_008084a1; /* 0x8084a1 */
extern undefined2 DAT_008085a8; /* 0x8085a8 */
extern undefined1 DAT_008085aa; /* 0x8085aa */
extern undefined1 DAT_00808638; /* 0x808638 */
extern undefined1 DAT_00808650; /* 0x808650 */
extern undefined1 DAT_00808651; /* 0x808651 */
extern undefined1 DAT_00808769; /* 0x808769 */
extern undefined1 DAT_0080876b; /* 0x80876b */
extern undefined1 DAT_0080880d; /* 0x80880d */
extern undefined1 DAT_0080880e; /* 0x80880e */
extern undefined1 DAT_00808810; /* 0x808810 */
extern undefined4 DAT_00808d70; /* 0x808d70 */
extern undefined4 DAT_00808d84; /* 0x808d84 */
extern int charge_since_correction; /* 0x808d88 [verified] 0.01 A s */
extern undefined4 DAT_00808d8c; /* 0x808d8c */
extern int soc_charge; /* 0x808d90 [verified] 0.01 A s, 1170000 = 100 % */
extern undefined4 DAT_00808d94; /* 0x808d94 */
extern undefined4 DAT_00808d98; /* 0x808d98 */
extern undefined2 DAT_00808da8; /* 0x808da8 */
extern undefined2 DAT_00808daa; /* 0x808daa */
extern short usable_soc_width_inf; /* 0x808dde [inferred] 0.01 % */
extern short soc_since_correction; /* 0x808de0 [verified] 0.01 % */
extern undefined2 DAT_00808de2; /* 0x808de2 */
extern undefined2 DAT_00808de4; /* 0x808de4 */
extern short soc; /* 0x808de6 [verified] 0.01 % */
extern undefined2 DAT_00808de8; /* 0x808de8 */
extern undefined2 DAT_00808dea; /* 0x808dea */
extern undefined2 DAT_00808dec; /* 0x808dec */
extern undefined2 DAT_00808dee; /* 0x808dee */
extern short usable_soc_width_out; /* 0x808e20 [verified] 0.01 %, 0x307 B0 */
extern short soc_display; /* 0x808e22 [verified] 0.01 %, 0x307 B2-3 */
extern undefined2 DAT_00808e24; /* 0x808e24 */
extern undefined2 DAT_00808e2a; /* 0x808e2a */
extern undefined1 DAT_00808e98; /* 0x808e98 */
extern undefined1 DAT_00808e9a; /* 0x808e9a */
extern sbyte full_soc_range_inf; /* 0x808e9d [inferred] */
extern byte soc_state; /* 0x808e9e [verified] 0 to 9 */
extern sbyte soc_above_window_ok_inf; /* 0x808e9f [inferred] */
extern sbyte soc_below_window_ok_inf; /* 0x808ea0 [inferred] */
extern undefined1 DAT_00808ea1; /* 0x808ea1 */
extern undefined1 DAT_00808ea2; /* 0x808ea2 */
extern undefined1 DAT_00808ea3; /* 0x808ea3 */
extern undefined1 DAT_00808ea4; /* 0x808ea4 */
extern undefined1 DAT_00808ea5; /* 0x808ea5 */
extern undefined1 DAT_00808ea6; /* 0x808ea6 */
extern undefined1 DAT_00808ea7; /* 0x808ea7 */
extern undefined1 DAT_00808ea8; /* 0x808ea8 */
extern undefined1 DAT_00808ea9; /* 0x808ea9 */
extern undefined1 DAT_00808eaa; /* 0x808eaa */
extern undefined1 DAT_00808eab; /* 0x808eab */
extern undefined1 DAT_00808eac; /* 0x808eac */
extern undefined1 DAT_00808ead; /* 0x808ead */
extern undefined1 DAT_00808eae; /* 0x808eae */
extern undefined2 DAT_00808eec; /* 0x808eec */
extern undefined2 DAT_00808eee; /* 0x808eee */
extern undefined2 DAT_00808f20; /* 0x808f20 */
extern undefined1 DAT_00809774; /* 0x809774 */
extern undefined1 DAT_00809776; /* 0x809776 */
extern undefined1 DAT_0080977a; /* 0x80977a */
extern undefined2 DAT_00809780; /* 0x809780 */
extern undefined1 DAT_00809782; /* 0x809782 */
extern map2d map2d_105f0; /* 0x105f0 */
extern map2d map2d_105dc; /* 0x105dc */
extern map2d map2d_1058c; /* 0x1058c */
extern map1d map1d_1028c; /* 0x1028c */
extern map1d map1d_1025c; /* 0x1025c */
extern map2d map2d_105a0; /* 0x105a0 */
extern map2d map2d_104d0; /* 0x104d0 */
extern map1d map1d_1062c; /* 0x1062c */
extern map2d map2d_10564; /* 0x10564 */
extern map1d map1d_10244; /* 0x10244 */
extern map1d map1d_104c4; /* 0x104c4 */
extern map2d map2d_105c8; /* 0x105c8 */
extern map1d map1d_1022c; /* 0x1022c */
extern map1d map1d_10208; /* 0x10208 */
extern map1d map1d_10274; /* 0x10274 */
extern map2d map2d_10618; /* 0x10618 */
extern map2d map2d_105b4; /* 0x105b4 */
extern map2d map2d_10604; /* 0x10604 */
extern map2d map2d_10578; /* 0x10578 */
extern map1d map1d_102a4; /* 0x102a4 */
extern undefined DAT_0001316c;
extern undefined DAT_00013194;
extern undefined DAT_00013882;
extern undefined DAT_000138aa;
extern undefined DAT_00013d58;
extern undefined DAT_00013d80;
extern undefined DAT_000151fc;
extern undefined DAT_00015218;
extern undefined DAT_00015234;
extern undefined DAT_00015250;
extern undefined DAT_0001526c;
extern undefined DAT_00015288;
extern undefined DAT_000152a4;
extern undefined DAT_008045f0;
extern undefined DAT_008045fc;
extern undefined DAT_008048bc;
extern undefined DAT_008048c8;
extern undefined DAT_008048d4;
extern undefined DAT_008048e0;
extern undefined DAT_008049a6;
extern undefined DAT_008049ce;
extern undefined DAT_008049f6;
extern undefined DAT_00804a46;
extern undefined DAT_00804a98;
extern undefined DAT_00804ac0;
extern undefined DAT_00804ae8;
extern undefined DAT_00804b70;
extern undefined DAT_00804b98;
extern undefined DAT_00804c18;
extern undefined DAT_00804c40;
extern undefined DAT_00804cc0;
extern undefined DAT_00804ce8;
extern undefined DAT_00804d68;
extern undefined DAT_00804d90;
extern undefined DAT_0080515e;
extern undefined DAT_00805186;
extern undefined DAT_008051ae;
extern undefined DAT_008051d6;
extern undefined DAT_008051fe;
extern undefined DAT_00805226;
extern undefined DAT_0080524e;
extern undefined DAT_00805276;
extern undefined DAT_0080529e;
extern undefined DAT_008052c6;
extern undefined DAT_008052ee;
extern undefined DAT_00805316;
extern undefined DAT_0080533e;
extern undefined DAT_00805366;
extern undefined DAT_0080538e;
extern undefined DAT_008053b6;
extern undefined DAT_008053de;
extern undefined DAT_00805406;
extern undefined DAT_0080542e;
extern undefined DAT_00805456;
extern undefined DAT_0080547e;
extern undefined DAT_008054a6;
extern undefined DAT_008054ce;
extern undefined DAT_008054f6;
extern undefined DAT_0080551e;
extern undefined DAT_00805546;
extern undefined DAT_0080556e;
extern undefined DAT_00805596;
extern undefined DAT_008055be;
extern undefined DAT_008055e6;
extern undefined DAT_008056c1;
extern undefined DAT_008056d5;
extern undefined DAT_008056db;
extern undefined DAT_00805782;
extern undefined DAT_008057a9;
extern undefined DAT_008057bd;
extern undefined DAT_008057f5;
extern undefined DAT_00805809;
extern undefined DAT_0080581d;
extern undefined DAT_00805831;
extern undefined DAT_00805845;
extern undefined DAT_00805859;
extern undefined DAT_0080586d;
extern undefined DAT_00805881;
extern undefined DAT_00805895;
extern undefined DAT_008058a9;
extern undefined DAT_008058bd;
extern undefined DAT_008058d1;
extern undefined DAT_008058e5;
extern undefined DAT_008058f9;
extern undefined DAT_0080590d;
extern undefined DAT_00807aab;
extern undefined DAT_00807bf6;
extern undefined DAT_00807e9f;
extern undefined DAT_00807f5a;
extern undefined DAT_00807f68;
extern undefined DAT_00807f78;
extern undefined DAT_00808187;
extern undefined DAT_008081d5;
extern undefined DAT_0080820a;
extern undefined DAT_0080834a;
extern undefined DAT_00808404;
extern undefined DAT_00808420;
extern undefined DAT_008084a8;
extern undefined DAT_008084ae;
extern undefined DAT_00808652;
extern undefined DAT_00808656;
extern undefined DAT_00808df0;
extern undefined LAB_00036890;
extern undefined LAB_0005023c;
extern undefined LAB_00058528;
extern undefined LAB_0005acd0;
extern undefined LAB_0005b1c4;
extern undefined LAB_0005cc8c;

/* Functions */
void FUN_0001586c(void);
void FUN_00015874(byte param_1);
void contactor_state_machine_10ms_inf(undefined4 param_1);
void FUN_00015a50(void);
void FUN_00015e2c(void);
void FUN_0001680c(void);
void FUN_0001683c(void);
int FUN_000168c0(void);
int FUN_000168d4(void);
undefined1 worst_status2(int param_1,int param_2);
undefined1 worst_status3(int param_1,int param_2,int param_3);
void FUN_00016d98(void);
void FUN_00016dc4(uint param_1);
void FUN_00016e08(void);
void FUN_00017044(void);
void FUN_00017090(void);
void dcdc_monitor_10ms_inf(undefined4 param_1);
void dcdc_power_estimate(void);
void FUN_00017554(void);
void FUN_00017690(void);
int get_dcdc_current_inf(char *param_1);
void dcdc_10ms_inf(void);
void FUN_00017b7c(void);
void FUN_00017d48(void);
uint FUN_00017dd8(int param_1,uint param_2,int param_3);
void FUN_00017ec0(void);
void battery_heat_estimate(void);
void FUN_00018540(void);
void FUN_00018a34(void);
void FUN_00018be0(void);
void FUN_00019350(void);
void FUN_0001964c(undefined2 *param_1,undefined1 *param_2);
void FUN_00019664(undefined2 *param_1,undefined1 *param_2);
void FUN_0001967c(void);
void FUN_000199c4(void);
void battery_fan_100ms(void);
void FUN_00019f54(void);
void FUN_0001a4d4(void);
void battery_fan_duty(void);
void battery_fan_level(void);
void fan_level_temperature_spread(void);
void FUN_0001ac3c(void);
void FUN_0001adec(short *param_1,char *param_2);
void usable_capacity_check(void);
void charge_state_check_inf(void);
void current_vs_mcm_check(void);
void over_temperature_check(void);
void temperature_sensor_check(void);
void battery_deterioration_limits_inf(void);
void battery_deterioration_check(void);
void battery_deterioration_voltage_inf(void);
void voltage_vs_mcm_check(void);
void FUN_0001cb98(void);
void current_stuck_check(void);
void FUN_0001cfe8(void);
undefined1 FUN_0001d3ec(void);
void FUN_0001d678(void);
void temperature_fault_power_cap(void);
void FUN_0001daa0(void);
void get_sensor_fault_power_cap(short *param_1,short *param_2,sbyte *param_3);
void FUN_0001dc34(void);
void FUN_0001dc44(void);
void FUN_0001dc5c(void);
void FUN_0001dc78(undefined4 param_1);
void FUN_0001dd14(undefined2 *param_1,undefined1 *param_2);
void get_intake_air_temperature_inf(ushort *param_1,char *param_2);
void discharge_limit_final(void);
void FUN_0001e340(void);
void FUN_0001e4a0(void);
void FUN_0001e5fc(void);
void FUN_0001e6f0(void);
void FUN_0001e6f8(void);
void limits_to_can(int param_1);
void final_limits(undefined4 param_1);
void charge_limit_final(void);
void high_soc_forced_discharge_check(int param_1,int param_2,int param_3);
void torque_limits_to_can(void);
void FUN_0001f0a0(void);
int get_regen_block_flag(void);
void final_limits_10ms(undefined4 param_1);
void calc_inverter_dc_power(void);
int FUN_0001f1c4(void);
int FUN_0001f25c(void);
void FUN_0001f2f4(short *param_1,undefined1 *param_2);
void get_inverter_temperature_inf(short *param_1,char *param_2);
void get_dc_link_voltage(short *param_1,char *param_2);
void FUN_0001f588(void);
void filter_battery_current(void);
void calc_battery_power(void);
void assign_block_temperatures(void);
void battery_temperature_min_max(void);
void filter_block_voltages(void);
void pack_voltage_min_max(void);
void FUN_000204e4(void);
void read_temperature_sensors(void);
void FUN_00020764(void);
void get_battery_current(short *param_1,undefined1 *param_2);
void get_battery_current_filtered(short *param_1,undefined1 *param_2);
void get_battery_power(short *param_1,undefined1 *param_2);
void get_battery_power_filtered(short *param_1,undefined1 *param_2);
void get_block_temperatures(int param_1,undefined1 *param_2);
void get_temperatures_slow(short *param_1,short *param_2,undefined1 *param_3);
void FUN_0002082c(int param_1,undefined1 *param_2);
void get_temperature_spread(short *param_1,undefined1 *param_2);
void get_temperature_max(short *param_1,undefined1 *param_2);
void get_temperature_min(short *param_1,undefined1 *param_2);
void get_pack_voltage(short *param_1,undefined1 *param_2);
void get_block_voltages(int param_1,undefined1 *param_2);
void get_group_voltage_spread(int param_1,int param_2,undefined1 *param_3);
void get_block_voltage_max(short *param_1,undefined1 *param_2);
void get_block_voltage_min(short *param_1,undefined1 *param_2);
void pack_measurements_10ms(void);
void FUN_000209bc(void);
int FUN_00020c68(void);
int FUN_00020fc4(void);
int FUN_00021058(void);
void get_torque_request(short *param_1,char *param_2);
void get_0x115_b6(byte *param_1,char *param_2);
void get_ima_mode(byte *param_1,char *param_2);
void get_vehicle_speed(short *param_1,char *param_2);
int FUN_0002177c(void);
int FUN_00021824(void);
int FUN_000218b8(void);
int FUN_00021990(void);
int FUN_00021a2c(void);
void get_inverter_dc_current(short *param_1,char *param_2);
void get_motor_speed(short *param_1,char *param_2);
undefined4 FUN_00021f84(undefined1 *param_1);
void report_monitor_done(int param_1,undefined1 param_2,undefined1 param_3);
void FUN_000228a0(void);
void FUN_00022ba0(void);
void FUN_00022d08(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined2 *param_4,undefined2 *param_5,undefined2 *param_6,undefined2 *param_7,undefined1 *param_8);
void temperature_history_value_inf(void);
void FUN_00023108(void);
void battery_history_10ms(void);
void discharge_limit_overheat(void);
void charge_limit_overheat(void);
void discharge_limit_maps(void);
void charge_limit_maps(void);
void discharge_limit_pack_undervoltage(void);
void charge_limit_pack_overvoltage(void);
void discharge_limit_block_imbalance(void);
void charge_limit_block_overvoltage(void);
void discharge_limit_block_undervoltage(void);
void block_voltage_upper_limit(void);
void block_voltage_lower_limit(void);
void discharge_limit_combine(void);
void discharge_limit_peak_timer(void);
void charge_limit_peak_timer(void);
void discharge_limit_hold_request_inf(void);
void FUN_00025814(void);
void battery_heat_state(void);
void FUN_00025b6c(void);
void low_voltage_cutoff_flag_inf(void);
void limit_reason_flags(void);
void charge_limit_combine(void);
void discharge_limit_low_block_voltage(void);
void discharge_limit_peak_timer_unheated(void);
void charge_limit_peak_timer_unheated(void);
void pack_undervoltage_check(void);
void pack_overvoltage_check(void);
void discharge_limit_undervoltage(void);
void block_imbalance_check(void);
void block_overvoltage_check(void);
void block_undervoltage_check(void);
void charge_limit_overvoltage(void);
int get_sustained_discharge_limit(void);
int get_discharge_limit(void);
int get_discharge_target(void);
int get_undervoltage_limits(short *param_1,short *param_2);
int get_charge_map_at_high_soc(void);
int get_discharge_map_at_low_soc(void);
int get_charge_limit(void);
int get_charge_target(void);
int get_overvoltage_limits(short *param_1);
void undervoltage_flags(undefined1 *param_1,undefined1 *param_2);
undefined1 block_overvoltage_active(void);
void power_limits_10ms(void);
void FUN_000276f0(undefined4 param_1);
void FUN_000278b4(void);
int regen_torque_at_mcm_limit(void);
int torque_limits(short *param_1,undefined2 *param_2);
void FUN_00027c90(void);
void FUN_00027c94(void);
int FUN_00027c98(void);
void soc_from_voltage(void);
void soc_filter_current(void);
void FUN_000282d0(void);
int soc_count_and_clamp(int *param_1,short *param_2,int *param_3,undefined2 *param_4,undefined4 *param_5,undefined2 *param_6,sbyte *param_7,sbyte *param_8);
int soc_coulomb_count(int *param_1,undefined2 *param_2,int *param_3,undefined2 *param_4,int *param_5,ushort *param_6);
void FUN_00028be4(void);
void FUN_00028ec8(void);
void FUN_00029184(void);
void FUN_00029468(void);
void FUN_00029724(void);
void FUN_000298dc(void);
void FUN_00029ae4(void);
undefined1 soc_block_check_inf(void);
void soc_low_correction_inf(void);
void FUN_0002a134(void);
int FUN_0002a34c(void);
int FUN_0002a3f4(undefined1 *param_1,undefined1 *param_2);
void FUN_0002a54c(void);
void FUN_0002a620(void);
void full_soc_range_allowed_inf(void);
void FUN_0002a994(void);
void FUN_0002b054(void);
void soc_range_learn_condition_inf(void);
undefined1 soc_detect_from_power_limits(undefined1 *param_1);
void soc_rescale_for_display(void);
byte soc_preset_by_command(byte *param_1,short *param_2,int *param_3,sbyte *param_4,sbyte *param_5);
void soc_correction_by_zone(void);
void soc_update(void);
byte soc_state_8_and_9(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,undefined1 *param_8,char *param_9,char *param_10,undefined1 *param_11);
byte soc_state_0_to_2(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,char *param_8,short *param_9);
byte soc_state_5_to_7(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,undefined1 *param_8,undefined1 *param_9,undefined1 *param_10,short *param_11,char *param_12);
void calc_soc_current_zone(void);
byte soc_state_3_and_4(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,char *param_8,short *param_9);
bool soc_correction_detect(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3);
undefined1 soc_detect_full_strong_charge_inf(undefined1 *param_1);
undefined1 soc_detect_empty_strong_discharge_inf(undefined1 *param_1,undefined1 *param_2);
undefined1 soc_detect_full_light_charge_inf(undefined1 *param_1);
undefined1 soc_detect_empty_light_discharge_inf(undefined1 *param_1,undefined1 *param_2);
undefined1 soc_detect_full_rest_inf(undefined1 *param_1);
undefined1 soc_detect_empty_rest_inf(undefined1 *param_1,undefined1 *param_2);
bool soc_correction_age_inf(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3);
int soc_detect_full_overvoltage(void);
int get_usable_soc_width_inf(undefined1 *param_1);
void get_soc_current(short *param_1,undefined1 *param_2);
int get_charge_efficiency(void);
void get_soc(short *param_1,undefined1 *param_2);
void soc_inputs_10ms(void);
void soc_1s(void);
void FUN_0003021c(void);
void FUN_000304a4(void);
void FUN_00030570(void);
void contactor_and_ready_flags_inf(int param_1,int param_2);
void FUN_000308d4(undefined4 param_1,undefined4 param_2);
void FUN_000308f0(void);
void battery_control_1ms(void);
void battery_control_10ms(void);
void battery_control_100ms(void);
void battery_control_1s(void);
void battery_state_machine(void);
void FUN_00030e1c(int param_1,int param_2);
void battery_state_10ms(void);
byte FUN_00030e68(void);
byte FUN_00030eb8(void);
byte FUN_00030f78(void);
byte FUN_00030fcc(void);
byte FUN_0003101c(void);
byte FUN_00031044(void);
byte FUN_0003106c(void);
void battery_state_inputs(void);
void FUN_00032084(void);
void FUN_00032160(void);
void uds_read_did(int param_1);
void FUN_00032464(void);
void did_2000(void);
void did_2001(void);
void did_2010(void);
void did_2011(void);
void did_2012(void);
void did_2013(void);
void did_2020(void);
void FUN_00033630(void);
void FUN_000336d8(void);
void FUN_00033994(void);
void FUN_00033ebc(void);
void FUN_0003406c(void);
void FUN_00034330(void);
void FUN_000346ec(void);
void FUN_00034b00(void);
void FUN_00034ba8(void);
void FUN_00034e5c(void);
void FUN_00035428(void);
void FUN_000354ac(void);
void FUN_000355a4(void);
void FUN_0003569c(void);
void FUN_00035730(void);
void FUN_000357f4(void);
void FUN_000358e0(void);
void uds_negative_response(byte param_1,undefined1 param_2);
void uds_dispatch(void);
void FUN_000369dc(void);
void FUN_00036c24(void);
void FUN_00036cb0(void);
void FUN_00037140(void);
void FUN_00037370(void);
void FUN_00037898(void);
void FUN_00037958(void);
void FUN_000379a4(void);
void FUN_00037b00(void);
void FUN_00037b78(void);
void FUN_00037c24(void);
void FUN_000382cc(void);
int FUN_0003ad10(void);
void FUN_0003ae88(void);
void FUN_0003b878(void);
void FUN_0003b88c(void);
void task_100ms(void);
void can_10ms_isr(void);
void control_10ms(void);
void tick_1ms_isr(void);
void task_1s(void);
void background_dispatch(void);
void FUN_0003d6b0(void);
int FUN_00042c2c(void);
void FUN_00042c54(void);
void FUN_00042e70(void);
undefined4 set_interrupt_mask(undefined4 param_1);
void FUN_00046d54(void);
void FUN_00046dc8(void);
void FUN_00047258(void);
undefined1 FUN_0004828c(void);
void FUN_0004851c(word param_1,char param_2);
void FUN_00048568(void);
void FUN_000485a0(void);
bool FUN_000485d8(void);
uint FUN_00048638(void);
void FUN_000491b0(byte *param_1,byte *param_2);
void sio2_send_frame_to_mcm(undefined4 param_1);
void FUN_0004a27c(void);
void FUN_0004a534(void);
void FUN_0004b1f8(void);
void FUN_0004b258(void);
void FUN_0004b420(void);
void FUN_0004b474(void);
void FUN_0004b4c8(void);
void fatal_error_inf(undefined1 param_1);
void FUN_0004c3d0(void);
void FUN_0004cbd0(undefined2 *param_1,undefined2 *param_2);
undefined1 sio0_read_frame(byte *param_1);
void FUN_0004d9fc(undefined4 param_1);
void send_f_can(int param_1,int param_2,int param_3);
void send_i_can(uint param_1,int param_2,int param_3);
undefined1 FUN_0004e654(uint param_1,int param_2,int param_3);
void FUN_0004e954(void);
void FUN_0004e968(void);
void FUN_0004e97c(void);
void FUN_0004e990(void);
void FUN_0004e9a4(void);
void FUN_0004e9b8(void);
void FUN_0004eb24(void);
void FUN_0004ee84(void);
void FUN_0004f150(void);
void FUN_0004f200(void);
void FUN_0004f204(void);
void FUN_0004f210(void);
void FUN_0004f6a8(void);
void battery_current_from_adc(void);
void battery_current_diagnosis(void);
void thunk_FUN_0004fca0(int param_1);
byte FUN_0004fcc0(undefined4 param_1,int param_2);
byte FUN_0004ff20(undefined4 param_1,int param_2);
byte battery_current_range_compare(void);
undefined1 FUN_000503dc(void);
undefined1 FUN_00050468(int param_1);
void FUN_0005056c(void);
void FUN_0005058c(void);
void get_battery_current_raw(short *param_1,byte *param_2);
int honda_checksum(int param_1,int param_2,int param_3);
void can_tx_0x143(void);
void FUN_00050898(byte *param_1);
void can_tx_0x166(void);
void build_0x166(byte *param_1);
void FUN_00050a50(void);
void can_tx_0x111(void);
void FUN_00050b0c(int param_1);
void can_tx_0x115_to_mcm(void);
void FUN_00050ba4(int param_1);
void can_tx_0x141(void);
void FUN_00050c78(int param_1);
void can_tx_0x169(void);
void build_0x169(undefined1 *param_1);
void can_tx_0x179(void);
void build_0x179(undefined1 *param_1);
void can_tx_0x17d_to_mcm(void);
void FUN_00050ff8(int param_1);
void can_tx_0x231(void);
void build_0x231(byte *param_1);
void can_tx_0x261(void);
void build_0x261(undefined1 *param_1);
void can_tx_0x307(void);
void build_0x307(byte *param_1);
void can_tx_0x318_to_mcm(void);
void FUN_00051454(int param_1);
void can_tx_all(void);
undefined1 can_send_route(int param_1);
undefined1 FUN_000515c8(int param_1);
void FUN_00052510(void);
int FUN_000525b0(void);
int FUN_000525dc(void);
char FUN_00052934(undefined2 param_1,uint param_2);
char FUN_00052bb0(undefined2 param_1,uint param_2);
void sensor_inputs_10ms(void);
void FUN_000535d4(void);
void can_rx_f_can_dispatch(int param_1,undefined4 param_2);
void FUN_00053850(void);
undefined1 can_receive_route(int param_1);
void can_rx_i_can_dispatch(int param_1,undefined4 param_2);
void get_0x19c_dc_current(short *param_1,undefined1 *param_2);
void FUN_00053d0c(short *param_1,undefined1 *param_2);
void FUN_00053d6c(void);
void FUN_0005446c(void);
void FUN_00054a54(void);
void rx_0x111(int param_1,byte *param_2);
void rx_0x115(int param_1,byte *param_2);
void rx_0x141(int param_1,int param_2);
void rx_0x143(int param_1,undefined1 *param_2);
void rx_0x158(int param_1,ushort *param_2);
void FUN_00054f68(int param_1,int param_2);
void rx_0x17d(int param_1,undefined2 *param_2);
void rx_0x191(int param_1,int param_2);
void rx_0x19c(int param_1,ushort *param_2);
void rx_0x21e(int param_1,int param_2);
void FUN_00055330(int param_1,int param_2);
void rx_0x24f(int param_1,byte *param_2);
void rx_0x318(int param_1,undefined1 *param_2);
void rx_0x324(int param_1,int param_2);
void FUN_000554c0(void);
void can_rx_10ms(void);
void get_0x111_rpm(short *param_1,byte *param_2);
void get_0x111_dc_volts(short *param_1,byte *param_2);
void FUN_000555e4(undefined1 *param_1,byte *param_2);
void get_0x111_state(byte *param_1,byte *param_2);
void get_0x158_speed(short *param_1,undefined1 *param_2);
undefined1 FUN_00055810(int param_1,int param_2);
void FUN_00055834(void);
void system_init(void);
void FUN_00055c80(void);
void FUN_00055cc4(void);
void FUN_00055cd0(void);
void FUN_00055d08(void);
void can_rx_tx_10ms(void);
void FUN_00055d54(void);
void FUN_00055d60(void);
void can_tx_10ms(void);
void control_10ms_jobs(void);
void FUN_00055dd0(void);
void FUN_00055ddc(void);
void FUN_00055de8(void);
void FUN_00055df8(void);
void FUN_00055e80(void);
void low_pass_in_place(short *value,ushort *rest,int x,int gain);
void FUN_0005617c(undefined2 *param_1,undefined1 *param_2);
undefined1 FUN_000561bc(void);
int FUN_00056230(void);
void get_block_voltages_raw(int param_1,undefined1 *param_2,undefined1 *param_3);
void FUN_00056448(void);
undefined1 FUN_000564b4(void);
undefined1 can_receive(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void can_send(undefined4 param_1,undefined4 param_2,undefined4 param_3);
undefined4 FUN_000567e0(undefined4 param_1,int param_2);
void send_to_mcm_buffer(undefined4 param_1,int param_2,int param_3);
void FUN_00056928(undefined2 *param_1,undefined1 *param_2);
int dtc_active(int param_1);
void get_0x115_mode(byte *param_1,byte *param_2);
void get_0x115_torque_request(short *param_1,byte *param_2);
void FUN_00056a48(byte *param_1,byte *param_2);
void FUN_00056b58(undefined1 param_1);
void set_0x166_sustained_discharge_limit(ushort param_1);
void set_0x169_battery_power(ushort param_1);
void set_0x169_charge_target(ushort param_1);
void set_0x169_discharge_target(ushort param_1);
void FUN_00056bc4(undefined1 param_1);
void set_0x179_charge_limit(ushort param_1);
void set_0x179_discharge_limit(ushort param_1);
void set_battery_state(byte param_1);
void FUN_00056c0c(undefined1 param_1);
void FUN_00056c18(undefined1 param_1);
void FUN_00056c24(undefined1 param_1);
void set_0x231_soc(short param_1);
void set_0x231_dcdc_power(ushort param_1);
void FUN_00056cb4(undefined1 param_1);
void FUN_00056ccc(undefined1 param_1);
void set_0x261_torque_max(ushort param_1);
void set_0x261_torque_min(ushort param_1);
void FUN_00056cf0(undefined2 param_1);
void set_0x307_temperature(short param_1);
void FUN_00056d08(undefined1 param_1);
void set_0x307_usable_soc_width(short param_1);
void set_0x307_soc(ushort param_1);
void FUN_00056d8c(void);
void FUN_00056f40(undefined2 *param_1,undefined1 *param_2);
void FUN_0005749c(void);
bool FUN_00058050(void);
void block_voltages_receive(void);
void FUN_000581b0(int param_1,int param_2);
void block_voltages_decode(void);
void block_voltages_plausibility(void);
undefined1 block_voltages_spread_check(void);
void FUN_000587b0(void);
void dtc_fail(uint param_1);
void dtc_pass(int param_1);
void FUN_0005a7ac(void);
undefined1 FUN_0005aab4(undefined4 param_1,int param_2,int param_3,int param_4);
undefined1 can_rx_check_inf(undefined4 param_1,int param_2,int param_3,int param_4,char param_5,char param_6);
void FUN_0005b4e0(undefined4 param_1,undefined4 param_2,int param_3);
uint FUN_0005cbac(void);
void FUN_0005cbb8(uint param_1);
int mul_div(int a,int b,int c);
int add_sat_s32(int a,int b);
uint split_u16(uint value,byte *low);
uint add_sat_u32(uint a,uint b);
byte pack_bits8(int param_1,int param_2,int param_3,int param_4,char param_5,char param_6,char param_7,char param_8);
void lock_shared_data(void);
void unlock_shared_data(void);
void FUN_0005d954(void);
void FUN_0005da00(void);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int abs_s16(int x);
int abs_s32(int x);
uint sat_u16(int x);
int sat_s16(int x);
int sat_0_32767(int x);
uint sat_u8(int x);
int sat_s8(int x);
int sat_0_127(int x);
int clamp(int x,int lo,int hi);
int min(int a,int b);
int max(int a,int b);
int interpolate(int x0,int y0,int x1,int y1,int param_5);
int low_pass_q8(int old_q8,int x,int gain);
ushort low_pass_u16(int old,ushort *rest,int x,int gain);
int low_pass_s16(int old,int *rest,int x,int gain);

/* ---- contactor_state_machine_10ms_inf at 0x15a2c, called by: battery_control_10ms */
/* [inferred] precharge and main contactor sequence */

void contactor_state_machine_10ms_inf(undefined4 param_1)

{
  FUN_00015874(param_1);
  FUN_00015a50();
  FUN_00015e2c();
  FUN_0001680c();
  FUN_0001683c();
  return;
}

/* ---- worst_status2 at 0x16c4c, called by: calc_battery_power, calc_inverter_dc_power, dcdc_power_estimate */
/* [verified] 8 failed, 4 and 2 not ready, 1 valid, 0 not received yet */

undefined1 worst_status2(int param_1,int param_2)

{
  undefined1 uVar1;
  
  if ((param_1 == 8) || (param_2 == 8)) {
    uVar1 = 8;
  }
  else if ((param_1 == 0) || (param_2 == 0)) {
    uVar1 = 0;
  }
  else if ((param_1 == 4) || (param_2 == 4)) {
    uVar1 = 4;
  }
  else if ((param_1 == 2) || (param_2 == 2)) {
    uVar1 = 2;
  }
  else if ((param_1 == 1) && (param_2 == 1)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* ---- worst_status3 at 0x16ce0, called by: FUN_00022710, get_dc_link_voltage, get_inverter_temperature_inf */
/* [verified]  */

undefined1 worst_status3(int param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  
  if (((param_1 == 8) || (param_2 == 8)) || (param_3 == 8)) {
    uVar1 = 8;
  }
  else if (((param_1 == 0) || (param_2 == 0)) || (param_3 == 0)) {
    uVar1 = 0;
  }
  else if (((param_1 == 4) || (param_2 == 4)) || (param_3 == 4)) {
    uVar1 = 4;
  }
  else if (((param_1 == 2) || (param_2 == 2)) || (param_3 == 2)) {
    uVar1 = 2;
  }
  else if (((param_1 == 1) && (param_2 == 1)) && (param_3 == 1)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* ---- dcdc_monitor_10ms_inf at 0x17134, called by: battery_control_10ms */
/* [inferred]  */

void dcdc_monitor_10ms_inf(undefined4 param_1)

{
  FUN_00016d98();
  FUN_00017044();
  FUN_00016dc4(param_1);
  FUN_00017090();
  FUN_00016e08();
  return;
}

/* ---- dcdc_power_estimate at 0x1715c, called by: dcdc_10ms_inf */
/* [verified] 0x231 B4-5: battery power minus inverter DC power (motor ECU volts x amps), clamped to
   +/-5000 W. What is left is mostly the DC-DC converter load (that reading is inferred, the
   arithmetic is verified) */

void dcdc_power_estimate(void)

{
  int iVar1;
  short sVar2;
  short sStack_30;
  char cStack_2c;
  undefined1 auStack_24 [4];
  short asStack_20 [2];
  char acStack_1c [4];
  char acStack_18 [4];
  short asStack_14 [2];
  undefined1 auStack_10 [4];
  short asStack_c [2];
  undefined1 auStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  auStack_8[0] = 0;
  asStack_c[0] = 0;
  auStack_10[0] = 0;
  asStack_14[0] = 0;
  acStack_18[0] = '\0';
  acStack_1c[0] = '\0';
  asStack_20[0] = 0;
  auStack_24[0] = 0;
  FUN_0001f2f4(asStack_4,auStack_8);
  get_battery_power(asStack_c,auStack_10);
  FUN_0001dd14(asStack_14,acStack_18);
  get_dc_link_voltage(asStack_20,auStack_24);
  iVar1 = low_pass_s16((int)inverter_dc_power_filt,(int *)0x804484,(int)asStack_4[0],(uint)cal_106be
                      );
  inverter_dc_power_filt = (short)iVar1;
  iVar1 = low_pass_s16((int)battery_power_filt2,(int *)0x804488,(int)asStack_c[0],(uint)cal_106c0);
  battery_power_filt2 = (short)iVar1;
  iVar1 = low_pass_s16((int)DAT_00804528,(int *)0x80448c,(int)asStack_14[0],(uint)cal_106c2);
  DAT_00804528 = (short)iVar1;
  if (acStack_18[0] == '\b') {
    asStack_14[0] = 0;
  }
  else {
    asStack_14[0] = DAT_00804528;
  }
  if (cal_dcdc_power_method_inf == 1) {
    sVar2 = get_dcdc_current_inf(acStack_1c);
    if (acStack_1c[0] == '\x01') {
      DAT_00805656 = '\x01';
      iVar1 = low_pass_s16((int)dcdc_current_filt_inf,(int *)0x804490,(int)sVar2,(uint)cal_106bc);
      dcdc_current_filt_inf = (short)iVar1;
      cStack_2c = worst_status2(acStack_1c[0],auStack_24[0]);
    }
    else {
      DAT_00805656 = '\0';
      dcdc_current_filt_inf = 0;
      cStack_2c = worst_status2(auStack_8[0],auStack_10[0]);
    }
  }
  else {
    DAT_00805656 = '\0';
    dcdc_current_filt_inf = 0;
    cStack_2c = worst_status2(auStack_8[0],auStack_10[0]);
  }
  iVar1 = sat_s16(((int)battery_power_filt2 - (int)inverter_dc_power_filt) - (int)asStack_14[0]);
  DAT_00804522 = (short)iVar1;
  iVar1 = sat_s16(((int)asStack_20[0] * (int)dcdc_current_filt_inf) / 10000);
  DAT_00804524 = (short)iVar1;
  if (cStack_2c == '\b') {
    sStack_30 = cal_106b4;
  }
  else if ((cStack_2c == '\x04') || (cStack_2c == '\x02')) {
    sStack_30 = dcdc_power;
  }
  else if (cStack_2c == '\x01') {
    sStack_30 = DAT_00804524;
    if (DAT_00805656 == '\0') {
      sStack_30 = DAT_00804522;
    }
  }
  else if (cStack_2c == '\0') {
    sStack_30 = cal_106b6;
  }
  else {
    sStack_30 = dcdc_power;
  }
  DAT_00805657 = cStack_2c;
  iVar1 = clamp((int)sStack_30,(int)cal_dcdc_power_min,(int)cal_dcdc_power_max);
  dcdc_power = (short)iVar1;
  set_0x231_dcdc_power((int)dcdc_power);
  return;
}

/* ---- get_dcdc_current_inf at 0x17980, called by: dcdc_power_estimate */
/* [inferred] from the SIO3 frame, x20 scaling (b * 20) */

int get_dcdc_current_inf(char *param_1)

{
  short sVar1;
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  FUN_0005617c(asStack_4,acStack_8);
  if (acStack_8[0] == '\b') {
    DAT_0080452a = cal_106c8;
    DAT_00805661 = '\b';
  }
  else if ((acStack_8[0] == '\x04') || (acStack_8[0] == '\x02')) {
    DAT_00805661 = acStack_8[0];
  }
  else if (acStack_8[0] == '\x01') {
    DAT_0080452a = asStack_4[0];
    DAT_00805661 = acStack_8[0];
  }
  else if (acStack_8[0] == '\0') {
    DAT_0080452a = cal_106ca;
    DAT_00805661 = acStack_8[0];
  }
  sVar1 = DAT_0080452a;
  *param_1 = DAT_00805661;
  return (int)sVar1;
}

/* ---- dcdc_10ms_inf at 0x17b68, called by: battery_control_10ms */
/* [inferred]  */

void dcdc_10ms_inf(void)

{
  dcdc_power_estimate();
  FUN_00017554();
  FUN_00017690();
  return;
}

/* ---- battery_heat_estimate at 0x18244, called by: battery_fan_100ms */
/* [verified] I squared x R plus a second term */

void battery_heat_estimate(void)

{
  short sVar1;
  short sVar4;
  int iVar2;
  uint uVar3;
  int iStack_28;
  char acStack_1c [4];
  short asStack_18 [2];
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  acStack_c[0] = '\0';
  asStack_10[0] = 0;
  acStack_14[0] = '\0';
  asStack_18[0] = 0;
  acStack_1c[0] = '\0';
  get_battery_current_filtered(asStack_4,acStack_8);
  sVar4 = FUN_00021f84(acStack_c);
  get_motor_speed(asStack_10,acStack_14);
  get_pack_voltage(asStack_18,acStack_1c);
  if (acStack_8[0] == '\x01') {
    iVar2 = low_pass_s16((int)DAT_00804544,(int *)0x804494,(int)asStack_4[0],(uint)cal_107f0);
    DAT_00804544 = (short)iVar2;
    sVar1 = cal_1075a;
    if (DAT_0080566f != '\0') {
      sVar1 = cal_1075c;
    }
    DAT_0080566f = sVar1 < DAT_00804544;
    if ((bool)DAT_0080566f) {
      DAT_00804542 = cal_10756;
    }
    else {
      DAT_00804542 = cal_10758;
    }
    iVar2 = mul_div((int)asStack_4[0] * (int)asStack_4[0],(int)DAT_00804542,1000000);
    uVar3 = sat_u16(iVar2);
    DAT_0080454c = (ushort)uVar3;
  }
  else if (acStack_8[0] == '\b') {
    DAT_0080454c = cal_10752;
  }
  if (((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) && (acStack_1c[0] == '\x01')) {
    if ((cal_107f4 == 0) || (asStack_18[0] == 0)) {
      iStack_28 = mul_div((int)asStack_10[0] * (int)sVar4,210000,1);
    }
    else {
      iStack_28 = mul_div((int)asStack_10[0] * (int)sVar4,210000,
                          (uint)cal_107f4 * (int)asStack_18[0]);
    }
    iVar2 = sat_s16(iStack_28);
    DAT_00804546 = (short)iVar2;
    uVar3 = sat_u16((int)asStack_10[0] / 0x28);
    DAT_0080454e = (undefined2)uVar3;
    iVar2 = lookup_2d(&map_motor_heat_map_inf,(int)DAT_00804546,uVar3 & 0xffff);
    DAT_0080454a = (ushort)iVar2;
  }
  else if (((acStack_c[0] == '\b') || (acStack_1c[0] == '\b')) || (acStack_14[0] == '\b')) {
    DAT_0080454a = cal_10754;
  }
  uVar3 = sat_u16((uint)DAT_0080454a + (uint)DAT_0080454c);
  DAT_00804548 = (undefined2)uVar3;
  battery_heat = low_pass_u16((uint)battery_heat,(ushort *)0x804550,uVar3 & 0xffff,(uint)cal_107f2);
  DAT_0080566e = acStack_8[0];
  return;
}

/* ---- battery_fan_100ms at 0x19d28, called by: battery_control_100ms */
/* [verified]  */

void battery_fan_100ms(void)

{
  char cVar1;
  undefined1 auStack_10 [4];
  undefined2 auStack_c [2];
  char acStack_8 [4];
  ushort auStack_4 [2];
  
  FUN_0001adec(auStack_4,acStack_8);
  DAT_00804564 = auStack_4[0];
  DAT_00805673 = acStack_8[0];
  FUN_00018be0();
  if (DAT_00805673 == '\x01') {
    DAT_0080452e = low_pass_u16((uint)DAT_0080452e,(ushort *)0x80458e,(uint)DAT_00804564,
                                (uint)cal_10938);
  }
  DAT_00805665 = DAT_00805673;
  get_intake_air_temperature_inf(auStack_c,auStack_10);
  DAT_00804536 = auStack_c[0];
  DAT_00805668 = auStack_10[0];
  FUN_00017d48();
  battery_heat_estimate();
  FUN_00018540();
  cVar1 = DAT_00805677;
  FUN_0004d9fc((int)DAT_00804556);
  FUN_00018a34();
  FUN_00056b58((int)cVar1);
  return;
}

/* ---- battery_fan_duty at 0x1a778, called by: FUN_000186e4 */
/* [verified]  */

void battery_fan_duty(void)

{
  int iVar1;
  
  battery_fan_level();
  iVar1 = lookup_1d(&map_fan_level_to_duty,(uint)fan_request);
  fan_request_duty = (short)iVar1;
  return;
}

/* ---- battery_fan_level at 0x1a798, called by: battery_fan_duty */
/* [verified] highest of six requests */

void battery_fan_level(void)

{
  short sVar1;
  bool bStack_1c;
  char acStack_18 [4];
  short asStack_14 [2];
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_motor_speed(asStack_4,acStack_8);
  get_vehicle_speed(asStack_c,acStack_10);
  get_soc_current(asStack_14,acStack_18);
  sVar1 = cal_10a82;
  if (DAT_008056aa != '\0') {
    sVar1 = cal_10a84;
  }
  DAT_008056aa = sVar1 <= asStack_4[0];
  sVar1 = cal_10a8a;
  if (DAT_008056ab != '\0') {
    sVar1 = cal_10a8c;
  }
  DAT_008056ab = sVar1 < asStack_14[0];
  bStack_1c = true;
  if ((((acStack_10[0] == '\b') || (acStack_8[0] == '\b')) || (acStack_18[0] == '\b')) ||
     ((cal_10a88 < asStack_c[0] || ((bool)DAT_008056ab || !(bool)DAT_008056aa)))) {
    DAT_0080844e = cal_10a86;
  }
  else {
    if (DAT_0080844e == 0) {
      fan_request = cal_14614;
    }
    bStack_1c = DAT_0080844e != 0;
  }
  if (bStack_1c) {
    FUN_00017b7c();
    FUN_0001a4d4();
    FUN_0001ac3c();
    if (DAT_008056a2 == '\0') {
      FUN_00017ec0();
      fan_level_temperature_spread();
      FUN_00019f54();
      FUN_000199c4();
      FUN_00019350();
      FUN_0001967c();
      DAT_008056a7 = FUN_00017dd8(DAT_0080566b,DAT_0080566a,DAT_00804540);
      DAT_008056a8 = FUN_00017dd8(DAT_008056a3,DAT_0080569c,DAT_0080459e);
      DAT_008056a9 = FUN_00017dd8(DAT_00805694,DAT_00805693,DAT_00804592);
      DAT_008056a6 = FUN_00017dd8(DAT_0080568f,DAT_0080568e,DAT_0080458c);
      DAT_008056a4 = FUN_00017dd8(DAT_00805685,DAT_00805684,DAT_00804582);
      DAT_008056a5 = FUN_00017dd8(DAT_00805689,DAT_0080568a,DAT_00804586);
      fan_request = DAT_008056a7;
      if (DAT_008056a7 < DAT_008056a8) {
        fan_request = DAT_008056a8;
      }
      if (fan_request < DAT_008056a9) {
        fan_request = DAT_008056a9;
      }
      if (fan_request < DAT_008056a6) {
        fan_request = DAT_008056a6;
      }
      if (fan_request < DAT_008056a4) {
        fan_request = DAT_008056a4;
      }
      if (fan_request < DAT_008056a5) {
        fan_request = DAT_008056a5;
      }
    }
    else {
      fan_request = 0;
    }
  }
  return;
}

/* ---- fan_level_temperature_spread at 0x1aad4, called by: battery_fan_level */
/* [verified]  */

void fan_level_temperature_spread(void)

{
  short sVar1;
  int x;
  uint uVar2;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_spread(asStack_4,acStack_8);
  DAT_008045a0 = asStack_4[0];
  sVar1 = cal_10a8e;
  if (DAT_008056ac != '\0') {
    sVar1 = cal_10a90;
  }
  DAT_008056ac = sVar1 <= asStack_4[0];
  if (acStack_8[0] == '\b') {
    DAT_0080569c = cal_14616;
    DAT_008056a3 = cal_14618;
  }
  else if ((bool)DAT_008056ac) {
    DAT_0080569c = cal_14615;
    DAT_008056a3 = cal_14617;
    if (cal_14617 == 1) {
      if (cal_10a92 == cal_10a94) {
        DAT_0080459e = 0;
      }
      else {
        x = mul_div((int)asStack_4[0] - (int)cal_10a94,0x10000,(int)cal_10a92 - (int)cal_10a94);
        uVar2 = sat_u16(x);
        DAT_0080459e = (undefined2)uVar2;
      }
    }
  }
  else {
    DAT_0080569c = 0;
    DAT_008056a3 = 0;
  }
  return;
}

/* ---- usable_capacity_check at 0x1af24, called by: FUN_0001dc5c */
/* [verified] fault 0x2F */

void usable_capacity_check(void)

{
  short sVar3;
  int iVar1;
  int iVar2;
  char acStack_18 [4];
  short asStack_14 [2];
  char acStack_10 [4];
  undefined1 auStack_c [4];
  short sStack_8;
  char acStack_4 [4];
  
  sStack_8 = get_usable_soc_width_inf(acStack_4);
  if (acStack_4[0] != '\0') {
    if (cal_10aa0 < sStack_8) {
      DAT_008056b0 = '\x01';
    }
    else {
      dtc_fail(0x2f);
      DAT_008056af = 1;
      DAT_008056b0 = '\0';
    }
  }
  get_soc(auStack_c,acStack_10);
  get_soc_current(asStack_14,acStack_18);
  sVar3 = get_charge_efficiency();
  if ((acStack_10[0] == '\x01') && (acStack_18[0] == '\x01')) {
    if (asStack_14[0] < 0) {
      DAT_008044a0 = add_sat_s32(DAT_008044a0,-(((int)sVar3 * (int)asStack_14[0]) / 10000));
    }
    else {
      DAT_008044a0 = add_sat_s32(DAT_008044a0,-(int)asStack_14[0]);
    }
    iVar1 = mul_div(DAT_008044a0,10000,cal_soc_capacity);
    if (DAT_008045a6 <= iVar1) {
      iVar2 = sat_s16(iVar1);
      DAT_008045a6 = (short)iVar2;
    }
    if (iVar1 <= DAT_008045a4) {
      iVar1 = sat_s16(iVar1);
      DAT_008045a4 = (short)iVar1;
    }
  }
  if ((int)cal_10aa0 <= (int)DAT_008045a6 - (int)DAT_008045a4) {
    DAT_008056ae = '\x01';
  }
  if (DAT_008056ae != '\0' || DAT_008056b0 != '\0') {
    dtc_pass(0x2f);
  }
  return;
}

/* ---- charge_state_check_inf at 0x1b0e0, called by: FUN_0001dc5c */
/* [inferred]  */

void charge_state_check_inf(void)

{
  int iVar1;
  int iVar2;
  bool bStack_48;
  int iStack_3c;
  undefined1 uStack_38;
  char acStack_34 [4];
  short asStack_30 [2];
  char acStack_2c [4];
  short asStack_28 [2];
  int iStack_24;
  char acStack_20 [4];
  short asStack_1c [2];
  char acStack_18 [4];
  short asStack_14 [2];
  char acStack_10 [4];
  short asStack_c [2];
  undefined4 uStack_8;
  char acStack_4 [4];
  
  uStack_8 = get_usable_soc_width_inf(acStack_4);
  get_vehicle_speed(asStack_c,acStack_10);
  get_soc(asStack_14,acStack_18);
  get_soc_current(asStack_1c,acStack_20);
  iStack_24 = get_charge_efficiency();
  get_temperature_max(asStack_28,acStack_2c);
  get_temperature_min(asStack_30,acStack_34);
  if ((((acStack_2c[0] == '\x01') && (acStack_34[0] == '\x01')) && (acStack_10[0] == '\x01')) &&
     ((acStack_18[0] == '\x01' && (acStack_20[0] == '\x01')))) {
    if (DAT_008056b1 == '\0') {
      if (DAT_008056b2 == '\0') {
        iStack_3c = (int)DAT_00808da8;
        if (asStack_1c[0] < 0) {
          DAT_00808d70 = add_sat_s32(DAT_00808d70,-((iStack_24 * asStack_1c[0]) / 10000));
        }
        else {
          DAT_00808d70 = add_sat_s32(DAT_00808d70,-(int)asStack_1c[0]);
        }
        iVar1 = mul_div(DAT_00808d70,10000,cal_soc_capacity);
        if (DAT_00808daa <= iVar1) {
          iVar2 = sat_s16(iVar1);
          DAT_00808daa = (short)iVar2;
          iStack_3c = iVar1;
        }
        if (iVar1 <= DAT_00808da8) {
          iStack_3c = iVar1;
        }
        iVar1 = sat_s16(iStack_3c);
        DAT_00808da8 = (short)iVar1;
        if ((DAT_008045ae < cal_soc_window_min) || (cal_soc_empty_mark < asStack_14[0])) {
          if ((int)DAT_00808daa - (int)DAT_00808da8 < (int)cal_10aa0) {
            uStack_38 = 0;
          }
          else {
            uStack_38 = 1;
            DAT_00808d70 = 0;
            DAT_00808daa = 0;
            DAT_00808da8 = 0;
            DAT_008045ac = cal_soc_empty_mark;
            DAT_008044a4 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
            DAT_008056b2 = '\x01';
          }
        }
        else {
          DAT_008056b4 = '\x01';
          uStack_38 = 1;
          DAT_00808d70 = 0;
          DAT_00808daa = 0;
          DAT_00808da8 = 0;
          DAT_008045ac = cal_soc_empty_mark;
          DAT_008044a4 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
          DAT_008056b2 = '\x01';
        }
      }
      else {
        uStack_38 = 1;
        if (((DAT_008056b4 == '\0') && (cal_soc_window_min <= DAT_008045ae)) &&
           (asStack_14[0] <= cal_soc_empty_mark)) {
          DAT_008056b3 = '\x01';
        }
      }
      if (DAT_008056b2 != '\0') {
        if ((cal_12b50 < asStack_28[0]) || (asStack_30[0] < cal_12b4e)) {
          DAT_008056b2 = '\0';
        }
        else {
          if (cal_10aa2 < asStack_c[0]) {
            if (asStack_1c[0] < cal_10aa4) {
              if (asStack_1c[0] < cal_10aa6) {
                DAT_008045aa = asStack_1c[0];
              }
              else {
                DAT_008045aa = cal_10aa6;
              }
            }
            else {
              iVar1 = lookup_1d(&map1d_10208,(int)DAT_008045ac);
              DAT_008045a8 = (short)iVar1;
              iVar1 = min((int)asStack_1c[0],(int)DAT_008045a8);
              DAT_008045aa = (short)iVar1;
            }
          }
          else if (cal_10aaa < DAT_008045ac) {
            DAT_008045aa = asStack_1c[0];
          }
          else {
            DAT_008045aa = cal_10aa8;
          }
          if (DAT_008045aa < 0) {
            iVar1 = mul_div((int)DAT_008045aa,iStack_24,10000);
            DAT_008044a4 = add_sat_s32(DAT_008044a4,-iVar1);
          }
          else {
            DAT_008044a4 = add_sat_s32(DAT_008044a4,-(int)DAT_008045aa);
          }
          iVar1 = mul_div(DAT_008044a4,10000,cal_soc_capacity);
          iVar1 = sat_s16(iVar1);
          DAT_008045ac = (short)iVar1;
          if ((DAT_008056b3 == '\0' && DAT_008056b4 == '\0') || (asStack_14[0] < cal_10aac)) {
            if ((DAT_008056b4 == '\0') && (cal_10aac <= DAT_008045ac)) {
              DAT_008056b1 = '\x01';
            }
          }
          else {
            DAT_008056b1 = '\x01';
          }
        }
      }
    }
    else {
      uStack_38 = 1;
    }
  }
  else {
    uStack_38 = 0;
  }
  DAT_008045ae = asStack_14[0];
  bStack_48 = DAT_008056b1 != '\0' || acStack_4[0] != '\0';
  report_monitor_done(0x4e,uStack_38,bStack_48);
  return;
}

/* ---- current_vs_mcm_check at 0x1b638, called by: FUN_0001dc44 */
/* [verified] battery current against the motor ECU's DC current, fault 0x24 */

void current_vs_mcm_check(void)

{
  char cVar2;
  int iVar1;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  current_stuck_check();
  get_inverter_dc_current(asStack_4,acStack_8);
  get_battery_current(asStack_c,acStack_10);
  cVar2 = FUN_000168d4();
  iVar1 = low_pass_q8(DAT_008045b2 * 0x100 + (int)DAT_008045ba,(int)asStack_c[0],(uint)cal_10ad8);
  DAT_008045b2 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
  DAT_008045ba = (short)(iVar1 % 0x100);
  iVar1 = low_pass_q8(DAT_008045b4 * 0x100 + (int)DAT_008045bc,(int)asStack_4[0],(uint)cal_10ada);
  DAT_008045b4 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
  DAT_008045bc = (short)(iVar1 % 0x100);
  if (((acStack_10[0] == '\x01') && (acStack_8[0] == '\x01')) && (cVar2 != '\0')) {
    if (((int)DAT_008045b2 - (int)DAT_008045b4 < (int)cal_10ad4) ||
       ((int)cal_10ad2 < (int)DAT_008045b2 - (int)DAT_008045b4)) {
      if (DAT_008045b6 < cal_10ad6) {
        DAT_008045b6 = DAT_008045b6 + 1;
      }
      else {
        DAT_008045b6 = 0;
        DAT_008056b9 = 0;
        DAT_008056b7 = '\x01';
      }
      DAT_008045b8 = 0;
    }
    else {
      DAT_008045b6 = 0;
      if (DAT_008056b8 == '\0') {
        DAT_008045b0 = DAT_008045b2;
        DAT_008056b8 = '\x01';
      }
      iVar1 = abs_s32((int)DAT_008045b4);
      if (cal_10ace < iVar1) {
        iVar1 = abs_s32((int)DAT_008045b2 - (int)DAT_008045b0);
        if (iVar1 < cal_10ad0) {
          DAT_008045b8 = 0;
        }
        else if (DAT_008045b8 < cal_10ad6) {
          DAT_008045b8 = DAT_008045b8 + 1;
        }
        else {
          DAT_008056b9 = 1;
          DAT_008045b8 = 0;
          DAT_008056b7 = '\0';
          dtc_pass(0x24);
        }
      }
      else {
        DAT_008045b8 = 0;
      }
    }
    if (DAT_008056b5 == '\0' && DAT_008056b7 == '\0') {
      DAT_008056b6 = 0;
    }
    else {
      DAT_008056b6 = 1;
      dtc_fail(0x24);
    }
  }
  else {
    DAT_008045b6 = 0;
    DAT_008045b8 = 0;
  }
  return;
}

/* ---- over_temperature_check at 0x1b95c, called by: FUN_0001dc5c */
/* [verified] 75.0 degC, fault 0x2D */

void over_temperature_check(void)

{
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_max(asStack_4,acStack_8);
  if (acStack_8[0] == '\x01') {
    if (asStack_4[0] < cal_over_temperature_dtc) {
      DAT_00808470 = cal_10adc;
      if (DAT_00808472 == 0) {
        DAT_008056ba = 1;
        dtc_pass(0x2d);
      }
    }
    else {
      DAT_00808472 = cal_10adc;
      if (DAT_00808470 == 0) {
        DAT_008056ba = 0;
        dtc_fail(0x2d);
      }
    }
  }
  else {
    DAT_00808470 = cal_10adc;
    DAT_00808472 = cal_10adc;
  }
  return;
}

/* ---- temperature_sensor_check at 0x1ba58, called by: FUN_0001dc5c */
/* [verified] fault 0x2C */

void temperature_sensor_check(void)

{
  int iStack_38;
  short asStack_34 [10];
  int iStack_20;
  char acStack_1c [4];
  undefined2 auStack_18 [2];
  char acStack_14 [4];
  undefined2 auStack_10 [2];
  char acStack_c [4];
  undefined2 auStack_8 [2];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  auStack_8[0] = 0;
  acStack_c[0] = '\0';
  auStack_10[0] = 0;
  acStack_14[0] = '\0';
  auStack_18[0] = 0;
  acStack_1c[0] = '\0';
  iStack_20 = 0;
  FUN_0002082c(asStack_34,acStack_4);
  FUN_0001adec(auStack_8,acStack_c);
  get_motor_speed(auStack_10,acStack_14);
  get_vehicle_speed(auStack_18,acStack_1c);
  for (iStack_38 = 0; iStack_38 < cal_temp_sensor_count; iStack_38 = iStack_38 + 1) {
    temp_sensor_checked[iStack_38] = asStack_34[iStack_38];
  }
  DAT_008045c6 = auStack_8[0];
  DAT_008045c8 = auStack_10[0];
  DAT_008045ca = auStack_18[0];
  if ((((acStack_4[0] == '\x01') && (acStack_c[0] == '\x01')) && (acStack_14[0] == '\x01')) &&
     (acStack_1c[0] == '\x01')) {
    DAT_008056bf = 1;
    if (DAT_008056bb == '\0') {
      if (DAT_008056cb == '\0') {
        temperature_fault_power_cap();
        if (DAT_008056bc == '\0') {
          sensor_fault_cap_active = 0;
          DAT_008056cc = 0;
          DAT_008056c0 = '\0';
        }
        else {
          sensor_fault_cap_active = 1;
          if (DAT_008056c0 == '\0') {
            for (iStack_38 = 0; iStack_38 < cal_temp_sensor_count; iStack_38 = iStack_38 + 1) {
              if ((temp_sensor_checked[iStack_38] < cal_temp_high_cap_on) &&
                 (cal_temp_low_cap_off < temp_sensor_checked[iStack_38])) {
                (&DAT_008056c1)[iStack_38] = 0;
              }
              else {
                (&DAT_008056c1)[iStack_38] = 1;
              }
            }
            DAT_008056c0 = '\x01';
            DAT_008056cc = 1;
            DAT_008045c4 = cal_10ae0;
            DAT_008045c2 = 0;
          }
          else {
            FUN_0001daa0();
            DAT_008056cc = 0;
            if (((0 < DAT_008045c0) || (0 < DAT_008045be)) && (DAT_008045c4 < 0x7fff)) {
              DAT_008045c4 = DAT_008045c4 + 1;
            }
            if (DAT_008056bd != '\0') {
              DAT_008056c0 = '\0';
            }
          }
        }
      }
      else {
        DAT_008056cc = 0;
        DAT_008056c0 = '\0';
      }
      DAT_008056ce = FUN_0001d3ec();
      if (DAT_008056ce == '\0') {
        if (DAT_008056c0 == '\0') {
          iStack_20 = 1;
        }
        else if (DAT_008045c2 < DAT_008045c4) {
          DAT_008045c2 = DAT_008045c2 + 1;
        }
        else {
          FUN_0001d678();
          if (DAT_008056bb == '\0') {
            iStack_20 = 1;
          }
          else {
            DAT_008056cd = 0;
            DAT_008056ce = '\0';
            DAT_008056cb = '\x01';
            dtc_fail(0x2c);
          }
        }
      }
      else {
        DAT_008056cd = 1;
        DAT_008056cb = '\0';
        dtc_pass(0x2c);
      }
    }
    else {
      iStack_20 = 1;
    }
  }
  else {
    DAT_008056bf = 0;
    iStack_20 = 1;
  }
  if (iStack_20 == 1) {
    DAT_008045c2 = 0;
    DAT_008056c0 = '\0';
    sensor_fault_cap_active = 0;
    for (iStack_38 = 0; iStack_38 < cal_temp_sensor_count; iStack_38 = iStack_38 + 1) {
      (&DAT_008056c1)[iStack_38] = 0;
    }
  }
  FUN_0001cfe8();
  return;
}

/* ---- battery_deterioration_limits_inf at 0x1befc, called by: battery_deterioration_check */
/* [inferred]  */

void battery_deterioration_limits_inf(void)

{
  byte bVar1;
  undefined1 uStack_5c;
  undefined1 uStack_58;
  int iStack_54;
  byte bStack_50;
  undefined1 auStack_48 [12];
  short asStack_3c [6];
  byte abStack_30 [4];
  char acStack_2c [4];
  char acStack_28 [4];
  char acStack_24 [4];
  short asStack_20 [2];
  char acStack_1c [4];
  undefined2 auStack_18 [2];
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  short asStack_8 [2];
  char cStack_4;
  
  cStack_4 = '\0';
  asStack_8[0] = 0;
  acStack_c[0] = '\0';
  asStack_10[0] = 0;
  acStack_14[0] = '\0';
  auStack_18[0] = 0;
  acStack_1c[0] = '\0';
  asStack_20[0] = 0;
  acStack_24[0] = '\0';
  acStack_28[0] = '\0';
  acStack_2c[0] = '\0';
  abStack_30[0] = 0;
  get_battery_current_filtered(asStack_8,acStack_c);
  get_temperature_min(asStack_10,acStack_14);
  get_block_voltage_min(auStack_18,acStack_1c);
  get_pack_voltage(asStack_20,acStack_24);
  get_group_voltage_spread(asStack_3c,auStack_48,acStack_28);
  undervoltage_flags(acStack_2c,abStack_30);
  bVar1 = block_overvoltage_active();
  if ((((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) && (acStack_24[0] == '\x01')) &&
     ((acStack_1c[0] == '\x01' && (acStack_28[0] == '\x01')))) {
    DAT_008056d1 = 1;
    if (asStack_10[0] < cal_10ae8) {
      cStack_4 = '\x01';
    }
    else {
      if (bVar1 == 0) {
        if (DAT_008045e2 != 0) {
          DAT_008045e2 = DAT_008045e2 - 1;
        }
        if (DAT_008045e2 == 0) {
          DAT_008045e0 = cal_10af2;
        }
      }
      else {
        if (((cal_10ae2 <= asStack_8[0]) && (asStack_20[0] <= cal_10aea)) && (DAT_008045e0 != 0)) {
          DAT_008045e0 = DAT_008045e0 - 1;
        }
        DAT_008045e2 = cal_10af4;
      }
      if (acStack_2c[0] == '\0') {
        if (DAT_008045e6 != 0) {
          DAT_008045e6 = DAT_008045e6 - 1;
        }
        if (DAT_008045e6 == 0) {
          DAT_008045e4 = cal_10af6;
        }
      }
      else {
        if (((asStack_8[0] <= cal_10ae4) && (cal_10aec <= asStack_20[0])) && (DAT_008045e4 != 0)) {
          DAT_008045e4 = DAT_008045e4 - 1;
        }
        DAT_008045e6 = cal_10af8;
      }
      bStack_50 = 0;
      for (iStack_54 = 0; iStack_54 < cal_group_count; iStack_54 = iStack_54 + 1) {
        if (cal_10af0 <= asStack_3c[iStack_54]) {
          bStack_50 = 1;
        }
      }
      if ((bStack_50 & abStack_30[0]) == 0) {
        if (DAT_008045ea != 0) {
          DAT_008045ea = DAT_008045ea - 1;
        }
        if (DAT_008045ea == 0) {
          DAT_008045e8 = cal_10afa;
        }
      }
      else {
        if (((asStack_8[0] <= cal_10ae6) && (cal_10aee <= asStack_20[0])) && (DAT_008045e8 != 0)) {
          DAT_008045e8 = DAT_008045e8 - 1;
        }
        DAT_008045ea = cal_10afc;
      }
      if ((abStack_30[0] & bVar1 & bStack_50) == 0) {
        if (DAT_008045ee != 0) {
          DAT_008045ee = DAT_008045ee - 1;
        }
        if (DAT_008045ee == 0) {
          DAT_008045ec = cal_10afe;
        }
      }
      else {
        if (DAT_008045ec != 0) {
          DAT_008045ec = DAT_008045ec - 1;
        }
        DAT_008045ee = cal_10b00;
      }
    }
  }
  else {
    DAT_008056d1 = 0;
    cStack_4 = '\x01';
  }
  if (cStack_4 != '\0') {
    DAT_008045e0 = cal_10af2;
    DAT_008045e4 = cal_10af6;
    DAT_008045e8 = cal_10afa;
    DAT_008045ec = cal_10afe;
    DAT_008045e2 = cal_10af4;
    DAT_008045e6 = cal_10af8;
    DAT_008045ea = cal_10afc;
    DAT_008045ee = cal_10b00;
  }
  if (((DAT_008045e2 == 0) && (DAT_008045e6 == 0)) && ((DAT_008045ea == 0 && (DAT_008045ee == 0))))
  {
    uStack_58 = 1;
    uStack_5c = 0;
  }
  else {
    uStack_58 = 0;
    if ((((DAT_008045e0 == 0) || (DAT_008045e4 == 0)) || (DAT_008045e8 == 0)) || (DAT_008045ec == 0)
       ) {
      uStack_5c = 1;
    }
    else {
      uStack_5c = 0;
    }
  }
  DAT_008056d0 = uStack_58;
  DAT_008056cf = uStack_5c;
  return;
}

/* ---- battery_deterioration_check at 0x1c500, called by: FUN_0001dc44 */
/* [verified] fault 0x2E */

void battery_deterioration_check(void)

{
  bool bVar1;
  bool bStack_10;
  
  battery_deterioration_voltage_inf();
  battery_deterioration_limits_inf();
  if ((DAT_008056d0 & DAT_008056d3) == 0) {
    if (DAT_008056d2 == '\0' && DAT_008056cf == '\0') {
      bStack_10 = false;
      bVar1 = false;
    }
    else {
      dtc_fail(0x2e);
      bStack_10 = true;
      bVar1 = false;
    }
  }
  else {
    dtc_pass(0x2e);
    bStack_10 = false;
    bVar1 = true;
  }
  bStack_10 = bStack_10 || bVar1;
  report_monitor_done(0x4a,(DAT_008056d1 & DAT_008056d4) != 0,bStack_10);
  return;
}

/* ---- battery_deterioration_voltage_inf at 0x1c5e0, called by: battery_deterioration_check */
/* [inferred]  */

void battery_deterioration_voltage_inf(void)

{
  bool bVar1;
  int iStack_4c;
  undefined1 auStack_44 [12];
  short asStack_38 [6];
  undefined1 uStack_2c;
  undefined1 uStack_28;
  char acStack_24 [4];
  char acStack_20 [4];
  short asStack_1c [2];
  char acStack_18 [4];
  short asStack_14 [2];
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  asStack_14[0] = 0;
  acStack_18[0] = '\0';
  asStack_1c[0] = 0;
  acStack_20[0] = '\0';
  acStack_24[0] = '\0';
  uStack_28 = 0;
  uStack_2c = 1;
  get_battery_current_filtered(asStack_4,acStack_8);
  get_temperature_min(asStack_c,acStack_10);
  get_block_voltage_min(asStack_14,acStack_18);
  get_soc(asStack_1c,acStack_20);
  get_group_voltage_spread(asStack_38,auStack_44,acStack_24);
  bVar1 = false;
  if ((((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) && (acStack_18[0] == '\x01')) &&
     ((acStack_20[0] == '\x01' && (acStack_24[0] == '\x01')))) {
    DAT_008056d4 = 1;
    if (((asStack_4[0] < cal_10b04) || (cal_10b02 < asStack_4[0])) ||
       ((asStack_c[0] < cal_10b08 || ((asStack_14[0] < cal_10b0a || (cal_10b06 < asStack_1c[0]))))))
    {
      bVar1 = true;
    }
  }
  else {
    DAT_008056d4 = 0;
    bVar1 = true;
  }
  if (bVar1) {
    for (iStack_4c = 0; iStack_4c < cal_group_count; iStack_4c = iStack_4c + 1) {
      *(undefined2 *)(&DAT_008045fc + iStack_4c * 2) = 0;
      *(undefined2 *)(&DAT_008045f0 + iStack_4c * 2) = 0;
      (&DAT_008056db)[iStack_4c] = 0;
      (&DAT_008056d5)[iStack_4c] = 0;
    }
    uStack_2c = 0;
  }
  else {
    for (iStack_4c = 0; iStack_4c < cal_group_count; iStack_4c = iStack_4c + 1) {
      if (asStack_38[iStack_4c] < cal_10b0c) {
        *(undefined2 *)(&DAT_008045f0 + iStack_4c * 2) = 0;
        if (*(ushort *)(&DAT_008045fc + iStack_4c * 2) < cal_10b10) {
          *(short *)(&DAT_008045fc + iStack_4c * 2) = *(short *)(&DAT_008045fc + iStack_4c * 2) + 1;
        }
        else {
          (&DAT_008056db)[iStack_4c] = 1;
          (&DAT_008056d5)[iStack_4c] = 0;
        }
      }
      else {
        *(undefined2 *)(&DAT_008045fc + iStack_4c * 2) = 0;
        if (*(ushort *)(&DAT_008045f0 + iStack_4c * 2) < cal_10b0e) {
          *(short *)(&DAT_008045f0 + iStack_4c * 2) = *(short *)(&DAT_008045f0 + iStack_4c * 2) + 1;
        }
        else {
          (&DAT_008056db)[iStack_4c] = 0;
          (&DAT_008056d5)[iStack_4c] = 1;
          uStack_28 = 1;
        }
      }
      if ((&DAT_008056db)[iStack_4c] == '\0') {
        uStack_2c = 0;
      }
    }
  }
  DAT_008056d2 = uStack_28;
  DAT_008056d3 = uStack_2c;
  return;
}

/* ---- voltage_vs_mcm_check at 0x1c974, called by: FUN_0001dc44 */
/* [verified] pack voltage against the motor ECU's, fault 0x23 */

void voltage_vs_mcm_check(void)

{
  int iVar1;
  int iVar2;
  
  FUN_0001cb98();
  if (DAT_008056e1 == '\0') {
    DAT_008056e3 = 0;
    DAT_00808374 = cal_10b12;
    DAT_00804612 = 0;
  }
  else {
    iVar1 = abs_s32((int)DAT_0080460a - (int)DAT_00804608);
    if (iVar1 < cal_10b18) {
      if (DAT_00808374 == 0) {
        DAT_008056e3 = 0;
        if (DAT_008056e4 == '\0') {
          DAT_0080460e = DAT_0080460a;
          DAT_0080460c = DAT_00804608;
          DAT_008056e4 = '\x01';
        }
        iVar1 = sat_s16((int)DAT_0080460a - (int)DAT_0080460e);
        iVar1 = abs_s16((int)(short)iVar1);
        iVar2 = sat_s16((int)DAT_00804608 - (int)DAT_0080460c);
        iVar2 = abs_s16((int)(short)iVar2);
        if (((short)iVar1 < cal_10b16) || ((short)iVar2 < cal_10b14)) {
          DAT_00804612 = 0;
        }
        else if (DAT_00804612 < cal_10b1a) {
          DAT_00804612 = DAT_00804612 + 1;
        }
        else {
          DAT_008056e5 = 1;
          dtc_pass(0x23);
        }
        DAT_00804610 = 0;
        DAT_008056e2 = 0;
      }
      else {
        DAT_008056e2 = 0;
      }
    }
    else {
      DAT_008056e3 = 1;
      DAT_00808374 = cal_10b12;
      DAT_008056e4 = '\0';
      DAT_00804612 = 0;
      if (DAT_00804610 < cal_10b1a) {
        DAT_00804610 = DAT_00804610 + 1;
        DAT_008056e2 = 0;
      }
      else {
        DAT_008056e2 = 1;
        DAT_008056e5 = 0;
        dtc_fail(0x23);
      }
    }
  }
  return;
}

/* ---- current_stuck_check at 0x1cc7c, called by: current_vs_mcm_check */
/* [verified]  */

void current_stuck_check(void)

{
  char cVar2;
  int iVar1;
  short asStack_10 [2];
  short asStack_c [2];
  char acStack_8 [4];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  asStack_10[0] = 0;
  get_battery_current(asStack_c,acStack_4);
  get_torque_request(asStack_10,acStack_8);
  cVar2 = FUN_000168c0();
  if (((acStack_4[0] == '\x01') && (acStack_8[0] == '\x01')) && (cVar2 != '\0')) {
    iVar1 = low_pass_q8(DAT_00804616 * 0x100 + (int)DAT_0080461a,(int)asStack_c[0],(uint)cal_10b28);
    DAT_00804616 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
    DAT_0080461a = (short)(iVar1 % 0x100);
    if (DAT_008056e6 == '\0') {
      DAT_00804614 = asStack_c[0];
      DAT_008056e6 = '\x01';
    }
    if (cal_10b24 < asStack_10[0]) {
      iVar1 = abs_s32((int)DAT_00804616 - (int)DAT_00804614);
      iVar1 = sat_s16(iVar1);
      if (cal_10b22 < (short)iVar1) {
        DAT_00804618 = 0;
        DAT_008056b5 = 0;
      }
      else if (DAT_00804618 < cal_10b26) {
        DAT_00804618 = DAT_00804618 + 1;
        DAT_008056b5 = 0;
      }
      else {
        DAT_00804618 = 0;
        DAT_008056b5 = 1;
      }
    }
    else {
      DAT_00804618 = 0;
    }
  }
  else {
    DAT_00804618 = 0;
  }
  return;
}

/* ---- temperature_fault_power_cap at 0x1d6f8, called by: temperature_sensor_check */
/* WARNING: Removing unreachable block (mem,0x0001d904) */
/* WARNING: Removing unreachable block (mem,0x0001d928) */
/* WARNING: Removing unreachable block (mem,0x0001d94c) */
/* WARNING: Removing unreachable block (mem,0x0001d914) */
/* WARNING: Removing unreachable block (mem,0x0001d8f0) */
/* WARNING: Removing unreachable block (mem,0x0001d95c) */
/* WARNING: Removing unreachable block (mem,0x0001d850) */
/* WARNING: Removing unreachable block (mem,0x0001da40) */
/* [verified] over 55.0 degC or under -15.8 degC */

void temperature_fault_power_cap(void)

{
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_max(asStack_4,acStack_8);
  get_temperature_min(asStack_c,acStack_10);
  if ((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) {
    if (DAT_008056bc == '\0') {
      if (asStack_4[0] < cal_temp_high_cap_on) {
        if (cal_temp_low_cap_off < asStack_c[0]) {
          DAT_008056f7 = '\0';
          DAT_008056bc = false;
        }
        else if (DAT_008056f7 == '\0') {
          if (asStack_c[0] < cal_temp_low_cap_on) {
            DAT_008056bc = true;
            sensor_fault_discharge_cap = cal_sensor_discharge_cap;
            sensor_fault_charge_cap = cal_cold_sensor_charge_cap;
          }
          else {
            DAT_008056f7 = '\0';
            DAT_008056bc = false;
          }
        }
        else if (cal_temp_high_cap_off < asStack_4[0]) {
          DAT_008056bc = true;
          sensor_fault_discharge_cap = cal_sensor_discharge_cap;
          if (DAT_008056f7 == '\0') {
            sensor_fault_charge_cap = cal_cold_sensor_charge_cap;
          }
          else {
            sensor_fault_charge_cap = cal_hot_sensor_charge_cap;
          }
        }
        else {
          DAT_008056f7 = '\0';
          DAT_008056bc = false;
        }
      }
      else {
        DAT_008056bc = cal_temp_high_cap_off < asStack_4[0];
        if ((bool)DAT_008056bc) {
          sensor_fault_discharge_cap = cal_sensor_discharge_cap;
          sensor_fault_charge_cap = cal_hot_sensor_charge_cap;
        }
        DAT_008056f7 = DAT_008056bc;
      }
    }
    else if (((DAT_008056ce == '\0') || (cal_temp_high_cap_on <= asStack_4[0])) ||
            (asStack_c[0] <= cal_temp_low_cap_off)) {
      if (DAT_008056f7 == '\0') {
        if (asStack_c[0] < cal_temp_low_cap_on) {
          DAT_008056bc = true;
          sensor_fault_discharge_cap = cal_sensor_discharge_cap;
          sensor_fault_charge_cap = cal_cold_sensor_charge_cap;
        }
        else {
          DAT_008056f7 = '\0';
          DAT_008056bc = false;
        }
      }
      else if (cal_temp_high_cap_off < asStack_4[0]) {
        DAT_008056bc = true;
        sensor_fault_discharge_cap = cal_sensor_discharge_cap;
        if (DAT_008056f7 == '\0') {
          sensor_fault_charge_cap = cal_cold_sensor_charge_cap;
        }
        else {
          sensor_fault_charge_cap = cal_hot_sensor_charge_cap;
        }
      }
      else {
        DAT_008056f7 = '\0';
        DAT_008056bc = false;
      }
    }
    else {
      DAT_008056f7 = '\0';
      DAT_008056bc = false;
    }
  }
  else {
    DAT_008056f7 = '\0';
    DAT_008056bc = false;
  }
  return;
}

/* ---- get_sensor_fault_power_cap at 0x1dc14, called by: charge_limit_final, discharge_limit_final */
/* [verified] -1200 or -10700 W charge, 1200 W discharge, when temperatures are out of range */

void get_sensor_fault_power_cap(short *param_1,short *param_2,sbyte *param_3)

{
  *param_1 = sensor_fault_charge_cap;
  *param_2 = sensor_fault_discharge_cap;
  *param_3 = sensor_fault_cap_active;
  return;
}

/* ---- get_intake_air_temperature_inf at 0x1ddc8, called by: battery_fan_100ms, battery_heat_state */
/* [inferred] 0x21E */

void get_intake_air_temperature_inf(ushort *param_1,char *param_2)

{
  char acStack_8 [4];
  ushort auStack_4 [2];
  
  FUN_00056928(auStack_4,acStack_8);
  if (((acStack_8[0] == '\b') || (acStack_8[0] == '\x04')) || (acStack_8[0] == '\x02')) {
    DAT_008056fa = acStack_8[0];
  }
  else if (acStack_8[0] == '\x01') {
    if (auStack_4[0] == cal_10b78) {
      DAT_008056fa = '\b';
    }
    else {
      DAT_00804656 = auStack_4[0];
      DAT_008056fa = acStack_8[0];
    }
  }
  else if (acStack_8[0] == '\0') {
    DAT_00804656 = cal_10b76;
    DAT_008056fa = acStack_8[0];
  }
  *param_1 = DAT_00804656;
  *param_2 = DAT_008056fa;
  return;
}

/* ---- discharge_limit_final at 0x1dfa8, called by: final_limits */
/* [verified] adds: ramp to at most -200 W after block under-voltage or imbalance, sensor fault cap,
   cold spread cap. Gives 0x80465A */

void discharge_limit_final(void)

{
  bool bVar1;
  int iVar2;
  short sStack_2c;
  short sStack_28;
  char acStack_24 [4];
  short asStack_20 [2];
  char acStack_1c [4];
  short asStack_18 [2];
  char acStack_14 [4];
  short asStack_10 [2];
  undefined2 auStack_c [2];
  char acStack_8 [4];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  acStack_8[0] = '\0';
  auStack_c[0] = 0;
  asStack_10[0] = 0;
  acStack_14[0] = '\0';
  asStack_18[0] = 0;
  acStack_1c[0] = '\0';
  asStack_20[0] = 0;
  acStack_24[0] = '\0';
  sStack_28 = get_discharge_target();
  sStack_2c = get_discharge_limit();
  undervoltage_flags(acStack_4,acStack_8);
  get_sensor_fault_power_cap(auStack_c,asStack_10,acStack_14);
  get_temperature_min(asStack_18,acStack_1c);
  get_temperature_spread(asStack_20,acStack_24);
  bVar1 = false;
  if ((acStack_8[0] == '\0' && acStack_4[0] == '\0') || (sStack_2c != 0)) {
    if (DAT_008056fc == '\0') {
      DAT_00804660 = 0;
      DAT_00804662 = 0;
      DAT_00804664 = 0;
      forced_charge_ramp = 0;
    }
    else {
      bVar1 = true;
    }
  }
  else {
    if (DAT_00804660 != 0xffff) {
      DAT_00804660 = DAT_00804660 + 1;
    }
    if (DAT_00804660 < cal_10b8a) {
      bVar1 = true;
    }
    else {
      DAT_00804660 = cal_10b8a;
      DAT_00804664 = 0;
      if (DAT_00804662 != 0xffff) {
        DAT_00804662 = DAT_00804662 + 1;
      }
      if (cal_10b8c <= DAT_00804662) {
        iVar2 = sat_s16((int)forced_charge_ramp - (int)cal_10b80);
        iVar2 = clamp((int)(short)iVar2,(int)cal_forced_charge_max,0x7fff);
        forced_charge_ramp = (short)iVar2;
        DAT_00804662 = 0;
      }
      DAT_008056fc = '\x01';
      sStack_28 = forced_charge_ramp;
      sStack_2c = forced_charge_ramp;
    }
  }
  if (bVar1) {
    DAT_00804662 = 0;
    if (DAT_00804664 != 0xffff) {
      DAT_00804664 = DAT_00804664 + 1;
    }
    if (cal_10b8e <= DAT_00804664) {
      iVar2 = sat_s16((int)cal_10b7e + (int)forced_charge_ramp);
      iVar2 = min((int)(short)iVar2,0);
      forced_charge_ramp = (short)iVar2;
      DAT_00804664 = 0;
    }
    if (-1 < forced_charge_ramp) {
      DAT_008056fc = '\0';
    }
    sStack_28 = forced_charge_ramp;
    sStack_2c = forced_charge_ramp;
  }
  if (acStack_14[0] != '\0') {
    if (cal_1461b == 0) {
      iVar2 = min((int)sStack_28,(int)asStack_10[0]);
      sStack_28 = (short)iVar2;
    }
    iVar2 = min((int)sStack_2c,(int)asStack_10[0]);
    sStack_2c = (short)iVar2;
  }
  if ((acStack_1c[0] == '\x01') && (acStack_24[0] == '\x01')) {
    if (((asStack_18[0] <= cal_temp_reference) && (cal_10b86 <= asStack_18[0])) &&
       (cal_10b88 <= asStack_20[0])) {
      iVar2 = min((int)sStack_28,(int)cal_10b84);
      sStack_28 = (short)iVar2;
      iVar2 = min((int)sStack_2c,(int)cal_spread_discharge_cap);
      sStack_2c = (short)iVar2;
    }
  }
  else if ((acStack_1c[0] == '\b') || (acStack_24[0] == '\b')) {
    iVar2 = min((int)sStack_28,(int)cal_dis_power_sensor_fault);
    sStack_28 = (short)iVar2;
    iVar2 = min((int)sStack_2c,(int)cal_dis_power_sensor_fault);
    sStack_2c = (short)iVar2;
  }
  dis_target_final = sStack_28;
  dis_limit_final = sStack_2c;
  return;
}

/* ---- limits_to_can at 0x1e78c, called by: final_limits */
/* [verified] zeroes the limits when not running, keeps limit and target in order, hands them to
   0x179, 0x169 and 0x166 */

void limits_to_can(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_000561bc();
    if (iVar1 == 1) {
      dis_target_out = 0;
      dis_limit_out = 0;
      chg_target_out = 0;
      chg_limit_out = 0;
    }
    else {
      dis_target_out = dis_target_final;
      dis_limit_out = dis_limit_final;
      chg_target_out = chg_target_final;
      chg_limit_out = chg_limit_final;
    }
  }
  else {
    dis_target_out = 0;
    dis_limit_out = 0;
    chg_target_out = 0;
    chg_limit_out = 0;
  }
  if (dis_target_out < chg_target_out) {
    dis_target_out = chg_target_out;
  }
  if (dis_limit_out < chg_limit_out) {
    dis_limit_out = chg_limit_out;
  }
  set_0x169_charge_target((int)chg_target_out);
  set_0x169_discharge_target((int)dis_target_out);
  set_0x179_charge_limit((int)chg_limit_out);
  set_0x179_discharge_limit((int)dis_limit_out);
  dis_sustained_final = get_sustained_discharge_limit();
  set_0x166_sustained_discharge_limit((int)dis_sustained_final);
  return;
}

/* ---- final_limits at 0x1e8d4, called by: final_limits_10ms */
/* [verified]  */

void final_limits(undefined4 param_1)

{
  discharge_limit_final();
  charge_limit_final();
  limits_to_can(param_1);
  return;
}

/* ---- charge_limit_final at 0x1e8f0, called by: final_limits */
/* [verified] adds: forced discharge of 220 or 400 W after block over-voltage, sensor fault cap,
   cold spread cap. Gives 0x804666 */

void charge_limit_final(void)

{
  bool bVar1;
  char cVar3;
  int iVar2;
  short sStack_38;
  short sStack_2c;
  short sStack_28;
  char acStack_24 [4];
  char acStack_20 [4];
  char acStack_1c [4];
  short asStack_18 [2];
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  undefined2 auStack_8 [2];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  auStack_8[0] = 0;
  acStack_c[0] = '\0';
  asStack_10[0] = 0;
  acStack_14[0] = '\0';
  asStack_18[0] = 0;
  acStack_1c[0] = '\0';
  acStack_20[0] = '\0';
  acStack_24[0] = '\0';
  sStack_28 = get_charge_target();
  sStack_2c = get_charge_limit();
  cVar3 = block_overvoltage_active();
  get_sensor_fault_power_cap(asStack_4,auStack_8,acStack_c);
  get_temperature_min(asStack_10,acStack_14);
  get_temperature_spread(asStack_18,acStack_1c);
  get_ima_mode(acStack_20,acStack_24);
  bVar1 = false;
  if ((acStack_24[0] == '\x01') && (acStack_20[0] == '\"')) {
    sStack_38 = cal_forced_discharge_mode_22;
  }
  else {
    sStack_38 = cal_forced_discharge_other;
  }
  if (DAT_00805708 == '\0') {
    if ((cVar3 == '\0') || (sStack_2c != 0)) {
      bVar1 = DAT_0080570a != '\0';
      if (!bVar1) {
        DAT_00804678 = 0;
        DAT_00804676 = 0;
        DAT_0080467a = 0;
        forced_discharge_ramp = 0;
      }
    }
    else {
      if (DAT_00804678 != 0xffff) {
        DAT_00804678 = DAT_00804678 + 1;
      }
      if (DAT_00804678 < cal_10bb4) {
        bVar1 = true;
      }
      else {
        DAT_00804678 = cal_10bb4;
        DAT_0080467a = 0;
        if (DAT_00804676 != 0xffff) {
          DAT_00804676 = DAT_00804676 + 1;
        }
        if (cal_10bb2 <= DAT_00804676) {
          iVar2 = sat_s16((int)cal_10ba8 + (int)forced_discharge_ramp);
          iVar2 = min((int)(short)iVar2,(int)sStack_38);
          forced_discharge_ramp = (short)iVar2;
          DAT_00804676 = 0;
        }
        DAT_0080570a = '\x01';
        sStack_28 = forced_discharge_ramp;
        sStack_2c = forced_discharge_ramp;
      }
    }
    if (bVar1) {
      DAT_00804676 = 0;
      if (DAT_0080467a != 0xffff) {
        DAT_0080467a = DAT_0080467a + 1;
      }
      if (cal_10bb6 <= DAT_0080467a) {
        iVar2 = sat_s16((int)forced_discharge_ramp - (int)cal_10ba6);
        iVar2 = sat_0_32767((int)(short)iVar2);
        forced_discharge_ramp = (short)iVar2;
        DAT_0080467a = 0;
      }
      if (forced_discharge_ramp < 1) {
        DAT_0080570a = '\0';
      }
      sStack_28 = forced_discharge_ramp;
      sStack_2c = forced_discharge_ramp;
    }
  }
  else {
    DAT_0080570a = '\0';
    sStack_28 = forced_discharge_ramp;
    sStack_2c = forced_discharge_ramp;
  }
  high_soc_forced_discharge_check((int)cVar3,acStack_20[0],acStack_24[0]);
  if (high_soc_forced_discharge != 0) {
    sStack_28 = sStack_38;
    sStack_2c = sStack_38;
  }
  if (acStack_c[0] != '\0') {
    if (cal_1461c == 0) {
      iVar2 = max((int)sStack_28,(int)asStack_4[0]);
      sStack_28 = (short)iVar2;
    }
    iVar2 = max((int)sStack_2c,(int)asStack_4[0]);
    sStack_2c = (short)iVar2;
  }
  if ((acStack_14[0] == '\x01') && (acStack_1c[0] == '\x01')) {
    if (((asStack_10[0] <= cal_temp_reference) && (cal_10bb0 <= asStack_10[0])) &&
       (cal_spread_charge_cap_from <= asStack_18[0])) {
      iVar2 = max((int)sStack_28,(int)cal_10bac);
      sStack_28 = (short)iVar2;
      iVar2 = max((int)sStack_2c,(int)cal_spread_charge_cap);
      sStack_2c = (short)iVar2;
    }
  }
  else if ((acStack_14[0] == '\b') || (acStack_1c[0] == '\b')) {
    iVar2 = max((int)sStack_28,(int)cal_chg_power_sensor_fault);
    sStack_28 = (short)iVar2;
    iVar2 = max((int)sStack_2c,(int)cal_chg_power_sensor_fault);
    sStack_2c = (short)iVar2;
  }
  chg_target_final = sStack_28;
  chg_limit_final = sStack_2c;
  return;
}

/* ---- high_soc_forced_discharge_check at 0x1ed08, called by: charge_limit_final */
/* [verified] 74 % SOC or more for cal_high_soc_delay while the battery charges at less than 500 W:
   charge limits become +220 or +400 W. In mode 0x22 it also sets regen_block, which moves 0x261.
   Released at 70 % SOC or after a 10 % drop */

void high_soc_forced_discharge_check(int param_1,int param_2,int param_3)

{
  int iVar1;
  sbyte sStack_20;
  short asStack_1c [2];
  short asStack_18 [2];
  short asStack_14 [2];
  char acStack_10 [4];
  char acStack_c [4];
  char acStack_8 [4];
  char cStack_4;
  
  cStack_4 = '\0';
  acStack_8[0] = '\0';
  acStack_c[0] = '\0';
  acStack_10[0] = '\0';
  asStack_14[0] = 0;
  asStack_18[0] = 0;
  asStack_1c[0] = 0;
  get_soc(asStack_18,acStack_c);
  get_battery_power_filtered(asStack_14,acStack_8);
  get_torque_request(asStack_1c,acStack_10);
  if ((acStack_8[0] == '\x01') && (acStack_c[0] == '\x01')) {
    if (high_soc_forced_discharge == 0) {
      sStack_20 = 0;
      if (DAT_0080570a == '\0') {
        regen_block = 0;
        DAT_00805708 = 0;
        if (asStack_18[0] < cal_high_soc_start) {
          DAT_00808474 = cal_high_soc_delay_inf;
        }
        if (((DAT_00808474 == 0) && (cal_10bc0 <= asStack_14[0])) &&
           (sStack_20 = 1, asStack_18[0] <= cal_high_soc_end)) {
          sStack_20 = 0;
          DAT_00808474 = cal_high_soc_delay_inf;
        }
      }
      else {
        cStack_4 = '\x01';
      }
    }
    else {
      sStack_20 = 1;
      cStack_4 = '\x01';
    }
  }
  else {
    regen_block = 0;
    DAT_00805708 = 1;
    sStack_20 = 0;
  }
  if (cStack_4 != '\0') {
    if ((param_3 == 1) && (param_2 == 0x22)) {
      if (regen_block == 0) {
        if (((acStack_10[0] == '\x01') && (-1 < asStack_1c[0])) && (DAT_00808476 == 0)) {
          regen_block = 1;
          DAT_0080467e = asStack_18[0];
        }
        else {
          if ((acStack_10[0] != '\x01') || (asStack_1c[0] < 0)) {
            DAT_00808476 = cal_10bbc;
          }
          if ((param_1 == 0) || (DAT_00808478 != 0)) {
            if (param_1 == 0) {
              DAT_00808478 = cal_10bba;
            }
            if (asStack_18[0] <= cal_high_soc_end) {
              sStack_20 = 0;
              DAT_00808474 = cal_high_soc_delay_inf;
            }
          }
          else {
            regen_block = 1;
            DAT_0080467e = asStack_18[0];
          }
        }
      }
      else {
        iVar1 = sat_s16((int)DAT_0080467e - (int)asStack_18[0]);
        DAT_0080467c = (short)iVar1;
        if (cal_high_soc_drop_end <= DAT_0080467c) {
          regen_block = 0;
          DAT_00805708 = 1;
          sStack_20 = 0;
        }
      }
    }
    else {
      regen_block = 0;
      if (asStack_18[0] <= cal_high_soc_end) {
        sStack_20 = 0;
        DAT_00808474 = cal_high_soc_delay_inf;
      }
    }
  }
  high_soc_forced_discharge = sStack_20;
  return;
}

/* ---- torque_limits_to_can at 0x1f028, called by: FUN_0001f0a0 */
/* [verified] every 10 ms: 0x261 */

void torque_limits_to_can(void)

{
  short sVar1;
  short asStack_8 [2];
  short asStack_4 [2];
  
  sVar1 = torque_limits(asStack_4,asStack_8);
  set_0x261_torque_max((int)sVar1);
  set_0x261_torque_min((int)asStack_4[0]);
  FUN_00056cf0((int)asStack_8[0]);
  return;
}

/* ---- get_regen_block_flag at 0x1f0ec, called by: torque_limits */
/* [verified]  */

int get_regen_block_flag(void)

{
  return (int)regen_block;
}

/* ---- final_limits_10ms at 0x1f130, called by: battery_control_10ms */
/* [verified] param 0 = running, otherwise all limits are zero */

void final_limits_10ms(undefined4 param_1)

{
  final_limits(param_1);
  FUN_0001f0a0();
  FUN_0001e6f0();
  FUN_0001e5fc();
  FUN_0001e6f8();
  FUN_0001e4a0();
  FUN_0001e340();
  return;
}

/* ---- calc_inverter_dc_power at 0x1f15c, called by: FUN_0001f588 */
/* [verified] motor ECU volts x DC current */

void calc_inverter_dc_power(void)

{
  int iVar1;
  undefined1 auStack_10 [4];
  short asStack_c [2];
  undefined1 auStack_8 [4];
  short asStack_4 [2];
  
  get_inverter_dc_current(asStack_4,auStack_8);
  get_dc_link_voltage(asStack_c,auStack_10);
  iVar1 = sat_s16(((int)asStack_c[0] * (int)asStack_4[0]) / 10000);
  inverter_dc_power = (short)iVar1;
  DAT_0080570d = worst_status2(auStack_8[0],auStack_10[0]);
  return;
}

/* ---- get_inverter_temperature_inf at 0x1f30c, called by: FUN_000199c4, FUN_000304a4 */
/* [inferred] 0x19C B0-1 */

void get_inverter_temperature_inf(short *param_1,char *param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  undefined1 auStack_10 [4];
  undefined1 auStack_c [4];
  undefined1 auStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  auStack_8[0] = 0;
  auStack_c[0] = 0;
  auStack_10[0] = 0;
  FUN_00053d0c(asStack_4,auStack_8);
  FUN_000555e4(auStack_c,auStack_10);
  cVar1 = worst_status3(auStack_8[0],auStack_c[0],auStack_10[0]);
  cVar2 = FUN_0001f25c();
  cVar3 = FUN_0001f1c4();
  if (cVar2 == '\0' && cVar3 == '\0') {
    if (((cVar1 == '\b') || (cVar1 == '\x04')) || (cVar1 == '\x02')) {
      DAT_00805710 = cVar1;
    }
    else if (cVar1 == '\x01') {
      inverter_temp_inf = asStack_4[0];
      DAT_00805710 = cVar1;
    }
    else if (cVar1 == '\0') {
      inverter_temp_inf = cal_10bc6;
      DAT_00805710 = cVar1;
    }
  }
  else {
    DAT_00805710 = '\b';
  }
  *param_1 = inverter_temp_inf;
  *param_2 = DAT_00805710;
  return;
}

/* ---- get_dc_link_voltage at 0x1f458, called by: FUN_00015874, FUN_00016e08, FUN_0001cb98, FUN_0001d300, calc_inverter_dc_power, dcdc_power_estimate, regen_torque_at_mcm_limit */
/* [verified] 0x111, 0.01 V */

void get_dc_link_voltage(short *param_1,char *param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  undefined1 auStack_10 [4];
  undefined1 auStack_c [4];
  undefined1 auStack_8 [4];
  short asStack_4 [2];
  
  get_0x111_dc_volts(asStack_4,auStack_8);
  FUN_000555e4(auStack_c,auStack_10);
  cVar1 = worst_status3(auStack_8[0],auStack_c[0],auStack_10[0]);
  cVar2 = dtc_active(0x23);
  cVar3 = FUN_0001f1c4();
  if (cVar3 == '\0' && cVar2 == '\0') {
    if (((cVar1 == '\b') || (cVar1 == '\x04')) || (cVar1 == '\x02')) {
      DAT_00805711 = cVar1;
    }
    else if (cVar1 == '\x01') {
      dc_link_v = asStack_4[0];
      DAT_00805711 = cVar1;
    }
    else if (cVar1 == '\0') {
      dc_link_v = cal_10bc8;
      DAT_00805711 = cVar1;
    }
  }
  else {
    DAT_00805711 = '\b';
  }
  *param_1 = dc_link_v;
  *param_2 = DAT_00805711;
  return;
}

/* ---- filter_battery_current at 0x1f594, called by: FUN_000209bc */
/* [verified] gain 0.1 per ms */

void filter_battery_current(void)

{
  FUN_000204e4();
  if (((DAT_00805712 == '\b') || (DAT_00805712 == '\x04')) || (DAT_00805712 == '\x02')) {
    DAT_00805713 = DAT_00805712;
  }
  else if (DAT_00805712 == '\x01') {
    low_pass_in_place(&battery_current_filt,(ushort *)0x80468a,(int)battery_current,
                      (uint)cal_battery_current_filter_gain);
    DAT_00805713 = DAT_00805712;
  }
  else if (DAT_00805712 == '\0') {
    battery_current_filt = cal_10c0e;
    DAT_00805713 = DAT_00805712;
  }
  return;
}

/* ---- calc_battery_power at 0x1f64c, called by: pack_measurements_10ms */
/* [verified] V*I/10000 = W, positive = discharge */

void calc_battery_power(void)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  
  iVar1 = worst_status2(DAT_00805712,DAT_00805714);
  cVar2 = (char)iVar1;
  if (((iVar1 == 8) || (iVar1 == 4)) || (iVar1 == 2)) {
    DAT_00805717 = cVar2;
  }
  else if (iVar1 == 1) {
    iVar1 = sat_s16(((int)pack_v * (int)battery_current) / 10000);
    battery_power = (short)iVar1;
    DAT_00805717 = cVar2;
  }
  else if (iVar1 == 0) {
    battery_power = cal_10bcc;
    DAT_00805717 = cVar2;
  }
  iVar1 = worst_status2(DAT_00805713,DAT_00805714);
  uVar3 = (undefined1)iVar1;
  if (((iVar1 == 8) || (iVar1 == 4)) || (iVar1 == 2)) {
    DAT_00805716 = uVar3;
  }
  else if (iVar1 == 1) {
    iVar1 = sat_s16(((int)pack_v * (int)battery_current_filt) / 10000);
    battery_power_filt = (short)iVar1;
    DAT_00805716 = uVar3;
  }
  else if (iVar1 == 0) {
    battery_power_filt = cal_10bcc;
    DAT_00805716 = uVar3;
  }
  DAT_00805715 = DAT_00805717 == '\x01';
  FUN_00056bc4(DAT_00805715);
  set_0x169_battery_power((int)battery_power);
  return;
}

/* ---- assign_block_temperatures at 0x1f808, called by: pack_measurements_10ms */
/* [verified] gives each block the reading of its sensor */

void assign_block_temperatures(void)

{
  int iStack_c;
  int iStack_4;
  
  read_temperature_sensors();
  if (((DAT_00805718 == '\b') || (DAT_00805718 == '\x04')) || (DAT_00805718 == '\x02')) {
    DAT_00805719 = DAT_00805718;
  }
  else if (DAT_00805718 == '\x01') {
    for (iStack_4 = 0; iStack_4 < cal_block_count_cal; iStack_4 = iStack_4 + 1) {
      block_temp[iStack_4] = temp_sensor[table_block_to_sensor[iStack_4] + -1];
    }
    DAT_00805719 = DAT_00805718;
  }
  else if (DAT_00805718 == '\0') {
    for (iStack_c = 0; iStack_c < cal_block_count_cal; iStack_c = iStack_c + 1) {
      block_temp[iStack_c] = cal_10c10;
    }
    DAT_00805719 = DAT_00805718;
  }
  return;
}

/* ---- battery_temperature_min_max at 0x1f958, called by: pack_measurements_10ms */
/* [verified] the reported temperature follows the coldest reading below 25 degC, else the hottest
    */

void battery_temperature_min_max(void)

{
  int iVar1;
  int iStack_c;
  short sStack_8;
  short sStack_4;
  
  if (((DAT_00805719 == '\b') || (DAT_00805719 == '\x04')) || (DAT_00805719 == '\x02')) {
    DAT_0080571c = DAT_00805719;
  }
  else if (DAT_00805719 == '\x01') {
    sStack_4 = -0x8000;
    sStack_8 = 0x7fff;
    for (iStack_c = 0; iStack_c < cal_block_count_cal; iStack_c = iStack_c + 1) {
      if (sStack_4 < block_temp[iStack_c]) {
        sStack_4 = block_temp[iStack_c];
      }
      if (block_temp[iStack_c] < sStack_8) {
        sStack_8 = block_temp[iStack_c];
      }
    }
    battery_temp_max = sStack_4;
    battery_temp_min = sStack_8;
    iVar1 = sat_s16((int)sStack_4 - (int)sStack_8);
    battery_temp_spread = (short)iVar1;
    DAT_0080571c = DAT_00805719;
    if (DAT_0080571b == '\0') {
      DAT_0080571b = '\x01';
      battery_temp_max_slow = battery_temp_max;
      battery_temp_min_slow = battery_temp_min;
    }
    else {
      iVar1 = sat_s16((int)battery_temp_max_slow - (int)battery_temp_max);
      if (battery_temp_max < battery_temp_max_slow) {
        if (cal_10bce <= (short)iVar1) {
          iVar1 = sat_s16((int)battery_temp_max_slow - (int)cal_10bd0);
          battery_temp_max_slow = (short)iVar1;
        }
      }
      else {
        battery_temp_max_slow = battery_temp_max;
      }
      iVar1 = sat_s16((int)battery_temp_min - (int)battery_temp_min_slow);
      if (battery_temp_min_slow < battery_temp_min) {
        if (cal_10bce <= (short)iVar1) {
          iVar1 = sat_s16((int)cal_10bd0 + (int)battery_temp_min_slow);
          battery_temp_min_slow = (short)iVar1;
        }
      }
      else {
        battery_temp_min_slow = battery_temp_min;
      }
    }
    if (cal_temp_reference < battery_temp_min_slow) {
      battery_temp_reported = battery_temp_max_slow;
    }
    else {
      battery_temp_reported = battery_temp_min_slow;
    }
  }
  else if (DAT_00805719 == '\0') {
    battery_temp_max = cal_10bd4;
    battery_temp_min = cal_10bd6;
    battery_temp_spread = cal_10bd2;
    DAT_0080571c = DAT_00805719;
    battery_temp_max_slow = cal_10bd4;
    battery_temp_min_slow = cal_10bd6;
    battery_temp_reported = cal_10c10;
  }
  DAT_0080571a = DAT_0080571c == '\x01';
  FUN_00056d08(DAT_0080571a);
  set_0x307_temperature((int)battery_temp_reported);
  return;
}

/* ---- filter_block_voltages at 0x1fcdc, called by: pack_measurements_10ms */
/* WARNING: Removing unreachable block (mem,0x0001fe70) */
/* WARNING: Removing unreachable block (mem,0x0001fea0) */
/* WARNING: Removing unreachable block (mem,0x0001fe7c) */
/* WARNING: Removing unreachable block (mem,0x0001feb0) */
/* [verified]  */

void filter_block_voltages(void)

{
  char cVar2;
  int iVar1;
  int iStack_34;
  short asStack_2c [20];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  get_block_voltages_raw(asStack_2c,&DAT_0080571f,acStack_4);
  cVar2 = dtc_active(0x23);
  if ((cVar2 == '\0') && (acStack_4[0] != '\b')) {
    if ((acStack_4[0] == '\x04') || (acStack_4[0] == '\x02')) {
      DAT_0080571e = acStack_4[0];
    }
    else if (acStack_4[0] == '\x01') {
      if (DAT_0080571d == '\0') {
        DAT_0080571d = '\x01';
      }
      else {
        for (iStack_34 = 0; iStack_34 < cal_block_count_cal; iStack_34 = iStack_34 + 1) {
          if (DAT_0080571f == '\0') {
            block_v_filter_gain[iStack_34] = table_block_v_filter_gain[iStack_34];
          }
          else {
            block_v_filter_gain[iStack_34] =
                 table_block_v_filter_gain[(cal_block_count_cal + -1) - iStack_34];
          }
          iVar1 = mul_div((int)asStack_2c[iStack_34] - (int)block_v_prev[iStack_34],
                          (uint)block_v_filter_gain[iStack_34],0x10000);
          iVar1 = sat_s16(block_v_prev[iStack_34] + iVar1);
          block_v[iStack_34] = (short)iVar1;
        }
        DAT_0080571e = acStack_4[0];
      }
    }
    else if (acStack_4[0] == '\0') {
      for (iStack_34 = 0; iStack_34 < cal_block_count_cal; iStack_34 = iStack_34 + 1) {
        block_v[iStack_34] = cal_10bd8;
      }
      DAT_0080571e = acStack_4[0];
    }
  }
  else {
    DAT_0080571e = '\b';
  }
  for (iStack_34 = 0; iStack_34 < cal_block_count_cal; iStack_34 = iStack_34 + 1) {
    block_v_prev[iStack_34] = asStack_2c[iStack_34];
  }
  return;
}

/* ---- pack_voltage_min_max at 0x20018, called by: pack_measurements_10ms */
/* [verified] per-group and overall block min and max, pack voltage = sum of the blocks */

void pack_voltage_min_max(void)

{
  char cVar2;
  int iVar1;
  short sStack_24;
  uint uStack_20;
  int iStack_1c;
  short sStack_18;
  short sStack_14;
  int iStack_10;
  short sStack_c;
  short sStack_8;
  
  cVar2 = dtc_active(0x23);
  if ((cVar2 == '\0') && (DAT_0080571e != '\b')) {
    if ((DAT_0080571e == '\x04') || (DAT_0080571e == '\x02')) {
      DAT_00805714 = DAT_0080571e;
    }
    else if (DAT_0080571e == '\x01') {
      sStack_8 = 0;
      sStack_c = 0x7fff;
      for (iStack_10 = 0; iStack_10 < cal_group_count; iStack_10 = iStack_10 + 1) {
        sStack_14 = 0;
        sStack_18 = 0x7fff;
        for (iStack_1c = 0; iStack_1c < cal_block_count_cal; iStack_1c = iStack_1c + 1) {
          if (table_block_to_group[iStack_1c] == iStack_10) {
            if (sStack_14 < block_v[iStack_1c]) {
              sStack_14 = block_v[iStack_1c];
            }
            if (block_v[iStack_1c] < sStack_18) {
              sStack_18 = block_v[iStack_1c];
            }
          }
        }
        group_v_max[iStack_10] = sStack_14;
        group_v_min[iStack_10] = sStack_18;
        iVar1 = sat_s16((int)group_v_max[iStack_10] - (int)group_v_min[iStack_10]);
        group_v_spread[iStack_10] = (short)iVar1;
        uStack_20 = (uint)cal_cells_per_block;
        if (uStack_20 == 0) {
          uStack_20 = 1;
        }
        iVar1 = sat_s16((int)group_v_max[iStack_10] / (int)uStack_20 - (int)cal_imbalance_offset);
        group_spread_limit[iStack_10] = (short)iVar1;
        if (sStack_8 < group_v_max[iStack_10]) {
          sStack_8 = group_v_max[iStack_10];
        }
        if (group_v_min[iStack_10] < sStack_c) {
          sStack_c = group_v_min[iStack_10];
        }
      }
      block_v_max = sStack_8;
      block_v_min = sStack_c;
      sStack_24 = 0;
      for (iStack_1c = 0; iStack_1c < cal_block_count_cal; iStack_1c = iStack_1c + 1) {
        iVar1 = sat_s16((int)block_v[iStack_1c] + (int)sStack_24);
        sStack_24 = (short)iVar1;
      }
      pack_v = sStack_24;
      DAT_00805714 = DAT_0080571e;
    }
    else if (DAT_0080571e == '\0') {
      for (iStack_1c = 0; iStack_1c < cal_group_count; iStack_1c = iStack_1c + 1) {
        group_v_spread[iStack_1c] = cal_10c06;
        group_spread_limit[iStack_1c] = cal_10c0c;
      }
      block_v_max = cal_10c08;
      block_v_min = cal_10c0a;
      pack_v = cal_10c04;
      DAT_00805714 = DAT_0080571e;
    }
  }
  else {
    DAT_00805714 = '\b';
  }
  return;
}

/* ---- read_temperature_sensors at 0x205c4, called by: assign_block_temperatures */
/* [verified]  */

void read_temperature_sensors(void)

{
  char cVar1;
  int iStack_20;
  short asStack_18 [10];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  FUN_00056f40(asStack_18,acStack_4);
  cVar1 = dtc_active(0x2c);
  if ((cVar1 == '\0') && (acStack_4[0] != '\b')) {
    if ((acStack_4[0] == '\x04') || (acStack_4[0] == '\x02')) {
      DAT_00805718 = acStack_4[0];
    }
    else if (acStack_4[0] == '\x01') {
      for (iStack_20 = 0; iStack_20 < cal_temp_sensor_count; iStack_20 = iStack_20 + 1) {
        temp_sensor[iStack_20] = asStack_18[iStack_20];
      }
      DAT_00805718 = acStack_4[0];
    }
    else if (acStack_4[0] == '\0') {
      for (iStack_20 = 0; iStack_20 < cal_temp_sensor_count; iStack_20 = iStack_20 + 1) {
        temp_sensor[iStack_20] = cal_10c10;
      }
      DAT_00805718 = acStack_4[0];
    }
  }
  else {
    DAT_00805718 = '\b';
  }
  return;
}

/* ---- get_battery_current at 0x20768, called by: FUN_000160c8, battery_state_inputs, current_stuck_check, current_vs_mcm_check */
/* [verified] unfiltered, 0.01 A */

void get_battery_current(short *param_1,undefined1 *param_2)

{
  *param_1 = battery_current;
  *param_2 = DAT_00805712;
  return;
}

/* ---- get_battery_current_filtered at 0x20780, called by: FUN_00021f9c, FUN_000282d0, FUN_0002a620, battery_deterioration_limits_inf, battery_deterioration_voltage_inf, battery_heat_estimate, block_voltage_lower_limit, block_voltage_upper_limit, discharge_limit_low_block_voltage, soc_detect_from_power_limits, soc_detect_full_overvoltage, soc_filter_current and 3 more */
/* [verified] 0.01 A, positive = discharge */

void get_battery_current_filtered(short *param_1,undefined1 *param_2)

{
  *param_1 = battery_current_filt;
  *param_2 = DAT_00805713;
  return;
}

/* ---- get_battery_power at 0x20798, called by: FUN_00018f2c, dcdc_power_estimate */
/* [verified] W */

void get_battery_power(short *param_1,undefined1 *param_2)

{
  *param_1 = battery_power;
  *param_2 = DAT_00805717;
  return;
}

/* ---- get_battery_power_filtered at 0x207b0, called by: charge_limit_overvoltage, charge_limit_peak_timer, charge_limit_peak_timer_unheated, discharge_limit_low_block_voltage, discharge_limit_peak_timer, discharge_limit_peak_timer_unheated, discharge_limit_undervoltage, high_soc_forced_discharge_check */
/* [verified] W */

void get_battery_power_filtered(short *param_1,undefined1 *param_2)

{
  *param_1 = battery_power_filt;
  *param_2 = DAT_00805716;
  return;
}

/* ---- get_block_temperatures at 0x207c8, called by: FUN_00029724, FUN_000298dc, soc_inputs_10ms */
/* [verified]  */

void get_block_temperatures(int param_1,undefined1 *param_2)

{
  int local_4;
  
  for (local_4 = 0; local_4 < cal_block_count_cal; local_4 = local_4 + 1) {
    *(short *)(local_4 * 2 + param_1) = block_temp[local_4];
  }
  *param_2 = DAT_00805719;
  return;
}

/* ---- get_temperatures_slow at 0x2080c, called by: charge_limit_maps, discharge_limit_maps, limit_reason_flags */
/* [verified] max and min with slow release, used by the power maps */

void get_temperatures_slow(short *param_1,short *param_2,undefined1 *param_3)

{
  *param_1 = battery_temp_max_slow;
  *param_2 = battery_temp_min_slow;
  *param_3 = DAT_0080571c;
  return;
}

/* ---- get_temperature_spread at 0x20870, called by: charge_limit_final, discharge_limit_final, fan_level_temperature_spread */
/* [verified]  */

void get_temperature_spread(short *param_1,undefined1 *param_2)

{
  *param_1 = battery_temp_spread;
  *param_2 = DAT_0080571c;
  return;
}

/* ---- get_temperature_max at 0x20888, called by: FUN_00017b7c, FUN_00017ec0, FUN_00018a34, FUN_00018f2c, FUN_0001ac3c, FUN_0002a34c, FUN_0002a3f4, FUN_0002a54c, FUN_0002a620, battery_heat_state, block_voltage_upper_limit, charge_limit_overheat and 8 more */
/* [verified] 0.1 degC */

void get_temperature_max(short *param_1,undefined1 *param_2)

{
  *param_1 = battery_temp_max;
  *param_2 = DAT_0080571c;
  return;
}

/* ---- get_temperature_min at 0x208a0, called by: FUN_000157b8, FUN_00017b7c, FUN_00019f54, FUN_0001e340, FUN_000282d0, FUN_000298dc, FUN_0002a134, FUN_0002a34c, FUN_0002a3f4, FUN_0002a54c, FUN_0002a620, battery_deterioration_limits_inf and 14 more */
/* [verified] 0.1 degC */

void get_temperature_min(short *param_1,undefined1 *param_2)

{
  *param_1 = battery_temp_min;
  *param_2 = DAT_0080571c;
  return;
}

/* ---- get_pack_voltage at 0x208b8, called by: FUN_00015874, FUN_0001cb98, FUN_0001e5fc, FUN_00022710, battery_deterioration_limits_inf, battery_heat_estimate, pack_overvoltage_check, pack_undervoltage_check */
/* [verified] 0.01 V */

void get_pack_voltage(short *param_1,undefined1 *param_2)

{
  *param_1 = pack_v;
  *param_2 = DAT_00805714;
  return;
}

/* ---- get_block_voltages at 0x208d0, called by: FUN_00029ae4, FUN_0002a134, soc_inputs_10ms */
/* [verified] 0.01 V */

void get_block_voltages(int param_1,undefined1 *param_2)

{
  int local_4;
  
  for (local_4 = 0; local_4 < cal_block_count_cal; local_4 = local_4 + 1) {
    *(short *)(local_4 * 2 + param_1) = block_v[local_4];
  }
  *param_2 = DAT_0080571e;
  return;
}

/* ---- get_group_voltage_spread at 0x20914, called by: FUN_0002a54c, FUN_0002a620, battery_deterioration_limits_inf, battery_deterioration_voltage_inf, block_imbalance_check */
/* [verified] per group: max - min, and the limit it is compared with */

void get_group_voltage_spread(int param_1,int param_2,undefined1 *param_3)

{
  int local_4;
  
  for (local_4 = 0; local_4 < cal_group_count; local_4 = local_4 + 1) {
    *(short *)(local_4 * 2 + param_1) = group_v_spread[local_4];
    *(short *)(local_4 * 2 + param_2) = group_spread_limit[local_4];
  }
  *param_3 = DAT_00805714;
  return;
}

/* ---- get_block_voltage_max at 0x2096c, called by: FUN_00022710, block_overvoltage_active, block_overvoltage_check */
/* [verified] 0.01 V */

void get_block_voltage_max(short *param_1,undefined1 *param_2)

{
  *param_1 = block_v_max;
  *param_2 = DAT_00805714;
  return;
}

/* ---- get_block_voltage_min at 0x20984, called by: FUN_00022710, battery_deterioration_limits_inf, battery_deterioration_voltage_inf, block_undervoltage_check, discharge_limit_low_block_voltage, low_voltage_cutoff_flag_inf, undervoltage_flags */
/* [verified] 0.01 V */

void get_block_voltage_min(short *param_1,undefined1 *param_2)

{
  *param_1 = block_v_min;
  *param_2 = DAT_00805714;
  return;
}

/* ---- pack_measurements_10ms at 0x2099c, called by: battery_control_10ms */
/* [verified]  */

void pack_measurements_10ms(void)

{
  filter_block_voltages();
  pack_voltage_min_max();
  assign_block_temperatures();
  battery_temperature_min_max();
  FUN_00020764();
  calc_battery_power();
  return;
}

/* ---- get_torque_request at 0x210e0, called by: FUN_00018f2c, battery_history_10ms, current_stuck_check, discharge_limit_hold_request_inf, high_soc_forced_discharge_check, torque_limits */
/* [verified] 0x115 B1-2, 0.02 Nm */

void get_torque_request(short *param_1,char *param_2)

{
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_0x115_torque_request(asStack_4,acStack_8);
  if (acStack_8[0] == '\b') {
    DAT_0080572c = '\b';
  }
  else if ((acStack_8[0] == '\x04') || (acStack_8[0] == '\x02')) {
    DAT_0080572c = acStack_8[0];
  }
  else if (acStack_8[0] == '\x01') {
    torque_request = asStack_4[0];
    DAT_0080572c = acStack_8[0];
  }
  else if (acStack_8[0] == '\0') {
    torque_request = cal_10c12;
    DAT_0080572c = acStack_8[0];
  }
  *param_1 = torque_request;
  *param_2 = DAT_0080572c;
  return;
}

/* ---- get_0x115_b6 at 0x211d4, called by: FUN_0001cf3c, battery_state_inputs */
/* [verified]  */

void get_0x115_b6(byte *param_1,char *param_2)

{
  char acStack_8 [4];
  byte abStack_4 [4];
  
  abStack_4[0] = 0;
  acStack_8[0] = '\0';
  FUN_00056a48(abStack_4,acStack_8);
  if (((acStack_8[0] == '\b') || (acStack_8[0] == '\x04')) || (acStack_8[0] == '\x02')) {
    DAT_0080572e = acStack_8[0];
  }
  else if (acStack_8[0] == '\x01') {
    DAT_0080572d = abStack_4[0];
    DAT_0080572e = acStack_8[0];
  }
  else if (acStack_8[0] == '\0') {
    DAT_0080572d = cal_14649;
    DAT_0080572e = acStack_8[0];
  }
  *param_1 = DAT_0080572d;
  *param_2 = DAT_0080572e;
  return;
}

/* ---- get_ima_mode at 0x212c0, called by: FUN_0001ce50, FUN_0001e4a0, charge_limit_final, contactor_and_ready_flags_inf */
/* [verified] 0x115 B0. 0x22 is the mode the limit code tests for */

void get_ima_mode(byte *param_1,char *param_2)

{
  char acStack_8 [4];
  byte abStack_4 [4];
  
  abStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_0x115_mode(abStack_4,acStack_8);
  if (((acStack_8[0] == '\b') || (acStack_8[0] == '\x04')) || (acStack_8[0] == '\x02')) {
    DAT_00805730 = acStack_8[0];
  }
  else if (acStack_8[0] == '\x01') {
    DAT_0080572f = abStack_4[0];
    DAT_00805730 = acStack_8[0];
  }
  else if (acStack_8[0] == '\0') {
    DAT_0080572f = cal_1464a;
    DAT_00805730 = acStack_8[0];
  }
  *param_1 = DAT_0080572f;
  *param_2 = DAT_00805730;
  return;
}

/* ---- get_vehicle_speed at 0x21684, called by: FUN_0001a4d4, FUN_0001ac3c, battery_fan_level, charge_state_check_inf, discharge_limit_hold_request_inf, soc_detect_full_overvoltage, temperature_sensor_check */
/* [verified] km/h */

void get_vehicle_speed(short *param_1,char *param_2)

{
  char cVar1;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_0x158_speed(asStack_4,acStack_8);
  cVar1 = FUN_00020fc4();
  if ((cVar1 == '\0') && (acStack_8[0] != '\b')) {
    if ((acStack_8[0] == '\x04') || (acStack_8[0] == '\x02')) {
      DAT_00805734 = acStack_8[0];
    }
    else if (acStack_8[0] == '\x01') {
      DAT_0080478e = asStack_4[0];
      DAT_00805734 = acStack_8[0];
    }
    else if (acStack_8[0] == '\0') {
      DAT_0080478e = cal_10c1a;
      DAT_00805734 = acStack_8[0];
    }
  }
  else {
    DAT_00805734 = '\b';
  }
  *param_1 = DAT_0080478e;
  *param_2 = DAT_00805734;
  return;
}

/* ---- get_inverter_dc_current at 0x21bf8, called by: calc_inverter_dc_power, current_vs_mcm_check */
/* [verified] 0x19C B2-3 */

void get_inverter_dc_current(short *param_1,char *param_2)

{
  char acStack_10 [4];
  char acStack_c [4];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_0x19c_dc_current(asStack_4,acStack_8);
  get_0x111_state(acStack_c,acStack_10);
  if (((acStack_8[0] == '\b') || (acStack_8[0] == '\x04')) || (acStack_8[0] == '\x02')) {
    DAT_0080573f = acStack_8[0];
  }
  else if (acStack_8[0] == '\x01') {
    if ((acStack_10[0] == '\x01') &&
       (((acStack_c[0] == '\b' || (acStack_c[0] == 'H')) || (acStack_c[0] == -0x78)))) {
      inverter_dc_current = asStack_4[0];
      DAT_0080573f = acStack_8[0];
    }
    else if (((acStack_10[0] == '\x01') && (DAT_0080573e == '\x01')) && (motor_rpm == 0)) {
      inverter_dc_current = 0;
      DAT_0080573f = acStack_8[0];
    }
    else {
      DAT_0080573f = '\x02';
    }
  }
  else if (acStack_8[0] == '\0') {
    inverter_dc_current = cal_10c1c;
    DAT_0080573f = acStack_8[0];
  }
  *param_1 = inverter_dc_current;
  *param_2 = DAT_0080573f;
  return;
}

/* ---- get_motor_speed at 0x21d64, called by: FUN_00015874, FUN_00017b7c, FUN_00018f2c, FUN_0001a4d4, FUN_0001ac3c, FUN_0001e5fc, FUN_0001e6f8, FUN_000309f8, battery_fan_level, battery_heat_estimate, regen_torque_at_mcm_limit, soc_detect_full_overvoltage and 2 more */
/* [verified] 0x111, rpm */

void get_motor_speed(short *param_1,char *param_2)

{
  char acStack_14 [4];
  char acStack_10 [4];
  char cStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_0x111_rpm(asStack_4,acStack_8);
  cStack_c = FUN_00021990();
  get_0x111_state(acStack_10,acStack_14);
  if ((acStack_14[0] == '\x01') && (cStack_c != '\0')) {
    if ((acStack_10[0] == '\0') || (acStack_10[0] == '\x01')) {
      acStack_8[0] = '\0';
    }
    else if (acStack_10[0] == '\x10') {
      acStack_8[0] = '\x02';
    }
    else {
      acStack_8[0] = '\b';
    }
  }
  if (((acStack_8[0] == '\b') || (acStack_8[0] == '\x04')) || (acStack_8[0] == '\x02')) {
    DAT_0080573e = acStack_8[0];
  }
  else if (acStack_8[0] == '\x01') {
    motor_rpm = asStack_4[0];
    DAT_0080573e = acStack_8[0];
  }
  else if (acStack_8[0] == '\0') {
    motor_rpm = cal_10c1e;
    DAT_0080573e = acStack_8[0];
  }
  *param_1 = motor_rpm;
  *param_2 = DAT_0080573e;
  return;
}

/* ---- report_monitor_done at 0x22668, called by: FUN_000187e4, FUN_0001cfe8, battery_deterioration_check, charge_state_check_inf */
/* [verified] in-use monitor counters */

void report_monitor_done(int param_1,undefined1 param_2,undefined1 param_3)

{
  if (param_1 == 0x3f) {
    DAT_00805748 = param_3;
    DAT_0080574c = param_2;
  }
  if (param_1 == 0x44) {
    DAT_00805749 = param_3;
    DAT_0080574d = param_2;
  }
  if (param_1 == 0x4a) {
    DAT_0080574a = param_3;
    DAT_0080574e = param_2;
  }
  if (param_1 == 0x4e) {
    DAT_0080574b = param_3;
    DAT_0080574f = param_2;
  }
  return;
}

/* ---- temperature_history_value_inf at 0x230a0, called by: FUN_00022bb8 */
/* [inferred]  */

void temperature_history_value_inf(void)

{
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_max(asStack_4,acStack_8);
  get_temperature_min(asStack_c,acStack_10);
  if ((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) {
    if (cal_temp_reference < asStack_c[0]) {
      DAT_008047c6 = asStack_4[0];
    }
    else {
      DAT_008047c6 = asStack_c[0];
    }
  }
  return;
}

/* ---- battery_history_10ms at 0x23114, called by: battery_control_10ms */
/* [verified]  */

void battery_history_10ms(void)

{
  undefined1 auStack_4 [4];
  
  FUN_000228a0();
  get_torque_request(0x8047d8,auStack_4);
  DAT_0080575e = FUN_00021058();
  FUN_00022ba0();
  return;
}

/* ---- discharge_limit_overheat at 0x23308, called by: discharge_limit_combine */
/* [verified] lowers the three limits step by step in battery heat state 2, back up in state 0 */

void discharge_limit_overheat(void)

{
  int iVar1;
  short sVar2;
  short sStack_14;
  short sStack_10;
  short sStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_temperature_max(asStack_4,acStack_8);
  if (DAT_00805761 == '\0') {
    sStack_c = dis_map_peak;
    sStack_10 = dis_map_2nd;
    sStack_14 = dis_map_cont;
    DAT_00805761 = '\x01';
  }
  else {
    sStack_c = dis_heat_peak;
    sStack_10 = dis_heat_2nd;
    sStack_14 = dis_heat_cont;
  }
  if (acStack_8[0] == '\x01') {
    iVar1 = sat_s16((int)cal_overheat_reference - (int)asStack_4[0]);
    sVar2 = (short)iVar1;
    if (battery_heat_level == 2) {
      iVar1 = lookup_1d(&map_dis_overheat_step_peak,(int)sVar2);
      DAT_008047ec = (short)iVar1;
      iVar1 = lookup_1d(&map_dis_overheat_step_2nd,(int)sVar2);
      DAT_008047e6 = (short)iVar1;
      iVar1 = lookup_1d(&map_dis_overheat_step_cont,(int)sVar2);
      DAT_008047e0 = (short)iVar1;
      DAT_00805760 = '\x01';
      if (DAT_008047f2 != 0xffff) {
        DAT_008047f2 = DAT_008047f2 + 1;
      }
      DAT_008047f4 = 0;
      if (cal_10d16 <= DAT_008047f2) {
        iVar1 = sat_s16((int)dis_heat_peak - (int)DAT_008047ec);
        sStack_c = (short)iVar1;
        iVar1 = sat_s16((int)dis_heat_2nd - (int)DAT_008047e6);
        sStack_10 = (short)iVar1;
        iVar1 = sat_s16((int)dis_heat_cont - (int)DAT_008047e0);
        sStack_14 = (short)iVar1;
        DAT_008047f2 = 0;
      }
    }
    else if (battery_heat_level != 1) {
      if (DAT_00805760 == '\0') {
        DAT_008047f0 = cal_10cb2;
        DAT_008047ea = cal_10cb0;
        DAT_008047e4 = cal_10cae;
      }
      else {
        iVar1 = lookup_1d(&map1d_1025c,(int)sVar2);
        DAT_008047f0 = (short)iVar1;
        iVar1 = lookup_1d(&map1d_10244,(int)sVar2);
        DAT_008047ea = (short)iVar1;
        iVar1 = lookup_1d(&map1d_1022c,(int)sVar2);
        DAT_008047e4 = (short)iVar1;
      }
      if (DAT_008047f4 != 0xffff) {
        DAT_008047f4 = DAT_008047f4 + 1;
      }
      DAT_008047f2 = 0;
      if (cal_10d18 <= DAT_008047f4) {
        iVar1 = sat_s16((int)DAT_008047f0 + (int)dis_heat_peak);
        sStack_c = (short)iVar1;
        iVar1 = sat_s16((int)DAT_008047ea + (int)dis_heat_2nd);
        sStack_10 = (short)iVar1;
        iVar1 = sat_s16((int)DAT_008047e4 + (int)dis_heat_cont);
        sStack_14 = (short)iVar1;
        DAT_008047f4 = 0;
      }
    }
  }
  else {
    DAT_008047f4 = 0;
    DAT_008047f2 = 0;
    if (acStack_8[0] == '\b') {
      DAT_00805761 = '\0';
      sStack_c = cal_10c4a;
      sStack_10 = cal_10c46;
      sStack_14 = cal_10c42;
    }
  }
  if (dis_map_peak < cal_dis_overheat_floor_peak) {
    dis_heat_peak = cal_dis_overheat_floor_peak;
  }
  else {
    iVar1 = clamp((int)sStack_c,(int)cal_dis_overheat_floor_peak,(int)dis_map_peak);
    dis_heat_peak = (short)iVar1;
  }
  if (dis_map_2nd < cal_dis_overheat_floor_2nd) {
    dis_heat_2nd = cal_dis_overheat_floor_2nd;
  }
  else {
    iVar1 = clamp((int)sStack_10,(int)cal_dis_overheat_floor_2nd,(int)dis_map_2nd);
    dis_heat_2nd = (short)iVar1;
  }
  if (dis_map_cont < cal_dis_overheat_floor_cont) {
    dis_heat_cont = cal_dis_overheat_floor_cont;
  }
  else {
    iVar1 = clamp((int)sStack_14,(int)cal_dis_overheat_floor_cont,(int)dis_map_cont);
    dis_heat_cont = (short)iVar1;
  }
  if (((dis_heat_peak == dis_map_peak) && (dis_heat_2nd == dis_map_2nd)) &&
     (dis_heat_cont == dis_map_cont)) {
    DAT_00805760 = '\0';
  }
  return;
}

/* ---- charge_limit_overheat at 0x23770, called by: charge_limit_combine */
/* [verified] same for charge */

void charge_limit_overheat(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iStack_14;
  int iStack_10;
  int iStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_temperature_max(asStack_4,acStack_8);
  sVar1 = chg_heat_cont;
  sVar2 = chg_heat_2nd;
  sVar3 = chg_heat_peak;
  if (DAT_00805763 == '\0') {
    DAT_00805763 = '\x01';
    sVar1 = chg_map_cont;
    sVar2 = chg_map_2nd;
    sVar3 = chg_map_peak;
  }
  iStack_c = (int)sVar3;
  iStack_10 = (int)sVar2;
  iStack_14 = (int)sVar1;
  if (acStack_8[0] == '\x01') {
    iVar4 = (int)cal_overheat_reference - (int)asStack_4[0];
    if (battery_heat_level == 2) {
      iVar5 = lookup_1d(&map_chg_overheat_step_peak,iVar4);
      DAT_00804808 = (short)iVar5;
      iVar5 = lookup_1d(&map_chg_overheat_step_2nd,iVar4);
      DAT_00804802 = (short)iVar5;
      iVar4 = lookup_1d(&map_chg_overheat_step_cont,iVar4);
      DAT_008047fc = (short)iVar4;
      DAT_00805762 = '\x01';
      if (DAT_0080480e != 0xffff) {
        DAT_0080480e = DAT_0080480e + 1;
      }
      DAT_00804810 = 0;
      if (cal_10dec <= DAT_0080480e) {
        iStack_c = (int)DAT_00804808 + (int)chg_heat_peak;
        iStack_10 = (int)DAT_00804802 + (int)chg_heat_2nd;
        iStack_14 = (int)DAT_008047fc + (int)chg_heat_cont;
        DAT_0080480e = 0;
      }
    }
    else if (battery_heat_level != 1) {
      if (DAT_00805762 == '\0') {
        DAT_0080480c = cal_10d8a;
        DAT_00804806 = cal_10d88;
        DAT_00804800 = cal_10d86;
      }
      else {
        iVar5 = lookup_1d(&map1d_102a4,iVar4);
        DAT_0080480c = (short)iVar5;
        iVar5 = lookup_1d(&map1d_1028c,iVar4);
        DAT_00804806 = (short)iVar5;
        iVar4 = lookup_1d(&map1d_10274,iVar4);
        DAT_00804800 = (short)iVar4;
      }
      if (DAT_00804810 != 0xffff) {
        DAT_00804810 = DAT_00804810 + 1;
      }
      DAT_0080480e = 0;
      if (cal_10dee <= DAT_00804810) {
        iStack_c = (int)chg_heat_peak - (int)DAT_0080480c;
        iStack_10 = (int)chg_heat_2nd - (int)DAT_00804806;
        iStack_14 = (int)chg_heat_cont - (int)DAT_00804800;
        DAT_00804810 = 0;
      }
    }
  }
  else {
    DAT_0080480e = 0;
    DAT_00804810 = 0;
    if (acStack_8[0] == '\b') {
      DAT_00805763 = '\0';
      iStack_c = (int)cal_10d22;
      iStack_10 = (int)cal_10d1e;
      iStack_14 = (int)cal_10d1a;
    }
  }
  if (cal_10d24 < chg_map_peak) {
    chg_heat_peak = cal_10d24;
  }
  else {
    iVar4 = clamp(iStack_c,(int)chg_map_peak,(int)cal_10d24);
    chg_heat_peak = (short)iVar4;
  }
  if (cal_10d20 < chg_map_2nd) {
    chg_heat_2nd = cal_10d20;
  }
  else {
    iVar4 = clamp(iStack_10,(int)chg_map_2nd,(int)cal_10d20);
    chg_heat_2nd = (short)iVar4;
  }
  if (cal_10d1c < chg_map_cont) {
    chg_heat_cont = cal_10d1c;
  }
  else {
    iVar4 = clamp(iStack_14,(int)chg_map_cont,(int)cal_10d1c);
    chg_heat_cont = (short)iVar4;
  }
  if (((chg_heat_peak == chg_map_peak) && (chg_heat_2nd == chg_map_2nd)) &&
     (chg_heat_cont == chg_map_cont)) {
    DAT_00805762 = '\0';
  }
  return;
}

/* ---- discharge_limit_maps at 0x23bbc, called by: discharge_limit_combine */
/* [verified] three maps over temperature and SOC: continuous, 2nd stage, peak */

void discharge_limit_maps(void)

{
  int iVar1;
  int iStack_18;
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  short asStack_8 [2];
  short asStack_4 [2];
  
  get_temperatures_slow(asStack_4,asStack_8,acStack_c);
  get_soc(asStack_10,acStack_14);
  if ((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) {
    if (asStack_8[0] <= cal_temp_reference) {
      asStack_4[0] = asStack_8[0];
    }
    iStack_18 = (int)asStack_4[0];
    iVar1 = lookup_2d(&map_dis_peak,iStack_18,(int)asStack_10[0]);
    dis_map_peak = (short)iVar1;
    iVar1 = lookup_2d(&map_dis_2nd,iStack_18,(int)asStack_10[0]);
    dis_map_2nd = (short)iVar1;
    iVar1 = lookup_2d(&map_dis_cont,iStack_18,(int)asStack_10[0]);
    dis_map_cont = (short)iVar1;
    iVar1 = lookup_2d(&map_dis_cont,iStack_18,(int)cal_soc_empty_mark);
    dis_map_at_25pct_soc = (short)iVar1;
  }
  else if ((acStack_c[0] == '\b') || (acStack_14[0] == '\b')) {
    dis_map_peak = cal_dis_power_sensor_fault;
    dis_map_2nd = cal_dis_power_sensor_fault;
    dis_map_cont = cal_dis_power_sensor_fault;
    dis_map_at_25pct_soc = cal_dis_power_sensor_fault;
  }
  return;
}

/* ---- charge_limit_maps at 0x23d68, called by: charge_limit_combine */
/* [verified] three maps over temperature and SOC: continuous, 2nd stage, peak */

void charge_limit_maps(void)

{
  int iVar1;
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  short asStack_8 [2];
  short asStack_4 [2];
  
  get_temperatures_slow(asStack_4,asStack_8,acStack_c);
  get_soc(asStack_10,acStack_14);
  if ((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) {
    if (cal_temp_reference < asStack_8[0]) {
      iVar1 = lookup_2d(&map_chg_peak,(int)asStack_4[0],(int)asStack_10[0]);
      chg_map_peak = (short)iVar1;
      iVar1 = lookup_2d(&map_chg_2nd,(int)asStack_4[0],(int)asStack_10[0]);
      chg_map_2nd = (short)iVar1;
      iVar1 = lookup_2d(&map_chg_cont,(int)asStack_4[0],(int)asStack_10[0]);
      chg_map_cont = (short)iVar1;
      iVar1 = lookup_2d(&map_chg_cont,(int)asStack_4[0],(int)cal_soc_full_mark);
      chg_map_at_75pct_soc = (short)iVar1;
    }
    else {
      iVar1 = lookup_2d(&map_chg_peak,(int)asStack_8[0],(int)asStack_10[0]);
      chg_map_peak = (short)iVar1;
      iVar1 = lookup_2d(&map_chg_2nd,(int)asStack_8[0],(int)asStack_10[0]);
      chg_map_2nd = (short)iVar1;
      iVar1 = lookup_2d(&map_chg_cont,(int)asStack_8[0],(int)asStack_10[0]);
      chg_map_cont = (short)iVar1;
      iVar1 = lookup_2d(&map_chg_cont,(int)asStack_8[0],(int)cal_soc_full_mark);
      chg_map_at_75pct_soc = (short)iVar1;
    }
  }
  else if ((acStack_c[0] == '\b') || (acStack_14[0] == '\b')) {
    chg_map_peak = cal_chg_power_sensor_fault;
    chg_map_2nd = cal_chg_power_sensor_fault;
    chg_map_cont = cal_chg_power_sensor_fault;
    chg_map_at_75pct_soc = cal_chg_power_sensor_fault;
  }
  return;
}

/* ---- discharge_limit_pack_undervoltage at 0x23f64, called by: discharge_limit_undervoltage */
/* [verified] while pack voltage is low the limit drops from the present power, then recovers in
   steps */

void discharge_limit_pack_undervoltage(void)

{
  int iVar1;
  int iStack_8;
  int iStack_4;
  
  if (pack_undervoltage == 2) {
    if (DAT_00805765 == '\0') {
      DAT_00805765 = '\x01';
      DAT_00804818 = DAT_00804816;
      if (cal_1152e == 0) {
        iStack_8 = (int)DAT_00804816;
      }
      else {
        iStack_8 = (int)DAT_00804816 / (int)(uint)cal_1152e;
      }
      iVar1 = clamp(iStack_8,(int)cal_11528,(int)cal_11526);
      DAT_00804820 = (short)iVar1;
      iStack_4 = (int)DAT_00804818 - (int)DAT_00804820;
    }
    else {
      iStack_4 = (int)dis_lim_pack_v - (int)DAT_00804820;
    }
    iVar1 = clamp(iStack_4,(int)cal_1151c,(int)cal_dis_undervoltage_max);
    dis_lim_pack_v = (short)iVar1;
  }
  else if (pack_undervoltage != 1) {
    if (DAT_00804818 < dis_lim_pack_v) {
      DAT_00805765 = '\0';
      if (dis_lim_pack_v < cal_dis_undervoltage_max) {
        if (cal_1152a == 0) {
          iStack_8 = (int)DAT_00804818;
        }
        else {
          iStack_8 = (int)DAT_00804818 / (int)(uint)cal_1152a;
        }
        iVar1 = clamp(iStack_8,(int)cal_11520,(int)cal_1151e);
        DAT_0080481a = (short)iVar1;
        iVar1 = clamp((int)DAT_0080481a + (int)dis_lim_pack_v,(int)cal_1151c,
                      (int)cal_dis_undervoltage_max);
        dis_lim_pack_v = (short)iVar1;
      }
    }
    else {
      if (cal_1152c == 0) {
        iStack_8 = (int)DAT_00804818;
      }
      else {
        iStack_8 = (int)DAT_00804818 / (int)(uint)cal_1152c;
      }
      iVar1 = clamp(iStack_8,(int)cal_11524,(int)cal_11522);
      DAT_0080481c = (short)iVar1;
      iVar1 = clamp((int)DAT_0080481c + (int)dis_lim_pack_v,(int)cal_1151c,
                    (int)cal_dis_undervoltage_max);
      dis_lim_pack_v = (short)iVar1;
    }
  }
  return;
}

/* ---- charge_limit_pack_overvoltage at 0x241b8, called by: charge_limit_overvoltage */
/* [verified] same for high pack voltage */

void charge_limit_pack_overvoltage(void)

{
  int iVar1;
  int iStack_8;
  int iStack_4;
  
  if (pack_overvoltage == 2) {
    if (DAT_00805767 == '\0') {
      DAT_00805767 = '\x01';
      DAT_00804824 = DAT_00804822;
      if (cal_11544 == 0) {
        iStack_8 = (int)DAT_00804822;
      }
      else {
        iStack_8 = (int)DAT_00804822 / (int)(uint)cal_11544;
      }
      iVar1 = clamp(iStack_8,(int)cal_1153e,(int)cal_1153c);
      DAT_0080482c = (short)iVar1;
      iStack_4 = (int)DAT_00804824 - (int)DAT_0080482c;
    }
    else {
      iStack_4 = (int)chg_lim_pack_v - (int)DAT_0080482c;
    }
    iVar1 = clamp(iStack_4,(int)cal_chg_overvoltage_max,(int)cal_11532);
    chg_lim_pack_v = (short)iVar1;
  }
  else if (pack_overvoltage != 1) {
    if (chg_lim_pack_v < DAT_00804824) {
      DAT_00805767 = '\0';
      if (cal_chg_overvoltage_max < chg_lim_pack_v) {
        if (cal_11540 == 0) {
          iStack_8 = (int)DAT_00804824;
        }
        else {
          iStack_8 = (int)DAT_00804824 / (int)(uint)cal_11540;
        }
        iVar1 = clamp(iStack_8,(int)cal_11536,(int)cal_11534);
        DAT_00804826 = (short)iVar1;
        iVar1 = clamp((int)DAT_00804826 + (int)chg_lim_pack_v,(int)cal_chg_overvoltage_max,
                      (int)cal_11532);
        chg_lim_pack_v = (short)iVar1;
      }
    }
    else {
      if (cal_11542 == 0) {
        iStack_8 = (int)DAT_00804824;
      }
      else {
        iStack_8 = (int)DAT_00804824 / (int)(uint)cal_11542;
      }
      iVar1 = clamp(iStack_8,(int)cal_1153a,(int)cal_11538);
      DAT_00804828 = (short)iVar1;
      iVar1 = clamp((int)DAT_00804828 + (int)chg_lim_pack_v,(int)cal_chg_overvoltage_max,
                    (int)cal_11532);
      chg_lim_pack_v = (short)iVar1;
    }
  }
  return;
}

/* ---- discharge_limit_block_imbalance at 0x2440c, called by: discharge_limit_undervoltage */
/* [verified] same for the block spread */

void discharge_limit_block_imbalance(void)

{
  int iVar1;
  int iStack_8;
  int iStack_4;
  
  if (block_imbalance == 2) {
    if (DAT_00805769 == '\0') {
      DAT_00805769 = '\x01';
      DAT_0080482e = DAT_00804816;
      if (cal_11556 == 0) {
        iStack_8 = (int)DAT_00804816;
      }
      else {
        iStack_8 = (int)DAT_00804816 / (int)(uint)cal_11556;
      }
      iVar1 = clamp(iStack_8,(int)cal_11550,(int)cal_1154e);
      DAT_00804836 = (short)iVar1;
      iStack_4 = (int)DAT_0080482e - (int)DAT_00804836;
    }
    else {
      iStack_4 = (int)dis_lim_imbalance - (int)DAT_00804836;
    }
    iVar1 = clamp(iStack_4,(int)cal_1151c,(int)cal_dis_undervoltage_max);
    dis_lim_imbalance = (short)iVar1;
  }
  else if (block_imbalance != 1) {
    if (DAT_0080482e < dis_lim_imbalance) {
      DAT_00805769 = '\0';
      if (dis_lim_imbalance < cal_dis_undervoltage_max) {
        if (cal_11552 == 0) {
          iStack_8 = (int)DAT_0080482e;
        }
        else {
          iStack_8 = (int)DAT_0080482e / (int)(uint)cal_11552;
        }
        iVar1 = clamp(iStack_8,(int)cal_11548,(int)cal_11546);
        DAT_00804830 = (short)iVar1;
        iVar1 = clamp((int)DAT_00804830 + (int)dis_lim_imbalance,(int)cal_1151c,
                      (int)cal_dis_undervoltage_max);
        dis_lim_imbalance = (short)iVar1;
      }
    }
    else {
      if (cal_11554 == 0) {
        iStack_8 = (int)DAT_0080482e;
      }
      else {
        iStack_8 = (int)DAT_0080482e / (int)(uint)cal_11554;
      }
      iVar1 = clamp(iStack_8,(int)cal_1154c,(int)cal_1154a);
      DAT_00804832 = (short)iVar1;
      iVar1 = clamp((int)DAT_00804832 + (int)dis_lim_imbalance,(int)cal_1151c,
                    (int)cal_dis_undervoltage_max);
      dis_lim_imbalance = (short)iVar1;
    }
  }
  return;
}

/* ---- charge_limit_block_overvoltage at 0x24660, called by: charge_limit_overvoltage */
/* [verified] same for the highest block */

void charge_limit_block_overvoltage(void)

{
  int iVar1;
  int iStack_8;
  int iStack_4;
  
  if (block_overvoltage == 2) {
    if (DAT_0080576b == '\0') {
      DAT_0080576b = '\x01';
      DAT_00804838 = DAT_00804822;
      if (cal_11568 == 0) {
        iStack_8 = (int)DAT_00804822;
      }
      else {
        iStack_8 = (int)DAT_00804822 / (int)(uint)cal_11568;
      }
      iVar1 = clamp(iStack_8,(int)cal_11562,(int)cal_11560);
      DAT_00804840 = (short)iVar1;
      iStack_4 = (int)DAT_00804838 - (int)DAT_00804840;
    }
    else {
      iStack_4 = (int)chg_lim_block_v - (int)DAT_00804840;
    }
    iVar1 = clamp(iStack_4,(int)cal_chg_overvoltage_max,(int)cal_11532);
    chg_lim_block_v = (short)iVar1;
  }
  else if (block_overvoltage != 1) {
    if (chg_lim_block_v < DAT_00804838) {
      DAT_0080576b = '\0';
      if (cal_chg_overvoltage_max < chg_lim_block_v) {
        if (cal_11564 == 0) {
          iStack_8 = (int)DAT_00804838;
        }
        else {
          iStack_8 = (int)DAT_00804838 / (int)(uint)cal_11564;
        }
        iVar1 = clamp(iStack_8,(int)cal_1155a,(int)cal_11558);
        DAT_0080483a = (short)iVar1;
        iVar1 = clamp((int)DAT_0080483a + (int)chg_lim_block_v,(int)cal_chg_overvoltage_max,
                      (int)cal_11532);
        chg_lim_block_v = (short)iVar1;
      }
    }
    else {
      if (cal_11566 == 0) {
        iStack_8 = (int)DAT_00804838;
      }
      else {
        iStack_8 = (int)DAT_00804838 / (int)(uint)cal_11566;
      }
      iVar1 = clamp(iStack_8,(int)cal_1155e,(int)cal_1155c);
      DAT_0080483c = (short)iVar1;
      iVar1 = clamp((int)DAT_0080483c + (int)chg_lim_block_v,(int)cal_chg_overvoltage_max,
                    (int)cal_11532);
      chg_lim_block_v = (short)iVar1;
    }
  }
  return;
}

/* ---- discharge_limit_block_undervoltage at 0x248b4, called by: discharge_limit_undervoltage */
/* [verified] same for the lowest block */

void discharge_limit_block_undervoltage(void)

{
  int iVar1;
  int iStack_8;
  int iStack_4;
  
  if (block_undervoltage == 2) {
    if (DAT_0080576d == '\0') {
      DAT_0080576d = '\x01';
      DAT_00804842 = DAT_00804816;
      if (cal_1157a == 0) {
        iStack_8 = (int)DAT_00804816;
      }
      else {
        iStack_8 = (int)DAT_00804816 / (int)(uint)cal_1157a;
      }
      iVar1 = clamp(iStack_8,(int)cal_11574,(int)cal_11572);
      DAT_0080484a = (short)iVar1;
      iStack_4 = (int)DAT_00804842 - (int)DAT_0080484a;
    }
    else {
      iStack_4 = (int)dis_lim_block_v - (int)DAT_0080484a;
    }
    iVar1 = clamp(iStack_4,(int)cal_1151c,(int)cal_dis_undervoltage_max);
    dis_lim_block_v = (short)iVar1;
  }
  else if (block_undervoltage != 1) {
    if (DAT_00804842 < dis_lim_block_v) {
      DAT_0080576d = '\0';
      if (dis_lim_block_v < cal_dis_undervoltage_max) {
        if (cal_11576 == 0) {
          iStack_8 = (int)DAT_00804842;
        }
        else {
          iStack_8 = (int)DAT_00804842 / (int)(uint)cal_11576;
        }
        iVar1 = clamp(iStack_8,(int)cal_1156c,(int)cal_1156a);
        DAT_00804844 = (short)iVar1;
        iVar1 = clamp((int)DAT_00804844 + (int)dis_lim_block_v,(int)cal_1151c,
                      (int)cal_dis_undervoltage_max);
        dis_lim_block_v = (short)iVar1;
      }
    }
    else {
      if (cal_11578 == 0) {
        iStack_8 = (int)DAT_00804842;
      }
      else {
        iStack_8 = (int)DAT_00804842 / (int)(uint)cal_11578;
      }
      iVar1 = clamp(iStack_8,(int)cal_11570,(int)cal_1156e);
      DAT_00804846 = (short)iVar1;
      iVar1 = clamp((int)DAT_00804846 + (int)dis_lim_block_v,(int)cal_1151c,
                    (int)cal_dis_undervoltage_max);
      dis_lim_block_v = (short)iVar1;
    }
  }
  return;
}

/* ---- block_voltage_upper_limit at 0x24b08, called by: block_overvoltage_check */
/* [verified] map over temperature and current, 0.01 V, max 19.00 V per block (1.58 V per cell) */

void block_voltage_upper_limit(void)

{
  int iVar1;
  uint uVar2;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_max(asStack_4,acStack_8);
  get_battery_current_filtered(asStack_c,acStack_10);
  if ((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) {
    iVar1 = lookup_2d(&map_block_v_upper,(int)asStack_4[0],(int)asStack_c[0]);
    if (iVar1 < DAT_0080484e) {
      uVar2 = lookup_1d(&map_block_v_upper_filter,(int)asStack_4[0]);
      DAT_00804850 = (undefined2)uVar2;
      iVar1 = low_pass_q8(block_v_upper_limit * 0x100 + (int)DAT_00804852,iVar1,uVar2 & 0xffff);
      block_v_upper_limit = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
      DAT_00804852 = (short)(iVar1 % 0x100);
    }
    else {
      block_v_upper_limit = (short)iVar1;
    }
    DAT_0080484e = block_v_upper_limit;
  }
  else if ((acStack_8[0] == '\b') || (acStack_10[0] == '\b')) {
    block_v_upper_limit = cal_block_v_upper_default;
  }
  return;
}

/* ---- block_voltage_lower_limit at 0x24c64, called by: block_undervoltage_check */
/* [verified] map over temperature and current, 0.01 V */

void block_voltage_lower_limit(void)

{
  uint uVar1;
  int iVar2;
  undefined4 uStack_14;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_min(asStack_4,acStack_8);
  get_battery_current_filtered(asStack_c,acStack_10);
  if ((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) {
    if (full_soc_range_inf == 0) {
      uStack_14 = lookup_2d(&map_block_v_lower,(int)asStack_4[0],(int)asStack_c[0]);
    }
    else {
      uStack_14 = lookup_2d(&map_block_v_lower_full_range,(int)asStack_4[0],(int)asStack_c[0]);
    }
    if (block_v_lower_limit < uStack_14) {
      uVar1 = lookup_1d(&map_block_v_lower_filter,(int)asStack_4[0]);
      DAT_00804858 = (undefined2)uVar1;
      iVar2 = low_pass_s16((int)block_v_lower_limit,(int *)0x8044cc,(int)uStack_14._2_2_,
                           uVar1 & 0xffff);
      block_v_lower_limit = (short)iVar2;
    }
    else {
      block_v_lower_limit = uStack_14._2_2_;
    }
    DAT_00804856 = block_v_lower_limit;
  }
  else if ((acStack_8[0] == '\b') || (acStack_10[0] == '\b')) {
    block_v_lower_limit = cal_block_v_lower_default;
  }
  return;
}

/* ---- discharge_limit_combine at 0x24db0, called by: power_limits_10ms */
/* [verified] lowest of the discharge limits, gives the limit and the target */

void discharge_limit_combine(void)

{
  bool bVar1;
  
  bVar1 = false;
  discharge_limit_undervoltage();
  discharge_limit_maps();
  discharge_limit_overheat();
  discharge_limit_peak_timer_unheated();
  discharge_limit_peak_timer();
  discharge_limit_low_block_voltage();
  discharge_limit_hold_request_inf();
  if (battery_heat_level == 0) {
    DAT_00804862 = 0;
    bVar1 = true;
  }
  else if ((DAT_00804862 < cal_discharge_hold_count_max_inf) && (DAT_0080576e != '\0')) {
    if (DAT_0080576f == '\0') {
      DAT_00804862 = DAT_00804862 + 1;
      DAT_0080576f = '\x01';
    }
    if (DAT_00808378 == 0) {
      bVar1 = true;
    }
    else if (dis_target_pre < dis_timer_limit_low_v) {
      dis_limit_pre = dis_target_pre;
    }
    else {
      dis_limit_pre = dis_timer_limit_low_v;
    }
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    DAT_0080576f = '\0';
    DAT_00808378 = cal_11c82;
    if (dis_timer_limit < dis_target_pre) {
      if (dis_timer_limit < dis_timer_limit_low_v) {
        dis_limit_pre = dis_timer_limit;
      }
      else {
        dis_limit_pre = dis_timer_limit_low_v;
      }
    }
    else if (dis_target_pre < dis_timer_limit_low_v) {
      dis_limit_pre = dis_target_pre;
    }
    else {
      dis_limit_pre = dis_timer_limit_low_v;
    }
  }
  if (dis_timer_limit_unheated < dis_lim_undervoltage) {
    dis_target_pre = dis_timer_limit_unheated;
  }
  else {
    dis_target_pre = dis_lim_undervoltage;
  }
  if (dis_heat_cont < dis_lim_undervoltage) {
    dis_sustained = dis_heat_cont;
  }
  else {
    dis_sustained = dis_lim_undervoltage;
  }
  return;
}

/* ---- discharge_limit_peak_timer at 0x24fc4, called by: discharge_limit_combine */
/* [verified] peak, 2nd stage, continuous as time above the continuous limit goes by */

void discharge_limit_peak_timer(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_battery_power_filtered(asStack_4,acStack_8);
  if (acStack_8[0] == '\x01') {
    if (dis_heat_cont < asStack_4[0]) {
      iVar2 = min(dis_time_over_cont + 1,(uint)cal_12156);
      dis_time_over_cont = (ushort)iVar2;
      DAT_0080486a = 0;
      DAT_0080486c = 0;
    }
    else {
      if (DAT_00805771 == '\0') {
        if ((int)asStack_4[0] <=
            (int)(((uint)((int)((uint)cal_11c8c * (int)dis_heat_cont) >> 0xf) >> 0x11) +
                 (uint)cal_11c8c * (int)dis_heat_cont) >> 0xf) {
          iVar2 = min(DAT_0080486a + 1,(uint)cal_12156);
          DAT_0080486a = (ushort)iVar2;
        }
        if (asStack_4[0] <= cal_11c84) {
          iVar2 = min(DAT_0080486c + 1,(uint)cal_12156);
          DAT_0080486c = (ushort)iVar2;
        }
      }
      else {
        if ((int)asStack_4[0] <=
            (int)(((uint)((int)((uint)cal_11c8e * (int)dis_heat_cont) >> 0xf) >> 0x11) +
                 (uint)cal_11c8e * (int)dis_heat_cont) >> 0xf) {
          iVar2 = min(DAT_0080486a + 1,(uint)cal_12156);
          DAT_0080486a = (ushort)iVar2;
        }
        if (asStack_4[0] <= cal_11c86) {
          iVar2 = min(DAT_0080486c + 1,(uint)cal_12156);
          DAT_0080486c = (ushort)iVar2;
        }
      }
      if ((cal_11c88 <= DAT_0080486a) || (cal_11c8a <= DAT_0080486c)) {
        dis_time_over_cont = 0;
        DAT_00805770 = '\0';
        DAT_00805771 = '\0';
      }
    }
    if ((DAT_00805770 == '\0' & DAT_00805760) == 0 && DAT_00805771 == '\0') {
      iVar2 = lookup_1d(&map_dis_peak_to_2nd,(uint)dis_time_over_cont);
      DAT_00804870 = (ushort)iVar2;
      iVar2 = lookup_1d(&map_dis_2nd_to_cont,(uint)dis_time_over_cont);
      DAT_00804872 = (ushort)iVar2;
      DAT_00805770 = '\x01';
    }
    else {
      iVar2 = lookup_1d(&map_dis_peak_to_2nd_repeat,(uint)dis_time_over_cont);
      DAT_00804870 = (ushort)iVar2;
      iVar2 = lookup_1d(&map_dis_2nd_to_cont_repeat,(uint)dis_time_over_cont);
      DAT_00804872 = (ushort)iVar2;
      DAT_00805771 = '\x01';
    }
    iVar2 = mul_div((int)dis_heat_peak - (int)dis_heat_2nd,(uint)DAT_00804870,0x8000);
    iVar3 = (int)dis_heat_peak;
    iStack_c = mul_div((iVar3 - iVar2) - (int)dis_heat_cont,(uint)DAT_00804872,0x8000);
    iStack_c = (iVar3 - iVar2) - iStack_c;
  }
  else {
    dis_time_over_cont = 0;
    DAT_0080486a = 0;
    DAT_0080486c = 0;
    DAT_00805770 = '\0';
    DAT_00805771 = '\0';
    sVar1 = dis_timer_limit;
    if (acStack_8[0] == '\b') {
      sVar1 = dis_heat_cont;
    }
    iStack_c = (int)sVar1;
  }
  iVar2 = clamp(iStack_c,(int)dis_heat_cont,(int)dis_heat_peak);
  dis_timer_limit = (short)iVar2;
  return;
}

/* ---- charge_limit_peak_timer at 0x25318, called by: charge_limit_combine */
/* [verified] peak, 2nd stage, continuous as time above the continuous limit goes by */

void charge_limit_peak_timer(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_battery_power_filtered(asStack_4,acStack_8);
  if (acStack_8[0] == '\x01') {
    if (asStack_4[0] < chg_heat_cont) {
      iVar2 = min(chg_time_over_cont + 1,(uint)cal_121e0);
      chg_time_over_cont = (ushort)iVar2;
      DAT_00804878 = 0;
      DAT_00804876 = 0;
    }
    else {
      if (DAT_00805772 == '\0') {
        if ((int)(((uint)((int)((uint)cal_11d98 * (int)chg_heat_cont) >> 0xf) >> 0x11) +
                 (uint)cal_11d98 * (int)chg_heat_cont) >> 0xf <= (int)asStack_4[0]) {
          iVar2 = min(DAT_00804878 + 1,(uint)cal_121e0);
          DAT_00804878 = (ushort)iVar2;
        }
        if (cal_11d90 <= asStack_4[0]) {
          iVar2 = min(DAT_00804876 + 1,(uint)cal_121e0);
          DAT_00804876 = (ushort)iVar2;
        }
      }
      else {
        if ((int)(((uint)((int)((uint)cal_11d9a * (int)chg_heat_cont) >> 0xf) >> 0x11) +
                 (uint)cal_11d9a * (int)chg_heat_cont) >> 0xf <= (int)asStack_4[0]) {
          iVar2 = min(DAT_00804878 + 1,(uint)cal_121e0);
          DAT_00804878 = (ushort)iVar2;
        }
        if (cal_11d92 <= asStack_4[0]) {
          iVar2 = min(DAT_00804876 + 1,(uint)cal_121e0);
          DAT_00804876 = (ushort)iVar2;
        }
      }
      if ((cal_11d96 <= DAT_00804878) || (cal_11d94 <= DAT_00804876)) {
        chg_time_over_cont = 0;
        DAT_00805773 = '\0';
        DAT_00805772 = '\0';
      }
    }
    if ((DAT_00805773 == '\0' & DAT_00805762) == 0) {
      if (DAT_00805772 == '\0') {
        iVar2 = lookup_1d(&map_chg_peak_to_2nd,(uint)chg_time_over_cont);
        DAT_0080487c = (ushort)iVar2;
        iVar2 = lookup_1d(&map_chg_2nd_to_cont,(uint)chg_time_over_cont);
        DAT_0080487e = (ushort)iVar2;
        DAT_00805773 = '\x01';
      }
      else {
        iVar2 = lookup_1d(&map_chg_peak_to_2nd_repeat,(uint)chg_time_over_cont);
        DAT_0080487c = (ushort)iVar2;
        iVar2 = lookup_1d(&map_chg_2nd_to_cont_repeat,(uint)chg_time_over_cont);
        DAT_0080487e = (ushort)iVar2;
        DAT_00805772 = '\x01';
      }
    }
    else {
      iVar2 = lookup_1d(&map_chg_peak_to_2nd_repeat,(uint)chg_time_over_cont);
      DAT_0080487c = (ushort)iVar2;
      iVar2 = lookup_1d(&map_chg_2nd_to_cont_repeat,(uint)chg_time_over_cont);
      DAT_0080487e = (ushort)iVar2;
      DAT_00805772 = '\x01';
    }
    iVar2 = mul_div((int)chg_heat_peak - (int)chg_heat_2nd,(uint)DAT_0080487c,0x8000);
    iVar3 = (int)chg_heat_peak;
    iStack_c = mul_div((iVar3 - iVar2) - (int)chg_heat_cont,(uint)DAT_0080487e,0x8000);
    iStack_c = (iVar3 - iVar2) - iStack_c;
  }
  else {
    chg_time_over_cont = 0;
    DAT_00804878 = 0;
    DAT_00804876 = 0;
    DAT_00805773 = '\0';
    DAT_00805772 = '\0';
    sVar1 = chg_timer_limit;
    if (acStack_8[0] == '\b') {
      sVar1 = chg_heat_cont;
    }
    iStack_c = (int)sVar1;
  }
  iVar2 = clamp(iStack_c,(int)chg_heat_peak,(int)chg_heat_cont);
  chg_timer_limit = (short)iVar2;
  return;
}

/* ---- discharge_limit_hold_request_inf at 0x256bc, called by: discharge_limit_combine */
/* [inferred]  */

void discharge_limit_hold_request_inf(void)

{
  short sVar1;
  short sVar2;
  byte bVar3;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  bVar3 = FUN_00020c68();
  get_vehicle_speed(asStack_4,acStack_8);
  get_torque_request(asStack_c,acStack_10);
  sVar1 = cal_11ea0;
  if (DAT_00805774 != '\0') {
    sVar1 = cal_11ea2;
  }
  DAT_00805774 = sVar1 <= asStack_c[0];
  sVar2 = cal_11e9c;
  if (DAT_00805775 != '\0') {
    sVar2 = cal_11e9e;
  }
  DAT_00805775 = sVar2 <= asStack_4[0];
  DAT_0080576e = 0;
  if (((acStack_10[0] == '\x01') && (acStack_8[0] == '\x01')) &&
     ((sVar1 <= asStack_c[0] & bVar3 & sVar2 > asStack_4[0]) != 0)) {
    DAT_0080576e = 1;
  }
  return;
}

/* ---- battery_heat_state at 0x25828, called by: power_limits_10ms */
/* [verified] filtered battery heat against a limit: 0 normal, 1 hold, 2 reduce */

void battery_heat_state(void)

{
  int iVar1;
  char acStack_20 [4];
  ushort auStack_1c [2];
  char acStack_18 [4];
  ushort auStack_14 [2];
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  auStack_14[0] = 0;
  acStack_18[0] = '\0';
  auStack_1c[0] = 0;
  acStack_20[0] = '\0';
  get_intake_air_temperature_inf(asStack_4,acStack_8);
  get_temperature_max(asStack_c,acStack_10);
  FUN_0001964c(auStack_14,acStack_18);
  FUN_00019664(auStack_1c,acStack_20);
  if ((acStack_10[0] == '\x01') && (acStack_20[0] == '\x01')) {
    iVar1 = low_pass_q8((uint)CONCAT21(battery_heat_filt_inf,DAT_00805778),(uint)auStack_1c[0],
                        (uint)cal_11eda);
    battery_heat_filt_inf = (ushort)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
    DAT_00805778 = (undefined1)iVar1;
    if ((acStack_8[0] == '\x01') && (acStack_18[0] == '\x01')) {
      iVar1 = clamp((int)asStack_4[0],(int)cal_11ec6,(int)cal_11ec8);
      asStack_4[0] = (short)iVar1;
      iVar1 = mul_div((int)asStack_c[0] - (int)asStack_4[0],(uint)auStack_14[0] * 10,0x10000);
      iVar1 = clamp(iVar1,(int)cal_11eac,(int)cal_11ea8);
      DAT_00804880 = (short)iVar1;
      iVar1 = low_pass_q8(DAT_00804882 * 0x100 + (int)DAT_0080488a,(int)DAT_00804880,(uint)cal_11ea4
                         );
      DAT_00804882 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
      DAT_0080488a = (short)(iVar1 % 0x100);
    }
    else if ((acStack_8[0] == '\b') || (acStack_18[0] == '\b')) {
      DAT_00804882 = cal_11ea6;
    }
    iVar1 = lookup_1d(&map_heat_limit_vs_temp_inf,(int)asStack_c[0]);
    DAT_00804886 = (short)iVar1;
    iVar1 = clamp((int)DAT_00804882 + (int)DAT_00804886,(int)cal_11eb2,(int)cal_11eb0);
    battery_heat_limit_inf = (short)iVar1;
    if (asStack_c[0] < cal_11ec4) {
      battery_heat_level = 0;
    }
    else if ((int)(uint)battery_heat_filt_inf < (int)battery_heat_limit_inf) {
      if (((battery_heat_level == 1) || (battery_heat_level == 2)) &&
         ((int)battery_heat_limit_inf - (int)cal_11eae < (int)(uint)battery_heat_filt_inf)) {
        battery_heat_level = 1;
      }
      else {
        battery_heat_level = 0;
      }
    }
    else {
      battery_heat_level = 2;
    }
  }
  else if ((acStack_10[0] == '\b') || (acStack_20[0] == '\b')) {
    battery_heat_filt_inf = 0;
    DAT_00804882 = cal_11eaa;
    battery_heat_level = 2;
  }
  return;
}

/* ---- low_voltage_cutoff_flag_inf at 0x25b78, called by: discharge_limit_undervoltage */
/* [inferred]  */

void low_voltage_cutoff_flag_inf(void)

{
  int iVar1;
  int iStack_1c;
  bool bStack_18;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_block_voltage_min(asStack_4,acStack_8);
  get_soc_current(asStack_c,acStack_10);
  iVar1 = get_charge_efficiency();
  if (acStack_8[0] == '\x01') {
    bStack_18 = false;
    if (DAT_0080577a == '\0') {
      DAT_00808d84 = 0;
      DAT_0080837a = cal_11edc;
      bStack_18 = true;
    }
    else if (acStack_10[0] == '\x01') {
      DAT_0080837c = cal_11ede;
      if (DAT_0080837a == 0) {
        DAT_0080837a = cal_11edc;
        if (asStack_c[0] < 0) {
          iStack_1c = add_sat_s32(DAT_00808d84,-(iVar1 * asStack_c[0]) / 10000);
        }
        else {
          iStack_1c = add_sat_s32(DAT_00808d84,-(int)asStack_c[0]);
        }
        if (cal_103ec < iStack_1c) {
          DAT_00808d84 = iStack_1c;
        }
        else {
          DAT_00808d84 = cal_103ec;
        }
        if (cal_103e8 < DAT_00808d84) {
          DAT_0080577a = '\0';
        }
        else {
          DAT_0080577a = '\x01';
        }
      }
      else {
        DAT_0080577a = '\x01';
      }
    }
    else {
      DAT_00808d84 = 0;
      DAT_0080837a = cal_11edc;
      if (acStack_10[0] != '\b') {
        DAT_0080837c = cal_11ede;
      }
      bStack_18 = acStack_10[0] == '\b';
    }
    if (bStack_18) {
      if (cal_11ee0 < asStack_4[0]) {
        DAT_0080837c = cal_11ede;
        DAT_0080577a = '\0';
      }
      else if (DAT_0080837c == 0) {
        DAT_0080577a = '\x01';
      }
      else {
        DAT_0080577a = '\0';
      }
    }
  }
  else {
    DAT_0080837c = cal_11ede;
    if (acStack_8[0] == '\b') {
      DAT_0080577a = '\0';
    }
  }
  return;
}

/* ---- limit_reason_flags at 0x25db0, called by: power_limits_10ms */
/* [verified] for the scan tool: temperature, voltage or SOC limits discharge or charge */

void limit_reason_flags(void)

{
  bool bVar1;
  byte bStack_30;
  byte bStack_2c;
  byte bStack_28;
  byte bStack_24;
  bool bStack_20;
  bool bStack_1c;
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  short asStack_8 [2];
  short asStack_4 [2];
  
  get_temperatures_slow(asStack_4,asStack_8,acStack_c);
  get_soc(asStack_10,acStack_14);
  bVar1 = true;
  if ((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) {
    bStack_1c = asStack_8[0] <= cal_temp_reference || cal_11ee6 < asStack_4[0];
    bStack_20 = asStack_8[0] <= cal_temp_reference || cal_11ee8 < asStack_4[0];
    bStack_24 = 1 - (cal_flag_soc_low < asStack_10[0]);
    bStack_28 = 1 - (asStack_10[0] < cal_flag_soc_high);
    bStack_2c = 1;
    if ((pack_undervoltage != 2) && ((block_undervoltage != 2 && (block_imbalance != 2)))) {
      bStack_2c = 0;
    }
    bStack_30 = 1;
    if ((pack_overvoltage != 2) && (block_overvoltage != 2)) {
      bStack_30 = 0;
    }
  }
  else {
    bStack_1c = false;
    bStack_20 = false;
    bStack_24 = 0;
    bStack_28 = 0;
    bStack_2c = 0;
    bStack_30 = 0;
    if ((acStack_c[0] != '\b') && (acStack_14[0] != '\b')) {
      bVar1 = false;
    }
  }
  if (bVar1) {
    DAT_0080577b = bStack_1c | bStack_2c | bStack_24;
    DAT_0080577c = bStack_20 | bStack_30 | bStack_28;
    DAT_0080577f = bStack_30 | bStack_2c;
    DAT_0080577e = bStack_20 | bStack_1c;
    DAT_0080577d = bStack_28 | bStack_24;
  }
  return;
}

/* ---- charge_limit_combine at 0x25f9c, called by: power_limits_10ms */
/* [verified] highest (nearest zero) of the charge limits */

void charge_limit_combine(void)

{
  int iVar1;
  
  charge_limit_overvoltage();
  charge_limit_maps();
  charge_limit_overheat();
  charge_limit_peak_timer_unheated();
  charge_limit_peak_timer();
  iVar1 = max((int)chg_timer_limit_unheated,(int)chg_lim_overvoltage);
  chg_target_pre = (short)iVar1;
  iVar1 = max((int)chg_timer_limit,(int)chg_target_pre);
  chg_limit_pre = (short)iVar1;
  return;
}

/* ---- discharge_limit_low_block_voltage at 0x25ff0, called by: discharge_limit_combine */
/* [verified] time-based reduction when the lowest block voltage is under map 0x103FC (all zero in
   this version, so off) */

void discharge_limit_low_block_voltage(void)

{
  int iVar1;
  char acStack_20 [4];
  short asStack_1c [2];
  char acStack_18 [4];
  short asStack_14 [2];
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  asStack_14[0] = 0;
  acStack_18[0] = '\0';
  asStack_1c[0] = 0;
  acStack_20[0] = '\0';
  get_battery_power_filtered(asStack_4,acStack_8);
  get_block_voltage_min(asStack_c,acStack_10);
  get_temperature_min(asStack_14,acStack_18);
  get_battery_current_filtered(asStack_1c,acStack_20);
  if ((((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) && (acStack_18[0] == '\x01')) &&
     (acStack_20[0] == '\x01')) {
    if (dis_map_cont < asStack_4[0]) {
      if (DAT_00805780 == '\0') {
        iVar1 = lookup_2d(&map_low_block_v_threshold,(int)asStack_14[0],(int)asStack_1c[0]);
        if ((short)iVar1 < asStack_c[0]) {
          DAT_0080489c = 0;
        }
        else {
          if (DAT_0080489c != 0xffff) {
            DAT_0080489c = DAT_0080489c + 1;
          }
          if (cal_12130 <= DAT_0080489c) {
            DAT_00805780 = '\x01';
          }
        }
      }
      else {
        if (DAT_00804896 != 0xffff) {
          DAT_00804896 = DAT_00804896 + 1;
        }
        DAT_0080489c = 0;
      }
      DAT_00804898 = 0;
      DAT_0080489a = 0;
    }
    else {
      if (((int)asStack_4[0] <=
           (int)(((uint)((int)((uint)cal_12132 * (int)dis_map_cont) >> 0xf) >> 0x11) +
                (uint)cal_12132 * (int)dis_map_cont) >> 0xf) && (DAT_00804898 != 0xffff)) {
        DAT_00804898 = DAT_00804898 + 1;
      }
      if ((asStack_4[0] <= cal_11eea) && (DAT_0080489a != 0xffff)) {
        DAT_0080489a = DAT_0080489a + 1;
      }
      if ((cal_1212c <= DAT_00804898) || (cal_1212e <= DAT_0080489a)) {
        DAT_00805780 = '\0';
        DAT_00804896 = 0;
        DAT_0080489c = 0;
      }
    }
  }
  else {
    DAT_00805780 = '\0';
    DAT_0080489c = 0;
    DAT_00804896 = 0;
    DAT_00804898 = 0;
    DAT_0080489a = 0;
  }
  iVar1 = lookup_1d(&map_low_block_v_share,(uint)DAT_00804896);
  DAT_0080489e = (ushort)iVar1;
  if (DAT_0080576f == '\0') {
    iVar1 = sat_0_32767((int)dis_timer_limit - (int)dis_heat_cont);
    DAT_00804894 = (short)iVar1;
    iVar1 = sat_s16((int)dis_timer_limit -
                    ((int)(((uint)((int)((uint)DAT_0080489e * (int)DAT_00804894) >> 0xf) >> 0x11) +
                          (uint)DAT_0080489e * (int)DAT_00804894) >> 0xf));
    iVar1 = clamp((int)(short)iVar1,(int)dis_heat_cont,(int)dis_timer_limit);
    dis_timer_limit_low_v = (short)iVar1;
  }
  else {
    iVar1 = sat_0_32767((int)dis_timer_limit_unheated - (int)dis_map_cont);
    DAT_00804894 = (short)iVar1;
    iVar1 = sat_s16((int)dis_timer_limit_unheated -
                    ((int)(((uint)((int)((uint)DAT_0080489e * (int)DAT_00804894) >> 0xf) >> 0x11) +
                          (uint)DAT_0080489e * (int)DAT_00804894) >> 0xf));
    iVar1 = clamp((int)(short)iVar1,(int)dis_map_cont,(int)dis_timer_limit_unheated);
    dis_timer_limit_low_v = (short)iVar1;
  }
  return;
}

/* ---- discharge_limit_peak_timer_unheated at 0x26348, called by: discharge_limit_combine */
/* [verified] same, without the overheat reduction */

void discharge_limit_peak_timer_unheated(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_battery_power_filtered(asStack_4,acStack_8);
  if (acStack_8[0] == '\x01') {
    if (dis_map_cont < asStack_4[0]) {
      iVar4 = min(DAT_008048a4 + 1,(uint)cal_12156);
      DAT_008048a4 = (ushort)iVar4;
      DAT_008048a0 = 0;
      DAT_008048a2 = 0;
    }
    else {
      if ((int)asStack_4[0] <=
          (int)(((uint)((int)((uint)cal_1215c * (int)dis_map_cont) >> 0xf) >> 0x11) +
               (uint)cal_1215c * (int)dis_map_cont) >> 0xf) {
        iVar4 = min(DAT_008048a0 + 1,(uint)cal_12156);
        DAT_008048a0 = (ushort)iVar4;
      }
      if (asStack_4[0] <= cal_12154) {
        iVar4 = min(DAT_008048a2 + 1,(uint)cal_12156);
        DAT_008048a2 = (ushort)iVar4;
      }
      if ((cal_12158 <= DAT_008048a0) || (cal_1215a <= DAT_008048a2)) {
        DAT_008048a4 = 0;
      }
    }
    uVar2 = lookup_1d(&map_dis_peak_to_2nd_unheated,(uint)DAT_008048a4);
    DAT_008048a6 = (undefined2)uVar2;
    iVar4 = mul_div((int)dis_map_peak - (int)dis_map_2nd,uVar2 & 0xffff,0x8000);
    iVar3 = (int)dis_map_peak;
    uVar2 = lookup_1d(&map_dis_2nd_to_cont_unheated,(uint)DAT_008048a4);
    DAT_008048a8 = (undefined2)uVar2;
    iStack_c = mul_div((iVar3 - iVar4) - (int)dis_map_cont,uVar2 & 0xffff,0x8000);
    iStack_c = (iVar3 - iVar4) - iStack_c;
  }
  else {
    DAT_008048a4 = 0;
    DAT_008048a0 = 0;
    DAT_008048a2 = 0;
    sVar1 = dis_timer_limit_unheated;
    if (acStack_8[0] == '\b') {
      sVar1 = dis_map_cont;
    }
    iStack_c = (int)sVar1;
  }
  iVar4 = clamp(iStack_c,(int)dis_map_cont,(int)dis_map_peak);
  dis_timer_limit_unheated = (short)iVar4;
  return;
}

/* ---- charge_limit_peak_timer_unheated at 0x26598, called by: charge_limit_combine */
/* [verified] same, without the overheat reduction */

void charge_limit_peak_timer_unheated(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_battery_power_filtered(asStack_4,acStack_8);
  if (acStack_8[0] == '\x01') {
    if (asStack_4[0] < chg_map_cont) {
      iVar4 = min(DAT_008048ae + 1,(uint)cal_121e0);
      DAT_008048ae = (ushort)iVar4;
      DAT_008048ac = 0;
      DAT_008048aa = 0;
    }
    else {
      if ((int)(((uint)((int)((uint)cal_121e6 * (int)chg_map_cont) >> 0xf) >> 0x11) +
               (uint)cal_121e6 * (int)chg_map_cont) >> 0xf <= (int)asStack_4[0]) {
        iVar4 = min(DAT_008048ac + 1,(uint)cal_121e0);
        DAT_008048ac = (ushort)iVar4;
      }
      if (cal_121de <= asStack_4[0]) {
        iVar4 = min(DAT_008048aa + 1,(uint)cal_121e0);
        DAT_008048aa = (ushort)iVar4;
      }
      if ((cal_121e4 <= DAT_008048ac) || (cal_121e2 <= DAT_008048aa)) {
        DAT_008048ae = 0;
      }
    }
    uVar2 = lookup_1d(&map_chg_peak_to_2nd_unheated,(uint)DAT_008048ae);
    DAT_008048b0 = (undefined2)uVar2;
    iVar4 = mul_div((int)chg_map_peak - (int)chg_map_2nd,uVar2 & 0xffff,0x8000);
    iVar3 = (int)chg_map_peak;
    uVar2 = lookup_1d(&map_chg_2nd_to_cont_unheated,(uint)DAT_008048ae);
    DAT_008048b2 = (undefined2)uVar2;
    iStack_c = mul_div((iVar3 - iVar4) - (int)chg_map_cont,uVar2 & 0xffff,0x8000);
    iStack_c = (iVar3 - iVar4) - iStack_c;
  }
  else {
    DAT_008048ae = 0;
    DAT_008048ac = 0;
    DAT_008048aa = 0;
    sVar1 = chg_timer_limit_unheated;
    if (acStack_8[0] == '\b') {
      sVar1 = chg_map_cont;
    }
    iStack_c = (int)sVar1;
  }
  iVar4 = clamp(iStack_c,(int)chg_map_peak,(int)chg_map_cont);
  chg_timer_limit_unheated = (short)iVar4;
  return;
}

/* ---- pack_undervoltage_check at 0x267d8, called by: discharge_limit_undervoltage */
/* [verified] pack under 84.00 V */

void pack_undervoltage_check(void)

{
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_pack_voltage(asStack_4,acStack_8);
  if (acStack_8[0] == '\x01') {
    if (cal_pack_v_low < asStack_4[0]) {
      if ((pack_undervoltage == 1) || (pack_undervoltage == 2)) {
        if ((int)asStack_4[0] < (int)cal_pack_v_low + (int)cal_pack_v_low_hysteresis) {
          pack_undervoltage = 1;
        }
        else {
          DAT_008048b6 = 0;
          if (DAT_008048b4 < cal_1226c) {
            DAT_008048b4 = DAT_008048b4 + 1;
          }
          else {
            pack_undervoltage = 0;
          }
        }
      }
      else {
        DAT_008048b6 = 0;
        if (DAT_008048b4 < cal_1226c) {
          DAT_008048b4 = DAT_008048b4 + 1;
        }
        else {
          pack_undervoltage = 0;
        }
      }
    }
    else {
      DAT_008048b4 = 0;
      if (DAT_008048b6 < cal_1226e) {
        DAT_008048b6 = DAT_008048b6 + 1;
      }
      else {
        pack_undervoltage = 2;
      }
    }
  }
  else {
    DAT_008048b6 = 0;
    DAT_008048b4 = 0;
    if (acStack_8[0] == '\b') {
      pack_undervoltage = 2;
    }
  }
  return;
}

/* ---- pack_overvoltage_check at 0x26948, called by: charge_limit_overvoltage */
/* [verified] pack over 134.40 V */

void pack_overvoltage_check(void)

{
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_pack_voltage(asStack_4,acStack_8);
  if (acStack_8[0] == '\x01') {
    if (asStack_4[0] < cal_pack_v_high) {
      if ((pack_overvoltage == 1) || (pack_overvoltage == 2)) {
        if ((int)cal_pack_v_high - (int)cal_pack_v_high_hysteresis < (int)asStack_4[0]) {
          pack_overvoltage = 1;
        }
        else {
          DAT_008048b8 = 0;
          if (DAT_008048ba < cal_12276) {
            DAT_008048ba = DAT_008048ba + 1;
          }
          else {
            pack_overvoltage = 0;
          }
        }
      }
      else {
        DAT_008048b8 = 0;
        if (DAT_008048ba < cal_12276) {
          DAT_008048ba = DAT_008048ba + 1;
        }
        else {
          pack_overvoltage = 0;
        }
      }
    }
    else {
      DAT_008048ba = 0;
      if (DAT_008048b8 < cal_12274) {
        DAT_008048b8 = DAT_008048b8 + 1;
      }
      else {
        pack_overvoltage = 2;
      }
    }
  }
  else {
    DAT_008048b8 = 0;
    DAT_008048ba = 0;
    if (acStack_8[0] == '\b') {
      pack_overvoltage = 2;
    }
  }
  return;
}

/* ---- discharge_limit_undervoltage at 0x26ab8, called by: discharge_limit_combine */
/* [verified] lowest of the three voltage-based limits */

void discharge_limit_undervoltage(void)

{
  char acStack_8 [4];
  undefined2 auStack_4 [2];
  
  get_battery_power_filtered(auStack_4,acStack_8);
  DAT_00804816 = auStack_4[0];
  pack_undervoltage_check();
  block_undervoltage_check();
  block_imbalance_check();
  low_voltage_cutoff_flag_inf();
  if (acStack_8[0] == '\x01') {
    discharge_limit_pack_undervoltage();
    discharge_limit_block_undervoltage();
    discharge_limit_block_imbalance();
    dis_lim_undervoltage = dis_lim_pack_v;
    if (dis_lim_block_v < dis_lim_pack_v) {
      dis_lim_undervoltage = dis_lim_block_v;
    }
    if (dis_lim_imbalance < dis_lim_undervoltage) {
      dis_lim_undervoltage = dis_lim_imbalance;
    }
  }
  else if (acStack_8[0] == '\b') {
    dis_lim_undervoltage = cal_12278;
  }
  return;
}

/* ---- block_imbalance_check at 0x26b98, called by: discharge_limit_undervoltage */
/* [verified] spread inside a group */

void block_imbalance_check(void)

{
  int iVar1;
  short asStack_34 [6];
  char cStack_28;
  char cStack_24;
  int iStack_20;
  short asStack_1c [6];
  short asStack_10 [6];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  get_group_voltage_spread(asStack_10,asStack_1c,acStack_4);
  if (acStack_4[0] == '\x01') {
    cStack_24 = '\0';
    cStack_28 = '\0';
    for (iStack_20 = 0; iStack_20 < cal_group_count; iStack_20 = iStack_20 + 1) {
      if (asStack_10[iStack_20] < asStack_1c[iStack_20]) {
        *(undefined2 *)(&DAT_008048c8 + iStack_20 * 2) = 0;
        if ((&DAT_00805782)[iStack_20] == '\0') {
          *(undefined2 *)(&DAT_008048d4 + iStack_20 * 2) = 0;
          if (*(ushort *)(&DAT_008048e0 + iStack_20 * 2) < cal_1229e) {
            *(short *)(&DAT_008048e0 + iStack_20 * 2) =
                 *(short *)(&DAT_008048e0 + iStack_20 * 2) + 1;
          }
          else {
            (&DAT_00805782)[iStack_20] = 0;
          }
        }
        else {
          iVar1 = sat_s16((int)asStack_1c[iStack_20] - (int)cal_1227a);
          asStack_34[iStack_20] = (short)iVar1;
          if (asStack_34[iStack_20] < asStack_10[iStack_20]) {
            (&DAT_00805782)[iStack_20] = 1;
            cStack_28 = cStack_28 + '\x01';
          }
          else {
            *(undefined2 *)(&DAT_008048d4 + iStack_20 * 2) = 0;
            if (*(ushort *)(&DAT_008048e0 + iStack_20 * 2) < cal_1229e) {
              *(short *)(&DAT_008048e0 + iStack_20 * 2) =
                   *(short *)(&DAT_008048e0 + iStack_20 * 2) + 1;
            }
            else {
              (&DAT_00805782)[iStack_20] = 0;
            }
          }
        }
      }
      else {
        *(undefined2 *)(&DAT_008048e0 + iStack_20 * 2) = 0;
        if (DAT_00805781 == '\0') {
          iVar1 = lookup_1d(&map_imbalance_delay,(int)asStack_10[iStack_20]);
          *(short *)(&DAT_008048bc + iStack_20 * 2) = (short)iVar1;
          if (*(ushort *)(&DAT_008048c8 + iStack_20 * 2) <
              *(ushort *)(&DAT_008048bc + iStack_20 * 2)) {
            *(short *)(&DAT_008048c8 + iStack_20 * 2) =
                 *(short *)(&DAT_008048c8 + iStack_20 * 2) + 1;
          }
          else {
            DAT_00805781 = '\x01';
            (&DAT_00805782)[iStack_20] = 2;
            cStack_24 = cStack_24 + '\x01';
          }
        }
        else if (*(ushort *)(&DAT_008048d4 + iStack_20 * 2) < cal_1229c) {
          *(short *)(&DAT_008048d4 + iStack_20 * 2) = *(short *)(&DAT_008048d4 + iStack_20 * 2) + 1;
        }
        else {
          (&DAT_00805782)[iStack_20] = 2;
          cStack_24 = cStack_24 + '\x01';
        }
      }
    }
    if (cStack_24 == '\0') {
      if (cStack_28 == '\0') {
        block_imbalance = 0;
      }
      else {
        block_imbalance = 1;
      }
    }
    else {
      block_imbalance = 2;
    }
  }
  else {
    for (iStack_20 = 0; iStack_20 < cal_group_count; iStack_20 = iStack_20 + 1) {
      *(undefined2 *)(&DAT_008048d4 + iStack_20 * 2) = 0;
      *(undefined2 *)(&DAT_008048e0 + iStack_20 * 2) = 0;
      *(undefined2 *)(&DAT_008048c8 + iStack_20 * 2) = 0;
    }
    if (acStack_4[0] == '\b') {
      block_imbalance = 2;
    }
  }
  return;
}

/* ---- block_overvoltage_check at 0x26f68, called by: charge_limit_overvoltage */
/* [verified] highest block over the map limit */

void block_overvoltage_check(void)

{
  bool bVar1;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_block_voltage_max(asStack_4,acStack_8);
  block_voltage_upper_limit();
  if (acStack_8[0] == '\x01') {
    bVar1 = false;
    if (asStack_4[0] < block_v_upper_limit) {
      DAT_008048ec = 0;
      if ((block_overvoltage == 1) || (block_overvoltage == 2)) {
        bVar1 = (int)asStack_4[0] <= (int)block_v_upper_limit - (int)cal_block_v_high_hysteresis;
        if (!bVar1) {
          block_overvoltage = 1;
        }
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        DAT_008048ee = 0;
        if (DAT_008048f0 < cal_122a6) {
          DAT_008048f0 = DAT_008048f0 + 1;
        }
        else {
          block_overvoltage = 0;
        }
      }
    }
    else {
      if (DAT_00805788 == '\0') {
        if (DAT_008048ec < cal_122a2) {
          DAT_008048ec = DAT_008048ec + 1;
        }
        else {
          DAT_00805788 = '\x01';
          bVar1 = true;
        }
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        DAT_008048f0 = 0;
        if (DAT_008048ee < cal_122a4) {
          DAT_008048ee = DAT_008048ee + 1;
        }
        else {
          block_overvoltage = 2;
        }
      }
    }
  }
  else {
    DAT_008048ec = 0;
    DAT_008048ee = 0;
    DAT_008048f0 = 0;
    if (acStack_8[0] == '\b') {
      block_overvoltage = 2;
    }
  }
  return;
}

/* ---- block_undervoltage_check at 0x27124, called by: discharge_limit_undervoltage */
/* [verified] lowest block under the map limit */

void block_undervoltage_check(void)

{
  bool bVar1;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_block_voltage_min(asStack_4,acStack_8);
  block_voltage_lower_limit();
  if (acStack_8[0] == '\x01') {
    if (block_v_lower_limit < asStack_4[0]) {
      DAT_008048f2 = 0;
      if ((block_undervoltage == 1) || (block_undervoltage == 2)) {
        if ((int)asStack_4[0] < (int)cal_block_v_low_hysteresis + (int)block_v_lower_limit) {
          block_undervoltage = 1;
        }
        else {
          DAT_008048f4 = 0;
          if (DAT_008048f6 < cal_122ae) {
            DAT_008048f6 = DAT_008048f6 + 1;
          }
          else {
            block_undervoltage = 0;
          }
        }
      }
      else {
        DAT_008048f4 = 0;
        if (DAT_008048f6 < cal_122ae) {
          DAT_008048f6 = DAT_008048f6 + 1;
        }
        else {
          block_undervoltage = 0;
        }
      }
    }
    else {
      bVar1 = false;
      if (DAT_00805789 == '\0') {
        if (DAT_008048f2 < cal_122aa) {
          DAT_008048f2 = DAT_008048f2 + 1;
        }
        else {
          DAT_00805789 = '\x01';
          bVar1 = true;
        }
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        DAT_008048f6 = 0;
        if (DAT_008048f4 < cal_122ac) {
          DAT_008048f4 = DAT_008048f4 + 1;
        }
        else {
          block_undervoltage = 2;
        }
      }
    }
  }
  else {
    DAT_008048f2 = 0;
    DAT_008048f6 = 0;
    DAT_008048f4 = 0;
    if (acStack_8[0] == '\b') {
      block_undervoltage = 2;
    }
  }
  return;
}

/* ---- charge_limit_overvoltage at 0x272fc, called by: charge_limit_combine */
/* [verified] nearest zero of the two voltage-based limits */

void charge_limit_overvoltage(void)

{
  int iVar1;
  char acStack_8 [4];
  undefined2 auStack_4 [2];
  
  get_battery_power_filtered(auStack_4,acStack_8);
  DAT_00804822 = auStack_4[0];
  pack_overvoltage_check();
  block_overvoltage_check();
  if (acStack_8[0] == '\x01') {
    charge_limit_pack_overvoltage();
    charge_limit_block_overvoltage();
    iVar1 = max((int)chg_lim_pack_v,(int)chg_lim_block_v);
    chg_lim_overvoltage = (short)iVar1;
  }
  else if (acStack_8[0] == '\b') {
    chg_lim_overvoltage = cal_122b0;
  }
  return;
}

/* ---- get_sustained_discharge_limit at 0x273a8, called by: limits_to_can */
/* [verified]  */

int get_sustained_discharge_limit(void)

{
  return (int)dis_sustained;
}

/* ---- get_discharge_limit at 0x273c0, called by: discharge_limit_final */
/* [verified]  */

int get_discharge_limit(void)

{
  return (int)dis_limit_pre;
}

/* ---- get_discharge_target at 0x273d8, called by: discharge_limit_final */
/* [verified]  */

int get_discharge_target(void)

{
  return (int)dis_target_pre;
}

/* ---- get_undervoltage_limits at 0x273f0, called by: soc_detect_from_power_limits */
/* [verified]  */

int get_undervoltage_limits(short *param_1,short *param_2)

{
  short sVar1;
  
  sVar1 = dis_lim_pack_v;
  *param_1 = dis_lim_block_v;
  *param_2 = dis_lim_imbalance;
  return (int)sVar1;
}

/* ---- get_charge_map_at_high_soc at 0x27414, called by: soc_detect_from_power_limits */
/* [verified] the continuous map at 75 % SOC */

int get_charge_map_at_high_soc(void)

{
  return (int)chg_map_at_75pct_soc;
}

/* ---- get_discharge_map_at_low_soc at 0x27428, called by: soc_detect_from_power_limits */
/* [verified] the continuous map at 25 % SOC */

int get_discharge_map_at_low_soc(void)

{
  return (int)dis_map_at_25pct_soc;
}

/* ---- get_charge_limit at 0x2743c, called by: FUN_00018f2c, charge_limit_final */
/* [verified]  */

int get_charge_limit(void)

{
  return (int)chg_limit_pre;
}

/* ---- get_charge_target at 0x27454, called by: charge_limit_final */
/* [verified]  */

int get_charge_target(void)

{
  return (int)chg_target_pre;
}

/* ---- get_overvoltage_limits at 0x2746c, called by: soc_detect_from_power_limits */
/* [verified]  */

int get_overvoltage_limits(short *param_1)

{
  short sVar1;
  
  sVar1 = chg_lim_pack_v;
  *param_1 = chg_lim_block_v;
  return (int)sVar1;
}

/* ---- undervoltage_flags at 0x2749c, called by: FUN_0001e4a0, FUN_0001e6f8, FUN_000302ec, battery_deterioration_limits_inf, discharge_limit_final, soc_detect_from_power_limits */
/* [verified]  */

void undervoltage_flags(undefined1 *param_1,undefined1 *param_2)

{
  char acStack_8 [4];
  undefined1 auStack_4 [4];
  
  get_block_voltage_min(auStack_4,acStack_8);
  if (acStack_8[0] == '\b') {
    *param_1 = 0;
    *param_2 = 0;
  }
  else {
    if (block_undervoltage == 2) {
      *param_1 = 1;
    }
    else {
      *param_1 = 0;
    }
    if (block_imbalance == 2) {
      *param_2 = 1;
    }
    else {
      *param_2 = 0;
    }
  }
  return;
}

/* ---- block_overvoltage_active at 0x27508, called by: FUN_00015548, battery_deterioration_limits_inf, charge_limit_final, soc_detect_from_power_limits, soc_detect_full_overvoltage */
/* [verified]  */

undefined1 block_overvoltage_active(void)

{
  undefined1 uStack_c;
  char acStack_8 [4];
  undefined1 auStack_4 [4];
  
  get_block_voltage_max(auStack_4,acStack_8);
  if (acStack_8[0] == '\b') {
    uStack_c = 0;
  }
  else if (block_overvoltage == 2) {
    uStack_c = 1;
  }
  else {
    uStack_c = 0;
  }
  return uStack_c;
}

/* ---- power_limits_10ms at 0x27560, called by: battery_control_10ms */
/* [verified] everything below works in W, discharge positive, charge negative */

void power_limits_10ms(void)

{
  battery_heat_state();
  FUN_00025b6c();
  FUN_00025814();
  discharge_limit_combine();
  charge_limit_combine();
  limit_reason_flags();
  return;
}

/* ---- regen_torque_at_mcm_limit at 0x278bc, called by: torque_limits */
/* [verified] the motor ECU's regen power map as torque: P*9549/(rpm*1000) */

int regen_torque_at_mcm_limit(void)

{
  int iVar1;
  short sStack_18;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  get_dc_link_voltage(asStack_4,acStack_8);
  get_motor_speed(asStack_c,acStack_10);
  if ((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) {
    iVar1 = lookup_2d(&map_mcm_regen_power,(int)asStack_c[0],(int)asStack_4[0] / 5);
    DAT_008048fc = (short)iVar1;
    iVar1 = mul_div((int)DAT_008048fc,0x7490a,asStack_c[0] * 1000);
    iVar1 = sat_s16(iVar1);
    sStack_18 = (short)iVar1;
  }
  else {
    sStack_18 = cal_regen_torque_default / 2;
  }
  return (int)sStack_18;
}

/* ---- torque_limits at 0x2799c, called by: torque_limits_to_can */
/* [verified] normally fixed +100 and -100 Nm. Only when regen_block is set: max 0 and min starts at
   the PCM's request + 0.1 Nm and rises to 0 */

int torque_limits(short *param_1,undefined2 *param_2)

{
  short sVar1;
  char cVar4;
  short sVar3;
  int iVar2;
  int iStack_1c;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  get_motor_speed(asStack_4,acStack_8);
  cVar4 = get_regen_block_flag();
  sVar3 = regen_torque_at_mcm_limit();
  get_torque_request(asStack_c,acStack_10);
  sVar1 = cal_123ac;
  if (DAT_00805791 != '\0') {
    sVar1 = cal_123ae;
  }
  DAT_00805791 = sVar1 <= asStack_4[0];
  regen_torque_limit_mcm = sVar3;
  if (acStack_10[0] == '\b') {
    torque_max = cal_torque_max_base / 2;
    iStack_1c = (int)cal_torque_min_base / 2;
  }
  else if (cVar4 == '\0') {
    if (regen_block_active == 0) {
      torque_max = cal_torque_max_base / 2;
      iStack_1c = (int)cal_torque_min_base / 2;
    }
    else {
      torque_max = cal_torque_max_base / 2;
      if ((acStack_8[0] != '\x01') || ((bool)DAT_00805791)) {
        iStack_1c = (int)torque_min - (int)cal_torque_min_step / 2;
        iVar2 = abs_s32(iStack_1c - sVar3);
        if (iVar2 <= (int)cal_torque_min_step / 2) {
          iStack_1c = (int)regen_torque_limit_mcm;
          regen_block_active = 0;
        }
      }
      else {
        iStack_1c = (int)torque_min;
      }
    }
  }
  else {
    torque_max = 0;
    if (regen_block_active == 0) {
      iStack_1c = (int)cal_torque_min_step / 2 + (int)asStack_c[0];
      regen_block_active = 1;
    }
    else {
      iStack_1c = (int)cal_torque_min_step / 2 + (int)torque_min;
    }
  }
  iVar2 = clamp(iStack_1c,(int)cal_torque_min_base / 2,0);
  sVar1 = torque_max;
  torque_min = (short)iVar2;
  *param_1 = torque_min;
  *param_2 = 0;
  DAT_00805790 = 0;
  return (int)sVar1;
}

/* ---- soc_from_voltage at 0x27d50, called by: soc_correction_detect */
/* [verified] per block: (V - V_empty) / (V_full - V_empty), both from maps over temperature and
   current */

void soc_from_voltage(void)

{
  int iVar1;
  int iStack_1c;
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  short asStack_8 [2];
  char cStack_4;
  
  cStack_4 = '\0';
  get_battery_current_filtered(asStack_8,acStack_c);
  get_temperature_min(asStack_10,acStack_14);
  if ((((DAT_00805794 == '\x01') && (DAT_00805796 == '\x01')) && (DAT_00805795 == '\x01')) &&
     (((acStack_c[0] == '\x01' && (acStack_14[0] == '\x01')) && (cal_123fa <= asStack_10[0])))) {
    if (asStack_8[0] < 0) {
      iVar1 = lookup_1d(&map_soc_v_min_current,(int)asStack_10[0]);
      if (iVar1 <= asStack_8[0]) {
        cStack_4 = '\x01';
      }
    }
    else {
      iVar1 = lookup_1d(&map_soc_v_max_current,(int)asStack_10[0]);
      if (asStack_8[0] <= iVar1) {
        cStack_4 = '\x01';
      }
    }
  }
  else {
    DAT_00804a96 = cal_123b6;
    DAT_00805797 = 0;
  }
  if (cStack_4 != '\0') {
    for (iStack_1c = 0; iStack_1c < cal_1464d; iStack_1c = iStack_1c + 1) {
      iVar1 = lookup_2d(&map_soc_v_full,(int)soc_v_temp[iStack_1c],(int)soc_v_current);
      *(short *)(&DAT_008049f6 + iStack_1c * 2) = (short)iVar1;
      low_pass_in_place(soc_v_full + iStack_1c,(ushort *)(&DAT_00804ac0 + iStack_1c * 2),
                        (int)*(short *)(&DAT_008049f6 + iStack_1c * 2),(uint)cal_128be);
      iVar1 = lookup_2d(&map_soc_v_empty,(int)soc_v_temp[iStack_1c],(int)soc_v_current);
      *(short *)(&DAT_00804a46 + iStack_1c * 2) = (short)iVar1;
      low_pass_in_place(soc_v_empty + iStack_1c,(ushort *)(&DAT_00804ae8 + iStack_1c * 2),
                        (int)*(short *)(&DAT_00804a46 + iStack_1c * 2),(uint)cal_128c0);
      iVar1 = sat_0_32767((int)soc_v_full[iStack_1c] - (int)soc_v_empty[iStack_1c]);
      *(short *)(&DAT_008049ce + iStack_1c * 2) = (short)iVar1;
      iVar1 = sat_0_32767((int)soc_v_block[iStack_1c] - (int)soc_v_empty[iStack_1c]);
      *(short *)(&DAT_008049a6 + iStack_1c * 2) = (short)iVar1;
      if (*(short *)(&DAT_008049ce + iStack_1c * 2) == 0) {
        iVar1 = sat_0_32767(*(short *)(&DAT_008049a6 + iStack_1c * 2) * 10000);
        soc_from_v[iStack_1c] = (short)iVar1;
      }
      else {
        iVar1 = sat_0_32767((*(short *)(&DAT_008049a6 + iStack_1c * 2) * 10000) /
                            (int)*(short *)(&DAT_008049ce + iStack_1c * 2));
        soc_from_v[iStack_1c] = (short)iVar1;
      }
      low_pass_in_place(soc_from_v_filt + iStack_1c,(ushort *)(&DAT_00804a98 + iStack_1c * 2),
                        (int)soc_from_v[iStack_1c],(uint)cal_128bc);
    }
    if (DAT_00804a96 != 0) {
      DAT_00804a96 = DAT_00804a96 + -1;
    }
    if (DAT_00804a96 == 0) {
      DAT_00805797 = 1;
    }
  }
  return;
}

/* ---- soc_filter_current at 0x281dc, called by: soc_inputs_10ms */
/* [verified] gain 0.01 per 10 ms */

void soc_filter_current(void)

{
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  get_battery_current_filtered(asStack_4,acStack_8);
  if (acStack_8[0] == '\b') {
    DAT_00804b12 = cal_128c2;
    DAT_00805798 = acStack_8[0];
  }
  else {
    low_pass_in_place(&soc_current,&DAT_00804b14,(int)asStack_4[0],(uint)cal_128c6);
    if (DAT_00804b12 != 0) {
      DAT_00804b12 = DAT_00804b12 + -1;
    }
    if (DAT_00804b12 == 0) {
      DAT_00805798 = acStack_8[0];
    }
    else {
      DAT_00805798 = '\0';
    }
  }
  return;
}

/* ---- soc_count_and_clamp at 0x28418, called by: soc_update */
/* [verified] clamps to 28 to 72 % until a correction point was seen, 0 to 100 % afterwards */

int soc_count_and_clamp(int *param_1,short *param_2,int *param_3,undefined2 *param_4,
                       undefined4 *param_5,undefined2 *param_6,sbyte *param_7,sbyte *param_8)

{
  int iVar1;
  short sStack_c;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_max(asStack_4,acStack_8);
  if ((full_soc_range_inf != 0) && (soc <= cal_soc_window_min)) {
    DAT_00808ea1 = 1;
  }
  if (acStack_8[0] == '\x01') {
    iVar1 = lookup_2d(&map_charge_efficiency,(int)asStack_4[0],(int)soc);
    charge_efficiency = (short)iVar1;
  }
  if (DAT_00805798 == '\x01') {
    sStack_c = soc_coulomb_count(param_1,param_2,param_3,param_4,param_5,param_6);
    if (soc_above_window_ok_inf == 0) {
      *param_7 = 0;
      if ((soc_state == 8) || (soc_state == 9)) {
        if (cal_soc_max <= sStack_c) {
          sStack_c = cal_soc_max;
          iVar1 = mul_div((int)cal_soc_max,cal_soc_capacity,10000);
          *param_1 = iVar1;
        }
      }
      else if (cal_soc_window_max <= sStack_c) {
        sStack_c = cal_soc_window_max;
        iVar1 = mul_div((int)cal_soc_window_max,cal_soc_capacity,10000);
        *param_1 = iVar1;
      }
    }
    else {
      DAT_00808ea1 = 0;
      if (cal_soc_window_max_release < sStack_c) {
        *param_7 = soc_above_window_ok_inf;
      }
      else {
        *param_7 = 0;
      }
      if (cal_soc_max <= sStack_c) {
        sStack_c = cal_soc_max;
        iVar1 = mul_div((int)cal_soc_max,cal_soc_capacity,10000);
        *param_1 = iVar1;
      }
    }
    if (soc_below_window_ok_inf == 0) {
      *param_8 = 0;
      if (sStack_c <= cal_soc_window_min) {
        sStack_c = cal_soc_window_min;
        iVar1 = mul_div((int)cal_soc_window_min,cal_soc_capacity,10000);
        *param_1 = iVar1;
      }
    }
    else {
      if (sStack_c < cal_soc_window_min_release) {
        *param_8 = soc_below_window_ok_inf;
      }
      else {
        *param_8 = 0;
      }
      if (sStack_c <= cal_soc_min) {
        sStack_c = cal_soc_min;
        iVar1 = mul_div((int)cal_soc_min,cal_soc_capacity,10000);
        *param_1 = iVar1;
      }
    }
  }
  else {
    *param_7 = soc_above_window_ok_inf;
    sStack_c = soc;
    *param_1 = soc_charge;
    *param_2 = soc_since_correction;
    *param_3 = charge_since_correction;
    *param_4 = DAT_00808de2;
    *param_5 = DAT_00808d8c;
    *param_6 = DAT_00808de8;
    *param_8 = soc_below_window_ok_inf;
  }
  return (int)sStack_c;
}

/* ---- soc_coulomb_count at 0x2873c, called by: soc_count_and_clamp */
/* [verified] SOC = charge * 10000 / 1170000, 0.01 A s: 100 % = 11700 A s = 3.25 Ah. Charging counts
   x 0.98. Matches the drive logs (11664 A s) */

int soc_coulomb_count(int *param_1,undefined2 *param_2,int *param_3,undefined2 *param_4,int *param_5
                     ,ushort *param_6)

{
  int iVar1;
  int lo;
  uint uVar2;
  char cVar3;
  bool bStack_28;
  short sStack_c;
  int iStack_4;
  
  if ((soc_state == 8) || (soc_state == 9)) {
    if (DAT_00808ea2 == '\0') {
      iStack_4 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
      DAT_00808ea2 = '\x01';
    }
    else {
      iStack_4 = DAT_00808d94;
    }
  }
  else {
    iStack_4 = mul_div((int)soc,cal_soc_capacity,10000);
    DAT_00808ea2 = '\0';
  }
  if (DAT_00808ea1 == '\0') {
    DAT_00804b1c = charge_efficiency;
  }
  else {
    iVar1 = lookup_1d(&map_charge_efficiency_alt,(int)soc);
    DAT_00804b1c = (short)iVar1;
  }
  if (soc_current < 0) {
    iVar1 = add_sat_s32(soc_charge,-(((int)DAT_00804b1c * (int)soc_current) / 10000));
    *param_1 = iVar1;
    iVar1 = add_sat_s32(charge_since_correction,
                        -(((int)charge_efficiency * (int)soc_current) / 10000));
    *param_3 = iVar1;
    iStack_4 = add_sat_s32(iStack_4,-(((int)charge_efficiency * (int)soc_current) / 10000));
  }
  else {
    iVar1 = add_sat_s32(soc_charge,-(int)soc_current);
    *param_1 = iVar1;
    iVar1 = add_sat_s32(charge_since_correction,-(int)soc_current);
    *param_3 = iVar1;
    iStack_4 = add_sat_s32(iStack_4,-(int)soc_current);
  }
  iVar1 = mul_div(*param_1,10000,cal_soc_capacity);
  iVar1 = sat_s16(iVar1);
  sStack_c = (short)iVar1;
  iVar1 = mul_div(*param_3,10000,cal_soc_capacity);
  iVar1 = sat_s16(iVar1);
  *param_2 = (short)iVar1;
  iVar1 = mul_div((int)cal_129bc,cal_soc_capacity,10000);
  lo = mul_div((int)cal_soc_min,cal_soc_capacity,10000);
  DAT_00808d94 = clamp(iStack_4,lo,iVar1);
  iVar1 = mul_div(DAT_00808d94,10000,cal_soc_capacity);
  iVar1 = sat_s16(iVar1);
  DAT_00808de4 = (undefined2)iVar1;
  uVar2 = sat_u16(DAT_00808de8 + 1);
  *param_6 = (ushort)uVar2;
  iVar1 = lookup_1d(&map1d_104c4,(int)soc_current);
  DAT_00808dec = (short)iVar1;
  iVar1 = add_sat_s32(DAT_00808d8c,(int)DAT_00808dec);
  *param_5 = iVar1;
  if (*param_6 == 0) {
    iVar1 = sat_s16(*param_5);
    *param_4 = (short)iVar1;
  }
  else {
    iVar1 = sat_s16(*param_5 / (int)(uint)*param_6);
    *param_4 = (short)iVar1;
  }
  cVar3 = FUN_00020c68();
  bStack_28 = true;
  if (cal_129c0 <= sStack_c) {
    if (cal_1464c != 0 || cVar3 != '\0') {
      if (full_soc_range_inf == 0) {
        bStack_28 = (cal_1464b & DAT_0080579c) != 0;
        if (bStack_28) {
          sStack_c = DAT_00808dea;
          iVar1 = mul_div((int)DAT_00808dea,cal_soc_capacity,10000);
          *param_1 = iVar1;
          DAT_0080579e = 1;
        }
        bStack_28 = !bStack_28;
      }
      else if (((DAT_00805799 | DAT_0080579a | DAT_0080579b) & DAT_0080579d == '\0') != 0) {
        bStack_28 = false;
        sStack_c = cal_129c2;
        iVar1 = mul_div((int)cal_129c2,cal_soc_capacity,10000);
        *param_1 = iVar1;
        DAT_0080579d = '\x01';
        DAT_0080579e = 1;
      }
    }
    if (((bStack_28) && (cal_129be < sStack_c)) &&
       ((DAT_0080579a == 0 && DAT_00805799 == 0) && DAT_0080579b == 0)) {
      DAT_0080579d = '\0';
      DAT_0080579e = 0;
    }
  }
  return (int)sStack_c;
}

/* ---- soc_block_check_inf at 0x29c5c, called by: soc_low_correction_inf */
/* [inferred]  */

undefined1 soc_block_check_inf(void)

{
  int iVar1;
  int iStack_10;
  undefined1 uStack_c;
  undefined1 auStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  auStack_8[0] = 0;
  uStack_c = 0;
  if (((DAT_00805794 == '\b') || (DAT_00805796 == '\b')) || (DAT_00805795 == '\b')) {
    for (iStack_10 = 0; iStack_10 < cal_1464d; iStack_10 = iStack_10 + 1) {
      iVar1 = sat_s16(cal_129fe * 10);
      *(short *)(&DAT_00808df0 + iStack_10 * 2) = (short)iVar1;
      (&DAT_008057bd)[iStack_10] = 0;
      (&DAT_008057a9)[iStack_10] = 0;
    }
  }
  else {
    if ((DAT_008057a8 == '\0' & DAT_00805793) != 0) {
      get_temperature_min(asStack_4,auStack_8);
      if (asStack_4[0] < cal_12a02) {
        DAT_008057a8 = '\x01';
      }
      else {
        DAT_00808dee = usable_soc_width_inf;
      }
    }
    if (DAT_00805797 != '\0') {
      for (iStack_10 = 0; iStack_10 < cal_1464d; iStack_10 = iStack_10 + 1) {
        iVar1 = lookup_2d(&map2d_104d0,(int)soc_v_temp[iStack_10],(int)DAT_00808dee);
        *(short *)(&DAT_00808df0 + iStack_10 * 2) = (short)iVar1;
        if (soc_from_v_filt[iStack_10] < *(short *)(&DAT_00808df0 + iStack_10 * 2)) {
          if ((byte)(&DAT_008057bd)[iStack_10] < cal_1464e) {
            (&DAT_008057bd)[iStack_10] = (&DAT_008057bd)[iStack_10] + '\x01';
            (&DAT_008057a9)[iStack_10] = 0;
          }
          else {
            (&DAT_008057bd)[iStack_10] = cal_1464e;
            (&DAT_008057a9)[iStack_10] = 1;
            uStack_c = 1;
          }
        }
        else {
          (&DAT_008057bd)[iStack_10] = 0;
          (&DAT_008057a9)[iStack_10] = 0;
        }
      }
    }
  }
  return uStack_c;
}

/* ---- soc_low_correction_inf at 0x29f50, called by: soc_correction_detect */
/* [inferred]  */

void soc_low_correction_inf(void)

{
  int iVar1;
  short sStack_14;
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_battery_current_filtered(asStack_4,acStack_8);
  if ((acStack_8[0] == '\x01') && (cal_12b34 <= soc)) {
    DAT_008057d1 = soc_block_check_inf();
    if (DAT_008057d1 == '\0') {
      DAT_008044d4 = 0;
      DAT_008044d0 = 0;
      DAT_00808dea = soc;
      DAT_0080579c = 0;
    }
    else {
      if (asStack_4[0] < 0) {
        DAT_008044d0 = add_sat_s32(DAT_008044d0,(int)asStack_4[0]);
      }
      else {
        DAT_008044d4 = add_sat_s32(DAT_008044d4,(int)asStack_4[0]);
      }
      DAT_00808d98 = add_sat_s32(DAT_008044d4,DAT_008044d0);
      if (DAT_00808d98 < 0) {
        DAT_00808dea = soc;
        DAT_0080579c = 0;
      }
      else {
        iVar1 = mul_div(DAT_00808d98,10000,cal_soc_capacity);
        if (iVar1 == -0x80000000) {
          sStack_14 = 0x7fff;
        }
        else {
          iVar1 = add_sat_s32((int)cal_12b34,-iVar1);
          iVar1 = sat_s16(iVar1);
          sStack_14 = (short)iVar1;
        }
        if (sStack_14 < cal_12b36) {
          DAT_00808dea = cal_12b36;
        }
        else {
          DAT_00808dea = sStack_14;
        }
        DAT_0080579c = 1;
      }
    }
  }
  else {
    DAT_008044d4 = 0;
    DAT_008044d0 = 0;
    DAT_00808dea = soc;
    DAT_0080579c = 0;
  }
  return;
}

/* ---- full_soc_range_allowed_inf at 0x2a82c, called by: soc_inputs_10ms */
/* [inferred]  */

void full_soc_range_allowed_inf(void)

{
  if (cal_1464f == 0) {
    if (full_soc_range_inf == 0) {
      if (cal_12bba < usable_soc_width_inf) {
        if (((DAT_008057da == '\0') || (soc_current < cal_12bb6)) || (cal_12bb8 < soc_current)) {
          DAT_00804ec0 = 0;
          DAT_008057db = 0;
          full_soc_range_inf = 0;
        }
        else if (DAT_00804ec0 < cal_12bbc) {
          DAT_00804ec0 = DAT_00804ec0 + 1;
          DAT_008057db = 0;
          full_soc_range_inf = 0;
        }
        else {
          DAT_008057db = 1;
          if (((DAT_008057d1 == '\0' || DAT_008057d2 != '\0') || DAT_008057d3 != '\0') ||
              DAT_008057d9 != '\0') {
            full_soc_range_inf = 0;
          }
          else {
            full_soc_range_inf = 1;
          }
        }
      }
      else {
        DAT_00804ec0 = 0;
        full_soc_range_inf = 1;
      }
    }
    else {
      full_soc_range_inf = (DAT_008057d3 == '\0' && DAT_008057d2 == '\0') && DAT_008057d9 == '\0';
    }
  }
  else {
    DAT_00804ec0 = 0;
    full_soc_range_inf = 1;
  }
  return;
}

/* ---- soc_range_learn_condition_inf at 0x2ba6c, called by: soc_1s */
/* [inferred]  */

void soc_range_learn_condition_inf(void)

{
  undefined1 auStack_30 [4];
  undefined1 auStack_2c [4];
  undefined1 auStack_28 [4];
  undefined1 auStack_24 [4];
  undefined1 auStack_20 [4];
  undefined1 auStack_1c [4];
  int iStack_18;
  uint uStack_14;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  if (cal_14650 == 0) {
    DAT_008057da = '\0';
  }
  else {
    get_temperature_max(asStack_4,acStack_8);
    get_temperature_min(asStack_c,acStack_10);
    FUN_00022d08(&uStack_14,&iStack_18,auStack_1c,auStack_20,auStack_24,auStack_28,auStack_2c,
                 auStack_30);
    if ((((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) && (asStack_4[0] <= cal_12c54)) &&
       (cal_12c56 <= asStack_c[0])) {
      if (DAT_008057da == '\0') {
        if ((uStack_14 < (uint)cal_1053c) || (iStack_18 < cal_10538)) {
          DAT_008057da = '\0';
        }
        else if (((soc_detected_full_overvoltage == 0 && soc_detected_full == 0) &&
                 soc_detected_full_power == 0) && DAT_008057e9 == '\0') {
          DAT_008057da = '\0';
        }
        else {
          DAT_008057da = '\x01';
        }
      }
      else if ((soc_detected_empty_power != 0 || soc_detected_empty != 0) || DAT_008057ed != '\0') {
        DAT_008057da = '\0';
      }
    }
    else {
      DAT_008057da = '\0';
    }
  }
  return;
}

/* ---- soc_detect_from_power_limits at 0x2bbbc, called by: soc_inputs_10ms */
/* [verified] full when over-voltage has taken away nearly all charge power for 25 s, empty when
   under-voltage has taken away the discharge power */

undefined1 soc_detect_from_power_limits(undefined1 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  char cVar4;
  uint uVar3;
  short asStack_3c [2];
  int iStack_38;
  char acStack_34 [4];
  char acStack_30 [4];
  undefined4 uStack_2c;
  short asStack_28 [2];
  short asStack_24 [2];
  int iStack_20;
  char cStack_1c;
  char cStack_18;
  char acStack_14 [4];
  short asStack_10 [2];
  char acStack_c [4];
  short asStack_8 [2];
  undefined1 uStack_4;
  
  *param_1 = 0;
  uStack_4 = 0;
  get_temperature_min(asStack_8,acStack_c);
  get_battery_current_filtered(asStack_10,acStack_14);
  if ((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) {
    if (asStack_8[0] < cal_soc_low_detect_min_temp) {
      DAT_00808380 = cal_12c5a;
      DAT_00805150 = 0;
      DAT_00805152 = 0;
      *param_1 = 0;
    }
    else {
      cStack_18 = '\0';
      cStack_1c = '\x01';
      iStack_20 = get_discharge_map_at_low_soc();
      uStack_2c = get_undervoltage_limits(asStack_24,asStack_28);
      undervoltage_flags(acStack_30,acStack_34);
      iVar1 = lookup_1d(&map_empty_power_share_a,(int)asStack_8[0]);
      DAT_00805158 = (ushort)iVar1;
      uVar3 = lookup_1d(&map_empty_power_share_b,(int)asStack_8[0]);
      DAT_0080515a = (undefined2)uVar3;
      DAT_0080514a = (short)(((uint)((int)((uint)DAT_00805158 * iStack_20) >> 0x10) >> 0x10) +
                             (uint)DAT_00805158 * iStack_20 >> 0x10);
      iVar1 = (uVar3 & 0xffff) * iStack_20;
      DAT_0080514c = (short)(((uint)(iVar1 >> 0x10) >> 0x10) + iVar1 >> 0x10);
      if (asStack_24[0] < DAT_0080514a) {
        if (DAT_00805150 != 0xffff) {
          DAT_00805150 = DAT_00805150 + 1;
        }
        if (cal_soc_empty_power_time <= DAT_00805150) {
          cStack_1c = '\0';
          cStack_18 = '\x01';
        }
      }
      else {
        DAT_00805150 = 0;
      }
      if (cStack_1c != '\0') {
        if (asStack_28[0] < DAT_0080514c) {
          if (DAT_00805152 != 0xffff) {
            DAT_00805152 = DAT_00805152 + 1;
          }
          if (cal_12c98 <= DAT_00805152) {
            cStack_18 = '\x01';
          }
        }
        else {
          DAT_00805152 = 0;
        }
      }
      if (cStack_18 == '\0') {
        DAT_00808380 = cal_12c5a;
        *param_1 = 0;
      }
      else if ((cal_12c60 < asStack_10[0]) || (asStack_10[0] < cal_12c62)) {
        *param_1 = 0;
      }
      else if (acStack_34[0] == '\0' && acStack_30[0] == '\0') {
        if (DAT_00808380 == 0) {
          *param_1 = 0;
        }
        else {
          *param_1 = 1;
        }
      }
      else {
        DAT_00808380 = cal_12c5a;
        *param_1 = 1;
      }
    }
    iStack_38 = get_charge_map_at_high_soc();
    uVar2 = get_overvoltage_limits(asStack_3c);
    cVar4 = block_overvoltage_active(uVar2);
    uVar3 = lookup_1d(&map_full_power_share,(int)asStack_8[0]);
    DAT_0080515c = (undefined2)uVar3;
    iStack_38 = (uVar3 & 0xffff) * iStack_38;
    DAT_0080514e = (short)(((uint)(iStack_38 >> 0x10) >> 0x10) + iStack_38 >> 0x10);
    if (DAT_0080514e < asStack_3c[0]) {
      if (DAT_00805156 != 0xffff) {
        DAT_00805156 = DAT_00805156 + 1;
      }
      if (DAT_00805156 < cal_soc_full_power_time) {
        DAT_0080837e = cal_12c58;
        uStack_4 = 0;
      }
      else if ((cal_12c5c < asStack_10[0]) || (asStack_10[0] < cal_12c5e)) {
        uStack_4 = 0;
      }
      else if (cVar4 == '\0') {
        if (DAT_0080837e == 0) {
          uStack_4 = 0;
        }
        else {
          uStack_4 = 1;
        }
      }
      else {
        DAT_0080837e = cal_12c58;
        uStack_4 = 1;
      }
    }
    else {
      DAT_00805156 = 0;
      DAT_0080837e = cal_12c58;
      uStack_4 = 0;
    }
  }
  else {
    DAT_0080837e = cal_12c58;
    DAT_00805150 = 0;
    DAT_00805152 = 0;
    *param_1 = 0;
    DAT_00808380 = cal_12c5a;
    DAT_00805154 = 0;
    uStack_4 = 0;
  }
  return uStack_4;
}

/* ---- soc_rescale_for_display at 0x2bfdc, called by: soc_1s */
/* [verified] 0x307 SOC, stretched so that the learned usable width fills 25 to 75 % */

void soc_rescale_for_display(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int lo;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  
  bVar1 = false;
  iVar2 = min((int)usable_soc_width_inf,(int)cal_usable_soc_width_max_inf);
  iStack_10 = -(int)cal_usable_soc_width_max_inf;
  if (iStack_10 <= soc_since_correction) {
    iStack_10 = (int)soc_since_correction;
  }
  if (DAT_00808ea4 == '\0') {
    if (soc_above_window_ok_inf == 0) {
      bVar1 = true;
    }
    else {
      DAT_00808ea4 = '\x01';
    }
  }
  if (!bVar1) {
    if (soc_below_window_ok_inf == 0) {
      if (cal_12cce < iVar2) {
        if (cal_12cd2 < soc) {
          bVar1 = true;
        }
        else {
          iStack_1c = mul_div((int)cal_12cd2 - (int)soc,(int)cal_12cd2 - (int)cal_soc_empty_mark,
                              (iVar2 - soc) + iStack_10 + (int)cal_12cd2);
          if (iStack_1c < -0x7fffffff) {
            iStack_18 = cal_12cd2 + 1;
            iStack_1c = 0x7fffffff;
          }
          else {
            iStack_18 = (int)cal_12cd2;
            iStack_1c = -iStack_1c;
          }
          iStack_14 = add_sat_s32(iStack_18,iStack_1c);
        }
      }
      else if (cal_12cd0 < iVar2) {
        iStack_1c = mul_div((int)cal_soc_full_mark - (int)soc,
                            (int)cal_soc_full_mark - (int)cal_soc_empty_mark,iVar2);
        if (iStack_1c < -0x7fffffff) {
          iStack_20 = cal_soc_full_mark + 1;
          iStack_1c = 0x7fffffff;
        }
        else {
          iStack_20 = (int)cal_soc_full_mark;
          iStack_1c = -iStack_1c;
        }
        iStack_14 = add_sat_s32(iStack_20,iStack_1c);
      }
      else {
        iStack_1c = mul_div((int)cal_soc_full_mark - (int)soc,
                            (int)cal_soc_full_mark - (int)cal_soc_empty_mark,(int)cal_12cd0);
        if (iStack_1c < -0x7fffffff) {
          iStack_20 = cal_soc_full_mark + 1;
          iStack_1c = 0x7fffffff;
        }
        else {
          iStack_20 = (int)cal_soc_full_mark;
          iStack_1c = -iStack_1c;
        }
        iStack_14 = add_sat_s32(iStack_20,iStack_1c);
      }
    }
    else {
      DAT_00808ea4 = '\0';
      bVar1 = true;
    }
  }
  if (bVar1) {
    soc_display = soc;
    iVar2 = sat_s16((int)cal_soc_full_mark - (int)cal_soc_empty_mark);
    usable_soc_width_out = (short)iVar2;
  }
  else {
    if (iStack_14 < cal_soc_window_min) {
      soc_display = cal_soc_window_min;
    }
    else {
      iVar3 = sat_s16(iStack_14);
      soc_display = (short)iVar3;
    }
    iVar3 = (int)cal_soc_full_mark;
    iVar4 = (int)soc;
    lo = sat_s16((int)cal_soc_full_mark - (int)cal_soc_empty_mark);
    iVar2 = clamp((iStack_10 + iVar2 + iVar3) - iVar4,lo,(int)cal_usable_soc_width_max_inf);
    usable_soc_width_out = (short)iVar2;
  }
  return;
}

/* ---- soc_preset_by_command at 0x2c374, called by: soc_update */
/* [verified] service command sets the SOC to 75, 25 or 50 % */

byte soc_preset_by_command(byte *param_1,short *param_2,int *param_3,sbyte *param_4,sbyte *param_5)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  
  uVar5 = FUN_000564b4();
  bVar1 = soc_state;
  bVar4 = cal_1465b;
  bVar3 = cal_14659;
  bVar2 = cal_14657;
  if (uVar5 == cal_152e5) {
    *param_1 = cal_14658;
    *param_2 = cal_soc_preset_a;
    iVar6 = mul_div((int)cal_soc_preset_a,cal_soc_capacity,10000);
    *param_3 = iVar6;
    *param_4 = cal_14651;
    *param_5 = cal_14654;
    bVar1 = bVar2;
  }
  else if (uVar5 == cal_152e8) {
    *param_1 = cal_1465c;
    *param_2 = cal_soc_preset_c;
    iVar6 = mul_div((int)cal_soc_preset_c,cal_soc_capacity,10000);
    *param_3 = iVar6;
    *param_4 = cal_14653;
    *param_5 = cal_14656;
    bVar1 = bVar4;
  }
  else if (uVar5 == cal_152e7) {
    *param_1 = cal_1465a;
    *param_2 = cal_soc_preset_b;
    iVar6 = mul_div((int)cal_soc_preset_b,cal_soc_capacity,10000);
    *param_3 = iVar6;
    *param_4 = cal_14652;
    *param_5 = cal_14655;
    bVar1 = bVar3;
  }
  else {
    *param_1 = DAT_00808ea5;
    *param_2 = soc;
    *param_3 = soc_charge;
    *param_4 = soc_above_window_ok_inf;
    *param_5 = soc_below_window_ok_inf;
  }
  return bVar1;
}

/* ---- soc_correction_by_zone at 0x2c504, called by: soc_correction_detect */
/* [verified]  */

void soc_correction_by_zone(void)

{
  undefined1 uVar1;
  undefined1 auStack_14 [4];
  undefined1 auStack_10 [4];
  undefined1 auStack_c [4];
  undefined1 auStack_8 [4];
  undefined1 auStack_4 [4];
  
  auStack_4[0] = 0;
  auStack_8[0] = 0;
  auStack_c[0] = 0;
  auStack_10[0] = 0;
  auStack_14[0] = 0;
  if (((DAT_00805798 == '\x01') && (DAT_008057a7 == '\x01')) && (DAT_008057a6 == '\x01')) {
    if (soc_current_zone == 5) {
      DAT_008057d4 = soc_detect_full_strong_charge_inf(auStack_8);
      DAT_008057d7 = 0;
      DAT_008057f2 = 0;
      DAT_008057d6 = 0;
      DAT_008057f1 = 0;
      DAT_008057d5 = 0;
      DAT_008057f0 = 0;
      DAT_008057ef = auStack_8[0];
      DAT_00805799 = 0;
      DAT_0080579a = 0;
      DAT_0080579b = 0;
    }
    else if (soc_current_zone == 4) {
      DAT_008057d5 = soc_detect_empty_strong_discharge_inf(auStack_4,auStack_c);
      DAT_008057d7 = 0;
      DAT_008057f2 = 0;
      DAT_008057d6 = 0;
      DAT_008057f1 = 0;
      DAT_008057f0 = auStack_4[0];
      DAT_008057d4 = 0;
      DAT_008057ef = 0;
      DAT_00805799 = auStack_c[0];
      DAT_0080579a = 0;
      DAT_0080579b = 0;
    }
    else if (soc_current_zone == 3) {
      DAT_008057d6 = soc_detect_full_light_charge_inf(auStack_8);
      DAT_008057d7 = 0;
      DAT_008057f2 = 0;
      DAT_008057f1 = auStack_8[0];
      DAT_008057d5 = 0;
      DAT_008057f0 = 0;
      DAT_008057d4 = 0;
      DAT_008057ef = 0;
      DAT_00805799 = 0;
      DAT_0080579a = 0;
      DAT_0080579b = 0;
    }
    else if (soc_current_zone == 2) {
      DAT_008057d7 = soc_detect_empty_light_discharge_inf(auStack_4,auStack_10);
      DAT_008057f2 = auStack_4[0];
      DAT_008057d6 = 0;
      DAT_008057f1 = 0;
      DAT_008057d5 = 0;
      DAT_008057f0 = 0;
      DAT_008057d4 = 0;
      DAT_008057ef = 0;
      DAT_00805799 = 0;
      DAT_0080579a = auStack_10[0];
      DAT_0080579b = 0;
    }
    else {
      uVar1 = soc_detect_empty_rest_inf(auStack_4,auStack_14);
      DAT_008057d6 = soc_detect_full_rest_inf(auStack_8);
      DAT_008057f2 = auStack_4[0];
      DAT_008057f1 = auStack_8[0];
      DAT_008057d5 = 0;
      DAT_008057f0 = 0;
      DAT_008057d4 = 0;
      DAT_008057ef = 0;
      DAT_00805799 = 0;
      DAT_0080579a = 0;
      DAT_0080579b = auStack_14[0];
      DAT_008057d7 = uVar1;
    }
  }
  else {
    DAT_008057d7 = 0;
    DAT_008057f2 = 0;
    DAT_008057d6 = 0;
    DAT_008057f1 = 0;
    DAT_008057d5 = 0;
    DAT_008057f0 = 0;
    DAT_008057d4 = 0;
    DAT_008057ef = 0;
    DAT_00805799 = 0;
    DAT_0080579a = 0;
    DAT_0080579b = 0;
  }
  return;
}

/* ---- soc_update at 0x2c844, called by: soc_1s */
/* [verified] state machine: counts current, corrects the SOC when block voltages show nearly full
   or nearly empty */

void soc_update(void)

{
  if (DAT_00808ea9 == '\0') {
    soc_state = cal_1465f;
    soc = cal_soc_initial;
    soc_charge = mul_div((int)cal_soc_initial,cal_soc_capacity,10000);
    soc_above_window_ok_inf = cal_1465d;
    soc_below_window_ok_inf = cal_1465e;
    DAT_00808ea9 = '\x01';
    DAT_00808ea5 = cal_14660;
  }
  else {
    soc = soc_count_and_clamp(&soc_charge,&soc_since_correction,&charge_since_correction,
                              &DAT_00808de2,&DAT_00808d8c,&DAT_00808de8,&soc_above_window_ok_inf,
                              &soc_below_window_ok_inf);
    soc_detected_full = soc_correction_detect(&DAT_008057e9,&soc_detected_empty,&DAT_008057ed);
    if (soc_state == 0) {
      soc_state = soc_state_0_to_2(&soc,&soc_charge,&soc_above_window_ok_inf,
                                   &soc_below_window_ok_inf,&DAT_008057f3,&soc_corrected_at_full_inf
                                   ,&soc_corrected_at_empty_inf,&DAT_00808ea5,&usable_soc_width_inf)
      ;
    }
    else if ((soc_state == 1) || (soc_state == 2)) {
      DAT_00808eac = soc_correction_age_inf(&DAT_00808eaa,&DAT_00808ea8,&DAT_00808eab);
      DAT_00805792 = FUN_0002a34c();
      soc_state = soc_state_0_to_2(&soc,&soc_charge,&soc_above_window_ok_inf,
                                   &soc_below_window_ok_inf,&DAT_008057f3,&soc_corrected_at_full_inf
                                   ,&soc_corrected_at_empty_inf,&DAT_00808ea5,&usable_soc_width_inf)
      ;
    }
    else if ((soc_state == 3) || (soc_state == 4)) {
      DAT_00808eac = soc_correction_age_inf(&DAT_00808eaa,&DAT_00808ea8,&DAT_00808eab);
      DAT_00805792 = FUN_0002a34c();
      soc_state = soc_state_3_and_4(&soc,&soc_charge,&soc_above_window_ok_inf,
                                    &soc_below_window_ok_inf,&DAT_008057f3,
                                    &soc_corrected_at_full_inf,&soc_corrected_at_empty_inf,
                                    &DAT_00808ea5,&usable_soc_width_inf);
    }
    else if (soc_state == 5) {
      DAT_00808eac = soc_correction_age_inf(&DAT_00808eaa,&DAT_00808ea8,&DAT_00808eab);
      soc_state = soc_state_5_to_7(&soc,&soc_charge,&soc_above_window_ok_inf,
                                   &soc_below_window_ok_inf,&DAT_008057f3,&soc_corrected_at_full_inf
                                   ,&soc_corrected_at_empty_inf,&DAT_00808ea3,&DAT_00808ea6,
                                   &DAT_00808ea7,&usable_soc_width_inf,&DAT_00808ea5);
    }
    else if ((soc_state == 6) || (soc_state == 7)) {
      DAT_00808eac = soc_correction_age_inf(&DAT_00808eaa,&DAT_00808ea8,&DAT_00808eab);
      DAT_00805792 = FUN_0002a34c();
      soc_state = soc_state_5_to_7(&soc,&soc_charge,&soc_above_window_ok_inf,
                                   &soc_below_window_ok_inf,&DAT_008057f3,&soc_corrected_at_full_inf
                                   ,&soc_corrected_at_empty_inf,&DAT_00808ea3,&DAT_00808ea6,
                                   &DAT_00808ea7,&usable_soc_width_inf,&DAT_00808ea5);
    }
    else if ((soc_state == 8) || (soc_state == 9)) {
      DAT_00808ea3 = FUN_0002a3f4(&DAT_00808ea6,&DAT_00808ea7);
      soc_state = soc_state_8_and_9(&soc,&soc_charge,&soc_above_window_ok_inf,
                                    &soc_below_window_ok_inf,&DAT_008057f3,
                                    &soc_corrected_at_full_inf,&soc_corrected_at_empty_inf,
                                    &DAT_00808ea3,&DAT_00808ea6,&DAT_00808ea7,&DAT_00808ea5);
    }
  }
  if (DAT_008057f3 != '\0') {
    soc_since_correction = 0;
    charge_since_correction = 0;
    DAT_00808de2 = 0;
    DAT_00808d8c = 0;
    DAT_00808de8 = 0;
    DAT_00808eac = 0;
    DAT_00808eaa = 0;
    DAT_00808ea8 = 0;
    DAT_008057f4 = 1;
    DAT_00805792 = 1;
    DAT_008057f3 = '\0';
    DAT_00808eab = 0;
  }
  soc_state = soc_preset_by_command
                        (&DAT_00808ea5,&soc,&soc_charge,&soc_above_window_ok_inf,
                         &soc_below_window_ok_inf);
  return;
}

/* ---- soc_state_8_and_9 at 0x2cdb8, called by: soc_update */
/* [verified]  */

byte soc_state_8_and_9(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5
                      ,undefined1 *param_6,undefined1 *param_7,undefined1 *param_8,char *param_9,
                      char *param_10,undefined1 *param_11)

{
  byte bVar1;
  int iVar2;
  byte bStack_4;
  
  bVar1 = soc_state;
  bStack_4 = soc_state;
  *param_1 = soc;
  *param_2 = soc_charge;
  *param_3 = soc_above_window_ok_inf;
  *param_4 = soc_below_window_ok_inf;
  *param_5 = 0;
  *param_6 = 0;
  *param_7 = 0;
  *param_10 = DAT_00808ea7;
  *param_9 = DAT_00808ea6;
  *param_8 = DAT_00808ea3;
  *param_11 = DAT_00808ea5;
  if (bVar1 == 8) {
    if (soc_detected_empty_power == 0) {
      if (DAT_008057ed == '\0') {
        if (*param_9 == '\0') {
          if (*param_10 != '\0') {
            bStack_4 = 5;
            if (cal_soc_window_max < *param_1) {
              *param_3 = 1;
            }
            *param_10 = '\0';
            *param_9 = '\0';
            *param_8 = 0;
          }
        }
        else if (*param_10 == '\0') {
          bStack_4 = 9;
          *param_1 = cal_soc_full_mark;
          iVar2 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
          *param_2 = iVar2;
          *param_3 = 1;
          *param_6 = 1;
        }
        else {
          bStack_4 = 6;
          *param_1 = cal_soc_full_mark;
          iVar2 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
          *param_2 = iVar2;
          *param_3 = 1;
          *param_5 = 1;
          *param_6 = 1;
          *param_10 = '\0';
          *param_9 = '\0';
          *param_8 = 0;
        }
      }
      else {
        bStack_4 = 7;
        *param_1 = cal_soc_empty_mark;
        iVar2 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
        *param_2 = iVar2;
        *param_4 = 1;
        *param_5 = 1;
        *param_7 = 1;
        *param_10 = '\0';
        *param_9 = '\0';
        *param_8 = 0;
      }
    }
    else {
      *param_11 = 4;
      bStack_4 = 7;
      *param_1 = cal_soc_empty_mark;
      iVar2 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
      *param_2 = iVar2;
      *param_4 = 1;
      *param_5 = 1;
      *param_7 = 1;
      *param_10 = '\0';
      *param_9 = '\0';
      *param_8 = 0;
    }
  }
  else if (bVar1 == 9) {
    if (soc_detected_empty_power == 0) {
      if (DAT_008057ed == '\0') {
        if (*param_10 != '\0') {
          bStack_4 = 5;
          if (cal_soc_window_max < *param_1) {
            *param_3 = 1;
          }
          *param_10 = '\0';
          *param_9 = '\0';
          *param_8 = 0;
        }
      }
      else {
        bStack_4 = 7;
        *param_1 = cal_soc_empty_mark;
        iVar2 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
        *param_2 = iVar2;
        *param_4 = 1;
        *param_5 = 1;
        *param_7 = 1;
        *param_10 = '\0';
        *param_9 = '\0';
        *param_8 = 0;
      }
    }
    else {
      *param_11 = 4;
      bStack_4 = 7;
      *param_1 = cal_soc_empty_mark;
      iVar2 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
      *param_2 = iVar2;
      *param_4 = 1;
      *param_5 = 1;
      *param_7 = 1;
      *param_10 = '\0';
      *param_9 = '\0';
      *param_8 = 0;
    }
  }
  return bStack_4;
}

/* ---- soc_state_0_to_2 at 0x2d194, called by: soc_update */
/* [verified]  */

byte soc_state_0_to_2(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,
                     undefined1 *param_6,undefined1 *param_7,char *param_8,short *param_9)

{
  bool bVar1;
  bool bVar2;
  byte bVar3;
  short sVar5;
  int iVar4;
  byte bStack_4;
  
  bVar3 = soc_state;
  bStack_4 = soc_state;
  *param_1 = soc;
  *param_2 = soc_charge;
  *param_3 = soc_above_window_ok_inf;
  *param_4 = soc_below_window_ok_inf;
  *param_5 = 0;
  *param_6 = 0;
  *param_7 = 0;
  *param_8 = DAT_00808ea5;
  *param_9 = usable_soc_width_inf;
  bVar2 = false;
  if (bVar3 == 0) {
    if ((soc_detected_full_power == 0 && soc_detected_full == 0) &&
        soc_detected_full_overvoltage == 0) {
      bVar1 = false;
      if (soc_detected_empty_power == 0) {
        if (soc_detected_empty != 0) {
          *param_8 = '\0';
          bVar1 = true;
        }
      }
      else {
        *param_8 = '\x01';
        bVar1 = true;
      }
      if (bVar1) {
        if (cal_soc_empty_mark <= *param_1) {
          bStack_4 = 2;
          *param_1 = cal_soc_empty_mark;
          iVar4 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
          *param_2 = iVar4;
          *param_4 = 1;
          *param_5 = 1;
        }
        *param_7 = 1;
      }
    }
    else {
      bVar2 = true;
    }
  }
  else if (bVar3 == 1) {
    if (soc_detected_full_power == 0 && soc_detected_full == 0) {
      if (soc_detected_full_overvoltage == 0) {
        if (soc_detected_empty_power == 0) {
          if (soc_detected_empty == 0) {
            if (DAT_008057f4 == '\0' || DAT_00808ea8 != '\0') {
              bStack_4 = 0;
            }
          }
          else {
            bStack_4 = 4;
          }
        }
        else {
          *param_8 = '\x01';
          bStack_4 = 2;
          if (cal_14661 == 0) {
            sVar5 = FUN_00027c98();
            *param_9 = sVar5;
          }
          *param_1 = cal_soc_empty_mark;
          iVar4 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
          *param_2 = iVar4;
          *param_4 = 1;
          *param_5 = 1;
          *param_7 = 1;
        }
      }
      else {
        bVar2 = true;
      }
    }
    else {
      if (*param_1 <= cal_soc_full_mark) {
        bStack_4 = 1;
        *param_1 = cal_soc_full_mark;
        iVar4 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
        *param_2 = iVar4;
        *param_3 = 1;
        *param_5 = 1;
      }
      *param_6 = 1;
    }
  }
  else if (bVar3 == 2) {
    if (soc_detected_full_power == 0 && soc_detected_full == 0) {
      bVar1 = false;
      if (soc_detected_full_overvoltage == 0) {
        if (soc_detected_empty_power == 0) {
          if (soc_detected_empty == 0) {
            if (DAT_008057f4 == '\0' || DAT_00808ea8 != '\0') {
              bStack_4 = 0;
            }
          }
          else {
            *param_8 = '\0';
            bVar1 = true;
          }
        }
        else {
          *param_8 = '\x01';
          bVar1 = true;
        }
      }
      else {
        bVar2 = true;
      }
      if (bVar1) {
        if (cal_soc_empty_mark <= *param_1) {
          bStack_4 = 2;
          *param_1 = cal_soc_empty_mark;
          iVar4 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
          *param_2 = iVar4;
          *param_4 = 1;
          *param_5 = 1;
        }
        *param_7 = 1;
      }
    }
    else if (*param_8 == '\x01') {
      bStack_4 = 1;
      sVar5 = FUN_00027c98();
      *param_9 = sVar5;
      *param_1 = cal_soc_full_mark;
      iVar4 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
      *param_2 = iVar4;
      *param_3 = 1;
      *param_5 = 1;
      *param_6 = 1;
    }
    else {
      bStack_4 = 3;
    }
  }
  if (bVar2) {
    if (*param_1 <= cal_soc_full_mark) {
      bStack_4 = soc_detected_full_overvoltage == 0;
      *param_1 = cal_soc_full_mark;
      iVar4 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
      *param_2 = iVar4;
      *param_3 = 1;
      *param_5 = 1;
    }
    *param_6 = 1;
  }
  return bStack_4;
}

/* ---- soc_state_5_to_7 at 0x2d62c, called by: soc_update */
/* [verified]  */

byte soc_state_5_to_7(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,
                     undefined1 *param_6,undefined1 *param_7,undefined1 *param_8,undefined1 *param_9
                     ,undefined1 *param_10,short *param_11,char *param_12)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  short sVar4;
  int iStack_8;
  byte bStack_4;
  
  bVar2 = soc_state;
  bStack_4 = soc_state;
  *param_1 = soc;
  *param_2 = soc_charge;
  *param_3 = soc_above_window_ok_inf;
  *param_4 = soc_below_window_ok_inf;
  *param_5 = 0;
  *param_6 = 0;
  *param_7 = 0;
  *param_11 = usable_soc_width_inf;
  *param_8 = DAT_00808ea3;
  *param_9 = DAT_00808ea6;
  *param_10 = DAT_00808ea7;
  *param_12 = DAT_00808ea5;
  if (bVar2 == 5) {
    iStack_8 = 0;
    if (soc_detected_full_power == 0) {
      if ((DAT_008057e9 == '\0') || ((*param_12 != '\x03' && (*param_12 != '\x04')))) {
        if ((soc_detected_full == 0) || (*param_12 != '\x02')) {
          if (soc_detected_full_overvoltage == 0) {
            if (soc_detected_empty_power == 0) {
              if ((DAT_008057ed == '\0') || ((*param_12 != '\x02' && (*param_12 != '\x03')))) {
                if ((soc_detected_empty == 0) || (*param_12 != '\x04')) {
                  if (DAT_00808eab != '\0') {
                    *param_12 = '\0';
                    bStack_4 = 0;
                  }
                }
                else {
                  *param_12 = '\x03';
                  bStack_4 = 7;
                  iStack_8 = 2;
                }
              }
              else {
                bStack_4 = 7;
                iStack_8 = 2;
              }
            }
            else if (*param_1 < cal_soc_empty_mark) {
              *param_7 = 1;
            }
            else {
              if (*param_12 == '\x03') {
                *param_12 = '\x04';
                bStack_4 = 7;
              }
              else if (*param_12 == '\x02') {
                *param_12 = '\x01';
                bStack_4 = 2;
              }
              else {
                bStack_4 = 7;
              }
              iStack_8 = 2;
            }
          }
          else {
            iStack_8 = 3;
            bStack_4 = 5;
          }
        }
        else {
          iStack_8 = 1;
        }
      }
      else {
        iStack_8 = 1;
      }
    }
    else {
      iStack_8 = 1;
    }
    if (iStack_8 == 1) {
      if (*param_1 <= cal_soc_full_mark) {
        bStack_4 = 6;
        *param_1 = cal_soc_full_mark;
        iVar3 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
        *param_2 = iVar3;
        *param_3 = 1;
        *param_5 = 1;
      }
      *param_6 = 1;
    }
    else if (iStack_8 == 2) {
      *param_1 = cal_soc_empty_mark;
      iVar3 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
      *param_2 = iVar3;
      *param_4 = 1;
      *param_5 = 1;
      *param_7 = 1;
    }
    else if (iStack_8 == 3) {
      if (*param_1 <= cal_soc_full_mark) {
        *param_1 = cal_soc_full_mark;
        iVar3 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
        *param_2 = iVar3;
        *param_3 = 1;
        *param_5 = 1;
      }
      *param_6 = 1;
    }
  }
  else if (bVar2 == 6) {
    iStack_8 = 0;
    if (soc_detected_full_power == 0) {
      if ((DAT_008057e9 == '\0') || ((*param_12 != '\x03' && (*param_12 != '\x04')))) {
        if ((soc_detected_full == 0) || (*param_12 != '\x02')) {
          if (soc_detected_full_overvoltage == 0) {
            if (soc_detected_empty_power == 0) {
              if (DAT_008057ed == '\0') {
                if ((soc_detected_empty == 0) || (*param_12 != '\x04')) {
                  if (DAT_008057f4 == '\0' || DAT_00808ea8 != '\0') {
                    bStack_4 = 5;
                  }
                  else if (DAT_00808eaa == '\0') {
                    if (DAT_00808eab != '\0') {
                      *param_12 = '\0';
                      bStack_4 = 1;
                    }
                  }
                  else if (*param_12 == '\x02') {
                    *param_12 = '\0';
                    bStack_4 = 1;
                  }
                  else if (*param_12 == '\x03') {
                    *param_12 = '\x02';
                  }
                  else if (*param_12 == '\x04') {
                    *param_12 = '\x01';
                    bStack_4 = 1;
                  }
                }
                else {
                  bStack_4 = 4;
                }
              }
              else if (*param_12 == '\x03') {
                bStack_4 = 7;
                iStack_8 = 2;
              }
              else if (*param_12 == '\x02') {
                bStack_4 = 4;
              }
              else if ((soc_detected_empty == 0) || (*param_12 != '\x04')) {
                if (DAT_008057f4 == '\0' || DAT_00808ea8 != '\0') {
                  bStack_4 = 5;
                }
                else if (DAT_00808eaa == '\0') {
                  if (DAT_00808eab != '\0') {
                    *param_12 = '\0';
                    bStack_4 = 1;
                  }
                }
                else if (*param_12 == '\x02') {
                  *param_12 = '\0';
                  bStack_4 = 1;
                }
                else if (*param_12 == '\x03') {
                  *param_12 = '\x02';
                }
                else if (*param_12 == '\x04') {
                  *param_12 = '\x01';
                  bStack_4 = 1;
                }
              }
              else {
                bStack_4 = 4;
              }
            }
            else {
              if (*param_12 == '\x03') {
                *param_12 = '\x04';
                bStack_4 = 7;
              }
              else if (*param_12 == '\x02') {
                *param_12 = '\x01';
                bStack_4 = 2;
              }
              else {
                bStack_4 = 7;
              }
              iStack_8 = 2;
            }
          }
          else {
            iStack_8 = 1;
            bStack_4 = 5;
          }
        }
        else {
          iStack_8 = 1;
        }
      }
      else {
        iStack_8 = 1;
      }
    }
    else {
      iStack_8 = 1;
    }
    if (iStack_8 == 1) {
      if (*param_1 <= cal_soc_full_mark) {
        *param_1 = cal_soc_full_mark;
        iVar3 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
        *param_2 = iVar3;
        *param_3 = 1;
        *param_5 = 1;
      }
      *param_6 = 1;
    }
    else if (iStack_8 == 2) {
      if (cal_14661 == 0) {
        sVar4 = FUN_00027c98();
        *param_11 = sVar4;
      }
      *param_1 = cal_soc_empty_mark;
      iVar3 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
      *param_2 = iVar3;
      *param_4 = 1;
      *param_5 = 1;
      *param_7 = 1;
    }
  }
  else if (bVar2 == 7) {
    bVar1 = false;
    if (soc_detected_full_power == 0) {
      if (DAT_008057e9 == '\0') {
        bVar1 = true;
      }
      else if (*param_12 == '\x04') {
        sVar4 = FUN_00027c98();
        *param_11 = sVar4;
        bStack_4 = 3;
      }
      else if (*param_12 == '\x03') {
        bStack_4 = 8;
        sVar4 = FUN_00027c98();
        *param_11 = sVar4;
        *param_10 = 0;
        *param_9 = 0;
        *param_8 = 0;
      }
      else {
        bVar1 = true;
      }
    }
    else if (*param_12 == '\x04') {
      sVar4 = FUN_00027c98();
      *param_11 = sVar4;
      bStack_4 = 3;
    }
    else if (*param_12 == '\x02') {
      bStack_4 = 3;
    }
    else if (*param_12 == '\x03') {
      bStack_4 = 8;
      sVar4 = FUN_00027c98();
      *param_11 = sVar4;
      *param_10 = 0;
      *param_9 = 0;
      *param_8 = 0;
    }
    if (bVar1) {
      if ((soc_detected_full == 0) || (*param_12 != '\x02')) {
        if (soc_detected_full_overvoltage == 0) {
          if (soc_detected_empty_power == 0) {
            if ((DAT_008057ed == '\0') || ((*param_12 != '\x02' && (*param_12 != '\x03')))) {
              if ((soc_detected_empty == 0) || (*param_12 != '\x04')) {
                if (DAT_008057f4 == '\0' || DAT_00808ea8 != '\0') {
                  bStack_4 = 5;
                }
                else if (DAT_00808eaa == '\0') {
                  if (DAT_00808eab != '\0') {
                    *param_12 = '\0';
                    bStack_4 = 2;
                  }
                }
                else if (*param_12 == '\x02') {
                  *param_12 = '\0';
                  bStack_4 = 2;
                }
                else if (*param_12 == '\x03') {
                  *param_12 = '\x02';
                }
                else if (*param_12 == '\x04') {
                  *param_12 = '\x01';
                  bStack_4 = 2;
                }
              }
              else {
                *param_12 = '\x03';
                if (cal_soc_empty_mark <= *param_1) {
                  *param_1 = cal_soc_empty_mark;
                  iVar3 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
                  *param_2 = iVar3;
                  *param_4 = 1;
                  *param_5 = 1;
                }
                *param_7 = 1;
              }
            }
            else {
              if (cal_soc_empty_mark <= *param_1) {
                *param_1 = cal_soc_empty_mark;
                iVar3 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
                *param_2 = iVar3;
                *param_4 = 1;
                *param_5 = 1;
              }
              *param_7 = 1;
            }
          }
          else if (*param_1 < cal_soc_empty_mark) {
            *param_7 = 1;
          }
          else {
            if (*param_12 == '\x03') {
              *param_12 = '\x04';
            }
            else if (*param_12 == '\x02') {
              *param_12 = '\x01';
              bStack_4 = 2;
            }
            if (cal_soc_empty_mark <= *param_1) {
              *param_1 = cal_soc_empty_mark;
              iVar3 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
              *param_2 = iVar3;
              *param_4 = 1;
              *param_5 = 1;
            }
            *param_7 = 1;
          }
        }
        else {
          bStack_4 = 5;
          if (*param_1 <= cal_soc_full_mark) {
            *param_1 = cal_soc_full_mark;
            iVar3 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
            *param_2 = iVar3;
            *param_3 = 1;
            *param_5 = 1;
          }
          *param_6 = 1;
        }
      }
      else {
        bStack_4 = 3;
      }
    }
  }
  return bStack_4;
}

/* ---- calc_soc_current_zone at 0x2e170, called by: soc_correction_detect */
/* [verified]  */

void calc_soc_current_zone(void)

{
  if (((DAT_00805798 == '\x01') && (DAT_008057a7 == '\x01')) && (DAT_008057a6 == '\x01')) {
    if (cal_12ce8 < soc_current) {
      if (soc_current < cal_12ce6) {
        if (cal_12ce4 < soc_current) {
          if (soc_current < cal_12ce2) {
            soc_current_zone = 1;
          }
          else {
            soc_current_zone = 2;
          }
        }
        else {
          soc_current_zone = 3;
        }
      }
      else {
        soc_current_zone = 4;
      }
    }
    else {
      soc_current_zone = 5;
    }
  }
  return;
}

/* ---- soc_state_3_and_4 at 0x2e23c, called by: soc_update */
/* [verified]  */

byte soc_state_3_and_4(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5
                      ,undefined1 *param_6,undefined1 *param_7,char *param_8,short *param_9)

{
  byte bVar1;
  short sVar3;
  int iVar2;
  int iStack_8;
  
  bVar1 = soc_state;
  *param_1 = soc;
  *param_2 = soc_charge;
  *param_3 = soc_above_window_ok_inf;
  *param_4 = soc_below_window_ok_inf;
  *param_5 = 0;
  *param_6 = 0;
  *param_7 = 0;
  *param_8 = DAT_00808ea5;
  *param_9 = usable_soc_width_inf;
  iStack_8 = 0;
  if (bVar1 == 3) {
    if (DAT_00808eac == '\0') {
      if (*param_8 == '\0') {
        sVar3 = FUN_00027c98();
        *param_9 = sVar3;
        bVar1 = 1;
      }
      else {
        sVar3 = FUN_00027c98();
        *param_9 = sVar3;
        bVar1 = 6;
      }
      iStack_8 = 1;
    }
    else if (*param_8 == '\0') {
      *param_8 = '\x02';
      bVar1 = 6;
      iStack_8 = 1;
    }
    else if (*param_8 == '\x02') {
      *param_8 = '\x03';
      bVar1 = 7;
    }
    else {
      sVar3 = FUN_00027c98();
      *param_9 = sVar3;
      bVar1 = 6;
      iStack_8 = 1;
    }
  }
  else if (bVar1 == 4) {
    if (DAT_00808eac == '\0') {
      if ((*param_8 == '\0') || (*param_8 == '\x01')) {
        *param_8 = '\0';
        sVar3 = FUN_00027c98();
        *param_9 = sVar3;
        bVar1 = 2;
      }
      else {
        sVar3 = FUN_00027c98();
        *param_9 = sVar3;
        bVar1 = 7;
      }
      iStack_8 = 2;
    }
    else if ((*param_8 == '\0') || (*param_8 == '\x01')) {
      *param_8 = '\x02';
      bVar1 = 6;
    }
    else if (*param_8 == '\x04') {
      *param_8 = '\x03';
      bVar1 = 6;
    }
    else {
      *param_8 = '\x03';
      bVar1 = 7;
      iStack_8 = 2;
    }
  }
  if (iStack_8 == 1) {
    *param_1 = cal_soc_full_mark;
    iVar2 = mul_div((int)cal_soc_full_mark,cal_soc_capacity,10000);
    *param_2 = iVar2;
    *param_3 = 1;
    *param_5 = 1;
    *param_6 = 1;
  }
  else if (iStack_8 == 2) {
    *param_1 = cal_soc_empty_mark;
    iVar2 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
    *param_2 = iVar2;
    *param_4 = 1;
    *param_5 = 1;
    *param_7 = 1;
  }
  return bVar1;
}

/* ---- soc_correction_detect at 0x2e4f4, called by: soc_update */
/* [verified] full or empty from block voltage at the present current and temperature */

bool soc_correction_detect(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3)

{
  bool bStack_c;
  short asStack_8 [2];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  asStack_8[0] = 0;
  calc_soc_current_zone();
  FUN_00028be4();
  FUN_00028ec8();
  FUN_00029184();
  FUN_00029468();
  soc_correction_by_zone();
  FUN_0002a994();
  FUN_0002b054();
  soc_from_voltage();
  soc_low_correction_inf();
  bStack_c = DAT_008057d6 != '\0' || DAT_008057d4 != '\0';
  if (DAT_008057f1 == '\0' && DAT_008057ef == '\0') {
    *param_1 = 0;
  }
  else {
    *param_1 = 1;
  }
  get_temperature_min(asStack_8,acStack_4);
  if ((acStack_4[0] == '\x01') && (cal_12cea < asStack_8[0])) {
    if (DAT_008057d7 == '\0' && DAT_008057d5 == '\0') {
      *param_2 = 0;
    }
    else {
      *param_2 = 1;
    }
    if (DAT_008057f2 == '\0' && DAT_008057f0 == '\0') {
      *param_3 = 0;
    }
    else {
      *param_3 = 1;
    }
  }
  else {
    *param_2 = 0;
    *param_3 = 0;
  }
  return bStack_c;
}

/* ---- soc_detect_full_strong_charge_inf at 0x2e60c, called by: soc_correction_by_zone */
/* [inferred]  */

undefined1 soc_detect_full_strong_charge_inf(undefined1 *param_1)

{
  int iVar1;
  int iStack_8;
  undefined1 uStack_4;
  
  uStack_4 = 0;
  *param_1 = 0;
  if (((DAT_00805798 == '\x01') && (DAT_008057a7 == '\x01')) && (DAT_008057a6 == '\x01')) {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      iVar1 = lookup_2d(&map2d_10578,(int)soc_temp[iStack_8],(int)soc_current);
      *(short *)(&DAT_0080515e + iStack_8 * 2) = (short)iVar1;
      if (soc_block[iStack_8] < *(short *)(&DAT_0080515e + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_008051ae + iStack_8 * 2) = 0;
        (&DAT_008057f5)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_008051ae + iStack_8 * 2) < *(ushort *)(&DAT_0001316c + iStack_8 * 2)
              ) {
        *(short *)(&DAT_008051ae + iStack_8 * 2) = *(short *)(&DAT_008051ae + iStack_8 * 2) + 1;
        (&DAT_008057f5)[iStack_8] = 0;
      }
      else {
        *(undefined2 *)(&DAT_008051ae + iStack_8 * 2) =
             *(undefined2 *)(&DAT_0001316c + iStack_8 * 2);
        (&DAT_008057f5)[iStack_8] = 1;
        uStack_4 = 1;
      }
      iVar1 = lookup_2d(&map2d_10564,(int)soc_temp[iStack_8],(int)soc_current);
      *(short *)(&DAT_00805186 + iStack_8 * 2) = (short)iVar1;
      if (soc_block[iStack_8] < *(short *)(&DAT_00805186 + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_008051d6 + iStack_8 * 2) = 0;
        (&DAT_00805809)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_008051d6 + iStack_8 * 2) < *(ushort *)(&DAT_00013194 + iStack_8 * 2)
              ) {
        *(short *)(&DAT_008051d6 + iStack_8 * 2) = *(short *)(&DAT_008051d6 + iStack_8 * 2) + 1;
        (&DAT_00805809)[iStack_8] = 0;
      }
      else {
        *(undefined2 *)(&DAT_008051d6 + iStack_8 * 2) =
             *(undefined2 *)(&DAT_00013194 + iStack_8 * 2);
        (&DAT_00805809)[iStack_8] = 1;
        *param_1 = 1;
      }
    }
  }
  else {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      *(undefined2 *)(&DAT_008051ae + iStack_8 * 2) = 0;
      (&DAT_008057f5)[iStack_8] = 0;
      *(undefined2 *)(&DAT_008051d6 + iStack_8 * 2) = 0;
      (&DAT_00805809)[iStack_8] = 0;
    }
  }
  return uStack_4;
}

/* ---- soc_detect_empty_strong_discharge_inf at 0x2e8ec, called by: soc_correction_by_zone */
/* [inferred]  */

undefined1 soc_detect_empty_strong_discharge_inf(undefined1 *param_1,undefined1 *param_2)

{
  int iVar1;
  int iStack_8;
  undefined1 uStack_4;
  
  uStack_4 = 0;
  *param_1 = 0;
  *param_2 = 0;
  if (((DAT_00805798 == '\x01') && (DAT_008057a7 == '\x01')) && (DAT_008057a6 == '\x01')) {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      if (full_soc_range_inf == 0) {
        iVar1 = lookup_2d(&map2d_105b4,(int)soc_temp[iStack_8],(int)soc_current);
        *(short *)(&DAT_008051fe + iStack_8 * 2) = (short)iVar1;
      }
      else {
        iVar1 = lookup_2d(&map2d_1058c,(int)soc_temp[iStack_8],(int)soc_current);
        *(short *)(&DAT_008051fe + iStack_8 * 2) = (short)iVar1;
      }
      if (*(short *)(&DAT_008051fe + iStack_8 * 2) < soc_block[iStack_8]) {
        *(undefined2 *)(&DAT_00805276 + iStack_8 * 2) = 0;
        (&DAT_0080581d)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_00805276 + iStack_8 * 2) < cal_1387c) {
        *(short *)(&DAT_00805276 + iStack_8 * 2) = *(short *)(&DAT_00805276 + iStack_8 * 2) + 1;
        (&DAT_0080581d)[iStack_8] = 0;
      }
      else {
        *(ushort *)(&DAT_00805276 + iStack_8 * 2) = cal_1387c;
        (&DAT_0080581d)[iStack_8] = 1;
        uStack_4 = 1;
      }
      if (full_soc_range_inf != 0) {
        iVar1 = lookup_2d(&map2d_105b4,(int)soc_temp[iStack_8],(int)soc_current);
        *(short *)(&DAT_0080524e + iStack_8 * 2) = (short)iVar1;
        if ((*(short *)(&DAT_0080524e + iStack_8 * 2) < soc_block[iStack_8]) ||
           (DAT_0080579d != '\0')) {
          *(undefined2 *)(&DAT_008052c6 + iStack_8 * 2) = 0;
          (&DAT_00805845)[iStack_8] = 0;
        }
        else if (*(ushort *)(&DAT_008052c6 + iStack_8 * 2) < cal_13880) {
          *(short *)(&DAT_008052c6 + iStack_8 * 2) = *(short *)(&DAT_008052c6 + iStack_8 * 2) + 1;
          (&DAT_00805845)[iStack_8] = 0;
        }
        else {
          *(ushort *)(&DAT_008052c6 + iStack_8 * 2) = cal_13880;
          (&DAT_00805845)[iStack_8] = 1;
          *param_2 = 1;
        }
      }
      iVar1 = lookup_2d(&map2d_105a0,(int)soc_temp[iStack_8],(int)soc_current);
      *(short *)(&DAT_00805226 + iStack_8 * 2) = (short)iVar1;
      if ((*(short *)(&DAT_00805226 + iStack_8 * 2) < soc_block[iStack_8]) ||
         (full_soc_range_inf != 0)) {
        *(undefined2 *)(&DAT_0080529e + iStack_8 * 2) = 0;
        (&DAT_00805831)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_0080529e + iStack_8 * 2) < cal_1387e) {
        *(short *)(&DAT_0080529e + iStack_8 * 2) = *(short *)(&DAT_0080529e + iStack_8 * 2) + 1;
        (&DAT_00805831)[iStack_8] = 0;
      }
      else {
        *(ushort *)(&DAT_0080529e + iStack_8 * 2) = cal_1387e;
        (&DAT_00805831)[iStack_8] = 1;
        *param_1 = 1;
      }
    }
  }
  else {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      *(undefined2 *)(&DAT_00805276 + iStack_8 * 2) = 0;
      (&DAT_0080581d)[iStack_8] = 0;
      *(undefined2 *)(&DAT_008052c6 + iStack_8 * 2) = 0;
      (&DAT_00805845)[iStack_8] = 0;
      *(undefined2 *)(&DAT_0080529e + iStack_8 * 2) = 0;
      (&DAT_00805831)[iStack_8] = 0;
    }
  }
  return uStack_4;
}

/* ---- soc_detect_full_light_charge_inf at 0x2ed4c, called by: soc_correction_by_zone */
/* [inferred]  */

undefined1 soc_detect_full_light_charge_inf(undefined1 *param_1)

{
  int iVar1;
  int iStack_8;
  undefined1 uStack_4;
  
  uStack_4 = 0;
  *param_1 = 0;
  if (DAT_008057a1 == '\x01') {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      iVar1 = lookup_2d(&map2d_10578,(int)*(short *)(&DAT_00804b70 + iStack_8 * 2),
                        (int)DAT_00804b6e);
      *(short *)(&DAT_008052ee + iStack_8 * 2) = (short)iVar1;
      if (*(short *)(&DAT_00804b98 + iStack_8 * 2) < *(short *)(&DAT_008052ee + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_0080533e + iStack_8 * 2) = 0;
        (&DAT_00805859)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_0080533e + iStack_8 * 2) < *(ushort *)(&DAT_00013882 + iStack_8 * 2)
              ) {
        *(short *)(&DAT_0080533e + iStack_8 * 2) = *(short *)(&DAT_0080533e + iStack_8 * 2) + 1;
        (&DAT_00805859)[iStack_8] = 0;
      }
      else {
        *(undefined2 *)(&DAT_0080533e + iStack_8 * 2) =
             *(undefined2 *)(&DAT_00013882 + iStack_8 * 2);
        (&DAT_00805859)[iStack_8] = 1;
        uStack_4 = 1;
      }
      iVar1 = lookup_2d(&map2d_10564,(int)*(short *)(&DAT_00804b70 + iStack_8 * 2),
                        (int)DAT_00804b6e);
      *(short *)(&DAT_00805316 + iStack_8 * 2) = (short)iVar1;
      if (*(short *)(&DAT_00804b98 + iStack_8 * 2) < *(short *)(&DAT_00805316 + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_00805366 + iStack_8 * 2) = 0;
        (&DAT_0080586d)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_00805366 + iStack_8 * 2) < *(ushort *)(&DAT_000138aa + iStack_8 * 2)
              ) {
        *(short *)(&DAT_00805366 + iStack_8 * 2) = *(short *)(&DAT_00805366 + iStack_8 * 2) + 1;
        (&DAT_0080586d)[iStack_8] = 0;
      }
      else {
        *(undefined2 *)(&DAT_00805366 + iStack_8 * 2) =
             *(undefined2 *)(&DAT_000138aa + iStack_8 * 2);
        (&DAT_0080586d)[iStack_8] = 1;
        *param_1 = 1;
      }
    }
  }
  else {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      *(undefined2 *)(&DAT_0080533e + iStack_8 * 2) = 0;
      (&DAT_00805859)[iStack_8] = 0;
      *(undefined2 *)(&DAT_00805366 + iStack_8 * 2) = 0;
      (&DAT_0080586d)[iStack_8] = 0;
    }
  }
  return uStack_4;
}

/* ---- soc_detect_empty_light_discharge_inf at 0x2f01c, called by: soc_correction_by_zone */
/* [inferred]  */

undefined1 soc_detect_empty_light_discharge_inf(undefined1 *param_1,undefined1 *param_2)

{
  int iVar1;
  int iStack_8;
  undefined1 uStack_4;
  
  uStack_4 = 0;
  *param_1 = 0;
  *param_2 = 0;
  if (DAT_008057a4 == '\x01') {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      if (full_soc_range_inf == 0) {
        iVar1 = lookup_2d(&map2d_105b4,(int)*(short *)(&DAT_00804cc0 + iStack_8 * 2),
                          (int)DAT_00804cbe);
        *(short *)(&DAT_008053b6 + iStack_8 * 2) = (short)iVar1;
      }
      else {
        iVar1 = lookup_2d(&map2d_1058c,(int)*(short *)(&DAT_00804cc0 + iStack_8 * 2),
                          (int)DAT_00804cbe);
        *(short *)(&DAT_008053b6 + iStack_8 * 2) = (short)iVar1;
      }
      if (*(short *)(&DAT_008053b6 + iStack_8 * 2) < *(short *)(&DAT_00804ce8 + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_0080542e + iStack_8 * 2) = 0;
        (&DAT_00805895)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_0080542e + iStack_8 * 2) < cal_138d4) {
        *(short *)(&DAT_0080542e + iStack_8 * 2) = *(short *)(&DAT_0080542e + iStack_8 * 2) + 1;
        (&DAT_00805895)[iStack_8] = 0;
      }
      else {
        *(ushort *)(&DAT_0080542e + iStack_8 * 2) = cal_138d4;
        (&DAT_00805895)[iStack_8] = 1;
        uStack_4 = 1;
      }
      if (full_soc_range_inf != 0) {
        iVar1 = lookup_2d(&map2d_105b4,(int)*(short *)(&DAT_00804cc0 + iStack_8 * 2),
                          (int)DAT_00804cbe);
        *(short *)(&DAT_0080538e + iStack_8 * 2) = (short)iVar1;
        if ((*(short *)(&DAT_0080538e + iStack_8 * 2) < *(short *)(&DAT_00804ce8 + iStack_8 * 2)) ||
           (DAT_0080579d != '\0')) {
          *(undefined2 *)(&DAT_00805406 + iStack_8 * 2) = 0;
          (&DAT_00805881)[iStack_8] = 0;
        }
        else if (*(ushort *)(&DAT_00805406 + iStack_8 * 2) < cal_138d2) {
          *(short *)(&DAT_00805406 + iStack_8 * 2) = *(short *)(&DAT_00805406 + iStack_8 * 2) + 1;
          (&DAT_00805881)[iStack_8] = 0;
        }
        else {
          *(ushort *)(&DAT_00805406 + iStack_8 * 2) = cal_138d2;
          (&DAT_00805881)[iStack_8] = 1;
          *param_2 = 1;
        }
      }
      iVar1 = lookup_2d(&map2d_105a0,(int)*(short *)(&DAT_00804cc0 + iStack_8 * 2),
                        (int)DAT_00804cbe);
      *(short *)(&DAT_008053de + iStack_8 * 2) = (short)iVar1;
      if ((*(short *)(&DAT_008053de + iStack_8 * 2) < *(short *)(&DAT_00804ce8 + iStack_8 * 2)) ||
         (full_soc_range_inf != 0)) {
        *(undefined2 *)(&DAT_00805456 + iStack_8 * 2) = 0;
        (&DAT_008058a9)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_00805456 + iStack_8 * 2) < cal_138d6) {
        *(short *)(&DAT_00805456 + iStack_8 * 2) = *(short *)(&DAT_00805456 + iStack_8 * 2) + 1;
        (&DAT_008058a9)[iStack_8] = 0;
      }
      else {
        *(ushort *)(&DAT_00805456 + iStack_8 * 2) = cal_138d6;
        (&DAT_008058a9)[iStack_8] = 1;
        *param_1 = 1;
      }
    }
  }
  else {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      *(undefined2 *)(&DAT_0080542e + iStack_8 * 2) = 0;
      (&DAT_00805895)[iStack_8] = 0;
      *(undefined2 *)(&DAT_00805406 + iStack_8 * 2) = 0;
      (&DAT_00805881)[iStack_8] = 0;
      *(undefined2 *)(&DAT_00805456 + iStack_8 * 2) = 0;
      (&DAT_008058a9)[iStack_8] = 0;
    }
  }
  return uStack_4;
}

/* ---- soc_detect_full_rest_inf at 0x2f464, called by: soc_correction_by_zone */
/* [inferred]  */

undefined1 soc_detect_full_rest_inf(undefined1 *param_1)

{
  int iVar1;
  int iStack_8;
  undefined1 uStack_4;
  
  uStack_4 = 0;
  *param_1 = 0;
  if (DAT_008057a2 == '\x01') {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      iVar1 = lookup_2d(&map2d_105dc,(int)*(short *)(&DAT_00804c18 + iStack_8 * 2),
                        (int)DAT_00804c16);
      *(short *)(&DAT_008054a6 + iStack_8 * 2) = (short)iVar1;
      if (*(short *)(&DAT_00804c40 + iStack_8 * 2) < *(short *)(&DAT_008054a6 + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_008054f6 + iStack_8 * 2) = 0;
        (&DAT_008058d1)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_008054f6 + iStack_8 * 2) < *(ushort *)(&DAT_00013d80 + iStack_8 * 2)
              ) {
        *(short *)(&DAT_008054f6 + iStack_8 * 2) = *(short *)(&DAT_008054f6 + iStack_8 * 2) + 1;
        (&DAT_008058d1)[iStack_8] = 0;
      }
      else {
        *(undefined2 *)(&DAT_008054f6 + iStack_8 * 2) =
             *(undefined2 *)(&DAT_00013d80 + iStack_8 * 2);
        (&DAT_008058d1)[iStack_8] = 1;
        uStack_4 = 1;
      }
      iVar1 = lookup_2d(&map2d_105c8,(int)*(short *)(&DAT_00804c18 + iStack_8 * 2),
                        (int)DAT_00804c16);
      *(short *)(&DAT_0080547e + iStack_8 * 2) = (short)iVar1;
      if (*(short *)(&DAT_00804c40 + iStack_8 * 2) < *(short *)(&DAT_0080547e + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_008054ce + iStack_8 * 2) = 0;
        (&DAT_008058bd)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_008054ce + iStack_8 * 2) < *(ushort *)(&DAT_00013d58 + iStack_8 * 2)
              ) {
        *(short *)(&DAT_008054ce + iStack_8 * 2) = *(short *)(&DAT_008054ce + iStack_8 * 2) + 1;
        (&DAT_008058bd)[iStack_8] = 0;
      }
      else {
        *(undefined2 *)(&DAT_008054ce + iStack_8 * 2) =
             *(undefined2 *)(&DAT_00013d58 + iStack_8 * 2);
        (&DAT_008058bd)[iStack_8] = 1;
        *param_1 = 1;
      }
    }
  }
  else {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      *(undefined2 *)(&DAT_008054f6 + iStack_8 * 2) = 0;
      (&DAT_008058d1)[iStack_8] = 0;
      *(undefined2 *)(&DAT_008054ce + iStack_8 * 2) = 0;
      (&DAT_008058bd)[iStack_8] = 0;
    }
  }
  return uStack_4;
}

/* ---- soc_detect_empty_rest_inf at 0x2f720, called by: soc_correction_by_zone */
/* [inferred]  */

undefined1 soc_detect_empty_rest_inf(undefined1 *param_1,undefined1 *param_2)

{
  int iVar1;
  int iStack_8;
  undefined1 uStack_4;
  
  uStack_4 = 0;
  *param_1 = 0;
  *param_2 = 0;
  if (DAT_008057a5 == '\x01') {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      if (full_soc_range_inf == 0) {
        iVar1 = lookup_2d(&map2d_10618,(int)*(short *)(&DAT_00804d68 + iStack_8 * 2),
                          (int)DAT_00804d66);
        *(short *)(&DAT_0080556e + iStack_8 * 2) = (short)iVar1;
      }
      else {
        iVar1 = lookup_2d(&map2d_105f0,(int)*(short *)(&DAT_00804d68 + iStack_8 * 2),
                          (int)DAT_00804d66);
        *(short *)(&DAT_0080556e + iStack_8 * 2) = (short)iVar1;
      }
      if (*(short *)(&DAT_0080556e + iStack_8 * 2) < *(short *)(&DAT_00804d90 + iStack_8 * 2)) {
        *(undefined2 *)(&DAT_008055e6 + iStack_8 * 2) = 0;
        (&DAT_0080590d)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_008055e6 + iStack_8 * 2) < cal_1446c) {
        *(short *)(&DAT_008055e6 + iStack_8 * 2) = *(short *)(&DAT_008055e6 + iStack_8 * 2) + 1;
        (&DAT_0080590d)[iStack_8] = 0;
      }
      else {
        *(ushort *)(&DAT_008055e6 + iStack_8 * 2) = cal_1446c;
        (&DAT_0080590d)[iStack_8] = 1;
        uStack_4 = 1;
      }
      if (full_soc_range_inf != 0) {
        iVar1 = lookup_2d(&map2d_10618,(int)*(short *)(&DAT_00804d68 + iStack_8 * 2),
                          (int)DAT_00804d66);
        *(short *)(&DAT_0080551e + iStack_8 * 2) = (short)iVar1;
        if ((*(short *)(&DAT_0080551e + iStack_8 * 2) < *(short *)(&DAT_00804d90 + iStack_8 * 2)) ||
           (DAT_0080579d != '\0')) {
          *(undefined2 *)(&DAT_00805596 + iStack_8 * 2) = 0;
          (&DAT_008058e5)[iStack_8] = 0;
        }
        else if (*(ushort *)(&DAT_00805596 + iStack_8 * 2) < cal_14468) {
          *(short *)(&DAT_00805596 + iStack_8 * 2) = *(short *)(&DAT_00805596 + iStack_8 * 2) + 1;
          (&DAT_008058e5)[iStack_8] = 0;
        }
        else {
          *(ushort *)(&DAT_00805596 + iStack_8 * 2) = cal_14468;
          (&DAT_008058e5)[iStack_8] = 1;
          *param_2 = 1;
        }
      }
      iVar1 = lookup_2d(&map2d_10604,(int)*(short *)(&DAT_00804d68 + iStack_8 * 2),
                        (int)DAT_00804d66);
      *(short *)(&DAT_00805546 + iStack_8 * 2) = (short)iVar1;
      if ((*(short *)(&DAT_00805546 + iStack_8 * 2) < *(short *)(&DAT_00804d90 + iStack_8 * 2)) ||
         (full_soc_range_inf != 0)) {
        *(undefined2 *)(&DAT_008055be + iStack_8 * 2) = 0;
        (&DAT_008058f9)[iStack_8] = 0;
      }
      else if (*(ushort *)(&DAT_008055be + iStack_8 * 2) < cal_1446a) {
        *(short *)(&DAT_008055be + iStack_8 * 2) = *(short *)(&DAT_008055be + iStack_8 * 2) + 1;
        (&DAT_008058f9)[iStack_8] = 0;
      }
      else {
        *(ushort *)(&DAT_008055be + iStack_8 * 2) = cal_1446a;
        (&DAT_008058f9)[iStack_8] = 1;
        *param_1 = 1;
      }
    }
  }
  else {
    for (iStack_8 = 0; iStack_8 < cal_1464d; iStack_8 = iStack_8 + 1) {
      *(undefined2 *)(&DAT_008055e6 + iStack_8 * 2) = 0;
      (&DAT_0080590d)[iStack_8] = 0;
      *(undefined2 *)(&DAT_00805596 + iStack_8 * 2) = 0;
      (&DAT_008058e5)[iStack_8] = 0;
      *(undefined2 *)(&DAT_008055be + iStack_8 * 2) = 0;
      (&DAT_008058f9)[iStack_8] = 0;
    }
  }
  return uStack_4;
}

/* ---- soc_correction_age_inf at 0x2fb58, called by: soc_update */
/* [inferred]  */

bool soc_correction_age_inf(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3)

{
  int iVar1;
  bool bStack_14;
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  get_temperature_max(asStack_4,acStack_8);
  get_temperature_min(asStack_c,acStack_10);
  bStack_14 = false;
  *param_1 = 0;
  *param_2 = 0;
  *param_3 = 0;
  iVar1 = lookup_1d(&map1d_1062c,(int)DAT_00808de2);
  DAT_00808e24 = (ushort)iVar1;
  if ((soc_state != 0) && (soc_state < 8)) {
    if ((DAT_00808e24 < DAT_00808de8) ||
       ((((acStack_8[0] == '\b' || (acStack_10[0] == '\b')) ||
         ((int)cal_14484 < (int)asStack_4[0] - (int)asStack_c[0])) ||
        ((cal_14488 < asStack_4[0] || (asStack_c[0] < cal_14486)))))) {
      *param_2 = 1;
    }
    else if (soc_state == 3) {
      bStack_14 = soc_since_correction < cal_14482;
    }
    else if (soc_state == 4) {
      bStack_14 = -(int)soc_since_correction < (int)cal_14482;
    }
    else if (soc_state == 6) {
      if ((DAT_00808ead == '\0') && ((int)cal_14480 < -(int)soc_since_correction)) {
        DAT_00808ead = '\x01';
        *param_3 = 1;
      }
      else if ((int)cal_1447e < -(int)soc_since_correction) {
        *param_1 = 1;
      }
    }
    else if (soc_state == 7) {
      if ((DAT_00808ead == '\0') && (cal_14480 < soc_since_correction)) {
        DAT_00808ead = '\x01';
        *param_3 = 1;
      }
      else if (cal_1447e < soc_since_correction) {
        *param_1 = 1;
      }
    }
    else if (((soc_state == 5) && (DAT_00808ead == '\0')) &&
            ((cal_14480 <= soc_since_correction || ((int)soc_since_correction <= -(int)cal_14480))))
    {
      DAT_00808ead = '\x01';
      *param_3 = 1;
    }
  }
  return bStack_14;
}

/* ---- soc_detect_full_overvoltage at 0x2fdc8, called by: soc_inputs_10ms */
/* [verified]  */

int soc_detect_full_overvoltage(void)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  char cVar4;
  char cStack_2c;
  char acStack_20 [4];
  short asStack_1c [2];
  char acStack_18 [4];
  short asStack_14 [2];
  char acStack_10 [4];
  short asStack_c [2];
  char acStack_8 [4];
  short asStack_4 [2];
  
  asStack_4[0] = 0;
  acStack_8[0] = '\0';
  asStack_c[0] = 0;
  acStack_10[0] = '\0';
  asStack_14[0] = 0;
  acStack_18[0] = '\0';
  asStack_1c[0] = 0;
  acStack_20[0] = '\0';
  get_battery_current_filtered(asStack_4,acStack_8);
  get_motor_speed(asStack_c,acStack_10);
  get_vehicle_speed(asStack_14,acStack_18);
  get_soc_current(asStack_1c,acStack_20);
  bVar1 = true;
  if ((acStack_8[0] == '\x01') && (cVar4 = block_overvoltage_active(), cVar4 != '\0')) {
    bVar1 = false;
    DAT_00808454 = cal_1449a;
    if ((asStack_4[0] <= cal_1449c) && (DAT_0080560e != 0xffff)) {
      DAT_0080560e = DAT_0080560e + 1;
    }
    if (DAT_0080560e < cal_1449e) {
      cStack_2c = '\0';
    }
    else {
      cStack_2c = '\x01';
    }
  }
  sVar2 = cal_10a82;
  if (DAT_00805921 != '\0') {
    sVar2 = cal_10a84;
  }
  DAT_00805921 = sVar2 <= asStack_c[0];
  sVar3 = cal_10a8a;
  if (DAT_00805922 != '\0') {
    sVar3 = cal_10a8c;
  }
  DAT_00805922 = sVar3 < asStack_1c[0];
  if (bVar1) {
    if (((acStack_18[0] == '\x01') && (acStack_10[0] == '\x01')) && (acStack_20[0] == '\x01')) {
      if ((cal_10a88 < asStack_14[0]) || (sVar3 < asStack_1c[0] || sVar2 > asStack_c[0])) {
        if (DAT_00808454 == 0) {
          DAT_0080560e = 0;
        }
      }
      else {
        DAT_00808454 = cal_1449a;
      }
    }
    else {
      DAT_0080560e = 0;
    }
    cStack_2c = '\0';
  }
  return (int)cStack_2c;
}

/* ---- get_usable_soc_width_inf at 0x30034, called by: charge_state_check_inf, usable_capacity_check */
/* [inferred]  */

int get_usable_soc_width_inf(undefined1 *param_1)

{
  short sVar1;
  
  sVar1 = usable_soc_width_inf;
  *param_1 = DAT_00805793;
  return (int)sVar1;
}

/* ---- get_soc_current at 0x30054, called by: FUN_00015548, FUN_000302ec, battery_fan_level, charge_state_check_inf, low_voltage_cutoff_flag_inf, soc_detect_full_overvoltage, usable_capacity_check */
/* [verified]  */

void get_soc_current(short *param_1,undefined1 *param_2)

{
  *param_1 = soc_current;
  *param_2 = DAT_00805798;
  return;
}

/* ---- get_charge_efficiency at 0x3006c, called by: FUN_00015548, FUN_000302ec, charge_state_check_inf, low_voltage_cutoff_flag_inf, usable_capacity_check */
/* [verified] 0.01 % */

int get_charge_efficiency(void)

{
  return (int)charge_efficiency;
}

/* ---- get_soc at 0x30084, called by: FUN_000156a8, FUN_00030570, battery_deterioration_voltage_inf, charge_limit_maps, charge_state_check_inf, discharge_limit_maps, high_soc_forced_discharge_check, limit_reason_flags, usable_capacity_check */
/* [verified] 0.01 % */

void get_soc(short *param_1,undefined1 *param_2)

{
  *param_1 = soc;
  *param_2 = DAT_00805923;
  return;
}

/* ---- soc_inputs_10ms at 0x300bc, called by: battery_control_10ms */
/* [verified] filters for the SOC, and hands the SOC to 0x231 and 0x307 */

void soc_inputs_10ms(void)

{
  char acStack_74 [4];
  undefined1 auStack_70 [40];
  char acStack_48 [4];
  undefined1 auStack_44 [40];
  char acStack_1c [4];
  undefined1 auStack_18 [4];
  undefined1 uStack_14;
  short sStack_10;
  undefined1 uStack_c;
  short sStack_8;
  short sStack_4;
  
  soc_filter_current();
  FUN_00029ae4();
  FUN_00029724();
  FUN_000282d0();
  FUN_0002a134();
  FUN_000298dc();
  soc_detected_full_power = soc_detect_from_power_limits(&soc_detected_empty_power);
  soc_detected_full_overvoltage = soc_detect_full_overvoltage();
  full_soc_range_allowed_inf();
  FUN_0002a54c();
  FUN_0002a620();
  sStack_4 = soc;
  set_0x231_soc((int)soc);
  sStack_8 = soc_display;
  set_0x307_soc((int)soc_display);
  DAT_00805924 = 1;
  uStack_c = 1;
  FUN_00056cb4(1);
  sStack_10 = usable_soc_width_out;
  set_0x307_usable_soc_width((int)usable_soc_width_out);
  DAT_00808eae = DAT_00805923 == '\b';
  uStack_14 = DAT_00808eae;
  FUN_00056ccc(DAT_00808eae);
  get_battery_current_filtered(auStack_18,acStack_1c);
  get_block_voltages(auStack_44,acStack_48);
  get_block_temperatures(auStack_70,acStack_74);
  if (((acStack_1c[0] == '\b') || (acStack_74[0] == '\b')) || (acStack_48[0] == '\b')) {
    DAT_00805923 = 8;
  }
  else {
    DAT_00805923 = 1;
  }
  return;
}

/* ---- soc_1s at 0x30208, called by: battery_control_1s */
/* [verified]  */

void soc_1s(void)

{
  soc_update();
  soc_rescale_for_display();
  soc_range_learn_condition_inf();
  return;
}

/* ---- contactor_and_ready_flags_inf at 0x30668, called by: FUN_000308d4 */
/* [inferred]  */

void contactor_and_ready_flags_inf(int param_1,int param_2)

{
  bool bVar1;
  char cVar2;
  char cVar3;
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  cVar2 = FUN_000561bc();
  FUN_00030570();
  FUN_000304a4();
  FUN_0003021c();
  if (param_2 == 0 || param_1 == 0) {
    bVar1 = false;
  }
  else {
    cVar3 = FUN_00021824();
    if (cVar3 == '\0') {
      get_ima_mode(&DAT_0080592e,acStack_4);
      if ((acStack_4[0] == '\b') || (DAT_0080592e != '#')) {
        if ((cVar2 == '\x01') || (DAT_0080592b == '\0')) {
          bVar1 = false;
        }
        else if (((acStack_4[0] == '\b') || (DAT_0080592e != '!')) && (DAT_00805926 == '\0')) {
          bVar1 = false;
        }
        else {
          bVar1 = true;
        }
      }
      else {
        bVar1 = true;
      }
    }
    else {
      bVar1 = false;
    }
  }
  if (bVar1) {
    DAT_0080592d = '\x01';
    if ((cVar2 == '\x01') || ((DAT_0080592a & DAT_00805925 & DAT_00805927) == 0)) {
      DAT_0080592c = false;
    }
    else {
      cVar2 = FUN_00021a2c();
      DAT_0080592c = cVar2 == '\0';
    }
  }
  else {
    DAT_0080592d = '\0';
    DAT_0080592c = false;
  }
  bVar1 = (bool)DAT_0080592c;
  FUN_00056c18((int)DAT_0080592d);
  FUN_00056c24(bVar1);
  FUN_00056c0c(param_2);
  return;
}

/* ---- battery_control_1ms at 0x30ab8, called by: FUN_00055e70 */
/* [verified] battery current filter */

void battery_control_1ms(void)

{
  FUN_000209bc();
  return;
}

/* ---- battery_control_10ms at 0x30ac4, called by: FUN_00055ddc */
/* [verified] order: pack values, state, SOC inputs, limits, final limits for CAN */

void battery_control_10ms(void)

{
  pack_measurements_10ms();
  FUN_0001f588();
  dcdc_10ms_inf();
  FUN_000278b4();
  battery_state_10ms();
  FUN_000276f0((int)DAT_00805936);
  FUN_00027c94();
  soc_inputs_10ms();
  power_limits_10ms();
  FUN_0001586c();
  contactor_state_machine_10ms_inf((int)DAT_00805933);
  FUN_000308d4((int)DAT_00805938,(int)DAT_00805937);
  dcdc_monitor_10ms_inf((int)DAT_00805934);
  FUN_0001dc78((int)DAT_00805935);
  final_limits_10ms((int)limits_to_zero);
  FUN_0001dc44();
  battery_history_10ms();
  return;
}

/* ---- battery_control_100ms at 0x30b48, called by: FUN_00055d1c */
/* [verified] fan and slow diagnostics */

void battery_control_100ms(void)

{
  FUN_00027c90();
  battery_fan_100ms();
  FUN_0001dc34();
  return;
}

/* ---- battery_control_1s at 0x30b5c, called by: FUN_00055e94 */
/* [verified] SOC update */

void battery_control_1s(void)

{
  FUN_0001dc5c();
  soc_1s();
  FUN_00023108();
  return;
}

/* ---- battery_state_machine at 0x30b70, called by: battery_state_10ms */
/* [verified] sent in 0x179 B5. 3 = running (the only state in the drive log), 4 = switching off
   (power limits go to zero), 6 = fault or stop request, 0 = off. 1, 2 and 5 are start-up and
   shut-down steps (inferred) */

void battery_state_machine(void)

{
  byte bStack_4;
  
  if (battery_state == 6) {
    DAT_00805937 = 1;
    DAT_00805938 = 0;
    DAT_00805936 = 1;
    DAT_00805933 = 0;
    DAT_00805934 = 1;
    DAT_00805935 = 0;
    limits_to_zero = 0;
    DAT_0080593a = 0;
    bStack_4 = FUN_00031044();
  }
  else if (battery_state == 5) {
    DAT_00805937 = 0;
    DAT_00805938 = 0;
    DAT_00805936 = 1;
    DAT_00805933 = 0;
    DAT_00805934 = 0;
    DAT_00805935 = 0;
    limits_to_zero = 0;
    DAT_0080593a = 0;
    bStack_4 = FUN_00030f78();
  }
  else if (battery_state == 4) {
    DAT_00805937 = 1;
    DAT_00805938 = 1;
    DAT_00805936 = 1;
    DAT_00805933 = 1;
    DAT_00805934 = 0;
    DAT_00805935 = 1;
    limits_to_zero = 1;
    DAT_0080593a = 0;
    bStack_4 = FUN_00030eb8();
  }
  else if (battery_state == 3) {
    DAT_00805937 = 1;
    DAT_00805938 = 1;
    DAT_00805936 = 1;
    DAT_00805933 = 1;
    DAT_00805934 = 1;
    DAT_00805935 = 1;
    limits_to_zero = 0;
    DAT_0080593a = 1;
    bStack_4 = FUN_00030e68();
  }
  else if (battery_state == 2) {
    DAT_00805937 = 0;
    DAT_00805938 = 0;
    DAT_00805936 = 1;
    DAT_00805933 = 1;
    DAT_00805934 = 0;
    DAT_00805935 = 0;
    limits_to_zero = 0;
    DAT_0080593a = 0;
    bStack_4 = FUN_00030fcc();
  }
  else if (battery_state == 1) {
    DAT_00805937 = 0;
    DAT_00805938 = 0;
    DAT_00805936 = 0;
    DAT_00805933 = 0;
    DAT_00805934 = 0;
    DAT_00805935 = 0;
    limits_to_zero = 0;
    DAT_0080593a = 0;
    bStack_4 = FUN_0003106c();
  }
  else {
    DAT_00805937 = 0;
    DAT_00805938 = 0;
    DAT_00805936 = 0;
    DAT_00805933 = 0;
    DAT_00805934 = 0;
    DAT_00805935 = 0;
    limits_to_zero = 0;
    DAT_0080593a = 0;
    bStack_4 = FUN_0003101c();
  }
  if (battery_state != bStack_4) {
    FUN_00030e1c(battery_state,bStack_4);
    battery_state = bStack_4;
  }
  set_battery_state(bStack_4);
  return;
}

/* ---- battery_state_10ms at 0x30e54, called by: battery_control_10ms */
/* [verified]  */

void battery_state_10ms(void)

{
  FUN_000308f0();
  battery_state_inputs();
  battery_state_machine();
  return;
}

/* ---- battery_state_inputs at 0x310bc, called by: battery_state_10ms */
/* [verified]  */

void battery_state_inputs(void)

{
  char cVar1;
  char acStack_c [4];
  undefined2 auStack_8 [2];
  char acStack_4 [4];
  
  acStack_4[0] = '\0';
  auStack_8[0] = 0;
  acStack_c[0] = '\0';
  cVar1 = FUN_000561bc();
  if (cVar1 == '\x02') {
    state_fault_request = 1;
  }
  else {
    get_0x115_b6(&DAT_00805946,acStack_4);
    if ((acStack_4[0] == '\x01') && (DAT_00805946 == -0x80)) {
      state_fault_request = 1;
    }
    else {
      state_fault_request = 0;
    }
  }
  state_ignition_on_inf = FUN_000525dc();
  get_battery_current(auStack_8,acStack_c);
  if ((acStack_c[0] == '\0') || (acStack_c[0] == '\x02')) {
    DAT_00805942 = 0;
  }
  else {
    DAT_00805942 = 1;
  }
  DAT_00805941 = FUN_0002177c();
  DAT_00805944 = FUN_00056230();
  DAT_00805940 = (DAT_00805941 & DAT_00805942 & DAT_00805944 == '\0') != 0;
  DAT_00805943 = FUN_000218b8();
  DAT_00805945 = FUN_000168c0();
  state_battery_ready_inf = (DAT_00805945 & DAT_00805943) != 0;
  return;
}

/* ---- uds_read_did at 0x32200, called by: FUN_00037140 */
/* [verified] picks the reply for service 0x22 */

void uds_read_did(int param_1)

{
  if (param_1 == 0x2053) {
    FUN_00034330();
  }
  else if (param_1 < 0x2053) {
    if (param_1 == 0x2013) {
      did_2013();
    }
    else if (param_1 < 0x2013) {
      if (param_1 == 0x2001) {
        did_2001();
      }
      else if (param_1 < 0x2001) {
        if (param_1 == 0x1181) {
          FUN_00032464();
        }
        else if (param_1 == 0x2000) {
          did_2000();
        }
      }
      else if (param_1 == 0x2011) {
        did_2011();
      }
      else if (param_1 < 0x2011) {
        if (param_1 == 0x2010) {
          did_2010();
        }
      }
      else if (param_1 == 0x2012) {
        did_2012();
      }
    }
    else if (param_1 == 0x2041) {
      FUN_000336d8();
    }
    else if (param_1 < 0x2041) {
      if (param_1 == 0x2020) {
        did_2020();
      }
      else if (param_1 == 0x2040) {
        FUN_00033630();
      }
    }
    else if (param_1 == 0x2051) {
      FUN_00033ebc();
    }
    else if (param_1 < 0x2051) {
      if (param_1 == 0x2050) {
        FUN_00033994();
      }
    }
    else if (param_1 == 0x2052) {
      FUN_0003406c();
    }
  }
  else if (param_1 == 0xe602) {
    FUN_00032084();
  }
  else if (param_1 < 0xe602) {
    if (param_1 == 0xe480) {
      FUN_00034ba8();
    }
    else if (param_1 < 0xe480) {
      if (param_1 == 0x2060) {
        FUN_000346ec();
      }
      else if (param_1 == 0x207f) {
        FUN_00034b00();
      }
    }
    else if (param_1 == 0xe600) {
      FUN_00032160();
    }
    else if (param_1 < 0xe600) {
      if (param_1 == 0xe48a) {
        FUN_00034e5c();
      }
    }
    else if ((param_1 == 0xe601) && (DAT_00807a21 != '\0')) {
      FUN_0003569c();
    }
  }
  else if (param_1 == 0xf110) {
    if (cal_146bc != 0) {
      FUN_000354ac();
    }
  }
  else if (param_1 < 0xf110) {
    if (param_1 == 0xe80f) {
      FUN_00035428();
    }
    else if (param_1 == 0xf100) {
      FUN_00035730();
    }
  }
  else if (param_1 == 0xf181) {
    FUN_000357f4();
  }
  else if (param_1 < 0xf181) {
    if ((param_1 == 0xf112) && (cal_146bc != 0)) {
      FUN_000355a4();
    }
  }
  else if (param_1 == 0xf806) {
    FUN_000358e0();
  }
  return;
}

/* ---- did_2000 at 0x32558, called by: uds_read_did */
/* [verified]  */

void did_2000(void)

{
  int iVar1;
  int iStack_8;
  int iStack_4;
  
  iStack_4 = (int)DAT_00805610;
  if (0xfd9 < iStack_4) {
    iStack_4 = 0xfd9;
  }
  uds_reply_inf[iStack_4] = 0x20;
  uds_reply_inf[iStack_4 + 1] = 0;
  uds_reply_inf[iStack_4 + 2] = cal_146c2;
  uds_reply_inf[iStack_4 + 3] = cal_146c3;
  uds_reply_inf[iStack_4 + 4] = cal_146c4;
  uds_reply_inf[iStack_4 + 5] = cal_146c5;
  uds_reply_inf[iStack_4 + 6] = cal_146bd;
  uds_reply_inf[iStack_4 + 7] = cal_146be;
  uds_reply_inf[iStack_4 + 8] = cal_146bf;
  uds_reply_inf[iStack_4 + 9] = cal_146c0;
  uds_reply_inf[iStack_4 + 10] = cal_146c1;
  for (iStack_8 = 0xb; iStack_8 < 0x26; iStack_8 = iStack_8 + 1) {
    uds_reply_inf[iStack_8 + iStack_4] = 0;
  }
  iVar1 = sat_0_32767(DAT_00805610 + 0x26);
  DAT_00805610 = (short)iVar1;
  return;
}

/* ---- did_2001 at 0x326cc, called by: uds_read_did */
/* [verified]  */

void did_2001(void)

{
  uint uVar1;
  int iVar2;
  int iStack_c;
  short sStack_4;
  
  sStack_4 = DAT_00805610;
  if (0xfd9 < DAT_00805610) {
    sStack_4 = 0xfd9;
  }
  uds_reply_inf[sStack_4] = 0x20;
  uds_reply_inf[sStack_4 + 1] = 1;
  uds_reply_inf[sStack_4 + 2] = cal_146c6;
  uds_reply_inf[sStack_4 + 3] = cal_146c7;
  uds_reply_inf[sStack_4 + 4] = cal_146c8;
  uds_reply_inf[sStack_4 + 5] = cal_146c9;
  uVar1 = sat_u16((int)rx111_rpm << 2);
  uVar1 = split_u16(uVar1 & 0xffff,uds_reply_inf + sStack_4 + 7);
  uds_reply_inf[sStack_4 + 6] = (byte)uVar1;
  uVar1 = sat_u8((int)DAT_00807b20);
  uds_reply_inf[sStack_4 + 8] = (byte)uVar1;
  uVar1 = sat_u16(supply_12v_inf * 10);
  uVar1 = split_u16(uVar1 & 0xffff,uds_reply_inf + sStack_4 + 10);
  uds_reply_inf[sStack_4 + 9] = (byte)uVar1;
  uVar1 = sat_u16(DAT_00807b30 * 10);
  uVar1 = split_u16(uVar1 & 0xffff,uds_reply_inf + sStack_4 + 0xc);
  uds_reply_inf[sStack_4 + 0xb] = (byte)uVar1;
  uds_reply_inf[sStack_4 + 0xd] = DAT_00807fa4;
  uds_reply_inf[sStack_4 + 0xe] = DAT_00807fa6;
  uds_reply_inf[sStack_4 + 0xf] = DAT_00807fa5;
  uVar1 = split_u16((uint)DAT_00808f20,uds_reply_inf + sStack_4 + 0x11);
  uds_reply_inf[sStack_4 + 0x10] = (byte)uVar1;
  uVar1 = split_u16((uint)DAT_00808e2a,uds_reply_inf + sStack_4 + 0x13);
  uds_reply_inf[sStack_4 + 0x12] = (byte)uVar1;
  for (iStack_c = 0x14; iStack_c < 0x26; iStack_c = iStack_c + 1) {
    uds_reply_inf[iStack_c + sStack_4] = 0;
  }
  iVar2 = sat_0_32767(DAT_00805610 + 0x26);
  DAT_00805610 = (short)iVar2;
  return;
}

/* ---- did_2010 at 0x32934, called by: uds_read_did */
/* [verified] battery current, pack volts, sensors */

void did_2010(void)

{
  int iVar1;
  short sVar3;
  uint uVar2;
  byte bVar4;
  int iStack_c;
  
  iVar1 = min((int)DAT_00805610,0xfd9);
  sVar3 = (short)iVar1;
  uds_reply_inf[sVar3] = 0x20;
  uds_reply_inf[sVar3 + 1] = 0x10;
  uds_reply_inf[sVar3 + 2] = cal_146cb;
  uds_reply_inf[sVar3 + 3] = cal_146cc;
  uds_reply_inf[sVar3 + 4] = cal_146cd;
  uds_reply_inf[sVar3 + 5] = cal_146ce;
  uVar2 = split_u16((uint)(ushort)adc_battery_current,uds_reply_inf + sVar3 + 7);
  uds_reply_inf[sVar3 + 6] = (byte)uVar2;
  uVar2 = split_u16((uint)(ushort)pack_v,uds_reply_inf + sVar3 + 9);
  uds_reply_inf[sVar3 + 8] = (byte)uVar2;
  uVar2 = sat_u16((int)DAT_008079e8 << 2);
  uVar2 = split_u16(uVar2 & 0xffff,uds_reply_inf + sVar3 + 0xb);
  uds_reply_inf[sVar3 + 10] = (byte)uVar2;
  uVar2 = sat_u8((int)((uint)DAT_00807b7a * 0x32) >> 10);
  uds_reply_inf[sVar3 + 0xc] = (byte)uVar2;
  uVar2 = split_u16((uint)DAT_00807a3c,uds_reply_inf + sVar3 + 0xe);
  uds_reply_inf[sVar3 + 0xd] = (byte)uVar2;
  uVar2 = split_u16((uint)DAT_00807b34,uds_reply_inf + sVar3 + 0x10);
  uds_reply_inf[sVar3 + 0xf] = (byte)uVar2;
  uVar2 = split_u16((uint)DAT_00804628,uds_reply_inf + sVar3 + 0x12);
  uds_reply_inf[sVar3 + 0x11] = (byte)uVar2;
  uVar2 = sat_u8((int)((uint)DAT_008079a4 * 0x32) >> 10);
  uds_reply_inf[sVar3 + 0x13] = (byte)uVar2;
  uVar2 = sat_u8((int)((uint)DAT_008079a8 * 0x32) >> 10);
  uds_reply_inf[sVar3 + 0x14] = (byte)uVar2;
  uVar2 = sat_u8((int)((uint)DAT_008079ac * 0x32) >> 10);
  uds_reply_inf[sVar3 + 0x15] = (byte)uVar2;
  uVar2 = split_u16((uint)DAT_00807b74,uds_reply_inf + sVar3 + 0x17);
  uds_reply_inf[sVar3 + 0x16] = (byte)uVar2;
  uVar2 = split_u16((uint)DAT_00807b76,uds_reply_inf + sVar3 + 0x19);
  uds_reply_inf[sVar3 + 0x18] = (byte)uVar2;
  uVar2 = split_u16((uint)DAT_00807b78,uds_reply_inf + sVar3 + 0x1b);
  uds_reply_inf[sVar3 + 0x1a] = (byte)uVar2;
  uds_reply_inf[sVar3 + 0x1c] = cal_146ca;
  bVar4 = pack_bits8(0,0,0,0,(int)DAT_00807e23,(int)DAT_00807c6c,0,(int)DAT_00807fa8);
  uds_reply_inf[sVar3 + 0x1d] = bVar4;
  for (iStack_c = 0x1e; iStack_c < 0x26; iStack_c = iStack_c + 1) {
    uds_reply_inf[iStack_c + sVar3] = 0;
  }
  iVar1 = sat_0_32767(DAT_00805610 + 0x26);
  DAT_00805610 = (short)iVar1;
  return;
}

/* ---- did_2011 at 0x32ccc, called by: uds_read_did */
/* [verified] 11 block voltages 0.1 V */

void did_2011(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iStack_8;
  
  sVar1 = DAT_00805610;
  uds_reply_inf[DAT_00805610] = 0x20;
  uds_reply_inf[sVar1 + 1] = 0x11;
  uds_reply_inf[sVar1 + 2] = cal_146cf;
  uds_reply_inf[sVar1 + 3] = cal_146d0;
  uds_reply_inf[sVar1 + 4] = cal_146d1;
  uds_reply_inf[sVar1 + 5] = cal_146d2;
  uVar2 = sat_u8((int)block_v[0] / 10);
  uds_reply_inf[sVar1 + 6] = (byte)uVar2;
  uVar2 = sat_u8((int)block_v[1] / 10);
  uds_reply_inf[sVar1 + 7] = (byte)uVar2;
  uVar2 = sat_u8((int)block_v[2] / 10);
  uds_reply_inf[sVar1 + 8] = (byte)uVar2;
  uVar2 = sat_u8((int)block_v[3] / 10);
  uds_reply_inf[sVar1 + 9] = (byte)uVar2;
  uVar2 = sat_u8((int)block_v[4] / 10);
  uds_reply_inf[sVar1 + 10] = (byte)uVar2;
  uVar2 = sat_u8((int)block_v[5] / 10);
  uds_reply_inf[sVar1 + 0xb] = (byte)uVar2;
  uVar2 = sat_u8((int)block_v[6] / 10);
  uds_reply_inf[sVar1 + 0xc] = (byte)uVar2;
  uVar2 = sat_u8((int)DAT_008046e8 / 10);
  uds_reply_inf[sVar1 + 0xd] = (byte)uVar2;
  uVar2 = sat_u8((int)DAT_008046ea / 10);
  uds_reply_inf[sVar1 + 0xe] = (byte)uVar2;
  uVar2 = sat_u8((int)DAT_008046ec / 10);
  uds_reply_inf[sVar1 + 0xf] = (byte)uVar2;
  uVar2 = sat_u8((int)DAT_008046ee / 10);
  uds_reply_inf[sVar1 + 0x10] = (byte)uVar2;
  for (iStack_8 = 0x11; iStack_8 < 0x26; iStack_8 = iStack_8 + 1) {
    uds_reply_inf[iStack_8 + sVar1] = 0;
  }
  iVar3 = sat_0_32767(DAT_00805610 + 0x26);
  DAT_00805610 = (short)iVar3;
  return;
}

/* ---- did_2012 at 0x32f14, called by: uds_read_did */
/* [verified] SOC and power limits */

void did_2012(void)

{
  uint uVar1;
  int iVar2;
  int iStack_8;
  int iStack_4;
  
  iStack_4 = (int)DAT_00805610;
  if (0xfd9 < iStack_4) {
    iStack_4 = 0xfd9;
  }
  uds_reply_inf[iStack_4] = 0x20;
  uds_reply_inf[iStack_4 + 1] = 0x12;
  uds_reply_inf[iStack_4 + 2] = cal_146d3;
  uds_reply_inf[iStack_4 + 3] = cal_146d4;
  uds_reply_inf[iStack_4 + 4] = cal_146d5;
  uds_reply_inf[iStack_4 + 5] = cal_146d6;
  uVar1 = sat_u8((int)usable_soc_width_inf / 100);
  uds_reply_inf[iStack_4 + 6] = (byte)uVar1;
  uVar1 = sat_u8((int)tx231_soc / 100);
  uds_reply_inf[iStack_4 + 7] = (byte)uVar1;
  uVar1 = split_u16((uint)DAT_0080451a,uds_reply_inf + iStack_4 + 9);
  uds_reply_inf[iStack_4 + 8] = (byte)uVar1;
  uVar1 = split_u16((uint)(ushort)dis_limit_out,uds_reply_inf + iStack_4 + 0xb);
  uds_reply_inf[iStack_4 + 10] = (byte)uVar1;
  uVar1 = split_u16((uint)(ushort)chg_limit_out,uds_reply_inf + iStack_4 + 0xd);
  uds_reply_inf[iStack_4 + 0xc] = (byte)uVar1;
  uVar1 = split_u16((uint)(ushort)dis_target_out,uds_reply_inf + iStack_4 + 0xf);
  uds_reply_inf[iStack_4 + 0xe] = (byte)uVar1;
  uVar1 = split_u16((uint)(ushort)chg_target_out,uds_reply_inf + iStack_4 + 0x11);
  uds_reply_inf[iStack_4 + 0x10] = (byte)uVar1;
  for (iStack_8 = 0x12; iStack_8 < 0x26; iStack_8 = iStack_8 + 1) {
    uds_reply_inf[iStack_8 + iStack_4] = 0;
  }
  iVar2 = sat_0_32767(DAT_00805610 + 0x26);
  DAT_00805610 = (short)iVar2;
  return;
}

/* ---- did_2013 at 0x3312c, called by: uds_read_did */
/* [verified] motor ECU values, SOC state, DC-DC power */

void did_2013(void)

{
  int iVar1;
  short sVar3;
  uint uVar2;
  byte bVar4;
  int iStack_8;
  
  iVar1 = min((int)DAT_00805610,0xfd9);
  sVar3 = (short)iVar1;
  uds_reply_inf[sVar3] = 0x20;
  uds_reply_inf[sVar3 + 1] = 0x13;
  uds_reply_inf[sVar3 + 2] = cal_146d8;
  uds_reply_inf[sVar3 + 3] = cal_146d9;
  uds_reply_inf[sVar3 + 4] = cal_146da;
  uds_reply_inf[sVar3 + 5] = cal_146db;
  uVar2 = split_u16((uint)(ushort)rx111_dc_volts,uds_reply_inf + sVar3 + 7);
  uds_reply_inf[sVar3 + 6] = (byte)uVar2;
  uVar2 = split_u16((uint)(ushort)rx19c_dc_current,uds_reply_inf + sVar3 + 9);
  uds_reply_inf[sVar3 + 8] = (byte)uVar2;
  uVar2 = split_u16((uint)(ushort)rx115_torque_request,uds_reply_inf + sVar3 + 0xb);
  uds_reply_inf[sVar3 + 10] = (byte)uVar2;
  uVar2 = split_u16((uint)DAT_00807b1a,uds_reply_inf + sVar3 + 0xd);
  uds_reply_inf[sVar3 + 0xc] = (byte)uVar2;
  uVar2 = split_u16((uint)tx169_power,uds_reply_inf + sVar3 + 0xf);
  uds_reply_inf[sVar3 + 0xe] = (byte)uVar2;
  uds_reply_inf[sVar3 + 0x10] = soc_state;
  iVar1 = sat_s8((int)soc_since_correction / 100);
  uds_reply_inf[sVar3 + 0x11] = (byte)iVar1;
  uVar2 = sat_u8((int)DAT_00804556 / 10);
  uds_reply_inf[sVar3 + 0x12] = (byte)uVar2;
  iVar1 = sat_s8((int)dcdc_power / 100);
  uds_reply_inf[sVar3 + 0x13] = (byte)iVar1;
  uds_reply_inf[sVar3 + 0x14] = cal_146d7;
  bVar4 = pack_bits8(0,0,0,0,0,(int)DAT_00807f91,(int)soc_detected_full,(int)soc_detected_empty);
  uds_reply_inf[sVar3 + 0x15] = bVar4;
  for (iStack_8 = 0x16; iStack_8 < 0x26; iStack_8 = iStack_8 + 1) {
    uds_reply_inf[iStack_8 + sVar3] = 0;
  }
  iVar1 = sat_0_32767(DAT_00805610 + 0x26);
  DAT_00805610 = (short)iVar1;
  return;
}

/* ---- did_2020 at 0x333c4, called by: uds_read_did */
/* [verified] flags */

void did_2020(void)

{
  short sVar1;
  byte bVar2;
  int iStack_8;
  short sStack_4;
  
  sStack_4 = DAT_00805610;
  if (0xfd9 < DAT_00805610) {
    sStack_4 = 0xfd9;
  }
  uds_reply_inf[sStack_4] = 0x20;
  uds_reply_inf[sStack_4 + 1] = 0x20;
  sVar1 = sStack_4 + 2;
  uds_reply_inf[sVar1] = cal_146e0;
  uds_reply_inf[sVar1 + 1] = cal_146e1;
  uds_reply_inf[sVar1 + 2] = cal_146e2;
  uds_reply_inf[sVar1 + 3] = cal_146e3;
  uds_reply_inf[sVar1 + 4] = cal_146dc;
  bVar2 = pack_bits8(0,0,0,(int)DAT_0080577d,(int)DAT_0080577f,(int)DAT_0080577e,(int)DAT_0080577c,
                     (int)DAT_0080577b);
  uds_reply_inf[sVar1 + 5] = bVar2;
  uds_reply_inf[sVar1 + 6] = cal_146dd;
  bVar2 = pack_bits8(0,0,0,0,0,(int)DAT_00807dff,(int)DAT_00807e01,(int)DAT_00807df1);
  uds_reply_inf[sVar1 + 7] = bVar2;
  uds_reply_inf[sVar1 + 8] = cal_146de;
  bVar2 = pack_bits8(0,0,(int)full_soc_range_inf,(int)DAT_00808e9a,(int)DAT_00805654,
                     (int)DAT_00807dec,(int)DAT_00808e98,0);
  uds_reply_inf[sVar1 + 9] = bVar2;
  uds_reply_inf[sVar1 + 10] = cal_146df;
  bVar2 = pack_bits8(0,0,0,(int)DAT_00805651,(int)DAT_00807c6b,(int)DAT_00807e1e,(int)DAT_008079fd,
                     (int)DAT_00807ff1);
  uds_reply_inf[sVar1 + 0xb] = bVar2;
  for (iStack_8 = 0xc; iStack_8 < 0x24; iStack_8 = iStack_8 + 1) {
    uds_reply_inf[iStack_8 + sVar1] = 0;
  }
  DAT_00805610 = sStack_4 + 0x26;
  return;
}

/* ---- uds_negative_response at 0x36718, called by: FUN_000359a0, FUN_000359d8, FUN_00035b24, FUN_00035b78, FUN_000369dc, FUN_00036c24, FUN_00036cb0, FUN_00037140, FUN_00037284, FUN_00037370, FUN_00037898, FUN_00037958 and 25 more */
/* [verified]  */

void uds_negative_response(byte param_1,undefined1 param_2)

{
  uds_reply_inf[0] = 0x7f;
  uds_reply_inf[1] = uds_service;
  uds_reply_inf[2] = param_1;
  DAT_00805610 = 3;
  DAT_00806958 = param_2;
  return;
}

/* ---- uds_dispatch at 0x36814, called by: FUN_000366c0 */
/* [verified]  */

void uds_dispatch(void)

{
  if (uds_service == 0x2f) {
    FUN_000379a4();
    return;
  }
  if (uds_service < 0x2f) {
    if (uds_service == 0x22) {
      FUN_00037140();
      return;
    }
    if (uds_service < 0x22) {
      if (uds_service == 0x11) {
        FUN_00036c24();
        return;
      }
      if (uds_service < 0x11) {
        if (uds_service == 0x10) {
          FUN_000369dc();
          return;
        }
      }
      else if (uds_service == 0x19) {
        FUN_00036cb0();
        return;
      }
    }
    else {
      if (uds_service == 0x27) {
        FUN_0005749c();
        return;
      }
      if (uds_service < 0x27) {
        if (uds_service == 0x23) {
          FUN_00037370();
          return;
        }
      }
      else {
        if (uds_service == 0x28) {
          FUN_00037898();
          return;
        }
        if (uds_service == 0x2e) {
          FUN_00037958();
          return;
        }
      }
    }
  }
  else {
    if (uds_service == 0x3e) {
      FUN_00037b00();
      return;
    }
    if (uds_service < 0x3e) {
      if (uds_service == 0x34) {
LAB_00036890:
        uds_negative_response(0x7f,3);
        return;
      }
      if (uds_service < 0x34) {
        if (uds_service == 0x31) {
          uds_negative_response(0x31,2);
          return;
        }
      }
      else if ((uds_service == 0x36) || (uds_service == 0x37)) goto LAB_00036890;
    }
    else {
      if (uds_service == 0xa4) {
        FUN_00037c24();
        return;
      }
      if (uds_service < 0xa4) {
        if (uds_service == 0x85) {
          FUN_00037b78();
          return;
        }
      }
      else {
        if (uds_service == 0xac) {
          uds_negative_response(0x11,2);
          return;
        }
        if (uds_service == 0xb9) {
          FUN_000382cc();
          return;
        }
      }
    }
  }
  uds_negative_response(0x11,3);
  return;
}

/* ---- task_100ms at 0x3d184, called by: background_dispatch */
/* [verified] 100 ms */

void task_100ms(void)

{
  FUN_0004b474();
  FUN_0004e97c();
  FUN_0004e990();
  FUN_00055d08();
  return;
}

/* ---- can_10ms_isr at 0x3d19c, called by: nothing found */
/* [verified] 10 ms: CAN receive decode, then transmit */

void can_10ms_isr(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = set_interrupt_mask(0);
  bVar1 = TOPIR2;
  TOPIR2 = bVar1 | 0x31;
  uVar2 = set_interrupt_mask(uVar2);
  FUN_0004b258(uVar2);
  DAT_00807a1c = FUN_00042c2c();
  DAT_00807a01 = FUN_0003ad10();
  can_rx_tx_10ms();
  FUN_00042c54();
  FUN_0003ae88();
  return;
}

/* ---- control_10ms at 0x3d204, called by: background_dispatch */
/* [verified] 10 ms: sensors, state machine, SOC filters, power limits */

void control_10ms(void)

{
  FUN_0004b420();
  FUN_0004a534();
  FUN_00047258();
  FUN_0003b878();
  FUN_0004e954();
  FUN_0004e968();
  FUN_00046dc8();
  FUN_0003b88c();
  control_10ms_jobs();
  FUN_00042e70();
  return;
}

/* ---- tick_1ms_isr at 0x3d284, called by: nothing found */
/* [verified] 1 ms tick (log-checked: 0x179 every 10 ms). Starts the 5, 10, 100, 200 and 1000 ms
   work */

void tick_1ms_isr(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = set_interrupt_mask(0);
  bVar1 = TIOIR1;
  TIOIR1 = bVar1 | 0xf2;
  uVar2 = set_interrupt_mask(uVar2);
  FUN_0004b1f8(uVar2);
  FUN_00046d54();
  if (DAT_008085aa != '\0') {
    if (DAT_008085a8 != 0) {
      DAT_008085a8 = DAT_008085a8 + -1;
    }
    if (DAT_008085a8 == 0) {
      bVar1 = ISIO0TXCR;
      ISIO0TXCR = bVar1 | 0x10;
      DAT_008085aa = '\0';
    }
  }
  FUN_00055df8();
  DAT_00807978 = DAT_00807978 + 1;
  if (4 < DAT_00807978) {
    DAT_00807978 = 0;
    bVar1 = TOPIR1;
    TOPIR1 = bVar1 & 0xdf;
  }
  DAT_0080797a = DAT_0080797a + 1;
  if (9 < DAT_0080797a) {
    DAT_0080797a = 0;
    bVar1 = TOPIR2;
    TOPIR2 = bVar1 & 0xfe | 0x30;
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 & 0xfe | 0xf0;
  }
  DAT_0080797c = DAT_0080797c + 1;
  if (99 < DAT_0080797c) {
    DAT_0080797c = 0;
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 & 0xfd | 0xf0;
  }
  DAT_0080797e = DAT_0080797e + 1;
  if (999 < DAT_0080797e) {
    DAT_0080797e = 0;
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 & 0xfb | 0xf0;
  }
  DAT_00807980 = DAT_00807980 + 1;
  if (199 < DAT_00807980) {
    DAT_00807980 = 0;
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 & 0xf7 | 0xf0;
  }
  DAT_00807982 = DAT_00807982 + 1;
  if (199 < DAT_00807982) {
    DAT_00807982 = 0;
    DAT_00808638 = 1;
  }
  return;
}

/* ---- task_1s at 0x3d4dc, called by: background_dispatch */
/* [verified] 1 s: coulomb counting and SOC state machine */

void task_1s(void)

{
  FUN_0004b4c8();
  FUN_0004e9a4();
  FUN_0004e9b8();
  FUN_00055e80();
  return;
}

/* ---- background_dispatch at 0x3d548, called by: nothing found */
/* [verified] runs the 10 ms, 100 ms, 1 s and 200 ms jobs in that priority */

void background_dispatch(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = TIOIR0;
  if ((bVar1 & 1) == 0) {
    uVar2 = set_interrupt_mask(0);
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 | 0xf1;
    uVar2 = set_interrupt_mask(uVar2);
    control_10ms(uVar2);
  }
  else if ((bVar1 & 2) == 0) {
    uVar2 = set_interrupt_mask(0);
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 | 0xf2;
    uVar2 = set_interrupt_mask(uVar2);
    task_100ms(uVar2);
  }
  else if ((bVar1 & 4) == 0) {
    uVar2 = set_interrupt_mask(0);
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 | 0xf4;
    uVar2 = set_interrupt_mask(uVar2);
    task_1s(uVar2);
  }
  else if ((bVar1 & 8) == 0) {
    uVar2 = set_interrupt_mask(0);
    bVar1 = TIOIR0;
    TIOIR0 = bVar1 | 0xf8;
    uVar2 = set_interrupt_mask(uVar2);
    FUN_0003d6b0(uVar2);
  }
  return;
}

/* ---- set_interrupt_mask at 0x463f8, called by: FUN_0003a904, FUN_0003b5fc, FUN_0003b6e0, FUN_0003b744, FUN_0003b7a8, FUN_0003b80c, FUN_0003d4f4, FUN_000427c0, FUN_00042e70, FUN_000430c8, FUN_0004635c, FUN_000463a4 and 28 more */
/* [verified] returns the old mask */

undefined4 set_interrupt_mask(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_0005cbac();
  if (DAT_00809774 == '\0') {
    FUN_0005cbb8(param_1);
  }
  return uVar1;
}

/* ---- sio2_send_frame_to_mcm at 0x4958c, called by: FUN_0004cb98 */
/* [verified] 60-byte frame */

void sio2_send_frame_to_mcm(undefined4 param_1)

{
  char cVar1;
  int iStack_c;
  char cStack_8;
  byte bStack_4;
  
  sio2_tx_frame[0] = DAT_00809782 | 0x80;
  sio2_tx_frame[2] = 1;
  sio2_tx_frame[3] = FUN_0004828c();
  if (DAT_0080876b == '\x01') {
    FUN_000491b0(param_1,0x80407c);
    bStack_4 = 0x3c;
  }
  else {
    bStack_4 = 5;
  }
  sio2_tx_frame[1] = bStack_4;
  cStack_8 = '\0';
  for (iStack_c = 0; iStack_c < (int)(bStack_4 - 1); iStack_c = iStack_c + 1) {
    cStack_8 = sio2_tx_frame[iStack_c] + cStack_8;
  }
  *(byte *)(bStack_4 + 0x804077) = -cStack_8 & 0x7f;
  cVar1 = FUN_000485d8();
  if (cVar1 == '\0') {
    DAT_00808769 = DAT_00808769 + '\x01';
  }
  FUN_00048568();
  FUN_0004851c(sio2_tx_frame,bStack_4);
  FUN_0004a27c();
  FUN_000485a0(sio2_tx_frame);
  DAT_00809780 = FUN_00048638();
  return;
}

/* ---- fatal_error_inf at 0x4c39c, called by: FUN_0003b5bc, FUN_0003b5cc, FUN_0003b5dc, FUN_0003b5ec, FUN_0003b5fc, FUN_0003d844, FUN_00049fe4, FUN_0004a3ec, FUN_0004a8e0, FUN_0004aa60, FUN_0004aae0, FUN_0004abd8 and 21 more */
/* [inferred]  */

void fatal_error_inf(undefined1 param_1)

{
  undefined4 uVar1;
  
  uVar1 = set_interrupt_mask(0);
  DAT_0080977a = 1;
  DAT_00809776 = param_1;
  FUN_0004c3d0(uVar1);
  (*(code *)0x0)();
  return;
}

/* ---- sio0_read_frame at 0x4ce60, called by: block_voltages_receive */
/* [verified] 25 bytes: 24 data + checksum, first byte has bit 7 set */

undefined1 sio0_read_frame(byte *param_1)

{
  bool bVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  int iStack_14;
  undefined1 uStack_4;
  
  uStack_4 = 0;
  bVar1 = true;
  bVar4 = 0;
  uVar2 = set_interrupt_mask(0);
  if (DAT_0080880d == '\x02') {
    DAT_0080880d = 4;
    set_interrupt_mask(uVar2);
    for (iStack_14 = 0; iStack_14 < 0x18; iStack_14 = iStack_14 + 1) {
      param_1[iStack_14] = sio0_rx_a[iStack_14];
    }
    DAT_0080880d = '\0';
    bVar4 = sio0_rx_a[0x18];
  }
  else if (DAT_0080880e == '\x02') {
    DAT_0080880e = 4;
    set_interrupt_mask(uVar2);
    for (iStack_14 = 0; iStack_14 < 0x18; iStack_14 = iStack_14 + 1) {
      param_1[iStack_14] = sio0_rx_b[iStack_14];
    }
    DAT_0080880e = '\0';
    bVar4 = sio0_rx_b[0x18];
  }
  else {
    set_interrupt_mask(uVar2);
    bVar1 = false;
  }
  if (bVar1) {
    bVar3 = *param_1 + bVar4;
    for (iStack_14 = 1; iStack_14 < 0x18; iStack_14 = iStack_14 + 1) {
      bVar4 = param_1[iStack_14] | bVar4;
      bVar3 = param_1[iStack_14] + bVar3;
    }
    if ((*param_1 < 0x80) || (0x7f < bVar4)) {
      bVar1 = true;
      DAT_00808810 = DAT_00808810 + '\x01';
    }
    else {
      bVar1 = (bVar3 & 0x7f) != 0;
    }
    if (bVar1) {
      DAT_008079f8 = DAT_008079f8 + '\x01';
    }
    else {
      uStack_4 = 1;
    }
  }
  return uStack_4;
}

/* ---- send_f_can at 0x4e02c, called by: can_tx_0x143, can_tx_0x166 */
/* [verified]  */

void send_f_can(int param_1,int param_2,int param_3)

{
  bool bVar1;
  char cVar3;
  undefined4 uVar2;
  int iStack_18;
  int iStack_10;
  
  bVar1 = false;
  cVar3 = DAT_008084a1 + DAT_008084a0;
  iStack_10 = (int)DAT_008084a0;
  while ((iStack_10 < cVar3 && (!bVar1))) {
    if (param_1 == *(int *)(&DAT_008084a8 + iStack_10 * 0x10)) {
      uVar2 = set_interrupt_mask(0);
      for (iStack_18 = 0; iStack_18 < param_2; iStack_18 = iStack_18 + 1) {
        *(undefined1 *)(iStack_10 * 0x10 + 0x8084af + iStack_18) =
             *(undefined1 *)(iStack_18 + param_3);
      }
      (&DAT_008084ae)[iStack_10 * 0x10] = 1;
      set_interrupt_mask(uVar2);
      bVar1 = true;
    }
    iStack_10 = iStack_10 + 1;
  }
  return;
}

/* ---- send_i_can at 0x4e550, called by: can_send */
/* [verified]  */

void send_i_can(uint param_1,int param_2,int param_3)

{
  bool bVar1;
  char cVar3;
  undefined4 uVar2;
  int iStack_18;
  int iStack_10;
  
  bVar1 = false;
  cVar3 = DAT_00808651 + DAT_00808650;
  iStack_10 = (int)DAT_00808650;
  while ((iStack_10 < cVar3 && (!bVar1))) {
    if (param_1 == *(ushort *)(&DAT_00808652 + iStack_10 * 0xe)) {
      uVar2 = set_interrupt_mask(0);
      for (iStack_18 = 0; iStack_18 < param_2; iStack_18 = iStack_18 + 1) {
        *(undefined1 *)(iStack_10 * 0xe + 0x808657 + iStack_18) =
             *(undefined1 *)(iStack_18 + param_3);
      }
      (&DAT_00808656)[iStack_10 * 0xe] = 1;
      set_interrupt_mask(uVar2);
      bVar1 = true;
    }
    iStack_10 = iStack_10 + 1;
  }
  return;
}

/* ---- battery_current_from_adc at 0x4f820, called by: FUN_00055e08 */
/* [verified] two sensor ranges: low range normally, high range above the calibrated current */

void battery_current_from_adc(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  uint uStack_1c;
  uint uStack_c;
  ushort auStack_8 [2];
  ushort auStack_4 [2];
  
  FUN_0004cbd0(auStack_4,auStack_8);
  if (cal_152d1 < 0x20) {
    uStack_c = (uint)cal_152d1;
  }
  else {
    uStack_c = 0x1f;
  }
  uVar2 = ((uint)auStack_8[0] - (uint)DAT_00808eec) * cal_current_gain_low;
  if ((int)uVar2 < 0) {
    adc_battery_current_low = -(short)(-uVar2 >> (uStack_c & 0x1f));
  }
  else {
    adc_battery_current_low = (short)(uVar2 >> (uStack_c & 0x1f));
  }
  if (cal_152d0 < 0x20) {
    uStack_1c = (uint)cal_152d0;
  }
  else {
    uStack_1c = 0x1f;
  }
  uVar2 = ((uint)auStack_4[0] - (uint)DAT_00808eee) * cal_current_gain_high;
  if ((int)uVar2 < 0) {
    adc_battery_current_high = -(short)(-uVar2 >> (uStack_1c & 0x1f));
  }
  else {
    adc_battery_current_high = (short)(uVar2 >> (uStack_1c & 0x1f));
  }
  iVar3 = abs_s16((int)adc_battery_current_high);
  sVar1 = cal_current_high_range_on;
  if (DAT_00807db0 != '\0') {
    sVar1 = cal_current_high_range_off;
  }
  DAT_00807db0 = sVar1 <= (short)iVar3;
  if ((bool)DAT_00807db0) {
    adc_battery_current = adc_battery_current_high;
  }
  else {
    adc_battery_current = adc_battery_current_low;
  }
  DAT_00807daf = !(bool)DAT_00807db0;
  return;
}

/* ---- battery_current_diagnosis at 0x4fa74, called by: sensor_inputs_10ms */
/* [verified]  */

void battery_current_diagnosis(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uStack_c;
  undefined2 auStack_8 [2];
  undefined2 auStack_4 [2];
  
  auStack_4[0] = 0;
  auStack_8[0] = 0;
  FUN_0004cbd0(auStack_4,auStack_8);
  bVar2 = DAT_00807dae & 0xf;
  thunk_FUN_0004fca0(bVar2);
  bVar1 = FUN_0004fcc0(auStack_4[0],bVar2);
  bVar2 = FUN_0004ff20(auStack_8[0],bVar2);
  bVar3 = battery_current_range_compare();
  bVar4 = FUN_00052934(auStack_4[0],bVar1);
  bVar5 = FUN_00052bb0(auStack_8[0],bVar2);
  if ((((bVar1 == 8) || (bVar2 == 8)) || (bVar4 == 8)) || ((bVar5 == 8 || (bVar3 == 8)))) {
    uStack_c = 8;
  }
  else if (((bVar1 == 4) || (bVar2 == 4)) || (bVar3 == 4)) {
    uStack_c = 4;
  }
  else if (((bVar1 == 2) || (bVar2 == 2)) || (bVar3 == 2)) {
    uStack_c = 2;
  }
  else if ((((bVar1 & 0xf) == 1) && ((bVar2 & 0xf) == 1)) &&
          (((bVar4 & 0xf) == 1 && (((bVar5 & 0xf) == 1 && ((bVar3 & 0xf) == 1)))))) {
    uStack_c = 1;
  }
  else {
    uStack_c = 0;
  }
  DAT_00807db4 = uStack_c;
  return;
}

/* ---- battery_current_range_compare at 0x501a0, called by: battery_current_diagnosis */
/* [verified] the two ranges against each other */

byte battery_current_range_compare(void)

{
  short sVar1;
  short sVar2;
  byte bVar3;
  char cVar5;
  char cVar6;
  int iVar4;
  
  lock_shared_data();
  sVar2 = adc_battery_current_high;
  sVar1 = adc_battery_current_low;
  unlock_shared_data();
  bVar3 = DAT_00807db9;
  cVar5 = FUN_000503dc();
  cVar6 = FUN_00050468((int)sVar2);
  if (bVar3 == 2) {
    if (cVar5 == '\x01') {
      DAT_00807db9 = 0;
      return 0;
    }
    DAT_00807db9 = bVar3;
    return 2;
  }
  if (bVar3 < 2) {
    if (bVar3 == 0) {
      if (cVar5 != '\x01') {
        DAT_00807db9 = 2;
        return 2;
      }
      if (DAT_00807db5 == '\x01') {
        DAT_00807db9 = 1;
        DAT_0080839c = cal_15058;
        return 1;
      }
      DAT_00807db9 = bVar3;
      return 0;
    }
    if (bVar3 == 1) {
LAB_0005023c:
      if (cVar5 != '\x01') {
        DAT_00807db9 = 2;
        return 2;
      }
      if (cVar6 == '\0') {
        DAT_00807db9 = bVar3;
        DAT_0080839c = cal_15058;
        return bVar3;
      }
      iVar4 = abs_s32((int)sVar2 - (int)sVar1);
      if (cal_current_range_mismatch < iVar4) {
        DAT_00807db9 = 4;
        DAT_0080839c = cal_15056;
        return 4;
      }
      if (bVar3 == 0x11) {
        DAT_00807db9 = bVar3;
        return 0x11;
      }
      if (DAT_0080839c == 0) {
        dtc_pass(0x31);
        DAT_00807db9 = 0x11;
        return 0x11;
      }
      DAT_00807db9 = bVar3;
      return bVar3;
    }
  }
  else {
    if (bVar3 == 8) {
      DAT_00807db9 = bVar3;
      return 8;
    }
    if (bVar3 < 8) {
      if (bVar3 == 4) {
        if (cVar5 != '\x01') {
          DAT_00807db9 = 2;
          return 2;
        }
        if (cVar6 == '\0') {
          DAT_00807db9 = 1;
          DAT_0080839c = cal_15058;
          return 1;
        }
        iVar4 = abs_s32((int)sVar2 - (int)sVar1);
        if (iVar4 <= cal_current_range_mismatch) {
          DAT_00807db9 = 1;
          DAT_0080839c = cal_15058;
          return 1;
        }
        if (DAT_0080839c == 0) {
          dtc_fail(0x31);
          DAT_00807db9 = 8;
          return 8;
        }
        DAT_00807db9 = bVar3;
        return 4;
      }
    }
    else if (bVar3 == 0x11) goto LAB_0005023c;
  }
  DAT_00807db9 = 0;
  return 0;
}

/* ---- get_battery_current_raw at 0x505ac, called by: FUN_000204e4 */
/* [verified]  */

void get_battery_current_raw(short *param_1,byte *param_2)

{
  DAT_00807dbc = FUN_00055810(DAT_00807db4,DAT_00807dbc);
  *param_2 = DAT_00807dbc & 0xf;
  *param_1 = adc_battery_current;
  return;
}

/* ---- honda_checksum at 0x5062c, called by: can_tx_0x111, can_tx_0x141, can_tx_0x143, can_tx_0x166, can_tx_0x169, can_tx_0x179, can_tx_0x231, can_tx_0x261, can_tx_0x307 */
/* [verified] sum of the nibbles of the ID and data + 8, negated */

int honda_checksum(int param_1,int param_2,int param_3)

{
  char cStack_9;
  int iStack_8;
  int iStack_4;
  
  iStack_4 = 0;
  iStack_8 = 0;
  if (8 < param_2) {
    param_2 = 8;
  }
  for (; iStack_8 < param_2; iStack_8 = iStack_8 + 1) {
    iStack_4 = (*(byte *)(iStack_8 + param_3) & 0xf) +
               (uint)(*(byte *)(iStack_8 + param_3) >> 4) + iStack_4;
  }
  cStack_9 = (char)((0x10 - (param_1 % 0x10 +
                            ((int)(((uint)(param_1 % 0x100 >> 4) >> 0x1c) + param_1 % 0x100) >> 4) +
                            ((int)(((uint)(param_1 % 0x800 >> 8) >> 0x18) + param_1 % 0x800) >> 8) +
                            8 + iStack_4) % 0x10) % 0x10);
  return (int)cStack_9;
}

/* ---- can_tx_0x143 at 0x507f8, called by: FUN_00050a50 */
/* [verified] F-CAN copy of the motor ECU's 0x143 */

void can_tx_0x143(void)

{
  byte bVar1;
  byte abStack_c [8];
  int iStack_4;
  
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
    abStack_c[iStack_4] = 0;
  }
  DAT_00807dc5 = (byte)((DAT_00807dc5 + 1) % 4);
  FUN_00050898(abStack_c);
  bVar1 = honda_checksum(0x143,4,abStack_c);
  abStack_c[3] = abStack_c[3] | bVar1 & 0xf;
  send_f_can(0x143,4,abStack_c);
  return;
}

/* ---- can_tx_0x166 at 0x50900, called by: FUN_00050a50 */
/* [verified] F-CAN, 10 ms */

void can_tx_0x166(void)

{
  byte bVar1;
  byte abStack_c [8];
  int iStack_4;
  
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
    abStack_c[iStack_4] = 0;
  }
  DAT_00807dca = (byte)((DAT_00807dca + 1) % 4);
  build_0x166(abStack_c);
  bVar1 = honda_checksum(0x166,4,abStack_c);
  abStack_c[3] = abStack_c[3] | bVar1 & 0xf;
  send_f_can(0x166,4,abStack_c);
  return;
}

/* ---- build_0x166 at 0x509a0, called by: can_tx_0x166 */
/* [verified] B0 flags, B1-2 sustained discharge limit W (0x804864) */

void build_0x166(byte *param_1)

{
  byte bVar2;
  uint uVar1;
  
  bVar2 = pack_bits8((int)DAT_00807dc8,(int)DAT_00807dc9,(int)DAT_00807dc6,(int)DAT_00807dc7,0,0,0,0
                    );
  *param_1 = bVar2;
  uVar1 = split_u16((uint)tx166_sustained_discharge,param_1 + 2);
  param_1[1] = (byte)uVar1;
  param_1[3] = param_1[3] | (DAT_00807dca & 3) << 4;
  return;
}

/* ---- can_tx_0x111 at 0x50a6c, called by: can_tx_all */
/* [verified] relays the motor ECU's 0x111 to I-CAN with a new counter and checksum */

void can_tx_0x111(void)

{
  undefined4 uVar1;
  byte abStack_c [8];
  int iStack_4;
  
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
    abStack_c[iStack_4] = 0;
  }
  DAT_00807dd3 = (byte)((DAT_00807dd3 + 1) % 4);
  FUN_00050b0c(abStack_c);
  uVar1 = honda_checksum(0x111,7,abStack_c);
  abStack_c[6] = abStack_c[6] | (byte)uVar1 & 0xf;
  can_send(0x111,7,abStack_c,uVar1);
  return;
}

/* ---- can_tx_0x115_to_mcm at 0x50b80, called by: can_tx_all */
/* [verified] passes the PCM's 0x115 to the motor ECU */

void can_tx_0x115_to_mcm(void)

{
  undefined1 auStack_8 [8];
  
  FUN_00050ba4(auStack_8);
  can_send(0x115,8,auStack_8);
  return;
}

/* ---- can_tx_0x141 at 0x50bd8, called by: can_tx_all */
/* [verified] relays the motor ECU's 0x141 to I-CAN with a new counter and checksum */

void can_tx_0x141(void)

{
  byte bVar1;
  byte abStack_c [8];
  int iStack_4;
  
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
    abStack_c[iStack_4] = 0;
  }
  DAT_00807de4 = (byte)((DAT_00807de4 + 1) % 4);
  FUN_00050c78(abStack_c);
  bVar1 = honda_checksum(0x141,8,abStack_c);
  abStack_c[7] = abStack_c[7] | bVar1 & 0xf;
  can_send(0x141,8,abStack_c);
  return;
}

/* ---- can_tx_0x169 at 0x50cec, called by: can_tx_all */
/* [verified] 10 ms */

void can_tx_0x169(void)

{
  byte bVar1;
  byte abStack_c [8];
  int iStack_4;
  
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
    abStack_c[iStack_4] = 0;
  }
  DAT_00807dea = (byte)((DAT_00807dea + 1) % 4);
  build_0x169(abStack_c);
  bVar1 = honda_checksum(0x169,8,abStack_c);
  abStack_c[7] = abStack_c[7] | bVar1 & 0xf;
  can_send(0x169,8,abStack_c);
  return;
}

/* ---- build_0x169 at 0x50d84, called by: can_tx_0x169 */
/* [verified] B0-1 battery power W, B2-3 charge target W, B4-5 discharge target W */

void build_0x169(undefined1 *param_1)

{
  uint uVar1;
  byte bVar2;
  
  uVar1 = split_u16((uint)tx169_power,param_1 + 1);
  *param_1 = (char)uVar1;
  uVar1 = split_u16((uint)tx169_charge_target,param_1 + 3);
  param_1[2] = (char)uVar1;
  uVar1 = split_u16((uint)tx169_discharge_target,param_1 + 5);
  param_1[4] = (char)uVar1;
  bVar2 = pack_bits8(0,0,0,(int)DAT_00807de7,(int)DAT_00807de6,(int)DAT_00807de8,(int)DAT_00807de9,
                     (int)DAT_00807de5);
  param_1[6] = bVar2;
  param_1[7] = (DAT_00807dea & 3) << 4;
  return;
}

/* ---- can_tx_0x179 at 0x50e1c, called by: can_tx_all */
/* [verified] 10 ms */

void can_tx_0x179(void)

{
  byte bVar1;
  byte abStack_c [8];
  int iStack_4;
  
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
    abStack_c[iStack_4] = 0;
  }
  DAT_00807df3 = (byte)((DAT_00807df3 + 1) % 4);
  DAT_00807dc7 = FUN_000525b0();
  build_0x179(abStack_c);
  bVar1 = honda_checksum(0x179,8,abStack_c);
  abStack_c[7] = abStack_c[7] | bVar1 & 0xf;
  can_send(0x179,8,abStack_c);
  return;
}

/* ---- build_0x179 at 0x50ec0, called by: can_tx_0x179 */
/* [verified] B0-1 charge limit W (negative), B2-3 discharge limit W, B5 state, B6 flags */

void build_0x179(undefined1 *param_1)

{
  uint uVar1;
  byte bVar2;
  
  uVar1 = split_u16((uint)tx179_charge_limit,param_1 + 1);
  *param_1 = (char)uVar1;
  uVar1 = split_u16((uint)tx179_discharge_limit,param_1 + 3);
  param_1[2] = (char)uVar1;
  bVar2 = pack_bits8(0,(int)DAT_00807dc7,0,0,0,0,0,0);
  param_1[4] = bVar2;
  param_1[5] = tx179_state;
  bVar2 = pack_bits8((int)DAT_00807dee,(int)DAT_00807deb,0,(int)DAT_00807dec,(int)DAT_00807ded,
                     (int)DAT_00807df1,(int)DAT_00807df0,(int)DAT_00807def);
  param_1[6] = bVar2;
  bVar2 = pack_bits8((int)DAT_0080795a,(int)DAT_00807958,
                     (int)(char)('\x01' - ((DAT_00807df3 & 2) == 0)),
                     (int)(char)('\x01' - ((DAT_00807df3 & 1) == 0)),0,0,0,0);
  param_1[7] = bVar2;
  return;
}

/* ---- can_tx_0x17d_to_mcm at 0x50fd4, called by: can_tx_all */
/* [verified]  */

void can_tx_0x17d_to_mcm(void)

{
  undefined1 auStack_8 [8];
  
  FUN_00050ff8(auStack_8);
  can_send(0x17d,8,auStack_8);
  return;
}

/* ---- can_tx_0x231 at 0x5102c, called by: can_tx_all */
/* [verified] every 4th call, 40 ms */

void can_tx_0x231(void)

{
  byte bVar1;
  byte abStack_c [8];
  int iStack_4;
  
  if (DAT_00807e04 < '\x03') {
    DAT_00807e04 = DAT_00807e04 + '\x01';
  }
  else {
    DAT_00807e04 = '\0';
    for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
      abStack_c[iStack_4] = 0;
    }
    DAT_00807e05 = (byte)((DAT_00807e05 + 1) % 4);
    build_0x231(abStack_c);
    bVar1 = honda_checksum(0x231,7,abStack_c);
    abStack_c[6] = abStack_c[6] | bVar1 & 0xf;
    can_send(0x231,7,abStack_c);
  }
  return;
}

/* ---- build_0x231 at 0x510f4, called by: can_tx_0x231 */
/* [verified] B0 flags, B2-3 SOC 0.01 %, B4-5 DC-DC power W */

void build_0x231(byte *param_1)

{
  byte bVar2;
  uint uVar1;
  
  bVar2 = pack_bits8((int)DAT_00807e00,(int)DAT_00807dfd,(int)DAT_00807e03,(int)DAT_00807dfc,
                     (int)DAT_00807e02,(int)DAT_00807e01,(int)DAT_00807dfe,(int)DAT_00807dff);
  *param_1 = bVar2;
  uVar1 = split_u16((uint)(ushort)tx231_soc,param_1 + 3);
  param_1[2] = (byte)uVar1;
  uVar1 = split_u16((uint)tx231_dcdc_power,param_1 + 5);
  param_1[4] = (byte)uVar1;
  param_1[6] = param_1[6] | (DAT_00807e05 & 3) << 4;
  return;
}

/* ---- can_tx_0x261 at 0x51190, called by: can_tx_all */
/* [verified] every 4th call, 40 ms */

void can_tx_0x261(void)

{
  byte bVar1;
  byte abStack_c [8];
  int iStack_4;
  
  if (DAT_00807e06 < '\x03') {
    DAT_00807e06 = DAT_00807e06 + '\x01';
  }
  else {
    DAT_00807e06 = '\0';
    for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
      abStack_c[iStack_4] = 0;
    }
    DAT_00807e07 = (byte)((DAT_00807e07 + 1) % 4);
    build_0x261(abStack_c);
    bVar1 = honda_checksum(0x261,5,abStack_c);
    abStack_c[4] = abStack_c[4] | bVar1 & 0xf;
    can_send(0x261,5,abStack_c);
  }
  return;
}

/* ---- build_0x261 at 0x51258, called by: can_tx_0x261 */
/* [verified] B0-1 max torque, B2-3 min torque, 0.02 Nm */

void build_0x261(undefined1 *param_1)

{
  uint uVar1;
  
  uVar1 = split_u16((uint)tx261_torque_max,param_1 + 1);
  *param_1 = (char)uVar1;
  uVar1 = split_u16((uint)tx261_torque_min,param_1 + 3);
  param_1[2] = (char)uVar1;
  param_1[4] = (DAT_00807e07 & 3) << 4;
  return;
}

/* ---- can_tx_0x307 at 0x512a4, called by: can_tx_all */
/* [verified] every 10th call, 100 ms */

void can_tx_0x307(void)

{
  int iVar1;
  byte bVar2;
  byte abStack_c [8];
  int iStack_4;
  
  if (DAT_00807e09 < '\t') {
    DAT_00807e09 = DAT_00807e09 + '\x01';
  }
  else {
    DAT_00807e09 = '\0';
    for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
      abStack_c[iStack_4] = 0;
    }
    DAT_00807e0a = (byte)((DAT_00807e0a + 1) % 4);
    iVar1 = sat_0_127((tx307_temperature + 400) / 10);
    DAT_00807e0c = (undefined1)iVar1;
    iVar1 = sat_0_127((int)tx307_usable_soc_width / 100);
    DAT_00807e0b = (undefined1)iVar1;
    build_0x307(abStack_c);
    bVar2 = honda_checksum(0x307,5,abStack_c);
    abStack_c[4] = abStack_c[4] | bVar2 & 0xf;
    can_send(0x307,5,abStack_c);
  }
  return;
}

/* ---- build_0x307 at 0x513b4, called by: can_tx_0x307 */
/* [verified] B0 usable SOC width %, B1 battery temperature degC + 40 (bit 7 = valid), B2-3 rescaled
   SOC 0.01 % */

void build_0x307(byte *param_1)

{
  uint uVar1;
  
  *param_1 = DAT_00807e0b & 0x7f;
  param_1[1] = DAT_00807e0c & 0x7f;
  if (DAT_00807e08 != '\0') {
    param_1[1] = param_1[1] | 0x80;
  }
  uVar1 = split_u16((uint)tx307_soc,param_1 + 3);
  param_1[2] = (byte)uVar1;
  param_1[4] = (DAT_00807e0a & 3) << 4 | param_1[4];
  return;
}

/* ---- can_tx_0x318_to_mcm at 0x51430, called by: can_tx_all */
/* [verified]  */

void can_tx_0x318_to_mcm(void)

{
  undefined1 auStack_8 [8];
  
  FUN_00051454(auStack_8);
  can_send(0x318,8,auStack_8);
  return;
}

/* ---- can_tx_all at 0x514fc, called by: can_tx_10ms */
/* [verified]  */

void can_tx_all(void)

{
  can_tx_0x169();
  can_tx_0x179();
  can_tx_0x231();
  can_tx_0x261();
  can_tx_0x307();
  can_tx_0x111();
  can_tx_0x141();
  can_tx_0x115_to_mcm();
  can_tx_0x17d_to_mcm();
  can_tx_0x318_to_mcm();
  return;
}

/* ---- can_send_route at 0x5152c, called by: can_send */
/* [verified]  */

undefined1 can_send_route(int param_1)

{
  if (param_1 == 0x179) {
    return 3;
  }
  if (param_1 < 0x179) {
    if (param_1 == 0x115) {
      return 2;
    }
    if (param_1 < 0x115) {
      if (param_1 == 0x111) {
        return 1;
      }
    }
    else {
      if (param_1 == 0x141) {
        return 1;
      }
      if (param_1 == 0x169) {
        return 1;
      }
    }
    return 0;
  }
  if (param_1 == 0x261) {
    return 1;
  }
  if (0x260 < param_1) {
    if (param_1 == 0x307) {
      return 1;
    }
    if (param_1 == 0x318) {
      return 2;
    }
    return 0;
  }
  if (param_1 == 0x17d) {
    return 2;
  }
  if (param_1 == 0x231) {
    return 1;
  }
  return 0;
}

/* ---- sensor_inputs_10ms at 0x5342c, called by: FUN_00055dd0 */
/* [verified]  */

void sensor_inputs_10ms(void)

{
  char cVar1;
  
  FUN_0005056c();
  FUN_0005058c();
  FUN_00052510();
  cVar1 = FUN_000525b0();
  if (cVar1 == '\0') {
    if (DAT_00807def == '\0') {
      DAT_00807e9a = '\x01';
      DAT_00807b12 = 0;
    }
  }
  else if (DAT_00807e9a != '\0') {
    DAT_00807e9b = 1;
    if (DAT_00807b12 != 0xffff) {
      DAT_00807b12 = DAT_00807b12 + 1;
    }
    if (cal_152d4 < DAT_00807b12) {
      DAT_00807e9a = '\0';
      FUN_0004eb24();
    }
  }
  block_voltages_receive();
  FUN_0004ee84();
  FUN_0004f6a8();
  FUN_00056d8c();
  FUN_00055834();
  battery_current_diagnosis();
  FUN_00056448();
  return;
}

/* ---- can_rx_f_can_dispatch at 0x536e4, called by: FUN_0005b4e0 */
/* [verified]  */

void can_rx_f_can_dispatch(int param_1,undefined4 param_2)

{
  if (param_1 == 3) {
    rx_0x21e(param_2,0x807eb7);
  }
  else if (param_1 < 3) {
    if (param_1 == 1) {
      rx_0x158(param_2,0x807ea7);
    }
    else if (param_1 == 2) {
      rx_0x191(param_2,0x807eaf);
    }
  }
  else if (param_1 == 0xc) {
    FUN_00054f68(param_2,0x807eff);
  }
  else if (param_1 < 0xc) {
    if (param_1 == 4) {
      rx_0x324(param_2,0x807ebf);
    }
  }
  else if (param_1 == 0xd) {
    FUN_00055330(param_2,0x807f07);
  }
  return;
}

/* ---- can_receive_route at 0x53a20, called by: can_receive */
/* [verified] 1 = I-CAN, 2 = from the motor ECU over SIO2 */

undefined1 can_receive_route(int param_1)

{
  if (param_1 != 0x143) {
    if (param_1 < 0x143) {
      if (param_1 == 0x115) {
        return 1;
      }
      if (param_1 < 0x115) {
        if (param_1 != 0x111) {
          return 0;
        }
      }
      else if (param_1 != 0x141) {
        return 0;
      }
    }
    else if (param_1 != 0x19c) {
      if (param_1 < 0x19c) {
        if (param_1 == 0x17d) {
          return 1;
        }
        return 0;
      }
      if (param_1 == 0x24f) {
        return 1;
      }
      if (param_1 == 0x318) {
        return 1;
      }
      return 0;
    }
  }
  return 2;
}

/* ---- can_rx_i_can_dispatch at 0x53af4, called by: FUN_0005b4e0 */
/* [verified]  */

void can_rx_i_can_dispatch(int param_1,undefined4 param_2)

{
  if (param_1 == 7) {
    rx_0x24f(param_2,0x807ed7);
  }
  else if (param_1 < 7) {
    if (param_1 == 5) {
      rx_0x115(param_2,0x807ec7);
    }
    else if (param_1 < 5) {
      if (param_1 == 0) {
        rx_0x143(param_2,&DAT_00807e9f);
      }
    }
    else if (param_1 == 6) {
      rx_0x17d(param_2,0x807ecf);
    }
  }
  else if (param_1 == 9) {
    rx_0x111(param_2,0x807ee7);
  }
  else if (param_1 < 9) {
    if (param_1 == 8) {
      rx_0x318(param_2,0x807edf);
    }
  }
  else if (param_1 == 10) {
    rx_0x141(param_2,0x807eef);
  }
  else if (param_1 == 0xb) {
    rx_0x19c(param_2,0x807ef7);
  }
  return;
}

/* ---- get_0x19c_dc_current at 0x53cf4, called by: get_inverter_dc_current */
/* [verified]  */

void get_0x19c_dc_current(short *param_1,undefined1 *param_2)

{
  *param_1 = rx19c_dc_current;
  *param_2 = DAT_00807f1c;
  return;
}

/* ---- rx_0x111 at 0x54bb4, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU: rpm, DC-link volts x100, status, state */

void rx_0x111(int param_1,byte *param_2)

{
  int local_8;
  
  if (param_1 == 0) {
    rx111_rpm = 0x7fff;
  }
  else {
    DAT_00807e9c = '\x01' - ((*param_2 & 0x80) == 0);
    rx111_rpm = (*param_2 & 0x7f) * 0x100 + (ushort)param_2[1];
    rx111_dc_volts = *(short *)(param_2 + 2);
    DAT_00807c4e = param_2[4];
    rx111_state = param_2[5];
    DAT_00807f89 = '\x01' - ((param_2[6] & 0x80) == 0);
    DAT_00807f88 = '\x01' - ((param_2[6] & 0x40) == 0);
    DAT_00807f83 = (undefined1)((param_2[6] & 0x30) >> 4);
    for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
      rx111_bytes[local_8] = param_2[local_8];
    }
  }
  return;
}

/* ---- rx_0x115 at 0x54cd4, called by: can_rx_i_can_dispatch */
/* [verified] from the PCM: B0 mode, B1-2 torque request 0.02 Nm, B5 flags, B6 */

void rx_0x115(int param_1,byte *param_2)

{
  int local_8;
  
  if (param_1 != 0) {
    rx115_mode = *param_2;
    rx115_torque_request = *(short *)(param_2 + 1);
    DAT_00807f8c = (param_2[5] & 1) == 1;
    DAT_00807f8b = (param_2[5] & 0x10) == 0x10;
    DAT_00807c6c = (param_2[5] & 0x20) == 0x20;
    DAT_00807c4b = (param_2[5] & 0x40) == 0x40;
    rx115_b6 = param_2[6];
    DAT_00807f7f = (undefined1)((param_2[7] & 0x30) >> 4);
    for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
      rx115_bytes[local_8] = param_2[local_8];
    }
  }
  return;
}

/* ---- rx_0x141 at 0x54e04, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU, passed on */

void rx_0x141(int param_1,int param_2)

{
  int local_4;
  
  if (param_1 != 0) {
    DAT_00807f84 = (undefined1)((*(byte *)(param_2 + 7) & 0x30) >> 4);
    for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
      rx141_bytes[local_4] = *(byte *)(local_4 + param_2);
    }
  }
  return;
}

/* ---- rx_0x143 at 0x54e4c, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU */

void rx_0x143(int param_1,undefined1 *param_2)

{
  int local_4;
  
  if (param_1 != 0) {
    DAT_00807f90 = *param_2;
    DAT_00807f8f = param_2[1];
    DAT_00807c4d = param_2[2];
    DAT_00807e28 = '\x01' - ((param_2[3] & 0x80) == 0);
    DAT_00807f7a = (undefined1)(((byte)param_2[3] & 0x30) >> 4);
    for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
      rx143_bytes[local_4] = param_2[local_4];
    }
  }
  return;
}

/* ---- rx_0x158 at 0x54ef4, called by: can_rx_f_can_dispatch */
/* [verified] F-CAN vehicle speed 0.01 km/h */

void rx_0x158(int param_1,ushort *param_2)

{
  if (param_1 == 0) {
    DAT_00807b20 = 0xff;
  }
  else {
    rx158_speed = *param_2;
    DAT_00807b20 = rx158_speed / 100;
    rx158_speed_kmh = rx158_speed / 100;
    DAT_00807c48 = *(undefined1 *)(param_2 + 3);
    DAT_00807f7b = (undefined1)((*(byte *)((int)param_2 + 7) & 0x30) >> 4);
  }
  return;
}

/* ---- rx_0x17d at 0x54fa0, called by: can_rx_i_can_dispatch */
/* [verified] from the PCM */

void rx_0x17d(int param_1,undefined2 *param_2)

{
  int local_4;
  
  if (param_1 != 0) {
    DAT_00807b24 = *param_2;
    DAT_00807f93 = '\x01' - ((*(byte *)(param_2 + 1) & 0x40) == 0);
    DAT_00807f95 = '\x01' - ((*(byte *)(param_2 + 1) & 0x20) == 0);
    DAT_00807f94 = '\x01' - ((*(byte *)(param_2 + 1) & 0x10) == 0);
    DAT_00807f98 = '\x01' - ((*(byte *)(param_2 + 1) & 2) == 0);
    DAT_00807f96 = '\x01' - ((*(byte *)(param_2 + 1) & 1) == 0);
    DAT_00807b26 = (ushort)*(byte *)((int)param_2 + 3) * 10 + -400;
    DAT_00807f97 = '\x01' - ((*(byte *)(param_2 + 2) & 2) == 0);
    DAT_00807f92 = '\x01' - ((*(byte *)((int)param_2 + 7) & 0x40) == 0);
    DAT_00807f80 = (undefined1)((*(byte *)((int)param_2 + 7) & 0x30) >> 4);
    for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
      rx17d_bytes[local_4] = *(byte *)(local_4 + (int)param_2);
    }
  }
  return;
}

/* ---- rx_0x191 at 0x550e4, called by: can_rx_f_can_dispatch */
/* [verified] F-CAN */

void rx_0x191(int param_1,int param_2)

{
  if (param_1 != 0) {
    DAT_00807f9a = '\x01' - ((*(byte *)(param_2 + 2) & 0x20) == 0);
    DAT_00807f99 = '\x01' - ((*(byte *)(param_2 + 2) & 1) == 0);
    DAT_00807f7c = (undefined1)((*(byte *)(param_2 + 6) & 0x30) >> 4);
  }
  return;
}

/* ---- rx_0x19c at 0x55140, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU: B0-1 temperature (/10), B2-3 DC current 0.01 A, B4-5 */

void rx_0x19c(int param_1,ushort *param_2)

{
  ushort uVar1;
  
  if (param_1 != 0) {
    uVar1 = *param_2;
    if (uVar1 < 0x8000) {
      rx19c_temperature_inf = uVar1 / 10;
    }
    else {
      rx19c_temperature_inf = (short)((int)(uVar1 - 0x10000) / 10);
    }
    rx19c_dc_current = param_2[1];
    DAT_00807b1a = param_2[2];
    DAT_00807f52 = (param_2[3] & 0x8000) == 0x8000;
    DAT_00807f9b = (param_2[3] & 0x4000) == 0x4000;
    DAT_00807f51 = (param_2[3] & 0x2000) == 0x2000;
    DAT_00807f85 = (undefined1)((*(byte *)((int)param_2 + 7) & 0x30) >> 4);
  }
  return;
}

/* ---- rx_0x21e at 0x55278, called by: can_rx_f_can_dispatch */
/* [verified] F-CAN, climate ECU: temperatures and fan flags */

void rx_0x21e(int param_1,int param_2)

{
  if (param_1 != 0) {
    DAT_00807b28 = (ushort)*(byte *)(param_2 + 2) * 10 + -300;
    DAT_00807b2a = (ushort)*(byte *)(param_2 + 3) * 10 + -400;
    DAT_00807f9f = *(byte *)(param_2 + 4) >> 6;
    DAT_00807f9d = '\x01' - ((*(byte *)(param_2 + 4) & 0x20) == 0);
    DAT_00807f9c = '\x01' - ((*(byte *)(param_2 + 4) & 2) == 0);
    DAT_00807f9e = *(byte *)(param_2 + 5) >> 4;
    DAT_00807b2c = (*(byte *)(param_2 + 5) & 0xf) * 100;
    DAT_00807f7d = (undefined1)((*(byte *)(param_2 + 6) & 0x30) >> 4);
  }
  return;
}

/* ---- rx_0x24f at 0x55368, called by: can_rx_i_can_dispatch */
/* [verified] from the PCM */

void rx_0x24f(int param_1,byte *param_2)

{
  if (param_1 != 0) {
    DAT_00807b2e = (ushort)*param_2 * 10;
    DAT_00807fa2 = (param_2[1] & 0x40) == 0x40;
    DAT_00807fa1 = (param_2[1] & 0x10) == 0x10;
    DAT_00807fa3 = '\x01' - ((param_2[1] & 8) == 0);
    DAT_00807f81 = (undefined1)((param_2[2] & 0x30) >> 4);
  }
  return;
}

/* ---- rx_0x318 at 0x553e8, called by: can_rx_i_can_dispatch */
/* [verified] from the PCM */

void rx_0x318(int param_1,undefined1 *param_2)

{
  int local_4;
  
  if (param_1 == 0) {
    DAT_00807fa6 = 0;
    DAT_00807fa5 = 0xff;
    DAT_00807fa4 = 0xff;
  }
  else {
    DAT_00807fa6 = *param_2;
    DAT_00807fa5 = param_2[1];
    DAT_00807fa4 = param_2[5];
    DAT_00807f82 = (undefined1)(((byte)param_2[6] & 0x30) >> 4);
    for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
      rx318_bytes[local_4] = param_2[local_4];
    }
  }
  return;
}

/* ---- rx_0x324 at 0x55474, called by: can_rx_f_can_dispatch */
/* [verified] F-CAN */

void rx_0x324(int param_1,int param_2)

{
  if (param_1 != 0) {
    DAT_00807fa7 = '\x01' - ((*(byte *)(param_2 + 6) & 1) == 0);
    DAT_00807f7e = (undefined1)((*(byte *)(param_2 + 7) & 0x30) >> 4);
    DAT_00807fa8 = DAT_00807fa7;
    DAT_00807fa9 = DAT_00807fa7;
  }
  return;
}

/* ---- can_rx_10ms at 0x5555c, called by: FUN_00055d54 */
/* [verified] decodes all received frames and their time-outs */

void can_rx_10ms(void)

{
  FUN_0005a7ac();
  FUN_00054a54();
  FUN_000535d4();
  FUN_00053850();
  FUN_00053d6c();
  FUN_0005446c();
  return;
}

/* ---- get_0x111_rpm at 0x555b4, called by: FUN_00052eb4, FUN_000572bc, get_motor_speed */
/* [verified]  */

void get_0x111_rpm(short *param_1,byte *param_2)

{
  *param_1 = rx111_rpm;
  *param_2 = rx111_status;
  return;
}

/* ---- get_0x111_dc_volts at 0x555cc, called by: get_dc_link_voltage */
/* [verified]  */

void get_0x111_dc_volts(short *param_1,byte *param_2)

{
  *param_1 = rx111_dc_volts;
  *param_2 = rx111_status;
  return;
}

/* ---- get_0x111_state at 0x555fc, called by: FUN_0002177c, FUN_000218b8, FUN_00021a2c, FUN_00021ac0, FUN_00021b4c, get_inverter_dc_current, get_motor_speed */
/* [verified]  */

void get_0x111_state(byte *param_1,byte *param_2)

{
  if (rx111_state == 0x21) {
    *param_1 = 0x20;
  }
  else {
    *param_1 = rx111_state;
  }
  *param_2 = rx111_status;
  return;
}

/* ---- get_0x158_speed at 0x55654, called by: FUN_000572bc, get_vehicle_speed */
/* [verified]  */

void get_0x158_speed(short *param_1,undefined1 *param_2)

{
  *param_1 = rx158_speed_kmh;
  *param_2 = DAT_00807f0f;
  return;
}

/* ---- system_init at 0x55c70, called by: FUN_0003b594 */
/* [verified] all start-up set-up, called once */

void system_init(void)

{
  FUN_00055c80();
  FUN_00055cc4();
  FUN_00055cd0();
  return;
}

/* ---- can_rx_tx_10ms at 0x55d44, called by: can_10ms_isr */
/* [verified]  */

void can_rx_tx_10ms(void)

{
  FUN_00055d54();
  FUN_00055d60();
  can_tx_10ms();
  return;
}

/* ---- can_tx_10ms at 0x55d64, called by: can_rx_tx_10ms */
/* [verified] sends all frames, passes 0x115, 0x17D, 0x318 and 0x179 to the motor ECU over SIO2 */

void can_tx_10ms(void)

{
  can_tx_all();
  FUN_000554c0();
  FUN_00050a50();
  if (DAT_00807fe9 != 0xff) {
    DAT_00807fe9 = DAT_00807fe9 + 1;
  }
  if (4 < DAT_00807fe9) {
    DAT_00807fe9 = 0;
    FUN_0004f150();
  }
  return;
}

/* ---- control_10ms_jobs at 0x55dc0, called by: control_10ms */
/* [verified]  */

void control_10ms_jobs(void)

{
  FUN_00055dd0();
  FUN_00055ddc();
  FUN_00055de8();
  return;
}

/* ---- low_pass_in_place at 0x55ec8, called by: FUN_000282d0, FUN_00028be4, FUN_00028ec8, FUN_00029184, FUN_00029468, FUN_00029724, FUN_000298dc, FUN_00029ae4, FUN_0002a134, filter_battery_current, soc_filter_current, soc_from_voltage */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] value += (x - value) * gain/65536, rest keeps the fraction */

void low_pass_in_place(short *value,ushort *rest,int x,int gain)

{
  uint uVar1;
  short sVar2;
  uint uStack_8;
  
  if ((*rest & 0x8000) == 0) {
    uStack_8 = (int)*value + 0x8000;
  }
  else {
    uStack_8 = (int)*value + 0x7fff;
  }
  uStack_8 = uStack_8 & 0xffff;
  uStack_8 = (x + 0x8000U & 0xffff) * gain +
             ((uint)*rest * (0x10000 - gain) >> 0x10) + (0x10000 - gain) * uStack_8;
  if (0xffff7fff < uStack_8) {
    uStack_8 = 0xffff7fff;
  }
  *rest = (ushort)uStack_8;
  uVar1 = (uStack_8 + 0x8000 >> 0x10) + 0x8000;
  sVar2 = (short)uVar1;
  if ((uVar1 & 0xffff) < 0x8000) {
    *value = sVar2;
  }
  else {
    *value = sVar2;
  }
  return;
}

/* ---- get_block_voltages_raw at 0x56270, called by: filter_block_voltages */
/* [verified]  */

void get_block_voltages_raw(int param_1,undefined1 *param_2,undefined1 *param_3)

{
  undefined1 uVar1;
  byte bStack_8;
  int iStack_4;
  
  lock_shared_data();
  if (block_count < 0x15) {
    iStack_4 = (int)block_count;
  }
  else {
    iStack_4 = 0x14;
  }
  for (bStack_8 = 0; (int)(uint)bStack_8 < iStack_4; bStack_8 = bStack_8 + 1) {
    *(ushort *)((uint)bStack_8 * 2 + param_1) = block_v_raw[bStack_8];
  }
  uVar1 = FUN_00055810(DAT_00807fee,DAT_00807fef);
  *param_3 = uVar1;
  DAT_00807fef = *param_3;
  *param_2 = 0;
  unlock_shared_data();
  return;
}

/* ---- can_receive at 0x566f0, called by: FUN_0005aab4 */
/* [verified]  */

undefined1 can_receive(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined1 uStack_8;
  
  cVar1 = can_receive_route(param_1);
  if (cVar1 == '\x01') {
    uStack_8 = FUN_0004e654(param_1,param_2,param_3);
  }
  else if (cVar1 == '\x02') {
    uStack_8 = FUN_000567e0(param_1,param_2,param_3);
  }
  else {
    uStack_8 = 0xff;
  }
  return uStack_8;
}

/* ---- can_send at 0x56764, called by: can_tx_0x111, can_tx_0x115_to_mcm, can_tx_0x141, can_tx_0x169, can_tx_0x179, can_tx_0x17d_to_mcm, can_tx_0x231, can_tx_0x261, can_tx_0x307, can_tx_0x318_to_mcm */
/* [verified] routes a frame: 1 = I-CAN, 2 = motor ECU over SIO2, 3 = both */

void can_send(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  
  cVar1 = can_send_route(param_1);
  if (cVar1 == '\x01') {
    send_i_can(param_1,param_2,param_3);
  }
  else if (cVar1 == '\x02') {
    send_to_mcm_buffer(param_1,param_2,param_3);
  }
  else if (cVar1 == '\x03') {
    send_to_mcm_buffer(param_1,param_2,param_3);
    send_i_can(param_1,param_2,param_3);
  }
  return;
}

/* ---- send_to_mcm_buffer at 0x56880, called by: can_send */
/* [verified]  */

void send_to_mcm_buffer(undefined4 param_1,int param_2,int param_3)

{
  byte bVar2;
  int iVar1;
  int iStack_c;
  
  bVar2 = FUN_000515c8(param_1);
  iVar1 = min((uint)bVar2,0x28);
  if (8 < param_2) {
    param_2 = 8;
  }
  for (iStack_c = 0; iStack_c < param_2; iStack_c = iStack_c + 1) {
    to_mcm_frames[iVar1 + iStack_c] = *(byte *)(iStack_c + param_3);
  }
  return;
}

/* ---- dtc_active at 0x569d0, called by: FUN_00016e08, FUN_00017090, FUN_0001adec, FUN_000204e4, filter_block_voltages, get_dc_link_voltage, pack_voltage_min_max, read_temperature_sensors */
/* [verified]  */

int dtc_active(int param_1)

{
  return (int)dtc_active_flags[param_1];
}

/* ---- get_0x115_mode at 0x569e8, called by: get_ima_mode */
/* [verified]  */

void get_0x115_mode(byte *param_1,byte *param_2)

{
  *param_1 = rx115_mode;
  *param_2 = rx115_status;
  return;
}

/* ---- get_0x115_torque_request at 0x56a00, called by: get_torque_request */
/* [verified]  */

void get_0x115_torque_request(short *param_1,byte *param_2)

{
  *param_1 = rx115_torque_request;
  *param_2 = rx115_status;
  return;
}

/* ---- set_0x166_sustained_discharge_limit at 0x56b64, called by: limits_to_can */
/* [verified]  */

void set_0x166_sustained_discharge_limit(ushort param_1)

{
  tx166_sustained_discharge = param_1;
  return;
}

/* ---- set_0x169_battery_power at 0x56b88, called by: calc_battery_power */
/* [verified]  */

void set_0x169_battery_power(ushort param_1)

{
  tx169_power = param_1;
  return;
}

/* ---- set_0x169_charge_target at 0x56b94, called by: limits_to_can */
/* [verified]  */

void set_0x169_charge_target(ushort param_1)

{
  tx169_charge_target = param_1;
  return;
}

/* ---- set_0x169_discharge_target at 0x56ba0, called by: limits_to_can */
/* [verified]  */

void set_0x169_discharge_target(ushort param_1)

{
  tx169_discharge_target = param_1;
  return;
}

/* ---- set_0x179_charge_limit at 0x56be8, called by: limits_to_can */
/* [verified]  */

void set_0x179_charge_limit(ushort param_1)

{
  tx179_charge_limit = param_1;
  return;
}

/* ---- set_0x179_discharge_limit at 0x56bf4, called by: limits_to_can */
/* [verified]  */

void set_0x179_discharge_limit(ushort param_1)

{
  tx179_discharge_limit = param_1;
  return;
}

/* ---- set_battery_state at 0x56c00, called by: battery_state_machine */
/* [verified] to 0x179 B5 */

void set_battery_state(byte param_1)

{
  tx179_state = param_1;
  return;
}

/* ---- set_0x231_soc at 0x56c60, called by: soc_inputs_10ms */
/* [verified]  */

void set_0x231_soc(short param_1)

{
  tx231_soc = param_1;
  return;
}

/* ---- set_0x231_dcdc_power at 0x56c6c, called by: dcdc_power_estimate */
/* [verified]  */

void set_0x231_dcdc_power(ushort param_1)

{
  tx231_dcdc_power = param_1;
  return;
}

/* ---- set_0x261_torque_max at 0x56cd8, called by: torque_limits_to_can */
/* [verified]  */

void set_0x261_torque_max(ushort param_1)

{
  tx261_torque_max = param_1;
  return;
}

/* ---- set_0x261_torque_min at 0x56ce4, called by: torque_limits_to_can */
/* [verified]  */

void set_0x261_torque_min(ushort param_1)

{
  tx261_torque_min = param_1;
  return;
}

/* ---- set_0x307_temperature at 0x56cfc, called by: battery_temperature_min_max */
/* [verified]  */

void set_0x307_temperature(short param_1)

{
  tx307_temperature = param_1;
  return;
}

/* ---- set_0x307_usable_soc_width at 0x56d14, called by: soc_inputs_10ms */
/* [verified]  */

void set_0x307_usable_soc_width(short param_1)

{
  tx307_usable_soc_width = param_1;
  return;
}

/* ---- set_0x307_soc at 0x56d20, called by: soc_inputs_10ms */
/* [verified]  */

void set_0x307_soc(ushort param_1)

{
  tx307_soc = param_1;
  return;
}

/* ---- block_voltages_receive at 0x580c8, called by: sensor_inputs_10ms */
/* [verified] frame from the isolated high-voltage chip */

void block_voltages_receive(void)

{
  char cVar1;
  undefined1 uVar2;
  
  cVar1 = FUN_00058050();
  uVar2 = sio0_read_frame(block_v_frame);
  FUN_000581b0((int)cVar1,uVar2);
  block_voltages_plausibility();
  if ((DAT_00808022 == 8) || (DAT_00808023 == 8)) {
    DAT_00807fee = 8;
  }
  else if ((DAT_00808022 == 4) || (DAT_00808023 == 4)) {
    DAT_00807fee = 4;
  }
  else if ((DAT_00808022 == 2) || (DAT_00808023 == 2)) {
    DAT_00807fee = 2;
  }
  else if (((DAT_00808022 & 0xf) == 1) && ((DAT_00808023 & 0xf) == 1)) {
    DAT_00807fee = 1;
  }
  else {
    DAT_00807fee = 0;
  }
  return;
}

/* ---- block_voltages_decode at 0x58424, called by: FUN_000581b0 */
/* [verified] raw = b[n]*16 + b[n+1], one 12-bit value per block of 12 cells, 0.01 V */

void block_voltages_decode(void)

{
  int iVar1;
  byte bStack_4;
  
  DAT_00807b82 = (ushort)block_v_frame[1] * 0x1e;
  lock_shared_data();
  for (bStack_4 = 0; ((int)(uint)bStack_4 < (int)block_count && (bStack_4 < 0x14));
      bStack_4 = bStack_4 + 1) {
    iVar1 = min((char)block_order[bStack_4] * 2 + 2,0x16);
    block_v_raw[bStack_4] =
         (ushort)block_v_frame[(char)iVar1] * 0x10 + (ushort)block_v_frame[(char)iVar1 + 1];
  }
  unlock_shared_data();
  return;
}

/* ---- block_voltages_plausibility at 0x584d0, called by: block_voltages_receive */
/* [verified]  */

void block_voltages_plausibility(void)

{
  byte bVar1;
  char cVar2;
  
  bVar1 = DAT_00808023;
  if (DAT_00808023 == 2) {
    if ((DAT_00808022 & 0xf) == 1) {
      DAT_00808023 = 0;
      return;
    }
    return;
  }
  if (DAT_00808023 < 2) {
    if (DAT_00808023 == 0) {
      if ((DAT_00808022 & 0xf) == 1) {
        DAT_00808023 = 1;
        DAT_008083a8 = cal_15110;
        return;
      }
      if (DAT_00808022 == 0) {
        return;
      }
      DAT_00808023 = 2;
      return;
    }
    if (DAT_00808023 == 1) {
LAB_00058528:
      if ((DAT_00808022 & 0xf) != 1) {
        DAT_00808023 = 2;
        return;
      }
      cVar2 = block_voltages_spread_check();
      if (cVar2 == '\x04') {
        DAT_00808023 = 4;
        DAT_008083a8 = cal_1510e;
        return;
      }
      if (cVar2 == '\x02') {
        DAT_00808023 = bVar1;
        DAT_008083a8 = cal_15110;
        return;
      }
      if (bVar1 == 0x11) {
        DAT_00808023 = bVar1;
        return;
      }
      if (DAT_008083a8 == 0) {
        dtc_pass(0x11);
        DAT_00808023 = 0x11;
        return;
      }
      DAT_00808023 = bVar1;
      return;
    }
  }
  else {
    if (DAT_00808023 == 8) {
      return;
    }
    if (DAT_00808023 < 8) {
      if (DAT_00808023 == 4) {
        if ((DAT_00808022 & 0xf) != 1) {
          DAT_00808023 = 2;
          return;
        }
        cVar2 = block_voltages_spread_check();
        if (cVar2 != '\x04') {
          DAT_00808023 = 1;
          DAT_008083a8 = cal_15110;
          return;
        }
        if (DAT_008083a8 == 0) {
          dtc_fail(0x11);
          DAT_00808023 = 8;
          return;
        }
        DAT_00808023 = bVar1;
        return;
      }
    }
    else if (DAT_00808023 == 0x11) goto LAB_00058528;
  }
  DAT_00808023 = 0;
  return;
}

/* ---- block_voltages_spread_check at 0x586b0, called by: block_voltages_plausibility */
/* [verified]  */

undefined1 block_voltages_spread_check(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uStack_14;
  int iStack_c;
  
  DAT_00807b86 = block_v_raw[0];
  DAT_00807b88 = block_v_raw[0];
  for (iStack_c = 1; (iStack_c < block_count && (iStack_c < 0x14)); iStack_c = iStack_c + 1) {
    uVar1 = block_v_raw[iStack_c];
    uVar2 = uVar1;
    if (((short)uVar1 <= (short)DAT_00807b86) &&
       (uVar2 = DAT_00807b86, (short)uVar1 < (short)DAT_00807b88)) {
      DAT_00807b88 = uVar1;
    }
    DAT_00807b86 = uVar2;
  }
  FUN_000587b0();
  if (DAT_00807b84 < cal_1511c) {
    uStack_14 = 2;
  }
  else if ((int)cal_1511a < (int)(short)DAT_00807b86 - (int)(short)DAT_00807b88) {
    uStack_14 = 4;
  }
  else {
    uStack_14 = 1;
  }
  return uStack_14;
}

/* ---- dtc_fail at 0x59cf0, called by: FUN_0001680c, FUN_0001683c, FUN_00016e08, FUN_00017554, FUN_00017690, FUN_000187e4, FUN_0001ce50, FUN_0001d18c, FUN_0004ee84, FUN_0004f6a8, FUN_0004fcc0, FUN_0004ff20 and 24 more */
/* [verified] marks fault n */

void dtc_fail(uint param_1)

{
  byte bVar1;
  byte bVar2;
  byte bStack_10;
  
  if (param_1 != 0xff) {
    bVar1 = dtc_state[param_1 * 4];
    bStack_10 = dtc_state[param_1 * 4 + 2];
    DAT_00807e47 = bVar1;
    FUN_0004f204(0);
    dtc_active_flags[param_1] = 1;
    (&DAT_00808187)[param_1] = 0;
    if (param_1 < 0x34) {
      bVar2 = (&DAT_00807aab)[param_1 * 2];
      (&DAT_0080820a)[bVar2] = 1;
      (&DAT_008081d5)[bVar2] = 0;
    }
    if (DAT_00808209 == '\0') {
      FUN_0004f200();
      DAT_00808209 = '\x01';
      DAT_0080823e = bVar1;
    }
    bStack_10 = bStack_10 | DAT_00807fec;
    if (bStack_10 == 3) {
      bStack_10 = 2;
    }
    DAT_00807fec = bStack_10;
    FUN_0004f210();
  }
  return;
}

/* ---- dtc_pass at 0x5a63c, called by: FUN_000162dc, FUN_0001680c, FUN_00016e08, FUN_00017554, FUN_00017690, FUN_000187e4, FUN_0001ce50, FUN_0001d18c, FUN_0004ee84, FUN_0004f6a8, FUN_0004fcc0, FUN_0004ff20 and 23 more */
/* [verified] clears fault n */

void dtc_pass(int param_1)

{
  byte bVar1;
  byte bVar2;
  byte bStack_10;
  byte bStack_c;
  
  if ((param_1 != 0xff) &&
     (bVar2 = (&DAT_00807aab)[param_1 * 2],
     ((&DAT_00808187)[param_1] == '\0' && (&DAT_008081d5)[bVar2] == '\0') &&
     (&DAT_0080820a)[bVar2] == '\0')) {
    (&DAT_00808187)[param_1] = 1;
    bVar1 = dtc_state[param_1 * 4];
    bStack_c = 1;
    FUN_0004f204(0);
    for (bStack_10 = 0; bStack_10 < 0x34; bStack_10 = bStack_10 + 1) {
      if (dtc_state[(uint)bStack_10 * 4] == bVar1) {
        bStack_c = (&DAT_00808187)[bStack_10] & bStack_c;
      }
    }
    if (bStack_c != 0) {
      (&DAT_008081d5)[bVar2] = bStack_c;
    }
    FUN_0004f210();
  }
  return;
}

/* ---- can_rx_check_inf at 0x5ac70, called by: FUN_000535d4, FUN_00053850 */
/* [inferred] DLC, checksum, counter and time-out of one frame, returns its status */

undefined1
can_rx_check_inf(undefined4 param_1,int param_2,int param_3,int param_4,char param_5,char param_6)

{
  char cVar1;
  undefined1 uVar2;
  char cStack_8;
  byte bStack_4;
  
  if (param_4 == 0) {
    bStack_4 = 0x11;
    goto LAB_0005b1c4;
  }
  bStack_4 = (&DAT_00807f5a)[param_2];
  if (param_5 == '\0') {
    cStack_8 = (&DAT_00807f78)[param_3];
  }
  else {
    cStack_8 = '\x05';
  }
  if (bStack_4 == 4) {
    if (cStack_8 == '\x01') {
      if (param_6 == '\0') {
        cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
        if (cVar1 == '\0') {
          FUN_0005b4e0(param_2,1,param_3);
          *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
          *(undefined2 *)(&DAT_00808404 + param_2 * 2) = 0;
          *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
          bStack_4 = 1;
        }
        else if (cVar1 == '\x01') {
          if (*(short *)(&DAT_000151fc + param_2 * 2) <= *(short *)(&DAT_00808420 + param_2 * 2)) {
            (&DAT_00807f68)[param_2] = 1;
            bStack_4 = 8;
          }
        }
        else {
          *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
          *(short *)(&DAT_00807bf6 + param_2 * 2) = *(short *)(&DAT_00807bf6 + param_2 * 2) + 1;
          if (cVar1 == '\x03') {
            if (*(ushort *)(&DAT_0001526c + param_2 * 2) <= *(ushort *)(&DAT_00807bf6 + param_2 * 2)
               ) {
              (&DAT_00807f68)[param_2] = 3;
              bStack_4 = 8;
            }
          }
          else if (*(ushort *)(&DAT_000152a4 + param_2 * 2) <=
                   *(ushort *)(&DAT_00807bf6 + param_2 * 2)) {
            (&DAT_00807f68)[param_2] = 2;
            bStack_4 = 8;
          }
        }
      }
      else {
        (&DAT_00807f68)[param_2] = 4;
        bStack_4 = 8;
      }
    }
    else {
      bStack_4 = 0x61;
    }
    goto LAB_0005b1c4;
  }
  if (bStack_4 < 4) {
    if (bStack_4 == 1) {
LAB_0005acd0:
      if (cStack_8 == '\x01') {
        if (param_6 == '\0') {
          cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
          if (cVar1 == '\0') {
            FUN_0005b4e0(param_2,1,param_3);
            *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
            *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
            if (*(short *)(&DAT_00808404 + param_2 * 2) < *(short *)(&DAT_00015250 + param_2 * 2)) {
              bStack_4 = 1;
            }
            else {
              bStack_4 = 0x11;
            }
          }
          else if (cVar1 == '\x01') {
            if (*(short *)(&DAT_00015218 + param_2 * 2) <= *(short *)(&DAT_00808420 + param_2 * 2))
            {
              bStack_4 = 4;
            }
          }
          else {
            *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
            *(short *)(&DAT_00807bf6 + param_2 * 2) = *(short *)(&DAT_00807bf6 + param_2 * 2) + 1;
            if (*(ushort *)(&DAT_00015288 + param_2 * 2) <= *(ushort *)(&DAT_00807bf6 + param_2 * 2)
               ) {
              bStack_4 = 4;
            }
          }
        }
        else {
          bStack_4 = 4;
        }
      }
      else {
        bStack_4 = 0x61;
      }
      goto LAB_0005b1c4;
    }
    if (bStack_4 == 2) {
      if (cStack_8 == '\x01') {
        *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
        bStack_4 = 0;
      }
      else if ((cStack_8 == '\x02') &&
              (cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4), cVar1 == '\0')) {
        FUN_0005b4e0(param_2,1,param_3);
      }
      goto LAB_0005b1c4;
    }
  }
  else {
    if (bStack_4 == 0x11) goto LAB_0005acd0;
    if (bStack_4 < 0x11) {
      if (bStack_4 == 8) {
        FUN_0005b4e0(param_2,0,param_3);
        goto LAB_0005b1c4;
      }
    }
    else if (bStack_4 == 0x61) {
      if (cStack_8 == '\x01') {
        *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
        bStack_4 = 0;
      }
      else if (cStack_8 == '\x04') {
        bStack_4 = 0x61;
      }
      else if (cStack_8 == '\x05') {
        bStack_4 = 2;
      }
      else if (cStack_8 == '\x06') {
        cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
        if (cVar1 == '\0') {
          *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
          FUN_0005b4e0(param_2,1,param_3);
        }
        else if (*(short *)(&DAT_000151fc + param_2 * 2) <= *(short *)(&DAT_00808420 + param_2 * 2))
        {
          FUN_0005b4e0(param_2,0,param_3);
          bStack_4 = 2;
        }
      }
      else {
        FUN_0005b4e0(param_2,0,param_3);
        bStack_4 = 2;
      }
      goto LAB_0005b1c4;
    }
  }
  cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
  if (cVar1 == '\0') {
    FUN_0005b4e0(param_2,1,param_3);
    *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
    *(undefined2 *)(&DAT_00808404 + param_2 * 2) = 0;
    *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
    bStack_4 = 1;
  }
  else if (*(short *)(&DAT_00808420 + param_2 * 2) < *(short *)(&DAT_00015234 + param_2 * 2)) {
    bStack_4 = 0;
  }
  else {
    *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
    *(undefined2 *)(&DAT_00808404 + param_2 * 2) = 0;
    *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
    bStack_4 = 1;
  }
LAB_0005b1c4:
  (&DAT_00807f5a)[param_2] = bStack_4;
  uVar2 = FUN_00055810(bStack_4 & 0xf,(&DAT_0080834a)[param_2]);
  (&DAT_0080834a)[param_2] = uVar2;
  return uVar2;
}

/* ---- mul_div at 0x5cbe4, called by: FUN_00015874, FUN_00017ec0, FUN_00018540, FUN_00019350, FUN_0001967c, FUN_000199c4, FUN_00019f54, FUN_00028ba0, FUN_0002a620, FUN_0002ccd8, FUN_000302ec, FUN_000432cc and 23 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] a * b / c with a 64-bit middle, saturated */

int mul_div(int a,int b,int c)

{
  longlong lVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  char cVar12;
  
  uVar11 = 0;
  if (a < 0) {
    a = -a;
    uVar11 = 0xffffffff;
  }
  if (b < 0) {
    b = -b;
    uVar11 = ~uVar11;
  }
  cVar12 = a == 0x80000000;
  if ((bool)cVar12) {
    a = 0x7fffffff;
  }
  if (b == 0x80000000) {
    b = 0x7fffffff;
    cVar12 = cVar12 + '\x04';
    if (cVar12 == '\x05') {
      uVar6 = 0x40000000;
      uVar5 = 0;
      goto LAB_0005cc8c;
    }
  }
  lVar1 = (longlong)a * (longlong)(b >> 0x10) * 0x100;
  uVar9 = (uint)((ulonglong)lVar1 >> 8);
  lVar1 = (((CONCAT44((int)(lVar1 >> 0x28) << 8 | uVar9 >> 0x18,uVar9 << 8) << 8) >> 8) +
          (longlong)a * (longlong)(short)((ushort)((uint)b >> 8) & 0xff)) * 0x100;
  uVar5 = (uint)((ulonglong)lVar1 >> 8);
  uVar6 = uVar5 * 0x100;
  lVar2 = (longlong)a * (longlong)(short)((ushort)b & 0xff) * 0x100;
  uVar8 = (uint)((ulonglong)lVar2 >> 8);
  uVar9 = uVar8 + uVar6;
  uVar6 = (int)(lVar2 >> 0x28) + ((int)(lVar1 >> 0x28) << 8 | uVar5 >> 0x18) +
          (uint)CARRY4(uVar8,uVar6);
  if (cVar12 == '\x01') {
    uVar6 = uVar6 + CARRY4(uVar9,b);
    uVar5 = uVar9 + b;
  }
  else {
    uVar5 = uVar9;
    if (cVar12 == '\x04') {
      uVar5 = uVar9 + a;
      uVar6 = uVar6 + CARRY4(uVar9,a);
    }
  }
LAB_0005cc8c:
  if ((c == 1) || (c == 0)) {
    uVar9 = uVar5;
    uVar10 = uVar6;
  }
  else {
    if (c < 0) {
      c = -c;
      uVar11 = ~uVar11;
    }
    uVar10 = 0;
    uVar9 = 0;
    uVar8 = 0;
    iVar7 = 0x40;
    do {
      uVar3 = uVar9 & 0x80000000;
      uVar9 = uVar9 * 2;
      uVar4 = uVar10 & 0x80000000;
      uVar10 = uVar10 << 1 | (uint)(uVar3 != 0);
      uVar3 = uVar5 & 0x80000000;
      uVar5 = uVar5 << 1 | (uint)(uVar4 != 0);
      uVar4 = uVar6 & 0x80000000;
      uVar6 = uVar6 << 1 | (uint)(uVar3 != 0);
      uVar8 = uVar8 << 1 | (uint)(uVar4 != 0);
      if ((uint)c <= uVar8) {
        uVar9 = uVar9 + 1;
        uVar8 = uVar8 - c;
      }
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  if (uVar10 == 0) {
    if (uVar11 == 0) {
      if ((int)uVar9 < 0) {
        uVar9 = 0x7fffffff;
      }
    }
    else if (uVar9 != 0x80000000) {
      if ((int)uVar9 < 0) {
        uVar9 = 0x80000000;
      }
      else {
        uVar9 = -uVar9;
      }
    }
  }
  else if (uVar11 == 0) {
    uVar9 = 0x7fffffff;
  }
  else {
    uVar9 = 0x80000000;
  }
  return uVar9;
}

/* ---- add_sat_s32 at 0x5ce14, called by: FUN_00015548, FUN_00021f9c, FUN_000220fc, FUN_0002a620, FUN_000302ec, FUN_00038138, FUN_0004ec1c, FUN_00051fac, charge_state_check_inf, low_voltage_cutoff_flag_inf, soc_coulomb_count, soc_low_correction_inf and 2 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int add_sat_s32(int a,int b)

{
  int iVar1;
  
  iVar1 = a + b;
  if (SCARRY4(a,b)) {
    if (b < 1) {
      iVar1 = -0x80000000;
    }
    else {
      iVar1 = 0x7fffffff;
    }
  }
  return iVar1;
}

/* ---- split_u16 at 0x5ce84, called by: FUN_00022d80, FUN_00032084, FUN_00032160, FUN_00032464, FUN_000336d8, FUN_00033994, FUN_0003406c, FUN_00034330, FUN_00034b00, FUN_00034ba8, FUN_00034e5c, FUN_00036f50 and 27 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] big-endian: returns the high byte, stores the low byte */

uint split_u16(uint value,byte *low)

{
  *low = (byte)value;
  return (value & 0xff00) >> 8;
}

/* ---- add_sat_u32 at 0x5ce98, called by: FUN_00022078, FUN_000220fc, FUN_00057d18, FUN_00057e64 */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

uint add_sat_u32(uint a,uint b)

{
  uint uVar1;
  
  uVar1 = a + b;
  if (CARRY4(a,b)) {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* ---- pack_bits8 at 0x5d848, called by: FUN_00033994, FUN_00034330, FUN_000346ec, FUN_000397d0, FUN_000398e0, FUN_000399f0, FUN_00039ba0, FUN_00039cc0, FUN_00039d8c, FUN_00059058, FUN_000591a0, build_0x166 and 6 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

byte pack_bits8(int param_1,int param_2,int param_3,int param_4,char param_5,char param_6,
               char param_7,char param_8)

{
  byte bStack_1;
  
  bStack_1 = 0;
  if (param_1 != 0) {
    bStack_1 = 0x80;
  }
  if (param_2 != 0) {
    bStack_1 = bStack_1 | 0x40;
  }
  if (param_3 != 0) {
    bStack_1 = bStack_1 | 0x20;
  }
  if (param_4 != 0) {
    bStack_1 = bStack_1 | 0x10;
  }
  if (param_5 != '\0') {
    bStack_1 = bStack_1 | 8;
  }
  if (param_6 != '\0') {
    bStack_1 = bStack_1 | 4;
  }
  if (param_7 != '\0') {
    bStack_1 = bStack_1 | 2;
  }
  if (param_8 != '\0') {
    bStack_1 = bStack_1 | 1;
  }
  return bStack_1;
}

/* ---- lock_shared_data at 0x5d8ec, called by: FUN_00035d5c, FUN_0003624c, FUN_00036260, FUN_0003647c, FUN_00036bc8, FUN_00037d08, FUN_0004f204, FUN_00055fc0, FUN_00055fec, FUN_00056018, FUN_00056044, FUN_00056070 and 11 more */
/* [verified]  */

void lock_shared_data(void)

{
  undefined4 uVar1;
  
  if (DAT_00809774 == '\0') {
    uVar1 = set_interrupt_mask(0);
    FUN_0005d954();
    set_interrupt_mask(uVar1);
  }
  return;
}

/* ---- unlock_shared_data at 0x5d920, called by: FUN_00035d5c, FUN_0003624c, FUN_00036260, FUN_0003647c, FUN_00036bc8, FUN_00037d08, FUN_0004f210, FUN_00055fc0, FUN_00055fec, FUN_00056018, FUN_00056044, FUN_00056070 and 11 more */
/* [verified]  */

void unlock_shared_data(void)

{
  undefined4 uVar1;
  
  if (DAT_00809774 == '\0') {
    uVar1 = set_interrupt_mask(0);
    FUN_0005da00();
    set_interrupt_mask(uVar1);
  }
  return;
}

/* ---- lookup_1d at 0x5dadc, called by: FUN_00017b7c, FUN_00017d48, FUN_00017ec0, FUN_00018540, FUN_00018c34, FUN_0001a168, FUN_0001a358, FUN_0001a4d4, FUN_0001d18c, FUN_0002a34c, FUN_0002a3f4, FUN_0002a994 and 18 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] linear interpolation, held at the ends */

int lookup_1d(map1d *map,int x)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  short *psVar4;
  char *pcVar5;
  ushort *puVar6;
  uint uVar7;
  uint uStack_28;
  uint uStack_24;
  uint uStack_10;
  uint uStack_c;
  int iStack_8;
  
  if ((char)map->nx < '\x01') {
    return x;
  }
  bVar1 = map->type_x;
  if (bVar1 == 1) {
    pbVar3 = map->x;
    if ((int)(uint)*pbVar3 < x) {
      if (x < (int)(uint)pbVar3[(char)map->nx + -1]) {
        iStack_8 = (int)(char)map->nx;
        do {
          iVar2 = iStack_8;
          iStack_8 = iVar2 + -1;
          if (iStack_8 < 1) break;
        } while (x < (int)(uint)pbVar3[iStack_8]);
        uStack_c = (uint)pbVar3[iStack_8];
        uStack_10 = (uint)pbVar3[iVar2];
      }
      else {
        iStack_8 = (char)map->nx + -1;
      }
    }
    else {
      iStack_8 = -1;
    }
  }
  else if (bVar1 == 2) {
    puVar6 = map->x;
    if ((int)(uint)*puVar6 < x) {
      if (x < (int)(uint)puVar6[(char)map->nx + -1]) {
        iStack_8 = (int)(char)map->nx;
        do {
          iVar2 = iStack_8;
          iStack_8 = iVar2 + -1;
          if (iStack_8 < 1) break;
        } while (x < (int)(uint)puVar6[iStack_8]);
        uStack_c = (uint)puVar6[iStack_8];
        uStack_10 = (uint)puVar6[iVar2];
      }
      else {
        iStack_8 = (char)map->nx + -1;
      }
    }
    else {
      iStack_8 = -1;
    }
  }
  else if (bVar1 == 0x65) {
    pcVar5 = map->x;
    if (*pcVar5 < x) {
      if (x < pcVar5[(char)map->nx + -1]) {
        iStack_8 = (int)(char)map->nx;
        do {
          iVar2 = iStack_8;
          iStack_8 = iVar2 + -1;
          if (iStack_8 < 1) break;
        } while (x < pcVar5[iStack_8]);
        uStack_c = (uint)pcVar5[iStack_8];
        uStack_10 = (uint)pcVar5[iVar2];
      }
      else {
        iStack_8 = (char)map->nx + -1;
      }
    }
    else {
      iStack_8 = -1;
    }
  }
  else {
    if (bVar1 != 0x66) {
      return x;
    }
    psVar4 = map->x;
    if (*psVar4 < x) {
      if (x < psVar4[(char)map->nx + -1]) {
        iStack_8 = (int)(char)map->nx;
        do {
          iVar2 = iStack_8;
          iStack_8 = iVar2 + -1;
          if (iStack_8 < 1) break;
        } while (x < psVar4[iStack_8]);
        uStack_c = (uint)psVar4[iStack_8];
        uStack_10 = (uint)psVar4[iVar2];
      }
      else {
        iStack_8 = (char)map->nx + -1;
      }
    }
    else {
      iStack_8 = -1;
    }
  }
  bVar1 = map->type_y;
  if (bVar1 == 3) {
    pbVar3 = map->y;
    if (iStack_8 < 0) {
      return (uint)*pbVar3 << 8;
    }
    if (iStack_8 == (char)map->nx + -1) {
      return (uint)pbVar3[(char)map->nx + -1] << 8;
    }
    uStack_24 = (uint)pbVar3[iStack_8] << 8;
    uStack_28 = (uint)pbVar3[iStack_8 + 1] << 8;
  }
  else if ((char)bVar1 < '\x03') {
    if (bVar1 == 1) {
      pbVar3 = map->y;
      if (iStack_8 < 0) {
        return (uint)*pbVar3;
      }
      if (iStack_8 == (char)map->nx + -1) {
        return (uint)pbVar3[(char)map->nx + -1];
      }
      uStack_24 = (uint)pbVar3[iStack_8];
      uStack_28 = (uint)pbVar3[iStack_8 + 1];
    }
    else {
      if (bVar1 != 2) {
        return x;
      }
      puVar6 = map->y;
      if (iStack_8 < 0) {
        return (uint)*puVar6;
      }
      if (iStack_8 == (char)map->nx + -1) {
        return (uint)puVar6[(char)map->nx + -1];
      }
      uStack_24 = (uint)puVar6[iStack_8];
      uStack_28 = (uint)puVar6[iStack_8 + 1];
    }
  }
  else if (bVar1 == 0x66) {
    psVar4 = map->y;
    if (iStack_8 < 0) {
      return (int)*psVar4;
    }
    if (iStack_8 == (char)map->nx + -1) {
      return (int)psVar4[(char)map->nx + -1];
    }
    uStack_24 = (uint)psVar4[iStack_8];
    uStack_28 = (uint)psVar4[iStack_8 + 1];
  }
  else if ((char)bVar1 < 'f') {
    if (bVar1 != 0x65) {
      return x;
    }
    pcVar5 = map->y;
    if (iStack_8 < 0) {
      return (int)*pcVar5;
    }
    if (iStack_8 == (char)map->nx + -1) {
      return (int)pcVar5[(char)map->nx + -1];
    }
    uStack_24 = (uint)pcVar5[iStack_8];
    uStack_28 = (uint)pcVar5[iStack_8 + 1];
  }
  else {
    if (bVar1 != 0x67) {
      return x;
    }
    pcVar5 = map->y;
    if (iStack_8 < 0) {
      return (int)*pcVar5 << 8;
    }
    if (iStack_8 == (char)map->nx + -1) {
      return (int)pcVar5[(char)map->nx + -1] << 8;
    }
    uStack_24 = (int)pcVar5[iStack_8] << 8;
    uStack_28 = (int)pcVar5[iStack_8 + 1] << 8;
  }
  if ((int)uStack_24 < (int)uStack_28) {
    uVar7 = ((uStack_28 - uStack_24) * (x - uStack_c)) / (uStack_10 - uStack_c);
  }
  else {
    uVar7 = -(((uStack_24 - uStack_28) * (x - uStack_c)) / (uStack_10 - uStack_c));
  }
  return uVar7 + uStack_24;
}

/* ---- lookup_2d at 0x5e388, called by: FUN_0001a358, FUN_0001a4d4, FUN_0002a994, FUN_0002b054, battery_heat_estimate, block_voltage_lower_limit, block_voltage_upper_limit, charge_limit_maps, discharge_limit_low_block_voltage, discharge_limit_maps, regen_torque_at_mcm_limit, soc_block_check_inf and 8 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] bilinear interpolation, held at the ends */

int lookup_2d(map2d *map,int x,int y)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort *puVar4;
  int iVar5;
  void *pvVar6;
  uint uVar7;
  char *pcVar8;
  short *psVar9;
  byte *pbVar10;
  int local_74;
  int iStack_70;
  uint uStack_60;
  uint uStack_5c;
  uint uStack_58;
  uint uStack_54;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  uint uStack_30;
  int iStack_2c;
  uint uStack_18;
  int iStack_14;
  char cStack_c;
  char cStack_8;
  
  bVar1 = map->nx;
  cStack_8 = bVar1 - 1;
  bVar2 = map->ny;
  cStack_c = bVar2 - 1;
  bVar3 = map->type_x;
  if (bVar3 == 1) {
    pbVar10 = map->x;
    if (x < (int)(uint)pbVar10[cStack_8]) {
      if (x < (int)(uint)*pbVar10) {
        iStack_14 = 0;
        uStack_18 = 1;
        cStack_8 = '\0';
      }
      else {
        cStack_8 = bVar1 - 2;
        while ((cStack_8 != '\0' && (x < (int)(uint)pbVar10[cStack_8]))) {
          cStack_8 = cStack_8 + -1;
        }
        iStack_14 = x - (uint)pbVar10[cStack_8];
        uStack_18 = (uint)pbVar10[cStack_8 + 1] - (uint)pbVar10[cStack_8];
      }
    }
    else {
      iStack_14 = 0;
      uStack_18 = 1;
    }
  }
  else if (bVar3 == 2) {
    puVar4 = map->x;
    if (x < (int)(uint)puVar4[cStack_8]) {
      if (x < (int)(uint)*puVar4) {
        iStack_14 = 0;
        uStack_18 = 1;
        cStack_8 = '\0';
      }
      else {
        cStack_8 = bVar1 - 2;
        while ((cStack_8 != '\0' && (x < (int)(uint)puVar4[cStack_8]))) {
          cStack_8 = cStack_8 + -1;
        }
        iStack_14 = x - (uint)puVar4[cStack_8];
        uStack_18 = (uint)puVar4[cStack_8 + 1] - (uint)puVar4[cStack_8];
      }
    }
    else {
      iStack_14 = 0;
      uStack_18 = 1;
    }
  }
  else if (bVar3 == 0x65) {
    pcVar8 = map->x;
    if (x < pcVar8[cStack_8]) {
      if (x < *pcVar8) {
        iStack_14 = 0;
        uStack_18 = 1;
        cStack_8 = '\0';
      }
      else {
        cStack_8 = bVar1 - 2;
        while ((cStack_8 != '\0' && (x < pcVar8[cStack_8]))) {
          cStack_8 = cStack_8 + -1;
        }
        iStack_14 = x - pcVar8[cStack_8];
        uStack_18 = (int)pcVar8[cStack_8 + 1] - (int)pcVar8[cStack_8];
      }
    }
    else {
      iStack_14 = 0;
      uStack_18 = 1;
    }
  }
  else if (bVar3 == 0x66) {
    psVar9 = map->x;
    if (x < psVar9[cStack_8]) {
      if (x < *psVar9) {
        iStack_14 = 0;
        uStack_18 = 1;
        cStack_8 = '\0';
      }
      else {
        cStack_8 = bVar1 - 2;
        while ((cStack_8 != '\0' && (x < psVar9[cStack_8]))) {
          cStack_8 = cStack_8 + -1;
        }
        iStack_14 = x - psVar9[cStack_8];
        uStack_18 = (int)psVar9[cStack_8 + 1] - (int)psVar9[cStack_8];
      }
    }
    else {
      iStack_14 = 0;
      uStack_18 = 1;
    }
  }
  bVar3 = map->type_y;
  if (bVar3 == 1) {
    pbVar10 = map->y;
    if (y < (int)(uint)pbVar10[cStack_c]) {
      if (y < (int)(uint)*pbVar10) {
        iStack_2c = 0;
        uStack_30 = 1;
        cStack_c = '\0';
      }
      else {
        cStack_c = bVar2 - 2;
        while ((cStack_c != '\0' && (y < (int)(uint)pbVar10[cStack_c]))) {
          cStack_c = cStack_c + -1;
        }
        iStack_2c = y - (uint)pbVar10[cStack_c];
        uStack_30 = (uint)pbVar10[cStack_c + 1] - (uint)pbVar10[cStack_c];
      }
    }
    else {
      iStack_2c = 0;
      uStack_30 = 1;
    }
  }
  else if (bVar3 == 2) {
    puVar4 = map->y;
    if (y < (int)(uint)puVar4[cStack_c]) {
      if (y < (int)(uint)*puVar4) {
        iStack_2c = 0;
        uStack_30 = 1;
        cStack_c = '\0';
      }
      else {
        cStack_c = bVar2 - 2;
        while ((cStack_c != '\0' && (y < (int)(uint)puVar4[cStack_c]))) {
          cStack_c = cStack_c + -1;
        }
        iStack_2c = y - (uint)puVar4[cStack_c];
        uStack_30 = (uint)puVar4[cStack_c + 1] - (uint)puVar4[cStack_c];
      }
    }
    else {
      iStack_2c = 0;
      uStack_30 = 1;
    }
  }
  else if (bVar3 == 0x65) {
    pcVar8 = map->y;
    if (y < pcVar8[cStack_c]) {
      if (y < *pcVar8) {
        iStack_2c = 0;
        uStack_30 = 1;
        cStack_c = '\0';
      }
      else {
        cStack_c = bVar2 - 2;
        while ((cStack_c != '\0' && (y < pcVar8[cStack_c]))) {
          cStack_c = cStack_c + -1;
        }
        iStack_2c = y - pcVar8[cStack_c];
        uStack_30 = (int)pcVar8[cStack_c + 1] - (int)pcVar8[cStack_c];
      }
    }
    else {
      iStack_2c = 0;
      uStack_30 = 1;
    }
  }
  else if (bVar3 == 0x66) {
    psVar9 = map->y;
    if (y < psVar9[cStack_c]) {
      if (y < *psVar9) {
        iStack_2c = 0;
        uStack_30 = 1;
        cStack_c = '\0';
      }
      else {
        cStack_c = bVar2 - 2;
        while ((cStack_c != '\0' && (y < psVar9[cStack_c]))) {
          cStack_c = cStack_c + -1;
        }
        iStack_2c = y - psVar9[cStack_c];
        uStack_30 = (int)psVar9[cStack_c + 1] - (int)psVar9[cStack_c];
      }
    }
    else {
      iStack_2c = 0;
      uStack_30 = 1;
    }
  }
  iVar5 = (int)cStack_c * (int)(char)bVar1 + (int)cStack_8;
  if (iStack_14 == 0) {
    iStack_44 = iVar5;
  }
  else {
    iStack_44 = iVar5 + 1;
  }
  if (iStack_2c == 0) {
    iStack_4c = iStack_44;
    iStack_48 = iVar5;
  }
  else {
    iStack_48 = (char)bVar1 + iVar5;
    iStack_4c = (char)bVar1 + iStack_44;
  }
  bVar1 = map->type_z;
  if (bVar1 == 3) {
    pvVar6 = map->z;
    uStack_54 = (uint)*(byte *)(iVar5 + (int)pvVar6) << 8;
    uStack_58 = (uint)*(byte *)(iStack_44 + (int)pvVar6) << 8;
    uStack_5c = (uint)*(byte *)(iStack_48 + (int)pvVar6) << 8;
    uStack_60 = (uint)*(byte *)(iStack_4c + (int)pvVar6) << 8;
  }
  else if ((char)bVar1 < '\x03') {
    if (bVar1 == 1) {
      pvVar6 = map->z;
      uStack_54 = (uint)*(byte *)(iVar5 + (int)pvVar6);
      uStack_58 = (uint)*(byte *)(iStack_44 + (int)pvVar6);
      uStack_5c = (uint)*(byte *)(iStack_48 + (int)pvVar6);
      uStack_60 = (uint)*(byte *)(iStack_4c + (int)pvVar6);
    }
    else if (bVar1 == 2) {
      pvVar6 = map->z;
      uStack_54 = (uint)*(ushort *)(iVar5 * 2 + (int)pvVar6);
      uStack_58 = (uint)*(ushort *)(iStack_44 * 2 + (int)pvVar6);
      uStack_5c = (uint)*(ushort *)(iStack_48 * 2 + (int)pvVar6);
      uStack_60 = (uint)*(ushort *)(iStack_4c * 2 + (int)pvVar6);
    }
  }
  else if (bVar1 == 0x66) {
    pvVar6 = map->z;
    uStack_54 = (uint)*(short *)(iVar5 * 2 + (int)pvVar6);
    uStack_58 = (uint)*(short *)(iStack_44 * 2 + (int)pvVar6);
    uStack_5c = (uint)*(short *)(iStack_48 * 2 + (int)pvVar6);
    uStack_60 = (uint)*(short *)(iStack_4c * 2 + (int)pvVar6);
  }
  else if ((char)bVar1 < 'f') {
    if (bVar1 == 0x65) {
      pvVar6 = map->z;
      uStack_54 = (uint)*(char *)(iVar5 + (int)pvVar6);
      uStack_58 = (uint)*(char *)(iStack_44 + (int)pvVar6);
      uStack_5c = (uint)*(char *)(iStack_48 + (int)pvVar6);
      uStack_60 = (uint)*(char *)(iStack_4c + (int)pvVar6);
    }
  }
  else if (bVar1 == 0x67) {
    pvVar6 = map->z;
    uStack_54 = (int)*(char *)(iVar5 + (int)pvVar6) << 8;
    uStack_58 = (int)*(char *)(iStack_44 + (int)pvVar6) << 8;
    uStack_5c = (int)*(char *)(iStack_48 + (int)pvVar6) << 8;
    uStack_60 = (int)*(char *)(iStack_4c + (int)pvVar6) << 8;
  }
  if ((int)uStack_54 < (int)uStack_58) {
    uVar7 = ((uStack_58 - uStack_54) * iStack_14) / uStack_18;
  }
  else {
    uVar7 = -(((uStack_54 - uStack_58) * iStack_14) / uStack_18);
  }
  iStack_70 = uVar7 + uStack_54;
  if ((int)uStack_5c < (int)uStack_60) {
    uVar7 = ((uStack_60 - uStack_5c) * iStack_14) / uStack_18;
  }
  else {
    uVar7 = -(((uStack_5c - uStack_60) * iStack_14) / uStack_18);
  }
  local_74 = uVar7 + uStack_5c;
  if (iStack_70 < local_74) {
    uVar7 = (uint)((local_74 - iStack_70) * iStack_2c) / uStack_30;
  }
  else {
    uVar7 = -((uint)((iStack_70 - local_74) * iStack_2c) / uStack_30);
  }
  return uVar7 + iStack_70;
}

/* ---- abs_s16 at 0x5ef4c, called by: FUN_00018f2c, FUN_0001a168, FUN_00050468, FUN_00052934, FUN_00052bb0, battery_current_from_adc, voltage_vs_mcm_check */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int abs_s16(int x)

{
  if (x < -0x7fff) {
    x = 0x7fff;
  }
  else if (x < 0) {
    x = x * -0x10000 >> 0x10;
  }
  return x;
}

/* ---- abs_s32 at 0x5ef74, called by: FUN_00015ec8, FUN_000160c8, FUN_00016180, FUN_000162dc, FUN_0001a168, battery_current_range_compare, current_stuck_check, current_vs_mcm_check, torque_limits, voltage_vs_mcm_check */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int abs_s32(int x)

{
  if (x < -0x7fffffff) {
    x = 0x7fffffff;
  }
  else if (x < 0) {
    x = -x;
  }
  return x;
}

/* ---- sat_u16 at 0x5efa0, called by: FUN_00017ec0, FUN_00019350, FUN_0001967c, FUN_000199c4, FUN_00019f54, FUN_000220fc, FUN_0002a620, FUN_00032084, FUN_00032160, FUN_00032464, FUN_000336d8, FUN_00033994 and 14 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

uint sat_u16(int x)

{
  if (x < 0) {
    x = 0;
  }
  else if (0xffff < x) {
    x = 0xffff;
  }
  return x & 0xffff;
}

/* ---- sat_s16 at 0x5efc0, called by: FUN_00018540, FUN_00018c34, FUN_00018f2c, FUN_0001a168, FUN_0001d300, FUN_00022710, FUN_00027c98, FUN_00029e70, FUN_00029ecc, FUN_0002a620, FUN_000432cc, FUN_0004343c and 29 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int sat_s16(int x)

{
  if (x < -0x8000) {
    x = -0x8000;
  }
  else if (0x7fff < x) {
    x = 0x7fff;
  }
  return (int)(short)x;
}

/* ---- sat_0_32767 at 0x5efe8, called by: FUN_00015874, FUN_0001d18c, FUN_00022d80, FUN_0002a994, FUN_0002b054, FUN_00032084, FUN_00032160, FUN_00032464, FUN_00033630, FUN_000336d8, FUN_00033994, FUN_00033ebc and 48 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int sat_0_32767(int x)

{
  if (x < 0) {
    x = 0;
  }
  else if (0x7fff < x) {
    x = 0x7fff;
  }
  return (int)(short)x;
}

/* ---- sat_u8 at 0x5f008, called by: FUN_0001a358, FUN_000220fc, FUN_000336d8, FUN_00033994, FUN_00033ebc, FUN_0003406c, FUN_00034330, FUN_00035428, FUN_0003569c, FUN_000363f8, FUN_00037d94, FUN_00039264 and 9 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

uint sat_u8(int x)

{
  if (x < 0) {
    x = 0;
  }
  else if (0xff < x) {
    x = 0xff;
  }
  return x & 0xff;
}

/* ---- sat_s8 at 0x5f028, called by: FUN_00034330, FUN_0005ba0c, FUN_0005bdbc, did_2013 */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int sat_s8(int x)

{
  if (x < -0x80) {
    x = -0x80;
  }
  else if (0x7f < x) {
    x = 0x7f;
  }
  return (int)(char)x;
}

/* ---- sat_0_127 at 0x5f048, called by: FUN_00031ffc, can_tx_0x307 */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int sat_0_127(int x)

{
  if (x < 0) {
    x = 0;
  }
  else if (0x7f < x) {
    x = 0x7f;
  }
  return (int)(char)x;
}

/* ---- clamp at 0x5f064, called by: FUN_00018540, FUN_0001a168, FUN_0001a358, FUN_0005aab4, battery_heat_state, charge_limit_block_overvoltage, charge_limit_overheat, charge_limit_pack_overvoltage, charge_limit_peak_timer, charge_limit_peak_timer_unheated, dcdc_power_estimate, discharge_limit_block_imbalance and 10 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int clamp(int x,int lo,int hi)

{
  int local_4;
  
  if (lo < x) {
    if (x < hi) {
      local_4 = x;
    }
    else {
      local_4 = hi;
    }
  }
  else {
    local_4 = lo;
  }
  return local_4;
}

/* ---- min at 0x5f084, called by: FUN_00017ec0, FUN_000186e4, FUN_0001a358, FUN_00034330, FUN_00034e5c, FUN_000395b8, FUN_00039634, FUN_00053080, FUN_000532d0, FUN_00053358, FUN_00053e70, FUN_00053fbc and 20 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int min(int a,int b)

{
  int local_4;
  
  if (a < b) {
    local_4 = a;
  }
  else {
    local_4 = b;
  }
  return local_4;
}

/* ---- max at 0x5f09c, called by: FUN_00052934, FUN_00052bb0, charge_limit_combine, charge_limit_final, charge_limit_overvoltage */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int max(int a,int b)

{
  if (b < a) {
    b = a;
  }
  return b;
}

/* ---- interpolate at 0x5f0ac, called by: nothing found */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

int interpolate(int x0,int y0,int x1,int y1,int param_5)

{
  int iStack_4;
  
  if (param_5 < x0) {
    iStack_4 = y0;
  }
  else if (param_5 < x1) {
    iStack_4 = mul_div(y1 - y0,param_5 - x0,x1 - x0);
    iStack_4 = y0 + iStack_4;
  }
  else {
    iStack_4 = y1;
  }
  return iStack_4;
}

/* ---- low_pass_q8 at 0x5f114, called by: FUN_00015874, FUN_00018a34, FUN_0001967c, battery_heat_state, block_voltage_upper_limit, current_stuck_check, current_vs_mcm_check */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] old * (1 - gain/65536) + x * 256 * gain/65536 */

int low_pass_q8(int old_q8,int x,int gain)

{
  int iVar1;
  int iVar2;
  
  iVar1 = mul_div(x,gain,0x100);
  iVar2 = mul_div(old_q8,0x10000 - gain,0x10000);
  return iVar2 + iVar1;
}

/* ---- low_pass_u16 at 0x5f160, called by: FUN_00017d48, FUN_0002a994, FUN_0002b054, battery_fan_100ms, battery_heat_estimate */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] old + (x - old) * gain/65536, rest keeps the fraction */

ushort low_pass_u16(int old,ushort *rest,int x,int gain)

{
  int iVar1;
  ushort local_10;
  
  if (x < old) {
    iVar1 = (old * 0x10000 + (uint)*rest) - (uint)(ushort)((short)old - (short)x) * gain;
    local_10 = (ushort)((uint)iVar1 >> 0x10);
    *rest = (ushort)iVar1;
  }
  else {
    iVar1 = (uint)(ushort)((short)x - (short)old) * gain + old * 0x10000 + (uint)*rest;
    local_10 = (ushort)((uint)iVar1 >> 0x10);
    *rest = (ushort)iVar1;
  }
  return local_10;
}

/* ---- low_pass_s16 at 0x5f1e8, called by: FUN_00018f2c, FUN_000199c4, FUN_0001cb98, battery_heat_estimate, block_voltage_lower_limit, dcdc_power_estimate */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] old + (x - old) * gain/65536, rest keeps the fraction */

int low_pass_s16(int old,int *rest,int x,int gain)

{
  int iVar1;
  
  iVar1 = sat_s16(x - old);
  iVar1 = old * 0x10000 + *rest + (short)iVar1 * gain;
  *rest = iVar1 % 0x10000;
  return (int)(short)(((uint)(iVar1 >> 0x10) >> 0x10) + iVar1 >> 0x10);
}
