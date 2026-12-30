/* PCM_7_assist_and_regen. From 37805-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: ima_torque_drive, assist_candidates, regen_target_inf, driver_torque_demand_inf, friction_torques_inf */

/* ===== FUNCTIONS ===== */
/* ---- ima_torque_drive at 0x87aec, called by: ima_manager */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [verified] torque request in drive mode, writes FFFF592C (assist, regen and EV) */

void ima_torque_drive(void)

{
 bool bVar1;
 short sVar2;
 int iVar3;
 int iVar4;
 int iVar5;
 int y1;
 map1d *map;
 int iVar6;
 int unaff_r9;
 int iVar7;
 int iVar8;
 short *psVar9;
 uint uVar10;
 uint uVar11;
 int local_7c;
 int iStack_74;
 int iStack_70;
 int iStack_6c;
 int iStack_5c;
 short sStack_36;
 
 friction_torques_inf();
 driver_torque_demand_inf();
 assist_candidates();
 total_torque_demand();
 DAT_ffff7903 = DAT_ffff7902;
 DAT_ffff7902 = DAT_ffff790a != '\0' || DAT_ffff7909 != '\0';
 iVar3 = sat_s16((int)total_torque_demand_limited - (int)total_torque_demand_raw);
 DAT_ffff5904 = (short)iVar3;
 local_7c = (int)DAT_ffff5904;
 if (DAT_ffff7902 == '\0') {
  if (local_7c == 0) {
   DAT_ffff7911 = '\0';
   motor_demand = 0;
   motor_share = motor_part_of_demand_inf;
  }
  else {
   DAT_ffff7911 = '\x01';
   if (DAT_ffff78e4 == '\0') {
    motor_demand = torque_request_115;
    motor_share = torque_request_115;
   }
   else if (regen_enable == 0) {
    if (assist_permit == 0) {
     motor_demand = charge_torque_value_inf;
     motor_share = 0;
    }
    else {
     if (assist_selected < 1) {
      motor_demand = assist_selected;
     }
     else {
      local_7c = assist_selected + local_7c;
      if (local_7c < 1) {
       local_7c = 0;
      }
      iVar3 = clamp(local_7c,(int)motor_window_min,(int)motor_window_max);
      motor_demand = (short)iVar3;
     }
     iVar3 = clamp((int)motor_demand,0,0x7fff);
     motor_share = (short)iVar3;
    }
   }
   else {
    iVar3 = clamp(regen_torque_target + local_7c,(int)motor_window_min,(int)motor_window_max);
    motor_demand = (short)iVar3;
    motor_share = motor_demand;
   }
  }
 }
 else {
  DAT_ffff7911 = '\x01';
  iVar3 = clamp((int)total_torque_demand_limited - (int)DAT_ffff58e2,(int)motor_window2_min_inf,
         (int)motor_window2_max_inf);
  motor_demand = (short)iVar3;
  motor_share = motor_demand;
 }
 if (DAT_ffff78e4 == '\0') {
  motor_target_unfiltered = torque_request_115;
  DAT_ffff7916 = 0;
 }
 else if (DAT_ffff7911 == '\0') {
  if (regen_enable == 0) {
   if (assist_permit == 0) {
    motor_target_unfiltered = charge_torque_value_inf;
    DAT_ffff7916 = 0x30;
   }
   else {
    motor_target_unfiltered = assist_selected;
    if (DAT_ffff790d == '\x01') {
     DAT_ffff7916 = 0x21;
    }
    else if (DAT_ffff790d == '\x02') {
     DAT_ffff7916 = 0x22;
    }
    else {
     DAT_ffff7916 = 0x24;
     if (DAT_ffff790d == '\x03') {
      DAT_ffff7916 = 0x23;
     }
    }
   }
  }
  else {
   motor_target_unfiltered = regen_torque_target;
   DAT_ffff7916 = 0x10;
  }
 }
 else {
  motor_target_unfiltered = motor_demand;
  if (DAT_ffff7902 == '\0') {
   if (regen_enable == 0) {
    DAT_ffff7916 = 0x44;
    if (assist_permit != 0) {
     DAT_ffff7916 = 0x43;
    }
   }
   else {
    DAT_ffff7916 = 0x42;
   }
  }
  else {
   DAT_ffff7916 = 0x41;
  }
 }
 if (DAT_ffff7902 == '\0' && DAT_ffff7903 == '\0') {
  if ((DAT_ffff7907 == '\x01') || (DAT_ffff7907 == '\x02')) {
   iVar3 = lookup_1d(&map1d_19180,(int)engine_rpm);
   DAT_ffff5826 = (ushort)iVar3;
  }
  else if (DAT_ffff7907 == '\x04') {
   iVar3 = lookup_1d(&map1d_1912c,(int)engine_rpm);
   DAT_ffff7d76 = (short)iVar3;
   iVar3 = lookup_1d(&map1d_19174,(int)engine_rpm);
   DAT_ffff5826 = (ushort)iVar3;
  }
  else if (DAT_ffff7d76 == 0) {
   if (regen_enable == 0) {
    if (assist_permit == 0) {
     if (torque_request_drive < 0) {
      iVar3 = lookup_1d(&map1d_19168,(int)engine_rpm);
      DAT_ffff5826 = (ushort)iVar3;
     }
     else {
      iVar3 = lookup_1d(&map1d_1915c,(int)engine_rpm);
      DAT_ffff5826 = (ushort)iVar3;
     }
    }
    else if (torque_request_drive < 0) {
     iVar3 = lookup_1d(&map1d_19150,(int)engine_rpm);
     DAT_ffff5826 = (ushort)iVar3;
    }
    else {
     iVar3 = lookup_1d(&map_assist_ramp_gain_inf,(int)engine_rpm);
     DAT_ffff5826 = (ushort)iVar3;
    }
   }
   else {
    iVar3 = lookup_1d(&map1d_1918c,(int)engine_rpm);
    DAT_ffff5826 = (ushort)iVar3;
   }
  }
  else {
   iVar3 = lookup_1d(&map1d_19138,(int)engine_rpm);
   DAT_ffff5826 = (ushort)iVar3;
  }
  iVar3 = lowpass_s16(torque_request_115,(uint *)&DAT_ffff43e4,motor_target_unfiltered,
            DAT_ffff5826);
  iVar3 = (int)(short)iVar3;
  if (assist_permit == 0 && regen_enable == 0) {
   DAT_ffff7918 = 1;
   DAT_ffff7919 = 0;
   DAT_ffff7917 = 0;
  }
  else {
   DAT_ffff7918 = 0;
   DAT_ffff7917 = 0;
   DAT_ffff7919 = 1;
  }
 }
 else {
  DAT_ffff7918 = 0;
  DAT_ffff7917 = 1;
  DAT_ffff7919 = 0;
  iVar3 = (int)motor_target_unfiltered;
 }
 iVar3 = clamp(iVar3,(int)motor_cmd_min,(int)motor_cmd_max);
 torque_request_drive = (short)iVar3;
 if (DAT_ffff78e4 == '\0') {
  iVar3 = min_s((int)motor_target_unfiltered,0);
  DAT_ffff5930 = 0;
  DAT_ffff592e = (short)iVar3;
 }
 else if ((DAT_ffff7902 == '\0' && regen_enable == 0) && (torque_request_drive < 1)) {
  map = &map1d_1bacc;
  if (assist_permit != 0) {
   map = &map1d_1bad8;
  }
  iVar3 = lookup_1d(map,(int)engine_rpm_ima_inf);
  iVar3 = lowpass_s16(DAT_ffff592e,(uint *)&DAT_ffff43e8,motor_target_unfiltered,(ushort)iVar3);
  iVar3 = clamp((int)(short)iVar3,(int)motor_cmd_min,0);
  DAT_ffff5930 = (short)iVar3;
  DAT_ffff592e = DAT_ffff5930;
 }
 else {
  DAT_ffff5930 = 0;
  DAT_ffff592e = 0;
 }
 iVar3 = sat_s16((int)total_torque_demand_limited - (int)motor_share);
 engine_torque_target = (short)iVar3;
 iVar3 = sat_s16((int)engine_torque_target - (int)DAT_ffff5930);
 DAT_ffff58e2 = (short)iVar3;
 iVar3 = sat_s16((int)DAT_ffff58e2 - (int)DAT_ffff58c6);
 DAT_ffff589c = (short)iVar3;
 iVar3 = mul_div_s32((int)DAT_ffff589c,(int)&PTR_DAT_00008000,(uint)DAT_ffff4d36);
 iVar4 = mul_div_s32(DAT_ffff4d36 - 0x8000,(int)DAT_ffff58cc,(uint)DAT_ffff4d36);
 iVar3 = sat_s16(iVar3 + iVar4);
 iStack_74 = (int)cal_19de8;
 DAT_ffff589e = (short)iVar3;
 iStack_70 = (int)cal_19dea;
 bVar1 = true;
 iVar4 = 1;
 iVar3 = 0xf;
 do {
  if (!bVar1) break;
  unaff_r9 = (int)(iStack_74 + iStack_70 + (uint)(iStack_74 + iStack_70 < 0)) >> 1;
  iVar6 = (int)DAT_ffff58c2;
  if (DAT_ffff71b8 == '\0') {
   iStack_5c = 0;
   do {
    if (iVar6 <= (&cal_19e6e)[iStack_5c]) break;
    iStack_5c = iStack_5c + 1;
   } while (iStack_5c < 0x14);
   if (iStack_5c == 0) {
    iVar6 = lookup_1d(_DAT_00024118,unaff_r9);
   }
   else if (iStack_5c == 0x14) {
    iVar6 = lookup_1d((map1d *)torque_to_load_map_list_inf[iStack_5c + 0x13],unaff_r9);
   }
   else {
    iVar7 = lookup_1d((map1d *)torque_to_load_map_list_inf[iStack_5c + 0x13],unaff_r9);
    iVar8 = lookup_1d(*(map1d **)(&DAT_00024118 + iStack_5c * 4),unaff_r9);
    iVar6 = interpolate((int)(&cal_19e6c)[iStack_5c],iVar7,(int)(&cal_19e6e)[iStack_5c],iVar8,
              iVar6);
   }
  }
  else {
   iStack_6c = 0;
   do {
    if (iVar6 <= (&cal_19e46)[iStack_6c]) break;
    iStack_6c = iStack_6c + 1;
   } while (iStack_6c < 0x14);
   if (iStack_6c == 0) {
    iVar6 = lookup_1d(_DAT_00024168,unaff_r9);
   }
   else if (iStack_6c == 0x14) {
    iVar6 = lookup_1d(*(map1d **)(&DAT_00024164 + iStack_6c * 4),unaff_r9);
   }
   else {
    iVar7 = lookup_1d(*(map1d **)(&DAT_00024164 + iStack_6c * 4),unaff_r9);
    iVar8 = lookup_1d(*(map1d **)(&DAT_00024168 + iStack_6c * 4),unaff_r9);
    iVar6 = interpolate((int)(&cal_19e44)[iStack_6c],iVar7,(int)(&cal_19e46)[iStack_6c],iVar8,
              iVar6);
   }
  }
  if ((iVar6 == DAT_ffff589e) || (iVar4 == 0xf)) {
   bVar1 = false;
  }
  else if (DAT_ffff589e < iVar6) {
   iStack_74 = unaff_r9;
  }
  else {
   iStack_70 = unaff_r9;
  }
  iVar3 = iVar3 + -1;
  iVar4 = iVar4 + 1;
 } while (iVar3 != 0);
 DAT_ffff589a = (short)unaff_r9;
 DAT_ffff5898 = driver_load_request_value;
 iVar3 = lookup_2d(&map2d_19364,(int)engine_rpm_ima_inf,(int)driver_load_request_value);
 DAT_ffff582a = (short)iVar3;
 DAT_ffff5828 = DAT_ffff582a;
 if (DAT_ffff582a < driver_load_request_value) {
  DAT_ffff5828 = driver_load_request_value;
 }
 DAT_ffff582e = DAT_ffff5828 - driver_load_request_value;
 iVar3 = (int)DAT_ffff589a - (int)DAT_ffff5898;
 if (DAT_ffff5930 < 0) {
  iVar3 = min_s(iVar3,(int)DAT_ffff582e);
 }
 else if (DAT_ffff7911 == '\0') {
  iVar3 = 0;
 }
 else if (DAT_ffff7902 == '\0') {
  iVar3 = min_s(iVar3,(int)DAT_ffff582e);
 }
 DAT_ffff582c = (undefined2)iVar3;
 if (DAT_ffff6e9c == '\0') {
  iVar3 = (int)DAT_ffff58c2;
  iVar4 = (int)DAT_ffff47ce;
  if (DAT_ffff71b8 == '\0') {
   if (cal_19e6e < iVar3) {
    if (iVar3 < cal_19e94) {
     iVar7 = 1;
     bVar1 = true;
     iVar6 = 0;
     iVar5 = 2;
     iVar8 = 4;
     do {
      sStack_36 = (short)iVar6;
      if (!bVar1) break;
      if (iVar3 <= *(short *)((int)&cal_19e6e + iVar5)) {
       iVar6 = lookup_1d(*(map1d **)((int)&cal_24204 + iVar8),iVar4);
       y1 = lookup_1d(*(map1d **)((int)&cal_24208 + iVar8),iVar4);
       iVar6 = interpolate((int)*(short *)((int)&cal_19e6c + iVar5),iVar6,
                 (int)*(short *)((int)&cal_19e6e + iVar5),y1,iVar3);
       bVar1 = false;
      }
      sStack_36 = (short)iVar6;
      iVar7 = iVar7 + 1;
      iVar8 = iVar8 + 4;
      iVar5 = iVar5 + 2;
     } while (iVar7 < 0x14);
    }
    else {
     iVar3 = lookup_1d((map1d *)cal_24254,iVar4);
     sStack_36 = (short)iVar3;
    }
   }
   else {
    iVar3 = lookup_1d((map1d *)cal_24208,iVar4);
    sStack_36 = (short)iVar3;
   }
   DAT_ffff58b0 = sStack_36;
  }
  else {
   psVar9 = &cal_19e46;
   iVar6 = 0;
   if (cal_19e46 < iVar3) {
    if (iVar3 < cal_19e6c) {
     bVar1 = true;
     iVar8 = 0x13;
     iVar7 = 4;
     do {
      sVar2 = (short)iVar6;
      if (!bVar1) break;
      if (iVar3 <= psVar9[1]) {
       iVar6 = lookup_1d(*(map1d **)((int)&cal_24254 + iVar7),iVar4);
       iVar5 = lookup_1d(*(map1d **)((int)&cal_24258 + iVar7),iVar4);
       iVar6 = interpolate((int)*psVar9,iVar6,(int)psVar9[1],iVar5,iVar3);
       bVar1 = false;
      }
      iVar8 = iVar8 + -1;
      psVar9 = psVar9 + 1;
      iVar7 = iVar7 + 4;
      sVar2 = (short)iVar6;
     } while (iVar8 != 0);
    }
    else {
     iVar3 = lookup_1d((map1d *)cal_242a4,iVar4);
     sVar2 = (short)iVar3;
    }
   }
   else {
    iVar3 = lookup_1d((map1d *)cal_24258,iVar4);
    sVar2 = (short)iVar3;
   }
   DAT_ffff58b0 = sVar2;
  }
  if (fuel_cut_reported == 0 && DAT_ffff7217 == '\0') {
   uVar10 = (int)DAT_ffff58cc * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4d36);
   if ((int)uVar10 < 0) {
    uVar10 = uVar10 + 0x7fff;
   }
   uVar11 = (int)DAT_ffff58b0 * (uint)DAT_ffff4d36;
   if ((int)uVar11 < 0) {
    uVar11 = uVar11 + 0x7fff;
   }
   iVar3 = sat_s16(((uint)((uVar10 & 0x80000000) != 0) * -0x10000 | (uVar10 & 0x7fffffff) >> 0xf)
           + ((uint)((uVar11 & 0x80000000) != 0) * -0x10000 |
            (uVar11 & 0x7fffffff) >> 0xf) + (int)DAT_ffff58c6);
   DAT_ffff58ae = (short)iVar3;
  }
  else {
   DAT_ffff58ae = DAT_ffff58da;
  }
  iVar3 = sat_s16((int)DAT_ffff58ae + (int)motor_torque_actual);
  DAT_ffff58ac = (undefined2)iVar3;
 }
 else {
  DAT_ffff58b0 = 0;
  DAT_ffff58ae = 0;
  DAT_ffff58ac = 0;
 }
 return;
}

