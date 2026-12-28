// Gemeinsame Dinge der Dungeons (Kacheln ab 140): Wandpfeiler, Fratzen, Wandlampen, Statuen, Schalter, Pfloecke, Stacheln, Laufbaender, Wasser, grosse Truhe, erloschene Feuerschale
#include "mauer.h"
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
// ---- Wandpfeiler: v quer (0..16), u von der Aussenkante (0..32)
static Pkt pfeilera(float v,float u){float X=fabsf(v-8);float pw=5.0f+2.3f*ss(4.8f,7.4f,u),pu=9.2f-2.0f*X*X/55;float dp=std::max(X-pw,u-pu);
  if(dp<0){Pkt p=ton(4,1.f+.05f*korn(X,u,301));auf(p,ton(5,1.02f),.95f*ss(-1.25f,-.85f,dp));float q=std::min(hypotf(X-2.6f,u-2.4f),hypotf(X,u-5.4f));auf(p,ton(3,1.f),.55f*ss(.55f,.25f,q));auf(p,ton(1,.9f),.75f*ss(-.28f,-.02f,dp));return p;}
  auto f=[&](float a,float b)->Hm{float x=fabsf(a-8);Hm h{TIEF,0};static const float O[4]={6.f,15.0f,21.2f,26.0f},W[4]={7.7f,7.0f,6.1f,5.2f};
    for(int i=0;i<3;i++){float sag=2.7f*(1-x*x/60),o=O[i]+sag-1,un=O[i+1]+sag;float d=std::max(x-W[i],std::max(o-b,b-un));if(d>0)continue;float q=(b-o)/(un-o);
      ob(h,5.2f-1.5f*i+3.4f*sqrtf(std::max(0.f,1-x*x/(W[i]*W[i]*1.12f)))+woelb(d,.8f,.8f)-1.5f*q*q,1);}
    return h;};
  Li l=relief(f,v,u);if(l.h<=TIEF){Pkt p=wandp2(u,v);float s=ss(3.6f,.3f,std::max(u-26.5f+X*X*.05f,0.f))*(u>20);auf(p,ton(1,.9f),.6f*s);kante(p,l);return p;}
  float zz=0;for(float o:{15.0f,21.2f})zz=std::max(zz,ss(1.6f,.1f,u-o-2.7f*(1-X*X/60)+.9f)*(u>o+2.7f*(1-X*X/60)-1.2f));Pkt p=stein({1,2,3,4,5},l,korn(X,u,303)*1.1f,.72f);auf(p,ton(1,.9f),.45f*zz);auf(p,ton(5,1.f),.25f*l.gl);kante(p,l);return p;}
static Pkt pfeilerb(float v,float u){float X=fabsf(v-8);float dp=std::max(X-7.1f,std::max(.4f-u,u-(7.6f-.9f*X*X/50)));
  if(dp<0){Pkt p=ton(4,1.f+.06f*korn(X,u,311));auf(p,ton(5,1.04f),.95f*ss(-1.2f,-.8f,dp));auf(p,ton(3,1.f),.5f*strich(dp+1.65f,.16f,.2f));auf(p,ton(1,.9f),.8f*ss(-.28f,-.02f,dp));return p;}
  auto f=[&](float a,float b)->Hm{float x=fabsf(a-8);Hm h{TIEF,0};auto trom=[&](float o,float un,float w0,float w1,float hh,int m,int ril){float sag=1.3f*(1-x*x/55),q=cl((b-o-sag)/(un-o),0,1),w=mixf(w0,w1,q),d=std::max(x-w,std::max(o+sag-b,b-un-sag));if(d>0)return;
      float z=hh+3.6f*sqrtf(std::max(0.f,1-x*x/(w*w*1.08f)));if(ril){float an=asinf(cl(x/(w*1.04f),0,1));z-=.75f*powf(.5f+.5f*cosf(an*8.0f+3.14f),1.5f);}ob(h,z+woelb(d,.7f,.5f),m);};
    trom(5.5f,8.4f,7.0f,6.6f,4.6f,1,0);trom(8.0f,13.6f,6.5f,5.7f,2.6f,1,1);trom(13.4f,15.2f,6.6f,6.4f,4.0f,1,0);trom(15.0f,25.0f,5.7f,5.2f,2.6f,1,1);trom(24.6f,26.4f,6.1f,6.3f,3.8f,1,0);
    float d=rund2(x,b-28.9f,7.4f,2.2f,.5f);ob(h,woelb(d,.8f,1.4f,1.0f),2);return h;};
  Li l=relief(f,v,u);if(l.h<=TIEF){Pkt p=wandp2(u,v);auf(p,ton(1,.9f),.5f*ss(3.5f,.3f,X-6.f)*(u<28));kante(p,l);return p;}
  float n=korn(X,u,313);Pkt p=l.m==2?ramp({1,7,6,6},.05f+1.05f*l.t+.15f*n):stein({1,2,3,4,5},l,n,.84f);auf(p,ton(5,1.f),.25f*l.gl);kante(p,l);return p;}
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
// ---- Wandlampe mit zwei Flammen: v 0..32, u 8..24. Mitte Reihe 3 (1-4 Eisen, 5 7 6 8 Glut), aussen Reihe 2
static float puls(int ph,float k){return sinf((ph/3.f+k)*6.2832f);}
static Pkt lampe(float v,float u,int ph){float X=fabsf(v-16),an=ss(16.f,13.5f,u),gl=.5f+.5f*puls(ph,.1f)*an;
  if(X>8){auto f=[&](float a,float b)->Hm{float x=fabsf(a-16);Hm h{0,0};ob(h,woelb(rund2(x-10.3f,b-14.5f,1.9f,8.0f,.5f),.8f,.9f,.6f),1);return h;};Li l=relief(f,v,u);
    Pkt p=l.m?stein({1,2,3,4,5},l,korn(X,u,331),.86f):mauer(u,v);if(u<8)p=mauer(u,v);kante(p,l,.8f);auf(p,ton(5,1.02f),(.20f+.10f*gl)*ss(8.f,1.f,hypotf(X-8,(u-13)*.8f)));auf(p,ton(1,.9f),.8f*ss(8.35f,8.05f,X));auf(p,ton(9,.9f),.6f*ss(23.3f,23.9f,u));return p;}
  auto f=[&](float a,float b)->Hm{float x=fabsf(a-16);Hm h{0,3};float d=rund2(x,b-15.3f,7.6f,6.6f,.8f);if(d<0)h={1.6f,1};if(d<-1.3f)h={.3f+.0f*b,2};
    ob(h,woelb(elli(x-4.0f,b-18.2f-0.f,3.3f,3.9f),3.f,3.2f,1.0f),b<17.4f?4:1);if(h.m==4)h.h=3.0f;ob(h,woelb(fabsf(elli(x-4.0f,b-17.3f,3.2f,1.0f))-.35f,.35f,.5f,4.2f),5);
    ob(h,woelb(kap(x,b,0,19.6f,2.0f,20.4f,.9f,.7f),.8f,1.3f,.8f),1);return h;};
  Li l=relief(f,v,u);float n=korn(X,u,333);Pkt p=l.m==3?ton(1,.9f):l.m==2?ramp({1,5,7},.20f+.32f*(.8f+.3f*gl)*ss(8.f,2.f,hypotf(X-4,u-13.5f))+.1f*n):ramp({1,2,3,4},.03f+.95f*l.t+.12f*n);
  if(l.m==4)p=ramp({1,5,7},.45f+.2f*gl);if(l.m==1||l.m==5){auf(p,ton(8,1.f),.35f*l.gl);auf(p,ton(6,1.f),(.20f+.10f*gl)*ss(6.5f,2.f,hypotf(X-4,u-14.5f)));}
  if(l.m!=3)kante(p,l,.8f);
  float H=6.9f+1.1f*puls(ph,0),W=2.35f-.18f*puls(ph,0)*an,fy=17.6f,ho=fy-u;if(ho>1.6f)ho=1.6f+(ho-1.6f)*5.3f/(H-1.6f);float t=ho/6.9f,sw=.6f*puls(ph,.3f)*t*t*an;if(t>-.12f&&t<1){float w=W*powf(std::max(t+.12f,0.f),.42f)*powf(1-t,.80f)*1.25f,q=1-fabsf(X-4-sw)/std::max(w,.02f);if(q>0){float k=q*(1.25f-.75f*t);Pkt g=ramp({5,7,6,6,8,8},.12f+.88f*k);auf(p,g,ss(0,.22f,q));}}
  auf(p,ton(6,1.f),.16f*ss(4.6f,1.f,hypotf(X-4,(u-14)*.8f)));return p;}
