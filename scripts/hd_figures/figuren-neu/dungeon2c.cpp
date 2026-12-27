// Pengator (Bogen 038): Kopf und Koerper vorn, seitlich, hinten; Rutschposen seitlich (24x16), vorn und hinten (halbes Bild, gespiegelt)
#include "dungeon2_kern.h"
enum{P_NIX,P_FED,P_HELL,P_WEISS,P_SCHN,P_SCHU,P_AUGE,P_BAUCH,P_FUSS,P_MAUL,P_ZUNGE,P_KRAL};
static const float PAL[16][3]={{0},{255,255,255},{213,32,65},{164,106,24},{222,189,82},{41,41,41},{123,222,0},{90,156,0}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.62f,.45f,1.05f,.3f},{7,6,.35f,1,.55f,1.03f,.4f},{1,7,.42f,.0f,.75f,1.04f,.3f},{4,1,.0f,.35f,.62f,1.08f,.8f},{3,4,.0f,.55f,.58f,1.05f,.4f},{1,1,0,0,.92f,1.06f,0},{1,6,.30f,.0f,.72f,1.04f,0},{7,6,.4f,1,.55f,1.08f,.4f},{5,2,.0f,.25f,.8f,1,0},{2,4,.0f,.3f,.7f,1.1f,.8f},{4,1,.1f,.8f,.7f,1.05f,.6f}};
static Tr kopfP(V p){Tr t{1e9f,0};V s=sx(p);
  float k=smin(ell(p-V{0,1.6f,-.2f},{4.85f,4.7f,4.7f}),ell(p-V{0,-1.6f,.2f},{4.2f,3.0f,4.1f}),1.4f);
  k=smin(k,kegel(s,{1.0f,1.7f,4.7f},{3.9f,3.5f,3.0f},.75f,.62f),.45f);u(t,k,P_FED);
  // Scheitelfedern
  for(int i=0;i<3;i++)u(t,kegel(p,{0,5.6f-i*.5f,-1.f-i*1.5f},{0,7.0f-i*.9f,-2.8f-i*1.8f},.85f,.12f),P_HELL);
  u(t,ell(s-V{2.15f,.75f,3.35f},{1.6f,1.45f,1.5f}),P_AUGE);
  // Schnabel: breit an der Wurzel, Hakenspitze, Unterschnabel
  auto sn=[&](V a,V b,float r0,float r1,float fl){V o=p;V d=b-a;float h=cl((o.z-a.z)/d.z,0,1);o.y=(o.y-(a.y+d.y*h))*fl+(a.y+d.y*h);return kegel(o,a,b,r0,r1)/fl;};
  float o=sn({0,-1.1f,3.0f},{0,-2.6f,7.6f},3.0f,.95f,1.75f);o=smin(o,kegel(p,{0,-2.4f,7.4f},{0,-3.8f,8.1f},.85f,.3f),.4f);o=smin(o,ell(p-V{0,-.2f,4.4f},{1.5f,1.1f,1.8f}),.8f);
  float un=sn({0,-2.7f,2.8f},{0,-3.6f,6.6f},2.7f,.7f,1.9f);u(t,un,P_SCHU);u(t,o,P_SCHN);
  // Ohrfedern: Faecher aus drei weissen Kielen
  V e=s-V{4.2f,2.1f,-.7f};for(int i=0;i<3;i++){float a=.1f+i*.62f;V b{cosf(a)*3.0f,sinf(a)*3.0f,-.4f*i};u(t,kette(e,{{{0,0,0},.6f},{b*.55f,.72f},{b,.14f}},.2f),P_WEISS);}
  return t;}
