// Goriya (044): vorn/hinten 24x24 symmetrisch, Schrittkoerper, Seitenkopf und Seitenkoerper; Beamos-Saeule 16x32 mit Auge 8x8
#include "wild2.h"
enum{FELL=A0,HELL,OHR,NASE,WAMS,BORTE,WAPPEN,HAND,SCHUH,GURT,STEIN,STEINH,FUGE,GOLD};
static const float PAL[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const float PAA[16][3]={{0},{255,255,255},{139,82,8},{106,98,189},{148,156,230},{41,41,41},{238,189,24},{180,123,24}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,6,.2f,0,.88f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.1f,.3f,.8f,1,0},{},{},{},
 {7,6,.0f,.72f,.55f,1.08f,.25f},{6,1,.05f,.35f,.7f,1.06f,.3f},{4,3,.4f,.0f,.65f,1.08f,.2f},{5,7,.0f,.3f,.8f,1,.8f},{3,4,.0f,.22f,.55f,1.10f,.1f},{4,3,.3f,.0f,.65f,1.10f,.3f},{2,7,.0f,.4f,.7f,1.05f,.1f},{1,6,.35f,.0f,.75f,1.04f,.2f},{7,6,.0f,.6f,.5f,1.02f,.4f},{2,5,.5f,.1f,.6f,1.0f,.3f},
 {2,7,.35f,1.0f,.75f,1.12f,.55f},{7,6,.0f,.85f,.6f,1.08f,.5f},{2,7,.0f,.5f,.6f,1.0f,.1f},{4,1,.1f,.4f,.65f,1.1f,1}};
static const Stoff SA[32]={{5,5,0,0,1,1,0},{1,6,.95f,.0f,.95f,1.02f,1.f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{},{},{},{},{2,7,.2f,.9f,.7f,1.1f,.4f}};
static Tr kopfG(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p-V{0,.6f,-.2f},{4.9f,4.9f,4.7f});k=smin(k,ell(s-V{2.4f,-1.7f,1.6f},{2.6f,2.3f,2.8f}),1.f);u(t,k,FELL);
  float sn=kegel(p,{0,-1.4f,3.0f},{0,-2.3f,6.0f},2.5f,1.8f);sn=smin(sn,ell(s-V{1.0f,-2.4f,5.6f},{1.25f,1.1f,1.5f}),.5f);u(t,sn,HELL);u(t,ell(p-V{0,-1.1f,7.3f},{1.15f,.75f,.75f}),NASE);
  u(t,kegel(p,{0,1.8f,4.6f},{0,-.6f,5.3f},1.1f,1.2f),HELL); // Blesse
  float ma=ell(p-V{0,-3.5f,5.2f},{1.9f,.35f,1.7f});u(t,ma,DUNKEL);u(t,ell(p-V{0,-4.0f,4.6f},{1.9f,.75f,2.0f}),HELL);for(int g=-1;g<=1;g+=2)u(t,kegel(p,{g*1.35f,-3.1f,6.5f},{g*1.35f,-4.5f,6.6f},.42f,.06f),WEISS);
  V e=s-V{3.5f,3.3f,-.2f};e=ry(rz(e,.68f),-.3f);float oh=smin(ell(e-V{0,1.7f,0},{1.75f,2.7f,.95f}),kegel(e,{0,2.5f,0},{.2f,5.0f,0},1.1f,.2f),.7f);float in=ell(e-V{.1f,1.9f,.95f},{1.0f,2.2f,.8f});oh=std::max(oh,-in);u(t,oh,FELL);u(t,std::max(in+.12f,ell(e-V{0,2,0},{1.7f,2.7f,.7f})),OHR);
  u(t,ell(s-V{5.1f,1.3f,.6f},{.55f,1.0f,.55f}),OHR); // Ohrring
  auge(t,s,{2.35f,1.05f,3.85f},{.02f,-.08f,1},1.45f,.55f,FELL,.22f,.62f);
  for(int i=-1;i<=1;i++)u(t,kegel(p,{i*.9f,5.0f,1.2f},{i*1.5f,6.3f-.3f*abs(i),.2f},.7f,.1f),FELL);
  return t;}
