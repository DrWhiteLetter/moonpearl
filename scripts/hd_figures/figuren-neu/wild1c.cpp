// Schlosser, Toppo, Felswesen, Armos-Statue
#include "wild1_h.h"
enum{N_,HAUT,HAAR,BART,ROCK,AERM,GURT,HOSE,SCHLU};
static const St SL={{5,5,0,0,1,1,0},{3,4,.50f,1,.88f,1.08f,0},{5,3,.0f,.09f,.75f,1.25f,.35f},{5,3,.10f,.50f,.8f,1.05f,.1f},{7,6,.0f,.6f,.62f,1.03f,.1f},{2,1,.0f,.25f,.60f,1.05f,.1f},{3,3,0,0,.4f,.9f,.4f},{7,7,0,0,.45f,.85f,0},{2,1,.1f,.5f,.8f,1.2f,1.4f}};
static Tr slk(V p){TR;V s=p;s.x=fabsf(p.x); // Kopf: struppiges schwarzes Haar, Koteletten, Bart
  float g=smin(eb(p,{0,-.6f,0},4.7f,4.7f,4.6f),eb(p,{0,-3.0f,1.1f},3.9f,2.5f,3.6f),1.2f);g=smin(g,eb(p,{0,-2.6f,4.9f},.75f,.6f,.7f),.5f);g=smin(g,eb(s,{5.1f,-1.5f,-.2f},1.0f,1.3f,.8f),.4f);u(t,g,HAUT);
  float h=std::max(eb(p,{0,.6f,-.5f},5.4f,5.6f,5.2f),-(p.y-1.2f)-3.2f*ss(.8f,-.6f,p.z));h=std::max(h,(p.z-2.f)-std::max(0.f,p.y-1.6f)*2.2f);
  static const Straehne F[]={{{.2f,5.2f,2.6f},{1.6f,3.4f,4.6f},{2.6f,1.2f,4.9f},1.2f},{{1.4f,5.0f,2.0f},{3.3f,3.0f,3.9f},{4.2f,.4f,3.6f},1.25f},{{0,5.4f,2.8f},{.35f,3.8f,4.9f},{.7f,1.7f,5.3f},1.0f},{{3.4f,3.6f,.6f},{5.0f,1.2f,1.0f},{5.5f,-1.4f,1.4f},1.1f},{{3.0f,5.2f,-.4f},{4.7f,4.4f,-.6f},{6.3f,3.9f,-.8f},1.1f}};
  for(auto&a:F)h=smin(h,str(s,a),.15f);h=smin(h,str(p,{{.3f,5.0f,0},{1.2f,6.4f,.2f},{2.6f,7.1f,.3f},1.0f}),.4f);h=smin(h,str(p,{{-.6f,5.0f,0},{-1.4f,6.2f,.2f},{-2.9f,6.6f,.3f},1.0f}),.4f);u(t,h,HAAR);
  float b=std::max(eb(p,{0,-4.0f,1.4f},4.35f,2.75f,3.9f),p.y+2.9f-.16f*p.x*p.x);b=std::max(b,1.0f-p.z);for(int i=0;i<4;i++)b=smin(b,kegel(s,{.5f+i*1.1f,-5.2f+.25f*i,4.2f-i*.5f},{.4f+i*1.15f,-6.9f+.5f*i,4.3f-i*.5f},.8f,.12f),.25f);u(t,b,BART);
  u(t,smin(kegel(s,{.25f,-3.35f,5.1f},{1.7f,-3.6f,4.7f},.7f,.55f),kegel(s,{1.7f,-3.6f,4.7f},{2.9f,-4.5f,4.0f},.55f,.12f),.3f),HAAR);return t;}
