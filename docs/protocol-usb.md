# DSO-29xx — the USB path (Genesys USB-to-EPP adapter)

Job `usb`, 2026-12-20. Static analysis only (REA 7.2.0 / Ghidra 12.2 in the sandbox); nothing was run.
Evidence lives in `reports/usb/` (see section 12). Every claim is tagged:

- **CONFIRMED**: read directly from decompiled code, disassembly, an INF or a string.
- **INFERRED**: reasoned from confirmed facts or from outside knowledge (usbscan.sys, Genesys GL640 bridges).
- **UNKNOWN**: not recoverable from the material.

Addresses are virtual addresses in the named binary. "out29" means
`input/dso29xxb/dso29xx_cab/out29.dll` (2005-10-09, sha256 `bd56942c…`) unless stated otherwise.

---

## 0. Summary

1. **The DSO-29xx B instrument speaks only parallel port.** The "USB 2.0 Adapter" is a separate box
   on the DB-25 with a Genesys Logic USB-to-parallel (EPP/SPP) bridge chip in it (owner information;
   consistent with the manual, `docs/text/users_manual_dso29xxb.txt:183-194`). The host software talks
   to the **bridge chip's own register interface**. It does not talk to the scope over USB. The bridge then
   generates EPP/SPP cycles on the DB-25.
