/* 37806-RBJ-3150, CVT gearbox ECU, SH7055, big-endian: only the functions we have identified */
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
extern undefined1 DAT_00008410; /* 0x8410 */
extern undefined1 DAT_00008411; /* 0x8411 */
extern undefined1 DAT_00008412; /* 0x8412 */
extern undefined1 DAT_00008413; /* 0x8413 */
extern sbyte cal_096a0; /* 0x96a0 */
extern short cal_096ca; /* 0x96ca */
extern short cal_096cc; /* 0x96cc */
extern sbyte cal_09742; /* 0x9742 */
extern short cal_09744; /* 0x9744 */
extern sbyte cal_09748; /* 0x9748 */
extern sbyte cal_09749; /* 0x9749 */
extern sbyte cal_0974a; /* 0x974a */
extern short cal_09750; /* 0x9750 */
extern short cal_09758; /* 0x9758 */
extern short cal_0975a; /* 0x975a */
extern sbyte cal_09ba6; /* 0x9ba6 */
extern sbyte cal_09bbe; /* 0x9bbe */
extern short cal_09bc0; /* 0x9bc0 */
extern short cal_09bc2; /* 0x9bc2 */
extern short cal_09bc4; /* 0x9bc4 */
extern short cal_09bca; /* 0x9bca */
extern short cal_09bd4; /* 0x9bd4 */
extern short cal_09bde; /* 0x9bde */
extern short cal_09be0; /* 0x9be0 */
extern short cal_09be2; /* 0x9be2 */
extern short cal_09c4c; /* 0x9c4c */
extern short cal_09c78; /* 0x9c78 */
extern sbyte cal_09c97; /* 0x9c97 */
extern sbyte cal_09c99; /* 0x9c99 */
extern short cal_input_torque_adder; /* 0xb92c [verified] */
extern map2d map_engine_torque_model; /* 0xbb50 [verified] speed x load, internal unit about 0.05 Nm */
extern short cal_torque_ceiling_normal; /* 0xbb64 [verified] 0.02 Nm = 175 Nm */
extern short cal_torque_ceiling_reverse; /* 0xbb66 [verified] 0.02 Nm = 105 Nm */
extern sbyte cal_0c084; /* 0xc084 */
extern sbyte cal_0c085; /* 0xc085 */
extern sbyte cal_0c086; /* 0xc086 */
extern map1d map1d_0c0b0; /* 0xc0b0 */
extern map1d map1d_0c0bc; /* 0xc0bc */
extern map1d map1d_0c0c8; /* 0xc0c8 */
extern short cal_0c0d4; /* 0xc0d4 */
extern sbyte cal_0c204; /* 0xc204 */
extern sbyte cal_0c205; /* 0xc205 */
extern short cal_0c206; /* 0xc206 */
extern sbyte cal_0c218; /* 0xc218 */
extern sbyte cal_0c219; /* 0xc219 */
extern sbyte cal_0c21a; /* 0xc21a */
extern short cal_0c224; /* 0xc224 */
extern short cal_0c226; /* 0xc226 */
extern map1d map1d_0c238; /* 0xc238 */
extern sbyte cal_0cb46; /* 0xcb46 */
extern sbyte cal_0cb47; /* 0xcb47 */
extern sbyte cal_0cb48; /* 0xcb48 */
extern sbyte cal_0cb49; /* 0xcb49 */
extern sbyte cal_0cb4a; /* 0xcb4a */
extern sbyte cal_0cb4b; /* 0xcb4b */
extern sbyte cal_0cb4c; /* 0xcb4c */
extern sbyte cal_0cb4d; /* 0xcb4d */
extern sbyte cal_0cb4e; /* 0xcb4e */
extern sbyte cal_0dfe6; /* 0xdfe6 */
extern sbyte cal_0e678; /* 0xe678 */
extern sbyte cal_0e67a; /* 0xe67a */
extern short cal_0e67c; /* 0xe67c */
extern short cal_0e67e; /* 0xe67e */
extern sbyte cal_0e680; /* 0xe680 */
extern short cal_0e682; /* 0xe682 */
extern short cal_14438; /* 0x14438 */
extern short cal_1443a; /* 0x1443a */
extern short cal_1443c; /* 0x1443c */
extern map1d map_motor_torque_fallback_assist; /* 0x14890 [verified] used when a fallback flag is set */
extern map1d map_motor_torque_fallback_regen; /* 0x1489c [verified] used when a fallback flag is set */
extern map1d map_motor_margin_gain; /* 0x148a8 [verified] /65536, 0.96 to 8.11 % */
extern short cal_14992; /* 0x14992 */
extern short cal_torque_gain_reverse; /* 0x151fa [verified] Q14, 1.786 */
extern short cal_169f0; /* 0x169f0 */
extern sbyte cal_16c85; /* 0x16c85 */
extern sbyte cal_16c89; /* 0x16c89 */
extern sbyte cal_16c8a; /* 0x16c8a */
extern sbyte cal_16cca; /* 0x16cca */
extern sbyte cal_16cd5; /* 0x16cd5 */
extern sbyte cal_16cde; /* 0x16cde */
extern sbyte cal_16ceb; /* 0x16ceb */
extern sbyte cal_176e4; /* 0x176e4 */
extern sbyte cal_176e5; /* 0x176e5 */
extern short cal_p1890_thresholds_inf[8]; /* 0x17b34 [inferred] */
extern sbyte cal_186ca; /* 0x186ca */
extern sbyte cal_19b6e; /* 0x19b6e */
extern short cal_19b88; /* 0x19b88 */
extern short cal_19b8a; /* 0x19b8a */
extern short cal_19b9c; /* 0x19b9c */
extern short cal_19b9e; /* 0x19b9e */
extern short cal_19ba0; /* 0x19ba0 */
extern short cal_19ba2; /* 0x19ba2 */
extern short cal_19ba4; /* 0x19ba4 */
extern short cal_19c1e; /* 0x19c1e */
extern short cal_19c20; /* 0x19c20 */
extern short cal_19c22; /* 0x19c22 */
extern short cal_19c24; /* 0x19c24 */
extern short cal_19c26; /* 0x19c26 */
extern map1d map1d_19c28; /* 0x19c28 */
extern map1d map1d_19c34; /* 0x19c34 */
extern map1d map1d_19c40; /* 0x19c40 */
extern map1d map1d_19c4c; /* 0x19c4c */
extern map1d map1d_19c58; /* 0x19c58 */
extern map1d map1d_1ac54; /* 0x1ac54 */
extern int cal_1b130; /* 0x1b130 */
extern void * PTR_LAB_000639e0; /* 0x639e0 */
extern undefined2 DAT_ffff7196; /* 0xffff7196 */
extern undefined4 DAT_ffff7420; /* 0xffff7420 */
extern undefined4 DAT_ffff7424; /* 0xffff7424 */
extern undefined4 DAT_ffff7428; /* 0xffff7428 */
extern undefined4 DAT_ffff742c; /* 0xffff742c */
extern undefined2 DAT_ffff7458; /* 0xffff7458 */
extern undefined2 DAT_ffff745a; /* 0xffff745a */
extern undefined4 DAT_ffff745c; /* 0xffff745c */
extern undefined4 DAT_ffff7460; /* 0xffff7460 */
extern undefined4 DAT_ffff7464; /* 0xffff7464 */
extern undefined4 DAT_ffff7468; /* 0xffff7468 */
extern undefined4 DAT_ffff7474; /* 0xffff7474 */
extern undefined4 DAT_ffff7478; /* 0xffff7478 */
extern undefined4 DAT_ffff747c; /* 0xffff747c */
extern undefined1 DAT_ffff7480; /* 0xffff7480 */
extern undefined1 DAT_ffff74c0; /* 0xffff74c0 */
extern undefined1 DAT_ffff74c1; /* 0xffff74c1 */
extern undefined1 DAT_ffff74c2; /* 0xffff74c2 */
extern undefined1 DAT_ffff74c3; /* 0xffff74c3 */
extern undefined1 DAT_ffff74c4; /* 0xffff74c4 */
extern undefined1 DAT_ffff74c5; /* 0xffff74c5 */
extern undefined1 DAT_ffff74c6; /* 0xffff74c6 */
extern undefined1 DAT_ffff74c7; /* 0xffff74c7 */
extern undefined1 DAT_ffff74c8; /* 0xffff74c8 */
extern undefined1 DAT_ffff74c9; /* 0xffff74c9 */
extern undefined1 DAT_ffff74ca; /* 0xffff74ca */
extern undefined1 DAT_ffff74cb; /* 0xffff74cb */
extern undefined1 DAT_ffff74cc; /* 0xffff74cc */
extern undefined1 DAT_ffff74cd; /* 0xffff74cd */
extern undefined1 DAT_ffff74ce; /* 0xffff74ce */
extern undefined1 DAT_ffff74cf; /* 0xffff74cf */
extern undefined1 DAT_ffff74d0; /* 0xffff74d0 */
extern undefined1 DAT_ffff74d1; /* 0xffff74d1 */
extern undefined1 DAT_ffff74d2; /* 0xffff74d2 */
extern undefined1 DAT_ffff74d3; /* 0xffff74d3 */
extern undefined1 DAT_ffff74d4; /* 0xffff74d4 */
extern undefined1 DAT_ffff74e8; /* 0xffff74e8 */
extern undefined1 DAT_ffff74fc; /* 0xffff74fc */
extern undefined4 DAT_ffff7510; /* 0xffff7510 */
extern undefined4 DAT_ffff7530; /* 0xffff7530 */
extern undefined4 DAT_ffff7534; /* 0xffff7534 */
extern undefined1 DAT_ffff7544; /* 0xffff7544 */
extern undefined1 DAT_ffff764c; /* 0xffff764c */
extern undefined1 DAT_ffff764d; /* 0xffff764d */
extern undefined4 DAT_ffff7654; /* 0xffff7654 */
extern undefined1 DAT_ffff7658; /* 0xffff7658 */
extern undefined1 DAT_ffff7660; /* 0xffff7660 */
extern undefined1 DAT_ffff7661; /* 0xffff7661 */
extern undefined1 DAT_ffff775a; /* 0xffff775a */
extern undefined1 DAT_ffff775b; /* 0xffff775b */
extern undefined1 DAT_ffff775c; /* 0xffff775c */
extern undefined1 DAT_ffff775d; /* 0xffff775d */
extern undefined2 DAT_ffff775e; /* 0xffff775e */
extern undefined2 DAT_ffff7770; /* 0xffff7770 */
extern undefined2 DAT_ffff7772; /* 0xffff7772 */
extern undefined2 DAT_ffff7774; /* 0xffff7774 */
extern undefined2 DAT_ffff7778; /* 0xffff7778 */
extern undefined2 DAT_ffff777a; /* 0xffff777a */
extern undefined2 DAT_ffff7780; /* 0xffff7780 */
extern undefined2 DAT_ffff7782; /* 0xffff7782 */
extern undefined2 DAT_ffff7784; /* 0xffff7784 */
extern undefined2 DAT_ffff7786; /* 0xffff7786 */
extern undefined2 DAT_ffff778a; /* 0xffff778a */
extern undefined2 DAT_ffff778c; /* 0xffff778c */
extern undefined2 DAT_ffff778e; /* 0xffff778e */
extern undefined1 DAT_ffff7790; /* 0xffff7790 */
extern undefined1 DAT_ffff7791; /* 0xffff7791 */
extern undefined2 DAT_ffff7792; /* 0xffff7792 */
extern undefined2 DAT_ffff7794; /* 0xffff7794 */
extern undefined2 DAT_ffff7796; /* 0xffff7796 */
extern undefined2 DAT_ffff7798; /* 0xffff7798 */
extern undefined2 DAT_ffff779e; /* 0xffff779e */
extern undefined2 DAT_ffff77a0; /* 0xffff77a0 */
extern undefined2 DAT_ffff77a2; /* 0xffff77a2 */
extern undefined2 DAT_ffff77a4; /* 0xffff77a4 */
extern undefined2 DAT_ffff77a6; /* 0xffff77a6 */
extern undefined1 DAT_ffff77a8; /* 0xffff77a8 */
extern undefined1 DAT_ffff77bc; /* 0xffff77bc */
extern undefined2 DAT_ffff77be; /* 0xffff77be */
extern undefined2 DAT_ffff77c0; /* 0xffff77c0 */
extern undefined2 DAT_ffff77c2; /* 0xffff77c2 */
extern undefined2 DAT_ffff77c4; /* 0xffff77c4 */
extern undefined2 DAT_ffff77c6; /* 0xffff77c6 */
extern undefined1 DAT_ffff77d0; /* 0xffff77d0 */
extern undefined1 DAT_ffff77e4; /* 0xffff77e4 */
extern undefined2 DAT_ffff781a; /* 0xffff781a */
extern undefined2 DAT_ffff781c; /* 0xffff781c */
extern undefined2 DAT_ffff7822; /* 0xffff7822 */
extern undefined2 DAT_ffff7828; /* 0xffff7828 */
extern undefined2 DAT_ffff782e; /* 0xffff782e */
extern undefined2 DAT_ffff7830; /* 0xffff7830 */
extern undefined1 DAT_ffff7839; /* 0xffff7839 */
extern undefined1 DAT_ffff783a; /* 0xffff783a */
extern undefined1 DAT_ffff783b; /* 0xffff783b */
extern undefined1 DAT_ffff7844; /* 0xffff7844 */
extern undefined1 DAT_ffff7845; /* 0xffff7845 */
extern undefined1 DAT_ffff7846; /* 0xffff7846 */
extern undefined1 DAT_ffff7847; /* 0xffff7847 */
extern undefined1 DAT_ffff7848; /* 0xffff7848 */
extern undefined1 DAT_ffff7849; /* 0xffff7849 */
extern undefined1 DAT_ffff784f; /* 0xffff784f */
extern undefined1 DAT_ffff7850; /* 0xffff7850 */
extern undefined1 DAT_ffff785d; /* 0xffff785d */
extern undefined1 DAT_ffff785e; /* 0xffff785e */
extern undefined1 DAT_ffff785f; /* 0xffff785f */
extern undefined1 DAT_ffff7860; /* 0xffff7860 */
extern undefined1 DAT_ffff7861; /* 0xffff7861 */
extern undefined1 DAT_ffff7862; /* 0xffff7862 */
extern undefined1 DAT_ffff7876; /* 0xffff7876 */
extern undefined1 DAT_ffff7877; /* 0xffff7877 */
extern undefined1 DAT_ffff787f; /* 0xffff787f */
extern undefined4 DAT_ffff7884; /* 0xffff7884 */
extern undefined4 DAT_ffff78c0; /* 0xffff78c0 */
extern undefined1 DAT_ffff79fc; /* 0xffff79fc */
extern undefined2 DAT_ffff7a60; /* 0xffff7a60 */
extern undefined2 DAT_ffff7ffa; /* 0xffff7ffa */
extern undefined2 DAT_ffff8002; /* 0xffff8002 */
extern undefined2 DAT_ffff8004; /* 0xffff8004 */
extern undefined2 DAT_ffff8020; /* 0xffff8020 */
extern undefined2 DAT_ffff8024; /* 0xffff8024 */
extern undefined2 DAT_ffff8036; /* 0xffff8036 */
extern undefined2 DAT_ffff8038; /* 0xffff8038 */
extern undefined2 DAT_ffff8046; /* 0xffff8046 */
extern undefined2 DAT_ffff804c; /* 0xffff804c */
extern undefined2 DAT_ffff804e; /* 0xffff804e */
extern undefined2 DAT_ffff8058; /* 0xffff8058 */
extern undefined2 DAT_ffff8062; /* 0xffff8062 */
extern undefined2 DAT_ffff807a; /* 0xffff807a */
extern undefined2 DAT_ffff807c; /* 0xffff807c */
extern undefined2 DAT_ffff807e; /* 0xffff807e */
extern short rx_115_torque_request; /* 0xffff8080 [verified] 0x115 B1B2, 0.02 Nm */
extern short rx_12F_b4b5; /* 0xffff8082 [verified] meaning unknown */
extern short rx_12F_b6_x4; /* 0xffff8084 [verified] pedal sensor B raw */
extern short rx_12F_total_demand; /* 0xffff8086 [verified] 0x12F B2B3, 0.02 Nm */
extern short rx_12F_b0b1; /* 0xffff8088 [verified] meaning unknown */
extern short motor_torque_actual; /* 0xffff808a [verified] 0x141 B4B5, 0.02 Nm */
extern short motor_torque_max; /* 0xffff808c [verified] 0x141 B0B1; stored, no reader found */
extern short motor_torque_min; /* 0xffff808e [verified] 0x141 B2B3; stored, no reader found */
extern undefined2 DAT_ffff809e; /* 0xffff809e */
extern short battery_discharge_limit_179; /* 0xffff80a0 [verified] 0x179 B2B3, W; stored, no reader found */
extern short battery_charge_limit_179; /* 0xffff80a2 [verified] 0x179 B0B1, W; stored, no reader found */
extern undefined2 DAT_ffff80a4; /* 0xffff80a4 */
extern undefined2 DAT_ffff80b8; /* 0xffff80b8 */
extern undefined2 DAT_ffff80be; /* 0xffff80be */
extern undefined2 DAT_ffff80d6; /* 0xffff80d6 */
extern undefined2 DAT_ffff80d8; /* 0xffff80d8 */
extern undefined2 DAT_ffff80dc; /* 0xffff80dc */
extern short input_torque; /* 0xffff8136 [verified] input-torque estimate with margin, about 0.05 Nm per bit */
extern short input_torque_base; /* 0xffff8138 [verified] estimate before the margin */
extern short engine_torque_model; /* 0xffff813a [verified] raw output of engine map 0xBB50 */
extern undefined2 DAT_ffff813c; /* 0xffff813c */
extern undefined2 DAT_ffff813e; /* 0xffff813e */
extern short torque_ceiling_tx; /* 0xffff8140 [verified] 0x13D B5B6 */
extern undefined2 DAT_ffff8164; /* 0xffff8164 */
extern undefined2 DAT_ffff816a; /* 0xffff816a */
extern undefined2 DAT_ffff816c; /* 0xffff816c */
extern undefined2 DAT_ffff816e; /* 0xffff816e */
extern undefined2 DAT_ffff817e; /* 0xffff817e */
extern short pulley_speed_b_inf; /* 0xffff8188 [inferred] compared in the P1890 monitor */
extern undefined2 DAT_ffff823e; /* 0xffff823e */
extern undefined2 DAT_ffff8246; /* 0xffff8246 */
extern undefined2 DAT_ffff8266; /* 0xffff8266 */
extern undefined2 DAT_ffff8268; /* 0xffff8268 */
extern undefined2 DAT_ffff826e; /* 0xffff826e */
extern undefined2 DAT_ffff8296; /* 0xffff8296 */
extern undefined2 DAT_ffff82ba; /* 0xffff82ba */
extern undefined2 DAT_ffff8426; /* 0xffff8426 */
extern short torque_gain_q14; /* 0xffff8466 [verified] 16384 = 1.0 */
extern undefined2 DAT_ffff846e; /* 0xffff846e */
extern short torque_offset; /* 0xffff8474 [verified] */
extern undefined2 DAT_ffff848a; /* 0xffff848a */
extern undefined2 DAT_ffff848c; /* 0xffff848c */
extern undefined2 DAT_ffff848e; /* 0xffff848e */
extern undefined2 DAT_ffff8498; /* 0xffff8498 */
extern undefined2 DAT_ffff849a; /* 0xffff849a */
extern undefined2 DAT_ffff849c; /* 0xffff849c */
extern undefined2 DAT_ffff84d8; /* 0xffff84d8 */
extern undefined2 DAT_ffff8606; /* 0xffff8606 */
extern undefined2 DAT_ffff860a; /* 0xffff860a */
extern undefined2 DAT_ffff860e; /* 0xffff860e */
extern undefined2 DAT_ffff8662; /* 0xffff8662 */
extern short motor_torque_selected; /* 0xffff8664 [verified] */
extern short motor_torque_used; /* 0xffff8666 [verified] */
extern short motor_torque_margin; /* 0xffff8668 [verified] */
extern short motor_margin_gain; /* 0xffff866a [verified] /65536 */
extern undefined2 DAT_ffff867c; /* 0xffff867c */
extern undefined2 DAT_ffff86bc; /* 0xffff86bc */
extern short engine_speed_inf; /* 0xffff86c4 [inferred] probably 0.25 rpm per bit */
extern undefined2 DAT_ffff86fa; /* 0xffff86fa */
extern undefined2 DAT_ffff8700; /* 0xffff8700 */
extern short engine_load_inf; /* 0xffff8708 [inferred] */
extern undefined2 DAT_ffff8728; /* 0xffff8728 */
extern short tx_161_b0b1; /* 0xffff8736 [verified] meaning unknown */
extern short tx_161_b6_source; /* 0xffff8738 [verified] meaning unknown */
extern undefined2 DAT_ffff873c; /* 0xffff873c */
extern undefined2 DAT_ffff87b4; /* 0xffff87b4 */
extern undefined2 DAT_ffff87b8; /* 0xffff87b8 */
extern undefined2 DAT_ffff87bc; /* 0xffff87bc */
extern undefined2 DAT_ffff881c; /* 0xffff881c */
extern undefined2 DAT_ffff8834; /* 0xffff8834 */
extern undefined2 DAT_ffff8836; /* 0xffff8836 */
extern undefined2 DAT_ffff8854; /* 0xffff8854 */
extern undefined2 DAT_ffff8864; /* 0xffff8864 */
extern undefined2 DAT_ffff8868; /* 0xffff8868 */
extern undefined2 DAT_ffff88ae; /* 0xffff88ae */
extern undefined2 DAT_ffff88b0; /* 0xffff88b0 */
extern undefined2 DAT_ffff88b2; /* 0xffff88b2 */
extern undefined2 DAT_ffff88b4; /* 0xffff88b4 */
extern undefined2 DAT_ffff88c2; /* 0xffff88c2 */
extern undefined2 DAT_ffff8916; /* 0xffff8916 */
extern undefined2 DAT_ffff8942; /* 0xffff8942 */
extern short pulley_speed_a_inf; /* 0xffff8944 [inferred] compared in the P1890 monitor */
extern undefined2 DAT_ffff8962; /* 0xffff8962 */
extern undefined2 DAT_ffff89ae; /* 0xffff89ae */
extern undefined2 DAT_ffff89b0; /* 0xffff89b0 */
extern short input_torque_scaled; /* 0xffff89b2 [verified] (8136 - 8474) * gain */
extern undefined2 DAT_ffff89b4; /* 0xffff89b4 */
extern undefined2 DAT_ffff89b6; /* 0xffff89b6 */
extern undefined2 DAT_ffff89b8; /* 0xffff89b8 */
extern short torque_calc_result; /* 0xffff89ba [verified] read by the caller of 0x5A2B4 */
extern undefined2 DAT_ffff89bc; /* 0xffff89bc */
extern undefined2 DAT_ffff89d2; /* 0xffff89d2 */
extern undefined2 DAT_ffff89d4; /* 0xffff89d4 */
extern undefined2 DAT_ffff89de; /* 0xffff89de */
extern undefined2 DAT_ffff89f6; /* 0xffff89f6 */
extern undefined2 DAT_ffff89fc; /* 0xffff89fc */
extern undefined2 DAT_ffff8a0e; /* 0xffff8a0e */
extern short engine_torque_correction_inf; /* 0xffff8a34 [inferred] subtracted from the engine model */
extern short motor_torque_actual_cvt; /* 0xffff8a46 [verified] 808A in the CVT unit */
extern short motor_torque_request_cvt; /* 0xffff8a48 [verified] 8080 in the CVT unit */
extern undefined2 DAT_ffff8a4a; /* 0xffff8a4a */
extern undefined2 DAT_ffff8a4c; /* 0xffff8a4c */
extern undefined2 DAT_ffff8a4e; /* 0xffff8a4e */
extern undefined2 DAT_ffff8a50; /* 0xffff8a50 */
extern undefined2 DAT_ffff8a5c; /* 0xffff8a5c */
extern undefined2 DAT_ffff8a62; /* 0xffff8a62 */
extern undefined2 DAT_ffff8a64; /* 0xffff8a64 */
extern undefined2 DAT_ffff8a66; /* 0xffff8a66 */
extern undefined2 DAT_ffff8a6a; /* 0xffff8a6a */
extern undefined1 DAT_ffff8a9e; /* 0xffff8a9e */
extern undefined1 DAT_ffff8aa4; /* 0xffff8aa4 */
extern undefined1 DAT_ffff8aa7; /* 0xffff8aa7 */
extern undefined1 DAT_ffff8aa9; /* 0xffff8aa9 */
extern undefined1 DAT_ffff8aaa; /* 0xffff8aaa */
extern undefined1 DAT_ffff8aab; /* 0xffff8aab */
extern undefined1 DAT_ffff8aac; /* 0xffff8aac */
extern undefined1 DAT_ffff8aad; /* 0xffff8aad */
extern undefined1 DAT_ffff8aae; /* 0xffff8aae */
extern undefined1 DAT_ffff8aaf; /* 0xffff8aaf */
extern undefined1 DAT_ffff8acf; /* 0xffff8acf */
extern undefined1 DAT_ffff8adc; /* 0xffff8adc */
extern undefined1 DAT_ffff8ae2; /* 0xffff8ae2 */
extern undefined1 DAT_ffff8aef; /* 0xffff8aef */
extern undefined1 DAT_ffff8af0; /* 0xffff8af0 */
extern undefined1 DAT_ffff8b16; /* 0xffff8b16 */
extern undefined1 DAT_ffff8b17; /* 0xffff8b17 */
extern undefined1 DAT_ffff8b18; /* 0xffff8b18 */
extern undefined1 DAT_ffff8b19; /* 0xffff8b19 */
extern undefined1 DAT_ffff8b1e; /* 0xffff8b1e */
extern undefined1 DAT_ffff8b1f; /* 0xffff8b1f */
extern undefined1 DAT_ffff8b20; /* 0xffff8b20 */
extern undefined1 DAT_ffff8b21; /* 0xffff8b21 */
extern undefined1 DAT_ffff8b22; /* 0xffff8b22 */
extern undefined1 DAT_ffff8b23; /* 0xffff8b23 */
extern undefined1 DAT_ffff8b25; /* 0xffff8b25 */
extern undefined1 DAT_ffff8b27; /* 0xffff8b27 */
extern undefined1 DAT_ffff8b2a; /* 0xffff8b2a */
extern undefined1 DAT_ffff8b2b; /* 0xffff8b2b */
extern undefined1 DAT_ffff8b2c; /* 0xffff8b2c */
extern undefined1 DAT_ffff8b2d; /* 0xffff8b2d */
extern undefined1 DAT_ffff8b2e; /* 0xffff8b2e */
extern undefined1 DAT_ffff8b2f; /* 0xffff8b2f */
extern undefined1 DAT_ffff8b30; /* 0xffff8b30 */
extern undefined1 DAT_ffff8b31; /* 0xffff8b31 */
extern undefined1 DAT_ffff8b32; /* 0xffff8b32 */
extern undefined1 DAT_ffff8b33; /* 0xffff8b33 */
extern undefined1 DAT_ffff8b34; /* 0xffff8b34 */
extern undefined1 DAT_ffff8b35; /* 0xffff8b35 */
extern undefined1 DAT_ffff8b36; /* 0xffff8b36 */
extern undefined1 DAT_ffff8b38; /* 0xffff8b38 */
extern undefined1 DAT_ffff8b3e; /* 0xffff8b3e */
extern undefined1 DAT_ffff8b44; /* 0xffff8b44 */
extern undefined1 DAT_ffff8b45; /* 0xffff8b45 */
extern undefined1 DAT_ffff8b50; /* 0xffff8b50 */
extern undefined1 DAT_ffff8b51; /* 0xffff8b51 */
extern undefined1 DAT_ffff8b52; /* 0xffff8b52 */
extern undefined1 DAT_ffff8b53; /* 0xffff8b53 */
extern undefined1 DAT_ffff8b54; /* 0xffff8b54 */
extern undefined1 DAT_ffff8b55; /* 0xffff8b55 */
extern undefined1 DAT_ffff8b56; /* 0xffff8b56 */
extern undefined1 DAT_ffff8b57; /* 0xffff8b57 */
extern undefined1 DAT_ffff8b58; /* 0xffff8b58 */
extern undefined1 DAT_ffff8b59; /* 0xffff8b59 */
extern undefined1 DAT_ffff8b5a; /* 0xffff8b5a */
extern undefined1 DAT_ffff8b5b; /* 0xffff8b5b */
extern undefined1 DAT_ffff8b5c; /* 0xffff8b5c */
extern undefined1 DAT_ffff8b5e; /* 0xffff8b5e */
extern undefined1 DAT_ffff8b5f; /* 0xffff8b5f */
extern undefined1 DAT_ffff8b60; /* 0xffff8b60 */
extern undefined1 DAT_ffff8b61; /* 0xffff8b61 */
extern undefined1 DAT_ffff8b62; /* 0xffff8b62 */
extern undefined1 DAT_ffff8b63; /* 0xffff8b63 */
extern undefined1 DAT_ffff8b65; /* 0xffff8b65 */
extern undefined1 DAT_ffff8b74; /* 0xffff8b74 */
extern undefined1 DAT_ffff8b75; /* 0xffff8b75 */
extern undefined1 DAT_ffff8b76; /* 0xffff8b76 */
extern undefined1 DAT_ffff8b77; /* 0xffff8b77 */
extern undefined1 DAT_ffff8b78; /* 0xffff8b78 */
extern byte mcm_can_fault_latch; /* 0xffff8b79 [verified] 0x141 or 0x179 lost; cleared only at init */
extern undefined1 DAT_ffff8b7a; /* 0xffff8b7a */
extern undefined1 DAT_ffff8b7b; /* 0xffff8b7b */
extern undefined1 DAT_ffff8b7c; /* 0xffff8b7c */
extern undefined1 DAT_ffff8b7d; /* 0xffff8b7d */
extern undefined1 DAT_ffff8b7e; /* 0xffff8b7e */
extern undefined1 DAT_ffff8b7f; /* 0xffff8b7f */
extern undefined1 DAT_ffff8b80; /* 0xffff8b80 */
extern undefined1 DAT_ffff8b81; /* 0xffff8b81 */
extern undefined1 DAT_ffff8b82; /* 0xffff8b82 */
extern undefined1 DAT_ffff8b83; /* 0xffff8b83 */
extern undefined1 DAT_ffff8b84; /* 0xffff8b84 */
extern undefined1 DAT_ffff8b9c; /* 0xffff8b9c */
extern undefined1 DAT_ffff8b9d; /* 0xffff8b9d */
extern undefined1 DAT_ffff8b9e; /* 0xffff8b9e */
extern undefined1 DAT_ffff8b9f; /* 0xffff8b9f */
extern undefined1 DAT_ffff8ba0; /* 0xffff8ba0 */
extern undefined1 DAT_ffff8ba1; /* 0xffff8ba1 */
extern undefined1 DAT_ffff8ba2; /* 0xffff8ba2 */
extern undefined1 DAT_ffff8ba3; /* 0xffff8ba3 */
extern undefined1 DAT_ffff8ba5; /* 0xffff8ba5 */
extern undefined1 DAT_ffff8baa; /* 0xffff8baa */
extern undefined1 DAT_ffff8bad; /* 0xffff8bad */
extern undefined1 DAT_ffff8bb2; /* 0xffff8bb2 */
extern undefined1 DAT_ffff8be7; /* 0xffff8be7 */
extern undefined1 DAT_ffff8c50; /* 0xffff8c50 */
extern undefined1 DAT_ffff8c53; /* 0xffff8c53 */
extern undefined1 DAT_ffff8c58; /* 0xffff8c58 */
extern undefined1 DAT_ffff8c5e; /* 0xffff8c5e */
extern undefined1 DAT_ffff8c63; /* 0xffff8c63 */
extern undefined1 DAT_ffff8c67; /* 0xffff8c67 */
extern undefined1 DAT_ffff8c6b; /* 0xffff8c6b */
extern undefined1 DAT_ffff8c74; /* 0xffff8c74 */
extern undefined1 DAT_ffff8c75; /* 0xffff8c75 */
extern undefined1 DAT_ffff8c76; /* 0xffff8c76 */
extern undefined1 DAT_ffff8c77; /* 0xffff8c77 */
extern undefined1 DAT_ffff8c78; /* 0xffff8c78 */
extern undefined1 DAT_ffff8c7d; /* 0xffff8c7d */
extern undefined1 DAT_ffff8c7e; /* 0xffff8c7e */
extern undefined1 DAT_ffff8c7f; /* 0xffff8c7f */
extern undefined1 DAT_ffff8c80; /* 0xffff8c80 */
extern undefined1 DAT_ffff8c81; /* 0xffff8c81 */
extern undefined1 DAT_ffff8c82; /* 0xffff8c82 */
extern undefined1 DAT_ffff8c86; /* 0xffff8c86 */
extern undefined1 DAT_ffff8c87; /* 0xffff8c87 */
extern undefined1 DAT_ffff8c8a; /* 0xffff8c8a */
extern undefined1 DAT_ffff8c8b; /* 0xffff8c8b */
extern undefined1 DAT_ffff8c90; /* 0xffff8c90 */
extern undefined1 DAT_ffff8c91; /* 0xffff8c91 */
extern undefined1 DAT_ffff8c93; /* 0xffff8c93 */
extern undefined1 DAT_ffff8c94; /* 0xffff8c94 */
extern byte motor_torque_fallback_b; /* 0xffff8c96 [verified] cause unknown */
extern undefined1 DAT_ffff8ca7; /* 0xffff8ca7 */
extern undefined1 DAT_ffff8cb4; /* 0xffff8cb4 */
extern undefined1 DAT_ffff8cb5; /* 0xffff8cb5 */
extern byte motor_torque_fallback_a; /* 0xffff8cbf [verified] cause unknown */
extern undefined1 DAT_ffff8ccc; /* 0xffff8ccc */
extern undefined1 DAT_ffff8ccd; /* 0xffff8ccd */
extern undefined1 DAT_ffff8cce; /* 0xffff8cce */
extern undefined1 DAT_ffff8ccf; /* 0xffff8ccf */
extern undefined1 DAT_ffff8cd0; /* 0xffff8cd0 */
extern undefined1 DAT_ffff8cd1; /* 0xffff8cd1 */
extern undefined1 DAT_ffff8cd3; /* 0xffff8cd3 */
extern undefined1 DAT_ffff8cd4; /* 0xffff8cd4 */
extern undefined1 DAT_ffff8d35; /* 0xffff8d35 */
extern undefined1 DAT_ffff8d36; /* 0xffff8d36 */
extern undefined1 DAT_ffff8d37; /* 0xffff8d37 */
extern undefined1 DAT_ffff8d3f; /* 0xffff8d3f */
extern undefined1 DAT_ffff8d44; /* 0xffff8d44 */
extern undefined1 DAT_ffff8d45; /* 0xffff8d45 */
extern undefined1 DAT_ffff8d47; /* 0xffff8d47 */
extern undefined1 DAT_ffff8d4a; /* 0xffff8d4a */
extern undefined1 DAT_ffff8d4d; /* 0xffff8d4d */
extern undefined1 DAT_ffff8d4f; /* 0xffff8d4f */
extern undefined1 DAT_ffff8d61; /* 0xffff8d61 */
extern undefined1 DAT_ffff8d62; /* 0xffff8d62 */
extern undefined1 DAT_ffff8d6a; /* 0xffff8d6a */
extern undefined1 DAT_ffff8d6b; /* 0xffff8d6b */
extern undefined1 DAT_ffff8d7d; /* 0xffff8d7d */
extern undefined1 DAT_ffff8d82; /* 0xffff8d82 */
extern undefined1 DAT_ffff8d8c; /* 0xffff8d8c */
extern undefined1 DAT_ffff8d9a; /* 0xffff8d9a */
extern undefined1 DAT_ffff8d9d; /* 0xffff8d9d */
extern undefined1 DAT_ffff8d9f; /* 0xffff8d9f */
extern undefined1 DAT_ffff8daf; /* 0xffff8daf */
extern undefined1 DAT_ffff8db0; /* 0xffff8db0 */
extern undefined1 DAT_ffff8db1; /* 0xffff8db1 */
extern undefined1 DAT_ffff8db2; /* 0xffff8db2 */
extern undefined1 DAT_ffff8db3; /* 0xffff8db3 */
extern undefined1 DAT_ffff8db4; /* 0xffff8db4 */
extern undefined1 DAT_ffff8db5; /* 0xffff8db5 */
extern undefined1 DAT_ffff8db6; /* 0xffff8db6 */
extern undefined1 DAT_ffff8dc2; /* 0xffff8dc2 */
extern undefined1 DAT_ffff8ddd; /* 0xffff8ddd */
extern byte motor_torque_fallback_c; /* 0xffff8df8 [verified] cause unknown */
extern undefined1 DAT_ffff8df9; /* 0xffff8df9 */
extern undefined1 DAT_ffff8dfa; /* 0xffff8dfa */
extern undefined1 DAT_ffff8e01; /* 0xffff8e01 */
extern undefined1 DAT_ffff8e0d; /* 0xffff8e0d */
extern undefined1 DAT_ffff8e20; /* 0xffff8e20 */
extern undefined1 DAT_ffff8e82; /* 0xffff8e82 */
extern undefined1 DAT_ffff8e90; /* 0xffff8e90 */
extern undefined1 DAT_ffff8e9b; /* 0xffff8e9b */
extern undefined1 DAT_ffff8e9f; /* 0xffff8e9f */
extern undefined1 DAT_ffff8eb5; /* 0xffff8eb5 */
extern undefined1 DAT_ffff8ec7; /* 0xffff8ec7 */
extern undefined1 DAT_ffff8ecf; /* 0xffff8ecf */
extern undefined1 DAT_ffff8ed7; /* 0xffff8ed7 */
extern undefined1 DAT_ffff8ee5; /* 0xffff8ee5 */
extern undefined1 DAT_ffff8f0a; /* 0xffff8f0a */
extern undefined1 DAT_ffff8f0b; /* 0xffff8f0b */
extern undefined1 DAT_ffff8f32; /* 0xffff8f32 */
extern undefined1 DAT_ffff8f33; /* 0xffff8f33 */
extern undefined1 DAT_ffff8f34; /* 0xffff8f34 */
extern undefined1 DAT_ffff8f35; /* 0xffff8f35 */
extern undefined1 DAT_ffff8f36; /* 0xffff8f36 */
extern undefined1 DAT_ffff8f37; /* 0xffff8f37 */
extern undefined1 DAT_ffff8f38; /* 0xffff8f38 */
extern undefined1 DAT_ffff8f39; /* 0xffff8f39 */
extern undefined1 DAT_ffff8f3a; /* 0xffff8f3a */
extern undefined1 DAT_ffff8f3b; /* 0xffff8f3b */
extern undefined1 DAT_ffff8f3c; /* 0xffff8f3c */
extern undefined1 DAT_ffff8f3d; /* 0xffff8f3d */
extern undefined1 DAT_ffff8f3e; /* 0xffff8f3e */
extern undefined1 DAT_ffff8f3f; /* 0xffff8f3f */
extern undefined1 DAT_ffff8f40; /* 0xffff8f40 */
extern undefined1 DAT_ffff8f80; /* 0xffff8f80 */
extern undefined1 DAT_ffff8fcb; /* 0xffff8fcb */
extern undefined1 DAT_ffff8fe1; /* 0xffff8fe1 */
extern undefined1 DAT_ffff8fe2; /* 0xffff8fe2 */
extern undefined1 DAT_ffff8ff5; /* 0xffff8ff5 */
extern undefined1 DAT_ffff8ff7; /* 0xffff8ff7 */
extern undefined1 DAT_ffff8ff9; /* 0xffff8ff9 */
extern undefined1 DAT_ffff8ffa; /* 0xffff8ffa */
extern undefined1 DAT_ffff8ffb; /* 0xffff8ffb */
extern undefined1 DAT_ffff8ffc; /* 0xffff8ffc */
extern undefined1 DAT_ffff8ffd; /* 0xffff8ffd */
extern undefined1 DAT_ffff9030; /* 0xffff9030 */
extern undefined1 DAT_ffff9053; /* 0xffff9053 */
extern undefined1 DAT_ffff9085; /* 0xffff9085 */
extern byte range_flag_13D_b5_inf; /* 0xffff90b6 [inferred] 0x13D B4 b5, probably D range */
extern undefined1 DAT_ffff90b8; /* 0xffff90b8 */
extern undefined1 DAT_ffff90ba; /* 0xffff90ba */
extern undefined1 DAT_ffff90be; /* 0xffff90be */
extern undefined1 DAT_ffff90c0; /* 0xffff90c0 */
extern undefined1 DAT_ffff90c2; /* 0xffff90c2 */
extern undefined1 DAT_ffff90c7; /* 0xffff90c7 */
extern undefined1 DAT_ffff90e5; /* 0xffff90e5 */
extern undefined1 DAT_ffff90e7; /* 0xffff90e7 */
extern undefined1 DAT_ffff9110; /* 0xffff9110 */
extern undefined1 DAT_ffff9116; /* 0xffff9116 */
extern undefined1 DAT_ffff9117; /* 0xffff9117 */
extern undefined1 DAT_ffff911a; /* 0xffff911a */
extern undefined1 DAT_ffff9122; /* 0xffff9122 */
extern undefined1 DAT_ffff9124; /* 0xffff9124 */
extern undefined1 DAT_ffff9136; /* 0xffff9136 */
extern undefined1 DAT_ffff9144; /* 0xffff9144 */
extern undefined1 DAT_ffff914c; /* 0xffff914c */
extern byte reverse_state_inf; /* 0xffff9170 [inferred] set in reverse on the logged drive */
extern undefined1 DAT_ffff9171; /* 0xffff9171 */
extern undefined1 DAT_ffff9189; /* 0xffff9189 */
extern undefined1 DAT_ffff9207; /* 0xffff9207 */
extern undefined1 DAT_ffff920f; /* 0xffff920f */
extern undefined1 DAT_ffff9210; /* 0xffff9210 */
extern undefined1 DAT_ffff9211; /* 0xffff9211 */
extern undefined1 DAT_ffff9212; /* 0xffff9212 */
extern undefined1 DAT_ffff924f; /* 0xffff924f */
extern undefined1 DAT_ffff9256; /* 0xffff9256 */
extern undefined1 DAT_ffff9257; /* 0xffff9257 */
extern undefined1 DAT_ffff9290; /* 0xffff9290 */
extern undefined1 DAT_ffff92bf; /* 0xffff92bf */
extern undefined1 DAT_ffff92c2; /* 0xffff92c2 */
extern undefined1 DAT_ffff92d0; /* 0xffff92d0 */
extern undefined1 DAT_ffff92d1; /* 0xffff92d1 */
extern undefined1 DAT_ffff92e5; /* 0xffff92e5 */
extern undefined1 DAT_ffff92ee; /* 0xffff92ee */
extern undefined1 DAT_ffff92f1; /* 0xffff92f1 */
extern undefined1 DAT_ffff92f6; /* 0xffff92f6 */
extern undefined1 DAT_ffff92f9; /* 0xffff92f9 */
extern undefined1 DAT_ffff92fa; /* 0xffff92fa */
extern undefined1 DAT_ffff92fb; /* 0xffff92fb */
extern undefined1 DAT_ffff92fc; /* 0xffff92fc */
extern undefined1 DAT_ffff934e; /* 0xffff934e */
extern undefined1 DAT_ffff934f; /* 0xffff934f */
extern undefined1 DAT_ffff935a; /* 0xffff935a */
extern undefined1 DAT_ffff935b; /* 0xffff935b */
extern undefined1 DAT_ffff935e; /* 0xffff935e */
extern undefined1 DAT_ffff936f; /* 0xffff936f */
extern undefined1 DAT_ffff9374; /* 0xffff9374 */
extern undefined1 DAT_ffff9391; /* 0xffff9391 */
extern undefined1 DAT_ffffb396; /* 0xffffb396 */
extern undefined1 DAT_ffffb397; /* 0xffffb397 */
extern undefined1 DAT_ffffb3a9; /* 0xffffb3a9 */
extern undefined1 DAT_ffffb3aa; /* 0xffffb3aa */
extern undefined2 DAT_ffffb3b4; /* 0xffffb3b4 */
extern undefined2 DAT_ffffb3da; /* 0xffffb3da */
extern undefined2 DAT_ffffb3dc; /* 0xffffb3dc */
extern undefined2 DAT_ffffb3e2; /* 0xffffb3e2 */
extern undefined2 DAT_ffffb3ec; /* 0xffffb3ec */
extern undefined2 DAT_ffffb3ee; /* 0xffffb3ee */
extern undefined2 DAT_ffffb400; /* 0xffffb400 */
extern undefined2 DAT_ffffb402; /* 0xffffb402 */
extern undefined2 DAT_ffffb41e; /* 0xffffb41e */
extern undefined2 DAT_ffffb420; /* 0xffffb420 */
extern undefined2 DAT_ffffb44a; /* 0xffffb44a */
extern undefined2 DAT_ffffb5d2; /* 0xffffb5d2 */
extern undefined2 DAT_ffffb622; /* 0xffffb622 */
extern undefined2 DAT_ffffb628; /* 0xffffb628 */
extern undefined2 DAT_ffffb62a; /* 0xffffb62a */
extern undefined2 DAT_ffffb65c; /* 0xffffb65c */
extern undefined2 DAT_ffffb666; /* 0xffffb666 */
extern undefined2 DAT_ffffb668; /* 0xffffb668 */
extern undefined2 DAT_ffffb66a; /* 0xffffb66a */
extern undefined2 DAT_ffffb66c; /* 0xffffb66c */
extern undefined2 DAT_ffffb6d8; /* 0xffffb6d8 */
extern undefined4 DAT_ffffd600; /* 0xffffd600 */
extern undefined4 DAT_ffffd608; /* 0xffffd608 */
extern undefined4 DAT_ffffd60c; /* 0xffffd60c */
extern undefined1 DAT_ffffd614; /* 0xffffd614 */
extern undefined1 DAT_ffffd615; /* 0xffffd615 */
extern undefined1 DAT_ffffd616; /* 0xffffd616 */
extern undefined1 DAT_ffffd617; /* 0xffffd617 */
extern short tx_161_b2b3; /* 0xffffd692 [verified] 1260 constant in the log; meaning unknown */
extern undefined2 DAT_ffffd724; /* 0xffffd724 */
extern undefined1 DAT_ffffd780; /* 0xffffd780 */
extern undefined1 DAT_ffffd783; /* 0xffffd783 */
extern undefined1 DAT_ffffd8a3; /* 0xffffd8a3 */
extern undefined1 DAT_ffffd8a9; /* 0xffffd8a9 */
extern undefined1 DAT_ffffd8aa; /* 0xffffd8aa */
extern undefined1 DAT_ffffd8ad; /* 0xffffd8ad */
extern undefined1 DAT_ffffd8ae; /* 0xffffd8ae */
extern undefined1 DAT_ffffd8da; /* 0xffffd8da */
extern undefined1 DAT_ffffd8db; /* 0xffffd8db */
extern undefined1 DAT_ffffd907; /* 0xffffd907 */
extern undefined1 DAT_ffffd908; /* 0xffffd908 */
extern undefined1 DAT_ffffd934; /* 0xffffd934 */
extern undefined1 DAT_ffffd935; /* 0xffffd935 */
extern undefined1 DAT_ffffd961; /* 0xffffd961 */
extern undefined1 DAT_ffffd962; /* 0xffffd962 */
extern undefined1 DAT_ffffd98e; /* 0xffffd98e */
extern undefined1 DAT_ffffd98f; /* 0xffffd98f */
extern undefined1 DAT_ffffd9bb; /* 0xffffd9bb */
extern undefined1 DAT_ffffd9bc; /* 0xffffd9bc */
extern undefined1 DAT_ffffd9e8; /* 0xffffd9e8 */
extern undefined1 DAT_ffffd9e9; /* 0xffffd9e9 */
extern undefined1 DAT_ffffda15; /* 0xffffda15 */
extern undefined1 DAT_ffffda16; /* 0xffffda16 */
extern undefined1 DAT_ffffda42; /* 0xffffda42 */
extern undefined1 DAT_ffffda43; /* 0xffffda43 */
extern undefined1 DAT_ffffda6f; /* 0xffffda6f */
extern undefined1 DAT_ffffda9c; /* 0xffffda9c */
extern undefined1 DAT_ffffdac9; /* 0xffffdac9 */
extern undefined1 DAT_ffffdaca; /* 0xffffdaca */
extern undefined1 DAT_ffffdaf6; /* 0xffffdaf6 */
extern undefined1 DAT_ffffdb23; /* 0xffffdb23 */
extern undefined1 DAT_ffffdb24; /* 0xffffdb24 */
extern undefined1 DAT_ffffdb50; /* 0xffffdb50 */
extern undefined1 DAT_ffffdb51; /* 0xffffdb51 */
extern undefined1 DAT_ffffdb52; /* 0xffffdb52 */
extern undefined1 DAT_ffffdb56; /* 0xffffdb56 */
extern undefined1 DAT_ffffdb63; /* 0xffffdb63 */
extern undefined1 DAT_ffffdb64; /* 0xffffdb64 */
extern undefined1 DAT_ffffdb79; /* 0xffffdb79 */
extern undefined1 DAT_ffffdb8e; /* 0xffffdb8e */
extern undefined1 DAT_ffffdba3; /* 0xffffdba3 */
extern undefined1 DAT_ffffdbb8; /* 0xffffdbb8 */
extern undefined1 DAT_ffffdbcd; /* 0xffffdbcd */
extern undefined1 DAT_ffffdbe2; /* 0xffffdbe2 */
extern undefined1 DAT_ffffdbf7; /* 0xffffdbf7 */
extern undefined1 DAT_ffffdc0c; /* 0xffffdc0c */
extern undefined1 DAT_ffffdc21; /* 0xffffdc21 */
extern undefined1 DAT_ffffdc36; /* 0xffffdc36 */
extern undefined1 DAT_ffffdc4b; /* 0xffffdc4b */
extern undefined1 DAT_ffffdc6c; /* 0xffffdc6c */
extern undefined1 DAT_ffffdc81; /* 0xffffdc81 */
extern undefined1 DAT_ffffdc84; /* 0xffffdc84 */
extern undefined2 DAT_ffffde80; /* 0xffffde80 */
extern undefined1 DAT_ffffde9c; /* 0xffffde9c */
extern undefined1 DAT_ffffde9d; /* 0xffffde9d */
extern undefined1 DAT_ffffde9e; /* 0xffffde9e */
extern undefined1 DAT_ffffde9f; /* 0xffffde9f */
extern undefined1 DAT_ffffdea0; /* 0xffffdea0 */
extern undefined1 DAT_ffffdea2; /* 0xffffdea2 */
extern undefined1 DAT_ffffdea5; /* 0xffffdea5 */
extern undefined1 DAT_ffffdea6; /* 0xffffdea6 */
extern undefined1 DAT_ffffdea7; /* 0xffffdea7 */
extern undefined4 DAT_ffffdeac; /* 0xffffdeac */
extern undefined4 DAT_ffffdeb0; /* 0xffffdeb0 */
extern undefined4 DAT_ffffdeb4; /* 0xffffdeb4 */
extern undefined1 DAT_ffffdeb9; /* 0xffffdeb9 */
extern undefined2 DAT_ffffdfb8; /* 0xffffdfb8 */
extern undefined4 DAT_ffffdfbc; /* 0xffffdfbc */
extern undefined2 DAT_ffffdffc; /* 0xffffdffc */
extern undefined2 DAT_ffffdffe; /* 0xffffdffe */
extern undefined2 DAT_ffffe412; /* 0xffffe412 */
extern undefined2 DAT_ffffe414; /* 0xffffe414 */
extern undefined2 DAT_ffffe416; /* 0xffffe416 */
extern undefined1 DAT_ffffe420; /* 0xffffe420 */
extern undefined1 DAT_ffffe4b0; /* 0xffffe4b0 */
extern undefined2 DAT_ffffe612; /* 0xffffe612 */
extern undefined2 DAT_ffffe614; /* 0xffffe614 */
extern undefined2 DAT_ffffe616; /* 0xffffe616 */
extern undefined1 DAT_ffffe620; /* 0xffffe620 */
extern undefined2 DAT_ffffe6b0; /* 0xffffe6b0 */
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
extern undefined4 DAT_fffff400; /* 0xfffff400 */
extern undefined2 DAT_fffff42c; /* 0xfffff42c */
extern undefined2 DAT_fffff42e; /* 0xfffff42e */
extern undefined4 DAT_fffff430; /* 0xfffff430 */
extern undefined2 DAT_fffff45e; /* 0xfffff45e */
extern undefined2 DAT_fffff460; /* 0xfffff460 */
extern undefined2 DAT_fffff480; /* 0xfffff480 */
extern undefined2 DAT_fffff506; /* 0xfffff506 */
extern undefined2 DAT_fffff522; /* 0xfffff522 */
extern undefined2 DAT_fffff580; /* 0xfffff580 */
extern undefined2 DAT_fffff582; /* 0xfffff582 */
extern undefined2 DAT_fffff584; /* 0xfffff584 */
extern undefined2 DAT_fffff5a2; /* 0xfffff5a2 */
extern undefined2 DAT_fffff5ca; /* 0xfffff5ca */
extern undefined2 DAT_fffff62c; /* 0xfffff62c */
extern undefined2 DAT_fffff62e; /* 0xfffff62e */
extern undefined2 DAT_fffff66a; /* 0xfffff66a */
extern undefined2 DAT_fffff69e; /* 0xfffff69e */
extern undefined2 DAT_fffff6a0; /* 0xfffff6a0 */
extern undefined2 DAT_fffff6e8; /* 0xfffff6e8 */
extern undefined2 DAT_fffff700; /* 0xfffff700 */
extern undefined1 DAT_fffff708; /* 0xfffff708 */
extern undefined2 DAT_fffff70a; /* 0xfffff70a */
extern undefined2 DAT_fffff710; /* 0xfffff710 */
extern undefined2 DAT_fffff712; /* 0xfffff712 */
extern undefined2 DAT_fffff714; /* 0xfffff714 */
extern undefined2 DAT_fffff716; /* 0xfffff716 */
extern undefined2 DAT_fffff718; /* 0xfffff718 */
extern undefined2 DAT_fffff71a; /* 0xfffff71a */
extern undefined2 DAT_fffff71c; /* 0xfffff71c */
extern undefined1 DAT_fffff72e; /* 0xfffff72e */
extern undefined1 DAT_fffff72f; /* 0xfffff72f */
extern undefined2 DAT_fffff756; /* 0xfffff756 */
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
extern undefined DAT_00008000;
extern undefined DAT_0001afb0;
extern undefined DAT_0001b080;
extern undefined DAT_0001b1f0;
extern undefined DAT_0001b218;
extern undefined DAT_0001b240;
extern undefined DAT_0001b268;
extern undefined DAT_0001b2a8;
extern undefined DAT_0001b2c8;
extern undefined DAT_0001b2d8;
extern undefined DAT_0001b2e8;
extern undefined DAT_0001b2f8;
extern undefined DAT_0001b308;
extern undefined DAT_0001b318;
extern undefined DAT_0001b328;
extern undefined DAT_0001b338;
extern undefined DAT_0001b358;
extern undefined DAT_0001b368;
extern undefined DAT_0001b428;
extern undefined DAT_0001b454;
extern undefined DAT_0001b45c;
extern undefined DAT_0001b488;
extern undefined DAT_0001b490;
extern undefined DAT_0001b498;
extern undefined DAT_0001b4c4;
extern undefined DAT_0001b4cc;
extern undefined DAT_0001b4f8;
extern undefined DAT_0001b500;
extern undefined DAT_0001b52c;
extern undefined DAT_0001b534;
extern undefined DAT_0001b560;
extern undefined DAT_0001b568;
extern undefined DAT_0001b570;
extern undefined DAT_0001b59c;
extern undefined DAT_0001b5a4;
extern undefined DAT_0001b5d0;
extern undefined DAT_0001b5d8;
extern undefined DAT_0001b604;
extern undefined DAT_0001b60c;
extern undefined DAT_0001b638;
extern undefined DAT_0001b640;
extern undefined DAT_0001b66c;
extern undefined DAT_0001b674;
extern undefined DAT_0001b6a0;
extern undefined DAT_0001b6a8;
extern undefined DAT_0001b6b0;
extern undefined DAT_0001b6c4;
extern undefined DAT_0001c604;
extern undefined DAT_ffff6000;
extern undefined DAT_ffff7000;
extern undefined DAT_ffff7c60;
extern undefined DAT_ffff7fb8;
extern undefined DAT_ffffd8af;
extern undefined DAT_ffffd8b0;
extern undefined DAT_ffffd8b1;
extern undefined DAT_ffffd8b2;
extern undefined DAT_ffffd8b3;
extern undefined DAT_ffffd8b4;
extern undefined DAT_ffffd8b5;
extern undefined DAT_ffffd8b6;
extern undefined DAT_ffffd8b7;
extern undefined DAT_ffffd8b8;
extern undefined DAT_ffffd8b9;
extern undefined DAT_ffffd8ba;
extern undefined DAT_ffffd8bb;
extern undefined DAT_ffffd8dc;
extern undefined DAT_ffffd8dd;
extern undefined DAT_ffffd8de;
extern undefined DAT_ffffd8df;
extern undefined DAT_ffffd8e0;
extern undefined DAT_ffffd8e1;
extern undefined DAT_ffffd8e2;
extern undefined DAT_ffffd8e3;
extern undefined DAT_ffffd8e4;
extern undefined DAT_ffffd8e5;
extern undefined DAT_ffffd8e6;
extern undefined DAT_ffffd8e7;
extern undefined DAT_ffffd8e8;
extern undefined DAT_ffffd909;
extern undefined DAT_ffffd90a;
extern undefined DAT_ffffd90b;
extern undefined DAT_ffffd90c;
extern undefined DAT_ffffd90d;
extern undefined DAT_ffffd90e;
extern undefined DAT_ffffd90f;
extern undefined DAT_ffffd910;
extern undefined DAT_ffffd911;
extern undefined DAT_ffffd912;
extern undefined DAT_ffffd913;
extern undefined DAT_ffffd914;
extern undefined DAT_ffffd915;
extern undefined DAT_ffffd936;
extern undefined DAT_ffffd937;
extern undefined DAT_ffffd938;
extern undefined DAT_ffffd939;
extern undefined DAT_ffffd93a;
extern undefined DAT_ffffd93b;
extern undefined DAT_ffffd93c;
extern undefined DAT_ffffd93d;
extern undefined DAT_ffffd93e;
extern undefined DAT_ffffd93f;
extern undefined DAT_ffffd940;
extern undefined DAT_ffffd941;
extern undefined DAT_ffffd942;
extern undefined DAT_ffffd963;
extern undefined DAT_ffffd964;
extern undefined DAT_ffffd965;
extern undefined DAT_ffffd966;
extern undefined DAT_ffffd967;
extern undefined DAT_ffffd968;
extern undefined DAT_ffffd969;
extern undefined DAT_ffffd96a;
extern undefined DAT_ffffd96b;
extern undefined DAT_ffffd96c;
extern undefined DAT_ffffd96d;
extern undefined DAT_ffffd96e;
extern undefined DAT_ffffd96f;
extern undefined DAT_ffffd990;
extern undefined DAT_ffffd991;
extern undefined DAT_ffffd992;
extern undefined DAT_ffffd993;
extern undefined DAT_ffffd994;
extern undefined DAT_ffffd995;
extern undefined DAT_ffffd996;
extern undefined DAT_ffffd997;
extern undefined DAT_ffffd998;
extern undefined DAT_ffffd999;
extern undefined DAT_ffffd99a;
extern undefined DAT_ffffd99b;
extern undefined DAT_ffffd99c;
extern undefined DAT_ffffd9bd;
extern undefined DAT_ffffd9be;
extern undefined DAT_ffffd9bf;
extern undefined DAT_ffffd9c0;
extern undefined DAT_ffffd9c1;
extern undefined DAT_ffffd9c2;
extern undefined DAT_ffffd9c3;
extern undefined DAT_ffffd9c4;
extern undefined DAT_ffffd9c5;
extern undefined DAT_ffffd9c6;
extern undefined DAT_ffffd9c7;
extern undefined DAT_ffffd9c8;
extern undefined DAT_ffffd9c9;
extern undefined DAT_ffffd9ea;
extern undefined DAT_ffffd9eb;
extern undefined DAT_ffffd9ec;
extern undefined DAT_ffffd9ed;
extern undefined DAT_ffffd9ee;
extern undefined DAT_ffffd9ef;
extern undefined DAT_ffffd9f0;
extern undefined DAT_ffffd9f1;
extern undefined DAT_ffffd9f2;
extern undefined DAT_ffffd9f3;
extern undefined DAT_ffffd9f4;
extern undefined DAT_ffffd9f5;
extern undefined DAT_ffffd9f6;
extern undefined DAT_ffffda17;
extern undefined DAT_ffffda18;
extern undefined DAT_ffffda19;
extern undefined DAT_ffffda1a;
extern undefined DAT_ffffda1b;
extern undefined DAT_ffffda1c;
extern undefined DAT_ffffda1d;
extern undefined DAT_ffffda1e;
extern undefined DAT_ffffda1f;
extern undefined DAT_ffffda20;
extern undefined DAT_ffffda21;
extern undefined DAT_ffffda22;
extern undefined DAT_ffffda23;
extern undefined DAT_ffffda44;
extern undefined DAT_ffffda45;
extern undefined DAT_ffffda46;
extern undefined DAT_ffffda47;
extern undefined DAT_ffffda48;
extern undefined DAT_ffffda49;
extern undefined DAT_ffffda4a;
extern undefined DAT_ffffda4b;
extern undefined DAT_ffffda4c;
extern undefined DAT_ffffda4d;
extern undefined DAT_ffffda4e;
extern undefined DAT_ffffda4f;
extern undefined DAT_ffffda50;
extern undefined DAT_ffffda70;
extern undefined DAT_ffffda71;
extern undefined DAT_ffffda72;
extern undefined DAT_ffffda73;
extern undefined DAT_ffffda74;
extern undefined DAT_ffffda75;
extern undefined DAT_ffffda76;
extern undefined DAT_ffffda77;
extern undefined DAT_ffffda78;
extern undefined DAT_ffffda79;
extern undefined DAT_ffffda7a;
extern undefined DAT_ffffda7b;
extern undefined DAT_ffffda7c;
extern undefined DAT_ffffda7d;
extern undefined DAT_ffffda9d;
extern undefined DAT_ffffda9e;
extern undefined DAT_ffffda9f;
extern undefined DAT_ffffdaa0;
extern undefined DAT_ffffdaa1;
extern undefined DAT_ffffdaa2;
extern undefined DAT_ffffdaa3;
extern undefined DAT_ffffdaa4;
extern undefined DAT_ffffdaa5;
extern undefined DAT_ffffdaa6;
extern undefined DAT_ffffdaa7;
extern undefined DAT_ffffdaa8;
extern undefined DAT_ffffdaa9;
extern undefined DAT_ffffdaaa;
extern undefined DAT_ffffdacb;
extern undefined DAT_ffffdacc;
extern undefined DAT_ffffdacd;
extern undefined DAT_ffffdace;
extern undefined DAT_ffffdacf;
extern undefined DAT_ffffdad0;
extern undefined DAT_ffffdad1;
extern undefined DAT_ffffdad2;
extern undefined DAT_ffffdad3;
extern undefined DAT_ffffdad4;
extern undefined DAT_ffffdad5;
extern undefined DAT_ffffdad6;
extern undefined DAT_ffffdad7;
extern undefined DAT_ffffdaf7;
extern undefined DAT_ffffdaf8;
extern undefined DAT_ffffdaf9;
extern undefined DAT_ffffdafa;
extern undefined DAT_ffffdafb;
extern undefined DAT_ffffdafc;
extern undefined DAT_ffffdafd;
extern undefined DAT_ffffdafe;
extern undefined DAT_ffffdaff;
extern undefined DAT_ffffdb00;
extern undefined DAT_ffffdb01;
extern undefined DAT_ffffdb02;
extern undefined DAT_ffffdb03;
extern undefined DAT_ffffdb04;
extern undefined DAT_ffffdb25;
extern undefined DAT_ffffdb26;
extern undefined DAT_ffffdb27;
extern undefined DAT_ffffdb28;
extern undefined DAT_ffffdb29;
extern undefined DAT_ffffdb2a;
extern undefined DAT_ffffdb2b;
extern undefined DAT_ffffdb2c;
extern undefined DAT_ffffdb2d;
extern undefined DAT_ffffdb2e;
extern undefined DAT_ffffdb2f;
extern undefined DAT_ffffdb30;
extern undefined DAT_ffffdb31;
extern undefined DAT_ffffe000;
extern undefined LAB_00008dca;
extern undefined LAB_00008df0;
extern undefined LAB_00008e20;
extern undefined LAB_00008ee4;
extern undefined LAB_00008ef8;
extern undefined LAB_00008f5c;
extern undefined LAB_0000909a;
extern undefined LAB_0000916e;
extern undefined LAB_00009182;
extern undefined LAB_000091ae;
extern undefined LAB_000091b4;
extern undefined LAB_0000925c;
extern undefined LAB_00009270;
extern undefined LAB_00009298;
extern undefined LAB_0000929e;
extern undefined LAB_000092a6;
extern undefined LAB_000093a6;
extern undefined LAB_0001ec08;
extern undefined LAB_0001ec64;
extern undefined LAB_0001ed3a;
extern undefined LAB_0002802e;
extern undefined LAB_0002803a;
extern undefined LAB_0002803e;
extern undefined LAB_00028046;
extern undefined LAB_00028074;
extern undefined LAB_0002c428;
extern undefined LAB_0002c42e;
extern undefined LAB_0002c5fc;
extern undefined LAB_0002c608;
extern undefined LAB_0002c60c;
extern undefined LAB_0002c616;
extern undefined LAB_0002c814;
extern undefined LAB_0002cc30;
extern undefined LAB_00030cf0;
extern undefined LAB_00030cf8;
extern undefined LAB_00030dc0;
extern undefined LAB_00030dca;
extern undefined LAB_0003138a;
extern undefined LAB_000313b8;
extern undefined LAB_000313e0;
extern undefined LAB_0003140c;
extern undefined LAB_000315e8;
extern undefined LAB_00031638;
extern undefined LAB_00031642;
extern undefined LAB_000317c2;
extern undefined LAB_000317ce;
extern undefined LAB_000317e0;
extern undefined LAB_000317ee;
extern undefined LAB_0003180a;
extern undefined LAB_0003180e;
extern undefined LAB_0003452e;
extern undefined LAB_00053a98;
extern undefined LAB_00053ad4;
extern undefined LAB_00053c1a;
extern undefined LAB_00053c1e;
extern undefined LAB_00053c2a;
extern undefined LAB_00053c2c;
extern undefined LAB_0005a3a0;
extern undefined LAB_0005a518;
extern undefined LAB_0005a51e;
extern undefined LAB_0005a59e;
extern undefined UNK_0007ffff;
extern undefined _DAT_ffff77bc;