static Tr slb(V p){TR;V s=p;s.x=fabsf(p.x); // sitzt im Schneidersitz, Haende auf den Knien
  float r=smin(eb(p,{0,2.6f,0},4.4f,4.6f,3.2f),eb(p,{0,-1.6f,0},4.6f,2.6f,3.2f),1.0f)+.08f*sinf(p.x*2.6f+p.y);u(t,r,ROCK);
  u(t,std::max(r-.22f,fabsf(p.y+1.3f)-.65f)*.85f,GURT);u(t,std::max(std::max(fabsf(p.x)-.85f,fabsf(p.y+1.3f)-.8f),fabsf(p.z-3.5f)-.5f)-.1f,SCHLU);
  // Schluesselbund am Guertel
  V k=p-V{2.6f,-2.5f,3.7f};u(t,ring(k,.65f,.2f),SCHLU);u(t,kegel(k,{.1f,-.6f,0},{.35f,-2.0f,.2f},.22f,.22f),SCHLU);u(t,kegel(k,{.35f,-1.9f,.2f},{.95f,-1.8f,.2f},.2f,.2f),SCHLU);
  u(t,smin(kegel(s,{1.6f,-3.0f,.8f},{5.0f,-3.9f,2.0f},1.8f,1.7f),kegel(s,{5.0f,-3.9f,2.0f},{1.2f,-5.6f,3.4f},1.7f,1.3f),.6f),HOSE);
  u(t,smin(eb(s,{1.6f,-5.7f,4.0f},1.9f,1.0f,1.2f),kegel(s,{.4f,-5.7f,4.6f},{2.4f,-5.7f,4.4f},.7f,.7f),.4f),HAUT);
  u(t,kegel(s,{4.4f,3.6f,.4f},{6.0f,.6f,1.2f},1.55f,1.45f),AERM);u(t,kegel(s,{6.0f,.6f,1.2f},{5.4f,-1.6f,2.6f},1.4f,1.35f),AERM);u(t,ring(rx(s-V{5.4f,-1.7f,2.7f},1.3f),.95f,.42f),GURT);
  float hd=eb(s,{5.2f,-2.9f,3.3f},1.35f,1.2f,1.2f);for(int i=0;i<3;i++)hd=smin(hd,kegel(s,{4.6f+i*.7f,-3.1f,4.0f},{4.5f+i*.75f,-4.1f,4.4f},.5f,.4f),.15f);u(t,hd,HAUT);
  u(t,std::max(eb(p,{0,5.6f,1.6f},2.0f,2.4f,2.4f),-(p.z-1.f)),HAUT);return t;}
static void sld(Probe&q,V p,V n,float k,bool kopf){float x=p.x,y=p.y;
  if(kopf&&q.m==HAUT&&p.z>1.2f){for(int s=-1;s<=1;s+=2){auge(q,p,{s*1.95f,-1.2f,1.1f,1.05f,3,-s*.12f,.05f,-.12f,.72f});float X=(x-s*2.0f)*s,Y=y-.75f+.16f*X*X-.12f*X;ueber(q,5,3,.1f,.9f,ss(.55f,.32f,fabsf(Y))*ss(1.7f,1.3f,fabsf(X)));ueber(q,3,3,0,.8f,.45f*ss(.2f,.08f,fabsf(y+2.75f+.25f*(X-.2f)))*ss(.9f,.6f,fabsf(X)));ueber(q,3,6,.5f,1,.35f*ei(x,y,s*3.2f,-2.7f,1.0f,.7f,.6f));}ueber(q,3,3,0,.85f,.5f*ei(x,y,.15f,-2.95f,.55f,.18f));}
  if(q.m==HAAR){float g=.5f+.5f*sinf(atan2f(x,p.z+6)*20+p.y*.7f);float gl=ss(.62f,.95f,n.y)*ss(.2f,.9f,g);ueber(q,5,1,.5f,1.0f,.65f*gl*(y>1));ueber(q,5,6,.3f,.9f,.35f*ss(.7f,1,g)*k);}
  if(q.m==BART){float g=sinf(x*5.5f+sinf(y*2));ueber(q,3,5,.25f,mixf(.6f,1,k),.55f*ss(.3f,.95f,g));ueber(q,7,5,.2f,.9f,ss(.3f,.14f,fabsf(y+4.75f-.08f*x*x))*ss(1.25f,.95f,fabsf(x)));}
  if(!kopf&&q.m==ROCK){ueber(q,7,5,.35f,.8f,.7f*ss(.16f,.06f,fabsf(x))*(y>-1)*(p.z>0));for(float yy:{2.6f,.6f})ueber(q,2,1,.3f,1.1f,ei(x,y,.6f,yy,.36f,.36f)*(p.z>0));ueber(q,6,1,.35f,1,.8f*ss(.24f,.12f,fabsf(fabsf(x)-(y-1.4f)*.62f-.5f))*(y>1.2f)*(p.z>0));}
  if(q.m==AERM)ueber(q,3,5,.2f,.8f,.55f*ss(.2f,.08f,fabsf(fabsf(y-1.6f)-.35f)));}