2. **The bridge register map is the Genesys "scanner controller" map** (CONFIRMED by the export names
   in Genesys' own `EPP2USB.DLL`): vendor control request `wValue` = 0x82 bulk setup, 0x83 EPP address,
   0x84 EPP data read, 0x85 EPP data write, 0x86 SPP status, 0x87 SPP control, 0x88 SPP data,
   0x89–0x8B GPIO. out29 also uses 0x8C and 0x8E, which EPP2USB.DLL does not know.
3. **Transport:** register access goes through usbscan.sys (Win2000/XP, `\\.\Usbscan%d`) or GENEUSB.SYS
   (Win98/ME, `\\.\Geneusb%d`). Both use the same IOCTLs. GENEUSB.SYS has symbols, and it **proves** the
   mapping IOCTL → vendor control transfer: `bmRequestType` 0x40/0xC0, `bRequest` = 0x0C for 1 byte and
   0x04 for more than 1 byte, `wValue` = register, `wIndex` = `uIndex`, `wLength` = length (section 4).
4. **Scope register writes are batched.** Each scope register write is queued as a 2-byte pair
   *(scope address, value)*. Queued pairs are flushed as one vendor write to 0x83 of up to 64 bytes
   (32 pairs per control transfer). **Sample memory is read with bulk transfers**: one EPP-address
   write (0x83, 1 byte), then an 8-byte bulk-setup write to 0x82, then `ReadFile` on the bulk-IN pipe.
   Each bulk setup covers up to 0xF000 (61 440) bytes.
5. **Performance verdict:** the adapter does **not** cripple the official software. Sample data moves in
   bulk bursts of up to 60 KiB and setup writes are batched. The capture time for large memories comes from
   the data volume. A DSO-2904 with 1 M memory reads 6 × 1 MiB = 6 MiB per full capture, and native EPP
   would take as long. Only these paths cost one or more control round trips per byte or per sample:
   status reads, which take 2 control transfers each, and **roll mode** (`softwareCapture`), which takes
   about 16 transfers per 3-byte sample point. Details and tables are in section 9.
6. On Windows NT/2000/XP, out29 **disables raw port I/O**: `inp` is a stub that returns 1 and `outp` does
   nothing. So on those systems the USB adapter is the *only* working interface (section 2.1, CONFIRMED).
7. The same USB layer is used, byte for byte, in OUT.dll (2002 DLL kit), both out29.dll builds (2005 and
   2006), out79.dll, Dso59dll.dll and la2232dll.dll (section 10).

---

## 1. Operation names (shared with `docs/protocol-lpt.md`)

These names describe the logical parallel-port operation that a USB call replaces. They are written so
that the LPT document and an MCU firmware can use the same vocabulary. `base` = LPT base address, for
example 0x378.

| Name | Meaning on a real PC parallel port | DB-25 signals |
|---|---|---|
| `DATA_WR(v)` | `outb(base+0, v)`: SPP data latch | D0–D7 (pins 2–9) |
| `DATA_RD()` | `inb(base+0)` with control bit 5 = 1 (PS/2 / BPP input) | D0–D7 |
| `STATUS_RD()` | `inb(base+1)`: status register (bit 7 is inverted by the PC hardware) | nAck 10, Busy 11, PE 12, Select 13, nError 15 |
| `CTRL_WR(v)` | `outb(base+2, v)`: control register (bits 0, 1, 3 are inverted by the PC) | nStrobe 1, nAutoFd 14, nInit 16, nSelectIn 17 |
| `EPP_ADDR_WR(a)` | EPP address write cycle (`outb(base+3, a)`, or emulated as `DATA_WR(a)` + nSelectIn pulse) | data + nSelectIn/nAStrobe (17), nWrite (1), nWait (11) |
| `EPP_DATA_WR(v)` | EPP data write cycle (`outb(base+4, v)`, or emulated as `DATA_WR(v)` + nAutoFd pulse) | data + nAutoFd/nDStrobe (14), nWrite, nWait |
| `EPP_DATA_RD()` | EPP data read cycle (`inb(base+4)`) | data + nDStrobe, nWait |

In out29's own LPT code (CONFIRMED, `out29 0x10001560`, `0x10001220`): an address cycle is emulated as
`DATA_WR(addr); CTRL_WR(0x0C); CTRL_WR(0x04); CTRL_WR(0x04)`, a pulse on nSelectIn. A data write is
`DATA_WR(v); CTRL_WR(0x06); CTRL_WR(0x04); CTRL_WR(0x04)`, a pulse on nAutoFd. The capture readout in
EPP mode reads `inb(base+4)`, a hardware EPP data read (`out29 0x10003a10`, mode `+0x22 == 1`). So the
scope's bus is EPP-compatible: **nSelectIn = address strobe, nAutoFd = data strobe**. The Genesys bridge
produces exactly these cycles in hardware.

---

## 2. Back-end selection and device open

### 2.1 Platform switch (out29 `FindHardware` 0x1000baa0, CONFIRMED)

`FindHardware(param_1, param_2=hw struct, param_3=state struct, param_4=platform)` stores `param_4` at
`param_2+0x16C`. The VB application passes the Windows platform ID: 2 = `VER_PLATFORM_WIN32_NT`.

| `param_2+0x16C` | Device path pattern | Port I/O function pointers before USB detection |
|---|---|---|
| 2 (NT/2000/XP) | `\\.\Usbscan%d` (string at 0x10010038) | `inp` = 0x10001000 = `mov al,1; ret` (stub), `outp` = 0x10001110 = `ret` (no-op) |
| any other (9x/ME) | `\\.\Geneusb%d` (string at 0x10010028) | `inp` = 0x10001010 (`in al,dx`), `outp` = 0x10001120 (`out dx,al`) |

The bytes at 0x10001000 (`b0 01 c3`) and 0x10001110 (`c3`) were read from the file (CONFIRMED). So on NT,
the later LPT probe (`FindPort` 0x100015f0, which writes 0x55 and 0xAA and expects to read them back)
always fails. **Under NT, only the USB adapter can work.** This matches
`docs/text/archiwum_readme.txt:8-9`: "Windows 98/me (Use Parallel port interface)", "Windows
98/me/2000/xp (Use USB 2.0 Adapter interface)".

### 2.2 Enumeration loop (`out29 0x1000e360`, CONFIRMED)

```
for i in 0 .. 126:                                   // 0x7F iterations
    path = sprintf(nt ? "\\\\.\\Usbscan%d" : "\\\\.\\Geneusb%d", i)
    h = CreateFileA(path, GENERIC_READ|GENERIC_WRITE (0xC0000000),
                    FILE_SHARE_READ|FILE_SHARE_WRITE (3), NULL, OPEN_EXISTING (3), 0, NULL)
    if h != INVALID_HANDLE_VALUE:
        if check_ids(vid, pid): g_hDev (0x100100e8) = h; return TRUE
        CloseHandle(h)
return FALSE
```

The handle is synchronous: flags = 0, not `FILE_FLAG_OVERLAPPED`. It is stored in global 0x100100e8.
`FUN_1000e400` closes it.

### 2.3 VID/PID check (`out29 0x1000e280`, CONFIRMED)

- **NT (usbscan):** if `vid == 0 && pid == 0`, any device is accepted. That case is never used. Otherwise
  the code calls `DeviceIoControl(h, 0x80002018 IOCTL_GET_DEVICE_DESCRIPTOR, in=&buf, 8, out=&buf, 8)`.
  `buf` is usbscan's `DEVICE_DESCRIPTOR {USHORT usVendorId, usProductId, usBcdDevice, usLanguageId}`.
  The device matches if `buf[0] == vid && buf[1] == pid`.
- **9x (GENEUSB):** the code calls `DeviceIoControl(h, 0x80002000 "IOCTL_GET_VERSION", NULL, 0, out=buf, 0x12)`.
  GENEUSB answers this IOCTL with the raw 18-byte USB **device descriptor** (section 5.2). The check
  compares `idVendor` (bytes 8–9) and `idProduct` (bytes 10–11).

The usbscan `IOCTL_GET_VERSION` is *not* used under NT. Under 9x the "version" IOCTL is really "get
device descriptor".

### 2.4 Order of IDs tried (`FindHardware` 0x1000baa0, CONFIRMED)

`05E3:013C`, `05E3:0185`, `05E3:0181`, `05E3:0180`, `05E3:0182`, `05E3:0183`, `05E3:0184`, `05E3:0186`,
`05E3:0187`, `05E3:0188`, `05E3:0189`, `3195:0020`, `0010:0100`. For each ID, the code runs the whole
0..126 open loop (section 2.2). The first match wins. `05E3` is Genesys Logic. `3195:0020` is called "USB2.0 Link" in the INFs.
`0010:0100` is "Clock" / "Usb2.0 Controller" in GENE.INF.

The A&B DLLs add `05E3:2900` ("DSO2900A/B"), and la2232dll adds `05E3:2164` ("LA2132") and
`3195:0021` (section 10).

### 2.5 Adapter presence and scope detection (`FindHardware`, after a successful open, CONFIRMED)

| Step | USB call | LPT-equivalent operation |
|---|---|---|
| 1 | vendor write 0x88, 1 byte `FF` (`0x1000df20`) | `DATA_WR(0xFF)` |
| 2 | vendor read 0x86, 1 byte, twice (`0x1000df60`); the second value must have bit 4 (0x10) set | `STATUS_RD()` ×2; Select (pin 13) = 1 |
| 3 | vendor write 0x88 `00` | `DATA_WR(0x00)` |
| 4 | vendor read 0x86 twice; the second value must have bit 4 clear | `STATUS_RD()`; Select = 0 |
| 5 | on success: `+0x22 = 3` (USB mode), `+0x3EF = 4`, `+0x6A = 0`, fake port numbers 0x3BC..0x3C3 stored in `param_2+0x74..0x90`, `inp := FUN_1000e410`, `outp := FUN_1000e5b0` | — |
| 6 | vendor write **0x8C, wIndex = 0x10**, 1 byte `04` (`0x1000e000`) | none (bridge-internal configuration, UNKNOWN meaning) |
| 7 | vendor read **0x8E**, 1 byte (`0x1000dfc0`): `speed = (b & 0x08) ? 1 : 2`; `+0x3F0 = (speed == 1) ? 3 : 4` | none (bridge-internal) |
| 8 | `FUN_100013c0(0)` with `+0x73 = 0xFF`, then with `+0x73 = 0`: queued pairs `(A8,FF)`, `(A8,00)` | `EPP_ADDR_WR(A8); EPP_DATA_WR(FF)`; then `…(00)` |
| 9 | `inp(0x3BC)`: flushes the queue, then reads the status (section 6.3) | — |

INFERRED for step 7: `+0x3F0` is the interface code shown by the application. The app contains the
strings "1.1 Port be connected" and "2.0 Port be connected" (`reports/app/strings/…dso29xx.exe.u.txt`),
so 0x8E bit 3 = 1 most likely means a full-speed (USB 1.1) link and 3 = "USB 1.1", 4 = "USB 2.0".

INFERRED for steps 1–4: on the scope side, D0–D7 are looped to (or gate) the Select line. This
"wiggle data, watch Select" test detects the instrument through the adapter. If the USB adapter is
found but this test fails, the handle is closed and the code falls back to LPT probing at 0x3BC, 0x378
and 0x278. That probing only works on 9x.

After detection, the model-identification loop runs (`FUN_10001e10` ×7..200, `FUN_10001ec0` ×3,
`FUN_10005670` and others). In USB mode each status read inside these functions costs 2 control
transfers (section 6.3).

---

## 3. usbscan IOCTLs used and the IO_BLOCK globals

IOCTL codes are `CTL_CODE(FILE_DEVICE_USB_SCAN=0x8000, 0x800+n, METHOD_BUFFERED, FILE_ANY_ACCESS)`:

| Code | usbscan name | Used by out29 | Purpose here |
|---|---|---|---|
| 0x80002000 | IOCTL_GET_VERSION | 9x only (GENEUSB) | returns the device descriptor (GENEUSB semantics) |
| 0x8000200C | IOCTL_READ_REGISTERS | `0x1000e060` | vendor control IN |
| 0x80002010 | IOCTL_WRITE_REGISTERS | `0x1000e0b0`, `0x1000e100` | vendor control OUT |
| 0x80002018 | IOCTL_GET_DEVICE_DESCRIPTOR | NT only | VID/PID check |
| `ReadFile` | — | `0x1000e1a0` | bulk IN |
| `WriteFile` | — | not used by out29 (used by Dso59dll, la2232dll, EPP2USB) | bulk OUT |

### 3.1 IO_BLOCK and the globals at 0x100100D8 (CONFIRMED layout, usbscan.h names)

```c
typedef struct _IO_BLOCK {          // 16 bytes, passed as the IOCTL input buffer
    unsigned uOffset;   // +0  0x100100D8  register (wValue)    – always masked to 8 bits by the DLL
    unsigned uLength;   // +4  0x100100DC  byte count (wLength) – masked to 8 bits (max 255; DLL uses <= 64)
    PUCHAR   pbyData;   // +8  0x100100E0  user buffer (write source / read destination)
    unsigned uIndex;    // +12 0x100100E4  wIndex
} IO_BLOCK;
// 0x100100E8 = HANDLE of the opened device
```

| Function | Fields written | DeviceIoControl call |
|---|---|---|
| `rd(reg,len,buf)` 0x1000e060 | uOffset=reg&FF, uLength=len&FF, pbyData=buf (**uIndex left unchanged**) | `(h, 0x8000200C, &IO_BLOCK, 16, buf, uLength, &ret, NULL)` |
| `wr(reg,len,buf)` 0x1000e0b0 | same (uIndex unchanged) | `(h, 0x80002010, &IO_BLOCK, 16, NULL, 0, &ret, NULL)` |
| `wr_idx(reg,idx,len,buf)` 0x1000e100 | also uIndex=idx&FF | same as `wr` |

The global block starts as all zeros (bytes at 0x100100D8.. in `.data` read as 0, CONFIRMED). The only
call that sets uIndex is `FUN_1000e000(0x10, 4)` during FindHardware, step 6. Because nothing resets it,
**every control transfer after FindHardware carries wIndex = 0x0010** (CONFIRMED from code flow; the
bridge presumably ignores wIndex except for 0x8C, INFERRED). The return value of `DeviceIoControl` is
the success flag.

---

## 4. What the driver puts on the wire

### 4.1 Proven from GENEUSB.SYS (Win98 driver, symbols present, CONFIRMED)

`_GeneusbReadRegisters_12` (0x10624) and `_GeneusbWriteRegisters_8` (0x106AA) each build a
`_URB_CONTROL_VENDOR_OR_CLASS_REQUEST`:

| URB field (offset) | READ_REGISTERS | WRITE_REGISTERS |
|---|---|---|
| Hdr.Length (0) | 0x50 | 0x50 |
| Hdr.Function (2) | 0x17 `URB_FUNCTION_VENDOR_DEVICE` | 0x17 |
| TransferFlags (0x14) | 1 `USBD_TRANSFER_DIRECTION_IN` | 0 (OUT) |
| TransferBufferLength (0x18) | IO_BLOCK.uLength | IO_BLOCK.uLength |
| TransferBuffer (0x1C) | IRP system buffer (INFERRED: Ghidra lost the register argument) | pool copy of `uLength` bytes from **IO_BLOCK.pbyData** |
| RequestTypeReservedBits (0x48) | 0xC0 | 0x40 |
| Request (0x49) | `uLength < 2 ? 0x0C : 0x04` | `uLength < 2 ? 0x0C : 0x04` |
| Value (0x4A) | (USHORT)IO_BLOCK.uOffset | (USHORT)IO_BLOCK.uOffset |
| Index (0x4C) | (USHORT)IO_BLOCK.uIndex (+12) | (USHORT)IO_BLOCK.uIndex |

The resulting USB SETUP packets are:

```
READ  : bmRequestType=0xC0  bRequest=(len>1?0x04:0x0C)  wValue=reg  wIndex=uIndex  wLength=len
WRITE : bmRequestType=0x40  bRequest=(len>1?0x04:0x0C)  wValue=reg  wIndex=uIndex  wLength=len  + len data bytes
```

### 4.2 usbscan.sys (Win2000/XP)

INFERRED: usbscan.sys builds the same request. This is the documented behaviour of usbscan's
READ/WRITE_REGISTERS, and GENEUSB is a clone that exists only so that the same DLL works on 9x.
Independent support: the SANE `canon630u` backend drives a Genesys GL640 bridge with exactly
`bmRequestType 0x40/0xC0, bRequest = size>1 ? 0x04 : 0x0C, wValue = register` (from memory of that
source, INFERRED).

### 4.3 Bulk

GENEUSB `_ScannerReadWrite_8` (0x1042C, CONFIRMED):

- `IRP_MJ_READ` uses the **first bulk pipe with direction IN**: `_GetIndexFromPipeType(type=2, 0x80)`.
- `IRP_MJ_WRITE` uses the first bulk OUT pipe.
- Each request is split into URBs of the pipe's MaximumTransferSize, built as
  `URB_FUNCTION_BULK_OR_INTERRUPT_TRANSFER` (0x09). Flags are 3 (IN | SHORT_OK) for reads and 2
  (SHORT_OK) for writes.
- `_GeneusbSelectInterface_8` sets MaximumTransferSize = **0x10000** (64 KiB) for every bulk pipe, so a
  0xF000 read is a single URB.

The endpoint addresses are **UNKNOWN**: there is no descriptor dump in the package. INFERRED: one bulk-IN
and one bulk-OUT endpoint, usually 0x81/0x02 on these Genesys parts. usbscan also uses the first bulk-IN
pipe for `ReadFile` (INFERRED from its documented behaviour). On the wire, a 0xF000 `ReadFile` is 120
packets of 512 B at high speed, or 960 packets of 64 B at full speed.

---

## 5. The Genesys driver stack

### 5.1 INF files: which driver binds where (CONFIRMED)

| File | OS | Driver | Device class | IDs (VID:PID) |
|---|---|---|---|---|
| `dso29xxb*/usb_WIN98/GENE.INF` (2 variants) | 98/ME | `geneusb.sys` (`NTMPDriver`) | `Logic_Analyzer/DSO` | 05E3:013C, 0180–0189; 0010:0100 ("Clock"); the 2007 copy also has 3195:0020 |
| `*/usb_win2000_xp/Gene.inf` (2 variants) | 2000/XP | `usbscan.sys` (STI, `Include=sti.inf`) | `Image`, `SubClass=StillImage` | 05E3:013C, 0181–0189, 0010:0100; the 2007 copy also has 3195:0020 |
| `WIN_VISTA/Gene_x64.inf` | Vista x64 | usbscan.sys | Image | 05E3:2164, 0100, 0181–0185, 013C, 2500, 3200, 5000; 3195:0020–0024 |
| `dso29xxa_b/Gene_me.inf` | ME | geneusb.sys | Image | as Gene_x64 plus 05E3:2900 |
| `dso29xxa_b/Gene_xp.inf` = `Gene_Vista(x86)32bit.inf` (identical sha256) | XP/Vista x86 | usbscan.sys | Image | as Gene_me |
| `dso29xxa_b/Gene_Vista(x64)64bit.inf` | Vista x64 | usbscan.sys | Image | as Gene_me |

Device names from the INF strings:

| ID | Name |
|---|---|
| 2164 | LA2132 |
| 2900 | DSO2900A/B |
| 2500 | DSO25216A |
| 3200 | PG32x00 |
| 5000 | DSO50x12 |
| 3195:0020 | USB2.0 Link (the DSO-29xx adapter, INFERRED) |
| 3195:0021 | PG32200K |
| 3195:0022 | PG32200M |
| 3195:0023 | PG32400K |
| 3195:0024 | PG32400M |
| 0181… | USB2.0 Device / Usb2.0 Win98/ME |

The newer INFs bind 3195:00xx but key their string names as `USB\VID_05E3&PID_00xx` (cosmetic bug).
The DSO-29xx B software only looks for 3195:**0020** of the 3195 range.

### 5.2 GENEUSB.SYS

All five copies of GENEUSB.SYS are identical: sha256 `38480891…96ad`, 10 624 bytes, dated 1999-03-24.
REA decompile is in `reports/usb/GENEUSB.SYS_c/`, all functions concatenated in
`evidence_GENEUSB.SYS_all.c`.

- The driver is a WDM driver built from the Intel 82930 DDK sample: the power code keeps the
  `_I82930_*` names. It has no scope- or chip-specific logic and no EPP-burst commands.
- `DriverEntry` (0x10314) registers Create/Close, DeviceIoControl `_ScannerIOCTL_8`, Read/Write
  `_ScannerReadWrite_8`, PnP and Power handlers.
- `_GeneusbPnpAddDevice_8` (0x10CC6) creates `\Device\Geneusb<c>` and the symbolic link
  `\DosDevices\Geneusb<c>`, where `c = '0' + i` for i = 0..31. Note: from i = 10 on the character is
  `:`, `;` and so on, so the DLL's `\\.\Geneusb%d` can only reach the first 10 devices (CONFIRMED,
  harmless).
