// Bogen 072: Buschbogenschuetze (Rumpf beim Spannen), Bogen, Busch, Barriereschild; aus Bogen 070 Morgenstern, Kette, Busch
#include "wachen2_g.h"
#include <mutex>
// Bogen: Bauch nach unten, y=3.5 Sehne
static Tr bogen(V p,bool gesp){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);V a,b,c,e;
  if(!gesp){a={0,-1.5f,0};b={2.9f,-.75f,0};c={5.7f,1.6f,0};e={7.1f,3.3f,0};}else{a={0,-3.0f,0};b={2.6f,-2.0f,0};c={5.2f,.6f,0};e={6.4f,3.0f,0};}
  u(t,smin(smin(kegel(s,a,b,.95f,.85f),kegel(s,b,c,.85f,.62f),.3f),kegel(s,c,e,.62f,.36f),.3f),X_HOLZ);u(t,kegel(s,a-V{.5f,0,0},a+(b-a)*.42f,1.12f,1.05f),W_LEDER);u(t,ell(s-c,{.8f,.8f,.8f}),X_STAHL);
  V h=gesp?V{0,6.2f,.2f}:V{0,3.45f,.2f};u(t,kegel(s,e+V{0,.1f,.2f},h,.20f,.20f),X_SEHNE);return t;}
static float blatt(V p,V m,float w,float l,float b){V q=rz(p-m,-w);q.x-=l*.55f;float x=q.x/l;float br=b*(1-x*x)*(1.f-.25f*x);float d=std::max(fabsf(q.y)-br,fabsf(q.z+.35f*x*x-.12f*fabsf(q.y))-.34f);return std::max(d,fabsf(q.x)-l)*.62f;}
struct Bl{float x,y,w,l,b,z;};
static const Bl BLAETTER[]={ // zwei Buesche nebeneinander, Mitte dunkel; Winkel in Grad
 {-3.6f,2.6f,170,2.3f,1.5f,0},{-3.8f,3.4f,128,2.2f,1.5f,.3f},{-3.2f,3.6f,88,2.2f,1.4f,.1f},{-2.4f,3.2f,48,1.9f,1.3f,.4f},{-4.0f,1.2f,205,2.2f,1.4f,.5f},{-2.9f,.3f,238,2.3f,1.4f,.8f},{-1.4f,-.3f,262,2.3f,1.3f,.4f},
 {3.4f,2.6f,8,2.4f,1.5f,.1f},{3.7f,3.3f,52,2.3f,1.5f,.3f},{3.0f,3.6f,95,2.1f,1.4f,.2f},{2.2f,3.0f,135,1.9f,1.3f,.5f},{3.9f,1.3f,-25,2.2f,1.4f,.6f},{2.8f,.2f,-62,2.4f,1.4f,.9f},{1.2f,-.2f,-86,2.4f,1.3f,.6f},
 {-3.3f,2.5f,150,1.8f,1.2f,1.7f},{-2.7f,2.0f,75,1.7f,1.2f,1.8f},{-2.8f,1.5f,225,1.8f,1.2f,2.0f},{-1.2f,1.4f,-40,1.9f,1.2f,1.5f},{3.2f,2.4f,30,1.8f,1.2f,1.7f},{2.5f,2.1f,105,1.7f,1.2f,1.8f},{2.7f,1.3f,-45,1.8f,1.2f,2.0f},{1.1f,1.5f,215,1.8f,1.2f,1.6f}};
static Tr busch(V p){Tr t{1e9f,0};p.y-=1.15f;u(t,ell(p-V{-3,1.6f,-1},{3.4f,2.6f,1.f}),X_BLATT2);u(t,ell(p-V{3,1.6f,-1},{3.4f,2.6f,1.f}),X_BLATT2);u(t,ell(p-V{0,.2f,-1},{2.4f,2.4f,1.f}),X_BLATT2);for(auto&b:BLAETTER)u(t,blatt(p,{b.x*.98f,b.y*.95f,b.z},b.w*.017453f,b.l,b.b),X_BLATT);return t;}
static Tr stern(V p){Tr t{1e9f,0};V q=rz(p,.15f);float k=len(p)-4.35f;u(t,k,W_HELM);u(t,std::max(k-.28f,fabsf(rx(q,-.75f).y)-.55f),W_RAND);
  V r=ry(rx(q,-.75f),.55f);static std::vector<V>D;static std::once_flag f;std::call_once(f,[]{for(int i=0;i<6;i++){float a=i*1.0472f+.35f;D.push_back({cosf(a),0,sinf(a)});}for(int g=-1;g<=1;g+=2){for(int i=0;i<4;i++){float a=i*1.5708f+(g>0?.3f:1.1f);D.push_back(norm({cosf(a)*.75f,g*.72f,sinf(a)*.75f}));}}D.push_back({0,1,0});D.push_back({0,-1,0});});
  for(V d:D){float s=kegel(r,d*3.9f,d*7.25f,1.15f,.06f);u(t,s,X_STAHL);float al=dot(r,d);u(t,std::max(sqrtf(std::max(0.f,dot(r,r)-al*al))-1.45f,fabsf(al-4.25f)-.35f)-.1f,W_RAND);}return t;}
