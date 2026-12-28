// Dungeons Kachelsatz 14 und 8, Teil 2: Wandreliefs, Torstuerze, Eulentor, Statuen (d14_)
#include "dungeon14.h"
#include <cstdlib>
static Pkt ziegel(float u,float v,int s=0){static const float G[]={0,3.5f,6.5f,9.5f,11.5f,13.5f,15.5f,17.5f,19.5f,21.5f,23.5f,25.5f};int i=0;while(i<10&&u>=G[i+1])i++;float h=G[i+1]-G[i],f=u-G[i];
  float g=fbm(v*.75f,u*1.4f,6,0,131+s)-.5f,t=.90f+.26f*g+.10f*ss(.75f,.3f,f)-.24f*ss(h-.9f,h-.15f,f);Pkt p=ramp({9,10,11},.46f*t+.02f*ss(8,2,u));
  auf(p,ton(9,.85f),.92f*ss(.36f,.12f,std::min(i?f:9.f,h-f)));if(!i)auf(p,ton(9,.85f),.95f*ss(.62f,.35f,u));
  static const float J[]={.5f,4.5f,.5f,4.5f,7.5f,.5f,4.5f,.5f,4.5f,7.5f,.5f};auf(p,ton(9,.85f),.85f*ss(.34f,.12f,fabsf(remainderf(v-J[i],i<3?16:8))));return p;} // wie mauern.cpp
typedef std::initializer_list<int> Reihe;static const Reihe ST={9,10,11,12,13};static float per16(float v){return fmodf(v+3200,16);}static Pkt zinnen(float,float){return ton(9);}
static Pkt mauer2(float u,float v){v=per16(v);float X=v-8,A=fabsf(X);Pkt p=ton(9,.95f);
  if(u<8){ // Krone: heller Saum, darunter verzierte Bloecke mit Rosette
    float n=fbm(v*.75f,u*.75f,12,0,311)-.5f,f=rau(v*3,u*3,48,0,312)-.5f;
    if(u<1.25f){p=ramp({11,12,13},.93f+.12f*n);auf(p,ton(9,.9f),.8f*ss(1.0f,1.25f,u));}
    else{float d=-rund2(X,u-4.5f,7.72f,3.05f,1.0f);
      if(d>-.1f){float t=.70f+.22f*n+.05f*f+.22f*ss(.95f,.45f,d)*ss(.4f,-1.8f,u-4.5f)-.22f*ss(1.f,.3f,d)*ss(.4f,2.f,u-4.5f);
        Pkt q=ramp(ST,t);float d2=-rund2(X,u-4.5f,1.5f,1.95f,.4f); // Feld in der Mitte; Rosetten bei 4 und 12, damit keine Kachelgrenze sie schneidet
        if(d2>-.1f){Pkt k=ramp({9,10,11},.62f+.25f*n+.25f*ss(-.4f,1.5f,u-4.5f)*ss(.9f,.3f,d2));auf(k,ton(9,.9f),.75f*ss(.34f,.10f,d2));auf(q,k,ss(-.08f,.1f,d2));}
        float r=hypotf(A-4.25f,u-4.5f);if(r<2.3f){float w=(u-4.5f)/std::max(r,.01f);Pkt k=ramp(ST,r>1.05f?.72f-.24f*w*ss(1.0f,1.8f,r):.86f-.34f*w*r);auf(k,ton(9,.9f),.9f*std::max(strich(r-2.12f,.12f,.14f),strich(r-1.12f,.18f,.14f)));auf(q,k,ss(2.3f,2.15f,r));}
        auf(q,ton(9,.9f),.95f*ss(.38f,.12f,d));auf(p,q,ss(-.08f,.12f,d));}}}
  else if(u<16){ // Diamantquader, je 8 breit
    float Y=u-12.0f,x=fmodf(v,8)-4,w=3.85f,h=3.7f,d=-rund2(x,Y,w,h,.35f);int s=(int)(v/8);float n=fbm(v*.75f,u*.75f,12,0,321)-.5f,f=rau(v*3,u*3,48,0,322)-.5f;
    if(d>-.1f){float ax=fabsf(x)/w,ay=fabsf(Y)/h;float t;float e=ax-ay; // Facetten
      float to=Y<0?.80f:.30f,ts=x<0?.60f:.46f;t=mixf(to,ts,ss(-.05f,.05f,e));t+=.05f*(s?1:-1)*.5f+.20f*n+.05f*f;
      Pkt q=ramp({9,10,11,12,13},t*.92f);auf(q,ton(9,.9f),.30f*strich(e,.035f,.05f));auf(q,ton(13,1.f),.40f*ss(.16f,.04f,std::max(ax,ay)));
      auf(q,ton(9,.9f),.95f*ss(.36f,.10f,d));auf(p,q,ss(-.08f,.1f,d));}}
  else if(u<20){p=quader({9,10,11,12},X,u-18.05f,7.9f,1.95f,.55f,v,u,16,331);auf(p,ton(9,.9f),.25f*ss(17.4f,16.f,u));}
  else if(u<24){float x=fmodf(v+8,16)-8;p=quader({9,10,11,12},x,u-22.0f,7.9f,1.95f,.40f,v,u,16,341);}
  else p=zinnen(u-24,v);
  return p;}
