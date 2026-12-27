// Oktorok (Koerper, Ruessel), Oktoballon mit Jungtier, Sandkrabbe
#include "wild1_h.h"
enum{N_,ROT,BAND,ARM,RUES,LOCH,AUG,NETZ,GR,SCH,STIEL,BAUCH};
static const St OK={{5,5,0,0,1,1,0},{3,4,.0f,.20f,.52f,1.13f,1.f},{3,4,.30f,.8f,.7f,1.08f,.3f},{3,4,.1f,.95f,.6f,1.06f,.4f},{2,1,.0f,.25f,.62f,1.08f,.6f},{5,5,0,0,.6f,.8f,0},{1,1,0,0,.8f,1.0f,.5f},{3,4,0,.34f,.6f,1.13f,.9f}};
static Tr okt(V p,int art,float s){TR; // art 0 vorn/hinten, 1 seitlich; s = Schrittphase +-1
  float kx=art?-.3f:0;V o=p-P(8.f+kx,5.0f,0);float kp=ell(o,{4.75f,4.55f,4.6f});kp=smin(kp,eb(p,P(8+kx,7.6f,0),4.9f,2.3f,4.6f),1.2f);u(t,kp,ROT);
  float w=atan2f(o.x,o.z);float bd=eb(p,P(8,9.5f,0),5.5f,1.35f,4.9f)+.16f*sinf(w*9);u(t,bd,BAND);
  // acht Fangarme mit eingerollten Spitzen
  struct A{float x,y,tx,ty,hx,hy,z;};
  static const A V0[]={{4.6f,9.6f,2.0f,11.1f,1.5f,8.9f,.5f},{5.0f,10.2f,3.6f,13.0f,1.9f,13.2f,2.2f},{6.8f,10.6f,6.4f,13.6f,5.0f,14.0f,3.4f}};
  for(int sg=-1;sg<=1;sg+=2)for(int i=0;i<3;i++){A a=V0[i];float h=sg*s*(i==1?-.55f:.5f);auto X=[&](float x){return 8+sg*(8-x);};
    V a0=P(X(a.x),a.y,a.z),a1=P(X(a.tx),a.ty-h*.6f,a.z+1.f),a2=P(X(a.hx),a.hy-h,a.z+1.2f);V m=(a0+a1)*.5f+V{sg*.5f,.2f,.4f};float d=kette(p,{a0,m,a1,a2},1.05f,.52f,.5f);d=smin(d,ku(p,a2+V{-sg*.45f,.55f,.2f},.42f),.4f);u(t,d,ARM);}
  u(t,kette(p,{P(8,10.5f,3.5f),P(8+s*.5f,13.2f,4.2f),P(8+s*1.3f,14.2f,4.4f)},1.0f,.5f),ARM);
  return t;}
static void okd(Probe&q,V p,float k,int art){
  if(q.m==ROT){float kx=art?-.3f:0;static const float F[][3]={{-2.6f,4.6f,.62f},{-.4f,6.3f,.5f},{2.9f,5.5f,.55f},{2.2f,3.2f,.72f},{-3.4f,2.4f,.5f},{3.7f,1.7f,.45f}};
      for(auto&f:F){float a=ei(p.x-kx,p.y,f[0],f[1]-1.8f,f[2],f[2]*.85f,.12f);ueber(q,3,5,.30f,mixf(.6f,1,k),.75f*a);}
      }
  if(q.m==ARM){float r=sinf(p.y*5.5f+p.x*1.5f);ueber(q,3,3,0,mixf(.5f,.95f,k),.45f*ss(.45f,.9f,r));}}
