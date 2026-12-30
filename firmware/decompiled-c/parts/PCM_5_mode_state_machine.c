/* PCM_5_mode_state_machine. From 37805-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: ima_manager, ima_mode_inputs_inf, ima_mode_state_machine */

/* ===== FUNCTIONS ===== */
/* ---- ima_manager at 0x89d86, called by: ican_task */
/* [verified] calls the IMA torque functions in order, then arbitrates the request FFFF5942 */

void ima_manager(void)

{
 bool bVar1;
 short sVar4;
 char cVar7;
 int iVar2;
 int iVar3;
 short sVar5;
 short sVar6;
 int iVar8;
 
 ima_torque_limits();
 ima_manager_step_2_inf();
 battery_power_limits();
 ima_mode_inputs_inf();
 torque_windows();
 ima_torque_drive();
 ima_torque_idle_start_stop();
 FUN_00082194();
 FUN_0008959a();
 FUN_000895b4();
 DAT_ffff7939 = (DAT_ffff6d78 != '\0' || DAT_ffff78b7 != '\0') || DAT_ffff7892 != '\0';
 if (torque_request_zero == 0) {
  if (select_torque_auto_stop == 0) {
   if (select_torque_drive == 0) {
    if (select_torque_idle == 0) {
     if (select_torque_start == 0) {
      torque_request_115 = 0;
     }
     else {
      torque_request_115 = torque_request_start;
     }
    }
    else {
     torque_request_115 = torque_request_idle;
    }
   }
   else {
    torque_request_115 = torque_request_drive;
   }
  }
  else {
   torque_request_115 = torque_request_auto_stop;
  }
 }
 else {
  torque_request_115 = 0;
 }
 bVar1 = (torque_request_zero == 0 &&
     ((DAT_ffff6d78 == '\0' && DAT_ffff78b7 == '\0') && DAT_ffff7892 == '\0')) &&
     DAT_ffff7948 == '\0';
 if (bVar1) {
  DAT_ffff5940 = DAT_ffff5706;
 }
 else {
  DAT_ffff5940 = 0;
 }
 DAT_ffff793b = bVar1 && 0 < DAT_ffff5706;
 DAT_ffff795e = DAT_ffff7804 == '\0';
 iVar8 = 0;
 if ((coolant_temp_inf < cal_1bce4) || (cal_1bce2 < coolant_temp_inf)) {
  DAT_ffff7960 = '\x01';
 }
 else {
  DAT_ffff7960 = '\0';
 }
 DAT_ffff795c = DAT_ffff7969 != '\0';
 DAT_ffff795f = brake_switch != 0;
 DAT_ffff795d = pedal_pressed != 0;
 DAT_ffff7961 = cal_1bce0 < vehicle_speed;
 if (DAT_ffff6d5b == '\0' && DAT_ffff6d59 == '\0') {
  if (DAT_ffff795b == '\0') {
   if (DAT_ffff7ab5 == '\x01') {
    DAT_ffff795b = '\x01';
   }
   else {
    DAT_ffff7958 = '\0';
    iVar8 = 1;
    DAT_ffff7d92 = cal_1bcde;
   }
  }
 }
 else {
  DAT_ffff7958 = '\0';
  iVar8 = 1;
  DAT_ffff7d92 = cal_1bcde;
 }
 if (iVar8 == 0) {
  if (DAT_ffff7958 == '\0') {
   if (DAT_ffff7d92 == 0) {
    iVar8 = 1;
   }
   else if (DAT_ffff7956 == '\0') {
    cVar7 = any_flag_in_list(&DAT_00024360);
    if (cVar7 == '\0') {
     DAT_ffff7956 = '\x01';
     iVar8 = 2;
    }
    else {
     DAT_ffff7956 = '\0';
     DAT_ffff7959 = '\0';
    }
   }
   else if ((bool)DAT_ffff795e || DAT_ffff7960 != '\0') {
    DAT_ffff7958 = '\x01';
    DAT_ffff7956 = '\0';
    DAT_ffff7959 = '\0';
   }
   else if ((((bool)DAT_ffff795c || (bool)DAT_ffff795f) || (bool)DAT_ffff795d) ||
        (bool)DAT_ffff7961) {
    DAT_ffff7959 = '\0';
   }
   else {
    iVar8 = 2;
   }
  }
  else {
   iVar8 = 1;
   DAT_ffff7d92 = cal_1bcde;
  }
 }
 if (iVar8 == 1) {
  if (engine_rpm <= cal_1bcd4) {
   DAT_ffff795b = '\0';
  }
  DAT_ffff7956 = '\0';
  DAT_ffff7959 = '\0';
 }
 else if (iVar8 == 2) {
  if (DAT_ffff7959 == '\0') {
   if ((engine_rpm < cal_1bcdc) || (cal_1bcda < engine_rpm)) {
    DAT_ffff795a = 1;
    DAT_ffff7959 = '\0';
   }
   else {
    iVar8 = 3;
   }
  }
  else if ((engine_rpm < cal_1bcd8) || (cal_1bcd6 < engine_rpm)) {
   DAT_ffff795a = 1;
   DAT_ffff7959 = '\0';
  }
  else {
   iVar8 = 3;
  }
 }
 if (iVar8 == 3) {
  DAT_ffff795a = 0;
  iVar8 = abs_s16((int)DAT_ffff483a);
  if (cal_1bcd2 < (short)iVar8) {
   DAT_ffff7957 = 1;
   DAT_ffff7959 = '\0';
  }
  else {
   DAT_ffff7957 = 0;
   DAT_ffff7959 = '\x01';
  }
 }
 bVar1 = false;
 if (DAT_ffff7ab5 == '\x03') {
  DAT_ffff7954 = '\x01';
 }
 else if (DAT_ffff7954 == '\0') {
  DAT_ffff7955 = 0;
  force_charge_inf = 0;
  bVar1 = true;
 }
 if (!bVar1) {
  if (DAT_ffff6d5c == '\0') {
   DAT_ffff7955 = 0;
   force_charge_inf = 0;
  }
  else {
   DAT_ffff7955 = 1;
   if (force_charge_inf == 0) {
    if (soc <= cal_1bcd0) {
     force_charge_inf = 1;
    }
   }
   else if (cal_1bcce <= soc) {
    force_charge_inf = 0;
   }
  }
 }
 DAT_ffff7951 = 0;
 DAT_ffff7952 = 0;
 DAT_ffff7950 = 0;
 if (discharge_allowance_ok == 0) {
  sVar4 = cal_discharge_permit_enter;
 }
 else {
  sVar4 = cal_discharge_permit_stay;
 }
 discharge_allowance_ok = sVar4 < battery_discharge_limit_179;
 if (DAT_ffff794c == '\0') {
  DAT_ffff794c = '\0';
  if (cal_1bcb2 < vehicle_speed) {
   DAT_ffff794c = '\x01';
  }
 }
 else {
  DAT_ffff794c = '\0';
  if (cal_1bcb4 < vehicle_speed) {
   DAT_ffff794c = '\x01';
  }
 }
 cVar7 = any_flag_in_list(&DAT_00024348);
 if ((cal_1bcac == 1) || (cVar7 != '\0' || DAT_ffff6d54 == '\0')) {
  DAT_ffff7947 = 0;
  DAT_ffff794a = 0;
 }
 else {
  DAT_ffff794a = 1;
  DAT_ffff7947 = discharge_allowance_ok & pedal_pressed == 0 & DAT_ffff794c == '\0';
 }
 DAT_ffff7948 = 0;
 DAT_ffff7949 = 0;
 if ((DAT_ffff7ab6 == '\0' && DAT_ffff7963 == '\0') && DAT_ffff7962 == '\0') {
  bVar1 = true;
  if (DAT_ffffb2dc == '\0') {
   if ((DAT_ffff7ab5 == '\x05') && ((DAT_ffff70cd == '\0' & DAT_ffff6e9c) != 0)) {
    DAT_ffffb2dc = '\x01';
   }
   else {
    DAT_ffffb2dc = '\0';
    DAT_ffffb2dd = '\0';
    DAT_ffffad5e = cal_1bce6;
    bVar1 = false;
    DAT_ffff7d94 = cal_1bcea;
   }
  }
  if ((bool)(DAT_ffffb2dd == '\0' & bVar1)) {
   if (DAT_ffffadb8 == '\0') {
    DAT_ffffad5e = cal_1bce6;
    bVar1 = false;
    DAT_ffff7d94 = cal_1bcea;
   }
   else {
    DAT_ffffb2dd = '\x01';
   }
  }
  if (bVar1) {
   if (DAT_ffffad5e == 0) {
    DAT_ffff7962 = '\x01';
   }
   else {
    DAT_ffffad5e = DAT_ffffad5e + -1;
    if (select_torque_start == 0) {
     if (cal_1bce8 < engine_rpm) {
      if (DAT_ffff7d94 == 0) {
       DAT_ffff7963 = '\x01';
      }
     }
     else {
      DAT_ffff7d94 = cal_1bcea;
     }
    }
    else {
     DAT_ffff7962 = '\x01';
    }
   }
  }
 }
 else {
  DAT_ffffb2dc = '\0';
  DAT_ffffb2dd = '\0';
  DAT_ffffad5e = cal_1bce6;
  DAT_ffff7d94 = cal_1bcea;
 }
 if (DAT_ffff794d == '\0') {
  sVar4 = cal_1bcb6;
 }
 else {
  sVar4 = cal_1bcb8;
 }
 DAT_ffff794d = sVar4 < soc;
 sVar4 = cal_1bcca;
 if (DAT_ffff794e != '\0') {
  sVar4 = cal_1bccc;
 }
 DAT_ffff794e = sVar4 <= coolant_temp_inf;
 if (DAT_ffff794f == '\0') {
  sVar4 = cal_183bc;
 }
 else {
  sVar4 = cal_183be;
 }
 DAT_ffff794f = sVar4 <= soc;
 if (DAT_ffff7946 == '\0') {
  if (DAT_ffff793f == '\0') {
   if (DAT_ffff7852 == '\0') {
    iVar8 = 0;
    if (DAT_ffff6d85 != '\0') {
     iVar8 = (int)cal_1bcbe;
    }
   }
   else {
    iVar8 = (int)cal_1bcbc;
   }
   if (DAT_ffff6d80 == 0) {
    if (((DAT_ffff7fda == 0) && ((bool)DAT_ffff794d)) &&
      ((!(bool)DAT_ffff794e & DAT_ffff7855) == 0)) {
     iVar3 = 0;
    }
    else if (DAT_ffff7804 == '\0') {
     iVar3 = (int)cal_1bcc6;
    }
    else {
     iVar3 = (int)cal_1bcc4;
    }
   }
   else {
    DAT_ffff7fda = cal_1bcc8;
    if (DAT_ffff7804 == '\0') {
     iVar3 = (int)cal_1bcc6;
    }
    else {
     iVar3 = (int)cal_1bcc4;
    }
   }
   iVar2 = 0;
   if ((!(bool)DAT_ffff794f & DAT_ffff6d47) != 0) {
    iVar2 = (int)cal_1bcba;
   }
   if (iVar2 < iVar3) {
    iVar2 = iVar3;
   }
   if (iVar2 < iVar8) {
    iVar2 = iVar8;
   }
   if (0x3fff < iVar2) {
    iVar2 = 0x3fff;
   }
  }
  else {
   iVar2 = min_s((int)cal_1bcc0,0x3fff);
  }
 }
 else {
  iVar2 = min_s((int)cal_1bcc2,0x3fff);
 }
 DAT_ffff5944 = (short)iVar2;
 sVar4 = cal_1bc9e;
 if (DAT_ffff7942 != '\0') {
  sVar4 = cal_1bca0;
 }
 DAT_ffff7942 = sVar4 < engine_rpm_ima_inf;
 if (DAT_ffff7943 == '\0') {
  sVar5 = cal_1bca2;
 }
 else {
  sVar5 = cal_1bca4;
 }
 DAT_ffff7943 = sVar5 < engine_rpm_ima_inf;
 if (DAT_ffff7944 == '\0') {
  sVar6 = cal_1bca6;
 }
 else {
  sVar6 = cal_1bca8;
 }
 DAT_ffff7944 = sVar6 < engine_rpm_ima_inf;
 if ((sVar4 < engine_rpm_ima_inf & DAT_ffff7945) == 0) {
  if ((cal_1bcaa < temperature_307_inf) ||
    (DAT_ffff7941 = true, (sVar5 < engine_rpm_ima_inf & DAT_ffff6d84) == 0)) {
   DAT_ffff7941 = (sVar6 < engine_rpm_ima_inf & DAT_ffff6d83) != 0;
  }
 }
 else {
  DAT_ffff7941 = true;
 }
 DAT_ffff7964 = DAT_ffff7916;
 DAT_ffff7940 = (DAT_ffff71ee | DAT_ffff7153) & select_torque_start == 0;
 DAT_ffff793d = DAT_ffff6d80 | DAT_ffff7817;
 if (DAT_ffff793f == '\0' && DAT_ffff7946 == '\0') {
  DAT_ffff793e = '\0';
 }
 else if (DAT_ffff793e == '\0') {
  if ((DAT_ffff7125 != '\0' || (DAT_ffff7125 == '\0' & DAT_ffff7123) != 0) &&
    (engine_rpm < cal_1bc9a)) {
   DAT_ffff7d90 = cal_1bc9c;
   DAT_ffff793e = '\x01';
  }
 }
 else if ((cal_1bc98 < engine_rpm) && (DAT_ffff7d90 == 0)) {
  DAT_ffff793e = '\0';
 }
 DAT_ffff5760 = 0;
 DAT_ffff5762 = 0;
 DAT_ffff5764 = 0;
 DAT_ffff5766 = 0;
 DAT_ffff5768 = 0;
 DAT_ffff576a = 0;
 DAT_ffff576c = 0;
 return;
}

