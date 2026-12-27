// Wels: springend 24x24, auftauchend von vorn 32x16, Ruecken 16x8 (024); Zora der Dunkelwelt, Lid zu / Auge auf (024)
#include "wild2.h"
enum{HAUT=A0,BAUCH,LIPPE,RACHEN,FLOSSE,BART,SCHAUM,GRAT,ZHAUT,ZBAUCH,ZLIPPE,ZLID,ZGELB};
static const float PAL[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const float PAZ[16][3]={{0},{255,255,255},{205,49,16},{123,139,49},{172,189,98},{41,41,41},{255,205,32},{255,115,49}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,4,.2f,0,.85f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.1f,.3f,.8f,1,0},{},{},{},
 {7,6,.0f,.62f,.52f,1.08f,.8f},{6,1,.1f,.45f,.65f,1.05f,.4f},{3,4,.0f,.42f,.68f,1.12f,.8f},{5,3,.0f,.25f,.8f,1,.0f},{4,1,.0f,.45f,.65f,1.08f,.3f},{1,6,.35f,.0f,.75f,1.03f,.5f},{1,6,.45f,.0f,.85f,1.05f,.2f},{2,7,.2f,.8f,.6f,1.0f,.3f}};
static const Stoff SZ[32]={{5,5,0,0,1,1,0},{1,4,.3f,0,.85f,1.02f,.5f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.15f,.4f,.8f,1,0},{},{},{},{},{},{},{5,2,.1f,.5f,.8f,1,.2f},{4,6,.1f,.5f,.6f,1.05f,.2f},{},{1,4,.4f,.0f,.85f,1.05f,.2f},{},
 {3,4,.0f,.62f,.55f,1.08f,.5f},{4,1,.1f,.5f,.7f,1.05f,.3f},{2,7,.05f,.75f,.65f,1.10f,.8f},{3,4,.1f,.8f,.6f,1.08f,.5f},{6,1,.0f,.4f,.7f,1.05f,.3f}};
static void kopfwels(Tr&t,V p,float auf){V s=p;s.x=fabsf(p.x); // Blick +z, Ursprung Kopfmitte
  float k=ell(p,{5.9f,4.4f,5.2f});k=smin(k,ell(s-V{2.6f,2.9f,1.9f},{1.7f,1.4f,1.7f}),.8f);
  V m=p-V{0,-1.6f,3.6f};float mu=ell(m-V{0,0,1.6f},{4.2f,1.5f+auf*1.3f,4.2f});k=std::max(k,-mu);u(t,k,HAUT);
  u(t,ell(p-V{0,-1.6f,2.2f},{4.6f,2.6f,3.8f}),RACHEN);
  // dicke Lippen als Ring
  {float ax=4.55f,ay=1.55f+auf*1.35f;float e=sqrtf(m.x*m.x/(ax*ax)+m.y*m.y/(ay*ay));float d=(e-1)*std::min(ax,ay)*.95f;float zz=m.z-1.35f+.075f*m.x*m.x;u(t,(sqrtf(d*d+zz*zz*.8f)-1.0f)*.8f,LIPPE);}
  if(auf>.5f)for(int i=-1;i<=1;i++){u(t,kegel(p,{i*2.0f,.75f,4.6f},{i*2.0f,-.75f,4.8f},.75f,.3f),WEISS);u(t,kegel(p,{i*1.6f+.0f,-4.0f,4.4f},{i*1.6f,-2.7f,4.6f},.6f,.25f),WEISS);}
  u(t,ell(p-V{0,-3.2f,2.6f},{2.8f,.9f,2.6f}),LIPPE);
  auge(t,s,{2.75f,3.1f,2.6f},{.12f,.05f,1},1.55f,.62f,HAUT,.45f,.22f);
  u(t,len(s-V{.9f,1.5f,5.0f})-.0f-.28f,DUNKEL);}
