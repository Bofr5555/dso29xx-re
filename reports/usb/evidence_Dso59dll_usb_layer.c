=== 0x1000ff60
void FUN_1000ff60(undefined1 param_1)
{
  thunk_FUN_100103c0(0x88,1,&param_1);
  return;
}
=== 0x1000ffc0
void FUN_1000ffc0(undefined1 param_1)
{
  thunk_FUN_100103c0(0x83,1,&param_1);
  return;
}
=== 0x10010050
uint FUN_10010050(void)
{
  int iVar1;
  uint local_4;
  iVar1 = thunk_FUN_10010350(0x86,1,&local_4);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return local_4 & 0xff;
}
=== 0x10010090
uint FUN_10010090(void)
{
  int iVar1;
  uint local_4;
  iVar1 = thunk_FUN_10010350(0x84,1,&local_4);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return local_4 & 0xff;
}
=== 0x10010190
void FUN_10010190(undefined4 param_1,undefined4 param_2,undefined1 param_3)
{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  local_7 = 0;
  local_5 = 0;
  local_6 = param_3;
  local_8 = 1;
  thunk_FUN_10010620(param_1,param_2,&local_8);
  return;
}
=== 0x100101e0
undefined4 FUN_100101e0(int *param_1)
{
  int iVar1;
  byte local_1;
  iVar1 = thunk_FUN_10010350(0x8e,1,&local_1);
  if (iVar1 == 0) {
    return 0;
  }
  *param_1 = 2 - (uint)((local_1 & 8) != 0);
  return 1;
}
=== 0x10010230
void FUN_10010230(undefined4 param_1,undefined1 param_2)
{
  thunk_FUN_10010430(0x8c,param_1,1,&param_2);
  return;
}
=== 0x10010270
void FUN_10010270(undefined4 param_1,undefined4 param_2)
{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  undefined4 local_4;
  local_8 = 1;
  local_7 = 1;
  local_6 = 0;
  local_5 = 0;
  local_4 = param_2;
  thunk_FUN_10010620(param_1,param_2,&local_8);
  return;
}
=== 0x100102c0
void FUN_100102c0(undefined4 param_1,undefined4 param_2)
{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  undefined4 local_4;
  local_6 = 0;
  local_5 = 0;
  local_8 = 1;
  local_7 = 0x11;
  local_4 = param_2;
  thunk_FUN_10010620(param_1,param_2,&local_8);
  return;
}
=== 0x10010310
void FUN_10010310(undefined4 param_1,uint param_2)
{
  uint uVar1;
  uVar1 = param_2;
  param_2 = 0x40;
  if (uVar1 < 0x41) {
    param_2 = uVar1;
  }
  thunk_FUN_100103c0(0x83,param_2,param_1);
  return;
}
=== 0x100104b0
void FUN_100104b0(undefined4 param_1,undefined4 param_2,undefined1 param_3)
{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  local_8 = 0;
  local_7 = 0;
  local_5 = 0;
  local_6 = param_3;
  thunk_FUN_10010500(param_1,param_2,&local_8);
  return;
}
=== 0x10010930
void FUN_10010930(void)
{
  CloseHandle(DAT_1005f74c);
  return;
}
=== 0x10010950
uint FUN_10010950(undefined4 param_1)
{
  int iVar1;
  short sVar2;
  ushort uVar3;
  uint uVar4;
  undefined1 uVar5;
  int iVar6;
  bool bVar7;
  undefined *puVar8;
  uVar5 = 0xa6;
  if (((char)((uint)param_1 >> 8) == '\0') &&
     ((((sVar2 = (short)param_1, sVar2 == 0xa6 || (sVar2 == 0xb6)) || (sVar2 == 0xc6)) ||
      (sVar2 == 0xd6)))) {
    uVar5 = (undefined1)param_1;
  }
  uVar4 = DAT_10d1ac84 & 0xffff;
  DAT_10d1ac84._0_2_ = (ushort)DAT_10d1ac84 + 1;
  (&DAT_100470a8)[uVar4] = uVar5;
  uVar4 = DAT_10d1ac84 & 0xffff;
  DAT_10d1ac84._0_2_ = (ushort)DAT_10d1ac84 + 1;
  bVar7 = (ushort)DAT_10d1ac84 == 0;
  (&DAT_100470a8)[uVar4] = 0;
  if (bVar7) goto LAB_10010a20;
  if ((ushort)DAT_10d1ac84 < 0x41) {
    puVar8 = &DAT_100470a8;
    uVar4 = DAT_10d1ac84;
LAB_10010a0e:
    thunk_FUN_10010310(puVar8,uVar4 & 0xffff);
  }
  else {
    puVar8 = &DAT_100470a8;
    iVar1 = 0;
    do {
      iVar6 = iVar1;
      thunk_FUN_10010310(puVar8,0x40);
      uVar3 = (ushort)DAT_10d1ac84 - 0x40;
      puVar8 = puVar8 + 0x40;
      DAT_10d1ac84 = CONCAT22(DAT_10d1ac84._2_2_,uVar3);
      iVar1 = iVar6 + 0x40;
    } while (0x40 < uVar3);
    if (uVar3 != 0) {
      puVar8 = &DAT_100470e8 + iVar6;
      uVar4 = (uint)uVar3;
      goto LAB_10010a0e;
    }
  }
  DAT_10d1ac84 = DAT_10d1ac84 & 0xffff0000;
LAB_10010a20:
  uVar4 = thunk_FUN_10010090();
  return uVar4 ^ 0xc0;
}
=== 0x10010a70
void FUN_10010a70(undefined4 param_1,undefined4 param_2,undefined4 param_3)
{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  short sVar4;
  undefined4 uVar5;
  int iVar6;
  undefined *puVar7;
  if ((ushort)DAT_10d1ac84 == 0) goto LAB_10010af5;
  if ((ushort)DAT_10d1ac84 < 0x41) {
    puVar7 = &DAT_100470a8;
    uVar1 = DAT_10d1ac84;
LAB_10010ae3:
    thunk_FUN_10010310(puVar7,uVar1 & 0xffff);
  }
  else {
    puVar7 = &DAT_100470a8;
    iVar2 = 0;
    do {
      iVar6 = iVar2;
      thunk_FUN_10010310(puVar7,0x40);
      uVar3 = (ushort)DAT_10d1ac84 - 0x40;
      puVar7 = puVar7 + 0x40;
      DAT_10d1ac84 = CONCAT22(DAT_10d1ac84._2_2_,uVar3);
      iVar2 = iVar6 + 0x40;
    } while (0x40 < uVar3);
    if (uVar3 != 0) {
      puVar7 = &DAT_100470e8 + iVar6;
      uVar1 = (uint)uVar3;
      goto LAB_10010ae3;
    }
  }
  DAT_10d1ac84 = DAT_10d1ac84 & 0xffff0000;
LAB_10010af5:
  sVar4 = (short)param_1;
  if ((((sVar4 == 0xa6) || (sVar4 == 0xb6)) || (sVar4 == 0xc6)) || (uVar5 = 0xa6, sVar4 == 0xd6)) {
    uVar5 = param_1;
  }
  thunk_FUN_1000ffc0(uVar5);
  thunk_FUN_100104b0(param_3,param_2,0);
  return;
}
=== 0x10010bf0
undefined4 FUN_10010bf0(void)
{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  undefined *puVar5;
  if ((ushort)DAT_10d1ac84 == 0) {
    return 1;
  }
  if ((ushort)DAT_10d1ac84 < 0x41) {
    puVar5 = &DAT_100470a8;
    uVar1 = DAT_10d1ac84;
  }
  else {
    puVar5 = &DAT_100470a8;
    iVar2 = 0;
    do {
      iVar4 = iVar2;
      thunk_FUN_10010310(puVar5,0x40);
      uVar3 = (ushort)DAT_10d1ac84 - 0x40;
      puVar5 = puVar5 + 0x40;
      DAT_10d1ac84 = CONCAT22(DAT_10d1ac84._2_2_,uVar3);
      iVar2 = iVar4 + 0x40;
    } while (0x40 < uVar3);
    if (uVar3 == 0) goto LAB_10010c65;
    puVar5 = &DAT_100470e8 + iVar4;
    uVar1 = (uint)uVar3;
  }
  thunk_FUN_10010310(puVar5,uVar1 & 0xffff);
LAB_10010c65:
  DAT_10d1ac84 = DAT_10d1ac84 & 0xffff0000;
  return 1;
}
=== 0x10010ef0
undefined6 FUN_10010ef0(int param_1,char param_2,undefined2 param_3,undefined1 *param_4)
{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined3 uVar5;
  undefined4 uVar4;
  undefined4 in_ECX;
  undefined2 uVar7;
  int iVar6;
  short local_c;
  uVar5 = (undefined3)((uint)(param_1 + 2) >> 8);
  uVar7 = (undefined2)((uint)in_ECX >> 0x10);
  local_c = (short)(param_1 + 2);
  if (param_2 == '\x04') {
    iVar6 = CONCAT22(uVar7,param_3);
    out(local_c,4);
    uVar4 = CONCAT31(uVar5,0xc);
    out(local_c,0xc);
    do {
      out(local_c,0xd);
      in(local_c + -1);
      bVar1 = in(local_c + -1);
      out(local_c,0xc);
      in(local_c + -1);
      uVar2 = in(local_c + -1);
      uVar3 = CONCAT11(bVar1 >> 4,uVar2) >> 4;
      uVar4 = CONCAT22((short)((uint)uVar4 >> 0x10),uVar3);
      *param_4 = (char)uVar3;
      param_4 = param_4 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    out(local_c,4);
    return CONCAT24(local_c,CONCAT31((int3)((uint)uVar4 >> 8),4));
  }
  iVar6 = CONCAT22(uVar7,param_3);
  out(local_c,0xc);
  do {
    out(local_c,0x2d);
    uVar2 = in(local_c + -2);
    *param_4 = uVar2;
    param_4 = param_4 + 1;
    out(local_c,0xc);
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  out(local_c,4);
  return CONCAT24(local_c,CONCAT31(uVar5,4));
}
=== 0x10010fd0
undefined6 FUN_10010fd0(int param_1,ushort param_2,undefined2 *param_3)
{
  undefined1 uVar1;
  undefined2 uVar2;
  short sVar3;
  uint uVar4;
  undefined2 extraout_var;
  int iVar5;
  short local_8;
  iVar5 = param_1;
  sVar3 = (short)param_1;
  param_1._0_2_ = sVar3 + 2;
  local_8 = sVar3 + 4;
  thunk_FUN_10011180(iVar5 + 1);
  out((short)param_1,4);
  out(sVar3,0xf1);
  out((short)param_1,6);
  out((short)param_1,7);
  out((short)param_1,6);
  out((short)param_1,4);
  out(sVar3,0xf1);
  out((short)param_1,6);
  out((short)param_1,7);
  out((short)param_1,6);
  out((short)param_1,4);
  uVar4 = thunk_FUN_10011180(iVar5 + 1);
  if ((char)(uVar4 & 0xffffff80) == -0x80) {
    iVar5 = CONCAT22(extraout_var,(param_2 >> 1) - 2);
    while (iVar5 != 0) {
      iVar5 = iVar5 + -1;
      uVar2 = in(local_8);
      *param_3 = uVar2;
      param_3 = param_3 + 1;
    }
    uVar1 = in(local_8);
    *(undefined1 *)param_3 = uVar1;
  }
  out((short)param_1,4);
  out(sVar3,0xf0);
  out((short)param_1,6);
  out((short)param_1,7);
  out((short)param_1,6);
  out((short)param_1,4);
  out(sVar3,0xf0);
  out((short)param_1,6);
  out((short)param_1,7);
  out((short)param_1,6);
  out((short)param_1,4);
  return CONCAT24((short)param_1,CONCAT31((int3)((uVar4 & 0xffffff80) >> 8),4));
}
=== 0x100110c0
void FUN_100110c0(char param_1,short param_2,ushort param_3,undefined2 *param_4)
{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  uint uVar4;
  int iVar5;
  if (param_1 == '\0') {
    uVar4 = (uint)param_3;
    while (uVar4 != 0) {
      uVar4 = uVar4 - 1;
      uVar3 = in(param_2);
      *(undefined1 *)param_4 = uVar3;
      param_4 = (undefined2 *)((int)param_4 + 1);
    }
    uVar3 = in(param_2);
    *(undefined1 *)param_4 = uVar3;
    return;
  }
  bVar1 = in(param_2 + -3);
  bVar2 = in(0x2b1);
  if (((bVar1 & 4) == 4) && ((bVar2 & 4) == 4)) {
    uVar4 = (uint)param_3;
    do {
      uVar3 = in(param_2);
      *(undefined1 *)param_4 = uVar3;
      param_4 = param_4 + 1;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
    uVar3 = in(param_2);
    *(undefined1 *)param_4 = uVar3;
    return;
  }
  iVar5 = param_3 + 1;
  do {
    uVar3 = in(param_2);
    *param_4 = CONCAT11(uVar3,uVar3);
    iVar5 = iVar5 + -1;
    param_4 = param_4 + 1;
  } while (iVar5 != 0);
  return;
}
=== 0x10011180
undefined1 FUN_10011180(undefined2 param_1)
{
  undefined1 uVar1;
  uVar1 = in(param_1);
  return uVar1;
}
