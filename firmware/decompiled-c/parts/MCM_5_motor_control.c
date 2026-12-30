/* MCM_5_motor_control. From 1K001-RBJ-J040. Self-contained part: functions first, then the calibration values and globals they use.
   Included: motor_control_task */

/* ===== FUNCTIONS ===== */
/* ---- motor_control_task at 0x575d0, called by: FUN_00031934 */
/* [verified] derating gain, final torque limits, actual torque filter, Id/Iq references and current
  control */

void motor_control_task(void)

{
 int *piVar1;
 undefined4 uVar2;
 short sVar3;
 int iVar4;
 int iVar5;
 int iVar6;
 int iVar7;
 uint uVar8;
 int iVar9;
 undefined4 uVar10;
 int iVar11;
 byte bVar12;
 short sVar13;
 char cVar14;
 uint uVar15;
 byte bVar16;
 uint uVar17;
 uint uVar18;
 bool bVar19;
 short asStack_166 [2];
 char local_161;
 short sStack_160;
 short sStack_15e;
 int iStack_15c;
 undefined4 uStack_158;
 undefined4 uStack_154;
 int iStack_150;
 short sStack_14a;
 uint uStack_148;
 short sStack_142;
 int iStack_140;
 int iStack_13c;
 short sStack_136;
 int local_134;
 int local_130;
 int local_12c;
 int local_128;
 uint uStack_124;
 int local_120;
 int local_11c;
 short sStack_118;
 short sStack_116;
 int local_114;
 int local_110;
 int local_10c;
 short local_108;
 short local_106;
 short sStack_104;
 short local_102;
 short sStack_100;
 short sStack_fe;
 int *piStack_fc;
 int iStack_f8;
 int *piStack_f4;
 int *piStack_f0;
 int iStack_ec;
 int iStack_e8;
 int local_e4;
 int local_e0;
 int local_dc;
 short local_d6;
 int iStack_d4;
 undefined4 uStack_d0;
 int iStack_cc;
 short sStack_c6;
 short sStack_c4;
 short sStack_c2;
 int local_c0;
 int local_bc;
 undefined4 uStack_b8;
 short sStack_b4;
 short sStack_b2;
 int *piStack_b0;
 int local_ac;
 int iStack_a8;
 int iStack_a4;
 undefined4 uStack_a0;
 undefined4 uStack_9c;
 int local_98;
 int iStack_94;
 int iStack_90;
 undefined4 uStack_8c;
 int iStack_88;
 int iStack_84;
 int local_80;
 short sStack_7a;
 short sStack_78;
 short local_76;
 undefined4 uStack_74;
 int iStack_70;
 int iStack_6c;
 int local_68;
 short sStack_62;
 short sStack_60;
 short local_5e;
 undefined4 uStack_5c;
 undefined4 uStack_58;
 int iStack_54;
 int iStack_50;
 int local_4c;
 short sStack_46;
 short sStack_44;
 short local_42;
 undefined4 uStack_40;
 undefined4 uStack_3c;
 undefined4 uStack_38;
 byte bStack_34;
 undefined1 uStack_33;
 ushort uStack_32;
 ushort uStack_30;
 ushort uStack_2e;
 
 local_161 = '\0';
 asStack_166[1] = 0;
 asStack_166[0] = 0;
 iVar4 = FUN_00049284();
 if (iVar4 == 1) {
  iVar4 = FUN_00049284();
  if (iVar4 == 1) {
   local_161 = DAT_03ff51ac;
   cVar14 = DAT_03ff5179;
  }
  else {
   local_161 = '\0';
   cVar14 = '\x02';
  }
  if ((cVar14 == '\x01') && (local_161 != '\0')) {
   get_supply_voltages_inf(asStack_166 + 1,asStack_166);
   if (DAT_03ff5396 == '\x01') {
    if (asStack_166[0] < DAT_03ff53d0) {
     DAT_03ff5396 = '\x02';
     DAT_03ff5b7c = DAT_03ff53a8;
    }
   }
   else if (asStack_166[0] < DAT_03ff53bc) {
    DAT_03ff5b7c = DAT_03ff53a8;
   }
   else if (DAT_03ff5b7c == 0) {
    DAT_03ff5396 = '\x01';
   }
   bVar19 = DAT_03ff5396 == '\x02';
  }
  else {
   bVar19 = true;
  }
 }
 else {
  bVar19 = true;
 }
 iVar4 = hv_sense_frame_get(hv_sense_frame);
 bVar12 = DAT_03ff4d76;
 cVar14 = DAT_03ff4d74;
 switch(DAT_03ff5297) {
 case '\0':
  if (bVar19) {
   DAT_03ff5297 = '\x02';
  }
  else if (iVar4 == 0) {
   if (DAT_03ff5b60 == 0) {
    DAT_03ff5b5c = cal_1a28a;
    DAT_03ff5297 = '\x04';
   }
  }
  else {
   DAT_03ff5b60 = cal_1a290;
   DAT_03ff5b5e = cal_1a28c;
   hv_sense_frame_decode();
   DAT_03ff5297 = '\x01';
  }
  break;
 case '\x01':
 case '\x11':
  if (bVar19) {
   DAT_03ff5297 = '\x02';
  }
  else if (iVar4 == 0) {
   if (DAT_03ff5b60 == 0) {
    DAT_03ff5b5c = cal_1a28a;
    DAT_03ff5297 = '\x04';
   }
  }
  else {
   iVar4 = hv_sense_frame_decode();
   cVar14 = DAT_03ff4d74;
   if (iVar4 == 0) {
    DAT_03ff5b60 = cal_1a290;
    if ((DAT_03ff5b5e == 0) && (DAT_03ff5297 != '\x11')) {
     DAT_03ff5297 = '\x11';
     bVar12 = (byte)DAT_03ff4e06;
     if ((DAT_03ff4e77 == '\0' && (&DAT_03ff4e7c)[bVar12] == '\0') &&
       (&DAT_03ff4cf9)[bVar12] == '\0') {
      bVar16 = 1;
      DAT_03ff4e77 = '\x01';
      critical_enter_inf(8);
      iVar4 = 0;
      do {
       if ((&DAT_03ff4d1c)[iVar4 * 4] == cVar14) {
        bVar16 = bVar16 & (&DAT_03ff4e61)[iVar4];
       }
       if (cVar14 == (&DAT_03ff4d20)[iVar4 * 4]) {
        bVar16 = bVar16 & (&DAT_03ff4e62)[iVar4];
       }
       if (cVar14 == (&DAT_03ff4d24)[iVar4 * 4]) {
        bVar16 = bVar16 & (&DAT_03ff4e63)[iVar4];
       }
       iVar4 = iVar4 + 3;
      } while (iVar4 < 0x1b);
      if (bVar16 != 0) {
       (&DAT_03ff4e7c)[bVar12] = bVar16;
      }
      critical_exit_inf();
     }
    }
   }
   else if (DAT_03ff5b60 == 0) {
    DAT_03ff5b5c = cal_1a28a;
    DAT_03ff5297 = '\x04';
   }
  }
  break;
 case '\x02':
  if (iVar4 != 0) {
   hv_sense_frame_decode();
  }
  if (!bVar19) {
   DAT_03ff5b60 = cal_1a28e;
   DAT_03ff5297 = '\0';
  }
  break;
 case '\x04':
  if (bVar19) {
   DAT_03ff5297 = '\x02';
  }
  else if (iVar4 == 0) {
   if (DAT_03ff5b5c == 0) {
    DAT_03ff5297 = '\b';
    uVar8 = (uint)(byte)DAT_03ff4e06;
    DAT_03ff4d14 = DAT_03ff4d74;
    critical_enter_inf();
    DAT_03ff4cf4 = 1;
    (&DAT_03ff4cf9)[uVar8] = 1;
    DAT_03ff4e77 = '\0';
    (&DAT_03ff4e7c)[uVar8] = 0;
    if (DAT_03ff4cdd == '\0') {
     sStack_160 = DAT_03ff535c;
     if (cal_18e26 == 1) {
      DAT_03ff4c98 = DAT_03ff5364;
     }
     else if (cal_18e26 == 2) {
      DAT_03ff4c98 = DAT_03ff5360;
     }
     else if (cal_18e26 == 3) {
      DAT_03ff4c98 = DAT_03ff5368;
     }
     else {
      DAT_03ff4c98 = DAT_03ff536c;
     }
     DAT_03ff4c88 = DAT_03ff5120;
     DAT_03ff4c90 = DAT_03ff5124;
     DAT_03ff4c8c = DAT_03ff5148;
     DAT_03ff4c94 = DAT_03ff514c;
     if (cal_18e27 == 0) {
      critical_enter_inf(9);
      DAT_03ff4ca4 = DAT_03ff5158;
      DAT_03ff4ca8 = DAT_03ff515c;
      critical_exit_inf();
     }
     else {
      critical_enter_inf(9);
      DAT_03ff4ca4 = DAT_03ff50b4;
      DAT_03ff4ca8 = DAT_03ff50b8;
      critical_exit_inf();
     }
     DAT_03ff4ca0 = torque_actual_q8;
     DAT_03ff4c9c = DAT_03ff5094;
     DAT_03ff4cac = DAT_03ff4b64;
     DAT_03ff4d16 = cVar14;
     DAT_03ff4cdd = '\x01';
    }
    DAT_03ff4d15 = DAT_03ff4d15 | bVar12;
    if (DAT_03ff4d15 == 3) {
     DAT_03ff4d15 = 2;
    }
    critical_exit_inf();
   }
  }
  else {
   iVar4 = hv_sense_frame_decode();
   bVar12 = DAT_03ff4d76;
   cVar14 = DAT_03ff4d74;
   if (iVar4 == 0) {
    DAT_03ff5b60 = cal_1a290;
    DAT_03ff5b5e = cal_1a28c;
    DAT_03ff5297 = '\x01';
   }
   else if (DAT_03ff5b5c == 0) {
    DAT_03ff5297 = '\b';
    uVar8 = (uint)(byte)DAT_03ff4e06;
    DAT_03ff4d14 = DAT_03ff4d74;
    critical_enter_inf();
    DAT_03ff4cf4 = 1;
    (&DAT_03ff4cf9)[uVar8] = 1;
    DAT_03ff4e77 = '\0';
    (&DAT_03ff4e7c)[uVar8] = 0;
    if (DAT_03ff4cdd == '\0') {
     sStack_15e = DAT_03ff535c;
     if (cal_18e26 == 1) {
      DAT_03ff4c98 = DAT_03ff5364;
     }
     else if (cal_18e26 == 2) {
      DAT_03ff4c98 = DAT_03ff5360;
     }
     else if (cal_18e26 == 3) {
      DAT_03ff4c98 = DAT_03ff5368;
     }
     else {
      DAT_03ff4c98 = DAT_03ff536c;
     }
     DAT_03ff4c88 = DAT_03ff5120;
     DAT_03ff4c90 = DAT_03ff5124;
     DAT_03ff4c8c = DAT_03ff5148;
     DAT_03ff4c94 = DAT_03ff514c;
     if (cal_18e27 == 0) {
      critical_enter_inf(9);
      DAT_03ff4ca4 = DAT_03ff5158;
      DAT_03ff4ca8 = DAT_03ff515c;
      critical_exit_inf();
     }
     else {
      critical_enter_inf(9);
      DAT_03ff4ca4 = DAT_03ff50b4;
      DAT_03ff4ca8 = DAT_03ff50b8;
      critical_exit_inf();
     }
     DAT_03ff4ca0 = torque_actual_q8;
     DAT_03ff4c9c = DAT_03ff5094;
     DAT_03ff4cac = DAT_03ff4b64;
     DAT_03ff4d16 = cVar14;
     DAT_03ff4cdd = '\x01';
    }
    DAT_03ff4d15 = DAT_03ff4d15 | bVar12;
    if (DAT_03ff4d15 == 3) {
     DAT_03ff4d15 = 2;
    }
    critical_exit_inf();
   }
  }
 }
 DAT_03ff52c4 = mul_shift(DAT_03ff5364,cal_1a2a8,0x1c);
 motor_speed_signed_q8_inf = mul_shift(DAT_03ff536c,cal_1a2a8,0x1c);
 if ((int)DAT_03ff52c4 < 0) {
  DAT_03ff52c0 = ~DAT_03ff52c4 + 1;
 }
 else {
  DAT_03ff52c0 = DAT_03ff52c4;
 }
 if (motor_speed_signed_q8_inf < 0) {
  DAT_03ff52c8 = ~motor_speed_signed_q8_inf + 1;
 }
 else {
  DAT_03ff52c8 = motor_speed_signed_q8_inf;
 }
 iStack_150 = 0;
 sStack_14a = 0;
 if (cal_18708 != 0) {
  sStack_14a = DAT_03ff535c;
  if (cal_19064 == 1) {
   iStack_150 = DAT_03ff5364;
  }
  else if (cal_19064 == 2) {
   iStack_150 = DAT_03ff5360;
  }
  else if (cal_19064 == 3) {
   iStack_150 = DAT_03ff5368;
  }
  else {
   iStack_150 = DAT_03ff536c;
  }
  uVar10 = mul_shift_round(iStack_150,cal_195d4,0x10);
  iVar4 = mul_shift_round(DAT_03ff54ac,cal_195cc,0x18);
  DAT_03ff4f60 = (undefined2)(iVar4 * 10000);
  uVar8 = mul_shift_round(iVar4 * 10000,uVar10,0x18);
  iVar4 = mul_shift_round(uVar8,cal_195d0,0x10);
  DAT_03ff4f68 = iStack_150;
  uStack_154 = 0;
  if (iVar4 < cal_1906c) {
   iStack_15c = 0;
   uStack_158 = 0;
   iVar4 = 0;
   iVar7 = 0;
   iVar9 = 0;
   iVar11 = 0;
   iVar5 = 0;
   iVar6 = 0;
  }
  else if (iVar4 < cal_19068) {
   uVar17 = uVar8 + ((uint)((int)uVar8 >> 0x1f) >> 0x10);
   uVar18 = uVar17 >> 0x10;
   uVar15 = uVar18 + 1 & 0xffff;
   uVar8 = uVar8 & 0xff00;
   DAT_03ff4f62 = (undefined2)(uVar17 >> 0x10);
   DAT_03ff4f64 = (undefined2)(uVar18 + 1);
   DAT_03ff4f66 = (undefined2)uVar8;
   iVar5 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019070 + uVar18 * 0x1c),
               *(undefined4 *)(&DAT_00019070 + uVar15 * 0x1c));
   iVar11 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019074 + uVar18 * 0x1c),
                *(undefined4 *)(&DAT_00019074 + uVar15 * 0x1c));
   iVar9 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019078 + uVar18 * 0x1c),
               *(undefined4 *)(&DAT_00019078 + uVar15 * 0x1c));
   iVar7 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_0001907c + uVar18 * 0x1c),
               *(undefined4 *)(&DAT_0001907c + uVar15 * 0x1c));
   iVar4 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019080 + uVar18 * 0x1c),
               *(undefined4 *)(&DAT_00019080 + uVar15 * 0x1c));
   iStack_15c = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019084 + uVar18 * 0x1c),
                  *(undefined4 *)(&DAT_00019084 + uVar15 * 0x1c));
   uStack_158 = 0;
   iVar6 = interpolate_q16(uVar8,*(undefined4 *)(&DAT_00019088 + uVar18 * 0x1c),
               *(undefined4 *)(&DAT_00019088 + uVar15 * 0x1c));
  }
  else {
   iStack_15c = cal_195c4;
   uStack_158 = 0;
   iVar4 = cal_195c0;
   iVar7 = cal_195bc;
   iVar9 = cal_195b8;
   iVar11 = cal_195b4;
   iVar5 = cal_195b0;
   iVar6 = cal_195c8;
  }
  critical_enter_inf(10);
  DAT_03ff4f6c = uStack_154;
  DAT_03ff4f84 = 0;
  DAT_03ff4f88 = iStack_15c;
  DAT_03ff4f8c = uStack_158;
  DAT_03ff4f70 = iVar5;
  DAT_03ff4f74 = iVar11;
  DAT_03ff4f78 = iVar9;
  DAT_03ff4f7c = iVar7;
  DAT_03ff4f80 = iVar4;
  DAT_03ff4f90 = iVar6;
  critical_exit_inf();
 }
 sVar13 = DAT_03ff4f2a;
 if (0x1fff < DAT_03ff4f2a) {
  sVar13 = DAT_03ff4f2a + -0x4000;
 }
 DAT_03ff5036 = DAT_03ff5114 - cal_1962a;
 DAT_03ff5038 = DAT_03ff5116 + cal_1962c;
 if (((cal_19628 == 1) && (drive_mode_request_inf != 0)) && (cal_19630 <= motor_speed_q8)) {
  if (DAT_03ff4f24 == '\0') {
   if (((torque_request_q8 < 0) || (DAT_03ff5036 <= sVar13)) &&
     ((-1 < torque_request_q8 || (sVar13 <= DAT_03ff5038)))) {
    gain_ramp_state = 1;
   }
   else {
    gain_ramp_state = 3;
   }
  }
  else {
   gain_ramp_state = 2;
  }
 }
 else {
  gain_ramp_state = 1;
 }
 iVar4 = FUN_0004a0a0(&sStack_142);
 DAT_03ff52a2 = sStack_142 * (ushort)cal_1a29c;
 if (0x2000 < DAT_03ff52a2) {
  DAT_03ff52a2 = DAT_03ff52a2 + -0x4000;
 }
 uStack_148 = DAT_03ff52c0;
 if (cal_1a298 <= (int)DAT_03ff52c0) {
  if (iVar4 == 1) {
   bVar19 = true;
   DAT_03ff52a4 = DAT_03ff52a2;
  }
  else {
   bVar19 = true;
   if (iVar4 != 2) {
    DAT_03ff52a4 = 0;
    DAT_03ff529e = 0;
    bVar19 = false;
    DAT_03ff52a0 = 0;
   }
  }
  if (bVar19) {
   sVar13 = DAT_03ff52a4 - DAT_03ff52a0;
   if ((int)cal_1a294 < (int)sVar13) {
    sVar13 = cal_1a294;
   }
   else if ((int)sVar13 < (int)(~(int)cal_1a294 + 1U)) {
    sVar13 = ~cal_1a294 + 1;
   }
   DAT_03ff52a0 = DAT_03ff52a0 + sVar13;
   if ((int)cal_1a292 < (int)DAT_03ff52a0) {
    DAT_03ff529e = cal_1a292 - DAT_03ff52a0 & 0x3fff;
   }
   else if ((int)DAT_03ff52a0 < (int)(~(int)cal_1a292 + 1U)) {
    DAT_03ff529e = (~cal_1a292 + 1U) - DAT_03ff52a0 & 0x3fff;
   }
   else {
    DAT_03ff529e = 0;
   }
  }
 }
 sStack_136 = gain_ramp;
 if (gain_ramp_state != 1) {
  if (gain_ramp_state == 2) {
   sStack_136 = gain_ramp - cal_gain_ramp_down;
   if (sStack_136 < 1) {
    sStack_136 = 0;
   }
  }
  else {
   sStack_136 = gain_ramp + cal_gain_ramp_up;
   if (0x3fff < sStack_136) {
    sStack_136 = 0x4000;
   }
  }
 }
 gain_ramp = sStack_136;
 if (cal_overspeed_start < motor_speed_q8) {
  if (motor_speed_q8 < cal_overspeed_start + 0x10000) {
   overspeed_factor = (cal_overspeed_start + 0x10000) - motor_speed_q8;
   sStack_136 = (short)(sStack_136 * overspeed_factor +
              ((uint)(sStack_136 * overspeed_factor >> 0x1f) >> 0x10) >> 0x10);
  }
  else {
   sStack_136 = 0;
   overspeed_factor = 0;
  }
 }
 iStack_140 = hv_voltage_q8;
 iStack_13c = hv_voltage_inverse;
 if (hv_voltage_q8 <= cal_undervoltage_start) {
  if (cal_undervoltage_end < hv_voltage_q8) {
   undervoltage_factor = (hv_voltage_q8 - cal_undervoltage_end) * cal_undervoltage_slope;
   sStack_136 = mul_shift_round(undervoltage_factor,(int)sStack_136,0x1c);
  }
  else {
   sStack_136 = 0;
   undervoltage_factor = 0;
  }
 }
 derating_gain = sStack_136;
 local_130 = 0;
 local_134 = 0;
 critical_enter_inf(8);
 local_130 = torque_limit_max_q8;
 local_134 = torque_limit_min_q8;
 critical_exit_inf();
 iVar4 = local_130 * derating_gain;
 torque_max_final_q8 = (int)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x12)) >> 0xe;
 iVar4 = local_134 * derating_gain;
 torque_min_final_q8 = (int)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x12)) >> 0xe;
 if (drive_mode_request_inf == 0x12) {
  torque_actual_filter_state[0] = 0;
  torque_actual_filter_state[1] = 0;
  local_128 = 0;
  torque_actual_q8 = 0;
  local_12c = 0;
 }
 else {
  local_12c = torque_min_final_q8;
  local_128 = torque_max_final_q8;
  if (drive_mode_request_inf == 0) {
   torque_actual_filter_state[0] = 0;
   torque_actual_q8 = 0;
   torque_actual_filter_state[1] = 0;
  }
  else {
   uVar10 = clamp(torque_request_q8,torque_min_final_q8,torque_max_final_q8);
   torque_actual_q8 = lowpass_step(uVar10,torque_actual_filter_state,cal_actual_torque_lag);
  }
 }
 DAT_03ff508c = local_128;
 DAT_03ff5090 = local_12c;
 DAT_03ff5094 = 0;
 local_108 = 0;
 local_114 = 0;
 torque_actual_copy_q8 = torque_actual_q8;
 if (control_method == 0x21) {
  local_110 = 0;
  local_10c = 0;
  if (cal_1a1f4 == 2) {
   uStack_124 = DAT_03ff4f4c + torque_actual_q8;
  }
  else {
   uStack_124 = torque_actual_q8;
  }
  uVar8 = uStack_124;
  DAT_03ff4fe0 = uStack_124;
  if ((int)uStack_124 < 0) {
   uVar15 = ~uStack_124;
   uVar8 = mul_shift(uVar15 + 1,0x19999a,0x20);
   uVar17 = uVar8 & 0xff;
   iVar4 = (uVar15 + 1 + (uVar8 & 0xff) * -0xa00) * 0x199a;
   uVar15 = iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8 & 0xffff;
   uVar8 = (uVar8 & 0xff) + 1 & 0xff;
   if (0x14 < uVar8) {
    uVar8 = 0x14;
    uVar17 = 0x14;
   }
   local_11c = interpolate_q16(uVar15,table_id_negative_torque[uVar17],
                 table_id_negative_torque[uVar8]);
   local_120 = interpolate_q16(uVar15,table_iq_negative_torque[uVar17],
                 table_iq_negative_torque[uVar8]);
  }
  else {
   uVar15 = mul_shift(uStack_124,0x19999a,0x20);
   uVar17 = uVar15 & 0xff;
   iVar4 = (uVar8 + (uVar15 & 0xff) * -0xa00) * 0x199a;
   uVar18 = iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8 & 0xffff;
   uVar8 = (uVar15 & 0xff) + 1 & 0xff;
   if (0x14 < uVar8) {
    uVar8 = 0x14;
    uVar17 = 0x14;
   }
   local_11c = interpolate_q16(uVar18,table_id_positive_torque[uVar17],
                 table_id_positive_torque[uVar8]);
   local_120 = interpolate_q16(uVar18,table_iq_positive_torque[uVar17],
                 table_iq_positive_torque[uVar8]);
  }
  DAT_03ff4fd4 = local_11c;
  DAT_03ff4fdc = local_120;
  DAT_03ff4fd0 = local_11c + DAT_03ff5014;
  DAT_03ff4fd8 = DAT_03ff5018 + local_120;
  iVar4 = DAT_03ff5160 + local_11c + DAT_03ff5014;
  iVar7 = local_120 + DAT_03ff5164 + DAT_03ff5018;
 }
 else {
  DAT_03ff4fd8 = 0;
  DAT_03ff4fd0 = 0;
  DAT_03ff4fdc = 0;
  DAT_03ff4fd4 = 0;
  if (control_method == 0x23) {
   iVar4 = DAT_03ff4eb0;
   iVar7 = DAT_03ff4eb4;
  }
  else if (control_method == 0x24) {
   iVar4 = DAT_03ff52f4;
   iVar7 = DAT_03ff52f8;
  }
  else {
   iVar4 = 0;
   iVar7 = 0;
  }
 }
 local_110 = iVar7;
 local_10c = iVar4;
 local_108 = atan2_angle_inf(iVar7,iVar4);
 sin_cos((int)local_108,&sStack_118,&sStack_116);
 iVar4 = mul_shift(iVar4,(int)sStack_116,0xd);
 iVar7 = mul_shift(iVar7,(int)sStack_118,0xd);
 local_114 = iVar4 / 2 + iVar7 / 2;
 critical_enter_inf(9);
 DAT_03ff5148 = local_10c;
 DAT_03ff514c = local_110;
 DAT_03ff5144 = local_114;
 DAT_03ff5142 = local_108;
 critical_exit_inf();
 iStack_90 = DAT_03ff501c;
 uStack_8c = DAT_03ff5020;
 local_98 = DAT_03ff4fd4;
 iStack_94 = DAT_03ff4fdc;
 uStack_a0 = DAT_03ff50b4;
 uStack_9c = DAT_03ff50b8;
 iStack_a4 = torque_actual_copy_q8;
 if (cal_1a075 == 1) {
  motor_speed_q8 = DAT_03ff52c4;
 }
 else if (cal_1a075 == 2) {
  motor_speed_q8 = DAT_03ff52c0;
 }
 else if (cal_1a075 == 3) {
  motor_speed_q8 = DAT_03ff52c8;
 }
 else {
  motor_speed_q8 = motor_speed_signed_q8_inf;
 }
 sStack_104 = 0;
 if (cal_1a074 == 1) {
  sStack_104 = (short)DAT_03ff4ebc;
  if (sStack_104 < 0x1001) {
   if (sStack_104 < -0x1000) {
    sStack_104 = -0x1000;
   }
  }
  else {
   sStack_104 = 0x1000;
  }
  local_102 = sStack_104 + 0x1000;
  local_106 = -0x1000 - sStack_104;
 }
 else {
  critical_enter_inf(8);
  local_102 = DAT_03ff4b78;
  local_106 = DAT_03ff4b7a;
  critical_exit_inf();
  if (cal_angle_clamp_max < local_102) {
   local_102 = cal_angle_clamp_max;
  }
  if (local_106 < cal_angle_clamp_min) {
   local_106 = cal_angle_clamp_min;
  }
 }
 uVar2 = uStack_8c;
 iVar4 = iStack_90;
 uVar10 = uStack_9c;
 iStack_d4 = iStack_a4;
 iStack_ec = 0;
 iStack_e8 = 0;
 local_dc = 0;
 local_d6 = 0;
 local_e4 = 0;
 local_e0 = 0;
 DAT_03ff5114 = local_102;
 DAT_03ff5116 = local_106;
 iVar9 = mul_shift_round(iStack_90,uStack_a0,8);
 iVar7 = mul_shift_round(uVar2,uVar10,8);
 iVar9 = iVar9 + iVar7;
 iStack_ec = hv_voltage_q8;
 iStack_e8 = hv_voltage_inverse;
 DAT_03ff5044 = iVar9;
 uVar10 = mul_shift_round(iVar9);
 DAT_03ff5040 = lowpass_step(uVar10,&DAT_03ff5054,cal_19638);
 piStack_fc = &local_dc;
 local_d6 = atan2_angle_inf(uVar2,iVar4);
 sin_cos((int)local_d6,&sStack_100,&sStack_fe);
 iVar4 = mul_shift(iVar4,(int)sStack_fe,0xd);
 iVar7 = mul_shift(uVar2,(int)sStack_100,0xd);
 *piStack_fc = iVar4 / 2 + iVar7 / 2;
 iVar7 = local_dc;
 iVar4 = motor_speed_q8;
 piStack_f4 = &local_e4;
 DAT_03ff503c = local_dc;
 iStack_f8 = iStack_d4;
 piStack_f0 = &local_e0;
 uVar10 = mul_shift_round(local_dc,local_dc,8);
 iVar11 = mul_shift_round(uVar10,cal_1a004);
 *piStack_f4 = iVar11;
 iVar7 = (int)(short)(iVar7 + ((uint)(iVar7 >> 0x1f) >> 0x1d) >> 3);
 iVar4 = (int)(short)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x18) >> 8);
 if (iStack_f8 < 0) {
  sVar13 = lookup_2d(&map2d_1a01c,iVar7,iVar4);
 }
 else {
  sVar13 = lookup_2d(&map2d_1a008,iVar7,iVar4);
 }
 *piStack_f0 = (int)sVar13 << 8;
 if (cal_19634 != 0) {
  local_e0 = mul_div_s32(DAT_03ff4eb8,0x100,1);
 }
 iVar7 = lowpass_step((iVar9 - local_e4) - local_e0,&DAT_03ff505c,cal_1963c);
 DAT_03ff504c = local_e0;
 DAT_03ff5050 = local_e4;
 DAT_03ff5048 = iVar7;
 uVar10 = mul_shift_round(iStack_a4,motor_speed_q8,8);
 DAT_03ff5068 = mul_shift_round(uVar10,cal_1a030,0x10);
 iVar4 = iStack_90;
 iVar9 = DAT_03ff5068 - iVar7;
 DAT_03ff5064 = iVar9;
 if (cal_1a1f4 == 2) {
  if (control_method == 0x21) {
   iStack_cc = DAT_03ff5368;
   sStack_c6 = DAT_03ff535c;
   iVar4 = mul_shift(iVar7,(int)DAT_03ff535c,0x18);
   uVar8 = FUN_00068498(torque_actual_copy_q8 + iVar4 * -6,cal_19044,&DAT_03ff4f50,
                &uStack_d0);
   if (iStack_cc < cal_19040) {
    uVar15 = 0;
   }
   else if (iStack_cc < cal_19040 + 0x10000) {
    uVar15 = mul_shift(cal_19048,iStack_cc - cal_19040,0x10);
   }
   else {
    uVar15 = cal_19048;
   }
   if ((int)uVar15 < (int)(torque_actual_copy_q8 + uVar8)) {
    uVar8 = uVar15 - torque_actual_copy_q8;
    uStack_d0 = 0;
    if ((int)uVar8 < 0) {
     uVar8 = 0;
    }
   }
   else if ((int)(torque_actual_copy_q8 + uVar8) < (int)(~uVar15 + 1)) {
    uVar8 = (~uVar15 + 1) - torque_actual_copy_q8;
    uStack_d0 = 0;
    if (0 < (int)uVar8) {
     uVar8 = 0;
    }
   }
   iVar4 = mul_shift(cal_1903c,(int)sStack_c6,0x18);
   uVar15 = iVar4 * 6;
   if ((int)uVar15 < (int)uVar8) {
    uStack_d0 = 0;
    DAT_03ff4f4c = uVar15;
   }
   else {
    DAT_03ff4f4c = uVar8;
    if ((int)uVar8 < (int)(~uVar15 + 1)) {
     uStack_d0 = 0;
     DAT_03ff4f4c = ~uVar15 + 1;
    }
   }
   DAT_03ff4f54 = uStack_d0;
   DAT_03ff4f50 = DAT_03ff4f4c;
  }
  else {
   DAT_03ff4f50 = 0;
   DAT_03ff4f54 = 0;
   DAT_03ff4f4c = 0;
  }
 }
 else if (control_method == 0x21) {
  if (cal_19034 < motor_speed_q8) {
   iVar7 = mul_shift_round(uStack_8c,uStack_8c,4);
   iVar4 = mul_shift_round(iVar4 - cal_1a054,iVar4 - cal_1a054,4);
   iVar11 = isqrt(iVar4 + iVar7);
   iVar11 = mul_shift_round(iVar11 << 2,cal_19054,0x18);
   iVar4 = mul_shift_round(iVar4 + iVar7,cal_19050,0x28);
   DAT_03ff4f58 = mul_shift_round(iVar11 + iVar4,motor_speed_q8,8);
   iVar4 = (int)(DAT_03ff4f58 + ((uint)(DAT_03ff4f58 >> 0x1f) >> 0x18)) >> 8;
   if (iVar4 == 0) {
    DAT_03ff4f5c = 0;
   }
   else {
    iVar4 = 0x1000000 / iVar4;
    if (DAT_03ff4f25 == '\0') {
     uVar10 = mul_shift_round(iVar4,cal_1905c,cal_1904c);
     DAT_03ff4f5c = mul_shift_round(uVar10,cal_19058,cal_1904d);
    }
    else {
     uVar10 = mul_shift_round(iVar4,cal_19060,cal_1904c);
     DAT_03ff4f5c = mul_shift_round(uVar10,cal_19058,cal_1904d);
    }
   }
  }
  else {
   DAT_03ff4f58 = 0;
   DAT_03ff4f5c = 0;
  }
  uVar10 = DAT_03ff4f5c;
  iStack_a8 = iStack_94;
  DAT_03ff4fc8 = local_98 - cal_1a054;
  DAT_03ff4fcc = iStack_94;
  local_ac = DAT_03ff4fc8;
  iVar4 = atan2_angle_inf(iStack_94);
  sVar13 = (short)iVar4;
  uStack_b8 = 0;
  sStack_b4 = 0;
  sStack_b2 = 0;
  DAT_03ff4fc4 = sVar13;
  piStack_b0 = &local_98;
  if (cal_19034 < motor_speed_q8) {
   iVar7 = FUN_00068498(iVar9,uVar10,&DAT_03ff4f44,&uStack_b8);
   DAT_03ff4f40 = iVar7;
   if (motor_speed_q8 - cal_19034 < 0x10001) {
    iVar9 = mul_shift(motor_speed_q8 - cal_19034,cal_19030,0x10);
    if (iVar4 < 0x2000) {
     sVar3 = atan2_angle_inf(iVar9 + iStack_a8,local_ac);
     uVar8 = (uint)(short)(sVar3 - sVar13);
    }
    else {
     sVar3 = atan2_angle_inf(iStack_a8 - iVar9,local_ac);
     uVar8 = (uint)(short)(sVar13 - sVar3);
    }
   }
   else {
    uVar8 = (uint)cal_1902e;
   }
   if ((int)uVar8 < iVar7) {
    uStack_b8 = 0;
   }
   else if (iVar7 < (int)(~uVar8 + 1)) {
    uVar8 = (uint)(short)(~uVar8 + 1);
    uStack_b8 = 0;
   }
   else {
    uVar8 = (uint)(short)iVar7;
   }
   DAT_03ff4f26 = (short)uVar8;
   sVar13 = sVar13 + DAT_03ff4f26;
   uVar15 = (uint)sVar13;
   if (cal_1a1f4 == 1) {
    uVar17 = uVar15;
    if (iVar4 < 0x2001) {
     if ((int)uVar15 < 0x1001) {
      if ((int)uVar15 < -0x1000) {
       uVar17 = 0x3000;
      }
     }
     else {
      uVar17 = 0x1000;
     }
    }
    else if ((int)uVar15 < 0x3000) {
     uVar17 = 0x3000;
    }
    else if (0x5000 < (int)uVar15) {
     uVar17 = 0x1000;
    }
    DAT_03ff4f2c = (undefined2)uVar17;
    sin_cos(uVar17,&sStack_b4,&sStack_b2);
    if ((int)sStack_b2 == 0) {
     if (sStack_b4 < 1) {
      uVar17 = 0xf0000000;
     }
     else {
      uVar17 = 0x10000000;
     }
    }
    else {
     uVar17 = (uint)((int)sStack_b4 << 0xe) / (uint)(int)sStack_b2;
    }
    iVar7 = mul_shift(uVar17,local_ac,0xe);
    uVar17 = iVar7 - iStack_a8;
    DAT_03ff4f34 = uVar17;
    if (motor_speed_q8 < cal_19038) {
     if (cal_19030 < (int)uVar17) {
      iVar7 = iStack_a8 + cal_19030;
      DAT_03ff4f25 = '\x01';
      DAT_03ff4f38 = cal_19030;
     }
     else if ((int)uVar17 < (int)(~cal_19030 + 1U)) {
      iVar7 = iStack_a8 + ~cal_19030 + 1U;
      DAT_03ff4f25 = '\x01';
      DAT_03ff4f38 = ~cal_19030 + 1U;
     }
     else {
      DAT_03ff4f25 = '\0';
      DAT_03ff4f38 = uVar17;
     }
    }
    else {
     if (motor_speed_q8 - cal_19038 < 0x10001) {
      iVar9 = mul_shift(motor_speed_q8 - cal_19038,cal_19030,0x10);
      DAT_03ff4f3c = cal_19030 - iVar9;
     }
     else {
      DAT_03ff4f3c = 0;
     }
     if ((int)DAT_03ff4f3c < (int)uVar17) {
      iVar7 = iStack_a8 + DAT_03ff4f3c;
      DAT_03ff4f25 = '\x01';
      DAT_03ff4f38 = DAT_03ff4f3c;
     }
     else if ((int)uVar17 < (int)(~DAT_03ff4f3c + 1)) {
      iVar7 = iStack_a8 - DAT_03ff4f3c;
      DAT_03ff4f25 = '\x01';
      DAT_03ff4f38 = ~DAT_03ff4f3c + 1;
     }
     else {
      DAT_03ff4f25 = '\0';
      DAT_03ff4f38 = uVar17;
     }
    }
   }
   else {
    iVar7 = iStack_a8;
    DAT_03ff4f38 = 0;
   }
   if (iVar4 < 0x2000) {
    uVar17 = (uint)DAT_03ff5114;
    if ((int)uVar15 < (int)uVar17) {
     uVar17 = (uint)DAT_03ff5116;
     if ((int)uVar17 < (int)uVar15) {
      DAT_03ff4f24 = '\0';
     }
     else {
      uVar8 = uVar17 - iVar4;
      uStack_b8 = 0;
      DAT_03ff4f24 = '\x01';
      uVar15 = uVar17;
     }
    }
    else {
     uVar8 = uVar17 - iVar4;
     uStack_b8 = 0;
     DAT_03ff4f24 = '\x01';
     uVar15 = uVar17;
    }
   }
   else {
    uVar17 = (uint)DAT_03ff5116;
    if ((int)(uVar17 + 0x4000) < (int)uVar15) {
     uVar17 = (uint)DAT_03ff5114;
     if ((int)uVar15 < (int)(uVar17 + 0x4000)) {
      DAT_03ff4f24 = '\0';
     }
     else {
      uVar8 = (uVar17 - iVar4) + 0x4000;
      uStack_b8 = 0;
      DAT_03ff4f24 = '\x01';
      uVar15 = uVar17;
     }
    }
    else {
     uVar8 = (uVar17 - iVar4) + 0x4000;
     uStack_b8 = 0;
     DAT_03ff4f24 = '\x01';
     uVar15 = uVar17;
    }
   }
   DAT_03ff4f28 = sVar13;
   iVar4 = mul_shift(iVar7,iVar7,4);
   iVar7 = mul_shift(local_ac,local_ac,4);
   iVar4 = isqrt(iVar4 + iVar7);
   DAT_03ff4f30 = iVar4 << 2;
   uVar15 = uVar15 & 0x3fff;
   if (0x7fff < uVar15) {
    uVar15 = (uint)(short)uVar15;
   }
   DAT_03ff4f2a = (short)uVar15;
   DAT_03ff4f44 = uVar8;
  }
  else {
   DAT_03ff4f2a = 0;
   DAT_03ff4f30 = 0;
   DAT_03ff4f44 = 0;
   uVar15 = 0;
  }
  piVar1 = piStack_b0;
  iVar4 = DAT_03ff4f30;
  local_bc = 0;
  local_c0 = 0;
  DAT_03ff4f48 = uStack_b8;
  if (cal_19034 < motor_speed_q8) {
   sin_cos(uVar15,&sStack_c4,&sStack_c2);
   local_bc = mul_shift_round(iVar4,(int)sStack_c2,0xe);
   iVar4 = mul_shift_round(iVar4,(int)sStack_c4,0xe);
   DAT_03ff5014 = (cal_1a054 + local_bc) - *piVar1;
   DAT_03ff5018 = iVar4 - piVar1[1];
   local_c0 = DAT_03ff5018;
   local_bc = DAT_03ff5014;
  }
  else {
   DAT_03ff5014 = 0;
   DAT_03ff5018 = 0;
  }
 }
 else {
  DAT_03ff4f2a = 0;
  DAT_03ff4f44 = 0;
  DAT_03ff4f48 = 0;
  DAT_03ff5014 = 0;
  DAT_03ff5018 = 0;
 }
 if ((control_method == 0x21) || (control_method == 0x24)) {
  if (cal_1a1f5 == 0) {
   FUN_00051e80();
   iVar4 = DAT_03ff50dc;
   DAT_03ff5168 = FUN_00068498(DAT_03ff50d0,cal_1a1f8,&DAT_03ff5168,&uStack_74);
   if (DAT_03ff5168 < iVar4) {
    DAT_03ff5168 = iVar4;
    DAT_03ff516c = 0;
   }
   else if (DAT_03ff5168 < 1) {
    DAT_03ff516c = uStack_74;
   }
   else {
    DAT_03ff5168 = 0;
    DAT_03ff516c = 0;
   }
   FUN_00051de8(DAT_03ff5168,&uStack_38,&uStack_3c);
  }
  else if (cal_1a1f5 == 1) {
   local_68 = 0;
   local_5e = 0;
   iStack_6c = 0;
   iStack_70 = 0;
   if (control_method == 0x21) {
    critical_enter_inf(9);
    local_68 = DAT_03ff5154;
    local_5e = DAT_03ff5152;
    critical_exit_inf();
    iStack_70 = hv_voltage_inverse;
    iStack_6c = hv_voltage_q8;
    DAT_03ff50e0 = mul_shift_round(hv_voltage_q8,cal_1a058,0x18);
    DAT_03ff50f0 = DAT_03ff50e0 - local_68;
    DAT_03ff5100 = local_68;
    if (DAT_03ff50ec == '\0') {
     sin_cos((int)local_5e,&sStack_60,&sStack_62);
     DAT_03ff510c = (int)sStack_60;
     DAT_03ff5110 = 0;
     DAT_03ff5104 = (int)sStack_62;
     DAT_03ff5108 = 0;
     DAT_03ff50ee = local_5e;
     DAT_03ff50ec = '\x01';
    }
    else {
     sin_cos((int)local_5e,&sStack_60,&sStack_62);
     sStack_60 = lowpass_step((int)sStack_60,&DAT_03ff510c,cal_1a06c);
     sStack_62 = lowpass_step((int)sStack_62,&DAT_03ff5104,cal_1a06c);
     DAT_03ff50ee = atan2_angle_inf((int)sStack_60,(int)sStack_62);
    }
   }
   else {
    DAT_03ff50ec = '\0';
   }
   iVar4 = DAT_03ff50fc;
   DAT_03ff5168 = FUN_00068498(DAT_03ff50f0,cal_1a1fc,&DAT_03ff5168,&uStack_5c);
   if (DAT_03ff5168 < iVar4) {
    DAT_03ff5168 = iVar4;
    DAT_03ff516c = 0;
   }
   else if (DAT_03ff5168 < 1) {
    DAT_03ff516c = uStack_5c;
   }
   else {
    DAT_03ff5168 = 0;
    DAT_03ff516c = 0;
   }
   FUN_00051c30(DAT_03ff5168,&uStack_38,&uStack_3c);
  }
  else {
   uStack_33 = DAT_03ff4cb1;
   bStack_34 = DAT_03ff4cc0;
   if ((DAT_03ff4cc0 & 1) == 1) {
    FUN_00051e80();
    iVar4 = DAT_03ff50dc;
    DAT_03ff5168 = FUN_00068498(DAT_03ff50d0,cal_1a1f8,&DAT_03ff5168,&uStack_58)
    ;
    if (DAT_03ff5168 < iVar4) {
     DAT_03ff5168 = iVar4;
     DAT_03ff516c = 0;
    }
    else if (DAT_03ff5168 < 1) {
     DAT_03ff516c = uStack_58;
    }
    else {
     DAT_03ff5168 = 0;
     DAT_03ff516c = 0;
    }
    FUN_00051de8(DAT_03ff5168,&uStack_38,&uStack_3c);
   }
   else {
    local_4c = 0;
    local_42 = 0;
    iStack_50 = 0;
    iStack_54 = 0;
    if (control_method == 0x21) {
     critical_enter_inf(9);
     local_4c = DAT_03ff5154;
     local_42 = DAT_03ff5152;
     critical_exit_inf();
     iStack_54 = hv_voltage_inverse;
     iStack_50 = hv_voltage_q8;
     DAT_03ff50e0 = mul_shift_round(hv_voltage_q8,cal_1a058,0x18);
     DAT_03ff50f0 = DAT_03ff50e0 - local_4c;
     DAT_03ff5100 = local_4c;
     if (DAT_03ff50ec == '\0') {
      sin_cos((int)local_42,&sStack_44,&sStack_46);
      DAT_03ff510c = (int)sStack_44;
      DAT_03ff5110 = 0;
      DAT_03ff5104 = (int)sStack_46;
      DAT_03ff5108 = 0;
      DAT_03ff50ee = local_42;
      DAT_03ff50ec = '\x01';
     }
     else {
      sin_cos((int)local_42,&sStack_44,&sStack_46);
      sStack_44 = lowpass_step((int)sStack_44,&DAT_03ff510c,cal_1a06c);
      sStack_46 = lowpass_step((int)sStack_46,&DAT_03ff5104,cal_1a06c);
      DAT_03ff50ee = atan2_angle_inf((int)sStack_44,(int)sStack_46);
     }
    }
    else {
     DAT_03ff50ec = '\0';
    }
    iVar4 = DAT_03ff50fc;
    DAT_03ff5168 = FUN_00068498(DAT_03ff50f0,cal_1a1fc,&DAT_03ff5168,&uStack_40)
    ;
    if (DAT_03ff5168 < iVar4) {
     DAT_03ff5168 = iVar4;
     DAT_03ff516c = 0;
    }
    else if (DAT_03ff5168 < 1) {
     DAT_03ff516c = uStack_40;
    }
    else {
     DAT_03ff5168 = 0;
     DAT_03ff516c = 0;
    }
    FUN_00051c30(DAT_03ff5168,&uStack_38,&uStack_3c);
   }
  }
 }
 else {
  local_80 = 0;
  local_76 = 0;
  iStack_84 = 0;
  iStack_88 = 0;
  if (control_method == 0x21) {
   critical_enter_inf(9);
   local_80 = DAT_03ff5154;
   local_76 = DAT_03ff5152;
   critical_exit_inf();
   iStack_88 = hv_voltage_inverse;
   iStack_84 = hv_voltage_q8;
   DAT_03ff50e0 = mul_shift_round(hv_voltage_q8,cal_1a058,0x18);
   DAT_03ff50f0 = DAT_03ff50e0 - local_80;
   DAT_03ff5100 = local_80;
   if (DAT_03ff50ec == '\0') {
    sin_cos((int)local_76,&sStack_78,&sStack_7a);
    DAT_03ff510c = (int)sStack_78;
    DAT_03ff5110 = 0;
    DAT_03ff5104 = (int)sStack_7a;
    DAT_03ff5108 = 0;
    DAT_03ff50ee = local_76;
    DAT_03ff50ec = '\x01';
   }
   else {
    sin_cos((int)local_76,&sStack_78,&sStack_7a);
    sStack_78 = lowpass_step((int)sStack_78,&DAT_03ff510c,cal_1a06c);
    sStack_7a = lowpass_step((int)sStack_7a,&DAT_03ff5104,cal_1a06c);
    DAT_03ff50ee = atan2_angle_inf((int)sStack_78,(int)sStack_7a);
   }
  }
  else {
   DAT_03ff50ec = '\0';
  }
  DAT_03ff5168 = 0;
  DAT_03ff516c = 0;
  uStack_38 = 0;
  uStack_3c = 0;
 }
 critical_enter_inf(8);
 DAT_03ff5160 = uStack_38;
 DAT_03ff5164 = uStack_3c;
 critical_exit_inf();
 FUN_0004a300(&uStack_2e,&uStack_30,&uStack_32);
 if (DAT_03ff4c3a == '\x10') {
  DAT_03ff4c44 = uStack_2e;
  DAT_03ff4c4a = uStack_2e;
 }
 else if (DAT_03ff4c3a == ' ') {
  if (DAT_03ff4c44 < uStack_2e) {
   DAT_03ff4c44 = uStack_2e;
  }
  else if (uStack_2e < DAT_03ff4c4a) {
   DAT_03ff4c4a = uStack_2e;
  }
 }
 if (DAT_03ff4c3b == '\x10') {
  DAT_03ff4c46 = uStack_30;
  DAT_03ff4c4c = uStack_30;
 }
 else if (DAT_03ff4c3b == ' ') {
  if (DAT_03ff4c46 < uStack_30) {
   DAT_03ff4c46 = uStack_30;
  }
  else if (uStack_30 < DAT_03ff4c4c) {
   DAT_03ff4c4c = uStack_30;
  }
 }
 if (DAT_03ff4c3c == '\x10') {
  DAT_03ff4c48 = uStack_32;
  DAT_03ff4c4e = uStack_32;
 }
 else if (DAT_03ff4c3c == ' ') {
  if (DAT_03ff4c48 < uStack_32) {
   DAT_03ff4c48 = uStack_32;
  }
  else if (uStack_32 < DAT_03ff4c4e) {
   DAT_03ff4c4e = uStack_32;
  }
 }
 DAT_03ff5404 = DAT_03ff5404 + 1;
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map2d_1a008 at 0x1a008 */
const int16_t map2d_1a008_x[30] = { 0, 691, 1216, 1760, 2336, 2880, 3424, 4000, 4576, 5120, 5696, 6208, 6752, 7328, 7840, 8416, 8832, 9600, 10368, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136 }; /* 0x19640 */
const int16_t map2d_1a008_y[20] = { 1000, 1500, 1750, 2000, 3000, 4000, 5000, 6000, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300 }; /* 0x1967c */
const int16_t map2d_1a008_z[20][30] = {
    { 90, 175, 254, 353, 475, 607, 754, 928, 1119, 1317, 1543, 1759, 2004, 2281, 2542, 2853, 3088, 3547, 4038, 4561, 4561, 4561, 4561, 4561, 4561, 4561, 4561, 4561, 4561, 4561 }, /* y = 1000 */
    { 121, 198, 269, 358, 469, 588, 722, 880, 1054, 1233, 1439, 1635, 1858, 2110, 2347, 2629, 2843, 3261, 3707, 4183, 4183, 4183, 4183, 4183, 4183, 4183, 4183, 4183, 4183, 4183 }, /* y = 1500 */
    { 118, 193, 261, 346, 452, 565, 692, 841, 1005, 1175, 1368, 1553, 1763, 1999, 2222, 2488, 2689, 3080, 3499, 3945, 3945, 3945, 3945, 3945, 3945, 3945, 3945, 3945, 3945, 3945 }, /* y = 1750 */
    { 137, 213, 281, 366, 470, 581, 704, 848, 1007, 1169, 1355, 1532, 1732, 1958, 2170, 2422, 2613, 2985, 3382, 3804, 3804, 3804, 3804, 3804, 3804, 3804, 3804, 3804, 3804, 3804 }, /* y = 2000 */
    { 193, 287, 369, 470, 593, 722, 866, 1033, 1215, 1402, 1614, 1816, 2044, 2300, 2541, 2827, 3043, 3463, 3910, 4385, 4385, 4385, 4385, 4385, 4385, 4385, 4385, 4385, 4385, 4385 }, /* y = 3000 */
    { 411, 511, 594, 692, 807, 928, 1060, 1214, 1382, 1556, 1755, 1948, 2170, 2425, 2671, 2971, 3204, 3674, 4203, 4799, 4799, 4799, 4799, 4799, 4799, 4799, 4799, 4799, 4799, 4799 }, /* y = 4000 */
    { 688, 785, 865, 958, 1068, 1184, 1312, 1463, 1632, 1810, 2020, 2227, 2470, 2757, 3040, 3395, 3676, 4259, 4936, 5722, 5722, 5722, 5722, 5722, 5722, 5722, 5722, 5722, 5722, 5722 }, /* y = 5000 */
    { 846, 962, 1056, 1167, 1296, 1431, 1581, 1756, 1951, 2155, 2395, 2630, 2905, 3228, 3545, 3939, 4251, 4892, 5631, 6482, 6482, 6482, 6482, 6482, 6482, 6482, 6482, 6482, 6482, 6482 }, /* y = 6000 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
    { 977, 1084, 1170, 1269, 1383, 1501, 1629, 1778, 1941, 2110, 2305, 2494, 2714, 2968, 3215, 3519, 3757, 4242, 4792, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417, 5417 }, /* y = 6300 */
}; /* 0x196a4 */
/* map2d_1a01c at 0x1a01c */
const int16_t map2d_1a01c_x[30] = { 0, 691, 1216, 1760, 2336, 2880, 3424, 4000, 4576, 5120, 5696, 6208, 6752, 7328, 7840, 8416, 8832, 9600, 10368, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136, 11136 }; /* 0x19640 */
const int16_t map2d_1a01c_y[20] = { 1000, 1500, 1750, 2000, 3000, 4000, 5000, 6000, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300, 6300 }; /* 0x1967c */
const int16_t map2d_1a01c_z[20][30] = {
    { 93, 168, 240, 333, 449, 575, 718, 887, 1074, 1267, 1490, 1704, 1946, 2221, 2481, 2790, 4621, 8001, 11382, 14762, 14762, 14762, 14762, 14762, 14762, 14762, 14762, 14762, 14762, 14762 }, /* y = 1000 */
    { 124, 202, 273, 363, 473, 591, 724, 879, 1051, 1227, 1429, 1622, 1840, 2087, 2319, 2595, 4621, 8361, 12102, 15842, 15842, 15842, 15842, 15842, 15842, 15842, 15842, 15842, 15842, 15842 }, /* y = 1500 */
    { 137, 198, 259, 339, 441, 554, 682, 835, 1006, 1183, 1388, 1585, 1809, 2064, 2305, 2593, 4621, 8365, 12109, 15853, 15853, 15853, 15853, 15853, 15853, 15853, 15853, 15853, 15853, 15853 }, /* y = 1750 */
    { 152, 204, 258, 330, 424, 528, 648, 792, 953, 1121, 1316, 1504, 1719, 1964, 2196, 2473, 2684, 3098, 3542, 4018, 4018, 4018, 4018, 4018, 4018, 4018, 4018, 4018, 4018, 4018 }, /* y = 2000 */
    { 301, 309, 335, 380, 448, 531, 632, 760, 909, 1068, 1257, 1442, 1657, 1904, 2142, 2428, 2648, 3083, 3554, 4063, 4063, 4063, 4063, 4063, 4063, 4063, 4063, 4063, 4063, 4063 }, /* y = 3000 */
    { 538, 554, 581, 624, 685, 757, 845, 954, 1081, 1216, 1376, 1533, 1716, 1927, 2130, 2376, 2566, 2944, 3357, 3808, 3808, 3808, 3808, 3808, 3808, 3808, 3808, 3808, 3808, 3808 }, /* y = 4000 */
    { 733, 799, 850, 908, 974, 1041, 1113, 1194, 1282, 1370, 1471, 1567, 1675, 1799, 1917, 2058, 2167, 2384, 2623, 2887, 2887, 2887, 2887, 2887, 2887, 2887, 2887, 2887, 2887, 2887 }, /* y = 5000 */
    { 996, 1066, 1120, 1182, 1250, 1319, 1393, 1475, 1563, 1651, 1750, 1844, 1949, 2068, 2180, 2314, 2416, 2618, 2837, 3077, 3077, 3077, 3077, 3077, 3077, 3077, 3077, 3077, 3077, 3077 }, /* y = 6000 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
    { 977, 1060, 1125, 1198, 1281, 1365, 1455, 1556, 1665, 1775, 1899, 2018, 2151, 2303, 2447, 2620, 2753, 3016, 3305, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622, 3622 }, /* y = 6300 */
}; /* 0x19b54 */


