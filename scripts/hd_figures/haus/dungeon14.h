// Ganonsturm (Kachelsatz 14): Mauer mit Zahnfries, Dreiecksband und gemeinsame Helfer
#pragma once
#include "mauer.h"
static const float TAU14=6.2831853f;
struct Q2{float x,y;};
static float wrp(float a,float P){a=fmodf(a+P*64.5f,P);return a-P/2;}
static float str2(float x,float y,Q2 a,Q2 b){float dx=b.x-a.x,dy=b.y-a.y,t=cl(((x-a.x)*dx+(y-a.y)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-a.x-t*dx,y-a.y-t*dy);}
static float zug2(float x,float y,const std::vector<Q2>&K){float d=99;for(size_t i=0;i+1<K.size();i++)d=std::min(d,str2(x,y,K[i],K[i+1]));return d;}
static float korn14(float x,float y,int s){return fbm(x*.8f,y*.8f,0,0,s)-.5f+.35f*(rau(x*3,y*3,0,0,s+4)-.5f);}
// Farben 9..d -> 1..5 (gleiche Toene, gilt auch in Reihe 4)
static Pkt um15(Pkt p){for(int i=1;i<6;i++){p.g[i]+=p.g[i+8];p.g[i+8]=0;}return p;}
// ---- Relief: Hoehe h(x,y), Material m; Licht von oben, Schlagschatten, Kehlen, Kontur
struct Hm{float h;int m;};
struct Li{float t,gl,li;int m;float h;};
static const float TIEF=-99;
template<class F> static Li relief(const F&f,float x,float y){
  const float e=.07f;Hm c=f(x,y);float c0=std::max(c.h,-1.f);auto H=[&](float a,float b){return std::max(f(a,b).h,-1.f);};
  float hx=cl((H(x+e,y)-H(x-e,y))/(2*e),-4,4),hy=cl((H(x,y+e)-H(x,y-e))/(2*e),-4,4);
  V n=norm({-hx,-hy,1.f}),L=norm({0,-.62f,.78f}),B=norm(L+V{0,0,1});float dif=cl(dot(n,L),0,1),gl=powf(cl(dot(n,B),0,1),22),oc=0,li=0;static const float R[4]={.35f,.9f,1.8f,3.0f};
  for(int i=0;i<8;i++){float a=i*.7854f;for(int k=0;k<4;k++){float d=H(x+cosf(a)*R[k],y+sinf(a)*R[k])-c0;oc+=cl(d/R[k]-.15f,0,1.5f)*(k==0?.02f:.035f);if(k==0)li=std::max(li,ss(.45f,1.1f,d));}}
  float sh=0;for(int k=1;k<=6;k++){float s=k*.55f,d=H(x,y-s)-c0-s*1.15f;sh=std::max(sh,ss(-.1f,.7f,d)*(1-.10f*k));}
  return {cl((.20f+.86f*dif*(1-.55f*sh))*cl(1.06f-oc,.3f,1),0,1.15f),gl*(1-sh),li,c.m,c.h};}
static inline void ob(Hm&a,float h,int m){if(h>a.h){a.h=h;a.m=m;}}
static inline float smx(float a,float b,float k){return -smin(-a,-b,k);}
static inline void wb(Hm&a,float h,float k){if(h<=TIEF)return;if(a.h<=TIEF||a.m!=1){ob(a,h,1);return;}a.h=smx(a.h,h,k);}
static inline float woelb(float d,float r,float H,float b=0){if(d>0)return TIEF;float q=1-cl(-d/r,0,1);return b+H*sqrtf(std::max(0.f,1-q*q));}
static inline float elli(float x,float y,float a,float b){return (hypotf(x/a,y/b)-1)*std::min(a,b);}
static inline float kap(float x,float y,float ax,float ay,float bx,float by,float ra,float rb){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-ax-dx*t,y-ay-dy*t)-mixf(ra,rb,t);}
static inline float kugel(float x,float y,float a,float b,float H,float o=0){float q=1-(x*x)/(a*a)-(y*y)/(b*b);return q<=0?TIEF:o+H*sqrtf(q);}
static inline float drei(float x,float y,float h,float w){float l=hypotf(h,w);return std::max(-y,((x<0?-x:x)*h+(y-h)*w)/l);} // Dreieck: Grundseite y=0 halb w, Spitze y=h
static void kante14(Pkt&p,const Li&l,float a=.85f,int c=1){auf(p,ton(c,.9f),a*l.li);}
// ---- Mauer. u = Abstand von aussen, v laengs. eng = Periode 8 (Schraegen)
static float traufe(float v){float X=fabsf(wrp(v-4,8));return 2.0f+3.0f*sqrtf(std::max(0.f,1-X*X/14.8f))-.5f*ss(3.2f,4.f,X);}   // Unterkante der Rundlinge
static float zahn(float v,bool eng=false){float X=eng?1.7f*fabsf(wrp(v-4,8)):fabsf(wrp(v-4,16)),q=X/8;if(eng)q=std::min(q,1.f);return 15.45f-4.6f*(q<.5f?1.35f*q:1-1.3f*(1-q)*(1-q))-.0f;}
static Pkt mauer14(float u,float v,bool eng=false){
  if(u>=20)return mauer(u,v);
  int P=eng?8:16;v=fmodf(v+320,P);float n=fbm(v*.75f,u*.75f,P*3/4,0,701)-.5f,k=rau(v*3,u*3,P*3,0,702)-.5f,r=.35f*(rau(v,u,P,0,703)-.5f);
  float X=wrp(v-4,8),T=traufe(v),Z=zahn(v,eng)+r;Pkt p;
  if(u<T){ // Rundlinge aus hellem Stein
    float d=T-u,t=.80f+.18f*n+.05f*k+.20f*ss(2.6f,1.2f,u)-.42f*ss(1.9f,.2f,d)-.10f*fabsf(X)/4;
    p=ramp({11,12,13},t);auf(p,ton(12,1.f),.8f*ss(1.0f,.2f,u));                                         // laeuft oben in den Mauerkoerper aus
    auf(p,ton(10,.95f),.60f*ss(.60f,.12f,4-fabsf(X))*ss(.9f,2.2f,u));auf(p,ton(9,.9f),.9f*ss(.34f,.06f,d));}
  else if(u<Z){ // Putzfries mit Zaehnen
    float a=u-T,b=Z-u,t=.50f+.42f*n+.10f*k-.62f*ss(1.9f,.5f,a)+.22f*ss(1.7f,2.4f,a)*ss(4.2f,2.6f,a)+.10f*ss(9.f,3.f,u-5);
    t+=.30f*ss(1.0f,.62f,b)*ss(.2f,.45f,b);p=ramp({10,11,12},t*.80f+.08f);auf(p,ton(9,.9f),.85f*ss(1.1f,.35f,a));
    auf(p,ton(10,.95f),.75f*strich(b-1.75f,.14f,.22f)*ss(3.0f,4.2f,a));auf(p,ton(12,1.02f),.40f*strich(b-1.35f,.10f,.2f)*ss(3.0f,4.2f,a));
    auf(p,ton(9,.9f),.95f*ss(.34f,.08f,b));}
  else{ // dunkles Quaderwerk dahinter
    float X2=fmodf(v+P-7.0f,P)-P/2.f,d=u-Z;p=quader({9,10,11},X2,u-15.2f,P/2.f-.1f,4.5f,.48f,v,u,P,711);auf(p,ton(9,.9f),.70f*ss(1.9f,.2f,d));}
  return p;}
