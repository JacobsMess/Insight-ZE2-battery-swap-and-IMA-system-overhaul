/* BECM_4_peak_timers_and_overheat. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: discharge_limit_peak_timer, charge_limit_peak_timer, discharge_limit_peak_timer_unheated, charge_limit_peak_timer_unheated, discharge_limit_overheat, charge_limit_overheat, battery_heat_state, battery_heat_estimate */

/* ===== FUNCTIONS ===== */
/* ---- discharge_limit_peak_timer at 0x24fc4, called by: discharge_limit_combine */
/* [verified] peak, 2nd stage, continuous as time above the continuous limit goes by */

void discharge_limit_peak_timer(void)

{
 short sVar1;
 int iVar2;
 int iVar3;
 int iStack_c;
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_battery_power_filtered(asStack_4,acStack_8);
 if (acStack_8[0] == '\x01') {
  if (dis_heat_cont < asStack_4[0]) {
   iVar2 = min(dis_time_over_cont + 1,(uint)cal_12156);
   dis_time_over_cont = (ushort)iVar2;
   DAT_0080486a = 0;
   DAT_0080486c = 0;
  }
  else {
   if (DAT_00805771 == '\0') {
    if ((int)asStack_4[0] <=
      (int)(((uint)((int)((uint)cal_11c8c * (int)dis_heat_cont) >> 0xf) >> 0x11) +
         (uint)cal_11c8c * (int)dis_heat_cont) >> 0xf) {
     iVar2 = min(DAT_0080486a + 1,(uint)cal_12156);
     DAT_0080486a = (ushort)iVar2;
    }
    if (asStack_4[0] <= cal_11c84) {
     iVar2 = min(DAT_0080486c + 1,(uint)cal_12156);
     DAT_0080486c = (ushort)iVar2;
    }
   }
   else {
    if ((int)asStack_4[0] <=
      (int)(((uint)((int)((uint)cal_11c8e * (int)dis_heat_cont) >> 0xf) >> 0x11) +
         (uint)cal_11c8e * (int)dis_heat_cont) >> 0xf) {
     iVar2 = min(DAT_0080486a + 1,(uint)cal_12156);
     DAT_0080486a = (ushort)iVar2;
    }
    if (asStack_4[0] <= cal_11c86) {
     iVar2 = min(DAT_0080486c + 1,(uint)cal_12156);
     DAT_0080486c = (ushort)iVar2;
    }
   }
   if ((cal_11c88 <= DAT_0080486a) || (cal_11c8a <= DAT_0080486c)) {
    dis_time_over_cont = 0;
    DAT_00805770 = '\0';
    DAT_00805771 = '\0';
   }
  }
  if ((DAT_00805770 == '\0' & DAT_00805760) == 0 && DAT_00805771 == '\0') {
   iVar2 = lookup_1d(&map_dis_peak_to_2nd,(uint)dis_time_over_cont);
   DAT_00804870 = (ushort)iVar2;
   iVar2 = lookup_1d(&map_dis_2nd_to_cont,(uint)dis_time_over_cont);
   DAT_00804872 = (ushort)iVar2;
   DAT_00805770 = '\x01';
  }
  else {
   iVar2 = lookup_1d(&map_dis_peak_to_2nd_repeat,(uint)dis_time_over_cont);
   DAT_00804870 = (ushort)iVar2;
   iVar2 = lookup_1d(&map_dis_2nd_to_cont_repeat,(uint)dis_time_over_cont);
   DAT_00804872 = (ushort)iVar2;
   DAT_00805771 = '\x01';
  }
  iVar2 = mul_div((int)dis_heat_peak - (int)dis_heat_2nd,(uint)DAT_00804870,0x8000);
  iVar3 = (int)dis_heat_peak;
  iStack_c = mul_div((iVar3 - iVar2) - (int)dis_heat_cont,(uint)DAT_00804872,0x8000);
  iStack_c = (iVar3 - iVar2) - iStack_c;
 }
 else {
  dis_time_over_cont = 0;
  DAT_0080486a = 0;
  DAT_0080486c = 0;
  DAT_00805770 = '\0';
  DAT_00805771 = '\0';
  sVar1 = dis_timer_limit;
  if (acStack_8[0] == '\b') {
   sVar1 = dis_heat_cont;
  }
  iStack_c = (int)sVar1;
 }
 iVar2 = clamp(iStack_c,(int)dis_heat_cont,(int)dis_heat_peak);
 dis_timer_limit = (short)iVar2;
 return;
}

/* ---- charge_limit_peak_timer at 0x25318, called by: charge_limit_combine */
/* [verified] peak, 2nd stage, continuous as time above the continuous limit goes by */

void charge_limit_peak_timer(void)