struct Pose{V hl,hr,fl,fr;};
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p;float y=o.y,w=atan2f(o.x,o.z);
  float to=smin(ell(o-V{0,5.2f,.2f},{5.0f,3.8f,4.0f}),ell(o-V{0,8.0f,0},{4.7f,2.6f,3.2f}),1.f)+.10f*sinf(w*9+y*.5f)*ss(5,3,y);u(t,std::max(to,2.0f-y),WAMS);
  float ro=std::max((sqrtf(o.x*o.x+o.z*o.z*1.3f)-mixf(5.5f,4.8f,cl((y-2)/2,0,1))-.22f*sinf(w*10))*.75f,std::max(y-4.0f,1.9f-y));u(t,ro,WAMS);u(t,std::max(ro-.18f,y-2.6f),BORTE);
  // Borte: Zackenkragen, Wappen
  float kr=y-(8.3f-.55f*fabsf(fabsf(sinf(w*2.5f))*2-1)-.35f*(4-fabsf(o.x))*(fabsf(o.x)<4)*.6f);u(t,std::max(to-.22f,std::max(-kr,kr-1.9f))*.8f,BORTE);u(t,std::max(to-.26f,ell(o-V{0,4.6f,o.z>0?4.f:-4.f},{1.9f,.95f,1.6f})),WAPPEN);
  u(t,std::max(to-.34f,fabsf(y-3.3f)-.5f)*.9f,GURT);u(t,ell(o-V{0,3.3f,4.3f},{.8f,.65f,.5f}),OHR);
  for(int g=-1;g<=1;g+=2){V a{g*4.5f,8.4f,0},h=g<0?P.hl:P.hr;arm2(t,o,a,h,2.7f,2.6f,{g*1.f,-.25f,-.4f},1.3f,FELL,FELL,HAND,1.45f);V e=knick(a,h,2.7f,2.6f,{g*1.f,-.25f,-.4f}),d=norm(e-a);float ae=kegel(o,a,a+d*1.0f,1.95f,1.8f);u(t,ae,WAMS);u(t,std::max(ae-.18f,fabsf(dot(o-a,d)-1.8f)-.38f)*.9f,BORTE);V d2=norm(h-e);u(t,std::max(kegel(o,e,h,1.55f,1.6f),fabsf(dot(o-h,d2)+.9f)-.45f),HAND);
    V f=g<0?P.fl:P.fr;u(t,kegel(o,{g*2.0f,3.0f,0},f+V{0,1.4f,0},1.5f,1.25f),FELL);u(t,fuss(o,f,g*.3f,1.12f),SCHUH);}
  return t;}
static Tr ganz(V p,const Pose&P,bool hint){Tr t=leib(p,P);V k=(p-V{0,14.0f,.6f})*(1/1.02f);k=rx(k,.18f*(hint?-1:1));if(k.y>-9){Tr h=kopfG(k);u(t,h.d,h.m);}return t;}
static Tr beamos(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float r=sqrtf(p.x*p.x+p.z*p.z),y=p.y; // y=0 Boden
  float so=box(p,{0,2.3f,0},{7.0f,2.5f,5.2f},.5f);u(t,so,STEIN);u(t,box(p,{0,4.8f,0},{6.6f,.55f,4.9f},.3f),STEINH);u(t,box(p,{0,.4f,0},{7.4f,.6f,5.5f},.25f),STEINH);
  for(int g=-1;g<=1;g++)u(t,box(p,{g*4.2f,2.4f,5.1f},{1.5f,1.15f,.35f},.15f),g?FUGE:STEINH);
  // Saeule mit vier Streben und Kernkristall
  u(t,std::max(r-3.0f,fabsf(y-9.8f)-5.f),FUGE);u(t,smin(ell(p-V{0,10.0f,2.0f},{1.9f,3.1f,1.9f}),kegel(p,{0,6,2.2f},{0,14,2.2f},.8f,.8f),.6f),STEINH);
  for(float z:{2.4f,-2.4f})u(t,seil(s,{5.0f,5.4f,z},{4.1f,9.4f,z},{5.4f,13.8f,z},1.5f,1.15f,1.4f,.5f),STEIN);
  for(int i=0;i<2;i++)u(t,fabsf(sqrtf(powf(r-3.4f,2)+powf(y-(7.2f+i*5.4f),2)))-.62f,STEINH);
  // Teller und Kuppel
  float te=sqrtf(powf(std::max(0.f,r-5.6f),2)+powf(y-15.4f,2))-1.25f;u(t,te,STEINH);u(t,sqrtf(powf(r-6.2f,2)+powf(y-17.2f,2))-.8f,STEIN);
  float ku=ell(p-V{0,18.6f,0},{5.7f,6.2f,5.5f});ku=std::max(ku,16.f-y);ku+=.16f*ss(.10f,.02f,fabsf(sinf(atan2f(p.x,p.z)*2+.7854f)))*ss(24.5f,23,y);u(t,ku,STEIN);u(t,std::max(ku-.22f,fabsf(y-19.0f)-.5f),STEINH);
  u(t,ell(p-V{0,24.8f,0},{1.5f,.8f,1.5f}),STEINH);u(t,std::max(ku-.32f,ell(p-V{0,21.6f,4.6f},{1.35f,1.35f,2.f})),GOLD);
  for(int i=0;i<4;i++){float a=i*1.5708f+.7854f;u(t,len(p-V{sinf(a)*6.4f,17.3f,cosf(a)*6.4f})-.75f,STEINH);}
  return t;}
