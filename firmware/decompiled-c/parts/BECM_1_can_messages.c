/* BECM_1_can_messages. From 1K101-RBJ-J060. Self-contained part: functions first, then the calibration values and globals they use.
   Included: can_rx_tx_10ms, can_tx_10ms, can_tx_all, can_tx_0x169, build_0x169, can_tx_0x179, build_0x179, can_tx_0x231, build_0x231, can_tx_0x261, build_0x261, can_tx_0x307, build_0x307, can_tx_0x166, build_0x166, can_tx_0x143, can_tx_0x111, can_tx_0x141, can_tx_0x115_to_mcm, can_tx_0x17d_to_mcm, can_tx_0x318_to_mcm, can_send, can_send_route, send_to_mcm_buffer, sio2_send_frame_to_mcm, honda_checksum, split_u16, pack_bits8, can_rx_10ms, can_receive_route, can_rx_i_can_dispatch, can_rx_f_can_dispatch, can_rx_check_inf, rx_0x111, rx_0x115, rx_0x141, rx_0x143, rx_0x158, rx_0x17d, rx_0x19c, rx_0x21e */

/* ===== FUNCTIONS ===== */
/* ---- can_rx_tx_10ms at 0x55d44, called by: can_10ms_isr */
/* [verified]  */

void can_rx_tx_10ms(void)

{
 FUN_00055d54();
 FUN_00055d60();
 can_tx_10ms();
 return;
}

/* ---- can_tx_10ms at 0x55d64, called by: can_rx_tx_10ms */
/* [verified] sends all frames, passes 0x115, 0x17D, 0x318 and 0x179 to the motor ECU over SIO2 */

void can_tx_10ms(void)

{
 can_tx_all();
 FUN_000554c0();
 FUN_00050a50();
 if (DAT_00807fe9 != 0xff) {
  DAT_00807fe9 = DAT_00807fe9 + 1;
 }
 if (4 < DAT_00807fe9) {
  DAT_00807fe9 = 0;
  FUN_0004f150();
 }
 return;
}

/* ---- can_tx_all at 0x514fc, called by: can_tx_10ms */
/* [verified]  */

void can_tx_all(void)

{
 can_tx_0x169();
 can_tx_0x179();
 can_tx_0x231();
 can_tx_0x261();
 can_tx_0x307();
 can_tx_0x111();
 can_tx_0x141();
 can_tx_0x115_to_mcm();
 can_tx_0x17d_to_mcm();
 can_tx_0x318_to_mcm();
 return;
}

/* ---- can_tx_0x169 at 0x50cec, called by: can_tx_all */
/* [verified] 10 ms */

void can_tx_0x169(void)

{
 byte bVar1;
 byte abStack_c [8];
 int iStack_4;
 
 for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
  abStack_c[iStack_4] = 0;
 }
 DAT_00807dea = (byte)((DAT_00807dea + 1) % 4);
 build_0x169(abStack_c);
 bVar1 = honda_checksum(0x169,8,abStack_c);
 abStack_c[7] = abStack_c[7] | bVar1 & 0xf;
 can_send(0x169,8,abStack_c);
 return;
}

/* ---- build_0x169 at 0x50d84, called by: can_tx_0x169 */
/* [verified] B0-1 battery power W, B2-3 charge target W, B4-5 discharge target W */

void build_0x169(undefined1 *param_1)

{
 uint uVar1;
 byte bVar2;
 
 uVar1 = split_u16((uint)tx169_power,param_1 + 1);
 *param_1 = (char)uVar1;
 uVar1 = split_u16((uint)tx169_charge_target,param_1 + 3);
 param_1[2] = (char)uVar1;
 uVar1 = split_u16((uint)tx169_discharge_target,param_1 + 5);
 param_1[4] = (char)uVar1;
 bVar2 = pack_bits8(0,0,0,(int)DAT_00807de7,(int)DAT_00807de6,(int)DAT_00807de8,(int)DAT_00807de9,
           (int)DAT_00807de5);
 param_1[6] = bVar2;
 param_1[7] = (DAT_00807dea & 3) << 4;
 return;
}

/* ---- can_tx_0x179 at 0x50e1c, called by: can_tx_all */
/* [verified] 10 ms */

void can_tx_0x179(void)

{
 byte bVar1;
 byte abStack_c [8];
 int iStack_4;
 
 for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
  abStack_c[iStack_4] = 0;
 }
 DAT_00807df3 = (byte)((DAT_00807df3 + 1) % 4);
 DAT_00807dc7 = FUN_000525b0();
 build_0x179(abStack_c);
 bVar1 = honda_checksum(0x179,8,abStack_c);
 abStack_c[7] = abStack_c[7] | bVar1 & 0xf;
 can_send(0x179,8,abStack_c);
 return;
}

/* ---- build_0x179 at 0x50ec0, called by: can_tx_0x179 */
/* [verified] B0-1 charge limit W (negative), B2-3 discharge limit W, B5 state, B6 flags */

void build_0x179(undefined1 *param_1)

{
 uint uVar1;
 byte bVar2;
 
 uVar1 = split_u16((uint)tx179_charge_limit,param_1 + 1);
 *param_1 = (char)uVar1;
 uVar1 = split_u16((uint)tx179_discharge_limit,param_1 + 3);
 param_1[2] = (char)uVar1;
 bVar2 = pack_bits8(0,(int)DAT_00807dc7,0,0,0,0,0,0);
 param_1[4] = bVar2;
 param_1[5] = tx179_state;
 bVar2 = pack_bits8((int)DAT_00807dee,(int)DAT_00807deb,0,(int)DAT_00807dec,(int)DAT_00807ded,
           (int)DAT_00807df1,(int)DAT_00807df0,(int)DAT_00807def);
 param_1[6] = bVar2;
 bVar2 = pack_bits8((int)DAT_0080795a,(int)DAT_00807958,
           (int)(char)('\x01' - ((DAT_00807df3 & 2) == 0)),
           (int)(char)('\x01' - ((DAT_00807df3 & 1) == 0)),0,0,0,0);
 param_1[7] = bVar2;
 return;
}