/* ---- ima_mode_inputs_inf at 0x84da2, called by: ima_manager */
/* [inferred] mode selection inputs */

void ima_mode_inputs_inf(void)

{
 short sVar1;
 
 FUN_00085bd0();
 FUN_00084bb8();
 FUN_00084d30();
 ima_mode_state_machine();
 DAT_ffff78e0 = DAT_ffff78df;
 if (ima_mode == 0x40) {
  DAT_ffff78de = FUN_000858d4();
  DAT_ffff78dd = FUN_0008589c();
  select_torque_auto_stop = 0;
  if (torque_request_zero == 0) {
   if (DAT_ffff7918 == '\0') {
    DAT_ffff78dc = 0;
    if (DAT_ffff7917 == '\0') {
     DAT_ffff78da = false;
     if (DAT_ffff7919 == '\0') {
      DAT_ffff78db = 0;
     }
     else {
      DAT_ffff78db = 1;
     }
    }
    else {
     DAT_ffff78da = true;
     DAT_ffff78db = 0;
    }
   }
   else {
    DAT_ffff78dc = 1;
    DAT_ffff78da = false;
    DAT_ffff78db = 0;
   }
  }
  else {
   DAT_ffff78dc = 0;
   DAT_ffff78da = false;
   DAT_ffff78db = 0;
  }
  DAT_ffff78df = 0;
  DAT_ffff78e1 = 0;
  DAT_ffff78e3 = 0;
  DAT_ffff78e4 = 1;
 }
 else if (ima_mode == 0x23) {
  if (DAT_ffff78ce == '\0') {
   sVar1 = cal_18b8e;
  }
  else {
   sVar1 = cal_18b90;
  }
  DAT_ffff78ce = sVar1 <= motor_rpm;
  if (DAT_ffff78cf == '\0') {
   sVar1 = cal_18b92;
  }
  else {
   sVar1 = cal_18b94;
  }
  DAT_ffff78cf = sVar1 <= motor_rpm;
  if ((bool)DAT_ffff78ce) {
   DAT_ffff78dd = 1;
   select_torque_auto_stop = 0;
  }
  else if ((bool)DAT_ffff78cf) {
   DAT_ffff78dd = 1;
   if (DAT_ffff6d4e == '\0' || DAT_ffff6d72 != '\0') {
    select_torque_auto_stop = 0;
   }
   else {
    select_torque_auto_stop = 1;
   }
  }
  else {
   DAT_ffff78dd = 0;
   select_torque_auto_stop = 0;
  }
  DAT_ffff78de = 1;
  DAT_ffff78e4 = 0;
  DAT_ffff78dc = 0;
  DAT_ffff78da = false;
  DAT_ffff78db = 0;
  DAT_ffff78df = 0;
  DAT_ffff78e1 = 0;
  DAT_ffff78e3 = 0;
 }
 else if (ima_mode == 0x22) {
  DAT_ffff78de = FUN_000858d4();
  DAT_ffff78dd = FUN_0008589c();
  select_torque_auto_stop = 0;
  DAT_ffff78dc = 0;
  if (torque_request_zero == 0) {
   if ((DAT_ffff78c8 == '\0' && DAT_ffff78cd == '\0') && DAT_ffff78c2 == '\0') {
    DAT_ffff78df = 1;
    DAT_ffff78da = false;
    DAT_ffff78e1 = 0;
   }
   else {
    DAT_ffff78da = true;
    DAT_ffff78e1 = 1;
    DAT_ffff78df = 0;
   }
  }
  else {
   DAT_ffff78da = false;
   DAT_ffff78df = 0;
   DAT_ffff78e1 = 0;
  }
  DAT_ffff78db = 0;
  DAT_ffff78e4 = 0;
  DAT_ffff78e3 = 0;
 }
 else if (ima_mode == 0x21) {
  DAT_ffff78de = FUN_000858d4();
  DAT_ffff78dd = 1;
  select_torque_auto_stop = 0;
  DAT_ffff78dc = 0;
  DAT_ffff78da = DAT_ffff78d5 == '\0' && torque_request_zero == 0;
  DAT_ffff78df = 0;
  DAT_ffff78e1 = 0;
  DAT_ffff78e3 = 1;
  DAT_ffff78e4 = 0;
  DAT_ffff78db = 0;
 }
 else {
  DAT_ffff78dd = 0;
  select_torque_auto_stop = 0;
  DAT_ffff78de = 0;
  DAT_ffff78dc = 0;
  DAT_ffff78da = false;
  DAT_ffff78db = 0;
  DAT_ffff78df = 0;
  DAT_ffff78e1 = 0;
  DAT_ffff78e3 = 0;
  if (ima_mode == 1) {
   DAT_ffff78e4 = 0;
  }
  else if ((cal_18b8c == 1) && ((mode_drive_request_inf & DAT_ffff6e9c == '\0') != 0)) {
   DAT_ffff78e4 = 1;
  }
  else {
   DAT_ffff78e4 = 0;
  }
 }
 return;
}