// ---- Toppo ----
enum{T_FELL=1,T_BAU,T_OHR,T_PFO,T_AUG,T_NAS,T_ZAHN,T_KRAL};
static const St TO={{5,5,0,0,1,1,0},{7,6,.0f,.55f,.60f,1.10f,.2f},{6,1,.05f,.65f,.75f,1.02f,.1f},{2,4,.05f,.45f,.65f,1.05f,0},{3,4,.25f,1,.7f,1.05f,.1f},{1,1,0,0,.8f,1,.4f},{2,2,0,0,.7f,1.1f,1},{1,1,0,0,.8f,1,0},{1,1,0,0,.8f,1,0}};
static Tr toppo(V p){TR;V s=p;s.x=fabsf(p.x);
  float r=smin(eb(p,{0,-2.6f,0},3.7f,3.4f,3.2f),eb(p,{0,1.0f,.9f},4.1f,3.2f,3.4f),1.0f);for(int i=0;i<3;i++)r=smin(r,kegel(s,{3.0f,1.0f-i*1.1f,1.0f},{5.0f-i*.35f,.7f-i*1.35f,.9f},1.0f,.12f),.3f);
  V e=s-V{1.9f,3.2f,0};float oh=smin(kegel(e,{0,0,0},{1.9f,2.6f,0},1.0f,1.35f),kegel(e,{1.9f,2.6f,0},{4.6f,3.9f,0},1.35f,.25f),.5f);r=smin(r,oh,.5f);u(t,r,T_FELL);
  u(t,smin(kegel(e,{.7f,.8f,.95f},{2.0f,2.5f,1.1f},.35f,.65f),kegel(e,{2.0f,2.5f,1.1f},{3.6f,3.4f,.8f},.65f,.15f),.4f),T_OHR);
  u(t,eb(p,{0,-3.0f,1.9f},2.5f,2.4f,1.8f),T_BAU);u(t,smin(eb(s,{.85f,-.7f,3.7f},1.2f,.85f,.9f),eb(p,{0,-1.3f,3.4f},1.1f,.7f,.9f),.3f),T_BAU);u(t,eb(p,{0,.1f,4.5f},.6f,.42f,.4f),T_NAS);
  u(t,kasten(s-V{.38f,-1.65f,4.3f},{.36f,.6f,.2f},.1f),T_ZAHN);u(t,eb(s,{1.75f,1.25f,3.3f},1.25f,1.35f,1.0f),T_AUG);
  // erhobene Pfoten
  u(t,kette(s,{V{3.0f,-1.6f,.8f},V{5.4f,-2.2f,1.2f},V{6.2f,.0f,1.5f}},1.0f,.95f),T_FELL);float pf=eb(s,{6.3f,1.2f,1.6f},1.25f,1.3f,1.1f);for(int i=-1;i<=1;i++)pf=smin(pf,kegel(s,{6.3f+i*.65f,1.7f,1.8f},{6.25f+i*.75f,2.5f,2.0f},.5f,.38f),.1f);u(t,pf,T_PFO);
  // Laeufe
  u(t,eb(s,{2.7f,-4.6f,1.0f},1.9f,1.7f,1.8f),T_FELL);float fu=eb(s,{3.5f,-6.1f,2.2f},1.9f,1.0f,1.7f);u(t,fu,T_PFO);return t;}
