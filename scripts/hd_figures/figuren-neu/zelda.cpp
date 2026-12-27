// Zelda: Kopf und Kleid je von vorn, hinten und von der Seite (Blick nach links wie im Bogen), zweite Schrittphase der Seite
#include "kern.h"
enum{Z_NIX,Z_HAUT,Z_HAAR,Z_REIF,Z_STEIN,Z_KLEID,Z_BAHN,Z_MIEDER,Z_GOLD,Z_AERMEL,Z_HAND,Z_BODEN,Z_SAUM};
static const float PAL[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{3,4,.72f,1,.92f,1.12f,0},{3,4,.0f,.40f,.50f,1.0f,0},{1,4,.55f,.12f,.8f,1.05f,1},{7,6,.0f,.35f,.8f,1.2f,1},{6,1,.10f,.62f,.62f,1.02f,0},{1,6,.55f,.02f,.72f,1.0f,0},{2,1,.0f,.22f,.62f,1.08f,0},{3,4,.2f,.85f,.7f,1.25f,1},{1,6,.5f,.0f,.75f,1.0f,0},{3,4,.7f,1,.85f,1.1f,0},{5,5,0,0,1,1,0},{7,6,.1f,.5f,.7f,1.05f,0}};
static const Straehne PONY[]={ // Mittelscheitel, zu den Seiten gestrichen
 {{.1f,4.2f,3.3f},{1.7f,2.5f,4.8f},{3.7f,.0f,4.3f},.95f},{{.2f,4.4f,2.6f},{2.8f,2.7f,3.9f},{4.7f,-1.2f,3.2f},1.05f},{{.0f,4.1f,3.7f},{.9f,2.4f,5.0f},{2.3f,.9f,5.0f},.7f}};
static const Straehne LANG[]={{{4.6f,1.2f,2.3f},{5.7f,-2.6f,2.6f},{4.8f,-6.2f,3.2f},1.15f},{{5.0f,1.0f,.6f},{6.4f,-3.0f,.6f},{5.7f,-6.3f,.9f},1.35f},{{4.6f,.5f,-1.8f},{6.0f,-3.2f,-2.0f},{5.0f,-6.6f,-2.0f},1.6f},{{2.7f,0,-4.0f},{3.5f,-4.0f,-4.6f},{2.9f,-6.6f,-4.4f},1.8f},{{.6f,0,-4.6f},{.9f,-4,-5.3f},{.8f,-6.7f,-5.0f},1.8f}};
static Tr kopfZ(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-.9f,-.1f},{4.95f,4.8f,4.8f});sk=smin(sk,ell(p-V{0,-3.2f,.9f},{3.75f,2.65f,3.8f}),1.2f);sk=smin(sk,ell(p-V{0,-3.05f,4.85f},{.45f,.38f,.5f}),.5f);
  V e=ry(rz(s-V{4.6f,-1.2f,.9f},-.38f),.35f);e.z*=1.7f;float oh=kegel(e,{0,0,0},{3.6f,.4f,0},1.15f,.16f)*.62f;oh=std::max(oh,-ell(e-V{1.1f,.05f,1.05f},{1.6f,.65f,.7f}));sk=smin(sk,oh,.4f);u(t,sk,Z_HAUT);
  float h=ell(p-V{0,-.2f,-.5f},{5.5f,5.45f,5.3f});h=std::max(h,(p.z-1.7f)-std::max(0.f,p.y-1.0f)*2.f);
  float ri=.10f*sinf(atan2f(s.x,-p.z)*13+p.y*.35f);
  for(auto&a:PONY)h=smin(h,str(s,a),.12f);for(auto&a:LANG)h=smin(h,str(s,a)+ri*.6f,.35f);h+=.05f*sinf(p.x*4.2f+p.z*2.f)*ss(1,4,p.y);u(t,h,Z_HAAR);
  // Stirnreif: vorn in eine Spitze nach unten gezogen
  V b=p-V{0,2.55f,0};float w=fabsf(p.x),ab=p.z>0?1.35f*ss(2.6f,0,w):0;b.y+=ab-.25f-.12f*w*(p.z>0);u(t,std::max(std::min(h,sk)-.30f,fabsf(b.y)-.42f)*.8f,Z_REIF);
  float fl=1e9f;V k=s-V{1.45f,2.7f,5.25f};fl=kegel(k,{0,0,0},{.75f,1.35f,-.6f},.42f,.12f);fl=std::min(fl,kegel(p-V{0,2.0f,5.5f},{0,0,0},{0,1.7f,-.9f},.55f,.14f));u(t,fl,Z_REIF);
  u(t,ell(p-V{0,1.35f,5.7f},{.58f,.75f,.45f}),Z_STEIN);
  u(t,ell(s-V{5.3f,-3.3f,1.6f},{.36f,.55f,.36f}),Z_STEIN);
  return t;}