// ---- Wasserspeier: 32x24, Reihe 2 (6 7 Augen); Wasser im Maul in Reihe 7
static Hm speierh(float v,float y){float x=fabsf(v-16);Hm h{TIEF,0};
  ob(h,kugel(x,y-10.5f,15.4f,11.0f,4.6f),1);wb(h,woelb(kap(x,y,8.8f,5.6f,9.2f,7.0f,4.7f,4.5f),4.4f,3.2f,3.0f),1.6f);  // Kopf, Augenwuelste
  wb(h,woelb(kap(x,y,11.9f,12.5f,11.6f,25.5f,3.9f,3.0f),3.4f,3.0f,2.9f),1.4f);                      // Kiefer
  wb(h,woelb(kap(x,y,0,13.7f,10.0f,14.9f,2.0f,1.6f),2.0f,1.9f,4.4f),1.2f);                          // Oberlippe
  wb(h,woelb(kap(x,y,.6f,0.5f,3.4f,12.0f,1.0f,1.8f),1.7f,1.0f,4.9f),1.4f);                          // Stirnfalten
  wb(h,woelb(kap(x,y,5.0f,1.6f,13.2f,3.6f,1.0f,.7f),1.0f,.8f,5.4f),1.0f);                           // Lid
  float ez=hypotf((x-9.2f)*.95f,y-6.7f);if(ez<3.0f){h.m=1;h.h=std::min(h.h,5.2f);if(ez<2.35f){h.m=2;h.h=4.2f+1.9f*sqrtf(1-ez*ez/5.6f);}}
  float nl=hypotf((x-2.1f)*1.f,(y-12.2f)*1.5f);if(nl<.9f&&h.m==1)h.h-=1.2f*ss(.9f,.4f,nl);
  float mu=std::max(x-(8.1f+.0f*y),15.9f+.018f*x*x-y);if(mu<0){h.h=-1;h.m=3;float z=kap(x,y,6.7f,16.6f,6.2f,20.0f,1.05f,.15f);if(z<0){h.h=2.5f+.6f*sqrtf(-z);h.m=4;}}
  if(h.m==1&&x>10.5f&&y>13){float r=remainderf(y-14.6f,2.7f);h.h-=.45f*ss(.42f,.1f,fabsf(r))*ss(10.5f,11.6f,x);}
  return h;}
static Pkt speier(float v,float y){float X=fabsf(v-16);Li l=relief(speierh,v,y);if(l.h<=TIEF){Pkt p=mauer(y,v);auf(p,ton(1,.9f),.45f*ss(4.f,.5f,(hypotf(X/14.f,(y-10)/12.f)-1)*8));kante(p,l);return p;}
  bool nass=X<8&&y>=16;Pkt p;float n=korn(X,y,341);
  if(nass){float w=y-16,q=w+.8f*cosf(X*1.35f);p=ramp({1,5,6,7},.05f+.70f*ss(.6f,5.f,w)+.22f*(.5f+.5f*cosf(X*2.1f+.6f*sinf(y*.9f))));auf(p,ton(7,1.05f),.55f*ss(.35f,.05f,fabsf(remainderf(q-1.2f,3.2f)))*ss(1.f,3.f,w));if(l.m==4)p=ramp({15,14},.3f+.7f*l.t);if(l.m==1){p=ramp({1,15,14},l.t);}}
  else if(l.m==2){float a=X-9.2f,b=y-6.7f,d=hypotf(a*.95f,b);p=ramp({6,7},ss(.9f,2.2f,d));hell(p,1.35f-.18f*d);auf(p,ton(1,.85f),.95f*ss(.72f,.5f,hypotf(a*1.5f,b*.62f)));auf(p,ton(8,1.f),.9f*ss(.62f,.4f,hypotf(a+.75f,b+.95f)));auf(p,ton(1,.85f),.6f*ss(1.9f,2.35f,d));}
  else if(l.m==3)p=ton(1,.8f);else if(l.m==4)p=ramp({4,5},.2f+.8f*l.t);
  else{p=stein({1,2,3,4,5},l,n*1.1f,.95f);float s=rau(X*.9f,y*.9f,0,0,343);auf(p,ton(2,1.f),.22f*ss(.62f,.8f,s));auf(p,ton(5,1.05f),.35f*l.gl);}
  kante(p,l);return p;}
// ---- Abflussgitter 32x16 in der Wand, Wasser darunter
static Pkt gitter(float v,float y){float X=fabsf(v-16);auto W=[](float b){return 15.2f-2.6f*ss(6.f,16.5f,b);};
  auto f=[&](float a,float b)->Hm{float x=fabsf(a-16);float d=std::max(rund2(x,b-9.5f,15.2f,8.7f,2.2f),x-W(b));Hm h{TIEF,0};if(d<0){h={3.0f+woelb(d,1.1f,1.0f),1};float in=std::max(x-(W(b)-2.9f),std::max(4.6f-b,-99.f));if(in<0)h={-1.5f,2};
      if(in<.2f){ob(h,woelb(fabsf(x-4.1f)-.62f,.6f,.7f,1.8f),3);ob(h,woelb(std::min(fabsf(b-8.4f),fabsf(b-12.6f))-.5f,.5f,.6f,1.4f),3);}}return h;};
  Li l=relief(f,v,y);if(l.h<=TIEF){Pkt p=quader({9,10,11},fmodf(v+8,16)-8,fmodf(y,8)-4.f,7.9f,3.9f,.42f,v,y,16,351);kante(p,l);return p;}
  float n=korn(X,y,353);Pkt p;if(l.m==2){p=ton(1,.8f);auf(p,ton(2,.9f),.35f*ss(9.f,15.f,y));}else{p=ramp({1,7,6,6},.04f+1.0f*l.t+.22f*n);hell(p,1.12f);auf(p,ton(4,1.f),.40f*l.gl);
    if(l.m==1&&y<4.6f){float r=hypotf(remainderf(X-5.4f,5.0f),y-2.6f);auf(p,ton(1,.9f),.8f*strich(r-.72f,.10f,.12f));auf(p,ton(4,1.f),.5f*ss(.6f,.2f,hypotf(remainderf(X-5.4f,5.0f)+.15f,y-2.35f)));}
    if(l.m==3)auf(p,ton(4,1.f),.5f*ss(9.f,15.f,y)*ss(.55f,.1f,fabsf(X-4.1f)));}
  auf(p,ton(1,.85f),.9f*ss(15.3f,15.9f,y));kante(p,l);return p;}
// ---- Wasser: Netz aus wandernden Zellen, Periode 16, drei Phasen als geschlossener Kreis
static void zellen(float x,float y,const float K[][2],int n,int ph,float weg,int s,float&k,float&c,float&nyo){float wx=1.7f*(rau(x/2,y/2,8,8,s)-.5f),wy=1.7f*(rau(x/2,y/2,8,8,s+1)-.5f);float d1=99,d2=99,d3=99,ay=0,by=0,ax=0,bx=0;
  for(int i=0;i<n;i++){float w=(ph/3.f+hsh(i,1,s))*6.2832f,px=K[i][0]+weg*cosf(w),py=K[i][1]+weg*sinf(w)*.8f;for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++){float X=x+wx-px-16*a,Y=(y+wy-py-16*b)*1.18f,d=hypotf(X,Y);if(d<d1){d3=d2;d2=d1;bx=ax;by=ay;d1=d;ax=X;ay=Y;}else if(d<d2){d3=d2;d2=d;bx=X;by=Y;}else if(d<d3)d3=d;}}
  float L=std::max(hypotf(ax-bx,ay-by),.01f);k=(d2*d2-d1*d1)/(2*L);c=d3-d1;nyo=(by-ay)/L;}
static const float KW[][2]={{2.4f,2.2f},{8.8f,1.2f},{14.0f,5.6f},{6.2f,6.6f},{1.0f,10.0f},{10.6f,10.4f},{5.2f,13.8f},{14.6f,14.0f}};
static const float KL[][2]={{2.6f,1.6f},{9.4f,3.6f},{15.0f,6.6f},{4.8f,8.6f},{10.8f,11.4f},{.8f,12.6f},{6.4f,15.2f}};
static Pkt wasser(float x,float y,int ph){float k,c,ny;zellen(x,y,KW,8,ph,.85f,361,k,c,ny);float n=fbm(x*.5f,y*.5f,8,8,365)-.5f;
  Pkt p=ramp({5,6},.80f+.40f*n+.20f*ss(2.4f,.6f,k)*ny-.18f*ss(1.6f,3.4f,k));
  auf(p,ton(5,1.f),.50f*ss(1.15f,.55f,k)*ss(.1f,-.6f,ny));float br=.20f+.26f*ss(3.0f,.6f,c)+.16f*n;auf(p,ton(7,1.f),(.30f+.55f*ss(-.7f,.5f,ny))*ss(br+.16f,br-.12f,k));return p;}
static Pkt lava(float x,float y,int ph){float k,c,ny;zellen(x,y,KL,7,ph,1.0f,371,k,c,ny);float n=fbm(x*.5f,y*.5f,8,8,375)-.5f;
  Pkt p=ramp({2,3},.0f+.26f*ss(2.0f,.3f,k)+.26f*n);float br=.36f+.42f*ss(2.4f,.4f,c);auf(p,ton(3,1.f),ss(br+.28f,br-.10f,k));float w7=.45f*ss(br*.5f+.1f,br*.5f-.14f,k)*ss(1.5f,.3f,c);if(w7>.01f)p=ramp({3,7},w7);return p;}