/* ---- can_tx_0x231 at 0x5102c, called by: can_tx_all */
/* [verified] every 4th call, 40 ms */

void can_tx_0x231(void)

{
 byte bVar1;
 byte abStack_c [8];
 int iStack_4;
 
 if (DAT_00807e04 < '\x03') {
  DAT_00807e04 = DAT_00807e04 + '\x01';
 }
 else {
  DAT_00807e04 = '\0';
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
   abStack_c[iStack_4] = 0;
  }
  DAT_00807e05 = (byte)((DAT_00807e05 + 1) % 4);
  build_0x231(abStack_c);
  bVar1 = honda_checksum(0x231,7,abStack_c);
  abStack_c[6] = abStack_c[6] | bVar1 & 0xf;
  can_send(0x231,7,abStack_c);
 }
 return;
}

/* ---- build_0x231 at 0x510f4, called by: can_tx_0x231 */
/* [verified] B0 flags, B2-3 SOC 0.01 %, B4-5 DC-DC power W */

void build_0x231(byte *param_1)

{
 byte bVar2;
 uint uVar1;
 
 bVar2 = pack_bits8((int)DAT_00807e00,(int)DAT_00807dfd,(int)DAT_00807e03,(int)DAT_00807dfc,
           (int)DAT_00807e02,(int)DAT_00807e01,(int)DAT_00807dfe,(int)DAT_00807dff);
 *param_1 = bVar2;
 uVar1 = split_u16((uint)(ushort)tx231_soc,param_1 + 3);
 param_1[2] = (byte)uVar1;
 uVar1 = split_u16((uint)tx231_dcdc_power,param_1 + 5);
 param_1[4] = (byte)uVar1;
 param_1[6] = param_1[6] | (DAT_00807e05 & 3) << 4;
 return;
}

/* ---- can_tx_0x261 at 0x51190, called by: can_tx_all */
/* [verified] every 4th call, 40 ms */

void can_tx_0x261(void)

{
 byte bVar1;
 byte abStack_c [8];
 int iStack_4;
 
 if (DAT_00807e06 < '\x03') {
  DAT_00807e06 = DAT_00807e06 + '\x01';
 }
 else {
  DAT_00807e06 = '\0';
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
   abStack_c[iStack_4] = 0;
  }
  DAT_00807e07 = (byte)((DAT_00807e07 + 1) % 4);
  build_0x261(abStack_c);
  bVar1 = honda_checksum(0x261,5,abStack_c);
  abStack_c[4] = abStack_c[4] | bVar1 & 0xf;
  can_send(0x261,5,abStack_c);
 }
 return;
}

/* ---- build_0x261 at 0x51258, called by: can_tx_0x261 */
/* [verified] B0-1 max torque, B2-3 min torque, 0.02 Nm */

void build_0x261(undefined1 *param_1)

{
 uint uVar1;
 
 uVar1 = split_u16((uint)tx261_torque_max,param_1 + 1);
 *param_1 = (char)uVar1;
 uVar1 = split_u16((uint)tx261_torque_min,param_1 + 3);
 param_1[2] = (char)uVar1;
 param_1[4] = (DAT_00807e07 & 3) << 4;
 return;
}

/* ---- can_tx_0x307 at 0x512a4, called by: can_tx_all */
/* [verified] every 10th call, 100 ms */

void can_tx_0x307(void)

{
 int iVar1;
 byte bVar2;
 byte abStack_c [8];
 int iStack_4;
 
 if (DAT_00807e09 < '\t') {
  DAT_00807e09 = DAT_00807e09 + '\x01';
 }
 else {
  DAT_00807e09 = '\0';
  for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
   abStack_c[iStack_4] = 0;
  }
  DAT_00807e0a = (byte)((DAT_00807e0a + 1) % 4);
  iVar1 = sat_0_127((tx307_temperature + 400) / 10);
  DAT_00807e0c = (undefined1)iVar1;
  iVar1 = sat_0_127((int)tx307_usable_soc_width / 100);
  DAT_00807e0b = (undefined1)iVar1;
  build_0x307(abStack_c);
  bVar2 = honda_checksum(0x307,5,abStack_c);
  abStack_c[4] = abStack_c[4] | bVar2 & 0xf;
  can_send(0x307,5,abStack_c);
 }
 return;
}

/* ---- build_0x307 at 0x513b4, called by: can_tx_0x307 */
/* [verified] B0 usable SOC width %, B1 battery temperature degC + 40 (bit 7 = valid), B2-3 rescaled
  SOC 0.01 % */

void build_0x307(byte *param_1)

{
 uint uVar1;
 
 *param_1 = DAT_00807e0b & 0x7f;
 param_1[1] = DAT_00807e0c & 0x7f;
 if (DAT_00807e08 != '\0') {
  param_1[1] = param_1[1] | 0x80;
 }
 uVar1 = split_u16((uint)tx307_soc,param_1 + 3);
 param_1[2] = (byte)uVar1;
 param_1[4] = (DAT_00807e0a & 3) << 4 | param_1[4];
 return;
}

/* ---- can_tx_0x166 at 0x50900, called by: FUN_00050a50 */
/* [verified] F-CAN, 10 ms */

void can_tx_0x166(void)

{
 byte bVar1;
 byte abStack_c [8];
 int iStack_4;
 
 for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
  abStack_c[iStack_4] = 0;
 }
 DAT_00807dca = (byte)((DAT_00807dca + 1) % 4);
 build_0x166(abStack_c);
 bVar1 = honda_checksum(0x166,4,abStack_c);
 abStack_c[3] = abStack_c[3] | bVar1 & 0xf;
 send_f_can(0x166,4,abStack_c);
 return;
}

