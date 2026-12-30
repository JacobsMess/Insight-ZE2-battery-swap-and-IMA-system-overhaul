/* BECM_6_measurements. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: pack_measurements_10ms, block_voltages_receive, sio0_read_frame, block_voltages_decode, block_voltages_plausibility, block_voltages_spread_check, get_block_voltages_raw, filter_block_voltages, pack_voltage_min_max, battery_current_from_adc, battery_current_range_compare, battery_current_diagnosis, filter_battery_current, calc_battery_power, calc_inverter_dc_power, dcdc_power_estimate, read_temperature_sensors, assign_block_temperatures, battery_temperature_min_max */

/* ===== FUNCTIONS ===== */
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

/* ===== CALIBRATION VALUES USED ===== */
const int16_t cal_106b4 = 1500; /* 0x106b4 */
const int16_t cal_106b6 = 0; /* 0x106b6 */
const int16_t cal_dcdc_power_max = 5000; /* 0x106b8 [verified] W */
const int16_t cal_dcdc_power_min = -5000; /* 0x106ba [verified] W */
const uint16_t cal_106bc = 65535; /* 0x106bc */
const uint16_t cal_106be = 65535; /* 0x106be */
const uint16_t cal_106c0 = 3196; /* 0x106c0 */
const uint16_t cal_106c2 = 65535; /* 0x106c2 */
const uint16_t cal_battery_current_filter_gain = 6554; /* 0x10bca [verified] /65536 */
const int16_t cal_10bcc = 0; /* 0x10bcc */
const int16_t cal_10bce = 10; /* 0x10bce */
const int16_t cal_10bd0 = 10; /* 0x10bd0 */
const int16_t cal_10bd2 = 0; /* 0x10bd2 */
const int16_t cal_10bd4 = 250; /* 0x10bd4 */
const int16_t cal_10bd6 = 250; /* 0x10bd6 */
const int16_t cal_10bd8 = 1500; /* 0x10bd8 */
const uint16_t table_block_v_filter_gain[7] = { 65535, 65535, 65535, 65535, 65535, 65535, 65535 }; /* 0x10bda [verified] /65536 */
const int16_t cal_imbalance_offset = 70; /* 0x10c02 [verified] 0.01 V per cell */
const int16_t cal_10c04 = 10500; /* 0x10c04 */
const int16_t cal_10c06 = 0; /* 0x10c06 */
const int16_t cal_10c08 = 1900; /* 0x10c08 */
const int16_t cal_10c0a = 1100; /* 0x10c0a */
const int16_t cal_10c0c = 120; /* 0x10c0c */
const int16_t cal_10c0e = 0; /* 0x10c0e */
const int16_t cal_10c10 = 250; /* 0x10c10 */
const int16_t cal_temp_reference = 250; /* 0x110f4 [verified] 0.1 degC, colder: use the coldest reading, hotter: the hottest */
const uint8_t cal_dcdc_power_method_inf = 0; /* 0x144d2 [inferred] 1 = use the DC-DC current, other = battery power minus inverter power */
const int8_t table_block_to_sensor[7] = { 1, 1, 2, 2, 2, 3, 3 }; /* 0x1461d [verified] temperature sensor (from 1) of each block */
const int8_t cal_block_count_cal = 7; /* 0x14631 [verified] */
const int8_t table_block_to_group[7] = { 0, 0, 1, 1, 1, 2, 2 }; /* 0x14632 [verified] */
const int8_t cal_group_count = 3; /* 0x14646 [verified] */
const uint8_t cal_cells_per_block = 12; /* 0x14647 [verified] */
const int8_t cal_temp_sensor_count = 3; /* 0x14648 [verified] */
const int32_t cal_current_gain_low = 10000; /* 0x14930 [verified] */
const int32_t cal_current_gain_high = 50000; /* 0x14934 [verified] */
const int16_t cal_current_high_range_on = 3600; /* 0x1496a [verified] 0.01 A */
const int16_t cal_current_high_range_off = 3500; /* 0x1496c [verified] 0.01 A */
const int16_t cal_15056 = 200; /* 0x15056 */
const int16_t cal_15058 = 200; /* 0x15058 */
const int16_t cal_current_range_mismatch = 1000; /* 0x1505c [verified] 0.01 A */
const int16_t cal_1510e = 50; /* 0x1510e */
const int16_t cal_15110 = 50; /* 0x15110 */
const int16_t cal_1511a = 300; /* 0x1511a */
const int16_t cal_1511c = 1500; /* 0x1511c */
const uint8_t cal_152d0 = 12; /* 0x152d0 */
const uint8_t cal_152d1 = 12; /* 0x152d1 */

