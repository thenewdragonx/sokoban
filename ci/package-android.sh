#!/usr/bin/env bash
set -euo pipefail
mkdir -p android-packages
# Release without developer credentials is deliberately unsigned (or debug-signed by Qt).
for ext in apk aab; do
 file=$(find build/android-build/build/outputs -type f -name "*.$ext" -print -quit)
 test -n "$file"
 cp "$file" "android-packages/Sokoban-0.9.8.8.$ext"
done
python ci/check-android.py android-packages/*
"$ANDROID_HOME/build-tools/35.0.0/apksigner" verify --verbose --print-certs android-packages/*.apk || echo 'APK signature not verified: not a distribution-ready package'
