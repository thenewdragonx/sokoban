#!/usr/bin/env bash
set -euo pipefail
mode=$1
version=6.11.2
work="$RUNNER_TEMP/qt-source-$mode"
mkdir -p "$work"
git clone --depth 1 --branch "v$version" https://code.qt.io/qt/qt5.git "$work/source"
(cd "$work/source" && perl init-repository --module-subset=qtbase,qtshadertools,qtdeclarative,qtmultimedia)
common=(-release -opensource -confirm-license -nomake examples -nomake tests -no-feature-ffmpeg)
build_qt() {
 local dir=$1 prefix=$2; shift 2
 mkdir -p "$dir"
 (cd "$dir"; if [[ $mode == windows ]]; then cmd.exe //c "$(cygpath -w "$work/source/configure.bat")" -prefix "$(cygpath -m "$prefix")" "${common[@]}" "$@"; else "$work/source/configure" -prefix "$prefix" "${common[@]}" "$@"; fi; cmake --build . --parallel 2; cmake --install .)
}
case "$mode" in
 windows) build_qt "$work/build" "$work/sdk" -platform win32-msvc;;
 android) build_qt "$work/host-build" "$work/host"; build_qt "$work/build" "$work/sdk" -platform android-clang -qt-host-path "$work/host" -android-sdk "$ANDROID_HOME" -android-ndk "$ANDROID_HOME/ndk/27.2.12479018" -android-abis arm64-v8a; printf 'QT_HOST_PATH=%s\n' "$work/host" >> "$GITHUB_ENV";;
 *) exit 2;;
esac
sdk="$work/sdk"
if [[ $mode == windows ]]; then sdk=$(cygpath -m "$sdk"); fi
printf 'QT_ROOT_DIR=%s\nCMAKE_PREFIX_PATH=%s\n' "$sdk" "$sdk" >> "$GITHUB_ENV"
printf '%s/bin\n' "$sdk" >> "$GITHUB_PATH"
