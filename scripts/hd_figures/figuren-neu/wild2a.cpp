// Moblin (Bogen 023): Koepfe hinten/vorn/Seite, sieben Koerper, Dreizack
#include "wild2.h"
enum{FELL=A0,SCHN,ZAHN,TUN,SAUM,GURT,SCHNA,HUF,OHR,NASL,STAB,EISEN,HOSE};
static const float PAL[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,6,.3f,0,.85f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.1f,.3f,.8f,1,0},{},{},{},
 {3,4,.0f,.26f,.55f,1.12f,.12f},{3,4,.6f,1,.72f,1.08f,.2f},{1,4,.35f,0,.8f,1.03f,.6f},{7,6,.0f,.22f,.50f,1.12f,.0f},{6,1,.05f,.6f,.7f,1.02f,0},{2,3,.5f,.0f,.6f,1.05f,.2f},{1,4,.5f,.05f,.75f,1.05f,1},{3,5,.45f,.1f,.6f,.95f,.2f},{4,2,.55f,.25f,.7f,1.0f,0},{5,3,.0f,.3f,.8f,1,0},{2,3,.5f,.05f,.6f,1.1f,.6f},{6,1,.2f,1,.7f,1.05f,1},{7,5,.4f,.15f,.6f,1,0}};
static Tr kopfM(V p,bool seite){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,.6f,-.2f},{4.7f,4.5f,4.6f});sk=smin(sk,ell(s-V{2.7f,-2.3f,1.2f},{3.0f,2.7f,3.2f}),1.3f); // Haengebacken
  sk=smin(sk,kegel(s,{.7f,1.5f,4.3f},{3.6f,3.0f,3.0f},.7f,.55f),.5f); // Brauenwulst
  for(int i=0;i<3;i++)sk=smin(sk,kegel(p,{0,4.6f-i*.5f,1.5f-i*2.3f},{0,5.7f-i*.6f,.7f-i*2.4f},.75f,.12f),.5f); // Borstenkamm
  u(t,sk,FELL);
  float sn=ell(p-V{0,-1.6f,4.2f},{2.5f,1.75f,2.0f});sn=smin(sn,kegel(p,{-.0f,-1.4f,4.8f},{0,-1.3f,6.0f},1.75f,1.65f),.5f);sn=std::max(sn,-(ell(s-V{.75f,-1.2f,7.7f},{.42f,.62f,.7f})));u(t,sn,SCHN);u(t,ell(s-V{.75f,-1.2f,7.2f},{.42f,.62f,.35f}),NASL);
  float ki=ell(p-V{0,-3.6f,3.0f},{3.0f,1.35f,2.4f});u(t,ki,SCHN);u(t,ell(p-V{0,-3.0f,4.3f},{2.5f,.42f,1.4f}),DUNKEL);
  u(t,seil(s,{2.25f,-3.6f,4.3f},{2.85f,-2.5f,5.1f},{2.75f,-.8f,5.3f},.7f,.55f,.1f),ZAHN);
  V e=s-V{3.5f,2.9f,.1f};e=ry(rz(e,.95f),-.25f);float oh=ell(e-V{0,1.9f,0},{1.75f,2.6f,.95f});float in=ell(e-V{0,1.9f,.9f},{1.05f,1.9f,.8f});oh=std::max(oh,-in);u(t,oh,FELL);u(t,std::max(in+.15f,ell(e-V{0,1.9f,0},{1.6f,2.4f,.7f})),OHR);
  auge(t,s,{2.15f,.75f,3.75f},{seite?.62f:-.16f,-.12f,1},1.42f,seite?.58f:.50f,FELL,.28f,.62f);
  return t;}
struct Pose{V hl,hr,fl,fr;float dreh=0;};
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p;V s=o;s.x=fabsf(o.x);float y=o.y,w=atan2f(o.x,o.z);V b=ry(o,-P.dreh);
  float ba=ell(o-V{0,5.0f,.25f},{4.5f,3.5f,3.7f}),br=ell(o-V{0,7.9f,0},{4.3f,2.5f,2.9f});float to=smin(ba,br,1.2f);to+=.09f*sinf(w*8+y*.7f)*ss(5,3.4f,y);
  // Halsausschnitt
  float aus=ell(b-V{0,9.7f,2.2f},{2.1f,2.3f,2.6f});u(t,to+.05f,FELL);float tu=std::max(to-.12f,-aus);u(t,tu,TUN);u(t,std::max(to-.3f,fabsf(aus)-.32f)*.9f,SAUM);
  float ro=std::max(sqrtf(o.x*o.x+o.z*o.z*1.25f)-mixf(5.0f,4.2f,cl((y-2)/2,0,1))-.25f*sinf(w*9),std::max(y-4.2f,2.1f-y));u(t,ro*.75f,TUN);u(t,std::max(ro-.18f,y-2.7f)*.75f,SAUM);
  u(t,std::max(to-.42f,fabsf(y-4.3f+.10f*fabsf(o.x))-.68f)*.9f,GURT);u(t,std::max(box(b,{0,4.1f,4.1f},{1.15f,.95f,.7f},.25f),-box(b,{0,4.1f,4.6f},{.55f,.4f,.9f},.05f)),SCHNA);
  u(t,ell(o-V{0,10.3f,-.2f},{2.9f,2.3f,2.6f}),FELL);
  for(int g=-1;g<=1;g+=2){V a{g*4.0f,8.6f,0},h=g<0?P.hl:P.hr;arm2(t,o,a,h,2.7f,2.6f,{g*1.f,-.3f,-.4f},1.25f,FELL,FELL,SCHN,1.25f);V e=knick(a,h,2.7f,2.6f,{g*1.f,-.3f,-.4f}),d=norm(e-a);
    float ae=kegel(o,a,a+d*1.3f,1.85f,1.75f);u(t,ae,TUN);u(t,std::max(ae-.2f,fabsf(dot(o-a,d)-1.9f)-.35f)*.9f,SAUM);
    V d2=norm(h-e);u(t,std::max(kegel(o,e,h,1.4f,1.3f),fabsf(dot(o-h,d2)+.55f)-.42f),GURT);
    V f=g<0?P.fl:P.fr;u(t,kegel(o,{g*1.9f,3.2f,0},f+V{0,1.6f,0},1.5f,1.25f),FELL);float fu=fuss(o,f,g*.28f,1.05f);u(t,fu,HUF);u(t,std::max(fu-.15f,fabsf(o.y-f.y-2.35f)-.3f),GURT);}
  return t;}
