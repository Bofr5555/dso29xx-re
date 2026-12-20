# DSO-29xx parallel-port (LPT) protocol

Static analysis of the Clock-Link DSO-29xx hardware DLLs. Nothing from the vendor package was run.

| DLL | Path | SHA-256 |
|---|---|---|
| **primary**: out29.dll, B series 2011 | `input/dso29xxb/dso29xx_cab/out29.dll` | `bd56942c…24f1ab` |
| out29.dll, 2007 build | `input/dso29xxb0070814/dso29xx_cab/out29.dll` | `63e129a5…b76b7fd` |
| OUT.dll from the DLL kit | `input/dso29xxb/DSO29XXDLL/DSO29DLL_cab/OUT.dll` | `cf666a4b…a15a4e` |

All addresses below are out29.dll (2011) addresses unless stated otherwise. Analysis used REA 7.2.0 with
Ghidra 12.2 (`search-instructions`, `instructions`, `read-bytes`, `decompile-all`, `annotate-native-function`).
The renamed decompile of out29.dll is `reports/lpt/out29.final.c` (per-function files in
`reports/lpt/out29_final_c/functions/`). Appendix A lists the function names.

Evidence tags:
- **[C]** CONFIRMED: read directly from code, with an address.
- **[I]** INFERRED: reasoned from the code but not stated by it.
- **[U]** UNKNOWN.

Bit notation: `xA[b]` is the shadow byte of device register `0xAA + 0x10*b` (board b = 0..3); x7, x8 and x9 work
the same way (section 4). `UCP[n]` and `UIP[n]` are the caller's work arrays: UCP is a byte array, and UIP is a long
array, so `UIP[n]` sits at byte offset 4n.

---

## 0. Summary for the MCU firmware and the sigrok driver

1. **The bus [C].** The instrument has an 8-bit register bus on the DB-25: an address cycle, a data write and a
   data read. Device registers are `0xA6..0xAA` for board 0, then `0xB6..0xBA`, `0xC6..0xCA` and `0xD6..0xDA` for
   boards 1..3. `x6` is read only; `x7`, `x8`, `x9` and `xA` are write only, and the DLL keeps shadow copies of
   them. Each "board" is a pair of analog channels plus one 8-bit logic pod. A DSO-2904 has boards 0 and 1.
2. **The LPT back end always writes by bit-banging [C]:**
   - Address cycle: data=addr, then ctrl `0x0C` (nSelectIn low), then ctrl `0x04`.
   - Data write: data=value, then ctrl `0x06` (nAutoFd low), then ctrl `0x04`.

   The EPP address port (base+3) and the EPP data port as a write target (base+4) are **never** used.
3. **Reads have three variants [C]:**
   - SPP mode (`UCP[0x22]=0`): ctrl `0x26` (bus input, nAutoFd low), then read base+0.
   - EPP mode (`UCP[0x22]=1`): read base+4, which is a hardware EPP data-read cycle (nAutoFd strobe and nWait
     handshake).
   - USB mode (`UCP[0x22]=3`): the Genesys bridge's EPP read (bridge register 0x84).
4. **Sample memory readout [C]:**
   - Select the source in registers xA, x8 and x9.
   - Set the address to `x6` of the board.
   - Read N/2 bytes per ADC half, two halves per analog channel. Each half lands on every second output sample.
   - Each read advances the device's address counter. In SPP mode the advance is an **nStrobe toggle** after every
     byte, with `xA` bit2=1. In EPP mode it is the EPP data strobe, with `xA` bit2=0.

   The USB adapter the owner uses takes the EPP-style path (`xA` bit2=0, one EPP data-read cycle per byte), so an
   MCU that emulates **EPP cycles** replicates the configuration that is known to work with the owner's unit.
5. **Status lines [C]:**
   - **Busy** (status bit7, read inverted) reports the trigger state and "buffer full", selected by `x9` bit0.
   - **Select** (status bit4) and **nError** (status bit3) are used only for presence detection.
   - **nInit** (ctrl bit2) is the **power switch** of the instrument: 1 = on.
6. **Raw bytes go through a 256-entry LUT [C].** There is one LUT per ADC half, 16 in total, built by a
   self-calibration that runs automatically on the first capture and then every 10 minutes (section 9). The DLL
   then smooths the data, and for equivalent-time (ETS) rates it reconstructs the waveform from many captures.

---

## 1. Port I/O primitives

### 1.1 The only IN and OUT instructions [C]

`rea search-instructions --mnemonic IN|OUT` over all 16816 instructions found exactly one of each:

| Instruction | Address | Function | Role |
|---|---|---|---|
| `IN AL,DX` (`EC`) | 0x1000101c | `lpt_inb(port)` @0x10001010 | returns `inb(port)` |
| `OUT DX,AL` (`EE`) | 0x1000112a | `lpt_outb(port,val)` @0x10001120 | `outb(port,val)` |

No INSB, OUTSB or string I/O is used. Every other function reaches the port through two function pointers:

- `DAT_100101b8`: **outb(port, value)**.
- `DAT_100101b4`: **inb(port)**.

### 1.2 Back-end dispatch [C]

The pointers are set in `FindHardware` @0x1000baa0:

| Condition | `outb` pointer | `inb` pointer | Back end |
|---|---|---|---|
| default (`winversion != 2`) | `lpt_outb` 0x10001120 | `lpt_inb` 0x10001010 | raw x86 port I/O (Win9x) |
| `winversion == 2` (NT/XP) | `nt_outb_nop` 0x10001110 (`ret`) | 0x10001000 (`mov al,1; ret`, bytes `b0 01 c3`) | no port access, so LPT detection fails on NT |
| USB bridge found and responding | `usb_outb` 0x1000e5b0 | `usb_inb` 0x1000e410 | Genesys USB-EPP bridge; `UCP[0x22]=3` |

`UCP[0x22]` is the **interface mode**. It is tested in every register helper:

| `UCP[0x22]` | Meaning | How it is set |
|---|---|---|
| 0 | LPT, SPP-style reads (bit-banged) | `detect_epp_read` 0x10001bf0: EPP read test failed |
| 1 | LPT, reads with hardware EPP cycles on base+4 | `detect_epp_read`: EPP read test passed |
| 3 | USB bridge | `FindHardware` after the USB loopback test |

`UCP[0x6a]==1` selects a fourth, legacy write path in `dev_set_addr` and `wr_reg_*`: `outb(1, addr)` and no
strobes. The DLL only ever clears this byte: FindHardware sets it to 0 in the USB branch and when a port is found.
**[U]** It is a dead path with no known use.

### 1.3 Port address table in UIP [C]

The ports are stored in UIP (FindHardware @0x1000bef4) as byte offset `UIP+0x74..0x90`, that is `UIP[0x1d..0x24]`:

| UIP index | Value | Used? |
|---|---|---|
| `UIP[0x1d]` | base+0 (data) | yes |
| `UIP[0x1e]` | base+1 (status) | yes |
| `UIP[0x1f]` | base+2 (control) | yes |
| `UIP[0x20]` | base+3 (EPP address) | **never read** |
| `UIP[0x21]` | base+4 (EPP data) | yes, reads only |
| `UIP[0x22..0x24]` | base+5..7 | never used |

OUT.dll (the kit) keeps the same table one long earlier, at `UIP+0x70..` (section 13).

`UCP[0x1d]` is the **control-register shadow**. Every control write goes through it.

### 1.4 Control and status register bits as used (SPP register semantics)

| Ctrl value | nStrobe (pin 1) | nAutoFd (pin 14) | nInit (pin 16) | nSelectIn (pin 17) | Dir (bit5) | Use |
|---|---|---|---|---|---|---|
| `0x04` | H | H | H | H | out | idle, power on |
| `0x00` | H | H | **L** | H | out | power off (PowerOff clears bit2) |
| `0x0C` | H | H | H | **L** | out | address strobe |
| `0x06` | H | **L** | H | H | out | data-write strobe |
| `0x26` | H | **L** | H | H | **in** | SPP data read (bus released, nAutoFd low) |
| `0x27` | **L** | **L** | H | H | in | SPP readout: nStrobe toggled per byte (`0x26`/`0x27`) |
| `0x05` | **L** | H | H | H | out | "nStrobe write" to the timebase divider (section 6.3) |
| `0x07` | **L** | **L** | H | H | out | init strobe in FindHardware; readout start strobe |
| `0xC4` | H | H | H | H | out | written once before FindPort (bits 6 and 7 unused, same as 0x04) |

Pin levels follow the standard PC LPT inversions: bits 0, 1 and 3 are inverted on the cable, bit 2 is not.

Status bits that are read:

| Bit | Pin | Use |
|---|---|---|
| bit7 (Busy, inverted by the PC) | 11 | trigger, "full" and readiness flags (sections 7 and 9) |
| bit4 (Select) | 13 | presence loopback (section 3.3) |
| bit3 (nError) | 15 | must be 1 for presence (section 3.3) |

### 1.5 Bus cycles of the LPT back end (what the MCU must emulate)

All three cycles below are **[C]** (code addresses in brackets). Time runs downwards. Each line is one port write or
read. "H" and "L" are DB-25 pin levels.

**(A) Address cycle**: `dev_set_addr(addr)` @0x10001560, used in modes 0 and 1.

```
out base+0 = addr                     ; D0-7 = addr
out base+2 = 0x0C ; UCP[0x1d]=0x0C    ; nSelectIn L  (nInit H, others H)
out base+2 = 0x04 ; UCP[0x1d]=0x04    ; nSelectIn H  -> address latched (rising edge or level) [I]
out base+2 = 0x04                     ; (shadow re-write, no level change)
```

**(B) Data write**: `wr_reg_x7`, `wr_reg_x8`, `wr_reg_x9` and `wr_reg_xA` @0x100012f0, 0x100013c0, 0x10001490,
0x10001220.

```
(A) with addr = 0xA7/A8/A9/AA + 0x10*board
out base+0 = value
out base+2 = 0x06 ; shadow 6          ; nAutoFd L
out base+2 = 0x04 ; shadow 4          ; nAutoFd H  -> data latched
out base+2 = 0x04
```

nStrobe (the EPP nWrite line) stays **H** during bit-banged writes. The device therefore cannot need nWrite low to
accept a write **[I]**. That is consistent with the USB adapter doing real EPP writes, where nWrite is low.

A "register write" is 8 OUT instructions: 4 for the address and 4 for the data.

**(C) Data read, mode 0 (SPP)**. This is the single read used by `read_id_reg` @0x10001e10, `probe_board_toggle`
@0x10001c30 and others.

```
(A) with addr = 0xA6/B6/C6/D6
out base+2 = 0x26                     ; PC bus -> input, nAutoFd L (device drives D0-7) [I]
out base+2 = 0x26
in  base+0                            ; data
(later code writes 0x04 to base+2 to end the cycle)
```

