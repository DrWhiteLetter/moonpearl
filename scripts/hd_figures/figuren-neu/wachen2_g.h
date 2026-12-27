// Gemeinsame Bauteile der zweiten Wachengruppe. Rumpf, Stoffe und Helm kommen aus wache.cpp, damit alles zur selben Truppe gehoert.
#pragma once
#pragma clang diagnostic ignored "-Wreturn-type"
#define main wache_main
#include "wache.cpp"
#undef main
enum{X_BUSCH=15,X_FELL,X_BAUCH,X_NASE,X_ZAHN,X_HUF,X_STAHL,X_STIEL,X_GOLDHELL,X_SCHILD,X_SCHLITZ,X_BLATT,X_BLATT2,X_HOLZ,X_SEHNE,X_NOPPE};
static const float PAL_R5[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const float PAL_R6[16][3]={{0},{255,255,255},{222,180,98},{180,41,0},{246,139,74},{41,41,41},{164,164,172},{106,106,115}};
static const float PAL_R1[16][3]={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}};
static std::vector<Stoff> stoffe(){std::vector<Stoff>s(ST,ST+15);
  Stoff z[]={{3,4,.0f,.85f,.55f,1.12f,.35f},   // Helmbusch
    {3,4,.05f,.55f,.50f,1.05f,0},{3,4,.5f,1,.72f,1.08f,0},{4,1,.0f,.18f,.80f,1.08f,.5f}, // Fell, Bauch, Ruesselscheibe
    {4,1,.6f,1,.75f,1.05f,.8f},{3,5,.75f,.35f,.55f,1.0f,.5f},                            // Zahn, Huf
    {6,1,.35f,1,.70f,1.05f,1},{2,6,.0f,.15f,.45f,1.0f,.6f},{2,1,.0f,.35f,.60f,1.08f,1}, // Klinge, Schaft, helles Gold
    {3,2,.0f,.65f,.60f,1.05f,.5f},{5,5,0,0,.6f,.8f,0},                                  // Rundschild, Sehschlitz
    {3,4,.0f,.85f,.45f,1.08f,0},{3,4,.0f,.25f,.35f,.95f,0},{3,2,.15f,.95f,.6f,1.05f,.4f},{1,6,.1f,0,.9f,1.05f,0},{2,1,.0f,.5f,.6f,1.05f,1}};
  for(auto&x:z)s.push_back(x);return s;}
