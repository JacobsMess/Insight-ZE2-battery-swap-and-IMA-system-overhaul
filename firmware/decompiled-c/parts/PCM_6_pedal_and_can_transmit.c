/* PCM_6_pedal_and_can_transmit. From 37805-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: pedal_process, pedal_or_cruise_load, pedal_load_scale, pedal_to_load_maps, driver_load_request, ican_task */

/* ===== FUNCTIONS ===== */
/* ---- pedal_process at 0x3f5f8, called by: FUN_000459ae */
/* [verified] accelerator pedal sensors to pedal words */

void pedal_process(void)

{
 short sVar1;
 short sVar2;
 int iVar3;
 char cVar5;
 int iVar4;
 byte bVar6;
 byte bVar7;
 int iVar8;
 int iVar9;
 
 FUN_00038d0a();
 DAT_ffff465a = app_a_raw;
 DAT_ffff4660 = app_b_raw;
 FUN_00038d1a();
 sVar1 = pedal_a;
 iVar3 = (int)DAT_ffff465a;
 if ((cal_0ab84 < iVar3) || (iVar3 < cal_0ab86)) {
  DAT_ffff6dce = 1;
  DAT_ffff7b62 = cal_0abaa;
  if (DAT_ffff6dca != 0 || DAT_ffff6dc9 != 0) goto LAB_0003f69c;
  if (DAT_ffff7b5c == 0) {
   if (cal_0ab84 < iVar3) {
    DAT_ffff6dc9 = 1;
   }
   else {
    DAT_ffff6dca = 1;
   }
   DAT_ffff6dc6 = 1;
   DAT_ffff6dd5 = 0;
  }
 }
 else {
  DAT_ffff6dce = 0;
  DAT_ffff7b5c = cal_0abaa;
  if (DAT_ffff6dca == 0 && DAT_ffff6dc9 == 0) {
   if (DAT_ffff7b62 == 0) {
    DAT_ffff6dd5 = 1;
   }
  }
  else {
LAB_0003f69c:
   DAT_ffff7b5c = cal_0abaa;
   DAT_ffff7b62 = cal_0abaa;
  }
 }
 if (iVar3 - DAT_ffff465c < 2) {
  if (1 < -(iVar3 - DAT_ffff465c)) {
   DAT_ffff465c = DAT_ffff465a + 1;
  }
 }
 else {
  DAT_ffff465c = DAT_ffff465a + -1;
 }
 iVar3 = (int)cal_0ab72 - (int)DAT_ffffa85a;
 if (iVar3 == 0) {
  iVar3 = 1;
 }
 iVar3 = clamp_0_32767((((int)DAT_ffff465c - (int)DAT_ffffa85a) * 20000) / iVar3);
 sVar2 = pedal_b;
 pedal_a = (short)iVar3;
 DAT_ffff4674 = 0;
 if (DAT_ffff6dca == 0 && DAT_ffff6dc9 == 0) {
  DAT_ffff4674 = pedal_a - sVar1;
 }
 iVar3 = (int)DAT_ffff4660;
 if ((cal_0ab88 < iVar3) || (iVar3 < cal_0ab8a)) {
  DAT_ffff6dcf = 1;
  DAT_ffff7b64 = cal_0abac;
  if (DAT_ffff6dcc != 0 || DAT_ffff6dcb != 0) goto LAB_0003f778;
  if (DAT_ffff7b5e == 0) {
   if (cal_0ab88 < iVar3) {
    DAT_ffff6dcb = 1;
   }
   else {
    DAT_ffff6dcc = 1;
   }
   DAT_ffff6dc7 = 1;
   DAT_ffff6dd6 = 0;
  }
 }
 else {
  DAT_ffff6dcf = 0;
  DAT_ffff7b5e = cal_0abac;
  if (DAT_ffff6dcc == 0 && DAT_ffff6dcb == 0) {
   if (DAT_ffff7b64 == 0) {
    DAT_ffff6dd6 = 1;
   }
  }
  else {
LAB_0003f778:
   DAT_ffff7b5e = cal_0abac;
   DAT_ffff7b64 = cal_0abac;
  }
 }
 if (iVar3 - DAT_ffff4662 < 2) {
  if (1 < -(iVar3 - DAT_ffff4662)) {
   DAT_ffff4662 = DAT_ffff4660 + 1;
  }
 }
 else {
  DAT_ffff4662 = DAT_ffff4660 + -1;
 }
 iVar3 = (int)cal_0ab76 - (int)DAT_ffffa85c;
 if (iVar3 == 0) {
  iVar3 = 1;
 }
 iVar3 = clamp_0_32767((((int)DAT_ffff4662 - (int)DAT_ffffa85c) * 20000) / iVar3);
 pedal_b = (short)iVar3;
 DAT_ffff4676 = 0;
 if (DAT_ffff6dcc == 0 && DAT_ffff6dcb == 0) {
  DAT_ffff4676 = pedal_b - sVar2;
 }
 cVar5 = any_flag_in_list(&DAT_000203d8);
 if (cVar5 == '\0') {
  iVar3 = lookup_1d(&map1d_0abb0,(int)DAT_ffff465a);
  DAT_ffff466e = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0abbc,(int)DAT_ffff465a);
  DAT_ffff4670 = (short)iVar3;
  if ((DAT_ffff4660 <= DAT_ffff466e) && (DAT_ffff4670 <= DAT_ffff4660)) {
   DAT_ffff7b60 = cal_0abae;
   if (DAT_ffff7b66 == 0) {
    DAT_ffff6dd7 = 1;
   }
   goto LAB_0003f8fa;
  }
  DAT_ffff7b66 = cal_0abae;
  if (DAT_ffff7b60 != 0) goto LAB_0003f8fa;
  DAT_ffff6dcd = 1;
  DAT_ffff6dc8 = 1;
  DAT_ffff6dd7 = 0;
  bVar7 = DAT_ffff6dca | DAT_ffff6dc9 | DAT_ffff6dce;
  bVar6 = DAT_ffff6dcc | DAT_ffff6dcb | DAT_ffff6dcf;
  if ((bVar7 & (bVar6 | 1)) == 0 && (bVar6 & 1) == 0) {
   if (bVar7 == 0) {
    if (bVar6 == 0) goto LAB_0003f9e6;
    goto LAB_0003fa06;
   }
   goto LAB_0003fa14;
  }
 }
 else {
  DAT_ffff7b60 = cal_0abae;
  DAT_ffff7b66 = cal_0abae;
LAB_0003f8fa:
  sVar1 = pedal_percent;
  bVar7 = DAT_ffff6dca | DAT_ffff6dc9 | DAT_ffff6dce;
  bVar6 = DAT_ffff6dcc | DAT_ffff6dcb | DAT_ffff6dcf;
  if ((bVar7 & (bVar6 | DAT_ffff6dcd)) == 0 && (bVar6 & DAT_ffff6dcd) == 0) {
   if (bVar7 != 0) {
LAB_0003fa14:
    pedal_percent = pedal_b;
    DAT_ffff466c = pedal_b;
    DAT_ffff4672 = 0;
    goto LAB_0003fa30;
   }
   if (bVar6 != 0) {
LAB_0003fa06:
    pedal_percent = pedal_a;
    DAT_ffff466c = pedal_a;
    DAT_ffff4672 = 0;
    goto LAB_0003fa30;
   }
   if (DAT_ffff6dcd != 0) {
LAB_0003f9e6:
    pedal_percent = pedal_b;
    if (pedal_a < pedal_b) {
     pedal_percent = pedal_a;
    }
    DAT_ffff4672 = 0;
    DAT_ffff466c = pedal_percent;
    goto LAB_0003fa30;
   }
   iVar3 = abs_s16((int)DAT_ffff4676);
   if (DAT_ffff6dbb == '\0') {
    if (((((int)cal_0ab74 <= (int)pedal_b) || (cal_0ab7c <= (short)iVar3)) ||
      ((int)DAT_ffff4674 - (int)DAT_ffff4676 <= (int)cal_0ab7e)) ||
      (((int)DAT_ffff4674 <= (int)cal_0ab7a || ((int)pedal_a - (int)pedal_b <= (int)cal_0ab78))
      )) {
     if (DAT_ffff6dba != '\0') {
      if (pedal_percent < pedal_a) goto LAB_0003f9a6;
      DAT_ffff6dba = '\0';
      DAT_ffff6dbb = '\x01';
     }
     goto LAB_0003f99e;
    }
LAB_0003f9a6:
    DAT_ffff6dba = '\x01';
    iVar3 = clamp((int)pedal_percent + (int)DAT_ffff4676 + (int)cal_0ab80,0,(int)pedal_a);
    pedal_percent = (short)iVar3;
    iVar3 = clamp((int)DAT_ffff466c + (int)DAT_ffff4676 + (int)cal_0ab80,0,(int)pedal_a);
    DAT_ffff466c = (short)iVar3;
   }
   else {
LAB_0003f99e:
    pedal_percent = pedal_a;
    DAT_ffff466c = pedal_a;
   }
   DAT_ffff4672 = pedal_percent - sVar1;
   goto LAB_0003fa30;
  }
 }
 pedal_percent = cal_0ab82;
 DAT_ffff466c = cal_0ab82;
 DAT_ffff4672 = 0;
LAB_0003fa30:
 iVar3 = (int)DAT_ffff466c;
 iVar9 = (int)cal_0ab70;
 DAT_ffff4658 = cal_0ab70;
 iVar8 = 20000 - cal_0ab70;
 if (iVar8 == 0) {
  iVar8 = 1;
 }
 iVar4 = clamp_0_32767((((int)pedal_percent - (int)cal_0ab70) * 20000) / iVar8);
 pedal_torque_path = (short)iVar4;
 iVar3 = clamp_0_32767(((iVar3 - iVar9) * 20000) / iVar8);
 DAT_ffff466a = (short)iVar3;
 FUN_0003f5b4();
 if ((DAT_ffff7aa7 == '\x01') && (pedal_torque_path <= DAT_ffff5b06)) {
  pedal_torque_path = DAT_ffff5b06;
  DAT_ffff466a = DAT_ffff5b06;
 }
 return;
}

/* ---- pedal_or_cruise_load at 0x5a050, called by: task_803e6_inf */
/* [verified] max of pedal load and cruise-control load */

void pedal_or_cruise_load(void)