**(C') Data read, mode 1 (EPP)**: `in base+4` after the address cycle (A). The PC's EPP hardware does the
following:

1. Turns the bus to input.
2. Pulls nAutoFd (nDataStrobe) low.
3. Waits for Busy (nWait) to go high.
4. Samples D0-7.
5. Releases nAutoFd, then waits for nWait low.

The DLL never touches base+3, so **the address is always set by the bit-banged cycle (A), even in EPP mode [C]**.

**(D) Burst readout of sample memory**: `read_mem_block` @0x10003a10. See section 8.

Mode 0, per byte:

```
UCP[0x1d] |= 0x22   ; once before the loop -> 0x26
loop:
  UCP[0x1d] ^= 0x01  ; toggle nStrobe in the shadow
  v = in base+0
  out base+2 = UCP[0x1d] ; nStrobe toggles L/H on alternate bytes
```

So the first `in` happens **before** any control write. At that point ctrl is still `0x04` (bus driven by the PC),
so the first byte of every block is the PC's own latch **[I]**. The pipeline offsets in section 8.4 absorb this.

Mode 1, per byte: `v = in base+4` (one EPP read cycle). There are no control writes.

Mode 3 (USB): one bulk read of N bytes from address x6 (bridge register 0x82 plus ReadFile).

### 1.6 The USB back end mapped onto the same cycles

USB mode is documented in detail by the `usb` job. This is the mapping.

**Bridge registers.** EPP2USB.DLL export names
(`reports/usb/evidence_EPP2USB_exports.c`) identify the Genesys bridge registers:

| Register | Function |
|---|---|
| 0x83 | `GLWriteEPPAddressPort` |
| 0x84 | `GLReadEPPDataPort` |
| 0x85 | `GLWriteEPPDataPort` |
| 0x86 | `GLReadSPPStatusPort` |
| 0x87 | `GLWriteSPPControlPort` |
| 0x88 | `GLWriteSPPDataPort` |
| 0x82 | bulk-read command |

The register access uses IOCTLs `0x80002010` (write) and `0x8000200C` (read) with the register number in the first
byte of a 16-byte buffer (`usb_ioctl_*` @0x1000e060 and 0x1000e0b0).

**Writes [C].** `usb_outb(port,val)` @0x1000e5b0 **does not touch the bus immediately**:

- It appends the pair `(addr,val)` to a queue (`DAT_100101bc`, count `DAT_1002885c`).
- `addr` is the "port" argument itself when it is below 0x100. The register helpers pass the device address
  (`0xAA`, ...) directly in mode 3 (for example 0x10001220: `if UCP[0x22]==3: outb(0xAA+0x10*b, value)`).
- Real LPT port numbers such as `0x3BE` (the control port in PowerOn/PowerOff) become `addr=0xFF`.
- `usb_flush` @0x1000e600 sends the queue in chunks of 64 bytes (32 pairs) as a multi-byte write to bridge register
  0x83 (`usb_wr_bridge83_block` @0x1000e030). The bridge turns each pair into an EPP address write plus an EPP data
  write **[I]**. That is the same as LPT cycles (A)+(B).
- **[U]** Whether the bridge treats `addr=0xFF` specially, for example as a control-port write that would make
  PowerOn/PowerOff work over USB, is not visible in out29.dll.

**Single reads [C].** `usb_inb(port)` @0x1000e410:

- addr = `port` if port ∈ {0xA6,0xB6,0xC6,0xD6}, otherwise **0xA6**.
- It queues `(addr,0x00)`, flushes, and returns `bridge[0x84] ^ 0xC0`.
- So in USB mode a status-port read (GetTrigStat, calib_capture) is answered by **register x6's data byte**. Bits
  7 and 6 are inverted to mimic the PC status register: bit7=~Busy, and bit6 gets the same inversion **[I]**.
- Consequence **[I]**: the device presents its status flags on both the Busy pin **and** bit7 of register x6.

**Burst reads [C].** `usb_read_block(addr,n,buf)` @0x1000e4f0:

1. Flush the queue.
2. Write bridge register 0x83 = addr (EPP address write).
3. Send bridge register 0x82 with an 8-byte command `{00 00 00 00, n (LE32)}`.
4. `ReadFile` of n bytes, in chunks of at most 0xF000 (@0x1000e1a0).

The bridge performs n EPP data-read cycles **[I]**. There is no XOR on burst data.

**USB presence test [C]** (FindHardware @0x1000bce5). It is the same Select loopback as on LPT (section 3.3), but
over bridge registers:

1. `bridge[0x88]=0xFF` (SPP data). Read `bridge[0x86]` (status) twice. Bit4 must be 1.
2. `bridge[0x88]=0x00`, `bridge[0x86]`, `bridge[0x86]`. Bit4 must be 0.
3. Then `bridge[0x8C]` index 0x10 = 4 **[U]**, and a `bridge[0x8E]` read. Bit3 gives `UCP[0x3f0]` = 3 or 4.
4. Register `0xA8`=0xFF then 0x00, and a dummy read.

---

## 2. Device register map

Four identical register groups, one per board. Addresses are `base_b = 0xA0 + 0x10*b`.

| Address | Dir | Shadow | Write helper |
|---|---|---|---|
| `x6` (0xA6/B6/C6/D6) | R | none | (read) |
| `x7` (0xA7/B7/C7/D7) | W | `UCP[0x6f+b]` | `wr_reg_x7` 0x100012f0 |
| `x8` (0xA8/B8/C8/D8) | W | `UCP[0x73+b]` | `wr_reg_x8` 0x100013c0 |
| `x9` (0xA9/B9/C9/D9) | W | `UCP[0x77+b]` | `wr_reg_x9` 0x10001490 |
| `xA` (0xAA/BA/CA/DA) | W | `UCP[0x6b+b]` | `wr_reg_xA` 0x10001220 |

Registers 0xB7 and 0xBC also receive the FindHardware init pattern (section 3.4).

What `x6` returns:

- Burst sample data in readout mode.
- Board ID bits in "status" mode (section 3.5).
- Status flags (section 7).

### 2.1 Bit meanings

Each entry is CONFIRMED as "written like this by function X". The meaning is INFERRED unless stated.

**xA (`UCP[0x6b+b]`)**

| Bit(s) | Use (evidence) |
|---|---|
| 7:6 | **Source multiplexer.** Readout: `00` = even analog channel, `01` = odd channel, `11` = logic pod (`read_board` 0x10003240). Trigger: `00` = even channel, `01` = odd channel, `10` = logic pattern, `11` = not the trigger board (`set_trigger` 0x10008440). Presence test: bit6 is toggled and `x6` bit4 must follow (`probe_board_toggle`). Readiness: bit6 toggled and Busy must follow (`calib_capture` 0x10005670). |
| 5 | 0 while the timebase divider is programmed, 1 afterwards (`set_timebase` 0x10005ef0). Set by `set_trigger_position` before the shift. **[I]** gates the "divider bus" (x7 or nStrobe writes). |
| 4:2 | **Clock and readout path.** Readout: `100` (0x10) in modes 1 and 3, `101` (0x14) in mode 0 (`read_mem_block`, `readout_all_boards`, `softwareCapture`). Timebase: cleared (`&0xE3`) for divider rates; rev-2 boards also set 0x1C (ClkRate 11/13), 0x18 (12), 0x1C or 0x18 for models 42/43 (section 6). External clock: ClkRate 37 gives `(xA&0xEB)\|0x08`, 36 gives `(xA&0xEF)\|0x0C`. Trigger shifts: `(xA&0xE4)\|0x04`. **[I]** bit2 = "readout counter clocked by nStrobe" (SPP) rather than by the EPP strobe. |
| 1 | **Run / arm.** Arm sequence `xA&=0xFC` then `xA\|=0x02`: a rising edge starts acquisition (`capture_setup` tail 0x100079a0). Cleared on board 0 before readout (`readout_all_boards`). |
| 0 | Serial **data** line for the trigger-word and trigger-position shift registers (`shift_trigger_word` 0x10007500, `set_trigger_position` 0x100059b0). Set to 1 for ID and status reads (`read_id_reg`, GetTrigStat). Cleared before arm and readout. |

**x9 (`UCP[0x77+b]`)**

| Bit(s) | Use |
|---|---|
| 7 | **Force trigger, active low.** `ForceTrigger` 0x1000ba80: `x9[0]&=0x7F`. Also cleared during the trigger-word shift and at readout start. Set (`\|0x80`) when arming. |
| 6:5 | **Timebase select** from the ClkRate table (section 6): `00` = fastest synthesizer clock, `01` or `10` = divider modes, `11` = intermediate. Also `\|0x60` in `readout_all_boards`, `\|0x61` for ClkRate 36/37, `\|0x60` in `softwareCapture`. |
| 4 | Memory depth flag: set for MemMode 8 and 9 (128K and 256K), cleared for 6 and 7 (`set_trigger_position`). The trigger-word shift sets `x9\|=0x72` (bits 6, 5, 4, 1). |
| 3:2 | **Trigger slope.** Analog: rising (slope 0) = `(x9&0xFB)\|0x08`, falling = `(x9&0xF7)\|0x04`. Logic: `(x9&0xF3)\|0x80`, plus `0x0C` if the slope is nonzero (`set_trigger`). |
| 1 | Set during position and trigger shifts (`\|0x62`, `\|0x72`). Cleared at arm and after the position shift (`&0xFD`). |
| 0 | **Serial clock** for both trigger shift registers. Only board 0's x9 bit0 clocks them: 0 then 1, a rising edge per bit. **Status select** for Busy: 1 = "trigger seen" flag, 0 = "acquisition complete" flag (GetTrigStat 0x1000a010). Readout: `x9[b]&=0xFE` before each stream, `\|=1` after (`read_board`). |

**x8 (`UCP[0x73+b]`)**

| Bit(s) | Use |
|---|---|
| 7 | Chip select of the offset/threshold DAC, active low (`write_dacs` 0x10002930). Also forced to 1 by `dac_serial_write14`. |
| 6 | Serial **data** for: the DACs (MSB first, `write_dacs`); the 16-bit front-end relay register (`relay_shift_out` 0x10003160); the timebase serial words (`set_timebase`, `dac_serial_write14` 0x10002070). Also the divider-register select bit A, see section 6.3. |
| 5 | Serial clock for the timebase synthesizer words (0 then 1). |
| 4 | Serial clock for the relay shift register (`&0xAF` then `\|0x10`). |
| 3:1 | **ADC half select for readout**: `1100` (x8 low nibble = 0xC) = half 0, `0110` (0x6) = half 1 (`read_channel_2adc` 0x10003690, `read_board`). Cleared at arm (`&0xF1`). |
| 2 | Divider-register select bit B (section 6.3). Part of the half select above. |
| 0 | Serial clock for the DACs (0 then 1). |

During readout `x8 = 0xFC` (half 0) or `0xF6` (half 1), after `readout_all_boards` sets `x8 |= 0xFD`.

**x7 (`UCP[0x6f+b]`)**

| Bit(s) | Use |
|---|---|
| 0 | 1 while the trigger word is shifted (`write_trigger_word` 0x10007420). Also set for MemMode 7 and 8 (8K and 128K) on all boards by `set_trigger_position`. Cleared at arm (`calib_capture`). **[I]** selects which shift register x9 bit0 clocks, or a depth flag. |
| 1 | Set for some rev-2 timebase cases (ClkRate 12, 13 or 14 with models 42/43, section 6). Cleared (`&0xFD`) for divider rates. |
| other | Not used. In USB mode, address `0xA7` with xA bit5=0 is also the timebase divider data port (section 6.3). |

### 2.2 Board, channel and buffer mapping [C]

`readout_all_boards` @0x10004fd0 and `trigger_align` @0x10009130:

| Board | Even channel | Odd channel | Logic pod | `Trans[]` enables |
|---|---|---|---|---|
| 0 (0xA_) | A1 → `bufanalog0` | A2 → `bufanalog1` | D0-D7 → `buflogic0` | `Trans[0]`, `Trans[1]`, `Trans[0x24]` |
| 1 (0xB_) | A3 → `bufanalog2` | A4 → `bufanalog3` | D8-D15 → `buflogic1` | `Trans[2]`, `Trans[3]`, `Trans[0x25]` |
| 2 (0xC_) | A5 → (no export buffer) | A6 | logic → `bufs[38]` | `Trans[4]`, `Trans[5]`, `Trans[0x26]` |
| 3 (0xD_) | A7 | A8 | logic → `bufs[39]` | `Trans[6]`, `Trans[7]`, `Trans[0x27]` |

Notes on the table:

- The channel-to-buffer indirection is `UCP[0x9d+ch]`, which FindHardware sets to 0..7 (identity), so A1..A4 map
  to `bufanalog0..3` **[C]**.
- The `bufs[]` array is built on the stack by capture, EndCapture and GetTrigStat:
  - `bufs[0..3]` = the four analog buffers, or the internal `UCP+0x2800+0x100000*k` for ClkRate ≤ 7.
  - `bufs[36]` and `bufs[37]` = `buflogic0` and `buflogic1` (or `UCP+0x402800` and `UCP+0x502800`).
  - `bufs[30]` = `UCP+0x2400` (ETS phase table).
  - `bufs[38]` and `bufs[39]` are **uninitialised stack slots**. 6- and 8-channel models would write through
    garbage pointers **[C]**. This does not concern the DSO-2904.
- A board's stream is skipped if its `Trans[]` byte ≠ 1, unless calibrating (`UCP[0x41]==1`). The kit doc says
  "Trans: set 1 always".

Models per board count (`readout_all_boards`, codes per `docs/text/dso29xxdll.txt`):

| Boards read | Model codes |
|---|---|
| board 0 only | 27, 28, 34, 38, 42 |
| boards 0 and 1 | 29 (2904_256), 35 (2904_1M), 39 (2904_512), 43 |
| boards 0-2 | 30, 36, 40 |
| boards 0-3 | 31, 37, 41 |

---

## 3. Port discovery and model detection: `FindHardware` @0x1000baa0

Export signature in out29.dll **[C]**:
`unsigned char __stdcall FindHardware(unsigned char *board_model, int *UIP, unsigned char *UCP, int winversion)`.
The kit OUT.dll uses a different order: `(winversion, board_model, UIP, UCP)` (Module1.bas line 7, OUT.dll 0x1000a4e0).

### 3.1 Initialisation [C]

- `UIP[0x3f5]` (byte offset 0xfd4) = GetTickCount.
- `UCP[1000]=1` enables the LUTs.
- `UCP[0xaf]=0xFF` invalidates the timebase cache.
- `UIP[0x5b]` (byte offset 0x16c) = winversion.
- `UCP[0x9d..0xa4]=0..7` and `UCP[0xa5..0xac]=0..7`.
- `UIP[0x6e]=0` and `UIP[0x6f]=0x80400`.
- I/O pointers as in section 1.2. `UCP[0x3ef]=UCP[0x3f0]=0`.

### 3.2 USB first [C]

`usb_open` @0x1000e360 tries `\\.\Usbscan%d` (NT) or `\\.\Geneusb%d` (9x), for d = 0..126. It checks the VID and
PID with IOCTL 0x80002018 (NT) or 0x80002000 (9x). The PIDs tried, in order:

- 05E3:013C, 0185, 0181, 0180, 0182, 0183, 0184, 0186, 0187, 0188, 0189
- 3195:0020
- 0010:0100

If a device is found and passes the Select loopback (section 1.6), the result is `UCP[0x22]=3`, `UCP[0x3ef]=4`,
`UCP[0x6a]=0`, and the port table is filled with 0x3BC..0x3C3 (dummy values). Then:
`x8[0]=0xFF` → `wr_reg_x8(0)` → `x8[0]=0` → `wr_reg_x8(0)` → one `inb`. Otherwise the handle is closed.

### 3.3 LPT probe [C]

The order is **0x3BC, then 0x378, then 0x278**.

For each base:

1. `UIP[0x1d]=base`, `UIP[0x1e]=base+1`. `outb(base+2, 0xC4)`.
2. **FindPort**(base) @0x100015f0: `outb(base+2,4)`; `outb(base,0x55)`; `inb(base)==0x55`; `outb(base,0xAA)`;
   `inb(base)==0xAA`. This checks that the data latch reads back.
3. **lpt_loopback_test** @0x10001150 must return 1. It writes control through `UIP[0x1f]`, which is still the
   previous value: FindHardware sets base+2 only after the probe loop. On the first call that is whatever the caller
   left there (0 for a fresh VB array). When 0x378 is tried after 0x3BC failed, it is the value from an earlier
   call **[C]**. This is a DLL quirk. Consequences **[I]**:
   - Power is actually switched on by the `outb(base+2,0xC4)` above, since bit2 (nInit) is 1.
   - On a first call the `wr_reg_x9` writes below may strobe the wrong port, so the Select loopback must work
     without them. That suggests the data→Select echo is a passive property of the device.
   1. `PowerOn`: ctrl shadow `|=4`, out ctrl, **wait 50 ms** (`delay_ms(0x32)`).
   2. ctrl shadow = 4, out ctrl `0x04` twice.
   3. `x9[0] |= 1`, copy to `x9[1..3]`, write `x9[0..3]` (4 register writes).
   4. Repeat 4 times:
      - `outb(base,0xFF)`, `inb(base+1)` (discarded), `s=inb(base+1)`. Fail if `s&0x10 == 0`.
      - `outb(base,0x00)`, `s=inb(base+1)`. Fail if `s&0x10 != 0`.

      In other words, **Select (pin 13) must follow the data bus** (one data bit or the whole byte) while
      `x9.0=1` **[I]**.
   5. Finally `inb(base+1)&0x08` (**nError, pin 15**) must be 1.

Result: `UCP[0x3ef]` = 3 for 0x3BC, 1 for 0x378, 2 for 0x278. Then `UIP[0x1f..0x24]=base+2..base+7`.

**[C]** Because the port table is filled only after a hit, on failure base+2..7 are filled from the default
`iVar11=0x3BC`.

### 3.4 EPP-read detection and init pattern [C]

`detect_epp_read` @0x10001bf0:

1. `UCP[0x22]=0`.
2. `probe_board_toggle(0, portidx=0x21, hw_epp=1)`, that is, reads via **base+4**.
3. `UCP[0x22] = (result != 1)`, so 1 = EPP reads work.
4. Forced back to 0 if `UIP[0x1f]==0x3BE`. EPP is never used on 0x3BC, which cannot do EPP.

Then `UCP[0x20]=1` (found), `UCP[0x3f0]=2`. If `UCP[0x22]==1`: `UCP[0x20]=2`, `UCP[0x3f0]=1`.

Then a fixed init sequence on the raw port, modes 0 and 1 only **[C]** (0x1000bf8d..0x1000c060):

```
out data 0xB7 ×2
out ctrl 0x0C ×2   (nSelectIn L)
out ctrl 0x07 ×2   (nSelectIn H, nStrobe L, nAutoFd L)
out ctrl 0x0C ×2
out data 0xBC ×2
out ctrl 0x0C ×2
out ctrl 0x07 ×2
out ctrl 0x0C ×2   (control stays at 0x0C = nSelectIn L afterwards)
```

**[I]** This is an address cycle to 0xB7 plus a data strobe with value 0xB7, then the same for 0xBC, with nStrobe
also low during the data strobes. The purpose is unknown: a CPLD wake-up or reset.

### 3.5 Model detection [C]

**Step 1: read the board ID.** 200 iterations of `read_id_reg` @0x10001e10:

- `xA[0]|=1` and write `xA[0]`.
- USB: `x9[0]&=0xFE`, write, then `inb` (register 0xA6).
- Mode 0: `dev_set_addr(0xA6)`, ctrl `0x26` ×2, `in base+0`.
- Mode 1: the byte last captured by `probe_board_toggle` (`UCP[0x21]`).

The result goes to `UCP[0xb1]`. When `id&7` is equal 6 times in a row, these flags are latched:

| Flag | Value |
|---|---|
| `UCP[0x3ed]` | `id&4` |
| `UCP[0xad]` | `id&2` ("board revision": 0 = rev0, 2 = rev2) |
| `UCP[0x3f4]` | `id&8` |
| `UCP[0x3eb]` | `id&2` |
| `UCP[0x3f2]` | `id&1` |

**Step 2: count boards.** `count_boards` @0x10001ec0 (modes 0 and 1):

- ctrl `0x06` ×2, which leaves nAutoFd low.
- Then `probe_board_toggle(b, portidx, hw_epp)` for b = 3, 2, 1, reading base+0 in mode 0 or base+4 in mode 1.
- A board is present when, 10 times in a row, `xA[b]` bit6 = 1 gives `x6[b]` bit4 = 1 and bit6 = 0 gives bit4 = 0.
- Result: 4 if board 1 is present, else 6 if board 2, else 8 if board 3, else 2.

**[C]** The order of the tests means a unit with boards 1, 2 and 3 still returns 4. The model then becomes 29, 35
or 39, not 2906 or 2908 codes. This looks like a DLL bug; it does not affect the DSO-2904.

In USB mode `count_boards` toggles `xA[b]` bit6 with `x9[b].0=0`, reads register `0xA6+0x10*b`, and tests
**bit5**: it returns `+2` per board that follows the toggle 4 times.

The probe sequence per test, in mode 0:

1. `xA[b]|=0x41`, write `xA[b]`.
2. `x9[b]&=0xFE`, write.
3. `dev_set_addr(0xA6+0x10b)`, ctrl `0x26`.
4. `in`.
5. ctrl `0x04` ×2.

**Step 3: model code.** In `FindHardware` @0x1000c0c0:

```
m = 27 (dso2902_128); if (id&1) m = 28 (2902_256)
if count_boards()==4  m = 29 (2904_256)
if count_boards()==6  m = 30
if count_boards()==8  m = 31
if UCP[0xad] (id bit1 set):
   if !(id&8) && !(id&4) && !(id&1):  m = 42 ('*'); if count_boards()==4 m = 43 ('+')
   if  (id&1):                         m = 28; if count==4 m = 29
   if  (id&8) && !(id&4) && !(id&1):   m = 28; if count==4 m = 29
   if !(id&8) &&  (id&4) && !(id&1):   m = 38 (2902_512); if count==4 m = 39 (2904_512)
   if  (id&8) &&  (id&4) && !(id&1):   m = 34 (2902_1M);  if count==4 m = 35 (2904_1M)
```

`count_boards` is called again for every comparison, so each `count==N` is a fresh probe. The result goes to
`UCP[0xb0]`. `*board_model = m`, or 0 if no port was found.

- Models **42 ('*') and 43 ('+')** are not in the kit documentation. They use a different timebase table, step-1
  readout, 0x10000 instead of 0x20000 for the 128K depth, and halved and doubled trigger positions. **[I]** They are
  2-channel and 4-channel variants with 100 MS/s ADCs or no interleave.
- Code **33 (2902_64)** is never produced. The kit maps it to 27 (MDIForm1.frm:289).

### 3.6 After detection [C]

1. `UIP[0x80..0x97]` (byte offsets 0x200..0x25c) = 0xFB00 (initial ADC averages).
2. `set_timebase(model, UIP, UCP, ClkSource=0, ClkRate=10)`.
3. `calib_capture(0, model, 0, ClkRate=10, 0, UIP, UCP)`: a full 1K capture with forced trigger (section 9.3).
4. `UIP[0x71]=UIP[0x75]=UIP[0x72]=UIP[0x76]=4000` (offset DAC codes, boards 0 and 1).
5. `write_dacs(UIP,UCP,0xFA,0xFA,0xFA,0xFA)` (thresholds).
6. `usb_flush`.

---

## 4. Serial sub-buses inside the device

All of these are bit-banged through the register writes of section 1.5(B). Each "bit" costs 2 or 3 register
writes, which is 16 or 24 LPT OUTs.

| Function | Bits | Data line | Clock | Frame | Order |
|---|---|---|---|---|---|
| `write_dacs` 0x10002930 | 3 × 12 per board | `x8[b]` bit6 | `x8[b]` bit0: 0 then 1 per bit | `x8[b]` bit7 low for all 3 words, then 0 then 1 | MSB first |
| `relay_shift_out` 0x10003160 | 16 per board (`UCP[0x83+b]<<8 \| UCP[0x8b+b]`) | `x8[b]` bit6 | `x8[b]` bit4: written 0 together with the data bit, then 1 | none; written only if it changed versus `UCP[0x87+b]`/`UCP[0x8f+b]`; then **50 ms** delay | MSB first |
| `dac_serial_write14` 0x10002070 | 14 (constants 0x1E05, 0x1E04, 0x1E00) | `x8[0]` bit6 | `x8[0]` bit5: 0 then 1 | `x8[0]` bit7 = 1 | **LSB first** |
| synthesizer word (in `set_timebase`) | 22 (+ stuffing) | `x8[0]` bit6 | `x8[0]` bit5 | after three consecutive 1 bits an extra 0 bit is inserted | LSB first |
| prescaler (in `set_timebase`, rev-2 boards) | 8 (`UCP[0x3ea]` = 1, 2 or 4) | `x8[0]` bit6 | `x8[0]` bit5 | none | MSB first |
| `shift_trigger_word` 0x10007500 | 17 | `xA[b]` bit0 | **`x9[0]`** bit0: 0 then 1 | `x7[b]` bit0 = 1 (via `write_trigger_word`) | MSB first (bit16 first) |
| `set_trigger_position` 0x100059b0 | 15 | `xA[0]` bit0 | `x9[0]` bit0: 0 then 1 | `x7` bit0 per MemMode | MSB first (bit14 first) |

Exact write sequences:

**`write_dacs(UIP,UCP,th1..th4)` [C]**

```
UIP[0x79+k] = (th_k*0xFFF)/0x50     ; k=0..3, i.e. v_tshd 0..80 -> 0..4095
nb = 1 if model in {42,27,28,38,34} else 2
for b in 0..nb-1:
  for j in (2,1,0):                 ; word order: threshold, even-ch offset, odd-ch offset
     w = UIP[0x79+b] (j=2) / UIP[0x71+b] (j=1) / UIP[0x75+b] (j=0)
     x8[b] &= 0x7F; wr x8[b]                       ; CS low
     12×: x8[b] = (w&0x800)? x8|0x40 : x8&0xBE      ; data (clears clock bit0 when data=0)
          wr x8[b]; x8&=0xFE; wr x8[b]; x8|=0x01; wr x8[b]; w<<=1
     x8[b] &= 0xFE; wr x8[b]
  x8[b] &= 0x7F; wr; x8[b] |= 0x80; wr                ; CS high -> latch
```

Only the low 12 bits of each word are shifted. 0xFA thresholds give `0x31FC`, of which `0x1FC` is sent.

**`relay_shift_out` [C]**

```
for b=0..3: w = UCP[0x83+b]<<8 | UCP[0x8b+b]
  if w != UCP[0x87+b]<<8|UCP[0x8f+b]:
    16×: x8[b] = (x8&0xAF) | (w&0x8000? 0x40:0); wr; x8|=0x10; wr; w<<=1
if any changed: delay 50 ms   (USB: flush first)
```

**`shift_trigger_word(word, b)` [C]**, called by `write_trigger_word`:

```
write_trigger_word:
  save xA[b], x9[b], x7[b], xA[0]
  x7[b] |= 1
  if UCP[0x3f3]==1 && UCP[0x41]==0: word |= 0x10000 else word &= ~0x10000
  x9[b] &= 0x7F
  shift_trigger_word:
    wr x7[b]; x9[b] |= 0x72; wr x9[b]
    xA[b] = (xA[b]&0xE4)|4; wr; xA[0] = (xA[0]&0xE4)|4; wr
    x9[0].0 = 0; wr; =1; wr; =0; wr; =1; wr            ; 2 dummy clocks
    17×: xA[b].0 = word bit16; wr xA[b]; x9[0].0=0; wr; x9[0].0=1; wr; word<<=1
  x9[b] |= 0x80; wr; x9[b] = saved|0x80; wr
  xA[b] = saved; wr; x7[b] = saved; wr; xA[0] = saved; wr
```

**`set_trigger_position` [C]**: section 5.6.

---

## 5. `capture()`: complete setup sequence

The export @0x10008830 has the 34 Module1.bas parameters. If ClkRate ≤ 7 it redirects the six buffer pointers to
`UCP+0x2800+0x100000*k` (`k=0..5`), except when `ClkRate==7 && UCP[0x3e9]==1`. It then calls
`capture_setup` @0x100079a0.

### 5.1 `capture_setup` [C], in order

1. If `UCP[0x3f1]==1`: `UCP[0x41]=1` (force recalibration), `UCP[0x3f1]=0`. `UIP[0x70]=ABufLen`.
2. Compute the ETS work length (only used to clear the ETS accumulators): N rounded per section 8.1, doubled if
   `UCP[0x3e9]`, plus the ETS margin. `UCP[0x67]=1` for ETS rates.
3. `check_recalibration` @0x100082f0 sets `UCP[0x41]=1` when any of these holds, unless `UCP[0x52]==1`:
   - first call (`UCP[0x42]!='U'`, then set to 'U');
   - ≥ 600 000 ms since the last calibration (`UIP[0x25]`);
   - any `s_val[ch]` changed (copy in `UCP[0x54..0x5b]`);
   - ClkRate moved into or out of the 0..7 (ETS) group or changed within it;
   - `UCP[0xae] != UCP[0x3e9]`.
4. If the ETS group changed or recalibration is due: clear the ETS accumulators (`bufA1+0xC0A03`, 0x28 dwords) and
   the analog buffers around `UIP[0x6f]-0x50 .. +N`.
5. **Front end**: `set_frontend_relays(s_val, p_attn, cp_val)` builds `UCP[0x83..0x8e]` (section 5.2). It then
   calls `relay_shift_out`, which shifts only the boards whose word changed and waits 50 ms if any did. Then it
   copies `0x83..0x86` → `0x87..0x8a` and `0x8b..0x8e` → `0x8f..0x92`.
6. If `UCP[0x41]==1` (calibration due):
   1. ClkRate is clamped to 20 (100 kHz) if it is 36/37 or above 19.
   2. `set_timebase(..., clamped)`.
   3. `full_calibration(...)` (section 9).
   4. Restore the relay bytes and the s_val copy.
   5. `relay_shift_out`.
7. `set_timebase(model, UIP, UCP, ClkSource, ClkRate)` (section 6).
8. `UCP[0xae]=UCP[0x3e9]`.
9. **Offsets.** For the four channels i=0..3, with `v = VOffDex[UCP[0x9d+i]] ^ 0xFF`:
   `voff = (v<128 ? (v-128)*98 : (v-128)*99)/100 + 128`, then `calc_offset_dac(s_val, UIP, UCP, voff, i, p_attn)`
   (section 5.3).
10. `write_dacs(UIP, UCP, v_tshd, v_tshd2, v_tshd3, v_tshd4)`. **The DACs are re-written on every capture.** The
    relays are shifted only when their word changed (step 5).
11. `set_trigger(model, UIP, UCP, TrigCh, Wd1A..Wd4B, TrigSlope[TrigCh], ClkRate)` (section 5.5).
12. `set_trigger_position(model, TrigCh, ClkRate, TrigPos, UIP, UCP, MemMode)` (section 5.6).
13. **Arm**:

    ```
    m = x9[0] & 0x70; x9[2] = x9[3] = m; x9[1] = (x9[1]&0x8F)|m
    for b=0..3:
       x9[b] = (x9[b]&0xFD)|0x80; wr x9[b]      ; force-trigger released, bit1 = 0
       x8[b] &= 0xF1;             wr x8[b]      ; readout half-select off
       xA[b] &= 0xFC;             wr xA[b]      ; run=0, data=0
       xA[b] |= 0x02;             wr xA[b]      ; run=1 -> acquisition starts
    ```

14. If ClkRate is 36 or 37: `set_timebase(..., 11)` then `set_timebase(..., ClkRate)` again, after arming.
15. `usb_flush` (USB).
16. **Earliest-poll time**: `UIP[1] = GetTickCount + 1 + ns(ClkSource,ClkRate)*(TrigPos'+100)*1e-6` ms.
    - `TrigPos'` is TrigPos, halved if `UCP[0x3e9]` on non-42/43 models, doubled for 42/43.
    - The constant is a double at 0x1000f338: `-1e-06` (code at 0x10008218..0x1000826d).
    - If `UCP[0x3f3]==1` the wait is 0.
    - `ns()` is `clkrate_to_ns` @0x10004150 (table in section 10).

### 5.2 Front-end relay word: `set_frontend_relays` @0x10002b30 [C]

Initial values: `UCP[0x83..0x86]=0` and `UCP[0x8b..0x8e]=8`, or `0x80` if `UCP[0x3e9]==1`, with
`UCP[0x84..0x86]` cleared.

For each board b, the even channel is `ce=UCP[0x9d+2b]` and the odd channel is `co=UCP[0x9e+2b]`. Let
`r = s_val[c] - 3*p_attn[c]` be the effective range index. Valid r is 0..7 only, which means 10 mV..2 V/div at the
ADC input.

| r (eff. range) | even ch: `UCP[0x8b+b]` \|= | even ch: `UCP[0x83+b]` | odd ch: `UCP[0x8b+b]` \|= | odd ch: `UCP[0x83+b]` |
|---|---|---|---|---|
| 0 | 0x03 | `(&0xDF)\|0x40` | 0x30 | `(&0xFB)\|0x01` |
| 1 | 0x01 | `(&0xDF)\|0x40` | 0x10 | `(&0xFB)\|0x01` |
| 2 | 0x04 | `(&0xDF)\|0x40` | 0x40 | `(&0xFB)\|0x01` |
| 3 | 0x02 | `(&0xDF)\|0x40` | 0x20 | `(&0xFB)\|0x01` |
| 4 | none | `(&0xDF)\|0x40` | none | `(&0xFB)\|0x01` |
| 5 | 0x04 | `(&0xBF)\|0x20` | 0x40 | `(&0xFE)\|0x04` |
| 6 | 0x02 | `(&0xBF)\|0x20` | 0x20 | `(&0xFE)\|0x04` |
| 7 | none | `(&0xBF)\|0x20` | none | `(&0xFE)\|0x04` |

The table is implemented as four switch blocks, one per `p_attn` value 0..3, with case labels shifted by 3*p_attn.
Note r=3 falls through into the r=4 code for the 0x83 byte.

Coupling, from `cp_val[c]`:

| cp_val | Even channel | Odd channel |
|---|---|---|
| 0 (AC) | nothing | nothing |
| 1 (DC) | `0x83 \|= 0x80` | `0x83 \|= 0x02` |
| 2 (GND) | `0x83 = (&0x9F)\|0x10` | `0x83 = (&0xFA)\|0x08` |

Per-channel bit summary of the 16-bit relay word `(UCP[0x83+b]<<8)|UCP[0x8b+b]` **[I]**:

| Channel | Bits in `0x83` (high byte) | Bits in `0x8b` (low byte) | Low byte default |
|---|---|---|---|
| even | bit7 = DC, bit6/bit5 = ÷1 or ÷10 attenuator pair, bit4 = GND | bits 2:0 = gain select | bit3 = 1 (bit7 = 1 if `UCP[0x3e9]`) |
| odd | bit1 = DC, bits 0/2 = attenuator pair, bit3 = GND | bits 6:4 = gain select | |

After shifting, `UCP[0x87..0x8a]` and `UCP[0x8f..0x92]` hold the copies that were sent.

### 5.3 Offset DAC value: `calc_offset_dac(s_val, UIP, UCP, voff, idx, p_attn)` @0x100020e0 [C]

- idx 0..15. The channel is `c = idx mod 8`.
- The correction slot is `k = (idx>>1) + 8*(idx&1)`, so `corr = UIP[0x5d+k]` (byte offset 0x174+4k). This holds
  the calibration offset correction per (board, even/odd).

```
u = 2*voff + corr ; neg = (u<0) ; a = |u|*102
r = s_val[UCP[0x9d+c]] - 3*p_attn[c]      ; effective range (via the 4 p_attn tables)
UCP[0x5d+c] = 0
r==0: UCP[0x5d+c]=10; a/=306; base=0x123   r==1: =20; a/=306; base=0x123
r==2: =50; a/=153; base=0x247             r==5: a/=153; base=0x247
r in {3,4,6,7}: a=a*4/306; base=0x48E
code = neg ? base+a : (a>base ? 0 : base-a)
```

The code is stored by c:

| c | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| UIP index | `[0x71]` | `[0x75]` | `[0x72]` | `[0x76]` | `[0x73]` | `[0x77]` | `[0x74]` | `[0x78]` |

So the even channel of board b is `UIP[0x71+b]` and the odd channel is `UIP[0x75+b]`, which is what
`write_dacs` sends. `UCP[0x5d+c]` (10, 20 or 50) is the range code that `build_adc_lut` uses.

### 5.4 Threshold DAC

`UIP[0x79+b] = v_tshd_b*4095/80` with v_tshd 0..80, documented as "−1 V..3 V". Board 0 gets v_tshd, board 1 gets
v_tshd2, and so on.

### 5.5 Trigger: `set_trigger` @0x10008440 [C]

1. `write_trigger_word(0, board 0)` (clear).
2. `xA[0..3] &= 0x3F`.
3. Set the mux by TrigCh:

   | TrigCh | Trigger board tb | `xA[tb]` bits 7:6 | Other boards' bits 7:6 | Level |
   |---|---|---|---|---|
   | 0 / 1 | 0 | `00` / `01` | `11` | TrigWd1A |
   | 2 / 3 | 1 | `00` / `01` | `11` | TrigWd1A |
   | 4 / 5 | 2 | `00` / `01` | `11` | TrigWd1A |
   | 6 / 7 | 3 | `00` / `01` | `11` | TrigWd1A |
   | 36 / 37 (0x24/0x25, logic) | all | `10` on all boards | | pattern mode |

4. Write `xA[0..3]`.
5. Analog source (TrigCh 0..7):
   - `word = (TrigWd1A<<8) | 0xFF`. If `ClkRate ≤ 10`: `word &= 0xFEFE`.
   - `x9[tb] = slope==0 ? (x9&0xFB)|0x08 : (x9&0xF7)|0x04` (shadow only).
   - `write_trigger_word(word, tb)`.
   - **[I]** The high byte is an 8-bit level compared with the ADC samples; 0xFF is the compare mask.
6. Logic source (TrigCh 36/37): for each board k=0..3, with A = TrigWd(k+1)A and M = ~TrigWd(k+1)B (care mask,
   since B is "don't care" per the doc):
   - `word = ((A & M)<<8) | M`.
   - `x9[k] = (x9&0xF3)|0x80`, plus `|0x0C` if the slope is nonzero. Write `x9[k]`.
   - `write_trigger_word(word, k)`.
7. Bit 16 of every word = `UCP[0x3f3]==1 && UCP[0x41]==0` **[I]** (a special trigger mode set by the app).

### 5.6 Trigger position and memory depth: `set_trigger_position` @0x100059b0 [C]

**Computing the 15-bit word:**

```
p = TrigPos
if UCP[0x3f3]==1 && UCP[0x41]==0: final = p (raw)
if model in {42,43}: p *= 2 (p *= 4 if UCP[0x3e9])
div = ETS factor by ClkRate (table 10.2; 1 for non-ETS rates)
if UCP[0x3e9]==1 && UCP[0x3f3]==0: p /= 2
q = p/div + (UCP[0x3e9] ? 0x5A : 0x3C)
if model in {38,39} && MemMode==9: q += 0x80000      (uses q>>4 below)
v = q >> 2  (q >> 4 for models 34,35,38,39 with MemMode 9)
if model==27: hi = 0xFFFFFF00 else { v >>= 1; hi = 0xFFFFFF80 }
MemMode 6 (1K):  (hi = 0xFFFFFF00 for models 42/43)
MemMode 7 (8K):  x7[0..3] |= 1;            hi <<= 3
MemMode 8 (128K): x7[0..3] |= 1; x9[0..3] |= 0x10; hi <<= 7
MemMode 9 (256K): x7[0..3] &= ~1; x9[0..3] |= 0x10; hi = 0
(x7[0..3] bit0 and x9[0..3] bit4 are cleared first)
word = v | hi
```

So the word is a **post-trigger preset**. The high bits are ones and size the counter:

| MemMode | Counter size | Unit | Notes |
|---|---|---|---|
| 6 | 7 bits | 8 samples | 1K |
| 7 | 10 bits | 8 samples | 8K |
| 8 | 14 bits | 8 samples | 128K |
| 9 | 15 bits | 8 samples | 256K; 32 samples on 34/35/38/39 |

The +0x3C (60) samples compensate for pipeline delay **[I]**.

**Write sequence:**

```
for b=0..3: xA[b] |= 0x20; wr xA[b]; wr x9[b]; wr x7[b]
s9 = x9[0]; sA = xA[0]
x9[0] |= 0x62; wr; xA[0] = (xA[0]&0xE4)|4; wr
15×: xA[0].0 = word bit14; wr xA[0]; x9[0].0=0; wr; x9[0].0=1; wr; word<<=1
xA[0].0=0; wr; x9[0] |= 0x80; wr; x9[0] &= 0xFD; wr
x9[0] = s9|0x80; xA[0] = sA
for b=0..3: x9[b] &= 0xFD; wr x9[b]; xA[b] &= 0xFE; wr xA[b]
```

`calib_capture` uses `TrigPos = -1023` (0xFFFFFC01) with MemMode 6.

---

## 6. Timebase: `set_timebase(model, UIP, UCP, ClkSource, ClkRate)` @0x10005ef0 [C]

### 6.1 Outputs per ClkRate

| Output | Meaning |
|---|---|
| `x9[0]` bits 6:5 | timebase select |
| `pre` = `UCP[0x3ea]` | prescaler, 1, 2 or 4 |
| `syn` | 22-bit synthesizer word, rev-0 boards |
| `A1:A0` | first divider pair (local_14, local_10) |
| `B1:B0` | second divider pair (local_c, local_8; default 0x40:0x00) |
| `mode` | cVar2: 0 = divider, 1 = synthesizer only, 2 = two-stage divider |

**Rev-0 boards (`UCP[0xad]==0`), and rev-2 boards with standard models.** Rev-2 standard models use the same values
except where marked "rev2".

| ClkRate (doc name) | x9 bits 6:5 | pre | syn (rev0) / syn (rev2) | mode | A1:A0 | B1:B0 |
|---|---|---|---|---|---|---|
| 0,1,2,4,5,7,9 (20G,10G,5G,2G,1G,500M,250M) | 00 | 4 | 0x3D0128 / 0x3D0268 | 1 | none | none |
| 3,6,8 (4G,800M,400M) | unchanged | 1 | none | 0 | uninitialised | 40:00 |
| 10 (200M) | 00 | 2 | 0x178088 / 0x178128 | 1 | none | none |
| 11 (100M) | rev0 01, rev2 11 | 2 | 0x178888 / 0x178928 | rev0 1, rev2 0 | (rev2: uninitialised) | |
| 12 (50M) | rev0 01, rev2 11 | 2 | 0x0B0880 / 0x0B0920 | rev0 1, rev2 0 | | |
| 13 (20M) | rev0 01, rev2 11 | 1 | 0x129880 | rev0 1, rev2 0 | | |
| 14 (10M) | rev0 01, rev2 11 | 1 | 0x12A080 | rev0 1, rev2 0 | rev2: 40:00 | |
| 15 (5M) | rev0 01, rev2 11 | 1 | 0x12A880 | rev0 1, rev2 0 | rev2: 20:00 | |
| 16 (2M) | 10 | 1 | 0x129080 | 0 | 50:00 | 40:00 |
| 17 (1M) | 10 | 1 | 0x129080 | 0 | 28:00 | 40:00 |
| 18 (500k) | 10 | 1 | 0x129080 | 0 | 14:00 | 40:00 |
| 19 (200k) | 10 | 1 | 0x129080 | 0 | 26:00 | 40:00 |
| 20 (100k) | 10 | 1 | 0x129080 | 0 | 13:00 | 40:00 |
| 21 (50k) | 10 | 1 | 0x129080 | 0 | 09:80 | 40:00 |
| 22 (20k) | 10 | 1 | 0x129080 | 0 | 17:C0 | 40:00 |
| 23 (10k) | 10 | 1 | 0x129080 | 0 | 0B:E0 | 40:00 |
| 24 (5k) | 10 | 1 | 0x129080 | 0 | 05:F0 | 40:00 |
| 25 (2k) | 10 | 1 | 0x129080 | 0 | 08:E4 | 40:00 |
| 26 (1k) | 10 | 1 | 0x129080 | 0 | 04:72 | 40:00 |
| 27 (500) | 10 | 1 | 0x129080 | 0 | 02:39 | 40:00 |
| 28 (200) | 10 | 1 | 0x129080 | 2 | 02:39 | A0:00 |
| 29 (100) | 10 | 1 | 0x129080 | 2 | 02:39 | 50:00 |
| 30 (50) | 10 | 1 | 0x129080 | 2 | 02:39 | 28:00 |
| 31 (20) | 10 | 1 | 0x129080 | 2 | 02:39 | 4C:00 |
| 32 (10) | 10 | 1 | 0x129080 | 2 | 02:39 | 26:00 |
| 33 (5) | 10 | 1 | 0x129080 | 2 | 02:39 | 13:00 |
| 34 (2) | 10 | 1 | 0x129080 | 2 | 02:39 | 2F:80 |
| 35 (1) | 10 | 1 | 0x129080 | 2 | 02:39 | 17:C0 |
| 36 ('$') | (x9 \|= 0x61) | | | | | |
| 37 ('%') | (x9 \|= 0x61) | | | | | |

Notes on the table:

- **Rev-2 boards also get `xA[0] |= 0x1C`** for ClkRate 11 and 13, and **`xA[0] |= 0x18`** for 12.
- ClkRate 36 sets `xA[0]=(xA&0xEF)|0x0C`, ClkRate 37 sets `xA[0]=(xA&0xEB)|0x08`. Both then write `xA[0]` and
  jump to the common tail with nothing else set. **[I]** These are the external-clock modes. The kit doc lists
  `ClkSource` 3 and 4 for "external rising/falling", but out29 keys the hardware setting off ClkRate 36/37.
- **Combined mode** (`UCP[0x3e9]==1`) on non-42/43 models overrides every rate after the switch:
  `pre=4`, `syn=0x3D0268`, mode 1, x9 bits 6:5 = 00 (0x1000629f).

**Models 42/43, rev 2, `UCP[0x3e9]==0`:**

| ClkRate | x9 bits 6:5 | mode | A1:A0 | B1:B0 |
|---|---|---|---|---|
| 0-2, 4, 5, 7, 9, 10, 11 | 00 | 1 | none | none |
| 12-14 | 11 | 0 | uninitialised | 40:00 |
| 15 | 11 | 0 | 40:00 | 40:00 |
| 16 | 11 | 0 | A0:00 | 40:00 |
| 17 | 11 | 0 | 50:00 | 40:00 |
| 18 | 11 | 0 | 28:00 | 40:00 |
| 19 | 11 | 0 | 4C:00 | 40:00 |
| 20 | 11 | 0 | 26:00 | 40:00 |
| 21 | 11 | 0 | 13:00 | 40:00 |
| 22 | 11 | 0 | 2F:80 | 40:00 |
| 23 | 11 | 0 | 17:C0 | 40:00 |
| 24 | 11 | 0 | 0B:E0 | 40:00 |
| 25 | 11 | 0 | 11:C8 | 40:00 |
| 26 | 11 | 0 | 08:E4 | 40:00 |
| 27 | 11 | 0 | 04:72 | 40:00 |
| 28 | 11 | 2 | 04:72 | A0:00 |
| 29 | 11 | 2 | 02:39 | A0:00 |
| 30 | 11 | 2 | 02:39 | 50:00 |
| 31 | 11 | 2 | 04:72 | 4C:00 |
| 32 | 11 | 2 | 02:39 | 4C:00 |
| 33 | 11 | 2 | 02:39 | 26:00 |
| 34 | 11 | 2 | 04:72 | 2F:80 |
| 35 | 11 | 2 | 02:39 | 2F:80 |

`pre` is 2 for all rows.

**Models 42/43 with `UCP[0x3e9]==1`:**

- ClkRate 0, 1, 2, 3, 4, 5, 6, 7, 9, 10: x9 bits 6:5 = 01, mode 1.
- 11 and 13: bits 10, mode 0.
- 12: bits 10, mode 0.
- 14: bits 10, A=40:00.
- 15: bits 10, A=20:00.
- 16..35: as in the first table.
- `pre`=2.
- Rev-2 extras: ClkRate 11 gives `xA[0]=(xA&0xFB)|0x18`. ClkRate 13 gives `xA[0]|=0x1C` and `x7[0]|=2`. ClkRate 12
  gives `xA[0]=(xA&0xFB)|0x18` and `x7[0]|=2`. In `UCP[0x3e9]==0` mode, ClkRate 14 gives `xA[0]|=0x1C` and
  `x7[0]|=2`.

### 6.2 Write sequence (common tail @0x1000629f) [C]

1. `UCP[0x3ea]=pre`. Write `x9[0]` with the new bits 6:5.
2. If mode ∈ {0,2}: `xA[0]&=0xE3`, write `xA[0]`.
3. Save `b9=x9[0]`. `x9[0]|=0x60`, write.
4. **Rev-0 synthesizer.** Runs if `UCP[0xad]==0` and (`UCP[0xaf]!=ClkRate` or (`UCP[0xae]==1 && UCP[0x3e9]==0`)):

   ```
   dac_serial_write14(0x1E05)
   22× (LSB first): x8[0].6 = syn bit; wr x8[0]; x8.5=0; wr; x8.5=1; wr
        after 3 consecutive 1s: extra bit 0 (same 3 writes)
   dac_serial_write14(0x1E04)
   60× wr x8[0]                       ; delay
   dac_serial_write14(0x1E00)
   ```

   **[I]** The bit-stuffing after three 1 bits and the framing words are the programming protocol of an
   ICD2053B-class serial clock synthesizer. Decoding the fields as ICD2053B P/D/M/Q/I does not give clean ratios,
   so the field layout is **[U]**.
5. **Rev-2 prescaler.** Runs if `UCP[0xad]==2` and (cache miss or a `UCP[0x3e9]` change): 8× (MSB first)
   `x8[0].6 = pre bit; wr; x8.5=0; wr; x8.5=1; wr`.
6. `UCP[0xaf]=ClkRate`. `x9[0..3]=b9`, write `x9[0..3]`.
7. If mode ∈ {0,2}: the **divider programming**, section 6.3.

### 6.3 Divider programming [C]

The "nStrobe write", `NSW(v)`, is LPT only:

```
out data v; out data v; out ctrl 0x05; out ctrl 0x05; out ctrl 0x04; out ctrl 0x04
```

nStrobe goes low with nAutoFd high and nSelectIn high. **No address cycle.** The USB path instead does
`outb(0xA7, v)`, which is a normal write to register 0xA7. So **an nStrobe pulse is equivalent to writing 0xA7
while xA[0] bit5=0** **[I]**.

```
xA[0] &= 0xE3; x7[0] &= 0xFD; (rev-2 extras above); wr xA[0]
LPT: ctrl=0x04 ×2
x8[0] |= 0x44; wr x8[0] (×4 on LPT, ×1 USB)
xA[0] &= 0xDF; wr xA[0]
NSW(0x6C)                       ; control word for the first counter
x8[0] &= 0xBB; wr x8[0] (×4/×1) ; select bits 6,2 = 0,0
NSW(A1); NSW(A0)
x8[0] |= 0x44; wr (×4/×1)
xA[0] &= 0xDF; wr xA[0]
NSW(0x6E)                       ; control word for the second counter
x8[0] = (x8&0xFB)|0x40; wr (×4/×1) ; select bits 6,2 = 1,0
NSW(B1); NSW(B0)
xA[0] |= 0x20; wr xA[0]
```

**[I]** `x8` bits 6 and 2 act as A1/A0 of a programmable counter chip: (1,1) = control register, (0,0) = counter 0,
(1,0) = counter 2. 0x6C and 0x6E look like 8254-style control words. 0x6C and 0x6E both select counter 1 under
8254 SC bits (`01`), which does not match plainly, so the exact chip is **[U]**.

---

## 7. Status polling, force trigger and EndCapture

### 7.1 `GetTrigStat` @0x1000a010 [C]

Before anything else, `UCP[0x3ee]` ∈ {2,3,4,5} is a test hook:

- `x8[0..3] |= 6` (2), `0x0C` (3) or `4` (4), then write `x8[0..3]`, and return 0.
- 5: write `x8=0x55` on all boards, then `0xAA`, and return 0.

Normal path:

1. If `GetTickCount < UIP[1]`, return **0** (too early, see 5.1 step 16).
2. `xA[0] |= 1`; wr. `x9[0] |= 1`; wr. `mask=0x80`.
   USB: also `x9[0] &= 0xFE`; wr; and `mask=0x40`.
3. `s = inb(base+1)`. The USB equivalent is register 0xA6's byte ^ 0xC0.
4. If `s & mask` → return **3** (trigger not yet seen).
5. Otherwise `x9[0] &= 0xFE`; wr. `s = inb(base+1)`.
   - `!(s & 0x80)` → return **2** (triggered, post-trigger part still filling).
   - `s & 0x80` → **6** (buffer complete). `UCP[0x68]=0`.
   - For ETS rates (ClkRate 0..7, see 10.2) GetTrigStat itself does the readout, the accumulation and the re-arm,
     and returns **8** until enough phases are collected, then 6 with `UCP[0x68]=1` (section 8.6).

In LPT terms: with `x9.0=1`, **Busy low** (status bit7=1) = "waiting for trigger". With `x9.0=0`, **Busy low** =
"acquisition complete" **[C]** (the bit values) / **[I]** (the pin naming).

The documented return codes 0, 1, 4 and 5 ("pre-trigger") are never produced by out29.dll; it returns 0, 2, 3, 6
and 8.

### 7.2 `ForceTrigger` @0x1000ba80 [C]

`x9[0] &= 0x7F`; `wr_reg_x9(0)`. It is released at the next arm (`|0x80`).

### 7.3 PowerOn and PowerOff [C]

- **PowerOn** @0x100010e0: `UCP[0x1d] |= 4`; `outb(base+2, UCP[0x1d])`; `delay_ms(50)`.
- **PowerOff** @0x10002040: `UCP[0x1d] &= ~4`; same write; 50 ms.

The power switch is **nInit (pin 16), high = on**. Every later control write keeps bit2 set. On USB this becomes the
queued pair `(0xFF, ctrl)` **[C]**, and its effect depends on the bridge **[U]**.

### 7.4 `EndCapture` @0x10008c80 [C]

The buffer redirect is the same as capture. If `UCP[0x68]==0`:
`readout_all_boards(model, UIP, UCP, ABufLen, ClkSource, ClkRate, bufs, TrigCh, Trans)`, then
`trigger_align(...)` (section 8.6). Nothing is re-armed. The app calls capture again.

### 7.5 Typical host loop (kit sample MDIForm1.frm:620-679)

```
capture(...)
repeat: tt = GetTrigStat(...)          ; until 6 (or ForceTrigger after a timeout in auto mode)
EndCapture(...)
```

---

## 8. Data readout

### 8.1 Depth rounding [C]

`read_mem_block`, `trigger_align` and `GetTrigStat` round ABufLen to N:

| ABufLen | N |
|---|---|
| ≤ 0x400 | 0x400 |
| ≤ 0x2000 | 0x2000 |
| ≤ 0x20000 | 0x20000 (0x10000 for models 42/43) |
| ≤ 0x40000 | 0x40000 |
| ≤ 0x80000 | 0x80000 |
| larger | 0x100000 |

OUT.dll has no 0x80000 step: > 0x40000 gives 0x100000. N is doubled if `UCP[0x3e9]`.

MemMode and ABufLen per the kit doc:

| MemMode | ABufLen |
|---|---|
| 6 | 1024 |
| 7 | 8192 |
| 8 | 128000 |
| 9 | 256000 |

### 8.2 Sequence: `readout_all_boards` @0x10004fd0 [C]

```
x9[0] &= 0x7F; wr x9[0]
for b=0..3: xA[b] &= 0xFE; wr xA[b]; x9[b] |= 0x60; wr x9[b]
for b=0..3: x8[b] |= 0x04; wr x8[b]
            xA[b] = (xA[b]&0xE3) | (USB? 0x10 : 0x14); wr xA[b]   ; (mode 1 also gets 0x14 here)
            x8[b] |= 0xFD; wr x8[b]
xA[0] &= 0xFD; wr xA[0]                     ; run bit off
LPT only: ctrl=0x07 (out ×2), ctrl=0x06 (out ×2)   ; nStrobe pulse with nAutoFd low [I: counter reset/start]
for each board present (table 2.2): read_board(b)
```

### 8.3 `read_board(b)` @0x10003240 and `read_channel_2adc` @0x10003690 [C]

```
xA[b] &= 0x3E; wr xA[b]        ; mux 00 = even channel, data bit 0
x9[b] &= 0xFE; wr x9[b]; x9[0] &= 0xFE; wr x9[0]
read_channel_2adc(even buffer, sub=0)
x9[b] |= 1; wr
xA[b] = (xA[b]&0x3F)|0x40; wr  ; mux 01 = odd channel
x9[b] &= 0xFE; wr
read_channel_2adc(odd buffer, sub=1)
x9[b] |= 1; wr
[UCP[0x3e9]==1 && !calib: duplicate every even-buffer sample pair, see 8.5]
x8[b] = (x8&0xFD)|0x0C; wr     ; half 0
xA[b] |= 0xC0; wr              ; mux 11 = logic
x9[b] &= 0xFE; wr
read_mem_block(logic buffer, sub=2, half=0, offset=oL0)
x8[b] = (x8&0xF7)|0x06; wr     ; half 1
if model not 42/43: read_mem_block(logic buffer, sub=2, half=1, offset=oL1)
[UCP[0x3e9] duplication for logic]
x9[b] |= 1; wr
```

`read_channel_2adc(buf, sub)`:

```
x8[b] = (x8&0xFC)|0x0C; wr     ; half 0
read_mem_block(buf, half=0, offset=o0); UCP[0x3ec]=o0
x8[b] = (x8&0xF6)|0x06; wr     ; half 1
read_mem_block(buf, half=1, offset=o1)   (models 42/43: copy instead, see the note below)
```

For models 42/43 the second half is not read: the half-1 calibration averages are copied from half 0. Afterwards
the averages for the board are combined (section 9).

### 8.4 Interleave offsets (the "two interleaved ADCs") [C]

Within one ADC half, read i is stored at **`buf[start + offset + step*i]`**. `step` = 2, or 1 for models 42/43.
`start` = 0, or `UIP[0x6e]` for ETS. Reads per half = N/step, so for N=1024 that is **512 bytes per half**.

**Analog offsets (o0, o1) per ADC half** (`read_channel_2adc`):

| Condition, first match wins from the bottom | o0 (half 0) | o1 (half 1) |
|---|---|---|
| default | 0 | 1 |
| ClkRate 11..15 (100 MHz..5 MHz), not 36/37 | 3 | 2 |
| rev-2 board (`UCP[0xad]==2`), modes 1 and 3 (EPP, USB) | **1** | **0** |
| rev-2 board, mode 0 (SPP) | 0 | 1 |
| ClkRate 36/37, modes 1 and 3 | 3 | 2 |
| ClkRate 36/37, mode 0 | 2 | 3 |

OUT.dll (kit) does not depend on the mode here: rev-2 always gives (1,0) and 36/37 always gives (3,2).

**Logic offsets** (`read_board`): `oL0 = s + t0` and `oL1 = s + t1`, where:

| Term | Value |
|---|---|
| s | 4 for ClkRate 0..10; 5 for 11..15; 5 otherwise |
| t0 | 3; 4 for ClkRate 36/37 or 11..15; 3 for rev 2 |
| t1 | 4; 3 for ClkRate 36/37 or 11..15; for rev 2: 4, or 6 in mode 0 |

So the logic samples are shifted 7..11 positions relative to the analog samples. That is pipeline alignment of the
logic path.

**Conversion.** Analog bytes go through the LUT `UCP[0x400 + 0x100*(4*b + 2*sub + half)]`. Each ADC has its own
LUT: board b, sub = even/odd, half 0/1. **Logic bytes are stored raw** (`sub==2`). Bit i of `buflogic0[n]` is input
D(i). D8-D15 are in `buflogic1`.

**Answer to the sigrok list question [C]/[I].** Over USB, every analog channel arrives as two 512-byte blocks (1K
depth). They are the two ADC halves of that channel, read with the x8 low nibble = 0xC, then 0x6.

```
out[2*i + o0] = LUT(b,sub,0)[blockA[i]]
out[2*i + o1] = LUT(b,sub,1)[blockB[i]]
```

The offsets come from the table above. A rev-2 board read over USB or EPP uses (1,0): **block B is the even
samples**. At 100 MHz..5 MHz on rev-0 boards it is (3,2): the pair is swapped and shifted by one pair, and output
samples 0 and 1 keep stale data.

Without the per-half LUT, the two halves show different offset and gain. That is why a naive merge never matches
the vendor app. After the merge, `smooth_filter` (8.6) further modifies the samples.

The full order of bulk blocks for a DSO-2904 at depth N:

- Board 0: A1-half0, A1-half1, A2-half0, A2-half1, D0-7-half0, D0-7-half1.
- Board 1: A3-half0, A3-half1, A4-half0, A4-half1, D8-15-half0, D8-15-half1.

Each block is N/2 bytes. Blocks with `Trans[]` ≠ 1 are skipped.

### 8.5 `read_mem_block(buf, b, offset, sub, half)` @0x10003a10 [C]

1. If not enabled (`Trans` per table 2.2) and not calibrating: return.
2. LUT base = `0x400 + 0x100*(4b+2sub+half)` (`sub` 0/1). The calibration-sum target is
   `UIP[0x80+6b+3sub+half]`.
3. `xA[0] = (xA[0]&0xE3) | (mode 1 or 3 ? 0x10 : 0x14)`; `wr_reg_xA(0)`.
4. LPT: `dev_set_addr(0xA6+0x10b)`.
5. Read N/step bytes:
   - **Mode 0**: `UCP[0x1d] |= 0x22`. Per byte: `UCP[0x1d] ^= 1`; `v=in(base)`; `out(base+2, UCP[0x1d])`.
   - **Mode 1**: per byte `v=in(base+4)`.
   - **Mode 3**: `usb_read_block(0xA6+0x10b, N/step, UCP+0x50DC00)`.
6. Calibration mode (`UCP[0x41]==1`): the first 20 positions (10 reads) are discarded. The rest are summed.
   `UIP[target] = sum` (divided by 2 for models 42/43). With 512 reads, 502 samples are summed, so the average is
   `sum/0x1F6`.
7. In `UCP[0x3e9]==1` mode (`read_board`), after the even channel: `UCP+0x50DC00` gets `[odd[i], even[i]]` pairs,
   which are copied back over the even buffer (2N). For logic each byte is doubled.

### 8.6 Post-processing in the DLL (host side, no bus traffic)

These are **[C]** as listed:

- **`smooth_filter`** @0x10007610, applied to A1..A4 by `trigger_align` and by GetTrigStat (ETS). The threshold is
  3 for ClkRate ≤ 10, otherwise 2; GetTrigStat uses 5 for ClkRate ≤ 3, otherwise 3.
  1. ClkRate ≤ 11 only: a 5-tap pass on each interleave phase (`(4x+sum)/8` plus a slew limit `thr`).
  2. ClkRate ≤ 9: an 8-neighbour ±1 nudge.
  3. All rates: a 3-tap median-like smoothing when the local spread is < 4 or < 13.

  An exact port is in the decompile; the start offset is `UIP[0x6e]` when ETS.
- **`trigger_align`** @0x10009130: searches the data near the trigger position for the real trigger event.
  - Analog: crossing of level TrigWd1A.
  - Logic: the pattern `(A&~B)` under the mask `~B` on 1, 2 or 4 pods.

  It writes the found start index into `AdjAddr[0..7]` and `AdjAddr[0x24..0x27]`: default 0x14 (20); limits 0x97
  and 0xFA. The data is **not shifted**. `buffer2display` @0x10008b70 then copies 851 (0x353) samples from
  `buf + Displayaddress + AdjAddr[0]`. The ETS edge list lives at `UIP[0xd2..]`, its count in `UCP[0x2500]`.
- **ETS** (ClkRate 0..7, plus 9 and 10 in some tables): GetTrigStat reads each capture into internal buffers. It
  finds the trigger phase per capture (`UCP+0x2400[]`, `UIP[0xd2..]`) and accumulates each phase into
  `out[phase + k*F]`, using running averages weighted by a hit count at `buf+0xC0A03`. It repeats until `UCP[0x65]`
  reaches P passes, re-arming with `capture_setup` each time. At the end it linearly interpolates the gaps and
  smooths:
  - ClkRate ≤ 3: two passes of a 3-tap mean.
  - ClkRate 4: a (1,4,1)/6 kernel.

  It copies to `bufanalog0..3` and expands logic to F samples per byte. The factors F (`local_120`) and P
  (`local_110`) are in table 10.2.
- **`softwareCapture`** @0x10008e70 (roll or slow mode, separate export): per sample it waits a ClkRate-dependent
  number of ms, then reads x6 once each with the mux at odd, logic and even (raw, no LUT) and does 10 dummy reads.
  Its two ClkRate tables come from the caller's stack frame and could not be recovered from the decompile **[U]**.

---

## 9. Calibration (`UCP[0x41]==1`)

### 9.1 `full_calibration` @0x10004300 [C]

1. Clear the offset corrections `UIP[0x5d..0x60]` and `UIP[0x65..0x68]`.
2. Relays: `UCP[0x83..0x86] &= 0x18`, shift, wait **100 ms**. Then `|= 0x18` (**both channels GND**), shift.
3. `calc_offset_dac(voff=0x80)` for idx 0..7; `write_dacs`; 50 ms.
4. Up to 5×, while not converged: `auto_offset_calibrate` (9.2).
5. Repeat step 3, then once more `auto_offset_calibrate`.
6. Save the averages `UIP[0x80..0x97]` → `UIP[0x98..0xaf]` and the corrections.
7. `calc_offset_dac(voff=0xEA)` for idx 8..15; `write_dacs`; 50 ms; `calib_capture`. Save the averages →
   `UIP[0xb0..0xc7]`.
8. `calc_offset_dac(voff=0x15)` for idx 8..15; `write_dacs`; 50 ms; `calib_capture`. The averages are now in
   `UIP[0x80..]`.
9. Build 16 LUTs:

   ```
   build_adc_lut(UIP, UCP, 0x400+0x100*k,
                 a = mid-scale average,
                 span = avg(0x15) - avg(0xEA),
                 ref = channel mean,
                 ClkRate, range code UCP[0x5d+ch])
   ```

10. `UCP[0x41]=0`.

### 9.2 `auto_offset_calibrate` @0x10004cb0 [C]

1. `calib_capture`.
2. For each (board, sub): `adjust_offset_from_avg(sum_of_both_halves, ...)` @0x100055d0:
   `n = sum/0x1F6`, rounded with remainder ≥ 0xFC (0x3EC and 0x1F7 in combined mode). If `n != 0x100`:
   `corr += n - 0x100`. 0x100 corresponds to code 128 × 2 halves.
3. Converged when every board's mean/502 lies within 0x7E..0x82. Otherwise recompute all `calc_offset_dac` (voff
   0x80) and `write_dacs`, and set the "again" flag.