- `_RegistryInfo_8` writes the STI-style `CreateFileName` value.
- `_GeneusbStartDevice_4` reads the device descriptor (18 bytes, kept in the device extension at
  +0x60), reads the configuration, and selects the first interface with bulk
  MaximumTransferSize = 64 KiB.
- `_ScannerIOCTL_8` (0x10380) handles exactly three codes:
  - `0x80002000`: copies the stored **device descriptor** to the output buffer. The output length must
    be at least 13; 18 bytes are always copied, which is a small overflow bug if the buffer is 13–17
    bytes.
  - `0x8000200C`: READ_REGISTERS (section 4.1). Information = uLength.
  - `0x80002010`: WRITE_REGISTERS (section 4.1). Information = uLength.

  Any other code is completed with an undefined status. GET_DEVICE_DESCRIPTOR (0x80002018) is **not**
  supported, which is why out29 uses 0x80002000 on 9x.

### 5.3 EPP2USB.DLL (Win98 user-mode layer)

All copies are identical: sha256 `0d3d74ee…`, version string "Genesys Logic Scanner Controller DLL".
It opens `\\.\Geneusb%d` only, so it is 9x-only.

**No DSO software loads it.** None of dso29xx.exe, out29.dll, out79.dll, Dso59dll.dll or la2232dll.dll
references it; the vendor DLLs contain their own copy of this code. It is a leftover from the Genesys
SDK, but its export names document the bridge registers (CONFIRMED, `evidence_EPP2USB_exports.c`):

