First read `jobs/common.md` and `NOTES.md`. Your job name is `usb` (SANDBOX_HOME=home-usb SANDBOX_TMP=tmp-usb, write to `reports/usb/`).

# Task: document the USB path of the DSO-29xx completely, and judge its performance

Output: `docs/protocol-usb.md` (plus supporting evidence in `reports/usb/`).

Targets:
- `input/dso29xxb/dso29xx_cab/out29.dll` USB back end (usbscan IOCTLs: 0x8000200C READ_REGISTERS,
  0x80002010 WRITE_REGISTERS, 0x80002018 GET_DEVICE_DESCRIPTOR, 0x80002000 GET_VERSION, ReadFile bulk;
  functions around 0x1000e060..0x1000e280, CreateFileA device path).
- `input/dso29xxa_b/dso79xx_cab/out79.dll` (A&B series, USB-only hardware) — same analysis, and how it
  differs from out29.dll. Also `Dso59dll.dll` and `la2232dll.dll` from that package: what are they.
- The Genesys Logic bridge driver/stack: `GENEUSB.SYS` (both copies; compare), `EPP2USB.DLL` (Win98
  user-mode layer), all `Gene*.inf` (VID/PID list 05E3:0020.., 3195:0020..0024, names "USB2.0 Link",
  "PG32200K" etc.; the INFs tell which driver: usbscan vs GENEUSB.SYS per OS).

Recover and document:
1. Device open: device name/path pattern (e.g. \\.\Usbscan0..), enumeration loop, descriptor/VID/PID
   checks (exact values compared), GET_VERSION use.
2. For each IOCTL: the exact input struct (usbscan IO_BLOCK: uOffset, uLength, pbyData, uIndex — map the
   DLL's globals at 0x100100d8.. to it), and what USB control transfer usbscan turns it into
   (usbscan.sys sends READ/WRITE_REGISTERS as vendor control requests: document bmRequestType, bRequest,
   wValue, wIndex, wLength as derived from IO_BLOCK — use your knowledge of usbscan.sys behaviour, and mark
   it INFERRED unless proven). Then map each call site to the logical LPT-level operation it replaces
   (EPP address write / data write / data read / control / status), so that the USB doc lines up with the
   parallel-port doc being written by the `lpt` job (`docs/protocol-lpt.md`, may appear while you work;
   coordinate by using the same operation names: EPP_ADDR_WR, EPP_DATA_WR, EPP_DATA_RD, CTRL_WR, STATUS_RD,
   DATA_WR, DATA_RD — define them in your doc).
3. Bulk transfers: which ReadFile/WriteFile calls, sizes (512-byte blocks?), which pipe/endpoint, how a
   capture is read out over USB (block counts per channel, ordering, any per-block register setup), and
   how bytes land in the output buffers.
4. GENEUSB.SYS: decompile it with REA. Its IOCTL dispatch, the URBs it builds (vendor request codes,
   endpoint addresses, transfer sizes), any EPP-burst or block-read commands the Genesys chip supports
   beyond single-register access. Identify the Genesys chip family if strings/IDs allow (GL6xx?).
   EPP2USB.DLL: its exported API and how it maps onto the driver.
5. Performance analysis (important to the owner): count USB round trips per capture (control transfers for
   setup, per-register status polling, bulk blocks for data) at each memory depth (1K, 8K, 128K, 256K,
   512K, 1M), and estimate capture/readout time on USB 1.1 full speed (1 ms frame, ~1 control transfer per
   frame worst case) and USB 2.0 high speed (125 us microframes), versus a real EPP port (~0.5-2 MB/s,
   1-2 us per cycle). Is the adapter fundamentally a bottleneck (e.g. one control transfer per EPP byte),
   or does it use bulk bursts for the sample data? State clearly whether the official software is likely
   crippled by the USB adapter, with the evidence.
