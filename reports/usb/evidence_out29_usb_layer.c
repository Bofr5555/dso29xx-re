/* ===================== out29.dll 0x1000df20 ===================== */

void __cdecl FUN_1000df20(undefined1 param_1)

{
  FUN_1000e0b0(0x88,1,&param_1);
  return;
}

/* ===================== out29.dll 0x1000df40 ===================== */

void __cdecl FUN_1000df40(undefined1 param_1)

{
  FUN_1000e0b0(0x83,1,&param_1);
  return;
}

/* ===================== out29.dll 0x1000df60 ===================== */

uint FUN_1000df60(void)

{
  int iVar1;
  uint local_4;
  
  iVar1 = FUN_1000e060(0x86,1,&local_4);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return local_4 & 0xff;
}

/* ===================== out29.dll 0x1000df90 ===================== */

uint FUN_1000df90(void)

{
  int iVar1;
  uint local_4;
  
  iVar1 = FUN_1000e060(0x84,1,&local_4);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return local_4 & 0xff;
}

/* ===================== out29.dll 0x1000dfc0 ===================== */

undefined4 FUN_1000dfc0(int *param_1)

{
  int iVar1;
  byte local_1;
  
  iVar1 = FUN_1000e060(0x8e,1,&local_1);
  if (iVar1 == 0) {
    return 0;
  }
  *param_1 = 2 - (uint)((local_1 & 8) != 0);
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ===================== out29.dll 0x1000e000 ===================== */

void __cdecl FUN_1000e000(uint param_1,undefined1 param_2)

{
  FUN_1000e100(0x8c,param_1,1,&param_2);
  return;
}

/* ===================== out29.dll 0x1000e030 ===================== */

void __cdecl FUN_1000e030(undefined4 param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_2;
  param_2 = CONCAT31(param_2._1_3_,0x40);
  if (uVar1 < 0x41) {
    param_2 = uVar1;
  }
  FUN_1000e0b0(0x83,param_2,param_1);
  return;
}

/* ===================== out29.dll 0x1000e060 ===================== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_1000e060(uint param_1,uint param_2,LPVOID param_3)

{
  _DAT_100100d8 = param_1 & 0xff;
  _DAT_100100dc = param_2 & 0xff;
  _DAT_100100e0 = param_3;
  DeviceIoControl(DAT_100100e8,0x8000200c,&DAT_100100d8,0x10,param_3,_DAT_100100dc,&param_1,
                  (LPOVERLAPPED)0x0);
  return;
}

/* ===================== out29.dll 0x1000e0b0 ===================== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_1000e0b0(uint param_1,uint param_2,undefined4 param_3)

{
  _DAT_100100d8 = param_1 & 0xff;
  _DAT_100100dc = param_2 & 0xff;
  _DAT_100100e0 = param_3;
  DeviceIoControl(DAT_100100e8,0x80002010,&DAT_100100d8,0x10,(LPVOID)0x0,0,&param_1,
                  (LPOVERLAPPED)0x0);
  return;
}

/* ===================== out29.dll 0x1000e100 ===================== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_1000e100(uint param_1,uint param_2,uint param_3,undefined4 param_4)

{
  _DAT_100100dc = param_3 & 0xff;
  _DAT_100100e4 = param_2 & 0xff;
  _DAT_100100d8 = param_1 & 0xff;
  _DAT_100100e0 = param_4;
  DeviceIoControl(DAT_100100e8,0x80002010,&DAT_100100d8,0x10,(LPVOID)0x0,0,&param_1,
                  (LPOVERLAPPED)0x0);
  return;
}

/* ===================== out29.dll 0x1000e160 ===================== */

void __cdecl FUN_1000e160(LPVOID param_1,uint param_2,undefined1 param_3)

{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  
  local_8 = 0;
  local_7 = 0;
  local_5 = 0;
  local_6 = param_3;
  FUN_1000e1a0(param_1,param_2,(int)&local_8);
  return;
}

/* ===================== out29.dll 0x1000e1a0 ===================== */

BOOL __cdecl FUN_1000e1a0(LPVOID param_1,uint param_2,int param_3)

{
  int iVar1;
  BOOL BVar2;
  DWORD local_18;
  _OVERLAPPED local_14;
  
  local_18 = 0;
  while( true ) {
    if (param_2 < 0xf001) {
      *(uint *)(param_3 + 4) = param_2;
      iVar1 = FUN_1000e0b0(0x82,8,param_3);
      if (iVar1 == 0) {
        return 0;
      }
      local_14.Internal = 0;
      local_14.InternalHigh = 0;
      local_14.u.s.Offset = 0;
      local_14.u.s.OffsetHigh = 0;
      local_14.hEvent = (HANDLE)0x0;
      BVar2 = ReadFile(DAT_100100e8,param_1,param_2,&local_18,&local_14);
      return BVar2;
    }
    *(undefined4 *)(param_3 + 4) = 0xf000;
    iVar1 = FUN_1000e0b0(0x82,8,param_3);
    if (iVar1 == 0) {
      return 0;
    }
    local_14.Internal = 0;
    local_14.InternalHigh = 0;
    local_14.u.s.Offset = 0;
    local_14.u.s.OffsetHigh = 0;
    local_14.hEvent = (HANDLE)0x0;
    BVar2 = ReadFile(DAT_100100e8,param_1,0xf000,&local_18,&local_14);
    if (BVar2 == 0) break;
    param_2 = param_2 - 0xf000;
    param_1 = (LPVOID)((int)param_1 + 0xf000);
  }
  return 0;
}

/* ===================== out29.dll 0x1000e280 ===================== */

undefined4 __cdecl FUN_1000e280(short param_1,short param_2,DWORD param_3)

{
  short local_1c;
  short local_1a;
  undefined1 local_14 [8];
  short local_c;
  short local_a;
  
  if (*(int *)(param_3 + 0x16c) == 2) {
    if ((param_1 == 0) && (param_2 == 0)) {
      return 1;
    }
    local_1c = 0;
    local_1a = 0;
    DeviceIoControl(DAT_100100e8,0x80002018,&local_1c,8,&local_1c,8,&param_3,(LPOVERLAPPED)0x0);
    if ((local_1c == param_1) && (local_1a == param_2)) {
      return 1;
    }
  }
  else {
    local_c = 0;
    local_a = 0;
    DeviceIoControl(DAT_100100e8,0x80002000,(LPVOID)0x0,0,local_14,0x12,&param_3,(LPOVERLAPPED)0x0);
    if ((local_a == param_2) && (local_c == param_1)) {
      return 1;
    }
  }
  return 0;
}

/* ===================== out29.dll 0x1000e360 ===================== */

uint __cdecl FUN_1000e360(short param_1,short param_2,DWORD param_3)

{
  HANDLE pvVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  CHAR local_20 [32];
  
  iVar3 = 0;
  do {
    if (*(int *)(param_3 + 0x16c) == 2) {
      pcVar4 = s_____Usbscan_d_10010038;
    }
    else {
      pcVar4 = s_____Geneusb_d_10010028;
    }
    wsprintfA(local_20,pcVar4,iVar3);
    pvVar1 = CreateFileA(local_20,0xc0000000,3,(LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0);
    DAT_100100e8 = pvVar1;
    if (pvVar1 != (HANDLE)0xffffffff) {
      iVar2 = FUN_1000e280(param_1,param_2,param_3);
      if (iVar2 != 0) {
        return CONCAT31((int3)((uint)iVar2 >> 8),1);
      }
      pvVar1 = (HANDLE)CloseHandle(DAT_100100e8);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x7f);
  return (uint)pvVar1 & 0xffffff00;
}

/* ===================== out29.dll 0x1000e400 ===================== */

void FUN_1000e400(void)

{
  CloseHandle(DAT_100100e8);
  return;
}

/* ===================== out29.dll 0x1000e410 ===================== */

uint __cdecl FUN_1000e410(undefined4 param_1)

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
  uVar4 = DAT_1002885c & 0xffff;
  DAT_1002885c._0_2_ = (ushort)DAT_1002885c + 1;
  (&DAT_100101bc)[uVar4] = uVar5;
  uVar4 = DAT_1002885c & 0xffff;
  DAT_1002885c._0_2_ = (ushort)DAT_1002885c + 1;
  bVar7 = (ushort)DAT_1002885c == 0;
  (&DAT_100101bc)[uVar4] = 0;
  if (bVar7) goto LAB_1000e4e0;
  if ((ushort)DAT_1002885c < 0x41) {
    puVar8 = &DAT_100101bc;
    uVar4 = DAT_1002885c;
LAB_1000e4ce:
    FUN_1000e030(puVar8,uVar4 & 0xffff);
  }
  else {
    puVar8 = &DAT_100101bc;
    iVar1 = 0;
    do {
      iVar6 = iVar1;
      FUN_1000e030(puVar8,0x40);
      uVar3 = (ushort)DAT_1002885c - 0x40;
      puVar8 = puVar8 + 0x40;
      DAT_1002885c = CONCAT22(DAT_1002885c._2_2_,uVar3);
      iVar1 = iVar6 + 0x40;
    } while (0x40 < uVar3);
    if (uVar3 != 0) {
      puVar8 = &DAT_100101fc + iVar6;
      uVar4 = (uint)uVar3;
      goto LAB_1000e4ce;
    }
  }
  DAT_1002885c = DAT_1002885c & 0xffff0000;
LAB_1000e4e0:
  uVar4 = FUN_1000df90();
  return uVar4 ^ 0xc0;
}

/* ===================== out29.dll 0x1000e4f0 ===================== */

void __cdecl FUN_1000e4f0(short param_1,uint param_2,LPVOID param_3)

{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  undefined1 uVar4;
  int iVar5;
  undefined *puVar6;
  
  if ((ushort)DAT_1002885c == 0) goto LAB_1000e575;
  if ((ushort)DAT_1002885c < 0x41) {
    puVar6 = &DAT_100101bc;
    uVar1 = DAT_1002885c;
LAB_1000e563:
    FUN_1000e030(puVar6,uVar1 & 0xffff);
  }
  else {
    puVar6 = &DAT_100101bc;
    iVar2 = 0;
    do {
      iVar5 = iVar2;
      FUN_1000e030(puVar6,0x40);
      uVar3 = (ushort)DAT_1002885c - 0x40;
      puVar6 = puVar6 + 0x40;
      DAT_1002885c = CONCAT22(DAT_1002885c._2_2_,uVar3);
      iVar2 = iVar5 + 0x40;
    } while (0x40 < uVar3);
    if (uVar3 != 0) {
      puVar6 = &DAT_100101fc + iVar5;
      uVar1 = (uint)uVar3;
      goto LAB_1000e563;
    }
  }
  DAT_1002885c = DAT_1002885c & 0xffff0000;
LAB_1000e575:
  if ((((param_1 == 0xa6) || (param_1 == 0xb6)) || (param_1 == 0xc6)) ||
     (uVar4 = 0xa6, param_1 == 0xd6)) {
    uVar4 = (undefined1)param_1;
  }
  FUN_1000df40(uVar4);
  FUN_1000e160(param_3,param_2,0);
  return;
}

/* ===================== out29.dll 0x1000e5b0 ===================== */

void __cdecl FUN_1000e5b0(undefined4 param_1,undefined1 param_2)

{
  ushort uVar1;
  uint uVar2;
  
  if ((char)((uint)param_1 >> 8) != '\0') {
    param_1 = 0xff;
  }
  uVar2 = DAT_1002885c & 0xffff;
  DAT_1002885c._0_2_ = (ushort)DAT_1002885c + 1;
  uVar1 = (ushort)DAT_1002885c;
  (&DAT_100101bc)[uVar2] = (char)param_1;
  DAT_1002885c._0_2_ = (ushort)DAT_1002885c + 1;
  (&DAT_100101bc)[uVar1] = param_2;
  return;
}

/* ===================== out29.dll 0x1000e600 ===================== */

undefined4 FUN_1000e600(void)

{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  undefined4 in_EAX;
  undefined4 uVar4;
  int iVar5;
  undefined *puVar6;
  
  uVar4 = CONCAT22((short)((uint)in_EAX >> 0x10),(ushort)DAT_1002885c);
  if ((ushort)DAT_1002885c == 0) {
    return CONCAT31((int3)((uint)uVar4 >> 8),1);
  }
  if ((ushort)DAT_1002885c < 0x41) {
    puVar6 = &DAT_100101bc;
    uVar1 = DAT_1002885c;
  }
  else {
    puVar6 = &DAT_100101bc;
    iVar2 = 0;
    do {
      iVar5 = iVar2;
      FUN_1000e030(puVar6,0x40);
      uVar3 = (ushort)DAT_1002885c - 0x40;
      uVar4 = CONCAT22(extraout_var,uVar3);
      puVar6 = puVar6 + 0x40;
      DAT_1002885c = CONCAT22(DAT_1002885c._2_2_,uVar3);
      iVar2 = iVar5 + 0x40;
    } while (0x40 < uVar3);
    if (uVar3 == 0) goto LAB_1000e675;
    puVar6 = &DAT_100101fc + iVar5;
    uVar1 = (uint)uVar3;
  }
  uVar4 = FUN_1000e030(puVar6,uVar1 & 0xffff);
LAB_1000e675:
  DAT_1002885c = DAT_1002885c & 0xffff0000;
  return CONCAT31((int3)((uint)uVar4 >> 8),1);
}

/* ===================== out29.dll 0x10001560 ===================== */

void __cdecl FUN_10001560(uint param_1,int param_2,int param_3)

{
  
  if (*(char *)(param_3 + 0x22) == '\x03') {
    (*DAT_100101b8)(param_1 & 0xff,0);
    return;
  }
  if (*(char *)(param_3 + 0x6a) == '\x01') {
    (*DAT_100101b8)(1,param_1);
    return;
  }
  (*DAT_100101b8)(*(undefined2 *)(param_2 + 0x74),param_1);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 0x7c)),0xc);
  *(undefined1 *)(param_3 + 0x1d) = 4;
  (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_2 + 0x7c)),4);
  (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_2 + 0x7c)),
                  *(undefined1 *)(param_3 + 0x1d));
  return;
}