/* ---- ima_mode_state_machine at 0x8594a, called by: ima_mode_inputs_inf */
/* [verified] writes the 0x115 mode byte FFFF78D0: 0x21 start, 0x22 idle, 0x23 auto-stop, 0x40 drive
  */

uint ima_mode_state_machine(void)

{
 uint uVar1;
 uint uVar2;
 uint uVar3;
 
 uVar3 = (uint)ima_mode;
 if (uVar3 == 0x40) {
  if (DAT_ffff78ba == '\0') {
   uVar2 = 0;
   uVar1 = 0;
  }
  else {
   uVar1 = (uint)(char)mode_start_request_inf;
   if (uVar1 == 0) {
    if (mode_drive_request_inf == 0) {
     uVar2 = 0x22;
     uVar1 = 0;
    }
    else {
     uVar1 = (uint)DAT_ffff78be;
     uVar2 = 0x40;
     if (uVar1 != 0) {
      uVar2 = 0x23;
     }
    }
   }
   else {
    uVar2 = 0x21;
   }
  }
 }
 else if (uVar3 == 0x23) {
  if (DAT_ffff78ba == '\0') {
   uVar2 = 0;
   uVar1 = 0;
  }
  else {
   uVar1 = (uint)(char)mode_start_request_inf;
   if (uVar1 == 0) {
    uVar1 = (uint)DAT_ffff78be;
    uVar2 = 0x23;
    if (uVar1 == 0) {
     uVar2 = 0x40;
    }
   }
   else {
    uVar2 = 0x21;
   }
  }
 }
 else if (uVar3 == 0x22) {
  if (DAT_ffff78ba == '\0') {
   uVar2 = 0;
   uVar1 = 0;
  }
  else {
   uVar1 = (uint)(char)mode_start_request_inf;
   if (uVar1 == 0) {
    uVar1 = (uint)(char)mode_drive_request_inf;
    if (uVar1 == 0) {
     uVar1 = (uint)DAT_ffff78be;
     uVar2 = 0x22;
     if (uVar1 != 0) {
      uVar2 = 0x23;
     }
    }
    else {
     uVar2 = 0x40;
    }
   }
   else {
    uVar2 = 0x21;
   }
  }
 }
 else if (uVar3 == 0x21) {
  if (DAT_ffff78ba == '\0') {
   uVar2 = 0;
   uVar1 = 0;
  }
  else {
   uVar1 = (uint)(char)mode_start_request_inf;
   if (uVar1 == 0) {
    uVar1 = (uint)(char)mode_drive_request_inf;
    uVar2 = 0x22;
    if (uVar1 != 0) {
     uVar2 = 0x40;
    }
   }
   else {
    uVar2 = 0x21;
   }
  }
 }
 else if (uVar3 == 1) {
  uVar1 = DAT_ffffb2da == '\0' ^ 1;
  uVar2 = uVar1;
 }
 else if (DAT_ffffb2da == '\0') {
  if (DAT_ffff78ba == '\0') {
   uVar2 = 0;
   uVar1 = 0;
  }
  else {
   uVar1 = (uint)(char)mode_start_request_inf;
   uVar2 = 0x22;
   if (uVar1 != 0) {
    uVar2 = 0x21;
   }
  }
 }
 else {
  uVar2 = 1;
  uVar1 = uVar3;
 }
 if (uVar3 == uVar2) {
  return uVar1;
 }
 if (uVar3 == 0x40) {
  if (uVar2 == 0) {
   select_torque_drive = 0;
  }
  else if (uVar2 == 0x22) {
   select_torque_drive = 0;
   select_torque_idle = 1;
   DAT_ffff78d1 = 0;
  }
  else if (uVar2 == 0x23) {
   select_torque_drive = 0;
   DAT_ffff78d7 = 1;
  }
  else if (uVar2 == 0x21) {
   select_torque_drive = 0;
   select_torque_start = 1;
   DAT_ffff78d8 = 1;
   DAT_ffff78d5 = '\x01';
  }
 }
 else if (uVar3 == 0x23) {
  if (uVar2 == 0) {
   DAT_ffff78d7 = 0;
  }
  else if (uVar2 == 0x21) {
   DAT_ffff78d7 = 0;
   select_torque_start = 1;
   DAT_ffff78d8 = 1;
   DAT_ffff78d5 = '\x01';
  }
  else if (uVar2 == 0x40) {
   DAT_ffff78d7 = 0;
   select_torque_drive = 1;
  }
 }
 else if (uVar3 == 0x22) {
  if (uVar2 == 0) {
   select_torque_idle = 0;
   DAT_ffff78d1 = 0;
   DAT_ffff78d9 = 0;
  }
  else if (uVar2 == 0x40) {
   select_torque_idle = 0;
   DAT_ffff78d1 = 0;
   select_torque_drive = 1;
   DAT_ffff78d9 = 0;
  }
  else if (uVar2 == 0x23) {
   select_torque_idle = 0;
   DAT_ffff78d1 = 0;
   DAT_ffff78d7 = 1;
   DAT_ffff78d9 = 0;
  }
  else if (uVar2 == 0x21) {
   select_torque_idle = 0;
   select_torque_start = 1;
   DAT_ffff78d8 = 1;
   DAT_ffff78d5 = '\x01';
  }
 }
 else if (uVar3 == 0x21) {
  if (uVar2 == 0) {
   select_torque_start = 0;
   DAT_ffff78d8 = 0;
   DAT_ffff78d5 = '\0';
  }
  else if (uVar2 == 0x40) {
   select_torque_start = 0;
   DAT_ffff78d8 = 0;
   select_torque_drive = 1;
   DAT_ffff78d5 = '\0';
  }
  else if (uVar2 == 0x22) {
   select_torque_start = 0;
   DAT_ffff78d8 = 0;
   select_torque_idle = 1;
   if (DAT_ffff78d5 == '\0') {
    DAT_ffff78d1 = cal_18b98;
   }
   else {
    DAT_ffff78d1 = cal_18b97;
   }
   DAT_ffff78d5 = '\0';
  }
 }
 else if (uVar3 == 1) {
  if (uVar2 == 0) {
   DAT_ffff78d6 = 0;
  }
 }
 else if (uVar2 == 0x22) {
  select_torque_idle = 1;
  DAT_ffff78d1 = cal_18b96;
  DAT_ffff78d9 = 1;
 }
 else if (uVar2 == 0x21) {
  select_torque_start = 1;
  DAT_ffff78d8 = 1;
  DAT_ffff78d5 = '\0';
 }
 else if (uVar2 == 1) {
  DAT_ffff78d6 = 1;
 }
 ima_mode = (byte)uVar2;
 return uVar2;
}

