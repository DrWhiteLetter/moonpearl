// Bogen 088 (Reisevogel, Truhe), 045 (zwei Zwerge des Abspanns), 005 (Feen, Schwert, Kristall, Totenkopf)
#include "pers3_h.h"
static std::vector<Figur> FANG;struct Halt{};
static void fang(const Figur&F){FANG.push_back(F);throw Halt{};}
namespace P3{
#define main p3_haupt
#define alle(F,o) fang(F)
#include "pers3b.cpp"
#undef alle
#undef main
#include "pers4_fee.h"
}
static const float R1[16][3]={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}};
static const float R4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float RE[16][3]={{0},{255,255,255},{74,74,180},{222,90,32},{255,172,65},{41,41,41},{172,172,255},{123,115,238}};
static const float RF[16][3]={{0},{255,255,255},{255,131,180},{82,106,172},{148,172,238},{41,41,41},{255,180,82},{189,98,41}};
static const float RG[16][3]={{0},{255,255,255},{205,90,49},{180,41,41},{230,115,115},{41,41,41},{189,189,205},{123,123,139}};
// ---- Vogel ----
enum{V_NIX,V_FED,V_BAUCH,V_FLUEG,V_SPITZE,V_SCHNA,V_SCHNU,V_FUSS,V_AUGE,V_WIND};
static const Stoff SV[]={{5,5,0,0,1,1,0},{4,1,.25f,1,.80f,1.03f,0},{4,1,.0f,.55f,.72f,1.04f,0},{4,1,.15f,1,.75f,1.03f,0},{7,6,.6f,1,1.0f,1.08f,0},{7,6,.25f,1,.85f,1.05f,.6f},{7,6,0,.25f,.7f,1.02f,.3f},{2,7,.0f,.55f,.8f,1.08f,.3f},{1,1,0,0,.85f,1.03f,.5f},{1,1,0,0,1,1,0}};
static const V VK{0,3.9f,3.6f};
static Tr vogel(V p,float fl,float fr,int land){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);V h=rx(p-VK,land?.05f:-.22f),hs=h;hs.x=fabsf(h.x);
  float b=smin(ell(p-V{0,-.2f,-.6f},{3.3f,3.0f,4.3f}),kegel(p,{0,1.0f,1.8f},{0,3.4f,3.2f},2.4f,2.2f),1.2f);b=smin(b,ell(h,{3.15f,3.1f,3.0f}),.8f);
  for(int i=-1;i<=1;i++)b=smin(b,kegel(p,{i*.8f,.3f,-4.0f},{i*1.6f,1.3f-.2f*abs(i),-6.6f},1.1f,.25f),.4f);for(int i=0;i<3;i++)b=smin(b,kegel(h,{0,2.7f-.4f*i,-.3f-.8f*i},{0,4.3f-.7f*i,-1.4f-1.1f*i},.7f,.12f),.3f);u(t,b,V_FED);
  if(ell(p-V{0,-1.9f,.6f},{3.0f,2.6f,4.2f})<0&&t.m==V_FED&&t.d<.3f)t.m=V_BAUCH;
  float o=smin(ell(h-V{0,-.75f,3.5f},{1.75f,.85f,2.2f}),ell(h-V{0,-.7f,5.2f},{1.75f,.6f,1.3f}),.5f);u(t,o,V_SCHNA);u(t,smin(ell(h-V{0,-1.75f,3.3f},{1.45f,.65f,2.0f}),ell(h-V{0,-1.8f,4.6f},{1.4f,.5f,1.1f}),.4f),V_SCHNU);
  u(t,ell(hs-V{1.45f,.75f,2.15f},{1.05f,1.25f,.9f}),V_AUGE);
  // Fluegel: Arm und fuenf Schwungfedern, Spitzen gelb
  for(int g=-1;g<=1;g+=2){float w=g<0?fl:fr;V q=p-V{g*2.4f,1.1f,-.2f};q.x*=g;q=rz(q,-w)*(1/1.2f);float a=kegel(V{q.x,q.y*1.5f,q.z},{0,0,0},{3.6f,.4f,.4f},1.45f,1.0f)*.72f;for(int i=0;i<5;i++){V e{6.6f-.75f*i*i*.42f-.2f*i,.5f-.1f*i,.7f-1.35f*i},r{1.0f+.6f*(4-i),0,.2f-.45f*i};float f=kegel(V{q.x,q.y*2.f,q.z},{r.x,r.y,r.z},{e.x,e.y*2,e.z},1.0f,.55f)*.55f;a=smin(a,f,.12f);}
    int m=q.x>4.7f-.55f*std::max(0.f,-q.z-.3f)?V_SPITZE:V_FLUEG;u(t,a,m);}
  for(int g=-1;g<=1;g+=2){V k{g*1.35f,-2.6f,-.6f},f=land?V{g*1.6f,-4.7f,-2.6f}:V{g*1.6f,-4.6f,-1.0f};u(t,kegel(p,k,f,.55f,.42f),V_FUSS);for(int i=-1;i<=1;i++)u(t,kegel(p,f,f+V{i*.85f,-.45f,1.7f-.2f*abs(i)},.45f,.32f),V_FUSS);u(t,ell(p-f-V{0,-.35f,1.0f},{.85f,.25f,1.0f}),V_FUSS);}
  return t;}
