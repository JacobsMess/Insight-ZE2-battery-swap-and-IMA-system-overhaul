/* BECM_9_state_machine_and_faults. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: tick_1ms_isr, background_dispatch, battery_control_10ms, battery_state_10ms, battery_state_inputs, battery_state_machine, current_vs_mcm_check, voltage_vs_mcm_check, current_stuck_check, over_temperature_check, temperature_sensor_check, battery_deterioration_check, battery_deterioration_limits_inf, battery_deterioration_voltage_inf, usable_capacity_check, charge_state_check_inf, dtc_fail, dtc_pass, dtc_active, battery_fan_100ms, battery_fan_level */

/* ===== FUNCTIONS ===== */
/* ---- tick_1ms_isr at 0x3d284, called by: nothing found */
/* [verified] 1 ms tick (log-checked: 0x179 every 10 ms). Starts the 5, 10, 100, 200 and 1000 ms
  work */

void tick_1ms_isr(void)

{
 byte bVar1;
 undefined4 uVar2;
 
 uVar2 = set_interrupt_mask(0);
 bVar1 = TIOIR1;
 TIOIR1 = bVar1 | 0xf2;
 uVar2 = set_interrupt_mask(uVar2);
 FUN_0004b1f8(uVar2);
 FUN_00046d54();
 if (DAT_008085aa != '\0') {
  if (DAT_008085a8 != 0) {
   DAT_008085a8 = DAT_008085a8 + -1;
  }
  if (DAT_008085a8 == 0) {
   bVar1 = ISIO0TXCR;
   ISIO0TXCR = bVar1 | 0x10;
   DAT_008085aa = '\0';
  }
 }
 FUN_00055df8();
 DAT_00807978 = DAT_00807978 + 1;
 if (4 < DAT_00807978) {
  DAT_00807978 = 0;
  bVar1 = TOPIR1;
  TOPIR1 = bVar1 & 0xdf;
 }
 DAT_0080797a = DAT_0080797a + 1;
 if (9 < DAT_0080797a) {
  DAT_0080797a = 0;
  bVar1 = TOPIR2;
  TOPIR2 = bVar1 & 0xfe | 0x30;
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 & 0xfe | 0xf0;
 }
 DAT_0080797c = DAT_0080797c + 1;
 if (99 < DAT_0080797c) {
  DAT_0080797c = 0;
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 & 0xfd | 0xf0;
 }
 DAT_0080797e = DAT_0080797e + 1;
 if (999 < DAT_0080797e) {
  DAT_0080797e = 0;
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 & 0xfb | 0xf0;
 }
 DAT_00807980 = DAT_00807980 + 1;
 if (199 < DAT_00807980) {
  DAT_00807980 = 0;
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 & 0xf7 | 0xf0;
 }
 DAT_00807982 = DAT_00807982 + 1;
 if (199 < DAT_00807982) {
  DAT_00807982 = 0;
  DAT_00808638 = 1;
 }
 return;
}

/* ---- background_dispatch at 0x3d548, called by: nothing found */
/* [verified] runs the 10 ms, 100 ms, 1 s and 200 ms jobs in that priority */

void background_dispatch(void)

{
 byte bVar1;
 undefined4 uVar2;
 
 bVar1 = TIOIR0;
 if ((bVar1 & 1) == 0) {
  uVar2 = set_interrupt_mask(0);
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 | 0xf1;
  uVar2 = set_interrupt_mask(uVar2);
  control_10ms(uVar2);
 }
 else if ((bVar1 & 2) == 0) {
  uVar2 = set_interrupt_mask(0);
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 | 0xf2;
  uVar2 = set_interrupt_mask(uVar2);
  task_100ms(uVar2);
 }
 else if ((bVar1 & 4) == 0) {
  uVar2 = set_interrupt_mask(0);
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 | 0xf4;
  uVar2 = set_interrupt_mask(uVar2);
  task_1s(uVar2);
 }
 else if ((bVar1 & 8) == 0) {
  uVar2 = set_interrupt_mask(0);
  bVar1 = TIOIR0;
  TIOIR0 = bVar1 | 0xf8;
  uVar2 = set_interrupt_mask(uVar2);
  FUN_0003d6b0(uVar2);
 }
 return;
}

/* ---- battery_control_10ms at 0x30ac4, called by: FUN_00055ddc */
/* [verified] order: pack values, state, SOC inputs, limits, final limits for CAN */

void battery_control_10ms(void)

{
 pack_measurements_10ms();
 FUN_0001f588();
 dcdc_10ms_inf();
 FUN_000278b4();
 battery_state_10ms();
 FUN_000276f0((int)DAT_00805936);
 FUN_00027c94();
 soc_inputs_10ms();
 power_limits_10ms();
 FUN_0001586c();
 contactor_state_machine_10ms_inf((int)DAT_00805933);
 FUN_000308d4((int)DAT_00805938,(int)DAT_00805937);
 dcdc_monitor_10ms_inf((int)DAT_00805934);
 FUN_0001dc78((int)DAT_00805935);
 final_limits_10ms((int)limits_to_zero);
 FUN_0001dc44();
 battery_history_10ms();
 return;
}

/* ---- battery_state_10ms at 0x30e54, called by: battery_control_10ms */
/* [verified]  */

void battery_state_10ms(void)

{
 FUN_000308f0();
 battery_state_inputs();
 battery_state_machine();
 return;
}

/* ---- battery_state_inputs at 0x310bc, called by: battery_state_10ms */
/* [verified]  */

void battery_state_inputs(void)

{
 char cVar1;
 char acStack_c [4];
 undefined2 auStack_8 [2];
 char acStack_4 [4];
 
 acStack_4[0] = '\0';
 auStack_8[0] = 0;
 acStack_c[0] = '\0';
 cVar1 = FUN_000561bc();
 if (cVar1 == '\x02') {
  state_fault_request = 1;
 }
 else {
  get_0x115_b6(&DAT_00805946,acStack_4);
  if ((acStack_4[0] == '\x01') && (DAT_00805946 == -0x80)) {
   state_fault_request = 1;
  }
  else {
   state_fault_request = 0;
  }
 }
 state_ignition_on_inf = FUN_000525dc();
 get_battery_current(auStack_8,acStack_c);
 if ((acStack_c[0] == '\0') || (acStack_c[0] == '\x02')) {
  DAT_00805942 = 0;
 }
 else {
  DAT_00805942 = 1;
 }
 DAT_00805941 = FUN_0002177c();
 DAT_00805944 = FUN_00056230();
 DAT_00805940 = (DAT_00805941 & DAT_00805942 & DAT_00805944 == '\0') != 0;
 DAT_00805943 = FUN_000218b8();
 DAT_00805945 = FUN_000168c0();
 state_battery_ready_inf = (DAT_00805945 & DAT_00805943) != 0;
 return;
}

/* ---- battery_state_machine at 0x30b70, called by: battery_state_10ms */
/* [verified] sent in 0x179 B5. 3 = running (the only state in the drive log), 4 = switching off
  (power limits go to zero), 6 = fault or stop request, 0 = off. 1, 2 and 5 are start-up and
  shut-down steps (inferred) */

void battery_state_machine(void)