int main(int c,char**v){Bau B;B.F.pal=PAL;B.F.st=ST;
  B.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==FELL){float h=sinf(p.x*5.1f+sinf(p.y*3)*1.4f)*sinf(p.y*3.2f+p.z*4.3f);ueber(q,7,2,.55f,.85f,.35f*ss(.45f,.95f,h));}
    if(q.m==WAMS){float h=sinf(atan2f(p.x,p.z)*12+p.y*.6f);ueber(q,3,5,.18f,.85f,.35f*ss(.6f,.95f,h)*(p.y<6));}
    if(q.m==WAPPEN)ueber(q,4,3,.1f,1.05f,ei(p.x,p.y,0,4.6f,.75f,.45f));
    if(q.m==STEIN||q.m==STEINH){float f=sinf(p.x*2.1f+1.3f*sinf(p.y*1.7f))*sinf(p.y*2.3f+p.z*1.9f);ueber(q,2,7,.3f,mixf(.6f,1,k),.35f*ss(.55f,.9f,f));float r=fabsf(p.x*.8f+sinf(p.y*1.9f)*.5f-1.6f);ueber(q,2,5,.6f,.8f,.6f*ss(.13f,.05f,r)*(p.y>20||(p.y<4&&p.y>1.2f)));}};
  const float H=3.1416f,Q=-1.05f;Pose P0{{-6.6f,4.9f,2.6f},{6.6f,4.9f,2.6f},{-2.3f,0,.3f},{2.3f,0,.3f}},P1{{-6.6f,4.9f,2.6f},{6.6f,4.9f,2.6f},{-2.3f,.9f,-1.4f},{2.6f,-.1f,1.7f}},P2{{-6.6f,4.9f,2.6f},{6.6f,4.9f,2.6f},{-2.3f,0,.3f},{2.4f,.9f,-1.5f}};
  auto G=[&](const char*n,Pose P,bool h){B.bild(n,[=](V p){return ganz(p,P,h);},h?H:0,0,-9.8f,24,24,.97f);};G("G0",P0,0);G("G1",P1,0);G("G2",P0,1);G("G3",P2,1);
  B.bild("K",[](V p){return kopfG(p);},Q,1.0f,-.4f,16,16,.93f,-.1f);
  auto L=[&](const char*n,Pose P){B.bild(n,[=](V p){return leib(p,P);},Q,0,-6.7f,16,16,.95f);};
  L("S0",{{-5.2f,4.2f,2.8f},{4.6f,4.2f,3.2f},{-1.9f,.6f,-1.8f},{1.9f,0,1.8f}});L("S1",{{-5.2f,4.6f,1.0f},{4.6f,4.2f,3.8f},{-1.9f,0,1.8f},{1.9f,.6f,-1.8f}});
  B.bild("B",beamos,0,0,-12.6f,16,32,1);alle(B.F,v[1]);
  Bau A;A.F.pal=PAA;A.F.st=SA;A.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==WEISS){float u=ss(.35f,-.75f,n.y-n.z*.1f);ueber(q,6,7,.45f*u,mixf(.85f,1.08f,k),.95f*ss(.35f,.6f,u));}};
  auto E=[&](const char*n,V d){A.bild(n,[=](V p){Tr t{1e9f,0};auge(t,p,{0,0,0},d,3.05f,1.05f,0,0,0,A0);return t;},0,0,0,8,8,1.03f,-KAM);};
  E("E0",{0,-.25f,1});E("E1",{-.55f,-.2f,.85f});E("E2",{-.95f,-.1f,.5f});E("E3",{-1,-.04f,.34f});E("E4",{0,.5f,-1});alle(A.F,v[1]);}
