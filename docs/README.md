# Clock-Link DSO-29xx: preserved protocol documentation

Static reverse engineering of the vendor software for the Clock Computer Corp. ("Clock-Link") DSO-29xx
PC oscilloscope / logic analyzer, done 2026-12-20 without the hardware. Goal: a sigrok driver, with an
STM32F103 (Blue Pill) on the DB-25 instead of the vendor USB adapter.

The owner's unit: **B series DSO-2904** (4 analog channels, 16 logic inputs in two 8-bit pods), with the
external USB 2.0 adapter. Board model code 29 (256K), 39 (512K), 35 (1M) or 43 (64K); memory size not yet
checked.

## Documents

| File | Contents |
|---|---|
| [protocol-lpt.md](protocol-lpt.md) | Parallel port: the bus cycles as DB-25 pin levels, port/model detection, the device register map (`x6`..`xA` per board), the serial sub-buses (DACs, relays, trigger word, trigger position, timebase synthesizer/divider), complete `capture()` sequence, status polling, power, readout and ADC interleave, calibration, timing, STM32 emulation advice. |
| [protocol-usb.md](protocol-usb.md) | The Genesys USB-to-EPP adapter: device open and VID/PID, usbscan IOCTLs and the USB SETUP packets they become, bridge register map (0x82..0x8E), how each call site maps onto the LPT operations, bulk readout, the GENEUSB.SYS / EPP2USB.DLL / INF stack, performance model and verdict. |
| [app-semantics.md](app-semantics.md) | Everything above the wire: DLL API (all exports and signatures, UIP/UCP state arrays), model table, V/div, ClkRate and memory enums, trigger word encoding, logic threshold, raw code → volts, ETS (repetitive sampling) assembly, calibration triggers, `.dso` and INI formats, the app's call sequence. |
| `text/` | Text versions of the vendor DLL doc and the manuals. |

Evidence (REA/Ghidra output, decompiles, scripts) is in `../reports/{lpt,usb,app,first,verify}/`.
The analysed Ghidra programs with ~70 renamed functions are in `../home-lpt/ghidra-checkpoints/`.

Not in git (rebuild them): `../setup-tools.sh` downloads and verifies Ghidra, the JDK and Node and installs REA
into `tools/`; `../extract-input.sh` rebuilds `input/` from the vendor archives kept in `downloads/vendor/`.
All analysis runs through `../sandbox.sh` (bubblewrap, no network). Set `SANDBOX_HOME=home-lpt` to reuse the
annotated checkpoints.

## The short version

- **Interface.** The instrument speaks only the parallel port. Every write is an address cycle (data = register,
  nSelectIn pulse: control 0x0C → 0x04) followed by a data cycle (data = value, nAutoFd pulse: 0x06 → 0x04);
  that is an EPP address + EPP data write in signal terms. Reads are either SPP (control 0x26, read D0-7) or an
  EPP data read. nInit is the power switch (high = on); Busy reports trigger / acquisition done.
- **Registers.** Five per board: `x6` read, `x7`..`xA` write, at 0xA6.. for board 0, 0xB6.. for board 1
  (0xC6/0xD6 for 6/8-channel units). One board = 2 analog channels + one 8-bit logic pod, so the 2904 is
  boards 0 and 1. DACs, relays, trigger and timebase are shifted in serially through these registers.
- **USB adapter.** A Genesys GL64x-class USB-to-EPP bridge in the adapter. Vendor control requests
  (bmRequestType 0x40/0xC0, bRequest 0x0C for 1 byte / 0x04 for more, wValue = bridge register): 0x83 takes
  queued (register, value) pairs, 32 per transfer; 0x86/0x88 are printer status/data; sample memory streams
  through bulk IN after an 8-byte setup on 0x82 (≤ 0xF000 bytes per setup). Reads over USB come back XORed
  with 0xC0.
- **Readout.** Each analog channel is two interleaved ADC halves read as separate blocks, each with its own
  256-entry calibration table built by auto-calibration (inputs grounded): this is why raw USB captures do not
  match the vendor display without that table. A 2904 reads 6 × depth bytes per capture.

## Is the original USB adapter good enough?