{
 byte bStack_4;
 
 if (battery_state == 6) {
  DAT_00805937 = 1;
  DAT_00805938 = 0;
  DAT_00805936 = 1;
  DAT_00805933 = 0;
  DAT_00805934 = 1;
  DAT_00805935 = 0;
  limits_to_zero = 0;
  DAT_0080593a = 0;
  bStack_4 = FUN_00031044();
 }
 else if (battery_state == 5) {
  DAT_00805937 = 0;
  DAT_00805938 = 0;
  DAT_00805936 = 1;
  DAT_00805933 = 0;
  DAT_00805934 = 0;
  DAT_00805935 = 0;
  limits_to_zero = 0;
  DAT_0080593a = 0;
  bStack_4 = FUN_00030f78();
 }
 else if (battery_state == 4) {
  DAT_00805937 = 1;
  DAT_00805938 = 1;
  DAT_00805936 = 1;
  DAT_00805933 = 1;
  DAT_00805934 = 0;
  DAT_00805935 = 1;
  limits_to_zero = 1;
  DAT_0080593a = 0;
  bStack_4 = FUN_00030eb8();
 }
 else if (battery_state == 3) {
  DAT_00805937 = 1;
  DAT_00805938 = 1;
  DAT_00805936 = 1;
  DAT_00805933 = 1;
  DAT_00805934 = 1;
  DAT_00805935 = 1;
  limits_to_zero = 0;
  DAT_0080593a = 1;
  bStack_4 = FUN_00030e68();
 }
 else if (battery_state == 2) {
  DAT_00805937 = 0;
  DAT_00805938 = 0;
  DAT_00805936 = 1;
  DAT_00805933 = 1;
  DAT_00805934 = 0;
  DAT_00805935 = 0;
  limits_to_zero = 0;
  DAT_0080593a = 0;
  bStack_4 = FUN_00030fcc();
 }
 else if (battery_state == 1) {
  DAT_00805937 = 0;
  DAT_00805938 = 0;
  DAT_00805936 = 0;
  DAT_00805933 = 0;
  DAT_00805934 = 0;
  DAT_00805935 = 0;
  limits_to_zero = 0;
  DAT_0080593a = 0;
  bStack_4 = FUN_0003106c();
 }
 else {
  DAT_00805937 = 0;
  DAT_00805938 = 0;
  DAT_00805936 = 0;
  DAT_00805933 = 0;
  DAT_00805934 = 0;
  DAT_00805935 = 0;
  limits_to_zero = 0;
  DAT_0080593a = 0;
  bStack_4 = FUN_0003101c();
 }
 if (battery_state != bStack_4) {
  FUN_00030e1c(battery_state,bStack_4);
  battery_state = bStack_4;
 }
 set_battery_state(bStack_4);
 return;
}

/* ---- current_vs_mcm_check at 0x1b638, called by: FUN_0001dc44 */
/* [verified] battery current against the motor ECU's DC current, fault 0x24 */

void current_vs_mcm_check(void)

{
 char cVar2;
 int iVar1;
 char acStack_10 [4];
 short asStack_c [2];
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 asStack_c[0] = 0;
 acStack_10[0] = '\0';
 current_stuck_check();
 get_inverter_dc_current(asStack_4,acStack_8);
 get_battery_current(asStack_c,acStack_10);
 cVar2 = FUN_000168d4();
 iVar1 = low_pass_q8(DAT_008045b2 * 0x100 + (int)DAT_008045ba,(int)asStack_c[0],(uint)cal_10ad8);
 DAT_008045b2 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
 DAT_008045ba = (short)(iVar1 % 0x100);
 iVar1 = low_pass_q8(DAT_008045b4 * 0x100 + (int)DAT_008045bc,(int)asStack_4[0],(uint)cal_10ada);
 DAT_008045b4 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
 DAT_008045bc = (short)(iVar1 % 0x100);
 if (((acStack_10[0] == '\x01') && (acStack_8[0] == '\x01')) && (cVar2 != '\0')) {
  if (((int)DAT_008045b2 - (int)DAT_008045b4 < (int)cal_10ad4) ||
    ((int)cal_10ad2 < (int)DAT_008045b2 - (int)DAT_008045b4)) {
   if (DAT_008045b6 < cal_10ad6) {
    DAT_008045b6 = DAT_008045b6 + 1;
   }
   else {
    DAT_008045b6 = 0;
    DAT_008056b9 = 0;
    DAT_008056b7 = '\x01';
   }
   DAT_008045b8 = 0;
  }
  else {
   DAT_008045b6 = 0;
   if (DAT_008056b8 == '\0') {
    DAT_008045b0 = DAT_008045b2;
    DAT_008056b8 = '\x01';
   }
   iVar1 = abs_s32((int)DAT_008045b4);
   if (cal_10ace < iVar1) {
    iVar1 = abs_s32((int)DAT_008045b2 - (int)DAT_008045b0);
    if (iVar1 < cal_10ad0) {
     DAT_008045b8 = 0;
    }
    else if (DAT_008045b8 < cal_10ad6) {
     DAT_008045b8 = DAT_008045b8 + 1;
    }
    else {
     DAT_008056b9 = 1;
     DAT_008045b8 = 0;
     DAT_008056b7 = '\0';
     dtc_pass(0x24);
    }
   }
   else {
    DAT_008045b8 = 0;
   }
  }
  if (DAT_008056b5 == '\0' && DAT_008056b7 == '\0') {
   DAT_008056b6 = 0;
  }
  else {
   DAT_008056b6 = 1;
   dtc_fail(0x24);
  }
 }
 else {
  DAT_008045b6 = 0;
  DAT_008045b8 = 0;
 }
 return;
}

/* ---- voltage_vs_mcm_check at 0x1c974, called by: FUN_0001dc44 */
/* [verified] pack voltage against the motor ECU's, fault 0x23 */

void voltage_vs_mcm_check(void)

{
 int iVar1;
 int iVar2;
 
 FUN_0001cb98();
 if (DAT_008056e1 == '\0') {
  DAT_008056e3 = 0;
  DAT_00808374 = cal_10b12;
  DAT_00804612 = 0;
 }
 else {
  iVar1 = abs_s32((int)DAT_0080460a - (int)DAT_00804608);
  if (iVar1 < cal_10b18) {
   if (DAT_00808374 == 0) {
    DAT_008056e3 = 0;
    if (DAT_008056e4 == '\0') {
     DAT_0080460e = DAT_0080460a;
     DAT_0080460c = DAT_00804608;
     DAT_008056e4 = '\x01';
    }
    iVar1 = sat_s16((int)DAT_0080460a - (int)DAT_0080460e);
    iVar1 = abs_s16((int)(short)iVar1);
    iVar2 = sat_s16((int)DAT_00804608 - (int)DAT_0080460c);
    iVar2 = abs_s16((int)(short)iVar2);
    if (((short)iVar1 < cal_10b16) || ((short)iVar2 < cal_10b14)) {
     DAT_00804612 = 0;
    }
    else if (DAT_00804612 < cal_10b1a) {
     DAT_00804612 = DAT_00804612 + 1;
    }
    else {
     DAT_008056e5 = 1;
     dtc_pass(0x23);
    }
    DAT_00804610 = 0;
    DAT_008056e2 = 0;
   }
   else {
    DAT_008056e2 = 0;
   }
  }
  else {
   DAT_008056e3 = 1;
   DAT_00808374 = cal_10b12;
   DAT_008056e4 = '\0';
   DAT_00804612 = 0;
   if (DAT_00804610 < cal_10b1a) {
    DAT_00804610 = DAT_00804610 + 1;
    DAT_008056e2 = 0;
   }
   else {
    DAT_008056e2 = 1;
    DAT_008056e5 = 0;
    dtc_fail(0x23);
   }
  }
 }
 return;
}