struct Pose{float yaw;V fl,fr;float arm;float lean;};
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p;o.z-=P.lean*o.y*.12f;V s=sx(o);
  float b=smin(ell(o-V{0,5.6f,0},{5.0f,4.9f,4.5f}),ell(o-V{0,9.2f,-.2f},{3.6f,3.2f,3.3f}),1.8f);
  float bz=sqrtf(powf(o.x/3.9f,2)+powf((o.y-6.0f)/4.6f,2))-1;u(t,b,(o.z>0&&bz<0)?P_BAUCH:P_FED);
  u(t,kette({o.x,o.y,o.z},{{{0,3.4f,-3.4f},1.7f},{{0,2.6f,-5.6f},1.0f},{{0,3.2f,-6.9f},.2f}}),P_FED);
  for(int g=-1;g<=1;g+=2){V q=o;V a{g*4.1f,8.6f,-.2f},m{g*(5.4f+P.arm*.6f),6.6f+P.arm*.5f,.1f-P.arm*1.2f},e{g*(5.9f+P.arm*1.1f),4.0f+P.arm*2.4f,.9f-P.arm*3.0f};u(t,kette(q,{{a,1.25f},{m,1.35f},{e,.35f}}),P_HELL);
    u(t,kette(q,{{a+V{0,-1.5f,-.6f},.8f},{m+V{0,-1.5f,-.5f},.8f},{e+V{-g*.5f,.2f,-.7f},.2f}}),P_FED);}
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;u(t,kegel(o,{g*2.2f,2.6f,0},f+V{0,1.1f,-.2f},1.5f,1.0f),P_FED);V q=ry(p-f,-g*.3f);
    float fu=ell(q-V{0,.55f,1.0f},{1.5f,.75f,1.9f});for(int i=-1;i<=1;i++)fu=smin(fu,kegel(q,{i*.5f,.6f,1.2f},{i*1.35f,.42f,2.9f},.55f,.42f),.35f);fu=std::max(fu,-q.y);u(t,fu,P_FUSS);
    for(int i=-1;i<=1;i++)u(t,kegel(q,{i*1.4f,.45f,3.0f},{i*1.6f,.2f,3.9f},.36f,.08f),P_KRAL);}
  return t;}
static V W(float bw,float bh,float x,float y,float z){return{x-bw*.5f,bh*.5f-y,z};}
// Rutschen seitlich, 24x16, Schnabel weit offen
static Tr rutsch(V p){Tr t{1e9f,0};auto X=[](float x,float y,float z){return W(24,16,x,y,z);};
  float b=smin(ell(rz(p-X(16.0f,9.0f,0),.10f),{6.0f,4.0f,3.8f}),ell(p-X(10.8f,7.2f,.6f),{4.1f,4.0f,4.0f}),1.8f);u(t,b,P_FED);
  u(t,kette(p,{{X(20.5f,7.6f,0),1.8f},{X(22.2f,5.6f,0),.9f},{X(22.6f,3.6f,0),.2f}}),P_FED);
  for(int i=0;i<3;i++)u(t,kegel(p,X(11.f+i*1.3f,3.9f+i*.4f,.5f),X(13.2f+i*1.7f,1.5f+i*.9f,.2f),.85f,.12f),i==1?P_WEISS:P_HELL);
  u(t,kette(p,{{X(8.6f,7.4f,2.f),1.9f},{X(5.6f,3.9f,2.f),1.35f},{X(4.6f,1.8f,2.f),.35f}}),P_SCHN);
  u(t,kette(p,{{X(8.6f,10.4f,2.f),1.7f},{X(4.6f,12.1f,2.f),1.05f},{X(1.9f,11.6f,2.f),.35f}}),P_SCHU);
  u(t,ell(p-X(7.3f,9.0f,1.5f),{2.6f,2.4f,1.5f}),P_MAUL);u(t,kette(p,{{X(8.0f,9.9f,2.8f),.8f},{X(5.4f,10.2f,3.f),.65f},{X(4.2f,9.4f,3.f),.4f}}),P_ZUNGE);
  u(t,ell(p-X(9.9f,6.0f,3.6f),{1.6f,1.25f,1.3f}),P_AUGE);u(t,kegel(p,X(8.4f,5.7f,4.6f),X(12.1f,4.2f,3.7f),.62f,.5f),P_FED);
  V e=p-X(14.0f,7.6f,3.4f);for(int i=0;i<3;i++){float a=-.75f+i*.62f;V d{cosf(a)*2.9f,sinf(a)*2.9f,.3f};u(t,kette(e,{{{0,0,0},.6f},{d*.55f,.7f},{d,.14f}},.2f),P_WEISS);}
  u(t,kette(p,{{X(15.4f,10.4f,3.f),1.35f},{X(13.4f,12.7f,4.f),1.35f},{X(11.2f,14.4f,4.f),.4f}}),P_HELL);
  for(int i=0;i<2;i++)u(t,kette(p,{{X(19.5f,11.2f,1.f+i),1.0f},{X(21.6f,12.0f-i*1.6f,1.f+i),.8f},{X(23.0f,11.4f-i*2.2f,1.f+i),.3f}}),P_FUSS);
  return t;}