{
 short sVar1;
 int iVar2;
 int iVar3;
 int iStack_c;
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_battery_power_filtered(asStack_4,acStack_8);
 if (acStack_8[0] == '\x01') {
  if (asStack_4[0] < chg_heat_cont) {
   iVar2 = min(chg_time_over_cont + 1,(uint)cal_121e0);
   chg_time_over_cont = (ushort)iVar2;
   DAT_00804878 = 0;
   DAT_00804876 = 0;
  }
  else {
   if (DAT_00805772 == '\0') {
    if ((int)(((uint)((int)((uint)cal_11d98 * (int)chg_heat_cont) >> 0xf) >> 0x11) +
         (uint)cal_11d98 * (int)chg_heat_cont) >> 0xf <= (int)asStack_4[0]) {
     iVar2 = min(DAT_00804878 + 1,(uint)cal_121e0);
     DAT_00804878 = (ushort)iVar2;
    }
    if (cal_11d90 <= asStack_4[0]) {
     iVar2 = min(DAT_00804876 + 1,(uint)cal_121e0);
     DAT_00804876 = (ushort)iVar2;
    }
   }
   else {
    if ((int)(((uint)((int)((uint)cal_11d9a * (int)chg_heat_cont) >> 0xf) >> 0x11) +
         (uint)cal_11d9a * (int)chg_heat_cont) >> 0xf <= (int)asStack_4[0]) {
     iVar2 = min(DAT_00804878 + 1,(uint)cal_121e0);
     DAT_00804878 = (ushort)iVar2;
    }
    if (cal_11d92 <= asStack_4[0]) {
     iVar2 = min(DAT_00804876 + 1,(uint)cal_121e0);
     DAT_00804876 = (ushort)iVar2;
    }
   }
   if ((cal_11d96 <= DAT_00804878) || (cal_11d94 <= DAT_00804876)) {
    chg_time_over_cont = 0;
    DAT_00805773 = '\0';
    DAT_00805772 = '\0';
   }
  }
  if ((DAT_00805773 == '\0' & DAT_00805762) == 0) {
   if (DAT_00805772 == '\0') {
    iVar2 = lookup_1d(&map_chg_peak_to_2nd,(uint)chg_time_over_cont);
    DAT_0080487c = (ushort)iVar2;
    iVar2 = lookup_1d(&map_chg_2nd_to_cont,(uint)chg_time_over_cont);
    DAT_0080487e = (ushort)iVar2;
    DAT_00805773 = '\x01';
   }
   else {
    iVar2 = lookup_1d(&map_chg_peak_to_2nd_repeat,(uint)chg_time_over_cont);
    DAT_0080487c = (ushort)iVar2;
    iVar2 = lookup_1d(&map_chg_2nd_to_cont_repeat,(uint)chg_time_over_cont);
    DAT_0080487e = (ushort)iVar2;
    DAT_00805772 = '\x01';
   }
  }
  else {
   iVar2 = lookup_1d(&map_chg_peak_to_2nd_repeat,(uint)chg_time_over_cont);
   DAT_0080487c = (ushort)iVar2;
   iVar2 = lookup_1d(&map_chg_2nd_to_cont_repeat,(uint)chg_time_over_cont);
   DAT_0080487e = (ushort)iVar2;
   DAT_00805772 = '\x01';
  }
  iVar2 = mul_div((int)chg_heat_peak - (int)chg_heat_2nd,(uint)DAT_0080487c,0x8000);
  iVar3 = (int)chg_heat_peak;
  iStack_c = mul_div((iVar3 - iVar2) - (int)chg_heat_cont,(uint)DAT_0080487e,0x8000);
  iStack_c = (iVar3 - iVar2) - iStack_c;
 }
 else {
  chg_time_over_cont = 0;
  DAT_00804878 = 0;
  DAT_00804876 = 0;
  DAT_00805773 = '\0';
  DAT_00805772 = '\0';
  sVar1 = chg_timer_limit;
  if (acStack_8[0] == '\b') {
   sVar1 = chg_heat_cont;
  }
  iStack_c = (int)sVar1;
 }
 iVar2 = clamp(iStack_c,(int)chg_heat_peak,(int)chg_heat_cont);
 chg_timer_limit = (short)iVar2;
 return;
}

/* ---- discharge_limit_peak_timer_unheated at 0x26348, called by: discharge_limit_combine */
/* [verified] same, without the overheat reduction */

void discharge_limit_peak_timer_unheated(void)

{
 short sVar1;
 uint uVar2;
 int iVar3;
 int iVar4;
 int iStack_c;
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 get_battery_power_filtered(asStack_4,acStack_8);
 if (acStack_8[0] == '\x01') {
  if (dis_map_cont < asStack_4[0]) {
   iVar4 = min(DAT_008048a4 + 1,(uint)cal_12156);
   DAT_008048a4 = (ushort)iVar4;
   DAT_008048a0 = 0;
   DAT_008048a2 = 0;
  }
  else {
   if ((int)asStack_4[0] <=
     (int)(((uint)((int)((uint)cal_1215c * (int)dis_map_cont) >> 0xf) >> 0x11) +
        (uint)cal_1215c * (int)dis_map_cont) >> 0xf) {
    iVar4 = min(DAT_008048a0 + 1,(uint)cal_12156);
    DAT_008048a0 = (ushort)iVar4;
   }
   if (asStack_4[0] <= cal_12154) {
    iVar4 = min(DAT_008048a2 + 1,(uint)cal_12156);
    DAT_008048a2 = (ushort)iVar4;
   }
   if ((cal_12158 <= DAT_008048a0) || (cal_1215a <= DAT_008048a2)) {
    DAT_008048a4 = 0;
   }
  }
  uVar2 = lookup_1d(&map_dis_peak_to_2nd_unheated,(uint)DAT_008048a4);
  DAT_008048a6 = (undefined2)uVar2;
  iVar4 = mul_div((int)dis_map_peak - (int)dis_map_2nd,uVar2 & 0xffff,0x8000);
  iVar3 = (int)dis_map_peak;
  uVar2 = lookup_1d(&map_dis_2nd_to_cont_unheated,(uint)DAT_008048a4);
  DAT_008048a8 = (undefined2)uVar2;
  iStack_c = mul_div((iVar3 - iVar4) - (int)dis_map_cont,uVar2 & 0xffff,0x8000);
  iStack_c = (iVar3 - iVar4) - iStack_c;
 }
 else {
  DAT_008048a4 = 0;
  DAT_008048a0 = 0;
  DAT_008048a2 = 0;
  sVar1 = dis_timer_limit_unheated;
  if (acStack_8[0] == '\b') {
   sVar1 = dis_map_cont;
  }
  iStack_c = (int)sVar1;
 }
 iVar4 = clamp(iStack_c,(int)dis_map_cont,(int)dis_map_peak);
 dis_timer_limit_unheated = (short)iVar4;
 return;
}