/* ---- build_0x166 at 0x509a0, called by: can_tx_0x166 */
/* [verified] B0 flags, B1-2 sustained discharge limit W (0x804864) */

void build_0x166(byte *param_1)

{
 byte bVar2;
 uint uVar1;
 
 bVar2 = pack_bits8((int)DAT_00807dc8,(int)DAT_00807dc9,(int)DAT_00807dc6,(int)DAT_00807dc7,0,0,0,0
          );
 *param_1 = bVar2;
 uVar1 = split_u16((uint)tx166_sustained_discharge,param_1 + 2);
 param_1[1] = (byte)uVar1;
 param_1[3] = param_1[3] | (DAT_00807dca & 3) << 4;
 return;
}

/* ---- can_tx_0x143 at 0x507f8, called by: FUN_00050a50 */
/* [verified] F-CAN copy of the motor ECU's 0x143 */

void can_tx_0x143(void)

{
 byte bVar1;
 byte abStack_c [8];
 int iStack_4;
 
 for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
  abStack_c[iStack_4] = 0;
 }
 DAT_00807dc5 = (byte)((DAT_00807dc5 + 1) % 4);
 FUN_00050898(abStack_c);
 bVar1 = honda_checksum(0x143,4,abStack_c);
 abStack_c[3] = abStack_c[3] | bVar1 & 0xf;
 send_f_can(0x143,4,abStack_c);
 return;
}

/* ---- can_tx_0x111 at 0x50a6c, called by: can_tx_all */
/* [verified] relays the motor ECU's 0x111 to I-CAN with a new counter and checksum */

void can_tx_0x111(void)

{
 undefined4 uVar1;
 byte abStack_c [8];
 int iStack_4;
 
 for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
  abStack_c[iStack_4] = 0;
 }
 DAT_00807dd3 = (byte)((DAT_00807dd3 + 1) % 4);
 FUN_00050b0c(abStack_c);
 uVar1 = honda_checksum(0x111,7,abStack_c);
 abStack_c[6] = abStack_c[6] | (byte)uVar1 & 0xf;
 can_send(0x111,7,abStack_c,uVar1);
 return;
}

/* ---- can_tx_0x141 at 0x50bd8, called by: can_tx_all */
/* [verified] relays the motor ECU's 0x141 to I-CAN with a new counter and checksum */

void can_tx_0x141(void)

{
 byte bVar1;
 byte abStack_c [8];
 int iStack_4;
 
 for (iStack_4 = 0; iStack_4 < 8; iStack_4 = iStack_4 + 1) {
  abStack_c[iStack_4] = 0;
 }
 DAT_00807de4 = (byte)((DAT_00807de4 + 1) % 4);
 FUN_00050c78(abStack_c);
 bVar1 = honda_checksum(0x141,8,abStack_c);
 abStack_c[7] = abStack_c[7] | bVar1 & 0xf;
 can_send(0x141,8,abStack_c);
 return;
}

/* ---- can_tx_0x115_to_mcm at 0x50b80, called by: can_tx_all */
/* [verified] passes the PCM's 0x115 to the motor ECU */

void can_tx_0x115_to_mcm(void)

{
 undefined1 auStack_8 [8];
 
 FUN_00050ba4(auStack_8);
 can_send(0x115,8,auStack_8);
 return;
}

/* ---- can_tx_0x17d_to_mcm at 0x50fd4, called by: can_tx_all */
/* [verified]  */

void can_tx_0x17d_to_mcm(void)

{
 undefined1 auStack_8 [8];
 
 FUN_00050ff8(auStack_8);
 can_send(0x17d,8,auStack_8);
 return;
}

/* ---- can_tx_0x318_to_mcm at 0x51430, called by: can_tx_all */
/* [verified]  */

void can_tx_0x318_to_mcm(void)

{
 undefined1 auStack_8 [8];
 
 FUN_00051454(auStack_8);
 can_send(0x318,8,auStack_8);
 return;
}

/* ---- can_send at 0x56764, called by: can_tx_0x111, can_tx_0x115_to_mcm, can_tx_0x141, can_tx_0x169, can_tx_0x179, can_tx_0x17d_to_mcm, can_tx_0x231, can_tx_0x261, can_tx_0x307, can_tx_0x318_to_mcm */
/* [verified] routes a frame: 1 = I-CAN, 2 = motor ECU over SIO2, 3 = both */

void can_send(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
 char cVar1;
 
 cVar1 = can_send_route(param_1);
 if (cVar1 == '\x01') {
  send_i_can(param_1,param_2,param_3);
 }
 else if (cVar1 == '\x02') {
  send_to_mcm_buffer(param_1,param_2,param_3);
 }
 else if (cVar1 == '\x03') {
  send_to_mcm_buffer(param_1,param_2,param_3);
  send_i_can(param_1,param_2,param_3);
 }
 return;
}

/* ---- can_send_route at 0x5152c, called by: can_send */
/* [verified]  */

undefined1 can_send_route(int param_1)

{
 if (param_1 == 0x179) {
  return 3;
 }
 if (param_1 < 0x179) {
  if (param_1 == 0x115) {
   return 2;
  }
  if (param_1 < 0x115) {
   if (param_1 == 0x111) {
    return 1;
   }
  }
  else {
   if (param_1 == 0x141) {
    return 1;
   }
   if (param_1 == 0x169) {
    return 1;
   }
  }
  return 0;
 }
 if (param_1 == 0x261) {
  return 1;
 }
 if (0x260 < param_1) {
  if (param_1 == 0x307) {
   return 1;
  }
  if (param_1 == 0x318) {
   return 2;
  }
  return 0;
 }
 if (param_1 == 0x17d) {
  return 2;
 }
 if (param_1 == 0x231) {
  return 1;
 }
 return 0;
}

