#!/usr/bin/env bash
set -euo pipefail
host=$1 target=$2 arch=$3
root=${4:-$PWD/Qt-sdk}
mkdir -p "$root"; root=$(cd "$root" && pwd)
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
retry() { local n; for n in 1 2 3; do "$@" && return 0; sleep "$n"; done; return 1; }
for base in https://download.qt.io https://mirrors.ocf.berkeley.edu/qt https://ftp.fau.de/qtproject; do
  printf '[aqt]\nbaseurl = %s\n[requests]\nmax_retries_to_retrieve_hash = 5\n[mirrors]\ntrusted_mirrors = https://download.qt.io\n    https://mirrors.ocf.berkeley.edu/qt\n    https://ftp.fau.de/qtproject\n' "$base" > "$work/settings.ini"
  config="$work/settings.ini"
  if [[ $host == windows ]]; then config=$(cygpath -m "$config"); fi
  aqt() { python -m aqt -c "$config" "$@"; }
  echo "Repository: $base ($host/$target/$arch)" >&2
  versions=$(retry aqt list-qt "$host" "$target") || versions='6.11.2 6.11.1 6.11.0'
  echo "Available versions: $versions" >&2
  if [[ $target == android ]]; then versions="$versions 6.11.2 6.11.1 6.11.0"; fi
  for version in $(printf '%s\n' "$versions" | tr ' ' '\n' | grep -E '^6\.11\.[0-9]+$' | sort -u -t. -k3,3nr); do
    arches=$(retry aqt list-qt "$host" "$target" --arch "$version") || continue
    echo "$version architectures: $arches" >&2
    grep -qw "$arch" <<< "$arches" || continue
    modules=$(retry aqt list-qt "$host" "$target" --modules "$version" "$arch") || continue
    grep -qw qtmultimedia <<< "$modules" || continue
    # Каждая попытка установки начинается с чистого каталога.
    for attempt in 1 2 3; do
      stage="$root/.attempt-$version"; rm -rf "$stage"; mkdir -p "$stage"
      output="$stage"; if [[ $host == windows ]]; then output=$(cygpath -m "$stage"); fi
      if aqt install-qt --base "$base" "$host" "$target" "$version" "$arch" -O "$output" -m qtmultimedia; then
        if [[ $target == android ]]; then
          aqt install-qt --base "$base" "$host" desktop "$version" linux_gcc_64 -O "$stage" -m qtmultimedia || continue
        fi
        dest="$root/$version"; rm -rf "$dest"; mv "$stage/$version" "$dest"
        case "$arch" in win64_msvc2022_64) folder=msvc2022_64;; win64_mingw) folder=mingw_64;; *) folder=$arch;; esac
        sdk="$dest/$folder"; [[ -d "$sdk/bin" ]] || exit 1
        if [[ $host == windows ]]; then sdk=$(cygpath -m "$sdk"); fi
        printf 'version=%s\nmirror=%s\nroot=%s\n' "$version" "$base" "$sdk" >> "$GITHUB_OUTPUT"
        printf 'QT_ROOT_DIR=%s\nCMAKE_PREFIX_PATH=%s\n' "$sdk" "$sdk" >> "$GITHUB_ENV"
        if [[ $target == android ]]; then
          host_sdk="$dest/gcc_64"; [[ -d "$host_sdk/bin" ]] || host_sdk="$dest/linux_gcc_64"
          [[ -d "$host_sdk/bin" ]] || exit 1
          printf 'QT_HOST_PATH=%s\n' "$host_sdk" >> "$GITHUB_ENV"
        fi
        printf '%s/bin\n' "$sdk" >> "$GITHUB_PATH"
        exit 0
      fi
      sleep "$attempt"
    done
  done
done
echo 'SDK installation failed; see diagnostics above.' >&2; exit 1
