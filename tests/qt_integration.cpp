#include <QApplication>
#include <QDebug>
#include <QSurfaceFormat>
#include <QImage>
#include <QOffscreenSurface>
#include <QOpenGLContext>
#include <QOpenGLFramebufferObject>
#include <QJsonDocument>
#include <QJsonObject>
#include "../src/objects.h"
#include "../src/backdrop.h"
#include "../src/editorcore.h"
int main(int argc,char** argv){QApplication app(argc,argv);Game g;g.load(levels[0]);auto text=QString::fromStdString(exportXsb(g));auto doc=QJsonDocument::fromJson(QJsonDocument(QJsonObject{{"xsb",text}}).toJson());if(exportXsb(parseXsb(doc.object().value("xsb").toString().toStdString()))!=text.toStdString())return 1;for(unsigned seed=0;seed<3;++seed){auto l=certifiedVariant(0,2+int(seed));Game c;c.load(l.rows);auto json=QJsonDocument(QJsonObject{{"version",1},{"xsb",QString::fromStdString(exportXsb(c))}}).toJson();auto restored=parseXsb(QJsonDocument::fromJson(json).object().value("xsb").toString().toStdString());if(singlePhaseStatus(restored)!=SolveResult::Impossible||solve(restored,true,100,{},1).status!=SolveResult::Limit)return 1;}QSurfaceFormat format;format.setVersion(2,0);if(app.arguments().contains("--gles"))format.setRenderableType(QSurfaceFormat::OpenGLES);QOpenGLContext ctx;ctx.setFormat(format);if(!ctx.create()){qWarning()<<"OpenGL context creation failed"<<format<<QGuiApplication::platformName();return 77;} if(app.arguments().contains("--gles")&&!ctx.isOpenGLES()){qWarning()<<"Requested GLES but obtained desktop GL";return 77;} qInfo()<<"Actual context"<<ctx.format()<<"GLES"<<ctx.isOpenGLES();QOffscreenSurface surface;surface.setFormat(ctx.format());surface.create();if(!surface.isValid()||!ctx.makeCurrent(&surface)){qWarning()<<"Offscreen surface or makeCurrent failed";return 77;}QOpenGLFramebufferObject fbo(64,64);if(!fbo.isValid()||!fbo.bind())return 1;Backdrop bg;Objects objects;bg.initialize();bool ok=bg.ready()&&objects.initialize();if(ok){bg.draw(64,64,0);ok=objects.begin(64,64);if(ok){objects.shape(QRectF(8,8,48,48),QSizeF(64,64),Qt::red,4,0);objects.end();auto pixel=fbo.toImage().pixelColor(32,32);ok=pixel.red()>pixel.green()+50;for(int theme=0;theme<8&&ok;++theme){bg.draw(64,64,theme);ok=objects.begin(64,64);if(ok){for(int kind=0;kind<6;++kind)objects.shape(QRectF(8,8,48,48),QSizeF(64,64),Qt::green,kind,theme);objects.end();ok=fbo.toImage().pixelColor(32,32).green()>100;}}}}objects.release();bg.release();return ok?0:1;}
