#!/usr/bin/env bash
set -Eeuo pipefail
build=$1; out=$2
stage=$(mktemp -d); trap 'rm -rf "$stage"' EXIT
cmake --install "$build" --config Release --prefix "$stage"
mkdir -p "$out"
archive="$out/Sokoban-0.9.8.12-Darwin.zip"
ditto -c -k --keepParent "$stage/Sokoban.app" "$archive"
mkdir "$stage/unpacked"
ditto -x -k "$archive" "$stage/unpacked"
codesign --verify --deep --strict --verbose=2 "$stage/unpacked/Sokoban.app"
