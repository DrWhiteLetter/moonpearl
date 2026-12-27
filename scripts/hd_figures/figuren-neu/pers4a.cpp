// Bogen 102: Schmied und Froschschmied in allen Richtungen, Superbombe (088). Modelle und Muster aus dorf2d.cpp
#include "dorf2_h.h"
static std::vector<Figur> FANG;struct Halt{};
static void fang(const Figur&F){FANG.push_back(F);if(FANG.size()==2)throw Halt{};}
namespace D{
#define main dorf_haupt
#define alle(F,o) fang(F)
#include "dorf2d.cpp"
#undef alle
#undef main
}
using namespace D;
static Tr frosch(V p,float kn,float sw,float sn=0){ // kroete(p,2) mit gehenden Beinen und haengenden Armen
  Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);const float ho2=.48f;
  float k=smin(ell(p-V{0,4.0f,0},{3.6f,4.2f,3.4f}),ell(p-V{0,8.0f+ho2,.7f},{4.3f,2.7f,3.4f}),1.4f);k=smin(k,ell(s-V{2.3f,10.1f+ho2,1.0f},{2.05f,2.0f,1.9f}),.7f);if(sn>0){k=smin(k,ell(p-V{0,8.3f,3.6f},{3.1f,1.75f,2.6f+sn}),1.2f);}u(t,k,FELL);if(ell(p-V{0,4.6f,2.8f},{2.6f,3.5f,1.9f})<0&&t.d<.3f)t.m=BAUCH;
  V a=s-V{2.3f,10.3f+ho2,2.0f};u(t,ell(a,{1.7f,1.75f,1.45f}),AUGE);u(t,std::max(ell(a-V{0,.1f,-.1f},{1.95f,1.95f,1.7f}),1.45f-a.y),FELL);
  for(int g=-1;g<=1;g+=2){V sch{g*3.2f,5.9f,.2f},e{g*4.9f,4.5f,.1f+g*sw*.5f},h{g*4.7f,2.7f,1.3f+g*sw};u(t,smin(kegel(p,sch,e,1.35f,1.2f),kegel(p,e,h,1.2f,.9f),.4f),SCHUH);for(int i=-1;i<=1;i++){V f=h+V{i*.7f,-.9f,.5f};u(t,kegel(p,h,f,.55f,.35f),PFOTE);u(t,ell(p-f,{.45f,.42f,.42f}),PFOTE);}
    V fu{g*2.1f,0,.3f-g*kn};float he=std::max(0.f,-(-g*kn))*.35f;fu.y=he;u(t,kegel(p,{g*1.8f,2.2f,0},fu+V{0,1.2f,0},1.5f,1.05f),TUCH);u(t,std::max(ell(p-fu-V{0,.7f,.7f},{1.25f,.95f,1.7f}),fu.y-p.y),PFOTE);for(int i=-1;i<=1;i++){V f=fu+V{i*1.0f+g*.2f,.42f,2.5f-.3f*abs(i)};u(t,kegel(p,fu+V{0,.6f,.9f},f,.65f,.38f),PFOTE);u(t,ell(p-f,{.52f,.42f,.5f}),PFOTE);}}
  float ho=std::max(ell(p-V{0,3.4f,0},{3.95f,3.0f,3.75f}),p.y-3.7f);u(t,ho,TUCH);u(t,std::max(std::max(k-.35f,fabsf(p.x)-1.7f),std::max(p.y-5.6f,3.f-p.y)),TUCH);
  for(int g=-1;g<=1;g+=2){u(t,std::max(std::max(k-.38f,fabsf(p.x-g*1.5f)-.42f),std::max(4.8f-p.y,p.y-7)),TUCH);u(t,len(p-V{g*1.4f,5.1f,3.55f})-.45f,SCHN);}u(t,std::max(ho-.2f,fabsf(p.y-3.4f)-.3f),SAUM);return t;}
static Tr bombeL(V p,int art){Tr t=bombe(p);if(art==0)return t; // art 1: Lunte niedrig, 2: rechts, 3: links
  t={1e9f,0};u(t,ell(p-V{0,-1.0f,0},{6.0f,5.7f,6.0f}),KUGEL);u(t,std::max(kegel(p,{0,4.2f,0},{0,5.6f,0},1.9f,1.9f),p.y-5.6f),BESCH);float g=art==3?-1:1,h=art==1?6.2f:7.0f;u(t,smin(kegel(p,{0,5.3f,0},{g*1.2f,h,0},.55f,.5f),kegel(p,{g*1.2f,h,0},{g*(art==1?4.6f:4.4f),art==1?5.1f:6.5f,.4f},.5f,.35f),.4f)+.07f*sinf(p.x*7+p.y*4),LUNTE);return t;}
int main(int c,char**v){try{D::dorf_haupt(c,v);}catch(Halt){}
  const float Q=-1.05f,H=3.1416f;{Figur&F=FANG[0];F.teile.clear();
    auto Z=[&](const char*n,ZP P,float y,float ox){F.teile.push_back(teil(n,[=](V p){return zwerg(p,P);},y,.93f,ox,-6.3f,1));};
    Z("SM0",{{-3.6f,3.0f,3.4f},{3.6f,3.2f,-1.6f},1.7f},Q,.2f);Z("SM1",{{-3.7f,2.9f,1.8f},{3.7f,2.9f,1.4f},0},Q,.2f);Z("SM2",{{-4.6f,3.1f,1.2f},{4.6f,3.6f,2.4f},-.9f},0,0);Z("SM3",{{-4.6f,3.6f,2.2f},{4.6f,3.1f,1.2f},.9f},H,0);
    auto dk=F.deko;Figur B=F;B.teile.clear();B.deko=[=](Probe&q,V p,V n,int g,float k,float sp){if(g>5&&q.m==KUGEL)ueber(q,1,1,0,1.05f,.9f*std::max(ei(p.x,p.y,-.2f,1.3f,1.5f,.75f,.4f),ei(p.x,p.y,-.2f,1.3f,.75f,1.4f,.4f)));else dk(q,p,n,g>5?0:g,k,sp);};
    B.teile.push_back(teil("BO1",[](V p){return bombeL(p,1);},0,1,0,-.3f,0));B.teile.push_back(teil("BO2",[](V p){return bombeL(p,2);},0,1,0,-.3f,6));B.teile.push_back(teil("BO3",[](V p){return bombeL(p,3);},0,1,0,-.3f,6));::alle(F,v[1]);::alle(B,v[1]);}
  {Figur&F=FANG[1];F.teile.clear();auto K=[&](const char*n,float kn,float sw,float y,float ox){F.teile.push_back(teil(n,[=](V p){return frosch(p,kn,sw,y<-.5f?1.3f:0);},y,.95f,ox,-6.3f,2));};
    K("FS0",1.6f,1.6f,Q,.9f);K("FS1",0,.2f,Q,.9f);K("FS2",-.9f,-.8f,0,0);K("FS3",.9f,.8f,H,0);::alle(F,v[1]);}
}