static Tr toppo2(V p){TR; // Kopfsprung, linkes Ohr steht hoch
  float r=smin(eb(p,P(8.4f,9.4f),4.7f,4.2f,3.8f),eb(p,P(8.6f,5.2f,1.2f),4.2f,3.5f,3.4f),1.2f);for(int i=0;i<3;i++)r=smin(r,kegel(p,P(12.0f,5.4f+i*1.6f,.6f),P(13.8f,5.6f+i*1.9f,.5f),1.0f,.12f),.3f);
  r=smin(r,smin(kegel(p,P(5.4f,4.0f,.4f),P(3.7f,1.9f,.4f),1.4f,1.5f),kegel(p,P(3.7f,1.9f,.4f),P(2.1f,.9f,.4f),1.3f,.3f),.5f),.5f);r=smin(r,smin(kegel(p,P(11.0f,3.6f,-.4f),P(12.8f,3.2f,-.4f),1.2f,1.1f),kegel(p,P(12.8f,3.2f,-.4f),P(14.6f,4.6f,-.4f),1.0f,.3f),.5f),.4f);u(t,r,T_FELL);
  u(t,kegel(p,P(5.0f,3.4f,1.6f),P(3.2f,1.6f,1.6f),.45f,.4f),T_OHR);
  u(t,eb(p,P(8.4f,10.4f,2.3f),3.1f,2.3f,1.8f),T_BAU);u(t,smin(eb(p,P(7.5f,6.9f,3.9f),1.2f,.85f,.9f),eb(p,P(9.2f,6.9f,3.9f),1.2f,.85f,.9f),.3f),T_BAU);u(t,eb(p,P(8.35f,6.1f,4.7f),.6f,.42f,.4f),T_NAS);
  for(int s=-1;s<=1;s+=2){u(t,eb(p,P(8.4f+s*1.8f,4.9f,3.6f),1.25f,1.3f,1.0f),T_AUG);u(t,kette(p,{P(8.4f+s*3.6f,9.0f,1.4f),P(8.4f+s*5.4f,8.6f,1.8f),P(8.3f+s*6.0f,7.4f,2.0f)},1.1f,.9f),T_FELL);u(t,eb(p,P(8.3f+s*6.0f,6.6f,2.1f),1.15f,1.25f,1.0f),T_PFO);
    float fu=smin(eb(p,P(8.4f+s*3.6f,12.8f,2.0f),2.6f,1.35f,1.8f),eb(p,P(8.4f+s*5.2f,12.0f,1.9f),1.2f,1.1f,1.2f),.4f);u(t,fu,T_PFO);u(t,eb(p,P(8.4f+s*3.2f,14.2f,.8f),2.1f,1.1f,1.4f),T_FELL);for(int i=0;i<3;i++)u(t,kegel(p,P(8.4f+s*(2.6f+i),13.4f,3.4f),P(8.4f+s*(2.6f+i),14.1f,3.7f),.32f,.12f),T_KRAL);}
  u(t,kasten(p-P(8.4f,8.0f,4.4f),{.65f,.6f,.2f},.1f),T_ZAHN);return t;}
static void tod(Probe&q,V p,V n,float k,float mx,float ey,bool zwei){float x=p.x-mx,y=p.y;
  if(q.m==T_AUG)for(int s=-1;s<=1;s+=2)auge(q,p,{mx+s*1.75f,ey,1.15f,1.25f,2,-s*.2f,-.1f,.35f,.6f},mx);
  if(q.m==T_FELL){float f=sinf(p.x*3.2f+sinf(y*2.3f))*sinf(y*4.0f+p.x);ueber(q,6,1,.1f,mixf(.6f,1,k),.45f*ss(.45f,.95f,f));}
  if(q.m==T_ZAHN)ueber(q,5,5,0,1,ss(.14f,.05f,fabsf(x)));if(q.m==T_PFO)ueber(q,3,5,.2f,.8f,0);
  if(q.m==T_BAU&&p.z<3.2f&&!zwei)ueber(q,6,7,.3f,.9f,.4f*ss(.4f,.9f,sinf(y*4.5f+.3f*x*x)));}
