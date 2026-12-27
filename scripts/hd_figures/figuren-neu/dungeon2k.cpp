// Kodongo (Bogen 042): gehoernter Feuerdrache mit Nackenkamm. Vorn, hinten, zwei Schritte seitlich, dazu die Spuckposen
#include "dungeon2_kern.h"
enum{K_NIX,K_SCHUPP,K_BAUCH,K_KAMM,K_HORN,K_AUGE,K_ZAHN,K_KRAL,K_MAUL,K_GLUT};
static const float PAL[16][3]={{0},{255,255,255},{148,49,24},{222,90,0},{255,172,41},{41,41,41},{238,131,106},{180,65,57}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.42f,.46f,1.08f,.5f},{7,6,.25f,1,.6f,1.08f,.3f},{7,6,.6f,1,.70f,1.28f,.8f},{4,1,.0f,.9f,.68f,1.05f,.8f},{1,1,0,0,.92f,1.06f,0},{1,4,.2f,.0f,.75f,1.04f,.6f},{4,1,.0f,.5f,.72f,1.05f,.7f},{5,2,.0f,.45f,.8f,1.0f,0},{3,4,.2f,1,1.0f,1.2f,.8f}};
struct Pose{float yaw;int schritt,maul;float nick;};
static Tr drache(V p,const Pose&P){Tr t{1e9f,0};V o=p,s=sx(p);
  // Leib, Schwanz
  float b=smin(ell(o-V{0,4.0f,-2.2f},{3.9f,3.5f,4.2f}),ell(o-V{0,4.6f,.6f},{3.2f,3.0f,2.8f}),1.2f);u(t,b,K_SCHUPP);u(t,std::max(ell(o-V{0,3.5f,-.6f},{3.2f,2.9f,4.0f})-.05f,-(o.z-1.4f)),K_BAUCH);
  u(t,kette(o,{{{0,3.9f,-5.0f},1.9f},{{1.5f,3.5f,-6.6f},1.35f},{{3.2f,4.6f,-6.9f},.95f},{{4.1f,7.2f,-6.0f},.15f}},.6f),K_SCHUPP);
  for(int i=0;i<4;i++){float z=-1.5f-i*1.75f,y=7.0f-i*1.15f-(i==3?.5f:0);u(t,kegel(o,{0,y,z},{0,y+2.1f-.2f*i,z-1.2f},.95f-.08f*i,.1f),K_KAMM);}
  // Beine
  for(int g=-1;g<=1;g+=2){float v=(P.schritt?1:-1)*g*(P.schritt<0?0:1);
    V f{g*2.9f,.0f,2.0f+v*.9f},h{g*3.4f,.0f,-3.4f-v*1.0f};float fh=v>0?.5f:0,hh=v<0?.5f:0;
    u(t,kette(o,{{{g*2.6f,4.4f,.8f},1.5f},{{g*3.4f,2.5f,1.2f+v*.5f},1.15f},{f+V{0,.9f+fh,0},1.05f}},.4f),K_SCHUPP);
    u(t,smin(ell(o-V{g*3.0f,3.4f,-3.0f},{1.7f,2.5f,2.4f}),kegel(o,{g*3.6f,2.0f,-3.4f},h+V{0,.9f+hh,.2f},1.2f,1.1f),.6f),K_SCHUPP);
    for(auto&q:{f+V{0,fh,0},h+V{0,hh,.6f}}){V z=o-q;u(t,std::max(ell(z-V{0,.6f,.5f},{1.4f,.85f,1.6f}),-z.y),K_SCHUPP);for(int i=-1;i<=1;i++)u(t,kegel(z,{i*.85f,.5f,1.6f},{i*1.0f,.15f,2.7f},.46f,.10f),K_KRAL);}}
  // Kopf: lange Schnauze, Nasenhorn, langer Nackenkamm nach hinten oben
  V k=rx(o-V{0,6.2f,2.2f},P.nick);V ks=sx(k);
  float sk=smin(ell(k-V{0,.6f,.8f},{3.1f,2.5f,2.9f}),ell(k-V{0,-.2f,3.4f},{2.4f,1.55f,2.6f}),1.0f);
  sk=smin(sk,kette(k,{{{0,1.4f,0},2.7f},{{0,4.0f,-2.4f},2.3f},{{0,6.4f,-4.6f},1.35f}},.8f),1.0f);sk=smin(sk,kegel(ks,{.9f,1.6f,3.2f},{2.7f,2.4f,1.5f},.65f,.55f),.4f);u(t,sk,K_SCHUPP);
  u(t,kette(ks,{{{2.2f,2.2f,-.4f},.75f},{{2.6f,4.0f,-2.4f},.6f},{{2.3f,6.0f,-4.2f},.15f}},.3f),K_KAMM);   // Kammsaum
  for(int i=0;i<3;i++)u(t,kegel(k,{0,4.0f+i*1.25f,-.2f-i*1.4f},{0,5.5f+i*1.2f,-.6f-i*1.5f},.6f,.1f),K_KAMM);
  float of=P.maul?1.9f:0;u(t,smin(ell(k-V{0,-1.7f-of*.8f,2.6f},{2.1f,.95f,2.7f}),ell(ks-V{1.7f,-1.0f-of*.4f,.4f},{1.2f,1.3f,1.6f}),.8f),K_BAUCH);
  if(P.maul){u(t,ell(k-V{0,-1.6f,2.2f},{2.0f,1.4f,2.4f}),K_MAUL);u(t,ell(k-V{0,-2.0f,4.0f},{1.45f,1.05f,1.6f}),K_GLUT);}
  for(float x:{.75f,1.75f})u(t,kegel(ks,{x,-1.0f,5.2f-.6f*x},{x*1.03f,-2.2f,5.5f-.6f*x},.40f,.07f),K_ZAHN);if(P.maul)u(t,kegel(ks,{1.5f,-2.7f,4.0f},{1.5f,-1.6f,4.3f},.36f,.07f),K_ZAHN);
  u(t,kette(k,{{{0,.9f,5.0f},.95f},{{0,2.6f,5.7f},.72f},{{0,4.5f,5.5f},.10f}},.2f),K_HORN);
  u(t,ell(ks-V{1.75f,1.05f,2.35f},{1.3f,1.2f,1.2f}),K_AUGE);
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y,z=p.z;
    if(q.m==K_SCHUPP){float a=x*1.0f+(fabsf(n.x)>.6f?z:0)*.9f,r=ges>=2000?y*1.25f+z*.2f:(y*.8f-z*.55f)*1.2f;int zi=(int)floorf(r+40);float ph=fr(a*.75f+(zi&1)*.5f)-.5f,b=fr(r)-1.7f*ph*ph;ueber(q,2,7,.12f,.95f,.55f*linie(b,.2f));ueber(q,6,1,.12f,1.02f,.2f*ss(.2f,.45f,b)*ss(.8f,.45f,b)*k);ueber(q,2,7,.3f,.9f,.5f*ss(.45f,.1f,k));}
    if(q.m==K_BAUCH)ueber(q,2,7,.3f,1,.5f*linie(fr((y+z*.6f)*.75f)-.5f,.09f));
    if(q.m==K_HORN)ueber(q,3,4,.3f,.95f,.45f*ss(.5f,.9f,sinf(y*5)));
    if(q.m==K_AUGE){V o=rx(p-V{0,6.2f,2.2f},(ges%1000)/100.f-1);bool se=ges>1000&&ges<2000;float X=se?-(o.z-2.75f):fabsf(o.x)-2.1f,Y=o.y-1.0f;ueber(q,5,5,0,1,ei(X,Y,.12f,-.15f,.38f,.70f));ueber(q,7,5,.5f,.7f,ss(-.08f,.1f,Y-(se?.55f+.35f*X:.42f+.45f*X)));}
    if(q.m==K_GLUT)ueber(q,1,4,.3f,1.1f,.8f*ei(x,y,0,3.9f,.9f,.7f,.6f));};
  auto T=[&](const char*n,Pose P,float ox,float oy){const float S=.90f,B=P.yaw<0?1.f:1.24f;F.teile.push_back({n,[=](V p){p.x/=B;return skal(drache(ry(p*(1/S),-P.yaw),P),S);},[=](V p){p.x/=B;return ry(p*(1/S),-P.yaw);},ox,oy,(int)roundf((P.nick+1)*100)+(P.yaw<0?1000:P.yaw>3?2000:0)});};
  const float H=3.1416f,Q=-1.25f;T("V",{0,1,0,.10f},0,-4.6f);T("VS",{0,1,1,.28f},0,-4.6f);T("H",{H,1,0,.10f},0,-6.2f);T("HS",{H,1,1,.42f},0,-6.2f);
  T("S0",{Q,1,0,.0f},-.3f,-5.9f);T("S1",{Q,0,0,.0f},-.3f,-6.1f);T("SS",{Q,1,1,.25f},-.3f,-5.9f);alle(F,v[1]);}