/* Functions */
void app_start(void);
int delay_loop(int count);
int abs_s16(int x);
int sat_abs(int x);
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
int any_flag_in_list(byte **list);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int add_sat_s32(int a,int b);
uint add_sat_u32(uint a,uint b);
int mul_div_s32(int a,int b,int c);
uint mul_div_u32(uint a,uint b,uint c);
uint split_u16(ushort value,byte *out);
void FUN_0001dcbc(uint *param_1,int param_2,int param_3);
void app_main_inf(void);
void FUN_0001fcc4(void);
void FUN_0001fd1e(void);
void FUN_0001fd4a(void);
int FUN_000201e4(char param_1);
undefined4 FUN_0002028e(undefined4 *param_1);
void FUN_00020330(undefined4 *param_1);
int FUN_0002033e(undefined4 *param_1);
void FUN_0002036c(undefined4 *param_1);
void FUN_00020618(void);
void FUN_0002061c(void);
void FUN_00020620(char param_1);
void thunk_FUN_0002097c(void);
void FUN_00021052(short param_1,undefined2 param_2,char param_3);
void FUN_00021146(void);
void FUN_0002116e(void);
void FUN_00021478(void);
int FUN_00021584(undefined4 *param_1);
void FUN_000219b0(char param_1,int param_2);
void FUN_000219ca(char param_1,int param_2);
void FUN_00021af8(undefined1 param_1);
uint get_irq_mask(void);
int FUN_00021be4(short *param_1);
void FUN_00023760(void);
void FUN_0002376c(char *param_1,char param_2);
void FUN_000253a4(void);
void FUN_0002541e(void);
void FUN_00025428(void);
void FUN_0002542c(void);
void FUN_00025440(void);
void FUN_00025454(void);
void FUN_00025466(void);
void FUN_00025470(void);
void FUN_00025482(void);
void FUN_0002549a(void);
void FUN_000254da(void);
void FUN_000254fc(void);
void FUN_000257fa(void);
void FUN_0002580e(void);
void FUN_0002591a(void);
void FUN_00025a4e(void);
void FUN_00025e86(void);
void FUN_00025e98(void);
uint FUN_00026a2c(short param_1,char param_2,undefined1 *param_3);
void FUN_00026b66(void);
void ican_register_mailboxes(char param_1,short param_2,undefined1 param_3);
uint FUN_00026c88(short param_1,char param_2,undefined1 *param_3);
char can_mailbox_read(short param_1,int param_2,undefined1 *param_3);
void FUN_00026df8(void);
bool can_rx_check(ushort param_1,char param_2,byte *param_3);
uint FUN_00027428(ushort param_1,char param_2,byte *param_3);
void FUN_00027722(void);
int FUN_00027d18(void);
void rx_115_decode(char param_1,int param_2);
int FUN_00027e18(void);
void rx_12F_decode(char param_1,short *param_2);
int rx_141_handler(void);
void rx_141_decode(char param_1,short *param_2);
int FUN_0002813e(void);
int FUN_000282c6(void);
int FUN_00028402(void);
void rx_179_decode(char param_1,short *param_2);
int FUN_000286b2(void);
void rx_17D_decode(char param_1,int param_2);
int FUN_0002884c(void);
int FUN_000289c4(void);
void FUN_00028b50(void);
void FUN_0002902e(void);
int FUN_00029282(void);
void FUN_0002ac7e(void);
void FUN_0002b1de(void);
void FUN_0002b6ea(void);
void can_tx_builders_and_rx_179(void);
void FUN_0002d96e(void);
int FUN_0002da10(void);
void input_torque_estimate(void);
void FUN_0002eb38(void);
void FUN_0002eb4a(void);
void FUN_0002f0da(void);
void FUN_0002f13a(void);
void FUN_000306e4(void);
void torque_arbitration_inf(void);
undefined4 FUN_000359ee(void);
void FUN_00037daa(void);
uint FUN_00037ed6(void);
byte FUN_0003844c(void);
uint FUN_000384ec(void);
void FUN_000385dc(void);
undefined4 FUN_0003864c(void);
uint FUN_00038692(void);
void FUN_000386e0(void);
void FUN_00038984(void);
void FUN_000389ea(void);
void FUN_00038cde(void);
int FUN_0003935c(void);
void FUN_0003940e(void);
void FUN_000398a6(void);
void FUN_00039ba2(void);
void FUN_00039c9e(void);
void FUN_00039e78(void);
undefined4 FUN_00039fbe(void);
void FUN_0003a0e2(void);
void FUN_0003aab8(void);
int FUN_0003ab84(void);
void FUN_0003b354(void);
void FUN_0003c064(void);
uint FUN_0003c402(void);
void FUN_0003c704(void);
void FUN_0003cbe0(void);
void FUN_0003d8c0(void);
int FUN_0003d972(void);
void pressure_gain_select_inf(void);
void FUN_0003f95c(void);
undefined4 FUN_0003f9a8(void);
void FUN_0003fd32(void);
int FUN_0003ffb4(void);
undefined4 FUN_00040ada(void);
void FUN_00041b08(void);
void FUN_00042184(void);
void FUN_000428e0(void);
int FUN_00042edc(void);
int FUN_000433aa(void);
void FUN_000435f4(void);
void FUN_0004362a(void);
int FUN_000439a8(void);
void FUN_000442ae(void);
uint FUN_00044bda(void);
void FUN_00044e3a(void);
void FUN_0004565a(void);
void FUN_00045730(void);
uint FUN_00045808(void);
int FUN_000459e8(void);
void FUN_00045b94(void);
void FUN_000466b2(void);
int FUN_00046dfa(void);
void FUN_00047354(void);
void motor_torque_select(void);
void FUN_00047762(void);
void FUN_00048606(void);
void FUN_00049330(void);
void FUN_000493f2(void);
void FUN_00049588(void);
byte FUN_0004a37e(void);
void FUN_0004a8ca(void);
void FUN_0004aef6(void);
void FUN_0004c4cc(void);
void FUN_0004d5ba(void);
void FUN_0004de10(void);
void FUN_0004df80(void);
void FUN_0004ecba(void);
int FUN_0004f028(void);
void FUN_0004f11a(void);
void FUN_0004f13e(void);
void FUN_0004f174(void);
void FUN_0004f346(void);
void FUN_0004f3ca(void);
void FUN_0004f8b4(void);
void FUN_0004fab4(void);
undefined4 FUN_00050030(void);
void FUN_00050898(void);
void FUN_0005097a(void);
void FUN_000509b0(void);
int FUN_00050bc8(void);
undefined4 FUN_00051042(void);
void FUN_00051cea(void);
void range_state_9170_inf(void);
void FUN_00052f6e(void);
int FUN_0005360a(void);
int dtc_p1890_monitor(void);
void FUN_000542c6(void);
uint FUN_00054c12(void);
void FUN_00054f58(void);
void thunk_FUN_00043a54(void);
void FUN_00055bf2(void);
void FUN_00055c0e(void);
void FUN_0005736a(void);
void FUN_000579ba(void);
void FUN_00057cde(void);
void FUN_00057e86(void);
void FUN_0005847e(void);
uint FUN_00058bf6(void);
void FUN_00059256(void);
void FUN_00059bae(void);
void FUN_0005a08e(void);
void input_torque_gain_offset(void);
void FUN_0005a610(void);
void FUN_0005a6f0(void);
void FUN_0005b144(void);
void FUN_0005b856(void);
void FUN_0005b9de(void);
void FUN_0005bcdc(void);
void motor_torque_unit_convert(void);
int FUN_0005c37c(void);
void FUN_0005c630(void);
void FUN_0005c674(void);
undefined4 FUN_0005c68c(void);
uint FUN_0005d35a(short param_1);
uint FUN_0005d3b0(void);
void FUN_0005d3d6(void);
uint FUN_0005d428(short param_1);
uint FUN_0005d440(short param_1);
void FUN_0005d928(void);
byte FUN_00063040(char param_1,char param_2,char param_3,char param_4,char param_5,char param_6,char param_7,char param_8);
uint div_s32(void);
uint div_u32(void);
uint mod_u32(void);
void copy_block(void);
uint shl_u32(void);
uint shr_u32(void);
uint sar_s32(void);
int sar7(void);
int sar6(void);
undefined8 sar10(void);
undefined8 sar11(void);
ulonglong sar12(void);
undefined8 sar13(void);

