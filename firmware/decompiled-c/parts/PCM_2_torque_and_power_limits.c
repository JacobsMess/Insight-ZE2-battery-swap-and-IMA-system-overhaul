/* PCM_2_torque_and_power_limits. From 37805-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: ima_torque_limits, power_to_torque, battery_to_shaft_power, torque_windows, torque_windows_from_169_inf, total_torque_demand */

/* ===== FUNCTIONS ===== */
/* ---- ima_torque_limits at 0x8219c, called by: ima_manager */
/* [verified] assist ceiling and regen floor: min/max of own maps, 0x261 and 0x141 */

void ima_torque_limits(void)

{
 ulonglong uVar1;
 bool bVar2;
 bool bVar3;
 short new;
 short sVar6;
 int iVar4;
 int iVar5;
 map1d *pmVar7;
 undefined2 *puVar8;
 uint uVar9;
 
 sVar6 = DAT_ffff5708;
 engine_rpm_ima_inf = engine_rpm;
 DAT_ffff7805 = DAT_ffff7804;
 if ((DAT_ffff6fed == '\0') || (DAT_ffff7804 = 0, DAT_ffff6b37 != '\0' || DAT_ffff6b36 != '\0')) {
  DAT_ffff7804 = 1;
 }
 DAT_ffff7811 = 0;
 if ((DAT_ffff79f9 == '\0') || (DAT_ffff5a9a <= pedal_load)) {
  if (pedal_pressed == 0) {
   if (cal_pedal_pressed_threshold <= pedal_torque_path) {
    pedal_pressed = 1;
   }
  }
  else if (pedal_torque_path == 0) {
   pedal_pressed = 0;
  }
 }
 else if (pedal_pressed == 0) {
  if (cal_16f74 <= DAT_ffff5a9a) {
   pedal_pressed = 1;
  }
 }
 else if (DAT_ffff5a9a < cal_16f76) {
  pedal_pressed = 0;
 }
 if (DAT_ffff7803 == '\0') {
  if (cal_pedal_pressed_threshold <= pedal_torque_path) {
   DAT_ffff7803 = '\x01';
  }
 }
 else if (pedal_torque_path == 0) {
  DAT_ffff7803 = '\0';
 }
 DAT_ffff7815 = DAT_ffff7814;
 bVar2 = DAT_ffff7814 != '\0';
 DAT_ffff7814 = DAT_ffff70d4;
 if ((bVar2) && (DAT_ffff70d4 == '\0')) {
  DAT_ffff7dfc = 0;
 }
 DAT_ffff7809 = DAT_ffff70cd != '\0';
 DAT_ffff7808 = DAT_ffff7807;
 DAT_ffff7807 = fuel_cut_reported;
 DAT_ffff570a = DAT_ffff5708;
 DAT_ffff5708 = soc;
 DAT_ffff570c = soc - sVar6;
 bVar2 = DAT_ffff7806 == '\0';
 DAT_ffff7806 = '\x01';
 if ((bVar2) && ((DAT_ffff6d86 == '\0' || ((soc != 0 && (sVar6 == 0)))))) {
  DAT_ffff7806 = '\0';
 }
 if (DAT_ffff780d == '\0') {
  sVar6 = cal_16f82;
 }
 else {
  sVar6 = cal_16f84;
 }
 DAT_ffff780d = sVar6 <= soc;
 if ((bool)DAT_ffff780d) {
  iVar4 = clamp_0_32767((int)DAT_ffff5730);
  DAT_ffff570e = (short)iVar4;
  DAT_ffff780b = false;
  DAT_ffff7f12 = cal_16f86;
 }
 else {
  if (DAT_ffff786f == '\0') {
   iVar4 = clamp_0_32767((int)DAT_ffff5730);
   DAT_ffff570e = (short)iVar4;
  }
  else if (DAT_ffff7871 == '\0' && DAT_ffff786e == '\0') {
   if (DAT_ffff780c == '\0') {
    DAT_ffff570e = cal_16f80;
    DAT_ffff780c = '\x01';
   }
  }
  else {
   DAT_ffff780c = '\x01';
   iVar4 = clamp_0_32767((int)DAT_ffff5730);
   DAT_ffff570e = (short)iVar4;
  }
  if (cal_16f7a == 1) {
   uVar1 = (longlong)((int)DAT_ffff4b34 * (int)DAT_ffff4980) * 0x68db8bad;
   uVar9 = (uint)((uVar1 & 0x8000000000000000) != 0) * -2;
   iVar4 = ((uVar9 | (uVar1 & 0x4000000000000000) != 0) << 0x10 |
       ((uint)(uVar1 >> 0x20) & 0x3fffffff) >> 0xe) + (uint)((uVar9 & 0x8000) != 0);
  }
  else {
   iVar4 = (int)DAT_ffff572c;
  }
  iVar4 = clamp_0_32767(iVar4 + DAT_ffff570e);
  DAT_ffff5710 = (short)iVar4;
  if (DAT_ffff780e == '\0') {
   sVar6 = cal_16f7c;
  }
  else {
   sVar6 = cal_16f7e;
  }
  DAT_ffff780e = sVar6 <= DAT_ffff5710;
  if ((bool)DAT_ffff780e) {
   DAT_ffff780b = DAT_ffff7f12 == 0;
  }
  else {
   DAT_ffff780b = false;
   DAT_ffff7f12 = cal_16f86;
  }
 }
 if ((DAT_ffff793b == '\0') || (DAT_ffff5940 < 1)) {
  iVar4 = lookup_1d(&map1d_16fcc,(int)engine_rpm);
  DAT_ffff5726 = (ushort)iVar4;
 }
 else {
  iVar4 = lookup_1d(&map1d_16fc0,(int)engine_rpm);
  DAT_ffff5726 = (ushort)iVar4;
 }
 iVar5 = lowpass_q16(battery_power_filtered * 0x100 + (int)(short)DAT_ffff5728,(int)battery_power,
           DAT_ffff5726);
 iVar4 = iVar5;
 if (iVar5 < 0) {
  iVar4 = iVar5 + 0xff;
 }
 battery_power_filtered = (short)((uint)iVar4 >> 8);
 if (iVar5 < 0) {
  DAT_ffff5728 = ~(~(ushort)iVar5 + 1 & 0xff) + 1;
 }
 else {
  DAT_ffff5728 = (ushort)iVar5 & 0xff;
 }
 if ((DAT_ffff793b == '\0') || (DAT_ffff5940 < 1)) {
  pmVar7 = &map1d_17008;
 }
 else {
  pmVar7 = &map1d_16ffc;
 }
 iVar4 = lookup_1d(pmVar7,(int)engine_rpm);
 DAT_ffff572e = (ushort)iVar4;
 iVar4 = lowpass_s16(DAT_ffff572c,(uint *)&DAT_ffff43a8,accessory_power,DAT_ffff572e);
 iVar4 = clamp((int)(short)iVar4,(int)cal_16fe2,(int)cal_16fe4);
 DAT_ffff572c = (short)iVar4;
 DAT_ffff5730 = 0;
 iVar4 = sat_s16((int)DAT_ffff572c);
 accessory_power_filtered = (short)iVar4;
 iVar4 = lowpass_s16(DAT_ffff5736,(uint *)&DAT_ffff43bc,motor_torque_actual,cal_17ed8);
 DAT_ffff5736 = (short)iVar4;
 iVar4 = sat_s16((int)motor_torque_actual - (int)(&DAT_ffff43ac)[cal_17ed6 + -1]);
 DAT_ffff5734 = (undefined2)iVar4;
 iVar4 = 3;
 puVar8 = &DAT_ffff43b6;
 do {
  iVar4 = iVar4 + -1;
  puVar8[2] = puVar8[1];
  puVar8[1] = *puVar8;
  puVar8 = puVar8 + -2;
 } while (iVar4 != 0);
 DAT_ffff43ae = DAT_ffff43ac;
 DAT_ffff43ac = motor_torque_actual;
 iVar4 = lookup_1d(&map_assist_power_vs_motor_rpm,(int)motor_rpm);
 iVar5 = lookup_1d(&map_regen_power_vs_motor_rpm,(int)motor_rpm);
 assist_map_torque = power_to_torque((int)(short)iVar4,(int)motor_rpm,(int)cal_torque_cap_max,0);
 regen_map_torque = power_to_torque((int)(short)iVar5,(int)motor_rpm,0,(int)cal_torque_cap_min);
 assist_ceiling = assist_map_torque;
 if (torque_max_261 < assist_map_torque) {
  assist_ceiling = torque_max_261;
 }
 if (motor_torque_max < assist_ceiling) {
  assist_ceiling = motor_torque_max;
 }
 iVar4 = max_s((int)regen_map_torque,(int)torque_min_261);
 iVar4 = max_s(iVar4,(int)motor_torque_min);
 regen_floor = (short)iVar4;
 iVar4 = lookup_1d(&map1d_180b4,(int)motor_rpm);
 uVar9 = regen_floor * iVar4;
 if ((int)uVar9 < 0) {
  uVar9 = uVar9 + 0x7fff;
 }
 iVar4 = lookup_1d(&map1d_18090,(int)motor_rpm);
 iVar4 = max_s((uint)((uVar9 & 0x80000000) != 0) * -0x10000 | (uVar9 & 0x7fffffff) >> 0xf,iVar4);
 iVar4 = sat_s16(iVar4);
 DAT_ffff5742 = (short)iVar4;
 if (DAT_ffff7816 == '\0') {
  if (DAT_ffff71ee == 0) {
   if (DAT_ffff7d34 == 0) {
    pmVar7 = &map1d_18048;
    if (DAT_ffff705f == '\x04') {
     pmVar7 = &map1d_18054;
    }
    iVar4 = lookup_1d(pmVar7,(int)DAT_ffff4a8a);
    DAT_ffff573c = (short)iVar4;
    iVar4 = lookup_1d(&map1d_18078,(int)DAT_ffff573c);
    DAT_ffff5740 = (short)iVar4;
   }
   else {
    iVar4 = lookup_1d(&map1d_18060,(int)DAT_ffff4da4);
    DAT_ffff573c = (short)iVar4;
    iVar4 = lookup_1d(&map1d_18084,(int)DAT_ffff573c);
    DAT_ffff5740 = (short)iVar4;
   }
  }
  else {
   iVar4 = lookup_1d(&map1d_1806c,(int)motor_rpm);
   DAT_ffff7d34 = (short)iVar4;
   iVar4 = lookup_1d(&map1d_18060,(int)DAT_ffff4da4);
   DAT_ffff573c = (short)iVar4;
   iVar4 = lookup_1d(&map1d_18084,(int)DAT_ffff573c);
   DAT_ffff5740 = (short)iVar4;
  }
 }
 else if (DAT_ffff705f == '\x04') {
  iVar4 = lookup_1d(&map1d_1803c,(int)DAT_ffff4a8a);
  DAT_ffff573c = (short)iVar4;
 }
 else {
  iVar4 = lookup_1d(&map1d_18030,(int)DAT_ffff4a8a);
  DAT_ffff573c = (short)iVar4;
 }
 new = DAT_ffff5740;
 sVar6 = cal_torque_cap_min;
 iVar4 = (int)motor_rpm;
 if (DAT_ffff573c < iVar4) {
  DAT_ffff7816 = '\0';
  iVar4 = lookup_1d(&map1d_1809c,iVar4);
  DAT_ffff5744 = (ushort)iVar4;
  iVar4 = lowpass_s16(DAT_ffff573e,(uint *)&DAT_ffff43c0,sVar6,DAT_ffff5744);
  DAT_ffff573e = (short)iVar4;
 }
 else {
  DAT_ffff7816 = '\x01';
  if (DAT_ffff5740 < motor_torque_actual) {
   DAT_ffff573e = motor_torque_actual;
   if (0 < motor_torque_actual) {
    DAT_ffff573e = 0;
   }
  }
  else {
   iVar4 = lookup_1d(&map1d_180a8,iVar4);
   DAT_ffff5744 = (ushort)iVar4;
   iVar4 = lowpass_s16(DAT_ffff573e,(uint *)&DAT_ffff43c0,new,DAT_ffff5744);
   DAT_ffff573e = (short)iVar4;
  }
 }
 iVar4 = lookup_1d(&map1d_18168,(int)engine_rpm_ima_inf);
 bVar2 = true;
 iVar4 = max_s(iVar4,(int)DAT_ffff5742);
 DAT_ffff5746 = (short)iVar4;
 iVar4 = lookup_1d(&map1d_18174,(int)engine_rpm_ima_inf);
 iVar4 = max_s(iVar4,(int)DAT_ffff5742);
 sVar6 = (short)iVar4;
 bVar3 = true;
 if ((DAT_ffff78e0 == '\0' || DAT_ffff78df == '\0') || DAT_ffff7844 != '\0') {
  DAT_ffff7f1c = cal_180d0;
  DAT_ffff7817 = 0;
  DAT_ffff5748 = DAT_ffff5736;
  sVar6 = cal_torque_cap_min;
 }
 else {
  iVar4 = lookup_1d(&map1d_1815c,(int)baro_pressure_inf);
  if (iVar4 < map_minus_baro) {
   DAT_ffff7818 = '\x01';
  }
  else if (DAT_ffff7818 == '\0') {
   bVar3 = false;
   DAT_ffff7f1c = cal_180d0;
  }
  else if ((int)map_minus_baro <= iVar4 - cal_180c0) {
   DAT_ffff7818 = '\0';
   bVar3 = false;
   DAT_ffff7f1c = cal_180d0;
  }
  if (bVar3) {
   if ((DAT_ffff7f1c == 0) || (DAT_ffff4986 <= cal_1810c)) {
    if (cal_180c6 < baro_pressure_inf) {
     iVar4 = (int)DAT_ffff5748;
     DAT_ffff7819 = '\x01';
     if (DAT_ffff7f14 == 0) {
      DAT_ffff7f14 = cal_180c8;
      iVar5 = sat_s16(iVar4 + cal_180c4);
      DAT_ffff5748 = (short)iVar5;
     }
     iVar4 = min_s(iVar4,(int)DAT_ffff5746);
     DAT_ffff574c = (short)iVar4;
     bVar2 = false;
    }
    else if (DAT_ffff7123 == '\0') {
     if (DAT_ffff7f18 == 0) {
      iVar4 = (int)DAT_ffff5748;
      DAT_ffff7819 = '\x01';
      if (DAT_ffff7f14 == 0) {
       DAT_ffff7f14 = cal_180c8;
       iVar5 = sat_s16(iVar4 + cal_180c4);
       DAT_ffff5748 = (short)iVar5;
      }
      iVar4 = min_s(iVar4,(int)DAT_ffff5746);
      DAT_ffff574c = (short)iVar4;
      bVar2 = false;
     }
     else {
      DAT_ffff7817 = 1;
     }
    }
    else {
     DAT_ffff7f18 = cal_180cc;
     DAT_ffff7817 = 1;
    }
   }
   else {
    bVar3 = false;
   }
  }
  if (!bVar3) {
   iVar4 = lookup_1d(&map1d_18150,(int)baro_pressure_inf);
   if (iVar4 < map_minus_baro) {
    DAT_ffff7f1a = cal_180ce;
   }
   else if (DAT_ffff7f1a == 0) {
    DAT_ffff7817 = 0;
   }
   DAT_ffff5748 = DAT_ffff5736;
  }
 }
 if (bVar2) {
  iVar4 = lookup_1d(&map1d_18180,(int)engine_rpm_ima_inf);
  DAT_ffff574e = (ushort)iVar4;
  iVar4 = lowpass_s16(DAT_ffff574a,(uint *)&DAT_ffff43c4,sVar6,DAT_ffff574e);
  DAT_ffff574a = (short)iVar4;
  if (DAT_ffff7819 == '\0') {
   DAT_ffff7819 = '\0';
   DAT_ffff574c = DAT_ffff574a;
  }
  else if (DAT_ffff7f16 == 0) {
   DAT_ffff7f16 = cal_180ca;
   if ((int)DAT_ffff574a < (int)DAT_ffff574c - (int)cal_180c2) {
    iVar4 = sat_s16((int)DAT_ffff574c - (int)cal_180c2);
    DAT_ffff574c = (short)iVar4;
   }
   else {
    DAT_ffff7819 = '\0';
    DAT_ffff574c = DAT_ffff574a;
   }
  }
 }
 bVar2 = true;
 if (DAT_ffff78d1 == '\0') {
  DAT_ffff781a = '\0';
  if (select_torque_drive == 0 && select_torque_idle == 0) {
   bVar2 = false;
   DAT_ffff5750 = cal_torque_cap_min;
  }
 }
 else if (DAT_ffff781a == '\0') {
  DAT_ffff781a = '\x01';
  iVar4 = lookup_1d(&map1d_181b4,(int)coolant_temp_inf);
  bVar2 = false;
  DAT_ffff5750 = (short)iVar4;
 }
 if (bVar2) {
  iVar4 = lookup_1d(&map1d_181c0,(int)engine_rpm);
  DAT_ffff5752 = (ushort)iVar4;
  iVar5 = lowpass_q16(DAT_ffff5750 * 0x100 + (int)(short)DAT_ffff5754,(int)cal_torque_cap_min,
            DAT_ffff5752);
  iVar4 = iVar5;
  if (iVar5 < 0) {
   iVar4 = iVar5 + 0xff;
  }
  DAT_ffff5750 = (short)((uint)iVar4 >> 8);
  if (iVar5 < 0) {
   DAT_ffff5754 = ~(~(ushort)iVar5 + 1 & 0xff) + 1;
  }
  else {
   DAT_ffff5754 = (ushort)iVar5 & 0xff;
  }
 }
 if ((DAT_ffff7804 & DAT_ffff71ee & DAT_ffff7805 == '\0') == 0) {
  sVar6 = -0x8000;
  if (DAT_ffff7d36 != 0) {
   iVar4 = lookup_1d(&map1d_18200,(int)motor_rpm);
   sVar6 = (short)iVar4;
  }
 }
 else {
  iVar4 = lookup_1d(&map1d_181f4,(int)motor_rpm);
  DAT_ffff7d36 = (short)iVar4;
  iVar4 = lookup_1d(&map1d_18200,(int)motor_rpm);
  sVar6 = (short)iVar4;
 }
 motor_cmd_max = assist_ceiling;
 bVar2 = false;
 if (select_torque_drive == 0) {
  if (select_torque_idle == 0) {
   if (select_torque_auto_stop == 0 && select_torque_start == 0) {
    motor_cmd_min = 0;
   }
   else {
    motor_cmd_min = regen_floor;
   }
  }
  else if (DAT_ffff78e1 == '\0') {
   bVar2 = true;
  }
  else {
   motor_cmd_min = regen_floor;
  }
 }
 else {
  bVar2 = true;
 }
 DAT_ffff5756 = sVar6;
 if (bVar2) {
  iVar4 = max_s((int)DAT_ffff573e,(int)DAT_ffff574c);
  iVar4 = max_s(iVar4,(int)DAT_ffff5750);
  iVar4 = max_s(iVar4,(int)DAT_ffff5756);
  if (iVar4 < DAT_ffff5742) {
   motor_cmd_min = DAT_ffff5742;
  }
  else {
   motor_cmd_min = (short)iVar4;
  }
 }
 if (((((pedal_pressed & DAT_ffff6e9c == '\0' & DAT_ffff789f & brake_switch == 0) != 0) &&
    (DAT_ffff5722 <= (ushort)cal_16f92)) && (cal_16f8a <= vehicle_speed)) &&
   (((ushort)cal_16f90 <= DAT_ffff4608 && (DAT_ffff4608 <= (ushort)cal_16f8e)))) {
  if (DAT_ffff6cc4 == '\0' && DAT_ffff6cc9 == '\0') {
   if ((DAT_ffff7d32 == 0) &&
     ((DAT_ffff7812 == '\0' ||
     ((int)((uint)DAT_ffff571e - (uint)DAT_ffff571c) <= (int)(uint)(ushort)cal_16f8c)))) {
    DAT_ffff7812 = '\x01';
    if (DAT_ffff7813 == '\0') {
     DAT_ffff571e = DAT_ffff4608;
     DAT_ffff571c = DAT_ffff4608;
     DAT_ffff43a4 = 0;
     DAT_ffff5718 = 0;
    }
    else {
     if (DAT_ffff571e < DAT_ffff4608) {
      DAT_ffff571e = DAT_ffff4608;
     }
     if (DAT_ffff4608 < DAT_ffff571c) {
      DAT_ffff571c = DAT_ffff4608;
     }
    }
    if (DAT_ffff5718 != -1) {
     DAT_ffff5718 = DAT_ffff5718 + 1;
    }
    DAT_ffff43a4 = add_sat_u32(DAT_ffff43a4,(uint)DAT_ffff4608);
    if (DAT_ffff5718 == cal_16f9e) {
     uVar9 = DAT_ffff43a4;
     if (DAT_ffff5718 != 0) {
      uVar9 = DAT_ffff43a4 / (ushort)DAT_ffff5718;
     }
     if (0xffff < uVar9) {
      uVar9 = 0xffffffff;
     }
     DAT_ffff5720 = (undefined2)uVar9;
     iVar4 = sat_s16((uVar9 & 0xffff) - (uint)DAT_ffffad56);
     DAT_ffff5716 = (short)iVar4;
     iVar4 = abs_s16((int)DAT_ffff5716);
     if ((int)(uint)(ushort)cal_16f94 < (int)(short)iVar4) {
      DAT_ffff571a = cal_16f98;
     }
     else if ((int)(uint)(ushort)cal_16f96 < (int)(short)iVar4) {
      DAT_ffff571a = cal_16f9c;
     }
     else {
      DAT_ffff571a = cal_16f9a;
     }
     iVar4 = clamp((int)DAT_ffff5716,-(uint)DAT_ffff571a,(uint)DAT_ffff571a);
     DAT_ffff5714 = (short)iVar4;
     uVar9 = sat_u16((uint)DAT_ffffad56 + (int)DAT_ffff5714);
     DAT_ffffad56 = (ushort)uVar9;
     DAT_ffff7813 = '\0';
     uVar9 = (uint)DAT_ffff4608;
    }
    else {
     DAT_ffff7813 = '\x01';
     uVar9 = (uint)DAT_ffff4608;
    }
    goto LAB_00082d20;
   }
  }
  else {
   DAT_ffff7d32 = cal_16f88;
  }
 }
 DAT_ffff7812 = '\0';
 DAT_ffff7813 = '\0';
 uVar9 = (uint)DAT_ffff4608;
LAB_00082d20:
 uVar9 = sat_u16(uVar9 - DAT_ffffad56);
 DAT_ffff5722 = (ushort)uVar9;
 DAT_ffff7810 = DAT_ffff780f;
 DAT_ffff780f = DAT_ffff7158;
 if (select_torque_start == 0) {
  if (DAT_ffffb2da != '\0' || DAT_ffff6e9c != '\0') {
   DAT_ffff780a = 0;
  }
 }
 else {
  DAT_ffff780a = 1;
 }
 return;
}

