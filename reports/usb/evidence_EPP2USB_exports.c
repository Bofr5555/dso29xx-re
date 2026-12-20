=== 0x10001110.c // name: _GLWriteSPPDataPort@4
void _GLWriteSPPDataPort_4(undefined1 param_1)

{
  undefined1 local_1;
  
                    /* 0x1110  12  _GLWriteSPPDataPort@4 */
  local_1 = param_1;
  FUN_10001500(0x88,1,&local_1);
  return;
}

=== 0x10001240.c // name: _SetKyeParm@4
void _SetKyeParm_4(undefined4 *param_1)

{
  undefined1 local_8;
  undefined4 local_7;
  undefined2 local_3;
  
                    /* 0x1240  17  _SetKyeParm@4 */
  local_7 = *param_1;
  local_3 = *(undefined2 *)(param_1 + 1);
  local_8 = 4;
  FUN_10001500(0x82,8,&local_8);
  return;
}

=== 0x10001080.c // name: _GLGpioWrite@4
void _GLGpioWrite_4(undefined1 param_1)

{
  undefined1 local_1;
  
                    /* 0x1080  5  _GLGpioWrite@4 */
  local_1 = param_1;
  FUN_10001500(0x8b,1,&local_1);
  return;
}

=== 0x10001280.c // name: _SetTamaParm@4
void _SetTamaParm_4(undefined4 *param_1)

{
  undefined1 local_8;
  undefined4 local_7;
  undefined2 local_3;
  undefined1 local_1;
  
                    /* 0x1280  18  _SetTamaParm@4 */
  _SetKyeParm_4(param_1);
  local_3 = *(undefined2 *)((int)param_1 + 10);
  local_7 = *(undefined4 *)((int)param_1 + 6);
  local_1 = *(undefined1 *)(param_1 + 3);
  local_8 = 8;
  FUN_10001500(0x82,8,&local_8);
  return;
}

=== 0x10001430.c // name: _UsbWriteScannerFw@8
void _UsbWriteScannerFw_8(LPCVOID param_1,DWORD param_2)

{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  DWORD local_4;
  
                    /* 0x1430  26  _UsbWriteScannerFw@8 */
  local_8 = 1;
  local_7 = 1;
  local_6 = 0;
  local_5 = 0;
  local_4 = param_2;
  FUN_10001670(param_1,param_2,(int)&local_8);
  return;
}

=== 0x10001170.c // name: _GLWriteEPPAddressPort@4
void _GLWriteEPPAddressPort_4(undefined1 param_1)

{
  undefined1 local_1;
  
                    /* 0x1170  9  _GLWriteEPPAddressPort@4 */
  local_1 = param_1;
  FUN_10001500(0x83,1,&local_1);
  return;
}

=== 0x100010b0.c // name: _GLGpioOE@4
void _GLGpioOE_4(undefined1 param_1)

{
  undefined1 local_1;
  
                    /* 0x10b0  3  _GLGpioOE@4 */
  local_1 = param_1;
  FUN_10001500(0x89,1,&local_1);
  return;
}

=== 0x100012d0.c // name: _PlustekUsbReadScannerLines@16
int _PlustekUsbReadScannerLines_16(LPVOID param_1,ushort param_2,ushort param_3,undefined1 param_4)

{
  int iVar1;
  DWORD nNumberOfBytesToRead;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  ushort local_8;
  ushort local_6;
  DWORD local_4;
  
                    /* 0x12d0  15  _PlustekUsbReadScannerLines@16 */
  local_4 = 0;
  local_c = 0;
  local_b = 0xc;
  local_9 = 0;
  local_8 = param_2;
  nNumberOfBytesToRead = (uint)param_3 * (uint)param_2 + 0xd;
  local_6 = param_3;
  local_a = param_4;
  iVar1 = FUN_10001500(0x82,8,&local_c);
  if (iVar1 == 0) {
    return 0;
  }
  if (nNumberOfBytesToRead != 0) {
    iVar1 = ReadFile(DAT_10005a4c,param_1,nNumberOfBytesToRead,&local_4,(LPOVERLAPPED)0x0);
  }
  return iVar1;
}

=== 0x10001ab0.c // name: _FeiyaWriteSector@16
BOOL _FeiyaWriteSector_16(LPCVOID param_1,ushort param_2,ushort param_3,undefined1 param_4)

{
  int iVar1;
  BOOL BVar2;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  ushort local_8;
  ushort local_6;
  DWORD local_4;
  
                    /* 0x1ab0  2  _FeiyaWriteSector@16 */
  local_4 = 0;
  local_c = 1;
  local_b = 0xc;
  local_9 = 0;
  local_8 = param_2;
  local_6 = param_3;
  local_a = param_4;
  iVar1 = FUN_10001500(0x82,8,&local_c);
  if (iVar1 == 0) {
    return 0;
  }
  BVar2 = WriteFile(DAT_10005a4c,param_1,(uint)param_3 * (uint)param_2,&local_4,(LPOVERLAPPED)0x0);
  return BVar2;
}

