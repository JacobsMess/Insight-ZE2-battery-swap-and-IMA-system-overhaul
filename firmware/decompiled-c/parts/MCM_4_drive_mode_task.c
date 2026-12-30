/* MCM_4_drive_mode_task. From 1K001-RBJ-J040. Self-contained part: functions first, then the calibration values and globals they use.
   Included: set_drive_request, drive_mode_task */

/* ===== FUNCTIONS ===== */
/* ---- set_drive_request at 0x5200c, called by: drive_mode_task */
/* [verified] (on, drive mode, torque Q8 Nm, speed?, angle?, control method, ...) */

void set_drive_request(char param_1,byte param_2,int param_3,undefined4 param_4,undefined2 param_5,
           byte param_6,undefined1 param_7,undefined1 param_8)

{
 DAT_03ff4cc4 = param_5;
 DAT_03ff4cb6 = param_6;
 DAT_03ff4cbc = param_7;
 DAT_03ff4cb7 = param_8;
 DAT_03ff4cb4 = param_1;
 DAT_03ff4cba = param_2;
 DAT_03ff4cd0 = param_4;
 DAT_03ff4cd8 = param_3;
 DAT_03ff54b4 = param_1;
 FUN_00048250();
 DAT_03ff5151 = param_7;
 control_method = param_6;
 drive_mode_request_inf = param_2;
 torque_request_q8 = param_3;
 DAT_03ff5084 = param_4;
 DAT_03ff5082 = param_5;
 DAT_03ff5384 = param_8;
 DAT_03ff5295 = param_1 != '\0';
 return;
}

/* ---- drive_mode_task at 0x5288c, called by: FUN_00031834 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [verified] mode state machine: turns the 0x115 command into a drive request */

void drive_mode_task(void)

{
 bool bVar1;
 byte bVar2;
 char cVar3;
 int iVar4;
 int iVar5;
 uint uVar6;
 byte bVar7;
 ushort uVar8;
 int iVar9;
 byte bVar10;
 char cVar11;
 byte *pbVar12;
 byte *pbVar13;
 uint uVar14;
 char cVar15;
 char cVar16;
 short sVar17;
 byte bVar18;
 byte bVar19;
 byte bVar20;
 undefined1 uVar21;
 uint uVar22;
 undefined2 uStack_cc;
 short sStack_ca;
 undefined1 local_c7;
 undefined1 local_c6;
 undefined1 local_c5;
 short asStack_c4 [3];
 byte bStack_bd;
 int iStack_bc;
 int iStack_b8;
 byte bStack_b1;
 byte bStack_b0;
 byte bStack_af;
 undefined2 uStack_ae;
 ushort uStack_ac;
 ushort uStack_aa;
 undefined2 uStack_a8;
 short sStack_a6;
 int iStack_a4;
 undefined2 uStack_9e;
 undefined2 uStack_9c;
 undefined2 uStack_9a;
 int *piStack_98;
 byte bStack_94;
 byte bStack_93;
 undefined2 uStack_92;
 undefined2 uStack_90;
 byte bStack_8d;
 undefined2 uStack_8c;
 byte bStack_8a;
 char cStack_89;
 int *piStack_88;
 byte bStack_82;
 byte bStack_81;
 undefined2 uStack_80;
 undefined2 uStack_7e;
 byte bStack_7b;
 undefined2 uStack_7a;
 byte bStack_78;
 char cStack_77;
 ushort uStack_76;
 int *piStack_74;
 ushort uStack_70;
 ushort uStack_6e;
 ushort local_6c;
 undefined2 uStack_6a;
 int iStack_68;
 int local_64;
 int local_60;
 int local_5c;
 ushort uStack_56;
 ushort uStack_54;
 ushort uStack_52;
 char cStack_4f;
 char local_4e;
 char local_4d;
 int iStack_4c;
 int iStack_48;
 int iStack_44;
 int iStack_40;
 undefined2 uStack_3c;
 undefined1 uStack_3a;
 byte local_39;
 byte bStack_38;
 undefined1 local_37;
 char local_35;
 int iStack_34;
 char local_2f;
 char local_2e;
 char local_2d;
 
 local_c5 = 0;
 local_c6 = 0;
 local_c7 = 0;
 uStack_cc = 0;
 sStack_ca = 0;
 critical_enter_inf(5);
 cVar16 = DAT_03ff4c64;
 local_c5 = DAT_03ff4c66;
 local_c6 = DAT_03ff4c67;
 local_c7 = DAT_03ff4c68;
 critical_exit_inf();
 get_supply_voltages_inf(&uStack_cc,&sStack_ca);
 bVar20 = DAT_03ff4d4a;
 cVar15 = DAT_03ff4d48;
 if (DAT_03ff5393 == '\x01') {
  if (sStack_ca < DAT_03ff53ca) {
   DAT_03ff5393 = '\x02';
   DAT_03ff5b76 = DAT_03ff53a2;
  }
 }
 else if (sStack_ca < DAT_03ff53b6) {
  DAT_03ff5b76 = DAT_03ff53a2;
 }
 else if (DAT_03ff5b76 == 0) {
  DAT_03ff5393 = '\x01';
 }
 if (0x24 < DAT_03ff5296) goto LAB_0005296a;
 if (DAT_03ff5296 == 0x11) {
LAB_00052a5c:
  if (DAT_03ff5293 == '\0') {
   if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
    iVar9 = FUN_0004a134();
    cVar16 = DAT_03ff4d48;
    if (iVar9 == 0) {
     if (DAT_03ff5296 != 0x11) {
      if (DAT_03ff5295 == '\x01') {
       if (cal_1a280 <= DAT_03ff5bb2) {
        bVar20 = (byte)_DAT_03ff4df0;
        if ((DAT_03ff4e6c == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0') &&
          (&DAT_03ff4cf9)[bVar20] == '\0') {
         bVar18 = 1;
         DAT_03ff4e6c = '\x01';
         critical_enter_inf(8);
         iVar9 = 0;
         do {
          if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar16) {
           bVar18 = bVar18 & (&DAT_03ff4e61)[iVar9];
          }
          if (cVar16 == (&DAT_03ff4d20)[iVar9 * 4]) {
           bVar18 = bVar18 & (&DAT_03ff4e62)[iVar9];
          }
          if (cVar16 == (&DAT_03ff4d24)[iVar9 * 4]) {
           bVar18 = bVar18 & (&DAT_03ff4e63)[iVar9];
          }
          iVar9 = iVar9 + 3;
         } while (iVar9 < 0x1b);
         if (bVar18 != 0) {
          (&DAT_03ff4e7c)[bVar20] = bVar18;
         }
         critical_exit_inf();
        }
        DAT_03ff5296 = 0x11;
       }
      }
      else {
       DAT_03ff5bb2 = 0;
      }
     }
    }
    else {
     DAT_03ff4e9c = 1;
     if (DAT_03ff5294 != 0xff) {
      DAT_03ff5294 = DAT_03ff5294 + 1;
     }
     DAT_03ff5bb2 = 0;
     DAT_03ff5bb0 = 0;
     DAT_03ff5296 = 0x14;
    }
   }
   else {
    DAT_03ff5296 = 2;
   }
  }
  else {
   FUN_0004a124(0);
   DAT_03ff5296 = 0x12;
  }
 }
 else if (DAT_03ff5296 < 0x12) {
  if (DAT_03ff5296 == 2) {
   if (DAT_03ff5293 == '\0') {
    if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
     DAT_03ff5296 = 0;
    }
   }
   else {
    FUN_0004a124(0);
    DAT_03ff5296 = 0x12;
   }
  }
  else if (DAT_03ff5296 < 3) {
   if (DAT_03ff5296 == 1) goto LAB_00052a5c;
   if ((1 < DAT_03ff5296) || (DAT_03ff5296 != 0)) goto LAB_0005296a;
   if (DAT_03ff5293 == '\0') {
    if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
     DAT_03ff5294 = 0;
     DAT_03ff5bb2 = 0;
     FUN_0004a124(2);
     DAT_03ff5296 = 1;
    }
    else {
     DAT_03ff5296 = 2;
    }
   }
   else {
    FUN_0004a124(0);
    DAT_03ff5296 = 0x12;
   }
  }
  else {
   if (DAT_03ff5296 != 8) goto LAB_0005296a;
   if ((DAT_03ff5293 != '\0') && (DAT_03ff5292 == '\0')) {
    DAT_03ff5292 = '\x01';
    FUN_0004a124(0);
   }
  }
 }
 else if (DAT_03ff5296 == 0x14) {
LAB_00052bc0:
  if (DAT_03ff5293 == '\0') {
   if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
    if (DAT_03ff5296 == 0x14) {
     if (DAT_03ff5294 < cal_1a27c) {
      if (cal_1a284 <= DAT_03ff5bb0) {
       FUN_0004a124(2);
       DAT_03ff4e9c = 0;
       DAT_03ff5296 = 0x24;
      }
     }
     else {
      uVar6 = (uint)DAT_03ff4df0;
      DAT_03ff4d14 = DAT_03ff4d48;
      critical_enter_inf(8);
      DAT_03ff4ce9 = 1;
      (&DAT_03ff4cf9)[uVar6] = 1;
      DAT_03ff4e6c = '\0';
      (&DAT_03ff4e7c)[uVar6] = 0;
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
       DAT_03ff4d16 = cVar15;
       DAT_03ff4cdd = '\x01';
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
      if (DAT_03ff4d15 == 3) {
       DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
      DAT_03ff5296 = 8;
     }
    }
    else {
     iVar9 = FUN_0004a134();
     if (iVar9 == 0) {
      if (cal_1a282 <= DAT_03ff5bb2) {
       DAT_03ff5294 = 0;
       DAT_03ff5bb2 = 0;
       DAT_03ff5296 = 1;
      }
     }
     else {
      DAT_03ff4e9c = 1;
      DAT_03ff5bb0 = 0;
      if (DAT_03ff5294 != 0xff) {
       DAT_03ff5294 = DAT_03ff5294 + 1;
      }
      DAT_03ff5296 = 0x14;
     }
    }
   }
   else {
    DAT_03ff5296 = 2;
   }
  }
  else {
   FUN_0004a124(0);
   DAT_03ff5296 = 0x12;
  }
 }
 else {
  if (DAT_03ff5296 < 0x15) {
   if (DAT_03ff5296 == 0x12) {
    if (DAT_03ff5293 == '\0') {
     if ((cVar16 == '\x01') && (DAT_03ff5393 != '\x02')) {
      DAT_03ff5296 = 0;
     }
     else {
      FUN_0004a124(2);
      DAT_03ff5296 = 2;
     }
    }
    goto LAB_0005296e;
   }
  }
  else if (DAT_03ff5296 == 0x24) goto LAB_00052bc0;
LAB_0005296a:
  DAT_03ff5296 = 0;
 }
