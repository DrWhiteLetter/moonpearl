// Kraehe, Schattenkraehe, Geier, Buzzblob, Schwert
#include "wild1_h.h"
enum{N_,FED,FLG,SCHN,SCHO,KAMM,AUG,FUSS,BAUCH,HORN};
// Vogel, Blick nach rechts. fl: 0 sitzend (Fluegel angelegt), 1 Fluegel waagerecht nach hinten, 2 Fluegel hoch. rot: Schattenkraehe
static Tr vogel(V p,int fl,bool rot){TR;float dy=fl==0?0:fl==1?.4f:0;auto Q=[&](float x,float y,float z=0){return P(x,y+dy,z);};
  // Rumpf, Hals, Kopf
  float r=ell(rz(p-Q(7.0f,9.2f),.35f),{4.2f,3.1f,3.0f});r=smin(r,kegel(p,Q(8.2f,8.0f,.4f),Q(9.4f,5.6f,.8f),2.5f,2.5f),1.0f);r=smin(r,eb(p,Q(9.5f,4.9f,1.0f),3.0f,2.75f,2.8f),.8f);u(t,r,FED);
  // Brust mit zottigen Federn
  float br=eb(p,Q(8.7f,10.0f,1.5f),2.5f,2.2f,2.1f);for(int i=0;i<3;i++)br=smin(br,kegel(p,Q(7.4f+i*1.4f,10.4f,2.0f),Q(7.0f+i*1.4f,12.6f,2.2f),.8f,.12f),.3f);u(t,br,BAUCH);
  // Schwanzfedern
  for(int i=0;i<3;i++)u(t,kegel(p,Q(4.4f,10.0f,-.3f+i*.3f),Q(1.2f+i*.5f,9.4f+i*1.5f,-.4f+i*.3f),.9f,.38f),FLG);
  // Schnabel: oben gebogen, unten kurz
  float s1=smin(kegel(p,Q(11.2f,5.1f,1.4f),Q(13.5f,6.7f,1.4f),1.75f,1.25f),kegel(p,Q(13.5f,6.7f,1.4f),Q(14.6f,10.2f,1.4f),1.25f,.18f),.6f);u(t,s1,SCHN);
  u(t,kegel(p,Q(10.6f,7.2f,1.3f),Q(12.6f,9.0f,1.2f),1.05f,.35f),SCHO);
  // Kamm oder Horn
  if(!rot){static const float K[][2]={{2.4f,1.8f},{3.6f,.9f},{5.4f,.8f}};for(auto&k:K)u(t,smin(kegel(p,Q(8.2f,3.6f,.6f),Q(k[0]+2.2f,k[1]+1.4f-dy*.5f,.4f),.85f,.7f),kegel(p,Q(k[0]+2.2f,k[1]+1.4f-dy*.5f,.4f),Q(k[0]+1,k[1]+.4f,.2f),.7f,.15f),.4f),KAMM);}
  else{u(t,smin(kegel(p,Q(11.0f,3.4f,1.6f),Q(12.9f,3.0f,1.7f),1.05f,.8f),kegel(p,Q(12.9f,3.0f,1.7f),Q(13.9f,.9f-dy*.3f,1.7f),.8f,.13f),.5f),HORN);
    static const float K[][2]={{4.6f,1.3f},{5.4f,3.1f},{6.2f,.9f}};for(auto&k:K)u(t,kegel(p,Q(9.0f,3.6f,.6f),Q(k[0],k[1],.2f),1.2f,.15f),FED);}
  u(t,eb(p,Q(10.0f,4.8f,3.3f),1.2f,1.35f,.8f),AUG);
  // Fluegel aus einzelnen Schwungfedern
  auto fe=[&](V a,V b,float r0){float f=kegel(p,a,b,r0,.42f);return f;};float w=1e9f;V sh=Q(7.6f,8.3f,2.6f);
  if(fl==0){w=ell(rz(p-Q(6.2f,9.0f,2.5f),.45f),{3.2f,2.1f,1.2f});for(int i=0;i<4;i++)w=smin(w,fe(Q(6.4f-i*.5f,8.4f+i*.8f,2.9f-i*.1f),Q(1.6f+i*.9f,9.7f+i*1.0f,2.4f),.95f),.14f);}
  if(fl==1){for(int i=0;i<5;i++)w=std::min(w,fe(sh+V{-i*.25f,-.3f*i,-.1f*i},Q(.9f+i*.75f,6.2f+i*1.45f,2.6f-.15f*i),1.35f));w=smin(w,ku(p,sh,1.7f),.6f);}
  if(fl==2){for(int i=0;i<5;i++)w=std::min(w,fe(sh+V{-i*.2f,.1f-.35f*i,-.1f*i},Q(3.4f-i*.35f,1.2f+i*1.9f,2.6f-.15f*i),1.35f));w=smin(w,ku(p,sh,1.7f),.6f);}
  u(t,w,FLG);
  // Beine und Krallen
  for(int i=0;i<2;i++){float y=fl?13.0f:14.2f;V a=Q(7.3f+i*2.1f,11.4f,1.5f-i*.6f),b=Q(6.6f+i*2.3f-(fl?1:0),y-dy,1.7f-i*.6f);u(t,kegel(p,a,b,.75f,.48f),FUSS);if(!fl){for(int j=-1;j<=1;j++)u(t,kegel(p,b,b+V{1.5f-fabsf((float)j)*.5f,-.35f+j*.35f,.6f+j*.5f},.5f,.24f),FUSS);u(t,kegel(p,b,b+V{-1.2f,-.2f,.3f},.45f,.2f),FUSS);}else for(int j=-1;j<=1;j++)u(t,kegel(p,b,b+V{-.2f+j*.75f,-1.0f,.4f},.42f,.18f),FUSS);}
  return t;}