/* ===================== out29.dll 0x10001220 ===================== */

void __cdecl FUN_10001220(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = param_1;
  switch(param_1) {
  case 0:
    param_1 = CONCAT31(param_1._1_3_,0xaa);
    break;
  case 1:
    param_1 = CONCAT31(param_1._1_3_,0xba);
    break;
  case 2:
    param_1 = CONCAT31(param_1._1_3_,0xca);
    break;
  case 3:
    param_1 = CONCAT31(param_1._1_3_,0xda);
  }
  if (*(char *)(param_3 + 0x22) == '\x03') {
    (*DAT_100101b8)(param_1 & 0xff,*(undefined1 *)(uVar1 + 0x6b + param_3));
    return;
  }
  FUN_10001560(param_1,param_2,param_3);
  (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_2 + 0x74)),
                  *(undefined1 *)(uVar1 + 0x6b + param_3));
  if (*(char *)(param_3 + 0x6a) != '\x01') {
    *(undefined1 *)(param_3 + 0x1d) = 6;
    (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_2 + 0x7c)),6);
    *(undefined1 *)(param_3 + 0x1d) = 4;
    (*DAT_100101b8)(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 0x7c)),4);
    (*DAT_100101b8)(CONCAT22(extraout_var_02,*(undefined2 *)(param_2 + 0x7c)),
                    *(undefined1 *)(param_3 + 0x1d));
  }
  return;
}