LAB_0005296e:
 uStack_aa = 0;
 uStack_ac = 0;
 FUN_0004a108(&uStack_aa,&uStack_ac);
 asStack_c4[1] = 0;
 asStack_c4[0] = 0;
 get_supply_voltages_inf(asStack_c4 + 1,asStack_c4);
 bVar20 = DAT_03ff5391;
 if (DAT_03ff5391 == 1) {
  if (asStack_c4[0] < DAT_03ff53c6) {
   DAT_03ff5b72 = DAT_03ff539e;
   bVar20 = 2;
  }
 }
 else if (asStack_c4[0] < DAT_03ff53b2) {
  DAT_03ff5b72 = DAT_03ff539e;
 }
 else if (DAT_03ff5b72 == 0) {
  bVar20 = 1;
 }
 asStack_c4[2] = 0;
 DAT_03ff5356 = bVar20;
 DAT_03ff5391 = bVar20;
 if (DAT_03ff5357 == '\x01') {
  iVar9 = 1;
 }
 else {
  iVar9 = FUN_0004a0f8(asStack_c4 + 2);
  if (iVar9 == 1) {
   DAT_03ff5357 = '\x01';
   DAT_03ff4ea4 = 0;
   iVar9 = 1;
  }
  else {
   iVar9 = 2;
   DAT_03ff4ea4 = 1;
  }
 }
 bVar18 = DAT_03ff5351;
 if (cal_18701 == 0) {
  bVar19 = 0x11;
 }
 else {
  if (DAT_03ff5358 == 0) {
   if (bVar20 == 1) {
    DAT_03ff5bb8 = 0;
    DAT_03ff5358 = 1;
    DAT_03ff5388 = 0;
   }
   else {
    DAT_03ff5358 = 2;
   }
  }
  else if (DAT_03ff5358 == 1) {
LAB_00052ff4:
   if (bVar20 == 1) {
    if (DAT_03ff5388 < cal_1a2fe) {
     if (cal_1a2fc <= DAT_03ff5bb8) {
      if (DAT_03ff5388 == 0) {
       if (DAT_03ff5358 != 0x11) {
        DAT_03ff5358 = 0x11;
       }
      }
      else {
       DAT_03ff5bb8 = 0;
       DAT_03ff5388 = 0;
      }
     }
    }
    else {
     DAT_03ff5358 = 8;
    }
   }
   else {
    DAT_03ff5358 = 2;
   }
  }
  else if (DAT_03ff5358 == 2) {
   if (bVar20 == 1) {
    DAT_03ff5358 = 0;
   }
  }
  else if (DAT_03ff5358 != 8) {
   if (DAT_03ff5358 == 0x11) goto LAB_00052ff4;
   DAT_03ff5358 = 0;
  }
  bVar19 = DAT_03ff5358;
 }
 iVar4 = FUN_0004a11c();
 if (iVar4 != 0) {
  FUN_0004a084();
  DAT_03ff5354 = DAT_03ff5354 + 1;
  DAT_03ff5352 = FUN_0004c394(DAT_03ff5352 + 1,(int)cal_1a2f8);
 }
 if (bVar18 == 0) {
  if ((bVar20 == 2) || (iVar9 == 2)) {
   bVar18 = 2;
  }
  else {
   DAT_03ff5bb6 = 0;
   DAT_03ff5352 = 0;
   bVar18 = 1;
   DAT_03ff5350 = 0;
  }
 }
 else if (bVar18 == 1) {
LAB_0005308c:
  if ((bVar20 == 2) || (iVar9 == 2)) {
   DAT_03ff5350 = 0;
   bVar18 = 2;
  }
  else if (DAT_03ff5352 < cal_1a2f8) {
   if (cal_1a2fa <= DAT_03ff5bb6) {
    if (cal_1a2f6 < DAT_03ff5352) {
     DAT_03ff5350 = 0;
    }
    else if (DAT_03ff5350 != 0xff) {
     DAT_03ff5350 = DAT_03ff5350 + 1;
    }
    DAT_03ff5bb6 = 0;
    DAT_03ff5352 = 0;
    if ((DAT_03ff5350 == cal_1a2f4) && (bVar18 != 0x11)) {
     bVar18 = 0x11;
    }
   }
  }
  else {
   bVar18 = 8;
  }
 }
 else if (bVar18 == 2) {
  if ((bVar20 != 2) && (iVar9 != 2)) {
   bVar18 = 0;
  }
 }
 else if (bVar18 != 8) {
  if (bVar18 == 0x11) goto LAB_0005308c;
  bVar18 = 0;
 }
 bVar7 = DAT_03ff52fe;
 if (DAT_03ff52fe == 0) {
  if (DAT_03ff5b66 == 0) {
   DAT_03ff5b66 = cal_1a2cc;
   bVar7 = 1;
  }
 }
 else if (DAT_03ff52fe == 1) {
LAB_00053138:
  if (uStack_ac < cal_1a2d0) {
   DAT_03ff5b66 = cal_1a2ca;
   bVar7 = 4;
  }
  else if (DAT_03ff5b66 == 0) {
   bVar7 = 0x11;
  }
 }
 else if (DAT_03ff52fe == 4) {
  if (uStack_ac < cal_1a2d0) {
   if (DAT_03ff5b66 == 0) {
    bVar7 = 8;
   }
  }
  else {
   DAT_03ff5b66 = cal_1a2cc;
   bVar7 = 1;
  }
 }
 else if (DAT_03ff52fe != 8) {
  if (DAT_03ff52fe == 0x11) goto LAB_00053138;
  bVar7 = 0;
 }
 bStack_bd = DAT_03ff5359;
 if (DAT_03ff5359 == 0) {
  if (DAT_03ff5b68 == 0) {
   DAT_03ff5b68 = cal_1a2cc;
   bStack_bd = 1;
  }
 }
 else if (DAT_03ff5359 == 1) {
LAB_000531c4:
  if (uStack_aa < cal_1a2d0) {
   DAT_03ff5b68 = cal_1a2ca;
   bStack_bd = 4;
  }
  else if (DAT_03ff5b68 == 0) {
   bStack_bd = 0x11;
  }
 }
 else if (DAT_03ff5359 == 4) {
  if (uStack_aa < cal_1a2d0) {
   if (DAT_03ff5b68 == 0) {
    bStack_bd = 8;
   }
  }
  else {
   DAT_03ff5b68 = cal_1a2cc;
   bStack_bd = 1;
  }
 }
 else if (DAT_03ff5359 != 8) {
  if (DAT_03ff5359 == 0x11) goto LAB_000531c4;
  bStack_bd = 0;
 }
 bVar2 = bStack_bd;
 DAT_03ff5359 = bStack_bd;
 DAT_03ff52fe = bVar7;
 DAT_03ff5351 = bVar18;
 if (cal_18700 == 0) {
  bStack_af = bStack_bd;
  iStack_b8 = 0;
  iStack_bc = 0;
  bStack_b1 = bVar18;
  bStack_b0 = bVar7;
  iVar4 = FUN_0004a36c();
  if (cal_1a2d2 == 1) {
   iStack_b8 = DAT_03ff52c4;
  }
  else if (cal_1a2d2 == 2) {
   iStack_b8 = DAT_03ff52c0;
  }
  else if (cal_1a2d2 == 3) {
   iStack_b8 = DAT_03ff52c8;
  }
  else {
   iStack_b8 = motor_speed_signed_q8_inf;
  }
  iVar5 = (int)DAT_03ff5240;
  iStack_bc = iVar5 * 0x100;
  bVar10 = rx_17D_status;
  if ((rx_17D_status == 1) && (DAT_03ff5237 != '\0')) {
   bVar10 = 8;
  }
  if (((((bVar20 & 0xf) == 1) && (iVar9 == 1)) && ((bVar19 & 0xf) == 1)) &&
    ((((bStack_b1 & 0xf) == 1 && ((bStack_b0 & 0xf) == 1)) && ((bStack_af & 0xf) == 1)))) {
   DAT_03ff5300 = '\x01';
  }
  else {
   DAT_03ff5300 = '\x02';
  }
  switch(DAT_03ff52ff) {
  case '\0':
   DAT_03ff5bb4 = 0;
   DAT_03ff52ff = '\x01';
   break;
  case '\x01':
  case '\x11':
   if (DAT_03ff5300 == '\x01') {
    if (bVar10 == 1) {
     if (cal_1a2dc < iStack_bc) {
      DAT_03ff5304 = iStack_b8 + iVar5 * -0x100;
      uVar6 = DAT_03ff5304;
      if ((int)DAT_03ff5304 < 0) {
       uVar6 = ~DAT_03ff5304 + 1;
      }
      if (cal_1a2d8 < (int)uVar6) {
       DAT_03ff5bb4 = 0;
       DAT_03ff52ff = '\x04';
      }
      else if ((DAT_03ff52ff != '\x11') && (cal_1a2d6 <= DAT_03ff5bb4)) {
       DAT_03ff52ff = '\x11';
      }
     }
     else {
      DAT_03ff5bb4 = 0;
     }
    }
    else if ((bVar10 == 2) && (iVar4 == 0)) {
     DAT_03ff5bb4 = 0;
    }
    else {
     DAT_03ff52ff = '\x02';
    }
   }
   else {
    DAT_03ff52ff = '\x02';
   }
   break;
  case '\x02':
   if ((DAT_03ff5300 == '\x01') && (bVar10 == 1)) {
    DAT_03ff52ff = '\0';
   }
   break;
  default:
   DAT_03ff52ff = '\0';
   break;
  case '\x04':
   if (DAT_03ff5300 == '\x01') {
    if (bVar10 == 1) {
     if (cal_1a2dc < iStack_bc) {
      DAT_03ff5304 = iStack_b8 + iVar5 * -0x100;
      uVar6 = DAT_03ff5304;
      if ((int)DAT_03ff5304 < 0) {
       uVar6 = ~DAT_03ff5304 + 1;
      }
      if (cal_1a2d8 < (int)uVar6) {
       if (cal_1a2d4 <= DAT_03ff5bb4) {
        DAT_03ff52ff = '\b';
       }
      }
      else {
       DAT_03ff5bb4 = 0;
       DAT_03ff52ff = '\x01';
      }
     }
     else {
      DAT_03ff5bb4 = 0;
      DAT_03ff52ff = '\x01';
     }
    }
    else if ((bVar10 == 2) && (iVar4 == 0)) {
     DAT_03ff5bb4 = 0;
     DAT_03ff52ff = '\x01';
    }
    else {
     DAT_03ff52ff = '\x02';
    }
   }
   else {
    DAT_03ff52ff = '\x02';
   }
   break;
  case '\b':
   break;
  }
  cVar16 = DAT_03ff52ff;
 }
 else {
  cVar16 = '\x11';
 }
 bVar20 = DAT_03ff4d72;
 cVar15 = DAT_03ff4d70;
 if ((((bVar19 == 8) || (bVar18 == 8)) || (bVar7 == 8)) || ((bVar2 == 8 || (cVar16 == '\b')))) {
  if (DAT_03ff535a != 8) {
   uVar6 = (uint)(byte)DAT_03ff4e04;
   DAT_03ff4d14 = DAT_03ff4d70;
   critical_enter_inf(8);
   DAT_03ff4cf3 = 1;
   (&DAT_03ff4cf9)[uVar6] = 1;
   DAT_03ff4e76 = '\0';
   (&DAT_03ff4e7c)[uVar6] = 0;
   if (DAT_03ff4cdd == '\0') {
    uStack_ae = DAT_03ff535c;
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
    DAT_03ff4d16 = cVar15;
    DAT_03ff4cdd = '\x01';
   }
   DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
   if (DAT_03ff4d15 == 3) {
    DAT_03ff4d15 = 2;
   }
   critical_exit_inf();
   DAT_03ff535a = 8;
  }
 }
 else if (((bVar19 == 4) || (bVar18 == 4)) ||
     ((bVar7 == 4 || ((bVar2 == 4 || (cVar16 == '\x04')))))) {
  DAT_03ff535a = 4;
 }
 else if ((((bVar19 == 2) || (bVar18 == 2)) || (bVar7 == 2)) ||
     ((bVar2 == 2 || (cVar16 == '\x02')))) {
  DAT_03ff535a = 2;
 }
 else if (((bVar19 == 0) || (bVar18 == 0)) || ((bVar7 == 0 || ((bVar2 == 0 || (cVar16 == '\0'))))))
 {
  DAT_03ff535a = 0;
 }
 else if ((((bVar19 == 0x11) && (bVar18 == 0x11)) && (bVar7 == 0x11)) &&
     ((bVar2 == 0x11 && (cVar16 == '\x11')))) {
  if (DAT_03ff535a != 0x11) {
   uVar6 = (uint)(byte)DAT_03ff4e04;
   if ((DAT_03ff4e76 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4e04] == '\0') &&
     (&DAT_03ff4cf9)[(byte)DAT_03ff4e04] == '\0') {
    bVar20 = 1;
    DAT_03ff4e76 = '\x01';
    critical_enter_inf(8);
    iVar9 = 0;
    do {
     if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
      bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
     }
     if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
      bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
     }
     if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
      bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
     }
     iVar9 = iVar9 + 3;
    } while (iVar9 < 0x1b);
    if (bVar20 != 0) {
     (&DAT_03ff4e7c)[uVar6] = bVar20;
    }
    critical_exit_inf();
   }
   DAT_03ff535a = 0x11;
  }
 }
 else {
  DAT_03ff535a = 1;
 }
 FUN_0004a300(&uStack_52,&uStack_54,&uStack_56);
 get_supply_voltages_inf(&uStack_a8,&sStack_a6);
 if (DAT_03ff538f == '\x01') {
  if (sStack_a6 < DAT_03ff53c2) {
   DAT_03ff538f = '\x02';
   DAT_03ff5b6e = DAT_03ff539a;
  }
 }
 else if (sStack_a6 < DAT_03ff53ae) {
  DAT_03ff5b6e = DAT_03ff539a;
 }
 else if (DAT_03ff5b6e == 0) {
  DAT_03ff538f = '\x01';
 }
 if (DAT_03ff538f == '\x02') {
  DAT_03ff4c86 = 2;
  bVar20 = 2;
 }
 else {
  iVar9 = FUN_0004a374();
  uStack_a8 = (undefined2)iVar9;
  if (DAT_03ff5390 == 1) {
   if (iVar9 < DAT_03ff53c4) {
    DAT_03ff5390 = 2;
    DAT_03ff5b70 = DAT_03ff539c;
   }
  }
  else if (iVar9 < DAT_03ff53b0) {
   DAT_03ff5b70 = DAT_03ff539c;
  }
  else if (DAT_03ff5b70 == 0) {
   DAT_03ff5390 = 1;
  }
  DAT_03ff4c86 = DAT_03ff5390 | 0x80;
  bVar20 = DAT_03ff5390;
 }
 if (bVar20 == 1) {
  local_4d = '\x01';
  DAT_03ff4e9a = 0;
  if (DAT_03ff4cb4 == '\0') {
   if (DAT_03ff5b48 == 0) {
    if (cal_18d9b == 1) {
     iStack_a4 = DAT_03ff52c4;
    }
    else if (cal_18d9b == 2) {
     iStack_a4 = DAT_03ff52c0;
    }
    else if (cal_18d9b == 3) {
     iStack_a4 = DAT_03ff52c8;
    }
    else {
     iStack_a4 = motor_speed_signed_q8_inf;
    }
    if (((DAT_03ff535a & 0xf) == 1) && (iStack_a4 <= cal_18da0)) {
     local_4e = '\x01';
    }
    else {
     local_4e = '\x02';
    }
   }
   else {
    local_4e = '\x01';
   }
  }
  else {
   local_4e = '\x02';
  }
 }
 else {
  local_4d = '\x02';
  local_4e = '\x02';
  DAT_03ff4e9a = 1;
 }
 cVar15 = local_4d;
 cVar16 = local_4e;
 uVar14 = (uint)uStack_52;
 DAT_03ff4c79 = local_4e;
 DAT_03ff4c78 = local_4d;
 piStack_98 = &local_5c;
 uVar6 = FUN_0004c394(0,2);
 bVar20 = (&DAT_03ff4c83)[uVar6 & 0xff];
 sVar17 = *(short *)(&DAT_03ff5b8e + (uVar6 & 0xff) * 2);
 cVar11 = (cal_18dbc < uVar14) * '\x03';
 uVar6 = uVar6 & 0xff;
 cVar3 = (uVar14 < cal_18dbe) * '\x03';
 if (bVar20 == 1) {
LAB_000539c0:
  if (cVar15 == '\x01') {
   if (cVar11 == '\x03') {
    (&DAT_03ff4c80)[uVar6] = 0x34;
    bVar20 = 4;
    sVar17 = 0;
   }
   else if (cVar3 == '\x03') {
    (&DAT_03ff4c80)[uVar6] = 0x44;
    bVar20 = 4;
    sVar17 = 0;
   }
   else if ((bVar20 != 0x11) && (cal_18dba <= sVar17)) {
    uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
    if (uVar22 != 0xff) {
     bVar20 = *(byte *)(&DAT_03ff4dda + uVar22);
     if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0') &&
       (&DAT_03ff4cf9)[bVar20] == '\0') {
      bVar18 = 1;
      (&DAT_03ff4e61)[uVar22] = '\x01';
      cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
      critical_enter_inf(8);
      iVar9 = 0;
      do {
       if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
        bVar18 = bVar18 & (&DAT_03ff4e61)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
        bVar18 = bVar18 & (&DAT_03ff4e62)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
        bVar18 = bVar18 & (&DAT_03ff4e63)[iVar9];
       }
       iVar9 = iVar9 + 3;
      } while (iVar9 < 0x1b);
      if (bVar18 != 0) {
       (&DAT_03ff4e7c)[bVar20] = bVar18;
      }
      critical_exit_inf();
     }
    }
    uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
    if (uVar22 != 0xff) {
     bVar20 = *(byte *)(&DAT_03ff4dda + uVar22);
     if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0') &&
       (&DAT_03ff4cf9)[bVar20] == '\0') {
      bVar18 = 1;
      (&DAT_03ff4e61)[uVar22] = '\x01';
      cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
      critical_enter_inf(8);
      iVar9 = 0;
      do {
       if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
        bVar18 = bVar18 & (&DAT_03ff4e61)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
        bVar18 = bVar18 & (&DAT_03ff4e62)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
        bVar18 = bVar18 & (&DAT_03ff4e63)[iVar9];
       }
       iVar9 = iVar9 + 3;
      } while (iVar9 < 0x1b);
      if (bVar18 != 0) {
       (&DAT_03ff4e7c)[bVar20] = bVar18;
      }
      critical_exit_inf();
     }
    }
    bVar20 = 0x11;
   }
  }
  else {
   bVar20 = 2;
   sVar17 = 0;
  }
 }
 else if (bVar20 == 2) {
  if (cVar15 == '\x01') {
   sVar17 = 0;
   bVar20 = 0;
  }
 }
 else if (bVar20 == 4) {
  if (cVar15 == '\x01') {
   if ((&DAT_03ff4c80)[uVar6] == '4') {
    if (cVar11 == '\x03') {
     if (cal_18db8 <= sVar17) {
      uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
      if (uVar22 != 0xff) {
       cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
       bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
       bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
       DAT_03ff4d14 = cVar15;
       critical_enter_inf(8);
       (&DAT_03ff4cde)[uVar22] = 1;
       (&DAT_03ff4cf9)[bVar18] = 1;
       (&DAT_03ff4e61)[uVar22] = 0;
       (&DAT_03ff4e7c)[bVar18] = 0;
       if (DAT_03ff4cdd == '\0') {
        uStack_9e = DAT_03ff535c;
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
        DAT_03ff4cdd = '\x01';
        DAT_03ff4d16 = cVar15;
       }
       DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
       if (DAT_03ff4d15 == 3) {
        DAT_03ff4d15 = 2;
       }
       critical_exit_inf();
      }
      bVar20 = 8;
     }
    }
    else {
     bVar20 = 1;
     sVar17 = 0;
    }
   }
   else if (cVar3 == '\x03') {
    if (cal_18db8 <= sVar17) {
     uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
     if (uVar22 != 0xff) {
      cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
      bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
      bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
      DAT_03ff4d14 = cVar15;
      critical_enter_inf(8);
      (&DAT_03ff4cde)[uVar22] = 1;
      (&DAT_03ff4cf9)[bVar18] = 1;
      (&DAT_03ff4e61)[uVar22] = 0;
      (&DAT_03ff4e7c)[bVar18] = 0;
      if (DAT_03ff4cdd == '\0') {
       uStack_9c = DAT_03ff535c;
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
       DAT_03ff4cdd = '\x01';
       DAT_03ff4d16 = cVar15;
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
      if (DAT_03ff4d15 == 3) {
       DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
     }
     bVar20 = 8;
    }
   }
   else {
    bVar20 = 1;
    sVar17 = 0;
   }
  }
  else {
   bVar20 = 2;
   sVar17 = 0;
  }
 }
 else if (bVar20 != 8) {
  if (bVar20 == 0x11) goto LAB_000539c0;
  bVar20 = 1;
  sVar17 = 0;
 }
 (&DAT_03ff4c83)[uVar6] = bVar20;
 if (sVar17 == 0) {
  *(undefined2 *)(&DAT_03ff5b8e + uVar6 * 2) = 0;
 }
 cVar15 = DAT_03ff4c37;
 bVar18 = bVar20 & 0xf;
 if ((cVar16 == '\x01') && ((bVar20 & 0xf) == 1)) {
  iVar9 = 1;
 }
 else {
  iVar9 = 2;
 }
 if (DAT_03ff4c3a == '\x01') goto LAB_00054310;
 if (DAT_03ff4c3a == '\x02') {
  if (iVar9 == 1) {
   DAT_03ff4c3a = '\x10';
   DAT_03ff4c37 = cVar15;
  }
  else {
   DAT_03ff4c37 = cVar15;
   if (DAT_03ff5b42 == 0) {
    if (DAT_03ff4c37 == '\x01') {
     DAT_03ff4c3a = '\x01';
    }
    else {
     DAT_03ff4c3a = '!';
     DAT_03ff4c37 = '!';
    }
   }
  }
 }
 else {
  DAT_03ff4c37 = cVar15;
  if (DAT_03ff4c3a != '\b') {
   if (DAT_03ff4c3a == '\x10') {
LAB_00053fac:
    if (iVar9 == 1) {
     if (DAT_03ff4c3a == '\x10') {
      DAT_03ff4c34 = 1;
      DAT_03ff4c3a = ' ';
      DAT_03ff4c58 = uVar14;
     }
     else {
      DAT_03ff4c58 = DAT_03ff4c58 + uVar14;
      DAT_03ff4c34 = DAT_03ff4c34 + 1;
      if (DAT_03ff4c34 < cal_18d8c) {
       if (DAT_03ff5b42 == 0) {
        if (DAT_03ff4c37 == '\x01') {
         DAT_03ff4c3a = '\x01';
        }
        else {
         DAT_03ff4c3a = '!';
         DAT_03ff4c37 = '!';
        }
       }
      }
      else {
       DAT_03ff4c3e = (undefined2)((uint)DAT_03ff4c44 - (uint)DAT_03ff4c4a);
       if ((int)(uint)cal_18d92 < (int)((uint)DAT_03ff4c44 - (uint)DAT_03ff4c4a)) {
        DAT_03ff4c3a = '\x10';
       }
       else {
        uVar6 = ((DAT_03ff4c58 * 10) / (uint)DAT_03ff4c34 + 5) / 10;
        uVar8 = (ushort)uVar6;
        if ((cal_18d94 < uVar6) || (uVar6 < cal_18d96)) {
         DAT_03ff4c50 = uVar8;
         if (DAT_03ff4c37 == '\0') {
          uVar6 = (uint)cal_18d98;
          if (uVar6 != 0xff) {
           cVar16 = (&DAT_03ff4d1c)[uVar6 * 4];
           bVar20 = (&DAT_03ff4d1e)[uVar6 * 4];
           bVar19 = *(byte *)(&DAT_03ff4dda + uVar6);
           DAT_03ff4d14 = cVar16;
           critical_enter_inf(8);
           (&DAT_03ff4cde)[uVar6] = 1;
           (&DAT_03ff4cf9)[bVar19] = 1;
           (&DAT_03ff4e61)[uVar6] = 0;
           (&DAT_03ff4e7c)[bVar19] = 0;
           if (DAT_03ff4cdd == '\0') {
            uStack_9a = DAT_03ff535c;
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
            DAT_03ff4cdd = '\x01';
            DAT_03ff4d16 = cVar16;
           }
           DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
           if (DAT_03ff4d15 == 3) {
            DAT_03ff4d15 = 2;
           }
           critical_exit_inf();
          }
          DAT_03ff4c3a = '\b';
          DAT_03ff4c37 = cVar15;
         }
         else {
          DAT_03ff4c3a = (DAT_03ff4c37 == '!') * ' ' + '\x01';
         }
        }
        else {
         DAT_03ff9070 = uVar8;
         if (DAT_03ff4c37 == '\0') {
          uVar6 = (uint)cal_18d98;
          if (uVar6 != 0xff) {
           bVar20 = *(byte *)(&DAT_03ff4dda + uVar6);
           if (((&DAT_03ff4e61)[uVar6] == '\0' && (&DAT_03ff4e7c)[bVar20] == '\0'
             ) && (&DAT_03ff4cf9)[bVar20] == '\0') {
            (&DAT_03ff4e61)[uVar6] = '\x01';
            cVar16 = (&DAT_03ff4d1c)[uVar6 * 4];
            critical_enter_inf(8);
            bVar19 = 1;
            iVar9 = 0;
            do {
             if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar16) {
              bVar19 = bVar19 & (&DAT_03ff4e61)[iVar9];
             }
             if (cVar16 == (&DAT_03ff4d20)[iVar9 * 4]) {
              bVar19 = bVar19 & (&DAT_03ff4e62)[iVar9];
             }
             if (cVar16 == (&DAT_03ff4d24)[iVar9 * 4]) {
              bVar19 = bVar19 & (&DAT_03ff4e63)[iVar9];
             }
             iVar9 = iVar9 + 3;
            } while (iVar9 < 0x1b);
            if (bVar19 != 0) {
             (&DAT_03ff4e7c)[bVar20] = bVar19;
            }
            critical_exit_inf();
           }
          }
          DAT_03ff4c3a = '\x11';
          DAT_03ff4c37 = '\x01';
         }
         else {
          DAT_03ff4c3a = '\x01';
         }
        }
       }
      }
     }
    }
    else {
     DAT_03ff4c3a = '\x02';
    }
   }
   else {
    if (DAT_03ff4c3a != '\x11') {
     if (DAT_03ff4c3a == ' ') goto LAB_00053fac;
     if (DAT_03ff4c3a != '!') {
      DAT_03ff5b42 = cal_18d8e;
      DAT_03ff4c3a = '\x10';
      DAT_03ff4c37 = '\0';
      goto LAB_00053f52;
     }
    }
LAB_00054310:
    DAT_03ff4c37 = cVar15;
    if (iVar9 == 1) {
     DAT_03ff4c3a = '\x10';
     DAT_03ff5b42 = cal_18d8e;
    }
   }
  }
 }
LAB_00053f52:
 if (DAT_03ff4c3a == '\b') {
  iVar9 = 8;
 }
 else if ((DAT_03ff4c37 == '\x01') || (DAT_03ff4c37 == '!')) {
  iVar9 = 1;
 }
 else {
  iVar9 = 0;
 }
 if ((bVar18 == 8) || (iVar9 == 8)) {
  cVar16 = '\b';
 }
 else if (bVar18 == 4) {
  cVar16 = '\x04';
 }
 else if ((bVar18 == 2) || (iVar9 == 2)) {
  cVar16 = '\x02';
 }
 else if ((bVar18 == 0) || (iVar9 == 0)) {
  cVar16 = '\0';
 }
 else {
  cVar16 = '\x01';
 }
 if ((uint)cal_18d88 < 0x80000000) {
  iVar9 = cal_18d88;
 }
 else {
  iVar9 = 0x7fffffff;
 }
 iVar9 = mul_shift_round(uVar14 - DAT_03ff9070,iVar9);
 *piStack_98 = iVar9;
 cVar15 = local_4d;
 piStack_88 = &local_60;
 uVar14 = (uint)uStack_54;
 cStack_89 = local_4e;
 uVar6 = FUN_0004c394(1,2);
 bVar20 = (&DAT_03ff4c83)[uVar6 & 0xff];
 sVar17 = *(short *)(&DAT_03ff5b8e + (uVar6 & 0xff) * 2);
 cVar11 = (cal_18dbc < uVar14) * '\x03';
 uVar6 = uVar6 & 0xff;
 cVar3 = (uVar14 < cal_18dbe) * '\x03';
 if (bVar20 == 1) {
LAB_0005448c:
  if (cVar15 == '\x01') {
   if (cVar11 == '\x03') {
    (&DAT_03ff4c80)[uVar6] = 0x34;
    bVar20 = 4;
    sVar17 = 0;
   }
   else if (cVar3 == '\x03') {
    (&DAT_03ff4c80)[uVar6] = 0x44;
    bVar20 = 4;
    sVar17 = 0;
   }
   else if ((bVar20 != 0x11) && (cal_18dba <= sVar17)) {
    uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
    if (uVar22 != 0xff) {
     bStack_94 = *(byte *)(&DAT_03ff4dda + uVar22);
     if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bStack_94] == '\0') &&
       (&DAT_03ff4cf9)[bStack_94] == '\0') {
      (&DAT_03ff4e61)[uVar22] = '\x01';
      cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
      critical_enter_inf(8);
      bVar20 = 1;
      iVar9 = 0;
      do {
       if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
        bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
       }
       iVar9 = iVar9 + 3;
      } while (iVar9 < 0x1b);
      if (bVar20 != 0) {
       (&DAT_03ff4e7c)[bStack_94] = bVar20;
      }
      critical_exit_inf();
     }
    }
    uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
    if (uVar22 != 0xff) {
     bStack_93 = *(byte *)(&DAT_03ff4dda + uVar22);
     if (((&DAT_03ff4e61)[uVar22] == '\0' && (&DAT_03ff4e7c)[bStack_93] == '\0') &&
       (&DAT_03ff4cf9)[bStack_93] == '\0') {
      bVar20 = 1;
      (&DAT_03ff4e61)[uVar22] = '\x01';
      cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
      critical_enter_inf(8);
      iVar9 = 0;
      do {
       if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
        bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
       }
       iVar9 = iVar9 + 3;
      } while (iVar9 < 0x1b);
      if (bVar20 != 0) {
       (&DAT_03ff4e7c)[bStack_93] = bVar20;
      }
      critical_exit_inf();
     }
    }
    bVar20 = 0x11;
   }
  }
  else {
   bVar20 = 2;
   sVar17 = 0;
  }
 }
 else if (bVar20 == 2) {
  if (cVar15 == '\x01') {
   sVar17 = 0;
   bVar20 = 0;
  }
 }
 else if (bVar20 == 4) {
  if (cVar15 == '\x01') {
   if ((&DAT_03ff4c80)[uVar6] == '4') {
    if (cVar11 == '\x03') {
     if (cal_18db8 <= sVar17) {
      uVar22 = (uint)(byte)(&DAT_00018dc0)[uVar6];
      if (uVar22 != 0xff) {
       cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
       bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
       bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
       DAT_03ff4d14 = cVar15;
       critical_enter_inf(8);
       (&DAT_03ff4cde)[uVar22] = 1;
       (&DAT_03ff4cf9)[bVar18] = 1;
       (&DAT_03ff4e61)[uVar22] = 0;
       (&DAT_03ff4e7c)[bVar18] = 0;
       if (DAT_03ff4cdd == '\0') {
        uStack_92 = DAT_03ff535c;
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
        DAT_03ff4cdd = '\x01';
        DAT_03ff4d16 = cVar15;
       }
       DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
       if (DAT_03ff4d15 == 3) {
        DAT_03ff4d15 = 2;
       }
       critical_exit_inf();
      }
      bVar20 = 8;
     }
    }
    else {
     sVar17 = 0;
     bVar20 = 1;
    }
   }
   else if (cVar3 == '\x03') {
    if (cal_18db8 <= sVar17) {
     uVar22 = (uint)(byte)(&DAT_00018dc3)[uVar6];
     if (uVar22 != 0xff) {
      cVar15 = (&DAT_03ff4d1c)[uVar22 * 4];
      bVar20 = (&DAT_03ff4d1e)[uVar22 * 4];
      bVar18 = *(byte *)(&DAT_03ff4dda + uVar22);
      DAT_03ff4d14 = cVar15;
      critical_enter_inf(8);
      (&DAT_03ff4cde)[uVar22] = 1;
      (&DAT_03ff4cf9)[bVar18] = 1;
      (&DAT_03ff4e61)[uVar22] = 0;
      (&DAT_03ff4e7c)[bVar18] = 0;
      if (DAT_03ff4cdd == '\0') {
       uStack_90 = DAT_03ff535c;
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
       DAT_03ff4cdd = '\x01';
       DAT_03ff4d16 = cVar15;
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
      if (DAT_03ff4d15 == 3) {
       DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
     }
     bVar20 = 8;
    }
   }
   else {
    sVar17 = 0;
    bVar20 = 1;
   }
  }
  else {
   bVar20 = 2;
   sVar17 = 0;
  }
 }
 else if (bVar20 != 8) {
  if (bVar20 == 0x11) goto LAB_0005448c;
  sVar17 = 0;
  bVar20 = 1;
 }
 (&DAT_03ff4c83)[uVar6] = bVar20;
 if (sVar17 == 0) {
  *(undefined2 *)(&DAT_03ff5b8e + uVar6 * 2) = 0;
 }
 cVar15 = DAT_03ff4c38;
 bVar18 = bVar20 & 0xf;
 bStack_8a = 1;
 if ((cStack_89 == '\x01') && ((bVar20 & 0xf) == 1)) {
  iVar9 = 1;
 }
 else {
  iVar9 = 2;
 }
 cVar3 = DAT_03ff4c3b;
 if (DAT_03ff4c3b == '\x01') goto LAB_00054e04;
 if (DAT_03ff4c3b == '\x02') {
  if (iVar9 == 1) {
   cVar3 = '\x10';
  }
  else if (DAT_03ff5b44 == 0) {
   if (DAT_03ff4c38 == '\x01') {
    cVar3 = '\x01';
   }
   else {
    cVar15 = '!';
    cVar3 = '!';
   }
  }
 }
 else if (DAT_03ff4c3b != '\b') {
  if (DAT_03ff4c3b == '\x10') {
LAB_00054a94:
   if (iVar9 == 1) {
    if (DAT_03ff4c3b == '\x10') {
     DAT_03ff4c35 = 1;
     DAT_03ff4c5c = uVar14;
     cVar3 = ' ';
    }
    else {
     DAT_03ff4c5c = DAT_03ff4c5c + uVar14;
     DAT_03ff4c35 = DAT_03ff4c35 + 1;
     if (DAT_03ff4c35 < cal_18d8c) {
      if (DAT_03ff5b44 == 0) {
       if (DAT_03ff4c38 == '\x01') {
        cVar3 = '\x01';
       }
       else {
        cVar15 = '!';
        cVar3 = '!';
       }
      }
     }
     else {
      DAT_03ff4c40 = (undefined2)((uint)DAT_03ff4c46 - (uint)DAT_03ff4c4c);
      if ((int)(uint)cal_18d92 < (int)((uint)DAT_03ff4c46 - (uint)DAT_03ff4c4c)) {
       cVar3 = '\x10';
      }
      else {
       uVar6 = ((DAT_03ff4c5c * 10) / (uint)DAT_03ff4c35 + 5) / 10;
       uVar8 = (ushort)uVar6;
       if ((cal_18d94 < uVar6) || (uVar6 < cal_18d96)) {
        DAT_03ff4c52 = uVar8;
        if (DAT_03ff4c38 == '\0') {
         uVar6 = (uint)cal_18d99;
         if (uVar6 != 0xff) {
          cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
          bVar20 = (&DAT_03ff4d1e)[uVar6 * 4];
          bVar19 = *(byte *)(&DAT_03ff4dda + uVar6);
          DAT_03ff4d14 = cVar3;
          critical_enter_inf(8);
          (&DAT_03ff4cde)[uVar6] = 1;
          (&DAT_03ff4cf9)[bVar19] = 1;
          (&DAT_03ff4e61)[uVar6] = 0;
          (&DAT_03ff4e7c)[bVar19] = 0;
          if (DAT_03ff4cdd == '\0') {
           uStack_8c = DAT_03ff535c;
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
           DAT_03ff4cdd = '\x01';
           DAT_03ff4d16 = cVar3;
          }
          DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
          if (DAT_03ff4d15 == 3) {
           DAT_03ff4d15 = 2;
          }
          critical_exit_inf();
         }
         cVar3 = '\b';
        }
        else {
         cVar3 = (DAT_03ff4c38 == '!') * ' ' + '\x01';
        }
       }
       else {
        DAT_03ff9072 = uVar8;
        if (DAT_03ff4c38 == '\0') {
         uVar6 = (uint)cal_18d99;
         cVar15 = '\x01';
         if (uVar6 != 0xff) {
          bStack_8d = *(byte *)(&DAT_03ff4dda + uVar6);
          if (((&DAT_03ff4e61)[uVar6] == '\0' &&
            (&DAT_03ff4e7c)[bStack_8d] == '\0') &&
            (&DAT_03ff4cf9)[bStack_8d] == '\0') {
           (&DAT_03ff4e61)[uVar6] = '\x01';
           cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
           critical_enter_inf(8);
           bVar20 = 1;
           iVar9 = 0;
           do {
            if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar3) {
             bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
            }
            if (cVar3 == (&DAT_03ff4d20)[iVar9 * 4]) {
             bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
            }
            if (cVar3 == (&DAT_03ff4d24)[iVar9 * 4]) {
             bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
            }
            iVar9 = iVar9 + 3;
           } while (iVar9 < 0x1b);
           if (bVar20 != 0) {
            (&DAT_03ff4e7c)[bStack_8d] = bVar20;
           }
           critical_exit_inf();
          }
         }
         cVar3 = '\x11';
        }
        else {
         cVar3 = '\x01';
        }
       }
      }
     }
    }
   }
   else {
    cVar3 = '\x02';
   }
  }
  else {
   if (DAT_03ff4c3b != '\x11') {
    if (DAT_03ff4c3b == ' ') goto LAB_00054a94;
    if (DAT_03ff4c3b != '!') {
     DAT_03ff5b44 = cal_18d8e;
     cVar15 = '\0';
     cVar3 = '\x10';
     goto LAB_00054a34;
    }
   }
LAB_00054e04:
   if (iVar9 == 1) {
    DAT_03ff5b44 = cal_18d8e;
    cVar3 = '\x10';
   }
  }
 }
LAB_00054a34:
 (&DAT_03ff4c3a)[bStack_8a] = cVar3;
 (&DAT_03ff4c37)[bStack_8a] = cVar15;
 if (cVar3 == '\b') {
  iVar9 = 8;
 }
 else if ((cVar15 == '\x01') || (cVar15 == '!')) {
  iVar9 = 1;
 }
 else {
  iVar9 = 0;
 }
 if ((bVar18 == 8) || (iVar9 == 8)) {
  cVar15 = '\b';
 }
 else if (bVar18 == 4) {
  cVar15 = '\x04';
 }
 else if ((bVar18 == 2) || (iVar9 == 2)) {
  cVar15 = '\x02';
 }
 else if ((bVar18 == 0) || (iVar9 == 0)) {
  cVar15 = '\0';
 }
 else {
  cVar15 = '\x01';
 }
 if ((uint)cal_18d88 < 0x80000000) {
  iVar9 = cal_18d88;
 }
 else {
  iVar9 = 0x7fffffff;
 }
 iVar9 = mul_shift_round(uVar14 - DAT_03ff9072,iVar9,0x10);
 piStack_74 = &local_64;
 *piStack_88 = iVar9;
 cVar3 = local_4d;
 cStack_77 = local_4e;
 uStack_76 = uStack_56;
 cStack_4f = cVar15;
 uVar6 = FUN_0004c394(2,2);
 bVar20 = (&DAT_03ff4c83)[uVar6 & 0xff];
 sVar17 = *(short *)(&DAT_03ff5b8e + (uVar6 & 0xff) * 2);
 cVar11 = (cal_18dbc < uStack_56) * '\x03';
 uVar6 = uVar6 & 0xff;
 cVar15 = (uStack_56 < cal_18dbe) * '\x03';
 if (bVar20 == 1) {
LAB_00054f80:
  if (cVar3 == '\x01') {
   if (cVar11 == '\x03') {
    (&DAT_03ff4c80)[uVar6] = 0x34;
    bVar20 = 4;
    sVar17 = 0;
   }
   else if (cVar15 == '\x03') {
    (&DAT_03ff4c80)[uVar6] = 0x44;
    bVar20 = 4;
    sVar17 = 0;
   }
   else if ((bVar20 != 0x11) && (cal_18dba <= sVar17)) {
    uVar14 = (uint)(byte)(&DAT_00018dc0)[uVar6];
    if (uVar14 != 0xff) {
     bStack_82 = *(byte *)(&DAT_03ff4dda + uVar14);
     if (((&DAT_03ff4e61)[uVar14] == '\0' && (&DAT_03ff4e7c)[bStack_82] == '\0') &&
       (&DAT_03ff4cf9)[bStack_82] == '\0') {
      bVar20 = 1;
      (&DAT_03ff4e61)[uVar14] = '\x01';
      cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
      critical_enter_inf(8);
      iVar9 = 0;
      do {
       if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
        bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
       }
       iVar9 = iVar9 + 3;
      } while (iVar9 < 0x1b);
      if (bVar20 != 0) {
       (&DAT_03ff4e7c)[bStack_82] = bVar20;
      }
      critical_exit_inf();
     }
    }
    uVar14 = (uint)(byte)(&DAT_00018dc3)[uVar6];
    if (uVar14 != 0xff) {
     bStack_81 = *(byte *)(&DAT_03ff4dda + uVar14);
     if (((&DAT_03ff4e61)[uVar14] == '\0' && (&DAT_03ff4e7c)[bStack_81] == '\0') &&
       (&DAT_03ff4cf9)[bStack_81] == '\0') {
      bVar20 = 1;
      (&DAT_03ff4e61)[uVar14] = '\x01';
      cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
      critical_enter_inf(8);
      iVar9 = 0;
      do {
       if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar15) {
        bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d20)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
       }
       if (cVar15 == (&DAT_03ff4d24)[iVar9 * 4]) {
        bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
       }
       iVar9 = iVar9 + 3;
      } while (iVar9 < 0x1b);
      if (bVar20 != 0) {
       (&DAT_03ff4e7c)[bStack_81] = bVar20;
      }
      critical_exit_inf();
     }
    }
    bVar20 = 0x11;
   }
  }
  else {
   sVar17 = 0;
   bVar20 = 2;
  }
 }
 else if (bVar20 == 2) {
  if (cVar3 == '\x01') {
   sVar17 = 0;
   bVar20 = 0;
  }
 }
 else if (bVar20 == 4) {
  if (cVar3 == '\x01') {
   if ((&DAT_03ff4c80)[uVar6] == '4') {
    if (cVar11 == '\x03') {
     if (cal_18db8 <= sVar17) {
      uVar14 = (uint)(byte)(&DAT_00018dc0)[uVar6];
      if (uVar14 != 0xff) {
       cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
       bVar20 = (&DAT_03ff4d1e)[uVar14 * 4];
       bVar18 = *(byte *)(&DAT_03ff4dda + uVar14);
       DAT_03ff4d14 = cVar15;
       critical_enter_inf(8);
       (&DAT_03ff4cde)[uVar14] = 1;
       (&DAT_03ff4cf9)[bVar18] = 1;
       (&DAT_03ff4e61)[uVar14] = 0;
       (&DAT_03ff4e7c)[bVar18] = 0;
       if (DAT_03ff4cdd == '\0') {
        uStack_80 = DAT_03ff535c;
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
        DAT_03ff4cdd = '\x01';
        DAT_03ff4d16 = cVar15;
       }
       DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
       if (DAT_03ff4d15 == 3) {
        DAT_03ff4d15 = 2;
       }
       critical_exit_inf();
      }
      bVar20 = 8;
     }
    }
    else {
     bVar20 = 1;
     sVar17 = 0;
    }
   }
   else if (cVar15 == '\x03') {
    if (cal_18db8 <= sVar17) {
     uVar14 = (uint)(byte)(&DAT_00018dc3)[uVar6];
     if (uVar14 != 0xff) {
      cVar15 = (&DAT_03ff4d1c)[uVar14 * 4];
      bVar20 = (&DAT_03ff4d1e)[uVar14 * 4];
      bVar18 = *(byte *)(&DAT_03ff4dda + uVar14);
      DAT_03ff4d14 = cVar15;
      critical_enter_inf(8);
      (&DAT_03ff4cde)[uVar14] = 1;
      (&DAT_03ff4cf9)[bVar18] = 1;
      (&DAT_03ff4e61)[uVar14] = 0;
      (&DAT_03ff4e7c)[bVar18] = 0;
      if (DAT_03ff4cdd == '\0') {
       uStack_7e = DAT_03ff535c;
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
       DAT_03ff4cdd = '\x01';
       DAT_03ff4d16 = cVar15;
      }
      DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
      if (DAT_03ff4d15 == 3) {
       DAT_03ff4d15 = 2;
      }
      critical_exit_inf();
     }
     bVar20 = 8;
    }
   }
   else {
    bVar20 = 1;
    sVar17 = 0;
   }
  }
  else {
   sVar17 = 0;
   bVar20 = 2;
  }
 }
 else if (bVar20 != 8) {
  if (bVar20 == 0x11) goto LAB_00054f80;
  bVar20 = 1;
  sVar17 = 0;
 }
 (&DAT_03ff4c83)[uVar6] = bVar20;
 if (sVar17 == 0) {
  *(undefined2 *)(&DAT_03ff5b8e + uVar6 * 2) = 0;
 }
 cVar15 = DAT_03ff4c39;
 bVar18 = bVar20 & 0xf;
 bStack_78 = 2;
 if ((cStack_77 == '\x01') && ((bVar20 & 0xf) == 1)) {
  iVar9 = 1;
 }
 else {
  iVar9 = 2;
 }
 cVar3 = DAT_03ff4c3c;
 if (DAT_03ff4c3c == '\x01') goto LAB_00055900;
 if (DAT_03ff4c3c == '\x02') {
  if (iVar9 == 1) {
   cVar3 = '\x10';
  }
  else if (DAT_03ff5b46 == 0) {
   if (DAT_03ff4c39 == '\x01') {
    cVar3 = '\x01';
   }
   else {
    cVar15 = '!';
    cVar3 = '!';
   }
  }
  goto LAB_00055528;
 }
 if (DAT_03ff4c3c == '\b') goto LAB_00055528;
 if (DAT_03ff4c3c == '\x10') {
LAB_00055588:
  if (iVar9 == 1) {
   if (DAT_03ff4c3c == '\x10') {
    DAT_03ff4c60 = (uint)uStack_76;
    DAT_03ff4c36 = 1;
    cVar3 = ' ';
   }
   else {
    DAT_03ff4c60 = uStack_76 + DAT_03ff4c60;
    DAT_03ff4c36 = DAT_03ff4c36 + 1;
    if (DAT_03ff4c36 < cal_18d8c) {
     if (DAT_03ff5b46 == 0) {
      if (DAT_03ff4c39 == '\x01') {
       cVar3 = '\x01';
      }
      else {
       cVar15 = '!';
       cVar3 = '!';
      }
     }
    }
    else {
     DAT_03ff4c42 = (undefined2)((uint)DAT_03ff4c48 - (uint)DAT_03ff4c4e);
     if ((int)(uint)cal_18d92 < (int)((uint)DAT_03ff4c48 - (uint)DAT_03ff4c4e)) {
      cVar3 = '\x10';
     }
     else {
      uVar6 = ((DAT_03ff4c60 * 10) / (uint)DAT_03ff4c36 + 5) / 10;
      uVar8 = (ushort)uVar6;
      if ((cal_18d94 < uVar6) || (uVar6 < cal_18d96)) {
       DAT_03ff4c54 = uVar8;
       if (DAT_03ff4c39 == '\0') {
        uVar6 = (uint)cal_18d9a;
        if (uVar6 != 0xff) {
         cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
         bVar20 = (&DAT_03ff4d1e)[uVar6 * 4];
         bVar19 = *(byte *)(&DAT_03ff4dda + uVar6);
         DAT_03ff4d14 = cVar3;
         critical_enter_inf(8);
         (&DAT_03ff4cde)[uVar6] = 1;
         (&DAT_03ff4cf9)[bVar19] = 1;
         (&DAT_03ff4e61)[uVar6] = 0;
         (&DAT_03ff4e7c)[bVar19] = 0;
         if (DAT_03ff4cdd == '\0') {
          uStack_7a = DAT_03ff535c;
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
          DAT_03ff4cdd = '\x01';
          DAT_03ff4d16 = cVar3;
         }
         DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
         if (DAT_03ff4d15 == 3) {
          DAT_03ff4d15 = 2;
         }
         critical_exit_inf();
        }
        cVar3 = '\b';
       }
       else {
        cVar3 = (DAT_03ff4c39 == '!') * ' ' + '\x01';
       }
      }
      else {
       DAT_03ff9074 = uVar8;
       if (DAT_03ff4c39 == '\0') {
        uVar6 = (uint)cal_18d9a;
        cVar15 = '\x01';
        if (uVar6 != 0xff) {
         bStack_7b = *(byte *)(&DAT_03ff4dda + uVar6);
         if (((&DAT_03ff4e61)[uVar6] == '\0' && (&DAT_03ff4e7c)[bStack_7b] == '\0')
           && (&DAT_03ff4cf9)[bStack_7b] == '\0') {
          (&DAT_03ff4e61)[uVar6] = '\x01';
          cVar3 = (&DAT_03ff4d1c)[uVar6 * 4];
          critical_enter_inf(8);
          bVar20 = 1;
          iVar9 = 0;
          do {
           if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar3) {
            bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
           }
           if (cVar3 == (&DAT_03ff4d20)[iVar9 * 4]) {
            bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
           }
           if (cVar3 == (&DAT_03ff4d24)[iVar9 * 4]) {
            bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
           }
           iVar9 = iVar9 + 3;
          } while (iVar9 < 0x1b);
          if (bVar20 != 0) {
           (&DAT_03ff4e7c)[bStack_7b] = bVar20;
          }
          critical_exit_inf();
         }
        }
        cVar3 = '\x11';
       }
       else {
        cVar3 = '\x01';
       }
      }
     }
    }
   }
  }
  else {
   cVar3 = '\x02';
  }
 }
 else {
  if (DAT_03ff4c3c != '\x11') {
   if (DAT_03ff4c3c == ' ') goto LAB_00055588;
   if (DAT_03ff4c3c != '!') {
    DAT_03ff5b46 = cal_18d8e;
    cVar15 = '\0';
    cVar3 = '\x10';
    goto LAB_00055528;
   }
  }
LAB_00055900:
  if (iVar9 == 1) {
   DAT_03ff5b46 = cal_18d8e;
   cVar3 = '\x10';
  }
 }
