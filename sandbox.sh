#!/usr/bin/bash
# Bubblewrap sandbox for REA/Ghidra. Default: no network, tools+input read-only,
# only home/ reports/ tmp/ writable. --install-network: network on, tools/ writable (for npm install).
set -euo pipefail
# SANDBOX_HOME / SANDBOX_TMP (relative to project root) give parallel jobs their own Ghidra home/tmp.
root="$(cd -- "$(dirname -- "$0")" && pwd)"
tools_mode=(--ro-bind "$root/tools" /analysis/tools); net=()
if [[ "${1:-}" == "--install-network" ]]; then
  net=(--share-net --ro-bind /etc/resolv.conf /etc/resolv.conf --ro-bind /etc/ssl /etc/ssl --ro-bind /etc/pki /etc/pki)
  [[ -e /run/systemd/resolve ]] && net+=(--ro-bind /run/systemd/resolve /run/systemd/resolve)
  tools_mode=(--bind "$root/tools" /analysis/tools); shift
fi
exec /usr/bin/bwrap --die-with-parent --new-session --unshare-all "${net[@]}" \
  --ro-bind /usr /usr --symlink usr/bin /bin --symlink usr/lib /lib --symlink usr/lib64 /lib64 \
  --ro-bind /etc/ld.so.cache /etc/ld.so.cache --ro-bind /etc/alternatives /etc/alternatives \
  --ro-bind /etc/passwd /etc/passwd --ro-bind /etc/nsswitch.conf /etc/nsswitch.conf \
  --proc /proc --dev /dev --tmpfs /tmp \
  "${tools_mode[@]}" \
  --ro-bind "$root/input" /analysis/input \
  --bind "$root/reports" /analysis/reports \
  --bind "$root/${SANDBOX_HOME:-home}" /analysis/home \
  --bind "$root/${SANDBOX_TMP:-tmp}" /analysis/tmp \
  --chdir /analysis --clearenv \
  --setenv HOME /analysis/home --setenv LANG C.UTF-8 --setenv TMPDIR /analysis/tmp \
  --setenv PATH /analysis/tools/node_modules/.bin:/analysis/tools/node/bin:/analysis/tools/jdk/bin:/usr/bin \
  --setenv JAVA_HOME /analysis/tools/jdk \
  --setenv GHIDRA_INSTALL_DIR /analysis/tools/ghidra_12.2_PUBLIC \
  --setenv REA_GHIDRA_STARTUP_TIMEOUT_MS 1200000 \
  --setenv REA_GHIDRA_DECOMPILE_TIMEOUT_SECONDS 90 \
  --setenv GHIDRA_HEADLESS_MAXMEM 4G \
  --setenv REA_GHIDRA_CHECKPOINT_DIR /analysis/home/ghidra-checkpoints \
  "$@"
