
undefined1 FindHardware(undefined1 *param_1,DWORD param_2,uint param_3,undefined4 param_4)

{
  byte bVar1;
  bool bVar2;
  uint uVar3;
  bool bVar4;
  char cVar5;
  DWORD DVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  undefined2 extraout_var_08;
  undefined2 extraout_var_09;
  undefined2 extraout_var_10;
  undefined2 extraout_var_11;
  undefined2 extraout_var_12;
  undefined2 extraout_var_13;
  undefined2 extraout_var_14;
  undefined2 extraout_var_15;
  byte bVar9;
  undefined1 uVar10;
  int iVar11;
  int local_3c [15];
  
                    /* 0xbaa0  6  FindHardware */
  uVar3 = param_3;
  DVar6 = GetTickCount();
  bVar2 = false;
  *(DWORD *)(param_2 + 0xfd4) = DVar6;
  *(undefined1 *)(param_3 + 1000) = 1;
  *(undefined1 *)(param_3 + 0xaf) = 0xff;
  *(undefined4 *)(param_2 + 0x16c) = param_4;
  *(undefined1 *)(param_3 + 0x9d) = 0;
  *(undefined1 *)(param_3 + 0x9e) = 1;
  *(undefined1 *)(param_3 + 0x9f) = 2;
  *(undefined1 *)(param_3 + 0xa0) = 3;
  *(undefined1 *)(param_3 + 0xa1) = 4;
  *(undefined1 *)(param_3 + 0xa2) = 5;
  *(undefined1 *)(param_3 + 0xa3) = 6;
  *(undefined1 *)(param_3 + 0xa4) = 7;
  *(undefined1 *)(param_3 + 0xa5) = 0;
  *(undefined1 *)(param_3 + 0xa6) = 1;
  *(undefined1 *)(param_3 + 0xa7) = 2;
  *(undefined1 *)(param_3 + 0xa8) = 3;
  *(undefined1 *)(param_3 + 0xa9) = 4;
  *(undefined1 *)(param_3 + 0xaa) = 5;
  *(undefined1 *)(param_3 + 0xab) = 6;
  *(undefined1 *)(param_3 + 0xac) = 7;
  *(undefined4 *)(param_2 + 0x1b8) = 0;
  *(undefined4 *)(param_2 + 0x1bc) = 0x80400;
  DAT_100101b8 = FUN_10001120;
  DAT_100101b4 = FUN_10001010;
  if (*(int *)(param_2 + 0x16c) == 2) {
    DAT_100101b8 = FUN_10001110;
    DAT_100101b4 = (code *)&LAB_10001000;
  }
  *(undefined1 *)(param_3 + 0x3ef) = 0;
  *(undefined1 *)(param_3 + 0x3f0) = 0;
  uVar7 = FUN_1000e360(0x5e3,0x13c,param_2);
  iVar11 = 0x3bc;
  if ((char)uVar7 == '\x01') {
LAB_1000bce5:
    FUN_1000df20(0xff);
    FUN_1000df60();
    *(undefined1 *)(param_3 + 0x22) = 0;
    uVar8 = FUN_1000df60();
    if ((uVar8 & 0x10) != 0) {
      FUN_1000df20(0);
      FUN_1000df60();
      uVar8 = FUN_1000df60();
      if ((uVar8 & 0x10) == 0) {
        *(undefined1 *)(param_3 + 0x3ef) = 4;
        DAT_100101b4 = FUN_1000e410;
        DAT_100101b8 = FUN_1000e5b0;
        *(undefined1 *)(param_3 + 0x22) = 3;
        *(undefined1 *)(param_3 + 0x6a) = 0;
        *(undefined4 *)(param_2 + 0x74) = 0x3bc;
        *(undefined4 *)(param_2 + 0x78) = 0x3bd;
        *(undefined4 *)(param_2 + 0x7c) = 0x3be;
        *(undefined4 *)(param_2 + 0x80) = 0x3bf;
        *(undefined4 *)(param_2 + 0x84) = 0x3c0;
        bVar2 = true;
        *(undefined4 *)(param_2 + 0x88) = 0x3c1;
        *(undefined4 *)(param_2 + 0x8c) = 0x3c2;
        *(undefined4 *)(param_2 + 0x90) = 0x3c3;
        FUN_1000e000(0x10,4);
        FUN_1000dfc0(local_3c);
        *(undefined1 *)(param_3 + 0x3f0) = 4;
        if (local_3c[0] == 1) {
          *(undefined1 *)(param_3 + 0x3f0) = 3;
        }
        *(undefined1 *)(param_3 + 0x73) = 0xff;
        FUN_100013c0(0,param_2,param_3);
        *(undefined1 *)(param_3 + 0x73) = 0;
        FUN_100013c0(0,param_2,param_3);
        (*DAT_100101b4)(CONCAT22(extraout_var_09,*(undefined2 *)(param_2 + 0x74)));
      }
    }
    if (*(char *)(param_3 + 0x22) == '\x03') goto LAB_1000c067;
    FUN_1000e400();
  }
  else {
    uVar7 = FUN_1000e360(0x5e3,0x185,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x181,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x180,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x182,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x183,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x184,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x186,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x187,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x188,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x5e3,0x189,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x3195,0x20,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
    uVar7 = FUN_1000e360(0x10,0x100,param_2);
    if ((char)uVar7 == '\x01') goto LAB_1000bce5;
  }
  if (*(char *)(param_3 + 0x22) == '\x03') goto LAB_1000c067;
  *(undefined1 *)(param_3 + 0x20) = 0;
  *(undefined4 *)(param_2 + 0x74) = 0x3bc;
  *(undefined4 *)(param_2 + 0x78) = 0x3bd;
  (*DAT_100101b8)(0x3be,0xc4);
  bVar4 = FindPort(0x3bc);
  if (bVar4) {
    cVar5 = FUN_10001150(0,param_2,param_3);
    if (cVar5 != '\x01') goto LAB_1000be4a;
    bVar2 = true;
    iVar11 = 0x3bc;
    *(undefined1 *)(param_3 + 0x3ef) = 3;
  }
  else {
LAB_1000be4a:
    if (!bVar2) {
      *(undefined4 *)(param_2 + 0x74) = 0x378;
      *(undefined4 *)(param_2 + 0x78) = 0x379;
      (*DAT_100101b8)(0x37a,0xc4);
      bVar4 = FindPort(0x378);
      if (bVar4) {
        cVar5 = FUN_10001150(0,param_2,param_3);
        if (cVar5 == '\x01') {
          bVar2 = true;
          iVar11 = 0x378;
          *(undefined1 *)(param_3 + 0x3ef) = 1;
          goto LAB_1000bef4;
        }
      }
      *(undefined4 *)(param_2 + 0x74) = 0x278;
      *(undefined4 *)(param_2 + 0x78) = 0x279;
      (*DAT_100101b8)(0x27a,0xc4);
      bVar4 = FindPort(0x278);
      if (bVar4) {
        cVar5 = FUN_10001150(0,param_2,param_3);
        if (cVar5 == '\x01') {
          bVar2 = true;
          iVar11 = 0x278;
          *(undefined1 *)(param_3 + 0x3ef) = 2;
        }
      }
    }
  }
LAB_1000bef4:
  *(int *)(param_2 + 0x7c) = iVar11 + 2;
  *(int *)(param_2 + 0x80) = iVar11 + 3;
  *(int *)(param_2 + 0x84) = iVar11 + 4;
  *(int *)(param_2 + 0x88) = iVar11 + 5;
  *(int *)(param_2 + 0x8c) = iVar11 + 6;
  *(int *)(param_2 + 0x90) = iVar11 + 7;
  FUN_10001bf0(param_2,param_3);
  *(undefined1 *)(param_3 + 0x20) = 0;
  if (bVar2) {
    *(undefined1 *)(param_3 + 0x20) = 1;
    *(undefined1 *)(param_3 + 0x3f0) = 2;
  }
  if (*(char *)(param_3 + 0x22) == '\x01') {
    *(undefined1 *)(param_3 + 0x20) = 2;
    *(undefined1 *)(param_3 + 0x3f0) = 1;
  }
  (*DAT_100101b8)(CONCAT22(extraout_var_10,*(undefined2 *)(param_2 + 0x74)),0xb7);
  (*DAT_100101b8)(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 0x74)),0xb7);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_04,*(undefined2 *)(param_2 + 0x7c)),0xc);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_11,*(undefined2 *)(param_2 + 0x7c)),0xc);
  *(undefined1 *)(param_3 + 0x1d) = 7;
  (*DAT_100101b8)(CONCAT22(extraout_var_00,*(undefined2 *)(param_2 + 0x7c)),7);
  *(undefined1 *)(param_3 + 0x1d) = 7;
  (*DAT_100101b8)(CONCAT22(extraout_var_05,*(undefined2 *)(param_2 + 0x7c)),7);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_12,*(undefined2 *)(param_2 + 0x7c)),0xc);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_01,*(undefined2 *)(param_2 + 0x7c)),0xc);
  (*DAT_100101b8)(CONCAT22(extraout_var_06,*(undefined2 *)(param_2 + 0x74)),0xbc);
  (*DAT_100101b8)(CONCAT22(extraout_var_13,*(undefined2 *)(param_2 + 0x74)),0xbc);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_02,*(undefined2 *)(param_2 + 0x7c)),0xc);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_07,*(undefined2 *)(param_2 + 0x7c)),0xc);
  *(undefined1 *)(param_3 + 0x1d) = 7;
  (*DAT_100101b8)(CONCAT22(extraout_var_14,*(undefined2 *)(param_2 + 0x7c)),7);
  *(undefined1 *)(param_3 + 0x1d) = 7;
  (*DAT_100101b8)(CONCAT22(extraout_var_03,*(undefined2 *)(param_2 + 0x7c)),7);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_08,*(undefined2 *)(param_2 + 0x7c)),0xc);
  *(undefined1 *)(param_3 + 0x1d) = 0xc;
  (*DAT_100101b8)(CONCAT22(extraout_var_15,*(undefined2 *)(param_2 + 0x7c)),0xc);
