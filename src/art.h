#pragma once
#include <QPainter>
#include <QLinearGradient>
#include <array>
#include <cmath>
struct Theme {const char *name,*floor,*wall,*accent,*wood;};
inline constexpr std::array<Theme,8> themes{{
{"Classic","#e6d4b2","#809ba8","#70cbb2","#bc7748"},
{"Forest","#c9ddb1","#638b72","#e0b85b","#9b7850"},
{"Winter","#e5f1f5","#83a9cb","#75c9e8","#a38db7"},
{"Space","#b7b9df","#777daf","#91c9d4","#796ca8"},
{"Island","#f0d9a0","#74b7aa","#efaa78","#c58a59"},
{"Castle","#cfc5b9","#aa9290","#e3bd76","#9a7960"},
{"Ocean","#b1dce0","#6e96b8","#a4e4be","#648eab"},
{"Future","#d2d4e9","#a4b3db","#82c6be","#9d80bd"}}};
inline void artShape(QPainter &p,QRectF r,QColor c,int radius=9){QLinearGradient g(r.topLeft(),r.bottomRight());g.setColorAt(0,c.lighter(125));g.setColorAt(1,c.darker(115));p.setPen(Qt::NoPen);p.setBrush(g);p.drawRoundedRect(r,radius,radius);}
inline void drawWorker(QPainter &p,double phase,bool moving,bool pushing,int direction){double swing=moving?std::sin(phase*6.2831853)*8:0;p.setPen(Qt::NoPen);p.setBrush(QColor(30,40,60,55));p.drawEllipse(QRectF(18,79,64,15));p.save();if(direction<0){p.translate(100,0);p.scale(-1,1);}artShape(p,{29,60+swing,17,29},QColor("#345a91"));artShape(p,{54,60-swing,17,29},QColor("#345a91"));artShape(p,{22,82+swing,25,10},QColor("#354455"));artShape(p,{53,82-swing,25,10},QColor("#354455"));artShape(p,{24,35,52,39},QColor("#f38c55"),14);artShape(p,{40,40,20,29},QColor("#4cacc9"));artShape(p,{pushing?67.0:15.0,43+swing,17,26},QColor("#ffd4a0"));artShape(p,{pushing?78.0:69.0,43-swing,15,26},QColor("#ffd4a0"));artShape(p,{29,10,42,37},QColor("#ffd4a0"),17);artShape(p,{24,5,52,19},QColor("#37a9c8"));p.setBrush(QColor("#30465b"));p.drawEllipse(QRectF(40,29,5,7));p.drawEllipse(QRectF(57,29,5,7));p.restore();}
// Original resolution-independent surface motifs, clipped to the tile.
inline void drawPattern(QPainter &p,int theme,bool wall){p.save();p.setClipRect(QRectF(7,7,86,86));p.setPen(QPen(QColor(255,255,255,wall?45:32),2));p.setBrush(Qt::NoBrush);switch(theme){case 0:for(int y=20;y<100;y+=22)p.drawLine(8,y,92,y);break;case 1:for(int x=15;x<100;x+=22)p.drawArc(QRectF(x,8,18,84),-90*16,180*16);break;case 2:for(int a=0;a<3;++a){p.save();p.translate(50,50);p.rotate(a*60);p.drawLine(-36,0,36,0);p.restore();}break;case 3:p.drawRoundedRect(QRectF(18,18,64,64),12,12);p.drawEllipse(QRectF(42,42,16,16));break;case 4:for(int y=15;y<90;y+=20)p.drawArc(QRectF(5,y,90,22),0,180*16);break;case 5:for(int y=25;y<90;y+=25){p.drawLine(7,y,93,y);const int x = (y % 2 != 0) ? 35 : 65; p.drawLine(x, y - 25, x, y);}break;case 6:for(int i=0;i<3;++i)p.drawEllipse(QRectF(15+i*24,15+i*20,20,20));break;case 7:p.drawLine(12,25,55,25);p.drawLine(55,25,55,75);p.drawLine(55,75,90,75);p.drawEllipse(QRectF(48,18,14,14));break;}p.restore();}
