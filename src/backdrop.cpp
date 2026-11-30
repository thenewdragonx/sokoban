#include "backdrop.h"
#include <QVector3D>
void Backdrop::initialize(){ok=false;initializeOpenGLFunctions();program=std::make_unique<QOpenGLShaderProgram>();
 const char *vs="attribute vec2 position; varying vec2 uv; void main(){uv=position*0.5+0.5;gl_Position=vec4(position,0.0,1.0);}";
 const char *fs="#ifdef GL_ES\nprecision mediump float;\n#endif\nvarying vec2 uv; uniform vec3 tint; void main(){float glow=1.0-smoothstep(0.0,0.85,length(uv-vec2(0.4,0.7))); vec3 c=mix(vec3(0.16,0.23,0.33),tint,glow);gl_FragColor=vec4(c,1.0);}";
 if(!program->addShaderFromSourceCode(QOpenGLShader::Vertex,vs)||!program->addShaderFromSourceCode(QOpenGLShader::Fragment,fs)||!program->link())return;
 if (!vertices.create() || !vertices.bind()) {
     return;
 }
 const float data[] = {-1,-1,1,-1,-1,1,1,1};
 vertices.allocate(data, sizeof(data));
 vertices.release();
 ok = true;
}
void Backdrop::draw(int w,int h,int level){glViewport(0,0,w,h);glDisable(GL_DEPTH_TEST);glDisable(GL_SCISSOR_TEST);glDisable(GL_CULL_FACE);glDisable(GL_BLEND);glClearColor(.14f,.21f,.29f,1);glClear(GL_COLOR_BUFFER_BIT);if(!ok||!program->bind())return;if(!vertices.bind()){program->release();return;}const QVector3D colors[]={ {0.36f,0.66f,0.64f},{0.42f,0.59f,0.78f},{0.65f,0.49f,0.72f},{0.42f,0.39f,0.72f},{0.72f,0.61f,0.36f},{0.60f,0.48f,0.43f},{0.28f,0.59f,0.72f},{0.55f,0.55f,0.76f}};program->setUniformValue("tint",colors[level%8]);int loc=program->attributeLocation("position");program->enableAttributeArray(loc);program->setAttributeBuffer(loc,GL_FLOAT,0,2);glDrawArrays(GL_TRIANGLE_STRIP,0,4);program->disableAttributeArray(loc);vertices.release();program->release();}
void Backdrop::release(){ok=false;vertices.destroy();program.reset();}