/* ---- charge_limit_peak_timer_unheated at 0x26598, called by: charge_limit_combine */
/* [verified] same, without the overheat reduction */

void charge_limit_peak_timer_unheated(void)

{
 short sVar1;
 uint uVar2;
 int iVar3;
 int iVar4;
 int iStack_c;
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_battery_power_filtered(asStack_4,acStack_8);
 if (acStack_8[0] == '\x01') {
  if (asStack_4[0] < chg_map_cont) {
   iVar4 = min(DAT_008048ae + 1,(uint)cal_121e0);
   DAT_008048ae = (ushort)iVar4;
   DAT_008048ac = 0;
   DAT_008048aa = 0;
  }
  else {
   if ((int)(((uint)((int)((uint)cal_121e6 * (int)chg_map_cont) >> 0xf) >> 0x11) +
        (uint)cal_121e6 * (int)chg_map_cont) >> 0xf <= (int)asStack_4[0]) {
    iVar4 = min(DAT_008048ac + 1,(uint)cal_121e0);
    DAT_008048ac = (ushort)iVar4;
   }
   if (cal_121de <= asStack_4[0]) {
    iVar4 = min(DAT_008048aa + 1,(uint)cal_121e0);
    DAT_008048aa = (ushort)iVar4;
   }
   if ((cal_121e4 <= DAT_008048ac) || (cal_121e2 <= DAT_008048aa)) {
    DAT_008048ae = 0;
   }
  }
  uVar2 = lookup_1d(&map_chg_peak_to_2nd_unheated,(uint)DAT_008048ae);
  DAT_008048b0 = (undefined2)uVar2;
  iVar4 = mul_div((int)chg_map_peak - (int)chg_map_2nd,uVar2 & 0xffff,0x8000);
  iVar3 = (int)chg_map_peak;
  uVar2 = lookup_1d(&map_chg_2nd_to_cont_unheated,(uint)DAT_008048ae);
  DAT_008048b2 = (undefined2)uVar2;
  iStack_c = mul_div((iVar3 - iVar4) - (int)chg_map_cont,uVar2 & 0xffff,0x8000);
  iStack_c = (iVar3 - iVar4) - iStack_c;
 }
 else {
  DAT_008048ae = 0;
  DAT_008048ac = 0;
  DAT_008048aa = 0;
  sVar1 = chg_timer_limit_unheated;
  if (acStack_8[0] == '\b') {
   sVar1 = chg_map_cont;
  }
  iStack_c = (int)sVar1;
 }
 iVar4 = clamp(iStack_c,(int)chg_map_peak,(int)chg_map_cont);
 chg_timer_limit_unheated = (short)iVar4;
 return;
}

/* ---- discharge_limit_overheat at 0x23308, called by: discharge_limit_combine */
/* [verified] lowers the three limits step by step in battery heat state 2, back up in state 0 */

void discharge_limit_overheat(void)

{
 int iVar1;
 short sVar2;
 short sStack_14;
 short sStack_10;
 short sStack_c;
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 get_temperature_max(asStack_4,acStack_8);
 if (DAT_00805761 == '\0') {
  sStack_c = dis_map_peak;
  sStack_10 = dis_map_2nd;
  sStack_14 = dis_map_cont;
  DAT_00805761 = '\x01';
 }
 else {
  sStack_c = dis_heat_peak;
  sStack_10 = dis_heat_2nd;
  sStack_14 = dis_heat_cont;
 }
 if (acStack_8[0] == '\x01') {
  iVar1 = sat_s16((int)cal_overheat_reference - (int)asStack_4[0]);
  sVar2 = (short)iVar1;
  if (battery_heat_level == 2) {
   iVar1 = lookup_1d(&map_dis_overheat_step_peak,(int)sVar2);
   DAT_008047ec = (short)iVar1;
   iVar1 = lookup_1d(&map_dis_overheat_step_2nd,(int)sVar2);
   DAT_008047e6 = (short)iVar1;
   iVar1 = lookup_1d(&map_dis_overheat_step_cont,(int)sVar2);
   DAT_008047e0 = (short)iVar1;
   DAT_00805760 = '\x01';
   if (DAT_008047f2 != 0xffff) {
    DAT_008047f2 = DAT_008047f2 + 1;
   }
   DAT_008047f4 = 0;
   if (cal_10d16 <= DAT_008047f2) {
    iVar1 = sat_s16((int)dis_heat_peak - (int)DAT_008047ec);
    sStack_c = (short)iVar1;
    iVar1 = sat_s16((int)dis_heat_2nd - (int)DAT_008047e6);
    sStack_10 = (short)iVar1;
    iVar1 = sat_s16((int)dis_heat_cont - (int)DAT_008047e0);
    sStack_14 = (short)iVar1;
    DAT_008047f2 = 0;
   }
  }
  else if (battery_heat_level != 1) {
   if (DAT_00805760 == '\0') {
    DAT_008047f0 = cal_10cb2;
    DAT_008047ea = cal_10cb0;
    DAT_008047e4 = cal_10cae;
   }
   else {
    iVar1 = lookup_1d(&map1d_1025c,(int)sVar2);
    DAT_008047f0 = (short)iVar1;
    iVar1 = lookup_1d(&map1d_10244,(int)sVar2);
    DAT_008047ea = (short)iVar1;
    iVar1 = lookup_1d(&map1d_1022c,(int)sVar2);
    DAT_008047e4 = (short)iVar1;
   }
   if (DAT_008047f4 != 0xffff) {
    DAT_008047f4 = DAT_008047f4 + 1;
   }
   DAT_008047f2 = 0;
   if (cal_10d18 <= DAT_008047f4) {
    iVar1 = sat_s16((int)DAT_008047f0 + (int)dis_heat_peak);
    sStack_c = (short)iVar1;
    iVar1 = sat_s16((int)DAT_008047ea + (int)dis_heat_2nd);
    sStack_10 = (short)iVar1;
    iVar1 = sat_s16((int)DAT_008047e4 + (int)dis_heat_cont);
    sStack_14 = (short)iVar1;
    DAT_008047f4 = 0;
   }
  }
 }
 else {
  DAT_008047f4 = 0;
  DAT_008047f2 = 0;
  if (acStack_8[0] == '\b') {
   DAT_00805761 = '\0';
   sStack_c = cal_10c4a;
   sStack_10 = cal_10c46;
   sStack_14 = cal_10c42;
  }
 }
 if (dis_map_peak < cal_dis_overheat_floor_peak) {
  dis_heat_peak = cal_dis_overheat_floor_peak;
 }
 else {
  iVar1 = clamp((int)sStack_c,(int)cal_dis_overheat_floor_peak,(int)dis_map_peak);
  dis_heat_peak = (short)iVar1;
 }
 if (dis_map_2nd < cal_dis_overheat_floor_2nd) {
  dis_heat_2nd = cal_dis_overheat_floor_2nd;
 }
 else {
  iVar1 = clamp((int)sStack_10,(int)cal_dis_overheat_floor_2nd,(int)dis_map_2nd);
  dis_heat_2nd = (short)iVar1;
 }
 if (dis_map_cont < cal_dis_overheat_floor_cont) {
  dis_heat_cont = cal_dis_overheat_floor_cont;
 }
 else {
  iVar1 = clamp((int)sStack_14,(int)cal_dis_overheat_floor_cont,(int)dis_map_cont);
  dis_heat_cont = (short)iVar1;
 }
 if (((dis_heat_peak == dis_map_peak) && (dis_heat_2nd == dis_map_2nd)) &&
   (dis_heat_cont == dis_map_cont)) {
  DAT_00805760 = '\0';
 }
 return;
}