**Yes. It does not cripple the official software.** Sample data moves in bulk bursts and register writes
are batched, so over USB 2.0 the adapter is about as fast as a real EPP port, and on USB 1.1 still about
1 MB/s. What makes large captures slow (≈ 6-13 s for a full 1M four-channel capture) is that the
software reads the whole memory of every enabled channel on every capture, on any interface. USB is
clearly worse only for status polling (2 round trips per read) and roll mode (≈ 16 round trips per point).
A real parallel port is not needed. On 2000/XP the DLL disables its own LPT path anyway, so there the
adapter is the only interface that works.

Consequence for the STM32: a Blue Pill has full-speed USB only (~1 MB/s), similar to the adapter on USB 1.1.
Do the polling and wait-for-trigger in firmware, batch writes, stream reads as bulk, and read only the
channels and depth actually requested. That matters more than raw link speed. Because the
instrument is an ordinary parallel-port device, the MCU can also simply mimic the adapter's register-level
protocol, so the DB-25 cycles in protocol-lpt.md §1.5 are all the firmware needs.

## Verification done on the merged result

Checked independently with REA (Ghidra 12.2) in a separate Ghidra home (`reports/verify/`):

| Claim | Result |
|---|---|
| out29.dll contains exactly one `IN` (0x1000101c) and one `OUT` (0x1000112a); all port I/O goes through them | confirmed |
| Address cycle = data, ctrl 0x0C, ctrl 0x04; data write = data, ctrl 0x06, ctrl 0x04; USB mode passes (reg, value) to the USB back end instead (`dev_set_addr` 0x10001560, `wr_reg_x7` 0x100012f0) | confirmed |
| GENEUSB.SYS WriteRegisters builds URB_FUNCTION_VENDOR_DEVICE, bmRequestType 0x40, bRequest `len<2 ? 0x0C : 0x04`, wValue = uOffset, wIndex = uIndex (0x106aa, decompiled with no prior annotations) | confirmed |
| USB reads are XORed with 0xC0 (out29.dll 0x1000e410, 0x1000e4e5) | confirmed (instruction present in the USB read functions) |
| FindHardware argument order in out29.dll differs from the kit's OUT.dll | found independently by two jobs (lpt, app) |

The three docs were written by separate analysis jobs and agree on the model codes, the bridge register map,
the board layout and the readout volume.

## Open questions (merged)

Static analysis cannot settle these. Most can be answered with the hardware and a logic analyzer on the
DB-25 while the original adapter is driven from Linux (Linux side: libusb with the SETUP packets above).

1. Whether each queued (address, value) pair on bridge register 0x83 is one EPP address cycle plus one EPP
   data cycle (very likely; the LPT code does exactly that).
2. Bridge registers 0x8C / 0x8E (probably a USB 1.1/2.0 flag) and whether address 0xFF is special
   (PowerOn/PowerOff send `(0xFF, ctrl)` pairs over USB, to drive nInit).
3. Why GetTrigStat tests bit 0x40 on USB but 0x80 on LPT (related to the 0xC0 inversion of Busy/nAck).
4. Meaning of some control bits: `x7` bits 0/1, `x9` bits 1/4, `xA` bits 4:2.
5. Whether the device counts both edges of nStrobe in SPP readout.
6. The chips behind the 22-bit synthesizer word, the 0x6C/0x6E divider writes and the 3 × 12-bit DAC frame
   (open the case and read the part numbers).
7. App level: which argument carries the trigger delay; how the B app sets the one-channel flag
   (UCP 0x3e9) and calibration request (0x3f1); memory-mode values for the 512K/1M/64K models; ETS bin
   settings; `softwareCapture` arguments; the A&B (`Dso59dll.dll`) sequencer encoding (not needed for a
   B-series unit).
8. The bridge's own EPP cycle time and the bulk endpoint address (read the adapter's USB descriptors with
   `lsusb -v` when the hardware is out).

## When the hardware comes out of the box

1. Note the exact model label and memory size (picks the board_model code).
2. Open the USB adapter: read the bridge chip marking (GL640/GL641?), confirm it is a pure USB-EPP bridge.
3. `lsusb -v` with the adapter: VID/PID (05E3:xxxx or 3195:0020), endpoints.
4. With the adapter on Linux (libusb, no driver needed), replay FindHardware's detection sequence from
   protocol-usb.md §2.5 and protocol-lpt.md §3 and read back the model ID. This validates the whole stack
   before any firmware is written.
5. Then build the STM32 version on the zip-usb-bridge hardware layout (same pins and series resistors).
