#!/bin/sh
# Rebuild self-contained sources using a fresh temporary directory (no cached .olean).
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ -n "${LEAN_BIN:-}" ]; then BIN=$LEAN_BIN
elif command -v lean >/dev/null 2>&1; then BIN=$(command -v lean)
else BIN="$HERE/../../../.tools/lean-4.19.0-linux/bin/lean"; fi
T=$(mktemp -d)
trap 'rm -f "$T/PhysicalExchange.olean" "$T/ClockVisibility.olean" "$T/NativeWindowsConnected.olean" "$T/PhysicalExchange.lean" "$T/ClockVisibility.lean" "$T/NativeWindowsConnected.lean"; rmdir "$T"' EXIT
cp "$HERE/PhysicalExchange.lean" "$HERE/ClockVisibility.lean" "$HERE/NativeWindowsConnected.lean" "$T/"
cd "$T"
"$BIN" --version
export LEAN_PATH=.
"$BIN" -o PhysicalExchange.olean PhysicalExchange.lean
"$BIN" -o ClockVisibility.olean ClockVisibility.lean
"$BIN" -o NativeWindowsConnected.olean NativeWindowsConnected.lean