/* ---- current_stuck_check at 0x1cc7c, called by: current_vs_mcm_check */
/* [verified]  */

void current_stuck_check(void)

{
 char cVar2;
 int iVar1;
 short asStack_10 [2];
 short asStack_c [2];
 char acStack_8 [4];
 char acStack_4 [4];
 
 acStack_4[0] = '\0';
 acStack_8[0] = '\0';
 asStack_c[0] = 0;
 asStack_10[0] = 0;
 get_battery_current(asStack_c,acStack_4);
 get_torque_request(asStack_10,acStack_8);
 cVar2 = FUN_000168c0();
 if (((acStack_4[0] == '\x01') && (acStack_8[0] == '\x01')) && (cVar2 != '\0')) {
  iVar1 = low_pass_q8(DAT_00804616 * 0x100 + (int)DAT_0080461a,(int)asStack_c[0],(uint)cal_10b28);
  DAT_00804616 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
  DAT_0080461a = (short)(iVar1 % 0x100);
  if (DAT_008056e6 == '\0') {
   DAT_00804614 = asStack_c[0];
   DAT_008056e6 = '\x01';
  }
  if (cal_10b24 < asStack_10[0]) {
   iVar1 = abs_s32((int)DAT_00804616 - (int)DAT_00804614);
   iVar1 = sat_s16(iVar1);
   if (cal_10b22 < (short)iVar1) {
    DAT_00804618 = 0;
    DAT_008056b5 = 0;
   }
   else if (DAT_00804618 < cal_10b26) {
    DAT_00804618 = DAT_00804618 + 1;
    DAT_008056b5 = 0;
   }
   else {
    DAT_00804618 = 0;
    DAT_008056b5 = 1;
   }
  }
  else {
   DAT_00804618 = 0;
  }
 }
 else {
  DAT_00804618 = 0;
 }
 return;
}

/* ---- over_temperature_check at 0x1b95c, called by: FUN_0001dc5c */
/* [verified] 75.0 degC, fault 0x2D */

void over_temperature_check(void)

{
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_temperature_max(asStack_4,acStack_8);
 if (acStack_8[0] == '\x01') {
  if (asStack_4[0] < cal_over_temperature_dtc) {
   DAT_00808470 = cal_10adc;
   if (DAT_00808472 == 0) {
    DAT_008056ba = 1;
    dtc_pass(0x2d);
   }
  }
  else {
   DAT_00808472 = cal_10adc;
   if (DAT_00808470 == 0) {
    DAT_008056ba = 0;
    dtc_fail(0x2d);
   }
  }
 }
 else {
  DAT_00808470 = cal_10adc;
  DAT_00808472 = cal_10adc;
 }
 return;
}

/* ---- temperature_sensor_check at 0x1ba58, called by: FUN_0001dc5c */
/* [verified] fault 0x2C */

void temperature_sensor_check(void)

{
 int iStack_38;
 short asStack_34 [10];
 int iStack_20;
 char acStack_1c [4];
 undefined2 auStack_18 [2];
 char acStack_14 [4];
 undefined2 auStack_10 [2];
 char acStack_c [4];
 undefined2 auStack_8 [2];
 char acStack_4 [4];
 
 acStack_4[0] = '\0';
 auStack_8[0] = 0;
 acStack_c[0] = '\0';
 auStack_10[0] = 0;
 acStack_14[0] = '\0';
 auStack_18[0] = 0;
 acStack_1c[0] = '\0';
 iStack_20 = 0;
 FUN_0002082c(asStack_34,acStack_4);
 FUN_0001adec(auStack_8,acStack_c);
 get_motor_speed(auStack_10,acStack_14);
 get_vehicle_speed(auStack_18,acStack_1c);
 for (iStack_38 = 0; iStack_38 < cal_temp_sensor_count; iStack_38 = iStack_38 + 1) {
  temp_sensor_checked[iStack_38] = asStack_34[iStack_38];
 }
 DAT_008045c6 = auStack_8[0];
 DAT_008045c8 = auStack_10[0];
 DAT_008045ca = auStack_18[0];
 if ((((acStack_4[0] == '\x01') && (acStack_c[0] == '\x01')) && (acStack_14[0] == '\x01')) &&
   (acStack_1c[0] == '\x01')) {
  DAT_008056bf = 1;
  if (DAT_008056bb == '\0') {
   if (DAT_008056cb == '\0') {
    temperature_fault_power_cap();
    if (DAT_008056bc == '\0') {
     sensor_fault_cap_active = 0;
     DAT_008056cc = 0;
     DAT_008056c0 = '\0';
    }
    else {
     sensor_fault_cap_active = 1;
     if (DAT_008056c0 == '\0') {
      for (iStack_38 = 0; iStack_38 < cal_temp_sensor_count; iStack_38 = iStack_38 + 1) {
       if ((temp_sensor_checked[iStack_38] < cal_temp_high_cap_on) &&
         (cal_temp_low_cap_off < temp_sensor_checked[iStack_38])) {
        (&DAT_008056c1)[iStack_38] = 0;
       }
       else {
        (&DAT_008056c1)[iStack_38] = 1;
       }
      }
      DAT_008056c0 = '\x01';
      DAT_008056cc = 1;
      DAT_008045c4 = cal_10ae0;
      DAT_008045c2 = 0;
     }
     else {
      FUN_0001daa0();
      DAT_008056cc = 0;
      if (((0 < DAT_008045c0) || (0 < DAT_008045be)) && (DAT_008045c4 < 0x7fff)) {
       DAT_008045c4 = DAT_008045c4 + 1;
      }
      if (DAT_008056bd != '\0') {
       DAT_008056c0 = '\0';
      }
     }
    }
   }
   else {
    DAT_008056cc = 0;
    DAT_008056c0 = '\0';
   }
   DAT_008056ce = FUN_0001d3ec();
   if (DAT_008056ce == '\0') {
    if (DAT_008056c0 == '\0') {
     iStack_20 = 1;
    }
    else if (DAT_008045c2 < DAT_008045c4) {
     DAT_008045c2 = DAT_008045c2 + 1;
    }
    else {
     FUN_0001d678();
     if (DAT_008056bb == '\0') {
      iStack_20 = 1;
     }
     else {
      DAT_008056cd = 0;
      DAT_008056ce = '\0';
      DAT_008056cb = '\x01';
      dtc_fail(0x2c);
     }
    }
   }
   else {
    DAT_008056cd = 1;
    DAT_008056cb = '\0';
    dtc_pass(0x2c);
   }
  }
  else {
   iStack_20 = 1;
  }
 }
 else {
  DAT_008056bf = 0;
  iStack_20 = 1;
 }
 if (iStack_20 == 1) {
  DAT_008045c2 = 0;
  DAT_008056c0 = '\0';
  sensor_fault_cap_active = 0;
  for (iStack_38 = 0; iStack_38 < cal_temp_sensor_count; iStack_38 = iStack_38 + 1) {
   (&DAT_008056c1)[iStack_38] = 0;
  }
 }
 FUN_0001cfe8();
 return;
}

/* ---- battery_deterioration_check at 0x1c500, called by: FUN_0001dc44 */
/* [verified] fault 0x2E */

void battery_deterioration_check(void)