static void ruessel(){
  // Kachel 8x8: Ruessel nach links mit Auge (lang, kurz, Trichter), von vorn (Mund offen/zu)
  auto seit=[](const char*n,float x0,float x1,float rr,float yy){neu(R_FELS,OK,n,8,8,[=](V p){TR;V a=P(5.3f,yy+.1f,0,8,8),b=P(x1,yy,.4f,8,8);u(t,kegel(p,a,b,1.25f,1.55f),RUES);
      V r=p-P(x0,yy,.4f,8,8);V rq=ry(r,1.15f);u(t,ring(rq,rr*.72f,.55f)*.9f,RUES);u(t,eb(rq,{0,0,-.1f},rr*.66f,rr*.66f,.35f),LOCH);u(t,eb(p,P(6.15f,2.75f,1.6f,8,8),1.35f,1.75f,1.1f),AUG);return t;},
      [=](Probe&q,V p,V n,float k,float sp){if(q.m==AUG){V c=P(6.15f,2.75f,0,8,8);auge(q,p,{c.x,c.y,1.3f,1.7f,5,-.35f,-.15f,-.35f},9);}if(q.m==RUES)ueber(q,2,4,.5f,mixf(.55f,.9f,k),.5f*ss(.5f,.9f,sinf(p.x*4.2f)));});};
  seit("RL",1.5f,2.2f,1.9f,4.0f);seit("RK",2.2f,2.9f,1.8f,4.3f);seit("RT",2.6f,3.2f,2.9f,3.9f);
  auto vorn=[](const char*n,float r,float loch,float ay){neu(R_FELS,OK,n,8,8,[=](V p){TR;V c=P(4,4.75f,1.6f,8,8);u(t,ring(p-c,r*.66f,r*.40f),RUES);u(t,eb(p,c-V{0,0,.2f},r*.6f,r*.6f,.4f),LOCH);
      for(int s=-1;s<=1;s+=2)u(t,eb(p,P(4+s*2.35f,ay,.6f,8,8),1.25f,1.5f,.9f),AUG);return t;},
      [=](Probe&q,V p,V n,float k,float sp){if(q.m==AUG)for(int s=-1;s<=1;s+=2){V c=P(4+s*2.35f,ay,0,8,8);auge(q,p,{c.x,c.y,1.2f,1.45f,5,-s*.25f,-.2f,.38f});}
        if(q.m==LOCH||q.m==RUES){V c=P(4,4.75f,0,8,8);float d=len(V{p.x-c.x,p.y-c.y,0});ueber(q,5,5,0,.7f,ss(loch+.15f,loch-.15f,d));if(q.m==RUES)ueber(q,2,4,.6f,.8f,.3f*ss(.3f,.9f,sinf(atan2f(p.x-c.x,p.y-c.y)*8)));}});};
  vorn("RV1",2.35f,.95f,1.9f);vorn("RV0",2.35f,.6f,1.9f);
  neu(R_FELS,OK,"RV2",8,8,[](V p){TR;V c=P(4,3.6f,1.6f,8,8);u(t,ring(p-c,1.7f,1.0f),RUES);u(t,eb(p,c-V{0,0,.2f},1.5f,1.5f,.4f),LOCH);for(int s=-1;s<=1;s+=2)u(t,eb(p,P(4+s*2.5f,1.7f,.6f,8,8),1.1f,1.3f,.9f),AUG);return t;},
    [](Probe&q,V p,V n,float k,float sp){if(q.m==AUG)for(int s=-1;s<=1;s+=2){V c=P(4+s*2.5f,1.7f,0,8,8);auge(q,p,{c.x,c.y,1.05f,1.25f,5,-s*.2f,-.2f,.38f});}});}
static Tr ballon(V p){TR;V s=p;s.x=fabsf(p.x);float H=24;V o=p-P(12,8.9f,0,24,H);
  float b=ell(o,{9.5f,8.6f,8.6f});u(t,b,NETZ);
  // Gurtnetz und Ventil
  u(t,std::max(b-.28f,fabsf(o.y+3.6f+.0f*s.x)-.42f)*.8f,BAND);
  float kp=eb(p,P(12,18.6f,3.5f,24,H),5.6f,4.2f,4.4f);u(t,kp,ROT);
  u(t,eb(p,P(12,15.7f,5.2f,24,H),5.7f,1.0f,3.4f)+.12f*sinf(p.x*3),BAND);
  for(int i=0;i<3;i++){static const float Q[3][6]={{6.4f,18.0f,3.6f,19.2f,2.9f,17.2f},{7.0f,20.0f,4.6f,21.7f,3.4f,21.3f},{8.6f,21.2f,7.6f,22.6f,6.4f,22.7f}};const float*a=Q[i];V a0{a[0]-12,12-a[1],4},a1{a[2]-12,12-a[3],5},a2{a[4]-12,12-a[5],5.2f};a0.x=-a0.x;a1.x=-a1.x;a2.x=-a2.x;u(t,kette(s,{a0,(a0+a1)*.5f+V{0,-.3f,.4f},a1,a2},1.15f,.5f),ARM);}
  V m=P(12,20.4f,8.0f,24,H);u(t,ring(p-m,1.45f,.95f),RUES);u(t,eb(p,m-V{0,0,.2f},1.4f,1.4f,.4f),LOCH);
  u(t,eb(s,V{3.0f,12-18.2f,6.6f},1.8f,1.9f,1.2f),AUG);return t;}
