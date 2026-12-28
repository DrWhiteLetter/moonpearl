// Gemeinsames fuer dungeon13*.cpp (Kachelsaetze 13, 15, 17, 20): Hoehlenfels, Mauer, Relief und fertige Boeden der Nachbarn
#pragma once
#include "fels6.h"
#include "dungeon4.h"
#include "dungeon18_relief.h"
#define main main_bo
namespace bo{
#include "boeden_neu.cpp"
}
#undef main
static const float TAU=6.2831853f;
static inline float w0(float a,float P){return a-P*roundf(a/P);} // naechste Wiederholung, -P/2..P/2
static inline float lin(float x,float y,float ax,float ay,float bx,float by){return strecke(x,y,ax,ay,bx,by);}
static inline float elli4(float x,float y,float a,float b){return (hypotf(x/a,y/b)-1)*std::min(a,b);}
static inline float kappe(float x,float y,float ax,float ay,float bx,float by,float ra,float rb){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-ax-dx*t,y-ay-dy*t)-mixf(ra,rb,t);}
struct Pt2{float x,y;};
