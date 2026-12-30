/* BECM_2_final_limits_0x179_0x169_0x261. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: final_limits_10ms, final_limits, limits_to_can, discharge_limit_final, charge_limit_final, high_soc_forced_discharge_check, get_regen_block_flag, torque_limits_to_can, torque_limits, regen_torque_at_mcm_limit, temperature_fault_power_cap, get_sensor_fault_power_cap, undervoltage_flags, block_overvoltage_active, limit_reason_flags */

/* ===== FUNCTIONS ===== */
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

/* ---- final_limits at 0x1e8d4, called by: final_limits_10ms */
/* [verified]  */

void final_limits(undefined4 param_1)

{
 discharge_limit_final();
 charge_limit_final();
 limits_to_can(param_1);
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

/* ---- get_regen_block_flag at 0x1f0ec, called by: torque_limits */
/* [verified]  */

int get_regen_block_flag(void)

{
 return (int)regen_block;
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

/* ===== CALIBRATION VALUES USED ===== */
/* map_mcm_regen_power at 0x1044c [verified] W, x rpm, y volts x20. Same table as in the motor ECU */
const uint16_t map_mcm_regen_power_x[16] = { 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6300, 6300, 6300, 6300 }; /* 0x1238c */
const int16_t map_mcm_regen_power_y[6] = { 1680, 2234, 2688, 2688, 2688, 2688 }; /* 0x122be */
const int16_t map_mcm_regen_power_z[6][16] = {
    { -5236, -8796, -10063, -10087, -9775, -9689, -9562, -9577, -9571, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 1680 */
    { -5236, -9215, -13590, -13194, -12840, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2234 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
}; /* 0x122ca */
const int16_t cal_hot_sensor_charge_cap = -1200; /* 0x10b5c [verified] W */
const int16_t cal_cold_sensor_charge_cap = -10700; /* 0x10b5e [verified] W */
const int16_t cal_sensor_discharge_cap = 1200; /* 0x10b60 [verified] W */
const int16_t cal_temp_high_cap_on = 550; /* 0x10b62 [verified] 0.1 degC */
const int16_t cal_temp_high_cap_off = 500; /* 0x10b64 [verified] 0.1 degC */
const int16_t cal_temp_low_cap_on = -158; /* 0x10b66 [verified] 0.1 degC */
const int16_t cal_temp_low_cap_off = -158; /* 0x10b68 [verified] 0.1 degC */
const int16_t cal_forced_charge_max = -200; /* 0x10b7c [verified] W */
const int16_t cal_10b7e = 1; /* 0x10b7e */
const int16_t cal_10b80 = 1; /* 0x10b80 */
const int16_t cal_spread_discharge_cap = 2000; /* 0x10b82 [verified] W */
const int16_t cal_10b84 = 2000; /* 0x10b84 */
const int16_t cal_10b86 = 250; /* 0x10b86 */
const int16_t cal_10b88 = 32767; /* 0x10b88 */
const uint16_t cal_10b8a = 1000; /* 0x10b8a */
const uint16_t cal_10b8c = 10; /* 0x10b8c */
const uint16_t cal_10b8e = 10; /* 0x10b8e */
const int16_t cal_forced_discharge_mode_22 = 220; /* 0x10ba2 [verified] W */
const int16_t cal_forced_discharge_other = 400; /* 0x10ba4 [verified] W */
const int16_t cal_10ba6 = 1; /* 0x10ba6 */
const int16_t cal_10ba8 = 1; /* 0x10ba8 */
const int16_t cal_spread_charge_cap = -2000; /* 0x10baa [verified] W */
const int16_t cal_10bac = -2000; /* 0x10bac */
const int16_t cal_spread_charge_cap_from = 150; /* 0x10bae [verified] 0.1 degC */
const int16_t cal_10bb0 = 250; /* 0x10bb0 */
const uint16_t cal_10bb2 = 10; /* 0x10bb2 */
const uint16_t cal_10bb4 = 1000; /* 0x10bb4 */
const uint16_t cal_10bb6 = 10; /* 0x10bb6 */
const int16_t cal_high_soc_delay_inf = 1800; /* 0x10bb8 [inferred] 10 ms counts */
const int16_t cal_10bba = 10; /* 0x10bba */
const int16_t cal_10bbc = 3; /* 0x10bbc */
const int16_t cal_high_soc_drop_end = 1000; /* 0x10bbe [verified] 0.01 % */
const int16_t cal_10bc0 = -500; /* 0x10bc0 */
const int16_t cal_high_soc_start = 7400; /* 0x10bc2 [verified] 0.01 % */
const int16_t cal_high_soc_end = 7000; /* 0x10bc4 [verified] 0.01 % */
const int16_t cal_dis_power_sensor_fault = 0; /* 0x110f0 [verified] W */
const int16_t cal_temp_reference = 250; /* 0x110f4 [verified] 0.1 degC, colder: use the coldest reading, hotter: the hottest */
const int16_t cal_chg_power_sensor_fault = 0; /* 0x11486 [verified] W */
const int16_t cal_flag_soc_low = 4000; /* 0x11ee2 [verified] 0.01 % */
const int16_t cal_flag_soc_high = 7500; /* 0x11ee4 [verified] 0.01 % */
const int16_t cal_11ee6 = 450; /* 0x11ee6 */
const int16_t cal_11ee8 = 400; /* 0x11ee8 */
const int16_t cal_regen_torque_default = -10000; /* 0x1238a [verified] halved by the code */
const int16_t cal_123ac = 680; /* 0x123ac */
const int16_t cal_123ae = 580; /* 0x123ae */
const int16_t cal_torque_max_base = 10000; /* 0x123b0 [verified] halved by the code: +100 Nm */
const int16_t cal_torque_min_base = -10000; /* 0x123b2 [verified] halved by the code: -100 Nm */
const int16_t cal_torque_min_step = 10; /* 0x123b4 [verified] halved by the code: 0.1 Nm per 10 ms */
const int8_t cal_1461b = 1; /* 0x1461b */
const int8_t cal_1461c = 1; /* 0x1461c */

/* ===== GLOBALS USED ===== */
extern short sensor_fault_charge_cap; /* 0x804652 [verified] W */
extern short sensor_fault_discharge_cap; /* 0x804654 [verified] W */
extern short dis_limit_final; /* 0x80465a [verified] W */
extern short dis_target_final; /* 0x80465c [verified] W */
extern short forced_charge_ramp; /* 0x80465e [verified] W */
extern short chg_limit_final; /* 0x804666 [verified] W */
extern short chg_target_final; /* 0x804668 [verified] W */
extern short dis_sustained_final; /* 0x80466a [verified] W */
extern short dis_limit_out; /* 0x80466c [verified] W, 0x179 B2-3 */
extern short dis_target_out; /* 0x80466e [verified] W, 0x169 B4-5 */
extern short chg_limit_out; /* 0x804670 [verified] W, 0x179 B0-1 */
extern short chg_target_out; /* 0x804672 [verified] W, 0x169 B2-3 */
extern short forced_discharge_ramp; /* 0x804674 [verified] W */
extern short torque_max; /* 0x8048fe [verified] 0.02 Nm */
extern short torque_min; /* 0x804900 [verified] 0.02 Nm */
extern short regen_torque_limit_mcm; /* 0x804902 [verified] 0.02 Nm */
extern sbyte sensor_fault_cap_active; /* 0x8056be [verified] */
extern sbyte high_soc_forced_discharge; /* 0x805709 [verified] */
extern sbyte regen_block; /* 0x80570b [verified] the only thing that moves the 0x261 limits off +/-100 Nm */
extern byte pack_undervoltage; /* 0x805764 [verified] 0 no, 1 recovering, 2 yes */
extern byte pack_overvoltage; /* 0x805766 [verified] 0 no, 1 recovering, 2 yes */
extern byte block_imbalance; /* 0x805768 [verified] 0 no, 1 recovering, 2 yes */
extern byte block_overvoltage; /* 0x80576a [verified] 0 no, 1 recovering, 2 yes */
extern byte block_undervoltage; /* 0x80576c [verified] 0 no, 1 recovering, 2 yes */
extern sbyte regen_block_active; /* 0x80578f [verified] */

/* ===== OTHER FUNCTIONS CALLED ===== */
void temperature_sensor_check(void);
void battery_deterioration_limits_inf(void);
void temperature_fault_power_cap(void);
void get_sensor_fault_power_cap(short *param_1,short *param_2,sbyte *param_3);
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
void get_dc_link_voltage(short *param_1,char *param_2);
void get_battery_power_filtered(short *param_1,undefined1 *param_2);
void get_temperatures_slow(short *param_1,short *param_2,undefined1 *param_3);
void get_temperature_spread(short *param_1,undefined1 *param_2);
void get_temperature_max(short *param_1,undefined1 *param_2);
void get_temperature_min(short *param_1,undefined1 *param_2);
void get_block_voltage_max(short *param_1,undefined1 *param_2);
void get_block_voltage_min(short *param_1,undefined1 *param_2);
void get_torque_request(short *param_1,char *param_2);
void get_ima_mode(byte *param_1,char *param_2);
void get_motor_speed(short *param_1,char *param_2);
void limit_reason_flags(void);
int get_sustained_discharge_limit(void);
int get_discharge_limit(void);
int get_discharge_target(void);
int get_charge_limit(void);
int get_charge_target(void);
void undervoltage_flags(undefined1 *param_1,undefined1 *param_2);
undefined1 block_overvoltage_active(void);
void power_limits_10ms(void);
int regen_torque_at_mcm_limit(void);
int torque_limits(short *param_1,undefined2 *param_2);
undefined1 soc_detect_from_power_limits(undefined1 *param_1);
int soc_detect_full_overvoltage(void);
void get_soc(short *param_1,undefined1 *param_2);
void battery_control_10ms(void);
undefined1 FUN_000561bc(void);
void set_0x166_sustained_discharge_limit(ushort param_1);
void set_0x169_charge_target(ushort param_1);
void set_0x169_discharge_target(ushort param_1);
void set_0x179_charge_limit(ushort param_1);
void set_0x179_discharge_limit(ushort param_1);
void set_0x261_torque_max(ushort param_1);
void set_0x261_torque_min(ushort param_1);
void FUN_00056cf0(undefined2 param_1);
int mul_div(int a,int b,int c);
int lookup_2d(map2d *map,int x,int y);
int abs_s32(int x);
int sat_s16(int x);
int sat_0_32767(int x);
int clamp(int x,int lo,int hi);
int min(int a,int b);
int max(int a,int b);
