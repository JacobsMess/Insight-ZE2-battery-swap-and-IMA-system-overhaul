/* MCM_3_can_and_limits_task. From 1K001-RBJ-J040. Self-contained part: functions first, then the calibration values and globals they use.
   Included: can_and_limits_task */

/* ===== FUNCTIONS ===== */
/* ---- can_and_limits_task at 0x59460, called by: FUN_00031280 */
/* WARNING: Removing unreachable block (ram,0x0005b098) */
/* WARNING: Removing unreachable block (ram,0x0005b070) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [verified] receives the tunnelled I-CAN frames, runs the torque limits, builds
  0x111/0x141/0x143/0x19C */

void can_and_limits_task(void)

{
 undefined4 uVar1;
 undefined4 uVar2;
 undefined4 uVar3;
 undefined4 uVar4;
 char cVar5;
 int iVar6;
 uint uVar7;
 byte bVar8;
 short sVar9;
 undefined2 uVar10;
 int iVar11;
 int iVar12;
 undefined4 uVar13;
 byte bVar14;
 ushort uVar15;
 undefined4 uVar16;
 byte bVar17;
 int iVar18;
 uint uVar19;
 int iVar20;
 int iVar21;
 int iVar22;
 uint uVar23;
 byte *pbVar24;
 undefined1 *puVar25;
 undefined1 *puVar26;
 char cVar27;
 char cVar28;
 uint uVar29;
 bool bVar30;
 undefined2 uStack_12a;
 short sStack_128;
 undefined2 uStack_126;
 undefined2 uStack_124;
 char cStack_122;
 char cStack_121;
 char cStack_120;
 char cStack_11f;
 char cStack_11e;
 char cStack_11d;
 char cStack_11c;
 char cStack_11b;
 char cStack_11a;
 char cStack_119;
 char cStack_118;
 char cStack_117;
 char cStack_116;
 char cStack_115;
 int iStack_114;
 int iStack_110;
 int iStack_10c;
 int iStack_108;
 int local_104;
 int local_100;
 char local_fc;
 char local_fb;
 undefined2 uStack_fa;
 undefined2 uStack_f8;
 undefined2 uStack_f6;
 undefined4 uStack_f4;
 undefined4 uStack_f0;
 ushort uStack_ec;
 char cStack_e9;
 int iStack_e8;
 int iStack_e4;
 undefined1 *puStack_e0;
 uint uStack_dc;
 int iStack_d8;
 char cStack_d3;
 byte bStack_d2;
 undefined1 local_d1;
 undefined1 local_d0;
 undefined1 local_cf;
 char cStack_ce;
 char cStack_cd;
 int iStack_cc;
 char cStack_c6;
 char cStack_c5;
 undefined2 uStack_c4;
 char local_c2;
 char local_c1;
 undefined4 local_c0;
 undefined1 local_bb;
 byte bStack_b9;
 undefined1 local_b8;
 undefined1 local_b6;
 undefined2 uStack_b4;
 int iStack_b0;
 int iStack_ac;
 short sStack_a8;
 undefined1 uStack_a5;
 int iStack_a4;
 int iStack_a0;
 undefined1 local_99 [9];
 short sStack_90;
 short local_8e;
 undefined2 uStack_8c;
 undefined2 uStack_8a;
 int iStack_88;
 int iStack_84;
 int iStack_80;
 int iStack_7c;
 int iStack_78;
 undefined4 uStack_74;
 int iStack_70;
 byte bStack_6a;
 char cStack_69;
 byte *pbStack_68;
 undefined4 uStack_64;
 int iStack_60;
 byte bStack_5a;
 undefined1 uStack_59;
 undefined1 uStack_58;
 undefined1 uStack_57;
 undefined1 uStack_56;
 undefined1 uStack_55;
 undefined1 uStack_54;
 undefined1 uStack_53;
 undefined1 uStack_52;
 byte local_50 [34];
 byte bStack_2e;
 char cStack_2d;
 
 iVar11 = FUN_0004a36c();
 if (cal_1a314 == 1) {
  iVar20 = DAT_03ff52c4;
 }
 else if (cal_1a314 == 2) {
  iVar20 = DAT_03ff52c0;
 }
 else if (cal_1a314 == 3) {
  iVar20 = DAT_03ff52c8;
 }
 else {
  iVar20 = motor_speed_signed_q8_inf;
 }
 if ((DAT_03ff535a & 0xf) != 1) {
  iVar20 = 0;
 }
 if (iVar11 == 0) {
  DAT_03ff5b6a = cal_1a316;
  if (iVar20 < cal_1a318) {
   DAT_03ff538c = '\x01';
  }
 }
 else if (((DAT_03ff538c != '\0') && (DAT_03ff5b6a == 0)) &&
     (DAT_03ff538c = '\0', iVar20 < cal_1a31c)) {
  FUN_00047ad4();
 }
 iVar11 = FUN_00049290();
 iVar20 = FUN_00049284();
 bVar8 = DAT_03ff4d22;
 cVar27 = DAT_03ff4d20;
 DAT_03ff53f8 = (byte)(iVar11 << 4) | (byte)iVar20;
 if ((iVar11 == 8) || (iVar20 == 8)) {
  uVar29 = (uint)(byte)DAT_03ff4ddc;
  DAT_03ff4d14 = DAT_03ff4d20;
  critical_enter_inf(8);
  DAT_03ff4cdf = 1;
  (&DAT_03ff4cf9)[uVar29] = 1;
  DAT_03ff4e62 = '\0';
  (&DAT_03ff4e7c)[uVar29] = 0;
  if (DAT_03ff4cdd == '\0') {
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
   DAT_03ff4d16 = cVar27;
   DAT_03ff4cdd = '\x01';
  }
  DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
  if (DAT_03ff4d15 == 3) {
   DAT_03ff4d15 = 2;
  }
  critical_exit_inf();
 }
 else if ((iVar11 == 4) || (iVar20 == 4)) {
  DAT_03ff4e98 = 1;
 }
 else {
  DAT_03ff4e98 = 0;
  uVar29 = (uint)(byte)DAT_03ff4ddc;
  if ((DAT_03ff4e62 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4ddc] == '\0') &&
    (&DAT_03ff4cf9)[(byte)DAT_03ff4ddc] == '\0') {
   bVar8 = 1;
   DAT_03ff4e62 = '\x01';
   critical_enter_inf(8);
   iVar11 = 0;
   do {
    if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
     bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
    }
    if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
     bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
    }
    if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
     bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
    }
    iVar11 = iVar11 + 3;
   } while (iVar11 < 0x1b);
   if (bVar8 != 0) {
    (&DAT_03ff4e7c)[uVar29] = bVar8;
   }
   critical_exit_inf();
  }
 }
 cVar5 = DAT_03ff5add;
 cVar28 = DAT_03ff5adc;
 iVar11 = FUN_0004ad88(&DAT_03ff517a);
 bVar8 = DAT_03ff4d66;
 cVar27 = DAT_03ff4d64;
 bVar14 = (byte)DAT_03ff4dfe;
 switch(DAT_03ff5177) {
 case 0:
  if (cVar28 == '\0' && cVar5 == '\0') {
   if (iVar11 == 0) {
    if (DAT_03ff5b50 == 0) {
     DAT_03ff5b4e = cal_1a208;
     DAT_03ff5177 = 4;
    }
   }
   else {
    DAT_03ff5b50 = cal_1a20a;
    DAT_03ff5b52 = cal_1a20c;
    DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
    DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
    DAT_03ff5177 = 1;
   }
  }
  else {
   DAT_03ff5177 = 2;
  }
  break;
 case 1:
 case 0x11:
  if (cVar28 == '\0' && cVar5 == '\0') {
   if (DAT_03ff51aa == '\0') {
    if (iVar11 == 0) {
     if (DAT_03ff5b50 == 0) {
      DAT_03ff5b4e = cal_1a208;
      DAT_03ff5177 = 4;
     }
    }
    else {
     DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
     DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
     DAT_03ff5b50 = cal_1a20a;
     if ((DAT_03ff5b52 == 0) && (DAT_03ff5177 != 0x11)) {
      DAT_03ff5177 = 0x11;
      if ((DAT_03ff4e73 == '\0' && (&DAT_03ff4e7c)[bVar14] == '\0') &&
        (&DAT_03ff4cf9)[bVar14] == '\0') {
       bVar8 = 1;
       DAT_03ff4e73 = '\x01';
       critical_enter_inf(8);
       iVar11 = 0;
       do {
        if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
         bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
        }
        if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
         bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
        }
        if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
         bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
        }
        iVar11 = iVar11 + 3;
       } while (iVar11 < 0x1b);
       if (bVar8 != 0) {
        (&DAT_03ff4e7c)[bVar14] = bVar8;
       }
       critical_exit_inf();
      }
     }
    }
   }
   else {
    DAT_03ff5b4e = cal_1a208;
    DAT_03ff5177 = 4;
   }
  }
  else {
   DAT_03ff5177 = 2;
  }
  break;
 case 2:
  if (iVar11 != 0) {
   DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
   DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
  }
  if (cVar28 == '\0' && cVar5 == '\0') {
   DAT_03ff5b50 = cal_1a20e;
   DAT_03ff5177 = 0;
  }
  break;
 default:
  DAT_03ff5177 = 0;
  break;
 case 4:
  if (cVar28 == '\0' && cVar5 == '\0') {
   if (DAT_03ff51aa == '\0') {
    if (iVar11 == 0) {
     if (DAT_03ff5b4e == 0) {
      DAT_03ff5177 = 8;
      DAT_03ff4d14 = DAT_03ff4d64;
      critical_enter_inf();
      DAT_03ff4cf0 = 1;
      (&DAT_03ff4cf9)[bVar14] = 1;
      DAT_03ff4e73 = '\0';
      (&DAT_03ff4e7c)[bVar14] = 0;
      if (DAT_03ff4cdd == '\0') {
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
       DAT_03ff4d16 = cVar27;
       DAT_03ff4cdd = '\x01';
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
      if (DAT_03ff4d15 == 3) {
       DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
     }
    }
    else {
     DAT_03ff51ac = (DAT_03ff51a2 & 1) != 0;
     DAT_03ff51ab = (DAT_03ff51a2 & 2) != 0;
     DAT_03ff5b50 = cal_1a20a;
     DAT_03ff5b52 = cal_1a20c;
     DAT_03ff5177 = 1;
    }
   }
   else {
    DAT_03ff5177 = 8;
    DAT_03ff4d14 = DAT_03ff4d64;
    critical_enter_inf();
    DAT_03ff4cf0 = 1;
    (&DAT_03ff4cf9)[bVar14] = 1;
    DAT_03ff4e73 = '\0';
    (&DAT_03ff4e7c)[bVar14] = 0;
    if (DAT_03ff4cdd == '\0') {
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
     DAT_03ff4d16 = cVar27;
     DAT_03ff4cdd = '\x01';
    }
    DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
    if (DAT_03ff4d15 == 3) {
     DAT_03ff4d15 = 2;
    }
    critical_exit_inf();
   }
  }
  else {
   DAT_03ff5177 = 2;
  }
  break;
 case 8:
  break;
 }
 DAT_03ff5179 = DAT_03ff5177 & 0xf;
 bVar8 = FUN_0004f72c(DAT_03ff5177,DAT_03ff5178);
 DAT_03ff5178 = bVar8 & 0xf;
 uStack_12a = 0;
 sStack_128 = 0;
 iVar11 = 1;
 if (cal_18700 == 0) {
  if (DAT_03ff5adc == '\0' && DAT_03ff5add == '\0') {
   iVar20 = FUN_0004a36c();
   get_supply_voltages_inf(&uStack_12a,&sStack_128);
   if (DAT_03ff5397 == '\x01') {
    if (sStack_128 < DAT_03ff53d2) {
     DAT_03ff5397 = '\x02';
     DAT_03ff5b7e = DAT_03ff53aa;
    }
   }
   else if (sStack_128 < DAT_03ff53be) {
    DAT_03ff5b7e = DAT_03ff53aa;
   }
   else if (DAT_03ff5b7e == 0) {
    DAT_03ff5397 = '\x01';
   }
   if ((iVar20 == 0) || (DAT_03ff5397 != '\x01')) {
    DAT_03ff521a = 6;
    DAT_03ff521b = 6;
   }
   else {
    if ((DAT_03ff5212 == '\b') || (DAT_03ff5212 == '\x04')) {
     DAT_03ff521a = 3;
    }
    else {
     DAT_03ff521a = 1;
    }
    if ((DAT_03ff5213 == '\b') || (DAT_03ff5213 == '\x04')) {
     DAT_03ff521b = 3;
    }
    else {
     DAT_03ff521b = 1;
    }
   }
  }
  else {
   DAT_03ff521a = 2;
   DAT_03ff521b = 2;
  }
 }
 else {
  DAT_03ff521a = 4;
  DAT_03ff521b = 4;
 }
 DAT_03ff5170 = can_rx_supervise(0x158,0,0,(int)cal_1a200,0,(int)DAT_03ff5214);
 DAT_03ff5171 = can_rx_supervise(0x191,1,0,(int)cal_1a201,0,(int)DAT_03ff5214);
 DAT_03ff5172 = can_rx_supervise(0x324,6,0,(int)cal_1a202,0,(int)DAT_03ff5214);
 if (DAT_03ff5179 == 8) {
  iVar20 = 1;
 }
 else {
  iVar11 = (int)(char)(DAT_03ff5218 | DAT_03ff51ab);
  iVar20 = (int)DAT_03ff5216;
 }
 rx_115_status = can_rx_supervise(0x115,2,1,(int)cal_1a203,0,iVar11);
 rx_17D_status = can_rx_supervise(0x17d,3,1,(int)cal_1a205,0,iVar11);
 rx_318_status = can_rx_supervise(0x318,4,1,(int)cal_1a206,0,iVar11);
 rx_179_status = can_rx_supervise(0x179,5,1,(int)cal_1a204,0,iVar20);
 cVar5 = DAT_03ff5215;
 cStack_115 = 0;
 cStack_116 = 0;
 iVar11 = FUN_0004c394(0,6);
 iVar20 = FUN_0004c394(1,6);
 iVar12 = FUN_0004c394(6,6);
 bVar14 = DAT_03ff4d82;
 cVar28 = DAT_03ff4d80;
 bVar8 = DAT_03ff4d7e;
 cVar27 = DAT_03ff4d7c;
 cStack_11d = (&DAT_03ff51ec)[iVar11];
 cStack_11e = (&DAT_03ff51ec)[iVar20];
 cStack_11f = (&DAT_03ff51ec)[iVar12];
 cStack_120 = (&DAT_03ff51fa)[iVar11];
 cStack_121 = (&DAT_03ff51fa)[iVar20];
 cStack_122 = (&DAT_03ff51fa)[iVar12];
 if (cVar5 == '\b') {
  DAT_03ff5215 = '\b';
 }
 else if (((cStack_11d == '\x02') || (cStack_11e == '\x02')) || (cStack_11f == '\x02')) {
  DAT_03ff5215 = '\x02';
 }
 else if (((cStack_11d == '\b') || (cStack_11e == '\b')) || (cStack_11f == '\b')) {
  if (((cStack_120 == '\x04') || (cStack_121 == '\x04')) || (cStack_122 == '\x04')) {
   DAT_03ff4e9f = 1;
  }
  else if (((cStack_120 == '\x01') || (cStack_121 == '\x01')) || (cStack_122 == '\x01')) {
   uVar29 = (uint)(byte)DAT_03ff4e0a;
   DAT_03ff4d14 = DAT_03ff4d7c;
   critical_enter_inf(8);
   DAT_03ff4cf6 = 1;
   (&DAT_03ff4cf9)[uVar29] = 1;
   DAT_03ff4e79 = '\0';
   (&DAT_03ff4e7c)[uVar29] = 0;
   if (DAT_03ff4cdd == '\0') {
    uStack_126 = DAT_03ff535c;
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
    DAT_03ff4d16 = cVar27;
    DAT_03ff4cdd = '\x01';
   }
   DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
   if (DAT_03ff4d15 == 3) {
    DAT_03ff4d15 = 2;
   }
   critical_exit_inf();
  }
  else {
   uVar29 = (uint)(byte)DAT_03ff4e0c;
   DAT_03ff4d14 = DAT_03ff4d80;
   critical_enter_inf(8);
   DAT_03ff4cf7 = 1;
   (&DAT_03ff4cf9)[uVar29] = 1;
   DAT_03ff4e7a = '\0';
   (&DAT_03ff4e7c)[uVar29] = 0;
   if (DAT_03ff4cdd == '\0') {
    uStack_124 = DAT_03ff535c;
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
    DAT_03ff4d16 = cVar28;
    DAT_03ff4cdd = '\x01';
   }
   DAT_03ff4d15 = DAT_03ff4d15 | bVar14;
   if (DAT_03ff4d15 == 3) {
    DAT_03ff4d15 = 2;
   }
   critical_exit_inf();
  }
  DAT_03ff5214 = '\x01';
  DAT_03ff5215 = '\b';
 }
 else if (((cStack_11d == '\x04') || (cStack_11e == '\x04')) || (cStack_11f == '\x04')) {
  DAT_03ff5215 = '\x04';
 }
 else if (((cStack_11d == '\0') || (cStack_11e == '\0')) || (cStack_11f == '\0')) {
  DAT_03ff5215 = '\0';
 }
 else if (((cStack_11d == '\x11') && (cStack_11e == '\x11')) && (cStack_11f == '\x11')) {
  if (cVar5 != '\x11') {
   uVar29 = (uint)(byte)DAT_03ff4e0a;
   if ((DAT_03ff4e79 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4e0a] == '\0') &&
     (&DAT_03ff4cf9)[(byte)DAT_03ff4e0a] == '\0') {
    bVar8 = 1;
    DAT_03ff4e79 = '\x01';
    critical_enter_inf(8);
    iVar11 = 0;
    do {
     if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
      bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
     }
     if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
      bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
     }
     if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
      bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
     }
     iVar11 = iVar11 + 3;
    } while (iVar11 < 0x1b);
    if (bVar8 != 0) {
     (&DAT_03ff4e7c)[uVar29] = bVar8;
    }
    critical_exit_inf();
   }
   cVar27 = DAT_03ff4d80;
   bVar8 = (byte)DAT_03ff4e0c;
   if ((DAT_03ff4e7a == '\0' && (&DAT_03ff4e7c)[bVar8] == '\0') &&
     (&DAT_03ff4cf9)[bVar8] == '\0') {
    bVar14 = 1;
    DAT_03ff4e7a = '\x01';
    critical_enter_inf(8);
    iVar11 = 0;
    do {
     if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
      bVar14 = bVar14 & (&DAT_03ff4e61)[iVar11];
     }
     if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
      bVar14 = bVar14 & (&DAT_03ff4e62)[iVar11];
     }
     if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
      bVar14 = bVar14 & (&DAT_03ff4e63)[iVar11];
     }
     iVar11 = iVar11 + 3;
    } while (iVar11 < 0x1b);
    if (bVar14 != 0) {
     (&DAT_03ff4e7c)[bVar8] = bVar14;
    }
    critical_exit_inf();
   }
  }
  DAT_03ff5215 = '\x11';
 }
 else {
  DAT_03ff5215 = '\x01';
 }
 cVar28 = DAT_03ff5219;
 iVar11 = FUN_0004c394(2,6);
 iVar20 = FUN_0004c394(3,6);
 iVar12 = FUN_0004c394(4,6);
 cVar27 = DAT_03ff5217;
 cStack_117 = (&DAT_03ff51ec)[iVar11];
 cStack_118 = (&DAT_03ff51ec)[iVar20];
 cStack_119 = (&DAT_03ff51ec)[iVar12];
 cStack_11a = (&DAT_03ff51fa)[iVar11];
 cStack_11b = (&DAT_03ff51fa)[iVar20];
 cStack_11c = (&DAT_03ff51fa)[iVar12];
 if (cVar28 == '\b') {
  DAT_03ff5219 = '\b';
 }
 else if (((cStack_117 == '\x02') || (cStack_118 == '\x02')) || (cStack_119 == '\x02')) {
  DAT_03ff5219 = '\x02';
 }
 else if (((cStack_117 == '\b') || (cStack_118 == '\b')) || (cStack_119 == '\b')) {
  if (((cStack_11a == '\x04') || (cStack_11b == '\x04')) || (cStack_11c == '\x04')) {
   DAT_03ff4ea0 = 1;
  }
  DAT_03ff5218 = 1;
  DAT_03ff5219 = '\b';
 }
 else if (((cStack_117 == '\x04') || (cStack_118 == '\x04')) || (cStack_119 == '\x04')) {
  DAT_03ff5219 = '\x04';
 }
 else if (((cStack_117 == '\0') || (cStack_118 == '\0')) || (cStack_119 == '\0')) {
  DAT_03ff5219 = '\0';
 }
 else if (((cStack_117 == '\x11') && (cStack_118 == '\x11')) && (cStack_119 == '\x11')) {
  DAT_03ff5219 = '\x11';
 }
 else {
  DAT_03ff5219 = '\x01';
 }
 iVar11 = FUN_0004c394(5,6);
 cVar28 = (&DAT_03ff51ec)[iVar11];
 if (cVar27 != '\b') {
  if (cVar28 == '\x02') {
   cVar27 = '\x02';
  }
  else if (cVar28 == '\b') {
   if ((&DAT_03ff51fa)[iVar11] == '\x04') {
    DAT_03ff4ea1 = 1;
   }
   DAT_03ff5216 = '\x01';
   cVar27 = '\b';
  }
  else if (cVar28 == '\x04') {
   cVar27 = '\x04';
  }
  else if (cVar28 == '\0') {
   cVar27 = '\0';
  }
  else if (cVar28 == '\x11') {
   cVar27 = '\x11';
  }
  else {
   cVar27 = '\x01';
  }
 }
 if (DAT_03ff479f == '\0') {
  if (DAT_03ff5b54 == 0) {
   DAT_03ff5210 = '\0';
  }
 }
 else {
  DAT_03ff5b54 = cal_1a272;
  DAT_03ff5210 = '\x01';
 }
 if (DAT_03ff49ce == '\0') {
  if (DAT_03ff5b56 == 0) {
   DAT_03ff5211 = '\0';
  }
 }
 else {
  DAT_03ff5b56 = cal_1a272;
  DAT_03ff5211 = '\x01';
 }
 cStack_116 = DAT_03ff5211;
 cStack_115 = DAT_03ff5210;
 DAT_03ff5217 = cVar27;
 FUN_0004f7bc(&DAT_03ff5212,(DAT_03ff5215 == '\x11') * '\x10' + '\x01',
          (int)DAT_03ff5210,0,0x17);
 if ((DAT_03ff5219 == '\x11') && (DAT_03ff5217 == '\x11')) {
  uVar16 = 0x11;
 }
 else {
  uVar16 = 1;
 }
 FUN_0004f7bc(&DAT_03ff5213,uVar16,(int)cStack_116,1,0xff);
 iStack_108 = DAT_03ff5370;
 bVar8 = DAT_03ff535a & 0xf;
 iStack_10c = DAT_03ff5368;
 iVar11 = mul_shift(DAT_03ff5368,cal_19614,0x18);
 cVar27 = '\x01';
 if (bVar8 != 1) {
  cVar27 = '\x02';
 }
 bVar8 = DAT_03ff5297 & 0xf;
 if ((bVar8 == 1) && (DAT_03ff53d9 != '\0')) {
  bVar8 = 2;
 }
 iStack_114 = hv_voltage_inverse;
 iStack_110 = hv_voltage_q8;
 iStack_110 = mul_shift(hv_voltage_q8,0xb504f3,0x18);
 cVar28 = '\x01';
 if (bVar8 != 1) {
  cVar28 = '\x02';
 }
 critical_enter_inf(10);
 DAT_03ff50ac = iStack_110;
 DAT_03ff50a8 = cVar28;
 DAT_03ff50a9 = cVar27;
 DAT_03ff50b0 = iVar11;
 critical_exit_inf();
 critical_enter_inf(10);
 local_fc = DAT_03ff50a9;
 local_104 = DAT_03ff50b0;
 local_fb = DAT_03ff50a8;
 local_100 = DAT_03ff50ac;
 critical_exit_inf();
 bVar8 = DAT_03ff4d6a;
 cVar27 = DAT_03ff4d68;
 if ((local_fb == '\x01') && (local_fc == '\x01')) {
  local_100 = local_100 - local_104;
  DAT_03ff5309 = (local_100 < cal_1a2f0) + '\x01';
 }
 else {
  DAT_03ff5309 = '\x02';
 }
 cStack_e9 = DAT_03ff5384;
 bVar30 = DAT_03ff5384 != DAT_03ff52dd;
 DAT_03ff52dd = DAT_03ff5384;
 if (DAT_03ff52df == '\x01') {
  if (bVar30) {
   DAT_03ff52df = '\0';
  }
 }
 else if (DAT_03ff52df != '\b') {
  if ((DAT_03ff52df == '\x10') || (DAT_03ff52df == ' ')) {
   if (bVar30) {
    DAT_03ff52f0 = DAT_03ff52e2;
    DAT_03ff52f4 = 0;
    DAT_03ff52f8 = 0;
    DAT_03ff52df = '\0';
   }
   else if (DAT_03ff5b64 == 0) {
    DAT_03ff52f0 = DAT_03ff52e2;
    DAT_03ff52f4 = 0;
    DAT_03ff52f8 = 0;
    if (DAT_03ff5384 == '\x01') {
     uVar29 = (uint)DAT_03ff4e00;
     DAT_03ff4d14 = DAT_03ff4d68;
     critical_enter_inf(8);
     DAT_03ff4cf1 = 1;
     (&DAT_03ff4cf9)[uVar29] = 1;
     DAT_03ff4e74 = '\0';
     (&DAT_03ff4e7c)[uVar29] = 0;
     if (DAT_03ff4cdd == '\0') {
      uStack_f8 = DAT_03ff535c;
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
      DAT_03ff4d16 = cVar27;
      DAT_03ff4cdd = '\x01';
     }
     DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
     if (DAT_03ff4d15 == 3) {
      DAT_03ff4d15 = 2;
     }
     critical_exit_inf();
     DAT_03ff52df = '\b';
    }
    else {
     DAT_03ff52df = 'Q';
    }
   }
   else {
    uVar29 = FUN_00051130(1);
    if ((uVar29 & 1) == 1) {
     DAT_03ff52f4 = cal_1a2c0;
     DAT_03ff52f8 = cal_1a2c4;
     DAT_03ff52dc = cal_1a2ad;
     DAT_03ff5b62 = cal_1a2b2;
     DAT_03ff52df = '1';
    }
    else if (DAT_03ff52df == '\x10') {
     DAT_03ff52d0 = cal_1a2af;
     DAT_03ff52d2 = 0x10;
     DAT_03ff52df = ' ';
    }
    else if (DAT_03ff52d3 == '\x01') {
     uStack_f0 = DAT_03ff52d4;
     uStack_f4 = DAT_03ff52d8;
     sVar9 = atan2_angle_inf(DAT_03ff52d8,DAT_03ff52d4);
     bVar8 = DAT_03ff4d6a;
     cVar27 = DAT_03ff4d68;
     uStack_ec = sVar9 - 0x1000;
     iVar11 = (int)(short)uStack_ec;
     if (DAT_03ff52de == '\x10') {
      if (iVar11 < 0) {
       if (iVar11 < (int)(~(int)DAT_03ff52e4 + 1U)) {
        if (iVar11 < (int)(~(int)cal_1a2b6 + 1U)) {
         iVar11 = (int)(short)(~cal_1a2b6 + 1);
        }
        bVar30 = false;
       }
       else {
        bVar30 = true;
       }
      }
      else if (DAT_03ff52e4 < iVar11) {
       if (cal_1a2b6 < iVar11) {
        iVar11 = (int)cal_1a2b6;
       }
       bVar30 = false;
      }
      else {
       bVar30 = true;
      }
      uStack_ec = (ushort)iVar11;
      if (bVar30) {
       DAT_03ff52e0 = 0;
       if (0x2000 < iVar11) {
        iVar11 = (int)(short)(uStack_ec + 0xc000);
       }
       DAT_03ff52e8 = (ushort)iVar11;
       DAT_03ff5b62 = 0;
       DAT_03ff52de = ' ';
       uStack_ec = DAT_03ff52e8;
      }
      else {
       DAT_03ff52f0 = DAT_03ff52f0 + uStack_ec & 0x3fff;
       DAT_03ff5b62 = cal_1a2b0;
      }
      DAT_03ff52df = '1';
     }
     else if (DAT_03ff52de == ' ') {
      if (iVar11 < 0) {
       if (iVar11 < (int)(~(int)DAT_03ff52e4 + 1U)) {
        if (iVar11 < (int)(~(int)cal_1a2b6 + 1U)) {
         iVar11 = (int)(short)(~cal_1a2b6 + 1);
        }
        bVar30 = false;
       }
       else {
        bVar30 = true;
       }
      }
      else if (DAT_03ff52e4 < iVar11) {
       if (cal_1a2b6 < iVar11) {
        iVar11 = (int)cal_1a2b6;
       }
       bVar30 = false;
      }
      else {
       bVar30 = true;
      }
      uStack_ec = (ushort)iVar11;
      if (bVar30) {
       if (0x2000 < iVar11) {
        iVar11 = (int)(short)(uStack_ec + 0xc000);
       }
       DAT_03ff52e0 = DAT_03ff52e0 + 1;
       if (DAT_03ff52e0 < 3) {
        uStack_ec = (ushort)iVar11;
        (&DAT_03ff52e8)[DAT_03ff52e0] = uStack_ec;
        DAT_03ff5b62 = 0;
        DAT_03ff52df = '1';
       }
       else {
        iVar11 = (int)DAT_03ff52ec +
             (int)DAT_03ff52ea + (short)DAT_03ff52e8 + iVar11;
        uVar19 = (int)(short)(iVar11 + ((uint)(iVar11 >> 0x1f) >> 0x1e) >> 2) +
             (int)(short)DAT_03ff52f0 & 0x3fff;
        uVar29 = (int)(short)(iVar11 + ((uint)(iVar11 >> 0x1f) >> 0x1e) >> 2) +
             (int)(short)DAT_03ff52f0 & 0x3fff;
        DAT_03ff52e6 = (undefined2)uVar29;
        uStack_ec = (ushort)uVar19;
        if (((int)uVar29 < 0x4000 - cal_1a2be) && ((int)cal_1a2be < (int)uVar19)) {
         uVar29 = (uint)DAT_03ff4e00;
         DAT_03ff4d14 = DAT_03ff4d68;
         critical_enter_inf(8);
         DAT_03ff4cf1 = 1;
         (&DAT_03ff4cf9)[uVar29] = 1;
         DAT_03ff4e74 = '\0';
         (&DAT_03ff4e7c)[uVar29] = 0;
         if (DAT_03ff4cdd == '\0') {
          uStack_f6 = DAT_03ff535c;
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
          DAT_03ff4d16 = cVar27;
          DAT_03ff4cdd = '\x01';
         }
         DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
         if (DAT_03ff4d15 == 3) {
          DAT_03ff4d15 = 2;
         }
         critical_exit_inf();
         DAT_03ff52df = '\b';
        }
        else {
         DAT_03ff52f0 = uStack_ec;
         if (cStack_e9 == '\x01') {
          DAT_03ff4cb2 = 1;
          DAT_03ff9076 = '\x01';
          DAT_03ff4cc1 = '\x01';
          DAT_03ff4cb0 = 1;
          DAT_03ff4cc6 = uStack_ec;
          DAT_03ff4cc8 = uStack_ec;
          DAT_03ff9000 = DAT_03ff4cb0;
          DAT_03ff9001 = DAT_03ff4cb2;
          DAT_03ff9002 = DAT_03ff4cc1;
          DAT_03ff9004 = uStack_ec;
          DAT_03ff9006 = uStack_ec;
          FUN_00049ef0();
          cVar27 = DAT_03ff4d68;
          bVar8 = (byte)_DAT_03ff4e00;
          if ((DAT_03ff4e74 == '\0' && (&DAT_03ff4e7c)[bVar8] == '\0') &&
            (&DAT_03ff4cf9)[bVar8] == '\0') {
           bVar14 = 1;
           DAT_03ff4e74 = '\x01';
           critical_enter_inf(8);
           iVar11 = 0;
           do {
            if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
             bVar14 = bVar14 & (&DAT_03ff4e61)[iVar11];
            }
            if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
             bVar14 = bVar14 & (&DAT_03ff4e62)[iVar11];
            }
            if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
             bVar14 = bVar14 & (&DAT_03ff4e63)[iVar11];
            }
            iVar11 = iVar11 + 3;
           } while (iVar11 < 0x1b);
           if (bVar14 != 0) {
            (&DAT_03ff4e7c)[bVar8] = bVar14;
           }
           critical_exit_inf();
          }
          DAT_03ff52df = '\x01';
         }
         else {
          uVar29 = (int)(short)DAT_03ff52e2 - uVar19 & 0x3fff;
          if (((int)uVar29 < 0x4000 - cal_1a2bc) && ((int)cal_1a2bc < (int)uVar29)) {
           if (cStack_e9 == '\0') {
            DAT_03ff4cc1 = '\x04';
            DAT_03ff4cb2 = 0;
            uVar19 = 0;
            DAT_03ff4cb0 = 0;
            uVar29 = 0;
           }
           else {
            DAT_03ff4cb2 = 1;
            DAT_03ff9076 = '\x01';
            if (cStack_e9 == '\x01') {
             DAT_03ff4cc1 = '\x01';
             DAT_03ff4cb0 = 1;
             uVar29 = uVar19;
            }
            else {
             DAT_03ff4cc1 = '\x02';
             uVar29 = (uint)(short)DAT_03ff4cc6;
            }
           }
           DAT_03ff4cc8 = (ushort)uVar19;
           DAT_03ff4cc6 = (ushort)uVar29;
           DAT_03ff9000 = DAT_03ff4cb0;
           DAT_03ff9001 = DAT_03ff4cb2;
           DAT_03ff9002 = DAT_03ff4cc1;
           DAT_03ff9004 = DAT_03ff4cc6;
           DAT_03ff9006 = DAT_03ff4cc8;
           FUN_00049ef0();
          }
          else {
           DAT_03ff52f0 = DAT_03ff52e2;
           if (cStack_e9 == '\0') {
            DAT_03ff4cc8 = 0;
            DAT_03ff4cc6 = 0;
            DAT_03ff4cc1 = '\x04';
            DAT_03ff4cb0 = 0;
            DAT_03ff4cb2 = 0;
           }
           else {
            DAT_03ff9076 = '\x01';
            DAT_03ff4cc8 = DAT_03ff52e2;
            DAT_03ff4cb2 = 1;
            if (cStack_e9 == '\x01') {
             DAT_03ff4cc6 = DAT_03ff52e2;
             DAT_03ff4cc1 = '\x01';
             DAT_03ff4cb0 = 1;
            }
            else {
             DAT_03ff4cc1 = '\x02';
            }
           }
          }
          cVar27 = DAT_03ff4d68;
          bVar8 = (byte)_DAT_03ff4e00;
          if ((DAT_03ff4e74 == '\0' && (&DAT_03ff4e7c)[bVar8] == '\0') &&
            (&DAT_03ff4cf9)[bVar8] == '\0') {
           bVar14 = 1;
           DAT_03ff4e74 = '\x01';
           critical_enter_inf(8);
           iVar11 = 0;
           do {
            if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar27) {
             bVar14 = bVar14 & (&DAT_03ff4e61)[iVar11];
            }
            if (cVar27 == (&DAT_03ff4d20)[iVar11 * 4]) {
             bVar14 = bVar14 & (&DAT_03ff4e62)[iVar11];
            }
            if (cVar27 == (&DAT_03ff4d24)[iVar11 * 4]) {
             bVar14 = bVar14 & (&DAT_03ff4e63)[iVar11];
            }
            iVar11 = iVar11 + 3;
           } while (iVar11 < 0x1b);
           if (bVar14 != 0) {
            (&DAT_03ff4e7c)[bVar8] = bVar14;
           }
           critical_exit_inf();
          }
          DAT_03ff52df = '\x01';
         }
        }
       }
      }
      else {
       DAT_03ff52f0 = DAT_03ff52f0 + uStack_ec & 0x3fff;
       DAT_03ff5b62 = cal_1a2b0;
       DAT_03ff52de = '\x10';
       DAT_03ff52df = '1';
      }
     }
     else {
      DAT_03ff52f0 = DAT_03ff52f0 + uStack_ec & 0x3fff;
      DAT_03ff5b62 = cal_1a2b2;
      DAT_03ff52f4 = cal_1a2c0;
      DAT_03ff52f8 = cal_1a2c4;
      DAT_03ff52dc = cal_1a2ad;
      DAT_03ff52de = '\x10';
      DAT_03ff52df = '1';
     }
    }
   }
  }
  else if (DAT_03ff52df == '1') {
   if (bVar30) {
    DAT_03ff52f0 = DAT_03ff52e2;
    DAT_03ff52f4 = 0;
    DAT_03ff52f8 = 0;
    DAT_03ff52df = '\0';
   }
   else if (DAT_03ff5b64 == 0) {
    DAT_03ff52f0 = DAT_03ff52e2;
    DAT_03ff52f4 = 0;
    DAT_03ff52f8 = 0;
    if (DAT_03ff5384 == '\x01') {
     uVar29 = (uint)DAT_03ff4e00;
     DAT_03ff4d14 = DAT_03ff4d68;
     critical_enter_inf(8);
     DAT_03ff4cf1 = 1;
     (&DAT_03ff4cf9)[uVar29] = 1;
     DAT_03ff4e74 = '\0';
     (&DAT_03ff4e7c)[uVar29] = 0;
     if (DAT_03ff4cdd == '\0') {
      uStack_fa = DAT_03ff535c;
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
      DAT_03ff4d16 = cVar27;
      DAT_03ff4cdd = '\x01';
     }
     DAT_03ff4d15 = DAT_03ff4d15 | bVar8;
     if (DAT_03ff4d15 == 3) {
      DAT_03ff4d15 = 2;
     }
     critical_exit_inf();
     DAT_03ff52df = '\b';
    }
    else {
     DAT_03ff52df = 'Q';
    }
   }
   else {
    uVar29 = FUN_00051130(1);
    if ((uVar29 & 1) == 1) {
     DAT_03ff52f4 = cal_1a2c0;
     DAT_03ff52f8 = cal_1a2c4;
     DAT_03ff52dc = cal_1a2ad;
     DAT_03ff5b62 = cal_1a2b2;
    }
    else if (DAT_03ff52dc == 0) {
     DAT_03ff52f4 = 0;
     DAT_03ff52f8 = 0;
     if (DAT_03ff5b62 == 0) {
      DAT_03ff52df = '\x10';
     }
    }
    else {
     DAT_03ff52dc = DAT_03ff52dc + -1;
     if (cal_1a2ae != 0) {
      DAT_03ff52f4 = ~DAT_03ff52f4 + 1;
      DAT_03ff52f8 = ~DAT_03ff52f8 + 1;
     }
    }
   }
  }
  else if (DAT_03ff52df == 'Q') {
   DAT_03ff52df = '\0';
  }
  else if (DAT_03ff5384 == '\0') {
   DAT_03ff52f4 = 0;
   DAT_03ff52f8 = 0;
  }
  else {
   DAT_03ff52e2 = DAT_03ff52f0;
   DAT_03ff52f0 = 0;
   DAT_03ff52f4 = cal_1a2c0;
   DAT_03ff52f8 = cal_1a2c4;
   DAT_03ff52dc = cal_1a2ad;
   DAT_03ff5b62 = cal_1a2b2;
   FUN_00051130(0);
   DAT_03ff5b64 = cal_1a2b4;
   DAT_03ff52de = '\0';
   if (cStack_e9 == '\x01') {
    DAT_03ff52e4 = cal_1a2ba;
    DAT_03ff4cc8 = 0;
    DAT_03ff4cc6 = 0;
    DAT_03ff4cc1 = '\x04';
    DAT_03ff4cb0 = 0;
    DAT_03ff4cb2 = 0;
    DAT_03ff9006 = 0;
    DAT_03ff9004 = 0;
    DAT_03ff9002 = '\x04';
    DAT_03ff9000 = 0;
    DAT_03ff9001 = 0;
    FUN_00049ef0();
   }
   else {
    DAT_03ff52e4 = cal_1a2b8;
   }
   DAT_03ff52df = '1';
  }
 }
 if ((DAT_03ff9076 == '\0') || (DAT_03ff4cc1 == '\x04')) {
  if (DAT_03ff5309 == '\x01') {
   DAT_03ff4cb1 = '\x01';
   DAT_03ff4cc0 = 2;
  }
  else {
   DAT_03ff4cc0 = 2;
   DAT_03ff4cb1 = '\0';
  }
 }
 else {
  DAT_03ff4cc0 = 1;
  DAT_03ff4cb1 = '\0';
 }
 if (DAT_03ff52df == '\x01') {
  cVar27 = '\x01';
 }
 else if (DAT_03ff52df == '\b') {
  cVar27 = '\0';
 }
 else if (((DAT_03ff52df == '\x10') || (DAT_03ff52df == ' ')) || (DAT_03ff52df == '1'))
 {
  cVar27 = '\x02';
 }
 else if (DAT_03ff52df == 'Q') {
  cVar27 = '\x03';
 }
 else {
  cVar27 = (DAT_03ff52dd == '\0') * '\x02' + '\x02';
 }
 if (cVar27 == '\x02') {
  DAT_03ff4cc0 = DAT_03ff4cc0 | 0x14;
 }
 if (cVar27 == '\0') {
  DAT_03ff4cc0 = DAT_03ff4cc0 | 8;
 }
 iStack_e8 = 0;
 iStack_e4 = 0;
 bStack_2e = DAT_03ff4cc0;
 cStack_2d = DAT_03ff4cb1;
 critical_enter_inf(9);
 uVar4 = DAT_03ff515c;
 uVar3 = DAT_03ff5158;
 uVar2 = DAT_03ff514c;
 uVar13 = DAT_03ff5148;
 uVar1 = DAT_03ff5124;
 uVar16 = DAT_03ff5120;
 critical_exit_inf();
 if (cal_19618 == 1) {
  iStack_e4 = DAT_03ff5364;
 }
 else if (cal_19618 == 2) {
  iStack_e4 = DAT_03ff5360;
 }
 else if (cal_19618 == 3) {
  iStack_e4 = DAT_03ff5368;
 }
 else {
  iStack_e4 = DAT_03ff536c;
 }
 if (DAT_03ff5370 < 0x10000000) {
  iStack_e8 = DAT_03ff5370;
  if (DAT_03ff5370 < -0xfffffff) {
   iStack_e8 = -0xfffffff;
  }
 }
 else {
  iStack_e8 = 0xfffffff;
 }
 iVar11 = iStack_e8 * 6;
 iVar20 = mul_shift(uVar3,uVar13,8);
 iVar12 = mul_shift(uVar4,uVar2,8);
 DAT_03ff4ff0 = iVar20 + iVar12;
 uVar13 = mul_shift(DAT_03ff4ff0,iVar11,0x18);
 DAT_03ff5000 = lowpass_step(uVar13,&DAT_03ff500c,cal_1961c);
 iVar20 = mul_shift(uVar3,uVar16,8);
 iVar12 = mul_shift(uVar4,uVar1,8);
 DAT_03ff4fec = iVar20 + iVar12;
 uVar16 = mul_shift(DAT_03ff4fec,iVar11,0x18);
 DAT_03ff4ff4 = lowpass_step(uVar16,&DAT_03ff5004,cal_1961c);
 DAT_03ff4ffc = DAT_03ff5000 - DAT_03ff4ff4;
 if ((int)DAT_03ff4ffc < 0) {
  DAT_03ff4ff8 = ~DAT_03ff4ffc + 1;
 }
 else {
  DAT_03ff4ff8 = DAT_03ff4ffc;
 }
 local_c1 = 0;
 local_c2 = 0;
 local_cf = 0;
 local_d0 = 0;
 local_d1 = 0;
 bStack_d2 = 0;
 cStack_ce = 0;
 cStack_d3 = '\0';
 if (torque_actual_copy_q8 < 0) {
  if (torque_actual_copy_q8 < -0x7fffffff) {
   uVar29 = 0x80000000;
  }
  else {
   uVar29 = ~torque_actual_copy_q8 + 1;
  }
 }
 else {
  uVar29 = torque_actual_copy_q8;
 }
 uStack_dc = torque_actual_copy_q8;
 bVar8 = DAT_03ff535a & 0xf;
 if (cal_18d35 == 1) {
  iStack_d8 = DAT_03ff52c4;
 }
 else if (cal_18d35 == 2) {
  iStack_d8 = DAT_03ff52c0;
 }
 else if (cal_18d35 == 3) {
  iStack_d8 = DAT_03ff52c8;
 }
 else {
  iStack_d8 = motor_speed_signed_q8_inf;
 }
 puStack_e0 = &local_d1;
 critical_enter_inf(5);
 local_cf = DAT_03ff4c66;
 local_d0 = DAT_03ff4c67;
 *puStack_e0 = DAT_03ff4c68;
 cVar27 = DAT_03ff4c64;
 critical_exit_inf();
 bVar14 = DAT_03ff4d6e;
 cVar28 = DAT_03ff4d6c;
 cStack_ce = DAT_03ff4cb1;
 bStack_d2 = DAT_03ff4cc0;
 if ((bVar8 == 1) && (cVar27 == '\x01')) {
  if (((((int)(uStack_dc ^ DAT_03ff49d0) < 0) ||
     ((cStack_d3 != '\0' || (iStack_d8 < cal_18d44)))) || (cal_18d3c < iStack_d8)) ||
    (uVar29 < (uint)cal_18d4c)) {
   local_c1 = 'Q';
  }
  else if (cal_18d37 == 1) {
   if ((DAT_03ff4cc0 & 1) == 0) {
    local_c1 = 'Q';
   }
   else {
    local_c1 = 'A';
   }
  }
  else {
   local_c1 = 'A';
  }
  DAT_03ff49d0 = uStack_dc;
  if ((((cStack_d3 == '\0') && (cal_18d40 <= iStack_d8)) && (iStack_d8 <= cal_18d38)) &&
    ((uint)cal_18d48 <= uVar29)) {
   if (cal_18d36 == 1) {
    if ((DAT_03ff4cc0 & 1) == 0) {
     local_c2 = 'Q';
    }
    else {
     local_c2 = 'A';
    }
   }
   else {
    local_c2 = 'A';
   }
  }
  else {
   local_c2 = 'Q';
  }
 }
 else {
  local_c1 = '\x02';
  local_c2 = '\x02';
 }
 cStack_cd = DAT_03ff4b5c;
 if (DAT_03ff4b5c == '1') {
  if (local_c1 == 'A') {
   if (DAT_03ff5b3e == 0) {
    cStack_cd = 'A';
   }
  }
  else {
   cStack_cd = 'Q';
  }
 }
 else if (DAT_03ff4b5c == 'Q') {
  if (local_c1 == 'A') {
   DAT_03ff5b3e = cal_18d58;
   cStack_cd = '1';
  }
 }
 else if (local_c1 != 'A') {
  cStack_cd = 'Q';
 }
 DAT_03ff4b5c = cStack_cd;
 iVar6 = 1;
 iVar11 = DAT_03ff4a1c;
 iVar20 = DAT_03ff4a9c;
 iVar12 = DAT_03ff4b1c;
 iVar18 = DAT_03ff4adc;
 iVar21 = DAT_03ff49dc;
 iVar22 = DAT_03ff4a5c;
 if (1 < cal_18d52) {
  do {
   iVar21 = iVar21 + (&DAT_03ff49dc)[iVar6];
   iVar11 = iVar11 + (&DAT_03ff4a1c)[iVar6];
   iVar22 = iVar22 + (&DAT_03ff4a5c)[iVar6];
   iVar20 = iVar20 + (&DAT_03ff4a9c)[iVar6];
   iVar18 = iVar18 + (&DAT_03ff4adc)[iVar6];
   iVar12 = iVar12 + (&DAT_03ff4b1c)[iVar6];
   iVar6 = iVar6 + 1;
  } while (iVar6 < cal_18d52);
 }
 uVar29 = iVar21 - iVar11;
 uVar23 = iVar22 - iVar20;
 uVar19 = iVar18 - iVar12;
 if ((int)uVar29 < 0) {
  uVar29 = ~uVar29 + 1;
 }
 if ((int)uVar23 < 0) {
  uVar23 = ~uVar23 + 1;
 }
 if ((int)uVar19 < 0) {
  uVar19 = ~uVar19 + 1;
 }
 uVar7 = uVar19;
 if ((int)uVar23 < (int)uVar29) {
  if ((int)uVar29 < (int)uVar19) {
   uVar29 = uVar23;
  }
  else {
   uVar7 = uVar29;
   if ((int)uVar23 < (int)uVar19) {
    uVar29 = uVar23;
   }
   else {
    uVar29 = uVar19;
   }
  }
 }
 else if ((int)uVar23 < (int)uVar19) {
 }
 else {
  uVar7 = uVar23;
  if ((int)uVar19 < (int)uVar29) {
   uVar29 = uVar19;
  }
 }
 iVar11 = (int)(uVar7 + ((uint)((int)uVar7 >> 0x1f) >> 0x18)) >> 8;
 if (iVar11 == 0) {
  iVar11 = 1;
 }
 DAT_03ff4b64 = (int)((uVar29 & 0xffffff00) << 8) / iVar11;
 cStack_c6 = DAT_03ff4b5d;
 switch(DAT_03ff4b5d) {
 case '\0':
  DAT_03ff4b5e = 'Q';
  cStack_c6 = '\x01';
  break;
 case '\x01':
 case '\x11':
  if (local_c1 == '\x02') {
   cStack_c6 = '\x02';
  }
  else if (DAT_03ff4b68 <= (int)uVar7 && cStack_cd == 'A') {
   if (cal_18d60 < DAT_03ff4b64) {
    if (DAT_03ff4b5e == 'A') {
     if (DAT_03ff4b5d == '\x01') {
      if (DAT_03ff4b60 == 0) {
       DAT_03ff4b75 = DAT_03ff4b75 | 1;
       cStack_c6 = '\x11';
      }
      else {
       DAT_03ff4b60 = DAT_03ff4b60 + -1;
      }
     }
    }
    else {
     DAT_03ff4b60 = cal_18d56;
     DAT_03ff4b5e = 'A';
    }
   }
   else {
    DAT_03ff4b60 = cal_18d54;
    cStack_c6 = '\x04';
   }
  }
  else {
   DAT_03ff4b5e = 'Q';
   cStack_c6 = '\x01';
  }
  break;
 case '\x02':
  if (local_c1 != '\x02') {
   cStack_c6 = '\0';
  }
  break;
 default:
  cStack_c6 = '\0';
  break;
 case '\x04':
  if (local_c1 == '\x02') {
   cStack_c6 = '\x02';
  }
  else if (DAT_03ff4b68 <= (int)uVar7 && cStack_cd == 'A') {
   if (cal_18d60 < DAT_03ff4b64) {
    DAT_03ff4b60 = cal_18d56;
    DAT_03ff4b5e = 'A';
    cStack_c6 = '\x01';
   }
   else if (DAT_03ff4b60 == 0) {
    cStack_c6 = '\b';
   }
   else {
    DAT_03ff4b60 = DAT_03ff4b60 + -1;
   }
  }
  else {
   DAT_03ff4b5e = 'Q';
   cStack_c6 = '\x01';
  }
  break;
 case '\b':
  break;
 }
 DAT_03ff4b5d = cStack_c6;
 DAT_03ff4b70 = DAT_03ff4ff8;
 cStack_c5 = DAT_03ff4b6c;
 switch(DAT_03ff4b6c) {
 case '\0':
  DAT_03ff4b6d = 'Q';
  cStack_c5 = '\x01';
  break;
 case '\x01':
 case '\x11':
  if (local_c2 == '\x02') {
   cStack_c5 = '\x02';
  }
  else if (local_c2 == 'A') {
   if ((int)DAT_03ff4ff8 < cal_18d68) {
    if (DAT_03ff4b6d == 'A') {
     if ((DAT_03ff4b6c == '\x01') && (DAT_03ff5b40 == 0)) {
      DAT_03ff4b75 = DAT_03ff4b75 | 2;
      cStack_c5 = '\x11';
     }
    }
    else {
     DAT_03ff5b40 = cal_18d66;
     DAT_03ff4b6d = 'A';
    }
   }
   else {
    DAT_03ff5b40 = cal_18d64;
    cStack_c5 = '\x04';
   }
  }
  else {
   DAT_03ff4b6d = 'Q';
   cStack_c5 = '\x01';
  }
  break;
 case '\x02':
  if (local_c2 != '\x02') {
   cStack_c5 = '\0';
  }
  break;
 default:
  cStack_c5 = '\0';
  break;
 case '\x04':
  if (local_c2 == '\x02') {
   cStack_c5 = '\x02';
  }
  else if (local_c2 == 'A') {
   if ((int)DAT_03ff4ff8 < cal_18d68) {
    DAT_03ff5b40 = cal_18d66;
    DAT_03ff4b6d = 'A';
    cStack_c5 = '\x01';
   }
   else if (DAT_03ff5b40 == 0) {
    cStack_c5 = '\b';
   }
  }
  else {
   DAT_03ff4b6d = 'Q';
   cStack_c5 = '\x01';
  }
  break;
 case '\b':
  break;
 }
 DAT_03ff4b6c = cStack_c5;
 iStack_cc = DAT_03ff4b64;
 if ((cStack_c6 == '\b') || (cStack_c5 == '\b')) {
  if (DAT_03ff4b74 != '\b') {
   uVar29 = (uint)(byte)DAT_03ff4e02;
   DAT_03ff4d14 = DAT_03ff4d6c;
   critical_enter_inf(8);
   DAT_03ff4cf2 = 1;
   (&DAT_03ff4cf9)[uVar29] = 1;
   DAT_03ff4e75 = '\0';
   (&DAT_03ff4e7c)[uVar29] = 0;
   if (DAT_03ff4cdd == '\0') {
    uStack_c4 = DAT_03ff535c;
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
    DAT_03ff4d16 = cVar28;
    DAT_03ff4cdd = '\x01';
   }
   DAT_03ff4d15 = DAT_03ff4d15 | bVar14;
   if (DAT_03ff4d15 == 3) {
    DAT_03ff4d15 = 2;
   }
   critical_exit_inf();
   DAT_03ff4b74 = '\b';
  }
 }
 else if ((cStack_c6 == '\x04') || (cStack_c5 == '\x04')) {
  DAT_03ff4b74 = '\x04';
 }
 else if ((cStack_c6 == '\x02') || (cStack_c5 == '\x02')) {
  DAT_03ff4b74 = '\x02';
 }
 else if (DAT_03ff4b75 == 3) {
  if (DAT_03ff4b74 != '\x11') {
   uVar29 = (uint)(byte)DAT_03ff4e02;
   if ((DAT_03ff4e75 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4e02] == '\0') &&
     (&DAT_03ff4cf9)[(byte)DAT_03ff4e02] == '\0') {
    bVar8 = 1;
    DAT_03ff4e75 = '\x01';
    critical_enter_inf(8);
    iVar11 = 0;
    do {
     if ((&DAT_03ff4d1c)[iVar11 * 4] == cVar28) {
      bVar8 = bVar8 & (&DAT_03ff4e61)[iVar11];
     }
     if (cVar28 == (&DAT_03ff4d20)[iVar11 * 4]) {
      bVar8 = bVar8 & (&DAT_03ff4e62)[iVar11];
     }
     if (cVar28 == (&DAT_03ff4d24)[iVar11 * 4]) {
      bVar8 = bVar8 & (&DAT_03ff4e63)[iVar11];
     }
     iVar11 = iVar11 + 3;
    } while (iVar11 < 0x1b);
    if (bVar8 != 0) {
     (&DAT_03ff4e7c)[uVar29] = bVar8;
    }
    critical_exit_inf();
   }
   DAT_03ff4b74 = '\x11';
  }
 }
 else if ((cStack_c6 == '\x01') && (cStack_c5 == '\x01')) {
  DAT_03ff4b74 = '\x01';
 }
 else {
  DAT_03ff4b74 = '\0';
 }
 bVar8 = DAT_03ff535a & 0xf;
 uStack_b4 = DAT_03ff535c;
 if (cal_18d73 == 1) {
  iStack_ac = DAT_03ff5364;
 }
 else if (cal_18d73 == 2) {
  iStack_ac = DAT_03ff5360;
 }
 else if (cal_18d73 == 3) {
  iStack_ac = DAT_03ff5368;
 }
 else {
  iStack_ac = DAT_03ff536c;
 }
 if ((bVar8 == 1) && (iStack_ac <= cal_18d78)) {
  uStack_a5 = 0;
  iStack_b0 = torque_actual_copy_q8;
  if (torque_actual_copy_q8 < cal_18d7c) {
   bVar30 = false;
  }
  else if (DAT_03ff4cbd == '\x01') {
   bStack_b9 = rx_115_mode_used;
   local_c0 = mul_shift((int)rx_115_torque_request,cal_cNm_to_q8_a,0x18);
   local_bb = DAT_03ff5225;
   local_b8 = DAT_03ff521f;
   local_b6 = DAT_03ff521e;
   if ((rx_115_status != 1) || (bVar30 = true, bStack_b9 != 0x21)) {
    bVar30 = false;
   }
   bVar8 = DAT_03ff535a & 0xf;
  }
  else {
   bVar30 = false;
  }
 }
 else {
  bVar30 = false;
 }
 if (DAT_03ff4baa == '\x01') {
  if (bVar30) {
   sStack_a8 = DAT_03ff52fc;
   uVar15 = DAT_03ff52fc - DAT_03ff4bac;
   if ((short)uVar15 < 0) {
    if ((short)uVar15 < -0x1fff) {
     uVar15 = uVar15 + 0x4000;
    }
    else {
     uVar15 = ~uVar15 + 1;
    }
   }
   else if (0x2000 < (short)uVar15) {
    uVar15 = 0x4000 - uVar15;
   }
   if (cal_18d76 < (short)uVar15) {
    DAT_03ff5b8c = 0;
    DAT_03ff4bac = DAT_03ff52fc;
   }
   else if (cal_18d74 <= DAT_03ff5b8c) {
    DAT_03ff4ba9 = '\x01';
    DAT_03ff4e9e = 1;
    DAT_03ff4baa = '\x04';
   }
  }
  else {
   DAT_03ff4baa = '\x02';
  }
 }
 else if (DAT_03ff4baa == '\x04') {
  if (!bVar30) {
   DAT_03ff4ba9 = '\0';
   DAT_03ff4e9e = 0;
   DAT_03ff4baa = '\x02';
  }
 }
 else if (bVar30) {
  DAT_03ff4bac = DAT_03ff52fc;
  DAT_03ff5b8c = 0;
  DAT_03ff4baa = '\x01';
 }
 local_99[0] = (undefined1)DAT_03ff53ec;
 local_99[1] = (undefined1)(DAT_03ff53ec >> 8);
 local_99[2] = DAT_03ff53dd != '\0';
 local_99[3] = DAT_03ff53de != '\0';
 local_99[4] = DAT_03ff53d9 != '\0';
 local_99[5] = hv_sense_status_bit0 != 0;
 local_99[6] = hv_sense_status_bit1 != 0;
 local_99[7] = DAT_03ff53db != '\0';
 local_99[8] = DAT_03ff4ba9 != '\0';
 bVar14 = DAT_03ff5297 & 0xf;
 if (cal_18d70 == 1) {
  iVar11 = DAT_03ff52c4;
 }
 else if (cal_18d70 == 2) {
  iVar11 = DAT_03ff52c0;
 }
 else if (cal_18d70 == 3) {
  iVar11 = DAT_03ff52c8;
 }
 else {
  iVar11 = motor_speed_signed_q8_inf;
 }
 bVar17 = bVar14;
 if ((bVar14 == 1) && (DAT_03ff53d9 != '\0')) {
  bVar17 = 2;
 }
 iStack_a4 = hv_voltage_q8;
 iStack_a0 = hv_voltage_inverse;
 iVar20 = (uint)cal_18d72 * hv_voltage_q8;
 critical_enter_inf(4);
 iVar12 = 0;
 DAT_03ff4b85 = bVar14;
 do {
  puVar25 = &DAT_03ff4b8d + iVar12;
  puVar26 = local_99 + iVar12;
  iVar12 = iVar12 + 1;
  *puVar25 = *puVar26;
 } while (iVar12 < 9);
 DAT_03ff4b87 = bVar8;
 DAT_03ff4b88 = bVar17;
 motor_rpm = (short)(iVar11 + ((uint)(iVar11 >> 0x1f) >> 0x18) >> 8);
 hv_voltage_005v = (short)(iVar20 + ((uint)(iVar20 >> 0x1f) >> 0x18) >> 8);
 critical_exit_inf();
 FUN_0004db9c();
 motor_torque_limits_from_maps(&local_8e,&sStack_90,&uStack_8a,&uStack_8c);
 iVar11 = mul_shift((int)local_8e,cal_cNm_to_q8_b,0x18);
 if (iVar11 < 0) {
  iVar11 = 0;
 }
 iVar20 = mul_shift((int)sStack_90,cal_cNm_to_q8_b,0x18);
 if (0 < iVar20) {
  iVar20 = 0;
 }
 critical_enter_inf(8);
 DAT_03ff4b78 = uStack_8a;
 DAT_03ff4b7a = uStack_8c;
 torque_limit_max_q8 = iVar11;
 torque_limit_min_q8 = iVar20;
 critical_exit_inf();
 FUN_00066214();
 DAT_03ff4b76 = DAT_03ff47e0;
 bVar8 = DAT_03ff5297 & 0xf;
 if ((bVar8 == 1) && (DAT_03ff53d9 != '\0')) {
  bVar8 = 2;
 }
 iStack_84 = hv_voltage_inverse;
 if (DAT_03ff4cbe == '\0') {
  bVar14 = 0;
 }
 else if (DAT_03ff4cbe == '\b') {
  bVar14 = 0x20;
 }
 else if (DAT_03ff4cbe == '\x18') {
  bVar14 = 0x21;
 }
 else if (DAT_03ff4cbd == '\x14') {
  bVar14 = 0x10;
 }
 else if (DAT_03ff4cbd == '\x10') {
  bVar14 = 0x48;
 }
 else {
  bVar14 = (DAT_03ff4cb4 == '\x01') * '\x04' + 4;
  if ((DAT_03ff4cc0 & 1) != 0) {
   bVar14 = bVar14 | 0x80;
  }
 }
 tx_111_motor_rpm = (ushort)(DAT_03ff52c8 + ((uint)(DAT_03ff52c8 >> 0x1f) >> 0x18) >> 8);
 DAT_03ff524a = (DAT_03ff535a & 0xf) != 1;
 iStack_88 = DAT_03ff52c8;
 tx_111_hv_voltage =
    (short)(hv_voltage_q8 * 0x14 + ((uint)(hv_voltage_q8 * 0x14 >> 0x1f) >> 0x18) >> 8);
 iStack_80 = hv_voltage_q8;
 DAT_03ff4cbf = bVar14;
 DAT_03ff524b = FUN_0004f72c(bVar8,DAT_03ff524b);
 cStack_69 = DAT_03ff4cb1;
 bStack_6a = DAT_03ff4cc0;
 iStack_70 = torque_actual_q8;
 uStack_74 = DAT_03ff5094;
 iStack_78 = torque_max_final_q8;
 iStack_7c = torque_min_final_q8;
 DAT_03ff5253 = DAT_03ff4cc0;
 DAT_03ff5252 = DAT_03ff4cb1;
 tx_141_torque_actual =
    (short)(torque_actual_q8 * 100 + ((uint)(torque_actual_q8 * 100 >> 0x1f) >> 0x18) >> 8);
 tx_141_torque_max =
    (short)(torque_max_final_q8 * 100 + ((uint)(torque_max_final_q8 * 100 >> 0x1f) >> 0x18) >> 8)
 ;
 tx_141_torque_min =
    (short)(torque_min_final_q8 * 100 + ((uint)(torque_min_final_q8 * 100 >> 0x1f) >> 0x18) >> 8)
 ;
 iStack_60 = DAT_03ff5040;
 uStack_64 = DAT_03ff5048;
 pbStack_68 = &bStack_5a;
 bStack_5a = (byte)DAT_03ff53ec;
 uStack_59 = (undefined1)(((int)(short)DAT_03ff53ec & 0xff00U) >> 8);
 DAT_03ff525b = DAT_03ff53dd != '\0';
 uStack_57 = DAT_03ff53de != '\0';
 uStack_56 = DAT_03ff53d9 != '\0';
 uStack_55 = hv_sense_status_bit0 != 0;
 uStack_54 = hv_sense_status_bit1 != 0;
 uStack_53 = DAT_03ff53db != '\0';
 DAT_03ff525c = DAT_03ff4ba9 != '\0';
 DAT_03ff525e =
    (short)(DAT_03ff5040 * 0x14 + ((uint)(DAT_03ff5040 * 0x14 >> 0x1f) >> 0x18) >> 8);
 DAT_03ff5260 =
    ((short)((int)(short)DAT_03ff53ec & 0xff00U) + (DAT_03ff53ec & 0xff)) * 10;
 if ((((bool)uStack_55) || ((bool)uStack_54)) || ((bool)uStack_53)) {
  DAT_03ff525a = '\x01';
 }
 else {
  DAT_03ff525a = '\0';
 }
 iVar11 = 0;
 do {
  local_50[iVar11] = 0;
  local_50[iVar11 + 1] = 0;
  iVar11 = iVar11 + 2;
 } while (iVar11 < 8);
 DAT_03ff4baf = DAT_03ff4baf + 1 & 3;
 DAT_03ff524c = bVar14;
 uStack_58 = DAT_03ff525b;
 uStack_52 = DAT_03ff525c;
 local_50[0] = split_u16(tx_111_motor_rpm & 0x7fff,local_50 + 1);
 if (DAT_03ff524a != '\0') {
  local_50[0] = local_50[0] | 0x80;
 }
 local_50[2] = split_u16(tx_111_hv_voltage * 5,local_50 + 3);
 local_50[4] = DAT_03ff524b;
 local_50[5] = DAT_03ff524c;
 if (DAT_03ff54bc != '\0') {
  local_50[6] = local_50[6] | 0x80;
 }
 if (DAT_03ff5ade != '\0') {
  local_50[6] = local_50[6] | 0x40;
 }
 iVar11 = 0;
 iVar20 = 0;
 local_50[6] = local_50[6] | (DAT_03ff4baf & 3) << 4;
 do {
  bVar8 = local_50[iVar20];
  iVar11 = iVar11 + (uint)(bVar8 >> 4) + (bVar8 & 0xf);
  iVar20 = iVar20 + 1;
 } while (iVar20 < 7);
 local_50[6] = local_50[6] | 0x10U - (char)((iVar11 + 0xb) % 0x10) & 0xf;
 can_tx_tunnel(0x111,7,local_50);
 pbVar24 = local_50 + 8;
 iVar11 = 0;
 do {
  pbVar24[iVar11] = 0;
  local_50[iVar11 + 9] = 0;
  iVar11 = iVar11 + 2;
 } while (iVar11 < 8);
 DAT_03ff4bb0 = DAT_03ff4bb0 + 1 & 3;
 uVar29 = (int)tx_141_torque_max - ((int)tx_141_torque_max >> 0x1f);
 local_50[8] = (char)(uVar29 >> 9);
 local_50[9] = (char)(uVar29 >> 1);
 uVar29 = (uint)((int)tx_141_torque_min - ((int)tx_141_torque_min >> 0x1f)) >> 1;
 local_50[10] = (char)(uVar29 >> 8);
 local_50[0xb] = (char)uVar29;
 uVar29 = (int)tx_141_torque_actual - ((int)tx_141_torque_actual >> 0x1f);
 local_50[0xc] = (char)(uVar29 >> 9);
 local_50[0xd] = (char)(uVar29 >> 1);
 if (DAT_03ff5252 != '\0') {
  local_50[0xe] = local_50[0xe] | 0x20;
 }
 iVar11 = 0;
 local_50[0xe] = local_50[0xe] | DAT_03ff5253 & 0x1f;
 iVar20 = 0;
 local_50[0xf] = local_50[0xf] | DAT_03ff4bb0 << 4;
 do {
  iVar11 = iVar11 + (uint)(pbVar24[iVar20] >> 4) + (pbVar24[iVar20] & 0xf);
  iVar20 = iVar20 + 1;
 } while (iVar20 < 8);
 local_50[0xf] = local_50[0xf] | 0x10U - (char)((iVar11 + 0xe) % 0x10) & 0xf;
 can_tx_tunnel(0x141,8,pbVar24);
 pbVar24 = local_50 + 0x10;
 iVar11 = 0;
 do {
  pbVar24[iVar11] = 0;
  local_50[iVar11 + 0x11] = 0;
  iVar11 = iVar11 + 2;
 } while (iVar11 < 8);
 DAT_03ff4bb1 = DAT_03ff4bb1 + 1 & 3;
 local_50[0x10] = split_u16(DAT_03ff5260,local_50 + 0x11);
 uVar10 = sat_s16(DAT_03ff525e * 5);
 local_50[0x12] = split_u16(uVar10,local_50 + 0x13);
 local_50[0x14] =
    split_u16((uint)((int)tx_141_torque_actual - ((int)tx_141_torque_actual >> 0x1f)) >> 1 &
         0xffff,local_50 + 0x15);
 local_50[0x16] =
    FUN_00067e08((int)DAT_03ff525b,(int)DAT_03ff525a,(int)DAT_03ff525c,0,0,0,0,0)
 ;
 iVar11 = 0;
 iVar20 = 0;
 local_50[0x17] = local_50[0x17] | (DAT_03ff4bb1 & 3) << 4;
 do {
  iVar11 = iVar11 + (uint)(pbVar24[iVar20] >> 4) + (pbVar24[iVar20] & 0xf);
  iVar20 = iVar20 + 1;
 } while (iVar20 < 8);
 local_50[0x17] = local_50[0x17] | 0x10U - (char)((iVar11 + 0x1e) % 0x10) & 0xf;
 can_tx_tunnel(0x19c,8,pbVar24);
 DAT_03ff528a =
    FUN_00067e08(0,0,0,0,0,(int)DAT_03ff49cd,(int)DAT_03ff49cc,(int)DAT_03ff4bb2)
 ;
 DAT_03ff528b = 0;
 iVar11 = 0x2a;
 do {
  becm_tunnel_tx_payload[iVar11] = 0;
  iVar20 = iVar11 + 2;
  bVar30 = iVar11 == 0x2d;
  becm_tunnel_tx_payload[iVar11 + 1] = 0;
  iVar11 = iVar20;
 } while (iVar20 < 0x2f || bVar30);
 FUN_0004ad94(becm_tunnel_tx_payload);
 iVar11 = 0;
 do {
  (local_50 + 0x18)[iVar11] = 0;
  local_50[iVar11 + 0x19] = 0;
  iVar11 = iVar11 + 2;
 } while (iVar11 < 8);
 DAT_03ff4bae = DAT_03ff4bae + 1 & 3;
 local_50[0x18] = DAT_03ff4d1a;
 local_50[0x19] = DAT_03ff4d17;
 local_50[0x1a] = DAT_03ff5411;
 if (DAT_03ff4c87 != '\0') {
  local_50[0x1b] = local_50[0x1b] | 0x80;
 }
 if (DAT_03ff48e8 != '\0') {
  local_50[0x1b] = local_50[0x1b] | 0x40;
 }
 local_50[0x1b] = local_50[0x1b] | DAT_03ff4bae << 4;
 local_50[0x1b] =
    local_50[0x1b] |
    0x10U - (char)(((DAT_03ff4d1a & 0xf) + (uint)(DAT_03ff4d1a >> 4) +
            (uint)(DAT_03ff4d17 >> 4) + (DAT_03ff4d17 & 0xf) +
            (uint)(DAT_03ff5411 >> 4) + (DAT_03ff5411 & 0xf) +
            (uint)(local_50[0x1b] >> 4) + (local_50[0x1b] & 0xf) + 0x10) % 0x10) & 0xf;
 can_tx_tunnel(0x143,4,local_50 + 0x18);
 FUN_0004c9a0();
 DAT_03ff5402 = DAT_03ff5402 + 1;
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
const int8_t cal_18700 = 0; /* 0x18700 */
const int32_t cal_cNm_to_q8_a = 42949673; /* 0x18d30 [verified] 2^32/100: (x * this) >> 24 turns 0.01 Nm into Nm * 256 */
const uint8_t cal_18d35 = 3; /* 0x18d35 */
const int8_t cal_18d36 = 0; /* 0x18d36 */
const int8_t cal_18d37 = 0; /* 0x18d37 */
const int32_t cal_18d38 = 384000; /* 0x18d38 */
const int32_t cal_18d3c = 384000; /* 0x18d3c */
const int32_t cal_18d40 = 128000; /* 0x18d40 */
const int32_t cal_18d44 = 128000; /* 0x18d44 */
const int32_t cal_18d48 = 2560; /* 0x18d48 */
const int32_t cal_18d4c = 2560; /* 0x18d4c */
const int8_t cal_18d52 = 12; /* 0x18d52 */
const int16_t cal_18d54 = 50; /* 0x18d54 */
const int16_t cal_18d56 = 50; /* 0x18d56 */
const int16_t cal_18d58 = 24; /* 0x18d58 */
const int32_t cal_18d60 = 45875; /* 0x18d60 */
const int16_t cal_18d64 = 50; /* 0x18d64 */
const int16_t cal_18d66 = 50; /* 0x18d66 */
const int32_t cal_18d68 = 10240; /* 0x18d68 */
const int32_t cal_cNm_to_q8_b = 42949673; /* 0x18d6c [verified] 2^32/100 */
const uint8_t cal_18d70 = 2; /* 0x18d70 */
const uint8_t cal_18d72 = 20; /* 0x18d72 */
const uint8_t cal_18d73 = 0; /* 0x18d73 */
const int16_t cal_18d74 = 10; /* 0x18d74 */
const int16_t cal_18d76 = 683; /* 0x18d76 */
const int32_t cal_18d78 = 40212; /* 0x18d78 */
const int32_t cal_18d7c = 20480; /* 0x18d7c */
const uint8_t cal_18e26 = 1; /* 0x18e26 */
const uint8_t cal_18e27 = 0; /* 0x18e27 */
const int32_t cal_19614 = 1026883; /* 0x19614 */
const uint8_t cal_19618 = 0; /* 0x19618 */
const int32_t cal_1961c = 8388607; /* 0x1961c */
const int8_t cal_1a200 = 8; /* 0x1a200 */
const int8_t cal_1a201 = 7; /* 0x1a201 */
const int8_t cal_1a202 = 8; /* 0x1a202 */
const int8_t cal_1a203 = 8; /* 0x1a203 */
const int8_t cal_1a204 = 8; /* 0x1a204 */
const int8_t cal_1a205 = 8; /* 0x1a205 */
const int8_t cal_1a206 = 7; /* 0x1a206 */
const int16_t cal_1a208 = 50; /* 0x1a208 */
const int16_t cal_1a20a = 5; /* 0x1a20a */
const int16_t cal_1a20c = 50; /* 0x1a20c */
const int16_t cal_1a20e = 300; /* 0x1a20e */
const int16_t cal_1a272 = 15; /* 0x1a272 */
const int8_t cal_1a2ad = 0; /* 0x1a2ad */
const int8_t cal_1a2ae = 0; /* 0x1a2ae */
const uint8_t cal_1a2af = 100; /* 0x1a2af */
const int16_t cal_1a2b0 = 50; /* 0x1a2b0 */
const int16_t cal_1a2b2 = 80; /* 0x1a2b2 */
const int16_t cal_1a2b4 = 1500; /* 0x1a2b4 */
const int16_t cal_1a2b6 = 114; /* 0x1a2b6 */
const int16_t cal_1a2b8 = 46; /* 0x1a2b8 */
const int16_t cal_1a2ba = 23; /* 0x1a2ba */
const int16_t cal_1a2bc = 205; /* 0x1a2bc */
const int16_t cal_1a2be = 1137; /* 0x1a2be */
const int32_t cal_1a2c0 = 0; /* 0x1a2c0 */
const int32_t cal_1a2c4 = 0; /* 0x1a2c4 */
const int32_t cal_1a2f0 = 0; /* 0x1a2f0 */
const uint8_t cal_1a314 = 3; /* 0x1a314 */
const int16_t cal_1a316 = 5; /* 0x1a316 */
const int32_t cal_1a318 = 115200; /* 0x1a318 */
const int32_t cal_1a31c = 2147483647; /* 0x1a31c */

