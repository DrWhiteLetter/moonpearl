// Gemeinsame Helfer der Gruppe dungeon1. Bildraum b: x rechts, y oben im Bild, z zum Betrachter; Weltraum w wie kern.h
#pragma once
#include "dungeon1_kern.h"
typedef std::function<Tr(V)> Fn;
static inline V bild(V w){return rx(w,KAM);} static inline V welt(V b){return rx(b,-KAM);}
static inline float kap(V p,V a,V b,float r){return kegel(p,a,b,r*1.001f,r);}
static inline float ring(V p,float R,float r){float q=sqrtf(p.x*p.x+p.z*p.z)-R;return sqrtf(q*q+p.y*p.y)-r;} // um y
static inline float kette(V p,std::vector<V>a,std::vector<float>r,float k=.6f){float d=1e9f;for(size_t i=0;i+1<a.size();i++)d=smin(d,kegel(p,a[i],a[i+1],r[i],r[i+1]==r[i]?r[i]*.999f:r[i+1]),k);return d;}
static inline float lin(float d,float w){return ss(w,w*.45f,fabsf(d));}
static inline float strich(float x,float y,float ax,float ay,float bx,float by,float w){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return ss(w,w*.5f,hypotf(x-ax-dx*t,y-ay-dy*t));}
static void dazu(Figur&F,std::string n,Fn f,int ges=0,float sc=1,float ox=0,float oy=0,std::function<V(V)>dreh=nullptr,int bw=16,int bh=16,float alpha=1){ // dreh: Welt -> Modell
  auto D=dreh?dreh:[](V p){return p;};F.teile.push_back({n,[=](V p){Tr t=f(D(p*(1/sc)));t.d*=sc;return t;},[=](V p){return D(p*(1/sc));},ox,oy,ges,bw,bh,alpha});}
