/* BECM_5_voltage_limits. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: pack_undervoltage_check, pack_overvoltage_check, block_undervoltage_check, block_overvoltage_check, block_imbalance_check, discharge_limit_pack_undervoltage, discharge_limit_block_undervoltage, discharge_limit_block_imbalance, charge_limit_pack_overvoltage, charge_limit_block_overvoltage, block_voltage_upper_limit, block_voltage_lower_limit */

/* ===== FUNCTIONS ===== */
/* ---- pack_undervoltage_check at 0x267d8, called by: discharge_limit_undervoltage */
/* [verified] pack under 84.00 V */

void pack_undervoltage_check(void)

{
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 get_pack_voltage(asStack_4,acStack_8);
 if (acStack_8[0] == '\x01') {
  if (cal_pack_v_low < asStack_4[0]) {
   if ((pack_undervoltage == 1) || (pack_undervoltage == 2)) {
    if ((int)asStack_4[0] < (int)cal_pack_v_low + (int)cal_pack_v_low_hysteresis) {
     pack_undervoltage = 1;
    }
    else {
     DAT_008048b6 = 0;
     if (DAT_008048b4 < cal_1226c) {
      DAT_008048b4 = DAT_008048b4 + 1;
     }
     else {
      pack_undervoltage = 0;
     }
    }
   }
   else {
    DAT_008048b6 = 0;
    if (DAT_008048b4 < cal_1226c) {
     DAT_008048b4 = DAT_008048b4 + 1;
    }
    else {
     pack_undervoltage = 0;
    }
   }
  }
  else {
   DAT_008048b4 = 0;
   if (DAT_008048b6 < cal_1226e) {
    DAT_008048b6 = DAT_008048b6 + 1;
   }
   else {
    pack_undervoltage = 2;
   }
  }
 }
 else {
  DAT_008048b6 = 0;
  DAT_008048b4 = 0;
  if (acStack_8[0] == '\b') {
   pack_undervoltage = 2;
  }
 }
 return;
}

/* ---- pack_overvoltage_check at 0x26948, called by: charge_limit_overvoltage */
/* [verified] pack over 134.40 V */

void pack_overvoltage_check(void)

{
 char acStack_8 [4];
 short asStack_4 [2];
 
 asStack_4[0] = 0;
 acStack_8[0] = '\0';
 get_pack_voltage(asStack_4,acStack_8);
 if (acStack_8[0] == '\x01') {
  if (asStack_4[0] < cal_pack_v_high) {
   if ((pack_overvoltage == 1) || (pack_overvoltage == 2)) {
    if ((int)cal_pack_v_high - (int)cal_pack_v_high_hysteresis < (int)asStack_4[0]) {
     pack_overvoltage = 1;
    }
    else {
     DAT_008048b8 = 0;
     if (DAT_008048ba < cal_12276) {
      DAT_008048ba = DAT_008048ba + 1;
     }
     else {
      pack_overvoltage = 0;
     }
    }
   }
   else {
    DAT_008048b8 = 0;
    if (DAT_008048ba < cal_12276) {
     DAT_008048ba = DAT_008048ba + 1;
    }
    else {
     pack_overvoltage = 0;
    }
   }
  }
  else {
   DAT_008048ba = 0;
   if (DAT_008048b8 < cal_12274) {
    DAT_008048b8 = DAT_008048b8 + 1;
   }
   else {
    pack_overvoltage = 2;
   }
  }
 }
 else {
  DAT_008048b8 = 0;
  DAT_008048ba = 0;
  if (acStack_8[0] == '\b') {
   pack_overvoltage = 2;
  }
 }
 return;
}

/* ---- block_undervoltage_check at 0x27124, called by: discharge_limit_undervoltage */
/* [verified] lowest block under the map limit */

void block_undervoltage_check(void)

{
 bool bVar1;
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_block_voltage_min(asStack_4,acStack_8);
 block_voltage_lower_limit();
 if (acStack_8[0] == '\x01') {
  if (block_v_lower_limit < asStack_4[0]) {
   DAT_008048f2 = 0;
   if ((block_undervoltage == 1) || (block_undervoltage == 2)) {
    if ((int)asStack_4[0] < (int)cal_block_v_low_hysteresis + (int)block_v_lower_limit) {
     block_undervoltage = 1;
    }
    else {
     DAT_008048f4 = 0;
     if (DAT_008048f6 < cal_122ae) {
      DAT_008048f6 = DAT_008048f6 + 1;
     }
     else {
      block_undervoltage = 0;
     }
    }
   }
   else {
    DAT_008048f4 = 0;
    if (DAT_008048f6 < cal_122ae) {
     DAT_008048f6 = DAT_008048f6 + 1;
    }
    else {
     block_undervoltage = 0;
    }
   }
  }
  else {
   bVar1 = false;
   if (DAT_00805789 == '\0') {
    if (DAT_008048f2 < cal_122aa) {
     DAT_008048f2 = DAT_008048f2 + 1;
    }
    else {
     DAT_00805789 = '\x01';
     bVar1 = true;
    }
   }
   else {
    bVar1 = true;
   }
   if (bVar1) {
    DAT_008048f6 = 0;
    if (DAT_008048f4 < cal_122ac) {
     DAT_008048f4 = DAT_008048f4 + 1;
    }
    else {
     block_undervoltage = 2;
    }
   }
  }
 }
 else {
  DAT_008048f2 = 0;
  DAT_008048f6 = 0;
  DAT_008048f4 = 0;
  if (acStack_8[0] == '\b') {
   block_undervoltage = 2;
  }
 }
 return;
}