| Export | Register (wValue) | Direction / length |
|---|---|---|
| `GLWriteEPPAddressPort(b)` | **0x83** | write 1 |
| `GLReadEPPDataPort()` | **0x84** | read 1 |
| `GLWriteEPPDataPort(b)` | **0x85** | write 1 |
| `GLReadSPPStatusPort()` | **0x86** | read 1 |
| `ReadTimer()` | 0x86 | read **4** (a different meaning for a 4-byte read) |
| `GLWriteSPPControlPort(b)` | **0x87** | write 1; the value is cached in the DLL because 0x87 cannot be read back |
| `GLReadSPPControlPort()` | — | returns the cached value |
| `StopImage()` | 0x87 | write 1 (uninitialised byte) |
| `GLWriteSPPDataPort(b)` | **0x88** | write 1 |
| `WriteAFE(a,v)` | 0x88 | write **2** (an address/value pair for a scanner AFE) |
| `GLGpioOE(b)` / `GLGpioRead()` / `GLGpioWrite(b)` | 0x89 / 0x8A / 0x8B | 1 |
| `OpenScanner()` | 0x8B | write 1 |
| `UsbMotorControl(a,b,c,d)` | 0x89 | write 6 |
| `UsbReadScanner(buf,n,p)` | 0x82 + `ReadFile` | setup `{00,00,p,00,len32}`, chunks of 0xF000 |
| `UsbWriteScanner(buf,n,p)` | 0x82 + `WriteFile` | setup `{01,00,p,00,len32}` |
| `UsbWriteScannerFw(buf,n)` | 0x82 + `WriteFile` | setup `{01,01,00,00,len32}` |
| `UsbWriteScannerAD(buf,n)` | 0x82 + `WriteFile` | setup `{01,0x11,00,00,len32}` |
| `UsbReadScannerFast(buf,n,p)` | 0x82 + `ReadFile` | setup `{00,04,p,00, 0xF000 (u16), count (u16)}`: a *single* setup for n/0xF000 blocks, then the remainder with mode 0 |
| `UsbReadScannerLines` / `PIE…` / `Plustek…` / `FeiyaReadSector` | 0x82 + `ReadFile` | setup `{00,0x0C,p,00, linelen (u16), lines (u16)}`; the read length adds +0/+0x0B/+0x0D/+8 trailer bytes |
| `FeiyaWriteSector` | 0x82 + `WriteFile` | setup `{01,0x0C,p,00,u16,u16}` |
| `SetKyeParm` / `SetTamaParm` | 0x82 | setup with byte0 = 4 / 8 (scanner parameters) |

**Bulk setup block (8 bytes, written to 0x82)**, decoded from these callers:

| Byte | Meaning |
|---|---|
| 0 | direction/command: 0 = bulk read (parallel → USB), 1 = bulk write (USB → parallel), 4/8 = parameter blocks |
| 1 | mode: 0 = plain count, 1 = firmware, 4 = "fast" (block size × count), 0x0C = lines, 0x11 = AD |
| 2 | argument `p` (scanner-specific; out29 always sends 0) |
| 3 | 0 |
| 4–7 | little-endian u32 byte count, or two u16 values in modes 4/0x0C |

The chip family is **INFERRED** to be the Genesys **GL640USB** register family; the USB 2.0 part is
probably GL641USB. Evidence: the register numbers 0x82–0x8B match the GL640 map used by SANE's
`canon630u` backend, and the PIDs (05E3:018x, "Usb2.0") match. The 0x8C/0x8E registers used by the
DSO DLLs are an extension not present in EPP2USB.DLL. The PID or VID alone does not identify the chip
(3195 is a Clock-Link-assigned VID, INFERRED). UNKNOWN: exact part number and EPP cycle timing.

