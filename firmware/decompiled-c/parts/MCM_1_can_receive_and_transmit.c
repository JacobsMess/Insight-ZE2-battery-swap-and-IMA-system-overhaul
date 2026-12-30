/* MCM_1_can_receive_and_transmit. From 1K001-RBJ-J040. Self-contained part: functions first, then the calibration values and globals they use.
   Included: can_rx_supervise, can_tx_tunnel, tunnel_tx_offset, tunnel_tx_route, becm_uart_task */

/* ===== FUNCTIONS ===== */
/* ---- can_rx_supervise at 0x4fd08, called by: can_and_limits_task */
/* [verified] (id, slot, bus, enabled, ...): timeout state and field decode; bus 0 = F-CAN, bus 1 =
  I-CAN tunnelled from the BECM */

void can_rx_supervise(short param_1,uint param_2,uint param_3,char param_4,char param_5,char param_6
           )

{
 int iVar1;
 int iVar2;
 undefined1 uVar3;
 char cVar4;
 ushort uVar5;
 byte bVar6;
 
 iVar1 = (int)param_1;
 param_2 = param_2 & 0xff;
 param_3 = param_3 & 0xff;
 iVar2 = (int)param_4;
 if (iVar2 == 0) {
  bVar6 = 0x11;
  goto LAB_00051106;
 }
 bVar6 = (&DAT_03ff51ec)[param_2];
 if (param_5 == '\0') {
  cVar4 = (&DAT_03ff521a)[param_3];
 }
 else {
  cVar4 = '\x05';
 }
 if (bVar6 != 1) {
  if (bVar6 == 2) {
   if (cVar4 == '\x01') {
    *(undefined2 *)(&DAT_03ff5ba2 + param_2 * 2) = 0;
    bVar6 = 0;
   }
   else if ((cVar4 == '\x02') &&
       (iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2), iVar1 == 0)) {
    if (param_3 == 0) {
     if (param_2 == 0) {
      DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
      vehicle_speed_inf = DAT_03ff522e / 100;
      DAT_03ff5228 = DAT_03ff51b3;
      DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
      DAT_03ff522c = vehicle_speed_inf;
     }
     else if (param_2 == 1) {
      DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
      DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
      DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
     }
     else if (param_2 == 6) {
      DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
      DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
     }
    }
    else if (param_2 == 2) {
     rx_115_mode = bRam03ff51bd;
     rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
     DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
     DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
     DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
     DAT_03ff5225 =
        DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
        bRam03ff51c2 & 2;
     DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
     if ((bool)DAT_03ff521e) {
      DAT_03ff5221 = 1;
     }
     else {
      DAT_03ff5221 = 0xff;
     }
     DAT_03ff521d = 0;
     DAT_03ff5222 = uRam03ff51c3;
     DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
     rx_115_mode_used = rx_115_mode;
    }
    else if (param_2 == 5) {
     DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
     DAT_03ff5234 = uRam03ff51da;
     DAT_03ff5231 = (bRam03ff51db & 8) != 0;
     DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
     DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
     DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
    }
    else if (param_2 == 3) {
     DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
     DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
     DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
     DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
     DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
     DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
     DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
     DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
     DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
     DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
     DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
     DAT_03ff5240 = DAT_03ff523e;
    }
    else if (param_2 == 4) {
     DAT_03ff5248 = uRam03ff51cd;
     DAT_03ff5247 = uRam03ff51ce;
     DAT_03ff5246 = uRam03ff51d2;
     DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
    }
   }
   goto LAB_00051106;
  }
  if (bVar6 == 4) {
   if (cVar4 == '\x01') {
    if (param_6 == '\0') {
     iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
     if (iVar1 == 0) {
      if (param_3 == 0) {
       if (param_2 == 0) {
        DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
        vehicle_speed_inf = DAT_03ff522e / 100;
        DAT_03ff5228 = DAT_03ff51b3;
        DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
        DAT_03ff522c = vehicle_speed_inf;
       }
       else if (param_2 == 1) {
        DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
        DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
        DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
       }
       else if (param_2 == 6) {
        DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
        DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
       }
      }
      else if (param_2 == 2) {
       rx_115_mode = bRam03ff51bd;
       rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
       DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
       DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
       DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
       DAT_03ff5225 =
          DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
          bRam03ff51c2 & 2;
       DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
       if ((bool)DAT_03ff521e) {
        DAT_03ff5221 = 1;
       }
       else {
        DAT_03ff5221 = 0xff;
       }
       DAT_03ff521d = 0;
       DAT_03ff5222 = uRam03ff51c3;
       DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
       rx_115_mode_used = rx_115_mode;
      }
      else if (param_2 == 5) {
       DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
       DAT_03ff5234 = uRam03ff51da;
       DAT_03ff5231 = (bRam03ff51db & 8) != 0;
       DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
       DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
       DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
      }
      else if (param_2 == 3) {
       DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
       DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
       DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
       DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
       DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
       DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
       DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
       DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
       DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
       DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
       DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
       DAT_03ff5240 = DAT_03ff523e;
      }
      else if (param_2 == 4) {
       DAT_03ff5248 = uRam03ff51cd;
       DAT_03ff5247 = uRam03ff51ce;
       DAT_03ff5246 = uRam03ff51d2;
       DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
      }
      iVar1 = param_2 * 2;
      *(undefined2 *)(&DAT_03ff5ba2 + iVar1) = 0;
      *(undefined2 *)(&DAT_03ff5b94 + iVar1) = 0;
      *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
      bVar6 = 1;
     }
     else {
      iVar2 = param_2 * 2;
      if (iVar1 == 1) {
       if (*(short *)(&DAT_0001a210 + iVar2) <= *(short *)(&DAT_03ff5ba2 + iVar2)) {
        (&DAT_03ff51fa)[param_2] = 1;
        bVar6 = 8;
       }
      }
      else {
       *(short *)(&DAT_03ff5ba2 + iVar2) = 0;
       uVar5 = *(ushort *)(&DAT_03ff5202 + iVar2) + 1;
       *(ushort *)(&DAT_03ff5202 + iVar2) = uVar5;
       if (iVar1 == 3) {
        if (*(ushort *)(&DAT_0001a248 + iVar2) <= uVar5) {
         (&DAT_03ff51fa)[param_2] = 3;
         bVar6 = 8;
        }
       }
       else if (*(ushort *)(&DAT_0001a264 + iVar2) <= uVar5) {
        (&DAT_03ff51fa)[param_2] = 2;
        bVar6 = 8;
       }
      }
     }
    }
    else {
     (&DAT_03ff51fa)[param_2] = 4;
     bVar6 = 8;
    }
   }
   else {
    bVar6 = 0x61;
   }
   goto LAB_00051106;
  }
  if (bVar6 == 8) {
   if (param_3 == 0) {
    if (param_2 == 0) {
     DAT_03ff522c = 0xff;
    }
   }
   else if (param_2 == 2) {
    rx_115_mode = 0;
    rx_115_torque_request = 0;
    DAT_03ff521e = 0;
    DAT_03ff521d = 1;
   }
   else if (((param_2 != 5) && (param_2 != 3)) && (param_2 == 4)) {
    DAT_03ff5248 = 0;
    DAT_03ff5247 = 0xff;
    DAT_03ff5246 = 0xff;
   }
   goto LAB_00051106;
  }
  if (bVar6 != 0x11) {
   if (bVar6 == 0x61) {
    switch(cVar4) {
    case '\x01':
     *(undefined2 *)(&DAT_03ff5ba2 + param_2 * 2) = 0;
     bVar6 = 0;
     break;
    default:
     if (param_3 == 0) {
      if (param_2 == 0) {
       DAT_03ff522c = 0xff;
      }
     }
     else if (param_2 == 2) {
      rx_115_mode = 0;
      rx_115_torque_request = 0;
      DAT_03ff521e = 0;
      DAT_03ff521d = 1;
     }
     else if (((param_2 != 5) && (param_2 != 3)) && (param_2 == 4)) {
      DAT_03ff5248 = 0;
      DAT_03ff5247 = 0xff;
      DAT_03ff5246 = 0xff;
     }
     bVar6 = 2;
     break;
    case '\x04':
     bVar6 = 0x61;
     break;
    case '\x05':
     bVar6 = 2;
     break;
    case '\x06':
     iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
     if (iVar1 == 0) {
      *(short *)(&DAT_03ff5ba2 + param_2 * 2) = 0;
      if (param_3 == 0) {
       if (param_2 == 0) {
        DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
        vehicle_speed_inf = DAT_03ff522e / 100;
        DAT_03ff5228 = DAT_03ff51b3;
        DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
        DAT_03ff522c = vehicle_speed_inf;
       }
       else if (param_2 == 1) {
        DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
        DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
        DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
       }
       else if (param_2 == 6) {
        DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
        DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
       }
      }
      else if (param_2 == 2) {
       rx_115_mode = bRam03ff51bd;
       rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
       DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
       DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
       DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
       DAT_03ff5225 =
          DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
          bRam03ff51c2 & 2;
       DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
       if ((bool)DAT_03ff521e) {
        DAT_03ff5221 = 1;
       }
       else {
        DAT_03ff5221 = 0xff;
       }
       DAT_03ff521d = 0;
       DAT_03ff5222 = uRam03ff51c3;
       DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
       rx_115_mode_used = rx_115_mode;
      }
      else if (param_2 == 5) {
       DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
       DAT_03ff5234 = uRam03ff51da;
       DAT_03ff5231 = (bRam03ff51db & 8) != 0;
       DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
       DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
       DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
      }
      else if (param_2 == 3) {
       DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
       DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
       DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
       DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
       DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
       DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
       DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
       DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
       DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
       DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
       DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
       DAT_03ff5240 = DAT_03ff523e;
      }
      else if (param_2 == 4) {
       DAT_03ff5248 = uRam03ff51cd;
       DAT_03ff5247 = uRam03ff51ce;
       DAT_03ff5246 = uRam03ff51d2;
       DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
      }
     }
     else if (*(short *)(&DAT_0001a210 + param_2 * 2) <=
          *(short *)(&DAT_03ff5ba2 + param_2 * 2)) {
      if (param_3 == 0) {
       if (param_2 == 0) {
        DAT_03ff522c = 0xff;
       }
      }
      else if (param_2 == 2) {
       rx_115_mode = 0;
       rx_115_torque_request = 0;
       DAT_03ff521e = 0;
       DAT_03ff521d = 1;
      }
      else if (((param_2 != 5) && (param_2 != 3)) && (param_2 == 4)) {
       DAT_03ff5248 = 0;
       DAT_03ff5247 = 0xff;
       DAT_03ff5246 = 0xff;
      }
      bVar6 = 2;
     }
    }
   }
   else {
    iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
    if (iVar1 == 0) {
     if (param_3 == 0) {
      if (param_2 == 0) {
       DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
       vehicle_speed_inf = DAT_03ff522e / 100;
       DAT_03ff5228 = DAT_03ff51b3;
       DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
       DAT_03ff522c = vehicle_speed_inf;
      }
      else if (param_2 == 1) {
       DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
       DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
       DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
      }
      else if (param_2 == 6) {
       DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
       DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
      }
     }
     else if (param_2 == 2) {
      rx_115_mode = bRam03ff51bd;
      rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
      DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
      DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
      DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
      DAT_03ff5225 =
         DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
         bRam03ff51c2 & 2;
      DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
      if ((bool)DAT_03ff521e) {
       DAT_03ff5221 = 1;
      }
      else {
       DAT_03ff5221 = 0xff;
      }
      DAT_03ff521d = 0;
      DAT_03ff5222 = uRam03ff51c3;
      DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
      rx_115_mode_used = rx_115_mode;
     }
     else if (param_2 == 5) {
      DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
      DAT_03ff5234 = uRam03ff51da;
      DAT_03ff5231 = (bRam03ff51db & 8) != 0;
      DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
      DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
      DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
     }
     else if (param_2 == 3) {
      DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
      DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
      DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
      DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
      DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
      DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
      DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
      DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
      DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
      DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
      DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
      DAT_03ff5240 = DAT_03ff523e;
     }
     else if (param_2 == 4) {
      DAT_03ff5248 = uRam03ff51cd;
      DAT_03ff5247 = uRam03ff51ce;
      DAT_03ff5246 = uRam03ff51d2;
      DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
     }
     iVar1 = param_2 * 2;
     *(undefined2 *)(&DAT_03ff5ba2 + iVar1) = 0;
     *(undefined2 *)(&DAT_03ff5b94 + iVar1) = 0;
     *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
     bVar6 = 1;
    }
    else {
     iVar1 = param_2 * 2;
     if (*(short *)(&DAT_03ff5ba2 + iVar1) < *(short *)(&DAT_0001a22c + iVar1)) {
      bVar6 = 0;
     }
     else {
      *(short *)(&DAT_03ff5ba2 + iVar1) = 0;
      *(undefined2 *)(&DAT_03ff5b94 + iVar1) = 0;
      *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
      bVar6 = 1;
     }
    }
   }
   goto LAB_00051106;
  }
 }
 if (cVar4 == '\x01') {
  if (param_6 == '\0') {
   iVar1 = FUN_0004fafc(iVar1,param_2,param_3,iVar2);
   if (iVar1 == 0) {
    if (param_3 == 0) {
     if (param_2 == 0) {
      DAT_03ff522e = CONCAT11(DAT_03ff51ad,DAT_03ff51ae);
      vehicle_speed_inf = DAT_03ff522e / 100;
      DAT_03ff5228 = DAT_03ff51b3;
      DAT_03ff51f3 = (undefined1)(((int)DAT_03ff51b4 & 0x30U) >> 4);
      DAT_03ff522c = vehicle_speed_inf;
     }
     else if (param_2 == 1) {
      DAT_03ff5245 = (bRam03ff51b7 & 0x20) != 0;
      DAT_03ff5244 = (bRam03ff51b7 & 1) != 0;
      DAT_03ff51f4 = (undefined1)(((int)cRam03ff51bb & 0x30U) >> 4);
     }
     else if (param_2 == 6) {
      DAT_03ff5249 = (bRam03ff51e3 & 1) != 0;
      DAT_03ff51f9 = (undefined1)(((int)cRam03ff51e4 & 0x30U) >> 4);
     }
    }
    else if (param_2 == 2) {
     rx_115_mode = bRam03ff51bd;
     rx_115_torque_request = CONCAT11(uRam03ff51be,uRam03ff51bf) * 2;
     DAT_03ff521c = (bRam03ff51c2 & 0x40) != 0;
     DAT_03ff5220 = (bRam03ff51c2 & 0x20) != 0;
     DAT_03ff521f = (bRam03ff51c2 & 4) != 0;
     DAT_03ff5225 =
        DAT_03ff5225 & 0xfc | (byte)(((int)(char)bRam03ff51c2 & 8U) >> 3) |
        bRam03ff51c2 & 2;
     DAT_03ff521e = (bRam03ff51c2 & 1) != 0;
     if ((bool)DAT_03ff521e) {
      DAT_03ff5221 = 1;
     }
     else {
      DAT_03ff5221 = 0xff;
     }
     DAT_03ff521d = 0;
     DAT_03ff5222 = uRam03ff51c3;
     DAT_03ff51f5 = (undefined1)(((int)cRam03ff51c4 & 0x30U) >> 4);
     rx_115_mode_used = rx_115_mode;
    }
    else if (param_2 == 5) {
     DAT_03ff5233 = (bRam03ff51d9 & 0x40) != 0;
     DAT_03ff5234 = uRam03ff51da;
     DAT_03ff5231 = (bRam03ff51db & 8) != 0;
     DAT_03ff5232 = ((int)(char)bRam03ff51dc & 0x80U) != 0;
     DAT_03ff5230 = (bRam03ff51dc & 0x40) != 0;
     DAT_03ff51f8 = (undefined1)(((int)(char)bRam03ff51dc & 0x30U) >> 4);
    }
    else if (param_2 == 3) {
     DAT_03ff523e = CONCAT11(uRam03ff51c5,uRam03ff51c6);
     DAT_03ff5236 = (bRam03ff51c7 & 0x40) != 0;
     DAT_03ff5239 = (bRam03ff51c7 & 0x20) != 0;
     DAT_03ff5238 = (bRam03ff51c7 & 0x10) != 0;
     DAT_03ff523c = (bRam03ff51c7 & 2) != 0;
     DAT_03ff523a = (bRam03ff51c7 & 1) != 0;
     DAT_03ff5242 = (ushort)bRam03ff51c8 * 10 + -400;
     DAT_03ff5237 = (bRam03ff51c9 & 0x40) != 0;
     DAT_03ff523b = (bRam03ff51c9 & 2) != 0;
     DAT_03ff5235 = (bRam03ff51cc & 0x40) != 0;
     DAT_03ff51f6 = (undefined1)(((int)(char)bRam03ff51cc & 0x30U) >> 4);
     DAT_03ff5240 = DAT_03ff523e;
    }
    else if (param_2 == 4) {
     DAT_03ff5248 = uRam03ff51cd;
     DAT_03ff5247 = uRam03ff51ce;
     DAT_03ff5246 = uRam03ff51d2;
     DAT_03ff51f7 = (undefined1)(((int)cRam03ff51d3 & 0x30U) >> 4);
    }
    iVar1 = param_2 * 2;
    *(undefined2 *)(&DAT_03ff5ba2 + iVar1) = 0;
    *(undefined2 *)(&DAT_03ff5202 + iVar1) = 0;
    bVar6 = (*(short *)(&DAT_0001a23a + iVar1) <= *(short *)(&DAT_03ff5b94 + iVar1)) *
        '\x10' + 1;
   }
   else {
    iVar2 = param_2 * 2;
    if (iVar1 == 1) {
     if (*(short *)(&DAT_0001a21e + iVar2) <= *(short *)(&DAT_03ff5ba2 + iVar2)) {
      bVar6 = 4;
     }
    }
    else {
     *(short *)(&DAT_03ff5ba2 + iVar2) = 0;
     uVar5 = *(ushort *)(&DAT_03ff5202 + iVar2) + 1;
     *(ushort *)(&DAT_03ff5202 + iVar2) = uVar5;
     if (*(ushort *)(&DAT_0001a256 + iVar2) <= uVar5) {
      bVar6 = 4;
     }
    }
   }
  }
  else {
   bVar6 = 4;
  }
 }
 else {
  bVar6 = 0x61;
 }