// Beckenrand: e = Abstand von der Mauer, l laengs (Periode 8)
static Pkt uferrand(float e,float l){float n=rau(l*.5f,e*.8f,4,0,381)-.5f;Pkt p=ton(1,.95f);if(e>2.6f){float w=e+.35f*sinf(l*.7854f)*ss(3.5f,6.f,e);p=ramp({5,6},.02f+.90f*ss(3.4f,7.4f,w)+.12f*n);auf(p,ton(6,1.f),.30f*strich(w-5.6f,.22f,.25f));auf(p,ton(1,.95f),ss(3.35f,2.65f,e)*.95f);auf(p,ton(6,1.f),.55f*strich(e-3.45f,.10f,.14f));}return p;}
// Muendung neben dem Abfluss: Beckenrand, rechts laeuft der Schwall ein
static Pkt schwall(float x,float y){Pkt p=uferrand(y+.6f,x);float d=x-(6.4f-.62f*std::max(0.f,y-1));if(d>0&&y>.4f){Pkt q=ramp({5,6,7},.46f+.12f*cosf((y+.35f*x)*1.6f));auf(q,ton(7,1.f),.35f*ss(.9f,.2f,d));auf(p,q,ss(0,.35f,d)*ss(.4f,1.1f,y));}return p;}
// ---- Laufband A (1be im einen Satz): dunkle Gurte, Winkelrippen wandern nach oben. Reihe 2: 1 Fuge, 7 Gurt, 6 Lichtkante
static Pkt bandg(float x,float y,int ph){float X=fabsf(x-8);float v=y+ph*8/3.f-1.45f*cosf(X*.7854f)+.2f;float r=remainderf(v-2.2f,8);Pkt p=ramp({7,6},.18f+.10f*(rau(X*.75f,v*.5f+64,0,4,391)-.5f)+.5f*ss(2.6f,.4f,r)*ss(.1f,.5f,r));
  auf(p,ton(6,1.18f),.75f*strich(r-.62f,.16f,.16f));auf(p,ton(1,.95f),.95f*strich(r,.34f,.16f));auf(p,ton(1,.95f),.45f*ss(-1.5f,-.2f,r)*(r<0));
  float e=8-X;auf(p,ton(1,.9f),ss(1.15f,.85f,e));auf(p,ton(6,1.15f),.55f*strich(e-1.3f,.10f,.14f));return p;}
// Laufband B laengs (1be im anderen Satz): Rippen wandern nach unten, feste Querstege alle 8 Punkte. 1 dunkel, 5 hell, 6 7
static Pkt bandb(float x,float y,int ph){float X=fabsf(x-8);float w=cosf(X*.7854f*1.f+3.1416f);float v=y-ph*8/3.f-1.1f*w;float r=remainderf(v-1,8);Pkt p=ramp({7,6,5},.42f+.56f*powf(.5f+.5f*cosf(r*.7854f),1.6f));
  auf(p,ton(7,.85f),.6f*strich(r-3.9f,.35f,.4f));auf(p,ton(7,.85f),.6f*strich(r+3.9f,.35f,.4f));auf(p,ton(5,1.05f),.7f*strich(r,.30f,.25f));
  float q=remainderf(y-.9f-.55f*w,8);auf(p,ton(1,.95f),.92f*strich(q,.42f,.2f));auf(p,ton(1,.95f),.35f*ss(1.7f,.3f,q)*(q>0));return p;}
// Laufband B quer (1bf): Bahn mit dunkler Fuehrung bei x = 0, Glieder laufen zur Mitte
static Pkt bandq(float x,float y,int ph){float X=fabsf(x-8),e=8-X;float w=cosf(y*.7854f+3.1416f*.0f+.3927f*0);w=-cosf((y+.0f)*.7854f);float v=e-ph*8/3.f+1.15f*w;float r=remainderf(v-2.2f,8);
  Pkt p=ramp({7,6,5},.42f+.56f*powf(.5f+.5f*cosf(r*.7854f),1.6f));auf(p,ton(5,1.05f),.7f*strich(r,.30f,.25f));auf(p,ton(7,.85f),.6f*ss(3.3f,3.9f,fabsf(r)));
  float s=remainderf(y,8);auf(p,ton(7,.7f),.75f*strich(s,.16f,.16f)*ss(1.4f,2.2f,e));auf(p,ton(5,1.f),.35f*strich(s-.5f,.12f,.16f)*ss(1.4f,2.2f,e));auf(p,ton(1,.92f),ss(1.75f,1.25f,e+.35f*w));auf(p,ton(5,1.f),.75f*ss(.95f,.6f,hypotf(e*1.0f,fabsf(remainderf(y-4,8)))));auf(p,ton(6,1.f),.5f*strich(e+.35f*w-1.9f,.12f,.16f));return p;}
// ---- Rubin 8x16 auf blauem Grund (Reihe 6: 5 Grund, 7 blau, 4 weiss, 1 dunkel, e f grau)
static Pkt rubin(float x,float y,int ph){static const char*D="5555555555755555555555555555155555555555555555555155755555555555";(void)D;Pkt p=ton(5,1.f+.10f*(rau(x*.5f,y*.5f,4,8,401)-.5f));
  for(auto&d:{V{5.5f,1.5f,1},V{5.5f,9.5f,1},V{7.4f,3.6f,0},V{7.4f,11.6f,0},V{1.5f,12.6f,0}})auf(p,ton(d.z>0?7:1,1.f),.75f*ss(.62f,.30f,hypotf(x-d.x,y-d.y)));
  float sx=x-4.1f,sy=y-12.9f;auf(p,ton(1,.8f),.75f*ss(1.1f,.72f,hypotf(sx/3.3f,sy/1.9f)));
  float a=x-3.35f,b=y-7.1f,A=fabsf(a),B=fabsf(b);float d=std::max(A-2.8f,(A*.80f+B*.62f)-4.15f);
  if(d<.35f){float in=std::max(A-1.4f,(A*.80f+B*.62f)-2.75f);Pkt q;if(in<0){q=ramp({7,4},.18f+.18f*ss(4,-4,b)-.05f*a);}else{bool links=a<0,oben=b<0;float t=A>1.35f&&A*.95f+B*.62f<A+1.25f?0:0;(void)t;bool seite=B<2.1f+(A-1.35f)*.0f;q=seite?(links?ramp({7,4},.72f):ton(7,.78f)):oben?(links?ton(4,1.05f):ramp({7,4},.42f)):(links?ramp({7,4},.22f):ton(7,.60f));}
    auf(q,ton(4,1.08f),.55f*strich(in,.10f,.12f)*ss(3,-3,b+a));float g=a*.8f+b*.62f-(ph==0?-3.4f:ph==1?-.4f:2.6f);auf(q,ton(4,1.12f),.78f*ss(.95f,.45f,fabsf(g)));auf(q,ton(1,.85f),ss(-.28f,-.02f,d));auf(p,q,ss(.35f,.2f,d));}
  return p;}
// ---- Kleine Stacheln 8x8 (1 Grund, 2 3 4 Stahl), Phase hebt die mittlere Reihe
static void dorn(Pkt&p,float x,float y,float cx,float fuss,float H,float b){float a=x-cx,o=hypotf(a/1.75f,(y-fuss)/.85f);auf(p,ton(2,1.f),.8f*strich(o-1,.10f,.16f));auf(p,ton(1,.55f),ss(1.f,.8f,o));auf(p,ton(1,.6f),.5f*ss(1.f,.3f,hypotf((a-1.3f)/1.5f,(y-fuss-.1f)/.6f)));
  float t=(fuss-y)/H;if(t>-.12f&&t<1){float w=b*(1-t)+.10f;float q=a/w;if(t<0)w*=1;if(fabsf(q)<1.25f){Pkt s=q<-.15f?ramp({3,4},.25f+.75f*t+.2f):ramp({2,3,4},.18f+.40f*t);auf(s,ton(8,1.f),.7f*ss(.25f,.05f,fabsf(q+.35f)));auf(s,ton(1,.8f),.8f*ss(.80f,1.05f,fabsf(q))*(w>.35f?1.f:.35f));auf(p,s,ss(1.25f,1.05f,fabsf(q)));}}}
static Pkt dornen(float x,float y,int ph){float n=fbm(x,y,8,8,411)-.5f;Pkt p=ton(1,.92f+.25f*n);static const float H[3]={3.6f,6.0f,4.9f},G[3]={4.4f,3.9f,4.2f};
  for(int j=-1;j<=1;j++){for(int i=-1;i<=1;i++)dorn(p,x+8*i,y+8*j,5.7f,5.9f-.0f,H[ph],1.15f);for(int i=-1;i<=1;i++)dorn(p,x+8*i,y+8*j,1.8f,7.8f,G[ph],1.05f);}return p;}
