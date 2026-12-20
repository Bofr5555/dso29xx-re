# DSO-29xx application-level semantics (above the wire protocol)

Job `app`, 2026-12-20. Static analysis only. Evidence lives in `reports/app/`:

| Path | Content |
|---|---|
| `reports/app/rea/*.exports.json` | REA `inspect-native-exports` of OUT.dll, out29.dll, out79.dll, Dso59dll.dll, la2232dll.dll, FFt.dll |
| `reports/app/disasm/*.asm`, `retsize.py` | objdump disassembly; stdcall `ret N` per export (argument counts) |
| `reports/app/disasm/demangled.txt`, `msdemangle.py` | demangled C++ exports of Dso59dll/la2232dll |
| `reports/app/disasm/vbstr.py` | VA → VB6 UTF-16 string helper (used for the model-name tables in the .exe) |
| `reports/app/strings/` | ASCII + UTF-16 strings of dso29xx.exe (2005 and 2007) and dso79xx.exe |
| `reports/app/manual-extract.md` | exhaustive manual and HTML-help extract, with line and page citations (helper agent) |
| `reports/app/ini-format.md`, `reports/app/ini/` | INI / settings-file decoding (helper agent) |
| `reports/first/out29.dll_c/functions/0x*.c` | Ghidra decompile of out29.dll used below (file = function address) |

Tags: **CONFIRMED** means read directly from code or a document; **INFERRED** means reasoned from evidence; **UNKNOWN** means not found.
"Sample" means the VB6 DLL-kit sample source (`input/dso29xxb/DSO29XXDLL/DSO29DLL_cab/*.bas|*.frm`).
"B app" means `input/dso29xxb/dso29xx_cab/dso29xx.exe` (2005-12-23) with `out29.dll`; "A&B app" means `dso79xx.exe`.

The owner's unit is a **DSO-2904 (B series), 4 analog + 16 logic channels, on the DB-25 port via the
Genesys USB-EPP adapter**. Its board_model is 29, 35, 39 or 43 (see §2.1). Every 2904-specific path is
marked **[2904]**.

---

## 0. Key findings (summary)

1. **Two software/hardware generations.**
   - The B app drives the hardware through `out29.dll` (same API as the kit `OUT.dll`).
   - The A&B app (`dso79xx.exe`) drives the hardware through **`Dso59dll.dll`** (`FindHardware1`, `capture1`, `GetTrigStat1_59`, `EndCapture11`, …) and the LA-2232 expansion through `la2232dll.dll`. It uses `out79.dll` only for display and helper functions (`buffer2display`, `statedraw`, `vc_savedata`, …). The UTF-16/ASCII import strings show this (`reports/app/strings/…dso79xx…a.txt` lines 1461-1530). CONFIRMED.
2. **`out29.dll FindHardware` has a different argument order from the documented `OUT.dll`.**
   - out29/out79: `FindHardware(ByRef board_model As Byte, ByRef UIP As Long, ByRef UCP As Byte, ByVal winversion As Long) As Byte`.
   - OUT.dll and Module1.bas: `(winversion, board_model, UIP, UCP)`.
   - Evidence: out29.dll 0x1000baa0, where arg2→edi = UIP, arg3→esi = UCP, arg4 → `[UIP+0x16c]` (winversion), and arg1 receives the model at 0x1000c219/0x1000c220. OUT.dll 0x1000a4e0 stores arg1 into `[UIP+0x16c]`. CONFIRMED.
3. **UIP/UCP are the DLL's private state.** The VB app allocates them and never interprets them. They hold port addresses, interface type, hardware ID bits, offset-calibration tables, DAC words, register shadows, and (inside UCP) six 1-MiB **equivalent-time-sampling (ETS) work buffers** at UCP+0x2800+k·0x100000. See §1.3.
4. **Sample scaling.** A sample byte is a screen row. The screen is 10 div × 25 codes, with row 128 at the centre. Larger code means lower voltage. The ground position is `VOffDex` (3..252), so `V = (VOffDex − code) × (V/div) / 25`. See §3.
5. **ETS ("rep" rates 20 G…500 MSa/s, ClkRate 0..7).** ETS is assembled entirely inside the DLL during `GetTrigStat` polling. Each shot is binned by measured trigger phase and averaged into the UCP buffers, missing bins are filled, and the result is smoothed. GetTrigStat returns **8** while it is still collecting shots and **6** when the frame is complete. CONFIRMED (out29.dll 0x1000a010). See §3.3.
6. **Automatic calibration** runs inside `capture` (out29.dll 0x10004300) when the DLL decides to (FUN_100082f0):
   - Triggers: the first capture; 10 minutes elapsed; any channel's V/div changed; a ClkRate change across the ETS boundary; the one-channel mode changed.
   - Procedure: relays to ground; offset search for ADC code 128 (≤5 iterations); two-point gain trim at offset codes 234/21.
   - Results stay in UIP RAM. Nothing is written to disk by the DLL. See §4.