/* ---- block_overvoltage_check at 0x26f68, called by: charge_limit_overvoltage */
/* [verified] highest block over the map limit */

void block_overvoltage_check(void)

{
 bool bVar1;
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_block_voltage_max(asStack_4,acStack_8);
 block_voltage_upper_limit();
 if (acStack_8[0] == '\x01') {
  bVar1 = false;
  if (asStack_4[0] < block_v_upper_limit) {
   DAT_008048ec = 0;
   if ((block_overvoltage == 1) || (block_overvoltage == 2)) {
    bVar1 = (int)asStack_4[0] <= (int)block_v_upper_limit - (int)cal_block_v_high_hysteresis;
    if (!bVar1) {
     block_overvoltage = 1;
    }
   }
   else {
    bVar1 = true;
   }
   if (bVar1) {
    DAT_008048ee = 0;
    if (DAT_008048f0 < cal_122a6) {
     DAT_008048f0 = DAT_008048f0 + 1;
    }
    else {
     block_overvoltage = 0;
    }
   }
  }
  else {
   if (DAT_00805788 == '\0') {
    if (DAT_008048ec < cal_122a2) {
     DAT_008048ec = DAT_008048ec + 1;
    }
    else {
     DAT_00805788 = '\x01';
     bVar1 = true;
    }
   }
   else {
    bVar1 = true;
   }
   if (bVar1) {
    DAT_008048f0 = 0;
    if (DAT_008048ee < cal_122a4) {
     DAT_008048ee = DAT_008048ee + 1;
    }
    else {
     block_overvoltage = 2;
    }
   }
  }
 }
 else {
  DAT_008048ec = 0;
  DAT_008048ee = 0;
  DAT_008048f0 = 0;
  if (acStack_8[0] == '\b') {
   block_overvoltage = 2;
  }
 }
 return;
}

/* ---- block_imbalance_check at 0x26b98, called by: discharge_limit_undervoltage */
/* [verified] spread inside a group */

void block_imbalance_check(void)

{
 int iVar1;
 short asStack_34 [6];
 char cStack_28;
 char cStack_24;
 int iStack_20;
 short asStack_1c [6];
 short asStack_10 [6];
 char acStack_4 [4];
 
 acStack_4[0] = '\0';
 get_group_voltage_spread(asStack_10,asStack_1c,acStack_4);
 if (acStack_4[0] == '\x01') {
  cStack_24 = '\0';
  cStack_28 = '\0';
  for (iStack_20 = 0; iStack_20 < cal_group_count; iStack_20 = iStack_20 + 1) {
   if (asStack_10[iStack_20] < asStack_1c[iStack_20]) {
    *(undefined2 *)(&DAT_008048c8 + iStack_20 * 2) = 0;
    if ((&DAT_00805782)[iStack_20] == '\0') {
     *(undefined2 *)(&DAT_008048d4 + iStack_20 * 2) = 0;
     if (*(ushort *)(&DAT_008048e0 + iStack_20 * 2) < cal_1229e) {
      *(short *)(&DAT_008048e0 + iStack_20 * 2) =
         *(short *)(&DAT_008048e0 + iStack_20 * 2) + 1;
     }
     else {
      (&DAT_00805782)[iStack_20] = 0;
     }
    }
    else {
     iVar1 = sat_s16((int)asStack_1c[iStack_20] - (int)cal_1227a);
     asStack_34[iStack_20] = (short)iVar1;
     if (asStack_34[iStack_20] < asStack_10[iStack_20]) {
      (&DAT_00805782)[iStack_20] = 1;
      cStack_28 = cStack_28 + '\x01';
     }
     else {
      *(undefined2 *)(&DAT_008048d4 + iStack_20 * 2) = 0;
      if (*(ushort *)(&DAT_008048e0 + iStack_20 * 2) < cal_1229e) {
       *(short *)(&DAT_008048e0 + iStack_20 * 2) =
          *(short *)(&DAT_008048e0 + iStack_20 * 2) + 1;
      }
      else {
       (&DAT_00805782)[iStack_20] = 0;
      }
     }
    }
   }
   else {
    *(undefined2 *)(&DAT_008048e0 + iStack_20 * 2) = 0;
    if (DAT_00805781 == '\0') {
     iVar1 = lookup_1d(&map_imbalance_delay,(int)asStack_10[iStack_20]);
     *(short *)(&DAT_008048bc + iStack_20 * 2) = (short)iVar1;
     if (*(ushort *)(&DAT_008048c8 + iStack_20 * 2) <
       *(ushort *)(&DAT_008048bc + iStack_20 * 2)) {
      *(short *)(&DAT_008048c8 + iStack_20 * 2) =
         *(short *)(&DAT_008048c8 + iStack_20 * 2) + 1;
     }
     else {
      DAT_00805781 = '\x01';
      (&DAT_00805782)[iStack_20] = 2;
      cStack_24 = cStack_24 + '\x01';
     }
    }
    else if (*(ushort *)(&DAT_008048d4 + iStack_20 * 2) < cal_1229c) {
     *(short *)(&DAT_008048d4 + iStack_20 * 2) = *(short *)(&DAT_008048d4 + iStack_20 * 2) + 1;
    }
    else {
     (&DAT_00805782)[iStack_20] = 2;
     cStack_24 = cStack_24 + '\x01';
    }
   }
  }
  if (cStack_24 == '\0') {
   if (cStack_28 == '\0') {
    block_imbalance = 0;
   }
   else {
    block_imbalance = 1;
   }
  }
  else {
   block_imbalance = 2;
  }
 }
 else {
  for (iStack_20 = 0; iStack_20 < cal_group_count; iStack_20 = iStack_20 + 1) {
   *(undefined2 *)(&DAT_008048d4 + iStack_20 * 2) = 0;
   *(undefined2 *)(&DAT_008048e0 + iStack_20 * 2) = 0;
   *(undefined2 *)(&DAT_008048c8 + iStack_20 * 2) = 0;
  }
  if (acStack_4[0] == '\b') {
   block_imbalance = 2;
  }
 }
 return;
}