/* ---- assist_candidates at 0x88374, called by: ima_torque_drive */
/* [verified] four assist candidates, assist permit and the EV pedal/regen permit FFFF78E7 */

void assist_candidates(void)

{
 int iVar1;
 short sVar5;
 short sVar6;
 uint uVar2;
 int iVar3;
 int iVar4;
 map1d *map;
 undefined1 uVar7;
 
 FUN_00086d80();
 ev_budget_to_load_and_compare();
 iVar1 = sat_s16((int)DAT_ffff58de + (int)cal_1946c);
 DAT_ffff583e = (short)iVar1;
 iVar1 = sat_s16((int)DAT_ffff58de + (int)cal_1946e);
 DAT_ffff5840 = (short)iVar1;
 iVar1 = sat_s16((int)engine_friction_torque_inf + (int)motor_window_min);
 DAT_ffff5842 = (short)iVar1;
 if (ev_inhibit_regen_window == 0) {
  sVar5 = DAT_ffff583e;
 }
 else {
  sVar5 = DAT_ffff5840;
 }
 ev_inhibit_regen_window = sVar5 <= DAT_ffff5842;
 ev_permit_pedal_and_regen =
    ((DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') &&
    (pedal_pressed == 0 || ev_demand_above_budget == 0)) && !(bool)ev_inhibit_regen_window;
 DAT_ffff78e9 = fuel_cut_state == 4;
 FUN_00088908();
 regen_target_inf();
 sVar5 = cal_196b8;
 if (DAT_ffff790c != '\0') {
  sVar5 = cal_196ba;
 }
 DAT_ffff790c = sVar5 <= soc;
 if (DAT_ffff78ee == '\0') {
  assist_candidate_cruise = 0;
 }
 else {
  iVar1 = lookup_1d(&map1d_1b244,(int)DAT_ffff5780);
  DAT_ffff58ec = (ushort)iVar1;
  if (ev_budget_alt_select == 0 && DAT_ffff790c == '\0') {
   iVar1 = lookup_2d(&map_cruise_assist_alt,(int)engine_rpm_ima_inf,(int)map_minus_baro);
   map = &map_cruise_assist_soc_gain_alt;
   DAT_ffff58ea = (short)iVar1;
  }
  else {
   iVar1 = lookup_2d(&map_cruise_assist,(int)engine_rpm_ima_inf,(int)map_minus_baro);
   map = &map_cruise_assist_soc_gain;
   DAT_ffff58ea = (short)iVar1;
  }
  uVar2 = lookup_1d(map,(int)soc);
  DAT_ffff58ee = (undefined2)uVar2;
  iVar1 = mul_div_s32(uVar2 & 0xffff,(int)DAT_ffff58ea * (uint)DAT_ffff58ec,0x40000000);
  iVar3 = lookup_1d(&map1d_1b250,(int)engine_rpm_ima_inf);
  iVar4 = clamp_0_32767((int)pedal_or_cruise_load_value - (int)DAT_ffff584a);
  DAT_ffff58e4 = (short)iVar4;
  iVar3 = iVar3 * DAT_ffff58e4;
  if (iVar3 < 0) {
   iVar3 = iVar3 + 0xfff;
  }
  iVar3 = clamp_0_32767((int)((ulonglong)((longlong)iVar3 * 0x100000) >> 0x20));
  DAT_ffff58e6 = (short)iVar3;
  if (charge_torque_value_inf < 1) {
   iVar3 = lookup_1d(&map1d_1b274,(int)DAT_ffff58e6);
   if (iVar3 < 0x4001) {
    uVar2 = (int)charge_torque_value_inf * (0x4000 - iVar3);
    if ((int)uVar2 < 0) {
     uVar2 = uVar2 + 0x3fff;
    }
    uVar2 = ((uint)((uVar2 & 0x80000000) != 0) * -2 | (uint)((uVar2 & 0x40000000) != 0)) << 0x10
        | (uVar2 & 0x3fffffff) >> 0xe;
   }
   else {
    uVar2 = iVar1 * (iVar3 + -0x4000);
    if ((int)uVar2 < 0) {
     uVar2 = uVar2 + 0x3fff;
    }
    uVar2 = ((uint)((uVar2 & 0x80000000) != 0) * -2 | (uint)((uVar2 & 0x40000000) != 0)) << 0x10
        | (uVar2 & 0x3fffffff) >> 0xe;
   }
  }
  else {
   iVar3 = lookup_1d(&map1d_1b280,(int)DAT_ffff58e6);
   iVar1 = mul_div_s32(iVar3,iVar1,(int)&PTR_DAT_00008000);
   iVar3 = mul_div_s32((int)&PTR_DAT_00008000 - iVar3,(int)charge_torque_value_inf,
             (int)&PTR_DAT_00008000);
   uVar2 = iVar1 + iVar3;
  }
  iVar1 = clamp(uVar2,-0x8000,(int)motor_window_max);
  assist_candidate_cruise = (short)iVar1;
 }
 iVar1 = lookup_1d(&map1d_1b400,(int)engine_rpm);
 DAT_ffff58fe = (short)iVar1;
 iVar1 = lookup_1d(&map1d_1b40c,(int)engine_rpm);
 if (motor_window_max < 0) {
  DAT_ffff5902 = 0;
 }
 else {
  iVar1 = clamp(iVar1,0,(int)motor_window_max);
  DAT_ffff5902 = (short)iVar1;
 }
 if (DAT_ffff78f9 == '\0') {
  sVar5 = 0;
 }
 else {
  sVar5 = DAT_ffff5902;
  if ((int)DAT_ffff5880 < (int)DAT_ffff58fe) {
   iVar1 = interpolate((int)DAT_ffff5880,0,(int)DAT_ffff58fe,(int)DAT_ffff5902,
             (int)pedal_or_cruise_load_value);
   sVar5 = (short)iVar1;
  }
 }
 if (DAT_ffff790e == '\0') {
  sVar6 = cal_1b2dc;
 }
 else {
  sVar6 = cal_1b2de;
 }
 iVar1 = (int)engine_rpm;
 DAT_ffff790e = sVar6 < iVar1;
 if (DAT_ffff790f == '\0') {
  sVar6 = cal_1b2d8;
 }
 else {
  sVar6 = cal_1b2da;
 }
 DAT_ffff790f = sVar6 <= iVar1;
 if (DAT_ffff7910 == '\0') {
  sVar6 = cal_1b2e0;
 }
 else {
  sVar6 = cal_1b2e2;
 }
 DAT_ffff7910 = sVar6 <= vehicle_speed;
 assist_candidate_rpm_inf = sVar5;
 if ((!(bool)DAT_ffff7910 & DAT_ffff78f5 & DAT_ffff790e & !(bool)DAT_ffff790f) == 0) {
  assist_candidate_wot_inf = 0;
 }
 else {
  iVar1 = lookup_1d(&map_wot_assist_rpm_inf,iVar1);
  DAT_ffff58f8 = (short)iVar1;
  uVar2 = lookup_1d(&map_wot_assist_speed_inf,(int)vehicle_speed);
  DAT_ffff58fa = (undefined2)uVar2;
  uVar2 = (int)DAT_ffff58f8 * (uVar2 & 0xffff);
  if ((int)uVar2 < 0) {
   uVar2 = uVar2 + 0x7fff;
  }
  iVar1 = (int)motor_window_max;
  if (iVar1 < 0) {
   iVar1 = 0;
  }
  iVar1 = clamp((uint)((uVar2 & 0x80000000) != 0) * -0x10000 | (uVar2 & 0x7fffffff) >> 0xf,0,iVar1
         );
  assist_candidate_wot_inf = (short)iVar1;
 }
 if (DAT_ffff78f6 == '\0') {
  sVar5 = 0;
 }
 else {
  iVar3 = lookup_1d(&map1d_1b364,(int)pedal_load);
  iVar1 = lookup_1d(&map1d_1b37c,(int)vehicle_speed);
  iVar4 = lookup_1d(&map1d_1b370,(int)engine_rpm_ima_inf);
  if (iVar4 < iVar1) {
   iVar1 = iVar4;
  }
  uVar2 = iVar1 * iVar3;
  if ((int)uVar2 < 0) {
   uVar2 = uVar2 + 0x7fff;
  }
  sVar5 = 0;
  if (-1 < motor_window_max) {
   iVar1 = clamp((uint)((uVar2 & 0x80000000) != 0) * -0x10000 | (uVar2 & 0x7fffffff) >> 0xf,0,
          (int)motor_window_max);
   sVar5 = (short)iVar1;
  }
 }
 assist_candidate_speed_inf = sVar5;
 uVar2 = lookup_1d(&map_assist_cap_vs_speed_inf,(int)vehicle_speed);
 DAT_ffff58f4 = (undefined2)uVar2;
 uVar2 = (int)motor_window_max * (uVar2 & 0xffff);
 if ((int)uVar2 < 0) {
  uVar2 = uVar2 + 0x7fff;
 }
 iVar1 = sat_s16((uint)((uVar2 & 0x80000000) != 0) * -0x10000 | (uVar2 & 0x7fffffff) >> 0xf);
 DAT_ffff58f0 = (short)iVar1;
 if (assist_permit == 0) {
  uVar7 = 0;
  assist_selected = 0;
 }
 else {
  if (DAT_ffff78ee == '\0') {
   iVar1 = 0;
  }
  else {
   iVar1 = (int)assist_candidate_cruise;
  }
  uVar7 = DAT_ffff78ee != '\0';
  if ((DAT_ffff78f9 != '\0') && (iVar1 <= assist_candidate_rpm_inf)) {
   uVar7 = 2;
   iVar1 = (int)assist_candidate_rpm_inf;
  }
  if ((DAT_ffff78f5 != 0) && (iVar1 <= assist_candidate_wot_inf)) {
   uVar7 = 3;
   iVar1 = (int)assist_candidate_wot_inf;
  }
  if ((DAT_ffff78f6 != '\0') && (iVar1 <= assist_candidate_speed_inf)) {
   uVar7 = 4;
   iVar1 = (int)assist_candidate_speed_inf;
  }
  iVar1 = min_s(iVar1,(int)DAT_ffff58f0);
  assist_selected = (short)iVar1;
 }
 DAT_ffff790d = uVar7;
 if (regen_enable == 0) {
  iVar1 = 0;
 }
 else if ((int)pedal_or_cruise_load_value < (int)pedal_blend_threshold_inf) {
  iVar1 = mul_div_s32((int)pedal_or_cruise_load_value,(int)&PTR_DAT_00008000,
            (int)pedal_blend_threshold_inf);
  uVar2 = min_s(iVar1,(int)&PTR_DAT_00008000);
  DAT_ffff5928 = (undefined2)uVar2;
  uVar2 = (int)DAT_ffff5916 * ((int)&PTR_DAT_00008000 - (uVar2 & 0xffff)) +
      (int)DAT_ffff58a6 * (uVar2 & 0xffff);
  if ((int)uVar2 < 0) {
   uVar2 = uVar2 + 0x7fff;
  }
  DAT_ffff5924 = (short)((uVar2 & 0x7fffffff) >> 0xf);
  iVar1 = (int)DAT_ffff5924;
  if (fuel_cut_reported == 0) {
   iVar1 = lookup_1d(&map1d_1ba98,(int)vehicle_speed);
   iVar1 = mul_div_s32((int)DAT_ffff58d0 - (int)DAT_ffff58da,iVar1,(int)&PTR_DAT_00008000);
   iVar1 = DAT_ffff5924 - iVar1;
  }
 }
 else {
  if (DAT_ffff7907 == '\x03') {
   DAT_ffff58be = engine_friction_torque_inf;
  }
  else if ((DAT_ffff7907 == '\x02') || (DAT_ffff7907 == '\x04')) {
   DAT_ffff58be = DAT_ffff58de;
  }
  else if (DAT_ffff7907 == '\x01') {
   DAT_ffff58be = DAT_ffff58d0;
  }
  else {
   DAT_ffff58be = engine_torque_demand_inf;
  }
  iVar1 = sat_s16((int)engine_torque_demand_inf - (int)DAT_ffff58be);
  DAT_ffff5924 = (short)iVar1;
  iVar1 = (int)DAT_ffff5924;
 }
 iVar1 = clamp(iVar1,(int)motor_window_min,(int)motor_window_max);
 regen_torque_target = (short)iVar1;
 return;
}

/* ---- regen_target_inf at 0x87602, called by: assist_candidates */
/* [inferred] coast and brake regeneration */

void regen_target_inf(void)

{
 short *psVar1;
 int iVar2;
 short sVar4;
 int iVar3;
 map1d *map;
 map2d *pmVar5;
 int iVar6;
 char cVar8;
 int iVar7;
 uint uVar9;
 int iStack_2c;
 
 iVar2 = min_s((int)DAT_ffff7811,6);
 if (brake_switch == 0) {
  if (DAT_ffff48c4 == 0) {
   map = &map1d_1b6b0 + iVar2;
   iVar2 = (int)engine_rpm_ima_inf;
  }
  else {
   map = &map_coast_regen_vs_speed_inf;
   iVar2 = (int)vehicle_speed;
  }
 }
 else if (DAT_ffff48c4 == 0) {
  map = &map1d_1b65c + iVar2;
  iVar2 = (int)engine_rpm_ima_inf;
 }
 else {
  iVar2 = (int)vehicle_speed;
  map = &map_brake_regen_vs_speed_inf;
 }
 iVar2 = lookup_1d(map,iVar2);
 DAT_ffff590e = (short)iVar2;
 iVar2 = lookup_1d(&map1d_1b638,(int)DAT_ffff572c);
 DAT_ffff590c = (short)iVar2;
 sVar4 = 0;
 if (DAT_ffff7907 == '\x03') {
  iVar2 = lookup_1d(&map1d_1b62c,(int)engine_rpm_ima_inf);
  sVar4 = (short)iVar2;
 }
 DAT_ffff590a = sVar4;
 if (DAT_ffff7885 == '\0') {
  pmVar5 = &map2d_1ba58;
  if (DAT_ffff7758 != '\0') {
   pmVar5 = &map2d_1ba44;
  }
  iVar2 = lookup_2d(pmVar5,(int)vehicle_speed,(uint)DAT_ffff5722);
  DAT_ffff591a = (short)iVar2;
  iVar2 = lookup_1d(&map1d_1ba0c,(int)coolant_temp_inf);
  DAT_ffff5918 = (short)iVar2;
  iVar2 = lookup_1d(&map1d_1ba24,(int)engine_rpm_ima_inf - (int)DAT_ffff5918);
  DAT_ffff5922 = (ushort)iVar2;
 }
 else {
  pmVar5 = &map2d_1ba6c;
  if (DAT_ffff7758 != '\0') {
   pmVar5 = &map2d_1ba30;
  }
  iVar2 = lookup_2d(pmVar5,(int)vehicle_speed,(uint)DAT_ffff5722);
  DAT_ffff591a = (short)iVar2;
  DAT_ffff5922 = 0x8000;
 }
 if (DAT_ffff7823 == '\n') {
  DAT_ffff7912 = '\x01';
  iVar2 = lookup_1d(&map1d_1ba18,(int)vehicle_speed);
  DAT_ffff591c = (short)iVar2;
 }
 else {
  DAT_ffff7912 = '\0';
  DAT_ffff591c = 0;
 }
 uVar9 = (int)DAT_ffff591a * (uint)DAT_ffff5922;
 if ((int)uVar9 < 0) {
  uVar9 = uVar9 + 0x7fff;
 }
 iVar2 = sat_s16(((uint)((uVar9 & 0x80000000) != 0) * -0x10000 | (uVar9 & 0x7fffffff) >> 0xf) +
         (int)DAT_ffff591c);
 DAT_ffff5920 = (short)iVar2;
 iVar2 = (int)DAT_ffff5920;
 if (DAT_ffff7915 == '\0') {
  DAT_ffff7915 = '\x01';
  DAT_ffff7914 = '\0';
LAB_00087834:
  cVar8 = DAT_ffff7914;
  DAT_ffff591e = DAT_ffff5920;
 }
 else {
  if ((DAT_ffff7758 == DAT_ffff7759) && (DAT_ffff7912 == DAT_ffff7913)) {
   cVar8 = DAT_ffff7914;
   if (DAT_ffff7914 == '\0') goto LAB_00087834;
  }
  else {
   cVar8 = '\x01';
  }
  iVar6 = (int)DAT_ffff591e;
  if (iVar2 < iVar6) {
   if (iVar6 - cal_1b718 <= iVar2) {
    cVar8 = '\0';
   }
   iVar2 = max_s(iVar6 - cal_1b718,iVar2);
   DAT_ffff591e = (short)iVar2;
  }
  else if (iVar6 + cal_1b71a < iVar2) {
   DAT_ffff591e = (short)(iVar6 + cal_1b71a);
  }
  else {
   cVar8 = '\0';
   DAT_ffff591e = DAT_ffff5920;
  }
 }
 DAT_ffff7913 = DAT_ffff7912;
 DAT_ffff7914 = cVar8;
 iVar2 = sat_s16((int)DAT_ffff590e + (int)DAT_ffff590c + (int)DAT_ffff590a + (int)DAT_ffff591e);
 DAT_ffff5910 = (short)iVar2;
 if (engine_rpm_ima_inf * 0x14 == 0) {
  iVar2 = sat_s16(DAT_ffff5910 * 0x254d);
  DAT_ffff5912 = (undefined2)iVar2;
 }
 else {
  iVar2 = sat_s16((DAT_ffff5910 * 0x254d) / (engine_rpm_ima_inf * 0x14));
  DAT_ffff5912 = (undefined2)iVar2;
 }
 DAT_ffff5914 = power_to_torque((int)DAT_ffff5910,(int)engine_rpm_ima_inf,0,(int)motor_cmd_min);
 if (DAT_ffff7127 == '\0' && DAT_ffff7123 == '\0') {
  iVar2 = (int)motor_window_min;
 }
 else {
  iVar2 = lookup_2d(&map2d_1b704,(int)engine_rpm_ima_inf,(int)DAT_ffff45dc);
  iVar2 = max_s((int)motor_window_min,iVar2);
 }
 iVar2 = clamp((int)DAT_ffff5914,iVar2,0x7fff);
 DAT_ffff5916 = (short)iVar2;
 iVar2 = lookup_1d(&map1d_19e14,(int)DAT_ffff58c2);
 DAT_ffff58a4 = (short)iVar2;
 iVar2 = lookup_2d(&map2d_0ed18,(int)DAT_ffff58a4,(int)idle_control_load_inf);
 DAT_ffff58a0 = (short)iVar2;
 iVar6 = (int)DAT_ffff58a0;
 iVar2 = (int)DAT_ffff58c2;
 if (cal_19e6e < iVar2) {
  if (iVar2 < cal_19e94) {
   iVar7 = 1;
   if (cal_19e70 < iVar2) {
    iVar3 = 2;
    do {
     psVar1 = (short *)((int)&cal_19e70 + iVar3);
     iVar7 = iVar7 + 1;
     iVar3 = iVar3 + 2;
    } while (*psVar1 < iVar2);
   }
   iVar3 = lookup_1d(*(map1d **)(&DAT_000241b4 + iVar7 * 4),iVar6);
   iVar6 = lookup_1d((map1d *)(&cal_241b8)[iVar7],iVar6);
   iVar2 = interpolate((int)(&cal_19e6c)[iVar7],iVar3,(int)(&cal_19e6e)[iVar7],iVar6,iVar2);
   DAT_ffff58aa = (short)iVar2;
  }
  else {
   iVar2 = lookup_1d((map1d *)cal_24204,iVar6);
   DAT_ffff58aa = (short)iVar2;
  }
 }
 else {
  iVar2 = lookup_1d((map1d *)cal_241b8,iVar6);
  DAT_ffff58aa = (short)iVar2;
 }
 iVar2 = sat_s16((int)DAT_ffff58aa - (int)DAT_ffff58da);
 DAT_ffff58a8 = (short)iVar2;
 iVar2 = clamp((int)DAT_ffff58a8,(int)charge_torque_value_inf,(int)motor_window_max);
 DAT_ffff58a6 = (short)iVar2;
 iStack_2c = (int)DAT_ffff58a8 - (int)DAT_ffff5916;
 if (iStack_2c == 0) {
  iStack_2c = 1;
 }
 iVar2 = clamp_0_32767(((int)DAT_ffff58a4 * ((int)DAT_ffff58a6 - (int)DAT_ffff5916)) / iStack_2c);
 pedal_blend_threshold_inf = (short)iVar2;
 if (select_torque_drive == 0) {
  DAT_ffff7905 = 1;
  DAT_ffff7904 = false;
  regen_enable = 0;
 }
 else if (((short)iVar2 < pedal_or_cruise_load_value) || (DAT_ffff71f1 == '\0')) {
  DAT_ffff7904 = false;
  if (fuel_cut_state == 4) {
   DAT_ffff7905 = 0;
   regen_enable = 1;
  }
  else {
   DAT_ffff7905 = 1;
   if ((((DAT_ffff7907 == '\x03') || (DAT_ffff7907 == '\x04')) || (DAT_ffff7d76 != 0)) ||
     ((pedal_pressed == 0 & brake_switch) != 0)) {
    regen_enable = 1;
   }
   else {
    regen_enable = 0;
   }
  }
 }
 else {
  DAT_ffff7904 = (DAT_ffff71f5 & DAT_ffff71f4) != 0;
  DAT_ffff7905 = 0;
  regen_enable = 1;
 }
 return;
}

/* ---- driver_torque_demand_inf at 0x88b84, called by: ima_torque_drive */
/* [inferred]  */

void driver_torque_demand_inf(void)

{
 short *psVar1;
 int iVar2;
 uint uVar3;
 int iVar4;
 int iVar5;
 map2d *map;
 int iVar6;
 uint uVar7;
 
 DAT_ffff58c2 = engine_rpm;
 iVar2 = clamp_0_32767((int)DAT_ffff5220 - (int)DAT_ffff5064);
 DAT_ffff58c0 = (short)iVar2;
 uVar3 = sat_u16(((int)DAT_ffff58c0 << 0xe) / (int)cal_19e44);
 DAT_ffff58d6 = (ushort)uVar3;
 iVar2 = (int)driver_load_request_value;
 if (DAT_ffff71b8 == '\0') {
  iVar4 = (int)DAT_ffff58c2;
  if (cal_19e6e < iVar4) {
   if (iVar4 < cal_19e94) {
    iVar6 = 1;
    if (cal_19e70 < iVar4) {
     iVar5 = 2;
     do {
      psVar1 = (short *)((int)&cal_19e70 + iVar5);
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + 2;
     } while (*psVar1 < iVar4);
    }
    iVar5 = lookup_1d((map1d *)(&cal_242f4)[iVar6],iVar2);
    iVar2 = lookup_1d((map1d *)(&cal_242f8)[iVar6],iVar2);
    iVar2 = interpolate((int)(&cal_19e6c)[iVar6],iVar5,(int)(&cal_19e6e)[iVar6],iVar2,iVar4);
    DAT_ffff58d2 = (short)iVar2;
   }
   else {
    iVar2 = lookup_1d((map1d *)cal_24344,iVar2);
    DAT_ffff58d2 = (short)iVar2;
   }
  }
  else {
   iVar2 = lookup_1d((map1d *)cal_242f8,iVar2);
   DAT_ffff58d2 = (short)iVar2;
  }
  iVar2 = lookup_1d(&map1d_1ab58,(int)DAT_ffff58c2);
  DAT_ffff58cc = (short)iVar2;
  map = &map2d_1ad58;
 }
 else {
  iVar4 = (int)DAT_ffff58c2;
  if (cal_19e46 < iVar4) {
   if (iVar4 < cal_19e6c) {
    iVar6 = 1;
    if (cal_19e48 < iVar4) {
     iVar5 = 2;
     do {
      psVar1 = (short *)((int)&cal_19e48 + iVar5);
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + 2;
     } while (*psVar1 < iVar4);
    }
    iVar5 = lookup_1d((map1d *)(&cal_242a4)[iVar6],iVar2);
    iVar2 = lookup_1d((map1d *)(&cal_242a8)[iVar6],iVar2);
    iVar2 = interpolate((int)(&cal_19e44)[iVar6],iVar5,(int)(&cal_19e46)[iVar6],iVar2,iVar4);
    DAT_ffff58d2 = (short)iVar2;
   }
   else {
    iVar2 = lookup_1d((map1d *)cal_242f4,iVar2);
    DAT_ffff58d2 = (short)iVar2;
   }
  }
  else {
   iVar2 = lookup_1d((map1d *)cal_242a8,iVar2);
   DAT_ffff58d2 = (short)iVar2;
  }
  iVar2 = lookup_1d(&map1d_1ab4c,(int)DAT_ffff58c2);
  DAT_ffff58cc = (short)iVar2;
  map = &map2d_1ad44;
 }
 iVar2 = lookup_2d(map,(int)DAT_ffff58c2,(int)manifold_pressure_inf);
 DAT_ffff58c4 = (short)iVar2;
 uVar3 = (int)DAT_ffff58cc * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4d36);
 if ((int)uVar3 < 0) {
  uVar3 = uVar3 + 0x7fff;
 }
 uVar7 = (int)DAT_ffff58d2 * (uint)DAT_ffff4d36;
 if ((int)uVar7 < 0) {
  uVar7 = uVar7 + 0x7fff;
 }
 iVar2 = sat_s16(((uint)((uVar3 & 0x80000000) != 0) * -0x10000 | (uVar3 & 0x7fffffff) >> 0xf) +
         ((uint)((uVar7 & 0x80000000) != 0) * -0x10000 | (uVar7 & 0x7fffffff) >> 0xf));
 DAT_ffff58d4 = (short)iVar2;
 if (cylinder_idle_state == 4) {
  iVar2 = lookup_1d(&map1d_1ab40,(int)engine_rpm);
  DAT_ffff58c6 = 0;
  DAT_ffff7d88 = (short)iVar2;
 }
 else if (DAT_ffff7d88 == 0) {
  uVar3 = (int)DAT_ffff58c4 * (uint)DAT_ffff58d6;
  if ((int)uVar3 < 0) {
   uVar3 = uVar3 + 0x3fff;
  }
  iVar2 = sat_s16(((uint)((uVar3 & 0x80000000) != 0) * -2 | (uint)((uVar3 & 0x40000000) != 0)) <<
          0x10 | (uVar3 & 0x3fffffff) >> 0xe);
  DAT_ffff58c6 = (short)iVar2;
 }
 else {
  DAT_ffff58c6 = 0;
 }
 iVar2 = sat_s16((int)DAT_ffff58d4 + (int)DAT_ffff58c6);
 engine_torque_demand_inf = (short)iVar2;
 DAT_ffff58c8 = engine_torque_demand_inf;
 if (fuel_cut_reported != 0) {
  DAT_ffff58c8 = DAT_ffff58da;
 }
 iVar2 = (int)idle_control_load_inf;
 iVar4 = (int)DAT_ffff58c2;
 if (cal_19e6e < iVar4) {
  if (iVar4 < cal_19e94) {
   iVar6 = 1;
   if (cal_19e70 < iVar4) {
    iVar5 = 2;
    do {
     psVar1 = (short *)((int)&cal_19e70 + iVar5);
     iVar6 = iVar6 + 1;
     iVar5 = iVar5 + 2;
    } while (*psVar1 < iVar4);
   }
   iVar5 = lookup_1d((map1d *)(&cal_242f4)[iVar6],iVar2);
   iVar2 = lookup_1d((map1d *)(&cal_242f8)[iVar6],iVar2);
   iVar2 = interpolate((int)(&cal_19e6c)[iVar6],iVar5,(int)(&cal_19e6e)[iVar6],iVar2,iVar4);
   DAT_ffff58ce = (short)iVar2;
  }
  else {
   iVar2 = lookup_1d((map1d *)cal_24344,iVar2);
   DAT_ffff58ce = (short)iVar2;
  }
 }
 else {
  iVar2 = lookup_1d((map1d *)cal_242f8,iVar2);
  DAT_ffff58ce = (short)iVar2;
 }
 uVar3 = (int)DAT_ffff58cc * ((int)&PTR_DAT_00008000 - (uint)DAT_ffff4d36);
 if ((int)uVar3 < 0) {
  uVar3 = uVar3 + 0x7fff;
 }
 uVar7 = (int)DAT_ffff58ce * (uint)DAT_ffff4d36;
 if ((int)uVar7 < 0) {
  uVar7 = uVar7 + 0x7fff;
 }
 iVar2 = sat_s16(((uint)((uVar3 & 0x80000000) != 0) * -0x10000 | (uVar3 & 0x7fffffff) >> 0xf) +
         ((uint)((uVar7 & 0x80000000) != 0) * -0x10000 | (uVar7 & 0x7fffffff) >> 0xf));
 DAT_ffff58d0 = (short)iVar2;
 return;
}

