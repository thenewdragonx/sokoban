#!/usr/bin/env bash
set -euo pipefail
root=$1 expected=$2
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
count=0
check() {
  local info
  info=$(xcrun vtool -arch arm64 -show-build "$1" 2>&1) || { echo "$info" >&2; return 1; }
  grep -Eq "platform[[:space:]]+$expected([[:space:]]|$)" <<< "$info" || { echo "Incompatible $2: $info" >&2; return 1; }
}
while IFS= read -r -d '' f; do
  if [[ $f == *.a ]]; then
    rm -rf "$work/objects"; mkdir "$work/objects"
    lipo "$f" -thin arm64 -output "$work/arm.a" 2>/dev/null || { lipo -verify_arch arm64 "$f" || continue; cp "$f" "$work/arm.a"; }
    (cd "$work/objects" && ar -x "$work/arm.a")
    while IFS= read -r -d '' obj; do
      if file "$obj" | grep -q Mach-O; then check "$obj" "$f:$obj" || exit 1; count=$((count+1)); fi
    done < <(find "$work/objects" -type f -print0)
  else
    lipo -verify_arch arm64 "$f" || continue
    check "$f" "$f" || exit 1; count=$((count+1))
  fi
done < <(find "$root/lib" "$root/plugins" -type f \( -name '*.a' -o -name '*.o' \) -print0)
[[ $count -gt 0 ]]
echo "Verified $count objects for $expected"
