#pragma once
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <memory>
class Backdrop : protected QOpenGLFunctions {
 std::unique_ptr<QOpenGLShaderProgram> program;
 QOpenGLBuffer vertices;
 bool ok=false;
public:
 void initialize(); void draw(int width,int height,int level); void release();
 bool ready() const {return ok;}
};