static const St KRA={{5,5,0,0,1,1,0},{5,7,.12f,.42f,.75f,.95f,.55f},{5,7,.05f,.55f,.7f,.95f,.55f},{7,6,.35f,1,.75f,1.08f,1.f},{7,6,.1f,.6f,.6f,.95f,.4f},{2,2,0,0,.7f,1.15f,.3f},{1,1,0,0,.8f,1,.4f},{4,4,0,0,.65f,1.05f,.4f},{5,6,.3f,.65f,.7f,.95f,.3f},{1,6,.4f,0,.8f,1,.5f}};
static const St SKR={{5,5,0,0,1,1,0},{2,3,.35f,.0f,.6f,1.05f,.4f},{2,4,.0f,.55f,.62f,1.03f,.4f},{4,1,.0f,.18f,.70f,1.05f,1.f},{3,4,.3f,.8f,.7f,1.f,.4f},{2,2,0,0,.7f,1.15f,.3f},{1,1,0,0,.8f,1,.4f},{3,3,0,0,.6f,1.1f,.4f},{4,1,.35f,.75f,.75f,1.03f,.2f},{6,1,.15f,.85f,.8f,1.03f,.7f}};
static void vd(Probe&q,V p,V n,float k,int fl,bool rot){float dy=fl==1?.4f:0;
  if(q.m==AUG){V c=P(10.0f,4.8f+dy);auge(q,p,{c.x,c.y,1.15f,1.3f,rot?2:5,.25f,-.1f,0,.6f},-99);float Y=p.y-c.y-.75f+.35f*(p.x-c.x);ueber(q,rot?3:5,5,.4f,.9f,ss(-.1f,.08f,Y));}
  if(q.m==FLG){float s=sinf(p.x*2.2f-p.y*3.6f);ueber(q,rot?2:7,rot?3:6,rot?.5f:.35f,mixf(.6f,1.05f,k),.35f*ss(.75f,1,s));}
  if(q.m==FED){V c=P(9.5f,4.9f+dy);float f=ss(.55f,.95f,sinf(p.x*5)*sinf(p.y*5+p.x*2));ueber(q,rot?4:6,rot?4:7,.4f,mixf(.5f,.95f,k),.28f*f*(p.y<c.y));}
  if(q.m==KAMM)ueber(q,1,1,0,1,.95f*ss(-1.2f,-2.6f,p.x+ (p.y-5)*.25f)); if(q.m==HORN)ueber(q,6,5,.3f,.8f,.5f*ss(.4f,.9f,sinf(p.y*6-p.x*2)));
  if(q.m==SCHN){V c=P(12.2f,5.2f+dy);ueber(q,5,5,0,.8f,ei(p.x,p.y,c.x,c.y,.42f,.26f));ueber(q,rot?3:7,5,.2f,.8f,.4f*ss(.2f,.08f,fabsf(p.y-c.y+1.9f+.35f*(p.x-c.x)))*(p.x<c.x+1.2f));}}