/* ===== CALIBRATION VALUES USED ===== */
const int16_t cal_183bc = 4200; /* 0x183bc */
const int16_t cal_183be = 3900; /* 0x183be */
const int8_t cal_18b8c = 1; /* 0x18b8c */
const int16_t cal_18b8e = 1100; /* 0x18b8e */
const int16_t cal_18b90 = 1000; /* 0x18b90 */
const int16_t cal_18b92 = 200; /* 0x18b92 */
const int16_t cal_18b94 = 150; /* 0x18b94 */
const int8_t cal_18b96 = 1; /* 0x18b96 */
const int8_t cal_18b97 = 1; /* 0x18b97 */
const int8_t cal_18b98 = 1; /* 0x18b98 */
const int16_t cal_1bc98 = 1000; /* 0x1bc98 */
const int16_t cal_1bc9a = 900; /* 0x1bc9a */
const int16_t cal_1bc9c = 500; /* 0x1bc9c */
const int16_t cal_1bc9e = 6300; /* 0x1bc9e */
const int16_t cal_1bca0 = 5800; /* 0x1bca0 */
const int16_t cal_1bca2 = 32767; /* 0x1bca2 */
const int16_t cal_1bca4 = 32766; /* 0x1bca4 */
const int16_t cal_1bca6 = 6300; /* 0x1bca6 */
const int16_t cal_1bca8 = 5800; /* 0x1bca8 */
const int16_t cal_1bcaa = -32768; /* 0x1bcaa */
const int8_t cal_1bcac = 0; /* 0x1bcac */
const int16_t cal_discharge_permit_enter = 2000; /* 0x1bcae [verified] W */
const int16_t cal_discharge_permit_stay = 1500; /* 0x1bcb0 [verified] W */
const int16_t cal_1bcb2 = 5; /* 0x1bcb2 */
const int16_t cal_1bcb4 = 3; /* 0x1bcb4 */
const int16_t cal_1bcb6 = 3000; /* 0x1bcb6 */
const int16_t cal_1bcb8 = 2600; /* 0x1bcb8 */
const int16_t cal_1bcba = 1100; /* 0x1bcba */
const int16_t cal_1bcbc = 1100; /* 0x1bcbc */
const int16_t cal_1bcbe = 900; /* 0x1bcbe */
const int16_t cal_1bcc0 = 1100; /* 0x1bcc0 */
const int16_t cal_1bcc2 = 1100; /* 0x1bcc2 */
const int16_t cal_1bcc4 = 1200; /* 0x1bcc4 */
const int16_t cal_1bcc6 = 1100; /* 0x1bcc6 */
const int16_t cal_1bcc8 = 20; /* 0x1bcc8 */
const int16_t cal_1bcca = 667; /* 0x1bcca */
const int16_t cal_1bccc = 622; /* 0x1bccc */
const int16_t cal_1bcce = 7500; /* 0x1bcce */
const int16_t cal_1bcd0 = 6500; /* 0x1bcd0 */
const int16_t cal_1bcd2 = 50; /* 0x1bcd2 */
const int16_t cal_1bcd4 = 900; /* 0x1bcd4 */
const int16_t cal_1bcd6 = 1300; /* 0x1bcd6 */
const int16_t cal_1bcd8 = 1100; /* 0x1bcd8 */
const int16_t cal_1bcda = 1250; /* 0x1bcda */
const int16_t cal_1bcdc = 1150; /* 0x1bcdc */
const int16_t cal_1bcde = 3000; /* 0x1bcde */
const int16_t cal_1bce0 = 5; /* 0x1bce0 */
const int16_t cal_1bce2 = 1050; /* 0x1bce2 */
const int16_t cal_1bce4 = 500; /* 0x1bce4 */
const int16_t cal_1bce6 = 700; /* 0x1bce6 */
const int16_t cal_1bce8 = 500; /* 0x1bce8 */
const int16_t cal_1bcea = 200; /* 0x1bcea */

