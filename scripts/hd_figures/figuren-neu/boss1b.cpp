// Helmasaurus-Koenig (Boegen 058, 062) als ein grosses Relief im Schirmraum. Mitte x=0, y=0 oben am Panzer, nach unten negativ. Einheit SNES-Punkt.
#include "boss1_kern.h"
enum{H_NIX,H_PANZER,H_PLATTE,H_GRAT,H_DORN,H_HAUT,H_DUNKEL,H_AUGE,H_JUWEL,H_KRALLE,H_ZAHN,H_ZUNGE,H_BAUCH,H_GLUT,H_BEIN,H_KNIE,H_LIPPE,H_RING};
static const float PAL5[16][3]={{0},{255,255,255},{164,0,41},{0,213,24},{255,197,65},{41,41,41},{238,139,32},{213,57,41}};
static const Stoff ST5[]={{5,5,0,0,1,1,0},{2,7,.0f,.95f,.45f,1.05f,.5f},{7,6,.0f,.95f,.55f,1.08f,.6f},{6,4,.1f,1.f,.7f,1.12f,1.f},{7,4,.0f,1.f,.55f,1.12f,.9f},{2,7,.05f,.9f,.5f,1.0f,.4f},{5,2,.0f,.25f,.6f,1.f,0},{4,1,.0f,.6f,.8f,1.2f,1},{3,1,.0f,.45f,.45f,1.15f,1},{3,1,.0f,1.f,.45f,1.0f,1},{4,1,.35f,1.f,.7f,1.0f,.6f},{2,7,.3f,1.f,.7f,1.2f,.8f},{2,7,0,.4f,.4f,.9f,0},{6,4,.2f,1.f,1.0f,1.3f,1},{7,6,.0f,.55f,.48f,1.05f,.6f},{6,4,.0f,.9f,.6f,1.1f,.8f},{7,6,.2f,1.f,.7f,1.1f,.6f},{2,7,.0f,.75f,.38f,.98f,.7f}};
static V sp(V p){p.x=fabsf(p.x);return p;}
static float dorn(V p,V a,V b,float r){V m=a+(b-a)*.45f;return smin(kegel(p,a,m,r,r*.82f),kegel(p,m,b,r*.82f,.25f),.6f);}
struct Dn{V a,b;float r;};
static const Dn DORNE[]={{{15,-7,2},{19,-1.8f,2},2.2f},{{20,-12.2f,3},{28.8f,-10.6f,3},2.35f},{{22.0f,-18,3.5f},{30.6f,-17.2f,3.5f},3.0f},{{21,-24.5f,5},{30.9f,-22.8f,6},4.0f},{{20,-31,3},{28.6f,-30.6f,3},3.0f},{{19.5f,-36,2},{28.6f,-40.6f,2},3.0f}};
static Tr koerper(V p){Tr t{1e9f,0};V s=sp(p);float y=p.y;
  for(auto&d:DORNE)u(t,dorn(s,d.a,d.b,d.r)*.9f,H_DORN);
  // Panzer: Grundschale mit dachziegelartig liegenden Plattenreihen
  float sch=ell(p-V{0,-21,0},{23.2f,19.5f,9});u(t,sch,H_PANZER);
  for(int i=0;i<5;i++){float y0=-6.5f-i*6.4f,b=(i==0?11.f:i==1?15.5f:i==2?17.5f:i==3?17.f:14.f);
    V q=s-V{0,y0-.0f,5.5f+.8f*(i<3?i:4-i)};q.y+=.42f*q.x-.012f*q.x*q.x;float pl=ell(rx(q,-.33f),{b,4.9f,3.6f});pl=std::max(pl,-(fabsf(s.x-(b*.52f))-.0f)*.0f-9);u(t,pl*.8f,H_PLATTE);
    u(t,dorn(rx(s-V{b*.62f,y0-.25f*b,8.0f},0),{0,0,0},{1.6f,1.0f,3.2f},1.5f)*.9f,H_GRAT);}
  // Rueckengrat aus Hornschilden, zum Kopf hin groesser
  for(int i=0;i<6;i++){float y0=-4.5f-i*5.4f,g=.8f+.09f*i;V q=p-V{0,y0,9.0f+.45f*i};float hs=ell(rx(q,-.35f),{2.5f*g,3.5f*g,1.9f});u(t,hs*.9f,H_GRAT);}
  // Halskrause und Schaedel
  float ko=ell(p-V{0,-49,1},{16.6f,12.5f,9});ko=smin(ko,ell(p-V{0,-58.5f,3},{10.0f,9.0f,7.0f}),4);ko=smin(ko,ell(s-V{13.6f,-47.f,4},{5.2f,4.6f,5}),2);
  ko=smin(ko,kegel(s,{12.5f,-44.f,9},{4.f,-49.5f,10},1.5f,1.1f),1.1f); // Brauenwulst
  ko=smin(ko,ell(s-V{3.6f,-61.f,9.2f},{2.3f,1.8f,1.6f}),1.f);          // Nasenhoecker
  ko=std::max(ko,-ell(s-V{12.2f,-48.9f,9.2f},{3.6f,2.5f,2.7f}));        // Augenhoehle
  u(t,ko*.9f,H_HAUT);u(t,ell(s-V{12.0f,-48.9f,7.0f},{3.1f,2.2f,2.4f}),H_AUGE);
  u(t,ell(s-V{3.6f,-61.4f,10.6f},{.95f,.65f,.6f}),H_DUNKEL);
  V m=p-V{0,-64.6f+.016f*p.x*p.x,9.0f};float mu=std::max(std::max(ko-.5f,fabsf(m.y)-.95f),fabsf(p.x)-8.6f);u(t,mu,H_DUNKEL);
  for(float x:{1.3f,3.9f,6.4f}){float yy=-64.0f+.016f*x*x;u(t,kegel(s,{x,yy,9.0f-.09f*x*x},{x,yy-2.3f,9.6f-.09f*x*x},.85f,.12f),H_ZAHN);}
  // Hoerner hinten am Schaedel
  for(int i=0;i<2;i++)u(t,dorn(s,{9.f+i*5.f,-41.5f,8},{11.f+i*6.f,-36.5f+i*-1.f,12},1.9f)*.9f,H_DORN);
  // Stirnjuwel in Fassung
  V j=p-V{0,-48,11.5f};float r=sqrtf(j.x*j.x*1.25f+j.y*j.y);u(t,ell(j,{5.1f,6.1f,2.0f}),H_GRAT);u(t,ell(j-V{0,0,.9f},{4.0f,5.0f,2.6f}),H_JUWEL);(void)r;(void)y;
  return t;}