---

## 6. out29 USB register layer: every call site mapped to LPT operations

### 6.1 Thin wrappers (CONFIRMED)

| out29 fn | USB transaction | LPT-level operation |
|---|---|---|
| `0x1000df20(v)` | W 0x88 len 1 = v | `DATA_WR(v)` |
| `0x1000df40(a)` | W 0x83 len 1 = a | `EPP_ADDR_WR(a)` |
| `0x1000df60()` | R 0x86 len 1 | `STATUS_RD()` (raw bridge status byte) |
| `0x1000df90()` | R 0x84 len 1 | `EPP_DATA_RD()` |
| `0x1000dfc0(&s)` | R 0x8E len 1; `s = 2 - ((b&8)!=0)` | bridge link-speed query (no LPT equivalent) |
| `0x1000e000(idx,v)` | W 0x8C wIndex=idx len 1 = v (only call: idx=0x10, v=4) | bridge configuration (no LPT equivalent) |
| `0x1000e030(buf,n)` | W 0x83 len min(n,64) = buf | **n/2 × (`EPP_ADDR_WR(buf[2k])`; `EPP_DATA_WR(buf[2k+1])`)** (INFERRED, see 6.2) |
| `0x1000e160 / 0x1000e1a0(buf,n)` | per chunk: W 0x82 len 8 `{00,00,00,00,len32}`, then `ReadFile(h, buf, len)` | **len × `EPP_DATA_RD()`** at the current EPP address (INFERRED) |

SPP control (0x87) and EPP data write (0x85) are **never used** by out29.

### 6.2 Queued register writes: the "pair" stream

In USB mode the `outp` function pointer `DAT_100101b8` is `FUN_1000e5b0(port, value)` (CONFIRMED):

```
if (port >> 8) != 0: port = 0xFF          // fake LPT ports 0x3BC..0x3C3 all become 0xFF
queue[n++] = (u8)port; queue[n++] = value  // queue at 0x100101BC, u16 count at 0x1002885C
```

The queue buffer is 0x1002885C − 0x100101BC = 100 000 bytes (50 000 pairs). Nothing is sent at this
point. The queue is flushed by `FUN_1000e600`, by `FUN_1000e410` (inp) and by `FUN_1000e4f0` (bulk
read). Flushing sends the queue as consecutive **W 0x83** transfers of 64 bytes, then the remainder
(`0x1000e030`). With a 64-byte payload `bRequest` = 0x04. So **32 scope register writes travel in one
control transfer.**

The scope-level register helpers all branch on `+0x22 == 3` (USB) (CONFIRMED). The unit is
u = 0..3 = A..D.

| out29 fn | Scope register | USB mode | LPT mode (same function) |
|---|---|---|---|
| `0x10001560(a)` | (address only) | pair `(a, 00)` | `EPP_ADDR_WR(a)` (emulated: `DATA_WR(a)`, `CTRL_WR 0C,04,04`) |
| `0x10001220(u)` | 0xAA/0xBA/0xCA/0xDA ← `st[0x6B+u]` | pair `(xA, v)` | addr cycle + `DATA_WR(v)`, `CTRL_WR 06,04,04` |
| `0x100012f0(u)` | 0xA7/B7/C7/D7 ← `st[0x6F+u]` | pair | same pattern |
| `0x100013c0(u)` | 0xA8/B8/C8/D8 ← `st[0x73+u]` | pair | same pattern |
| `0x10001490(u)` | 0xA9/B9/C9/D9 ← `st[0x77+u]` | pair | same pattern |
| `0x10005ef0` (timebase) | serial words to 0xA7 | pairs `(A7, 6C)`, `(A7, lo)`, `(A7, hi)`, `(A7, 6E)`, `(A7, x)` | bit-banged `DATA_WR` + `CTRL_WR 04/05` strobes |
| `PowerOn` 0x100010e0 / `PowerOff` 0x10002040 | LPT control bit 2 (nInit) | pair **`(FF, ctrl)`** (fake port 0x3BE has a high byte) | `CTRL_WR(ctrl | 4)` / `CTRL_WR(ctrl & ~4)` |
| `0x10005670` loops | data port ← 0 | pair `(FF, 00)` | `DATA_WR(0)` |

INFERRED semantics of a pair: one `EPP_ADDR_WR(addr)` followed by one `EPP_DATA_WR(value)`. This is
what the same function does on LPT. The Genesys API also uses 2-byte writes as address/value pairs for
`WriteAFE`. Caveats:

- Address-only operations become a pair with a dummy data byte 0. On the real bus that writes 0 to the
  addressed register. The registers addressed this way are 0xA6..0xD6 (status/data read registers), so
  the write is presumably harmless (INFERRED).
- **CTRL_WR cannot be expressed in USB mode.** `PowerOn`/`PowerOff` emit the pair `(FF, ctrl)`, an EPP
  write to address 0xFF. INFERRED: either the adapter keeps nInit at a fixed level, or the scope decodes
  address 0xFF. **Open question** for the MCU: drive nInit the way the LPT document says.

### 6.3 Reads (`inp` = `FUN_1000e410(port)`, CONFIRMED)

```
reg = (port in {A6,B6,C6,D6}) ? port : 0xA6       // fake port 0x3BC/0x3BD/... -> 0xA6
queue pair (reg, 00); flush queue (W 0x83, 1+ transfers)
return R 0x84 (1 byte) ^ 0xC0
```

So every status/byte read costs **at least 2 control transfers**: the flush with the address pair, then
the EPP data read. The result has **bits 7 and 6 inverted**. The reason is UNKNOWN; candidates are a
bridge or adapter inversion, or an emulation of the PC's inverted Busy bit.

Linked difference: `GetTrigStat` (0x1000a010) in USB mode first clears bit 0 of register 0xA9. It then
tests bit **0x40** instead of 0x80 for "capture finished". The LPT path leaves 0xA9.0 = 1 and tests
0x80. Both paths then test 0x80 for the next state.

**For an MCU on the DB-25, follow the LPT semantics.** The ^0xC0 and the 0x40/0x80 switch are
adapter-specific.

### 6.4 Bulk block read (`FUN_1000e4f0(addr, n, buf)`, CONFIRMED)

1. Flush the pair queue (0..k × W 0x83, 64 bytes each).
2. `EPP_ADDR_WR(a)` as W 0x83 len 1, with `a` ∈ {A6,B6,C6,D6} (default A6).
3. `FUN_1000e160(buf, n, 0)`: set up an 8-byte block `{00,00,00,00, n_lo…n_hi}`. The stack layout was
   verified in the disassembly at 0x1000e160–0x1000e188 (`asm_out29_0x1000e160.txt`): bytes 0, 1 and 3
   = 0, byte 2 = argument (0), dword at +4 = length.
