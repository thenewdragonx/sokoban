#!/usr/bin/env bash
set -Eeuo pipefail
# androiddeployqt otherwise selects the highest installed SDK. Use a private SDK view.
root=${ANDROID_HOME:?}; view="$RUNNER_TEMP/sokoban-android36"
mkdir -p "$view/platforms"
for item in build-tools ndk platform-tools cmdline-tools licenses; do
 if [[ -e "$root/$item" && ! -e "$view/$item" ]]; then ln -s "$root/$item" "$view/$item"; fi
done
test -d "$root/platforms/android-36"
ln -sfn "$root/platforms/android-36" "$view/platforms/android-36"
printf 'ANDROID_HOME=%s\nANDROID_SDK_ROOT=%s\n' "$view" "$view" >> "$GITHUB_ENV"