// ---- Truhe ----
enum{T_NIX,T_HOLZ,T_DECK,T_BAND,T_SCHLOSS,T_LOCH,T_NIET};
static const Stoff ST_[]={{5,5,0,0,1,1,0},{7,6,0,.25f,.55f,1.08f,.1f},{7,6,.35f,1,.70f,1.06f,.3f},{2,4,.0f,.25f,.62f,1.08f,.6f},{6,1,.4f,1,.85f,1.05f,1},{5,5,0,0,1,1,0},{4,1,.1f,.7f,.8f,1.2f,1}};
static float kasten(V p,V h,float r){V q{fabsf(p.x)-h.x+r,fabsf(p.y)-h.y+r,fabsf(p.z)-h.z+r};return len(V{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)})+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static Tr truhe(V p,float bx,float bz,bool vorn=true){Tr t{1e9f,0};float bo=kasten(p-V{0,2.9f,0},{bx,2.9f,bz},.35f);u(t,bo,T_HOLZ);
  auto dk=[&](float e){V q=p-V{0,5.7f,0};return std::max(std::max((sqrtf(q.z*q.z+q.y*q.y*(bz*bz)/(5.3f*5.3f))-bz-e)*.8f,fabsf(p.x)-bx-e),-q.y);};float d=dk(0);u(t,d,T_DECK);
  for(float x:{bx-.95f,bx*.44f}){u(t,std::max(std::min(dk(.32f),kasten(p-V{0,2.9f,0},{bx+.32f,3.2f,bz+.32f},.35f)),fabsf(fabsf(p.x)-x)-.62f),T_BAND);}
  u(t,kasten(p-V{0,5.6f,0},{bx+.35f,.62f,bz+.35f},.2f),T_BAND);u(t,kasten(p-V{0,.5f,0},{bx+.35f,.6f,bz+.35f},.2f),T_BAND);
  if(!vorn){for(float z:{-bz*.62f,bz*.62f})for(float y:{.5f,5.6f})u(t,len(V{fabsf(p.x),p.y,p.z}-V{bx+.45f,y,z})-.34f,T_NIET);return t;}
  V l=p-V{0,5.2f,bz+.5f};u(t,kasten(l,{1.35f,1.55f,.5f},.3f),T_SCHLOSS);u(t,std::min(ell(l-V{0,.3f,.5f},{.42f,.42f,.3f}),kasten(l-V{0,-.35f,.5f},{.2f,.6f,.25f},.05f)),T_LOCH);
  V s=p;s.x=fabsf(p.x);for(float x:{bx-.95f,bx*.44f})for(float y:{.5f,5.6f})u(t,len(s-V{x,y,bz+.55f})-.36f,T_NIET);for(float z:{-bz*.6f,0.f,bz*.6f})for(float y:{.5f,5.6f})u(t,len(s-V{bx+.45f,y,z})-.34f,T_NIET);
  return t;}