LAB_00051106:
 (&DAT_03ff51ec)[param_2] = bVar6;
 uVar3 = FUN_0004f72c(bVar6 & 0xf,(&DAT_03ff51e5)[param_2]);
 (&DAT_03ff51e5)[param_2] = uVar3;
 return;
}

/* ---- can_tx_tunnel at 0x4f508, called by: can_and_limits_task */
/* [verified] (id, length, data): puts a frame into the BECM tunnel buffer */

void can_tx_tunnel(short param_1,char param_2,int param_3)

{
 int iVar1;
 int iVar2;
 int iVar3;
 int iVar4;
 undefined4 uVar5;
 int iVar6;
 int iVar7;
 byte *pbVar8;
 
 iVar2 = (int)param_1;
 iVar3 = (int)param_2;
 iVar4 = tunnel_tx_route();
 if (iVar4 == 1) {
  FUN_00060db4(iVar2,iVar3,param_3);
 }
 else if (iVar4 == 2) {
  uVar5 = tunnel_tx_offset(iVar2);
  iVar2 = FUN_0004c394(uVar5,0x28);
  if (8 < iVar3) {
   iVar3 = 8;
  }
  if (0 < iVar3) {
   iVar4 = 0;
   do {
    iVar6 = iVar2 + iVar4;
    pbVar8 = (byte *)(param_3 + iVar4);
    iVar4 = iVar4 + 1;
    becm_tunnel_tx_payload[iVar6] = *pbVar8;
   } while (iVar4 < iVar3);
  }
 }
 else if (iVar4 == 3) {
  uVar5 = tunnel_tx_offset(iVar2);
  iVar6 = FUN_0004c394(uVar5,0x28);
  iVar4 = iVar3;
  if (8 < iVar3) {
   iVar4 = 8;
  }
  iVar7 = 0;
  if (0 < iVar4) {
   do {
    iVar1 = iVar6 + iVar7;
    pbVar8 = (byte *)(param_3 + iVar7);
    iVar7 = iVar7 + 1;
    becm_tunnel_tx_payload[iVar1] = *pbVar8;
   } while (iVar7 < iVar4);
  }
  FUN_00060db4(iVar2,iVar3,param_3);
 }
 return;
}

