// Zweite Mauerart (verzierte Bloecke), Schraegwaende, Tueren und Tore aller Richtungen, Risse, Treppenkoepfe, Rahmen (ma_)
#include "mauer.h"
typedef std::initializer_list<int> Reihe;
struct P2{float x,y;};
static const Reihe ST={9,10,11,12,13};
static float strecke(float x,float y,P2 a,P2 b){float dx=b.x-a.x,dy=b.y-a.y,t=cl(((x-a.x)*dx+(y-a.y)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-a.x-t*dx,y-a.y-t*dy);}
static float zug(float x,float y,const std::vector<P2>&K){float d=99;for(size_t i=0;i+1<K.size();i++)d=std::min(d,strecke(x,y,K[i],K[i+1]));return d;}
static float per16(float v){return fmodf(v+3200,16);}
// ================= Zweite Mauer =================
// Maeanderband u 24..32: stehendes Band mit Zinnen, Periode 8. q = ohne Zinne (Ecke)
static Pkt zinnen(float a,float v,bool glatt=false){float X=fabsf(fmodf(v+3200,8)-4);float n=fbm(v*.5f,a*.8f,8,0,301)-.5f;
  Pkt p=ton(15,1.f+.28f*n);auf(p,ton(9,.9f),ss(1.75f,1.45f,a)+.45f*ss(3.2f,1.5f,a)*(a>=1.6f));
  float l=glatt?fabsf(a-6.25f):X<2.f?(a<4.5f?hypotf(std::max(X-1.45f,0.f),a-3.2f):fabsf(X-1.45f)):fabsf(a-6.25f);
  if(!glatt){float s1=strecke(X,a,{0,3.2f},{1.45f,3.2f}),s2=strecke(X,a,{1.45f,3.2f},{1.45f,6.25f}),s3=strecke(X,a,{1.45f,6.25f},{4.2f,6.25f});l=std::min(s1,std::min(s2,s3));}
  auf(p,ton(9,.9f),.85f*ss(.95f,.62f,l));auf(p,ton(14,1.02f+.18f*n),ss(.62f,.42f,l));auf(p,ton(9,.95f),ss(7.0f,7.25f,a));return p;}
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
static Pkt ecke2(float x,float y,bool vor){bool h=vor?y>x:y<x;float u=h?y:x,v=h?x:y,d=fabsf(x-y)*.707f;Pkt p;
  if(u<24){p=mauer2(u,v);auf(p,ton(9,.9f),(u<1.f?.3f:.8f)*ss(.40f,.12f,d));}
  else p=zinnen(u-24,v,x>=24&&y>=24);
  if(u<8&&std::max(x,y)<8){ // Eckblock der Krone
    float X=x-4.5f,Y=y-4.5f,e=vor?1.f:0;if(vor){X=x-4.f;Y=y-4.f;}float r=-rund2(X,Y,3.0f,3.0f,1.f),n=fbm(x*.7f,y*.7f,0,0,351)-.5f;if((vor?std::max(x,y):std::min(x,y))>1.2f||vor)if(r>-.1f){Pkt q=ramp(ST,.72f+.2f*n+.2f*ss(.9f,.4f,r)*ss(1.f,-1.f,X+Y)-.2f*ss(.9f,.4f,r)*ss(-1.f,1.f,X+Y));float k=hypotf(X,Y);auf(q,ton(9,.9f),.9f*std::max(strich(k-1.9f,.14f,.14f),ss(.75f,.55f,k)));auf(q,ton(9,.9f),.95f*ss(.38f,.12f,r));if(vor&&std::max(x,y)<1.2f)q=ramp({11,12,13},.93f);auf(p,q,ss(-.08f,.1f,r));}(void)e;}
  return p;}
// Vorspringende Ecke der Randsteine (Standardmauer), Kachel 24..32
static Pkt randvor(float x,float y){float a=x-24,b=y-24;Pkt p=ton(9,.95f);auto st=[&](float X,float Y,float w,float h){float d=-rund2(X,Y,w,h,.6f);if(d<-.1f)return;float n=fbm(x*.75f,y*.75f,0,0,243)-.5f;
    Pkt q=d<1.05f?ramp({9,15,14},.86f+.25f*n):ton(15,1.02f+.3f*n);auf(q,ton(9,.9f),.55f*strich(d-1.05f,.07f,.14f));auf(p,q,ss(-.08f,.12f,d));};
  st(a+1.45f,b-4.6f,3.2f,2.55f);st(a-4.6f,b+1.45f,2.55f,3.2f);st(a-4.6f,b-4.6f,2.55f,2.55f);return p;}
static Pkt vor1(float x,float y){return x>=24&&y>=24?randvor(x,y):mauerecke(x,y,true);}
// ================= Schraegwaende: 5 Kacheln in einer Reihe, u = x+y-8 =================
static Pkt schraeg(float x,float y,bool zwei){float u=x+y-8,v=x-y+8;Pkt p;if(u<0)p=ton(12,1.f);else if(u>=32)p=frei();else p=zwei?mauer2(u,v):mauerR(u,v);
  if(u>=32)schattig(p,9,.75f*ss(32.7f,32.f,u));return p;}
// ================= Ziegelschacht-Mauer (wie kueche.cpp schicht), schraeg =================
static Pkt ziegel(float u,float v,int s=0){static const float G[]={0,3.5f,6.5f,9.5f,11.5f,13.5f,15.5f,17.5f,19.5f,21.5f,23.5f,25.5f};int i=0;while(i<10&&u>=G[i+1])i++;float h=G[i+1]-G[i],f=u-G[i];
  float g=fbm(v*.75f,u*1.4f,6,0,131+s)-.5f,t=.90f+.26f*g+.10f*ss(.75f,.3f,f)-.24f*ss(h-.9f,h-.15f,f);Pkt p=ramp({9,10,11},.46f*t+.02f*ss(8,2,u));
  auf(p,ton(9,.85f),.92f*ss(.36f,.12f,std::min(i?f:9.f,h-f)));if(!i)auf(p,ton(9,.85f),.95f*ss(.62f,.35f,u));
  static const float J[]={.5f,4.5f,.5f,4.5f,7.5f,.5f,4.5f,.5f,4.5f,7.5f,.5f};auf(p,ton(9,.85f),.85f*ss(.34f,.12f,fabsf(remainderf(v-J[i],i<3?16:8))));return p;}
static Pkt zschraeg(float x,float y){float u=x+y-8;if(u<0)return ziegel(3.4f+fabsf(remainderf(u,6.f)),x-y+64); /* Ecke hinter dem Mauerkranz: Ziegel laufen weiter, sonst scheint der Boden durch */ if(u>=24)return ton(9,.95f);return ziegel(u,x-y+64);}
// ================= Tueren. u von aussen 0..32, v quer 0..32, s = Abstand vom Rand der Tuer, a = von der Mitte =================
static const float PB=5.6f;
static void pfosten(Pkt&p,float u,float s){ // wie die offenen Tueren in wandteile.cpp
  float g=maser(u,s*.9f+2,71,0),r=(s-2.6f)/2.8f;p=ramp(ST,.70f+.04f*g-.22f*r*fabsf(r)+.16f*ss(1.2f,.6f,s)-.30f*ss(4.3f,5.4f,s)-.12f*ss(22.6f,23.8f,u));
  auf(p,ton(9,.9f),.55f*strich(s-3.9f,.09f,.13f));auf(p,ton(9,.9f),.95f*std::max(ss(.42f,.18f,s),ss(PB-.42f,PB-.16f,s)));auf(p,ton(9,.9f),.9f*ss(23.5f,23.8f,u));}
static Pkt gang(float u,float s){float f=ss(16.f,24.f,u);Pkt p=ramp({9,10,11},.95f*f*f);
  for(float st:{18.6f,21.2f}){auf(p,ton(9,.9f),.75f*strich(u-st,.16f,.16f)*f);auf(p,ton(11,1.05f),.55f*strich(u-st-.42f,.16f,.16f)*f);}auf(p,ton(9,.9f),.85f*ss(PB+2.6f,PB,s));return p;}
// Metallkante/-teil: Hoehe aus Abstand d zum Rand
static void metall(Pkt&p,float d,float t,float li,float kant=.40f){if(d<-.1f)return;Pkt q=ramp(ST,t+li*ss(1.3f,.4f,d));auf(q,ton(9,.85f),.95f*ss(kant,kant-.24f,d));auf(p,q,ss(-.08f,.08f,d));}
static void niete(Pkt&p,float x,float y,float r){float k=hypotf(x,y);if(k>r+.4f)return;auf(p,ton(9,.85f),.85f*ss(r+.35f,r+.05f,k));auf(p,ramp({11,12,13},.75f-.35f*y/r),ss(r+.05f,r-.15f,k));}
static void blatt(Pkt&p,float u,float a){ // Tuerblatt aus Bohlen (Farben f, e) mit zwei Baendern
  const float U0=8.5f,U1=23.3f,W=16-PB;float d=std::min(W-a,std::min(u-U0,U1-u));p=ton(9,.9f);if(d<0)return;
  float b=a+1.75f,z=fmodf(b,3.5f),k=std::min(z,3.5f-z);int i=(int)(b/3.5f);float g=maser(u,a*1.1f+i*9,401+i,0);
  p=ramp({9,15,14},.80f+.10f*g+.10f*(hsh(i,5,402)-.5f)+.16f*ss(1.0f,.5f,z)-.18f*ss(2.5f,3.3f,z));auf(p,ton(9,.9f),.85f*ss(.30f,.08f,k)*(a>1));
  auf(p,ton(9,.9f),.55f*ss(1.8f,.2f,u-U0)+.5f*ss(.9f,.1f,d));
  for(float m:{11.0f,20.8f}){float e=1.15f-fabsf(u-m);auf(p,ton(9,.85f),.4f*ss(-.9f,0.f,e)*(e<0));float g2=maser(a,u,411,0);metall(p,std::min(e,W-a+.5f),.52f+.05f*g2,.22f,.34f);for(float n:{6.4f,9.2f})niete(p,a-n,u-m,.42f);}
}
static void loch(Pkt&p,float u,float a,float m,float k=1){float r=hypotf(a,u-m),w=.50f*k+.16f*(u-m);float d=std::max(1.25f*k-r,std::min(w-a,std::min(u-m,m+3.3f*k-u)));auf(p,ton(13,1.04f),.75f*ss(-.55f,-.2f,d));auf(p,ton(9,.7f),ss(-.12f,.12f,d));}
static Pkt schlosstuer(float u,float a){Pkt p;blatt(p,u,a); // rundes Schloss mit Kragen
  float r=hypotf(a,(u-15.9f));auf(p,ton(9,.8f),.5f*ss(6.0f,4.6f,r));metall(p,4.75f-r,.60f,.24f);if(r<3.8f){auf(p,ton(9,.85f),.8f*strich(r-3.35f,.14f,.14f));}
  if(r<3.3f)auf(p,ramp(ST,.80f-.02f*r),ss(3.25f,3.05f,r));loch(p,u,a,14.9f);
  for(P2 n:{P2{4.0f,0}})niete(p,a-n.x,u-15.9f,.38f);return p;}
static Pkt meistertuer(float u,float a){Pkt p;blatt(p,u,a); // grosses Schloss mit Schwingen
  auto feder=[&](std::vector<P2>K,float b0,float b1,float t){float d=99,q=0;for(size_t i=0;i+1<K.size();i++){float dx=K[i+1].x-K[i].x,dy=K[i+1].y-K[i].y,l=cl(((a-K[i].x)*dx+(u-K[i].y)*dy)/(dx*dx+dy*dy),0,1),e=hypotf(a-K[i].x-l*dx,u-K[i].y-l*dy),w=(i+l)/(K.size()-1),br=mixf(b0,b1,w);if(e-br<d-q){d=e;q=br;}}
    auf(p,ton(9,.8f),.4f*ss(1.f,.1f,d-q)*(d>q));metall(p,q-d,t,.22f,.36f);};
  feder({{2.4f,20.0f},{5.2f,21.0f},{7.2f,22.2f}},1.2f,.45f,.52f);feder({{2.6f,18.2f},{5.6f,18.2f},{7.6f,17.0f}},1.25f,.4f,.60f);
  feder({{2.4f,16.0f},{5.0f,14.6f},{6.8f,12.2f},{7.3f,9.6f}},1.7f,.4f,.72f);
  float r=hypotf(a,(u-16.2f)*.86f);metall(p,4.0f-r,.70f,.24f);auf(p,ton(9,.85f),.8f*strich(r-2.85f,.12f,.14f)*(r<3.3f));loch(p,u,a,15.0f,1.12f);
  niete(p,a,u-10.6f,1.1f);return p;}
static Pkt monstertor(float u,float a){ // steinernes Falltor: Fratze mit Zackenmaul
  const float W=16-PB,U0=8.7f;float zz=fabsf(remainderf(a,4.16f))/2.08f,U1=20.7f+2.2f*zz; // Zaehne nach innen
  Pkt p=ton(9,.9f);float d=std::min(W-.1f-a,std::min(u-U0,(U1-u)*.72f));if(d<-.1f)return p;
  float n=fbm(a*.7f+9,u*.7f,0,0,421)-.5f,f=rau(a*3+40,u*3,0,0,422)-.5f;float t=.56f+.26f*n+.06f*f+.10f*ss(6.f,1.f,a)*ss(18,12,u);
  t+=.24f*ss(1.3f,.5f,d)*(u<19?1:.7f);Pkt q=ramp({9,10,11,12,13},t);auf(q,ton(9,.9f),.55f*strich(d-1.45f,.10f,.16f)*(u<19));
  float ob=fabsf(u-(18.4f+2.0f*zz)*1.f);auf(q,ton(9,.9f),.65f*strich(ob,.12f,.16f));                                       // Lippe
  // Augen: aussen hoch, innen tief
  float ex=a-5.4f,ey=u-13.7f,c=.86f,s=.51f,X=ex*c-ey*s,Y=ex*s+ey*c; // laengs / quer
  float au=1.55f-hypotf(X*.46f,Y<0?Y*1.9f:Y*.95f);auf(q,ton(13,1.f),.60f*strich(hypotf(X*.46f,(Y+.75f)*1.6f)-1.75f,.28f,.2f)*(Y<-.5f));
  auf(q,ton(9,.85f),.45f*ss(-.8f,0.f,au));auf(q,ton(9,.8f),ss(-.06f,.12f,au));
  {float gl=hypotf(X-.2f,Y-.35f);auf(q,ton(12,.9f),.8f*ss(.52f,.3f,gl));}
  float na=std::min(1.0f-fabsf(a-.95f)*1.3f,1.6f-fabsf(u-16.6f+a*.5f));auf(q,ton(9,.85f),.85f*ss(.1f,.5f,na));               // Nuestern
  {float st=fabsf(u-(11.4f+a*.10f)-0.f);auf(q,ton(9,.9f),.5f*strich(st,.09f,.15f)*ss(3.0f,2.0f,a));}
  auf(q,ton(9,.9f),.95f*ss(.40f,.14f,d));auf(p,q,ss(-.08f,.08f,d));auf(p,ton(9,.9f),.5f*ss(1.4f,0.f,u-U0)*(u>U0));return p;}
static Pkt sturz1(float u,float v){float s=std::min(v,32-v),a=16-s; // Keilsteinbogen unter der Krone der Standardmauer
  Pkt p=mauer(u,v);if(u<2.9f)return p;float M=30,r=hypotf(a,M-u),w=atan2f(a,M-u);auf(p,ton(9,.9f),.9f*ss(.0f,.5f,s)*(u>2.9f)*(1-ss(.5f,.4f,s)*0));if(s<.35f)return p;
  float th=.150f;bool mi=w<th*.62f;float z=mi?w:fmodf(w-th*.62f,th)-th/2,hw=mi?th*.62f:th/2;int i=mi?0:1+(int)((w-th*.62f)/th);
  float dx=(hw-fabsf(z))*r,o=mi?3.05f:3.45f,un=mi?8.f:7.85f,d=std::min(std::min(dx,s-.3f),std::min(u-o,un-u));if(d<-.1f)return p;
  float n=fbm(a+i*7,u,0,0,431)-.5f,t=(mi?.80f:.58f)+.25f*n+.10f*(hsh(i,2,432)-.5f)+.20f*ss(1.0f,.4f,d);Pkt q=ramp(ST,t);auf(q,ton(9,.9f),.95f*ss(.36f,.12f,d));auf(p,q,ss(-.08f,.1f,d));return p;}
static Pkt sturz2(float u,float v){float s=std::min(v,32-v),a=16-s; // zweite Mauer: Kugeln und Fangzaehne
  Pkt p=ton(9,.95f);float n=fbm(a+30,u,0,0,441)-.5f;if(u<1.25f){p=ramp({11,12,13},.93f+.12f*n);auf(p,ton(9,.9f),.8f*ss(1.f,1.25f,u));}
  float dl=std::min(a<9.2f?1.f:-1.f,std::min(u-5.5f,7.9f-u));dl=std::min(8.9f-a,std::min(u-5.6f,7.85f-u));
  if(dl>-.1f){Pkt q=ramp(ST,.56f+.22f*n+.2f*ss(.9f,.4f,dl));auf(q,ton(9,.9f),.95f*ss(.36f,.12f,dl));auf(p,q,ss(-.08f,.1f,dl));}
  if(a<8.6f&&u>=.9f){float z=fabsf(remainderf(a,2.9f)),h=(u-1.f)/4.6f,w=1.32f*(1-h)*(1-.25f*h),d=std::min((w-z)*.95f,5.4f-u);if(d>-.1f){Pkt q=ramp({11,12,13},.95f-.45f*h-.2f*ss(0,1.3f,z)+.1f*n);auf(q,ton(9,.9f),.9f*ss(.26f,.04f,d)*(u>1.3f));auf(p,q,ss(-.08f,.08f,d));}}
  float X=a-12.0f,Y=u-4.35f,r=hypotf(X,Y);if(r<3.75f){float e=-Y/std::max(r,.01f);(void)e;Pkt q=ramp(ST,.72f+.2f*n+.22f*ss(3.4f,2.8f,r)*ss(2.f,2.8f,r)-.05f*Y);if(r<1.95f)q=ramp({9,10,11},.42f+.15f*Y);auf(q,ton(9,.9f),.95f*std::max(ss(3.3f,3.55f,r),strich(r-1.95f,.16f,.14f)));auf(q,ton(13,1.f),.6f*ss(.62f,.25f,hypotf(X,Y)));auf(p,q,ss(3.75f,3.6f,r));}
  return p;}
// Aussenschwelle offener Tueren (u 0..8)
static Pkt schwelle(float u,float v,int art){float s=std::min(v,32-v),a=16-s;Pkt p;
  if(art==2){ // Kassetten 16 breit
    float X=fmodf(v,16)-8,n=fbm(per16(v)*.75f,u*.75f,12,0,451)-.5f;p=ton(9,.95f);if(u<1.25f){p=ramp({11,12,13},.93f+.12f*n);auf(p,ton(9,.9f),.8f*ss(1.f,1.25f,u));return p;}
    float d=-rund2(X,u-4.3f,7.75f,2.85f,.5f);if(d>-.1f){Pkt q=ramp(ST,.70f+.22f*n+.18f*ss(1.f,.5f,d));float e=-rund2(X,u-4.3f,6.2f,1.35f,.3f);if(e>-.1f){Pkt k=ramp({9,10,11},.60f+.25f*n);auf(k,ton(9,.9f),.8f*ss(.4f,.1f,e));auf(q,k,ss(-.08f,.1f,e));}auf(q,ton(9,.9f),.95f*ss(.38f,.12f,d));auf(p,q,ss(-.08f,.1f,d));}
    return p;}
  if(art==1){p=mauer(u,v);if(u<3)return p;}else{p=ziegel(u,v,art==4);if(u<3.3f)return p;}
  p=ton(9,.95f);float b=a+2.65f,z=fmodf(b,5.3f)-2.65f;int i=(int)(b/5.3f);float hw=i==3?2.5f:2.65f;float d=std::min(-rund2(z,u-5.65f,hw,2.05f,.6f),s-.1f),n=fbm(a+i*5,u,0,0,461)-.5f;
  if(d>-.1f){float t=(art==1?.66f:.52f)+.25f*n+.08f*(hsh(i,1,462)-.5f)+.20f*ss(1.f,.45f,d);Pkt q=ramp(ST,t);auf(q,ton(9,.9f),.95f*ss(.38f,.12f,d));auf(p,q,ss(-.08f,.1f,d));}return p;}
enum{SCHLOSS,MEISTER,MONSTER};
static Pkt tuer(float u,float v,int art,int wand){float s=std::min(v,32-v),a=16-s;
  if(u<8)return wand==2?sturz2(u,v):sturz1(u,v);if(u>=24)return ton(9,.95f);
  if(s<PB){Pkt p;pfosten(p,u,s);return p;}
  return art==SCHLOSS?schlosstuer(u,a):art==MEISTER?meistertuer(u,a):monstertor(u,a);}
// ================= Wendeltreppen im Tuerbogen =================
static Pkt wendel(float x,float y,float hoch){ // Spindel links unten, Stufen faecherfoermig nach rechts; hoch = Reichweite nach oben
  Pkt p=ton(9,.9f);float s=std::min(x,32-x);if(s<PB+.3f||y>23.7f)return p;P2 M{7.6f,24.4f};float X=x-M.x,Y=M.y-y,w=atan2f(Y,X)*57.3f,r=hypotf(X,Y);
  static const float W[]={0,24,45,63,79,93};int i=0;while(i<4&&w>=W[i+1])i++;if(w>=93||w<0)return p;float un=(w-W[i])*r/57.3f,ob=(W[i+1]-w)*r/57.3f; // Setzstufe unten dunkel, Tritt darueber hell mit Lichtkante
  float n=fbm(x*.6f,y*.6f,0,0,471)-.5f,k=1-i*.17f,ri=.36f*(un+ob);Pkt q=un<ri?ramp({9,10,11,12},(.26f+.14f*n+.10f*un/std::max(ri,.1f))*k):ramp({9,10,11,12,13},(.66f+.22f*n)*k);
  auf(q,ton(13,.95f),.55f*k*strich(un-ri-.22f,.14f,.16f)*ss(1.f,3.f,r));auf(q,ton(9,.9f),.90f*std::max(ss(.26f,.06f,un),.6f*strich(un-ri,.06f,.12f)));auf(q,ton(9,.9f),.4f*ss(1.2f,0.f,ob)*(i<4));
  auf(p,q,ss(.8f,1.8f,r)*ss(PB+.4f,PB+1.2f,s)*ss(24.f-hoch,24.f-hoch+hoch*.55f,y));
  auf(p,ton(9,.9f),.9f*ss(23.2f,23.6f,y));return p;}
static Pkt schild(float x,float y,bool ab=false,bool zg=false){float s=std::min(x,32-x),a=16-s; // Tafel mit Pfeil nach oben
  Pkt p=y<2.9f&&s<1.2f&&!zg?mauer(y,x):ton(9,.95f);float n=fbm(a+50,y,0,0,481)-.5f;float d=std::min(std::min(s-.5f,std::min(y-.15f,7.75f-y)),(s+y-2.2f)*.707f);
  if(d>-.1f){Pkt q=ramp(ST,.78f+.2f*n+.18f*ss(1.f,.4f,d));float e=std::min(std::min(s-3.6f,std::min(y-2.0f,6.1f-y)),(s+y-7.0f)*.707f);if(e>-.1f){Pkt k=ramp({9,15,14},.62f+.2f*n+.2f*ss(3.5f,6.f,y));auf(k,ton(9,.9f),.9f*ss(.45f,.12f,e));auf(q,k,ss(-.08f,.1f,e));}auf(q,ton(9,.9f),.95f*ss(.40f,.14f,d));auf(p,q,ss(-.08f,.1f,d));}
  float Y=ab?7.95f-y:y,f=std::max(std::min((Y+.55f-a*.93f)*.73f,4.9f-Y),std::min(1.75f-a,std::min(Y-.2f,ab?7.7f-Y:7.9f-Y)));auf(p,ton(9,.85f),.95f*ss(-.75f,-.5f,f));auf(p,ramp({11,12,13},.80f+.2f*ss(1.f,.3f,f)+.1f*n),ss(-.08f,.12f,f));return p;}
static Pkt auf_treppe(float x,float y){if(y<8)return schild(x,y);return wendel(x,y,14.5f);}
static Pkt ab_treppe(float x,float y){float s=std::min(x,32-x);y+=16;if(s<PB){Pkt p;pfosten(p,y,s);return p;}if(s<8)return ton(9,.9f);return wendel(x,y,8.5f);}
static Pkt ab_stufen(float x,float y){float s=std::min(x,32-x);y+=16;Pkt p;if(s<PB){pfosten(p,y,s);return p;}p=ton(9,.95f);float n=fbm(fabsf(x-16),y*2,0,0,475)-.5f;static const float O[]={16.6f,19.1f,21.5f,23.7f},H[]={.34f,.58f,.86f},E[]={2.4f,1.3f,.3f};
  for(int i=0;i<3;i++){float h=O[i+1]-O[i],f=y-O[i],d=std::min(s-8.f-E[i],std::min(f,h-f));if(d<-.1f)continue;Pkt q=ramp({9,10,11,12},(f<h*.62f?.85f:.40f)*H[i]+.16f*n+.12f*ss(.6f,.25f,f));auf(q,ton(9,.9f),.9f*ss(.26f,.06f,d));auf(p,q,ss(-.05f,.1f,d));}return p;}
static Pkt seitenrand(float x,float y){float u=x+16,s=y;Pkt p;if(s<PB){pfosten(p,u,s);return p;}return gang(u,s);}
// ================= Rissige Wand =================
// Bruchflaeche u 8..24. Die aeusseren Kacheln sind Spiegelbilder, nur die Mitte ist frei. Unten (u > 16) schmal: diese Kacheln dienen auch der zweiten Mauer.
static Pkt riss(float u,float v,int wand){float a=v-16,A=fabsf(a);Pkt p=wand==2?mauer2(u,v):mauer(u,v);if(u<8)return p;
  float m=ss(4.5f,7.5f,A),va=mixf(v,A+16,m);float x=a+(1-m)*1.1f*(rau(v*.8f,u*.8f,0,0,491)-.5f)*2+m*(a<0?-1:1)*1.1f*(rau(A*.8f+13,u*.8f,0,0,491)-.5f)*2,y=u-15.4f+1.0f*(mixf(rau(v*.8f,u*.8f,0,0,492),rau(A*.8f+13,u*.8f,0,0,492),m)-.5f)*2;
  float eng=wand==2?1.f:ss(-2.5f,.4f,u-15.4f);
  static const P2 K[]={{-7.0f,-2.4f},{-3.1f,-5.2f},{3.1f,-4.4f},{7.0f,-2.4f},{-1.8f,-.6f},{2.6f,1.0f},{-5.2f,2.6f},{-.6f,4.8f},{5.0f,4.2f}};
  float w=atan2f(y,fabsf(x)),R=(8.6f+.9f*sinf(w*5+1)+.6f*sinf(w*3+2.f)),e=hypotf(x*(.88f+.36f*eng),y*1.16f),d=R*.92f-e;if(d>-1.4f){float d1=99,d2=99;int id=0;P2 A1{0,0},B{0,0};for(int i=0;i<9;i++){float q=hypotf(x-K[i].x,y-K[i].y);if(q<d1){d2=d1;B=A1;d1=q;id=i;A1=K[i];}else if(q<d2){d2=q;B=K[i];}}
    float L=hypotf(A1.x-B.x,A1.y-B.y),k=(d2*d2-d1*d1)/(2*L),ny=(B.y-A1.y)/L;float n=fbm(va*.8f,u*.8f,0,0,493)-.5f;
    if(d>0){Pkt q=ramp({9,10,11,12},.50f+.24f*(hsh(id==3?0:id,4,494)-.5f)+.34f*n+(.26f*ss(1.3f,.6f,k))*ny);auf(p,q,.80f*ss(0.f,.8f,d));}
    float b=.28f+.26f*rau(fabsf(x)*.6f+9,y*.6f,0,0,495);float l=d>0?k:9;auf(p,ton(9,.8f),.97f*std::max(ss(b+.12f,b-.12f,l)*ss(-.1f,.2f,d),ss(b+.30f,b+.02f,fabsf(d))));auf(p,ton(13,1.05f),.40f*ss(.35f,.0f,fabsf(d+b+.45f)));}
  std::vector<std::vector<P2>>Z={{{3.6f,5.6f},{4.8f,7.0f},{5.0f,8.4f}},{{-3.0f,6.2f},{-4.6f,7.2f},{-5.4f,8.4f}}};if(wand==1){Z.push_back({{7.4f,-3.4f},{10.2f,-4.4f},{11.4f,-6.4f}});Z.push_back({{8.0f,-.6f},{10.6f,-.2f},{12.2f,-1.0f}});}
  for(const auto&Q:Z){float X=Q.size()&&fabsf(Q[0].x)>7?fabsf(x):x,q=zug(X,y,Q),l=hypotf(X-Q[0].x,y-Q[0].y)/5.f,b=.34f*std::max(0.f,1.2f-l);auf(p,ton(9,.8f),.95f*ss(b+.10f,b-.12f,q)*ss(8.f,8.8f,u)*(u<23.5f)*(b>0));}
  return p;}
// ================= Rest =================
static Pkt putz(float x,float y){ // Mauerkoerper aussen: ruhige Flaeche mit kleinen Poren (e, Pore f)
  float n=fbm(x*.5f,y*.5f,4,4,501)-.5f;Pkt p=ton(14,1.f+.035f*n);for(P2 k:{P2{3.5f,2.5f},P2{1.5f,5.5f},P2{5.5f,6.5f}}){float X=x-k.x,Y=y-k.y,r=hypotf(X,Y);auf(p,ton(15,1.f),.85f*ss(.62f,.28f,r));auf(p,ton(14,1.07f),.8f*strich(r-.72f,.12f,.16f)*ss(.1f,.6f,Y));}return p;}
static Pkt polster(float x,float y){ // Teppichfliese 16x16 (a Fuge, b Feld, c Rand)
  float X=x-8,Y=y-8,d=-rund2(X,Y,7.35f,7.35f,1.3f),n=fbm(x,y,16,16,511)-.5f,g=rau(x*4,y*4,64,64,512)-.5f;float e=-rund2(X,Y,5.6f,5.6f,1.7f);Pkt p=ton(10,.97f+.1f*g);if(d>-.1f){Pkt q=ton(12,1.f+.10f*g+.1f*n-.12f*ss(.9f,.2f,d));Pkt k=ton(11,1.f+.14f*n+.12f*g+.05f*sinf((X+Y)*2.2f)*sinf((X-Y)*2.2f));auf(k,ton(10,.95f),.5f*ss(.9f,.0f,e));auf(q,k,ss(-.10f,.12f,e));auf(q,ton(11,.95f),.5f*strich(e+1.f-.55f,.10f,.14f));auf(p,q,ss(-.06f,.16f,d));}return p;}
static Pkt kante(float x,float y){(void)y;Pkt p=ton(9,.95f);auf(p,ton(12,1.f),ss(1.1f,.9f,x));return p;}
static Pkt grubrahmen(float x,float y){ // versenkte Treppe: heller Falz, Wange
  Pkt p=ton(9,.95f);float n=fbm(x,y*.7f,0,0,521)-.5f;float d=std::min(x-2.f,y-1.9f);if(d>0){if(x<3.35f)p=ramp({11,12,13},.60f+.25f*n+.3f*ss(3.2f,2.4f,x));else if(x<6.3f){p=ramp({9,10,11},.92f-.55f*ss(3.4f,6.f,x)+.2f*n);float z=fmodf(y+2,8);auf(p,ton(9,.9f),.7f*strich(z-6.f-.2f*(x-4),.10f,.14f)*(y>4));}
    auf(p,ton(9,.9f),.95f*ss(.25f,.05f,d));auf(p,ton(9,.9f),.8f*strich(x-3.4f,.08f,.14f));}
  if(x>6.8f&&y<8){Pkt q=ramp({9,10,11,12},y<4.8f?.62f+.2f*n:.88f-.5f*ss(6.2f,7.6f,y));auf(q,ton(9,.9f),.95f*ss(1.3f,.9f,y));auf(p,q,ss(6.8f,7.1f,x));}
  return p;}
// Grubentiefe: Ziegel verlieren sich im Dunkel (Punkte dazwischen sind im Spiel leer, deshalb rasch dunkel)
static Pkt tiefe(float x,float y){bool h=y<x;float u=h?y:x,v=h?x:y;float k=.62f*ss(2.4f,.0f,u);Pkt p=ramp({9,10},.95f*(1-.9f*ss(1.9f,2.2f,u)));auf(p,ton(9,.8f),.8f*strich(u-2.05f,.15f,.2f)+.7f*ss(.35f,.1f,fabsf(remainderf(v-3.5f,8))));hell(p,k);return p;}
static Pkt dunkel(float,float){return ton(9,.10f);}
#define T(k,w) [](float x,float y){return tuer(y,x,k,w);}
#define S_(k,w) [](float x,float y){return tuer(x,y,k,w);}
int main(int,char**arg){
  std::vector<Bild>B={{"ma_ecke2",4,4,[](float x,float y){return ecke2(x,y,false);}},{"ma_vor2",4,4,[](float x,float y){return ecke2(x,y,true);}},{"ma_h2",2,4,[](float x,float y){return mauer2(y,x);}},{"ma_v2",4,2,[](float x,float y){return mauer2(x,y);}},
   {"ma_vor1",4,4,vor1},{"ma_schraeg1",5,1,[](float x,float y){return schraeg(x,y,false);}},{"ma_schraeg2",5,1,[](float x,float y){return schraeg(x,y,true);}},{"ma_zschraeg",3,1,zschraeg},
   {"ma_schloss1",4,3,T(SCHLOSS,1)},{"ma_schloss2",4,3,T(SCHLOSS,2)},{"ma_meister",4,3,T(MEISTER,1)},{"ma_tor1",4,3,T(MONSTER,1)},{"ma_tor2",4,3,T(MONSTER,2)},
   {"ma_sschloss2",3,4,S_(SCHLOSS,2)},{"ma_stor2",3,4,S_(MONSTER,2)},{"ma_sschloss1",3,4,S_(SCHLOSS,1)},{"ma_stor1",3,4,S_(MONSTER,1)},
   {"ma_schw1",4,1,[](float x,float y){return schwelle(y,x,1);}},{"ma_schw2",4,1,[](float x,float y){return schwelle(y,x,2);}},{"ma_schw3",4,1,[](float x,float y){return schwelle(y,x,3);}},
   {"ma_sschw1",1,4,[](float x,float y){return schwelle(x,y,1);}},{"ma_sschw2",1,4,[](float x,float y){return schwelle(x,y,2);}},{"ma_sschw3",1,4,[](float x,float y){return schwelle(x,y,4);}},
   {"ma_auf",4,3,auf_treppe},{"ma_pfeilab",4,1,[](float x,float y){return schild(x,y,true);}},{"ma_pfeilabz",4,1,[](float x,float y){return schild(x,y,true,true);}},{"ma_toru",4,2,[](float x,float y){return tuer(24-y,x,MONSTER,1);}},{"ma_storz",2,4,[](float x,float y){return tuer(24-x,y,MONSTER,1);}},{"ma_ab",4,1,ab_treppe},{"ma_abstufen",4,1,ab_stufen},{"ma_seitenrand",1,1,seitenrand},
   {"ma_riss",4,3,[](float x,float y){return riss(y,x,1);}},{"ma_sriss",3,4,[](float x,float y){return riss(x,y,1);}},{"ma_riss2",2,2,[](float x,float y){return riss(y+8,x+8,2);}},
   {"ma_putz",1,1,putz},{"ma_polster",2,2,polster},{"ma_kante",1,1,kante},{"ma_grubr",1,2,grubrahmen},{"ma_tiefe",2,2,tiefe},{"ma_dunkel",1,1,dunkel}};
  schreibe(B,arg[1]);}