static Tr glied(V p){Tr t{1e9f,0};V s=sp(p);
  float r=ell(p,{7.0f,7.0f,4.6f});u(t,r,H_PANZER);
  float ri=sqrtf(powf(sqrtf(p.x*p.x+p.y*p.y)-5.6f,2)+powf(p.z-2.4f,2))-1.25f;u(t,ri,H_RING);
  u(t,ell(p-V{0,0,3.2f},{3.7f,3.7f,2.8f}),H_KNIE);
  for(int i=0;i<8;i++){float a=i*.7854f+.3927f;V e{cosf(a),sinf(a),0};u(t,kegel(p,e*5.6f+V{0,0,3},e*7.1f+V{0,0,3.2f},1.0f,.3f),H_DORN);}(void)s;
  return t;}
static Tr keule(V p){Tr t{1e9f,0};u(t,ell(p,{5.6f,5.6f,5}),H_PANZER);
  for(int i=0;i<4;i++){float a=i*1.5708f+.7854f;V e{cosf(a),sinf(a),0};u(t,dorn(p,e*3.5f+V{0,0,2},e*9.9f+V{0,0,2},2.3f)*.9f,H_DORN);}
  for(int i=0;i<4;i++){float a=i*1.5708f;V e{cosf(a),sinf(a),0};u(t,dorn(p,e*3.5f+V{0,0,2.5f},e*7.2f+V{0,0,3},2.0f)*.9f,H_PLATTE);}
  u(t,ell(p-V{0,0,4},{3.3f,3.3f,3}),H_GLUT);return t;}
