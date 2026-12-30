/* CVT_1_can_and_torque_input. From 37806-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: rx_115_decode, rx_12F_decode, rx_141_handler, rx_141_decode, rx_179_decode, rx_17D_decode, motor_torque_unit_convert, motor_torque_select, input_torque_estimate, can_tx_builders_and_rx_179 */

/* ===== FUNCTIONS ===== */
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

/* ===== CALIBRATION VALUES USED ===== */
/* map_engine_torque_model at 0x0bb50 [verified] speed x load, internal unit about 0.05 Nm */
const uint16_t map_engine_torque_model_x[16] = { 3400, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 11000, 12000, 14000, 16000, 18000, 20000, 22000, 24000 }; /* 0x0bb2e */
const int16_t map_engine_torque_model_y[16] = { 0, 1800, 2300, 2700, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6500, 7000, 7300, 7540, 7600 }; /* 0x0b90c */
const int16_t map_engine_torque_model_z[16][16] = {
    { -538, -538, -532, -559, -572, -563, -584, -581, -640, -628, -640, -670, -709, -793, -788, -881 }, /* y = 0 */
    { 153, 153, 163, 167, 172, 176, 193, 181, 148, 146, 160, 191, 184, 127, 77, -12 }, /* y = 1800 */
    { 345, 345, 356, 369, 379, 382, 409, 393, 367, 361, 382, 430, 432, 383, 317, 229 }, /* y = 2300 */
    { 492, 492, 510, 524, 538, 545, 570, 569, 545, 533, 558, 606, 617, 568, 506, 413 }, /* y = 2700 */
    { 602, 602, 625, 641, 657, 668, 690, 702, 678, 662, 691, 739, 756, 707, 647, 551 }, /* y = 3000 */
    { 794, 794, 823, 839, 866, 879, 904, 920, 899, 882, 911, 971, 987, 936, 868, 764 }, /* y = 3500 */
    { 986, 986, 1021, 1038, 1075, 1090, 1119, 1139, 1120, 1102, 1132, 1204, 1218, 1166, 1088, 978 }, /* y = 4000 */
    { 1173, 1173, 1225, 1245, 1284, 1299, 1335, 1356, 1337, 1324, 1349, 1427, 1444, 1390, 1308, 1187 }, /* y = 4500 */
    { 1361, 1361, 1429, 1452, 1493, 1507, 1551, 1573, 1555, 1547, 1566, 1650, 1671, 1614, 1528, 1396 }, /* y = 5000 */
    { 1557, 1557, 1633, 1658, 1705, 1719, 1766, 1792, 1774, 1761, 1782, 1867, 1891, 1823, 1720, 1589 }, /* y = 5500 */
    { 1754, 1754, 1838, 1863, 1917, 1931, 1981, 2012, 1992, 1976, 1997, 2085, 2111, 2032, 1911, 1781 }, /* y = 6000 */
    { 1953, 1953, 2034, 2070, 2131, 2148, 2201, 2230, 2212, 2199, 2210, 2304, 2335, 2249, 2118, 1971 }, /* y = 6500 */
    { 2144, 2144, 2231, 2284, 2342, 2359, 2409, 2450, 2438, 2386, 2398, 2489, 2512, 2455, 2317, 2158 }, /* y = 7000 */
    { 2272, 2272, 2352, 2402, 2463, 2489, 2543, 2584, 2579, 2488, 2505, 2584, 2613, 2558, 2439, 2260 }, /* y = 7300 */
    { 2274, 2274, 2446, 2476, 2498, 2501, 2574, 2645, 2629, 2583, 2569, 2645, 2694, 2638, 2520, 2384 }, /* y = 7540 */
    { 2275, 2275, 2469, 2494, 2506, 2504, 2582, 2660, 2642, 2607, 2585, 2660, 2714, 2658, 2540, 2414 }, /* y = 7600 */
}; /* 0x0b92e */
/* map_motor_torque_fallback_assist at 0x14890 [verified] used when a fallback flag is set */
const uint16_t map_motor_torque_fallback_assist_x[8] = { 0, 4000, 6000, 8000, 12000, 16000, 20000, 24000 }; /* 0x14848 */
const int16_t map_motor_torque_fallback_assist_y[8] = { 1696, 1696, 1299, 893, 556, 409, 301, 226 }; /* 0x14828 */
/* map_motor_torque_fallback_regen at 0x1489c [verified] used when a fallback flag is set */
const uint16_t map_motor_torque_fallback_regen_x[8] = { 0, 4000, 6000, 8000, 12000, 16000, 20000, 24000 }; /* 0x14848 */
const int16_t map_motor_torque_fallback_regen_y[8] = { -1795, -1795, -1818, -1363, -796, -512, -341, -227 }; /* 0x14838 */
/* map_motor_margin_gain at 0x148a8 [verified] /65536, 0.96 to 8.11 % */
const uint16_t map_motor_margin_gain_x[14] = { 2000, 4000, 6000, 8000, 10000, 12000, 14000, 16000, 18000, 20000, 22000, 24000, 26000, 28000 }; /* 0x14874 */
const uint16_t map_motor_margin_gain_y[14] = { 627, 709, 1543, 2244, 2244, 2641, 3107, 3587, 4167, 4871, 5120, 5314, 5314, 5314 }; /* 0x14858 */
/* map1d_1ac54 at 0x1ac54 */
const uint16_t map1d_1ac54_x[5] = { 1800, 4400, 8000, 16000, 32000 }; /* 0x1ac48 */
const uint16_t map1d_1ac54_y[5] = { 5243, 5243, 5243, 19661, 19661 }; /* 0x1ac3e */
const int8_t cal_09742 = 20; /* 0x09742 */
const int16_t cal_09744 = 150; /* 0x09744 */
const int8_t cal_09749 = 48; /* 0x09749 */
const int8_t cal_09ba6 = 3; /* 0x09ba6 */
const int8_t cal_09bbe = 10; /* 0x09bbe */
const int16_t cal_09bc0 = 256; /* 0x09bc0 */
const int16_t cal_09bc2 = 256; /* 0x09bc2 */
const int16_t cal_09bc4 = 512; /* 0x09bc4 */
const int16_t cal_09bca = 20; /* 0x09bca */
const int16_t cal_09bd4 = 20; /* 0x09bd4 */
const int16_t cal_09bde = 30; /* 0x09bde */
const int16_t cal_09be0 = 100; /* 0x09be0 */
const int16_t cal_09be2 = 4000; /* 0x09be2 */
const int16_t cal_09c4c = 6; /* 0x09c4c */
const int8_t cal_09c99 = 1; /* 0x09c99 */
const int16_t cal_input_torque_adder = 480; /* 0x0b92c [verified] */
const int8_t cal_16cca = 0; /* 0x16cca */
const int8_t cal_16cde = 2; /* 0x16cde */