{
 bool bVar1;
 bool bStack_10;
 
 battery_deterioration_voltage_inf();
 battery_deterioration_limits_inf();
 if ((DAT_008056d0 & DAT_008056d3) == 0) {
  if (DAT_008056d2 == '\0' && DAT_008056cf == '\0') {
   bStack_10 = false;
   bVar1 = false;
  }
  else {
   dtc_fail(0x2e);
   bStack_10 = true;
   bVar1 = false;
  }
 }
 else {
  dtc_pass(0x2e);
  bStack_10 = false;
  bVar1 = true;
 }
 bStack_10 = bStack_10 || bVar1;
 report_monitor_done(0x4a,(DAT_008056d1 & DAT_008056d4) != 0,bStack_10);
 return;
}

/* ---- battery_deterioration_limits_inf at 0x1befc, called by: battery_deterioration_check */
/* [inferred]  */

void battery_deterioration_limits_inf(void)

{
 byte bVar1;
 undefined1 uStack_5c;
 undefined1 uStack_58;
 int iStack_54;
 byte bStack_50;
 undefined1 auStack_48 [12];
 short asStack_3c [6];
 byte abStack_30 [4];
 char acStack_2c [4];
 char acStack_28 [4];
 char acStack_24 [4];
 short asStack_20 [2];
 char acStack_1c [4];
 undefined2 auStack_18 [2];
 char acStack_14 [4];
 short asStack_10 [2];
 char acStack_c [4];
 short asStack_8 [2];
 char cStack_4;
 
 cStack_4 = '\0';
 asStack_8[0] = 0;
 acStack_c[0] = '\0';
 asStack_10[0] = 0;
 acStack_14[0] = '\0';
 auStack_18[0] = 0;
 acStack_1c[0] = '\0';
 asStack_20[0] = 0;
 acStack_24[0] = '\0';
 acStack_28[0] = '\0';
 acStack_2c[0] = '\0';
 abStack_30[0] = 0;
 get_battery_current_filtered(asStack_8,acStack_c);
 get_temperature_min(asStack_10,acStack_14);
 get_block_voltage_min(auStack_18,acStack_1c);
 get_pack_voltage(asStack_20,acStack_24);
 get_group_voltage_spread(asStack_3c,auStack_48,acStack_28);
 undervoltage_flags(acStack_2c,abStack_30);
 bVar1 = block_overvoltage_active();
 if ((((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) && (acStack_24[0] == '\x01')) &&
   ((acStack_1c[0] == '\x01' && (acStack_28[0] == '\x01')))) {
  DAT_008056d1 = 1;
  if (asStack_10[0] < cal_10ae8) {
   cStack_4 = '\x01';
  }
  else {
   if (bVar1 == 0) {
    if (DAT_008045e2 != 0) {
     DAT_008045e2 = DAT_008045e2 - 1;
    }
    if (DAT_008045e2 == 0) {
     DAT_008045e0 = cal_10af2;
    }
   }
   else {
    if (((cal_10ae2 <= asStack_8[0]) && (asStack_20[0] <= cal_10aea)) && (DAT_008045e0 != 0)) {
     DAT_008045e0 = DAT_008045e0 - 1;
    }
    DAT_008045e2 = cal_10af4;
   }
   if (acStack_2c[0] == '\0') {
    if (DAT_008045e6 != 0) {
     DAT_008045e6 = DAT_008045e6 - 1;
    }
    if (DAT_008045e6 == 0) {
     DAT_008045e4 = cal_10af6;
    }
   }
   else {
    if (((asStack_8[0] <= cal_10ae4) && (cal_10aec <= asStack_20[0])) && (DAT_008045e4 != 0)) {
     DAT_008045e4 = DAT_008045e4 - 1;
    }
    DAT_008045e6 = cal_10af8;
   }
   bStack_50 = 0;
   for (iStack_54 = 0; iStack_54 < cal_group_count; iStack_54 = iStack_54 + 1) {
    if (cal_10af0 <= asStack_3c[iStack_54]) {
     bStack_50 = 1;
    }
   }
   if ((bStack_50 & abStack_30[0]) == 0) {
    if (DAT_008045ea != 0) {
     DAT_008045ea = DAT_008045ea - 1;
    }
    if (DAT_008045ea == 0) {
     DAT_008045e8 = cal_10afa;
    }
   }
   else {
    if (((asStack_8[0] <= cal_10ae6) && (cal_10aee <= asStack_20[0])) && (DAT_008045e8 != 0)) {
     DAT_008045e8 = DAT_008045e8 - 1;
    }
    DAT_008045ea = cal_10afc;
   }
   if ((abStack_30[0] & bVar1 & bStack_50) == 0) {
    if (DAT_008045ee != 0) {
     DAT_008045ee = DAT_008045ee - 1;
    }
    if (DAT_008045ee == 0) {
     DAT_008045ec = cal_10afe;
    }
   }
   else {
    if (DAT_008045ec != 0) {
     DAT_008045ec = DAT_008045ec - 1;
    }
    DAT_008045ee = cal_10b00;
   }
  }
 }
 else {
  DAT_008056d1 = 0;
  cStack_4 = '\x01';
 }
 if (cStack_4 != '\0') {
  DAT_008045e0 = cal_10af2;
  DAT_008045e4 = cal_10af6;
  DAT_008045e8 = cal_10afa;
  DAT_008045ec = cal_10afe;
  DAT_008045e2 = cal_10af4;
  DAT_008045e6 = cal_10af8;
  DAT_008045ea = cal_10afc;
  DAT_008045ee = cal_10b00;
 }
 if (((DAT_008045e2 == 0) && (DAT_008045e6 == 0)) && ((DAT_008045ea == 0 && (DAT_008045ee == 0))))
 {
  uStack_58 = 1;
  uStack_5c = 0;
 }
 else {
  uStack_58 = 0;
  if ((((DAT_008045e0 == 0) || (DAT_008045e4 == 0)) || (DAT_008045e8 == 0)) || (DAT_008045ec == 0)
    ) {
   uStack_5c = 1;
  }
  else {
   uStack_5c = 0;
  }
 }
 DAT_008056d0 = uStack_58;
 DAT_008056cf = uStack_5c;
 return;
}

/* ---- battery_deterioration_voltage_inf at 0x1c5e0, called by: battery_deterioration_check */
/* [inferred]  */

void battery_deterioration_voltage_inf(void)

{
 bool bVar1;
 int iStack_4c;
 undefined1 auStack_44 [12];
 short asStack_38 [6];
 undefined1 uStack_2c;
 undefined1 uStack_28;
 char acStack_24 [4];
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
 acStack_24[0] = '\0';
 uStack_28 = 0;
 uStack_2c = 1;
 get_battery_current_filtered(asStack_4,acStack_8);
 get_temperature_min(asStack_c,acStack_10);
 get_block_voltage_min(asStack_14,acStack_18);
 get_soc(asStack_1c,acStack_20);
 get_group_voltage_spread(asStack_38,auStack_44,acStack_24);
 bVar1 = false;
 if ((((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) && (acStack_18[0] == '\x01')) &&
   ((acStack_20[0] == '\x01' && (acStack_24[0] == '\x01')))) {
  DAT_008056d4 = 1;
  if (((asStack_4[0] < cal_10b04) || (cal_10b02 < asStack_4[0])) ||
    ((asStack_c[0] < cal_10b08 || ((asStack_14[0] < cal_10b0a || (cal_10b06 < asStack_1c[0]))))))
  {
   bVar1 = true;
  }
 }
 else {
  DAT_008056d4 = 0;
  bVar1 = true;
 }
 if (bVar1) {
  for (iStack_4c = 0; iStack_4c < cal_group_count; iStack_4c = iStack_4c + 1) {
   *(undefined2 *)(&DAT_008045fc + iStack_4c * 2) = 0;
   *(undefined2 *)(&DAT_008045f0 + iStack_4c * 2) = 0;
   (&DAT_008056db)[iStack_4c] = 0;
   (&DAT_008056d5)[iStack_4c] = 0;
  }
  uStack_2c = 0;
 }
 else {
  for (iStack_4c = 0; iStack_4c < cal_group_count; iStack_4c = iStack_4c + 1) {
   if (asStack_38[iStack_4c] < cal_10b0c) {
    *(undefined2 *)(&DAT_008045f0 + iStack_4c * 2) = 0;
    if (*(ushort *)(&DAT_008045fc + iStack_4c * 2) < cal_10b10) {
     *(short *)(&DAT_008045fc + iStack_4c * 2) = *(short *)(&DAT_008045fc + iStack_4c * 2) + 1;
    }
    else {
     (&DAT_008056db)[iStack_4c] = 1;
     (&DAT_008056d5)[iStack_4c] = 0;
    }
   }
   else {
    *(undefined2 *)(&DAT_008045fc + iStack_4c * 2) = 0;
    if (*(ushort *)(&DAT_008045f0 + iStack_4c * 2) < cal_10b0e) {
     *(short *)(&DAT_008045f0 + iStack_4c * 2) = *(short *)(&DAT_008045f0 + iStack_4c * 2) + 1;
    }
    else {
     (&DAT_008056db)[iStack_4c] = 0;
     (&DAT_008056d5)[iStack_4c] = 1;
     uStack_28 = 1;
    }
   }
   if ((&DAT_008056db)[iStack_4c] == '\0') {
    uStack_2c = 0;
   }
  }
 }
 DAT_008056d2 = uStack_28;
 DAT_008056d3 = uStack_2c;
 return;
}

/* ---- usable_capacity_check at 0x1af24, called by: FUN_0001dc5c */
/* [verified] fault 0x2F */

void usable_capacity_check(void)

{
 short sVar3;
 int iVar1;
 int iVar2;
 char acStack_18 [4];
 short asStack_14 [2];
 char acStack_10 [4];
 undefined1 auStack_c [4];
 short sStack_8;
 char acStack_4 [4];
 
 sStack_8 = get_usable_soc_width_inf(acStack_4);
 if (acStack_4[0] != '\0') {
  if (cal_10aa0 < sStack_8) {
   DAT_008056b0 = '\x01';
  }
  else {
   dtc_fail(0x2f);
   DAT_008056af = 1;
   DAT_008056b0 = '\0';
  }
 }
 get_soc(auStack_c,acStack_10);
 get_soc_current(asStack_14,acStack_18);
 sVar3 = get_charge_efficiency();
 if ((acStack_10[0] == '\x01') && (acStack_18[0] == '\x01')) {
  if (asStack_14[0] < 0) {
   DAT_008044a0 = add_sat_s32(DAT_008044a0,-(((int)sVar3 * (int)asStack_14[0]) / 10000));
  }
  else {
   DAT_008044a0 = add_sat_s32(DAT_008044a0,-(int)asStack_14[0]);
  }
  iVar1 = mul_div(DAT_008044a0,10000,cal_soc_capacity);
  if (DAT_008045a6 <= iVar1) {
   iVar2 = sat_s16(iVar1);
   DAT_008045a6 = (short)iVar2;
  }
  if (iVar1 <= DAT_008045a4) {
   iVar1 = sat_s16(iVar1);
   DAT_008045a4 = (short)iVar1;
  }
 }
 if ((int)cal_10aa0 <= (int)DAT_008045a6 - (int)DAT_008045a4) {
  DAT_008056ae = '\x01';
 }
 if (DAT_008056ae != '\0' || DAT_008056b0 != '\0') {
  dtc_pass(0x2f);
 }
 return;
}

/* ---- charge_state_check_inf at 0x1b0e0, called by: FUN_0001dc5c */
/* [inferred]  */

void charge_state_check_inf(void)

{
 int iVar1;
 int iVar2;
 bool bStack_48;
 int iStack_3c;
 undefined1 uStack_38;
 char acStack_34 [4];
 short asStack_30 [2];
 char acStack_2c [4];
 short asStack_28 [2];
 int iStack_24;
 char acStack_20 [4];
 short asStack_1c [2];
 char acStack_18 [4];
 short asStack_14 [2];
 char acStack_10 [4];
 short asStack_c [2];
 undefined4 uStack_8;
 char acStack_4 [4];
 
 uStack_8 = get_usable_soc_width_inf(acStack_4);
 get_vehicle_speed(asStack_c,acStack_10);
 get_soc(asStack_14,acStack_18);
 get_soc_current(asStack_1c,acStack_20);
 iStack_24 = get_charge_efficiency();
 get_temperature_max(asStack_28,acStack_2c);
 get_temperature_min(asStack_30,acStack_34);
 if ((((acStack_2c[0] == '\x01') && (acStack_34[0] == '\x01')) && (acStack_10[0] == '\x01')) &&
   ((acStack_18[0] == '\x01' && (acStack_20[0] == '\x01')))) {
  if (DAT_008056b1 == '\0') {
   if (DAT_008056b2 == '\0') {
    iStack_3c = (int)DAT_00808da8;
    if (asStack_1c[0] < 0) {
     DAT_00808d70 = add_sat_s32(DAT_00808d70,-((iStack_24 * asStack_1c[0]) / 10000));
    }
    else {
     DAT_00808d70 = add_sat_s32(DAT_00808d70,-(int)asStack_1c[0]);
    }
    iVar1 = mul_div(DAT_00808d70,10000,cal_soc_capacity);
    if (DAT_00808daa <= iVar1) {
     iVar2 = sat_s16(iVar1);
     DAT_00808daa = (short)iVar2;
     iStack_3c = iVar1;
    }
    if (iVar1 <= DAT_00808da8) {
     iStack_3c = iVar1;
    }
    iVar1 = sat_s16(iStack_3c);
    DAT_00808da8 = (short)iVar1;
    if ((DAT_008045ae < cal_soc_window_min) || (cal_soc_empty_mark < asStack_14[0])) {
     if ((int)DAT_00808daa - (int)DAT_00808da8 < (int)cal_10aa0) {
      uStack_38 = 0;
     }
     else {
      uStack_38 = 1;
      DAT_00808d70 = 0;
      DAT_00808daa = 0;
      DAT_00808da8 = 0;
      DAT_008045ac = cal_soc_empty_mark;
      DAT_008044a4 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
      DAT_008056b2 = '\x01';
     }
    }
    else {
     DAT_008056b4 = '\x01';
     uStack_38 = 1;
     DAT_00808d70 = 0;
     DAT_00808daa = 0;
     DAT_00808da8 = 0;
     DAT_008045ac = cal_soc_empty_mark;
     DAT_008044a4 = mul_div((int)cal_soc_empty_mark,cal_soc_capacity,10000);
     DAT_008056b2 = '\x01';
    }
   }
   else {
    uStack_38 = 1;
    if (((DAT_008056b4 == '\0') && (cal_soc_window_min <= DAT_008045ae)) &&
      (asStack_14[0] <= cal_soc_empty_mark)) {
     DAT_008056b3 = '\x01';
    }
   }
   if (DAT_008056b2 != '\0') {
    if ((cal_12b50 < asStack_28[0]) || (asStack_30[0] < cal_12b4e)) {
     DAT_008056b2 = '\0';
    }
    else {
     if (cal_10aa2 < asStack_c[0]) {
      if (asStack_1c[0] < cal_10aa4) {
       if (asStack_1c[0] < cal_10aa6) {
        DAT_008045aa = asStack_1c[0];
       }
       else {
        DAT_008045aa = cal_10aa6;
       }
      }
      else {
       iVar1 = lookup_1d(&map1d_10208,(int)DAT_008045ac);
       DAT_008045a8 = (short)iVar1;
       iVar1 = min((int)asStack_1c[0],(int)DAT_008045a8);
       DAT_008045aa = (short)iVar1;
      }
     }
     else if (cal_10aaa < DAT_008045ac) {
      DAT_008045aa = asStack_1c[0];
     }
     else {
      DAT_008045aa = cal_10aa8;
     }
     if (DAT_008045aa < 0) {
      iVar1 = mul_div((int)DAT_008045aa,iStack_24,10000);
      DAT_008044a4 = add_sat_s32(DAT_008044a4,-iVar1);
     }
     else {
      DAT_008044a4 = add_sat_s32(DAT_008044a4,-(int)DAT_008045aa);
     }
     iVar1 = mul_div(DAT_008044a4,10000,cal_soc_capacity);
     iVar1 = sat_s16(iVar1);
     DAT_008045ac = (short)iVar1;
     if ((DAT_008056b3 == '\0' && DAT_008056b4 == '\0') || (asStack_14[0] < cal_10aac)) {
      if ((DAT_008056b4 == '\0') && (cal_10aac <= DAT_008045ac)) {
       DAT_008056b1 = '\x01';
      }
     }
     else {
      DAT_008056b1 = '\x01';
     }
    }
   }
  }
  else {
   uStack_38 = 1;
  }
 }
 else {
  uStack_38 = 0;
 }
 DAT_008045ae = asStack_14[0];
 bStack_48 = DAT_008056b1 != '\0' || acStack_4[0] != '\0';
 report_monitor_done(0x4e,uStack_38,bStack_48);
 return;
}

/* ---- dtc_fail at 0x59cf0, called by: FUN_0001680c, FUN_0001683c, FUN_00016e08, FUN_00017554, FUN_00017690, FUN_000187e4, FUN_0001ce50, FUN_0001d18c, FUN_0004ee84, FUN_0004f6a8, FUN_0004fcc0, FUN_0004ff20 and 24 more */
/* [verified] marks fault n */

void dtc_fail(uint param_1)

{
 byte bVar1;
 byte bVar2;
 byte bStack_10;
 
 if (param_1 != 0xff) {
  bVar1 = dtc_state[param_1 * 4];
  bStack_10 = dtc_state[param_1 * 4 + 2];
  DAT_00807e47 = bVar1;
  FUN_0004f204(0);
  dtc_active_flags[param_1] = 1;
  (&DAT_00808187)[param_1] = 0;
  if (param_1 < 0x34) {
   bVar2 = (&DAT_00807aab)[param_1 * 2];
   (&DAT_0080820a)[bVar2] = 1;
   (&DAT_008081d5)[bVar2] = 0;
  }
  if (DAT_00808209 == '\0') {
   FUN_0004f200();
   DAT_00808209 = '\x01';
   DAT_0080823e = bVar1;
  }
  bStack_10 = bStack_10 | DAT_00807fec;
  if (bStack_10 == 3) {
   bStack_10 = 2;
  }
  DAT_00807fec = bStack_10;
  FUN_0004f210();
 }
 return;
}

/* ---- dtc_pass at 0x5a63c, called by: FUN_000162dc, FUN_0001680c, FUN_00016e08, FUN_00017554, FUN_00017690, FUN_000187e4, FUN_0001ce50, FUN_0001d18c, FUN_0004ee84, FUN_0004f6a8, FUN_0004fcc0, FUN_0004ff20 and 23 more */
/* [verified] clears fault n */

void dtc_pass(int param_1)

{
 byte bVar1;
 byte bVar2;
 byte bStack_10;
 byte bStack_c;
 
 if ((param_1 != 0xff) &&
   (bVar2 = (&DAT_00807aab)[param_1 * 2],
   ((&DAT_00808187)[param_1] == '\0' && (&DAT_008081d5)[bVar2] == '\0') &&
   (&DAT_0080820a)[bVar2] == '\0')) {
  (&DAT_00808187)[param_1] = 1;
  bVar1 = dtc_state[param_1 * 4];
  bStack_c = 1;
  FUN_0004f204(0);
  for (bStack_10 = 0; bStack_10 < 0x34; bStack_10 = bStack_10 + 1) {
   if (dtc_state[(uint)bStack_10 * 4] == bVar1) {
    bStack_c = (&DAT_00808187)[bStack_10] & bStack_c;
   }
  }
  if (bStack_c != 0) {
   (&DAT_008081d5)[bVar2] = bStack_c;
  }
  FUN_0004f210();
 }
 return;
}

/* ---- dtc_active at 0x569d0, called by: FUN_00016e08, FUN_00017090, FUN_0001adec, FUN_000204e4, filter_block_voltages, get_dc_link_voltage, pack_voltage_min_max, read_temperature_sensors */
/* [verified]  */

int dtc_active(int param_1)

{
 return (int)dtc_active_flags[param_1];
}

/* ---- battery_fan_100ms at 0x19d28, called by: battery_control_100ms */
/* [verified]  */

void battery_fan_100ms(void)

{
 char cVar1;
 undefined1 auStack_10 [4];
 undefined2 auStack_c [2];
 char acStack_8 [4];
 ushort auStack_4 [2];
 
 FUN_0001adec(auStack_4,acStack_8);
 DAT_00804564 = auStack_4[0];
 DAT_00805673 = acStack_8[0];
 FUN_00018be0();
 if (DAT_00805673 == '\x01') {
  DAT_0080452e = low_pass_u16((uint)DAT_0080452e,(ushort *)0x80458e,(uint)DAT_00804564,
                (uint)cal_10938);
 }
 DAT_00805665 = DAT_00805673;
 get_intake_air_temperature_inf(auStack_c,auStack_10);
 DAT_00804536 = auStack_c[0];
 DAT_00805668 = auStack_10[0];
 FUN_00017d48();
 battery_heat_estimate();
 FUN_00018540();
 cVar1 = DAT_00805677;
 FUN_0004d9fc((int)DAT_00804556);
 FUN_00018a34();
 FUN_00056b58((int)cVar1);
 return;
}

/* ---- battery_fan_level at 0x1a798, called by: battery_fan_duty */
/* [verified] highest of six requests */

void battery_fan_level(void)

{
 short sVar1;
 bool bStack_1c;
 char acStack_18 [4];
 short asStack_14 [2];
 char acStack_10 [4];
 short asStack_c [2];
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_motor_speed(asStack_4,acStack_8);
 get_vehicle_speed(asStack_c,acStack_10);
 get_soc_current(asStack_14,acStack_18);
 sVar1 = cal_10a82;
 if (DAT_008056aa != '\0') {
  sVar1 = cal_10a84;
 }
 DAT_008056aa = sVar1 <= asStack_4[0];
 sVar1 = cal_10a8a;
 if (DAT_008056ab != '\0') {
  sVar1 = cal_10a8c;
 }
 DAT_008056ab = sVar1 < asStack_14[0];
 bStack_1c = true;
 if ((((acStack_10[0] == '\b') || (acStack_8[0] == '\b')) || (acStack_18[0] == '\b')) ||
   ((cal_10a88 < asStack_c[0] || ((bool)DAT_008056ab || !(bool)DAT_008056aa)))) {
  DAT_0080844e = cal_10a86;
 }
 else {
  if (DAT_0080844e == 0) {
   fan_request = cal_14614;
  }
  bStack_1c = DAT_0080844e != 0;
 }
 if (bStack_1c) {
  FUN_00017b7c();
  FUN_0001a4d4();
  FUN_0001ac3c();
  if (DAT_008056a2 == '\0') {
   FUN_00017ec0();
   fan_level_temperature_spread();
   FUN_00019f54();
   FUN_000199c4();
   FUN_00019350();
   FUN_0001967c();
   DAT_008056a7 = FUN_00017dd8(DAT_0080566b,DAT_0080566a,DAT_00804540);
   DAT_008056a8 = FUN_00017dd8(DAT_008056a3,DAT_0080569c,DAT_0080459e);
   DAT_008056a9 = FUN_00017dd8(DAT_00805694,DAT_00805693,DAT_00804592);
   DAT_008056a6 = FUN_00017dd8(DAT_0080568f,DAT_0080568e,DAT_0080458c);
   DAT_008056a4 = FUN_00017dd8(DAT_00805685,DAT_00805684,DAT_00804582);
   DAT_008056a5 = FUN_00017dd8(DAT_00805689,DAT_0080568a,DAT_00804586);
   fan_request = DAT_008056a7;
   if (DAT_008056a7 < DAT_008056a8) {
    fan_request = DAT_008056a8;
   }
   if (fan_request < DAT_008056a9) {
    fan_request = DAT_008056a9;
   }
   if (fan_request < DAT_008056a6) {
    fan_request = DAT_008056a6;
   }
   if (fan_request < DAT_008056a4) {
    fan_request = DAT_008056a4;
   }
   if (fan_request < DAT_008056a5) {
    fan_request = DAT_008056a5;
   }
  }
  else {
   fan_request = 0;
  }
 }
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map1d_10208 at 0x10208 */
const int16_t map1d_10208_x[8] = { 0, 2000, 2500, 3500, 5000, 6000, 8000, 10000 }; /* 0x10aae */
const int16_t map1d_10208_y[8] = { 0, 0, 0, 11500, 11500, 11500, 11500, 11500 }; /* 0x10abe */
const int32_t cal_soc_capacity = 1170000; /* 0x104b4 [verified] 0.01 A s for 100 % SOC (11700 A s = 3.25 Ah) */
const uint16_t cal_10938 = 6554; /* 0x10938 */
const int16_t cal_10a82 = 2000; /* 0x10a82 */
const int16_t cal_10a84 = 1800; /* 0x10a84 */
const int16_t cal_10a86 = 30; /* 0x10a86 */
const int16_t cal_10a88 = 0; /* 0x10a88 */
const int16_t cal_10a8a = -100; /* 0x10a8a */
const int16_t cal_10a8c = -1000; /* 0x10a8c */
const int16_t cal_10aa0 = 1500; /* 0x10aa0 */
const int16_t cal_10aa2 = 30; /* 0x10aa2 */
const int16_t cal_10aa4 = 100; /* 0x10aa4 */
const int16_t cal_10aa6 = -780; /* 0x10aa6 */
const int16_t cal_10aa8 = 0; /* 0x10aa8 */
const int16_t cal_10aaa = 3000; /* 0x10aaa */
const int16_t cal_10aac = 4000; /* 0x10aac */
const int16_t cal_10ace = 500; /* 0x10ace */
const int16_t cal_10ad0 = 1000; /* 0x10ad0 */
const int16_t cal_10ad2 = 3500; /* 0x10ad2 */
const int16_t cal_10ad4 = -1800; /* 0x10ad4 */
const uint16_t cal_10ad6 = 100; /* 0x10ad6 */
const uint16_t cal_10ad8 = 3277; /* 0x10ad8 */
const uint16_t cal_10ada = 65535; /* 0x10ada */
const int16_t cal_10adc = 2; /* 0x10adc */
const int16_t cal_over_temperature_dtc = 750; /* 0x10ade [verified] 0.1 degC */
const int16_t cal_10ae0 = 600; /* 0x10ae0 */
const int16_t cal_10ae2 = 700; /* 0x10ae2 */
const int16_t cal_10ae4 = -700; /* 0x10ae4 */
const int16_t cal_10ae6 = -700; /* 0x10ae6 */
const int16_t cal_10ae8 = 0; /* 0x10ae8 */
const int16_t cal_10aea = 11000; /* 0x10aea */
const int16_t cal_10aec = 9000; /* 0x10aec */
const int16_t cal_10aee = 9000; /* 0x10aee */
const int16_t cal_10af0 = 150; /* 0x10af0 */
const uint16_t cal_10af2 = 500; /* 0x10af2 */
const uint16_t cal_10af4 = 1000; /* 0x10af4 */
const uint16_t cal_10af6 = 500; /* 0x10af6 */
const uint16_t cal_10af8 = 1000; /* 0x10af8 */
const uint16_t cal_10afa = 500; /* 0x10afa */
const uint16_t cal_10afc = 1000; /* 0x10afc */
const uint16_t cal_10afe = 500; /* 0x10afe */
const uint16_t cal_10b00 = 1000; /* 0x10b00 */
const int16_t cal_10b02 = 1100; /* 0x10b02 */
const int16_t cal_10b04 = -2000; /* 0x10b04 */
const int16_t cal_10b06 = 7500; /* 0x10b06 */
const int16_t cal_10b08 = 0; /* 0x10b08 */
const int16_t cal_10b0a = 1500; /* 0x10b0a */
const int16_t cal_10b0c = 120; /* 0x10b0c */
const uint16_t cal_10b0e = 2540; /* 0x10b0e */
const uint16_t cal_10b10 = 2540; /* 0x10b10 */
const int16_t cal_10b12 = 200; /* 0x10b12 */
const int16_t cal_10b14 = 140; /* 0x10b14 */
const int16_t cal_10b16 = 385; /* 0x10b16 */
const int16_t cal_10b18 = 1000; /* 0x10b18 */
const uint16_t cal_10b1a = 200; /* 0x10b1a */
const int16_t cal_10b22 = 870; /* 0x10b22 */
const int16_t cal_10b24 = 750; /* 0x10b24 */
const uint16_t cal_10b26 = 30; /* 0x10b26 */
const uint16_t cal_10b28 = 65535; /* 0x10b28 */
const int16_t cal_temp_high_cap_on = 550; /* 0x10b62 [verified] 0.1 degC */
const int16_t cal_temp_low_cap_off = -158; /* 0x10b68 [verified] 0.1 degC */
const int16_t cal_soc_window_min = 2800; /* 0x12954 [verified] 0.01 %, count stops here until the battery was seen empty */
const int16_t cal_12b4e = 150; /* 0x12b4e */
const int16_t cal_12b50 = 450; /* 0x12b50 */
const int16_t cal_soc_empty_mark = 2500; /* 0x12ce0 [verified] 0.01 %, SOC is set to this when the battery is detected empty */
const uint8_t cal_14614 = 68; /* 0x14614 */
const int8_t cal_group_count = 3; /* 0x14646 [verified] */
const int8_t cal_temp_sensor_count = 3; /* 0x14648 [verified] */

/* ===== GLOBALS USED ===== */
extern byte ISIO0TXCR; /* 0x80006d SIO0 Transmit Interrupt Control register */
extern byte TOPIR1; /* 0x800231 TOP Interrupt Request Control register1 */
extern byte TOPIR2; /* 0x800232 TOP Interrupt Request Control register2 */
extern byte TIOIR0; /* 0x800234 TIO Interrupt Request Control register0 */
extern byte TIOIR1; /* 0x800235 TIO Interrupt Request Control register1 */
extern short temp_sensor_checked[10]; /* 0x8045cc [verified] 0.1 degC */
extern byte fan_request; /* 0x8056a1 [verified] % */
extern sbyte sensor_fault_cap_active; /* 0x8056be [verified] */
extern sbyte limits_to_zero; /* 0x805939 [verified] set in state 4 */
extern byte battery_state; /* 0x80593b [verified] 0 to 6 */
extern sbyte state_fault_request; /* 0x80593c [verified] */
extern sbyte state_battery_ready_inf; /* 0x80593d [inferred] */
extern sbyte state_ignition_on_inf; /* 0x80593e [inferred] */
extern byte dtc_state[208]; /* 0x807c70 [verified] 4 bytes per fault */
extern sbyte dtc_active_flags[52]; /* 0x807e4c [verified] */

/* ===== OTHER FUNCTIONS CALLED ===== */
void FUN_0001586c(void);
void contactor_state_machine_10ms_inf(undefined4 param_1);
void FUN_0001680c(void);
void FUN_0001683c(void);
int FUN_000168c0(void);
int FUN_000168d4(void);
void FUN_00016e08(void);
void FUN_00017090(void);
void dcdc_monitor_10ms_inf(undefined4 param_1);
void FUN_00017554(void);
void FUN_00017690(void);
void dcdc_10ms_inf(void);
void FUN_00017b7c(void);
void FUN_00017d48(void);
uint FUN_00017dd8(int param_1,uint param_2,int param_3);
void FUN_00017ec0(void);
void battery_heat_estimate(void);
void FUN_00018540(void);
void FUN_00018a34(void);
void FUN_00018be0(void);
void FUN_00019350(void);
void FUN_0001967c(void);
void FUN_000199c4(void);
void battery_fan_100ms(void);
void FUN_00019f54(void);
void FUN_0001a4d4(void);
void battery_fan_duty(void);
void battery_fan_level(void);
void fan_level_temperature_spread(void);
void FUN_0001ac3c(void);
void FUN_0001adec(short *param_1,char *param_2);
void usable_capacity_check(void);
void charge_state_check_inf(void);
void current_vs_mcm_check(void);
void over_temperature_check(void);
void temperature_sensor_check(void);
void battery_deterioration_limits_inf(void);
void battery_deterioration_check(void);
void battery_deterioration_voltage_inf(void);
void voltage_vs_mcm_check(void);
void FUN_0001cb98(void);
void current_stuck_check(void);
void FUN_0001cfe8(void);
undefined1 FUN_0001d3ec(void);
void FUN_0001d678(void);
void temperature_fault_power_cap(void);
void FUN_0001daa0(void);
void FUN_0001dc44(void);
void FUN_0001dc5c(void);
void FUN_0001dc78(undefined4 param_1);
void get_intake_air_temperature_inf(ushort *param_1,char *param_2);
void final_limits_10ms(undefined4 param_1);
void get_dc_link_voltage(short *param_1,char *param_2);
void FUN_0001f588(void);
void filter_block_voltages(void);
void pack_voltage_min_max(void);
void FUN_000204e4(void);
void read_temperature_sensors(void);
void get_battery_current(short *param_1,undefined1 *param_2);
void get_battery_current_filtered(short *param_1,undefined1 *param_2);
void FUN_0002082c(int param_1,undefined1 *param_2);
void get_temperature_max(short *param_1,undefined1 *param_2);
void get_temperature_min(short *param_1,undefined1 *param_2);
void get_pack_voltage(short *param_1,undefined1 *param_2);
void get_group_voltage_spread(int param_1,int param_2,undefined1 *param_3);
void get_block_voltage_min(short *param_1,undefined1 *param_2);
void pack_measurements_10ms(void);
void get_torque_request(short *param_1,char *param_2);
void get_0x115_b6(byte *param_1,char *param_2);
void get_vehicle_speed(short *param_1,char *param_2);
int FUN_0002177c(void);
int FUN_000218b8(void);
void get_inverter_dc_current(short *param_1,char *param_2);
void get_motor_speed(short *param_1,char *param_2);
void report_monitor_done(int param_1,undefined1 param_2,undefined1 param_3);
void battery_history_10ms(void);
void undervoltage_flags(undefined1 *param_1,undefined1 *param_2);
undefined1 block_overvoltage_active(void);
void power_limits_10ms(void);
void FUN_000276f0(undefined4 param_1);
void FUN_000278b4(void);
void FUN_00027c94(void);
int get_usable_soc_width_inf(undefined1 *param_1);
void get_soc_current(short *param_1,undefined1 *param_2);
int get_charge_efficiency(void);
void get_soc(short *param_1,undefined1 *param_2);
void soc_inputs_10ms(void);
void FUN_000308d4(undefined4 param_1,undefined4 param_2);
void FUN_000308f0(void);
void battery_control_10ms(void);
void battery_control_100ms(void);
void battery_state_machine(void);
void FUN_00030e1c(int param_1,int param_2);
void battery_state_10ms(void);
byte FUN_00030e68(void);
byte FUN_00030eb8(void);
byte FUN_00030f78(void);
byte FUN_00030fcc(void);
byte FUN_0003101c(void);
byte FUN_00031044(void);
byte FUN_0003106c(void);
void battery_state_inputs(void);
void task_100ms(void);
void control_10ms(void);
void tick_1ms_isr(void);
void task_1s(void);
void background_dispatch(void);
void FUN_0003d6b0(void);
undefined4 set_interrupt_mask(undefined4 param_1);
void FUN_00046d54(void);
void FUN_0004b1f8(void);
void FUN_0004d9fc(undefined4 param_1);
void FUN_0004ee84(void);
void FUN_0004f200(void);
void FUN_0004f204(void);
void FUN_0004f210(void);
void FUN_0004f6a8(void);
byte FUN_0004fcc0(undefined4 param_1,int param_2);
byte FUN_0004ff20(undefined4 param_1,int param_2);
int FUN_000525dc(void);
void FUN_00055ddc(void);
void FUN_00055df8(void);
undefined1 FUN_000561bc(void);
int FUN_00056230(void);
int dtc_active(int param_1);
void FUN_00056b58(undefined1 param_1);
void set_battery_state(byte param_1);
void dtc_fail(uint param_1);
void dtc_pass(int param_1);
int mul_div(int a,int b,int c);
int add_sat_s32(int a,int b);
int lookup_1d(map1d *map,int x);
int abs_s16(int x);
int abs_s32(int x);
int sat_s16(int x);
int min(int a,int b);
int low_pass_q8(int old_q8,int x,int gain);
ushort low_pass_u16(int old,ushort *rest,int x,int gain);