// Turmschild der Barrierewache, Vorderseite nach +z
static Tr schild(V p){Tr t{1e9f,0};p.y+=.6f;V s=p;s.x=fabsf(p.x);float x2=std::min(p.x*p.x,60.f),zz=p.z+.055f*x2;
  float um=std::max(std::max(s.x-7.0f+.05f*std::max(0.f,-p.y-3),p.y-8.9f+.045f*x2),-9.6f-p.y+.09f*x2);
  float pl=std::max(um+.3f,fabsf(zz)-.45f)*.8f;u(t,pl,W_PANZER);u(t,std::max(std::max(um,-(um+1.15f)),fabsf(zz)-.8f)*.8f-.05f,W_RAND);
  for(float y:{4.6f,-3.4f}){u(t,std::max(std::max(um+.4f,fabsf(p.y-y+.05f*x2)-.55f),fabsf(zz)-.72f)*.8f,W_RAND);}
  for(float y:{5.0f,.6f,-3.4f})if(p.z+2.8f>-1){V k=V{s.x-5.55f,p.y-y,zz-.7f};u(t,ell(k,{1.25f,1.25f,.6f})*.9f,W_GOLD);u(t,ell(k-V{0,0,.4f},{.78f,.78f,.6f})*.9f,W_SCHUH);}
  if(p.z>-3){float ra=(fabsf(p.x)*.62f+fabsf(p.y-.7f)*.42f);u(t,std::max(ra-1.55f,fabsf(zz-.5f)-.55f)*.8f,W_GOLD);u(t,(ra-1.15f+std::max(0.f,(zz-.6f))*.9f)*.62f+std::max(0.f,-zz)*.5f,X_NOPPE);if(zz<0&&t.m==X_NOPPE)t.m=W_PANZER;}
  if(p.z<0||zz<0){for(float y:{3.2f,-2.2f})u(t,kegel(V{p.x,p.y-y,zz+.9f+.0f},{-3.6f,0,0},{3.6f,0,0},.6f,.6f),W_LEDER);}
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;auto S=stoffe();S[X_NOPPE]={6,1,.0f,.85f,.75f,1.12f,1};F.st=S.data();
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(ges==0)dekoW(q,p,0,k);
    if(ges==3&&q.m==W_PANZER){if(p.z+.055f*p.x*p.x>0){float st=fabsf(p.x+p.y*.55f-1.5f);ueber(q,6,1,.35f,1.08f,.55f*ss(1.0f,.7f,st)+.5f*ss(.3f,.1f,fabsf(st-1.6f)));}else misch(q,7,5,.35f+.25f*ss(.2f,.1f,fabsf(fabsf(fabsf(p.x)-2.2f)-1.1f)),mixf(.55f,.95f,k));}
    if(ges==3&&q.m==X_NOPPE)ueber(q,1,1,0,1.1f,.8f*ei(p.x,p.y,-.45f,.9f,.5f,.8f,.3f));
    if(ges==3&&q.m==W_SCHUH)ueber(q,1,1,0,1.05f,sp);};
  // Schuetze von vorn: A Sehne gespannt, B rechte Hand am Koecher / losgelassen
  V f0{-1.9f,0,.2f},f1{1.9f,0,.2f};std::function<void(Tr&,V)>K;
  Arm bh{{-1.6f,6.6f,5.0f},{-1,-.5f,-.2f}};
  rumpf(F,"VA",{0,bh,{{.9f,8.0f,3.9f},{1,.35f,-.3f}},{-1.9f,.1f,1.2f},{1.9f,.4f,-.8f},K},0,24);rumpf(F,"VB",{0,bh,{{7.2f,12.6f,1.6f},{1,-.6f,-.1f}},{-1.9f,.1f,1.2f},{1.9f,.4f,-.8f},K},0,24);
  Arm sb{{-2.6f,7.3f,5.3f}};
  rumpf(F,"SA",{QS,sb,{{1.7f,7.0f,4.7f}},{-1.5f,.1f,1.3f},{1.5f,.3f,-1.4f},K},0);rumpf(F,"SB",{QS,sb,{{3.0f,7.9f,2.6f},{.9f,.1f,-1}},{-1.5f,.1f,1.3f},{1.5f,.3f,-1.4f},K},0);
  Arm hb{{-3.4f,10.6f,5.6f},{-1,-.5f,0}};
  rumpf(F,"HA",{HI,hb,{{4.6f,10.4f,4.6f},{1,-.3f,-.2f}},{-1.9f,.1f,.2f},{1.9f,.1f,1.0f},K},0,24);rumpf(F,"HB",{HI,hb,{{3.4f,9.4f,2.6f},{1,0,-.5f}},{-1.9f,.1f,.2f},{1.9f,.1f,1.0f},K},0,24);
  auto Sch=[&](std::string n,float yaw,float ox,int bw,float sx){F.teile.push_back({n,[=](V p){p=schirm(p);p.x/=sx;Tr t=schild(ry(p,-yaw));t.d*=sx;return t;},[=](V p){p=schirm(p);p.x/=sx;return ry(p,-yaw);},ox,0,3,bw,24});};
  Sch("sv",0,0,16,1);Sch("ss",-1.33f,-1.35f,8,.95f);Sch("sh",HI,0,16,1);
  alle(F,v[1]);
  // Farbreihe 6: Bogen, Morgenstern, Kette
  Figur G;G.pal=PAL_R6;auto T=stoffe();T[X_STAHL]={6,1,.05f,.9f,.62f,1.05f,1};T[W_HELM]={7,6,.0f,.75f,.45f,1.05f,1};T[W_RAND]={7,6,.0f,.35f,.40f,.95f,.8f};T[W_LEDER]={3,2,.0f,.25f,.5f,1.0f,.4f};G.st=T.data();
  G.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(q.m==X_HOLZ)ueber(q,3,2,.4f,.8f,.35f*ss(.4f,.9f,sinf(p.x*1.3f+p.y*6)));if(q.m==W_HELM)ueber(q,5,7,.5f,.8f,.25f*ss(.5f,.9f,sinf(p.x*2.1f+p.z)*sinf(p.y*2.7f)));};
  flach(G,"bw0",[](V p){return bogen(p,false);},16,8);flach(G,"bw1",[](V p){return bogen(p,true);},16,8);
  flach(G,"bs0",[](V p){return bogen({p.y,p.x,p.z},false);},8,16);flach(G,"bs1",[](V p){return bogen({p.y,p.x,p.z},true);},8,16);
  flach(G,"stern",stern,16,16);flach(G,"glied",[](V p){Tr t{1e9f,0};V q=rx(p,-.35f);q.x*=1.06f;float a=sqrtf(q.x*q.x+q.y*q.y)-2.2f;u(t,sqrtf(a*a+q.z*q.z)-.82f,W_HELM);return t;},8,8);
  T[W_HELM]={7,6,.0f,.85f,.48f,1.08f,1};alle(G,v[1]);
  Figur H;H.pal=PAL_R1;H.st=S.data();H.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(q.m!=X_BLATT)return;p.y-=1.15f;float best=1e9f;const Bl*B=0;for(auto&b:BLAETTER){float d=blatt(p,{b.x*.98f,b.y*.95f,b.z},b.w*.017453f,b.l,b.b);if(d<best){best=d;B=&b;}}
    V r=rz(p-V{B->x*.98f,B->y*.95f,0},-B->w*.017453f);float x=r.x-B->l*.55f;ueber(q,3,4,.0f,.62f,.75f*ss(.16f,.06f,fabsf(r.y)));ueber(q,3,4,.3f,.75f,.5f*ss(.8f,.97f,sinf((x-fabsf(r.y)*1.1f)*6.5f)));if(r.y>0.1f)ueber(q,4,1,.12f,1.12f,.35f*k);};
  flach(H,"busch",busch,16,16);alle(H,v[1]);}