static const std::initializer_list<int> S5={1,2,3,4,5};
// ================= Dreiecksrelief 32x24 mit gruenem Glas (Reihe 2/4) =================
static Hm dreih(float v,float y){float X=v-16,A=fabsf(X);Hm h{TIEF,0};
  auto horn=[&](float ax,float ay,float bx,float by,float cx,float cy,float r){float d=smin(kap(A,y,ax,ay,bx,by,r,r*.85f),kap(A,y,bx,by,cx,cy,r*.85f,.35f),.6f);ob(h,woelb(d,1.7f,1.7f,.3f),1);};
  horn(6.f,11.f,11.2f,9.6f,14.4f,4.6f,1.75f);horn(4.f,7.6f,7.0f,5.6f,8.2f,2.2f,1.35f);horn(10.f,16.f,13.8f,14.6f,15.2f,10.6f,1.25f);
  float Y=21.9f-y;const float H=17.8f,W=14.7f;float d=drei(X,Y,H,W);if(d<0){float s1=drei(X,Y-H/2,H/2,W/2),s2=drei(A-W/2,Y,H/2,W/2),s=std::min(s1,s2);
    float g=-s-.95f;if(s<0&&g>0&&y>8.2f)h={1.5f+.9f*ss(0.f,1.3f,g),2};else if(s>=0&&s>.55f&&-d>1.2f)h={.4f,3};else h={2.9f+.5f*ss(0,.5f,std::min(-d,s<0?-s+.2f:1.f)),1};}
  return h;}
static Pkt dreir(float v,float y){Li l=relief(dreih,v,y);float n=korn14(fabsf(v-16),y,901);if(l.h<=TIEF){Pkt p=um15(mauer14(y,v));float s=0;for(int i=1;i<4;i++)s=std::max(s,(dreih(v,y-i*.8f).h>TIEF?1.f:0.f)*(1-.25f*i));auf(p,ton(1,.9f),.55f*s);kante14(p,l,.95f);return p;}
  if(l.m==2){Pkt p=ramp({7,6},.10f+.75f*l.t+.3f*n);auf(p,ton(6,1.45f),.8f*l.gl+.25f*ss(.0f,.8f,sinf((v+y)*1.1f)-.45f));auf(p,ton(1,.9f),.7f*l.li);return p;}
  if(l.m==3)return ton(1,.8f);Pkt p=ramp({2,3,4,5},.06f+.98f*l.t+.14f*n);kante14(p,l,.7f);return p;}
// ================= Sturz ueber dem Fratzentor: Hoerner und Juwel (u 0..8, A ab Mitte) =================
static Hm kroneh(float a,float u){float A=fabsf(a);Hm h{TIEF,0};float d=rund2(A,u-4.4f,15.4f,3.5f,1.0f);ob(h,woelb(d,1.1f,1.0f,.2f),1);if(A<10.2f&&u>2.6f&&rund2(A,u-6.4f,9.8f,3.4f,1.2f)<0)h={.0f,3};
  float k=smin(kap(A,u,2.4f,6.6f,5.8f,6.4f,1.35f,1.25f),kap(A,u,5.8f,6.4f,8.4f,2.2f,1.25f,.35f),.8f);ob(h,woelb(k,1.4f,1.9f,1.0f),1);
  ob(h,woelb(hypotf(a,u-3.6f)-3.1f,1.f,1.1f,1.4f),1);if(hypotf(a,u-3.6f)<2.05f)h={1.2f+1.5f*sqrtf(std::max(0.f,1-powf(hypotf(a,u-3.6f)/2.1f,2))),2};
  float t=rund2(A-12.8f,u-5.f,1.5f,1.7f,.4f);if(t<0)h={h.h-.5f*ss(0,.5f,-t),1};return h;}