4. `FUN_1000e1a0`: while `n > 0xF000`: write the setup with len = 0xF000, then `ReadFile(h, buf, 0xF000)`,
   then `buf += 0xF000`, `n -= 0xF000`. Finally write the setup with len = n, then `ReadFile(h, buf, n)`.
   `ReadFile` is synchronous (an OVERLAPPED struct with offset 0 is passed, but the handle is not
   overlapped). There is no timeout handling: a failed `ReadFile` aborts and the result is ignored by
   the callers.

The DLL never uses the Genesys "fast" mode (byte1 = 4), which would need only one setup for all blocks.
Every 60 KiB block costs one extra control transfer.

On the DB-25, INFERRED: the bridge performs `n` EPP data-read cycles at the address set in step 2. The
scope's memory address auto-increments per read. This is the USB form of the LPT loop
`for i: buf[i] = inb(base+4)` in `0x10003a10`.

---

## 7. Capture readout over USB (out29, CONFIRMED)

Call chain: `GetTrigStat` (0x1000a010) on "capture done", or `EndCapture` (0x10008c80) →
`FUN_10004fd0(model, …)` → `FUN_10003240(unit u)` for each unit present → `FUN_10003690` (analog
channels) and `FUN_10003a10` (one memory read).

### 7.1 Units read per model (`FUN_10004fd0`)

Model codes are written to `st+0xB0` by FindHardware:

| Unit (EPP read address) | Read when model ∈ | Buffers (`param_7` = pointer table) |
|---|---|---|
| 0 = A (0xA6) | 0x1B,0x1C,0x1D,0x1E,0x1F,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2A,0x2B | ch `tbl[st+0x9D]`, ch `tbl[st+0x9E]`, logic `tbl+0x90` (buflogic0) |
| 1 = B (0xB6) | 0x1D,0x1E,0x1F,0x23,0x24,0x25,0x27,0x28,0x29,0x2B | ch `tbl[st+0x9F]`, `tbl[st+0xA0]`, logic `tbl+0x94` (**buflogic1**) |
| 2 = C (0xC6) | 0x1E,0x1F,0x24,0x25,0x28,0x29 | `tbl[st+0xA1]`, `tbl[st+0xA2]`, logic `tbl+0x98` |
| 3 = D (0xD6) | 0x1F,0x25,0x29 | `tbl[st+0xA3]`, `tbl[st+0xA4]`, logic `tbl+0x9C` |

The **DSO-2904** (owner's unit) is model 0x1D (29, 256K), 0x23 (35, 1M) or 0x27 (39, 512K). It reads
**units A and B**, i.e. 4 analog channels (A1/A2 on unit A, A3/A4 on unit B) and 2 logic pods (D0–D7 =
buflogic0, D8–D15 = buflogic1). The channel-to-unit naming is INFERRED from the buffer order; the `app`
and `lpt` documents own the semantics.

Preamble, before the units are read: pairs for 0xA9..0xD9 and 0xAA..0xDA and 0xA8..0xD8 (memory/bus
mode bits). They are queued and go out with the first bulk read's flush. LPT mode additionally does
`CTRL_WR 07, 06`, which USB skips.

### 7.2 Per unit (`FUN_10003240`, u = unit)

All steps below are queued pair writes unless marked otherwise.

1. 0xxA ← `st[0x6B+u] & 0x3E`; 0xx9 ← bit 0 cleared; 0xA9 ← bit 0 cleared.
2. **Analog channel 1** (`FUN_10003690(…,'\0')`): 0xx8 ← `(v & 0xFC) | 0x0C`, then
   `FUN_10003a10(half 0)`. Then 0xx8 ← `(v & 0xF6) | 6`, then `FUN_10003a10(half 1)`.
3. 0xx9 bit 0 set; 0xxA ← `(v & 0x3F) | 0x40`; 0xx9 bit 0 cleared.
4. **Analog channel 2**: the same two halves.
5. 0xx9 bit 0 set; 0xx8 ← `(v & 0xFD) | 0x0C`; 0xxA |= 0xC0; 0xx9 bit 0 cleared.
6. **Logic pod**, half 0: `FUN_10003a10(…, '\x02' raw)`.
7. 0xx8 ← `(v & 0xF7) | 6`.
8. Logic pod, half 1. This is skipped for models 0x2A/0x2B.
9. 0xx9 bit 0 set.

### 7.3 One memory read (`FUN_10003a10`)

```
depth   = bucket(requested_len): <=0x400 -> 0x400; <=0x2000 -> 0x2000;
          <=0x20000 -> 0x20000 (0x10000 for models 0x2A/0x2B); <=0x40000 -> 0x40000;
          <=0x80000 -> 0x80000; else 0x100000
stride  = (model in {0x2A,0x2B}) ? 1 : 2
skip    = (st+0x67==1 && st+0x41==0) ? hw+0x1B8 : 0       // pre-trigger offset
USB:    bulk_read(addr = 0xA6+0x10*u, n = depth/stride, staging = st+0x50DC00)
        for k in 0..n-1: j = skip + start + k*stride; if j >= 0:
            out[j] = raw ? staging[k] : LUT[st + lutofs][staging[k]]
```

So each half reads `depth/2` bytes in **one** `FUN_1000e4f0` call. The two halves are interleaved into
the output buffer at stride 2 (even and odd samples, from two interleaved ADC memories, INFERRED). The
start offset `start` comes from `FUN_10003690` / `FUN_10003240`. It is shared by USB and EPP (`+0x22` ≠ 0)
and **differs for BPP** (`+0x22 == 0`):

`r` = the rate index passed down from GetTrigStat; INFERRED to be the timebase index, the same value
that `0x10005ef0` switches on.

Analog start offsets (`FUN_10003690`). Each rule overrides the one above it:

| Condition | Half 0 start | Half 1 start |
|---|---|---|
| default | 0 | 1 |
| r ∈ 0x0B..0x0F | 3 | 2 |
| `st+0xAD == 2` | 1 (BPP: 0) | 0 (BPP: 1) |
| r ∈ {0x24, 0x25} | 3 (BPP: 2) | 2 (BPP: 3) |

Logic start offsets (`FUN_10003240`) are `A + B`.

A is the same for both halves:

| Condition | A |
|---|---|
| r ≤ 0x0A | 4 |
| otherwise (including r ∈ 0x0B..0x0F, 0x24, 0x25) | 5 |

B for half 0:

| Condition (later rules override earlier ones) | B |
|---|---|
| default | 3 |
| r ∈ {0x24, 0x25, 0x0B..0x0F} | 4 |
| `st+0xAD == 2` | 3 |

B for half 1:

| Condition (later rules override earlier ones) | B |
|---|---|
| default | 4 |
| r ∈ {0x24, 0x25, 0x0B..0x0F} | 3 |
| `st+0xAD == 2` | 4 (BPP: 6) |

Example: for r ≤ 0x0A the logic halves start at 7 and 8; for r = 0x0B..0x0F they start at 9 and 8.
These rules are CONFIRMED from the code. For a re-implementation they matter: **use the USB/EPP values,
not the BPP ones.**

Analog bytes go through the LUT at `st + lutofs`. Each LUT is 256 bytes and the offset is chosen by unit,
channel and half: 0x400, 0x500 for unit A ch1 halves 0/1; 0x600/0x700 for A ch2; 0x800..0xB00 for unit
B; 0xC00..0xF00 for C; 0x1000..0x1300 for D. The result index is `hw + idx*4`, with
`idx = 0x80,0x81,0x83,0x84,0x86,…,0x96`. Logic bytes are copied raw. In calibration mode (`st+0x41 == 1`)
the bytes are summed instead (offset averages); in USB mode the last `0x14/stride` bytes are excluded.

### 7.4 USB transactions per memory read

- `flush` (≥ 1 W 0x83; pairs are always pending)
- 1 × W 0x83 (EPP address)
- `ceil((depth/2)/0xF000)` × (W 0x82 + `ReadFile`)

---

## 8. Other USB-relevant paths (CONFIRMED)

- **Arming / capture setup** (`capture` 0x10008830 → `FUN_100079a0`, `FUN_10004300`, `FUN_10003160`,
  `FUN_10005ef0`): only queued pairs. Explicit flushes (`FUN_1000e600`) happen at 2 + 4 + 1 places.
  There are **no `inp` calls** in these functions, so arming costs a handful of control transfers.
  `FUN_10003160` waits 50 ms (`FUN_10001130(0x32)`, a GetTickCount busy loop) after changing the
  offset DACs, on both LPT and USB.
- **`ForceTrigger`** (0x1000ba80): a single queued pair. In USB mode it is not sent until the next
  flush, normally the next `GetTrigStat` status read.
- **`GetTrigStat` poll** (one call per application timer tick, and not before `hw+4` ms): 3 pairs plus
  `inp` = **2 control transfers** while waiting. When done: +1 pair, +`inp` = 2 more, then the readout.
- **Roll mode** (`softwareCapture` 0x10008e70). For each sample point, after waiting the per-timebase
  interval:
  - `FUN_1000e4f0(0xA6, 10, tmp)`: 10 dummy reads = flush + addr + setup + bulk = 4 transfers.
  - Then 3 × (pair; `FUN_1000e4f0(0xA6, 1, &buf[i])`) = 3 × 4 transfers.

  That is **≈ 16 USB transactions for 3 bytes**. On LPT the same is ~20 port I/O instructions (≈ 20–40 µs).
- **Model/memory detection** (`FUN_10001ec0`): per unit, up to 4 × 2 `inp`, i.e. up to 64 control
  transfers. `FUN_10001e10` runs ≥ 7 times, each with one `inp`.

---

## 9. Performance analysis

### 9.1 What the adapter does well (CONFIRMED mechanisms)

- **Sample data:** bulk bursts. One EPP address write, then one 8-byte setup per 61 440 bytes, then the
  bridge streams EPP data reads into bulk IN. There is **no per-byte control transfer** in the normal
  readout. A full 1 M channel half (512 KiB) is 9 setups + 9 `ReadFile`s.
- **Register setup:** batched 32 writes per control transfer, and only flushed when the software needs
  a read or a bulk transfer.

### 9.2 What costs round trips

- Every scope status read takes 2 synchronous control transfers.
- Roll mode takes ≈ 16 transfers per sample point.
- The DLL re-issues the bulk setup per 0xF000 chunk instead of using the bridge's "fast" mode. That is
  one wasted control transfer per 60 KiB, which is small.

### 9.3 Round trips and time per full capture readout, DSO-2904

Assumptions: 2 units, all 4 analog channels and both logic pods enabled, so 12 memory reads of depth/2
each. Arm and poll are lumped as about 8 control transfers. The table comes from
`reports/usb/perf_model.py`.

Timing assumptions (INFERRED, typical Windows/USB figures):

- **USB 1.1 full speed:** one synchronous control transfer ≈ 1 ms (1 ms frame; 1–3 ms in practice);
  bulk ≈ 0.8–1.0 MB/s (theoretical 1.216 MB/s).
- **USB 2.0 high speed:** control ≈ 0.125–0.5 ms (125 µs microframes plus driver overhead); bulk is
  limited by the bridge's EPP read rate, which is **UNKNOWN**, assumed 0.5–2 MB/s (0.5–2 µs per EPP
  cycle).
