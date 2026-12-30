/* BECM_8_soc_full_and_empty_detection. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: soc_correction_detect, calc_soc_current_zone, soc_correction_by_zone, soc_detect_from_power_limits, soc_detect_full_overvoltage, soc_detect_full_strong_charge_inf, soc_detect_empty_strong_discharge_inf, soc_detect_full_light_charge_inf, soc_detect_empty_light_discharge_inf, soc_detect_full_rest_inf, soc_detect_empty_rest_inf */

/* ===== FUNCTIONS ===== */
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

/* ===== CALIBRATION VALUES USED ===== */
/* map_empty_power_share_a at 0x10540 [verified] /65536, 655 = 1 % */
const int16_t map_empty_power_share_a_x[8] = { -400, -260, -250, 250, 450, 550, 600, 700 }; /* 0x12c66 */
const uint16_t map_empty_power_share_a_y[8] = { 655, 655, 655, 655, 655, 655, 655, 655 }; /* 0x12c9c */
/* map_empty_power_share_b at 0x1054c [verified] /65536, 655 = 1 % */
const int16_t map_empty_power_share_b_x[8] = { -400, -285, -275, -260, -250, 0, 250, 700 }; /* 0x12c76 */
const uint16_t map_empty_power_share_b_y[8] = { 65535, 65535, 52429, 39977, 32768, 32768, 32768, 32768 }; /* 0x12cac */
/* map_full_power_share at 0x10558 [verified] /65536, 655 = 1 % */
const int16_t map_full_power_share_x[8] = { -400, -260, -250, 250, 450, 460, 600, 700 }; /* 0x12c86 */
const uint16_t map_full_power_share_y[8] = { 655, 655, 655, 655, 655, 655, 655, 655 }; /* 0x12cbc */
/* map2d_10564 at 0x10564 */
const int16_t map2d_10564_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x130ec */
const int16_t map2d_10564_y[16] = { -11287, -9662, -7860, -6921, -6028, -5117, -4390, -3773, -2961, -1500, -1251, -710, -600, -546, -300, 0 }; /* 0x1312c */
const int16_t map2d_10564_z[16][16] = {
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1960, 1930, 1892 }, /* y = -11287 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1956, 1920, 1894, 1861 }, /* y = -9662 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1943, 1906, 1876, 1854, 1826 }, /* y = -7860 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1964, 1913, 1881, 1853, 1833, 1808 }, /* y = -6921 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1962, 1930, 1884, 1856, 1831, 1813, 1791 }, /* y = -6028 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1956, 1923, 1895, 1855, 1832, 1808, 1793, 1773 }, /* y = -5117 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1960, 1921, 1892, 1868, 1832, 1812, 1790, 1777, 1759 }, /* y = -4390 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 1962, 1925, 1892, 1866, 1844, 1812, 1795, 1775, 1763, 1747 }, /* y = -3773 */
    { 2000, 2000, 2000, 2000, 2000, 1945, 1912, 1880, 1853, 1831, 1813, 1786, 1773, 1755, 1745, 1731 }, /* y = -2961 */
    { 2000, 2000, 2000, 2000, 1886, 1846, 1823, 1799, 1783, 1769, 1758, 1740, 1733, 1719, 1712, 1703 }, /* y = -1500 */
    { 2000, 2000, 2000, 2000, 1867, 1829, 1808, 1785, 1771, 1758, 1748, 1732, 1726, 1713, 1707, 1698 }, /* y = -1251 */
    { 2000, 2000, 2000, 1900, 1825, 1792, 1774, 1755, 1745, 1735, 1728, 1714, 1711, 1700, 1695, 1688 }, /* y = -710 */
    { 2000, 2000, 1963, 1880, 1816, 1779, 1760, 1742, 1734, 1725, 1719, 1711, 1706, 1697, 1692, 1686 }, /* y = -600 */
    { 2000, 2000, 1945, 1870, 1808, 1773, 1755, 1738, 1730, 1722, 1717, 1709, 1705, 1696, 1691, 1685 }, /* y = -546 */
    { 1900, 1900, 1863, 1824, 1772, 1746, 1733, 1722, 1715, 1709, 1706, 1701, 1698, 1690, 1685, 1680 }, /* y = -300 */
    { 1777, 1777, 1763, 1736, 1728, 1713, 1705, 1702, 1695, 1693, 1693, 1692, 1691, 1682, 1679, 1674 }, /* y = 0 */
}; /* 0x12cec */
/* map2d_10578 at 0x10578 */
const int16_t map2d_10578_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x1310c */
const int16_t map2d_10578_y[16] = { -12578, -11273, -9550, -7923, -6668, -5583, -4816, -4333, -2961, -1500, -1251, -710, -600, -546, -300, 0 }; /* 0x1314c */
const int16_t map2d_10578_z[16][16] = {
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1992, 1959, 1917 }, /* y = -12578 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1968, 1960, 1930, 1892 }, /* y = -11273 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1953, 1925, 1917, 1892, 1859 }, /* y = -9550 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1948, 1908, 1885, 1877, 1855, 1827 }, /* y = -7923 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1952, 1907, 1873, 1854, 1846, 1827, 1803 }, /* y = -6668 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1952, 1911, 1872, 1844, 1827, 1820, 1803, 1782 }, /* y = -5583 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 1961, 1918, 1881, 1848, 1822, 1808, 1801, 1786, 1767 }, /* y = -4816 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 1973, 1936, 1896, 1863, 1832, 1809, 1796, 1789, 1775, 1758 }, /* y = -4333 */
    { 2000, 2000, 2000, 2000, 2000, 1918, 1895, 1866, 1835, 1810, 1788, 1771, 1762, 1755, 1745, 1731 }, /* y = -2961 */
    { 2000, 2000, 2000, 2000, 1886, 1831, 1812, 1791, 1771, 1755, 1741, 1731, 1726, 1719, 1712, 1703 }, /* y = -1500 */
    { 2000, 2000, 2000, 2000, 1867, 1817, 1798, 1779, 1760, 1745, 1733, 1724, 1720, 1713, 1707, 1698 }, /* y = -1251 */
    { 2000, 2000, 2000, 1900, 1825, 1784, 1767, 1751, 1735, 1724, 1715, 1709, 1707, 1700, 1695, 1688 }, /* y = -710 */
    { 2000, 2000, 1963, 1880, 1816, 1771, 1754, 1739, 1726, 1716, 1709, 1704, 1702, 1697, 1692, 1686 }, /* y = -600 */
    { 2000, 2000, 1945, 1870, 1808, 1766, 1749, 1735, 1723, 1714, 1707, 1703, 1701, 1696, 1691, 1685 }, /* y = -546 */
    { 1900, 1900, 1863, 1824, 1772, 1741, 1728, 1718, 1709, 1703, 1699, 1696, 1695, 1690, 1685, 1680 }, /* y = -300 */
    { 1777, 1777, 1763, 1736, 1728, 1710, 1703, 1697, 1693, 1690, 1689, 1687, 1687, 1682, 1679, 1674 }, /* y = 0 */
}; /* 0x12eec */
/* map2d_1058c at 0x1058c */
const int16_t map2d_1058c_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x137bc */
const int16_t map2d_1058c_y[16] = { 0, 667, 1766, 3318, 4850, 5620, 7103, 9117, 11493, 13983, 16275, 18082, 19442, 20545, 21998, 25400 }; /* 0x1381c */
const int16_t map2d_1058c_z[16][16] = {
    { 1433, 1433, 1444, 1451, 1457, 1483, 1414, 1417, 1420, 1424, 1428, 1431, 1434, 1436, 1436, 1436 }, /* y = 0 */
    { 1000, 1000, 1276, 1360, 1394, 1426, 1364, 1378, 1390, 1399, 1407, 1414, 1418, 1421, 1421, 1422 }, /* y = 667 */
    { 1000, 1000, 1000, 1211, 1291, 1331, 1281, 1313, 1339, 1359, 1374, 1384, 1392, 1396, 1398, 1401 }, /* y = 1766 */
    { 1000, 1000, 1000, 1000, 1144, 1198, 1164, 1222, 1267, 1302, 1326, 1343, 1354, 1361, 1365, 1370 }, /* y = 3318 */
    { 1000, 1000, 1000, 1000, 1000, 1066, 1049, 1132, 1197, 1245, 1279, 1303, 1318, 1327, 1333, 1340 }, /* y = 4850 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1087, 1161, 1217, 1256, 1282, 1299, 1310, 1316, 1324 }, /* y = 5620 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1093, 1162, 1211, 1243, 1264, 1276, 1285, 1295 }, /* y = 7103 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1088, 1149, 1190, 1215, 1231, 1242, 1255 }, /* y = 9117 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1076, 1127, 1158, 1178, 1192, 1208 }, /* y = 11493 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1061, 1098, 1122, 1139, 1159 }, /* y = 13983 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1043, 1071, 1091, 1113 }, /* y = 16275 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1030, 1052, 1078 }, /* y = 18082 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1023, 1051 }, /* y = 19442 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1029 }, /* y = 20545 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000 }, /* y = 21998 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000 }, /* y = 25400 */
}; /* 0x131bc */
/* map2d_105a0 at 0x105a0 */
const int16_t map2d_105a0_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x137dc */
const int16_t map2d_105a0_y[16] = { 0, 300, 600, 670, 1500, 1770, 3320, 4850, 5620, 7730, 10440, 13450, 16240, 18190, 19440, 20730 }; /* 0x1383c */
const int16_t map2d_105a0_z[16][16] = {
    { 1433, 1433, 1444, 1451, 1457, 1483, 1485, 1485, 1486, 1486, 1486, 1486, 1487, 1488, 1493, 1502 }, /* y = 0 */
    { 1238, 1238, 1369, 1410, 1429, 1457, 1466, 1471, 1475, 1477, 1478, 1478, 1480, 1481, 1486, 1495 }, /* y = 300 */
    { 1044, 1044, 1293, 1369, 1400, 1432, 1447, 1458, 1464, 1468, 1470, 1471, 1473, 1474, 1478, 1488 }, /* y = 600 */
    { 1000, 1000, 1276, 1360, 1394, 1426, 1443, 1454, 1461, 1466, 1468, 1469, 1471, 1473, 1477, 1486 }, /* y = 670 */
    { 1000, 1000, 1067, 1247, 1316, 1354, 1391, 1416, 1431, 1441, 1446, 1448, 1452, 1453, 1457, 1466 }, /* y = 1500 */
    { 1000, 1000, 1000, 1211, 1291, 1331, 1374, 1403, 1422, 1433, 1438, 1442, 1446, 1447, 1451, 1460 }, /* y = 1770 */
    { 1000, 1000, 1000, 1000, 1144, 1198, 1277, 1331, 1366, 1386, 1397, 1403, 1409, 1410, 1415, 1424 }, /* y = 3320 */
    { 1000, 1000, 1000, 1000, 1000, 1066, 1181, 1260, 1310, 1341, 1356, 1365, 1373, 1374, 1379, 1388 }, /* y = 4850 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1132, 1224, 1283, 1318, 1336, 1345, 1355, 1356, 1361, 1370 }, /* y = 5620 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1126, 1206, 1254, 1279, 1293, 1305, 1307, 1311, 1320 }, /* y = 7730 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1109, 1173, 1207, 1225, 1242, 1243, 1247, 1256 }, /* y = 10440 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1083, 1126, 1150, 1171, 1172, 1176, 1186 }, /* y = 13450 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1052, 1080, 1105, 1107, 1111, 1120 }, /* y = 16240 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1031, 1060, 1061, 1065, 1074 }, /* y = 18190 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1030, 1032, 1036, 1045 }, /* y = 19440 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1001, 1005, 1015 }, /* y = 20730 */
}; /* 0x133bc */
/* map2d_105b4 at 0x105b4 */
const int16_t map2d_105b4_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x137fc */
const int16_t map2d_105b4_y[16] = { 0, 300, 600, 670, 1500, 1770, 3320, 4850, 5620, 7730, 10440, 13450, 16240, 18190, 19440, 20730 }; /* 0x1385c */
const int16_t map2d_105b4_z[16][16] = {
    { 1433, 1433, 1444, 1451, 1457, 1483, 1485, 1485, 1486, 1486, 1486, 1486, 1487, 1488, 1493, 1502 }, /* y = 0 */
    { 1238, 1238, 1369, 1410, 1429, 1457, 1466, 1471, 1475, 1477, 1478, 1478, 1480, 1481, 1486, 1495 }, /* y = 300 */
    { 1044, 1044, 1293, 1369, 1400, 1432, 1447, 1458, 1464, 1468, 1470, 1471, 1473, 1474, 1478, 1488 }, /* y = 600 */
    { 1000, 1000, 1276, 1360, 1394, 1426, 1443, 1454, 1461, 1466, 1468, 1469, 1471, 1473, 1477, 1486 }, /* y = 670 */
    { 1000, 1000, 1067, 1247, 1316, 1354, 1391, 1416, 1431, 1441, 1446, 1448, 1452, 1453, 1457, 1466 }, /* y = 1500 */
    { 1000, 1000, 1000, 1211, 1291, 1331, 1374, 1403, 1422, 1433, 1438, 1442, 1446, 1447, 1451, 1460 }, /* y = 1770 */
    { 1000, 1000, 1000, 1000, 1144, 1198, 1277, 1331, 1366, 1386, 1397, 1403, 1409, 1410, 1415, 1424 }, /* y = 3320 */
    { 1000, 1000, 1000, 1000, 1000, 1066, 1181, 1260, 1310, 1341, 1356, 1365, 1373, 1374, 1379, 1388 }, /* y = 4850 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1132, 1224, 1283, 1318, 1336, 1345, 1355, 1356, 1361, 1370 }, /* y = 5620 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1126, 1206, 1254, 1279, 1293, 1305, 1307, 1311, 1320 }, /* y = 7730 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1109, 1173, 1207, 1225, 1242, 1243, 1247, 1256 }, /* y = 10440 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1083, 1126, 1150, 1171, 1172, 1176, 1186 }, /* y = 13450 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1052, 1080, 1105, 1107, 1111, 1120 }, /* y = 16240 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1031, 1060, 1061, 1065, 1074 }, /* y = 18190 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1030, 1032, 1036, 1045 }, /* y = 19440 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1001, 1005, 1015 }, /* y = 20730 */
}; /* 0x135bc */
/* map2d_105c8 at 0x105c8 */
const int16_t map2d_105c8_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x13cd8 */
const int16_t map2d_105c8_y[16] = { -6960, -5710, -4600, -3570, -2390, -2100, -1770, -1500, -1460, -830, -600, -510, -320, -300, -240, 0 }; /* 0x13d18 */
const int16_t map2d_105c8_z[16][16] = {
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -6960 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -5710 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -4600 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -3570 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -2390 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -2100 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -1770 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -1500 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -1460 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -830 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -600 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -510 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -320 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -300 */
    { 1900, 1900, 1872, 1825, 1781, 1758, 1744, 1735, 1728, 1723, 1714, 1706, 1700, 1695, 1691, 1684 }, /* y = -240 */
    { 1792, 1792, 1781, 1758, 1732, 1730, 1719, 1713, 1709, 1704, 1700, 1695, 1691, 1688, 1685, 1679 }, /* y = 0 */
}; /* 0x138d8 */
/* map2d_105dc at 0x105dc */
const int16_t map2d_105dc_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x13cf8 */
const int16_t map2d_105dc_y[16] = { -6960, -5710, -4600, -3570, -2390, -2100, -1770, -1500, -1460, -830, -600, -510, -320, -300, -240, 0 }; /* 0x13d38 */
const int16_t map2d_105dc_z[16][16] = {
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -6960 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -5710 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -4600 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -3570 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -2390 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -2100 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -1770 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -1500 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -1460 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -830 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -600 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -510 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -320 */
    { 1900, 1900, 1894, 1841, 1793, 1765, 1750, 1740, 1733, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -300 */
    { 1900, 1900, 1872, 1825, 1781, 1758, 1744, 1735, 1728, 1723, 1714, 1706, 1700, 1695, 1691, 1684 }, /* y = -240 */
    { 1792, 1792, 1781, 1758, 1732, 1730, 1719, 1713, 1709, 1704, 1700, 1695, 1691, 1688, 1685, 1679 }, /* y = 0 */
}; /* 0x13ad8 */
/* map2d_105f0 at 0x105f0 */
const int16_t map2d_105f0_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x143a8 */
const int16_t map2d_105f0_y[16] = { 0, 300, 600, 667, 1766, 3318, 4850, 5620, 7103, 9117, 11493, 13983, 16275, 18082, 19442, 25400 }; /* 0x14408 */
const int16_t map2d_105f0_z[16][16] = {
    { 1423, 1423, 1434, 1440, 1446, 1473, 1414, 1417, 1420, 1424, 1428, 1431, 1434, 1436, 1436, 1436 }, /* y = 0 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1392, 1399, 1406, 1413, 1419, 1423, 1427, 1429, 1429, 1430 }, /* y = 300 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1369, 1382, 1393, 1402, 1410, 1415, 1420, 1422, 1423, 1424 }, /* y = 600 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1364, 1378, 1390, 1399, 1407, 1414, 1418, 1421, 1421, 1422 }, /* y = 667 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1281, 1313, 1339, 1359, 1374, 1384, 1392, 1396, 1398, 1401 }, /* y = 1766 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1164, 1222, 1267, 1302, 1326, 1343, 1354, 1361, 1365, 1370 }, /* y = 3318 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1049, 1132, 1197, 1245, 1279, 1303, 1318, 1327, 1333, 1340 }, /* y = 4850 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1087, 1161, 1217, 1256, 1282, 1299, 1310, 1316, 1324 }, /* y = 5620 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1093, 1162, 1211, 1243, 1264, 1276, 1285, 1295 }, /* y = 7103 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1000, 1088, 1149, 1190, 1215, 1231, 1242, 1255 }, /* y = 9117 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1000, 1000, 1076, 1127, 1158, 1178, 1192, 1208 }, /* y = 11493 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1000, 1000, 1000, 1061, 1098, 1122, 1139, 1159 }, /* y = 13983 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1000, 1000, 1000, 1000, 1043, 1071, 1091, 1113 }, /* y = 16275 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1030, 1052, 1078 }, /* y = 18082 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1023, 1051 }, /* y = 19442 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000 }, /* y = 25400 */
}; /* 0x13da8 */
/* map2d_10604 at 0x10604 */
const int16_t map2d_10604_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x143c8 */
const int16_t map2d_10604_y[16] = { 0, 300, 600, 670, 1500, 1770, 3320, 4850, 5620, 7730, 10440, 13450, 16240, 18190, 19440, 20730 }; /* 0x14428 */
const int16_t map2d_10604_z[16][16] = {
    { 1423, 1423, 1434, 1440, 1446, 1473, 1474, 1475, 1475, 1475, 1475, 1475, 1477, 1478, 1482, 1491 }, /* y = 0 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 300 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 600 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 670 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 1500 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 1770 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 3320 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 4850 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 5620 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 7730 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 10440 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 13450 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 16240 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 18190 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 19440 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 20730 */
}; /* 0x13fa8 */
/* map2d_10618 at 0x10618 */
const int16_t map2d_10618_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x143e8 */
const int16_t map2d_10618_y[16] = { 0, 300, 600, 670, 1500, 1770, 3320, 4850, 5620, 7730, 10440, 13450, 16240, 18190, 19440, 20730 }; /* 0x14448 */
const int16_t map2d_10618_z[16][16] = {
    { 1423, 1423, 1434, 1440, 1446, 1473, 1474, 1475, 1475, 1475, 1475, 1475, 1477, 1478, 1482, 1491 }, /* y = 0 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 300 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 600 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 670 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 1500 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 1770 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 3320 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 4850 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 5620 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 7730 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 10440 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 13450 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 16240 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 18190 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 19440 */
    { 1228, 1228, 1358, 1399, 1418, 1447, 1455, 1461, 1464, 1466, 1467, 1468, 1469, 1471, 1475, 1484 }, /* y = 20730 */
}; /* 0x141a8 */
const int16_t cal_10a82 = 2000; /* 0x10a82 */
const int16_t cal_10a84 = 1800; /* 0x10a84 */
const int16_t cal_10a88 = 0; /* 0x10a88 */
const int16_t cal_10a8a = -100; /* 0x10a8a */
const int16_t cal_10a8c = -1000; /* 0x10a8c */
const int16_t cal_12c58 = 300; /* 0x12c58 */
const int16_t cal_12c5a = 300; /* 0x12c5a */
const int16_t cal_12c5c = 20000; /* 0x12c5c */
const int16_t cal_12c5e = -20000; /* 0x12c5e */
const int16_t cal_12c60 = 20000; /* 0x12c60 */
const int16_t cal_12c62 = -20000; /* 0x12c62 */
const int16_t cal_soc_low_detect_min_temp = -300; /* 0x12c64 [verified] 0.1 degC */
const uint16_t cal_soc_empty_power_time = 2500; /* 0x12c96 [verified] 10 ms counts */
const uint16_t cal_12c98 = 500; /* 0x12c98 */
const uint16_t cal_soc_full_power_time = 2500; /* 0x12c9a [verified] 10 ms counts */
const int16_t cal_12ce2 = 300; /* 0x12ce2 */
const int16_t cal_12ce4 = -300; /* 0x12ce4 */
const int16_t cal_12ce6 = 3000; /* 0x12ce6 */
const int16_t cal_12ce8 = -3000; /* 0x12ce8 */
const int16_t cal_12cea = -250; /* 0x12cea */
const uint16_t cal_1387c = 5; /* 0x1387c */
const uint16_t cal_1387e = 5; /* 0x1387e */
const uint16_t cal_13880 = 5; /* 0x13880 */
const uint16_t cal_138d2 = 5; /* 0x138d2 */
const uint16_t cal_138d4 = 5; /* 0x138d4 */
const uint16_t cal_138d6 = 5; /* 0x138d6 */
const uint16_t cal_14468 = 5; /* 0x14468 */
const uint16_t cal_1446a = 5; /* 0x1446a */
const uint16_t cal_1446c = 5; /* 0x1446c */
const int16_t cal_1449a = 30; /* 0x1449a */
const int16_t cal_1449c = 32767; /* 0x1449c */
const uint16_t cal_1449e = 2500; /* 0x1449e */
const int8_t cal_1464d = 7; /* 0x1464d */

/* ===== GLOBALS USED ===== */
extern short soc_current; /* 0x804b10 [verified] 0.01 A */
extern short soc_temp[7]; /* 0x804b1e [verified] 0.1 degC */
extern short soc_block[7]; /* 0x804b46 [verified] 0.01 V */
extern byte soc_current_zone; /* 0x8057a0 [verified] 1 rest, 2 and 4 discharge, 3 and 5 charge */
extern sbyte full_soc_range_inf; /* 0x808e9d [inferred] */

/* ===== OTHER FUNCTIONS CALLED ===== */
void get_battery_current_filtered(short *param_1,undefined1 *param_2);
void get_temperature_min(short *param_1,undefined1 *param_2);
void get_vehicle_speed(short *param_1,char *param_2);
void get_motor_speed(short *param_1,char *param_2);
int get_undervoltage_limits(short *param_1,short *param_2);
int get_charge_map_at_high_soc(void);
int get_discharge_map_at_low_soc(void);
int get_overvoltage_limits(short *param_1);
void undervoltage_flags(undefined1 *param_1,undefined1 *param_2);
undefined1 block_overvoltage_active(void);
void soc_from_voltage(void);
void FUN_00028be4(void);
void FUN_00028ec8(void);
void FUN_00029184(void);
void FUN_00029468(void);
void soc_low_correction_inf(void);
void FUN_0002a994(void);
void FUN_0002b054(void);
undefined1 soc_detect_from_power_limits(undefined1 *param_1);
void soc_correction_by_zone(void);
void soc_update(void);
void calc_soc_current_zone(void);
bool soc_correction_detect(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3);
undefined1 soc_detect_full_strong_charge_inf(undefined1 *param_1);
undefined1 soc_detect_empty_strong_discharge_inf(undefined1 *param_1,undefined1 *param_2);
undefined1 soc_detect_full_light_charge_inf(undefined1 *param_1);
undefined1 soc_detect_empty_light_discharge_inf(undefined1 *param_1,undefined1 *param_2);
undefined1 soc_detect_full_rest_inf(undefined1 *param_1);
undefined1 soc_detect_empty_rest_inf(undefined1 *param_1,undefined1 *param_2);
int soc_detect_full_overvoltage(void);
void get_soc_current(short *param_1,undefined1 *param_2);
void soc_inputs_10ms(void);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