// ---- Grosse Stachelplatte 16x16 (1..4)
static Pkt stachel(float x,float y){float X=fabsf(x-8),Y=fabsf(y-7.5f);if(Y>8)Y=16-Y;auto f=[&](float a,float b)->Hm{float X=fabsf(a-8),Y=b-7.5f;Y=fabsf(remainderf(Y,16));X=X>8?16-X:X;Hm h{0,1};float g=std::min(8-X,8-Y);if(g<.45f)h.h=-.8f*ss(.45f,.1f,g);
    auto kl=[&](float ax,float ay,float bx,float by,float r,float H){float dx=bx-ax,dy=by-ay,t=cl(((X-ax)*dx+(Y-ay)*dy)/(dx*dx+dy*dy),0,1),d=hypotf(X-ax-dx*t,Y-ay-dy*t),w=r*(1-t)+.05f;if(d<w)ob(h,.5f+(H*(1-t)+.8f)*(1-d/w),2);};
    kl(0,2.0f,0,7.9f,1.35f,2.4f);kl(2.0f,0,7.9f,0,1.35f,2.4f);kl(1.6f,1.6f,6.6f,6.6f,1.45f,2.4f);kl(1.7f,2.0f,3.3f,7.4f,.9f,1.8f);kl(2.0f,1.7f,7.4f,3.3f,.9f,1.8f);
    float m=hypotf(X,Y);if(m<2.9f)ob(h,2.2f+(2.9f-m)*1.35f,3);return h;};
  Li l=relief(f,x,y);float n=korn(X,Y,421);Pkt p;if(l.m==1)p=ramp({1,2},.30f+.35f*n+.25f*l.t);else{p=ramp({1,2,3,4},(l.m==3?.30f:.20f)+(l.m==3?.62f:.98f)*l.t+.05f*n);if(l.m==2)auf(p,ton(4,1.08f),.6f*l.gl);if(l.m==3){auf(p,ton(8,1.f),.9f*ss(.85f,.35f,hypotf(X,Y)));auf(p,ton(1,.9f),.6f*strich(hypotf(X,Y)-2.85f,.14f,.16f));}}
  kante(p,l,.75f);return p;}
// ---- Hammerpflock 16x16: blaue Fassung (5 7), roter Kopf (2 3) mit weissem Gesicht (4), Phase senkt ihn
static Pkt pflock(float x,float y,int ph,float ein=0){float X=fabsf(x-8);Pkt p;float d=rund2(X,y-8,7.7f,7.7f,2.6f),in=rund2(X,y-8,5.9f,5.9f,2.6f);
  p=ton(5,.95f);auf(p,ton(1,.9f),.55f*ss(.2f,1.2f,d));if(d<0){p=ramp({5,7},.55f+.45f*ss(5.f,-6.f,y-8)+.3f*ss(-.9f,-.4f,d)*(y<8?1:-1));auf(p,ton(8,1.f),.30f*strich(d+.75f,.12f,.14f)*ss(10.f,3.f,y));auf(p,ton(1,.9f),.9f*ss(-.32f,-.05f,d));}
  float sr=hypotf(X-6.0f,fabsf(y-8)-6.0f);auf(p,ton(5,.7f),.8f*ss(.75f,.5f,sr));auf(p,ton(7,1.15f),.7f*ss(.45f,.2f,hypotf(X-6.f,fabsf(y-8)-6.0f)));
  auf(p,ton(1,.62f),ss(.12f,-.14f,in));float cy=6.3f+1.7f*ph+ein;
  if(in<-.15f){auto f=[&](float a,float b)->Hm{float x=fabsf(a-8);Hm h{TIEF,0};float s=std::max(x-4.6f,std::max(cy-b,b-(13.0f+.5f-x*x*.10f)));if(s<0)ob(h,1.0f+2.6f*sqrtf(std::max(0.f,1-x*x/22)),1);ob(h,kugel(x,b-cy,4.9f,3.9f,4.0f,3.2f),2);return h;};
    Li l=relief(f,x,y);if(l.h>TIEF){Pkt q=ramp({1,2,3},.10f+.98f*l.t);auf(q,ton(4,1.f),.45f*l.gl);if(l.m==1){auf(q,ton(1,.8f),.45f+.3f*ss(cy+3,cy+7,y));}
      else{float b=y-cy;float au=hypotf((X-1.9f)*.9f,(b+.5f)*1.15f);auf(q,ton(1,.85f),ss(.85f,.60f,au));auf(q,ton(8,1.f),.9f*ss(.32f,.15f,hypotf(X-1.75f,b+.75f)));float mu=b-2.15f+.16f*X*X;float zb=std::max(fabsf(mu)-.62f,X-2.7f);auf(q,ton(1,.85f),ss(.30f,.12f,zb));Pkt w=ton(4,1.05f);auf(w,ton(1,.9f),.7f*ss(.16f,.05f,fabsf(remainderf(X-.55f,1.1f))));auf(q,w,ss(.02f,-.12f,zb));}
      kante(q,l,.9f);auf(p,q,ss(-.15f,-.4f,in));}else kante(p,l,.9f);}
  return p;}
// ---- Farbbloecke: angehoben (Reihe 6: 7 Flaeche, 5 Front, 4 Licht) und versenkt (Reihe 3: 7, 5)
static Pkt blockhoch(float x,float y){float X=fabsf(x-8);float d=rund2(X,y-8,7.9f,7.9f,.9f);Pkt p=ramp({5,7},.62f+.25f*ss(12,2,y));auf(p,ton(7,1.25f),.55f*strich(d+.65f,.14f,.14f)*ss(9.f,2.f,y));auf(p,ton(5,.75f),.95f*ss(-.36f,-.04f,d));
  float sch=rund2(X,y-8.2f,5.9f,6.4f,.8f);auf(p,ton(1,.75f),.95f*ss(.45f,-.1f,sch));
  float o=rund2(X,y-5.1f,5.2f,4.4f,.8f),fr=std::max(X-5.2f,std::max(8.6f-y,y-13.4f));
  if(fr<0){Pkt q=ramp({1,5,7},.72f-.40f*ss(9.5f,13.4f,y)-.10f*X/5+.08f*(rau(x*2,y*.6f,0,0,431)-.5f));auf(q,ton(1,.8f),.6f*ss(-.35f,-.05f,fr));auf(q,ton(7,1.1f),.4f*strich(X-1.8f,.10f,.12f)*0);p=q;}
  if(o<0){float in=-o;Pkt q=ton(7,1.06f+.10f*ss(9,1,y)+.08f*(fbm(x*.5f,y*.5f,0,0,433)-.5f));auf(q,ton(4,1.f),(.80f*ss(.35f,.55f,in)*ss(1.15f,.85f,in)));auf(q,ton(5,1.f),.55f*strich(in-1.55f,.12f,.16f));float r=rund2(X,y-5.1f,2.3f,1.6f,.4f);auf(q,ton(4,1.f),.30f*strich(r,.16f,.16f));auf(q,ton(8,1.f),.16f*ss(3.f,.0f,fabsf(x+y*.8f-8.6f)));auf(q,ton(1,.8f),.75f*ss(.30f,.05f,in));p=q;}
  return p;}
static Pkt blocktief(float x,float y){float X=fabsf(x-8),Y=fabsf(y-8),m=std::max(X,Y);bool ob=Y>X&&y<8,un=Y>X&&y>8;float n=fbm(X*.7f,y*.7f,0,0,441)-.5f;Pkt p=ton(7,1.f+.12f*n);
  float e=8-m;auf(p,ton(5,.82f),.96f*ss(.55f,.25f,e));auf(p,ton(6,1.f),.35f*strich(e-.85f,.16f,.16f)*(ob?1.2f:un?.1f:.6f));
  float g=m-4.7f;auf(p,ton(5,.9f),.92f*strich(g,.36f,.16f));auf(p,ton(5,1.f),(ob?.50f:un?.05f:.25f)*ss(1.8f,.2f,-g)*(g<0));auf(p,ton(6,1.f),(un?.40f:.12f)*strich(g-.62f,.13f,.14f));if(g<-.3f){auf(p,ton(6,1.f),(un?.32f:.0f)*strich(g+.62f,.13f,.14f));float r=rund2(X,Y,2.2f,2.2f,.4f);auf(p,ton(5,1.f),.45f*strich(r,.14f,.16f));}
  auf(p,ton(5,.85f),.35f*ss(.24f,.08f,fabsf(X-Y))*(g>.2f));return p;}
