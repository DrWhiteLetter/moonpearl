// Gemeinsames fuer dungeon9*.cpp: Relief (wie dinge.cpp), geschwungene Straenge, zweite Mauer in den Farben 1..7
#pragma once
#define main mauern_main
#include "mauern.cpp"
#undef main
// ---- Relief: Hoehe h(x,y) und Material m, Licht von oben (-y), weicher Schlagschatten, Kehlenschatten, schlanke Kontur
struct Hm{float h;int m;};
struct Li{float t,gl,li;int m;float h;};
template<class F> static Li relief(const F&f,float x,float y,float lx=0,float ly=-.62f){
  const float e=.07f;Hm c=f(x,y);float hx=(f(x+e,y).h-f(x-e,y).h)/(2*e),hy=(f(x,y+e).h-f(x,y-e).h)/(2*e);hx=cl(hx,-4,4);hy=cl(hy,-4,4);
  V n=norm({-hx,-hy,1.f}),L=norm({lx,ly,.78f}),B=norm(L+V{0,0,1});float dif=cl(dot(n,L),0,1),gl=powf(cl(dot(n,B),0,1),22);
  float oc=0,li=0;static const float R[4]={.35f,.9f,1.8f,3.0f};
  for(int i=0;i<8;i++){float a=i*.7854f,dx=cosf(a),dy=sinf(a);for(int k=0;k<4;k++){float d=f(x+dx*R[k],y+dy*R[k]).h-c.h;oc+=cl(d/R[k]-.15f,0,1.5f)*(k==0?.02f:.035f);if(k==0)li=std::max(li,ss(.45f,1.1f,d));}}
  float sh=0;for(int k=1;k<=6;k++){float s=k*.55f;float d=f(x-lx*0-(lx!=0?-lx*s:0),y+ly/.62f*s).h-c.h-s*1.15f;sh=std::max(sh,ss(-.1f,.7f,d)*(1-.10f*k));}
  float t=(.20f+.86f*dif*(1-.55f*sh))*cl(1.06f-oc,.3f,1);return {cl(t,0,1.15f),gl*(1-sh),li,c.m,c.h};}
static const float TIEF=-99;
static inline void ob(Hm&a,float h,int m){if(h>a.h){a.h=h;a.m=m;}}
static inline float smx(float a,float b,float k){return -smin(-a,-b,k);}
// weich verschmolzen mit dem Vorhandenen
static inline void wb(Hm&a,float h,float k){if(h<=TIEF)return;if(a.h<=TIEF||a.m!=1){ob(a,h,1);return;}a.h=smx(a.h,h,k);}
// gewoelbter Koerper aus einer 2D-Abstandsfunktion (innen negativ): Randradius r, Hoehe H, Sockel b
static inline float woelb(float d,float r,float H,float b=0){if(d>0)return TIEF;float q=1-cl(-d/r,0,1);return b+H*sqrtf(std::max(0.f,1-q*q));}
static inline float elli(float x,float y,float a,float b){float k=hypotf(x/a,y/b);return (k-1)*std::min(a,b);}
static inline float kap(float x,float y,float ax,float ay,float bx,float by,float ra,float rb){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-ax-dx*t,y-ay-dy*t)-mixf(ra,rb,t);}
static inline float kugel(float x,float y,float a,float b,float H,float o=0){float q=1-(x*x)/(a*a)-(y*y)/(b*b);return q<=0?TIEF:o+H*sqrtf(q);}
static float korn(float x,float y,int s){return fbm(x*.8f,y*.8f,0,0,s)-.5f+.35f*(rau(x*3,y*3,0,0,s+4)-.5f);}
static Pkt stein(std::initializer_list<int>r,const Li&l,float n,float k=1){Pkt p=ramp(r,.02f+.93f*l.t*k+.16f*n);return p;}
static void kante(Pkt&p,const Li&l,float a=.85f,int c=1){auf(p,ton(c,.9f),a*l.li);}
// Farben 9..d -> 1..5 (gleiche Toene, gelten in Reihe 2 und 4)
static Pkt um15(Pkt p){for(int i=1;i<6;i++){p.g[i]+=p.g[i+8];p.g[i+8]=0;}return p;}
#include "dungeon9k.h"