{
 uint uVar1;
 bool bVar2;
 undefined2 uVar6;
 int y1;
 int iVar3;
 int iVar4;
 int iVar5;
 map1d *map;
 short sVar7;
 int iVar8;
 short *psVar9;
 int iVar10;
 uint uVar11;
 int iStack_3c;
 
 FUN_00059b4c();
 if ((DAT_ffff71c2 == '\0') && ((DAT_ffff70c2 != '\0' || (vehicle_speed != 0)))) {
  DAT_ffff71c2 = '\x01';
 }
 FUN_00059cd8();
 pedal_load_scale();
 DAT_ffff4cd6 = pedal_load;
 if ((DAT_ffff79f9 == '\0') || (DAT_ffff5a9a <= pedal_load)) {
  pedal_or_cruise_load_value = pedal_load;
  DAT_ffff71d8 = 0;
 }
 else {
  pedal_or_cruise_load_value = DAT_ffff5a9a;
  DAT_ffff71d8 = 1;
 }
 FUN_0005ad34();
 driver_load_request();
 FUN_0005afd6();
 bVar2 = false;
 if ((DAT_ffff6fed == '\0') || (DAT_ffff71c0 != 0)) {
  DAT_ffff4cba = 0;
  DAT_ffff4cbc = DAT_ffff4d54;
 }
 else {
  if (DAT_ffff6bb9 == '\0') {
   if (DAT_ffff4502 == 0) {
    DAT_ffff4cba = 0;
    DAT_ffff7c10 = cal_0e58a;
    DAT_ffff4cbc = DAT_ffff4d54;
   }
   else if (DAT_ffff7c10 == 0) {
    DAT_ffff4cba = 0;
    DAT_ffff4cbc = DAT_ffff4d54;
   }
   else {
    iVar3 = clamp((int)DAT_ffff4502,(int)cal_0e58e,(int)cal_0e58c);
    bVar2 = true;
    DAT_ffff4cba = (short)iVar3;
   }
  }
  else {
   DAT_ffff7c10 = cal_0e58a;
   iVar3 = clamp((int)DAT_ffff4502,(int)cal_0e58e,0);
   bVar2 = true;
   DAT_ffff4cba = (short)iVar3;
  }
  if (bVar2) {
   psVar9 = &cal_0f05e;
   iVar3 = (int)driver_load_request_value + (int)DAT_ffff4cba;
   iVar4 = (int)DAT_ffff4d52;
   iVar10 = 0;
   if (cal_0f05e < iVar4) {
    if (iVar4 < cal_0f07a) {
     bVar2 = false;
     iVar8 = 0xe;
     iVar5 = 4;
     do {
      uVar6 = (undefined2)iVar10;
      if (bVar2) break;
      if (iVar4 <= psVar9[1]) {
       iVar10 = lookup_1d(*(map1d **)(&DAT_00021860 + iVar5),iVar3);
       y1 = lookup_1d(*(map1d **)((int)&cal_21864 + iVar5),iVar3);
       iVar10 = interpolate((int)*psVar9,iVar10,(int)psVar9[1],y1,iVar4);
       bVar2 = true;
      }
      uVar6 = (undefined2)iVar10;
      iVar8 = iVar8 + -1;
      psVar9 = psVar9 + 1;
      iVar5 = iVar5 + 4;
     } while (iVar8 != 0);
    }
    else {
     iVar3 = lookup_1d((map1d *)cal_2189c,iVar3);
     uVar6 = (undefined2)iVar3;
    }
   }
   else {
    iVar3 = lookup_1d((map1d *)cal_21864,iVar3);
    uVar6 = (undefined2)iVar3;
   }
   DAT_ffff4cbc = uVar6;
  }
 }
 DAT_ffff4d46 = 0;
 DAT_ffff4cb8 = 0x7fff;
 DAT_ffff4d5c = 0;
 iVar3 = clamp((int)driver_load_request_value + (int)DAT_ffff582c,0,(int)cal_0ef88);
 DAT_ffff4cd8 = (short)iVar3;
 if (DAT_ffff71bd == '\0') {
  DAT_ffff4cda = idle_control_load_inf;
 }
 else {
  iVar3 = (int)DAT_ffff4d5a;
  iVar4 = (int)DAT_ffff4d52;
  if (cal_0f05e < iVar4) {
   if (iVar4 < cal_0f07a) {
    iVar10 = 1;
    if (cal_0f060 < iVar4) {
     iVar5 = 2;
     do {
      psVar9 = (short *)((int)&cal_0f060 + iVar5);
      iVar10 = iVar10 + 1;
      iVar5 = iVar5 + 2;
     } while (*psVar9 < iVar4);
    }
    iVar5 = lookup_1d(*(map1d **)(&DAT_000218b8 + iVar10 * 4),iVar3);
    iVar3 = lookup_1d((map1d *)(&cal_218bc)[iVar10],iVar3);
    iVar3 = interpolate((int)(&cal_0f05c)[iVar10],iVar5,(int)(&cal_0f05e)[iVar10],iVar3,iVar4);
    DAT_ffff4cda = (short)iVar3;
   }
   else {
    iVar3 = lookup_1d((map1d *)cal_218f4,iVar3);
    DAT_ffff4cda = (short)iVar3;
   }
  }
  else {
   iVar3 = lookup_1d((map1d *)cal_218bc,iVar3);
   DAT_ffff4cda = (short)iVar3;
  }
 }
 iVar3 = clamp_0_32767((int)DAT_ffff4cd8 - (int)DAT_ffff4cda);
 DAT_ffff4cdc = (short)iVar3;
 if (DAT_ffff71cc == '\0') {
  sVar7 = cal_0ebda;
 }
 else {
  sVar7 = cal_0ebd8;
 }
 DAT_ffff71cc = sVar7 <= vehicle_speed;
 if ((bool)DAT_ffff71cc) {
  DAT_ffff71cb = '\x01';
  iVar3 = lookup_1d(&map1d_0ea88,(int)engine_rpm);
  DAT_ffff4cf4 = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0ead0,(int)engine_rpm);
  DAT_ffff4cf6 = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0eb18,(int)coolant_temp_inf);
  DAT_ffff4cfc = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0eb60,(int)engine_rpm);
  map = &map1d_0eba8;
  DAT_ffff4cf8 = (short)iVar3;
 }
 else {
  DAT_ffff71cb = '\0';
  iVar3 = lookup_1d(&map1d_0eaac,(int)engine_rpm);
  DAT_ffff4cf4 = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0eaf4,(int)engine_rpm);
  DAT_ffff4cf6 = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0eb3c,(int)coolant_temp_inf);
  DAT_ffff4cfc = (short)iVar3;
  iVar3 = lookup_1d(&map1d_0eb84,(int)engine_rpm);
  DAT_ffff4cf8 = (short)iVar3;
  map = &map1d_0ebcc;
 }
 iVar3 = lookup_1d(map,(int)engine_rpm);
 DAT_ffff4cfa = (short)iVar3;
 uVar11 = (int)DAT_ffff4cfc * (int)DAT_ffff4cf4;
 if ((int)uVar11 < 0) {
  uVar11 = uVar11 + 0x3ff;
 }
 iVar3 = clamp_0_32767(((int)((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff) >> 2) +
            (int)DAT_ffff4cde);
 DAT_ffff4cf0 = (short)iVar3;
 uVar11 = (int)DAT_ffff4cfc * (int)DAT_ffff4cf6;
 if ((int)uVar11 < 0) {
  uVar11 = uVar11 + 0x3ff;
 }
 iVar3 = clamp_0_32767(((int)((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff) >> 2) +
            (int)DAT_ffff4cde);
 DAT_ffff4cf2 = (short)iVar3;
 iVar3 = lookup_1d(&map1d_0ea60,(int)DAT_ffff4cf0);
 iVar4 = lookup_1d(&map1d_0ea54,(int)DAT_ffff4cf0);
 iVar3 = iVar3 * (0x10000 - (uint)DAT_ffffa8b6) + iVar4 * (uint)DAT_ffffa8b6;
 if (iVar3 < 0) {
  iVar3 = iVar3 + 0xffff;
 }
 DAT_ffff4cfe = (short)((uint)iVar3 >> 0x10);
 iVar3 = lookup_1d(&map1d_0ea60,(int)DAT_ffff4cf2);
 iVar4 = lookup_1d(&map1d_0ea54,(int)DAT_ffff4cf2);
 iVar3 = iVar3 * (0x10000 - (uint)DAT_ffffa8b6) + iVar4 * (uint)DAT_ffffa8b6;
 if (iVar3 < 0) {
  iVar3 = iVar3 + 0xffff;
 }
 DAT_ffff4d00 = (short)((uint)iVar3 >> 0x10);
 iVar3 = clamp_0_32767((int)DAT_ffff4cfe - (int)idle_control_load_inf);
 DAT_ffff4cec = (short)iVar3;
 if ((int)DAT_ffff4cdc < (int)DAT_ffff4cea) {
  iVar3 = clamp_0_32767((int)DAT_ffff4d00 - (int)idle_control_load_inf);
  DAT_ffff4cee = (short)iVar3;
  iVar3 = (int)DAT_ffff4cee;
  if (DAT_ffff71cb == '\0' || DAT_ffff71ee == '\0') {
   if (DAT_ffff7c18 == 0) {
    if (iVar3 < DAT_ffff4cea) {
     iVar3 = (int)DAT_ffff4cec;
     DAT_ffff4ce8 = DAT_ffff4cf8;
    }
    else {
     DAT_ffff4ce8 = DAT_ffff4cfa;
    }
    uVar11 = DAT_ffff4ce8 * iVar3;
    if ((int)uVar11 < 0) {
     uVar11 = uVar11 + 0x3ff;
    }
    iVar3 = clamp((int)((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff) >> 2,
           (int)cal_0ea6c,0x7fff);
    DAT_ffff4ce6 = (short)iVar3;
    DAT_ffff7c18 = cal_0ea6e;
    iVar3 = clamp_0_32767((int)DAT_ffff4cea - (int)DAT_ffff4ce6);
    DAT_ffff4cea = (short)iVar3;
   }
  }
  else {
   DAT_ffff7c18 = 0;
   DAT_ffff4cea = 0;
  }
 }
 else {
  DAT_ffff7c18 = 0;
  iVar3 = min_s((int)DAT_ffff4cdc,(int)DAT_ffff4cec);
  DAT_ffff4cea = (short)iVar3;
 }
 DAT_ffff4d4e = DAT_ffff4cea;
 if (DAT_ffff4cea <= DAT_ffff4cdc) {
  DAT_ffff4d4e = DAT_ffff4cdc;
 }
 if (DAT_ffff6f50 == '\0') {
  uVar11 = lowpass_u16(DAT_ffff4d18,(ushort *)&DAT_ffff4d1c,DAT_ffff48ae,cal_0ec3e);
  DAT_ffff4d18 = (ushort)uVar11;
  if (DAT_ffff71d0 < cal_0ebe4) {
   DAT_ffff71d0 = DAT_ffff71d0 + 1;
  }
  else {
   DAT_ffff71d0 = 0;
   iVar3 = sat_s16((uVar11 & 0xffff) - (uint)DAT_ffff4d1a);
   DAT_ffff4d0c = (short)iVar3;
   iVar3 = sat_s16((uint)DAT_ffff4d18 - (uint)(ushort)cal_0ec40);
   DAT_ffff4d0e = (short)iVar3;
   DAT_ffff4d1a = DAT_ffff4d18;
   if (((DAT_ffff71cf == '\0') && (vehicle_speed < cal_0ebe6)) ||
     ((DAT_ffff71cf != '\0' && (vehicle_speed <= cal_0ebe8)))) {
    DAT_ffff71cf = '\0';
    DAT_ffff4d12 = 0;
    DAT_ffff4d08 = cal_0ef88;
    DAT_ffff71ce = 0;
   }
   else {
    DAT_ffff71cf = '\x01';
    iVar3 = lookup_1d(&map1d_0ec44,(int)engine_rpm);
    DAT_ffff4d0a = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0ec68,(int)DAT_ffff4d0e);
    DAT_ffff4d16 = (short)iVar3;
    iVar3 = lookup_1d(&map1d_0ec5c,(int)DAT_ffff4d0e);
    DAT_ffff4d14 = (short)iVar3;
    iVar3 = clamp((int)DAT_ffff4d12 + (int)DAT_ffff4d14,(int)cal_0ec0c,(int)cal_0ec0a);
    iVar4 = lookup_1d(&map1d_0ec50,(int)DAT_ffff4d0c);
    DAT_ffff4d10 = (short)iVar4;
    iVar4 = (int)DAT_ffff4d0a + (int)DAT_ffff4d16 + iVar3 + (int)DAT_ffff4d10;
    if (iVar4 < DAT_ffff4d4e) {
     DAT_ffff4d12 = (short)iVar3;
     iVar3 = clamp_0_32767(iVar4);
     DAT_ffff4d08 = (short)iVar3;
     DAT_ffff71ce = 1;
    }
    else {
     DAT_ffff4d08 = cal_0ef88;
     DAT_ffff71ce = 0;
    }
   }
  }
 }
 else {
  DAT_ffff71cf = '\0';
  DAT_ffff4d12 = 0;
  DAT_ffff4d08 = cal_0ef88;
  DAT_ffff71ce = 0;
 }
 bVar2 = false;
 if (DAT_ffff720a == '\0') {
  if (DAT_ffff71cd == '\0') {
   iVar3 = min_s((int)cal_0ebde + (int)DAT_ffff4d06,(int)cal_0ef88);
   DAT_ffff4d06 = (short)iVar3;
  }
  else if (DAT_ffff70ca == '\0') {
   DAT_ffff71cd = '\0';
  }
  else {
   bVar2 = true;
  }
 }
 else {
  DAT_ffff71cd = '\x01';
  bVar2 = true;
 }
 if (bVar2) {
  if (DAT_ffff4d02 == 0) {
   DAT_ffff4d02 = cal_0ebdc;
   uVar11 = (uint)(ushort)cal_0ebe2 * (int)DAT_ffff4d44;
   if ((int)uVar11 < 0) {
    uVar11 = uVar11 + 0x7fff;
   }
   uVar1 = (uVar11 & 0x7fffffff) >> 0xf;
   if ((int)cal_0ebe0 < (int)((uint)((uVar11 & 0x80000000) != 0) * -0x10000 | uVar1)) {
    DAT_ffff4d06 = (short)uVar1;
   }
   else {
    DAT_ffff4d06 = 0;
   }
  }
  else {
   DAT_ffff4d02 = DAT_ffff4d02 + -1;
  }
 }
 if (DAT_ffff4d08 < DAT_ffff4d06) {
  DAT_ffff4d04 = DAT_ffff4d08;
 }
 else {
  DAT_ffff4d04 = DAT_ffff4d06;
 }
 sVar7 = 0;
 if ((DAT_ffff6ddc & DAT_ffff71c0 & DAT_ffff71bf == '\0') == 0) {
  iVar3 = min_s((int)DAT_ffff4d4e,(int)DAT_ffff4d04);
  sVar7 = (short)iVar3;
 }
 bVar2 = false;
 if ((DAT_ffff6de5 == '\0' & DAT_ffff71c1 & DAT_ffff6e3c == '\0') == 0) {
  if ((int)DAT_ffff4d4a == (int)cal_0f054) {
   DAT_ffff4d48 = cal_0f056;
   DAT_ffff71d6 = 0;
   bVar2 = true;
  }
  else if (DAT_ffff4d48 == 0) {
   iStack_3c = (int)DAT_ffff4d4a - (int)cal_0f058;
   DAT_ffff4d48 = cal_0f056;
  }
  else {
   DAT_ffff4d48 = DAT_ffff4d48 + -1;
   bVar2 = true;
  }
 }
 else {
  iStack_3c = (int)DAT_ffff4698 + (int)cal_0f05a;
  DAT_ffff71d6 = 1;
  DAT_ffff4d48 = cal_0f056;
 }
 DAT_ffff4d44 = sVar7;
 if (!bVar2) {
  iVar3 = clamp(iStack_3c,(int)cal_0f054,(int)cal_0f05c);
  DAT_ffff4d4a = (short)iVar3;
 }
 if (DAT_ffff71d3 == '\0') {
  sVar7 = cal_0ef8e;
 }
 else {
  sVar7 = cal_0ef90;
 }
 DAT_ffff71d3 = sVar7 < vehicle_speed;
 sVar7 = cal_0ef8a;
 if (DAT_ffff71d4 != '\0') {
  sVar7 = cal_0ef8c;
 }
 DAT_ffff71d4 = sVar7 <= engine_rpm;
 if (((DAT_ffff71d5 != '\0' || DAT_ffff70d4 != '\0') ||
   (((DAT_ffff6fed == '\0' && ((bool)DAT_ffff71d3)) || ((bool)DAT_ffff71d4)))) ||
   (DAT_ffff4d22 == 0)) {
  DAT_ffff4d3a = 0x7fff;
 }
 else {
  iVar3 = lookup_1d(&map1d_0f01c,(int)engine_rpm);
  DAT_ffff4d3c = (short)iVar3;
  iVar3 = lookup_2d(&map2d_0f040,(int)engine_rpm,(int)baro_pressure_inf);
  DAT_ffff4d40 = (ushort)iVar3;
  iVar3 = lookup_1d(&map1d_0f034,(int)coolant_temp_inf);
  DAT_ffff4d42 = (ushort)iVar3;
  uVar11 = lookup_1d(&map1d_0f028,(uint)DAT_ffffa8c8);
  DAT_ffff4d3e = (undefined2)uVar11;
  iVar3 = mul_div_s32((int)DAT_ffff4d3c * (uint)DAT_ffff4d40,
            (uVar11 & 0xffff) * (uint)DAT_ffff4d42 >> 2,0x40000000);
  if (idle_control_load_inf < iVar3) {
   iVar3 = clamp_0_32767(iVar3);
   DAT_ffff4d3a = (short)iVar3;
  }
  else {
   DAT_ffff4d3a = 0x7fff;
  }
 }
 iVar3 = (int)DAT_ffff4d3a;
 if ((int)DAT_ffff55c4 <= (int)DAT_ffff4d3a) {
  iVar3 = (int)DAT_ffff55c4;
 }
 if (cal_0ef88 < iVar3) {
  iVar3 = (int)cal_0ef88;
 }
 iVar3 = max_s(iVar3,(int)DAT_ffff4d4a);
 DAT_ffff4d38 = (short)iVar3;
 iVar3 = mul_div_s32((int)baro_pressure_inf,(int)&PTR_DAT_00008000,(int)cal_10f2c);
 if (DAT_ffff5732 + 0xaac == 0) {
  iVar4 = 0x5d30000;
 }
 else {
  iVar4 = 0x5d30000 / (DAT_ffff5732 + 0xaac);
 }
 iVar3 = mul_div_s32(iVar3,iVar4,(int)&PTR_DAT_00008000);
 uVar11 = sat_u16(iVar3);
 DAT_ffff4d36 = (undefined2)uVar11;
 iVar3 = clamp((int)DAT_ffff4d44 + (int)idle_control_load_inf,(int)DAT_ffff4d4a,(int)DAT_ffff4d38);
 DAT_ffff4d4c = (short)iVar3;
 DAT_ffff71d7 = (int)DAT_ffff4d4c == (int)DAT_ffff4d4a;
 if (fuel_cut_transition == 4) {
  DAT_ffff71d2 = '\x01';
  DAT_ffff4d2c = 0;
  iVar3 = (int)idle_control_load_inf;
 }
 else if (DAT_ffff7153 == '\0') {
  if (DAT_ffff7904 == '\0') {
   iVar3 = (int)DAT_ffff4d4c;
   if (DAT_ffff71d2 != '\0') {
    iVar3 = lookup_1d(&map1d_0ef70,(int)pedal_or_cruise_load_value);
    DAT_ffff4d2e = (short)iVar3;
    uVar11 = lookup_1d(&map1d_0ef7c,(int)DAT_ffff4d2c);
    DAT_ffff4d34 = (undefined2)uVar11;
    uVar11 = (int)DAT_ffff4d2e * (uVar11 & 0xffff);
    if ((int)uVar11 < 0) {
     uVar11 = uVar11 + 0xff;
    }
    iVar3 = clamp_0_32767((int)(char)(uVar11 >> 0x18) << 0x10 | uVar11 >> 8 & 0xffff);
    DAT_ffff4d30 = (short)iVar3;
    iVar3 = (int)DAT_ffff4d32 + (int)DAT_ffff4d30;
    if ((int)DAT_ffff4d4c <= (int)DAT_ffff4d32 + (int)DAT_ffff4d30) {
     DAT_ffff71d2 = '\0';
     iVar3 = (int)DAT_ffff4d4c;
    }
   }
  }
  else {
   if (DAT_ffff4d2c < 0x7fff) {
    DAT_ffff4d2c = DAT_ffff4d2c + 1;
   }
   iVar3 = (int)idle_control_load_inf;
  }
 }
 else {
  DAT_ffff4d2c = 0;
  iVar3 = (int)idle_control_load_inf;
 }
 if (DAT_ffff71bf == '\0') {
  iVar3 = clamp(iVar3,(int)DAT_ffff4d4a,(int)DAT_ffff4d38);
  DAT_ffff4d32 = (short)iVar3;
 }
 else {
  DAT_ffff4d32 = cal_0ef4e;
 }
 return;
}

/* ---- pedal_load_scale at 0x5ab84, called by: pedal_or_cruise_load */
/* [verified]  */

void pedal_load_scale(void)

{
 int iVar1;
 int lo;
 
 DAT_ffff4cca = pedal_load;
 if (DAT_ffff71c0 == '\0') {
  if (DAT_ffff6d65 == '\0') {
   if (DAT_ffff71c7 == '\0') {
    DAT_ffff4ccc = vehicle_speed;
    DAT_ffff7c14 = cal_0e780;
    DAT_ffff71c7 = '\x01';
   }
   else if (DAT_ffff7c14 == 0) {
    iVar1 = (int)DAT_ffff4ccc;
    lo = (int)vehicle_speed;
    if (lo < iVar1) {
     iVar1 = clamp(iVar1 - cal_0e5a4,lo,0x7fff);
     DAT_ffff4ccc = (short)iVar1;
    }
    else {
     iVar1 = min_s(iVar1 + cal_0e5a6,lo);
     DAT_ffff4ccc = (short)iVar1;
    }
    DAT_ffff7c14 = cal_0e780;
   }
   DAT_ffff4cc6 = engine_rpm;
   pedal_to_load_maps();
   iVar1 = lookup_2d((map2d *)&map_pedal_to_load,(int)DAT_ffff4cce,(int)DAT_ffff4cc6);
   pedal_load = (short)iVar1;
  }
  else {
   iVar1 = lookup_1d(&map1d_0e7d4,(int)pedal_torque_path);
   pedal_load = (short)iVar1;
  }
 }
 else {
  DAT_ffff4ccc = cal_0e782;
  DAT_ffff4cc6 = cal_0e5a8;
  pedal_to_load_maps();
  iVar1 = lookup_2d((map2d *)&map_pedal_to_load,(int)DAT_ffff4cce,(int)DAT_ffff4cc6);
  pedal_load = (short)iVar1;
 }
 return;
}

/* ---- pedal_to_load_maps at 0x5ac46, called by: pedal_load_scale */
/* [verified] two pedal maps indexed by pedal and speed */

void pedal_to_load_maps(void)

{
 int iVar1;
 uint uVar2;
 undefined *x;
 char cVar3;
 uint uVar4;
 
 iVar1 = lookup_2d(&map_pedal_a,(int)pedal_torque_path,(int)DAT_ffff4ccc);
 DAT_ffff4cd0 = (short)iVar1;
 iVar1 = lookup_2d(&map_pedal_b,(int)pedal_torque_path,(int)DAT_ffff4ccc);
 DAT_ffff4cd2 = (short)iVar1;
 cVar3 = DAT_ffff71c8;
 if (DAT_ffff7758 == '\0') {
  if (DAT_ffff7759 == '\0') {
   if (DAT_ffff71c8 == '\0') {
    DAT_ffff4cce = DAT_ffff4cd0;
    DAT_ffff4cd4 = 0x8000;
    return;
   }
  }
  else {
   cVar3 = '\x02';
  }
  x = (undefined *)((uint)DAT_ffff4cd4 + (uint)(ushort)cal_0e8f8);
  if ((undefined *)0x7fff < x) {
   cVar3 = '\0';
  }
 }
 else {
  if (DAT_ffff7759 == '\0') {
   cVar3 = '\x01';
  }
  else if (DAT_ffff71c8 == '\0') {
   DAT_ffff4cce = DAT_ffff4cd2;
   DAT_ffff4cd4 = 0;
   return;
  }
  x = (undefined *)((uint)DAT_ffff4cd4 - (uint)(ushort)cal_0e8fa);
  if ((int)x < 1) {
   cVar3 = '\0';
  }
 }
 uVar2 = clamp((int)x,0,(int)&PTR_DAT_00008000);
 DAT_ffff4cd4 = (ushort)uVar2;
 uVar4 = (int)DAT_ffff4cd2 * ((int)&PTR_DAT_00008000 - (uVar2 & 0xffff));
 if ((int)uVar4 < 0) {
  uVar4 = uVar4 + 0x7fff;
 }
 uVar2 = (int)DAT_ffff4cd0 * (uVar2 & 0xffff);
 if ((int)uVar2 < 0) {
  uVar2 = uVar2 + 0x7fff;
 }
 iVar1 = clamp_0_32767(((uint)((uVar4 & 0x80000000) != 0) * -0x10000 | (uVar4 & 0x7fffffff) >> 0xf)
            + ((uint)((uVar2 & 0x80000000) != 0) * -0x10000 |
             (uVar2 & 0x7fffffff) >> 0xf));
 DAT_ffff4cce = (short)iVar1;
 DAT_ffff71c8 = cVar3;
 return;
}

/* ---- driver_load_request at 0x5aeda, called by: pedal_or_cruise_load */
/* [verified] writes FFFF4D1E, blend with the idle-control load */

void driver_load_request(void)

{
 int iVar1;
 int iVar2;
 char cVar3;
 
 DAT_ffff4d24 = DAT_ffff4d22;
 if (DAT_ffff7758 == '\0') {
  DAT_ffff4d28 = cal_0ef88;
 }
 else {
  iVar1 = lookup_2d(&map2d_0ef30,(int)pedal_or_cruise_load_value,(int)engine_rpm);
  DAT_ffff4d28 = (short)iVar1;
 }
 if (DAT_ffff7758 == DAT_ffff7759) {
  cVar3 = DAT_ffff71d1;
  if (DAT_ffff71d1 == '\0') {
   DAT_ffff4d2a = DAT_ffff4d28;
   goto LAB_0005af7c;
  }
 }
 else {
  cVar3 = '\x01';
 }
 iVar2 = (int)DAT_ffff4d28;
 iVar1 = (int)DAT_ffff4d2a;
 if (iVar2 < iVar1) {
  if (iVar1 - cal_0ed2c <= iVar2) {
   cVar3 = '\0';
  }
  iVar1 = max_s(iVar1 - cal_0ed2c,iVar2);
  DAT_ffff4d2a = (short)iVar1;
 }
 else if (iVar1 + cal_0ed2e < iVar2) {
  DAT_ffff4d2a = (short)(iVar1 + cal_0ed2e);
 }
 else {
  cVar3 = '\0';
  DAT_ffff4d2a = DAT_ffff4d28;
 }
LAB_0005af7c:
 DAT_ffff71d1 = cVar3;
 iVar1 = min_s((int)pedal_or_cruise_load_value,(int)DAT_ffff4d2a);
 DAT_ffff4d26 = (short)iVar1;
 iVar1 = lookup_2d(&map2d_0ed18,(int)(short)iVar1,(int)idle_control_load_inf);
 if (DAT_ffff71c0 != '\0') {
  iVar2 = lookup_1d(&map1d_0ed0c,(int)vehicle_speed);
  DAT_ffff4d20 = (short)iVar2;
  iVar1 = min_s(iVar1,(int)(short)iVar2);
 }
 driver_load_request_value = (short)iVar1;
 iVar1 = clamp_0_32767((int)driver_load_request_value - (int)idle_control_load_inf);
 DAT_ffff4d22 = (short)iVar1;
 return;
}

/* ---- ican_task at 0x4cf02, called by: nothing found */
/* [verified] I-CAN receive/transmit task */

void ican_task(void)

{
 bool bVar1;
 byte bVar2;
 char cVar4;
 int iVar3;
 byte *pbVar5;
 int iVar6;
 uint uVar7;
 byte local_b4 [4];
 byte local_b0 [14];
 byte abStack_a2 [2];
 byte local_a0 [8];
 byte local_98 [30];
 byte abStack_7a [2];
 byte local_78 [8];
 undefined1 auStack_70 [4];
 char cStack_6c;
 undefined1 auStack_68 [4];
 char cStack_64;
 undefined1 auStack_60 [6];
 char cStack_5a;
 int iStack_58;
 uint uStack_54;
 byte bStack_3c;
 byte bStack_38;
 byte bStack_34;
 byte bStack_30;
 
 FUN_00044886();
 FUN_00044972();
 FUN_000459ae();
 FUN_000463a6();
 FUN_00048662();
 FUN_00048b7a();
 FUN_00050282();
 FUN_000431ec();
 thunk_FUN_0003d850();
 FUN_00048a24();
 FUN_00048a02();
 bVar1 = false;
 if (DAT_ffff702f == '\0') {
  if (DAT_ffff78ae != '\0') {
   FUN_0003f58e();
   goto LAB_0004cf92;
  }
  DAT_ffff7e54 = cal_0ab58;
  DAT_ffff7b58 = cal_0ab5a;
  DAT_ffff7b5a = cal_0ab5a;
  DAT_ffff6db1 = '\x01';
 }
 else {
LAB_0004cf92:
  bVar1 = true;
 }
 if (bVar1) {
  if ((DAT_ffff7ad5 == '\0') && (cal_0ab5c < DAT_ffff4980)) {
   if (DAT_ffff7e54 != 0) {
    DAT_ffff7b58 = cal_0ab5a;
    DAT_ffff7b5a = cal_0ab5a;
    DAT_ffff6db1 = '\x01';
   }
  }
  else {
   DAT_ffff7e54 = cal_0ab58;
   DAT_ffff7b58 = cal_0ab5a;
   DAT_ffff7b5a = cal_0ab5a;
   DAT_ffff6db1 = '\x01';
  }
 }
 if (((DAT_ffff48c4 & 0xf000) == 0) || (DAT_ffff6f63 = 0, DAT_ffff6dae != '\0')) {
  DAT_ffff6f63 = 1;
 }
 if ((DAT_ffff48c4 & 0xf000) == 0x2000) {
  FUN_0003e7e4();
  FUN_0003ec30();
  FUN_0003f40a();
  if (DAT_ffff6db1 != '\0') {
   uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
   DAT_ffff7e56 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
  }
  if (cvt_can_fault_latch == 0) {
   if (DAT_ffff7e56 == 0) {
    DAT_ffff6db7 = 1;
   }
  }
  else {
   DAT_ffff6db4 = 1;
   DAT_ffff6db7 = 0;
   uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
   DAT_ffff7e56 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
  }
 }
 DAT_ffff6f64 = DAT_ffff6dae;
 FUN_0003e61e();
 FUN_0003ea16();
 FUN_0003eeb8();
 FUN_0003f08c();
 if (DAT_ffff6f64 == '\0' && mcm_can_fault_latch == 0) {
  if (DAT_ffff7e54 != 0) {
   DAT_ffff7b4a = cal_09dec;
   DAT_ffff6d88 = cal_09deb;
  }
  cVar4 = can_mailbox_read(0x231,7,auStack_60);
  if (cVar4 == '\0') {
   cVar4 = can_rx_check(0x231,7,auStack_60);
   if ((cVar4 == '\0') || ((int)DAT_ffff6d89 == ((int)cStack_5a & 0x30U) >> 4)) {
    if (0 < DAT_ffff6d88) {
     DAT_ffff6d88 = DAT_ffff6d88 + -1;
    }
    if (DAT_ffff6d88 != 0) goto LAB_0004d1ee;
    mcm_can_fault_latch = 1;
    DAT_ffff6d81 = 1;
    rx_231_decode(0,auStack_60);
   }
   else {
    DAT_ffff6d88 = cal_09deb;
    DAT_ffff7b4a = cal_09dec;
    DAT_ffff7b48 = cal_0ab50;
    DAT_ffff6d81 = 0;
    rx_231_decode(1,auStack_60);
   }
  }
  else if (DAT_ffff7b4a == 0) {
   mcm_can_fault_latch = 1;
   DAT_ffff6d81 = 1;
   rx_231_decode(0,auStack_60);
  }
  else {
LAB_0004d1ee:
   if (DAT_ffff7b48 == 0) {
    DAT_ffff6d81 = 1;
    rx_231_decode(0,auStack_60);
   }
  }
 }
 else {
  DAT_ffff6d81 = 1;
  rx_231_decode(0,auStack_60);
 }
 if (DAT_ffff6f64 == '\0' && mcm_can_fault_latch == 0) {
  if (DAT_ffff7e54 != 0) {
   DAT_ffff7b4e = cal_09dec;
   DAT_ffff6d8b = cal_09deb;
  }
  cVar4 = can_mailbox_read(0x261,5,auStack_68);
  if (cVar4 == '\0') {
   cVar4 = can_rx_check(0x261,5,auStack_68);
   if ((cVar4 == '\0') || ((int)DAT_ffff6d8c == ((int)cStack_64 & 0x30U) >> 4)) {
    if (0 < DAT_ffff6d8b) {
     DAT_ffff6d8b = DAT_ffff6d8b + -1;
    }
    if (DAT_ffff6d8b != 0) goto LAB_0004d2c8;
    mcm_can_fault_latch = 1;
    DAT_ffff6d8a = 1;
    rx_261_decode(0,auStack_68);
   }
   else {
    DAT_ffff6d8b = cal_09deb;
    DAT_ffff7b4e = cal_09dec;
    DAT_ffff7b4c = cal_0ab52;
    DAT_ffff6d8a = 0;
    rx_261_decode(1,auStack_68);
   }
  }
  else if (DAT_ffff7b4e == 0) {
   mcm_can_fault_latch = 1;
   DAT_ffff6d8a = 1;
   rx_261_decode(0,auStack_68);
  }
  else {
LAB_0004d2c8:
   if (DAT_ffff7b4c == 0) {
    DAT_ffff6d8a = 1;
    rx_261_decode(0,auStack_68);
   }
  }
 }
 else {
  DAT_ffff6d8a = 1;
  rx_261_decode(0,auStack_68);
 }
 if (DAT_ffff6f64 != '\0' || mcm_can_fault_latch != 0) {
  DAT_ffff6d8d = 1;
  rx_307_decode(0,auStack_70);
  goto LAB_0004d42e;
 }
 if (DAT_ffff7e54 != 0) {
  DAT_ffff7b52 = cal_09dec;
  DAT_ffff6d8f = cal_09deb;
 }
 cVar4 = can_mailbox_read(0x307,5,auStack_70);
 if (cVar4 == '\0') {
  cVar4 = can_rx_check(0x307,5,auStack_70);
  if ((cVar4 != '\0') && ((int)DAT_ffff6d90 != ((int)cStack_6c & 0x30U) >> 4)) {
   DAT_ffff6d8f = cal_09deb;
   DAT_ffff7b52 = cal_09dec;
   DAT_ffff7b50 = cal_0ab54;
   DAT_ffff6d8d = 0;
   rx_307_decode(1,auStack_70);
   goto LAB_0004d42e;
  }
  if (0 < DAT_ffff6d8f) {
   DAT_ffff6d8f = DAT_ffff6d8f + -1;
  }
  if (DAT_ffff6d8f == 0) {
   mcm_can_fault_latch = 1;
   DAT_ffff6d8d = 1;
   rx_307_decode(0,auStack_70);
   goto LAB_0004d42e;
  }
 }
 else if (DAT_ffff7b52 == 0) {
  mcm_can_fault_latch = 1;
  DAT_ffff6d8d = 1;
  rx_307_decode(0,auStack_70);
  goto LAB_0004d42e;
 }
 if (DAT_ffff7b50 == 0) {
  DAT_ffff6d8d = 1;
  rx_307_decode(0,auStack_70);
 }
LAB_0004d42e:
 if (DAT_ffff6db1 != '\0') {
  uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
  DAT_ffff7e52 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
 }
 if (mcm_can_fault_latch == 0) {
  if (DAT_ffff7e52 == 0) {
   DAT_ffff6d9d = 1;
  }
 }
 else {
  DAT_ffff6d98 = 1;
  DAT_ffff6d9d = 0;
  uVar7 = (int)cal_09dec / 10 + ((int)cal_09dec >> 0x1f);
  DAT_ffff7e52 = (short)uVar7 + (ushort)((uVar7 & 0x80000000) != 0);
  DAT_ffff6d9b = 1;
  DAT_ffff6d99 = 1;
 }
 if (DAT_ffff6dae == '\0') {
  if (DAT_ffff6bc7 == '\0') {
   DAT_ffff7b58 = cal_0ab5a;
   if (DAT_ffff7b5a == 0) {
    DAT_ffff6db0 = 1;
   }
  }
  else {
   DAT_ffff7b5a = cal_0ab5a;
   if (DAT_ffff7b58 == 0) {
    DAT_ffff6dae = '\x01';
    DAT_ffff6db0 = 0;
    DAT_ffff6dad = 1;
   }
  }
 }
 else {
  DAT_ffff7b58 = cal_0ab5a;
  DAT_ffff7b5a = cal_0ab5a;
 }
 DAT_ffff6db1 = '\0';
 FUN_00037e02();
 FUN_0008a84a();
 ima_manager();
 task_803e6_inf();
 if ((DAT_ffff48c4 & 0xf000) == 0x2000) {
  FUN_0003adc4();
 }
 FUN_0004194c();
 FUN_0004167e();
 FUN_00041848();
 FUN_000414e6();
 FUN_0004193a();
 if (((DAT_ffff6fd0 != '\0') && (DAT_ffff6fd0 != '\0')) && (DAT_ffff7ba6 == 0)) {
  DAT_ffff7ba6 = cal_0ae66;
  if (DAT_ffff4c66 == 0) {
   DAT_ffff4810 = 0;
   DAT_ffff4812 = 0;
  }
  else {
   iStack_58 = (int)DAT_ffff4810;
   if (iStack_58 == 0) {
    iStack_58 = (int)cal_0ae58;
   }
   DAT_ffff480c = DAT_ffff4c66 - DAT_ffff4802;
   uVar7 = (int)DAT_ffff480c * (uint)(ushort)cal_0ae68;
   if ((int)uVar7 < 0) {
    uVar7 = uVar7 + 0xff;
   }
   iVar3 = sat_s16((int)(char)(uVar7 >> 0x18) << 0x10 | uVar7 >> 8 & 0xffff);
   DAT_ffff480e = (short)iVar3;
   uVar7 = (int)DAT_ffff480c * (uint)(ushort)cal_0ae6a;
   if ((int)uVar7 < 0) {
    uVar7 = uVar7 + 0xff;
   }
   iVar3 = clamp_0_32767(((int)(char)(uVar7 >> 0x18) << 0x10 | uVar7 >> 8 & 0xffff) + iStack_58);
   DAT_ffff4810 = (short)iVar3;
   iVar3 = (int)DAT_ffff4810;
   if (cal_0ae5a < iVar3) {
    DAT_ffff4810 = cal_0ae5a;
    DAT_ffff4812 = cal_0ae5a;
   }
   else if (iVar3 < cal_0ae5c) {
    DAT_ffff4810 = cal_0ae5c;
    DAT_ffff4812 = cal_0ae5c;
   }
   else {
    iVar3 = clamp_0_32767(DAT_ffff480e + iVar3);
    DAT_ffff4812 = (short)iVar3;
    if (DAT_ffff4812 < cal_0ae5a) {
     if (DAT_ffff4812 <= cal_0ae5c) {
      DAT_ffff4812 = cal_0ae5c;
     }
    }
    else {
     DAT_ffff4812 = cal_0ae5a;
    }
   }
  }
  iVar3 = lookup_1d(&map1d_0ae6c,(int)DAT_ffff4980);
  DAT_ffff4814 = (short)iVar3;
  iVar3 = (int)DAT_ffff4814 * (int)DAT_ffff4812;
  if (iVar3 < 0) {
   iVar3 = iVar3 + 0x7f;
  }
  iVar3 = clamp((int)((ulonglong)((longlong)iVar3 * 0x2000000) >> 0x20),0,20000);
  DAT_ffff4816 = (undefined2)iVar3;
 }
 if (DAT_ffff6fe2 != '\0') {
  if (DAT_ffff719f == '\0') {
   DAT_ffff6c32 = '\0';
   DAT_ffff456e = 0;
   DAT_ffff6c34 = 0;
  }
  else {
   if (DAT_ffff6c2f != '\0') {
    DAT_ffff6c2f = '\0';
    iVar3 = min_s((int)DAT_ffff4c84,20000);
    DAT_ffff4572 = (short)iVar3;
   }
   if (DAT_ffff6c2d != '\0') {
    DAT_ffff6c2d = '\0';
    if (DAT_ffff4572 < cal_0a5e6) {
     if ((int)DAT_ffff6c32 < (int)cal_0a5fc) {
      if (DAT_ffff6c32 < 0x7f) {
       DAT_ffff6c32 = DAT_ffff6c32 + '\x01';
      }
     }
     else {
      DAT_ffff4572 = cal_0a5e6;
      DAT_ffff6c32 = '\0';
     }
    }
    else {
     DAT_ffff6c32 = '\0';
    }
   }
   DAT_ffff456e = DAT_ffff4572;
   if (DAT_ffff4572 == 0) {
    DAT_ffff6c34 = 0;
   }
   else {
    DAT_ffff6c34 = 1;
   }
  }
 }
 DAT_ffff700c = DAT_ffff6c34 | DAT_ffff6c06;
 FUN_000440a6();
 uStack_54 = mul_div_u32(DAT_ffff29ac,10,0x10000);
 DAT_ffff47e4 = (undefined2)uStack_54;
 FUN_0003aff0();
 FUN_00039cae();
 FUN_0003c8a8();
 DAT_ffff6e61 = 1;
 if (((((int)DAT_ffff2f50 & 0x80U) != 0x80) && (((int)DAT_ffff2f51 & 0x80U) != 0x80)) &&
   (((int)DAT_ffff2f52 & 0x80U) != 0x80)) {
  DAT_ffff6e61 = 0;
 }
 DAT_ffff6e62 = 1;
 if (((((int)DAT_ffff2eba & 0x80U) != 0x80) && (((int)DAT_ffff2ebb & 0x80U) != 0x80)) &&
   ((((int)DAT_ffff2ebc & 0x80U) != 0x80 &&
   (((((int)DAT_ffff2ebd & 0x80U) != 0x80 && (((int)DAT_ffff2f5c & 0x80U) != 0x80)) &&
    (((int)DAT_ffff2f5b & 0x80U) != 0x80)))))) {
  DAT_ffff6e62 = 0;
 }
 pbVar5 = local_78;
 iVar3 = 4;
 do {
  iVar3 = iVar3 + -1;
  *pbVar5 = 0;
  pbVar5[1] = 0;
  pbVar5 = pbVar5 + 2;
 } while (iVar3 != 0);
 local_78[0] = ima_mode;
 DAT_ffff6d9e = DAT_ffff6d9e + 1 & 3;
 split_u16(torque_request_115,local_78 + 2);
 pack_bits8(0,DAT_ffff7740,DAT_ffff6b5a,DAT_ffff781d,DAT_ffff7947,DAT_ffff6bb5,DAT_ffff7959,
       DAT_ffff793a);
 can_checksum(0x115,8,local_78);
 FUN_00039544(0x115,8,local_78);
 iVar3 = 4;
 pbVar5 = local_98 + 0x18;
 do {
  iVar3 = iVar3 + -1;
  *pbVar5 = 0;
  pbVar5[1] = 0;
  pbVar5 = pbVar5 + 2;
 } while (iVar3 != 0);
 bVar2 = (byte)(DAT_ffff6da3 + 1);
 if ((int)(DAT_ffff6da3 + 1) < 0) {
  DAT_ffff6da3 = ~(~bVar2 + 1 & 3) + 1;
 }
 else {
  DAT_ffff6da3 = bVar2 & 3;
 }
 split_u16(engine_rpm,local_98 + 0x19);
 pack_bits8(DAT_ffff7123,DAT_ffff76b8,DAT_ffff74ca,DAT_ffff74c9,0,0,DAT_ffff6c99,fuel_cut_reported)
 ;
 pack_bits8(DAT_ffff775e,DAT_ffff6e8c,DAT_ffffb048,DAT_ffff6e0e,DAT_ffff70d4,DAT_ffff71be,
       DAT_ffff6e9c,0);
 split_u16(DAT_ffff5a9a,abStack_7a);
 can_checksum(0x17d,8,local_98 + 0x18);
 FUN_00039544(0x17d,8,local_98 + 0x18);
 if (DAT_ffff6da7 < '\t') {
  DAT_ffff6da7 = DAT_ffff6da7 + '\x01';
 }
 else {
  DAT_ffff6da7 = '\0';
  iVar3 = 0;
  do {
   iVar6 = iVar3 + 2;
   local_98[iVar3 + 0x10] = 0;
   local_98[iVar3 + 0x11] = 0;
   iVar3 = iVar6;
  } while (iVar6 < 8);
  DAT_ffff6da8 = DAT_ffff6da8 + 1 & 3;
  iVar3 = (int)DAT_ffff44c8;
  if (iVar3 < 0) {
   iVar3 = iVar3 + 0xf;
  }
  sat_u8(iVar3 >> 4);
  can_checksum(0x318,7,local_98 + 0x10);
  FUN_00039544(0x318,7,local_98 + 0x10);
 }
 if ((DAT_ffff48c4 & 0xf000) == 0x2000) {
  iVar3 = 0;
  do {
   iVar6 = iVar3 + 2;
   local_98[iVar3 + 8] = 0;
   local_98[iVar3 + 9] = 0;
   iVar3 = iVar6;
  } while (iVar6 < 8);
  bVar2 = (byte)((char)DAT_ffff6d9f + 1);
  if ((char)DAT_ffff6d9f + 1 < 0) {
   DAT_ffff6d9f = ~(~bVar2 + 1 & 3) + 1;
  }
  else {
   DAT_ffff6d9f = bVar2 & 3;
  }
  split_u16(DAT_ffff58ac,local_98 + 9);
  split_u16(total_torque_demand_raw,local_98 + 0xb);
  iVar3 = (int)app_b_raw;
  if (iVar3 < 0) {
   iVar3 = iVar3 + 3;
  }
  sat_u8(iVar3 >> 2);
  can_checksum(0x12f,8,local_98 + 8);
  FUN_00039544(0x12f,8,local_98 + 8);
  iVar3 = 0;
  do {
   iVar6 = iVar3 + 2;
   local_98[iVar3] = 0;
   local_98[iVar3 + 1] = 0;
   iVar3 = iVar6;
  } while (iVar6 < 8);
  bVar2 = (byte)((char)DAT_ffff6da0 + 1);
  if ((char)DAT_ffff6da0 + 1 < 0) {
   DAT_ffff6da0 = ~(~bVar2 + 1 & 3) + 1;
  }
  else {
   DAT_ffff6da0 = bVar2 & 3;
  }
  pack_bits8(0,0,0,0,0,0,DAT_ffff7940,0);
  split_u16(DAT_ffff5168,local_98 + 4);
  split_u16(DAT_ffff4f7a,local_98 + 6);
  can_checksum(0x14b,8,local_98);
  FUN_00039544(0x14b,8,local_98);
  iVar3 = 0;
  do {
   iVar6 = iVar3 + 2;
   local_a0[iVar3] = 0;
   local_a0[iVar3 + 1] = 0;
   iVar3 = iVar6;
  } while (iVar6 < 6);
  local_a0[6] = 0;
  bVar2 = (byte)(DAT_ffff6da1 + 1);
  if ((int)(DAT_ffff6da1 + 1) < 0) {
   DAT_ffff6da1 = ~(~bVar2 + 1 & 3) + 1;
  }
  else {
   DAT_ffff6da1 = bVar2 & 3;
  }
  split_u16(fuel_telemetry_14D,local_a0 + 1);
  split_u16(DAT_ffff4f86,local_a0 + 3);
  split_u16(DAT_ffff47de,local_a0 + 5);
  if (DAT_ffff71ef != '\0') {
   local_a0[6] = 0x80;
  }
  if (DAT_ffff71a8 != '\0') {
   local_a0[6] = local_a0[6] | 0x40;
  }
  bStack_3c = (DAT_ffff6da1 & 3) << 4 | local_a0[6];
  can_checksum(0x14d,7,local_a0);
  FUN_00039544(0x14d,7,local_a0);
  pbVar5 = local_b0 + 8;
  iVar3 = 4;
  do {
   iVar3 = iVar3 + -1;
   *pbVar5 = 0;
   pbVar5[1] = 0;
   pbVar5 = pbVar5 + 2;
  } while (iVar3 != 0);
  DAT_ffff6da2 = DAT_ffff6da2 + 1 & 3;
  pack_bits8(DAT_ffff7888,fuel_cut_state_changed,DAT_ffff7127,DAT_ffff78e9,DAT_ffff7893,
        DAT_ffff7905,DAT_ffff7184,DAT_ffff728b);
  split_u16(DAT_ffff4a8a,local_b0 + 10);
  split_u16(DAT_ffff4da4,local_b0 + 0xc);
  split_u16(DAT_ffff5912,abStack_a2);
  bStack_38 = 0;
  if (DAT_ffff6be8 != '\0') {
   bStack_38 = 0x80;
  }
  if (DAT_ffff7946 != '\0') {
   bStack_38 = bStack_38 | 0x40;
  }
  bStack_38 = bStack_38 | (DAT_ffff6da2 & 3) << 4;
  can_checksum(0x173,8,local_b0 + 8);
  FUN_00039544(0x173,8,local_b0 + 8);
  if (DAT_ffff6da9 < '\t') {
   DAT_ffff6da9 = DAT_ffff6da9 + '\x01';
  }
  else {
   DAT_ffff6da9 = '\0';
   iVar3 = 0;
   do {
    iVar6 = iVar3 + 2;
    local_b0[iVar3] = 0;
    local_b0[iVar3 + 1] = 0;
    iVar3 = iVar6;
   } while (iVar6 < 8);
   bVar2 = (byte)(DAT_ffff6daa + 1);
   if ((int)(DAT_ffff6daa + 1) < 0) {
    DAT_ffff6daa = ~(~bVar2 + 1 & 3) + 1;
   }
   else {
    DAT_ffff6daa = bVar2 & 3;
   }
   split_u16(DAT_ffff44b4,local_b0 + 1);
   split_u16(DAT_ffff44ba,local_b0 + 3);
   split_u16(DAT_ffff47da,local_b0 + 5);
   if (DAT_ffff6dc7 != '\0') {
    local_b0[7] = 0x80;
   }
   if (DAT_ffff6dc8 != '\0') {
    local_b0[7] = local_b0[7] | 0x40;
   }
   bStack_34 = (DAT_ffff6daa & 3) << 4 | local_b0[7];
   can_checksum(899,8,local_b0);
   FUN_00039544(899,8,local_b0);
  }
 }
 if (DAT_ffff6da4 < '\x03') {
  DAT_ffff6da4 = DAT_ffff6da4 + '\x01';
 }
 else {
  DAT_ffff6da4 = '\0';
  iVar3 = 0;
  do {
   iVar6 = iVar3 + 1;
   local_b4[iVar3] = 0;
   iVar3 = iVar6;
  } while (iVar6 < 3);
  bVar2 = (byte)(DAT_ffff6da5 + 1);
  if ((int)(DAT_ffff6da5 + 1) < 0) {
   DAT_ffff6da5 = ~(~bVar2 + 1 & 3) + 1;
  }
  else {
   DAT_ffff6da5 = bVar2 & 3;
  }
  uVar7 = sat_u8((int)((int)DAT_ffff57b4 + (uint)(DAT_ffff57b4 < 0)) >> 1);
  DAT_ffff6da6 = (undefined1)uVar7;
  pack_bits8(0,DAT_ffff786b,DAT_ffff6cd8,DAT_ffff7969,DAT_ffff7896,0,0,0);
  bStack_30 = (DAT_ffff6da5 & 3) << 4 | local_b4[2];
  can_checksum(0x24f,3,local_b4);
  FUN_00039544(0x24f,3,local_b4);
 }
 FUN_00099578();
 if (DAT_ffff6fb7 == '\0') {
  FUN_00042352();
 }
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map1d_0abb0 at 0x0abb0 */
const int16_t map1d_0abb0_x[5] = { 74, 1023, 1023, 1023, 1023 }; /* 0x0aba0 */
const int16_t map1d_0abb0_y[5] = { 74, 549, 549, 549, 549 }; /* 0x0ab8c */
/* map1d_0abbc at 0x0abbc */
const int16_t map1d_0abbc_x[5] = { 74, 1023, 1023, 1023, 1023 }; /* 0x0aba0 */
const int16_t map1d_0abbc_y[5] = { 0, 475, 475, 475, 475 }; /* 0x0ab96 */
/* map1d_0ae6c at 0x0ae6c */
const int16_t map1d_0ae6c_x[2] = { 4404, 6012 }; /* 0x0ae5e */
const int16_t map1d_0ae6c_y[2] = { 139, 102 }; /* 0x0ae62 */
/* map1d_0e7d4 at 0x0e7d4 */
const int16_t map1d_0e7d4_x[10] = { 0, 400, 1300, 4000, 6200, 8400, 10600, 14000, 17000, 20000 }; /* 0x0e7a2 */
const int16_t map1d_0e7d4_y[10] = { 0, 160, 340, 980, 1880, 3880, 6400, 10580, 13560, 16660 }; /* 0x0e76c */
/* map_pedal_to_load at 0x0e7e0 [verified]  */
const int16_t map_pedal_to_load_x[15] = { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 17000, 20000 }; /* 0x0e784 */
const int16_t map_pedal_to_load_y[15] = { 0, 1000, 1250, 1500, 1750, 2000, 2250, 2500, 3000, 3500, 4000, 4500, 5000, 6000, 7000 }; /* 0x0e7b6 */
const int16_t map_pedal_to_load_z[15][15] = {
    { 0, 833, 1666, 1700, 2400, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 0 */
    { 0, 833, 1666, 1700, 2400, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 1000 */
    { 0, 833, 1666, 1880, 2400, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 1250 */
    { 0, 833, 1666, 2400, 2400, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 1500 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 1750 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 2000 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 2250 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 2500 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 3000 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 3500 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 4000 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 4500 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 5000 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 6000 */
    { 0, 833, 1666, 2499, 3332, 4165, 4998, 5831, 6664, 7497, 8200, 9996, 11662, 14161, 16660 }, /* y = 7000 */
}; /* 0x0e5aa */
/* map_pedal_b at 0x0e8fc [verified] pedal x speed */
const int16_t map_pedal_b_x[10] = { 0, 1000, 2200, 3000, 3800, 5600, 7400, 10000, 13916, 20000 }; /* 0x0e8bc */
const int16_t map_pedal_b_y[5] = { 0, 20, 60, 80, 120 }; /* 0x0e8e4 */
const int16_t map_pedal_b_z[5][10] = {
    { 0, 300, 700, 1200, 2000, 4600, 7600, 11600, 16700, 20000 }, /* y = 0 */
    { 0, 300, 700, 1200, 2000, 4600, 7600, 11600, 16700, 20000 }, /* y = 20 */
    { 0, 300, 700, 1200, 2000, 4600, 7600, 11600, 16700, 20000 }, /* y = 60 */
    { 0, 300, 1000, 1643, 2543, 5139, 8139, 12000, 16700, 20000 }, /* y = 80 */
    { 0, 300, 1200, 2000, 2948, 5686, 8391, 12000, 16700, 20000 }, /* y = 120 */
}; /* 0x0e7f4 */
/* map_pedal_a at 0x0e910 [verified] pedal x speed */
const int16_t map_pedal_a_x[10] = { 0, 1000, 2200, 3000, 3800, 5600, 7400, 10000, 13916, 20000 }; /* 0x0e8d0 */
const int16_t map_pedal_a_y[5] = { 0, 20, 60, 80, 120 }; /* 0x0e8ee */
const int16_t map_pedal_a_z[5][10] = {
    { 0, 600, 1486, 2282, 2950, 5220, 8200, 12000, 16700, 20000 }, /* y = 0 */
    { 0, 600, 1486, 2282, 2950, 5220, 8200, 12000, 16700, 20000 }, /* y = 20 */
    { 0, 600, 1486, 2282, 2950, 5220, 8200, 12000, 16700, 20000 }, /* y = 60 */
    { 0, 900, 1900, 2700, 3640, 6000, 8200, 12000, 16700, 20000 }, /* y = 80 */
    { 0, 1000, 2200, 3400, 4640, 6500, 8200, 12000, 16700, 20000 }, /* y = 120 */
}; /* 0x0e858 */
/* map1d_0ea54 at 0x0ea54 */
const int16_t map1d_0ea54_x[10] = { 0, 147, 481, 843, 1248, 2200, 3368, 5484, 9061, 21400 }; /* 0x0ea1c */
const int16_t map1d_0ea54_y[10] = { 106, 257, 559, 829, 1071, 1504, 1900, 2428, 3060, 4900 }; /* 0x0e9f4 */
/* map1d_0ea60 at 0x0ea60 */
const int16_t map1d_0ea60_x[10] = { 0, 147, 481, 843, 1248, 2200, 3368, 5484, 9061, 21400 }; /* 0x0ea1c */
const int16_t map1d_0ea60_y[10] = { 106, 200, 400, 600, 800, 1200, 1600, 2200, 3000, 4900 }; /* 0x0ea08 */
/* map1d_0ea88 at 0x0ea88 */
const int16_t map1d_0ea88_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0ea70 */
const int16_t map1d_0ea88_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x0ea7c */
/* map1d_0eaac at 0x0eaac */
const int16_t map1d_0eaac_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0ea94 */
const int16_t map1d_0eaac_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x0eaa0 */
/* map1d_0ead0 at 0x0ead0 */
const int16_t map1d_0ead0_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0eab8 */
const int16_t map1d_0ead0_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x0eac4 */
/* map1d_0eaf4 at 0x0eaf4 */
const int16_t map1d_0eaf4_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0eadc */
const int16_t map1d_0eaf4_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x0eae8 */
/* map1d_0eb18 at 0x0eb18 */
const int16_t map1d_0eb18_x[6] = { -200, 0, 200, 400, 600, 800 }; /* 0x0eb00 */
const int16_t map1d_0eb18_y[6] = { 1024, 1024, 1024, 1024, 1024, 1024 }; /* 0x0eb0c */
/* map1d_0eb3c at 0x0eb3c */
const int16_t map1d_0eb3c_x[6] = { -200, 0, 200, 400, 600, 800 }; /* 0x0eb24 */
const int16_t map1d_0eb3c_y[6] = { 1024, 1024, 1024, 1024, 1024, 1024 }; /* 0x0eb30 */
/* map1d_0eb60 at 0x0eb60 */
const int16_t map1d_0eb60_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0eb48 */
const int16_t map1d_0eb60_y[6] = { 410, 410, 410, 410, 410, 410 }; /* 0x0eb54 */
/* map1d_0eb84 at 0x0eb84 */
const int16_t map1d_0eb84_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0eb6c */
const int16_t map1d_0eb84_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x0eb78 */
/* map1d_0eba8 at 0x0eba8 */
const int16_t map1d_0eba8_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0eb90 */
const int16_t map1d_0eba8_y[6] = { 205, 205, 205, 205, 205, 205 }; /* 0x0eb9c */
/* map1d_0ebcc at 0x0ebcc */
const int16_t map1d_0ebcc_x[6] = { 1000, 2000, 3000, 4000, 5000, 6000 }; /* 0x0ebb4 */
const int16_t map1d_0ebcc_y[6] = { 0, 0, 0, 0, 0, 0 }; /* 0x0ebc0 */
/* map1d_0ec44 at 0x0ec44 */
const int16_t map1d_0ec44_x[8] = { 1000, 2000, 3000, 4000, 5000, 5500, 6000, 6300 }; /* 0x0ebea */
const int16_t map1d_0ec44_y[8] = { 16680, 16680, 16680, 16680, 16680, 16680, 16680, 16680 }; /* 0x0ebfa */
/* map1d_0ec50 at 0x0ec50 */
const int16_t map1d_0ec50_x[4] = { -768, -64, 64, 768 }; /* 0x0ec0e */
const int16_t map1d_0ec50_y[4] = { 0, 0, 0, 0 }; /* 0x0ec16 */
/* map1d_0ec5c at 0x0ec5c */
const int16_t map1d_0ec5c_x[4] = { -768, -64, 64, 768 }; /* 0x0ec1e */
const int16_t map1d_0ec5c_y[4] = { 0, 0, 0, 0 }; /* 0x0ec26 */
/* map1d_0ec68 at 0x0ec68 */
const int16_t map1d_0ec68_x[4] = { -768, -64, 64, 768 }; /* 0x0ec2e */
const int16_t map1d_0ec68_y[4] = { 0, 0, 0, 0 }; /* 0x0ec36 */
/* map1d_0ed0c at 0x0ed0c */
const int16_t map1d_0ed0c_x[5] = { 20, 40, 70, 100, 130 }; /* 0x0ecf6 */
const int16_t map1d_0ed0c_y[5] = { 2000, 2600, 3400, 4400, 5400 }; /* 0x0ecd8 */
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
/* map2d_0ef30 at 0x0ef30 */
const int16_t map2d_0ef30_x[15] = { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 15400, 16660 }; /* 0x0eef2 */
const int16_t map2d_0ef30_y[15] = { 0, 1000, 1250, 1500, 1750, 2000, 2250, 2500, 3000, 3500, 4000, 4500, 5000, 6000, 7000 }; /* 0x0ef10 */
const int16_t map2d_0ef30_z[15][15] = {
    { 0, 1000, 2000, 2260, 2260, 2260, 2260, 2260, 2260, 3180, 4920, 9300, 14000, 15400, 16660 }, /* y = 0 */
    { 0, 1000, 2000, 2260, 2260, 2260, 2260, 2260, 2260, 3180, 4920, 9300, 14000, 15400, 16660 }, /* y = 1000 */
    { 0, 1000, 2000, 2320, 2320, 2830, 2830, 2830, 2830, 3680, 5280, 9300, 14000, 15400, 16660 }, /* y = 1250 */
    { 0, 1000, 2000, 2400, 2400, 3400, 3400, 3400, 3400, 4140, 5680, 9300, 14000, 15400, 16660 }, /* y = 1500 */
    { 0, 1000, 2000, 3000, 3840, 3840, 3840, 3840, 3840, 4540, 6000, 9600, 14000, 15400, 16660 }, /* y = 1750 */
    { 0, 1000, 2000, 3000, 4000, 4200, 4200, 4200, 4200, 4940, 6360, 9880, 14000, 15400, 16660 }, /* y = 2000 */
    { 0, 1000, 2000, 3000, 4000, 4440, 4440, 4440, 4440, 5300, 6760, 10300, 14000, 15400, 16660 }, /* y = 2250 */
    { 0, 1000, 2000, 3000, 4000, 4600, 4600, 4600, 4600, 5680, 7200, 10560, 14000, 15400, 16660 }, /* y = 2500 */
    { 0, 1000, 2000, 3000, 4000, 5000, 5000, 5000, 5000, 6120, 7600, 10740, 14000, 15400, 16660 }, /* y = 3000 */
    { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 15400, 16660 }, /* y = 3500 */
    { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 15400, 16660 }, /* y = 4000 */
    { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 15400, 16660 }, /* y = 4500 */
    { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 15400, 16660 }, /* y = 5000 */
    { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 15400, 16660 }, /* y = 6000 */
    { 0, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 12000, 14000, 15400, 16660 }, /* y = 7000 */
}; /* 0x0ed30 */
/* map1d_0ef70 at 0x0ef70 */
const int16_t map1d_0ef70_x[5] = { 0, 1600, 4000, 5000, 16660 }; /* 0x0ef50 */
const int16_t map1d_0ef70_y[5] = { 80, 80, 200, 1000, 16660 }; /* 0x0ef44 */
/* map1d_0ef7c at 0x0ef7c */
const int16_t map1d_0ef7c_x[5] = { 0, 49, 50, 100, 100 }; /* 0x0ef5a */
const uint16_t map1d_0ef7c_y[5] = { 256, 256, 25600, 25600, 25600 }; /* 0x0ef64 */
/* map1d_0f01c at 0x0f01c */
const int16_t map1d_0f01c_x[5] = { 600, 700, 850, 900, 950 }; /* 0x0efa6 */
const int16_t map1d_0f01c_y[5] = { 2500, 2700, 3200, 5800, 16660 }; /* 0x0ef92 */
/* map1d_0f028 at 0x0f028 */
const uint16_t map1d_0f028_x[3] = { 0, 16384, 32768 }; /* 0x0f016 */
const uint16_t map1d_0f028_y[3] = { 4096, 4096, 4096 }; /* 0x0efc4 */
/* map1d_0f034 at 0x0f034 */
const int16_t map1d_0f034_x[3] = { 650, 700, 750 }; /* 0x0efbe */
const uint16_t map1d_0f034_y[3] = { 65535, 4096, 4096 }; /* 0x0f010 */
/* map2d_0f040 at 0x0f040 */
const int16_t map2d_0f040_x[5] = { 600, 700, 850, 900, 950 }; /* 0x0ef9c */
const int16_t map2d_0f040_y[7] = { 5500, 6000, 6500, 6900, 7300, 7400, 7600 }; /* 0x0efb0 */
const uint16_t map2d_0f040_z[7][5] = {
    { 1705, 2086, 2880, 2207, 983 }, /* y = 5500 */
    { 532, 1042, 1920, 1695, 806 }, /* y = 6000 */
    { 389, 494, 1121, 1208, 635 }, /* y = 6500 */
    { 323, 340, 399, 847, 509 }, /* y = 6900 */
    { 315, 323, 328, 530, 371 }, /* y = 7300 */
    { 307, 312, 320, 440, 335 }, /* y = 7400 */
    { 256, 256, 256, 256, 256 }, /* y = 7600 */
}; /* 0x0efca */
const int8_t cal_09deb = 20; /* 0x09deb */
const int16_t cal_09dec = 150; /* 0x09dec */
const int16_t cal_0a5e6 = 3900; /* 0x0a5e6 */
const int16_t cal_0a5fc = 1; /* 0x0a5fc */
const int16_t cal_0ab50 = 10; /* 0x0ab50 */
const int16_t cal_0ab52 = 10; /* 0x0ab52 */
const int16_t cal_0ab54 = 20; /* 0x0ab54 */
const int16_t cal_0ab58 = 30; /* 0x0ab58 */
const int16_t cal_0ab5a = 100; /* 0x0ab5a */
const int16_t cal_0ab5c = 4000; /* 0x0ab5c */
const int16_t cal_0ab70 = 620; /* 0x0ab70 */
const int16_t cal_0ab72 = 882; /* 0x0ab72 */
const int16_t cal_0ab74 = 32767; /* 0x0ab74 */
const int16_t cal_0ab76 = 441; /* 0x0ab76 */
const int16_t cal_0ab78 = 440; /* 0x0ab78 */
const int16_t cal_0ab7a = 500; /* 0x0ab7a */
const int16_t cal_0ab7c = 32767; /* 0x0ab7c */
const int16_t cal_0ab7e = 440; /* 0x0ab7e */
const int16_t cal_0ab80 = 5; /* 0x0ab80 */
const int16_t cal_0ab82 = 0; /* 0x0ab82 */
const int16_t cal_0ab84 = 1004; /* 0x0ab84 */
const int16_t cal_0ab86 = 41; /* 0x0ab86 */
const int16_t cal_0ab88 = 819; /* 0x0ab88 */
const int16_t cal_0ab8a = 41; /* 0x0ab8a */
const int16_t cal_0abaa = 20; /* 0x0abaa */
const int16_t cal_0abac = 20; /* 0x0abac */
const int16_t cal_0abae = 30; /* 0x0abae */
const int16_t cal_0ae58 = 4400; /* 0x0ae58 */
const int16_t cal_0ae5a = 20000; /* 0x0ae5a */
const int16_t cal_0ae5c = 0; /* 0x0ae5c */
const int16_t cal_0ae66 = 1; /* 0x0ae66 */
const int16_t cal_0ae68 = 3276; /* 0x0ae68 */
const int16_t cal_0ae6a = 537; /* 0x0ae6a */
const int16_t cal_0e58a = 0; /* 0x0e58a */
const int16_t cal_0e58c = 0; /* 0x0e58c */
const int16_t cal_0e58e = 0; /* 0x0e58e */
const int16_t cal_0e5a4 = 4; /* 0x0e5a4 */
const int16_t cal_0e5a6 = 3; /* 0x0e5a6 */
const int16_t cal_0e5a8 = 4000; /* 0x0e5a8 */
const int16_t cal_0e780 = 8; /* 0x0e780 */
const int16_t cal_0e782 = 0; /* 0x0e782 */
const int16_t cal_0e8f8 = 655; /* 0x0e8f8 */
const int16_t cal_0e8fa = 328; /* 0x0e8fa */
const int16_t cal_0ea6c = 1; /* 0x0ea6c */
const int16_t cal_0ea6e = 10; /* 0x0ea6e */
const int16_t cal_0ebd8 = 5; /* 0x0ebd8 */
const int16_t cal_0ebda = 10; /* 0x0ebda */
const int16_t cal_0ebdc = 10; /* 0x0ebdc */
const int16_t cal_0ebde = 32; /* 0x0ebde */
const int16_t cal_0ebe0 = 40; /* 0x0ebe0 */
const int16_t cal_0ebe2 = 29491; /* 0x0ebe2 */
const int8_t cal_0ebe4 = 0; /* 0x0ebe4 */
const int16_t cal_0ebe6 = 511; /* 0x0ebe6 */
const int16_t cal_0ebe8 = 510; /* 0x0ebe8 */
const int16_t cal_0ec0a = 0; /* 0x0ec0a */
const int16_t cal_0ec0c = 0; /* 0x0ec0c */
const int16_t cal_0ec3e = -1; /* 0x0ec3e */
const int16_t cal_0ec40 = -1; /* 0x0ec40 */
const int16_t cal_0ed2c = 167; /* 0x0ed2c */
const int16_t cal_0ed2e = 333; /* 0x0ed2e */
const int16_t cal_0ef4e = 1400; /* 0x0ef4e */
const int16_t cal_0ef88 = 16660; /* 0x0ef88 */
const int16_t cal_0ef8a = 1200; /* 0x0ef8a */
const int16_t cal_0ef8c = 1100; /* 0x0ef8c */
const int16_t cal_0ef8e = 32767; /* 0x0ef8e */
const int16_t cal_0ef90 = 32767; /* 0x0ef90 */
const int16_t cal_0f054 = 106; /* 0x0f054 */
const int16_t cal_0f056 = 4; /* 0x0f056 */
const int16_t cal_0f058 = 5; /* 0x0f058 */
const int16_t cal_0f05a = 20; /* 0x0f05a */
const int16_t cal_0f05c = 2000; /* 0x0f05c */
const int16_t cal_0f05e = 0; /* 0x0f05e */
const int16_t cal_0f060 = 0; /* 0x0f060 */
const int16_t cal_0f07a = 0; /* 0x0f07a */
const int16_t cal_10f2c = 7600; /* 0x10f2c */
const int32_t cal_21864 = 65584; /* 0x21864 */
const int32_t cal_2189c = 65656; /* 0x2189c */
const int32_t cal_218bc = 59684; /* 0x218bc */
const int32_t cal_218f4 = 59852; /* 0x218f4 */

/* ===== GLOBALS USED ===== */
extern short app_a_raw; /* 0xffff44c4 [verified] accelerator pedal sensor A, AN0 >> 6 */
extern short app_b_raw; /* 0xffff44c6 [verified] accelerator pedal sensor B, AN16 >> 6 */
extern short baro_pressure_inf; /* 0xffff45ba [inferred] 0.1 mmHg */
extern short coolant_temp_inf; /* 0xffff45f2 [inferred] 0.1 C */
extern short pedal_a; /* 0xffff465e [verified] scaled pedal A */
extern short pedal_b; /* 0xffff4664 [verified] scaled pedal B */
extern short pedal_percent; /* 0xffff4666 [verified] 0.01 %, sent on F-CAN 0x13A */
extern short pedal_torque_path; /* 0xffff4668 [verified] pedal used by the torque path, 0..20000 */
extern short engine_rpm; /* 0xffff4832 [verified] crank speed */
extern short vehicle_speed; /* 0xffff48b0 [verified] km/h */
extern short pedal_load; /* 0xffff4cc8 [verified] 16660 = full load */
extern short idle_control_load_inf; /* 0xffff4ce0 [inferred] */
extern short driver_load_request_value; /* 0xffff4d1e [verified] compared with the EV budget load 5830 */
extern short pedal_or_cruise_load_value; /* 0xffff4d50 [verified] */
extern short total_torque_demand_raw; /* 0xffff58b2 [verified] 0x12F B2B3, 0.02 Nm */
extern short torque_request_115; /* 0xffff5942 [verified] final request, 0x115 B1B2, 0.02 Nm */
extern byte mcm_can_fault_latch; /* 0xffff6d9a [verified] any of the seven MCM frames lost; cleared only at init */
extern byte cvt_can_fault_latch; /* 0xffff6db5 [verified] */
extern byte fuel_cut_state_changed; /* 0xffff714e [verified] 0x173 D1 bit 6 */
extern byte fuel_cut_transition; /* 0xffff714f [verified] 4 = entering, 0x40 = leaving */
extern byte fuel_cut_reported; /* 0xffff7200 [verified] 0x17D D3 bit 0 */
extern byte ima_mode; /* 0xffff78d0 [verified] 0x115 B0 */
extern short fuel_telemetry_14D; /* 0xffff7c24 [verified] 0x14D D2D3; scaling unknown */

/* ===== OTHER FUNCTIONS CALLED ===== */
int abs_s16(int x);
uint sat_u16(int x);
int sat_s16(int x);
int clamp_0_32767(int x);
uint sat_u8(int x);
int clamp(int x,int lo,int hi);
int min_s(int a,int b);
int max_s(int a,int b);
int interpolate(int x0,int y0,int x1,int y1,int x);
uint lowpass_u16(ushort old,ushort *fraction,ushort new,ushort k);
int any_flag_in_list(undefined4 *param_1);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int mul_div_s32(int a,int b,int c);
uint mul_div_u32(uint a,uint b,uint c);
uint split_u16(ushort value,byte *out);
void FUN_00037e02(void);
void FUN_00038d0a(void);
void FUN_00038d1a(void);
void FUN_00039544(short param_1,char param_2,undefined1 *param_3);
char can_mailbox_read(short param_1,char param_2,undefined1 *param_3);
byte pack_bits8(byte b7,byte b6,byte b5,byte b4,byte b3,byte b2,byte b1,byte b0);
void FUN_00039cae(void);
void FUN_0003adc4(void);
void FUN_0003aff0(void);
bool can_rx_check(short param_1,char param_2,byte *param_3);
uint can_checksum(short param_1,char param_2,byte *param_3);
undefined1 * FUN_0003c8a8(void);
int FUN_0003e61e(void);
int FUN_0003e7e4(void);
int FUN_0003ea16(void);
int FUN_0003ec30(void);
int FUN_0003eeb8(void);
int FUN_0003f08c(void);
void rx_231_decode(char param_1,byte *param_2);
void rx_261_decode(char param_1,short *param_2);
void rx_307_decode(char param_1,char *param_2);
int FUN_0003f40a(void);
void FUN_0003f58e(void);
undefined4 FUN_0003f5b4(void);
void pedal_process(void);
int FUN_000414e6(void);
int FUN_0004167e(void);
void FUN_00041848(void);
void FUN_0004193a(void);
void FUN_0004194c(void);
int FUN_00042352(void);
int FUN_000431ec(void);
void FUN_000440a6(void);
void FUN_00044886(void);
void FUN_00044972(void);
int FUN_000459ae(void);
void FUN_000463a6(void);
int FUN_00048662(void);
void FUN_00048a02(void);
void thunk_FUN_0003d850(void);
void FUN_00048a24(void);
uint FUN_00048b7a(void);
void ican_task(void);
int FUN_00050282(void);
bool FUN_00059b4c(void);
void FUN_00059cd8(void);
void pedal_or_cruise_load(void);
void pedal_load_scale(void);
void pedal_to_load_maps(void);
void FUN_0005ad34(void);
void driver_load_request(void);
void FUN_0005afd6(void);
void task_803e6_inf(void);
void ima_manager(void);
void FUN_0008a84a(void);
undefined1 * FUN_00099578(void);