// ---- Felswesen: Echse mit Muschelohren ----
enum{D_HAUT=1,D_BAU,D_OHR,D_OHRI,D_AUG,D_KRAL,D_NARB};
static const St DR={{5,5,0,0,1,1,0},{3,4,.05f,.95f,.62f,1.05f,.3f},{7,6,.3f,1,.75f,1.08f,.2f},{1,1,0,0,.72f,1.0f,.2f},{2,1,.0f,.25f,.75f,1.03f,0},{1,1,0,0,.8f,1,.4f},{1,4,.3f,0,.8f,1,.2f},{3,5,.3f,.1f,.7f,1,0}};
static Tr dr(V p,int f){TR;float d=f?.7f:0;auto Q=[&](float x,float y,float z=0){return P(x,y,z);};float hy=f?.9f:0; // Blick nach links
  float r=smin(kegel(p,Q(8.4f,6.0f+hy),Q(8.2f,10.6f),2.7f,3.1f),eb(p,Q(8.6f,11.4f),3.6f,2.7f,2.9f),1.f);r=smin(r,kette(p,{Q(10.6f,12.0f,-.4f),Q(12.8f,13.0f,-.6f),Q(14.2f-d*.5f,12.2f,-.6f)},1.5f,.35f),.6f);
  float ko=smin(eb(p,Q(8.1f,4.6f+hy,.4f),3.9f,3.4f,3.4f),smin(kegel(p,Q(5.6f,5.2f+hy,.8f),Q(2.6f,5.6f+hy,1.0f),2.3f,1.45f),kegel(p,Q(5.0f,3.6f+hy,.8f),Q(3.0f,4.4f+hy,1.0f),1.5f,.9f),.5f),1.0f);r=smin(r,ko,.8f);
  for(int i=0;i<3;i++)r=smin(r,kegel(p,Q(9.0f+i*1.4f,1.9f+i*1.7f+hy*.7f,0),Q(10.4f+i*1.5f,.9f+i*2.0f+hy*.7f,0),.9f,.12f),.25f);u(t,r,D_HAUT);
  u(t,eb(p,Q(6.7f,10.6f,1.4f),2.2f,2.7f,2.1f),D_BAU);
  // Faecherohr
  V o=p-Q(11.0f,6.2f+hy,2.0f);float w=1e9f;static const float T[][2]={{2.0f,-5.2f},{3.1f,-3.2f},{3.4f,-.8f},{2.6f,1.6f}};for(auto&a:T)w=smin(w,kegel(o,{0,0,0},{a[0],-a[1]*.95f,-.3f},.8f,.42f),.3f);u(t,w,D_OHR);for(int i=0;i<3;i++){V m{(T[i][0]+T[i+1][0])*.42f,-(T[i][1]+T[i+1][1])*.42f,.05f};u(t,kegel(o,{.4f,0,.2f},m,.55f,.55f),D_OHRI);}
  u(t,eb(p,Q(6.2f,4.3f+hy,3.5f),1.35f,1.5f,.8f),D_AUG);
  // Arme, Beine
  u(t,kette(p,{Q(7.4f,9.0f,2.6f),Q(5.6f,10.6f,3.0f),Q(4.4f+d,9.2f,3.2f)},1.05f,.75f),D_HAUT);for(int i=0;i<3;i++)u(t,kegel(p,Q(4.4f+d,9.2f,3.2f),Q(3.3f+d+i*.4f,8.4f+i*.8f,3.3f),.4f,.16f),D_KRAL);
  u(t,smin(kegel(p,Q(9.4f,11.6f,2.0f),Q(8.2f+d,13.6f,2.4f),1.8f,1.2f),kegel(p,Q(8.4f+d,13.9f,2.5f),Q(5.8f+d,14.3f,2.8f),1.05f,.85f),.5f),D_HAUT);for(int i=0;i<3;i++)u(t,kegel(p,Q(5.8f+d,14.2f,2.7f+i*.5f),Q(4.6f+d,14.0f+i*.35f,2.8f+i*.5f),.42f,.14f),D_KRAL);
  u(t,kegel(p,Q(7.0f,12.8f,-.6f),Q(6.0f-d*2,14.0f,-.5f),1.2f,.8f),D_HAUT);return t;}
static Tr drv(V p,bool hint){TR;V s=p;s.x=fabsf(p.x);float z=hint?-1:1;
  float r=smin(eb(p,{0,-3.0f,0},4.0f,3.4f,3.2f),eb(p,{0,2.2f,.6f},4.6f,3.9f,3.8f),1.0f);if(!hint)r=smin(r,eb(p,{0,.4f,3.2f},2.8f,1.9f,2.2f),.9f);for(int i=0;i<3;i++)r=smin(r,kegel(p,{0,5.6f-i*2.6f*(hint?1:.4f),hint?2.0f+i*.8f:1.0f+i*.9f},{0,7.0f-i*2.6f*(hint?1:.4f),hint?1.6f+i*.8f:.6f+i},.8f,.12f),.25f);
  if(hint)r=smin(r,kette(p,{V{0,-3.4f,2.6f},V{1.4f,-5.6f,3.4f},V{-.6f,-6.6f,3.6f}},1.5f,.35f),.5f);u(t,r,D_HAUT);if(!hint)u(t,eb(p,{0,-3.4f,2.0f},2.4f,2.5f,1.8f),D_BAU);
  V o=s-V{3.7f,2.8f,hint?1.8f:.2f};float w=1e9f;static const float T[][2]={{1.6f,3.9f},{3.3f,2.8f},{3.8f,.8f},{2.6f,-1.6f}};for(auto&a:T)w=smin(w,kegel(o,{0,0,0},{a[0],a[1],-.3f},.8f,.38f),.3f);u(t,w,D_OHR);for(int i=0;i<3;i++)u(t,kegel(o,{.4f,.2f,.2f},{(T[i][0]+T[i+1][0])*.42f,(T[i][1]+T[i+1][1])*.42f,.1f},.5f,.5f),D_OHRI);
  if(!hint)u(t,eb(s,{2.1f,2.5f,3.9f},1.4f,1.6f,.8f),D_AUG);
  u(t,kette(s,{V{3.2f,-1.4f,1.0f},V{5.3f,-2.6f,1.6f},V{5.2f,-.9f,2.2f}},1.1f,.8f),D_HAUT);for(int i=-1;i<=1;i++)u(t,kegel(s,{5.2f,-.8f,2.3f},{5.2f+i*.7f,.5f,2.4f},.4f,.15f),D_KRAL);
  float dx=0;(void)dx;(void)z;u(t,smin(eb(s,{3.0f,-5.0f,.8f},1.9f,1.7f,1.9f),eb(s,{3.5f,-6.2f,2.0f},1.8f,.9f,1.6f),.5f),D_HAUT);if(!hint)for(int i=-1;i<=1;i++)u(t,kegel(s,{3.6f+i*.9f,-6.4f,3.2f},{3.7f+i*1.0f,-7.0f,3.6f},.4f,.14f),D_KRAL);return t;}