// ---- Geier, 32 breit, spiegelgleich ----
enum{G_FED=1,G_FLG,G_HALS,G_KOPF,G_KRAU,G_SCHN,G_FUSS,G_AUG};
static const St GEI={{5,5,0,0,1,1,0},{5,3,.12f,.32f,.75f,.98f,.4f},{5,2,.03f,.24f,.75f,.95f,.6f},{3,4,.0f,.8f,.6f,1.08f,.6f},{3,4,.2f,1,.65f,1.08f,.9f},{1,2,.8f,.0f,.7f,1.03f,0},{7,6,.0f,1,.7f,1.05f,1.f},{7,6,.0f,1,.7f,1.05f,.6f},{1,1,0,0,.8f,1,.4f}};
static Tr geier(V p,int fl){TR;V s=p;s.x=fabsf(p.x);auto Q=[](float x,float y,float z){return V{16-x,8-y,z};};
  u(t,eb(p,{0,fl==3?-1.0f:.5f,-1.5f},fl==3?4.6f:3.9f,fl==3?5.6f:4.2f,3.0f),G_FED);
  // Fluegel
  float w=1e9f;auto fe=[&](V a,V m,V b,float r){w=std::min(w,smin(kegel(s,a,m,r,r*.85f),kegel(s,m,b,r*.85f,.35f),.5f));};V sh{3.4f,4.6f,-.4f};
  if(fl==0){V el=Q(7.0f,3.4f,.2f);w=kegel(s,sh,el,1.5f,1.3f);static const float T[][2]={{1.4f,5.0f},{3.0f,7.0f},{5.2f,8.3f},{7.4f,9.0f},{9.4f,9.3f}};for(int i=0;i<5;i++){V a=sh+(el-sh)*(1-.2f*i);fe(a+V{0,0,.1f*i},a*.45f+Q(T[i][0],T[i][1],0)*.55f+V{0,.5f,.2f},Q(T[i][0],T[i][1],-.2f+i*.1f),1.25f);}}
  if(fl==1){V el=Q(7.0f,3.0f,.2f);w=kegel(s,sh,el,1.5f,1.4f);static const float T[][2]={{5.6f,11.2f},{6.8f,10.8f},{8.2f,10.2f},{9.6f,9.8f}};for(int i=0;i<4;i++){V a=sh+(el-sh)*(1-.24f*i);fe(a+V{0,0,.1f*i},a*.5f+Q(T[i][0],T[i][1],0)*.5f+V{.6f,.4f,.2f},Q(T[i][0],T[i][1],-.2f+i*.1f),1.3f);}}
  if(fl==2){V el=Q(9.9f,3.0f,.3f);w=kegel(s,sh,el,1.5f,1.4f);static const float T[][2]={{11.2f,14.2f},{10.2f,12.6f},{9.6f,10.8f},{9.7f,9.2f}};for(int i=0;i<4;i++){V a=sh+(el-sh)*(1-.2f*i);fe(a+V{0,0,.3f-.1f*i},a*.5f+Q(T[i][0],T[i][1],0)*.5f+V{.5f,.4f,.2f},Q(T[i][0],T[i][1],-.1f*i),1.25f);}}
  if(fl==3){V el{5.4f,5.2f,.4f};w=kegel(s,sh,el,1.7f,1.7f);static const float T[][2]={{4.6f,-7.0f},{5.8f,-5.6f},{6.6f,-3.4f}};for(int i=0;i<3;i++){V a=sh+(el-sh)*(.55f+.22f*i);fe(a+V{0,0,.3f-.1f*i},V{(a.x+T[i][0])*.5f+.7f,-.4f,.4f},V{T[i][0],T[i][1],.2f},1.45f);}}
  u(t,w,G_FLG);
  // Halskrause, gebeugter Kopf
  for(int i=0;i<5;i++){float a=.35f+i*.52f;V c{2.75f*sinf(a),3.0f+2.3f*cosf(a),.9f};u(t,smin(ku(s,c,1.0f),kegel(s,c,c+V{.8f*sinf(a),.75f*cosf(a)-.2f,-.2f},.75f,.15f),.4f),G_KRAU);}
  u(t,smin(eb(p,{0,3.7f,1.0f},2.3f,2.6f,2.0f),eb(p,{0,5.0f,.6f},1.9f,1.6f,1.8f),.8f),G_HALS);
  float ko=smin(eb(p,{0,1.5f,3.0f},2.5f,2.4f,2.0f),eb(s,{1.2f,2.7f,3.6f},1.2f,.6f,1.1f),.5f);u(t,ko,G_KOPF);
  u(t,smin(kegel(p,{0,.2f,4.6f},{0,-1.3f,5.2f},.85f,.8f),kegel(p,{0,-1.3f,5.2f},{0,-3.2f,4.8f},.8f,.15f),.4f),G_SCHN);
  u(t,eb(s,{1.35f,1.35f,4.3f},1.05f,1.0f,.7f),G_AUG);
  // Faenge
  V f=fl==3?V{2.6f,-6.4f,1.6f}:Q(12.5f,11.6f,1.2f);u(t,kegel(s,{2.3f,fl==3?-4.0f:-1.4f,.6f},f,.75f,.45f),fl==3?G_FED:G_FUSS);for(int j=-1;j<=1;j++)u(t,smin(kegel(s,f,f+V{j*1.15f,-.5f,.6f},.5f,.45f),kegel(s,f+V{j*1.15f,-.5f,.6f},f+V{j*1.3f,fl==3?-1.0f:-1.9f,.7f},.55f,.15f),.2f),G_FUSS);
  return t;}
