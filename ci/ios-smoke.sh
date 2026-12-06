#!/usr/bin/env bash
set -Eeuo pipefail
app=$(find build -name Sokoban.app -type d -print -quit)
test -n "$app"
udid=$(xcrun simctl list devices available -j | python3 -c 'import json,sys; d=json.load(sys.stdin)["devices"]; print(next(x["udid"] for v in d.values() for x in v if x.get("isAvailable") and x["name"].startswith("iPhone")))')
trap 'xcrun simctl shutdown "$udid" || true' EXIT
xcrun simctl boot "$udid" || true
xcrun simctl bootstatus "$udid" -b
codesign --force --sign - "$app"
xcrun simctl install "$udid" "$app"
xcrun simctl launch "$udid" org.sokoban.game
sleep 8
xcrun simctl spawn "$udid" launchctl list | grep -E '^[[:space:]]*[0-9]+[[:space:]].*org\.sokoban\.game'
xcrun simctl terminate "$udid" org.sokoban.game