static Hm sturzh(float a,float u){float A=fabsf(a);Hm h{TIEF,0};ob(h,woelb(rund2(A,u-4.7f,15.4f,3.2f,1.0f),1.1f,1.1f,.2f),1);
  float s=rund2(A-8.9f,u-4.9f,3.9f,1.5f,.5f);if(s<0)h={h.h-.9f*ss(0,.45f,-s),s<-.4f?3:1};
  float m=rund2(A,u-4.6f,4.1f,2.9f,.9f);ob(h,woelb(m,.8f,1.1f,1.2f),1);float g=rund2(A,u-4.6f,2.7f,1.6f,.6f);if(g<0)h={1.5f+1.1f*ss(0,.9f,-g),2};if(hypotf(A-14.0f,u-4.8f)<.6f)h.h+=.5f;return h;}
template<class F> static Pkt sturzf(const F&f,float a,float u){Li l=relief(f,a,u);float n=korn14(fabsf(a),u,911);if(l.h<=TIEF){Pkt p=u<3?ton(12,1.f):ton(9,.9f);kante14(p,l,u<1.4f?.35f:.9f,9);return p;}
  if(l.m==3)return ramp({9,15},.10f+.35f*ss(3.f,7.f,u));if(l.m==2){Pkt p=ramp({15,14},.10f+1.0f*l.t);auf(p,ton(13,1.02f),.85f*ss(.7f,.35f,hypotf(a+.6f,u-3.4f)));auf(p,ton(9,.9f),.8f*l.li);return p;}
  Pkt p=ramp({10,11,12,13},.08f+1.0f*l.t+.16f*n);auf(p,ton(12,1.f),.7f*ss(1.5f,.8f,u));kante14(p,l,.8f,9);return p;}
// ================= Drachenkopf mit Ring auf Wandplatte 16x32 (Reihe 2) =================
static Hm drache(float v,float y){float X=v-8,A=fabsf(X);Hm h{0,0};float pl=rund2(A,y-15.6f,7.75f,15.2f,.8f);if(pl>0)return{-.6f,4};h={.5f*ss(0,.8f,-pl),4};float in=rund2(A,y-15.6f,6.4f,13.8f,.8f);if(in<0)h={.5f-.4f*ss(0,.4f,-in),0};
  {float r=hypotf(X,(y-25.2f)*1.05f);ob(h,woelb(fabsf(r-4.3f)-1.05f,1.05f,1.5f,.6f),2);}                                            // Ring
  auto w=[&](float d,float r,float H,float b,float k){if(d<0||h.m==1)wb(h,woelb(d,r,H,b),k);};
  w(smin(kap(A,y,2.6f,9.f,5.2f,5.4f,1.3f,.95f),kap(A,y,5.2f,5.4f,5.8f,1.6f,.95f,.25f),.7f),1.2f,1.6f,.8f,.4f);                        // Hoerner
  w(kap(A,y,3.6f,12.f,6.5f,9.0f,1.2f,.2f),1.f,1.2f,.6f,.4f);w(kap(A,y,3.2f,14.2f,6.1f,13.4f,1.0f,.2f),.9f,1.0f,.6f,.4f);w(kap(A,y,2.6f,17.f,5.2f,17.4f,.9f,.2f),.8f,.9f,.6f,.4f); // Wangenstacheln
  w(elli(X,y-10.6f,3.9f,4.2f),3.2f,2.6f,.7f,.6f);w(kap(X,y,0,12.f,0,20.4f,3.1f,1.9f),2.4f,3.0f,.7f,.8f);w(elli(X,y-20.6f,2.5f,2.0f),1.8f,3.2f,.8f,.6f);   // Schaedel, Schnauze
  w(kap(A,y,.9f,12.6f,3.6f,9.9f,.7f,.6f),.7f,1.4f,2.7f,.3f);w(kap(X,y,0,6.8f,0,16.f,.55f,.3f),.55f,.7f,3.2f,.3f);                         // Brauen, Grat
  if(elli(A-2.15f+(y-12.9f)*.5f,y-12.9f,1.05f,.75f)<0)h={2.3f,3};if(hypotf(A-1.0f,(y-20.4f))<.5f)h={2.4f,3};
  if(fabsf(y-22.0f-.12f*A*A)<.32f&&A<2.6f)h={1.4f,3};return h;}
