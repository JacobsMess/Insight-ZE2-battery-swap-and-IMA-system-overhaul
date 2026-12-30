/* CVT_2_torque_ceiling. From 37806-RBJ-3150. Self-contained part: functions first, then the calibration values and globals they use.
   Included: torque_arbitration_inf */

/* ===== FUNCTIONS ===== */
/* ---- torque_arbitration_inf at 0x30c54, called by: can_tx_builders_and_rx_179 */
/* [inferred] large routine that includes the 0x13D ceiling choice */

void torque_arbitration_inf(void)

{
 undefined1 uVar1;
 bool bVar2;
 short sVar3;
 byte bVar4;
 ushort uVar7;
 int iVar5;
 undefined1 uVar8;
 int iVar6;
 char cVar9;
 int iVar10;
 uint uVar11;
 undefined1 *puVar12;
 byte *pbVar13;
 short *psVar14;
 char *pcVar15;
 int local_408;
 undefined1 *local_30;
 undefined1 *puStack_2c;
 
 FUN_00050898();
 FUN_0004df80();
 FUN_00039fbe();
 FUN_0004de10();
 FUN_00058bf6();
 FUN_0004f3ca();
 FUN_00057e86();
 FUN_0004a8ca();
 FUN_000493f2();
 FUN_00049330();
 FUN_0005c37c();
 FUN_00047762();
 FUN_0005c68c();
 FUN_000466b2();
 FUN_0004d5ba();
 FUN_000306e4();
 if (cal_16c8a != 0) {
  if (cal_16cde == 0) {
   if (DAT_ffff8aa7 != '\0') goto LAB_00030cf0;
  }
  else if (DAT_ffff8aa9 != '\0') {
LAB_00030cf0:
   DAT_ffff8c78 = 0;
   goto LAB_00030cf8;
  }
  DAT_ffff8c78 = 1;
 }
LAB_00030cf8:
 if (DAT_ffff9144 != '\0') {
  FUN_0004f11a();
  if (cal_16c89 == 0) {
   if (((DAT_ffff8a62 < cal_169f0) ||
     ((DAT_ffff92d1 != '\0' || range_flag_13D_b5_inf == 0 && DAT_ffff90c2 == '\0') ||
      DAT_ffff8e0d != '\0')) ||
     ((DAT_ffff8aaf == 0 && ((int)cal_0c0d4 <= 0xff - DAT_ffffb6d8)))) {
    DAT_ffff8c8a = '\0';
    DAT_ffff8c8b = '\0';
LAB_00030dca:
    FUN_0002eb38();
   }
   else if (DAT_ffff8acf == '\0') {
    if (DAT_ffff8c8a < '\x7f') {
     DAT_ffff8c8a = DAT_ffff8c8a + '\x01';
    }
    if ('\x16' < DAT_ffff8c8a) {
     DAT_ffff8c8b = '\0';
LAB_00030dc0:
     DAT_ffff8c8a = '\x01';
     goto LAB_00030dca;
    }
   }
   else if (DAT_ffff8c86 == '\0') {
    FUN_0004f028();
    DAT_ffff8c8b = '\x01';
    DAT_ffff8c8a = '\x01';
   }
   else {
    if (DAT_ffff8c8b < '\x7f') {
     DAT_ffff8c8b = DAT_ffff8c8b + '\x01';
    }
    if (DAT_ffff8c8a < '\x7f') {
     DAT_ffff8c8a = DAT_ffff8c8a + '\x01';
    }
    if ('\x16' < DAT_ffff8c8a) {
     DAT_ffff8c8b = '\x01';
     goto LAB_00030dc0;
    }
   }
   DAT_ffff8c86 = DAT_ffff8acf;
  }
  else {
   FUN_0002eb4a();
  }
 }
 motor_torque_unit_convert();
 FUN_00039e78();
 FUN_0003844c();
 FUN_00037ed6();
 FUN_00051cea();
 FUN_0003ffb4();
 FUN_0005c630();
 FUN_0004fab4();
 FUN_00037daa();
 FUN_00048606();
 FUN_00057cde();
 FUN_00038984();
 FUN_0003940e();
 FUN_00042184();
 if (DAT_ffff8c94 == '\0') {
  uVar7 = cal_0c224;
 }
 else {
  uVar7 = cal_0c226;
 }
 DAT_ffff8c94 = uVar7 <= (ushort)engine_speed_inf;
 if ((((DAT_ffff8df9 != '\0') || (DAT_ffff8a62 < (short)(ushort)(byte)cal_0c218)) ||
   ((byte)cal_0c21a <= DAT_ffff9110)) || (!(bool)DAT_ffff8c94)) {
  DAT_ffffb420 = (ushort)(byte)cal_0c219;
 }
 else if (DAT_ffffb420 == 0) {
  DAT_ffff8c93 = 1;
 }
 iVar5 = lookup_1d(&map1d_0c238,(int)DAT_ffff8a62);
 DAT_ffff817e = (undefined2)iVar5;
 FUN_000389ea();
 if (DAT_ffff8d4a == '\0') {
  if ((DAT_ffff90c0 & DAT_ffff8aaf) == 0) {
   if (DAT_ffff8db0 == '\0') {
    if (DAT_ffff8db1 == '\0') {
     if (DAT_ffff8db2 == '\0') {
      if (DAT_ffff8db3 == '\0') {
       if (DAT_ffff8db4 == '\0') {
        if (DAT_ffff8db5 == '\0') {
         DAT_ffff8cd3 = cal_0cb4c;
        }
        else {
         DAT_ffff8cd3 = cal_0cb4b;
        }
       }
       else {
        DAT_ffff8cd3 = cal_0cb4a;
       }
      }
      else {
       DAT_ffff8cd3 = cal_0cb49;
      }
     }
     else {
      DAT_ffff8cd3 = cal_0cb48;
     }
    }
    else {
     DAT_ffff8cd3 = cal_0cb47;
    }
   }
   else {
    DAT_ffff8cd3 = cal_0cb46;
   }
  }
  else {
   DAT_ffff8cd3 = cal_0cb4e;
  }
 }
 else {
  DAT_ffff8cd3 = cal_0cb4d;
 }
 FUN_00055c0e();
 FUN_00055bf2();
 FUN_0003c064();
 pressure_gain_select_inf();
 iVar5 = mul_div_s32((int)DAT_ffff8246 * (uint)(byte)cal_0dfe6,(uint)(ushort)torque_gain_q14 * 0x19
           ,0x40000000);
 iVar5 = sat_s16(iVar5);
 DAT_ffff823e = (undefined2)iVar5;
 FUN_0004362a();
 FUN_000435f4();
 FUN_0003f95c();
 FUN_0005a610();
 FUN_000398a6();
 FUN_00038cde();
 motor_torque_select();
 FUN_00047354();
 FUN_00044e3a();
 FUN_0005a08e();
 FUN_0005b9de();
 FUN_0004f8b4();
 FUN_000384ec();
 FUN_0003864c();
 FUN_000442ae();
 FUN_0003a0e2();
 FUN_0003d8c0();
 FUN_0003cbe0();
 FUN_000579ba();
 FUN_00039c9e();
 FUN_0005c674();
 FUN_0005bcdc();
 FUN_0003f9a8();
 FUN_00039ba2();
 FUN_0003ab84();
 FUN_0003aab8();
 if (DAT_ffff8f0a == '\0' && DAT_ffff8f0b == '\0') {
  if (DAT_ffffb44a == 0) {
   DAT_ffffb44a = cal_0e682;
   iVar5 = min_s((uint)DAT_ffff8d45,5);
   uVar7 = DAT_ffff8a6a;
   if (DAT_ffff8d44 == '\0') {
    DAT_ffff826e = 0;
   }
   else {
    iVar10 = sat_s16((uint)DAT_ffff8a6a - (uint)*(ushort *)(&DAT_ffff7c60 + iVar5 * 2));
    DAT_ffff826e = (undefined2)iVar10;
   }
   local_408 = iVar5 + 1;
   *(ushort *)(&DAT_ffff7c60 + iVar5 * 2) = uVar7;
   if (local_408 == cal_0e680) {
    local_408 = 0;
    DAT_ffff8d44 = '\x01';
   }
   DAT_ffff8d45 = (byte)local_408;
  }
 }
 else {
  DAT_ffffb44a = 0;
  DAT_ffff826e = 0;
  DAT_ffff8d45 = 0;
  DAT_ffff8d44 = '\0';
 }
 FUN_0003b354();
 FUN_0003935c();
 FUN_000439a8();
 FUN_000509b0();
 FUN_0004a37e();
 FUN_00045b94();
 FUN_0004c4cc();
 if (cal_186ca == 1) {
  FUN_00042edc();
  goto LAB_0003452e;
 }
 if (cal_186ca == 0) {
  FUN_00040ada();
  FUN_00041b08();
  FUN_00052f6e();
  FUN_00059bae();
  FUN_000542c6();
  FUN_000359ee();
  FUN_000428e0();
  FUN_00051042();
  FUN_0003d972();
  FUN_0004aef6();
  if (DAT_ffff90e7 == '\0' && DAT_ffff8c87 != '\0') {
   if (DAT_ffff8eb5 == '\0') {
    if (DAT_ffff8d8c == '\0') {
     uVar11 = (uint)DAT_ffff9085;
    }
    else {
     uVar11 = (uint)DAT_ffff8c6b;
    }
   }
   else if (cal_16cd5 == 0 && DAT_ffff92f6 != 0) {
    uVar11 = (int)DAT_ffff92ee + 0x10;
   }
   else {
    uVar11 = (int)DAT_ffff92ee + 0x20;
   }
   iVar5 = clamp_0_127(uVar11);
   DAT_ffff8cce = (undefined1)iVar5;
  }
  else {
   DAT_ffff8cce = 0x7f;
  }
  FUN_00044bda();
  if ((DAT_ffff8daf & DAT_ffff90e7 == '\0') == 0) {
   DAT_ffff8c7e = '\0';
LAB_0003140c:
   cVar9 = '\0';
   DAT_ffff8c82 = '\0';
  }
  else {
   if (DAT_ffff8af0 == '\0') {
    cVar9 = DAT_ffff8aef != '\0';
   }
   else {
    cVar9 = '\x03';
    if (DAT_ffff8aef == '\0') {
     cVar9 = '\x02';
    }
   }
   DAT_ffff8c7e = cVar9;
   if (DAT_ffff8eb5 == '\0') {
    DAT_ffff8c82 = '\0';
   }
   else {
    if ((DAT_ffff92f6 & cal_16cd5 == 0) == 0) goto LAB_0003140c;
    if (cVar9 == '\x01') {
LAB_0003138a:
     DAT_ffff8c7f = '\x01';
    }
    else {
     if (DAT_ffff92ee < cal_0c084) {
      iVar5 = lookup_1d(&map1d_0c0b0,(int)DAT_ffff8a62);
      DAT_ffff816a = (short)iVar5;
      if (DAT_ffff816a < DAT_ffff8a64) goto LAB_0003138a;
     }
     DAT_ffff8c7f = '\0';
    }
    if (DAT_ffff8c7e == '\x02') {
LAB_000313b8:
     DAT_ffff8c80 = '\x01';
    }
    else {
     if (DAT_ffff92ee < cal_0c085) {
      iVar5 = lookup_1d(&map1d_0c0bc,(int)DAT_ffff8a62);
      DAT_ffff816c = (short)iVar5;
      if (DAT_ffff816c < DAT_ffff8a64) goto LAB_000313b8;
     }
     DAT_ffff8c80 = '\0';
    }
    if (DAT_ffff8c7e == '\x03') {
LAB_000313e0:
     DAT_ffff8c81 = true;
    }
    else {
     if (DAT_ffff92ee < cal_0c086) {
      iVar5 = lookup_1d(&map1d_0c0c8,(int)DAT_ffff8a62);
      DAT_ffff816e = (short)iVar5;
      if (DAT_ffff816e < DAT_ffff8a64) goto LAB_000313e0;
     }
     DAT_ffff8c81 = false;
    }
    if ((bool)DAT_ffff8c81) {
     cVar9 = '\x03';
    }
    else if (DAT_ffff8c80 == '\0') {
     cVar9 = '\0';
     if (DAT_ffff8c7f != '\0') {
      cVar9 = '\x01';
     }
    }
    else {
     cVar9 = '\x02';
    }
    DAT_ffff8c82 = cVar9;
   }
  }
  DAT_ffff8c7d = cVar9;
  FUN_000385dc();
  FUN_00059256();
  bVar2 = DAT_ffff8728 <= DAT_ffff873c;
  if (bVar2) {
   uVar11 = (uint)cal_0e67e;
   DAT_ffff8268 = cal_0e67e;
  }
  else {
   uVar11 = max_s((uint)DAT_ffff873c - (uint)DAT_ffff8864,(uint)(ushort)cal_0e67c);
   DAT_ffff8268 = (short)uVar11;
  }
  DAT_ffff8d3f = !bVar2;
  iVar5 = mul_div_s32((uVar11 & 0xffff) * 0x31,0x100000,(uint)DAT_ffff8834 * 0x19);
  uVar11 = (uint)(byte)cal_0e67a;
  if (uVar11 == 0) {
   uVar11 = 1;
  }
  iVar5 = sat_s16(iVar5 / (int)uVar11);
  DAT_ffff8266 = (undefined2)iVar5;
  FUN_0005a6f0();
  FUN_0005b856();
  FUN_0005b144();
  FUN_0005360a();
  FUN_0005736a();
  FUN_0005847e();
  if (DAT_ffff9136 == '\0') {
   DAT_ffff8c77 = DAT_ffff8c76;
   if (DAT_ffff935a == '\0') {
    if (((DAT_ffff934f == '\0' && DAT_ffff935e == '\0') && DAT_ffff935b == '\0') &&
      DAT_ffff92d0 == '\0') {
     if (DAT_ffff92f1 != '\0') {
      DAT_ffff8c76 = 7;
      DAT_ffff813e = DAT_ffff8962;
      goto LAB_00031642;
     }
     if (DAT_ffff8d61 == '\0') {
      DAT_ffff8c76 = 0;
      DAT_ffff813e = rx_12F_total_demand;
      goto LAB_000315e8;
     }
     DAT_ffff8c76 = 1;
     iVar5 = sat_s16((DAT_ffff8296 * 0x31) / 0x14);
     DAT_ffff813e = (short)iVar5;
    }
    else {
     iVar5 = min_s((int)DAT_ffff89de,(int)DAT_ffff8916);
     iVar5 = min_s(iVar5,(int)DAT_ffff8a0e);
     iVar5 = min_s(iVar5,(int)DAT_ffff89fc);
     if (iVar5 < DAT_ffff89de) {
      if (iVar5 < DAT_ffff89fc) {
       if (iVar5 < DAT_ffff8a0e) {
        DAT_ffff8c76 = 3;
        DAT_ffff813e = DAT_ffff8916;
        goto LAB_00031642;
       }
       DAT_ffff8c76 = 6;
       DAT_ffff813e = DAT_ffff8a0e;
      }
      else {
       DAT_ffff8c76 = 8;
       DAT_ffff813e = DAT_ffff89fc;
      }
     }
     else {
      DAT_ffff8c76 = 5;
      DAT_ffff813e = DAT_ffff89de;
     }
    }
    DAT_ffff8c75 = 1;
   }
   else {
    iVar5 = min_s((int)DAT_ffff89f6,(int)DAT_ffff8916);
    if ((DAT_ffff934f == '\0') || ((int)DAT_ffff89f6 <= (int)DAT_ffff89de)) {
     if (DAT_ffff92d0 != '\0') goto LAB_00031638;
     DAT_ffff8c76 = 2;
     DAT_ffff813e = DAT_ffff89f6;
    }
    else if ((DAT_ffff92d0 == '\0') || (DAT_ffff89de < iVar5)) {
     DAT_ffff8c76 = 5;
     DAT_ffff813e = DAT_ffff89de;
    }
    else {
LAB_00031638:
     DAT_ffff8c76 = 4;
     iVar5 = sat_s16(iVar5);
     DAT_ffff813e = (short)iVar5;
    }
LAB_00031642:
    DAT_ffff8c75 = 0;
   }
   DAT_ffff8c74 = 1;
  }
  else {
   DAT_ffff8c76 = 0xff;
   DAT_ffff813e = 0;
LAB_000315e8:
   DAT_ffff8c74 = 0;
   DAT_ffff8c75 = 0;
  }
          /* [verified] 0x13D B5B6 ceiling: 8750 or 5250 */
  if (reverse_state_inf == 0) {
   torque_ceiling_tx = cal_torque_ceiling_normal;
  }
  else {
   torque_ceiling_tx = cal_torque_ceiling_reverse;
  }
  if ((cal_16c85 != 0) && (cal_16c85 != 0)) {
   FUN_00038692();
   FUN_0003c402();
   FUN_000386e0();
  }
 }
 else {
  FUN_000433aa();
 }
 if (DAT_ffffb396 != '\0') {
  FUN_0004565a();
  DAT_ffff8c91 = DAT_ffff8c90;
  if (DAT_ffff9391 == '\0') {
   DAT_ffff8c90 = 0;
  }
  else if (DAT_ffff8c90 <= (byte)cal_0c204) {
   if ((DAT_ffff8b61 == '\0' && DAT_ffff8ca7 == '\0') && motor_torque_fallback_c == 0) {
    if (range_flag_13D_b5_inf == 0 || DAT_ffff8aaf == 0) {
LAB_0003180e:
     DAT_ffff8c90 = 1;
    }
    else if ((((DAT_ffff8aa4 == '\0') || ((short)(ushort)(byte)cal_0c205 < DAT_ffff8a62)) &&
         (DAT_ffff8c90 != 0)) && (DAT_ffff8c90 != 1)) {
     if (DAT_ffff8c90 == 0x10) {
      if (DAT_ffff8ff5 == '\0') goto LAB_0003180a;
LAB_000317c2:
      DAT_ffff8c90 = 0x11;
     }
     else if (DAT_ffff8c90 == 0x11) {
      if ((DAT_ffff8ffa == '\0') && (DAT_ffff8ff7 == '\0')) goto LAB_000317c2;
LAB_000317ce:
      DAT_ffff8c90 = 0x20;
     }
     else if (DAT_ffff8c90 == 0x20) {
      if (DAT_ffff8ffd == '\0') goto LAB_000317ce;
LAB_000317e0:
      DAT_ffff8c90 = 0x21;
     }
     else if (DAT_ffff8c90 == 0x21) {
      if (DAT_ffff8ffc == '\0') goto LAB_000317e0;
      DAT_ffffb41e = cal_0c206;
LAB_000317ee:
      DAT_ffff8c90 = 0x22;
     }
     else if (DAT_ffff8c90 == 0x22) {
      if (DAT_ffffb41e != 0) goto LAB_000317ee;
      DAT_ffff8c90 = 0x30;
     }
    }
    else {
     if ((DAT_ffff8ffb == '\0' & DAT_ffff8df9 == '\0' & DAT_ffff8ff9) == 0) goto LAB_0003180e;
LAB_0003180a:
     DAT_ffff8c90 = 0x10;
    }
   }
   else {
    DAT_ffff8c90 = 0xff;
   }
  }
  FUN_00045808();
  FUN_000459e8();
  FUN_00045730();
 }
 thunk_FUN_00043a54();
 FUN_0005097a();
 FUN_00054c12();
 FUN_00046dfa();
 FUN_0003fd32();
 FUN_00054f58();
 FUN_00049588();
 if (DAT_ffff8f32 == '\0') {
  DAT_ffff8cd4 = 0;
 }
 else if (DAT_ffff8f33 == '\0') {
  DAT_ffff8cd4 = 1;
 }
 else if (DAT_ffff8f34 == '\0') {
  DAT_ffff8cd4 = 2;
 }
 else if (DAT_ffff8f35 == '\0') {
  DAT_ffff8cd4 = 3;
 }
 else if (DAT_ffff8f36 == '\0') {
  DAT_ffff8cd4 = 4;
 }
 else if (DAT_ffff8f37 == '\0') {
  DAT_ffff8cd4 = 5;
 }
 else if (DAT_ffff8f38 == '\0') {
  DAT_ffff8cd4 = 6;
 }
 else if (DAT_ffff8f39 == '\0') {
  DAT_ffff8cd4 = 7;
 }
 else if (DAT_ffff8f3a == '\0') {
  DAT_ffff8cd4 = 8;
 }
 else if (DAT_ffff8f3b == '\0') {
  DAT_ffff8cd4 = 9;
 }
 else if (DAT_ffff8f3c == '\0') {
  DAT_ffff8cd4 = 10;
 }
 else if (DAT_ffff8f3d == '\0') {
  DAT_ffff8cd4 = 0xb;
 }
 else if (DAT_ffff8f3e == '\0') {
  DAT_ffff8cd4 = 0xc;
 }
 else if (DAT_ffff8f3f == '\0') {
  DAT_ffff8cd4 = 0xd;
 }
 else {
  DAT_ffff8cd4 = 0xf;
  if (DAT_ffff8f40 == '\0') {
   DAT_ffff8cd4 = 0xe;
  }
 }
 iVar5 = (int)DAT_ffff8426;
 if (iVar5 < 0) {
  iVar5 = iVar5 + 0x7f;
 }
 iVar5 = sat_s8(iVar5 >> 7);
 DAT_ffff8ccc = (undefined1)iVar5;
 iVar5 = sat_s8((int)DAT_ffff8a64 / 0x60);
 DAT_ffff8ccd = (char)iVar5;
 FUN_0004f13e();
 FUN_00050bc8();
 FUN_0004ecba();
 if (DAT_ffffdb56 != 0) {
  bVar2 = false;
  if (DAT_ffffdb50 == '\0') {
   DAT_ffff8d36 = 0;
  }
  else if (DAT_ffffdb51 == '\0') {
   DAT_ffff8d36 = 1;
  }
  else if (DAT_ffffdb52 == '\0') {
   DAT_ffff8d36 = 2;
  }
  else {
   bVar2 = true;
  }
  if (!bVar2) {
   DAT_ffff8d37 = DAT_ffff8d37 + 1;
   if ((DAT_ffff8d37 & 0x7f) == 0) {
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd915)[iVar5] = (&DAT_ffffd914)[iVar5];
    (&DAT_ffffdb31)[iVar5] = (&DAT_ffffdb30)[iVar5];
    (&DAT_ffffd8bb)[iVar5] = (&DAT_ffffd8ba)[iVar5];
    (&DAT_ffffdad7)[iVar5] = (&DAT_ffffdad6)[iVar5];
    (&DAT_ffffd9c9)[iVar5] = (&DAT_ffffd9c8)[iVar5];
    (&DAT_ffffd99c)[iVar5] = (&DAT_ffffd99b)[iVar5];
    (&DAT_ffffd96f)[iVar5] = (&DAT_ffffd96e)[iVar5];
    (&DAT_ffffda23)[iVar5] = (&DAT_ffffda22)[iVar5];
    (&DAT_ffffd9f6)[iVar5] = (&DAT_ffffd9f5)[iVar5];
    (&DAT_ffffdaaa)[iVar5] = (&DAT_ffffdaa9)[iVar5];
    (&DAT_ffffda50)[iVar5] = (&DAT_ffffda4f)[iVar5];
    (&DAT_ffffd942)[iVar5] = (&DAT_ffffd941)[iVar5];
    (&DAT_ffffdb04)[iVar5] = (&DAT_ffffdb03)[iVar5];
    (&DAT_ffffda7d)[iVar5] = (&DAT_ffffda7c)[iVar5];
    (&DAT_ffffd8e8)[iVar5] = (&DAT_ffffd8e7)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd914)[iVar5] = (&DAT_ffffd913)[iVar5];
    (&DAT_ffffdb30)[iVar5] = (&DAT_ffffdb2f)[iVar5];
    (&DAT_ffffd8ba)[iVar5] = (&DAT_ffffd8b9)[iVar5];
    (&DAT_ffffdad6)[iVar5] = (&DAT_ffffdad5)[iVar5];
    (&DAT_ffffd9c8)[iVar5] = (&DAT_ffffd9c7)[iVar5];
    (&DAT_ffffd99b)[iVar5] = (&DAT_ffffd99a)[iVar5];
    (&DAT_ffffd96e)[iVar5] = (&DAT_ffffd96d)[iVar5];
    (&DAT_ffffda22)[iVar5] = (&DAT_ffffda21)[iVar5];
    (&DAT_ffffd9f5)[iVar5] = (&DAT_ffffd9f4)[iVar5];
    (&DAT_ffffdaa9)[iVar5] = (&DAT_ffffdaa8)[iVar5];
    (&DAT_ffffda4f)[iVar5] = (&DAT_ffffda4e)[iVar5];
    (&DAT_ffffd941)[iVar5] = (&DAT_ffffd940)[iVar5];
    (&DAT_ffffdb03)[iVar5] = (&DAT_ffffdb02)[iVar5];
    (&DAT_ffffda7c)[iVar5] = (&DAT_ffffda7b)[iVar5];
    (&DAT_ffffd8e7)[iVar5] = (&DAT_ffffd8e6)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd913)[iVar5] = (&DAT_ffffd912)[iVar5];
    (&DAT_ffffdb2f)[iVar5] = (&DAT_ffffdb2e)[iVar5];
    (&DAT_ffffd8b9)[iVar5] = (&DAT_ffffd8b8)[iVar5];
    (&DAT_ffffdad5)[iVar5] = (&DAT_ffffdad4)[iVar5];
    (&DAT_ffffd9c7)[iVar5] = (&DAT_ffffd9c6)[iVar5];
    (&DAT_ffffd99a)[iVar5] = (&DAT_ffffd999)[iVar5];
    (&DAT_ffffd96d)[iVar5] = (&DAT_ffffd96c)[iVar5];
    (&DAT_ffffda21)[iVar5] = (&DAT_ffffda20)[iVar5];
    (&DAT_ffffd9f4)[iVar5] = (&DAT_ffffd9f3)[iVar5];
    (&DAT_ffffdaa8)[iVar5] = (&DAT_ffffdaa7)[iVar5];
    (&DAT_ffffda4e)[iVar5] = (&DAT_ffffda4d)[iVar5];
    (&DAT_ffffd940)[iVar5] = (&DAT_ffffd93f)[iVar5];
    (&DAT_ffffdb02)[iVar5] = (&DAT_ffffdb01)[iVar5];
    (&DAT_ffffda7b)[iVar5] = (&DAT_ffffda7a)[iVar5];
    (&DAT_ffffd8e6)[iVar5] = (&DAT_ffffd8e5)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd912)[iVar5] = (&DAT_ffffd911)[iVar5];
    (&DAT_ffffdb2e)[iVar5] = (&DAT_ffffdb2d)[iVar5];
    (&DAT_ffffd8b8)[iVar5] = (&DAT_ffffd8b7)[iVar5];
    (&DAT_ffffdad4)[iVar5] = (&DAT_ffffdad3)[iVar5];
    (&DAT_ffffd9c6)[iVar5] = (&DAT_ffffd9c5)[iVar5];
    (&DAT_ffffd999)[iVar5] = (&DAT_ffffd998)[iVar5];
    (&DAT_ffffd96c)[iVar5] = (&DAT_ffffd96b)[iVar5];
    (&DAT_ffffda20)[iVar5] = (&DAT_ffffda1f)[iVar5];
    (&DAT_ffffd9f3)[iVar5] = (&DAT_ffffd9f2)[iVar5];
    (&DAT_ffffdaa7)[iVar5] = (&DAT_ffffdaa6)[iVar5];
    (&DAT_ffffda4d)[iVar5] = (&DAT_ffffda4c)[iVar5];
    (&DAT_ffffd93f)[iVar5] = (&DAT_ffffd93e)[iVar5];
    (&DAT_ffffdb01)[iVar5] = (&DAT_ffffdb00)[iVar5];
    (&DAT_ffffda7a)[iVar5] = (&DAT_ffffda79)[iVar5];
    (&DAT_ffffd8e5)[iVar5] = (&DAT_ffffd8e4)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd911)[iVar5] = (&DAT_ffffd910)[iVar5];
    (&DAT_ffffdb2d)[iVar5] = (&DAT_ffffdb2c)[iVar5];
    (&DAT_ffffd8b7)[iVar5] = (&DAT_ffffd8b6)[iVar5];
    (&DAT_ffffdad3)[iVar5] = (&DAT_ffffdad2)[iVar5];
    (&DAT_ffffd9c5)[iVar5] = (&DAT_ffffd9c4)[iVar5];
    (&DAT_ffffd998)[iVar5] = (&DAT_ffffd997)[iVar5];
    (&DAT_ffffd96b)[iVar5] = (&DAT_ffffd96a)[iVar5];
    (&DAT_ffffda1f)[iVar5] = (&DAT_ffffda1e)[iVar5];
    (&DAT_ffffd9f2)[iVar5] = (&DAT_ffffd9f1)[iVar5];
    (&DAT_ffffdaa6)[iVar5] = (&DAT_ffffdaa5)[iVar5];
    (&DAT_ffffda4c)[iVar5] = (&DAT_ffffda4b)[iVar5];
    (&DAT_ffffd93e)[iVar5] = (&DAT_ffffd93d)[iVar5];
    (&DAT_ffffdb00)[iVar5] = (&DAT_ffffdaff)[iVar5];
    (&DAT_ffffda79)[iVar5] = (&DAT_ffffda78)[iVar5];
    (&DAT_ffffd8e4)[iVar5] = (&DAT_ffffd8e3)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
    (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
    (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
    (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
    (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
    (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
    (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
    (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
    (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
    (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
    (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
    (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
    (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
    (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
    (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
    (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
    (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
    (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
    (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
    (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
    (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
    (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
    (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
    (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
    (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
    (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
    (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
    (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
    (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
    (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
    (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
    (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
    (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
    (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
    (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
    (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
    (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
    (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
    (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
    (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
    (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
    (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
    (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
    (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
    (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
    (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
    (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
    (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
    (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
    (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
    (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
    (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
    (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
    (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
    (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
    (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
   }
   else if ((DAT_ffff8d37 & 0x3f) == 0) {
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd912)[iVar5] = (&DAT_ffffd911)[iVar5];
    (&DAT_ffffdb2e)[iVar5] = (&DAT_ffffdb2d)[iVar5];
    (&DAT_ffffd8b8)[iVar5] = (&DAT_ffffd8b7)[iVar5];
    (&DAT_ffffdad4)[iVar5] = (&DAT_ffffdad3)[iVar5];
    (&DAT_ffffd9c6)[iVar5] = (&DAT_ffffd9c5)[iVar5];
    (&DAT_ffffd999)[iVar5] = (&DAT_ffffd998)[iVar5];
    (&DAT_ffffd96c)[iVar5] = (&DAT_ffffd96b)[iVar5];
    (&DAT_ffffda20)[iVar5] = (&DAT_ffffda1f)[iVar5];
    (&DAT_ffffd9f3)[iVar5] = (&DAT_ffffd9f2)[iVar5];
    (&DAT_ffffdaa7)[iVar5] = (&DAT_ffffdaa6)[iVar5];
    (&DAT_ffffda4d)[iVar5] = (&DAT_ffffda4c)[iVar5];
    (&DAT_ffffd93f)[iVar5] = (&DAT_ffffd93e)[iVar5];
    (&DAT_ffffdb01)[iVar5] = (&DAT_ffffdb00)[iVar5];
    (&DAT_ffffda7a)[iVar5] = (&DAT_ffffda79)[iVar5];
    (&DAT_ffffd8e5)[iVar5] = (&DAT_ffffd8e4)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd911)[iVar5] = (&DAT_ffffd910)[iVar5];
    (&DAT_ffffdb2d)[iVar5] = (&DAT_ffffdb2c)[iVar5];
    (&DAT_ffffd8b7)[iVar5] = (&DAT_ffffd8b6)[iVar5];
    (&DAT_ffffdad3)[iVar5] = (&DAT_ffffdad2)[iVar5];
    (&DAT_ffffd9c5)[iVar5] = (&DAT_ffffd9c4)[iVar5];
    (&DAT_ffffd998)[iVar5] = (&DAT_ffffd997)[iVar5];
    (&DAT_ffffd96b)[iVar5] = (&DAT_ffffd96a)[iVar5];
    (&DAT_ffffda1f)[iVar5] = (&DAT_ffffda1e)[iVar5];
    (&DAT_ffffd9f2)[iVar5] = (&DAT_ffffd9f1)[iVar5];
    (&DAT_ffffdaa6)[iVar5] = (&DAT_ffffdaa5)[iVar5];
    (&DAT_ffffda4c)[iVar5] = (&DAT_ffffda4b)[iVar5];
    (&DAT_ffffd93e)[iVar5] = (&DAT_ffffd93d)[iVar5];
    (&DAT_ffffdb00)[iVar5] = (&DAT_ffffdaff)[iVar5];
    (&DAT_ffffda79)[iVar5] = (&DAT_ffffda78)[iVar5];
    (&DAT_ffffd8e4)[iVar5] = (&DAT_ffffd8e3)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
    (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
    (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
    (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
    (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
    (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
    (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
    (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
    (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
    (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
    (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
    (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
    (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
    (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
    (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
    (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
    (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
    (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
    (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
    (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
    (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
    (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
    (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
    (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
    (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
    (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
    (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
    (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
    (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
    (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
    (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
    (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
    (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
    (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
    (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
    (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
    (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
    (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
    (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
    (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
    (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
    (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
    (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
    (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
    (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
    (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
    (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
    (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
    (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
    (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
    (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
    (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
    (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
    (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
    (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
    (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
    (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
   }
   else if ((DAT_ffff8d37 & 0x1f) == 0) {
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd911)[iVar5] = (&DAT_ffffd910)[iVar5];
    (&DAT_ffffdb2d)[iVar5] = (&DAT_ffffdb2c)[iVar5];
    (&DAT_ffffd8b7)[iVar5] = (&DAT_ffffd8b6)[iVar5];
    (&DAT_ffffdad3)[iVar5] = (&DAT_ffffdad2)[iVar5];
    (&DAT_ffffd9c5)[iVar5] = (&DAT_ffffd9c4)[iVar5];
    (&DAT_ffffd998)[iVar5] = (&DAT_ffffd997)[iVar5];
    (&DAT_ffffd96b)[iVar5] = (&DAT_ffffd96a)[iVar5];
    (&DAT_ffffda1f)[iVar5] = (&DAT_ffffda1e)[iVar5];
    (&DAT_ffffd9f2)[iVar5] = (&DAT_ffffd9f1)[iVar5];
    (&DAT_ffffdaa6)[iVar5] = (&DAT_ffffdaa5)[iVar5];
    (&DAT_ffffda4c)[iVar5] = (&DAT_ffffda4b)[iVar5];
    (&DAT_ffffd93e)[iVar5] = (&DAT_ffffd93d)[iVar5];
    (&DAT_ffffdb00)[iVar5] = (&DAT_ffffdaff)[iVar5];
    (&DAT_ffffda79)[iVar5] = (&DAT_ffffda78)[iVar5];
    (&DAT_ffffd8e4)[iVar5] = (&DAT_ffffd8e3)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
    (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
    (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
    (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
    (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
    (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
    (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
    (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
    (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
    (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
    (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
    (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
    (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
    (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
    (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
    (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
    (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
    (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
    (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
    (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
    (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
    (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
    (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
    (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
    (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
    (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
    (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
    (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
    (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
    (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
    (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
    (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
    (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
    (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
    (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
    (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
    (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
    (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
    (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
    (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
    (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
    (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
    (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
    (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
    (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
    (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
    (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
    (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
    (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
    (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
    (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
    (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
    (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
    (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
    (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
    (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
    (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
   }
   else if ((DAT_ffff8d37 & 0xf) == 0) {
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffdb2c)[iVar5] = (&DAT_ffffdb2b)[iVar5];
    (&DAT_ffffd910)[iVar5] = (&DAT_ffffd90f)[iVar5];
    (&DAT_ffffd8b6)[iVar5] = (&DAT_ffffd8b5)[iVar5];
    (&DAT_ffffdad2)[iVar5] = (&DAT_ffffdad1)[iVar5];
    (&DAT_ffffd9c4)[iVar5] = (&DAT_ffffd9c3)[iVar5];
    (&DAT_ffffd997)[iVar5] = (&DAT_ffffd996)[iVar5];
    (&DAT_ffffd96a)[iVar5] = (&DAT_ffffd969)[iVar5];
    (&DAT_ffffda1e)[iVar5] = (&DAT_ffffda1d)[iVar5];
    (&DAT_ffffd9f1)[iVar5] = (&DAT_ffffd9f0)[iVar5];
    (&DAT_ffffdaa5)[iVar5] = (&DAT_ffffdaa4)[iVar5];
    (&DAT_ffffda4b)[iVar5] = (&DAT_ffffda4a)[iVar5];
    (&DAT_ffffd93d)[iVar5] = (&DAT_ffffd93c)[iVar5];
    (&DAT_ffffdaff)[iVar5] = (&DAT_ffffdafe)[iVar5];
    (&DAT_ffffda78)[iVar5] = (&DAT_ffffda77)[iVar5];
    (&DAT_ffffd8e3)[iVar5] = (&DAT_ffffd8e2)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
    (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
    (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
    (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
    (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
    (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
    (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
    (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
    (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
    (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
    (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
    (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
    (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
    (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
    (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
    (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
    (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
    (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
    (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
    (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
    (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
    (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
    (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
    (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
    (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
    (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
    (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
    (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
    (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
    (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
    (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
    (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
    (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
    (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
    (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
    (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
    (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
    (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
    (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
    (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
    (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
    (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
    (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
   }
   else if ((DAT_ffff8d37 & 7) == 0) {
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90f)[iVar5] = (&DAT_ffffd90e)[iVar5];
    (&DAT_ffffdb2b)[iVar5] = (&DAT_ffffdb2a)[iVar5];
    (&DAT_ffffd8b5)[iVar5] = (&DAT_ffffd8b4)[iVar5];
    (&DAT_ffffdad1)[iVar5] = (&DAT_ffffdad0)[iVar5];
    (&DAT_ffffd9c3)[iVar5] = (&DAT_ffffd9c2)[iVar5];
    (&DAT_ffffd996)[iVar5] = (&DAT_ffffd995)[iVar5];
    (&DAT_ffffd969)[iVar5] = (&DAT_ffffd968)[iVar5];
    (&DAT_ffffda1d)[iVar5] = (&DAT_ffffda1c)[iVar5];
    (&DAT_ffffd9f0)[iVar5] = (&DAT_ffffd9ef)[iVar5];
    (&DAT_ffffdaa4)[iVar5] = (&DAT_ffffdaa3)[iVar5];
    (&DAT_ffffda4a)[iVar5] = (&DAT_ffffda49)[iVar5];
    (&DAT_ffffd93c)[iVar5] = (&DAT_ffffd93b)[iVar5];
    (&DAT_ffffdafe)[iVar5] = (&DAT_ffffdafd)[iVar5];
    (&DAT_ffffda77)[iVar5] = (&DAT_ffffda76)[iVar5];
    (&DAT_ffffd8e2)[iVar5] = (&DAT_ffffd8e1)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
    (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
    (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
    (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
    (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
    (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
    (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
    (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
    (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
    (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
    (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
    (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
    (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
    (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
    (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
    (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
    (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
    (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
    (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
    (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
    (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
    (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
    (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
    (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
    (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
    (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
    (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
    (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
    (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
   }
   else if ((DAT_ffff8d37 & 3) == 0) {
    uVar11 = (uint)DAT_ffff8d36;
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90e)[iVar5] = (&DAT_ffffd90d)[iVar5];
    (&DAT_ffffdb2a)[iVar5] = (&DAT_ffffdb29)[iVar5];
    (&DAT_ffffd8b4)[iVar5] = (&DAT_ffffd8b3)[iVar5];
    (&DAT_ffffdad0)[iVar5] = (&DAT_ffffdacf)[iVar5];
    (&DAT_ffffd9c2)[iVar5] = (&DAT_ffffd9c1)[iVar5];
    (&DAT_ffffd995)[iVar5] = (&DAT_ffffd994)[iVar5];
    (&DAT_ffffd968)[iVar5] = (&DAT_ffffd967)[iVar5];
    (&DAT_ffffda1c)[iVar5] = (&DAT_ffffda1b)[iVar5];
    (&DAT_ffffd9ef)[iVar5] = (&DAT_ffffd9ee)[iVar5];
    (&DAT_ffffdaa3)[iVar5] = (&DAT_ffffdaa2)[iVar5];
    (&DAT_ffffda49)[iVar5] = (&DAT_ffffda48)[iVar5];
    (&DAT_ffffd93b)[iVar5] = (&DAT_ffffd93a)[iVar5];
    (&DAT_ffffdafd)[iVar5] = (&DAT_ffffdafc)[iVar5];
    (&DAT_ffffda76)[iVar5] = (&DAT_ffffda75)[iVar5];
    (&DAT_ffffd8e1)[iVar5] = (&DAT_ffffd8e0)[iVar5];
    iVar5 = uVar11 * 0xf;
    (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
    (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
    (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
    (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
    (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
    (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
    (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
    (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
    (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
    (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
    (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
    (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
    (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
    (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
    (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
   }
   else if ((DAT_ffff8d37 & 1) == 0) {
    iVar5 = (uint)DAT_ffff8d36 * 0xf;
    (&DAT_ffffd90d)[iVar5] = (&DAT_ffffd90c)[iVar5];
    (&DAT_ffffdb29)[iVar5] = (&DAT_ffffdb28)[iVar5];
    (&DAT_ffffd8b3)[iVar5] = (&DAT_ffffd8b2)[iVar5];
    (&DAT_ffffdacf)[iVar5] = (&DAT_ffffdace)[iVar5];
    (&DAT_ffffd9c1)[iVar5] = (&DAT_ffffd9c0)[iVar5];
    (&DAT_ffffd994)[iVar5] = (&DAT_ffffd993)[iVar5];
    (&DAT_ffffd967)[iVar5] = (&DAT_ffffd966)[iVar5];
    (&DAT_ffffda1b)[iVar5] = (&DAT_ffffda1a)[iVar5];
    (&DAT_ffffd9ee)[iVar5] = (&DAT_ffffd9ed)[iVar5];
    (&DAT_ffffdaa2)[iVar5] = (&DAT_ffffdaa1)[iVar5];
    (&DAT_ffffda48)[iVar5] = (&DAT_ffffda47)[iVar5];
    (&DAT_ffffd93a)[iVar5] = (&DAT_ffffd939)[iVar5];
    (&DAT_ffffdafc)[iVar5] = (&DAT_ffffdafb)[iVar5];
    (&DAT_ffffda75)[iVar5] = (&DAT_ffffda74)[iVar5];
    (&DAT_ffffd8e0)[iVar5] = (&DAT_ffffd8df)[iVar5];
   }
   uVar11 = (uint)DAT_ffff8d36;
   iVar5 = uVar11 * 0xf;
   (&DAT_ffffd90c)[iVar5] = (&DAT_ffffd90b)[iVar5];
   (&DAT_ffffdb28)[iVar5] = (&DAT_ffffdb27)[iVar5];
   (&DAT_ffffd8b2)[iVar5] = (&DAT_ffffd8b1)[iVar5];
   (&DAT_ffffdace)[iVar5] = (&DAT_ffffdacd)[iVar5];
   (&DAT_ffffd9c0)[iVar5] = (&DAT_ffffd9bf)[iVar5];
   (&DAT_ffffd993)[iVar5] = (&DAT_ffffd992)[iVar5];
   (&DAT_ffffd966)[iVar5] = (&DAT_ffffd965)[iVar5];
   (&DAT_ffffda1a)[iVar5] = (&DAT_ffffda19)[iVar5];
   (&DAT_ffffd9ed)[iVar5] = (&DAT_ffffd9ec)[iVar5];
   (&DAT_ffffdaa1)[iVar5] = (&DAT_ffffdaa0)[iVar5];
   (&DAT_ffffda47)[iVar5] = (&DAT_ffffda46)[iVar5];
   (&DAT_ffffd939)[iVar5] = (&DAT_ffffd938)[iVar5];
   (&DAT_ffffdafb)[iVar5] = (&DAT_ffffdafa)[iVar5];
   (&DAT_ffffda74)[iVar5] = (&DAT_ffffda73)[iVar5];
   (&DAT_ffffd8df)[iVar5] = (&DAT_ffffd8de)[iVar5];
   iVar5 = uVar11 * 0xf;
   (&DAT_ffffd90b)[iVar5] = (&DAT_ffffd90a)[iVar5];
   (&DAT_ffffdb27)[iVar5] = (&DAT_ffffdb26)[iVar5];
   (&DAT_ffffd8b1)[iVar5] = (&DAT_ffffd8b0)[iVar5];
   (&DAT_ffffdacd)[iVar5] = (&DAT_ffffdacc)[iVar5];
   (&DAT_ffffd9bf)[iVar5] = (&DAT_ffffd9be)[iVar5];
   (&DAT_ffffd992)[iVar5] = (&DAT_ffffd991)[iVar5];
   (&DAT_ffffd965)[iVar5] = (&DAT_ffffd964)[iVar5];
   (&DAT_ffffda19)[iVar5] = (&DAT_ffffda18)[iVar5];
   (&DAT_ffffd9ec)[iVar5] = (&DAT_ffffd9eb)[iVar5];
   (&DAT_ffffdaa0)[iVar5] = (&DAT_ffffda9f)[iVar5];
   (&DAT_ffffda46)[iVar5] = (&DAT_ffffda45)[iVar5];
   (&DAT_ffffd938)[iVar5] = (&DAT_ffffd937)[iVar5];
   (&DAT_ffffdafa)[iVar5] = (&DAT_ffffdaf9)[iVar5];
   (&DAT_ffffda73)[iVar5] = (&DAT_ffffda72)[iVar5];
   (&DAT_ffffd8de)[iVar5] = (&DAT_ffffd8dd)[iVar5];
   iVar5 = uVar11 * 0xf;
   (&DAT_ffffd90a)[iVar5] = (&DAT_ffffd909)[iVar5];
   (&DAT_ffffdb26)[iVar5] = (&DAT_ffffdb25)[iVar5];
   (&DAT_ffffd8b0)[iVar5] = (&DAT_ffffd8af)[iVar5];
   (&DAT_ffffdacc)[iVar5] = (&DAT_ffffdacb)[iVar5];
   (&DAT_ffffd9be)[iVar5] = (&DAT_ffffd9bd)[iVar5];
   (&DAT_ffffd991)[iVar5] = (&DAT_ffffd990)[iVar5];
   (&DAT_ffffd964)[iVar5] = (&DAT_ffffd963)[iVar5];
   (&DAT_ffffda18)[iVar5] = (&DAT_ffffda17)[iVar5];
   (&DAT_ffffd9eb)[iVar5] = (&DAT_ffffd9ea)[iVar5];
   (&DAT_ffffda9f)[iVar5] = (&DAT_ffffda9e)[iVar5];
   (&DAT_ffffda45)[iVar5] = (&DAT_ffffda44)[iVar5];
   (&DAT_ffffd937)[iVar5] = (&DAT_ffffd936)[iVar5];
   (&DAT_ffffdaf9)[iVar5] = (&DAT_ffffdaf8)[iVar5];
   (&DAT_ffffda72)[iVar5] = (&DAT_ffffda71)[iVar5];
   (&DAT_ffffd8dd)[iVar5] = (&DAT_ffffd8dc)[iVar5];
   iVar5 = uVar11 * 0xf;
   (&DAT_ffffd909)[iVar5] = (&DAT_ffffd908)[iVar5];
   (&DAT_ffffdb25)[iVar5] = (&DAT_ffffdb24)[iVar5];
   (&DAT_ffffd8af)[iVar5] = (&DAT_ffffd8ae)[iVar5];
   (&DAT_ffffdacb)[iVar5] = (&DAT_ffffdaca)[iVar5];
   (&DAT_ffffd9bd)[iVar5] = (&DAT_ffffd9bc)[iVar5];
   (&DAT_ffffd990)[iVar5] = (&DAT_ffffd98f)[iVar5];
   (&DAT_ffffd963)[iVar5] = (&DAT_ffffd962)[iVar5];
   (&DAT_ffffda17)[iVar5] = (&DAT_ffffda16)[iVar5];
   (&DAT_ffffd9ea)[iVar5] = (&DAT_ffffd9e9)[iVar5];
   (&DAT_ffffda9e)[iVar5] = (&DAT_ffffda9d)[iVar5];
   (&DAT_ffffda44)[iVar5] = (&DAT_ffffda43)[iVar5];
   (&DAT_ffffd936)[iVar5] = (&DAT_ffffd935)[iVar5];
   (&DAT_ffffdaf8)[iVar5] = (&DAT_ffffdaf7)[iVar5];
   (&DAT_ffffda71)[iVar5] = (&DAT_ffffda70)[iVar5];
   (&DAT_ffffd8dc)[iVar5] = (&DAT_ffffd8db)[iVar5];
   iVar5 = uVar11 * 0xf;
   (&DAT_ffffd908)[iVar5] = (&DAT_ffffd907)[iVar5];
   (&DAT_ffffdb24)[iVar5] = (&DAT_ffffdb23)[iVar5];
   (&DAT_ffffd8ae)[iVar5] = (&DAT_ffffd8ad)[iVar5];
   (&DAT_ffffdaca)[iVar5] = (&DAT_ffffdac9)[iVar5];
   (&DAT_ffffd9bc)[iVar5] = (&DAT_ffffd9bb)[iVar5];
   (&DAT_ffffd98f)[iVar5] = (&DAT_ffffd98e)[iVar5];
   (&DAT_ffffd962)[iVar5] = (&DAT_ffffd961)[iVar5];
   (&DAT_ffffda16)[iVar5] = (&DAT_ffffda15)[iVar5];
   (&DAT_ffffd9e9)[iVar5] = (&DAT_ffffd9e8)[iVar5];
   (&DAT_ffffda9d)[iVar5] = (&DAT_ffffda9c)[iVar5];
   (&DAT_ffffda43)[iVar5] = (&DAT_ffffda42)[iVar5];
   (&DAT_ffffd935)[iVar5] = (&DAT_ffffd934)[iVar5];
   (&DAT_ffffdaf7)[iVar5] = (&DAT_ffffdaf6)[iVar5];
   (&DAT_ffffda70)[iVar5] = (&DAT_ffffda6f)[iVar5];
   (&DAT_ffffd8db)[iVar5] = (&DAT_ffffd8da)[iVar5];
   iVar5 = min_s(uVar11,2);
   iVar5 = iVar5 * 0xf;
   (&DAT_ffffdb23)[iVar5] = DAT_ffff8ba5;
   sVar3 = engine_speed_inf;
   (&DAT_ffffd8ad)[iVar5] = DAT_ffff9110;
   (&DAT_ffffdac9)[iVar5] = DAT_ffff92e5;
   uVar11 = sat_u8((ushort)sVar3 / 200);
   (&DAT_ffffd9bb)[iVar5] = (char)uVar11;
   uVar11 = sat_u8(DAT_ffff87b8 / 200);
   (&DAT_ffffd98e)[iVar5] = (char)uVar11;
   uVar11 = sat_u8(DAT_ffff87b4 / 200);
   (&DAT_ffffd961)[iVar5] = (char)uVar11;
   uVar11 = sat_u8(DAT_ffff8a66 / 200);
   (&DAT_ffffda15)[iVar5] = (char)uVar11;
   uVar11 = sat_u8(DAT_ffff87bc / 200);
   (&DAT_ffffd9e8)[iVar5] = (char)uVar11;
   uVar8 = FUN_00063040((int)DAT_ffff8aac,(int)DAT_ffff8aad,(int)DAT_ffff8aab);
   (&DAT_ffffda9c)[iVar5] = uVar8;
   uVar11 = sat_u8((int)DAT_ffff80dc / 0x28);
   (&DAT_ffffdaf6)[iVar5] = (char)uVar11;
   uVar8 = FUN_00063040((int)DAT_ffff924f,(int)DAT_ffff8f80,0,0);
   (&DAT_ffffda42)[iVar5] = uVar8;
   uVar8 = FUN_00063040((int)DAT_ffff90c7,(int)DAT_ffff8aa4,0,0);
   (&DAT_ffffd934)[iVar5] = uVar8;
   iVar10 = (int)DAT_ffff8036;
   if (iVar10 < 0) {
    iVar10 = iVar10 + 3;
   }
   uVar11 = sat_u8(iVar10 >> 2);
   sVar3 = DAT_ffff849c;
   (&DAT_ffffda6f)[iVar5] = (char)uVar11;
   uVar11 = sat_u8((ushort)sVar3 / 100);
   (&DAT_ffffd8da)[iVar5] = (char)uVar11;
   FUN_0004f174();
  }
 }
 if (DAT_ffff8d35 == '\0') {
  DAT_ffff8d35 = '\x01';
  if (DAT_ffffd8a9 == '\0') {
   if ((DAT_ffff8b60 == '\0') && (0x3f < DAT_ffff8ba5)) {
    DAT_ffffd8a9 = '\x01';
   }
  }
  else {
   DAT_ffffd8a9 = '\0';
   local_30 = &DAT_ffffdc84;
   puStack_2c = &DAT_ffffdc81;
   iVar5 = 3;
   puVar12 = &DAT_ffffdc6c;
   pcVar15 = &DAT_ffffd8aa;
   do {
    uVar8 = *puStack_2c;
    uVar1 = *local_30;
    if (CONCAT11(uVar8,uVar1) != 0) {
     iVar10 = 100;
     pbVar13 = &DAT_ffff79fc;
     psVar14 = &DAT_ffff7a60;
     do {
      if (CONCAT11(uVar8,uVar1) == *psVar14) {
       if ((*pbVar13 & 0xc) == 0) {
        cVar9 = *pcVar15;
        if ('\0' < cVar9) {
         cVar9 = cVar9 + -1;
         *pcVar15 = cVar9;
        }
        if (cVar9 == '\0') {
         uVar11 = (uint)DAT_ffffdb56;
         *puVar12 = 0;
         iVar6 = min_s(uVar11 + 1,3);
         DAT_ffffdb56 = (byte)iVar6;
        }
       }
       else {
        *pcVar15 = '\x1e';
       }
      }
      iVar10 = iVar10 + -1;
      pbVar13 = pbVar13 + 1;
      psVar14 = psVar14 + 1;
     } while (iVar10 != 0);
    }
    puStack_2c = puStack_2c + 1;
    local_30 = local_30 + 1;
    iVar5 = iVar5 + -1;
    pcVar15 = pcVar15 + 1;
    puVar12 = puVar12 + 1;
   } while (iVar5 != 0);
  }
 }
 else if ((DAT_ffff8b60 == '\0') && (0x3f < DAT_ffff8ba5)) {
  DAT_ffffd8a9 = '\x01';
 }
 FUN_0004f346();
 if (DAT_ffff8d4d != '\0') {
  if ((byte)cal_0e678 <= DAT_ffffdb63) {
   DAT_ffffdb63 = 0;
  }
  bVar4 = DAT_ffffdb63;
  if (DAT_ffff8d7d == '\0') {
   (&DAT_ffffdc21)[DAT_ffffdb63] = DAT_ffff90e5;
  }
  else {
   (&DAT_ffffdc21)[DAT_ffffdb63] = DAT_ffff8d7d;
  }
  uVar11 = split_u16(DAT_ffffd724,&DAT_ffffdb79 + bVar4);
  (&DAT_ffffdb64)[DAT_ffffdb63] = (char)uVar11;
  uVar8 = FUN_00063040((int)DAT_ffff924f,(int)DAT_ffff8f80,0);
  uVar11 = (uint)DAT_ffffdb63;
  (&DAT_ffffdc0c)[uVar11] = uVar8;
  uVar8 = DAT_ffff92e5;
  (&DAT_ffffdc4b)[uVar11] = DAT_ffff9374;
  (&DAT_ffffdbcd)[uVar11] = 0;
  (&DAT_ffffdb8e)[uVar11] = 0;
  (&DAT_ffffdbe2)[uVar11] = 0;
  (&DAT_ffffdc36)[uVar11] = uVar8;
  (&DAT_ffffdba3)[uVar11] = 0;
  (&DAT_ffffdbb8)[uVar11] = 0;
  (&DAT_ffffdbf7)[uVar11] = 0;
  DAT_ffffdb63 = DAT_ffffdb63 + 1;
  DAT_ffff8d4d = '\0';
 }
LAB_0003452e:
 FUN_00050030();
 DAT_ffff92c2 = 1;
 return;
}

/* ===== CALIBRATION VALUES USED ===== */
/* map1d_0c0b0 at 0x0c0b0 */
const int16_t map1d_0c0b0_x[5] = { 60, 80, 100, 110, 120 }; /* 0x0c088 */
const int16_t map1d_0c0b0_y[5] = { 32767, 32767, 32767, 32767, 32767 }; /* 0x0c092 */
/* map1d_0c0bc at 0x0c0bc */
const int16_t map1d_0c0bc_x[5] = { 60, 80, 100, 110, 120 }; /* 0x0c088 */
const int16_t map1d_0c0bc_y[5] = { 32767, 32767, 32767, 32767, 32767 }; /* 0x0c09c */
/* map1d_0c0c8 at 0x0c0c8 */
const int16_t map1d_0c0c8_x[5] = { 60, 80, 100, 110, 120 }; /* 0x0c088 */
const int16_t map1d_0c0c8_y[5] = { 32767, 32767, 32767, 32767, 32767 }; /* 0x0c0a6 */
/* map1d_0c238 at 0x0c238 */
const uint8_t map1d_0c238_x[8] = { 0, 20, 30, 40, 50, 80, 120, 255 }; /* 0x0c21b */
const uint16_t map1d_0c238_y[8] = { 24576, 24576, 24576, 24576, 24576, 24576, 16384, 6400 }; /* 0x0c228 */
const int16_t cal_torque_ceiling_normal = 8750; /* 0x0bb64 [verified] 0.02 Nm = 175 Nm */
const int16_t cal_torque_ceiling_reverse = 5250; /* 0x0bb66 [verified] 0.02 Nm = 105 Nm */
const int8_t cal_0c084 = 7; /* 0x0c084 */
const int8_t cal_0c085 = 6; /* 0x0c085 */
const int8_t cal_0c086 = 5; /* 0x0c086 */
const int16_t cal_0c0d4 = 30; /* 0x0c0d4 */
const int8_t cal_0c204 = 47; /* 0x0c204 */
const int8_t cal_0c205 = 10; /* 0x0c205 */
const int16_t cal_0c206 = 110; /* 0x0c206 */
const int8_t cal_0c218 = 50; /* 0x0c218 */
const int8_t cal_0c219 = 20; /* 0x0c219 */
const int8_t cal_0c21a = 8; /* 0x0c21a */
const int16_t cal_0c224 = 28000; /* 0x0c224 */
const int16_t cal_0c226 = 26800; /* 0x0c226 */
const int8_t cal_0cb46 = 1; /* 0x0cb46 */
const int8_t cal_0cb47 = 2; /* 0x0cb47 */
const int8_t cal_0cb48 = 3; /* 0x0cb48 */
const int8_t cal_0cb49 = 4; /* 0x0cb49 */
const int8_t cal_0cb4a = 5; /* 0x0cb4a */
const int8_t cal_0cb4b = 6; /* 0x0cb4b */
const int8_t cal_0cb4c = 6; /* 0x0cb4c */
const int8_t cal_0cb4d = 1; /* 0x0cb4d */
const int8_t cal_0cb4e = -1; /* 0x0cb4e */
const int8_t cal_0dfe6 = -66; /* 0x0dfe6 */
const int8_t cal_0e678 = 21; /* 0x0e678 */
const int8_t cal_0e67a = 71; /* 0x0e67a */
const int16_t cal_0e67c = 10; /* 0x0e67c */
const int16_t cal_0e67e = 250; /* 0x0e67e */
const int8_t cal_0e680 = 6; /* 0x0e680 */
const int16_t cal_0e682 = 8; /* 0x0e682 */
const int16_t cal_169f0 = 25; /* 0x169f0 */
const int8_t cal_16c85 = 1; /* 0x16c85 */
const int8_t cal_16c89 = 1; /* 0x16c89 */
const int8_t cal_16c8a = 1; /* 0x16c8a */
const int8_t cal_16cd5 = 0; /* 0x16cd5 */
const int8_t cal_16cde = 2; /* 0x16cde */
const int8_t cal_186ca = 0; /* 0x186ca */

/* ===== GLOBALS USED ===== */
extern short rx_12F_total_demand; /* 0xffff8086 [verified] 0x12F B2B3, 0.02 Nm */
extern short torque_ceiling_tx; /* 0xffff8140 [verified] 0x13D B5B6 */
extern short torque_gain_q14; /* 0xffff8466 [verified] 16384 = 1.0 */
extern short engine_speed_inf; /* 0xffff86c4 [inferred] probably 0.25 rpm per bit */
extern byte motor_torque_fallback_c; /* 0xffff8df8 [verified] cause unknown */
extern byte range_flag_13D_b5_inf; /* 0xffff90b6 [inferred] 0x13D B4 b5, probably D range */
extern byte reverse_state_inf; /* 0xffff9170 [inferred] set in reverse on the logged drive */

/* ===== OTHER FUNCTIONS CALLED ===== */
int sat_s16(int x);
uint sat_u8(int x);
int sat_s8(int x);
int clamp_0_127(int x);
int min_s(int a,int b);
int max_s(int a,int b);
int lookup_1d(map1d *map,int x);
int mul_div_s32(int a,int b,int c);
uint split_u16(ushort value,byte *out);
void can_tx_builders_and_rx_179(void);
void FUN_0002eb38(void);
void FUN_0002eb4a(void);
void FUN_000306e4(void);
void torque_arbitration_inf(void);
undefined4 FUN_000359ee(void);
void FUN_00037daa(void);
uint FUN_00037ed6(void);
byte FUN_0003844c(void);
uint FUN_000384ec(void);
void FUN_000385dc(void);
undefined4 FUN_0003864c(void);
uint FUN_00038692(void);
void FUN_000386e0(void);
void FUN_00038984(void);
void FUN_000389ea(void);
void FUN_00038cde(void);
int FUN_0003935c(void);
void FUN_0003940e(void);
void FUN_000398a6(void);
void FUN_00039ba2(void);
void FUN_00039c9e(void);
void FUN_00039e78(void);
undefined4 FUN_00039fbe(void);
void FUN_0003a0e2(void);
void FUN_0003aab8(void);
int FUN_0003ab84(void);
void FUN_0003b354(void);
void FUN_0003c064(void);
uint FUN_0003c402(void);
void FUN_0003cbe0(void);
void FUN_0003d8c0(void);
int FUN_0003d972(void);
void pressure_gain_select_inf(void);
void FUN_0003f95c(void);
undefined4 FUN_0003f9a8(void);
void FUN_0003fd32(void);
int FUN_0003ffb4(void);
undefined4 FUN_00040ada(void);
void FUN_00041b08(void);
void FUN_00042184(void);
void FUN_000428e0(void);
int FUN_00042edc(void);
int FUN_000433aa(void);
void FUN_000435f4(void);
void FUN_0004362a(void);
int FUN_000439a8(void);
void FUN_000442ae(void);
uint FUN_00044bda(void);
void FUN_00044e3a(void);
void FUN_0004565a(void);
void FUN_00045730(void);
uint FUN_00045808(void);
int FUN_000459e8(void);
void FUN_00045b94(void);
void FUN_000466b2(void);
int FUN_00046dfa(void);
void FUN_00047354(void);
void motor_torque_select(void);
void FUN_00047762(void);
void FUN_00048606(void);
void FUN_00049330(void);
void FUN_000493f2(void);
void FUN_00049588(void);
byte FUN_0004a37e(void);
void FUN_0004a8ca(void);
void FUN_0004aef6(void);
void FUN_0004c4cc(void);
void FUN_0004d5ba(void);
void FUN_0004de10(void);
void FUN_0004df80(void);
void FUN_0004ecba(void);
int FUN_0004f028(void);
void FUN_0004f11a(void);
void FUN_0004f13e(void);
void FUN_0004f174(void);
void FUN_0004f346(void);
void FUN_0004f3ca(void);
void FUN_0004f8b4(void);
void FUN_0004fab4(void);
undefined4 FUN_00050030(void);
void FUN_00050898(void);
void FUN_0005097a(void);
void FUN_000509b0(void);
int FUN_00050bc8(void);
undefined4 FUN_00051042(void);
void FUN_00051cea(void);
void FUN_00052f6e(void);
int FUN_0005360a(void);
void FUN_000542c6(void);
uint FUN_00054c12(void);
void FUN_00054f58(void);
void thunk_FUN_00043a54(void);
void FUN_00055bf2(void);
void FUN_00055c0e(void);
void FUN_0005736a(void);
void FUN_000579ba(void);
void FUN_00057cde(void);
void FUN_00057e86(void);
void FUN_0005847e(void);
uint FUN_00058bf6(void);
void FUN_00059256(void);
void FUN_00059bae(void);
void FUN_0005a08e(void);
void FUN_0005a610(void);
void FUN_0005a6f0(void);
void FUN_0005b144(void);
void FUN_0005b856(void);
void FUN_0005b9de(void);
void FUN_0005bcdc(void);
void motor_torque_unit_convert(void);
int FUN_0005c37c(void);
void FUN_0005c630(void);
void FUN_0005c674(void);
undefined4 FUN_0005c68c(void);
byte FUN_00063040(char param_1,char param_2,char param_3,char param_4,char param_5,char param_6,char param_7,char param_8);