/* ---- discharge_limit_pack_undervoltage at 0x23f64, called by: discharge_limit_undervoltage */
/* [verified] while pack voltage is low the limit drops from the present power, then recovers in
  steps */

void discharge_limit_pack_undervoltage(void)

{
 int iVar1;
 int iStack_8;
 int iStack_4;
 
 if (pack_undervoltage == 2) {
  if (DAT_00805765 == '\0') {
   DAT_00805765 = '\x01';
   DAT_00804818 = DAT_00804816;
   if (cal_1152e == 0) {
    iStack_8 = (int)DAT_00804816;
   }
   else {
    iStack_8 = (int)DAT_00804816 / (int)(uint)cal_1152e;
   }
   iVar1 = clamp(iStack_8,(int)cal_11528,(int)cal_11526);
   DAT_00804820 = (short)iVar1;
   iStack_4 = (int)DAT_00804818 - (int)DAT_00804820;
  }
  else {
   iStack_4 = (int)dis_lim_pack_v - (int)DAT_00804820;
  }
  iVar1 = clamp(iStack_4,(int)cal_1151c,(int)cal_dis_undervoltage_max);
  dis_lim_pack_v = (short)iVar1;
 }
 else if (pack_undervoltage != 1) {
  if (DAT_00804818 < dis_lim_pack_v) {
   DAT_00805765 = '\0';
   if (dis_lim_pack_v < cal_dis_undervoltage_max) {
    if (cal_1152a == 0) {
     iStack_8 = (int)DAT_00804818;
    }
    else {
     iStack_8 = (int)DAT_00804818 / (int)(uint)cal_1152a;
    }
    iVar1 = clamp(iStack_8,(int)cal_11520,(int)cal_1151e);
    DAT_0080481a = (short)iVar1;
    iVar1 = clamp((int)DAT_0080481a + (int)dis_lim_pack_v,(int)cal_1151c,
           (int)cal_dis_undervoltage_max);
    dis_lim_pack_v = (short)iVar1;
   }
  }
  else {
   if (cal_1152c == 0) {
    iStack_8 = (int)DAT_00804818;
   }
   else {
    iStack_8 = (int)DAT_00804818 / (int)(uint)cal_1152c;
   }
   iVar1 = clamp(iStack_8,(int)cal_11524,(int)cal_11522);
   DAT_0080481c = (short)iVar1;
   iVar1 = clamp((int)DAT_0080481c + (int)dis_lim_pack_v,(int)cal_1151c,
          (int)cal_dis_undervoltage_max);
   dis_lim_pack_v = (short)iVar1;
  }
 }
 return;
}

/* ---- discharge_limit_block_undervoltage at 0x248b4, called by: discharge_limit_undervoltage */
/* [verified] same for the lowest block */

void discharge_limit_block_undervoltage(void)

{
 int iVar1;
 int iStack_8;
 int iStack_4;
 
 if (block_undervoltage == 2) {
  if (DAT_0080576d == '\0') {
   DAT_0080576d = '\x01';
   DAT_00804842 = DAT_00804816;
   if (cal_1157a == 0) {
    iStack_8 = (int)DAT_00804816;
   }
   else {
    iStack_8 = (int)DAT_00804816 / (int)(uint)cal_1157a;
   }
   iVar1 = clamp(iStack_8,(int)cal_11574,(int)cal_11572);
   DAT_0080484a = (short)iVar1;
   iStack_4 = (int)DAT_00804842 - (int)DAT_0080484a;
  }
  else {
   iStack_4 = (int)dis_lim_block_v - (int)DAT_0080484a;
  }
  iVar1 = clamp(iStack_4,(int)cal_1151c,(int)cal_dis_undervoltage_max);
  dis_lim_block_v = (short)iVar1;
 }
 else if (block_undervoltage != 1) {
  if (DAT_00804842 < dis_lim_block_v) {
   DAT_0080576d = '\0';
   if (dis_lim_block_v < cal_dis_undervoltage_max) {
    if (cal_11576 == 0) {
     iStack_8 = (int)DAT_00804842;
    }
    else {
     iStack_8 = (int)DAT_00804842 / (int)(uint)cal_11576;
    }
    iVar1 = clamp(iStack_8,(int)cal_1156c,(int)cal_1156a);
    DAT_00804844 = (short)iVar1;
    iVar1 = clamp((int)DAT_00804844 + (int)dis_lim_block_v,(int)cal_1151c,
           (int)cal_dis_undervoltage_max);
    dis_lim_block_v = (short)iVar1;
   }
  }
  else {
   if (cal_11578 == 0) {
    iStack_8 = (int)DAT_00804842;
   }
   else {
    iStack_8 = (int)DAT_00804842 / (int)(uint)cal_11578;
   }
   iVar1 = clamp(iStack_8,(int)cal_11570,(int)cal_1156e);
   DAT_00804846 = (short)iVar1;
   iVar1 = clamp((int)DAT_00804846 + (int)dis_lim_block_v,(int)cal_1151c,
          (int)cal_dis_undervoltage_max);
   dis_lim_block_v = (short)iVar1;
  }
 }
 return;
}

