// Zirro (027): Pilzkappe mit Flatterfluegeln; vorn/hinten symmetrisch (32 breit, linke Haelfte im Bogen), Seite 16 breit
#include "wild2.h"
enum{KAPPE=A0,LAMELLE,LEIB,HELL,FLUEGEL,FUSS};
static const float PAL[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,4,.2f,0,.9f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,3,.1f,.3f,.8f,1,0},{},{},{},
 {7,6,.0f,.26f,.58f,1.12f,.5f},{2,4,.5f,.2f,.55f,1.0f,.1f},{3,4,.0f,.40f,.55f,1.08f,.2f},{4,1,.0f,.2f,.7f,1.05f,.2f},{6,1,.25f,1.f,.72f,1.04f,.2f},{4,3,.4f,.0f,.6f,1.05f,.3f}};
struct Pose{int f;float hoch,weit;int wurf;bool hinten;};
static Tr zirro(V p,const Pose&P){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  // Kappe mit umgerolltem Rand
  V k=p-V{0,7.2f,0};float r=sqrtf(k.x*k.x+k.z*k.z);float ka=std::max(ell(k,{6.3f,6.0f,6.0f}),-k.y-.4f);ka=smin(ka,sqrtf(powf(r-5.4f,2)+powf(k.y+.2f,2)*1.1f)-1.0f,.7f);u(t,ka,KAPPE);u(t,std::max(r-5.2f,fabsf(k.y+.75f)-.3f),LAMELLE);
  // Gesicht und Leib
  float b=smin(ell(p-V{0,4.2f,.1f},{3.9f,3.3f,3.6f}),ell(p-V{0,2.4f,0},{3.3f,1.9f,2.9f}),.8f);u(t,b,LEIB);
  u(t,ell(p-V{0,3.4f,3.2f},{1.7f,1.0f,1.0f}),HELL);u(t,ell(p-V{0,3.0f,4.05f},{1.15f,.32f,.5f}),DUNKEL);for(int g=-1;g<=1;g+=2)u(t,kegel(p,{g*.65f,3.05f,4.3f},{g*.65f,2.35f,4.45f},.34f,.06f),WEISS);
  auge(t,s,{1.65f,5.2f,2.75f},{.0f,-.05f,1},1.25f,.5f,LEIB,.38f,.5f);
  // Arme und Beine
  if(P.wurf)u(t,seil(s,{3.0f,3.8f,.6f},{5.4f,3.6f,2.2f},{5.9f,1.6f,3.6f},1.05f,.95f,1.0f),LEIB),u(t,len(s-V{5.9f,1.5f,3.7f})-1.35f,FUSS);
  else u(t,seil(s,{3.0f,3.6f,.6f},{4.7f,3.0f,1.6f},{4.6f,1.7f,2.7f},.95f,.85f,.9f),LEIB),u(t,len(s-V{4.6f,1.6f,2.8f})-1.15f,FUSS);
  {float w=P.wurf?1.2f:0;V f{2.2f+w,-.6f,1.4f};u(t,kegel(s,{1.8f,2.0f,0},f+V{0,1.2f,-.6f},1.2f,1.0f),LEIB);u(t,ell(s-f-V{.3f,.6f,.7f},{1.5f,1.0f,2.0f}),FUSS);}
  // Fluegel aus gefiederten Lappen, hinter der Kappe angesetzt
  for(int i=0;i<4;i++){float q=i/3.f;V a{3.6f,9.0f,-2.6f};V m{5.4f+P.weit*(.5f+.18f*i),10.4f+P.hoch*(1-.35f*q)-i*1.1f,-2.2f};V e{6.6f+P.weit*(1.05f-.06f*i),7.6f+P.hoch*(.75f-.55f*q)-i*1.9f,-1.4f+.3f*i};
    V z=s;float f=seil(z,a,m,e,1.0f,1.45f,.45f,1.f);u(t,f,FLUEGEL);}
  return t;}
