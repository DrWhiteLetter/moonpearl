// Bogen 019: gruene Messerwache mit Rundschild, Dolch und vergoldeten Schulterfluegeln
#include "wachen2_g.h"
static void fluegel(Tr&t,V o){V s=o;s.x=fabsf(o.x);V q=s-V{5.0f,10.3f,0};q.z*=.8f;
  float a=smin(kegel(q,{-.3f,-.6f,0},{1.6f,1.5f,0},1.25f,.85f),kegel(q,{1.6f,1.5f,0},{2.3f,3.4f,-.1f},.85f,.10f),.5f);u(t,a,X_GOLDHELL);u(t,smin(kegel(q,{-.9f,-.2f,.9f},{.2f,1.6f,1.0f},.95f,.6f),kegel(q,{.2f,1.6f,1.0f},{.5f,3.0f,.9f},.6f,.08f),.4f),X_GOLDHELL);}
static void dolch(Tr&t,V o,V g,V sp){V d=norm(sp-g);V q=o-g;float al=dot(q,d);V n=norm(cross(d,V{.25f,.2f,1}));V m=cross(n,d);float L=len(sp-g),b=fabsf(dot(q,n)),z=fabsf(dot(q,m));float br=.95f*std::min(1.f,(L-al)/1.6f);
  u(t,std::max(std::max(b*.9f+z*1.3f-br,-al),al-L)*.6f,X_STAHL);u(t,kegel(o,g-n*1.35f,g+n*1.35f,.42f,.42f),X_GOLDHELL);u(t,kegel(o,g-d*2.0f,g,.45f,.45f),W_LEDER);u(t,len(q+d*2.4f)-.6f,X_GOLDHELL);}
static void rund(Tr&t,V o,V m,float yaw,float r){V q=ry(o-m,-yaw);float rr=sqrtf(q.x*q.x+q.y*q.y*.84f),w=q.z+.075f*rr*rr;u(t,std::max(rr-r,fabsf(w)-.35f)*.8f,X_SCHILD);u(t,(sqrtf((rr-r)*(rr-r)+w*w)-.48f)*.9f,X_GOLDHELL);u(t,ell(q-V{0,0,.25f},{1.0f,1.0f,.75f}),X_GOLDHELL);
  for(int i=0;i<4;i++){float a=i*1.5708f;u(t,std::max(std::max(fabsf(q.x*cosf(a)-q.y*sinf(a)*.92f)-.22f,fabsf(w)-.5f),rr-r)*.8f,X_GOLDHELL);}}
int main(int c,char**v){Figur F;F.pal=PAL_R5;auto S=stoffe();S[W_SCHUH]={3,4,.0f,.25f,.5f,1.05f,.5f};S[W_LEDER]={3,3,0,0,.5f,1.05f,.4f};S[W_GOLD]={2,3,.35f,.0f,.75f,1.05f,1};S[X_GOLDHELL]={2,1,.0f,.35f,.68f,1.05f,1};S[X_STAHL]={6,1,.8f,1,.75f,1.05f,1};F.st=S.data();
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){dekoW(q,p,0,k);};
  V l1{-1.9f,.1f,1.4f},l2{-1.9f,.5f,-1.0f},r1{1.9f,.1f,1.4f},r2{1.9f,.5f,-1.0f};V eng{.25f,-1,-.5f},engl{-.25f,-1,-.5f};
  auto V0=[](Tr&t,V o){fluegel(t,o);rund(t,o,{-4.1f,6.0f,5.4f},-.25f,2.75f);dolch(t,o,{5.6f,4.3f,4.6f},{6.0f,.9f,5.6f});};
  Arm vl{{-4.3f,5.2f,3.2f},engl},vr{{5.0f,6.4f,3.6f},eng};
  rumpf(F,"V0",{0,vl,vr,l1,r2,V0,true},0);rumpf(F,"V1",{0,vl,vr,l2,r1,V0,true},0);
  auto S0=[](Tr&t,V o){fluegel(t,o);rund(t,o,{-3.8f,7.2f,5.1f},-.15f,2.7f);dolch(t,o,{3.0f,5.6f,5.6f},{2.2f,5.6f,10.2f});};
  Arm sl{{-4.0f,6.6f,3.6f}},sr{{3.3f,5.5f,3.9f}};
  rumpf(F,"S0",{QS,sl,sr,{-1.5f,.1f,.3f},{1.5f,.1f,.3f},S0,true},1.7f);rumpf(F,"S1",{QS,sl,sr,{-1.5f,.6f,-2.0f},{1.5f,.1f,1.8f},S0,true},1.7f);
  auto H0=[](Tr&t,V o){fluegel(t,o);rund(t,o,{-4.5f,7.0f,4.2f},-.3f,2.7f);dolch(t,o,{5.7f,8.9f,-1.9f},{6.1f,13.4f,-1.6f});};
  Arm hl{{-4.6f,7.0f,3.0f},engl},hr{{5.5f,6.4f,-1.4f},{.3f,-1,-.6f}};
  rumpf(F,"H0",{HI,hl,hr,l2,r1,H0,true},0);rumpf(F,"H1",{HI,hl,hr,l1,r2,H0,true},0);
  alle(F,v[1]);}
