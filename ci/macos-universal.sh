#!/usr/bin/env bash
set -Eeuo pipefail
# Official desktop SDK must actually contain both slices.
qtlib=$(qmake -query QT_INSTALL_LIBS)
qtcore=$(find "$qtlib" -path '*/QtCore.framework/Versions/A/QtCore' -print -quit)
test -n "$qtcore"
lipo -verify_arch arm64 x86_64 "$qtcore"
cmake -S . -B universal -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF '-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64' -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
cmake --build universal --config Release --parallel 3
cpack --config universal/CPackConfig.cmake -C Release -B universal-packages
lipo -verify_arch arm64 x86_64 universal/Sokoban.app/Contents/MacOS/Sokoban
