// Reliefkern, Wandfratze und Waechter, Kopie aus dinge.cpp (dort weiter in Arbeit); siehe dungeon18.h
#pragma once
#include "mauer.h"
namespace di{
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
// Wand mit den Farben der Reihe 2 (auch die Randsteine)
// Mauer mit 1..5 statt 9..d (gleiche Farben, gilt auch in Reihe 4)
static Pkt mauer15(float u,float v){Pkt p=mauer(u,v);for(int i=1;i<6;i++){p.g[i]+=p.g[i+8];p.g[i+8]=0;}return p;}
static Pkt wandp2(float u,float v){Pkt p=mauerR(u,v);p.g[3]+=p.g[14];p.g[14]=p.g[15];p.g[15]=0;return p;}
// ---- Fratze in der Mauer: v quer (0..32), u 0..24; Augen Farbe 6/7 (Reihe 4)
static Hm fratzeh(float v,float u){float x=fabsf(v-16);Hm h{TIEF,0};
  ob(h,kugel(x,u-19.f,14.6f,13.5f,3.6f),1);wb(h,kugel(x,u-9.3f,11.9f,8.9f,5.6f),1.2f);
  wb(h,woelb(kap(x,u,11.6f,12.5f,12.2f,26.f,3.0f,3.0f),3.0f,2.6f,2.4f),1.2f);                    // Schulter
  wb(h,woelb(elli(x-6.9f,u-18.6f,4.3f,4.9f),3.6f,2.8f,2.6f),1.4f);                                // Wange
  float br=kap(x,u,10.0f,5.0f,2.0f,9.9f,1.7f,2.1f);wb(h,woelb(br,2.0f,2.3f,4.6f),1.3f);             // Brauen
  wb(h,woelb(kap(x,u,0,2.6f,0,9.0f,1.6f,1.3f),1.6f,1.2f,5.0f),1.0f);                             // Stirnkamm
  wb(h,woelb(kap(x,u,0,10.f,0,16.6f,2.0f,2.2f),2.1f,2.9f,4.4f),1.2f);                              // Schnauze
  float c=cosf(.52f),s=sinf(.52f),ex=x-5.3f,ey=u-10.9f,a=ex*c-ey*s,b=ex*s+ey*c;float d=elli(a,b,2.9f,1.45f);
  if(d<.75f&&br>-.3f){h.h=std::min(h.h,3.9f-.9f*ss(.75f,.2f,d));h.m=1;if(d<0){h.h=3.0f+.9f*sqrtf(std::max(0.f,1-a*a/8.4f-b*b/2.1f));h.m=2;}}
  float mu=std::max(x-6.2f,std::max(18.6f-u+.03f*x*x,u-26));if(mu<0&&h.h<8.f){h.h=1.2f;h.m=3;float z=kap(x,u,3.6f,19.2f,3.3f,22.4f,.95f,.12f);if(z<0){h.h=2.8f+.5f*sqrtf(std::max(0.f,-z));h.m=4;}}
  float nl=hypotf(x-1.0f,u-16.4f);if(nl<.5f&&h.m==1)h.h-=.8f*ss(.5f,.2f,nl);
  if(h.m==1){float w=u-1.6f-.09f*x*x;for(float z:{0.f,2.0f})h.h-=.35f*ss(.32f,.08f,fabsf(w-z-1.6f))*ss(9.5f,8.f,x)*ss(1.2f,2.f,x)*(br>1.0f&&u<9);}
  return h;}
static Pkt fratze(float v,float u){Li l=relief(fratzeh,v,u);float X=fabsf(v-16);if(l.h<=TIEF){Pkt p=mauer15(u,v);auf(p,ton(1,.9f),.5f*ss(15.f,10.5f,hypotf(X,(u-11)*1.1f)));kante(p,l);return p;}
  float n=korn(X,u,321);Pkt p;if(l.m==2){float c=cosf(.52f),s=sinf(.52f),ex=X-5.3f,ey=u-10.9f,a=ex*c-ey*s,b=ex*s+ey*c;float d=hypotf(a/2.9f,b/1.45f);p=ramp({6,6,7},ss(.3f,1.f,d));hell(p,1.12f-.2f*d);auf(p,ton(1,.9f),.92f*ss(.62f,.42f,fabsf(a+.1f)*(1+.25f*b*b)));auf(p,ton(8,1.f),(1-ss(.18f,.42f,hypotf(a+.8f,b+.55f)))*.0f);}
  else if(l.m==3)p=ton(1,.8f);else if(l.m==4)p=ramp({3,4,5},.3f+.8f*l.t);else{p=stein({1,2,3,4,5},l,n*1.15f,.88f);auf(p,ton(5,1.f),.30f*l.gl);}
  kante(p,l);return p;}
static Pkt sockelp(float v,float y,int fl,int fl2,int li,float du){float X=fabsf(v-16),d=rund2(X,y-16,15.6f,15.6f,.6f);float n=korn(X,y,501);Pkt p=ramp({1,fl2,fl},.80f+.25f*n);auf(p,ton(li,1.f),.6f*strich(d+.95f,.22f,.16f)*ss(20,2,y));if(y>28.6f){p=ramp({1,fl2,li},.92f-.25f*ss(29.4f,31.4f,y)+.1f*n);auf(p,ton(li,1.2f),.7f*strich(y-29.1f,.2f,.16f));auf(p,ton(1,.9f),.5f*strich(y-28.6f,.12f,.14f));}
  auf(p,ton(1,.9f),du);auf(p,ton(1,.9f),ss(-.42f,-.1f,d));return p;}
// ---- Einaeugiger Waechter 32x32: Farben 5 7 6 (Koerper), 1 2 3 4 (Sockel, Auge)
static Hm zyklopeh(float v,float y){float x=fabsf(v-16);Hm h{0,0};
  ob(h,kugel(x,y-20.5f,9.6f,8.6f,5.6f),1);                                               // Bauch
  ob(h,woelb(kap(x,y,11.4f,15.4f,11.8f,23.6f,3.0f,2.6f),2.9f,3.0f,3.0f),1);                 // Arme
  ob(h,kugel(x-10.8f,y-25.2f,2.9f,2.5f,2.4f,4.3f),2);                                         // Haende
  ob(h,kugel(x-6.4f,y-27.4f,4.1f,2.9f,3.4f,4.8f),2);                                          // Fuesse
  if(h.m==2&&y>27){float t=fabsf(remainderf(x-6.4f,2.2f));h.h-=.7f*ss(.4f,.1f,fabsf(t-1.1f));}
  ob(h,kugel(x-8.0f,y-5.0f,3.8f,3.7f,3.6f,3.6f),2);                                             // Ohren
  if(hypotf(x-8.2f,y-5.2f)<2.0f&&h.m==2){h.h=5.6f;h.m=3;}
  ob(h,kugel(x,y-12.4f,9.4f,9.2f,6.6f,2.2f),1);                                                    // Kopf
  float r=hypotf(x,y-12.8f);ob(h,woelb(fabsf(r-4.7f)-.85f,.85f,1.2f,8.0f),2);if(r<4.0f)h={6.6f+2.4f*sqrtf(1-r*r/17),4};
  float lid=std::max(r-4.9f,y-10.9f+.05f*x*x);if(lid<0)ob(h,woelb(lid,1.2f,1.0f,9.2f),2);
  ob(h,woelb(kap(x,y,0,3.4f,0,6.6f,1.6f,1.2f),1.6f,1.3f,7.4f),2);
  float mu=std::max(fabsf(y-19.8f-.05f*x*x)-.75f,x-5.4f);if(mu<0){h={5.0f,5};float z=x-3.6f;if(fabsf(z)<.8f-(y-19.4f)*.35f&&y>19)h={7.4f,6};}
  return h;}
static Pkt zyklop(float v,float y){float X=fabsf(v-16);Li l=relief(zyklopeh,v,y);float n=korn(X,y,511);if(l.m==0){float sh=0;for(int i=1;i<5;i++)sh=std::max(sh,ss(.5f,3.f,zyklopeh(v,y-i*.8f).h)*(1.05f-.18f*i));Pkt p=sockelp(v,y,2,2,4,.6f*sh);kante(p,l);return p;}
  Pkt p;if(l.m==4){float r=hypotf(X,y-13.2f);p=ramp({3,4,8},.35f+.65f*l.t);auf(p,ramp({2,3},.7f*ss(11.f,15.5f,y)),ss(2.3f,2.05f,r));auf(p,ton(1,.85f),std::max(ss(1.3f,1.05f,r),.85f*strich(r-2.25f,.15f,.16f)));auf(p,ton(8,1.f),.95f*ss(.8f,.55f,hypotf(X-.0f,y-11.7f)));}
  else if(l.m==5)p=ton(1,.8f);else if(l.m==6)p=ton(4,1.f);else{p=ramp({1,5,7,6},(l.m==3?.0f:.06f)+(l.m==3?.6f:.90f)*l.t+.14f*n);auf(p,ton(8,1.f),.38f*l.gl);}
  kante(p,l);return p;}
}