/* ---- app_start at 0x8008, called by: nothing found */
void app_start(void)

{
  app_main_inf();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* ---- delay_loop at 0x8900, called by: FUN_0002036c, FUN_00020458, FUN_0002098e, FUN_00024074, FUN_00024110, FUN_0002657c, app_main_inf */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] busy-wait delay */

int delay_loop(int count)

{
  int iVar1;
  
  do {
    count = count + -1;
    iVar1 = 9;
    do {
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  } while (0 < count);
  return 0;
}

/* ---- abs_s16 at 0x8ac2, called by: FUN_00026ea4, FUN_00027196, FUN_00028b50, FUN_0002e0fa, FUN_00034aae, FUN_000354ac, FUN_00038064, FUN_00039c9e, FUN_0003b824, FUN_0003ba1a, FUN_0003cbe0, FUN_0003d8c0 and 20 more */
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

/* ---- sat_abs at 0x8adc, called by: FUN_00034aae, FUN_000359ee, FUN_00036ae4, FUN_00036f8c, FUN_00038e90, FUN_0003a5a4, FUN_0003ab84, FUN_0003b548, FUN_0003b824, FUN_0003d2d8, FUN_0003f870, FUN_00043450 and 30 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] saturated absolute value */

int sat_abs(int x)

{
  if (x < -0x7fffffff) {
    x = 0x7fffffff;
  }
  else if (x < 0) {
    x = -x;
  }
  return x;
}

/* ---- sat_u16 at 0x8af2, called by: FUN_0001d200, FUN_000213d4, FUN_00021478, FUN_000220f6, FUN_000221c2, FUN_000222cc, FUN_00025a60, FUN_00025b72, FUN_00025cda, FUN_0002daac, FUN_0002e01c, FUN_0002e2e0 and 110 more */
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

/* ---- sat_s16 at 0x8b08, called by: FUN_0001d200, FUN_00026ea4, FUN_00027196, FUN_000272fe, FUN_0002daac, FUN_0002e0fa, FUN_0002ea4c, FUN_0002eba4, FUN_0002ef6c, FUN_0002f14c, FUN_0002f33a, FUN_0002f456 and 85 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] saturate to signed 16 bit */

int sat_s16(int x)

{
  int iVar1;
  
  iVar1 = -0x8000;
  if ((x < -0x8000) || (iVar1 = 0x7fff, 0x7fff < x)) {
    x = iVar1;
  }
  return x;
}

/* ---- clamp_0_32767 at 0x8b1c, called by: FUN_00026f18, FUN_00028234, FUN_00028382, FUN_00028b50, FUN_0003075e, FUN_000370f6, FUN_00037d0a, FUN_0003940e, FUN_0003dd80, FUN_0003e1c4, FUN_0003e324, FUN_000413f6 and 28 more */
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

/* ---- sat_u8 at 0x8b30, called by: FUN_00021478, FUN_00027074, FUN_00027178, FUN_0002905a, FUN_0002e62e, FUN_0002eba4, FUN_00036cf0, FUN_000378c0, FUN_00037ed6, FUN_00038f52, FUN_00044bda, FUN_00044e3a and 27 more */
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

/* ---- sat_s8 at 0x8b46, called by: FUN_000302d8, FUN_00037ae4, FUN_00037bb8, FUN_0005587c, FUN_00057e86, FUN_0005c90c, torque_arbitration_inf */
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

/* ---- clamp_0_127 at 0x8b5c, called by: FUN_0002591a, FUN_000301dc, FUN_0003075e, FUN_0003cdca, FUN_00040192, FUN_000542c6, FUN_00058186, FUN_00058a18, FUN_0005d4e8, torque_arbitration_inf */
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

/* ---- clamp at 0x8b70, called by: FUN_00028b50, FUN_0002daac, FUN_0002e2e0, FUN_0002e3e0, FUN_0002e858, FUN_000359ee, FUN_0003e0b0, FUN_000450b2, FUN_000459e8, FUN_00049e4a, FUN_0004a3d6, FUN_0004fc60 and 7 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] clamp(x, lo, hi) */

int clamp(int x,int lo,int hi)

{
  if ((lo < x) && (lo = x, hi <= x)) {
    lo = hi;
  }
  return lo;
}

/* ---- min_s at 0x8b82, called by: FUN_00028b50, FUN_0002e3ae, FUN_0002e3e0, FUN_00042c26, FUN_00042edc, FUN_00045438, FUN_000493f2, FUN_0004b28e, FUN_0004cd5c, FUN_0004d5ba, FUN_00051c40, FUN_00054f58 and 9 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] signed minimum */

int min_s(int a,int b)

{
  if (b <= a) {
    a = b;
  }
  return a;
}

/* ---- max_s at 0x8b8c, called by: FUN_0002ea4c, FUN_0002f14c, FUN_0002f456, FUN_0002fd34, FUN_000359ee, FUN_0003e324, FUN_0003f95c, FUN_00043450, FUN_00048aa8, FUN_0004ab54, FUN_0004adae, FUN_0004b28e and 13 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] signed maximum */

int max_s(int a,int b)

{
  if (b < a) {
    b = a;
  }
  return b;
}

/* ---- interpolate at 0x8b96, called by: FUN_00057e86 */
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

/* ---- lowpass_q16 at 0x8bc0, called by: FUN_0002e914, FUN_000302d8, FUN_00043a54, FUN_00045808 */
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

/* ---- lowpass_u16 at 0x8bf8, called by: nothing found */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] old + (new - old) * k / 65536, unsigned */

uint lowpass_u16(ushort old,ushort *fraction,ushort new,ushort k)

{
  uint uVar1;
  int iVar2;
  
  if (new < old) {
    iVar2 = -((uint)(ushort)(old - new) * (uint)k);
  }
  else {
    iVar2 = (uint)(ushort)-(old - new) * (uint)k;
  }
  uVar1 = CONCAT22(old,*fraction) + iVar2;
  *fraction = (ushort)uVar1;
  return uVar1 >> 0x10;
}

/* ---- lowpass_s16 at 0x8c3e, called by: FUN_0005736a, motor_torque_unit_convert */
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

/* ---- any_flag_in_list at 0x8c9c, called by: FUN_00028b50, FUN_0002f13a, FUN_000385dc, FUN_00038676, FUN_0003cb66, FUN_0003d2d8, FUN_00044e3a, FUN_0005360a, FUN_000596be, FUN_0005b28a, dtc_p1890_monitor */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] OR over a list of flag pointers */

int any_flag_in_list(byte **list)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(char)**list;
  do {
    list = list + 1;
    if (*list == (byte *)0x0) {
      return iVar1;
    }
    iVar2 = (int)(char)((byte)iVar1 | **list);
    iVar1 = 0;
  } while (iVar2 == 0);
  return iVar2;
}

/* ---- lookup_1d at 0x8cc4, called by: FUN_00028b50, FUN_0002daac, FUN_0002e2e0, FUN_0002e3e0, FUN_0002ea4c, FUN_0002eba4, FUN_0002ef6c, FUN_0002f14c, FUN_0002f33a, FUN_0002f456, FUN_0002fd34, FUN_0002fed0 and 114 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] 1-D table lookup */

int lookup_1d(map1d *map,int x)

{
  byte *pbVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  byte bVar6;
  ushort uVar5;
  map1d *pmVar7;
  byte *pbVar8;
  short *psVar9;
  ushort *puVar10;
  char *pcVar11;
  uint uVar12;
  uint uVar13;
  char *pcVar14;
  ushort *puVar15;
  
  if (map->nx == 0) {
    return x;
  }
  bVar6 = map->type_x;
  pmVar7 = map;
  if (bVar6 == 0x66) {
    psVar2 = map->x;
    if (x <= *psVar2) goto LAB_00008e20;
    uVar12 = (uint)map->nx * 2;
    if (x < psVar2[map->nx - 1]) {
      iVar4 = map->nx - 1;
      for (psVar9 = psVar2 + iVar4; (0 < iVar4 && (x < *psVar9)); psVar9 = psVar9 + -1) {
        iVar4 = iVar4 + -1;
      }
      pmVar7 = (map1d *)(int)psVar2[iVar4];
      uVar12 = (uint)psVar2[iVar4 + 1];
    }
    else {
LAB_00008dca:
      bVar6 = map->nx;
LAB_00008df0:
      iVar4 = bVar6 - 1;
    }
  }
  else if (bVar6 == 2) {
    puVar15 = map->x;
    if (x <= (int)(uint)*puVar15) goto LAB_00008e20;
    uVar12 = (uint)map->nx * 2;
    if ((int)(uint)puVar15[map->nx - 1] <= x) goto LAB_00008dca;
    iVar4 = map->nx - 1;
    for (puVar10 = puVar15 + iVar4; (0 < iVar4 && (x < (int)(uint)*puVar10)); puVar10 = puVar10 + -1
        ) {
      iVar4 = iVar4 + -1;
    }
    pmVar7 = (map1d *)(uint)puVar15[iVar4];
    uVar12 = (uint)puVar15[iVar4 + 1];
  }
  else if (bVar6 == 0x65) {
    pcVar14 = map->x;
    if (x <= *pcVar14) goto LAB_00008e20;
    uVar12 = (uint)map->nx;
    if (pcVar14[uVar12 - 1] <= x) goto LAB_00008dca;
    iVar4 = map->nx - 1;
    for (pcVar11 = pcVar14 + iVar4; (0 < iVar4 && (x < *pcVar11)); pcVar11 = pcVar11 + -1) {
      iVar4 = iVar4 + -1;
    }
    pmVar7 = (map1d *)(int)pcVar14[iVar4];
    uVar12 = (uint)pcVar14[iVar4 + 1];
  }
  else {
    if (bVar6 != 1) {
      return x;
    }
    pbVar1 = map->x;
    if ((int)(uint)*pbVar1 < x) {
      uVar12 = (uint)map->nx;
      if ((int)(uint)pbVar1[uVar12 - 1] <= x) {
        bVar6 = map->nx;
        goto LAB_00008df0;
      }
      iVar4 = map->nx - 1;
      for (pbVar8 = pbVar1 + iVar4; (0 < iVar4 && (x < (int)(uint)*pbVar8)); pbVar8 = pbVar8 + -1) {
        iVar4 = iVar4 + -1;
      }
      pmVar7 = (map1d *)(uint)pbVar1[iVar4];
      uVar12 = (uint)pbVar1[iVar4 + 1];
    }
    else {
LAB_00008e20:
      iVar4 = -1;
      uVar12 = x;
    }
  }
  bVar6 = map->type_y;
  if (bVar6 == 0x65) {
    pcVar14 = map->y;
    if (iVar4 < 0) {
      return (int)*pcVar14;
    }
    if (iVar4 == map->nx - 1) {
      return (int)pcVar14[map->nx - 1];
    }
    uVar13 = (uint)pcVar14[iVar4];
    uVar3 = (uint)pcVar14[iVar4 + 1];
    goto LAB_00008f5c;
  }
  if (bVar6 == 0x67) {
    pcVar14 = map->y;
    if (iVar4 < 0) {
      uVar12 = (uint)*pcVar14;
      goto LAB_00008ee4;
    }
    if (iVar4 == map->nx - 1) {
      uVar12 = (uint)pcVar14[map->nx - 1];
      goto LAB_00008ee4;
    }
    uVar13 = (uint)pcVar14[iVar4];
    uVar3 = (uint)pcVar14[iVar4 + 1];
LAB_00008ef8:
    uVar13 = uVar13 << 8;
    uVar3 = uVar3 << 8;
LAB_00008f5c:
    if ((int)uVar13 < (int)uVar3) {
      uVar12 = ((x - (int)pmVar7) * -(uVar13 - uVar3)) / (uVar12 - (int)pmVar7);
    }
    else {
      uVar12 = -(((x - (int)pmVar7) * (uVar13 - uVar3)) / (uVar12 - (int)pmVar7));
    }
    return uVar12 + uVar13;
  }
  if (bVar6 == 1) {
    pbVar1 = map->y;
    if (iVar4 < 0) {
      bVar6 = *pbVar1;
    }
    else {
      if (iVar4 != map->nx - 1) {
        uVar13 = (uint)pbVar1[iVar4];
        uVar3 = (uint)pbVar1[iVar4 + 1];
        goto LAB_00008f5c;
      }
      bVar6 = pbVar1[map->nx - 1];
    }
    return (uint)bVar6;
  }
  if (bVar6 != 3) {
    if (bVar6 != 0x66) {
      if (bVar6 != 2) {
        return x;
      }
      puVar15 = map->y;
      if (iVar4 < 0) {
        uVar5 = *puVar15;
      }
      else {
        if (iVar4 != map->nx - 1) {
          uVar13 = (uint)puVar15[iVar4];
          uVar3 = (uint)puVar15[iVar4 + 1];
          goto LAB_00008f5c;
        }
        uVar5 = puVar15[map->nx - 1];
      }
      return (uint)uVar5;
    }
    psVar2 = map->y;
    if (iVar4 < 0) {
      return (int)*psVar2;
    }
    if (iVar4 == map->nx - 1) {
      return (int)psVar2[map->nx - 1];
    }
    uVar13 = (uint)psVar2[iVar4];
    uVar3 = (uint)psVar2[iVar4 + 1];
    goto LAB_00008f5c;
  }
  pbVar1 = map->y;
  if (iVar4 < 0) {
    bVar6 = *pbVar1;
  }
  else {
    if (iVar4 != map->nx - 1) {
      uVar13 = (uint)pbVar1[iVar4];
      uVar3 = (uint)pbVar1[iVar4 + 1];
      goto LAB_00008ef8;
    }
    bVar6 = pbVar1[map->nx - 1];
  }
  uVar12 = (uint)bVar6;
LAB_00008ee4:
  return uVar12 << 8;
}

/* ---- lookup_2d at 0x9062, called by: FUN_0002daac, FUN_0002e2e0, FUN_0002e3e0, FUN_0002e492, FUN_0002e858, FUN_0002eda0, FUN_0002f456, FUN_00034aae, FUN_000354ac, FUN_000359ee, FUN_00036606, FUN_00036cf0 and 31 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] 2-D table lookup: lookup_2d(&map2d, x, y) */

int lookup_2d(map2d *map,int x,int y)