### 9.3 `calib_capture(ClkSource, model, TrigCh, ClkRate, TrigPos, UIP, UCP)` @0x10005670 [C]

1. Save `xA[0]` and `x9[0]`. `x9[0]|=1`; wr. `xA[0]&=0xFE`; wr.
2. **Readiness test**, LPT, 10×:
   - `xA[0]|=0x42`; wr; `out data 0`; `s=in status`. Bad if `s&0x80`.
   - `xA[0]&=0xBF`; wr; `out data 0`; `s=in status`. Bad if `!(s&0x80)`.

   So with `xA.6=1` Busy must be high, and with `xA.6=0` Busy must be low **[C]**. USB: `count_boards()==0` means
   bad.
3. `x9[1..3]=x9[0]`. `write_trigger_word(0, 0)`. `set_trigger_position(model, TrigCh, ClkRate, -1023, MemMode=6)`.
4. `xA[0]&=0xFE`; wr. `x9[0]|=0x80`; wr.
5. For b=0..3:

   ```
   x7[b]&=0xFE; wr
   x9[b]&=0xEF; wr
   x9[b]=(x9&0xFD)|0x80; wr
   x8[b]&=0xF1; wr
   x8[b]&=0xFB; wr
   xA[b]&=0xFC; wr
   xA[b]|=2; wr          ; arm
   ```