LAB_1000c067:
  param_3 = 0;
  iVar11 = 0;
  bVar9 = 0;
  do {
    FUN_10001e10(param_2,uVar3);
    bVar1 = *(byte *)(uVar3 + 0xb1);
    if (bVar9 == (bVar1 & 7)) {
      param_3 = param_3 + 1;
    }
    else {
      param_3 = 0;
    }
    if (5 < (int)param_3) {
      *(byte *)(uVar3 + 0x3ed) = bVar1 & 4;
      *(byte *)(uVar3 + 0xad) = bVar1 & 2;
      *(byte *)(uVar3 + 0x3f4) = bVar1 & 8;
      *(byte *)(uVar3 + 0x3eb) = bVar1 & 2;
      *(byte *)(uVar3 + 0x3f2) = bVar1 & 1;
      iVar11 = 0xfa;
    }
    iVar11 = iVar11 + 1;
    bVar9 = bVar1 & 7;
  } while (iVar11 < 200);
  uVar10 = 0x1b;
  if ((*(byte *)(uVar3 + 0xb1) & 1) != 0) {
    uVar10 = 0x1c;
  }
  cVar5 = FUN_10001ec0(param_2,uVar3);
  if (cVar5 == '\x04') {
    uVar10 = 0x1d;
  }
  cVar5 = FUN_10001ec0(param_2,uVar3);
  if (cVar5 == '\x06') {
    uVar10 = 0x1e;
  }
  cVar5 = FUN_10001ec0(param_2,uVar3);
  if (cVar5 == '\b') {
    uVar10 = 0x1f;
  }
  if (*(char *)(uVar3 + 0xad) != '\0') {
    if (((*(char *)(uVar3 + 0x3f4) == '\0') && (*(char *)(uVar3 + 0x3ed) == '\0')) &&
       (*(char *)(uVar3 + 0x3f2) == '\0')) {
      uVar10 = 0x2a;
      cVar5 = FUN_10001ec0(param_2,uVar3);
      if (cVar5 == '\x04') {
        uVar10 = 0x2b;
      }
    }
    if (*(char *)(uVar3 + 0x3f2) == '\x01') {
      uVar10 = 0x1c;
      cVar5 = FUN_10001ec0(param_2,uVar3);
      if (cVar5 == '\x04') {
        uVar10 = 0x1d;
      }
    }
    if (((*(char *)(uVar3 + 0x3f4) == '\b') && (*(char *)(uVar3 + 0x3ed) == '\0')) &&
       (*(char *)(uVar3 + 0x3f2) == '\0')) {
      uVar10 = 0x1c;
      cVar5 = FUN_10001ec0(param_2,uVar3);
      if (cVar5 == '\x04') {
        uVar10 = 0x1d;
      }
    }
    if (((*(char *)(uVar3 + 0x3f4) == '\0') && (*(char *)(uVar3 + 0x3ed) == '\x04')) &&
       (*(char *)(uVar3 + 0x3f2) == '\0')) {
      uVar10 = 0x26;
      cVar5 = FUN_10001ec0(param_2,uVar3);
      if (cVar5 == '\x04') {
        uVar10 = 0x27;
      }
    }
    if (((*(char *)(uVar3 + 0x3f4) == '\b') && (*(char *)(uVar3 + 0x3ed) == '\x04')) &&
       (*(char *)(uVar3 + 0x3f2) == '\0')) {
      uVar10 = 0x22;
      cVar5 = FUN_10001ec0(param_2,uVar3);
      if (cVar5 == '\x04') {
        uVar10 = 0x23;
      }
    }
  }
  *(undefined1 *)(uVar3 + 0xb0) = uVar10;
  if (bVar2) {
    *(undefined1 *)(uVar3 + 0x6a) = 0;
  }
  *param_1 = uVar10;
  if (!bVar2) {
    *param_1 = 0;
  }
  *(undefined4 *)(param_2 + 0x200) = 0xfb00;
  *(undefined4 *)(param_2 + 0x204) = 0xfb00;
  *(undefined4 *)(param_2 + 0x208) = 0xfb00;
  *(undefined4 *)(param_2 + 0x20c) = 0xfb00;
  *(undefined4 *)(param_2 + 0x210) = 0xfb00;
  *(undefined4 *)(param_2 + 0x214) = 0xfb00;
  *(undefined4 *)(param_2 + 0x218) = 0xfb00;
  *(undefined4 *)(param_2 + 0x21c) = 0xfb00;
  *(undefined4 *)(param_2 + 0x220) = 0xfb00;
  *(undefined4 *)(param_2 + 0x224) = 0xfb00;
  *(undefined4 *)(param_2 + 0x228) = 0xfb00;
  *(undefined4 *)(param_2 + 0x22c) = 0xfb00;
  *(undefined4 *)(param_2 + 0x230) = 0xfb00;
  *(undefined4 *)(param_2 + 0x234) = 0xfb00;
  *(undefined4 *)(param_2 + 0x238) = 0xfb00;
  *(undefined4 *)(param_2 + 0x23c) = 0xfb00;
  *(undefined4 *)(param_2 + 0x240) = 0xfb00;
  *(undefined4 *)(param_2 + 0x244) = 0xfb00;
  *(undefined4 *)(param_2 + 0x248) = 0xfb00;
  *(undefined4 *)(param_2 + 0x250) = 0xfb00;
  *(undefined4 *)(param_2 + 0x254) = 0xfb00;
  *(undefined4 *)(param_2 + 600) = 0xfb00;
  *(undefined4 *)(param_2 + 0x25c) = 0xfb00;
  FUN_10005ef0(CONCAT31(0xfb,*(undefined1 *)(uVar3 + 0xb0)),param_2,uVar3,0,'\n');
  FUN_10005670(0,*(char *)(uVar3 + 0xb0),0,10,0,param_2,uVar3);
  *(undefined4 *)(param_2 + 0x1c4) = 4000;
  *(undefined4 *)(param_2 + 0x1d4) = 4000;
  *(undefined4 *)(param_2 + 0x1c8) = 4000;
  *(undefined4 *)(param_2 + 0x1d8) = 4000;
  FUN_10002930(param_2,uVar3,0xfa,0xfa,0xfa,0xfa);
  FUN_1000e600();
  return uVar10;
}

