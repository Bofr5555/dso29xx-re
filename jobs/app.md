First read `jobs/common.md` and `NOTES.md`. Your job name is `app` (SANDBOX_HOME=home-app SANDBOX_TMP=tmp-app, write to `reports/app/`).

# Task: document the application-level semantics of the DSO-29xx software

Output: `docs/app-semantics.md` (plus supporting evidence in `reports/app/`).

The hardware DLL API (OUT.dll / out29.dll / out79.dll) is called from VB6 programs. Other jobs document the
wire protocol (`lpt`, `usb`); you document everything ABOVE it that a sigrok driver needs to get correct
behaviour and correctly scaled data.

Sources:
- VB6 sample SOURCE: `input/dso29xxb/DSO29XXDLL/DSO29DLL_cab/` (`Module1.bas`, `Form1.frm`, `Form2.frm`,
  `MDIForm1.frm`, `dso29xx_DLL.vbp`) and `docs/text/dso29xxdll.txt` (the DLL documentation).
- The real apps (compiled VB6, native code; analyze with REA/Ghidra, plus `inspect-file-strings`):
  `input/dso29xxb/dso29xx_cab/dso29xx.exe` (B series) and `input/dso29xxa_b/dso79xx_cab/dso79xx.exe`
  (A&B series). VB6 native code is hard to decompile: focus on the Declare'd DLL calls (import/thunk
  references to out29.dll/out79.dll exports), the constant tables fed into them, and the strings.
- INI files: `Dso29xx.ini`, `default.ini`, `Dso59xx.ini`.
- Manuals in `docs/text/` (users_manual_dso29xxb.txt 92 pages, users_manual_dso-29xxa_b.txt,
  DSO29xxAB.txt, dso-29xx.txt spec sheets, readme files).
- Exported API of each DLL (use `inspect-native-exports` on OUT.dll, out29.dll, out79.dll, Dso59dll.dll,
  la2232dll.dll, FFt.dll): full export lists and, from Module1.bas and the app imports, the signatures.

Recover and document:
1. Complete DLL API reference for OUT.dll and out29.dll (and differences in out79.dll): every export,
   argument list with types/order/calling convention (VB6 => stdcall), meaning of every argument and of
   the UIP(2048)/UCP(1023,1034,6) arrays (what the DLL stores in them: port address, calibration tables?),
   return values.
2. All enumerations with numeric values: board_model codes and the model table (channels, memory depth,
   max sample rate, bandwidth per model, also A&B models -G512/-G2/-M2), s_val volts/div codes, ClkRate
   codes -> actual sample period, MemMode, ABufLen, ClkSource, TrigCh, TrigSlope, trigger word format
   (TrigWd1A..4B: how the app builds them from the UI: edge/pattern/level/count/I2C/SPI/UART triggers,
   the 512-level trigger sequencer), v_tshd thresholds (logic threshold voltage formula), TrigPos,
   p_attn (probe attenuation), cp_val.
3. Data conversion: raw sample byte -> volts (offset/center code, codes per division, per s_val range),
   timebase -> seconds per sample, repetitive/equivalent-time sampling (20 GSa/s "repeat sampling") — how the
   app assembles ETS frames, if visible.
4. Calibration: the automatic calibration described in the manual (relay to ground, 12-bit DAC offset
   search, amplifier gain adjust): procedure, which API calls / arrays (VOffDex, AdjAddr, cp_val), where
   results are stored (INI keys? files?), and the INI file format with every key explained.
5. Saved data file format (.dso or similar) if the app writes one: layout, header fields.
6. Typical call sequence the app uses: startup (FindHardware, PowerOn, calibration), run loop (capture,
   GetTrigStat polling interval, EndCapture), stop, shutdown.
7. Anything the manual says about hardware limits, probe/pod pinouts, logic pod connector (DB-25?), power.
