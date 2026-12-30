/* PCM_3_soc_and_battery_power. From 37805-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: soc_band_classifier, battery_power_limits, cruise_charge_target_inf, charge_torque_inf */

/* ===== FUNCTIONS ===== */
/* ---- soc_band_classifier at 0x831e0, called by: battery_power_limits */
/* [verified] SOC bands with hysteresis from cal 0x18286 */

void soc_band_classifier(void)

{
 short sVar1;
 
 if (DAT_ffff7806 == '\0') {
  soc_band = 0;
  goto LAB_00083262;
 }
 if (DAT_ffff782b == '\0') {
  if (cal_soc_bands[0] <= soc) {
   DAT_ffff782b = '\x01';
LAB_0008325c:
   soc_band = 8;
   goto LAB_00083262;
  }
 }
 else {
  if (cal_soc_bands[1] <= soc) goto LAB_0008325c;
  DAT_ffff782b = '\0';
 }
 if (DAT_ffff782d == '\0') {
  if (cal_soc_bands[4] <= soc) {
   DAT_ffff782d = '\x01';
   soc_band = 4;
   goto LAB_00083262;
  }
 }
 else {
  if (cal_soc_bands[5] <= soc) {
   soc_band = 4;
   goto LAB_00083262;
  }
  DAT_ffff782d = '\0';
 }
 if (DAT_ffff782c == '\0') {
  soc_band = 1;
  if (cal_soc_bands[2] <= soc) {
   DAT_ffff782c = '\x01';
   soc_band = 2;
  }
 }
 else {
  soc_band = 2;
  if (soc < cal_soc_bands[3]) {
   DAT_ffff782c = '\0';
   soc_band = 1;
  }
 }
LAB_00083262:
 if (soc_band != 4) {
  DAT_ffff7831 = 0;
  return;
 }
 if (DAT_ffff782f == '\0') {
  if (cal_soc_bands[6] <= soc) {
   DAT_ffff782f = 1;
   DAT_ffff7831 = 4;
   return;
  }
 }
 else {
  if (cal_soc_bands[7] <= soc) {
   DAT_ffff7831 = 4;
   return;
  }
  DAT_ffff782f = '\0';
 }
 sVar1 = cal_soc_bands[9];
 if (DAT_ffff7830 == '\0') {
  sVar1 = cal_soc_bands[8];
 }
 if (soc < sVar1) {
  DAT_ffff7830 = 0;
  DAT_ffff7831 = 1;
  return;
 }
 DAT_ffff7830 = 1;
 DAT_ffff7831 = 2;
 return;
}

/* ---- battery_power_limits at 0x83696, called by: ima_manager */
/* [verified] assist 5792 and regen 5796 battery power caps */

void battery_power_limits(void)