/* ---- tunnel_tx_offset at 0x607a8, called by: FUN_0004f4c0, can_tx_tunnel */
/* [verified] 0x111=0, 0x141=8, 0x19C=16, 0x143=24 */

undefined4 tunnel_tx_offset(short param_1)

{
 undefined4 uVar1;
 
 if (param_1 == 0x111) {
  uVar1 = 0;
 }
 else if (param_1 == 0x141) {
  uVar1 = 8;
 }
 else if (param_1 == 0x143) {
  uVar1 = 0x18;
 }
 else if (param_1 == 0x19c) {
  uVar1 = 0x10;
 }
 else {
  uVar1 = 0x20;
 }
 return uVar1;
}

/* ---- tunnel_tx_route at 0x607e8, called by: can_tx_tunnel */
/* [verified] 2 = send through the BECM tunnel */

undefined4 tunnel_tx_route(short param_1)

{
 undefined4 uVar1;
 
 if ((((param_1 == 0x111) || (param_1 == 0x141)) || (param_1 == 0x19c)) || (param_1 == 0x143)) {
  uVar1 = 2;
 }
 else {
  uVar1 = 0;
 }
 return uVar1;
}

/* ---- becm_uart_task at 0x27350, called by: FUN_00040650, hardware_init_inf */
/* [verified] UARTC1 link to the battery ECU (BECM): 5 byte status frame and frame tunnel */