{
  byte bVar1;
  ushort *puVar2;
  short *psVar3;
  byte *pbVar4;
  char *pcVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  ushort *in_r7;
  uint uVar13;
  int unaff_r11;
  int iVar14;
  int iVar15;
  void *pvVar16;
  int iStack_3c;
  uint uStack_38;
  ushort *puStack_34;
  uint uStack_30;
  uint uStack_28;
  uint uStack_24;
  byte *pbStack_20;
  
  iVar14 = (int)(char)map->nx;
  iVar7 = (int)(char)(map->ny - 1);
  bVar1 = map->type_x;
  iVar15 = (int)(char)(map->nx - 1);
  if (bVar1 == 2) {
    in_r7 = map->x;
    if ((int)(uint)in_r7[iVar15] <= x) goto LAB_000091ae;
    if (x < (int)(uint)*in_r7) goto LAB_00009182;
    do {
      iVar15 = (int)(char)((char)iVar15 + -1);
      uVar9 = (uint)in_r7[iVar15];
      if (iVar15 == 0) break;
    } while (x < (int)uVar9);
    iStack_3c = x - uVar9;
    uVar6 = (uint)in_r7[iVar15 + 1];
LAB_0000916e:
    x = uVar6 - uVar9;
LAB_000091b4:
    unaff_r11 = iStack_3c;
    uStack_38 = x;
  }
  else {
    if (bVar1 != 0x66) {
      if (bVar1 == 1) {
        in_r7 = map->x;
        if (x < (int)(uint)*(byte *)((int)in_r7 + iVar15)) {
          if ((int)(uint)*(byte *)in_r7 <= x) {
            do {
              iVar15 = (int)(char)((char)iVar15 + -1);
              uVar9 = (uint)*(byte *)((int)in_r7 + iVar15);
              if (iVar15 == 0) break;
            } while (x < (int)uVar9);
            iStack_3c = x - uVar9;
            uVar6 = (uint)*(byte *)((int)in_r7 + iVar15 + 1);
            goto LAB_0000916e;
          }
          goto LAB_00009182;
        }
      }
      else {
        if (bVar1 != 0x65) goto LAB_0000909a;
        pcVar5 = map->x;
        if (x < pcVar5[iVar15]) {
          if (x < *pcVar5) goto LAB_00009182;
          do {
            iVar15 = (int)(char)((char)iVar15 + -1);
            in_r7 = (ushort *)(int)pcVar5[iVar15];
            if (iVar15 == 0) break;
          } while (x < (int)in_r7);
          iStack_3c = x - (int)in_r7;
          x = (int)pcVar5[iVar15 + 1] - (int)in_r7;
          goto LAB_000091b4;
        }
      }
LAB_000091ae:
      iStack_3c = 0;
      x = 1;
      goto LAB_000091b4;
    }
    in_r7 = map->x;
    if ((short)in_r7[iVar15] <= x) goto LAB_000091ae;
    if ((short)*in_r7 <= x) {
      do {
        iVar15 = (int)(char)((char)iVar15 + -1);
        uVar9 = (uint)(short)in_r7[iVar15];
        if (iVar15 == 0) break;
      } while (x < (int)uVar9);
      iStack_3c = x - uVar9;
      uVar6 = (uint)(short)in_r7[iVar15 + 1];
      goto LAB_0000916e;
    }
LAB_00009182:
    unaff_r11 = 0;
    x = 1;
    iStack_3c = 0;
    uStack_38 = 1;
    iVar15 = 0;
  }
LAB_0000909a:
  bVar1 = map->type_y;
  if (bVar1 == 2) {
    puVar2 = map->y;
    if (y < (int)(uint)puVar2[iVar7]) {
      if (y < (int)(uint)*puVar2) goto LAB_00009270;
      do {
        iVar7 = (int)(char)((char)iVar7 + -1);
        uVar9 = (uint)puVar2[iVar7];
        if (iVar7 == 0) break;
      } while (y < (int)uVar9);
      uVar6 = (uint)puVar2[iVar7 + 1];
LAB_0000925c:
      puStack_34 = (ushort *)(y - uVar9);
      uStack_30 = uVar6 - uVar9;
    }
    else {
LAB_0000929e:
      puStack_34 = (ushort *)0x0;
      uStack_30 = 1;
    }
    in_r7 = puStack_34;
  }
  else if (bVar1 == 0x66) {
    psVar3 = map->y;
    if (psVar3[iVar7] <= y) goto LAB_0000929e;
    if (y < *psVar3) goto LAB_00009270;
    do {
      iVar7 = (int)(char)((char)iVar7 + -1);
      iVar10 = (int)psVar3[iVar7];
      if (iVar7 == 0) break;
    } while (y < iVar10);
    iVar12 = (int)psVar3[iVar7 + 1];
LAB_00009298:
    puStack_34 = (ushort *)(y - iVar10);
    uStack_30 = iVar12 - iVar10;
    in_r7 = puStack_34;
  }
  else {
    if (bVar1 == 1) {
      pbVar4 = map->y;
      if ((int)(uint)pbVar4[iVar7] <= y) goto LAB_0000929e;
      if ((int)(uint)*pbVar4 <= y) {
        do {
          iVar7 = (int)(char)((char)iVar7 + -1);
          uVar9 = (uint)pbVar4[iVar7];
          if (iVar7 == 0) break;
        } while (y < (int)uVar9);
        uVar6 = (uint)pbVar4[iVar7 + 1];
        goto LAB_0000925c;
      }
    }
    else {
      if (bVar1 != 0x65) goto LAB_000092a6;
      pcVar5 = map->y;
      if (pcVar5[iVar7] <= y) goto LAB_0000929e;
      if (*pcVar5 <= y) {
        do {
          iVar7 = (int)(char)((char)iVar7 + -1);
          iVar10 = (int)pcVar5[iVar7];
          if (iVar7 == 0) break;
        } while (y < iVar10);
        iVar12 = (int)pcVar5[iVar7 + 1];
        goto LAB_00009298;
      }
    }
LAB_00009270:
    puStack_34 = (ushort *)0x0;
    uStack_30 = 1;
    iVar7 = 0;
    in_r7 = (ushort *)0x0;
  }
LAB_000092a6:
  uVar6 = iVar7 * iVar14 + iVar15;
  uVar9 = uVar6;
  if (unaff_r11 != 0) {
    uVar9 = uVar6 + 1;
  }
  uVar8 = uVar9;
  uVar11 = uVar6;
  if (in_r7 != (ushort *)0x0) {
    uVar11 = uVar6 + iVar14;
    uVar8 = uVar9 + iVar14;
  }
  bVar1 = map->type_z;
  if (bVar1 == 1) {
    pvVar16 = map->z;
    in_r7 = (ushort *)(uint)*(byte *)((int)pvVar16 + uVar6);
    uStack_28 = (uint)*(byte *)((int)pvVar16 + uVar11);
    uVar9 = (uint)*(byte *)((int)pvVar16 + uVar9);
    uStack_24 = (uint)*(byte *)((int)pvVar16 + uVar8);
    goto LAB_000093a6;
  }
  if (bVar1 == 3) {
    pvVar16 = map->z;
    uVar13 = (uint)*(byte *)((int)pvVar16 + uVar6);
    uVar6 = (uint)*(byte *)((int)pvVar16 + uVar11);
    uVar9 = (uint)*(byte *)((int)pvVar16 + uVar9);
    uVar8 = (uint)*(byte *)((int)pvVar16 + uVar8);
  }
  else {
    if (bVar1 == 0x65) {
      pvVar16 = map->z;
      in_r7 = (ushort *)(int)*(char *)((int)pvVar16 + uVar6);
      uVar9 = (uint)*(char *)((int)pvVar16 + uVar9);
      uStack_28 = (uint)*(char *)((int)pvVar16 + uVar11);
      uStack_24 = (uint)*(char *)((int)pvVar16 + uVar8);
      goto LAB_000093a6;
    }
    if (bVar1 != 0x67) {
      if (bVar1 == 2) {
        pvVar16 = map->z;
        uVar9 = (uint)*(ushort *)((int)pvVar16 + uVar9 * 2);
        in_r7 = (ushort *)(uint)*(ushort *)((int)pvVar16 + uVar6 * 2);
        uStack_28 = (uint)*(ushort *)((int)pvVar16 + uVar11 * 2);
        uStack_24 = (uint)*(ushort *)((int)pvVar16 + uVar8 * 2);
      }
      else if (bVar1 == 0x66) {
        pvVar16 = map->z;
        in_r7 = (ushort *)(int)*(short *)((int)pvVar16 + uVar6 * 2);
        uVar9 = (uint)*(short *)((int)pvVar16 + uVar9 * 2);
        uStack_28 = (uint)*(short *)((int)pvVar16 + uVar11 * 2);
        uStack_24 = (uint)*(short *)((int)pvVar16 + uVar8 * 2);
      }
      goto LAB_000093a6;
    }
    pvVar16 = map->z;
    uVar13 = (uint)*(char *)((int)pvVar16 + uVar6);
    uVar9 = (uint)*(char *)((int)pvVar16 + uVar9);
    uVar6 = (uint)*(char *)((int)pvVar16 + uVar11);
    uVar8 = (uint)*(char *)((int)pvVar16 + uVar8);
  }
  uStack_28 = uVar6 << 8;
  in_r7 = (ushort *)(uVar13 << 8);
  uVar9 = uVar9 << 8;
  uStack_24 = uVar8 << 8;
LAB_000093a6:
  if ((int)in_r7 < (int)uVar9) {
    uVar9 = (unaff_r11 * -((int)in_r7 - uVar9)) / (uint)x;
  }
  else {
    uVar9 = -((unaff_r11 * ((int)in_r7 - uVar9)) / (uint)x);
  }
  pbStack_20 = (byte *)(uVar9 + (int)in_r7);
  if ((int)uStack_28 < (int)uStack_24) {
    uVar9 = (iStack_3c * (uStack_24 - uStack_28)) / uStack_38;
  }
  else {
    uVar9 = -((iStack_3c * (uStack_28 - uStack_24)) / uStack_38);
  }
  iVar7 = (int)pbStack_20 - (uStack_28 + uVar9);
  if ((int)pbStack_20 < (int)(uStack_28 + uVar9)) {
    uVar9 = (uint)((int)puStack_34 * -iVar7) / uStack_30;
  }
  else {
    uVar9 = -((uint)((int)puStack_34 * iVar7) / uStack_30);
  }
  return (int)(pbStack_20 + uVar9);
}

/* ---- add_sat_s32 at 0x9444, called by: FUN_00034922, FUN_00034aae, FUN_00036ae4, FUN_0003e992, FUN_0003ee0e, FUN_000407a8, FUN_00040f88, FUN_00047a30, FUN_00047c30, FUN_00049e4a, FUN_0004a3d6, FUN_0004caae and 9 more */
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

/* ---- add_sat_u32 at 0x9456, called by: FUN_0002e0fa, FUN_00036f8c, FUN_0003940e, FUN_0004a746, FUN_0004c50a, FUN_0004da70, FUN_0004e87c, FUN_0004ed4a, FUN_0004eea0, FUN_000542c6, FUN_0005c3de, FUN_000615ae */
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

/* ---- mul_div_s32 at 0x9464, called by: FUN_0001d200, FUN_0002591a, FUN_0002daac, FUN_0002e01c, FUN_0002ea4c, FUN_0002eba4, FUN_0002ef6c, FUN_0002f0da, FUN_0002f14c, FUN_0002f33a, FUN_0002f456, FUN_0002fd34 and 60 more */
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

/* ---- mul_div_u32 at 0x9568, called by: FUN_00025a60, FUN_00025b72, FUN_00025cda, FUN_0002e0fa, FUN_000359ee, FUN_00036f8c, FUN_000370f6, FUN_0003940e, FUN_0003dbd8, FUN_00044e3a, FUN_000493f2, FUN_0004b28e and 9 more */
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

/* ---- split_u16 at 0x9690, called by: FUN_0002b1de, FUN_000378c0, FUN_0005dcd2, FUN_000623a0, FUN_00062a20, FUN_00062af8, FUN_0006312e, can_tx_builders_and_rx_179, torque_arbitration_inf */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] stores the low byte at out, returns the high byte */

uint split_u16(ushort value,byte *out)

{
  *out = (byte)value;
  return (uint)(value >> 8);
}

/* ---- app_main_inf at 0x1e870, called by: app_start */
/* WARNING: Removing unreachable block (ram,0x0001f6ac) */
/* WARNING: Removing unreachable block (ram,0x0001f6c8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [inferred] called by the start stub at 0x8008 */

void app_main_inf(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  bool bVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte bVar6;
  short sVar7;
  char cVar8;
  char cVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  undefined1 *puVar13;
  uint *puVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  undefined1 *puVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  int iVar27;
  uint uVar28;
  undefined1 *puVar29;
  int iVar30;
  undefined1 *puVar31;
  int iVar32;
  undefined1 *puVar33;
  int iVar34;
  undefined1 *puVar35;
  int iVar36;
  
  if (DAT_ffffdea2 == '\0') {
    if (DAT_ffffde9e == '\0') {
      DAT_ffffde9e = -0x30;
    }
    else {
      FUN_00021af8(0xd2);
    }
  }
  DAT_ffffdea2 = '\0';
  DAT_ffffde9f = DAT_ffffde9e;
  if (DAT_ffffde9e == -0x2a) {
    DAT_ffffde9f = '\0';
LAB_0001ed3a:
    DAT_ffffde9c = 1;
    DAT_ffffde9e = DAT_ffffde9f;
    FUN_0001fcc4();
    if ((((cal_09c97 == 0) && (DAT_ffffdea5 == '\x02')) && (DAT_ffffdeac == 0x43435052)) &&
       (((0xa11f < DAT_ffffde80 && (DAT_ffffdeb0 < (undefined *)0xffffd600)) &&
        ((undefined *)0xffffdce2 < DAT_ffffdeb4)))) {
      if (((DAT_ffffdfb8 == 0xc0) && (DAT_ffffd600 == -0x55aa55ab)) && (DAT_ffffde9e == '\0')) {
        DAT_ffffdeb9 = '\x01';
      }
      else {
        DAT_ffffdeb9 = '\0';
      }
    }
    else {
      uVar4 = DAT_fffff756;
      if ((((uVar4 & 0x2000) == 0) || (DAT_ffffd600 != -0x55aa55ab)) || (DAT_ffffde9e != '\0')) {
        DAT_ffffdeb9 = '\0';
      }
      else {
        DAT_ffffdeb9 = '\x01';
      }
    }
    DAT_ffffdeac = 0;
    DAT_ffffdea6 = 0;
    DAT_ffff8b60 = 1;
    DAT_ffffec12 = 0xa500;
    DAT_ffffec12 = 0x5a5f;
    DAT_ffffec10 = 0x5a00;
    DAT_ffffec10 = cal_096ca;
    DAT_ffffec10 = cal_096cc;
    FUN_0001dcbc(&DAT_ffffde80,&DAT_ffffdfb8,1);
    FUN_0001dcbc(&DAT_ffff7000,&DAT_ffffd600,0);
    FUN_0001dcbc(&DAT_ffffd600,&DAT_ffffde80,(int)DAT_ffffdeb9);
    FUN_0001dcbc(&DAT_ffffdfb8,&DAT_ffffdfbc,(int)DAT_ffffdeb9);
    FUN_0001dcbc(&DAT_ffffdffc,&DAT_ffffe000,(int)DAT_ffffdeb9);
    DAT_ffff7474 = &DAT_ffff6000;
    DAT_ffff7478 = &DAT_ffff7000;
    DAT_ffff747c = &DAT_ffff7000;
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
    uVar5 = DAT_ffffed1a;
    DAT_ffffed1a = 0;
    DAT_ffffec00 = 0;
    DAT_ffffec02 = 0;
    DAT_ffffec04 = 0;
    DAT_ffffec06 = 0;
    DAT_ffffec08 = 0;
    DAT_ffffec0a = 0;
    DAT_ffffec20 = 0xf;
    DAT_ffffec22 = 0xffff;
    DAT_ffffec24 = 0xffff;
    DAT_ffffec26 = 0;
    FUN_0001fd1e();
    FUN_0001fd4a();
    DAT_fffff700 = 0;
    DAT_fffff710 = 0;
    DAT_fffff712 = 0x40;
    DAT_fffff714 = 0;
    DAT_fffff716 = 0x9c3;
    DAT_fffff718 = 0;
    DAT_fffff71a = 0;
    DAT_fffff71c = 0;
    DAT_fffff002 = 0;
    DAT_fffff000 = 0;
    DAT_fffff001 = 0xff;
    DAT_fffff006 = 0xf2;
    DAT_fffff003 = 0xff;
    bVar6 = DAT_fffff004;
    DAT_fffff004 = bVar6 & 0x84;
    DAT_fffff00a = 0;
    DAT_fffff008 = 0x28;
    DAT_fffff009 = 9;
    DAT_fffff00e = 0xf2;
    DAT_fffff00b = 0;
    bVar6 = DAT_fffff00c;
    DAT_fffff00c = bVar6 & 0x84;
    DAT_fffff012 = 0;
    DAT_fffff010 = 0;
    DAT_fffff011 = 0xff;
    DAT_fffff016 = 0xf2;
    DAT_fffff013 = 0xff;
    bVar6 = DAT_fffff014;
    DAT_fffff014 = bVar6 & 0x84;
    DAT_fffff01a = 0;
    DAT_fffff018 = 0;
    DAT_fffff019 = 0xff;
    DAT_fffff01e = 0xf2;
    DAT_fffff01b = 0xff;
    bVar6 = DAT_fffff01c;
    DAT_fffff01c = bVar6 & 0x84;
    DAT_fffff022 = 0;
    DAT_fffff020 = 0;
    DAT_fffff021 = 0xff;
    DAT_fffff026 = 0xf2;
    DAT_fffff023 = 0xff;
    bVar6 = DAT_fffff024;
    DAT_fffff024 = bVar6 & 0x84;
    DAT_ffffe412 = 0x100;
    DAT_ffffe612 = 0x100;
    iVar36 = 0;
    iVar34 = 0x10;
    do {
      iVar11 = 0;
      do {
        iVar12 = iVar11 + 1;
        (&DAT_ffffe420)[iVar11 + iVar36] = 0;
        (&DAT_ffffe4b0)[iVar11 + iVar36] = 0;
        (&DAT_ffffe620)[iVar11 + iVar36] = 0;
        *(undefined1 *)((int)&DAT_ffffe6b0 + iVar11 + iVar36) = 0;
        iVar11 = iVar12;
      } while (iVar12 < 8);
      iVar34 = iVar34 + -1;
      iVar36 = iVar36 + 8;
    } while (iVar34 != 0);
    DAT_ffffe416 = 0xfeff;
    DAT_ffffe616 = 0xfeff;
    DAT_ffffe414 = 0xffff;
    DAT_ffffe614 = 0xffff;
    DAT_fffff818 = 0x37;
    DAT_fffff819 = 0x1f;
    DAT_fffff838 = 0x13;
    DAT_fffff839 = 0x1f;
    DAT_fffff858 = 0x2f;
    DAT_fffff859 = 0x1f;
    DAT_fffff76e = 0xff;
    DAT_fffff72e = 0xff;
    DAT_fffff72f = 0xff;
    bVar6 = DAT_fffff819;
    DAT_fffff819 = bVar6 | 0x20;
    bVar6 = DAT_fffff839;
    DAT_fffff839 = bVar6 | 0x20;
    DAT_fffff7c2 = 0x201;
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
    DAT_fffff70a = 0x3c03;
    cVar8 = FUN_00021584(&DAT_0001b080);
    FUN_00020620(cVar8 == '\0');
    puVar14 = (uint *)0x0;
    iVar34 = 0;
    do {
      uVar19 = *puVar14;
      uVar20 = puVar14[1];
      uVar21 = puVar14[2];
      uVar22 = puVar14[3];
      uVar23 = puVar14[4];
      uVar24 = puVar14[5];
      uVar25 = puVar14[6];
      uVar26 = puVar14[7];
      puVar14 = puVar14 + 8;
      iVar34 = iVar34 + uVar19 + (uVar19 >> 8) + (uVar19 >> 0x10) + (uVar19 >> 0x18) + uVar20 +
               (uVar20 >> 8) + (uVar20 >> 0x10) + (uVar20 >> 0x18) + uVar21 + (uVar21 >> 8) +
               (uVar21 >> 0x10) + (uVar21 >> 0x18) + uVar22 + (uVar22 >> 8) + (uVar22 >> 0x10) +
               (uVar22 >> 0x18) + uVar23 + (uVar23 >> 8) + (uVar23 >> 0x10) + (uVar23 >> 0x18) +
               uVar24 + (uVar24 >> 8) + (uVar24 >> 0x10) + (uVar24 >> 0x18) + uVar25 + (uVar25 >> 8)
               + (uVar25 >> 0x10) + (uVar25 >> 0x18) + uVar26 + (uVar26 >> 8) + (uVar26 >> 0x10) +
               (uVar26 >> 0x18);
    } while (puVar14 < &DAT_00008000);
    iVar36 = 0;
    uVar19 = 0;
    do {
      if (((uint)puVar14 & 0x7fff) == 0) {
        *(char *)((int)&DAT_ffff747c + ((uint)puVar14 >> 0xf) + 3) = (char)iVar34;
        FUN_00020620(1);
        iVar34 = 0;
        if (&UNK_0007ffff < puVar14) {
          DAT_ffff784f = '\0';
          iVar34 = 0x10;
          pcVar10 = &DAT_ffff7480;
          do {
            cVar8 = *pcVar10;
            pcVar10 = pcVar10 + 1;
            iVar34 = iVar34 + -1;
            DAT_ffff784f = DAT_ffff784f + cVar8;
          } while (iVar34 != 0);
          DAT_ffff7778 = (short)iVar36;
          DAT_ffff777a = (short)uVar19;
          if ((DAT_ffff784f != '\0') && (cal_09c97 != 0)) {
            FUN_00021af8(0xc2);
          }
          cVar8 = FUN_00021584(&DAT_0001b080);
          FUN_00020620(cVar8 == '\0');
          FUN_0001fd1e();
          DAT_fffff400 = 0;
          FUN_00020330(&DAT_0001b454);
          FUN_0002036c(&DAT_0001b428);
          FUN_0002033e(&DAT_0001b454);
          FUN_00020330(&DAT_0001b490);
          FUN_00020330(&DAT_0001b488);
          FUN_0002036c(&DAT_0001b45c);
          FUN_0002033e(&DAT_0001b490);
          FUN_0002033e(&DAT_0001b488);
          FUN_00020330(&DAT_0001b4c4);
          FUN_0002036c(&DAT_0001b498);
          FUN_0002033e(&DAT_0001b4c4);
          FUN_00020330(&DAT_0001b6a0);
          FUN_00020330(&DAT_0001b6a8);
          FUN_0002036c(&DAT_0001b674);
          FUN_0002033e(&DAT_0001b6a0);
          FUN_0002033e(&DAT_0001b6a8);
          FUN_00020330(&DAT_0001b4f8);
          FUN_0002036c(&DAT_0001b4cc);
          FUN_0002033e(&DAT_0001b4f8);
          FUN_00020330(&DAT_0001b52c);
          FUN_0002036c(&DAT_0001b500);
          FUN_0002033e(&DAT_0001b52c);
          FUN_00020330(&DAT_0001b560);
          FUN_00020330(&DAT_0001b568);
          FUN_0002036c(&DAT_0001b534);
          FUN_0002033e(&DAT_0001b560);
          FUN_0002033e(&DAT_0001b568);
          FUN_00020330(&DAT_0001b59c);
          FUN_0002036c(&DAT_0001b570);
          FUN_0002033e(&DAT_0001b59c);
          FUN_00020330(&DAT_0001b5d0);
          FUN_0002036c(&DAT_0001b5a4);
          FUN_0002033e(&DAT_0001b5d0);
          FUN_00020330(&DAT_0001b604);
          FUN_0002036c(&DAT_0001b5d8);
          FUN_0002033e(&DAT_0001b604);
          FUN_00020330(&DAT_0001b638);
          FUN_0002036c(&DAT_0001b60c);
          FUN_0002033e(&DAT_0001b638);
          FUN_00020330(&DAT_0001b66c);
          FUN_0002036c(&DAT_0001b640);
          FUN_0002033e(&DAT_0001b66c);
          DAT_ffff7844 = 0x10;
          DAT_ffff7845 = 0x10;
          DAT_ffff7846 = 0x10;
          FUN_0001fd4a();
          FUN_00021be4(&DAT_0001b2a8 + cal_096a0 * 0x10);
          FUN_00021be4(&DAT_0001b2c8);
          FUN_00021be4(&DAT_0001b2d8);
          FUN_00021be4(&DAT_0001b2e8);
          FUN_00021be4(&DAT_0001b2f8);
          FUN_00021be4(&DAT_0001b308);
          FUN_00021be4(&DAT_0001b318);
          FUN_00021be4(&DAT_0001b328);
          FUN_00021be4(&DAT_0001b338 + cal_096a0 * 0x10);
          FUN_00021be4(&DAT_0001b358);
          FUN_00021be4(&DAT_0001b368);
          FUN_000201e4(0);
          DAT_ffff7839 = 0x10;
          cVar8 = FUN_0002028e(&DAT_0001b6b0);
          cVar9 = FUN_0002028e(&DAT_0001b6c4);
          if (cVar8 != '\0' || cVar9 != '\0') {
            DAT_ffff7458 = (short)((int)(uint)DAT_ffff7772 >> 2) * 0x100 +
                           (short)((int)(uint)DAT_ffff7770 >> 2);
            DAT_ffff745a = (short)((int)(uint)DAT_ffff7774 >> 2);
            FUN_00021af8(0xc4);
          }
          DAT_ffff7849 = cal_096a0;
          FUN_00020620(1);
          FUN_00021146();
          FUN_0002116e();
          FUN_00025428();
          DAT_ffff7196 = *(ushort *)cal_1b130 >> 6;
          DAT_ffffdfb8 = 0xc0;
          FUN_000253a4();
          thunk_FUN_0002097c();
          DAT_fffff506 = 0x6400;
          DAT_fffff580 = 0x4f99;
          DAT_fffff582 = 0x2799;
          DAT_fffff584 = 0x4f99;
          FUN_0002542c();
          FUN_00025440();
          FUN_00025454();
          FUN_0002580e();
          iVar34 = 0;
          DAT_ffffdffc = 0xc0;
          iVar36 = 0x10;
          do {
            iVar11 = iVar34 * 4;
            iVar36 = iVar36 + -1;
            (&DAT_ffffdfbc)[iVar34] =
                 (uint)(byte)(&DAT_00008412)[iVar11] * 0x100 +
                 (uint)(byte)(&DAT_00008411)[iVar11] * 0x10000 +
                 (uint)(byte)(&DAT_00008410)[iVar11] * 0x1000000 +
                 (uint)(byte)(&DAT_00008413)[iVar11];
            iVar34 = iVar34 + 1;
          } while (iVar36 != 0);
          FUN_000257fa();
          FUN_00025a4e();
          FUN_00025e86();
          FUN_0002591a();
          FUN_00025470();
          DAT_ffffdea7 = 1;
          FUN_00020620();
          if (DAT_ffffdeb9 == '\0') {
            FUN_0002b1de();
            FUN_00020618();
          }
          FUN_00020620(0);
          DAT_ffff7534 = 0xffffffff;
          DAT_ffff7876 = 0;
          DAT_ffff7877 = 0;
          FUN_000219b0(1,&DAT_0001b218);
          DAT_ffff782e = cal_09758 * 0x9c4;
          DAT_ffff7830 = cal_0975a * 0x9c4;
          DAT_ffff787f = 1;
          FUN_000219b0(1,&DAT_0001b1f0);
          DAT_ffff7822 = 0xffff;
          DAT_ffff7828 = cal_09750 * 0x9c4;
          FUN_000219b0(1,&DAT_0001b240);
          DAT_ffff781a = 0xffff;
          DAT_ffff781c = cal_0974a * 0x9c4;
          DAT_ffffd614 = (undefined1)((ushort)(DAT_ffff7778 + DAT_ffff777a) >> 8);
          DAT_ffffd615 = (undefined1)(DAT_ffff7778 + DAT_ffff777a);
          DAT_ffffd616 = (undefined1)((ushort)(DAT_ffff7778 - DAT_ffff777a) >> 8);
          DAT_ffffd617 = (undefined1)(DAT_ffff7778 - DAT_ffff777a);
          DAT_ffffd780 = 1;
          FUN_0002b6ea();
          FUN_00025482();
          FUN_0002549a();
          DAT_ffff860a = cal_1443a;
          DAT_ffff8606 = cal_14438;
          DAT_ffff860e = cal_1443c;
          FUN_000254da();
          FUN_000254fc();
          FUN_0002541e();
          FUN_00025e98();
          if (DAT_ffff8c50 == '\x01') {
            DAT_ffff7530 = &DAT_ffff8046;
            FUN_000219ca((int)cal_09748,&DAT_0001b268);
          }
          else {
            DAT_ffff7530 = &DAT_ffff8a5c;
            FUN_000219ca((int)cal_09749,&DAT_0001b268);
          }
          FUN_00025466();
          FUN_00026b66();
          FUN_0002376c(&DAT_ffff7544,1);
          FUN_00026df8();
          FUN_0002376c(&DAT_ffff764c,0);
          FUN_00021478();
          FUN_00020620(0);
          DAT_ffffde9e = '\0';
          DAT_ffffd600 = -0x55aa55ab;
          uVar4 = DAT_fffff756;
          DAT_fffff756 = uVar4 | 0x2000;
          DAT_fffff400 = 0;
          DAT_fffff430 = 0;
          bVar6 = DAT_fffff839;
          DAT_fffff839 = bVar6 & 0xdf;
          delay_loop(0xa7);
          DAT_fffff838 = 0x53;
          DAT_fffff839 = 0x8f;
          DAT_ffffed00 = 0;
          DAT_ffffed02 = 0;
          DAT_ffffed04 = 0;
          DAT_ffffed06 = 0x9710;
          DAT_ffffed08 = 0x6005;
          DAT_ffffed0a = 0x706;
          DAT_ffffed0c = 0x4200;
          DAT_ffffed0e = 0;
          DAT_ffffed10 = 0xcc00;
          DAT_ffffed12 = 0x3be0;
          DAT_ffffed14 = 0x400;
          DAT_ffffed16 = 8;
          uVar5 = DAT_fffff42c;
          uVar4 = DAT_fffff42c;
          DAT_fffff42c = uVar4 & 0x10;
          DAT_fffff45e = 0;
          uVar4 = DAT_fffff460;
          DAT_fffff460 = uVar4 & 0x101;
          uVar4 = DAT_fffff62c;
          DAT_fffff62c = uVar4 & 0x100;
          DAT_fffff62e = 0;
          uVar4 = DAT_fffff480;
          DAT_fffff480 = uVar4 & 0x4610;
          DAT_fffff522 = 0;
          DAT_fffff5a2 = 0;
          DAT_fffff66a = 0;
          DAT_fffff69e = 0;
          DAT_fffff6e8 = 0;
          uVar4 = DAT_fffff5ca;
          DAT_fffff5ca = uVar4 & 3;
          uVar5 = DAT_ffffed1a;
          DAT_ffffed1a = 0;
          DAT_fffff42e = 8;
          DAT_fffff6a0 = 0x17;
          DAT_fffff400 = 0x7f110000;
          DAT_fffff710 = 1;
          DAT_fffff002 = 0;
          DAT_fffff00a = 0x70;
          DAT_fffff012 = 0;
          DAT_fffff01a = 0;
          DAT_fffff022 = 0;
          FUN_00023760();
          DAT_ffffdea6 = 1;
          DAT_ffffde9c = 0;
          DAT_ffff7861 = 0;
          DAT_ffff7862 = 0;
          DAT_ffff7847 = 0;
          DAT_ffff7848 = 0;
          FUN_00020620(1);
          FUN_0002061c();
          get_irq_mask();
          do {
            FUN_0001dcbc(DAT_ffff7474,DAT_ffff7474 + 0x10,1);
            DAT_ffff7474 = DAT_ffff7474 + 0x10;
            if ((undefined *)((int)&DAT_ffffdffe + 1U) < DAT_ffff7474) {
              DAT_ffff7474 = &DAT_ffff6000;
            }
            iVar34 = 0;
            puVar14 = (uint *)((uint)DAT_ffff7850 << 0xf);
            do {
              uVar19 = *puVar14;
              uVar20 = puVar14[1];
              uVar21 = puVar14[2];
              uVar22 = puVar14[3];
              puVar14 = puVar14 + 4;
              iVar34 = iVar34 + uVar19 + (uVar19 >> 8) + (uVar19 >> 0x10) + (uVar19 >> 0x18) +
                       uVar20 + (uVar20 >> 8) + (uVar20 >> 0x10) + (uVar20 >> 0x18) + uVar21 +
                       (uVar21 >> 8) + (uVar21 >> 0x10) + (uVar21 >> 0x18) + uVar22 + (uVar22 >> 8)
                       + (uVar22 >> 0x10) + (uVar22 >> 0x18);
            } while (((uint)puVar14 & 0x7fff) != 0);
            pcVar10 = &DAT_ffff7480;
            (&DAT_ffff7480)[DAT_ffff7850] = (char)iVar34;
            uVar19 = DAT_ffff7850 + 1;
            DAT_ffff7850 = (byte)uVar19;
            if ((uVar19 & 0xff) < 0x10) {
              bVar3 = false;
            }
            else {
              DAT_ffff784f = '\0';
              DAT_ffff7850 = 0;
              iVar34 = 0x10;
              do {
                cVar8 = *pcVar10;
                pcVar10 = pcVar10 + 1;
                iVar34 = iVar34 + -1;
                DAT_ffff784f = DAT_ffff784f + cVar8;
              } while (iVar34 != 0);
              bVar3 = true;
            }
            if (((bVar3) && (DAT_ffff784f != '\0')) && (cal_09c97 != 0)) {
              FUN_00021af8(0xc2);
            }
          } while( true );
        }
      }
      uVar22 = *puVar14;
      uVar26 = puVar14[1];
      iVar27 = uVar22 + (uVar22 >> 0x10);
      uVar23 = puVar14[2];
      iVar12 = uVar26 + (uVar26 >> 0x10);
      iVar30 = uVar23 + (uVar23 >> 0x10);
      uVar20 = puVar14[3];
      uVar24 = puVar14[4];
      iVar32 = uVar20 + (uVar20 >> 0x10);
      iVar11 = uVar24 + (uVar24 >> 0x10);
      uVar28 = puVar14[5];
      uVar25 = puVar14[6];
      iVar15 = uVar28 + (uVar28 >> 0x10);
      iVar16 = uVar25 + (uVar25 >> 0x10);
      uVar21 = puVar14[7];
      puVar14 = puVar14 + 8;
      iVar17 = uVar21 + (uVar21 >> 0x10);
      uVar19 = uVar19 ^ uVar22 ^ uVar22 >> 0x10 ^ uVar26 ^ uVar26 >> 0x10 ^ uVar23 ^ uVar23 >> 0x10
               ^ uVar20 ^ uVar20 >> 0x10 ^ uVar24 ^ uVar24 >> 0x10 ^ uVar28 ^ uVar28 >> 0x10 ^
               uVar25 ^ uVar25 >> 0x10 ^ uVar21 ^ uVar21 >> 0x10;
      iVar34 = (uVar21 >> 8) +
               (uVar25 >> 8) +
               (uVar28 >> 8) +
               (uVar24 >> 8) +
               (uVar20 >> 8) +
               (uVar23 >> 8) +
               (uVar26 >> 8) + (uVar22 >> 8) + iVar34 + (uVar22 >> 0x18) + iVar27 + (uVar26 >> 0x18)
               + iVar12 + (uVar23 >> 0x18) + iVar30 + (uVar20 >> 0x18) + iVar32 + (uVar24 >> 0x18) +
               iVar11 + (uVar28 >> 0x18) + iVar15 + (uVar25 >> 0x18) + iVar16 + (uVar21 >> 0x18) +
               iVar17;
      iVar36 = iVar36 + iVar27 + iVar12 + iVar30 + iVar32 + iVar11 + iVar15 + iVar16 + iVar17;
    } while( true );
  }
  if (DAT_ffffdea0 != '\0') {
    DAT_ffffdea0 = DAT_ffffdea0 + -1;
    goto LAB_0001ed3a;
  }
  DAT_ffffdea7 = 0;
  DAT_ffffde9d = 0;
  FUN_00021be4(&DAT_0001b368);
  FUN_00021be4(&DAT_0001b2a8 + cal_096a0 * 0x10);
  thunk_FUN_0002097c();
  FUN_00021478();
  iVar34 = (int)DAT_ffff86bc;
  if (iVar34 < 0) {
    iVar34 = iVar34 + 0x1f;
  }
  uVar19 = sat_u8(iVar34 >> 5);
  puVar31 = &DAT_ffff74c0;
  DAT_ffff74c0 = (undefined1)uVar19;
  iVar34 = min_s((int)DAT_ffff8a62,0xf);
  DAT_ffff74c1 = (undefined1)iVar34;
  DAT_ffff74c2 = DAT_ffff8c76;
  DAT_ffff74c3 = DAT_ffff9030;
  DAT_ffff74c4 = (undefined1)((ushort)DAT_ffff8836 >> 8);
  iVar34 = (int)DAT_ffff7ffa;
  DAT_ffff74c5 = (undefined1)((ushort)DAT_ffff82ba >> 8);
  DAT_ffff74c6 = DAT_ffff8d82;
  if (iVar34 < 0) {
    iVar34 = iVar34 + 3;
  }
  DAT_ffff74c7 = (undefined1)(iVar34 >> 2);
  iVar34 = (int)DAT_ffff8002;
  if (iVar34 < 0) {
    iVar34 = iVar34 + 3;
  }
  DAT_ffff74c8 = (undefined1)(iVar34 >> 2);
  DAT_ffff74c9 = (undefined1)((int)DAT_ffff804c / 0x28);
  iVar34 = (int)DAT_ffff8004;
  if (iVar34 < 0) {
    iVar34 = iVar34 + 3;
  }
  DAT_ffff74ca = (undefined1)(iVar34 >> 2);
  DAT_ffff74cb = (undefined1)((int)DAT_ffff804e / 0x28);
  DAT_ffff74cc = (undefined1)((int)(uint)DAT_ffff849a >> 7);
  DAT_ffff74cd = (undefined1)((int)(uint)DAT_ffff848c >> 7);
  DAT_ffff74ce = (undefined1)((int)(uint)DAT_ffff8498 >> 7);
  DAT_ffff74cf = (undefined1)((int)(uint)(ushort)DAT_ffff848a >> 7);
  DAT_ffff74d0 = (undefined1)((int)(uint)DAT_ffff849c >> 7);
  DAT_ffff74d1 = (undefined1)((int)(uint)DAT_ffff848e >> 7);
  DAT_ffff74d2 = FUN_00063040((int)DAT_ffff8aac,(int)DAT_ffff8aad,(int)DAT_ffff8aab,
                              (int)DAT_ffff8aa7,(int)DAT_ffff8aae,(int)DAT_ffff8aaa,
                              (int)DAT_ffff8aa9,0);
  DAT_ffff74d3 = FUN_00063040((int)DAT_ffff8aa4,(int)DAT_ffff8a9e,(int)DAT_ffff8b16,
                              (int)DAT_ffff8b18,(int)DAT_ffff8b19,(int)DAT_ffff8b17,
                              (int)DAT_ffff8b78,(int)(char)mcm_can_fault_latch);
  iVar34 = 0;
  puVar35 = &DAT_ffff74d4;
  iVar36 = 0x14;
  puVar18 = &DAT_ffff74e8;
  puVar33 = &DAT_ffff77a8;
  puVar29 = &DAT_ffff77bc;
  puVar13 = &DAT_ffff77d0;
  do {
    uVar1 = *puVar31;
    puVar31 = puVar31 + 1;
    uVar2 = *puVar18;
    puVar18 = puVar18 + 1;
    *puVar33 = uVar1;
    uVar1 = *puVar35;
    puVar35 = puVar35 + 1;
    *puVar13 = uVar2;
    *puVar29 = uVar1;
    iVar36 = iVar36 + -1;
    (&DAT_ffff77e4)[iVar34] = (&DAT_ffff74fc)[iVar34];
    iVar34 = iVar34 + 1;
    puVar13 = puVar13 + 1;
    puVar29 = puVar29 + 1;
    puVar33 = puVar33 + 1;
  } while (iVar36 != 0);
  DAT_ffff7792 = DAT_ffff778a;
  DAT_ffff7794 = DAT_ffff778c;
  DAT_ffff7796 = DAT_ffff778e;
  DAT_ffff7798 = (short)DAT_ffffdea5 + (ushort)DAT_ffff7860 * 0x100;
  sVar7 = FUN_00063040((int)DAT_ffffd8a3,(int)DAT_ffff8c5e,0,0,0,0,0,0);
  DAT_ffff779e = sVar7 << 8;
  DAT_ffff77a0 = DAT_ffff7780;
  DAT_ffff77a2 = DAT_ffff7782;
  DAT_ffff77a4 = DAT_ffff7784;
  DAT_ffff77a6 = DAT_ffff7786;
  DAT_ffff7790 = DAT_ffffde9e;
  if (DAT_ffffde9e == -0x3f) {
    _DAT_ffff77bc = (short)((uint)DAT_ffff7420 >> 0x10);
    DAT_ffff77be = (undefined2)DAT_ffff7420;
    DAT_ffff77c0 = (undefined2)((uint)DAT_ffff7424 >> 0x10);
    DAT_ffff77c2 = (undefined2)DAT_ffff7424;
    DAT_ffff77c4 = (undefined2)((uint)DAT_ffff7428 >> 0x10);
    DAT_ffff77c6 = (undefined2)DAT_ffff7428;
    goto LAB_0001ec64;
  }
  if (DAT_ffffde9e == -0x3e) {
    puVar31 = &DAT_ffff77bc;
    iVar34 = 8;
    puVar13 = &DAT_ffff7480;
    do {
      iVar34 = iVar34 + -1;
      *puVar31 = puVar13[1];
      uVar1 = *puVar13;
      puVar13 = puVar13 + 2;
      puVar31[1] = uVar1;
      puVar31 = puVar31 + 2;
    } while (iVar34 != 0);
    goto LAB_0001ec64;
  }
  if ((DAT_ffffde9e == -0x3d) || (DAT_ffffde9e == -0x3c)) {
    _DAT_ffff77bc = DAT_ffff7458;
    iVar34 = (int)DAT_ffff745a;
LAB_0001ec08:
    DAT_ffff77be = (undefined2)iVar34;
  }
  else {
    if ((DAT_ffffde9e != -0x3b) && (DAT_ffffde9e != -0x3a)) {
      if ((DAT_ffffde9e == -0x2f) ||
         (((DAT_ffffde9e == -0x2c || (DAT_ffffde9e == -0x2d)) || (DAT_ffffde9e == -0x2b)))) {
        _DAT_ffff77bc = (short)((uint)DAT_ffff742c >> 0x10);
        iVar34 = DAT_ffff742c;
        goto LAB_0001ec08;
      }
      if (DAT_ffffde9e == -0x31) {
        _DAT_ffff77bc = CONCAT11(DAT_ffff783a,DAT_ffff783b);
        DAT_ffff77be = CONCAT11(DAT_ffff775a,DAT_ffff775c);
        DAT_ffff77c0 = CONCAT11(DAT_ffff775b,DAT_ffff775d);
        goto LAB_0001ec64;
      }
      if (DAT_ffffde9e == -0x22) {
        _DAT_ffff77bc = (short)((uint)DAT_ffff7464 >> 0x10);
        DAT_ffff77be = (undefined2)DAT_ffff7464;
        DAT_ffff77c0 = (undefined2)((uint)DAT_ffff7468 >> 0x10);
        DAT_ffff77c2 = (undefined2)DAT_ffff7468;
        goto LAB_0001ec64;
      }
      if (DAT_ffffde9e != -0x33) goto LAB_0001ec64;
    }
    _DAT_ffff77bc = DAT_ffff775e;
    DAT_ffff77be = (undefined2)((uint)DAT_ffff745c >> 0x10);
    DAT_ffff77c0 = (undefined2)DAT_ffff745c;
    DAT_ffff77c2 = (undefined2)((uint)DAT_ffff7460 >> 0x10);
    DAT_ffff77c4 = (undefined2)DAT_ffff7460;
  }
LAB_0001ec64:
  cVar8 = FUN_00021584(&DAT_0001afb0);
  if (cVar8 == '\0') {
    DAT_ffff785e = '\x02';
    while (DAT_ffff785e < '\x06') {
      cVar8 = FUN_00021584(&DAT_0001afb0);
      if (cVar8 == '\0') {
        if (DAT_ffff785e == '\x02') {
          DAT_ffff785d = (byte)(DAT_ffff7791 - 1) & 1;
          DAT_ffff7510 = (short *)&DAT_ffff7790;
          if ((int)(DAT_ffff7791 - 1) < 0) {
            DAT_ffff785d = -DAT_ffff785d;
          }
          DAT_ffff785f = 0;
          DAT_ffff785e = '\x03';
        }
        else if (DAT_ffff785e == '\x03') {
          FUN_00021052(DAT_ffff785f + 0x31,(int)*DAT_ffff7510,(int)(char)DAT_ffff785d);
          DAT_ffff785f = DAT_ffff785f + 1;
          DAT_ffff7510 = DAT_ffff7510 + 1;
          if (0x34 < DAT_ffff785f) {
            DAT_ffff785e = '\x04';
          }
        }
        else if (DAT_ffff785e == '\x04') {
          uVar19 = sat_u16(DAT_ffffd608 >> 0xb);
          FUN_00021052(0x30,uVar19 & 0xffff,0);
          DAT_ffff785e = '\x05';
        }
        else if (DAT_ffff785e == '\x05') {
          uVar19 = sat_u16(DAT_ffffd60c >> 0xb);
          FUN_00021052(0x30,uVar19 & 0xffff,1);
          DAT_ffff785e = '\x06';
        }
      }
    }
  }
  FUN_0001fcc4();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* ---- get_irq_mask at 0x21b70, called by: FUN_0001fba6, FUN_000204de, FUN_00020576, FUN_0002098e, FUN_00021548, FUN_00021596, FUN_00021628, FUN_000216d4, FUN_00021780, FUN_00021fe8, FUN_0002205c, FUN_000220f6 and 24 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] interrupt level from the status register */

