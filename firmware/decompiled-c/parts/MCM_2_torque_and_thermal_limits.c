/* MCM_2_torque_and_thermal_limits. From 1K001-RBJ-J040. Self-contained part: functions first, then the calibration values and globals they use.
   Included: motor_torque_limits_from_maps, motor_thermal_limits, get_hv_side_temperature, get_hv_voltage, get_motor_rpm, hv_sense_frame_decode, hv_sense_uart_rx */

/* ===== FUNCTIONS ===== */
/* ---- motor_torque_limits_from_maps at 0x4e5d4, called by: can_and_limits_task */
/* [verified] (power map P(rpm,V) * 9549/(10*rpm)) combined with the +/-100 Nm clamp, thermal and
  temperature limits: outputs max, min (0.01 Nm) and two angle limits */

void motor_torque_limits_from_maps(short *param_1,short *param_2,short *param_3,short *param_4)

{
 char cVar1;
 short sVar2;
 int iVar3;
 short local_60;
 byte bStack_5d;
 undefined1 uStack_5c;
 char cStack_5b;
 short sStack_5a;
 char cStack_57;
 char cStack_56;
 byte bStack_55;
 short local_54;
 short local_52;
 byte local_50;
 byte local_4f;
 short sStack_4e;
 byte bStack_4b;
 undefined1 uStack_4a;
 char cStack_49;
 short sStack_48;
 char cStack_45;
 char cStack_44;
 byte bStack_43;
 short local_42;
 short local_40;
 byte local_3e;
 byte local_3d;
 
 get_hv_voltage(&local_60,&bStack_5d);
 if (((bStack_5d == 8) || (bStack_5d == 4)) || (bStack_5d == 2)) {
  hv_voltage_status = bStack_5d;
 }
 else if (bStack_5d == 1) {
  hv_voltage_limits = local_60;
  hv_voltage_status = bStack_5d;
 }
 else if (bStack_5d == 0) {
  hv_voltage_limits = cal_default_hv_voltage;
  hv_voltage_status = bStack_5d;
 }
 local_54 = hv_voltage_limits;
 local_50 = hv_voltage_status;
 get_motor_rpm(&sStack_5a,&bStack_55);
 FUN_00060b94(&cStack_5b,&uStack_5c);
 switch(uStack_5c) {
 case 0:
  DAT_03ff4988 = '\0';
  break;
 case 1:
  DAT_03ff4988 = cStack_5b;
  break;
 case 8:
  DAT_03ff4988 = '\0';
 }
 cVar1 = DAT_03ff4988;
 FUN_00060b84(&cStack_56,&cStack_57);
 if ((cStack_57 == '\x01') && (cVar1 != '\0')) {
  if ((cStack_56 == '\0') || (cStack_56 == '\x01')) {
   bStack_55 = 0;
  }
  else {
   bStack_55 = (cStack_56 == '\x10') * -6 + 8;
  }
 }
 if (((bStack_55 == 8) || (bStack_55 == 4)) || (bStack_55 == 2)) {
  motor_rpm_status = bStack_55;
 }
 else if (bStack_55 == 1) {
  motor_rpm_limits = sStack_5a;
  motor_rpm_status = bStack_55;
 }
 else if (bStack_55 == 0) {
  motor_rpm_limits = cal_default_rpm;
  motor_rpm_status = bStack_55;
 }
 local_52 = motor_rpm_limits;
 local_4f = motor_rpm_status;
 if ((local_50 == 1) && (motor_rpm_status == 1)) {
  assist_power_limit = lookup_2d(&map_assist_power,(int)motor_rpm_limits,(int)local_54);
  regen_power_limit = lookup_2d(&map_regen_power,(int)local_52,(int)local_54);
  iVar3 = (int)local_52;
  if (iVar3 == 0) {
   iVar3 = 1;
  }
  assist_torque_from_map = sat_s16((int)((uint)(assist_power_limit * 0x254d) / 10) / iVar3);
  regen_torque_from_map = sat_s16((int)((uint)(regen_power_limit * 0x254d) / 10) / iVar3);
 }
 else {
  assist_torque_from_map = cal_assist_torque_default;
  regen_torque_from_map = cal_regen_torque_default;
 }
 get_hv_voltage(&sStack_4e,&bStack_4b);
 if (((bStack_4b == 8) || (bStack_4b == 4)) || (bStack_4b == 2)) {
  hv_voltage_status = bStack_4b;
 }
 else if (bStack_4b == 1) {
  hv_voltage_limits = sStack_4e;
  hv_voltage_status = bStack_4b;
 }
 else if (bStack_4b == 0) {
  hv_voltage_limits = cal_default_hv_voltage;
  hv_voltage_status = bStack_4b;
 }
 local_42 = hv_voltage_limits;
 local_3e = hv_voltage_status;
 get_motor_rpm(&sStack_48,&bStack_43);
 FUN_00060b94(&cStack_49,&uStack_4a);
 switch(uStack_4a) {
 case 0:
  DAT_03ff4988 = '\0';
  break;
 case 1:
  DAT_03ff4988 = cStack_49;
  break;
 case 8:
  DAT_03ff4988 = '\0';
 }
 cVar1 = DAT_03ff4988;
 FUN_00060b84(&cStack_44,&cStack_45);
 if ((cStack_45 == '\x01') && (cVar1 != '\0')) {
  if ((cStack_44 == '\0') || (cStack_44 == '\x01')) {
   bStack_43 = 0;
  }
  else {
   bStack_43 = (cStack_44 == '\x10') * -6 + 8;
  }
 }
 if (((bStack_43 == 8) || (bStack_43 == 4)) || (bStack_43 == 2)) {
  motor_rpm_status = bStack_43;
 }
 else if (bStack_43 == 1) {
  motor_rpm_limits = sStack_48;
  motor_rpm_status = bStack_43;
 }
 else if (bStack_43 == 0) {
  motor_rpm_limits = cal_default_rpm;
  motor_rpm_status = bStack_43;
 }
 local_40 = motor_rpm_limits;
 local_3d = motor_rpm_status;
 if ((local_3e == 1) && (motor_rpm_status == 1)) {
  angle_limit_max_map_inf =
     lookup_2d(&map_angle_limit_max_inf,(int)motor_rpm_limits,(int)local_42);
  angle_limit_min_map_inf = lookup_2d(&map_angle_limit_min_inf,(int)local_40,(int)local_42);
 }
 else {
  angle_limit_max_map_inf = cal_angle_max_default;
  angle_limit_min_map_inf = cal_angle_min_default;
 }
 sVar2 = cal_torque_clamp_max;
 if (assist_torque_from_map < cal_torque_clamp_max) {
  sVar2 = assist_torque_from_map;
 }
 if (thermal_limit_max < sVar2) {
  sVar2 = thermal_limit_max;
 }
 if (temperature_limit_max < sVar2) {
  sVar2 = temperature_limit_max;
 }
 *param_1 = sVar2;
 sVar2 = cal_torque_clamp_min;
 if (cal_torque_clamp_min < regen_torque_from_map) {
  sVar2 = regen_torque_from_map;
 }
 if (sVar2 < thermal_limit_min) {
  sVar2 = thermal_limit_min;
 }
 if (sVar2 < temperature_limit_min) {
  sVar2 = temperature_limit_min;
 }
 *param_2 = sVar2;
 *param_3 = angle_limit_max_map_inf;
 *param_4 = angle_limit_min_map_inf;
 return;
}

/* ---- motor_thermal_limits at 0x4cc50, called by: FUN_0005c8f0 */
/* [verified] thermal index (torque, rpm, V, temperature) and HV-side temperature, each to a ramped
  torque limit */

void motor_thermal_limits(void)