static void drd(Probe&q,V p,V n,float k,int art,float hy){float x=p.x,y=p.y;
  if(q.m==D_AUG){if(art==0){V c=P(6.2f,4.3f+hy);auge(q,p,{c.x,c.y,1.25f,1.4f,3,-.25f,-.1f,0,.58f});float Y=y-c.y-.75f-.35f*(x-c.x);ueber(q,3,5,.3f,.9f,ss(-.05f,.1f,Y));}else for(int s=-1;s<=1;s+=2)auge(q,p,{s*2.1f,2.5f,1.3f,1.5f,3,-s*.2f,-.15f,.4f,.58f});}
  if(q.m==D_HAUT){float f=sinf(x*4.2f+sinf(y*2.f)*.8f)*sinf(y*4.4f);ueber(q,3,5,.12f,mixf(.6f,.95f,k),.45f*ss(.45f,.85f,f));
    if(art==0){V c=P(3.4f,6.5f+hy);ueber(q,5,5,0,.8f,ss(.24f,.1f,fabsf(y-c.y-.10f*(x-c.x)*(x-c.x)*.4f))*ss(2.4f,2.0f,fabsf(x-c.x-1.0f))*(p.z>.5f));V m=P(1.9f,4.9f+hy);ueber(q,5,5,0,.8f,ei(x,y,m.x,m.y,.3f,.24f));}
    if(art==1){ueber(q,5,5,0,.8f,ss(.24f,.1f,fabsf(y+.55f-.10f*x*x))*ss(2.3f,1.9f,fabsf(x))*(p.z>3));for(int s=-1;s<=1;s+=2)ueber(q,5,5,0,.8f,ei(x,y,s*.6f,1.0f,.26f,.22f)*(p.z>3));}}
  if(q.m==D_BAU)ueber(q,7,7,0,.9f,.6f*ss(.3f,.12f,fabsf(sinf(y*2.6f))));}
// Versteinert: kauernde Steinfigur
static Tr stein(V p){TR;V s=p;s.x=fabsf(p.x);float r=smin(eb(p,{0,3.2f,.6f},4.3f,3.7f,3.6f),eb(p,{0,-3.0f,0},5.0f,3.9f,3.6f),.8f);r=smin(r,smin(eb(s,{4.6f,1.6f,1.0f},2.3f,1.5f,1.8f),kegel(s,{5.4f,1.6f,1.0f},{6.6f,3.4f,.6f},1.0f,.4f),.4f),.35f);
  r=smin(r,eb(p,{0,.9f,3.2f},2.6f,1.4f,1.6f),.4f);r=smin(r,smin(eb(s,{3.6f,-4.6f,2.4f},2.6f,2.1f,2.0f),eb(s,{2.0f,-1.8f,3.4f},1.6f,1.2f,1.2f),.3f),.3f);for(int i=0;i<2;i++)r=smin(r,kegel(p,{0,6.0f-i,1.0f+i},{0,7.0f-i*.6f,.9f+i},.8f,.3f),.3f);
  r+=.13f*flecken(p,2.4f)+.10f*fabsf(sinf(p.x*1.7f+p.y*2.1f));u(t,r*.8f,1);return t;}