/* Single values and plain arrays the code reads directly. */
const int8_t cal_18708 = 0; /* 0x18708 */
const uint8_t cal_18e26 = 1; /* 0x18e26 */
const uint8_t cal_18e27 = 0; /* 0x18e27 */
const int16_t cal_1902e = 4551; /* 0x1902e */
const int32_t cal_19030 = 10240; /* 0x19030 */
const int32_t cal_19034 = 240640; /* 0x19034 */
const int32_t cal_19038 = 588800; /* 0x19038 */
const int32_t cal_1903c = 40960000; /* 0x1903c */
const int32_t cal_19040 = 160850; /* 0x19040 */
const int32_t cal_19044 = 167772; /* 0x19044 */
const int32_t cal_19048 = 25600; /* 0x19048 */
const uint8_t cal_1904c = 10; /* 0x1904c */
const uint8_t cal_1904d = 30; /* 0x1904d */
const int32_t cal_19050 = -5980978; /* 0x19050 */
const int32_t cal_19054 = 686321; /* 0x19054 */
const int32_t cal_19058 = 667544; /* 0x19058 */
const int32_t cal_1905c = 33554; /* 0x1905c */
const int32_t cal_19060 = 167772; /* 0x19060 */
const uint8_t cal_19064 = 2; /* 0x19064 */
const int32_t cal_19068 = 0; /* 0x19068 */
const int32_t cal_1906c = 0; /* 0x1906c */
const int32_t cal_195b0 = 1; /* 0x195b0 */
const int32_t cal_195b4 = 2; /* 0x195b4 */
const int32_t cal_195b8 = 3; /* 0x195b8 */
const int32_t cal_195bc = 4; /* 0x195bc */
const int32_t cal_195c0 = 5; /* 0x195c0 */
const int32_t cal_195c4 = 6; /* 0x195c4 */
const int32_t cal_195c8 = 7; /* 0x195c8 */
const int32_t cal_195cc = 0; /* 0x195cc */
const int32_t cal_195d0 = 0; /* 0x195d0 */
const int32_t cal_195d4 = 0; /* 0x195d4 */
const int8_t cal_19628 = 1; /* 0x19628 */
const int16_t cal_1962a = 501; /* 0x1962a */
const int16_t cal_1962c = 774; /* 0x1962c */
const int32_t cal_19630 = 240640; /* 0x19630 */
const int8_t cal_19634 = 0; /* 0x19634 */
const int32_t cal_19638 = 83886; /* 0x19638 */
const int32_t cal_1963c = 1118481; /* 0x1963c */
const uint16_t cal_1a004 = 0; /* 0x1a004 */
const uint16_t cal_1a030 = 6863; /* 0x1a030 */
const int16_t cal_gain_ramp_down = 16; /* 0x1a032 [verified] of 16384 per tick, while the voltage angle is at its limit */
const int16_t cal_gain_ramp_up = 16; /* 0x1a034 [verified] of 16384 per tick */
const int32_t cal_overspeed_start = 1638400; /* 0x1a038 [verified] rpm * 256 = 6400 rpm: torque falls to 0 over the next 256 rpm */
const int32_t cal_undervoltage_start = 18893; /* 0x1a03c [verified] V * 256 = 73.8 V: full torque above */
const int32_t cal_undervoltage_end = 12800; /* 0x1a040 [verified] V * 256 = 50 V: no torque below */
const int32_t cal_undervoltage_slope = 44057; /* 0x1a044 [verified] 1 / (73.8 - 50) V scaled */
const int32_t cal_actual_torque_lag = 1677722; /* 0x1a048 [verified] 0.1 per tick */
const int32_t cal_1a054 = -35909; /* 0x1a054 */
const int32_t cal_1a058 = 12753033; /* 0x1a058 */
const int32_t cal_1a06c = 1118481; /* 0x1a06c */
const int8_t cal_1a074 = 0; /* 0x1a074 */
const uint8_t cal_1a075 = 0; /* 0x1a075 */
const int16_t cal_angle_clamp_max = 4779; /* 0x1a076 [verified] */
const int16_t cal_angle_clamp_min = -4551; /* 0x1a078 [verified] */
const int32_t table_id_positive_torque[21] = {
    0, -1498, -3955, -6502, -9280, -12442, -16141, -20506, -25715, -31885, -39181, -39181, -39181, -39181, -39181, -39181,
    -39181, -39181, -39181, -39181, -39181,
}; /* 0x1a088 [verified] Id reference per 10 Nm, 0 to 200 Nm, flat from 100 Nm; probably A * 256 */
const int32_t table_id_negative_torque[21] = {
    0, -704, -2163, -4032, -6374, -9203, -12570, -16486, -21005, -26150, -31949, -31949, -31949, -31949, -31949, -31949,
    -31949, -31949, -31949, -31949, -31949,
}; /* 0x1a0dc [verified] Id reference per -10 Nm, flat from -100 Nm; probably A * 256 */
const int32_t table_iq_positive_torque[21] = {
    0, 7757, 14886, 21594, 28058, 34406, 40781, 47347, 54221, 61568, 69530, 69530, 69530, 69530, 69530, 69530,
    69530, 69530, 69530, 69530, 69530,
}; /* 0x1a130 [verified] Iq reference per 10 Nm, flat from 100 Nm; probably A * 256 */
const int32_t table_iq_negative_torque[21] = {
    0, -6963, -14234, -21043, -27597, -34061, -40627, -47475, -54797, -62758, -71565, -71565, -71565, -71565, -71565, -71565,
    -71565, -71565, -71565, -71565, -71565,
}; /* 0x1a184 [verified] Iq reference per -10 Nm, flat from -100 Nm; probably A * 256 */
const int8_t cal_1a1f4 = 1; /* 0x1a1f4 */
const uint8_t cal_1a1f5 = 2; /* 0x1a1f5 */
const int32_t cal_1a1f8 = 1118481; /* 0x1a1f8 */
const int32_t cal_1a1fc = 1118481; /* 0x1a1fc */
const int16_t cal_1a28a = 50; /* 0x1a28a */
const int16_t cal_1a28c = 50; /* 0x1a28c */
const int16_t cal_1a28e = 300; /* 0x1a28e */
const int16_t cal_1a290 = 3; /* 0x1a290 */
const int16_t cal_1a292 = 9; /* 0x1a292 */
const int16_t cal_1a294 = 5; /* 0x1a294 */
const int32_t cal_1a298 = 76800; /* 0x1a298 */
const uint8_t cal_1a29c = 8; /* 0x1a29c */
const int32_t cal_1a2a8 = 427228297; /* 0x1a2a8 */

