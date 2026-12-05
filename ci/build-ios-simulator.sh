#!/usr/bin/env bash
set -euo pipefail
# Отдельный SDK симулятора; исходники официального репозитория Qt.
version=6.11.2
work="$RUNNER_TEMP/qt-simulator"; mkdir -p "$work"
script_dir=$(cd "$(dirname "$0")" && pwd)
if python "$script_dir/cache-sdk.py" verify "$work/sdk" && python "$script_dir/cache-sdk.py" verify "$work/host"; then
  printf 'QT_ROOT_DIR=%s\nCMAKE_PREFIX_PATH=%s\n' "$work/sdk" "$work/sdk" >> "$GITHUB_ENV"
  exit 0
fi
rm -rf "$work/sdk" "$work/host" "$work/source" "$work/build"
python -m pip install 'aqtinstall==3.3.*'
python -m aqt install-qt mac desktop "$version" clang_64 -m qtshadertools qtmultimedia -O "$work/host"
find "$work/host" -name Qt6ShaderToolsToolsConfig.cmake | grep .
find "$work/host" -name Qt6QmlConfig.cmake | grep .
qsb=$(find "$work/host" -name qsb -type f -print -quit)
test -x "$qsb"
"$qsb" --version
# If the installed Qt host configuration references Quick3D, supply its host tools.
if find "$work/host" -name 'Qt6Quick3DToolsConfig.cmake' | grep -q .; then
 find "$work/host" -name balsam -type f | grep .
fi
git clone --depth 1 --branch "v$version" https://code.qt.io/qt/qt5.git "$work/source"
(cd "$work/source" && perl init-repository --module-subset=qtbase,qtshadertools,qtdeclarative,qtmultimedia)
mkdir -p "$work/build"; cd "$work/build"
"$work/source/configure" -submodules qtbase,qtshadertools,qtdeclarative,qtmultimedia -prefix "$work/sdk" -qt-host-path "$work/host/$version/macos" -platform macx-ios-clang -release -static -opensource -confirm-license -nomake examples -nomake tests -no-feature-ffmpeg -skip qtquick3d -- -DCMAKE_OSX_SYSROOT=iphonesimulator -DCMAKE_OSX_ARCHITECTURES=arm64
cmake --build . --parallel 3
cmake --install .
python "$script_dir/cache-sdk.py" save "$work/sdk"
python "$script_dir/cache-sdk.py" save "$work/host"
printf 'QT_ROOT_DIR=%s\nCMAKE_PREFIX_PATH=%s\n' "$work/sdk" "$work/sdk" >> "$GITHUB_ENV"