{
 bool bVar1;
 int iVar2;
 int iVar3;
 uint uVar4;
 ushort uVar6;
 uint uVar5;
 short sVar7;
 
 soc_band_classifier();
 FUN_000832d4();
 FUN_000833a0();
 FUN_000834d2();
 FUN_00083452();
 if ((DAT_ffff7939 == '\0' && DAT_ffff7948 == 0) && ((cal_1831e != 1 || (force_charge_inf == 0))))
 {
  iVar2 = lookup_1d(&map_assist_soc_factor_fast,(int)soc);
  iVar3 = lookup_1d(&map_assist_soc_factor_slow,(int)soc);
  uVar4 = interpolate((int)cal_18322,iVar3,(int)cal_18320,iVar2,(int)vehicle_speed);
  DAT_ffff5794 = (undefined2)uVar4;
  uVar4 = (int)cal_assist_battery_power_cap * (uVar4 & 0xffff);
  if ((int)uVar4 < 0) {
   uVar4 = uVar4 + 0x7fff;
  }
  iVar2 = sat_s16((uint)((uVar4 & 0x80000000) != 0) * -0x10000 | (uVar4 & 0x7fffffff) >> 0xf);
  sVar7 = (short)iVar2;
 }
 else {
  sVar7 = 0;
 }
 if (sVar7 < battery_power_cap_assist) {
  uVar6 = cal_1834e;
 }
 else {
  uVar6 = cal_18350;
 }
 iVar3 = lowpass_s16(battery_power_cap_assist,(uint *)&DAT_ffff43c8,sVar7,uVar6);
 iVar2 = (int)battery_discharge_limit_179;
 if (cal_assist_battery_power_cap <= iVar2) {
  iVar2 = (int)cal_assist_battery_power_cap;
 }
 if (battery_discharge_limit_169 < iVar2) {
  iVar2 = (int)battery_discharge_limit_169;
 }
 iVar2 = min_s((int)(short)iVar3,iVar2);
 battery_power_cap_assist = (short)iVar2;
 if (DAT_ffff7939 == '\0' && (DAT_ffff7949 == '\0' & DAT_ffff7948) == 0) {
  uVar4 = lookup_1d(&map_regen_soc_fade,(int)soc);
  uVar5 = (int)cal_regen_battery_power_floor * (uVar4 & 0xffff);
  DAT_ffff5798 = (undefined2)uVar4;
  if ((int)uVar5 < 0) {
   uVar5 = uVar5 + 0x7fff;
  }
  iVar2 = sat_s16((uint)((uVar5 & 0x80000000) != 0) * -0x10000 | (uVar5 & 0x7fffffff) >> 0xf);
  iVar2 = (int)(short)iVar2;
 }
 else {
  iVar2 = 0;
 }
 if (iVar2 < battery_power_cap_regen) {
  uVar6 = cal_1837a;
 }
 else {
  uVar6 = cal_1837c;
 }
 uVar5 = lowpass_q16(battery_power_cap_regen * 0x100 + (int)(short)DAT_ffff579a,iVar2,uVar6);
 uVar4 = uVar5;
 if ((int)uVar5 < 0) {
  uVar4 = uVar5 + 0xff;
 }
 uVar4 = (int)(char)(uVar4 >> 0x18) << 0x10 | uVar4 >> 8 & 0xffff;
 if ((int)uVar5 < 0) {
  DAT_ffff579a = ~(~(ushort)uVar5 + 1 & 0xff) + 1;
 }
 else {
  DAT_ffff579a = (ushort)uVar5 & 0xff;
 }
 iVar2 = max_s((int)cal_regen_battery_power_floor,(int)battery_charge_limit_179);
 uVar5 = max_s(iVar2,(int)battery_charge_limit_169);
 if ((int)uVar5 <= (int)uVar4) {
  uVar5 = uVar4;
 }
 battery_power_cap_regen = (short)uVar5;
 if (DAT_ffff783d == '\0') {
  sVar7 = cal_1830a;
 }
 else {
  sVar7 = cal_1830c;
 }
 DAT_ffff783d = sVar7 < battery_power_cap_assist;
 sVar7 = cal_18306;
 if (DAT_ffff783e != '\0') {
  sVar7 = cal_18308;
 }
 DAT_ffff783e = sVar7 < vehicle_speed;
 DAT_ffff783c = !(bool)DAT_ffff783e && !(bool)DAT_ffff783d;
 cruise_charge_target_inf();
 uVar5 = (uint)DAT_ffff7939;
 uVar4 = DAT_ffff7806 == '\0' | uVar5;
 if (uVar4 == 0) {
  if (DAT_ffff7949 == '\0') {
   if (DAT_ffff7948 == 0) {
    if (DAT_ffff7849 == '\0') {
     sVar7 = cal_183b8;
    }
    else {
     sVar7 = cal_183ba;
    }
    DAT_ffff7849 = sVar7 <= soc;
    if (DAT_ffff784a == '\0') {
     sVar7 = cal_183c0;
    }
    else {
     sVar7 = cal_183c2;
    }
    DAT_ffff784a = sVar7 <= soc;
    if (DAT_ffff784b == '\0') {
     sVar7 = cal_183bc;
    }
    else {
     sVar7 = cal_183be;
    }
    DAT_ffff784b = sVar7 <= soc;
    iVar2 = 0;
    if (force_charge_inf == 0) {
     if ((int)(uint)DAT_ffff4f50 < (int)cal_183c6) {
      iVar2 = 1;
      DAT_ffff7f22 = cal_183c4;
      DAT_ffff7845 = 0;
      DAT_ffff7848 = 0;
     }
     else if ((bool)DAT_ffff784a) {
      DAT_ffff7845 = 0;
      DAT_ffff7848 = 0;
      DAT_ffff57a2 = 0;
      DAT_ffff7847 = '\0';
     }
     else if (DAT_ffff7f22 == 0) {
      DAT_ffff7845 = 1;
      DAT_ffff7848 = 1;
      iVar2 = 2;
     }
     else {
      DAT_ffff7845 = 0;
      DAT_ffff7848 = 0;
      iVar2 = 1;
     }
    }
    else {
     DAT_ffff7845 = 0;
     DAT_ffff7848 = 0;
     DAT_ffff57a2 = cal_183d2;
     DAT_ffff7847 = '\x01';
    }
    if (iVar2 == 1) {
     if (DAT_ffff6d47 == '\0') {
      if ((bool)DAT_ffff7849) {
       DAT_ffff57a2 = 0;
       DAT_ffff7847 = '\0';
      }
      else {
       iVar2 = 2;
      }
     }
     else if ((bool)DAT_ffff784b) {
      DAT_ffff57a2 = 0;
      DAT_ffff7847 = '\0';
     }
     else {
      if (DAT_ffff7123 == '\0') {
       DAT_ffff57a2 = cal_183d0;
      }
      else {
       DAT_ffff57a2 = cal_183cc;
      }
      DAT_ffff7847 = '\x01';
     }
    }
    if (iVar2 == 2) {
     DAT_ffff57a2 = cal_183ce;
     if (DAT_ffff70cb == '\0') {
      if (DAT_ffff7123 != '\0') {
       DAT_ffff57a2 = cal_183ca;
      }
     }
     else if (DAT_ffff7123 == '\0') {
      DAT_ffff57a2 = cal_183c8;
     }
     DAT_ffff7847 = '\x01';
    }
    DAT_ffff7843 = DAT_ffff7847;
    if (DAT_ffff7846 == '\0') {
     sVar7 = cal_1838e;
    }
    else {
     sVar7 = cal_18390;
    }
    DAT_ffff7846 = sVar7 <= soc;
    if ((((bool)DAT_ffff7846 || DAT_ffff7804 == '\0') || pedal_pressed == 0) ||
      (vehicle_speed != 0)) {
     DAT_ffff7d3e = cal_18392;
     DAT_ffff7844 = '\0';
     iVar2 = (int)DAT_ffff57a2;
    }
    else {
     iVar3 = lookup_1d(&map_idle_charge_vs_rpm_inf,(int)engine_rpm_ima_inf);
     iVar2 = (int)DAT_ffff57a2;
     uVar5 = (uint)DAT_ffff7939;
     uVar4 = DAT_ffff7806 == '\0' | uVar5;
     if (iVar3 < iVar2) {
      if (DAT_ffff7d3e == 0) {
       DAT_ffff7844 = '\x01';
       iVar2 = iVar3;
      }
      else {
       DAT_ffff7844 = '\0';
      }
     }
     else {
      DAT_ffff7d3e = cal_18392;
      DAT_ffff7844 = '\0';
     }
    }
   }
   else {
    DAT_ffff7843 = '\0';
    DAT_ffff7845 = 0;
    DAT_ffff7d3e = cal_18392;
    DAT_ffff7844 = '\0';
    iVar2 = 0;
   }
  }
  else {
   DAT_ffff7843 = '\0';
   DAT_ffff7845 = 0;
   iVar2 = (int)cal_1839e;
  }
 }
 else {
  DAT_ffff7843 = '\0';
  DAT_ffff7845 = 0;
  DAT_ffff7d3e = cal_18392;
  DAT_ffff7844 = '\0';
  iVar2 = 0;
 }
 idle_charge_target_inf = (short)iVar2;
 if (select_torque_drive == 0) {
  if (select_torque_idle == 0) {
   charge_power_target_sel_inf = 0;
  }
  else {
   charge_power_target_sel_inf = idle_charge_target_inf;
  }
 }
 else {
  charge_power_target_sel_inf = cruise_charge_target_value_inf;
 }
 if (DAT_ffff7840 == '\0') {
  sVar7 = cal_18310;
 }
 else {
  sVar7 = cal_18312;
 }
 DAT_ffff7840 = sVar7 < engine_rpm;
 if (DAT_ffff7841 == '\0') {
  sVar7 = cal_18314;
 }
 else {
  sVar7 = cal_18316;
 }
 DAT_ffff7841 = sVar7 <= soc;
 if (DAT_ffff7842 == '\0') {
  sVar7 = cal_18318;
 }
 else {
  sVar7 = cal_1831a;
 }
 DAT_ffff7842 = sVar7 <= soc;
 bVar1 = false;
 if (uVar4 == 0 && DAT_ffff7948 == 0) {
  if (select_torque_drive == 0) {
   bVar1 = true;
  }
  else if (((DAT_ffff7837 == '\0') && (soc_band != 8)) &&
      ((cal_1830e != 1 || (DAT_ffff7831 != '\x04')))) {
   if (DAT_ffff785e != '\0' ||
     ((DAT_ffff784c != '\0' || (bool)DAT_ffff7840) || !(bool)DAT_ffff7841)) {
    bVar1 = true;
   }
   else {
    DAT_ffff5790 = accessory_power_filtered;
    DAT_ffff783f = '\x01';
   }
  }
  else {
   DAT_ffff5790 = accessory_power_filtered;
   DAT_ffff783f = '\x01';
  }
 }
 else {
  DAT_ffff5790 = 0;
  DAT_ffff783f = '\0';
 }
 if (bVar1) {
  if ((byte)(DAT_ffff7842 & (pedal_pressed == 0 && DAT_ffff7807 == '\0') & DAT_ffff7808) == 0) {
   if (DAT_ffff7d3c == 0) {
    DAT_ffff5790 = 0;
    DAT_ffff783f = '\0';
   }
   else {
    DAT_ffff5790 = accessory_power_filtered;
    DAT_ffff783f = '\x01';
   }
  }
  else {
   DAT_ffff7d3c = cal_1831c;
   DAT_ffff5790 = accessory_power_filtered;
   DAT_ffff783f = '\x01';
  }
 }
 if (DAT_ffff7806 == '\0') {
  DAT_ffff781b = '\0';
 }
 else if (uVar5 == 0) {
  if (DAT_ffff7949 == '\0') {
   if (DAT_ffff7948 == 0) {
    if (DAT_ffff7955 == '\0') {
     if (DAT_ffff6d65 == '\0') {
      if (select_torque_drive == 0) {
       if (select_torque_idle == 0 || DAT_ffff78e1 != '\0') {
        DAT_ffff781b = '\0';
       }
       else if (DAT_ffff783f == '\0') {
        DAT_ffff781b = '\x02';
        if (DAT_ffff7843 != '\0' || DAT_ffff7844 != '\0') {
         DAT_ffff781b = '\x03';
        }
       }
       else {
        DAT_ffff781b = '\x01';
       }
      }
      else if (DAT_ffff7855 == '\0') {
       if (DAT_ffff7837 == '\0') {
        if (DAT_ffff7836 == '\0') {
         if (DAT_ffff783f == '\0') {
          DAT_ffff781b = '\x02';
          if (DAT_ffff784c != '\0') {
           DAT_ffff781b = '\x03';
          }
         }
         else {
          DAT_ffff781b = '\x01';
         }
        }
        else {
         DAT_ffff781b = '\x03';
        }
       }
       else {
        DAT_ffff781b = '\x01';
       }
      }
      else {
       DAT_ffff781b = '\x03';
      }
     }
     else {
      DAT_ffff781b = '\x02';
     }
    }
    else {
     DAT_ffff781b = '\x03';
     if (force_charge_inf == 0) {
      DAT_ffff781b = '\x02';
     }
    }
   }
   else {
    DAT_ffff781b = '\x02';
   }
  }
  else {
   DAT_ffff781b = '\x03';
   if (DAT_ffff6d65 != '\0') {
    DAT_ffff781b = '\x02';
   }
  }
 }
 else {
  DAT_ffff781b = '\x02';
 }
 if (DAT_ffff781b == '\x01') {
  iVar2 = (int)DAT_ffff5790;
  if (DAT_ffff7d3c < 1) {
   iVar3 = (int)battery_power_cap_assist;
  }
  else {
   iVar3 = (int)battery_discharge_limit_169;
  }
 }
 else {
  if ((DAT_ffff781b == '\x02') || (DAT_ffff781b != '\x03')) {
   iVar2 = 0;
  }
  else {
   iVar2 = (int)charge_power_target_sel_inf;
  }
  iVar3 = (int)battery_power_cap_assist;
 }
 uVar4 = lowpass_q16(battery_power_target_inf * 0x100 + (int)(short)DAT_ffff579e,iVar2,cal_1838c);
 if ((int)uVar4 < 0) {
  DAT_ffff579e = ~(~(ushort)uVar4 + 1 & 0xff) + 1;
 }
 else {
  DAT_ffff579e = (ushort)uVar4 & 0xff;
 }
 if ((int)uVar4 < 0) {
  uVar4 = uVar4 + 0xff;
 }
 iVar2 = clamp((int)(char)(uVar4 >> 0x18) << 0x10 | uVar4 >> 8 & 0xffff,
        (int)battery_power_cap_regen,iVar3);
 battery_power_target_inf = (short)iVar2;
 return;
}