/* ===== GLOBALS USED ===== */
extern int torque_limit_max_q8; /* 0x3ff4b7c [verified] Nm * 256, before derating */
extern int torque_limit_min_q8; /* 0x3ff4b80 [verified] Nm * 256, before derating */
extern short motor_rpm; /* 0x3ff4b96 [verified] rpm */
extern short hv_voltage_005v; /* 0x3ff4b9a [verified] 0.05 V */
extern int torque_max_final_q8; /* 0x3ff506c [verified] Nm * 256, sent as 0x141 bytes 0-1 */
extern int torque_min_final_q8; /* 0x3ff5070 [verified] Nm * 256, sent as 0x141 bytes 2-3 */
extern int torque_actual_q8; /* 0x3ff5098 [verified] Nm * 256: filtered request, sent as 0x141 bytes 4-5. This is a model value, not a measurement */
extern int torque_actual_copy_q8; /* 0x3ff509c [verified] Nm * 256 */
extern byte rx_115_status; /* 0x3ff5173 [verified] */
extern byte rx_179_status; /* 0x3ff5174 [verified] */
extern byte rx_17D_status; /* 0x3ff5175 [verified] */
extern byte rx_318_status; /* 0x3ff5176 [verified] */
extern byte rx_115_mode_used; /* 0x3ff5224 [verified] */
extern short rx_115_torque_request; /* 0x3ff5226 [verified] 0.01 Nm (0x115 bytes 1-2 are 0.02 Nm) */
extern short tx_111_hv_voltage; /* 0x3ff524e [verified] 0.05 V, sent x5 as 0.01 V */
extern ushort tx_111_motor_rpm; /* 0x3ff5250 [verified] rpm */
extern short tx_141_torque_max; /* 0x3ff5254 [verified] 0.01 Nm, sent /2 */
extern short tx_141_torque_min; /* 0x3ff5256 [verified] 0.01 Nm, sent /2 */
extern short tx_141_torque_actual; /* 0x3ff5258 [verified] 0.01 Nm, sent /2 */
extern byte becm_tunnel_tx_payload[40]; /* 0x3ff5262 [verified] 0x111 at 0, 0x141 at 8, 0x19C at 16, 0x143 at 24 */
extern int motor_speed_signed_q8_inf; /* 0x3ff52cc [inferred] rpm * 256 */
extern byte hv_sense_status_bit0; /* 0x3ff53da [verified] */
extern byte hv_sense_status_bit1; /* 0x3ff53dc [verified] */
extern int hv_voltage_inverse; /* 0x3ff53f0 [verified] 0x40000000 / (hv_voltage_q8 / 4) */
extern int hv_voltage_q8; /* 0x3ff53f4 [verified] V * 256 */
extern undefined _DAT_03ff4e00;