void becm_uart_task(void)

{
 bool bVar1;
 bool bVar2;
 undefined2 uVar3;
 ushort uVar4;
 short sVar5;
 char cVar6;
 bool bVar7;
 uint uVar8;
 undefined *puVar9;
 undefined *puVar10;
 int iVar11;
 undefined **ppuVar12;
 undefined **ppuVar13;
 byte *pbVar14;
 undefined *puVar15;
 undefined *puVar16;
 undefined *puVar17;
 undefined *puVar18;
 undefined *puVar19;
 byte bVar20;
 undefined *puVar21;
 undefined *puVar22;
 uint uVar23;
 undefined *puVar24;
 uint uVar25;
 uint uVar26;
 uint uVar27;
 uint uVar28;
 uint uVar29;
 uint uVar30;
 byte *pbVar31;
 uint uVar32;
 byte bVar33;
 int iStack_30;
 
 bVar20 = reg_fault_latch_inf;
 if ((bVar20 & 0x80) != 0) {
  DAT_03ffbf7b = 8;
  bVar20 = reg_pwm_output_enable_inf;
  reg_pwm_output_enable_inf = bVar20 & 0xfd;
 }
 uVar4 = DAT_fffff710;
 iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
 if (uVar4 / 10 < (uint)DAT_03ffbf78) {
  iVar11 = iVar11 + 0x1999;
 }
 if (799 < iVar11) {
  DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
  becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
  becm_uart_tx_frame[2] = 0;
  becm_uart_tx_frame[3] = DAT_03ffbf7b;
  becm_uart_tx_frame[1] = 5;
  becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
  uVar4 = DAT_fffff33e;
  if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
   bVar1 = true;
  }
  else {
   bVar1 = false;
  }
  if (!bVar1) {
   DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
  }
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 & 0xbf;
  __enable_irq();
  uVar4 = DAT_fffff33e;
  DAT_fffff33e = uVar4 & 0xfffe;
  DAT_fffff336 = 0xffffa18;
  DAT_fffff332 = 8;
  DAT_fffff330 = 0x4e;
  DAT_fffff33a = 0x8fff40ad;
  DAT_fffff334 = 4;
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 | 0x40;
  __enable_irq();
  uVar4 = DAT_fffff33e;
  DAT_fffff33e = uVar4 | 1;
  DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
  uVar4 = DAT_fffff710;
  DAT_03ffbf78 = uVar4 / 10;
 }
 bVar20 = DAT_fffffa14;
 bVar33 = (bVar20 & 1) != 0;
 if ((bVar20 & 4) != 0) {
  bVar33 = bVar33 | 2;
 }
 if ((bVar20 & 2) != 0) {
  bVar33 = bVar33 | 4;
 }
 if (bVar33 == 0) {
  if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
   uVar3 = DAT_fffff324;
   uVar4 = DAT_fffff32e;
   if ((uVar4 & 1) == 0) {
    uVar8 = 0x94;
   }
   else {
    uVar8 = 0x94 - (byte)uVar3 & 0xff;
   }
   uVar23 = (uint)(byte)DAT_03ff4016;
   if (4 < uVar8) {
    uVar8 = uVar8 - 1;
    uVar25 = uVar8 & 0xff;
    bVar1 = false;
    if ((int)uVar23 <= (int)uVar8) {
     do {
      pbVar31 = &DAT_03ff4018 + uVar8;
      if (0x7f < *pbVar31) {
       if (1 < (int)((uVar25 - uVar8) + 1)) {
        uVar26 = (uint)(byte)(&DAT_03ff4019)[uVar8];
        if (((uVar26 == 0x3c) || (uVar26 == 5)) &&
          ((int)uVar26 <= (int)((uVar25 - uVar8) + 1))) {
         iVar11 = 0;
         bVar20 = 0;
         bVar2 = false;
         pbVar14 = pbVar31;
         if (uVar26 != 0) {
          do {
           if (pbVar14[1] != *pbVar14) {
            bVar2 = true;
           }
           bVar20 = bVar20 + *pbVar14;
           pbVar14 = pbVar14 + 1;
           iVar11 = iVar11 + 1;
          } while (iVar11 < (int)uVar26);
         }
         bVar7 = false;
         if (((bVar20 & 0x7f) == 0) && (bVar2)) {
          bVar7 = true;
         }
         if (bVar7) {
          if (((*pbVar31 != DAT_03ff40b1) && (0x7f < *pbVar31)) &&
            (DAT_03ffbf7b == 1)) {
           sVar5 = DAT_fffff5e6;
           DAT_fffff5d8 = sVar5 + 8000;
          }
          DAT_03ff40b1 = *pbVar31;
          DAT_03ff40b2 = (&DAT_03ff401a)[uVar8];
          DAT_03ff4016 = (short)uVar8 + (ushort)(byte)(&DAT_03ff4019)[uVar8];
          DAT_03ff40b3 = (&DAT_03ff401b)[uVar8];
          bVar1 = true;
         }
        }
       }
       uVar25 = uVar8 & 0xff;
      }
      uVar8 = uVar8 - 1;
     } while (((int)uVar23 <= (int)uVar8) && (!bVar1));
    }
   }
  }
 }
 else {
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 & 0xdf;
  __enable_irq();
  uVar4 = DAT_fffff32e;
  DAT_fffff32e = uVar4 & 0xfffe;
  bVar20 = DAT_fffff1ce;
  DAT_fffff1ce = bVar20 & 0x7f;
  DAT_fffff32a = 0xffffa16;
  DAT_fffff322 = 0x20;
  DAT_fffff320 = 0x4d;
  DAT_fffff326 = 0x8fff4018;
  DAT_fffff324 = 0x94;
  uVar4 = DAT_fffff32e;
  DAT_fffff32e = uVar4 | 1;
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 | 0x20;
  __enable_irq();
  DAT_03ff4016 = 0;
 }
 iStack_30 = 0;
 ppuVar12 = (undefined **)0x0;
 uVar8 = 0;
 puVar9 = (undefined *)0x0;
 puVar10 = (undefined *)0x0;
 do {
  puVar17 = *ppuVar12;
  puVar24 = ppuVar12[1];
  puVar21 = ppuVar12[2];
  puVar19 = ppuVar12[3];
  puVar15 = ppuVar12[4];
  puVar22 = ppuVar12[5];
  ppuVar13 = ppuVar12 + 7;
  puVar18 = ppuVar12[6];
  ppuVar12 = ppuVar12 + 8;
  puVar16 = *ppuVar13;
  puVar10 = puVar16 + (int)(puVar18 +
               (int)(puVar22 +
                 (int)(puVar15 +
                    (int)(puVar19 +
                      (int)(puVar21 +
                         (int)(puVar24 +
                           (int)(puVar17 +
                              (int)(puVar10 +
                                ((uint)puVar16 >> 0x18) +
                                ((uint)puVar16 >> 0x10) +
                                ((uint)puVar16 >> 8) +
                                ((uint)puVar18 >> 0x18) +
                                ((uint)puVar18 >> 0x10) +
                                ((uint)puVar18 >> 8) +
                                ((uint)puVar22 >> 0x18) +
                                ((uint)puVar22 >> 0x10) +
                                ((uint)puVar22 >> 8) +
                                ((uint)puVar15 >> 0x18) +
                                ((uint)puVar15 >> 0x10) +
                                ((uint)puVar15 >> 8) +
                                ((uint)puVar19 >> 0x18) +
                                ((uint)puVar19 >> 0x10) +
                                ((uint)puVar19 >> 8) +
                                ((uint)puVar21 >> 0x18) +
                                ((uint)puVar21 >> 0x10) +
                                ((uint)puVar21 >> 8) +
                                ((uint)puVar24 >> 0x18) +
                                ((uint)puVar24 >> 0x10) +
                                ((uint)puVar24 >> 8) +
                                ((uint)puVar17 >> 0x18) +
                                ((uint)puVar17 >> 0x10) +
                                ((uint)puVar17 >> 8)))))))));
 } while (ppuVar12 < &PTR_PTR_00010000);
 bVar20 = reg_fault_latch_inf;
 if ((bVar20 & 0x80) != 0) {
  DAT_03ffbf7b = 8;
  bVar20 = reg_pwm_output_enable_inf;
  reg_pwm_output_enable_inf = bVar20 & 0xfd;
 }
 uVar4 = DAT_fffff710;
 iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
 if (uVar4 / 10 < (uint)DAT_03ffbf78) {
  iVar11 = iVar11 + 0x1999;
 }
 if (799 < iVar11) {
  DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
  becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
  becm_uart_tx_frame[2] = 0;
  becm_uart_tx_frame[3] = DAT_03ffbf7b;
  becm_uart_tx_frame[1] = 5;
  becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
  uVar4 = DAT_fffff33e;
  if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
   bVar1 = true;
  }
  else {
   bVar1 = false;
  }
  if (!bVar1) {
   DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
  }
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 & 0xbf;
  __enable_irq();
  uVar4 = DAT_fffff33e;
  DAT_fffff33e = uVar4 & 0xfffe;
  DAT_fffff336 = 0xffffa18;
  DAT_fffff332 = 8;
  DAT_fffff330 = 0x4e;
  DAT_fffff33a = 0x8fff40ad;
  DAT_fffff334 = 4;
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 | 0x40;
  __enable_irq();
  uVar4 = DAT_fffff33e;
  DAT_fffff33e = uVar4 | 1;
  DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
  uVar4 = DAT_fffff710;
  DAT_03ffbf78 = uVar4 / 10;
 }
 bVar20 = DAT_fffffa14;
 bVar33 = (bVar20 & 1) != 0;
 if ((bVar20 & 4) != 0) {
  bVar33 = bVar33 | 2;
 }
 if ((bVar20 & 2) != 0) {
  bVar33 = bVar33 | 4;
 }
 if (bVar33 == 0) {
  if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
   uVar3 = DAT_fffff324;
   uVar4 = DAT_fffff32e;
   if ((uVar4 & 1) == 0) {
    uVar23 = 0x94;
   }
   else {
    uVar23 = 0x94 - (byte)uVar3 & 0xff;
   }
   uVar25 = (uint)(byte)DAT_03ff4016;
   if (4 < uVar23) {
    uVar23 = uVar23 - 1;
    uVar26 = uVar23 & 0xff;
    bVar1 = false;
    if ((int)uVar25 <= (int)uVar23) {
     do {
      pbVar31 = &DAT_03ff4018 + uVar23;
      if (0x7f < *pbVar31) {
       if (1 < (int)((uVar26 - uVar23) + 1)) {
        uVar27 = (uint)(byte)(&DAT_03ff4019)[uVar23];
        if (((uVar27 == 0x3c) || (uVar27 == 5)) &&
          ((int)uVar27 <= (int)((uVar26 - uVar23) + 1))) {
         iVar11 = 0;
         bVar20 = 0;
         bVar2 = false;
         pbVar14 = pbVar31;
         if (uVar27 != 0) {
          do {
           if (pbVar14[1] != *pbVar14) {
            bVar2 = true;
           }
           bVar20 = bVar20 + *pbVar14;
           pbVar14 = pbVar14 + 1;
           iVar11 = iVar11 + 1;
          } while (iVar11 < (int)uVar27);
         }
         bVar7 = false;
         if (((bVar20 & 0x7f) == 0) && (bVar2)) {
          bVar7 = true;
         }
         if (bVar7) {
          if (((DAT_03ff40b1 != *pbVar31) && (0x7f < *pbVar31)) &&
            (DAT_03ffbf7b == 1)) {
           sVar5 = DAT_fffff5e6;
           DAT_fffff5d8 = sVar5 + 8000;
          }
          DAT_03ff40b1 = *pbVar31;
          DAT_03ff40b2 = (&DAT_03ff401a)[uVar23];
          DAT_03ff4016 = (short)uVar23 + (ushort)(byte)(&DAT_03ff4019)[uVar23];
          DAT_03ff40b3 = (&DAT_03ff401b)[uVar23];
          bVar1 = true;
         }
        }
       }
       uVar26 = uVar23 & 0xff;
      }
      uVar23 = uVar23 - 1;
     } while (((int)uVar25 <= (int)uVar23) && (!bVar1));
    }
   }
  }
 }
 else {
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 & 0xdf;
  __enable_irq();
  uVar4 = DAT_fffff32e;
  DAT_fffff32e = uVar4 & 0xfffe;
  bVar20 = DAT_fffff1ce;
  DAT_fffff1ce = bVar20 & 0x7f;
  DAT_fffff32a = 0xffffa16;
  DAT_fffff322 = 0x20;
  DAT_fffff320 = 0x4d;
  DAT_fffff326 = 0x8fff4018;
  DAT_fffff324 = 0x94;
  uVar4 = DAT_fffff32e;
  DAT_fffff32e = uVar4 | 1;
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 | 0x20;
  __enable_irq();
  DAT_03ff4016 = 0;
 }
 for (; ppuVar12 < &UNK_0007bfff; ppuVar12 = ppuVar12 + 8) {
  if (((uint)ppuVar12 & 0xffff) == 0) {
   (&DAT_03ff5bfe)[iStack_30] = (char)puVar10;
   iStack_30 = iStack_30 + 1;
   bVar20 = reg_fault_latch_inf;
   puVar10 = (undefined *)0x0;
   if ((bVar20 & 0x80) != 0) {
    DAT_03ffbf7b = 8;
    bVar20 = reg_pwm_output_enable_inf;
    reg_pwm_output_enable_inf = bVar20 & 0xfd;
   }
   uVar4 = DAT_fffff710;
   iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
   if (uVar4 / 10 < (uint)DAT_03ffbf78) {
    iVar11 = iVar11 + 0x1999;
   }
   if (799 < iVar11) {
    DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
    becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
    becm_uart_tx_frame[2] = 0;
    becm_uart_tx_frame[3] = DAT_03ffbf7b;
    becm_uart_tx_frame[1] = 5;
    becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
    uVar4 = DAT_fffff33e;
    if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
     bVar1 = true;
    }
    else {
     bVar1 = false;
    }
    if (!bVar1) {
     DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
    }
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xbf;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 & 0xfffe;
    DAT_fffff336 = 0xffffa18;
    DAT_fffff332 = 8;
    DAT_fffff330 = 0x4e;
    DAT_fffff33a = 0x8fff40ad;
    DAT_fffff334 = 4;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x40;
    __enable_irq();
    uVar4 = DAT_fffff33e;
    DAT_fffff33e = uVar4 | 1;
    DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
    uVar4 = DAT_fffff710;
    DAT_03ffbf78 = uVar4 / 10;
   }
   bVar20 = DAT_fffffa14;
   bVar33 = (bVar20 & 1) != 0;
   if ((bVar20 & 4) != 0) {
    bVar33 = bVar33 | 2;
   }
   if ((bVar20 & 2) != 0) {
    bVar33 = bVar33 | 4;
   }
   if (bVar33 == 0) {
    if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
     uVar3 = DAT_fffff324;
     uVar4 = DAT_fffff32e;
     if ((uVar4 & 1) == 0) {
      uVar23 = 0x94;
     }
     else {
      uVar23 = 0x94 - (byte)uVar3 & 0xff;
     }
     uVar25 = (uint)(byte)DAT_03ff4016;
     if (4 < uVar23) {
      uVar23 = uVar23 - 1;
      uVar26 = uVar23 & 0xff;
      bVar1 = false;
      if ((int)uVar25 <= (int)uVar23) {
       do {
        pbVar31 = &DAT_03ff4018 + uVar23;
        if (0x7f < *pbVar31) {
         if (1 < (int)((uVar26 - uVar23) + 1)) {
          uVar27 = (uint)(byte)(&DAT_03ff4019)[uVar23];
          if (((uVar27 == 0x3c) || (uVar27 == 5)) &&
            ((int)uVar27 <= (int)((uVar26 - uVar23) + 1))) {
           iVar11 = 0;
           bVar20 = 0;
           bVar2 = false;
           pbVar14 = pbVar31;
           if (uVar27 != 0) {
            do {
             if (pbVar14[1] != *pbVar14) {
              bVar2 = true;
             }
             bVar20 = bVar20 + *pbVar14;
             pbVar14 = pbVar14 + 1;
             iVar11 = iVar11 + 1;
            } while (iVar11 < (int)uVar27);
           }
           bVar7 = false;
           if (((bVar20 & 0x7f) == 0) && (bVar2)) {
            bVar7 = true;
           }
           if (bVar7) {
            if (((DAT_03ff40b1 != *pbVar31) && (0x7f < *pbVar31)) &&
              (DAT_03ffbf7b == 1)) {
             sVar5 = DAT_fffff5e6;
             DAT_fffff5d8 = sVar5 + 8000;
            }
            DAT_03ff40b1 = *pbVar31;
            DAT_03ff40b2 = (&DAT_03ff401a)[uVar23];
            DAT_03ff4016 = (short)uVar23 + (ushort)(byte)(&DAT_03ff4019)[uVar23]
            ;
            DAT_03ff40b3 = (&DAT_03ff401b)[uVar23];
            bVar1 = true;
           }
          }
         }
         uVar26 = uVar23 & 0xff;
        }
        uVar23 = uVar23 - 1;
       } while (((int)uVar25 <= (int)uVar23) && (!bVar1));
      }
     }
    }
   }
   else {
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 & 0xdf;
    __enable_irq();
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 & 0xfffe;
    bVar20 = DAT_fffff1ce;
    DAT_fffff1ce = bVar20 & 0x7f;
    DAT_fffff32a = 0xffffa16;
    DAT_fffff322 = 0x20;
    DAT_fffff320 = 0x4d;
    DAT_fffff326 = 0x8fff4018;
    DAT_fffff324 = 0x94;
    uVar4 = DAT_fffff32e;
    DAT_fffff32e = uVar4 | 1;
    __disable_irq();
    bVar20 = DAT_fffffa10;
    DAT_fffffa10 = bVar20 | 0x20;
    __enable_irq();
    DAT_03ff4016 = 0;
   }
  }
  puVar24 = *ppuVar12;
  uVar32 = (uint)puVar24 >> 0x10;
  puVar22 = ppuVar12[1];
  uVar30 = (uint)puVar22 >> 0x10;
  puVar21 = ppuVar12[2];
  uVar29 = (uint)puVar21 >> 0x10;
  puVar19 = ppuVar12[3];
  uVar28 = (uint)puVar19 >> 0x10;
  puVar18 = ppuVar12[4];
  uVar27 = (uint)puVar18 >> 0x10;
  puVar17 = ppuVar12[5];
  uVar26 = (uint)puVar17 >> 0x10;
  puVar16 = ppuVar12[6];
  uVar25 = (uint)puVar16 >> 0x10;
  puVar15 = ppuVar12[7];
  uVar23 = (uint)puVar15 >> 0x10;
  puVar9 = puVar15 + (int)(puVar16 +
              (int)(puVar17 +
                 (int)(puVar18 +
                   (int)(puVar19 +
                      (int)(puVar21 +
                        (int)(puVar22 +
                           (int)(puVar24 +
                             (int)(puVar9 + uVar23 + uVar25 + uVar26 + 
                         uVar27 + uVar28 + uVar29 + uVar30 + uVar32))))))))
  ;
  uVar8 = uVar23 ^ uVar8 ^ (uint)puVar24 ^ uVar32 ^ (uint)puVar22 ^ uVar30 ^ (uint)puVar21 ^
           uVar29 ^ (uint)puVar19 ^ uVar28 ^ (uint)puVar18 ^ uVar27 ^ (uint)puVar17 ^
           uVar26 ^ (uint)puVar16 ^ uVar25 ^ (uint)puVar15;
  puVar10 = puVar15 + (int)(puVar16 +
               (int)(puVar17 +
                 (int)(puVar18 +
                    (int)(puVar19 +
                      (int)(puVar21 +
                         (int)(puVar22 +
                           (int)(puVar24 +
                              (int)(puVar10 +
                                ((uint)puVar15 >> 0x18) +
                                uVar23 + ((uint)puVar15 >> 8) +
                                ((uint)puVar16 >> 0x18) +
                                uVar25 + ((uint)puVar16 >> 8) +
                                ((uint)puVar17 >> 0x18) +
                                uVar26 + ((uint)puVar17 >> 8) +
                                ((uint)puVar18 >> 0x18) +
                                uVar27 + ((uint)puVar18 >> 8) +
                                ((uint)puVar19 >> 0x18) +
                                uVar28 + ((uint)puVar19 >> 8) +
                                ((uint)puVar21 >> 0x18) +
                                uVar29 + ((uint)puVar21 >> 8) +
                                ((uint)puVar22 >> 0x18) +
                                uVar30 + ((uint)puVar22 >> 8) +
                                ((uint)puVar24 >> 0x18) +
                                uVar32 + ((uint)puVar24 >> 8))))))))
               );
 }
 (&DAT_03ff5bfe)[iStack_30] = (char)puVar10;
 bVar20 = reg_fault_latch_inf;
 if ((bVar20 & 0x80) != 0) {
  DAT_03ffbf7b = 8;
  bVar20 = reg_pwm_output_enable_inf;
  reg_pwm_output_enable_inf = bVar20 & 0xfd;
 }
 uVar4 = DAT_fffff710;
 iVar11 = uVar4 / 10 - (uint)DAT_03ffbf78;
 if (uVar4 / 10 < (uint)DAT_03ffbf78) {
  iVar11 = iVar11 + 0x1999;
 }
 if (799 < iVar11) {
  DAT_03ffbf7a = DAT_03ffbf7a + 1 & 0xf;
  becm_uart_tx_frame[0] = DAT_03ffbf7a | 0x80;
  becm_uart_tx_frame[2] = 0;
  becm_uart_tx_frame[3] = DAT_03ffbf7b;
  becm_uart_tx_frame[1] = 5;
  becm_uart_tx_frame[4] = -(becm_uart_tx_frame[0] + 5 + DAT_03ffbf7b) & 0x7f;
  uVar4 = DAT_fffff33e;
  if (((uVar4 & 1) == 0) && (cVar6 = DAT_fffffa14, ((int)cVar6 & 0x80U) == 0)) {
   bVar1 = true;
  }
  else {
   bVar1 = false;
  }
  if (!bVar1) {
   DAT_03ff5d59 = DAT_03ff5d59 + '\x01';
  }
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 & 0xbf;
  __enable_irq();
  uVar4 = DAT_fffff33e;
  DAT_fffff33e = uVar4 & 0xfffe;
  DAT_fffff336 = 0xffffa18;
  DAT_fffff332 = 8;
  DAT_fffff330 = 0x4e;
  DAT_fffff33a = 0x8fff40ad;
  DAT_fffff334 = 4;
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 | 0x40;
  __enable_irq();
  uVar4 = DAT_fffff33e;
  DAT_fffff33e = uVar4 | 1;
  DAT_fffffa18 = (ushort)becm_uart_tx_frame[0];
  uVar4 = DAT_fffff710;
  DAT_03ffbf78 = uVar4 / 10;
 }
 bVar20 = DAT_fffffa14;
 bVar33 = (bVar20 & 1) != 0;
 if ((bVar20 & 4) != 0) {
  bVar33 = bVar33 | 2;
 }
 if ((bVar20 & 2) != 0) {
  bVar33 = bVar33 | 4;
 }
 if (bVar33 == 0) {
  if ((799 < iVar11) && (DAT_03ffbf7b != 8)) {
   uVar3 = DAT_fffff324;
   uVar4 = DAT_fffff32e;
   if ((uVar4 & 1) == 0) {
    uVar23 = 0x94;
   }
   else {
    uVar23 = 0x94 - (byte)uVar3 & 0xff;
   }
   if (4 < uVar23) {
    uVar23 = uVar23 - 1;
    bVar20 = (byte)DAT_03ff4016;
    if ((int)(uint)bVar20 <= (int)uVar23) {
     uVar25 = uVar23 & 0xff;
     bVar1 = false;
     do {
      pbVar31 = &DAT_03ff4018 + uVar23;
      if (0x7f < *pbVar31) {
       if (1 < (int)((uVar25 - uVar23) + 1)) {
        uVar26 = (uint)(byte)(&DAT_03ff4019)[uVar23];
        if (((uVar26 == 0x3c) || (uVar26 == 5)) &&
          ((int)uVar26 <= (int)((uVar25 - uVar23) + 1))) {
         bVar2 = false;
         bVar33 = 0;
         if (uVar26 != 0) {
          iVar11 = 0;
          pbVar14 = pbVar31;
          do {
           if (pbVar14[1] != *pbVar14) {
            bVar2 = true;
           }
           bVar33 = bVar33 + *pbVar14;
           pbVar14 = pbVar14 + 1;
           iVar11 = iVar11 + 1;
          } while (iVar11 < (int)uVar26);
         }
         bVar7 = false;
         if (((bVar33 & 0x7f) == 0) && (bVar2)) {
          bVar7 = true;
         }
         if (bVar7) {
          if (((DAT_03ff40b1 != *pbVar31) && (0x7f < *pbVar31)) &&
            (DAT_03ffbf7b == 1)) {
           sVar5 = DAT_fffff5e6;
           DAT_fffff5d8 = sVar5 + 8000;
          }
          DAT_03ff40b1 = *pbVar31;
          DAT_03ff40b2 = (&DAT_03ff401a)[uVar23];
          DAT_03ff4016 = (short)uVar23 + (ushort)(byte)(&DAT_03ff4019)[uVar23];
          DAT_03ff40b3 = (&DAT_03ff401b)[uVar23];
          bVar1 = true;
         }
        }
       }
       uVar25 = uVar23 & 0xff;
      }
      uVar23 = uVar23 - 1;
     } while (((int)(uint)bVar20 <= (int)uVar23) && (!bVar1));
    }
   }
  }
 }
 else {
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 & 0xdf;
  __enable_irq();
  uVar4 = DAT_fffff32e;
  DAT_fffff32e = uVar4 & 0xfffe;
  bVar20 = DAT_fffff1ce;
  DAT_fffff1ce = bVar20 & 0x7f;
  DAT_fffff32a = 0xffffa16;
  DAT_fffff322 = 0x20;
  DAT_fffff320 = 0x4d;
  DAT_fffff326 = 0x8fff4018;
  DAT_fffff324 = 0x94;
  uVar4 = DAT_fffff32e;
  DAT_fffff32e = uVar4 | 1;
  __disable_irq();
  bVar20 = DAT_fffffa10;
  DAT_fffffa10 = bVar20 | 0x20;
  __enable_irq();
  DAT_03ff4016 = 0;
 }
 iVar11 = 0;
 DAT_03ff5bf8 = '\0';
 do {
  DAT_03ff5bf8 = DAT_03ff5bf8 + (&DAT_03ff5bfe)[iVar11] + (&DAT_03ff5bff)[iVar11];
  iVar11 = iVar11 + 2;
 } while (iVar11 < 8);
 DAT_03ff5bfa = (short)puVar9;
 DAT_03ff5bfc = (short)uVar8;
 return;
}

