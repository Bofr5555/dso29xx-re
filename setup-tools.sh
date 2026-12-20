#!/usr/bin/bash
# Recreate tools/ (REA + Node + Ghidra + JDK) with the versions used on 2026-12-20, checksums verified.
# Check for newer versions before reusing this: the user wants an up-to-date environment.
set -euo pipefail
root="$(cd -- "$(dirname -- "$0")" && pwd)"; cd "$root"
mkdir -p downloads/tools tools home reports tmp input
cd downloads/tools
curl -fSL -o ghidra.zip https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.2_build/ghidra_12.2_PUBLIC_20261016.zip
curl -fSL -o jdk.tar.gz "https://github.com/adoptium/temurin25-binaries/releases/download/jdk-25.0.5.1%2B2/OpenJDK25U-jdk_x64_linux_hotspot_25.0.5.1_2.tar.gz"
curl -fSL -o node.tar.xz https://nodejs.org/dist/v26.15.1/node-v26.15.1-linux-x64.tar.xz
sha256sum -c <<'SUMS'
2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67  ghidra.zip
760f91b22c3efc9bd1b64ff950598231be82928cc807e30691a0e7a2995a62c0  jdk.tar.gz
SUMS
curl -fsSL https://nodejs.org/dist/v26.15.1/SHASUMS256.txt | grep " node-v26.15.1-linux-x64.tar.xz$" | sed 's/node-v26.15.1-linux-x64.tar.xz/node.tar.xz/' | sha256sum -c
cd "$root/tools"
unzip -q ../downloads/tools/ghidra.zip; tar xzf ../downloads/tools/jdk.tar.gz; tar xJf ../downloads/tools/node.tar.xz
ln -sfn jdk-25.0.5.1+2 jdk; ln -sfn node-v26.15.1-linux-x64 node
cd "$root"
./sandbox.sh --install-network bash -c 'cd tools && echo "{}" > package.json && npm install --no-fund --no-audit rea-agents@7.2.0 && npm install -g --no-fund --no-audit npm@latest'
./sandbox.sh rea doctor --provider ghidra --json >/dev/null && echo "REA ready"