/* ---- discharge_limit_block_imbalance at 0x2440c, called by: discharge_limit_undervoltage */
/* [verified] same for the block spread */

void discharge_limit_block_imbalance(void)

{
 int iVar1;
 int iStack_8;
 int iStack_4;
 
 if (block_imbalance == 2) {
  if (DAT_00805769 == '\0') {
   DAT_00805769 = '\x01';
   DAT_0080482e = DAT_00804816;
   if (cal_11556 == 0) {
    iStack_8 = (int)DAT_00804816;
   }
   else {
    iStack_8 = (int)DAT_00804816 / (int)(uint)cal_11556;
   }
   iVar1 = clamp(iStack_8,(int)cal_11550,(int)cal_1154e);
   DAT_00804836 = (short)iVar1;
   iStack_4 = (int)DAT_0080482e - (int)DAT_00804836;
  }
  else {
   iStack_4 = (int)dis_lim_imbalance - (int)DAT_00804836;
  }
  iVar1 = clamp(iStack_4,(int)cal_1151c,(int)cal_dis_undervoltage_max);
  dis_lim_imbalance = (short)iVar1;
 }
 else if (block_imbalance != 1) {
  if (DAT_0080482e < dis_lim_imbalance) {
   DAT_00805769 = '\0';
   if (dis_lim_imbalance < cal_dis_undervoltage_max) {
    if (cal_11552 == 0) {
     iStack_8 = (int)DAT_0080482e;
    }
    else {
     iStack_8 = (int)DAT_0080482e / (int)(uint)cal_11552;
    }
    iVar1 = clamp(iStack_8,(int)cal_11548,(int)cal_11546);
    DAT_00804830 = (short)iVar1;
    iVar1 = clamp((int)DAT_00804830 + (int)dis_lim_imbalance,(int)cal_1151c,
           (int)cal_dis_undervoltage_max);
    dis_lim_imbalance = (short)iVar1;
   }
  }
  else {
   if (cal_11554 == 0) {
    iStack_8 = (int)DAT_0080482e;
   }
   else {
    iStack_8 = (int)DAT_0080482e / (int)(uint)cal_11554;
   }
   iVar1 = clamp(iStack_8,(int)cal_1154c,(int)cal_1154a);
   DAT_00804832 = (short)iVar1;
   iVar1 = clamp((int)DAT_00804832 + (int)dis_lim_imbalance,(int)cal_1151c,
          (int)cal_dis_undervoltage_max);
   dis_lim_imbalance = (short)iVar1;
  }
 }
 return;
}

/* ---- charge_limit_pack_overvoltage at 0x241b8, called by: charge_limit_overvoltage */
/* [verified] same for high pack voltage */

void charge_limit_pack_overvoltage(void)

{
 int iVar1;
 int iStack_8;
 int iStack_4;
 
 if (pack_overvoltage == 2) {
  if (DAT_00805767 == '\0') {
   DAT_00805767 = '\x01';
   DAT_00804824 = DAT_00804822;
   if (cal_11544 == 0) {
    iStack_8 = (int)DAT_00804822;
   }
   else {
    iStack_8 = (int)DAT_00804822 / (int)(uint)cal_11544;
   }
   iVar1 = clamp(iStack_8,(int)cal_1153e,(int)cal_1153c);
   DAT_0080482c = (short)iVar1;
   iStack_4 = (int)DAT_00804824 - (int)DAT_0080482c;
  }
  else {
   iStack_4 = (int)chg_lim_pack_v - (int)DAT_0080482c;
  }
  iVar1 = clamp(iStack_4,(int)cal_chg_overvoltage_max,(int)cal_11532);
  chg_lim_pack_v = (short)iVar1;
 }
 else if (pack_overvoltage != 1) {
  if (chg_lim_pack_v < DAT_00804824) {
   DAT_00805767 = '\0';
   if (cal_chg_overvoltage_max < chg_lim_pack_v) {
    if (cal_11540 == 0) {
     iStack_8 = (int)DAT_00804824;
    }
    else {
     iStack_8 = (int)DAT_00804824 / (int)(uint)cal_11540;
    }
    iVar1 = clamp(iStack_8,(int)cal_11536,(int)cal_11534);
    DAT_00804826 = (short)iVar1;
    iVar1 = clamp((int)DAT_00804826 + (int)chg_lim_pack_v,(int)cal_chg_overvoltage_max,
           (int)cal_11532);
    chg_lim_pack_v = (short)iVar1;
   }
  }
  else {
   if (cal_11542 == 0) {
    iStack_8 = (int)DAT_00804824;
   }
   else {
    iStack_8 = (int)DAT_00804824 / (int)(uint)cal_11542;
   }
   iVar1 = clamp(iStack_8,(int)cal_1153a,(int)cal_11538);
   DAT_00804828 = (short)iVar1;
   iVar1 = clamp((int)DAT_00804828 + (int)chg_lim_pack_v,(int)cal_chg_overvoltage_max,
          (int)cal_11532);
   chg_lim_pack_v = (short)iVar1;
  }
 }
 return;
}

/* ---- charge_limit_block_overvoltage at 0x24660, called by: charge_limit_overvoltage */
/* [verified] same for the highest block */

void charge_limit_block_overvoltage(void)

