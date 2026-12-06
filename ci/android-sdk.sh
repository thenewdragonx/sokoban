#!/usr/bin/env bash
set -euo pipefail
sdk=${ANDROID_HOME:-${ANDROID_SDK_ROOT:-$HOME/android-sdk}}
manager=$(find "$sdk/cmdline-tools" -name sdkmanager -type f 2>/dev/null | head -1 || true)
if [[ ! -x "$manager" ]]; then
  : "${ANDROID_TOOLS_SHA256:?Set verified SHA256 for commandlinetools-linux-11076708_latest.zip}"
  tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
  curl --fail --location --retry 3 https://dl.google.com/android/repository/commandlinetools-linux-11076708_latest.zip -o "$tmp/tools.zip"
  printf '%s  %s\n' "$ANDROID_TOOLS_SHA256" "$tmp/tools.zip" | sha256sum -c -
  unzip -q "$tmp/tools.zip" -d "$tmp"
  mkdir -p "$sdk/cmdline-tools"
  mv "$tmp/cmdline-tools" "$sdk/cmdline-tools/11076708"
  manager="$sdk/cmdline-tools/11076708/bin/sdkmanager"
fi
set +o pipefail
yes | "$manager" --sdk_root="$sdk" --licenses
set -o pipefail
"$manager" --sdk_root="$sdk" --install 'platforms;android-35' 'platforms;android-36' 'ndk;27.2.12479018' 'build-tools;35.0.0' platform-tools
test -f "$sdk/ndk/27.2.12479018/source.properties"
printf 'ANDROID_HOME=%s\nANDROID_SDK_ROOT=%s\nANDROID_NDK_ROOT=%s\n' "$sdk" "$sdk" "$sdk/ndk/27.2.12479018" >> "$GITHUB_ENV"
printf '%s\n' "$(dirname "$manager")" >> "$GITHUB_PATH"