- **Native EPP:** 1–2 µs per `inb(base+4)`, so 0.5–1 MB/s.
- **Native BPP:** `inb` + `outb` strobe per byte, 0.25–0.5 MB/s.

| depth | bytes / read | 0xF000 chunks / read | control xfers | bulk `ReadFile`s | total bytes | USB 1.1 FS | USB 2.0 HS | native EPP | native BPP |
|---|---|---|---|---|---|---|---|---|---|
| 1K | 512 | 1 | 44 | 12 | 6 144 | 50–144 ms | 9–34 ms | 6–12 ms | 12–25 ms |
| 8K | 4 096 | 1 | 44 | 12 | 49 152 | 93–230 ms | 30–120 ms | 49–98 ms | 98–197 ms |
| 128K | 65 536 | 2 | 56 | 24 | 786 432 | 0.84–1.7 s | 0.40–1.6 s | 0.79–1.6 s | 1.6–3.1 s |
| 256K | 131 072 | 3 | 68 | 36 | 1 572 864 | 1.6–3.4 s | 0.8–3.2 s | 1.6–3.1 s | 3.1–6.3 s |
| 512K | 262 144 | 5 | 92 | 60 | 3 145 728 | 3.2–6.6 s | 1.6–6.3 s | 3.1–6.3 s | 6.3–12.6 s |
| 1M | 524 288 | 9 | 140 | 108 | 6 291 456 | 6.4–13 s | 3.2–12.7 s | 6.3–12.6 s | 12.6–25 s |

Notes:

- With only channel A1 enabled, divide the byte counts by 6. The readout only touches enabled channels
  (`FUN_10003a10` checks the enable flags in `param_9`).
- The 1K/8K rows are dominated by control transfers on USB 1.1: about 44 ms of round trips for 6–48 KiB
  of data. On USB 2.0 they are not.

### 9.4 Verdict

**The official software is not crippled by the USB adapter.**

- Sample data moves in bulk bursts, and register traffic is batched. Over USB 2.0 the readout should be
  as fast as a good EPP port, and is limited by the bridge's EPP cycle on the DB-25 side.
- Over USB 1.1 the data phase caps at about 1 MB/s, about the same as native EPP. The fixed cost of
  ≈ 44 control transfers makes small-memory refresh slower: about 50 ms instead of about 10 ms, which
  limits the screen update rate at 1K/8K to roughly 10–20 captures/s on USB 1.1.
- The real cost of big memories is the volume the software chooses to read. It always reads the whole
  depth bucket for every enabled channel and pod, which is 6 MiB per 1M capture on a 2904. That is
  seconds on *any* of these links.
