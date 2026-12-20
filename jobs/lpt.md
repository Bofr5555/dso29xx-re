First read `jobs/common.md` and `NOTES.md`. Your job name is `lpt` (SANDBOX_HOME=home-lpt SANDBOX_TMP=tmp-lpt, write to `reports/lpt/`).

# Task: document the PARALLEL-PORT (LPT/EPP/BPP) protocol of the DSO-29xx completely

Output: `docs/protocol-lpt.md` (plus supporting evidence in `reports/lpt/`).

Primary target: `input/dso29xxb/dso29xx_cab/out29.dll` (newest B-series hardware DLL). Cross-check with
`input/dso29xxb/DSO29XXDLL/DSO29DLL_cab/OUT.dll` (DLL kit, documented API in `Module1.bas` and
`docs/text/dso29xxdll.txt`) and the 2007 `input/dso29xxb0070814/dso29xx_cab/out29.dll`; note differences.

The DLLs have two back ends: raw x86 `in`/`out` port I/O (Win9x, LPT) and a USB back end (usbscan
IOCTLs; another job documents that, but you must identify the dispatch point that selects LPT vs USB and
how the two map onto the same logical operations, so the docs line up).

Recover and document:
1. Port I/O primitives: every function doing `in`/`out` (wrappers like FUN_10001010), which port offsets
   (base+0 data, +1 status, +2 control, +3 EPP address, +4 EPP data, ECP regs ...) are used, and whether
   the device is driven in EPP mode (hardware EPP cycles via base+3/+4) or BPP/SPP bit-banged (control-line
   strobes on base+2). If both EPP and BPP paths exist, document both, with exact control-register values
   and order for each cycle (address write, data write, data read). This is what the MCU firmware must emulate:
   describe each bus cycle in terms of DB-25 signal levels (nStrobe/nAutoFd/nInit/nSelectIn, nAck/Busy/...).
2. Port discovery (FindHardware): which base addresses are probed (0x378/0x278/0x3BC...), how the model
   (board_model codes 27..41, 2500=32) is detected — exact register reads and expected values.
3. The device register map: every logical device register/address used, with what is written/read and the
   meaning (power, relays, attenuators/gain s_val, offset DACs (12-bit), clock rate selection ClkRate,
   memory depth MemMode, trigger words TrigWd1A..4B, thresholds v_tshd..4, trigger channel/slope/position,
   clock source, logic pod, calibration (cp_val, p_attn, VOffDex, AdjAddr), acquisition start/arm, status
   polling, force trigger, power on/off).
4. Full operation sequences for PowerOn, PowerOff, ForceTrigger, capture, GetTrigStat, EndCapture
   (ordered list of register accesses with values as functions of the parameters), including loops,
   waits, timeouts.
5. Data readout: how sample memory is read back (address counters, auto-increment, how many bytes, order of
   channels A1..A4 and logic D0..D15/31, interleaving of the two ADCs per channel, trigger-position /
   circular-buffer handling, how raw bytes are put into bufanalog0..3 / buflogic0..1), and any
   post-processing in the DLL (offset/gain correction, de-interleave, reorder) with exact formulas and
   tables. The sigrok mailing-list poster saw "two 512-byte blocks per channel that look like two
   interleaved ADCs" over USB and failed to match the app's output: solve that ordering if possible.
6. All lookup tables in .data/.rdata used by the above (dump them fully).
7. Timing: any delays, busy-waits, retry counts; estimate bus cycles needed for one capture at each depth.

Use REA throughout (search-instructions for IN/OUT mnemonics, xrefs to the wrappers, decompile each
caller, define types/rename functions as you go so later decompiles are readable). Put the renamed
function list (address -> name -> one-line role) in an appendix.