// ---- Armos-Statue 16x32 ----
enum{A_ST=1,A_ST2,A_HORN,A_ROT,A_KR,A_KL,A_GR,A_SOC,A_VIS};
static const St AR={{5,5,0,0,1,1,0},{7,6,.0f,.85f,.60f,1.08f,.4f},{7,6,.45f,1,.62f,1.18f,.3f},{6,1,.0f,.6f,.7f,1.05f,.6f},{3,4,.0f,.12f,.6f,1.12f,.8f},{1,1,0,0,.8f,1.02f,.4f},{4,1,.35f,.98f,.95f,1.03f,1.2f},{3,2,.0f,.5f,.65f,1.1f,.6f},{7,6,.1f,1.0f,.6f,1.08f,.2f},{5,5,0,0,.4f,.7f,0}};
static Tr armos(V p){TR;auto Q=[](float x,float y,float z=0){return P(x,y,z,16,32);};V s=p;s.x=fabsf(p.x);
  // Sockel
  V b=p-Q(8,27.3f);float R=sqrtf(b.x*b.x+b.z*b.z*1.3f);V bb=rx(b,-KAM);R=sqrtf(bb.x*bb.x+bb.z*bb.z);u(t,std::max(R-6.9f,fabsf(bb.y)-1.05f)*.9f-.15f,A_SOC);u(t,std::max(R-6.1f,fabsf(bb.y-1.3f)-.8f)*.9f-.15f,A_ST);
  // Beine, Waffenrock, Brust
  u(t,kegel(s,V{2.1f,-6.2f,.3f},V{2.4f,-10.6f,.8f},1.7f,1.6f),A_ST);u(t,eb(s,{2.6f,-11.0f,1.8f},1.9f,1.1f,2.0f),A_ST2);
  float w=atan2f(p.x,p.z+.001f);u(t,kegel({p.x,p.y,p.z*1.1f},{0,-2.6f,0},{0,-6.4f,0},3.7f,4.4f)+.18f*sinf(w*8)+0,A_ST);float br=smin(eb(p,{0,.4f,0},4.5f,3.7f,3.4f),eb(s,{1.7f,1.4f,2.2f},1.9f,1.7f,1.5f),.5f);u(t,br,A_ST2);
  // Schultern, Helm
  for(int g=-1;g<=1;g+=2){V c{g*4.9f,2.9f,.4f};float sc=eb(p,c,2.5f,2.0f,2.3f);u(t,sc,A_ST);u(t,std::max(sc-.22f,fabsf(p.y-c.y+.9f)-.3f)*.85f,A_ST2);u(t,kegel(p,c+V{g*.3f,1.0f,0},c+V{g*1.0f,3.0f,.2f},.7f,.15f),A_HORN);}
  float he=smin(eb(p,{0,6.4f,.8f},4.2f,4.5f,4.1f),eb(p,{0,4.4f,2.0f},3.2f,2.6f,3.0f),.8f);u(t,he,A_ST);u(t,std::max(he-.3f,fabsf(p.x)-.65f)*.85f,A_ST2);u(t,std::max(he-.25f,fabsf(p.y-7.6f+.14f*p.x*p.x*.4f)-.5f)*.8f,A_ST2);
  float sl=std::max(he-.10f,std::max(fabsf(p.y-5.5f-.18f*s.x)-.75f,fabsf(s.x-1.9f)-1.35f));if(p.z>1)u(t,sl*.8f,A_VIS);
  u(t,kegel(p,{0,6.8f,4.9f},{0,3.2f,5.2f},.65f,.95f),A_ST2);
  u(t,smin(kegel(s,{3.6f,8.0f,.4f},{5.7f,9.6f,.5f},1.35f,1.2f),kegel(s,{5.7f,9.6f,.5f},{6.0f,14.2f,.8f},1.2f,.22f),.8f),A_HORN);u(t,ring(ry(rz(s-V{4.0f,8.3f,.4f},-.6f),1.5708f),1.2f,.4f),A_ST);
  // Schwertarm rechts, Klinge nach oben
  V h=Q(13.2f,21.6f,4.6f);u(t,kette(p,{V{5.4f,1.8f,.6f},Q(13.6f,18.8f,2.0f),h},1.4f,1.3f),A_ST);u(t,eb(p,h,1.4f,1.3f,1.3f),A_ST2);
  V o=p-Q(13.1f,14.0f,4.8f);u(t,std::max(fabsf(o.x)+fabsf(o.z)*1.2f-1.25f*ss(6.6f,4.2f,o.y),fabsf(o.y)-6.0f)*.7f-.05f,A_KL);u(t,kegel(p,Q(11.3f,20.2f,4.8f),Q(14.9f,20.2f,4.8f),.6f,.6f),A_GR);u(t,kegel(p,Q(13.1f,20.2f,4.8f),Q(13.1f,24.0f,4.8f),.42f,.42f),A_GR);u(t,ku(p,Q(13.1f,24.3f,4.8f),.75f),A_GR);
  // Schild links
  V c=p-Q(4.6f,21.6f,5.2f);float e2=std::max(std::max(fabsf(c.x)-3.4f,fabsf(c.y)-5.4f),fabsf(c.x)*.80f+(-c.y-5.4f)*.6f-1.2f);auto Z=[&](float in,float z){return std::max(e2+in,fabsf(c.z)-z)*.85f;};u(t,Z(.25f,.8f)-.25f,A_ST2);u(t,Z(1.05f,1.2f),A_ROT);
  u(t,std::max(std::min(std::max(fabsf(c.x)-.55f,fabsf(c.y-.1f)-3.4f),std::max(fabsf(c.y-.9f)-.55f,fabsf(c.x)-1.75f)),fabsf(c.z)-1.5f),A_KR);for(int g=-1;g<=1;g+=2)u(t,ku(p,Q(4.6f+g*2.85f,17.0f,6.0f),.35f),A_GR);
  return t;}