- The two places where USB is clearly worse than a native port are the per-read status poll (2 round
  trips) and **roll mode**, at ≈ 16 round trips per point, which is ~2–8 ms per point on HS and ~16–48 ms
  on FS. Roll mode is only used at slow timebases, so this rarely limits anything.

### 9.5 Consequences for the STM32 replacement

INFERRED design advice:

- An STM32F103 has only USB **full speed**. The data phase is then limited to about 1 MB/s, like the
  USB 1.1 column, so a 1M DSO-2904 capture with everything enabled takes at least ~6 s.
- Keep the vendor's structure: batch register writes into one transfer, and stream memory reads as
  bulk IN with the EPP read loop in the MCU.
- Put status polling and "wait for trigger" in the MCU firmware rather than in round trips.
- Read only the channels and depth that are actually needed. That is the biggest lever.
- The EPP side can be bit-banged on GPIO well above 1 MB/s, so USB FS will be the bottleneck, not the
  DB-25.

---

## 10. out79.dll, Dso59dll.dll, la2232dll.dll (A&B package `input/dso29xxa_b/dso79xx_cab/`)

These DLLs contain the same USB code. Decompiles are in `reports/usb/<dll>_c/`.

| DLL | Role (from the dso79xx.exe import strings, `reports/app/strings/…dso79xx.exe.a.txt:1461-1558`) | USB layer |
|---|---|---|
| **out79.dll** (2009-02-23, internal name `out69.dll`) | The A&B app imports **only display helpers** from it: `buffer2display`, `statedraw`, `TestFreq`, `TestJitter`, `vc_save/loaddata`, `Filter`, `SetPixeltest`, `linedraw(logic)`, `Drawzoom`, `SearchVdata`, `DrawLa`, `GetVbarData`. Its `FindHardware`/`capture`/`GetTrigStat` exports are dead code in that app. | Same IOCTL wrappers (0x1000c1a0/c1f0/c240), enumeration (0x1000c380), ID check (0x1000c2a0), pair queue (0x1000c510), flush (0x1000c560), inp (0x1000c430 with ^0xC0), 0x8C/0x8E. **No bulk read at all**: there is no `ReadFile` import use, no 0x82 setup and no `softwareCapture`. Its `GetTrigStat` (0x10007540) never calls a memory readout. It is a stripped variant. |
| **Dso59dll.dll** (2009-05-19) | **The A&B hardware DLL**: `FindHardware1`, `GetTrigStat1_59`, `capture1`, `EndCapture11`, `ForceTrigger1`, `forcecomplete1`, `PowerOff1`, `changeto8la`, `softwareget`; exports also include `DsoDetect`, `SelectDso`, `SetDSOMuxMode`, `MemTest`, `cal_dac` and others. | Same layer (0x10010350/103c0/10430/10500/10620/10740/10860, pairs at 0x100470A8, inp 0x10010950, bulk read 0x10010a70 = the out29 `e4f0` twin), **plus** bulk *write* (`WriteFile`, 0x10010620; setups `{01,00/01/0x11,…}`) and a lines-mode read (0x100100d0, `{00,0C,p,0,u16,u16}`, no callers). The OS switch uses magic values 0x5A5B → GENEUSB, 0x5A5C → usbscan at `hw+0x3E0`. The ID list is the out29 list with **05E3:2900** inserted second. The DLL also contains native LPT code: nibble and EPP readers 0x10010ef0/10fd0/110c0, with `in`/`out` on 0x2B1 and others. |
| **la2232dll.dll** (2009-04-16, internal name `la21dll.dll`) | Logic analyzer LA-2132/LA-2164 driver: `FindBoard1`, `StartCapture1`, `GetTrigStat1`, `EndCapture1`, `SetupMemConfig`, `patternwrite` … | Same layer (0x10005090/50e0/5130/51d0/52b0/5390/5470). IDs add **05E3:2164** and **3195:0021**. Registers used: 0x82, 0x83, 0x8C, 0x8E. |

Differences from out29:

- out79 cannot read capture memory over USB at all; the A&B app does not use it for that.
- Dso59dll and la2232dll add bulk OUT, used for pattern-generator and firmware writes.
- Everything else, including the wire protocol, is identical, and the same is true for OUT.dll (2002
  DLL kit, functions 0x1000ba50–0x1000bf40) and the 2006 out29.dll (sha256 `63e129a5…`): the same
  device strings and IOCTL set.

---

## 11. Open questions / UNKNOWN

1. **Pair semantics of a multi-byte write to 0x83.** The doc assumes addr cycle + data cycle per pair
   (INFERRED). A USB capture of the original adapter, or the GL640/641 datasheet, would settle it. The
   alternative is "every byte is an EPP address cycle", which would contradict the LPT behaviour.
2. **Bridge registers 0x8C (wIndex 0x10 ← 4) and 0x8E (bit 3 = link speed?).** Meaning UNKNOWN.
3. **Why reads are XORed with 0xC0**, and why `GetTrigStat` tests 0x40 with 0xA9.0 = 0 on USB but 0x80
   with 0xA9.0 = 1 on LPT. The `lpt` job's status-bit map should be cross-checked.
4. **How the adapter handles nInit/power.** PowerOn/PowerOff send pair `(FF, ctrl)` over USB.
5. Bulk endpoint addresses, bridge EPP cycle time and nWait timeout: UNKNOWN (no descriptors or
   datasheet in the package).
6. The usbscan.sys request mapping is INFERRED (it is proven only for GENEUSB.SYS).

---

## 12. Evidence index (`reports/usb/`)

| File | Content |
|---|---|
| `evidence_out29_usb_layer.c` | Pseudocode of every out29 USB function plus the scope register helpers and readout chain (0x1000df20…0x1000e600, 0x10001220…, 0x10003240/3690/3a10, 0x10004fd0, 0x10008e70) |
| `evidence_out29_FindHardware.c` | FindHardware 0x1000baa0 (platform switch, ID list, detection) |
| `asm_out29_0x1000e160.txt`, `out29_fn_e160.json` | Disassembly proving the 8-byte bulk-setup layout |
| `asm_out29.dll_0x10001560.txt` | Disassembly of the address-cycle helper (USB vs LPT branches) |
| `evidence_GENEUSB.SYS_all.c`, `GENEUSB.SYS_c/` | Full GENEUSB.SYS decompile (symbols) |
| `evidence_EPP2USB_exports.c`, `EPP2USB.DLL_c/` | EPP2USB.DLL exports (register names) |
| `out79.dll_c/`, `Dso59dll.dll_c/`, `la2232dll.dll_c/`, `evidence_Dso59dll_usb_layer.c` | A&B DLL decompiles |
| `perf_model.py`, `perf_table.md` | Section 9 model and table |
| `sha256.txt` | Hashes of the analysed DLLs |

The earlier `reports/first/out29.dll_c/` decompile was reused for out29. Key functions were re-checked
with targeted `rea function` calls (0x1000e160, 0x10001560).