/* ===================== out29.dll 0x100012f0 ===================== */

void __cdecl FUN_100012f0(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = param_1;
  switch(param_1) {
  case 0:
    param_1 = CONCAT31(param_1._1_3_,0xa7);
    break;
  case 1:
    param_1 = CONCAT31(param_1._1_3_,0xb7);
    break;
  case 2:
    param_1 = CONCAT31(param_1._1_3_,199);
    break;
  case 3:
    param_1 = CONCAT31(param_1._1_3_,0xd7);
  }
  if (*(char *)(param_3 + 0x22) == '\x03') {
    (*DAT_100101b8)(param_1 & 0xff,*(undefined1 *)(uVar1 + 0x6f + param_3));
    return;
  }
  FUN_10001560(param_1,param_2,param_3);
  (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_2 + 0x74)),
                  *(undefined1 *)(uVar1 + 0x6f + param_3));
  if (*(char *)(param_3 + 0x6a) != '\x01') {
    *(undefined1 *)(param_3 + 0x1d) = 6;
    (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_2 + 0x7c)),6);
    *(undefined1 *)(param_3 + 0x1d) = 4;
    (*DAT_100101b8)(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 0x7c)),4);
    (*DAT_100101b8)(CONCAT22(extraout_var_02,*(undefined2 *)(param_2 + 0x7c)),
                    *(undefined1 *)(param_3 + 0x1d));
  }
  return;
}

/* ===================== out29.dll 0x100013c0 ===================== */

void __cdecl FUN_100013c0(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = param_1;
  switch(param_1) {
  case 0:
    param_1 = CONCAT31(param_1._1_3_,0xa8);
    break;
  case 1:
    param_1 = CONCAT31(param_1._1_3_,0xb8);
    break;
  case 2:
    param_1 = CONCAT31(param_1._1_3_,200);
    break;
  case 3:
    param_1 = CONCAT31(param_1._1_3_,0xd8);
  }
  if (*(char *)(param_3 + 0x22) == '\x03') {
    (*DAT_100101b8)(param_1 & 0xff,*(undefined1 *)(uVar1 + 0x73 + param_3));
    return;
  }
  FUN_10001560(param_1,param_2,param_3);
  (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_2 + 0x74)),
                  *(undefined1 *)(uVar1 + 0x73 + param_3));
  if (*(char *)(param_3 + 0x6a) != '\x01') {
    *(undefined1 *)(param_3 + 0x1d) = 6;
    (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_2 + 0x7c)),6);
    *(undefined1 *)(param_3 + 0x1d) = 4;
    (*DAT_100101b8)(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 0x7c)),4);
    (*DAT_100101b8)(CONCAT22(extraout_var_02,*(undefined2 *)(param_2 + 0x7c)),
                    *(undefined1 *)(param_3 + 0x1d));
  }
  return;
}

/* ===================== out29.dll 0x10001490 ===================== */

void __cdecl FUN_10001490(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = param_1;
  switch(param_1) {
  case 0:
    param_1 = CONCAT31(param_1._1_3_,0xa9);
    break;
  case 1:
    param_1 = CONCAT31(param_1._1_3_,0xb9);
    break;
  case 2:
    param_1 = CONCAT31(param_1._1_3_,0xc9);
    break;
  case 3:
    param_1 = CONCAT31(param_1._1_3_,0xd9);
  }
  if (*(char *)(param_3 + 0x22) == '\x03') {
    (*DAT_100101b8)(param_1 & 0xff,*(undefined1 *)(uVar1 + 0x77 + param_3));
    return;
  }
  FUN_10001560(param_1,param_2,param_3);
  (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_2 + 0x74)),
                  *(undefined1 *)(uVar1 + 0x77 + param_3));
  if (*(char *)(param_3 + 0x6a) != '\x01') {
    *(undefined1 *)(param_3 + 0x1d) = 6;
    (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_2 + 0x7c)),6);
    *(undefined1 *)(param_3 + 0x1d) = 4;
    (*DAT_100101b8)(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 0x7c)),4);
    (*DAT_100101b8)(CONCAT22(extraout_var_02,*(undefined2 *)(param_2 + 0x7c)),
                    *(undefined1 *)(param_3 + 0x1d));
  }
  return;
}

/* ===================== out29.dll 0x10001e10 ===================== */

uint __cdecl FUN_10001e10(int param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  *(byte *)(param_2 + 0x6b) = *(byte *)(param_2 + 0x6b) | 1;
  uVar1 = FUN_10001220(0,param_1,param_2);
  if (*(char *)(param_2 + 0x22) == '\x03') {
    *(byte *)(param_2 + 0x77) = *(byte *)(param_2 + 0x77) & 0xfe;
    FUN_10001490(0,param_1,param_2);
    uVar2 = (*DAT_100101b4)(CONCAT22(extraout_var,*(undefined2 *)(param_1 + 0x74)));
    *(char *)(param_2 + 0xb1) = (char)uVar2;
    return uVar2 & 0xffffff01;
  }
  if (*(char *)(param_2 + 0x22) == '\0') {
    FUN_10001560(0xa6,param_1,param_2);
    *(undefined1 *)(param_2 + 0x1d) = 0x26;
    (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_1 + 0x7c)),0x26);
    (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_1 + 0x7c)),
                    *(undefined1 *)(param_2 + 0x1d));
    uVar2 = (*DAT_100101b4)(CONCAT22(extraout_var_02,*(undefined2 *)(param_1 + 0x74)));
    *(char *)(param_2 + 0xb1) = (char)uVar2;
    return uVar2 & 0xffffff01;
  }
  *(undefined1 *)(param_2 + 0xb1) = *(undefined1 *)(param_2 + 0x21);
  return CONCAT31((int3)((uint)uVar1 >> 8),*(undefined1 *)(param_2 + 0x21)) & 0xffffff01;
}

/* ===================== out29.dll 0x100010e0 ===================== */

void PowerOn(int param_1,int param_2)

{
  byte bVar1;
  
                    /* 0x10e0  11  PowerOn */
  bVar1 = *(byte *)(param_2 + 0x1d);
  *(byte *)(param_2 + 0x1d) = bVar1 | 4;
  (*DAT_100101b8)(*(undefined2 *)(param_1 + 0x7c),CONCAT31((int3)((uint)param_2 >> 8),bVar1) | 4);
  FUN_10001130(0x32);
  return;
}

