/* PCM_1_can_receive. From 37805-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: can_rx_check, rx_111_decode, rx_13D_decode, rx_141_decode, rx_147_decode, rx_169_decode, rx_179_decode, rx_231_decode, rx_261_decode, rx_307_decode, rx_41B_decode, rx_1A4_decode, rx_1AA_decode */

/* ===== FUNCTIONS ===== */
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

/* ===== CALIBRATION VALUES USED ===== */
const int16_t cal_0ab44 = 5635; /* 0x0ab44 */

/* ===== GLOBALS USED ===== */
extern short motor_rpm; /* 0xffff4628 [verified] 0x111 B0B1 */
extern short hv_voltage; /* 0xffff462a [verified] 0.05 V (0x111 bytes 2-3 / 5) */
extern short cvt_echo_total_demand; /* 0xffff462c [verified] 0x13D B0B1, echoes 0x12F B2B3 */
extern short cvt_torque_ceiling; /* 0xffff462e [verified] 0x13D B5B6, 0.02 Nm; 8750 normal, 5250 in reverse */
extern short rx_13D_b2b3; /* 0xffff4630 [verified] meaning unknown */
extern short motor_torque_actual; /* 0xffff4632 [verified] 0x141 B4B5, 0.02 Nm */
extern short motor_torque_max; /* 0xffff4634 [verified] 0x141 B0B1, 0.02 Nm */
extern short motor_torque_min; /* 0xffff4636 [verified] 0x141 B2B3, 0.02 Nm */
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
extern byte vsa_status; /* 0xffff6cd3 [verified] 0x1AA B2 bits 1:0; EV needs 1 */
extern byte cvt_range_flag; /* 0xffff6d46 [verified] 0x13D B4 b5, probably D range */

/* ===== OTHER FUNCTIONS CALLED ===== */
uint sat_u16(int x);
int sat_s16(int x);
int clamp_0_32767(int x);
bool can_rx_check(short param_1,char param_2,byte *param_3);
void rx_1A4_decode(char param_1,int param_2);
void rx_1AA_decode(char param_1,ushort *param_2);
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
void ican_task(void);