// ---- Warpfeld 16x16, vierfach symmetrisch: Messing (6 7 5), Lichtwellen laufen nach aussen
static Pkt warp(float x,float y,int ph){float X=fabsf(x-8),Y=fabsf(y-8),m=std::max(X,Y),r=hypotf(X,Y),ra=X+Y;Pkt p=ramp({5,7,6},.66f+.10f*(fbm(X,Y,0,0,451)-.5f));float d=remainderf(r-ph*8/3.f-1.f,8);float w=ss(2.3f,.0f,fabsf(d));
  auf(p,ton(6,1.10f),.72f*w);auto rille=[&](float q,float b){auf(p,ton(5,.85f),.88f*strich(q,b,.16f));auf(p,ton(6,1.2f),.45f*strich(q+b+.16f,.10f,.12f));};
  if(r<5.9f){rille(r-5.4f,.20f);float s=std::min(ra-4.9f,std::max(X,Y)-3.5f);rille(s,.18f);rille(r-1.7f,.18f);}else{rille(ra-11.0f,.18f);}
  if(r<1.4f)auf(p,ton(8,1.f),.35f+.45f*(ph==0?1.f:ph==1?.45f:.15f));auf(p,ton(5,.8f),.6f*strich(m-7.05f,.12f,.14f));auf(p,ton(6,1.15f),.4f*strich(m-6.75f,.10f,.12f));auf(p,ton(1,.9f),ss(7.25f,7.5f,m));return p;}
// ---- Sternplatte 16x16: grau (nur Gravur) oder leuchtend
static float sternd(float X,float Y,float R,float r){float a=atan2f(Y,X),s=.7854f;a=fabsf(remainderf(a,s));float q=hypotf(X,Y);float px=q*cosf(a),py=q*sinf(a);V e{r*cosf(s/2)-R,r*sinf(s/2),0};float n=hypotf(e.x,e.y);return ((px-R)*e.y-py*e.x)/n;}
static Pkt sternplatte(float x,float y,bool hell_){float X=fabsf(x-8),Y=fabsf(y-8),m=std::max(X,Y);float n=korn(X,Y,461);Pkt p=ramp({2,3,4},.50f+.30f*n);float e=7.6f-m;auf(p,ton(4,1.f),.65f*ss(1.0f,.5f,e));auf(p,ton(2,1.f),.5f*strich(e-1.15f,.12f,.16f));auf(p,ton(1,.9f),ss(.28f,.0f,e));
  float d=sternd(X,Y,6.3f,3.7f);
  if(!hell_){auf(p,ton(4,1.f),.45f*ss(.1f,-.2f,d));auf(p,ton(2,.9f),.92f*strich(d,.24f,.16f));auf(p,ton(4,1.06f),.7f*strich(d+.52f,.13f,.14f));auf(p,ton(2,1.f),.6f*strich(hypotf(X,Y)-1.7f,.16f,.16f));}
  else{auf(p,ton(1,.8f),.55f*ss(1.1f,.1f,d));if(d<.3f){float a=atan2f(Y,X)/.7854f;float fc=a-floorf(a);float sd=fabsf(fc-.5f)*2;bool li=fmodf(floorf(a*2+.0f),2)<1;Pkt q=ramp({5,7,6},(li?.95f:.62f)-.10f*sd);hell(q,1.12f);float r=hypotf(X,Y);auf(q,ton(8,1.f),.30f*ss(5.f,1.5f,r));auf(q,ton(5,.8f),.8f*strich(r-2.45f,.16f,.16f));if(r<2.3f){q=ramp({6,8},.55f+.6f*ss(2.2f,.6f,r));}
      auf(q,ton(1,.85f),.9f*ss(-.22f,.05f,d));auf(p,q,ss(.3f,.1f,d));}}
  return p;}
// ---- Bodentaster 16x16 (1..4 Stahl)
static Pkt taster(float x,float y){float X=fabsf(x-8);auto f=[&](float a,float b)->Hm{float x=fabsf(a-8);Hm h{TIEF,0};float fr=std::max(x-7.3f,std::max(10.f-b,b-15.2f));if(fr<0)ob(h,1.6f-.22f*(b-10)+woelb(fr,.5f,.3f),2);float d=rund2(x,b-6.3f,7.6f,6.0f,1.2f);if(d<0){h={3.2f+woelb(d,1.2f,1.1f),1};float g=rund2(x,b-6.2f,4.9f,3.7f,.9f);if(g<0){h={2.0f,3};float k=rund2(x,b-5.9f,3.4f,2.4f,1.0f);ob(h,woelb(k,1.3f,1.7f,2.4f),4);}}return h;};
  Li l=relief(f,x,y);if(l.h<=TIEF){Pkt p=ton(1,.85f);return p;}float n=korn(X,y,471);Pkt p=l.m==3?ton(1,.8f):l.m==4?ramp({1,2,3},.20f+.80f*l.t+.08f*n):ramp({1,2,3,4},(l.m==2?.02f:.12f)+.95f*l.t+.10f*n);auf(p,ton(8,1.f),.4f*l.gl);
  if(l.m==2){auf(p,ton(1,.85f),.85f*ss(.5f,.3f,rund2(X-3.6f,y-13.3f,1.9f,.35f,.3f)));auf(p,ton(1,.9f),.8f*ss(.34f,.1f,X));}kante(p,l,.9f);auf(p,ton(1,.9f),ss(14.9f,15.4f,y));return p;}
// ---- Grosser Steinblock 32x32, in beiden Richtungen gespiegelt
static Pkt grossblock(float x,float y){float X=fabsf(x-16),Y=fabsf(y-16),m=std::max(X,Y),k=std::min(X,Y);float n=korn(X,Y,481),n2=korn(Y,X,481);n=.5f*(n+n2);Pkt p;
  if(m<8.9f){p=ramp({2,3,4},.52f+.28f*n);float r=rund2(X,Y,5.2f,5.2f,.8f);auf(p,ton(2,1.f),.75f*strich(r,.20f,.18f));auf(p,ton(4,1.f),.55f*strich(r+.45f,.14f,.16f));auf(p,ton(4,1.04f),.92f*ss(7.0f,7.5f,m));auf(p,ton(2,.9f),.6f*strich(m-6.95f,.10f,.16f));auf(p,ton(1,.9f),.75f*ss(8.55f,8.85f,m));}
  else{float t=(m-8.9f)/6.6f;p=ramp({1,2,3},.62f-.22f*t+.26f*n);float g=(m-k)*.707f;auf(p,ton(4,1.f),.75f*ss(.75f,.30f,g));auf(p,ton(1,.9f),.35f*strich(g-1.0f,.12f,.2f));float s=m-12.2f;auf(p,ton(1,.95f),.65f*strich(s,.16f,.16f)*ss(.8f,1.4f,g));auf(p,ton(3,1.f),.5f*strich(s+.42f,.12f,.16f)*ss(.8f,1.4f,g));float f=fabsf(k-(s<0?0.f:6.f));auf(p,ton(1,.95f),.6f*ss(.28f,.1f,f)*ss(.8f,1.4f,g));auf(p,ton(3,1.f),.6f*ss(.8f,.3f,15.4f-m));auf(p,ton(1,.85f),ss(15.35f,15.6f,m));}
  float na=rau(X*1.4f,Y*1.4f,0,0,487)*.5f+rau(Y*1.4f,X*1.4f,0,0,487)*.5f;auf(p,ton(1,1.f),.30f*ss(.68f,.78f,na));return p;}
// ---- Augensaeule 16x32: Deckplatte, steinernes Auge, zwei Windungen, Fuss
static Pkt augensaeule(float x,float y){float X=fabsf(x-8);float dp=rund2(X,y-2.6f,7.6f,2.3f,.4f);if(dp<0){Pkt p=ton(4,1.f+.1f*korn(X,y,491));auf(p,ton(5,1.04f),.95f*ss(-1.0f,-.7f,dp));auf(p,ton(1,.9f),.7f*ss(-.24f,.0f,dp));return p;}
  auto f=[&](float a,float b)->Hm{float s=a-8,x=fabsf(s);Hm h{TIEF,0};float d=std::max(x-7.3f,std::max(4.8f-b,b-7.4f));ob(h,woelb(d,.8f,.8f,3.4f),1);d=std::max(x-6.7f,std::max(7.f-b,b-29.f));if(d<0)ob(h,.2f+.6f*sqrtf(1-x*x/46),5);
    ob(h,kugel(s,b-13.0f,6.9f,5.6f,4.2f,1.0f),1);float ag=elli(s,b-13.1f,5.1f,3.5f);if(ag<0)h={3.4f,3};float au=hypotf(s,b-13.1f);if(ag<-.25f)ob(h,2.4f+2.8f*sqrtf(std::max(0.f,1-au*au/24)),2);
    ob(h,woelb(fabsf(elli(s,b-12.9f,5.5f,3.9f))-.6f,.6f,.8f,4.0f),b<13?1:1);
    for(int i=0;i<2;i++){float m=20.4f+4.3f*i,w=6.9f-.5f*(1-i),q=b-m-.05f*(16-x*x)*.5f-.10f*s*(i?1:-1);float dd=std::max(x-w,fabsf(q)-2.25f);if(dd<0)ob(h,2.0f+2.4f*sqrtf(std::max(0.f,1-x*x/(w*w*1.1f)))+1.5f*sqrtf(std::max(0.f,1-q*q/5.1f))-.3f*ss(.4f,.1f,fabsf(remainderf(s-q*.5f,2.6f)))*(q>.4f),1);}
    d=rund2(x,b-29.6f,7.5f,1.9f,.5f);ob(h,woelb(d,.8f,1.f,4.6f),1);return h;};
  Li l=relief(f,x,y);if(l.h<=TIEF){Pkt p=ton(1,.9f);return p;}float n=korn(x,y,493);Pkt p;
  if(l.m==2){float r=hypotf(x-8,y-13.1f);p=ramp({3,4,5},.35f+.75f*l.t);auf(p,ramp({2,3},.3f+.5f*ss(11,15,y)),ss(2.45f,2.2f,r));auf(p,ton(1,.9f),std::max(ss(1.25f,1.0f,r),.8f*strich(r-2.4f,.14f,.16f)));auf(p,ton(8,1.f),.95f*ss(.75f,.5f,hypotf(x-7.1f,y-12.1f)));}
  else if(l.m==3)p=ton(1,.8f);else{p=stein(l.m==5?std::initializer_list<int>{1,2,3}:std::initializer_list<int>{1,2,3,4,5},l,n*1.1f,.94f);auf(p,ton(5,1.f),.3f*l.gl);}
  kante(p,l);auf(p,ton(1,.9f),ss(31.2f,31.7f,y));return p;}
