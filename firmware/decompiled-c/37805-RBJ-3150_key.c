/* 37805-RBJ-3150, engine ECU (PCM), SH7058, big-endian: only the functions we have identified */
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
extern void * PTR_DAT_00008000; /* 0x8000 */
extern undefined1 DAT_00008410; /* 0x8410 */
extern undefined1 DAT_00008411; /* 0x8411 */
extern undefined1 DAT_00008412; /* 0x8412 */
extern undefined1 DAT_00008413; /* 0x8413 */
extern sbyte cal_09a8c; /* 0x9a8c */
extern short cal_09b54; /* 0x9b54 */
extern short cal_09b56; /* 0x9b56 */
extern sbyte cal_09de4; /* 0x9de4 */
extern short cal_09de6; /* 0x9de6 */
extern sbyte cal_09deb; /* 0x9deb */
extern short cal_09dec; /* 0x9dec */
extern sbyte cal_09dee; /* 0x9dee */
extern sbyte cal_09def; /* 0x9def */
extern sbyte cal_09df0; /* 0x9df0 */
extern short cal_0a5e6; /* 0xa5e6 */
extern short cal_0a5fc; /* 0xa5fc */
extern short cal_0ab44; /* 0xab44 */
extern short cal_0ab50; /* 0xab50 */
extern short cal_0ab52; /* 0xab52 */
extern short cal_0ab54; /* 0xab54 */
extern short cal_0ab58; /* 0xab58 */
extern short cal_0ab5a; /* 0xab5a */
extern short cal_0ab5c; /* 0xab5c */
extern short cal_0ab70; /* 0xab70 */
extern short cal_0ab72; /* 0xab72 */
extern short cal_0ab74; /* 0xab74 */
extern short cal_0ab76; /* 0xab76 */
extern short cal_0ab78; /* 0xab78 */
extern short cal_0ab7a; /* 0xab7a */
extern short cal_0ab7c; /* 0xab7c */
extern short cal_0ab7e; /* 0xab7e */
extern short cal_0ab80; /* 0xab80 */
extern short cal_0ab82; /* 0xab82 */
extern short cal_0ab84; /* 0xab84 */
extern short cal_0ab86; /* 0xab86 */
extern short cal_0ab88; /* 0xab88 */
extern short cal_0ab8a; /* 0xab8a */
extern short cal_0abaa; /* 0xabaa */
extern short cal_0abac; /* 0xabac */
extern short cal_0abae; /* 0xabae */
extern map1d map1d_0abb0; /* 0xabb0 */
extern map1d map1d_0abbc; /* 0xabbc */
extern short cal_0ae58; /* 0xae58 */
extern short cal_0ae5a; /* 0xae5a */
extern short cal_0ae5c; /* 0xae5c */
extern short cal_0ae66; /* 0xae66 */
extern short cal_0ae68; /* 0xae68 */
extern short cal_0ae6a; /* 0xae6a */
extern map1d map1d_0ae6c; /* 0xae6c */
extern sbyte cal_0b3a5; /* 0xb3a5 */
extern short cal_0c8a0; /* 0xc8a0 */
extern short cal_0c8bc; /* 0xc8bc */
extern short cal_0c8be; /* 0xc8be */
extern short cal_0c8da; /* 0xc8da */
extern sbyte cal_0d2b4; /* 0xd2b4 */
extern sbyte cal_0d2b5; /* 0xd2b5 */
extern short cal_0d2b6; /* 0xd2b6 */
extern short cal_0d330; /* 0xd330 */
extern short cal_0d33e; /* 0xd33e */
extern map1d map1d_0d340; /* 0xd340 */
extern sbyte cal_0d3f0; /* 0xd3f0 */
extern short cal_0d402; /* 0xd402 */
extern short cal_0d414; /* 0xd414 */
extern short cal_0d416; /* 0xd416 */
extern short cal_0d428; /* 0xd428 */
extern map1d map1d_0d43c; /* 0xd43c */
extern map1d map1d_0d448; /* 0xd448 */
extern map1d map1d_0d494; /* 0xd494 */
extern map1d map1d_0d4a0; /* 0xd4a0 */
extern short cal_0d4ac; /* 0xd4ac */
extern short cal_0d4ae; /* 0xd4ae */
extern short cal_0d4b0; /* 0xd4b0 */
extern short cal_0d4b2; /* 0xd4b2 */
extern short cal_0d598; /* 0xd598 */
extern short cal_0d59a; /* 0xd59a */
extern short cal_0d59c; /* 0xd59c */
extern short cal_0d59e; /* 0xd59e */
extern short cal_0d5a0; /* 0xd5a0 */
extern short cal_0d5aa; /* 0xd5aa */
extern short cal_0d5b4; /* 0xd5b4 */
extern map1d map1d_0d5bc; /* 0xd5bc */
extern map1d map1d_0d5c8; /* 0xd5c8 */
extern map1d map1d_0d5d4; /* 0xd5d4 */
extern map1d map1d_0d5e0; /* 0xd5e0 */
extern map1d map1d_0d5ec; /* 0xd5ec */
extern map2d map2d_0d5f8; /* 0xd5f8 */
extern short cal_0d668; /* 0xd668 */
extern short cal_0d66a; /* 0xd66a */
extern short cal_0d66c; /* 0xd66c */
extern short cal_0d67e; /* 0xd67e */
extern short cal_0d754; /* 0xd754 */
extern short cal_0d756; /* 0xd756 */
extern short cal_0d758; /* 0xd758 */
extern short cal_0d75a; /* 0xd75a */
extern short cal_0d75c; /* 0xd75c */
extern short cal_0d75e; /* 0xd75e */
extern map1d map1d_0d778; /* 0xd778 */
extern map1d map1d_0d784; /* 0xd784 */
extern map1d map1d_0d790; /* 0xd790 */
extern map1d map1d_0d79c; /* 0xd79c */
extern map1d map1d_0d7a8; /* 0xd7a8 */
extern map2d map2d_0d7b4; /* 0xd7b4 */
extern short cal_0de08; /* 0xde08 */
extern short cal_0de0a; /* 0xde0a */
extern short cal_0de0c; /* 0xde0c */
extern short cal_0de0e; /* 0xde0e */
extern short cal_0de10; /* 0xde10 */
extern short cal_0de12; /* 0xde12 */
extern short cal_0de14; /* 0xde14 */
extern short cal_0de16; /* 0xde16 */
extern short cal_0de18; /* 0xde18 */
extern short cal_0de1a; /* 0xde1a */
extern short cal_0de1c; /* 0xde1c */
extern short cal_0de1e; /* 0xde1e */
extern short cal_0de20; /* 0xde20 */
extern short cal_0de22; /* 0xde22 */
extern short cal_0de24; /* 0xde24 */
extern short cal_0de26; /* 0xde26 */
extern short cal_0de28; /* 0xde28 */
extern short cal_0de2a; /* 0xde2a */
extern short cal_0de2c; /* 0xde2c */
extern short cal_0de2e; /* 0xde2e */
extern short cal_0de30; /* 0xde30 */
extern short cal_0de32; /* 0xde32 */
extern short cal_0de34; /* 0xde34 */
extern short cal_0de36; /* 0xde36 */
extern short cal_0de38; /* 0xde38 */
extern short cal_ev_idle_control_ticks; /* 0xde3a [verified] */
extern short cal_ev_rpm_max_enter; /* 0xde3c [verified] */
extern short cal_ev_rpm_max_stay; /* 0xde3e [verified] */
extern short cal_ev_baro_min_inf; /* 0xde40 [inferred] 0.1 mmHg */
extern short cal_ev_coolant_min_inf; /* 0xde42 [inferred] 0.1 C */
extern short cal_0de58; /* 0xde58 */
extern map1d map1d_0de5c; /* 0xde5c */
extern short cal_ev_rpm_floor[12]; /* 0xde78 [verified] rpm, then offsets */
extern short cal_0de90; /* 0xde90 */
extern short cal_ev_intake_pressure; /* 0xde96 [verified] */
extern short cal_0de98; /* 0xde98 */
extern short cal_0de9a; /* 0xde9a */
extern map1d map1d_0dea0; /* 0xdea0 */
extern short cal_ev_catalyst_enter_inf; /* 0xdeac [inferred] 0.1 C */
extern short cal_ev_catalyst_stay_inf; /* 0xdeae [inferred] 0.1 C */
extern short cal_ev_entry_delay_ticks; /* 0xdeb0 [verified] */
extern short cal_ev_reentry_lockout_ticks; /* 0xdeb2 [verified] */
extern short cal_cyl_idle_limit_ticks; /* 0xded8 [verified] */
extern short cal_cyl_idle_clear_below; /* 0xdeda [verified] */
extern short cal_cyl_idle_decrement; /* 0xdedc [verified] */
extern short cal_cyl_idle_increment; /* 0xdede [verified] */
extern short cal_0e0f0; /* 0xe0f0 */
extern short cal_0e0f2; /* 0xe0f2 */
extern short cal_0e0f4; /* 0xe0f4 */
extern sbyte cal_0e0f6; /* 0xe0f6 */
extern short cal_0e0f8; /* 0xe0f8 */
extern short cal_0e0fa; /* 0xe0fa */
extern short cal_0e0fc; /* 0xe0fc */
extern sbyte cal_0e108; /* 0xe108 */
extern map1d map1d_0e120; /* 0xe120 */
extern map1d map1d_0e12c; /* 0xe12c */
extern map1d map1d_0e158; /* 0xe158 */
extern map1d map1d_0e164; /* 0xe164 */
extern short cal_0e2e2; /* 0xe2e2 */
extern short cal_0e2e4; /* 0xe2e4 */
extern short cal_0e2e6; /* 0xe2e6 */
extern short cal_0e2e8; /* 0xe2e8 */
extern short cal_0e326; /* 0xe326 */
extern short cal_0e328; /* 0xe328 */
extern short cal_0e32a; /* 0xe32a */
extern short cal_0e32c; /* 0xe32c */
extern short cal_0e32e; /* 0xe32e */
extern short cal_0e330; /* 0xe330 */
extern short cal_0e332; /* 0xe332 */
extern short cal_0e334; /* 0xe334 */
extern short cal_0e336; /* 0xe336 */
extern short cal_0e338; /* 0xe338 */
extern short cal_0e33a; /* 0xe33a */
extern short cal_0e33c; /* 0xe33c */
extern short cal_0e33e; /* 0xe33e */
extern short cal_0e340; /* 0xe340 */
extern short cal_0e342; /* 0xe342 */
extern short cal_0e344; /* 0xe344 */
extern short cal_0e346; /* 0xe346 */
extern short cal_0e348; /* 0xe348 */
extern short cal_0e34a; /* 0xe34a */
extern short cal_0e40a; /* 0xe40a */
extern short cal_0e58a; /* 0xe58a */
extern short cal_0e58c; /* 0xe58c */
extern short cal_0e58e; /* 0xe58e */
extern short cal_0e5a4; /* 0xe5a4 */
extern short cal_0e5a6; /* 0xe5a6 */
extern short cal_0e5a8; /* 0xe5a8 */
extern short cal_0e780; /* 0xe780 */
extern short cal_0e782; /* 0xe782 */
extern map1d map1d_0e7d4; /* 0xe7d4 */
extern map1d map_pedal_to_load; /* 0xe7e0 [verified] */
extern short cal_0e8f8; /* 0xe8f8 */
extern short cal_0e8fa; /* 0xe8fa */
extern map2d map_pedal_b; /* 0xe8fc [verified] pedal x speed */
extern map2d map_pedal_a; /* 0xe910 [verified] pedal x speed */
extern map1d map1d_0ea54; /* 0xea54 */
extern map1d map1d_0ea60; /* 0xea60 */
extern short cal_0ea6c; /* 0xea6c */
extern short cal_0ea6e; /* 0xea6e */
extern map1d map1d_0ea88; /* 0xea88 */
extern map1d map1d_0eaac; /* 0xeaac */
extern map1d map1d_0ead0; /* 0xead0 */
extern map1d map1d_0eaf4; /* 0xeaf4 */
extern map1d map1d_0eb18; /* 0xeb18 */
extern map1d map1d_0eb3c; /* 0xeb3c */
extern map1d map1d_0eb60; /* 0xeb60 */
extern map1d map1d_0eb84; /* 0xeb84 */
extern map1d map1d_0eba8; /* 0xeba8 */
extern map1d map1d_0ebcc; /* 0xebcc */
extern short cal_0ebd8; /* 0xebd8 */
extern short cal_0ebda; /* 0xebda */
extern short cal_0ebdc; /* 0xebdc */
extern short cal_0ebde; /* 0xebde */
extern short cal_0ebe0; /* 0xebe0 */
extern short cal_0ebe2; /* 0xebe2 */
extern sbyte cal_0ebe4; /* 0xebe4 */
extern short cal_0ebe6; /* 0xebe6 */
extern short cal_0ebe8; /* 0xebe8 */
extern short cal_0ec0a; /* 0xec0a */
extern short cal_0ec0c; /* 0xec0c */
extern short cal_0ec3e; /* 0xec3e */
extern short cal_0ec40; /* 0xec40 */
extern map1d map1d_0ec44; /* 0xec44 */
extern map1d map1d_0ec50; /* 0xec50 */
extern map1d map1d_0ec5c; /* 0xec5c */
extern map1d map1d_0ec68; /* 0xec68 */
extern map1d map1d_0ed0c; /* 0xed0c */
extern map2d map2d_0ed18; /* 0xed18 */
extern short cal_0ed2c; /* 0xed2c */
extern short cal_0ed2e; /* 0xed2e */
extern map2d map2d_0ef30; /* 0xef30 */
extern short cal_0ef4e; /* 0xef4e */
extern map1d map1d_0ef70; /* 0xef70 */
extern map1d map1d_0ef7c; /* 0xef7c */
extern short cal_0ef88; /* 0xef88 */
extern short cal_0ef8a; /* 0xef8a */
extern short cal_0ef8c; /* 0xef8c */
extern short cal_0ef8e; /* 0xef8e */
extern short cal_0ef90; /* 0xef90 */
extern map1d map1d_0f01c; /* 0xf01c */
extern map1d map1d_0f028; /* 0xf028 */
extern map1d map1d_0f034; /* 0xf034 */
extern map2d map2d_0f040; /* 0xf040 */
extern short cal_0f054; /* 0xf054 */
extern short cal_0f056; /* 0xf056 */
extern short cal_0f058; /* 0xf058 */
extern short cal_0f05a; /* 0xf05a */
extern short cal_0f05c; /* 0xf05c */
extern short cal_0f05e; /* 0xf05e */
extern short cal_0f060; /* 0xf060 */
extern short cal_0f07a; /* 0xf07a */
extern short cal_10f2c; /* 0x10f2c */
extern short cal_15cf0; /* 0x15cf0 */
extern short cal_16036; /* 0x16036 */
extern short cal_160e6; /* 0x160e6 */
extern short cal_160e8; /* 0x160e8 */
extern short cal_160ea; /* 0x160ea */
extern short cal_160ec; /* 0x160ec */
extern short cal_160ee; /* 0x160ee */
extern short cal_160f0; /* 0x160f0 */
extern short cal_160f2; /* 0x160f2 */
extern short cal_160f4; /* 0x160f4 */
extern short cal_160f6; /* 0x160f6 */
extern sbyte cal_160fa; /* 0x160fa */
extern short cal_160fc; /* 0x160fc */
extern short cal_160fe; /* 0x160fe */
extern short cal_16100; /* 0x16100 */
extern short cal_16102; /* 0x16102 */
extern short cal_16b2a; /* 0x16b2a */
extern short cal_16b2c; /* 0x16b2c */
extern short cal_16b2e; /* 0x16b2e */
extern short cal_16b30; /* 0x16b30 */
extern short cal_16b32; /* 0x16b32 */
extern short cal_16b34; /* 0x16b34 */
extern short cal_16b36; /* 0x16b36 */
extern short cal_16b38; /* 0x16b38 */
extern short cal_16b3a; /* 0x16b3a */
extern short cal_16b3c; /* 0x16b3c */
extern short cal_16b3e; /* 0x16b3e */
extern short cal_16b40; /* 0x16b40 */
extern short cal_16b42; /* 0x16b42 */
extern short cal_16b44; /* 0x16b44 */
extern short cal_16b46; /* 0x16b46 */
extern short cal_16f74; /* 0x16f74 */
extern short cal_16f76; /* 0x16f76 */
extern short cal_pedal_pressed_threshold; /* 0x16f78 [verified] */
extern sbyte cal_16f7a; /* 0x16f7a */
extern short cal_16f7c; /* 0x16f7c */
extern short cal_16f7e; /* 0x16f7e */
extern short cal_16f80; /* 0x16f80 */
extern short cal_16f82; /* 0x16f82 */
extern short cal_16f84; /* 0x16f84 */
extern short cal_16f86; /* 0x16f86 */
extern short cal_16f88; /* 0x16f88 */
extern short cal_16f8a; /* 0x16f8a */
extern short cal_16f8c; /* 0x16f8c */
extern short cal_16f8e; /* 0x16f8e */
extern short cal_16f90; /* 0x16f90 */
extern short cal_16f92; /* 0x16f92 */
extern short cal_16f94; /* 0x16f94 */
extern short cal_16f96; /* 0x16f96 */
extern short cal_16f98; /* 0x16f98 */
extern short cal_16f9a; /* 0x16f9a */
extern short cal_16f9c; /* 0x16f9c */
extern short cal_16f9e; /* 0x16f9e */
extern map1d map1d_16fc0; /* 0x16fc0 */
extern map1d map1d_16fcc; /* 0x16fcc */
extern short cal_16fe2; /* 0x16fe2 */
extern short cal_16fe4; /* 0x16fe4 */
extern map1d map1d_16ffc; /* 0x16ffc */
extern map1d map1d_17008; /* 0x17008 */
extern short cal_17014; /* 0x17014 */
extern short cal_17018; /* 0x17018 */
extern short cal_power_to_torque_factor; /* 0x17ed4 [verified] */
extern sbyte cal_17ed6; /* 0x17ed6 */
extern short cal_17ed8; /* 0x17ed8 */
extern map1d map1d_18030; /* 0x18030 */
extern map1d map1d_1803c; /* 0x1803c */
extern map1d map1d_18048; /* 0x18048 */
extern map1d map1d_18054; /* 0x18054 */
extern map1d map1d_18060; /* 0x18060 */
extern map1d map1d_1806c; /* 0x1806c */
extern map1d map1d_18078; /* 0x18078 */
extern map1d map1d_18084; /* 0x18084 */
extern map1d map1d_18090; /* 0x18090 */
extern map1d map1d_1809c; /* 0x1809c */
extern map1d map1d_180a8; /* 0x180a8 */
extern map1d map1d_180b4; /* 0x180b4 */
extern short cal_180c0; /* 0x180c0 */
extern short cal_180c2; /* 0x180c2 */
extern short cal_180c4; /* 0x180c4 */
extern short cal_180c6; /* 0x180c6 */
extern short cal_180c8; /* 0x180c8 */
extern short cal_180ca; /* 0x180ca */
extern short cal_180cc; /* 0x180cc */
extern short cal_180ce; /* 0x180ce */
extern short cal_180d0; /* 0x180d0 */
extern short cal_1810c; /* 0x1810c */
extern map1d map1d_18150; /* 0x18150 */
extern map1d map1d_1815c; /* 0x1815c */
extern map1d map1d_18168; /* 0x18168 */
extern map1d map1d_18174; /* 0x18174 */
extern map1d map1d_18180; /* 0x18180 */
extern map1d map1d_181b4; /* 0x181b4 */
extern map1d map1d_181c0; /* 0x181c0 */
extern map1d map1d_181f4; /* 0x181f4 */
extern map1d map1d_18200; /* 0x18200 */
extern short cal_torque_cap_max; /* 0x1824c [verified] 0.02 Nm = 100 Nm */
extern short cal_torque_cap_min; /* 0x1824e [verified] */
extern map1d map_assist_power_vs_motor_rpm; /* 0x18250 [verified] W vs rpm */
extern map1d map_regen_power_vs_motor_rpm; /* 0x1825c [verified] W vs rpm */
extern short cal_soc_bands[10]; /* 0x18286 [verified] 0.01 %, enter/leave pairs */
extern short cal_18306; /* 0x18306 */
extern short cal_18308; /* 0x18308 */
extern short cal_1830a; /* 0x1830a */
extern short cal_1830c; /* 0x1830c */
extern sbyte cal_1830e; /* 0x1830e */
extern short cal_18310; /* 0x18310 */
extern short cal_18312; /* 0x18312 */
extern short cal_18314; /* 0x18314 */
extern short cal_18316; /* 0x18316 */
extern short cal_18318; /* 0x18318 */
extern short cal_1831a; /* 0x1831a */
extern short cal_1831c; /* 0x1831c */
extern sbyte cal_1831e; /* 0x1831e */
extern short cal_18320; /* 0x18320 */
extern short cal_18322; /* 0x18322 */
extern short cal_assist_battery_power_cap; /* 0x18338 [verified] W */
extern short cal_1834e; /* 0x1834e */
extern short cal_18350; /* 0x18350 */
extern map1d map_assist_soc_factor_fast; /* 0x18354 [verified] above 30 km/h */
extern map1d map_assist_soc_factor_slow; /* 0x18360 [verified] below 20 km/h */
extern short cal_regen_battery_power_floor; /* 0x18372 [verified] W */
extern short cal_1837a; /* 0x1837a */
extern short cal_1837c; /* 0x1837c */
extern map1d map_regen_soc_fade; /* 0x18380 [verified] factor vs SOC */
extern short cal_1838c; /* 0x1838c */
extern short cal_1838e; /* 0x1838e */
extern short cal_18390; /* 0x18390 */
extern short cal_18392; /* 0x18392 */
extern short cal_1839e; /* 0x1839e */
extern map1d map_idle_charge_vs_rpm_inf; /* 0x183ac [inferred] */
extern short cal_183b8; /* 0x183b8 */
extern short cal_183ba; /* 0x183ba */
extern short cal_183bc; /* 0x183bc */
extern short cal_183be; /* 0x183be */
extern short cal_183c0; /* 0x183c0 */
extern short cal_183c2; /* 0x183c2 */
extern short cal_183c4; /* 0x183c4 */
extern short cal_183c6; /* 0x183c6 */
extern short cal_183c8; /* 0x183c8 */
extern short cal_183ca; /* 0x183ca */
extern short cal_183cc; /* 0x183cc */
extern short cal_183ce; /* 0x183ce */
extern short cal_183d0; /* 0x183d0 */
extern short cal_183d2; /* 0x183d2 */
extern short cal_183d4; /* 0x183d4 */
extern short cal_183d6; /* 0x183d6 */
extern short cal_183d8; /* 0x183d8 */
extern short cal_183da; /* 0x183da */
extern short cal_18418; /* 0x18418 */
extern short cal_184e2; /* 0x184e2 */
extern short cal_18674; /* 0x18674 */
extern map1d map_cruise_charge_floor_inf; /* 0x1868c [inferred] W */
extern map2d map_cruise_charge_b_inf; /* 0x18698 [inferred] W, rpm x vacuum */
extern map2d map_cruise_charge_c_inf; /* 0x186ac [inferred] W, rpm x vacuum */
extern map2d map_cruise_charge_a_inf; /* 0x186c0 [inferred] W, rpm x vacuum */
extern short cal_186d4; /* 0x186d4 */
extern short cal_186d6; /* 0x186d6 */
extern short cal_186e2; /* 0x186e2 */
extern short cal_186e4; /* 0x186e4 */
extern short cal_186e6; /* 0x186e6 */
extern short cal_186e8; /* 0x186e8 */
extern short cal_186ea; /* 0x186ea */
extern short cal_186ec; /* 0x186ec */
extern short cal_186ee; /* 0x186ee */
extern map1d map_cruise_charge_baro_inf; /* 0x186fc [inferred] */
extern map1d map_cruise_charge_speed_inf; /* 0x18708 [inferred] */
extern short cal_18740; /* 0x18740 */
extern short cal_18742; /* 0x18742 */
extern map1d map1d_187a4; /* 0x187a4 */
extern map1d map1d_187b0; /* 0x187b0 */
extern short cal_187c0; /* 0x187c0 */
extern short cal_187d4; /* 0x187d4 */
extern short cal_187f4; /* 0x187f4 */
extern short cal_187f6; /* 0x187f6 */
extern short cal_187f8; /* 0x187f8 */
extern short cal_187fa; /* 0x187fa */
extern map1d map1d_18824; /* 0x18824 */
extern map1d map1d_18830; /* 0x18830 */
extern map1d map1d_1883c; /* 0x1883c */
extern map1d map1d_18848; /* 0x18848 */
extern map1d map1d_18854; /* 0x18854 */
extern sbyte cal_18b8c; /* 0x18b8c */
extern short cal_18b8e; /* 0x18b8e */
extern short cal_18b90; /* 0x18b90 */
extern short cal_18b92; /* 0x18b92 */
extern short cal_18b94; /* 0x18b94 */
extern sbyte cal_18b96; /* 0x18b96 */
extern sbyte cal_18b97; /* 0x18b97 */
extern sbyte cal_18b98; /* 0x18b98 */
extern map1d map_start_target_rpm; /* 0x18bb8 [verified] */
extern map1d map1d_18ca0; /* 0x18ca0 */
extern map1d map1d_18cac; /* 0x18cac */
extern map1d map1d_18cb8; /* 0x18cb8 */
extern map1d map1d_18cc4; /* 0x18cc4 */
extern map1d map1d_18cd0; /* 0x18cd0 */
extern map1d map1d_18cdc; /* 0x18cdc */
extern map1d map1d_18ce8; /* 0x18ce8 */
extern map1d map1d_18cf4; /* 0x18cf4 */
extern map1d map1d_18d14; /* 0x18d14 */
extern sbyte cal_18d20; /* 0x18d20 */
extern map1d map1d_18d74; /* 0x18d74 */
extern map1d map1d_18d80; /* 0x18d80 */
extern map1d map1d_18d8c; /* 0x18d8c */
extern sbyte cal_18d98; /* 0x18d98 */
extern sbyte cal_18d99; /* 0x18d99 */
extern sbyte cal_18d9a; /* 0x18d9a */
extern short cal_18d9c; /* 0x18d9c */
extern short cal_18d9e; /* 0x18d9e */
extern short cal_18e40; /* 0x18e40 */
extern map1d map1d_18e58; /* 0x18e58 */
extern map1d map1d_18e64; /* 0x18e64 */
extern map2d map2d_18e70; /* 0x18e70 */
extern map2d map2d_18e84; /* 0x18e84 */
extern short cal_19038; /* 0x19038 */
extern short cal_1903a; /* 0x1903a */
extern short cal_1904c; /* 0x1904c */
extern short cal_1904e; /* 0x1904e */
extern short cal_19050; /* 0x19050 */
extern short cal_19052; /* 0x19052 */
extern short cal_19054; /* 0x19054 */
extern short cal_19056; /* 0x19056 */
extern short cal_19058; /* 0x19058 */
extern short cal_1905a; /* 0x1905a */
extern map1d map1d_1906c; /* 0x1906c */
extern map1d map1d_1912c; /* 0x1912c */
extern map1d map1d_19138; /* 0x19138 */
extern map1d map_assist_ramp_gain_inf; /* 0x19144 [inferred] */
extern map1d map1d_19150; /* 0x19150 */
extern map1d map1d_1915c; /* 0x1915c */
extern map1d map1d_19168; /* 0x19168 */
extern map1d map1d_19174; /* 0x19174 */
extern map1d map1d_19180; /* 0x19180 */
extern map1d map1d_1918c; /* 0x1918c */
extern map2d map2d_19364; /* 0x19364 */
extern short cal_ev_exit_hysteresis_torque; /* 0x19378 [verified] 0.02 Nm = 10 Nm */
extern short cal_1937a; /* 0x1937a */
extern map1d map1d_1937c; /* 0x1937c */
extern map1d map1d_19460; /* 0x19460 */
extern short cal_1946c; /* 0x1946c */
extern short cal_1946e; /* 0x1946e */
extern short cal_19470; /* 0x19470 */
extern short cal_196b8; /* 0x196b8 */
extern short cal_196ba; /* 0x196ba */
extern short cal_19de8; /* 0x19de8 */
extern short cal_19dea; /* 0x19dea */
extern map1d map1d_19e14; /* 0x19e14 */
extern map1d map1d_19e38; /* 0x19e38 */
extern short cal_19e44; /* 0x19e44 */
extern short cal_19e46; /* 0x19e46 */
extern short cal_19e48; /* 0x19e48 */
extern short cal_19e6c; /* 0x19e6c */
extern short cal_19e6e; /* 0x19e6e */
extern short cal_19e70; /* 0x19e70 */
extern short cal_19e94; /* 0x19e94 */
extern map1d map1d_1ab40; /* 0x1ab40 */
extern map1d map1d_1ab4c; /* 0x1ab4c */
extern map1d map1d_1ab58; /* 0x1ab58 */
extern map2d map2d_1ad44; /* 0x1ad44 */
extern map2d map2d_1ad58; /* 0x1ad58 */
extern short cal_1ad6c; /* 0x1ad6c */
extern short cal_1ad6e; /* 0x1ad6e */
extern short cal_1ad70; /* 0x1ad70 */
extern short cal_1ad72; /* 0x1ad72 */
extern map1d map_engine_friction_inf; /* 0x1ae3c [inferred] 0.02 Nm vs rpm */
extern map1d map1d_1ae48; /* 0x1ae48 */
extern map1d map1d_1ae54; /* 0x1ae54 */
extern map1d map1d_1ae60; /* 0x1ae60 */
extern map1d map1d_1ae6c; /* 0x1ae6c */
extern map1d map1d_1b244; /* 0x1b244 */
extern map1d map1d_1b250; /* 0x1b250 */
extern map1d map_cruise_assist_soc_gain_alt; /* 0x1b25c [verified] */
extern map1d map_cruise_assist_soc_gain; /* 0x1b268 [verified] */
extern map1d map1d_1b274; /* 0x1b274 */
extern map1d map1d_1b280; /* 0x1b280 */
extern map2d map_cruise_assist_alt; /* 0x1b28c [verified] 0.02 Nm, rpm x vacuum */
extern map2d map_cruise_assist; /* 0x1b2a0 [verified] 0.02 Nm, rpm x vacuum */
extern map1d map_assist_cap_vs_speed_inf; /* 0x1b2cc [inferred] */
extern short cal_1b2d8; /* 0x1b2d8 */
extern short cal_1b2da; /* 0x1b2da */
extern short cal_1b2dc; /* 0x1b2dc */
extern short cal_1b2de; /* 0x1b2de */
extern short cal_1b2e0; /* 0x1b2e0 */
extern short cal_1b2e2; /* 0x1b2e2 */
extern map1d map_wot_assist_rpm_inf; /* 0x1b334 [inferred] */
extern map1d map_wot_assist_speed_inf; /* 0x1b340 [inferred] */
extern map1d map1d_1b364; /* 0x1b364 */
extern map1d map1d_1b370; /* 0x1b370 */
extern map1d map1d_1b37c; /* 0x1b37c */
extern map1d map1d_1b400; /* 0x1b400 */
extern map1d map1d_1b40c; /* 0x1b40c */
extern map1d map1d_1b62c; /* 0x1b62c */
extern map1d map1d_1b638; /* 0x1b638 */
extern map1d map_coast_regen_vs_speed_inf; /* 0x1b644 [inferred] W */
extern map1d map_brake_regen_vs_speed_inf; /* 0x1b650 [inferred] W */
extern map1d map1d_1b65c; /* 0x1b65c */
extern map1d map1d_1b6b0; /* 0x1b6b0 */
extern map2d map2d_1b704; /* 0x1b704 */
extern short cal_1b718; /* 0x1b718 */
extern short cal_1b71a; /* 0x1b71a */
extern map1d map1d_1ba0c; /* 0x1ba0c */
extern map1d map1d_1ba18; /* 0x1ba18 */
extern map1d map1d_1ba24; /* 0x1ba24 */
extern map2d map2d_1ba30; /* 0x1ba30 */
extern map2d map2d_1ba44; /* 0x1ba44 */
extern map2d map2d_1ba58; /* 0x1ba58 */
extern map2d map2d_1ba6c; /* 0x1ba6c */
extern map1d map1d_1ba98; /* 0x1ba98 */
extern map1d map1d_1bacc; /* 0x1bacc */
extern map1d map1d_1bad8; /* 0x1bad8 */
extern short cal_1bc98; /* 0x1bc98 */
extern short cal_1bc9a; /* 0x1bc9a */
extern short cal_1bc9c; /* 0x1bc9c */
extern short cal_1bc9e; /* 0x1bc9e */
extern short cal_1bca0; /* 0x1bca0 */
extern short cal_1bca2; /* 0x1bca2 */
extern short cal_1bca4; /* 0x1bca4 */
extern short cal_1bca6; /* 0x1bca6 */
extern short cal_1bca8; /* 0x1bca8 */
extern short cal_1bcaa; /* 0x1bcaa */
extern sbyte cal_1bcac; /* 0x1bcac */
extern short cal_discharge_permit_enter; /* 0x1bcae [verified] W */
extern short cal_discharge_permit_stay; /* 0x1bcb0 [verified] W */
extern short cal_1bcb2; /* 0x1bcb2 */
extern short cal_1bcb4; /* 0x1bcb4 */
extern short cal_1bcb6; /* 0x1bcb6 */
extern short cal_1bcb8; /* 0x1bcb8 */
extern short cal_1bcba; /* 0x1bcba */
extern short cal_1bcbc; /* 0x1bcbc */
extern short cal_1bcbe; /* 0x1bcbe */
extern short cal_1bcc0; /* 0x1bcc0 */
extern short cal_1bcc2; /* 0x1bcc2 */
extern short cal_1bcc4; /* 0x1bcc4 */
extern short cal_1bcc6; /* 0x1bcc6 */
extern short cal_1bcc8; /* 0x1bcc8 */
extern short cal_1bcca; /* 0x1bcca */
extern short cal_1bccc; /* 0x1bccc */
extern short cal_1bcce; /* 0x1bcce */
extern short cal_1bcd0; /* 0x1bcd0 */
extern short cal_1bcd2; /* 0x1bcd2 */
extern short cal_1bcd4; /* 0x1bcd4 */
extern short cal_1bcd6; /* 0x1bcd6 */
extern short cal_1bcd8; /* 0x1bcd8 */
extern short cal_1bcda; /* 0x1bcda */
extern short cal_1bcdc; /* 0x1bcdc */
extern short cal_1bcde; /* 0x1bcde */
extern short cal_1bce0; /* 0x1bce0 */
extern short cal_1bce2; /* 0x1bce2 */
extern short cal_1bce4; /* 0x1bce4 */
extern short cal_1bce6; /* 0x1bce6 */
extern short cal_1bce8; /* 0x1bce8 */
extern short cal_1bcea; /* 0x1bcea */
extern short cal_1bcec; /* 0x1bcec */
extern short cal_1bcee; /* 0x1bcee */
extern short cal_1bd40; /* 0x1bd40 */
extern map1d map1d_1bd44; /* 0x1bd44 */
extern map1d map1d_1bd50; /* 0x1bd50 */
extern short cal_1bd5c; /* 0x1bd5c */
extern short cal_1bd5e; /* 0x1bd5e */
extern short cal_1bd60; /* 0x1bd60 */
extern short cal_1bd62; /* 0x1bd62 */
extern short cal_1bd64; /* 0x1bd64 */
extern map2d map_ev_power_budget; /* 0x1be6c [verified] W, speed x SOC */
extern map2d map_ev_power_budget_alt; /* 0x1be80 [verified] W, speed x SOC */
extern short cal_1eede; /* 0x1eede */
extern int cal_1f1dc; /* 0x1f1dc */
extern int cal_1f22c; /* 0x1f22c */
extern int cal_1f27c; /* 0x1f27c */
extern int cal_1f40c; /* 0x1f40c */
extern int cal_1f46c; /* 0x1f46c */
extern int cal_1f470; /* 0x1f470 */
extern short cal_1f5bc; /* 0x1f5bc */
extern int cal_21468; /* 0x21468 */
extern int cal_214a0; /* 0x214a0 */
extern int cal_214a4; /* 0x214a4 */
extern int cal_214dc; /* 0x214dc */
extern void * ev_fault_flag_list[43]; /* 0x2160c [verified] 43 pointers to fault flags */
extern int cal_21864; /* 0x21864 */
extern int cal_2189c; /* 0x2189c */
extern int cal_218bc; /* 0x218bc */
extern int cal_218f4; /* 0x218f4 */
extern int cal_23f38; /* 0x23f38 */
extern int cal_23f40; /* 0x23f40 */
extern void * torque_to_load_map_list_inf[20]; /* 0x240c8 [inferred] 20 rpm-banded torque to load tables */
extern int cal_241b8; /* 0x241b8 */
extern int cal_24204; /* 0x24204 */
extern int cal_24208; /* 0x24208 */
extern int cal_24254; /* 0x24254 */
extern int cal_24258; /* 0x24258 */
extern int cal_242a4; /* 0x242a4 */
extern int cal_242a8; /* 0x242a8 */
extern int cal_242f4; /* 0x242f4 */
extern int cal_242f8; /* 0x242f8 */
extern int cal_24344; /* 0x24344 */
extern undefined2 DAT_ffff1800; /* 0xffff1800 */
extern undefined2 DAT_ffff1900; /* 0xffff1900 */
extern undefined2 DAT_ffff19d6; /* 0xffff19d6 */
extern undefined1 DAT_ffff19e0; /* 0xffff19e0 */
extern undefined1 DAT_ffff19e1; /* 0xffff19e1 */
extern undefined1 DAT_ffff19e2; /* 0xffff19e2 */
extern undefined1 DAT_ffff19e3; /* 0xffff19e3 */
extern undefined1 DAT_ffff19e4; /* 0xffff19e4 */
extern undefined4 DAT_ffff1eb0; /* 0xffff1eb0 */
extern undefined4 DAT_ffff1eb4; /* 0xffff1eb4 */
extern undefined4 DAT_ffff1eb8; /* 0xffff1eb8 */
extern undefined4 DAT_ffff1ebc; /* 0xffff1ebc */
extern undefined1 DAT_ffff1ed8; /* 0xffff1ed8 */
extern undefined4 DAT_ffff1fd8; /* 0xffff1fd8 */
extern undefined4 DAT_ffff1fdc; /* 0xffff1fdc */
extern undefined4 DAT_ffff1fe0; /* 0xffff1fe0 */
extern undefined4 DAT_ffff1fe4; /* 0xffff1fe4 */
extern undefined2 DAT_ffff1fec; /* 0xffff1fec */
extern undefined2 DAT_ffff1fee; /* 0xffff1fee */
extern undefined2 DAT_ffff1ff0; /* 0xffff1ff0 */
extern undefined2 DAT_ffff1ff2; /* 0xffff1ff2 */
extern undefined4 DAT_ffff1ffc; /* 0xffff1ffc */
extern undefined4 DAT_ffff2000; /* 0xffff2000 */
extern undefined4 DAT_ffff2004; /* 0xffff2004 */
extern undefined4 DAT_ffff2008; /* 0xffff2008 */
extern undefined4 DAT_ffff2020; /* 0xffff2020 */
extern undefined4 DAT_ffff2028; /* 0xffff2028 */
extern undefined1 DAT_ffff202c; /* 0xffff202c */
extern undefined1 DAT_ffff202d; /* 0xffff202d */
extern undefined2 DAT_ffff202e; /* 0xffff202e */
extern undefined2 DAT_ffff2030; /* 0xffff2030 */
extern undefined2 DAT_ffff2032; /* 0xffff2032 */
extern undefined2 DAT_ffff2038; /* 0xffff2038 */
extern undefined2 DAT_ffff203a; /* 0xffff203a */
extern undefined2 DAT_ffff203c; /* 0xffff203c */
extern undefined2 DAT_ffff203e; /* 0xffff203e */
extern undefined2 DAT_ffff2040; /* 0xffff2040 */
extern undefined1 DAT_ffff2042; /* 0xffff2042 */
extern undefined1 DAT_ffff2054; /* 0xffff2054 */
extern undefined1 DAT_ffff2066; /* 0xffff2066 */
extern undefined1 DAT_ffff2078; /* 0xffff2078 */
extern undefined4 DAT_ffff208c; /* 0xffff208c */
extern undefined4 DAT_ffff2090; /* 0xffff2090 */
extern undefined4 DAT_ffff20a0; /* 0xffff20a0 */
extern undefined4 DAT_ffff2118; /* 0xffff2118 */
extern undefined1 DAT_ffff2138; /* 0xffff2138 */
extern undefined1 DAT_ffff2139; /* 0xffff2139 */
extern undefined1 DAT_ffff213a; /* 0xffff213a */
extern undefined1 DAT_ffff213b; /* 0xffff213b */
extern undefined1 DAT_ffff213c; /* 0xffff213c */
extern undefined1 DAT_ffff213d; /* 0xffff213d */
extern undefined1 DAT_ffff213e; /* 0xffff213e */
extern undefined1 DAT_ffff213f; /* 0xffff213f */
extern undefined4 DAT_ffff2148; /* 0xffff2148 */
extern undefined4 DAT_ffff214c; /* 0xffff214c */
extern undefined4 DAT_ffff2150; /* 0xffff2150 */
extern undefined4 DAT_ffff2154; /* 0xffff2154 */
extern undefined4 DAT_ffff2158; /* 0xffff2158 */
extern undefined4 DAT_ffff215c; /* 0xffff215c */
extern undefined4 DAT_ffff2160; /* 0xffff2160 */
extern undefined4 DAT_ffff2164; /* 0xffff2164 */
extern undefined4 DAT_ffff2168; /* 0xffff2168 */
extern undefined4 DAT_ffff216c; /* 0xffff216c */
extern undefined4 DAT_ffff2170; /* 0xffff2170 */
extern undefined4 DAT_ffff2174; /* 0xffff2174 */
extern undefined4 DAT_ffff2178; /* 0xffff2178 */
extern undefined4 DAT_ffff217c; /* 0xffff217c */
extern undefined4 DAT_ffff2180; /* 0xffff2180 */
extern undefined4 DAT_ffff2184; /* 0xffff2184 */
extern undefined2 DAT_ffff21b8; /* 0xffff21b8 */
extern undefined1 DAT_ffff21f8; /* 0xffff21f8 */
extern undefined1 DAT_ffff21f9; /* 0xffff21f9 */
extern undefined4 DAT_ffff2200; /* 0xffff2200 */
extern undefined1 DAT_ffff220c; /* 0xffff220c */
extern undefined1 DAT_ffff220d; /* 0xffff220d */
extern undefined1 DAT_ffff2400; /* 0xffff2400 */
extern undefined1 DAT_ffff2401; /* 0xffff2401 */
extern undefined4 DAT_ffff2408; /* 0xffff2408 */
extern undefined1 DAT_ffff240c; /* 0xffff240c */
extern undefined1 DAT_ffff2414; /* 0xffff2414 */
extern undefined1 DAT_ffff2415; /* 0xffff2415 */
extern undefined1 DAT_ffff2416; /* 0xffff2416 */
extern undefined2 DAT_ffff260a; /* 0xffff260a */
extern undefined2 DAT_ffff260c; /* 0xffff260c */
extern undefined1 DAT_ffff2620; /* 0xffff2620 */
extern undefined1 DAT_ffff2621; /* 0xffff2621 */
extern undefined1 DAT_ffff2622; /* 0xffff2622 */
extern undefined1 DAT_ffff2623; /* 0xffff2623 */
extern undefined2 DAT_ffff2624; /* 0xffff2624 */
extern undefined2 DAT_ffff2626; /* 0xffff2626 */
extern undefined2 DAT_ffff2628; /* 0xffff2628 */
extern undefined2 DAT_ffff2648; /* 0xffff2648 */
extern undefined2 DAT_ffff264a; /* 0xffff264a */
extern undefined2 DAT_ffff264c; /* 0xffff264c */
extern undefined2 DAT_ffff264e; /* 0xffff264e */
extern undefined2 DAT_ffff2650; /* 0xffff2650 */
extern undefined1 DAT_ffff2652; /* 0xffff2652 */
extern undefined1 DAT_ffff2653; /* 0xffff2653 */
extern undefined1 DAT_ffff2654; /* 0xffff2654 */
extern undefined1 DAT_ffff2655; /* 0xffff2655 */
extern undefined1 DAT_ffff2656; /* 0xffff2656 */
extern undefined1 DAT_ffff2657; /* 0xffff2657 */
extern undefined1 DAT_ffff2658; /* 0xffff2658 */
extern undefined1 DAT_ffff2659; /* 0xffff2659 */
extern undefined1 DAT_ffff265a; /* 0xffff265a */
extern undefined1 DAT_ffff265b; /* 0xffff265b */
extern undefined1 DAT_ffff265c; /* 0xffff265c */
extern undefined1 DAT_ffff265d; /* 0xffff265d */
extern undefined1 DAT_ffff265e; /* 0xffff265e */
extern undefined1 DAT_ffff265f; /* 0xffff265f */
extern undefined1 DAT_ffff2660; /* 0xffff2660 */
extern undefined1 DAT_ffff2661; /* 0xffff2661 */
extern undefined1 DAT_ffff2662; /* 0xffff2662 */
extern undefined1 DAT_ffff2663; /* 0xffff2663 */
extern undefined1 DAT_ffff2664; /* 0xffff2664 */
extern undefined1 DAT_ffff2676; /* 0xffff2676 */
extern undefined1 DAT_ffff2688; /* 0xffff2688 */
extern undefined2 DAT_ffff269a; /* 0xffff269a */
extern undefined2 DAT_ffff269e; /* 0xffff269e */
extern undefined2 DAT_ffff26a0; /* 0xffff26a0 */
extern undefined2 DAT_ffff26a2; /* 0xffff26a2 */
extern undefined2 DAT_ffff26a4; /* 0xffff26a4 */
extern undefined2 DAT_ffff26b2; /* 0xffff26b2 */
extern undefined1 DAT_ffff26da; /* 0xffff26da */
extern undefined1 DAT_ffff26db; /* 0xffff26db */
extern undefined1 DAT_ffff26e0; /* 0xffff26e0 */
extern undefined1 DAT_ffff26e1; /* 0xffff26e1 */
extern undefined1 DAT_ffff26f4; /* 0xffff26f4 */
extern undefined1 DAT_ffff2705; /* 0xffff2705 */
extern undefined1 DAT_ffff2706; /* 0xffff2706 */
extern undefined1 DAT_ffff2707; /* 0xffff2707 */
extern undefined1 DAT_ffff270a; /* 0xffff270a */
extern undefined1 DAT_ffff270b; /* 0xffff270b */
extern undefined1 DAT_ffff270c; /* 0xffff270c */
extern undefined1 DAT_ffff2719; /* 0xffff2719 */
extern undefined1 DAT_ffff271a; /* 0xffff271a */
extern undefined1 DAT_ffff271e; /* 0xffff271e */
extern undefined1 DAT_ffff2726; /* 0xffff2726 */
extern undefined1 DAT_ffff2727; /* 0xffff2727 */
extern undefined1 DAT_ffff272b; /* 0xffff272b */
extern undefined1 DAT_ffff2734; /* 0xffff2734 */
extern undefined1 DAT_ffff2736; /* 0xffff2736 */
extern undefined1 DAT_ffff2753; /* 0xffff2753 */
extern undefined1 DAT_ffff2754; /* 0xffff2754 */
extern undefined1 DAT_ffff2755; /* 0xffff2755 */
extern undefined1 DAT_ffff2756; /* 0xffff2756 */
extern undefined1 DAT_ffff29a8; /* 0xffff29a8 */
extern undefined4 DAT_ffff29ac; /* 0xffff29ac */
extern undefined1 DAT_ffff2eba; /* 0xffff2eba */
extern undefined1 DAT_ffff2ebb; /* 0xffff2ebb */
extern undefined1 DAT_ffff2ebc; /* 0xffff2ebc */
extern undefined1 DAT_ffff2ebd; /* 0xffff2ebd */
extern undefined1 DAT_ffff2f50; /* 0xffff2f50 */
extern undefined1 DAT_ffff2f51; /* 0xffff2f51 */
extern undefined1 DAT_ffff2f52; /* 0xffff2f52 */
extern undefined1 DAT_ffff2f5b; /* 0xffff2f5b */
extern undefined1 DAT_ffff2f5c; /* 0xffff2f5c */
extern undefined2 DAT_ffff32d0; /* 0xffff32d0 */
extern undefined2 DAT_ffff32d2; /* 0xffff32d2 */
extern undefined2 DAT_ffff32d6; /* 0xffff32d6 */
extern undefined2 DAT_ffff32dc; /* 0xffff32dc */
extern undefined2 DAT_ffff32de; /* 0xffff32de */
extern undefined2 DAT_ffff32e2; /* 0xffff32e2 */
extern undefined2 DAT_ffff32e8; /* 0xffff32e8 */
extern undefined2 DAT_ffff32ea; /* 0xffff32ea */
extern undefined2 DAT_ffff32f2; /* 0xffff32f2 */
extern undefined2 DAT_ffff32f4; /* 0xffff32f4 */
extern undefined2 DAT_ffff32f8; /* 0xffff32f8 */
extern undefined2 DAT_ffff32fa; /* 0xffff32fa */
extern undefined2 DAT_ffff3306; /* 0xffff3306 */
extern undefined2 DAT_ffff33f4; /* 0xffff33f4 */
extern undefined2 DAT_ffff3b98; /* 0xffff3b98 */
extern undefined4 DAT_ffff43a4; /* 0xffff43a4 */
extern undefined2 DAT_ffff43ac; /* 0xffff43ac */
extern undefined2 DAT_ffff43ae; /* 0xffff43ae */
extern undefined2 DAT_ffff43b6; /* 0xffff43b6 */
extern undefined4 DAT_ffff43cc; /* 0xffff43cc */
extern undefined4 DAT_ffff43dc; /* 0xffff43dc */
extern undefined4 DAT_ffff43ec; /* 0xffff43ec */
extern undefined4 DAT_ffff43f0; /* 0xffff43f0 */
extern undefined4 DAT_ffff43f4; /* 0xffff43f4 */
extern undefined4 DAT_ffff43f8; /* 0xffff43f8 */
extern undefined4 DAT_ffff43fc; /* 0xffff43fc */
extern undefined2 DAT_ffff4470; /* 0xffff4470 */
extern undefined2 DAT_ffff4476; /* 0xffff4476 */
extern undefined2 DAT_ffff4478; /* 0xffff4478 */
extern undefined2 DAT_ffff4494; /* 0xffff4494 */
extern undefined2 DAT_ffff4496; /* 0xffff4496 */
extern undefined2 DAT_ffff4498; /* 0xffff4498 */
extern undefined2 DAT_ffff44b4; /* 0xffff44b4 */
extern undefined2 DAT_ffff44b8; /* 0xffff44b8 */
extern undefined2 DAT_ffff44ba; /* 0xffff44ba */
extern undefined2 DAT_ffff44be; /* 0xffff44be */
extern short app_a_raw; /* 0xffff44c4 [verified] accelerator pedal sensor A, AN0 >> 6 */
extern short app_b_raw; /* 0xffff44c6 [verified] accelerator pedal sensor B, AN16 >> 6 */
extern undefined2 DAT_ffff44c8; /* 0xffff44c8 */
extern undefined2 DAT_ffff44ca; /* 0xffff44ca */
extern undefined2 DAT_ffff44da; /* 0xffff44da */
extern undefined2 DAT_ffff44fa; /* 0xffff44fa */
extern undefined2 DAT_ffff4502; /* 0xffff4502 */
extern short demand_floor_45xx_inf; /* 0xffff4538 [inferred] floor for the total demand */
extern undefined2 DAT_ffff456e; /* 0xffff456e */
extern undefined2 DAT_ffff4572; /* 0xffff4572 */
extern undefined2 DAT_ffff4576; /* 0xffff4576 */
extern undefined2 DAT_ffff4584; /* 0xffff4584 */
extern short baro_pressure_inf; /* 0xffff45ba [inferred] 0.1 mmHg */
extern short manifold_pressure_inf; /* 0xffff45c8 [inferred] 0.1 mmHg */
extern undefined2 DAT_ffff45dc; /* 0xffff45dc */
extern undefined2 DAT_ffff45e6; /* 0xffff45e6 */
extern short coolant_temp_inf; /* 0xffff45f2 [inferred] 0.1 C */
extern undefined2 DAT_ffff4604; /* 0xffff4604 */
extern undefined2 DAT_ffff4606; /* 0xffff4606 */
extern undefined2 DAT_ffff4608; /* 0xffff4608 */
extern short motor_rpm; /* 0xffff4628 [verified] 0x111 B0B1 */
extern short hv_voltage; /* 0xffff462a [verified] 0.05 V (0x111 bytes 2-3 / 5) */
extern short cvt_echo_total_demand; /* 0xffff462c [verified] 0x13D B0B1, echoes 0x12F B2B3 */
extern short cvt_torque_ceiling; /* 0xffff462e [verified] 0x13D B5B6, 0.02 Nm; 8750 normal, 5250 in reverse */
extern short rx_13D_b2b3; /* 0xffff4630 [verified] meaning unknown */
extern short motor_torque_actual; /* 0xffff4632 [verified] 0x141 B4B5, 0.02 Nm */
extern short motor_torque_max; /* 0xffff4634 [verified] 0x141 B0B1, 0.02 Nm */
extern short motor_torque_min; /* 0xffff4636 [verified] 0x141 B2B3, 0.02 Nm */
extern undefined2 DAT_ffff4638; /* 0xffff4638 */
extern undefined2 DAT_ffff463a; /* 0xffff463a */
extern short battery_power; /* 0xffff463c [verified] 0x169 B0B1, W */
extern short battery_discharge_limit_169; /* 0xffff463e [verified] 0x169 B4B5, W */
extern short battery_charge_limit_169; /* 0xffff4640 [verified] 0x169 B2B3, W */
extern short battery_discharge_limit_179; /* 0xffff4642 [verified] 0x179 B2B3, W */
extern short battery_charge_limit_179; /* 0xffff4644 [verified] 0x179 B0B1, W */
extern short soc; /* 0xffff4646 [verified] 0x231 B2B3, 0.01 % */
extern short accessory_power; /* 0xffff4648 [verified] 0x231 B4B5, W (DC-DC load) */
extern short torque_max_261; /* 0xffff464a [verified] 0x261 B0B1, 0.02 Nm */
extern short torque_min_261; /* 0xffff464c [verified] 0x261 B2B3, 0.02 Nm */
extern short soc_307; /* 0xffff464e [verified] 0x307 B0 * 100 */
extern short rx_307_b2b3; /* 0xffff4650 [verified] SOC copy */
extern short temperature_307_inf; /* 0xffff4652 [inferred] 0x307 B1 * 10 - 400, 0.1 C */
extern undefined2 DAT_ffff4658; /* 0xffff4658 */
extern undefined2 DAT_ffff465a; /* 0xffff465a */
extern undefined2 DAT_ffff465c; /* 0xffff465c */
extern short pedal_a; /* 0xffff465e [verified] scaled pedal A */
extern undefined2 DAT_ffff4660; /* 0xffff4660 */
extern undefined2 DAT_ffff4662; /* 0xffff4662 */
extern short pedal_b; /* 0xffff4664 [verified] scaled pedal B */
extern short pedal_percent; /* 0xffff4666 [verified] 0.01 %, sent on F-CAN 0x13A */
extern short pedal_torque_path; /* 0xffff4668 [verified] pedal used by the torque path, 0..20000 */
extern undefined2 DAT_ffff466a; /* 0xffff466a */
extern undefined2 DAT_ffff466c; /* 0xffff466c */
extern undefined2 DAT_ffff466e; /* 0xffff466e */
extern undefined2 DAT_ffff4670; /* 0xffff4670 */
extern undefined2 DAT_ffff4672; /* 0xffff4672 */
extern undefined2 DAT_ffff4674; /* 0xffff4674 */
extern undefined2 DAT_ffff4676; /* 0xffff4676 */
extern undefined2 DAT_ffff4698; /* 0xffff4698 */
extern undefined2 DAT_ffff4790; /* 0xffff4790 */
extern undefined2 DAT_ffff47ce; /* 0xffff47ce */
extern undefined2 DAT_ffff47da; /* 0xffff47da */
extern undefined2 DAT_ffff47de; /* 0xffff47de */
extern undefined2 DAT_ffff47e4; /* 0xffff47e4 */
extern undefined2 DAT_ffff4802; /* 0xffff4802 */
extern undefined2 DAT_ffff480c; /* 0xffff480c */
extern undefined2 DAT_ffff480e; /* 0xffff480e */
extern undefined2 DAT_ffff4810; /* 0xffff4810 */
extern undefined2 DAT_ffff4812; /* 0xffff4812 */
extern undefined2 DAT_ffff4814; /* 0xffff4814 */
extern undefined2 DAT_ffff4816; /* 0xffff4816 */
extern short engine_rpm; /* 0xffff4832 [verified] crank speed */
extern undefined2 DAT_ffff483a; /* 0xffff483a */
extern undefined2 DAT_ffff4844; /* 0xffff4844 */
extern undefined2 DAT_ffff48ae; /* 0xffff48ae */
extern short vehicle_speed; /* 0xffff48b0 [verified] km/h */
extern undefined2 DAT_ffff48b4; /* 0xffff48b4 */
extern short intake_minus_baro_inf; /* 0xffff48ba [inferred] */
extern undefined2 DAT_ffff48c4; /* 0xffff48c4 */
extern undefined2 DAT_ffff4906; /* 0xffff4906 */
extern undefined2 DAT_ffff4980; /* 0xffff4980 */
extern undefined2 DAT_ffff4986; /* 0xffff4986 */
extern undefined2 DAT_ffff49ec; /* 0xffff49ec */
extern undefined2 DAT_ffff4a78; /* 0xffff4a78 */
extern undefined2 DAT_ffff4a8a; /* 0xffff4a8a */
extern undefined2 DAT_ffff4abc; /* 0xffff4abc */
extern undefined2 DAT_ffff4b26; /* 0xffff4b26 */
extern undefined2 DAT_ffff4b28; /* 0xffff4b28 */
extern undefined2 DAT_ffff4b2a; /* 0xffff4b2a */
extern undefined2 DAT_ffff4b32; /* 0xffff4b32 */
extern undefined2 DAT_ffff4b34; /* 0xffff4b34 */
extern undefined2 DAT_ffff4b38; /* 0xffff4b38 */
extern undefined2 DAT_ffff4b3a; /* 0xffff4b3a */
extern undefined2 DAT_ffff4b48; /* 0xffff4b48 */
extern undefined2 DAT_ffff4b4a; /* 0xffff4b4a */
extern undefined2 DAT_ffff4b4c; /* 0xffff4b4c */
extern undefined2 DAT_ffff4b4e; /* 0xffff4b4e */
extern undefined2 DAT_ffff4b50; /* 0xffff4b50 */
extern short catalyst_temp_inf; /* 0xffff4b52 [inferred] 0.1 C */
extern undefined2 DAT_ffff4b54; /* 0xffff4b54 */
extern undefined2 DAT_ffff4b56; /* 0xffff4b56 */
extern undefined2 DAT_ffff4b58; /* 0xffff4b58 */
extern undefined2 DAT_ffff4b5a; /* 0xffff4b5a */
extern undefined2 DAT_ffff4b5c; /* 0xffff4b5c */
extern undefined2 DAT_ffff4b5e; /* 0xffff4b5e */
extern undefined2 DAT_ffff4b60; /* 0xffff4b60 */
extern undefined2 DAT_ffff4b62; /* 0xffff4b62 */
extern undefined2 DAT_ffff4b64; /* 0xffff4b64 */
extern undefined2 DAT_ffff4b66; /* 0xffff4b66 */
extern undefined2 DAT_ffff4b68; /* 0xffff4b68 */
extern undefined2 DAT_ffff4b6a; /* 0xffff4b6a */
extern undefined2 DAT_ffff4b6c; /* 0xffff4b6c */
extern undefined2 DAT_ffff4b6e; /* 0xffff4b6e */
extern undefined2 DAT_ffff4b70; /* 0xffff4b70 */
extern undefined2 DAT_ffff4b78; /* 0xffff4b78 */
extern undefined2 DAT_ffff4b7a; /* 0xffff4b7a */
extern undefined2 DAT_ffff4b7c; /* 0xffff4b7c */
extern undefined2 DAT_ffff4b7e; /* 0xffff4b7e */
extern undefined2 DAT_ffff4b80; /* 0xffff4b80 */
extern undefined2 DAT_ffff4b82; /* 0xffff4b82 */
extern short map_minus_baro; /* 0xffff4bc0 [verified] 45C8 - 45BA, intake vacuum */
extern undefined2 DAT_ffff4bc8; /* 0xffff4bc8 */
extern undefined2 DAT_ffff4c20; /* 0xffff4c20 */
extern undefined2 DAT_ffff4c22; /* 0xffff4c22 */
extern short ev_entry_delay_inf; /* 0xffff4c24 [inferred] */
extern undefined2 DAT_ffff4c2a; /* 0xffff4c2a */
extern undefined2 DAT_ffff4c2c; /* 0xffff4c2c */
extern undefined2 DAT_ffff4c2e; /* 0xffff4c2e */
extern undefined2 DAT_ffff4c30; /* 0xffff4c30 */
extern short cylinder_idle_counter; /* 0xffff4c34 [verified] time limit counter, limit cal 0xDED8 */
extern undefined2 DAT_ffff4c5a; /* 0xffff4c5a */
extern undefined2 DAT_ffff4c66; /* 0xffff4c66 */
extern undefined2 DAT_ffff4c68; /* 0xffff4c68 */
extern undefined2 DAT_ffff4c6a; /* 0xffff4c6a */
extern undefined2 DAT_ffff4c6c; /* 0xffff4c6c */
extern undefined2 DAT_ffff4c84; /* 0xffff4c84 */
extern undefined2 DAT_ffff4c94; /* 0xffff4c94 */
extern undefined2 DAT_ffff4c96; /* 0xffff4c96 */
extern undefined2 DAT_ffff4cb6; /* 0xffff4cb6 */
extern undefined2 DAT_ffff4cb8; /* 0xffff4cb8 */
extern undefined2 DAT_ffff4cba; /* 0xffff4cba */
extern undefined2 DAT_ffff4cbc; /* 0xffff4cbc */
extern undefined2 DAT_ffff4cc6; /* 0xffff4cc6 */
extern short pedal_load; /* 0xffff4cc8 [verified] 16660 = full load */
extern undefined2 DAT_ffff4cca; /* 0xffff4cca */
extern undefined2 DAT_ffff4ccc; /* 0xffff4ccc */
extern undefined2 DAT_ffff4cce; /* 0xffff4cce */
extern undefined2 DAT_ffff4cd0; /* 0xffff4cd0 */
extern undefined2 DAT_ffff4cd2; /* 0xffff4cd2 */
extern undefined2 DAT_ffff4cd4; /* 0xffff4cd4 */
extern undefined2 DAT_ffff4cd6; /* 0xffff4cd6 */
extern undefined2 DAT_ffff4cd8; /* 0xffff4cd8 */
extern undefined2 DAT_ffff4cda; /* 0xffff4cda */
extern undefined2 DAT_ffff4cdc; /* 0xffff4cdc */
extern undefined2 DAT_ffff4cde; /* 0xffff4cde */
extern short idle_control_load_inf; /* 0xffff4ce0 [inferred] */
extern undefined2 DAT_ffff4ce6; /* 0xffff4ce6 */
extern undefined2 DAT_ffff4ce8; /* 0xffff4ce8 */
extern undefined2 DAT_ffff4cea; /* 0xffff4cea */
extern undefined2 DAT_ffff4cec; /* 0xffff4cec */
extern undefined2 DAT_ffff4cee; /* 0xffff4cee */
extern undefined2 DAT_ffff4cf0; /* 0xffff4cf0 */
extern undefined2 DAT_ffff4cf2; /* 0xffff4cf2 */
extern undefined2 DAT_ffff4cf4; /* 0xffff4cf4 */
extern undefined2 DAT_ffff4cf6; /* 0xffff4cf6 */
extern undefined2 DAT_ffff4cf8; /* 0xffff4cf8 */
extern undefined2 DAT_ffff4cfa; /* 0xffff4cfa */
extern undefined2 DAT_ffff4cfc; /* 0xffff4cfc */
extern undefined2 DAT_ffff4cfe; /* 0xffff4cfe */
extern undefined2 DAT_ffff4d00; /* 0xffff4d00 */
extern undefined2 DAT_ffff4d02; /* 0xffff4d02 */
extern undefined2 DAT_ffff4d04; /* 0xffff4d04 */
extern undefined2 DAT_ffff4d06; /* 0xffff4d06 */
extern undefined2 DAT_ffff4d08; /* 0xffff4d08 */
extern undefined2 DAT_ffff4d0a; /* 0xffff4d0a */
extern undefined2 DAT_ffff4d0c; /* 0xffff4d0c */
extern undefined2 DAT_ffff4d0e; /* 0xffff4d0e */
extern undefined2 DAT_ffff4d10; /* 0xffff4d10 */
extern undefined2 DAT_ffff4d12; /* 0xffff4d12 */
extern undefined2 DAT_ffff4d14; /* 0xffff4d14 */
extern undefined2 DAT_ffff4d16; /* 0xffff4d16 */
extern undefined2 DAT_ffff4d18; /* 0xffff4d18 */
extern undefined2 DAT_ffff4d1a; /* 0xffff4d1a */
extern short driver_load_request_value; /* 0xffff4d1e [verified] compared with the EV budget load 5830 */
extern undefined2 DAT_ffff4d20; /* 0xffff4d20 */
extern undefined2 DAT_ffff4d22; /* 0xffff4d22 */
extern undefined2 DAT_ffff4d24; /* 0xffff4d24 */
extern undefined2 DAT_ffff4d26; /* 0xffff4d26 */
extern undefined2 DAT_ffff4d28; /* 0xffff4d28 */
extern undefined2 DAT_ffff4d2a; /* 0xffff4d2a */
extern undefined2 DAT_ffff4d2c; /* 0xffff4d2c */
extern undefined2 DAT_ffff4d2e; /* 0xffff4d2e */
extern undefined2 DAT_ffff4d30; /* 0xffff4d30 */
extern undefined2 DAT_ffff4d32; /* 0xffff4d32 */
extern undefined2 DAT_ffff4d34; /* 0xffff4d34 */
extern undefined2 DAT_ffff4d36; /* 0xffff4d36 */
extern undefined2 DAT_ffff4d38; /* 0xffff4d38 */
extern undefined2 DAT_ffff4d3a; /* 0xffff4d3a */
extern undefined2 DAT_ffff4d3c; /* 0xffff4d3c */
extern undefined2 DAT_ffff4d3e; /* 0xffff4d3e */
extern undefined2 DAT_ffff4d40; /* 0xffff4d40 */
extern undefined2 DAT_ffff4d42; /* 0xffff4d42 */
extern undefined2 DAT_ffff4d44; /* 0xffff4d44 */
extern undefined2 DAT_ffff4d46; /* 0xffff4d46 */
extern undefined2 DAT_ffff4d48; /* 0xffff4d48 */
extern undefined2 DAT_ffff4d4a; /* 0xffff4d4a */
extern undefined2 DAT_ffff4d4c; /* 0xffff4d4c */
extern undefined2 DAT_ffff4d4e; /* 0xffff4d4e */
extern short pedal_or_cruise_load_value; /* 0xffff4d50 [verified] */
extern undefined2 DAT_ffff4d52; /* 0xffff4d52 */
extern undefined2 DAT_ffff4d54; /* 0xffff4d54 */
extern undefined2 DAT_ffff4d5a; /* 0xffff4d5a */
extern undefined2 DAT_ffff4d5c; /* 0xffff4d5c */
extern undefined2 DAT_ffff4d90; /* 0xffff4d90 */
extern short idle_target_rpm_a_inf; /* 0xffff4d92 [inferred] */
extern short idle_target_rpm_b_inf; /* 0xffff4d96 [inferred] */
extern undefined2 DAT_ffff4da4; /* 0xffff4da4 */
extern undefined2 DAT_ffff4da6; /* 0xffff4da6 */
extern undefined2 DAT_ffff4da8; /* 0xffff4da8 */
extern undefined2 DAT_ffff4f50; /* 0xffff4f50 */
extern undefined2 DAT_ffff4f52; /* 0xffff4f52 */
extern undefined2 DAT_ffff4f7a; /* 0xffff4f7a */
extern undefined2 DAT_ffff4f86; /* 0xffff4f86 */
extern undefined2 DAT_ffff504a; /* 0xffff504a */
extern undefined2 DAT_ffff5064; /* 0xffff5064 */
extern undefined2 DAT_ffff50be; /* 0xffff50be */
extern undefined2 DAT_ffff510c; /* 0xffff510c */
extern undefined2 DAT_ffff510e; /* 0xffff510e */
extern undefined2 DAT_ffff5150; /* 0xffff5150 */
extern undefined2 DAT_ffff5168; /* 0xffff5168 */
extern undefined2 DAT_ffff5192; /* 0xffff5192 */
extern undefined2 DAT_ffff519c; /* 0xffff519c */
extern undefined2 DAT_ffff5210; /* 0xffff5210 */
extern undefined2 DAT_ffff5220; /* 0xffff5220 */
extern undefined2 DAT_ffff55c4; /* 0xffff55c4 */
extern undefined2 DAT_ffff55ca; /* 0xffff55ca */
extern undefined2 DAT_ffff55cc; /* 0xffff55cc */
extern undefined2 DAT_ffff55ce; /* 0xffff55ce */
extern undefined2 DAT_ffff5608; /* 0xffff5608 */
extern undefined2 DAT_ffff5686; /* 0xffff5686 */
extern undefined2 DAT_ffff568c; /* 0xffff568c */
extern undefined2 DAT_ffff568e; /* 0xffff568e */
extern undefined2 DAT_ffff5690; /* 0xffff5690 */
extern undefined2 DAT_ffff5692; /* 0xffff5692 */
extern undefined2 DAT_ffff5706; /* 0xffff5706 */
extern undefined2 DAT_ffff5708; /* 0xffff5708 */
extern undefined2 DAT_ffff570a; /* 0xffff570a */
extern undefined2 DAT_ffff570c; /* 0xffff570c */
extern undefined2 DAT_ffff570e; /* 0xffff570e */
extern undefined2 DAT_ffff5710; /* 0xffff5710 */
extern short engine_rpm_ima_inf; /* 0xffff5712 [inferred] */
extern undefined2 DAT_ffff5714; /* 0xffff5714 */
extern undefined2 DAT_ffff5716; /* 0xffff5716 */
extern undefined2 DAT_ffff5718; /* 0xffff5718 */
extern undefined2 DAT_ffff571a; /* 0xffff571a */
extern undefined2 DAT_ffff571c; /* 0xffff571c */
extern undefined2 DAT_ffff571e; /* 0xffff571e */
extern undefined2 DAT_ffff5720; /* 0xffff5720 */
extern undefined2 DAT_ffff5722; /* 0xffff5722 */
extern short battery_power_filtered; /* 0xffff5724 [verified] filtered 463C */
extern undefined2 DAT_ffff5726; /* 0xffff5726 */
extern undefined2 DAT_ffff5728; /* 0xffff5728 */
extern short accessory_power_filtered; /* 0xffff572a [verified] filtered 4648 */
extern undefined2 DAT_ffff572c; /* 0xffff572c */
extern undefined2 DAT_ffff572e; /* 0xffff572e */
extern undefined2 DAT_ffff5730; /* 0xffff5730 */
extern undefined2 DAT_ffff5732; /* 0xffff5732 */
extern undefined2 DAT_ffff5734; /* 0xffff5734 */
extern undefined2 DAT_ffff5736; /* 0xffff5736 */
extern short motor_cmd_max; /* 0xffff5738 [verified] 0.02 Nm */
extern short motor_cmd_min; /* 0xffff573a [verified] 0.02 Nm */
extern undefined2 DAT_ffff573c; /* 0xffff573c */
extern undefined2 DAT_ffff573e; /* 0xffff573e */
extern undefined2 DAT_ffff5740; /* 0xffff5740 */
extern undefined2 DAT_ffff5742; /* 0xffff5742 */
extern undefined2 DAT_ffff5744; /* 0xffff5744 */
extern undefined2 DAT_ffff5746; /* 0xffff5746 */
extern undefined2 DAT_ffff5748; /* 0xffff5748 */
extern undefined2 DAT_ffff574a; /* 0xffff574a */
extern undefined2 DAT_ffff574c; /* 0xffff574c */
extern undefined2 DAT_ffff574e; /* 0xffff574e */
extern undefined2 DAT_ffff5750; /* 0xffff5750 */
extern undefined2 DAT_ffff5752; /* 0xffff5752 */
extern undefined2 DAT_ffff5754; /* 0xffff5754 */
extern undefined2 DAT_ffff5756; /* 0xffff5756 */
extern short assist_ceiling; /* 0xffff5758 [verified] min(575C, 464A, 4634) */
extern short regen_floor; /* 0xffff575a [verified] max(575E, 464C, 4636) */
extern short assist_map_torque; /* 0xffff575c [verified] from map 0x18250 */
extern short regen_map_torque; /* 0xffff575e [verified] from map 0x1825C */
extern undefined2 DAT_ffff5760; /* 0xffff5760 */
extern undefined2 DAT_ffff5762; /* 0xffff5762 */
extern undefined2 DAT_ffff5764; /* 0xffff5764 */
extern undefined2 DAT_ffff5766; /* 0xffff5766 */
extern undefined2 DAT_ffff5768; /* 0xffff5768 */
extern undefined2 DAT_ffff576a; /* 0xffff576a */
extern undefined2 DAT_ffff576c; /* 0xffff576c */
extern undefined2 DAT_ffff5780; /* 0xffff5780 */
extern short charge_power_target_sel_inf; /* 0xffff578e [inferred] */
extern undefined2 DAT_ffff5790; /* 0xffff5790 */
extern short battery_power_cap_assist; /* 0xffff5792 [verified] W */
extern undefined2 DAT_ffff5794; /* 0xffff5794 */
extern short battery_power_cap_regen; /* 0xffff5796 [verified] W */
extern undefined2 DAT_ffff5798; /* 0xffff5798 */
extern undefined2 DAT_ffff579a; /* 0xffff579a */
extern short battery_power_target_inf; /* 0xffff579c [inferred] W */
extern undefined2 DAT_ffff579e; /* 0xffff579e */
extern short idle_charge_target_inf; /* 0xffff57a0 [inferred] W */
extern undefined2 DAT_ffff57a2; /* 0xffff57a2 */
extern undefined2 DAT_ffff57a4; /* 0xffff57a4 */
extern short cruise_charge_target_value_inf; /* 0xffff57a6 [inferred] W */
extern undefined2 DAT_ffff57a8; /* 0xffff57a8 */
extern undefined2 DAT_ffff57aa; /* 0xffff57aa */
extern undefined2 DAT_ffff57ac; /* 0xffff57ac */
extern undefined2 DAT_ffff57ae; /* 0xffff57ae */
extern undefined2 DAT_ffff57b0; /* 0xffff57b0 */
extern undefined2 DAT_ffff57b2; /* 0xffff57b2 */
extern undefined2 DAT_ffff57b4; /* 0xffff57b4 */
extern undefined2 DAT_ffff57b6; /* 0xffff57b6 */
extern undefined2 DAT_ffff57b8; /* 0xffff57b8 */
extern undefined2 DAT_ffff57d8; /* 0xffff57d8 */
extern undefined2 DAT_ffff57da; /* 0xffff57da */
extern undefined2 DAT_ffff57dc; /* 0xffff57dc */
extern undefined2 DAT_ffff57de; /* 0xffff57de */
extern undefined2 DAT_ffff57e0; /* 0xffff57e0 */
extern undefined2 DAT_ffff57e2; /* 0xffff57e2 */
extern undefined2 DAT_ffff57e4; /* 0xffff57e4 */
extern undefined2 DAT_ffff57e6; /* 0xffff57e6 */
extern undefined2 DAT_ffff57e8; /* 0xffff57e8 */
extern short idle_charge_torque_inf; /* 0xffff57ea [inferred] */
extern undefined2 DAT_ffff57ec; /* 0xffff57ec */
extern short torque_request_idle; /* 0xffff57ee [verified] used in mode 0x22 */
extern undefined2 DAT_ffff57f0; /* 0xffff57f0 */
extern undefined2 DAT_ffff57f2; /* 0xffff57f2 */
extern undefined2 DAT_ffff57f4; /* 0xffff57f4 */
extern undefined2 DAT_ffff57f6; /* 0xffff57f6 */
extern undefined2 DAT_ffff57f8; /* 0xffff57f8 */
extern short torque_request_auto_stop; /* 0xffff57fa [verified] used in mode 0x23 */
extern undefined2 DAT_ffff57fc; /* 0xffff57fc */
extern undefined2 DAT_ffff580c; /* 0xffff580c */
extern undefined2 DAT_ffff580e; /* 0xffff580e */
extern short start_pi_integrator; /* 0xffff5814 [verified] */
extern undefined2 DAT_ffff5816; /* 0xffff5816 */
extern undefined2 DAT_ffff5818; /* 0xffff5818 */
extern undefined2 DAT_ffff581a; /* 0xffff581a */
extern undefined2 DAT_ffff581c; /* 0xffff581c */
extern undefined2 DAT_ffff581e; /* 0xffff581e */
extern short start_target_rpm; /* 0xffff5820 [verified] */
extern undefined2 DAT_ffff5822; /* 0xffff5822 */
extern short torque_request_start; /* 0xffff5824 [verified] used in mode 0x21 */
extern undefined2 DAT_ffff5826; /* 0xffff5826 */
extern undefined2 DAT_ffff5828; /* 0xffff5828 */
extern undefined2 DAT_ffff582a; /* 0xffff582a */
extern undefined2 DAT_ffff582c; /* 0xffff582c */
extern undefined2 DAT_ffff582e; /* 0xffff582e */
extern short ev_exit_load; /* 0xffff5830 [verified] driver load above this ends EV */
extern short ev_exit_load_hysteresis; /* 0xffff5832 [verified] */
extern undefined2 DAT_ffff5834; /* 0xffff5834 */
extern undefined2 DAT_ffff5836; /* 0xffff5836 */
extern undefined2 DAT_ffff5838; /* 0xffff5838 */
extern undefined2 DAT_ffff583a; /* 0xffff583a */
extern undefined2 DAT_ffff583c; /* 0xffff583c */
extern undefined2 DAT_ffff583e; /* 0xffff583e */
extern undefined2 DAT_ffff5840; /* 0xffff5840 */
extern undefined2 DAT_ffff5842; /* 0xffff5842 */
extern undefined2 DAT_ffff5844; /* 0xffff5844 */
extern undefined2 DAT_ffff584a; /* 0xffff584a */
extern undefined2 DAT_ffff5880; /* 0xffff5880 */
extern undefined2 DAT_ffff5898; /* 0xffff5898 */
extern undefined2 DAT_ffff589a; /* 0xffff589a */
extern undefined2 DAT_ffff589c; /* 0xffff589c */
extern undefined2 DAT_ffff589e; /* 0xffff589e */
extern undefined2 DAT_ffff58a0; /* 0xffff58a0 */
extern short pedal_blend_threshold_inf; /* 0xffff58a2 [inferred] */
extern undefined2 DAT_ffff58a4; /* 0xffff58a4 */
extern undefined2 DAT_ffff58a6; /* 0xffff58a6 */
extern undefined2 DAT_ffff58a8; /* 0xffff58a8 */
extern undefined2 DAT_ffff58aa; /* 0xffff58aa */
extern undefined2 DAT_ffff58ac; /* 0xffff58ac */
extern undefined2 DAT_ffff58ae; /* 0xffff58ae */
extern undefined2 DAT_ffff58b0; /* 0xffff58b0 */
extern short total_torque_demand_raw; /* 0xffff58b2 [verified] 0x12F B2B3, 0.02 Nm */
extern short engine_part_of_demand_inf; /* 0xffff58b4 [inferred] */
extern short motor_part_of_demand_inf; /* 0xffff58b6 [inferred] */
extern short total_torque_demand_limited; /* 0xffff58b8 [verified] after the CVT ceiling */
extern undefined2 DAT_ffff58ba; /* 0xffff58ba */
extern undefined2 DAT_ffff58bc; /* 0xffff58bc */
extern undefined2 DAT_ffff58be; /* 0xffff58be */
extern undefined2 DAT_ffff58c0; /* 0xffff58c0 */
extern undefined2 DAT_ffff58c2; /* 0xffff58c2 */
extern undefined2 DAT_ffff58c4; /* 0xffff58c4 */
extern undefined2 DAT_ffff58c6; /* 0xffff58c6 */
extern undefined2 DAT_ffff58c8; /* 0xffff58c8 */
extern short engine_torque_demand_inf; /* 0xffff58ca [inferred] */
extern undefined2 DAT_ffff58cc; /* 0xffff58cc */
extern undefined2 DAT_ffff58ce; /* 0xffff58ce */
extern undefined2 DAT_ffff58d0; /* 0xffff58d0 */
extern undefined2 DAT_ffff58d2; /* 0xffff58d2 */
extern undefined2 DAT_ffff58d4; /* 0xffff58d4 */
extern undefined2 DAT_ffff58d6; /* 0xffff58d6 */
extern short engine_friction_torque_inf; /* 0xffff58d8 [inferred] from table 0x1AE3C */
extern undefined2 DAT_ffff58da; /* 0xffff58da */
extern undefined2 DAT_ffff58dc; /* 0xffff58dc */
extern undefined2 DAT_ffff58de; /* 0xffff58de */
extern short engine_torque_target; /* 0xffff58e0 [verified] 58B8 - 5908 */
extern undefined2 DAT_ffff58e2; /* 0xffff58e2 */
extern undefined2 DAT_ffff58e4; /* 0xffff58e4 */
extern undefined2 DAT_ffff58e6; /* 0xffff58e6 */
extern short assist_candidate_cruise; /* 0xffff58e8 [verified] */
extern undefined2 DAT_ffff58ea; /* 0xffff58ea */
extern undefined2 DAT_ffff58ec; /* 0xffff58ec */
extern undefined2 DAT_ffff58ee; /* 0xffff58ee */
extern undefined2 DAT_ffff58f0; /* 0xffff58f0 */
extern short assist_selected; /* 0xffff58f2 [verified] largest enabled candidate */
extern undefined2 DAT_ffff58f4; /* 0xffff58f4 */
extern short assist_candidate_wot_inf; /* 0xffff58f6 [inferred] */
extern undefined2 DAT_ffff58f8; /* 0xffff58f8 */
extern undefined2 DAT_ffff58fa; /* 0xffff58fa */
extern short assist_candidate_speed_inf; /* 0xffff58fc [inferred] */
extern undefined2 DAT_ffff58fe; /* 0xffff58fe */
extern short assist_candidate_rpm_inf; /* 0xffff5900 [inferred] */
extern undefined2 DAT_ffff5902; /* 0xffff5902 */
extern undefined2 DAT_ffff5904; /* 0xffff5904 */
extern short motor_demand; /* 0xffff5906 [verified] */
extern short motor_share; /* 0xffff5908 [verified] subtracted from total demand to give the engine target */
extern undefined2 DAT_ffff590a; /* 0xffff590a */
extern undefined2 DAT_ffff590c; /* 0xffff590c */
extern undefined2 DAT_ffff590e; /* 0xffff590e */
extern undefined2 DAT_ffff5910; /* 0xffff5910 */
extern undefined2 DAT_ffff5912; /* 0xffff5912 */
extern undefined2 DAT_ffff5914; /* 0xffff5914 */
extern undefined2 DAT_ffff5916; /* 0xffff5916 */
extern undefined2 DAT_ffff5918; /* 0xffff5918 */
extern undefined2 DAT_ffff591a; /* 0xffff591a */
extern undefined2 DAT_ffff591c; /* 0xffff591c */
extern undefined2 DAT_ffff591e; /* 0xffff591e */
extern undefined2 DAT_ffff5920; /* 0xffff5920 */
extern undefined2 DAT_ffff5922; /* 0xffff5922 */
extern undefined2 DAT_ffff5924; /* 0xffff5924 */
extern short regen_torque_target; /* 0xffff5926 [verified] */
extern undefined2 DAT_ffff5928; /* 0xffff5928 */
extern short motor_target_unfiltered; /* 0xffff592a [verified] */
extern short torque_request_drive; /* 0xffff592c [verified] used in mode 0x40, 0.02 Nm */
extern undefined2 DAT_ffff592e; /* 0xffff592e */
extern undefined2 DAT_ffff5930; /* 0xffff5930 */
extern undefined2 DAT_ffff5940; /* 0xffff5940 */
extern short torque_request_115; /* 0xffff5942 [verified] final request, 0x115 B1B2, 0.02 Nm */
extern undefined2 DAT_ffff5944; /* 0xffff5944 */
extern undefined2 DAT_ffff5946; /* 0xffff5946 */
extern undefined2 DAT_ffff5948; /* 0xffff5948 */
extern undefined2 DAT_ffff594a; /* 0xffff594a */
extern short motor_window_max; /* 0xffff594c [verified] 0.02 Nm */
extern short motor_window_min; /* 0xffff594e [verified] 0.02 Nm */
extern undefined2 DAT_ffff5950; /* 0xffff5950 */
extern undefined2 DAT_ffff5952; /* 0xffff5952 */
extern undefined2 DAT_ffff5954; /* 0xffff5954 */
extern undefined2 DAT_ffff5956; /* 0xffff5956 */
extern undefined2 DAT_ffff5958; /* 0xffff5958 */
extern undefined2 DAT_ffff595a; /* 0xffff595a */
extern undefined2 DAT_ffff595c; /* 0xffff595c */
extern undefined2 DAT_ffff595e; /* 0xffff595e */
extern undefined2 DAT_ffff5960; /* 0xffff5960 */
extern undefined2 DAT_ffff5962; /* 0xffff5962 */
extern undefined2 DAT_ffff5964; /* 0xffff5964 */
extern undefined2 DAT_ffff5966; /* 0xffff5966 */
extern short motor_window2_max_inf; /* 0xffff5968 [inferred] */
extern short motor_window2_min_inf; /* 0xffff596a [inferred] */
extern undefined2 DAT_ffff596c; /* 0xffff596c */
extern undefined2 DAT_ffff596e; /* 0xffff596e */
extern undefined2 DAT_ffff5970; /* 0xffff5970 */
extern undefined2 DAT_ffff5972; /* 0xffff5972 */
extern undefined2 DAT_ffff5974; /* 0xffff5974 */
extern undefined2 DAT_ffff5976; /* 0xffff5976 */
extern undefined2 DAT_ffff5978; /* 0xffff5978 */
extern undefined2 DAT_ffff597a; /* 0xffff597a */
extern undefined2 DAT_ffff597c; /* 0xffff597c */
extern undefined2 DAT_ffff597e; /* 0xffff597e */
extern undefined2 DAT_ffff5980; /* 0xffff5980 */
extern undefined2 DAT_ffff5982; /* 0xffff5982 */
extern short charge_torque_value_inf; /* 0xffff5984 [inferred] */
extern undefined2 DAT_ffff5986; /* 0xffff5986 */
extern undefined2 DAT_ffff5988; /* 0xffff5988 */
extern short ev_torque_budget; /* 0xffff598a [verified] min(598C, 594C) */
extern short ev_torque_budget_raw; /* 0xffff598c [verified] from map 0x1BE6C or 0x1BE80 */
extern undefined2 DAT_ffff5a9a; /* 0xffff5a9a */
extern undefined2 DAT_ffff5b06; /* 0xffff5b06 */
extern undefined1 DAT_ffff6b30; /* 0xffff6b30 */
extern undefined1 DAT_ffff6b36; /* 0xffff6b36 */
extern undefined1 DAT_ffff6b37; /* 0xffff6b37 */
extern byte brake_switch; /* 0xffff6b46 [verified] sent as F-CAN 0x17C B4 b0 */
extern undefined1 DAT_ffff6b49; /* 0xffff6b49 */
extern undefined1 DAT_ffff6b5a; /* 0xffff6b5a */
extern undefined1 DAT_ffff6bb5; /* 0xffff6bb5 */
extern undefined1 DAT_ffff6bb6; /* 0xffff6bb6 */
extern undefined1 DAT_ffff6bb9; /* 0xffff6bb9 */
extern undefined1 DAT_ffff6bbe; /* 0xffff6bbe */
extern undefined1 DAT_ffff6bc7; /* 0xffff6bc7 */
extern byte ev_permit_unknown_6bca; /* 0xffff6bca [verified] required by the EV permit; no writer found, meaning unknown */
extern undefined1 DAT_ffff6be8; /* 0xffff6be8 */
extern undefined1 DAT_ffff6c06; /* 0xffff6c06 */
extern undefined1 DAT_ffff6c2d; /* 0xffff6c2d */
extern undefined1 DAT_ffff6c2f; /* 0xffff6c2f */
extern undefined1 DAT_ffff6c30; /* 0xffff6c30 */
extern undefined1 DAT_ffff6c32; /* 0xffff6c32 */
extern undefined1 DAT_ffff6c34; /* 0xffff6c34 */
extern undefined1 DAT_ffff6c44; /* 0xffff6c44 */
extern undefined1 DAT_ffff6c8f; /* 0xffff6c8f */
extern undefined1 DAT_ffff6c99; /* 0xffff6c99 */
extern undefined1 DAT_ffff6cc4; /* 0xffff6cc4 */
extern undefined1 DAT_ffff6cc5; /* 0xffff6cc5 */
extern undefined1 DAT_ffff6cc7; /* 0xffff6cc7 */
extern undefined1 DAT_ffff6cc8; /* 0xffff6cc8 */
extern undefined1 DAT_ffff6cc9; /* 0xffff6cc9 */
extern undefined1 DAT_ffff6cca; /* 0xffff6cca */
extern undefined1 DAT_ffff6ccc; /* 0xffff6ccc */
extern undefined1 DAT_ffff6cce; /* 0xffff6cce */
extern undefined1 DAT_ffff6cd2; /* 0xffff6cd2 */
extern byte vsa_status; /* 0xffff6cd3 [verified] 0x1AA B2 bits 1:0; EV needs 1 */
extern undefined1 DAT_ffff6cd4; /* 0xffff6cd4 */
extern undefined1 DAT_ffff6cd8; /* 0xffff6cd8 */
extern undefined1 DAT_ffff6ce0; /* 0xffff6ce0 */
extern undefined1 DAT_ffff6d31; /* 0xffff6d31 */
extern undefined1 DAT_ffff6d40; /* 0xffff6d40 */
extern undefined1 DAT_ffff6d41; /* 0xffff6d41 */
extern undefined1 DAT_ffff6d43; /* 0xffff6d43 */
extern undefined1 DAT_ffff6d44; /* 0xffff6d44 */
extern undefined1 DAT_ffff6d45; /* 0xffff6d45 */
extern byte cvt_range_flag; /* 0xffff6d46 [verified] 0x13D B4 b5, probably D range */
extern undefined1 DAT_ffff6d47; /* 0xffff6d47 */
extern undefined1 DAT_ffff6d48; /* 0xffff6d48 */
extern undefined1 DAT_ffff6d49; /* 0xffff6d49 */
extern undefined1 DAT_ffff6d4a; /* 0xffff6d4a */
extern undefined1 DAT_ffff6d4b; /* 0xffff6d4b */
extern undefined1 DAT_ffff6d4d; /* 0xffff6d4d */
extern undefined1 DAT_ffff6d4e; /* 0xffff6d4e */
extern undefined1 DAT_ffff6d4f; /* 0xffff6d4f */
extern undefined1 DAT_ffff6d50; /* 0xffff6d50 */
extern undefined1 DAT_ffff6d52; /* 0xffff6d52 */
extern undefined1 DAT_ffff6d54; /* 0xffff6d54 */
extern undefined1 DAT_ffff6d55; /* 0xffff6d55 */
extern undefined1 DAT_ffff6d56; /* 0xffff6d56 */
extern undefined1 DAT_ffff6d58; /* 0xffff6d58 */
extern undefined1 DAT_ffff6d59; /* 0xffff6d59 */
extern undefined1 DAT_ffff6d5a; /* 0xffff6d5a */
extern undefined1 DAT_ffff6d5b; /* 0xffff6d5b */
extern undefined1 DAT_ffff6d5c; /* 0xffff6d5c */
extern undefined1 DAT_ffff6d5e; /* 0xffff6d5e */
extern undefined1 DAT_ffff6d5f; /* 0xffff6d5f */
extern undefined1 DAT_ffff6d60; /* 0xffff6d60 */
extern undefined1 DAT_ffff6d62; /* 0xffff6d62 */
extern undefined1 DAT_ffff6d63; /* 0xffff6d63 */
extern undefined1 DAT_ffff6d64; /* 0xffff6d64 */
extern undefined1 DAT_ffff6d65; /* 0xffff6d65 */
extern undefined1 DAT_ffff6d66; /* 0xffff6d66 */
extern undefined1 DAT_ffff6d67; /* 0xffff6d67 */
extern undefined1 DAT_ffff6d68; /* 0xffff6d68 */
extern undefined1 DAT_ffff6d69; /* 0xffff6d69 */
extern undefined1 DAT_ffff6d6b; /* 0xffff6d6b */
extern undefined1 DAT_ffff6d6c; /* 0xffff6d6c */
extern undefined1 DAT_ffff6d6d; /* 0xffff6d6d */
extern undefined1 DAT_ffff6d6e; /* 0xffff6d6e */
extern undefined1 DAT_ffff6d70; /* 0xffff6d70 */
extern undefined1 DAT_ffff6d71; /* 0xffff6d71 */
extern undefined1 DAT_ffff6d72; /* 0xffff6d72 */
extern undefined1 DAT_ffff6d74; /* 0xffff6d74 */
extern undefined1 DAT_ffff6d76; /* 0xffff6d76 */
extern undefined1 DAT_ffff6d77; /* 0xffff6d77 */
extern undefined1 DAT_ffff6d78; /* 0xffff6d78 */
extern undefined1 DAT_ffff6d79; /* 0xffff6d79 */
extern undefined1 DAT_ffff6d7a; /* 0xffff6d7a */
extern undefined1 DAT_ffff6d7b; /* 0xffff6d7b */
extern undefined1 DAT_ffff6d7c; /* 0xffff6d7c */
extern undefined1 DAT_ffff6d7e; /* 0xffff6d7e */
extern undefined1 DAT_ffff6d7f; /* 0xffff6d7f */
extern undefined1 DAT_ffff6d80; /* 0xffff6d80 */
extern undefined1 DAT_ffff6d81; /* 0xffff6d81 */
extern undefined1 DAT_ffff6d82; /* 0xffff6d82 */
extern undefined1 DAT_ffff6d83; /* 0xffff6d83 */
extern undefined1 DAT_ffff6d84; /* 0xffff6d84 */
extern undefined1 DAT_ffff6d85; /* 0xffff6d85 */
extern undefined1 DAT_ffff6d86; /* 0xffff6d86 */
extern undefined1 DAT_ffff6d87; /* 0xffff6d87 */
extern undefined1 DAT_ffff6d88; /* 0xffff6d88 */
extern undefined1 DAT_ffff6d89; /* 0xffff6d89 */
extern undefined1 DAT_ffff6d8a; /* 0xffff6d8a */
extern undefined1 DAT_ffff6d8b; /* 0xffff6d8b */
extern undefined1 DAT_ffff6d8c; /* 0xffff6d8c */
extern undefined1 DAT_ffff6d8d; /* 0xffff6d8d */
extern undefined1 DAT_ffff6d8e; /* 0xffff6d8e */
extern undefined1 DAT_ffff6d8f; /* 0xffff6d8f */
extern undefined1 DAT_ffff6d90; /* 0xffff6d90 */
extern undefined1 DAT_ffff6d93; /* 0xffff6d93 */
extern undefined1 DAT_ffff6d94; /* 0xffff6d94 */
extern undefined1 DAT_ffff6d95; /* 0xffff6d95 */
extern undefined1 DAT_ffff6d98; /* 0xffff6d98 */
extern undefined1 DAT_ffff6d99; /* 0xffff6d99 */
extern byte mcm_can_fault_latch; /* 0xffff6d9a [verified] any of the seven MCM frames lost; cleared only at init */
extern undefined1 DAT_ffff6d9b; /* 0xffff6d9b */
extern undefined1 DAT_ffff6d9d; /* 0xffff6d9d */
extern undefined1 DAT_ffff6d9e; /* 0xffff6d9e */
extern undefined1 DAT_ffff6d9f; /* 0xffff6d9f */
extern undefined1 DAT_ffff6da0; /* 0xffff6da0 */
extern undefined1 DAT_ffff6da1; /* 0xffff6da1 */
extern undefined1 DAT_ffff6da2; /* 0xffff6da2 */
extern undefined1 DAT_ffff6da3; /* 0xffff6da3 */
extern undefined1 DAT_ffff6da4; /* 0xffff6da4 */
extern undefined1 DAT_ffff6da5; /* 0xffff6da5 */
extern undefined1 DAT_ffff6da6; /* 0xffff6da6 */
extern undefined1 DAT_ffff6da7; /* 0xffff6da7 */
extern undefined1 DAT_ffff6da8; /* 0xffff6da8 */
extern undefined1 DAT_ffff6da9; /* 0xffff6da9 */
extern undefined1 DAT_ffff6daa; /* 0xffff6daa */
extern undefined1 DAT_ffff6dad; /* 0xffff6dad */
extern undefined1 DAT_ffff6dae; /* 0xffff6dae */
extern undefined1 DAT_ffff6db0; /* 0xffff6db0 */
extern undefined1 DAT_ffff6db1; /* 0xffff6db1 */
extern undefined1 DAT_ffff6db4; /* 0xffff6db4 */
extern byte cvt_can_fault_latch; /* 0xffff6db5 [verified] */
extern undefined1 DAT_ffff6db7; /* 0xffff6db7 */
extern undefined1 DAT_ffff6dba; /* 0xffff6dba */
extern undefined1 DAT_ffff6dbb; /* 0xffff6dbb */
extern undefined1 DAT_ffff6dc6; /* 0xffff6dc6 */
extern undefined1 DAT_ffff6dc7; /* 0xffff6dc7 */
extern undefined1 DAT_ffff6dc8; /* 0xffff6dc8 */
extern undefined1 DAT_ffff6dc9; /* 0xffff6dc9 */
extern undefined1 DAT_ffff6dca; /* 0xffff6dca */
extern undefined1 DAT_ffff6dcb; /* 0xffff6dcb */
extern undefined1 DAT_ffff6dcc; /* 0xffff6dcc */
extern undefined1 DAT_ffff6dcd; /* 0xffff6dcd */
extern undefined1 DAT_ffff6dce; /* 0xffff6dce */
extern undefined1 DAT_ffff6dcf; /* 0xffff6dcf */
extern undefined1 DAT_ffff6dd5; /* 0xffff6dd5 */
extern undefined1 DAT_ffff6dd6; /* 0xffff6dd6 */
extern undefined1 DAT_ffff6dd7; /* 0xffff6dd7 */
extern undefined1 DAT_ffff6ddc; /* 0xffff6ddc */
extern undefined1 DAT_ffff6de5; /* 0xffff6de5 */
extern undefined1 DAT_ffff6e0e; /* 0xffff6e0e */
extern undefined1 DAT_ffff6e3c; /* 0xffff6e3c */
extern undefined1 DAT_ffff6e4a; /* 0xffff6e4a */
extern undefined1 DAT_ffff6e4b; /* 0xffff6e4b */
extern undefined1 DAT_ffff6e61; /* 0xffff6e61 */
extern undefined1 DAT_ffff6e62; /* 0xffff6e62 */
extern undefined1 DAT_ffff6e8c; /* 0xffff6e8c */
extern undefined1 DAT_ffff6e9c; /* 0xffff6e9c */
extern undefined1 DAT_ffff6f1b; /* 0xffff6f1b */
extern undefined1 DAT_ffff6f22; /* 0xffff6f22 */
extern undefined1 DAT_ffff6f32; /* 0xffff6f32 */
extern undefined1 DAT_ffff6f50; /* 0xffff6f50 */
extern undefined1 DAT_ffff6f63; /* 0xffff6f63 */
extern undefined1 DAT_ffff6f64; /* 0xffff6f64 */
extern undefined1 DAT_ffff6fb7; /* 0xffff6fb7 */
extern undefined1 DAT_ffff6fd0; /* 0xffff6fd0 */
extern undefined1 DAT_ffff6fd1; /* 0xffff6fd1 */
extern undefined1 DAT_ffff6fd9; /* 0xffff6fd9 */
extern undefined1 DAT_ffff6fdd; /* 0xffff6fdd */
extern undefined1 DAT_ffff6fe2; /* 0xffff6fe2 */
extern undefined1 DAT_ffff6fed; /* 0xffff6fed */
extern undefined1 DAT_ffff6ffc; /* 0xffff6ffc */
extern undefined1 DAT_ffff7000; /* 0xffff7000 */
extern undefined1 DAT_ffff700c; /* 0xffff700c */
extern undefined1 DAT_ffff701f; /* 0xffff701f */
extern undefined1 DAT_ffff702f; /* 0xffff702f */
extern undefined1 DAT_ffff705d; /* 0xffff705d */
extern undefined1 DAT_ffff705f; /* 0xffff705f */
extern undefined1 DAT_ffff7088; /* 0xffff7088 */
extern undefined1 DAT_ffff709a; /* 0xffff709a */
extern undefined1 DAT_ffff70c2; /* 0xffff70c2 */
extern undefined1 DAT_ffff70c3; /* 0xffff70c3 */
extern undefined1 DAT_ffff70c4; /* 0xffff70c4 */
extern undefined1 DAT_ffff70c5; /* 0xffff70c5 */
extern undefined1 DAT_ffff70c8; /* 0xffff70c8 */
extern undefined1 DAT_ffff70ca; /* 0xffff70ca */
extern undefined1 DAT_ffff70cb; /* 0xffff70cb */
extern undefined1 DAT_ffff70cc; /* 0xffff70cc */
extern undefined1 DAT_ffff70cd; /* 0xffff70cd */
extern undefined1 DAT_ffff70ce; /* 0xffff70ce */
extern undefined1 DAT_ffff70cf; /* 0xffff70cf */
extern undefined1 DAT_ffff70d1; /* 0xffff70d1 */
extern undefined1 DAT_ffff70d2; /* 0xffff70d2 */
extern undefined1 DAT_ffff70d3; /* 0xffff70d3 */
extern undefined1 DAT_ffff70d4; /* 0xffff70d4 */
extern undefined1 DAT_ffff70d5; /* 0xffff70d5 */
extern undefined1 DAT_ffff70d6; /* 0xffff70d6 */
extern undefined1 DAT_ffff70d8; /* 0xffff70d8 */
extern undefined1 DAT_ffff70df; /* 0xffff70df */
extern undefined1 DAT_ffff70e0; /* 0xffff70e0 */
extern undefined1 DAT_ffff70e6; /* 0xffff70e6 */
extern undefined1 DAT_ffff70ee; /* 0xffff70ee */
extern undefined1 DAT_ffff70ef; /* 0xffff70ef */
extern byte ev_test_mode_inf; /* 0xffff70f4 [inferred] */
extern undefined1 DAT_ffff7123; /* 0xffff7123 */
extern undefined1 DAT_ffff7124; /* 0xffff7124 */
extern undefined1 DAT_ffff7125; /* 0xffff7125 */
extern undefined1 DAT_ffff7126; /* 0xffff7126 */
extern undefined1 DAT_ffff7127; /* 0xffff7127 */
extern undefined1 DAT_ffff7128; /* 0xffff7128 */
extern undefined1 DAT_ffff7129; /* 0xffff7129 */
extern undefined1 DAT_ffff712a; /* 0xffff712a */
extern undefined1 DAT_ffff712b; /* 0xffff712b */
extern undefined1 DAT_ffff712c; /* 0xffff712c */
extern undefined1 DAT_ffff712d; /* 0xffff712d */
extern undefined1 DAT_ffff712e; /* 0xffff712e */
extern undefined1 DAT_ffff712f; /* 0xffff712f */
extern undefined1 DAT_ffff7130; /* 0xffff7130 */
extern undefined1 DAT_ffff7131; /* 0xffff7131 */
extern undefined1 DAT_ffff7132; /* 0xffff7132 */
extern undefined1 DAT_ffff7133; /* 0xffff7133 */
extern undefined1 DAT_ffff7134; /* 0xffff7134 */
extern byte ev_permit_idle_control; /* 0xffff7136 [verified] */
extern byte ev_master_permit; /* 0xffff7137 [verified] */
extern byte ev_inhibit_rpm_high; /* 0xffff7138 [verified] */
extern byte ev_permit_speed; /* 0xffff7139 [verified] */
extern byte ev_permit_rpm_floor; /* 0xffff713b [verified] */
extern byte ev_permit_intake_pressure; /* 0xffff713c [verified] */
extern byte ev_permit_catalyst_temp_inf; /* 0xffff713d [inferred] */
extern byte fuel_cut_request; /* 0xffff713e [verified] 4 = cut */
extern byte fuel_cut_state; /* 0xffff713f [verified] 4 = cut */
extern byte ev_inhibit_hard_decel; /* 0xffff7140 [verified] */
extern byte ev_inhibit_time_limit; /* 0xffff7142 [verified] */
extern byte ev_inhibit_fault; /* 0xffff7143 [verified] */
extern byte cylinder_idle_possible; /* 0xffff7144 [verified] */
extern undefined1 DAT_ffff7145; /* 0xffff7145 */
extern undefined1 DAT_ffff714c; /* 0xffff714c */
extern undefined1 DAT_ffff714d; /* 0xffff714d */
extern byte fuel_cut_state_changed; /* 0xffff714e [verified] 0x173 D1 bit 6 */
extern byte fuel_cut_transition; /* 0xffff714f [verified] 4 = entering, 0x40 = leaving */
extern undefined1 DAT_ffff7150; /* 0xffff7150 */
extern undefined1 DAT_ffff7151; /* 0xffff7151 */
extern byte cylinder_transition_pending; /* 0xffff7152 [verified] */
extern undefined1 DAT_ffff7153; /* 0xffff7153 */
extern byte all_cylinders_idle; /* 0xffff7154 [verified] 0x173 D2 bit 7 */
extern undefined1 DAT_ffff7155; /* 0xffff7155 */
extern undefined1 DAT_ffff7156; /* 0xffff7156 */
extern undefined1 DAT_ffff7157; /* 0xffff7157 */
extern undefined1 DAT_ffff7158; /* 0xffff7158 */
extern undefined1 DAT_ffff7159; /* 0xffff7159 */
extern byte cylinder_idle_state; /* 0xffff715a [verified] 4 = all idle */
extern undefined1 DAT_ffff715c; /* 0xffff715c */
extern undefined1 DAT_ffff715d; /* 0xffff715d */
extern undefined1 DAT_ffff715e; /* 0xffff715e */
extern undefined1 DAT_ffff715f; /* 0xffff715f */
extern undefined1 DAT_ffff7160; /* 0xffff7160 */
extern undefined1 DAT_ffff7161; /* 0xffff7161 */
extern undefined1 DAT_ffff7162; /* 0xffff7162 */
extern undefined1 DAT_ffff7163; /* 0xffff7163 */
extern undefined1 DAT_ffff7164; /* 0xffff7164 */
extern undefined1 DAT_ffff7165; /* 0xffff7165 */
extern undefined1 DAT_ffff7166; /* 0xffff7166 */
extern undefined1 DAT_ffff7167; /* 0xffff7167 */
extern undefined1 DAT_ffff7168; /* 0xffff7168 */
extern undefined1 DAT_ffff7169; /* 0xffff7169 */
extern undefined1 DAT_ffff716a; /* 0xffff716a */
extern undefined1 DAT_ffff716b; /* 0xffff716b */
extern undefined1 DAT_ffff716c; /* 0xffff716c */
extern undefined1 DAT_ffff716d; /* 0xffff716d */
extern undefined1 DAT_ffff716e; /* 0xffff716e */
extern undefined1 DAT_ffff716f; /* 0xffff716f */
extern undefined1 DAT_ffff7170; /* 0xffff7170 */
extern undefined1 DAT_ffff7171; /* 0xffff7171 */
extern undefined1 DAT_ffff7172; /* 0xffff7172 */
extern undefined1 DAT_ffff7173; /* 0xffff7173 */
extern undefined1 DAT_ffff7174; /* 0xffff7174 */
extern undefined1 DAT_ffff7175; /* 0xffff7175 */
extern undefined1 DAT_ffff7176; /* 0xffff7176 */
extern undefined1 DAT_ffff7177; /* 0xffff7177 */
extern undefined1 DAT_ffff7178; /* 0xffff7178 */
extern undefined1 DAT_ffff717f; /* 0xffff717f */
extern undefined1 DAT_ffff7180; /* 0xffff7180 */
extern undefined1 DAT_ffff7181; /* 0xffff7181 */
extern undefined1 DAT_ffff7183; /* 0xffff7183 */
extern undefined1 DAT_ffff7184; /* 0xffff7184 */
extern undefined1 DAT_ffff718d; /* 0xffff718d */
extern undefined1 DAT_ffff7191; /* 0xffff7191 */
extern undefined1 DAT_ffff7192; /* 0xffff7192 */
extern undefined1 DAT_ffff7193; /* 0xffff7193 */
extern undefined1 DAT_ffff7194; /* 0xffff7194 */
extern undefined1 DAT_ffff7195; /* 0xffff7195 */
extern undefined1 DAT_ffff7196; /* 0xffff7196 */
extern undefined1 DAT_ffff7197; /* 0xffff7197 */
extern undefined1 DAT_ffff7199; /* 0xffff7199 */
extern undefined1 DAT_ffff719a; /* 0xffff719a */
extern undefined1 DAT_ffff719b; /* 0xffff719b */
extern undefined1 DAT_ffff719c; /* 0xffff719c */
extern undefined1 DAT_ffff719f; /* 0xffff719f */
extern undefined1 DAT_ffff71a3; /* 0xffff71a3 */
extern undefined1 DAT_ffff71a6; /* 0xffff71a6 */
extern undefined1 DAT_ffff71a8; /* 0xffff71a8 */
extern undefined1 DAT_ffff71a9; /* 0xffff71a9 */
extern undefined1 DAT_ffff71ab; /* 0xffff71ab */
extern undefined1 DAT_ffff71b2; /* 0xffff71b2 */
extern undefined1 DAT_ffff71b4; /* 0xffff71b4 */
extern undefined1 DAT_ffff71b8; /* 0xffff71b8 */
extern undefined1 DAT_ffff71bd; /* 0xffff71bd */
extern undefined1 DAT_ffff71be; /* 0xffff71be */
extern undefined1 DAT_ffff71bf; /* 0xffff71bf */
extern undefined1 DAT_ffff71c0; /* 0xffff71c0 */
extern undefined1 DAT_ffff71c1; /* 0xffff71c1 */
extern undefined1 DAT_ffff71c2; /* 0xffff71c2 */
extern undefined1 DAT_ffff71c7; /* 0xffff71c7 */
extern undefined1 DAT_ffff71c8; /* 0xffff71c8 */
extern undefined1 DAT_ffff71cb; /* 0xffff71cb */
extern undefined1 DAT_ffff71cc; /* 0xffff71cc */
extern undefined1 DAT_ffff71cd; /* 0xffff71cd */
extern undefined1 DAT_ffff71ce; /* 0xffff71ce */
extern undefined1 DAT_ffff71cf; /* 0xffff71cf */
extern undefined1 DAT_ffff71d0; /* 0xffff71d0 */
extern undefined1 DAT_ffff71d1; /* 0xffff71d1 */
extern undefined1 DAT_ffff71d2; /* 0xffff71d2 */
extern undefined1 DAT_ffff71d3; /* 0xffff71d3 */
extern undefined1 DAT_ffff71d4; /* 0xffff71d4 */
extern undefined1 DAT_ffff71d5; /* 0xffff71d5 */
extern undefined1 DAT_ffff71d6; /* 0xffff71d6 */
extern undefined1 DAT_ffff71d7; /* 0xffff71d7 */
extern undefined1 DAT_ffff71d8; /* 0xffff71d8 */
extern byte idle_control_state_inf; /* 0xffff71ea [inferred] */
extern undefined1 DAT_ffff71ee; /* 0xffff71ee */
extern undefined1 DAT_ffff71ef; /* 0xffff71ef */
extern undefined1 DAT_ffff71f0; /* 0xffff71f0 */
extern undefined1 DAT_ffff71f1; /* 0xffff71f1 */
extern undefined1 DAT_ffff71f4; /* 0xffff71f4 */
extern undefined1 DAT_ffff71f5; /* 0xffff71f5 */
extern byte fuel_cut_reported; /* 0xffff7200 [verified] 0x17D D3 bit 0 */
extern undefined1 DAT_ffff720a; /* 0xffff720a */
extern undefined1 DAT_ffff7214; /* 0xffff7214 */
extern undefined1 DAT_ffff7217; /* 0xffff7217 */
extern undefined1 DAT_ffff723d; /* 0xffff723d */
extern undefined1 DAT_ffff7271; /* 0xffff7271 */
extern undefined1 DAT_ffff7276; /* 0xffff7276 */
extern undefined1 DAT_ffff728b; /* 0xffff728b */
extern undefined1 DAT_ffff729c; /* 0xffff729c */
extern undefined1 DAT_ffff735a; /* 0xffff735a */
extern undefined1 DAT_ffff735f; /* 0xffff735f */
extern undefined1 DAT_ffff73d1; /* 0xffff73d1 */
extern undefined1 DAT_ffff73ec; /* 0xffff73ec */
extern undefined1 DAT_ffff74a5; /* 0xffff74a5 */
extern undefined1 DAT_ffff74aa; /* 0xffff74aa */
extern byte ev_inhibit_valve_pause; /* 0xffff74be [verified] */
extern undefined1 DAT_ffff74c9; /* 0xffff74c9 */
extern undefined1 DAT_ffff74ca; /* 0xffff74ca */
extern undefined1 DAT_ffff75e8; /* 0xffff75e8 */
extern undefined1 DAT_ffff75ef; /* 0xffff75ef */
extern undefined1 DAT_ffff7643; /* 0xffff7643 */
extern undefined1 DAT_ffff7652; /* 0xffff7652 */
extern undefined1 DAT_ffff7653; /* 0xffff7653 */
extern undefined1 DAT_ffff7657; /* 0xffff7657 */
extern undefined1 DAT_ffff76b8; /* 0xffff76b8 */
extern undefined1 DAT_ffff7740; /* 0xffff7740 */
extern undefined1 DAT_ffff7745; /* 0xffff7745 */
extern undefined1 DAT_ffff7746; /* 0xffff7746 */
extern undefined1 DAT_ffff7758; /* 0xffff7758 */
extern undefined1 DAT_ffff7759; /* 0xffff7759 */
extern undefined1 DAT_ffff775a; /* 0xffff775a */
extern undefined1 DAT_ffff775d; /* 0xffff775d */
extern undefined1 DAT_ffff775e; /* 0xffff775e */
extern undefined1 DAT_ffff77a9; /* 0xffff77a9 */
extern undefined1 DAT_ffff77aa; /* 0xffff77aa */
extern undefined1 DAT_ffff77ab; /* 0xffff77ab */
extern undefined1 DAT_ffff77ad; /* 0xffff77ad */
extern undefined1 DAT_ffff77ae; /* 0xffff77ae */
extern undefined1 DAT_ffff77af; /* 0xffff77af */
extern undefined1 DAT_ffff77b0; /* 0xffff77b0 */
extern undefined1 DAT_ffff77b1; /* 0xffff77b1 */
extern undefined1 DAT_ffff77b2; /* 0xffff77b2 */
extern undefined1 DAT_ffff77b3; /* 0xffff77b3 */
extern undefined1 DAT_ffff77b4; /* 0xffff77b4 */
extern undefined1 DAT_ffff77b5; /* 0xffff77b5 */
extern undefined1 DAT_ffff77b6; /* 0xffff77b6 */
extern undefined1 DAT_ffff77b7; /* 0xffff77b7 */
extern undefined1 DAT_ffff77b8; /* 0xffff77b8 */
extern undefined1 DAT_ffff77b9; /* 0xffff77b9 */
extern undefined1 DAT_ffff77ba; /* 0xffff77ba */
extern undefined1 DAT_ffff77bd; /* 0xffff77bd */
extern undefined1 DAT_ffff77bf; /* 0xffff77bf */
extern undefined1 DAT_ffff77c0; /* 0xffff77c0 */
extern undefined1 DAT_ffff77c3; /* 0xffff77c3 */
extern undefined1 DAT_ffff77c4; /* 0xffff77c4 */
extern undefined1 DAT_ffff77d5; /* 0xffff77d5 */
extern undefined1 DAT_ffff77d6; /* 0xffff77d6 */
extern undefined1 DAT_ffff77db; /* 0xffff77db */
extern undefined1 DAT_ffff77dc; /* 0xffff77dc */
extern undefined1 DAT_ffff77df; /* 0xffff77df */
extern undefined1 DAT_ffff77e0; /* 0xffff77e0 */
extern undefined1 DAT_ffff77e1; /* 0xffff77e1 */
extern undefined1 DAT_ffff77e2; /* 0xffff77e2 */
extern byte pedal_pressed; /* 0xffff7802 [verified] */
extern undefined1 DAT_ffff7803; /* 0xffff7803 */
extern undefined1 DAT_ffff7804; /* 0xffff7804 */
extern undefined1 DAT_ffff7805; /* 0xffff7805 */
extern undefined1 DAT_ffff7806; /* 0xffff7806 */
extern undefined1 DAT_ffff7807; /* 0xffff7807 */
extern undefined1 DAT_ffff7808; /* 0xffff7808 */
extern undefined1 DAT_ffff7809; /* 0xffff7809 */
extern undefined1 DAT_ffff780a; /* 0xffff780a */
extern undefined1 DAT_ffff780b; /* 0xffff780b */
extern undefined1 DAT_ffff780c; /* 0xffff780c */
extern undefined1 DAT_ffff780d; /* 0xffff780d */
extern undefined1 DAT_ffff780e; /* 0xffff780e */
extern undefined1 DAT_ffff780f; /* 0xffff780f */
extern undefined1 DAT_ffff7810; /* 0xffff7810 */
extern undefined1 DAT_ffff7811; /* 0xffff7811 */
extern undefined1 DAT_ffff7812; /* 0xffff7812 */
extern undefined1 DAT_ffff7813; /* 0xffff7813 */
extern undefined1 DAT_ffff7814; /* 0xffff7814 */
extern undefined1 DAT_ffff7815; /* 0xffff7815 */
extern undefined1 DAT_ffff7816; /* 0xffff7816 */
extern undefined1 DAT_ffff7817; /* 0xffff7817 */
extern undefined1 DAT_ffff7818; /* 0xffff7818 */
extern undefined1 DAT_ffff7819; /* 0xffff7819 */
extern undefined1 DAT_ffff781a; /* 0xffff781a */
extern undefined1 DAT_ffff781b; /* 0xffff781b */
extern byte ev_budget_alt_select; /* 0xffff781c [verified] with 7823 > 8 selects map 0x1BE80; cause unknown */
extern undefined1 DAT_ffff781d; /* 0xffff781d */
extern undefined1 DAT_ffff781e; /* 0xffff781e */
extern undefined1 DAT_ffff7823; /* 0xffff7823 */
extern undefined1 DAT_ffff782b; /* 0xffff782b */
extern undefined1 DAT_ffff782c; /* 0xffff782c */
extern undefined1 DAT_ffff782d; /* 0xffff782d */
extern byte soc_band; /* 0xffff782e [verified] 8 high, 4 normal, 2 low, 1 very low */
extern undefined1 DAT_ffff782f; /* 0xffff782f */
extern undefined1 DAT_ffff7830; /* 0xffff7830 */
extern undefined1 DAT_ffff7831; /* 0xffff7831 */
extern undefined1 DAT_ffff7832; /* 0xffff7832 */
extern undefined1 DAT_ffff7833; /* 0xffff7833 */
extern undefined1 DAT_ffff7836; /* 0xffff7836 */
extern undefined1 DAT_ffff7837; /* 0xffff7837 */
extern undefined1 DAT_ffff7839; /* 0xffff7839 */
extern undefined1 DAT_ffff783c; /* 0xffff783c */
extern undefined1 DAT_ffff783d; /* 0xffff783d */
extern undefined1 DAT_ffff783e; /* 0xffff783e */
extern undefined1 DAT_ffff783f; /* 0xffff783f */
extern undefined1 DAT_ffff7840; /* 0xffff7840 */
extern undefined1 DAT_ffff7841; /* 0xffff7841 */
extern undefined1 DAT_ffff7842; /* 0xffff7842 */
extern undefined1 DAT_ffff7843; /* 0xffff7843 */
extern undefined1 DAT_ffff7844; /* 0xffff7844 */
extern undefined1 DAT_ffff7845; /* 0xffff7845 */
extern undefined1 DAT_ffff7846; /* 0xffff7846 */
extern undefined1 DAT_ffff7847; /* 0xffff7847 */
extern undefined1 DAT_ffff7848; /* 0xffff7848 */
extern undefined1 DAT_ffff7849; /* 0xffff7849 */
extern undefined1 DAT_ffff784a; /* 0xffff784a */
extern undefined1 DAT_ffff784b; /* 0xffff784b */
extern undefined1 DAT_ffff784c; /* 0xffff784c */
extern undefined1 DAT_ffff784d; /* 0xffff784d */
extern undefined1 DAT_ffff784e; /* 0xffff784e */
extern undefined1 DAT_ffff784f; /* 0xffff784f */
extern undefined1 DAT_ffff7850; /* 0xffff7850 */
extern undefined1 DAT_ffff7851; /* 0xffff7851 */
extern undefined1 DAT_ffff7852; /* 0xffff7852 */
extern undefined1 DAT_ffff7855; /* 0xffff7855 */
extern undefined1 DAT_ffff7857; /* 0xffff7857 */
extern undefined1 DAT_ffff785e; /* 0xffff785e */
extern undefined1 DAT_ffff7869; /* 0xffff7869 */
extern undefined1 DAT_ffff786b; /* 0xffff786b */
extern undefined1 DAT_ffff786c; /* 0xffff786c */
extern undefined1 DAT_ffff786e; /* 0xffff786e */
extern undefined1 DAT_ffff786f; /* 0xffff786f */
extern undefined1 DAT_ffff7871; /* 0xffff7871 */
extern undefined1 DAT_ffff787d; /* 0xffff787d */
extern undefined1 DAT_ffff7885; /* 0xffff7885 */
extern undefined1 DAT_ffff7888; /* 0xffff7888 */
extern undefined1 DAT_ffff7892; /* 0xffff7892 */
extern undefined1 DAT_ffff7893; /* 0xffff7893 */
extern undefined1 DAT_ffff7895; /* 0xffff7895 */
extern undefined1 DAT_ffff7896; /* 0xffff7896 */
extern undefined1 DAT_ffff789f; /* 0xffff789f */
extern undefined1 DAT_ffff78ae; /* 0xffff78ae */
extern undefined1 DAT_ffff78b7; /* 0xffff78b7 */
extern undefined1 DAT_ffff78b8; /* 0xffff78b8 */
extern undefined1 DAT_ffff78ba; /* 0xffff78ba */
extern undefined1 DAT_ffff78be; /* 0xffff78be */
extern byte mode_start_request_inf; /* 0xffff78c0 [inferred] */
extern undefined1 DAT_ffff78c2; /* 0xffff78c2 */
extern byte mode_drive_request_inf; /* 0xffff78c6 [inferred] */
extern undefined1 DAT_ffff78c8; /* 0xffff78c8 */
extern undefined1 DAT_ffff78cd; /* 0xffff78cd */
extern undefined1 DAT_ffff78ce; /* 0xffff78ce */
extern undefined1 DAT_ffff78cf; /* 0xffff78cf */
extern byte ima_mode; /* 0xffff78d0 [verified] 0x115 B0 */
extern undefined1 DAT_ffff78d1; /* 0xffff78d1 */
extern byte select_torque_idle; /* 0xffff78d2 [verified] */
extern byte select_torque_drive; /* 0xffff78d3 [verified] */
extern byte select_torque_start; /* 0xffff78d4 [verified] */
extern undefined1 DAT_ffff78d5; /* 0xffff78d5 */
extern undefined1 DAT_ffff78d6; /* 0xffff78d6 */
extern undefined1 DAT_ffff78d7; /* 0xffff78d7 */
extern undefined1 DAT_ffff78d8; /* 0xffff78d8 */
extern undefined1 DAT_ffff78d9; /* 0xffff78d9 */
extern undefined1 DAT_ffff78da; /* 0xffff78da */
extern undefined1 DAT_ffff78db; /* 0xffff78db */
extern undefined1 DAT_ffff78dc; /* 0xffff78dc */
extern undefined1 DAT_ffff78dd; /* 0xffff78dd */
extern undefined1 DAT_ffff78de; /* 0xffff78de */
extern undefined1 DAT_ffff78df; /* 0xffff78df */
extern undefined1 DAT_ffff78e0; /* 0xffff78e0 */
extern undefined1 DAT_ffff78e1; /* 0xffff78e1 */
extern byte select_torque_auto_stop; /* 0xffff78e2 [verified] */
extern undefined1 DAT_ffff78e3; /* 0xffff78e3 */
extern undefined1 DAT_ffff78e4; /* 0xffff78e4 */
extern undefined1 DAT_ffff78e6; /* 0xffff78e6 */
extern byte ev_permit_pedal_and_regen; /* 0xffff78e7 [verified] */
extern byte ev_demand_above_budget; /* 0xffff78e8 [verified] */
extern undefined1 DAT_ffff78e9; /* 0xffff78e9 */
extern byte ev_inhibit_regen_window; /* 0xffff78ea [verified] */
extern undefined1 DAT_ffff78eb; /* 0xffff78eb */
extern byte assist_permit; /* 0xffff78ec [verified] */
extern undefined1 DAT_ffff78ee; /* 0xffff78ee */
extern undefined1 DAT_ffff78f5; /* 0xffff78f5 */
extern undefined1 DAT_ffff78f6; /* 0xffff78f6 */
extern undefined1 DAT_ffff78f9; /* 0xffff78f9 */
extern undefined1 DAT_ffff7902; /* 0xffff7902 */
extern undefined1 DAT_ffff7903; /* 0xffff7903 */
extern undefined1 DAT_ffff7904; /* 0xffff7904 */
extern undefined1 DAT_ffff7905; /* 0xffff7905 */
extern byte regen_enable; /* 0xffff7906 [verified] */
extern undefined1 DAT_ffff7907; /* 0xffff7907 */
extern undefined1 DAT_ffff7909; /* 0xffff7909 */
extern undefined1 DAT_ffff790a; /* 0xffff790a */
extern undefined1 DAT_ffff790b; /* 0xffff790b */
extern undefined1 DAT_ffff790c; /* 0xffff790c */
extern undefined1 DAT_ffff790d; /* 0xffff790d */
extern undefined1 DAT_ffff790e; /* 0xffff790e */
extern undefined1 DAT_ffff790f; /* 0xffff790f */
extern undefined1 DAT_ffff7910; /* 0xffff7910 */
extern undefined1 DAT_ffff7911; /* 0xffff7911 */
extern undefined1 DAT_ffff7912; /* 0xffff7912 */
extern undefined1 DAT_ffff7913; /* 0xffff7913 */
extern undefined1 DAT_ffff7914; /* 0xffff7914 */
extern undefined1 DAT_ffff7915; /* 0xffff7915 */
extern undefined1 DAT_ffff7916; /* 0xffff7916 */
extern undefined1 DAT_ffff7917; /* 0xffff7917 */
extern undefined1 DAT_ffff7918; /* 0xffff7918 */
extern undefined1 DAT_ffff7919; /* 0xffff7919 */
extern undefined1 DAT_ffff7939; /* 0xffff7939 */
extern undefined1 DAT_ffff793a; /* 0xffff793a */
extern undefined1 DAT_ffff793b; /* 0xffff793b */
extern byte torque_request_zero; /* 0xffff793c [verified] */
extern undefined1 DAT_ffff793d; /* 0xffff793d */
extern undefined1 DAT_ffff793e; /* 0xffff793e */
extern undefined1 DAT_ffff793f; /* 0xffff793f */
extern undefined1 DAT_ffff7940; /* 0xffff7940 */
extern undefined1 DAT_ffff7941; /* 0xffff7941 */
extern undefined1 DAT_ffff7942; /* 0xffff7942 */
extern undefined1 DAT_ffff7943; /* 0xffff7943 */
extern undefined1 DAT_ffff7944; /* 0xffff7944 */
extern undefined1 DAT_ffff7945; /* 0xffff7945 */
extern undefined1 DAT_ffff7946; /* 0xffff7946 */
extern undefined1 DAT_ffff7947; /* 0xffff7947 */
extern undefined1 DAT_ffff7948; /* 0xffff7948 */
extern undefined1 DAT_ffff7949; /* 0xffff7949 */
extern undefined1 DAT_ffff794a; /* 0xffff794a */
extern byte discharge_allowance_ok; /* 0xffff794b [verified] 0x179 B2B3 above cal 0x1BCAE */
extern undefined1 DAT_ffff794c; /* 0xffff794c */
extern undefined1 DAT_ffff794d; /* 0xffff794d */
extern undefined1 DAT_ffff794e; /* 0xffff794e */
extern undefined1 DAT_ffff794f; /* 0xffff794f */
extern undefined1 DAT_ffff7950; /* 0xffff7950 */
extern undefined1 DAT_ffff7951; /* 0xffff7951 */
extern undefined1 DAT_ffff7952; /* 0xffff7952 */
extern byte force_charge_inf; /* 0xffff7953 [inferred] */
extern undefined1 DAT_ffff7954; /* 0xffff7954 */
extern undefined1 DAT_ffff7955; /* 0xffff7955 */
extern undefined1 DAT_ffff7956; /* 0xffff7956 */
extern undefined1 DAT_ffff7957; /* 0xffff7957 */
extern undefined1 DAT_ffff7958; /* 0xffff7958 */
extern undefined1 DAT_ffff7959; /* 0xffff7959 */
extern undefined1 DAT_ffff795a; /* 0xffff795a */
extern undefined1 DAT_ffff795b; /* 0xffff795b */
extern undefined1 DAT_ffff795c; /* 0xffff795c */
extern undefined1 DAT_ffff795d; /* 0xffff795d */
extern undefined1 DAT_ffff795e; /* 0xffff795e */
extern undefined1 DAT_ffff795f; /* 0xffff795f */
extern undefined1 DAT_ffff7960; /* 0xffff7960 */
extern undefined1 DAT_ffff7961; /* 0xffff7961 */
extern undefined1 DAT_ffff7962; /* 0xffff7962 */
extern undefined1 DAT_ffff7963; /* 0xffff7963 */
extern undefined1 DAT_ffff7964; /* 0xffff7964 */
extern undefined1 DAT_ffff7965; /* 0xffff7965 */
extern undefined1 DAT_ffff7966; /* 0xffff7966 */
extern undefined1 DAT_ffff7967; /* 0xffff7967 */
extern undefined1 DAT_ffff7968; /* 0xffff7968 */
extern undefined1 DAT_ffff7969; /* 0xffff7969 */
extern undefined1 DAT_ffff7971; /* 0xffff7971 */
extern undefined1 DAT_ffff797d; /* 0xffff797d */
extern undefined1 DAT_ffff79f9; /* 0xffff79f9 */
extern undefined1 DAT_ffff7aa7; /* 0xffff7aa7 */
extern undefined1 DAT_ffff7aa9; /* 0xffff7aa9 */
extern undefined1 DAT_ffff7aaa; /* 0xffff7aaa */
extern undefined1 DAT_ffff7ab4; /* 0xffff7ab4 */
extern undefined1 DAT_ffff7ab5; /* 0xffff7ab5 */
extern undefined1 DAT_ffff7ab6; /* 0xffff7ab6 */
extern undefined1 DAT_ffff7ac0; /* 0xffff7ac0 */
extern undefined1 DAT_ffff7ad4; /* 0xffff7ad4 */
extern undefined1 DAT_ffff7ad5; /* 0xffff7ad5 */
extern undefined2 DAT_ffff7b48; /* 0xffff7b48 */
extern undefined2 DAT_ffff7b4a; /* 0xffff7b4a */
extern undefined2 DAT_ffff7b4c; /* 0xffff7b4c */
extern undefined2 DAT_ffff7b4e; /* 0xffff7b4e */
extern undefined2 DAT_ffff7b50; /* 0xffff7b50 */
extern undefined2 DAT_ffff7b52; /* 0xffff7b52 */
extern undefined2 DAT_ffff7b58; /* 0xffff7b58 */
extern undefined2 DAT_ffff7b5a; /* 0xffff7b5a */
extern undefined2 DAT_ffff7b5c; /* 0xffff7b5c */
extern undefined2 DAT_ffff7b5e; /* 0xffff7b5e */
extern undefined2 DAT_ffff7b60; /* 0xffff7b60 */
extern undefined2 DAT_ffff7b62; /* 0xffff7b62 */
extern undefined2 DAT_ffff7b64; /* 0xffff7b64 */
extern undefined2 DAT_ffff7b66; /* 0xffff7b66 */
extern undefined2 DAT_ffff7ba6; /* 0xffff7ba6 */
extern undefined2 DAT_ffff7bd6; /* 0xffff7bd6 */
extern undefined2 DAT_ffff7bd8; /* 0xffff7bd8 */
extern undefined2 DAT_ffff7bda; /* 0xffff7bda */
extern undefined2 DAT_ffff7bdc; /* 0xffff7bdc */
extern undefined2 DAT_ffff7bde; /* 0xffff7bde */
extern undefined2 DAT_ffff7be0; /* 0xffff7be0 */
extern undefined2 DAT_ffff7be2; /* 0xffff7be2 */
extern short ev_idle_control_timer; /* 0xffff7be4 [verified] */
extern undefined2 DAT_ffff7be6; /* 0xffff7be6 */
extern short ev_entry_timer; /* 0xffff7be8 [verified] reload cal 0xDEB0 */
extern short ev_reentry_lockout_timer; /* 0xffff7bea [verified] reload cal 0xDEB2 */
extern undefined2 DAT_ffff7bf0; /* 0xffff7bf0 */
extern undefined2 DAT_ffff7bf2; /* 0xffff7bf2 */
extern undefined2 DAT_ffff7bf4; /* 0xffff7bf4 */
extern undefined2 DAT_ffff7bfc; /* 0xffff7bfc */
extern undefined2 DAT_ffff7bfe; /* 0xffff7bfe */
extern undefined2 DAT_ffff7c10; /* 0xffff7c10 */
extern undefined2 DAT_ffff7c14; /* 0xffff7c14 */
extern undefined2 DAT_ffff7c18; /* 0xffff7c18 */
extern short fuel_telemetry_14D; /* 0xffff7c24 [verified] 0x14D D2D3; scaling unknown */
extern undefined2 DAT_ffff7c28; /* 0xffff7c28 */
extern undefined2 DAT_ffff7d16; /* 0xffff7d16 */
extern undefined2 DAT_ffff7d1e; /* 0xffff7d1e */
extern undefined2 DAT_ffff7d20; /* 0xffff7d20 */
extern undefined2 DAT_ffff7d22; /* 0xffff7d22 */
extern undefined2 DAT_ffff7d24; /* 0xffff7d24 */
extern undefined2 DAT_ffff7d32; /* 0xffff7d32 */
extern undefined2 DAT_ffff7d34; /* 0xffff7d34 */
extern undefined2 DAT_ffff7d36; /* 0xffff7d36 */
extern undefined2 DAT_ffff7d3c; /* 0xffff7d3c */
extern undefined2 DAT_ffff7d3e; /* 0xffff7d3e */
extern undefined2 DAT_ffff7d48; /* 0xffff7d48 */
extern undefined2 DAT_ffff7d4a; /* 0xffff7d4a */
extern undefined2 DAT_ffff7d4c; /* 0xffff7d4c */
extern undefined2 DAT_ffff7d72; /* 0xffff7d72 */
extern undefined2 DAT_ffff7d74; /* 0xffff7d74 */
extern undefined2 DAT_ffff7d76; /* 0xffff7d76 */
extern undefined2 DAT_ffff7d78; /* 0xffff7d78 */
extern undefined2 DAT_ffff7d7a; /* 0xffff7d7a */
extern undefined2 DAT_ffff7d88; /* 0xffff7d88 */
extern undefined2 DAT_ffff7d90; /* 0xffff7d90 */
extern undefined2 DAT_ffff7d92; /* 0xffff7d92 */
extern undefined2 DAT_ffff7d94; /* 0xffff7d94 */
extern undefined2 DAT_ffff7de0; /* 0xffff7de0 */
extern undefined2 DAT_ffff7de6; /* 0xffff7de6 */
extern undefined2 DAT_ffff7de8; /* 0xffff7de8 */
extern undefined2 DAT_ffff7df2; /* 0xffff7df2 */
extern undefined2 DAT_ffff7dfa; /* 0xffff7dfa */
extern undefined2 DAT_ffff7dfc; /* 0xffff7dfc */
extern undefined2 DAT_ffff7e52; /* 0xffff7e52 */
extern undefined2 DAT_ffff7e54; /* 0xffff7e54 */
extern undefined2 DAT_ffff7e56; /* 0xffff7e56 */
extern undefined2 DAT_ffff7ec2; /* 0xffff7ec2 */
extern undefined2 DAT_ffff7ec4; /* 0xffff7ec4 */
extern undefined2 DAT_ffff7ec6; /* 0xffff7ec6 */
extern undefined2 DAT_ffff7ec8; /* 0xffff7ec8 */
extern undefined2 DAT_ffff7f12; /* 0xffff7f12 */
extern undefined2 DAT_ffff7f14; /* 0xffff7f14 */
extern undefined2 DAT_ffff7f16; /* 0xffff7f16 */
extern undefined2 DAT_ffff7f18; /* 0xffff7f18 */
extern undefined2 DAT_ffff7f1a; /* 0xffff7f1a */
extern undefined2 DAT_ffff7f1c; /* 0xffff7f1c */
extern undefined2 DAT_ffff7f22; /* 0xffff7f22 */
extern undefined2 DAT_ffff7fb8; /* 0xffff7fb8 */
extern undefined2 DAT_ffff7fba; /* 0xffff7fba */
extern undefined2 DAT_ffff7fda; /* 0xffff7fda */
extern undefined2 DAT_ffff7fe4; /* 0xffff7fe4 */
extern undefined2 DAT_ffff7fe6; /* 0xffff7fe6 */
extern undefined4 DAT_ffff9000; /* 0xffff9000 */
extern undefined4 DAT_ffff9004; /* 0xffff9004 */
extern undefined4 DAT_ffff9008; /* 0xffff9008 */
extern undefined4 DAT_ffff900c; /* 0xffff900c */
extern undefined4 DAT_ffff9010; /* 0xffff9010 */
extern undefined2 DAT_ffff9014; /* 0xffff9014 */
extern undefined1 DAT_ffff9018; /* 0xffff9018 */
extern undefined1 DAT_ffff9019; /* 0xffff9019 */
extern undefined1 DAT_ffff901a; /* 0xffff901a */
extern undefined1 DAT_ffff901b; /* 0xffff901b */
extern undefined2 DAT_ffffa85a; /* 0xffffa85a */
extern undefined2 DAT_ffffa85c; /* 0xffffa85c */
extern undefined2 DAT_ffffa89a; /* 0xffffa89a */
extern undefined2 DAT_ffffa8a6; /* 0xffffa8a6 */
extern undefined2 DAT_ffffa8a8; /* 0xffffa8a8 */
extern undefined2 DAT_ffffa8aa; /* 0xffffa8aa */
extern undefined2 DAT_ffffa8ac; /* 0xffffa8ac */
extern undefined2 DAT_ffffa8b6; /* 0xffffa8b6 */
extern undefined2 DAT_ffffa8c8; /* 0xffffa8c8 */
extern undefined2 DAT_ffffad54; /* 0xffffad54 */
extern undefined2 DAT_ffffad56; /* 0xffffad56 */
extern undefined2 DAT_ffffad5e; /* 0xffffad5e */
extern undefined1 DAT_ffffadb8; /* 0xffffadb8 */
extern undefined1 DAT_ffffadeb; /* 0xffffadeb */
extern undefined1 DAT_ffffb048; /* 0xffffb048 */
extern undefined1 DAT_ffffb063; /* 0xffffb063 */
extern undefined1 DAT_ffffb0a2; /* 0xffffb0a2 */
extern undefined1 DAT_ffffb0a3; /* 0xffffb0a3 */
extern undefined1 DAT_ffffb0b8; /* 0xffffb0b8 */
extern undefined1 DAT_ffffb28d; /* 0xffffb28d */
extern undefined1 DAT_ffffb28e; /* 0xffffb28e */
extern undefined1 DAT_ffffb28f; /* 0xffffb28f */
extern undefined1 DAT_ffffb291; /* 0xffffb291 */
extern undefined1 DAT_ffffb292; /* 0xffffb292 */
extern undefined1 DAT_ffffb2d4; /* 0xffffb2d4 */
extern undefined1 DAT_ffffb2d5; /* 0xffffb2d5 */
extern undefined1 DAT_ffffb2da; /* 0xffffb2da */
extern undefined1 DAT_ffffb2dc; /* 0xffffb2dc */
extern undefined1 DAT_ffffb2dd; /* 0xffffb2dd */
extern undefined2 DAT_ffffbe80; /* 0xffffbe80 */
extern undefined1 DAT_ffffbe9c; /* 0xffffbe9c */
extern undefined1 DAT_ffffbe9d; /* 0xffffbe9d */
extern undefined1 DAT_ffffbe9e; /* 0xffffbe9e */
extern undefined1 DAT_ffffbe9f; /* 0xffffbe9f */
extern undefined1 DAT_ffffbea0; /* 0xffffbea0 */
extern undefined1 DAT_ffffbea2; /* 0xffffbea2 */
extern undefined1 DAT_ffffbea5; /* 0xffffbea5 */
extern undefined1 DAT_ffffbea6; /* 0xffffbea6 */
extern undefined1 DAT_ffffbea7; /* 0xffffbea7 */
extern undefined1 DAT_ffffbea8; /* 0xffffbea8 */
extern undefined1 DAT_ffffbea9; /* 0xffffbea9 */
extern undefined4 DAT_ffffbeac; /* 0xffffbeac */
extern undefined4 DAT_ffffbeb0; /* 0xffffbeb0 */
extern undefined4 DAT_ffffbeb4; /* 0xffffbeb4 */
extern undefined1 DAT_ffffbeb9; /* 0xffffbeb9 */
extern undefined2 DAT_ffffbfb8; /* 0xffffbfb8 */
extern undefined4 DAT_ffffbfbc; /* 0xffffbfbc */
extern undefined2 DAT_ffffbffc; /* 0xffffbffc */
extern undefined2 DAT_ffffbffe; /* 0xffffbffe */
extern undefined2 DAT_ffffd000; /* 0xffffd000 */
extern undefined2 DAT_ffffd008; /* 0xffffd008 */
extern undefined2 DAT_ffffd00a; /* 0xffffd00a */
extern undefined2 DAT_ffffd050; /* 0xffffd050 */
extern undefined2 DAT_ffffd052; /* 0xffffd052 */
extern undefined2 DAT_ffffd100; /* 0xffffd100 */
extern undefined2 DAT_ffffd800; /* 0xffffd800 */
extern undefined2 DAT_ffffd808; /* 0xffffd808 */
extern undefined2 DAT_ffffd80a; /* 0xffffd80a */
extern undefined2 DAT_ffffd850; /* 0xffffd850 */
extern undefined2 DAT_ffffd852; /* 0xffffd852 */
extern undefined2 DAT_ffffd900; /* 0xffffd900 */
extern undefined1 DAT_ffffe800; /* 0xffffe800 */
extern undefined1 DAT_ffffe801; /* 0xffffe801 */
extern undefined1 DAT_ffffe802; /* 0xffffe802 */
extern undefined1 DAT_ffffe804; /* 0xffffe804 */
extern undefined1 DAT_ffffe805; /* 0xffffe805 */
extern undefined1 DAT_ffffe806; /* 0xffffe806 */
extern undefined2 DAT_ffffec00; /* 0xffffec00 */
extern undefined2 DAT_ffffec02; /* 0xffffec02 */
extern undefined2 DAT_ffffec04; /* 0xffffec04 */
extern undefined2 DAT_ffffec06; /* 0xffffec06 */
extern undefined2 DAT_ffffec08; /* 0xffffec08 */
extern undefined2 DAT_ffffec0a; /* 0xffffec0a */
extern undefined2 DAT_ffffec10; /* 0xffffec10 */
extern undefined2 DAT_ffffec12; /* 0xffffec12 */
extern undefined2 DAT_ffffec20; /* 0xffffec20 */
extern undefined2 DAT_ffffec22; /* 0xffffec22 */
extern undefined2 DAT_ffffec24; /* 0xffffec24 */
extern undefined2 DAT_ffffec26; /* 0xffffec26 */
extern undefined2 DAT_ffffed00; /* 0xffffed00 */
extern undefined2 DAT_ffffed02; /* 0xffffed02 */
extern undefined2 DAT_ffffed04; /* 0xffffed04 */
extern undefined2 DAT_ffffed06; /* 0xffffed06 */
extern undefined2 DAT_ffffed08; /* 0xffffed08 */
extern undefined2 DAT_ffffed0a; /* 0xffffed0a */
extern undefined2 DAT_ffffed0c; /* 0xffffed0c */
extern undefined2 DAT_ffffed0e; /* 0xffffed0e */
extern undefined2 DAT_ffffed10; /* 0xffffed10 */
extern undefined2 DAT_ffffed12; /* 0xffffed12 */
extern undefined2 DAT_ffffed14; /* 0xffffed14 */
extern undefined2 DAT_ffffed16; /* 0xffffed16 */
extern undefined2 DAT_ffffed18; /* 0xffffed18 */
extern undefined2 DAT_ffffed1a; /* 0xffffed1a */
extern undefined1 DAT_fffff000; /* 0xfffff000 */
extern undefined1 DAT_fffff001; /* 0xfffff001 */
extern undefined1 DAT_fffff002; /* 0xfffff002 */
extern undefined1 DAT_fffff003; /* 0xfffff003 */
extern undefined1 DAT_fffff004; /* 0xfffff004 */
extern undefined1 DAT_fffff006; /* 0xfffff006 */
extern undefined1 DAT_fffff008; /* 0xfffff008 */
extern undefined1 DAT_fffff009; /* 0xfffff009 */
extern undefined1 DAT_fffff00a; /* 0xfffff00a */
extern undefined1 DAT_fffff00b; /* 0xfffff00b */
extern undefined1 DAT_fffff00c; /* 0xfffff00c */
extern undefined1 DAT_fffff00e; /* 0xfffff00e */
extern undefined1 DAT_fffff010; /* 0xfffff010 */
extern undefined1 DAT_fffff011; /* 0xfffff011 */
extern undefined1 DAT_fffff012; /* 0xfffff012 */
extern undefined1 DAT_fffff013; /* 0xfffff013 */
extern undefined1 DAT_fffff014; /* 0xfffff014 */
extern undefined1 DAT_fffff016; /* 0xfffff016 */
extern undefined1 DAT_fffff018; /* 0xfffff018 */
extern undefined1 DAT_fffff019; /* 0xfffff019 */
extern undefined1 DAT_fffff01a; /* 0xfffff01a */
extern undefined1 DAT_fffff01b; /* 0xfffff01b */
extern undefined1 DAT_fffff01c; /* 0xfffff01c */
extern undefined1 DAT_fffff01e; /* 0xfffff01e */
extern undefined1 DAT_fffff020; /* 0xfffff020 */
extern undefined1 DAT_fffff021; /* 0xfffff021 */
extern undefined1 DAT_fffff022; /* 0xfffff022 */
extern undefined1 DAT_fffff023; /* 0xfffff023 */
extern undefined1 DAT_fffff024; /* 0xfffff024 */
extern undefined1 DAT_fffff026; /* 0xfffff026 */
extern undefined2 DAT_fffff42c; /* 0xfffff42c */
extern undefined2 DAT_fffff42e; /* 0xfffff42e */
extern undefined4 DAT_fffff430; /* 0xfffff430 */
extern undefined2 DAT_fffff440; /* 0xfffff440 */
extern undefined2 DAT_fffff456; /* 0xfffff456 */
extern undefined2 DAT_fffff45e; /* 0xfffff45e */
extern undefined2 DAT_fffff460; /* 0xfffff460 */
extern undefined2 DAT_fffff480; /* 0xfffff480 */
extern undefined2 DAT_fffff522; /* 0xfffff522 */
extern undefined2 DAT_fffff524; /* 0xfffff524 */
extern undefined2 DAT_fffff5a2; /* 0xfffff5a2 */
extern undefined2 DAT_fffff5a4; /* 0xfffff5a4 */
extern undefined2 DAT_fffff5ca; /* 0xfffff5ca */
extern undefined2 DAT_fffff62c; /* 0xfffff62c */
extern undefined2 DAT_fffff62e; /* 0xfffff62e */
extern undefined2 DAT_fffff666; /* 0xfffff666 */
extern undefined2 DAT_fffff66a; /* 0xfffff66a */
extern undefined2 DAT_fffff69e; /* 0xfffff69e */
extern undefined2 DAT_fffff6a0; /* 0xfffff6a0 */
extern undefined2 DAT_fffff6e8; /* 0xfffff6e8 */
extern undefined2 DAT_fffff6ea; /* 0xfffff6ea */
extern undefined2 DAT_fffff700; /* 0xfffff700 */
extern undefined1 DAT_fffff708; /* 0xfffff708 */
extern undefined2 DAT_fffff710; /* 0xfffff710 */
extern undefined2 DAT_fffff712; /* 0xfffff712 */
extern undefined2 DAT_fffff714; /* 0xfffff714 */
extern undefined2 DAT_fffff716; /* 0xfffff716 */
extern undefined2 DAT_fffff718; /* 0xfffff718 */
extern undefined2 DAT_fffff71a; /* 0xfffff71a */
extern undefined2 DAT_fffff71c; /* 0xfffff71c */
extern undefined1 DAT_fffff72e; /* 0xfffff72e */
extern undefined1 DAT_fffff72f; /* 0xfffff72f */
extern undefined1 DAT_fffff76e; /* 0xfffff76e */
extern undefined2 DAT_fffff7c2; /* 0xfffff7c2 */
extern undefined2 DAT_fffff7c4; /* 0xfffff7c4 */
extern undefined2 DAT_fffff7c6; /* 0xfffff7c6 */
extern undefined1 DAT_fffff818; /* 0xfffff818 */
extern undefined1 DAT_fffff819; /* 0xfffff819 */
extern undefined1 DAT_fffff838; /* 0xfffff838 */
extern undefined1 DAT_fffff839; /* 0xfffff839 */
extern undefined1 DAT_fffff858; /* 0xfffff858 */
extern undefined1 DAT_fffff859; /* 0xfffff859 */
extern undefined2 DAT_fffff860; /* 0xfffff860 */
extern undefined2 DAT_fffff862; /* 0xfffff862 */
extern undefined2 DAT_fffff864; /* 0xfffff864 */
extern undefined2 DAT_fffff866; /* 0xfffff866 */
extern undefined2 DAT_fffff868; /* 0xfffff868 */
extern undefined2 DAT_fffff86a; /* 0xfffff86a */
extern undefined1 DAT_fffff86c; /* 0xfffff86c */
extern undefined1 DAT_fffff86d; /* 0xfffff86d */
extern undefined1 DAT_fffff86e; /* 0xfffff86e */
extern undefined2 DAT_fffff870; /* 0xfffff870 */
extern undefined2 DAT_fffff872; /* 0xfffff872 */
extern undefined2 DAT_fffff874; /* 0xfffff874 */
extern undefined2 DAT_fffff876; /* 0xfffff876 */
extern undefined2 DAT_fffff878; /* 0xfffff878 */
extern undefined2 DAT_fffff87a; /* 0xfffff87a */
extern undefined1 DAT_fffff87c; /* 0xfffff87c */
extern undefined1 DAT_fffff87d; /* 0xfffff87d */
extern undefined1 DAT_fffff87e; /* 0xfffff87e */
extern undefined1 DAT_fffffc00; /* 0xfffffc00 */
extern undefined1 DAT_fffffc01; /* 0xfffffc01 */
extern undefined1 DAT_fffffc02; /* 0xfffffc02 */
extern undefined1 DAT_fffffc03; /* 0xfffffc03 */
extern undefined1 DAT_fffffc04; /* 0xfffffc04 */
extern undefined1 DAT_fffffc0c; /* 0xfffffc0c */
extern undefined1 DAT_fffffc10; /* 0xfffffc10 */
extern undefined1 DAT_fffffc11; /* 0xfffffc11 */
extern undefined1 DAT_fffffc12; /* 0xfffffc12 */
extern undefined1 DAT_fffffc13; /* 0xfffffc13 */
extern undefined1 DAT_fffffc14; /* 0xfffffc14 */
extern undefined1 DAT_fffffc1c; /* 0xfffffc1c */
extern undefined DAT_00009b68;
extern undefined DAT_00009d18;
extern undefined DAT_00009d60;
extern undefined DAT_00009d90;
extern undefined DAT_0001ef80;
extern undefined DAT_0001efe8;
extern undefined DAT_0001f040;
extern undefined DAT_0001f0c0;
extern undefined DAT_0001f0c8;
extern undefined DAT_0001f13c;
extern undefined DAT_0001f4fc;
extern undefined DAT_0001f50c;
extern undefined DAT_0001f51c;
extern undefined DAT_0001f52c;
extern undefined DAT_0001f53c;
extern undefined DAT_0001f54c;
extern undefined DAT_0001f56c;
extern undefined DAT_0001f57c;
extern undefined DAT_0001f59c;
extern undefined DAT_0001f5ac;
extern undefined DAT_0001f67c;
extern undefined DAT_0001f6a8;
extern undefined DAT_0001f6b0;
extern undefined DAT_0001f6dc;
extern undefined DAT_0001f708;
extern undefined DAT_0001f710;
extern undefined DAT_0001f718;
extern undefined DAT_0001f744;
extern undefined DAT_0001f74c;
extern undefined DAT_0001f778;
extern undefined DAT_0001f7a4;
extern undefined DAT_0001f7ac;
extern undefined DAT_0001f7b4;
extern undefined DAT_0001f7e0;
extern undefined DAT_0001f80c;
extern undefined DAT_0001f814;
extern undefined DAT_0001f840;
extern undefined DAT_0001f848;
extern undefined DAT_0001f850;
extern undefined DAT_0001f87c;
extern undefined DAT_0001f884;
extern undefined DAT_0001f8b0;
extern undefined DAT_0001f8b8;
extern undefined DAT_0001f8e4;
extern undefined DAT_0001f8ec;
extern undefined DAT_0001f918;
extern undefined DAT_0001f920;
extern undefined DAT_0001f94c;
extern undefined DAT_0001f954;
extern undefined DAT_0001f980;
extern undefined DAT_0001f988;
extern undefined DAT_0001f990;
extern undefined DAT_0001f998;
extern undefined DAT_0001f9a0;
extern undefined DAT_0001f9a8;
extern undefined DAT_0001f9b0;
extern undefined DAT_0001f9b8;
extern undefined DAT_0001f9c0;
extern undefined DAT_0001f9c8;
extern undefined DAT_0001f9d0;
extern undefined DAT_0001f9d8;
extern undefined DAT_0001f9e0;
extern undefined DAT_0001f9e8;
extern undefined DAT_0001f9f0;
extern undefined DAT_0001fa04;
extern undefined DAT_0001fa18;
extern undefined DAT_0001fa2c;
extern undefined DAT_0001fa68;
extern undefined DAT_000203d8;
extern undefined DAT_00021464;
extern undefined DAT_00021860;
extern undefined DAT_000218b8;
extern undefined DAT_00023e9c;
extern undefined DAT_00023f34;
extern undefined DAT_00024118;
extern undefined DAT_00024164;
extern undefined DAT_00024168;
extern undefined DAT_000241b4;
extern undefined DAT_00024348;
extern undefined DAT_00024360;
extern undefined DAT_000a3160;
extern undefined DAT_ffff0000;
extern undefined DAT_ffff330c;
extern undefined DAT_ffff3310;
extern undefined DAT_ffff337c;
extern undefined DAT_ffff43a8;
extern undefined DAT_ffff43bc;
extern undefined DAT_ffff43c0;
extern undefined DAT_ffff43c4;
extern undefined DAT_ffff43c8;
extern undefined DAT_ffff43d0;
extern undefined DAT_ffff43d4;
extern undefined DAT_ffff43d8;
extern undefined DAT_ffff43e0;
extern undefined DAT_ffff43e4;
extern undefined DAT_ffff43e8;
extern undefined DAT_ffff4b36;
extern undefined DAT_ffff4c98;
extern undefined DAT_ffff4d1c;
extern undefined DAT_ffff55d0;
extern undefined DAT_ffffc000;
extern undefined LAB_000090fa;
extern undefined LAB_0000917c;
extern undefined LAB_000091fa;
extern undefined LAB_00009276;
extern undefined LAB_000092e8;
extern undefined LAB_0000930e;
extern undefined LAB_000093d2;
extern undefined LAB_000093f8;
extern undefined LAB_0000943a;
extern undefined LAB_0000947a;
extern undefined LAB_000094b8;
extern undefined LAB_000094f6;
extern undefined LAB_00009534;
extern undefined LAB_0000956e;
extern undefined LAB_000095a6;
extern undefined LAB_000095cc;
extern undefined LAB_000095dc;
extern undefined LAB_000095e0;
extern undefined LAB_000095f0;
extern undefined LAB_00009600;
extern undefined LAB_00009604;
extern undefined LAB_00033f4e;
extern undefined LAB_00033f6a;
extern undefined LAB_00034afc;
extern undefined LAB_0003f69c;
extern undefined LAB_0003f778;
extern undefined LAB_0003f8fa;
extern undefined LAB_0003f99e;
extern undefined LAB_0003f9a6;
extern undefined LAB_0003f9e6;
extern undefined LAB_0003fa06;
extern undefined LAB_0003fa14;
extern undefined LAB_0003fa30;
extern undefined LAB_0004cf92;
extern undefined LAB_0004d1ee;
extern undefined LAB_0004d2c8;
extern undefined LAB_0004d42e;
extern undefined LAB_00054e76;
extern undefined LAB_00054e7c;
extern undefined LAB_000551c2;
extern undefined LAB_0005539a;
extern undefined LAB_0005889c;
extern undefined LAB_00058fea;
extern undefined LAB_000593fc;
extern undefined LAB_0005af7c;
extern undefined LAB_00082d20;
extern undefined LAB_0008325c;
extern undefined LAB_00083262;
extern undefined LAB_0008408a;
extern undefined LAB_000849b2;
extern undefined LAB_000849be;
extern undefined LAB_000849da;
extern undefined LAB_00087834;
extern undefined LAB_00088ab0;
extern undefined LAB_000a31fe;
extern undefined PTR_map1d_10000_type_y_000099f4;
extern undefined UNK_000fffff;
extern undefined _DAT_00024118;
extern undefined _DAT_00024168;
extern undefined _DAT_ffff2054;
extern undefined sRamffff2056;
extern undefined sRamffff2058;
extern undefined uRamffff205a;
extern undefined uRamffff205c;
extern undefined uRamffff205e;

/* Functions */
void app_start(void);
int delay_loop(int count);
int abs_s16(int x);
int abs_s32(int x);
uint sat_u16(int x);
int sat_s16(int x);
int clamp_0_32767(int x);
uint sat_u8(int x);
int sat_s8(int x);
int clamp_0_127(int x);
int clamp(int x,int lo,int hi);
int min_s(int a,int b);
int max_s(int a,int b);
int interpolate(int x0,int y0,int x1,int y1,int x);
int lowpass_q16(int old_x256,int new,ushort k);
uint lowpass_u16(ushort old,ushort *fraction,ushort new,ushort k);
int lowpass_s16(short old,uint *fraction,short new,ushort k);
int any_flag_in_list(undefined4 *param_1);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int add_sat_s32(int a,int b);
uint add_sat_u32(uint a,uint b);
int mul_div_s32(int a,int b,int c);
uint mul_div_u32(uint a,uint b,uint c);
uint split_u16(ushort value,byte *out);
undefined4 FUN_00027bb0(void);
float FUN_00027cb0(float *param_1,float *param_2);
float FUN_00027cba(float *param_1,float *param_2);
float FUN_00027cc4(float *param_1,float *param_2);
float FUN_00027cce(float *param_1,float *param_2);
undefined8 FUN_00027cd8(uint *param_1);
void FUN_00027d40(undefined4 *param_1,undefined4 *param_2);
void FUN_00027ec4(uint *param_1,int param_2,int param_3);
void FUN_0002a880(char param_1,undefined4 *param_2);
int FUN_0002a8bc(undefined4 *param_1);
void FUN_0002ace0(char param_1,int param_2);
void FUN_0002ae44(undefined1 param_1);
uint get_irq_mask(void);
int FUN_0002aefa(ushort *param_1);
void FUN_0002b562(char param_1,short param_2,char param_3);
void pulse_output_timer(char param_1,uint param_2);
void FUN_0002e75a(char param_1);
void FUN_0002e7f0(char *param_1,char param_2);
void FUN_0002f18e(char param_1);
undefined2 FUN_0002f9f4(short param_1,char param_2);
void FUN_0002fa5e(short param_1,undefined2 param_2,char param_3);
void FUN_0002faf0(void);
void FUN_0002fb2c(void);
void FUN_0002fc60(short param_1,undefined2 param_2,char param_3);
void FUN_0003037a(void);
void FUN_000306fa(undefined4 *param_1);
void FUN_00031dbc(void);
void FUN_00031e1c(void);
void FUN_00031fb6(void);
void FUN_00032192(undefined4 param_1,undefined4 param_2,code *param_3);
void FUN_0003237c(void);
void FUN_00032526(void);
void FUN_00032cd0(void);
void FUN_00032cd4(void);
void FUN_00032f94(undefined4 *param_1);
int FUN_00033028(char param_1);
undefined4 FUN_00033132(undefined4 *param_1);
void FUN_000331d0(undefined4 *param_1);
int FUN_000331de(undefined4 *param_1);
void FUN_0003320c(undefined4 *param_1);
undefined4 FUN_000332fe(undefined4 *param_1);
void FUN_00033338(undefined4 *param_1);
void FUN_0003347a(void);
void FUN_00033482(void);
void FUN_000334dc(void);
void FUN_00033578(void);
void app_main_inf(void);
void thunk_FUN_00035768(void);
uint FUN_00035986(void);
void FUN_00035a62(void);
int FUN_00035aae(char param_1);
void FUN_00035af8(void);
void FUN_00035c24(void);
void FUN_00035c8a(void);
void FUN_00036214(void);
void FUN_00036228(void);
void FUN_00036232(void);
void FUN_0003624c(void);
void FUN_00036260(void);
void FUN_0003627a(void);
void FUN_00036420(void);
void FUN_000364cc(void);
void FUN_00036528(void);
void FUN_0003653c(void);
void FUN_00036550(void);
void FUN_0003655a(void);
void FUN_000365a4(void);
void FUN_000365d2(void);
void FUN_000365d6(void);
void FUN_000366f6(void);
void FUN_00036738(void);
void FUN_00036764(void);
void FUN_00036778(void);
void FUN_0003678c(void);
void FUN_000367a0(void);
void FUN_000367b4(void);
void FUN_000367c8(void);
void FUN_000367da(void);
void FUN_00036804(void);
void FUN_00036816(void);
void FUN_0003683a(void);
void FUN_00036856(void);
void FUN_0003687a(void);
void FUN_000368b4(void);
void FUN_000368d0(void);
void FUN_000368da(void);
void FUN_00036a10(void);
void FUN_00036a1a(void);
void FUN_00036b80(void);
void FUN_00036bda(void);
void FUN_00036bf4(void);
void FUN_00036c08(void);
void FUN_00036d92(void);
void FUN_00036dac(void);
void FUN_00036dca(void);
void FUN_00036e42(void);
void FUN_00036e58(void);
void FUN_00036e74(void);
void FUN_00036ff4(void);
void FUN_00037006(void);
void pulse_output_dispatch(void);
void FUN_000376f4(void);
void FUN_00037ab6(void);
void FUN_00037b9e(void);
void FUN_00037bc0(void);
void FUN_00037bdc(void);
void FUN_00037bf8(void);
void FUN_00037c14(void);
void FUN_00037c28(void);
void FUN_00037e02(void);
void FUN_0003801a(void);
void FUN_00038ba2(void);
void FUN_00038bd4(void);
void FUN_00038d0a(void);
void FUN_00038d1a(void);
void fcan_register_mailboxes(char param_1,short param_2,undefined1 param_3);
void FUN_000393f0(void);
void ican_register_mailboxes(char param_1,short param_2,undefined1 param_3);
void FUN_00039544(short param_1,char param_2,undefined1 *param_3);
char can_mailbox_read(short param_1,char param_2,undefined1 *param_3);
void FUN_0003974a(void);
byte pack_bits8(byte b7,byte b6,byte b5,byte b4,byte b3,byte b2,byte b1,byte b0);
void FUN_00039cae(void);
void FUN_0003adc4(void);
void FUN_0003aff0(void);
bool can_rx_check(short param_1,char param_2,byte *param_3);
uint can_checksum(short param_1,char param_2,byte *param_3);
void rx_1A4_decode(char param_1,int param_2);
void rx_1AA_decode(char param_1,ushort *param_2);
undefined1 * FUN_0003c8a8(void);
int FUN_0003e61e(void);
void rx_111_decode(char param_1,char *param_2);
int FUN_0003e7e4(void);
void rx_13D_decode(char param_1,short *param_2);
int FUN_0003ea16(void);
void rx_141_decode(char param_1,short *param_2);
int FUN_0003ec30(void);
void rx_147_decode(char param_1,byte *param_2);
int FUN_0003eeb8(void);
void rx_169_decode(char param_1,short *param_2);
int FUN_0003f08c(void);
void rx_179_decode(char param_1,short *param_2);
void rx_231_decode(char param_1,byte *param_2);
void rx_261_decode(char param_1,short *param_2);
void rx_307_decode(char param_1,char *param_2);
int FUN_0003f40a(void);
void rx_41B_decode(char param_1,undefined1 *param_2);
void FUN_0003f58e(void);
undefined4 FUN_0003f5b4(void);
void pedal_process(void);
int FUN_000414e6(void);
int FUN_0004167e(void);
void FUN_00041848(void);
void FUN_0004193a(void);
void FUN_0004194c(void);
int FUN_00042352(void);
int FUN_000431ec(void);
void FUN_000440a6(void);
void FUN_00044886(void);
void FUN_00044972(void);
int FUN_000459ae(void);
void FUN_000463a6(void);
int FUN_00048662(void);
void FUN_00048a02(void);
void thunk_FUN_0003d850(void);
void FUN_00048a24(void);
uint FUN_00048b7a(void);
void FUN_00049f5c(void);
void FUN_0004ab12(void);
void ican_task(void);
int FUN_00050282(void);
int FUN_0005062e(void);
void FUN_00053d02(void);
int crank_start_flags_inf(void);
int catalyst_temp_model_inf(void);
void crank_start_flags_inf(void);
void FUN_00056064(undefined4 param_1,int param_2);
void FUN_0005702a(void);
void FUN_0005706a(void);
void FUN_000570aa(void);
void FUN_000571b4(void);
void cylinder_idle_transition(void);
void FUN_00057d6a(void);
void FUN_00057d84(void);
void FUN_00057e72(void);
void FUN_00057eb2(void);
void FUN_00057eba(void);
void FUN_00057f44(void);
void FUN_00057faa(void);
void FUN_00057fc8(void);
void ev_fuel_cut_master_permit(void);
undefined4 ev_fault_inhibit(void);
undefined1 cylinder_idle_sequencer(void);
void cylinder_idle_time_limit(void);
void FUN_00059672(void);
void FUN_00059748(void);
void FUN_00059804(void);
void FUN_00059a28(void);
void FUN_00059a48(void);
void FUN_00059a50(void);
bool FUN_00059b4c(void);
void FUN_00059cd8(void);
void pedal_or_cruise_load(void);
void pedal_load_scale(void);
void pedal_to_load_maps(void);
void FUN_0005ad34(void);
void driver_load_request(void);
void FUN_0005afd6(void);
void FUN_000611fc(void);
void FUN_00068b74(void);
void valve_pause_permit(void);
void FUN_00079cdc(void);
void FUN_0007eaa2(void);
void FUN_0007ead2(void);
void FUN_0007ec7c(void);
void FUN_0007ece0(void);
void FUN_0007ed52(void);
void FUN_0007ee10(void);
void FUN_0007ee60(void);
void FUN_0007ee94(void);
void FUN_0007ef5a(void);
void FUN_0007ef66(void);
void FUN_0007f078(void);
void FUN_0007f122(void);
void FUN_0007f12e(void);
void task_803e6_inf(void);
void crank_start_flags_inf(void);
void FUN_000820e6(void);
void FUN_00082194(void);
void ima_torque_limits(void);
int FUN_00082d72(int *param_1,short param_2,short param_3,short param_4,short param_5,short param_6,short param_7);
int battery_to_shaft_power(short param_1,short param_2,short param_3);
int power_to_torque(short param_1,short param_2,short param_3,short param_4);
void soc_band_classifier(void);
void FUN_000832d4(void);
int FUN_000833a0(void);
int FUN_00083452(void);
void FUN_000834d2(void);
void battery_power_limits(void);
void cruise_charge_target_inf(void);
int FUN_000840f4(void);
int FUN_00084720(void);
void FUN_000848c4(void);
int ima_manager_step_2_inf(void);
uint FUN_00084bb8(void);
void FUN_00084d30(void);
void ima_mode_inputs_inf(void);
undefined4 FUN_0008589c(void);
undefined4 FUN_000858d4(void);
uint ima_mode_state_machine(void);
void FUN_00085bd0(void);
void ima_torque_idle_start_stop(void);
void FUN_0008695e(void);
void ev_budget_to_load_and_compare(void);
void FUN_00086d80(void);
void regen_target_inf(void);
void ima_torque_drive(void);
void assist_candidates(void);
int FUN_00088908(void);
int total_torque_demand(void);
void driver_torque_demand_inf(void);
void friction_torques_inf(void);
void FUN_0008959a(void);
void FUN_000895b4(void);
void torque_windows(void);
void torque_windows_from_169_inf(void);
void charge_torque_inf(void);
void ima_manager(void);
void FUN_0008a84a(void);
undefined1 * FUN_00099578(void);
uint div_s32(void);
uint div_u32(void);
int div_s16(void);
uint mod_s32(void);
uint mod_u32(void);
uint shl_u32(void);
uint shr_u32(void);
void FUN_000a30cc(void);
uint sar_s32(void);

/* ---- app_start at 0x8008, called by: nothing found */
void app_start(void)

{
  app_main_inf();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* ---- delay_loop at 0x8900, called by: FUN_0003037a, FUN_00030782, FUN_0003161c, FUN_00032f94, FUN_0003320c, FUN_00033374, FUN_000357ac, FUN_00035a62, FUN_00035aae, FUN_00035af8, FUN_00035c46 */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] busy-wait delay */

int delay_loop(int count)

{
  int iVar1;
  
  do {
    count = count + -1;
    iVar1 = 0x17;
    do {
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  } while (0 < count);
  return 0;
}

/* ---- abs_s16 at 0x8ac2, called by: FUN_0003687a, FUN_0003b9e6, FUN_0003bc14, FUN_0003fde8, FUN_00040216, FUN_00040d44, FUN_00041b92, FUN_00044924, FUN_000459ae, FUN_000494dc, FUN_0005062e, FUN_00053552 and 23 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] absolute value, 16 bit */

int abs_s16(int x)

{
  int iVar1;
  
  iVar1 = (int)(short)x;
  if (iVar1 < -0x7fff) {
    iVar1 = 0x7fff;
  }
  else if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}

/* ---- abs_s32 at 0x8ade, called by: FUN_0003b2c2, FUN_0005062e, FUN_000571b4, FUN_0005f02e, FUN_000611fc, FUN_000691ec, FUN_000693d4, FUN_000694b2, FUN_0006af34, FUN_0006bc32, FUN_0006db9a, FUN_0006e066 and 15 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] absolute value, 32 bit */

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

/* ---- sat_u16 at 0x8af4, called by: FUN_000327d4, FUN_000328c2, FUN_000329de, FUN_00032ad0, FUN_00032bc0, FUN_00035c8a, FUN_00037ac0, FUN_00037e66, FUN_0003b2c2, FUN_000427f8, FUN_000437b4, FUN_00046e94 and 98 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] clamp to 0..65535 */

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

/* ---- sat_s16 at 0x8b0a, called by: FUN_0003b9e6, FUN_0003bc14, FUN_0003c8a8, FUN_00040216, FUN_00040d44, FUN_00042064, FUN_000420be, FUN_00043004, FUN_0004307a, FUN_00044924, FUN_000494dc, FUN_0004ab12 and 73 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] saturate to signed 16 bit */

int sat_s16(int x)

{
  if (x < -0x8000) {
    x = -0x8000;
  }
  else if (0x7fff < x) {
    x = 0x7fff;
  }
  return x;
}

/* ---- clamp_0_32767 at 0x8b26, called by: FUN_0003634c, FUN_0003637c, FUN_00036574, FUN_00039f44, FUN_00039fd2, FUN_0003a058, FUN_0003a328, FUN_0003a484, FUN_0003a6a0, FUN_0003afae, FUN_0003b2c2, FUN_0003b588 and 131 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] clamp to 0..32767 */

int clamp_0_32767(int x)

{
  if (x < 0) {
    x = 0;
  }
  else if (0x7fff < x) {
    x = 0x7fff;
  }
  return x;
}

/* ---- sat_u8 at 0x8b3e, called by: FUN_00035c8a, FUN_00037854, FUN_0003a058, FUN_0003a4de, FUN_0003afae, FUN_0003b910, FUN_0003bbf6, FUN_0003c8a8, FUN_0004bde0, FUN_0004e6ee, FUN_00079f2e, FUN_0007d062 and 33 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] clamp to 0..255 */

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

/* ---- sat_s8 at 0x8b54, called by: FUN_00089366, FUN_000902a4, FUN_000907c4, FUN_000932ac, FUN_00094b88, app_main_inf */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] clamp to -128..127 */

int sat_s8(int x)

{
  if (x < -0x80) {
    x = -0x80;
  }
  else if (0x7f < x) {
    x = 0x7f;
  }
  return x;
}

/* ---- clamp_0_127 at 0x8b6a, called by: FUN_00036e74, FUN_0003c8a8, FUN_000427f8, FUN_00042d2e, FUN_0004742c, FUN_00048d96, FUN_0004e6ee, FUN_0005cd3c, FUN_0005f02e, FUN_0006af34, FUN_0006d880, FUN_000767ae and 13 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] clamp to 0..127 */

int clamp_0_127(int x)

{
  if (x < 0) {
    x = 0;
  }
  else if (0x7f < x) {
    x = 0x7f;
  }
  return x;
}

/* ---- clamp at 0x8b7e, called by: FUN_0003ab70, FUN_0003c8a8, FUN_00040062, FUN_00040216, FUN_00040d44, FUN_0004351c, FUN_000466f4, FUN_00046e94, FUN_0004a92a, FUN_0005062e, FUN_00052b8e, FUN_000538e0 and 60 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] clamp(x, lo, hi) */

int clamp(int x,int lo,int hi)

{
  if ((lo < x) && (lo = x, hi <= x)) {
    lo = hi;
  }
  return lo;
}

/* ---- min_s at 0x8b92, called by: FUN_0003655a, FUN_0003687a, FUN_00036bda, FUN_00036d92, FUN_00039f44, FUN_00039fd2, FUN_0003a058, FUN_0003a328, FUN_0003a484, FUN_0003a4de, FUN_0003ab70, FUN_0003c8a8 and 83 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] signed minimum */

int min_s(int a,int b)

{
  if (b <= a) {
    a = b;
  }
  return a;
}

/* ---- max_s at 0x8b9c, called by: FUN_0004bde0, FUN_0005062e, FUN_00052b8e, FUN_0005ad34, FUN_0005b6a4, FUN_0005bee0, FUN_0005c30c, FUN_0005dd3c, FUN_0005f02e, FUN_00064566, FUN_000651a8, FUN_00065bd4 and 25 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] signed maximum */

int max_s(int a,int b)

{
  if (b < a) {
    b = a;
  }
  return b;
}

/* ---- interpolate at 0x8ba6, called by: FUN_00044972, FUN_0005062e, FUN_0005326c, FUN_00057448, FUN_0005828c, FUN_00059804, FUN_0005afd6, FUN_0005da66, FUN_0005e25c, FUN_0005ead4, FUN_000651a8, FUN_00065bd4 and 13 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] straight line between two points, flat outside */

int interpolate(int x0,int y0,int x1,int y1,int x)

{
  int iVar1;
  
  if (x0 <= x) {
    if (x < x1) {
      iVar1 = mul_div_s32(y1 - y0,x - x0,x1 - x0);
      y0 = iVar1 + y0;
    }
    else {
      y0 = y1;
    }
  }
  return y0;
}

/* ---- lowpass_q16 at 0x8bd0, called by: FUN_0003fde8, FUN_0008ee9e, FUN_000902a4, battery_power_limits, ima_torque_limits */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] (old * (65536 - k) + new * k) / 65536, result x256 */

int lowpass_q16(int old_x256,int new,ushort k)

{
  int iVar1;
  int iVar2;
  
  iVar1 = mul_div_s32(new,(uint)k,0x100);
  iVar2 = mul_div_s32(old_x256,0x10000 - (uint)k,0x10000);
  return iVar1 + iVar2;
}

/* ---- lowpass_u16 at 0x8c06, called by: FUN_00041950, FUN_00041a9c, FUN_000421ac, FUN_0005062e, FUN_000534c4, FUN_000538e0, FUN_00053fdc, FUN_00057448, FUN_00059804, FUN_0005f02e, FUN_000611fc, FUN_0006721c and 13 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] old + (new - old) * k / 65536, unsigned */

uint lowpass_u16(ushort old,ushort *fraction,ushort new,ushort k)

{
  uint uVar1;
  
  if (new < old) {
    uVar1 = CONCAT22(old,*fraction) - (uint)(ushort)(old - new) * (uint)k;
  }
  else {
    uVar1 = CONCAT22(old,*fraction) + (uint)(ushort)(new - old) * (uint)k;
  }
  *fraction = (ushort)uVar1;
  return uVar1 >> 0x10;
}

/* ---- lowpass_s16 at 0x8c52, called by: FUN_0005062e, FUN_0005326c, FUN_000538e0, FUN_00059cd8, FUN_0005e78c, FUN_0006721c, FUN_0006af34, FUN_0006f022, FUN_00070cf8, FUN_0007e84c, FUN_000907c4, battery_power_limits and 5 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] old + (new - old) * k / 65536, signed */

int lowpass_s16(short old,uint *fraction,short new,ushort k)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = sat_s16((int)new - (int)old);
  uVar2 = old * 0x10000 + *fraction + (int)(short)iVar1 * (uint)k;
  if ((int)uVar2 < 0) {
    uVar3 = ~(~uVar2 + 1 & 0xffff) + 1;
  }
  else {
    uVar3 = uVar2 & 0xffff;
  }
  *fraction = uVar3;
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 + 0xffff;
  }
  return (int)(short)(uVar2 >> 0x10);
}

/* ---- any_flag_in_list at 0x8cb0, called by: FUN_0003a6a0, FUN_0003ab70, FUN_0003adc4, FUN_0003b788, FUN_0004167e, FUN_00041b92, FUN_0004bde0, FUN_0004c412, FUN_00052a80, FUN_00052b8e, FUN_00053552, FUN_00053824 and 90 more */
/* [verified] OR over a list of flag pointers */

int any_flag_in_list(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  
  pbVar4 = (byte *)param_1[1];
  iVar1 = (int)*(char *)*param_1;
  if (pbVar4 != (byte *)0x0) {
    iVar3 = 4;
    iVar2 = iVar1;
    do {
      iVar1 = (int)(char)((byte)iVar2 | *pbVar4);
      if (iVar1 != 0) {
        return iVar1;
      }
      iVar3 = iVar3 + 4;
      pbVar4 = *(byte **)((int)param_1 + iVar3);
      iVar2 = 0;
      iVar1 = 0;
    } while (pbVar4 != (byte *)0x0);
  }
  return iVar1;
}

/* ---- lookup_1d at 0x8ce0, called by: FUN_0003a6a0, FUN_0003ab70, FUN_0003b2c2, FUN_0003fc8a, FUN_0003fde8, FUN_00040216, FUN_00041446, FUN_00041b92, FUN_00042e5e, FUN_000437b4, FUN_00044972, FUN_0004a92a and 166 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] 1-D table lookup: lookup_1d(&map1d, x) */

int lookup_1d(map1d *map,int x)

{
  byte bVar1;
  byte *pbVar2;
  char *pcVar3;
  ushort *puVar4;
  byte *pbVar5;
  uint uVar6;
  short *psVar7;
  ushort *puVar8;
  char *pcVar9;
  short *psVar10;
  uint uVar11;
  uint in_r7;
  int iVar12;
  uint local_20;
  
  if (map->nx == 0) {
    return x;
  }
  bVar1 = map->type_x;
  if (bVar1 == 0x66) {
    psVar10 = map->x;
    if (*psVar10 < x) {
      iVar12 = map->nx - 1;
      if (x < psVar10[map->nx - 1]) {
        if (0 < iVar12) {
          psVar7 = psVar10 + iVar12;
          do {
            if (*psVar7 <= x) break;
            iVar12 = iVar12 + -1;
            psVar7 = psVar7 + -1;
          } while (0 < iVar12);
        }
        local_20 = (uint)psVar10[iVar12];
        in_r7 = (uint)psVar10[iVar12 + 1];
      }
    }
    else {
      iVar12 = -1;
    }
  }
  else if (bVar1 == 2) {
    puVar4 = map->x;
    if ((int)(uint)*puVar4 < x) {
      iVar12 = map->nx - 1;
      if (x < (int)(uint)puVar4[map->nx - 1]) {
        if (0 < iVar12) {
          puVar8 = puVar4 + iVar12;
          do {
            if ((int)(uint)*puVar8 <= x) break;
            iVar12 = iVar12 + -1;
            puVar8 = puVar8 + -1;
          } while (0 < iVar12);
        }
        local_20 = (uint)puVar4[iVar12];
        in_r7 = (uint)puVar4[iVar12 + 1];
      }
    }
    else {
      iVar12 = -1;
    }
  }
  else if (bVar1 == 0x65) {
    pcVar3 = map->x;
    if (*pcVar3 < x) {
      iVar12 = map->nx - 1;
      if (x < pcVar3[map->nx - 1]) {
        if (0 < iVar12) {
          pcVar9 = pcVar3 + iVar12;
          do {
            if (*pcVar9 <= x) break;
            iVar12 = iVar12 + -1;
            pcVar9 = pcVar9 + -1;
          } while (0 < iVar12);
        }
        local_20 = (uint)pcVar3[iVar12];
        in_r7 = (uint)pcVar3[iVar12 + 1];
      }
    }
    else {
      iVar12 = -1;
    }
  }
  else {
    if (bVar1 != 1) {
      return x;
    }
    pbVar2 = map->x;
    if ((int)(uint)*pbVar2 < x) {
      iVar12 = map->nx - 1;
      if (x < (int)(uint)pbVar2[map->nx - 1]) {
        if (0 < iVar12) {
          pbVar5 = pbVar2 + iVar12;
          do {
            if ((int)(uint)*pbVar5 <= x) break;
            iVar12 = iVar12 + -1;
            pbVar5 = pbVar5 + -1;
          } while (0 < iVar12);
        }
        local_20 = (uint)pbVar2[iVar12];
        in_r7 = (uint)pbVar2[iVar12 + 1];
      }
    }
    else {
      iVar12 = -1;
    }
  }
  bVar1 = map->type_y;
  if (bVar1 == 0x65) {
    pcVar3 = map->y;
    if (iVar12 < 0) {
      return (int)*pcVar3;
    }
    if (iVar12 == map->nx - 1) {
      return (int)pcVar3[map->nx - 1];
    }
    uVar6 = (uint)pcVar3[iVar12];
    uVar11 = (uint)pcVar3[iVar12 + 1];
  }
  else if (bVar1 == 0x67) {
    pcVar3 = map->y;
    if (iVar12 < 0) {
      return (int)*pcVar3 << 8;
    }
    if (iVar12 == map->nx - 1) {
      return (int)pcVar3[map->nx - 1] << 8;
    }
    uVar6 = (int)pcVar3[iVar12] << 8;
    uVar11 = (int)pcVar3[iVar12 + 1] << 8;
  }
  else if (bVar1 == 1) {
    pbVar2 = map->y;
    if (iVar12 < 0) {
      return (uint)*pbVar2;
    }
    if (iVar12 == map->nx - 1) {
      return (uint)pbVar2[map->nx - 1];
    }
    uVar6 = (uint)pbVar2[iVar12];
    uVar11 = (uint)pbVar2[iVar12 + 1];
  }
  else if (bVar1 == 3) {
    pbVar2 = map->y;
    if (iVar12 < 0) {
      return (uint)*pbVar2 << 8;
    }
    if (iVar12 == map->nx - 1) {
      return (uint)pbVar2[map->nx - 1] << 8;
    }
    uVar6 = (uint)pbVar2[iVar12] << 8;
    uVar11 = (uint)pbVar2[iVar12 + 1] << 8;
  }
  else if (bVar1 == 0x66) {
    psVar10 = map->y;
    if (iVar12 < 0) {
      return (int)*psVar10;
    }
    if (iVar12 == map->nx - 1) {
      return (int)psVar10[map->nx - 1];
    }
    uVar6 = (uint)psVar10[iVar12];
    uVar11 = (uint)psVar10[iVar12 + 1];
  }
  else {
    if (bVar1 != 2) {
      return x;
    }
    puVar4 = map->y;
    if (iVar12 < 0) {
      return (uint)*puVar4;
    }
    if (iVar12 == map->nx - 1) {
      return (uint)puVar4[map->nx - 1];
    }
    uVar6 = (uint)puVar4[iVar12];
    uVar11 = (uint)puVar4[iVar12 + 1];
  }
  if ((int)uVar6 < (int)uVar11) {
    uVar11 = ((x - local_20) * (uVar11 - uVar6)) / (in_r7 - local_20);
  }
  else {
    uVar11 = -(((x - local_20) * (uVar6 - uVar11)) / (in_r7 - local_20));
  }
  return uVar11 + uVar6;
}

/* ---- lookup_2d at 0x90b4, called by: FUN_0003a6a0, FUN_0005062e, FUN_00053734, FUN_000538e0, FUN_00053d1c, FUN_00053fdc, FUN_00057448, FUN_00059804, FUN_0005afd6, FUN_0005b6a4, FUN_0005b876, FUN_0005df7e and 49 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] 2-D table lookup: lookup_2d(&map2d, x, y) */

int lookup_2d(map2d *map,int x,int y)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  void *pvVar5;
  int iVar6;
  byte *pbVar7;
  short *psVar8;
  ushort uVar10;
  char *pcVar9;
  uint uVar11;
  uint uVar12;
  ushort *puVar13;
  int iVar14;
  uint unaff_r9;
  int unaff_r10;
  int iVar15;
  ushort *unaff_r13;
  uint uVar16;
  int iVar17;
  uint uVar18;
  int iStack_40;
  uint uStack_3c;
  ushort *puStack_38;
  uint uStack_34;
  uint uStack_2c;
  uint uStack_28;
  int iStack_24;
  
  bVar1 = map->nx;
  iVar15 = (int)(char)bVar1;
  bVar2 = map->ny;
  iVar6 = (int)(char)(bVar2 - 1);
  bVar3 = map->type_x;
  iVar17 = (int)(char)(bVar1 - 1);
  if (bVar3 == 2) {
    unaff_r13 = map->x;
    if (x < (int)(uint)unaff_r13[iVar17]) {
      if ((int)(uint)*unaff_r13 <= x) {
        iVar17 = (int)(char)(bVar1 - 2);
        if (iVar17 < 1) {
          for (; iVar17 != 0; iVar17 = (int)(char)((char)iVar17 + -1)) {
            uVar10 = unaff_r13[iVar17];
            if ((int)(uint)uVar10 <= x) goto LAB_0000917c;
          }
        }
        else {
          for (; 0 < iVar17; iVar17 = (int)(char)((char)iVar17 + -1)) {
            uVar10 = unaff_r13[iVar17];
            if ((int)(uint)uVar10 <= x) goto LAB_0000917c;
          }
        }
        uVar10 = unaff_r13[iVar17];
LAB_0000917c:
        unaff_r10 = x - (uint)uVar10;
        unaff_r9 = (uint)unaff_r13[iVar17 + 1] - (uint)uVar10;
        iStack_40 = unaff_r10;
        uStack_3c = unaff_r9;
        goto LAB_000090fa;
      }
      iVar17 = 0;
    }
LAB_0000930e:
    uStack_3c = 1;
    iStack_40 = 0;
    unaff_r10 = 0;
    unaff_r9 = 1;
    bVar1 = map->type_y;
    if (bVar1 != 2) {
      if (bVar1 == 0x66) {
        psVar8 = map->y;
        if (y < psVar8[iVar6]) {
          if (*psVar8 <= y) {
LAB_0000947a:
            iVar6 = (int)(char)(bVar2 - 2);
            if (iVar6 < 1) {
              for (; iVar6 != 0; iVar6 = (int)(char)((char)iVar6 + -1)) {
                iVar14 = (int)psVar8[iVar6];
                if (iVar14 <= y) goto LAB_000094b8;
              }
            }
            else {
              for (; 0 < iVar6; iVar6 = (int)(char)((char)iVar6 + -1)) {
                iVar14 = (int)psVar8[iVar6];
                if (iVar14 <= y) goto LAB_000094b8;
              }
            }
            iVar14 = (int)psVar8[iVar6];
LAB_000094b8:
            unaff_r13 = (ushort *)(y - iVar14);
            uStack_34 = psVar8[iVar6 + 1] - iVar14;
            puStack_38 = unaff_r13;
            goto LAB_000095e0;
          }
          iVar6 = 0;
        }
      }
      else if (bVar1 == 1) {
        pbVar7 = map->y;
        if (y < (int)(uint)pbVar7[iVar6]) {
          if ((int)(uint)*pbVar7 <= y) {
LAB_000094f6:
            iVar6 = (int)(char)(bVar2 - 2);
            if (iVar6 < 1) {
              for (; iVar6 != 0; iVar6 = (int)(char)((char)iVar6 + -1)) {
                uVar11 = (uint)pbVar7[iVar6];
                if ((int)uVar11 <= y) goto LAB_00009534;
              }
            }
            else {
              for (; 0 < iVar6; iVar6 = (int)(char)((char)iVar6 + -1)) {
                uVar11 = (uint)pbVar7[iVar6];
                if ((int)uVar11 <= y) goto LAB_00009534;
              }
            }
            uVar11 = (uint)pbVar7[iVar6];
LAB_00009534:
            unaff_r13 = (ushort *)(y - uVar11);
            uStack_34 = pbVar7[iVar6 + 1] - uVar11;
            puStack_38 = unaff_r13;
            goto LAB_000095e0;
          }
          iVar6 = 0;
        }
      }
      else {
        if (bVar1 != 0x65) {
          uVar11 = iVar6 * iVar15 + iVar17;
          goto LAB_000095f0;
        }
        pcVar9 = map->y;
        if (y < pcVar9[iVar6]) {
          if (*pcVar9 <= y) {
LAB_0000956e:
            iVar6 = (int)(char)(bVar2 - 2);
            if (iVar6 < 1) {
              for (; iVar6 != 0; iVar6 = (int)(char)((char)iVar6 + -1)) {
                iVar14 = (int)pcVar9[iVar6];
                if (iVar14 <= y) goto LAB_000095a6;
              }
            }
            else {
              for (; 0 < iVar6; iVar6 = (int)(char)((char)iVar6 + -1)) {
                iVar14 = (int)pcVar9[iVar6];
                if (iVar14 <= y) goto LAB_000095a6;
              }
            }
            iVar14 = (int)pcVar9[iVar6];
LAB_000095a6:
            unaff_r13 = (ushort *)(y - iVar14);
            uStack_34 = pcVar9[iVar6 + 1] - iVar14;
            puStack_38 = unaff_r13;
            goto LAB_000095e0;
          }
          iVar6 = 0;
        }
      }
LAB_000093d2:
      uVar11 = iVar6 * iVar15 + iVar17;
      goto LAB_000095dc;
    }
    puVar13 = map->y;
    if ((int)(uint)puVar13[iVar6] <= y) goto LAB_000093d2;
    if (y < (int)(uint)*puVar13) {
      iVar6 = 0;
      goto LAB_000093d2;
    }
LAB_000093f8:
    iVar6 = (int)(char)(bVar2 - 2);
    if (iVar6 < 1) {
      for (; iVar6 != 0; iVar6 = (int)(char)((char)iVar6 + -1)) {
        uVar10 = puVar13[iVar6];
        if ((int)(uint)uVar10 <= y) goto LAB_0000943a;
      }
    }
    else {
      for (; 0 < iVar6; iVar6 = (int)(char)((char)iVar6 + -1)) {
        uVar10 = puVar13[iVar6];
        if ((int)(uint)uVar10 <= y) goto LAB_0000943a;
      }
    }
    uVar10 = puVar13[iVar6];
LAB_0000943a:
    unaff_r13 = (ushort *)(y - (uint)uVar10);
    uStack_34 = (uint)puVar13[iVar6 + 1] - (uint)uVar10;
    puStack_38 = unaff_r13;
LAB_000095e0:
    uVar12 = iVar6 * iVar15 + iVar17;
    uVar11 = uVar12;
    if (unaff_r10 == 0) {
LAB_000095f0:
      uVar12 = uVar11;
    }
    else {
      uVar11 = uVar12 + 1;
    }
    if (unaff_r13 != (ushort *)0x0) {
      uVar16 = uVar11 + iVar15;
      uVar18 = uVar12 + iVar15;
      goto LAB_00009604;
    }
  }
  else {
    if (bVar3 == 0x66) {
      unaff_r13 = map->x;
      if (x < (short)unaff_r13[iVar17]) {
        if ((short)*unaff_r13 <= x) {
          iVar17 = (int)(char)(bVar1 - 2);
          if (iVar17 < 1) {
            for (; iVar17 != 0; iVar17 = (int)(char)((char)iVar17 + -1)) {
              iVar14 = (int)(short)unaff_r13[iVar17];
              if (iVar14 <= x) goto LAB_000091fa;
            }
          }
          else {
            for (; 0 < iVar17; iVar17 = (int)(char)((char)iVar17 + -1)) {
              iVar14 = (int)(short)unaff_r13[iVar17];
              if (iVar14 <= x) goto LAB_000091fa;
            }
          }
          iVar14 = (int)(short)unaff_r13[iVar17];
LAB_000091fa:
          unaff_r10 = x - iVar14;
          unaff_r9 = (short)unaff_r13[iVar17 + 1] - iVar14;
          iStack_40 = unaff_r10;
          uStack_3c = unaff_r9;
          goto LAB_000090fa;
        }
        iVar17 = 0;
      }
      goto LAB_0000930e;
    }
    if (bVar3 == 1) {
      pbVar7 = map->x;
      if (x < (int)(uint)pbVar7[iVar17]) {
        if ((int)(uint)*pbVar7 <= x) {
          iVar17 = (int)(char)(bVar1 - 2);
          if (iVar17 < 1) {
            for (; iVar17 != 0; iVar17 = (int)(char)((char)iVar17 + -1)) {
              uVar11 = (uint)pbVar7[iVar17];
              if ((int)uVar11 <= x) goto LAB_00009276;
            }
          }
          else {
            for (; 0 < iVar17; iVar17 = (int)(char)((char)iVar17 + -1)) {
              uVar11 = (uint)pbVar7[iVar17];
              if ((int)uVar11 <= x) goto LAB_00009276;
            }
          }
          uVar11 = (uint)pbVar7[iVar17];
LAB_00009276:
          unaff_r10 = x - uVar11;
          unaff_r9 = pbVar7[iVar17 + 1] - uVar11;
          iStack_40 = unaff_r10;
          uStack_3c = unaff_r9;
          goto LAB_000090fa;
        }
        iVar17 = 0;
      }
      goto LAB_0000930e;
    }
    if (bVar3 == 0x65) {
      pcVar9 = map->x;
      if (x < pcVar9[iVar17]) {
        if (*pcVar9 <= x) {
          iVar17 = (int)(char)(bVar1 - 2);
          if (iVar17 < 1) {
            for (; iVar17 != 0; iVar17 = (int)(char)((char)iVar17 + -1)) {
              iVar14 = (int)pcVar9[iVar17];
              if (iVar14 <= x) goto LAB_000092e8;
            }
          }
          else {
            for (; 0 < iVar17; iVar17 = (int)(char)((char)iVar17 + -1)) {
              iVar14 = (int)pcVar9[iVar17];
              if (iVar14 <= x) goto LAB_000092e8;
            }
          }
          iVar14 = (int)pcVar9[iVar17];
LAB_000092e8:
          unaff_r10 = x - iVar14;
          unaff_r9 = pcVar9[iVar17 + 1] - iVar14;
          iStack_40 = unaff_r10;
          uStack_3c = unaff_r9;
          goto LAB_000090fa;
        }
        iVar17 = 0;
      }
      goto LAB_0000930e;
    }
LAB_000090fa:
    bVar1 = map->type_y;
    if (bVar1 != 2) {
      if (bVar1 == 0x66) {
        psVar8 = map->y;
        if (psVar8[iVar6] <= y) goto LAB_000095cc;
        if (y < *psVar8) {
          iVar6 = 0;
          goto LAB_000095cc;
        }
        goto LAB_0000947a;
      }
      if (bVar1 == 1) {
        pbVar7 = map->y;
        if ((int)(uint)pbVar7[iVar6] <= y) goto LAB_000095cc;
        if (y < (int)(uint)*pbVar7) {
          iVar6 = 0;
          goto LAB_000095cc;
        }
        goto LAB_000094f6;
      }
      if (bVar1 == 0x65) {
        pcVar9 = map->y;
        if (pcVar9[iVar6] <= y) goto LAB_000095cc;
        if (y < *pcVar9) {
          iVar6 = 0;
          goto LAB_000095cc;
        }
        goto LAB_0000956e;
      }
      goto LAB_000095e0;
    }
    puVar13 = map->y;
    if (y < (int)(uint)puVar13[iVar6]) {
      if (y < (int)(uint)*puVar13) {
        iVar6 = 0;
        goto LAB_000095cc;
      }
      goto LAB_000093f8;
    }
LAB_000095cc:
    uStack_34 = 1;
    puStack_38 = (ushort *)0x0;
    uVar12 = iVar6 * iVar15 + iVar17;
    uVar11 = uVar12;
    if (unaff_r10 != 0) {
      uVar11 = uVar12 + 1;
      goto LAB_00009600;
    }
LAB_000095dc:
    uStack_34 = 1;
    puStack_38 = (ushort *)0x0;
    uVar12 = uVar11;
  }
LAB_00009600:
  uVar16 = uVar11;
  uVar18 = uVar12;
LAB_00009604:
  uVar4 = (uint)(char)map->type_z;
  if (uVar4 == 1) {
    pvVar5 = map->z;
    uVar12 = (uint)*(byte *)((int)pvVar5 + uVar12);
    uStack_2c = (uint)*(byte *)((int)pvVar5 + uVar18);
    uVar16 = (uint)*(byte *)((int)pvVar5 + uVar16);
    uVar4 = (uint)*(byte *)((int)pvVar5 + uVar11);
    uStack_28 = uVar16;
  }
  else if (uVar4 == 3) {
    pvVar5 = map->z;
    uVar12 = (uint)*(byte *)((int)pvVar5 + uVar12) << 8;
    uStack_2c = (uint)*(byte *)((int)pvVar5 + uVar18) << 8;
    uVar16 = (uint)*(byte *)((int)pvVar5 + uVar16) << 8;
    uVar4 = (uint)*(byte *)((int)pvVar5 + uVar11) << 8;
    uStack_28 = uVar16;
  }
  else if (uVar4 == 0x65) {
    pvVar5 = map->z;
    uVar12 = (uint)*(char *)((int)pvVar5 + uVar12);
    uVar4 = (uint)*(char *)((int)pvVar5 + uVar11);
    uStack_2c = (uint)*(char *)((int)pvVar5 + uVar18);
    uVar16 = (uint)*(char *)((int)pvVar5 + uVar16);
    uStack_28 = uVar16;
  }
  else if (uVar4 == 0x67) {
    pvVar5 = map->z;
    uVar12 = (int)*(char *)((int)pvVar5 + uVar12) << 8;
    uStack_2c = (int)*(char *)((int)pvVar5 + uVar18) << 8;
    uVar16 = (int)*(char *)((int)pvVar5 + uVar16) << 8;
    uVar4 = (int)*(char *)((int)pvVar5 + uVar11) << 8;
    uStack_28 = uVar16;
  }
  else if (uVar4 == 2) {
    pvVar5 = map->z;
    uVar12 = (uint)*(ushort *)((int)pvVar5 + uVar12 * 2);
    uVar16 = (uint)*(ushort *)((int)pvVar5 + uVar16 * 2);
    uStack_2c = (uint)*(ushort *)((int)pvVar5 + uVar18 * 2);
    uVar4 = (uint)*(ushort *)((int)pvVar5 + uVar11 * 2);
    uStack_28 = uVar16;
  }
  else if (uVar4 == 0x66) {
    pvVar5 = map->z;
    uVar12 = (uint)*(short *)((int)pvVar5 + uVar12 * 2);
    uVar4 = (uint)*(short *)((int)pvVar5 + uVar11 * 2);
    uStack_2c = (uint)*(short *)((int)pvVar5 + uVar18 * 2);
    uVar16 = (uint)*(short *)((int)pvVar5 + uVar16 * 2);
    uStack_28 = uVar16;
  }
  if ((int)uVar12 < (int)uVar4) {
    uVar11 = (unaff_r10 * (uVar4 - uVar12)) / unaff_r9;
  }
  else {
    uVar11 = -((unaff_r10 * (uVar12 - uVar4)) / unaff_r9);
  }
  iStack_24 = uVar12 + uVar11;
  if ((int)uStack_2c < (int)uVar16) {
    uVar11 = (iStack_40 * (uStack_28 - uStack_2c)) / uStack_3c;
  }
  else {
    uVar11 = -((iStack_40 * (uStack_2c - uStack_28)) / uStack_3c);
  }
  iVar17 = uStack_2c + uVar11;
  if (iStack_24 < iVar17) {
    uVar11 = (uint)((int)puStack_38 * (iVar17 - iStack_24)) / uStack_34;
  }
  else {
    uVar11 = -((uint)((int)puStack_38 * (iStack_24 - iVar17)) / uStack_34);
  }
  return uVar11 + iStack_24;
}

/* ---- add_sat_s32 at 0x9798, called by: FUN_00040216, FUN_00040d44, FUN_0004bde0, FUN_0005062e, FUN_000538e0, FUN_00053fdc, FUN_000571b4, FUN_0005df7e, FUN_0005f02e, FUN_00061c6c, FUN_000648ca, FUN_0006a32e and 16 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] saturated add */

int add_sat_s32(int a,int b)

{
  char cVar1;
  int iVar2;
  
  cVar1 = (a < 0) + (b < 0);
  iVar2 = b + a;
  if (((cVar1 == '\0' || cVar1 == '\x02') && (char)((iVar2 < 0) + (b < 0)) == '\x01') &&
     (iVar2 = 0x7fffffff, a < 0)) {
    iVar2 = -0x80000000;
  }
  return iVar2;
}

/* ---- add_sat_u32 at 0x97aa, called by: FUN_0005062e, FUN_000547c6, FUN_00056064, FUN_00056fd2, FUN_00057f44, FUN_0005d808, FUN_0006a32e, FUN_0006e526, FUN_0006fad0, FUN_000700de, FUN_0007037c, FUN_0007c420 and 8 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] saturated add */

uint add_sat_u32(uint a,uint b)

{
  uint uVar1;
  
  uVar1 = b + a;
  if (uVar1 < b) {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* ---- mul_div_s32 at 0x97b8, called by: FUN_0003627a, FUN_0003634c, FUN_0003637c, FUN_00036e74, FUN_0003a4de, FUN_0003b2c2, FUN_00040216, FUN_00040d44, FUN_000420be, FUN_00042d2e, FUN_000437b4, FUN_0004bde0 and 61 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] a * b / c, 64 bit intermediate, saturated */

int mul_div_s32(int a,int b,int c)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  byte bVar4;
  ulonglong uVar5;
  bool bVar6;
  bool bVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar12;
  uint uVar11;
  uint uVar14;
  uint uVar13;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  uint uVar33;
  uint uVar34;
  uint uVar35;
  uint uVar36;
  uint uVar37;
  uint uVar38;
  uint uVar39;
  uint uVar40;
  uint uVar41;
  uint uVar42;
  uint uVar43;
  uint uVar44;
  uint uVar45;
  uint uVar46;
  
  uVar5 = (longlong)a * (longlong)b;
  uVar46 = (uint)(uVar5 >> 0x20);
  uVar17 = (uint)uVar5;
  bVar6 = (uVar5 & 0x8000000000000000) != 0;
  uVar18 = uVar46 & 0x7fffffff | (uint)bVar6 * -0x80000000;
  bVar6 = !bVar6;
  if (!bVar6) {
    uVar18 = -uVar18;
  }
  bVar7 = !bVar6;
  if ((c & 0x80000000U) != 0) {
    bVar7 = !bVar7;
  }
  if (c == 0) {
    c = 1;
  }
  if (((uint)c < uVar18) || ((uVar18 == c && ((bVar6 || (uVar17 == 0)))))) {
    uVar17 = 0x7fffffff;
    if (bVar7) {
      uVar17 = 0x80000000;
    }
  }
  else {
    uVar18 = uVar17 - !bVar6;
    uVar46 = uVar46 - (uVar17 < uVar18);
    bVar6 = c < 0;
    uVar17 = (uint)bVar6 << 9;
    uVar16 = uVar18 * 2;
    uVar18 = uVar46 * 2 | (uint)((uVar18 & 0x80000000) != 0);
    bVar2 = (int)uVar46 < 0 == bVar6;
    bVar3 = bVar6 == ((uVar46 & 0x80000000) != 0);
    uVar10 = (uint)bVar2 * (uVar18 - c) + (uint)!bVar2 * (uVar18 + c);
    cVar1 = bVar2 * (uVar18 < uVar10) + !bVar2 * (uVar10 < uVar18);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar18 = (uint)bVar4 << 8;
    uVar8 = uVar17 | uVar18 & 0xfffffeff;
    uVar11 = uVar10 * 2 | (uint)((uVar16 & 0x80000000) != 0);
    bVar2 = (bVar4 & 1) == ((byte)(uVar8 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar8 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
    uVar12 = (uint)bVar2 * (uVar11 - c) + (uint)!bVar2 * (uVar11 + c);
    cVar1 = bVar2 * (uVar11 < uVar12) + !bVar2 * (uVar12 < uVar11);
    uVar10 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar9 = uVar17 | uVar18 & 0xfffffefe;
    uVar11 = uVar9 | uVar10;
    uVar13 = uVar12 * 2 | (uint)((uVar16 & 0x40000000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar12 & 0x80000000) != 0);
    uVar14 = (uint)bVar2 * (uVar13 - c) + (uint)!bVar2 * (uVar13 + c);
    cVar1 = bVar2 * (uVar13 < uVar14) + !bVar2 * (uVar14 < uVar13);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar19 = uVar9 | uVar10 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar10 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar13 = uVar14 * 2 | (uint)((uVar16 & 0x20000000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar14 & 0x80000000) != 0);
    uVar14 = (uint)bVar2 * (uVar13 - c) + (uint)!bVar2 * (uVar13 + c);
    cVar1 = bVar2 * (uVar13 < uVar14) + !bVar2 * (uVar14 < uVar13);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar20 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar13 = uVar14 * 2 | (uint)((uVar16 & 0x10000000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar14 & 0x80000000) != 0);
    uVar14 = (uint)bVar2 * (uVar13 - c) + (uint)!bVar2 * (uVar13 + c);
    cVar1 = bVar2 * (uVar13 < uVar14) + !bVar2 * (uVar14 < uVar13);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar21 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar13 = uVar14 * 2 | (uint)((uVar16 & 0x8000000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar14 & 0x80000000) != 0);
    uVar14 = (uint)bVar2 * (uVar13 - c) + (uint)!bVar2 * (uVar13 + c);
    cVar1 = bVar2 * (uVar13 < uVar14) + !bVar2 * (uVar14 < uVar13);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar22 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar13 = uVar14 * 2 | (uint)((uVar16 & 0x4000000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar14 & 0x80000000) != 0);
    uVar14 = (uint)bVar2 * (uVar13 - c) + (uint)!bVar2 * (uVar13 + c);
    cVar1 = bVar2 * (uVar13 < uVar14) + !bVar2 * (uVar14 < uVar13);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar23 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar15 = uVar14 * 2 | (uint)((uVar16 & 0x2000000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar14 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar15 - c) + (uint)!bVar2 * (uVar15 + c);
    cVar1 = bVar2 * (uVar15 < uVar13) + !bVar2 * (uVar13 < uVar15);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar15 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x1000000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar24 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x800000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar25 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x400000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar26 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x200000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar27 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x100000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar28 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x80000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar29 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x40000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar30 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x20000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar31 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x10000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar32 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x8000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar33 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x4000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar34 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x2000) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar35 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x1000) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar36 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x800) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar37 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x400) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar38 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x200) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar39 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x100) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar40 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x80) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar41 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x40) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar42 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x20) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar43 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 0x10) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar44 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 8) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar12 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar45 = uVar9 | uVar11 & 0xfffffeff | uVar12;
    uVar9 = uVar9 | uVar11 & 0xfffffefe;
    uVar11 = uVar9 | uVar12;
    uVar14 = uVar13 * 2 | (uint)((uVar16 & 4) != 0);
    bVar2 = ((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar11 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar14 - c) + (uint)!bVar2 * (uVar14 + c);
    cVar1 = bVar2 * (uVar14 < uVar13) + !bVar2 * (uVar13 < uVar14);
    uVar11 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar14 = uVar9 | uVar12 & 0xfffffeff | uVar11;
    uVar9 = uVar9 | uVar12 & 0xfffffefe;
    uVar12 = uVar9 | uVar11;
    uVar16 = uVar13 * 2 | (uint)((uVar16 & 2) != 0);
    bVar2 = ((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar12 >> 9) & 1) == ((uVar13 & 0x80000000) != 0);
    uVar12 = (uint)bVar2 * (uVar16 - c) + (uint)!bVar2 * (uVar16 + c);
    cVar1 = bVar2 * (uVar16 < uVar12) + !bVar2 * (uVar12 < uVar16);
    uVar11 = uVar9 | uVar11 & 0xfffffeff |
             (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar17 = ((((((((((((((((((((((((((((((((uint)(((byte)((uVar17 | uVar18) >> 8) & 1) ==
                                                  ((byte)((uVar17 | uVar18) >> 9) & 1)) << 1 |
                                           (uint)(((byte)((uVar8 | uVar10) >> 8) & 1) ==
                                                 ((byte)((uVar8 | uVar10) >> 9) & 1))) << 1 |
                                          (uint)(((byte)(uVar19 >> 8) & 1) ==
                                                ((byte)(uVar19 >> 9) & 1))) << 1 |
                                         (uint)(((byte)(uVar20 >> 8) & 1) ==
                                               ((byte)(uVar20 >> 9) & 1))) << 1 |
                                        (uint)(((byte)(uVar21 >> 8) & 1) ==
                                              ((byte)(uVar21 >> 9) & 1))) << 1 |
                                       (uint)(((byte)(uVar22 >> 8) & 1) == ((byte)(uVar22 >> 9) & 1)
                                             )) << 1 |
                                      (uint)(((byte)(uVar23 >> 8) & 1) == ((byte)(uVar23 >> 9) & 1))
                                      ) << 1 | (uint)(((byte)(uVar15 >> 8) & 1) ==
                                                     ((byte)(uVar15 >> 9) & 1))) << 1 |
                                    (uint)(((byte)(uVar24 >> 8) & 1) == ((byte)(uVar24 >> 9) & 1)))
                                    << 1 | (uint)(((byte)(uVar25 >> 8) & 1) ==
                                                 ((byte)(uVar25 >> 9) & 1))) << 1 |
                                  (uint)(((byte)(uVar26 >> 8) & 1) == ((byte)(uVar26 >> 9) & 1))) <<
                                  1 | (uint)(((byte)(uVar27 >> 8) & 1) == ((byte)(uVar27 >> 9) & 1))
                                 ) << 1 | (uint)(((byte)(uVar28 >> 8) & 1) ==
                                                ((byte)(uVar28 >> 9) & 1))) << 1 |
                               (uint)(((byte)(uVar29 >> 8) & 1) == ((byte)(uVar29 >> 9) & 1))) << 1
                              | (uint)(((byte)(uVar30 >> 8) & 1) == ((byte)(uVar30 >> 9) & 1))) << 1
                             | (uint)(((byte)(uVar31 >> 8) & 1) == ((byte)(uVar31 >> 9) & 1))) << 1
                            | (uint)(((byte)(uVar32 >> 8) & 1) == ((byte)(uVar32 >> 9) & 1))) << 1 |
                           (uint)(((byte)(uVar33 >> 8) & 1) == ((byte)(uVar33 >> 9) & 1))) << 1 |
                          (uint)(((byte)(uVar34 >> 8) & 1) == ((byte)(uVar34 >> 9) & 1))) << 1 |
                         (uint)(((byte)(uVar35 >> 8) & 1) == ((byte)(uVar35 >> 9) & 1))) << 1 |
                        (uint)(((byte)(uVar36 >> 8) & 1) == ((byte)(uVar36 >> 9) & 1))) << 1 |
                       (uint)(((byte)(uVar37 >> 8) & 1) == ((byte)(uVar37 >> 9) & 1))) << 1 |
                      (uint)(((byte)(uVar38 >> 8) & 1) == ((byte)(uVar38 >> 9) & 1))) << 1 |
                     (uint)(((byte)(uVar39 >> 8) & 1) == ((byte)(uVar39 >> 9) & 1))) << 1 |
                    (uint)(((byte)(uVar40 >> 8) & 1) == ((byte)(uVar40 >> 9) & 1))) << 1 |
                   (uint)(((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1))) << 1 |
                  (uint)(((byte)(uVar42 >> 8) & 1) == ((byte)(uVar42 >> 9) & 1))) << 1 |
                 (uint)(((byte)(uVar43 >> 8) & 1) == ((byte)(uVar43 >> 9) & 1))) << 1 |
                (uint)(((byte)(uVar44 >> 8) & 1) == ((byte)(uVar44 >> 9) & 1))) << 1 |
               (uint)(((byte)(uVar45 >> 8) & 1) == ((byte)(uVar45 >> 9) & 1))) << 1 |
              (uint)(((byte)(uVar14 >> 8) & 1) == ((byte)(uVar14 >> 9) & 1))) << 1 |
             (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1))) +
             (uint)(bVar6 != (int)uVar46 < 0);
    if (uVar17 != 0) {
      if ((uVar17 & 0x80000000) == 0) {
        if (bVar7) {
          uVar17 = 0x80000000;
        }
      }
      else if (!bVar7) {
        uVar17 = 0x7fffffff;
      }
    }
  }
  return uVar17;
}

/* ---- mul_div_u32 at 0x98bc, called by: FUN_00037ac0, FUN_0003b2c2, FUN_000427f8, FUN_00048b7a, FUN_0005062e, FUN_00053734, FUN_00053fdc, FUN_0005f02e, FUN_00065bd4, FUN_0006cda2, FUN_0007cbaa, FUN_0007f26c and 9 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] a * b / c, 64 bit intermediate, saturated */

uint mul_div_u32(uint a,uint b,uint c)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  byte bVar4;
  bool bVar5;
  ulonglong uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  uint uVar33;
  uint uVar34;
  uint uVar35;
  uint uVar36;
  uint uVar37;
  uint uVar38;
  uint uVar39;
  uint uVar40;
  uint uVar41;
  
  if (c == 0) {
    c = 1;
  }
  uVar7 = 0xffffffff;
  uVar6 = (ulonglong)a * (ulonglong)b;
  uVar41 = (uint)(uVar6 >> 0x20);
  if (uVar41 < c) {
    bVar2 = (uVar6 & 0x8000000000000000) == 0;
    uVar41 = uVar41 << 1 | (uint)((uVar6 & 0x80000000) != 0);
    uVar7 = uVar41 - c;
    bVar3 = uVar41 < uVar7;
    bVar4 = bVar2 * bVar3 + (!bVar2 && !bVar3);
    bVar2 = (bVar2 && bVar3) != (!bVar2 && !bVar3);
    bVar5 = bVar2 == (bool)(bVar4 >> 1);
    uVar11 = (uint)CONCAT11(bVar4,bVar5);
    uVar10 = (int)uVar6 << 2;
    uVar41 = uVar7 * 2 | (uint)((uVar6 & 0x40000000) != 0);
    bVar2 = bVar2 == (bool)(bVar4 >> 1);
    bVar3 = (bool)(bVar4 >> 1) == ((uVar7 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar41 - c) + (uint)!bVar2 * (uVar41 + c);
    cVar1 = bVar2 * (uVar41 < uVar8) + !bVar2 * (uVar8 < uVar41);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 & 0xfffffefe | uVar7;
    uVar11 = uVar11 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x80000000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar13 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x40000000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar14 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x20000000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar15 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x10000000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar16 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x8000000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar17 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x4000000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar18 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x2000000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar19 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x1000000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar20 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x800000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar21 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x400000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar22 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x200000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar23 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x100000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar24 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x80000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar25 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x40000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar26 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x20000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar27 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x10000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar28 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x8000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar29 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x4000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar30 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x2000) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar31 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x1000) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar32 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x800) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar33 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x400) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar34 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x200) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar35 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x100) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar36 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x80) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar37 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x40) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar38 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x20) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar39 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 0x10) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar40 = uVar11 | uVar41 & 0xfffffeff | uVar7;
    uVar11 = uVar11 | uVar41 & 0xfffffefe;
    uVar41 = uVar11 | uVar7;
    uVar9 = uVar8 * 2 | (uint)((uVar10 & 8) != 0);
    bVar2 = ((byte)(uVar41 >> 8) & 1) == ((byte)(uVar41 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar41 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar9 - c) + (uint)!bVar2 * (uVar9 + c);
    cVar1 = bVar2 * (uVar9 < uVar8) + !bVar2 * (uVar8 < uVar9);
    uVar41 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar9 = uVar11 | uVar7 & 0xfffffeff | uVar41;
    uVar11 = uVar11 | uVar7 & 0xfffffefe;
    uVar7 = uVar11 | uVar41;
    uVar10 = uVar8 * 2 | (uint)((uVar10 & 4) != 0);
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar10 - c) + (uint)!bVar2 * (uVar10 + c);
    cVar1 = bVar2 * (uVar10 < uVar7) + !bVar2 * (uVar7 < uVar10);
    uVar7 = uVar11 | uVar41 & 0xfffffeff |
            (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar7 = (((((((((((((((((((((((((((((((uint)bVar5 << 1 |
                                         (uint)(((byte)(uVar12 >> 8) & 1) ==
                                               ((byte)(uVar12 >> 9) & 1))) << 1 |
                                        (uint)(((byte)(uVar13 >> 8) & 1) ==
                                              ((byte)(uVar13 >> 9) & 1))) << 1 |
                                       (uint)(((byte)(uVar14 >> 8) & 1) == ((byte)(uVar14 >> 9) & 1)
                                             )) << 1 |
                                      (uint)(((byte)(uVar15 >> 8) & 1) == ((byte)(uVar15 >> 9) & 1))
                                      ) << 1 | (uint)(((byte)(uVar16 >> 8) & 1) ==
                                                     ((byte)(uVar16 >> 9) & 1))) << 1 |
                                    (uint)(((byte)(uVar17 >> 8) & 1) == ((byte)(uVar17 >> 9) & 1)))
                                    << 1 | (uint)(((byte)(uVar18 >> 8) & 1) ==
                                                 ((byte)(uVar18 >> 9) & 1))) << 1 |
                                  (uint)(((byte)(uVar19 >> 8) & 1) == ((byte)(uVar19 >> 9) & 1))) <<
                                  1 | (uint)(((byte)(uVar20 >> 8) & 1) == ((byte)(uVar20 >> 9) & 1))
                                 ) << 1 | (uint)(((byte)(uVar21 >> 8) & 1) ==
                                                ((byte)(uVar21 >> 9) & 1))) << 1 |
                               (uint)(((byte)(uVar22 >> 8) & 1) == ((byte)(uVar22 >> 9) & 1))) << 1
                              | (uint)(((byte)(uVar23 >> 8) & 1) == ((byte)(uVar23 >> 9) & 1))) << 1
                             | (uint)(((byte)(uVar24 >> 8) & 1) == ((byte)(uVar24 >> 9) & 1))) << 1
                            | (uint)(((byte)(uVar25 >> 8) & 1) == ((byte)(uVar25 >> 9) & 1))) << 1 |
                           (uint)(((byte)(uVar26 >> 8) & 1) == ((byte)(uVar26 >> 9) & 1))) << 1 |
                          (uint)(((byte)(uVar27 >> 8) & 1) == ((byte)(uVar27 >> 9) & 1))) << 1 |
                         (uint)(((byte)(uVar28 >> 8) & 1) == ((byte)(uVar28 >> 9) & 1))) << 1 |
                        (uint)(((byte)(uVar29 >> 8) & 1) == ((byte)(uVar29 >> 9) & 1))) << 1 |
                       (uint)(((byte)(uVar30 >> 8) & 1) == ((byte)(uVar30 >> 9) & 1))) << 1 |
                      (uint)(((byte)(uVar31 >> 8) & 1) == ((byte)(uVar31 >> 9) & 1))) << 1 |
                     (uint)(((byte)(uVar32 >> 8) & 1) == ((byte)(uVar32 >> 9) & 1))) << 1 |
                    (uint)(((byte)(uVar33 >> 8) & 1) == ((byte)(uVar33 >> 9) & 1))) << 1 |
                   (uint)(((byte)(uVar34 >> 8) & 1) == ((byte)(uVar34 >> 9) & 1))) << 1 |
                  (uint)(((byte)(uVar35 >> 8) & 1) == ((byte)(uVar35 >> 9) & 1))) << 1 |
                 (uint)(((byte)(uVar36 >> 8) & 1) == ((byte)(uVar36 >> 9) & 1))) << 1 |
                (uint)(((byte)(uVar37 >> 8) & 1) == ((byte)(uVar37 >> 9) & 1))) << 1 |
               (uint)(((byte)(uVar38 >> 8) & 1) == ((byte)(uVar38 >> 9) & 1))) << 1 |
              (uint)(((byte)(uVar39 >> 8) & 1) == ((byte)(uVar39 >> 9) & 1))) << 1 |
             (uint)(((byte)(uVar40 >> 8) & 1) == ((byte)(uVar40 >> 9) & 1))) << 1 |
            (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1))) << 1 |
            (uint)(((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1));
  }
  return uVar7;
}

/* ---- split_u16 at 0x99e4, called by: FUN_0003993c, FUN_0003a484, FUN_0003c784, FUN_0003c8a8, FUN_00048d96, FUN_00049f5c, FUN_00091454, FUN_00093a4c, FUN_00093e50, FUN_000940c0, FUN_0009426c, FUN_000943ec and 28 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] stores the low byte at out, returns the high byte */

uint split_u16(ushort value,byte *out)

{
  *out = (byte)value;
  return (uint)(value >> 8);
}

/* ---- get_irq_mask at 0x2aec8, called by: FUN_0002a880, FUN_0002a8ce, FUN_0002a93e, FUN_0002a9ea, FUN_0002aa9e, FUN_0002b60c, FUN_0002b68e, FUN_0002b824, FUN_0002c358, FUN_0002ed64, FUN_0002ee16, FUN_0002f052 and 45 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] interrupt level from the status register */

uint get_irq_mask(void)

{
  uint in_sr;
  
  return in_sr >> 4 & 0xf;
}

/* ---- pulse_output_timer at 0x2b594, called by: pulse_output_dispatch */
/* [verified] pulse timer helper for one channel */

void pulse_output_timer(char param_1,uint param_2)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  short *psVar4;
  
  iVar3 = param_1 * 2;
  psVar4 = (short *)(iVar3 + -0x9c0);
  if (*psVar4 != 0) {
    uVar1 = DAT_fffff666;
    if ((*(ushort *)((int)&PTR_map1d_10000_type_y_000099f4 + param_1 * 2) & uVar1) == 0) {
      uVar1 = DAT_fffff456;
      iVar3 = ((param_2 & 0xffff) - ((uint)*(ushort *)(iVar3 + -0xbbc) - (uint)uVar1)) + -1;
    }
    else {
      uVar1 = DAT_fffff440;
      uVar2 = DAT_fffff456;
      iVar3 = (param_2 & 0xffff) - ((uint)uVar1 - (uint)uVar2);
    }
    if (iVar3 < 0) {
      iVar3 = 0;
    }
    *psVar4 = (short)iVar3;
  }
  return;
}

/* ---- app_main_inf at 0x338ec, called by: app_start */
/* WARNING: Removing unreachable block (ram,0x00034f20) */
/* WARNING: Removing unreachable block (ram,0x00034f3c) */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [inferred] called by the start stub at 0x8008 */

void app_main_inf(void)

{
  undefined1 uVar1;
  ulonglong uVar2;
  bool bVar3;
  ushort uVar4;
  undefined2 uVar5;
  char cVar7;
  char cVar8;
  char cVar9;
  char cVar10;
  int iVar6;
  byte bVar11;
  sbyte sVar12;
  undefined1 *puVar13;
  char *pcVar14;
  char *pcVar15;
  undefined2 *puVar16;
  undefined1 *puVar17;
  undefined **ppuVar18;
  uint *puVar19;
  undefined1 *puVar20;
  undefined *puVar21;
  undefined *puVar22;
  undefined *puVar23;
  undefined *puVar24;
  undefined *puVar25;
  undefined *puVar26;
  undefined *puVar27;
  undefined *puVar28;
  int iVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  int iVar33;
  undefined *puVar34;
  undefined4 *puVar35;
  undefined1 *puVar36;
  undefined4 uVar37;
  undefined1 *puVar38;
  undefined1 *puVar39;
  uint uVar40;
  float fVar41;
  float local_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  undefined *puStack_58;
  undefined1 uStack_54;
  uint uStack_50;
  undefined1 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined *puStack_40;
  undefined **ppuStack_3c;
  undefined4 *puStack_38;
  uint local_34;
  
  if (DAT_ffffbea2 == '\0') {
    if (DAT_ffffbe9e == '\0') {
      DAT_ffffbe9e = -0x30;
    }
    else {
      FUN_0002ae44(0xd2);
    }
  }
  DAT_ffffbea2 = 0;
  DAT_ffffbe9f = DAT_ffffbe9e;
  if (DAT_ffffbe9e == -0x2a) {
    DAT_ffffbe9f = '\0';
  }
  else {
    if (DAT_ffffbea0 == '\0') {
      DAT_ffffbea7 = 0;
      DAT_ffffbe9d = 0;
      FUN_0002a880(0,&DAT_0001f0c0);
      FUN_0003347a();
      FUN_0002aefa(&DAT_0001f52c);
      thunk_FUN_00035768();
      FUN_00035c8a();
      iVar33 = (int)engine_rpm;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 0x1f;
      }
      uVar40 = sat_u8(iVar33 >> 5);
      iVar33 = (int)DAT_ffff44b8;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff2653 = (undefined1)(iVar33 >> 2);
      iVar33 = (int)DAT_ffff44be;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff2654 = (undefined1)(iVar33 >> 2);
      iVar33 = (int)DAT_ffff44da;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff2655 = (undefined1)(iVar33 >> 2);
      iVar33 = (int)DAT_ffff44ba;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff2656 = (undefined1)(iVar33 >> 2);
      iVar33 = (int)app_a_raw;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff2657 = (undefined1)(iVar33 >> 2);
      iVar33 = (int)DAT_ffff44fa;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff2658 = (undefined1)(iVar33 >> 2);
      iVar33 = (int)DAT_ffff50be;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff2659 = (undefined1)(iVar33 >> 2);
      iVar33 = (int)DAT_ffff4498;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff265a = (undefined1)(iVar33 >> 2);
      DAT_ffff2652 = (char)uVar40;
      iVar33 = min_s((int)vehicle_speed,0xf);
      uVar2 = (longlong)((int)DAT_ffff4790 << 7) * 0x68db8bad;
      uVar40 = (uint)((uVar2 & 0x8000000000000000) != 0) * -2;
      DAT_ffff265b = (char)iVar33;
      uVar40 = sat_u8((((uVar40 | (uVar2 & 0x4000000000000000) != 0) << 1 |
                       (uint)((uVar2 & 0x2000000000000000) != 0)) << 0x10 |
                      ((uint)(uVar2 >> 0x20) & 0x1fffffff) >> 0xd) + (uint)((uVar40 & 0x4000) != 0)
                      + 0x80);
      iVar33 = (int)DAT_ffff44c8;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff265d = (undefined1)(iVar33 >> 2);
      iVar33 = (int)DAT_ffff44ca;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff265e = (undefined1)(iVar33 >> 2);
      iVar33 = (int)app_b_raw;
      if (iVar33 < 0) {
        iVar33 = iVar33 + 3;
      }
      DAT_ffff265f = (undefined1)(iVar33 >> 2);
      DAT_ffff265c = (char)uVar40;
      uVar40 = sat_u8((int)(uint)DAT_ffff33f4 >> 5);
      if ((DAT_ffff6e9c == '\0') && (DAT_ffff6f1b != '\0')) {
        if (DAT_ffff6f1b == '\x02') {
          iVar33 = (int)DAT_ffff3b98;
        }
        else {
          iVar33 = (int)cal_1eede;
        }
      }
      else {
        iVar33 = 0;
      }
      uVar30 = iVar33 / 5 + (iVar33 >> 0x1f);
      DAT_ffff2660 = (char)uVar40;
      iVar33 = sat_s8(uVar30 + ((uVar30 & 0x80000000) != 0));
      DAT_ffff2661 = (char)iVar33;
      DAT_ffff2662 = pack_bits8(0,0,0,0,0,DAT_ffff7969,brake_switch,DAT_ffff6b49);
      puVar13 = &DAT_ffff2054;
      DAT_ffff2663 = DAT_ffff272b;
      puVar36 = &DAT_ffff2664;
      iVar29 = 0x12;
      puVar38 = &DAT_ffff2652;
      puVar39 = &DAT_ffff2042;
      puVar17 = &DAT_ffff2676;
      puVar20 = &DAT_ffff2066;
      iVar33 = 0;
      do {
        uVar1 = *puVar38;
        puVar38 = puVar38 + 1;
        *puVar39 = uVar1;
        uVar1 = *puVar36;
        puVar36 = puVar36 + 1;
        iVar29 = iVar29 + -1;
        *puVar13 = uVar1;
        uVar1 = *puVar17;
        puVar17 = puVar17 + 1;
        *puVar20 = uVar1;
        puVar20 = puVar20 + 1;
        (&DAT_ffff2078)[iVar33] = (&DAT_ffff2688)[iVar33];
        puVar13 = puVar13 + 1;
        puVar39 = puVar39 + 1;
        iVar33 = iVar33 + 1;
      } while (iVar29 != 0);
      DAT_ffff202e = DAT_ffff269e;
      DAT_ffff2030 = DAT_ffff26a0;
      DAT_ffff2032 = DAT_ffff26a2;
      bVar11 = pack_bits8(DAT_ffffb063,DAT_ffff701f,0,0,DAT_ffff7ad4,DAT_ffff6bbe,DAT_ffff6d31,
                          cvt_can_fault_latch);
      DAT_ffff2038 = (short)DAT_ffffbea5 + (ushort)bVar11 * 0x100;
      DAT_ffff203a = DAT_ffff264a;
      DAT_ffff203c = DAT_ffff264c;
      DAT_ffff203e = DAT_ffff264e;
      DAT_ffff2040 = DAT_ffff2650;
      DAT_ffff202c = DAT_ffffbe9e;
      switch(DAT_ffffbe9e) {
      case -0x3f:
        _DAT_ffff2054 = (short)((uint)DAT_ffff1eb0 >> 0x10);
        sRamffff2056 = (short)DAT_ffff1eb0;
        sRamffff2058 = (short)((uint)DAT_ffff1eb4 >> 0x10);
        uRamffff205a = (undefined2)DAT_ffff1eb4;
        uRamffff205c = (undefined2)((uint)DAT_ffff1eb8 >> 0x10);
        uRamffff205e = (undefined2)DAT_ffff1eb8;
        break;
      case -0x3e:
        iVar33 = 4;
        puVar13 = &DAT_ffff2054;
        puVar17 = &DAT_ffff1ed8;
        do {
          iVar33 = iVar33 + -1;
          *puVar13 = puVar17[1];
          puVar13[1] = *puVar17;
          puVar13[2] = puVar17[3];
          puVar20 = puVar17 + 2;
          puVar17 = puVar17 + 4;
          puVar13[3] = *puVar20;
          puVar13 = puVar13 + 4;
        } while (iVar33 != 0);
        break;
      case -0x3d:
      case -0x3c:
        _DAT_ffff2054 = DAT_ffff2626;
        sRamffff2056 = DAT_ffff2628;
        break;
      case -0x3b:
      case -0x3a:
      case -0x33:
        _DAT_ffff2054 = DAT_ffff2624;
        sRamffff2056 = (short)((uint)DAT_ffff1fd8 >> 0x10);
        sRamffff2058 = (short)DAT_ffff1fd8;
        uRamffff205a = (undefined2)((uint)DAT_ffff1fdc >> 0x10);
        uRamffff205c = (undefined2)DAT_ffff1fdc;
        break;
      case -0x31:
        _DAT_ffff2054 = CONCAT11(DAT_ffff270b,DAT_ffff270c);
        sRamffff2056 = CONCAT11(DAT_ffff2620,DAT_ffff2622);
        sRamffff2058 = CONCAT11(DAT_ffff2621,DAT_ffff2623);
        break;
      case -0x2f:
      case -0x2d:
      case -0x2c:
      case -0x2b:
      case -0x21:
        _DAT_ffff2054 = (short)((uint)DAT_ffff1ebc >> 0x10);
        sRamffff2056 = (short)DAT_ffff1ebc;
        break;
      case -0x28:
        _DAT_ffff2054 = pedal_percent;
        sRamffff2056 = DAT_ffff466c;
        sRamffff2058 = pedal_torque_path;
        uRamffff205a = DAT_ffff466a;
        break;
      case -0x22:
        _DAT_ffff2054 = (short)((uint)DAT_ffff1fe0 >> 0x10);
        sRamffff2056 = (short)DAT_ffff1fe0;
        sRamffff2058 = (short)((uint)DAT_ffff1fe4 >> 0x10);
        uRamffff205a = (undefined2)DAT_ffff1fe4;
        break;
      case -0x1f:
        _DAT_ffff2054 = DAT_ffff26a4;
        sRamffff2056 = (short)((uint)DAT_ffff2090 >> 0x10);
        sRamffff2058 = (short)DAT_ffff2090;
        uRamffff205a = (undefined2)((uint)DAT_ffff208c >> 0x10);
        uRamffff205c = (undefined2)DAT_ffff208c;
      }
      cVar7 = FUN_0002a8bc(&DAT_0001ef80);
      if (cVar7 == '\0') {
        DAT_ffff2727 = '\x02';
        puStack_58 = &DAT_0001ef80;
        do {
          cVar7 = FUN_0002a8bc(puStack_58);
          if (cVar7 == '\0') {
            if (DAT_ffff2727 == '\x02') {
              DAT_ffff2028 = (short *)&DAT_ffff202c;
              DAT_ffff2726 = (byte)(DAT_ffff202d - 1) & 1;
              if ((int)(DAT_ffff202d - 1) < 0) {
                DAT_ffff2726 = -DAT_ffff2726;
              }
              DAT_ffff269a = 0;
              DAT_ffff2727 = '\x03';
            }
            else if (DAT_ffff2727 == '\x03') {
              FUN_0002fc60((int)(short)(DAT_ffff269a + 0x1c0),(int)*DAT_ffff2028,
                           (int)(char)DAT_ffff2726);
              DAT_ffff269a = DAT_ffff269a + 1;
              DAT_ffff2028 = DAT_ffff2028 + 1;
              if (0x2f < DAT_ffff269a) {
                DAT_ffff2727 = '\x04';
              }
            }
            else if (DAT_ffff2727 == '\x04') {
              uVar40 = sat_u16(DAT_ffff900c >> 0xb);
              FUN_0002fc60(0x1ff,uVar40 & 0xffff,0);
              DAT_ffff2727 = '\x05';
            }
            else if (DAT_ffff2727 == '\x05') {
              uVar40 = sat_u16(DAT_ffff9010 >> 0xb);
              FUN_0002fc60(0x1ff,uVar40 & 0xffff,1);
              DAT_ffff2727 = '\x06';
            }
          }
        } while (DAT_ffff2727 < '\x06');
      }
      FUN_00033482();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    DAT_ffffbea0 = DAT_ffffbea0 + -1;
  }
  DAT_ffffbe9c = 1;
  DAT_ffffbe9e = DAT_ffffbe9f;
  FUN_00033482();
  if ((((cal_0b3a5 == 0) && (DAT_ffffbea5 == '\x02')) && (DAT_ffffbeac == 0x43435052)) &&
     (((0xa11f < DAT_ffffbe80 && (DAT_ffffbeb0 < (undefined *)0xffff9000)) &&
      ((undefined *)0xffffb343 < DAT_ffffbeb4)))) {
    if (DAT_ffffbfb8 != 0x200) {
      DAT_ffffbeb9 = '\0';
      goto LAB_00033f6a;
    }
LAB_00033f4e:
    if (((DAT_ffffbe9e == '\0') && (DAT_ffff9000 == -0x55aa55ab)) &&
       (DAT_ffffbeb9 = '\x01', DAT_ffff9004 == 0x55aa55aa)) goto LAB_00033f6a;
  }
  else if (DAT_ffffbea9 == '\0') goto LAB_00033f4e;
  DAT_ffffbeb9 = '\0';
LAB_00033f6a:
  DAT_ffffbeac = 0;
  DAT_ffffbea8 = 0;
  FUN_0002a880(1,&DAT_0001f0c0);
  DAT_ffffbea6 = 0;
  FUN_00037b9e();
  if (DAT_ffffbeb9 == '\0') {
    FUN_0002a880(0,&DAT_0001f0c8);
  }
  uStack_54 = DAT_ffffec12._1_1_;
  DAT_ffffec12 = 0xa500;
  DAT_ffffec12 = 0x5a5f;
  DAT_ffffec10 = 0x5a00;
  DAT_ffffec10 = cal_09b54;
  DAT_ffffec10 = cal_09b56;
  FUN_00027ec4(&DAT_ffffbe80,&DAT_ffffbfb8,1);
  FUN_00027ec4(&DAT_ffff1800,&DAT_ffff9000,0);
  FUN_00027ec4(&DAT_ffff9000,&DAT_ffffbe80,(int)DAT_ffffbeb9);
  FUN_00027ec4(&DAT_ffffbfb8,&DAT_ffffbfbc,(int)DAT_ffffbeb9);
  FUN_00027ec4(&DAT_ffffbffc,&DAT_ffffc000,(int)DAT_ffffbeb9);
  DAT_ffff1ffc = (undefined2 *)&DAT_ffff0000;
  DAT_ffff2000 = &DAT_ffff1800;
  DAT_ffff2004 = &DAT_ffff1800;
  DAT_ffff2008 = &DAT_ffff1800;
  DAT_ffffed00 = 0;
  DAT_ffffed02 = 0;
  DAT_ffffed04 = 0;
  DAT_ffffed06 = 0;
  DAT_ffffed08 = 0;
  DAT_ffffed0a = 0;
  DAT_ffffed0c = 0;
  DAT_ffffed0e = 0;
  DAT_ffffed10 = 0;
  DAT_ffffed12 = 0;
  DAT_ffffed14 = 0;
  DAT_ffffed16 = 0;
  uVar4 = DAT_ffffed18;
  DAT_ffffed18 = uVar4 | 0xff;
  uVar4 = DAT_ffffed1a;
  uStack_50 = (uint)uVar4;
  DAT_ffffed1a = 0;
  DAT_ffffec00 = 0;
  DAT_ffffec02 = 0;
  DAT_ffffec04 = 0;
  DAT_ffffec06 = 0;
  DAT_ffffec08 = 0;
  DAT_ffffec0a = 0;
  DAT_ffffec20 = 0xf;
  DAT_ffffec22 = 0xffff;
  DAT_ffffec24 = 0x7777;
  DAT_ffffec26 = 0;
  FUN_000334dc();
  FUN_00033578();
  DAT_fffff700 = 0;
  DAT_fffff710 = 0;
  DAT_fffff712 = 0x40;
  DAT_fffff714 = 0;
  DAT_fffff716 = 2999;
  DAT_fffff718 = 0;
  DAT_fffff71a = 0;
  DAT_fffff71c = 0xffff;
  DAT_fffff002 = 0;
  DAT_fffff000 = 0;
  DAT_fffff001 = 0x47;
  DAT_fffff006 = 0xf2;
  DAT_fffff003 = 0;
  bVar11 = DAT_fffff004;
  DAT_fffff004 = bVar11 & 0x84;
  DAT_fffff00a = 0;
  DAT_fffff008 = 0x28;
  DAT_fffff009 = 0xb;
  DAT_fffff00e = 0xf2;
  DAT_fffff00b = 0;
  bVar11 = DAT_fffff00c;
  DAT_fffff00c = bVar11 & 0x84;
  DAT_fffff012 = 0;
  DAT_fffff010 = 0x20;
  DAT_fffff011 = 5;
  DAT_fffff016 = 0xf2;
  DAT_fffff013 = 0;
  bVar11 = DAT_fffff014;
  DAT_fffff014 = bVar11 & 0x84;
  DAT_fffff01a = 0;
  DAT_fffff018 = 0;
  DAT_fffff019 = 0xff;
  DAT_fffff01e = 0xf2;
  DAT_fffff01b = 0xff;
  bVar11 = DAT_fffff01c;
  DAT_fffff01c = bVar11 & 0x84;
  DAT_fffff022 = 0;
  DAT_fffff020 = 0;
  DAT_fffff021 = 0xff;
  DAT_fffff026 = 0xf2;
  DAT_fffff023 = 0xff;
  bVar11 = DAT_fffff024;
  DAT_fffff024 = bVar11 & 0x84;
  DAT_fffffc00 = 8;
  DAT_fffffc01 = 0;
  DAT_fffffc02 = 0;
  DAT_fffffc03 = 0;
  DAT_fffffc04 = 0;
  uVar1 = DAT_fffffc0c;
  DAT_fffffc0c = 0;
  DAT_fffffc10 = 8;
  DAT_fffffc11 = 0;
  DAT_fffffc12 = 0;
  DAT_fffffc13 = 0;
  DAT_fffffc14 = 0;
  uStack_4c = DAT_fffffc1c;
  DAT_fffffc1c = 0;
  DAT_ffffd000 = 0;
  DAT_ffffd800 = 0;
  DAT_ffffd008 = 1;
  DAT_ffffd808 = 1;
  iVar33 = 0x20;
  puVar16 = &DAT_ffffd100;
  do {
    *puVar16 = 0;
    puVar16[1] = 0;
    puVar16[2] = 0x700;
    iVar33 = iVar33 + -1;
    puVar16[3] = 0;
    puVar16[4] = 0;
    puVar16[5] = 0;
    puVar16[6] = 0;
    puVar16[7] = 0;
    puVar16[8] = 0;
    puVar16[9] = 0;
    puVar16 = puVar16 + 0x10;
  } while (iVar33 != 0);
  puVar16 = &DAT_ffffd900;
  iVar33 = 0x20;
  do {
    *puVar16 = 0;
    puVar16[1] = 0;
    puVar16[2] = 0x700;
    iVar33 = iVar33 + -1;
    puVar16[3] = 0;
    puVar16[4] = 0;
    puVar16[5] = 0;
    puVar16[6] = 0;
    puVar16[7] = 0;
    puVar16[8] = 0;
    puVar16[9] = 0;
    puVar16 = puVar16 + 0x10;
  } while (iVar33 != 0);
  DAT_ffffd00a = 0xffff;
  DAT_ffffd80a = 0xffff;
  DAT_ffffd052 = 0xffff;
  DAT_ffffd852 = 0xffff;
  DAT_ffffd050 = 0xffff;
  DAT_ffffd850 = 0xffff;
  DAT_fffff818 = 0xb7;
  DAT_fffff819 = 0x1f;
  DAT_fffff838 = 0xb7;
  DAT_fffff839 = 0x1f;
  DAT_fffff858 = 0x2f;
  DAT_fffff859 = 0x1f;
  DAT_fffff76e = 0xff;
  DAT_fffff72e = 0xff;
  DAT_fffff72f = 0xff;
  bVar11 = DAT_fffff819;
  DAT_fffff819 = bVar11 | 0x20;
  bVar11 = DAT_fffff839;
  DAT_fffff839 = bVar11 | 0x20;
  bVar11 = DAT_fffff859;
  DAT_fffff859 = bVar11 | 0x20;
  DAT_fffff860 = 1;
  DAT_fffff862 = 0xffff;
  DAT_fffff864 = 0xffff;
  DAT_fffff866 = 0xffff;
  DAT_fffff868 = 0xffff;
  DAT_fffff86a = 0xffff;
  DAT_fffff86c = 0;
  DAT_fffff86d = 0;
  DAT_fffff86e = 0;
  DAT_fffff870 = 1;
  DAT_fffff872 = 0xffff;
  DAT_fffff874 = 0xffff;
  DAT_fffff876 = 0xffff;
  DAT_fffff878 = 0xffff;
  DAT_fffff87a = 0xffff;
  DAT_fffff87c = 0;
  DAT_fffff87d = 0;
  DAT_fffff87e = 0;
  DAT_fffff7c2 = 0x5001;
  DAT_fffff7c4 = 0;
  DAT_fffff7c6 = 0;
  DAT_ffffe800 = 0;
  DAT_ffffe801 = 0;
  DAT_ffffe802 = 0;
  DAT_ffffe804 = 0;
  DAT_ffffe805 = 0;
  DAT_ffffe806 = 0;
  DAT_ffffec26 = 0;
  DAT_fffff708 = 1;
  cVar7 = FUN_0002a8bc(&DAT_0001efe8);
  DAT_ffff19e0 = cVar7 << 4;
  cVar7 = FUN_0002a8bc(&DAT_0001f040);
  FUN_0002f18e(cVar7 == '\0');
  if (DAT_ffffbeb9 == '\0') {
    FUN_0003347a();
    DAT_ffff2648 = FUN_0002f9f4(0xe,0);
    DAT_ffff2020 = (uint)DAT_ffff2648 * 0x41c64e6d + 0x3039;
    DAT_ffff9008 = DAT_ffff2020 >> 0x10;
    DAT_ffff9014 = (undefined2)DAT_ffff2020;
    FUN_0002faf0(0);
    FUN_0002fa5e(0xe,DAT_ffff2020 & 0xffff,0);
  }
  ppuVar18 = (undefined **)0x0;
  uStack_48 = 0;
  uStack_44 = 0;
  puVar34 = (undefined *)0x0;
  do {
    puVar21 = *ppuVar18;
    puVar22 = ppuVar18[1];
    puVar23 = ppuVar18[2];
    puVar24 = ppuVar18[3];
    puVar25 = ppuVar18[4];
    puVar26 = ppuVar18[5];
    puVar27 = ppuVar18[6];
    puVar28 = ppuVar18[7];
    ppuVar18 = ppuVar18 + 8;
    puVar34 = puVar28 + (int)(puVar27 +
                             (int)(puVar26 +
                                  (int)(puVar25 +
                                       (int)(puVar24 +
                                            (int)(puVar23 +
                                                 (int)(puVar22 +
                                                      (int)(puVar21 +
                                                           (int)(puVar34 +
                                                                ((uint)puVar28 >> 0x18) +
                                                                ((uint)puVar28 >> 0x10) +
                                                                ((uint)puVar28 >> 8) +
                                                                ((uint)puVar27 >> 0x18) +
                                                                ((uint)puVar27 >> 0x10) +
                                                                ((uint)puVar27 >> 8) +
                                                                ((uint)puVar26 >> 0x18) +
                                                                ((uint)puVar26 >> 0x10) +
                                                                ((uint)puVar26 >> 8) +
                                                                ((uint)puVar25 >> 0x18) +
                                                                ((uint)puVar25 >> 0x10) +
                                                                ((uint)puVar25 >> 8) +
                                                                ((uint)puVar24 >> 0x18) +
                                                                ((uint)puVar24 >> 0x10) +
                                                                ((uint)puVar24 >> 8) +
                                                                ((uint)puVar23 >> 0x18) +
                                                                ((uint)puVar23 >> 0x10) +
                                                                ((uint)puVar23 >> 8) +
                                                                ((uint)puVar22 >> 0x18) +
                                                                ((uint)puVar22 >> 0x10) +
                                                                ((uint)puVar22 >> 8) +
                                                                ((uint)puVar21 >> 0x18) +
                                                                ((uint)puVar21 >> 0x10) +
                                                                ((uint)puVar21 >> 8)))))))));
  } while (ppuVar18 < &PTR_DAT_00008000);
  puStack_38 = &DAT_ffff1eb0;
  iVar33 = 0;
  uVar40 = 0;
  puStack_40 = puVar34;
  ppuStack_3c = ppuVar18;
  do {
    if (((uint)ppuVar18 & 0xffff) == 0) {
      *(char *)((int)puStack_38 + ((uint)ppuVar18 >> 0x10) + 0x27) = (char)puVar34;
      puVar34 = (undefined *)0x0;
      uVar37 = 0;
      if ((ppuVar18 == (undefined **)0x80000) &&
         (cVar7 = FUN_0002a8bc(&DAT_0001f040), cVar7 == '\0')) {
        uVar37 = 1;
      }
      FUN_0002f18e(uVar37);
      if (&UNK_000fffff < ppuVar18) break;
    }
    puVar24 = *ppuVar18;
    puVar21 = ppuVar18[1];
    puVar22 = ppuVar18[2];
    puVar27 = ppuVar18[3];
    puVar25 = ppuVar18[4];
    puVar28 = ppuVar18[5];
    puVar26 = ppuVar18[6];
    puVar23 = ppuVar18[7];
    ppuVar18 = ppuVar18 + 8;
    uVar40 = uVar40 ^ (uint)puVar24 ^ (uint)puVar24 >> 0x10 ^ (uint)puVar21 ^ (uint)puVar21 >> 0x10
             ^ (uint)puVar22 ^ (uint)puVar22 >> 0x10 ^ (uint)puVar27 ^ (uint)puVar27 >> 0x10 ^
             (uint)puVar25 ^ (uint)puVar25 >> 0x10 ^ (uint)puVar28 ^ (uint)puVar28 >> 0x10 ^
             (uint)puVar26 ^ (uint)puVar26 >> 0x10 ^ (uint)puVar23 ^ (uint)puVar23 >> 0x10;
    puVar34 = puVar26 + ((uint)puVar26 >> 0x10) +
              (int)(puVar28 + ((uint)puVar28 >> 0x10) +
                   (int)(puVar25 + ((uint)puVar25 >> 0x10) +
                        (int)(puVar27 + ((uint)puVar27 >> 0x10) +
                             (int)(puVar22 + ((uint)puVar22 >> 0x10) +
                                  (int)(puVar21 + ((uint)puVar21 >> 0x10) +
                                       (int)(puVar24 + ((uint)puVar24 >> 0x10) +
                                            (int)(puVar34 +
                                                 ((uint)puVar23 >> 0x18) + ((uint)puVar23 >> 8) +
                                                 ((uint)puVar26 >> 0x18) + ((uint)puVar26 >> 8) +
                                                 ((uint)puVar28 >> 0x18) + ((uint)puVar28 >> 8) +
                                                 ((uint)puVar25 >> 0x18) + ((uint)puVar25 >> 8) +
                                                 ((uint)puVar27 >> 0x18) + ((uint)puVar27 >> 8) +
                                                 ((uint)puVar22 >> 0x18) + ((uint)puVar22 >> 8) +
                                                 ((uint)puVar21 >> 0x18) + ((uint)puVar21 >> 8) +
                                                 ((uint)puVar24 >> 0x18) + ((uint)puVar24 >> 8))))))
                        )) + (int)(puVar23 + ((uint)puVar23 >> 0x10));
    iVar33 = iVar33 + (int)(puVar24 + ((uint)puVar24 >> 0x10)) +
             (int)(puVar21 + ((uint)puVar21 >> 0x10)) + (int)(puVar22 + ((uint)puVar22 >> 0x10)) +
             (int)(puVar27 + ((uint)puVar27 >> 0x10)) + (int)(puVar25 + ((uint)puVar25 >> 0x10)) +
             (int)(puVar28 + ((uint)puVar28 >> 0x10)) + (int)(puVar26 + ((uint)puVar26 >> 0x10)) +
             (int)(puVar23 + ((uint)puVar23 >> 0x10));
  } while( true );
  DAT_ffff26e0 = '\0';
  pcVar15 = (char *)(puStack_38 + 10);
  iVar29 = 8;
  do {
    cVar7 = *pcVar15;
    pcVar14 = pcVar15 + 1;
    iVar29 = iVar29 + -1;
    pcVar15 = pcVar15 + 2;
    DAT_ffff26e0 = *pcVar14 + cVar7 + DAT_ffff26e0;
  } while (iVar29 != 0);
  DAT_ffff260a = (short)iVar33;
  DAT_ffff260c = (short)uVar40;
  if ((DAT_ffff26e0 != '\0') && (cal_0b3a5 != 0)) {
    FUN_0002ae44(0xc2);
  }
  FUN_0002fb2c(0);
  cVar7 = FUN_0002a8bc(&DAT_0001f040);
  FUN_0002f18e(cVar7 == '\0');
  FUN_00032f94(&DAT_0001fa68);
  FUN_000334dc();
  Ramfffff400 = 0;
  FUN_000331d0(&DAT_0001f6a8);
  FUN_0003320c(&DAT_0001f67c);
  FUN_000331de(&DAT_0001f6a8);
  FUN_000332fe(&DAT_0001f990);
  FUN_000332fe(&DAT_0001f998);
  FUN_000332fe(&DAT_0001f9a0);
  FUN_000332fe(&DAT_0001f9a8);
  FUN_000332fe(&DAT_0001f9b0);
  FUN_000332fe(&DAT_0001f9b8);
  FUN_000332fe(&DAT_0001f9c0);
  FUN_000332fe(&DAT_0001f9c8);
  FUN_0003320c(&DAT_0001f6b0);
  FUN_00033338(&DAT_0001f990);
  FUN_00033338(&DAT_0001f998);
  FUN_00033338(&DAT_0001f9a0);
  FUN_00033338(&DAT_0001f9a8);
  FUN_00033338(&DAT_0001f9b0);
  FUN_00033338(&DAT_0001f9b8);
  FUN_00033338(&DAT_0001f9c0);
  FUN_00033338(&DAT_0001f9c8);
  FUN_000331d0(&DAT_0001f710);
  FUN_000331d0(&DAT_0001f708);
  FUN_0003320c(&DAT_0001f6dc);
  FUN_000331de(&DAT_0001f710);
  FUN_000331de(&DAT_0001f708);
  FUN_000331d0(&DAT_0001f744);
  FUN_0003320c(&DAT_0001f718);
  FUN_000331de(&DAT_0001f744);
  FUN_000331d0(&DAT_0001f980);
  FUN_000331d0(&DAT_0001f988);
  FUN_0003320c(&DAT_0001f954);
  FUN_000331de(&DAT_0001f980);
  FUN_000331de(&DAT_0001f988);
  FUN_000332fe(&DAT_0001f9d0);
  FUN_000332fe(&DAT_0001f9d8);
  FUN_000332fe(&DAT_0001f9e0);
  FUN_000332fe(&DAT_0001f9e8);
  FUN_0003320c(&DAT_0001f74c);
  FUN_00033338(&DAT_0001f9d0);
  FUN_00033338(&DAT_0001f9d8);
  FUN_00033338(&DAT_0001f9e0);
  FUN_00033338(&DAT_0001f9e8);
  FUN_000331d0(&DAT_0001f7a4);
  FUN_000331d0(&DAT_0001f7ac);
  FUN_0003320c(&DAT_0001f778);
  FUN_000331de(&DAT_0001f7a4);
  FUN_000331de(&DAT_0001f7ac);
  FUN_000331d0(&DAT_0001f80c);
  FUN_0003320c(&DAT_0001f7e0);
  FUN_000331de(&DAT_0001f80c);
  FUN_0003320c(&DAT_0001f7b4);
  FUN_000331d0(&DAT_0001f840);
  FUN_000331d0(&DAT_0001f848);
  FUN_0003320c(&DAT_0001f814);
  FUN_000331de(&DAT_0001f840);
  FUN_000331de(&DAT_0001f848);
  FUN_000331d0(&DAT_0001f87c);
  FUN_0003320c(&DAT_0001f850);
  FUN_000331de(&DAT_0001f87c);
  FUN_000331d0(&DAT_0001f8b0);
  FUN_0003320c(&DAT_0001f884);
  FUN_000331de(&DAT_0001f8b0);
  FUN_000331d0(&DAT_0001f8e4);
  FUN_0003320c(&DAT_0001f8b8);
  FUN_000331de(&DAT_0001f8e4);
  FUN_000331d0(&DAT_0001f918);
  FUN_0003320c(&DAT_0001f8ec);
  FUN_000331de(&DAT_0001f918);
  FUN_000331d0(&DAT_0001f94c);
  FUN_0003320c(&DAT_0001f920);
  FUN_000331de(&DAT_0001f94c);
  FUN_00033578();
  FUN_0002aefa(&DAT_0001f4fc);
  FUN_0002aefa(&DAT_0001f50c);
  FUN_0002aefa(&DAT_0001f51c);
  FUN_0002aefa(&DAT_0001f52c);
  FUN_0002aefa(&DAT_0001f53c);
  FUN_0002aefa(&DAT_0001f54c + cal_09a8c * 0x10);
  FUN_0002aefa(&DAT_0001f56c);
  FUN_0002aefa(&DAT_0001f57c + cal_09a8c * 0x10);
  FUN_0002aefa(&DAT_0001f59c);
  FUN_0002aefa(&DAT_0001f5ac);
  FUN_0002aefa(&cal_1f5bc);
  cVar7 = FUN_00027bb0();
  if (cVar7 == '\0') {
    DAT_ffff26a4 = 0xf01;
    DAT_ffff208c = 0;
    DAT_ffff2090 = 0;
    FUN_0002ae44(0xdf);
  }
  fVar41 = 0.0;
  iVar33 = 4;
  puVar34 = &DAT_00009d60;
  fStack_74 = 0.0;
  do {
    local_78 = *(float *)(puVar34 + 8);
    fStack_74 = (float)FUN_00027cc4(puVar34,puVar34 + 4);
    if ((fStack_74 != local_78) && (FUN_00027cd8(&local_78), fStack_74 != local_78)) {
      DAT_ffff26a4 = 0xf05;
      FUN_00027d40(&fStack_74,&DAT_ffff208c);
      FUN_00027d40(&local_78,&DAT_ffff2090);
      FUN_0002ae44(0xe1);
      break;
    }
    iVar33 = iVar33 + -1;
    puVar34 = puVar34 + 0xc;
  } while (iVar33 != 0);
  iVar33 = 0x24;
  puVar34 = &DAT_00009b68;
  fStack_6c = fVar41;
  do {
    fStack_70 = *(float *)(puVar34 + 8);
    fStack_6c = (float)FUN_00027cb0(puVar34,puVar34 + 4);
    if ((fStack_6c != fStack_70) && (FUN_00027cd8(&fStack_70), fStack_6c != fStack_70)) {
      DAT_ffff26a4 = 0xf03;
      FUN_00027d40(&fStack_6c,&DAT_ffff208c);
      FUN_00027d40(&fStack_70,&DAT_ffff2090);
      FUN_0002ae44(0xe1);
      break;
    }
    iVar33 = iVar33 + -1;
    puVar34 = puVar34 + 0xc;
  } while (iVar33 != 0);
  iVar33 = 6;
  puVar34 = &DAT_00009d18;
  fStack_64 = fVar41;
  do {
    fStack_68 = *(float *)(puVar34 + 8);
    fStack_64 = (float)FUN_00027cba(puVar34,puVar34 + 4);
    if ((fStack_64 != fStack_68) && (FUN_00027cd8(&fStack_68), fStack_64 != fStack_68)) {
      DAT_ffff26a4 = 0xf04;
      FUN_00027d40(&fStack_64,&DAT_ffff208c);
      FUN_00027d40(&fStack_68,&DAT_ffff2090);
      FUN_0002ae44(0xe1);
      break;
    }
    iVar33 = iVar33 + -1;
    puVar34 = puVar34 + 0xc;
  } while (iVar33 != 0);
  iVar33 = 7;
  puVar34 = &DAT_00009d90;
  fStack_5c = fVar41;
  while( true ) {
    fStack_60 = *(float *)(puVar34 + 8);
    fStack_5c = (float)FUN_00027cce(puVar34,puVar34 + 4);
    if ((fStack_5c != fStack_60) && (FUN_00027cd8(&fStack_60), fStack_5c != fStack_60)) break;
    iVar33 = iVar33 + -1;
    puVar34 = puVar34 + 0xc;
    if (iVar33 == 0) {
LAB_00034afc:
      FUN_0003037a();
      FUN_00033028(0);
      DAT_ffff270a = 0x10;
      cVar7 = FUN_00033132(&DAT_0001f9f0);
      cVar8 = FUN_00033132(&DAT_0001fa04);
      cVar9 = FUN_00033132(&DAT_0001fa2c);
      cVar10 = FUN_00033132(&DAT_0001fa18);
      if (((cVar7 != '\0' || cVar8 != '\0') || cVar9 != '\0') || cVar10 != '\0') {
        DAT_ffff2626 = (short)((int)(uint)DAT_ffff1fec >> 2) +
                       (short)((int)(uint)DAT_ffff1fee >> 2) * 0x100;
        DAT_ffff2628 = (short)((int)(uint)DAT_ffff1ff0 >> 2) +
                       (short)((int)(uint)DAT_ffff1ff2 >> 2) * 0x100;
        FUN_0002ae44(0xc4);
      }
      DAT_ffffbe9d = 1;
      DAT_ffff6e9c = 1;
      DAT_ffff2705 = cal_09a8c;
      FUN_0002f18e(1);
      uVar40 = FUN_00035aae(5);
      if ((uVar40 & 0x80) == 0x80) {
        DAT_ffff271e = 1;
        FUN_00035af8();
        DAT_ffff19e1 = FUN_00035aae(4);
        bVar11 = FUN_00035aae(5);
        DAT_ffff19e2 = bVar11 & 0x3f;
        uVar40 = FUN_00035aae(6);
        DAT_ffff19e3 = (byte)uVar40 & 0x3f;
        DAT_ffff19e4 = (byte)((int)(uVar40 & 0x80) >> 3) | 1;
        if (DAT_ffffbeb9 == '\0') {
          FUN_00035a62();
        }
      }
      else {
        DAT_ffff271e = 0;
      }
      FUN_00031dbc();
      FUN_00031e1c();
      FUN_00031fb6();
      FUN_00032192();
      FUN_0003237c();
      FUN_00032526();
      FUN_000365d2();
      FUN_0003037a();
      DAT_ffff19d6 = *(ushort *)cal_1f27c >> 6;
      DAT_ffffbfb8 = 0x200;
      thunk_FUN_00035768();
      FUN_000365a4();
      FUN_0003624c();
      FUN_00036232();
      if (cal_09de4 == 0) {
        DAT_ffff6b30 = 0;
        DAT_ffff4470 = 0;
      }
      else {
        DAT_ffff6b30 = 1;
        FUN_00036214();
      }
      DAT_ffff26b2 = *(ushort *)cal_1f22c >> 6;
      FUN_0003627a();
      DAT_ffff4476 = 0;
      DAT_ffff2734 = (cal_09de6 & 0xf00U) == 0x100;
      if ((bool)DAT_ffff2734) {
        DAT_ffff4478 = 0x7fff;
      }
      DAT_ffff26f4 = 1;
      FUN_000364cc();
      FUN_00036420();
      FUN_00036528();
      FUN_0003653c();
      DAT_ffff4494 = *(ushort *)cal_1f1dc >> 6;
      DAT_ffff4496 = DAT_ffff4494;
      FUN_000365d6();
      FUN_00036816();
      FUN_00036738();
      FUN_00036764();
      FUN_00036778();
      FUN_0003678c();
      FUN_0003683a();
      FUN_000368da();
      FUN_000367b4();
      FUN_000367a0();
      FUN_000367c8();
      FUN_000367da();
      FUN_00036804();
      FUN_00036a1a();
      FUN_00036b80();
      iVar33 = 0x10;
      DAT_ffffbffc = 0x200;
      iVar29 = 0;
      do {
        iVar6 = iVar29 * 4;
        iVar33 = iVar33 + -1;
        (&DAT_ffffbfbc)[iVar29] =
             (uint)(byte)(&DAT_00008412)[iVar6] * 0x100 +
             (uint)(byte)(&DAT_00008411)[iVar6] * 0x10000 +
             (uint)(byte)(&DAT_00008410)[iVar6] * 0x1000000 + (uint)(byte)(&DAT_00008413)[iVar6];
        iVar29 = iVar29 + 1;
      } while (iVar33 != 0);
      FUN_00036bf4();
      FUN_00036c08();
      FUN_00036dac();
      FUN_00036dca();
      FUN_00036e58();
      FUN_00036856();
      FUN_00036ff4();
      FUN_00036e74();
      FUN_000376f4();
      FUN_00038bd4();
      FUN_00037bf8();
      FUN_00037c14();
      FUN_00037c28();
      FUN_00035c24();
      DAT_ffffbea7 = 1;
      bVar11 = FUN_0002a8bc(&DAT_0001efe8);
      DAT_ffff19e0 = DAT_ffff19e0 | bVar11;
      FUN_0002f18e(1);
      if (DAT_ffffbeb9 == '\0') {
        FUN_00049f5c();
        FUN_00032cd0();
      }
      FUN_0002f18e(0);
      DAT_ffff2753 = 0;
      DAT_ffff2755 = 0;
      DAT_ffff2754 = 1;
      DAT_ffff2756 = 1;
      puVar35 = &DAT_ffff20a0;
      iVar33 = 0xf;
      do {
        iVar33 = iVar33 + -1;
        *puVar35 = 0xffffffff;
        puVar35[1] = 0xffffffff;
        puVar35 = puVar35 + 2;
      } while (iVar33 != 0);
      puVar35 = &DAT_ffff2118;
      iVar33 = 3;
      do {
        iVar33 = iVar33 + -1;
        *puVar35 = 0xffffffff;
        puVar35[1] = 0xffffffff;
        puVar35 = puVar35 + 2;
      } while (iVar33 != 0);
      puVar16 = &DAT_ffff21b8;
      iVar33 = 4;
      do {
        iVar33 = iVar33 + -1;
        *(undefined1 *)(puVar16 + 2) = 0x3a;
        *(undefined1 *)(puVar16 + 5) = 0x3a;
        puVar16 = puVar16 + 6;
      } while (iVar33 != 0);
      FUN_0002ace0(1,&cal_1f40c);
      FUN_000366f6();
      DAT_ffff9018 = (undefined1)((ushort)(DAT_ffff260a + DAT_ffff260c) >> 8);
      DAT_ffff9019 = (undefined1)(DAT_ffff260a + DAT_ffff260c);
      DAT_ffff901a = (undefined1)((ushort)(DAT_ffff260a - DAT_ffff260c) >> 8);
      DAT_ffff901b = (undefined1)(DAT_ffff260a - DAT_ffff260c);
      DAT_ffffadeb = 1;
      FUN_0004ab12();
      FUN_00036228();
      FUN_000306fa(&DAT_0001f13c);
      FUN_0003655a();
      FUN_00036550();
      DAT_ffff2736 = DAT_ffff6c30;
      FUN_00036260();
      FUN_00037bc0();
      FUN_00038ba2();
      FUN_000393f0();
      FUN_0002e7f0(&DAT_ffff21f8,1);
      FUN_0003974a();
      FUN_0002e7f0(&DAT_ffff2400,0);
      FUN_00036bda();
      FUN_00036e42();
      FUN_00036a10();
      FUN_0003687a();
      FUN_000368b4();
      FUN_000368d0();
      FUN_00036d92();
      FUN_00037006();
      if ((DAT_ffff48c4 & 0xf000) == 0x2000) {
        sVar12 = cal_09def;
      }
      else if ((DAT_ffff48c4 & 0xf000) == 0x1000) {
        sVar12 = cal_09dee;
      }
      else {
        sVar12 = cal_09df0;
      }
      *(sbyte *)cal_1f46c = sVar12 + -1;
      *(undefined1 *)cal_1f470 = 0;
      FUN_0003801a();
      FUN_00037ab6();
      FUN_00037bdc();
      FUN_00035c8a();
      FUN_0002f18e(0);
      DAT_ffffbe9e = 0;
      DAT_ffff9000 = 0xaa55aa55;
      DAT_ffff9004 = 0x55aa55aa;
      DAT_ffff2719 = DAT_ffffbea9;
      DAT_ffff271a = FUN_0002a8bc(&DAT_0001f040);
      if ((DAT_ffff271a == '\0') || (cal_0b3a5 != 0)) {
        DAT_ffffbea9 = 0;
      }
      else {
        DAT_ffffbea9 = 1;
      }
      Ramfffff400 = 0;
      DAT_fffff430 = 0;
      DAT_ffffed00 = 0;
      DAT_ffffed02 = 0;
      DAT_ffffed04 = 0x50b;
      DAT_ffffed06 = 0xaa10;
      DAT_ffffed08 = 0x7006;
      DAT_ffffed0a = 0x9407;
      DAT_ffffed0c = 0x52bd;
      DAT_ffffed0e = 0;
      DAT_ffffed10 = 0xcc0e;
      DAT_ffffed12 = 0x3b00;
      DAT_ffffed14 = 0x5500;
      DAT_ffffed16 = 8;
      uVar4 = DAT_fffff42c;
      DAT_fffff42c = uVar4 & 0x10;
      uVar5 = DAT_fffff45e;
      DAT_fffff45e = 0;
      uVar4 = DAT_fffff460;
      DAT_fffff460 = uVar4 & 0x101;
      uVar4 = DAT_fffff62c;
      DAT_fffff62c = uVar4 & 0x100;
      uVar5 = DAT_fffff62e;
      DAT_fffff62e = 0;
      uVar4 = DAT_fffff480;
      DAT_fffff480 = uVar4 & 0x6211;
      uVar5 = DAT_fffff522;
      DAT_fffff522 = 0;
      uVar5 = DAT_fffff5a2;
      DAT_fffff5a2 = 0;
      uVar5 = DAT_fffff66a;
      DAT_fffff66a = 0;
      uVar5 = DAT_fffff69e;
      DAT_fffff69e = 0;
      uVar5 = DAT_fffff6e8;
      DAT_fffff6e8 = 0;
      uVar4 = DAT_fffff5ca;
      DAT_fffff5ca = uVar4 & 3;
      uVar4 = DAT_ffffed1a;
      local_34 = (uint)uVar4;
      DAT_ffffed1a = 0;
      DAT_fffff42e = 6;
      DAT_fffff524 = 4;
      DAT_fffff5a4 = 2;
      DAT_fffff6a0 = 0x12;
      DAT_fffff6ea = 2;
      Ramfffff400 = 0x769b0000;
      DAT_fffff710 = 1;
      DAT_fffff002 = 0;
      DAT_fffff00a = 0x70;
      DAT_fffff012 = 0x30;
      DAT_fffff01a = 0;
      DAT_fffff022 = 0;
      FUN_0002e75a(1);
      FUN_0002e75a(0xfffffffe);
      DAT_ffffbea6 = 1;
      FUN_00037b9e();
      DAT_ffff26da = 0;
      DAT_ffff26db = 0;
      DAT_ffffbe9c = 0;
      DAT_ffff2706 = 0;
      DAT_ffff2707 = 0;
      FUN_0002f18e(1);
      FUN_00032cd4();
      get_irq_mask();
      do {
        FUN_00035986();
        FUN_00027ec4(DAT_ffff1ffc,DAT_ffff1ffc + 8,1);
        DAT_ffff1ffc = DAT_ffff1ffc + 8;
        if (DAT_ffff1ffc == &DAT_ffff1800) {
          DAT_ffff1ffc = &DAT_ffff1900;
        }
        if ((undefined2 *)((int)&DAT_ffffbffe + 1) < DAT_ffff1ffc) {
          DAT_ffff1ffc = (undefined2 *)&DAT_ffff0000;
        }
        iVar33 = 0;
        puVar19 = (uint *)((uint)DAT_ffff26e1 << 0x10);
        do {
          uVar40 = *puVar19;
          uVar30 = puVar19[1];
          uVar31 = puVar19[2];
          uVar32 = puVar19[3];
          puVar19 = puVar19 + 4;
          iVar33 = iVar33 + uVar40 + (uVar40 >> 8) + (uVar40 >> 0x10) + (uVar40 >> 0x18) + uVar30 +
                   (uVar30 >> 8) + (uVar30 >> 0x10) + (uVar30 >> 0x18) + uVar31 + (uVar31 >> 8) +
                   (uVar31 >> 0x10) + (uVar31 >> 0x18) + uVar32 + (uVar32 >> 8) + (uVar32 >> 0x10) +
                   (uVar32 >> 0x18);
        } while (((uint)puVar19 & 0xffff) != 0);
        (&DAT_ffff1ed8)[DAT_ffff26e1] = (char)iVar33;
        uVar40 = DAT_ffff26e1 + 1;
        DAT_ffff26e1 = (byte)uVar40;
        if ((uVar40 & 0xff) < 0x10) {
          bVar3 = false;
        }
        else {
          DAT_ffff26e0 = '\0';
          DAT_ffff26e1 = 0;
          pcVar15 = &DAT_ffff1ed8;
          iVar33 = 8;
          do {
            cVar7 = *pcVar15;
            pcVar14 = pcVar15 + 1;
            iVar33 = iVar33 + -1;
            pcVar15 = pcVar15 + 2;
            DAT_ffff26e0 = *pcVar14 + cVar7 + DAT_ffff26e0;
          } while (iVar33 != 0);
          bVar3 = true;
        }
        if (((bVar3) && (DAT_ffff26e0 != '\0')) && (cal_0b3a5 != 0)) {
          FUN_0002ae44(0xc2);
        }
      } while( true );
    }
  }
  DAT_ffff26a4 = 0xf02;
  FUN_00027d40(&fStack_5c,&DAT_ffff208c);
  FUN_00027d40(&fStack_60,&DAT_ffff2090);
  FUN_0002ae44(0xe1);
  goto LAB_00034afc;
}

/* ---- pulse_output_dispatch at 0x37168, called by: FUN_0002b70c */
/* [verified] per-channel timed pulse requests; pin mapping not traced */

void pulse_output_dispatch(void)

{
  if ((DAT_ffff2168 & 0x10000) != 0) {
    FUN_0002b562(0,DAT_ffff2168 & 0xffff,(int)DAT_ffff2138);
    DAT_ffff2168 = 0;
  }
  if ((DAT_ffff2178 & 0x10000) != 0) {
    FUN_0002b562(4,DAT_ffff2178 & 0xffff,(int)DAT_ffff213c);
    DAT_ffff2178 = 0;
  }
  if ((DAT_ffff2148 & 0x10000) != 0) {
    pulse_output_timer(0,DAT_ffff2148 & 0xffff);
    DAT_ffff2148 = 0;
  }
  if ((DAT_ffff2158 & 0x10000) != 0) {
    pulse_output_timer(4,DAT_ffff2158 & 0xffff);
    DAT_ffff2158 = 0;
  }
  if ((DAT_ffff216c & 0x10000) != 0) {
    FUN_0002b562(1,DAT_ffff216c & 0xffff,(int)DAT_ffff2139);
    DAT_ffff216c = 0;
  }
  if ((DAT_ffff217c & 0x10000) != 0) {
    FUN_0002b562(5,DAT_ffff217c & 0xffff,(int)DAT_ffff213d);
    DAT_ffff217c = 0;
  }
  if ((DAT_ffff214c & 0x10000) != 0) {
    pulse_output_timer(1,DAT_ffff214c & 0xffff);
    DAT_ffff214c = 0;
  }
  if ((DAT_ffff215c & 0x10000) != 0) {
    pulse_output_timer(5,DAT_ffff215c & 0xffff);
    DAT_ffff215c = 0;
  }
  if ((DAT_ffff2170 & 0x10000) != 0) {
    FUN_0002b562(2,DAT_ffff2170 & 0xffff,(int)DAT_ffff213a);
    DAT_ffff2170 = 0;
  }
  if ((DAT_ffff2180 & 0x10000) != 0) {
    FUN_0002b562(6,DAT_ffff2180 & 0xffff,(int)DAT_ffff213e);
    DAT_ffff2180 = 0;
  }
  if ((DAT_ffff2150 & 0x10000) != 0) {
    pulse_output_timer(2,DAT_ffff2150 & 0xffff);
    DAT_ffff2150 = 0;
  }
  if ((DAT_ffff2160 & 0x10000) != 0) {
    pulse_output_timer(6,DAT_ffff2160 & 0xffff);
    DAT_ffff2160 = 0;
  }
  if ((DAT_ffff2174 & 0x10000) != 0) {
    FUN_0002b562(3,DAT_ffff2174 & 0xffff,(int)DAT_ffff213b);
    DAT_ffff2174 = 0;
  }
  if ((DAT_ffff2184 & 0x10000) != 0) {
    FUN_0002b562(7,DAT_ffff2184 & 0xffff,(int)DAT_ffff213f);
    DAT_ffff2184 = 0;
  }
  if ((DAT_ffff2154 & 0x10000) != 0) {
    pulse_output_timer(3,DAT_ffff2154 & 0xffff);
    DAT_ffff2154 = 0;
  }
  if ((DAT_ffff2164 & 0x10000) != 0) {
    pulse_output_timer(7,DAT_ffff2164 & 0xffff);
    DAT_ffff2164 = 0;
  }
  return;
}

/* ---- fcan_register_mailboxes at 0x3901c, called by: FUN_0004ab12 */
/* [verified] F-CAN mailbox setup */

void fcan_register_mailboxes(char param_1,short param_2,undefined1 param_3)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (uint)param_2;
  uVar2 = (uint)(byte)(DAT_ffff21f8 + DAT_ffff21f9);
  if (param_1 == '\0') {
    (&DAT_ffff2200)[uVar2 * 4] = uVar1;
    (&DAT_ffff220c)[uVar2 * 0x10] = 1;
    DAT_ffff21f8 = DAT_ffff21f8 + '\x01';
  }
  else if (param_1 == '\x01') {
    (&DAT_ffff2200)[uVar2 * 4] = uVar1 | 0x80000000;
    (&DAT_ffff220c)[uVar2 * 0x10] = 3;
    DAT_ffff21f8 = DAT_ffff21f8 + '\x01';
  }
  else if (param_1 == '\x02') {
    if (uVar1 == 0x7a1) {
      DAT_ffff21f9 = DAT_ffff21f9 + '\x01';
      (&DAT_ffff2200)[uVar2 * 4] = 0xa00007a1;
      (&DAT_ffff220c)[uVar2 * 0x10] = 4;
    }
    else {
      DAT_ffff21f9 = DAT_ffff21f9 + '\x01';
      (&DAT_ffff2200)[uVar2 * 4] = uVar1 | 0x20000000;
      (&DAT_ffff220c)[uVar2 * 0x10] = 2;
    }
  }
  (&DAT_ffff220d)[uVar2 * 0x10] = param_3;
  return;
}

/* ---- ican_register_mailboxes at 0x394d0, called by: FUN_0004ab12 */
/* [verified] I-CAN (IMA-CAN) mailbox setup */

void ican_register_mailboxes(char param_1,short param_2,undefined1 param_3)

{
  uint uVar1;
  
  uVar1 = (uint)(byte)(DAT_ffff2400 + DAT_ffff2401);
  if (param_1 == '\0') {
    (&DAT_ffff2408)[uVar1 * 4] = (int)param_2;
    (&DAT_ffff2414)[uVar1 * 0x10] = 1;
    DAT_ffff2400 = DAT_ffff2400 + '\x01';
  }
  else if (param_1 == '\x02') {
    DAT_ffff2401 = DAT_ffff2401 + '\x01';
    (&DAT_ffff2408)[uVar1 * 4] = (int)param_2 | 0x1000;
    (&DAT_ffff2414)[uVar1 * 0x10] = 2;
  }
  (&DAT_ffff2415)[uVar1 * 0x10] = param_3;
  return;
}

/* ---- can_mailbox_read at 0x39612, called by: FUN_0003e61e, FUN_0003e7e4, FUN_0003ea16, FUN_0003ec30, FUN_0003eeb8, FUN_0003f08c, FUN_0003f40a, ican_task */
/* [verified] read a received CAN mailbox */

char can_mailbox_read(short param_1,char param_2,undefined1 *param_3)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  char cVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  char local_28;
  
  cVar6 = '\x01';
  iVar7 = (int)param_2;
  local_28 = '\x01';
  iVar9 = 0;
  if ('\0' < DAT_ffff2400) {
    do {
      iVar8 = iVar9 * 0x10;
      if ((int)param_1 == (&DAT_ffff2408)[iVar9 * 4]) {
        get_irq_mask();
        if ((&DAT_ffff2416)[iVar8] == '\x02') {
          iVar2 = 0;
          local_28 = '\0';
          if (iVar7 + -1 < iVar7) {
            if (1 < iVar7) {
              puVar4 = &DAT_ffff240c + iVar8;
              puVar3 = param_3;
              do {
                puVar5 = puVar4 + 1;
                iVar2 = iVar2 + 2;
                *puVar3 = *puVar4;
                puVar4 = puVar4 + 2;
                puVar3[1] = *puVar5;
                puVar3 = puVar3 + 2;
              } while (iVar2 < iVar7 + -1);
            }
            if (iVar2 < iVar7) {
              param_3[iVar2] = (&DAT_ffff240c)[iVar8 + iVar2];
            }
          }
          else if (0 < iVar7) {
            puVar4 = &DAT_ffff240c + iVar8;
            puVar3 = param_3;
            iVar2 = iVar7;
            do {
              uVar1 = *puVar4;
              puVar4 = puVar4 + 1;
              iVar2 = iVar2 + -1;
              *puVar3 = uVar1;
              puVar3 = puVar3 + 1;
            } while (iVar2 != 0);
          }
        }
        (&DAT_ffff2416)[iVar8] = 0;
        get_irq_mask();
        cVar6 = local_28;
        if (local_28 != '\x01') {
          return local_28;
        }
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < DAT_ffff2400);
  }
  return cVar6;
}

/* ---- pack_bits8 at 0x39834, called by: FUN_0003a058, FUN_0003a4de, FUN_0003c784, FUN_0003c8a8, FUN_0004453c, FUN_0004ab12, FUN_00053c1e, FUN_00090bd4, FUN_00091454, FUN_000935ac, FUN_00093a4c, FUN_000940c0 and 27 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] pack eight flags into one byte */

byte pack_bits8(byte b7,byte b6,byte b5,byte b4,byte b3,byte b2,byte b1,byte b0)

{
  byte bVar1;
  
  bVar1 = 0;
  if (b7 != 0) {
    bVar1 = 0x80;
  }
  if (b6 != 0) {
    bVar1 = bVar1 | 0x40;
  }
  if (b5 != 0) {
    bVar1 = bVar1 | 0x20;
  }
  if (b4 != 0) {
    bVar1 = bVar1 | 0x10;
  }
  if (b3 != 0) {
    bVar1 = bVar1 | 8;
  }
  if (b2 != 0) {
    bVar1 = bVar1 | 4;
  }
  if (b1 != 0) {
    bVar1 = bVar1 | 2;
  }
  if (b0 != 0) {
    bVar1 = bVar1 | 1;
  }
  return bVar1;
}

/* ---- can_rx_check at 0x3bdfe, called by: FUN_0003c636, FUN_0003d850, FUN_0003e61e, FUN_0003e7e4, FUN_0003ea16, FUN_0003ec30, FUN_0003eeb8, FUN_0003f08c, FUN_0003f40a, ican_task */
/* [verified] Honda nibble checksum and rolling counter check */

bool can_rx_check(short param_1,char param_2,byte *param_3)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = (int)param_2;
  iVar4 = 0;
  uVar7 = (uint)param_1;
  iVar9 = 0;
  if (iVar8 + -1 < iVar8) {
    if (1 < iVar8) {
      pbVar3 = param_3;
      do {
        bVar1 = *pbVar3;
        pbVar2 = pbVar3 + 1;
        iVar9 = iVar9 + 2;
        pbVar3 = pbVar3 + 2;
        iVar4 = (*pbVar2 & 0xf) +
                ((int)(uint)bVar1 >> 4) + iVar4 + (bVar1 & 0xf) + ((int)(uint)*pbVar2 >> 4);
      } while (iVar9 < iVar8 + -1);
    }
    if (iVar9 < iVar8) {
      uVar5 = (uint)param_3[iVar9];
      if ((int)uVar5 < 0) {
        uVar6 = ~(~uVar5 + 1 & 0xf) + 1;
      }
      else {
        uVar6 = uVar5 & 0xf;
      }
      iVar4 = ((int)uVar5 >> 4) + iVar4 + uVar6;
    }
  }
  else if (0 < iVar8) {
    do {
      uVar5 = (uint)*param_3;
      if ((int)uVar5 < 0) {
        uVar6 = ~(~uVar5 + 1 & 0xf) + 1;
      }
      else {
        uVar6 = uVar5 & 0xf;
      }
      iVar4 = ((int)uVar5 >> 4) + iVar4 + uVar6;
      iVar8 = iVar8 + -1;
      param_3 = param_3 + 1;
    } while (iVar8 != 0);
  }
  if ((int)uVar7 < 0) {
    uVar5 = ~(~uVar7 + 1 & 0x7ff) + 1;
  }
  else {
    uVar5 = uVar7 & 0x7ff;
  }
  if ((int)uVar5 < 0) {
    uVar5 = uVar5 + 0xff;
  }
  if ((int)uVar7 < 0) {
    uVar6 = ~(~uVar7 + 1 & 0xff) + 1;
  }
  else {
    uVar6 = uVar7 & 0xff;
  }
  if ((int)uVar6 < 0) {
    uVar6 = uVar6 + 0xf;
  }
  if ((int)uVar7 < 0) {
    uVar7 = ~(~uVar7 + 1 & 0xf) + 1;
  }
  else {
    uVar7 = uVar7 & 0xf;
  }
  uVar7 = ((int)(char)(uVar5 >> 0x18) << 0x10 | uVar5 >> 8 & 0xffff) + iVar4 + ((int)uVar6 >> 4) +
          uVar7 + 8;
  if ((int)uVar7 < 0) {
    uVar7 = ~(~uVar7 + 1 & 0xf) + 1;
  }
  else {
    uVar7 = uVar7 & 0xf;
  }
  return uVar7 == 0;
}

/* ---- can_checksum at 0x3bf4a, called by: FUN_0003c784, FUN_0003c8a8, ican_task */
/* [verified] Honda nibble checksum */

uint can_checksum(short param_1,char param_2,byte *param_3)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = (int)param_2;
  iVar4 = 0;
  uVar7 = (uint)param_1;
  iVar9 = 0;
  if (iVar8 + -1 < iVar8) {
    if (1 < iVar8) {
      pbVar3 = param_3;
      do {
        bVar1 = *pbVar3;
        pbVar2 = pbVar3 + 1;
        iVar9 = iVar9 + 2;
        pbVar3 = pbVar3 + 2;
        iVar4 = (*pbVar2 & 0xf) +
                ((int)(uint)bVar1 >> 4) + iVar4 + (bVar1 & 0xf) + ((int)(uint)*pbVar2 >> 4);
      } while (iVar9 < iVar8 + -1);
    }
    if (iVar9 < iVar8) {
      uVar5 = (uint)param_3[iVar9];
      if ((int)uVar5 < 0) {
        uVar6 = ~(~uVar5 + 1 & 0xf) + 1;
      }
      else {
        uVar6 = uVar5 & 0xf;
      }
      iVar4 = ((int)uVar5 >> 4) + iVar4 + uVar6;
    }
  }
  else if (0 < iVar8) {
    do {
      uVar5 = (uint)*param_3;
      if ((int)uVar5 < 0) {
        uVar6 = ~(~uVar5 + 1 & 0xf) + 1;
      }
      else {
        uVar6 = uVar5 & 0xf;
      }
      iVar4 = ((int)uVar5 >> 4) + iVar4 + uVar6;
      iVar8 = iVar8 + -1;
      param_3 = param_3 + 1;
    } while (iVar8 != 0);
  }
  if ((int)uVar7 < 0) {
    uVar5 = ~(~uVar7 + 1 & 0x7ff) + 1;
  }
  else {
    uVar5 = uVar7 & 0x7ff;
  }
  if ((int)uVar5 < 0) {
    uVar5 = uVar5 + 0xff;
  }
  if ((int)uVar7 < 0) {
    uVar6 = ~(~uVar7 + 1 & 0xff) + 1;
  }
  else {
    uVar6 = uVar7 & 0xff;
  }
  if ((int)uVar6 < 0) {
    uVar6 = uVar6 + 0xf;
  }
  if ((int)uVar7 < 0) {
    uVar7 = ~(~uVar7 + 1 & 0xf) + 1;
  }
  else {
    uVar7 = uVar7 & 0xf;
  }
  uVar7 = ((int)(char)(uVar5 >> 0x18) << 0x10 | uVar5 >> 8 & 0xffff) + iVar4 + ((int)uVar6 >> 4) +
          uVar7 + 8;
  if ((int)uVar7 < 0) {
    uVar7 = ~(~uVar7 + 1 & 0xf) + 1;
  }
  else {
    uVar7 = uVar7 & 0xf;
  }
  uVar7 = 0x10 - uVar7;
  if ((int)uVar7 < 0) {
    uVar7 = ~(~uVar7 + 1 & 0xf) + 1;
  }
  else {
    uVar7 = uVar7 & 0xf;
  }
  return uVar7;
}

/* ---- rx_1A4_decode at 0x3c306, called by: FUN_0003d850 */
/* [verified] F-CAN 0x1A4 */

void rx_1A4_decode(char param_1,int param_2)

{
  if (param_1 == '\0') {
    DAT_ffff6cc7 = 0;
    DAT_ffff6cc8 = 0;
    DAT_ffff6cc4 = 0;
    DAT_ffff6cc9 = 0;
    DAT_ffff6cc5 = 1;
    return;
  }
  DAT_ffff6cc7 = (*(byte *)(param_2 + 2) & 0x20) != 0;
  DAT_ffff6cc8 = (*(byte *)(param_2 + 2) & 0x10) != 0;
  DAT_ffff6cc4 = (*(byte *)(param_2 + 2) & 2) != 0;
  DAT_ffff6cc9 = (*(byte *)(param_2 + 2) & 1) != 0;
  DAT_ffff6cc5 = (*(byte *)(param_2 + 3) & 0x40) != 0;
  DAT_ffff6cca = (*(byte *)(param_2 + 4) & 4) != 0;
  DAT_ffff6ccc = (char)(((int)*(char *)(param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_1AA_decode at 0x3c368, called by: FUN_0003d850 */
/* [verified] F-CAN 0x1AA, VSA status */

void rx_1AA_decode(char param_1,ushort *param_2)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  
  if (param_1 == '\0') {
    DAT_ffff6cd2 = 0;
    vsa_status = 0;
    DAT_ffff6cce = false;
  }
  else {
    puVar2 = (undefined *)(uint)*param_2;
    if ((undefined *)0x7fff < puVar2) {
      puVar2 = puVar2 + -0x10000;
    }
    iVar1 = sat_s16((int)puVar2 * 10);
    DAT_ffff6cd2 = (undefined1)(((int)*(char *)(param_2 + 1) & 0xf0U) >> 4);
    vsa_status = *(byte *)(param_2 + 1) & 3;
    puVar2 = (undefined *)(uint)*(ushort *)((int)param_2 + 3);
    if ((undefined *)0x7fff < puVar2) {
      puVar2 = puVar2 + -0x10000;
    }
    DAT_ffff4604 = (short)iVar1;
    iVar1 = sat_s16((int)puVar2 * 10);
    iVar4 = (((int)*(char *)((int)param_2 + 5) & 0xfU) * 0x100 + (uint)*(byte *)(param_2 + 3)) *
            0x95c + -0x3baa8;
    uVar3 = iVar4 / 100 + (iVar4 >> 0x1f);
    DAT_ffff4606 = (short)iVar1;
    uVar3 = sat_u16(uVar3 + ((uVar3 & 0x80000000) != 0));
    DAT_ffff6cce = (*(byte *)((int)param_2 + 7) & 0x40) != 0;
    DAT_ffff6cd4 = (undefined1)(((int)*(char *)((int)param_2 + 7) & 0x30U) >> 4);
    DAT_ffff4608 = (short)uVar3;
  }
  return;
}

/* ---- rx_111_decode at 0x3e764, called by: FUN_0003e61e */
/* [verified] 0x111 motor rpm and HV voltage */

void rx_111_decode(char param_1,char *param_2)

{
  if (param_1 == '\0') {
    DAT_ffff6d41 = false;
    motor_rpm = 0;
    hv_voltage = 0;
    DAT_ffff6d44 = '\x02';
    DAT_ffff6d40 = false;
  }
  else {
    DAT_ffff6d41 = ((int)*param_2 & 0x80U) != 0;
    motor_rpm = (ushort)CONCAT21((short)*param_2,param_2[1]) & 0x7fff;
    hv_voltage = *(ushort *)(param_2 + 2) / 5;
    DAT_ffff6d44 = param_2[4];
    DAT_ffff6d45 = param_2[5];
    DAT_ffff6d40 = (param_2[6] & 0x40U) != 0;
    DAT_ffff6d43 = (undefined1)(((int)param_2[6] & 0x30U) >> 4);
  }
  return;
}

/* ---- rx_13D_decode at 0x3e8e4, called by: FUN_0003e7e4 */
/* [verified] 0x13D from the CVT: range flags and input-torque ceiling */

void rx_13D_decode(char param_1,short *param_2)

{
  if (param_1 == '\0') {
    cvt_echo_total_demand = 0;
    rx_13D_b2b3 = 0;
    DAT_ffff6d49 = 0;
    DAT_ffff6d48 = 0;
    cvt_range_flag = 0;
    DAT_ffff6d4a = 0;
    DAT_ffff6d47 = 0;
    DAT_ffff6d4d = 0;
    DAT_ffff6d4f = 1;
    DAT_ffff6d4e = 0;
    cvt_torque_ceiling = cal_0ab44;
    DAT_ffff6d4b = 0;
    return;
  }
  cvt_echo_total_demand = *param_2;
  rx_13D_b2b3 = param_2[1];
  DAT_ffff6d49 = ((int)*(char *)(param_2 + 2) & 0x80U) != 0;
  DAT_ffff6d48 = (*(byte *)(param_2 + 2) & 0x40) != 0;
  cvt_range_flag = (*(byte *)(param_2 + 2) & 0x20) != 0;
  DAT_ffff6d4a = (*(byte *)(param_2 + 2) & 0x10) != 0;
  DAT_ffff6d47 = (*(byte *)(param_2 + 2) & 8) != 0;
  DAT_ffff6d4d = (*(byte *)(param_2 + 2) & 4) != 0;
  DAT_ffff6d4f = (*(byte *)(param_2 + 2) & 2) != 0;
  DAT_ffff6d4e = (*(byte *)(param_2 + 2) & 1) != 0;
  cvt_torque_ceiling = *(short *)((int)param_2 + 5);
  DAT_ffff6d4b = ((int)*(char *)((int)param_2 + 7) & 0x80U) != 0;
  DAT_ffff6d50 = (*(byte *)((int)param_2 + 7) & 0x40) != 0;
  DAT_ffff6d52 = (char)(((int)*(char *)((int)param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_141_decode at 0x3eb68, called by: FUN_0003ea16 */
/* [verified] 0x141 motor torque max/min/actual */

void rx_141_decode(char param_1,short *param_2)

{
  if (param_1 == '\0') {
    motor_torque_max = 0;
    motor_torque_min = 0;
    motor_torque_actual = 0;
    DAT_ffff6d54 = 0;
    DAT_ffff6d56 = 0;
    DAT_ffff6d55 = 0;
    DAT_ffff6d58 = 0;
    DAT_ffff6d5a = 0;
    DAT_ffff6d5c = 0;
    return;
  }
  motor_torque_max = *param_2;
  motor_torque_min = param_2[1];
  motor_torque_actual = param_2[2];
  DAT_ffff6d54 = (*(byte *)(param_2 + 3) & 0x20) != 0;
  DAT_ffff6d56 = (*(byte *)(param_2 + 3) & 0x10) != 0;
  DAT_ffff6d55 = (*(byte *)(param_2 + 3) & 8) != 0;
  DAT_ffff6d58 = (*(byte *)(param_2 + 3) & 4) != 0;
  DAT_ffff6d5a = (*(byte *)(param_2 + 3) & 2) != 0;
  DAT_ffff6d5c = (*(byte *)(param_2 + 3) & 1) != 0;
  DAT_ffff6d5e = (char)(((int)*(char *)((int)param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_147_decode at 0x3edca, called by: FUN_0003ec30 */
/* [verified] 0x147 from the CVT */

void rx_147_decode(char param_1,byte *param_2)

{
  if (param_1 == '\0') {
    DAT_ffff6d66 = false;
    DAT_ffff6d68 = false;
    DAT_ffff6d60 = false;
    DAT_ffff6d5f = false;
    DAT_ffff6d67 = false;
    DAT_ffff6d63 = false;
    DAT_ffff463a = 0;
    DAT_ffff6d65 = false;
    DAT_ffff6d64 = true;
    DAT_ffff6d6e = 0;
    DAT_ffff4638 = 0x100;
    DAT_ffff6d6c = 0x7f;
  }
  else {
    DAT_ffff4638 = (short)((ulonglong)((longlong)(int)(uint)param_2[1] * 0x2000000) >> 0x20) * 0x100
                   + (ushort)*param_2;
    DAT_ffff6d66 = (param_2[1] & 0x20) != 0;
    DAT_ffff6d68 = (param_2[1] & 0x10) != 0;
    DAT_ffff6d60 = (param_2[1] & 8) != 0;
    DAT_ffff6d5f = (param_2[1] & 4) != 0;
    DAT_ffff6d67 = (param_2[1] & 2) != 0;
    DAT_ffff6d63 = (param_2[1] & 1) != 0;
    DAT_ffff463a = (ushort)param_2[2] * 10;
    DAT_ffff6d6d = param_2[3];
    DAT_ffff6d62 = ((int)(char)param_2[4] & 0x80U) != 0;
    DAT_ffff6d65 = (param_2[4] & 0x40) != 0;
    DAT_ffff6d6b = (undefined1)(((int)(char)param_2[4] & 0x1eU) >> 1);
    DAT_ffff6d64 = (param_2[4] & 1) != 0;
    DAT_ffff6d6e = param_2[5];
    DAT_ffff6d6c = param_2[6] & 0x7f;
    DAT_ffff6d69 = (undefined1)(((int)(char)param_2[7] & 0x30U) >> 4);
  }
  return;
}

/* ---- rx_169_decode at 0x3efe8, called by: FUN_0003eeb8 */
/* [verified] 0x169 battery power and limits */

void rx_169_decode(char param_1,short *param_2)

{
  if (param_1 == '\0') {
    battery_power = 0;
    battery_charge_limit_169 = 0;
    battery_discharge_limit_169 = 0;
    DAT_ffff6d70 = 0;
    DAT_ffff6d72 = 0;
    DAT_ffff6d71 = 0;
    return;
  }
  battery_power = *param_2;
  battery_charge_limit_169 = param_2[1];
  battery_discharge_limit_169 = param_2[2];
  DAT_ffff6d70 = (*(byte *)(param_2 + 3) & 1) != 0;
  DAT_ffff6d72 = (*(byte *)(param_2 + 3) & 2) != 0;
  DAT_ffff6d71 = (*(byte *)(param_2 + 3) & 0x10) != 0;
  DAT_ffff6d74 = (char)(((int)*(char *)((int)param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_179_decode at 0x3f18c, called by: FUN_0003f08c */
/* [verified] 0x179 battery charge/discharge allowances */

void rx_179_decode(char param_1,short *param_2)

{
  if (param_1 == '\0') {
    battery_charge_limit_179 = 0;
    battery_discharge_limit_179 = 0;
    DAT_ffff6d7f = 6;
    DAT_ffff6d79 = 0;
    DAT_ffff6d78 = 0;
    DAT_ffff6d77 = 1;
    DAT_ffff6d7a = 0;
    DAT_ffff6d7c = 0;
    DAT_ffff6d7b = 0;
    DAT_ffff6d76 = 0;
    return;
  }
  battery_charge_limit_179 = *param_2;
  battery_discharge_limit_179 = param_2[1];
  DAT_ffff6d7f = *(undefined1 *)((int)param_2 + 5);
  DAT_ffff6d79 = ((int)*(char *)(param_2 + 3) & 0x80U) != 0;
  DAT_ffff6d78 = (*(byte *)(param_2 + 3) & 0x40) != 0;
  DAT_ffff6d77 = (*(byte *)(param_2 + 3) & 0x10) != 0;
  DAT_ffff6d7a = (*(byte *)(param_2 + 3) & 4) != 0;
  DAT_ffff6d7c = (*(byte *)(param_2 + 3) & 2) != 0;
  DAT_ffff6d7b = (*(byte *)(param_2 + 3) & 1) != 0;
  DAT_ffff6d76 = (*(byte *)((int)param_2 + 7) & 0x40) != 0;
  DAT_ffff6d7e = (char)(((int)*(char *)((int)param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_231_decode at 0x3f286, called by: ican_task */
/* [verified] 0x231 state of charge */

void rx_231_decode(char param_1,byte *param_2)

{
  int iVar1;
  
  if (param_1 == '\0') {
    DAT_ffff6d83 = 1;
    DAT_ffff6d84 = 0;
    DAT_ffff6d80 = 0;
    DAT_ffff6d85 = 0;
    DAT_ffff6d87 = 0;
    DAT_ffff6d86 = 0;
    DAT_ffff6d82 = 0;
    accessory_power = 0;
  }
  else {
    DAT_ffff6d83 = (*param_2 & 1) != 0;
    DAT_ffff6d84 = (*param_2 & 2) != 0;
    DAT_ffff6d80 = (*param_2 & 4) != 0;
    DAT_ffff6d85 = (*param_2 & 8) != 0;
    DAT_ffff6d87 = (*param_2 & 0x10) != 0;
    DAT_ffff6d86 = (*param_2 & 0x20) != 0;
    DAT_ffff6d82 = (*param_2 & 0x40) != 0;
    iVar1 = clamp_0_32767((int)*(undefined2 *)(param_2 + 2));
    accessory_power = *(short *)(param_2 + 4);
    DAT_ffff6d89 = (undefined1)(((int)(char)param_2[6] & 0x30U) >> 4);
    soc = (short)iVar1;
  }
  return;
}

/* ---- rx_261_decode at 0x3f33a, called by: ican_task */
/* [verified] 0x261 torque limits from the battery ECU */

void rx_261_decode(char param_1,short *param_2)

{
  if (param_1 == '\0') {
    torque_max_261 = 0;
    torque_min_261 = 0;
    return;
  }
  torque_max_261 = *param_2;
  torque_min_261 = param_2[1];
  DAT_ffff6d8c = (char)(((int)*(char *)(param_2 + 2) & 0x30U) >> 4);
  return;
}

/* ---- rx_307_decode at 0x3f398, called by: ican_task */
/* [verified] 0x307 SOC copy and a temperature-like byte */

void rx_307_decode(char param_1,char *param_2)

{
  int iVar1;
  
  if (param_1 == '\0') {
    DAT_ffff6d8e = 0;
  }
  else {
    soc_307 = ((short)*param_2 & 0x7fU) * 100;
    DAT_ffff6d8e = ((int)param_2[1] & 0x80U) != 0;
    temperature_307_inf = ((short)param_2[1] & 0x7fU) * 10 + -400;
    iVar1 = clamp_0_32767((int)*(undefined2 *)(param_2 + 2));
    DAT_ffff6d90 = (undefined1)(((int)param_2[4] & 0x30U) >> 4);
    rx_307_b2b3 = (short)iVar1;
  }
  return;
}

/* ---- rx_41B_decode at 0x3f554, called by: FUN_0003f40a */
/* [verified] 0x41B from the CVT */

void rx_41B_decode(char param_1,undefined1 *param_2)

{
  if (param_1 == '\0') {
    DAT_ffff6d94 = 0;
    return;
  }
  DAT_ffff6d95 = *param_2;
  DAT_ffff6d94 = param_2[1];
  DAT_ffff6d93 = (byte)param_2[2] >> 4 & 3;
  return;
}

/* ---- pedal_process at 0x3f5f8, called by: FUN_000459ae */
/* [verified] accelerator pedal sensors to pedal words */

void pedal_process(void)

{
  short sVar1;
  short sVar2;
  int iVar3;
  char cVar5;
  int iVar4;
  byte bVar6;
  byte bVar7;
  int iVar8;
  int iVar9;
  
  FUN_00038d0a();
  DAT_ffff465a = app_a_raw;
  DAT_ffff4660 = app_b_raw;
  FUN_00038d1a();
  sVar1 = pedal_a;
  iVar3 = (int)DAT_ffff465a;
  if ((cal_0ab84 < iVar3) || (iVar3 < cal_0ab86)) {
    DAT_ffff6dce = 1;
    DAT_ffff7b62 = cal_0abaa;
    if (DAT_ffff6dca != 0 || DAT_ffff6dc9 != 0) goto LAB_0003f69c;
    if (DAT_ffff7b5c == 0) {
      if (cal_0ab84 < iVar3) {
        DAT_ffff6dc9 = 1;
      }
      else {
        DAT_ffff6dca = 1;
      }
      DAT_ffff6dc6 = 1;
      DAT_ffff6dd5 = 0;
    }
  }
  else {
    DAT_ffff6dce = 0;
    DAT_ffff7b5c = cal_0abaa;
    if (DAT_ffff6dca == 0 && DAT_ffff6dc9 == 0) {
      if (DAT_ffff7b62 == 0) {
        DAT_ffff6dd5 = 1;
      }
    }
    else {
LAB_0003f69c:
      DAT_ffff7b5c = cal_0abaa;
      DAT_ffff7b62 = cal_0abaa;
    }
  }
  if (iVar3 - DAT_ffff465c < 2) {
    if (1 < -(iVar3 - DAT_ffff465c)) {
      DAT_ffff465c = DAT_ffff465a + 1;
    }
  }
  else {
    DAT_ffff465c = DAT_ffff465a + -1;
  }
  iVar3 = (int)cal_0ab72 - (int)DAT_ffffa85a;
  if (iVar3 == 0) {
    iVar3 = 1;
  }
  iVar3 = clamp_0_32767((((int)DAT_ffff465c - (int)DAT_ffffa85a) * 20000) / iVar3);
  sVar2 = pedal_b;
  pedal_a = (short)iVar3;
  DAT_ffff4674 = 0;
  if (DAT_ffff6dca == 0 && DAT_ffff6dc9 == 0) {
    DAT_ffff4674 = pedal_a - sVar1;
  }
  iVar3 = (int)DAT_ffff4660;
  if ((cal_0ab88 < iVar3) || (iVar3 < cal_0ab8a)) {
    DAT_ffff6dcf = 1;
    DAT_ffff7b64 = cal_0abac;
    if (DAT_ffff6dcc != 0 || DAT_ffff6dcb != 0) goto LAB_0003f778;
    if (DAT_ffff7b5e == 0) {
      if (cal_0ab88 < iVar3) {
        DAT_ffff6dcb = 1;
      }
      else {
        DAT_ffff6dcc = 1;
      }
      DAT_ffff6dc7 = 1;
      DAT_ffff6dd6 = 0;
    }
  }
  else {
    DAT_ffff6dcf = 0;
    DAT_ffff7b5e = cal_0abac;
    if (DAT_ffff6dcc == 0 && DAT_ffff6dcb == 0) {
      if (DAT_ffff7b64 == 0) {
        DAT_ffff6dd6 = 1;
      }
    }
    else {
LAB_0003f778:
      DAT_ffff7b5e = cal_0abac;
      DAT_ffff7b64 = cal_0abac;
    }
  }
  if (iVar3 - DAT_ffff4662 < 2) {
    if (1 < -(iVar3 - DAT_ffff4662)) {
      DAT_ffff4662 = DAT_ffff4660 + 1;
    }
  }
  else {
    DAT_ffff4662 = DAT_ffff4660 + -1;
  }
  iVar3 = (int)cal_0ab76 - (int)DAT_ffffa85c;
  if (iVar3 == 0) {
    iVar3 = 1;
  }
  iVar3 = clamp_0_32767((((int)DAT_ffff4662 - (int)DAT_ffffa85c) * 20000) / iVar3);
  pedal_b = (short)iVar3;
  DAT_ffff4676 = 0;
  if (DAT_ffff6dcc == 0 && DAT_ffff6dcb == 0) {
    DAT_ffff4676 = pedal_b - sVar2;
  }
  cVar5 = any_flag_in_list(&DAT_000203d8);
  if (cVar5 == '\0') {
    iVar3 = lookup_1d(&map1d_0abb0,(int)DAT_ffff465a);
    DAT_ffff466e = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0abbc,(int)DAT_ffff465a);
    DAT_ffff4670 = (short)iVar3;
    if ((DAT_ffff4660 <= DAT_ffff466e) && (DAT_ffff4670 <= DAT_ffff4660)) {
      DAT_ffff7b60 = cal_0abae;
      if (DAT_ffff7b66 == 0) {
        DAT_ffff6dd7 = 1;
      }
      goto LAB_0003f8fa;
    }
    DAT_ffff7b66 = cal_0abae;
    if (DAT_ffff7b60 != 0) goto LAB_0003f8fa;
    DAT_ffff6dcd = 1;
    DAT_ffff6dc8 = 1;
    DAT_ffff6dd7 = 0;
    bVar7 = DAT_ffff6dca | DAT_ffff6dc9 | DAT_ffff6dce;
    bVar6 = DAT_ffff6dcc | DAT_ffff6dcb | DAT_ffff6dcf;
    if ((bVar7 & (bVar6 | 1)) == 0 && (bVar6 & 1) == 0) {
      if (bVar7 == 0) {
        if (bVar6 == 0) goto LAB_0003f9e6;
        goto LAB_0003fa06;
      }
      goto LAB_0003fa14;
    }
  }
  else {
    DAT_ffff7b60 = cal_0abae;
    DAT_ffff7b66 = cal_0abae;
LAB_0003f8fa:
    sVar1 = pedal_percent;
    bVar7 = DAT_ffff6dca | DAT_ffff6dc9 | DAT_ffff6dce;
    bVar6 = DAT_ffff6dcc | DAT_ffff6dcb | DAT_ffff6dcf;
    if ((bVar7 & (bVar6 | DAT_ffff6dcd)) == 0 && (bVar6 & DAT_ffff6dcd) == 0) {
      if (bVar7 != 0) {
LAB_0003fa14:
        pedal_percent = pedal_b;
        DAT_ffff466c = pedal_b;
        DAT_ffff4672 = 0;
        goto LAB_0003fa30;
      }
      if (bVar6 != 0) {
LAB_0003fa06:
        pedal_percent = pedal_a;
        DAT_ffff466c = pedal_a;
        DAT_ffff4672 = 0;
        goto LAB_0003fa30;
      }
      if (DAT_ffff6dcd != 0) {
LAB_0003f9e6:
        pedal_percent = pedal_b;
        if (pedal_a < pedal_b) {
          pedal_percent = pedal_a;
        }
        DAT_ffff4672 = 0;
        DAT_ffff466c = pedal_percent;
        goto LAB_0003fa30;
      }
      iVar3 = abs_s16((int)DAT_ffff4676);
      if (DAT_ffff6dbb == '\0') {
        if (((((int)cal_0ab74 <= (int)pedal_b) || (cal_0ab7c <= (short)iVar3)) ||
            ((int)DAT_ffff4674 - (int)DAT_ffff4676 <= (int)cal_0ab7e)) ||
           (((int)DAT_ffff4674 <= (int)cal_0ab7a || ((int)pedal_a - (int)pedal_b <= (int)cal_0ab78))
           )) {
          if (DAT_ffff6dba != '\0') {
            if (pedal_percent < pedal_a) goto LAB_0003f9a6;
            DAT_ffff6dba = '\0';
            DAT_ffff6dbb = '\x01';
          }
          goto LAB_0003f99e;
        }
LAB_0003f9a6:
        DAT_ffff6dba = '\x01';
        iVar3 = clamp((int)pedal_percent + (int)DAT_ffff4676 + (int)cal_0ab80,0,(int)pedal_a);
        pedal_percent = (short)iVar3;
        iVar3 = clamp((int)DAT_ffff466c + (int)DAT_ffff4676 + (int)cal_0ab80,0,(int)pedal_a);
        DAT_ffff466c = (short)iVar3;
      }
      else {
LAB_0003f99e:
        pedal_percent = pedal_a;
        DAT_ffff466c = pedal_a;
      }
      DAT_ffff4672 = pedal_percent - sVar1;
      goto LAB_0003fa30;
    }
  }
  pedal_percent = cal_0ab82;
  DAT_ffff466c = cal_0ab82;
  DAT_ffff4672 = 0;
LAB_0003fa30:
  iVar3 = (int)DAT_ffff466c;
  iVar9 = (int)cal_0ab70;
  DAT_ffff4658 = cal_0ab70;
  iVar8 = 20000 - cal_0ab70;
  if (iVar8 == 0) {
    iVar8 = 1;
  }
  iVar4 = clamp_0_32767((((int)pedal_percent - (int)cal_0ab70) * 20000) / iVar8);
  pedal_torque_path = (short)iVar4;
  iVar3 = clamp_0_32767(((iVar3 - iVar9) * 20000) / iVar8);
  DAT_ffff466a = (short)iVar3;
  FUN_0003f5b4();
  if ((DAT_ffff7aa7 == '\x01') && (pedal_torque_path <= DAT_ffff5b06)) {
    pedal_torque_path = DAT_ffff5b06;
    DAT_ffff466a = DAT_ffff5b06;
  }
  return;
}

/* ---- ican_task at 0x4cf02, called by: nothing found */
/* [verified] I-CAN receive/transmit task */

void ican_task(void)

{
  bool bVar1;
  byte bVar2;
  char cVar4;
  int iVar3;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  byte local_b4 [4];
  byte local_b0 [14];
  byte abStack_a2 [2];
  byte local_a0 [8];
  byte local_98 [30];
  byte abStack_7a [2];
  byte local_78 [8];
  undefined1 auStack_70 [4];
  char cStack_6c;
  undefined1 auStack_68 [4];
  char cStack_64;
  undefined1 auStack_60 [6];
  char cStack_5a;
  int iStack_58;
  uint uStack_54;
  byte bStack_3c;
  byte bStack_38;
  byte bStack_34;
  byte bStack_30;
  
  FUN_00044886();
  FUN_00044972();
  FUN_000459ae();
  FUN_000463a6();
  FUN_00048662();
  FUN_00048b7a();
  FUN_00050282();
  FUN_000431ec();
  thunk_FUN_0003d850();
  FUN_00048a24();
  FUN_00048a02();
  bVar1 = false;
  if (DAT_ffff702f == '\0') {
    if (DAT_ffff78ae != '\0') {
      FUN_0003f58e();
      goto LAB_0004cf92;
    }
    DAT_ffff7e54 = cal_0ab58;
    DAT_ffff7b58 = cal_0ab5a;
    DAT_ffff7b5a = cal_0ab5a;
    DAT_ffff6db1 = '\x01';
  }
  else {
LAB_0004cf92:
    bVar1 = true;
  }
  if (bVar1) {
    if ((DAT_ffff7ad5 == '\0') && (cal_0ab5c < DAT_ffff4980)) {
      if (DAT_ffff7e54 != 0) {
        DAT_ffff7b58 = cal_0ab5a;
        DAT_ffff7b5a = cal_0ab5a;
        DAT_ffff6db1 = '\x01';
      }
    }
    else {
      DAT_ffff7e54 = cal_0ab58;
      DAT_ffff7b58 = cal_0ab5a;
      DAT_ffff7b5a = cal_0ab5a;
      DAT_ffff6db1 = '\x01';
    }
  }
  if (((DAT_ffff48c4 & 0xf000) == 0) || (DAT_ffff6f63 = 0, DAT_ffff6dae != '\0')) {
    DAT_ffff6f63 = 1;
  }
  if ((DAT_ffff48c4 & 0xf000) == 0x2000) {
    FUN_0003e7e4();
    FUN_0003ec30();
    FUN_0003f40a();
    if (DAT_ffff6db1 != '\0') {
      uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
      DAT_ffff7e56 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
    }
    if (cvt_can_fault_latch == 0) {
      if (DAT_ffff7e56 == 0) {
        DAT_ffff6db7 = 1;
      }
    }
    else {
      DAT_ffff6db4 = 1;
      DAT_ffff6db7 = 0;
      uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
      DAT_ffff7e56 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
    }
  }
  DAT_ffff6f64 = DAT_ffff6dae;
  FUN_0003e61e();
  FUN_0003ea16();
  FUN_0003eeb8();
  FUN_0003f08c();
  if (DAT_ffff6f64 == '\0' && mcm_can_fault_latch == 0) {
    if (DAT_ffff7e54 != 0) {
      DAT_ffff7b4a = cal_09dec;
      DAT_ffff6d88 = cal_09deb;
    }
    cVar4 = can_mailbox_read(0x231,7,auStack_60);
    if (cVar4 == '\0') {
      cVar4 = can_rx_check(0x231,7,auStack_60);
      if ((cVar4 == '\0') || ((int)DAT_ffff6d89 == ((int)cStack_5a & 0x30U) >> 4)) {
        if (0 < DAT_ffff6d88) {
          DAT_ffff6d88 = DAT_ffff6d88 + -1;
        }
        if (DAT_ffff6d88 != 0) goto LAB_0004d1ee;
        mcm_can_fault_latch = 1;
        DAT_ffff6d81 = 1;
        rx_231_decode(0,auStack_60);
      }
      else {
        DAT_ffff6d88 = cal_09deb;
        DAT_ffff7b4a = cal_09dec;
        DAT_ffff7b48 = cal_0ab50;
        DAT_ffff6d81 = 0;
        rx_231_decode(1,auStack_60);
      }
    }
    else if (DAT_ffff7b4a == 0) {
      mcm_can_fault_latch = 1;
      DAT_ffff6d81 = 1;
      rx_231_decode(0,auStack_60);
    }
    else {
LAB_0004d1ee:
      if (DAT_ffff7b48 == 0) {
        DAT_ffff6d81 = 1;
        rx_231_decode(0,auStack_60);
      }
    }
  }
  else {
    DAT_ffff6d81 = 1;
    rx_231_decode(0,auStack_60);
  }
  if (DAT_ffff6f64 == '\0' && mcm_can_fault_latch == 0) {
    if (DAT_ffff7e54 != 0) {
      DAT_ffff7b4e = cal_09dec;
      DAT_ffff6d8b = cal_09deb;
    }
    cVar4 = can_mailbox_read(0x261,5,auStack_68);
    if (cVar4 == '\0') {
      cVar4 = can_rx_check(0x261,5,auStack_68);
      if ((cVar4 == '\0') || ((int)DAT_ffff6d8c == ((int)cStack_64 & 0x30U) >> 4)) {
        if (0 < DAT_ffff6d8b) {
          DAT_ffff6d8b = DAT_ffff6d8b + -1;
        }
        if (DAT_ffff6d8b != 0) goto LAB_0004d2c8;
        mcm_can_fault_latch = 1;
        DAT_ffff6d8a = 1;
        rx_261_decode(0,auStack_68);
      }
      else {
        DAT_ffff6d8b = cal_09deb;
        DAT_ffff7b4e = cal_09dec;
        DAT_ffff7b4c = cal_0ab52;
        DAT_ffff6d8a = 0;
        rx_261_decode(1,auStack_68);
      }
    }
    else if (DAT_ffff7b4e == 0) {
      mcm_can_fault_latch = 1;
      DAT_ffff6d8a = 1;
      rx_261_decode(0,auStack_68);
    }
    else {
LAB_0004d2c8:
      if (DAT_ffff7b4c == 0) {
        DAT_ffff6d8a = 1;
        rx_261_decode(0,auStack_68);
      }
    }
  }
  else {
    DAT_ffff6d8a = 1;
    rx_261_decode(0,auStack_68);
  }
  if (DAT_ffff6f64 != '\0' || mcm_can_fault_latch != 0) {
    DAT_ffff6d8d = 1;
    rx_307_decode(0,auStack_70);
    goto LAB_0004d42e;
  }
  if (DAT_ffff7e54 != 0) {
    DAT_ffff7b52 = cal_09dec;
    DAT_ffff6d8f = cal_09deb;
  }
  cVar4 = can_mailbox_read(0x307,5,auStack_70);
  if (cVar4 == '\0') {
    cVar4 = can_rx_check(0x307,5,auStack_70);
    if ((cVar4 != '\0') && ((int)DAT_ffff6d90 != ((int)cStack_6c & 0x30U) >> 4)) {
      DAT_ffff6d8f = cal_09deb;
      DAT_ffff7b52 = cal_09dec;
      DAT_ffff7b50 = cal_0ab54;
      DAT_ffff6d8d = 0;
      rx_307_decode(1,auStack_70);
      goto LAB_0004d42e;
    }
    if (0 < DAT_ffff6d8f) {
      DAT_ffff6d8f = DAT_ffff6d8f + -1;
    }
    if (DAT_ffff6d8f == 0) {
      mcm_can_fault_latch = 1;
      DAT_ffff6d8d = 1;
      rx_307_decode(0,auStack_70);
      goto LAB_0004d42e;
    }
  }
  else if (DAT_ffff7b52 == 0) {
    mcm_can_fault_latch = 1;
    DAT_ffff6d8d = 1;
    rx_307_decode(0,auStack_70);
    goto LAB_0004d42e;
  }
  if (DAT_ffff7b50 == 0) {
    DAT_ffff6d8d = 1;
    rx_307_decode(0,auStack_70);
  }
LAB_0004d42e:
  if (DAT_ffff6db1 != '\0') {
    uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
    DAT_ffff7e52 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
  }
  if (mcm_can_fault_latch == 0) {
    if (DAT_ffff7e52 == 0) {
      DAT_ffff6d9d = 1;
    }
  }
  else {
    DAT_ffff6d98 = 1;
    DAT_ffff6d9d = 0;
    uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
    DAT_ffff7e52 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
    DAT_ffff6d9b = 1;
    DAT_ffff6d99 = 1;
  }
  if (DAT_ffff6dae == '\0') {
    if (DAT_ffff6bc7 == '\0') {
      DAT_ffff7b58 = cal_0ab5a;
      if (DAT_ffff7b5a == 0) {
        DAT_ffff6db0 = 1;
      }
    }
    else {
      DAT_ffff7b5a = cal_0ab5a;
      if (DAT_ffff7b58 == 0) {
        DAT_ffff6dae = '\x01';
        DAT_ffff6db0 = 0;
        DAT_ffff6dad = 1;
      }
    }
  }
  else {
    DAT_ffff7b58 = cal_0ab5a;
    DAT_ffff7b5a = cal_0ab5a;
  }
  DAT_ffff6db1 = '\0';
  FUN_00037e02();
  FUN_0008a84a();
  ima_manager();
  task_803e6_inf();
  if ((DAT_ffff48c4 & 0xf000) == 0x2000) {
    FUN_0003adc4();
  }
  FUN_0004194c();
  FUN_0004167e();
  FUN_00041848();
  FUN_000414e6();
  FUN_0004193a();
  if (((DAT_ffff6fd0 != '\0') && (DAT_ffff6fd0 != '\0')) && (DAT_ffff7ba6 == 0)) {
    DAT_ffff7ba6 = cal_0ae66;
    if (DAT_ffff4c66 == 0) {
      DAT_ffff4810 = 0;
      DAT_ffff4812 = 0;
    }
    else {
      iStack_58 = (int)DAT_ffff4810;
      if (iStack_58 == 0) {
        iStack_58 = (int)cal_0ae58;
      }
      DAT_ffff480c = DAT_ffff4c66 - DAT_ffff4802;
      uVar7 = (int)DAT_ffff480c * (uint)(ushort)cal_0ae68;
      if ((int)uVar7 < 0) {
        uVar7 = uVar7 + 0xff;
      }
      iVar3 = sat_s16((int)(char)(uVar7 >> 0x18) << 0x10 | uVar7 >> 8 & 0xffff);
      DAT_ffff480e = (short)iVar3;
      uVar7 = (int)DAT_ffff480c * (uint)(ushort)cal_0ae6a;
      if ((int)uVar7 < 0) {
        uVar7 = uVar7 + 0xff;
      }
      iVar3 = clamp_0_32767(((int)(char)(uVar7 >> 0x18) << 0x10 | uVar7 >> 8 & 0xffff) + iStack_58);
      DAT_ffff4810 = (short)iVar3;
      iVar3 = (int)DAT_ffff4810;
      if (cal_0ae5a < iVar3) {
        DAT_ffff4810 = cal_0ae5a;
        DAT_ffff4812 = cal_0ae5a;
      }
      else if (iVar3 < cal_0ae5c) {
        DAT_ffff4810 = cal_0ae5c;
        DAT_ffff4812 = cal_0ae5c;
      }
      else {
        iVar3 = clamp_0_32767(DAT_ffff480e + iVar3);
        DAT_ffff4812 = (short)iVar3;
        if (DAT_ffff4812 < cal_0ae5a) {
          if (DAT_ffff4812 <= cal_0ae5c) {
            DAT_ffff4812 = cal_0ae5c;
          }
        }
        else {
          DAT_ffff4812 = cal_0ae5a;
        }
      }
    }
    iVar3 = lookup_1d(&map1d_0ae6c,(int)DAT_ffff4980);
    DAT_ffff4814 = (short)iVar3;
    iVar3 = (int)DAT_ffff4814 * (int)DAT_ffff4812;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x7f;
    }
    iVar3 = clamp((int)((ulonglong)((longlong)iVar3 * 0x2000000) >> 0x20),0,20000);
    DAT_ffff4816 = (undefined2)iVar3;
  }
  if (DAT_ffff6fe2 != '\0') {
    if (DAT_ffff719f == '\0') {
      DAT_ffff6c32 = '\0';
      DAT_ffff456e = 0;
      DAT_ffff6c34 = 0;
    }
    else {
      if (DAT_ffff6c2f != '\0') {
        DAT_ffff6c2f = '\0';
        iVar3 = min_s((int)DAT_ffff4c84,20000);
        DAT_ffff4572 = (short)iVar3;
      }
      if (DAT_ffff6c2d != '\0') {
        DAT_ffff6c2d = '\0';
        if (DAT_ffff4572 < cal_0a5e6) {
          if ((int)DAT_ffff6c32 < (int)cal_0a5fc) {
            if (DAT_ffff6c32 < 0x7f) {
              DAT_ffff6c32 = DAT_ffff6c32 + '\x01';
            }
          }
          else {
            DAT_ffff4572 = cal_0a5e6;
            DAT_ffff6c32 = '\0';
          }
        }
        else {
          DAT_ffff6c32 = '\0';
        }
      }
      DAT_ffff456e = DAT_ffff4572;
      if (DAT_ffff4572 == 0) {
        DAT_ffff6c34 = 0;
      }
      else {
        DAT_ffff6c34 = 1;
      }
    }
  }
  DAT_ffff700c = DAT_ffff6c34 | DAT_ffff6c06;
  FUN_000440a6();
  uStack_54 = mul_div_u32(DAT_ffff29ac,10,0x10000);
  DAT_ffff47e4 = (undefined2)uStack_54;
  FUN_0003aff0();
  FUN_00039cae();
  FUN_0003c8a8();
  DAT_ffff6e61 = 1;
  if (((((int)DAT_ffff2f50 & 0x80U) != 0x80) && (((int)DAT_ffff2f51 & 0x80U) != 0x80)) &&
     (((int)DAT_ffff2f52 & 0x80U) != 0x80)) {
    DAT_ffff6e61 = 0;
  }
  DAT_ffff6e62 = 1;
  if (((((int)DAT_ffff2eba & 0x80U) != 0x80) && (((int)DAT_ffff2ebb & 0x80U) != 0x80)) &&
     ((((int)DAT_ffff2ebc & 0x80U) != 0x80 &&
      (((((int)DAT_ffff2ebd & 0x80U) != 0x80 && (((int)DAT_ffff2f5c & 0x80U) != 0x80)) &&
       (((int)DAT_ffff2f5b & 0x80U) != 0x80)))))) {
    DAT_ffff6e62 = 0;
  }
  pbVar5 = local_78;
  iVar3 = 4;
  do {
    iVar3 = iVar3 + -1;
    *pbVar5 = 0;
    pbVar5[1] = 0;
    pbVar5 = pbVar5 + 2;
  } while (iVar3 != 0);
  local_78[0] = ima_mode;
  DAT_ffff6d9e = DAT_ffff6d9e + 1 & 3;
  split_u16(torque_request_115,local_78 + 2);
  pack_bits8(0,DAT_ffff7740,DAT_ffff6b5a,DAT_ffff781d,DAT_ffff7947,DAT_ffff6bb5,DAT_ffff7959,
             DAT_ffff793a);
  can_checksum(0x115,8,local_78);
  FUN_00039544(0x115,8,local_78);
  iVar3 = 4;
  pbVar5 = local_98 + 0x18;
  do {
    iVar3 = iVar3 + -1;
    *pbVar5 = 0;
    pbVar5[1] = 0;
    pbVar5 = pbVar5 + 2;
  } while (iVar3 != 0);
  bVar2 = (byte)(DAT_ffff6da3 + 1);
  if ((int)(DAT_ffff6da3 + 1) < 0) {
    DAT_ffff6da3 = ~(~bVar2 + 1 & 3) + 1;
  }
  else {
    DAT_ffff6da3 = bVar2 & 3;
  }
  split_u16(engine_rpm,local_98 + 0x19);
  pack_bits8(DAT_ffff7123,DAT_ffff76b8,DAT_ffff74ca,DAT_ffff74c9,0,0,DAT_ffff6c99,fuel_cut_reported)
  ;
  pack_bits8(DAT_ffff775e,DAT_ffff6e8c,DAT_ffffb048,DAT_ffff6e0e,DAT_ffff70d4,DAT_ffff71be,
             DAT_ffff6e9c,0);
  split_u16(DAT_ffff5a9a,abStack_7a);
  can_checksum(0x17d,8,local_98 + 0x18);
  FUN_00039544(0x17d,8,local_98 + 0x18);
  if (DAT_ffff6da7 < '\t') {
    DAT_ffff6da7 = DAT_ffff6da7 + '\x01';
  }
  else {
    DAT_ffff6da7 = '\0';
    iVar3 = 0;
    do {
      iVar6 = iVar3 + 2;
      local_98[iVar3 + 0x10] = 0;
      local_98[iVar3 + 0x11] = 0;
      iVar3 = iVar6;
    } while (iVar6 < 8);
    DAT_ffff6da8 = DAT_ffff6da8 + 1 & 3;
    iVar3 = (int)DAT_ffff44c8;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xf;
    }
    sat_u8(iVar3 >> 4);
    can_checksum(0x318,7,local_98 + 0x10);
    FUN_00039544(0x318,7,local_98 + 0x10);
  }
  if ((DAT_ffff48c4 & 0xf000) == 0x2000) {
    iVar3 = 0;
    do {
      iVar6 = iVar3 + 2;
      local_98[iVar3 + 8] = 0;
      local_98[iVar3 + 9] = 0;
      iVar3 = iVar6;
    } while (iVar6 < 8);
    bVar2 = (byte)((char)DAT_ffff6d9f + 1);
    if ((char)DAT_ffff6d9f + 1 < 0) {
      DAT_ffff6d9f = ~(~bVar2 + 1 & 3) + 1;
    }
    else {
      DAT_ffff6d9f = bVar2 & 3;
    }
    split_u16(DAT_ffff58ac,local_98 + 9);
    split_u16(total_torque_demand_raw,local_98 + 0xb);
    iVar3 = (int)app_b_raw;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 3;
    }
    sat_u8(iVar3 >> 2);
    can_checksum(0x12f,8,local_98 + 8);
    FUN_00039544(0x12f,8,local_98 + 8);
    iVar3 = 0;
    do {
      iVar6 = iVar3 + 2;
      local_98[iVar3] = 0;
      local_98[iVar3 + 1] = 0;
      iVar3 = iVar6;
    } while (iVar6 < 8);
    bVar2 = (byte)((char)DAT_ffff6da0 + 1);
    if ((char)DAT_ffff6da0 + 1 < 0) {
      DAT_ffff6da0 = ~(~bVar2 + 1 & 3) + 1;
    }
    else {
      DAT_ffff6da0 = bVar2 & 3;
    }
    pack_bits8(0,0,0,0,0,0,DAT_ffff7940,0);
    split_u16(DAT_ffff5168,local_98 + 4);
    split_u16(DAT_ffff4f7a,local_98 + 6);
    can_checksum(0x14b,8,local_98);
    FUN_00039544(0x14b,8,local_98);
    iVar3 = 0;
    do {
      iVar6 = iVar3 + 2;
      local_a0[iVar3] = 0;
      local_a0[iVar3 + 1] = 0;
      iVar3 = iVar6;
    } while (iVar6 < 6);
    local_a0[6] = 0;
    bVar2 = (byte)(DAT_ffff6da1 + 1);
    if ((int)(DAT_ffff6da1 + 1) < 0) {
      DAT_ffff6da1 = ~(~bVar2 + 1 & 3) + 1;
    }
    else {
      DAT_ffff6da1 = bVar2 & 3;
    }
    split_u16(fuel_telemetry_14D,local_a0 + 1);
    split_u16(DAT_ffff4f86,local_a0 + 3);
    split_u16(DAT_ffff47de,local_a0 + 5);
    if (DAT_ffff71ef != '\0') {
      local_a0[6] = 0x80;
    }
    if (DAT_ffff71a8 != '\0') {
      local_a0[6] = local_a0[6] | 0x40;
    }
    bStack_3c = (DAT_ffff6da1 & 3) << 4 | local_a0[6];
    can_checksum(0x14d,7,local_a0);
    FUN_00039544(0x14d,7,local_a0);
    pbVar5 = local_b0 + 8;
    iVar3 = 4;
    do {
      iVar3 = iVar3 + -1;
      *pbVar5 = 0;
      pbVar5[1] = 0;
      pbVar5 = pbVar5 + 2;
    } while (iVar3 != 0);
    DAT_ffff6da2 = DAT_ffff6da2 + 1 & 3;
    pack_bits8(DAT_ffff7888,fuel_cut_state_changed,DAT_ffff7127,DAT_ffff78e9,DAT_ffff7893,
               DAT_ffff7905,DAT_ffff7184,DAT_ffff728b);
    split_u16(DAT_ffff4a8a,local_b0 + 10);
    split_u16(DAT_ffff4da4,local_b0 + 0xc);
    split_u16(DAT_ffff5912,abStack_a2);
    bStack_38 = 0;
    if (DAT_ffff6be8 != '\0') {
      bStack_38 = 0x80;
    }
    if (DAT_ffff7946 != '\0') {
      bStack_38 = bStack_38 | 0x40;
    }
    bStack_38 = bStack_38 | (DAT_ffff6da2 & 3) << 4;
    can_checksum(0x173,8,local_b0 + 8);
    FUN_00039544(0x173,8,local_b0 + 8);
    if (DAT_ffff6da9 < '\t') {
      DAT_ffff6da9 = DAT_ffff6da9 + '\x01';
    }
    else {
      DAT_ffff6da9 = '\0';
      iVar3 = 0;
      do {
        iVar6 = iVar3 + 2;
        local_b0[iVar3] = 0;
        local_b0[iVar3 + 1] = 0;
        iVar3 = iVar6;
      } while (iVar6 < 8);
      bVar2 = (byte)(DAT_ffff6daa + 1);
      if ((int)(DAT_ffff6daa + 1) < 0) {
        DAT_ffff6daa = ~(~bVar2 + 1 & 3) + 1;
      }
      else {
        DAT_ffff6daa = bVar2 & 3;
      }
      split_u16(DAT_ffff44b4,local_b0 + 1);
      split_u16(DAT_ffff44ba,local_b0 + 3);
      split_u16(DAT_ffff47da,local_b0 + 5);
      if (DAT_ffff6dc7 != '\0') {
        local_b0[7] = 0x80;
      }
      if (DAT_ffff6dc8 != '\0') {
        local_b0[7] = local_b0[7] | 0x40;
      }
      bStack_34 = (DAT_ffff6daa & 3) << 4 | local_b0[7];
      can_checksum(899,8,local_b0);
      FUN_00039544(899,8,local_b0);
    }
  }
  if (DAT_ffff6da4 < '\x03') {
    DAT_ffff6da4 = DAT_ffff6da4 + '\x01';
  }
  else {
    DAT_ffff6da4 = '\0';
    iVar3 = 0;
    do {
      iVar6 = iVar3 + 1;
      local_b4[iVar3] = 0;
      iVar3 = iVar6;
    } while (iVar6 < 3);
    bVar2 = (byte)(DAT_ffff6da5 + 1);
    if ((int)(DAT_ffff6da5 + 1) < 0) {
      DAT_ffff6da5 = ~(~bVar2 + 1 & 3) + 1;
    }
    else {
      DAT_ffff6da5 = bVar2 & 3;
    }
    uVar7 = sat_u8((int)((int)DAT_ffff57b4 + (uint)(DAT_ffff57b4 < 0)) >> 1);
    DAT_ffff6da6 = (undefined1)uVar7;
    pack_bits8(0,DAT_ffff786b,DAT_ffff6cd8,DAT_ffff7969,DAT_ffff7896,0,0,0);
    bStack_30 = (DAT_ffff6da5 & 3) << 4 | local_b4[2];
    can_checksum(0x24f,3,local_b4);
    FUN_00039544(0x24f,3,local_b4);
  }
  FUN_00099578();
  if (DAT_ffff6fb7 == '\0') {
    FUN_00042352();
  }
  return;
}

/* ---- crank_start_flags_inf at 0x53da6, called by: crank_start_flags_inf */
/* [inferred] writes FFFF70D1 / FFFF70D4 */

int crank_start_flags_inf(void)

{
  int iVar1;
  short extraout_r0;
  short sVar2;
  
  if (DAT_ffff6e9c == '\0') {
    if (((DAT_ffff7217 != '\0') && ((ushort)cal_0d33e <= DAT_ffff4844)) && (DAT_ffff78d5 != '\0')) {
      DAT_ffff70d2 = 1;
      DAT_ffff70d4 = 1;
      return 1;
    }
    iVar1 = lookup_1d(&map1d_0d340,(int)coolant_temp_inf);
    DAT_ffff4b48 = (short)iVar1;
    iVar1 = clamp_0_32767((int)(short)iVar1 - (int)cal_0d330);
    extraout_r0 = (short)iVar1;
    DAT_ffff4b4a = extraout_r0;
    if (DAT_ffff70d5 == '\0') {
      sVar2 = DAT_ffff4b48;
    }
    else {
      sVar2 = extraout_r0;
    }
    DAT_ffff70d5 = sVar2 < engine_rpm;
    if (((int)DAT_ffffadb8 == 0 && DAT_ffff70d4 == '\0') ||
       ((((DAT_ffff70d4 != '\0' && (DAT_ffff4b26 == 0)) ||
         (((int)DAT_ffffadb8 & (uint)(DAT_ffff70d4 == '\0')) != 0)) &&
        ((byte)(DAT_ffff70d5 & DAT_ffff70c4 & DAT_ffff7217 == '\0') != 0)))) {
      DAT_ffff70d4 = 0;
      DAT_ffff70d3 = 1;
      DAT_ffff70d1 = 0;
      return 0;
    }
  }
  else {
    DAT_ffff70d2 = DAT_ffff70cd;
  }
  DAT_ffff70d4 = 1;
  if (DAT_ffff70d2 == 0) {
    DAT_ffff70d1 = 1;
    return 1;
  }
  return (int)DAT_ffff70d2;
}

/* ---- catalyst_temp_model_inf at 0x5490a, called by: task_803e6_inf */
/* [inferred] writes FFFF4B52, 0.1 C */

int catalyst_temp_model_inf(void)

{
  bool bVar1;
  int iVar2;
  ushort new;
  uint uVar3;
  short sVar5;
  int y1;
  int iVar4;
  undefined2 *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short *psVar11;
  undefined2 uStack_36;
  
  DAT_ffff70ca = pedal_pressed;
  FUN_00053d02();
  if (DAT_ffff70d4 != 0) {
    DAT_ffff7de6 = 0;
    DAT_ffff7fe4 = 0;
  }
  if (DAT_ffff70d1 != 0) {
    DAT_ffff7de8 = 0;
    DAT_ffff7fe6 = 0;
  }
  iVar2 = clamp_0_32767((int)DAT_ffff47ce);
  DAT_ffff4bc8 = (undefined2)iVar2;
  DAT_ffff70cc = 0;
  DAT_ffff4b38 = 0;
  iVar2 = clamp_0_32767((int)DAT_ffff4584);
  new = (ushort)iVar2;
  DAT_ffff4b3a = new;
  if (DAT_ffff6fd1 != '\0') {
    if (DAT_ffff6c44 == '\0') {
      DAT_ffff4b2a = 0;
      if ((&DAT_ffff32e8)[cal_0d2b4 + -1] != 0) {
        DAT_ffff4b2a = new - (&DAT_ffff32e8)[cal_0d2b4 + -1];
      }
      puVar6 = &DAT_ffff32f2;
      iVar2 = 3;
      do {
        iVar2 = iVar2 + -1;
        puVar6[2] = puVar6[1];
        puVar6[1] = *puVar6;
        puVar6 = puVar6 + -2;
      } while (iVar2 != 0);
      DAT_ffff32ea = DAT_ffff32e8;
      DAT_ffff32e8 = new;
    }
    else {
      DAT_ffff4b2a = 0;
      iVar2 = 4;
      puVar6 = &DAT_ffff32f4;
      do {
        iVar2 = iVar2 + -1;
        puVar6[1] = 0;
        *puVar6 = 0;
        puVar6 = puVar6 + -2;
      } while (iVar2 != 0);
    }
  }
  if (DAT_ffff70c8 == '\0') {
    DAT_ffff70c8 = '\x01';
    DAT_ffff4b34 = new;
  }
  else {
    uVar3 = lowpass_u16(DAT_ffff4b34,(ushort *)&DAT_ffff4b36,new,cal_0d2b6);
    DAT_ffff4b34 = (ushort)uVar3;
  }
  DAT_ffff4b28 = 0;
  if ((cal_0d2b5 < 1) || (10 < cal_0d2b5)) {
    iVar2 = 0;
  }
  else {
    iVar2 = cal_0d2b5 + -1;
  }
  DAT_ffff4b32 = 0;
  if ((&DAT_ffff32f8)[iVar2] != 0) {
    DAT_ffff4b32 = vehicle_speed - (&DAT_ffff32f8)[iVar2];
  }
  puVar6 = &DAT_ffff3306;
  iVar2 = 4;
  do {
    iVar2 = iVar2 + -1;
    puVar6[2] = puVar6[1];
    puVar6[1] = *puVar6;
    puVar6 = puVar6 + -2;
  } while (iVar2 != 0);
  DAT_ffff32fa = DAT_ffff32f8;
  DAT_ffff32f8 = vehicle_speed;
  if ((DAT_ffff6fed == '\0') || (DAT_ffff70cb = 0, DAT_ffff6b37 != '\0' || DAT_ffff6b36 != '\0')) {
    DAT_ffff70cb = 1;
  }
  DAT_ffff70ce = 0;
  DAT_ffff70cf = 0;
  if (DAT_ffff70df == '\0') {
    if ((cal_0d3f0 == 0 || DAT_ffff6ffc != '\0') || DAT_ffffb0a2 == '\0') {
      if (cal_0d428 < coolant_temp_inf) {
        catalyst_temp_inf = cal_0d414;
      }
      else {
        catalyst_temp_inf = cal_0d416;
      }
      DAT_ffff70df = '\x01';
    }
    else {
      if (DAT_ffff7000 == '\0') goto LAB_00054e7c;
      iVar2 = lookup_1d(&map1d_0d43c,(int)DAT_ffffa8a6);
      DAT_ffff4b4c = (short)iVar2;
      iVar2 = clamp_0_32767((int)DAT_ffff4b4c + (int)DAT_ffff4906);
      DAT_ffff4b4e = (short)iVar2;
      iVar2 = lookup_1d(&map1d_0d448,(int)DAT_ffff4b4e);
      DAT_ffff4b54 = (short)iVar2;
      sVar5 = coolant_temp_inf;
      if (coolant_temp_inf <= DAT_ffff4b54) {
        sVar5 = DAT_ffff4b54;
      }
      catalyst_temp_inf = DAT_ffff45dc;
      if (DAT_ffff45dc <= sVar5) {
        catalyst_temp_inf = sVar5;
      }
      DAT_ffff70df = '\x01';
    }
LAB_00054e76:
    DAT_ffff7fb8 = 0;
  }
  else {
    if ((DAT_ffff70d1 & DAT_ffff70d4) == 0) {
      if (DAT_ffff7bd6 == 0) {
        DAT_ffff7bd6 = cal_0d402;
        iVar2 = lookup_2d(&map2d_0d5f8,(int)engine_rpm,(int)DAT_ffff4abc);
        DAT_ffff4b6e = (short)iVar2;
        if (DAT_ffff70cd == '\0') {
          if (cylinder_idle_state == 4) {
            DAT_ffff4b70 = cal_0d59e;
            DAT_ffff4b6c = cal_0d598;
          }
          else if (DAT_ffff71ee == '\0') {
            iVar2 = lookup_1d(&map1d_0d5e0,(int)engine_rpm);
            iVar8 = lookup_1d(&map1d_0d5ec,(int)engine_rpm);
            iVar2 = interpolate((int)cal_0d4ae,iVar8,(int)cal_0d4ac,iVar2,(int)manifold_pressure_inf
                               );
            DAT_ffff4b70 = (ushort)iVar2;
            uVar3 = (uint)(ushort)cal_0d5b4 * (int)DAT_ffff510c;
            if ((int)uVar3 < 0) {
              uVar3 = uVar3 + 0x7fff;
            }
            iVar2 = min_s((int)DAT_ffff510e -
                          ((uint)((uVar3 & 0x80000000) != 0) * -0x10000 |
                          (uVar3 & 0x7fffffff) >> 0xf),0);
            sVar5 = 0;
            if ((int)DAT_ffff5210 < iVar2 + DAT_ffff5150) {
              iVar2 = clamp_0_32767((iVar2 + DAT_ffff5150) - (int)DAT_ffff5210);
              sVar5 = (short)iVar2;
            }
            DAT_ffff4b64 = sVar5;
            iVar2 = lookup_1d(&map1d_0d5bc,(int)engine_rpm);
            DAT_ffff4b66 = (short)iVar2;
            iVar2 = lookup_1d(&map1d_0d5c8,(int)baro_pressure_inf);
            DAT_ffff4b68 = (short)iVar2;
            iVar2 = lookup_1d(&map1d_0d5d4,(uint)DAT_ffff504a);
            DAT_ffff4b6a = (short)iVar2;
            uVar3 = (int)cal_0d4b2 * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4f86);
            if ((int)uVar3 < 0) {
              uVar3 = uVar3 + 0x7fff;
            }
            iVar2 = sat_s16(((((int)DAT_ffff4b64 * (int)DAT_ffff4b66) / (int)cal_0d4b0 +
                             (int)DAT_ffff4b6e + (int)DAT_ffff4b68) -
                            ((uint)((uVar3 & 0x80000000) != 0) * -0x10000 |
                            (uVar3 & 0x7fffffff) >> 0xf)) - (int)DAT_ffff4b6a);
            DAT_ffff4b6c = (short)iVar2;
          }
          else {
            DAT_ffff4b70 = cal_0d5a0;
            DAT_ffff4b6c = cal_0d59a;
          }
        }
        else {
          DAT_ffff4b70 = cal_0d5aa;
          DAT_ffff4b6c = cal_0d59c;
        }
        uVar3 = (int)cal_0d4b2 * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4f86);
        if ((int)uVar3 < 0) {
          uVar3 = uVar3 + 0x7fff;
        }
        iVar2 = sat_s16((((int)DAT_ffff4b64 * (int)DAT_ffff4b66) / (int)cal_0d4b0 +
                        (int)DAT_ffff4b6e + (int)DAT_ffff4b68) -
                        ((uint)((uVar3 & 0x80000000) != 0) * -0x10000 | (uVar3 & 0x7fffffff) >> 0xf)
                       );
        DAT_ffff4b56 = (undefined2)iVar2;
        iVar2 = lowpass_s16(catalyst_temp_inf,(uint *)&DAT_ffff330c,DAT_ffff4b6c,DAT_ffff4b70);
        DAT_ffffb0a2 = '\x01';
        catalyst_temp_inf = (short)iVar2;
        DAT_ffffa8a6 = catalyst_temp_inf;
      }
      goto LAB_00054e76;
    }
    if (!((cal_0d3f0 != 0 && DAT_ffff6ffc == '\0') && DAT_ffffb0a2 != '\0')) {
      if (cal_0d428 < coolant_temp_inf) {
        catalyst_temp_inf = cal_0d414;
      }
      else {
        catalyst_temp_inf = cal_0d416;
      }
      DAT_ffff70df = '\x01';
      goto LAB_00054e76;
    }
    uVar3 = (int)DAT_ffff7fb8 / 100 + ((int)DAT_ffff7fb8 >> 0x1f);
    iVar2 = clamp_0_32767(uVar3 + ((uVar3 & 0x80000000) != 0) + (int)DAT_ffff4b4e);
    DAT_ffff4b50 = (short)iVar2;
    iVar2 = lookup_1d(&map1d_0d448,(int)DAT_ffff4b50);
    DAT_ffff4b54 = (short)iVar2;
    catalyst_temp_inf = DAT_ffff4b54;
    if (DAT_ffff4b54 < coolant_temp_inf) {
      catalyst_temp_inf = coolant_temp_inf;
    }
    if (catalyst_temp_inf < DAT_ffff45dc) {
      catalyst_temp_inf = DAT_ffff45dc;
    }
  }
LAB_00054e7c:
  if (DAT_ffff70e0 == '\0') {
    if ((DAT_ffffb0a3 & cal_0d3f0 & DAT_ffff6ffc == '\0') != 0) {
      if (DAT_ffff7000 != '\0') {
        iVar2 = lookup_1d(&map1d_0d494,(int)DAT_ffffa8a8);
        DAT_ffff4b58 = (short)iVar2;
        iVar2 = clamp_0_32767((int)DAT_ffff4b58 + (int)DAT_ffff4906);
        DAT_ffff4b5a = (short)iVar2;
        iVar2 = lookup_1d(&map1d_0d4a0,(int)DAT_ffff4b5a);
        DAT_ffff4b60 = (short)iVar2;
        iVar2 = max_s((int)coolant_temp_inf,(int)DAT_ffff45dc);
        iVar2 = max_s((int)DAT_ffff4b60,iVar2);
        DAT_ffff4b5e = (short)iVar2;
        DAT_ffff70e0 = '\x01';
        DAT_ffff7fba = 0;
      }
      goto LAB_000551c2;
    }
  }
  else {
    if ((DAT_ffff70d1 & DAT_ffff70d4) == 0) {
      if (DAT_ffff7bd8 == 0) {
        DAT_ffff7bd8 = cal_0d402;
        iVar2 = lookup_2d(&map2d_0d7b4,(int)engine_rpm,(int)DAT_ffff4abc);
        DAT_ffff4b80 = (short)iVar2;
        if (DAT_ffff70cd == '\0') {
          if (cylinder_idle_state == 4) {
            DAT_ffff4b82 = cal_0d75a;
            DAT_ffff4b7e = cal_0d754;
          }
          else if (DAT_ffff71ee == '\0') {
            iVar2 = lookup_1d(&map1d_0d79c,(int)engine_rpm);
            iVar8 = lookup_1d(&map1d_0d7a8,(int)engine_rpm);
            iVar2 = interpolate((int)cal_0d66a,iVar8,(int)cal_0d668,iVar2,(int)manifold_pressure_inf
                               );
            DAT_ffff4b82 = (ushort)iVar2;
            iVar2 = lookup_1d(&map1d_0d778,(int)engine_rpm);
            DAT_ffff4b78 = (short)iVar2;
            iVar2 = lookup_1d(&map1d_0d790,(int)baro_pressure_inf);
            DAT_ffff4b7a = (short)iVar2;
            iVar2 = lookup_1d(&map1d_0d784,(uint)DAT_ffff504a);
            DAT_ffff4b7c = (short)iVar2;
            uVar3 = (int)cal_0d67e * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4f86);
            if ((int)uVar3 < 0) {
              uVar3 = uVar3 + 0x7fff;
            }
            iVar2 = sat_s16(((((int)DAT_ffff4b64 * (int)DAT_ffff4b78) / (int)cal_0d66c +
                             (int)DAT_ffff4b80 + (int)DAT_ffff4b7a) -
                            ((uint)((uVar3 & 0x80000000) != 0) * -0x10000 |
                            (uVar3 & 0x7fffffff) >> 0xf)) - (int)DAT_ffff4b7c);
            DAT_ffff4b7e = (short)iVar2;
          }
          else {
            DAT_ffff4b82 = cal_0d75c;
            DAT_ffff4b7e = cal_0d756;
          }
        }
        else {
          DAT_ffff4b82 = cal_0d75e;
          DAT_ffff4b7e = cal_0d758;
        }
        uVar3 = (int)cal_0d4b2 * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4f86);
        if ((int)uVar3 < 0) {
          uVar3 = uVar3 + 0x7fff;
        }
        iVar2 = sat_s16((((int)DAT_ffff4b64 * (int)DAT_ffff4b78) / (int)cal_0d4b0 +
                        (int)DAT_ffff4b80 + (int)DAT_ffff4b7a) -
                        ((uint)((uVar3 & 0x80000000) != 0) * -0x10000 | (uVar3 & 0x7fffffff) >> 0xf)
                       );
        DAT_ffff4b62 = (undefined2)iVar2;
        iVar2 = lowpass_s16(DAT_ffff4b5e,(uint *)&DAT_ffff3310,DAT_ffff4b7e,DAT_ffff4b82);
        DAT_ffff4b5e = (short)iVar2;
        DAT_ffffb0a3 = 1;
        DAT_ffff7fba = 0;
        DAT_ffffa8a8 = DAT_ffff4b5e;
      }
      else {
        DAT_ffff7fba = 0;
      }
      goto LAB_000551c2;
    }
    if ((DAT_ffffb0a3 & cal_0d3f0 & DAT_ffff6ffc == '\0') != 0) {
      uVar3 = (int)DAT_ffff7fba / 100 + ((int)DAT_ffff7fba >> 0x1f);
      iVar2 = clamp_0_32767(uVar3 + ((uVar3 & 0x80000000) != 0) + (int)DAT_ffff4b5a);
      DAT_ffff4b5c = (short)iVar2;
      iVar2 = lookup_1d(&map1d_0d4a0,(int)DAT_ffff4b5c);
      DAT_ffff4b60 = (short)iVar2;
      iVar2 = max_s((int)coolant_temp_inf,(int)DAT_ffff45dc);
      iVar2 = max_s((int)DAT_ffff4b60,iVar2);
      DAT_ffff4b5e = (short)iVar2;
      goto LAB_000551c2;
    }
  }
  if (cal_0d428 < coolant_temp_inf) {
    DAT_ffff4b5e = cal_0d414;
  }
  else {
    DAT_ffff4b5e = cal_0d416;
  }
  DAT_ffff70e0 = '\x01';
  DAT_ffff7fba = 0;
LAB_000551c2:
  DAT_ffff70d8 = DAT_ffff705d == '\0' || (DAT_ffff7657 == '\0' & (DAT_ffff6e9c | DAT_ffff7214)) == 0
  ;
  DAT_ffffa8ac = 0;
  DAT_ffffa8aa = 0;
  DAT_ffff70e6 = 0;
  puVar6 = &DAT_ffff32e2;
  iVar2 = 2;
  do {
    iVar2 = iVar2 + -1;
    puVar6[2] = puVar6[1];
    puVar6[1] = *puVar6;
    puVar6 = puVar6 + -2;
  } while (iVar2 != 0);
  DAT_ffff32de = DAT_ffff32dc;
  iVar2 = clamp_0_32767((int)DAT_ffff47ce);
  DAT_ffff32dc = (undefined2)iVar2;
  iVar2 = 2;
  puVar6 = &DAT_ffff32d6;
  do {
    iVar2 = iVar2 + -1;
    puVar6[2] = puVar6[1];
    puVar6[1] = *puVar6;
    puVar6 = puVar6 + -2;
  } while (iVar2 != 0);
  DAT_ffff32d2 = DAT_ffff32d0;
  if (DAT_ffff71b8 == '\0') {
    iVar2 = (int)engine_rpm;
    iVar8 = (int)DAT_ffff47ce;
    if (cal_0c8be < iVar2) {
      if (iVar2 < cal_0c8da) {
        bVar1 = true;
        iVar4 = 1;
        iVar7 = 0;
        iVar10 = 2;
        iVar9 = 4;
        do {
          uStack_36 = (undefined2)iVar7;
          if (!bVar1) break;
          if (iVar2 <= *(short *)((int)&cal_0c8be + iVar10)) {
            iVar7 = lookup_1d(*(map1d **)((int)&cal_214a0 + iVar9),iVar8);
            y1 = lookup_1d(*(map1d **)((int)&cal_214a4 + iVar9),iVar8);
            iVar7 = interpolate((int)*(short *)((int)&cal_0c8bc + iVar10),iVar7,
                                (int)*(short *)((int)&cal_0c8be + iVar10),y1,iVar2);
            bVar1 = false;
          }
          uStack_36 = (undefined2)iVar7;
          iVar4 = iVar4 + 1;
          iVar9 = iVar9 + 4;
          iVar10 = iVar10 + 2;
        } while (iVar4 < 0xf);
      }
      else {
        iVar2 = lookup_1d((map1d *)cal_214dc,iVar8);
        uStack_36 = (undefined2)iVar2;
      }
    }
    else {
      iVar2 = lookup_1d((map1d *)cal_214a4,iVar8);
      uStack_36 = (undefined2)iVar2;
    }
    iVar4 = 0x4c;
    DAT_ffff32d0 = uStack_36;
  }
  else {
    psVar11 = &cal_0c8a0;
    iVar7 = (int)engine_rpm;
    iVar8 = (int)DAT_ffff47ce;
    iVar2 = 0;
    if (cal_0c8a0 < iVar7) {
      iVar4 = (int)cal_0c8bc;
      if (iVar7 < iVar4) {
        bVar1 = true;
        iVar10 = 0xe;
        iVar9 = 4;
        do {
          if (!bVar1) goto LAB_0005539a;
          iVar4 = (int)psVar11[1];
          if (iVar7 <= iVar4) {
            iVar2 = lookup_1d(*(map1d **)(&DAT_00021464 + iVar9),iVar8);
            iVar4 = lookup_1d(*(map1d **)((int)&cal_21468 + iVar9),iVar8);
            iVar4 = interpolate((int)*psVar11,iVar2,(int)psVar11[1],iVar4,iVar7);
            bVar1 = false;
            iVar2 = iVar4;
          }
          iVar10 = iVar10 + -1;
          psVar11 = psVar11 + 1;
          iVar9 = iVar9 + 4;
        } while (iVar10 != 0);
      }
      else {
        iVar4 = lookup_1d((map1d *)cal_214a0,iVar8);
        iVar2 = iVar4;
      }
    }
    else {
      iVar4 = lookup_1d((map1d *)cal_21468,iVar8);
      iVar2 = iVar4;
    }
LAB_0005539a:
    DAT_ffff32d0 = (undefined2)iVar2;
  }
  return iVar4;
}

/* ---- crank_start_flags_inf at 0x55658, called by: crank_start_flags_inf */
void crank_start_flags_inf(void)

{
  crank_start_flags_inf();
  return;
}

/* ---- cylinder_idle_transition at 0x57246, called by: cylinder_idle_sequencer */
/* [verified] per-cylinder transition into idle */

void cylinder_idle_transition(void)

{
  int iVar1;
  sbyte extraout_r0;
  sbyte extraout_r0_00;
  int iVar2;
  uint uVar3;
  
  if (DAT_ffff7159 == '\x04') {
    if ('\0' < DAT_ffff7160) {
      DAT_ffff7160 = DAT_ffff7160 + -1;
    }
    if ('\0' < DAT_ffff7164) {
      DAT_ffff7164 = DAT_ffff7164 + -1;
    }
    if ('\0' < DAT_ffff7165) {
      DAT_ffff7165 = DAT_ffff7165 + -1;
    }
    if ('\0' < DAT_ffff7161) {
      DAT_ffff7161 = DAT_ffff7161 + -1;
    }
    if ('\0' < DAT_ffff7163) {
      DAT_ffff7163 = DAT_ffff7163 + -1;
    }
  }
  else {
    iVar2 = (int)engine_rpm;
    iVar1 = lookup_1d(&map1d_0e120,iVar2);
    iVar1 = clamp_0_127(iVar1 + DAT_ffff70ef);
    extraout_r0 = (sbyte)iVar1;
    iVar1 = (int)extraout_r0;
    DAT_ffff7168 = extraout_r0;
    if (fuel_cut_reported == 0) {
      iVar1 = lookup_1d(&map1d_0e12c,iVar2);
      extraout_r0_00 = (sbyte)iVar1;
      DAT_ffff7166 = cal_0e108;
      if (extraout_r0_00 < DAT_ffff7168) {
        if (cal_0e108 < DAT_ffff7168) {
          DAT_ffff7166 = DAT_ffff7168;
        }
      }
      else if (cal_0e108 < extraout_r0_00) {
        DAT_ffff7166 = extraout_r0_00;
      }
      DAT_ffff7167 = cal_0e108;
      iVar1 = (int)DAT_ffff7166;
      iVar2 = iVar1 + DAT_ffff29a8;
      uVar3 = iVar2 / 0x18 + (iVar2 >> 0x1f);
      DAT_ffff716c = DAT_ffff29a8;
      DAT_ffff716a = (char)iVar2 + ((char)uVar3 + ((uVar3 & 0x80000000) != 0)) * -0x18;
      DAT_ffff7169 = extraout_r0_00;
      if (DAT_ffff716a < 6) {
        DAT_ffff716b = '\x06' - DAT_ffff716a;
      }
      else {
        iVar2 = 0x1e - DAT_ffff716a;
        DAT_ffff716b = (char)iVar2 +
                       ((char)(iVar2 / 6) + (char)(iVar2 >> 0x1f) +
                       (((longlong)iVar2 * 0x2aaaaaab & 0x8000000000000000U) != 0)) * -6;
      }
    }
    else {
      DAT_ffff7169 = 0;
      DAT_ffff716b = '\0';
      DAT_ffff7166 = extraout_r0;
      DAT_ffff7167 = extraout_r0;
    }
    iVar1 = clamp_0_127(iVar1 + DAT_ffff716b);
    DAT_ffff7164 = DAT_ffff716b;
    DAT_ffff7160 = (char)iVar1;
    iVar1 = clamp_0_127((int)(char)iVar1 - (int)DAT_ffff7168);
    DAT_ffff7165 = (char)iVar1;
    iVar1 = clamp_0_127((int)DAT_ffff7160 - (int)DAT_ffff7167);
    DAT_ffff7161 = (char)iVar1;
    iVar1 = clamp_0_127((int)DAT_ffff7160 - (int)DAT_ffff7169);
    DAT_ffff7163 = (char)iVar1;
  }
  DAT_ffff715d = DAT_ffff7164 == '\0';
  DAT_ffff715e = DAT_ffff7165 == '\0';
  DAT_ffff715c = DAT_ffff7161 == '\0';
  DAT_ffff715f = DAT_ffff7163 == '\0';
  DAT_ffff7162 = 0;
  if (DAT_ffff7160 == '\0') {
    DAT_ffff7162 = 4;
  }
  return;
}

/* ---- ev_fuel_cut_master_permit at 0x5854c, called by: task_803e6_inf */
/* [verified] ANDs all fuel-cut/EV permits into FFFF7137, then resolves the fuel-cut state FFFF713F
    */

void ev_fuel_cut_master_permit(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  short sVar4;
  short extraout_r0;
  bool bVar5;
  int local_38;
  
  FUN_00059672();
  FUN_00057f44();
  FUN_00057fc8();
  if (DAT_ffff719f == '\0') {
    DAT_ffff4c96 = DAT_ffff4576;
  }
  else if (DAT_ffff71a3 != '\0') {
    uVar2 = lowpass_u16(DAT_ffff4c96,(ushort *)&DAT_ffff4c98,DAT_ffff4576,cal_0e40a);
    DAT_ffff4c96 = (ushort)uVar2;
  }
  DAT_ffff4c94 = 20000;
  FUN_00059804();
  DAT_ffff4cb6 = 0;
  DAT_ffff71b2 = 0;
  DAT_ffff71bd = 0;
  DAT_ffff7183 = 0;
  if (DAT_ffff71ee == '\0' && DAT_ffff7153 == '\0') {
    if (idle_control_state_inf == 0 || DAT_ffff723d != '\0') {
      if (ev_idle_control_timer == 0) {
        ev_permit_idle_control = 0;
      }
    }
    else {
      ev_idle_control_timer = cal_ev_idle_control_ticks;
      ev_permit_idle_control = 1;
    }
  }
  else {
    ev_idle_control_timer = cal_ev_idle_control_ticks;
  }
  FUN_000570aa();
  if (DAT_ffff7127 == '\0' && DAT_ffff7123 == '\0') {
    if (DAT_ffff7888 == '\0') {
      DAT_ffff4c2a = idle_target_rpm_a_inf;
    }
    else {
      DAT_ffff4c2a = idle_target_rpm_b_inf;
    }
    iVar3 = max_s((int)DAT_ffff4c2a + (int)cal_ev_rpm_floor[10],(int)cal_ev_rpm_floor[3]);
    local_38 = max_s(iVar3 + cal_ev_rpm_floor[6],(int)cal_ev_rpm_floor[2]);
    if (DAT_ffff7be6 != 0) {
      local_38 = local_38 + cal_ev_rpm_floor[8];
    }
  }
  else {
    iVar3 = max_s((int)idle_target_rpm_a_inf,(int)DAT_ffff4da8);
    DAT_ffff4c2a = (short)iVar3;
    iVar3 = max_s((int)(short)iVar3 + (int)cal_ev_rpm_floor[0xb],(int)cal_ev_rpm_floor[5]);
    local_38 = max_s(iVar3 + cal_ev_rpm_floor[7],(int)cal_ev_rpm_floor[4]);
    if (DAT_ffff7be6 != 0) {
      local_38 = local_38 + cal_ev_rpm_floor[9];
    }
  }
  if (DAT_ffff6cc5 == '\0') {
    iVar3 = clamp_0_32767(iVar3);
    DAT_ffff4c2e = (short)iVar3;
    iVar3 = clamp_0_32767(local_38);
    DAT_ffff4c2c = (short)iVar3;
  }
  else {
    iVar3 = max_s(iVar3,(int)cal_ev_rpm_floor[1]);
    iVar3 = clamp_0_32767(iVar3);
    DAT_ffff4c2e = (short)iVar3;
    iVar3 = max_s(local_38,(int)cal_ev_rpm_floor[0]);
    iVar3 = clamp_0_32767(iVar3);
    DAT_ffff4c2c = (short)iVar3;
  }
  if (fuel_cut_state == 0) {
    ev_permit_rpm_floor = DAT_ffff4c2c <= engine_rpm;
  }
  else {
    ev_permit_rpm_floor = true;
    if (engine_rpm < DAT_ffff4c2e) {
      ev_permit_rpm_floor = false;
      DAT_ffff7be6 = cal_0de90;
    }
  }
  if (ev_inhibit_rpm_high == 0) {
    sVar4 = cal_ev_rpm_max_enter;
  }
  else {
    sVar4 = cal_ev_rpm_max_stay;
  }
  ev_inhibit_rpm_high = sVar4 < engine_rpm;
  if ((DAT_ffff70d1 & DAT_ffff70d4) == 0) {
    if (cal_ev_coolant_min_inf < coolant_temp_inf) {
      if ((DAT_ffff70cd == '\0') && (ev_entry_delay_inf != 0)) {
        ev_entry_delay_inf = ev_entry_delay_inf + -1;
      }
      if (((((((((((((((ev_inhibit_fault != 0 || ev_permit_idle_control == 0) ||
                      (bool)ev_permit_rpm_floor == false) || (bool)ev_inhibit_rpm_high) ||
                    ev_inhibit_time_limit != 0) || ev_inhibit_hard_decel != 0) ||
                  ev_inhibit_valve_pause != 0) || cvt_range_flag == 0) || ev_permit_speed == 0) ||
               ev_permit_catalyst_temp_inf == 0) || ev_permit_intake_pressure == 0) ||
             ev_permit_pedal_and_regen == 0) || ev_permit_unknown_6bca == 0) ||
           (ev_entry_delay_inf != 0)) || (baro_pressure_inf < cal_ev_baro_min_inf)) ||
         (((ushort)cal_0de58 < DAT_ffff4f52 || (ev_master_permit = 1, vsa_status == 1)))) {
        ev_master_permit = 0;
      }
    }
    else {
      ev_master_permit = 0;
    }
  }
  else {
    iVar3 = lookup_1d(&map1d_0de5c,(int)coolant_temp_inf);
    ev_master_permit = 0;
    ev_entry_delay_inf = (short)iVar3;
  }
  if (cylinder_transition_pending == 0) {
    if (DAT_ffff7ec2 == 0) {
      iVar3 = lookup_1d(&map1d_0dea0,(int)coolant_temp_inf);
      extraout_r0 = (short)iVar3;
      DAT_ffff4c30 = extraout_r0;
      if (extraout_r0 < engine_rpm) {
LAB_0005889c:
        ev_permit_intake_pressure = DAT_ffff7ec4 == 0;
      }
      else if (DAT_ffff7155 == '\0') {
        if (cal_ev_intake_pressure <= intake_minus_baro_inf) goto LAB_0005889c;
        DAT_ffff7ec4 = cal_0de9a;
        ev_permit_intake_pressure = 0;
      }
    }
  }
  else {
    DAT_ffff7ec2 = cal_0de98;
  }
  sVar4 = cal_ev_catalyst_enter_inf;
  if (cylinder_idle_state == 4) {
    sVar4 = cal_ev_catalyst_stay_inf;
  }
  ev_permit_catalyst_temp_inf = sVar4 <= catalyst_temp_inf;
  if (ev_master_permit == 0) {
    ev_entry_timer = cal_ev_entry_delay_ticks;
    fuel_cut_request = 0;
  }
  else if (ev_entry_timer == 0) {
    fuel_cut_request = 4;
  }
  if ((DAT_ffff77af == '\0' && DAT_ffff77b3 == '\0') && (ev_test_mode_inf != 0x20)) {
    if ((DAT_ffff5686 == 0) || ((DAT_ffff5686 == 1 || (ev_test_mode_inf == 0x10)))) {
      fuel_cut_state = 0;
    }
    else if (cylinder_transition_pending == 0) {
      if (((DAT_ffff73ec == '\0') || (fuel_cut_state != 0)) && (fuel_cut_request == 4)) {
        if ((fuel_cut_state == 4) || (ev_reentry_lockout_timer == 0)) {
          ev_reentry_lockout_timer = cal_ev_reentry_lockout_ticks;
          fuel_cut_state = 4;
        }
      }
      else {
        fuel_cut_state = 0;
      }
    }
  }
  else {
    fuel_cut_state = 4;
  }
  sVar4 = cal_ev_rpm_floor[2];
  if (DAT_ffff7145 != '\0') {
    sVar4 = cal_ev_rpm_floor[3];
  }
  DAT_ffff7145 = sVar4 < engine_rpm;
  if (DAT_ffff5686 == 0) {
    cylinder_idle_possible = false;
  }
  else {
    cylinder_idle_possible = true;
    if (DAT_ffff5686 != 1) {
      cylinder_idle_possible =
           (byte)(DAT_ffff7145 &
                 DAT_ffff7643 & DAT_ffff74aa == '\0' & DAT_ffff74a5 == '\0' & DAT_ffff70ca) != 0;
    }
  }
  if (fuel_cut_state == cylinder_idle_state) {
    fuel_cut_state_changed = 0;
    fuel_cut_transition = 0;
    if (DAT_ffff7153 == '\0') {
      DAT_ffff714d = '\0';
      DAT_ffff714c = '\0';
    }
    else if (DAT_ffff714d == '\0') {
      if (DAT_ffff7150 == '@') {
        DAT_ffff714d = '\x01';
        DAT_ffff714c = '\0';
        if (((torque_request_drive <= cal_0e0f4) && (cal_0e0f2 <= map_minus_baro)) &&
           ((DAT_ffff4c5a <= cal_0e0f0 && (DAT_ffff71ee != '\0')))) {
          DAT_ffff714c = '\x01';
        }
      }
      else {
        DAT_ffff714d = '\0';
        DAT_ffff714c = '\0';
      }
    }
    else {
      DAT_ffff714c = '\0';
      if ((((torque_request_drive <= cal_0e0f4) && (cal_0e0f2 <= map_minus_baro)) &&
          (DAT_ffff4c5a <= cal_0e0f0)) && (DAT_ffff71ee != '\0')) {
        DAT_ffff714c = '\x01';
      }
    }
  }
  else {
    fuel_cut_state_changed = 1;
    fuel_cut_transition = 0x40;
    if (fuel_cut_state == 4) {
      fuel_cut_transition = 4;
    }
    DAT_ffff714d = '\0';
    DAT_ffff714c = '\0';
  }
  if (cal_0e0f6 != 0) {
    if (DAT_ffff7127 == '\0' || DAT_ffff7123 != '\0') {
      DAT_ffff7bf2 = 0;
      DAT_ffff7bf4 = 0;
      DAT_ffff7bf0 = cal_0e0f8;
      DAT_ffff7151 = '\0';
    }
    else if (fuel_cut_transition == 0) {
      if (DAT_ffff714c == '\0') {
        if ((DAT_ffff7bf2 == 0) && (DAT_ffff7bf4 == 0)) {
          DAT_ffff7bf0 = cal_0e0f8;
          DAT_ffff7151 = '\0';
        }
        else {
          DAT_ffff7151 = DAT_ffff7bf0 != 0;
        }
      }
      else {
        DAT_ffff7bf4 = cal_0e0fc;
        DAT_ffff7151 = DAT_ffff7bf0 != 0;
      }
    }
    else {
      DAT_ffff7bf2 = cal_0e0fa;
      DAT_ffff7151 = DAT_ffff7bf0 != 0;
    }
  }
  DAT_ffff71b4 = 0;
  DAT_ffff7150 = fuel_cut_transition;
  if (DAT_ffff77ab == '\0') {
    if (DAT_ffff712a == '\0') {
      sVar4 = cal_0de0c;
    }
    else {
      sVar4 = cal_0de0e;
    }
    DAT_ffff712a = sVar4 <= engine_rpm;
    if (DAT_ffff712b == '\0') {
      sVar4 = cal_0de18;
    }
    else {
      sVar4 = cal_0de1a;
    }
    DAT_ffff712b = sVar4 < vehicle_speed;
    if (DAT_ffff712d == '\0') {
      sVar4 = cal_0de10;
    }
    else {
      sVar4 = cal_0de12;
    }
    DAT_ffff712d = sVar4 < engine_rpm;
    if (DAT_ffff712e == '\0') {
      sVar4 = cal_0de14;
    }
    else {
      sVar4 = cal_0de16;
    }
    DAT_ffff712e = sVar4 < DAT_ffff4d22;
    if (DAT_ffff712c == '\0') {
      sVar4 = cal_0de1c;
    }
    else {
      sVar4 = cal_0de1e;
    }
    DAT_ffff712c = sVar4 <= vehicle_speed;
    bVar5 = false;
    if ((((DAT_ffff7de6 < cal_0de20) ||
         ((DAT_ffff73d1 != '\0' || DAT_ffff720a != '\0') || DAT_ffff797d != '\0')) ||
        ((cal_0de24 < coolant_temp_inf && ((bool)DAT_ffff712a)))) ||
       ((cal_0de26 < coolant_temp_inf && ((bool)DAT_ffff712d && (bool)DAT_ffff712b)))) {
      DAT_ffff7129 = '\x01';
    }
    else if (DAT_ffff7132 == '\0') {
      if ((bool)DAT_ffff712e) {
        if (DAT_ffff7bde == 0) {
          bVar5 = true;
        }
        else {
          DAT_ffff7129 = '\x01';
        }
      }
      else {
        if ((bool)DAT_ffff712c) {
          DAT_ffff7bde = 0;
        }
        else {
          DAT_ffff7bde = cal_0de22;
        }
        bVar5 = true;
      }
    }
    else {
      bVar5 = true;
    }
    if (bVar5) {
      if (DAT_ffff7131 == '\0') {
        sVar4 = cal_0de28;
      }
      else {
        sVar4 = cal_0de2a;
      }
      DAT_ffff7131 = sVar4 <= torque_request_drive;
      if (DAT_ffff712f == '\0') {
        if ((((engine_rpm < cal_0de2c) && (!(bool)DAT_ffff7131)) && (fuel_cut_state == 0)) &&
           (DAT_ffff7130 == 4)) {
          DAT_ffff7be0 = cal_0de2e;
          DAT_ffff712f = '\x01';
        }
      }
      else if (DAT_ffff7be0 == 0) {
        DAT_ffff712f = '\0';
      }
      DAT_ffff7130 = fuel_cut_state;
      if (DAT_ffff7133 == '\0') {
        if ((DAT_ffff7125 != '\0' || DAT_ffff7123 != '\0') && (engine_rpm < cal_0de32)) {
          DAT_ffff7be2 = cal_0de34;
          DAT_ffff7133 = '\x01';
        }
      }
      else if ((cal_0de30 < engine_rpm) && (DAT_ffff7be2 == 0)) {
        DAT_ffff7133 = '\0';
      }
      DAT_ffff7129 = (DAT_ffff712f != '\0' || DAT_ffff7133 != '\0') || DAT_ffff793e != '\0';
    }
    if (DAT_ffff71ee == '\0') {
      iVar3 = clamp_0_32767((int)DAT_ffff4d90 + (int)cal_0de36);
      DAT_ffff4c20 = (short)iVar3;
      iVar3 = clamp_0_32767((int)DAT_ffff4da6 + (int)cal_0de38);
      DAT_ffff4c22 = (short)iVar3;
    }
    else {
      iVar3 = clamp_0_32767((int)idle_target_rpm_a_inf + (int)cal_0de36);
      DAT_ffff4c20 = (short)iVar3;
      iVar3 = clamp_0_32767((int)DAT_ffff4da8 + (int)cal_0de38);
      DAT_ffff4c22 = (short)iVar3;
    }
    DAT_ffff7134 = 0;
    if ((engine_rpm < DAT_ffff4c22) && (DAT_ffff4c20 < engine_rpm)) {
      DAT_ffff7134 = 1;
    }
    DAT_ffff7126 = DAT_ffff7125;
    if (DAT_ffff7129 == '\0' && DAT_ffff7971 == '\0') {
      if (DAT_ffff7969 == '\0' || DAT_ffff7128 != '\0') {
        DAT_ffff7127 = '\0';
        DAT_ffff7125 = '\0';
        bVar5 = true;
        if (DAT_ffff7bdc == 0) {
          bVar5 = false;
          DAT_ffff7bda = cal_0de08;
        }
      }
      else {
        DAT_ffff7127 = '\x01';
        if ((DAT_ffff7c28 == 0) && (DAT_ffff7151 == '\0')) {
          DAT_ffff7125 = '\x01';
          bVar5 = false;
          if (DAT_ffff7bda == 0) {
            bVar5 = true;
            DAT_ffff7bdc = cal_0de0a;
          }
        }
        else {
          DAT_ffff7125 = '\0';
          bVar5 = true;
          if (DAT_ffff7bdc == 0) {
            bVar5 = false;
            DAT_ffff7bda = cal_0de08;
          }
        }
      }
    }
    else {
      DAT_ffff7bdc = 0;
      DAT_ffff7127 = '\0';
      DAT_ffff7125 = '\0';
      DAT_ffff7bda = cal_0de08;
      bVar5 = false;
    }
  }
  else {
    bVar5 = DAT_ffff77c0 != '\0';
  }
  DAT_ffff7124 = DAT_ffff7123;
  if (!bVar5) {
    DAT_ffff7128 = DAT_ffff6bb6;
  }
  if (((DAT_ffff6fd1 == '\0') || (DAT_ffff7197 != '\0')) || (DAT_ffff6e9c != '\0')) {
    DAT_ffff7192 = 0;
    DAT_ffff7191 = 0;
  }
  else {
    sVar4 = cal_18740;
    if (DAT_ffff7193 != '\0') {
      sVar4 = cal_18742;
    }
    DAT_ffff7193 = sVar4 <= vehicle_speed;
    if (DAT_ffff7194 == '\0') {
      sVar4 = cal_0e336;
    }
    else {
      sVar4 = cal_0e338;
    }
    DAT_ffff7194 = sVar4 < engine_rpm;
    if (DAT_ffff7196 == '\0') {
      sVar4 = cal_0e334;
    }
    else {
      sVar4 = cal_0e332;
    }
    DAT_ffff7196 = sVar4 < engine_rpm;
    if ((!(bool)DAT_ffff7193) ||
       (((DAT_ffff71ee == '\0' &&
         (((DAT_ffff6fed != '\x01' || (DAT_ffff70d6 != '\0')) || (!(bool)DAT_ffff7196)))) ||
        (!(bool)DAT_ffff7194)))) {
      DAT_ffff7bfe = cal_0e342;
      if (DAT_ffff7bfc == 0) {
        DAT_ffff7192 = 0;
        DAT_ffff7191 = 0;
      }
      else {
        DAT_ffff7192 = 1;
        DAT_ffff7191 = 1;
      }
    }
    else {
      sVar4 = cal_0e33e;
      if (DAT_ffff7195 != '\0') {
        sVar4 = cal_0e33c;
      }
      DAT_ffff7195 = sVar4 < vehicle_speed;
      if ((((bool)DAT_ffff7195) || (coolant_temp_inf <= cal_0e33a)) || (DAT_ffff7857 != '\0')) {
        DAT_ffff7bfe = cal_0e342;
        DAT_ffff7191 = 1;
        DAT_ffff7192 = 0;
      }
      else if (DAT_ffff7bfe == 0) {
        DAT_ffff7bfc = cal_0e340;
        DAT_ffff7192 = 1;
        DAT_ffff7191 = 1;
      }
      else if (DAT_ffff7bfc == 0) {
        DAT_ffff7192 = 0;
        DAT_ffff7191 = 0;
      }
      else {
        DAT_ffff7192 = 1;
        DAT_ffff7191 = 1;
      }
    }
  }
  if ((DAT_ffff75ef == '\0' & DAT_ffff6fdd & DAT_ffff6c8f == '\0') == 0) {
    if (DAT_ffff75e8 != '\0' || DAT_ffff6c99 != '\0') {
      DAT_ffff719a = 0;
      DAT_ffff7199 = 1;
      goto LAB_00058fea;
    }
    sVar4 = coolant_temp_inf;
  }
  else {
    sVar4 = DAT_ffff45e6;
  }
  if (DAT_ffff719c == '\0') {
    sVar1 = cal_0e346;
  }
  else {
    sVar1 = cal_0e348;
  }
  DAT_ffff719c = sVar1 <= sVar4;
  if (DAT_ffff719b == '\0') {
    sVar1 = cal_0e344;
  }
  else {
    sVar1 = cal_0e34a;
  }
  DAT_ffff719b = sVar1 <= sVar4;
  if ((bool)DAT_ffff719c) {
    DAT_ffff719a = 0;
    DAT_ffff7199 = 1;
  }
  else if ((DAT_ffff719b & DAT_ffff6fd9) == 0) {
    DAT_ffff7199 = 0;
    DAT_ffff719a = 0;
  }
  else {
    DAT_ffff719a = 1;
    DAT_ffff7199 = 0;
  }
LAB_00058fea:
  DAT_ffff7123 = bVar5;
  FUN_00057d84();
  DAT_ffff71a6 = 0;
  return;
}

/* ---- ev_fault_inhibit at 0x59048, called by: FUN_00080f88 */
/* [verified] OR of the fault list at 0x2160C and pedal faults */

undefined4 ev_fault_inhibit(void)

{
  byte bVar1;
  char cVar2;
  
  FUN_00057faa();
  FUN_00057eba();
  FUN_00059a50();
  FUN_00059a28();
  FUN_00059a48();
  cVar2 = any_flag_in_list(ev_fault_flag_list);
  if (DAT_ffff6dc8 == '\0') {
    bVar1 = DAT_ffff6dc6 & DAT_ffff6dc7;
  }
  else {
    bVar1 = DAT_ffff6dc6 | DAT_ffff6dc7;
  }
  if (((DAT_ffff6e4b & DAT_ffff6e4a) != 0) || (ev_inhibit_fault = 0, cVar2 != '\0' || bVar1 != 0)) {
    ev_inhibit_fault = 1;
  }
  FUN_00057d6a();
  FUN_0005702a();
  FUN_00057eb2();
  FUN_00057e72();
  FUN_0005706a();
  FUN_00059748();
  if (DAT_ffff71f0 == '\0') {
    if ((cal_0e330 < vehicle_speed) && (engine_rpm <= cal_0e326)) {
      DAT_ffff7ec6 = cal_0e328;
    }
    else {
      DAT_ffff7ec6 = cal_0e32a;
    }
    DAT_ffff718d = 0;
    return 0;
  }
  if ((((vehicle_speed < cal_0e32e) && (soc_band != 8)) && (DAT_ffff7ec6 == 0)) &&
     ((DAT_ffff718d != '\0' || (DAT_ffff7ec8 == 0)))) {
    DAT_ffff7ec8 = cal_0e32c;
    DAT_ffff718d = 1;
    return 1;
  }
  DAT_ffff718d = 0;
  return 0;
}

/* ---- cylinder_idle_sequencer at 0x59138, called by: FUN_0007fe3a */
/* WARNING: Type propagation algorithm not settling */
/* [verified] all-cylinder idle (valve pause) state FFFF715A / FFFF7154 */

undefined1 cylinder_idle_sequencer(void)

{
  ulonglong uVar1;
  int iVar2;
  char extraout_r0;
  uint uVar3;
  
  FUN_000571b4();
  if (ev_inhibit_fault == 0 && ev_inhibit_hard_decel == 0) {
    if (fuel_cut_transition == 4) {
      cylinder_idle_transition();
      DAT_ffff7155 = DAT_ffff715d;
      DAT_ffff7156 = DAT_ffff715e;
      DAT_ffff7153 = DAT_ffff715c;
      DAT_ffff7158 = DAT_ffff715f;
      cylinder_idle_state = DAT_ffff7162;
    }
    else {
      if (fuel_cut_transition != 0x40) {
        if (DAT_ffff714d != '\0') {
          cylinder_transition_pending = 1;
          DAT_ffff7153 = DAT_ffff714c;
          all_cylinders_idle = cylinder_idle_state == 4;
          DAT_ffff7155 = cylinder_idle_possible != 0;
          DAT_ffff7156 = 0;
          DAT_ffff7157 = 0;
          DAT_ffff7158 = 1;
          DAT_ffff7159 = fuel_cut_transition;
          return 1;
        }
        DAT_ffff7153 = cylinder_idle_state != 0;
        if ((bool)DAT_ffff7153) {
          cylinder_idle_state = 4;
        }
        else {
          cylinder_idle_state = 0;
        }
        DAT_ffff7155 = (bool)DAT_ffff7153 || cylinder_idle_possible != 0;
        cylinder_transition_pending = 0;
        all_cylinders_idle = DAT_ffff7153;
        DAT_ffff7156 = DAT_ffff7153;
        DAT_ffff7157 = 0;
        DAT_ffff7158 = DAT_ffff7153;
        DAT_ffff7159 = fuel_cut_transition;
        return 0;
      }
      if (DAT_ffff7159 == '@') {
        if ('\0' < DAT_ffff716f) {
          DAT_ffff716f = DAT_ffff716f + -1;
        }
        if ('\0' < DAT_ffff7171) {
          DAT_ffff7171 = DAT_ffff7171 + -1;
        }
        if ('\0' < DAT_ffff7172) {
          DAT_ffff7172 = DAT_ffff7172 + -1;
        }
        cylinder_idle_state = 4;
        if (DAT_ffff716f == '\0') {
          cylinder_idle_state = 0;
        }
        cylinder_transition_pending = 1;
        DAT_ffff7153 = 1;
        all_cylinders_idle = DAT_ffff716f != '\0';
        DAT_ffff7155 = cylinder_idle_possible != 0 || DAT_ffff7171 != '\0';
        DAT_ffff7156 = DAT_ffff7172 != '\0';
        DAT_ffff7157 = 0;
        DAT_ffff7158 = 1;
        DAT_ffff7159 = fuel_cut_transition;
        DAT_ffff716d = DAT_ffff7171 != '\0';
        DAT_ffff716e = DAT_ffff7172 != '\0';
        DAT_ffff7170 = cylinder_idle_state;
        return 1;
      }
      iVar2 = lookup_1d(&map1d_0e158,(int)engine_rpm);
      iVar2 = clamp_0_127(iVar2 + DAT_ffff70ee);
      DAT_ffff7174 = (char)iVar2;
      iVar2 = lookup_1d(&map1d_0e164,(int)engine_rpm);
      iVar2 = clamp_0_127(iVar2 + DAT_ffff70ef);
      DAT_ffff7175 = (char)iVar2;
      iVar2 = max_s((int)DAT_ffff7174,(int)(char)iVar2);
      extraout_r0 = (char)iVar2;
      iVar2 = (int)extraout_r0 + (int)DAT_ffff29a8;
      uVar3 = iVar2 / 0x18 + (iVar2 >> 0x1f);
      DAT_ffff7178 = DAT_ffff29a8;
      DAT_ffff7176 = (char)iVar2 + ((char)uVar3 + ((uVar3 & 0x80000000) != 0)) * -0x18;
      if (DAT_ffff7176 < 6) {
        DAT_ffff7177 = '\x06' - DAT_ffff7176;
      }
      else {
        iVar2 = 0x1e - DAT_ffff7176;
        uVar1 = (longlong)iVar2 * 0x2aaaaaab;
        DAT_ffff7177 = (char)iVar2 +
                       ((char)(uVar1 >> 0x20) + ((uVar1 & 0x8000000000000000) != 0)) * -6;
      }
      DAT_ffff7173 = extraout_r0;
      iVar2 = clamp_0_127((int)extraout_r0 + (int)DAT_ffff7177);
      DAT_ffff716f = (char)iVar2;
      iVar2 = clamp_0_127((int)(char)iVar2 - (int)DAT_ffff7174);
      DAT_ffff7171 = (char)iVar2;
      iVar2 = clamp_0_127((int)DAT_ffff716f - (int)DAT_ffff7175);
      DAT_ffff716d = DAT_ffff7171 != '\0';
      DAT_ffff7156 = (char)iVar2 != '\0';
      cylinder_idle_state = 4;
      if (DAT_ffff716f == '\0') {
        cylinder_idle_state = 0;
      }
      DAT_ffff7155 = cylinder_idle_possible != 0 || (bool)DAT_ffff716d;
      DAT_ffff7153 = '\x01';
      DAT_ffff7158 = 1;
      DAT_ffff716e = DAT_ffff7156;
      DAT_ffff7170 = cylinder_idle_state;
      DAT_ffff7172 = (char)iVar2;
    }
    if (cylinder_idle_state == 4) {
      all_cylinders_idle = 1;
      goto LAB_000593fc;
    }
  }
  else {
    DAT_ffff7155 = 0;
    DAT_ffff7156 = '\0';
    DAT_ffff7153 = '\0';
    DAT_ffff7158 = 0;
    cylinder_idle_state = 0;
  }
  all_cylinders_idle = 0;
LAB_000593fc:
  if (((fuel_cut_transition == 0x40) || (DAT_ffff714d != '\0')) ||
     ((fuel_cut_transition == 4 && (DAT_ffff7156 != '\0' || DAT_ffff7153 != '\0')))) {
    cylinder_transition_pending = 1;
    DAT_ffff7157 = 0;
    DAT_ffff7159 = fuel_cut_transition;
    return 1;
  }
  DAT_ffff7159 = fuel_cut_transition;
  DAT_ffff7157 = 0;
  cylinder_transition_pending = 0;
  fuel_cut_transition = DAT_ffff7159;
  return 0;
}

/* ---- cylinder_idle_time_limit at 0x59438, called by: FUN_00080d08 */
/* [verified] counter FFFF4C34 against cal 0xDED8 */

void cylinder_idle_time_limit(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  
  if (DAT_ffff7180 == '\0' || DAT_ffff70d4 != '\0') {
    DAT_ffff4c6a = DAT_ffff45dc;
    DAT_ffff7180 = '\x01';
    DAT_ffff717f = false;
  }
  else {
    if (DAT_ffff4c68 < DAT_ffff45dc) {
      DAT_ffff4c6c = cal_0e2e8;
    }
    else {
      DAT_ffff4c6c = cal_0e2e6;
    }
    iVar2 = lowpass_s16(DAT_ffff4c6a,(uint *)&DAT_ffff337c,DAT_ffff45dc,DAT_ffff4c6c);
    if (DAT_ffff7181 == '\0') {
      sVar1 = cal_0e2e2;
    }
    else {
      sVar1 = cal_0e2e4;
    }
    DAT_ffff7181 = sVar1 <= (short)iVar2;
    DAT_ffff717f = !(bool)DAT_ffff7181;
    DAT_ffff4c6a = (short)iVar2;
  }
  DAT_ffff4c68 = DAT_ffff45dc;
  if (cylinder_idle_state == 0) {
    uVar3 = sat_u16((uint)(ushort)cylinder_idle_counter - (uint)(ushort)cal_cyl_idle_decrement);
    cylinder_idle_counter = (short)uVar3;
    if ((uVar3 & 0xffff) < (uint)(ushort)cal_cyl_idle_clear_below) {
      ev_inhibit_time_limit = 0;
    }
  }
  else {
    uVar3 = sat_u16((uint)(ushort)cylinder_idle_counter + (uint)(ushort)cal_cyl_idle_increment);
    cylinder_idle_counter = (short)uVar3;
    if ((uint)(ushort)cal_cyl_idle_limit_ticks <= (uVar3 & 0xffff)) {
      ev_inhibit_time_limit = 1;
    }
  }
  return;
}

/* ---- pedal_or_cruise_load at 0x5a050, called by: task_803e6_inf */
/* [verified] max of pedal load and cruise-control load */

void pedal_or_cruise_load(void)

{
  uint uVar1;
  bool bVar2;
  undefined2 uVar6;
  int y1;
  int iVar3;
  int iVar4;
  int iVar5;
  map1d *map;
  short sVar7;
  int iVar8;
  short *psVar9;
  int iVar10;
  uint uVar11;
  int iStack_3c;
  
  FUN_00059b4c();
  if ((DAT_ffff71c2 == '\0') && ((DAT_ffff70c2 != '\0' || (vehicle_speed != 0)))) {
    DAT_ffff71c2 = '\x01';
  }
  FUN_00059cd8();
  pedal_load_scale();
  DAT_ffff4cd6 = pedal_load;
  if ((DAT_ffff79f9 == '\0') || (DAT_ffff5a9a <= pedal_load)) {
    pedal_or_cruise_load_value = pedal_load;
    DAT_ffff71d8 = 0;
  }
  else {
    pedal_or_cruise_load_value = DAT_ffff5a9a;
    DAT_ffff71d8 = 1;
  }
  FUN_0005ad34();
  driver_load_request();
  FUN_0005afd6();
  bVar2 = false;
  if ((DAT_ffff6fed == '\0') || (DAT_ffff71c0 != 0)) {
    DAT_ffff4cba = 0;
    DAT_ffff4cbc = DAT_ffff4d54;
  }
  else {
    if (DAT_ffff6bb9 == '\0') {
      if (DAT_ffff4502 == 0) {
        DAT_ffff4cba = 0;
        DAT_ffff7c10 = cal_0e58a;
        DAT_ffff4cbc = DAT_ffff4d54;
      }
      else if (DAT_ffff7c10 == 0) {
        DAT_ffff4cba = 0;
        DAT_ffff4cbc = DAT_ffff4d54;
      }
      else {
        iVar3 = clamp((int)DAT_ffff4502,(int)cal_0e58e,(int)cal_0e58c);
        bVar2 = true;
        DAT_ffff4cba = (short)iVar3;
      }
    }
    else {
      DAT_ffff7c10 = cal_0e58a;
      iVar3 = clamp((int)DAT_ffff4502,(int)cal_0e58e,0);
      bVar2 = true;
      DAT_ffff4cba = (short)iVar3;
    }
    if (bVar2) {
      psVar9 = &cal_0f05e;
      iVar3 = (int)driver_load_request_value + (int)DAT_ffff4cba;
      iVar4 = (int)DAT_ffff4d52;
      iVar10 = 0;
      if (cal_0f05e < iVar4) {
        if (iVar4 < cal_0f07a) {
          bVar2 = false;
          iVar8 = 0xe;
          iVar5 = 4;
          do {
            uVar6 = (undefined2)iVar10;
            if (bVar2) break;
            if (iVar4 <= psVar9[1]) {
              iVar10 = lookup_1d(*(map1d **)(&DAT_00021860 + iVar5),iVar3);
              y1 = lookup_1d(*(map1d **)((int)&cal_21864 + iVar5),iVar3);
              iVar10 = interpolate((int)*psVar9,iVar10,(int)psVar9[1],y1,iVar4);
              bVar2 = true;
            }
            uVar6 = (undefined2)iVar10;
            iVar8 = iVar8 + -1;
            psVar9 = psVar9 + 1;
            iVar5 = iVar5 + 4;
          } while (iVar8 != 0);
        }
        else {
          iVar3 = lookup_1d((map1d *)cal_2189c,iVar3);
          uVar6 = (undefined2)iVar3;
        }
      }
      else {
        iVar3 = lookup_1d((map1d *)cal_21864,iVar3);
        uVar6 = (undefined2)iVar3;
      }
      DAT_ffff4cbc = uVar6;
    }
  }
  DAT_ffff4d46 = 0;
  DAT_ffff4cb8 = 0x7fff;
  DAT_ffff4d5c = 0;
  iVar3 = clamp((int)driver_load_request_value + (int)DAT_ffff582c,0,(int)cal_0ef88);
  DAT_ffff4cd8 = (short)iVar3;
  if (DAT_ffff71bd == '\0') {
    DAT_ffff4cda = idle_control_load_inf;
  }
  else {
    iVar3 = (int)DAT_ffff4d5a;
    iVar4 = (int)DAT_ffff4d52;
    if (cal_0f05e < iVar4) {
      if (iVar4 < cal_0f07a) {
        iVar10 = 1;
        if (cal_0f060 < iVar4) {
          iVar5 = 2;
          do {
            psVar9 = (short *)((int)&cal_0f060 + iVar5);
            iVar10 = iVar10 + 1;
            iVar5 = iVar5 + 2;
          } while (*psVar9 < iVar4);
        }
        iVar5 = lookup_1d(*(map1d **)(&DAT_000218b8 + iVar10 * 4),iVar3);
        iVar3 = lookup_1d((map1d *)(&cal_218bc)[iVar10],iVar3);
        iVar3 = interpolate((int)(&cal_0f05c)[iVar10],iVar5,(int)(&cal_0f05e)[iVar10],iVar3,iVar4);
        DAT_ffff4cda = (short)iVar3;
      }
      else {
        iVar3 = lookup_1d((map1d *)cal_218f4,iVar3);
        DAT_ffff4cda = (short)iVar3;
      }
    }
    else {
      iVar3 = lookup_1d((map1d *)cal_218bc,iVar3);
      DAT_ffff4cda = (short)iVar3;
    }
  }
  iVar3 = clamp_0_32767((int)DAT_ffff4cd8 - (int)DAT_ffff4cda);
  DAT_ffff4cdc = (short)iVar3;
  if (DAT_ffff71cc == '\0') {
    sVar7 = cal_0ebda;
  }
  else {
    sVar7 = cal_0ebd8;
  }
  DAT_ffff71cc = sVar7 <= vehicle_speed;
  if ((bool)DAT_ffff71cc) {
    DAT_ffff71cb = '\x01';
    iVar3 = lookup_1d(&map1d_0ea88,(int)engine_rpm);
    DAT_ffff4cf4 = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0ead0,(int)engine_rpm);
    DAT_ffff4cf6 = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0eb18,(int)coolant_temp_inf);
    DAT_ffff4cfc = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0eb60,(int)engine_rpm);
    map = &map1d_0eba8;
    DAT_ffff4cf8 = (short)iVar3;
  }
  else {
    DAT_ffff71cb = '\0';
    iVar3 = lookup_1d(&map1d_0eaac,(int)engine_rpm);
    DAT_ffff4cf4 = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0eaf4,(int)engine_rpm);
    DAT_ffff4cf6 = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0eb3c,(int)coolant_temp_inf);
    DAT_ffff4cfc = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0eb84,(int)engine_rpm);
    DAT_ffff4cf8 = (short)iVar3;
    map = &map1d_0ebcc;
  }
  iVar3 = lookup_1d(map,(int)engine_rpm);
  DAT_ffff4cfa = (short)iVar3;
  uVar11 = (int)DAT_ffff4cfc * (int)DAT_ffff4cf4;
  if ((int)uVar11 < 0) {
    uVar11 = uVar11 + 0x3ff;
  }
  iVar3 = clamp_0_32767(((int)((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff) >> 2) +
                        (int)DAT_ffff4cde);
  DAT_ffff4cf0 = (short)iVar3;
  uVar11 = (int)DAT_ffff4cfc * (int)DAT_ffff4cf6;
  if ((int)uVar11 < 0) {
    uVar11 = uVar11 + 0x3ff;
  }
  iVar3 = clamp_0_32767(((int)((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff) >> 2) +
                        (int)DAT_ffff4cde);
  DAT_ffff4cf2 = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0ea60,(int)DAT_ffff4cf0);
  iVar4 = lookup_1d(&map1d_0ea54,(int)DAT_ffff4cf0);
  iVar3 = iVar3 * (0x10000 - (uint)DAT_ffffa8b6) + iVar4 * (uint)DAT_ffffa8b6;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xffff;
  }
  DAT_ffff4cfe = (short)((uint)iVar3 >> 0x10);
  iVar3 = lookup_1d(&map1d_0ea60,(int)DAT_ffff4cf2);
  iVar4 = lookup_1d(&map1d_0ea54,(int)DAT_ffff4cf2);
  iVar3 = iVar3 * (0x10000 - (uint)DAT_ffffa8b6) + iVar4 * (uint)DAT_ffffa8b6;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0xffff;
  }
  DAT_ffff4d00 = (short)((uint)iVar3 >> 0x10);
  iVar3 = clamp_0_32767((int)DAT_ffff4cfe - (int)idle_control_load_inf);
  DAT_ffff4cec = (short)iVar3;
  if ((int)DAT_ffff4cdc < (int)DAT_ffff4cea) {
    iVar3 = clamp_0_32767((int)DAT_ffff4d00 - (int)idle_control_load_inf);
    DAT_ffff4cee = (short)iVar3;
    iVar3 = (int)DAT_ffff4cee;
    if (DAT_ffff71cb == '\0' || DAT_ffff71ee == '\0') {
      if (DAT_ffff7c18 == 0) {
        if (iVar3 < DAT_ffff4cea) {
          iVar3 = (int)DAT_ffff4cec;
          DAT_ffff4ce8 = DAT_ffff4cf8;
        }
        else {
          DAT_ffff4ce8 = DAT_ffff4cfa;
        }
        uVar11 = DAT_ffff4ce8 * iVar3;
        if ((int)uVar11 < 0) {
          uVar11 = uVar11 + 0x3ff;
        }
        iVar3 = clamp((int)((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff) >> 2,
                      (int)cal_0ea6c,0x7fff);
        DAT_ffff4ce6 = (short)iVar3;
        DAT_ffff7c18 = cal_0ea6e;
        iVar3 = clamp_0_32767((int)DAT_ffff4cea - (int)DAT_ffff4ce6);
        DAT_ffff4cea = (short)iVar3;
      }
    }
    else {
      DAT_ffff7c18 = 0;
      DAT_ffff4cea = 0;
    }
  }
  else {
    DAT_ffff7c18 = 0;
    iVar3 = min_s((int)DAT_ffff4cdc,(int)DAT_ffff4cec);
    DAT_ffff4cea = (short)iVar3;
  }
  DAT_ffff4d4e = DAT_ffff4cea;
  if (DAT_ffff4cea <= DAT_ffff4cdc) {
    DAT_ffff4d4e = DAT_ffff4cdc;
  }
  if (DAT_ffff6f50 == '\0') {
    uVar11 = lowpass_u16(DAT_ffff4d18,(ushort *)&DAT_ffff4d1c,DAT_ffff48ae,cal_0ec3e);
    DAT_ffff4d18 = (ushort)uVar11;
    if (DAT_ffff71d0 < cal_0ebe4) {
      DAT_ffff71d0 = DAT_ffff71d0 + 1;
    }
    else {
      DAT_ffff71d0 = 0;
      iVar3 = sat_s16((uVar11 & 0xffff) - (uint)DAT_ffff4d1a);
      DAT_ffff4d0c = (short)iVar3;
      iVar3 = sat_s16((uint)DAT_ffff4d18 - (uint)(ushort)cal_0ec40);
      DAT_ffff4d0e = (short)iVar3;
      DAT_ffff4d1a = DAT_ffff4d18;
      if (((DAT_ffff71cf == '\0') && (vehicle_speed < cal_0ebe6)) ||
         ((DAT_ffff71cf != '\0' && (vehicle_speed <= cal_0ebe8)))) {
        DAT_ffff71cf = '\0';
        DAT_ffff4d12 = 0;
        DAT_ffff4d08 = cal_0ef88;
        DAT_ffff71ce = 0;
      }
      else {
        DAT_ffff71cf = '\x01';
        iVar3 = lookup_1d(&map1d_0ec44,(int)engine_rpm);
        DAT_ffff4d0a = (short)iVar3;
        iVar3 = lookup_1d(&map1d_0ec68,(int)DAT_ffff4d0e);
        DAT_ffff4d16 = (short)iVar3;
        iVar3 = lookup_1d(&map1d_0ec5c,(int)DAT_ffff4d0e);
        DAT_ffff4d14 = (short)iVar3;
        iVar3 = clamp((int)DAT_ffff4d12 + (int)DAT_ffff4d14,(int)cal_0ec0c,(int)cal_0ec0a);
        iVar4 = lookup_1d(&map1d_0ec50,(int)DAT_ffff4d0c);
        DAT_ffff4d10 = (short)iVar4;
        iVar4 = (int)DAT_ffff4d0a + (int)DAT_ffff4d16 + iVar3 + (int)DAT_ffff4d10;
        if (iVar4 < DAT_ffff4d4e) {
          DAT_ffff4d12 = (short)iVar3;
          iVar3 = clamp_0_32767(iVar4);
          DAT_ffff4d08 = (short)iVar3;
          DAT_ffff71ce = 1;
        }
        else {
          DAT_ffff4d08 = cal_0ef88;
          DAT_ffff71ce = 0;
        }
      }
    }
  }
  else {
    DAT_ffff71cf = '\0';
    DAT_ffff4d12 = 0;
    DAT_ffff4d08 = cal_0ef88;
    DAT_ffff71ce = 0;
  }
  bVar2 = false;
  if (DAT_ffff720a == '\0') {
    if (DAT_ffff71cd == '\0') {
      iVar3 = min_s((int)cal_0ebde + (int)DAT_ffff4d06,(int)cal_0ef88);
      DAT_ffff4d06 = (short)iVar3;
    }
    else if (DAT_ffff70ca == '\0') {
      DAT_ffff71cd = '\0';
    }
    else {
      bVar2 = true;
    }
  }
  else {
    DAT_ffff71cd = '\x01';
    bVar2 = true;
  }
  if (bVar2) {
    if (DAT_ffff4d02 == 0) {
      DAT_ffff4d02 = cal_0ebdc;
      uVar11 = (uint)(ushort)cal_0ebe2 * (int)DAT_ffff4d44;
      if ((int)uVar11 < 0) {
        uVar11 = uVar11 + 0x7fff;
      }
      uVar1 = (uVar11 & 0x7fffffff) >> 0xf;
      if ((int)cal_0ebe0 < (int)((uint)((uVar11 & 0x80000000) != 0) * -0x10000 | uVar1)) {
        DAT_ffff4d06 = (short)uVar1;
      }
      else {
        DAT_ffff4d06 = 0;
      }
    }
    else {
      DAT_ffff4d02 = DAT_ffff4d02 + -1;
    }
  }
  if (DAT_ffff4d08 < DAT_ffff4d06) {
    DAT_ffff4d04 = DAT_ffff4d08;
  }
  else {
    DAT_ffff4d04 = DAT_ffff4d06;
  }
  sVar7 = 0;
  if ((DAT_ffff6ddc & DAT_ffff71c0 & DAT_ffff71bf == '\0') == 0) {
    iVar3 = min_s((int)DAT_ffff4d4e,(int)DAT_ffff4d04);
    sVar7 = (short)iVar3;
  }
  bVar2 = false;
  if ((DAT_ffff6de5 == '\0' & DAT_ffff71c1 & DAT_ffff6e3c == '\0') == 0) {
    if ((int)DAT_ffff4d4a == (int)cal_0f054) {
      DAT_ffff4d48 = cal_0f056;
      DAT_ffff71d6 = 0;
      bVar2 = true;
    }
    else if (DAT_ffff4d48 == 0) {
      iStack_3c = (int)DAT_ffff4d4a - (int)cal_0f058;
      DAT_ffff4d48 = cal_0f056;
    }
    else {
      DAT_ffff4d48 = DAT_ffff4d48 + -1;
      bVar2 = true;
    }
  }
  else {
    iStack_3c = (int)DAT_ffff4698 + (int)cal_0f05a;
    DAT_ffff71d6 = 1;
    DAT_ffff4d48 = cal_0f056;
  }
  DAT_ffff4d44 = sVar7;
  if (!bVar2) {
    iVar3 = clamp(iStack_3c,(int)cal_0f054,(int)cal_0f05c);
    DAT_ffff4d4a = (short)iVar3;
  }
  if (DAT_ffff71d3 == '\0') {
    sVar7 = cal_0ef8e;
  }
  else {
    sVar7 = cal_0ef90;
  }
  DAT_ffff71d3 = sVar7 < vehicle_speed;
  sVar7 = cal_0ef8a;
  if (DAT_ffff71d4 != '\0') {
    sVar7 = cal_0ef8c;
  }
  DAT_ffff71d4 = sVar7 <= engine_rpm;
  if (((DAT_ffff71d5 != '\0' || DAT_ffff70d4 != '\0') ||
      (((DAT_ffff6fed == '\0' && ((bool)DAT_ffff71d3)) || ((bool)DAT_ffff71d4)))) ||
     (DAT_ffff4d22 == 0)) {
    DAT_ffff4d3a = 0x7fff;
  }
  else {
    iVar3 = lookup_1d(&map1d_0f01c,(int)engine_rpm);
    DAT_ffff4d3c = (short)iVar3;
    iVar3 = lookup_2d(&map2d_0f040,(int)engine_rpm,(int)baro_pressure_inf);
    DAT_ffff4d40 = (ushort)iVar3;
    iVar3 = lookup_1d(&map1d_0f034,(int)coolant_temp_inf);
    DAT_ffff4d42 = (ushort)iVar3;
    uVar11 = lookup_1d(&map1d_0f028,(uint)DAT_ffffa8c8);
    DAT_ffff4d3e = (undefined2)uVar11;
    iVar3 = mul_div_s32((int)DAT_ffff4d3c * (uint)DAT_ffff4d40,
                        (uVar11 & 0xffff) * (uint)DAT_ffff4d42 >> 2,0x40000000);
    if (idle_control_load_inf < iVar3) {
      iVar3 = clamp_0_32767(iVar3);
      DAT_ffff4d3a = (short)iVar3;
    }
    else {
      DAT_ffff4d3a = 0x7fff;
    }
  }
  iVar3 = (int)DAT_ffff4d3a;
  if ((int)DAT_ffff55c4 <= (int)DAT_ffff4d3a) {
    iVar3 = (int)DAT_ffff55c4;
  }
  if (cal_0ef88 < iVar3) {
    iVar3 = (int)cal_0ef88;
  }
  iVar3 = max_s(iVar3,(int)DAT_ffff4d4a);
  DAT_ffff4d38 = (short)iVar3;
  iVar3 = mul_div_s32((int)baro_pressure_inf,(int)&PTR_DAT_00008000,(int)cal_10f2c);
  if (DAT_ffff5732 + 0xaac == 0) {
    iVar4 = 0x5d30000;
  }
  else {
    iVar4 = 0x5d30000 / (DAT_ffff5732 + 0xaac);
  }
  iVar3 = mul_div_s32(iVar3,iVar4,(int)&PTR_DAT_00008000);
  uVar11 = sat_u16(iVar3);
  DAT_ffff4d36 = (undefined2)uVar11;
  iVar3 = clamp((int)DAT_ffff4d44 + (int)idle_control_load_inf,(int)DAT_ffff4d4a,(int)DAT_ffff4d38);
  DAT_ffff4d4c = (short)iVar3;
  DAT_ffff71d7 = (int)DAT_ffff4d4c == (int)DAT_ffff4d4a;
  if (fuel_cut_transition == 4) {
    DAT_ffff71d2 = '\x01';
    DAT_ffff4d2c = 0;
    iVar3 = (int)idle_control_load_inf;
  }
  else if (DAT_ffff7153 == '\0') {
    if (DAT_ffff7904 == '\0') {
      iVar3 = (int)DAT_ffff4d4c;
      if (DAT_ffff71d2 != '\0') {
        iVar3 = lookup_1d(&map1d_0ef70,(int)pedal_or_cruise_load_value);
        DAT_ffff4d2e = (short)iVar3;
        uVar11 = lookup_1d(&map1d_0ef7c,(int)DAT_ffff4d2c);
        DAT_ffff4d34 = (undefined2)uVar11;
        uVar11 = (int)DAT_ffff4d2e * (uVar11 & 0xffff);
        if ((int)uVar11 < 0) {
          uVar11 = uVar11 + 0xff;
        }
        iVar3 = clamp_0_32767((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff);
        DAT_ffff4d30 = (short)iVar3;
        iVar3 = (int)DAT_ffff4d32 + (int)DAT_ffff4d30;
        if ((int)DAT_ffff4d4c <= (int)DAT_ffff4d32 + (int)DAT_ffff4d30) {
          DAT_ffff71d2 = '\0';
          iVar3 = (int)DAT_ffff4d4c;
        }
      }
    }
    else {
      if (DAT_ffff4d2c < 0x7fff) {
        DAT_ffff4d2c = DAT_ffff4d2c + 1;
      }
      iVar3 = (int)idle_control_load_inf;
    }
  }
  else {
    DAT_ffff4d2c = 0;
    iVar3 = (int)idle_control_load_inf;
  }
  if (DAT_ffff71bf == '\0') {
    iVar3 = clamp(iVar3,(int)DAT_ffff4d4a,(int)DAT_ffff4d38);
    DAT_ffff4d32 = (short)iVar3;
  }
  else {
    DAT_ffff4d32 = cal_0ef4e;
  }
  return;
}

/* ---- pedal_load_scale at 0x5ab84, called by: pedal_or_cruise_load */
/* [verified]  */

void pedal_load_scale(void)

{
  int iVar1;
  int lo;
  
  DAT_ffff4cca = pedal_load;
  if (DAT_ffff71c0 == '\0') {
    if (DAT_ffff6d65 == '\0') {
      if (DAT_ffff71c7 == '\0') {
        DAT_ffff4ccc = vehicle_speed;
        DAT_ffff7c14 = cal_0e780;
        DAT_ffff71c7 = '\x01';
      }
      else if (DAT_ffff7c14 == 0) {
        iVar1 = (int)DAT_ffff4ccc;
        lo = (int)vehicle_speed;
        if (lo < iVar1) {
          iVar1 = clamp(iVar1 - cal_0e5a4,lo,0x7fff);
          DAT_ffff4ccc = (short)iVar1;
        }
        else {
          iVar1 = min_s(iVar1 + cal_0e5a6,lo);
          DAT_ffff4ccc = (short)iVar1;
        }
        DAT_ffff7c14 = cal_0e780;
      }
      DAT_ffff4cc6 = engine_rpm;
      pedal_to_load_maps();
      iVar1 = lookup_2d((map2d *)&map_pedal_to_load,(int)DAT_ffff4cce,(int)DAT_ffff4cc6);
      pedal_load = (short)iVar1;
    }
    else {
      iVar1 = lookup_1d(&map1d_0e7d4,(int)pedal_torque_path);
      pedal_load = (short)iVar1;
    }
  }
  else {
    DAT_ffff4ccc = cal_0e782;
    DAT_ffff4cc6 = cal_0e5a8;
    pedal_to_load_maps();
    iVar1 = lookup_2d((map2d *)&map_pedal_to_load,(int)DAT_ffff4cce,(int)DAT_ffff4cc6);
    pedal_load = (short)iVar1;
  }
  return;
}

/* ---- pedal_to_load_maps at 0x5ac46, called by: pedal_load_scale */
/* [verified] two pedal maps indexed by pedal and speed */

void pedal_to_load_maps(void)

{
  int iVar1;
  uint uVar2;
  undefined *x;
  char cVar3;
  uint uVar4;
  
  iVar1 = lookup_2d(&map_pedal_a,(int)pedal_torque_path,(int)DAT_ffff4ccc);
  DAT_ffff4cd0 = (short)iVar1;
  iVar1 = lookup_2d(&map_pedal_b,(int)pedal_torque_path,(int)DAT_ffff4ccc);
  DAT_ffff4cd2 = (short)iVar1;
  cVar3 = DAT_ffff71c8;
  if (DAT_ffff7758 == '\0') {
    if (DAT_ffff7759 == '\0') {
      if (DAT_ffff71c8 == '\0') {
        DAT_ffff4cce = DAT_ffff4cd0;
        DAT_ffff4cd4 = 0x8000;
        return;
      }
    }
    else {
      cVar3 = '\x02';
    }
    x = (undefined *)((uint)DAT_ffff4cd4 + (uint)(ushort)cal_0e8f8);
    if ((undefined *)0x7fff < x) {
      cVar3 = '\0';
    }
  }
  else {
    if (DAT_ffff7759 == '\0') {
      cVar3 = '\x01';
    }
    else if (DAT_ffff71c8 == '\0') {
      DAT_ffff4cce = DAT_ffff4cd2;
      DAT_ffff4cd4 = 0;
      return;
    }
    x = (undefined *)((uint)DAT_ffff4cd4 - (uint)(ushort)cal_0e8fa);
    if ((int)x < 1) {
      cVar3 = '\0';
    }
  }
  uVar2 = clamp((int)x,0,(int)&PTR_DAT_00008000);
  DAT_ffff4cd4 = (ushort)uVar2;
  uVar4 = (int)DAT_ffff4cd2 * ((int)&PTR_DAT_00008000 - (uVar2 & 0xffff));
  if ((int)uVar4 < 0) {
    uVar4 = uVar4 + 0x7fff;
  }
  uVar2 = (int)DAT_ffff4cd0 * (uVar2 & 0xffff);
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 + 0x7fff;
  }
  iVar1 = clamp_0_32767(((uint)((uVar4 & 0x80000000) != 0) * -0x10000 | (uVar4 & 0x7fffffff) >> 0xf)
                        + ((uint)((uVar2 & 0x80000000) != 0) * -0x10000 |
                          (uVar2 & 0x7fffffff) >> 0xf));
  DAT_ffff4cce = (short)iVar1;
  DAT_ffff71c8 = cVar3;
  return;
}

/* ---- driver_load_request at 0x5aeda, called by: pedal_or_cruise_load */
/* [verified] writes FFFF4D1E, blend with the idle-control load */

void driver_load_request(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  
  DAT_ffff4d24 = DAT_ffff4d22;
  if (DAT_ffff7758 == '\0') {
    DAT_ffff4d28 = cal_0ef88;
  }
  else {
    iVar1 = lookup_2d(&map2d_0ef30,(int)pedal_or_cruise_load_value,(int)engine_rpm);
    DAT_ffff4d28 = (short)iVar1;
  }
  if (DAT_ffff7758 == DAT_ffff7759) {
    cVar3 = DAT_ffff71d1;
    if (DAT_ffff71d1 == '\0') {
      DAT_ffff4d2a = DAT_ffff4d28;
      goto LAB_0005af7c;
    }
  }
  else {
    cVar3 = '\x01';
  }
  iVar2 = (int)DAT_ffff4d28;
  iVar1 = (int)DAT_ffff4d2a;
  if (iVar2 < iVar1) {
    if (iVar1 - cal_0ed2c <= iVar2) {
      cVar3 = '\0';
    }
    iVar1 = max_s(iVar1 - cal_0ed2c,iVar2);
    DAT_ffff4d2a = (short)iVar1;
  }
  else if (iVar1 + cal_0ed2e < iVar2) {
    DAT_ffff4d2a = (short)(iVar1 + cal_0ed2e);
  }
  else {
    cVar3 = '\0';
    DAT_ffff4d2a = DAT_ffff4d28;
  }
LAB_0005af7c:
  DAT_ffff71d1 = cVar3;
  iVar1 = min_s((int)pedal_or_cruise_load_value,(int)DAT_ffff4d2a);
  DAT_ffff4d26 = (short)iVar1;
  iVar1 = lookup_2d(&map2d_0ed18,(int)(short)iVar1,(int)idle_control_load_inf);
  if (DAT_ffff71c0 != '\0') {
    iVar2 = lookup_1d(&map1d_0ed0c,(int)vehicle_speed);
    DAT_ffff4d20 = (short)iVar2;
    iVar1 = min_s(iVar1,(int)(short)iVar2);
  }
  driver_load_request_value = (short)iVar1;
  iVar1 = clamp_0_32767((int)driver_load_request_value - (int)idle_control_load_inf);
  DAT_ffff4d22 = (short)iVar1;
  return;
}

/* ---- valve_pause_permit at 0x713e8, called by: FUN_00079cdc */
/* [verified] writes FFFF74BE */

void valve_pause_permit(void)

{
  if ((cylinder_idle_possible != 0) && (fuel_cut_state == 0)) {
    ev_inhibit_valve_pause = 1;
    return;
  }
  if (DAT_ffff71ee == '\0') {
    ev_inhibit_valve_pause = 0;
  }
  else if ((((DAT_ffffb0b8 == '\0') && (cal_15cf0 < coolant_temp_inf)) && (cal_16036 <= engine_rpm))
          || ((((DAT_ffff7271 & DAT_ffff7276 == '\0') != 0 ||
               ((DAT_ffff7652 & DAT_ffff7653 == '\0') != 0)) ||
              (((DAT_ffff71a9 & DAT_ffff71ab == '\0') != 0 ||
               ((DAT_ffff735f & DAT_ffff735a == '\0') != 0)))))) {
    ev_inhibit_valve_pause = 1;
    return;
  }
  return;
}

/* ---- task_803e6_inf at 0x803e6, called by: ican_task */
/* [inferred] periodic task that runs the EV permit; period unknown */

void task_803e6_inf(void)

{
  short sVar1;
  bool bVar2;
  short sVar4;
  char cVar5;
  uint uVar3;
  int iVar6;
  
  catalyst_temp_model_inf();
  ev_fuel_cut_master_permit();
  FUN_000820e6();
  FUN_0005062e();
  pedal_or_cruise_load();
  FUN_00068b74();
  FUN_000611fc();
  FUN_00079cdc();
  FUN_00056064();
  FUN_0007ece0();
  FUN_0007ed52();
  FUN_0007ef5a();
  FUN_0007f12e();
  FUN_0007ee60();
  FUN_0007ee10();
  FUN_0007f078();
  FUN_0007f122();
  DAT_ffff77d6 = 0x3f;
  DAT_ffff77d5 = 0;
  FUN_0007eaa2();
  FUN_0007ef66();
  FUN_0007ee94();
  DAT_ffff77c4 = 0x3f;
  DAT_ffff77c3 = 0;
  DAT_ffff77dc = 0x3f;
  DAT_ffff77db = 0;
  DAT_ffff77aa = 0x3f;
  DAT_ffff77a9 = 0;
  FUN_0007ead2();
  FUN_0007ec7c();
  cVar5 = DAT_ffff77ad;
  bVar2 = false;
  if (DAT_ffff77b0 == '\0') {
    sVar4 = cal_16b32;
  }
  else {
    sVar4 = cal_16b34;
  }
  DAT_ffff77b0 = sVar4 <= vehicle_speed;
  sVar4 = cal_16b2a;
  if (DAT_ffff77b1 != '\0') {
    sVar4 = cal_16b2c;
  }
  DAT_ffff77b1 = sVar4 < engine_rpm;
  if (DAT_ffff77b2 == '\0') {
    sVar4 = cal_16b2e;
  }
  else {
    sVar4 = cal_16b30;
  }
  DAT_ffff77b2 = sVar4 <= engine_rpm;
  DAT_ffff77ae = DAT_ffff77ad;
  DAT_ffff77ad = DAT_ffff7ab4;
  if (DAT_ffff7ac0 == '\0' || DAT_ffff7ab4 == '\0') {
    bVar2 = true;
  }
  else if (cVar5 == '\0') {
    DAT_ffffb2d5 = '\0';
    DAT_ffffb2d4 = '\0';
    bVar2 = true;
  }
  else if (((((DAT_ffffb2d4 != '\0' || DAT_ffff70ca != '\0') || !(bool)DAT_ffff77b0) ||
            (bool)DAT_ffff77b1) || !(bool)DAT_ffff77b2) || (coolant_temp_inf < cal_16b3c)) {
    bVar2 = true;
  }
  else if ((DAT_ffffb2d5 == '\0') && (DAT_ffff7d20 != 0)) {
    DAT_ffff77af = 1;
    if (((DAT_ffff7156 == '\0') || (cal_16b36 < DAT_ffff48b4)) ||
       (cal_16b36 < intake_minus_baro_inf)) {
      DAT_ffff7d1e = cal_16b38;
      DAT_ffffb2d5 = '\0';
    }
    else {
      DAT_ffffb2d5 = DAT_ffff7d1e == 0;
    }
  }
  else {
    DAT_ffff77af = 0;
    DAT_ffffb2d4 = '\x01';
    DAT_ffff7d1e = cal_16b38;
  }
  if (bVar2) {
    DAT_ffff7d20 = cal_16b3a;
    DAT_ffff77af = 0;
    DAT_ffff7d1e = cal_16b38;
  }
  iVar6 = 0;
  if (DAT_ffff77b6 == '\0') {
    if (DAT_ffff77bd == '\0' || select_torque_start == 0) {
      iVar6 = 1;
      DAT_ffff7d22 = cal_16b3e;
    }
    else if (DAT_ffff7d22 == 0) {
      if (DAT_ffff77b4 == '\0') {
        if (DAT_ffff77b5 == '\0') {
          if (DAT_ffff77b3 == '\0') {
            if (DAT_ffff5686 == 3) {
              DAT_ffff7d22 = cal_16b40;
              DAT_ffff77ba = 1;
              DAT_ffff77b3 = '\x01';
              DAT_ffff77b5 = '\0';
              DAT_ffff77b4 = '\0';
            }
            else {
              DAT_ffff77ba = 2;
            }
          }
          else if (DAT_ffff5686 == 1) {
            DAT_ffff7d22 = cal_16b42;
            DAT_ffff77ba = 1;
            DAT_ffff77b3 = '\0';
            DAT_ffff77b5 = '\x01';
            DAT_ffff77b4 = '\0';
          }
          else {
            DAT_ffff77ba = 3;
          }
        }
        else if (DAT_ffff5686 == 0) {
          DAT_ffff7d22 = cal_16b44;
          DAT_ffff77ba = 1;
          DAT_ffff77b3 = '\0';
          DAT_ffff77b5 = '\0';
          DAT_ffff77b4 = '\x01';
        }
        else {
          DAT_ffff77ba = 4;
        }
        iVar6 = 2;
      }
      else if (DAT_ffff5686 == 0) {
        DAT_ffff77ba = 5;
        DAT_ffff7d24 = 0;
        DAT_ffff77b8 = 1;
        DAT_ffff77b7 = 1;
      }
      else {
        iVar6 = 1;
      }
    }
    else {
      DAT_ffff77ba = 1;
      iVar6 = 2;
    }
    if (iVar6 == 1) {
      DAT_ffff77ba = 0;
      DAT_ffff77b3 = '\0';
      DAT_ffff77b5 = '\0';
      DAT_ffff77b4 = '\0';
      if (DAT_ffff77b9 == '\0') {
        DAT_ffff77b8 = 0;
        DAT_ffff77b7 = 0;
      }
      else if (DAT_ffff7d24 == 0) {
        DAT_ffff77b8 = 0;
        if (DAT_ffff6e9c == '\0') {
          DAT_ffff77b7 = 1;
        }
        else {
          DAT_ffff77b7 = 0;
          DAT_ffff77b6 = '\x01';
        }
      }
      else {
        DAT_ffff77b8 = 1;
        DAT_ffff77b7 = 1;
      }
    }
    if (iVar6 == 2) {
      DAT_ffff77b9 = '\x01';
      DAT_ffff7d24 = cal_16b46;
      DAT_ffff77b8 = 1;
      DAT_ffff77b7 = 1;
    }
  }
  else {
    DAT_ffff77b8 = 0;
    DAT_ffff77b7 = 0;
  }
  cVar5 = any_flag_in_list(&DAT_00023e9c);
  if (cVar5 == '\0') {
    DAT_ffff77c0 = 0;
    DAT_ffff77bf = 0;
  }
  else {
    DAT_ffff77bf = DAT_ffff7aa9;
    DAT_ffff77c0 = DAT_ffff7aaa;
  }
  if (DAT_ffffb291 == '\0') {
    DAT_ffffb292 = DAT_ffff70c5;
    DAT_ffffb291 = '\x01';
  }
  else if (DAT_ffff775d == '\0') {
    iVar6 = abs_s32(((int)DAT_ffff49ec - (int)DAT_ffff4a78) - (int)DAT_ffffa89a);
    if ((DAT_ffff709a == '\0') || (cal_160fc < iVar6)) {
      DAT_ffff7d16 = cal_160fe;
    }
    else if (DAT_ffff7d16 == 0) {
      if (DAT_ffff5608 != 0xffff) {
        DAT_ffff5608 = DAT_ffff5608 + 1;
      }
      if (DAT_ffffb292 == '\0') {
        if ((ushort)cal_16102 <= DAT_ffff5608) {
          DAT_ffffb292 = '\x01';
          DAT_ffff775d = '\x01';
        }
      }
      else if ((ushort)cal_16100 <= DAT_ffff5608) {
        DAT_ffff775d = '\x01';
      }
    }
  }
  sVar4 = engine_rpm;
  if (DAT_ffff7745 == '\0') {
    sVar1 = cal_160ea;
  }
  else {
    sVar1 = cal_160ec;
  }
  DAT_ffff7745 = sVar1 < engine_rpm;
  if (DAT_ffff7746 == '\0') {
    sVar1 = cal_160e6;
  }
  else {
    sVar1 = cal_160e8;
  }
  DAT_ffff7746 = sVar1 < engine_rpm;
  if (DAT_ffff7871 == '\0') {
    if ((bool)DAT_ffff7746) {
      if (fuel_cut_state == cylinder_idle_state) {
        iVar6 = abs_s16((int)(short)(engine_rpm - DAT_ffff55cc));
        if (cal_160f0 < (short)iVar6) {
          DAT_ffff55ce = 0xffff;
        }
        else {
          iVar6 = abs_s16((int)(short)(sVar4 - DAT_ffff55ca));
          if ((cal_160f2 <= DAT_ffff7df2) || ((short)iVar6 < cal_160ee)) {
            uVar3 = sat_u16((uint)DAT_ffff55ce + (uint)(ushort)cal_160f6);
            DAT_ffff55ce = (ushort)uVar3;
          }
        }
      }
      else {
        DAT_ffff7df2 = 0;
        DAT_ffff55ce = cal_160f4;
      }
      if (DAT_ffff55ce == 0xffff) {
        DAT_ffff55ca = sVar4;
        DAT_ffff55cc = sVar4;
      }
      else {
        uVar3 = lowpass_u16(DAT_ffff55ca,(ushort *)&DAT_ffff55d0,sVar4,DAT_ffff55ce);
        iVar6 = clamp_0_32767(uVar3 & 0xffff);
        DAT_ffff55ca = (short)iVar6;
      }
    }
    else {
      DAT_ffff55ce = 0xffff;
      DAT_ffff55ca = engine_rpm;
      DAT_ffff55cc = engine_rpm;
    }
  }
  else {
    DAT_ffff55ce = 0xffff;
    if ((bool)DAT_ffff7745) {
      DAT_ffff55ca = engine_rpm;
    }
    else {
      DAT_ffff55ca = motor_rpm;
    }
    DAT_ffff55cc = engine_rpm;
  }
  bVar2 = true;
  if ((DAT_ffff6f32 & DAT_ffff77df == '\0') != 0) {
    DAT_ffff568c = DAT_ffff7de0;
    DAT_ffff77df = '\x01';
    if (DAT_ffff6f22 == '\0') {
      if (DAT_ffffad54 < 0x7fff) {
        DAT_ffffad54 = DAT_ffffad54 + 1;
      }
      DAT_ffff77e0 = 1;
      DAT_ffff77e2 = '\x01';
      bVar2 = false;
    }
  }
  if ((bool)(DAT_ffff77e2 == '\0' & bVar2)) {
    if (DAT_ffff77e1 == '\0') {
      if (DAT_ffff70c3 == '\0') {
        DAT_ffff7dfa = 0;
        DAT_ffff5690 = 0x7fff;
        DAT_ffff5692 = 0x7fff;
        bVar2 = false;
      }
      else {
        DAT_ffff77e1 = '\x01';
      }
    }
    if (bVar2) {
      if (DAT_ffff4980 < DAT_ffff5690) {
        DAT_ffff5690 = DAT_ffff4980;
      }
      if (map_minus_baro < DAT_ffff5692) {
        DAT_ffff5692 = map_minus_baro;
      }
      if (DAT_ffff70d4 == '\0') {
        DAT_ffff568e = DAT_ffff7dfa;
        DAT_ffff77e2 = '\x01';
      }
    }
  }
  if (cal_160fa == 0) {
    DAT_ffffb28e = DAT_ffff6ce0 == '\x01';
  }
  else {
    DAT_ffffb28d = DAT_ffff6ce0 == '\x01';
    if (DAT_ffffb28f == '\0' && (bool)DAT_ffffb28d) {
      DAT_ffffb28e = DAT_ffffb28e == '\0';
      DAT_ffffb28f = DAT_ffffb28d;
    }
    else {
      DAT_ffffb28f = DAT_ffffb28d;
    }
  }
  DAT_ffff7759 = DAT_ffff7758;
  if (DAT_ffff6ce0 == '\x7f') {
    DAT_ffff775a = 0;
    DAT_ffff7758 = 0;
  }
  else if (DAT_ffffb28e == '\0') {
    DAT_ffff7758 = 0;
    DAT_ffff775a = 1;
  }
  else {
    DAT_ffff7758 = 1;
    DAT_ffff775a = 2;
  }
  return;
}

/* ---- crank_start_flags_inf at 0x80b04, called by: FUN_0004e18c */
void crank_start_flags_inf(void)

{
  crank_start_flags_inf();
  return;
}

/* ---- ima_torque_limits at 0x8219c, called by: ima_manager */
/* [verified] assist ceiling and regen floor: min/max of own maps, 0x261 and 0x141 */

void ima_torque_limits(void)

{
  ulonglong uVar1;
  bool bVar2;
  bool bVar3;
  short new;
  short sVar6;
  int iVar4;
  int iVar5;
  map1d *pmVar7;
  undefined2 *puVar8;
  uint uVar9;
  
  sVar6 = DAT_ffff5708;
  engine_rpm_ima_inf = engine_rpm;
  DAT_ffff7805 = DAT_ffff7804;
  if ((DAT_ffff6fed == '\0') || (DAT_ffff7804 = 0, DAT_ffff6b37 != '\0' || DAT_ffff6b36 != '\0')) {
    DAT_ffff7804 = 1;
  }
  DAT_ffff7811 = 0;
  if ((DAT_ffff79f9 == '\0') || (DAT_ffff5a9a <= pedal_load)) {
    if (pedal_pressed == 0) {
      if (cal_pedal_pressed_threshold <= pedal_torque_path) {
        pedal_pressed = 1;
      }
    }
    else if (pedal_torque_path == 0) {
      pedal_pressed = 0;
    }
  }
  else if (pedal_pressed == 0) {
    if (cal_16f74 <= DAT_ffff5a9a) {
      pedal_pressed = 1;
    }
  }
  else if (DAT_ffff5a9a < cal_16f76) {
    pedal_pressed = 0;
  }
  if (DAT_ffff7803 == '\0') {
    if (cal_pedal_pressed_threshold <= pedal_torque_path) {
      DAT_ffff7803 = '\x01';
    }
  }
  else if (pedal_torque_path == 0) {
    DAT_ffff7803 = '\0';
  }
  DAT_ffff7815 = DAT_ffff7814;
  bVar2 = DAT_ffff7814 != '\0';
  DAT_ffff7814 = DAT_ffff70d4;
  if ((bVar2) && (DAT_ffff70d4 == '\0')) {
    DAT_ffff7dfc = 0;
  }
  DAT_ffff7809 = DAT_ffff70cd != '\0';
  DAT_ffff7808 = DAT_ffff7807;
  DAT_ffff7807 = fuel_cut_reported;
  DAT_ffff570a = DAT_ffff5708;
  DAT_ffff5708 = soc;
  DAT_ffff570c = soc - sVar6;
  bVar2 = DAT_ffff7806 == '\0';
  DAT_ffff7806 = '\x01';
  if ((bVar2) && ((DAT_ffff6d86 == '\0' || ((soc != 0 && (sVar6 == 0)))))) {
    DAT_ffff7806 = '\0';
  }
  if (DAT_ffff780d == '\0') {
    sVar6 = cal_16f82;
  }
  else {
    sVar6 = cal_16f84;
  }
  DAT_ffff780d = sVar6 <= soc;
  if ((bool)DAT_ffff780d) {
    iVar4 = clamp_0_32767((int)DAT_ffff5730);
    DAT_ffff570e = (short)iVar4;
    DAT_ffff780b = false;
    DAT_ffff7f12 = cal_16f86;
  }
  else {
    if (DAT_ffff786f == '\0') {
      iVar4 = clamp_0_32767((int)DAT_ffff5730);
      DAT_ffff570e = (short)iVar4;
    }
    else if (DAT_ffff7871 == '\0' && DAT_ffff786e == '\0') {
      if (DAT_ffff780c == '\0') {
        DAT_ffff570e = cal_16f80;
        DAT_ffff780c = '\x01';
      }
    }
    else {
      DAT_ffff780c = '\x01';
      iVar4 = clamp_0_32767((int)DAT_ffff5730);
      DAT_ffff570e = (short)iVar4;
    }
    if (cal_16f7a == 1) {
      uVar1 = (longlong)((int)DAT_ffff4b34 * (int)DAT_ffff4980) * 0x68db8bad;
      uVar9 = (uint)((uVar1 & 0x8000000000000000) != 0) * -2;
      iVar4 = ((uVar9 | (uVar1 & 0x4000000000000000) != 0) << 0x10 |
              ((uint)(uVar1 >> 0x20) & 0x3fffffff) >> 0xe) + (uint)((uVar9 & 0x8000) != 0);
    }
    else {
      iVar4 = (int)DAT_ffff572c;
    }
    iVar4 = clamp_0_32767(iVar4 + DAT_ffff570e);
    DAT_ffff5710 = (short)iVar4;
    if (DAT_ffff780e == '\0') {
      sVar6 = cal_16f7c;
    }
    else {
      sVar6 = cal_16f7e;
    }
    DAT_ffff780e = sVar6 <= DAT_ffff5710;
    if ((bool)DAT_ffff780e) {
      DAT_ffff780b = DAT_ffff7f12 == 0;
    }
    else {
      DAT_ffff780b = false;
      DAT_ffff7f12 = cal_16f86;
    }
  }
  if ((DAT_ffff793b == '\0') || (DAT_ffff5940 < 1)) {
    iVar4 = lookup_1d(&map1d_16fcc,(int)engine_rpm);
    DAT_ffff5726 = (ushort)iVar4;
  }
  else {
    iVar4 = lookup_1d(&map1d_16fc0,(int)engine_rpm);
    DAT_ffff5726 = (ushort)iVar4;
  }
  iVar5 = lowpass_q16(battery_power_filtered * 0x100 + (int)(short)DAT_ffff5728,(int)battery_power,
                      DAT_ffff5726);
  iVar4 = iVar5;
  if (iVar5 < 0) {
    iVar4 = iVar5 + 0xff;
  }
  battery_power_filtered = (short)((uint)iVar4 >> 8);
  if (iVar5 < 0) {
    DAT_ffff5728 = ~(~(ushort)iVar5 + 1 & 0xff) + 1;
  }
  else {
    DAT_ffff5728 = (ushort)iVar5 & 0xff;
  }
  if ((DAT_ffff793b == '\0') || (DAT_ffff5940 < 1)) {
    pmVar7 = &map1d_17008;
  }
  else {
    pmVar7 = &map1d_16ffc;
  }
  iVar4 = lookup_1d(pmVar7,(int)engine_rpm);
  DAT_ffff572e = (ushort)iVar4;
  iVar4 = lowpass_s16(DAT_ffff572c,(uint *)&DAT_ffff43a8,accessory_power,DAT_ffff572e);
  iVar4 = clamp((int)(short)iVar4,(int)cal_16fe2,(int)cal_16fe4);
  DAT_ffff572c = (short)iVar4;
  DAT_ffff5730 = 0;
  iVar4 = sat_s16((int)DAT_ffff572c);
  accessory_power_filtered = (short)iVar4;
  iVar4 = lowpass_s16(DAT_ffff5736,(uint *)&DAT_ffff43bc,motor_torque_actual,cal_17ed8);
  DAT_ffff5736 = (short)iVar4;
  iVar4 = sat_s16((int)motor_torque_actual - (int)(&DAT_ffff43ac)[cal_17ed6 + -1]);
  DAT_ffff5734 = (undefined2)iVar4;
  iVar4 = 3;
  puVar8 = &DAT_ffff43b6;
  do {
    iVar4 = iVar4 + -1;
    puVar8[2] = puVar8[1];
    puVar8[1] = *puVar8;
    puVar8 = puVar8 + -2;
  } while (iVar4 != 0);
  DAT_ffff43ae = DAT_ffff43ac;
  DAT_ffff43ac = motor_torque_actual;
  iVar4 = lookup_1d(&map_assist_power_vs_motor_rpm,(int)motor_rpm);
  iVar5 = lookup_1d(&map_regen_power_vs_motor_rpm,(int)motor_rpm);
  assist_map_torque = power_to_torque((int)(short)iVar4,(int)motor_rpm,(int)cal_torque_cap_max,0);
  regen_map_torque = power_to_torque((int)(short)iVar5,(int)motor_rpm,0,(int)cal_torque_cap_min);
  assist_ceiling = assist_map_torque;
  if (torque_max_261 < assist_map_torque) {
    assist_ceiling = torque_max_261;
  }
  if (motor_torque_max < assist_ceiling) {
    assist_ceiling = motor_torque_max;
  }
  iVar4 = max_s((int)regen_map_torque,(int)torque_min_261);
  iVar4 = max_s(iVar4,(int)motor_torque_min);
  regen_floor = (short)iVar4;
  iVar4 = lookup_1d(&map1d_180b4,(int)motor_rpm);
  uVar9 = regen_floor * iVar4;
  if ((int)uVar9 < 0) {
    uVar9 = uVar9 + 0x7fff;
  }
  iVar4 = lookup_1d(&map1d_18090,(int)motor_rpm);
  iVar4 = max_s((uint)((uVar9 & 0x80000000) != 0) * -0x10000 | (uVar9 & 0x7fffffff) >> 0xf,iVar4);
  iVar4 = sat_s16(iVar4);
  DAT_ffff5742 = (short)iVar4;
  if (DAT_ffff7816 == '\0') {
    if (DAT_ffff71ee == 0) {
      if (DAT_ffff7d34 == 0) {
        pmVar7 = &map1d_18048;
        if (DAT_ffff705f == '\x04') {
          pmVar7 = &map1d_18054;
        }
        iVar4 = lookup_1d(pmVar7,(int)DAT_ffff4a8a);
        DAT_ffff573c = (short)iVar4;
        iVar4 = lookup_1d(&map1d_18078,(int)DAT_ffff573c);
        DAT_ffff5740 = (short)iVar4;
      }
      else {
        iVar4 = lookup_1d(&map1d_18060,(int)DAT_ffff4da4);
        DAT_ffff573c = (short)iVar4;
        iVar4 = lookup_1d(&map1d_18084,(int)DAT_ffff573c);
        DAT_ffff5740 = (short)iVar4;
      }
    }
    else {
      iVar4 = lookup_1d(&map1d_1806c,(int)motor_rpm);
      DAT_ffff7d34 = (short)iVar4;
      iVar4 = lookup_1d(&map1d_18060,(int)DAT_ffff4da4);
      DAT_ffff573c = (short)iVar4;
      iVar4 = lookup_1d(&map1d_18084,(int)DAT_ffff573c);
      DAT_ffff5740 = (short)iVar4;
    }
  }
  else if (DAT_ffff705f == '\x04') {
    iVar4 = lookup_1d(&map1d_1803c,(int)DAT_ffff4a8a);
    DAT_ffff573c = (short)iVar4;
  }
  else {
    iVar4 = lookup_1d(&map1d_18030,(int)DAT_ffff4a8a);
    DAT_ffff573c = (short)iVar4;
  }
  new = DAT_ffff5740;
  sVar6 = cal_torque_cap_min;
  iVar4 = (int)motor_rpm;
  if (DAT_ffff573c < iVar4) {
    DAT_ffff7816 = '\0';
    iVar4 = lookup_1d(&map1d_1809c,iVar4);
    DAT_ffff5744 = (ushort)iVar4;
    iVar4 = lowpass_s16(DAT_ffff573e,(uint *)&DAT_ffff43c0,sVar6,DAT_ffff5744);
    DAT_ffff573e = (short)iVar4;
  }
  else {
    DAT_ffff7816 = '\x01';
    if (DAT_ffff5740 < motor_torque_actual) {
      DAT_ffff573e = motor_torque_actual;
      if (0 < motor_torque_actual) {
        DAT_ffff573e = 0;
      }
    }
    else {
      iVar4 = lookup_1d(&map1d_180a8,iVar4);
      DAT_ffff5744 = (ushort)iVar4;
      iVar4 = lowpass_s16(DAT_ffff573e,(uint *)&DAT_ffff43c0,new,DAT_ffff5744);
      DAT_ffff573e = (short)iVar4;
    }
  }
  iVar4 = lookup_1d(&map1d_18168,(int)engine_rpm_ima_inf);
  bVar2 = true;
  iVar4 = max_s(iVar4,(int)DAT_ffff5742);
  DAT_ffff5746 = (short)iVar4;
  iVar4 = lookup_1d(&map1d_18174,(int)engine_rpm_ima_inf);
  iVar4 = max_s(iVar4,(int)DAT_ffff5742);
  sVar6 = (short)iVar4;
  bVar3 = true;
  if ((DAT_ffff78e0 == '\0' || DAT_ffff78df == '\0') || DAT_ffff7844 != '\0') {
    DAT_ffff7f1c = cal_180d0;
    DAT_ffff7817 = 0;
    DAT_ffff5748 = DAT_ffff5736;
    sVar6 = cal_torque_cap_min;
  }
  else {
    iVar4 = lookup_1d(&map1d_1815c,(int)baro_pressure_inf);
    if (iVar4 < map_minus_baro) {
      DAT_ffff7818 = '\x01';
    }
    else if (DAT_ffff7818 == '\0') {
      bVar3 = false;
      DAT_ffff7f1c = cal_180d0;
    }
    else if ((int)map_minus_baro <= iVar4 - cal_180c0) {
      DAT_ffff7818 = '\0';
      bVar3 = false;
      DAT_ffff7f1c = cal_180d0;
    }
    if (bVar3) {
      if ((DAT_ffff7f1c == 0) || (DAT_ffff4986 <= cal_1810c)) {
        if (cal_180c6 < baro_pressure_inf) {
          iVar4 = (int)DAT_ffff5748;
          DAT_ffff7819 = '\x01';
          if (DAT_ffff7f14 == 0) {
            DAT_ffff7f14 = cal_180c8;
            iVar5 = sat_s16(iVar4 + cal_180c4);
            DAT_ffff5748 = (short)iVar5;
          }
          iVar4 = min_s(iVar4,(int)DAT_ffff5746);
          DAT_ffff574c = (short)iVar4;
          bVar2 = false;
        }
        else if (DAT_ffff7123 == '\0') {
          if (DAT_ffff7f18 == 0) {
            iVar4 = (int)DAT_ffff5748;
            DAT_ffff7819 = '\x01';
            if (DAT_ffff7f14 == 0) {
              DAT_ffff7f14 = cal_180c8;
              iVar5 = sat_s16(iVar4 + cal_180c4);
              DAT_ffff5748 = (short)iVar5;
            }
            iVar4 = min_s(iVar4,(int)DAT_ffff5746);
            DAT_ffff574c = (short)iVar4;
            bVar2 = false;
          }
          else {
            DAT_ffff7817 = 1;
          }
        }
        else {
          DAT_ffff7f18 = cal_180cc;
          DAT_ffff7817 = 1;
        }
      }
      else {
        bVar3 = false;
      }
    }
    if (!bVar3) {
      iVar4 = lookup_1d(&map1d_18150,(int)baro_pressure_inf);
      if (iVar4 < map_minus_baro) {
        DAT_ffff7f1a = cal_180ce;
      }
      else if (DAT_ffff7f1a == 0) {
        DAT_ffff7817 = 0;
      }
      DAT_ffff5748 = DAT_ffff5736;
    }
  }
  if (bVar2) {
    iVar4 = lookup_1d(&map1d_18180,(int)engine_rpm_ima_inf);
    DAT_ffff574e = (ushort)iVar4;
    iVar4 = lowpass_s16(DAT_ffff574a,(uint *)&DAT_ffff43c4,sVar6,DAT_ffff574e);
    DAT_ffff574a = (short)iVar4;
    if (DAT_ffff7819 == '\0') {
      DAT_ffff7819 = '\0';
      DAT_ffff574c = DAT_ffff574a;
    }
    else if (DAT_ffff7f16 == 0) {
      DAT_ffff7f16 = cal_180ca;
      if ((int)DAT_ffff574a < (int)DAT_ffff574c - (int)cal_180c2) {
        iVar4 = sat_s16((int)DAT_ffff574c - (int)cal_180c2);
        DAT_ffff574c = (short)iVar4;
      }
      else {
        DAT_ffff7819 = '\0';
        DAT_ffff574c = DAT_ffff574a;
      }
    }
  }
  bVar2 = true;
  if (DAT_ffff78d1 == '\0') {
    DAT_ffff781a = '\0';
    if (select_torque_drive == 0 && select_torque_idle == 0) {
      bVar2 = false;
      DAT_ffff5750 = cal_torque_cap_min;
    }
  }
  else if (DAT_ffff781a == '\0') {
    DAT_ffff781a = '\x01';
    iVar4 = lookup_1d(&map1d_181b4,(int)coolant_temp_inf);
    bVar2 = false;
    DAT_ffff5750 = (short)iVar4;
  }
  if (bVar2) {
    iVar4 = lookup_1d(&map1d_181c0,(int)engine_rpm);
    DAT_ffff5752 = (ushort)iVar4;
    iVar5 = lowpass_q16(DAT_ffff5750 * 0x100 + (int)(short)DAT_ffff5754,(int)cal_torque_cap_min,
                        DAT_ffff5752);
    iVar4 = iVar5;
    if (iVar5 < 0) {
      iVar4 = iVar5 + 0xff;
    }
    DAT_ffff5750 = (short)((uint)iVar4 >> 8);
    if (iVar5 < 0) {
      DAT_ffff5754 = ~(~(ushort)iVar5 + 1 & 0xff) + 1;
    }
    else {
      DAT_ffff5754 = (ushort)iVar5 & 0xff;
    }
  }
  if ((DAT_ffff7804 & DAT_ffff71ee & DAT_ffff7805 == '\0') == 0) {
    sVar6 = -0x8000;
    if (DAT_ffff7d36 != 0) {
      iVar4 = lookup_1d(&map1d_18200,(int)motor_rpm);
      sVar6 = (short)iVar4;
    }
  }
  else {
    iVar4 = lookup_1d(&map1d_181f4,(int)motor_rpm);
    DAT_ffff7d36 = (short)iVar4;
    iVar4 = lookup_1d(&map1d_18200,(int)motor_rpm);
    sVar6 = (short)iVar4;
  }
  motor_cmd_max = assist_ceiling;
  bVar2 = false;
  if (select_torque_drive == 0) {
    if (select_torque_idle == 0) {
      if (select_torque_auto_stop == 0 && select_torque_start == 0) {
        motor_cmd_min = 0;
      }
      else {
        motor_cmd_min = regen_floor;
      }
    }
    else if (DAT_ffff78e1 == '\0') {
      bVar2 = true;
    }
    else {
      motor_cmd_min = regen_floor;
    }
  }
  else {
    bVar2 = true;
  }
  DAT_ffff5756 = sVar6;
  if (bVar2) {
    iVar4 = max_s((int)DAT_ffff573e,(int)DAT_ffff574c);
    iVar4 = max_s(iVar4,(int)DAT_ffff5750);
    iVar4 = max_s(iVar4,(int)DAT_ffff5756);
    if (iVar4 < DAT_ffff5742) {
      motor_cmd_min = DAT_ffff5742;
    }
    else {
      motor_cmd_min = (short)iVar4;
    }
  }
  if (((((pedal_pressed & DAT_ffff6e9c == '\0' & DAT_ffff789f & brake_switch == 0) != 0) &&
       (DAT_ffff5722 <= (ushort)cal_16f92)) && (cal_16f8a <= vehicle_speed)) &&
     (((ushort)cal_16f90 <= DAT_ffff4608 && (DAT_ffff4608 <= (ushort)cal_16f8e)))) {
    if (DAT_ffff6cc4 == '\0' && DAT_ffff6cc9 == '\0') {
      if ((DAT_ffff7d32 == 0) &&
         ((DAT_ffff7812 == '\0' ||
          ((int)((uint)DAT_ffff571e - (uint)DAT_ffff571c) <= (int)(uint)(ushort)cal_16f8c)))) {
        DAT_ffff7812 = '\x01';
        if (DAT_ffff7813 == '\0') {
          DAT_ffff571e = DAT_ffff4608;
          DAT_ffff571c = DAT_ffff4608;
          DAT_ffff43a4 = 0;
          DAT_ffff5718 = 0;
        }
        else {
          if (DAT_ffff571e < DAT_ffff4608) {
            DAT_ffff571e = DAT_ffff4608;
          }
          if (DAT_ffff4608 < DAT_ffff571c) {
            DAT_ffff571c = DAT_ffff4608;
          }
        }
        if (DAT_ffff5718 != -1) {
          DAT_ffff5718 = DAT_ffff5718 + 1;
        }
        DAT_ffff43a4 = add_sat_u32(DAT_ffff43a4,(uint)DAT_ffff4608);
        if (DAT_ffff5718 == cal_16f9e) {
          uVar9 = DAT_ffff43a4;
          if (DAT_ffff5718 != 0) {
            uVar9 = DAT_ffff43a4 / (ushort)DAT_ffff5718;
          }
          if (0xffff < uVar9) {
            uVar9 = 0xffffffff;
          }
          DAT_ffff5720 = (undefined2)uVar9;
          iVar4 = sat_s16((uVar9 & 0xffff) - (uint)DAT_ffffad56);
          DAT_ffff5716 = (short)iVar4;
          iVar4 = abs_s16((int)DAT_ffff5716);
          if ((int)(uint)(ushort)cal_16f94 < (int)(short)iVar4) {
            DAT_ffff571a = cal_16f98;
          }
          else if ((int)(uint)(ushort)cal_16f96 < (int)(short)iVar4) {
            DAT_ffff571a = cal_16f9c;
          }
          else {
            DAT_ffff571a = cal_16f9a;
          }
          iVar4 = clamp((int)DAT_ffff5716,-(uint)DAT_ffff571a,(uint)DAT_ffff571a);
          DAT_ffff5714 = (short)iVar4;
          uVar9 = sat_u16((uint)DAT_ffffad56 + (int)DAT_ffff5714);
          DAT_ffffad56 = (ushort)uVar9;
          DAT_ffff7813 = '\0';
          uVar9 = (uint)DAT_ffff4608;
        }
        else {
          DAT_ffff7813 = '\x01';
          uVar9 = (uint)DAT_ffff4608;
        }
        goto LAB_00082d20;
      }
    }
    else {
      DAT_ffff7d32 = cal_16f88;
    }
  }
  DAT_ffff7812 = '\0';
  DAT_ffff7813 = '\0';
  uVar9 = (uint)DAT_ffff4608;
LAB_00082d20:
  uVar9 = sat_u16(uVar9 - DAT_ffffad56);
  DAT_ffff5722 = (ushort)uVar9;
  DAT_ffff7810 = DAT_ffff780f;
  DAT_ffff780f = DAT_ffff7158;
  if (select_torque_start == 0) {
    if (DAT_ffffb2da != '\0' || DAT_ffff6e9c != '\0') {
      DAT_ffff780a = 0;
    }
  }
  else {
    DAT_ffff780a = 1;
  }
  return;
}

/* ---- battery_to_shaft_power at 0x82e44, called by: charge_torque_inf, ima_torque_idle_start_stop, torque_windows, torque_windows_from_169_inf */
/* [verified] battery power through the efficiency maps (power, HV volts, motor rpm) */

int battery_to_shaft_power(short param_1,short param_2,short param_3)

{
  int iVar1;
  int y1;
  int iVar2;
  int x;
  int x_00;
  int y;
  
  x_00 = (int)param_2;
  x = (int)param_3;
  if (cal_17014 < x_00) {
    if (x_00 < cal_17018) {
      iVar2 = 1;
      y = (int)param_1;
      iVar1 = x;
      do {
        if (x_00 == *(short *)((int)&map1d_17008.y + iVar2 * 2 + 2)) {
          iVar1 = lookup_2d(*(map2d **)(&DAT_00023f34 + iVar2 * 4),x,y);
          iVar2 = 0xff;
        }
        else if (x_00 <= (&cal_17014)[iVar2]) {
          iVar1 = lookup_2d(*(map2d **)(&DAT_00023f34 + iVar2 * 4),x,y);
          y1 = lookup_2d((map2d *)(&cal_23f38)[iVar2],x,y);
          iVar1 = interpolate((int)*(short *)((int)&map1d_17008.y + iVar2 * 2 + 2),iVar1,
                              (int)(&cal_17014)[iVar2],y1,x_00);
          iVar2 = 0xff;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < 3);
    }
    else {
      iVar1 = lookup_2d((map2d *)cal_23f40,x,(int)param_1);
    }
  }
  else {
    iVar1 = lookup_2d((map2d *)cal_23f38,x,(int)param_1);
  }
  return iVar1;
}

/* ---- power_to_torque at 0x82f76, called by: FUN_0008695e, charge_torque_inf, ima_torque_idle_start_stop, ima_torque_limits, regen_target_inf, torque_windows, torque_windows_from_169_inf */
/* [verified] T[0.02 Nm] = 477.46 * P[W] / n[rpm] */

int power_to_torque(short param_1,short param_2,short param_3,short param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = (int)param_1;
  iVar4 = (int)param_3;
  iVar3 = (int)param_4;
  if (param_2 == 0) {
    if (iVar2 == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = iVar3;
      if (0 < iVar2) {
        iVar1 = iVar4;
      }
    }
  }
  else {
    iVar2 = mul_div_s32((int)cal_power_to_torque_factor,iVar2 * 0x32,(int)param_2 << 10);
    iVar2 = sat_s16(iVar2);
    iVar1 = (int)(short)iVar2;
    if (iVar4 < iVar1) {
      iVar1 = iVar4;
    }
    else if (iVar1 < iVar3) {
      iVar1 = iVar3;
    }
  }
  return iVar1;
}

/* ---- soc_band_classifier at 0x831e0, called by: battery_power_limits */
/* [verified] SOC bands with hysteresis from cal 0x18286 */

void soc_band_classifier(void)

{
  short sVar1;
  
  if (DAT_ffff7806 == '\0') {
    soc_band = 0;
    goto LAB_00083262;
  }
  if (DAT_ffff782b == '\0') {
    if (cal_soc_bands[0] <= soc) {
      DAT_ffff782b = '\x01';
LAB_0008325c:
      soc_band = 8;
      goto LAB_00083262;
    }
  }
  else {
    if (cal_soc_bands[1] <= soc) goto LAB_0008325c;
    DAT_ffff782b = '\0';
  }
  if (DAT_ffff782d == '\0') {
    if (cal_soc_bands[4] <= soc) {
      DAT_ffff782d = '\x01';
      soc_band = 4;
      goto LAB_00083262;
    }
  }
  else {
    if (cal_soc_bands[5] <= soc) {
      soc_band = 4;
      goto LAB_00083262;
    }
    DAT_ffff782d = '\0';
  }
  if (DAT_ffff782c == '\0') {
    soc_band = 1;
    if (cal_soc_bands[2] <= soc) {
      DAT_ffff782c = '\x01';
      soc_band = 2;
    }
  }
  else {
    soc_band = 2;
    if (soc < cal_soc_bands[3]) {
      DAT_ffff782c = '\0';
      soc_band = 1;
    }
  }
LAB_00083262:
  if (soc_band != 4) {
    DAT_ffff7831 = 0;
    return;
  }
  if (DAT_ffff782f == '\0') {
    if (cal_soc_bands[6] <= soc) {
      DAT_ffff782f = 1;
      DAT_ffff7831 = 4;
      return;
    }
  }
  else {
    if (cal_soc_bands[7] <= soc) {
      DAT_ffff7831 = 4;
      return;
    }
    DAT_ffff782f = '\0';
  }
  sVar1 = cal_soc_bands[9];
  if (DAT_ffff7830 == '\0') {
    sVar1 = cal_soc_bands[8];
  }
  if (soc < sVar1) {
    DAT_ffff7830 = 0;
    DAT_ffff7831 = 1;
    return;
  }
  DAT_ffff7830 = 1;
  DAT_ffff7831 = 2;
  return;
}

/* ---- battery_power_limits at 0x83696, called by: ima_manager */
/* [verified] assist 5792 and regen 5796 battery power caps */

void battery_power_limits(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ushort uVar6;
  uint uVar5;
  short sVar7;
  
  soc_band_classifier();
  FUN_000832d4();
  FUN_000833a0();
  FUN_000834d2();
  FUN_00083452();
  if ((DAT_ffff7939 == '\0' && DAT_ffff7948 == 0) && ((cal_1831e != 1 || (force_charge_inf == 0))))
  {
    iVar2 = lookup_1d(&map_assist_soc_factor_fast,(int)soc);
    iVar3 = lookup_1d(&map_assist_soc_factor_slow,(int)soc);
    uVar4 = interpolate((int)cal_18322,iVar3,(int)cal_18320,iVar2,(int)vehicle_speed);
    DAT_ffff5794 = (undefined2)uVar4;
    uVar4 = (int)cal_assist_battery_power_cap * (uVar4 & 0xffff);
    if ((int)uVar4 < 0) {
      uVar4 = uVar4 + 0x7fff;
    }
    iVar2 = sat_s16((uint)((uVar4 & 0x80000000) != 0) * -0x10000 | (uVar4 & 0x7fffffff) >> 0xf);
    sVar7 = (short)iVar2;
  }
  else {
    sVar7 = 0;
  }
  if (sVar7 < battery_power_cap_assist) {
    uVar6 = cal_1834e;
  }
  else {
    uVar6 = cal_18350;
  }
  iVar3 = lowpass_s16(battery_power_cap_assist,(uint *)&DAT_ffff43c8,sVar7,uVar6);
  iVar2 = (int)battery_discharge_limit_179;
  if (cal_assist_battery_power_cap <= iVar2) {
    iVar2 = (int)cal_assist_battery_power_cap;
  }
  if (battery_discharge_limit_169 < iVar2) {
    iVar2 = (int)battery_discharge_limit_169;
  }
  iVar2 = min_s((int)(short)iVar3,iVar2);
  battery_power_cap_assist = (short)iVar2;
  if (DAT_ffff7939 == '\0' && (DAT_ffff7949 == '\0' & DAT_ffff7948) == 0) {
    uVar4 = lookup_1d(&map_regen_soc_fade,(int)soc);
    uVar5 = (int)cal_regen_battery_power_floor * (uVar4 & 0xffff);
    DAT_ffff5798 = (undefined2)uVar4;
    if ((int)uVar5 < 0) {
      uVar5 = uVar5 + 0x7fff;
    }
    iVar2 = sat_s16((uint)((uVar5 & 0x80000000) != 0) * -0x10000 | (uVar5 & 0x7fffffff) >> 0xf);
    iVar2 = (int)(short)iVar2;
  }
  else {
    iVar2 = 0;
  }
  if (iVar2 < battery_power_cap_regen) {
    uVar6 = cal_1837a;
  }
  else {
    uVar6 = cal_1837c;
  }
  uVar5 = lowpass_q16(battery_power_cap_regen * 0x100 + (int)(short)DAT_ffff579a,iVar2,uVar6);
  uVar4 = uVar5;
  if ((int)uVar5 < 0) {
    uVar4 = uVar5 + 0xff;
  }
  uVar4 = (int)(char)(uVar4 >> 0x18) << 0x10 | uVar4 >> 8 & 0xffff;
  if ((int)uVar5 < 0) {
    DAT_ffff579a = ~(~(ushort)uVar5 + 1 & 0xff) + 1;
  }
  else {
    DAT_ffff579a = (ushort)uVar5 & 0xff;
  }
  iVar2 = max_s((int)cal_regen_battery_power_floor,(int)battery_charge_limit_179);
  uVar5 = max_s(iVar2,(int)battery_charge_limit_169);
  if ((int)uVar5 <= (int)uVar4) {
    uVar5 = uVar4;
  }
  battery_power_cap_regen = (short)uVar5;
  if (DAT_ffff783d == '\0') {
    sVar7 = cal_1830a;
  }
  else {
    sVar7 = cal_1830c;
  }
  DAT_ffff783d = sVar7 < battery_power_cap_assist;
  sVar7 = cal_18306;
  if (DAT_ffff783e != '\0') {
    sVar7 = cal_18308;
  }
  DAT_ffff783e = sVar7 < vehicle_speed;
  DAT_ffff783c = !(bool)DAT_ffff783e && !(bool)DAT_ffff783d;
  cruise_charge_target_inf();
  uVar5 = (uint)DAT_ffff7939;
  uVar4 = DAT_ffff7806 == '\0' | uVar5;
  if (uVar4 == 0) {
    if (DAT_ffff7949 == '\0') {
      if (DAT_ffff7948 == 0) {
        if (DAT_ffff7849 == '\0') {
          sVar7 = cal_183b8;
        }
        else {
          sVar7 = cal_183ba;
        }
        DAT_ffff7849 = sVar7 <= soc;
        if (DAT_ffff784a == '\0') {
          sVar7 = cal_183c0;
        }
        else {
          sVar7 = cal_183c2;
        }
        DAT_ffff784a = sVar7 <= soc;
        if (DAT_ffff784b == '\0') {
          sVar7 = cal_183bc;
        }
        else {
          sVar7 = cal_183be;
        }
        DAT_ffff784b = sVar7 <= soc;
        iVar2 = 0;
        if (force_charge_inf == 0) {
          if ((int)(uint)DAT_ffff4f50 < (int)cal_183c6) {
            iVar2 = 1;
            DAT_ffff7f22 = cal_183c4;
            DAT_ffff7845 = 0;
            DAT_ffff7848 = 0;
          }
          else if ((bool)DAT_ffff784a) {
            DAT_ffff7845 = 0;
            DAT_ffff7848 = 0;
            DAT_ffff57a2 = 0;
            DAT_ffff7847 = '\0';
          }
          else if (DAT_ffff7f22 == 0) {
            DAT_ffff7845 = 1;
            DAT_ffff7848 = 1;
            iVar2 = 2;
          }
          else {
            DAT_ffff7845 = 0;
            DAT_ffff7848 = 0;
            iVar2 = 1;
          }
        }
        else {
          DAT_ffff7845 = 0;
          DAT_ffff7848 = 0;
          DAT_ffff57a2 = cal_183d2;
          DAT_ffff7847 = '\x01';
        }
        if (iVar2 == 1) {
          if (DAT_ffff6d47 == '\0') {
            if ((bool)DAT_ffff7849) {
              DAT_ffff57a2 = 0;
              DAT_ffff7847 = '\0';
            }
            else {
              iVar2 = 2;
            }
          }
          else if ((bool)DAT_ffff784b) {
            DAT_ffff57a2 = 0;
            DAT_ffff7847 = '\0';
          }
          else {
            if (DAT_ffff7123 == '\0') {
              DAT_ffff57a2 = cal_183d0;
            }
            else {
              DAT_ffff57a2 = cal_183cc;
            }
            DAT_ffff7847 = '\x01';
          }
        }
        if (iVar2 == 2) {
          DAT_ffff57a2 = cal_183ce;
          if (DAT_ffff70cb == '\0') {
            if (DAT_ffff7123 != '\0') {
              DAT_ffff57a2 = cal_183ca;
            }
          }
          else if (DAT_ffff7123 == '\0') {
            DAT_ffff57a2 = cal_183c8;
          }
          DAT_ffff7847 = '\x01';
        }
        DAT_ffff7843 = DAT_ffff7847;
        if (DAT_ffff7846 == '\0') {
          sVar7 = cal_1838e;
        }
        else {
          sVar7 = cal_18390;
        }
        DAT_ffff7846 = sVar7 <= soc;
        if ((((bool)DAT_ffff7846 || DAT_ffff7804 == '\0') || pedal_pressed == 0) ||
           (vehicle_speed != 0)) {
          DAT_ffff7d3e = cal_18392;
          DAT_ffff7844 = '\0';
          iVar2 = (int)DAT_ffff57a2;
        }
        else {
          iVar3 = lookup_1d(&map_idle_charge_vs_rpm_inf,(int)engine_rpm_ima_inf);
          iVar2 = (int)DAT_ffff57a2;
          uVar5 = (uint)DAT_ffff7939;
          uVar4 = DAT_ffff7806 == '\0' | uVar5;
          if (iVar3 < iVar2) {
            if (DAT_ffff7d3e == 0) {
              DAT_ffff7844 = '\x01';
              iVar2 = iVar3;
            }
            else {
              DAT_ffff7844 = '\0';
            }
          }
          else {
            DAT_ffff7d3e = cal_18392;
            DAT_ffff7844 = '\0';
          }
        }
      }
      else {
        DAT_ffff7843 = '\0';
        DAT_ffff7845 = 0;
        DAT_ffff7d3e = cal_18392;
        DAT_ffff7844 = '\0';
        iVar2 = 0;
      }
    }
    else {
      DAT_ffff7843 = '\0';
      DAT_ffff7845 = 0;
      iVar2 = (int)cal_1839e;
    }
  }
  else {
    DAT_ffff7843 = '\0';
    DAT_ffff7845 = 0;
    DAT_ffff7d3e = cal_18392;
    DAT_ffff7844 = '\0';
    iVar2 = 0;
  }
  idle_charge_target_inf = (short)iVar2;
  if (select_torque_drive == 0) {
    if (select_torque_idle == 0) {
      charge_power_target_sel_inf = 0;
    }
    else {
      charge_power_target_sel_inf = idle_charge_target_inf;
    }
  }
  else {
    charge_power_target_sel_inf = cruise_charge_target_value_inf;
  }
  if (DAT_ffff7840 == '\0') {
    sVar7 = cal_18310;
  }
  else {
    sVar7 = cal_18312;
  }
  DAT_ffff7840 = sVar7 < engine_rpm;
  if (DAT_ffff7841 == '\0') {
    sVar7 = cal_18314;
  }
  else {
    sVar7 = cal_18316;
  }
  DAT_ffff7841 = sVar7 <= soc;
  if (DAT_ffff7842 == '\0') {
    sVar7 = cal_18318;
  }
  else {
    sVar7 = cal_1831a;
  }
  DAT_ffff7842 = sVar7 <= soc;
  bVar1 = false;
  if (uVar4 == 0 && DAT_ffff7948 == 0) {
    if (select_torque_drive == 0) {
      bVar1 = true;
    }
    else if (((DAT_ffff7837 == '\0') && (soc_band != 8)) &&
            ((cal_1830e != 1 || (DAT_ffff7831 != '\x04')))) {
      if (DAT_ffff785e != '\0' ||
          ((DAT_ffff784c != '\0' || (bool)DAT_ffff7840) || !(bool)DAT_ffff7841)) {
        bVar1 = true;
      }
      else {
        DAT_ffff5790 = accessory_power_filtered;
        DAT_ffff783f = '\x01';
      }
    }
    else {
      DAT_ffff5790 = accessory_power_filtered;
      DAT_ffff783f = '\x01';
    }
  }
  else {
    DAT_ffff5790 = 0;
    DAT_ffff783f = '\0';
  }
  if (bVar1) {
    if ((byte)(DAT_ffff7842 & (pedal_pressed == 0 && DAT_ffff7807 == '\0') & DAT_ffff7808) == 0) {
      if (DAT_ffff7d3c == 0) {
        DAT_ffff5790 = 0;
        DAT_ffff783f = '\0';
      }
      else {
        DAT_ffff5790 = accessory_power_filtered;
        DAT_ffff783f = '\x01';
      }
    }
    else {
      DAT_ffff7d3c = cal_1831c;
      DAT_ffff5790 = accessory_power_filtered;
      DAT_ffff783f = '\x01';
    }
  }
  if (DAT_ffff7806 == '\0') {
    DAT_ffff781b = '\0';
  }
  else if (uVar5 == 0) {
    if (DAT_ffff7949 == '\0') {
      if (DAT_ffff7948 == 0) {
        if (DAT_ffff7955 == '\0') {
          if (DAT_ffff6d65 == '\0') {
            if (select_torque_drive == 0) {
              if (select_torque_idle == 0 || DAT_ffff78e1 != '\0') {
                DAT_ffff781b = '\0';
              }
              else if (DAT_ffff783f == '\0') {
                DAT_ffff781b = '\x02';
                if (DAT_ffff7843 != '\0' || DAT_ffff7844 != '\0') {
                  DAT_ffff781b = '\x03';
                }
              }
              else {
                DAT_ffff781b = '\x01';
              }
            }
            else if (DAT_ffff7855 == '\0') {
              if (DAT_ffff7837 == '\0') {
                if (DAT_ffff7836 == '\0') {
                  if (DAT_ffff783f == '\0') {
                    DAT_ffff781b = '\x02';
                    if (DAT_ffff784c != '\0') {
                      DAT_ffff781b = '\x03';
                    }
                  }
                  else {
                    DAT_ffff781b = '\x01';
                  }
                }
                else {
                  DAT_ffff781b = '\x03';
                }
              }
              else {
                DAT_ffff781b = '\x01';
              }
            }
            else {
              DAT_ffff781b = '\x03';
            }
          }
          else {
            DAT_ffff781b = '\x02';
          }
        }
        else {
          DAT_ffff781b = '\x03';
          if (force_charge_inf == 0) {
            DAT_ffff781b = '\x02';
          }
        }
      }
      else {
        DAT_ffff781b = '\x02';
      }
    }
    else {
      DAT_ffff781b = '\x03';
      if (DAT_ffff6d65 != '\0') {
        DAT_ffff781b = '\x02';
      }
    }
  }
  else {
    DAT_ffff781b = '\x02';
  }
  if (DAT_ffff781b == '\x01') {
    iVar2 = (int)DAT_ffff5790;
    if (DAT_ffff7d3c < 1) {
      iVar3 = (int)battery_power_cap_assist;
    }
    else {
      iVar3 = (int)battery_discharge_limit_169;
    }
  }
  else {
    if ((DAT_ffff781b == '\x02') || (DAT_ffff781b != '\x03')) {
      iVar2 = 0;
    }
    else {
      iVar2 = (int)charge_power_target_sel_inf;
    }
    iVar3 = (int)battery_power_cap_assist;
  }
  uVar4 = lowpass_q16(battery_power_target_inf * 0x100 + (int)(short)DAT_ffff579e,iVar2,cal_1838c);
  if ((int)uVar4 < 0) {
    DAT_ffff579e = ~(~(ushort)uVar4 + 1 & 0xff) + 1;
  }
  else {
    DAT_ffff579e = (ushort)uVar4 & 0xff;
  }
  if ((int)uVar4 < 0) {
    uVar4 = uVar4 + 0xff;
  }
  iVar2 = clamp((int)(char)(uVar4 >> 0x18) << 0x10 | uVar4 >> 8 & 0xffff,
                (int)battery_power_cap_regen,iVar3);
  battery_power_target_inf = (short)iVar2;
  return;
}

/* ---- cruise_charge_target_inf at 0x83db0, called by: battery_power_limits */
/* [inferred] writes FFFF57A6 */

void cruise_charge_target_inf(void)

{
  uint uVar1;
  short sVar3;
  int iVar2;
  map2d *map;
  int iVar4;
  int iStack_14;
  
  if (DAT_ffff7806 == '\0' || DAT_ffff7939 != '\0') {
    cruise_charge_target_value_inf = 0;
    DAT_ffff784c = 0;
    return;
  }
  if (DAT_ffff7949 != '\0') {
    iVar4 = (int)cal_184e2;
    iVar2 = lookup_1d(&map_cruise_charge_floor_inf,(int)engine_rpm);
    DAT_ffff57a4 = (short)iVar2;
    iVar2 = clamp(iVar4,(int)(short)iVar2,0);
    cruise_charge_target_value_inf = (short)iVar2;
    return;
  }
  if (DAT_ffff7948 != '\0') {
    cruise_charge_target_value_inf = 0;
    DAT_ffff784c = 0;
    return;
  }
  if (force_charge_inf != 0) {
    iVar4 = (int)cal_18674;
    iVar2 = lookup_1d(&map_cruise_charge_floor_inf,(int)engine_rpm);
    DAT_ffff57a4 = (short)iVar2;
    iVar2 = clamp(iVar4,(int)(short)iVar2,0);
    cruise_charge_target_value_inf = (short)iVar2;
    return;
  }
  sVar3 = cal_186d6;
  if (DAT_ffff7851 == '\0') {
    sVar3 = cal_186d4;
  }
  DAT_ffff7851 = sVar3 <= soc;
  if ((DAT_ffff6d47 & !(bool)DAT_ffff7851) == 0) {
    if (DAT_ffff781e == '\0') {
      if (DAT_ffff7855 == '\0') {
        if (soc_band == 8) {
          DAT_ffff57ac = 0;
          DAT_ffff784e = '\0';
          DAT_ffff7850 = '\0';
          DAT_ffff784f = '\0';
        }
        else if ((DAT_ffff7836 == '\0') && (soc_band != 1)) {
          if (soc_band == 2) {
            DAT_ffff57ac = cal_186ea;
            DAT_ffff784e = '\x01';
            DAT_ffff7850 = '\0';
            DAT_ffff784f = '\0';
          }
          else if (DAT_ffff7832 == '\0') {
            if (DAT_ffff7123 == '\0') {
              if (DAT_ffff7839 == '\0' && ((uint)(DAT_ffff7833 == '\0') & (int)DAT_ffff780b) == 0) {
                if (DAT_ffff7833 == '\0') {
                  if ((int)DAT_ffff780b == 0) {
                    DAT_ffff57ac = 0;
                    DAT_ffff784e = '\0';
                    DAT_ffff7850 = '\0';
                    DAT_ffff784f = '\0';
                  }
                }
                else {
                  DAT_ffff57ac = cal_186e4;
                  DAT_ffff784e = '\0';
                  DAT_ffff7850 = '\0';
                  DAT_ffff784f = '\0';
                }
              }
              else {
                DAT_ffff57ac = cal_186e6;
                DAT_ffff784e = '\x01';
                DAT_ffff7850 = '\0';
                DAT_ffff784f = '\0';
              }
            }
            else {
              DAT_ffff57ac = cal_186e8;
              DAT_ffff784e = '\x01';
              DAT_ffff7850 = '\0';
              DAT_ffff784f = '\0';
            }
          }
          else {
            DAT_ffff57ac = cal_186e2;
            DAT_ffff784e = '\x01';
            DAT_ffff7850 = '\0';
            DAT_ffff784f = '\0';
          }
        }
        else {
          DAT_ffff57ac = 0x8000;
          DAT_ffff784e = '\0';
          DAT_ffff7850 = '\0';
          DAT_ffff784f = '\x01';
        }
      }
      else {
        DAT_ffff57ac = 0x8000;
        DAT_ffff784e = '\0';
        DAT_ffff7850 = '\0';
        DAT_ffff784f = '\x01';
      }
    }
    else {
      DAT_ffff57ac = cal_186ee;
      DAT_ffff784e = '\0';
      DAT_ffff7850 = '\x01';
      DAT_ffff784f = '\0';
    }
  }
  else {
    DAT_ffff57ac = cal_186ec;
    DAT_ffff784e = '\0';
    DAT_ffff7850 = '\x01';
    DAT_ffff784f = '\0';
  }
  iVar2 = lookup_1d(&map_cruise_charge_baro_inf,(int)baro_pressure_inf);
  DAT_ffff57ae = (ushort)iVar2;
  iVar2 = lookup_1d(&map_cruise_charge_speed_inf,(int)vehicle_speed);
  DAT_ffff57b0 = (short)iVar2;
  uVar1 = mul_div_u32((uint)DAT_ffff57ae * (uint)DAT_ffff57ac,(uint)iVar2,0x8000000);
  if ((int)uVar1 < 0) {
    uVar1 = uVar1 + 0xff;
  }
  DAT_ffff57aa = (ushort)(uVar1 >> 8);
  sVar3 = cal_183d6;
  if (DAT_ffff784d == '\0') {
    sVar3 = cal_183d4;
  }
  DAT_ffff784d = sVar3 <= soc;
  if ((uVar1 >> 8 & 0xffff) == 0) {
LAB_0008408a:
    cruise_charge_target_value_inf = 0;
    DAT_ffff784c = 0;
  }
  else {
    if (DAT_ffff784e != '\0') {
      if (DAT_ffff784c == '\0') {
        sVar3 = cal_183da;
      }
      else {
        sVar3 = cal_183d8;
      }
      if (sVar3 <= soc) goto LAB_0008408a;
    }
    DAT_ffff784c = 1;
    if (DAT_ffff7895 == '\0') {
      if (DAT_ffff7850 == '\0') {
        map = &map_cruise_charge_a_inf;
        if (DAT_ffff784f != '\0' || !(bool)DAT_ffff784d) {
          map = &map_cruise_charge_b_inf;
        }
      }
      else {
        map = &map_cruise_charge_c_inf;
      }
      iVar2 = lookup_2d(map,(int)engine_rpm,(int)map_minus_baro);
      uVar1 = (int)(short)iVar2 * (uint)DAT_ffff57aa;
      if ((int)uVar1 < 0) {
        uVar1 = uVar1 + 0x3ff;
      }
      iStack_14 = (int)((int)(char)(uVar1 >> 0x18) << 0x10 | uVar1 >> 8 & 0xffff) >> 2;
      DAT_ffff57a8 = (short)iVar2;
    }
    else {
      iStack_14 = (int)cal_18418;
    }
    iVar2 = lookup_1d(&map_cruise_charge_floor_inf,(int)engine_rpm);
    DAT_ffff57a4 = (short)iVar2;
    iVar2 = clamp(iStack_14,(int)(short)iVar2,0);
    cruise_charge_target_value_inf = (short)iVar2;
  }
  return;
}

/* ---- ima_manager_step_2_inf at 0x848d6, called by: ima_manager */
/* [inferred] second call of the IMA manager, purpose not traced */

int ima_manager_step_2_inf(void)

{
  int iVar1;
  int iVar2;
  
  FUN_000848c4();
  FUN_000840f4();
  FUN_00084720();
  if (DAT_ffff78b8 == '\0') {
    iVar1 = lookup_1d(&map1d_187b0,(int)coolant_temp_inf);
    DAT_ffff7d48 = (short)iVar1;
LAB_000849b2:
    DAT_ffff786b = '\0';
    if (DAT_ffff785e == '\0') {
      DAT_ffff57b2 = cal_187d4;
    }
    else {
LAB_000849be:
      iVar1 = lookup_1d(&map1d_18830,(int)DAT_ffff7869);
      DAT_ffff57b2 = (short)iVar1;
      if (DAT_ffff786b != '\0') goto LAB_000849da;
    }
    iVar1 = lookup_1d(&map1d_1883c,(int)battery_discharge_limit_169);
  }
  else {
    if ((select_torque_start & DAT_ffff786b == '\0') != 0) {
      iVar1 = lookup_1d(&map1d_187a4,(int)coolant_temp_inf);
      DAT_ffff7d48 = (short)iVar1;
      goto LAB_000849b2;
    }
    if ((DAT_ffff7d48 != 0) || (DAT_ffff6d82 != '\0')) goto LAB_000849b2;
    DAT_ffff786b = '\x01';
    if (DAT_ffff785e != '\0') goto LAB_000849be;
    DAT_ffff57b2 = cal_187d4;
LAB_000849da:
    if (select_torque_start == 0) {
      if (DAT_ffff786c == '\0') {
        DAT_ffff57b6 = cal_187f4;
        DAT_ffff57b8 = cal_187f6;
      }
      else {
        DAT_ffff57b6 = cal_187f8;
        DAT_ffff57b8 = cal_187fa;
      }
      if ((int)DAT_ffff57b2 < (int)DAT_ffff57b4) {
        iVar1 = (int)DAT_ffff7d4a;
        if (DAT_ffff7d4a == 0) {
          DAT_ffff7d4a = cal_187c0;
          iVar1 = sat_s16((int)DAT_ffff57b4 - (int)DAT_ffff57b6);
          DAT_ffff57b4 = (short)iVar1;
          if ((int)DAT_ffff57b4 <= (int)DAT_ffff57b2) {
            DAT_ffff786c = '\0';
            DAT_ffff57b4 = DAT_ffff57b2;
            iVar1 = (int)DAT_ffff57b2;
          }
        }
      }
      else {
        iVar1 = (int)DAT_ffff7d4c;
        if (DAT_ffff7d4c == 0) {
          iVar1 = lookup_1d(&map1d_18824,(int)coolant_temp_inf);
          DAT_ffff7d4c = (short)iVar1;
          iVar1 = sat_s16((int)DAT_ffff57b4 + (int)DAT_ffff57b8);
          DAT_ffff57b4 = (short)iVar1;
          if ((int)DAT_ffff57b2 <= (int)DAT_ffff57b4) {
            DAT_ffff786c = '\0';
            DAT_ffff57b4 = DAT_ffff57b2;
            iVar1 = (int)DAT_ffff57b2;
          }
        }
      }
      return iVar1;
    }
    if (DAT_ffff78d5 == '\0') {
      iVar1 = lookup_1d(&map1d_18854,(int)battery_discharge_limit_169);
    }
    else {
      iVar1 = lookup_1d(&map1d_18848,(int)battery_discharge_limit_169);
    }
  }
  DAT_ffff786c = '\x01';
  iVar2 = (int)DAT_ffff57b2;
  if (iVar2 < iVar1) {
    DAT_ffff57b4 = DAT_ffff57b2;
  }
  else {
    DAT_ffff57b4 = (short)iVar1;
    iVar2 = iVar1;
  }
  return iVar2;
}

/* ---- ima_mode_inputs_inf at 0x84da2, called by: ima_manager */
/* [inferred] mode selection inputs */

void ima_mode_inputs_inf(void)

{
  short sVar1;
  
  FUN_00085bd0();
  FUN_00084bb8();
  FUN_00084d30();
  ima_mode_state_machine();
  DAT_ffff78e0 = DAT_ffff78df;
  if (ima_mode == 0x40) {
    DAT_ffff78de = FUN_000858d4();
    DAT_ffff78dd = FUN_0008589c();
    select_torque_auto_stop = 0;
    if (torque_request_zero == 0) {
      if (DAT_ffff7918 == '\0') {
        DAT_ffff78dc = 0;
        if (DAT_ffff7917 == '\0') {
          DAT_ffff78da = false;
          if (DAT_ffff7919 == '\0') {
            DAT_ffff78db = 0;
          }
          else {
            DAT_ffff78db = 1;
          }
        }
        else {
          DAT_ffff78da = true;
          DAT_ffff78db = 0;
        }
      }
      else {
        DAT_ffff78dc = 1;
        DAT_ffff78da = false;
        DAT_ffff78db = 0;
      }
    }
    else {
      DAT_ffff78dc = 0;
      DAT_ffff78da = false;
      DAT_ffff78db = 0;
    }
    DAT_ffff78df = 0;
    DAT_ffff78e1 = 0;
    DAT_ffff78e3 = 0;
    DAT_ffff78e4 = 1;
  }
  else if (ima_mode == 0x23) {
    if (DAT_ffff78ce == '\0') {
      sVar1 = cal_18b8e;
    }
    else {
      sVar1 = cal_18b90;
    }
    DAT_ffff78ce = sVar1 <= motor_rpm;
    if (DAT_ffff78cf == '\0') {
      sVar1 = cal_18b92;
    }
    else {
      sVar1 = cal_18b94;
    }
    DAT_ffff78cf = sVar1 <= motor_rpm;
    if ((bool)DAT_ffff78ce) {
      DAT_ffff78dd = 1;
      select_torque_auto_stop = 0;
    }
    else if ((bool)DAT_ffff78cf) {
      DAT_ffff78dd = 1;
      if (DAT_ffff6d4e == '\0' || DAT_ffff6d72 != '\0') {
        select_torque_auto_stop = 0;
      }
      else {
        select_torque_auto_stop = 1;
      }
    }
    else {
      DAT_ffff78dd = 0;
      select_torque_auto_stop = 0;
    }
    DAT_ffff78de = 1;
    DAT_ffff78e4 = 0;
    DAT_ffff78dc = 0;
    DAT_ffff78da = false;
    DAT_ffff78db = 0;
    DAT_ffff78df = 0;
    DAT_ffff78e1 = 0;
    DAT_ffff78e3 = 0;
  }
  else if (ima_mode == 0x22) {
    DAT_ffff78de = FUN_000858d4();
    DAT_ffff78dd = FUN_0008589c();
    select_torque_auto_stop = 0;
    DAT_ffff78dc = 0;
    if (torque_request_zero == 0) {
      if ((DAT_ffff78c8 == '\0' && DAT_ffff78cd == '\0') && DAT_ffff78c2 == '\0') {
        DAT_ffff78df = 1;
        DAT_ffff78da = false;
        DAT_ffff78e1 = 0;
      }
      else {
        DAT_ffff78da = true;
        DAT_ffff78e1 = 1;
        DAT_ffff78df = 0;
      }
    }
    else {
      DAT_ffff78da = false;
      DAT_ffff78df = 0;
      DAT_ffff78e1 = 0;
    }
    DAT_ffff78db = 0;
    DAT_ffff78e4 = 0;
    DAT_ffff78e3 = 0;
  }
  else if (ima_mode == 0x21) {
    DAT_ffff78de = FUN_000858d4();
    DAT_ffff78dd = 1;
    select_torque_auto_stop = 0;
    DAT_ffff78dc = 0;
    DAT_ffff78da = DAT_ffff78d5 == '\0' && torque_request_zero == 0;
    DAT_ffff78df = 0;
    DAT_ffff78e1 = 0;
    DAT_ffff78e3 = 1;
    DAT_ffff78e4 = 0;
    DAT_ffff78db = 0;
  }
  else {
    DAT_ffff78dd = 0;
    select_torque_auto_stop = 0;
    DAT_ffff78de = 0;
    DAT_ffff78dc = 0;
    DAT_ffff78da = false;
    DAT_ffff78db = 0;
    DAT_ffff78df = 0;
    DAT_ffff78e1 = 0;
    DAT_ffff78e3 = 0;
    if (ima_mode == 1) {
      DAT_ffff78e4 = 0;
    }
    else if ((cal_18b8c == 1) && ((mode_drive_request_inf & DAT_ffff6e9c == '\0') != 0)) {
      DAT_ffff78e4 = 1;
    }
    else {
      DAT_ffff78e4 = 0;
    }
  }
  return;
}

/* ---- ima_mode_state_machine at 0x8594a, called by: ima_mode_inputs_inf */
/* [verified] writes the 0x115 mode byte FFFF78D0: 0x21 start, 0x22 idle, 0x23 auto-stop, 0x40 drive
    */

uint ima_mode_state_machine(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = (uint)ima_mode;
  if (uVar3 == 0x40) {
    if (DAT_ffff78ba == '\0') {
      uVar2 = 0;
      uVar1 = 0;
    }
    else {
      uVar1 = (uint)(char)mode_start_request_inf;
      if (uVar1 == 0) {
        if (mode_drive_request_inf == 0) {
          uVar2 = 0x22;
          uVar1 = 0;
        }
        else {
          uVar1 = (uint)DAT_ffff78be;
          uVar2 = 0x40;
          if (uVar1 != 0) {
            uVar2 = 0x23;
          }
        }
      }
      else {
        uVar2 = 0x21;
      }
    }
  }
  else if (uVar3 == 0x23) {
    if (DAT_ffff78ba == '\0') {
      uVar2 = 0;
      uVar1 = 0;
    }
    else {
      uVar1 = (uint)(char)mode_start_request_inf;
      if (uVar1 == 0) {
        uVar1 = (uint)DAT_ffff78be;
        uVar2 = 0x23;
        if (uVar1 == 0) {
          uVar2 = 0x40;
        }
      }
      else {
        uVar2 = 0x21;
      }
    }
  }
  else if (uVar3 == 0x22) {
    if (DAT_ffff78ba == '\0') {
      uVar2 = 0;
      uVar1 = 0;
    }
    else {
      uVar1 = (uint)(char)mode_start_request_inf;
      if (uVar1 == 0) {
        uVar1 = (uint)(char)mode_drive_request_inf;
        if (uVar1 == 0) {
          uVar1 = (uint)DAT_ffff78be;
          uVar2 = 0x22;
          if (uVar1 != 0) {
            uVar2 = 0x23;
          }
        }
        else {
          uVar2 = 0x40;
        }
      }
      else {
        uVar2 = 0x21;
      }
    }
  }
  else if (uVar3 == 0x21) {
    if (DAT_ffff78ba == '\0') {
      uVar2 = 0;
      uVar1 = 0;
    }
    else {
      uVar1 = (uint)(char)mode_start_request_inf;
      if (uVar1 == 0) {
        uVar1 = (uint)(char)mode_drive_request_inf;
        uVar2 = 0x22;
        if (uVar1 != 0) {
          uVar2 = 0x40;
        }
      }
      else {
        uVar2 = 0x21;
      }
    }
  }
  else if (uVar3 == 1) {
    uVar1 = DAT_ffffb2da == '\0' ^ 1;
    uVar2 = uVar1;
  }
  else if (DAT_ffffb2da == '\0') {
    if (DAT_ffff78ba == '\0') {
      uVar2 = 0;
      uVar1 = 0;
    }
    else {
      uVar1 = (uint)(char)mode_start_request_inf;
      uVar2 = 0x22;
      if (uVar1 != 0) {
        uVar2 = 0x21;
      }
    }
  }
  else {
    uVar2 = 1;
    uVar1 = uVar3;
  }
  if (uVar3 == uVar2) {
    return uVar1;
  }
  if (uVar3 == 0x40) {
    if (uVar2 == 0) {
      select_torque_drive = 0;
    }
    else if (uVar2 == 0x22) {
      select_torque_drive = 0;
      select_torque_idle = 1;
      DAT_ffff78d1 = 0;
    }
    else if (uVar2 == 0x23) {
      select_torque_drive = 0;
      DAT_ffff78d7 = 1;
    }
    else if (uVar2 == 0x21) {
      select_torque_drive = 0;
      select_torque_start = 1;
      DAT_ffff78d8 = 1;
      DAT_ffff78d5 = '\x01';
    }
  }
  else if (uVar3 == 0x23) {
    if (uVar2 == 0) {
      DAT_ffff78d7 = 0;
    }
    else if (uVar2 == 0x21) {
      DAT_ffff78d7 = 0;
      select_torque_start = 1;
      DAT_ffff78d8 = 1;
      DAT_ffff78d5 = '\x01';
    }
    else if (uVar2 == 0x40) {
      DAT_ffff78d7 = 0;
      select_torque_drive = 1;
    }
  }
  else if (uVar3 == 0x22) {
    if (uVar2 == 0) {
      select_torque_idle = 0;
      DAT_ffff78d1 = 0;
      DAT_ffff78d9 = 0;
    }
    else if (uVar2 == 0x40) {
      select_torque_idle = 0;
      DAT_ffff78d1 = 0;
      select_torque_drive = 1;
      DAT_ffff78d9 = 0;
    }
    else if (uVar2 == 0x23) {
      select_torque_idle = 0;
      DAT_ffff78d1 = 0;
      DAT_ffff78d7 = 1;
      DAT_ffff78d9 = 0;
    }
    else if (uVar2 == 0x21) {
      select_torque_idle = 0;
      select_torque_start = 1;
      DAT_ffff78d8 = 1;
      DAT_ffff78d5 = '\x01';
    }
  }
  else if (uVar3 == 0x21) {
    if (uVar2 == 0) {
      select_torque_start = 0;
      DAT_ffff78d8 = 0;
      DAT_ffff78d5 = '\0';
    }
    else if (uVar2 == 0x40) {
      select_torque_start = 0;
      DAT_ffff78d8 = 0;
      select_torque_drive = 1;
      DAT_ffff78d5 = '\0';
    }
    else if (uVar2 == 0x22) {
      select_torque_start = 0;
      DAT_ffff78d8 = 0;
      select_torque_idle = 1;
      if (DAT_ffff78d5 == '\0') {
        DAT_ffff78d1 = cal_18b98;
      }
      else {
        DAT_ffff78d1 = cal_18b97;
      }
      DAT_ffff78d5 = '\0';
    }
  }
  else if (uVar3 == 1) {
    if (uVar2 == 0) {
      DAT_ffff78d6 = 0;
    }
  }
  else if (uVar2 == 0x22) {
    select_torque_idle = 1;
    DAT_ffff78d1 = cal_18b96;
    DAT_ffff78d9 = 1;
  }
  else if (uVar2 == 0x21) {
    select_torque_start = 1;
    DAT_ffff78d8 = 1;
    DAT_ffff78d5 = '\0';
  }
  else if (uVar2 == 1) {
    DAT_ffff78d6 = 1;
  }
  ima_mode = (byte)uVar2;
  return uVar2;
}

/* ---- ima_torque_idle_start_stop at 0x8629e, called by: ima_manager */
/* [verified] torque request in modes 0x21, 0x22 and 0x23 */

void ima_torque_idle_start_stop(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  map1d *pmVar5;
  char unaff_r14;
  ushort k;
  uint uVar6;
  int iStack_2c;
  
  pmVar5 = &map_start_target_rpm;
  iVar2 = lookup_1d(&map_start_target_rpm,(int)DAT_ffff4a8a);
  DAT_ffff57d8 = (short)iVar2;
  FUN_0008695e();
  if (DAT_ffff78e3 == '\0') {
    if (DAT_ffff78e1 == '\0') {
      start_target_rpm = 0;
      DAT_ffff5822 = 0;
    }
    else if (DAT_ffff78c8 == '\0') {
      start_target_rpm = DAT_ffff4a8a;
      if (DAT_ffff78cd == '\0') {
        DAT_ffff581e = cal_1905a;
        DAT_ffff581c = cal_19052;
      }
      else {
        DAT_ffff581e = cal_19056;
        DAT_ffff581c = cal_1904e;
      }
      DAT_ffff5822 = DAT_ffff4a8a - motor_rpm;
    }
    else {
      pmVar5 = (map1d *)((int)start_target_rpm - (int)cal_1903a);
      if (DAT_ffff7088 == '\0') {
        iVar2 = max_s((int)pmVar5,(int)DAT_ffff4a8a);
        start_target_rpm = (short)iVar2;
      }
      else if (DAT_ffff729c == '\0') {
        pmVar5 = (map1d *)max_s((int)pmVar5,(int)DAT_ffff4a8a + (int)DAT_ffff5192);
        iVar2 = clamp_0_32767((int)pmVar5);
        start_target_rpm = (short)iVar2;
      }
      else {
        start_target_rpm = DAT_ffff519c;
      }
      DAT_ffff581e = cal_19058;
      DAT_ffff581c = cal_19050;
      DAT_ffff5822 = start_target_rpm - motor_rpm;
    }
  }
  else {
    start_target_rpm = DAT_ffff57d8;
    DAT_ffff581e = cal_19054;
    DAT_ffff581c = cal_1904c;
    pmVar5 = &map1d_1906c;
    iVar2 = lookup_1d(&map1d_1906c,(int)coolant_temp_inf);
    DAT_ffff581a = (short)iVar2;
    DAT_ffff5822 = start_target_rpm - motor_rpm;
  }
  bVar1 = true;
  if (DAT_ffff78e3 == '\0') {
    DAT_ffff7d74 = cal_19038;
    if (DAT_ffff78c8 == '\0') {
      DAT_ffff78e6 = '\0';
      if (DAT_ffff78e1 == '\0') {
        bVar1 = false;
        start_pi_integrator = 0;
        DAT_ffff5816 = 0;
      }
      else {
        iVar2 = (int)DAT_ffff5822 * (int)DAT_ffff581c;
        if (iVar2 < 0) {
          iVar2 = iVar2 + 0xfff;
        }
        unaff_r14 = '\0';
        pmVar5 = (map1d *)((int)((ulonglong)((longlong)iVar2 * 0x100000) >> 0x20) +
                          (int)DAT_ffff5816);
      }
    }
    else if (DAT_ffff78e6 == '\0') {
      DAT_ffff78e6 = '\x01';
      iVar2 = (int)DAT_ffff5822 * (int)DAT_ffff581c;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      unaff_r14 = '\x01';
      pmVar5 = (map1d *)((int)DAT_ffff5816 + DAT_ffff581a * -4 +
                        (int)((ulonglong)((longlong)iVar2 * 0x100000) >> 0x20));
    }
    else {
      iVar2 = (int)DAT_ffff5822 * (int)DAT_ffff581c;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      unaff_r14 = '\0';
      pmVar5 = (map1d *)((int)((ulonglong)((longlong)iVar2 * 0x100000) >> 0x20) + (int)DAT_ffff5816)
      ;
    }
  }
  else if (DAT_ffff7d74 == 0) {
    iVar2 = (int)DAT_ffff5822 * (int)DAT_ffff581c;
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xfff;
    }
    unaff_r14 = '\0';
    pmVar5 = (map1d *)((int)((ulonglong)((longlong)iVar2 * 0x100000) >> 0x20) + (int)DAT_ffff5816);
  }
  else {
    pmVar5 = (map1d *)0x0;
    unaff_r14 = '\0';
  }
  if (bVar1) {
    iVar2 = clamp((int)pmVar5,(int)DAT_ffff580e << 2,(int)DAT_ffff580c << 2);
    uVar6 = (int)DAT_ffff5822 * (int)DAT_ffff581e;
    if ((int)uVar6 < 0) {
      uVar6 = uVar6 + 0x3ff;
    }
    iVar3 = sat_s16((int)((int)(char)(uVar6 >> 0x18) << 0x10 | uVar6 >> 8 & 0xffff) >> 2);
    DAT_ffff5818 = (short)iVar3;
    iVar3 = iVar2;
    if (iVar2 < 0) {
      iVar3 = iVar2 + 3;
    }
    iVar3 = clamp((iVar3 >> 2) + (int)DAT_ffff5818,(int)DAT_ffff580e,(int)DAT_ffff580c);
    start_pi_integrator = (short)iVar3;
    if ((unaff_r14 != '\0') ||
       ((start_pi_integrator != DAT_ffff580c && (start_pi_integrator != DAT_ffff580e)))) {
      iVar2 = sat_s16(iVar2);
      DAT_ffff5816 = (short)iVar2;
    }
  }
  torque_request_start = start_pi_integrator;
  if (torque_request_zero == 0) {
    if (DAT_ffff7852 == '\0') {
      iVar2 = lookup_1d(&map1d_18d14,(int)engine_rpm);
      DAT_ffff57ec = (ushort)iVar2;
      iVar2 = lowpass_s16(DAT_ffff57e8,(uint *)&DAT_ffff43d4,accessory_power_filtered,DAT_ffff57ec);
      DAT_ffff57e8 = (short)iVar2;
    }
    else {
      DAT_ffff57e8 = accessory_power_filtered;
    }
    iVar2 = sat_s16((int)idle_charge_target_inf - (int)DAT_ffff57e8);
    sVar4 = battery_to_shaft_power((int)(short)iVar2,(int)hv_voltage,(int)motor_rpm);
    idle_charge_torque_inf =
         power_to_torque((int)sVar4,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
  }
  else {
    idle_charge_torque_inf = 0;
  }
  iVar2 = sat_s16((int)battery_power_target_inf - (int)battery_power_filtered);
  DAT_ffff57de = (short)iVar2;
  if (DAT_ffff78e1 == '\0' && DAT_ffff78df != '\0') {
    if (DAT_ffff5760 == 4) {
      DAT_ffff57dc = DAT_ffff5768;
      DAT_ffff57da = DAT_ffff576a;
    }
    else if (DAT_ffff7852 == '\0') {
      iVar2 = lookup_1d(&map1d_18cc4,(int)motor_rpm);
      DAT_ffff57dc = (short)iVar2;
      iVar2 = lookup_1d(&map1d_18cac,(int)motor_rpm);
      DAT_ffff57da = (short)iVar2;
    }
    else {
      iVar2 = lookup_1d(&map1d_18cb8,(int)motor_rpm);
      DAT_ffff57dc = (short)iVar2;
      iVar2 = lookup_1d(&map1d_18ca0,(int)motor_rpm);
      DAT_ffff57da = (short)iVar2;
    }
    DAT_ffff57e2 = FUN_00082d72(&DAT_ffff43cc,(int)DAT_ffff57de,(int)DAT_ffff57dc,(int)DAT_ffff57da,
                                (int)motor_cmd_max,(int)motor_cmd_min,(int)idle_charge_torque_inf);
    iVar2 = sat_s16((int)idle_charge_torque_inf + (int)DAT_ffff57e2);
    DAT_ffff57e4 = (short)iVar2;
    if (DAT_ffff7852 == '\0') {
      if (DAT_ffff57e0 < 1) {
        pmVar5 = &map1d_18cdc;
        if (DAT_ffff57e0 < DAT_ffff57e4) {
          pmVar5 = &map1d_18cf4;
        }
      }
      else {
        pmVar5 = &map1d_18ce8;
      }
    }
    else {
      pmVar5 = &map1d_18cd0;
    }
    iVar2 = lookup_1d(pmVar5,(int)motor_rpm);
    DAT_ffff57e6 = (ushort)iVar2;
    iVar2 = lowpass_s16(DAT_ffff57e0,(uint *)&DAT_ffff43d0,DAT_ffff57e4,DAT_ffff57e6);
    iVar2 = clamp((int)(short)iVar2,(int)motor_cmd_min,(int)motor_cmd_max);
    DAT_ffff57e0 = (short)iVar2;
  }
  else {
    DAT_ffff57e2 = 0;
    iVar2 = min_s((int)torque_request_115,0);
    DAT_ffff57e4 = (short)iVar2;
    DAT_ffff43cc = 0;
    DAT_ffff57e0 = torque_request_115;
  }
  torque_request_idle = DAT_ffff57e0;
  if (DAT_ffff78e1 != '\0') {
    torque_request_idle = start_pi_integrator;
  }
  if (select_torque_idle == 0) {
    iVar2 = min_s((int)DAT_ffff57e4,0);
    DAT_ffff57f0 = (short)iVar2;
    if ((cal_18d20 == 1) && (select_torque_drive != 0)) {
      if (cylinder_idle_state == 4) {
        iVar2 = lookup_1d(&map1d_18d74,(int)engine_rpm);
        DAT_ffff7d72 = (short)iVar2;
        DAT_ffff57f2 = 0;
      }
      else {
        DAT_ffff57f2 = 0;
        if (DAT_ffff7d72 == 0) {
          DAT_ffff57f2 = DAT_ffff57f0;
        }
      }
    }
    else {
      DAT_ffff57f2 = 0;
    }
  }
  else if (torque_request_idle < 1) {
    pmVar5 = &map1d_18d80;
    if (DAT_ffff57f0 < DAT_ffff57e4) {
      pmVar5 = &map1d_18d8c;
    }
    iVar2 = lookup_1d(pmVar5,(int)engine_rpm);
    iVar2 = lowpass_s16(DAT_ffff57f0,(uint *)&DAT_ffff43d8,DAT_ffff57e4,(ushort)iVar2);
    iVar2 = clamp((int)(short)iVar2,(int)motor_cmd_min,0);
    DAT_ffff57f2 = (short)iVar2;
    DAT_ffff57f0 = DAT_ffff57f2;
  }
  else {
    DAT_ffff57f2 = 0;
    DAT_ffff57f0 = 0;
  }
  iVar2 = sat_s16((int)battery_charge_limit_169 - (int)battery_power_filtered);
  DAT_ffff57f8 = (short)iVar2;
  if (select_torque_auto_stop == 0) {
    torque_request_auto_stop = 0;
    DAT_ffff43dc = 0;
    DAT_ffff57fc = 0;
  }
  else {
    if (DAT_ffff5760 == 0x100) {
      DAT_ffff57f6 = DAT_ffff5768;
      DAT_ffff57f4 = DAT_ffff576a;
    }
    else {
      DAT_ffff57f6 = cal_18d9e;
      DAT_ffff57f4 = cal_18d9c;
    }
    if ((cal_18d9a == 1) && ((cal_18d99 != 1 || (DAT_ffff787d != '\0')))) {
      if (DAT_ffff787d == '\0') {
        iStack_2c = lookup_2d(&map2d_18e70,(int)vehicle_speed,(int)motor_rpm);
        iVar2 = lookup_1d(&map1d_18e58,(int)vehicle_speed);
        k = (ushort)iVar2;
      }
      else {
        iStack_2c = lookup_2d(&map2d_18e84,(int)vehicle_speed,(int)motor_rpm);
        iVar2 = lookup_1d(&map1d_18e64,(int)vehicle_speed);
        k = (ushort)iVar2;
      }
    }
    else {
      iStack_2c = (int)DAT_ffff596c;
      k = cal_18e40;
    }
    if (cal_18d98 == 1) {
      DAT_ffff57fc = FUN_00082d72(&DAT_ffff43dc,(int)DAT_ffff57f8,(int)DAT_ffff57f6,
                                  (int)DAT_ffff57f4,0,(int)motor_cmd_min,(int)DAT_ffff596c);
      iVar2 = sat_s16(iStack_2c + DAT_ffff57fc);
      sVar4 = (short)iVar2;
    }
    else {
      sVar4 = (short)iStack_2c;
    }
    iVar2 = lowpass_s16(torque_request_auto_stop,(uint *)&DAT_ffff43e0,sVar4,k);
    iVar2 = clamp((int)(short)iVar2,(int)motor_cmd_min,0);
    torque_request_auto_stop = (short)iVar2;
  }
                    /* [inferred] auto-stop spin-down brake torque, writes torque_request_auto_stop
                        */
  return;
}

/* ---- ev_budget_to_load_and_compare at 0x86aca, called by: assist_candidates */
/* [verified] converts the EV torque budget to load limits, then sets FFFF78E8 when the driver load
   exceeds them */

void ev_budget_to_load_and_compare(void)

{
  short *psVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = sat_s16((int)ev_torque_budget - (int)cal_ev_exit_hysteresis_torque);
  DAT_ffff583c = (short)iVar2;
  iVar2 = sat_s16((int)ev_torque_budget + (int)engine_friction_torque_inf);
  DAT_ffff5838 = (short)iVar2;
  iVar2 = sat_s16((int)DAT_ffff583c + (int)engine_friction_torque_inf);
  DAT_ffff583a = (short)iVar2;
  if ((int)ev_torque_budget < (int)DAT_ffff58a6) {
    iVar2 = (int)DAT_ffff58a6 - (int)DAT_ffff5916;
    iVar3 = ((int)ev_torque_budget - (int)DAT_ffff5916) * (int)pedal_blend_threshold_inf;
    if (iVar2 == 0) {
      iVar2 = clamp_0_32767(iVar3);
      DAT_ffff5834 = (short)iVar2;
    }
    else {
      iVar2 = clamp_0_32767(iVar3 / iVar2);
      DAT_ffff5834 = (short)iVar2;
    }
    iVar2 = lookup_2d(&map2d_0ed18,(int)DAT_ffff5834,(int)idle_control_load_inf);
    ev_exit_load = (short)iVar2;
  }
  else if (cal_19e6e < DAT_ffff58c2) {
    if (DAT_ffff58c2 < cal_19e94) {
      iVar2 = 1;
      if (cal_19e70 < DAT_ffff58c2) {
        iVar3 = 2;
        do {
          psVar1 = (short *)((int)&cal_19e70 + iVar3);
          iVar2 = iVar2 + 1;
          iVar3 = iVar3 + 2;
        } while (*psVar1 < DAT_ffff58c2);
      }
      iVar3 = lookup_1d(*(map1d **)(iVar2 * 4 + 0x240c4),(int)DAT_ffff5838);
      iVar4 = lookup_1d((map1d *)torque_to_load_map_list_inf[iVar2],(int)DAT_ffff5838);
      iVar2 = interpolate((int)(&cal_19e6c)[iVar2],iVar3,(int)(&cal_19e6e)[iVar2],iVar4,
                          (int)DAT_ffff58c2);
      ev_exit_load = (short)iVar2;
    }
    else {
      iVar2 = lookup_1d(&map1d_19460,(int)DAT_ffff5838);
      ev_exit_load = (short)iVar2;
    }
  }
  else {
    iVar2 = lookup_1d(&map1d_1937c,(int)DAT_ffff5838);
    ev_exit_load = (short)iVar2;
  }
  if ((int)DAT_ffff583c < (int)DAT_ffff58a6) {
    iVar2 = (int)DAT_ffff58a6 - (int)DAT_ffff5916;
    iVar3 = ((int)DAT_ffff583c - (int)DAT_ffff5916) * (int)pedal_blend_threshold_inf;
    if (iVar2 == 0) {
      iVar2 = clamp_0_32767(iVar3);
      DAT_ffff5836 = (short)iVar2;
    }
    else {
      iVar2 = clamp_0_32767(iVar3 / iVar2);
      DAT_ffff5836 = (short)iVar2;
    }
    iVar2 = lookup_2d(&map2d_0ed18,(int)DAT_ffff5836,(int)idle_control_load_inf);
    ev_exit_load_hysteresis = (short)iVar2;
  }
  else if (cal_19e6e < DAT_ffff58c2) {
    if (DAT_ffff58c2 < cal_19e94) {
      iVar2 = 1;
      if (cal_19e70 < DAT_ffff58c2) {
        iVar3 = 2;
        do {
          psVar1 = (short *)((int)&cal_19e70 + iVar3);
          iVar2 = iVar2 + 1;
          iVar3 = iVar3 + 2;
        } while (*psVar1 < DAT_ffff58c2);
      }
      iVar3 = lookup_1d(*(map1d **)(iVar2 * 4 + 0x240c4),(int)DAT_ffff583a);
      iVar4 = lookup_1d((map1d *)torque_to_load_map_list_inf[iVar2],(int)DAT_ffff583a);
      iVar2 = interpolate((int)(&cal_19e6c)[iVar2],iVar3,(int)(&cal_19e6e)[iVar2],iVar4,
                          (int)DAT_ffff58c2);
      ev_exit_load_hysteresis = (short)iVar2;
    }
    else {
      iVar2 = lookup_1d(&map1d_19460,(int)DAT_ffff583a);
      ev_exit_load_hysteresis = (short)iVar2;
    }
  }
  else {
    iVar2 = lookup_1d(&map1d_1937c,(int)DAT_ffff583a);
    ev_exit_load_hysteresis = (short)iVar2;
  }
                    /* [verified] EV pedal-exit compare: driver load against the EV budget load */
  if (ev_demand_above_budget == 0) {
    if (ev_exit_load < driver_load_request_value) {
      DAT_ffff7d78 = cal_1937a;
      ev_demand_above_budget = 1;
    }
  }
  else if (driver_load_request_value < ev_exit_load_hysteresis) {
    ev_demand_above_budget = 0;
  }
  else if (ev_exit_load < driver_load_request_value) {
    DAT_ffff7d78 = cal_1937a;
  }
  else if (DAT_ffff7d78 == 0) {
    ev_demand_above_budget = 0;
  }
  return;
}

/* ---- regen_target_inf at 0x87602, called by: assist_candidates */
/* [inferred] coast and brake regeneration */

void regen_target_inf(void)

{
  short *psVar1;
  int iVar2;
  short sVar4;
  int iVar3;
  map1d *map;
  map2d *pmVar5;
  int iVar6;
  char cVar8;
  int iVar7;
  uint uVar9;
  int iStack_2c;
  
  iVar2 = min_s((int)DAT_ffff7811,6);
  if (brake_switch == 0) {
    if (DAT_ffff48c4 == 0) {
      map = &map1d_1b6b0 + iVar2;
      iVar2 = (int)engine_rpm_ima_inf;
    }
    else {
      map = &map_coast_regen_vs_speed_inf;
      iVar2 = (int)vehicle_speed;
    }
  }
  else if (DAT_ffff48c4 == 0) {
    map = &map1d_1b65c + iVar2;
    iVar2 = (int)engine_rpm_ima_inf;
  }
  else {
    iVar2 = (int)vehicle_speed;
    map = &map_brake_regen_vs_speed_inf;
  }
  iVar2 = lookup_1d(map,iVar2);
  DAT_ffff590e = (short)iVar2;
  iVar2 = lookup_1d(&map1d_1b638,(int)DAT_ffff572c);
  DAT_ffff590c = (short)iVar2;
  sVar4 = 0;
  if (DAT_ffff7907 == '\x03') {
    iVar2 = lookup_1d(&map1d_1b62c,(int)engine_rpm_ima_inf);
    sVar4 = (short)iVar2;
  }
  DAT_ffff590a = sVar4;
  if (DAT_ffff7885 == '\0') {
    pmVar5 = &map2d_1ba58;
    if (DAT_ffff7758 != '\0') {
      pmVar5 = &map2d_1ba44;
    }
    iVar2 = lookup_2d(pmVar5,(int)vehicle_speed,(uint)DAT_ffff5722);
    DAT_ffff591a = (short)iVar2;
    iVar2 = lookup_1d(&map1d_1ba0c,(int)coolant_temp_inf);
    DAT_ffff5918 = (short)iVar2;
    iVar2 = lookup_1d(&map1d_1ba24,(int)engine_rpm_ima_inf - (int)DAT_ffff5918);
    DAT_ffff5922 = (ushort)iVar2;
  }
  else {
    pmVar5 = &map2d_1ba6c;
    if (DAT_ffff7758 != '\0') {
      pmVar5 = &map2d_1ba30;
    }
    iVar2 = lookup_2d(pmVar5,(int)vehicle_speed,(uint)DAT_ffff5722);
    DAT_ffff591a = (short)iVar2;
    DAT_ffff5922 = 0x8000;
  }
  if (DAT_ffff7823 == '\n') {
    DAT_ffff7912 = '\x01';
    iVar2 = lookup_1d(&map1d_1ba18,(int)vehicle_speed);
    DAT_ffff591c = (short)iVar2;
  }
  else {
    DAT_ffff7912 = '\0';
    DAT_ffff591c = 0;
  }
  uVar9 = (int)DAT_ffff591a * (uint)DAT_ffff5922;
  if ((int)uVar9 < 0) {
    uVar9 = uVar9 + 0x7fff;
  }
  iVar2 = sat_s16(((uint)((uVar9 & 0x80000000) != 0) * -0x10000 | (uVar9 & 0x7fffffff) >> 0xf) +
                  (int)DAT_ffff591c);
  DAT_ffff5920 = (short)iVar2;
  iVar2 = (int)DAT_ffff5920;
  if (DAT_ffff7915 == '\0') {
    DAT_ffff7915 = '\x01';
    DAT_ffff7914 = '\0';
LAB_00087834:
    cVar8 = DAT_ffff7914;
    DAT_ffff591e = DAT_ffff5920;
  }
  else {
    if ((DAT_ffff7758 == DAT_ffff7759) && (DAT_ffff7912 == DAT_ffff7913)) {
      cVar8 = DAT_ffff7914;
      if (DAT_ffff7914 == '\0') goto LAB_00087834;
    }
    else {
      cVar8 = '\x01';
    }
    iVar6 = (int)DAT_ffff591e;
    if (iVar2 < iVar6) {
      if (iVar6 - cal_1b718 <= iVar2) {
        cVar8 = '\0';
      }
      iVar2 = max_s(iVar6 - cal_1b718,iVar2);
      DAT_ffff591e = (short)iVar2;
    }
    else if (iVar6 + cal_1b71a < iVar2) {
      DAT_ffff591e = (short)(iVar6 + cal_1b71a);
    }
    else {
      cVar8 = '\0';
      DAT_ffff591e = DAT_ffff5920;
    }
  }
  DAT_ffff7913 = DAT_ffff7912;
  DAT_ffff7914 = cVar8;
  iVar2 = sat_s16((int)DAT_ffff590e + (int)DAT_ffff590c + (int)DAT_ffff590a + (int)DAT_ffff591e);
  DAT_ffff5910 = (short)iVar2;
  if (engine_rpm_ima_inf * 0x14 == 0) {
    iVar2 = sat_s16(DAT_ffff5910 * 0x254d);
    DAT_ffff5912 = (undefined2)iVar2;
  }
  else {
    iVar2 = sat_s16((DAT_ffff5910 * 0x254d) / (engine_rpm_ima_inf * 0x14));
    DAT_ffff5912 = (undefined2)iVar2;
  }
  DAT_ffff5914 = power_to_torque((int)DAT_ffff5910,(int)engine_rpm_ima_inf,0,(int)motor_cmd_min);
  if (DAT_ffff7127 == '\0' && DAT_ffff7123 == '\0') {
    iVar2 = (int)motor_window_min;
  }
  else {
    iVar2 = lookup_2d(&map2d_1b704,(int)engine_rpm_ima_inf,(int)DAT_ffff45dc);
    iVar2 = max_s((int)motor_window_min,iVar2);
  }
  iVar2 = clamp((int)DAT_ffff5914,iVar2,0x7fff);
  DAT_ffff5916 = (short)iVar2;
  iVar2 = lookup_1d(&map1d_19e14,(int)DAT_ffff58c2);
  DAT_ffff58a4 = (short)iVar2;
  iVar2 = lookup_2d(&map2d_0ed18,(int)DAT_ffff58a4,(int)idle_control_load_inf);
  DAT_ffff58a0 = (short)iVar2;
  iVar6 = (int)DAT_ffff58a0;
  iVar2 = (int)DAT_ffff58c2;
  if (cal_19e6e < iVar2) {
    if (iVar2 < cal_19e94) {
      iVar7 = 1;
      if (cal_19e70 < iVar2) {
        iVar3 = 2;
        do {
          psVar1 = (short *)((int)&cal_19e70 + iVar3);
          iVar7 = iVar7 + 1;
          iVar3 = iVar3 + 2;
        } while (*psVar1 < iVar2);
      }
      iVar3 = lookup_1d(*(map1d **)(&DAT_000241b4 + iVar7 * 4),iVar6);
      iVar6 = lookup_1d((map1d *)(&cal_241b8)[iVar7],iVar6);
      iVar2 = interpolate((int)(&cal_19e6c)[iVar7],iVar3,(int)(&cal_19e6e)[iVar7],iVar6,iVar2);
      DAT_ffff58aa = (short)iVar2;
    }
    else {
      iVar2 = lookup_1d((map1d *)cal_24204,iVar6);
      DAT_ffff58aa = (short)iVar2;
    }
  }
  else {
    iVar2 = lookup_1d((map1d *)cal_241b8,iVar6);
    DAT_ffff58aa = (short)iVar2;
  }
  iVar2 = sat_s16((int)DAT_ffff58aa - (int)DAT_ffff58da);
  DAT_ffff58a8 = (short)iVar2;
  iVar2 = clamp((int)DAT_ffff58a8,(int)charge_torque_value_inf,(int)motor_window_max);
  DAT_ffff58a6 = (short)iVar2;
  iStack_2c = (int)DAT_ffff58a8 - (int)DAT_ffff5916;
  if (iStack_2c == 0) {
    iStack_2c = 1;
  }
  iVar2 = clamp_0_32767(((int)DAT_ffff58a4 * ((int)DAT_ffff58a6 - (int)DAT_ffff5916)) / iStack_2c);
  pedal_blend_threshold_inf = (short)iVar2;
  if (select_torque_drive == 0) {
    DAT_ffff7905 = 1;
    DAT_ffff7904 = false;
    regen_enable = 0;
  }
  else if (((short)iVar2 < pedal_or_cruise_load_value) || (DAT_ffff71f1 == '\0')) {
    DAT_ffff7904 = false;
    if (fuel_cut_state == 4) {
      DAT_ffff7905 = 0;
      regen_enable = 1;
    }
    else {
      DAT_ffff7905 = 1;
      if ((((DAT_ffff7907 == '\x03') || (DAT_ffff7907 == '\x04')) || (DAT_ffff7d76 != 0)) ||
         ((pedal_pressed == 0 & brake_switch) != 0)) {
        regen_enable = 1;
      }
      else {
        regen_enable = 0;
      }
    }
  }
  else {
    DAT_ffff7904 = (DAT_ffff71f5 & DAT_ffff71f4) != 0;
    DAT_ffff7905 = 0;
    regen_enable = 1;
  }
  return;
}

/* ---- ima_torque_drive at 0x87aec, called by: ima_manager */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [verified] torque request in drive mode, writes FFFF592C (assist, regen and EV) */

void ima_torque_drive(void)

{
  bool bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int y1;
  map1d *map;
  int iVar6;
  int unaff_r9;
  int iVar7;
  int iVar8;
  short *psVar9;
  uint uVar10;
  uint uVar11;
  int local_7c;
  int iStack_74;
  int iStack_70;
  int iStack_6c;
  int iStack_5c;
  short sStack_36;
  
  friction_torques_inf();
  driver_torque_demand_inf();
  assist_candidates();
  total_torque_demand();
  DAT_ffff7903 = DAT_ffff7902;
  DAT_ffff7902 = DAT_ffff790a != '\0' || DAT_ffff7909 != '\0';
  iVar3 = sat_s16((int)total_torque_demand_limited - (int)total_torque_demand_raw);
  DAT_ffff5904 = (short)iVar3;
  local_7c = (int)DAT_ffff5904;
  if (DAT_ffff7902 == '\0') {
    if (local_7c == 0) {
      DAT_ffff7911 = '\0';
      motor_demand = 0;
      motor_share = motor_part_of_demand_inf;
    }
    else {
      DAT_ffff7911 = '\x01';
      if (DAT_ffff78e4 == '\0') {
        motor_demand = torque_request_115;
        motor_share = torque_request_115;
      }
      else if (regen_enable == 0) {
        if (assist_permit == 0) {
          motor_demand = charge_torque_value_inf;
          motor_share = 0;
        }
        else {
          if (assist_selected < 1) {
            motor_demand = assist_selected;
          }
          else {
            local_7c = assist_selected + local_7c;
            if (local_7c < 1) {
              local_7c = 0;
            }
            iVar3 = clamp(local_7c,(int)motor_window_min,(int)motor_window_max);
            motor_demand = (short)iVar3;
          }
          iVar3 = clamp((int)motor_demand,0,0x7fff);
          motor_share = (short)iVar3;
        }
      }
      else {
        iVar3 = clamp(regen_torque_target + local_7c,(int)motor_window_min,(int)motor_window_max);
        motor_demand = (short)iVar3;
        motor_share = motor_demand;
      }
    }
  }
  else {
    DAT_ffff7911 = '\x01';
    iVar3 = clamp((int)total_torque_demand_limited - (int)DAT_ffff58e2,(int)motor_window2_min_inf,
                  (int)motor_window2_max_inf);
    motor_demand = (short)iVar3;
    motor_share = motor_demand;
  }
  if (DAT_ffff78e4 == '\0') {
    motor_target_unfiltered = torque_request_115;
    DAT_ffff7916 = 0;
  }
  else if (DAT_ffff7911 == '\0') {
    if (regen_enable == 0) {
      if (assist_permit == 0) {
        motor_target_unfiltered = charge_torque_value_inf;
        DAT_ffff7916 = 0x30;
      }
      else {
        motor_target_unfiltered = assist_selected;
        if (DAT_ffff790d == '\x01') {
          DAT_ffff7916 = 0x21;
        }
        else if (DAT_ffff790d == '\x02') {
          DAT_ffff7916 = 0x22;
        }
        else {
          DAT_ffff7916 = 0x24;
          if (DAT_ffff790d == '\x03') {
            DAT_ffff7916 = 0x23;
          }
        }
      }
    }
    else {
      motor_target_unfiltered = regen_torque_target;
      DAT_ffff7916 = 0x10;
    }
  }
  else {
    motor_target_unfiltered = motor_demand;
    if (DAT_ffff7902 == '\0') {
      if (regen_enable == 0) {
        DAT_ffff7916 = 0x44;
        if (assist_permit != 0) {
          DAT_ffff7916 = 0x43;
        }
      }
      else {
        DAT_ffff7916 = 0x42;
      }
    }
    else {
      DAT_ffff7916 = 0x41;
    }
  }
  if (DAT_ffff7902 == '\0' && DAT_ffff7903 == '\0') {
    if ((DAT_ffff7907 == '\x01') || (DAT_ffff7907 == '\x02')) {
      iVar3 = lookup_1d(&map1d_19180,(int)engine_rpm);
      DAT_ffff5826 = (ushort)iVar3;
    }
    else if (DAT_ffff7907 == '\x04') {
      iVar3 = lookup_1d(&map1d_1912c,(int)engine_rpm);
      DAT_ffff7d76 = (short)iVar3;
      iVar3 = lookup_1d(&map1d_19174,(int)engine_rpm);
      DAT_ffff5826 = (ushort)iVar3;
    }
    else if (DAT_ffff7d76 == 0) {
      if (regen_enable == 0) {
        if (assist_permit == 0) {
          if (torque_request_drive < 0) {
            iVar3 = lookup_1d(&map1d_19168,(int)engine_rpm);
            DAT_ffff5826 = (ushort)iVar3;
          }
          else {
            iVar3 = lookup_1d(&map1d_1915c,(int)engine_rpm);
            DAT_ffff5826 = (ushort)iVar3;
          }
        }
        else if (torque_request_drive < 0) {
          iVar3 = lookup_1d(&map1d_19150,(int)engine_rpm);
          DAT_ffff5826 = (ushort)iVar3;
        }
        else {
          iVar3 = lookup_1d(&map_assist_ramp_gain_inf,(int)engine_rpm);
          DAT_ffff5826 = (ushort)iVar3;
        }
      }
      else {
        iVar3 = lookup_1d(&map1d_1918c,(int)engine_rpm);
        DAT_ffff5826 = (ushort)iVar3;
      }
    }
    else {
      iVar3 = lookup_1d(&map1d_19138,(int)engine_rpm);
      DAT_ffff5826 = (ushort)iVar3;
    }
    iVar3 = lowpass_s16(torque_request_115,(uint *)&DAT_ffff43e4,motor_target_unfiltered,
                        DAT_ffff5826);
    iVar3 = (int)(short)iVar3;
    if (assist_permit == 0 && regen_enable == 0) {
      DAT_ffff7918 = 1;
      DAT_ffff7919 = 0;
      DAT_ffff7917 = 0;
    }
    else {
      DAT_ffff7918 = 0;
      DAT_ffff7917 = 0;
      DAT_ffff7919 = 1;
    }
  }
  else {
    DAT_ffff7918 = 0;
    DAT_ffff7917 = 1;
    DAT_ffff7919 = 0;
    iVar3 = (int)motor_target_unfiltered;
  }
  iVar3 = clamp(iVar3,(int)motor_cmd_min,(int)motor_cmd_max);
  torque_request_drive = (short)iVar3;
  if (DAT_ffff78e4 == '\0') {
    iVar3 = min_s((int)motor_target_unfiltered,0);
    DAT_ffff5930 = 0;
    DAT_ffff592e = (short)iVar3;
  }
  else if ((DAT_ffff7902 == '\0' && regen_enable == 0) && (torque_request_drive < 1)) {
    map = &map1d_1bacc;
    if (assist_permit != 0) {
      map = &map1d_1bad8;
    }
    iVar3 = lookup_1d(map,(int)engine_rpm_ima_inf);
    iVar3 = lowpass_s16(DAT_ffff592e,(uint *)&DAT_ffff43e8,motor_target_unfiltered,(ushort)iVar3);
    iVar3 = clamp((int)(short)iVar3,(int)motor_cmd_min,0);
    DAT_ffff5930 = (short)iVar3;
    DAT_ffff592e = DAT_ffff5930;
  }
  else {
    DAT_ffff5930 = 0;
    DAT_ffff592e = 0;
  }
  iVar3 = sat_s16((int)total_torque_demand_limited - (int)motor_share);
  engine_torque_target = (short)iVar3;
  iVar3 = sat_s16((int)engine_torque_target - (int)DAT_ffff5930);
  DAT_ffff58e2 = (short)iVar3;
  iVar3 = sat_s16((int)DAT_ffff58e2 - (int)DAT_ffff58c6);
  DAT_ffff589c = (short)iVar3;
  iVar3 = mul_div_s32((int)DAT_ffff589c,(int)&PTR_DAT_00008000,(uint)DAT_ffff4d36);
  iVar4 = mul_div_s32(DAT_ffff4d36 - 0x8000,(int)DAT_ffff58cc,(uint)DAT_ffff4d36);
  iVar3 = sat_s16(iVar3 + iVar4);
  iStack_74 = (int)cal_19de8;
  DAT_ffff589e = (short)iVar3;
  iStack_70 = (int)cal_19dea;
  bVar1 = true;
  iVar4 = 1;
  iVar3 = 0xf;
  do {
    if (!bVar1) break;
    unaff_r9 = (int)(iStack_74 + iStack_70 + (uint)(iStack_74 + iStack_70 < 0)) >> 1;
    iVar6 = (int)DAT_ffff58c2;
    if (DAT_ffff71b8 == '\0') {
      iStack_5c = 0;
      do {
        if (iVar6 <= (&cal_19e6e)[iStack_5c]) break;
        iStack_5c = iStack_5c + 1;
      } while (iStack_5c < 0x14);
      if (iStack_5c == 0) {
        iVar6 = lookup_1d(_DAT_00024118,unaff_r9);
      }
      else if (iStack_5c == 0x14) {
        iVar6 = lookup_1d((map1d *)torque_to_load_map_list_inf[iStack_5c + 0x13],unaff_r9);
      }
      else {
        iVar7 = lookup_1d((map1d *)torque_to_load_map_list_inf[iStack_5c + 0x13],unaff_r9);
        iVar8 = lookup_1d(*(map1d **)(&DAT_00024118 + iStack_5c * 4),unaff_r9);
        iVar6 = interpolate((int)(&cal_19e6c)[iStack_5c],iVar7,(int)(&cal_19e6e)[iStack_5c],iVar8,
                            iVar6);
      }
    }
    else {
      iStack_6c = 0;
      do {
        if (iVar6 <= (&cal_19e46)[iStack_6c]) break;
        iStack_6c = iStack_6c + 1;
      } while (iStack_6c < 0x14);
      if (iStack_6c == 0) {
        iVar6 = lookup_1d(_DAT_00024168,unaff_r9);
      }
      else if (iStack_6c == 0x14) {
        iVar6 = lookup_1d(*(map1d **)(&DAT_00024164 + iStack_6c * 4),unaff_r9);
      }
      else {
        iVar7 = lookup_1d(*(map1d **)(&DAT_00024164 + iStack_6c * 4),unaff_r9);
        iVar8 = lookup_1d(*(map1d **)(&DAT_00024168 + iStack_6c * 4),unaff_r9);
        iVar6 = interpolate((int)(&cal_19e44)[iStack_6c],iVar7,(int)(&cal_19e46)[iStack_6c],iVar8,
                            iVar6);
      }
    }
    if ((iVar6 == DAT_ffff589e) || (iVar4 == 0xf)) {
      bVar1 = false;
    }
    else if (DAT_ffff589e < iVar6) {
      iStack_74 = unaff_r9;
    }
    else {
      iStack_70 = unaff_r9;
    }
    iVar3 = iVar3 + -1;
    iVar4 = iVar4 + 1;
  } while (iVar3 != 0);
  DAT_ffff589a = (short)unaff_r9;
  DAT_ffff5898 = driver_load_request_value;
  iVar3 = lookup_2d(&map2d_19364,(int)engine_rpm_ima_inf,(int)driver_load_request_value);
  DAT_ffff582a = (short)iVar3;
  DAT_ffff5828 = DAT_ffff582a;
  if (DAT_ffff582a < driver_load_request_value) {
    DAT_ffff5828 = driver_load_request_value;
  }
  DAT_ffff582e = DAT_ffff5828 - driver_load_request_value;
  iVar3 = (int)DAT_ffff589a - (int)DAT_ffff5898;
  if (DAT_ffff5930 < 0) {
    iVar3 = min_s(iVar3,(int)DAT_ffff582e);
  }
  else if (DAT_ffff7911 == '\0') {
    iVar3 = 0;
  }
  else if (DAT_ffff7902 == '\0') {
    iVar3 = min_s(iVar3,(int)DAT_ffff582e);
  }
  DAT_ffff582c = (undefined2)iVar3;
  if (DAT_ffff6e9c == '\0') {
    iVar3 = (int)DAT_ffff58c2;
    iVar4 = (int)DAT_ffff47ce;
    if (DAT_ffff71b8 == '\0') {
      if (cal_19e6e < iVar3) {
        if (iVar3 < cal_19e94) {
          iVar7 = 1;
          bVar1 = true;
          iVar6 = 0;
          iVar5 = 2;
          iVar8 = 4;
          do {
            sStack_36 = (short)iVar6;
            if (!bVar1) break;
            if (iVar3 <= *(short *)((int)&cal_19e6e + iVar5)) {
              iVar6 = lookup_1d(*(map1d **)((int)&cal_24204 + iVar8),iVar4);
              y1 = lookup_1d(*(map1d **)((int)&cal_24208 + iVar8),iVar4);
              iVar6 = interpolate((int)*(short *)((int)&cal_19e6c + iVar5),iVar6,
                                  (int)*(short *)((int)&cal_19e6e + iVar5),y1,iVar3);
              bVar1 = false;
            }
            sStack_36 = (short)iVar6;
            iVar7 = iVar7 + 1;
            iVar8 = iVar8 + 4;
            iVar5 = iVar5 + 2;
          } while (iVar7 < 0x14);
        }
        else {
          iVar3 = lookup_1d((map1d *)cal_24254,iVar4);
          sStack_36 = (short)iVar3;
        }
      }
      else {
        iVar3 = lookup_1d((map1d *)cal_24208,iVar4);
        sStack_36 = (short)iVar3;
      }
      DAT_ffff58b0 = sStack_36;
    }
    else {
      psVar9 = &cal_19e46;
      iVar6 = 0;
      if (cal_19e46 < iVar3) {
        if (iVar3 < cal_19e6c) {
          bVar1 = true;
          iVar8 = 0x13;
          iVar7 = 4;
          do {
            sVar2 = (short)iVar6;
            if (!bVar1) break;
            if (iVar3 <= psVar9[1]) {
              iVar6 = lookup_1d(*(map1d **)((int)&cal_24254 + iVar7),iVar4);
              iVar5 = lookup_1d(*(map1d **)((int)&cal_24258 + iVar7),iVar4);
              iVar6 = interpolate((int)*psVar9,iVar6,(int)psVar9[1],iVar5,iVar3);
              bVar1 = false;
            }
            iVar8 = iVar8 + -1;
            psVar9 = psVar9 + 1;
            iVar7 = iVar7 + 4;
            sVar2 = (short)iVar6;
          } while (iVar8 != 0);
        }
        else {
          iVar3 = lookup_1d((map1d *)cal_242a4,iVar4);
          sVar2 = (short)iVar3;
        }
      }
      else {
        iVar3 = lookup_1d((map1d *)cal_24258,iVar4);
        sVar2 = (short)iVar3;
      }
      DAT_ffff58b0 = sVar2;
    }
    if (fuel_cut_reported == 0 && DAT_ffff7217 == '\0') {
      uVar10 = (int)DAT_ffff58cc * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4d36);
      if ((int)uVar10 < 0) {
        uVar10 = uVar10 + 0x7fff;
      }
      uVar11 = (int)DAT_ffff58b0 * (uint)DAT_ffff4d36;
      if ((int)uVar11 < 0) {
        uVar11 = uVar11 + 0x7fff;
      }
      iVar3 = sat_s16(((uint)((uVar10 & 0x80000000) != 0) * -0x10000 | (uVar10 & 0x7fffffff) >> 0xf)
                      + ((uint)((uVar11 & 0x80000000) != 0) * -0x10000 |
                        (uVar11 & 0x7fffffff) >> 0xf) + (int)DAT_ffff58c6);
      DAT_ffff58ae = (short)iVar3;
    }
    else {
      DAT_ffff58ae = DAT_ffff58da;
    }
    iVar3 = sat_s16((int)DAT_ffff58ae + (int)motor_torque_actual);
    DAT_ffff58ac = (undefined2)iVar3;
  }
  else {
    DAT_ffff58b0 = 0;
    DAT_ffff58ae = 0;
    DAT_ffff58ac = 0;
  }
  return;
}

/* ---- assist_candidates at 0x88374, called by: ima_torque_drive */
/* [verified] four assist candidates, assist permit and the EV pedal/regen permit FFFF78E7 */

void assist_candidates(void)

{
  int iVar1;
  short sVar5;
  short sVar6;
  uint uVar2;
  int iVar3;
  int iVar4;
  map1d *map;
  undefined1 uVar7;
  
  FUN_00086d80();
  ev_budget_to_load_and_compare();
  iVar1 = sat_s16((int)DAT_ffff58de + (int)cal_1946c);
  DAT_ffff583e = (short)iVar1;
  iVar1 = sat_s16((int)DAT_ffff58de + (int)cal_1946e);
  DAT_ffff5840 = (short)iVar1;
  iVar1 = sat_s16((int)engine_friction_torque_inf + (int)motor_window_min);
  DAT_ffff5842 = (short)iVar1;
  if (ev_inhibit_regen_window == 0) {
    sVar5 = DAT_ffff583e;
  }
  else {
    sVar5 = DAT_ffff5840;
  }
  ev_inhibit_regen_window = sVar5 <= DAT_ffff5842;
  ev_permit_pedal_and_regen =
       ((DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') &&
       (pedal_pressed == 0 || ev_demand_above_budget == 0)) && !(bool)ev_inhibit_regen_window;
  DAT_ffff78e9 = fuel_cut_state == 4;
  FUN_00088908();
  regen_target_inf();
  sVar5 = cal_196b8;
  if (DAT_ffff790c != '\0') {
    sVar5 = cal_196ba;
  }
  DAT_ffff790c = sVar5 <= soc;
  if (DAT_ffff78ee == '\0') {
    assist_candidate_cruise = 0;
  }
  else {
    iVar1 = lookup_1d(&map1d_1b244,(int)DAT_ffff5780);
    DAT_ffff58ec = (ushort)iVar1;
    if (ev_budget_alt_select == 0 && DAT_ffff790c == '\0') {
      iVar1 = lookup_2d(&map_cruise_assist_alt,(int)engine_rpm_ima_inf,(int)map_minus_baro);
      map = &map_cruise_assist_soc_gain_alt;
      DAT_ffff58ea = (short)iVar1;
    }
    else {
      iVar1 = lookup_2d(&map_cruise_assist,(int)engine_rpm_ima_inf,(int)map_minus_baro);
      map = &map_cruise_assist_soc_gain;
      DAT_ffff58ea = (short)iVar1;
    }
    uVar2 = lookup_1d(map,(int)soc);
    DAT_ffff58ee = (undefined2)uVar2;
    iVar1 = mul_div_s32(uVar2 & 0xffff,(int)DAT_ffff58ea * (uint)DAT_ffff58ec,0x40000000);
    iVar3 = lookup_1d(&map1d_1b250,(int)engine_rpm_ima_inf);
    iVar4 = clamp_0_32767((int)pedal_or_cruise_load_value - (int)DAT_ffff584a);
    DAT_ffff58e4 = (short)iVar4;
    iVar3 = iVar3 * DAT_ffff58e4;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xfff;
    }
    iVar3 = clamp_0_32767((int)((ulonglong)((longlong)iVar3 * 0x100000) >> 0x20));
    DAT_ffff58e6 = (short)iVar3;
    if (charge_torque_value_inf < 1) {
      iVar3 = lookup_1d(&map1d_1b274,(int)DAT_ffff58e6);
      if (iVar3 < 0x4001) {
        uVar2 = (int)charge_torque_value_inf * (0x4000 - iVar3);
        if ((int)uVar2 < 0) {
          uVar2 = uVar2 + 0x3fff;
        }
        uVar2 = ((uint)((uVar2 & 0x80000000) != 0) * -2 | (uint)((uVar2 & 0x40000000) != 0)) << 0x10
                | (uVar2 & 0x3fffffff) >> 0xe;
      }
      else {
        uVar2 = iVar1 * (iVar3 + -0x4000);
        if ((int)uVar2 < 0) {
          uVar2 = uVar2 + 0x3fff;
        }
        uVar2 = ((uint)((uVar2 & 0x80000000) != 0) * -2 | (uint)((uVar2 & 0x40000000) != 0)) << 0x10
                | (uVar2 & 0x3fffffff) >> 0xe;
      }
    }
    else {
      iVar3 = lookup_1d(&map1d_1b280,(int)DAT_ffff58e6);
      iVar1 = mul_div_s32(iVar3,iVar1,(int)&PTR_DAT_00008000);
      iVar3 = mul_div_s32((int)&PTR_DAT_00008000 - iVar3,(int)charge_torque_value_inf,
                          (int)&PTR_DAT_00008000);
      uVar2 = iVar1 + iVar3;
    }
    iVar1 = clamp(uVar2,-0x8000,(int)motor_window_max);
    assist_candidate_cruise = (short)iVar1;
  }
  iVar1 = lookup_1d(&map1d_1b400,(int)engine_rpm);
  DAT_ffff58fe = (short)iVar1;
  iVar1 = lookup_1d(&map1d_1b40c,(int)engine_rpm);
  if (motor_window_max < 0) {
    DAT_ffff5902 = 0;
  }
  else {
    iVar1 = clamp(iVar1,0,(int)motor_window_max);
    DAT_ffff5902 = (short)iVar1;
  }
  if (DAT_ffff78f9 == '\0') {
    sVar5 = 0;
  }
  else {
    sVar5 = DAT_ffff5902;
    if ((int)DAT_ffff5880 < (int)DAT_ffff58fe) {
      iVar1 = interpolate((int)DAT_ffff5880,0,(int)DAT_ffff58fe,(int)DAT_ffff5902,
                          (int)pedal_or_cruise_load_value);
      sVar5 = (short)iVar1;
    }
  }
  if (DAT_ffff790e == '\0') {
    sVar6 = cal_1b2dc;
  }
  else {
    sVar6 = cal_1b2de;
  }
  iVar1 = (int)engine_rpm;
  DAT_ffff790e = sVar6 < iVar1;
  if (DAT_ffff790f == '\0') {
    sVar6 = cal_1b2d8;
  }
  else {
    sVar6 = cal_1b2da;
  }
  DAT_ffff790f = sVar6 <= iVar1;
  if (DAT_ffff7910 == '\0') {
    sVar6 = cal_1b2e0;
  }
  else {
    sVar6 = cal_1b2e2;
  }
  DAT_ffff7910 = sVar6 <= vehicle_speed;
  assist_candidate_rpm_inf = sVar5;
  if ((!(bool)DAT_ffff7910 & DAT_ffff78f5 & DAT_ffff790e & !(bool)DAT_ffff790f) == 0) {
    assist_candidate_wot_inf = 0;
  }
  else {
    iVar1 = lookup_1d(&map_wot_assist_rpm_inf,iVar1);
    DAT_ffff58f8 = (short)iVar1;
    uVar2 = lookup_1d(&map_wot_assist_speed_inf,(int)vehicle_speed);
    DAT_ffff58fa = (undefined2)uVar2;
    uVar2 = (int)DAT_ffff58f8 * (uVar2 & 0xffff);
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 0x7fff;
    }
    iVar1 = (int)motor_window_max;
    if (iVar1 < 0) {
      iVar1 = 0;
    }
    iVar1 = clamp((uint)((uVar2 & 0x80000000) != 0) * -0x10000 | (uVar2 & 0x7fffffff) >> 0xf,0,iVar1
                 );
    assist_candidate_wot_inf = (short)iVar1;
  }
  if (DAT_ffff78f6 == '\0') {
    sVar5 = 0;
  }
  else {
    iVar3 = lookup_1d(&map1d_1b364,(int)pedal_load);
    iVar1 = lookup_1d(&map1d_1b37c,(int)vehicle_speed);
    iVar4 = lookup_1d(&map1d_1b370,(int)engine_rpm_ima_inf);
    if (iVar4 < iVar1) {
      iVar1 = iVar4;
    }
    uVar2 = iVar1 * iVar3;
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 0x7fff;
    }
    sVar5 = 0;
    if (-1 < motor_window_max) {
      iVar1 = clamp((uint)((uVar2 & 0x80000000) != 0) * -0x10000 | (uVar2 & 0x7fffffff) >> 0xf,0,
                    (int)motor_window_max);
      sVar5 = (short)iVar1;
    }
  }
  assist_candidate_speed_inf = sVar5;
  uVar2 = lookup_1d(&map_assist_cap_vs_speed_inf,(int)vehicle_speed);
  DAT_ffff58f4 = (undefined2)uVar2;
  uVar2 = (int)motor_window_max * (uVar2 & 0xffff);
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 + 0x7fff;
  }
  iVar1 = sat_s16((uint)((uVar2 & 0x80000000) != 0) * -0x10000 | (uVar2 & 0x7fffffff) >> 0xf);
  DAT_ffff58f0 = (short)iVar1;
  if (assist_permit == 0) {
    uVar7 = 0;
    assist_selected = 0;
  }
  else {
    if (DAT_ffff78ee == '\0') {
      iVar1 = 0;
    }
    else {
      iVar1 = (int)assist_candidate_cruise;
    }
    uVar7 = DAT_ffff78ee != '\0';
    if ((DAT_ffff78f9 != '\0') && (iVar1 <= assist_candidate_rpm_inf)) {
      uVar7 = 2;
      iVar1 = (int)assist_candidate_rpm_inf;
    }
    if ((DAT_ffff78f5 != 0) && (iVar1 <= assist_candidate_wot_inf)) {
      uVar7 = 3;
      iVar1 = (int)assist_candidate_wot_inf;
    }
    if ((DAT_ffff78f6 != '\0') && (iVar1 <= assist_candidate_speed_inf)) {
      uVar7 = 4;
      iVar1 = (int)assist_candidate_speed_inf;
    }
    iVar1 = min_s(iVar1,(int)DAT_ffff58f0);
    assist_selected = (short)iVar1;
  }
  DAT_ffff790d = uVar7;
  if (regen_enable == 0) {
    iVar1 = 0;
  }
  else if ((int)pedal_or_cruise_load_value < (int)pedal_blend_threshold_inf) {
    iVar1 = mul_div_s32((int)pedal_or_cruise_load_value,(int)&PTR_DAT_00008000,
                        (int)pedal_blend_threshold_inf);
    uVar2 = min_s(iVar1,(int)&PTR_DAT_00008000);
    DAT_ffff5928 = (undefined2)uVar2;
    uVar2 = (int)DAT_ffff5916 * ((int)&PTR_DAT_00008000 - (uVar2 & 0xffff)) +
            (int)DAT_ffff58a6 * (uVar2 & 0xffff);
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 0x7fff;
    }
    DAT_ffff5924 = (short)((uVar2 & 0x7fffffff) >> 0xf);
    iVar1 = (int)DAT_ffff5924;
    if (fuel_cut_reported == 0) {
      iVar1 = lookup_1d(&map1d_1ba98,(int)vehicle_speed);
      iVar1 = mul_div_s32((int)DAT_ffff58d0 - (int)DAT_ffff58da,iVar1,(int)&PTR_DAT_00008000);
      iVar1 = DAT_ffff5924 - iVar1;
    }
  }
  else {
    if (DAT_ffff7907 == '\x03') {
      DAT_ffff58be = engine_friction_torque_inf;
    }
    else if ((DAT_ffff7907 == '\x02') || (DAT_ffff7907 == '\x04')) {
      DAT_ffff58be = DAT_ffff58de;
    }
    else if (DAT_ffff7907 == '\x01') {
      DAT_ffff58be = DAT_ffff58d0;
    }
    else {
      DAT_ffff58be = engine_torque_demand_inf;
    }
    iVar1 = sat_s16((int)engine_torque_demand_inf - (int)DAT_ffff58be);
    DAT_ffff5924 = (short)iVar1;
    iVar1 = (int)DAT_ffff5924;
  }
  iVar1 = clamp(iVar1,(int)motor_window_min,(int)motor_window_max);
  regen_torque_target = (short)iVar1;
  return;
}

/* ---- total_torque_demand at 0x88a26, called by: ima_torque_drive */
/* [verified] clamps total demand to the CVT ceiling, writes FFFF58B8 */

int total_torque_demand(void)

{
  int iVar1;
  int local_c;
  
  if (regen_enable == 0) {
    engine_part_of_demand_inf = engine_torque_demand_inf;
    if (assist_permit == 0) {
      motor_part_of_demand_inf = 0;
    }
    else {
      iVar1 = clamp((int)assist_selected,0,0x7fff);
      motor_part_of_demand_inf = (short)iVar1;
    }
  }
  else {
    engine_part_of_demand_inf = DAT_ffff58c8;
    motor_part_of_demand_inf = regen_torque_target;
  }
  iVar1 = sat_s16((int)engine_part_of_demand_inf + (int)motor_part_of_demand_inf);
  total_torque_demand_raw = (short)iVar1;
  local_c = (int)total_torque_demand_raw;
  if (DAT_ffff6d4b == '\0') {
    DAT_ffff7d7a = cal_19470;
  }
  else if (DAT_ffff7d7a != 0) {
    if (cvt_echo_total_demand < local_c) {
      DAT_ffff78eb = 1;
      DAT_ffff5844 = cvt_echo_total_demand;
      local_c = (int)cvt_echo_total_demand;
      goto LAB_00088ab0;
    }
  }
  DAT_ffff78eb = 0;
LAB_00088ab0:
  if (vsa_status == 1) {
    DAT_ffff58ba = demand_floor_45xx_inf;
    if (demand_floor_45xx_inf < local_c) {
      DAT_ffff790b = 0;
      DAT_ffff7909 = 0;
      DAT_ffff790a = 0;
    }
    else {
      DAT_ffff7909 = 1;
      DAT_ffff790a = 0;
      DAT_ffff790b = 1;
      local_c = (int)demand_floor_45xx_inf;
    }
  }
  else if (vsa_status == 2) {
    iVar1 = lookup_1d(&map1d_19e38,(int)engine_rpm_ima_inf);
    DAT_ffff58bc = (short)iVar1;
    iVar1 = clamp((int)demand_floor_45xx_inf,(int)DAT_ffff58bc,0x7fff);
    DAT_ffff58ba = (short)iVar1;
    if (local_c < DAT_ffff58ba) {
      DAT_ffff790b = 0;
      DAT_ffff7909 = 0;
      DAT_ffff790a = 0;
    }
    else {
      DAT_ffff7909 = 0;
      DAT_ffff790b = 1;
      DAT_ffff790a = 1;
      local_c = (int)DAT_ffff58ba;
    }
  }
  else {
    DAT_ffff790b = 0;
    DAT_ffff7909 = 0;
    DAT_ffff790a = 0;
  }
  if (DAT_ffff6cc4 == '\0') {
    iVar1 = min_s(local_c,(int)cvt_torque_ceiling);
    total_torque_demand_limited = (short)iVar1;
    return iVar1;
  }
  if (DAT_ffff71b8 == '\0') {
    iVar1 = clamp(local_c,(int)DAT_ffff58de,(int)cvt_torque_ceiling);
    total_torque_demand_limited = (short)iVar1;
    return iVar1;
  }
  iVar1 = clamp(local_c,(int)DAT_ffff58dc,(int)cvt_torque_ceiling);
  total_torque_demand_limited = (short)iVar1;
  return iVar1;
}

/* ---- driver_torque_demand_inf at 0x88b84, called by: ima_torque_drive */
/* [inferred]  */

void driver_torque_demand_inf(void)

{
  short *psVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  map2d *map;
  int iVar6;
  uint uVar7;
  
  DAT_ffff58c2 = engine_rpm;
  iVar2 = clamp_0_32767((int)DAT_ffff5220 - (int)DAT_ffff5064);
  DAT_ffff58c0 = (short)iVar2;
  uVar3 = sat_u16(((int)DAT_ffff58c0 << 0xe) / (int)cal_19e44);
  DAT_ffff58d6 = (ushort)uVar3;
  iVar2 = (int)driver_load_request_value;
  if (DAT_ffff71b8 == '\0') {
    iVar4 = (int)DAT_ffff58c2;
    if (cal_19e6e < iVar4) {
      if (iVar4 < cal_19e94) {
        iVar6 = 1;
        if (cal_19e70 < iVar4) {
          iVar5 = 2;
          do {
            psVar1 = (short *)((int)&cal_19e70 + iVar5);
            iVar6 = iVar6 + 1;
            iVar5 = iVar5 + 2;
          } while (*psVar1 < iVar4);
        }
        iVar5 = lookup_1d((map1d *)(&cal_242f4)[iVar6],iVar2);
        iVar2 = lookup_1d((map1d *)(&cal_242f8)[iVar6],iVar2);
        iVar2 = interpolate((int)(&cal_19e6c)[iVar6],iVar5,(int)(&cal_19e6e)[iVar6],iVar2,iVar4);
        DAT_ffff58d2 = (short)iVar2;
      }
      else {
        iVar2 = lookup_1d((map1d *)cal_24344,iVar2);
        DAT_ffff58d2 = (short)iVar2;
      }
    }
    else {
      iVar2 = lookup_1d((map1d *)cal_242f8,iVar2);
      DAT_ffff58d2 = (short)iVar2;
    }
    iVar2 = lookup_1d(&map1d_1ab58,(int)DAT_ffff58c2);
    DAT_ffff58cc = (short)iVar2;
    map = &map2d_1ad58;
  }
  else {
    iVar4 = (int)DAT_ffff58c2;
    if (cal_19e46 < iVar4) {
      if (iVar4 < cal_19e6c) {
        iVar6 = 1;
        if (cal_19e48 < iVar4) {
          iVar5 = 2;
          do {
            psVar1 = (short *)((int)&cal_19e48 + iVar5);
            iVar6 = iVar6 + 1;
            iVar5 = iVar5 + 2;
          } while (*psVar1 < iVar4);
        }
        iVar5 = lookup_1d((map1d *)(&cal_242a4)[iVar6],iVar2);
        iVar2 = lookup_1d((map1d *)(&cal_242a8)[iVar6],iVar2);
        iVar2 = interpolate((int)(&cal_19e44)[iVar6],iVar5,(int)(&cal_19e46)[iVar6],iVar2,iVar4);
        DAT_ffff58d2 = (short)iVar2;
      }
      else {
        iVar2 = lookup_1d((map1d *)cal_242f4,iVar2);
        DAT_ffff58d2 = (short)iVar2;
      }
    }
    else {
      iVar2 = lookup_1d((map1d *)cal_242a8,iVar2);
      DAT_ffff58d2 = (short)iVar2;
    }
    iVar2 = lookup_1d(&map1d_1ab4c,(int)DAT_ffff58c2);
    DAT_ffff58cc = (short)iVar2;
    map = &map2d_1ad44;
  }
  iVar2 = lookup_2d(map,(int)DAT_ffff58c2,(int)manifold_pressure_inf);
  DAT_ffff58c4 = (short)iVar2;
  uVar3 = (int)DAT_ffff58cc * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4d36);
  if ((int)uVar3 < 0) {
    uVar3 = uVar3 + 0x7fff;
  }
  uVar7 = (int)DAT_ffff58d2 * (uint)DAT_ffff4d36;
  if ((int)uVar7 < 0) {
    uVar7 = uVar7 + 0x7fff;
  }
  iVar2 = sat_s16(((uint)((uVar3 & 0x80000000) != 0) * -0x10000 | (uVar3 & 0x7fffffff) >> 0xf) +
                  ((uint)((uVar7 & 0x80000000) != 0) * -0x10000 | (uVar7 & 0x7fffffff) >> 0xf));
  DAT_ffff58d4 = (short)iVar2;
  if (cylinder_idle_state == 4) {
    iVar2 = lookup_1d(&map1d_1ab40,(int)engine_rpm);
    DAT_ffff58c6 = 0;
    DAT_ffff7d88 = (short)iVar2;
  }
  else if (DAT_ffff7d88 == 0) {
    uVar3 = (int)DAT_ffff58c4 * (uint)DAT_ffff58d6;
    if ((int)uVar3 < 0) {
      uVar3 = uVar3 + 0x3fff;
    }
    iVar2 = sat_s16(((uint)((uVar3 & 0x80000000) != 0) * -2 | (uint)((uVar3 & 0x40000000) != 0)) <<
                    0x10 | (uVar3 & 0x3fffffff) >> 0xe);
    DAT_ffff58c6 = (short)iVar2;
  }
  else {
    DAT_ffff58c6 = 0;
  }
  iVar2 = sat_s16((int)DAT_ffff58d4 + (int)DAT_ffff58c6);
  engine_torque_demand_inf = (short)iVar2;
  DAT_ffff58c8 = engine_torque_demand_inf;
  if (fuel_cut_reported != 0) {
    DAT_ffff58c8 = DAT_ffff58da;
  }
  iVar2 = (int)idle_control_load_inf;
  iVar4 = (int)DAT_ffff58c2;
  if (cal_19e6e < iVar4) {
    if (iVar4 < cal_19e94) {
      iVar6 = 1;
      if (cal_19e70 < iVar4) {
        iVar5 = 2;
        do {
          psVar1 = (short *)((int)&cal_19e70 + iVar5);
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + 2;
        } while (*psVar1 < iVar4);
      }
      iVar5 = lookup_1d((map1d *)(&cal_242f4)[iVar6],iVar2);
      iVar2 = lookup_1d((map1d *)(&cal_242f8)[iVar6],iVar2);
      iVar2 = interpolate((int)(&cal_19e6c)[iVar6],iVar5,(int)(&cal_19e6e)[iVar6],iVar2,iVar4);
      DAT_ffff58ce = (short)iVar2;
    }
    else {
      iVar2 = lookup_1d((map1d *)cal_24344,iVar2);
      DAT_ffff58ce = (short)iVar2;
    }
  }
  else {
    iVar2 = lookup_1d((map1d *)cal_242f8,iVar2);
    DAT_ffff58ce = (short)iVar2;
  }
  uVar3 = (int)DAT_ffff58cc * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4d36);
  if ((int)uVar3 < 0) {
    uVar3 = uVar3 + 0x7fff;
  }
  uVar7 = (int)DAT_ffff58ce * (uint)DAT_ffff4d36;
  if ((int)uVar7 < 0) {
    uVar7 = uVar7 + 0x7fff;
  }
  iVar2 = sat_s16(((uint)((uVar3 & 0x80000000) != 0) * -0x10000 | (uVar3 & 0x7fffffff) >> 0xf) +
                  ((uint)((uVar7 & 0x80000000) != 0) * -0x10000 | (uVar7 & 0x7fffffff) >> 0xf));
  DAT_ffff58d0 = (short)iVar2;
  return;
}

/* ---- friction_torques_inf at 0x88fa4, called by: ima_torque_drive */
/* [inferred] engine friction and pumping torque tables */

void friction_torques_inf(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = lookup_1d(&map1d_1ae48,(int)engine_rpm);
  iVar2 = lookup_1d(&map1d_1ae54,(int)engine_rpm);
  iVar1 = interpolate((int)cal_1ad6e,iVar2,(int)cal_1ad6c,iVar1,(int)baro_pressure_inf);
  DAT_ffff58dc = (short)iVar1;
  iVar1 = lookup_1d(&map1d_1ae60,(int)engine_rpm);
  iVar2 = lookup_1d(&map1d_1ae6c,(int)engine_rpm);
  iVar1 = interpolate((int)cal_1ad72,iVar2,(int)cal_1ad70,iVar1,(int)baro_pressure_inf);
  DAT_ffff58de = (short)iVar1;
  iVar1 = lookup_1d(&map_engine_friction_inf,(int)engine_rpm);
  engine_friction_torque_inf = (short)iVar1;
  if (DAT_ffff7907 == '\x03') {
    DAT_ffff58da = (short)iVar1;
  }
  else if (DAT_ffff71b8 == '\0') {
    DAT_ffff58da = DAT_ffff58de;
  }
  else {
    DAT_ffff58da = DAT_ffff58dc;
  }
  return;
}

/* ---- torque_windows at 0x89654, called by: ima_manager */
/* [verified] motor torque windows 594C/594E and the EV torque budget */

void torque_windows(void)

{
  short sVar3;
  short extraout_r0;
  int iVar1;
  short extraout_r0_00;
  int iVar2;
  map2d *map;
  int x;
  
  torque_windows_from_169_inf();
  charge_torque_inf();
  if (torque_request_zero == 0) {
    iVar1 = sat_s16((int)battery_power_cap_assist - (int)accessory_power_filtered);
    sVar3 = battery_to_shaft_power((int)(short)iVar1,(int)hv_voltage,(int)motor_rpm);
    DAT_ffff5946 = power_to_torque((int)sVar3,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
    iVar1 = sat_s16((int)battery_power_cap_regen - (int)accessory_power_filtered);
    sVar3 = battery_to_shaft_power((int)(short)iVar1,(int)hv_voltage,(int)motor_rpm);
    DAT_ffff5950 = power_to_torque((int)sVar3,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
  }
  else {
    DAT_ffff5946 = 0;
    DAT_ffff5950 = 0;
  }
  iVar1 = sat_s16((int)battery_power_cap_assist - (int)battery_power_filtered);
  extraout_r0 = (short)iVar1;
  DAT_ffff5956 = extraout_r0;
  if ((DAT_ffff78db == '\0') || (DAT_ffff7965 == '\x02')) {
    DAT_ffff5958 = 0;
    DAT_ffff43ec = 0;
  }
  else {
    if (DAT_ffff5760 == 0x10) {
      DAT_ffff5954 = DAT_ffff5768;
      DAT_ffff5952 = DAT_ffff576a;
    }
    else {
      iVar1 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
      DAT_ffff5954 = (short)iVar1;
      iVar1 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
      DAT_ffff5952 = (short)iVar1;
    }
    DAT_ffff5958 = FUN_00082d72(&DAT_ffff43ec,(int)DAT_ffff5956,(int)DAT_ffff5954,(int)DAT_ffff5952,
                                0,(int)cal_1bcec,0);
  }
  iVar1 = sat_s16((int)battery_power_cap_regen - (int)battery_power_filtered);
  extraout_r0_00 = (short)iVar1;
  DAT_ffff595e = extraout_r0_00;
  if ((DAT_ffff78db == '\0') || (DAT_ffff7965 == '\x01')) {
    DAT_ffff5960 = 0;
    DAT_ffff43f0 = 0;
  }
  else {
    if (DAT_ffff5760 == 0x20) {
      DAT_ffff595c = DAT_ffff5768;
      DAT_ffff595a = DAT_ffff576a;
    }
    else {
      iVar1 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
      DAT_ffff595c = (short)iVar1;
      iVar1 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
      DAT_ffff595a = (short)iVar1;
    }
    DAT_ffff5960 = FUN_00082d72(&DAT_ffff43f0,(int)DAT_ffff595e,(int)DAT_ffff595c,(int)DAT_ffff595a,
                                (int)cal_1bcee,0,0);
  }
  iVar1 = sat_s16((int)DAT_ffff5946 + (int)DAT_ffff5958);
  DAT_ffff5948 = (short)iVar1;
  iVar2 = sat_s16((int)DAT_ffff5950 + (int)DAT_ffff5960);
  x = (int)(short)iVar2;
  iVar1 = (int)DAT_ffff5948;
  if (iVar1 < x) {
    if (DAT_ffff5958 < 0) {
      DAT_ffff7965 = 1;
      x = iVar1;
    }
    else {
      DAT_ffff7965 = 2;
      iVar1 = x;
    }
  }
  else {
    DAT_ffff7965 = 0;
  }
  DAT_ffff594a = (short)iVar2;
  iVar1 = clamp(iVar1,(int)motor_window2_min_inf,(int)motor_window2_max_inf);
  motor_window_max = (short)iVar1;
  iVar1 = clamp(x,(int)motor_window2_min_inf,(int)motor_window2_max_inf);
  if ((ev_budget_alt_select == 0) || (DAT_ffff7823 < 9)) {
    map = &map_ev_power_budget_alt;
  }
  else {
    map = &map_ev_power_budget;
  }
  motor_window_min = (short)iVar1;
  iVar1 = lookup_2d(map,(int)vehicle_speed,(int)soc);
  ev_torque_budget_raw = power_to_torque((int)(short)iVar1,(int)engine_rpm,(int)motor_cmd_max,0);
  if (DAT_ffff7967 == '\0') {
    sVar3 = cal_1bd5e;
  }
  else {
    sVar3 = cal_1bd60;
  }
  DAT_ffff7967 = sVar3 <= soc;
  if (DAT_ffff7968 == '\0') {
    sVar3 = cal_1bd62;
  }
  else {
    sVar3 = cal_1bd64;
  }
  DAT_ffff7968 = sVar3 <= coolant_temp_inf;
  if ((DAT_ffff7836 == '\0' && (bool)DAT_ffff7967) && (bool)DAT_ffff7968) {
    iVar1 = min_s((int)ev_torque_budget_raw,(int)motor_window_max);
    ev_torque_budget = (short)iVar1;
  }
  else {
    ev_torque_budget = charge_torque_value_inf;
  }
  return;
}

/* ---- torque_windows_from_169_inf at 0x89934, called by: torque_windows */
/* [inferred] windows 5968/596A */

void torque_windows_from_169_inf(void)

{
  short sVar1;
  short extraout_r0;
  short extraout_r0_00;
  short extraout_r0_01;
  int iVar2;
  int iVar3;
  
  if (torque_request_zero == 0) {
    if (DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') {
      iVar2 = (int)battery_discharge_limit_169;
      iVar3 = (int)battery_charge_limit_169;
    }
    else {
      iVar2 = 0;
      iVar3 = 0;
    }
    iVar2 = sat_s16(iVar2 - accessory_power_filtered);
    iVar3 = sat_s16(iVar3 - accessory_power_filtered);
    sVar1 = battery_to_shaft_power((int)(short)iVar2,(int)hv_voltage,(int)motor_rpm);
    DAT_ffff5962 = power_to_torque((int)sVar1,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
    sVar1 = battery_to_shaft_power((int)(short)iVar3,(int)hv_voltage,(int)motor_rpm);
    DAT_ffff596c = power_to_torque((int)sVar1,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
  }
  else {
    DAT_ffff596c = 0;
    DAT_ffff5962 = 0;
  }
  iVar2 = 0;
  if (DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') {
    iVar2 = (int)battery_discharge_limit_169;
  }
  iVar2 = sat_s16(iVar2 - battery_power_filtered);
  extraout_r0 = (short)iVar2;
  DAT_ffff5972 = extraout_r0;
  if ((DAT_ffff78da == '\0') || (DAT_ffff7966 == '\x02')) {
    DAT_ffff5974 = 0;
    DAT_ffff43f4 = 0;
  }
  else {
    if (DAT_ffff5760 == 0x40) {
      DAT_ffff5970 = DAT_ffff5768;
      DAT_ffff596e = DAT_ffff576a;
    }
    else {
      iVar2 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
      DAT_ffff5970 = (short)iVar2;
      iVar2 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
      DAT_ffff596e = (short)iVar2;
    }
    DAT_ffff5974 = FUN_00082d72(&DAT_ffff43f4,(int)DAT_ffff5972,(int)DAT_ffff5970,(int)DAT_ffff596e,
                                0,(int)cal_1bd40,0);
  }
  iVar2 = 0;
  if (DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') {
    iVar2 = (int)battery_charge_limit_169;
  }
  iVar2 = sat_s16(iVar2 - battery_power_filtered);
  extraout_r0_00 = (short)iVar2;
  DAT_ffff597a = extraout_r0_00;
  if ((DAT_ffff78da == '\0') || (DAT_ffff7966 == '\x01')) {
    DAT_ffff597c = 0;
    DAT_ffff43f8 = 0;
  }
  else {
    if (DAT_ffff5760 == 0x80) {
      DAT_ffff5978 = DAT_ffff5768;
      DAT_ffff5976 = DAT_ffff576a;
    }
    else {
      iVar2 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
      DAT_ffff5978 = (short)iVar2;
      iVar2 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
      DAT_ffff5976 = (short)iVar2;
    }
    DAT_ffff597c = FUN_00082d72(&DAT_ffff43f8,(int)DAT_ffff597a,(int)DAT_ffff5978,(int)DAT_ffff5976,
                                (int)cal_1bd5c,0,0);
  }
  iVar2 = sat_s16((int)DAT_ffff5962 + (int)DAT_ffff5974);
  DAT_ffff5964 = (short)iVar2;
  iVar2 = sat_s16((int)DAT_ffff596c + (int)DAT_ffff597c);
  extraout_r0_01 = (short)iVar2;
  DAT_ffff5966 = extraout_r0_01;
  motor_window2_min_inf = extraout_r0_01;
  if (DAT_ffff5964 < extraout_r0_01) {
    if (DAT_ffff5974 < 0) {
      motor_window2_max_inf = DAT_ffff5964;
      motor_window2_min_inf = DAT_ffff5964;
      DAT_ffff7966 = 1;
    }
    else {
      DAT_ffff7966 = 2;
      motor_window2_max_inf = extraout_r0_01;
    }
  }
  else {
    motor_window2_max_inf = DAT_ffff5964;
    DAT_ffff7966 = 0;
  }
  return;
}

/* ---- charge_torque_inf at 0x89b3a, called by: torque_windows */
/* [inferred] writes FFFF5984 */

void charge_torque_inf(void)

{
  short sVar2;
  short extraout_r0;
  int iVar1;
  
  if (torque_request_zero == 0) {
    iVar1 = sat_s16((int)battery_power_target_inf - (int)accessory_power_filtered);
    sVar2 = battery_to_shaft_power((int)(short)iVar1,(int)hv_voltage,(int)motor_rpm);
    DAT_ffff5988 = power_to_torque((int)sVar2,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
    iVar1 = sat_s16((int)battery_power_target_inf - (int)battery_power_filtered);
    extraout_r0 = (short)iVar1;
    DAT_ffff5982 = extraout_r0;
    if (DAT_ffff78dc == '\0') {
      DAT_ffff43fc = 0;
      DAT_ffff5986 = 0;
    }
    else {
      if (DAT_ffff5760 == 8) {
        DAT_ffff5980 = DAT_ffff5768;
        DAT_ffff597e = DAT_ffff576a;
      }
      else {
        iVar1 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
        DAT_ffff5980 = (short)iVar1;
        iVar1 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
        DAT_ffff597e = (short)iVar1;
      }
      DAT_ffff5986 = FUN_00082d72(&DAT_ffff43fc,(int)DAT_ffff5982,(int)DAT_ffff5980,
                                  (int)DAT_ffff597e,(int)motor_cmd_max,(int)motor_cmd_min,
                                  (int)DAT_ffff5988);
    }
  }
  else {
    DAT_ffff43fc = 0;
    DAT_ffff5988 = 0;
    DAT_ffff5986 = 0;
  }
  iVar1 = sat_s16((int)DAT_ffff5988 + (int)DAT_ffff5986);
  charge_torque_value_inf = (short)iVar1;
  return;
}

/* ---- ima_manager at 0x89d86, called by: ican_task */
/* [verified] calls the IMA torque functions in order, then arbitrates the request FFFF5942 */

void ima_manager(void)

{
  bool bVar1;
  short sVar4;
  char cVar7;
  int iVar2;
  int iVar3;
  short sVar5;
  short sVar6;
  int iVar8;
  
  ima_torque_limits();
  ima_manager_step_2_inf();
  battery_power_limits();
  ima_mode_inputs_inf();
  torque_windows();
  ima_torque_drive();
  ima_torque_idle_start_stop();
  FUN_00082194();
  FUN_0008959a();
  FUN_000895b4();
  DAT_ffff7939 = (DAT_ffff6d78 != '\0' || DAT_ffff78b7 != '\0') || DAT_ffff7892 != '\0';
  if (torque_request_zero == 0) {
    if (select_torque_auto_stop == 0) {
      if (select_torque_drive == 0) {
        if (select_torque_idle == 0) {
          if (select_torque_start == 0) {
            torque_request_115 = 0;
          }
          else {
            torque_request_115 = torque_request_start;
          }
        }
        else {
          torque_request_115 = torque_request_idle;
        }
      }
      else {
        torque_request_115 = torque_request_drive;
      }
    }
    else {
      torque_request_115 = torque_request_auto_stop;
    }
  }
  else {
    torque_request_115 = 0;
  }
  bVar1 = (torque_request_zero == 0 &&
          ((DAT_ffff6d78 == '\0' && DAT_ffff78b7 == '\0') && DAT_ffff7892 == '\0')) &&
          DAT_ffff7948 == '\0';
  if (bVar1) {
    DAT_ffff5940 = DAT_ffff5706;
  }
  else {
    DAT_ffff5940 = 0;
  }
  DAT_ffff793b = bVar1 && 0 < DAT_ffff5706;
  DAT_ffff795e = DAT_ffff7804 == '\0';
  iVar8 = 0;
  if ((coolant_temp_inf < cal_1bce4) || (cal_1bce2 < coolant_temp_inf)) {
    DAT_ffff7960 = '\x01';
  }
  else {
    DAT_ffff7960 = '\0';
  }
  DAT_ffff795c = DAT_ffff7969 != '\0';
  DAT_ffff795f = brake_switch != 0;
  DAT_ffff795d = pedal_pressed != 0;
  DAT_ffff7961 = cal_1bce0 < vehicle_speed;
  if (DAT_ffff6d5b == '\0' && DAT_ffff6d59 == '\0') {
    if (DAT_ffff795b == '\0') {
      if (DAT_ffff7ab5 == '\x01') {
        DAT_ffff795b = '\x01';
      }
      else {
        DAT_ffff7958 = '\0';
        iVar8 = 1;
        DAT_ffff7d92 = cal_1bcde;
      }
    }
  }
  else {
    DAT_ffff7958 = '\0';
    iVar8 = 1;
    DAT_ffff7d92 = cal_1bcde;
  }
  if (iVar8 == 0) {
    if (DAT_ffff7958 == '\0') {
      if (DAT_ffff7d92 == 0) {
        iVar8 = 1;
      }
      else if (DAT_ffff7956 == '\0') {
        cVar7 = any_flag_in_list(&DAT_00024360);
        if (cVar7 == '\0') {
          DAT_ffff7956 = '\x01';
          iVar8 = 2;
        }
        else {
          DAT_ffff7956 = '\0';
          DAT_ffff7959 = '\0';
        }
      }
      else if ((bool)DAT_ffff795e || DAT_ffff7960 != '\0') {
        DAT_ffff7958 = '\x01';
        DAT_ffff7956 = '\0';
        DAT_ffff7959 = '\0';
      }
      else if ((((bool)DAT_ffff795c || (bool)DAT_ffff795f) || (bool)DAT_ffff795d) ||
               (bool)DAT_ffff7961) {
        DAT_ffff7959 = '\0';
      }
      else {
        iVar8 = 2;
      }
    }
    else {
      iVar8 = 1;
      DAT_ffff7d92 = cal_1bcde;
    }
  }
  if (iVar8 == 1) {
    if (engine_rpm <= cal_1bcd4) {
      DAT_ffff795b = '\0';
    }
    DAT_ffff7956 = '\0';
    DAT_ffff7959 = '\0';
  }
  else if (iVar8 == 2) {
    if (DAT_ffff7959 == '\0') {
      if ((engine_rpm < cal_1bcdc) || (cal_1bcda < engine_rpm)) {
        DAT_ffff795a = 1;
        DAT_ffff7959 = '\0';
      }
      else {
        iVar8 = 3;
      }
    }
    else if ((engine_rpm < cal_1bcd8) || (cal_1bcd6 < engine_rpm)) {
      DAT_ffff795a = 1;
      DAT_ffff7959 = '\0';
    }
    else {
      iVar8 = 3;
    }
  }
  if (iVar8 == 3) {
    DAT_ffff795a = 0;
    iVar8 = abs_s16((int)DAT_ffff483a);
    if (cal_1bcd2 < (short)iVar8) {
      DAT_ffff7957 = 1;
      DAT_ffff7959 = '\0';
    }
    else {
      DAT_ffff7957 = 0;
      DAT_ffff7959 = '\x01';
    }
  }
  bVar1 = false;
  if (DAT_ffff7ab5 == '\x03') {
    DAT_ffff7954 = '\x01';
  }
  else if (DAT_ffff7954 == '\0') {
    DAT_ffff7955 = 0;
    force_charge_inf = 0;
    bVar1 = true;
  }
  if (!bVar1) {
    if (DAT_ffff6d5c == '\0') {
      DAT_ffff7955 = 0;
      force_charge_inf = 0;
    }
    else {
      DAT_ffff7955 = 1;
      if (force_charge_inf == 0) {
        if (soc <= cal_1bcd0) {
          force_charge_inf = 1;
        }
      }
      else if (cal_1bcce <= soc) {
        force_charge_inf = 0;
      }
    }
  }
  DAT_ffff7951 = 0;
  DAT_ffff7952 = 0;
  DAT_ffff7950 = 0;
  if (discharge_allowance_ok == 0) {
    sVar4 = cal_discharge_permit_enter;
  }
  else {
    sVar4 = cal_discharge_permit_stay;
  }
  discharge_allowance_ok = sVar4 < battery_discharge_limit_179;
  if (DAT_ffff794c == '\0') {
    DAT_ffff794c = '\0';
    if (cal_1bcb2 < vehicle_speed) {
      DAT_ffff794c = '\x01';
    }
  }
  else {
    DAT_ffff794c = '\0';
    if (cal_1bcb4 < vehicle_speed) {
      DAT_ffff794c = '\x01';
    }
  }
  cVar7 = any_flag_in_list(&DAT_00024348);
  if ((cal_1bcac == 1) || (cVar7 != '\0' || DAT_ffff6d54 == '\0')) {
    DAT_ffff7947 = 0;
    DAT_ffff794a = 0;
  }
  else {
    DAT_ffff794a = 1;
    DAT_ffff7947 = discharge_allowance_ok & pedal_pressed == 0 & DAT_ffff794c == '\0';
  }
  DAT_ffff7948 = 0;
  DAT_ffff7949 = 0;
  if ((DAT_ffff7ab6 == '\0' && DAT_ffff7963 == '\0') && DAT_ffff7962 == '\0') {
    bVar1 = true;
    if (DAT_ffffb2dc == '\0') {
      if ((DAT_ffff7ab5 == '\x05') && ((DAT_ffff70cd == '\0' & DAT_ffff6e9c) != 0)) {
        DAT_ffffb2dc = '\x01';
      }
      else {
        DAT_ffffb2dc = '\0';
        DAT_ffffb2dd = '\0';
        DAT_ffffad5e = cal_1bce6;
        bVar1 = false;
        DAT_ffff7d94 = cal_1bcea;
      }
    }
    if ((bool)(DAT_ffffb2dd == '\0' & bVar1)) {
      if (DAT_ffffadb8 == '\0') {
        DAT_ffffad5e = cal_1bce6;
        bVar1 = false;
        DAT_ffff7d94 = cal_1bcea;
      }
      else {
        DAT_ffffb2dd = '\x01';
      }
    }
    if (bVar1) {
      if (DAT_ffffad5e == 0) {
        DAT_ffff7962 = '\x01';
      }
      else {
        DAT_ffffad5e = DAT_ffffad5e + -1;
        if (select_torque_start == 0) {
          if (cal_1bce8 < engine_rpm) {
            if (DAT_ffff7d94 == 0) {
              DAT_ffff7963 = '\x01';
            }
          }
          else {
            DAT_ffff7d94 = cal_1bcea;
          }
        }
        else {
          DAT_ffff7962 = '\x01';
        }
      }
    }
  }
  else {
    DAT_ffffb2dc = '\0';
    DAT_ffffb2dd = '\0';
    DAT_ffffad5e = cal_1bce6;
    DAT_ffff7d94 = cal_1bcea;
  }
  if (DAT_ffff794d == '\0') {
    sVar4 = cal_1bcb6;
  }
  else {
    sVar4 = cal_1bcb8;
  }
  DAT_ffff794d = sVar4 < soc;
  sVar4 = cal_1bcca;
  if (DAT_ffff794e != '\0') {
    sVar4 = cal_1bccc;
  }
  DAT_ffff794e = sVar4 <= coolant_temp_inf;
  if (DAT_ffff794f == '\0') {
    sVar4 = cal_183bc;
  }
  else {
    sVar4 = cal_183be;
  }
  DAT_ffff794f = sVar4 <= soc;
  if (DAT_ffff7946 == '\0') {
    if (DAT_ffff793f == '\0') {
      if (DAT_ffff7852 == '\0') {
        iVar8 = 0;
        if (DAT_ffff6d85 != '\0') {
          iVar8 = (int)cal_1bcbe;
        }
      }
      else {
        iVar8 = (int)cal_1bcbc;
      }
      if (DAT_ffff6d80 == 0) {
        if (((DAT_ffff7fda == 0) && ((bool)DAT_ffff794d)) &&
           ((!(bool)DAT_ffff794e & DAT_ffff7855) == 0)) {
          iVar3 = 0;
        }
        else if (DAT_ffff7804 == '\0') {
          iVar3 = (int)cal_1bcc6;
        }
        else {
          iVar3 = (int)cal_1bcc4;
        }
      }
      else {
        DAT_ffff7fda = cal_1bcc8;
        if (DAT_ffff7804 == '\0') {
          iVar3 = (int)cal_1bcc6;
        }
        else {
          iVar3 = (int)cal_1bcc4;
        }
      }
      iVar2 = 0;
      if ((!(bool)DAT_ffff794f & DAT_ffff6d47) != 0) {
        iVar2 = (int)cal_1bcba;
      }
      if (iVar2 < iVar3) {
        iVar2 = iVar3;
      }
      if (iVar2 < iVar8) {
        iVar2 = iVar8;
      }
      if (0x3fff < iVar2) {
        iVar2 = 0x3fff;
      }
    }
    else {
      iVar2 = min_s((int)cal_1bcc0,0x3fff);
    }
  }
  else {
    iVar2 = min_s((int)cal_1bcc2,0x3fff);
  }
  DAT_ffff5944 = (short)iVar2;
  sVar4 = cal_1bc9e;
  if (DAT_ffff7942 != '\0') {
    sVar4 = cal_1bca0;
  }
  DAT_ffff7942 = sVar4 < engine_rpm_ima_inf;
  if (DAT_ffff7943 == '\0') {
    sVar5 = cal_1bca2;
  }
  else {
    sVar5 = cal_1bca4;
  }
  DAT_ffff7943 = sVar5 < engine_rpm_ima_inf;
  if (DAT_ffff7944 == '\0') {
    sVar6 = cal_1bca6;
  }
  else {
    sVar6 = cal_1bca8;
  }
  DAT_ffff7944 = sVar6 < engine_rpm_ima_inf;
  if ((sVar4 < engine_rpm_ima_inf & DAT_ffff7945) == 0) {
    if ((cal_1bcaa < temperature_307_inf) ||
       (DAT_ffff7941 = true, (sVar5 < engine_rpm_ima_inf & DAT_ffff6d84) == 0)) {
      DAT_ffff7941 = (sVar6 < engine_rpm_ima_inf & DAT_ffff6d83) != 0;
    }
  }
  else {
    DAT_ffff7941 = true;
  }
  DAT_ffff7964 = DAT_ffff7916;
  DAT_ffff7940 = (DAT_ffff71ee | DAT_ffff7153) & select_torque_start == 0;
  DAT_ffff793d = DAT_ffff6d80 | DAT_ffff7817;
  if (DAT_ffff793f == '\0' && DAT_ffff7946 == '\0') {
    DAT_ffff793e = '\0';
  }
  else if (DAT_ffff793e == '\0') {
    if ((DAT_ffff7125 != '\0' || (DAT_ffff7125 == '\0' & DAT_ffff7123) != 0) &&
       (engine_rpm < cal_1bc9a)) {
      DAT_ffff7d90 = cal_1bc9c;
      DAT_ffff793e = '\x01';
    }
  }
  else if ((cal_1bc98 < engine_rpm) && (DAT_ffff7d90 == 0)) {
    DAT_ffff793e = '\0';
  }
  DAT_ffff5760 = 0;
  DAT_ffff5762 = 0;
  DAT_ffff5764 = 0;
  DAT_ffff5766 = 0;
  DAT_ffff5768 = 0;
  DAT_ffff576a = 0;
  DAT_ffff576c = 0;
  return;
}

/* ---- div_s32 at 0xa2dcc, called by: FUN_00030680, FUN_0003a6a0, FUN_0003b2c2, FUN_00040d44, FUN_00046e94, FUN_0004bde0, FUN_0005326c, FUN_000538e0, FUN_00053fdc, FUN_000547c6, FUN_0005828c, FUN_00059cd8 and 37 more */
/* WARNING: This is an inlined function */
/* [verified] signed divide, r1 / r0 */

uint div_s32(void)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  byte bVar5;
  uint in_r0;
  uint uVar6;
  int iVar7;
  uint in_r1;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  
  if ((int)in_r0 < 0 != (int)in_r1 < 0) {
    if ((int)in_r0 < 0) {
      in_r0 = -in_r0;
      in_r1 = -in_r1;
    }
    return -(-in_r1 / in_r0);
  }
  if ((int)in_r0 < 0) {
    return -in_r1 / -in_r0;
  }
  if (in_r0 != (in_r0 & 0xffff)) {
    uVar13 = (in_r1 >> 0x10) << 1 | (uint)((in_r1 & 0x8000) != 0);
    uVar6 = uVar13 - in_r0;
    bVar4 = uVar6 <= uVar13;
    uVar8 = in_r1 << 0x12;
    bVar2 = (uVar6 & 0x80000000) == 0;
    uVar6 = uVar6 * 2 | (uint)((in_r1 & 0x4000) != 0);
    uVar13 = (uint)bVar4 * (uVar6 - in_r0) + (uint)!bVar4 * (uVar6 + in_r0);
    cVar1 = bVar4 * (uVar6 < uVar13) + !bVar4 * (uVar13 < uVar6);
    bVar5 = bVar2 * cVar1 + (!bVar2 && cVar1 == '\0');
    uVar6 = uVar13 * 2 | (uint)((uVar8 & 0x80000000) != 0);
    bVar2 = (bVar5 & 1) == (bVar5 >> 1 & 1);
    bVar3 = (bool)(bVar5 >> 1 & 1) == ((uVar13 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar6 - in_r0) + (uint)!bVar2 * (uVar6 + in_r0);
    cVar1 = bVar2 * (uVar6 < uVar9) + !bVar2 * (uVar9 < uVar6);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar10 = (uint)bVar5 << 8 & 0xfffffeff | uVar6;
    uVar11 = (uint)bVar5 << 8 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x40000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar14 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x20000000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar15 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x10000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar16 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x8000000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar17 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x4000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar18 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x2000000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar19 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x1000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar20 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x800000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar21 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x400000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar22 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x200000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar23 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x100000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar24 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x80000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar8 = uVar9 * 2 | (uint)((uVar8 & 0x40000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar8 - in_r0) + (uint)!bVar2 * (uVar8 + in_r0);
    cVar1 = bVar2 * (uVar8 < uVar13) + !bVar2 * (uVar13 < uVar8);
    uVar6 = uVar11 | uVar6 & 0xfffffeff |
            (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    return (((((((((((((((uint)bVar4 << 1 | (uint)((bVar5 & 1) == (bVar5 >> 1 & 1))) << 1 |
                       (uint)(((byte)(uVar10 >> 8) & 1) == ((byte)(uVar10 >> 9) & 1))) << 1 |
                      (uint)(((byte)(uVar14 >> 8) & 1) == ((byte)(uVar14 >> 9) & 1))) << 1 |
                     (uint)(((byte)(uVar15 >> 8) & 1) == ((byte)(uVar15 >> 9) & 1))) << 1 |
                    (uint)(((byte)(uVar16 >> 8) & 1) == ((byte)(uVar16 >> 9) & 1))) << 1 |
                   (uint)(((byte)(uVar17 >> 8) & 1) == ((byte)(uVar17 >> 9) & 1))) << 1 |
                  (uint)(((byte)(uVar18 >> 8) & 1) == ((byte)(uVar18 >> 9) & 1))) << 1 |
                 (uint)(((byte)(uVar19 >> 8) & 1) == ((byte)(uVar19 >> 9) & 1))) << 1 |
                (uint)(((byte)(uVar20 >> 8) & 1) == ((byte)(uVar20 >> 9) & 1))) << 1 |
               (uint)(((byte)(uVar21 >> 8) & 1) == ((byte)(uVar21 >> 9) & 1))) << 1 |
              (uint)(((byte)(uVar22 >> 8) & 1) == ((byte)(uVar22 >> 9) & 1))) << 1 |
             (uint)(((byte)(uVar23 >> 8) & 1) == ((byte)(uVar23 >> 9) & 1))) << 1 |
            (uint)(((byte)(uVar24 >> 8) & 1) == ((byte)(uVar24 >> 9) & 1))) << 1 |
           (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1))) << 1 |
           (uint)(((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1));
  }
  uVar6 = in_r0 * 0x100;
  if (in_r1 < uVar6) {
    bVar2 = (in_r1 & 0x80000000) == 0;
    uVar8 = in_r1 << 1 | 1;
    uVar13 = uVar8 + in_r0 * -0x100;
    bVar3 = uVar8 < uVar13;
    bVar5 = bVar2 * bVar3 + (!bVar2 && !bVar3);
    bVar2 = (bVar2 && bVar3) != (!bVar2 && !bVar3);
    uVar11 = (uint)CONCAT11(bVar5,bVar2 == (bool)(bVar5 >> 1));
    uVar8 = uVar13 * 2 | uVar11 & 0xff;
    bVar2 = bVar2 == (bool)(bVar5 >> 1);
    bVar3 = (bool)(bVar5 >> 1) == ((uVar13 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar8 + in_r0 * -0x100) + (uint)!bVar2 * (uVar8 + uVar6);
    cVar1 = bVar2 * (uVar8 < uVar9) + !bVar2 * (uVar9 < uVar8);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 & 0xfffffeff | uVar13;
    uVar11 = uVar11 & 0xfffffefe;
    uVar8 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar8 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar8 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar8;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar8;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar8 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar8 & 0xfffffefe;
    uVar8 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar8 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar8 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar8;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar8;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar8 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar8 & 0xfffffefe;
    uVar8 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar8 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar8 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar8;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar8;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar6 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar6) + !bVar2 * (uVar6 < uVar12);
    uVar13 = uVar11 | uVar8 & 0xfffffeff |
             (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    return uVar6 * 2 & 0xff | (uint)(((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1));
  }
  iVar7 = in_r0 * 0x10000;
  if (iVar7 == 0) {
    return 0;
  }
  uVar13 = (in_r1 >> 0x10) * 2;
  uVar6 = uVar13 + in_r0 * -0x10000;
  bVar2 = uVar13 < uVar6;
  bVar3 = (uVar6 & 0x80000000) == 0;
  uVar13 = uVar6 * 2 | CONCAT11(bVar2,!bVar2) & 0xfffffeff;
  bVar2 = !bVar2;
  uVar6 = (uint)bVar2 * (uVar13 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar13 + iVar7);
  cVar1 = bVar2 * (uVar13 < uVar6) + !bVar2 * (uVar6 < uVar13);
  bVar5 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
  uVar13 = uVar6 * 2 | (uint)((bVar5 & 1) == (bVar5 >> 1 & 1));
  bVar2 = (bVar5 & 1) == (bVar5 >> 1 & 1);
  bVar3 = (bool)(bVar5 >> 1 & 1) == ((uVar6 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar13 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar13 + iVar7);
  cVar1 = bVar2 * (uVar13 < uVar11) + !bVar2 * (uVar11 < uVar13);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = (uint)bVar5 << 8 & 0xfffffeff | uVar6;
  uVar8 = (uint)bVar5 << 8 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = (uVar11 & 0xffff0000 | in_r1 & 0xffff) << 1 |
          (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar12 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar12) + !bVar2 * (uVar12 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar10 = uVar12 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar12 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar10 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar10 + iVar7);
  cVar1 = bVar2 * (uVar10 < uVar9) + !bVar2 * (uVar9 < uVar10);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar13 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar13) + !bVar2 * (uVar13 < uVar12);
  uVar6 = uVar8 | uVar6 & 0xfffffeff | (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  return (uVar11 * 0x10000 | uVar13 & 0xffff) << 1 |
         (uint)(((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1));
}

/* ---- div_u32 at 0xa2dd4, called by: FUN_0002ad84, FUN_0005f02e, FUN_0006bc32, FUN_000902a4, div_s32, ima_torque_limits, lookup_1d, lookup_2d */
/* WARNING: This is an inlined function */
/* [verified] unsigned divide, r1 / r0 (0 for divide by zero) */

uint div_u32(void)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  byte bVar5;
  uint in_r0;
  uint uVar6;
  int iVar7;
  uint in_r1;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  
  if (in_r0 != (in_r0 & 0xffff)) {
    uVar13 = (in_r1 >> 0x10) << 1 | (uint)((in_r1 & 0x8000) != 0);
    uVar6 = uVar13 - in_r0;
    bVar4 = uVar6 <= uVar13;
    uVar8 = in_r1 << 0x12;
    bVar2 = (uVar6 & 0x80000000) == 0;
    uVar6 = uVar6 * 2 | (uint)((in_r1 & 0x4000) != 0);
    uVar13 = (uint)bVar4 * (uVar6 - in_r0) + (uint)!bVar4 * (uVar6 + in_r0);
    cVar1 = bVar4 * (uVar6 < uVar13) + !bVar4 * (uVar13 < uVar6);
    bVar5 = bVar2 * cVar1 + (!bVar2 && cVar1 == '\0');
    uVar6 = uVar13 * 2 | (uint)((uVar8 & 0x80000000) != 0);
    bVar2 = (bVar5 & 1) == (bVar5 >> 1 & 1);
    bVar3 = (bool)(bVar5 >> 1 & 1) == ((uVar13 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar6 - in_r0) + (uint)!bVar2 * (uVar6 + in_r0);
    cVar1 = bVar2 * (uVar6 < uVar9) + !bVar2 * (uVar9 < uVar6);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar10 = (uint)bVar5 << 8 & 0xfffffeff | uVar6;
    uVar11 = (uint)bVar5 << 8 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x40000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar14 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x20000000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar15 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x10000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar16 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x8000000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar17 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x4000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar18 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x2000000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar19 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x1000000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar20 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x800000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar21 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x400000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar22 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x200000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar23 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x100000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar24 = uVar11 | uVar6 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar6 & 0xfffffefe;
    uVar6 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)((uVar8 & 0x80000) != 0);
    bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 - in_r0) + (uint)!bVar2 * (uVar12 + in_r0);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar6;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar6;
    uVar8 = uVar9 * 2 | (uint)((uVar8 & 0x40000) != 0);
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar13 = (uint)bVar2 * (uVar8 - in_r0) + (uint)!bVar2 * (uVar8 + in_r0);
    cVar1 = bVar2 * (uVar8 < uVar13) + !bVar2 * (uVar13 < uVar8);
    uVar6 = uVar11 | uVar6 & 0xfffffeff |
            (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    return (((((((((((((((uint)bVar4 << 1 | (uint)((bVar5 & 1) == (bVar5 >> 1 & 1))) << 1 |
                       (uint)(((byte)(uVar10 >> 8) & 1) == ((byte)(uVar10 >> 9) & 1))) << 1 |
                      (uint)(((byte)(uVar14 >> 8) & 1) == ((byte)(uVar14 >> 9) & 1))) << 1 |
                     (uint)(((byte)(uVar15 >> 8) & 1) == ((byte)(uVar15 >> 9) & 1))) << 1 |
                    (uint)(((byte)(uVar16 >> 8) & 1) == ((byte)(uVar16 >> 9) & 1))) << 1 |
                   (uint)(((byte)(uVar17 >> 8) & 1) == ((byte)(uVar17 >> 9) & 1))) << 1 |
                  (uint)(((byte)(uVar18 >> 8) & 1) == ((byte)(uVar18 >> 9) & 1))) << 1 |
                 (uint)(((byte)(uVar19 >> 8) & 1) == ((byte)(uVar19 >> 9) & 1))) << 1 |
                (uint)(((byte)(uVar20 >> 8) & 1) == ((byte)(uVar20 >> 9) & 1))) << 1 |
               (uint)(((byte)(uVar21 >> 8) & 1) == ((byte)(uVar21 >> 9) & 1))) << 1 |
              (uint)(((byte)(uVar22 >> 8) & 1) == ((byte)(uVar22 >> 9) & 1))) << 1 |
             (uint)(((byte)(uVar23 >> 8) & 1) == ((byte)(uVar23 >> 9) & 1))) << 1 |
            (uint)(((byte)(uVar24 >> 8) & 1) == ((byte)(uVar24 >> 9) & 1))) << 1 |
           (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1))) << 1 |
           (uint)(((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1));
  }
  uVar6 = in_r0 * 0x100;
  if (in_r1 < uVar6) {
    bVar2 = (in_r1 & 0x80000000) == 0;
    uVar8 = in_r1 << 1 | 1;
    uVar13 = uVar8 + in_r0 * -0x100;
    bVar3 = uVar8 < uVar13;
    bVar5 = bVar2 * bVar3 + (!bVar2 && !bVar3);
    bVar2 = (bVar2 && bVar3) != (!bVar2 && !bVar3);
    uVar11 = (uint)CONCAT11(bVar5,bVar2 == (bool)(bVar5 >> 1));
    uVar8 = uVar13 * 2 | uVar11 & 0xff;
    bVar2 = bVar2 == (bool)(bVar5 >> 1);
    bVar3 = (bool)(bVar5 >> 1) == ((uVar13 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar8 + in_r0 * -0x100) + (uint)!bVar2 * (uVar8 + uVar6);
    cVar1 = bVar2 * (uVar8 < uVar9) + !bVar2 * (uVar9 < uVar8);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 & 0xfffffeff | uVar13;
    uVar11 = uVar11 & 0xfffffefe;
    uVar8 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar8 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar8 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar8;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar8;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar8 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar8 & 0xfffffefe;
    uVar8 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar8 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar8 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar8;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar8;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar8 & 0xfffffeff | uVar13;
    uVar11 = uVar11 | uVar8 & 0xfffffefe;
    uVar8 = uVar11 | uVar13;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar8 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
    uVar8 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar12 = uVar11 | uVar13 & 0xfffffeff | uVar8;
    uVar11 = uVar11 | uVar13 & 0xfffffefe;
    uVar13 = uVar11 | uVar8;
    uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
    bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar6 = (uint)bVar2 * (uVar12 + in_r0 * -0x100) + (uint)!bVar2 * (uVar12 + uVar6);
    cVar1 = bVar2 * (uVar12 < uVar6) + !bVar2 * (uVar6 < uVar12);
    uVar13 = uVar11 | uVar8 & 0xfffffeff |
             (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    return uVar6 * 2 & 0xff | (uint)(((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1));
  }
  iVar7 = in_r0 * 0x10000;
  if (iVar7 == 0) {
    return 0;
  }
  uVar13 = (in_r1 >> 0x10) * 2;
  uVar6 = uVar13 + in_r0 * -0x10000;
  bVar2 = uVar13 < uVar6;
  bVar3 = (uVar6 & 0x80000000) == 0;
  uVar13 = uVar6 * 2 | CONCAT11(bVar2,!bVar2) & 0xfffffeff;
  bVar2 = !bVar2;
  uVar6 = (uint)bVar2 * (uVar13 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar13 + iVar7);
  cVar1 = bVar2 * (uVar13 < uVar6) + !bVar2 * (uVar6 < uVar13);
  bVar5 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
  uVar13 = uVar6 * 2 | (uint)((bVar5 & 1) == (bVar5 >> 1 & 1));
  bVar2 = (bVar5 & 1) == (bVar5 >> 1 & 1);
  bVar3 = (bool)(bVar5 >> 1 & 1) == ((uVar6 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar13 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar13 + iVar7);
  cVar1 = bVar2 * (uVar13 < uVar11) + !bVar2 * (uVar11 < uVar13);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = (uint)bVar5 << 8 & 0xfffffeff | uVar6;
  uVar8 = (uint)bVar5 << 8 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar9 = uVar11 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar11 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar11) + !bVar2 * (uVar11 < uVar9);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar9 = (uVar11 & 0xffff0000 | in_r1 & 0xffff) << 1 |
          (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar11 & 0x80000000) != 0);
  uVar12 = (uint)bVar2 * (uVar9 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar9 + iVar7);
  cVar1 = bVar2 * (uVar9 < uVar12) + !bVar2 * (uVar12 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar9 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar10 = uVar12 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar12 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar10 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar10 + iVar7);
  cVar1 = bVar2 * (uVar10 < uVar9) + !bVar2 * (uVar9 < uVar10);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar13 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar6 & 0xfffffeff | uVar13;
  uVar8 = uVar8 | uVar6 & 0xfffffefe;
  uVar6 = uVar8 | uVar13;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar9) + !bVar2 * (uVar9 < uVar12);
  uVar6 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar12 = uVar8 | uVar13 & 0xfffffeff | uVar6;
  uVar8 = uVar8 | uVar13 & 0xfffffefe;
  uVar13 = uVar8 | uVar6;
  uVar12 = uVar9 * 2 | (uint)(((byte)(uVar12 >> 8) & 1) == ((byte)(uVar12 >> 9) & 1));
  bVar2 = ((byte)(uVar13 >> 8) & 1) == ((byte)(uVar13 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar13 >> 9) & 1) == ((uVar9 & 0x80000000) != 0);
  uVar13 = (uint)bVar2 * (uVar12 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar12 + iVar7);
  cVar1 = bVar2 * (uVar12 < uVar13) + !bVar2 * (uVar13 < uVar12);
  uVar6 = uVar8 | uVar6 & 0xfffffeff | (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  return (uVar11 * 0x10000 | uVar13 & 0xffff) << 1 |
         (uint)(((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1));
}

/* ---- div_s16 at 0xa2ea8, called by: FUN_0003bc14 */
/* WARNING: This is an inlined function */
/* [verified] 16 bit signed divide, r1 / r0 */

int div_s16(void)

{
  bool bVar1;
  char cVar2;
  bool bVar3;
  short in_r0;
  int iVar4;
  int iVar5;
  short in_r1;
  uint uVar6;
  uint uVar8;
  uint uVar7;
  uint uVar9;
  uint uVar10;
  
  iVar4 = (int)in_r0;
  if (iVar4 == 0) {
    return 0;
  }
  uVar6 = (int)in_r1 - (uint)(in_r1 < 0);
  iVar5 = iVar4 * 0x10000;
  bVar1 = iVar5 < 0;
  uVar10 = (uint)bVar1 << 9;
  uVar7 = uVar6 * 2 | (uint)(bVar1 != (int)uVar6 < 0);
  bVar3 = (int)uVar6 < 0 == bVar1;
  bVar1 = bVar1 == ((uVar6 & 0x80000000) != 0);
  uVar8 = (uint)bVar3 * (uVar7 + iVar4 * -0x10000) + (uint)!bVar3 * (uVar7 + iVar5);
  cVar2 = bVar3 * (uVar7 < uVar8) + !bVar3 * (uVar8 < uVar7);
  uVar6 = (uint)(byte)(bVar1 * cVar2 + (!bVar1 && cVar2 == '\0')) << 8;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 |
          (uint)(((byte)((uVar10 | uVar6) >> 8) & 1) == ((byte)((uVar10 | uVar6) >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar7 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar6 & 0xfffffeff | uVar7;
  uVar10 = uVar10 | uVar6 & 0xfffffefe;
  uVar6 = uVar10 | uVar7;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar7 & 0xfffffeff | uVar6;
  uVar10 = uVar10 | uVar7 & 0xfffffefe;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar7 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar6 & 0xfffffeff | uVar7;
  uVar10 = uVar10 | uVar6 & 0xfffffefe;
  uVar6 = uVar10 | uVar7;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar7 & 0xfffffeff | uVar6;
  uVar10 = uVar10 | uVar7 & 0xfffffefe;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar7 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar6 & 0xfffffeff | uVar7;
  uVar10 = uVar10 | uVar6 & 0xfffffefe;
  uVar6 = uVar10 | uVar7;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar7 & 0xfffffeff | uVar6;
  uVar10 = uVar10 | uVar7 & 0xfffffefe;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar7 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar6 & 0xfffffeff | uVar7;
  uVar10 = uVar10 | uVar6 & 0xfffffefe;
  uVar6 = uVar10 | uVar7;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar7 & 0xfffffeff | uVar6;
  uVar10 = uVar10 | uVar7 & 0xfffffefe;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar7 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar6 & 0xfffffeff | uVar7;
  uVar10 = uVar10 | uVar6 & 0xfffffefe;
  uVar6 = uVar10 | uVar7;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar7 & 0xfffffeff | uVar6;
  uVar10 = uVar10 | uVar7 & 0xfffffefe;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar7 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar6 & 0xfffffeff | uVar7;
  uVar10 = uVar10 | uVar6 & 0xfffffefe;
  uVar6 = uVar10 | uVar7;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar7 & 0xfffffeff | uVar6;
  uVar10 = uVar10 | uVar7 & 0xfffffefe;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar7 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar6 & 0xfffffeff | uVar7;
  uVar10 = uVar10 | uVar6 & 0xfffffefe;
  uVar6 = uVar10 | uVar7;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar6 >> 8) & 1) == ((byte)(uVar6 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar6 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar8 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar8) + !bVar1 * (uVar8 < uVar9);
  uVar6 = (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  uVar9 = uVar10 | uVar7 & 0xfffffeff | uVar6;
  uVar10 = uVar10 | uVar7 & 0xfffffefe;
  uVar7 = uVar10 | uVar6;
  uVar9 = uVar8 * 2 | (uint)(((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1));
  bVar1 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
  uVar7 = (uint)bVar1 * (uVar9 + iVar4 * -0x10000) + (uint)!bVar1 * (uVar9 + iVar5);
  cVar2 = bVar1 * (uVar9 < uVar7) + !bVar1 * (uVar7 < uVar9);
  uVar10 = uVar10 | uVar6 & 0xfffffeff |
           (uint)(byte)(bVar3 * cVar2 + (!bVar3 && cVar2 == '\0')) << 8;
  return ((int)(short)uVar7 << 1 | (uint)(((byte)(uVar10 >> 8) & 1) == ((byte)(uVar10 >> 9) & 1))) +
         (uint)(((int)(short)uVar7 & 0x80000000U) != 0);
}

/* ---- mod_s32 at 0xa2eec, called by: FUN_0005f02e */
/* WARNING: This is an inlined function */
/* [verified] signed remainder, r1 % r0 */

uint mod_s32(void)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  byte bVar4;
  uint in_r0;
  uint uVar5;
  int iVar6;
  uint in_r1;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  if ((int)in_r0 < 0) {
    in_r0 = -in_r0;
  }
  if ((int)in_r1 < 0) {
    return -(-in_r1 % in_r0);
  }
  if (in_r0 != (in_r0 & 0xffff)) {
    uVar9 = (in_r1 >> 0x10) << 1 | (uint)((in_r1 & 0x8000) != 0);
    uVar5 = uVar9 - in_r0;
    bVar3 = (uVar5 & 0x80000000) == 0;
    uVar7 = uVar5 * 2 | CONCAT11(uVar9 < uVar5,(in_r1 & 0x4000) != 0) & 0xfffffeff;
    bVar2 = uVar9 >= uVar5;
    uVar9 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar9) + !bVar2 * (uVar9 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar7 = uVar9 * 2 | (uint)((in_r1 & 0x2000) != 0);
    bVar2 = (bVar4 & 1) == (bVar4 >> 1 & 1);
    bVar3 = (bool)(bVar4 >> 1 & 1) == ((uVar9 & 0x80000000) != 0);
    uVar10 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar10) + !bVar2 * (uVar10 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar7 = uVar10 * 2 | (uint)((in_r1 & 0x1000) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar5 & 0xfffffe | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar5 & 0xfffffe | uVar9) >> 1) & 1) == ((uVar10 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar8) + !bVar2 * (uVar8 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar7 = (uint)bVar4;
    uVar10 = uVar5 & 0xfffffe | uVar9 & 0xfffffe;
    uVar5 = uVar8 * 2 | (uint)((in_r1 & 0x800) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar7) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar7) >> 1) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar9) + !bVar2 * (uVar9 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar7 & 0xfffffe;
    uVar7 = uVar9 * 2 | (uint)((in_r1 & 0x400) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar8) + !bVar2 * (uVar8 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar8 * 2 | (uint)((in_r1 & 0x200) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 0x100) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 0x80) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 0x40) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 0x20) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 0x10) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 8) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 4) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 2) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 1) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    if ((bVar4 & 1) != ((byte)((uVar10 | uVar5 & 0xfffffe | (uint)bVar4) >> 1) & 1)) {
      uVar7 = uVar7 + in_r0;
    }
    return uVar7;
  }
  uVar5 = in_r0 * 0x100;
  if (in_r1 < uVar5) {
    bVar2 = (in_r1 & 0x80000000) == 0;
    uVar7 = in_r1 << 1 | 1;
    uVar9 = uVar7 + in_r0 * -0x100;
    bVar3 = uVar7 < uVar9;
    bVar4 = bVar2 * bVar3 + (!bVar2 && !bVar3);
    bVar2 = (bVar2 && bVar3) != (!bVar2 && !bVar3);
    uVar10 = (uint)CONCAT11(bVar4,bVar2 == (bool)(bVar4 >> 1));
    uVar7 = uVar9 * 2 | uVar10 & 0xff;
    bVar2 = bVar2 == (bool)(bVar4 >> 1);
    bVar3 = (bool)(bVar4 >> 1) == ((uVar9 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar7 + in_r0 * -0x100) + (uint)!bVar2 * (uVar7 + uVar5);
    cVar1 = bVar2 * (uVar7 < uVar8) + !bVar2 * (uVar8 < uVar7);
    uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 & 0xfffffeff | uVar9;
    uVar10 = uVar10 & 0xfffffefe;
    uVar7 = uVar10 | uVar9;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar9 & 0xfffffeff | uVar7;
    uVar10 = uVar10 | uVar9 & 0xfffffefe;
    uVar9 = uVar10 | uVar7;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar7 & 0xfffffeff | uVar9;
    uVar10 = uVar10 | uVar7 & 0xfffffefe;
    uVar7 = uVar10 | uVar9;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar9 & 0xfffffeff | uVar7;
    uVar10 = uVar10 | uVar9 & 0xfffffefe;
    uVar9 = uVar10 | uVar7;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar7 & 0xfffffeff | uVar9;
    uVar10 = uVar10 | uVar7 & 0xfffffefe;
    uVar7 = uVar10 | uVar9;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar9 & 0xfffffeff | uVar7;
    uVar10 = uVar10 | uVar9 & 0xfffffefe;
    uVar9 = uVar10 | uVar7;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar9) + !bVar2 * (uVar9 < uVar11);
    uVar7 = uVar10 | uVar7 & 0xfffffeff |
            (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    if (((byte)(uVar7 >> 8) & 1) != ((byte)(uVar7 >> 9) & 1)) {
      uVar9 = uVar9 + uVar5;
    }
    return uVar9 >> 8;
  }
  iVar6 = in_r0 * 0x10000;
  if (iVar6 == 0) {
    return 0;
  }
  uVar9 = (in_r1 >> 0x10) * 2;
  uVar5 = uVar9 + in_r0 * -0x10000;
  bVar2 = uVar9 < uVar5;
  bVar3 = (uVar5 & 0x80000000) == 0;
  uVar5 = uVar5 * 2 | CONCAT11(bVar2,!bVar2) & 0xfffffeff;
  bVar2 = !bVar2;
  uVar9 = (uint)bVar2 * (uVar5 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar5 + iVar6);
  cVar1 = bVar2 * (uVar5 < uVar9) + !bVar2 * (uVar9 < uVar5);
  bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
  uVar5 = uVar9 * 2 | (uint)((bVar4 & 1) == (bVar4 >> 1 & 1));
  bVar2 = (bVar4 & 1) == (bVar4 >> 1 & 1);
  bVar3 = (bool)(bVar4 >> 1 & 1) == ((uVar9 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar5 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar5 + iVar6);
  cVar1 = bVar2 * (uVar5 < uVar10) + !bVar2 * (uVar10 < uVar5);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = (uint)bVar4 << 8 & 0xfffffeff | uVar5;
  uVar7 = (uint)bVar4 << 8 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = (uVar10 & 0xffff0000 | in_r1 & 0xffff) << 1 |
          (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar9) + !bVar2 * (uVar9 < uVar8);
  uVar5 = uVar7 | uVar5 & 0xfffffeff | (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  if (((byte)(uVar5 >> 8) & 1) != ((byte)(uVar5 >> 9) & 1)) {
    uVar9 = uVar9 + iVar6;
  }
  return uVar9 >> 0x10;
}

/* ---- mod_u32 at 0xa2f04, called by: FUN_0009e824, mod_s32 */
/* WARNING: This is an inlined function */
/* [verified] unsigned remainder, r1 % r0 */

uint mod_u32(void)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  byte bVar4;
  uint in_r0;
  uint uVar5;
  int iVar6;
  uint in_r1;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  if (in_r0 != (in_r0 & 0xffff)) {
    uVar9 = (in_r1 >> 0x10) << 1 | (uint)((in_r1 & 0x8000) != 0);
    uVar5 = uVar9 - in_r0;
    bVar3 = (uVar5 & 0x80000000) == 0;
    uVar7 = uVar5 * 2 | CONCAT11(uVar9 < uVar5,(in_r1 & 0x4000) != 0) & 0xfffffeff;
    bVar2 = uVar9 >= uVar5;
    uVar9 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar9) + !bVar2 * (uVar9 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar7 = uVar9 * 2 | (uint)((in_r1 & 0x2000) != 0);
    bVar2 = (bVar4 & 1) == (bVar4 >> 1 & 1);
    bVar3 = (bool)(bVar4 >> 1 & 1) == ((uVar9 & 0x80000000) != 0);
    uVar10 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar10) + !bVar2 * (uVar10 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar7 = uVar10 * 2 | (uint)((in_r1 & 0x1000) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar5 & 0xfffffe | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar5 & 0xfffffe | uVar9) >> 1) & 1) == ((uVar10 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar8) + !bVar2 * (uVar8 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar7 = (uint)bVar4;
    uVar10 = uVar5 & 0xfffffe | uVar9 & 0xfffffe;
    uVar5 = uVar8 * 2 | (uint)((in_r1 & 0x800) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar7) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar7) >> 1) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar9) + !bVar2 * (uVar9 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar7 & 0xfffffe;
    uVar7 = uVar9 * 2 | (uint)((in_r1 & 0x400) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar9 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar7 - in_r0) + (uint)!bVar2 * (uVar7 + in_r0);
    cVar1 = bVar2 * (uVar7 < uVar8) + !bVar2 * (uVar8 < uVar7);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar8 * 2 | (uint)((in_r1 & 0x200) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 0x100) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 0x80) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 0x40) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 0x20) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 0x10) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 8) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 4) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar9 = (uint)bVar4;
    uVar10 = uVar10 | uVar5 & 0xfffffe;
    uVar5 = uVar7 * 2 | (uint)((in_r1 & 2) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar9) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar9) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar5 - in_r0) + (uint)!bVar2 * (uVar5 + in_r0);
    cVar1 = bVar2 * (uVar5 < uVar7) + !bVar2 * (uVar7 < uVar5);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    uVar5 = (uint)bVar4;
    uVar10 = uVar10 | uVar9 & 0xfffffe;
    uVar9 = uVar7 * 2 | (uint)((in_r1 & 1) != 0);
    bVar2 = (bVar4 & 1) == ((byte)((uVar10 | uVar5) >> 1) & 1);
    bVar3 = (bool)((byte)((uVar10 | uVar5) >> 1) & 1) == ((uVar7 & 0x80000000) != 0);
    uVar7 = (uint)bVar2 * (uVar9 - in_r0) + (uint)!bVar2 * (uVar9 + in_r0);
    cVar1 = bVar2 * (uVar9 < uVar7) + !bVar2 * (uVar7 < uVar9);
    bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
    if ((bVar4 & 1) != ((byte)((uVar10 | uVar5 & 0xfffffe | (uint)bVar4) >> 1) & 1)) {
      uVar7 = uVar7 + in_r0;
    }
    return uVar7;
  }
  uVar5 = in_r0 * 0x100;
  if (in_r1 < uVar5) {
    bVar2 = (in_r1 & 0x80000000) == 0;
    uVar7 = in_r1 << 1 | 1;
    uVar9 = uVar7 + in_r0 * -0x100;
    bVar3 = uVar7 < uVar9;
    bVar4 = bVar2 * bVar3 + (!bVar2 && !bVar3);
    bVar2 = (bVar2 && bVar3) != (!bVar2 && !bVar3);
    uVar10 = (uint)CONCAT11(bVar4,bVar2 == (bool)(bVar4 >> 1));
    uVar7 = uVar9 * 2 | uVar10 & 0xff;
    bVar2 = bVar2 == (bool)(bVar4 >> 1);
    bVar3 = (bool)(bVar4 >> 1) == ((uVar9 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar7 + in_r0 * -0x100) + (uint)!bVar2 * (uVar7 + uVar5);
    cVar1 = bVar2 * (uVar7 < uVar8) + !bVar2 * (uVar8 < uVar7);
    uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 & 0xfffffeff | uVar9;
    uVar10 = uVar10 & 0xfffffefe;
    uVar7 = uVar10 | uVar9;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar9 & 0xfffffeff | uVar7;
    uVar10 = uVar10 | uVar9 & 0xfffffefe;
    uVar9 = uVar10 | uVar7;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar7 & 0xfffffeff | uVar9;
    uVar10 = uVar10 | uVar7 & 0xfffffefe;
    uVar7 = uVar10 | uVar9;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar9 & 0xfffffeff | uVar7;
    uVar10 = uVar10 | uVar9 & 0xfffffefe;
    uVar9 = uVar10 | uVar7;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar7 & 0xfffffeff | uVar9;
    uVar10 = uVar10 | uVar7 & 0xfffffefe;
    uVar7 = uVar10 | uVar9;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar7 >> 8) & 1) == ((byte)(uVar7 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar7 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar8 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar8) + !bVar2 * (uVar8 < uVar11);
    uVar7 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    uVar11 = uVar10 | uVar9 & 0xfffffeff | uVar7;
    uVar10 = uVar10 | uVar9 & 0xfffffefe;
    uVar9 = uVar10 | uVar7;
    uVar11 = uVar8 * 2 | (uint)(((byte)(uVar11 >> 8) & 1) == ((byte)(uVar11 >> 9) & 1));
    bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
    bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar8 & 0x80000000) != 0);
    uVar9 = (uint)bVar2 * (uVar11 + in_r0 * -0x100) + (uint)!bVar2 * (uVar11 + uVar5);
    cVar1 = bVar2 * (uVar11 < uVar9) + !bVar2 * (uVar9 < uVar11);
    uVar7 = uVar10 | uVar7 & 0xfffffeff |
            (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
    if (((byte)(uVar7 >> 8) & 1) != ((byte)(uVar7 >> 9) & 1)) {
      uVar9 = uVar9 + uVar5;
    }
    return uVar9 >> 8;
  }
  iVar6 = in_r0 * 0x10000;
  if (iVar6 == 0) {
    return 0;
  }
  uVar9 = (in_r1 >> 0x10) * 2;
  uVar5 = uVar9 + in_r0 * -0x10000;
  bVar2 = uVar9 < uVar5;
  bVar3 = (uVar5 & 0x80000000) == 0;
  uVar5 = uVar5 * 2 | CONCAT11(bVar2,!bVar2) & 0xfffffeff;
  bVar2 = !bVar2;
  uVar9 = (uint)bVar2 * (uVar5 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar5 + iVar6);
  cVar1 = bVar2 * (uVar5 < uVar9) + !bVar2 * (uVar9 < uVar5);
  bVar4 = bVar3 * cVar1 + (!bVar3 && cVar1 == '\0');
  uVar5 = uVar9 * 2 | (uint)((bVar4 & 1) == (bVar4 >> 1 & 1));
  bVar2 = (bVar4 & 1) == (bVar4 >> 1 & 1);
  bVar3 = (bool)(bVar4 >> 1 & 1) == ((uVar9 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar5 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar5 + iVar6);
  cVar1 = bVar2 * (uVar5 < uVar10) + !bVar2 * (uVar10 < uVar5);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = (uint)bVar4 << 8 & 0xfffffeff | uVar5;
  uVar7 = (uint)bVar4 << 8 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = (uVar10 & 0xffff0000 | in_r1 & 0xffff) << 1 |
          (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar9 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar5 & 0xfffffeff | uVar9;
  uVar7 = uVar7 | uVar5 & 0xfffffefe;
  uVar5 = uVar7 | uVar9;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar5 >> 8) & 1) == ((byte)(uVar5 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar5 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar10 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar10) + !bVar2 * (uVar10 < uVar8);
  uVar5 = (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  uVar8 = uVar7 | uVar9 & 0xfffffeff | uVar5;
  uVar7 = uVar7 | uVar9 & 0xfffffefe;
  uVar9 = uVar7 | uVar5;
  uVar8 = uVar10 * 2 | (uint)(((byte)(uVar8 >> 8) & 1) == ((byte)(uVar8 >> 9) & 1));
  bVar2 = ((byte)(uVar9 >> 8) & 1) == ((byte)(uVar9 >> 9) & 1);
  bVar3 = (bool)((byte)(uVar9 >> 9) & 1) == ((uVar10 & 0x80000000) != 0);
  uVar9 = (uint)bVar2 * (uVar8 + in_r0 * -0x10000) + (uint)!bVar2 * (uVar8 + iVar6);
  cVar1 = bVar2 * (uVar8 < uVar9) + !bVar2 * (uVar9 < uVar8);
  uVar5 = uVar7 | uVar5 & 0xfffffeff | (uint)(byte)(bVar3 * cVar1 + (!bVar3 && cVar1 == '\0')) << 8;
  if (((byte)(uVar5 >> 8) & 1) != ((byte)(uVar5 >> 9) & 1)) {
    uVar9 = uVar9 + iVar6;
  }
  return uVar9 >> 0x10;
}

/* ---- shl_u32 at 0xa3000, called by: FUN_00031e1c, FUN_00031fb6, FUN_00032192, FUN_0003237c, FUN_00032526, FUN_0005565e, FUN_00056e3a, FUN_000a3366 */
/* WARNING: This is an inlined function */
/* [verified] shift r0 left by r1 */

uint shl_u32(void)

{
  uint uVar1;
  uint uVar2;
  uint in_r0;
  int in_r1;
  
  if (-1 < in_r1) {
    switch(in_r1) {
    case 0:
      break;
    case 7:
      in_r0 = in_r0 << 1;
    case 6:
      in_r0 = in_r0 << 1;
    case 5:
      in_r0 = in_r0 << 1;
    case 4:
      in_r0 = in_r0 << 1;
    case 3:
      in_r0 = in_r0 << 1;
    case 2:
      in_r0 = in_r0 << 1;
    case 1:
      in_r0 = in_r0 << 1;
      break;
    case 0xf:
      in_r0 = in_r0 << 1;
    case 0xe:
      in_r0 = in_r0 << 1;
    case 0xd:
      in_r0 = in_r0 << 1;
    case 0xc:
      in_r0 = in_r0 << 1;
    case 0xb:
      in_r0 = in_r0 << 1;
    case 10:
      in_r0 = in_r0 << 1;
    case 9:
      in_r0 = in_r0 << 1;
    case 8:
      return in_r0 << 8;
    case 0x17:
      in_r0 = in_r0 << 1;
    case 0x16:
      in_r0 = in_r0 << 1;
    case 0x15:
      in_r0 = in_r0 << 1;
    case 0x14:
      in_r0 = in_r0 << 1;
    case 0x13:
      in_r0 = in_r0 << 1;
    case 0x12:
      in_r0 = in_r0 << 1;
    case 0x11:
      in_r0 = in_r0 << 1;
    case 0x10:
      return in_r0 << 0x10;
    case 0x1b:
      in_r0 = in_r0 << 1;
    case 0x1a:
      in_r0 = in_r0 << 1;
    case 0x19:
      in_r0 = in_r0 << 1;
    case 0x18:
      return in_r0 << 0x18;
    case 0x1c:
      uVar1 = (in_r0 & 0xf) >> 1;
      uVar2 = (uVar1 | in_r0 << 0x1f) >> 1;
      uVar1 = (uVar2 | uVar1 << 0x1f) >> 1;
      return (uVar1 | uVar2 << 0x1f) >> 1 | uVar1 << 0x1f;
    case 0x1d:
      uVar1 = (in_r0 & 7) >> 1;
      uVar2 = (uVar1 | in_r0 << 0x1f) >> 1;
      return (uVar2 | uVar1 << 0x1f) >> 1 | uVar2 << 0x1f;
    case 0x1e:
      return (in_r0 & 1) << 0x1e | ((in_r0 & 3) >> 1) << 0x1f;
    case 0x1f:
      return in_r0 << 0x1f;
    default:
      return 0;
    }
  }
  return in_r0;
}

/* ---- shr_u32 at 0xa30c0, called by: FUN_0002ab9e, FUN_0002ac14, FUN_0002ac6e, FUN_00056064 */
/* WARNING: This is an inlined function */
/* [verified] logical shift r0 right by r1 */

uint shr_u32(void)

{
  uint uVar1;
  uint in_r0;
  int in_r1;
  
  if (-1 < in_r1) {
    switch(in_r1) {
    case 0:
      break;
    case 7:
      in_r0 = in_r0 >> 1;
    case 6:
      in_r0 = in_r0 >> 1;
    case 5:
      in_r0 = in_r0 >> 1;
    case 4:
      in_r0 = in_r0 >> 1;
    case 3:
      in_r0 = in_r0 >> 1;
    case 2:
      in_r0 = in_r0 >> 1;
    case 1:
      in_r0 = in_r0 >> 1;
      break;
    case 0xf:
      in_r0 = in_r0 >> 1;
    case 0xe:
      in_r0 = in_r0 >> 1;
    case 0xd:
      in_r0 = in_r0 >> 1;
    case 0xc:
      in_r0 = in_r0 >> 1;
    case 0xb:
      in_r0 = in_r0 >> 1;
    case 10:
      in_r0 = in_r0 >> 1;
    case 9:
      in_r0 = in_r0 >> 1;
    case 8:
      return in_r0 >> 8;
    case 0x17:
      in_r0 = in_r0 >> 1;
    case 0x16:
      in_r0 = in_r0 >> 1;
    case 0x15:
      in_r0 = in_r0 >> 1;
    case 0x14:
      in_r0 = in_r0 >> 1;
    case 0x13:
      in_r0 = in_r0 >> 1;
    case 0x12:
      in_r0 = in_r0 >> 1;
    case 0x11:
      in_r0 = in_r0 >> 1;
    case 0x10:
      return in_r0 >> 0x10;
    case 0x1b:
      in_r0 = in_r0 >> 1;
    case 0x1a:
      in_r0 = in_r0 >> 1;
    case 0x19:
      in_r0 = in_r0 >> 1;
    case 0x18:
      return in_r0 >> 0x18;
    case 0x1c:
      uVar1 = in_r0 << 1;
      return (((uint)((in_r0 & 0x80000000) != 0) << 1 | (uint)((uVar1 & 0x80000000) != 0)) << 1 |
             (uint)((uVar1 & 0x40000000) != 0)) << 1 | (uint)((uVar1 & 0x20000000) != 0);
    case 0x1d:
      return ((uint)((in_r0 & 0x80000000) != 0) << 1 | (uint)((in_r0 << 1 & 0x80000000) != 0)) << 1
             | (uint)((in_r0 << 1 & 0x40000000) != 0);
    case 0x1e:
      return (uint)((in_r0 & 0x80000000) != 0) << 1 | (uint)((in_r0 & 0x40000000) != 0);
    case 0x1f:
      return (uint)((in_r0 & 0x80000000) != 0);
    default:
      return 0;
    }
  }
  return in_r0;
}

/* ---- sar_s32 at 0xa3180, called by: FUN_00031e1c, FUN_00031fb6, FUN_00032192, FUN_0003237c, FUN_00032526 */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift r0 right by r1 */

uint sar_s32(void)

{
  uint in_r0;
  uint uVar1;
  int in_r1;
  
  if (in_r1 < 0) {
    return in_r0;
  }
  if (0x1f < in_r1) {
    if ((in_r0 & 0x80000000) == 0) {
      return 0;
    }
    return 0xffffffff;
  }
  if (((in_r0 & 0x80000000) == 0) && (8 < in_r1)) {
    uVar1 = FUN_000a30cc();
    return uVar1;
  }
                    /* WARNING: Could not recover jumptable at 0x000a319e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (*(code *)(&LAB_000a31fe + (char)(&DAT_000a3160)[in_r1]))();
  return uVar1;
}
