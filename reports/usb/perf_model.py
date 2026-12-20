# Performance model for the DSO-29xx USB path (see docs/protocol-usb.md section 9).
# Counts are from out29.dll FUN_10004fd0/10003240/10003690/10003a10/1000e4f0/1000e1a0.
import math
CHUNK = 0xF000
depths = [("1K", 0x400), ("8K", 0x2000), ("128K", 0x20000), ("256K", 0x40000),
          ("512K", 0x80000), ("1M", 0x100000)]
UNITS = 2            # DSO-2904: units A,B (0xA6, 0xB6)
CALLS_PER_UNIT = 6   # ch1 x2 halves, ch2 x2 halves, logic pod x2 halves
SETUP_CTRL = 8       # arm/capture flushes + 1 trigger poll (2) + preamble; order of magnitude
# timing assumptions (seconds)
FS_CTRL, HS_CTRL = 1e-3, 0.25e-3        # one synchronous control round trip
FS_BULK_BPS = 1.0e6                     # USB 1.1 bulk practical
BRIDGE_BPS = (0.5e6, 2.0e6)             # GL bridge EPP read side, unknown -> range
EPP_BPS = (0.5e6, 1.0e6)                # native EPP inb() 1..2 us/byte
SPP_BPS = (0.25e6, 0.5e6)               # BPP/SPP: inb + outb strobe per byte
print("| depth | bytes/call | chunks/call | ctrl xfers | bulk ReadFile | total bytes | USB1.1 FS | USB2.0 HS | native EPP | native BPP |")
print("|---|---|---|---|---|---|---|---|---|---|")
for name, d in depths:
    per_call = d // 2
    chunks = math.ceil(per_call / CHUNK)
    calls = UNITS * CALLS_PER_UNIT
    ctrl = calls * (2 + chunks) + SETUP_CTRL
    bulk = calls * chunks
    total = UNITS * 3 * d
    fs = ctrl * FS_CTRL + total / min(FS_BULK_BPS, BRIDGE_BPS[1])
    fs_hi = ctrl * 3e-3 + total / min(FS_BULK_BPS * 0.8, BRIDGE_BPS[0])
    hs_lo = ctrl * 0.125e-3 + total / BRIDGE_BPS[1]
    hs_hi = ctrl * HS_CTRL * 2 + total / BRIDGE_BPS[0]
    epp = (total / EPP_BPS[1], total / EPP_BPS[0])
    spp = (total / SPP_BPS[1], total / SPP_BPS[0])
    f = lambda s: f"{s*1000:.0f} ms" if s < 1 else f"{s:.2f} s"
    print(f"| {name} | {per_call} | {chunks} | {ctrl} | {bulk} | {total} | {f(fs)}-{f(fs_hi)} | {f(hs_lo)}-{f(hs_hi)} | {f(epp[0])}-{f(epp[1])} | {f(spp[0])}-{f(spp[1])} |")