static void kralle(Tr&t,V p,V a,V m,V b,float r){u(t,smin(kegel(p,a,m,r,r*.85f),kegel(p,m,b,r*.85f,.15f),.4f),H_KRALLE);}
// Beine links: Bild 16x32, Ursprung Bildmitte
static Tr vorn(V p){Tr t{1e9f,0};
  float b=ell(p-V{2.4f,10.5f,-1},{6.0f,5.0f,4});b=smin(b,kegel(p,{1.6f,9,0},{-1.6f,2.0f,1},4.3f,3.2f),1.8f);b=smin(b,kegel(p,{-1.6f,2.0f,1},{2.0f,-4.0f,2},3.1f,3.5f),1.5f);b=smin(b,ell(p-V{.6f,-6.0f,3},{5.4f,3.2f,3.4f}),1.5f);
  for(float x:{-3.6f,.2f,4.0f})b=smin(b,ell(p-V{x,-7.4f,4.6f},{1.9f,2.1f,1.9f}),.6f);
  u(t,b,H_BEIN);u(t,dorn(p,{-2.0f,11.5f,2},{-5.8f,13.9f,3},2.5f)*.9f,H_KNIE);u(t,ell(p-V{-3.4f,1.8f,2.6f},{1.9f,2.6f,1.9f}),H_KNIE);
  kralle(t,p,{-3.8f,-8.4f,5.5f},{-5.6f,-10.4f,6},{-6.6f,-14.2f,5},1.35f);kralle(t,p,{.2f,-8.8f,5.8f},{-.7f,-11.4f,6.6f},{-1.6f,-14.9f,5.2f},1.4f);kralle(t,p,{4.1f,-8.4f,5.5f},{4.6f,-11.2f,6.2f},{4.2f,-14.9f,5},1.4f);
  return t;}
static Tr hinten(V p){Tr t{1e9f,0}; // nur unterhalb y=+8 sichtbar
  float b=ell(p-V{4.0f,2.6f,-1},{6.6f,4.1f,4});b=smin(b,kegel(p,{0,2,0},{1.2f,-3.4f,1.5f},3.6f,3.2f),1.6f);b=smin(b,ell(p-V{1.4f,-5.8f,2.4f},{5.0f,3.0f,3.2f}),1.4f);for(float x:{-2.4f,1.4f,5.0f})b=smin(b,ell(p-V{x,-7.4f,4.0f},{1.8f,1.9f,1.8f}),.6f);
  u(t,b,H_BEIN);u(t,dorn(p,{-.4f,3.0f,2.4f},{-4.6f,4.8f,3.4f},2.3f)*.9f,H_KNIE);
  kralle(t,p,{-2.6f,-8.4f,5},{-4.4f,-10.2f,5.6f},{-6.0f,-13.4f,4.6f},1.3f);kralle(t,p,{1.3f,-8.8f,5.2f},{.5f,-11.2f,6},{-.6f,-14.5f,4.8f},1.35f);kralle(t,p,{5.0f,-8.4f,5},{5.4f,-11.0f,5.6f},{4.8f,-14.5f,4.6f},1.35f);
  return t;}
// Offenes Maul unter der Maske (16x16)
static Tr maul(V p){Tr t{1e9f,0};V s=sp(p);
  float k=std::max(ell(p-V{0,2.4f,0},{7.0f,8.2f,5}),p.y-7.4f);float in=ell(p-V{0,3.2f,4},{5.3f,6.2f,5.5f});u(t,std::max(k,-in),H_LIPPE);u(t,std::max(ell(p-V{0,3,-2.5f},{6.2f,6.8f,3}),p.y-7.4f),H_DUNKEL);
  u(t,ell(p-V{0,1.0f,1.2f},{3.6f,3.6f,1.8f}),H_ZUNGE);
  u(t,kegel(s,{4.7f,-.2f,3.4f},{4.3f,4.0f,4.4f},1.1f,.15f),H_ZAHN);for(float x:{1.1f,3.0f})u(t,kegel(s,{x,-2.9f+.12f*x*x,3.6f},{x*.95f,-.7f+.12f*x*x,4.2f},.8f,.12f),H_ZAHN);
  return t;}
