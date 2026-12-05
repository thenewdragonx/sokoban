#!/usr/bin/env bash
set -Eeuo pipefail
mkdir -p android-packages
for ext in apk aab; do
 mapfile -t files < <(find build/android-build/build/outputs -type f -name "*release*.$ext" | sort)
 [[ ${#files[@]} == 1 ]] || { printf 'Expected one release %s, found %s\n' "$ext" "${#files[@]}" >&2; exit 1; }
 cp "${files[0]}" "android-packages/Sokoban-0.9.8.11.$ext"
done
python ci/check-android.py android-packages/*
"$ANDROID_HOME/build-tools/35.0.0/apksigner" verify --verbose --print-certs android-packages/*.apk || echo 'APK unsigned or invalid: not distribution-ready'
jarsigner -verify -strict android-packages/*.aab || echo 'AAB signature not verified or certificate not trusted'