static Pkt drachef(float v,float y){Li l=relief(drache,v,y);float n=korn14(fabsf(v-8),y,921);if(y<.5f)return ton(4,1.f);if(l.m==3)return ton(1,.8f);
  Pkt p=l.m==1?ramp({2,3,4,5},.02f+1.02f*l.t+.12f*n):l.m==2?ramp({1,2,3,4,5},.02f+.92f*l.t+.08f*n):l.m==4?ramp({1,2,3,4},.08f+.80f*l.t+.2f*n):ramp({1,2,3},.10f+.55f*l.t+.25f*n);if(l.m==2)auf(p,ton(5,1.05f),.6f*l.gl);kante14(p,l,.75f);return p;}
// ================= Torwaechter 24x32: gehoerntes Haupt, Maul mit Schieferzunge (Reihe 2: 6 7 grau) =================
static Hm wacht(float x,float y){float X=x-12,A=fabsf(X);if(y>28.4f)return{0,5};Hm h{0,0};float pl=rund2(A,y-14.2f,11.75f,13.6f,.6f);if(pl>0)return{-.8f,3};h={.7f*ss(0,.8f,-pl),4};float in=rund2(A,y-14.0f,10.2f,12.0f,.8f);if(in<0)h={.7f-.6f*ss(0,.4f,-in),0};
  auto w=[&](float d,float r,float H,float b,float k){if(d<0||h.m==1)wb(h,woelb(d,r,H,b),k);};
  w(smin(kap(A,y,4.2f,8.6f,8.4f,8.0f,1.9f,1.6f),kap(A,y,8.4f,8.0f,9.6f,2.6f,1.6f,.3f),1.f),1.6f,2.2f,.8f,.5f);                         // Hoerner
  w(elli(X,y-12.f,7.4f,7.2f),5.f,3.4f,.8f,.8f);w(elli(A-6.0f,y-17.5f,3.2f,4.0f),2.8f,2.6f,.8f,1.0f);w(rund2(X,y-21.f,6.6f,4.6f,2.6f),2.6f,2.6f,.8f,.8f); // Schaedel, Wangen, Kiefer
  w(kap(A,y,1.2f,11.4f,6.4f,8.6f,1.15f,.8f),1.f,1.6f,3.6f,.4f);w(kap(X,y,0,9.8f,0,15.2f,1.1f,1.9f),1.6f,2.0f,3.7f,.5f);w(elli(A-1.7f,y-15.6f,1.5f,1.15f),1.1f,1.5f,4.0f,.4f);  // Brauen, Nase
  if(elli(A-4.1f+(y-12.6f)*.35f,y-12.6f+.25f*(A-4),1.9f,1.05f)<0)h={2.8f,3};if(hypotf(A-4.0f,y-12.7f)<.55f)h={3.3f,5};if(hypotf(A-1.9f,y-16.0f)<.5f)h={4.0f,3};
  float m=rund2(X,y-20.8f-.02f*X*X,5.2f,2.9f,1.3f);if(m<0){h={.8f,3};float z=elli(X,y-22.6f,3.5f,2.2f);if(z<0)h={1.0f+1.3f*sqrtf(std::min(1.f,-z/1.2f)),2};
    for(float q:{1.1f,3.7f}){float d=std::max(fabsf(A-q)-.85f*(1-(y-17.9f)/(q>3?3.6f:2.2f)),17.f-y);if(d<0&&y<(q>3?21.5f:20.1f))h={2.6f,6};}}
  return h;}
static Pkt wachtf(float x,float y){Li l=relief(wacht,x,y);float n=korn14(fabsf(x-12),y,931);if(y>=27.6f){float f=y-27.6f;Pkt p=ramp({4,5},ss(4.0f,2.2f,f)+.25f*n,.97f+.1f*n);auf(p,ton(1,.9f),.9f*ss(.5f,.15f,f));return p;}
  if(l.m==3)return ton(1,.82f);if(l.m==2){Pkt p=ramp({1,7,6},.18f+.9f*l.t+.1f*n,1.08f);auf(p,ton(6,1.35f),.5f*l.gl);auf(p,ton(1,.9f),.5f*strich(x-12,.12f,.2f));return p;}if(l.m==5||l.m==6){Pkt p=ton(5,.75f+.35f*l.t);kante14(p,l,.7f);return p;}
  Pkt p=l.m==1?ramp({2,3,4,5},.0f+.98f*l.t+.14f*n):l.m==4?ramp({1,2,3,4},.10f+.74f*l.t+.2f*n):ramp({1,2,3},.06f+.5f*l.t+.25f*n);kante14(p,l,.75f);return p;}