struct Pose{float yaw,schritt,arm;};
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p;float w=atan2f(o.x,o.z),y=o.y;
  // Rock: Glocke mit tiefen Falten, schwingt beim Gehen nach
  float sz=P.schritt*ss(5,0,y);V r=o;r.z-=sz;r.x-=(P.yaw==0||P.yaw>3?P.schritt*.5f*ss(5,0,y):0);float rs=sqrtf(r.x*r.x+r.z*r.z*1.12f),wf=atan2f(r.x,r.z);
  float R=mixf(5.75f,2.35f,powf(cl(y/5.8f,0,1),.72f))+.26f*sinf(wf*10)*ss(5.2f,1.2f,y);
  float ro=std::max((rs-R)*.72f,y-5.9f);ro=std::max(ro,.35f-y);
  float bus=smin(ell(o-V{0,7.2f,.1f},{2.75f,2.0f,2.15f}),kegel({o.x,o.y,o.z*1.15f},{0,5.6f,0},{0,7.4f,0},2.05f,2.5f)*.9f,.5f);
  u(t,bus,Z_MIEDER);u(t,ro,Z_KLEID);
  u(t,std::max(ro-.12f,y-.35f-.75f-.1f*sinf(wf*10)),Z_SAUM);
  // Vorderbahn mit Goldkante
  if(o.z>0){float br=.95f+.17f*(5.6f-y);u(t,std::max(ro-.24f,fabsf(r.x)-br),Z_BAHN);u(t,std::max(ro-.30f,fabsf(fabsf(r.x)-br)-.17f),Z_GOLD);}
  // Guertel in V-Form
  float gy=y-5.6f+(o.z>0?.8f*ss(2.2f,0,fabsf(o.x)):0);u(t,std::max(fabsf(sqrtf(o.x*o.x+o.z*o.z*1.15f)-2.35f)-.38f,fabsf(gy)-.36f)-.08f,Z_GOLD);u(t,ell(o-V{0,4.75f,2.75f},{.5f,.55f,.4f}),Z_STEIN);
  // Hals und Kragen
  u(t,kegel(o,{0,8.2f,0},{0,10.5f,.2f},1.15f,1.1f),Z_HAUT);u(t,std::max(ell(o-V{0,8.8f,.7f},{1.9f,.9f,1.9f}),-(o.z-.2f)),Z_HAUT);
  V s=o;s.x=fabsf(o.x);
  for(int sg=-1;sg<=1;sg+=2){float vor=sg*P.arm;V a{sg*2.9f,8.0f,0},el{sg*4.3f,5.9f,.2f+vor},ha{sg*3.7f,3.9f,1.9f+vor*1.6f};
    float pu=ell(o-V{sg*3.35f,7.9f,0},{1.6f,1.45f,1.55f})+.08f*sinf(atan2f(o.y-7.9f,o.z)*8);u(t,pu,Z_AERMEL);
    u(t,sqrtf(powf(len(V{o.x-sg*4.0f,(o.y-6.75f)*1.7f,o.z-.1f})-1.12f,2)*.5f)-.26f+std::max(0.f,fabsf(o.y-6.75f)-.4f),Z_GOLD);
    u(t,smin(kegel(o,a,el,.85f,.85f),kegel(o,el,ha,.88f,.72f),.3f),Z_AERMEL);V d=norm(ha-el);u(t,smin(ell(o-ha-d*.6f,{.85f,.85f,.85f}),kegel(o,ha+d*.5f,ha+d*1.5f+V{-sg*.3f,0,.2f},.55f,.35f),.3f),Z_HAND);}
  // Umhang hinten
  float um=std::max(std::max((rs-(R+.55f))*.72f,o.z+1.0f+.4f*fabsf(o.x)*0),y-6.2f);um=std::max(um,.9f-y);um=std::max(um,-(rs-(R-.1f))*.72f);
  float ob=std::max(ell(o-V{0,7.2f,-.2f},{3.0f,2.2f,2.55f}),o.z+.9f);u(t,smin(um,ob,.8f),Z_SAUM);
  u(t,ell(o-V{0,.1f,0},{6.0f,.5f,4.6f}),Z_BODEN);
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){
    if(q.m==Z_HAUT&&ges)gesicht(q,p,mixf(.9f,1.08f,k),7,0,3,true);
    if(q.m==Z_HAAR){float st=.5f+.5f*sinf(atan2f(p.x,-p.z)*22+p.y*.8f+2*sinf(p.y*.5f)),gl=ss(.72f,1,1-fabsf(n.y-.5f)*1.5f);ueber(q,3,4,cl(-.02f+.30f*k+.34f*(st-.5f)+.55f*gl*k,0,1),mixf(.50f,1.0f,k)+.16f*gl,.8f);}
    if((q.m==Z_KLEID||q.m==Z_BAHN)&&!ges){ // Stickerei ueber dem Saum
      float w=atan2f(p.x,p.z),y=p.y;float m=ss(.16f,.06f,fabsf(y-1.75f-.28f*sinf(w*14)))*.7f;if(q.m==Z_BAHN)m=std::max(ei(p.x,y,0,2.7f,.62f,.35f),std::max(ei(p.x,y,.5f,2.15f,.3f,.3f),std::max(ei(p.x,y,-.5f,2.15f,.3f,.3f),ei(p.x,y,0,3.25f,.3f,.3f))));ueber(q,7,6,.2f,mixf(.7f,1.05f,k),m*.85f);}};
  auto K=[&](const char*n,float yaw,float ox,float oy){F.teile.push_back({n,[=](V p){Tr t=kopfZ(rx(ry(p*(1/.94f),-yaw),.05f));t.d*=.94f;return t;},[=](V p){return rx(ry(p*(1/.94f),-yaw),.05f);},ox,oy,1});};
  auto B=[&](const char*n,Pose P){F.teile.push_back({n,[=](V p){return leib(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},0,-5.4f,0});};
  const float Q=-1.05f;K("K0",0,0,-.35f);K("K1",3.1416f,0,-.35f);K("K2",Q,.3f,-.35f);B("B0",{0,.35f,.3f});B("B1",{3.1416f,.35f,.3f});B("B2",{Q,.5f,.9f});B("B3",{Q,-.4f,-.9f});alle(F,v[1]);}
