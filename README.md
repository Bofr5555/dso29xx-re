# Clock-Link DSO-29xx reverse engineering

Protocol documentation for the Clock Computer Corp. ("Clock-Link") DSO-29xx PC oscilloscope / logic
analyzer (DSO-2902/2904/..., B and A&B series), recovered by static analysis of the vendor's Windows
software. The aim is a [sigrok](https://sigrok.org) driver, with a microcontroller (STM32F103 "Blue Pill")
on the DB-25 parallel port in place of the vendor's USB adapter.

**Start with [docs/README.md](docs/README.md).** It summarises the findings and links to:

- [docs/protocol-lpt.md](docs/protocol-lpt.md): parallel-port bus cycles, register map, capture, readout, calibration
- [docs/protocol-usb.md](docs/protocol-usb.md): the Genesys USB-to-EPP adapter, its USB requests, performance
- [docs/app-semantics.md](docs/app-semantics.md): DLL API, model and parameter tables, data conversion, file formats

No hardware was used; every claim is tagged with its evidence (function address in the vendor DLL, or
manual page) and marked confirmed or inferred.

## Reproducing the analysis

The vendor software is not included in this repository. It is still available from the Elmark support
archive (support.elmark.com.pl/ccc/).

```sh
./fetch-vendor.sh    # download the original archives and verify their checksums
./extract-input.sh   # unpack them (zip and CAB) into input/
./setup-tools.sh     # Ghidra, JDK, Node and REA (rea-agents) into tools/
./sandbox.sh rea doctor --provider ghidra
```

All analysis runs through [REA](https://rea.tools) with the Ghidra backend inside a bubblewrap sandbox
(`sandbox.sh`: no network, inputs read-only). `jobs/` holds the analysis briefs; `reports/` the evidence
(whole-binary decompiles and copies of vendor files are left out of the public repository; rerun
`rea decompile-all` to regenerate them).