/* ===== GLOBALS USED ===== */
extern int torque_limit_max_q8; /* 0x3ff4b7c [verified] Nm * 256, before derating */
extern int torque_limit_min_q8; /* 0x3ff4b80 [verified] Nm * 256, before derating */
extern byte gain_ramp_state; /* 0x3ff5034 [verified] 2 = falling, 3 = rising */
extern int torque_max_final_q8; /* 0x3ff506c [verified] Nm * 256, sent as 0x141 bytes 0-1 */
extern int torque_min_final_q8; /* 0x3ff5070 [verified] Nm * 256, sent as 0x141 bytes 2-3 */
extern short derating_gain; /* 0x3ff5074 [verified] ramp * overspeed * undervoltage, 0x4000 = 1.0 */
extern short gain_ramp; /* 0x3ff5076 [verified] 0x4000 = 1.0 */
extern int undervoltage_factor; /* 0x3ff5078 [verified] */
extern int overspeed_factor; /* 0x3ff507c [verified] 0x10000 = 1.0 */
extern byte drive_mode_request_inf; /* 0x3ff5080 [inferred] 0 or 0x12 forces torque to 0 */
extern int torque_request_q8; /* 0x3ff5088 [verified] Nm * 256 */
extern int torque_actual_q8; /* 0x3ff5098 [verified] Nm * 256: filtered request, sent as 0x141 bytes 4-5. This is a model value, not a measurement */
extern int torque_actual_copy_q8; /* 0x3ff509c [verified] Nm * 256 */
extern int torque_actual_filter_state[2]; /* 0x3ff50a0 [verified] */
extern int motor_speed_q8; /* 0x3ff5118 [verified] rpm * 256 */
extern byte control_method; /* 0x3ff5140 [verified] 0x21 = Id/Iq tables; 0x23 and 0x24 = other current control */
extern byte hv_sense_frame[5]; /* 0x3ff5298 [verified] type byte, voltage, status, data */
extern int motor_speed_signed_q8_inf; /* 0x3ff52cc [inferred] rpm * 256 */
extern int hv_voltage_inverse; /* 0x3ff53f0 [verified] 0x40000000 / (hv_voltage_q8 / 4) */
extern int hv_voltage_q8; /* 0x3ff53f4 [verified] V * 256 */