6. `xA[0]|=1`; wr. `x9[0]&=0x7F`; wr (**force trigger**).
7. If ready:
   1. `xA[0]|=1`; wr. `x9[0]&=0xFE`; wr. Deadline = now + **500 ms**.
   2. Poll `in status` twice per loop. When `&0x80`: one more `in status`, then
      `readout_all_boards(model, ..., ABufLen=0x3FF)`, which sums because `UCP[0x41]==1`.
8. Restore `xA[0]` and `x9[0]`; write both.

### 9.4 `build_adc_lut` @0x10005350 [C]

```
k = span/0x1F6, clamped to 0xC3..0xF9
e = (k<0xC4)?0 : (k<0xC9)?1 : (k<0xCC)?2 : (k<0xCF)?3 : 4
d = e + (range==10? 0xDA : range==20? 0xD9 : range==50? 0xD8 : 0xD5)
UIP[0xc8]=UIP[0xc9]=k/d
for i in 0..255:
  L[i] = 0x80                          if i==0x80
       = 0x80 - (0x80-i)*d/k  (>=0)    if i<0x80
       = min(0xFF, (i-0x80)*d/k + 0x80) if i>0x80
if UCP[1000]==0: L[i]=i                ; LUT disabled
s = (ref - a)/0x1F6, rounded away from zero when the remainder > 0xFB
OUT[i] = clamp(L[i]+s): <3 -> 3, 0xFE/0xFF or overflow -> 0xFD
OUT[1]=(OUT[0]+OUT[2])/2; OUT[0xFE]=(OUT[0xFD]+OUT[0xFF])/2
OUT[0x7F]=(OUT[0x7E]+OUT[0x80])/2; OUT[0x81]=(OUT[0x80]+OUT[0x82])/2
```