/* ===== GLOBALS USED ===== */
extern byte sio0_rx_a[25]; /* 0x804124 [verified] */
extern byte sio0_rx_b[25]; /* 0x80413d [verified] */
extern short dcdc_current_filt_inf; /* 0x80451c [inferred] 0.01 A */
extern short inverter_dc_power_filt; /* 0x80451e [verified] W */
extern short battery_power_filt2; /* 0x804520 [verified] W */
extern short dcdc_power; /* 0x804526 [verified] W, 0x231 B4-5 */
extern short inverter_dc_power; /* 0x804680 [verified] W */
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
extern short block_v_prev[7]; /* 0x804702 [verified] */
extern ushort block_v_filter_gain[7]; /* 0x80472a [verified] 65535 = no filter */
extern short group_v_spread[6]; /* 0x804752 [verified] 0.01 V */
extern short block_v_max; /* 0x80475e [verified] 0.01 V */
extern short group_v_max[6]; /* 0x804760 [verified] 0.01 V */
extern short block_v_min; /* 0x80476c [verified] 0.01 V */
extern short group_v_min[6]; /* 0x80476e [verified] 0.01 V */
extern short group_spread_limit[6]; /* 0x80477a [verified] 0.01 V: group max / 12 cells - 0.70 V */
extern short adc_battery_current_low; /* 0x807a3e [verified] 0.01 A, low range */
extern short adc_battery_current_high; /* 0x807a40 [verified] 0.01 A, high range */
extern short adc_battery_current; /* 0x807a42 [verified] 0.01 A */
extern ushort block_v_raw[7]; /* 0x807b36 [verified] 0.01 V */
extern sbyte block_count; /* 0x807fed [verified] */
extern byte block_order[20]; /* 0x80800d [verified] */
extern byte block_v_frame[24]; /* 0x808024 [verified] */

/* ===== OTHER FUNCTIONS CALLED ===== */
undefined1 worst_status2(int param_1,int param_2);
void dcdc_power_estimate(void);
int get_dcdc_current_inf(char *param_1);
void dcdc_10ms_inf(void);
void FUN_0001dd14(undefined2 *param_1,undefined1 *param_2);
void calc_inverter_dc_power(void);
void FUN_0001f2f4(short *param_1,undefined1 *param_2);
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
void get_battery_power(short *param_1,undefined1 *param_2);
void pack_measurements_10ms(void);
void FUN_000209bc(void);
void get_inverter_dc_current(short *param_1,char *param_2);
void battery_control_10ms(void);
undefined4 set_interrupt_mask(undefined4 param_1);
void FUN_0004cbd0(undefined2 *param_1,undefined2 *param_2);
undefined1 sio0_read_frame(byte *param_1);
void battery_current_from_adc(void);
void battery_current_diagnosis(void);
void thunk_FUN_0004fca0(int param_1);
byte FUN_0004fcc0(undefined4 param_1,int param_2);
byte FUN_0004ff20(undefined4 param_1,int param_2);
byte battery_current_range_compare(void);
undefined1 FUN_000503dc(void);
undefined1 FUN_00050468(int param_1);
char FUN_00052934(undefined2 param_1,uint param_2);
char FUN_00052bb0(undefined2 param_1,uint param_2);
void sensor_inputs_10ms(void);
undefined1 FUN_00055810(int param_1,int param_2);
void low_pass_in_place(short *value,ushort *rest,int x,int gain);
void get_block_voltages_raw(int param_1,undefined1 *param_2,undefined1 *param_3);
int dtc_active(int param_1);
void set_0x169_battery_power(ushort param_1);
void FUN_00056bc4(undefined1 param_1);
void set_0x231_dcdc_power(ushort param_1);
void set_0x307_temperature(short param_1);
void FUN_00056d08(undefined1 param_1);
void FUN_00056f40(undefined2 *param_1,undefined1 *param_2);
bool FUN_00058050(void);
void block_voltages_receive(void);
void FUN_000581b0(int param_1,int param_2);
void block_voltages_decode(void);
void block_voltages_plausibility(void);
undefined1 block_voltages_spread_check(void);
void FUN_000587b0(void);
void dtc_fail(uint param_1);
void dtc_pass(int param_1);
int mul_div(int a,int b,int c);
void lock_shared_data(void);
void unlock_shared_data(void);
int abs_s16(int x);
int abs_s32(int x);
int sat_s16(int x);
int clamp(int x,int lo,int hi);
int min(int a,int b);
int max(int a,int b);
int low_pass_s16(int old,int *rest,int x,int gain);