static void bauen(){
  for(int i=0;i<4;i++){int art=i&1;float s=i<2?1:-1;neu(R_FELS,OK,(std::string("O")+"0123"[i]).c_str(),16,16,[=](V p){return okt(p,art,s);},[=](Probe&q,V p,V n,float k,float sp){okd(q,p,k,art);});}
  ruessel();
  neu(R_FELS,OK,"BA",24,24,ballon,[](Probe&q,V p,V n,float k,float sp){
    if(q.m==NETZ){V o=p-P(12,8.9f,0,24,24);float a=atan2f(o.x,sqrtf(std::max(0.01f,74-o.x*o.x-o.y*o.y))),b=asinf(cl(o.y/8.6f,-1,1));float g=std::min(fabsf(sinf((a*1.0f+b)*4.0f)),fabsf(sinf((a-b)*4.0f)));ueber(q,4,1,.12f*k,mixf(.55f,1.1f,k),.75f*ss(.20f,.06f,g));ueber(q,3,5,.3f,mixf(.5f,.9f,k),.55f*ss(.42f,.22f,g)*ss(.1f,.24f,g));if(sp>.0f)ueber(q,1,1,0,1,.0f);}
    if(q.m==AUG)for(int s=-1;s<=1;s+=2)auge(q,p,{s*3.0f,-6.2f,1.75f,1.85f,5,-s*.4f,-.3f,.35f});
    if(q.m==ROT){ueber(q,3,5,.3f,.9f,.0f);}
    if(q.m==ARM)ueber(q,3,3,0,mixf(.5f,.95f,k),.4f*ss(.45f,.9f,sinf(p.y*5+fabsf(p.x)*1.5f)));},true);
  // Jungtier 8x8
  neu(R_FELS,OK,"BK",8,8,[](V p){TR;V s=p;s.x=fabsf(p.x);u(t,eb(p,P(4,2.9f,0,8,8),2.95f,2.5f,2.6f),ROT);u(t,eb(p,P(4,4.9f,.4f,8,8),3.0f,.8f,2.4f),BAND);u(t,kette(s,{V{1.6f,-1.0f,.5f},V{2.6f,-2.5f,1.f},V{3.0f,-3.0f,1.2f}},.8f,.42f),ARM);u(t,ring(p-P(4,5.7f,2.4f,8,8),.85f,.62f),RUES);u(t,eb(p,P(4,5.7f,2.2f,8,8),.8f,.8f,.3f),LOCH);u(t,eb(s,V{1.55f,.0f,2.0f},1.0f,1.15f,.8f),AUG);return t;},
    [](Probe&q,V p,V n,float k,float sp){if(q.m==AUG)for(int s=-1;s<=1;s+=2)auge(q,p,{s*1.55f,0,.95f,1.1f,5,-s*.15f,-.1f,0,.6f});});
  // Sandkrabbe 32x16
  static const St KR={{5,5,0,0,1,1,0},{3,4,.05f,.75f,.55f,1.05f,.9f},{4,1,.0f,.55f,.75f,1.03f,.4f},{7,6,.05f,.8f,.55f,1.08f,1.0f},{7,6,.0f,.6f,.5f,1.0f,.4f},{2,4,.2f,0,.7f,1.05f,.4f},{1,1,0,0,.8f,1,.5f}};
  enum{Kp=1,Kb,Ks,Kg,Kt,Ka};
  for(int f=0;f<2;f++)neu(R_GRUEN,KR,f?"KA1":"KA0",32,16,[=](V p){TR;V s=p;s.x=fabsf(p.x);auto Q=[](float x,float y,float z){return V{16-x,8-y,z};};float d=f?.0f:.0f;
      float pz=eb(p,{0,-3.6f+d,0},5.7f,3.5f,3.6f);pz=smin(pz,ku(s,V{3.6f,-1.9f+d,.6f},1.5f),1.2f);u(t,pz,Kp);
      u(t,eb(p,{0,-5.0f+d,1.8f},4.2f,1.9f,2.6f),Kb);
      // Stielaugen
      u(t,kette(s,{V{1.9f,-1.4f,1.6f},V{2.5f,.7f,2.0f},V{2.7f,1.6f,2.2f}},.75f,.62f),Kt);u(t,eb(s,{2.75f,2.3f,2.5f},1.35f,1.45f,1.2f),Ka);
      // Scheren
      V c=f?Q(5.0f,4.3f,1.5f):Q(7.4f,4.6f,1.5f);float w=f?.62f:.12f;V e=f?Q(9.2f,8.2f,1.2f):Q(8.0f,8.8f,1.2f);
      u(t,kette(s,{V{4.6f,-3.0f,1.0f},e,c-V{f?-.2f:-.1f,2.0f,0}},.95f,.85f),Kg);V k=rz(s-c,w);float sr=smin(eb(k,{0,-.7f,0},2.05f,2.3f,1.5f),kegel(k,{.8f,.3f,0},{.2f,3.4f,.2f},1.3f,.25f),.5f);sr=smin(sr,kegel(k,{-1.1f,-.2f,.2f},{-1.35f,2.3f,.3f},.75f,.2f),.3f);sr=std::max(sr,-kegel(k,{-.55f,.7f,.6f},{-.65f,3.6f,.8f},.28f,.5f));u(t,sr,Ks);
      // Laufbeine
      float b=f?.4f:-.3f;u(t,kette(s,{V{4.8f,-3.8f,0},Q(7.0f,9.2f+b,.4f),Q(4.8f,11.0f-b*.5f,.5f)},.8f,.3f),Kg);u(t,kette(s,{V{4.6f,-5.0f,.4f},Q(7.0f,11.4f-b,.8f),Q(5.6f,14.2f+b*.3f,1.f)},.85f,.3f),Kg);return t;},
    [](Probe&q,V p,V n,float k,float sp){if(q.m==Ka)for(int s=-1;s<=1;s+=2)auge(q,p,{s*2.75f,2.3f,1.2f,1.3f,5,-s*.25f,-.2f,0,.6f});
      if(q.m==Kp){float a=std::max(ei(p.x,p.y,0,-1.2f,.8f,.45f),std::max(ei(p.x,p.y,2.2f,-1.9f,.5f,.4f),ei(p.x,p.y,-2.2f,-1.9f,.5f,.4f)));ueber(q,3,5,.35f,.9f,.6f*a);}
      if(q.m==Kb){float x=p.x,y=p.y+4.9f;ueber(q,5,3,.2f,.8f,ss(.32f,.14f,fabsf(y+.3f-.12f*x*x))*ss(2.4f,2.0f,fabsf(x)));for(int s=-1;s<=1;s+=2)ueber(q,1,1,0,1,ei(x,y,s*1.0f,-.3f,.36f,.5f));ueber(q,3,3,0,.8f,.4f*ss(.3f,.1f,fabsf(y+1.25f)));}
      if(q.m==Ks)ueber(q,2,6,.5f,1.05f,.6f*ss(.5f,.9f,flecken(V{fabsf(p.x),p.y,p.z},2.6f)));if(q.m==Kg)ueber(q,7,5,.3f,.8f,.5f*ss(.6f,.95f,sinf(p.y*3.5f+fabsf(p.x)*2)));},true);}
HAUPT
