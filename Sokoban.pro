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
VERSION = 0.9.8.2

ios: QTPLUGIN -= ffmpegmediaplugin