// Rutschen vorn: aufgerissener Schnabel zum Betrachter, 32x24, Mitte x=16
static Tr vorn(V p){Tr t{1e9f,0};V s=sx(p);auto X=[](float x,float y,float z){return V{x,12-y,z};};
  u(t,ell(p-X(0,7.0f,-1),{5.6f,5.2f,4}),P_FED);u(t,smin(ell(p-X(0,5.0f,1.5f),{4.6f,3.9f,3.6f}),kegel(s,X(1.2f,5.9f,5.0f),X(4.2f,3.9f,3.9f),.75f,.6f),.4f),P_FED);
  u(t,kette(s,{{X(3.4f,5.0f,-2),1.4f},{X(5.3f,2.9f,-2),1.35f},{X(5.6f,1.6f,-2),.8f}}),P_FUSS);
  u(t,ell(s-X(2.5f,6.6f,4.2f),{1.5f,1.2f,1.2f}),P_AUGE);
  V e=s-X(4.6f,7.2f,2.0f);for(int i=0;i<3;i++){float a=-.35f+i*.5f;V d{cosf(a)*2.7f,sinf(a)*2.7f,0};u(t,kette(e,{{{0,0,0},.55f},{d*.55f,.65f},{d,.14f}},.2f),P_WEISS);}
  u(t,kette(s,{{X(5.0f,11.5f,0),1.5f},{X(7.8f,11.6f,1),1.7f},{X(9.2f,14.2f,1.5f),.45f}}),P_HELL);
  V q=p-X(0,14.0f,5);float r=powf(powf(fabsf(q.x)*.80f+.01f,1.4f)+powf(fabsf(q.y)*(q.y>0?.86f:.70f),1.4f),1/1.4f)-4.3f;float ring=sqrtf(r*r*1.2f+q.z*q.z*.35f)-.95f;
  u(t,ring*.8f,q.y>-.3f?P_SCHN:P_SCHU);u(t,std::max(r,fabsf(q.z+.6f)-.5f)*.8f,P_MAUL);
  u(t,kette(p,{{X(0,14.6f,4.8f),1.25f},{X(0,16.4f,5.6f),1.05f},{X(0,17.5f,6.f),.5f}}),P_ZUNGE);
  for(int i=0;i<2;i++){float x=1.5f+i*1.6f;float yo=(4.0f-x*.78f)/.86f,yu=(4.0f-x*.78f)/.72f;V g=s;u(t,kegel(g,X(x,14-yo,5.6f),X(x-.1f,14-yo+1.9f,5.9f),.48f,.08f),P_KRAL);u(t,kegel(g,X(x,14+yu,5.6f),X(x-.1f,14+yu-1.6f,5.9f),.42f,.08f),P_KRAL);}
  return t;}
