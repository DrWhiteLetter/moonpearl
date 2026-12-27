// Tiere der Floetenlichtung (054): Eichhoernchen sitzend/springend, Vogel hockend/fliegend (Blick nach links)
#include "wild2.h"
enum{FELL=A0,HELL,OHR,PFOTE,NASE,GEF,BRUST,FLUG,SCHN};
static const float PAH[16][3]={{0},{255,255,255},{205,49,16},{172,90,32},{246,164,106},{41,41,41},{213,197,65},{156,139,24}};
static const float PAV[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,6,.2f,0,.9f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.1f,.3f,.8f,1,0},{},{},{},
 {7,6,.0f,.75f,.62f,1.08f,.15f},{6,1,.15f,.65f,.75f,1.05f,.1f},{2,4,.1f,.4f,.7f,1.05f,0},{3,4,.1f,.8f,.65f,1.05f,.1f},{5,3,.1f,.4f,.8f,1,.6f},{7,6,.0f,.55f,.60f,1.08f,.3f},{6,1,.5f,1.f,.75f,1.04f,.1f},{7,6,.0f,.35f,.55f,1.05f,.2f},{2,3,.3f,.0f,.75f,1.08f,.5f}};
static Tr horn(V p,bool spr){Tr t{1e9f,0};V K=spr?V{0,6.6f,4.6f}:V{0,6.3f,3.6f};V k=p-K;V s=k;s.x=fabsf(k.x);
  float h=smin(ell(k,{3.3f,3.0f,3.1f}),ell(k-V{0,-.9f,2.3f},{1.9f,1.5f,1.8f}),.8f);
  float b=spr?smin(kegel(p,{0,4.6f,1.8f},{0,4.0f,-2.8f},2.1f,2.5f),kegel(p,K,{0,4.6f,1.8f},1.7f,2.0f),.8f):smin(ell(p-V{0,3.2f,-.8f},{3.2f,3.2f,3.4f}),kegel(p,K,{0,3.6f,.2f},2.0f,2.2f),1.f);
  u(t,smin(h,b,.6f),FELL);u(t,ell(k-V{0,-1.3f,2.6f},{1.7f,1.1f,1.6f}),HELL);u(t,ell(p-(spr?V{0,3.2f,1.4f}:V{0,3.2f,1.1f}),{1.8f,1.9f,2.2f}),HELL);u(t,ell(k-V{0,-.4f,4.2f},{.55f,.42f,.42f}),NASE);
  V e=rz(s-V{1.7f,2.3f,-.3f},.28f);float o=smin(ell(e-V{0,1.2f,0},{1.05f,2.0f,.65f}),kegel(e,{0,2.2f,0},{0,3.7f,-.1f},.6f,.1f),.4f);float in=ell(e-V{0,1.2f,.55f},{.6f,1.45f,.5f});u(t,std::max(o,-in),FELL);u(t,std::max(in+.1f,ell(e-V{0,1.2f,0},{1.f,2.f,.5f})),OHR);
  auge(t,s,{1.85f,.55f,2.0f},{.55f,0,1},1.0f,.62f);
  // buschiger Schwanz
  V a{0,3.2f,spr?-4.6f:-3.4f},m=spr?V{0,6.6f,-7.0f}:V{0,5.6f,-6.6f},q=spr?V{0,10.2f,-6.6f}:V{0,9.6f,-5.6f},z=spr?V{0,11.6f,-4.6f}:V{0,10.0f,-3.4f};float w=smin(kegel(p,a,m,1.1f,2.2f),kegel(p,m,q,2.2f,2.3f),.8f);w=smin(w,kegel(p,q,z,2.1f,.8f),.8f);w+=.13f*sinf(atan2f(p.x,p.z+5)*7+p.y*2.6f);u(t,w,FELL);
  for(int g=-1;g<=1;g+=2){if(spr){u(t,seil(p,{g*1.3f,3.8f,1.8f},{g*1.6f,2.4f,3.4f},{g*1.6f,2.2f,5.2f},1.0f,.85f,.75f),FELL);u(t,len(p-V{g*1.6f,2.2f,5.4f})-.92f,PFOTE);u(t,seil(p,{g*1.6f,3.6f,-2.8f},{g*2.0f,1.8f,-3.6f},{g*2.0f,.8f,-5.4f},1.6f,1.1f,.8f),FELL);u(t,ell(p-V{g*2.0f,.7f,-5.6f},{.95f,.8f,1.5f}),PFOTE);}
    else{u(t,seil(p,{g*1.7f,4.0f,1.2f},{g*2.1f,2.9f,2.3f},{g*.9f,2.6f,3.6f},.95f,.8f,.7f),FELL);u(t,len(p-V{g*.85f,2.6f,3.8f})-.85f,PFOTE);u(t,ell(p-V{g*2.2f,2.0f,-1.0f},{1.5f,2.0f,2.3f}),FELL);u(t,ell(p-V{g*2.1f,.65f,1.0f},{1.0f,.75f,1.9f}),PFOTE);}}
  if(!spr){u(t,ell(p-V{0,3.4f,4.2f},{1.05f,1.1f,1.0f}),PFOTE);u(t,ell(p-V{0,4.2f,4.2f},{1.25f,.6f,1.15f}),NASE);} // Eichel
  return t;}
