#!/usr/bin/env bash
set -Eeuo pipefail
# Requires an already running ARM64 emulator or device and a signed APK.
apk=${1:?APK required}
adb wait-for-device
[[ $(adb shell getprop ro.product.cpu.abi | tr -d '\r') == arm64-v8a ]]
adb install -r "$apk"
adb shell am force-stop org.sokoban.game
adb shell am start -W -n org.sokoban.game/org.qtproject.qt.android.bindings.QtActivity
sleep 8
adb shell pidof org.sokoban.game