LAB_00055528:
 (&DAT_03ff4c3a)[bStack_78] = cVar3;
 (&DAT_03ff4c37)[bStack_78] = cVar15;
 if (cVar3 == '\b') {
  iVar9 = 8;
 }
 else if ((cVar15 == '\x01') || (cVar15 == '!')) {
  iVar9 = 1;
 }
 else {
  iVar9 = 0;
 }
 if ((bVar18 == 8) || (iVar9 == 8)) {
  cVar15 = '\b';
 }
 else if (bVar18 == 4) {
  cVar15 = '\x04';
 }
 else if ((bVar18 == 2) || (iVar9 == 2)) {
  cVar15 = '\x02';
 }
 else if ((bVar18 == 0) || (iVar9 == 0)) {
  cVar15 = '\0';
 }
 else {
  cVar15 = '\x01';
 }
 if ((uint)cal_18d88 < 0x80000000) {
  iVar9 = cal_18d88;
 }
 else {
  iVar9 = 0x7fffffff;
 }
 iVar9 = mul_shift_round((uint)uStack_76 - (uint)DAT_03ff9074,iVar9,0x10);
 *piStack_74 = iVar9;
 cVar3 = cStack_4f;
 if (cal_18da5 == 1) {
  iStack_68 = DAT_03ff52c4;
 }
 else if (cal_18da5 == 2) {
  iStack_68 = DAT_03ff52c0;
 }
 else if (cal_18da5 == 3) {
  iStack_68 = DAT_03ff52c8;
 }
 else {
  iStack_68 = motor_speed_signed_q8_inf;
 }
 if (cal_18da4 == 0) {
  DAT_03ff4c30 = local_5c + local_60 + local_64;
  if ((int)DAT_03ff4c30 < 0) {
   uVar6 = ~DAT_03ff4c30 + 1;
  }
  else {
   uVar6 = DAT_03ff4c30;
  }
 }
 else {
  FUN_0004a300(&local_6c,&uStack_6e,&uStack_70);
  DAT_03ff4c30 =
     mul_shift_round((uint)local_6c + (uint)uStack_6e + (uint)uStack_70 + (uint)cal_18d90 * -3,
             cal_18d88,0x10);
  if ((int)DAT_03ff4c30 < 0) {
   uVar6 = ~DAT_03ff4c30 + 1;
  }
  else {
   uVar6 = DAT_03ff4c30;
  }
 }
 bVar20 = DAT_03ff4d62;
 cVar11 = DAT_03ff4d60;
 switch(DAT_03ff4c7a) {
 case 0:
  DAT_03ff4c7c = 0;
  DAT_03ff4c7a = 1;
  DAT_03ff5b4a = cal_18da6;
  break;
 case 1:
 case 0x11:
  if (((cVar16 == '\x01') && (cVar3 == '\x01')) && (cVar15 == '\x01')) {
   if ((uint)cal_18db4 < uVar6) {
    if ((uint)DAT_03ff4c7c + (uint)cal_18da8 < 0x10000) {
     DAT_03ff4c7c = (ushort)((uint)DAT_03ff4c7c + (uint)cal_18da8);
    }
    else {
     DAT_03ff4c7c = 0xffff;
    }
    DAT_03ff4c7a = 4;
   }
   else {
    if ((int)((uint)DAT_03ff4c7c - (uint)cal_18dac) < 0) {
     uVar6 = 0;
    }
    else {
     uVar6 = (uint)DAT_03ff4c7c - (uint)cal_18dac & 0xffff;
    }
    DAT_03ff4c7c = (ushort)uVar6;
    if (cal_18db0 < iStack_68) {
     if (((uVar6 == 0) && (DAT_03ff5b4a == 0)) && (DAT_03ff4c7a != 0x11)) {
      uVar6 = (uint)(byte)DAT_03ff4dfc;
      if ((DAT_03ff4e72 == '\0' && (&DAT_03ff4e7c)[(byte)DAT_03ff4dfc] == '\0') &&
        (&DAT_03ff4cf9)[(byte)DAT_03ff4dfc] == '\0') {
       bVar20 = 1;
       DAT_03ff4e72 = '\x01';
       critical_enter_inf(8);
       iVar9 = 0;
       do {
        if ((&DAT_03ff4d1c)[iVar9 * 4] == cVar11) {
         bVar20 = bVar20 & (&DAT_03ff4e61)[iVar9];
        }
        if (cVar11 == (&DAT_03ff4d20)[iVar9 * 4]) {
         bVar20 = bVar20 & (&DAT_03ff4e62)[iVar9];
        }
        if (cVar11 == (&DAT_03ff4d24)[iVar9 * 4]) {
         bVar20 = bVar20 & (&DAT_03ff4e63)[iVar9];
        }
        iVar9 = iVar9 + 3;
       } while (iVar9 < 0x1b);
       if (bVar20 != 0) {
        (&DAT_03ff4e7c)[uVar6] = bVar20;
       }
       critical_exit_inf();
      }
      DAT_03ff4c7a = 0x11;
     }
    }
    else {
     DAT_03ff5b4a = cal_18da6;
    }
   }
  }
  else {
   DAT_03ff4c7a = 2;
  }
  break;
 case 2:
  if (((cVar16 == '\x01') && (cVar3 == '\x01')) && (cVar15 == '\x01')) {
   DAT_03ff4c7a = 0;
  }
  break;
 default:
  DAT_03ff4c7a = 0;
  break;
 case 4:
  if (((cVar16 == '\x01') && (cVar3 == '\x01')) && (cVar15 == '\x01')) {
   if ((uint)cal_18db4 < uVar6) {
    if ((uint)cal_18da8 + (uint)DAT_03ff4c7c < 0x10000) {
     uVar6 = (uint)cal_18da8 + (uint)DAT_03ff4c7c & 0xffff;
    }
    else {
     uVar6 = 0xffff;
    }
    DAT_03ff4c7c = (ushort)uVar6;
    if (DAT_03ff4c7e <= uVar6) {
     uVar6 = (uint)(byte)DAT_03ff4dfc;
     DAT_03ff4d14 = DAT_03ff4d60;
     critical_enter_inf(8);
     DAT_03ff4cef = 1;
     (&DAT_03ff4cf9)[uVar6] = 1;
     DAT_03ff4e72 = '\0';
     (&DAT_03ff4e7c)[uVar6] = 0;
     if (DAT_03ff4cdd == '\0') {
      uStack_6a = DAT_03ff535c;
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
      DAT_03ff4d16 = cVar11;
      DAT_03ff4cdd = '\x01';
     }
     DAT_03ff4d15 = DAT_03ff4d15 | bVar20;
     if (DAT_03ff4d15 == 3) {
      DAT_03ff4d15 = 2;
     }
     critical_exit_inf();
     DAT_03ff4c7a = 8;
    }
   }
   else {
    if ((int)((uint)DAT_03ff4c7c - (uint)cal_18dac) < 0) {
     DAT_03ff4c7c = 0;
    }
    else {
     DAT_03ff4c7c = (ushort)((uint)DAT_03ff4c7c - (uint)cal_18dac);
    }
    DAT_03ff4c7a = 1;
    DAT_03ff5b4a = cal_18da6;
   }
  }
  else {
   DAT_03ff4c7a = 2;
  }
  break;
 case 8:
  break;
 }
 bVar20 = DAT_03ff4c7a & 0xf;
 if (((cVar16 == '\b') || (cStack_4f == '\b')) || ((cVar15 == '\b' || (bVar20 == 8)))) {
  uVar21 = 8;
 }
 else if (((cVar16 == '\x04') || (cStack_4f == '\x04')) || ((cVar15 == '\x04' || (bVar20 == 4)))) {
  uVar21 = 4;
 }
 else if ((((cVar16 == '\x02') || (cStack_4f == '\x02')) || (cVar15 == '\x02')) || (bVar20 == 2)) {
  uVar21 = 2;
 }
 else if (((cVar16 == '\0') || (cStack_4f == '\0')) || ((cVar15 == '\0' || (bVar20 == 0)))) {
  uVar21 = 0;
 }
 else {
  uVar21 = 1;
 }
 critical_enter_inf(9);
 DAT_03ff4c67 = cStack_4f;
 DAT_03ff4c6c = local_5c;
 DAT_03ff4c70 = local_60;
 DAT_03ff4c74 = local_64;
 DAT_03ff4c64 = uVar21;
 DAT_03ff4c65 = bVar20;
 DAT_03ff4c66 = cVar16;
 DAT_03ff4c68 = cVar15;
 critical_exit_inf();
 iStack_48 = hv_voltage_inverse;
 if (DAT_03ff5150 == '\x01') {
  if (hv_voltage_q8 < (short)cal_hv_present_threshold_inf) {
   DAT_03ff4ea2 = 1;
   DAT_03ff5150 = '\x12';
  }
 }
 else if (DAT_03ff5150 == '\x12') {
  if (cal_1a1e6 <= hv_voltage_q8) {
   DAT_03ff5150 = '\"';
   DAT_03ff5b4c = cal_1a1e4;
  }
 }
 else if (DAT_03ff5150 == '\"') {
  if (hv_voltage_q8 < cal_1a1e6) {
   if (hv_voltage_q8 < (short)cal_hv_present_threshold_inf) {
    DAT_03ff5150 = '\x12';
   }
  }
  else if (DAT_03ff5b4c == 0) {
   DAT_03ff4ea2 = 0;
   DAT_03ff5150 = '\x01';
  }
 }
 else if (hv_voltage_q8 < (short)cal_hv_present_threshold_inf) {
  DAT_03ff4ea2 = 1;
  DAT_03ff5150 = '\x12';
 }
 else {
  DAT_03ff4ea2 = 0;
  DAT_03ff5150 = '\x01';
 }
 iStack_4c = hv_voltage_q8;
 if (cal_hv_present_threshold_inf._2_1_ == '\x01') {
  iStack_44 = DAT_03ff52c4;
 }
 else if (cal_hv_present_threshold_inf._2_1_ == '\x02') {
  iStack_44 = DAT_03ff52c0;
 }
 else if (cal_hv_present_threshold_inf._2_1_ == '\x03') {
  iStack_44 = DAT_03ff52c8;
 }
 else {
  iStack_44 = motor_speed_signed_q8_inf;
 }
 if (DAT_03ff4775 == '\0') {
  iVar9 = cal_1a1ec;
 }
 else {
  iVar9 = cal_1a1f0;
 }
 DAT_03ff4775 = iVar9 < iStack_44;
 DAT_03ff4ea3 = DAT_03ff4775;
 if ((cal_195d9 == 1) && (control_method == 0x24)) {
  DAT_03ff4fa0 = cal_195f4;
  DAT_03ff4fa8 = cal_19600;
  DAT_03ff4f98 = cal_195e8;
  DAT_03ff4fb0 = cal_1960c;
 }
 else {
  if (cal_195d8 == 1) {
   iStack_40 = DAT_03ff5364;
  }
  else if (cal_195d8 == 2) {
   iStack_40 = DAT_03ff5360;
  }
  else if (cal_195d8 == 3) {
   iStack_40 = DAT_03ff5368;
  }
  else {
   iStack_40 = DAT_03ff536c;
  }
  uStack_3c = DAT_03ff535c;
  if (iStack_40 < cal_195dc) {
   DAT_03ff4fa0 = cal_195f0;
   DAT_03ff4fa8 = cal_195fc;
   DAT_03ff4f98 = cal_195e4;
   DAT_03ff4fb0 = cal_19608;
  }
  else if (cal_195dc + 0x100 < iStack_40) {
   DAT_03ff4fa0 = cal_195ec;
   DAT_03ff4fa8 = cal_195f8;
   DAT_03ff4f98 = cal_195e0;
   DAT_03ff4fb0 = cal_19604;
  }
  else {
   iVar4 = iStack_40 - cal_195dc;
   iVar9 = mul_shift(DAT_03ff4f9c,iVar4,8);
   DAT_03ff4fa0 = cal_195f0 + iVar9;
   iVar9 = mul_shift(DAT_03ff4fa4,iVar4,8);
   DAT_03ff4fa8 = cal_195fc + iVar9;
   iVar9 = mul_shift(DAT_03ff4f94,iVar4,8);
   DAT_03ff4f98 = cal_195e4 + iVar9;
   iVar9 = mul_shift(DAT_03ff4fac,iVar4,8);
   DAT_03ff4fb0 = cal_19608 + iVar9;
  }
 }
 if (DAT_03ff4cbe == '\0') {
  local_2f = 0;
  local_2e = 0;
  local_2d = 0;
  bVar20 = DAT_03ff535a & 0xf;
  iStack_34 = DAT_03ff52c4;
  critical_enter_inf(5);
  local_2d = DAT_03ff4c66;
  local_2e = DAT_03ff4c67;
  local_2f = DAT_03ff4c68;
  critical_exit_inf();
  if ((((local_2d != '\0') && (local_2e != '\0')) && (local_2f != '\0')) && (bVar20 != 0)) {
   DAT_03ff4cc8 = DAT_03ff9006;
   DAT_03ff4cc6 = DAT_03ff9004;
   DAT_03ff4cc1 = DAT_03ff9002;
   DAT_03ff4cb0 = DAT_03ff9000;
   DAT_03ff4cb2 = DAT_03ff9001;
   DAT_03ff52f0 = DAT_03ff9006;
   DAT_03ff4cbe = '\x01';
  }
 }
 else if (DAT_03ff4cbe == '\x01') {
  local_2f = 0;
  local_2e = 0;
  local_2d = 0;
  iStack_34 = 0;
  if ((DAT_03ff4d15 & 2) == 0) {
   pbVar12 = &DAT_03ff4e97;
   bVar20 = 0;
   iVar9 = 0;
   do {
    bVar18 = *pbVar12;
    pbVar13 = pbVar12 + 1;
    pbVar12 = pbVar12 + 2;
    bVar20 = bVar20 | bVar18 | *pbVar13;
    iVar9 = iVar9 + 2;
   } while (iVar9 < 0xe);
   DAT_03ff4cdc = bVar20;
   if (cal_18700 == 0) {
    bStack_38 = rx_115_mode_used;
    torque_command_q8 = mul_shift((int)rx_115_torque_request,cal_cNm_to_q8_a,0x18);
    local_39 = DAT_03ff5225;
    local_37 = DAT_03ff521f;
    local_35 = DAT_03ff521e;
    DAT_03ff4ccc = 0;
    DAT_03ff4cc2 = 0;
    uStack_3a = 0;
    if (DAT_03ff521e == '\0') {
     uVar8 = 0;
    }
    else if ((DAT_03ff5225 & 2) == 2) {
     uVar8 = 2;
    }
    else if ((DAT_03ff5225 & 1) == 1) {
     uVar8 = 3;
    }
    else {
     uVar8 = 1;
    }
    if (3 < uVar8) {
     uVar8 = 3;
    }
    iVar9 = (short)uVar8 * 6;
    DAT_03ff4cb9 = *(undefined1 *)(iVar9 + 0x18e0f);
    DAT_03ff4cb5 = *(char *)(iVar9 + 0x18e10);
    DAT_03ff4cbb = *(char *)(iVar9 + 0x18e11);
    DAT_03ff4cb3 = *(char *)(iVar9 + 0x18e12);
    DAT_03ff4cb8 = *(char *)(iVar9 + 0x18e13);
   }
   else {
    bVar1 = true;
    torque_command_q8 = DAT_03ff4ed4;
    DAT_03ff4ccc = DAT_03ff4ed0;
    uVar8 = 0;
    DAT_03ff4cc2 = (short)DAT_03ff4ec4;
    do {
     if ((&DAT_00018dd2)[(short)uVar8 * 6] == DAT_03ff4eac) {
      bVar1 = false;
     }
     uVar8 = uVar8 + 1 & 0xff;
    } while ((uVar8 < 10) && (bVar1));
    if (bVar1) {
     uVar8 = 0;
    }
    else {
     uVar8 = uVar8 - 1 & 0xff;
    }
    if (9 < uVar8) {
     uVar8 = 9;
    }
    iVar9 = (short)uVar8 * 6;
    DAT_03ff4cb9 = (&DAT_00018dd3)[iVar9];
    DAT_03ff4cb5 = (&DAT_00018dd4)[iVar9];
    DAT_03ff4cbb = (&DAT_00018dd5)[iVar9];
    DAT_03ff4cb3 = (&DAT_00018dd6)[iVar9];
    DAT_03ff4cb8 = *(char *)(iVar9 + 0x18dd7);
   }
   if (DAT_03ff4cbd == '\0') {
    if (bVar20 == 0) {
     set_drive_request(DAT_03ff4cb3,DAT_03ff4cb9,torque_command_q8,DAT_03ff4ccc,
              (int)DAT_03ff4cc2,(int)DAT_03ff4cb5,(int)DAT_03ff4cbb,
              (int)DAT_03ff4cb8);
     if (DAT_03ff4cb3 == '\x01') {
      DAT_03ff4cbd = '\x01';
     }
    }
    else {
     set_drive_request(0,0,0,0,0,0,0,0);
     DAT_03ff4cbd = '\x14';
    }
   }
   else if (DAT_03ff4cbd == '\x01') {
    if (bVar20 == 0) {
     set_drive_request(DAT_03ff4cb3,DAT_03ff4cb9,torque_command_q8,DAT_03ff4ccc,
              (int)DAT_03ff4cc2,(int)DAT_03ff4cb5,(int)DAT_03ff4cbb,
              (int)DAT_03ff4cb8);
     if (DAT_03ff4cb3 == '\x01') {
      if (DAT_03ff4cb8 != '\0') {
       DAT_03ff4cbd = '\x10';
      }
     }
     else {
      DAT_03ff4cbd = '\0';
     }
    }
    else {
     set_drive_request(0,0,0,0,0,0,0,0);
     DAT_03ff4cbd = '\x14';
    }
   }
   else if (DAT_03ff4cbd == '\x10') {
    if (bVar20 == 0) {
     set_drive_request(DAT_03ff4cb3,DAT_03ff4cb9,torque_command_q8,DAT_03ff4ccc,
              (int)DAT_03ff4cc2,(int)DAT_03ff4cb5,(int)DAT_03ff4cbb,
              (int)DAT_03ff4cb8);
     if (DAT_03ff4cb3 == '\x01') {
      if (DAT_03ff52df == '\x01') {
       cVar16 = '\x01';
      }
      else if (DAT_03ff52df == '\b') {
       cVar16 = '\0';
      }
      else if (((DAT_03ff52df == '\x10') || (DAT_03ff52df == ' ')) ||
          (DAT_03ff52df == '1')) {
       cVar16 = '\x02';
      }
      else if (DAT_03ff52df == 'Q') {
       cVar16 = '\x03';
      }
      else {
       cVar16 = (DAT_03ff52dd == '\0') * '\x02' + '\x02';
      }
      if ((cVar16 != '\x02') && (DAT_03ff4cb8 == '\0')) {
       DAT_03ff4cbd = '\x01';
      }
     }
     else {
      DAT_03ff4cbd = '\0';
     }
    }
    else {
     set_drive_request(0,0,0,0,0,0,0,0);
     DAT_03ff4cbd = '\x14';
    }
   }
   else if (DAT_03ff4cbd == '\x14') {
    if ((((bVar20 == 0) && (torque_command_q8 == 0)) && (DAT_03ff4ccc == 0)) &&
      (DAT_03ff4cb3 == '\0')) {
     DAT_03ff4cbd = '\0';
    }
   }
   else {
    set_drive_request(0,0,0,0,0,0,0,0);
    DAT_03ff4cbd = '\0';
   }
  }
  else {
   set_drive_request(0,0,0,0,0,0,0,0);
   DAT_03ff4cbd = '\0';
   DAT_03ff4cbe = '\b';
  }
 }
 else if (DAT_03ff4cbe == '\b') {
  iStack_34 = 0;
  local_2d = 0;
  local_2e = 0;
  local_2f = 0;
  iVar9 = FUN_0004ec78();
  if (iVar9 != 0) {
   DAT_03ff5293 = '\x01';
   set_drive_request(2,0,0,0,0,0,0,0);
   DAT_03ff4cbe = '\x18';
  }
 }
 else if (DAT_03ff4cbe != '\x18') {
  DAT_03ff4cbe = '\0';
 }
 DAT_03ff5408 = DAT_03ff5408 + 1;
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
const int8_t cal_18700 = 0; /* 0x18700 */
const int8_t cal_18701 = 1; /* 0x18701 */
const int32_t cal_cNm_to_q8_a = 42949673; /* 0x18d30 [verified] 2^32/100: (x * this) >> 24 turns 0.01 Nm into Nm * 256 */
const int32_t cal_18d88 = 236800; /* 0x18d88 */
const uint8_t cal_18d8c = 16; /* 0x18d8c */
const int16_t cal_18d8e = 50; /* 0x18d8e */
const uint16_t cal_18d90 = 32768; /* 0x18d90 */
const uint16_t cal_18d92 = 192; /* 0x18d92 */
const uint16_t cal_18d94 = 34079; /* 0x18d94 */
const uint16_t cal_18d96 = 31457; /* 0x18d96 */
const uint8_t cal_18d98 = 2; /* 0x18d98 */
const uint8_t cal_18d99 = 5; /* 0x18d99 */
const uint8_t cal_18d9a = 8; /* 0x18d9a */
const uint8_t cal_18d9b = 3; /* 0x18d9b */
const int32_t cal_18da0 = 25600; /* 0x18da0 */
const uint8_t cal_18da4 = 0; /* 0x18da4 */
const uint8_t cal_18da5 = 3; /* 0x18da5 */
const int16_t cal_18da6 = 50; /* 0x18da6 */
const uint16_t cal_18da8 = 10; /* 0x18da8 */
const uint16_t cal_18dac = 1; /* 0x18dac */
const int32_t cal_18db0 = 128000; /* 0x18db0 */
const int32_t cal_18db4 = 12800; /* 0x18db4 */
const int16_t cal_18db8 = 50; /* 0x18db8 */
const int16_t cal_18dba = 50; /* 0x18dba */
const uint16_t cal_18dbc = 62259; /* 0x18dbc */
const uint16_t cal_18dbe = 1966; /* 0x18dbe */
const uint8_t cal_18e26 = 1; /* 0x18e26 */
const uint8_t cal_18e27 = 0; /* 0x18e27 */
const uint8_t cal_195d8 = 3; /* 0x195d8 */
const int8_t cal_195d9 = 1; /* 0x195d9 */
const int32_t cal_195dc = 2560000; /* 0x195dc */
const int32_t cal_195e0 = 49959; /* 0x195e0 */
const int32_t cal_195e4 = 49959; /* 0x195e4 */
const int32_t cal_195e8 = 149877; /* 0x195e8 */
const int32_t cal_195ec = 1668032; /* 0x195ec */
const int32_t cal_195f0 = 1668032; /* 0x195f0 */
const int32_t cal_195f4 = 5004146; /* 0x195f4 */
const int32_t cal_195f8 = 3010414; /* 0x195f8 */
const int32_t cal_195fc = 3010414; /* 0x195fc */
const int32_t cal_19600 = 9031242; /* 0x19600 */
const int32_t cal_19604 = 1118369; /* 0x19604 */
const int32_t cal_19608 = 1118369; /* 0x19608 */
const int32_t cal_1960c = 3355443; /* 0x1960c */
const int16_t cal_1a1e4 = 5; /* 0x1a1e4 */
const int16_t cal_1a1e6 = 14080; /* 0x1a1e6 */
const int16_t cal_hv_present_threshold_inf = 14080; /* 0x1a1e8 [inferred] V * 256 = 55 V, precharge or enable condition */
const int32_t cal_1a1ec = 1740800; /* 0x1a1ec */
const int32_t cal_1a1f0 = 1715200; /* 0x1a1f0 */
const uint8_t cal_1a27c = 3; /* 0x1a27c */
const int16_t cal_1a280 = 300; /* 0x1a280 */
const int16_t cal_1a282 = 300; /* 0x1a282 */
const int16_t cal_1a284 = 15; /* 0x1a284 */
const int16_t cal_1a2ca = 50; /* 0x1a2ca */
const int16_t cal_1a2cc = 50; /* 0x1a2cc */
const uint16_t cal_1a2d0 = 16515; /* 0x1a2d0 */
const uint8_t cal_1a2d2 = 3; /* 0x1a2d2 */
const int16_t cal_1a2d4 = 200; /* 0x1a2d4 */
const int16_t cal_1a2d6 = 200; /* 0x1a2d6 */
const int32_t cal_1a2d8 = 153600; /* 0x1a2d8 */
const int32_t cal_1a2dc = 128000; /* 0x1a2dc */
const uint8_t cal_1a2f4 = 2; /* 0x1a2f4 */
const int16_t cal_1a2f6 = 60; /* 0x1a2f6 */
const int16_t cal_1a2f8 = 80; /* 0x1a2f8 */
const int16_t cal_1a2fa = 50; /* 0x1a2fa */
const int16_t cal_1a2fc = 100; /* 0x1a2fc */
const uint16_t cal_1a2fe = 4500; /* 0x1a2fe */