/* ---- cruise_charge_target_inf at 0x83db0, called by: battery_power_limits */
/* [inferred] writes FFFF57A6 */

void cruise_charge_target_inf(void)

{
 uint uVar1;
 short sVar3;
 int iVar2;
 map2d *map;
 int iVar4;
 int iStack_14;
 
 if (DAT_ffff7806 == '\0' || DAT_ffff7939 != '\0') {
  cruise_charge_target_value_inf = 0;
  DAT_ffff784c = 0;
  return;
 }
 if (DAT_ffff7949 != '\0') {
  iVar4 = (int)cal_184e2;
  iVar2 = lookup_1d(&map_cruise_charge_floor_inf,(int)engine_rpm);
  DAT_ffff57a4 = (short)iVar2;
  iVar2 = clamp(iVar4,(int)(short)iVar2,0);
  cruise_charge_target_value_inf = (short)iVar2;
  return;
 }
 if (DAT_ffff7948 != '\0') {
  cruise_charge_target_value_inf = 0;
  DAT_ffff784c = 0;
  return;
 }
 if (force_charge_inf != 0) {
  iVar4 = (int)cal_18674;
  iVar2 = lookup_1d(&map_cruise_charge_floor_inf,(int)engine_rpm);
  DAT_ffff57a4 = (short)iVar2;
  iVar2 = clamp(iVar4,(int)(short)iVar2,0);
  cruise_charge_target_value_inf = (short)iVar2;
  return;
 }
 sVar3 = cal_186d6;
 if (DAT_ffff7851 == '\0') {
  sVar3 = cal_186d4;
 }
 DAT_ffff7851 = sVar3 <= soc;
 if ((DAT_ffff6d47 & !(bool)DAT_ffff7851) == 0) {
  if (DAT_ffff781e == '\0') {
   if (DAT_ffff7855 == '\0') {
    if (soc_band == 8) {
     DAT_ffff57ac = 0;
     DAT_ffff784e = '\0';
     DAT_ffff7850 = '\0';
     DAT_ffff784f = '\0';
    }
    else if ((DAT_ffff7836 == '\0') && (soc_band != 1)) {
     if (soc_band == 2) {
      DAT_ffff57ac = cal_186ea;
      DAT_ffff784e = '\x01';
      DAT_ffff7850 = '\0';
      DAT_ffff784f = '\0';
     }
     else if (DAT_ffff7832 == '\0') {
      if (DAT_ffff7123 == '\0') {
       if (DAT_ffff7839 == '\0' && ((uint)(DAT_ffff7833 == '\0') & (int)DAT_ffff780b) == 0) {
        if (DAT_ffff7833 == '\0') {
         if ((int)DAT_ffff780b == 0) {
          DAT_ffff57ac = 0;
          DAT_ffff784e = '\0';
          DAT_ffff7850 = '\0';
          DAT_ffff784f = '\0';
         }
        }
        else {
         DAT_ffff57ac = cal_186e4;
         DAT_ffff784e = '\0';
         DAT_ffff7850 = '\0';
         DAT_ffff784f = '\0';
        }
       }
       else {
        DAT_ffff57ac = cal_186e6;
        DAT_ffff784e = '\x01';
        DAT_ffff7850 = '\0';
        DAT_ffff784f = '\0';
       }
      }
      else {
       DAT_ffff57ac = cal_186e8;
       DAT_ffff784e = '\x01';
       DAT_ffff7850 = '\0';
       DAT_ffff784f = '\0';
      }
     }
     else {
      DAT_ffff57ac = cal_186e2;
      DAT_ffff784e = '\x01';
      DAT_ffff7850 = '\0';
      DAT_ffff784f = '\0';
     }
    }
    else {
     DAT_ffff57ac = 0x8000;
     DAT_ffff784e = '\0';
     DAT_ffff7850 = '\0';
     DAT_ffff784f = '\x01';
    }
   }
   else {
    DAT_ffff57ac = 0x8000;
    DAT_ffff784e = '\0';
    DAT_ffff7850 = '\0';
    DAT_ffff784f = '\x01';
   }
  }
  else {
   DAT_ffff57ac = cal_186ee;
   DAT_ffff784e = '\0';
   DAT_ffff7850 = '\x01';
   DAT_ffff784f = '\0';
  }
 }
 else {
  DAT_ffff57ac = cal_186ec;
  DAT_ffff784e = '\0';
  DAT_ffff7850 = '\x01';
  DAT_ffff784f = '\0';
 }
 iVar2 = lookup_1d(&map_cruise_charge_baro_inf,(int)baro_pressure_inf);
 DAT_ffff57ae = (ushort)iVar2;
 iVar2 = lookup_1d(&map_cruise_charge_speed_inf,(int)vehicle_speed);
 DAT_ffff57b0 = (short)iVar2;
 uVar1 = mul_div_u32((uint)DAT_ffff57ae * (uint)DAT_ffff57ac,(uint)iVar2,0x8000000);
 if ((int)uVar1 < 0) {
  uVar1 = uVar1 + 0xff;
 }
 DAT_ffff57aa = (ushort)(uVar1 >> 8);
 sVar3 = cal_183d6;
 if (DAT_ffff784d == '\0') {
  sVar3 = cal_183d4;
 }
 DAT_ffff784d = sVar3 <= soc;
 if ((uVar1 >> 8 & 0xffff) == 0) {
LAB_0008408a:
  cruise_charge_target_value_inf = 0;
  DAT_ffff784c = 0;
 }
 else {
  if (DAT_ffff784e != '\0') {
   if (DAT_ffff784c == '\0') {
    sVar3 = cal_183da;
   }
   else {
    sVar3 = cal_183d8;
   }
   if (sVar3 <= soc) goto LAB_0008408a;
  }
  DAT_ffff784c = 1;
  if (DAT_ffff7895 == '\0') {
   if (DAT_ffff7850 == '\0') {
    map = &map_cruise_charge_a_inf;
    if (DAT_ffff784f != '\0' || !(bool)DAT_ffff784d) {
     map = &map_cruise_charge_b_inf;
    }
   }
   else {
    map = &map_cruise_charge_c_inf;
   }
   iVar2 = lookup_2d(map,(int)engine_rpm,(int)map_minus_baro);
   uVar1 = (int)(short)iVar2 * (uint)DAT_ffff57aa;
   if ((int)uVar1 < 0) {
    uVar1 = uVar1 + 0x3ff;
   }
   iStack_14 = (int)((int)(char)(uVar1 >> 0x18) << 0x10 | uVar1 >> 8 & 0xffff) >> 2;
   DAT_ffff57a8 = (short)iVar2;
  }
  else {
   iStack_14 = (int)cal_18418;
  }
  iVar2 = lookup_1d(&map_cruise_charge_floor_inf,(int)engine_rpm);
  DAT_ffff57a4 = (short)iVar2;
  iVar2 = clamp(iStack_14,(int)(short)iVar2,0);
  cruise_charge_target_value_inf = (short)iVar2;
 }
 return;
}