// ================= Eulentor 80x32 (Reihe 2; Augen 6 7) =================
static Hm eule(float x,float y){float X=x-40,A=fabsf(X),S=(48.2f-y-A)*.707f;Hm h{TIEF,0};if(y<.3f)return h;
  if(S<0||y>30.6f)return h;h={.6f*ss(0,.7f,S),1};float in=S-1.9f;if(in>0&&y>8){h={.25f,2}; // Schwinge: drei Lagen Federn
    const float br=4.2f;float r=26.4f-in,l=(y-A)*.5f+64;float zl=floorf(r/br),f=r-zl*br,z=wrp(l+zl*2,4);float fe=f-(br-.35f-.40f*z*z);h.h=.30f+.30f*f+(fe>0?-.95f:0)-.25f*ss(.35f,.0f,fabsf(z))*ss(.6f,2.6f,f);}
  if(y>27.6f&&A<20){h={.9f*ss(30.6f,29.8f,y)+.3f,1};}
  if(y<7.4f){h={1.6f+.6f*ss(.3f,1.f,y)*ss(7.4f,6.7f,y),1};if(y>2.6f&&y<6.4f){float B=fabsf(wrp(A-20,8));float d=std::min(std::min(y-2.6f,6.4f-y),3.35f-B);if(d>0&&A>16)h.h-=.6f*ss(0,.4f,d);}}
  auto w=[&](float d,float r,float H,float b,float k){if(d<0)h={h.m==1&&h.h>b?smx(h.h,woelb(d,r,H,b),k):std::max(h.h,woelb(d,r,H,b)),1};};
  float ge=std::max(rund2(X,y-17.5f,16.4f,12.6f,7.f),0.f);(void)ge;w(rund2(X,y-16.5f,15.7f,12.4f,7.0f),4.f,1.6f,.8f,.3f);                                // Gesicht
  float e=hypotf(A-8.7f,(y-14.6f)*1.02f);w(fabsf(e-6.0f)-1.15f,1.15f,1.5f,1.8f,.3f);if(e<5.0f)h={1.1f+2.2f*sqrtf(1-powf(e/5.2f,2)),3};
  w(kap(A,y,.2f,13.8f,12.4f,4.8f,1.7f,1.1f),1.4f,1.9f,2.6f,.3f);w(kap(A,y,12.2f,5.0f,15.1f,1.7f,1.2f,.4f),1.1f,1.7f,2.4f,.3f);                     // Brauen bis in die Federohren
  w(smin(elli(X,y-16.8f,2.7f,3.6f),kap(X,y,0,18.f,0,24.8f,2.3f,.35f),1.2f),2.0f,2.8f,2.2f,.4f);                                                   // Schnabel
  if(y>22.4f&&y<27.4f&&A>3.2f&&A<14.2f){float z=wrp(A-3.4f,2.7f);float d=std::min(std::min(y-22.4f-.05f*(A-8)*(A-8),27.4f-y),.72f-fabsf(z));if(d>0)h={h.h-1.6f*ss(0,.35f,d),4};}
  return h;}
static Pkt eulef(float x,float y){float X=x-40,A=fabsf(X);Li l=relief(eule,x,y);float n=korn14(A,y,941);if(l.h<=TIEF){Pkt p=y>30.5f&&A<18?ton(1,.9f):um15(ziegel(40-A,y+(A>0?0:0)));kante14(p,l,.95f);if(y>8){float S=(48.2f-y-A)*.707f;auf(p,ton(1,.9f),.5f*ss(-2.2f,-.2f,S));}return p;}
  if(l.m==4)return ramp({1,2},.2f);
  if(l.m==3){float ex=A-8.7f,ey=y-14.6f,e=hypotf(ex,ey);Pkt p=ramp({7,6},.05f+.95f*ss(2.2f,4.4f,e)*(.55f+.45f*cosf(atan2f(ey,ex)*14))*.8f+.25f*ss(-3,4,ey),.9f+.35f*ss(1.f,4.f,e));auf(p,ton(1,.8f),ss(2.35f,2.05f,e)+.85f*ss(4.35f,4.9f,e));auf(p,ton(1,.8f),.45f*ss(-1.f,-3.6f,ey));auf(p,ton(5,1.12f),ss(1.15f,.85f,hypotf(X-(X<0?-8.7f:8.7f)+1.3f,ey+1.5f)));auf(p,ton(4,1.05f),.6f*ss(.75f,.45f,hypotf(X-(X<0?-8.7f:8.7f)-1.4f,ey-1.9f)));return p;}
  Pkt p=l.m==2?ramp({1,2,3,4},.04f+.74f*l.t+.12f*n):ramp({1,2,3,4,5},.10f+.86f*l.t+.12f*n);if(y<7.4f)auf(p,ton(5,1.f),.5f*ss(1.4f,.6f,y));kante14(p,l,.7f);return p;}