The output range is therefore 3..0xFD. Codes 0 to 2 and 0xFE to 0xFF never appear after conversion.

---

## 10. Lookup tables

There are **no protocol tables in `.data` or `.rdata`**. All tables are immediates in code (switch statements),
already given above, or are built at runtime in UCP. The only `.rdata` constant on the protocol path is the double
`-1e-06` at 0x1000f338. The other data symbols are I/O-function pointers, the USB queue, and the device-name format
strings at 0x10010028 and 0x10010038.

### 10.1 `clkrate_to_ns(ClkSource, ClkRate)` @0x10004150 [C]

The result is 0 unless ClkSource ∈ {0,1,3,4}.

| ClkRate | ns per sample |
|---|---|
| 0..9 | 4 |
| 10 | 5 |
| 11 | 10 (default branch) |
| 12 | 20 |
| 13 | 50 |
| 14 | 100 |
| 15 | 200 |
| 16 | 500 |
| 17 | 1000 |
| 18 | 2000 |
| 19 | 5000 |
| 20 | 10⁴ |
| 21 | 2·10⁴ |
| 22 | 5·10⁴ |
| 23 | 10⁵ |
| 24 | 2·10⁵ |
| 25 | 5·10⁵ |
| 26 | 10⁶ |
| 27 | 2·10⁶ |
| 28 | 5·10⁶ |
| 29 | 10⁷ |
| 30 | 2·10⁷ |
| 31 | 5·10⁷ |
| 32 | 10⁸ |
| 33 | 2·10⁸ |
| 34 | 5·10⁸ |
| 35 | 10⁹ |
| 36, 37 | 2·10⁶ |