/* ===================== out29.dll 0x10002040 ===================== */

void PowerOff(int param_1,int param_2)

{
  byte bVar1;
  
                    /* 0x2040  10  PowerOff */
  bVar1 = *(byte *)(param_2 + 0x1d);
  *(byte *)(param_2 + 0x1d) = bVar1 & 0xfb;
  (*DAT_100101b8)(*(undefined2 *)(param_1 + 0x7c),
                  CONCAT31((int3)((uint)param_2 >> 8),bVar1) & 0xfffffffb);
  FUN_10001130(0x32);
  return;
}

/* ===================== out29.dll 0x10003690 ===================== */

void __cdecl
FUN_10003690(int param_1,int param_2,int param_3,int param_4,uint param_5,undefined4 param_6,
            char param_7,char param_8,char *param_9)

{
  int iVar1;
  uint uVar2;
  
  *(byte *)(param_2 + 0x73 + param_5) = *(byte *)(param_2 + 0x73 + param_5) & 0xfc | 0xc;
  FUN_100013c0(param_5,param_1,param_2);
  iVar1 = 0;
  if (((param_7 != '%') && (param_7 != '$')) &&
     ((param_7 == '\v' ||
      ((((param_7 == '\f' || (param_7 == '\r')) || (param_7 == '\x0e')) || (param_7 == '\x0f'))))))
  {
    iVar1 = 3;
  }
  if ((*(char *)(param_2 + 0xad) == '\x02') && (iVar1 = 1, *(char *)(param_2 + 0x22) == '\0')) {
    iVar1 = 0;
  }
  if (((param_7 == '%') || (param_7 == '$')) && (iVar1 = 3, *(char *)(param_2 + 0x22) == '\0')) {
    iVar1 = 2;
  }
  *(char *)(param_2 + 0x3ec) = (char)iVar1;
  FUN_10003a10(param_1,param_2,param_3,param_4,param_5,iVar1,param_8,0,param_9);
  *(byte *)(param_2 + 0x73 + param_5) = *(byte *)(param_2 + 0x73 + param_5) & 0xf6 | 6;
  FUN_100013c0(param_5,param_1,param_2);
  iVar1 = 1;
  if (((param_7 != '%') && (param_7 != '$')) &&
     (((param_7 == '\v' || (((param_7 == '\f' || (param_7 == '\r')) || (param_7 == '\x0e')))) ||
      (param_7 == '\x0f')))) {
    iVar1 = 2;
  }
  if ((*(char *)(param_2 + 0xad) == '\x02') && (iVar1 = 0, *(char *)(param_2 + 0x22) == '\0')) {
    iVar1 = 1;
  }
  if (((param_7 == '%') || (param_7 == '$')) && (iVar1 = 2, *(char *)(param_2 + 0x22) == '\0')) {
    iVar1 = 3;
  }
  if ((*(char *)(param_2 + 0xb0) == '*') || (*(char *)(param_2 + 0xb0) == '+')) {
    *(undefined4 *)(param_1 + 0x204) = *(undefined4 *)(param_1 + 0x200);
    *(undefined4 *)(param_1 + 0x210) = *(undefined4 *)(param_1 + 0x20c);
    *(undefined4 *)(param_1 + 0x21c) = *(undefined4 *)(param_1 + 0x218);
    *(undefined4 *)(param_1 + 0x228) = *(undefined4 *)(param_1 + 0x224);
    *(undefined4 *)(param_1 + 0x234) = *(undefined4 *)(param_1 + 0x230);
    *(undefined4 *)(param_1 + 0x240) = *(undefined4 *)(param_1 + 0x23c);
    *(undefined4 *)(param_1 + 0x24c) = *(undefined4 *)(param_1 + 0x248);
    *(undefined4 *)(param_1 + 600) = *(undefined4 *)(param_1 + 0x254);
  }
  else {
    FUN_10003a10(param_1,param_2,param_3,param_4,param_5,iVar1,param_8,1,param_9);
  }
  if (*(char *)(param_2 + 0x3e9) == '\0') {
    if (param_5 == 0) {
      *(uint *)(param_1 + 0x208) =
           (uint)(*(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x200)) >> 1;
      *(uint *)(param_1 + 0x214) =
           (uint)(*(int *)(param_1 + 0x210) + *(int *)(param_1 + 0x20c)) >> 1;
      return;
    }
    if (param_5 == 1) {
      *(uint *)(param_1 + 0x220) =
           (uint)(*(int *)(param_1 + 0x21c) + *(int *)(param_1 + 0x218)) >> 1;
      *(uint *)(param_1 + 0x22c) =
           (uint)(*(int *)(param_1 + 0x228) + *(int *)(param_1 + 0x224)) >> 1;
      return;
    }
    if (param_5 == 2) {
      *(uint *)(param_1 + 0x238) =
           (uint)(*(int *)(param_1 + 0x234) + *(int *)(param_1 + 0x230)) >> 1;
      *(uint *)(param_1 + 0x244) =
           (uint)(*(int *)(param_1 + 0x240) + *(int *)(param_1 + 0x23c)) >> 1;
      return;
    }
    if (param_5 == 3) {
      *(uint *)(param_1 + 0x250) =
           (uint)(*(int *)(param_1 + 0x24c) + *(int *)(param_1 + 0x248)) >> 1;
      *(uint *)(param_1 + 0x25c) = (uint)(*(int *)(param_1 + 600) + *(int *)(param_1 + 0x254)) >> 1;
      return;
    }
  }
  else {
    if (param_5 == 0) {
      uVar2 = (uint)(*(int *)(param_1 + 0x210) + *(int *)(param_1 + 0x20c) +
                     *(int *)(param_1 + 0x204) + *(int *)(param_1 + 0x200)) >> 2;
      *(uint *)(param_1 + 0x208) = uVar2;
      *(uint *)(param_1 + 0x214) = uVar2;
      return;
    }
    if (param_5 == 1) {
      uVar2 = (uint)(*(int *)(param_1 + 0x228) + *(int *)(param_1 + 0x224) +
                     *(int *)(param_1 + 0x21c) + *(int *)(param_1 + 0x218)) >> 2;
      *(uint *)(param_1 + 0x220) = uVar2;
      *(uint *)(param_1 + 0x22c) = uVar2;
      return;
    }
    if (param_5 == 2) {
      uVar2 = (uint)(*(int *)(param_1 + 0x240) + *(int *)(param_1 + 0x23c) +
                     *(int *)(param_1 + 0x234) + *(int *)(param_1 + 0x230)) >> 2;
      *(uint *)(param_1 + 0x238) = uVar2;
      *(uint *)(param_1 + 0x244) = uVar2;
      return;
    }
    if (param_5 == 3) {
      uVar2 = (uint)(*(int *)(param_1 + 600) + *(int *)(param_1 + 0x254) + *(int *)(param_1 + 0x24c)
                    + *(int *)(param_1 + 0x248)) >> 2;
      *(uint *)(param_1 + 0x250) = uVar2;
      *(uint *)(param_1 + 0x25c) = uVar2;
    }
  }
  return;
}

/* ===================== out29.dll 0x10003240 ===================== */

void __cdecl
FUN_10003240(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,uint param_7,
            int param_8,byte param_9,char *param_10)