/* ---- charge_limit_overheat at 0x23770, called by: charge_limit_combine */
/* [verified] same for charge */

void charge_limit_overheat(void)

{
 short sVar1;
 short sVar2;
 short sVar3;
 int iVar4;
 int iVar5;
 int iStack_14;
 int iStack_10;
 int iStack_c;
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 get_temperature_max(asStack_4,acStack_8);
 sVar1 = chg_heat_cont;
 sVar2 = chg_heat_2nd;
 sVar3 = chg_heat_peak;
 if (DAT_00805763 == '\0') {
  DAT_00805763 = '\x01';
  sVar1 = chg_map_cont;
  sVar2 = chg_map_2nd;
  sVar3 = chg_map_peak;
 }
 iStack_c = (int)sVar3;
 iStack_10 = (int)sVar2;
 iStack_14 = (int)sVar1;
 if (acStack_8[0] == '\x01') {
  iVar4 = (int)cal_overheat_reference - (int)asStack_4[0];
  if (battery_heat_level == 2) {
   iVar5 = lookup_1d(&map_chg_overheat_step_peak,iVar4);
   DAT_00804808 = (short)iVar5;
   iVar5 = lookup_1d(&map_chg_overheat_step_2nd,iVar4);
   DAT_00804802 = (short)iVar5;
   iVar4 = lookup_1d(&map_chg_overheat_step_cont,iVar4);
   DAT_008047fc = (short)iVar4;
   DAT_00805762 = '\x01';
   if (DAT_0080480e != 0xffff) {
    DAT_0080480e = DAT_0080480e + 1;
   }
   DAT_00804810 = 0;
   if (cal_10dec <= DAT_0080480e) {
    iStack_c = (int)DAT_00804808 + (int)chg_heat_peak;
    iStack_10 = (int)DAT_00804802 + (int)chg_heat_2nd;
    iStack_14 = (int)DAT_008047fc + (int)chg_heat_cont;
    DAT_0080480e = 0;
   }
  }
  else if (battery_heat_level != 1) {
   if (DAT_00805762 == '\0') {
    DAT_0080480c = cal_10d8a;
    DAT_00804806 = cal_10d88;
    DAT_00804800 = cal_10d86;
   }
   else {
    iVar5 = lookup_1d(&map1d_102a4,iVar4);
    DAT_0080480c = (short)iVar5;
    iVar5 = lookup_1d(&map1d_1028c,iVar4);
    DAT_00804806 = (short)iVar5;
    iVar4 = lookup_1d(&map1d_10274,iVar4);
    DAT_00804800 = (short)iVar4;
   }
   if (DAT_00804810 != 0xffff) {
    DAT_00804810 = DAT_00804810 + 1;
   }
   DAT_0080480e = 0;
   if (cal_10dee <= DAT_00804810) {
    iStack_c = (int)chg_heat_peak - (int)DAT_0080480c;
    iStack_10 = (int)chg_heat_2nd - (int)DAT_00804806;
    iStack_14 = (int)chg_heat_cont - (int)DAT_00804800;
    DAT_00804810 = 0;
   }
  }
 }
 else {
  DAT_0080480e = 0;
  DAT_00804810 = 0;
  if (acStack_8[0] == '\b') {
   DAT_00805763 = '\0';
   iStack_c = (int)cal_10d22;
   iStack_10 = (int)cal_10d1e;
   iStack_14 = (int)cal_10d1a;
  }
 }
 if (cal_10d24 < chg_map_peak) {
  chg_heat_peak = cal_10d24;
 }
 else {
  iVar4 = clamp(iStack_c,(int)chg_map_peak,(int)cal_10d24);
  chg_heat_peak = (short)iVar4;
 }
 if (cal_10d20 < chg_map_2nd) {
  chg_heat_2nd = cal_10d20;
 }
 else {
  iVar4 = clamp(iStack_10,(int)chg_map_2nd,(int)cal_10d20);
  chg_heat_2nd = (short)iVar4;
 }
 if (cal_10d1c < chg_map_cont) {
  chg_heat_cont = cal_10d1c;
 }
 else {
  iVar4 = clamp(iStack_14,(int)chg_map_cont,(int)cal_10d1c);
  chg_heat_cont = (short)iVar4;
 }
 if (((chg_heat_peak == chg_map_peak) && (chg_heat_2nd == chg_map_2nd)) &&
   (chg_heat_cont == chg_map_cont)) {
  DAT_00805762 = '\0';
 }
 return;
}