// ---- Buzzblob: 16x24 aufrecht, 16x16 geduckt ----
enum{B_LEIB=1,B_FUSS,B_AUG,B_FUNK,B_LIP};
static const St BUZ={{5,5,0,0,1,1,0},{7,6,.0f,.62f,.60f,1.06f,1.2f},{7,6,.3f,1,.7f,1.1f,.8f},{1,1,0,0,.8f,1,.5f},{1,1,0,0,1,1,0},{7,6,.05f,.7f,.6f,1.05f,1.f}};
static Tr buzz(V p,float x0,int funk,float sg){TR;auto Q=[&](float x,float y,float z=0){return P(x,y,z,16,24);};
  float ne=x0*ss(-6,9,p.y);V o=p;o.x-=ne;
  float k=smin(eb(o,Q(8,10.2f),4.7f,5.4f,4.4f),kegel(o,Q(8,6.5f),Q(8.0f,4.4f),2.9f,1.05f),1.6f);k=smin(k,kegel(o,Q(8,10.0f),Q(8,19.6f),4.5f,3.6f),1.4f);
  k=smin(k,eb(o,Q(8,20.4f,.3f),5.4f,1.7f,4.0f),1.8f);u(t,k,B_LEIB);
  for(int s=-1;s<=1;s+=2){u(t,smin(eb(o,Q(8+s*4.3f,21.2f,1.6f),2.6f,1.35f,2.0f),k+.4f,.4f),B_FUSS);}
  // Waermchen: kurze Arme
  for(int s=-1;s<=1;s+=2)u(t,smin(kette(o,{Q(8+s*3.6f,16.4f,1.6f),Q(8+s*5.4f,17.4f,1.8f),Q(8+s*5.9f,16.2f,2.0f)},1.05f,.7f),k+.5f,.5f),B_LEIB);
  if(funk){auto Z=[&](float a,float b,float c,float d,float e,float f){u(t,std::min(kegel(p,Q(a,b,3),Q(c,d,3),.30f,.24f),kegel(p,Q(c,d,3),Q(e,f,3),.24f,.10f)),B_FUNK);};
    if(funk==1){Z(4.6f,5.6f,3.0f,4.6f,2.6f,1.6f);Z(11.4f,5.6f,13.0f,4.6f,13.4f,1.6f);Z(2.0f,8.0f,.8f,9.6f,1.8f,12.0f);Z(14.0f,8.0f,15.2f,9.6f,14.2f,12.0f);Z(2.6f,14.0f,.8f,15.0f,1.4f,17.4f);Z(13.4f,14.0f,15.2f,15.0f,14.6f,17.4f);}
    else{Z(2.8f,5.2f,1.2f,4.2f,1.6f,1.8f);Z(9.6f,4.8f,11.2f,3.6f,11.0f,1.4f);Z(12.8f,8.6f,14.6f,9.6f,13.6f,11.8f);Z(13.6f,13.4f,15.2f,14.8f,14.0f,17.2f);Z(2.0f,14.0f,.8f,15.4f,2.0f,17.6f);}}
  return t;}