/* ---- charge_torque_inf at 0x89b3a, called by: torque_windows */
/* [inferred] writes FFFF5984 */

void charge_torque_inf(void)

{
 short sVar2;
 short extraout_r0;
 int iVar1;
 
 if (torque_request_zero == 0) {
  iVar1 = sat_s16((int)battery_power_target_inf - (int)accessory_power_filtered);
  sVar2 = battery_to_shaft_power((int)(short)iVar1,(int)hv_voltage,(int)motor_rpm);
  DAT_ffff5988 = power_to_torque((int)sVar2,(int)motor_rpm,(int)motor_cmd_max,(int)motor_cmd_min);
  iVar1 = sat_s16((int)battery_power_target_inf - (int)battery_power_filtered);
  extraout_r0 = (short)iVar1;
  DAT_ffff5982 = extraout_r0;
  if (DAT_ffff78dc == '\0') {
   DAT_ffff43fc = 0;
   DAT_ffff5986 = 0;
  }
  else {
   if (DAT_ffff5760 == 8) {
    DAT_ffff5980 = DAT_ffff5768;
    DAT_ffff597e = DAT_ffff576a;
   }
   else {
    iVar1 = lookup_1d(&map1d_1bd50,(int)motor_rpm);
    DAT_ffff5980 = (short)iVar1;
    iVar1 = lookup_1d(&map1d_1bd44,(int)motor_rpm);
    DAT_ffff597e = (short)iVar1;
   }
   DAT_ffff5986 = FUN_00082d72(&DAT_ffff43fc,(int)DAT_ffff5982,(int)DAT_ffff5980,
                 (int)DAT_ffff597e,(int)motor_cmd_max,(int)motor_cmd_min,
                 (int)DAT_ffff5988);
  }
 }
 else {
  DAT_ffff43fc = 0;
  DAT_ffff5988 = 0;
  DAT_ffff5986 = 0;
 }
 iVar1 = sat_s16((int)DAT_ffff5988 + (int)DAT_ffff5986);
 charge_torque_value_inf = (short)iVar1;
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map_assist_soc_factor_fast at 0x18354 [verified] above 30 km/h */
const int16_t map_assist_soc_factor_fast_x[5] = { 1000, 4000, 4500, 6500, 8000 }; /* 0x18324 */
const uint16_t map_assist_soc_factor_fast_y[5] = { 0, 0, 32768, 32768, 32768 }; /* 0x1833a */
/* map_assist_soc_factor_slow at 0x18360 [verified] below 20 km/h */
const int16_t map_assist_soc_factor_slow_x[5] = { 2200, 2300, 2500, 3000, 8000 }; /* 0x1832e */
const uint16_t map_assist_soc_factor_slow_y[5] = { 0, 12603, 12603, 32768, 32768 }; /* 0x18344 */
/* map_regen_soc_fade at 0x18380 [verified] factor vs SOC */
const int16_t map_regen_soc_fade_x[3] = { 0, 7500, 8000 }; /* 0x1836c */
const uint16_t map_regen_soc_fade_y[3] = { 32768, 32768, 0 }; /* 0x18374 */
/* map_idle_charge_vs_rpm_inf at 0x183ac [inferred]  */
const int16_t map_idle_charge_vs_rpm_inf_x[5] = { 1800, 2150, 3000, 4500, 4800 }; /* 0x18394 */
const int16_t map_idle_charge_vs_rpm_inf_y[5] = { 0, -900, -2250, -3000, 0 }; /* 0x183a0 */
/* map_cruise_charge_floor_inf at 0x1868c [inferred] W */
const int16_t map_cruise_charge_floor_inf_x[10] = { 850, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 5000, 6000 }; /* 0x183dc */
const int16_t map_cruise_charge_floor_inf_y[10] = { 0, -1400, -2100, -3000, -4000, -5100, -5900, -6500, -7100, -7300 }; /* 0x18404 */
/* map_cruise_charge_b_inf at 0x18698 [inferred] W, rpm x vacuum */
const int16_t map_cruise_charge_b_inf_x[10] = { 850, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 5000, 6000 }; /* 0x183f0 */
const int16_t map_cruise_charge_b_inf_y[10] = { -6700, -6000, -5400, -4500, -3000, -2000, -1000, -300, -200, 0 }; /* 0x18676 */
const int16_t map_cruise_charge_b_inf_z[10][10] = {
    { 0, -700, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -6700 */
    { 0, -700, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -6000 */
    { 0, -1100, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -5400 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -4500 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -3000 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -2000 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -1000 */
    { 0, -200, -300, -400, -500, -1500, -2000, -2500, -3000, -3500 }, /* y = -300 */
    { 0, -200, -300, -400, -500, -600, -1000, -1000, -1000, -1000 }, /* y = -200 */
    { 0, -200, -300, -400, -500, -600, -1000, -1000, -1000, -1000 }, /* y = 0 */
}; /* 0x1841a */
/* map_cruise_charge_c_inf at 0x186ac [inferred] W, rpm x vacuum */
const int16_t map_cruise_charge_c_inf_x[10] = { 850, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 5000, 6000 }; /* 0x183f0 */
const int16_t map_cruise_charge_c_inf_y[10] = { -6700, -6000, -5400, -4500, -3000, -2000, -1000, -300, -200, 0 }; /* 0x18676 */
const int16_t map_cruise_charge_c_inf_z[10][10] = {
    { 0, -700, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -6700 */
    { 0, -700, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -6000 */
    { 0, -1100, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -5400 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -4500 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -3000 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -2000 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -1000 */
    { 0, -200, -300, -400, -500, -1500, -2000, -2500, -3000, -3500 }, /* y = -300 */
    { 0, -200, -300, -400, -500, -600, -1000, -1000, -1000, -1000 }, /* y = -200 */
    { 0, -200, -300, -400, -500, -600, -1000, -1000, -1000, -1000 }, /* y = 0 */
}; /* 0x184e4 */
/* map_cruise_charge_a_inf at 0x186c0 [inferred] W, rpm x vacuum */
const int16_t map_cruise_charge_a_inf_x[10] = { 850, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 5000, 6000 }; /* 0x183f0 */
const int16_t map_cruise_charge_a_inf_y[10] = { -6700, -6000, -5400, -4500, -3000, -2000, -1000, -300, -200, 0 }; /* 0x18676 */
const int16_t map_cruise_charge_a_inf_z[10][10] = {
    { 0, -700, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -6700 */
    { 0, -700, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -6000 */
    { 0, -1100, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -5400 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -4500 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -3000 */
    { 0, -1400, -2100, -2600, -2800, -3300, -4200, -5600, -6700, -7300 }, /* y = -2000 */
    { 0, 0, 0, 0, 0, 0, -4200, -5600, -6700, -7300 }, /* y = -1000 */
    { 0, 0, 0, 0, 0, 0, -2000, -2500, -3000, -3500 }, /* y = -300 */
    { 0, 0, 0, 0, 0, 0, -1000, -1000, -1000, -1000 }, /* y = -200 */
    { 0, 0, 0, 0, 0, 0, -1000, -1000, -1000, -1000 }, /* y = 0 */
}; /* 0x185ac */
/* map_cruise_charge_baro_inf at 0x186fc [inferred]  */
const int16_t map_cruise_charge_baro_inf_x[3] = { 3900, 5000, 6000 }; /* 0x186d8 */
const uint16_t map_cruise_charge_baro_inf_y[3] = { 32768, 32768, 32768 }; /* 0x186f0 */
/* map_cruise_charge_speed_inf at 0x18708 [inferred]  */
const int16_t map_cruise_charge_speed_inf_x[2] = { 10, 20 }; /* 0x186de */
const uint16_t map_cruise_charge_speed_inf_y[2] = { 0, 32768 }; /* 0x186f6 */
/* map1d_1bd44 at 0x1bd44 */
const int16_t map1d_1bd44_x[10] = { 0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 7500 }; /* 0x1bd18 */
const int16_t map1d_1bd44_y[10] = { 131, 131, 131, 131, 131, 131, 131, 131, 131, 131 }; /* 0x1bcf0 */
/* map1d_1bd50 at 0x1bd50 */
const int16_t map1d_1bd50_x[10] = { 0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 7500 }; /* 0x1bd2c */
const int16_t map1d_1bd50_y[10] = { 1638, 1638, 1638, 1638, 1638, 1638, 1638, 1638, 1638, 1638 }; /* 0x1bd04 */
const int16_t cal_soc_bands[10] = { 8000, 7500, 3000, 2501, 5000, 4500, 8000, 7000, 5500, 4500 }; /* 0x18286 [verified] 0.01 %, enter/leave pairs */
const int16_t cal_18306 = 30; /* 0x18306 */
const int16_t cal_18308 = 25; /* 0x18308 */
const int16_t cal_1830a = 5800; /* 0x1830a */
const int16_t cal_1830c = 5300; /* 0x1830c */
const int8_t cal_1830e = 0; /* 0x1830e */
const int16_t cal_18310 = 1; /* 0x18310 */
const int16_t cal_18312 = 0; /* 0x18312 */
const int16_t cal_18314 = 4500; /* 0x18314 */
const int16_t cal_18316 = 4000; /* 0x18316 */
const int16_t cal_18318 = 3000; /* 0x18318 */
const int16_t cal_1831a = 2500; /* 0x1831a */
const int16_t cal_1831c = 100; /* 0x1831c */
const int8_t cal_1831e = 1; /* 0x1831e */
const int16_t cal_18320 = 30; /* 0x18320 */
const int16_t cal_18322 = 20; /* 0x18322 */
const int16_t cal_assist_battery_power_cap = 13000; /* 0x18338 [verified] W */
const int16_t cal_1834e = -1; /* 0x1834e */
const int16_t cal_18350 = -1; /* 0x18350 */
const int16_t cal_regen_battery_power_floor = -10700; /* 0x18372 [verified] W */
const int16_t cal_1837a = -1; /* 0x1837a */
const int16_t cal_1837c = -1; /* 0x1837c */
const int16_t cal_1838c = 13107; /* 0x1838c */
const int16_t cal_1838e = 7500; /* 0x1838e */
const int16_t cal_18390 = 7000; /* 0x18390 */
const int16_t cal_18392 = 300; /* 0x18392 */
const int16_t cal_1839e = -420; /* 0x1839e */
const int16_t cal_183b8 = 3000; /* 0x183b8 */
const int16_t cal_183ba = 2501; /* 0x183ba */
const int16_t cal_183bc = 4200; /* 0x183bc */
const int16_t cal_183be = 3900; /* 0x183be */
const int16_t cal_183c0 = 0; /* 0x183c0 */
const int16_t cal_183c2 = 0; /* 0x183c2 */
const int16_t cal_183c4 = 32767; /* 0x183c4 */
const int16_t cal_183c6 = 32767; /* 0x183c6 */
const int16_t cal_183c8 = -820; /* 0x183c8 */
const int16_t cal_183ca = -420; /* 0x183ca */
const int16_t cal_183cc = -650; /* 0x183cc */
const int16_t cal_183ce = -700; /* 0x183ce */
const int16_t cal_183d0 = -700; /* 0x183d0 */
const int16_t cal_183d2 = -1000; /* 0x183d2 */
const int16_t cal_183d4 = 5000; /* 0x183d4 */
const int16_t cal_183d6 = 4500; /* 0x183d6 */
const int16_t cal_183d8 = 7000; /* 0x183d8 */
const int16_t cal_183da = 6500; /* 0x183da */
const int16_t cal_18418 = -2000; /* 0x18418 */
const int16_t cal_184e2 = -2000; /* 0x184e2 */
const int16_t cal_18674 = -4000; /* 0x18674 */
const int16_t cal_186d4 = 7000; /* 0x186d4 */
const int16_t cal_186d6 = 6500; /* 0x186d6 */
const int16_t cal_186e2 = -32768; /* 0x186e2 */
const int16_t cal_186e4 = 0; /* 0x186e4 */
const int16_t cal_186e6 = -32768; /* 0x186e6 */
const int16_t cal_186e8 = -32768; /* 0x186e8 */
const int16_t cal_186ea = -32768; /* 0x186ea */
const int16_t cal_186ec = -16384; /* 0x186ec */
const int16_t cal_186ee = -29491; /* 0x186ee */

/* ===== GLOBALS USED ===== */
extern short baro_pressure_inf; /* 0xffff45ba [inferred] 0.1 mmHg */
extern short motor_rpm; /* 0xffff4628 [verified] 0x111 B0B1 */
extern short hv_voltage; /* 0xffff462a [verified] 0.05 V (0x111 bytes 2-3 / 5) */
extern short battery_discharge_limit_169; /* 0xffff463e [verified] 0x169 B4B5, W */
extern short battery_charge_limit_169; /* 0xffff4640 [verified] 0x169 B2B3, W */
extern short battery_discharge_limit_179; /* 0xffff4642 [verified] 0x179 B2B3, W */
extern short battery_charge_limit_179; /* 0xffff4644 [verified] 0x179 B0B1, W */
extern short soc; /* 0xffff4646 [verified] 0x231 B2B3, 0.01 % */
extern short engine_rpm; /* 0xffff4832 [verified] crank speed */
extern short vehicle_speed; /* 0xffff48b0 [verified] km/h */
extern short map_minus_baro; /* 0xffff4bc0 [verified] 45C8 - 45BA, intake vacuum */
extern short engine_rpm_ima_inf; /* 0xffff5712 [inferred] */
extern short battery_power_filtered; /* 0xffff5724 [verified] filtered 463C */
extern short accessory_power_filtered; /* 0xffff572a [verified] filtered 4648 */
extern short motor_cmd_max; /* 0xffff5738 [verified] 0.02 Nm */
extern short motor_cmd_min; /* 0xffff573a [verified] 0.02 Nm */
extern short charge_power_target_sel_inf; /* 0xffff578e [inferred] */
extern short battery_power_cap_assist; /* 0xffff5792 [verified] W */
extern short battery_power_cap_regen; /* 0xffff5796 [verified] W */
extern short battery_power_target_inf; /* 0xffff579c [inferred] W */
extern short idle_charge_target_inf; /* 0xffff57a0 [inferred] W */
extern short cruise_charge_target_value_inf; /* 0xffff57a6 [inferred] W */
extern short charge_torque_value_inf; /* 0xffff5984 [inferred] */
extern byte pedal_pressed; /* 0xffff7802 [verified] */
extern byte soc_band; /* 0xffff782e [verified] 8 high, 4 normal, 2 low, 1 very low */
extern byte select_torque_idle; /* 0xffff78d2 [verified] */
extern byte select_torque_drive; /* 0xffff78d3 [verified] */
extern byte torque_request_zero; /* 0xffff793c [verified] */
extern byte force_charge_inf; /* 0xffff7953 [inferred] */

/* ===== OTHER FUNCTIONS CALLED ===== */
int sat_s16(int x);
int clamp(int x,int lo,int hi);
int min_s(int a,int b);
int max_s(int a,int b);
int interpolate(int x0,int y0,int x1,int y1,int x);
int lowpass_q16(int old_x256,int new,ushort k);
int lowpass_s16(short old,uint *fraction,short new,ushort k);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
uint mul_div_u32(uint a,uint b,uint c);
int FUN_00082d72(int *param_1,short param_2,short param_3,short param_4,short param_5,short param_6,short param_7);
int battery_to_shaft_power(short param_1,short param_2,short param_3);
int power_to_torque(short param_1,short param_2,short param_3,short param_4);
void soc_band_classifier(void);
void FUN_000832d4(void);
int FUN_000833a0(void);
int FUN_00083452(void);
void FUN_000834d2(void);
void battery_power_limits(void);
void cruise_charge_target_inf(void);
void torque_windows(void);
void charge_torque_inf(void);
void ima_manager(void);