/* ===== GLOBALS USED ===== */
extern int torque_command_q8; /* 0x3ff4cd4 [verified] Nm * 256, from 0x115 */
extern byte drive_mode_request_inf; /* 0x3ff5080 [inferred] 0 or 0x12 forces torque to 0 */
extern int torque_request_q8; /* 0x3ff5088 [verified] Nm * 256 */
extern int torque_actual_q8; /* 0x3ff5098 [verified] Nm * 256: filtered request, sent as 0x141 bytes 4-5. This is a model value, not a measurement */
extern byte control_method; /* 0x3ff5140 [verified] 0x21 = Id/Iq tables; 0x23 and 0x24 = other current control */
extern byte rx_17D_status; /* 0x3ff5175 [verified] */
extern byte rx_115_mode_used; /* 0x3ff5224 [verified] */
extern short rx_115_torque_request; /* 0x3ff5226 [verified] 0.01 Nm (0x115 bytes 1-2 are 0.02 Nm) */
extern int motor_speed_signed_q8_inf; /* 0x3ff52cc [inferred] rpm * 256 */
extern int hv_voltage_inverse; /* 0x3ff53f0 [verified] 0x40000000 / (hv_voltage_q8 / 4) */
extern int hv_voltage_q8; /* 0x3ff53f4 [verified] V * 256 */
extern undefined _DAT_03ff4df0;

/* ===== OTHER FUNCTIONS CALLED ===== */
void FUN_00048250(undefined1 param_1);
void critical_exit_inf(void);
void critical_enter_inf(undefined1 param_1);
void get_supply_voltages_inf(undefined2 *param_1,undefined2 *param_2);
void FUN_0004a084(void);
undefined1 FUN_0004a0f8(undefined2 *param_1);
void FUN_0004a108(undefined2 *param_1,undefined2 *param_2);
int FUN_0004a11c(void);
void FUN_0004a124(undefined1 param_1);
int FUN_0004a134(void);
void FUN_0004a300(undefined2 *param_1,undefined2 *param_2,undefined2 *param_3);
int FUN_0004a36c(void);
int FUN_0004a374(void);
int FUN_0004c394(int param_1,int param_2);
int FUN_0004ec78(void);
void set_drive_request(char param_1,byte param_2,int param_3,undefined4 param_4,undefined2 param_5,byte param_6,undefined1 param_7,undefined1 param_8);
void drive_mode_task(void);
undefined4 mul_shift_round(int param_1,int param_2,uint param_3);
int mul_shift(int param_1,int param_2,uint param_3);