static inline V schirm(V p){float c=cosf(KAM),s=sinf(KAM);return{p.x,p.y*c-p.z*s,p.y*s+p.z*c};} // Koordinaten in der Bildebene (fuer flache Waffen)
static inline float kiste(V p,V h,float r){V q{fabsf(p.x)-h.x+r,fabsf(p.y)-h.y+r,fabsf(p.z)-h.z+r};return len({std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)})+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static inline float ring(V p,float R,float r){float a=sqrtf(p.x*p.x+p.y*p.y)-R;return sqrtf(a*a+p.z*p.z)-r;}
// Arm: Hand, Ellenbogenrichtung, stumpf = Hand liegt in eigener Kachel 070.15.2
struct Arm{V h{0,0,0},pol{0,0,0};bool stumpf=false;};
struct Haltung{float yaw;Arm l,r;V fl,fr;std::function<void(Tr&,V)>zus;bool gold=false;};
// Rumpf und Beine deckungsgleich mit leib() aus wache.cpp: Arme dort weit nach unten legen geht nicht, daher hier eigene Fassung
static Tr leib2(V o,const Haltung&P){Tr t{1e9f,0};float y=o.y;
  float w=atan2f(o.x,o.z),R=mixf(4.7f,3.5f,cl((y-2.2f)/2.8f,0,1))+.2f*sinf(w*10)*ss(5,2.6f,y);float rs=sqrtf(o.x*o.x+o.z*o.z*1.3f);float ro=std::max(std::max((rs-R)*.75f,y-5.6f),2.0f+.25f*sinf(w*5)-y);ro=std::max(ro,-std::max((rs-R+.7f)*.75f,y-3.6f));u(t,ro,W_ROCK);u(t,std::max(ro-.18f,y-2.65f-.25f*sinf(w*5)),W_GOLD);
  float ke=std::max((rs-3.75f)*.75f,fabsf(y-5.3f)-1.0f);u(t,ke-.1f,W_KETTE);
  float br=ell(o-V{0,8.0f,0},{4.35f,3.2f,3.25f});br=smin(br,ell(o-V{0,7.7f,1.9f},{1.5f,2.6f,1.9f}),1.4f);br=std::max(br,5.6f-y);u(t,br,W_PANZER);
  u(t,std::max(br-.22f,fabsf(y-6.0f)-.34f),W_RAND);
  u(t,std::max(br-.2f,std::max(fabsf(fabsf(o.x)-(y-5.6f)*.62f)-.27f,o.z<0?1.f:-1.f)),W_GOLD);
  u(t,std::max(fabsf(sqrtf(o.x*o.x+o.z*o.z*1.3f)-3.7f)-.45f,fabsf(y-5.0f)-.55f)-.08f,W_LEDER);u(t,std::max(std::max(fabsf(o.x)-.95f,fabsf(y-5.0f)-.75f),fabsf(o.z-3.45f)-.4f)-.15f,W_GOLD);
  if(o.z>0)u(t,std::max(std::max((rs-R-.25f)*.75f,fabsf(o.x)-1.15f),std::max(y-4.6f,1.55f+fabsf(o.x)*.45f-y)),W_PLATTE);
  u(t,kegel(o,{0,10.2f,0},{0,12,.2f},2.2f,2.0f),W_NACHT);
  for(int g=-1;g<=1;g+=2){const Arm&A=g<0?P.l:P.r;V a{g*4.4f,9.5f,0},ha=A.h;V pol=len(A.pol)>0?A.pol:V{g*1.f,-.25f,-.35f};V el=knick(a,ha,3.5f,3.5f,pol);
    float s1=ell(o-V{g*4.75f,9.7f,0},{2.35f,1.95f,2.3f});s1=std::max(s1,8.9f-y);u(t,s1,P.gold?(int)W_PANZER:(int)W_PLATTE);u(t,std::max(s1-.2f,y-9.3f),P.gold?(int)X_GOLDHELL:(int)W_RAND);float s2=ell(o-V{g*5.05f,8.9f,0},{2.05f,1.6f,2.0f});s2=std::max(s2,8.0f-y);u(t,s2,W_PANZER);
    u(t,kegel(o,a,el,1.25f,1.2f),W_ARM);V d=norm(ha-el);float L=len(ha-el);
    if(A.stumpf){u(t,kegel(o,el,ha,1.25f,1.05f),W_ARM);continue;}
    u(t,kegel(o,el+d*(L*.05f),ha,1.25f,1.05f),W_ARM);
    float sn=kegel(o,el+d*(L*.35f),ha,1.52f,1.25f);u(t,sn,W_LEDER);float al=dot(o-el,d);for(float q:{.38f,.88f})u(t,std::max(sn-.17f,fabsf(al-L*q)-.22f),P.gold?(int)X_GOLDHELL:(int)W_GOLD);
    V hc=ha+d*.95f;V q=norm(cross(d,V{0,0,1}));u(t,smin(ell(o-hc,{1.3f,1.3f,1.3f}),kegel(o,hc,hc+q*(-g*1.05f)+d*.3f+V{0,0,.3f},.55f,.45f),.3f),W_HAND);}
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;V hu{g*1.7f,3.2f,0};u(t,kegel(o,hu,f+V{0,1.6f,-.3f},1.35f,1.2f),W_KETTE);V b=ry(o-f,-g*.2f);float bo=smin(kegel(b,{0,2.2f,-.4f},{0,1,-.3f},1.55f,1.45f),ell(b-V{0,.95f,.9f},{1.55f,1.2f,2.35f}),.6f);bo=std::max(bo,-b.y);u(t,bo,W_SCHUH);u(t,std::max(bo-.18f,fabsf(b.y-2.55f)-.35f),W_GOLD);}
  if(P.zus)P.zus(t,o);
  return t;}
static void dekoW(Probe&q,V p,int ges,float k){
  if(q.m==W_KETTE){float m=sinf(p.x*7+p.z*7)*sinf(p.y*8);ueber(q,6,6,0,mixf(.5f,1,k),.4f*ss(.2f,.8f,m));ueber(q,5,5,0,1,.35f*ss(-.2f,-.8f,m));}
  if(q.m==W_HORN)ueber(q,3,4,.3f,.8f,.35f*ss(.5f,.9f,sinf(p.y*6)));
  if(q.m==W_PLATTE&&!ges&&fabsf(p.x)<1.2f&&p.y<4.6f)ueber(q,7,5,.2f,.9f,std::max(ei(p.x,p.y,0,3.3f,.5f,.7f),ei(p.x,p.y,0,3.4f,.85f,.24f)));}
static void kopfDazu(Figur&F,const char*n,std::function<Tr(V)>f,float yaw,float ox,float sc=.93f,float oy=-.35f){F.teile.push_back({n,[=](V p){Tr t=f(ry(p*(1/sc),-yaw));t.d*=sc;return t;},[=](V p){return ry(p*(1/sc),-yaw);},ox,oy,1});}
static void rumpf(Figur&F,std::string n,Haltung P,float ox,int bw=16){F.teile.push_back({n,[=](V p){return leib2(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},ox,-6.4f,0,bw,16});}
static void flach(Figur&F,std::string n,std::function<Tr(V)>f,int bw,int bh){F.teile.push_back({n,[=](V p){return f(schirm(p));},[](V p){return schirm(p);},0,0,2,bw,bh});}
static const float QS=-1.1f,HI=3.1416f;
