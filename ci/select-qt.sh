#!/usr/bin/env bash
set -euo pipefail
host=$1 target=$2 arch=$3
for base in https://download.qt.io https://mirrors.ocf.berkeley.edu/qt https://ftp.fau.de/qtproject; do
  echo "Repository: $base ($host/$target/$arch)" >&2
  query() { local n; for n in 1 2 3; do python -m aqt list-qt "$host" "$target" --base "$base" "$@" && return 0; sleep "$n"; done; return 1; }
  versions=$(query) || continue
  echo "Available versions: $versions" >&2
  for version in $(printf '%s\n' "$versions" | tr ' ' '\n' | grep -E '^6\.11\.[0-9]+$' | sort -t. -k3,3nr); do
    arches=$(query --arch "$version") || continue
    echo "$version architectures: $arches" >&2
    grep -qw "$arch" <<< "$arches" || continue
    modules=$(query --modules "$version" "$arch") || continue
    echo "$version modules: $modules" >&2
    grep -qw qtmultimedia <<< "$modules" || continue
    if [[ $target == android ]]; then
      host_arches=$(python -m aqt list-qt "$host" desktop --base "$base" --arch "$version") || continue
      grep -qw linux_gcc_64 <<< "$host_arches" || continue
    fi
    echo "version=$version" >> "$GITHUB_OUTPUT"
    echo "mirror=$base" >> "$GITHUB_OUTPUT"
    exit 0
  done
done
echo 'No matching SDK; inspect repository diagnostics above.' >&2
exit 1
