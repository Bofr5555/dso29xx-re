# Clock-Link DSO-29xx reverse engineering

Goal: get the DSO-29xx working with sigrok, with an MCU (STM32F103 Blue Pill, 5 V-tolerant,
as in ~/prog/zip-usb-bridge) driving the DB-25 EPP port directly instead of the vendor USB adapter.

## Owner's unit
DSO-29xx **B series, DSO-2904**: 4 analog channels + 16 logic inputs (2 logic pods). Board model code 29
(256K), 35 (1M) or 39 (512K) — memory size not yet known. Uses the external USB 2.0 adapter that plugs into
the DB-25: the Genesys USB-EPP bridge is in that adapter; the instrument is parallel-port only. The STM32
replaces the adapter.

## Environment (2026-12-20)
- `sandbox.sh` — bubblewrap: no network, `tools/` and `input/` read-only, only `home/ reports/ tmp/` writable.
  `sandbox.sh --install-network ...` = network on + `tools/` writable (installs only).
- tools/: rea-agents 7.2.0 (npm), Node v26.15.1 (LTS, npm 12.2.3), Ghidra 12.2 (sha256 verified),
  Temurin JDK 25.0.5.1+2 (sha256 verified). `rea doctor --provider ghidra` = healthy.
- Usage: `./sandbox.sh rea analyze /analysis/input/<file> --provider ghidra --json`
  `./sandbox.sh rea decompile-all /analysis/input/<file> --provider ghidra --output /analysis/reports/<dir>`
- downloads/vendor: Elmark archive (SHA256SUMS). input/: extracted copies (CAB/zip unpacked).

## Files of interest
- `input/dso29xxb/DSO29XXDLL/DSO29DLL_cab/Module1.bas` — VB6 declares for OUT.dll: FindHardware, PowerOn/Off,
  ForceTrigger, capture, GetTrigStat, EndCapture, buffer2display (full parameter lists: ClkRate, TrigCh, TrigSlope,
  TrigWd1A..4B, v_tshd1..4, cp_val, p_attn, TrigPos, VOffDex, ClkSource, ...). Plus Form*.frm sample usage.
- `dso29xxdll.doc` — DLL documentation (not yet read).
- `OUT.dll` (DLL kit), `out29.dll` (DSO-29xx B app), `out79.dll` (A&B app) — hardware access, MFC, x86.
- `EPP2USB.DLL`, `GENEUSB.SYS` — Genesys Logic USB-EPP bridge (Win98 path).

## Findings so far
- USB adapter: Genesys Logic bridge, VID 05E3 / PID 0020.. ("USB2.0 Link"), also VID 3195 PIDs 0020-0024.
  Driver binds as Windows still-image class (usbscan).
- out29.dll has two back ends:
  - LPT: raw x86 `in`/`out` (wrapper FUN_10001010 = inp). Win9x only.
  - USB: usbscan IOCTLs on the opened device:
    0x8000200C IOCTL_READ_REGISTERS, 0x80002010 IOCTL_WRITE_REGISTERS (byte register address + value =
    EPP-style register accesses tunnelled as vendor control requests), 0x80002018 GET_DEVICE_DESCRIPTOR
    (VID/PID check), 0x80002000 GET_VERSION; bulk data via ReadFile.
  => The scope protocol is EPP-register level; the USB path mirrors it. An MCU on the DB-25 only needs the
     EPP address/data read/write cycles plus the register map and capture sequence.
- Reports: reports/first/ (overviews, decompile-all of out29.dll and OUT.dll).

## Status 2026-12-20 (later)
Protocol documentation done: see `docs/README.md` (index, verdict on the USB adapter, verification,
merged open questions, hardware checklist) and docs/protocol-lpt.md, protocol-usb.md, app-semantics.md.
Job briefs in `jobs/`. The list below was the original plan.

## Next (original plan)
1. Map inp/outp call sites -> EPP address/data register semantics (base+3 = EPP addr, base+4 = EPP data?).
2. Recover the register map and sequences for FindHardware, PowerOn, capture/GetTrigStat/EndCapture.
3. Read dso29xxdll.doc + VB sample for parameter meanings; cross-check with the B manual (92 pages).
4. Write the protocol spec, then MCU firmware (reuse zip-usb-bridge pp_hal) + libsigrok driver.