// ================= Statuen (Reihe 3: 1 2 3 4 grau, 5 braunrot 6 gold 7 kupfer 8 weiss) =================
static float kasten(V p,V h,float r){V q{fabsf(p.x)-h.x+r,fabsf(p.y)-h.y+r,fabsf(p.z)-h.z+r};return len(V{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)})+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static void platte(Tr&t,V p){u(t,std::max(kasten(p-V{0,.9f,0},{15.1f,.9f,8.6f},.35f),-kasten(p-V{0,1.9f,0},{13.9f,.35f,7.5f},.1f)),1);}
static Tr goetze(V p){Tr t{1e9f,0};platte(t,p);const float k=1.12f;V q=(p-V{0,1.5f,-1.2f})*(1/k);V s{fabsf(q.x),q.y,q.z};Tr r{1e9f,0};
  u(r,smin(kegel(s,{2.5f,2.6f,0},{9.0f,2.6f,3.0f},2.7f,2.4f),kegel(s,{9.0f,2.6f,3.0f},{4.5f,2.2f,5.4f},2.3f,1.9f),.8f),5);
  u(r,smin(ell(s-V{8.0f,2.2f,5.2f},{3.4f,2.1f,2.5f}),ell(s-V{5.4f,1.9f,6.4f},{2.3f,1.6f,1.8f}),1.f),6);                       // Stiefel
  u(r,ell(q-V{0,8.6f,-1.2f},{7.2f,7.4f,4.6f}),5);{float g=std::max(ell(q-V{0,8.6f,-1.2f},{7.6f,7.8f,5.f}),fabsf(q.y-5.6f)-.7f);u(r,g,6);}
  u(r,smin(kegel(s,{8.4f,13.4f,-.8f},{10.6f,8.6f,1.4f},3.0f,2.5f),kegel(s,{10.6f,8.6f,1.4f},{5.0f,6.4f,5.4f},2.4f,1.7f),.8f),3);u(r,ell(s-V{4.3f,6.2f,5.9f},{1.9f,1.5f,1.6f}),3);
  {float a=kegel(s,{10.6f,8.6f,1.4f},{7.6f,7.4f,3.6f},2.75f,2.35f);V d=norm(V{-3,-1.2f,2.2f});float l=dot(s-V{9.3f,8.1f,2.3f},d);u(r,std::max(a,fabsf(l)-.8f),6);}              // Armreif
  u(r,ell(s-V{8.7f,15.0f,-1.0f},{3.9f,2.9f,3.6f}),7);u(r,smin(kegel(s,{9.4f,16.4f,-1.2f},{11.6f,18.4f,-1.6f},1.7f,1.1f),kegel(s,{11.6f,18.4f,-1.6f},{11.4f,22.f,-2.f},1.1f,.15f),.5f),6); // Schulterflammen
  float ko=ell(q-V{0,17.4f,1.6f},{5.1f,4.8f,4.8f});ko=smin(ko,kegel(q,{0,16.0f,5.0f},{0,15.0f,8.2f},2.9f,2.4f),1.2f);ko=smin(ko,kegel(s,{.5f,18.2f,6.0f},{4.3f,20.4f,4.4f},.95f,.75f),.6f);u(r,ko,3);
  {V e=rz(s-V{3.9f,19.4f,.6f},.95f);e.z*=1.9f;u(r,smin(kegel(e,{0,0,0},{0,2.6f,0},1.5f,1.7f),kegel(e,{0,2.6f,0},{0,5.2f,0},1.7f,.2f),.3f)*.6f,3);}                            // Ohren
  u(r,ell(q-V{0,14.9f,9.9f},{2.2f,1.7f,.9f}),2);u(r,ell(s-V{2.35f,17.75f,5.9f},{1.2f,.62f,.8f}),9);u(r,smin(kegel(s,{2.3f,13.6f,7.6f},{3.7f,14.2f,8.2f},.75f,.65f),kegel(s,{3.7f,14.2f,8.2f},{4.0f,17.f,8.0f},.65f,.12f),.3f),8);
  {V a=rx(q-V{0,4.4f,7.6f},.62f);float d=std::max(drei(a.x,a.y,6.2f,4.4f),fabsf(a.z)-.55f);u(r,d-.12f,10);}
  r.d*=k;if(r.d<t.d)t=r;return t;}
