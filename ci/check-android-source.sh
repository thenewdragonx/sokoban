#!/usr/bin/env bash
set -Eeuo pipefail
for file in android/AndroidManifest.xml android/res/drawable/sokoban.png; do
 test -s "$file" || { echo "Missing $file" >&2; exit 1; }
 if git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  git ls-files --error-unmatch "$file" || { echo "Commit $file to Git" >&2; exit 1; }
 fi
done
python -c 'import xml.etree.ElementTree as E; E.parse("android/AndroidManifest.xml")'