/* ---- power_to_torque at 0x82f76, called by: FUN_0008695e, charge_torque_inf, ima_torque_idle_start_stop, ima_torque_limits, regen_target_inf, torque_windows, torque_windows_from_169_inf */
/* [verified] T[0.02 Nm] = 477.46 * P[W] / n[rpm] */

int power_to_torque(short param_1,short param_2,short param_3,short param_4)

{
 int iVar1;
 int iVar2;
 int iVar3;
 int iVar4;
 
 iVar2 = (int)param_1;
 iVar4 = (int)param_3;
 iVar3 = (int)param_4;
 if (param_2 == 0) {
  if (iVar2 == 0) {
   iVar1 = 0;
  }
  else {
   iVar1 = iVar3;
   if (0 < iVar2) {
    iVar1 = iVar4;
   }
  }
 }
 else {
  iVar2 = mul_div_s32((int)cal_power_to_torque_factor,iVar2 * 0x32,(int)param_2 << 10);
  iVar2 = sat_s16(iVar2);
  iVar1 = (int)(short)iVar2;
  if (iVar4 < iVar1) {
   iVar1 = iVar4;
  }
  else if (iVar1 < iVar3) {
   iVar1 = iVar3;
  }
 }
 return iVar1;
}

/* ---- battery_to_shaft_power at 0x82e44, called by: charge_torque_inf, ima_torque_idle_start_stop, torque_windows, torque_windows_from_169_inf */
/* [verified] battery power through the efficiency maps (power, HV volts, motor rpm) */