/* ===== GLOBALS USED ===== */
extern short rx_115_torque_request; /* 0xffff8080 [verified] 0x115 B1B2, 0.02 Nm */
extern short rx_12F_b4b5; /* 0xffff8082 [verified] meaning unknown */
extern short rx_12F_b6_x4; /* 0xffff8084 [verified] pedal sensor B raw */
extern short rx_12F_total_demand; /* 0xffff8086 [verified] 0x12F B2B3, 0.02 Nm */
extern short rx_12F_b0b1; /* 0xffff8088 [verified] meaning unknown */
extern short motor_torque_actual; /* 0xffff808a [verified] 0x141 B4B5, 0.02 Nm */
extern short motor_torque_max; /* 0xffff808c [verified] 0x141 B0B1; stored, no reader found */
extern short motor_torque_min; /* 0xffff808e [verified] 0x141 B2B3; stored, no reader found */
extern short battery_discharge_limit_179; /* 0xffff80a0 [verified] 0x179 B2B3, W; stored, no reader found */
extern short battery_charge_limit_179; /* 0xffff80a2 [verified] 0x179 B0B1, W; stored, no reader found */
extern short input_torque; /* 0xffff8136 [verified] input-torque estimate with margin, about 0.05 Nm per bit */
extern short input_torque_base; /* 0xffff8138 [verified] estimate before the margin */
extern short engine_torque_model; /* 0xffff813a [verified] raw output of engine map 0xBB50 */
extern short torque_ceiling_tx; /* 0xffff8140 [verified] 0x13D B5B6 */
extern short motor_torque_selected; /* 0xffff8664 [verified] */
extern short motor_torque_used; /* 0xffff8666 [verified] */
extern short motor_torque_margin; /* 0xffff8668 [verified] */
extern short motor_margin_gain; /* 0xffff866a [verified] /65536 */
extern short engine_speed_inf; /* 0xffff86c4 [inferred] probably 0.25 rpm per bit */
extern short engine_load_inf; /* 0xffff8708 [inferred] */
extern short tx_161_b0b1; /* 0xffff8736 [verified] meaning unknown */
extern short tx_161_b6_source; /* 0xffff8738 [verified] meaning unknown */
extern short engine_torque_correction_inf; /* 0xffff8a34 [inferred] subtracted from the engine model */
extern short motor_torque_actual_cvt; /* 0xffff8a46 [verified] 808A in the CVT unit */
extern short motor_torque_request_cvt; /* 0xffff8a48 [verified] 8080 in the CVT unit */
extern byte mcm_can_fault_latch; /* 0xffff8b79 [verified] 0x141 or 0x179 lost; cleared only at init */
extern byte motor_torque_fallback_b; /* 0xffff8c96 [verified] cause unknown */
extern byte motor_torque_fallback_a; /* 0xffff8cbf [verified] cause unknown */
extern byte motor_torque_fallback_c; /* 0xffff8df8 [verified] cause unknown */
extern byte range_flag_13D_b5_inf; /* 0xffff90b6 [inferred] 0x13D B4 b5, probably D range */
extern short tx_161_b2b3; /* 0xffffd692 [verified] 1260 constant in the log; meaning unknown */

/* ===== OTHER FUNCTIONS CALLED ===== */
int abs_s16(int x);
int sat_abs(int x);
uint sat_u16(int x);
int sat_s16(int x);
int clamp_0_32767(int x);
uint sat_u8(int x);
int min_s(int a,int b);
int lowpass_s16(short old,uint *fraction,short new,ushort k);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int mul_div_s32(int a,int b,int c);
uint mul_div_u32(uint a,uint b,uint c);
uint split_u16(ushort value,byte *out);
uint FUN_00026a2c(short param_1,char param_2,undefined1 *param_3);
uint FUN_00026c88(short param_1,char param_2,undefined1 *param_3);
char can_mailbox_read(short param_1,int param_2,undefined1 *param_3);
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
void can_tx_builders_and_rx_179(void);
void FUN_0002d96e(void);
int FUN_0002da10(void);
void input_torque_estimate(void);
void FUN_0002f13a(void);
void torque_arbitration_inf(void);
void motor_torque_select(void);
void FUN_0005a08e(void);
void motor_torque_unit_convert(void);
uint FUN_0005d35a(short param_1);
uint FUN_0005d3b0(void);
void FUN_0005d3d6(void);
uint FUN_0005d428(short param_1);
uint FUN_0005d440(short param_1);
void FUN_0005d928(void);
byte FUN_00063040(char param_1,char param_2,char param_3,char param_4,char param_5,char param_6,char param_7,char param_8);