static Tr hinten(V p){Tr t{1e9f,0};V s=sx(p);auto X=[](float x,float y,float z){return V{x,8-y,z};};
  u(t,ell(p-X(0,3.6f,0),{4.6f,3.1f,3.6f}),P_FED);u(t,ell(p-X(0,8.4f,1),{5.4f,4.7f,4.4f}),P_FED);
  V e=s-X(3.9f,3.8f,1.f);for(int i=0;i<3;i++){float a=-.1f+i*.5f;V d{cosf(a)*2.7f,sinf(a)*2.7f,.2f};u(t,kette(e,{{{0,0,0},.55f},{d*.55f,.65f},{d,.14f}},.2f),P_WEISS);}
  u(t,kette(s,{{X(5.0f,8.0f,0),1.5f},{X(7.8f,6.4f,.6f),1.6f},{X(9.6f,3.4f,1),.45f}}),P_HELL);
  for(int i=0;i<3;i++)u(t,kegel(p,X(0,2.4f+i*1.5f,3.2f+i*.5f),X(0,4.2f+i*1.6f,4.4f+i*.5f),.85f,.12f),P_HELL);
  u(t,kette(p,{{X(0,10.4f,4.4f),1.8f},{X(0,12.8f,5.2f),1.1f},{X(0,14.7f,5.4f),.25f}}),P_FED);
  float fu=kette(s,{{X(3.6f,11.0f,2),1.4f},{X(4.6f,12.8f,2.4f),1.2f}});for(int i=-1;i<=1;i++)fu=smin(fu,kegel(s,X(4.6f,12.8f,2.4f),X(4.8f+i*1.4f,14.5f,2.6f),.7f,.45f),.3f);u(t,fu,P_FUSS);
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y,z=p.z;
    if(q.m==P_FED||q.m==P_HELL){float w=atan2f(x,z+.01f)*4.6f;if(ges>1&&ges<5)w=x*1.0f;float r=y*1.05f,rr=floorf(r),ph=fr(w*.62f+(((int)rr)&1)*.5f)-.5f;float b=fr(r)-(1.9f*ph*ph);ueber(q,7,5,.42f,.72f,(q.m==P_FED?.55f:.3f)*linie(b,.17f));ueber(q,6,1,.12f,1,.22f*ss(.18f,.4f,b)*ss(.75f,.4f,b)*k);}
    if(q.m==P_BAUCH){float r=y*1.0f,ph=fr(x*.55f+(((int)floorf(r))&1)*.5f)-.5f,b=fr(r)-1.8f*ph*ph;ueber(q,1,7,.42f,.85f,.6f*linie(b,.17f));}
    if(q.m==P_WEISS)ueber(q,7,5,.2f,.8f,.0f);
    if(q.m==P_AUGE){ // boeser Blick: Lid schraeg, kleine Pupille
      if(ges==1||ges==5){float X=fabsf(x)-2.05f,Y=y-.75f,o0=ges==5?.55f:-.35f;ueber(q,5,5,0,1,ei(X,Y,o0,-.2f,ges==5?.42f:.48f,.66f));ueber(q,1,1,0,1.05f,ei(X,Y,o0-.15f,.12f,.18f,.18f));float o=.55f+.42f*X;ueber(q,7,5,.6f,.7f,ss(-.1f,.12f,Y-o));}
      if(ges==2){float X=x+2.4f,Y=y-2.0f;ueber(q,5,5,0,1,ei(X,Y,-.35f,-.15f,.45f,.55f));}
      if(ges==3){float X=fabsf(x)-2.45f,Y=y-5.3f;ueber(q,5,5,0,1,ei(X,Y,-.35f,-.1f,.45f,.5f));}}
    if(q.m==P_SCHN||q.m==P_SCHU){if(ges==1||ges==5){float X=fabsf(x);ueber(q,3,5,.5f,.7f,ei(X,z,.85f,5.6f,.28f,.6f)*(q.m==P_SCHN)*(n.y>0));ueber(q,3,5,.2f,.8f,.30f*ss(.3f,.1f,fabsf(fr(z*.9f)-.5f))*ss(4.4f,3.6f,z));}}
    if(q.m==P_ZUNGE)ueber(q,2,5,.4f,.8f,.6f*linie(ges==3?x:y+1.9f,.2f));};
  auto K=[&](const char*n,float yaw,float ox,float oy){F.teile.push_back({n,[=](V p){return skal(kopfP(ry(p*(1/.97f),-yaw)),.97f);},[=](V p){return ry(p*(1/.97f),-yaw);},ox,oy,yaw==0||yaw>3?1:5});};
  auto B=[&](const char*n,Pose P,float ox=0){F.teile.push_back({n,[=](V p){return leib(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},ox,-6.0f,0});};
  const float H=3.1416f,Q=-1.05f;K("K0",0,0,.9f);K("K1",Q,1.5f,-.6f);K("K2",H,0,-.8f);
  B("V",{0,{-2.6f,.0f,.9f},{2.6f,.9f,-1.0f},0,0});B("S0",{Q,{-2.1f,0,.2f},{2.1f,0,.2f},0,0},.9f);B("S1",{Q,{-2.0f,0,1.9f},{2.0f,.8f,-1.8f},1,0},.6f);B("H",{H,{-2.6f,.9f,-1.0f},{2.6f,0,.8f},.15f,0});
  auto T=[&](const char*n,Tr(*f)(V),int g,int w,int h,float lx){F.teile.push_back({n,[=](V p){return f(blick(p));},[](V p){return blick(p);},0,0,g,w,h,lx});};
  T("R",rutsch,2,24,16,-.45f);T("RV",vorn,3,32,24,0);T("RH",hinten,4,32,16,0);alle(F,v[1]);}