/* ---- friction_torques_inf at 0x88fa4, called by: ima_torque_drive */
/* [inferred] engine friction and pumping torque tables */

void friction_torques_inf(void)

{
 int iVar1;
 int iVar2;
 
 iVar1 = lookup_1d(&map1d_1ae48,(int)engine_rpm);
 iVar2 = lookup_1d(&map1d_1ae54,(int)engine_rpm);
 iVar1 = interpolate((int)cal_1ad6e,iVar2,(int)cal_1ad6c,iVar1,(int)baro_pressure_inf);
 DAT_ffff58dc = (short)iVar1;
 iVar1 = lookup_1d(&map1d_1ae60,(int)engine_rpm);
 iVar2 = lookup_1d(&map1d_1ae6c,(int)engine_rpm);
 iVar1 = interpolate((int)cal_1ad72,iVar2,(int)cal_1ad70,iVar1,(int)baro_pressure_inf);
 DAT_ffff58de = (short)iVar1;
 iVar1 = lookup_1d(&map_engine_friction_inf,(int)engine_rpm);
 engine_friction_torque_inf = (short)iVar1;
 if (DAT_ffff7907 == '\x03') {
  DAT_ffff58da = (short)iVar1;
 }
 else if (DAT_ffff71b8 == '\0') {
  DAT_ffff58da = DAT_ffff58de;
 }
 else {
  DAT_ffff58da = DAT_ffff58dc;
 }
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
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
/* map1d_1912c at 0x1912c */
const int16_t map1d_1912c_x[5] = { 900, 1200, 1500, 2000, 3000 }; /* 0x190d2 */
const int16_t map1d_1912c_y[5] = { 20, 15, 12, 9, 6 }; /* 0x19078 */
/* map1d_19138 at 0x19138 */
const int16_t map1d_19138_x[5] = { 900, 1200, 1500, 2000, 3200 }; /* 0x19082 */
const uint16_t map1d_19138_y[5] = { 19817, 22022, 26424, 38536, 65535 }; /* 0x190dc */
/* map_assist_ramp_gain_inf at 0x19144 [inferred]  */
const int16_t map_assist_ramp_gain_inf_x[5] = { 500, 1000, 3000, 5000, 7000 }; /* 0x1908c */
const uint16_t map_assist_ramp_gain_inf_y[5] = { 904, 1638, 4587, 7628, 10649 }; /* 0x190e6 */
/* map1d_19150 at 0x19150 */
const int16_t map1d_19150_x[5] = { 500, 1000, 3000, 5000, 7000 }; /* 0x19096 */
const uint16_t map1d_19150_y[5] = { 904, 1638, 4587, 7628, 10649 }; /* 0x190f0 */
/* map1d_1915c at 0x1915c */
const int16_t map1d_1915c_x[5] = { 500, 1000, 3000, 5000, 7000 }; /* 0x190a0 */
const uint16_t map1d_1915c_y[5] = { 904, 1638, 4587, 7628, 10649 }; /* 0x190fa */
/* map1d_19168 at 0x19168 */
const int16_t map1d_19168_x[5] = { 500, 1500, 3000, 5000, 7000 }; /* 0x190aa */
const uint16_t map1d_19168_y[5] = { 113, 297, 4587, 7628, 10649 }; /* 0x19104 */
/* map1d_19174 at 0x19174 */
const int16_t map1d_19174_x[5] = { 900, 1200, 1500, 2000, 3200 }; /* 0x190b4 */
const uint16_t map1d_19174_y[5] = { 9175, 10486, 11796, 13763, 20841 }; /* 0x1910e */
/* map1d_19180 at 0x19180 */
const int16_t map1d_19180_x[5] = { 900, 1200, 1500, 2000, 3200 }; /* 0x190be */
const uint16_t map1d_19180_y[5] = { 13763, 15729, 17694, 20645, 31262 }; /* 0x19118 */
/* map1d_1918c at 0x1918c */
const int16_t map1d_1918c_x[5] = { 949, 950, 3000, 5000, 7000 }; /* 0x190c8 */
const uint16_t map1d_1918c_y[5] = { 65535, 1565, 4587, 7628, 10649 }; /* 0x19122 */
/* map2d_19364 at 0x19364 */
const int16_t map2d_19364_x[10] = { 500, 1000, 1500, 2000, 2500, 3000, 4000, 5000, 6000, 7000 }; /* 0x19328 */
const int16_t map2d_19364_y[20] = { 0, 500, 1000, 1500, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 11000, 12000, 13000, 14000, 15000, 16000, 16660 }; /* 0x1933c */
const int16_t map2d_19364_z[20][10] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 0 */
    { 500, 500, 500, 500, 500, 500, 500, 500, 500, 500 }, /* y = 500 */
    { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000 }, /* y = 1000 */
    { 1500, 1500, 1500, 1500, 1500, 1500, 1500, 1500, 1500, 1500 }, /* y = 1500 */
    { 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000 }, /* y = 2000 */
    { 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 3000 */
    { 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000, 4000 }, /* y = 4000 */
    { 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000, 5000 }, /* y = 5000 */
    { 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000 }, /* y = 6000 */
    { 7000, 7000, 7000, 7000, 7000, 7000, 7000, 7000, 7000, 7000 }, /* y = 7000 */
    { 8000, 8000, 8000, 8000, 8000, 8000, 8000, 8000, 8000, 8000 }, /* y = 8000 */
    { 9000, 9000, 9000, 9000, 9000, 9000, 9000, 9000, 9000, 9000 }, /* y = 9000 */
    { 10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000 }, /* y = 10000 */
    { 11000, 11000, 11000, 11000, 11000, 11000, 11000, 11000, 11000, 11000 }, /* y = 11000 */
    { 12000, 12000, 12000, 12000, 12000, 12000, 12000, 12000, 12000, 12000 }, /* y = 12000 */
    { 13000, 13000, 13000, 13000, 13000, 13000, 13000, 13000, 13000, 13000 }, /* y = 13000 */
    { 14000, 14000, 14000, 14000, 14000, 14000, 14000, 14000, 14000, 14000 }, /* y = 14000 */
    { 15000, 15000, 15000, 15000, 15000, 15000, 15000, 15000, 15000, 15000 }, /* y = 15000 */
    { 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000 }, /* y = 16000 */
    { 16660, 16660, 16660, 16660, 16660, 16660, 16660, 16660, 16660, 16660 }, /* y = 16660 */
}; /* 0x19198 */
/* map1d_19e14 at 0x19e14 */
const int16_t map1d_19e14_x[10] = { 500, 750, 1000, 1250, 1500, 1750, 2000, 2500, 3000, 4000 }; /* 0x19e00 */
const int16_t map1d_19e14_y[10] = { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100 }; /* 0x19dec */
/* map1d_1ab40 at 0x1ab40 */
const int16_t map1d_1ab40_x[5] = { 900, 1200, 1500, 2000, 3200 }; /* 0x19ef0 */
const int16_t map1d_1ab40_y[5] = { 0, 0, 0, 0, 0 }; /* 0x19e96 */
/* map1d_1ab4c at 0x1ab4c */
const int16_t map1d_1ab4c_x[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }; /* 0x19efa */
const int16_t map1d_1ab4c_y[20] = { 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767 }; /* 0x1a5ee */
/* map1d_1ab58 at 0x1ab58 */
const int16_t map1d_1ab58_x[20] = { 500, 700, 850, 1000, 1125, 1250, 1500, 1750, 2000, 2250, 2500, 2750, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6300 }; /* 0x19f22 */
const int16_t map1d_1ab58_y[20] = { 50, -52, -129, -205, -334, -463, -602, -652, -750, -850, -909, -1049, -1125, -1174, -1250, -1350, -1482, -1540, -1641, -1783 }; /* 0x1a616 */
/* map2d_1ad44 at 0x1ad44 */
const int16_t map2d_1ad44_x[20] = { 450, 550, 630, 1000, 1300, 1500, 1800, 2000, 2500, 2700, 3000, 3500, 4000, 4300, 4500, 5000, 5500, 6000, 6500, 6500 }; /* 0x19ea0 */
const int16_t map2d_1ad44_y[5] = { 1700, 4000, 5800, 6500, 7600 }; /* 0x1a44a */
const int16_t map2d_1ad44_z[5][20] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 1700 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 4000 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 5800 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 6500 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 7600 */
}; /* 0x1a45e */
/* map2d_1ad58 at 0x1ad58 */
const int16_t map2d_1ad58_x[20] = { 450, 550, 630, 1000, 1300, 1500, 1800, 2000, 2500, 2700, 3000, 3500, 4000, 4300, 4500, 5000, 5500, 6000, 6500, 6500 }; /* 0x19ec8 */
const int16_t map2d_1ad58_y[5] = { 1700, 4000, 5800, 6500, 7600 }; /* 0x1a454 */
const int16_t map2d_1ad58_z[5][20] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 1700 */
    { -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223, -223 }, /* y = 4000 */
    { -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402, -402 }, /* y = 5800 */
    { -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480, -480 }, /* y = 6500 */
    { -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603, -603 }, /* y = 7600 */
}; /* 0x1a526 */
/* map_engine_friction_inf at 0x1ae3c [inferred] 0.02 Nm vs rpm */
const int16_t map_engine_friction_inf_x[10] = { 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 5000, 6000 }; /* 0x1ad74 */
const int16_t map_engine_friction_inf_y[10] = { -207, -230, -255, -290, -325, -360, -400, -445, -550, -665 }; /* 0x1add8 */
/* map1d_1ae48 at 0x1ae48 */
const int16_t map1d_1ae48_x[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }; /* 0x1ad88 */
const int16_t map1d_1ae48_y[10] = { 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767 }; /* 0x1adec */
/* map1d_1ae54 at 0x1ae54 */
const int16_t map1d_1ae54_x[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }; /* 0x1ad9c */
const int16_t map1d_1ae54_y[10] = { 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767 }; /* 0x1ae00 */
/* map1d_1ae60 at 0x1ae60 */
const int16_t map1d_1ae60_x[10] = { 500, 1000, 1500, 2000, 2500, 3000, 4000, 5000, 6000, 6300 }; /* 0x1adb0 */
const int16_t map1d_1ae60_y[10] = { -725, -755, -785, -810, -860, -905, -1020, -1175, -1290, -1340 }; /* 0x1ae14 */
/* map1d_1ae6c at 0x1ae6c */
const int16_t map1d_1ae6c_x[10] = { 500, 1000, 1500, 2000, 2500, 3000, 4000, 5000, 6000, 6300 }; /* 0x1adc4 */
const int16_t map1d_1ae6c_y[10] = { -569, -600, -632, -667, -733, -790, -951, -1154, -1329, -1390 }; /* 0x1ae28 */
/* map1d_1b244 at 0x1b244 */
const int16_t map1d_1b244_x[5] = { -500, -300, -100, 0, 100 }; /* 0x1b1da */
const uint16_t map1d_1b244_y[5] = { 32768, 32768, 32768, 32768, 32768 }; /* 0x1b20c */
/* map1d_1b250 at 0x1b250 */
const int16_t map1d_1b250_x[5] = { 1000, 1500, 2000, 3000, 5000 }; /* 0x1ae78 */
const uint16_t map1d_1b250_y[5] = { 4096, 6144, 8192, 12288, 20480 }; /* 0x1b216 */
/* map_cruise_assist_soc_gain_alt at 0x1b25c [verified]  */
const int16_t map_cruise_assist_soc_gain_alt_x[5] = { 4000, 4500, 5500, 7000, 7500 }; /* 0x1b1e4 */
const uint16_t map_cruise_assist_soc_gain_alt_y[5] = { 0, 10923, 10923, 25395, 32768 }; /* 0x1b220 */
/* map_cruise_assist_soc_gain at 0x1b268 [verified]  */
const int16_t map_cruise_assist_soc_gain_x[5] = { 4000, 4500, 6000, 7000, 7500 }; /* 0x1b1ee */
const uint16_t map_cruise_assist_soc_gain_y[5] = { 0, 10923, 21845, 28399, 32768 }; /* 0x1b22a */
/* map1d_1b274 at 0x1b274 */
const int16_t map1d_1b274_x[5] = { 0, 200, 400, 600, 800 }; /* 0x1ae82 */
const uint16_t map1d_1b274_y[5] = { 0, 8192, 16384, 24576, 32768 }; /* 0x1b234 */
/* map1d_1b280 at 0x1b280 */
const int16_t map1d_1b280_x[3] = { 0, 200, 400 }; /* 0x1ae8c */
const uint16_t map1d_1b280_y[3] = { 0, 16384, 32768 }; /* 0x1b23e */
/* map_cruise_assist_alt at 0x1b28c [verified] 0.02 Nm, rpm x vacuum */
const int16_t map_cruise_assist_alt_x[20] = { 0, 500, 700, 850, 1000, 1300, 1500, 1700, 2000, 2200, 2400, 2600, 2800, 3000, 3500, 4000, 4500, 5000, 6250, 6300 }; /* 0x1ae92 */
const int16_t map_cruise_assist_alt_y[10] = { -6687, -6042, -5398, -4539, -3250, -1960, -1101, -671, -242, 0 }; /* 0x1b1f8 */
const int16_t map_cruise_assist_alt_z[10][20] = {
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -6687 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -6042 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -5398 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -4539 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -3250 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -1960 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -1101 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -671 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -242 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = 0 */
}; /* 0x1aeba */
/* map_cruise_assist at 0x1b2a0 [verified] 0.02 Nm, rpm x vacuum */
const int16_t map_cruise_assist_x[20] = { 0, 500, 700, 850, 1000, 1300, 1500, 1700, 2000, 2200, 2400, 2600, 2800, 3000, 3500, 4000, 4500, 5000, 6250, 6300 }; /* 0x1ae92 */
const int16_t map_cruise_assist_y[10] = { -6687, -6042, -5398, -4539, -3250, -1960, -1101, -671, -242, 0 }; /* 0x1b1f8 */
const int16_t map_cruise_assist_z[10][20] = {
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -6687 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -6042 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -5398 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -4539 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -3250 */
    { 0, 1432, 1023, 843, 716, 551, 477, 421, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -1960 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -1101 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -671 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = -242 */
    { 0, 2865, 2046, 1685, 1432, 1102, 955, 843, 716, 651, 597, 551, 512, 477, 409, 358, 318, 286, 229, 0 }, /* y = 0 */
}; /* 0x1b04a */
/* map_assist_cap_vs_speed_inf at 0x1b2cc [inferred]  */
const int16_t map_assist_cap_vs_speed_inf_x[6] = { 0, 50, 60, 70, 80, 90 }; /* 0x1b2b4 */
const uint16_t map_assist_cap_vs_speed_inf_y[6] = { 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x1b2c0 */
/* map_wot_assist_rpm_inf at 0x1b334 [inferred]  */
const int16_t map_wot_assist_rpm_inf_x[10] = { 500, 1000, 1500, 2000, 2500, 3000, 4000, 5000, 6250, 6300 }; /* 0x1b2f8 */
const int16_t map_wot_assist_rpm_inf_y[10] = { 4700, 4159, 3183, 2096, 1648, 1348, 984, 743, 520, 0 }; /* 0x1b30c */
/* map_wot_assist_speed_inf at 0x1b340 [inferred]  */
const int16_t map_wot_assist_speed_inf_x[10] = { 0, 10, 20, 30, 40, 50, 60, 70, 80, 200 }; /* 0x1b2e4 */
const uint16_t map_wot_assist_speed_inf_y[10] = { 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x1b320 */
/* map1d_1b364 at 0x1b364 */
const int16_t map1d_1b364_x[2] = { 6000, 16000 }; /* 0x1b354 */
const int16_t map1d_1b364_y[2] = { 1500, 3500 }; /* 0x1b358 */
/* map1d_1b370 at 0x1b370 */
const int16_t map1d_1b370_x[2] = { 16383, 16383 }; /* 0x1b34c */
const uint16_t map1d_1b370_y[2] = { 32768, 32768 }; /* 0x1b35c */
/* map1d_1b37c at 0x1b37c */
const int16_t map1d_1b37c_x[2] = { 20, 30 }; /* 0x1b350 */
const uint16_t map1d_1b37c_y[2] = { 32768, 0 }; /* 0x1b360 */
/* map1d_1b400 at 0x1b400 */
const int16_t map1d_1b400_x[15] = { 500, 1000, 1500, 2000, 2500, 3000, 4000, 5000, 6000, 7000, 7000, 7000, 7000, 7000, 7000 }; /* 0x1b3a6 */
const int16_t map1d_1b400_y[15] = { 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000, 16000 }; /* 0x1b388 */
/* map1d_1b40c at 0x1b40c */
const int16_t map1d_1b40c_x[15] = { 250, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6250, 6300 }; /* 0x1b3c4 */
const int16_t map1d_1b40c_y[15] = { 5000, 4700, 4159, 3183, 2096, 1648, 1348, 1140, 984, 856, 743, 641, 557, 520, 0 }; /* 0x1b3e2 */
/* map1d_1b62c at 0x1b62c */
const int16_t map1d_1b62c_x[10] = { 500, 950, 1000, 1250, 1500, 1750, 2000, 2500, 3000, 3500 }; /* 0x1b418 */
const int16_t map1d_1b62c_y[10] = { 0, 0, -875, -1050, -1220, -1380, -1550, -1880, -2200, -2550 }; /* 0x1b486 */
/* map1d_1b638 at 0x1b638 */
const int16_t map1d_1b638_x[5] = { 0, 1000, 1500, 2000, 2500 }; /* 0x1b616 */
const int16_t map1d_1b638_y[5] = { 0, -1000, -1500, -2000, -2500 }; /* 0x1b49a */
/* map_coast_regen_vs_speed_inf at 0x1b644 [inferred] W */
const int16_t map_coast_regen_vs_speed_inf_x[10] = { 20, 30, 40, 50, 60, 70, 80, 90, 100, 110 }; /* 0x1b42c */
const int16_t map_coast_regen_vs_speed_inf_y[10] = { 0, -1000, -1750, -2200, -2800, -3500, -4500, -5500, -3600, -2800 }; /* 0x1b4a4 */
/* map_brake_regen_vs_speed_inf at 0x1b650 [inferred] W */
const int16_t map_brake_regen_vs_speed_inf_x[10] = { 15, 20, 30, 40, 50, 60, 70, 80, 90, 100 }; /* 0x1b440 */
const int16_t map_brake_regen_vs_speed_inf_y[10] = { 0, -1900, -2500, -3650, -4400, -5150, -5800, -7200, -8400, -8500 }; /* 0x1b4b8 */
/* map1d_1b65c at 0x1b65c */
const int16_t map1d_1b65c_x[10] = { 16383, 16383, 16383, 16383, 16383, 16383, 16383, 16383, 16383, 16383 }; /* 0x1b454 */
const int16_t map1d_1b65c_y[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }; /* 0x1b4cc */
/* map1d_1b6b0 at 0x1b6b0 */
const int16_t map1d_1b6b0_x[10] = { 16383, 16383, 16383, 16383, 16383, 16383, 16383, 16383, 16383, 16383 }; /* 0x1b468 */
const int16_t map1d_1b6b0_y[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }; /* 0x1b558 */
/* map2d_1b704 at 0x1b704 */
const int16_t map2d_1b704_x[5] = { 1000, 1500, 2000, 2500, 3000 }; /* 0x1b47c */
const int16_t map2d_1b704_y[5] = { 200, 400, 600, 800, 1000 }; /* 0x1b620 */
const int16_t map2d_1b704_z[5][5] = {
    { -5000, -5000, -5000, -5000, -5000 }, /* y = 200 */
    { -5000, -5000, -5000, -5000, -5000 }, /* y = 400 */
    { -5000, -5000, -5000, -5000, -5000 }, /* y = 600 */
    { -5000, -5000, -5000, -5000, -5000 }, /* y = 800 */
    { -5000, -5000, -5000, -5000, -5000 }, /* y = 1000 */
}; /* 0x1b5e4 */
/* map1d_1ba0c at 0x1ba0c */
const int16_t map1d_1ba0c_x[6] = { -200, 0, 200, 400, 600, 800 }; /* 0x1b9e0 */
const int16_t map1d_1ba0c_y[6] = { 1000, 1000, 1000, 1000, 900, 800 }; /* 0x1b71c */
/* map1d_1ba18 at 0x1ba18 */
const int16_t map1d_1ba18_x[6] = { 0, 8, 15, 25, 35, 50 }; /* 0x1b764 */
const int16_t map1d_1ba18_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x1b9d4 */
/* map1d_1ba24 at 0x1ba24 */
const int16_t map1d_1ba24_x[6] = { 0, 150, 250, 400, 600, 800 }; /* 0x1b770 */
const uint16_t map1d_1ba24_y[6] = { 0, 0, 32768, 32768, 32768, 32768 }; /* 0x1b9ec */
/* map2d_1ba30 at 0x1ba30 */
const int16_t map2d_1ba30_x[15] = { 0, 5, 10, 15, 20, 30, 40, 50, 60, 70, 80, 90, 100, 120, 140 }; /* 0x1b746 */
const uint16_t map2d_1ba30_y[5] = { 0, 50, 500, 1000, 1000 }; /* 0x1ba02 */
const int16_t map2d_1ba30_z[5][15] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 0 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 50 */
    { 0, 0, 0, -500, -1200, -2150, -2750, -4000, -4850, -5200, -4300, -3100, -3000, -3000, -3000 }, /* y = 500 */
    { 0, 0, 0, -800, -1900, -4000, -5350, -6600, -7350, -8200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
    { 0, 0, 0, -800, -1900, -4000, -5350, -6600, -7350, -8200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
}; /* 0x1b77c */
/* map2d_1ba44 at 0x1ba44 */
const int16_t map2d_1ba44_x[15] = { 0, 5, 10, 15, 20, 30, 40, 50, 60, 70, 80, 90, 100, 120, 140 }; /* 0x1b728 */
const uint16_t map2d_1ba44_y[5] = { 0, 50, 500, 1000, 1000 }; /* 0x1b9f8 */
const int16_t map2d_1ba44_z[5][15] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 0 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 50 */
    { 0, 0, 0, 0, -1200, -2150, -2750, -4000, -4850, -5200, -4300, -3100, -3000, -3000, -3000 }, /* y = 500 */
    { 0, 0, 0, 0, -1900, -4000, -5350, -6600, -7350, -8200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
    { 0, 0, 0, 0, -1900, -4000, -5350, -6600, -7350, -8200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
}; /* 0x1b812 */
/* map2d_1ba58 at 0x1ba58 */
const int16_t map2d_1ba58_x[15] = { 0, 5, 10, 15, 20, 30, 40, 50, 60, 70, 80, 90, 100, 120, 140 }; /* 0x1b728 */
const uint16_t map2d_1ba58_y[5] = { 0, 50, 500, 1000, 1000 }; /* 0x1b9f8 */
const int16_t map2d_1ba58_z[5][15] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 0 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 50 */
    { 0, 0, 0, 0, -1200, -2150, -2750, -4000, -4850, -5200, -4300, -3100, -3000, -3000, -3000 }, /* y = 500 */
    { 0, 0, 0, 0, -1900, -3550, -4350, -5600, -6350, -7200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
    { 0, 0, 0, 0, -1900, -3550, -4350, -5600, -6350, -7200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
}; /* 0x1b8a8 */
/* map2d_1ba6c at 0x1ba6c */
const int16_t map2d_1ba6c_x[15] = { 0, 5, 10, 15, 20, 30, 40, 50, 60, 70, 80, 90, 100, 120, 140 }; /* 0x1b746 */
const uint16_t map2d_1ba6c_y[5] = { 0, 50, 500, 1000, 1000 }; /* 0x1ba02 */
const int16_t map2d_1ba6c_z[5][15] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 0 */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 50 */
    { 0, 0, 0, -500, -1200, -2150, -2750, -4000, -4850, -5200, -4300, -3100, -3000, -3000, -3000 }, /* y = 500 */
    { 0, 0, 0, -800, -1900, -3550, -4350, -5600, -6350, -7200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
    { 0, 0, 0, -800, -1900, -3550, -4350, -5600, -6350, -7200, -6800, -5600, -5500, -5500, -5500 }, /* y = 1000 */
}; /* 0x1b93e */
/* map1d_1ba98 at 0x1ba98 */
const int16_t map1d_1ba98_x[6] = { 0, 40, 60, 80, 90, 100 }; /* 0x1ba80 */
const uint16_t map1d_1ba98_y[6] = { 0, 0, 32768, 32768, 32768, 32768 }; /* 0x1ba8c */
/* map1d_1bacc at 0x1bacc */
const int16_t map1d_1bacc_x[5] = { 500, 1000, 3000, 5000, 7000 }; /* 0x1baa4 */
const uint16_t map1d_1bacc_y[5] = { 904, 1638, 4587, 7628, 10649 }; /* 0x1bab8 */
/* map1d_1bad8 at 0x1bad8 */
const int16_t map1d_1bad8_x[5] = { 500, 1000, 3000, 5000, 7000 }; /* 0x1baae */
const uint16_t map1d_1bad8_y[5] = { 904, 1638, 4587, 7628, 10649 }; /* 0x1bac2 */
const int16_t cal_1946c = 0; /* 0x1946c */
const int16_t cal_1946e = -375; /* 0x1946e */
const int16_t cal_196b8 = 7900; /* 0x196b8 */
const int16_t cal_196ba = 7500; /* 0x196ba */
const int16_t cal_19de8 = 16660; /* 0x19de8 */
const int16_t cal_19dea = 106; /* 0x19dea */
const int16_t cal_19e44 = 150; /* 0x19e44 */
const int16_t cal_19e46 = 0; /* 0x19e46 */
const int16_t cal_19e48 = 0; /* 0x19e48 */
const int16_t cal_19e6c = 0; /* 0x19e6c */
const int16_t cal_19e6e = 500; /* 0x19e6e */
const int16_t cal_19e70 = 700; /* 0x19e70 */
const int16_t cal_19e94 = 6300; /* 0x19e94 */
const int16_t cal_1ad6c = 7600; /* 0x1ad6c */
const int16_t cal_1ad6e = 3900; /* 0x1ad6e */
const int16_t cal_1ad70 = 7600; /* 0x1ad70 */
const int16_t cal_1ad72 = 3900; /* 0x1ad72 */
const int16_t cal_1b2d8 = 5700; /* 0x1b2d8 */
const int16_t cal_1b2da = 5000; /* 0x1b2da */
const int16_t cal_1b2dc = 700; /* 0x1b2dc */
const int16_t cal_1b2de = 500; /* 0x1b2de */
const int16_t cal_1b2e0 = 160; /* 0x1b2e0 */
const int16_t cal_1b2e2 = 150; /* 0x1b2e2 */
const int16_t cal_1b718 = 500; /* 0x1b718 */
const int16_t cal_1b71a = 500; /* 0x1b71a */
const int32_t cal_241b8 = 109652; /* 0x241b8 */
const int32_t cal_24204 = 109796; /* 0x24204 */
const int32_t cal_24208 = 109652; /* 0x24208 */
const int32_t cal_24254 = 109796; /* 0x24254 */
const int32_t cal_24258 = 109412; /* 0x24258 */
const int32_t cal_242a4 = 109556; /* 0x242a4 */
const int32_t cal_242a8 = 109412; /* 0x242a8 */
const int32_t cal_242f4 = 109556; /* 0x242f4 */
const int32_t cal_242f8 = 109652; /* 0x242f8 */
const int32_t cal_24344 = 109796; /* 0x24344 */

/* ===== GLOBALS USED ===== */
extern void * torque_to_load_map_list_inf[20]; /* 0x240c8 [inferred] 20 rpm-banded torque to load tables */
extern short baro_pressure_inf; /* 0xffff45ba [inferred] 0.1 mmHg */
extern short manifold_pressure_inf; /* 0xffff45c8 [inferred] 0.1 mmHg */
extern short coolant_temp_inf; /* 0xffff45f2 [inferred] 0.1 C */
extern short motor_torque_actual; /* 0xffff4632 [verified] 0x141 B4B5, 0.02 Nm */
extern short soc; /* 0xffff4646 [verified] 0x231 B2B3, 0.01 % */
extern short engine_rpm; /* 0xffff4832 [verified] crank speed */
extern short vehicle_speed; /* 0xffff48b0 [verified] km/h */
extern short map_minus_baro; /* 0xffff4bc0 [verified] 45C8 - 45BA, intake vacuum */
extern short pedal_load; /* 0xffff4cc8 [verified] 16660 = full load */
extern short idle_control_load_inf; /* 0xffff4ce0 [inferred] */
extern short driver_load_request_value; /* 0xffff4d1e [verified] compared with the EV budget load 5830 */
extern short pedal_or_cruise_load_value; /* 0xffff4d50 [verified] */
extern short engine_rpm_ima_inf; /* 0xffff5712 [inferred] */
extern short motor_cmd_max; /* 0xffff5738 [verified] 0.02 Nm */
extern short motor_cmd_min; /* 0xffff573a [verified] 0.02 Nm */
extern short pedal_blend_threshold_inf; /* 0xffff58a2 [inferred] */
extern short total_torque_demand_raw; /* 0xffff58b2 [verified] 0x12F B2B3, 0.02 Nm */
extern short motor_part_of_demand_inf; /* 0xffff58b6 [inferred] */
extern short total_torque_demand_limited; /* 0xffff58b8 [verified] after the CVT ceiling */
extern short engine_torque_demand_inf; /* 0xffff58ca [inferred] */
extern short engine_friction_torque_inf; /* 0xffff58d8 [inferred] from table 0x1AE3C */
extern short engine_torque_target; /* 0xffff58e0 [verified] 58B8 - 5908 */
extern short assist_candidate_cruise; /* 0xffff58e8 [verified] */
extern short assist_selected; /* 0xffff58f2 [verified] largest enabled candidate */
extern short assist_candidate_wot_inf; /* 0xffff58f6 [inferred] */
extern short assist_candidate_speed_inf; /* 0xffff58fc [inferred] */
extern short assist_candidate_rpm_inf; /* 0xffff5900 [inferred] */
extern short motor_demand; /* 0xffff5906 [verified] */
extern short motor_share; /* 0xffff5908 [verified] subtracted from total demand to give the engine target */
extern short regen_torque_target; /* 0xffff5926 [verified] */
extern short motor_target_unfiltered; /* 0xffff592a [verified] */
extern short torque_request_drive; /* 0xffff592c [verified] used in mode 0x40, 0.02 Nm */
extern short torque_request_115; /* 0xffff5942 [verified] final request, 0x115 B1B2, 0.02 Nm */
extern short motor_window_max; /* 0xffff594c [verified] 0.02 Nm */
extern short motor_window_min; /* 0xffff594e [verified] 0.02 Nm */
extern short motor_window2_max_inf; /* 0xffff5968 [inferred] */
extern short motor_window2_min_inf; /* 0xffff596a [inferred] */
extern short charge_torque_value_inf; /* 0xffff5984 [inferred] */
extern byte brake_switch; /* 0xffff6b46 [verified] sent as F-CAN 0x17C B4 b0 */
extern byte fuel_cut_state; /* 0xffff713f [verified] 4 = cut */
extern byte cylinder_idle_state; /* 0xffff715a [verified] 4 = all idle */
extern byte fuel_cut_reported; /* 0xffff7200 [verified] 0x17D D3 bit 0 */
extern byte pedal_pressed; /* 0xffff7802 [verified] */
extern byte ev_budget_alt_select; /* 0xffff781c [verified] with 7823 > 8 selects map 0x1BE80; cause unknown */
extern byte select_torque_drive; /* 0xffff78d3 [verified] */
extern byte ev_permit_pedal_and_regen; /* 0xffff78e7 [verified] */
extern byte ev_demand_above_budget; /* 0xffff78e8 [verified] */
extern byte ev_inhibit_regen_window; /* 0xffff78ea [verified] */
extern byte assist_permit; /* 0xffff78ec [verified] */
extern byte regen_enable; /* 0xffff7906 [verified] */
extern undefined _DAT_00024118;
extern undefined _DAT_00024168;

/* ===== OTHER FUNCTIONS CALLED ===== */
uint sat_u16(int x);
int sat_s16(int x);
int clamp_0_32767(int x);
int clamp(int x,int lo,int hi);
int min_s(int a,int b);
int max_s(int a,int b);
int interpolate(int x0,int y0,int x1,int y1,int x);
int lowpass_s16(short old,uint *fraction,short new,ushort k);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int mul_div_s32(int a,int b,int c);
int power_to_torque(short param_1,short param_2,short param_3,short param_4);
void ev_budget_to_load_and_compare(void);
void FUN_00086d80(void);
void regen_target_inf(void);
void ima_torque_drive(void);
void assist_candidates(void);
int FUN_00088908(void);
int total_torque_demand(void);
void driver_torque_demand_inf(void);
void friction_torques_inf(void);
void ima_manager(void);
