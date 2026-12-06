QT += widgets opengl openglwidgets multimedia
CONFIG += c++20
SOURCES += src/main.cpp src/board.cpp src/backdrop.cpp
HEADERS += src/synth.h src/audioengine.h src/art.h src/game.h src/board.h src/backdrop.h
HEADERS += src/levels.h src/solver.h

HEADERS += src/session.h

HEADERS += src/editor.h src/editorcore.h

HEADERS += src/touchcore.h
HEADERS += src/objects.h

HEADERS += src/threadcompat.h
VERSION = 0.9.8.12

ios: QTPLUGIN -= ffmpegmediaplugin
win32: RC_FILE = resources/sokoban.rc
win32: INCLUDEPATH += $$PWD/resources
win32-msvc* {
 QMAKE_CXXFLAGS += /guard:cf /GS
 QMAKE_LFLAGS += /guard:cf /DYNAMICBASE /NXCOMPAT /MANIFEST:NO
}
macx:!ios: ICON = resources/sokoban.icns
macx: QMAKE_TARGET_BUNDLE_PREFIX = org.sokoban

android: ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android
android: ANDROID_VERSION_CODE = 90812
android: ANDROID_VERSION_NAME = 0.9.8.12

android: ANDROID_TARGET_SDK_VERSION = 35
