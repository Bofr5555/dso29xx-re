#!/usr/bin/bash
# Rebuild input/ from the vendor archives in downloads/vendor (zip, then CAB installers and inner zips).
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")" && pwd)"; cd "$root/downloads/vendor"
sha256sum -c SHA256SUMS
mkdir -p "$root/input"; cd "$root/input"
for z in dso29xxa_b dso29xxb dso29xxb0070814; do mkdir -p $z && unzip -q -o ../downloads/vendor/$z.zip -d $z; done
for c in dso29xxa_b/dso79xx.CAB dso29xxb/dso29xx.CAB dso29xxb0070814/dso29xx.CAB dso29xxb/DSO29XXDLL/DSO29DLL.CAB; do
  d="${c%.CAB}_cab"; mkdir -p "$d"; 7z x -y -o"$d" "$c" >/dev/null; done
for z in dso29xxb/DSO29XXDLL/DSO29XXDLL.zip "dso29xxb/DSO29XXDLL/usb 20 Driver/usb_WIN98/dso29dll.zip"; do
  d="${z%.zip}_zip"; mkdir -p "$d"; unzip -q -o "$z" -d "$d"; done
echo "input/ rebuilt"