uint get_irq_mask(void)

{
  uint in_sr;
  
  return in_sr >> 4 & 0xf;
}

/* ---- ican_register_mailboxes at 0x26c20, called by: FUN_0002b6ea */
/* [verified] I-CAN (IMA-CAN) mailbox setup */

void ican_register_mailboxes(char param_1,short param_2,undefined1 param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = (uint)(byte)(DAT_ffff764c + DAT_ffff764d);
  iVar2 = uVar1 * 0x10;
  if (param_1 == '\0') {
    (&DAT_ffff7654)[uVar1 * 4] = (int)param_2;
    (&DAT_ffff7660)[iVar2] = 1;
    DAT_ffff764c = DAT_ffff764c + '\x01';
  }
  else if (param_1 == '\x02') {
    DAT_ffff764d = DAT_ffff764d + '\x01';
    (&DAT_ffff7654)[uVar1 * 4] = (int)param_2 | 0x1000;
    (&DAT_ffff7660)[iVar2] = 2;
  }
  (&DAT_ffff7661)[iVar2] = param_3;
  return;
}

/* ---- can_mailbox_read at 0x26d3e, called by: FUN_00027d18, FUN_00027e18, FUN_0002813e, FUN_000282c6, FUN_00028402, FUN_000286b2, FUN_0002884c, FUN_000289c4, can_tx_builders_and_rx_179, rx_141_handler */
/* [verified] read a received CAN mailbox */

char can_mailbox_read(short param_1,int param_2,undefined1 *param_3)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined1 *puVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  char local_24;
  
  piVar6 = &DAT_ffff7654;
  cVar4 = '\x01';
  iVar8 = 0;
  local_24 = '\x01';
  iVar7 = 0;
  do {
    if (DAT_ffff764c <= iVar8) {
      return cVar4;
    }
    if ((int)param_1 == *piVar6) {
      get_irq_mask();
      if (*(char *)((int)piVar6 + 0xe) == '\x02') {
        local_24 = '\0';
        puVar3 = &DAT_ffff7658 + iVar7;
        param_2 = (int)(char)param_2;
        puVar5 = param_3;
        for (iVar2 = 0; iVar2 < param_2; iVar2 = iVar2 + 1) {
          uVar1 = *puVar3;
          puVar3 = puVar3 + 1;
          *puVar5 = uVar1;
          puVar5 = puVar5 + 1;
        }
      }
      *(undefined1 *)((int)piVar6 + 0xe) = 0;
      get_irq_mask();
      cVar4 = local_24;
      if (local_24 != '\x01') {
        return local_24;
      }
    }
    iVar8 = iVar8 + 1;
    iVar7 = iVar7 + 0x10;
    piVar6 = piVar6 + 4;
  } while( true );
}

/* ---- can_rx_check at 0x27340, called by: FUN_00027722, FUN_00027d18, FUN_00027e18, FUN_0002813e, FUN_000282c6, FUN_00028402, FUN_000286b2, FUN_0002884c, FUN_000289c4, can_tx_builders_and_rx_179, rx_141_handler */
/* [verified] Honda nibble checksum check */

bool can_rx_check(ushort param_1,char param_2,byte *param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  iVar6 = 0;
  uVar5 = (uint)(short)param_1;
  for (iVar4 = 0; iVar4 < param_2; iVar4 = iVar4 + 1) {
    bVar1 = *param_3;
    param_3 = param_3 + 1;
    iVar6 = (bVar1 & 0xf) + ((int)(uint)bVar1 >> 4) + iVar6;
  }
  if ((int)uVar5 < 0) {
    uVar2 = ~(~uVar5 + 1 & 0x7ff) + 1;
  }
  else {
    uVar2 = (uint)(short)(param_1 & 0x7ff);
  }
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 + 0xff;
  }
  if ((int)uVar5 < 0) {
    uVar3 = ~(~uVar5 + 1 & 0xff) + 1;
  }
  else {
    uVar3 = uVar5 & 0xff;
  }
  if ((int)uVar3 < 0) {
    uVar3 = uVar3 + 0xf;
  }
  if ((int)uVar5 < 0) {
    uVar5 = ~(~uVar5 + 1 & 0xf) + 1;
  }
  else {
    uVar5 = uVar5 & 0xf;
  }
  uVar5 = ((int)(char)(uVar2 >> 0x18) << 0x10 | uVar2 >> 8 & 0xffff) + iVar6 + ((int)uVar3 >> 4) +
          uVar5 + 8;
  if ((int)uVar5 < 0) {
    uVar5 = ~(~uVar5 + 1 & 0xf) + 1;
  }
  else {
    uVar5 = uVar5 & 0xf;
  }
  return uVar5 == 0;
}

/* ---- rx_115_decode at 0x27dd4, called by: FUN_00027d18 */
/* [verified] 0x115 torque request from the PCM */

void rx_115_decode(char param_1,int param_2)