7. **Trigger encoding in out29.dll.**
   - Analog trigger: an 8-bit digital comparator on ADC codes. The level byte is always taken from **TrigWd1A**, whatever the analog TrigCh. At ClkRate ≤ 10 the comparator ignores the LSB.
   - Logic trigger: TrigCh 36/37. Per pod, value = `TrigWdNA & ~TrigWdNB`, compare-mask = `~TrigWdNB` (B bit = 1 means don't care). See §2.6.
8. **Logic threshold:** 12-bit DAC = `v_tshd × 4095 / 80`. The UI shows `V = (60 − v_tshd) × 50 mV`, so 0 → +3.0 V, 60 → 0 V, 80 → −1.0 V, and the default 30 → +1.5 V. v_tshd belongs to pod 1 (D0-7); **[2904]** v_tshd2 belongs to pod 2 (D8-15). See §2.7.
9. **Saved data `.dso`:** a raw dump of 10 records with no header (`vc_savedata`, out29.dll 0x1000de30). Settings go in a separate `.ini`. See §5.

---

## 1. DLL API reference

All exports are `__stdcall` (callee pops). The VB6 `Declare` gives the types. `ByRef X As Byte/Long` passes a pointer to the first element of a VB array. Argument counts are verified from the `ret N` of each export (`reports/app/disasm/retsize.py`).

### 1.1 Export lists (CONFIRMED, `reports/app/rea/*.exports.json`)

| Export | OUT.dll (kit, 2002) | out29.dll (B app, 2005) | out79.dll (A&B, 2009) | Used by B app | Notes |
|---|---|---|---|---|---|
| FindHardware | 0x1000a4e0, 4 args | 0x1000baa0, 4 args (**reordered**) | 0x10008fa0, 4 (reordered) | yes | §1.2 |
| PowerOn | 0x100010e0, 2 | 0x100010e0, 2 | 0x100010e0, 2 | yes (import) | Sample never calls it |
| PowerOff | 0x10001aa0, 2 | 0x10002040, 2 | 0x10002040, 2 | yes | |
| ForceTrigger | 0x1000a4c0, 2 | 0x1000ba80, 2 | 0x10008f80, 2 | yes | |
| capture | 0x10007920, 34 | 0x10008830, 34 | 0x100060c0, 34 | yes | |
| GetTrigStat | 0x10008e40, 34 | 0x1000a010, 34 | 0x10007540, 34 | yes | returns Byte |
| EndCapture | 0x10007d20, 34 | 0x10008c80, 34 | 0x100064d0, 34 | yes | |
| softwareCapture | – | 0x10008e70, **35** | – | yes | slow-rate PC-polled capture, §2.4 |
| buffer2display | 0x10007c20, 10 | 0x10008b70, 10 | 0x100063c0, 10 | yes | §3.1 |
| SetPixeltest | 4 | 4 | 4 | yes | GDI drawing |
| linedraw | 3 | 3 | 3 | yes | GDI |
| linedrawlogic | 4 | 4 | 4 | yes | GDI |
| Drawzoom | 10 | 10 | 10 | yes | display |
| DrawLa | 10 | 27 | 29 | yes | display |
| DrawXY | 5 | 5 | 5 | yes | display |
| Grid | 3 | 3 | 3 | yes | display |
| Filter | 6 | 6 | 6 | yes | display filter `(d0+2d1+d2)/4` (manual B:L833) |
| GetVbarData | (named, no body found) | 6 | 10 | yes | display helper |
| TestAd | 6 | 6 | 6 | yes | measurement (`double*` result) |
| TestFreq | – | 0x10001650, 5 | 5 | yes | software counter, §2.9 |
| TestJitter | – | 0x10001750, 9 | 9 | yes | jitter analyser |
| SearchVdata | – | 8 | 12 (+ SearchVdata1, 8) | yes | search |
| statedraw | – | 14 | 17 | yes | state listing |
| vc_savedata | – | 0x1000de30, 4 | 4 | yes | §5 |
| vc_loaddata | – | 0x1000ded0, 4 | 4 | yes | §5 |
| FindPort | 0x100015f0, 1 | 0x100015f0, 1 | 0x100015f0, 1 | no | `bool FindPort(int base)` LPT probe |

Import names of the B app, in order (`strings/input_dso29xxb_dso29xx_cab_dso29xx.exe.a.txt` L1049-1088):
`out29.dll`: FindHardware, PowerOn, PowerOff, ForceTrigger, capture, EndCapture, softwareCapture, GetTrigStat, Filter, buffer2display, statedraw, TestFreq, TestJitter, vc_savedata, vc_loaddata, SetPixeltest, linedraw, linedrawlogic, Drawzoom, DrawLa, GetVbarData, Grid, TestAd, DrawXY, SearchVdata; `FFt.dll`: FFT0 (12 args).

Other DLLs (CONFIRMED export lists; arg counts from `ret`; cdecl C++ entries have no `ret N`):
- **Dso59dll.dll** (A&B hardware). The VB-callable stdcall wrappers are: `FindHardware1`(4), `PowerOff1`(2), `ForceTrigger1`(2), `forcecomplete1`(2), `capture1`(40), `EndCapture11`(39), `GetTrigStat1_59`(49), `softwareget`(12), `changeto8la`(3). The other exports are internal cdecl test/cal helpers: `cal_dac`, `offset_cal4`, `set_relay`, `set_off_v`, `MemTest`, `TrigMemTest`, `AdcABTest`, `TimerTest`, `SetDSOMuxMode`, `CheckTriggerMode`, `PrtDetect`, `HardwareNeedsConfiguring`, `addr_init`, `port_init`, …. The demangled C++ cores are in `disasm/demangled.txt`, e.g. `void capture(uchar**,int,char,uchar*,uchar,char,uint*,…)` with 73 args, `uchar EndCaptureRepetive(…)` with 62 args, and `uchar DsoDetect(ushort,uint*,uchar*)`. In capture1, four byte args are converted to 12-bit DAC words `(166 − v) × 4096 / 166` (magic 0x3159721f) into `[UIP+0x1e0..0x1ec]`. These are the A&B thresholds (INFERRED; range −1.8…+4.5 V per manual).
- **la2232dll.dll** (LA-2232 32-ch expansion, A&B only): `FindBoard1`(11), `StartCapture1`(38), `GetTrigStat1`(5), `EndCapture1`(27), `ForceTrigger1`(3), `PowerOff1`(1), `DSO2132FINDING`(4), plus cdecl `patternwrite`, `GetRateNS`, `SetupIO`, ….
- **FFt.dll**: `FFT0`, 12 args.

### 1.2 Signatures (B app / out29.dll; differences noted)

```vb
' out29.dll / out79.dll  (OUT.dll: winversion first, see §0.2)
Declare Function FindHardware Lib "out29.dll" (ByRef board_model As Byte, ByRef UIP As Long, _
        ByRef UCP As Byte, ByVal winversion As Long) As Byte
Declare Sub PowerOn  Lib "out29.dll" (ByRef UIP As Long, ByRef UCP As Byte)
Declare Sub PowerOff Lib "out29.dll" (ByRef UIP As Long, ByRef UCP As Byte)
Declare Sub ForceTrigger Lib "out29.dll" (ByRef UIP As Long, ByRef UCP As Byte)
Declare Sub capture Lib "out29.dll" ( _
   ByRef bufanalog0 As Byte, ByRef bufanalog1 As Byte, ByRef bufanalog2 As Byte, ByRef bufanalog3 As Byte, _
   ByRef buflogic0 As Byte, ByRef buflogic1 As Byte, ByVal ABufLen As Long, ByVal MemMode As Byte, _
   ByVal board_model As Byte, ByRef UIP As Long, ByRef UCP As Byte, ByRef s_val As Byte, _
   ByVal ClkRate As Byte, ByVal TrigCh As Byte, ByRef TrigSlope As Byte, _
   ByVal TrigWd1A As Byte, ByVal TrigWd1B As Byte, ByVal TrigWd2A As Byte, ByVal TrigWd2B As Byte, _
   ByVal TrigWd3A As Byte, ByVal TrigWd3B As Byte, ByVal TrigWd4A As Byte, ByVal TrigWd4B As Byte, _
   ByVal v_tshd As Byte, ByVal v_tshd2 As Byte, ByVal v_tshd3 As Byte, ByVal v_tshd4 As Byte, _
   ByRef cp_val As Byte, ByRef p_attn As Byte, ByVal TrigPos As Long, ByRef VOffDex As Long, _
   ByVal ClkSource As Byte, ByRef Trans As Byte, ByRef AdjAddr As Long)
' EndCapture: same 34 args. GetTrigStat: same 34 args, returns Byte.
Declare Sub softwareCapture Lib "out29.dll" (ByVal pos As Long, <the 34 capture args>)   ' 35 args, INFERRED order
Declare Sub buffer2display Lib "out29.dll" (ByVal Displayaddress As Long, ByVal board_model As Byte, _
   ByRef bufanalog0 As Byte, ByRef bufanalog1 As Byte, ByRef bufanalog2 As Byte, ByRef bufanalog3 As Byte, _
   ByRef buflogic0 As Byte, ByRef buflogic1 As Byte, ByRef disanalog0 As Byte, ByRef AdjAddr As Long)
Declare Sub vc_savedata Lib "out29.dll" (ByVal board_model As Byte, ByRef buf As Byte, ByVal length As Long, ByVal sfile As String)
Declare Sub vc_loaddata Lib "out29.dll" (ByRef buf As Byte, ByVal length As Long, ByVal sfile As String, ByVal position As Long)
Declare Sub TestFreq Lib "out29.dll" (ByVal start As Long, ByRef buf As Byte, ByVal level As Byte, ByRef result As Any, ByVal n As Long)  ' INFERRED names
```

The argument-to-parameter mapping in out29.dll `capture` (0x10008830) and its core FUN_100079a0 is CONFIRMED:
- param 11 is UCP (it receives UCP+0x2800 offsets and `[+0x3e9]`).
- param 13 is ClkRate (compared with 0..7 and 0x24/0x25).
- param 9 is board_model (compared with 0x1c, 0x1d, '*', '+').
- param 31 is VOffDex.
- params 24-27 are v_tshd..v_tshd4 (fed to the threshold DACs).
- params 16-23 are TrigWd1A..4B (fed to the trigger compare words).
- The 34th argument (AdjAddr) is unused by `capture` and is written by `EndCapture`/`GetTrigStat`.

**Argument meanings** (CONFIRMED from the sample, the DLL doc and DLL code unless tagged):

| Arg | Meaning |
|---|---|
| bufanalog0..3 | Sample buffers A1..A4. 2-ch models use 0,1 only. **[2904]** uses all four. One byte per sample (§3). Each is sized ≥ depth + 1 KiB; the B app's stride is 257/513/1025 KiB (§5). |
| buflogic0, buflogic1 | Logic samples. buflogic0 = D0-D7 (bit n = Dn). **[2904]** buflogic1 = D8-D15 (bit n = D(8+n)). Display code: buffer2display decodes bits of buflogic0 into logic ch0-7 and, for 4-ch models, buflogic1 into ch8-15 (out29.dll 0x10008b70). |
| ABufLen | Record length in samples. DLL doc: 1024, 8192, 128000, 256000. The DLL rounds to hardware depth: >0x400 → 0x2000; >0x2000 → 0x20000 (0x10000 for models 42/43); >0x20000 → 0x40000; doubled in one-channel mode (FUN_100079a0). |
| MemMode | 6=1K, 7=8K, 8=128K, 9=256K (Module1 `MEMORYSIZE`). The INI key `Depth` holds it. 512K/1M units: UNKNOWN which code (probably 9 = "max"). |
| board_model | Code from FindHardware (§2.1). |
| UIP | `Long` array of 2049 entries. DLL state (§1.3). |
| UCP | `Byte` array `UCP(1023, 1034, 6)` = 1024×1035×7 = 7,418,880 bytes. DLL state plus ETS buffers (§1.3). VB arrays are column-major, so byte offset o is `UCP(o Mod 1024, (o\1024) Mod 1035, o\(1024*1035))`. |
| s_val | Byte array, one per analog channel (index = channel 0..7). V/div code **including the probe factor** (§2.2). |
| ClkRate | Sample-rate code (§2.3). |
| TrigCh | 0..7 = analog A1..A8. 36..39 = logic (`chlogic`..`chlogic3`). Only 36 and 37 are handled in out29 (FUN_10008440); 38/39 leave the trigger untouched. |
| TrigSlope | Byte array indexed by channel number. The DLL uses `TrigSlope[TrigCh]`: 0 = rising/positive, 1 = falling/negative. The VB app keeps 12 entries (ACH0-7, chlogic0-3, INI keys `TrigSlop(...)`). |
| TrigWd1A..4B | Trigger level / words (§2.6). |
| v_tshd..v_tshd4 | Logic threshold per pod (§2.7). |
| cp_val | Byte array per channel: 0 AC, 1 DC, 2 GND. |
| p_attn | Byte array per channel: 0 = 1:1, 1 = 10:1, 2 = 100:1, 3 = 1000:1. |
| TrigPos | Trigger position, in output samples, 0..depth (DLL doc "0-256k"). The DLL converts it to hardware samples by dividing by the ETS factor (FUN_100059b0); for models 42/43 it is ×2 (×4 in 1-ch mode). The B app passes the trigger-cursor position (INI `CursorT position`, default 320). |
| VOffDex | Long array per channel: ground position code 3..252, 128 = centre (§3). |
| ClkSource | 0 internal, 3 external rising, 4 external falling (DLL doc). Module1 also lists 1 clk_ext and 2 clk_soft. **But** out29 decides "external" from **ClkRate = 36/37** (`rateExtFalling`/`rateExtRising`, FUN_100079a0, FUN_10008440 cases '$','%'). INFERRED: the B app sets ClkRate=36/37 (B-app menu items `mnuInternal`/`mnurising`). |
| Trans | Byte array per channel: 1 = transfer/display on (DLL doc "set 1 alway"). |
| AdjAddr | Long array, output. After EndCapture/GetTrigStat, elements 0..7 and 36..39 hold the software trigger-alignment offset in samples (default 20 = 0x14; 30 in 1-ch mode at the extremes) (FUN_10009130 tail, out29.dll ~0x10009f1f). buffer2display starts at `buf[AdjAddr(0) + Displayaddress]`. The manual: "DSO-29xx use software let trigger position always lock in 100% accuracy position" (B:L1520). |

`FindHardware` return value: the detected model code. Through `board_model` it writes the model code, or **0 if no hardware** (sample: `If board_model = 0 Then board_model = dso2904_256` and run in demo mode; B-app string "Press 'Cancel button' for Demo mode"). `winversion`: 0 Win32s, 1 Win9x (direct port I/O), 2 NT/XP (USB path only; FindHardware swaps the I/O function pointers when `[UIP+0x16c]==2`).

`GetTrigStat` returns (DLL doc plus out29.dll 0x1000a010):

| Value | Meaning |
|---|---|
| 0 | Not ready / hold-off. Returned while `GetTickCount() < [UIP+4]` (the deadline set by capture), and in special test modes `[UCP+0x3ee]` = 2..5. Also "pre-trigger wait" per doc. |
| 0,1,4,5 | Pre-trigger wait (doc) |
| 3 | Armed, pre-trigger done, waiting for trigger |
| 2 | Triggered, filling post-trigger |
| 6 | Done: buffer full (and ETS frame complete) |
| 8 | ETS mode: one shot merged, keep polling (out29 only; not in doc) |

### 1.3 UIP / UCP contents (out29.dll; byte offsets; CONFIRMED unless tagged)

UIP (`Long` array; offsets in bytes):

| Offset | Content |
|---|---|
| +0x004 | Hold-off deadline tick (capture: `1 − ftol(x) + GetTickCount()`; 0 if `[UCP+0x3f3]`=1). GetTrigStat returns 0 before it. |
| +0x074..+0x090 | I/O port numbers base+0..base+7 (base = 0x3BC/0x378/0x278): +0x74 data, +0x78 status, +0x7c control, +0x80 EPP address (base+3), +0x84 EPP data (base+4), … (FindHardware) |
| +0x094 | Tick of last calibration decision (auto-cal re-runs after 600,000 ms) |
| +0x16c | winversion |
| +0x174..+0x1b0 | Offset calibration table, 16 Longs, index = `(ch>>1) + 8*(ch&1)` → ch0 +0x174, ch1 +0x194, ch2 +0x178, ch3 +0x198, … (FUN_100020e0, FUN_100055d0). Copies are at +0x184..+0x1b0. |
| +0x1b8, +0x1bc | ETS buffer read index / base (init 0, 0x80400) |
| +0x1c0 | Last ABufLen |
| +0x1c4,+0x1c8,+0x1cc,+0x1d0 | Offset-DAC words for ch0,2,4,6. **[2904]** ch2 at +0x1c8. |
| +0x1d4,+0x1d8,+0x1dc,+0x1e0 | Offset-DAC words for ch1,3,5,7. **[2904]** ch3 at +0x1d8. (12-bit, init 4000) |
| +0x1e4..+0x1f0 | Threshold-DAC words pod0..3 = `v_tshd·4095/80` (FUN_10002930) |
| +0x200..+0x25c | ADC sums during calibration (init 0xfb00) |
| +0x260..+0x31c | Calibration snapshots at offsets 0x80/0xea/0x15 |
| +0x320..+0x344 | Gain-trim results |
| +0x344/+0x348… | Hardware trigger-address list (ETS shot phase / alignment) |
| +0xfd4 | Tick at FindHardware / softwareCapture pacing |

UCP (bytes):

| Offset | Content |
|---|---|
| +0x01d | Control-register shadow |
| +0x020 | Found flag: 0 none, 1 LPT found, 2 (interface = 1) |
| +0x022 | Interface mode: 0 LPT/EPP, 1 BPP, 3 USB (Genesys) |
| +0x041 | "Run calibration now" flag. +0x042 = 'U' (0x55) after the first init. +0x052 = 1 disables auto-cal. |
| +0x054..+0x05b | Last s_val per channel. +0x05c = last ClkRate. +0x05d..+0x064 = per-channel range code written by the offset-DAC routine (10/20/50/0). |
| +0x065 | ETS shot counter |
| +0x067 | ETS active |
| +0x068 | Data already in user buffers (EndCapture skips readout) |
| +0x069 | ETS frame done |
| +0x06b..+0x06e | Per-board (pair of channels) control shadows |
| +0x073..+0x07a, +0x083..+0x08a | Serial shift-register / relay shadows (bits 0x18 = calibration relays, FUN_10004300) |
| +0x09d..+0x0a4, +0x0a5..+0x0ac | Channel → index maps (identity 0..7) |
| +0x0ad, +0x0b1 | Hardware ID/status bits (FindHardware) |
| +0x0b0 | board_model |
| +0x3e8 | =1 after FindHardware |
| **+0x3e9** | **One-channel (interleaved) mode flag.** Doubles depth; rate 7 (500 MSa/s) becomes real-time. Nothing in the DLL API sets it. INFERRED: the B app writes `UCP(1001,0,0)` from its `onechannel` INI setting. |
| +0x3eb, +0x3ed, +0x3f2, +0x3f4 | Memory-option bits from hardware (see §2.1) |
| +0x3ee | Test mode (GetTrigStat special) |
| +0x3ef | Port: 1 = 378, 2 = 278, 3 = 3BC, 4 = USB (B-app strings "378 ", "278 ", "3BC ", "Usb") |
| +0x3f0 | Interface: 1 BPP, 2 EPP, 3 USB 1.1, 4 USB 2.0 (strings "Bpp/Epp/1.1/2.0 Port be connected") |
| +0x3f1 | =1 requests calibration at next capture (INFERRED: set by the app) |
| +0x3f3 | Debug/"no hold-off" flag |
| +0x2400..+0x24ff | ETS: measured trigger phase per shot. +0x2500 = shot count. |
| +0x2800 + k·0x100000, k=0..5 | ETS work buffers for A1..A4, L0, L1 (used for ClkRate 0..7). Per-slot average counters at buffer+0xc0a03. |

---

## 2. Enumerations and how the app builds the parameters

### 2.1 board_model and model table

The out29.dll codes and the B-app names are CONFIRMED. The names come from the dso29xx.exe compare chain at 0x45e819.., which compares the global board_model `ds:0x50a980` and pushes the UTF-16 names. The detection logic is out29.dll FindHardware 0x1000c067..0x1000c20f.

| Code | B-app name | Ch (A/D) | Depth/ch | Detected when (FindHardware) |
|---|---|---|---|---|
| 27 (0x1b) | Dso2902_128 | 2 / 8 | 128K | default |
| 28 (0x1c) | Dso2902_256 | 2 / 8 | 256K | `[UCP+0xb1]&1`, or ID bit 0xad with (0x3f2=1 or 0x3f4=8 only) |
| **29 (0x1d)** | **Dso2904_256** | 4 / 16 | 256K | as 28 but board count = 4 (FUN_10001ec0 == 4) |
| 30 (0x1e) | Dso2906_256 | 6 / 24 | 256K | FUN_10001ec0 == 6 |
| 31 (0x1f) | Dso2908_256 | 8 / 32 | 256K | FUN_10001ec0 == 8 |
| 34 (0x22) | Dso2902_1mega | 2 / 8 | 1M (2M 1-ch) | 0xad set, 0x3f4=8, 0x3ed=4 |
| **35 (0x23)** | **Dso2904_1mega** | 4 / 16 | 1M | same, 4 boards |
| 38 (0x26) | Dso2902_512 | 2 / 8 | 512K (1M 1-ch) | 0xad set, 0x3ed=4 |
| **39 (0x27)** | **Dso2904_512** | 4 / 16 | 512K | same, 4 boards |
| 42 (0x2a) | Dso2902_64 | 2 / 8 | 64K | 0xad set, no memory bits |
| **43 (0x2b)** | **Dso2904_64** | 4 / 16 | 64K | same, 4 boards |
| 32 | dso2500 (DSO-25216) | 2 / 16 | | kit doc only |
| 33, 36, 37, 40, 41 | 2902_64 / 2906_1M / 2908_1M / 2906_512 / 2908_512 | | | kit enum only; **never produced by out29** |

"Board count" FUN_10001ec0 returns the number of analog channels (2/4/6/8). INFERRED: each acquisition board carries 2 channels and 8 logic bits. The DLL groups 4-channel models as {0x1d, 0x27, 0x23, '+'} and 2-channel models as {0x1c, 0x26, 0x22, '*'} everywhere (buffer2display, GetTrigStat, vc_savedata).

Models 42/43 are a different board generation:
- the ETS extra lengths are 8000/4000/2000/800/400/200 instead of 3200/1600/800/320/160/80;
- TrigPos is scaled ×2 (×4 in 1-ch mode);
- the depth step is 0x10000 instead of 0x20000.

Per-model specs (manual-extract §1, CONFIRMED from spec sheets):
- 8-bit ADC.
- 250 MSa/s on all channels; 500 MSa/s with 1 ch (2902) or 2 ch (2904) on 512K/1M units.
- Bandwidth DC-80 MHz (90 MHz 1-ch). Input 1 MΩ ∥ 15 pF, max 50 V (100 V transient).
- 10 mV-2 V/div at 1:1.
- Logic 200 kΩ ∥ 4 pF, threshold −1…+3 V in 50 mV steps.
- External clock 0-80 MHz on D0. Trigger delay 16M (32M 1-ch).
- Power 12 V/1 A (2902) or 12 V/2 A (2904). Interface EPP/BPP.

A&B models (dso79xx.exe strings; codes INFERRED from compare chains at 0x4d20ec.. and 0x4d5357..):

| Code (A&B app) | Name | Trigger levels | Memory |
|---|---|---|---|
| 38 | DSO2902A_M512 / _M2 | 512 / 2 (by `[x+0xfe8]==0x200`) | 1M |
| 34 | DSO2902A_G512 / _G2 | 512 / 2 | 2M |
| 39 | DSO2904A_M512 / _M2 | 512 / 2 | 1M |
| 35 | DSO2904A_G512 / _G2 | 512 / 2 | 2M |
| 44, 45 | DSO-2902B_m512, DSO-2902B_G512 | 512 | 8M |
| 46, 47 | DSO-2904B_m512, DSO-2904B_G512 | 512 | 8M |
| 49 | DSO2908A_G512 | 512 | 2M |
| 50 | DSO-2908B_G512 | 512 | 8M |

The A&B app reuses codes 34/35/38/39 with different memory. A&B rates are "M" = 250/500 MSa/s and "G" = 500 MSa/s / 1 GSa/s; the supply is USB only at 5.4/6 V (manual-extract §1.4).

### 2.2 s_val (V/div) and p_attn

`s_val` code: 0=10 mV, 1=20 mV, 2=50 mV, 3=100 mV, 4=200 mV, 5=500 mV, 6=1 V, 7=2 V, 8=5 V, 9=10 V, 10=20 V, 11=50 V, 12=100 V, 13=200 V, 14=500 V, 15=1000 V, 16=2000 V, 17="10000 V" (Module1 `VOLTAGE`).

The app builds it as `s_val = Div + 3·p_attn`. `Div` is the BNC V/div index 0..7 (10 mV…2 V) and is the INI key `Div(n)`. Each probe decade is 3 steps of the 1-2-5 sequence (sample `divDISPLAY`: 10:1 maps Div 0→mv100 …). CONFIRMED.

The DLL recovers the hardware gain range `r = s_val − 3·p_attn` (0..7). FUN_100020e0 has per-p_attn case tables 0..7, 3..10, 6..13, 9..16. CONFIRMED. So **the probe factor is pure scaling. The front end has 8 ranges, r = 0..7 ↔ 10 mV…2 V/div at the BNC.**

Defaults: s_val 6 (1 V), Div 3, p_attn 1 (10:1), cp_val 1 (DC), VOffDex 128, Trans 1 (sample `MDIForm_Load`; INI defaults the same).

The A&B app has a different V/div list (10/20/50/100/200/400 mV, 1/2/4 V): string table `…dso79xx…u.txt`; s_val 7 is the default there.

### 2.3 ClkRate

Module1 `RATELIST` and the B-app rate combo strings (`…dso29xx.exe.u.txt`), CONFIRMED:

| Code | Rate | Period | B-app label | Mode |
|---|---|---|---|---|
| 0 | 20 GSa/s | 50 ps | 20 Ghz(rep) | ETS ×80 (×40 in 1-ch) |
| 1 | 10 GSa/s | 100 ps | 10 Ghz(rep) | ETS ×40 (×20) |
| 2 | 5 GSa/s | 200 ps | 5 Ghz(rep) | ETS ×20 |
| 3 | 4 GSa/s | 250 ps | 4 Ghz(rep) | ETS (1-ch ×8) |
| 4 | 2 GSa/s | 500 ps | 2 Ghz(rep) | ETS ×8 (×4) |
| 5 | 1 GSa/s | 1 ns | 1 Ghz(rep) | ETS ×4 (×2) |
| 6 | 800 MSa/s | 1.25 ns | 800 Mhz(rep) | ETS |
| 7 | 500 MSa/s | 2 ns | 500 Mhz(rep) / 500 Mhz | ETS ×2. **Real-time in one-channel mode.** |
| 8 | 400 MSa/s | 2.5 ns | 400 Mhz | |
| 9 | 250 MSa/s | 4 ns | 250 Mhz | max real-time, all channels |
| 10 | 200 MSa/s | 5 ns | | |
| 11 | 100 MSa/s | 10 ns | | (B-app default list item "100 Khz" is separate) |
| 12 | 50 MSa/s | 20 ns | | |
| 13 | 20 M | 50 ns | | |
| 14 | 10 M | 100 ns | | |
| 15 | 5 M | 200 ns | | |
| 16 | 2 M | 500 ns | | |
| 17 | 1 M | 1 µs | | |
| 18 | 500 k | 2 µs | | |
| 19 | 200 k | 5 µs | | |
| 20 | 100 k | 10 µs | | |
| 21 | 50 k | 20 µs | | |
| 22 | 20 k | 50 µs | | |
| 23 | 10 k | 100 µs | | |
| 24 | 5 k | 200 µs | | |
| 25 | 2 k | 500 µs | | |
| 26 | 1 k | 1 ms | | softwareCapture range starts |
| 27 | 500 Sa/s | 2 ms | | |
| 28 | 200 | 5 ms | | |
| 29 | 100 | 10 ms | | |
| 30 | 50 | 20 ms | | |
| 31 | 20 | 50 ms | | |
| 32 | 10 | 100 ms | | |
| 33 | 5 | 200 ms | | |
| 34 | 2 | 500 ms | | |
| 35 | 1 Sa/s | 1 s | | |
| 36 | ext falling | – | | `rateExtFalling` |
| 37 | ext rising | – | | `rateExtRising` |

**Real-time vs ETS:** ClkRate 0..7 makes capture/EndCapture/GetTrigStat substitute the UCP ETS buffers for the user buffers. The exception is rate 7 with `[UCP+0x3e9]=1` (out29.dll 0x10008830, 0x10008c80). CONFIRMED.

ETS interleave factors are visible as extra acquisition lengths in FUN_100079a0. The extra is N·40 samples (N = ETS factor) on 27-39 models, and N·100 on 42/43:
- 2-4 ch: rate 0 +3200, 1 +1600, 2 +800, 4 +320, 5 +160, 7 +80;
- 1-ch: rate 0 +1600, 1 +800, 3 +320, 4 +160, 5 +80.

GetTrigStat uses N = 4 (local_120) with 25-wide phase bins (local_118 = 0x19) for 4-channel boards in the code shown. INFERRED: the ETS factor is `rate / 250 MSa/s` (or `/500 MSa/s` in 1-ch).

Sample app `setrate` quirk: the scroll value skips codes 3, 6 and 8 (4G, 800M, 400M are commented out). The real B app lists them all.

The A&B app rate list: 20G(rep), 10G(rep), 8G(rep), 5G(rep), 4G(rep), 2G(rep), 1 Ghz, 1G(rep), 800M, 500M, … 1 Hz (`…dso79xx…u.txt`).

### 2.4 Memory / ABufLen / softwareCapture

- MemMode 6/7/8/9 = 1K/8K/128K/256K. ABufLen 1024/8192/128000/256000 (sample `setsize`). The INI key `ABuflen` stores the **index** (0..3), and `Depth` stores MemMode (Dso29xx.ini: Depth 9, ABuflen 3).
- The B app memory menu strings are "1mega|512k|256k|64k|128k|2mega|16k". The "&6/&7 Digital resolution (64k…1 mega)" items are counter resolution.
- **softwareCapture** (out29.dll 0x10008e70, 35 args, extra first arg = write index) implements the manual's "capture by software" (manual-extract §2.2). For each call it waits until `GetTickCount() − [UIP+0xfd4] ≥ interval[ClkRate−26]` ms, then reads the live ADC register (EPP reg 0xa6) for A1, A2 and logic into `buf[pos+i]`. Only bufanalog0, bufanalog1 and buflogic0 (args 2, 3, 6) are written. The tables are CONFIRMED from stack initialisation at 0x10008e70.., indexed by ClkRate−26:

  | ClkRate | 26 (1k) | 27 | 28 | 29 | 30 | 31 | 32 | 33 | 34 | 35 (1 Hz) |
  |---|---|---|---|---|---|---|---|---|---|---|
  | interval ms | 1 | 2 | 5 | 10 | 20 | 50 | 100 | 200 | 244 (500&0xff) | 232 (1000&0xff) |
  | samples per call | 200 | 200 | 200 | 50 | 25 | 10 | 5 | 5 | 2 | 1 |

  The two truncated values (500, 1000 → byte) are a vendor bug. Software capture loses the hardware trigger (manual).

### 2.5 Trigger channel, slope, mode, ForceTrigger

- `TrigCh`: 0..3 analog A1..A4 (**[2904]** 2,3 = A3,A4); 36 = logic pod trigger (D0-D15).
  - Sample `SetTrigCh`: scroll values 0..3 are analog; anything else becomes `chlogic` (36).
  - INI `TrigCh` and `Trigsource`.
  - In FUN_10008440, TrigCh 0..7 selects the board `TrigCh>>1` and the mux bit 0x40 for odd channels. It also sets the "other boards" bits 0xc0 so that the trigger is ORed across boards. INFERRED.
- `TrigSlope[TrigCh]`: 0 rising, 1 falling. Analog: control bit 0x08 (rising) vs 0x04 (falling) in `[UCP+0x77+board]`. Logic: 0x80 vs 0x8c. INFERRED: rising/falling for logic means "pattern becomes true/false".
- **Trigger mode** (Auto/Normal/Single) is entirely app-side (sample `capturemode`: cap_once=0 "Single", cap_repeat=1 "Normal", cap_auto=2 "Auto"; INI `Capture` = 2 → Auto):
  - Single: one capture, then stop.
  - Normal: re-arm forever.
  - Auto: if no trigger within `Timer3` = 200 ms (400 ms when the rate index > 13, 800 ms when > 22), the app calls `ForceTrigger` every poll.
  - The sample also calls ForceTrigger continuously when the trigger source is logic on 2-ch models (MDIForm1.frm L653).

### 2.6 Trigger words TrigWd1A..4B

CONFIRMED from out29.dll FUN_10008440 (args TrigCh, TrigWd1A..4B, TrigSlope[TrigCh], ClkRate):

- **Analog trigger (TrigCh 0..7).**
  - The compare word written to the selected board is `(TrigWd1A << 8) | 0xFF`. **Only TrigWd1A is used, for every analog channel.**
  - When ClkRate ≤ 10 (≥ 200 MSa/s, incl. ETS) the word is ANDed with 0xFEFE: the comparator ignores the LSB.
  - The level is in sample-code space (same scale as the data, §3). The sample draws the level line at y = TrigWd1A.
  - The sample app computes a per-channel `TrigWdnA = slider + (VOffDex(n) − 128)`, clamped to 3..253, and keeps the four values for A1..A4. With out29, the level for any analog channel therefore has to be passed in TrigWd1A.
  - INFERRED: the real B app copies the level of the selected channel into TrigWd1A. Its INI has TrigWd1A..4A = 110 and separate keys `Trigger word0/1` for the logic words.
- **Logic trigger (TrigCh 36 or 37).** For each pod i = 0..3 (TrigWd1 = D0-D7, **[2904]** TrigWd2 = D8-D15, 3/4 = 2906/2908):
  - `value = TrigWdiA & ~TrigWdiB`, `care = ~TrigWdiB`, and the word written is `(value << 8) | care`.
  - So **B bit = 1 means "X / don't care"**, and A gives the 0/1 for the cared bits. DLL doc examples: `1111xxxx` → A=11111111, B=00001111; `11xxxx10` → A=11111110, B=00111100. The word is written left = D7 … right = D0 (manual B:L1017).
  - All pods are ANDed (all boards are written). Cross-triggering analog ↔ logic is not expressible in this API beyond choosing TrigCh.
- **No advanced triggers in the B series.** There is no count, delay-by-events, serial or sequencer. The only extra is the **trigger delay** (16M/32M samples, INI `tridelay` and `CursorT delay` = 16777216 = 2^24; B-app tooltip "Trigger Delay Scroll(tolerance 10 clock / 20 clock)"). UNKNOWN which API argument carries it (TrigPos > depth is the INFERRED candidate).
- **A&B series** (dso79xx + Dso59dll): there is a 2-level or 512-level trigger sequencer. Each level is "if <word/edge/pulse-width> happens n (≤4095) times then next level else level 0", with a delay of 1…4095 × (10 ns…1 s) and a dead time of 7-10 clocks. Serial triggers are compiled into levels: width-bit, sequences, clocked word, SPI (LA0 data, LA1 clock, LA2 CS), I²C (LA0 SDA, LA1 SCL; 73 levels), RS232. INI keys: `triglevel`, `trigseq`, `trigword`, `Triglevelcount`, `trigserialtype/word/mode/text/bit/order`, `trigpulseno`, `pPatternMode`, `trigla_scope`. Details are in manual-extract §2.3. The `capture1`/`patternwrite` encoding is not analysed (open).

### 2.7 v_tshd (logic threshold)

- DLL: `DAC12 = v_tshd × 0xFFF / 0x50` (FUN_10002930 → `[UIP+0x1e4+4·pod]`). The DAC words are shifted out as 12-bit serial words, three per board: `[threshold, offset chA, offset chB]`. CONFIRMED.
- UI (sample `set_threshold`, VScroll 0..80, default 30): displayed voltage = `(60 − v) × 50 mV`. So 0 = +3.00 V, 30 = +1.50 V (default, INI v_tshd 30), 60 = 0 V, 80 = −1.00 V. This matches the spec "−1 V…+3 V by 50 mV". CONFIRMED in UI code, INFERRED for hardware linearity. (manual-extract's `(V+1)/0.05` has the sign reversed; the sample code governs.)
- **[2904]** v_tshd = pod 1 (D0-7), v_tshd2 = pod 2 (D8-15); the sample sets `v_tshd2 = v_tshd`. v_tshd3/4 are for 2906/2908.
- A&B: `DAC12 = (166 − v) × 4096 / 166` in Dso59dll capture1. Range −1.8…+4.5 V by 36 mV (INI default 79). INFERRED.

### 2.8 cp_val, p_attn, Trans, VOffDex limits

- cp_val: 0 AC (<10 Hz cut), 1 DC, 2 GND.
- p_attn: 0..3 = ×1/×10/×100/×1000.
- Trans: 0 off, 1 on.
- VOffDex: 3..252 (scroll limits; sample HScroll8 Min 3, Max 252).

### 2.9 Measurements done in the DLL (no hardware)

- `TestFreq(start, buf, level, result, n)`, out29.dll 0x10001650. It counts crossings of `level ± 2` codes in `buf[start..start+n]` and stores `edges − 1` (double at result+0x68) and the sample span first→last crossing (double at result+0x70). INFERRED: frequency = `(edges − 1) / (span × period)`. This is the "7-digit counter": its resolution comes from the deep memory, not from a hardware counter.
- `TestJitter`, `TestAd` and `SearchVdata` are likewise pure buffer analysis.

---

## 3. Data conversion

### 3.1 Raw byte → volts (analog)

Evidence:
- `buffer2display` copies raw bytes unchanged into the display array: `dis[ch*1024 + i] = buf[AdjAddr(0) + Displayaddress + i]`, i < 851 (out29.dll 0x10008b70).
- `SetPixeltest`/`linedraw` plot that byte as the y pixel. The sample `linedraw1` VB equivalent clips to 2 < y < 0xFD.
- Graticule: `draw_scale` draws 10 horizontal divisions of 25 px from y = 3 to 253, and 13 vertical divisions of 50 px (650 px).
- `chpixelvoltage`: pixelvoltage = 400 µV × {1,2,5,…} per s_val, i.e. **(V/div)/25 per code**.
- `setvoltage`: values > 128 are shown as negative relative to 128.
- The offset label for VOffDex: `(VOffDex − 128) × pixelvoltage`, sign "−" when VOffDex > 128.

Formula (CONFIRMED as the vendor display/cursor math; the exact hardware gain match is INFERRED):

```
volts_per_code = Vdiv(s_val) / 25            ; Vdiv includes probe factor (s_val table §2.2)
V(sample)      = (VOffDex[ch] - sample) * volts_per_code
screen: code 3 = top (+5 div above centre), 128 = centre, 253 = bottom; full scale ≈ 10 div ≈ 250 codes
```

- The DLL drives the offset DAC so that 0 V lands on code VOffDex. FUN_100079a0 computes `u = VOffDex ^ 0xFF; c = (u − 128)·98/100 + 128` (·99/100 when u ≥ 128) and passes c to FUN_100020e0. That routine computes `|2c + cal[ch]| × 102` scaled per range r and stores the DAC word:

  | r | Scale | Base |
  |---|---|---|
  | 0, 1 | /306 | 291 (0x123) |
  | 2, 5 | /153 | 583 (0x247) |
  | 3, 4, 6, 7 | ×4/306 | 1166 (0x48e) |

  The scaled value is added to the base when `2c + cal` < 0 and subtracted otherwise (clamped at 0). The range code 10/20/50 is stored at `[UCP+0x5d+ch]`. The auto-calibration (§4) trims `cal[ch]` so that this holds.
- The manual's verification table (B:L1497-1504): ±4 div inputs read within ~1 %.
- Codes 0-2 and 253-255 are clip/overrange (display clips them).
- AC coupling only changes the hardware path. GND coupling reads 0 V, i.e. ≈ VOffDex.
- One-channel mode: rate doubled. **[2904]**: in 1-ch mode the DLL reads only A1 (and A3 on 4-ch boards); GetTrigStat skips buffers 1/3 when `[UCP+0x3e9]=1`. "2 Channel 500 MSa/s" for the 2904 means A1+A3 (one per board). INFERRED.

For sigrok: report analog values as `(VOffDex − raw) × Vdiv/25` V, with Vdiv = BNC V/div × probe. If ADC/data inversion is handled differently at the wire level (lpt/usb docs), keep the convention that a **larger buffer code means a lower voltage**.

### 3.2 Logic

buflogic0 bit n = Dn (n = 0..7). **[2904]** buflogic1 bit n = D(8+n) (buffer2display 0x10008b70; manual: "Every binary code describes 1 channel … 00110001 data mean channel 0 is high"). With an external clock (ClkRate 36/37), D0 is the clock input.

### 3.3 Time axis, trigger position, ETS assembly

- Sample period = 1 / rate(ClkRate) (§2.3). The app shows time/div = 50 samples/div × period ÷ zoom (sample `timedivacq`, `setzoom`: 50 Sa/div at 1:1).
- Buffer index → time: `t = (i − (AdjAddr(0) + TrigPos)) × period`. INFERRED: the trigger is at TrigPos within the displayed window, and AdjAddr(0) is the DLL's measured software alignment offset (default 20).
- **ETS** (out29.dll GetTrigStat 0x1000a010, CONFIRMED structure):
  1. capture arms a normal real-time acquisition with extra length. GetTrigStat polls status.
  2. On each trigger it reads the shot into the UCP work buffers (FUN_10004fd0, FUN_10009130). The hardware's trigger fine phase per shot is stored in `UCP+0x2400[i]`. The phase is binned into slot `s` (bins of width 25 = local_118, N slots = ETS factor).
  3. Each shot's samples are written at stride N into the frame (`frame[k·N + s]`) with running averaging `new = (old·n + x)/(n+1)`. The count is at `buffer+0xc0a03[s]`; an empty slot = 0.
  4. It then re-arms immediately (calls the capture core FUN_100079a0) and returns **8**.
  5. After 32 shots (local_110 = 0x20), or when all slots are filled, it copies the frame into the user buffers and fills empty slots (FUN_10007610).
  6. It smooths: for ClkRate 0..3 two passes of a 3-tap `(x[i−1]+x[i]+x[i+1])/3`; for ClkRate 4 one pass of `(x[i−1]+4x[i]+x[i+1])/6`.
  7. Logic samples are repeated N times (sample-and-hold). It sets `[UCP+0x68]=1` so that EndCapture does not read again, and returns **6**.
  - The app just loops `Do While tt <> 6`. A re-implementation must reproduce the phase measurement (wire protocol: lpt doc) and this binning.

---

## 4. Calibration

CONFIRMED from out29.dll FUN_100082f0 (decision) and FUN_10004300 (procedure). It is called from capture → FUN_100079a0 when `[UCP+0x41]==1`.

**When.**
- First capture after load (`[UCP+0x42] != 'U'`).
- `[UCP+0x3f1]==1` (app request).
- ≥ 600 s since the last check (`[UIP+0x94]`).
- Any channel's s_val ≠ last (`[UCP+0x54..0x5b]`).
- ClkRate changed while either the old or the new rate is outside 0..7 (moving between ETS rates does not recalibrate).
- One-channel mode changed.
- Disabled when `[UCP+0x52]==1`.

This matches the manual: "every time push 'GO' … first time and change rate every time" (B:L1487).

**Procedure (FUN_10004300).**
1. Clear `cal` (UIP+0x174..0x1b0). Set the relay bits 0x18 in shadows `[UCP+0x83..0x86]` and shift them out (FUN_10003160: 16-bit serial words, 50 ms settle) = **input relay to ground**. Wait 100 ms.
2. Set all 8 offset DACs to code 0x80. Run the clock at rate 0x14 (100 kSa/s). Capture and sum each ADC half (`[UIP+0x200..]`, 502-sample sums). Adjust `cal[idx] += round(sum/502) − 256` (FUN_100055d0; the two interleaved ADC halves summed, target 2×128). Repeat up to 5 times until no change (FUN_10004cb0).
3. Snapshot. Apply offset code 0xEA (234), capture (FUN_10005670), snapshot; apply 0x15 (21), capture, snapshot.
4. FUN_10005350 computes per ADC-half gain trims from the two-point difference and writes them to the hardware (addresses 0x400..0x1300 step 0x100, two per channel). Results go to `[UIP+0x320..0x344]`. Clear `[UCP+0x41]`.

**Storage:** UIP RAM only; recomputed each session. The DLL has no file I/O apart from vc_savedata/vc_loaddata (imports: fopen/fwrite/fread only there). INI keys `Adjaddr` and `MAdjaddr` are the trigger-alignment tolerance, not offset calibration (see `reports/app/ini-format.md`).

Kit/sample: "AdjAddr: not use" (input), "calibration trigger position tolerance" (output).

---

## 5. Files

### 5.1 `.dso` data (CONFIRMED, out29.dll 0x1000de30 / 0x1000ded0; the A&B manual prints the C source, AB:L751-784)

`vc_savedata(board_model, buf, length, file)` opens the file with `fopen(file, DAT_10010020)` (binary write) and writes **10 records of `length` bytes**. Record k starts at `buf + k·kk·1024`, where:

| kk | Models |
|---|---|
| 257 | 27, 28, 29, 42, 43 (64K-256K) |
| 513 | 38, 39 (512K) |
| 1025 | 34, 35 (1M) |
| board_model (vendor bug) | others |

`vc_loaddata(buf, length, file, position)` seeks to `length·position` and reads one record.
- The file has no header, no metadata and no channel identifiers. The record count is fixed at 10. The B app's "multi-window/timing" stores 10 consecutive captures (Data1-10).
- The B app saves one `.dso` per channel buffer group with a companion `.ini` ("loads a full data file (.dso), with a setting file (.ini) together", B:L639). Filters: "Dso Files (*.Dso)", "Cfg File (*.INI)".
- Text export: "Save Ch Data(text format) As" (*.txt), with Hexdecimal/Decimal/ASCII/Binary radix and "Unit(mv)". Excel export via `Excel.Application`.
- **[2904]** UNKNOWN whether A3/A4/buflogic1 go into separate .dso files (likely one file per buffer; the B app passes each buffer).

### 5.2 Settings INI

A VB `Print #` text format: a key line, then a value line (" 1 "), CRLF. Files: `Dso29xx.ini` (auto-load/save), `default.ini` (factory), user-chosen *.ini. The first line `Model=Dso29xx00` must match ("Model or Version not match!!"). Keys in order (B app string table plus the INI):

`AutoSavesetting=`, `AutoLoadsetting=`, window geometry (`dso29left/top/width/height`, `form2left/top`), per channel n = 0..3 {`Cp_val(n)`, `P_attn(n)`, `Div(n)`, `S_val(n)`, `VOffDex(n)`}, `TrigCh`, `Trigsource`, `TrigSlop(ACH0..7, chlogic, chlogic1..3)`, `TrigWd1A..4B`, `v_tshd..v_tshd4`, `Capture` (0 single / 1 normal / 2 auto), `Depth` (MemMode), `onechannel`, `Rate`, `Rate0..Rate4`, `ABuflen` (index), `tridelay`, `object`, `Zoom`, `Adjaddr`, `MAdjaddr`, cursor positions (`CursorA/B/T position`, `Screen position`, `V1/V2 position`, `Chname position`, `CursorT delay`), channel names and colours (`NAME_A1…`, `CHA1`, `BACKCHA1`, `Ch_D`, `User color`, `Scolor(541/542)`), `Trans32`, `Trans`, `Trigger word0`, `Trigger word1`, UI toggles (`PARA_TALL_WIDE check`, `tool bar`, `status bar`, `grid`, `time`, `sample`, `mnuInternal`, `mnurising`, `data2timing…`, `timingline/dot/linedot`, `thickness`, `interpolatefilter`, `timingpersistence`, …).

The large bulk section, which makes the file 33k-90k lines, is **logic-analyzer UI tables, not waveforms or calibration** (CONFIRMED by full parse):

| Section | B lines | A&B lines |
|---|---|---|
| Header and geometry | 1-16 | 1-16 |
| Analog channels | 17-58 (4 ch) | 17-102 (8 ch) |
| Trigger / acquisition | 61-134 | 105-170 |
| 4 "object" blocks (cursors, names, Ch_D) | 136-583 | 172-1739 |
| Colours, Trans, menu flags | up to 980 | up to 2136 |

After these come:
- `state` (bus groups);
- `statedis`: 1024 pattern→mnemonic records ("/read", "/WRITE", "RESET");
- `searchgroup`;
- 160 channel names;
- a 4801-value display-row table;
- `trigvoltage` (232);
- in the A&B files only, 512 sequencer steps and 512 trigger records of 86 lines each, plus serial and pod settings;
- 99 `spare` slots.

Bulk blocks have no keys, so they must be read by position. The A&B app writes the literal `Cp_val(ii)` etc. for all 8 channels (a vendor bug).

No per-range or per-channel calibration tables and no 12-bit values appear anywhere. This agrees with §4: calibration is RAM-only. Checks:
- `ABuflen` always equals `Depth` − 6.
- `S_val` 6 equals `Div` 3 + 3 × `P_attn` 1.
- `v_tshd` 30 gives 1.5 V.
- `CursorT delay` is 2^24 in B. In A&B it is 8000 in default.ini and 2^25 in Dso59xx.ini.

The full key-by-key table, the line numbers and the diffs are in **`reports/app/ini-format.md`** (helper agent; scripts and tables in `reports/app/ini/`). The A&B app adds `triglevel`, `trigseq`, `trigword`, `Trigger value/source/number/mode/edge/if/rate`, `Triglevelcount`, serial trigger keys, `LVDSMODE`, `pPodMode`, `allmemory`, `bnc`, `la2132mode`, ….

---

## 6. Call sequences

### 6.1 Startup (sample `MDIForm_Load`, confirmed against the B-app imports)
1. `GetVersionEx` → winversion (1 = Win9x direct I/O, 2 = NT/XP USB only; B-app strings "Windows 2000/XP. Interface: Usb2.0 support").
2. `FindHardware` (out29 order: `board_model, UIP, UCP, winversion`).
   - It probes USB first: Genesys VID 0x05E3 with PIDs 0x013C, 0x0185, 0x0181, 0x0180, 0x0182, 0x0183, 0x0184, 0x0186, 0x0187, 0x0188, 0x0189; then VID 0x3195 PID 0x0020; then VID 0x0010 PID 0x0100 (FUN_1000e360 calls).
   - Then LPT 0x3BC, 0x378, 0x278 (FindPort + FUN_10001150).
   - It performs the init writes, reads the ID bits (200 polls, stable ×6) → model, and sets threshold/offset DACs (250 / 4000).
   - board_model = 0 → demo mode.
3. The app configures the UI by model (number of channels, rate minimum: 2902_128 has min rate index 6 = no ≥1 G rep), then loads `Dso29xx.ini` if AutoLoad.
4. `PowerOn(UIP, UCP)`: imported by the B app, never called by the sample. INFERRED: called after FindHardware; the manual says "Waiting for control software turn on".

### 6.2 Run loop (sample "go" button, MDIForm1.frm L605-690)

```
TrigPos = trigger cursor
capture(all 34 args)                       ' sets everything, arms; may run auto-cal
loop while running:
   tt = 2: Do While tt = 2 : tt = GetTrigStat(...) : DoEvents : Loop        ' "Filling post_Trigger"
   start Timer3 = 200/400/800 ms (auto-trigger timeout by rate)
   tt = 3: Do While tt = 3 : if auto-timeout And mode=Auto: ForceTrigger : tt = GetTrigStat : DoEvents : Loop   ' "Waiting for Trigger"
   Do While tt <> 6 : tt = GetTrigStat : DoEvents : Loop                     ' "Trigger Filling Buffer" (ETS returns 8 here)
   EndCapture(all 34 args)                  ' reads data into buffers, writes AdjAddr()
   capture(all 34 args)                     ' re-arm immediately (pipelined)
   buffer2display + draw
   Single mode: stop
```

- Polling is a tight `DoEvents` loop with no sleep. The DLL's own hold-off (`[UIP+4]`) throttles it.
- A parameter change (`paraon = 1`) aborts the wait loops; the next capture applies it. Every capture call resends all settings: the DLL is stateless apart from UIP/UCP.
- The B-app status strings are "Filling Pre_Trigger", "Waiting for  Trigger", "Trigger Filling Buffer", "Getting data", "Completed".

### 6.3 Stop / shutdown
Stop just exits the loop; there is no DLL call. On exit: `PowerOff(UIP, UCP)` (sample `eexit_Click`, `MDIForm_Unload`).

---

## 7. Hardware facts from the manuals (details: `reports/app/manual-extract.md` §5)

- B series connects by parallel port, EPP or BPP ("prefer to EPP"), over an IEEE 1284 DB-25 M-F 125 cm cable. Direct port I/O is Win98/ME only. USB needs the separate "USB 2.0 Adapter" (Genesys, `gene.inf`, shared with LA-5000/DSO-25216). **No DB-25 or pod pinout appears in any manual.**
- Logic pod: 8 channels per pod plus grounds; DSO-2904 has 2 pods (D0-D7, D8-D15). D0 = external clock input. 200 kΩ ∥ 4 pF, ±50 V.
- Power 12 V DC (1 A for 2902, 2 A for 2904). The software powers the analog section on and off (PowerOn/PowerOff).
- A&B: USB only, 5.4 V/2.4 A or 6 V/3 A, 8 logic channels (2902A-M: D0-D3).

---

## 8. Open questions

1. Which B-app argument carries the trigger delay (16M/32M)? Check TrigPos > depth handling in FUN_100059b0, and the B app's `tridelay` use.
2. How the B app sets `[UCP+0x3e9]` (one-channel) and `[UCP+0x3f1]`. Confirm by finding writes to UCP element 1001 in dso29xx.exe.
3. MemMode/ABufLen values for 512K/1M/64K models in the B app.
4. The exact per-model ETS factor and bin width used by GetTrigStat for each rate (FUN_1000a010 switch at 0x1000a242/0x1000a586 not fully transcribed). Also FUN_10007610 fill algorithm.
5. Analog trigger level: confirm the B app passes the selected channel's level in TrigWd1A.
6. Dso59dll (A&B) argument mapping of `capture1` (40 args) and `GetTrigStat1_59` (49 args), and the sequencer/serial trigger encoding. A separate job if A&B hardware matters.
7. `softwareCapture` arg mapping (35 args), and the meaning of the three reads with control bits 0x40/0xC0/0x00 (the lpt doc should cover the registers).
