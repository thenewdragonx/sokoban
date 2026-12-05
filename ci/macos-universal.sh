#!/usr/bin/env bash
set -Eeuo pipefail
# Official desktop SDK must actually contain both slices.
qtlib=$(qmake -query QT_INSTALL_LIBS)
qtcore=$(find "$qtlib" -path '*/QtCore.framework/Versions/A/QtCore' -print -quit)
test -n "$qtcore"
lipo "$qtcore" -verify_arch arm64 x86_64
cmake -S . -B universal -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF '-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64' -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
cmake --build universal --config Release --parallel 3
cpack --config universal/CPackConfig.cmake -C Release -B universal-packages
lipo universal/Sokoban.app/Contents/MacOS/Sokoban -verify_arch arm64 x86_64

# Verify all Mach-O files in the packaged application, including plugins.
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
for archive in universal-packages/*.zip; do ditto -x -k "$archive" "$tmp"; done
while IFS= read -r -d '' binary; do
 if file -b "$binary" | grep -q 'Mach-O'; then lipo "$binary" -verify_arch arm64 x86_64; fi
done < <(find "$tmp" -type f -print0)