{
  if (param_1 == '\0') {
    rx_115_torque_request = 0;
    return;
  }
  rx_115_torque_request = *(short *)(param_2 + 1);
  DAT_ffff8b25 = (*(byte *)(param_2 + 5) & 0x40) != 0;
  DAT_ffff8b27 = (char)(((int)*(char *)(param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_12F_decode at 0x27ed4, called by: FUN_00027e18 */
/* [verified] 0x12F demand from the PCM */

void rx_12F_decode(char param_1,short *param_2)

{
  int iVar1;
  
  if (param_1 == '\0') {
    rx_12F_b0b1 = 0;
    rx_12F_total_demand = 0;
    rx_12F_b4b5 = 0;
    rx_12F_b6_x4 = 0x3ff;
  }
  else {
    rx_12F_b0b1 = *param_2;
    rx_12F_total_demand = param_2[1];
    iVar1 = clamp_0_32767((int)param_2[2]);
    rx_12F_b6_x4 = (ushort)*(byte *)(param_2 + 3) << 2;
    DAT_ffff8b2a = *(byte *)((int)param_2 + 7) >> 4 & 3;
    rx_12F_b4b5 = (short)iVar1;
  }
  return;
}

/* ---- rx_141_handler at 0x27f98, called by: can_tx_builders_and_rx_179 */
/* [verified] 0x141 receive, timeout and fault latch */

int rx_141_handler(void)

{
  char cVar2;
  int iVar1;
  undefined4 uVar3;
  undefined1 auStack_10 [7];
  char cStack_9;
  
  if (DAT_ffff8baa != '\0' || mcm_can_fault_latch != 0) goto LAB_0002803e;
  if (DAT_ffffb666 != 0) {
    DAT_ffffb3dc = cal_09744;
    DAT_ffff8b35 = cal_09742;
  }
  cVar2 = can_mailbox_read(0x141,8,auStack_10);
  if (cVar2 == '\0') {
    cVar2 = can_rx_check(0x141,8,auStack_10);
    if ((cVar2 == '\0') || ((uint)DAT_ffff8b36 == ((int)cStack_9 & 0x30U) >> 4)) {
      if (0 < DAT_ffff8b35) {
        DAT_ffff8b35 = DAT_ffff8b35 + -1;
      }
      if (DAT_ffff8b35 == 0) goto LAB_0002803a;
      goto LAB_0002802e;
    }
    DAT_ffff8b35 = cal_09742;
    DAT_ffffb3dc = cal_09744;
    DAT_ffffb3da = cal_09bca;
    uVar3 = 1;
    DAT_ffff8b2b = 0;
LAB_00028046:
    rx_141_decode(uVar3,auStack_10);
  }
  else {
    if (DAT_ffffb3dc == 0) {
LAB_0002803a:
      mcm_can_fault_latch = 1;
LAB_0002803e:
      DAT_ffff8b2b = 1;
      uVar3 = 0;
      goto LAB_00028046;
    }
LAB_0002802e:
    if (DAT_ffffb3da == 0) goto LAB_0002803e;
  }
  if (DAT_ffffb3b4 == 0) {
LAB_00028074:
    DAT_ffff8b33 = DAT_ffff8b34;
    iVar1 = (int)DAT_ffff8b32;
    DAT_ffff8b31 = DAT_ffff8b32;
  }
  else {
    if (DAT_ffff8adc == '\0') {
      iVar1 = 0;
    }
    else {
      if (DAT_ffff8b30 == '\0') {
        if (DAT_ffff8b2d == '\0' && DAT_ffff8b2f == '\0') {
          return (int)DAT_ffff8b2f;
        }
        goto LAB_00028074;
      }
      iVar1 = 1;
    }
    DAT_ffff8b2f = (char)iVar1;
  }
  return iVar1;
}

/* ---- rx_141_decode at 0x28086, called by: rx_141_handler */
/* [verified] 0x141 motor torque max/min/actual */

void rx_141_decode(char param_1,short *param_2)

{
  if (param_1 == '\0') {
    motor_torque_max = 0;
    motor_torque_min = 0;
    motor_torque_actual = 0;
    DAT_ffff8b2c = 0;
    DAT_ffff8b2e = 0;
    DAT_ffff8b2d = 0;
    DAT_ffff8b30 = 0;
    DAT_ffff8b32 = 0;
    DAT_ffff8b34 = 0;
    return;
  }
  motor_torque_max = *param_2;
  motor_torque_min = param_2[1];
  motor_torque_actual = param_2[2];
  DAT_ffff8b2c = (*(byte *)(param_2 + 3) & 0x20) != 0;
  DAT_ffff8b2e = (*(byte *)(param_2 + 3) & 0x10) != 0;
  DAT_ffff8b2d = (*(byte *)(param_2 + 3) & 8) != 0;
  DAT_ffff8b30 = (*(byte *)(param_2 + 3) & 4) != 0;
  DAT_ffff8b32 = (*(byte *)(param_2 + 3) & 2) != 0;
  DAT_ffff8b34 = (*(byte *)(param_2 + 3) & 1) != 0;
  DAT_ffff8b36 = (char)(((int)*(char *)((int)param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_179_decode at 0x285fc, called by: can_tx_builders_and_rx_179 */
/* [verified] 0x179 battery allowances */

void rx_179_decode(char param_1,short *param_2)

{
  if (param_1 == '\0') {
    battery_charge_limit_179 = 0;
    battery_discharge_limit_179 = 0;
    DAT_ffff8b5a = 6;
    DAT_ffff8b54 = 0;
    DAT_ffff8b53 = 0;
    DAT_ffff8b52 = 1;
    DAT_ffff8b55 = 0;
    DAT_ffff8b57 = 0;
    DAT_ffff8b56 = 0;
    DAT_ffff8b51 = 0;
    return;
  }
  battery_charge_limit_179 = *param_2;
  battery_discharge_limit_179 = param_2[1];
  DAT_ffff8b5a = *(undefined1 *)((int)param_2 + 5);
  DAT_ffff8b54 = ((int)*(char *)(param_2 + 3) & 0x80U) != 0;
  DAT_ffff8b53 = (*(byte *)(param_2 + 3) & 0x40) != 0;
  DAT_ffff8b52 = (*(byte *)(param_2 + 3) & 0x10) != 0;
  DAT_ffff8b55 = (*(byte *)(param_2 + 3) & 4) != 0;
  DAT_ffff8b57 = (*(byte *)(param_2 + 3) & 2) != 0;
  DAT_ffff8b56 = (*(byte *)(param_2 + 3) & 1) != 0;
  DAT_ffff8b51 = (*(byte *)((int)param_2 + 7) & 0x40) != 0;
  DAT_ffff8b59 = (char)(((int)*(char *)((int)param_2 + 7) & 0x30U) >> 4);
  return;
}

/* ---- rx_17D_decode at 0x28770, called by: FUN_000286b2 */
/* [verified] 0x17D from the PCM */

void rx_17D_decode(char param_1,int param_2)

{
  int iVar1;
  
  if (param_1 == '\0') {
    DAT_ffff8b5b = 0;
    DAT_ffff8b62 = 0;
    DAT_ffff8b63 = 0;
    DAT_ffff8b5c = 0;
    DAT_ffff8b60 = 0;
    DAT_ffff80a4 = 0;
  }
  else {
    DAT_ffff8b5b = ((int)*(char *)(param_2 + 2) & 0x80U) != 0;
    DAT_ffff8b5e = (*(byte *)(param_2 + 2) & 0x40) != 0;
    DAT_ffff8b62 = ((int)*(char *)(param_2 + 4) & 0x80U) != 0;
    DAT_ffff8b61 = (*(byte *)(param_2 + 4) & 0x20) != 0;
    DAT_ffff8b5f = (*(byte *)(param_2 + 4) & 0x10) != 0;
    DAT_ffff8b63 = (*(byte *)(param_2 + 4) & 8) != 0;
    DAT_ffff8b5c = (*(byte *)(param_2 + 4) & 4) != 0;
    DAT_ffff8b60 = (*(byte *)(param_2 + 4) & 2) != 0;
    iVar1 = clamp_0_32767((int)*(undefined2 *)(param_2 + 5));
    DAT_ffff8b65 = (undefined1)(((int)*(char *)(param_2 + 7) & 0x30U) >> 4);
    DAT_ffff80a4 = (short)iVar1;
  }
  return;
}

/* ---- can_tx_builders_and_rx_179 at 0x2c3a8, called by: nothing found */
/* WARNING: Removing unreachable block (ram,0x0002c85c) */
/* WARNING: Removing unreachable block (ram,0x0002c886) */
/* [verified] builds 0x13D and other CVT frames, handles received 0x179 */

void can_tx_builders_and_rx_179(void)

{
  ushort uVar1;
  char cVar6;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  byte bVar7;
  ushort uVar10;
  byte *pbVar8;
  int iVar9;
  undefined4 uVar11;
  int iVar12;
  byte local_7c [8];
  byte local_74 [8];
  byte local_6c [8];
  byte local_64 [8];
  byte local_5c [4];
  undefined1 uStack_58;
  undefined1 uStack_57;
  undefined1 uStack_56;
  byte bStack_55;
  byte local_54 [8];
  undefined1 auStack_4c [7];
  char cStack_45;
  int iStack_44;
  uint uStack_40;
  byte bStack_3c;
  byte bStack_38;
  byte *pbStack_34;
  byte bStack_30;
  byte bStack_2c;
  
  FUN_0002ac7e();
  FUN_00028b50();
  FUN_0002d96e();
  FUN_0002da10();
  FUN_00029282();
  FUN_00027722();
  if ((DAT_ffffb3aa == '\0') && (cal_09be2 < DAT_ffff80dc)) {
    if (DAT_ffff8c63 == '\0') goto LAB_0002c428;
    if (DAT_ffffb666 != 0) goto LAB_0002c42e;
  }
  else {
    DAT_ffffb668 = cal_09bde;
LAB_0002c428:
    DAT_ffffb666 = cal_09bde;
LAB_0002c42e:
    DAT_ffffb400 = cal_09be0;
    DAT_ffffb402 = cal_09be0;
    DAT_ffffb66a = cal_09744 / 10;
    DAT_ffffb66c = cal_09744 / 10;
  }
  if (DAT_ffff8c67 == '\0') {
    FUN_00027d18();
    FUN_00027e18();
    FUN_0002813e();
    FUN_000282c6();
    FUN_000286b2();
    FUN_00028402();
    FUN_0002884c();
    FUN_000289c4();
    if (DAT_ffff8b78 == '\0') {
      if (DAT_ffffb66a == 0) {
        DAT_ffff8b7b = 1;
      }
    }
    else {
      DAT_ffff8b75 = 1;
      DAT_ffff8b7b = 0;
      DAT_ffffb66a = cal_09744 / 10;
    }
    rx_141_handler();
    if (DAT_ffff8baa != '\0' || mcm_can_fault_latch != 0) goto LAB_0002c60c;
    if (DAT_ffffb65c != 0) {
      DAT_ffffb3ee = cal_09744;
      DAT_ffff8b58 = cal_09742;
    }
    cVar6 = can_mailbox_read(0x179,8,auStack_4c);
    if (cVar6 == '\0') {
                    /* [verified] 0x179 receive, timeout and fault latch */
      cVar6 = can_rx_check(0x179,8,auStack_4c);
      if ((cVar6 == '\0') || ((uint)DAT_ffff8b59 == ((int)cStack_45 & 0x30U) >> 4)) {
        if (0 < DAT_ffff8b58) {
          DAT_ffff8b58 = DAT_ffff8b58 + -1;
        }
        if (DAT_ffff8b58 == 0) goto LAB_0002c608;
        goto LAB_0002c5fc;
      }
      DAT_ffff8b58 = cal_09742;
      DAT_ffffb3ee = cal_09744;
      uVar11 = 1;
      DAT_ffffb3ec = cal_09bd4;
      DAT_ffff8b50 = 0;
LAB_0002c616:
      rx_179_decode(uVar11,auStack_4c);
    }
    else {
      if (DAT_ffffb3ee == 0) {
LAB_0002c608:
        mcm_can_fault_latch = 1;
LAB_0002c60c:
        DAT_ffff8b50 = 1;
        uVar11 = 0;
        goto LAB_0002c616;
      }
LAB_0002c5fc:
      if (DAT_ffffb3ec == 0) goto LAB_0002c60c;
    }
    if (mcm_can_fault_latch == 0) {
      if (DAT_ffffb66c == 0) {
        DAT_ffff8b7c = 1;
      }
    }
    else {
      DAT_ffff8b76 = 1;
      DAT_ffff8b7c = 0;
      DAT_ffffb66c = cal_09744 / 10;
    }
    if ((cal_09c99 == 0) || (DAT_ffff8b77 != '\0')) {
      DAT_ffffb402 = cal_09be0;
    }
    else if (DAT_ffff8ae2 == '\0') {
      DAT_ffffb400 = cal_09be0;
      if (DAT_ffffb402 == 0) {
        DAT_ffff8b7a = 1;
      }
    }
    else {
      DAT_ffffb402 = cal_09be0;
      if (DAT_ffffb400 == 0) {
        DAT_ffff8b77 = '\x01';
        DAT_ffff8b74 = 1;
        DAT_ffff8b7a = 0;
      }
    }
  }
  else {
    DAT_ffffb666 = cal_09bde;
    DAT_ffffb400 = cal_09be0;
    DAT_ffffb402 = cal_09be0;
    DAT_ffffb66a = cal_09744 / 10;
    DAT_ffffb66c = cal_09744 / 10;
  }
  FUN_0002f13a();
  iStack_44 = (int)(short)DAT_ffff80d6;
  if (DAT_ffff8c53 == '\x02') {
    uVar10 = DAT_ffff8a5c;
  }
  else {
    uVar10 = DAT_ffff8046;
  }
  uVar1 = uVar10 >> 8;
  uStack_40 = (uint)uVar1;
  DAT_ffff8ba5 = (undefined1)(uVar10 >> 8);
  if (DAT_ffff8ba3 == '\0') {
    DAT_ffff80d8 = uVar1 - DAT_ffff80d6;
    DAT_ffff80d6 = uVar1;
  }
  else {
    iVar2 = min_s((int)cal_09c4c,0x1ff);
    DAT_ffff80d8 = 0;
    DAT_ffff80d6 = (ushort)iVar2;
  }
  DAT_ffff78c0 = mul_div_u32(DAT_ffff7884,1000,0x9f4);
  torque_arbitration_inf();
  if (DAT_ffffb3a9 != '\0') goto LAB_0002cc30;
  if (DAT_ffff8c67 != '\0') {
    DAT_ffff8b23 = 0;
    goto LAB_0002cc30;
  }
  iVar2 = 0;
  do {
    iVar9 = iVar2 + 1;
    local_54[iVar2] = 0;
    iVar2 = iVar9;
  } while (iVar9 < 8);
  bVar7 = (byte)((char)DAT_ffff8b1e + 1);
  if ((char)DAT_ffff8b1e + 1 < 0) {
    DAT_ffff8b1e = ~(~bVar7 + 1 & 3) + 1;
  }
  else {
    DAT_ffff8b1e = bVar7 & 3;
  }
  if ((int)(uint)DAT_ffff8a5c < (int)cal_09bc0) {
    DAT_ffff807a = 0;
  }
  else {
    DAT_ffff807a = DAT_ffff8a5c;
  }
  if (DAT_ffff8024 == 0xffff) {
LAB_0002c814:
    DAT_ffff807e = 0;
    uVar3 = 0;
  }
  else {
    if ((ushort)DAT_ffff8020 != 0) {
      iVar2 = mul_div_s32(0x563c235,(uint)(ushort)DAT_ffff8020,
                          (uint)(byte)cal_09749 * (uint)DAT_ffff8024);
      uVar3 = sat_u16(iVar2);
      DAT_ffff807e = (ushort)uVar3;
    }
    uVar3 = (uint)DAT_ffff807e;
    if ((int)uVar3 < (int)cal_09bc2) goto LAB_0002c814;
  }
  if (((uint)DAT_ffff807c + (uint)(ushort)cal_09bc4 < uVar3) && (DAT_ffff8b1f <= cal_09bbe)) {
    if (DAT_ffff8b1f < 0x7f) {
      DAT_ffff8b1f = DAT_ffff8b1f + 1;
    }
  }
  else {
    DAT_ffff8b1f = 0;
    DAT_ffff807c = DAT_ffff807e;
  }
  uVar3 = split_u16((ushort)((uint)DAT_ffff807a * 100 >> 8),local_54 + 1);
  local_54[0] = (byte)uVar3;
  uVar3 = split_u16((ushort)((uint)DAT_ffff807c * 100 >> 8),local_54 + 5);
  local_54[4] = (byte)uVar3;
  local_54[6] = (byte)((int)DAT_ffff78c0 / 10);
  if ((int)DAT_ffff78c0 / 10 < 0) {
    local_54[6] = ~(~local_54[6] + 1) + 1;
  }
  bVar7 = local_54[7] & 0xbf;
  if (DAT_ffffb397 != '\0') {
    bVar7 = bVar7 | 0x40;
  }
  bStack_3c = (DAT_ffff8b1e & 3) << 4;
  local_54[7] = bVar7 | bStack_3c;
  bStack_3c = bVar7 & 0xf0 | bStack_3c;
  bVar7 = FUN_00027428(0x158,8,local_54);
  local_54[7] = bStack_3c | bVar7 & 0xf;
  FUN_00026a2c(0x158,8,local_54);
  pbVar8 = local_5c;
  iVar2 = 8;
  do {
    iVar2 = iVar2 + -1;
    *pbVar8 = 0;
    pbVar8 = pbVar8 + 1;
  } while (iVar2 != 0);
  bVar7 = (byte)((char)DAT_ffff8b20 + 1);
  if ((char)DAT_ffff8b20 + 1 < 0) {
    DAT_ffff8b20 = ~(~bVar7 + 1 & 3) + 1;
  }
  else {
    DAT_ffff8b20 = bVar7 & 3;
  }
  uVar3 = split_u16(tx_161_b0b1,local_5c + 1);
  local_5c[0] = (byte)uVar3;
  uVar3 = split_u16(tx_161_b2b3,local_5c + 3);
  local_5c[2] = (byte)uVar3;
  uStack_58 = DAT_ffff9207;
  uStack_57 = FUN_00063040((int)DAT_ffff8ee5,(int)DAT_ffff8ed7,(int)DAT_ffff92bf,(int)DAT_ffff8d9f,
                           (int)DAT_ffff8d9a,(int)DAT_ffff8e01,(int)DAT_ffff8ecf,(int)DAT_ffff8dfa);
  uVar3 = sat_u8(((uint)(ushort)tx_161_b6_source << 4) / 1000);
  uStack_56 = (undefined1)uVar3;
  bVar7 = (DAT_ffff8b20 & 3) << 4;
  bStack_38 = bStack_55 & 0xf0 | bVar7;
  bStack_55 = bStack_55 | bVar7;
  bVar7 = FUN_00027428(0x161,8,local_5c);
  bStack_55 = bStack_38 | bVar7 & 0xf;
  FUN_00026a2c(0x161,8,local_5c);
  iVar2 = 0;
  do {
    iVar9 = iVar2 + 1;
    local_64[iVar2] = 0;
    iVar2 = iVar9;
  } while (iVar9 < 8);
  bVar7 = (byte)((char)DAT_ffff8b21 + 1);
  if ((char)DAT_ffff8b21 + 1 < 0) {
    DAT_ffff8b21 = ~(~bVar7 + 1 & 3) + 1;
  }
  else {
    DAT_ffff8b21 = bVar7 & 3;
  }
  if (DAT_ffff914c == '\0') {
    DAT_ffff8b22 = '\0';
  }
  else if (DAT_ffff8e0d == 0) {
    DAT_ffff8b22 = FUN_00063040(0,0,0,0,0,(int)DAT_ffff92f9,(int)DAT_ffff92fa,(int)DAT_ffff92fb);
  }
  else {
    DAT_ffff8b22 = '\x0f';
  }
  if (DAT_ffff8a9e == '\0') {
    if (cal_16cde == 0) {
      cVar6 = DAT_ffff8d6a;
    }
    else {
      cVar6 = DAT_ffff8aae;
    }
    local_64[0] = FUN_00063040((int)DAT_ffff8d9d,(int)DAT_ffff8aa9,(int)DAT_ffff8aaa,(int)cVar6,
                               (int)DAT_ffff8aa7,(int)DAT_ffff8aab,(int)DAT_ffff8aad,
                               (int)DAT_ffff8aac);
    local_64[1] = DAT_ffff8b22 << 4;
    local_64[2] = 0;
    if (DAT_ffff90c7 != '\0') {
      local_64[2] = 0x80;
    }
    if (DAT_ffff92fc != '\0') {
      local_64[2] = local_64[2] | 8;
    }
  }
  else {
    if (DAT_ffff8d9d == '\0') {
      local_64[0] = 0;
    }
    else {
      local_64[0] = 0x80;
    }
    local_64[1] = local_64[1] & 0xf;
    local_64[2] = local_64[2] & 0x77;
  }
  bVar7 = FUN_00063040(0,0,0,0,0,0,(int)DAT_ffffd783,0);
  local_64[1] = local_64[1] | bVar7;
  if (DAT_ffff911a != '\0') {
    local_64[2] = local_64[2] | 0x40;
  }
  if (DAT_ffff8be7 != '\0') {
    local_64[2] = local_64[2] | 0x20;
  }
  if (DAT_ffff90e7 != '\0') {
    local_64[2] = local_64[2] | 0x10;
  }
  if (DAT_ffff8c58 != '\0') {
    local_64[2] = local_64[2] | 4;
  }
  if (DAT_ffff936f != '\0') {
    local_64[2] = local_64[2] | 1;
  }
  local_64[3] = (byte)((ushort)DAT_ffff8836 >> 8);
  local_64[4] = (byte)((ushort)DAT_ffff8164 >> 8);
  if (DAT_ffff9116 != '\0') {
    local_64[5] = local_64[5] | 0x80;
  }
  if (DAT_ffff9117 != '\0') {
    local_64[5] = local_64[5] | 0x40;
  }
  local_64[6] = (DAT_ffff8b21 & 3) << 4;
  bVar7 = FUN_00027428(0x191,7,local_64);
  local_64[6] = local_64[6] & 0xf0 | bVar7 & 0xf;
  FUN_00026a2c(0x191,7,local_64);
LAB_0002cc30:
  if (DAT_ffff8c67 == '\0' && DAT_ffffb3a9 == '\0') {
    pbStack_34 = local_6c;
    iVar2 = 0;
    do {
      iVar9 = iVar2 + 1;
      pbStack_34[iVar2] = 0;
      iVar2 = iVar9;
    } while (iVar9 < 8);
    bVar7 = (byte)((char)DAT_ffff8b7f + 1);
    if ((char)DAT_ffff8b7f + 1 < 0) {
      DAT_ffff8b7f = ~(~bVar7 + 1 & 3) + 1;
    }
    else {
      DAT_ffff8b7f = bVar7 & 3;
    }
    DAT_ffff8b7e = '\0';
    if (DAT_ffff8e0d == 0) {
      DAT_ffff8b7e = DAT_ffff90c2;
    }
    DAT_ffff8b7d = DAT_ffff90b8 | DAT_ffff8e0d;
    uVar3 = split_u16(DAT_ffff813e,local_6c + 1);
    local_6c[0] = (byte)uVar3;
    uVar3 = split_u16(DAT_ffff8942,local_6c + 3);
    local_6c[2] = (byte)uVar3;
    if (DAT_ffff8bad == '\0' && DAT_ffff8bb2 == '\0') {
      iVar2 = (int)(char)DAT_ffff8b7d;
      iVar9 = (int)DAT_ffff8b7e;
      iVar4 = (int)DAT_ffff90ba;
      iVar5 = (int)DAT_ffff90be;
      iVar12 = (int)(char)range_flag_13D_b5_inf;
    }
    else {
      iVar9 = 0;
      iVar2 = 0;
      iVar5 = 0;
      iVar12 = 0;
      iVar4 = 0;
    }
    bVar7 = FUN_00063040(iVar5,iVar4,iVar12,iVar9,iVar2,(int)DAT_ffff8ccf,(int)DAT_ffff8cd1,
                         (int)DAT_ffff8cd0);
    pbVar8 = pbStack_34;
    pbStack_34[4] = bVar7;
    uVar3 = split_u16(torque_ceiling_tx,pbVar8 + 6);
    pbVar8[5] = (byte)uVar3;
    bVar7 = FUN_00063040((int)DAT_ffff8c74,(int)DAT_ffff8ec7,0,0,0,0,0,0);
    pbVar8[7] = (DAT_ffff8b7f & 3) << 4 | bVar7;
    bVar7 = FUN_00027428(0x13d,8,local_6c);
    local_6c[7] = local_6c[7] & 0xf0 | bVar7 & 0xf;
    FUN_00026c88(0x13d,8,local_6c);
    uVar3 = sat_u8((int)DAT_ffff8868 / 10);
    DAT_ffff8b81 = (undefined1)uVar3;
    iVar2 = 0;
    do {
      iVar9 = iVar2 + 1;
      local_74[iVar2] = 0;
      iVar2 = iVar9;
    } while (iVar9 < 8);
    bVar7 = (byte)((char)DAT_ffff8b80 + 1);
    if ((char)DAT_ffff8b80 + 1 < 0) {
      DAT_ffff8b80 = ~(~bVar7 + 1 & 3) + 1;
    }
    else {
      DAT_ffff8b80 = bVar7 & 3;
    }
    uVar3 = split_u16(DAT_ffff88c2,local_74);
    local_74[1] = FUN_00063040((uVar3 & 0xff) != 0,(int)DAT_ffff8d4f,(int)DAT_ffff8d62,
                               (int)DAT_ffff8d6b,(int)DAT_ffff9257,(int)DAT_ffff9256,
                               (int)DAT_ffff8e82,(int)DAT_ffff8cb4);
    local_74[2] = DAT_ffff8b81;
    local_74[3] = DAT_ffff8cd3;
    local_74[4] = 0;
    if ((DAT_ffff90c0 & (DAT_ffff8bad == '\0' && DAT_ffff8bb2 == '\0')) != 0) {
      local_74[4] = 0x40;
    }
    if (DAT_ffff8d47 != '\0') {
      local_74[4] = local_74[4] | 0x20;
    }
    if (DAT_ffff8cb5 != '\0') {
      local_74[4] = local_74[4] | 1;
    }
    local_74[4] = (cal_09ba6 & 0xfU) << 1 | local_74[4];
    local_74[5] = DAT_ffff8fcb;
    local_74[6] = DAT_ffff8cce;
    local_74[7] = (DAT_ffff8b80 & 3) << 4;
    bStack_30 = local_74[7];
    bVar7 = FUN_00027428(0x147,8,local_74);
    local_74[7] = bStack_30 | bVar7 & 0xf;
    FUN_00026c88(0x147,8,local_74);
    if (DAT_ffff8b83 < '\x1d') {
      DAT_ffff8b83 = DAT_ffff8b83 + '\x01';
    }
    else {
      DAT_ffff8b83 = '\0';
      iVar2 = 0;
      do {
        iVar9 = iVar2 + 1;
        local_7c[iVar2] = 0;
        iVar2 = iVar9;
      } while (iVar9 < 8);
      bVar7 = (byte)((char)DAT_ffff8b82 + 1);
      if ((char)DAT_ffff8b82 + 1 < 0) {
        DAT_ffff8b82 = ~(~bVar7 + 1 & 3) + 1;
      }
      else {
        DAT_ffff8b82 = bVar7 & 3;
      }
      uVar3 = sat_u8((DAT_ffff8854 + 400) / 10);
      iVar2 = min_s(uVar3 & 0xff,0xbe);
      local_7c[0] = (byte)iVar2;
      local_7c[1] = DAT_ffff9290;
      local_7c[2] = (DAT_ffff8b82 & 3) << 4;
      bStack_2c = local_7c[2];
      DAT_ffff8b84 = local_7c[0];
      bVar7 = FUN_00027428(0x41b,3,local_7c);
      local_7c[2] = bStack_2c | bVar7 & 0xf;
      FUN_00026c88(0x41b,3,local_7c);
    }
  }
  DAT_ffff8ba0 = FUN_0005d440((int)DAT_ffff8700);
  DAT_ffff8b9c = FUN_0005d35a((int)DAT_ffff80b8);
  if (DAT_ffff8b78 == '\0') {
    DAT_ffff8b9e = FUN_0005d440((int)DAT_ffff8058);
    DAT_ffff8b9f = FUN_0005d428((int)DAT_ffff8062);
    DAT_ffff8ba2 = FUN_0005d3d6();
    DAT_ffff8ba1 = FUN_0005d3b0();
    DAT_ffff8b9d = FUN_0005d35a((int)DAT_ffff80be);
  }
  else {
    DAT_ffff8b9e = 0;
    DAT_ffff8b9d = 0xff;
    DAT_ffff8b9f = 0xff;
    DAT_ffff8ba2 = 0xff;
    DAT_ffff8ba1 = 0xff;
  }
  FUN_0005d928();
  FUN_0002902e();
  return;
}

/* ---- input_torque_estimate at 0x2e700, called by: FUN_0005a08e */
/* [verified] engine map + motor torque +/- margin */

void input_torque_estimate(void)

{
  int iVar1;
  
  iVar1 = lookup_2d(&map_engine_torque_model,(uint)(ushort)engine_speed_inf,(int)engine_load_inf);
  engine_torque_model = (short)iVar1;
  if (DAT_ffff8b44 == '\0') {
    iVar1 = sat_s16((int)engine_torque_model + (int)cal_input_torque_adder + (int)motor_torque_used)
    ;
    input_torque_base = (short)iVar1;
  }
  else {
    iVar1 = (int)engine_torque_model * (uint)DAT_ffff8fe1;
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x7f;
    }
    iVar1 = sat_s16(((iVar1 >> 7) - (uint)(ushort)engine_torque_correction_inf) +
                    (int)motor_torque_used);
    input_torque_base = (short)iVar1;
  }
  iVar1 = sat_abs((int)motor_torque_margin);
  if (input_torque_base < 0) {
    iVar1 = -iVar1;
  }
  iVar1 = sat_s16(input_torque_base + iVar1);
  input_torque = (short)iVar1;
  iVar1 = (int)engine_torque_model * (uint)DAT_ffff8fe2;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x7f;
  }
  iVar1 = sat_s16(((iVar1 >> 7) - (uint)(ushort)engine_torque_correction_inf) + (int)DAT_ffff8662);
  DAT_ffff813c = (short)iVar1;
  return;
}

/* ---- torque_arbitration_inf at 0x30c54, called by: can_tx_builders_and_rx_179 */
/* [inferred] large routine that includes the 0x13D ceiling choice */

void torque_arbitration_inf(void)

{
  undefined1 uVar1;
  bool bVar2;
  short sVar3;
  byte bVar4;
  ushort uVar7;
  int iVar5;
  undefined1 uVar8;
  int iVar6;
  char cVar9;
  int iVar10;
  uint uVar11;
  undefined1 *puVar12;
  byte *pbVar13;
  short *psVar14;
  char *pcVar15;
  int local_408;
  undefined1 *local_30;
  undefined1 *puStack_2c;
  
  FUN_00050898();
  FUN_0004df80();
  FUN_00039fbe();
  FUN_0004de10();
  FUN_00058bf6();
  FUN_0004f3ca();
  FUN_00057e86();
  FUN_0004a8ca();
  FUN_000493f2();
  FUN_00049330();
  FUN_0005c37c();
  FUN_00047762();
  FUN_0005c68c();
  FUN_000466b2();
  FUN_0004d5ba();
  FUN_000306e4();
  if (cal_16c8a != 0) {
    if (cal_16cde == 0) {
      if (DAT_ffff8aa7 != '\0') goto LAB_00030cf0;
    }
    else if (DAT_ffff8aa9 != '\0') {
LAB_00030cf0:
      DAT_ffff8c78 = 0;
      goto LAB_00030cf8;
    }
    DAT_ffff8c78 = 1;
  }
LAB_00030cf8:
  if (DAT_ffff9144 != '\0') {
    FUN_0004f11a();
    if (cal_16c89 == 0) {
      if (((DAT_ffff8a62 < cal_169f0) ||
          ((DAT_ffff92d1 != '\0' || range_flag_13D_b5_inf == 0 && DAT_ffff90c2 == '\0') ||
           DAT_ffff8e0d != '\0')) ||
         ((DAT_ffff8aaf == 0 && ((int)cal_0c0d4 <= 0xff - DAT_ffffb6d8)))) {
        DAT_ffff8c8a = '\0';
        DAT_ffff8c8b = '\0';
LAB_00030dca:
        FUN_0002eb38();
      }
      else if (DAT_ffff8acf == '\0') {
        if (DAT_ffff8c8a < '\x7f') {
          DAT_ffff8c8a = DAT_ffff8c8a + '\x01';
        }
        if ('\x16' < DAT_ffff8c8a) {
          DAT_ffff8c8b = '\0';
LAB_00030dc0:
          DAT_ffff8c8a = '\x01';
          goto LAB_00030dca;
        }
      }
      else if (DAT_ffff8c86 == '\0') {
        FUN_0004f028();
        DAT_ffff8c8b = '\x01';
        DAT_ffff8c8a = '\x01';
      }
      else {
        if (DAT_ffff8c8b < '\x7f') {
          DAT_ffff8c8b = DAT_ffff8c8b + '\x01';
        }
        if (DAT_ffff8c8a < '\x7f') {
          DAT_ffff8c8a = DAT_ffff8c8a + '\x01';
        }
        if ('\x16' < DAT_ffff8c8a) {
          DAT_ffff8c8b = '\x01';
          goto LAB_00030dc0;
        }
      }
      DAT_ffff8c86 = DAT_ffff8acf;
    }
    else {
      FUN_0002eb4a();
    }
  }
  motor_torque_unit_convert();
  FUN_00039e78();
  FUN_0003844c();
  FUN_00037ed6();
  FUN_00051cea();
  FUN_0003ffb4();
  FUN_0005c630();
  FUN_0004fab4();
  FUN_00037daa();
  FUN_00048606();
  FUN_00057cde();
  FUN_00038984();
  FUN_0003940e();
  FUN_00042184();
  if (DAT_ffff8c94 == '\0') {
    uVar7 = cal_0c224;
  }
  else {
    uVar7 = cal_0c226;
  }
  DAT_ffff8c94 = uVar7 <= (ushort)engine_speed_inf;
  if ((((DAT_ffff8df9 != '\0') || (DAT_ffff8a62 < (short)(ushort)(byte)cal_0c218)) ||
      ((byte)cal_0c21a <= DAT_ffff9110)) || (!(bool)DAT_ffff8c94)) {
    DAT_ffffb420 = (ushort)(byte)cal_0c219;
  }
  else if (DAT_ffffb420 == 0) {
    DAT_ffff8c93 = 1;
  }
  iVar5 = lookup_1d(&map1d_0c238,(int)DAT_ffff8a62);
  DAT_ffff817e = (undefined2)iVar5;
  FUN_000389ea();
  if (DAT_ffff8d4a == '\0') {
    if ((DAT_ffff90c0 & DAT_ffff8aaf) == 0) {
      if (DAT_ffff8db0 == '\0') {
        if (DAT_ffff8db1 == '\0') {
          if (DAT_ffff8db2 == '\0') {
            if (DAT_ffff8db3 == '\0') {
              if (DAT_ffff8db4 == '\0') {
                if (DAT_ffff8db5 == '\0') {
                  DAT_ffff8cd3 = cal_0cb4c;
                }
                else {
                  DAT_ffff8cd3 = cal_0cb4b;
                }
              }
              else {
                DAT_ffff8cd3 = cal_0cb4a;
              }
            }
            else {
              DAT_ffff8cd3 = cal_0cb49;
            }
          }
          else {
            DAT_ffff8cd3 = cal_0cb48;
          }
        }
        else {
          DAT_ffff8cd3 = cal_0cb47;
        }
      }
      else {
        DAT_ffff8cd3 = cal_0cb46;
      }
    }
    else {
      DAT_ffff8cd3 = cal_0cb4e;
    }
  }
  else {
    DAT_ffff8cd3 = cal_0cb4d;
  }
  FUN_00055c0e();
  FUN_00055bf2();
  FUN_0003c064();
  pressure_gain_select_inf();
  iVar5 = mul_div_s32((int)DAT_ffff8246 * (uint)(byte)cal_0dfe6,(uint)(ushort)torque_gain_q14 * 0x19
                      ,0x40000000);
  iVar5 = sat_s16(iVar5);
  DAT_ffff823e = (undefined2)iVar5;
  FUN_0004362a();
  FUN_000435f4();
  FUN_0003f95c();
  FUN_0005a610();
  FUN_000398a6();
  FUN_00038cde();
  motor_torque_select();
  FUN_00047354();
  FUN_00044e3a();
  FUN_0005a08e();
  FUN_0005b9de();
  FUN_0004f8b4();
  FUN_000384ec();
  FUN_0003864c();
  FUN_000442ae();
  FUN_0003a0e2();
  FUN_0003d8c0();
  FUN_0003cbe0();
  FUN_000579ba();
  FUN_00039c9e();
  FUN_0005c674();
  FUN_0005bcdc();
  FUN_0003f9a8();
  FUN_00039ba2();
  FUN_0003ab84();
  FUN_0003aab8();
  if (DAT_ffff8f0a == '\0' && DAT_ffff8f0b == '\0') {
    if (DAT_ffffb44a == 0) {
      DAT_ffffb44a = cal_0e682;
      iVar5 = min_s((uint)DAT_ffff8d45,5);
      uVar7 = DAT_ffff8a6a;
      if (DAT_ffff8d44 == '\0') {
        DAT_ffff826e = 0;
      }
      else {
        iVar10 = sat_s16((uint)DAT_ffff8a6a - (uint)*(ushort *)(&DAT_ffff7c60 + iVar5 * 2));
        DAT_ffff826e = (undefined2)iVar10;
      }
      local_408 = iVar5 + 1;
      *(ushort *)(&DAT_ffff7c60 + iVar5 * 2) = uVar7;
      if (local_408 == cal_0e680) {
        local_408 = 0;
        DAT_ffff8d44 = '\x01';
      }
      DAT_ffff8d45 = (byte)local_408;
    }
  }
  else {
    DAT_ffffb44a = 0;
    DAT_ffff826e = 0;
    DAT_ffff8d45 = 0;
    DAT_ffff8d44 = '\0';
  }
  FUN_0003b354();
  FUN_0003935c();
  FUN_000439a8();
  FUN_000509b0();
  FUN_0004a37e();
  FUN_00045b94();
  FUN_0004c4cc();
  if (cal_186ca == 1) {
    FUN_00042edc();
    goto LAB_0003452e;
  }
  if (cal_186ca == 0) {
    FUN_00040ada();
    FUN_00041b08();
    FUN_00052f6e();
    FUN_00059bae();
    FUN_000542c6();
    FUN_000359ee();
    FUN_000428e0();
    FUN_00051042();
    FUN_0003d972();
    FUN_0004aef6();
    if (DAT_ffff90e7 == '\0' && DAT_ffff8c87 != '\0') {
      if (DAT_ffff8eb5 == '\0') {
        if (DAT_ffff8d8c == '\0') {
          uVar11 = (uint)DAT_ffff9085;
        }
        else {
          uVar11 = (uint)DAT_ffff8c6b;
        }
      }
      else if (cal_16cd5 == 0 && DAT_ffff92f6 != 0) {
        uVar11 = (int)DAT_ffff92ee + 0x10;
      }
      else {
        uVar11 = (int)DAT_ffff92ee + 0x20;
      }
      iVar5 = clamp_0_127(uVar11);
      DAT_ffff8cce = (undefined1)iVar5;
    }
    else {
      DAT_ffff8cce = 0x7f;
    }
    FUN_00044bda();
    if ((DAT_ffff8daf & DAT_ffff90e7 == '\0') == 0) {
      DAT_ffff8c7e = '\0';
LAB_0003140c:
      cVar9 = '\0';
      DAT_ffff8c82 = '\0';
    }
    else {
      if (DAT_ffff8af0 == '\0') {
        cVar9 = DAT_ffff8aef != '\0';
      }
      else {
        cVar9 = '\x03';
        if (DAT_ffff8aef == '\0') {
          cVar9 = '\x02';
        }
      }
      DAT_ffff8c7e = cVar9;
      if (DAT_ffff8eb5 == '\0') {
        DAT_ffff8c82 = '\0';
      }
      else {
        if ((DAT_ffff92f6 & cal_16cd5 == 0) == 0) goto LAB_0003140c;
        if (cVar9 == '\x01') {
LAB_0003138a:
          DAT_ffff8c7f = '\x01';
        }
        else {
          if (DAT_ffff92ee < cal_0c084) {
            iVar5 = lookup_1d(&map1d_0c0b0,(int)DAT_ffff8a62);
            DAT_ffff816a = (short)iVar5;
            if (DAT_ffff816a < DAT_ffff8a64) goto LAB_0003138a;
          }
          DAT_ffff8c7f = '\0';
        }
        if (DAT_ffff8c7e == '\x02') {
LAB_000313b8:
          DAT_ffff8c80 = '\x01';
        }
        else {
          if (DAT_ffff92ee < cal_0c085) {
            iVar5 = lookup_1d(&map1d_0c0bc,(int)DAT_ffff8a62);
            DAT_ffff816c = (short)iVar5;
            if (DAT_ffff816c < DAT_ffff8a64) goto LAB_000313b8;
          }
          DAT_ffff8c80 = '\0';
        }
        if (DAT_ffff8c7e == '\x03') {
LAB_000313e0:
          DAT_ffff8c81 = true;
        }
        else {
          if (DAT_ffff92ee < cal_0c086) {
            iVar5 = lookup_1d(&map1d_0c0c8,(int)DAT_ffff8a62);
            DAT_ffff816e = (short)iVar5;
            if (DAT_ffff816e < DAT_ffff8a64) goto LAB_000313e0;
          }
          DAT_ffff8c81 = false;
        }
        if ((bool)DAT_ffff8c81) {
          cVar9 = '\x03';
        }
        else if (DAT_ffff8c80 == '\0') {
          cVar9 = '\0';
          if (DAT_ffff8c7f != '\0') {
            cVar9 = '\x01';
          }
        }
        else {
          cVar9 = '\x02';
        }
        DAT_ffff8c82 = cVar9;
      }
    }
    DAT_ffff8c7d = cVar9;
    FUN_000385dc();
    FUN_00059256();
    bVar2 = DAT_ffff8728 <= DAT_ffff873c;
    if (bVar2) {
      uVar11 = (uint)cal_0e67e;
      DAT_ffff8268 = cal_0e67e;
    }
    else {
      uVar11 = max_s((uint)DAT_ffff873c - (uint)DAT_ffff8864,(uint)(ushort)cal_0e67c);
      DAT_ffff8268 = (short)uVar11;
    }
    DAT_ffff8d3f = !bVar2;
    iVar5 = mul_div_s32((uVar11 & 0xffff) * 0x31,0x100000,(uint)DAT_ffff8834 * 0x19);
    uVar11 = (uint)(byte)cal_0e67a;
    if (uVar11 == 0) {
      uVar11 = 1;
    }
    iVar5 = sat_s16(iVar5 / (int)uVar11);
    DAT_ffff8266 = (undefined2)iVar5;
    FUN_0005a6f0();
    FUN_0005b856();
    FUN_0005b144();
    FUN_0005360a();
    FUN_0005736a();
    FUN_0005847e();
    if (DAT_ffff9136 == '\0') {
      DAT_ffff8c77 = DAT_ffff8c76;
      if (DAT_ffff935a == '\0') {
        if (((DAT_ffff934f == '\0' && DAT_ffff935e == '\0') && DAT_ffff935b == '\0') &&
            DAT_ffff92d0 == '\0') {
          if (DAT_ffff92f1 != '\0') {
            DAT_ffff8c76 = 7;
            DAT_ffff813e = DAT_ffff8962;
            goto LAB_00031642;
          }
          if (DAT_ffff8d61 == '\0') {
            DAT_ffff8c76 = 0;
            DAT_ffff813e = rx_12F_total_demand;
            goto LAB_000315e8;
          }
          DAT_ffff8c76 = 1;
          iVar5 = sat_s16((DAT_ffff8296 * 0x31) / 0x14);
          DAT_ffff813e = (short)iVar5;
        }
        else {
          iVar5 = min_s((int)DAT_ffff89de,(int)DAT_ffff8916);
          iVar5 = min_s(iVar5,(int)DAT_ffff8a0e);
          iVar5 = min_s(iVar5,(int)DAT_ffff89fc);
          if (iVar5 < DAT_ffff89de) {
            if (iVar5 < DAT_ffff89fc) {
              if (iVar5 < DAT_ffff8a0e) {
                DAT_ffff8c76 = 3;
                DAT_ffff813e = DAT_ffff8916;
                goto LAB_00031642;
              }
              DAT_ffff8c76 = 6;
              DAT_ffff813e = DAT_ffff8a0e;
            }
            else {
              DAT_ffff8c76 = 8;
              DAT_ffff813e = DAT_ffff89fc;
            }
          }
          else {
            DAT_ffff8c76 = 5;
            DAT_ffff813e = DAT_ffff89de;
          }
        }
        DAT_ffff8c75 = 1;
      }
      else {
        iVar5 = min_s((int)DAT_ffff89f6,(int)DAT_ffff8916);
        if ((DAT_ffff934f == '\0') || ((int)DAT_ffff89f6 <= (int)DAT_ffff89de)) {
          if (DAT_ffff92d0 != '\0') goto LAB_00031638;
          DAT_ffff8c76 = 2;
          DAT_ffff813e = DAT_ffff89f6;
        }
        else if ((DAT_ffff92d0 == '\0') || (DAT_ffff89de < iVar5)) {
          DAT_ffff8c76 = 5;
          DAT_ffff813e = DAT_ffff89de;
        }
        else {
LAB_00031638:
          DAT_ffff8c76 = 4;
          iVar5 = sat_s16(iVar5);
          DAT_ffff813e = (short)iVar5;
        }
LAB_00031642:
        DAT_ffff8c75 = 0;
      }
      DAT_ffff8c74 = 1;
    }
    else {
      DAT_ffff8c76 = 0xff;
      DAT_ffff813e = 0;
LAB_000315e8:
      DAT_ffff8c74 = 0;
      DAT_ffff8c75 = 0;
    }
                    /* [verified] 0x13D B5B6 ceiling: 8750 or 5250 */
    if (reverse_state_inf == 0) {
      torque_ceiling_tx = cal_torque_ceiling_normal;
    }
    else {
      torque_ceiling_tx = cal_torque_ceiling_reverse;
    }
    if ((cal_16c85 != 0) && (cal_16c85 != 0)) {
      FUN_00038692();
      FUN_0003c402();
      FUN_000386e0();
    }
  }
  else {
    FUN_000433aa();
  }
  if (DAT_ffffb396 != '\0') {
    FUN_0004565a();
    DAT_ffff8c91 = DAT_ffff8c90;
    if (DAT_ffff9391 == '\0') {
      DAT_ffff8c90 = 0;
    }
    else if (DAT_ffff8c90 <= (byte)cal_0c204) {
      if ((DAT_ffff8b61 == '\0' && DAT_ffff8ca7 == '\0') && motor_torque_fallback_c == 0) {
        if (range_flag_13D_b5_inf == 0 || DAT_ffff8aaf == 0) {
LAB_0003180e:
          DAT_ffff8c90 = 1;
        }
        else if ((((DAT_ffff8aa4 == '\0') || ((short)(ushort)(byte)cal_0c205 < DAT_ffff8a62)) &&
                 (DAT_ffff8c90 != 0)) && (DAT_ffff8c90 != 1)) {
          if (DAT_ffff8c90 == 0x10) {
            if (DAT_ffff8ff5 == '\0') goto LAB_0003180a;
LAB_000317c2:
            DAT_ffff8c90 = 0x11;
          }
          else if (DAT_ffff8c90 == 0x11) {
            if ((DAT_ffff8ffa == '\0') && (DAT_ffff8ff7 == '\0')) goto LAB_000317c2;
LAB_000317ce:
            DAT_ffff8c90 = 0x20;
          }
          else if (DAT_ffff8c90 == 0x20) {
            if (DAT_ffff8ffd == '\0') goto LAB_000317ce;
LAB_000317e0:
            DAT_ffff8c90 = 0x21;
          }
          else if (DAT_ffff8c90 == 0x21) {
            if (DAT_ffff8ffc == '\0') goto LAB_000317e0;
            DAT_ffffb41e = cal_0c206;
LAB_000317ee:
            DAT_ffff8c90 = 0x22;
          }
          else if (DAT_ffff8c90 == 0x22) {
            if (DAT_ffffb41e != 0) goto LAB_000317ee;
            DAT_ffff8c90 = 0x30;
          }
        }
        else {
          if ((DAT_ffff8ffb == '\0' & DAT_ffff8df9 == '\0' & DAT_ffff8ff9) == 0) goto LAB_0003180e;
LAB_0003180a:
          DAT_ffff8c90 = 0x10;
        }
      }
      else {
        DAT_ffff8c90 = 0xff;
      }
    }
    FUN_00045808();
    FUN_000459e8();
    FUN_00045730();
  }
  thunk_FUN_00043a54();
  FUN_0005097a();
  FUN_00054c12();
  FUN_00046dfa();
  FUN_0003fd32();
  FUN_00054f58();
  FUN_00049588();
  if (DAT_ffff8f32 == '\0') {
    DAT_ffff8cd4 = 0;
  }
  else if (DAT_ffff8f33 == '\0') {
    DAT_ffff8cd4 = 1;
  }
  else if (DAT_ffff8f34 == '\0') {
    DAT_ffff8cd4 = 2;
  }
  else if (DAT_ffff8f35 == '\0') {
    DAT_ffff8cd4 = 3;
  }
  else if (DAT_ffff8f36 == '\0') {
    DAT_ffff8cd4 = 4;
  }
  else if (DAT_ffff8f37 == '\0') {
    DAT_ffff8cd4 = 5;
  }
  else if (DAT_ffff8f38 == '\0') {
    DAT_ffff8cd4 = 6;
  }
  else if (DAT_ffff8f39 == '\0') {
    DAT_ffff8cd4 = 7;
  }
  else if (DAT_ffff8f3a == '\0') {
    DAT_ffff8cd4 = 8;
  }
  else if (DAT_ffff8f3b == '\0') {
    DAT_ffff8cd4 = 9;
  }
  else if (DAT_ffff8f3c == '\0') {
    DAT_ffff8cd4 = 10;
  }
  else if (DAT_ffff8f3d == '\0') {
    DAT_ffff8cd4 = 0xb;
  }
  else if (DAT_ffff8f3e == '\0') {
    DAT_ffff8cd4 = 0xc;
  }
  else if (DAT_ffff8f3f == '\0') {
    DAT_ffff8cd4 = 0xd;
  }
  else {
    DAT_ffff8cd4 = 0xf;
    if (DAT_ffff8f40 == '\0') {
      DAT_ffff8cd4 = 0xe;
    }
  }
  iVar5 = (int)DAT_ffff8426;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0x7f;
  }
  iVar5 = sat_s8(iVar5 >> 7);
  DAT_ffff8ccc = (undefined1)iVar5;
  iVar5 = sat_s8((int)DAT_ffff8a64 / 0x60);
  DAT_ffff8ccd = (char)iVar5;
  FUN_0004f13e();
  FUN_00050bc8();
  FUN_0004ecba();
  if (DAT_ffffdb56 != 0) {
    bVar2 = false;
    if (DAT_ffffdb50 == '\0') {
      DAT_ffff8d36 = 0;
    }
    else if (DAT_ffffdb51 == '\0') {
      DAT_ffff8d36 = 1;
    }
    else if (DAT_ffffdb52 == '\0') {
      DAT_ffff8d36 = 2;
    }
    else {
      bVar2 = true;
    }
    if (!bVar2) {
      DAT_ffff8d37 = DAT_ffff8d37 + 1;
      if ((DAT_ffff8d37 & 0x7f) == 0) {
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd915)[iVar5] = (&DAT_ffffd914)[iVar5];
        (&DAT_ffffdb31)[iVar5] = (&DAT_ffffdb30)[iVar5];
        (&DAT_ffffd8bb)[iVar5] = (&DAT_ffffd8ba)[iVar5];
        (&DAT_ffffdad7)[iVar5] = (&DAT_ffffdad6)[iVar5];
        (&DAT_ffffd9c9)[iVar5] = (&DAT_ffffd9c8)[iVar5];
        (&DAT_ffffd99c)[iVar5] = (&DAT_ffffd99b)[iVar5];
        (&DAT_ffffd96f)[iVar5] = (&DAT_ffffd96e)[iVar5];
        (&DAT_ffffda23)[iVar5] = (&DAT_ffffda22)[iVar5];
        (&DAT_ffffd9f6)[iVar5] = (&DAT_ffffd9f5)[iVar5];
        (&DAT_ffffdaaa)[iVar5] = (&DAT_ffffdaa9)[iVar5];
        (&DAT_ffffda50)[iVar5] = (&DAT_ffffda4f)[iVar5];
        (&DAT_ffffd942)[iVar5] = (&DAT_ffffd941)[iVar5];
        (&DAT_ffffdb04)[iVar5] = (&DAT_ffffdb03)[iVar5];
        (&DAT_ffffda7d)[iVar5] = (&DAT_ffffda7c)[iVar5];
        (&DAT_ffffd8e8)[iVar5] = (&DAT_ffffd8e7)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd914)[iVar5] = (&DAT_ffffd913)[iVar5];
        (&DAT_ffffdb30)[iVar5] = (&DAT_ffffdb2f)[iVar5];
        (&DAT_ffffd8ba)[iVar5] = (&DAT_ffffd8b9)[iVar5];
        (&DAT_ffffdad6)[iVar5] = (&DAT_ffffdad5)[iVar5];
        (&DAT_ffffd9c8)[iVar5] = (&DAT_ffffd9c7)[iVar5];
        (&DAT_ffffd99b)[iVar5] = (&DAT_ffffd99a)[iVar5];
        (&DAT_ffffd96e)[iVar5] = (&DAT_ffffd96d)[iVar5];
        (&DAT_ffffda22)[iVar5] = (&DAT_ffffda21)[iVar5];
        (&DAT_ffffd9f5)[iVar5] = (&DAT_ffffd9f4)[iVar5];
        (&DAT_ffffdaa9)[iVar5] = (&DAT_ffffdaa8)[iVar5];
        (&DAT_ffffda4f)[iVar5] = (&DAT_ffffda4e)[iVar5];
        (&DAT_ffffd941)[iVar5] = (&DAT_ffffd940)[iVar5];
        (&DAT_ffffdb03)[iVar5] = (&DAT_ffffdb02)[iVar5];
        (&DAT_ffffda7c)[iVar5] = (&DAT_ffffda7b)[iVar5];
        (&DAT_ffffd8e7)[iVar5] = (&DAT_ffffd8e6)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd913)[iVar5] = (&DAT_ffffd912)[iVar5];
        (&DAT_ffffdb2f)[iVar5] = (&DAT_ffffdb2e)[iVar5];
        (&DAT_ffffd8b9)[iVar5] = (&DAT_ffffd8b8)[iVar5];
        (&DAT_ffffdad5)[iVar5] = (&DAT_ffffdad4)[iVar5];
        (&DAT_ffffd9c7)[iVar5] = (&DAT_ffffd9c6)[iVar5];
        (&DAT_ffffd99a)[iVar5] = (&DAT_ffffd999)[iVar5];
        (&DAT_ffffd96d)[iVar5] = (&DAT_ffffd96c)[iVar5];
        (&DAT_ffffda21)[iVar5] = (&DAT_ffffda20)[iVar5];
        (&DAT_ffffd9f4)[iVar5] = (&DAT_ffffd9f3)[iVar5];
        (&DAT_ffffdaa8)[iVar5] = (&DAT_ffffdaa7)[iVar5];
        (&DAT_ffffda4e)[iVar5] = (&DAT_ffffda4d)[iVar5];
        (&DAT_ffffd940)[iVar5] = (&DAT_ffffd93f)[iVar5];
        (&DAT_ffffdb02)[iVar5] = (&DAT_ffffdb01)[iVar5];
        (&DAT_ffffda7b)[iVar5] = (&DAT_ffffda7a)[iVar5];
        (&DAT_ffffd8e6)[iVar5] = (&DAT_ffffd8e5)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd912)[iVar5] = (&DAT_ffffd911)[iVar5];
        (&DAT_ffffdb2e)[iVar5] = (&DAT_ffffdb2d)[iVar5];
        (&DAT_ffffd8b8)[iVar5] = (&DAT_ffffd8b7)[iVar5];
        (&DAT_ffffdad4)[iVar5] = (&DAT_ffffdad3)[iVar5];
        (&DAT_ffffd9c6)[iVar5] = (&DAT_ffffd9c5)[iVar5];
        (&DAT_ffffd999)[iVar5] = (&DAT_ffffd998)[iVar5];
        (&DAT_ffffd96c)[iVar5] = (&DAT_ffffd96b)[iVar5];
        (&DAT_ffffda20)[iVar5] = (&DAT_ffffda1f)[iVar5];
        (&DAT_ffffd9f3)[iVar5] = (&DAT_ffffd9f2)[iVar5];
        (&DAT_ffffdaa7)[iVar5] = (&DAT_ffffdaa6)[iVar5];
        (&DAT_ffffda4d)[iVar5] = (&DAT_ffffda4c)[iVar5];
        (&DAT_ffffd93f)[iVar5] = (&DAT_ffffd93e)[iVar5];
        (&DAT_ffffdb01)[iVar5] = (&DAT_ffffdb00)[iVar5];
        (&DAT_ffffda7a)[iVar5] = (&DAT_ffffda79)[iVar5];
        (&DAT_ffffd8e5)[iVar5] = (&DAT_ffffd8e4)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd911)[iVar5] = (&DAT_ffffd910)[iVar5];
        (&DAT_ffffdb2d)[iVar5] = (&DAT_ffffdb2c)[iVar5];
        (&DAT_ffffd8b7)[iVar5] = (&DAT_ffffd8b6)[iVar5];
        (&DAT_ffffdad3)[iVar5] = (&DAT_ffffdad2)[iVar5];
        (&DAT_ffffd9c5)[iVar5] = (&DAT_ffffd9c4)[iVar5];
        (&DAT_ffffd998)[iVar5] = (&DAT_ffffd997)[iVar5];
        (&DAT_ffffd96b)[iVar5] = (&DAT_ffffd96a)[iVar5];
        (&DAT_ffffda1f)[iVar5] = (&DAT_ffffda1e)[iVar5];
        (&DAT_ffffd9f2)[iVar5] = (&DAT_ffffd9f1)[iVar5];
        (&DAT_ffffdaa6)[iVar5] = (&DAT_ffffdaa5)[iVar5];
        (&DAT_ffffda4c)[iVar5] = (&DAT_ffffda4b)[iVar5];
        (&DAT_ffffd93e)[iVar5] = (&DAT_ffffd93d)[iVar5];
        (&DAT_ffffdb00)[iVar5] = (&DAT_ffffdaff)[iVar5];
        (&DAT_ffffda79)[iVar5] = (&DAT_ffffda78)[iVar5];
        (&DAT_ffffd8e4)[iVar5] = (&DAT_ffffd8e3)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
        (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
        (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
        (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
        (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
        (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
        (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
        (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
        (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
        (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
        (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
        (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
        (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
        (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
        (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
        (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
        (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
        (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
        (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
        (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
        (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
        (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
        (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
        (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
        (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
        (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
        (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
        (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
        (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
        (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
        (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
        (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
        (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
        (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
        (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
        (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
        (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
        (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
        (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
        (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
        (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
        (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
        (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
        (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
        (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
        (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
        (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
        (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
        (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
        (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
        (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
        (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
        (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
        (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
        (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
        (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
      }
      else if ((DAT_ffff8d37 & 0x3f) == 0) {
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd912)[iVar5] = (&DAT_ffffd911)[iVar5];
        (&DAT_ffffdb2e)[iVar5] = (&DAT_ffffdb2d)[iVar5];
        (&DAT_ffffd8b8)[iVar5] = (&DAT_ffffd8b7)[iVar5];
        (&DAT_ffffdad4)[iVar5] = (&DAT_ffffdad3)[iVar5];
        (&DAT_ffffd9c6)[iVar5] = (&DAT_ffffd9c5)[iVar5];
        (&DAT_ffffd999)[iVar5] = (&DAT_ffffd998)[iVar5];
        (&DAT_ffffd96c)[iVar5] = (&DAT_ffffd96b)[iVar5];
        (&DAT_ffffda20)[iVar5] = (&DAT_ffffda1f)[iVar5];
        (&DAT_ffffd9f3)[iVar5] = (&DAT_ffffd9f2)[iVar5];
        (&DAT_ffffdaa7)[iVar5] = (&DAT_ffffdaa6)[iVar5];
        (&DAT_ffffda4d)[iVar5] = (&DAT_ffffda4c)[iVar5];
        (&DAT_ffffd93f)[iVar5] = (&DAT_ffffd93e)[iVar5];
        (&DAT_ffffdb01)[iVar5] = (&DAT_ffffdb00)[iVar5];
        (&DAT_ffffda7a)[iVar5] = (&DAT_ffffda79)[iVar5];
        (&DAT_ffffd8e5)[iVar5] = (&DAT_ffffd8e4)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd911)[iVar5] = (&DAT_ffffd910)[iVar5];
        (&DAT_ffffdb2d)[iVar5] = (&DAT_ffffdb2c)[iVar5];
        (&DAT_ffffd8b7)[iVar5] = (&DAT_ffffd8b6)[iVar5];
        (&DAT_ffffdad3)[iVar5] = (&DAT_ffffdad2)[iVar5];
        (&DAT_ffffd9c5)[iVar5] = (&DAT_ffffd9c4)[iVar5];
        (&DAT_ffffd998)[iVar5] = (&DAT_ffffd997)[iVar5];
        (&DAT_ffffd96b)[iVar5] = (&DAT_ffffd96a)[iVar5];
        (&DAT_ffffda1f)[iVar5] = (&DAT_ffffda1e)[iVar5];
        (&DAT_ffffd9f2)[iVar5] = (&DAT_ffffd9f1)[iVar5];
        (&DAT_ffffdaa6)[iVar5] = (&DAT_ffffdaa5)[iVar5];
        (&DAT_ffffda4c)[iVar5] = (&DAT_ffffda4b)[iVar5];
        (&DAT_ffffd93e)[iVar5] = (&DAT_ffffd93d)[iVar5];
        (&DAT_ffffdb00)[iVar5] = (&DAT_ffffdaff)[iVar5];
        (&DAT_ffffda79)[iVar5] = (&DAT_ffffda78)[iVar5];
        (&DAT_ffffd8e4)[iVar5] = (&DAT_ffffd8e3)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
        (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
        (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
        (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
        (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
        (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
        (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
        (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
        (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
        (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
        (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
        (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
        (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
        (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
        (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
        (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
        (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
        (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
        (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
        (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
        (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
        (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
        (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
        (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
        (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
        (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
        (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
        (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
        (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
        (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
        (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
        (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
        (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
        (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
        (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
        (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
        (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
        (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
        (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
        (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
        (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
        (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
        (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
        (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
        (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
        (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
        (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
        (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
        (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
        (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
        (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
        (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
        (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
        (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
        (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
        (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
        (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
      }
      else if ((DAT_ffff8d37 & 0x1f) == 0) {
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd911)[iVar5] = (&DAT_ffffd910)[iVar5];
        (&DAT_ffffdb2d)[iVar5] = (&DAT_ffffdb2c)[iVar5];
        (&DAT_ffffd8b7)[iVar5] = (&DAT_ffffd8b6)[iVar5];
        (&DAT_ffffdad3)[iVar5] = (&DAT_ffffdad2)[iVar5];
        (&DAT_ffffd9c5)[iVar5] = (&DAT_ffffd9c4)[iVar5];
        (&DAT_ffffd998)[iVar5] = (&DAT_ffffd997)[iVar5];
        (&DAT_ffffd96b)[iVar5] = (&DAT_ffffd96a)[iVar5];
        (&DAT_ffffda1f)[iVar5] = (&DAT_ffffda1e)[iVar5];
        (&DAT_ffffd9f2)[iVar5] = (&DAT_ffffd9f1)[iVar5];
        (&DAT_ffffdaa6)[iVar5] = (&DAT_ffffdaa5)[iVar5];
        (&DAT_ffffda4c)[iVar5] = (&DAT_ffffda4b)[iVar5];
        (&DAT_ffffd93e)[iVar5] = (&DAT_ffffd93d)[iVar5];
        (&DAT_ffffdb00)[iVar5] = (&DAT_ffffdaff)[iVar5];
        (&DAT_ffffda79)[iVar5] = (&DAT_ffffda78)[iVar5];
        (&DAT_ffffd8e4)[iVar5] = (&DAT_ffffd8e3)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
        (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
        (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
        (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
        (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
        (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
        (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
        (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
        (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
        (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
        (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
        (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
        (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
        (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
        (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
        (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
        (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
        (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
        (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
        (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
        (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
        (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
        (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
        (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
        (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
        (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
        (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
        (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
        (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
        (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
        (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
        (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
        (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
        (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
        (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
        (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
        (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
        (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
        (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
        (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
        (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
        (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
        (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
        (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
        (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
        (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
        (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
        (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
        (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
        (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
        (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
        (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
        (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
        (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
        (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
        (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
        (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
      }
      else if ((DAT_ffff8d37 & 0xf) == 0) {
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
        (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
        (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
        (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
        (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
        (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
        (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
        (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
        (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
        (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
        (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
        (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
        (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
        (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
        (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
        (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
        (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
        (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
        (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
        (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
        (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
        (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
        (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
        (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
        (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
        (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
        (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
        (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
        (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
        (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
        (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
        (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
        (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
        (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
        (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
        (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
        (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
        (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
        (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
        (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
        (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
        (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
        (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
        (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
        (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
        (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
        (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
        (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
        (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
        (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
        (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
        (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
        (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
        (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
        (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
        (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
        (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
      }
      else if ((DAT_ffff8d37 & 7) == 0) {
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
        (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
        (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
        (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
        (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
        (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
        (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
        (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
        (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
        (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
        (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
        (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
        (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
        (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
        (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
        (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
        (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
        (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
        (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
        (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
        (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
        (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
        (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
        (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
        (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
        (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
        (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
        (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
        (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
        (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
        (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
        (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
        (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
        (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
        (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
        (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
        (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
        (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
        (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
        (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
        (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
        (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
        (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
      }
      else if ((DAT_ffff8d37 & 3) == 0) {
        uVar11 = (uint)DAT_ffff8d36;
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
        (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
        (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
        (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
        (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
        (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
        (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
        (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
        (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
        (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
        (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
        (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
        (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
        (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
        (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
        iVar5 = uVar11 * 0xf;
        (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
        (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
        (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
        (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
        (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
        (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
        (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
        (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
        (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
        (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
        (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
        (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
        (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
        (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
        (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
      }
      else if ((DAT_ffff8d37 & 1) == 0) {
        iVar5 = (uint)DAT_ffff8d36 * 0xf;
        (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
        (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
        (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
        (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
        (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
        (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
        (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
        (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
        (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
        (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
        (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
        (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
        (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
        (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
        (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
      }
      uVar11 = (uint)DAT_ffff8d36;
      iVar5 = uVar11 * 0xf;
      (&DAT_ffffd90c)[iVar5] = (&DAT_ffffd90b)[iVar5];
      (&DAT_ffffdb28)[iVar5] = (&DAT_ffffdb27)[iVar5];
      (&DAT_ffffd8b2)[iVar5] = (&DAT_ffffd8b1)[iVar5];
      (&DAT_ffffdace)[iVar5] = (&DAT_ffffdacd)[iVar5];
      (&DAT_ffffd9c0)[iVar5] = (&DAT_ffffd9bf)[iVar5];
      (&DAT_ffffd993)[iVar5] = (&DAT_ffffd992)[iVar5];
      (&DAT_ffffd966)[iVar5] = (&DAT_ffffd965)[iVar5];
      (&DAT_ffffda1a)[iVar5] = (&DAT_ffffda19)[iVar5];
      (&DAT_ffffd9ed)[iVar5] = (&DAT_ffffd9ec)[iVar5];
      (&DAT_ffffdaa1)[iVar5] = (&DAT_ffffdaa0)[iVar5];
      (&DAT_ffffda47)[iVar5] = (&DAT_ffffda46)[iVar5];
      (&DAT_ffffd939)[iVar5] = (&DAT_ffffd938)[iVar5];
      (&DAT_ffffdafb)[iVar5] = (&DAT_ffffdafa)[iVar5];
      (&DAT_ffffda74)[iVar5] = (&DAT_ffffda73)[iVar5];
      (&DAT_ffffd8df)[iVar5] = (&DAT_ffffd8de)[iVar5];
      iVar5 = uVar11 * 0xf;
      (&DAT_ffffd90b)[iVar5] = (&DAT_ffffd90a)[iVar5];
      (&DAT_ffffdb27)[iVar5] = (&DAT_ffffdb26)[iVar5];
      (&DAT_ffffd8b1)[iVar5] = (&DAT_ffffd8b0)[iVar5];
      (&DAT_ffffdacd)[iVar5] = (&DAT_ffffdacc)[iVar5];
      (&DAT_ffffd9bf)[iVar5] = (&DAT_ffffd9be)[iVar5];
      (&DAT_ffffd992)[iVar5] = (&DAT_ffffd991)[iVar5];
      (&DAT_ffffd965)[iVar5] = (&DAT_ffffd964)[iVar5];
      (&DAT_ffffda19)[iVar5] = (&DAT_ffffda18)[iVar5];
      (&DAT_ffffd9ec)[iVar5] = (&DAT_ffffd9eb)[iVar5];
      (&DAT_ffffdaa0)[iVar5] = (&DAT_ffffda9f)[iVar5];
      (&DAT_ffffda46)[iVar5] = (&DAT_ffffda45)[iVar5];
      (&DAT_ffffd938)[iVar5] = (&DAT_ffffd937)[iVar5];
      (&DAT_ffffdafa)[iVar5] = (&DAT_ffffdaf9)[iVar5];
      (&DAT_ffffda73)[iVar5] = (&DAT_ffffda72)[iVar5];
      (&DAT_ffffd8de)[iVar5] = (&DAT_ffffd8dd)[iVar5];
      iVar5 = uVar11 * 0xf;
      (&DAT_ffffd90a)[iVar5] = (&DAT_ffffd909)[iVar5];
      (&DAT_ffffdb26)[iVar5] = (&DAT_ffffdb25)[iVar5];
      (&DAT_ffffd8b0)[iVar5] = (&DAT_ffffd8af)[iVar5];
      (&DAT_ffffdacc)[iVar5] = (&DAT_ffffdacb)[iVar5];
      (&DAT_ffffd9be)[iVar5] = (&DAT_ffffd9bd)[iVar5];
      (&DAT_ffffd991)[iVar5] = (&DAT_ffffd990)[iVar5];
      (&DAT_ffffd964)[iVar5] = (&DAT_ffffd963)[iVar5];
      (&DAT_ffffda18)[iVar5] = (&DAT_ffffda17)[iVar5];
      (&DAT_ffffd9eb)[iVar5] = (&DAT_ffffd9ea)[iVar5];
      (&DAT_ffffda9f)[iVar5] = (&DAT_ffffda9e)[iVar5];
      (&DAT_ffffda45)[iVar5] = (&DAT_ffffda44)[iVar5];
      (&DAT_ffffd937)[iVar5] = (&DAT_ffffd936)[iVar5];
      (&DAT_ffffdaf9)[iVar5] = (&DAT_ffffdaf8)[iVar5];
      (&DAT_ffffda72)[iVar5] = (&DAT_ffffda71)[iVar5];
      (&DAT_ffffd8dd)[iVar5] = (&DAT_ffffd8dc)[iVar5];
      iVar5 = uVar11 * 0xf;
      (&DAT_ffffd909)[iVar5] = (&DAT_ffffd908)[iVar5];
      (&DAT_ffffdb25)[iVar5] = (&DAT_ffffdb24)[iVar5];
      (&DAT_ffffd8af)[iVar5] = (&DAT_ffffd8ae)[iVar5];
      (&DAT_ffffdacb)[iVar5] = (&DAT_ffffdaca)[iVar5];
      (&DAT_ffffd9bd)[iVar5] = (&DAT_ffffd9bc)[iVar5];
      (&DAT_ffffd990)[iVar5] = (&DAT_ffffd98f)[iVar5];
      (&DAT_ffffd963)[iVar5] = (&DAT_ffffd962)[iVar5];
      (&DAT_ffffda17)[iVar5] = (&DAT_ffffda16)[iVar5];
      (&DAT_ffffd9ea)[iVar5] = (&DAT_ffffd9e9)[iVar5];
      (&DAT_ffffda9e)[iVar5] = (&DAT_ffffda9d)[iVar5];
      (&DAT_ffffda44)[iVar5] = (&DAT_ffffda43)[iVar5];
      (&DAT_ffffd936)[iVar5] = (&DAT_ffffd935)[iVar5];
      (&DAT_ffffdaf8)[iVar5] = (&DAT_ffffdaf7)[iVar5];
      (&DAT_ffffda71)[iVar5] = (&DAT_ffffda70)[iVar5];
      (&DAT_ffffd8dc)[iVar5] = (&DAT_ffffd8db)[iVar5];
      iVar5 = uVar11 * 0xf;
      (&DAT_ffffd908)[iVar5] = (&DAT_ffffd907)[iVar5];
      (&DAT_ffffdb24)[iVar5] = (&DAT_ffffdb23)[iVar5];
      (&DAT_ffffd8ae)[iVar5] = (&DAT_ffffd8ad)[iVar5];
      (&DAT_ffffdaca)[iVar5] = (&DAT_ffffdac9)[iVar5];
      (&DAT_ffffd9bc)[iVar5] = (&DAT_ffffd9bb)[iVar5];
      (&DAT_ffffd98f)[iVar5] = (&DAT_ffffd98e)[iVar5];
      (&DAT_ffffd962)[iVar5] = (&DAT_ffffd961)[iVar5];
      (&DAT_ffffda16)[iVar5] = (&DAT_ffffda15)[iVar5];
      (&DAT_ffffd9e9)[iVar5] = (&DAT_ffffd9e8)[iVar5];
      (&DAT_ffffda9d)[iVar5] = (&DAT_ffffda9c)[iVar5];
      (&DAT_ffffda43)[iVar5] = (&DAT_ffffda42)[iVar5];
      (&DAT_ffffd935)[iVar5] = (&DAT_ffffd934)[iVar5];
      (&DAT_ffffdaf7)[iVar5] = (&DAT_ffffdaf6)[iVar5];
      (&DAT_ffffda70)[iVar5] = (&DAT_ffffda6f)[iVar5];
      (&DAT_ffffd8db)[iVar5] = (&DAT_ffffd8da)[iVar5];
      iVar5 = min_s(uVar11,2);
      iVar5 = iVar5 * 0xf;
      (&DAT_ffffdb23)[iVar5] = DAT_ffff8ba5;
      sVar3 = engine_speed_inf;
      (&DAT_ffffd8ad)[iVar5] = DAT_ffff9110;
      (&DAT_ffffdac9)[iVar5] = DAT_ffff92e5;
      uVar11 = sat_u8((ushort)sVar3 / 200);
      (&DAT_ffffd9bb)[iVar5] = (char)uVar11;
      uVar11 = sat_u8(DAT_ffff87b8 / 200);
      (&DAT_ffffd98e)[iVar5] = (char)uVar11;
      uVar11 = sat_u8(DAT_ffff87b4 / 200);
      (&DAT_ffffd961)[iVar5] = (char)uVar11;
      uVar11 = sat_u8(DAT_ffff8a66 / 200);
      (&DAT_ffffda15)[iVar5] = (char)uVar11;
      uVar11 = sat_u8(DAT_ffff87bc / 200);
      (&DAT_ffffd9e8)[iVar5] = (char)uVar11;
      uVar8 = FUN_00063040((int)DAT_ffff8aac,(int)DAT_ffff8aad,(int)DAT_ffff8aab);
      (&DAT_ffffda9c)[iVar5] = uVar8;
      uVar11 = sat_u8((int)DAT_ffff80dc / 0x28);
      (&DAT_ffffdaf6)[iVar5] = (char)uVar11;
      uVar8 = FUN_00063040((int)DAT_ffff924f,(int)DAT_ffff8f80,0,0);
      (&DAT_ffffda42)[iVar5] = uVar8;
      uVar8 = FUN_00063040((int)DAT_ffff90c7,(int)DAT_ffff8aa4,0,0);
      (&DAT_ffffd934)[iVar5] = uVar8;
      iVar10 = (int)DAT_ffff8036;
      if (iVar10 < 0) {
        iVar10 = iVar10 + 3;
      }
      uVar11 = sat_u8(iVar10 >> 2);
      sVar3 = DAT_ffff849c;
      (&DAT_ffffda6f)[iVar5] = (char)uVar11;
      uVar11 = sat_u8((ushort)sVar3 / 100);
      (&DAT_ffffd8da)[iVar5] = (char)uVar11;
      FUN_0004f174();
    }
  }
  if (DAT_ffff8d35 == '\0') {
    DAT_ffff8d35 = '\x01';
    if (DAT_ffffd8a9 == '\0') {
      if ((DAT_ffff8b60 == '\0') && (0x3f < DAT_ffff8ba5)) {
        DAT_ffffd8a9 = '\x01';
      }
    }
    else {
      DAT_ffffd8a9 = '\0';
      local_30 = &DAT_ffffdc84;
      puStack_2c = &DAT_ffffdc81;
      iVar5 = 3;
      puVar12 = &DAT_ffffdc6c;
      pcVar15 = &DAT_ffffd8aa;
      do {
        uVar8 = *puStack_2c;
        uVar1 = *local_30;
        if (CONCAT11(uVar8,uVar1) != 0) {
          iVar10 = 100;
          pbVar13 = &DAT_ffff79fc;
          psVar14 = &DAT_ffff7a60;
          do {
            if (CONCAT11(uVar8,uVar1) == *psVar14) {
              if ((*pbVar13 & 0xc) == 0) {
                cVar9 = *pcVar15;
                if ('\0' < cVar9) {
                  cVar9 = cVar9 + -1;
                  *pcVar15 = cVar9;
                }
                if (cVar9 == '\0') {
                  uVar11 = (uint)DAT_ffffdb56;
                  *puVar12 = 0;
                  iVar6 = min_s(uVar11 + 1,3);
                  DAT_ffffdb56 = (byte)iVar6;
                }
              }
              else {
                *pcVar15 = '\x1e';
              }
            }
            iVar10 = iVar10 + -1;
            pbVar13 = pbVar13 + 1;
            psVar14 = psVar14 + 1;
          } while (iVar10 != 0);
        }
        puStack_2c = puStack_2c + 1;
        local_30 = local_30 + 1;
        iVar5 = iVar5 + -1;
        pcVar15 = pcVar15 + 1;
        puVar12 = puVar12 + 1;
      } while (iVar5 != 0);
    }
  }
  else if ((DAT_ffff8b60 == '\0') && (0x3f < DAT_ffff8ba5)) {
    DAT_ffffd8a9 = '\x01';
  }
  FUN_0004f346();
  if (DAT_ffff8d4d != '\0') {
    if ((byte)cal_0e678 <= DAT_ffffdb63) {
      DAT_ffffdb63 = 0;
    }
    bVar4 = DAT_ffffdb63;
    if (DAT_ffff8d7d == '\0') {
      (&DAT_ffffdc21)[DAT_ffffdb63] = DAT_ffff90e5;
    }
    else {
      (&DAT_ffffdc21)[DAT_ffffdb63] = DAT_ffff8d7d;
    }
    uVar11 = split_u16(DAT_ffffd724,&DAT_ffffdb79 + bVar4);
    (&DAT_ffffdb64)[DAT_ffffdb63] = (char)uVar11;
    uVar8 = FUN_00063040((int)DAT_ffff924f,(int)DAT_ffff8f80,0);
    uVar11 = (uint)DAT_ffffdb63;
    (&DAT_ffffdc0c)[uVar11] = uVar8;
    uVar8 = DAT_ffff92e5;
    (&DAT_ffffdc4b)[uVar11] = DAT_ffff9374;
    (&DAT_ffffdbcd)[uVar11] = 0;
    (&DAT_ffffdb8e)[uVar11] = 0;
    (&DAT_ffffdbe2)[uVar11] = 0;
    (&DAT_ffffdc36)[uVar11] = uVar8;
    (&DAT_ffffdba3)[uVar11] = 0;
    (&DAT_ffffdbb8)[uVar11] = 0;
    (&DAT_ffffdbf7)[uVar11] = 0;
    DAT_ffffdb63 = DAT_ffffdb63 + 1;
    DAT_ffff8d4d = '\0';
  }
LAB_0003452e:
  FUN_00050030();
  DAT_ffff92c2 = 1;
  return;
}

/* ---- pressure_gain_select_inf at 0x3f10a, called by: torque_arbitration_inf */
/* [inferred] writes the Q14 gain FFFF8466 */

void pressure_gain_select_inf(void)

{
  torque_gain_q14 = 0x4000;
  if (reverse_state_inf != 0) {
    torque_gain_q14 = cal_torque_gain_reverse;
  }
  return;
}

/* ---- motor_torque_select at 0x473a6, called by: torque_arbitration_inf */
/* [verified] larger magnitude of 0x141 actual and 0x115 request, plus margin */

void motor_torque_select(void)

{
  int iVar1;
  int iVar2;
  map1d *map;
  uint uVar3;
  
  iVar1 = abs_s16((int)motor_torque_actual_cvt);
  iVar2 = abs_s16((int)motor_torque_request_cvt);
  uVar3 = (uint)(ushort)engine_speed_inf;
  if (uVar3 == 0) {
    motor_torque_selected = 0;
  }
  else if ((short)iVar2 < (short)iVar1) {
    motor_torque_selected = motor_torque_actual_cvt;
  }
  else {
    motor_torque_selected = motor_torque_request_cvt;
  }
  if ((motor_torque_fallback_b == 0 && motor_torque_fallback_a == 0) && motor_torque_fallback_c == 0
     ) {
    uVar3 = lookup_1d(&map_motor_margin_gain,uVar3);
    motor_margin_gain = (short)uVar3;
    iVar1 = (int)motor_torque_selected * (uVar3 & 0xffff);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    motor_torque_margin = (short)((uint)iVar1 >> 0x10);
    DAT_ffff8662 = motor_torque_selected;
  }
  else {
    map = &map_motor_torque_fallback_assist;
    motor_torque_margin = 0;
    if ((DAT_ffff8b38 & DAT_ffff8ddd) != 0) {
      map = &map_motor_torque_fallback_regen;
    }
    iVar1 = lookup_1d(map,uVar3);
    DAT_ffff8662 = (short)iVar1;
  }
  motor_torque_used = DAT_ffff8662;
  if (!(DAT_ffff8db6 == '\0' || cal_16cca != 0)) {
    DAT_ffff8662 = (short)((DAT_ffff809e * 100) / 0xf5);
  }
  return;
}

/* ---- range_state_9170_inf at 0x51dec, called by: FUN_00042184 */
/* [inferred] writes FFFF9170, set in reverse on the logged drive */

void range_state_9170_inf(void)

{
  byte bVar1;
  
  if (DAT_ffff9171 == '\0') {
    bVar1 = cal_176e4;
  }
  else {
    bVar1 = cal_176e5;
  }
  DAT_ffff9171 = (short)(ushort)bVar1 <= DAT_ffff8a62;
  if (DAT_ffff8bad == '\0' && DAT_ffff8aaf != '\0') {
    if (DAT_ffff90c0 == '\0') {
      reverse_state_inf = 0;
      return;
    }
  }
  else if ((reverse_state_inf == 0 && (bool)DAT_ffff9171 || DAT_ffff8e9b != '\0') ||
           DAT_ffff8e9f != '\0') {
    reverse_state_inf = 0;
    return;
  }
  reverse_state_inf = 1;
  return;
}

/* ---- dtc_p1890_monitor at 0x53a40, called by: FUN_0004d5ba */
/* [verified] pulley speed error monitor that selects P1890 */

int dtc_p1890_monitor(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = false;
  FUN_0002f0da();
  bVar2 = false;
  FUN_0003c704();
  iVar3 = any_flag_in_list((byte **)&DAT_0001c604);
  if ((char)iVar3 != '\0' || DAT_ffff9053 == '\0') {
    iVar3 = 0;
    DAT_ffff88b4 = 0;
    bVar2 = false;
    goto LAB_00053c2a;
  }
  if (DAT_ffff9122 == '\0') {
    iVar3 = (int)DAT_ffff9124;
    if (iVar3 == 0) {
      if ((ushort)cal_14992 <= DAT_ffff867c) {
        iVar3 = (int)DAT_ffff88b4;
        if (cal_p1890_thresholds_inf[3] <= iVar3) goto LAB_00053ad4;
        iVar3 = 0;
        DAT_ffff88b4 = 0;
      }
    }
    else {
LAB_00053ad4:
      bVar2 = true;
    }
    if (bVar2) goto LAB_00053c2c;
    if (DAT_ffff8e90 == '\0') {
      iVar3 = (int)cal_p1890_thresholds_inf[5];
      DAT_ffffb5d2 = cal_p1890_thresholds_inf[5];
LAB_00053c2a:
      bVar1 = true;
      goto LAB_00053c2c;
    }
    if (DAT_ffffb5d2 != 0) goto LAB_00053c2a;
    iVar4 = sat_abs((uint)(ushort)pulley_speed_a_inf - (uint)(ushort)pulley_speed_b_inf);
    if (DAT_ffff8a62 < cal_p1890_thresholds_inf[6]) {
      if (iVar4 < (int)(uint)(ushort)cal_p1890_thresholds_inf[7]) {
        DAT_ffff88ae = 0;
        if (DAT_ffff88b0 < 0x7fff) {
          DAT_ffff88b0 = DAT_ffff88b0 + 1;
        }
        if (cal_p1890_thresholds_inf[1] <= DAT_ffff88b0) {
          DAT_ffff9211 = 0;
          DAT_ffff9212 = 1;
        }
      }
      else {
        DAT_ffff88b0 = 0;
        if (DAT_ffff88ae < 0x7fff) {
          DAT_ffff88ae = DAT_ffff88ae + 1;
        }
        if (cal_p1890_thresholds_inf[0] <= DAT_ffff88ae) {
          DAT_ffff9211 = 1;
          DAT_ffff9212 = 0;
        }
      }
    }
    else {
      DAT_ffff88b0 = 0;
      DAT_ffff88ae = 0;
    }
    iVar3 = (int)cal_p1890_thresholds_inf[4];
    if (iVar4 < iVar3) {
      if (DAT_ffff88b2 < 0x7fff) {
        DAT_ffff88b2 = DAT_ffff88b2 + 1;
      }
      iVar3 = (int)cal_p1890_thresholds_inf[2];
      if (iVar3 <= DAT_ffff88b2) {
        iVar3 = 1;
        goto LAB_00053c1a;
      }
      goto LAB_00053c1e;
    }
  }
  else {
    if (DAT_ffff8dc2 == '\0') {
      iVar3 = (int)DAT_ffff88b4;
      if (iVar3 < 0x7fff) {
        iVar3 = iVar3 + 1;
        goto LAB_00053a98;
      }
    }
    else {
      iVar3 = 0;
LAB_00053a98:
      DAT_ffff88b4 = (short)iVar3;
    }
    if (DAT_ffff867c < (ushort)cal_14992) {
      iVar3 = 0;
      DAT_ffff88b2 = 0;
      bVar2 = false;
LAB_00053c1a:
      DAT_ffff9210 = (undefined1)iVar3;
LAB_00053c1e:
      DAT_ffff920f = 0;
      goto LAB_00053c2c;
    }
  }
  bVar2 = true;
LAB_00053c2c:
  if (bVar1) {
    iVar3 = 0;
    DAT_ffff920f = 0;
    DAT_ffff88b0 = 0;
    DAT_ffff88ae = 0;
    DAT_ffff88b2 = 0;
  }
  if (bVar2) {
    iVar3 = 0;
    DAT_ffff88b2 = 0;
    DAT_ffff9210 = 0;
    if (DAT_ffff8dc2 == '\0') {
      iVar3 = (int)cal_09c78;
      DAT_ffff920f = 1;
      DAT_ffff881c = cal_09c78;
    }
    else {
      DAT_ffff920f = 0;
    }
  }
  return iVar3;
}

/* ---- input_torque_gain_offset at 0x5a2b4, called by: FUN_0004b28e */
/* [verified] (x - 8474) * gain, saturated, then mode-dependent processing */

void input_torque_gain_offset(void)

{
  short sVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  int a;
  uint uVar5;
  uint uVar6;
  uint uStack_40;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  
  bVar2 = false;
  bVar3 = false;
  iVar4 = mul_div_s32((int)input_torque - (int)torque_offset,(uint)(ushort)torque_gain_q14,0x4000);
  iVar4 = sat_s16(iVar4);
  input_torque_scaled = (short)iVar4;
  iVar4 = mul_div_s32((int)DAT_ffff846e - (int)torque_offset,(uint)(ushort)torque_gain_q14,0x4000);
  iVar4 = sat_s16(iVar4);
  DAT_ffff89b4 = (short)iVar4;
  iVar4 = mul_div_s32((int)DAT_ffff89d4 - (int)torque_offset,(uint)(ushort)torque_gain_q14,0x4000);
  iVar4 = sat_s16(iVar4);
  DAT_ffff89b6 = (short)iVar4;
  iVar4 = mul_div_s32((int)DAT_ffff89d2 - (int)torque_offset,(uint)(ushort)torque_gain_q14,0x4000);
  iVar4 = sat_s16(iVar4);
  DAT_ffff89b0 = (short)iVar4;
  if (((((ushort)cal_19c26 < (ushort)engine_speed_inf) && (DAT_ffff86fa < cal_19c1e)) &&
      (DAT_ffff8b38 == '\0')) &&
     (((DAT_ffff8b45 == '\0' & DAT_ffff9189) == 0 ||
      ((DAT_ffff8b3e != '\0' && (DAT_ffffb3e2 < cal_19b88)))))) {
    if (DAT_ffffb628 == 0) goto LAB_0005a3a0;
    uStack_40 = DAT_ffff89bc + 1;
    if ((ushort)cal_19c20 < uStack_40) {
      uStack_40 = (uint)(ushort)cal_19c20;
    }
    DAT_ffff89bc = (ushort)uStack_40;
  }
  else {
    DAT_ffffb628 = cal_19b8a;
LAB_0005a3a0:
    if (DAT_ffff89bc != 0) {
      DAT_ffff89bc = DAT_ffff89bc - 1;
    }
  }
  iVar4 = sat_abs((int)DAT_ffff89b0 -
                  ((uint)(ushort)cal_19c24 * (uint)(ushort)engine_torque_correction_inf >> 0x10));
  iStack_38 = sat_abs((int)DAT_ffff84d8);
  if ((int)cal_19b9c < iVar4 - iStack_38) {
    iVar4 = sat_abs(iVar4 - iStack_38);
    iVar4 = mul_div_s32(iVar4,(uint)DAT_ffff89bc,(uint)(ushort)cal_19c20);
    iStack_38 = add_sat_s32(iStack_38,iVar4);
  }
  uVar5 = (uint)DAT_ffff9110;
  if (DAT_ffff8e20 == '\0') {
    iVar4 = lookup_1d(&map1d_19c34,uVar5);
    DAT_ffffb62a = (short)iVar4;
    bVar3 = true;
    goto LAB_0005a59e;
  }
  if ((uVar5 < (byte)cal_19b6e) && (DAT_ffff82ba < (ushort)cal_19c22)) {
    DAT_ffffb62a = 0;
LAB_0005a51e:
    bVar3 = true;
  }
  else {
    if (DAT_ffffb62a == 0) goto LAB_0005a51e;
    if (cal_16ceb == 9) {
      uVar5 = lookup_1d(&map1d_19c28,uVar5);
      DAT_ffff934e = (byte)uVar5;
      uVar6 = (int)DAT_ffff89b0 * (0x100 - (uVar5 & 0xff));
      if ((int)uVar6 < 0) {
        uVar6 = uVar6 + 0xff;
      }
      uVar5 = (int)DAT_ffff84d8 * (uVar5 & 0xff);
      if ((int)uVar5 < 0) {
        uVar5 = uVar5 + 0xff;
      }
      iStack_34 = ((int)(char)(uVar6 >> 0x18) << 0x10 | uVar6 >> 8 & 0xffff) +
                  ((int)(char)(uVar5 >> 0x18) << 0x10 | uVar5 >> 8 & 0xffff);
    }
    else {
      if (cal_16ceb == 8) {
        sVar1 = DAT_ffff89b6;
      }
      else {
        if (cal_16ceb == 7) {
          iStack_34 = (int)DAT_ffff84d8;
          goto LAB_0005a518;
        }
        if (cal_16ceb != 3) goto LAB_0005a51e;
        sVar1 = DAT_ffff89b0;
      }
      iStack_34 = (int)sVar1;
    }
LAB_0005a518:
    bVar2 = true;
  }
  if (bVar2) {
    if (DAT_ffffb622 == 0) {
      iVar4 = sat_abs(iStack_34);
      iVar4 = lookup_1d(&map1d_19c4c,iVar4);
      DAT_ffff89b8 = (short)iVar4;
      iVar4 = sat_abs((int)DAT_ffff89b4);
      a = (int)DAT_ffff89b8;
      if (a <= iVar4 + cal_19ba0) {
        a = iVar4 + cal_19ba0;
      }
      iVar4 = min_s(a,(int)input_torque_scaled + (int)cal_19ba2);
      iVar4 = sat_s16(iVar4);
      torque_calc_result = (short)iVar4;
    }
    else {
      iVar4 = sat_abs((int)DAT_ffff89b4);
      iVar4 = lookup_1d(&map1d_19c40,iVar4);
      torque_calc_result = (short)iVar4;
      DAT_ffff89b8 = torque_calc_result;
    }
    iVar4 = sat_abs((int)DAT_ffff84d8);
    iVar4 = sat_s16(torque_calc_result - iVar4);
    DAT_ffff89ae = (short)iVar4;
  }
LAB_0005a59e:
  if (bVar3) {
    iVar4 = sat_abs(iStack_38);
    iVar4 = lookup_1d(&map1d_19c58,iVar4);
    DAT_ffff89b8 = (short)iVar4;
    if ((int)DAT_ffff89ae + (int)cal_19ba4 < 0) {
      iVar4 = sat_s16((int)DAT_ffff89ae + (int)cal_19ba4);
      DAT_ffff89ae = (short)iVar4;
    }
    else {
      DAT_ffff89ae = 0;
    }
    iVar4 = (int)DAT_ffff89b8;
    iStack_30 = (int)torque_calc_result + (int)cal_19b9e;
    if (iVar4 < (int)torque_calc_result + (int)cal_19b9e) {
      iStack_30 = iVar4;
    }
    iVar4 = max_s(iVar4 + DAT_ffff89ae,iStack_30);
    iVar4 = sat_s16(iVar4);
    torque_calc_result = (short)iVar4;
  }
  return;
}

/* ---- motor_torque_unit_convert at 0x5c04c, called by: torque_arbitration_inf */
/* [verified] 0.02 Nm to the CVT internal unit */

void motor_torque_unit_convert(void)

{
  int iVar1;
  
  iVar1 = lookup_1d(&map1d_1ac54,(uint)(ushort)engine_speed_inf);
  DAT_ffff8a50 = (ushort)iVar1;
  iVar1 = lowpass_s16(DAT_ffff8a4c,(uint *)&DAT_ffff7fb8,rx_12F_b0b1,DAT_ffff8a50);
  DAT_ffff8a4c = (short)iVar1;
  DAT_ffff8a4a = (short)(((short)iVar1 * 100) / 0xf5);
  DAT_ffff8a4e = (short)((DAT_ffff8038 * 100) / 0xf5);
  motor_torque_actual_cvt = (short)((motor_torque_actual * 100) / 0xf5);
  motor_torque_request_cvt = (short)((rx_115_torque_request * 100) / 0xf5);
  return;
}

/* ---- div_s32 at 0x637b0, called by: FUN_0001d200, FUN_0001dde4, FUN_00020576, FUN_00024446, FUN_0002550e, FUN_0002591a, FUN_00027196, FUN_00027722, FUN_00028b50, FUN_0002daac, FUN_0002e3ae, FUN_0002e62e and 65 more */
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

/* ---- div_u32 at 0x637b8, called by: FUN_00021a54, FUN_00021fe8, FUN_0002550e, FUN_0003940e, FUN_0003dee6, FUN_0004a746, FUN_0004e87c, FUN_0004ed4a, FUN_0004eea0, FUN_000502d4, FUN_00051d34, lookup_1d and 1 more */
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

/* ---- mod_u32 at 0x638a4, called by: FUN_000615ae, FUN_00063896 */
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

/* ---- copy_block at 0x63980, called by: FUN_00057e86 */
/* [verified] copies r0 bytes from r2 to r1 (register arguments are not shown) */

void copy_block(void)

{
  int in_r0;
  
                    /* WARNING: Could not recover jumptable at 0x00063988. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)((int)&PTR_LAB_000639e0 + in_r0))();
  return;
}

/* ---- shl_u32 at 0x63a44, called by: FUN_0002116e */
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

/* ---- shr_u32 at 0x63b04, called by: FUN_0002187c, FUN_000218ee, FUN_00021948 */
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

/* ---- sar_s32 at 0x63be4, called by: FUN_0002116e */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift r0 right by r1 */

uint sar_s32(void)

{
  uint in_r0;
  char cVar2;
  short sVar1;
  int in_r1;
  
  if (-1 < in_r1) {
    cVar2 = (char)(in_r0 >> 0x18);
    sVar1 = (short)(in_r0 >> 0x10);
    switch(in_r1) {
    case 0:
      break;
    case 6:
      in_r0 = (int)in_r0 >> 1;
    case 5:
      in_r0 = (int)in_r0 >> 1;
    case 4:
      in_r0 = (int)in_r0 >> 1;
    case 3:
      in_r0 = (int)in_r0 >> 1;
    case 2:
      in_r0 = (int)in_r0 >> 1;
    case 1:
      in_r0 = (int)in_r0 >> 1;
      break;
    case 7:
      return (in_r0 & 0x7fffffff) >> 7 | (uint)((in_r0 & 0x80000000) != 0) * -0x1000000;
    case 8:
      return (int)cVar2 << 0x10 | in_r0 >> 8 & 0xffff;
    case 9:
      return (int)((int)cVar2 << 0x10 | in_r0 >> 8 & 0xffff) >> 1;
    case 10:
      return (int)((int)cVar2 << 0x10 | in_r0 >> 8 & 0xffff) >> 2;
    case 0xb:
      return (int)((int)cVar2 << 0x10 | in_r0 >> 8 & 0xffff) >> 3;
    case 0xc:
      return (in_r0 >> 0xc) - 0x80000 ^ 0xfff80000;
    case 0xd:
      return (((uint)((in_r0 & 0x80000000) != 0) * -2 | (uint)((in_r0 & 0x40000000) != 0)) << 1 |
             (uint)((in_r0 & 0x20000000) != 0)) << 0x10 | (in_r0 & 0x1fffffff) >> 0xd;
    case 0xe:
      return ((uint)((in_r0 & 0x80000000) != 0) * -2 | (uint)((in_r0 & 0x40000000) != 0)) << 0x10 |
             (in_r0 & 0x3fffffff) >> 0xe;
    case 0xf:
      return (uint)((in_r0 & 0x80000000) != 0) * -0x10000 | (in_r0 & 0x7fffffff) >> 0xf;
    case 0x10:
      return (int)sVar1;
    case 0x11:
      return (int)sVar1 >> 1;
    case 0x12:
      return (int)sVar1 >> 2;
    case 0x13:
      return (int)sVar1 >> 3;
    case 0x14:
      return (int)(short)((uint)(int)sVar1 >> 4);
    case 0x15:
      return (int)(short)((uint)(int)sVar1 >> 5);
    case 0x16:
      return (int)(short)(((int)sVar1 & 0x3fffffffU) >> 6);
    case 0x17:
      return (int)(short)(((int)sVar1 & 0x7fffffffU) >> 7);
    case 0x18:
      return (int)cVar2;
    case 0x19:
      return (int)cVar2 >> 1;
    case 0x1a:
      return (int)cVar2 >> 2;
    case 0x1b:
      return (int)cVar2 >> 3;
    case 0x1c:
      return (int)(short)((uint)(int)cVar2 >> 4);
    case 0x1d:
      return ((uint)((in_r0 & 0x80000000) != 0) * -2 | (uint)((in_r0 & 0x40000000) != 0)) << 1 |
             (uint)((in_r0 & 0x20000000) != 0);
    case 0x1e:
      return (uint)((in_r0 & 0x80000000) != 0) * -2 | (uint)((in_r0 & 0x40000000) != 0);
    case 0x1f:
      return -(uint)((in_r0 & 0x80000000) != 0);
    default:
      return -(uint)((in_r0 & 0x80000000) != 0);
    }
  }
  return in_r0;
}

/* ---- sar7 at 0x63d80, called by: FUN_00038064, FUN_0003f870, FUN_00044e3a, FUN_00046ed4, FUN_00049e4a, FUN_000502d4, FUN_00051194, FUN_0005736a, FUN_0005a08e, FUN_0005a610, FUN_0005b144, FUN_0005b28a and 4 more */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift right by 7 */

int sar7(void)

{
  int in_r0;
  
  return in_r0 >> 7;
}

/* ---- sar6 at 0x63d82, called by: FUN_00041050, FUN_000411e2, FUN_000413f6, FUN_0004154a, FUN_0004168c, FUN_0004189a, FUN_00041d8e, FUN_00049b20, FUN_0004a19c, FUN_0004b28e, FUN_0004caae, FUN_00056658 */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift right by 6 */

int sar6(void)

{
  int in_r0;
  
  return in_r0 >> 6;
}

/* ---- sar10 at 0x63d90, called by: FUN_00026eea, FUN_00027046, FUN_0003e6ea, FUN_0005d35a, FUN_0005d3b0 */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift right by 10 */

undefined8 sar10(void)

{
  uint in_r0;
  undefined4 in_r1;
  
  return CONCAT44(in_r1,(int)((int)(char)(in_r0 >> 0x18) << 0x10 | in_r0 >> 8 & 0xffff) >> 2);
}

/* ---- sar11 at 0x63da4, called by: FUN_00051194 */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift right by 11 */

undefined8 sar11(void)

{
  uint in_r0;
  undefined4 in_r1;
  
  return CONCAT44(in_r1,(int)((int)(char)(in_r0 >> 0x18) << 0x10 | in_r0 >> 8 & 0xffff) >> 3);
}

/* ---- sar12 at 0x63db8, called by: FUN_0005bcdc, FUN_0005d38a */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift right by 12 */

ulonglong sar12(void)

{
  uint in_r0;
  undefined4 in_r1;
  
  return CONCAT44(in_r1,(in_r0 >> 0xc) - 0x80000) ^ 0xfff80000;
}

/* ---- sar13 at 0x63dcc, called by: FUN_00047a30 */
/* WARNING: This is an inlined function */
/* [verified] arithmetic shift right by 13 */

undefined8 sar13(void)

{
  uint in_r0;
  undefined4 in_r1;
  
  return CONCAT44(in_r1,(((uint)((in_r0 & 0x80000000) != 0) * -2 | (uint)((in_r0 & 0x40000000) != 0)
                         ) << 1 | (uint)((in_r0 & 0x20000000) != 0)) << 0x10 |
                        (in_r0 & 0x1fffffff) >> 0xd);
}