{
  byte *pbVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 *puVar5;
  
  pbVar1 = (byte *)(param_2 + 0x6b + param_7);
  *pbVar1 = *pbVar1 & 0x3e;
  FUN_10001220(param_7,param_1,param_2);
  *(byte *)(param_2 + 0x77 + param_7) = *(byte *)(param_2 + 0x77 + param_7) & 0xfe;
  FUN_10001490(param_7,param_1,param_2);
  *(byte *)(param_2 + 0x77) = *(byte *)(param_2 + 0x77) & 0xfe;
  FUN_10001490(0,param_1,param_2);
  FUN_10003690(param_1,param_2,param_3,param_4,param_7,param_8,param_9,'\0',param_10);
  *(byte *)(param_2 + 0x77 + param_7) = *(byte *)(param_2 + 0x77 + param_7) | 1;
  FUN_10001490(param_7,param_1,param_2);
  *(byte *)(param_2 + 0x6b + param_7) = *(byte *)(param_2 + 0x6b + param_7) & 0x3f | 0x40;
  FUN_10001220(param_7,param_1,param_2);
  *(byte *)(param_2 + 0x77 + param_7) = *(byte *)(param_2 + 0x77 + param_7) & 0xfe;
  FUN_10001490(param_7,param_1,param_2);
  FUN_10003690(param_1,param_2,param_3,param_5,param_7,param_8,param_9,'\x01',param_10);
  *(byte *)(param_2 + 0x77 + param_7) = *(byte *)(param_2 + 0x77 + param_7) | 1;
  FUN_10001490(param_7,param_1,param_2);
  if ((*(char *)(param_2 + 0x3e9) == '\x01') && (*(char *)(param_2 + 0x41) == '\0')) {
    param_8 = 0;
    if (*(char *)(param_2 + 0x67) == '\x01') {
      param_8 = *(int *)(param_1 + 0x1b8);
    }
    if (((*(char *)(param_2 + 0xb0) == '*') || (*(char *)(param_2 + 0xb0) == '+')) && (10 < param_9)
       ) {
      if (0 < param_3) {
        puVar3 = (undefined1 *)(param_2 + 0x50dc00);
        puVar5 = (undefined1 *)(param_8 + param_5);
        iVar4 = param_4 - param_5;
        param_5 = param_3;
        do {
          *puVar3 = puVar5[iVar4];
          puVar3[1] = *puVar5;
          puVar3 = puVar3 + 2;
          puVar5 = puVar5 + 1;
          param_5 = param_5 + -1;
        } while (param_5 != 0);
      }
    }
    else if (0 < param_3) {
      iVar4 = param_5 - param_4;
      param_5 = param_3;
      puVar3 = (undefined1 *)(param_2 + 0x50dc00);
      puVar5 = (undefined1 *)(param_4 + param_8);
      do {
        *puVar3 = puVar5[iVar4];
        puVar3[1] = *puVar5;
        param_5 = param_5 + -1;
        puVar3 = puVar3 + 2;
        puVar5 = puVar5 + 1;
      } while (param_5 != 0);
    }
    iVar4 = 0;
    if (0 < param_3 * 2) {
      do {
        *(undefined1 *)(param_8 + param_4 + iVar4) = *(undefined1 *)(param_2 + 0x50dc00 + iVar4);
        iVar4 = iVar4 + 1;
      } while (iVar4 < param_3 * 2);
    }
  }
  *(byte *)(param_2 + 0x73 + param_7) = *(byte *)(param_2 + 0x73 + param_7) & 0xfd | 0xc;
  FUN_100013c0(param_7,param_1,param_2);
  *(byte *)(param_2 + 0x6b + param_7) = *(byte *)(param_2 + 0x6b + param_7) | 0xc0;
  FUN_10001220(param_7,param_1,param_2);
  *(byte *)(param_2 + 0x77 + param_7) = *(byte *)(param_2 + 0x77 + param_7) & 0xfe;
  FUN_10001490(param_7,param_1,param_2);
  iVar4 = 3;
  if ((param_9 == 0x25) || (param_9 == 0x24)) {
    iVar4 = 4;
  }
  if (((param_9 != 0x25) && (param_9 != 0x24)) &&
     ((param_9 == 0xb ||
      ((((param_9 == 0xc || (param_9 == 0xd)) || (param_9 == 0xe)) || (param_9 == 0xf)))))) {
    iVar4 = 4;
  }
  if (*(char *)(param_2 + 0xad) == '\x02') {
    iVar4 = 3;
  }
  iVar2 = 5;
  if ((((param_9 == 0) || (param_9 == 1)) || ((param_9 == 2 || ((param_9 == 3 || (param_9 == 4))))))
     || ((param_9 == 5 ||
         ((((param_9 == 6 || (param_9 == 7)) || (param_9 == 8)) ||
          ((param_9 == 9 || (param_9 == 10)))))))) {
    iVar2 = 4;
  }
  if (((param_9 == 0xb) || (param_9 == 0xc)) ||
     ((param_9 == 0xd || ((param_9 == 0xe || (param_9 == 0xf)))))) {
    iVar2 = 5;
  }
  FUN_10003a10(param_1,param_2,param_3,param_6,param_7,iVar2 + iVar4,'\x02',0,param_10);
  *(byte *)(param_2 + 0x73 + param_7) = *(byte *)(param_2 + 0x73 + param_7) & 0xf7 | 6;
  FUN_100013c0(param_7,param_1,param_2);
  iVar4 = 4;
  if ((param_9 == 0x25) || (param_9 == 0x24)) {
    iVar4 = 3;
  }
  if (((param_9 != 0x25) && (param_9 != 0x24)) &&
     (((param_9 == 0xb || (((param_9 == 0xc || (param_9 == 0xd)) || (param_9 == 0xe)))) ||
      (param_9 == 0xf)))) {
    iVar4 = 3;
  }
  if ((*(char *)(param_2 + 0xad) == '\x02') && (iVar4 = 4, *(char *)(param_2 + 0x22) == '\0')) {
    iVar4 = 6;
  }
  iVar2 = 5;
  if ((((param_9 == 0) || (param_9 == 1)) ||
      ((param_9 == 2 ||
       (((((param_9 == 3 || (param_9 == 4)) || (param_9 == 5)) || ((param_9 == 6 || (param_9 == 7)))
         ) || (param_9 == 8)))))) || ((param_9 == 9 || (param_9 == 10)))) {
    iVar2 = 4;
  }
  if ((((param_9 == 0xb) || (param_9 == 0xc)) || (param_9 == 0xd)) ||
     ((param_9 == 0xe || (param_9 == 0xf)))) {
    iVar2 = 5;
  }
  if ((*(char *)(param_2 + 0xb0) != '*') && (*(char *)(param_2 + 0xb0) != '+')) {
    FUN_10003a10(param_1,param_2,param_3,param_6,param_7,iVar2 + iVar4,'\x02',1,param_10);
  }
  if ((*(char *)(param_2 + 0x3e9) == '\x01') && (*(char *)(param_2 + 0x41) == '\0')) {
    iVar4 = 0;
    if (0 < param_3) {
      puVar3 = (undefined1 *)(param_2 + 0x50dc00);
      do {
        *puVar3 = *(undefined1 *)(iVar4 + param_6);
        puVar3[1] = *(undefined1 *)(iVar4 + param_6);
        puVar3 = puVar3 + 2;
        iVar4 = iVar4 + 1;
      } while (iVar4 < param_3);
    }
    iVar4 = 0;
    if (0 < param_3 * 2) {
      do {
        *(undefined1 *)(iVar4 + param_6) = *(undefined1 *)(param_2 + 0x50dc00 + iVar4);
        iVar4 = iVar4 + 1;
      } while (iVar4 < param_3 * 2);
    }
  }
  *(byte *)(param_2 + 0x77 + param_7) = *(byte *)(param_2 + 0x77 + param_7) | 1;
  FUN_10001490(param_7,param_1,param_2);
  return;
}