/* ---- send_to_mcm_buffer at 0x56880, called by: can_send */
/* [verified]  */

void send_to_mcm_buffer(undefined4 param_1,int param_2,int param_3)

{
 byte bVar2;
 int iVar1;
 int iStack_c;
 
 bVar2 = FUN_000515c8(param_1);
 iVar1 = min((uint)bVar2,0x28);
 if (8 < param_2) {
  param_2 = 8;
 }
 for (iStack_c = 0; iStack_c < param_2; iStack_c = iStack_c + 1) {
  to_mcm_frames[iVar1 + iStack_c] = *(byte *)(iStack_c + param_3);
 }
 return;
}

/* ---- sio2_send_frame_to_mcm at 0x4958c, called by: FUN_0004cb98 */
/* [verified] 60-byte frame */

void sio2_send_frame_to_mcm(undefined4 param_1)

{
 char cVar1;
 int iStack_c;
 char cStack_8;
 byte bStack_4;
 
 sio2_tx_frame[0] = DAT_00809782 | 0x80;
 sio2_tx_frame[2] = 1;
 sio2_tx_frame[3] = FUN_0004828c();
 if (DAT_0080876b == '\x01') {
  FUN_000491b0(param_1,0x80407c);
  bStack_4 = 0x3c;
 }
 else {
  bStack_4 = 5;
 }
 sio2_tx_frame[1] = bStack_4;
 cStack_8 = '\0';
 for (iStack_c = 0; iStack_c < (int)(bStack_4 - 1); iStack_c = iStack_c + 1) {
  cStack_8 = sio2_tx_frame[iStack_c] + cStack_8;
 }
 *(byte *)(bStack_4 + 0x804077) = -cStack_8 & 0x7f;
 cVar1 = FUN_000485d8();
 if (cVar1 == '\0') {
  DAT_00808769 = DAT_00808769 + '\x01';
 }
 FUN_00048568();
 FUN_0004851c(sio2_tx_frame,bStack_4);
 FUN_0004a27c();
 FUN_000485a0(sio2_tx_frame);
 DAT_00809780 = FUN_00048638();
 return;
}

/* ---- honda_checksum at 0x5062c, called by: can_tx_0x111, can_tx_0x141, can_tx_0x143, can_tx_0x166, can_tx_0x169, can_tx_0x179, can_tx_0x231, can_tx_0x261, can_tx_0x307 */
/* [verified] sum of the nibbles of the ID and data + 8, negated */

int honda_checksum(int param_1,int param_2,int param_3)

{
 char cStack_9;
 int iStack_8;
 int iStack_4;
 
 iStack_4 = 0;
 iStack_8 = 0;
 if (8 < param_2) {
  param_2 = 8;
 }
 for (; iStack_8 < param_2; iStack_8 = iStack_8 + 1) {
  iStack_4 = (*(byte *)(iStack_8 + param_3) & 0xf) +
        (uint)(*(byte *)(iStack_8 + param_3) >> 4) + iStack_4;
 }
 cStack_9 = (char)((0x10 - (param_1 % 0x10 +
              ((int)(((uint)(param_1 % 0x100 >> 4) >> 0x1c) + param_1 % 0x100) >> 4) +
              ((int)(((uint)(param_1 % 0x800 >> 8) >> 0x18) + param_1 % 0x800) >> 8) +
              8 + iStack_4) % 0x10) % 0x10);
 return (int)cStack_9;
}

/* ---- split_u16 at 0x5ce84, called by: FUN_00022d80, FUN_00032084, FUN_00032160, FUN_00032464, FUN_000336d8, FUN_00033994, FUN_0003406c, FUN_00034330, FUN_00034b00, FUN_00034ba8, FUN_00034e5c, FUN_00036f50 and 27 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified] big-endian: returns the high byte, stores the low byte */

uint split_u16(uint value,byte *low)

{
 *low = (byte)value;
 return (value & 0xff00) >> 8;
}

/* ---- pack_bits8 at 0x5d848, called by: FUN_00033994, FUN_00034330, FUN_000346ec, FUN_000397d0, FUN_000398e0, FUN_000399f0, FUN_00039ba0, FUN_00039cc0, FUN_00039d8c, FUN_00059058, FUN_000591a0, build_0x166 and 6 more */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* [verified]  */

byte pack_bits8(int param_1,int param_2,int param_3,int param_4,char param_5,char param_6,
        char param_7,char param_8)

{
 byte bStack_1;
 
 bStack_1 = 0;
 if (param_1 != 0) {
  bStack_1 = 0x80;
 }
 if (param_2 != 0) {
  bStack_1 = bStack_1 | 0x40;
 }
 if (param_3 != 0) {
  bStack_1 = bStack_1 | 0x20;
 }
 if (param_4 != 0) {
  bStack_1 = bStack_1 | 0x10;
 }
 if (param_5 != '\0') {
  bStack_1 = bStack_1 | 8;
 }
 if (param_6 != '\0') {
  bStack_1 = bStack_1 | 4;
 }
 if (param_7 != '\0') {
  bStack_1 = bStack_1 | 2;
 }
 if (param_8 != '\0') {
  bStack_1 = bStack_1 | 1;
 }
 return bStack_1;
}

/* ---- can_rx_10ms at 0x5555c, called by: FUN_00055d54 */
/* [verified] decodes all received frames and their time-outs */

void can_rx_10ms(void)

{
 FUN_0005a7ac();
 FUN_00054a54();
 FUN_000535d4();
 FUN_00053850();
 FUN_00053d6c();
 FUN_0005446c();
 return;
}