static Tr sprung(V p){Tr t{1e9f,0}; // Bildebene: x rechts, y oben, z zum Betrachter; Kopf links oben, Schwanz unten
  V G{-2.3f,3.4f,.4f};V k=rx(ry(p-G,1.0f),-.05f);k=k*(1/.93f);{Tr h{1e9f,0};kopfwels(h,k,.35f);u(t,h.d*.93f,h.m);}
  float b=smin(ell(rz(p-V{1.4f,2.6f,-.6f},.5f),{6.6f,5.6f,4.6f}),kegel(p,{3.2f,.4f,-.6f},{4.3f,-4.4f,-.3f},4.2f,2.1f),1.8f);b=smin(b,kegel(p,{4.3f,-4.4f,-.3f},{3.6f,-7.0f,.1f},2.1f,1.2f),1.f);u(t,b,HAUT);
  // Bauch hell
  u(t,ell(rz(p-V{-.6f,-.3f,1.0f},-.75f),{4.6f,3.0f,3.7f}),BAUCH);
  // Schwanzflosse, Rueckenflosse, Brustflosse mit Strahlen
  auto fl=[&](V a,V e1,V e2,float r){V m=(e1+e2)*.5f;float f=smin(kegel(p,a,e1,r*.7f,r),kegel(p,a,e2,r*.7f,r),1.2f);f=smin(f,kegel(p,a,m,r*.8f,r*1.1f),1.1f);float w=atan2f(p.y-a.y,p.x-a.x);u(t,f+.13f*cosf(w*15),FLOSSE);};
  fl({3.7f,-6.7f,.3f},{-.6f,-9.4f,.8f},{7.0f,-9.3f,.6f},1.15f);fl({4.6f,7.0f,-.8f},{8.6f,9.4f,-1},{9.6f,6.9f,-1},1.0f);fl({-2.0f,-1.6f,4.0f},{-5.6f,-4.6f,4.6f},{-3.1f,-5.9f,4.4f},.95f);
  for(int i=0;i<4;i++){float a=.35f+i*.33f;V c{1.4f+cosf(a)*6.0f-.2f,2.6f+sinf(a)*6.0f,-.9f};u(t,kegel(p,c,c+V{cosf(a)*1.4f,sinf(a)*1.4f,0},.9f,.2f),GRAT);}
  // Barteln
  u(t,seil(p,{-6.4f,3.2f,3.6f},{-9.6f,-.6f,4.2f},{-8.3f,-4.9f,4.6f},.8f,.62f,.2f,.8f),BART);u(t,seil(p,{-8.3f,-4.6f,4.6f},{-8.6f,-6.6f,4.6f},{-10.0f,-8.2f,4.6f},.42f,.38f,.15f,.8f),BART);u(t,seil(p,{-3.4f,.6f,5.9f},{-5.2f,-1.2f,6.6f},{-5.0f,-3.4f,6.8f},.6f,.5f,.2f,.8f),BART);
  return t;}
static Tr auftauch(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);kopfwels(t,p-V{0,1.6f,0},1);u(t,ell(p-V{0,1.0f,-3},{6.2f,5.2f,4}),HAUT);
  u(t,seil(s,{5.6f,1.6f,3.6f},{8.6f,2.0f,4.0f},{9.4f,6.0f,3.6f},.85f,.7f,.55f,.9f),BART);u(t,seil(s,{9.4f,6.0f,3.6f},{9.9f,8.0f,3.4f},{13.6f,8.2f,3.0f},.55f,.45f,.2f,.7f),BART);
  for(int i=0;i<4;i++){float a=.55f+i*.33f;V c{sinf(a)*8.6f+.6f,-3.5f,cosf(a)*5.6f};u(t,len(s-c-V{0,.3f*(i&1),0})-1.05f+.2f*(i&1),SCHAUM);}
  u(t,std::max(fabsf(sqrtf(s.x*s.x+p.z*p.z*2.2f)-9.4f)-.55f,fabsf(p.y+3.6f)-.35f),SCHAUM);
  return t;}
static Tr ruecken(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,std::max(ell(p-V{0,-3.6f,0},{6.6f,5.6f,3.6f}),-3.2f-p.y),HAUT);for(int i=-2;i<=2;i++){float x=i*2.0f,y=-3.6f+5.6f*sqrtf(1-x*x/43.5f);u(t,kegel(p,{x,y-.4f,0},{x*1.1f,y+.9f,-.3f},.8f,.2f),GRAT);}
  for(int i=0;i<6;i++){float a=i*.33f;V c{sinf(a)*6.7f,-2.6f-.2f*(i&1),cosf(a)*3.3f};u(t,len(s-c)-(i&1?.85f:1.1f),SCHAUM);}return t;}
