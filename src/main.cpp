#include "board.h"
#include <QApplication>
#include <QWidget>
#include <QSurfaceFormat>
int main(int argc,char **argv){QSurfaceFormat f;f.setRenderableType(QSurfaceFormat::DefaultRenderableType);f.setVersion(2,0);
#if defined(Q_OS_ANDROID) || defined(Q_OS_IOS)
f.setRenderableType(QSurfaceFormat::OpenGLES);
#endif
QSurfaceFormat::setDefaultFormat(f);QApplication app(argc,argv);app.setOrganizationName("Sokoban");app.setApplicationName("Sokoban");auto *b=createBoard();b->resize(1366,768);
#if defined(Q_OS_ANDROID) || defined(Q_OS_IOS)
b->showFullScreen();
#else
b->show();
#endif
int result=app.exec();delete b;return result;}