This matches the kit names: 10 = 200 MHz, 35 = 1 Hz.

### 10.2 ETS factors [C]

Each cell is F / P / phase step, where F = interleave factor (`set_trigger_position` divisor, `local_120`),
P = number of passes (`local_110`), and phase step = `local_118` (GetTrigStat).

| ClkRate | std, `3e9=0` | 42/43, `3e9=0` | std, `3e9=1` | 42/43, `3e9=1` |
|---|---|---|---|---|
| 0 | 80/160/1 | 200/250/1 | 40/200/1 | 100/200/1 |
| 1 | 40/160/2 | 100/250/2 | 20/100/2 | 50/200/2 |
| 2 | 20/80/4 | 50/200/4 | none | none |
| 3 | none | none | 8/40/5 | 20/80/5 |
| 4 | 8/32/10 | 20/80/10 | 4/20/10 | 10/50/10 |
| 5 | 4/16/20 | 10/40/20 | 2/8/20 | none |
| 6 | none | none | none | 4/32/25 |
| 7 | 2/8/40 | 5/20/40 | none | none |

ETS buffer margins added in `capture_setup` and GetTrigStat:

| Variant | Margins |
|---|---|
| std | 0xC80, 0x640, 0x320, 0x140, 0xA0, 0x50 |
| 42/43 | 8000, 4000, 2000, 800, 400, 200 |