static Tr buzzT(V p){TR; // nach links geneigt
  float k=smin(eb(p,P(6.6f,5.6f),5.2f,4.5f,4.4f),kegel(p,P(6.4f,5.8f),P(8.6f,11.6f),4.4f,4.1f),1.2f);k=smin(k,kegel(p,P(4.2f,3.6f,.3f),P(2.9f,2.3f,.5f),2.0f,1.0f),1.2f);k=smin(k,eb(p,P(8.0f,12.7f,.3f),5.6f,1.7f,4.0f),1.6f);u(t,k,B_LEIB);
  for(int s=-1;s<=1;s+=2)u(t,smin(eb(p,P(8+s*4.4f,13.2f,1.6f),2.5f,1.25f,2.f),k+.4f,.4f),B_FUSS);
  u(t,smin(kette(p,{P(11.6f,9.2f,1.6f),P(13.6f,9.8f,1.8f),P(14.0f,8.5f,2)},1.05f,.7f),k+.5f,.5f),B_LEIB);u(t,smin(kette(p,{P(4.4f,10.6f,2.4f),P(2.8f,11.4f,2.6f),P(2.0f,10.2f,2.8f)},1.f,.7f),k+.5f,.5f),B_LEIB);return t;}
static void bd(Probe&q,V p,V n,float k,float ex=0,float ey=.7f,float my=-6.3f,float mx=0){
  if(q.m==B_LEIB){for(int s=-1;s<=1;s+=2){float X=p.x-ex-s*2.0f,Y=p.y-ey;ueber(q,1,1,0,1.03f,ei(X,Y,0,0,1.0f,2.15f,.14f));ueber(q,5,5,0,.8f,ei(X,Y,-s*.12f,-.15f,.62f,1.6f,.12f));ueber(q,1,1,0,1,ei(X,Y,-.2f,.75f,.24f,.42f,.1f));}
    float x=p.x-mx,Y=p.y-my-.10f*x*x;ueber(q,5,5,0,.8f,ss(.26f,.1f,fabsf(Y))*ss(1.7f,1.4f,fabsf(x)));}if(q.m==B_LEIB||q.m==B_FUSS){static const float W[][3]={{2.4f,8.2f,.6f},{-2.8f,6.8f,.45f},{3.0f,-5.6f,.65f},{-3.0f,-7.0f,.5f},{.8f,-8.4f,.42f},{-1.2f,9.0f,.4f}};float h=p.y*0+0;(void)h;for(auto&w:W){float a=ei(p.x,p.y,w[0],w[1],w[2],w[2]*.85f,.12f),b=ei(p.x,p.y,w[0]-.15f,w[1]+.15f,w[2]*.5f,w[2]*.4f,.1f);ueber(q,7,5,.25f,.8f,.6f*a);ueber(q,6,6,0,1.1f,.8f*b);}}}