// ---- Maske ----
enum{M2_NIX,M2_STAHL,M2_GRAT,M2_RAND,M2_LOCH,M2_NIET};
static const float PAL6[16][3]={{0},{255,255,255},{74,74,180},{222,90,32},{255,172,65},{41,41,41},{172,172,255},{123,115,238}};
static const Stoff ST6[]={{5,5,0,0,1,1,0},{2,7,.0f,1.f,.55f,1.12f,1.f},{6,1,.0f,.9f,.62f,1.05f,1.f},{7,6,.0f,1.f,.6f,1.1f,1.f},{5,2,0,.15f,.6f,.9f,0},{6,1,.2f,1.f,.7f,1.1f,1}};
static float loch(V s){V q=rz(s-V{7.0f,-29.0f,0},.52f);return sqrtf(q.x*q.x/(2.9f*2.9f)+q.y*q.y/(4.4f*4.4f))*2.9f-2.9f;}
static Tr maske(V p){Tr t{1e9f,0};p.x*=1+.17f*ss(-20,-33,p.y);V s=sp(p); // y=0 Maskenoberkante, bis -40
  float a=ell(p-V{0,-18.5f,0},{23.2f,20.6f,12.5f});
  // obere Kante: seitlich hoch zu den Hornspitzen, Mitte Hornspitze der Nase
  float ob=-15.2f+.012f*(s.x-10)*(s.x-10)*(s.x<10?1:0)+(s.x>14?powf((s.x-14)/8.4f,3)*13.0f:0)+(s.x<8?11.5f*powf(1-s.x/8.f,2.0f):0);
  float ma=smin(a,99,1);ma=std::max(ma,(p.y-ob)*.62f)-.25f;ma=std::max(ma,-ell(p-V{0,-10,-4},{19,19,8}));
  float ho=smin(kegel(s,{21.0f,-14,1.5f},{21.3f,-7,2.5f},2.2f,1.7f),kegel(s,{21.3f,-7,2.5f},{20.6f,-1.0f,3},1.7f,.4f),.8f);ma=smin(ma,ho,1.8f);
  float pl=smin(ma,ell(rz(s-V{14.0f,-20.5f,9.4f},.62f),{2.6f,6.6f,1.6f}),2.4f); // gewoelbte Wange
  float l=loch(s);pl=std::max(pl,-std::max(l,4.f-p.z));u(t,pl*.8f,M2_STAHL);
  u(t,std::max(fabsf(l-.45f)-.55f,fabsf(p.z-sqrtf(std::max(0.f,1-powf(s.x/23.2f,2)-powf((p.y+18.5f)/20.6f,2)))*12.5f)-.7f)*.7f,M2_RAND);
  u(t,std::max(l-.5f,fabsf(p.z-5)-1),M2_LOCH);
  float rz_=sqrtf(std::max(0.f,1-powf((p.y+18.5f)/20.6f,2)))*12.5f; // Mittelgrat
  float br=mixf(1.1f,2.7f,cl((-1.0f-p.y)/9.f,0,1))*mixf(1,.72f,cl((-14-p.y)/22.f,0,1));float gr=ell(V{p.x,0,p.z-std::max(rz_,3.5f)},{br,1,1.9f});gr=std::max(gr,std::max(p.y+1.2f,-37.6f-p.y));u(t,gr*.7f,M2_GRAT);
  for(auto n:{V{18.6f,-18.f,0},V{15.6f,-26.5f,0},V{10.8f,-34.f,0}}){float z=sqrtf(std::max(0.f,1-powf(n.x/23.2f,2)-powf((n.y+18.5f)/20.6f,2)))*12.5f;u(t,len(s-V{n.x,n.y,z})-.85f,M2_NIET);}
  return t;}