{
 int iVar1;
 int iStack_8;
 int iStack_4;
 
 if (block_overvoltage == 2) {
  if (DAT_0080576b == '\0') {
   DAT_0080576b = '\x01';
   DAT_00804838 = DAT_00804822;
   if (cal_11568 == 0) {
    iStack_8 = (int)DAT_00804822;
   }
   else {
    iStack_8 = (int)DAT_00804822 / (int)(uint)cal_11568;
   }
   iVar1 = clamp(iStack_8,(int)cal_11562,(int)cal_11560);
   DAT_00804840 = (short)iVar1;
   iStack_4 = (int)DAT_00804838 - (int)DAT_00804840;
  }
  else {
   iStack_4 = (int)chg_lim_block_v - (int)DAT_00804840;
  }
  iVar1 = clamp(iStack_4,(int)cal_chg_overvoltage_max,(int)cal_11532);
  chg_lim_block_v = (short)iVar1;
 }
 else if (block_overvoltage != 1) {
  if (chg_lim_block_v < DAT_00804838) {
   DAT_0080576b = '\0';
   if (cal_chg_overvoltage_max < chg_lim_block_v) {
    if (cal_11564 == 0) {
     iStack_8 = (int)DAT_00804838;
    }
    else {
     iStack_8 = (int)DAT_00804838 / (int)(uint)cal_11564;
    }
    iVar1 = clamp(iStack_8,(int)cal_1155a,(int)cal_11558);
    DAT_0080483a = (short)iVar1;
    iVar1 = clamp((int)DAT_0080483a + (int)chg_lim_block_v,(int)cal_chg_overvoltage_max,
           (int)cal_11532);
    chg_lim_block_v = (short)iVar1;
   }
  }
  else {
   if (cal_11566 == 0) {
    iStack_8 = (int)DAT_00804838;
   }
   else {
    iStack_8 = (int)DAT_00804838 / (int)(uint)cal_11566;
   }
   iVar1 = clamp(iStack_8,(int)cal_1155e,(int)cal_1155c);
   DAT_0080483c = (short)iVar1;
   iVar1 = clamp((int)DAT_0080483c + (int)chg_lim_block_v,(int)cal_chg_overvoltage_max,
          (int)cal_11532);
   chg_lim_block_v = (short)iVar1;
  }
 }
 return;
}

/* ---- block_voltage_upper_limit at 0x24b08, called by: block_overvoltage_check */
/* [verified] map over temperature and current, 0.01 V, max 19.00 V per block (1.58 V per cell) */

void block_voltage_upper_limit(void)