/* ---- can_receive_route at 0x53a20, called by: can_receive */
/* [verified] 1 = I-CAN, 2 = from the motor ECU over SIO2 */

undefined1 can_receive_route(int param_1)

{
 if (param_1 != 0x143) {
  if (param_1 < 0x143) {
   if (param_1 == 0x115) {
    return 1;
   }
   if (param_1 < 0x115) {
    if (param_1 != 0x111) {
     return 0;
    }
   }
   else if (param_1 != 0x141) {
    return 0;
   }
  }
  else if (param_1 != 0x19c) {
   if (param_1 < 0x19c) {
    if (param_1 == 0x17d) {
     return 1;
    }
    return 0;
   }
   if (param_1 == 0x24f) {
    return 1;
   }
   if (param_1 == 0x318) {
    return 1;
   }
   return 0;
  }
 }
 return 2;
}

/* ---- can_rx_i_can_dispatch at 0x53af4, called by: FUN_0005b4e0 */
/* [verified]  */

void can_rx_i_can_dispatch(int param_1,undefined4 param_2)

{
 if (param_1 == 7) {
  rx_0x24f(param_2,0x807ed7);
 }
 else if (param_1 < 7) {
  if (param_1 == 5) {
   rx_0x115(param_2,0x807ec7);
  }
  else if (param_1 < 5) {
   if (param_1 == 0) {
    rx_0x143(param_2,&DAT_00807e9f);
   }
  }
  else if (param_1 == 6) {
   rx_0x17d(param_2,0x807ecf);
  }
 }
 else if (param_1 == 9) {
  rx_0x111(param_2,0x807ee7);
 }
 else if (param_1 < 9) {
  if (param_1 == 8) {
   rx_0x318(param_2,0x807edf);
  }
 }
 else if (param_1 == 10) {
  rx_0x141(param_2,0x807eef);
 }
 else if (param_1 == 0xb) {
  rx_0x19c(param_2,0x807ef7);
 }
 return;
}

/* ---- can_rx_f_can_dispatch at 0x536e4, called by: FUN_0005b4e0 */
/* [verified]  */

void can_rx_f_can_dispatch(int param_1,undefined4 param_2)

{
 if (param_1 == 3) {
  rx_0x21e(param_2,0x807eb7);
 }
 else if (param_1 < 3) {
  if (param_1 == 1) {
   rx_0x158(param_2,0x807ea7);
  }
  else if (param_1 == 2) {
   rx_0x191(param_2,0x807eaf);
  }
 }
 else if (param_1 == 0xc) {
  FUN_00054f68(param_2,0x807eff);
 }
 else if (param_1 < 0xc) {
  if (param_1 == 4) {
   rx_0x324(param_2,0x807ebf);
  }
 }
 else if (param_1 == 0xd) {
  FUN_00055330(param_2,0x807f07);
 }
 return;
}

/* ---- can_rx_check_inf at 0x5ac70, called by: FUN_000535d4, FUN_00053850 */
/* [inferred] DLC, checksum, counter and time-out of one frame, returns its status */

undefined1
can_rx_check_inf(undefined4 param_1,int param_2,int param_3,int param_4,char param_5,char param_6)