### 10.3 Readout LUT and calibration-average slots [C]

LUT `UCP[0x400 + 0x100*j]` uses the average slot `UIP[0x80 + 3*(j>>1) + (j&1)]`:

| j | Board | Sub | Half | Average slot |
|---|---|---|---|---|
| 0 | 0 | even | 0 | `UIP[0x80]` |
| 1 | 0 | even | 1 | `UIP[0x81]` |
| 2 | 0 | odd | 0 | `UIP[0x83]` |
| 3 | 0 | odd | 1 | `UIP[0x84]` |
| 4 | 1 | even | 0 | `UIP[0x86]` |
| 5 | 1 | even | 1 | `UIP[0x87]` |
| 6 | 1 | odd | 0 | `UIP[0x89]` |
| 7 | 1 | odd | 1 | `UIP[0x8a]` |
| 8..15 | 2, 3 | | | `UIP[0x8c, 0x8d, 0x8f, 0x90, 0x92, 0x93, 0x95, 0x96]` |

Pair means are in `UIP[0x82, 0x85, 0x88, 0x8b, ...]`; slot 0x7E is unused.

---

## 11. Timing

**Fixed delays [C]:**

| Delay | Where |
|---|---|
| 50 ms | PowerOn and PowerOff |
| 50 ms | after a relay change |
| 100 ms + 50 ms × 3 | calibration settle |
| 500 ms | calibration acquisition timeout |
| 600 s | recalibration interval |

The GetTrigStat earliest-poll time is `(TrigPos+100) × ns/sample`. FindHardware loops are bounded: 200 ID reads,
10 toggle passes, 4 loopback passes.

**Bus-cycle count per operation, LPT [C counts, I timing]:**

| Operation | LPT port accesses |
|---|---|
| register write | 8 OUT |
| mode-0 single read | 4 + 2 + 1 |
| `write_dacs`, 2 boards | 2 × (3 × (1 + 36 + 1) + 2) = 232 register writes ≈ 1 860 OUT |
| relay shift, 2 boards, changed | 64 register writes ≈ 512 OUT + 50 ms |
| trigger word | 17 × 3 + 13 ≈ 64 register writes |
| trigger position | 15 × 3 + 20 ≈ 65 register writes |
| `set_timebase`, divider rate, LPT | ≈ 30 register writes + 36 raw OUT; rev-0 synthesizer update ≈ +3 × (14 + 14 + 25 + 14) + 60 ≈ 260 register writes |
| `capture()` without calibration | ≈ 400-450 register writes ≈ 3 500 OUT |
| `capture()` with full calibration | ≈ 5 calibration captures plus readouts, roughly 1 s with the delays |

Readout volume for a DSO-2904: 2 boards × 3 streams × N bytes = **6N data reads**, plus about 30 register writes
per stream.

