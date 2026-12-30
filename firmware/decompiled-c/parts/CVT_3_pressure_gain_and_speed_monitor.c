/* CVT_3_pressure_gain_and_speed_monitor. From 37806-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: pressure_gain_select_inf, range_state_9170_inf, input_torque_gain_offset, dtc_p1890_monitor */

/* ===== FUNCTIONS ===== */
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

/* ===== CALIBRATION VALUES USED ===== */
/* map1d_19c28 at 0x19c28 */
const uint8_t map1d_19c28_x[8] = { 0, 30, 60, 90, 120, 180, 240, 255 }; /* 0x19b6f */
const uint8_t map1d_19c28_y[8] = { 0, 0, 0, 0, 0, 0, 0, 0 }; /* 0x19b7f */
/* map1d_19c34 at 0x19c34 */
const uint8_t map1d_19c34_x[8] = { 0, 30, 60, 90, 120, 180, 240, 255 }; /* 0x19b77 */
const int16_t map1d_19c34_y[8] = { 110, 110, 110, 110, 110, 110, 110, 110 }; /* 0x19b8c */
/* map1d_19c40 at 0x19c40 */
const int16_t map1d_19c40_x[10] = { 0, 200, 400, 600, 800, 1200, 1600, 6000, 8000, 20000 }; /* 0x19bba */
const int16_t map1d_19c40_y[10] = { 200, 200, 200, 200, 400, 400, 400, 400, 400, 400 }; /* 0x19ba6 */
/* map1d_19c4c at 0x19c4c */
const int16_t map1d_19c4c_x[10] = { 0, 200, 400, 600, 800, 1000, 1200, 1600, 6000, 20000 }; /* 0x19be2 */
const int16_t map1d_19c4c_y[10] = { 200, 200, 400, 600, 800, 1000, 1200, 1600, 6000, 20000 }; /* 0x19bce */
/* map1d_19c58 at 0x19c58 */
const int16_t map1d_19c58_x[10] = { 0, 200, 20000, 20200, 20400, 20600, 20800, 21000, 21200, 21400 }; /* 0x19c0a */
const int16_t map1d_19c58_y[10] = { 200, 200, 20000, 20200, 20400, 20600, 20800, 21000, 21200, 21400 }; /* 0x19bf6 */
const int16_t cal_09c78 = 6288; /* 0x09c78 */
const int16_t cal_14992 = 1010; /* 0x14992 */
const int16_t cal_torque_gain_reverse = 29262; /* 0x151fa [verified] Q14, 1.786 */
const int8_t cal_16ceb = 3; /* 0x16ceb */
const int8_t cal_176e4 = 11; /* 0x176e4 */
const int8_t cal_176e5 = 10; /* 0x176e5 */
const int16_t cal_p1890_thresholds_inf[8] = { 0, 0, 1000, 1000, 2000, 300, 0, 0 }; /* 0x17b34 [inferred] */
const int8_t cal_19b6e = 90; /* 0x19b6e */
const int16_t cal_19b88 = 50; /* 0x19b88 */
const int16_t cal_19b8a = 100; /* 0x19b8a */
const int16_t cal_19b9c = 0; /* 0x19b9c */
const int16_t cal_19b9e = 8; /* 0x19b9e */
const int16_t cal_19ba0 = -32768; /* 0x19ba0 */
const int16_t cal_19ba2 = 32767; /* 0x19ba2 */
const int16_t cal_19ba4 = 8; /* 0x19ba4 */
const int16_t cal_19c1e = 32767; /* 0x19c1e */
const int16_t cal_19c20 = 20; /* 0x19c20 */
const int16_t cal_19c22 = 14000; /* 0x19c22 */
const int16_t cal_19c24 = 0; /* 0x19c24 */
const int16_t cal_19c26 = 0; /* 0x19c26 */

/* ===== GLOBALS USED ===== */
extern short input_torque; /* 0xffff8136 [verified] input-torque estimate with margin, about 0.05 Nm per bit */
extern short pulley_speed_b_inf; /* 0xffff8188 [inferred] compared in the P1890 monitor */
extern short torque_gain_q14; /* 0xffff8466 [verified] 16384 = 1.0 */
extern short torque_offset; /* 0xffff8474 [verified] */
extern short engine_speed_inf; /* 0xffff86c4 [inferred] probably 0.25 rpm per bit */
extern short pulley_speed_a_inf; /* 0xffff8944 [inferred] compared in the P1890 monitor */
extern short input_torque_scaled; /* 0xffff89b2 [verified] (8136 - 8474) * gain */
extern short torque_calc_result; /* 0xffff89ba [verified] read by the caller of 0x5A2B4 */
extern short engine_torque_correction_inf; /* 0xffff8a34 [inferred] subtracted from the engine model */
extern byte reverse_state_inf; /* 0xffff9170 [inferred] set in reverse on the logged drive */

/* ===== OTHER FUNCTIONS CALLED ===== */
int sat_abs(int x);
int sat_s16(int x);
int min_s(int a,int b);
int max_s(int a,int b);
int any_flag_in_list(byte **list);
int lookup_1d(map1d *map,int x);
int add_sat_s32(int a,int b);
int mul_div_s32(int a,int b,int c);
void FUN_0002f0da(void);
void torque_arbitration_inf(void);
void FUN_0003c704(void);
void pressure_gain_select_inf(void);
void FUN_00042184(void);
void FUN_0004d5ba(void);
void range_state_9170_inf(void);
int dtc_p1890_monitor(void);
void input_torque_gain_offset(void);