{
 char cVar1;
 undefined1 uVar2;
 char cStack_8;
 byte bStack_4;
 
 if (param_4 == 0) {
  bStack_4 = 0x11;
  goto LAB_0005b1c4;
 }
 bStack_4 = (&DAT_00807f5a)[param_2];
 if (param_5 == '\0') {
  cStack_8 = (&DAT_00807f78)[param_3];
 }
 else {
  cStack_8 = '\x05';
 }
 if (bStack_4 == 4) {
  if (cStack_8 == '\x01') {
   if (param_6 == '\0') {
    cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
    if (cVar1 == '\0') {
     FUN_0005b4e0(param_2,1,param_3);
     *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
     *(undefined2 *)(&DAT_00808404 + param_2 * 2) = 0;
     *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
     bStack_4 = 1;
    }
    else if (cVar1 == '\x01') {
     if (*(short *)(&DAT_000151fc + param_2 * 2) <= *(short *)(&DAT_00808420 + param_2 * 2)) {
      (&DAT_00807f68)[param_2] = 1;
      bStack_4 = 8;
     }
    }
    else {
     *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
     *(short *)(&DAT_00807bf6 + param_2 * 2) = *(short *)(&DAT_00807bf6 + param_2 * 2) + 1;
     if (cVar1 == '\x03') {
      if (*(ushort *)(&DAT_0001526c + param_2 * 2) <= *(ushort *)(&DAT_00807bf6 + param_2 * 2)
        ) {
       (&DAT_00807f68)[param_2] = 3;
       bStack_4 = 8;
      }
     }
     else if (*(ushort *)(&DAT_000152a4 + param_2 * 2) <=
          *(ushort *)(&DAT_00807bf6 + param_2 * 2)) {
      (&DAT_00807f68)[param_2] = 2;
      bStack_4 = 8;
     }
    }
   }
   else {
    (&DAT_00807f68)[param_2] = 4;
    bStack_4 = 8;
   }
  }
  else {
   bStack_4 = 0x61;
  }
  goto LAB_0005b1c4;
 }
 if (bStack_4 < 4) {
  if (bStack_4 == 1) {
LAB_0005acd0:
   if (cStack_8 == '\x01') {
    if (param_6 == '\0') {
     cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
     if (cVar1 == '\0') {
      FUN_0005b4e0(param_2,1,param_3);
      *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
      *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
      if (*(short *)(&DAT_00808404 + param_2 * 2) < *(short *)(&DAT_00015250 + param_2 * 2)) {
       bStack_4 = 1;
      }
      else {
       bStack_4 = 0x11;
      }
     }
     else if (cVar1 == '\x01') {
      if (*(short *)(&DAT_00015218 + param_2 * 2) <= *(short *)(&DAT_00808420 + param_2 * 2))
      {
       bStack_4 = 4;
      }
     }
     else {
      *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
      *(short *)(&DAT_00807bf6 + param_2 * 2) = *(short *)(&DAT_00807bf6 + param_2 * 2) + 1;
      if (*(ushort *)(&DAT_00015288 + param_2 * 2) <= *(ushort *)(&DAT_00807bf6 + param_2 * 2)
        ) {
       bStack_4 = 4;
      }
     }
    }
    else {
     bStack_4 = 4;
    }
   }
   else {
    bStack_4 = 0x61;
   }
   goto LAB_0005b1c4;
  }
  if (bStack_4 == 2) {
   if (cStack_8 == '\x01') {
    *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
    bStack_4 = 0;
   }
   else if ((cStack_8 == '\x02') &&
       (cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4), cVar1 == '\0')) {
    FUN_0005b4e0(param_2,1,param_3);
   }
   goto LAB_0005b1c4;
  }
 }
 else {
  if (bStack_4 == 0x11) goto LAB_0005acd0;
  if (bStack_4 < 0x11) {
   if (bStack_4 == 8) {
    FUN_0005b4e0(param_2,0,param_3);
    goto LAB_0005b1c4;
   }
  }
  else if (bStack_4 == 0x61) {
   if (cStack_8 == '\x01') {
    *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
    bStack_4 = 0;
   }
   else if (cStack_8 == '\x04') {
    bStack_4 = 0x61;
   }
   else if (cStack_8 == '\x05') {
    bStack_4 = 2;
   }
   else if (cStack_8 == '\x06') {
    cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
    if (cVar1 == '\0') {
     *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
     FUN_0005b4e0(param_2,1,param_3);
    }
    else if (*(short *)(&DAT_000151fc + param_2 * 2) <= *(short *)(&DAT_00808420 + param_2 * 2))
    {
     FUN_0005b4e0(param_2,0,param_3);
     bStack_4 = 2;
    }
   }
   else {
    FUN_0005b4e0(param_2,0,param_3);
    bStack_4 = 2;
   }
   goto LAB_0005b1c4;
  }
 }
 cVar1 = FUN_0005aab4(param_1,param_2,param_3,param_4);
 if (cVar1 == '\0') {
  FUN_0005b4e0(param_2,1,param_3);
  *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
  *(undefined2 *)(&DAT_00808404 + param_2 * 2) = 0;
  *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
  bStack_4 = 1;
 }
 else if (*(short *)(&DAT_00808420 + param_2 * 2) < *(short *)(&DAT_00015234 + param_2 * 2)) {
  bStack_4 = 0;
 }
 else {
  *(undefined2 *)(&DAT_00808420 + param_2 * 2) = 0;
  *(undefined2 *)(&DAT_00808404 + param_2 * 2) = 0;
  *(undefined2 *)(&DAT_00807bf6 + param_2 * 2) = 0;
  bStack_4 = 1;
 }
LAB_0005b1c4:
 (&DAT_00807f5a)[param_2] = bStack_4;
 uVar2 = FUN_00055810(bStack_4 & 0xf,(&DAT_0080834a)[param_2]);
 (&DAT_0080834a)[param_2] = uVar2;
 return uVar2;
}

/* ---- rx_0x111 at 0x54bb4, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU: rpm, DC-link volts x100, status, state */

void rx_0x111(int param_1,byte *param_2)

{
 int local_8;
 
 if (param_1 == 0) {
  rx111_rpm = 0x7fff;
 }
 else {
  DAT_00807e9c = '\x01' - ((*param_2 & 0x80) == 0);
  rx111_rpm = (*param_2 & 0x7f) * 0x100 + (ushort)param_2[1];
  rx111_dc_volts = *(short *)(param_2 + 2);
  DAT_00807c4e = param_2[4];
  rx111_state = param_2[5];
  DAT_00807f89 = '\x01' - ((param_2[6] & 0x80) == 0);
  DAT_00807f88 = '\x01' - ((param_2[6] & 0x40) == 0);
  DAT_00807f83 = (undefined1)((param_2[6] & 0x30) >> 4);
  for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
   rx111_bytes[local_8] = param_2[local_8];
  }
 }
 return;
}

/* ---- rx_0x115 at 0x54cd4, called by: can_rx_i_can_dispatch */
/* [verified] from the PCM: B0 mode, B1-2 torque request 0.02 Nm, B5 flags, B6 */

void rx_0x115(int param_1,byte *param_2)

{
 int local_8;
 
 if (param_1 != 0) {
  rx115_mode = *param_2;
  rx115_torque_request = *(short *)(param_2 + 1);
  DAT_00807f8c = (param_2[5] & 1) == 1;
  DAT_00807f8b = (param_2[5] & 0x10) == 0x10;
  DAT_00807c6c = (param_2[5] & 0x20) == 0x20;
  DAT_00807c4b = (param_2[5] & 0x40) == 0x40;
  rx115_b6 = param_2[6];
  DAT_00807f7f = (undefined1)((param_2[7] & 0x30) >> 4);
  for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
   rx115_bytes[local_8] = param_2[local_8];
  }
 }
 return;
}

/* ---- rx_0x141 at 0x54e04, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU, passed on */

void rx_0x141(int param_1,int param_2)

{
 int local_4;
 
 if (param_1 != 0) {
  DAT_00807f84 = (undefined1)((*(byte *)(param_2 + 7) & 0x30) >> 4);
  for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
   rx141_bytes[local_4] = *(byte *)(local_4 + param_2);
  }
 }
 return;
}

/* ---- rx_0x143 at 0x54e4c, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU */

void rx_0x143(int param_1,undefined1 *param_2)