/* ===== GLOBALS USED ===== */
extern short coolant_temp_inf; /* 0xffff45f2 [inferred] 0.1 C */
extern short motor_rpm; /* 0xffff4628 [verified] 0x111 B0B1 */
extern short battery_discharge_limit_179; /* 0xffff4642 [verified] 0x179 B2B3, W */
extern short soc; /* 0xffff4646 [verified] 0x231 B2B3, 0.01 % */
extern short temperature_307_inf; /* 0xffff4652 [inferred] 0x307 B1 * 10 - 400, 0.1 C */
extern short engine_rpm; /* 0xffff4832 [verified] crank speed */
extern short vehicle_speed; /* 0xffff48b0 [verified] km/h */
extern short engine_rpm_ima_inf; /* 0xffff5712 [inferred] */
extern short torque_request_idle; /* 0xffff57ee [verified] used in mode 0x22 */
extern short torque_request_auto_stop; /* 0xffff57fa [verified] used in mode 0x23 */
extern short torque_request_start; /* 0xffff5824 [verified] used in mode 0x21 */
extern short torque_request_drive; /* 0xffff592c [verified] used in mode 0x40, 0.02 Nm */
extern short torque_request_115; /* 0xffff5942 [verified] final request, 0x115 B1B2, 0.02 Nm */
extern byte brake_switch; /* 0xffff6b46 [verified] sent as F-CAN 0x17C B4 b0 */
extern byte pedal_pressed; /* 0xffff7802 [verified] */
extern byte mode_start_request_inf; /* 0xffff78c0 [inferred] */
extern byte mode_drive_request_inf; /* 0xffff78c6 [inferred] */
extern byte ima_mode; /* 0xffff78d0 [verified] 0x115 B0 */
extern byte select_torque_idle; /* 0xffff78d2 [verified] */
extern byte select_torque_drive; /* 0xffff78d3 [verified] */
extern byte select_torque_start; /* 0xffff78d4 [verified] */
extern byte select_torque_auto_stop; /* 0xffff78e2 [verified] */
extern byte torque_request_zero; /* 0xffff793c [verified] */
extern byte discharge_allowance_ok; /* 0xffff794b [verified] 0x179 B2B3 above cal 0x1BCAE */
extern byte force_charge_inf; /* 0xffff7953 [inferred] */

/* ===== OTHER FUNCTIONS CALLED ===== */
int abs_s16(int x);
int min_s(int a,int b);
int any_flag_in_list(undefined4 *param_1);
void ican_task(void);
void FUN_00082194(void);
void ima_torque_limits(void);
void battery_power_limits(void);
int ima_manager_step_2_inf(void);
uint FUN_00084bb8(void);
void FUN_00084d30(void);
void ima_mode_inputs_inf(void);
undefined4 FUN_0008589c(void);
undefined4 FUN_000858d4(void);
uint ima_mode_state_machine(void);
void FUN_00085bd0(void);
void ima_torque_idle_start_stop(void);
void ima_torque_drive(void);
void FUN_0008959a(void);
void FUN_000895b4(void);
void torque_windows(void);
void ima_manager(void);