{
 int iVar1;
 uint uVar2;
 char acStack_10 [4];
 short asStack_c [2];
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_temperature_max(asStack_4,acStack_8);
 get_battery_current_filtered(asStack_c,acStack_10);
 if ((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) {
  iVar1 = lookup_2d(&map_block_v_upper,(int)asStack_4[0],(int)asStack_c[0]);
  if (iVar1 < DAT_0080484e) {
   uVar2 = lookup_1d(&map_block_v_upper_filter,(int)asStack_4[0]);
   DAT_00804850 = (undefined2)uVar2;
   iVar1 = low_pass_q8(block_v_upper_limit * 0x100 + (int)DAT_00804852,iVar1,uVar2 & 0xffff);
   block_v_upper_limit = (short)(((uint)(iVar1 >> 8) >> 0x18) + iVar1 >> 8);
   DAT_00804852 = (short)(iVar1 % 0x100);
  }
  else {
   block_v_upper_limit = (short)iVar1;
  }
  DAT_0080484e = block_v_upper_limit;
 }
 else if ((acStack_8[0] == '\b') || (acStack_10[0] == '\b')) {
  block_v_upper_limit = cal_block_v_upper_default;
 }
 return;
}

/* ---- block_voltage_lower_limit at 0x24c64, called by: block_undervoltage_check */
/* [verified] map over temperature and current, 0.01 V */

void block_voltage_lower_limit(void)

{
 uint uVar1;
 int iVar2;
 undefined4 uStack_14;
 char acStack_10 [4];
 short asStack_c [2];
 char acStack_8 [4];
 short asStack_4 [2];
 
 get_temperature_min(asStack_4,acStack_8);
 get_battery_current_filtered(asStack_c,acStack_10);
 if ((acStack_8[0] == '\x01') && (acStack_10[0] == '\x01')) {
  if (full_soc_range_inf == 0) {
   uStack_14 = lookup_2d(&map_block_v_lower,(int)asStack_4[0],(int)asStack_c[0]);
  }
  else {
   uStack_14 = lookup_2d(&map_block_v_lower_full_range,(int)asStack_4[0],(int)asStack_c[0]);
  }
  if (block_v_lower_limit < uStack_14) {
   uVar1 = lookup_1d(&map_block_v_lower_filter,(int)asStack_4[0]);
   DAT_00804858 = (undefined2)uVar1;
   iVar2 = low_pass_s16((int)block_v_lower_limit,(int *)0x8044cc,(int)uStack_14._2_2_,
              uVar1 & 0xffff);
   block_v_lower_limit = (short)iVar2;
  }
  else {
   block_v_lower_limit = uStack_14._2_2_;
  }
  DAT_00804856 = block_v_lower_limit;
 }
 else if ((acStack_8[0] == '\b') || (acStack_10[0] == '\b')) {
  block_v_lower_limit = cal_block_v_lower_default;
 }
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map_block_v_upper_filter at 0x10328 [verified]  */
const int16_t map_block_v_upper_filter_x[8] = { -300, -250, -200, -100, 0, 100, 250, 400 }; /* 0x1177e */
const uint16_t map_block_v_upper_filter_y[8] = { 32, 32, 32, 32, 32, 32, 32, 32 }; /* 0x117ce */
/* map_block_v_upper at 0x10334 [verified] 0.01 V, x temperature 0.1 degC, y current 0.01 A */
const int16_t map_block_v_upper_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x1178e */
const int16_t map_block_v_upper_y[16] = { -6960, -5710, -4810, -4030, -3870, -3300, -2870, -2390, -1500, -1360, -600, -510, -320, -300, -240, 0 }; /* 0x117ae */
const int16_t map_block_v_upper_z[16][16] = {
    { 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1730, 1721, 1713 }, /* y = -6960 */
    { 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1866, 1730, 1721, 1713 }, /* y = -5710 */
    { 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1871, 1841, 1730, 1721, 1713 }, /* y = -4810 */
    { 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1870, 1846, 1820, 1730, 1721, 1713 }, /* y = -4030 */
    { 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1894, 1865, 1841, 1816, 1730, 1721, 1713 }, /* y = -3870 */
    { 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1877, 1871, 1843, 1823, 1800, 1730, 1721, 1713 }, /* y = -3300 */
    { 1900, 1900, 1900, 1900, 1900, 1900, 1900, 1880, 1859, 1853, 1827, 1809, 1788, 1730, 1721, 1713 }, /* y = -2870 */
    { 1900, 1900, 1900, 1900, 1900, 1900, 1878, 1859, 1840, 1834, 1809, 1794, 1775, 1730, 1721, 1713 }, /* y = -2390 */
    { 1900, 1900, 1900, 1900, 1900, 1855, 1836, 1818, 1804, 1798, 1775, 1765, 1751, 1730, 1721, 1713 }, /* y = -1500 */
    { 1900, 1900, 1900, 1900, 1900, 1848, 1830, 1812, 1799, 1793, 1770, 1758, 1745, 1726, 1718, 1709 }, /* y = -1360 */
    { 1900, 1900, 1900, 1900, 1838, 1803, 1782, 1768, 1758, 1752, 1735, 1723, 1715, 1705, 1699, 1692 }, /* y = -600 */
    { 1900, 1900, 1900, 1900, 1824, 1791, 1772, 1760, 1750, 1745, 1730, 1719, 1711, 1702, 1697, 1690 }, /* y = -510 */
    { 1900, 1900, 1900, 1846, 1791, 1765, 1751, 1741, 1733, 1729, 1718, 1710, 1703, 1697, 1693, 1686 }, /* y = -320 */
    { 1900, 1900, 1894, 1841, 1788, 1763, 1749, 1739, 1732, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -300 */
    { 1900, 1900, 1872, 1841, 1788, 1763, 1749, 1739, 1732, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = -240 */
    { 1872, 1872, 1872, 1841, 1788, 1763, 1749, 1739, 1732, 1728, 1717, 1709, 1703, 1696, 1692, 1685 }, /* y = 0 */
}; /* 0x1157c */
/* map_block_v_lower_filter at 0x10348 [verified]  */
const int16_t map_block_v_lower_filter_x[8] = { -300, -250, -200, -100, 0, 100, 250, 400 }; /* 0x11be0 */
const uint16_t map_block_v_lower_filter_y[8] = { 32, 32, 32, 32, 32, 32, 32, 32 }; /* 0x11c70 */
/* map_block_v_lower at 0x10354 [verified] 0.01 V, x temperature 0.1 degC, y current 0.01 A */
const int16_t map_block_v_lower_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x11bf0 */
const int16_t map_block_v_lower_y[16] = { 0, 330, 600, 720, 1500, 1760, 2660, 2890, 2910, 4220, 6130, 7300, 9620, 11410, 13500, 14490 }; /* 0x11c30 */
const int16_t map_block_v_lower_z[16][16] = {
    { 1452, 1452, 1456, 1462, 1467, 1470, 1470, 1470, 1470, 1470, 1470, 1470, 1470, 1470, 1470, 1470 }, /* y = 0 */
    { 1095, 1095, 1293, 1393, 1421, 1428, 1428, 1441, 1450, 1453, 1457, 1459, 1461, 1462, 1463, 1464 }, /* y = 330 */
    { 1095, 1095, 1156, 1337, 1383, 1392, 1393, 1417, 1434, 1439, 1447, 1451, 1454, 1455, 1457, 1458 }, /* y = 600 */
    { 1095, 1095, 1095, 1311, 1366, 1376, 1377, 1406, 1426, 1433, 1442, 1446, 1450, 1452, 1454, 1456 }, /* y = 720 */
    { 1095, 1095, 1095, 1149, 1257, 1276, 1277, 1337, 1378, 1393, 1412, 1421, 1429, 1431, 1437, 1440 }, /* y = 1500 */
    { 1095, 1095, 1095, 1095, 1221, 1242, 1244, 1314, 1363, 1380, 1402, 1412, 1421, 1425, 1431, 1435 }, /* y = 1760 */
    { 1095, 1095, 1095, 1095, 1095, 1125, 1127, 1234, 1307, 1333, 1366, 1383, 1396, 1401, 1411, 1417 }, /* y = 2660 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1098, 1213, 1293, 1322, 1357, 1375, 1390, 1395, 1406, 1412 }, /* y = 2890 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1211, 1292, 1320, 1357, 1374, 1389, 1395, 1406, 1412 }, /* y = 2910 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1212, 1253, 1306, 1331, 1353, 1361, 1377, 1385 }, /* y = 4220 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1155, 1231, 1269, 1300, 1311, 1335, 1347 }, /* y = 6130 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1186, 1230, 1267, 1281, 1309, 1324 }, /* y = 7300 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1154, 1203, 1221, 1258, 1277 }, /* y = 9620 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1153, 1175, 1218, 1241 }, /* y = 11410 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1121, 1172, 1199 }, /* y = 13500 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1150, 1179 }, /* y = 14490 */
}; /* 0x117de */
/* map_block_v_lower_full_range at 0x10368 [verified] 0.01 V, used when full_soc_range is set */
const int16_t map_block_v_lower_full_range_x[16] = { -400, -300, -200, -100, 0, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600 }; /* 0x11c10 */
const int16_t map_block_v_lower_full_range_y[16] = { 0, 188, 420, 1088, 1474, 1915, 2525, 3374, 4705, 5859, 6571, 8060, 10049, 12391, 14322, 15981 }; /* 0x11c50 */
const int16_t map_block_v_lower_full_range_z[16][16] = {
    { 1452, 1452, 1456, 1462, 1467, 1470, 1389, 1397, 1407, 1413, 1417, 1419, 1419, 1419, 1419, 1419 }, /* y = 0 */
    { 1247, 1247, 1362, 1422, 1441, 1446, 1373, 1381, 1393, 1402, 1408, 1412, 1413, 1414, 1415, 1415 }, /* y = 188 */
    { 1222, 1222, 1246, 1374, 1408, 1416, 1353, 1361, 1377, 1389, 1397, 1403, 1406, 1409, 1410, 1410 }, /* y = 420 */
    { 1149, 1149, 1194, 1235, 1315, 1329, 1295, 1305, 1329, 1349, 1365, 1377, 1386, 1391, 1395, 1395 }, /* y = 1088 */
    { 1107, 1107, 1163, 1210, 1261, 1279, 1286, 1295, 1302, 1327, 1347, 1362, 1374, 1382, 1386, 1386 }, /* y = 1474 */
    { 1095, 1095, 1128, 1185, 1235, 1267, 1276, 1286, 1294, 1301, 1326, 1346, 1360, 1370, 1376, 1376 }, /* y = 1915 */
    { 1095, 1095, 1095, 1152, 1213, 1252, 1263, 1274, 1282, 1290, 1297, 1322, 1341, 1355, 1362, 1362 }, /* y = 2525 */
    { 1095, 1095, 1095, 1105, 1183, 1231, 1244, 1257, 1266, 1275, 1282, 1290, 1315, 1333, 1343, 1343 }, /* y = 3374 */
    { 1095, 1095, 1095, 1095, 1136, 1198, 1214, 1230, 1241, 1251, 1259, 1268, 1274, 1299, 1312, 1312 }, /* y = 4705 */
    { 1095, 1095, 1095, 1095, 1095, 1170, 1188, 1207, 1219, 1230, 1240, 1249, 1256, 1270, 1286, 1286 }, /* y = 5859 */
    { 1095, 1095, 1095, 1095, 1095, 1152, 1173, 1193, 1205, 1217, 1228, 1238, 1245, 1252, 1270, 1270 }, /* y = 6571 */
    { 1095, 1095, 1095, 1095, 1095, 1115, 1139, 1163, 1177, 1191, 1202, 1213, 1221, 1229, 1236, 1244 }, /* y = 8060 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1124, 1139, 1155, 1168, 1181, 1189, 1198, 1206, 1215 }, /* y = 10049 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1113, 1128, 1143, 1152, 1161, 1171, 1181 }, /* y = 12391 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1111, 1121, 1132, 1142, 1153 }, /* y = 14322 */
    { 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1095, 1106, 1117, 1128 }, /* y = 15981 */
}; /* 0x119de */
/* map_imbalance_delay at 0x10440 [verified] 10 ms counts over spread 0.01 V */
const int16_t map_imbalance_delay_x[8] = { 0, 50, 60, 78, 100, 150, 200, 250 }; /* 0x1227c */
const uint16_t map_imbalance_delay_y[8] = { 3000, 3000, 10, 10, 10, 10, 10, 10 }; /* 0x1228c */
const int16_t cal_dis_undervoltage_max = 13000; /* 0x1151a [verified] W */
const int16_t cal_1151c = 0; /* 0x1151c */
const int16_t cal_1151e = 4; /* 0x1151e */
const int16_t cal_11520 = 1; /* 0x11520 */
const int16_t cal_11522 = 4; /* 0x11522 */
const int16_t cal_11524 = 1; /* 0x11524 */
const int16_t cal_11526 = 54; /* 0x11526 */
const int16_t cal_11528 = 1; /* 0x11528 */
const uint16_t cal_1152a = 3500; /* 0x1152a */
const uint16_t cal_1152c = 3500; /* 0x1152c */
const uint16_t cal_1152e = 350; /* 0x1152e */
const int16_t cal_chg_overvoltage_max = -12400; /* 0x11530 [verified] W */
const int16_t cal_11532 = 0; /* 0x11532 */
const int16_t cal_11534 = -1; /* 0x11534 */
const int16_t cal_11536 = -5; /* 0x11536 */
const int16_t cal_11538 = -1; /* 0x11538 */
const int16_t cal_1153a = -5; /* 0x1153a */
const int16_t cal_1153c = -1; /* 0x1153c */
const int16_t cal_1153e = -26; /* 0x1153e */
const uint16_t cal_11540 = 2300; /* 0x11540 */
const uint16_t cal_11542 = 2300; /* 0x11542 */
const uint16_t cal_11544 = 560; /* 0x11544 */
const int16_t cal_11546 = 1; /* 0x11546 */
const int16_t cal_11548 = 1; /* 0x11548 */
const int16_t cal_1154a = 1; /* 0x1154a */
const int16_t cal_1154c = 1; /* 0x1154c */
const int16_t cal_1154e = 130; /* 0x1154e */
const int16_t cal_11550 = 1; /* 0x11550 */
const uint16_t cal_11552 = 14000; /* 0x11552 */
const uint16_t cal_11554 = 14000; /* 0x11554 */
const uint16_t cal_11556 = 100; /* 0x11556 */
const int16_t cal_11558 = -1; /* 0x11558 */
const int16_t cal_1155a = -5; /* 0x1155a */
const int16_t cal_1155c = -1; /* 0x1155c */
const int16_t cal_1155e = -5; /* 0x1155e */
const int16_t cal_11560 = -1; /* 0x11560 */
const int16_t cal_11562 = -26; /* 0x11562 */
const uint16_t cal_11564 = 2300; /* 0x11564 */
const uint16_t cal_11566 = 2300; /* 0x11566 */
const uint16_t cal_11568 = 560; /* 0x11568 */
const int16_t cal_1156a = 4; /* 0x1156a */
const int16_t cal_1156c = 1; /* 0x1156c */
const int16_t cal_1156e = 4; /* 0x1156e */
const int16_t cal_11570 = 1; /* 0x11570 */
const int16_t cal_11572 = 54; /* 0x11572 */
const int16_t cal_11574 = 1; /* 0x11574 */
const uint16_t cal_11576 = 3500; /* 0x11576 */
const uint16_t cal_11578 = 3500; /* 0x11578 */
const uint16_t cal_1157a = 350; /* 0x1157a */
const int16_t cal_block_v_upper_default = 1900; /* 0x1177c [verified] 0.01 V */
const int16_t cal_block_v_lower_default = 1100; /* 0x11bde [verified] 0.01 V */
const int16_t cal_pack_v_low = 8400; /* 0x12268 [verified] 0.01 V */
const int16_t cal_pack_v_low_hysteresis = 100; /* 0x1226a [verified] 0.01 V */
const uint16_t cal_1226c = 10; /* 0x1226c */
const uint16_t cal_1226e = 10; /* 0x1226e */
const int16_t cal_pack_v_high = 13440; /* 0x12270 [verified] 0.01 V */
const int16_t cal_pack_v_high_hysteresis = 100; /* 0x12272 [verified] 0.01 V */
const uint16_t cal_12274 = 10; /* 0x12274 */
const uint16_t cal_12276 = 10; /* 0x12276 */
const int16_t cal_1227a = 10; /* 0x1227a */
const uint16_t cal_1229c = 10; /* 0x1229c */
const uint16_t cal_1229e = 10; /* 0x1229e */
const int16_t cal_block_v_high_hysteresis = 10; /* 0x122a0 [verified] 0.01 V */
const uint16_t cal_122a2 = 0; /* 0x122a2 */
const uint16_t cal_122a4 = 10; /* 0x122a4 */
const uint16_t cal_122a6 = 10; /* 0x122a6 */
const int16_t cal_block_v_low_hysteresis = 10; /* 0x122a8 [verified] 0.01 V */
const uint16_t cal_122aa = 0; /* 0x122aa */
const uint16_t cal_122ac = 10; /* 0x122ac */
const uint16_t cal_122ae = 10; /* 0x122ae */
const int8_t cal_group_count = 3; /* 0x14646 [verified] */

/* ===== GLOBALS USED ===== */
extern short dis_lim_pack_v; /* 0x80481e [verified] W */
extern short chg_lim_pack_v; /* 0x80482a [verified] W */
extern short dis_lim_imbalance; /* 0x804834 [verified] W */
extern short chg_lim_block_v; /* 0x80483e [verified] W */
extern short dis_lim_block_v; /* 0x804848 [verified] W */
extern short block_v_upper_limit; /* 0x80484c [verified] 0.01 V */
extern short block_v_lower_limit; /* 0x804854 [verified] 0.01 V */
extern byte pack_undervoltage; /* 0x805764 [verified] 0 no, 1 recovering, 2 yes */
extern byte pack_overvoltage; /* 0x805766 [verified] 0 no, 1 recovering, 2 yes */
extern byte block_imbalance; /* 0x805768 [verified] 0 no, 1 recovering, 2 yes */
extern byte block_overvoltage; /* 0x80576a [verified] 0 no, 1 recovering, 2 yes */
extern byte block_undervoltage; /* 0x80576c [verified] 0 no, 1 recovering, 2 yes */
extern sbyte full_soc_range_inf; /* 0x808e9d [inferred] */

/* ===== OTHER FUNCTIONS CALLED ===== */
void get_battery_current_filtered(short *param_1,undefined1 *param_2);
void get_temperature_max(short *param_1,undefined1 *param_2);
void get_temperature_min(short *param_1,undefined1 *param_2);
void get_pack_voltage(short *param_1,undefined1 *param_2);
void get_group_voltage_spread(int param_1,int param_2,undefined1 *param_3);
void get_block_voltage_max(short *param_1,undefined1 *param_2);
void get_block_voltage_min(short *param_1,undefined1 *param_2);
void discharge_limit_pack_undervoltage(void);
void charge_limit_pack_overvoltage(void);
void discharge_limit_block_imbalance(void);
void charge_limit_block_overvoltage(void);
void discharge_limit_block_undervoltage(void);
void block_voltage_upper_limit(void);
void block_voltage_lower_limit(void);
void pack_undervoltage_check(void);
void pack_overvoltage_check(void);
void discharge_limit_undervoltage(void);
void block_imbalance_check(void);
void block_overvoltage_check(void);
void block_undervoltage_check(void);
void charge_limit_overvoltage(void);
int lookup_1d(map1d *map,int x);
int lookup_2d(map2d *map,int x,int y);
int sat_s16(int x);
int clamp(int x,int lo,int hi);
int max(int a,int b);
int low_pass_q8(int old_q8,int x,int gain);
int low_pass_s16(int old,int *rest,int x,int gain);