// ---- Zwerg des Abspanns ----
enum{Z_HUT=H_ANZ,Z_KREMPE,Z_KUGEL,Z_ANZ};
static const V AK{0,11.6f,.6f};static const float AS=.80f;
static Tr zipfler(V p,const BP&P,float ohr,float dreh){Tr t=leibM(p,P);KP K;K.haar=0;K.ohr=ohr;K.nase=.55f;K.pitch=0;V h=(p-AK)*(1/AS);Tr k=kopfM(h,K);u(t,k.d*AS,k.m);
  {V s=h;s.x=fabsf(h.x);V e=ry(rz(s-V{4.6f,-1.2f,.6f},-.30f-dreh),.3f);e.z*=1.6f;float o=kegel(e,{0,0,0},{ohr,.3f,0},1.6f,.7f)*.62f;o=std::max(o,-ell(e-V{1.2f,0,1.3f},{1.7f,.9f,.8f}));u(t,o*AS,H_HAUT);}
  V b=h-V{0,2.2f,-.2f};float r=sqrtf(b.x*b.x+b.z*b.z),w=atan2f(b.x,b.z);float kr=sqrtf(powf(std::max(0.f,r-5.7f),2)+powf((b.y-.55f-.35f*cosf(w*2)*-1.f)*.95f,2))-1.15f-.10f*sinf(w*8);u(t,std::max(kr,-1.6f-b.y)*AS*.8f,Z_KREMPE);
  float ku=smin(ell(b-V{0,.6f,0},{5.1f,3.4f,5.0f}),kegel(b,{0,2.6f,0},{0,6.0f,-.8f},2.3f,1.0f),1.4f)+.10f*sinf(b.y*2.4f+b.x*.6f);u(t,std::max(ku,-b.y-.4f)*AS,Z_HUT);u(t,(len(b-V{0,7.0f,-.9f})-1.35f)*AS,Z_KUGEL);
  u(t,std::max(ell(b-V{0,.6f,0},{5.35f,3.6f,5.25f}),fabsf(b.y-1.7f)-.42f)*AS,H_BAND);return t;}
// ---- kleine Dinge ----
enum{G_NIX,G_KLINGE,G_GRIFF,G_LEDER,G_KNAUF,G_KNO,G_ZAHN,G_LOCH,G_EIS};
static Tr klinge(V p){Tr t{1e9f,0};float by=2.05f*ss(7.6f,4.6f,p.y)+.05f,k=std::max(std::max((fabsf(p.x)+fabsf(p.z)*1.5f-by)*.55f,p.y-7.6f),-1.6f-p.y);k=std::max(k,-(kegel(p,{0,-1.f,1.55f},{0,4.6f,1.4f},.55f,.4f)));u(t,k,G_KLINGE);
  V s=p;s.x=fabsf(p.x);u(t,smin(kegel(s,{0,-2.0f,0},{2.7f,-2.1f,0},1.0f,.75f),ell(s-V{3.0f,-1.8f,0},{.75f,1.0f,.85f}),.4f),G_GRIFF);u(t,ell(p-V{0,-2.0f,1.0f},{.8f,.8f,.5f}),G_KNAUF);u(t,kegel(p,{0,-2.6f,0},{0,-5.4f,0},.95f,.9f)+.10f*sinf(p.y*6),G_LEDER);u(t,ell(p-V{0,-6.1f,0},{1.25f,1.0f,1.2f}),G_GRIFF);return t;}
static Tr kristall(V p){Tr t{1e9f,0};V q=ry(p,.35f);float d=-1e9f;for(int i=0;i<6;i++){float a=i*1.0472f;float x=q.x*cosf(a)+q.z*sinf(a);d=std::max(d,(x*.88f+fabsf(q.y-.2f)*.47f-3.35f));}u(t,d,G_EIS);return t;}
static Tr schaedelK(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=smin(ell(p-V{0,1.0f,-.4f},{5.6f,4.6f,5.0f}),ell(p-V{0,-2.2f,1.4f},{3.3f,2.4f,3.0f}),1.2f);k=smin(k,ell(s-V{2.9f,-1.5f,2.6f},{1.4f,1.0f,1.4f}),.6f);k=smin(k,kegel(s,{.7f,1.1f,4.5f},{3.3f,2.0f,3.5f},.7f,.6f),.5f);
  float au=ell(rz(s-V{2.05f,.0f,4.7f},-.55f),{1.75f,1.1f,2.2f});k=std::max(k,-au);float na=std::max(ell(p-V{0,-1.75f,4.8f},{.75f,.8f,1.4f}),-1e3f);k=std::max(k,-na);u(t,k,G_KNO);u(t,ell(p-V{0,-.3f,1.6f},{4.1f,2.4f,1.9f}),G_LOCH);
  for(int i=0;i<3;i++)u(t,ell(s-V{.55f+1.05f*i,-4.1f+.10f*i*i,3.9f-.35f*i*i*.6f},{.5f,.95f,.5f}),G_ZAHN);u(t,ell(p-V{0,-4.0f,2.6f},{2.7f,.8f,1.2f}),G_LOCH);return t;}