// ---- Waechterbueste auf Kupferplatte 32x32: Reihe 3 (1 2 3 4 Stein, 7 5 Platte, 6 Kante)
static Hm buesteh(float v,float y){float x=fabsf(v-16);Hm h{0,0};
  ob(h,woelb(kap(x,y,11.6f,9.5f,13.0f,2.8f,2.6f,.25f),2.f,2.0f,1.8f),1);                         // Hoerner
  ob(h,kugel(x,y-16.5f,12.6f,13.6f,6.4f),1);                                                         // Schaedel
  ob(h,woelb(elli(x,y-9.0f,9.6f,8.2f),4.5f,2.4f,5.4f),2);                                             // Helmkappe
  float rg=hypotf(x,y-8.2f);ob(h,woelb(fabsf(rg-3.0f)-.65f,.6f,.9f,7.6f),2);ob(h,rg<1.8f?7.4f+1.4f*sqrtf(1-rg*rg/3.3f):TIEF,3);
  ob(h,woelb(kap(x,y,1.0f,16.0f,9.6f,13.4f,1.3f,1.0f),1.2f,1.5f,7.0f),1);                            // Brauen
  float ax=x-5.4f,ay=y-17.6f;float ag=elli(ax,ay+.12f*ax,3.3f,1.6f);if(ag<0&&h.h<8.f)h={4.8f+1.1f*sqrtf(std::max(0.f,1-ax*ax/11-ay*ay/2.6f)),4};
  ob(h,woelb(kap(x,y,0,15.8f,0,20.0f,1.3f,2.1f),1.8f,2.2f,6.8f),1);                                    // Nase
  ob(h,woelb(kap(x,y,9.6f,19.4f,8.2f,26.6f,3.0f,2.2f),2.8f,2.2f,4.4f),1);                              // Wangen
  float ma=kap(x,y,0,22.9f,7.6f,21.0f,1.5f,1.0f);if(ma<0){h={3.4f,5};if(ma<-.25f&&fabsf(remainderf(x-.0f,2.2f))<.92f)h={5.0f,6};}
  ob(h,woelb(fabsf(ma-.45f)-.42f,.42f,.6f,6.2f)*(ma>0?1:-1)-(ma>0?0:99),1);
  ob(h,woelb(kap(x,y,0,25.6f,0,29.4f,2.7f,1.7f),2.2f,2.6f,5.0f),2);                                  // Bart
  if(h.m==2&&y>24)h.h-=.5f*ss(.4f,.1f,fabsf(remainderf(y-.10f*x*x-25.2f,1.9f)));
  ob(h,woelb(kap(x,y,12.6f,16.5f,11.6f,26.8f,1.7f,1.3f),1.6f,1.6f,2.4f),2);                             // Wangenklappe
  if(h.m==2&&y<16&&rg>4.4f)h.h-=.45f*ss(.35f,.08f,fabsf(x-.0f-.5f*(8.2f-y)*.0f))*(y<5)+.5f*ss(.35f,.1f,fabsf(elli(x,y-9.0f,7.9f,6.6f)));
  return h;}
static Pkt sockelp(float v,float y,int fl,int fl2,int li,float du){float X=fabsf(v-16),d=rund2(X,y-16,15.6f,15.6f,.6f);float n=korn(X,y,501);Pkt p=ramp({1,fl2,fl},.80f+.25f*n);auf(p,ton(li,1.f),.6f*strich(d+.95f,.22f,.16f)*ss(20,2,y));if(y>28.6f){p=ramp({1,fl2,li},.92f-.25f*ss(29.4f,31.4f,y)+.1f*n);auf(p,ton(li,1.2f),.7f*strich(y-29.1f,.2f,.16f));auf(p,ton(1,.9f),.5f*strich(y-28.6f,.12f,.14f));}
  auf(p,ton(1,.9f),du);auf(p,ton(1,.9f),ss(-.42f,-.1f,d));return p;}
static Pkt bueste(float v,float y){float X=fabsf(v-16);Li l=relief(buesteh,v,y);float n=korn(X,y,503);if(l.m==0){float sh=0;for(int i=1;i<5;i++)sh=std::max(sh,ss(.5f,3.f,buesteh(v,y-i*.8f).h)*(1.05f-.18f*i));Pkt p=sockelp(v,y,7,5,6,.6f*sh);kante(p,l);return p;}
  Pkt p;if(l.m==4){p=ramp({2,3,4},.55f+.6f*l.t);auf(p,ton(1,.85f),.55f*ss(.5f,-.9f,y-17.6f));float r=hypotf(X-4.9f,y-17.7f);auf(p,ton(1,.85f),ss(1.0f,.75f,r));}
  else if(l.m==5)p=ton(1,.8f);else if(l.m==6)p=ramp({3,4},.3f+.9f*l.t);else if(l.m==3){p=ramp({1,2,3,4},.95f*l.t);auf(p,ton(8,1.f),.8f*l.gl);}
  else{p=ramp({1,2,3,4},(l.m==2?.04f:-.04f)+.86f*l.t+.17f*n);auf(p,ton(4,1.05f),.35f*l.gl);}
  kante(p,l);return p;}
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
// ---- Bordüre mit Maeander (Reihe 2: 1 2 3 4 5) und Gewebekante
static float maeander(float s,float q){ // s laengs (Periode 8), q quer 0..4
  s=fmodf(s+80,8);auto seg=[&](float ax,float ay,float bx,float by){float m=9;for(int k=-1;k<=1;k++)m=std::min(m,kap(s+8*k,q,ax,ay,bx,by,0,0));return m;};
  float d=seg(0,3.6f,1.2f,3.6f);for(auto&e:{V{1.2f,3.6f,0},V{1.2f,.4f,0},V{6.4f,.4f,0},V{6.4f,2.6f,0},V{3.6f,2.6f,0}}){static thread_local V l{0,0,0};if(e.x!=1.2f||e.y!=3.6f)d=std::min(d,seg(l.x,l.y,e.x,e.y));l=e;}
  return std::min(d,std::min(seg(6.4f,3.6f,8,3.6f),seg(6.4f,2.6f,6.4f,3.6f)*1.f));}
static Pkt leiste(float u,float s,bool vorn){float n=korn(u,s*.5f,0)*0;(void)n;Pkt p=ramp({2,3,4,5},.66f+.10f*(rau(s*.5f,u,4,0,521)-.5f));
  auf(p,ton(5,1.02f),.7f*strich(u-(vorn?.55f:6.6f),.22f,.2f));if(!vorn)auf(p,ton(5,1.02f),.45f*strich(u-1.4f,.2f,.2f));
  float d=maeander(s,vorn?u-1.0f:u-2.0f);auf(p,ton(2,1.f),.85f*ss(.42f,.2f,d));auf(p,ton(5,1.f),.0f);return p;}
static Pkt leistev(float x,float y){Pkt p=leiste(x,y,false);auf(p,ton(1,.9f),ss(.95f,.6f,x));auf(p,ton(2,1.f),.9f*ss(7.05f,7.4f,x));return p;}
static Pkt leisteh(float x,float y){Pkt p=leiste(y,x,true);if(y>5.2f){p=ramp({1,2,3},.95f-.35f*ss(5.4f,7.2f,y));auf(p,ton(5,1.f),.6f*strich(y-5.5f,.18f,.16f));}auf(p,ton(1,.9f),ss(7.0f,7.35f,y));return p;}
static Pkt leisteecke(float x,float y){Pkt p=y<5.2f?ramp({2,3,4,5},.66f):leisteh(x,y);if(y<5.2f){float d=std::max(fabsf(x-4.0f),fabsf(y-2.8f));auf(p,ton(5,1.02f),.7f*strich(x-1.4f,.2f,.2f));auf(p,ton(2,1.f),.85f*strich(d-1.55f,.18f,.16f));auf(p,ton(2,1.f),.85f*ss(.6f,.35f,d));}auf(p,ton(1,.9f),ss(.95f,.6f,x));return p;}
static Pkt gewebe(float x,float y){float X=fabsf(x-4),Y=fabsf(y-4),m=std::max(X,Y);float fd=.5f+.5f*cosf((x+y)*6.2832f*1.0f),f2=.5f+.5f*cosf((x-y)*6.2832f);Pkt p=ramp({2,7,6},.50f+.10f*(fd-f2));
  float ra=X+Y;auf(p,ton(6,1.12f),.85f*strich(fabsf(X-Y)*.707f,.42f,.16f)*ss(3.0f,2.7f,m)*ss(1.0f,1.4f,ra));auf(p,ton(2,.9f),.7f*strich(ra-1.75f,.18f,.18f));auf(p,ton(4,1.f),.75f*ss(1.05f,.75f,ra));auf(p,ton(6,1.f),.7f*strich(m-3.25f,.16f,.16f));auf(p,ton(1,.9f),.85f*ss(3.65f,3.85f,m));hell(p,.96f+.08f*fd*f2);return p;}
