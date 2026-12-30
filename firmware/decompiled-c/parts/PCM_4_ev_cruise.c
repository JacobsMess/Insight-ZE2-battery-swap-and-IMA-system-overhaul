/* PCM_4_ev_cruise. From 37805-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: ev_fuel_cut_master_permit, ev_fault_inhibit, ev_budget_to_load_and_compare, cylinder_idle_transition, cylinder_idle_sequencer, cylinder_idle_time_limit, valve_pause_permit */

/* ===== FUNCTIONS ===== */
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

/* ===== CALIBRATION VALUES USED ===== */
/* map1d_0de5c at 0x0de5c */
const int16_t map1d_0de5c_x[5] = { -400, -200, -100, 0, 1000 }; /* 0x0de44 */
const uint16_t map1d_0de5c_y[5] = { 0, 0, 0, 0, 0 }; /* 0x0de4e */
/* map1d_0dea0 at 0x0dea0 */
const int16_t map1d_0dea0_x[2] = { 760, 1050 }; /* 0x0de9c */
const int16_t map1d_0dea0_y[2] = { 900, 2000 }; /* 0x0de92 */
/* map1d_0e120 at 0x0e120 */
const int16_t map1d_0e120_x[5] = { 900, 1200, 1500, 2000, 3200 }; /* 0x0e10a */
const int8_t map1d_0e120_y[5] = { 24, 24, 24, 24, 24 }; /* 0x0e0fe */
/* map1d_0e12c at 0x0e12c */
const int16_t map1d_0e12c_x[5] = { 900, 1200, 1500, 2000, 3200 }; /* 0x0e114 */
const int8_t map1d_0e12c_y[5] = { 42, 42, 42, 42, 42 }; /* 0x0e103 */
/* map1d_0e158 at 0x0e158 */
const int16_t map1d_0e158_x[5] = { 800, 1000, 1200, 1500, 3000 }; /* 0x0e142 */
const int8_t map1d_0e158_y[5] = { 48, 61, 73, 85, 127 }; /* 0x0e138 */
/* map1d_0e164 at 0x0e164 */
const int16_t map1d_0e164_x[5] = { 900, 1200, 1500, 2000, 3200 }; /* 0x0e14c */
const int8_t map1d_0e164_y[5] = { 13, 13, 13, 13, 13 }; /* 0x0e13d */
/* map2d_0ed18 at 0x0ed18 */
const int16_t map2d_0ed18_x[10] = { 1, 200, 600, 1000, 1400, 1800, 2200, 2600, 3000, 16660 }; /* 0x0ece2 */
const int16_t map2d_0ed18_y[5] = { 1, 400, 800, 2000, 3000 }; /* 0x0ed00 */
const int16_t map2d_0ed18_z[5][10] = {
    { 0, 200, 600, 1000, 1400, 1800, 2200, 2600, 3000, 16660 }, /* y = 1 */
    { 400, 577, 909, 1253, 1616, 1988, 2365, 2747, 3122, 16660 }, /* y = 400 */
    { 800, 945, 1221, 1524, 1852, 2198, 2550, 2912, 3266, 16660 }, /* y = 800 */
    { 2000, 2086, 2271, 2483, 2727, 2991, 3259, 3551, 3857, 16660 }, /* y = 2000 */
    { 3000, 3061, 3192, 3348, 3535, 3745, 3975, 4200, 4476, 16660 }, /* y = 3000 */
}; /* 0x0ec74 */
/* map1d_1937c at 0x1937c */
const int16_t map1d_1937c_x[16] = { 50, 179, 304, 703, 1233, 2047, 2779, 3603, 4023, 4388, 4600, 4720, 4840, 4865, 4865, 4865 }; /* 0x1a8be */
const int16_t map1d_1937c_y[16] = { 0, 134, 340, 480, 680, 840, 1140, 1540, 1920, 2360, 3000, 16660, 30320, 32600, 32600, 32600 }; /* 0x1a1ca */
/* map1d_19460 at 0x19460 */
const int16_t map1d_19460_x[16] = { -1783, -264, 314, 967, 1901, 2779, 3677, 4111, 4517, 4771, 4870, 4968, 5066, 5164, 5235, 5235 }; /* 0x1aa3e */
const int16_t map1d_19460_y[16] = { 0, 2280, 2900, 3580, 4420, 5260, 6440, 7420, 9140, 12600, 16660, 20720, 24780, 28840, 32600, 32600 }; /* 0x1a34a */
const int16_t cal_0de08 = 40; /* 0x0de08 */
const int16_t cal_0de0a = 30; /* 0x0de0a */
const int16_t cal_0de0c = 50; /* 0x0de0c */
const int16_t cal_0de0e = 0; /* 0x0de0e */
const int16_t cal_0de10 = 4500; /* 0x0de10 */
const int16_t cal_0de12 = 4300; /* 0x0de12 */
const int16_t cal_0de14 = 6000; /* 0x0de14 */
const int16_t cal_0de16 = 2000; /* 0x0de16 */
const int16_t cal_0de18 = 130; /* 0x0de18 */
const int16_t cal_0de1a = 125; /* 0x0de1a */
const int16_t cal_0de1c = 32; /* 0x0de1c */
const int16_t cal_0de1e = 16; /* 0x0de1e */
const int16_t cal_0de20 = 400; /* 0x0de20 */
const int16_t cal_0de22 = 500; /* 0x0de22 */
const int16_t cal_0de24 = 1137; /* 0x0de24 */
const int16_t cal_0de26 = 1092; /* 0x0de26 */
const int16_t cal_0de28 = -32768; /* 0x0de28 */
const int16_t cal_0de2a = -32768; /* 0x0de2a */
const int16_t cal_0de2c = 0; /* 0x0de2c */
const int16_t cal_0de2e = 0; /* 0x0de2e */
const int16_t cal_0de30 = 550; /* 0x0de30 */
const int16_t cal_0de32 = 450; /* 0x0de32 */
const int16_t cal_0de34 = 500; /* 0x0de34 */
const int16_t cal_0de36 = 32767; /* 0x0de36 */
const int16_t cal_0de38 = 0; /* 0x0de38 */
const int16_t cal_ev_idle_control_ticks = 400; /* 0x0de3a [verified] */
const int16_t cal_ev_rpm_max_enter = 3200; /* 0x0de3c [verified] */
const int16_t cal_ev_rpm_max_stay = 3000; /* 0x0de3e [verified] */
const int16_t cal_ev_baro_min_inf = 4390; /* 0x0de40 [inferred] 0.1 mmHg */
const int16_t cal_ev_coolant_min_inf = 600; /* 0x0de42 [inferred] 0.1 C */
const int16_t cal_0de58 = -1; /* 0x0de58 */
const int16_t cal_ev_rpm_floor[12] = { 1600, 1200, 1000, 950, 1100, 1050, 50, 50, 100, 100, 100, 100 }; /* 0x0de78 [verified] rpm, then offsets */
const int16_t cal_0de90 = 100; /* 0x0de90 */
const int16_t cal_ev_intake_pressure = 98; /* 0x0de96 [verified] */
const int16_t cal_0de98 = 20; /* 0x0de98 */
const int16_t cal_0de9a = 50; /* 0x0de9a */
const int16_t cal_ev_catalyst_enter_inf = 3000; /* 0x0deac [inferred] 0.1 C */
const int16_t cal_ev_catalyst_stay_inf = 2500; /* 0x0deae [inferred] 0.1 C */
const int16_t cal_ev_entry_delay_ticks = 45; /* 0x0deb0 [verified] */
const int16_t cal_ev_reentry_lockout_ticks = 100; /* 0x0deb2 [verified] */
const int16_t cal_cyl_idle_limit_ticks = 480; /* 0x0ded8 [verified] */
const int16_t cal_cyl_idle_clear_below = 1; /* 0x0deda [verified] */
const int16_t cal_cyl_idle_decrement = 8; /* 0x0dedc [verified] */
const int16_t cal_cyl_idle_increment = 1; /* 0x0dede [verified] */
const int16_t cal_0e0f0 = 30; /* 0x0e0f0 */
const int16_t cal_0e0f2 = -4600; /* 0x0e0f2 */
const int16_t cal_0e0f4 = 0; /* 0x0e0f4 */
const int8_t cal_0e0f6 = 1; /* 0x0e0f6 */
const int16_t cal_0e0f8 = 70; /* 0x0e0f8 */
const int16_t cal_0e0fa = 30; /* 0x0e0fa */
const int16_t cal_0e0fc = 30; /* 0x0e0fc */
const int8_t cal_0e108 = 30; /* 0x0e108 */
const int16_t cal_0e2e2 = -50; /* 0x0e2e2 */
const int16_t cal_0e2e4 = -100; /* 0x0e2e4 */
const int16_t cal_0e2e6 = 655; /* 0x0e2e6 */
const int16_t cal_0e2e8 = 1311; /* 0x0e2e8 */
const int16_t cal_0e326 = 3000; /* 0x0e326 */
const int16_t cal_0e328 = 5; /* 0x0e328 */
const int16_t cal_0e32a = 255; /* 0x0e32a */
const int16_t cal_0e32c = 120; /* 0x0e32c */
const int16_t cal_0e32e = 120; /* 0x0e32e */
const int16_t cal_0e330 = 10; /* 0x0e330 */
const int16_t cal_0e332 = 900; /* 0x0e332 */
const int16_t cal_0e334 = 950; /* 0x0e334 */
const int16_t cal_0e336 = 950; /* 0x0e336 */
const int16_t cal_0e338 = 900; /* 0x0e338 */
const int16_t cal_0e33a = 2662; /* 0x0e33a */
const int16_t cal_0e33c = 100; /* 0x0e33c */
const int16_t cal_0e33e = 102; /* 0x0e33e */
const int16_t cal_0e340 = 30; /* 0x0e340 */
const int16_t cal_0e342 = 20; /* 0x0e342 */
const int16_t cal_0e344 = 860; /* 0x0e344 */
const int16_t cal_0e346 = 1000; /* 0x0e346 */
const int16_t cal_0e348 = 970; /* 0x0e348 */
const int16_t cal_0e34a = 830; /* 0x0e34a */
const int16_t cal_0e40a = 16384; /* 0x0e40a */
const int16_t cal_15cf0 = 690; /* 0x15cf0 */
const int16_t cal_16036 = 1200; /* 0x16036 */
const int16_t cal_18740 = 15; /* 0x18740 */
const int16_t cal_18742 = 5; /* 0x18742 */
const int16_t cal_ev_exit_hysteresis_torque = 500; /* 0x19378 [verified] 0.02 Nm = 10 Nm */
const int16_t cal_1937a = 32767; /* 0x1937a */
const int16_t cal_19e6c = 0; /* 0x19e6c */
const int16_t cal_19e6e = 500; /* 0x19e6e */
const int16_t cal_19e70 = 700; /* 0x19e70 */
const int16_t cal_19e94 = 6300; /* 0x19e94 */