/* ===== OTHER FUNCTIONS CALLED ===== */
void critical_exit_inf(void);
void critical_enter_inf(undefined1 param_1);
void FUN_00049284(void);
void get_supply_voltages_inf(undefined2 *param_1,undefined2 *param_2);
uint atan2_angle_inf(uint param_1,uint param_2);
char FUN_0004a0a0(undefined2 *param_1);
void FUN_0004a300(undefined2 *param_1,undefined2 *param_2,undefined2 *param_3);
undefined4 hv_sense_frame_get(byte *param_1);
int lookup_2d(char *param_1,int param_2,int param_3);
int clamp(int param_1,int param_2,int param_3);
undefined4 hv_sense_frame_decode(void);
void FUN_00051c30(int param_1,undefined4 *param_2,undefined4 *param_3);
void FUN_00051de8(int param_1,int *param_2,int *param_3);
void FUN_00051e80(void);
void motor_control_task(void);
uint mul_div_s32(uint param_1,uint param_2,uint param_3);
undefined4 FUN_00068498(int param_1,int param_2,int *param_3,int *param_4);
int interpolate_q16(int param_1,int param_2,int param_3);
uint isqrt(uint param_1);
undefined8 lowpass_step(int param_1,int *param_2,int param_3);
undefined4 mul_shift_round(int param_1,int param_2,uint param_3);
int mul_shift(int param_1,int param_2,uint param_3);
void sin_cos(uint param_1,short *param_2,short *param_3);
