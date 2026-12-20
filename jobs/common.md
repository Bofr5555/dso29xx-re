# Common context for all DSO-29xx reverse-engineering jobs

## Project
Project root: the repository root (read `NOTES.md` first).
The Clock-Link (Clock Computer Corp., Taiwan) DSO-29xx is a 2000s PC oscilloscope + logic analyzer.
The owner wants to preserve a COMPLETE description of how the vendor software drives the hardware,
before the software disappears, so it can later be re-implemented as:
 - an STM32F103 (Blue Pill) firmware driving the DB-25 parallel port directly (same approach as
   the owner's Zip-drive USB bridge project, see its README for the pin mapping and `include/pp_hal.h`), and
 - a libsigrok driver.
The hardware is NOT available. This is static analysis only. Nothing from the vendor package may be
executed (no Wine, no VM).

## Material
- `input/` (read-only inside the sandbox): extracted vendor packages.
  - `input/dso29xxb/` — DSO-29xx B series, newest (2011 archive): `dso29xx_cab/dso29xx.exe` (VB6 app),
    `dso29xx_cab/out29.dll` (hardware DLL, MFC, x86), `dso29xx_cab/Dso29xx.ini`, `default.ini`, `FFt.dll`;
    `DSO29XXDLL/` = DLL kit: `DSO29DLL_cab/OUT.dll`, VB6 sample SOURCE (`Module1.bas`, `Form*.frm`,
    `MDIForm1.frm`, `dso29xx_DLL.vbp`), `dso29xxdll.doc`; `USB20 Driver/` (Genesys EPP2USB.DLL, GENEUSB.SYS, INFs).
  - `input/dso29xxb0070814/` — older 2007 build of the same (out29.dll, dso29xx.exe, drivers).
  - `input/dso29xxa_b/` — DSO-29xx A&B series (2008, USB-only hardware): `dso79xx_cab/dso79xx.exe`,
    `out79.dll`, `Dso59dll.dll`, `la2232dll.dll`, `Dso59xx.ini`; drivers `GENEUSB.SYS`, `Gene_*.inf`.
- `docs/text/` — text versions of the DLL doc and the manuals (B manual 92 pages, A&B manual).
- `downloads/vendor/` — original archives (do not modify).

## Tooling: REA in the sandbox (mandatory for binary analysis)
All binary analysis runs through REA (rea-agents 7.2.0, Ghidra 12.2 backend) inside the bubblewrap
sandbox. Always set your own home/tmp so parallel jobs do not collide:

    cd <repository root>
    SANDBOX_HOME=home-<job> SANDBOX_TMP=tmp-<job> ./sandbox.sh rea <command> /analysis/input/<path> --provider ghidra --json

Inside the sandbox the project's `input/` is `/analysis/input` (read-only), `reports/` is `/analysis/reports`
(writable). `rea --help` lists commands; `rea <command> --help` shows options; `rea guidance` searches the
installed REA workflow guidance. Useful: `analyze`, `decompile` (address or --procedure), `decompile-all
--output DIR`, `xrefs`, `search`, `search-instructions` (e.g. mnemonic IN/OUT), `search-bytes`,
`list-procedures`, `inspect-native-exports`, `inspect-pe-imports`, `inspect-file-strings`,
`annotate-native-function` / `define-native-data-types` (persisted via the checkpoint dir in your home).
Already done: `reports/first/out29.dll_c/` and `reports/first/OUT.dll_c/` hold decompile-all output
(files named by address); you may reuse them but re-check anything important with targeted REA calls.
Ghidra runs need memory: run REA commands one at a time (serially), never many in parallel.
Plain text tools (grep, sed, python3 -I) on the decompiled .c output and the text docs are fine.

## Rules
- Write only under `reports/<job>/` and your own `docs/` output file(s) named in your task. Do not edit
  other jobs' files, `input/`, `tools/`, `downloads/`, `sandbox.sh`.
- No network access is needed; do not download anything.
- Mark every claim with its evidence: function address (e.g. `out29.dll 0x10003160`), file+line, or doc
  page. Separate CONFIRMED (read from code/doc) from INFERRED (reasoned) and UNKNOWN.
- Be exhaustive: the point is that nothing needed later is lost. Include byte-level details: port
  offsets, register numbers, bit meanings, values written, order, loop counts, delays/timeouts,
  buffer layouts, lookup tables (dump them fully as tables), and constants.
- Hand back a short summary: what the doc covers, the most important findings, and open questions.