static Tr dreizack(V p,bool oben){ // Spitze in +y, Laenge 16
  Tr t{1e9f,0};u(t,kegel(p,{0,-6.9f,0},{0,.6f,0},.62f,.62f),STAB);for(float y:{-6.2f,-4.4f,-1.2f})u(t,box(p,{0,y,0},{.85f,.28f,.85f},.15f),EISEN);
  V s=p;s.x=fabsf(p.x);float e=kegel(p,{0,.2f,0},{0,4.4f,0},.78f,.62f);e=smin(e,kegel(p,{0,4.4f,0},{0,7.2f,0},1.05f,.08f),.2f);e=smin(e,seil(s,{0,1.0f,0},{2.3f,1.5f,0},{2.55f,3.6f,0},.62f,.6f,.62f,.3f),.3f);e=smin(e,kegel(s,{2.5f,3.4f,0},{2.35f,5.9f,0},.85f,.08f),.2f);u(t,e,EISEN);return t;}
int main(int c,char**v){Bau B;B.F.pal=PAL;B.F.st=ST;
  B.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==FELL){float h=sinf(p.x*5.1f+sinf(p.y*3)*1.4f)*sinf(p.y*3.2f+p.z*4.3f);ueber(q,3,5,.25f,.75f,.28f*ss(.45f,.95f,h));
      if(g==1&&p.z>2){ueber(q,3,5,.35f,.75f,.7f*ss(.24f,.08f,fabsf(p.y-3.4f+.25f*fabsf(p.x)))*ss(1.6f,.9f,fabsf(p.x)));}}
    if(q.m==SCHN&&g==1&&p.z>4)ueber(q,3,5,.2f,.8f,.6f*ss(.16f,.06f,fabsf(p.y+.05f-.12f*p.x*p.x))*ss(1.4f,1,fabsf(p.x)));
    if(q.m==TUN&&g==2){float st=ss(.17f,.07f,fabsf(p.x-1.6f-.12f*p.y))*(p.z<0)*(p.y>4.8f);ueber(q,7,5,.5f,.9f,.7f*st);ueber(q,6,1,.3f,1,.8f*ss(.17f,.08f,fabsf(p.x-1.6f-.12f*p.y))*(p.z<0)*(p.y>4.8f)*(sinf(p.y*7)>.2f));}
    if(q.m==STAB)ueber(q,3,5,.2f,.8f,.5f*ss(.3f,.9f,sinf(p.y*3+p.x*2)));};
  const float Q=-1.05f,H=3.1416f;
  auto K=[&](const char*n,float y,float ox){B.bild(n,[=](V p){return kopfM(p,y<0);},y,ox,-.6f,16,16,.95f,-.16f,0,1);};K("K0",H,0);K("K1",0,0);K("K2",Q,.6f);
  auto L=[&](const char*n,Pose P,float y,float ox){B.bild(n,[=](V p){return leib(p,P);},y,ox,-6.6f,16,16,1,0,0,2);};
  V f0{-2.2f,0,.3f},f1{2.2f,0,.3f};
  L("V0",{{-5.6f,8.3f,2.4f},{5.6f,4.4f,1.8f},f0,f1},0,0);
  L("V1",{{-5.4f,12.0f,.4f},{5.6f,4.4f,1.8f},f0,f1},0,0);
  L("H0",{{-5.8f,6.6f,1.0f},{5.4f,4.4f,1.2f},{-2.2f,.0f,.6f},{2.2f,.8f,-1.5f}},H,0);
  L("H1",{{-5.6f,12.0f,.0f},{5.4f,4.4f,1.2f},f0,f1},H,0);
  L("S0",{{-4.2f,3.9f,3.2f},{3.4f,3.7f,3.8f},{-1.7f,0,.2f},{1.7f,0,.2f}},Q,0);
  L("S1",{{-4.4f,4.6f,2.4f},{4.6f,11.8f,-.6f},{-1.7f,0,1.6f},{1.7f,.2f,-1.4f}},Q,0);
  L("S2",{{-4.4f,4.6f,-1.6f},{3.0f,5.6f,5.2f},{-1.7f,.2f,-1.6f},{1.7f,0,1.6f}},Q,0);
  B.bild("T0",[](V p){return dreizack(rx(rz(p,-1.5708f),0),0);},0,0,0,16,8);B.bild("T1",[](V p){return dreizack(rx(p,KAM),1);},0,0.5f,0,8,16);
  alle(B.F,v[1]);}
