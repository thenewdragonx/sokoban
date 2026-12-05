#!/usr/bin/env bash
set -Eeuo pipefail
trap 'echo "ERROR line $LINENO: $BASH_COMMAND" >&2' ERR
mode=$1
if [[ $mode == mingw ]]; then source "$(dirname "$0")/mingw-env.sh"; fi
version=6.11.2
work="$RUNNER_TEMP/qt-source-$mode"
if [[ $mode == mingw ]]; then work=$(cygpath -u "$work"); fi
mkdir -p "$work"
script_dir=$(cd "$(dirname "$0")" && pwd)
if python "$script_dir/cache-sdk.py" verify "$work/sdk" && { [[ $mode != android ]] || python "$script_dir/cache-sdk.py" verify "$work/host"; }; then
  echo "Verified cached SDK"
else
rm -rf "$work/source" "$work/build" "$work/host-build" "$work/sdk" "$work/host"
git clone --depth 1 --branch "v$version" https://code.qt.io/qt/qt5.git "$work/source"
(cd "$work/source" && perl init-repository --module-subset=qtbase,qtshadertools,qtdeclarative,qtmultimedia)
common=(-submodules qtbase,qtshadertools,qtdeclarative,qtmultimedia -release -opensource -confirm-license -nomake examples -nomake tests -no-feature-ffmpeg)
build_qt() {
 local dir=$1 prefix=$2; shift 2
 mkdir -p "$dir"
 (cd "$dir"; if [[ $mode == windows || $mode == mingw ]]; then cmd.exe //c "$(cygpath -w "$work/source/configure.bat")" -prefix "$(cygpath -m "$prefix")" "${common[@]}" "$@"; else "$work/source/configure" -prefix "$prefix" "${common[@]}" "$@"; fi; cmake --build . --parallel 2; cmake --install .)
}
case "$mode" in
 mingw) g++ -dumpmachine | grep -q x86_64-w64-mingw32; build_qt "$work/build" "$work/sdk" -platform win32-g++ -- -DCMAKE_C_COMPILER="$(cygpath -m "$CC")" -DCMAKE_CXX_COMPILER="$(cygpath -m "$CXX")";;
 windows) build_qt "$work/build" "$work/sdk" -platform win32-msvc;;
 android) build_qt "$work/host-build" "$work/host"; build_qt "$work/build" "$work/sdk" -platform android-clang -qt-host-path "$work/host" -android-sdk "$ANDROID_HOME" -android-ndk "$ANDROID_HOME/ndk/27.2.12479018" -android-abis arm64-v8a; printf 'QT_HOST_PATH=%s\n' "$work/host" >> "$GITHUB_ENV";;
 *) exit 2;;
esac
if [[ $mode == mingw ]]; then
  export PATH="$(cygpath -u "$work/sdk")/bin:$PATH"
  qsb=$(find "$work/sdk" -iname qsb.exe -print -quit)
  test -n "$qsb"; objdump -p "$qsb" | grep "DLL Name"; "$qsb" --version
fi
python "$script_dir/cache-sdk.py" save "$work/sdk"
if [[ $mode == android ]]; then python "$script_dir/cache-sdk.py" save "$work/host"; fi
fi
if [[ $mode == android ]]; then printf 'QT_HOST_PATH=%s\n' "$work/host" >> "$GITHUB_ENV"; fi
sdk="$work/sdk"
if [[ $mode == windows || $mode == mingw ]]; then sdk=$(cygpath -m "$sdk"); fi
printf 'QT_ROOT_DIR=%s\nCMAKE_PREFIX_PATH=%s\n' "$sdk" "$sdk" >> "$GITHUB_ENV"
printf '%s/bin\n' "$sdk" >> "$GITHUB_PATH"