// ---- Eisfliese, Viertel einer 16er Platte (2 Fuge, 3 Eis, 4 Kante)
static Pkt eisfliese(float x,float y){float e=std::min(x,y),r=rund2(8-x,8-y,7.2f,7.2f,1.1f);float n=.5f*(fbm(x*.6f,y*.6f,0,0,531)+fbm(y*.6f,x*.6f,0,0,531))-.5f;Pkt p=ton(3,1.f+.12f*n);
  auf(p,ton(4,1.f),.22f*ss(.12f,.3f,n)+.10f*ss(4,8,e));float ri=fabsf(.5f*(rau(x*.45f,y*.45f,0,0,533)+rau(y*.45f,x*.45f,0,0,533))-.5f);auf(p,ton(4,1.1f),.45f*ss(.035f,.008f,ri)*ss(1.6f,2.4f,e));
  auf(p,ton(4,1.02f),.92f*strich(r+.75f,.38f,.22f));auf(p,ton(2,.95f),.55f*strich(r+1.5f,.14f,.2f));auf(p,ton(2,.95f),ss(-.30f,-.02f,r));auf(p,ton(9,.9f),.45f*ss(.2f,.9f,r)*ss(.6f,.2f,e));return p;}
// ---- Abbruchkanten an Gruben: Bruchsteine 1..5, je Kachel
struct Stk{float x,y,a,b;int s;};
static Pkt kanteb(float x,float y,const std::vector<Stk>&S,bool ob){auto f=[&](float a,float b)->Hm{Hm h{-2.5f,0};for(auto&s:S){float dx=(a-s.x)/s.a,dy=(b-s.y)/s.b,w=atan2f(dy,dx),r=hypotf(dx,dy);float k=1+.10f*sinf(w*3+s.s*1.7f)+.05f*sinf(w*5+s.s);r/=k;if(r<1){float fl=.55f*fabsf(sinf(w*1.5f+s.s*2.1f));::ob(h,3.4f*powf(1-r*r,.5f)-.55f*fl*r+.0f*s.s,1+s.s);}}return h;};
  Li l=relief(f,x,y);if(!l.m)return ton(1,.8f);float n=fbm(x,y,8,8,541)-.5f;Pkt p=ramp({1,2,3,4,5},.0f+.62f*l.t+.24f*n-(ob?.34f*ss(3.0f,7.5f,y):0.f));auf(p,ton(1,.8f),.85f*l.li);auf(p,ton(1,.8f),.55f*ss(.5f,-1.2f,l.h));return p;}