static Pkt goetzef(int m,V p,V n,float l,float gl){float g=.10f*(fbm(fabsf(p.x)*.8f,(p.y+p.z)*.8f,0,0,951)-.5f)+.05f*(rau(fabsf(p.x)*3,(p.y+p.z)*3,0,0,952)-.5f);Pkt q;
  if(m==1){q=ramp({1,2,3,4},.10f+.62f*l*l+.06f*l+g);}else if(m==2)q=ramp({1,2,5},.2f+.7f*l);else if(m==3){q=ramp({1,2,3,4,8},.03f+.62f*powf(l,1.7f)+g);auf(q,ton(8,1.f),.55f*gl);}
  else if(m==5)q=ramp({1,5},.25f+1.0f*l+g,1.05f);else if(m==6||m==10){q=ramp({1,5,7,6,8},.12f+.72f*l+g*.6f);auf(q,ton(8,1.f),.7f*gl);if(m==10){V a=rx((p-V{0,1.5f,-1.2f})*(1/1.12f)-V{0,4.4f,7.6f},.62f);float d=std::max(drei(a.x,-(a.y-3.1f),3.1f,2.2f),-9.f);if(d<.0f&&n.y<.98f)q=ramp({1,5},.75f);auf(q,ton(5,.8f),.7f*strich(d,.14f,.16f));}}
  else if(m==7)q=ramp({1,5,7,6},.05f+.85f*l+g);else if(m==9){q=ton(6,.8f+.5f*l);V s{fabsf(p.x)/1.12f,(p.y-1.5f)/1.12f,0};auf(q,ton(1,.8f),ss(.42f,.25f,hypotf(s.x-2.15f,s.y-17.75f)));}else q=ton(8,.45f+.6f*l);return q;}
static float schale(V p){float s=ell(p-V{0,12.4f,-2.0f},{12.2f,11.6f,8.8f});return s;}
static float schild(float x,float q,int*id=0){static const float C[][2]={{0,14.6f},{0,8.2f},{0,19.6f},{7.0f,17.4f},{-7.0f,17.4f},{7.2f,11.2f},{-7.2f,11.2f},{12.6f,14.f},{-12.6f,14.f},{4.5f,21.8f},{-4.5f,21.8f},{12.6f,7.6f},{-12.6f,7.6f}};float a=99,b=99;int i=0,ia=0,ib=0;for(auto&c:C){float d=hypotf(x-c[0],(q-c[1])*1.12f);if(d<a){b=a;ib=ia;a=d;ia=i;}else if(d<b){b=d;ib=i;}i++;}
  float L=hypotf(C[ia][0]-C[ib][0],(C[ia][1]-C[ib][1])*1.12f);if(id)*id=ia;return (b*b-a*a)/(2*L);}
static Tr kroete(V p){Tr t{1e9f,0};platte(t,p);V s{fabsf(p.x),p.y,p.z};
  float sa=schale(p);if(sa<1.5f)sa-=.55f*ss(.35f,.95f,schild(p.x,p.y*.80f-p.z*.60f));sa=std::max(sa,(11.2f-p.z*.12f)-p.y);u(t,sa*.85f,2);
  {float ri=std::max(ell(p-V{0,12.4f,-2.0f},{13.0f,12.4f,9.6f}),fabsf(p.y-10.9f+p.z*.12f)-.85f);u(t,ri-.15f,3);}                                      // Schalenrand
  float f=kasten(p-V{0,6.0f,.2f},{11.2f,5.4f,6.6f},3.0f);f=smin(f,ell(p-V{0,8.0f,6.2f},{3.0f,2.6f,2.6f}),1.2f);f=smin(f,ell(s-V{8.6f,5.6f,5.0f},{2.6f,3.4f,2.4f}),1.f);
  f=smin(f,kegel(s,{1.4f,8.6f,7.2f},{8.4f,10.4f,6.4f},1.1f,.9f),.6f);float m=kasten(p-V{0,3.9f,7.2f},{8.4f,1.75f,2.4f},1.0f);if(f<.6f&&m<.5f){f=std::max(f,-m);u(t,f,m<.05f?5:4);}else u(t,f,4);
  u(t,ell(s-V{4.9f,8.0f,6.5f},{2.5f,1.25f,1.0f}),6);for(float x:{1.5f,4.4f,7.1f}){u(t,kegel(s,{x,5.6f,6.2f},{x,3.2f+.2f*x*.3f,6.8f},.95f,.18f),7);u(t,kegel(s,{x+1.3f,2.2f,6.4f},{x+1.3f,3.8f,6.7f},.7f,.15f),7);}
  return t;}
