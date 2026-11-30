#pragma once
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QColor>
#include <QRectF>
#include <QSizeF>
#include <QVector4D>
#include <memory>
// Shader-based vector shapes; logical coordinates are converted to clip space.
class Objects : protected QOpenGLFunctions {
 std::unique_ptr<QOpenGLShaderProgram> shader;
 QOpenGLBuffer buffer; bool ok=false;
public:
 bool initialize(){ok=false;initializeOpenGLFunctions();shader=std::make_unique<QOpenGLShaderProgram>();
 const char* v="attribute vec2 pos; varying vec2 uv; uniform vec4 rect; void main(){uv=pos;gl_Position=vec4(rect.xy+pos*rect.zw,0.,1.);}";
 const char* f="#ifdef GL_ES\nprecision mediump float;\n#endif\nvarying vec2 uv; uniform vec4 color; uniform int kind; uniform int theme; void main(){vec2 p=uv-.5;float d=length(max(abs(p)-vec2(.38),0.))-.09; if(kind==3)d=length(p)-.46;float a=1.-smoothstep(-.008,.008,d);vec3 c=color.rgb*(1.15-.32*uv.y);if(kind==1){float line=1.-smoothstep(.015,.035,abs(abs(p.x)-abs(p.y)));c=mix(c,vec3(.48,.28,.15),line*.65);}if(kind==2){float ring=1.-smoothstep(.015,.035,abs(length(p)-.30));c=mix(c,vec3(.9,1.,.95),ring);}if(kind==0||kind==5){float t=float(theme);float z=sin((uv.y+sin(uv.x*6.28)*t*.08)*25.);c+=vec3(.055)*smoothstep(.8,1.,z);if(kind==5)c*=.85+.15*smoothstep(.02,.06,min(min(uv.x,1.-uv.x),min(uv.y,1.-uv.y)));}gl_FragColor=vec4(c,color.a*a);}";
 if(!shader->addShaderFromSourceCode(QOpenGLShader::Vertex,v)||!shader->addShaderFromSourceCode(QOpenGLShader::Fragment,f)||!shader->link()||!buffer.create()||!buffer.bind()) {
     return false;
 }
 const float q[] = {0,0,1,0,0,1,1,1};
 buffer.allocate(q, sizeof(q));
 buffer.release();
 ok = true;
 return true;
 }
 bool begin(int w,int h){if(!ok||!shader->bind())return false;if(!buffer.bind()){shader->release();return false;}glViewport(0,0,w,h);glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_SCISSOR_TEST);glEnable(GL_BLEND);glBlendFuncSeparate(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA,GL_ONE,GL_ONE_MINUS_SRC_ALPHA);int a=shader->attributeLocation("pos");shader->enableAttributeArray(a);shader->setAttributeBuffer(a,GL_FLOAT,0,2);return true;}
 void shape(QRectF r,QSizeF screen,QColor c,int kind,int theme){shader->setUniformValue("rect",QVector4D(2*r.x()/screen.width()-1,1-2*r.y()/screen.height(),2*r.width()/screen.width(),-2*r.height()/screen.height()));shader->setUniformValue("color",QVector4D(c.redF(),c.greenF(),c.blueF(),c.alphaF()));shader->setUniformValue("kind",kind);shader->setUniformValue("theme",theme);glDrawArrays(GL_TRIANGLE_STRIP,0,4);}
 void end(){shader->disableAttributeArray(shader->attributeLocation("pos"));buffer.release();shader->release();glDisable(GL_BLEND);}
 void release(){ok=false;buffer.destroy();shader.reset();}
};