{
 bool bVar1;
 char cVar2;
 short sVar3;
 int iVar4;
 int iVar5;
 undefined4 uVar6;
 undefined4 uVar7;
 undefined4 uVar8;
 undefined4 uVar9;
 undefined4 uVar10;
 undefined4 uVar11;
 short sVar12;
 int iVar13;
 char cVar14;
 undefined1 uVar15;
 short sStack_7e;
 char cStack_7b;
 undefined1 uStack_7a;
 char cStack_79;
 short sStack_78;
 char cStack_75;
 char cStack_74;
 byte bStack_73;
 short sStack_72;
 byte bStack_6f;
 char cStack_6e;
 char cStack_6d;
 char cStack_6c;
 char cStack_6b;
 short sStack_6a;
 char cStack_67;
 char cStack_66;
 char cStack_65;
 short local_64;
 char local_61;
 int iStack_60;
 int iStack_5c;
 int iStack_58;
 int iStack_54;
 short local_50;
 short local_4e;
 short local_4c;
 byte local_4a;
 char cStack_49;
 char local_48;
 byte local_47;
 short sStack_46;
 char cStack_43;
 short local_42;
 char local_3f;
 short sStack_3e;
 char cStack_3b;
 undefined1 uStack_3a;
 char cStack_39;
 short sStack_38;
 char cStack_35;
 char cStack_34;
 byte bStack_33;
 char cStack_32;
 char cStack_31;
 short sStack_30;
 char cStack_2d;
 char cStack_2c;
 char cStack_2b;
 short local_2a;
 short local_28;
 short local_26;
 char local_23;
 char local_22;
 byte local_21;
 
 FUN_00060b74(&sStack_7e,&cStack_7b);
 if (((cStack_7b == '\b') || (cStack_7b == '\x04')) || (cStack_7b == '\x02')) {
  DAT_03ff498c = cStack_7b;
 }
 else if (cStack_7b == '\x01') {
  DAT_03ff498e = sStack_7e;
  DAT_03ff498c = cStack_7b;
 }
 else if (cStack_7b == '\0') {
  DAT_03ff498e = cal_18780;
  DAT_03ff498c = cStack_7b;
 }
 local_50 = DAT_03ff498e;
 local_48 = DAT_03ff498c;
 cStack_49 = '\x01';
 get_motor_rpm(&sStack_78,&bStack_73);
 FUN_00060b94(&cStack_79,&uStack_7a);
 switch(uStack_7a) {
 case 0:
  DAT_03ff4988 = '\0';
  break;
 case 1:
  DAT_03ff4988 = cStack_79;
  break;
 case 8:
  DAT_03ff4988 = '\0';
 }
 cVar2 = DAT_03ff4988;
 FUN_00060b84(&cStack_74,&cStack_75);
 if ((cStack_75 == '\x01') && (cVar2 != '\0')) {
  if ((cStack_74 == '\0') || (cStack_74 == '\x01')) {
   bStack_73 = 0;
  }
  else {
   bStack_73 = (cStack_74 == '\x10') * -6 + 8;
  }
 }
 if (((bStack_73 == 8) || (bStack_73 == 4)) || (bStack_73 == 2)) {
  motor_rpm_status = bStack_73;
 }
 else if (bStack_73 == 1) {
  motor_rpm_limits = sStack_78;
  motor_rpm_status = bStack_73;
 }
 else if (bStack_73 == 0) {
  motor_rpm_limits = cal_default_rpm;
  motor_rpm_status = bStack_73;
 }
 local_4c = motor_rpm_limits;
 local_47 = motor_rpm_status;
 get_hv_voltage(&sStack_72,&bStack_6f);
 if (((bStack_6f == 8) || (bStack_6f == 4)) || (bStack_6f == 2)) {
  hv_voltage_status = bStack_6f;
 }
 else if (bStack_6f == 1) {
  hv_voltage_limits = sStack_72;
  hv_voltage_status = bStack_6f;
 }
 else if (bStack_6f == 0) {
  hv_voltage_limits = cal_default_hv_voltage;
  hv_voltage_status = bStack_6f;
 }
 local_4e = hv_voltage_limits;
 local_4a = hv_voltage_status;
 DAT_03ff499a = 0;
 iVar4 = FUN_0004c470((int)local_50);
 iVar5 = FUN_0004c470((int)DAT_03ff499a);
 iVar4 = FUN_0004c400(iVar5 + iVar4);
 if (((local_48 == '\x01') && (cStack_49 == '\x01')) && ((local_47 == 1 && (local_4a == 1)))) {
  FUN_00060d04(&cStack_6d,&cStack_6e);
  if (cStack_6e == '\b') {
   DAT_03ff497f = '\x01';
  }
  else if ((cStack_6e != '\x04') && (cStack_6e != '\x02')) {
   if (cStack_6e == '\x01') {
    DAT_03ff497f = cStack_6d;
   }
   else if (cStack_6e == '\0') {
    DAT_03ff497f = '\0';
   }
  }
  cVar2 = DAT_03ff497f;
  FUN_00060d20(&sStack_6a,&cStack_67);
  FUN_00060d04(&cStack_6b,&cStack_6c);
  if (cStack_6c == '\b') {
   DAT_03ff497f = '\x01';
  }
  else if ((cStack_6c != '\x04') && (cStack_6c != '\x02')) {
   if (cStack_6c == '\x01') {
    DAT_03ff497f = cStack_6b;
   }
   else if (cStack_6c == '\0') {
    DAT_03ff497f = '\0';
   }
  }
  if ((DAT_03ff497f == '\0') && (cStack_67 != '\b')) {
   if ((cStack_67 == '\x04') || (cStack_67 == '\x02')) {
    DAT_03ff4981 = cStack_67;
   }
   else if (cStack_67 == '\x01') {
    DAT_03ff4982 = sStack_6a;
    DAT_03ff4981 = cStack_67;
   }
   else if (cStack_67 == '\0') {
    DAT_03ff4982 = cal_1877a;
    DAT_03ff4981 = cStack_67;
   }
  }
  else {
   DAT_03ff4981 = '\b';
  }
  local_64 = DAT_03ff4982;
  local_61 = DAT_03ff4981;
  FUN_00060d48(&cStack_65,&cStack_66);
  if (cStack_66 == '\b') {
   DAT_03ff497e = '\0';
  }
  else if ((cStack_66 != '\x04') && (cStack_66 != '\x02')) {
   if (cStack_66 == '\x01') {
    DAT_03ff497e = cStack_65;
   }
   else if (cStack_66 == '\0') {
    DAT_03ff497e = '\0';
   }
  }
  iVar5 = (int)motor_thermal_index;
  bVar1 = true;
  sVar12 = motor_thermal_index;
  cVar14 = DAT_03ff9069;
  if ((local_61 == '\x01') && (DAT_03ff49ac == '\0')) {
   if (DAT_03ff49ae != 0xffff) {
    DAT_03ff49ae = DAT_03ff49ae + 1;
   }
   if (DAT_03ff49ae < cal_188e0) {
    bVar1 = false;
   }
   else {
    if (cVar2 == '\0') {
     if (DAT_03ff9068 == '\0') {
      cVar14 = '\x01';
      sVar12 = motor_thermal_index;
      if (cal_188d8 <= local_64) {
       sVar12 = cal_188d6;
      }
     }
     else if (DAT_03ff9069 == '\0') {
      if (local_64 < cal_188da) {
       sVar12 = (short)((uint)cal_188e2 * iVar5 +
                ((uint)((int)((uint)cal_188e2 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
      }
      else if (local_64 < cal_188dc) {
       sVar12 = (short)((uint)cal_188e4 * iVar5 +
                ((uint)((int)((uint)cal_188e4 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
      }
      else {
       sVar12 = (short)((uint)cal_188e6 * iVar5 +
                ((uint)((int)((uint)cal_188e6 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
      }
     }
     else if (local_64 < cal_188d8) {
      cVar14 = '\0';
      sVar12 = (short)((uint)cal_188e2 * iVar5 +
               ((uint)((int)((uint)cal_188e2 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
     }
     else if (local_64 < cal_188dc) {
      sVar12 = (short)((uint)cal_188e4 * iVar5 +
               ((uint)((int)((uint)cal_188e4 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
     }
     else {
      sVar12 = (short)((uint)cal_188e6 * iVar5 +
               ((uint)((int)((uint)cal_188e6 * iVar5) >> 0x1f) >> 0x10) >> 0x10);
     }
    }
    else {
     sVar12 = cal_188d6;
    }
    DAT_03ff49ac = '\x01';
    DAT_03ff9068 = '\x01';
   }
  }
  if (bVar1) {
   if (cVar2 == '\0') {
    if ((DAT_03ff497e == '\0') || (thermal_limit_min_target != cal_thermal_hot_min)) {
     if (cal_188de <= local_64) {
      cVar14 = '\0';
     }
    }
    else if (local_64 < cal_188dc) {
     cVar14 = '\x01';
    }
   }
   else {
    cVar14 = '\x01';
   }
   DAT_03ff9069 = cVar14;
  }
  sVar3 = lookup_2d(&map_thermal_heat_vs_rpm_voltage_inf,(int)local_4c,local_4e * 5);
  uVar6 = FUN_0004c400(sVar3 + iVar4);
  DAT_03ff4994 = (short)uVar6;
  iVar4 = lowpass_q16((int)DAT_03ff4772 + DAT_03ff4998 * 0x100,uVar6,cal_187c6);
  DAT_03ff4998 = (short)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8);
  DAT_03ff4772 = (short)(iVar4 % 0x100);
  DAT_03ff49a0 = lookup_1d(&map1d_188bc,(int)DAT_03ff4994);
  DAT_03ff499e = lookup_1d(&map1d_188b0,(int)DAT_03ff4994);
  DAT_03ff499c = lookup_1d(&map1d_188a4,(int)DAT_03ff4994);
  DAT_03ff4992 = lookup_1d(&map1d_187b8,(int)DAT_03ff4998);
  DAT_03ff4990 = lookup_1d(&map1d_187ac,(int)DAT_03ff4998);
  uVar6 = mul_div_s32((int)DAT_03ff49a0 * (int)DAT_03ff4992,(int)cal_187dc,0x10000000);
  uVar7 = mul_div_s32((int)DAT_03ff49a0 * (int)DAT_03ff4990,(int)cal_187de,0x10000000);
  uVar8 = mul_div_s32((int)DAT_03ff4992 * (int)DAT_03ff499e,(int)cal_187e0,0x10000000);
  uVar9 = mul_div_s32((int)DAT_03ff4990 * (int)DAT_03ff499e,(int)cal_187e2,0x10000000);
  uVar10 = mul_div_s32((int)DAT_03ff4992 * (int)DAT_03ff499c,(int)cal_187e4,0x10000000);
  uVar11 = mul_div_s32((int)DAT_03ff4990 * (int)DAT_03ff499c,(int)cal_187e6,0x10000000);
  uVar6 = FUN_00047ed4(uVar6,uVar7,uVar8,uVar9,uVar10,uVar11,0);
  iStack_54 = (int)((int)DAT_03ff4992 * (int)DAT_03ff499e +
           ((uint)((int)DAT_03ff4992 * (int)DAT_03ff499e >> 0x1f) >> 0x12)) >> 0xe
  ;
  iStack_58 = (int)((int)DAT_03ff4990 * (int)DAT_03ff499e +
           ((uint)((int)DAT_03ff4990 * (int)DAT_03ff499e >> 0x1f) >> 0x12)) >> 0xe
  ;
  iStack_5c = (int)((int)DAT_03ff4992 * (int)DAT_03ff499c +
           ((uint)((int)DAT_03ff4992 * (int)DAT_03ff499c >> 0x1f) >> 0x12)) >> 0xe
  ;
  iStack_60 = (int)((int)DAT_03ff4990 * (int)DAT_03ff499c +
           ((uint)((int)DAT_03ff4990 * (int)DAT_03ff499c >> 0x1f) >> 0x12)) >> 0xe
  ;
  uVar7 = FUN_00047ed4((int)((int)DAT_03ff49a0 * (int)DAT_03ff4992 +
                 ((uint)((int)DAT_03ff49a0 * (int)DAT_03ff4992 >> 0x1f) >>
                 0x12)) >> 0xe,
               (int)((int)DAT_03ff49a0 * (int)DAT_03ff4990 +
                 ((uint)((int)DAT_03ff49a0 * (int)DAT_03ff4990 >> 0x1f) >>
                 0x12)) >> 0xe,iStack_54,iStack_58,iStack_5c,iStack_60,0);
  uVar6 = mul_div_s32(uVar6,0x4000,uVar7);
  iVar4 = sat_s16(uVar6);
  DAT_03ff4996 = (undefined2)iVar4;
  iVar4 = sat_s16(sVar12 + iVar4);
 }
 else {
  iVar4 = (int)motor_thermal_index;
 }
 motor_thermal_index = clamp(iVar4,(int)cal_187da,(int)cal_187d8);
 if (motor_thermal_index < cal_thermal_index_trip) {
  if (motor_thermal_index <= cal_thermal_index_release) {
   DAT_03ff49a2 = 0;
   thermal_limit_max_target = cal_thermal_ok_max;
   thermal_limit_min_target = cal_thermal_ok_min;
  }
 }
 else {
  DAT_03ff49a2 = 1;
  thermal_limit_max_target = cal_thermal_hot_max;
  thermal_limit_min_target = cal_thermal_hot_min;
 }
 iVar4 = abs_s32((int)thermal_limit_max_target - (int)thermal_limit_max_ramped);
 if (cal_thermal_limit_ramp < iVar4) {
  iVar4 = (int)thermal_limit_max_ramped;
  if (iVar4 < thermal_limit_max_target) {
   thermal_limit_max_ramped = sat_s16(cal_thermal_limit_ramp + iVar4);
  }
  else {
   thermal_limit_max_ramped = sat_s16(iVar4 - cal_thermal_limit_ramp);
  }
 }
 else {
  thermal_limit_max_ramped = thermal_limit_max_target;
 }
 iVar4 = abs_s32((int)thermal_limit_min_target - (int)thermal_limit_min_ramped);
 if (cal_thermal_limit_ramp < iVar4) {
  iVar4 = (int)thermal_limit_min_ramped;
  if (iVar4 < thermal_limit_min_target) {
   thermal_limit_min_ramped = sat_s16(cal_thermal_limit_ramp + iVar4);
  }
  else {
   thermal_limit_min_ramped = sat_s16(iVar4 - cal_thermal_limit_ramp);
  }
 }
 else {
  thermal_limit_min_ramped = thermal_limit_min_target;
 }
 thermal_limit_max = thermal_limit_max_ramped;
 thermal_limit_min = thermal_limit_min_ramped;
 get_hv_side_temperature(&sStack_46,&cStack_43);
 if (((cStack_43 == '\b') || (cStack_43 == '\x04')) || (cStack_43 == '\x02')) {
  DAT_03ff4977 = cStack_43;
 }
 else if (cStack_43 == '\x01') {
  hv_side_temperature = sStack_46;
  DAT_03ff4977 = cStack_43;
 }
 else if (cStack_43 == '\0') {
  hv_side_temperature = cal_default_temperature;
  DAT_03ff4977 = cStack_43;
 }
 local_42 = hv_side_temperature;
 local_3f = DAT_03ff4977;
 if (DAT_03ff4977 == '\b') {
  temperature_limit_max_target = cal_temperature_limit_max[4];
  temperature_limit_min_target = cal_temperature_limit_min[4];
  DAT_03ff49b0 = 0;
 }
 else if (DAT_03ff4977 == '\x01') {
  iVar4 = lowpass_q16((int)DAT_03ff476c + hv_side_temperature_filtered * 0x100,
            (int)hv_side_temperature,cal_1890a);
  hv_side_temperature_filtered = (short)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8);
  DAT_03ff476c = (short)(iVar4 % 0x100);
  if (DAT_03ff4770 == '\0') {
   sVar12 = cal_temperature_thresholds[0];
  }
  else {
   sVar12 = cal_temperature_thresholds[1];
  }
  DAT_03ff4770 = sVar12 <= hv_side_temperature_filtered;
  if (DAT_03ff476f == '\0') {
   sVar12 = cal_temperature_thresholds[2];
  }
  else {
   sVar12 = cal_temperature_thresholds[3];
  }
  DAT_03ff476f = sVar12 <= hv_side_temperature_filtered;
  sVar12 = cal_temperature_thresholds[4];
  if (DAT_03ff476e != '\0') {
   sVar12 = cal_temperature_thresholds[5];
  }
  DAT_03ff476e = sVar12 <= hv_side_temperature_filtered;
  if ((bool)DAT_03ff4770) {
   temperature_limit_max_target = cal_temperature_limit_max[0];
   temperature_limit_min_target = cal_temperature_limit_min[0];
   DAT_03ff49b0 = 1;
  }
  else if ((bool)DAT_03ff476f) {
   temperature_limit_max_target = cal_temperature_limit_max[1];
   temperature_limit_min_target = cal_temperature_limit_min[1];
   DAT_03ff49b0 = 1;
  }
  else if ((bool)DAT_03ff476e) {
   temperature_limit_max_target = cal_temperature_limit_max[2];
   temperature_limit_min_target = cal_temperature_limit_min[2];
   DAT_03ff49b0 = 1;
  }
  else {
   temperature_limit_max_target = cal_temperature_limit_max[3];
   temperature_limit_min_target = cal_temperature_limit_min[3];
   DAT_03ff49b0 = 0;
  }
 }
 iVar4 = abs_s32((int)temperature_limit_max_target - (int)temperature_limit_max);
 if (cal_temperature_limit_ramp < iVar4) {
  iVar4 = (int)temperature_limit_max;
  if (iVar4 < temperature_limit_max_target) {
   temperature_limit_max = sat_s16(cal_temperature_limit_ramp + iVar4);
  }
  else {
   temperature_limit_max = sat_s16(iVar4 - cal_temperature_limit_ramp);
  }
 }
 else {
  temperature_limit_max = temperature_limit_max_target;
 }
 iVar4 = abs_s32((int)temperature_limit_min_target - (int)temperature_limit_min);
 if (cal_temperature_limit_ramp < iVar4) {
  iVar4 = (int)temperature_limit_min;
  if (iVar4 < temperature_limit_min_target) {
   temperature_limit_min = sat_s16(cal_temperature_limit_ramp + iVar4);
  }
  else {
   temperature_limit_min = sat_s16(iVar4 - cal_temperature_limit_ramp);
  }
 }
 else {
  temperature_limit_min = temperature_limit_min_target;
 }
 get_hv_side_temperature(&sStack_3e,&cStack_3b);
 if (((cStack_3b == '\b') || (cStack_3b == '\x04')) || (cStack_3b == '\x02')) {
  DAT_03ff4977 = cStack_3b;
 }
 else if (cStack_3b == '\x01') {
  hv_side_temperature = sStack_3e;
  DAT_03ff4977 = cStack_3b;
 }
 else if (cStack_3b == '\0') {
  hv_side_temperature = cal_default_temperature;
  DAT_03ff4977 = cStack_3b;
 }
 local_2a = hv_side_temperature;
 local_22 = DAT_03ff4977;
 get_motor_rpm(&sStack_38,&bStack_33);
 FUN_00060b94(&cStack_39,&uStack_3a);
 switch(uStack_3a) {
 case 0:
  DAT_03ff4988 = '\0';
  break;
 case 1:
  DAT_03ff4988 = cStack_39;
  break;
 case 8:
  DAT_03ff4988 = '\0';
 }
 cVar2 = DAT_03ff4988;
 FUN_00060b84(&cStack_34,&cStack_35);
 if ((cStack_35 == '\x01') && (cVar2 != '\0')) {
  if ((cStack_34 == '\0') || (cStack_34 == '\x01')) {
   bStack_33 = 0;
  }
  else {
   bStack_33 = (cStack_34 == '\x10') * -6 + 8;
  }
 }
 if (((bStack_33 == 8) || (bStack_33 == 4)) || (bStack_33 == 2)) {
  motor_rpm_status = bStack_33;
 }
 else if (bStack_33 == 1) {
  motor_rpm_limits = sStack_38;
  motor_rpm_status = bStack_33;
 }
 else if (bStack_33 == 0) {
  motor_rpm_limits = cal_default_rpm;
  motor_rpm_status = bStack_33;
 }
 local_26 = motor_rpm_limits;
 local_21 = motor_rpm_status;
 FUN_00060cf0(&sStack_30,&cStack_2d);
 FUN_00060cd4(&cStack_31,&cStack_32);
 uVar15 = DAT_03ff4942;
 if (cStack_32 == '\b') {
  DAT_03ff4980 = '\x01';
 }
 else if ((cStack_32 != '\x04') && (cStack_32 != '\x02')) {
  if (cStack_32 == '\x01') {
   DAT_03ff4980 = cStack_31;
  }
  else if (cStack_32 == '\0') {
   DAT_03ff4980 = '\0';
  }
 }
 if ((DAT_03ff4980 == '\0') && (cStack_2d != '\b')) {
  if ((cStack_2d == '\x04') || (cStack_2d == '\x02')) {
   DAT_03ff4984 = cStack_2d;
  }
  else if (cStack_2d == '\x01') {
   DAT_03ff4986 = sStack_30;
   DAT_03ff4984 = cStack_2d;
  }
  else if (cStack_2d == '\0') {
   DAT_03ff4986 = cal_1877c;
   DAT_03ff4984 = cStack_2d;
  }
 }
 else {
  DAT_03ff4984 = '\b';
 }
 local_28 = DAT_03ff4986;
 local_23 = DAT_03ff4984;
 temperature_limit_active = DAT_03ff49b0;
 DAT_03ff4956 = local_2a;
 DAT_03ff4947 = local_22;
 DAT_03ff494e = local_26;
 DAT_03ff4950 = DAT_03ff4986;
 if (((local_22 == '\x01') && (local_21 == 1)) && (DAT_03ff4984 == '\x01')) {
  if (DAT_03ff4943 == '\0') {
   DAT_03ff4958 = local_2a;
   DAT_03ff4943 = '\x01';
  }
  iVar4 = abs_s32((int)DAT_03ff4958 - (int)local_2a);
  if (cal_18754 <= iVar4) {
   uVar15 = 1;
  }
  FUN_00060bd4(&cStack_2b,&cStack_2c);
  if ((cStack_2c == '\b') || (cStack_2c == '\0')) {
   DAT_03ff490c = '\0';
  }
  else if (cStack_2c == '\x01') {
   DAT_03ff490c = cStack_2b;
  }
  if (DAT_03ff4961 == '\0') {
   if (DAT_03ff4956 < cal_18762) {
    DAT_03ff4961 = false;
   }
   else {
    DAT_03ff4961 = DAT_03ff490c != '\0';
   }
  }
  else if ((DAT_03ff4945 == '\0') || (cal_18762 < DAT_03ff4956)) {
   DAT_03ff4961 = DAT_03ff490c != '\0';
  }
  else {
   DAT_03ff4961 = false;
  }
  if ((bool)DAT_03ff4961) {
   if (((DAT_03ff494e <= cal_18750) && (DAT_03ff4950 <= cal_18752)) &&
     (DAT_03ff494a < 0x7fff)) {
    DAT_03ff494a = DAT_03ff494a + 1;
   }
   if (DAT_03ff4944 == '\0') {
    DAT_03ff4952 = DAT_03ff4956;
    DAT_03ff4944 = '\x01';
    DAT_03ff4954 = DAT_03ff4956;
   }
   iVar5 = (int)DAT_03ff4956;
   iVar4 = (int)DAT_03ff4954;
   if (DAT_03ff4954 < iVar5) {
    iVar4 = iVar5;
   }
   iVar13 = (int)DAT_03ff4952;
   if (iVar5 < DAT_03ff4952) {
    iVar13 = iVar5;
   }
   DAT_03ff4952 = (short)iVar13;
   DAT_03ff4954 = (short)iVar4;
   iVar4 = abs_s32(iVar4 - iVar13);
   if (cal_18754 < iVar4) {
    uVar15 = 1;
    if (DAT_03ff4948 < DAT_03ff494a) {
     DAT_03ff4948 = DAT_03ff4948 + 1;
     DAT_03ff494c = 0;
    }
    else {
     DAT_03ff4945 = '\x01';
     DAT_03ff4948 = 0;
     FUN_0005f65c(0xe);
    }
   }
   else if (DAT_03ff494c < DAT_03ff494a) {
    DAT_03ff4945 = '\0';
    DAT_03ff494c = DAT_03ff494c + 1;
    DAT_03ff4948 = 0;
   }
   else {
    DAT_03ff4946 = 1;
    DAT_03ff494c = 0;
    FUN_0005f894(0xe);
    uVar15 = 0;
   }
  }
  else {
   DAT_03ff494a = cal_1874e;
   DAT_03ff494c = 0;
   DAT_03ff4948 = 0;
   DAT_03ff4944 = '\0';
  }
  DAT_03ff4942 = uVar15;
 }
 else {
  DAT_03ff494a = cal_1874e;
  DAT_03ff494c = 0;
  DAT_03ff4948 = 0;
  DAT_03ff4944 = '\0';
 }
 return;
}

/* ---- get_hv_side_temperature at 0x60ca4, called by: FUN_0004ebe4, motor_thermal_limits */
/* [verified] (value 0.1 C, status): status 1 = valid */

void get_hv_side_temperature(ushort *param_1,undefined1 *param_2)

{
 ushort uVar1;
 
 uVar1 = CONCAT11(DAT_03ff4b8e,DAT_03ff4b8d);
 if (uVar1 < 0x8000) {
  *param_1 = uVar1;
 }
 else {
  *param_1 = uVar1;
 }
 *param_2 = DAT_03ff4b85;
 return;
}

/* ---- get_hv_voltage at 0x60c90, called by: FUN_0004eb70, motor_thermal_limits, motor_torque_limits_from_maps */
/* [verified] (value 0.05 V, status): status 1 = valid */

void get_hv_voltage(short *param_1,undefined1 *param_2)

{
 *param_1 = hv_voltage_005v;
 *param_2 = DAT_03ff4b88;
 return;
}

/* ---- get_motor_rpm at 0x60bac, called by: FUN_0004ea2c, motor_thermal_limits, motor_torque_limits_from_maps */
/* [verified] (value rpm, status): status 1 = valid */

void get_motor_rpm(short *param_1,undefined1 *param_2)

{
 *param_1 = motor_rpm;
 *param_2 = DAT_03ff4b87;
 return;
}

/* ---- hv_sense_frame_decode at 0x51358, called by: motor_control_task */
/* [verified] UARTC0 frame from the isolated HV side: DC-link voltage, status bits, temperature */

undefined4 hv_sense_frame_decode(void)

{
 byte bVar1;
 ushort uVar2;
 bool bVar3;
 int iVar4;
 
 if (0x7f < hv_sense_frame[0]) {
  if (hv_sense_frame[0] == 0xcc) {
   hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
   hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
   DAT_03ff53e2 = hv_sense_frame[3];
   DAT_03ff53e3 = hv_sense_frame[4];
   iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
               cal_hv_voltage_gain,0x10);
   hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
   if (cal_hv_voltage_min_valid < hv_voltage_q8) {
    hv_voltage_inverse =
       0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
   }
   else {
    hv_voltage_inverse = cal_1a334;
   }
   DAT_03ff53d5 = 1;
   return 0;
  }
  if (hv_sense_frame[0] < 0xcd) {
   if (hv_sense_frame[0] == 0x9e) {
    hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
    hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
    if ((DAT_03ff4ba4 == '\0' & DAT_03ff53d8 & DAT_03ff4ba1 == '\0') != 0) {
     DAT_03ff4ba6 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
     bVar3 = true;
     DAT_03ff4ba1 = '\x01';
     iVar4 = 0;
     do {
      if ((&DAT_03ff4ba0)[iVar4] == '\0') {
       bVar3 = false;
      }
      iVar4 = (int)(char)((char)iVar4 + '\x01');
     } while ((iVar4 < 4) && (bVar3));
     if (bVar3) {
      DAT_03ff906b = DAT_03ff4ba5;
      DAT_03ff906d = DAT_03ff4ba7;
      DAT_03ff906e = DAT_03ff4ba8;
      DAT_03ff906a = 1;
      DAT_03ff4ba4 = '\x01';
      DAT_03ff906c = DAT_03ff4ba6;
     }
    }
    iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                cal_hv_voltage_gain,0x10);
    hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
    if (cal_hv_voltage_min_valid < hv_voltage_q8) {
     hv_voltage_inverse =
        0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
    }
    else {
     hv_voltage_inverse = cal_1a334;
    }
    return 0;
   }
   if (hv_sense_frame[0] < 0x9f) {
    if (hv_sense_frame[0] == 0x87) {
     hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
     hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
     DAT_03ff53e6 = hv_sense_frame[3];
     DAT_03ff53e7 = hv_sense_frame[4];
     iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                 cal_hv_voltage_gain,0x10);
     hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
     if (cal_hv_voltage_min_valid < hv_voltage_q8) {
      hv_voltage_inverse =
         0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
     }
     else {
      hv_voltage_inverse = cal_1a334;
     }
     DAT_03ff53d7 = 1;
     return 0;
    }
    if (hv_sense_frame[0] < 0x88) {
     if (hv_sense_frame[0] == 0x80) {
      hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
      hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
      DAT_03ff53e4 = hv_sense_frame[3];
      DAT_03ff53e5 = hv_sense_frame[4];
      iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                  cal_hv_voltage_gain,0x10);
      hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
      if (cal_hv_voltage_min_valid < hv_voltage_q8) {
       hv_voltage_inverse =
          0x40000000 /
          ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
      }
      else {
       hv_voltage_inverse = cal_1a334;
      }
      DAT_03ff53d6 = 1;
      return 0;
     }
    }
    else if (hv_sense_frame[0] == 0x99) {
     hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
     hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
     iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                 cal_hv_voltage_gain,0x10);
     hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
     if (cal_hv_voltage_min_valid < hv_voltage_q8) {
      hv_voltage_inverse =
         0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
     }
     else {
      hv_voltage_inverse = cal_1a334;
     }
     DAT_03ff53d8 = (hv_sense_frame[4] & 2) == 2;
     if ((DAT_03ff4ba4 == '\0' && (bool)DAT_03ff53d8) && DAT_03ff4ba0 == '\0') {
      iVar4 = 0;
      DAT_03ff4ba5 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
      bVar3 = true;
      DAT_03ff4ba0 = '\x01';
      do {
       if ((&DAT_03ff4ba0)[iVar4] == '\0') {
        bVar3 = false;
       }
       iVar4 = (int)(char)((char)iVar4 + '\x01');
      } while ((iVar4 < 4) && (bVar3));
      if (bVar3) {
       DAT_03ff906c = DAT_03ff4ba6;
       DAT_03ff906d = DAT_03ff4ba7;
       DAT_03ff906e = DAT_03ff4ba8;
       DAT_03ff906a = 1;
       DAT_03ff4ba4 = '\x01';
       DAT_03ff906b = DAT_03ff4ba5;
      }
     }
     return 0;
    }
   }
   else {
    if (hv_sense_frame[0] == 0xcb) {
     hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
     hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
     DAT_03ff53e0 = hv_sense_frame[3];
     DAT_03ff53e1 = hv_sense_frame[4];
     iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                 cal_hv_voltage_gain,0x10);
     hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
     if (cal_hv_voltage_min_valid < hv_voltage_q8) {
      hv_voltage_inverse =
         0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
     }
     else {
      hv_voltage_inverse = cal_1a334;
     }
     DAT_03ff53d4 = 1;
     return 0;
    }
    if ((hv_sense_frame[0] < 0xcc) && (hv_sense_frame[0] == 0xaa)) {
     hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
     hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
     if ((DAT_03ff4ba4 == '\0' & DAT_03ff53d8 & DAT_03ff4ba2 == '\0') != 0) {
      DAT_03ff4ba7 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
      bVar3 = true;
      DAT_03ff4ba2 = '\x01';
      iVar4 = 0;
      do {
       if ((&DAT_03ff4ba0)[iVar4] == '\0') {
        bVar3 = false;
       }
       iVar4 = (int)(char)((char)iVar4 + '\x01');
      } while ((iVar4 < 4) && (bVar3));
      if (bVar3) {
       DAT_03ff906b = DAT_03ff4ba5;
       DAT_03ff906c = DAT_03ff4ba6;
       DAT_03ff906e = DAT_03ff4ba8;
       DAT_03ff906a = 1;
       DAT_03ff4ba4 = '\x01';
       DAT_03ff906d = DAT_03ff4ba7;
      }
     }
     iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                 cal_hv_voltage_gain,0x10);
     hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
     if (cal_hv_voltage_min_valid < hv_voltage_q8) {
      hv_voltage_inverse =
         0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
     }
     else {
      hv_voltage_inverse = cal_1a334;
     }
     return 0;
    }
   }
  }
  else {
   if (hv_sense_frame[0] == 0xf8) {
    hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
    hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
    uVar2 = (ushort)hv_sense_frame[3];
    bVar1 = hv_sense_frame[4] >> 6;
    DAT_03ff53db = (hv_sense_frame[4] & 8) == 8;
    DAT_03ff53dd = (hv_sense_frame[4] & 4) == 4;
    DAT_03ff53e8 = hv_sense_frame[4] & 3;
    iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                cal_hv_voltage_gain,0x10);
    hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
    if (cal_hv_voltage_min_valid < hv_voltage_q8) {
     hv_voltage_inverse =
        0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
    }
    else {
     hv_voltage_inverse = cal_1a334;
    }
    DAT_03ff53ec = (uVar2 * 2 + (ushort)bVar1 & 0xff) * 10 + -500;
    return 0;
   }
   if (hv_sense_frame[0] < 0xf9) {
    if (hv_sense_frame[0] == 0xe6) {
     hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
     hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
     uVar2 = (ushort)hv_sense_frame[3];
     bVar1 = hv_sense_frame[4] >> 6;
     DAT_03ff53d9 = (hv_sense_frame[4] & 2) == 2;
     DAT_03ff53de = (hv_sense_frame[4] & 1) == 1;
     iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                 cal_hv_voltage_gain,0x10);
     hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
     if (cal_hv_voltage_min_valid < hv_voltage_q8) {
      hv_voltage_inverse =
         0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
     }
     else {
      hv_voltage_inverse = cal_1a334;
     }
     DAT_03ff53ea = (uVar2 * 2 + (ushort)bVar1 & 0xff) * 10 + -500;
     return 0;
    }
   }
   else if (hv_sense_frame[0] == 0xff) {
    hv_sense_status_bit1 = (hv_sense_frame[2] & 2) == 2;
    hv_sense_status_bit0 = (hv_sense_frame[2] & 1) == 1;
    if ((DAT_03ff4ba4 == '\0' & DAT_03ff53d8 & DAT_03ff4ba3 == '\0') != 0) {
     DAT_03ff4ba8 = (hv_sense_frame[4] & 1) + hv_sense_frame[3] * '\x02';
     bVar3 = true;
     DAT_03ff4ba3 = '\x01';
     iVar4 = 0;
     do {
      if ((&DAT_03ff4ba0)[iVar4] == '\0') {
       bVar3 = false;
      }
      iVar4 = (int)(char)((char)iVar4 + '\x01');
     } while ((iVar4 < 4) && (bVar3));
     if (bVar3) {
      DAT_03ff906b = DAT_03ff4ba5;
      DAT_03ff906c = DAT_03ff4ba6;
      DAT_03ff906d = DAT_03ff4ba7;
      DAT_03ff906a = 1;
      DAT_03ff4ba4 = '\x01';
      DAT_03ff906e = DAT_03ff4ba8;
     }
    }
    iVar4 = mul_shift_round((uint)hv_sense_frame[1] * 8 + (uint)(hv_sense_frame[2] >> 4),
                cal_hv_voltage_gain,0x10);
    hv_voltage_q8 = iVar4 + cal_hv_voltage_offset;
    if (cal_hv_voltage_min_valid < hv_voltage_q8) {
     hv_voltage_inverse =
        0x40000000 / ((int)(hv_voltage_q8 + ((uint)(hv_voltage_q8 >> 0x1f) >> 0x1e)) >> 2);
    }
    else {
     hv_voltage_inverse = cal_1a334;
    }
    return 0;
   }
  }
 }
 DAT_03ff53df = DAT_03ff53df + '\x01';
 return 1;
}

/* ---- hv_sense_uart_rx at 0x284c0, called by: FUN_000319d8, FUN_000319e8 */
/* [verified] UARTC0 DMA receive into a 2 x 6 byte double buffer */

void hv_sense_uart_rx(void)

{
 bool bVar1;
 char cVar2;
 byte bVar3;
 ushort uVar4;
 uint uVar5;
 byte *pbVar6;
 bool bVar7;
 bool bVar8;
 bool bVar9;
 bool bVar10;
 
 bVar3 = DAT_fffffa04;
 bVar7 = (bVar3 & 2) != 0;
 bVar8 = (bVar3 & 1) != 0;
 bVar1 = false;
 bVar9 = (bVar3 & 4) != 0;
 cVar2 = DAT_fffff1e2;
 bVar10 = ((int)cVar2 & 0x80U) != 0;
 if (bVar10) {
  bVar3 = DAT_fffff1e2;
  DAT_fffff1e2 = bVar3 & 0x7f;
 }
 uVar4 = DAT_fffff34e;
 if ((bVar10) || (DAT_03ff5cce == '\x01')) {
  DAT_03ff5ccf = 0;
 }
 else {
  DAT_03ff5ccf = DAT_03ff5ccf + 1;
 }
 if ((DAT_03ff5cce == '\x01') && (((bVar7 || bVar8) || bVar9) || bVar10)) {
  DAT_03ff5cce = '\x02';
 }
 if (DAT_03ff5cce == '\x02') {
  if (((bVar7 || bVar8) || bVar9) || (5 < DAT_03ff5ccf)) {
   DAT_03ff5cce = '\x05';
  }
  else if ((uVar4 & 1) == 0) {
   DAT_03ff5cce = '\x03';
  }
 }
 if (DAT_03ff5cce == '\x03') {
  if (DAT_03ff5cd0 == '\x01') {
   DAT_03ff5cd0 = '\x02';
   DAT_03ff5cd1 = 1;
  }
  else {
   DAT_03ff5cd1 = 2;
   DAT_03ff5cd0 = '\x01';
  }
  DAT_03ff5cce = '\x01';
  bVar1 = true;
 }
 if (DAT_03ff5cce == '\x05') {
  if ((bVar7 || bVar8) || bVar9) {
   bVar1 = true;
   if (bVar7) {
    DAT_03ff47d5 = DAT_03ff47d5 + '\x01';
   }
   else if (bVar8) {
    DAT_03ff47d6 = DAT_03ff47d6 + '\x01';
   }
   else if (bVar9) {
    DAT_03ff47d7 = DAT_03ff47d7 + '\x01';
   }
  }
  else if (5 < DAT_03ff5ccf) {
   bVar1 = true;
   DAT_03ff5cce = '\x01';
  }
 }
 if (bVar1) {
  bVar3 = DAT_fffffa00;
  DAT_fffffa00 = bVar3 & 0xdf;
  uVar4 = DAT_fffff34e;
  DAT_fffff34e = uVar4 & 0xfffe;
  uVar5 = DAT_03ff6024 + 4;
  FUN_000689ba(DAT_03ff6024,uVar5,1);
  DAT_03ff6024 = uVar5;
  if (DAT_03ff602c <= uVar5) {
   DAT_03ff6024 = DAT_03ff6028;
  }
  if (DAT_03ff5cd0 == '\x01') {
   pbVar6 = hv_sense_rx_buffer_a;
  }
  else {
   pbVar6 = hv_sense_rx_buffer_b;
  }
  DAT_fffff346 = (uint)pbVar6 | 0x8ffe0000;
  DAT_fffff344 = 6;
  uVar4 = DAT_fffff340;
  DAT_fffff340 = uVar4 & 0x7f;
  uVar4 = DAT_fffff34e;
  DAT_fffff34e = uVar4 | 1;
  bVar3 = DAT_fffffa00;
  DAT_fffffa00 = bVar3 | 0x20;
 }
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map1d_187ac at 0x187ac */
const int16_t map1d_187ac_x[5] = { 0, 2500, 4500, 10000, 15000 }; /* 0x18796 */
const int16_t map1d_187ac_y[5] = { 0, 0, 16384, 16384, 16384 }; /* 0x18782 */
/* map1d_187b8 at 0x187b8 */
const int16_t map1d_187b8_x[5] = { 0, 2500, 4500, 10000, 15000 }; /* 0x187a0 */
const int16_t map1d_187b8_y[5] = { 16384, 16384, 0, 0, 0 }; /* 0x1878c */
/* map_thermal_heat_vs_rpm_voltage_inf at 0x18854 [inferred] x = rpm, y = voltage in 0.01 V: term added to torque in the thermal index */
const int16_t map_thermal_heat_vs_rpm_voltage_inf_x[8] = { 0, 1000, 2000, 3000, 4000, 5000, 6000, 6300 }; /* 0x187c8 */
const int16_t map_thermal_heat_vs_rpm_voltage_inf_y[6] = { 0, 5000, 8400, 11170, 13440, 17000 }; /* 0x18848 */
const int16_t map_thermal_heat_vs_rpm_voltage_inf_z[6][8] = {
    { 0, 41, 421, 2332, 3315, 3864, 4205, 4281 }, /* y = 0 */
    { 0, 41, 421, 2332, 3315, 3864, 4205, 4281 }, /* y = 5000 */
    { 0, 41, 421, 2332, 3315, 3864, 4205, 4281 }, /* y = 8400 */
    { 0, 42, 234, 1103, 2318, 3089, 3586, 3691 }, /* y = 11170 */
    { 0, 46, 245, 203, 1543, 2461, 3053, 3185 }, /* y = 13440 */
    { 0, 46, 245, 203, 1543, 2461, 3053, 3185 }, /* y = 17000 */
}; /* 0x187e8 */
/* map1d_188a4 at 0x188a4 */
const int16_t map1d_188a4_x[5] = { 0, 3500, 6250, 9000, 15000 }; /* 0x18868 */
const int16_t map1d_188a4_y[5] = { 0, 0, 0, 16384, 16384 }; /* 0x18886 */
/* map1d_188b0 at 0x188b0 */
const int16_t map1d_188b0_x[5] = { 0, 3500, 6250, 9000, 15000 }; /* 0x18872 */
const int16_t map1d_188b0_y[5] = { 0, 0, 16384, 0, 0 }; /* 0x18890 */
/* map1d_188bc at 0x188bc */
const int16_t map1d_188bc_x[5] = { 0, 3500, 6250, 9000, 15000 }; /* 0x1887c */
const int16_t map1d_188bc_y[5] = { 16384, 16384, 0, 0, 0 }; /* 0x1889a */
/* map_assist_power at 0x18ae8 [verified] W. x = motor rpm, y = HV voltage in 0.05 V. Limits assist in the drive logs */
const uint16_t map_assist_power_x[16] = { 90, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6300, 6300, 6300 }; /* 0x18aa8 */
const int16_t map_assist_power_y[6] = { 1680, 1900, 2234, 2688, 2688, 2688 }; /* 0x1890c */
const int16_t map_assist_power_z[6][16] = {
    { 942, 4922, 8000, 8313, 8031, 7729, 7477, 7359, 7352, 7206, 7125, 7060, 6913, 6763, 6763, 6763 }, /* y = 1680 */
    { 942, 4922, 8711, 10000, 9180, 8857, 8588, 8505, 8419, 8162, 7773, 7385, 6996, 6763, 6763, 6763 }, /* y = 1900 */
    { 942, 4974, 9215, 10000, 10000, 10000, 10000, 8939, 8551, 8162, 7773, 7385, 6996, 6763, 6763, 6763 }, /* y = 2234 */
    { 942, 4974, 9215, 10000, 10000, 10000, 10000, 8939, 8551, 8162, 7773, 7385, 6996, 6763, 6763, 6763 }, /* y = 2688 */
    { 942, 4974, 9215, 10000, 10000, 10000, 10000, 8939, 8551, 8162, 7773, 7385, 6996, 6763, 6763, 6763 }, /* y = 2688 */
    { 942, 4974, 9215, 10000, 10000, 10000, 10000, 8939, 8551, 8162, 7773, 7385, 6996, 6763, 6763, 6763 }, /* y = 2688 */
}; /* 0x18924 */
/* map_regen_power at 0x18afc [verified] W. x = motor rpm, y = HV voltage in 0.05 V. Limits regen in the drive logs */
const uint16_t map_regen_power_x[16] = { 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6300, 6300, 6300, 6300 }; /* 0x18ac8 */
const int16_t map_regen_power_y[6] = { 1680, 2234, 2688, 2688, 2688, 2688 }; /* 0x18918 */
const int16_t map_regen_power_z[6][16] = {
    { -5236, -8796, -10063, -10087, -9775, -9689, -9562, -9577, -9571, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 1680 */
    { -5236, -9215, -13590, -13194, -12840, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2234 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
    { -5236, -9215, -14000, -14000, -13118, -12243, -11369, -10494, -9620, -8745, -7871, -6996, -6471, -6471, -6471, -6471 }, /* y = 2688 */
}; /* 0x189e4 */
/* map_angle_limit_max_inf at 0x18cec [inferred] x = motor rpm, y = HV voltage in 0.05 V: voltage-vector angle limit, 4096 = 90 degrees */
const uint16_t map_angle_limit_max_inf_x[16] = { 940, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6300, 6300, 6300, 6300 }; /* 0x18cac */
const int16_t map_angle_limit_max_inf_y[6] = { 1680, 1900, 2234, 2688, 2688, 2688 }; /* 0x18b10 */
const int16_t map_angle_limit_max_inf_z[6][16] = {
    { 4096, 4096, 4551, 4551, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 3641, 3641, 3641, 3641, 3641 }, /* y = 1680 */
    { 4096, 4096, 4779, 4096, 4096, 4096, 4096, 3641, 3186, 2731, 2731, 2731, 2731, 2731, 2731, 2731 }, /* y = 1900 */
    { 4096, 4096, 3641, 3641, 3641, 3641, 2731, 2731, 2731, 2276, 2276, 2276, 2276, 2276, 2276, 2276 }, /* y = 2234 */
    { 4096, 4096, 3641, 2731, 2731, 2731, 2276, 2731, 2276, 1820, 1820, 1820, 1820, 1820, 1820, 1820 }, /* y = 2688 */
    { 4096, 4096, 3641, 2731, 2731, 2731, 2276, 2731, 2276, 1820, 1820, 1820, 1820, 1820, 1820, 1820 }, /* y = 2688 */
    { 4096, 4096, 3641, 2731, 2731, 2731, 2276, 2731, 2276, 1820, 1820, 1820, 1820, 1820, 1820, 1820 }, /* y = 2688 */
}; /* 0x18b2a */
/* map_angle_limit_min_inf at 0x18d00 [inferred] x = motor rpm, y = HV voltage in 0.05 V: voltage-vector angle limit */
const uint16_t map_angle_limit_min_inf_x[16] = { 940, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6300, 6300, 6300, 6300 }; /* 0x18ccc */
const int16_t map_angle_limit_min_inf_y[6] = { 1680, 2234, 2688, 2688, 2688, 2688 }; /* 0x18b1c */
const int16_t map_angle_limit_min_inf_z[6][16] = {
    { -4324, -4324, -4551, -4551, -4096, -4096, -4096, -4096, -3641, -2731, -2503, -2276, -2276, -2276, -2276, -2276 }, /* y = 1680 */
    { -4324, -4324, -3868, -4551, -4551, -3868, -3186, -2731, -2276, -2276, -1820, -1820, -1820, -1820, -1820, -1820 }, /* y = 2234 */
    { -3641, -4324, -3868, -3413, -3186, -2731, -2276, -2276, -1820, -1820, -1820, -1365, -1365, -1365, -1365, -1365 }, /* y = 2688 */
    { -3641, -4324, -3868, -3413, -3186, -2731, -2276, -2276, -1820, -1820, -1820, -1365, -1365, -1365, -1365, -1365 }, /* y = 2688 */
    { -3641, -4324, -3868, -3413, -3186, -2731, -2276, -2276, -1820, -1820, -1820, -1365, -1365, -1365, -1365, -1365 }, /* y = 2688 */
    { -3641, -4324, -3868, -3413, -3186, -2731, -2276, -2276, -1820, -1820, -1820, -1365, -1365, -1365, -1365, -1365 }, /* y = 2688 */
}; /* 0x18bea */
const int16_t cal_1874e = 32767; /* 0x1874e */
const int16_t cal_18750 = 0; /* 0x18750 */
const int16_t cal_18752 = 0; /* 0x18752 */
const int16_t cal_18754 = -32768; /* 0x18754 */
const int16_t cal_18762 = 32767; /* 0x18762 */
const int16_t cal_default_temperature = 250; /* 0x18776 [verified] 0.1 C */
const int16_t cal_default_hv_voltage = 200; /* 0x18778 [verified] 0.05 V = 10 V */
const int16_t cal_1877a = 0; /* 0x1877a */
const int16_t cal_1877c = 0; /* 0x1877c */
const int16_t cal_default_rpm = 0; /* 0x1877e [verified] */
const int16_t cal_18780 = 0; /* 0x18780 */
const int16_t cal_187c6 = 131; /* 0x187c6 */
const int16_t cal_187d8 = 16384; /* 0x187d8 */
const int16_t cal_187da = 0; /* 0x187da */
const int16_t cal_187dc = -2; /* 0x187dc */
const int16_t cal_187de = 4; /* 0x187de */
const int16_t cal_187e0 = 5; /* 0x187e0 */
const int16_t cal_187e2 = 14; /* 0x187e2 */
const int16_t cal_187e4 = 12; /* 0x187e4 */
const int16_t cal_187e6 = 34; /* 0x187e6 */
const int16_t cal_thermal_index_release = 3277; /* 0x188c8 [verified] 0.2 */
const int16_t cal_thermal_index_trip = 13107; /* 0x188ca [verified] 0.8 */
const int16_t cal_thermal_limit_ramp = 200; /* 0x188cc [verified] 0.01 Nm per tick */
const int16_t cal_thermal_hot_max = 10000; /* 0x188ce [verified] 0.01 Nm: limit while tripped */
const int16_t cal_thermal_hot_min = -2000; /* 0x188d0 [verified] 0.01 Nm: regen cut to -20 Nm while tripped */
const int16_t cal_thermal_ok_max = 10000; /* 0x188d2 [verified] 0.01 Nm */
const int16_t cal_thermal_ok_min = -10000; /* 0x188d4 [verified] 0.01 Nm */
const int16_t cal_188d6 = 10240; /* 0x188d6 */
const int16_t cal_188d8 = 400; /* 0x188d8 */
const int16_t cal_188da = 750; /* 0x188da */
const int16_t cal_188dc = 880; /* 0x188dc */
const int16_t cal_188de = 1000; /* 0x188de */
const uint16_t cal_188e0 = 40; /* 0x188e0 */
const uint16_t cal_188e2 = 0; /* 0x188e2 */
const uint16_t cal_188e4 = 32768; /* 0x188e4 */
const uint16_t cal_188e6 = 65535; /* 0x188e6 */
const int16_t cal_temperature_limit_max[5] = { 10000, 10000, 10000, 10000, 10000 }; /* 0x188e8 [verified] 0.01 Nm: hottest, hot, warm, normal, fault. No cut at any temperature in J040 */
const int16_t cal_temperature_limit_min[5] = { -10000, -10000, -10000, -10000, -10000 }; /* 0x188f2 [verified] 0.01 Nm */
const int16_t cal_temperature_limit_ramp = 200; /* 0x188fc [verified] 0.01 Nm per tick */
const int16_t cal_temperature_thresholds[6] = { 32767, 32767, 32767, 32767, 32767, 32767 }; /* 0x188fe [verified] enter/stay pairs, 0.1 C: never reached, so the temperature limit is switched off in J040 */
const uint16_t cal_1890a = 65535; /* 0x1890a */
const int16_t cal_assist_torque_default = 10000; /* 0x18aa4 [verified] 0.01 Nm, used when voltage or rpm is invalid */
const int16_t cal_regen_torque_default = -10000; /* 0x18aa6 [verified] 0.01 Nm, used when voltage or rpm is invalid */
const int16_t cal_angle_max_default = 4779; /* 0x18b28 [verified] */
const int16_t cal_angle_min_default = -4551; /* 0x18caa [verified] */
const int16_t cal_torque_clamp_max = 10000; /* 0x18d14 [verified] 0.01 Nm = +100 Nm */
const int16_t cal_torque_clamp_min = -10000; /* 0x18d16 [verified] 0.01 Nm = -100 Nm */
const int32_t cal_hv_voltage_gain = 4259840; /* 0x1a330 [verified] 65.0 * 65536: raw count to V * 256 */
const int32_t cal_1a334 = 1677722; /* 0x1a334 */
const int32_t cal_hv_voltage_min_valid = 2560; /* 0x1a338 [verified] 10 V */
const int32_t cal_hv_voltage_offset = 2560; /* 0x1a33c [verified] 10 V */

/* ===== GLOBALS USED ===== */
extern byte hv_sense_rx_buffer_a[6]; /* 0x3ff4008 [verified] UARTC0 frame */
extern byte hv_sense_rx_buffer_b[6]; /* 0x3ff400e [verified] UARTC0 frame */
extern byte temperature_limit_active; /* 0x3ff4941 [verified] */
extern short hv_side_temperature; /* 0x3ff4978 [verified] 0.1 C, probably the inverter */
extern byte hv_voltage_status; /* 0x3ff497a [verified] 1 = valid */
extern short hv_voltage_limits; /* 0x3ff497c [verified] 0.05 V, input of the power maps */
extern byte motor_rpm_status; /* 0x3ff4989 [verified] 1 = valid */
extern short motor_rpm_limits; /* 0x3ff498a [verified] rpm, input of the power maps */
extern short thermal_limit_max_ramped; /* 0x3ff49a4 [verified] 0.01 Nm */
extern short thermal_limit_min_ramped; /* 0x3ff49a6 [verified] 0.01 Nm */
extern short thermal_limit_max_target; /* 0x3ff49a8 [verified] 0.01 Nm */
extern short thermal_limit_min_target; /* 0x3ff49aa [verified] 0.01 Nm */
extern short temperature_limit_max_target; /* 0x3ff49b2 [verified] 0.01 Nm */
extern short temperature_limit_min_target; /* 0x3ff49b4 [verified] 0.01 Nm */
extern short temperature_limit_max; /* 0x3ff49b6 [verified] 0.01 Nm */
extern short temperature_limit_min; /* 0x3ff49b8 [verified] 0.01 Nm */
extern short hv_side_temperature_filtered; /* 0x3ff49ba [verified] 0.1 C */
extern short assist_power_limit; /* 0x3ff49bc [verified] W */
extern short regen_power_limit; /* 0x3ff49be [verified] W, negative */
extern short assist_torque_from_map; /* 0x3ff49c0 [verified] 0.01 Nm */
extern short regen_torque_from_map; /* 0x3ff49c2 [verified] 0.01 Nm */
extern short angle_limit_max_map_inf; /* 0x3ff49c4 [inferred] */
extern short angle_limit_min_map_inf; /* 0x3ff49c6 [inferred] */
extern short thermal_limit_max; /* 0x3ff49c8 [verified] 0.01 Nm */
extern short thermal_limit_min; /* 0x3ff49ca [verified] 0.01 Nm */
extern short motor_rpm; /* 0x3ff4b96 [verified] rpm */
extern short hv_voltage_005v; /* 0x3ff4b9a [verified] 0.05 V */
extern byte hv_sense_frame[5]; /* 0x3ff5298 [verified] type byte, voltage, status, data */
extern byte hv_sense_status_bit0; /* 0x3ff53da [verified] */
extern byte hv_sense_status_bit1; /* 0x3ff53dc [verified] */
extern int hv_voltage_inverse; /* 0x3ff53f0 [verified] 0x40000000 / (hv_voltage_q8 / 4) */
extern int hv_voltage_q8; /* 0x3ff53f4 [verified] V * 256 */
extern short motor_thermal_index; /* 0x3ff9066 [verified] 0x4000 = 1.0: trips at 0.8, releases at 0.2 */

/* ===== OTHER FUNCTIONS CALLED ===== */
void hv_sense_uart_rx(void);
int FUN_00047ed4(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);
int lookup_2d(char *param_1,int param_2,int param_3);
uint lookup_1d(byte *param_1,uint param_2);
int lowpass_q16(undefined4 param_1,undefined4 param_2,uint param_3);
int clamp(int param_1,int param_2,int param_3);
int FUN_0004c400(int param_1);
int sat_s16(int param_1);
uint abs_s32(uint param_1);
int FUN_0004c470(ushort param_1);
void motor_thermal_limits(void);
void motor_torque_limits_from_maps(short *param_1,short *param_2,short *param_3,short *param_4);
undefined4 hv_sense_frame_decode(void);
void motor_control_task(void);
void can_and_limits_task(void);
void FUN_0005f65c(uint param_1);
void FUN_0005f894(uint param_1);
void FUN_00060b74(undefined2 *param_1,undefined1 *param_2);
void FUN_00060b84(undefined1 *param_1,undefined1 *param_2);
void FUN_00060b94(undefined4 param_1,undefined1 *param_2);
void get_motor_rpm(short *param_1,undefined1 *param_2);
void FUN_00060bd4(undefined1 *param_1,byte *param_2);
void get_hv_voltage(short *param_1,undefined1 *param_2);
void get_hv_side_temperature(ushort *param_1,undefined1 *param_2);
void FUN_00060cd4(undefined4 param_1,undefined1 *param_2);
void FUN_00060cf0(undefined2 *param_1,undefined1 *param_2);
void FUN_00060d04(undefined4 param_1,undefined1 *param_2);
void FUN_00060d20(ushort *param_1,undefined1 *param_2);
void FUN_00060d48(undefined4 param_1,undefined1 *param_2);
uint mul_div_s32(uint param_1,uint param_2,uint param_3);
undefined4 mul_shift_round(int param_1,int param_2,uint param_3);
int FUN_000689ba(int *param_1,int *param_2,byte *param_3);
