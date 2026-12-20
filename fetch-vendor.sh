#!/usr/bin/bash
# Download the original Clock-Link DSO-29xx software and manuals from the Elmark support archive
# into downloads/vendor and verify them against downloads/vendor/SHA256SUMS.
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")" && pwd)"; mkdir -p "$root/downloads/vendor"; cd "$root/downloads/vendor"
B=https://support.elmark.com.pl/ccc
get() { [ -s "$1" ] || curl -fSL -o "$1" "$2"; }
get dso29xxa_b.zip                "$B/dso29xx/software/dso29xxa%26b.zip"
get DSO29xxAB.pdf                 "$B/dso29xx/manual/DSO29xxAB.pdf"
get users_manual_dso-29xxa_b.pdf  "$B/dso29xx/manual/user%2527s%2520manual%2520dso-29xxa&b.pdf"
get dso29xxb.zip                  "$B/archiwum/dso29xxb/dso29xxb.zip"
get dso29xxb0070814.zip           "$B/archiwum/dso29xxb/dso29xxb0070814.zip"
get dso-29xx.pdf                  "$B/archiwum/dso29xxb/dso-29xx.pdf"
get users_manual_dso29xxb.pdf     "$B/archiwum/dso29xxb/user%27s%20manual%20dso29xxb.pdf"
get archiwum_readme.pdf           "$B/archiwum/readme.pdf"
sha256sum -c SHA256SUMS