| Depth (N) | Bytes read | Mode 0 I/O (2 per byte) | Mode 1 EPP cycles | At ~1 µs per ISA I/O |
|---|---|---|---|---|
| 1K (1024) | 6 144 | 12 288 | 6 144 | ≈ 6-12 ms |
| 8K | 49 152 | 98 304 | 49 152 | ≈ 50-100 ms |
| 128K (0x20000) | 786 432 | 1.57 M | 786 k | ≈ 0.8-1.6 s |
| 256K (0x40000) | 1.57 M | 3.1 M | 1.57 M | ≈ 1.6-3.1 s |
| 512K | 3.1 M | 6.3 M | 3.1 M | ≈ 3-6 s |
| 1M | 6.3 M | 12.6 M | 6.3 M | ≈ 6-13 s |

For an STM32 doing GPIO EPP cycles at ~0.5-1 µs each, the readout rate is similar. A 1M 2904 capture is about 6 s
of bus time unless channels are skipped with `Trans`. The bus has no wait states apart from nWait in EPP mode. The
SPP path has no handshake, so the device must keep up with any speed the PC can reach, about 1 µs per access **[I]**.

---

## 12. Recommended DB-25 emulation for the STM32 [I]

Use the cycles of 1.5 (A) and (B) for all writes. Use either SPP reads (with `xA` bit2=1, the 0x14 readout setting,
and nStrobe toggles) or, preferably, EPP-style reads matching what the owner's USB adapter does:

- `xA` readout bits = 0x10.
- Per byte, pull nAutoFd low, wait for Busy (nWait) high if the device drives it, sample D0-7, release nAutoFd.

Keep nInit high while powered. The nStrobe-only write (section 6.3) is needed only if the divider is programmed the
LPT way. The USB-style write to 0xA7 with `xA[0]` bit5=0 is the alternative that is proven with the adapter.

Test points with no hardware: the Select loopback (3.3), the Busy follows `xA.6` check (9.3), and the
`x6` bit4 follows `xA.6` check (3.5).

---

## 13. Version differences

**out29.dll 2007 vs 2011 [C].** `decompile-all` of both, normalised and compared function by function
(`reports/lpt/out29_2007.all.c`): 92 of 93 non-library functions are **identical** after normalising names and
comments, including every function on the hardware path. Only `DrawLa` (display) differs (11 211 vs 11 077
normalised chars). Addresses are identical up to 0x1000c860 and shifted by 0x20
afterwards. **The protocol did not change between 2007 and 2011.**

**OUT.dll (DLL kit) vs out29.dll [C]** (`reports/lpt/OUT_vs_out29_match.txt`, similarity per function):

| Area | Difference |
|---|---|
| UIP layout | data/status/control at `UIP+0x70/0x74/0x78` (out29 `+0x74/0x78/0x7c`); EPP data at `UIP[0x20]` (out29 `[0x21]`); averages at `UIP[0x7f..]` (out29 `[0x80..]`) |
| FindHardware | argument order `(winversion, board_model, UIP, UCP)`. `read_id_reg` has no 200-sample debounce. No models 42/43 |
| Interleave offsets | do not depend on the interface mode (8.4). out29 adds the mode-0 exception for rev-2 boards and ClkRate 36/37 |
| `read_mem_block` | always step 2. No 0x80000 depth. USB scratch at `UCP+0xC3200` (out29 `0x50DC00`). Calibration sum not divided |
| `set_trigger_position` (OUT 0x100053f0) | no 42/43 or `0x3f3` handling. ETS divisors for `UCP[0x3e9]`: 50/25/10/5/2 (out29 40/20/8/4/2) |
| `set_timebase` (OUT 0x10005750) | shorter (≈ 76 % of out29). No 42/43 table |
| `capture`, `EndCapture` | buffer redirect only for ClkRate {0,1,2,4,5,7} in EndCapture (out29 0..7) |
| `GetTrigStat`, `trigger_align` | ≈ 50-66 % similar. Older ETS code |
| unchanged | bus primitives (`lpt_*`, `dev_set_addr`, `wr_reg_*`), relays, offset DAC formula, `relay_shift_out`, `set_trigger`, `check_recalibration`, `smooth_filter`, USB layer |

---

## 14. Open questions

1. Device behaviour with nStrobe during SPP readout: is the counter clocked on both edges? (8.5 implies one sample
   per toggle.) What does the 0x07/0x06 strobe at readout start do?
2. The exact meaning of xA bits 4:2, x7 bits 0/1 and x9 bits 1/4. The trigger shift and position shift are selected
   by x7.0 and x9.4 in a way that is not fully consistent; the sequences above are exact, but the semantics are
   inferred.
3. Which chips sit behind the 22-bit synthesizer word (rev 0), the 0x6C/0x6E divider protocol and the 3×12-bit DAC
   frame.
4. Whether the Genesys bridge treats address 0xFF (control-port writes, i.e. PowerOn/PowerOff over USB) specially.
   See the usb job.
5. The meaning of the FindHardware init writes to 0xB7 and 0xBC.
6. The `softwareCapture` ClkRate tables.
7. Board-count ordering bug for 6- and 8-channel units (3.5); uninitialised `bufs[38..39]`.
8. App-set UCP flags that change behaviour, for the app job: `0x3e9` (combined or interleaved channel mode),
   `0x3f3` (raw trigger position / bit 16), `0x52` (disable auto calibration), `0x3f1` (force calibration),
   `0x3ee` (test patterns), `0x6a` (legacy write path), `1000` (LUT enable, set by FindHardware).

---

## Appendix A. Renamed functions in out29.dll (2011)

Persisted in the REA Ghidra checkpoint (`home-lpt/ghidra-checkpoints`). The source lists are
`reports/lpt/ann_*.txt`.

| Address | Name | Role |
|---|---|---|
| 0x10001000 | (stub) | NT `inb` replacement: `mov al,1; ret` |
| 0x10001010 | `lpt_inb` | `IN AL,DX`: the only IN in the DLL |
| 0x10001110 | `nt_outb_nop` | NT `outb` replacement (no-op) |
| 0x10001120 | `lpt_outb` | `OUT DX,AL`: the only OUT in the DLL |
| 0x10001130 | `delay_ms` | GetTickCount busy wait |
| 0x100010e0 | `PowerOn` | ctrl bit2 (nInit) = 1, 50 ms |
| 0x10002040 | `PowerOff` | ctrl bit2 = 0, 50 ms |
| 0x10001150 | `lpt_loopback_test` | data→Select and nError presence test |
| 0x100015f0 | `FindPort` | data-latch 0x55/0xAA test |
| 0x10001560 | `dev_set_addr` | address cycle (nSelectIn strobe) |
| 0x10001220 | `wr_reg_xA` | write 0xAA+0x10b from `UCP[0x6b+b]` |
| 0x100012f0 | `wr_reg_x7` | write 0xA7+0x10b from `UCP[0x6f+b]` |
| 0x100013c0 | `wr_reg_x8` | write 0xA8+0x10b from `UCP[0x73+b]` |
| 0x10001490 | `wr_reg_x9` | write 0xA9+0x10b from `UCP[0x77+b]` |
| 0x10001bf0 | `detect_epp_read` | choose `UCP[0x22]` 0 or 1 |
| 0x10001c30 | `probe_board_toggle` | xA.6 → x6.4 echo test (10 passes) |
| 0x10001e10 | `read_id_reg` | read the x6 ID byte → `UCP[0xb1]` |
| 0x10001ec0 | `count_boards` | 2/4/6/8 from the board probes |
| 0x10002070 | `dac_serial_write14` | 14-bit LSB-first word via x8 bit6/bit5 |
| 0x100020e0 | `calc_offset_dac` | VOffDex → offset DAC code |
| 0x10002930 | `write_dacs` | 3 × 12-bit DAC words per board |
| 0x10002b30 | `set_frontend_relays` | s_val/p_attn/cp_val → relay bytes |
| 0x10003160 | `relay_shift_out` | 16-bit relay shift, 50 ms settle |
| 0x10003240 | `read_board` | read even channel, odd channel and logic of one board |
| 0x10003690 | `read_channel_2adc` | read both ADC halves with interleave offsets |
| 0x10003a10 | `read_mem_block` | burst read of x6 (SPP, EPP or USB), LUT, calibration sum |
| 0x10004150 | `clkrate_to_ns` | ns per sample |
| 0x10004300 | `full_calibration` | grounded-input calibration and LUT build |
| 0x10004cb0 | `auto_offset_calibrate` | one offset-iteration step |
| 0x10004fd0 | `readout_all_boards` | EndCapture readout driver |
| 0x10005350 | `build_adc_lut` | 256-entry correction LUT |
| 0x100055d0 | `adjust_offset_from_avg` | offset-correction update |
| 0x10005670 | `calib_capture` | forced 1K capture, averaging readout |
| 0x100059b0 | `set_trigger_position` | 15-bit post-trigger preset and depth flags |
| 0x10005ef0 | `set_timebase` | ClkRate → x9 bits, synthesizer or prescaler, dividers |
| 0x10007420 | `write_trigger_word` | wrapper (x7 bit0 select, save and restore) |
| 0x10007500 | `shift_trigger_word` | 17-bit shift (xA.0 data, x9[0].0 clock) |
| 0x10007610 | `smooth_filter` | host-side smoothing |
| 0x100079a0 | `capture_setup` | body of `capture` |
| 0x100082f0 | `check_recalibration` | recalibration trigger logic |
| 0x10008440 | `set_trigger` | trigger mux, slope and words |
| 0x10008830 | `capture` | export 18 |
| 0x10008b70 | `buffer2display` | export 17: 851 samples from AdjAddr |
| 0x10008c80 | `EndCapture` | export 4 |
| 0x10008e70 | `softwareCapture` | export 21: slow/roll mode |
| 0x10009130 | `trigger_align` | software trigger search → AdjAddr |
| 0x1000a010 | `GetTrigStat` | export 26: status, ETS accumulation |
| 0x1000ba80 | `ForceTrigger` | export 7: x9[0] bit7 = 0 |
| 0x1000baa0 | `FindHardware` | export 6 |
| 0x1000df20 | `usb_wr_bridge88` | bridge SPP data write |
| 0x1000df40 | `usb_wr_bridge83_addr` | bridge EPP address write |
| 0x1000df60 | `usb_rd_bridge86` | bridge SPP status read |
| 0x1000df90 | `usb_rd_bridge84` | bridge EPP data read |
| 0x1000dfc0 | `usb_rd_bridge8e` | bridge register 0x8E read |
| 0x1000e000 | `usb_wr_bridge8c` | bridge register 0x8C (indexed) write |
| 0x1000e030 | `usb_wr_bridge83_block` | ≤ 64-byte (addr, data) pair write |
| 0x1000e060 | `usb_ioctl_read_regs` | IOCTL 0x8000200C |
| 0x1000e0b0 | `usb_ioctl_write_regs` | IOCTL 0x80002010 |
| 0x1000e100 | `usb_ioctl_write_regs_idx` | IOCTL 0x80002010 with index |
| 0x1000e160 | `usb_bulk_read` | bulk read wrapper |
| 0x1000e1a0 | `usb_bulk_read_chunks` | register 0x82 command + ReadFile, 0xF000 chunks |
| 0x1000e280 | `usb_check_vidpid` | descriptor check |
| 0x1000e360 | `usb_open` | Usbscan%d or Geneusb%d, 0..126 |
| 0x1000e400 | `usb_close` | CloseHandle |
| 0x1000e410 | `usb_inb` | `inb` over USB: (addr,0) + `bridge[0x84]^0xC0` |
| 0x1000e4f0 | `usb_read_block` | burst read of x6 |
| 0x1000e5b0 | `usb_outb` | queue an (addr,val) pair |
| 0x1000e600 | `usb_flush` | send the queue |

## Appendix B. Evidence files in `reports/lpt/`

| File | Content |
|---|---|
| `out29.final.c`, `out29_final_c/` | renamed decompile, 2011 |
| `out29.dll.all.c`, `OUT.dll.all.c` | concatenation of the original `reports/first` decompiles |
| `out29_2007_c/`, `out29_2007.all.c` | 2007 decompile |
| `out29.search-IN.json`, `out29.search-OUT.json` | `search-instructions` results |
| `asm_capture_setup.json` | raw instructions of `capture_setup`, for the earliest-poll calculation |
| `OUT_vs_out29_match.txt` | function matching, kit vs 2011 |
| `ann_helpers.txt`, `ann_exports.txt`, `ann_internal2.txt` | REA annotation inputs (address, name, signature, comment) |