/* ---- battery_heat_state at 0x25828, called by: power_limits_10ms */
/* [verified] filtered battery heat against a limit: 0 normal, 1 hold, 2 reduce */

void battery_heat_state(void)

{
 int iVar1;
 char acStack_20 [4];
 ushort auStack_1c [2];
 char acStack_18 [4];
 ushort auStack_14 [2];
 char acStack_10 [4];
 short asStack_c [2];
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 asStack_c[0] = 0;
 acStack_10[0] = '\0';
 auStack_14[0] = 0;
 acStack_18[0] = '\0';
 auStack_1c[0] = 0;
 acStack_20[0] = '\0';
 get_intake_air_temperature_inf(asStack_4,acStack_8);
 get_temperature_max(asStack_c,acStack_10);
 FUN_0001964c(auStack_14,acStack_18);
 FUN_00019664(auStack_1c,acStack_20);
 if ((acStack_10[0] == '\x01') && (acStack_20[0] == '\x01')) {
  iVar1 = low_pass_q8((uint)CONCAT21(battery_heat_filt_inf,DAT_00805778),(uint)auStack_1c[0],
            (uint)cal_11eda);
  battery_heat_filt_inf = (ushort)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
  DAT_00805778 = (undefined1)iVar1;
  if ((acStack_8[0] == '\x01') && (acStack_18[0] == '\x01')) {
   iVar1 = clamp((int)asStack_4[0],(int)cal_11ec6,(int)cal_11ec8);
   asStack_4[0] = (short)iVar1;
   iVar1 = mul_div((int)asStack_c[0] - (int)asStack_4[0],(uint)auStack_14[0] * 10,0x10000);
   iVar1 = clamp(iVar1,(int)cal_11eac,(int)cal_11ea8);
   DAT_00804880 = (short)iVar1;
   iVar1 = low_pass_q8(DAT_00804882 * 0x100 + (int)DAT_0080488a,(int)DAT_00804880,(uint)cal_11ea4
             );
   DAT_00804882 = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
   DAT_0080488a = (short)(iVar1 % 0x100);
  }
  else if ((acStack_8[0] == '\b') || (acStack_18[0] == '\b')) {
   DAT_00804882 = cal_11ea6;
  }
  iVar1 = lookup_1d(&map_heat_limit_vs_temp_inf,(int)asStack_c[0]);
  DAT_00804886 = (short)iVar1;
  iVar1 = clamp((int)DAT_00804882 + (int)DAT_00804886,(int)cal_11eb2,(int)cal_11eb0);
  battery_heat_limit_inf = (short)iVar1;
  if (asStack_c[0] < cal_11ec4) {
   battery_heat_level = 0;
  }
  else if ((int)(uint)battery_heat_filt_inf < (int)battery_heat_limit_inf) {
   if (((battery_heat_level == 1) || (battery_heat_level == 2)) &&
     ((int)battery_heat_limit_inf - (int)cal_11eae < (int)(uint)battery_heat_filt_inf)) {
    battery_heat_level = 1;
   }
   else {
    battery_heat_level = 0;
   }
  }
  else {
   battery_heat_level = 2;
  }
 }
 else if ((acStack_10[0] == '\b') || (acStack_20[0] == '\b')) {
  battery_heat_filt_inf = 0;
  DAT_00804882 = cal_11eaa;
  battery_heat_level = 2;
 }
 return;
}

/* ---- battery_heat_estimate at 0x18244, called by: battery_fan_100ms */
/* [verified] I squared x R plus a second term */

void battery_heat_estimate(void)