static std::vector<Stk> obst(){std::vector<Stk>S;for(int i=-1;i<=2;i++){S.push_back({3.2f+8*i,2.6f,4.2f,5.2f,1});S.push_back({7.2f+8*i,1.2f,2.4f,3.2f,2});}return S;}
static std::vector<Stk> unst(){std::vector<Stk>S;for(int i=-1;i<=2;i++){S.push_back({8.f*i,6.5f,3.9f,3.5f,3});S.push_back({4.f+8*i,7.6f,2.8f,2.3f,4});}return S;}
static std::vector<Stk> seit(int o,int n){std::vector<Stk>S;for(int i=o;i<=n;i++){S.push_back({1.0f,1.4f+8*i,4.3f,3.9f,5});S.push_back({.4f,5.6f+8*i,2.7f,2.5f,6});}return S;}
static std::vector<Stk> plus(std::vector<Stk>a,const std::vector<Stk>&b){a.insert(a.end(),b.begin(),b.end());return a;}
// ---- Treppenschacht, unterer Rahmen 32x8 (1..4)
static Pkt schacht(float x,float y){float X=16-fabsf(x-16),e=std::min(X,8-y);float n=korn(X,y,551);bool un=8-y<X;Pkt p=ton(1,.85f);if(e>1.6f&&e<6.2f){p=ramp({1,2,3,4},(e<3.1f?1.05f:e<4.3f?.62f:.36f)+.05f*n-(un&&e>3?.12f:0.f));auf(p,ton(1,.9f),.55f*strich(e-3.15f,.10f,.16f)+.4f*strich(e-4.4f,.10f,.16f));auf(p,ton(1,.9f),std::max(ss(1.95f,1.65f,e),ss(5.7f,6.15f,e)));auf(p,ton(1,.9f),.7f*ss(.25f,.08f,fabsf(X-(8-y))*.707f)*(X<6.2f));}return p;}
// ---- Erloschene Feuerschale 16x32: Bauform wie fackel (kueche.cpp), Reihe 2 (9..d)
static float kast(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
static float ringt(V p,float y,float R,float r){return hypotf(hypotf(p.x,p.z)-R,p.y-y)-r;}
static float scheibe(V p,float r,float y0,float y1,float k){float d=hypotf(p.x,p.z)-r+k,h=fabsf(p.y-(y0+y1)*.5f)-(y1-y0)*.5f+k;return std::min(std::max(d,h),0.f)+hypotf(std::max(d,0.f),std::max(h,0.f))-k;}
static void beckenrund(Tr&t,V p,float o,float tief,float R){float r=hypotf(p.x,p.z),q=cl((o-p.y)/tief,0,1),w=R*(.42f+.58f*sqrtf(1-q*q*.96f));float d=std::max((r-w)*.8f,std::max(p.y-o,o-tief-p.y));
  d=std::max(d,-std::max(r-R+1.1f,o-2.6f-p.y));u(t,d,1);u(t,ringt(p,o-.1f,R-.35f,.62f),2);u(t,std::max(fabsf(p.y-(o-tief*.45f))-.42f,fabsf(r-w)-.32f),4);
  float hk=o-2.5f+.5f*sinf(fabsf(p.x)*2.6f+.8f)*sinf(p.z*2.5f+.4f)+.4f*(1-r/R);u(t,std::max((p.y-hk)*.55f,std::max(r-R+1.0f,o-3.6f-p.y)),3);
  V s{fabsf(p.x),p.y,p.z};u(t,kegel(s,{3.6f,o-1.6f,1.2f},{-1.f,o-1.3f,-1.6f},.75f,.6f),6);u(t,kegel(s,{-1.f,o-1.5f,2.6f},{2.6f,o-1.2f,-2.4f},.7f,.55f),6);}
static Tr fackelaus(V p){Tr t{1e9f,0};u(t,kast(p,{0,1.1f,0},{7.35f,1.1f,6.7f},.45f),5);u(t,scheibe(p,5.0f,2.0f,3.2f,.5f),1);u(t,ringt(p,3.1f,3.6f,.5f),2);
  u(t,kegel(p,{0,3,0},{0,8,0},2.5f,1.25f),1);u(t,kegel(p,{0,8,0},{0,21,0},1.25f,1.45f),1);u(t,ell(p-V{0,12.5f,0},{2.3f,1.2f,2.3f}),2);beckenrund(t,p,29.5f,9.f,7.1f);return t;}
static Pkt fackelausf(int m,V p,V n,float l,float gl){float g=.10f*(fbm(fabsf(p.x)*1.3f,(p.y+p.z)*1.3f,0,0,105)-.5f);if(m==3)return ramp({9,10,11},.10f+.45f*l+3*g);if(m==6)return ramp({9,10},.15f+.5f*l+2*g);
  float in=ss(7.3f,5.6f,hypotf(p.x,p.z))*ss(26.9f,29.1f,p.y);Pkt q=ramp({9,10,11,12,13},(m==2||m==4?.14f:.04f)+.80f*l+g-(m==2?0:.30f*in));auf(q,ton(13,1.1f),.5f*gl);return q;}
// ---- Grosse Truhe 32x24, Reihe 6 (1, 2 3 rot, 6 gold, 4 weiss); offen und zu teilen die untere Reihe
static const float GW=14.7f,GT=8.7f,GH=11.2f;
static Tr gtruhe(V p,bool zu){Tr t{1e9f,0};float X=fabsf(p.x);
  float k=kast(p,{0,GH*.5f,0},{GW,GH*.5f,GT},.3f);if(!zu)k=std::max(k,-kast(p,{0,GH,0},{GW-1.5f,GH-1.f,GT-1.5f},.2f));u(t,k,2);
  float g=kast(p,{0,GH*.5f,0},{GW+.4f,GH*.5f,GT+.4f},.35f);float b=std::min(std::min(fabsf(X-GW+1.0f)-1.35f,fabsf(p.y-1.0f)-1.0f),std::min(fabsf(p.y-GH+.75f)-.8f,fabsf(X-7.6f)-.9f));
  float in=-kast(p,{0,GH*.5f,0},{GW-1.5f,GH+2,GT-1.5f},.2f);u(t,std::max(std::max(g,b),in),3);
  if(zu){V q=p-V{0,GH+.05f,0};float r=hypotf(q.y*1.10f,q.z)-GT;float d=std::max(std::max(r*.9f,-q.y),X-GW);float fu=fabsf(remainderf(atan2f(q.y,q.z)-1.5708f,.45f))*GT;u(t,d+.12f*ss(.3f,.06f,fu)-.08f,1);
    float s=r-.5f,bb=std::min(std::min(fabsf(X-GW+1.0f)-1.35f,fabsf(X-7.6f)-.9f),fabsf(q.y-.6f)-.65f);u(t,std::max(std::max(s*.9f,-r-.6f),std::max(bb,std::max(-q.y,X-GW-.3f)))-.08f,3);}
  else{V q=p-V{0,GH+.4f,-GT-.3f};u(t,kast(q,{0,2.4f,-.8f},{GW,2.4f,.9f},.3f),5);u(t,std::max(kast(q,{0,2.4f,-.8f},{GW+.3f,2.7f,1.2f},.3f),-(std::max(X-GW+1.6f,q.y-4.1f))),3);}
  u(t,kast(p,{0,zu?GH-1.4f:GH-2.4f,GT+.7f},{3.0f,zu?3.0f:2.2f,.7f},.5f),4);return t;}
static Pkt gtruhef(int m,V p,V n,float l,float gl,bool zu){float X=fabsf(p.x);
  if(m==1||m==2||m==5){float g=maser(X+3,(p.y+p.z)*.8f,4);bool innen=!zu&&(m==5||(X<GW-1.3f&&fabsf(p.z)<GT-1.3f));if(innen){Pkt q=ramp({1,2,3},.10f+.60f*l+.05f*g);if(m==2)auf(q,ton(1,.85f),.30f+.62f*ss(GH-.3f,3.f,p.y));return q;}
    Pkt q=ramp({1,2,3},.22f+.76f*l+.06f*g,1.03f);auf(q,ton(4,1.f),.25f*gl);if(m==2)auf(q,ton(1,1.f),.6f*strich(p.y-5.6f,.10f,.14f)*(p.z>0));return q;}
  Pkt q=ramp({1,6},.18f+.90f*l,1.08f);auf(q,ton(4,1.02f),.55f*gl*gl);
  if(m==4){float y=p.y-GH+2.2f;auf(q,ton(1,1.f),.95f*std::max(ss(1.0f,.8f,hypotf(p.x,y-.4f)),ss(.62f,.42f,fabsf(p.x)*(1-.12f*(y+1)))*(y<.4f&&y>-1.7f)));auf(q,ton(1,1.f),.5f*strich(rund2(p.x,p.y-GH+1.4f,2.3f,2.3f,.4f),.12f,.14f)*zu);}
  else if(m==3&&p.z>GT){float a=std::min(fabsf(X-GW+1.0f),fabsf(X-7.6f));float b=std::min(fabsf(p.y-1.0f),fabsf(p.y-GH+.75f));auf(q,ton(1,1.f),.65f*ss(.52f,.3f,hypotf(a,b)));auf(q,ton(4,1.f),.5f*ss(.3f,.1f,hypotf(a+.1f,b-.15f)));}
  return q;}
int main(int,char**a){
  std::vector<Bild>B;auto tausch=[](Pkt(*f)(float,float)){return [f](float x,float y){return f(y,x);};};
  B.push_back({"di_pfeiler",2,4,pfeilera});B.push_back({"di_pfeilers",4,2,tausch(pfeilera)});B.push_back({"di_saeule",2,4,pfeilerb});
  B.push_back({"di_fratze",4,3,fratze});B.push_back({"di_fratzes",3,4,tausch(fratze)});B.push_back({"di_speier",4,3,speier});B.push_back({"di_gitter",4,2,gitter});B.push_back({"di_schwall",1,1,schwall});
  const char*Z[3]={"","b","c"};
  B.push_back({"di_pflockein",2,2,[](float x,float y){return pflock(x,y,0,4.6f);}});
  for(int i=0;i<3;i++){std::string z=Z[i];auto n=[&](const char*s){return std::string(s)+z;};
    B.push_back({n("di_lampe"),4,2,[i](float x,float y){return lampe(x,y+8,i);}});B.push_back({n("di_lampes"),2,4,[i](float x,float y){return lampe(y,x+8,i);}});
    B.push_back({n("di_wasser"),2,2,[i](float x,float y){return wasser(x,y,i);}});B.push_back({n("di_lava"),2,2,[i](float x,float y){return lava(x,y,i);}});
    B.push_back({n("di_bandg"),2,1,[i](float x,float y){return bandg(x,y,i);}});B.push_back({n("di_bandb"),2,1,[i](float x,float y){return bandb(x,y,i);}});B.push_back({n("di_bandq"),2,1,[i](float x,float y){return bandq(x,y,i);}});
    B.push_back({n("di_rubin"),1,2,[i](float x,float y){return rubin(x,y,i);}});B.push_back({n("di_dornen"),1,1,[i](float x,float y){return dornen(x,y,i);}});B.push_back({n("di_pflock"),2,2,[i](float x,float y){return pflock(x,y,i);}});B.push_back({n("di_warp"),2,2,[i](float x,float y){return warp(x,y,i);}});}
  B.push_back({"di_ufero",1,1,[](float x,float y){return uferrand(y,x);}});B.push_back({"di_ufers",1,1,[](float x,float y){return uferrand(x,y);}});
  B.push_back({"di_uferei",1,1,[](float x,float y){float e=std::min(x,y);return uferrand(e,x<y?y:x);}});B.push_back({"di_ufera",1,1,[](float x,float y){float e=std::max(x,y);return uferrand(e>2.6f?hypotf(std::max(x-2.6f,0.f),std::max(y-2.6f,0.f))+2.6f:e,x>y?y:x);}});
  B.push_back({"di_stachel",2,2,stachel});B.push_back({"di_hoch",2,2,blockhoch});B.push_back({"di_tief",2,2,blocktief});B.push_back({"di_stern",2,2,[](float x,float y){return sternplatte(x,y,false);}});B.push_back({"di_sternh",2,2,[](float x,float y){return sternplatte(x,y,true);}});
  B.push_back({"di_taster",2,2,taster});B.push_back({"di_block",4,4,grossblock});B.push_back({"di_auge",2,4,augensaeule});B.push_back({"di_bueste",4,4,bueste});B.push_back({"di_zyklop",4,4,zyklop});
  B.push_back({"di_leistev",1,1,leistev});B.push_back({"di_leisteh",1,1,leisteh});B.push_back({"di_leistee",1,1,leisteecke});B.push_back({"di_gewebe",1,1,gewebe});B.push_back({"di_eis",1,1,eisfliese});
  auto O=obst(),U=unst();auto kb=[](std::vector<Stk>S,bool o=false){return [S,o](float x,float y){return kanteb(x,y,S,o);};};
  B.push_back({"di_ko",1,1,kb(O,true)});B.push_back({"di_ku",1,1,kb(U)});B.push_back({"di_ks",1,1,kb(seit(-1,1))});B.push_back({"di_koe",1,1,kb(plus(seit(0,1),O),true)});B.push_back({"di_kue",1,1,kb(plus(U,{{8.2f,7.6f,5.2f,4.8f,7}}))});B.push_back({"di_kui",1,1,kb(plus(seit(-1,0),U))});
  B.push_back({"di_schacht",4,1,schacht});B.push_back({"di_dunkel",1,1,[](float,float){return ton(1,1.f);}});
  Moebel F{fackelaus,fackelausf,8,25.0f};F.kipp=.90f;F.kontur=9;B.push_back({"di_fackelaus",2,4,aus(rendere(F,2,4))});
  Moebel T{[](V p){return gtruhe(p,true);},[](int m,V p,V n,float l,float g){return gtruhef(m,p,n,l,g,true);},16,16.3f};T.kipp=.90f;Moebel A{[](V p){return gtruhe(p,false);},[](int m,V p,V n,float l,float g){return gtruhef(m,p,n,l,g,false);},16,16.3f};A.kipp=.90f;
  Maler t0=aus(rendere(T,4,3)),t1=aus(rendere(A,4,3));B.push_back({"di_truhe",4,3,t0});B.push_back({"di_truheauf",4,3,[t0,t1](float x,float y){return y<16?t1(x,y):t0(x,y);}});
  schreibe(B,a[1]);}