static Tr seite(V p,int f){Tr t=zirro(p,{0,-9,-9,0,0});return t;}
static Tr zseite(V p,int f,bool wurf){Tr t{1e9f,0}; // eigene Seitenansicht: Fluegel nach hinten
  Pose P{0,0,0,wurf,0};V s=p;s.x=fabsf(p.x);V k=p-V{0,7.2f,0};float r=sqrtf(k.x*k.x+k.z*k.z);float ka=std::max(ell(k,{5.6f,5.8f,5.6f}),-k.y-.4f);ka=smin(ka,sqrtf(powf(r-4.8f,2)+powf(k.y+.2f,2)*1.1f)-1.0f,.7f);u(t,ka,KAPPE);u(t,std::max(r-4.6f,fabsf(k.y+.75f)-.3f),LAMELLE);
  float b=smin(ell(p-V{0,4.2f,.1f},{3.6f,3.3f,3.6f}),ell(p-V{0,2.4f,0},{3.0f,1.9f,2.9f}),.8f);u(t,b,LEIB);u(t,ell(p-V{0,3.4f,3.2f},{1.7f,1.0f,1.0f}),HELL);u(t,ell(p-V{0,3.0f,4.05f},{1.15f,.32f,.5f}),DUNKEL);for(int g=-1;g<=1;g+=2)u(t,kegel(p,{g*.65f,3.05f,4.3f},{g*.65f,2.35f,4.45f},.34f,.06f),WEISS);
  auge(t,s,{1.65f,5.2f,2.75f},{.25f,-.05f,1},1.25f,.5f,LEIB,.38f,.5f);
  if(wurf)u(t,seil(s,{2.8f,3.6f,.6f},{3.8f,2.6f,2.4f},{2.8f,1.2f,4.6f},1.0f,.95f,1.0f),LEIB),u(t,len(s-V{2.8f,1.1f,4.8f})-1.3f,FUSS);else u(t,seil(s,{2.8f,3.6f,.6f},{4.0f,2.6f,1.2f},{3.6f,1.5f,2.6f},.95f,.85f,.9f),LEIB),u(t,len(s-V{3.6f,1.4f,2.8f})-1.15f,FUSS);
  V fu{1.9f,-.6f,.6f};u(t,ell(s-fu-V{.2f,.6f,.7f},{1.3f,1.0f,2.0f}),FUSS);u(t,kegel(s,{1.6f,2.0f,0},fu+V{0,1.2f,-.4f},1.1f,.95f),LEIB);
  // naher Fluegel haengt/schlaegt an der Rueckseite
  for(int i=0;i<4;i++){float q=i/3.f,h=f?-1.2f:1.1f;V a{3.4f,8.6f,-2.4f},m{4.6f-.2f*i,9.6f+h-i*1.3f,-4.6f-.5f*(1-q)},e{4.6f-.3f*i,(f?2.6f:6.0f)+(1-q)*(f?.4f:1.4f)-i*.9f,-6.6f+i*1.2f};u(t,seil(s,a,m,e,1.0f,1.4f,.4f,1.f),FLUEGEL);}
  return t;}
int main(int c,char**v){Bau B;B.F.pal=PAL;B.F.st=ST;
  B.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==KAPPE){float m=0,rd=0;auto fl=[&](float a,float h,float R){V c{sinf(a)*cosf(h),sinf(h),cosf(a)*cosf(h)};V d=norm(V{p.x,p.y-7.0f,p.z})-c;float x=len(d)-R;m=std::max(m,ss(.05f,-.03f,x));rd=std::max(rd,ss(.09f,.04f,fabsf(x-.03f)));};
      fl(0,1.05f,.34f);for(int i=0;i<6;i++)fl(i*1.0472f+.5236f,.42f,.24f);for(int i=0;i<6;i++)fl(i*1.0472f,.12f,.14f);
      ueber(q,7,5,.25f,.8f,.7f*rd*(1-m));ueber(q,2,1,.30f*k,mixf(.72f,1.05f,k),m);}
    if(q.m==FLUEGEL){float st=sinf(atan2f(p.y-8,fabsf(p.x)+fabsf(p.z)*.6f-2)*16);ueber(q,6,7,.35f,.95f,.6f*ss(.35f,.8f,st));}
    if(q.m==LEIB)ueber(q,3,5,.25f,.75f,.3f*ss(.5f,.9f,sinf(p.x*4)*sinf(p.y*4.4f+p.z)));};
  auto Z=[&](const char*n,Pose P){B.bild(n,[=](V p){return zirro(p,P);},P.hinten?3.1416f:0,0,-6.0f,32,16,.95f,P.hinten?0:-.24f);};
  Z("V0",{0,1.6f,4.2f,0,0});Z("V1",{0,1.0f,.6f,0,0});Z("V2",{0,1.0f,.6f,1,0});Z("H0",{0,1.6f,4.2f,0,1});Z("H1",{0,1.0f,.6f,0,1});
  auto S=[&](const char*n,int f,bool w){B.bild(n,[=](V p){return zseite(p,f,w);},-1.05f,-1.4f,-6.0f,16,16,.90f,-.2f);};S("S0",0,0);S("S1",1,0);S("S2",0,1);
  alle(B.F,v[1]);}