=== 0x10001360.c // name: _UsbReadScannerLines@16
int _UsbReadScannerLines_16(LPVOID param_1,ushort param_2,ushort param_3,undefined1 param_4)

{
  int iVar1;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  ushort local_8;
  ushort local_6;
  DWORD local_4;
  
                    /* 0x1360  23  _UsbReadScannerLines@16 */
  local_4 = 0;
  local_c = 0;
  local_b = 0xc;
  local_9 = 0;
  local_8 = param_2;
  local_6 = param_3;
  local_a = param_4;
  iVar1 = FUN_10001500(0x82,8,&local_c);
  if (iVar1 == 0) {
    return 0;
  }
  if ((uint)param_3 * (uint)param_2 != 0) {
    iVar1 = ReadFile(DAT_10005a4c,param_1,(uint)param_3 * (uint)param_2,&local_4,(LPOVERLAPPED)0x0);
  }
  return iVar1;
}

=== 0x100011a0.c // name: _GLWriteSPPControlPort@4
void _GLWriteSPPControlPort_4(undefined1 param_1)

{
  undefined1 local_1;
  
                    /* 0x11a0  11  _GLWriteSPPControlPort@4 */
  DAT_10005030 = param_1;
  local_1 = param_1;
  FUN_10001500(0x87,1,&local_1);
  return;
}

=== 0x10001870.c // name: _UsbReadScannerFast@12
BOOL _UsbReadScannerFast_12(LPVOID param_1,DWORD param_2,undefined1 param_3)

{
  short sVar1;
  int iVar2;
  BOOL BVar3;
  uint uVar4;
  DWORD nNumberOfBytesToRead;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  undefined4 local_8;
  DWORD local_4;
  
                    /* 0x1870  22  _UsbReadScannerFast@12 */
  uVar4 = param_2 / 0xf000 & 0xffff;
  nNumberOfBytesToRead = uVar4 * 0xf000;
  sVar1 = (short)(param_2 / 0xf000);
  if (sVar1 != 0) {
    local_c = 0;
    local_a = param_3;
    local_9 = 0;
    local_b = 4;
    local_8 = CONCAT22(sVar1,0xf000);
    iVar2 = FUN_10001500(0x82,8,&local_c);
    if (iVar2 == 0) {
      return 0;
    }
    BVar3 = ReadFile(DAT_10005a4c,param_1,nNumberOfBytesToRead,&local_4,(LPOVERLAPPED)0x0);
    if (BVar3 == 0) {
      return 0;
    }
    param_2 = param_2 + uVar4 * -0xf000;
    param_1 = (LPVOID)((int)param_1 + nNumberOfBytesToRead);
  }
  if (param_2 == 0) {
    return 1;
  }
  local_c = 0;
  local_b = 0;
  local_a = param_3;
  local_9 = 0;
  local_8 = param_2;
  iVar2 = FUN_10001500(0x82,8,&local_c);
  if (iVar2 == 0) {
    return 0;
  }
  BVar3 = ReadFile(DAT_10005a4c,param_1,param_2,&local_4,(LPOVERLAPPED)0x0);
  return BVar3;
}

=== 0x100010e0.c // name: _GLGpioRead@0
uint _GLGpioRead_0(void)

{
  int iVar1;
  byte local_1;
  
                    /* 0x10e0  4  _GLGpioRead@0 */
  iVar1 = FUN_100014b0(0x8a,1,&local_1);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return (uint)local_1;
}

=== 0x10001b60.c // name: _UsbMotorControl@16
void _UsbMotorControl_16(undefined2 param_1,undefined2 param_2,undefined1 param_3,undefined1 param_4
                        )

{
  undefined2 local_8;
  undefined2 local_6;
  undefined1 local_4;
  undefined1 local_3;
  
                    /* 0x1b60  20  _UsbMotorControl@16 */
  local_8 = param_1;
  local_4 = param_3;
  local_6 = param_2;
  local_3 = param_4;
  FUN_10001500(0x89,6,&local_8);
  return;
}

=== 0x100011d0.c // name: _GLReadSPPControlPort@0
undefined1 _GLReadSPPControlPort_0(void)

{
                    /* 0x11d0  7  _GLReadSPPControlPort@0 */
  return DAT_10005030;
}

=== 0x10001ba0.c // name: _StopImage@0
void _StopImage_0(void)

{
  undefined1 local_1;
  
                    /* 0x1ba0  19  _StopImage@0 */
  FUN_10001500(0x87,1,&local_1);
  return;
}

=== 0x10001a20.c // name: _FeiyaReadSector@16
BOOL _FeiyaReadSector_16(LPVOID param_1,ushort param_2,ushort param_3,undefined1 param_4)