static void bauen(){
  neu(R_ROT,SL,"L0",16,16,[](V p){V q=(p-V{0,.25f,0})*(1/.94f);Tr t=slk(q);t.d*=.94f;return t;},[](Probe&q,V p,V n,float k,float){sld(q,(p-V{0,.25f,0})*(1/.94f),n,k,true);});
  neu(R_ROT,SL,"L1",16,16,slb,[](Probe&q,V p,V n,float k,float){sld(q,p,n,k,false);});
  neu(R_BLAU,TO,"T0",16,16,toppo,[](Probe&q,V p,V n,float k,float){tod(q,p,n,k,0,1.25f,false);});
  neu(R_BLAU,TO,"T1",16,16,toppo2,[](Probe&q,V p,V n,float k,float){tod(q,p,n,k,.4f,3.1f,true);});
  for(int f=0;f<2;f++)neu(R_WESEN,DR,f?"D1":"D0",16,16,[=](V p){return dr(p,f);},[=](Probe&q,V p,V n,float k,float){drd(q,p,n,k,0,f?.9f:0);});
  neu(R_WESEN,DR,"D2",16,16,[](V p){return drv(p,false);},[](Probe&q,V p,V n,float k,float){drd(q,p,n,k,1,0);});
  neu(R_WESEN,DR,"D3",16,16,[](V p){return drv(p,true);},[](Probe&q,V p,V n,float k,float){drd(q,p,n,k,2,0);});
  neu(R_WESEN,{{5,5,0,0,1,1,0},{7,6,.0f,.55f,.55f,1.05f,.35f}},"D4",16,16,stein,[](Probe&q,V p,V n,float k,float){float x=fabsf(p.x);for(int s=-1;s<=1;s+=2){ueber(q,5,7,.2f,.8f,ei(p.x,p.y,s*1.9f,3.4f+.0f*x,1.05f,.5f));}ueber(q,5,7,.2f,.8f,ss(.28f,.1f,fabsf(p.y-.6f-.08f*x*x))*ss(2.0f,1.6f,x)*(p.z>2));float r=fabsf(p.x*.6f+p.y+1.2f*sinf(p.x*2.1f));ueber(q,5,7,.45f,.8f,.7f*ss(.16f,.05f,r)*(p.y<2));ueber(q,6,1,.35f,1,.3f*ss(.6f,.95f,flecken(p,3.4f))*k);});
  neu(R_FELS,AR,"AS",16,32,armos,[](Probe&q,V p,V n,float k,float){if(q.m==A_VIS)for(int s=-1;s<=1;s+=2){float a=ei(p.x,p.y,s*1.8f,5.8f,.85f,.55f);ueber(q,1,1,0,1.05f,a);ueber(q,4,1,.2f,1.1f,.8f*ei(p.x,p.y,s*1.7f,5.8f,.42f,.42f));}
    if(q.m==A_ST||q.m==A_SOC){float f=flecken(p,2.3f);ueber(q,7,5,.1f,.9f,.35f*ss(.5f,.8f,f));float r=fabsf(sinf(p.x*1.1f+1.7f*sinf(p.y*.9f)+p.y*.35f));ueber(q,5,7,.4f,.8f,.4f*ss(.07f,.02f,r));}
    if(q.m==A_KL)ueber(q,3,4,.7f,1,.55f*ss(.5f,.1f,fabsf(p.x-5.1f))*ss(7.5f,-3.0f,p.y));if(q.m==A_GR)ueber(q,3,5,.3f,.9f,.4f*ss(.4f,.9f,sinf(p.y*7)));});
}
HAUPT