{
 int local_4;
 
 if (param_1 != 0) {
  DAT_00807f90 = *param_2;
  DAT_00807f8f = param_2[1];
  DAT_00807c4d = param_2[2];
  DAT_00807e28 = '\x01' - ((param_2[3] & 0x80) == 0);
  DAT_00807f7a = (undefined1)(((byte)param_2[3] & 0x30) >> 4);
  for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
   rx143_bytes[local_4] = param_2[local_4];
  }
 }
 return;
}

/* ---- rx_0x158 at 0x54ef4, called by: can_rx_f_can_dispatch */
/* [verified] F-CAN vehicle speed 0.01 km/h */

void rx_0x158(int param_1,ushort *param_2)

{
 if (param_1 == 0) {
  DAT_00807b20 = 0xff;
 }
 else {
  rx158_speed = *param_2;
  DAT_00807b20 = rx158_speed / 100;
  rx158_speed_kmh = rx158_speed / 100;
  DAT_00807c48 = *(undefined1 *)(param_2 + 3);
  DAT_00807f7b = (undefined1)((*(byte *)((int)param_2 + 7) & 0x30) >> 4);
 }
 return;
}

/* ---- rx_0x17d at 0x54fa0, called by: can_rx_i_can_dispatch */
/* [verified] from the PCM */

void rx_0x17d(int param_1,undefined2 *param_2)

{
 int local_4;
 
 if (param_1 != 0) {
  DAT_00807b24 = *param_2;
  DAT_00807f93 = '\x01' - ((*(byte *)(param_2 + 1) & 0x40) == 0);
  DAT_00807f95 = '\x01' - ((*(byte *)(param_2 + 1) & 0x20) == 0);
  DAT_00807f94 = '\x01' - ((*(byte *)(param_2 + 1) & 0x10) == 0);
  DAT_00807f98 = '\x01' - ((*(byte *)(param_2 + 1) & 2) == 0);
  DAT_00807f96 = '\x01' - ((*(byte *)(param_2 + 1) & 1) == 0);
  DAT_00807b26 = (ushort)*(byte *)((int)param_2 + 3) * 10 + -400;
  DAT_00807f97 = '\x01' - ((*(byte *)(param_2 + 2) & 2) == 0);
  DAT_00807f92 = '\x01' - ((*(byte *)((int)param_2 + 7) & 0x40) == 0);
  DAT_00807f80 = (undefined1)((*(byte *)((int)param_2 + 7) & 0x30) >> 4);
  for (local_4 = 0; local_4 < 8; local_4 = local_4 + 1) {
   rx17d_bytes[local_4] = *(byte *)(local_4 + (int)param_2);
  }
 }
 return;
}

/* ---- rx_0x19c at 0x55140, called by: can_rx_i_can_dispatch */
/* [verified] from the motor ECU: B0-1 temperature (/10), B2-3 DC current 0.01 A, B4-5 */

void rx_0x19c(int param_1,ushort *param_2)

{
 ushort uVar1;
 
 if (param_1 != 0) {
  uVar1 = *param_2;
  if (uVar1 < 0x8000) {
   rx19c_temperature_inf = uVar1 / 10;
  }
  else {
   rx19c_temperature_inf = (short)((int)(uVar1 - 0x10000) / 10);
  }
  rx19c_dc_current = param_2[1];
  DAT_00807b1a = param_2[2];
  DAT_00807f52 = (param_2[3] & 0x8000) == 0x8000;
  DAT_00807f9b = (param_2[3] & 0x4000) == 0x4000;
  DAT_00807f51 = (param_2[3] & 0x2000) == 0x2000;
  DAT_00807f85 = (undefined1)((*(byte *)((int)param_2 + 7) & 0x30) >> 4);
 }
 return;
}

/* ---- rx_0x21e at 0x55278, called by: can_rx_f_can_dispatch */
/* [verified] F-CAN, climate ECU: temperatures and fan flags */

void rx_0x21e(int param_1,int param_2)

{
 if (param_1 != 0) {
  DAT_00807b28 = (ushort)*(byte *)(param_2 + 2) * 10 + -300;
  DAT_00807b2a = (ushort)*(byte *)(param_2 + 3) * 10 + -400;
  DAT_00807f9f = *(byte *)(param_2 + 4) >> 6;
  DAT_00807f9d = '\x01' - ((*(byte *)(param_2 + 4) & 0x20) == 0);
  DAT_00807f9c = '\x01' - ((*(byte *)(param_2 + 4) & 2) == 0);
  DAT_00807f9e = *(byte *)(param_2 + 5) >> 4;
  DAT_00807b2c = (*(byte *)(param_2 + 5) & 0xf) * 100;
  DAT_00807f7d = (undefined1)((*(byte *)(param_2 + 6) & 0x30) >> 4);
 }
 return;
}

/* ===== CALIBRATION VALUES USED ===== */