{
  int iVar1;
  BOOL BVar2;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  ushort local_8;
  ushort local_6;
  DWORD local_4;
  
                    /* 0x1a20  1  _FeiyaReadSector@16 */
  local_4 = 0;
  local_c = 0;
  local_b = 0xc;
  local_8 = param_2;
  local_6 = param_3;
  local_a = param_4;
  local_9 = 0;
  iVar1 = FUN_10001500(0x82,8,&local_c);
  if (iVar1 == 0) {
    return 0;
  }
  BVar2 = ReadFile(DAT_10005a4c,param_1,(uint)param_3 * (uint)param_2 + 8,&local_4,(LPOVERLAPPED)0x0
                  );
  return BVar2;
}

=== 0x10001990.c // name: _PIEUsbReadScannerLines@16
BOOL _PIEUsbReadScannerLines_16(LPVOID param_1,ushort param_2,ushort param_3,undefined1 param_4)

{
  int iVar1;
  BOOL BVar2;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  ushort local_8;
  ushort local_6;
  DWORD local_4;
  
                    /* 0x1990  14  _PIEUsbReadScannerLines@16 */
  local_4 = 0;
  local_c = 0;
  local_b = 0xc;
  local_8 = param_2;
  local_6 = param_3;
  local_a = param_4;
  local_9 = 0;
  iVar1 = FUN_10001500(0x82,8,&local_c);
  if (iVar1 == 0) {
    return 0;
  }
  BVar2 = ReadFile(DAT_10005a4c,param_1,(uint)param_3 * (uint)param_2 + 0xb,&local_4,
                   (LPOVERLAPPED)0x0);
  return BVar2;
}

=== 0x10001140.c // name: _GLWriteEPPDataPort@4
void _GLWriteEPPDataPort_4(undefined1 param_1)

{
  undefined1 local_1;
  
                    /* 0x1140  10  _GLWriteEPPDataPort@4 */
  local_1 = param_1;
  FUN_10001500(0x85,1,&local_1);
  return;
}

=== 0x100013f0.c // name: _UsbWriteScanner@12
void _UsbWriteScanner_12(LPCVOID param_1,DWORD param_2,undefined1 param_3)

{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  
                    /* 0x13f0  24  _UsbWriteScanner@12 */
  local_7 = 0;
  local_6 = param_3;
  local_5 = 0;
  local_8 = 1;
  FUN_10001670(param_1,param_2,(int)&local_8);
  return;
}

=== 0x10001550.c // name: _UsbReadScanner@12
void _UsbReadScanner_12(LPVOID param_1,DWORD param_2,undefined1 param_3)

{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  
                    /* 0x1550  21  _UsbReadScanner@12 */
  local_8 = 0;
  local_7 = 0;
  local_6 = param_3;
  local_5 = 0;
  FUN_10001590(param_1,param_2,(int)&local_8);
  return;
}

=== 0x10001b40.c // name: _OpenScanner@0
void _OpenScanner_0(void)

{
  undefined1 local_1;
  
                    /* 0x1b40  13  _OpenScanner@0 */
  FUN_10001500(0x8b,1,&local_1);
  return;
}

=== 0x10001470.c // name: _UsbWriteScannerAD@8
void _UsbWriteScannerAD_8(LPCVOID param_1,DWORD param_2)

{
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  DWORD local_4;
  
                    /* 0x1470  25  _UsbWriteScannerAD@8 */
  local_6 = 0;
  local_5 = 0;
  local_4 = param_2;
  local_8 = 1;
  local_7 = 0x11;
  FUN_10001670(param_1,param_2,(int)&local_8);
  return;
}

=== 0x10001bc0.c // name: _ReadTimer@0
undefined4 _ReadTimer_0(void)

{
  int iVar1;
  undefined4 local_4;
  
                    /* 0x1bc0  16  _ReadTimer@0 */
  iVar1 = FUN_100014b0(0x86,4,&local_4);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return local_4;
}

=== 0x10001bf0.c // name: _WriteAFE@8
void _WriteAFE_8(undefined1 param_1,undefined1 param_2)

{
  undefined1 local_2;
  undefined1 local_1;
  
                    /* 0x1bf0  27  _WriteAFE@8 */
  local_2 = param_1;
  local_1 = param_2;
  FUN_10001500(0x88,2,&local_2);
  return;
}

=== 0x10001210.c // name: _GLReadEPPDataPort@0
uint _GLReadEPPDataPort_0(void)

{
  int iVar1;
  byte local_1;
  
                    /* 0x1210  6  _GLReadEPPDataPort@0 */
  iVar1 = FUN_100014b0(0x84,1,&local_1);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return (uint)local_1;
}

=== 0x100011e0.c // name: _GLReadSPPStatusPort@0
uint _GLReadSPPStatusPort_0(void)

{
  int iVar1;
  byte local_1;
  
                    /* 0x11e0  8  _GLReadSPPStatusPort@0 */
  iVar1 = FUN_100014b0(0x86,1,&local_1);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  return (uint)local_1;
}