static Pkt kroetef(int m,V p,V n,float l,float gl){float g=.10f*(fbm(fabsf(p.x)*.8f,(p.y+p.z)*.8f,0,0,961)-.5f)+.05f*(rau(fabsf(p.x)*3,(p.y+p.z)*3,0,0,962)-.5f);Pkt q;
  if(m==1)q=ramp({1,2,3,4},.10f+.62f*l*l+.06f*l+g);
  else if(m==2){float k=schild(p.x,p.y*.80f-p.z*.60f);q=ramp({5,7,6},.10f+.95f*l+g);auf(q,ton(8,.98f),.35f*gl+.45f*strich(k-1.75f,.14f,.3f)*l);auf(q,ramp({7,8},.15f+.9f*l,.95f),ss(.95f,.6f,k));auf(q,ton(5,.8f),.9f*ss(.30f,.08f,k)+.45f*strich(k-.98f,.07f,.16f));}
  else if(m==3){q=ramp({1,5,7,6,8},.08f+.80f*l+g);auf(q,ton(8,1.f),.4f*gl);}
  else if(m==4){q=ramp({1,5,7,6},.02f+.86f*l+g);auf(q,ton(8,1.f),.18f*gl);}
  else if(m==5)q=ton(1,.7f);else if(m==6){q=ramp({3,8},.1f+1.0f*l);V s{fabsf(p.x),p.y,0};auf(q,ton(5,.9f),ss(.95f,.7f,hypotf(s.x-4.3f,s.y-7.9f)));auf(q,ton(1,.7f),ss(.6f,.4f,hypotf(s.x-4.3f,s.y-7.9f)));}
  else q=ramp({3,8},.2f+.9f*l);(void)n;return q;}
static Maler R(Tr(*f)(V),Pkt(*g)(int,V,V,float,float),float cx,float cy,float kipp,int bw,int bh){Moebel K{f,g,cx,cy};K.kipp=kipp;K.schatten=.7f;return aus(rendere(K,bw,bh));}
// ================= Riss in der zweiten Mauer: Kronenkachel und Quader daneben =================
static Pkt riss2k(float u,float v){Pkt p=mauer2(u,v);float j=.6f*(rau(v*1.3f,u*1.3f,0,0,971)-.5f);static const std::vector<Q2>A={{8.6f,15.6f},{6.4f,14.6f},{5.0f,16.4f},{2.8f,15.4f},{1.4f,16.4f}},B={{5.0f,16.4f},{3.6f,18.8f}},C={{9.f,12.5f},{11.f,10.4f},{13.4f,11.2f}},D={{9.f,19.5f},{11.f,21.6f},{13.4f,20.8f}};
  auto W=[&](float uu){return std::max(std::max(.62f-zug2(uu+j,v+j,A),.36f-zug2(uu+j,v+j,B)),std::max(.36f-zug2(uu+j,v+j,C),.36f-zug2(uu+j,v+j,D)));};float d=W(u);auf(p,ton(13,.95f),.5f*ss(-.6f,-.2f,d));auf(p,ton(9,.8f),ss(-.16f,.12f,d));return p;}
int main(int c,char**a){const char*nur=getenv("NUR");auto w=[&](const char*n){return !nur||strstr(n,nur);};
  std::vector<Bild>B={{"d14_dreieck",4,3,dreir},{"d14_krone",4,1,[](float x,float y){return sturzf(kroneh,x-16,y);}},{"d14_krones",1,4,[](float x,float y){return sturzf(kroneh,y-16,x);}},
   {"d14_sturzs",1,4,[](float x,float y){return sturzf(sturzh,y-16,x);}},{"d14_sturzu",4,1,[](float x,float y){return sturzf(sturzh,x-16,8-y);}},{"d14_drache",2,4,drachef},{"d14_draches",4,2,[](float x,float y){return drachef(y,x);}},
   {"d14_wacht",3,4,wachtf},{"d14_eule",10,4,eulef},{"d14_riss2",3,4,[](float x,float y){return riss2k(24-x,y);}}};
  if(w("d14_goetze"))B.push_back({"d14_goetze",4,4,R(goetze,goetzef,16,26.2f,.64f,4,4)});if(w("d14_kroete"))B.push_back({"d14_kroete",4,4,R(kroete,kroetef,16,26.2f,.64f,4,4)});
  std::vector<Bild>C;for(auto&b:B)if(w(b.name.c_str()))C.push_back(b);(void)c;schreibe(C,a[1]);}