{
 short sVar1;
 short sVar4;
 int iVar2;
 uint uVar3;
 int iStack_28;
 char acStack_1c [4];
 short asStack_18 [2];
 char acStack_14 [4];
 short asStack_10 [2];
 char acStack_c [4];
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 acStack_c[0] = '\0';
 asStack_10[0] = 0;
 acStack_14[0] = '\0';
 asStack_18[0] = 0;
 acStack_1c[0] = '\0';
 get_battery_current_filtered(asStack_4,acStack_8);
 sVar4 = FUN_00021f84(acStack_c);
 get_motor_speed(asStack_10,acStack_14);
 get_pack_voltage(asStack_18,acStack_1c);
 if (acStack_8[0] == '\x01') {
  iVar2 = low_pass_s16((int)DAT_00804544,(int *)0x804494,(int)asStack_4[0],(uint)cal_107f0);
  DAT_00804544 = (short)iVar2;
  sVar1 = cal_1075a;
  if (DAT_0080566f != '\0') {
   sVar1 = cal_1075c;
  }
  DAT_0080566f = sVar1 < DAT_00804544;
  if ((bool)DAT_0080566f) {
   DAT_00804542 = cal_10756;
  }
  else {
   DAT_00804542 = cal_10758;
  }
  iVar2 = mul_div((int)asStack_4[0] * (int)asStack_4[0],(int)DAT_00804542,1000000);
  uVar3 = sat_u16(iVar2);
  DAT_0080454c = (ushort)uVar3;
 }
 else if (acStack_8[0] == '\b') {
  DAT_0080454c = cal_10752;
 }
 if (((acStack_c[0] == '\x01') && (acStack_14[0] == '\x01')) && (acStack_1c[0] == '\x01')) {
  if ((cal_107f4 == 0) || (asStack_18[0] == 0)) {
   iStack_28 = mul_div((int)asStack_10[0] * (int)sVar4,210000,1);
  }
  else {
   iStack_28 = mul_div((int)asStack_10[0] * (int)sVar4,210000,
             (uint)cal_107f4 * (int)asStack_18[0]);
  }
  iVar2 = sat_s16(iStack_28);
  DAT_00804546 = (short)iVar2;
  uVar3 = sat_u16((int)asStack_10[0] / 0x28);
  DAT_0080454e = (undefined2)uVar3;
  iVar2 = lookup_2d(&map_motor_heat_map_inf,(int)DAT_00804546,uVar3 & 0xffff);
  DAT_0080454a = (ushort)iVar2;
 }
 else if (((acStack_c[0] == '\b') || (acStack_1c[0] == '\b')) || (acStack_14[0] == '\b')) {
  DAT_0080454a = cal_10754;
 }
 uVar3 = sat_u16((uint)DAT_0080454a + (uint)DAT_0080454c);
 DAT_00804548 = (undefined2)uVar3;
 battery_heat = low_pass_u16((uint)battery_heat,(ushort *)0x804550,uVar3 & 0xffff,(uint)cal_107f2);
 DAT_0080566e = acStack_8[0];
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map_motor_heat_map_inf at 0x1011c [inferred] all zero */
const int16_t map_motor_heat_map_inf_x[8] = { 0, 2000, 4000, 6000, 8000, 10000, 12000, 14000 }; /* 0x10760 */
const uint16_t map_motor_heat_map_inf_y[8] = { 0, 50, 100, 150, 200, 250, 300, 350 }; /* 0x107f6 */
const uint16_t map_motor_heat_map_inf_z[8][8] = {
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 0 */
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 50 */
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 100 */
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 150 */
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 200 */
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 250 */
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 300 */
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /* y = 350 */
}; /* 0x10770 */
/* map_dis_overheat_step_cont at 0x10220 [verified] W per step over (45.0 degC - temperature) */
const int16_t map_dis_overheat_step_cont_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10cb6 */
const int16_t map_dis_overheat_step_cont_y[8] = { 200, 100, 60, 50, 40, 30, 20, 10 }; /* 0x10c4e */
/* map1d_1022c at 0x1022c */
const int16_t map1d_1022c_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10cc6 */
const int16_t map1d_1022c_y[8] = { 10, 10, 10, 10, 10, 10, 10, 10 }; /* 0x10c5e */
/* map_dis_overheat_step_2nd at 0x10238 [verified] W per step */
const int16_t map_dis_overheat_step_2nd_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10cd6 */
const int16_t map_dis_overheat_step_2nd_y[8] = { 10, 10, 10, 10, 10, 0, 0, 0 }; /* 0x10c6e */
/* map1d_10244 at 0x10244 */
const int16_t map1d_10244_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10ce6 */
const int16_t map1d_10244_y[8] = { 10, 10, 10, 10, 10, 10, 10, 10 }; /* 0x10c7e */
/* map_dis_overheat_step_peak at 0x10250 [verified] W per step */
const int16_t map_dis_overheat_step_peak_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10cf6 */
const int16_t map_dis_overheat_step_peak_y[8] = { 10, 10, 10, 10, 10, 0, 0, 0 }; /* 0x10c8e */
/* map1d_1025c at 0x1025c */
const int16_t map1d_1025c_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10d06 */
const int16_t map1d_1025c_y[8] = { 10, 10, 10, 10, 10, 10, 10, 10 }; /* 0x10c9e */
/* map_chg_overheat_step_cont at 0x10268 [verified] W per step */
const int16_t map_chg_overheat_step_cont_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10d8c */
const int16_t map_chg_overheat_step_cont_y[8] = { 100, 50, 30, 25, 20, 15, 10, 5 }; /* 0x10d26 */
/* map1d_10274 at 0x10274 */
const int16_t map1d_10274_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10d9c */
const int16_t map1d_10274_y[8] = { 10, 10, 10, 10, 10, 10, 10, 10 }; /* 0x10d36 */
/* map_chg_overheat_step_2nd at 0x10280 [verified] W per step */
const int16_t map_chg_overheat_step_2nd_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10dac */
const int16_t map_chg_overheat_step_2nd_y[8] = { 10, 10, 10, 10, 10, 0, 0, 0 }; /* 0x10d46 */
/* map1d_1028c at 0x1028c */
const int16_t map1d_1028c_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10dbc */
const int16_t map1d_1028c_y[8] = { 10, 10, 10, 10, 10, 10, 10, 10 }; /* 0x10d56 */
/* map_chg_overheat_step_peak at 0x10298 [verified] W per step */
const int16_t map_chg_overheat_step_peak_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10dcc */
const int16_t map_chg_overheat_step_peak_y[8] = { 10, 10, 10, 10, 10, 0, 0, 0 }; /* 0x10d66 */
/* map1d_102a4 at 0x102a4 */
const int16_t map1d_102a4_x[8] = { -100, -50, 0, 10, 20, 30, 40, 50 }; /* 0x10ddc */
const int16_t map1d_102a4_y[8] = { 10, 10, 10, 10, 10, 10, 10, 10 }; /* 0x10d76 */
/* map_dis_peak_to_2nd at 0x1037c [verified] share /32768 over time above the continuous limit, 10 ms counts */
const uint16_t map_dis_peak_to_2nd_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11c90 */
const uint16_t map_dis_peak_to_2nd_y[16] = { 0, 0, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11d10 */
/* map_dis_peak_to_2nd_repeat at 0x10388 [verified]  */
const uint16_t map_dis_peak_to_2nd_repeat_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11cb0 */
const uint16_t map_dis_peak_to_2nd_repeat_y[16] = { 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11d30 */
/* map_dis_2nd_to_cont at 0x10394 [verified]  */
const uint16_t map_dis_2nd_to_cont_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11cd0 */
const uint16_t map_dis_2nd_to_cont_y[16] = { 0, 0, 0, 0, 16384, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11d50 */
/* map_dis_2nd_to_cont_repeat at 0x103a0 [verified]  */
const uint16_t map_dis_2nd_to_cont_repeat_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11cf0 */
const uint16_t map_dis_2nd_to_cont_repeat_y[16] = { 0, 0, 0, 0, 16384, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11d70 */
/* map_chg_peak_to_2nd at 0x103ac [verified] share /32768 over time above the continuous limit, 10 ms counts */
const uint16_t map_chg_peak_to_2nd_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11d9c */
const uint16_t map_chg_peak_to_2nd_y[16] = { 0, 0, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11e1c */
/* map_chg_peak_to_2nd_repeat at 0x103b8 [verified]  */
const uint16_t map_chg_peak_to_2nd_repeat_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11dbc */
const uint16_t map_chg_peak_to_2nd_repeat_y[16] = { 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11e3c */
/* map_chg_2nd_to_cont at 0x103c4 [verified]  */
const uint16_t map_chg_2nd_to_cont_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11ddc */
const uint16_t map_chg_2nd_to_cont_y[16] = { 0, 0, 0, 0, 0, 0, 16384, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11e5c */
/* map_chg_2nd_to_cont_repeat at 0x103d0 [verified]  */
const uint16_t map_chg_2nd_to_cont_repeat_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x11dfc */
const uint16_t map_chg_2nd_to_cont_repeat_y[16] = { 0, 0, 0, 0, 16384, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x11e7c */
/* map_heat_limit_vs_temp_inf at 0x103dc [inferred]  */
const int16_t map_heat_limit_vs_temp_inf_x[8] = { 200, 250, 300, 350, 400, 430, 450, 900 }; /* 0x11eca */
const int16_t map_heat_limit_vs_temp_inf_y[8] = { 1760, 1760, 1360, 880, 300, 120, 0, 0 }; /* 0x11eb4 */
/* map_dis_peak_to_2nd_unheated at 0x10410 [verified]  */
const uint16_t map_dis_peak_to_2nd_unheated_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x1215e */
const uint16_t map_dis_peak_to_2nd_unheated_y[16] = { 0, 0, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x1219e */
/* map_dis_2nd_to_cont_unheated at 0x1041c [verified]  */
const uint16_t map_dis_2nd_to_cont_unheated_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x1217e */
const uint16_t map_dis_2nd_to_cont_unheated_y[16] = { 0, 0, 0, 0, 16384, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x121be */
/* map_chg_peak_to_2nd_unheated at 0x10428 [verified]  */
const uint16_t map_chg_peak_to_2nd_unheated_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x121e8 */
const uint16_t map_chg_peak_to_2nd_unheated_y[16] = { 0, 0, 0, 0, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x12228 */
/* map_chg_2nd_to_cont_unheated at 0x10434 [verified]  */
const uint16_t map_chg_2nd_to_cont_unheated_x[16] = { 0, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400, 1500 }; /* 0x12208 */
const uint16_t map_chg_2nd_to_cont_unheated_y[16] = { 0, 0, 0, 0, 0, 0, 16384, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768, 32768 }; /* 0x12248 */
const int16_t cal_10752 = 0; /* 0x10752 */
const int16_t cal_10754 = 0; /* 0x10754 */
const int16_t cal_10756 = 113; /* 0x10756 */
const int16_t cal_10758 = 113; /* 0x10758 */
const int16_t cal_1075a = 32767; /* 0x1075a */
const int16_t cal_1075c = 32767; /* 0x1075c */
const uint16_t cal_107f0 = 65535; /* 0x107f0 */
const uint16_t cal_107f2 = 109; /* 0x107f2 */
const uint16_t cal_107f4 = 0; /* 0x107f4 */
const int16_t cal_10c42 = 0; /* 0x10c42 */
const int16_t cal_dis_overheat_floor_cont = 3000; /* 0x10c44 [verified] W */
const int16_t cal_10c46 = 0; /* 0x10c46 */
const int16_t cal_dis_overheat_floor_2nd = 7000; /* 0x10c48 [verified] W */
const int16_t cal_10c4a = 0; /* 0x10c4a */
const int16_t cal_dis_overheat_floor_peak = 7000; /* 0x10c4c [verified] W */
const int16_t cal_10cae = 10; /* 0x10cae */
const int16_t cal_10cb0 = 10; /* 0x10cb0 */
const int16_t cal_10cb2 = 10; /* 0x10cb2 */
const int16_t cal_overheat_reference = 450; /* 0x10cb4 [verified] 0.1 degC */
const uint16_t cal_10d16 = 10; /* 0x10d16 */
const uint16_t cal_10d18 = 10; /* 0x10d18 */
const int16_t cal_10d1a = 0; /* 0x10d1a */
const int16_t cal_10d1c = -4000; /* 0x10d1c */
const int16_t cal_10d1e = 0; /* 0x10d1e */
const int16_t cal_10d20 = -7000; /* 0x10d20 */
const int16_t cal_10d22 = 0; /* 0x10d22 */
const int16_t cal_10d24 = -7000; /* 0x10d24 */
const int16_t cal_10d86 = 10; /* 0x10d86 */
const int16_t cal_10d88 = 10; /* 0x10d88 */
const int16_t cal_10d8a = 10; /* 0x10d8a */
const uint16_t cal_10dec = 10; /* 0x10dec */
const uint16_t cal_10dee = 10; /* 0x10dee */
const int16_t cal_11c84 = -500; /* 0x11c84 */
const int16_t cal_11c86 = -32768; /* 0x11c86 */
const uint16_t cal_11c88 = 1000; /* 0x11c88 */
const uint16_t cal_11c8a = 50; /* 0x11c8a */
const uint16_t cal_11c8c = 16384; /* 0x11c8c */
const uint16_t cal_11c8e = 16384; /* 0x11c8e */
const int16_t cal_11d90 = 500; /* 0x11d90 */
const int16_t cal_11d92 = 32767; /* 0x11d92 */
const uint16_t cal_11d94 = 50; /* 0x11d94 */
const uint16_t cal_11d96 = 1000; /* 0x11d96 */
const uint16_t cal_11d98 = 16384; /* 0x11d98 */
const uint16_t cal_11d9a = 16384; /* 0x11d9a */
const uint16_t cal_11ea4 = 10; /* 0x11ea4 */
const int16_t cal_11ea6 = 610; /* 0x11ea6 */
const int16_t cal_11ea8 = 910; /* 0x11ea8 */
const int16_t cal_11eaa = 610; /* 0x11eaa */
const int16_t cal_11eac = 0; /* 0x11eac */
const int16_t cal_11eae = 100; /* 0x11eae */
const int16_t cal_11eb0 = 22100; /* 0x11eb0 */
const int16_t cal_11eb2 = 0; /* 0x11eb2 */
const int16_t cal_11ec4 = 400; /* 0x11ec4 */
const int16_t cal_11ec6 = 300; /* 0x11ec6 */
const int16_t cal_11ec8 = 350; /* 0x11ec8 */
const uint16_t cal_11eda = 10; /* 0x11eda */
const int16_t cal_12154 = -500; /* 0x12154 */
const uint16_t cal_12156 = 10000; /* 0x12156 */
const uint16_t cal_12158 = 1000; /* 0x12158 */
const uint16_t cal_1215a = 50; /* 0x1215a */
const uint16_t cal_1215c = 16384; /* 0x1215c */
const int16_t cal_121de = 500; /* 0x121de */
const uint16_t cal_121e0 = 10000; /* 0x121e0 */
const uint16_t cal_121e2 = 50; /* 0x121e2 */
const uint16_t cal_121e4 = 1000; /* 0x121e4 */
const uint16_t cal_121e6 = 16384; /* 0x121e6 */

/* ===== GLOBALS USED ===== */
extern ushort battery_heat; /* 0x804538 [verified] */
extern short dis_map_cont; /* 0x8047da [verified] W, continuous */
extern short dis_map_2nd; /* 0x8047dc [verified] W */
extern short dis_map_peak; /* 0x8047de [verified] W */
extern short dis_heat_cont; /* 0x8047e2 [verified] W, after the overheat reduction */
extern short dis_heat_2nd; /* 0x8047e8 [verified] W */
extern short dis_heat_peak; /* 0x8047ee [verified] W */
extern short chg_map_cont; /* 0x8047f6 [verified] W, negative */
extern short chg_map_2nd; /* 0x8047f8 [verified] W */
extern short chg_map_peak; /* 0x8047fa [verified] W */
extern short chg_heat_cont; /* 0x8047fe [verified] W */
extern short chg_heat_2nd; /* 0x804804 [verified] W */
extern short chg_heat_peak; /* 0x80480a [verified] W */
extern short dis_timer_limit; /* 0x80485a [verified] W, peak to continuous */
extern short dis_timer_limit_unheated; /* 0x80485c [verified] W */
extern ushort dis_time_over_cont; /* 0x80486e [verified] 10 ms counts above the continuous limit */
extern short chg_timer_limit; /* 0x804874 [verified] W */
extern ushort chg_time_over_cont; /* 0x80487a [verified] 10 ms counts */
extern short battery_heat_limit_inf; /* 0x804884 [inferred] */
extern ushort battery_heat_filt_inf; /* 0x804888 [inferred] */
extern short chg_timer_limit_unheated; /* 0x80488c [verified] W */
extern byte battery_heat_level; /* 0x80575f [verified] 0 normal, 1 hold, 2 reduce */

/* ===== OTHER FUNCTIONS CALLED ===== */
void battery_heat_estimate(void);
void FUN_0001964c(undefined2 *param_1,undefined1 *param_2);
void FUN_00019664(undefined2 *param_1,undefined1 *param_2);
void battery_fan_100ms(void);
void get_intake_air_temperature_inf(ushort *param_1,char *param_2);
void get_battery_current_filtered(short *param_1,undefined1 *param_2);
void get_battery_power_filtered(short *param_1,undefined1 *param_2);
void get_temperature_max(short *param_1,undefined1 *param_2);
void get_pack_voltage(short *param_1,undefined1 *param_2);
void get_motor_speed(short *param_1,char *param_2);
undefined4 FUN_00021f84(undefined1 *param_1);
void discharge_limit_overheat(void);
void charge_limit_overheat(void);
void discharge_limit_combine(void);
void discharge_limit_peak_timer(void);
void charge_limit_peak_timer(void);
void battery_heat_state(void);
void charge_limit_combine(void);
void discharge_limit_peak_timer_unheated(void);
void charge_limit_peak_timer_unheated(void);
void power_limits_10ms(void);
int mul_div(int a,int b,int c);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
uint sat_u16(int x);
int sat_s16(int x);
int clamp(int x,int lo,int hi);
int min(int a,int b);
int low_pass_q8(int old_q8,int x,int gain);
ushort low_pass_u16(int old,ushort *rest,int x,int gain);
int low_pass_s16(int old,int *rest,int x,int gain);