int main(int c,char**v){const char*A=v[1];const float H=3.1416f;auto will=[&](const char*n){return c<3||strstr(v[2],n);};
  auto kipp=[](V p){return rx(p,KAM);}; // Ansicht genau von vorn
  if(will("vogel")){Figur F;F.pal=R1;F.st=SV;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){V h=rx(p-VK,g==2?.05f:-.22f);
      if(q.m==V_AUGE){float X=fabsf(h.x)-1.85f,Y=h.y-.75f;ueber(q,5,5,0,1,ei(h.z,Y,2.65f,.05f,.72f,1.08f));ueber(q,1,1,0,1.05f,ei(h.z,Y,2.85f,.50f,.22f,.26f));}
      if(q.m==V_FED||q.m==V_BAUCH){float w=sinf(p.x*3+1.5f*sinf(p.z*2.2f))*sinf(p.z*3.2f+p.y*2);ueber(q,4,1,.35f,mixf(.75f,1,k),.45f*ss(.35f,.8f,w)*(h.z<1.f));if(h.z>1.8f)ueber(q,7,1,.55f,1.03f,.6f*ei(fabsf(h.x),h.y,2.5f,-1.0f,.6f,.45f));}
      if(q.m==V_SCHNA)ueber(q,5,7,.4f,.8f,ei(fabsf(h.x),h.y,.55f,-.15f,.18f,.16f)*(h.z>4));};
    auto K=[&](const char*n,float l,float r,int land,float yaw,float ox,float oy,float roll=0){const float z=.93f;auto T=[=](V p){return ry(rz(p*(1/z),-roll),-yaw);};F.teile.push_back({n,[=](V p){Tr t=vogel(T(p),l,r,land);t.d*=z;return t;},T,ox,oy,land+1});};
    K("VO0",1.0f,.86f,0,.92f,-.9f,-1.6f);K("VO1",.30f,.42f,0,.92f,-.5f,-1.4f);K("VO2",-.42f,-.2f,0,.92f,-.4f,-1.4f);K("VO3",.75f,.62f,1,1.02f,-.7f,-1.3f,.10f);
    {auto t0=F.teile.back();F.teile.back().f=[=](V p){Tr t=t0.f(p);V w=rx(p,KAM);for(auto&s:{std::pair<V,V>{{-6.4f,7.6f,0},{-4.4f,5.0f,0}},{{-2.9f,7.7f,0},{-1.2f,5.4f,0}},{{-7.6f,2.4f,0},{-6.4f,.8f,0}}})u(t,kegel(w-V{0,.6f,0},s.first,s.second,.26f,.40f),V_WIND);return t;};}
    alle(F,A);}
  if(will("truhe")){Figur F;F.pal=R4;F.st=ST_;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
      if(q.m==T_HOLZ||q.m==T_DECK){float l=q.m==T_HOLZ||g==1?p.y:p.y;float a=q.m==T_DECK&&g==0?atan2f(p.y-5.7f,p.z)*4.2f:l*1.15f;float f=fabsf(a-roundf(a));ueber(q,5,7,.3f,.8f,.8f*ss(.13f,.05f,f));float w=sinf(p.x*(g?.6f:1.6f)+p.z*(g?1.6f:.6f)+5*sinf(a*2.3f))*sinf(a*9);ueber(q,7,5,.25f,.85f,.35f*ss(.4f,.9f,w));}
      if(q.m==T_DECK)ueber(q,1,6,.25f,1.04f,.55f*ss(.80f,.98f,k));};
    F.teile.push_back({"TR0",[](V p){return truhe(p,6.3f,4.2f);},[](V p){return p;},0,-5.0f,0});
    F.teile.push_back({"TR1",[](V p){Tr t=truhe(ry(p*(1/.95f),-1.5708f),6.3f,4.9f,false);t.d*=.95f;return t;},[](V p){return ry(p*(1/.95f),-1.5708f);},0,-4.8f,1});alle(F,A);}
  if(will("zwerg")){static Stoff S[Z_ANZ];for(auto&x:S)x={5,5,0,0,1,1,0};S[H_HAUT]={3,4,.45f,1,.85f,1.05f,0};S[H_HAND]={3,4,.4f,1,.8f,1.05f,0};S[H_WAMS]={7,6,.0f,.75f,.65f,1.04f,0};S[H_AERM]={7,6,.1f,.9f,.68f,1.04f,0};S[H_SAUM]={6,1,.0f,.55f,.8f,1.05f,0};S[H_BAND]={2,7,.1f,.7f,.75f,1.08f,0};S[H_KRAGEN]={6,1,.1f,.7f,.75f,1.05f,0};S[H_BAHN]={2,7,0,.4f,.55f,1.05f,0};S[H_GOLD]={6,1,.1f,.7f,.8f,1.05f,.4f};S[H_GURT]={3,4,0,.4f,.55f,1.0f,.4f};S[H_STEIN]={4,1,.1f,.7f,.9f,1.15f,1};S[H_SCHUH]={3,4,.0f,.55f,.50f,1.02f,.3f};S[Z_HUT]={7,6,.0f,.75f,.60f,1.05f,0};S[Z_KREMPE]={7,6,.15f,.95f,.66f,1.05f,0};S[Z_KUGEL]={6,1,.0f,.5f,.8f,1.05f,.8f};
    Figur F;F.pal=RE;F.st=S;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){V h=(p-AK)*(1/AS);if(q.m==H_HAUT&&p.y>7.4f&&h.z>1.2f){float x=h.x,y=h.y,L=mixf(.9f,1.05f,k);
          for(int s=-1;s<=1;s+=2){ueber(q,3,4,.35f,L,.6f*ei(x,y,s*3.1f,-3.0f,1.1f,.75f,.8f));float X=(x-s*1.85f)*s,Y=y+1.0f,a=ei(X,Y,0,0,1.15f,1.5f);ueber(q,1,1,0,1,a);ueber(q,5,2,.25f,.95f,ei(X,Y,-.22f,-.1f,.66f,1.0f)*a);ueber(q,1,1,0,1,ei(x-s*1.85f,Y,-.35f,.38f,.27f,.32f)*a);ueber(q,5,5,0,.9f,ss(.34f,.14f,fabsf(Y-1.45f*sqrtf(std::max(0.f,1-X*X/1.5f))))*ss(1.45f,1.2f,fabsf(X))*(Y>0));}
          float my=y+4.1f-.13f*x*x;ueber(q,5,3,.35f,.9f,ss(.28f,.12f,fabsf(my))*ss(1.8f,1.4f,fabsf(x)));if(g==2)ueber(q,3,5,.3f,.9f,ei(x,my,0,-.35f,1.0f,.42f)*(my<0));}
        if(q.m==Z_HUT){float w=sinf(h.x*1.6f+h.y*1.1f);ueber(q,6,1,.35f,1.02f,.7f*ei(h.x,h.y,2.2f,4.9f,1.1f,.5f,.4f)*(h.z>0));ueber(q,2,7,.4f,.85f,.35f*ss(.7f,1,w));}
        if(q.m==H_WAMS)ueber(q,6,1,.3f,1,.7f*ss(.15f,.06f,fabsf(p.y-2.1f-.25f*sinf(atan2f(p.x,p.z)*12))));};
    for(int i=0;i<2;i++){BP P;P.art=1;P.extra=1|4;P.saum=2.0f;P.breit=.98f;P.fl={-2.2f,0,.8f};P.fr={2.2f,0,.8f};if(i){P.hl={-3.4f,3.9f,3.4f};P.hr={3.4f,3.9f,3.4f};}else{P.hl={-4.9f,4.3f,1.6f};P.hr={4.9f,4.3f,1.6f};}const float z=1.08f;auto T=[=](V p){return p*(1/z);};
      F.teile.push_back({i?"AB1":"AB0",[=](V p){Tr t=zipfler(T(p),P,i?2.6f:1.5f,i?.0f:-.25f);t.d*=z;return t;},T,0,-9.6f+(i?-.4f:0),i+1,16,24});}alle(F,A);}
  if(will("fee")){char a2[]="fee",a1[]="x";char*w[]={v[0],a1,a2};try{P3::p3_haupt(3,w);}catch(Halt){}
    Figur F=FANG.back();auto dk=F.deko;F.pal=RF;static Stoff S[8];static const int U[8]={0,1,2,7,6,5,4,3};for(int i=0;i<8;i++)S[i]=F.st[i]; // Grundfarbe in der alten Reihe, danach umgeschluesselt
    F.st=S;F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){dk(q,p,n,g,k,sp);if(q.m==P3::F_HAAR)ueber(q,2,1,.0f+.35f*k,mixf(.62f,1.04f,k),.45f);Probe r=q;for(int i=1;i<8;i++)q.g[U[i]]=r.g[i];};
    F.teile.clear();const V B{-4.7f,-2.1f,2.3f};struct{const char*n;float fl;V wb;float ox,oy;}L[]={{"FA0",-1,{-7.1f,-2.4f,2.4f},.8f,-.3f},{"FA1",1,{-6.9f,-.8f,2.4f},.8f,-.2f},{"FA2",1,{-6.3f,.3f,2.4f},.2f,-.05f},{"FA3",-1,{-6.3f,.3f,2.4f},.2f,-.05f}};
    for(auto&l:L){auto q=l;F.teile.push_back({q.n,[=](V p){return P3::feeS(rx(p,KAM),q.fl,q.n[2]<'2'?B:V{-4.7f,-2.4f,2.3f},q.wb);},[](V p){return rx(p,KAM);},q.ox,q.oy,0});}alle(F,A);}
  if(will("ding")){static const Stoff S[]={{5,5,0,0,1,1,0},{4,1,.35f,1,.75f,1.04f,1},{3,4,.0f,.55f,.7f,1.12f,1},{3,4,0,.12f,.55f,1.0f,.2f},{4,1,.1f,.7f,.8f,1.1f,1},{},{},{},{3,4,.0f,1,.8f,1.08f,1}};
    Figur F;F.pal=RF;F.st=S;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==G_KLINGE){ueber(q,3,4,.35f,1.02f,.9f*ss(.62f,.42f,fabsf(p.x))*ss(5.4f,4.4f,p.y));ueber(q,4,1,.2f,.95f,.6f*ss(.5f,1.1f,p.x));}
        if(q.m==G_EIS){V m=ry(p,.35f);float e=atan2f(m.x,m.z)/1.0472f;e=fabsf(e-floorf(e)-.5f);int f=(int)floorf(atan2f(m.x,m.z)/1.0472f+.5f);(void)e;float hell=(p.y>.2f?.45f:0)+.55f*k+.12f*((f&1)?1:-1);ueber(q,3,4,cl(hell*1.6f,0,1),1.03f,.75f);ueber(q,4,1,1,1.03f,cl(hell*2.f-1.0f,0,1));ueber(q,1,1,0,1.05f,.7f*ei(p.x,p.y,-.9f,3.0f,.4f,1.3f,.3f));}};
    F.teile.push_back({"DI0",[=](V p){return klinge(kipp(p));},kipp,.5f,.1f,0});F.teile.push_back({"DI1",[=](V p){Tr t=kristall(kipp(p*(1/.88f)));t.d*=.88f;return t;},[=](V p){return kipp(p*(1/.88f));},-.5f,.05f,0});alle(F,A);
    static const Stoff T[]={{5,5,0,0,1,1,0},{},{},{},{},{7,1,.0f,.85f,.8f,1.04f,.3f},{6,1,.35f,1,.8f,1.04f,.4f},{5,5,0,0,.8f,1,0}};Figur K;K.pal=RG;K.st=T;K.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==G_KNO){float x=p.x-1.6f,y=p.y-4.0f;ueber(q,5,7,.45f,.9f,.75f*ss(.17f,.06f,fabsf(x-.45f*asinf(sinf(y*3.2f))))*ss(1.5f,1.1f,fabsf(y))*(p.z>0));}};
    K.teile.push_back({"DI2",[=](V p){Tr t=schaedelK(rx(p*(1/.88f),KAM*.7f));t.d*=.88f;return t;},[](V p){return rx(p*(1/.88f),KAM*.7f);},0,.5f,0});alle(K,A);}
}