/* ===================== out29.dll 0x10003a10 ===================== */

void __cdecl
FUN_10003a10(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,char param_7,
            int param_8,char *param_9)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  byte bVar8;
  int iVar9;
  uint uVar10;
  undefined1 *puVar11;
  uint local_8;
  uint local_4;
  
  local_8 = 0;
  local_4 = CONCAT31(local_4._1_3_,*(undefined1 *)(param_2 + 0x77));
  bVar2 = false;
  if (param_5 == 0) {
    if (param_7 == '\0') {
      cVar1 = *param_9;
    }
    else if (param_7 == '\x01') {
      cVar1 = param_9[1];
    }
    else {
      if (param_7 != '\x02') goto LAB_10003b43;
      cVar1 = param_9[0x24];
    }
  }
  else if (param_5 == 1) {
    if (param_7 == '\0') {
      cVar1 = param_9[2];
    }
    else if (param_7 == '\x01') {
      cVar1 = param_9[3];
    }
    else {
      if (param_7 != '\x02') goto LAB_10003b43;
      cVar1 = param_9[0x25];
    }
  }
  else if (param_5 == 2) {
    if (param_7 == '\0') {
      cVar1 = param_9[4];
    }
    else if (param_7 == '\x01') {
      cVar1 = param_9[5];
    }
    else {
      if (param_7 != '\x02') goto LAB_10003b43;
      cVar1 = param_9[0x26];
    }
  }
  else {
    if (param_5 != 3) goto LAB_10003b43;
    if (param_7 == '\0') {
      cVar1 = param_9[6];
    }
    else if (param_7 == '\x01') {
      cVar1 = param_9[7];
    }
    else {
      if (param_7 != '\x02') goto LAB_10003b43;
      cVar1 = param_9[0x27];
    }
  }
  if (cVar1 == '\x01') {
    bVar2 = true;
  }
LAB_10003b43:
  param_9 = (char *)0x7e;
  if ((bVar2) || (*(char *)(param_2 + 0x41) == '\x01')) {
    uVar10 = 0x400;
    if (param_5 == 0) {
      if (param_7 == '\0') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x80;
          param_8 = 0x400;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x81;
          param_8 = 0x500;
        }
      }
      else if (param_7 == '\x01') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x83;
          param_8 = 0x600;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x84;
          param_8 = 0x700;
        }
      }
    }
    else if (param_5 == 1) {
      if (param_7 == '\0') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x86;
          param_8 = 0x800;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x87;
          param_8 = 0x900;
        }
      }
      else if (param_7 == '\x01') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x89;
          param_8 = 0xa00;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x8a;
          param_8 = 0xb00;
        }
      }
    }
    else if (param_5 == 2) {
      if (param_7 == '\0') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x8c;
          param_8 = 0xc00;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x8d;
          param_8 = 0xd00;
        }
      }
      else if (param_7 == '\x01') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x8f;
          param_8 = 0xe00;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x90;
          param_8 = 0xf00;
        }
      }
    }
    else if (param_5 == 3) {
      if (param_7 == '\0') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x92;
          param_8 = 0x1000;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x93;
          param_8 = 0x1100;
        }
      }
      else if (param_7 == '\x01') {
        if ((char)param_8 == '\0') {
          param_9 = (char *)0x95;
          param_8 = 0x1200;
        }
        else if ((char)param_8 == '\x01') {
          param_9 = (char *)0x96;
          param_8 = 0x1300;
        }
      }
    }
    bVar8 = *(byte *)(param_2 + 0x6b) & 0xe3;
    *(byte *)(param_2 + 0x6b) = bVar8;
    if ((*(char *)(param_2 + 0x22) == '\x01') || (*(char *)(param_2 + 0x22) == '\x03')) {
      bVar8 = bVar8 | 0x10;
    }
    else {
      bVar8 = bVar8 | 0x14;
    }
    *(byte *)(param_2 + 0x6b) = bVar8;
    FUN_10001220(0,param_1,param_2);
    if (param_5 == 0) {
      local_4 = CONCAT31(local_4._1_3_,0xa6);
    }
    else if (param_5 == 1) {
      local_4 = CONCAT31(local_4._1_3_,0xb6);
    }
    else if (param_5 == 2) {
      local_4 = CONCAT31(local_4._1_3_,0xc6);
    }
    else if (param_5 == 3) {
      local_4 = CONCAT31(local_4._1_3_,0xd6);
    }
    if (*(char *)(param_2 + 0x22) != '\x03') {
      FUN_10001560(local_4,param_1,param_2);
    }
    if (0x400 < param_3) {
      uVar10 = 0x2000;
    }
    if (0x2000 < param_3) {
      cVar1 = *(char *)(param_2 + 0xb0);
      if ((cVar1 == '*') || (cVar1 == '+')) {
        uVar10 = 0x10000;
      }
      if ((cVar1 != '*') && (cVar1 != '+')) {
        uVar10 = 0x20000;
      }
    }
    if (0x20000 < param_3) {
      uVar10 = 0x40000;
    }
    if (0x40000 < param_3) {
      uVar10 = 0x80000;
    }
    if (0x80000 < param_3) {
      uVar10 = 0x100000;
    }
    param_5 = 0;
    if ((*(char *)(param_2 + 0x67) == '\x01') && (*(char *)(param_2 + 0x41) == '\0')) {
      param_5 = *(int *)(param_1 + 0x1b8);
    }
    iVar9 = 2;
    if ((*(char *)(param_2 + 0xb0) == '*') || (*(char *)(param_2 + 0xb0) == '+')) {
      iVar9 = 1;
    }
    cVar1 = *(char *)(param_2 + 0x22);
    if (cVar1 == '\0') {
      *(byte *)(param_2 + 0x1d) = *(byte *)(param_2 + 0x1d) | 0x22;
      if (param_5 < (int)(uVar10 + param_5)) {
        puVar11 = (undefined1 *)(param_5 + param_4 + param_6);
        iVar6 = param_5;
        do {
          *(byte *)(param_2 + 0x1d) = *(byte *)(param_2 + 0x1d) ^ 1;
          if (*(char *)(param_2 + 0x41) == '\x01') {
            if (iVar6 < param_5 + 0x14) goto LAB_1000408e;
            uVar4 = (*DAT_100101b4)(*(undefined2 *)(param_1 + 0x74));
            local_8 = local_8 + (uVar4 & 0xff);
          }
          else if (iVar6 + param_6 < 0) {
LAB_1000408e:
            (*DAT_100101b4)(*(undefined2 *)(param_1 + 0x84));
          }
          else {
            if (param_7 == '\x02') {
              uVar3 = (*DAT_100101b4)(*(undefined2 *)(param_1 + 0x74));
            }
            else {
              uVar4 = (*DAT_100101b4)(CONCAT22((short)((uint)(iVar6 + param_6) >> 0x10),
                                               *(undefined2 *)(param_1 + 0x74)));
              uVar3 = *(undefined1 *)((uVar4 & 0xff) + param_8 + param_2);
            }
            *puVar11 = uVar3;
          }
          (*DAT_100101b8)(*(undefined2 *)(param_1 + 0x7c),*(undefined1 *)(param_2 + 0x1d));
          iVar6 = iVar6 + iVar9;
          puVar11 = puVar11 + iVar9;
        } while (iVar6 < (int)(uVar10 + param_5));
      }
    }
    else if (cVar1 == '\x01') {
      if (param_5 < (int)(uVar10 + param_5)) {
        puVar11 = (undefined1 *)(param_5 + param_4 + param_6);
        iVar6 = param_5;
        do {
          if (*(char *)(param_2 + 0x41) == '\x01') {
            if (iVar6 < param_5 + 0x14) goto LAB_10003fad;
            uVar4 = (*DAT_100101b4)(*(undefined2 *)(param_1 + 0x84));
            local_8 = local_8 + (uVar4 & 0xff);
          }
          else if (iVar6 + param_6 < 0) {
LAB_10003fad:
            (*DAT_100101b4)(*(undefined2 *)(param_1 + 0x84));
          }
          else {
            if (param_7 == '\x02') {
              uVar3 = (*DAT_100101b4)(*(undefined2 *)(param_1 + 0x84));
            }
            else {
              uVar4 = (*DAT_100101b4)(CONCAT22((short)((uint)(iVar6 + param_6) >> 0x10),
                                               *(undefined2 *)(param_1 + 0x84)));
              uVar3 = *(undefined1 *)((uVar4 & 0xff) + param_8 + param_2);
            }
            *puVar11 = uVar3;
          }
          iVar6 = iVar6 + iVar9;
          puVar11 = puVar11 + iVar9;
        } while (iVar6 < (int)(uVar10 + param_5));
      }
    }
    else if (cVar1 == '\x03') {
      uVar4 = (uint)((ulonglong)uVar10 / (ulonglong)(longlong)iVar9);
      pbVar7 = (byte *)(param_2 + 0x50dc00);
      FUN_1000e4f0((ushort)(byte)local_4,uVar4,pbVar7);
      if (*(char *)(param_2 + 0x41) == '\x01') {
        iVar6 = 0;
        iVar9 = uVar4 - (int)(0x14 / (ulonglong)(longlong)iVar9);
        if (0 < iVar9) {
          do {
            local_8 = local_8 + pbVar7[iVar6];
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar9);
        }
      }
      else {
        iVar6 = uVar10 + param_5;
        if (param_5 < iVar6) {
          iVar5 = param_5 + param_6;
          do {
            if (param_7 == '\x02') {
              if (-1 < iVar5) {
                *(byte *)(iVar5 + param_4) = *pbVar7;
              }
            }
            else if (-1 < iVar5) {
              *(undefined1 *)(iVar5 + param_4) = *(undefined1 *)((uint)*pbVar7 + param_8 + param_2);
            }
            param_5 = param_5 + iVar9;
            pbVar7 = pbVar7 + 1;
            iVar5 = iVar5 + iVar9;
          } while (param_5 < iVar6);
        }
      }
    }
    uVar10 = 1;
    if ((*(char *)(param_2 + 0xb0) == '*') || (*(char *)(param_2 + 0xb0) == '+')) {
      uVar10 = 2;
    }
    *(uint *)(param_1 + (int)param_9 * 4) = local_8 / uVar10;
  }
  return;
}