static Tr zora(V p,bool auf){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p-V{0,.6f,0},{5.7f,5.9f,5.0f});for(int i=0;i<3;i++)k=smin(k,kegel(p,{0,5.6f-i*.6f,2.0f-i*2},{0,6.9f-i*.6f,1.2f-i*2.1f},.95f,.2f),.6f);u(t,k,ZHAUT);
  // Seitenflossen
  for(int i=0;i<3;i++){float a=.55f-i*.55f;V b{4.9f,.6f-i*.7f,-.2f},e{4.9f+cosf(a)*3.0f,.9f-i*.6f+sinf(a)*3.0f,-.6f};u(t,kegel(s,b,e,1.1f,.35f),ZLID);}
  u(t,smin(kegel(s,{4.7f,1.6f,-.4f},{7.0f,2.0f,-.8f},.6f,.4f),kegel(s,{4.7f,-1.2f,-.4f},{7.0f,-.6f,-.8f},.6f,.4f),2.5f),ZGELB);
  // Lippen
  float my=auf?-2.5f:-2.3f,ay=auf?1.55f:.42f;{float d=1e9f;V a{};for(int i=0;i<=12;i++){float w=i*.2618f*2-3.14159f;V b{sinf(w)*3.7f,my+cosf(w)*ay,4.75f-.085f*13.7f*sinf(w)*sinf(w)};if(i)d=smin(d,kegel(p,a,b,auf?.85f:.95f,auf?.85f:.95f),.25f);a=b;}u(t,d,ZLIPPE);}
  if(auf){u(t,ell(p-V{0,my,3.2f},{3.6f,1.5f,1.6f}),RACHEN);for(int i=0;i<2;i++)u(t,kegel(s,{.9f+i*1.6f,my+1.0f,4.7f-i*.4f},{.9f+i*1.6f,my-.2f,4.9f-i*.4f},.5f,.1f),WEISS);}
  else u(t,ell(p-V{0,my,4.3f},{4.1f,.15f,1.75f}),RACHEN);
  // ein grosses Auge
  auge(t,p,{0,2.5f,2.9f},{0,.0f,1},auf?2.75f:2.6f,auf?1.05f:.95f,ZLID,auf?.62f:-.08f,0,ZGELB);
  u(t,ell(s-V{.8f,-.4f,5.0f},{.3f,.42f,.3f}),DUNKEL);
  // Wasser
  for(int i=0;i<6;i++){float a=i*.33f;V c{sinf(a)*6.4f,-4.4f-.25f*(i&1),cosf(a)*4.6f};u(t,len(s-c)-(i&1?.9f:1.25f),SCHAUM);}
  return t;}
int main(int c,char**v){Bau B;B.F.pal=PAL;B.F.st=ST;
  B.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==HAUT){float f=sinf(p.x*2.3f+.4f)*sinf(p.y*2.1f+p.z*1.9f+.8f);ueber(q,2,7,.35f,mixf(.75f,1.1f,k),.65f*ss(.50f,.72f,f)*ss(.2f,.8f,n.y+.35f));}
    if(q.m==SCHAUM)ueber(q,1,1,0,1.03f,.5f*k);};
  B.bild("S",sprung,0,0,0,24,24,.98f,-KAM*.75f);B.bild("A",auftauch,0,0,-1.4f,32,16,.98f);B.bild("R",ruecken,0,0,.9f,16,8,.98f);
  alle(B.F,v[1]);
  Bau Z;Z.F.pal=PAZ;Z.F.st=SZ;Z.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==ZHAUT){float f=sinf(p.x*2.9f)*sinf(p.y*2.7f+p.z*1.4f);ueber(q,3,5,.25f,.85f,.55f*ss(.45f,.75f,fabsf(f))*(p.z<4.2f||p.y>4.f));}
    if(q.m==ZLID&&fabsf(p.x)<3.2f&&p.z>2)ueber(q,3,5,.35f,.8f,.5f*ss(.16f,.06f,fabsf(p.y-1.1f-.14f*p.x*p.x))*(p.y<3));};
  Z.bild("Z0",[](V p){return zora(p,0);},0,0,-.5f,16,16,.98f,-.12f);Z.bild("Z1",[](V p){return zora(p,1);},0,0,-.5f,16,16,.98f,-.12f);alle(Z.F,v[1]);}