// ---- Randstein: tuerkises Band mit eingelegten Dreiecken (a = 0..8 ab Mauer, Periode 8, spiegelgleich)
static Pkt band14(float a,float v,bool ohne=false){
  float X=fabsf(wrp(v,8)),n=fbm(fabsf(wrp(v-4,8))*.7f,a*.7f,0,0,721)-.5f;Pkt p=ton(15,1.02f+.34f*n+.14f*ss(1.9f,1.1f,a)-.12f*ss(4.5f,6.5f,a));
  auf(p,ton(9,.92f),ss(.95f,.62f,a));auf(p,ton(9,.92f),ss(7.05f,7.35f,a));
  if(!ohne){float d=-drei(X,6.55f-a,4.6f,3.75f); // Dreieck, Spitze zur Mauer
    auf(p,ton(9,.85f),.85f*ss(-.62f,-.22f,d));if(d>-.1f){Pkt q=ton(14,1.05f+.3f*n+.12f*ss(5.f,2.5f,a));Pkt i=ton(15,1.22f+.3f*n-.10f*ss(3.f,6.f,a));auf(q,ton(9,.85f),.55f*strich(d-.72f,.06f,.16f));auf(q,i,ss(.70f,.86f,d));auf(p,q,ss(-.1f,.1f,d));}}
  return p;}
static Pkt wand14(float u,float v){return u<24?mauer14(u,v):band14(u-24,v);}
static Pkt wandecke14(float x,float y,bool vor=false){
  bool h=vor?y>x:y<x;float u=h?y:x,v=h?x:y,d=fabsf(x-y)*.707f;Pkt p;
  if(u<24){p=mauer14(u,v);float T=traufe(v);auf(p,ton(9,.9f),(u<T?.40f:.8f)*ss(.42f,.12f,d));
    if(!vor&&x<7.4f&&y<7.4f){float X=x-3.4f,Y=y-3.4f,r=-rund2(X,Y,3.9f,3.9f,2.6f);if(r>-.1f){float n=korn14(x,y,731),k=hypotf(X-.2f,Y-.2f);Pkt q=ramp({11,12,13},.84f+.3f*n-.34f*ss(2.2f,.3f,r)*ss(-1.f,3.f,X+Y));
      auf(q,ton(10,.95f),.5f*strich(k-1.75f,.16f,.25f));auf(q,ton(13,1.03f),.6f*ss(1.3f,.6f,hypotf(X,Y+.3f)));auf(q,ton(12,1.f),.8f*ss(1.0f,.2f,std::min(x,y)));auf(q,ton(9,.9f),.9f*ss(.34f,.06f,r)*ss(.4f,1.6f,std::min(x,y)));auf(p,q,ss(-.08f,.1f,r));}}}
  else{float a=u-24;bool nah=vor?v>27.9f:v<28.1f;p=band14(a,v,nah);
    float X=x-28,Y=y-28;if(!vor){X=x-29.2f;Y=y-29.2f;}else{X=x-26.8f;Y=y-26.8f;}float e=1.55f-fabsf(X)-fabsf(Y);float n=korn14(x,y,733);auf(p,ton(9,.85f),.8f*ss(-.7f,-.3f,e));auf(p,ton(14,1.05f+.3f*n),ss(-.12f,.12f,e));auf(p,ton(15,1.2f),ss(.62f,.8f,e));}
  return p;}
static Pkt schraeg14(float x,float y){float u=x+y-8,v=(x-y)*.5f+4;if(u<0)return ton(12,1.f);if(u>=32){Pkt p=ramp({10,11,12},.5f+.4f*(fbm(x*.5f,y*.5f,0,0,735)-.5f));schattig(p,9,.75f*ss(32.7f,32.f,u));return p;}return u<24?mauer14(u,v,true):band14(u-24,v);}