/* ===================== out29.dll 0x10004fd0 ===================== */

void __cdecl
FUN_10004fd0(char param_1,int param_2,int param_3,int param_4,int param_5,byte param_6,int param_7,
            undefined4 param_8,char *param_9)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  int iVar7;
  byte bVar8;
  int iVar9;
  int iVar10;
  byte *pbVar11;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  iVar7 = param_3;
  if (*(char *)(param_3 + 0x41) == '\0') {
    pbVar11 = (byte *)(param_3 + 0x9e);
    iVar10 = *(int *)(param_7 + (uint)*(byte *)(param_3 + 0x9d) * 4);
    pbVar1 = (byte *)(param_3 + 0x9f);
    pbVar2 = (byte *)(param_3 + 0xa0);
    pbVar3 = (byte *)(param_3 + 0xa1);
    pbVar4 = (byte *)(param_3 + 0xa2);
    pbVar5 = (byte *)(param_3 + 0xa3);
    pbVar6 = (byte *)(param_3 + 0xa4);
    param_3 = *(int *)(param_7 + 0x90);
    local_28 = *(int *)(param_7 + (uint)*pbVar11 * 4);
    local_24 = *(int *)(param_7 + 0x94);
    local_20 = *(int *)(param_7 + (uint)*pbVar2 * 4);
    local_1c = *(int *)(param_7 + (uint)*pbVar1 * 4);
    local_18 = *(int *)(param_7 + 0x98);
    local_14 = *(int *)(param_7 + (uint)*pbVar4 * 4);
    local_10 = *(int *)(param_7 + (uint)*pbVar3 * 4);
    local_c = *(int *)(param_7 + 0x9c);
    local_8 = *(int *)(param_7 + (uint)*pbVar6 * 4);
    local_4 = *(int *)(param_7 + (uint)*pbVar5 * 4);
  }
  else {
    iVar10 = *(int *)(param_7 + (uint)*(byte *)(param_3 + 0x9d) * 4);
    param_3 = iVar10;
    local_28 = iVar10;
    local_24 = iVar10;
    local_20 = iVar10;
    local_1c = iVar10;
    local_18 = iVar10;
    local_14 = iVar10;
    local_10 = iVar10;
    local_c = iVar10;
    local_8 = iVar10;
    local_4 = iVar10;
  }
  pbVar11 = (byte *)(iVar7 + 0x77);
  *pbVar11 = *(byte *)(iVar7 + 0x77) & 0x7f;
  FUN_10001490(0,param_2,iVar7);
  iVar9 = -0x77 - iVar7;
  do {
    pbVar11[-0xc] = pbVar11[-0xc] & 0xfe;
    FUN_10001220((uint)(pbVar11 + iVar9),param_2,iVar7);
    *pbVar11 = *pbVar11 | 0x60;
    FUN_10001490((uint)(pbVar11 + iVar9),param_2,iVar7);
    pbVar11 = pbVar11 + 1;
  } while ((int)(pbVar11 + iVar9) < 4);
  pbVar11 = (byte *)(iVar7 + 0x73);
  iVar9 = -0x73 - iVar7;
  do {
    *pbVar11 = *pbVar11 | 4;
    FUN_100013c0((uint)(pbVar11 + iVar9),param_2,iVar7);
    bVar8 = pbVar11[-8] & 0xe3;
    pbVar11[-8] = bVar8;
    if (*(char *)(iVar7 + 0x22) == '\x03') {
      bVar8 = bVar8 | 0x10;
    }
    else {
      bVar8 = bVar8 | 0x14;
    }
    pbVar11[-8] = bVar8;
    FUN_10001220((uint)(pbVar11 + iVar9),param_2,iVar7);
    *pbVar11 = *pbVar11 | 0xfd;
    FUN_100013c0((uint)(pbVar11 + iVar9),param_2,iVar7);
    pbVar11 = pbVar11 + 1;
  } while ((int)(pbVar11 + iVar9) < 4);
  *(byte *)(iVar7 + 0x6b) = *(byte *)(iVar7 + 0x6b) & 0xfd;
  FUN_10001220(0,param_2,iVar7);
  if (*(char *)(iVar7 + 0x22) != '\x03') {
    *(undefined1 *)(iVar7 + 0x1d) = 7;
    (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_2 + 0x7c)),7);
    (*DAT_100101b8)(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 0x7c)),
                    *(undefined1 *)(iVar7 + 0x1d));
    *(undefined1 *)(iVar7 + 0x1d) = 6;
    (*DAT_100101b8)(CONCAT22(extraout_var_02,*(undefined2 *)(param_2 + 0x7c)),6);
    (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_2 + 0x7c)),
                    *(undefined1 *)(iVar7 + 0x1d));
  }
  if ((((((param_1 == '*') || (param_1 == '\x1b')) || (param_1 == '\x1c')) ||
       (((param_1 == '&' || (param_1 == '\"')) ||
        ((param_1 == '+' || ((param_1 == '\x1d' || (param_1 == '\'')))))))) || (param_1 == '#')) ||
     (((((param_1 == '\x1e' || (param_1 == '(')) || (param_1 == '$')) ||
       ((param_1 == '\x1f' || (param_1 == ')')))) || (param_1 == '%')))) {
    FUN_10003240(param_2,iVar7,param_4,iVar10,local_28,param_3,0,param_5,param_6,param_9);
  }
  if ((((param_1 == '+') || (param_1 == '\x1d')) ||
      (((param_1 == '\'' || (((param_1 == '#' || (param_1 == '\x1e')) || (param_1 == '(')))) ||
       (((param_1 == '$' || (param_1 == '\x1f')) || (param_1 == ')')))))) || (param_1 == '%')) {
    FUN_10003240(param_2,iVar7,param_4,local_1c,local_20,local_24,1,param_5,param_6,param_9);
  }
  if (((param_1 == '\x1e') || (param_1 == '(')) ||
     ((param_1 == '$' || (((param_1 == '\x1f' || (param_1 == ')')) || (param_1 == '%')))))) {
    FUN_10003240(param_2,iVar7,param_4,local_10,local_14,local_18,2,param_5,param_6,param_9);
  }
  if (((param_1 == '\x1f') || (param_1 == ')')) || (param_1 == '%')) {
    FUN_10003240(param_2,iVar7,param_4,local_4,local_8,local_c,3,param_5,param_6,param_9);
  }
  return;
}

