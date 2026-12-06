#!/usr/bin/env bash
set -Eeuo pipefail
app=${1:?}
# Sign Mach-O leaves, then nested bundles from deepest to shallowest.
while IFS= read -r -d '' f; do
 if file -b "$f" | grep -q 'Mach-O'; then codesign --force --sign - "$f"; fi
done < <(find "$app/Contents" -type f -print0)
while IFS= read -r -d '' f; do
 codesign --force --sign - "$f"
done < <(find "$app/Contents" -depth -type d \( -name '*.framework' -o -name '*.app' -o -name '*.xpc' \) -print0)
codesign --force --sign - "$app"
codesign --verify --deep --strict --verbose=2 "$app"