static Tr vogel(V p,bool fl){Tr t{1e9f,0};V K=fl?V{0,5.6f,3.8f}:V{0,7.6f,2.8f};V k=p-K,s=k;s.x=fabsf(k.x);V r=p;r.x=fabsf(p.x);
  float b=smin(ell(k,{3.0f,2.9f,3.0f}),kegel(p,K+V{0,-1.6f,-1.6f},fl?V{0,3.8f,-3.0f}:V{0,3.8f,-2.4f},2.7f,2.3f),1.f);u(t,b,GEF);
  u(t,ell(p-(fl?V{0,3.2f,.0f}:V{0,4.2f,.5f}),{2.2f,2.1f,3.0f}),BRUST);u(t,ell(s-V{1.5f,-.2f,1.5f},{1.35f,1.35f,1.2f}),BRUST);
  u(t,kegel(p,K+V{0,-.3f,2.6f},K+V{0,-.7f,4.9f},1.05f,.12f),SCHN);
  for(int i=0;i<3;i++)u(t,seil(k,{0,2.4f-i*.2f,.6f-i*.8f},{0,3.9f-i*.4f,-.2f-i*.9f},{0,4.6f-i*.8f,-1.7f-i*.9f},.6f,.5f,.1f),FLUG);
  auge(t,s,{1.75f,.2f,1.75f},{.6f,0,1},.98f,.62f);
  for(int i=-1;i<=1;i++)u(t,kegel(p,fl?V{0,3.9f,-3.6f}:V{0,3.6f,-3.0f},fl?V{i*1.7f,3.4f,-8.0f}:V{i*1.5f,3.4f+.2f*abs(i),-7.0f},1.0f,.75f),i?SCHN:FLUG);
  if(fl){for(int i=0;i<5;i++){V a{1.8f,5.8f,1.6f-i*.9f},m{3.2f+.3f*i,8.6f-i*.2f,.6f-i*1.2f},e{4.2f+.5f*i,12.6f-i*1.15f,-.6f-i*1.6f};u(t,seil(r,a,m,e,1.1f,1.05f,.4f,.7f),i<2?GEF:FLUG);}
    u(t,seil(r,{1.0f,2.4f,-2.0f},{1.2f,1.4f,-3.4f},{1.3f,.9f,-5.0f},.6f,.5f,.4f),SCHN);}
  else{for(int i=0;i<4;i++)u(t,seil(r,{2.3f,6.0f-i*.7f,.9f-i*.2f},{3.1f,5.0f-i*.7f,-1.2f},{2.5f,4.3f-i*.55f,-4.2f+i*.5f},1.0f,1.0f,.3f,.7f),i<1?GEF:FLUG);
    u(t,kegel(r,{1.2f,2.6f,.2f},{1.3f,.8f,.4f},.5f,.45f),SCHN);for(int i=-1;i<=1;i++)u(t,kegel(r,{1.3f,.55f,.4f},{1.3f+i*.8f,.4f,2.1f},.45f,.3f),SCHN);}
  return t;}
int main(int c,char**v){Bau H;H.F.pal=PAH;H.F.st=ST;H.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==FELL){float f=sinf(p.x*5+sinf(p.y*3)*1.3f)*sinf(p.y*3.4f+p.z*4.1f);ueber(q,7,3,.45f,.8f,.4f*ss(.4f,.9f,f));ueber(q,3,7,.3f,.8f,.6f*ss(.45f,.2f,fabsf(p.x))*(p.z<1&&p.y>3.5f));}};
  H.bild("E0",[](V p){return horn(p,0);},-1.15f,-.2f,-5.0f,16,16,.92f);H.bild("E1",[](V p){return horn(p,1);},-1.15f,-.2f,-5.6f,16,16,.88f);alle(H.F,v[1]);
  Bau V_;V_.F.pal=PAV;V_.F.st=ST;V_.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==FLUG)ueber(q,6,1,.4f,1,.4f*ss(.5f,.9f,sinf(p.y*3+p.z*3)));};
  V_.bild("V0",[](V p){return vogel(p,0);},-1.15f,-.6f,-5.4f,16,16,.94f);V_.bild("V1",[](V p){return vogel(p,1);},-1.15f,-.4f,-5.6f,16,16,.90f);alle(V_.F,v[1]);}
