#!/usr/bin/env bash
set -euo pipefail
# Отдельный SDK симулятора; исходники официального репозитория Qt.
version=6.11.2
work="$RUNNER_TEMP/qt-simulator"; mkdir -p "$work"
python -m pip install 'aqtinstall==3.3.*'
python -m aqt install-qt mac desktop "$version" clang_64 -m qtshadertools qtmultimedia -O "$work/host"
find "$work/host" -name Qt6ShaderToolsToolsConfig.cmake | grep .
find "$work/host" -name Qt6QmlConfig.cmake | grep .
find "$work/host" -name qsb -type f | grep .
git clone --depth 1 --branch "v$version" https://code.qt.io/qt/qt5.git "$work/source"
(cd "$work/source" && perl init-repository --module-subset=qtbase,qtshadertools,qtdeclarative,qtmultimedia)
mkdir -p "$work/build"; cd "$work/build"
"$work/source/configure" -prefix "$work/sdk" -qt-host-path "$work/host/$version/macos" -platform macx-ios-clang -release -static -opensource -confirm-license -nomake examples -nomake tests -no-feature-ffmpeg -- -DCMAKE_OSX_SYSROOT=iphonesimulator -DCMAKE_OSX_ARCHITECTURES=arm64
cmake --build . --parallel 3
cmake --install .
printf 'QT_ROOT_DIR=%s\nCMAKE_PREFIX_PATH=%s\n' "$work/sdk" "$work/sdk" >> "$GITHUB_ENV"
