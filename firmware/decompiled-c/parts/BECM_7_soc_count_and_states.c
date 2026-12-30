/* BECM_7_soc_count_and_states. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: soc_1s, soc_update, soc_inputs_10ms, soc_filter_current, soc_count_and_clamp, soc_coulomb_count, soc_state_0_to_2, soc_state_3_and_4, soc_state_5_to_7, soc_state_8_and_9, soc_preset_by_command, soc_rescale_for_display */

/* ===== FUNCTIONS ===== */
/* ---- soc_1s at 0x30208, called by: battery_control_1s */
/* [verified]  */

void soc_1s(void)

{
 soc_update();
 soc_rescale_for_display();
 soc_range_learn_condition_inf();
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

/* ===== CALIBRATION VALUES USED ===== */
/* map_charge_efficiency at 0x104a0 [verified] 0.01 %, x temperature 0.1 degC, y SOC 0.01 % */
const int16_t map_charge_efficiency_x[8] = { -400, -300, -200, 0, 250, 400, 450, 600 }; /* 0x1295c */
const int16_t map_charge_efficiency_y[8] = { 0, 1000, 2500, 5000, 7500, 8000, 8500, 10000 }; /* 0x1296c */
const int16_t map_charge_efficiency_z[8][8] = {
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 0 */
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 1000 */
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 2500 */
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 5000 */
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 7500 */
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 8000 */
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 8500 */
    { 9800, 9800, 9800, 9800, 9800, 9800, 9800, 9800 }, /* y = 10000 */
}; /* 0x128d0 */
/* map_charge_efficiency_alt at 0x104b8 [verified] 0.01 % over SOC 0.01 % */
const int16_t map_charge_efficiency_alt_x[8] = { 0, 4500, 4510, 5000, 5010, 5500, 5510, 10000 }; /* 0x1298c */
const int16_t map_charge_efficiency_alt_y[8] = { 9800, 9800, 8000, 8000, 650, 650, 5500, 5500 }; /* 0x1297c */
/* map1d_104c4 at 0x104c4 */
const int16_t map1d_104c4_x[8] = { 0, 1000, 2000, 3000, 5000, 10000, 20000, 25000 }; /* 0x129ac */
const int16_t map1d_104c4_y[8] = { 93, 93, 93, 93, 93, 93, 93, 93 }; /* 0x1299c */
const int32_t cal_soc_capacity = 1170000; /* 0x104b4 [verified] 0.01 A s for 100 % SOC (11700 A s = 3.25 Ah) */
const int16_t cal_128c2 = 200; /* 0x128c2 */
const uint16_t cal_128c6 = 655; /* 0x128c6 */
const int16_t cal_soc_window_max_release = 6500; /* 0x12950 [verified] 0.01 % */
const int16_t cal_soc_window_max = 7200; /* 0x12952 [verified] 0.01 %, count stops here until the battery was seen full */
const int16_t cal_soc_window_min = 2800; /* 0x12954 [verified] 0.01 %, count stops here until the battery was seen empty */
const int16_t cal_soc_window_min_release = 3500; /* 0x12956 [verified] 0.01 % */
const int16_t cal_soc_max = 10000; /* 0x12958 [verified] 0.01 % */
const int16_t cal_soc_min = 0; /* 0x1295a [verified] 0.01 % */
const int16_t cal_129bc = 12500; /* 0x129bc */
const int16_t cal_129be = 7300; /* 0x129be */
const int16_t cal_129c0 = 4000; /* 0x129c0 */
const int16_t cal_129c2 = 4000; /* 0x129c2 */
const int16_t cal_usable_soc_width_max_inf = 7500; /* 0x12ccc [inferred] 0.01 % */
const int16_t cal_12cce = -32768; /* 0x12cce */
const int16_t cal_12cd0 = -32768; /* 0x12cd0 */
const int16_t cal_12cd2 = -32768; /* 0x12cd2 */
const int16_t cal_soc_preset_a = 7500; /* 0x12cd4 [verified] service command */
const int16_t cal_soc_preset_b = 2500; /* 0x12cd6 [verified] service command */
const int16_t cal_soc_preset_c = 5000; /* 0x12cd8 [verified] service command */
const int16_t cal_soc_initial = 2400; /* 0x12cdc [verified] 0.01 % */
const int16_t cal_soc_full_mark = 7500; /* 0x12cde [verified] 0.01 %, SOC is set to this when the battery is detected full */
const int16_t cal_soc_empty_mark = 2500; /* 0x12ce0 [verified] 0.01 %, SOC is set to this when the battery is detected empty */
const int8_t cal_1464b = 1; /* 0x1464b */
const int8_t cal_1464c = 0; /* 0x1464c */
const int8_t cal_14651 = 1; /* 0x14651 */
const int8_t cal_14652 = 0; /* 0x14652 */
const int8_t cal_14653 = 0; /* 0x14653 */
const int8_t cal_14654 = 0; /* 0x14654 */
const int8_t cal_14655 = 1; /* 0x14655 */
const int8_t cal_14656 = 0; /* 0x14656 */
const uint8_t cal_14657 = 0; /* 0x14657 */
const uint8_t cal_14658 = 0; /* 0x14658 */
const uint8_t cal_14659 = 0; /* 0x14659 */
const uint8_t cal_1465a = 0; /* 0x1465a */
const uint8_t cal_1465b = 0; /* 0x1465b */
const uint8_t cal_1465c = 0; /* 0x1465c */
const int8_t cal_1465d = 0; /* 0x1465d */
const int8_t cal_1465e = 1; /* 0x1465e */
const uint8_t cal_1465f = 0; /* 0x1465f */
const uint8_t cal_14660 = 0; /* 0x14660 */
const int8_t cal_14661 = 1; /* 0x14661 */
const uint8_t cal_152e5 = 4; /* 0x152e5 */
const uint8_t cal_152e7 = 1; /* 0x152e7 */
const uint8_t cal_152e8 = 2; /* 0x152e8 */

/* ===== GLOBALS USED ===== */
extern short soc_current; /* 0x804b10 [verified] 0.01 A */
extern short charge_efficiency; /* 0x804b1a [verified] 0.01 % */
extern sbyte soc_corrected_at_full_inf; /* 0x80579f [inferred] */
extern sbyte soc_corrected_at_empty_inf; /* 0x8057a3 [inferred] */
extern sbyte soc_detected_full; /* 0x8057e8 [verified] */
extern sbyte soc_detected_full_power; /* 0x8057ea [verified] */
extern sbyte soc_detected_full_overvoltage; /* 0x8057eb [verified] */
extern sbyte soc_detected_empty; /* 0x8057ec [verified] */
extern sbyte soc_detected_empty_power; /* 0x8057ee [verified] */
extern int charge_since_correction; /* 0x808d88 [verified] 0.01 A s */
extern int soc_charge; /* 0x808d90 [verified] 0.01 A s, 1170000 = 100 % */
extern short usable_soc_width_inf; /* 0x808dde [inferred] 0.01 % */
extern short soc_since_correction; /* 0x808de0 [verified] 0.01 % */
extern short soc; /* 0x808de6 [verified] 0.01 % */
extern short usable_soc_width_out; /* 0x808e20 [verified] 0.01 %, 0x307 B0 */
extern short soc_display; /* 0x808e22 [verified] 0.01 %, 0x307 B2-3 */
extern sbyte full_soc_range_inf; /* 0x808e9d [inferred] */
extern byte soc_state; /* 0x808e9e [verified] 0 to 9 */
extern sbyte soc_above_window_ok_inf; /* 0x808e9f [inferred] */
extern sbyte soc_below_window_ok_inf; /* 0x808ea0 [inferred] */

/* ===== OTHER FUNCTIONS CALLED ===== */
void get_battery_current_filtered(short *param_1,undefined1 *param_2);
void get_block_temperatures(int param_1,undefined1 *param_2);
void get_temperature_max(short *param_1,undefined1 *param_2);
void get_block_voltages(int param_1,undefined1 *param_2);
int FUN_00020c68(void);
int FUN_00027c98(void);
void soc_filter_current(void);
void FUN_000282d0(void);
int soc_count_and_clamp(int *param_1,short *param_2,int *param_3,undefined2 *param_4,undefined4 *param_5,undefined2 *param_6,sbyte *param_7,sbyte *param_8);
int soc_coulomb_count(int *param_1,undefined2 *param_2,int *param_3,undefined2 *param_4,int *param_5,ushort *param_6);
void FUN_00029724(void);
void FUN_000298dc(void);
void FUN_00029ae4(void);
void FUN_0002a134(void);
int FUN_0002a34c(void);
int FUN_0002a3f4(undefined1 *param_1,undefined1 *param_2);
void FUN_0002a54c(void);
void FUN_0002a620(void);
void full_soc_range_allowed_inf(void);
void soc_range_learn_condition_inf(void);
undefined1 soc_detect_from_power_limits(undefined1 *param_1);
void soc_rescale_for_display(void);
byte soc_preset_by_command(byte *param_1,short *param_2,int *param_3,sbyte *param_4,sbyte *param_5);
void soc_update(void);
byte soc_state_8_and_9(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,undefined1 *param_8,char *param_9,char *param_10,undefined1 *param_11);
byte soc_state_0_to_2(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,char *param_8,short *param_9);
byte soc_state_5_to_7(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,undefined1 *param_8,undefined1 *param_9,undefined1 *param_10,short *param_11,char *param_12);
byte soc_state_3_and_4(short *param_1,int *param_2,sbyte *param_3,sbyte *param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,char *param_8,short *param_9);
bool soc_correction_detect(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3);
bool soc_correction_age_inf(undefined1 *param_1,undefined1 *param_2,undefined1 *param_3);
int soc_detect_full_overvoltage(void);
void soc_inputs_10ms(void);
void soc_1s(void);
void battery_control_10ms(void);
void battery_control_1s(void);
void low_pass_in_place(short *value,ushort *rest,int x,int gain);
undefined1 FUN_000564b4(void);
void set_0x231_soc(short param_1);
void FUN_00056cb4(undefined1 param_1);
void FUN_00056ccc(undefined1 param_1);
void set_0x307_usable_soc_width(short param_1);
void set_0x307_soc(ushort param_1);
int mul_div(int a,int b,int c);
int add_sat_s32(int a,int b);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
uint sat_u16(int x);
int sat_s16(int x);
int clamp(int x,int lo,int hi);
int min(int a,int b);