/* ===== GLOBALS USED ===== */
extern byte sio2_tx_frame[60]; /* 0x804078 [verified] to the motor ECU */
extern short rx111_dc_volts; /* 0x807a38 [verified] 0.01 V */
extern ushort tx166_sustained_discharge; /* 0x807a48 [verified] W */
extern ushort tx169_power; /* 0x807a4a [verified] W */
extern ushort tx169_discharge_target; /* 0x807a4c [verified] W */
extern ushort tx169_charge_target; /* 0x807a4e [verified] W */
extern ushort tx179_discharge_limit; /* 0x807a50 [verified] W */
extern ushort tx179_charge_limit; /* 0x807a52 [verified] W */
extern short tx231_soc; /* 0x807a54 [verified] 0.01 % */
extern ushort tx231_dcdc_power; /* 0x807a56 [verified] W */
extern ushort tx261_torque_max; /* 0x807a58 [verified] 0.02 Nm */
extern ushort tx261_torque_min; /* 0x807a5a [verified] 0.02 Nm */
extern short tx307_usable_soc_width; /* 0x807a5c [verified] 0.01 % */
extern ushort tx307_soc; /* 0x807a5e [verified] 0.01 % */
extern short tx307_temperature; /* 0x807a60 [verified] 0.1 degC */
extern short rx111_rpm; /* 0x807b14 [verified] */
extern short rx19c_dc_current; /* 0x807b16 [verified] 0.01 A */
extern short rx19c_temperature_inf; /* 0x807b18 [inferred] 0.1 degC */
extern short rx115_torque_request; /* 0x807b1c [verified] 0.02 Nm */
extern short rx158_speed_kmh; /* 0x807b1e [verified] km/h */
extern ushort rx158_speed; /* 0x807b22 [verified] 0.01 km/h */
extern byte rx143_bytes[8]; /* 0x807dbd [verified] */
extern byte rx111_bytes[8]; /* 0x807dcb [verified] */
extern byte rx115_bytes[8]; /* 0x807dd4 [verified] */
extern byte rx141_bytes[8]; /* 0x807ddc [verified] */
extern byte tx179_state; /* 0x807df2 [verified] */
extern byte rx17d_bytes[8]; /* 0x807df4 [verified] */
extern byte rx111_state; /* 0x807f8a [verified] */
extern byte rx115_b6; /* 0x807f8d [verified] */
extern byte rx115_mode; /* 0x807f8e [verified] */
extern byte to_mcm_frames[40]; /* 0x807faa [verified] 0x115, 0x17D, 0x318, 0x179, 8 bytes each */

/* ===== OTHER FUNCTIONS CALLED ===== */
void FUN_00032084(void);
void FUN_00032160(void);
void FUN_00032464(void);
void FUN_000336d8(void);
void FUN_00033994(void);
void FUN_0003406c(void);
void FUN_00034330(void);
void FUN_000346ec(void);
void FUN_00034b00(void);
void FUN_00034ba8(void);
void FUN_00034e5c(void);
void can_10ms_isr(void);
undefined1 FUN_0004828c(void);
void FUN_0004851c(word param_1,char param_2);
void FUN_00048568(void);
void FUN_000485a0(void);
bool FUN_000485d8(void);
uint FUN_00048638(void);
void FUN_000491b0(byte *param_1,byte *param_2);
void sio2_send_frame_to_mcm(undefined4 param_1);
void FUN_0004a27c(void);
void send_f_can(int param_1,int param_2,int param_3);
void send_i_can(uint param_1,int param_2,int param_3);
void FUN_0004f150(void);
int honda_checksum(int param_1,int param_2,int param_3);
void can_tx_0x143(void);
void FUN_00050898(byte *param_1);
void can_tx_0x166(void);
void build_0x166(byte *param_1);
void FUN_00050a50(void);
void can_tx_0x111(void);
void FUN_00050b0c(int param_1);
void can_tx_0x115_to_mcm(void);
void FUN_00050ba4(int param_1);
void can_tx_0x141(void);
void FUN_00050c78(int param_1);
void can_tx_0x169(void);
void build_0x169(undefined1 *param_1);
void can_tx_0x179(void);
void build_0x179(undefined1 *param_1);
void can_tx_0x17d_to_mcm(void);
void FUN_00050ff8(int param_1);
void can_tx_0x231(void);
void build_0x231(byte *param_1);
void can_tx_0x261(void);
void build_0x261(undefined1 *param_1);
void can_tx_0x307(void);
void build_0x307(byte *param_1);
void can_tx_0x318_to_mcm(void);
void FUN_00051454(int param_1);
void can_tx_all(void);
undefined1 can_send_route(int param_1);
undefined1 FUN_000515c8(int param_1);
int FUN_000525b0(void);
void FUN_000535d4(void);
void can_rx_f_can_dispatch(int param_1,undefined4 param_2);
void FUN_00053850(void);
undefined1 can_receive_route(int param_1);
void can_rx_i_can_dispatch(int param_1,undefined4 param_2);
void FUN_00053d6c(void);
void FUN_0005446c(void);
void FUN_00054a54(void);
void rx_0x111(int param_1,byte *param_2);
void rx_0x115(int param_1,byte *param_2);
void rx_0x141(int param_1,int param_2);
void rx_0x143(int param_1,undefined1 *param_2);
void rx_0x158(int param_1,ushort *param_2);
void FUN_00054f68(int param_1,int param_2);
void rx_0x17d(int param_1,undefined2 *param_2);
void rx_0x191(int param_1,int param_2);
void rx_0x19c(int param_1,ushort *param_2);
void rx_0x21e(int param_1,int param_2);
void FUN_00055330(int param_1,int param_2);
void rx_0x24f(int param_1,byte *param_2);
void rx_0x318(int param_1,undefined1 *param_2);
void rx_0x324(int param_1,int param_2);
void FUN_000554c0(void);
void can_rx_10ms(void);
undefined1 FUN_00055810(int param_1,int param_2);
void can_rx_tx_10ms(void);
void FUN_00055d54(void);
void FUN_00055d60(void);
void can_tx_10ms(void);
undefined1 can_receive(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void can_send(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void send_to_mcm_buffer(undefined4 param_1,int param_2,int param_3);
void FUN_0005a7ac(void);
undefined1 FUN_0005aab4(undefined4 param_1,int param_2,int param_3,int param_4);
undefined1 can_rx_check_inf(undefined4 param_1,int param_2,int param_3,int param_4,char param_5,char param_6);
void FUN_0005b4e0(undefined4 param_1,undefined4 param_2,int param_3);
uint split_u16(uint value,byte *low);
byte pack_bits8(int param_1,int param_2,int param_3,int param_4,char param_5,char param_6,char param_7,char param_8);
int sat_0_127(int x);
int min(int a,int b);
int max(int a,int b);
