#!/usr/bin/env bash
set -euo pipefail
sdk=${ANDROID_HOME:-${ANDROID_SDK_ROOT:-$HOME/android-sdk}}
manager=$(find "$sdk/cmdline-tools" -name sdkmanager -type f 2>/dev/null | head -1 || true)
[[ -x "$manager" ]] || { echo 'Android command-line tools missing'; exit 1; }
set +o pipefail
yes | "$manager" --sdk_root="$sdk" --licenses
set -o pipefail
"$manager" --sdk_root="$sdk" 'platforms;android-35' 'ndk;27.2.12479018' 'build-tools;35.0.0' platform-tools
test -f "$sdk/ndk/27.2.12479018/source.properties"
printf 'ANDROID_HOME=%s\nANDROID_SDK_ROOT=%s\nANDROID_NDK_ROOT=%s\n' "$sdk" "$sdk" "$sdk/ndk/27.2.12479018" >> "$GITHUB_ENV"
printf '%s\n' "$(dirname "$manager")" >> "$GITHUB_PATH"