// Maskensplitter: gewoelbtes, kantig gebrochenes Blech
static float splitter(V p,V m,float r,float w,int n){V q=rz(p-m,w);float d=-9;for(int i=0;i<n;i++){float a=i*6.2832f/n+.5f*sinf(i*2.7f+w*3);d=std::max(d,q.x*cosf(a)+q.y*sinf(a)-r*(.8f+.3f*sinf(i*5.1f+w)));}return std::max(d,fabsf(q.z+q.x*q.x*.05f)-.7f)-.25f;}
static Tr spl(V p,int g){Tr t{1e9f,0};auto S=[&](float x,float y,float r,float w,int n){u(t,splitter(p,{x,y,0},r,w,n)*.8f,M2_STAHL);};
  if(g==1){S(-4.6f,4.0f,1.1f,.3f,4);S(2.2f,.9f,2.3f,1.2f,5);S(-3.8f,-4.2f,1.4f,2.1f,4);}else if(g==2)S(.2f,.6f,4.6f,.4f,6);else{S(-3.4f,3.0f,2.9f,.9f,5);S(4.4f,2.6f,2.4f,2.f,5);S(1.4f,-4.9f,1.6f,.2f,5);}return t;}
static float hz(float x,float y){float n=sinf(x*12.99f+y*78.23f)*43758.5f;return n-floorf(n);}
int main(int c,char**v){Figur F;F.pal=PAL5;F.st=ST5;licht({-.12f,.85f,1.0f});
  F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==H_PLATTE&&g==1){ueber(q,2,7,.45f,mixf(.55f,1.05f,k),.75f*ss(9,17.5f,fabsf(p.x)));ueber(q,4,6,.15f,mixf(.75f,1.1f,k),.75f*ss(8,2,fabsf(p.x)));float w=ss(.35f,.95f,sinf(fabsf(p.x)*1.9f+p.y*.3f));ueber(q,2,7,.25f,mixf(.6f,1.f,k),.40f*w);}
    if(q.m==H_DORN){float w=fabsf(p.x)+p.y*.3f;ueber(q,2,7,.5f,mixf(.55f,1.f,k),.38f*ss(.55f,.95f,sinf(w*3.2f)));}
    if(q.m==H_PANZER&&g==1){float X=p.x/3.2f,Y=p.y/2.8f+.5f*(int(floorf(p.x/3.2f+100))&1);float fx=X-floorf(X)-.5f,fy=Y-floorf(Y)-.5f,d=std::max(fabsf(fx)*1.0f,fabsf(fy)*.9f+fabsf(fx)*.35f);ueber(q,5,2,.55f,.75f,.55f*ss(.40f,.49f,d));ueber(q,7,6,.45f,mixf(.7f,1.1f,k),.4f*ei(fx,fy,-.05f,.12f,.24f,.2f,.1f));}
    if((q.m==H_HAUT&&g==1)||q.m==H_BEIN){ // Schuppen
      float a=p.x*1.05f+(int(floorf(p.y*1.25f))&1)*1.5f,b=p.y*1.25f;float fx=a/3.f-floorf(a/3.f)-.5f,fy=b-floorf(b);float r=sqrtf(fx*fx*3.2f+(1-fy)*(1-fy)*.9f);ueber(q,5,2,.4f,.8f,.5f*ss(.78f,.95f,r));ueber(q,7,6,.6f,mixf(.7f,1.1f,k),.35f*ss(.45f,.1f,r));}
    if(q.m==H_AUGE){float x=fabsf(p.x)-11.7f,y=p.y+49.2f;ueber(q,3,1,.05f,1.0f,ei(x,y,0,0,1.75f,1.9f));ueber(q,5,5,0,.8f,ei(x,y,0,0,.55f,1.8f));ueber(q,1,1,0,1,ei(x,y,-.7f,.8f,.5f,.45f));}
    if(q.m==H_JUWEL){float x=p.x,y=p.y+48;float w=fabsf(sinf(atan2f(y,x)*3)),r=sqrtf(x*x*1.4f+y*y);ueber(q,3,1,.55f,1.1f,.6f*ss(.25f,.05f,w)*ss(1.8f,2.4f,r));ueber(q,3,1,.35f,1.15f,ss(2.3f,1.9f,r)*.8f);ueber(q,1,1,0,1,ei(x,y,-1.3f,2.0f,1.0f,.8f));}
    if(q.m==H_GLUT){float r=sqrtf(p.x*p.x+p.y*p.y);ueber(q,4,1,cl(1.3f-r*.5f,0,1),1.1f,ss(3.2f,1.2f,r));}
    if(q.m==H_ZUNGE)ueber(q,2,5,.3f,.8f,.6f*ss(.35f,.1f,fabsf(p.x))*ss(2.5f,1.5f,p.y+0));};
  auto T=[&](Figur&G,const char*n,Tr(*f)(V),float ox,float oy,int w,int h,int g){G.teile.push_back({n,[=](V p){return f(schirm(p));},[=](V p){return schirm(p);},ox,oy,g,w,h});};
  // Bild K: x -32..32, y 0..-80
  T(F,"K",koerper,0,40,64,80,1);T(F,"G",glied,0,0,16,16,0);T(F,"E",keule,0,0,16,16,0);T(F,"BV",vorn,0,0,16,32,0);T(F,"BH",hinten,0,0,16,32,0);T(F,"MA",maul,0,0,16,16,0);alle(F,v[1]);
  Figur M;M.pal=PAL6;M.st=ST6;M.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==M2_STAHL){float x=fabsf(p.x),y=p.y;
      // gravierte Linien entlang der Wange
      float l1=y+13.6f+.0f*x-.055f*(x-9)*(x-9)*0;float d=fabsf(sqrtf(x*x*1.0f+(y+6)*(y+6)*1.25f)-19.8f);ueber(q,2,5,.45f,.75f,.75f*ss(.45f,.2f,d)*ss(4.2f,5.2f,x));ueber(q,6,1,.3f,1.f,.55f*ss(.45f,.2f,fabsf(d-.75f))*ss(4.2f,5.2f,x)*(sqrtf(x*x+(y+6)*(y+6)*1.25f)>19.8f));(void)l1;
      ueber(q,6,1,.6f,1.05f,.75f*ei(rz({x-13.2f,y+19.6f,0},.62f).x,rz({x-13.2f,y+19.6f,0},.62f).y,0,0,1.0f,4.6f,.5f));}
    if(q.m==M2_GRAT)ueber(q,7,6,.2f,.8f,.7f*ss(.75f,.95f,sinf(p.y*1.25f))*ss(-10,-13,p.y));};
  T(M,"M",maske,0,24,48,48,0);for(int i=1;i<4;i++)M.teile.push_back({std::string("S")+char('0'+i),[=](V w){return spl(schirm(w),i);},[](V){return V{99,99,0};},0,0,0,16,16});alle(M,v[1]);
  // Augen in vier Helligkeiten: 8x8, linkes Auge, schraeg
  static int stufe;static const Stoff SA[]={{5,5,0,0,1,1,0},{2,7,.0f,.2f,.8f,1.2f,1},{2,7,.4f,1,.9f,1.2f,1},{6,4,.0f,.6f,1.f,1.25f,1},{7,6,0,.6f,1,1.2f,1},{5,5,0,0,1,1,0}};(void)stufe;
  Figur A;A.pal=PAL5;A.st=SA;A.deko=[](Probe&q,V p,V n,int g,float k,float sp){V r=rz(p,-.52f);if(q.m==5)return;float f[]={.0f,.5f,1.f,.7f};float gl=f[g];ueber(q,6,4,.4f+.5f*gl,1.2f,gl*ei(r.x,r.y,0,-.2f,1.5f,2.6f,.7f));ueber(q,5,5,0,.8f,ei(r.x,r.y,0,-.1f,.42f,2.3f));ueber(q,1,1,0,1,ei(r.x,r.y,-.55f,1.1f,.5f,.55f)*(.4f+.6f*gl));};
  for(int i=0;i<4;i++){int m=i==0?1:i==1?2:i==2?3:4;A.teile.push_back({std::string("A")+char('0'+i),[=](V w){V p=rz(schirm(w),-.52f);Tr t{1e9f,0};u(t,ell(p,{1.9f,3.0f,1.5f}),m);u(t,ell(p-V{0,0,-2.4f},{2.4f,3.4f,1.f}),5);return t;},[](V w){return schirm(w);},0,0,i,8,8});}
  alle(A,v[1]);(void)hz;}
