#!/usr/bin/env bash
set -euo pipefail
host=$1 target=$2 arch=$3
versions=$(python -m aqt list-qt "$host" "$target" --spec '6.11.*')
for version in $(printf '%s\n' "$versions" | tr ' ' '\n' | grep -E '^6\.11\.[0-9]+$' | sort -t. -k3,3nr); do
  arches=$(python -m aqt list-qt "$host" "$target" --arch "$version") || continue
  grep -qw "$arch" <<< "$arches" || continue
  modules=$(python -m aqt list-qt "$host" "$target" --modules "$version" "$arch") || continue
  grep -qw qtmultimedia <<< "$modules" || continue
  if [[ $target == android ]]; then
    host_arches=$(python -m aqt list-qt "$host" desktop --arch "$version") || continue
    grep -qw linux_gcc_64 <<< "$host_arches" || continue
  fi
  echo "Selected Qt $version ($host/$target/$arch)"
  echo "version=$version" >> "$GITHUB_OUTPUT"
  exit 0
done
echo 'No matching Qt 6.11 SDK with Multimedia found' >&2
exit 1