/* ===================== out29.dll 0x10008e70 ===================== */

void softwareCapture(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5,
                    int param_6)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  DWORD DVar5;
  uint uVar6;
  int iVar7;
  byte *pbVar8;
  int iVar9;
  int in_stack_0000002c;
  int in_stack_00000030;
  uint in_stack_00000038;
  byte abStackY_e4 [128];
  byte abStack_3a [26];
  undefined1 local_20 [32];
  
                    /* 0x8e70  21  softwareCapture */
  bVar1 = abStackY_e4[(in_stack_00000038 & 0xff) + 0x92];
  bVar2 = abStack_3a[(in_stack_00000038 & 0xff) - 0xc];
  if (param_1 == 0) {
    pbVar8 = (byte *)(in_stack_00000030 + 0x6b);
    do {
      bVar3 = *pbVar8 & 0xe3;
      *pbVar8 = bVar3;
      if (*(char *)(in_stack_00000030 + 0x22) == '\0') {
        bVar3 = bVar3 | 0x14;
      }
      else {
        bVar3 = bVar3 | 0x10;
      }
      *pbVar8 = bVar3;
      FUN_10001220((uint)(pbVar8 + (-0x6b - in_stack_00000030)),in_stack_0000002c,in_stack_00000030)
      ;
      pbVar8 = pbVar8 + 1;
    } while ((int)(pbVar8 + (-0x6b - in_stack_00000030)) < 4);
    *(byte *)(in_stack_00000030 + 0x77) = *(byte *)(in_stack_00000030 + 0x77) & 0xfe | 0x60;
    FUN_10001490(0,in_stack_0000002c,in_stack_00000030);
    *(byte *)(in_stack_00000030 + 0x6b) = *(byte *)(in_stack_00000030 + 0x6b) & 0x3e;
    FUN_10001220(0,in_stack_0000002c,in_stack_00000030);
  }
  iVar9 = 0;
  if (bVar2 != 0) {
    do {
      DVar5 = GetTickCount();
      uVar6 = DVar5 - *(int *)(in_stack_0000002c + 0xfd4);
      while (uVar6 < bVar1) {
        DVar5 = GetTickCount();
        uVar6 = DVar5 - *(int *)(in_stack_0000002c + 0xfd4);
      }
      DVar5 = GetTickCount();
      *(DWORD *)(in_stack_0000002c + 0xfd4) = DVar5;
      if (*(char *)(in_stack_00000030 + 0x22) == '\x03') {
        FUN_1000e4f0(0xa6,10,local_20);
      }
      else {
        iVar7 = 10;
        do {
          (*DAT_100101b4)();
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
      *(byte *)(in_stack_00000030 + 0x6b) = *(byte *)(in_stack_00000030 + 0x6b) & 0x3e | 0x40;
      FUN_10001220(0,in_stack_0000002c,in_stack_00000030);
      if (*(char *)(in_stack_00000030 + 0x22) == '\x03') {
        FUN_1000e4f0(0xa6,1,(LPVOID)(param_1 + iVar9 + param_2));
      }
      else {
        FUN_10001560(0xa6,in_stack_0000002c,in_stack_00000030);
        uVar4 = (*DAT_100101b4)(CONCAT22(extraout_var,*(undefined2 *)(in_stack_0000002c + 0x84)));
        *(undefined1 *)(param_1 + iVar9 + param_2) = uVar4;
      }
      *(byte *)(in_stack_00000030 + 0x6b) = *(byte *)(in_stack_00000030 + 0x6b) | 0xc0;
      FUN_10001220(0,in_stack_0000002c,in_stack_00000030);
      if (*(char *)(in_stack_00000030 + 0x22) == '\x03') {
        FUN_1000e4f0(0xa6,1,(LPVOID)(param_1 + iVar9 + param_3));
      }
      else {
        FUN_10001560(0xa6,in_stack_0000002c,in_stack_00000030);
        uVar4 = (*DAT_100101b4)(CONCAT22(extraout_var_01,*(undefined2 *)(in_stack_0000002c + 0x84)))
        ;
        *(undefined1 *)(param_1 + iVar9 + param_3) = uVar4;
      }
      *(byte *)(in_stack_00000030 + 0x6b) = *(byte *)(in_stack_00000030 + 0x6b) & 0x3e;
      FUN_10001220(0,in_stack_0000002c,in_stack_00000030);
      if (*(char *)(in_stack_00000030 + 0x22) == '\x03') {
        FUN_1000e4f0(0xa6,1,(LPVOID)(param_1 + iVar9 + param_6));
      }
      else {
        FUN_10001560(0xa6,in_stack_0000002c,in_stack_00000030);
        uVar4 = (*DAT_100101b4)(CONCAT22(extraout_var_00,*(undefined2 *)(in_stack_0000002c + 0x84)))
        ;
        *(undefined1 *)(param_1 + iVar9 + param_6) = uVar4;
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < (int)(uint)bVar2);
  }
  return;
}