/* ===== CALIBRATION VALUES USED ===== */


/* ===== GLOBALS USED ===== */
extern byte becm_uart_tx_frame[5]; /* 0x3ff40ac [verified] 0x80|seq, length 5, 0, mode, checksum */
extern byte rx_115_mode; /* 0x3ff5223 [verified] 0x115 byte 0 */
extern byte rx_115_mode_used; /* 0x3ff5224 [verified] */
extern short rx_115_torque_request; /* 0x3ff5226 [verified] 0.01 Nm (0x115 bytes 1-2 are 0.02 Nm) */
extern ushort vehicle_speed_inf; /* 0x3ff522a [inferred] 0x158 bytes 0-1 / 100 */
extern byte becm_tunnel_tx_payload[40]; /* 0x3ff5262 [verified] 0x111 at 0, 0x141 at 8, 0x19C at 16, 0x143 at 24 */
extern byte reg_fault_latch_inf; /* 0xfffff148 [inferred] bit 7 = hardware fault, switches the PWM off */
extern byte reg_pwm_output_enable_inf; /* 0xfffff7e3 [inferred] */
extern undefined bRam03ff51b7;
extern undefined bRam03ff51bd;
extern undefined bRam03ff51c2;
extern undefined bRam03ff51c7;
extern undefined bRam03ff51c8;
extern undefined bRam03ff51c9;
extern undefined bRam03ff51cc;
extern undefined bRam03ff51d9;
extern undefined bRam03ff51db;
extern undefined bRam03ff51dc;
extern undefined bRam03ff51e3;
extern undefined cRam03ff51bb;
extern undefined cRam03ff51c4;
extern undefined cRam03ff51d3;
extern undefined cRam03ff51e4;
extern undefined uRam03ff51be;
extern undefined uRam03ff51bf;
extern undefined uRam03ff51c3;
extern undefined uRam03ff51c5;
extern undefined uRam03ff51c6;
extern undefined uRam03ff51cd;
extern undefined uRam03ff51ce;
extern undefined uRam03ff51d2;
extern undefined uRam03ff51da;

/* ===== OTHER FUNCTIONS CALLED ===== */
void becm_uart_task(void);
void hardware_init_inf(void);
int FUN_0004c394(int param_1,int param_2);
void can_tx_tunnel(short param_1,char param_2,int param_3);
char FUN_0004f72c(char param_1,char param_2);
char FUN_0004fafc(short param_1,undefined1 param_2,char param_3,char param_4);
void can_rx_supervise(short param_1,uint param_2,uint param_3,char param_4,char param_5,char param_6);
void can_and_limits_task(void);
undefined4 tunnel_tx_offset(short param_1);
undefined4 tunnel_tx_route(short param_1);
void FUN_00060db4(void);
