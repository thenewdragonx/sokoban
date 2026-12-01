#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
mkdir -p "$work/bin" "$work/sdk/lib" "$work/sdk/plugins"
touch "$work/sdk/lib/test.o"
cat > "$work/bin/lipo" <<'MOCK'
#!/bin/bash
[[ $# == 3 && -f $1 && $2 == -verify_arch && $3 == arm64 && ${FAIL_ARCH:-0} == 0 ]]
MOCK
cat > "$work/bin/xcrun" <<'MOCK'
#!/bin/bash
printf 'platform %s\n' "${MOCK_IOS_PLATFORM:-IOS}"
MOCK
chmod +x "$work/bin/"*; export PATH="$work/bin:$PATH"
bash check-ios-sdk.sh "$work/sdk" IOS
if FAIL_ARCH=1 bash check-ios-sdk.sh "$work/sdk" IOS; then exit 1; fi
if MOCK_IOS_PLATFORM=IOS bash check-ios-sdk.sh "$work/sdk" IOSSIMULATOR; then exit 1; fi
MOCK_IOS_PLATFORM=IOSSIMULATOR bash check-ios-sdk.sh "$work/sdk" IOSSIMULATOR
cat > "$work/bin/python" <<'MOCK'
#!/bin/bash
set -eu
[[ $1 == -m && $2 == aqt && $3 == -c && -f $4 ]]; shift 4
case "$1" in
 list-qt) [[ "$*" != *--base* ]]; case "$*" in *--arch*) echo linux_gcc_64;; *--modules*) echo qtmultimedia;; *) echo '6.11.2 6.10.0';; esac;;
 install-qt) while [[ $1 != -O ]]; do shift; done; mkdir -p "$2/6.11.2/linux_gcc_64/bin";;
 *) exit 1;;
esac
MOCK
chmod +x "$work/bin/python"
export GITHUB_OUTPUT="$work/out" GITHUB_ENV="$work/env" GITHUB_PATH="$work/path"
bash select-qt.sh linux desktop linux_gcc_64 "$work/install"
grep -qx 'version=6.11.2' "$GITHUB_OUTPUT"
echo 'CI mock tests passed'