/* ===== OTHER FUNCTIONS CALLED ===== */
void FUN_00047ad4(void);
uint split_u16(uint param_1,undefined1 *param_2);
void critical_exit_inf(void);
void critical_enter_inf(undefined1 param_1);
void FUN_00049284(void);
void FUN_00049290(void);
void FUN_00049ef0(void);
void get_supply_voltages_inf(undefined2 *param_1,undefined2 *param_2);
uint atan2_angle_inf(uint param_1,uint param_2);
int FUN_0004a36c(void);
void FUN_0004ad88(void);
void FUN_0004ad94(void);
int FUN_0004c394(int param_1,int param_2);
int sat_s16(int param_1);
void FUN_0004c9a0(void);
void FUN_0004db9c(void);
void motor_torque_limits_from_maps(short *param_1,short *param_2,short *param_3,short *param_4);
void can_tx_tunnel(short param_1,char param_2,int param_3);
char FUN_0004f72c(char param_1,char param_2);
void FUN_0004f7bc(char *param_1,char param_2,char param_3,undefined1 param_4,byte param_5);
void can_rx_supervise(short param_1,uint param_2,uint param_3,char param_4,char param_5,char param_6);
byte FUN_00051130(char param_1);
void can_and_limits_task(void);
void FUN_00066214(void);
uint FUN_00067e08(char param_1,char param_2,char param_3,char param_4,char param_5,char param_6,char param_7,char param_8);
undefined8 lowpass_step(int param_1,int *param_2,int param_3);
int mul_shift(int param_1,int param_2,uint param_3);
