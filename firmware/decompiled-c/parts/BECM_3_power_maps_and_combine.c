/* BECM_3_power_maps_and_combine. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: power_limits_10ms, discharge_limit_combine, charge_limit_combine, discharge_limit_maps, charge_limit_maps, discharge_limit_undervoltage, charge_limit_overvoltage, discharge_limit_hold_request_inf, discharge_limit_low_block_voltage, get_temperatures_slow */

/* ===== FUNCTIONS ===== */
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

/* ---- get_temperatures_slow at 0x2080c, called by: charge_limit_maps, discharge_limit_maps, limit_reason_flags */
/* [verified] max and min with slow release, used by the power maps */

void get_temperatures_slow(short *param_1,short *param_2,undefined1 *param_3)

{
 *param_1 = battery_temp_max_slow;
 *param_2 = battery_temp_min_slow;
 *param_3 = DAT_0080571c;
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map_dis_cont at 0x102b0 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
const int16_t map_dis_cont_x[16] = { -400, -300, -290, -250, -200, -100, -50, 0, 100, 150, 250, 450, 500, 550, 590, 600 }; /* 0x110f6 */
const int16_t map_dis_cont_y[8] = { 2000, 2200, 2300, 2500, 3000, 3500, 4000, 8000 }; /* 0x11156 */
const int16_t map_dis_cont_z[8][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 2000 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 2200 */
    { 0, 0, 100, 300, 500, 1000, 1300, 1600, 2200, 2600, 3300, 3300, 2200, 1200, 1200, 0 }, /* y = 2300 */
    { 0, 0, 100, 300, 500, 1000, 1300, 1600, 2200, 2600, 3300, 3300, 2200, 1200, 1200, 0 }, /* y = 2500 */
    { 0, 0, 100, 400, 600, 1200, 1700, 2300, 3600, 4300, 5700, 5700, 3400, 1200, 1200, 0 }, /* y = 3000 */
    { 0, 0, 200, 500, 800, 1400, 2200, 3000, 5000, 6100, 8200, 8200, 4700, 1200, 1200, 0 }, /* y = 3500 */
    { 0, 0, 200, 500, 900, 1600, 2600, 3700, 6000, 7200, 9500, 9500, 5350, 1200, 1200, 0 }, /* y = 4000 */
    { 0, 0, 200, 500, 900, 1600, 2600, 3700, 6000, 7200, 9500, 9500, 5350, 1200, 1200, 0 }, /* y = 8000 */
}; /* 0x10df0 */
/* map_dis_2nd at 0x102c4 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
const int16_t map_dis_2nd_x[16] = { -400, -300, -290, -250, -200, -100, -50, 0, 100, 150, 250, 450, 500, 550, 590, 600 }; /* 0x11116 */
const int16_t map_dis_2nd_y[8] = { 2000, 2200, 2300, 2500, 3000, 3500, 4000, 8000 }; /* 0x11166 */
const int16_t map_dis_2nd_z[8][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 2000 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 2200 */
    { 0, 0, 300, 700, 1200, 2000, 2500, 3000, 3800, 4200, 5000, 5000, 3100, 1200, 1200, 0 }, /* y = 2300 */
    { 0, 0, 300, 700, 1200, 2000, 2500, 3000, 3800, 4200, 5000, 5000, 3100, 1200, 1200, 0 }, /* y = 2500 */
    { 0, 0, 400, 900, 1400, 2500, 3200, 3900, 5200, 6000, 7400, 7400, 4300, 1200, 1200, 0 }, /* y = 3000 */
    { 0, 0, 500, 1100, 1600, 3000, 3900, 4800, 6600, 7800, 9900, 9900, 5550, 1200, 1200, 0 }, /* y = 3500 */
    { 0, 0, 700, 1300, 1900, 3600, 4600, 5700, 8100, 9400, 12000, 12000, 6600, 1200, 1200, 0 }, /* y = 4000 */
    { 0, 0, 700, 1300, 1900, 3600, 4600, 5700, 8100, 9400, 12000, 12000, 6600, 1200, 1200, 0 }, /* y = 8000 */
}; /* 0x10ef0 */
/* map_dis_peak at 0x102d8 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
const int16_t map_dis_peak_x[16] = { -400, -300, -290, -250, -200, -100, -50, 0, 100, 150, 250, 450, 500, 550, 590, 600 }; /* 0x11136 */
const int16_t map_dis_peak_y[8] = { 2000, 2200, 2300, 2500, 3000, 3500, 4000, 8000 }; /* 0x11176 */
const int16_t map_dis_peak_z[8][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 2000 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 2200 */
    { 0, 0, 1600, 2200, 2900, 4300, 5000, 5700, 7100, 7800, 9200, 9200, 7900, 6700, 5500, 0 }, /* y = 2300 */
    { 0, 0, 1600, 2200, 2900, 4300, 5000, 5700, 7100, 7800, 9200, 9200, 7900, 6700, 5500, 0 }, /* y = 2500 */
    { 0, 0, 1900, 2500, 3300, 4900, 5600, 6400, 8000, 8800, 10400, 10400, 8500, 6700, 5500, 0 }, /* y = 3000 */
    { 0, 0, 2200, 2900, 3800, 5500, 6300, 7200, 9000, 9900, 11700, 11700, 9200, 6700, 5500, 0 }, /* y = 3500 */
    { 0, 0, 2500, 3300, 4300, 6100, 7000, 8000, 10000, 11000, 13000, 13000, 9800, 6700, 5500, 0 }, /* y = 4000 */
    { 0, 0, 2500, 3300, 4300, 6100, 7000, 8000, 10000, 11000, 13000, 13000, 9800, 6700, 5500, 0 }, /* y = 8000 */
}; /* 0x10ff0 */
/* map_chg_cont at 0x102ec [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
const int16_t map_chg_cont_x[16] = { -400, -300, -290, -250, -200, -150, -100, 0, 150, 250, 400, 450, 500, 540, 550, 600 }; /* 0x1148a */
const int16_t map_chg_cont_y[8] = { 2300, 2500, 4000, 6500, 7000, 7500, 7900, 8000 }; /* 0x114ea */
const int16_t map_chg_cont_z[8][16] = {
    { 0, 0, -500, -800, -1200, -1600, -2100, -3400, -5400, -8700, -8700, -8700, -1200, -1200, 0, 0 }, /* y = 2300 */
    { 0, 0, -500, -800, -1200, -1600, -2100, -3400, -5400, -8700, -8700, -8700, -1200, -1200, 0, 0 }, /* y = 2500 */
    { 0, 0, -500, -800, -1200, -1600, -2100, -3400, -5400, -8700, -8700, -8700, -1200, -1200, 0, 0 }, /* y = 4000 */
    { 0, 0, -500, -800, -1200, -1600, -2100, -3400, -5400, -8700, -8700, -8700, -1200, -1200, 0, 0 }, /* y = 6500 */
    { 0, 0, -500, -800, -1200, -1600, -2100, -3400, -5400, -8700, -8700, -8700, -1200, -1200, 0, 0 }, /* y = 7000 */
    { 0, 0, -500, -800, -1200, -1600, -2100, -3400, -5400, -8000, -8000, -8000, -1200, -1200, 0, 0 }, /* y = 7500 */
    { 0, 0, 0, -400, -600, -800, -1000, -1700, -2700, -4000, -4000, -4000, 0, 0, 0, 0 }, /* y = 7900 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 8000 */
}; /* 0x11186 */
/* map_chg_2nd at 0x10300 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
const int16_t map_chg_2nd_x[16] = { -400, -300, -290, -250, -200, -150, -100, 0, 150, 250, 400, 450, 500, 540, 550, 600 }; /* 0x114aa */
const int16_t map_chg_2nd_y[8] = { 2300, 2500, 4000, 6500, 7000, 7500, 7900, 8000 }; /* 0x114fa */
const int16_t map_chg_2nd_z[8][16] = {
    { 0, 0, -600, -1000, -1400, -1800, -2400, -4100, -6700, -10000, -10000, -10000, -1200, -1200, 0, 0 }, /* y = 2300 */
    { 0, 0, -600, -1000, -1400, -1800, -2400, -4100, -6700, -10000, -10000, -10000, -1200, -1200, 0, 0 }, /* y = 2500 */
    { 0, 0, -600, -1000, -1400, -1800, -2400, -4100, -6700, -10000, -10000, -10000, -1200, -1200, 0, 0 }, /* y = 4000 */
    { 0, 0, -600, -1000, -1400, -1800, -2400, -4100, -6700, -10000, -10000, -10000, -1200, -1200, 0, 0 }, /* y = 6500 */
    { 0, 0, -600, -1000, -1400, -1800, -2400, -4100, -6700, -10000, -10000, -10000, -1200, -1200, 0, 0 }, /* y = 7000 */
    { 0, 0, -600, -1000, -1400, -1800, -2400, -4100, -6700, -9100, -9100, -9100, -1200, -1200, 0, 0 }, /* y = 7500 */
    { 0, 0, 0, -500, -700, -900, -1200, -2000, -3800, -4500, -4500, -4500, 0, 0, 0, 0 }, /* y = 7900 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 8000 */
}; /* 0x11286 */
/* map_chg_peak at 0x10314 [verified] W, x temperature 0.1 degC, y SOC 0.01 % */
const int16_t map_chg_peak_x[16] = { -400, -300, -290, -250, -200, -150, -100, 0, 150, 250, 400, 450, 500, 540, 550, 600 }; /* 0x114ca */
const int16_t map_chg_peak_y[8] = { 2300, 2500, 4000, 6500, 7000, 7500, 7900, 8000 }; /* 0x1150a */
const int16_t map_chg_peak_z[8][16] = {
    { 0, 0, -700, -1200, -1600, -2000, -2700, -4400, -7400, -10700, -10700, -10700, -1200, -1200, 0, 0 }, /* y = 2300 */
    { 0, 0, -700, -1200, -1600, -2000, -2700, -4400, -7400, -10700, -10700, -10700, -1200, -1200, 0, 0 }, /* y = 2500 */
    { 0, 0, -700, -1200, -1600, -2000, -2700, -4400, -7400, -10700, -10700, -10700, -1200, -1200, 0, 0 }, /* y = 4000 */
    { 0, 0, -700, -1200, -1600, -2000, -2700, -4400, -7400, -10700, -10700, -10700, -1200, -1200, 0, 0 }, /* y = 6500 */
    { 0, 0, -700, -1200, -1600, -2000, -2700, -4400, -7400, -10700, -10700, -10700, -1200, -1200, 0, 0 }, /* y = 7000 */
    { 0, 0, -700, -1200, -1600, -2000, -2700, -4400, -7400, -10100, -10100, -10100, -1200, -1200, 0, 0 }, /* y = 7500 */
    { 0, 0, 0, -600, -800, -1000, -1300, -2200, -3700, -5000, -5000, -5000, 0, 0, 0, 0 }, /* y = 7900 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 8000 */
}; /* 0x11386 */
/* map_low_block_v_share at 0x103f0 [verified] /32768 */
const uint16_t map_low_block_v_share_x[8] = { 0, 100, 200, 300, 400, 500, 600, 700 }; /* 0x12134 */
const uint16_t map_low_block_v_share_y[8] = { 0, 16384, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x12144 */
/* map_low_block_v_threshold at 0x103fc [verified] 0.01 V, all zero = off */
const int16_t map_low_block_v_threshold_x[16] = { -400, -300, -200, -100, 0, 100, 249, 250, 300, 350, 400, 450, 451, 550, 600, 800 }; /* 0x120ec */
const int16_t map_low_block_v_threshold_y[16] = { -3000, 0, 94, 187, 416, 785, 1374, 2551, 3179, 3550, 3894, 4240, 4589, 4947, 5315, 18000 }; /* 0x1210c */
const int16_t map_low_block_v_threshold_z[16][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = -3000 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 0 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 94 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 187 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 416 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 785 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 1374 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 2551 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 3179 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 3550 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 3894 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 4240 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 4589 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 4947 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 5315 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 18000 */
}; /* 0x11eec */
const int16_t cal_dis_power_sensor_fault = 0; /* 0x110f0 [verified] W */
const int16_t cal_temp_reference = 250; /* 0x110f4 [verified] 0.1 degC, colder: use the coldest reading, hotter: the hottest */
const int16_t cal_chg_power_sensor_fault = 0; /* 0x11486 [verified] W */
const int16_t cal_discharge_hold_count_max_inf = 3; /* 0x11c80 [inferred] */
const int16_t cal_11c82 = 300; /* 0x11c82 */
const int16_t cal_11e9c = 20; /* 0x11e9c */
const int16_t cal_11e9e = 15; /* 0x11e9e */
const int16_t cal_11ea0 = 5; /* 0x11ea0 */
const int16_t cal_11ea2 = 0; /* 0x11ea2 */
const int16_t cal_11eea = -500; /* 0x11eea */
const uint16_t cal_1212c = 1000; /* 0x1212c */
const uint16_t cal_1212e = 50; /* 0x1212e */
const uint16_t cal_12130 = 10; /* 0x12130 */
const uint16_t cal_12132 = 16384; /* 0x12132 */
const int16_t cal_12278 = 0; /* 0x12278 */
const int16_t cal_122b0 = 0; /* 0x122b0 */
const int16_t cal_soc_full_mark = 7500; /* 0x12cde [verified] 0.01 %, SOC is set to this when the battery is detected full */
const int16_t cal_soc_empty_mark = 2500; /* 0x12ce0 [verified] 0.01 %, SOC is set to this when the battery is detected empty */

/* ===== GLOBALS USED ===== */
extern short battery_temp_max_slow; /* 0x8046d4 [verified] 0.1 degC */
extern short battery_temp_min_slow; /* 0x8046d8 [verified] 0.1 degC */
extern short dis_map_cont; /* 0x8047da [verified] W, continuous */
extern short dis_map_2nd; /* 0x8047dc [verified] W */
extern short dis_map_peak; /* 0x8047de [verified] W */
extern short dis_heat_cont; /* 0x8047e2 [verified] W, after the overheat reduction */
extern short chg_map_cont; /* 0x8047f6 [verified] W, negative */
extern short chg_map_2nd; /* 0x8047f8 [verified] W */
extern short chg_map_peak; /* 0x8047fa [verified] W */
extern short dis_map_at_25pct_soc; /* 0x804812 [verified] W */
extern short chg_map_at_75pct_soc; /* 0x804814 [verified] W */
extern short dis_lim_pack_v; /* 0x80481e [verified] W */
extern short chg_lim_pack_v; /* 0x80482a [verified] W */
extern short dis_lim_imbalance; /* 0x804834 [verified] W */
extern short chg_lim_block_v; /* 0x80483e [verified] W */
extern short dis_lim_block_v; /* 0x804848 [verified] W */
extern short dis_timer_limit; /* 0x80485a [verified] W, peak to continuous */
extern short dis_timer_limit_unheated; /* 0x80485c [verified] W */
extern short dis_timer_limit_low_v; /* 0x80485e [verified] W */
extern short dis_lim_undervoltage; /* 0x804860 [verified] W, lowest of the three */
extern short dis_sustained; /* 0x804864 [verified] W, sent in 0x166 B1-2 */
extern short dis_limit_pre; /* 0x804866 [verified] W */
extern short dis_target_pre; /* 0x804868 [verified] W */
extern short chg_timer_limit; /* 0x804874 [verified] W */
extern short chg_timer_limit_unheated; /* 0x80488c [verified] W */
extern short chg_lim_overvoltage; /* 0x80488e [verified] W */
extern short chg_limit_pre; /* 0x804890 [verified] W */
extern short chg_target_pre; /* 0x804892 [verified] W */
extern byte battery_heat_level; /* 0x80575f [verified] 0 normal, 1 hold, 2 reduce */

/* ===== OTHER FUNCTIONS CALLED ===== */
void get_battery_current_filtered(short *param_1,undefined1 *param_2);
void get_battery_power_filtered(short *param_1,undefined1 *param_2);
void get_temperatures_slow(short *param_1,short *param_2,undefined1 *param_3);
void get_temperature_min(short *param_1,undefined1 *param_2);
void get_block_voltage_min(short *param_1,undefined1 *param_2);
int FUN_00020c68(void);
void get_torque_request(short *param_1,char *param_2);
void get_vehicle_speed(short *param_1,char *param_2);
void discharge_limit_overheat(void);
void charge_limit_overheat(void);
void discharge_limit_maps(void);
void charge_limit_maps(void);
void discharge_limit_pack_undervoltage(void);
void charge_limit_pack_overvoltage(void);
void discharge_limit_block_imbalance(void);
void charge_limit_block_overvoltage(void);
void discharge_limit_block_undervoltage(void);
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
void power_limits_10ms(void);
void get_soc(short *param_1,undefined1 *param_2);
void battery_control_10ms(void);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int sat_s16(int x);
int sat_0_32767(int x);
int clamp(int x,int lo,int hi);
int min(int a,int b);
int max(int a,int b);