int battery_to_shaft_power(short param_1,short param_2,short param_3)

{
 int iVar1;
 int y1;
 int iVar2;
 int x;
 int x_00;
 int y;
 
 x_00 = (int)param_2;
 x = (int)param_3;
 if (cal_17014 < x_00) {
  if (x_00 < cal_17018) {
   iVar2 = 1;
   y = (int)param_1;
   iVar1 = x;
   do {
    if (x_00 == *(short *)((int)&map1d_17008.y + iVar2 * 2 + 2)) {
     iVar1 = lookup_2d(*(map2d **)(&DAT_00023f34 + iVar2 * 4),x,y);
     iVar2 = 0xff;
    }
    else if (x_00 <= (&cal_17014)[iVar2]) {
     iVar1 = lookup_2d(*(map2d **)(&DAT_00023f34 + iVar2 * 4),x,y);
     y1 = lookup_2d((map2d *)(&cal_23f38)[iVar2],x,y);
     iVar1 = interpolate((int)*(short *)((int)&map1d_17008.y + iVar2 * 2 + 2),iVar1,
               (int)(&cal_17014)[iVar2],y1,x_00);
     iVar2 = 0xff;
    }
    iVar2 = iVar2 + 1;
   } while (iVar2 < 3);
  }
  else {
   iVar1 = lookup_2d((map2d *)cal_23f40,x,(int)param_1);
  }
 }
 else {
  iVar1 = lookup_2d((map2d *)cal_23f38,x,(int)param_1);
 }
 return iVar1;
}