static void bauen(){
  for(int r=0;r<2;r++)for(int f=0;f<3;f++)neu(R_BLAU,r?SKR:KRA,(std::string(r?"S":"K")+"012"[f]).c_str(),16,16,[=](V p){return vogel(p,f,r);},[=](Probe&q,V p,V n,float k,float){vd(q,p,n,k,f,r);});
  for(int f=0;f<4;f++)neu(R_GEIER,GEI,(std::string("G")+"0123"[f]).c_str(),32,16,[=](V p){return geier(p,f);},[=](Probe&q,V p,V n,float k,float sp){float x=fabsf(p.x);
    if(q.m==G_AUG){for(int s=-1;s<=1;s+=2)auge(q,p,{s*1.35f,1.35f,.95f,.9f,5,-s*.12f,-.1f,.42f,.6f});}
    if(q.m==G_FLG){float a=sinf(x*1.7f+p.y*3.4f);ueber(q,2,5,.45f,mixf(.6f,1,k),.45f*ss(.72f,.98f,a));if(f<3)ueber(q,2,1,.2f,mixf(.6f,1.05f,k),.75f*ss(.3f,.9f,n.y)*ss(5.0f,7.0f,x)*ss(.0f,2.4f,p.y));}
    if(q.m==G_HALS||q.m==G_KOPF)ueber(q,3,5,.2f,.8f,.45f*ss(.22f,.08f,fabsf(sinf(p.y*2.6f+.25f*x*x)))*ss(2.4f,1.2f,x)*(p.y>2.4f));
    if(q.m==G_FED){float a=sinf(p.y*3.2f+fabsf(sinf(x*2.2f))*1.6f);ueber(q,3,2,.4f,mixf(.5f,.9f,k),.3f*ss(.7f,1,a));}
    if(q.m==G_SCHN)for(int s=-1;s<=1;s+=2)ueber(q,5,5,0,.8f,ei(x,p.y,.38f,-.5f,.16f,.28f));},true);
  neu(R_SCHLEIM,BUZ,"B0",16,24,[](V p){return buzz(p,0,0,1);},[](Probe&q,V p,V n,float k,float){bd(q,p,n,k);},true);
  neu(R_BLAU,BUZ,"B1",16,24,[](V p){return buzz(p,0,1,1);},[](Probe&q,V p,V n,float k,float){bd(q,p,n,k);},true);
  neu(R_BLAU,BUZ,"B2",16,24,[](V p){return buzz(p,-1.7f,2,1);},[](Probe&q,V p,V n,float k,float){bd(q,p,n,k,-.9f);});
  neu(R_SCHLEIM,BUZ,"B3",16,16,buzzT,[](Probe&q,V p,V n,float k,float){bd(q,p,n,k,-1.2f,2.4f,-3.4f,-.2f);});
  // Glupschauge (8x8, wird gespiegelt) und Lippen
  neu(R_BLAU,BUZ,"BE",8,8,[](V p){TR;u(t,eb(p,P(4.0f,4.0f,0,8,8),3.4f,3.2f,2.8f),B_AUG);return t;},[](Probe&q,V p,V n,float k,float){auge(q,p,{0,0,3.3f,3.1f,7,.75f,-.1f,0,.50f},-9);},true);
  neu(R_MUND,{{5,5,0,0,1,1,0},{7,6,.05f,.75f,.7f,1.05f,1.2f},{5,7,.1f,.1f,.7f,.9f,0},{1,1,0,0,.8f,1,0}},"BM",8,8,[](V p){TR;V o=p-P(4,3.6f,0,8,8);o.y+=.05f*o.x*o.x;V e=o;e.x*=.62f;u(t,ring(e,1.35f,.85f)*.8f,1);u(t,eb(o,{0,0,-.1f},2.2f,1.2f,.4f),2);return t;},
    [](Probe&q,V p,V n,float k,float){if(q.m==2){float x=p.x;ueber(q,1,1,0,1,ss(.05f,.2f,p.y-.45f+.05f*x*x+.12f*fabsf(sinf(x*3))));ueber(q,7,6,.2f,1.f,ei(x,p.y,0,-.65f,1.2f,.55f));}if(q.m==1)ueber(q,2,2,0,1.05f,.35f*ss(.8f,1,n.y));},true);
  // Schwert 8x16, Griff oben
  neu(R_BLAU,{{5,5,0,0,1,1,0},{6,1,.0f,.8f,.75f,1.03f,1.f},{2,2,0,0,.6f,1.15f,.6f},{3,4,.2f,1,.75f,1.1f,1.f},{7,6,0,.5f,.7f,1.2f,1.4f}},"SW",8,16,[](V p){TR;auto Q=[](float x,float y,float z=0){return P(x,y,z,8,16);};V o=p-Q(4,11.0f);float w=1.35f*ss(-4.4f,-2.9f,o.y)+.05f;u(t,(std::max(fabsf(o.x)+fabsf(o.z)*1.4f-w,std::max(o.y-4.0f,-4.4f-o.y)))*.7f,1);
      u(t,kegel(p,Q(4,1.8f),Q(4,5.6f),.62f,.62f)+.06f*sinf(p.y*8),2);u(t,ku(p,Q(4,1.35f),.95f),3);V g=p-Q(4,5.9f);u(t,smin(kegel(g,{-2.6f,.35f,0},{0,-.2f,0},.5f,.8f),kegel(g,{0,-.2f,0},{2.6f,.35f,0},.8f,.5f),.3f),3);u(t,ku(p,Q(4,6.0f,.9f),.62f),4);return t;},
    [](Probe&q,V p,V n,float k,float){if(q.m==1){float y=p.y+3;ueber(q,7,6,.4f,1.f,.6f*ss(.28f,.12f,fabsf(p.x))*ss(-3.2f,-2.2f,y));}});}
HAUPT