/* ===== GLOBALS USED ===== */
extern void * ev_fault_flag_list[43]; /* 0x2160c [verified] 43 pointers to fault flags */
extern void * torque_to_load_map_list_inf[20]; /* 0x240c8 [inferred] 20 rpm-banded torque to load tables */
extern short baro_pressure_inf; /* 0xffff45ba [inferred] 0.1 mmHg */
extern short coolant_temp_inf; /* 0xffff45f2 [inferred] 0.1 C */
extern short engine_rpm; /* 0xffff4832 [verified] crank speed */
extern short vehicle_speed; /* 0xffff48b0 [verified] km/h */
extern short intake_minus_baro_inf; /* 0xffff48ba [inferred] */
extern short catalyst_temp_inf; /* 0xffff4b52 [inferred] 0.1 C */
extern short map_minus_baro; /* 0xffff4bc0 [verified] 45C8 - 45BA, intake vacuum */
extern short ev_entry_delay_inf; /* 0xffff4c24 [inferred] */
extern short cylinder_idle_counter; /* 0xffff4c34 [verified] time limit counter, limit cal 0xDED8 */
extern short idle_control_load_inf; /* 0xffff4ce0 [inferred] */
extern short driver_load_request_value; /* 0xffff4d1e [verified] compared with the EV budget load 5830 */
extern short idle_target_rpm_a_inf; /* 0xffff4d92 [inferred] */
extern short idle_target_rpm_b_inf; /* 0xffff4d96 [inferred] */
extern short ev_exit_load; /* 0xffff5830 [verified] driver load above this ends EV */
extern short ev_exit_load_hysteresis; /* 0xffff5832 [verified] */
extern short pedal_blend_threshold_inf; /* 0xffff58a2 [inferred] */
extern short engine_friction_torque_inf; /* 0xffff58d8 [inferred] from table 0x1AE3C */
extern short torque_request_drive; /* 0xffff592c [verified] used in mode 0x40, 0.02 Nm */
extern short ev_torque_budget; /* 0xffff598a [verified] min(598C, 594C) */
extern byte ev_permit_unknown_6bca; /* 0xffff6bca [verified] required by the EV permit; no writer found, meaning unknown */
extern byte vsa_status; /* 0xffff6cd3 [verified] 0x1AA B2 bits 1:0; EV needs 1 */
extern byte cvt_range_flag; /* 0xffff6d46 [verified] 0x13D B4 b5, probably D range */
extern byte ev_test_mode_inf; /* 0xffff70f4 [inferred] */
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
extern byte fuel_cut_state_changed; /* 0xffff714e [verified] 0x173 D1 bit 6 */
extern byte fuel_cut_transition; /* 0xffff714f [verified] 4 = entering, 0x40 = leaving */
extern byte cylinder_transition_pending; /* 0xffff7152 [verified] */
extern byte all_cylinders_idle; /* 0xffff7154 [verified] 0x173 D2 bit 7 */
extern byte cylinder_idle_state; /* 0xffff715a [verified] 4 = all idle */
extern byte idle_control_state_inf; /* 0xffff71ea [inferred] */
extern byte fuel_cut_reported; /* 0xffff7200 [verified] 0x17D D3 bit 0 */
extern byte ev_inhibit_valve_pause; /* 0xffff74be [verified] */
extern byte soc_band; /* 0xffff782e [verified] 8 high, 4 normal, 2 low, 1 very low */
extern byte ev_permit_pedal_and_regen; /* 0xffff78e7 [verified] */
extern byte ev_demand_above_budget; /* 0xffff78e8 [verified] */
extern short ev_idle_control_timer; /* 0xffff7be4 [verified] */
extern short ev_entry_timer; /* 0xffff7be8 [verified] reload cal 0xDEB0 */
extern short ev_reentry_lockout_timer; /* 0xffff7bea [verified] reload cal 0xDEB2 */

/* ===== OTHER FUNCTIONS CALLED ===== */
uint sat_u16(int x);
int sat_s16(int x);
int clamp_0_32767(int x);
int clamp_0_127(int x);
int max_s(int a,int b);
int interpolate(int x0,int y0,int x1,int y1,int x);
uint lowpass_u16(ushort old,ushort *fraction,ushort new,ushort k);
int lowpass_s16(short old,uint *fraction,short new,ushort k);
int any_flag_in_list(undefined4 *param_1);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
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
void valve_pause_permit(void);
void FUN_00079cdc(void);
void task_803e6_inf(void);
void ev_budget_to_load_and_compare(void);
void assist_candidates(void);