/* ---- torque_windows at 0x89654, called by: ima_manager */
/* [verified] motor torque windows 594C/594E and the EV torque budget */

void torque_windows(void)

{
 short sVar3;
 short extraout_r0;
 int iVar1;
 short extraout_r0_00;
 int iVar2;
 map2d *map;
 int x;
 
 torque_windows_from_169_inf();
 charge_torque_inf();
 if (torque_request_zero == 0) {
  iVar1 = sat_s16((int)battery_power_cap_assist - (int)accessory_power_filtered);
  sVar3 = battery_to_shaft_power((int)(short)iVar1,(int)hv_voltage,(int)motor_rpm);
  DAT_ffff5946 = power_to_torque((int)sVar3,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
  iVar1 = sat_s16((int)battery_power_cap_regen - (int)accessory_power_filtered);
  sVar3 = battery_to_shaft_power((int)(short)iVar1,(int)hv_voltage,(int)motor_rpm);
  DAT_ffff5950 = power_to_torque((int)sVar3,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
 }
 else {
  DAT_ffff5946 = 0;
  DAT_ffff5950 = 0;
 }
 iVar1 = sat_s16((int)battery_power_cap_assist - (int)battery_power_filtered);
 extraout_r0 = (short)iVar1;
 DAT_ffff5956 = extraout_r0;
 if ((DAT_ffff78db == '\0') || (DAT_ffff7965 == '\x02')) {
  DAT_ffff5958 = 0;
  DAT_ffff43ec = 0;
 }
 else {
  if (DAT_ffff5760 == 0x10) {
   DAT_ffff5954 = DAT_ffff5768;
   DAT_ffff5952 = DAT_ffff576a;
  }
  else {
   iVar1 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
   DAT_ffff5954 = (short)iVar1;
   iVar1 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
   DAT_ffff5952 = (short)iVar1;
  }
  DAT_ffff5958 = FUN_00082d72(&DAT_ffff43ec,(int)DAT_ffff5956,(int)DAT_ffff5954,(int)DAT_ffff5952,
                0,(int)cal_1bcec,0);
 }
 iVar1 = sat_s16((int)battery_power_cap_regen - (int)battery_power_filtered);
 extraout_r0_00 = (short)iVar1;
 DAT_ffff595e = extraout_r0_00;
 if ((DAT_ffff78db == '\0') || (DAT_ffff7965 == '\x01')) {
  DAT_ffff5960 = 0;
  DAT_ffff43f0 = 0;
 }
 else {
  if (DAT_ffff5760 == 0x20) {
   DAT_ffff595c = DAT_ffff5768;
   DAT_ffff595a = DAT_ffff576a;
  }
  else {
   iVar1 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
   DAT_ffff595c = (short)iVar1;
   iVar1 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
   DAT_ffff595a = (short)iVar1;
  }
  DAT_ffff5960 = FUN_00082d72(&DAT_ffff43f0,(int)DAT_ffff595e,(int)DAT_ffff595c,(int)DAT_ffff595a,
                (int)cal_1bcee,0,0);
 }
 iVar1 = sat_s16((int)DAT_ffff5946 + (int)DAT_ffff5958);
 DAT_ffff5948 = (short)iVar1;
 iVar2 = sat_s16((int)DAT_ffff5950 + (int)DAT_ffff5960);
 x = (int)(short)iVar2;
 iVar1 = (int)DAT_ffff5948;
 if (iVar1 < x) {
  if (DAT_ffff5958 < 0) {
   DAT_ffff7965 = 1;
   x = iVar1;
  }
  else {
   DAT_ffff7965 = 2;
   iVar1 = x;
  }
 }
 else {
  DAT_ffff7965 = 0;
 }
 DAT_ffff594a = (short)iVar2;
 iVar1 = clamp(iVar1,(int)motor_window2_min_inf,(int)motor_window2_max_inf);
 motor_window_max = (short)iVar1;
 iVar1 = clamp(x,(int)motor_window2_min_inf,(int)motor_window2_max_inf);
 if ((ev_budget_alt_select == 0) || (DAT_ffff7823 < 9)) {
  map = &map_ev_power_budget_alt;
 }
 else {
  map = &map_ev_power_budget;
 }
 motor_window_min = (short)iVar1;
 iVar1 = lookup_2d(map,(int)vehicle_speed,(int)soc);
 ev_torque_budget_raw = power_to_torque((int)(short)iVar1,(int)engine_rpm,(int)motor_cmd_max,0);
 if (DAT_ffff7967 == '\0') {
  sVar3 = cal_1bd5e;
 }
 else {
  sVar3 = cal_1bd60;
 }
 DAT_ffff7967 = sVar3 <= soc;
 if (DAT_ffff7968 == '\0') {
  sVar3 = cal_1bd62;
 }
 else {
  sVar3 = cal_1bd64;
 }
 DAT_ffff7968 = sVar3 <= coolant_temp_inf;
 if ((DAT_ffff7836 == '\0' && (bool)DAT_ffff7967) && (bool)DAT_ffff7968) {
  iVar1 = min_s((int)ev_torque_budget_raw,(int)motor_window_max);
  ev_torque_budget = (short)iVar1;
 }
 else {
  ev_torque_budget = charge_torque_value_inf;
 }
 return;
}

/* ---- torque_windows_from_169_inf at 0x89934, called by: torque_windows */
/* [inferred] windows 5968/596A */

void torque_windows_from_169_inf(void)

{
 short sVar1;
 short extraout_r0;
 short extraout_r0_00;
 short extraout_r0_01;
 int iVar2;
 int iVar3;
 
 if (torque_request_zero == 0) {
  if (DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') {
   iVar2 = (int)battery_discharge_limit_169;
   iVar3 = (int)battery_charge_limit_169;
  }
  else {
   iVar2 = 0;
   iVar3 = 0;
  }
  iVar2 = sat_s16(iVar2 - accessory_power_filtered);
  iVar3 = sat_s16(iVar3 - accessory_power_filtered);
  sVar1 = battery_to_shaft_power((int)(short)iVar2,(int)hv_voltage,(int)motor_rpm);
  DAT_ffff5962 = power_to_torque((int)sVar1,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
  sVar1 = battery_to_shaft_power((int)(short)iVar3,(int)hv_voltage,(int)motor_rpm);
  DAT_ffff596c = power_to_torque((int)sVar1,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
 }
 else {
  DAT_ffff596c = 0;
  DAT_ffff5962 = 0;
 }
 iVar2 = 0;
 if (DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') {
  iVar2 = (int)battery_discharge_limit_169;
 }
 iVar2 = sat_s16(iVar2 - battery_power_filtered);
 extraout_r0 = (short)iVar2;
 DAT_ffff5972 = extraout_r0;
 if ((DAT_ffff78da == '\0') || (DAT_ffff7966 == '\x02')) {
  DAT_ffff5974 = 0;
  DAT_ffff43f4 = 0;
 }
 else {
  if (DAT_ffff5760 == 0x40) {
   DAT_ffff5970 = DAT_ffff5768;
   DAT_ffff596e = DAT_ffff576a;
  }
  else {
   iVar2 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
   DAT_ffff5970 = (short)iVar2;
   iVar2 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
   DAT_ffff596e = (short)iVar2;
  }
  DAT_ffff5974 = FUN_00082d72(&DAT_ffff43f4,(int)DAT_ffff5972,(int)DAT_ffff5970,(int)DAT_ffff596e,
                0,(int)cal_1bd40,0);
 }
 iVar2 = 0;
 if (DAT_ffff7939 == '\0' && DAT_ffff7948 == '\0') {
  iVar2 = (int)battery_charge_limit_169;
 }
 iVar2 = sat_s16(iVar2 - battery_power_filtered);
 extraout_r0_00 = (short)iVar2;
 DAT_ffff597a = extraout_r0_00;
 if ((DAT_ffff78da == '\0') || (DAT_ffff7966 == '\x01')) {
  DAT_ffff597c = 0;
  DAT_ffff43f8 = 0;
 }
 else {
  if (DAT_ffff5760 == 0x80) {
   DAT_ffff5978 = DAT_ffff5768;
   DAT_ffff5976 = DAT_ffff576a;
  }
  else {
   iVar2 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
   DAT_ffff5978 = (short)iVar2;
   iVar2 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
   DAT_ffff5976 = (short)iVar2;
  }
  DAT_ffff597c = FUN_00082d72(&DAT_ffff43f8,(int)DAT_ffff597a,(int)DAT_ffff5978,(int)DAT_ffff5976,
                (int)cal_1bd5c,0,0);
 }
 iVar2 = sat_s16((int)DAT_ffff5962 + (int)DAT_ffff5974);
 DAT_ffff5964 = (short)iVar2;
 iVar2 = sat_s16((int)DAT_ffff596c + (int)DAT_ffff597c);
 extraout_r0_01 = (short)iVar2;
 DAT_ffff5966 = extraout_r0_01;
 motor_window2_min_inf = extraout_r0_01;
 if (DAT_ffff5964 < extraout_r0_01) {
  if (DAT_ffff5974 < 0) {
   motor_window2_max_inf = DAT_ffff5964;
   motor_window2_min_inf = DAT_ffff5964;
   DAT_ffff7966 = 1;
  }
  else {
   DAT_ffff7966 = 2;
   motor_window2_max_inf = extraout_r0_01;
  }
 }
 else {
  motor_window2_max_inf = DAT_ffff5964;
  DAT_ffff7966 = 0;
 }
 return;
}

/* ---- total_torque_demand at 0x88a26, called by: ima_torque_drive */
/* [verified] clamps total demand to the CVT ceiling, writes FFFF58B8 */

int total_torque_demand(void)

{
 int iVar1;
 int local_c;
 
 if (regen_enable == 0) {
  engine_part_of_demand_inf = engine_torque_demand_inf;
  if (assist_permit == 0) {
   motor_part_of_demand_inf = 0;
  }
  else {
   iVar1 = clamp((int)assist_selected,0,0x7fff);
   motor_part_of_demand_inf = (short)iVar1;
  }
 }
 else {
  engine_part_of_demand_inf = DAT_ffff58c8;
  motor_part_of_demand_inf = regen_torque_target;
 }
 iVar1 = sat_s16((int)engine_part_of_demand_inf + (int)motor_part_of_demand_inf);
 total_torque_demand_raw = (short)iVar1;
 local_c = (int)total_torque_demand_raw;
 if (DAT_ffff6d4b == '\0') {
  DAT_ffff7d7a = cal_19470;
 }
 else if (DAT_ffff7d7a != 0) {
  if (cvt_echo_total_demand < local_c) {
   DAT_ffff78eb = 1;
   DAT_ffff5844 = cvt_echo_total_demand;
   local_c = (int)cvt_echo_total_demand;
   goto LAB_00088ab0;
  }
 }
 DAT_ffff78eb = 0;
LAB_00088ab0:
 if (vsa_status == 1) {
  DAT_ffff58ba = demand_floor_45xx_inf;
  if (demand_floor_45xx_inf < local_c) {
   DAT_ffff790b = 0;
   DAT_ffff7909 = 0;
   DAT_ffff790a = 0;
  }
  else {
   DAT_ffff7909 = 1;
   DAT_ffff790a = 0;
   DAT_ffff790b = 1;
   local_c = (int)demand_floor_45xx_inf;
  }
 }
 else if (vsa_status == 2) {
  iVar1 = lookup_1d(&map1d_19e38,(int)engine_rpm_ima_inf);
  DAT_ffff58bc = (short)iVar1;
  iVar1 = clamp((int)demand_floor_45xx_inf,(int)DAT_ffff58bc,0x7fff);
  DAT_ffff58ba = (short)iVar1;
  if (local_c < DAT_ffff58ba) {
   DAT_ffff790b = 0;
   DAT_ffff7909 = 0;
   DAT_ffff790a = 0;
  }
  else {
   DAT_ffff7909 = 0;
   DAT_ffff790b = 1;
   DAT_ffff790a = 1;
   local_c = (int)DAT_ffff58ba;
  }
 }
 else {
  DAT_ffff790b = 0;
  DAT_ffff7909 = 0;
  DAT_ffff790a = 0;
 }
 if (DAT_ffff6cc4 == '\0') {
  iVar1 = min_s(local_c,(int)cvt_torque_ceiling);
  total_torque_demand_limited = (short)iVar1;
  return iVar1;
 }
 if (DAT_ffff71b8 == '\0') {
  iVar1 = clamp(local_c,(int)DAT_ffff58de,(int)cvt_torque_ceiling);
  total_torque_demand_limited = (short)iVar1;
  return iVar1;
 }
 iVar1 = clamp(local_c,(int)DAT_ffff58dc,(int)cvt_torque_ceiling);
 total_torque_demand_limited = (short)iVar1;
 return iVar1;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map1d_16fc0 at 0x16fc0 */
const int16_t map1d_16fc0_x[5] = { 750, 1500, 2000, 5000, 6300 }; /* 0x16fa2 */
const uint16_t map1d_16fc0_y[5] = { 65535, 65535, 65535, 65535, 65535 }; /* 0x16fac */
/* map1d_16fcc at 0x16fcc */
const int16_t map1d_16fcc_x[5] = { 750, 1500, 2000, 5000, 6300 }; /* 0x16fa2 */
const uint16_t map1d_16fcc_y[5] = { 65535, 65535, 65535, 65535, 65535 }; /* 0x16fb6 */
/* map1d_16ffc at 0x16ffc */
const int16_t map1d_16ffc_x[5] = { 750, 1500, 2000, 5000, 6300 }; /* 0x16fd8 */
const uint16_t map1d_16ffc_y[5] = { 65535, 65535, 65535, 65535, 65535 }; /* 0x16fe6 */
/* map1d_17008 at 0x17008 */
const int16_t map1d_17008_x[5] = { 750, 1500, 2000, 5000, 6300 }; /* 0x16fd8 */
const uint16_t map1d_17008_y[5] = { 131, 131, 819, 819, 819 }; /* 0x16ff0 */
/* map1d_18030 at 0x18030 */
const int16_t map1d_18030_x[8] = { 750, 750, 1000, 1250, 1500, 1500, 1500, 1500 }; /* 0x17f5c */
const int16_t map1d_18030_y[8] = { 720, 720, 970, 1220, 1470, 1470, 1470, 1470 }; /* 0x17eda */
/* map1d_1803c at 0x1803c */
const int16_t map1d_1803c_x[8] = { 750, 750, 1000, 1100, 1500, 1500, 1500, 1500 }; /* 0x17f6c */
const int16_t map1d_1803c_y[8] = { 650, 650, 900, 1000, 1000, 1000, 1000, 1000 }; /* 0x17eea */
/* map1d_18048 at 0x18048 */
const int16_t map1d_18048_x[8] = { 750, 750, 1100, 1300, 1500, 1500, 1500, 1500 }; /* 0x17f7c */
const int16_t map1d_18048_y[8] = { 550, 550, 900, 1100, 1100, 1100, 1100, 1100 }; /* 0x17efa */
/* map1d_18054 at 0x18054 */
const int16_t map1d_18054_x[8] = { 750, 750, 1000, 1100, 1500, 1500, 1500, 1500 }; /* 0x17f8c */
const int16_t map1d_18054_y[8] = { 550, 550, 800, 900, 900, 900, 900, 900 }; /* 0x17f0a */
/* map1d_18060 at 0x18060 */
const int16_t map1d_18060_x[8] = { 650, 1000, 1350, 1800, 2000, 2000, 2000, 2000 }; /* 0x17f9c */
const int16_t map1d_18060_y[8] = { 650, 1000, 1350, 1800, 2000, 2000, 2000, 2000 }; /* 0x17f1a */
/* map1d_1806c at 0x1806c */
const int16_t map1d_1806c_x[5] = { 750, 1500, 3000, 4500, 6500 }; /* 0x17fac */
const int16_t map1d_1806c_y[5] = { 100, 100, 100, 100, 100 }; /* 0x17f2a */
/* map1d_18078 at 0x18078 */
const int16_t map1d_18078_x[5] = { 750, 900, 1100, 1200, 1500 }; /* 0x17fb6 */
const int16_t map1d_18078_y[5] = { -250, -250, -250, -250, -250 }; /* 0x17fde */
/* map1d_18084 at 0x18084 */
const int16_t map1d_18084_x[5] = { 750, 800, 900, 1250, 1500 }; /* 0x17fc0 */
const int16_t map1d_18084_y[5] = { -600, -600, -600, -600, -600 }; /* 0x17fe8 */
/* map1d_18090 at 0x18090 */
const int16_t map1d_18090_x[10] = { 0, 400, 720, 1000, 2000, 3000, 4000, 5000, 6000, 6500 }; /* 0x17fca */
const int16_t map1d_18090_y[10] = { 0, 0, -1000, -6150, -6150, -6150, -6150, -6150, -6150, -6150 }; /* 0x17ff2 */
/* map1d_1809c at 0x1809c */
const int16_t map1d_1809c_x[5] = { 600, 750, 1500, 3000, 6300 }; /* 0x17f34 */
const uint16_t map1d_1809c_y[5] = { 79, 328, 328, 3604, 10158 }; /* 0x18006 */
/* map1d_180a8 at 0x180a8 */
const int16_t map1d_180a8_x[5] = { 650, 700, 1000, 1200, 2000 }; /* 0x17f3e */
const uint16_t map1d_180a8_y[5] = { 65535, 16384, 4588, 5898, 11796 }; /* 0x18010 */
/* map1d_180b4 at 0x180b4 */
const int16_t map1d_180b4_x[10] = { 0, 400, 720, 1000, 2000, 3000, 4000, 5000, 6000, 6500 }; /* 0x17f48 */
const uint16_t map1d_180b4_y[10] = { 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x1801a */
/* map1d_18150 at 0x18150 */
const int16_t map1d_18150_x[4] = { 3900, 5400, 6300, 7600 }; /* 0x180dc */
const int16_t map1d_18150_y[4] = { -2125, -2500, -2700, -3000 }; /* 0x1810e */
/* map1d_1815c at 0x1815c */
const int16_t map1d_1815c_x[4] = { 3900, 5400, 6300, 7600 }; /* 0x180dc */
const int16_t map1d_1815c_y[4] = { -1393, -1280, -1200, -1000 }; /* 0x18116 */
/* map1d_18168 at 0x18168 */
const int16_t map1d_18168_x[10] = { 0, 500, 750, 1000, 3000, 7000, 7000, 7000, 7000, 7000 }; /* 0x180e4 */
const int16_t map1d_18168_y[10] = { 0, 0, -500, -500, -500, -500, -500, -500, -500, -500 }; /* 0x1811e */
/* map1d_18174 at 0x18174 */
const int16_t map1d_18174_x[10] = { 0, 500, 750, 1000, 3000, 7000, 7000, 7000, 7000, 7000 }; /* 0x180f8 */
const int16_t map1d_18174_y[10] = { 0, 0, -1000, -1000, -1000, -1000, -1000, -1000, -1000, -1000 }; /* 0x18132 */
/* map1d_18180 at 0x18180 */
const int16_t map1d_18180_x[5] = { 600, 750, 900, 1500, 5000 }; /* 0x180d2 */
const uint16_t map1d_18180_y[5] = { 39, 131, 131, 918, 8192 }; /* 0x18146 */
/* map1d_181b4 at 0x181b4 */
const int16_t map1d_181b4_x[5] = { -200, 0, 400, 600, 800 }; /* 0x181a0 */
const int16_t map1d_181b4_y[5] = { 0, 0, 0, 0, 0 }; /* 0x18196 */
/* map1d_181c0 at 0x181c0 */
const int16_t map1d_181c0_x[5] = { 750, 1500, 3000, 4500, 6500 }; /* 0x1818c */
const uint16_t map1d_181c0_y[5] = { 512, 512, 512, 512, 512 }; /* 0x181aa */
/* map1d_181f4 at 0x181f4 */
const int16_t map1d_181f4_x[5] = { 1000, 2000, 3000, 4000, 5000 }; /* 0x181d6 */
const int16_t map1d_181f4_y[5] = { 100, 150, 200, 250, 300 }; /* 0x181cc */
/* map1d_18200 at 0x18200 */
const int16_t map1d_18200_x[5] = { 500, 750, 1000, 1250, 1500 }; /* 0x181e0 */
const int16_t map1d_18200_y[5] = { 0, 0, 0, -250, -500 }; /* 0x181ea */
/* map_assist_power_vs_motor_rpm at 0x18250 [verified] W vs rpm */
const int16_t map_assist_power_vs_motor_rpm_x[8] = { 500, 1000, 1500, 3000, 3500, 6000, 6200, 6300 }; /* 0x1820c */
const int16_t map_assist_power_vs_motor_rpm_y[8] = { 4974, 9215, 10000, 10000, 8939, 6996, 6763, 0 }; /* 0x1822c */
/* map_regen_power_vs_motor_rpm at 0x1825c [verified] W vs rpm */
const int16_t map_regen_power_vs_motor_rpm_x[8] = { 500, 1000, 1500, 2000, 2500, 6000, 6200, 6300 }; /* 0x1821c */
const int16_t map_regen_power_vs_motor_rpm_y[8] = { -5236, -9215, -14000, -14000, -13118, -6996, -6471, 0 }; /* 0x1823c */
/* map1d_19e38 at 0x19e38 */
const int16_t map1d_19e38_x[6] = { 0, 1000, 2000, 3000, 4000, 7000 }; /* 0x19e20 */
const int16_t map1d_19e38_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x19e2c */
/* map1d_1bd44 at 0x1bd44 */
const int16_t map1d_1bd44_x[10] = { 0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 7500 }; /* 0x1bd18 */
const int16_t map1d_1bd44_y[10] = { 131, 131, 131, 131, 131, 131, 131, 131, 131, 131 }; /* 0x1bcf0 */
/* map1d_1bd50 at 0x1bd50 */
const int16_t map1d_1bd50_x[10] = { 0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 7500 }; /* 0x1bd2c */
const int16_t map1d_1bd50_y[10] = { 1638, 1638, 1638, 1638, 1638, 1638, 1638, 1638, 1638, 1638 }; /* 0x1bd04 */
/* map_ev_power_budget at 0x1be6c [verified] W, speed x SOC */
const int16_t map_ev_power_budget_x[10] = { 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 }; /* 0x1be2e */
const int16_t map_ev_power_budget_y[5] = { 4000, 4500, 6000, 7000, 8000 }; /* 0x1be56 */
const int16_t map_ev_power_budget_z[5][10] = {
    { 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 4000 */
    { 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 4500 */
    { 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 6000 */
    { 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000, 6000 }, /* y = 7000 */
    { 8000, 8000, 8000, 8000, 8000, 8000, 8000, 8000, 8000, 8000 }, /* y = 8000 */
}; /* 0x1bd66 */
/* map_ev_power_budget_alt at 0x1be80 [verified] W, speed x SOC */
const int16_t map_ev_power_budget_alt_x[10] = { 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 }; /* 0x1be42 */
const int16_t map_ev_power_budget_alt_y[5] = { 4000, 4500, 6000, 7000, 8000 }; /* 0x1be60 */
const int16_t map_ev_power_budget_alt_z[5][10] = {
    { 3500, 5000, 5300, 6000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 4000 */
    { 3500, 5000, 5300, 6000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 4500 */
    { 3500, 5000, 5300, 6000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 6000 */
    { 3500, 5000, 5300, 6000, 3000, 3000, 3000, 3000, 3000, 3000 }, /* y = 7000 */
    { 3500, 5000, 5300, 7000, 7000, 7000, 7000, 7000, 7000, 7000 }, /* y = 8000 */
}; /* 0x1bdca */
const int16_t cal_16f74 = 20; /* 0x16f74 */
const int16_t cal_16f76 = 1; /* 0x16f76 */
const int16_t cal_pedal_pressed_threshold = 40; /* 0x16f78 [verified] */
const int8_t cal_16f7a = 1; /* 0x16f7a */
const int16_t cal_16f7c = 300; /* 0x16f7c */
const int16_t cal_16f7e = 250; /* 0x16f7e */
const int16_t cal_16f80 = 0; /* 0x16f80 */
const int16_t cal_16f82 = 7000; /* 0x16f82 */
const int16_t cal_16f84 = 6500; /* 0x16f84 */
const int16_t cal_16f86 = 600; /* 0x16f86 */
const int16_t cal_16f88 = 100; /* 0x16f88 */
const int16_t cal_16f8a = 15; /* 0x16f8a */
const int16_t cal_16f8c = 98; /* 0x16f8c */
const int16_t cal_16f8e = 878; /* 0x16f8e */
const int16_t cal_16f90 = 0; /* 0x16f90 */
const int16_t cal_16f92 = 981; /* 0x16f92 */
const int16_t cal_16f94 = 358; /* 0x16f94 */
const int16_t cal_16f96 = 191; /* 0x16f96 */
const int16_t cal_16f98 = 240; /* 0x16f98 */
const int16_t cal_16f9a = 49; /* 0x16f9a */
const int16_t cal_16f9c = 98; /* 0x16f9c */
const int16_t cal_16f9e = 250; /* 0x16f9e */
const int16_t cal_16fe2 = 0; /* 0x16fe2 */
const int16_t cal_16fe4 = 2000; /* 0x16fe4 */
const int16_t cal_17014 = 1680; /* 0x17014 */
const int16_t cal_17018 = 2680; /* 0x17018 */
const int16_t cal_power_to_torque_factor = 9778; /* 0x17ed4 [verified] */
const int8_t cal_17ed6 = 6; /* 0x17ed6 */
const int16_t cal_17ed8 = -1; /* 0x17ed8 */
const int16_t cal_180c0 = 1000; /* 0x180c0 */
const int16_t cal_180c2 = 50; /* 0x180c2 */
const int16_t cal_180c4 = 50; /* 0x180c4 */
const int16_t cal_180c6 = 6000; /* 0x180c6 */
const int16_t cal_180c8 = 10; /* 0x180c8 */
const int16_t cal_180ca = 10; /* 0x180ca */
const int16_t cal_180cc = 10; /* 0x180cc */
const int16_t cal_180ce = 100; /* 0x180ce */
const int16_t cal_180d0 = 10; /* 0x180d0 */
const int16_t cal_1810c = -100; /* 0x1810c */
const int16_t cal_torque_cap_max = 5000; /* 0x1824c [verified] 0.02 Nm = 100 Nm */
const int16_t cal_torque_cap_min = -5000; /* 0x1824e [verified] */
const int16_t cal_19470 = 500; /* 0x19470 */
const int16_t cal_1bcec = -5000; /* 0x1bcec */
const int16_t cal_1bcee = 5000; /* 0x1bcee */
const int16_t cal_1bd40 = -5000; /* 0x1bd40 */
const int16_t cal_1bd5c = 5000; /* 0x1bd5c */
const int16_t cal_1bd5e = 5000; /* 0x1bd5e */
const int16_t cal_1bd60 = 4500; /* 0x1bd60 */
const int16_t cal_1bd62 = -32767; /* 0x1bd62 */
const int16_t cal_1bd64 = -32768; /* 0x1bd64 */
const int32_t cal_23f38 = 97944; /* 0x23f38 */
const int32_t cal_23f40 = 97984; /* 0x23f40 */

/* ===== GLOBALS USED ===== */
extern short demand_floor_45xx_inf; /* 0xffff4538 [inferred] floor for the total demand */
extern short baro_pressure_inf; /* 0xffff45ba [inferred] 0.1 mmHg */
extern short coolant_temp_inf; /* 0xffff45f2 [inferred] 0.1 C */
extern short motor_rpm; /* 0xffff4628 [verified] 0x111 B0B1 */
extern short hv_voltage; /* 0xffff462a [verified] 0.05 V (0x111 bytes 2-3 / 5) */
extern short cvt_echo_total_demand; /* 0xffff462c [verified] 0x13D B0B1, echoes 0x12F B2B3 */
extern short cvt_torque_ceiling; /* 0xffff462e [verified] 0x13D B5B6, 0.02 Nm; 8750 normal, 5250 in reverse */
extern short motor_torque_actual; /* 0xffff4632 [verified] 0x141 B4B5, 0.02 Nm */
extern short motor_torque_max; /* 0xffff4634 [verified] 0x141 B0B1, 0.02 Nm */
extern short motor_torque_min; /* 0xffff4636 [verified] 0x141 B2B3, 0.02 Nm */
extern short battery_power; /* 0xffff463c [verified] 0x169 B0B1, W */
extern short battery_discharge_limit_169; /* 0xffff463e [verified] 0x169 B4B5, W */
extern short battery_charge_limit_169; /* 0xffff4640 [verified] 0x169 B2B3, W */
extern short soc; /* 0xffff4646 [verified] 0x231 B2B3, 0.01 % */
extern short accessory_power; /* 0xffff4648 [verified] 0x231 B4B5, W (DC-DC load) */
extern short torque_max_261; /* 0xffff464a [verified] 0x261 B0B1, 0.02 Nm */
extern short torque_min_261; /* 0xffff464c [verified] 0x261 B2B3, 0.02 Nm */
extern short pedal_torque_path; /* 0xffff4668 [verified] pedal used by the torque path, 0..20000 */
extern short engine_rpm; /* 0xffff4832 [verified] crank speed */
extern short vehicle_speed; /* 0xffff48b0 [verified] km/h */
extern short map_minus_baro; /* 0xffff4bc0 [verified] 45C8 - 45BA, intake vacuum */
extern short pedal_load; /* 0xffff4cc8 [verified] 16660 = full load */
extern short engine_rpm_ima_inf; /* 0xffff5712 [inferred] */
extern short battery_power_filtered; /* 0xffff5724 [verified] filtered 463C */
extern short accessory_power_filtered; /* 0xffff572a [verified] filtered 4648 */
extern short motor_cmd_max; /* 0xffff5738 [verified] 0.02 Nm */
extern short motor_cmd_min; /* 0xffff573a [verified] 0.02 Nm */
extern short assist_ceiling; /* 0xffff5758 [verified] min(575C, 464A, 4634) */
extern short regen_floor; /* 0xffff575a [verified] max(575E, 464C, 4636) */
extern short assist_map_torque; /* 0xffff575c [verified] from map 0x18250 */
extern short regen_map_torque; /* 0xffff575e [verified] from map 0x1825C */
extern short battery_power_cap_assist; /* 0xffff5792 [verified] W */
extern short battery_power_cap_regen; /* 0xffff5796 [verified] W */
extern short total_torque_demand_raw; /* 0xffff58b2 [verified] 0x12F B2B3, 0.02 Nm */
extern short engine_part_of_demand_inf; /* 0xffff58b4 [inferred] */
extern short motor_part_of_demand_inf; /* 0xffff58b6 [inferred] */
extern short total_torque_demand_limited; /* 0xffff58b8 [verified] after the CVT ceiling */
extern short engine_torque_demand_inf; /* 0xffff58ca [inferred] */
extern short assist_selected; /* 0xffff58f2 [verified] largest enabled candidate */
extern short regen_torque_target; /* 0xffff5926 [verified] */
extern short motor_window_max; /* 0xffff594c [verified] 0.02 Nm */
extern short motor_window_min; /* 0xffff594e [verified] 0.02 Nm */
extern short motor_window2_max_inf; /* 0xffff5968 [inferred] */
extern short motor_window2_min_inf; /* 0xffff596a [inferred] */
extern short charge_torque_value_inf; /* 0xffff5984 [inferred] */
extern short ev_torque_budget; /* 0xffff598a [verified] min(598C, 594C) */
extern short ev_torque_budget_raw; /* 0xffff598c [verified] from map 0x1BE6C or 0x1BE80 */
extern byte brake_switch; /* 0xffff6b46 [verified] sent as F-CAN 0x17C B4 b0 */
extern byte vsa_status; /* 0xffff6cd3 [verified] 0x1AA B2 bits 1:0; EV needs 1 */
extern byte fuel_cut_reported; /* 0xffff7200 [verified] 0x17D D3 bit 0 */
extern byte pedal_pressed; /* 0xffff7802 [verified] */
extern byte ev_budget_alt_select; /* 0xffff781c [verified] with 7823 > 8 selects map 0x1BE80; cause unknown */
extern byte select_torque_idle; /* 0xffff78d2 [verified] */
extern byte select_torque_drive; /* 0xffff78d3 [verified] */
extern byte select_torque_start; /* 0xffff78d4 [verified] */
extern byte select_torque_auto_stop; /* 0xffff78e2 [verified] */
extern byte assist_permit; /* 0xffff78ec [verified] */
extern byte regen_enable; /* 0xffff7906 [verified] */
extern byte torque_request_zero; /* 0xffff793c [verified] */

/* ===== OTHER FUNCTIONS CALLED ===== */
int abs_s16(int x);
uint sat_u16(int x);
int sat_s16(int x);
int clamp_0_32767(int x);
int clamp(int x,int lo,int hi);
int min_s(int a,int b);
int max_s(int a,int b);
int interpolate(int x0,int y0,int x1,int y1,int x);
int lowpass_q16(int old_x256,int new,ushort k);
int lowpass_s16(short old,uint *fraction,short new,ushort k);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
uint add_sat_u32(uint a,uint b);
int mul_div_s32(int a,int b,int c);
void ima_torque_limits(void);
int FUN_00082d72(int *param_1,short param_2,short param_3,short param_4,short param_5,short param_6,short param_7);
int battery_to_shaft_power(short param_1,short param_2,short param_3);
int power_to_torque(short param_1,short param_2,short param_3,short param_4);
void ima_torque_idle_start_stop(void);
void FUN_0008695e(void);
void regen_target_inf(void);
void ima_torque_drive(void);
int total_torque_demand(void);
void torque_windows(void);
void torque_windows_from_169_inf(void);
void charge_torque_inf(void);
void ima_manager(void);
