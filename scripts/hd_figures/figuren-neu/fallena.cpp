// Boegen 082/083: Antifee, Statue, Kristallschalter, Stachelblock, grosse Stachelfalle, Laserauge, Prellkreisel, Zugschalter, Druckschalter, Fliesen
#include "fallen.h"
enum{N_,A_KNO,A_ROT,G_STEIN,G_HELL,G_DUNK,G_NISCHE,C_KUG,C_KLAUE,C_FUSS,C_AUGE,D_PLATTE,D_DORN,D_KAPPE,F_GOLD,F_DUNK,F_DORN,F_STEIN,L_HOLZ,L_AUGE,B_BLAU,B_ROLLE,B_RAHMEN,Z_STEIN,Z_DUNK,Z_SCHUPPE,Z_BUEGEL,S_PLATTE,S_STAB,S_KERN,T_FLIESE,Z_HELL,G_FASS,S_LOCH};
static const float PA[16][3]={{0},{255,255,255},{205,90,49},{180,41,41},{230,115,115},{41,41,41},{189,189,205},{123,123,139}};
static const float PG[16][3]={{0},{49,49,49},{90,90,90},{172,123,82},{213,172,49},{123,74,74},{238,238,238},{164,164,164}};
static const float PF[16][3]={{0},{255,255,255},{205,49,24},{74,148,49},{156,213,115},{41,41,41},{255,213,57},{189,139,32}};
static const float PL[16][3]={{0},{41,32,32},{74,49,32},{106,74,49},{139,98,57},{172,139,90},{123,82,74},{98,65,65}};
static const float PB[16][3]={{0},{255,255,255},{255,131,180},{82,106,172},{148,172,238},{41,41,41},{255,180,82},{189,98,41}};
static const float PZ[16][3]={{0},{24,24,24},{74,49,41},{106,98,65},{156,156,123},{205,205,172},{115,82,32},{115,115,32}};
static const float PS[16][3]={{0},{24,24,41},{57,49,90},{82,74,123},{115,106,148},{164,156,197},{98,57,57},{74,32,32}};
static const float PT[16][3]={{0},{140,20,120},{0,0,90},{120,0,0},{0,110,0},{0,0,30},{120,170,215},{190,130,95}}; // Rechenpalette: 6 und 7 klar getrennt, sonst Streifen
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,1,.25f,1,.85f,1.02f,0},{3,4,.0f,.75f,.75f,1.12f,1},{2,7,.1f,.95f,.7f,1.08f,.3f},{7,6,.1f,1,.75f,1.03f,.5f},{1,2,.2f,1,.8f,1.1f,0},{1,2,.0f,.7f,.8f,1,0},
 {3,4,.0f,.8f,.75f,1.1f,1},{7,1,.25f,1,.8f,1.04f,.5f},{5,7,.0f,.75f,.8f,1.05f,.5f},{3,2,0,.5f,1,1.3f,1},{1,2,.35f,1,.8f,1.1f,.3f},{7,6,.25f,1,.8f,1.03f,.5f},{7,6,.15f,1,.8f,1.05f,.3f},
 {7,6,.0f,.72f,.62f,1.06f,.9f},{5,7,.0f,.35f,.8f,1,.2f},{7,1,.45f,1,.8f,1.04f,.4f},{3,4,.1f,1,.7f,1.1f,1},{4,5,.0f,1,.68f,1.08f,.2f},{7,6,.0f,1,.7f,1.05f,.6f},{3,4,.0f,.60f,.78f,1.06f,.7f},{7,6,.2f,1,.75f,1.08f,.8f},{5,3,.0f,.3f,.8f,1,0},
 {3,5,.15f,1,.68f,1.06f,.2f},{2,3,.0f,.7f,.7f,1.05f,0},{2,7,.2f,1,.75f,1.1f,.4f},{2,6,.12f,.85f,.75f,1.05f,.5f},{2,5,.05f,.68f,.75f,.98f,.35f},{2,5,-.15f,.72f,.75f,1.0f,.8f},{2,3,0,1,.7f,1.2f,.4f},{7,6,.0f,.10f,.72f,1.03f,.08f},{4,5,.0f,1,.7f,1.05f,.3f},{7,6,.0f,.8f,.68f,1.05f,.4f},{1,2,0,.5f,.8f,1,0}};
static Tr leer(){return{1e9f,0};}
static Tr totenkopf(V b){Tr t=leer();float k=smin(ell(b-V{0,.7f,0},{3.35f,3.0f,3.0f}),ell(b-V{0,-1.7f,.8f},{2.1f,1.5f,2.0f}),.8f);V s=b;s.x=fabsf(b.x);k=std::max(k,-ell(s-V{1.35f,-.05f,2.9f},{1.0f,1.05f,1.3f}));u(t,k,A_KNO);return t;}
static Tr statue(V b){Tr t=leer();V s=b;s.x=fabsf(b.x);auto R=[](float c,float r,float z=0){return V{c-8,12-r,z};};
  u(t,kiste(b-V{0,-3.8f,-3},{7.45f,7.7f,1.6f},.4f),G_NISCHE); // Rueckwand
  u(t,kiste(b-V{0,-10.0f,0},{7.5f,1.5f,3.4f},.5f),G_HELL);u(t,kiste(b-V{0,-8.0f,-.4f},{6.5f,.9f,2.7f},.3f),G_STEIN);
  for(float x:{2.2f}){u(t,kap(s,{x,-2.5f,-.3f},{x+.3f,-6.6f,.3f},1.35f),G_STEIN);u(t,ell(s-V{x+.4f,-6.7f,1.3f},{1.5f,.9f,1.9f}),G_HELL);}
  u(t,ell(b-V{0,1.2f,0},{4.4f,3.6f,2.6f}),G_STEIN);for(int i=0;i<4;i++)u(t,kegel(s,{.6f+1.5f*i,-1.0f,1.6f-.3f*i},{.7f+1.7f*i,-4.0f,1.5f-.3f*i},1.0f,.75f),G_STEIN);
  // Fluegel ueber den Schultern
  for(int i=0;i<3;i++){float a=i*.9f;u(t,kegel(s,{2.4f+a*.5f,4.2f-a*1.5f,-.8f+.4f*i},{7.0f,10.9f-a*2.6f,-1.2f+.5f*i},1.25f,.55f),i==1?G_STEIN:G_HELL);}
  u(t,ell(s-V{4.3f,3.0f,.8f},{2.1f,1.7f,2.0f}),G_HELL);
  // Helm mit Sehschlitz und Kamm
  float h=ell(b-V{0,7.4f,.6f},{2.75f,3.3f,2.8f});u(t,h,G_HELL);u(t,std::max(h-.35f,fabsf(b.x)-.45f),G_STEIN);u(t,kegel(b,{0,9.6f,.2f},{0,11.4f,-.3f},.8f,.35f),G_HELL);u(t,std::max(h-.12f,std::max(fabsf(b.y-7.2f+.15f*s.x)-.42f,s.x-2.0f)),G_DUNK);
  // Schwert rechts, Schild links
  V g=R(12.2f,14.6f,3.4f);u(t,kegel(b,g,R(12.2f,5.6f,2.6f),.8f,.25f),G_HELL);u(t,kap(b,g+V{-1.5f,.1f,0},g+V{1.5f,.1f,0},.45f),G_STEIN);u(t,kap(b,g,g+V{0,-1.8f,.2f},.5f),G_DUNK);u(t,len(b-g-V{0,-.9f,.3f})-.95f,G_HELL);
  V c=b-V{-3.4f,-.6f,3.2f};float ys=c.y;float w=2.9f*sqrtf(std::max(0.f,1-powf(cl(ys<0?-ys/4.3f:ys/7.5f,0,1),2)));float sc=std::max(std::max((fabsf(c.x)-w)*.75f,fabsf(ys+.6f)-3.7f),fabsf(c.z+.10f*c.x*c.x)-.55f);u(t,sc,G_HELL);
  u(t,kiste(c-V{0,0,.6f},{.35f,2.9f,.3f},.1f),G_STEIN);u(t,kiste(c-V{0,.9f,.6f},{2.0f,.35f,.3f},.1f),G_STEIN);return t;}
static Tr kristall(V b){Tr t=leer();V s=b;s.x=fabsf(b.x);
  u(t,len(b-V{0,2.9f,.4f})-4.45f,C_KUG);
  float k=smin(kette(s,{{0,-3.0f,3.0f},{4.6f,-2.0f,2.0f},{6.4f,.2f,1.0f}},{1.3f,1.4f,.9f},.8f),kegel(s,{6.4f,.2f,1.0f},{5.6f,2.6f,1.6f},.9f,.2f),.6f);u(t,k,C_KLAUE);
  u(t,smin(ell(b-V{0,-4.0f,-.3f},{6.2f,2.9f,4.0f}),ell(b-V{0,-6.2f,0},{5.0f,1.4f,3.8f}),.8f),C_FUSS);
  u(t,ell(b-V{0,-5.0f,3.4f},{1.2f,1.1f,1.0f}),C_KLAUE);u(t,ell(s-V{3.0f,-4.9f,2.9f},{1.2f,.75f,.8f}),C_AUGE);
  for(float x:{2.0f,4.4f})u(t,len(s-V{x,-6.9f+.05f*x*x,3.4f-.12f*x*x})-.55f,C_KLAUE);return t;}
static Tr dornblock(V b){Tr t=leer();V s{fabsf(b.x),fabsf(b.y),b.z};V d=s.x>s.y?s:V{s.y,s.x,s.z};
  float k=stumpf(b,5.9f,3.4f,2.4f);k-=0;u(t,k,D_PLATTE);u(t,stumpf(b-V{0,0,1.8f},3.0f,2.2f,1.8f),D_KAPPE);
  for(float y:{1.05f,3.4f})u(t,kegel(d,{4.2f,y,1.3f},{7.55f,y*1.12f,.8f},.85f,.10f),D_DORN);u(t,kegel(s,{4.0f,4.0f,1.6f},{7.3f,7.3f,1.0f},1.05f,.12f),D_DORN);
  for(float x:{4.3f})u(t,len(s-V{x,.0f,1.9f})-.01f,D_DORN);return t;}
static Tr falle(V b,bool gross){Tr t=leer();V s{fabsf(b.x),fabsf(b.y),b.z};V d=s.x>s.y?s:V{s.y,s.x,s.z};float r=hypotf(b.x,b.y);
  u(t,ell(b,{9.8f,9.8f,2.0f}),F_DUNK);
  float dk=(s.x+s.y)*.7071f,qu=fabsf(s.x-s.y)*.7071f; // entlang und quer zur Diagonale
  float ar=hypotf(r-9.6f,(b.z-1.6f)*.9f)-1.85f;ar=std::max(ar,qu-4.9f);u(t,ar,F_GOLD);float ai=hypotf(r-6.2f,(b.z-2.0f)*.9f)-1.15f;ai=std::max(ai,qu-3.2f);u(t,ai,F_GOLD);
  u(t,ell(b-V{0,0,2.0f},{4.3f,4.3f,3.0f}),F_GOLD);u(t,ring(rx(b-V{0,0,2.4f},1.5708f),4.3f,.75f),F_GOLD);
  u(t,ell(d-V{7.6f,0,2.2f},{2.2f,2.6f,1.6f}),F_GOLD);for(float y:{1.5f})u(t,kegel(d,{8.6f,y,2.0f},{gross?15.7f:15.0f,y*.9f,1.4f},.95f,.22f),F_DORN);
  {V q{dk,qu,b.z};u(t,ell(q-V{12.6f,0,2.0f},{1.7f,2.1f,1.6f}),F_STEIN);u(t,kegel(q,{13.4f,0,2.0f},{21.4f,0,1.2f},1.75f,.12f),F_DORN);if(gross)for(float w:{.24f}){V e=V{q.x*cosf(w)+q.y*sinf(w),-q.x*sinf(w)+q.y*cosf(w),q.z};u(t,kegel(e,{11.0f,0,1.6f},{18.6f,0,1.2f},1.1f,.12f),F_DORN);}}
  return t;}
// Laserauge: Linse mit Laengsachse x, Woelbung o nach +y und u_ nach -y, Auge auf der oberen Haelfte
static Tr laser(V p,float o,float u_,float ay,float ir){Tr t=leer();float x=fabsf(p.x),e=powf(std::max(0.f,1-powf(x/11.8f,1.7f)),.9f);float yo=o*e,yu=u_*e;float k=std::max(p.y-yo,-p.y-yu)*.75f;float h=.5f+1.5f*e-.05f*p.y*p.y;k=std::max(k,fabsf(p.z)-h);k=std::max(k,x-11.7f);u(t,k,L_HOLZ);
  V q=p-V{0,ay,1.6f};float yy=.8f;float r=hypotf(q.x,q.y/yy);float kl=std::max(p.y-o+.1f,-p.y-u_+.1f);u(t,std::max(hypotf(r-ir,q.z)-.5f,kl),L_HOLZ);u(t,std::max(ell(q+V{0,0,.3f},{ir,ir*yy,1.3f}),kl),L_AUGE);return t;}
static Tr kreisel(V b){Tr t=leer();V s{fabsf(b.x),fabsf(b.y),b.z};float r=std::max(hypotf(b.x,b.y),(s.x+s.y)*.7071f*1.03f);
  float w=std::max(r-14.6f,std::max(4.1f-s.x,4.1f-s.y));u(t,std::max(w,fabsf(b.z)-1.0f-.9f*ss(0,-2.2f,w))*.8f,B_BLAU);u(t,std::max(fabsf(w)-.32f,fabsf(b.z)-1.7f)*.8f,B_BLAU);
  V d=s.x>s.y?s:V{s.y,s.x,s.z};u(t,std::max(hypotf(d.x-11.6f,d.z)-2.6f,d.y-3.6f),B_ROLLE);u(t,std::max(hypotf(d.x-11.6f,d.z)-2.95f,fabsf(d.y-3.5f)-.45f),B_RAHMEN);
  float dk=(s.x+s.y)*.7071f,qu=fabsf(s.x-s.y)*.7071f;u(t,std::max(hypotf(qu,b.z)-2.1f,dk-5.0f),B_ROLLE);u(t,len(b-V{0,0,1.0f})-2.6f,B_ROLLE);return t;}
static Tr zug(int n,V b){Tr t=leer();V s=b;s.x=fabsf(b.x);
  if(n==0){u(t,kiste(b-V{0,6.0f,0},{5.3f,3.4f,2.2f},.8f),Z_STEIN);u(t,kap(s,{4.3f,9,1.3f},{4.3f,3.3f,1.3f},1.15f),Z_HELL);u(t,kap(s,{1.7f,9,1.6f},{1.7f,3.3f,1.6f},1.0f),Z_HELL);
    u(t,kiste(b-V{0,2.1f,.2f},{5.5f,.75f,2.9f},.4f),Z_STEIN);u(t,kiste(b-V{0,.9f,0},{5.0f,1.5f,2.2f},.7f),Z_DUNK);u(t,kap(b,{0,0,1.0f},{0,-4.6f,1.0f},1.05f),Z_HELL);u(t,kiste(b-V{0,-3.6f,.6f},{2.3f,.6f,1.8f},.4f),Z_STEIN);
    u(t,kiste(b-V{0,-5.7f,.3f},{7.5f,1.75f,2.4f},1.2f),Z_HELL);for(float x:{5.8f})u(t,ell(s-V{x,-5.5f,2.3f},{.7f,.7f,.6f}),Z_DUNK);}
  if(n==1){u(t,kiste(b-V{0,6.0f,.2f},{7.7f,1.6f,3.0f},.7f),Z_HELL);u(t,kiste(b-V{0,3.0f,-.6f},{7.0f,2.4f,2.0f},.5f),Z_STEIN);
    u(t,kette(s,{{6.6f,4.8f,1.4f},{6.9f,1.4f,1.4f}},{.85f,.8f},.3f),Z_HELL);u(t,kap(s,{7.0f,1.4f,1.0f},{7.0f,-2.2f,1.0f},.34f),Z_DUNK);u(t,ell(b-V{0,2.5f,1.4f},{1.5f,2.3f,1.2f}),Z_HELL);
    u(t,kette(s,{{1.4f,4.1f,1.5f},{4.0f,4.5f,1.5f},{6.0f,3.6f,1.5f}},{.45f,.6f,.4f},.4f),Z_HELL);u(t,len(s-V{3.9f,2.5f,1.2f})-1.25f,Z_DUNK);}
  if(n==2){float k=std::max(ell({b.x,std::min(b.y+3.4f,0.f),b.z},{3.7f,4.3f,2.4f}),b.y-9);u(t,k,Z_SCHUPPE);for(int i=0;i<6;i++){float y=8.0f-i*2.6f;V q=b-V{0,y+.28f*s.x*.0f,1.5f};q.y-=.25f*(s.x)-.2f;u(t,std::max(ell(q,{3.1f,1.5f,1.35f}),0.f+s.x-3.0f),Z_SCHUPPE);}}
  if(n==3){u(t,kette(s,{{0,4.6f,.6f},{4.5f,5.0f,.4f},{7.4f,6.4f,0}},{1.3f,1.2f,1.0f},.8f),Z_BUEGEL);u(t,std::max(hypotf(b.x,b.z)-3.3f,fabsf(b.y-6.0f)-1.9f),Z_BUEGEL);u(t,std::max(hypotf(b.x,b.z)-3.7f,fabsf(b.y-3.9f)-.6f),Z_BUEGEL);u(t,kette(s,{{4.4f,4.2f,.8f},{4.6f,1.6f,1.2f},{6.2f,-1.0f,1.0f}},{1.0f,.8f,.25f},.4f),Z_BUEGEL);u(t,kegel(s,{7.0f,4.6f,.4f},{7.3f,1.6f,.6f},.9f,.15f),Z_BUEGEL);}
  return t;}
static Tr druck(V b){Tr t=leer();V c=b;c.x-=.34f*(b.z+0);c.y-=.42f*b.z;float ec=(-b.x-b.y)*.7071f-8.1f;
  float k=std::max(stumpf(c,7.45f,5.9f,2.0f),ec);k=std::min(k,std::max(stumpf(c-V{.2f,.2f,1.2f},5.2f,4.4f,1.7f),ec+1.8f));V m=b-V{.5f,.5f,0};float r=std::max(fabsf(m.x),fabsf(m.y));k=std::max(k,2.55f-r);u(t,k*.85f,S_PLATTE);
  u(t,std::max(std::max(fabsf(r-2.9f)-.42f,b.z-3.35f),-b.z)*.9f,S_PLATTE);u(t,std::max(r-2.8f,fabsf(b.z)-.8f),S_LOCH);
  float kr=std::min(std::max(fabsf(m.x)-.55f,fabsf(m.y)-1.6f),std::max(fabsf(m.y)-.55f,fabsf(m.x)-1.6f));u(t,std::max(kr,fabsf(b.z)-1.9f)*.9f,S_STAB);return t;}
static Tr stab(V b,V a,V e,float r,float g){Tr t=leer();float k=kap(b,a,e,r);if(g>0){V m=a+(e-a)*g;V d=norm(e-a);float al=dot(b-m,d);k+=.42f*exp2f(-al*al*9);}u(t,k*.9f,S_STAB);return t;}
static Tr platte(V b,float w,float h,float nei){Tr t=leer();V q=b;q.y+=nei*b.x;u(t,kiste(q,{w,h,.8f},.25f)*.9f,T_FLIESE);return t;}
static Tr scherbe(V b){Tr t=leer();b=b*1.32f;auto E=[&](V p,std::vector<V>n,float r){float k=-1e9f;for(V a:n)k=std::max(k,dot(p,norm(a)));return k-r;};
  u(t,E(b-V{-.7f,1.4f,0},{{-1,.5f,.5f},{0,1,.4f},{1,.5f,.6f},{.3f,-1,.4f},{-.7f,-1,.3f},{-.2f,.2f,1},{0,0,-1}},2.15f),T_FLIESE);
  u(t,E(b-V{1.9f,-1.2f,.4f},{{1,.4f,.5f},{-.4f,1,.5f},{.4f,-1,.4f},{-1,-.3f,.4f},{.1f,.3f,1},{0,0,-1}},1.35f),T_FLIESE);u(t,E(b-V{-1.7f,-2.0f,.4f},{{1,.6f,.5f},{-.5f,1,.5f},{.2f,-1,.4f},{-1,-.4f,.4f},{0,.2f,1},{0,0,-1}},1.05f),T_FLIESE);return t;}
static Tr schiene(V b,bool ende){Tr t=leer();float y=ende?std::min(b.y+.5f,0.f):0;float r=hypotf(b.x,y);u(t,std::max(fabsf(r-2.45f)-.95f,fabsf(b.z)-1.7f)*.9f,Z_STEIN);u(t,std::max(r-1.75f,fabsf(b.z)-.7f),Z_DUNK);u(t,std::max(std::max(fabsf(b.x)-.62f,ende?-b.y-.9f:-9.f),fabsf(b.z)-1.5f),Z_HELL);return t;}
int main(int c,char**v){auto auf=[](V p){return bild(p);};
  auto nz=[](Probe&,V,V,int,float,float){};
  Figur A;A.pal=PA;A.st=ST;A.kont=7;A.kst=.55f;A.deko=[](Probe&q,V b,V n,int f,float k,float sp){float x=b.x,y=b.y,ax=fabsf(x);if(q.m==A_KNO){ueber(q,5,7,.1f,.9f,ei(ax,y,1.35f,-.05f,.95f,1.05f));ueber(q,5,7,.2f,.9f,ei(x,y,0,-1.4f,.32f,.4f,.1f));ueber(q,7,5,.5f,.9f,.9f*(y<-2.2f)*lin(fmodf(ax+.45f,.9f)-.45f,.2f));}};
  dazu(A,"A0",totenkopf,0,1.0f,0,.1f,auf,8,8);alle(A,v[1]);
  Figur O;O.pal=PA;O.st=ST;O.kont=3;O.kst=.5f;O.deko=[](Probe&q,V b,V n,int f,float k,float sp){ueber(q,1,4,.1f,1.02f,.95f*ei(b.x,b.y,-1.1f,1.2f,.75f,.65f,.25f));};
  dazu(O,"A1",[](V b){Tr t=leer();V s{fabsf(b.x),fabsf(b.y),b.z};float k=std::max(len(b)-3.45f,((s.x+s.y)*.7071f+fabsf(b.z)*.55f-2.95f)*.8f);u(t,k,A_ROT);return t;},0,1,0,0,auf,8,8);alle(O,v[1]);
  Figur G;G.pal=PG;G.st=ST;G.kont=1;G.glanz=6;G.deko=[](Probe&q,V b,V n,int f,float k,float sp){float s=sinf(b.x*3.1f+b.y*1.7f)*sinf(b.y*2.9f-b.x*1.1f);if(f==0&&(q.m==G_STEIN||q.m==G_HELL))ueber(q,2,7,.3f,.95f,.10f*ss(.55f,.85f,s));if(q.m==G_NISCHE)ueber(q,1,2,.1f,.85f,.6f*std::max(lin(fmodf(b.y+20,3.2f)-1.6f,.16f),0.f));};
  dazu(G,"G0",statue,0,1,0,0,auf,16,24);G.deko=[](Probe&q,V b,V n,int f,float k,float sp){if(q.m==D_KAPPE&&n.z>.8f)ueber(q,7,2,.12f,1.0f,.9f*(std::max(fabsf(b.x),fabsf(b.y))<1.6f));if(q.m==D_PLATTE)ueber(q,1,2,.2f,.9f,.5f*lin(fabsf(fabsf(b.x)-fabsf(b.y)),.35f));if(f==0){float s=sinf(b.x*3.1f+b.y*1.7f)*sinf(b.y*2.9f-b.x*1.1f);if(q.m==G_STEIN||q.m==G_HELL)ueber(q,2,7,.3f,.95f,.10f*ss(.55f,.85f,s));if(q.m==G_NISCHE)ueber(q,1,2,.1f,.85f,.6f*lin(fmodf(b.y+20,3.2f)-1.6f,.16f));}if(q.m==Z_SCHUPPE)ueber(q,1,2,.4f,.9f,.35f*ss(.35f,.1f,n.z));};
  dazu(G,"G1",dornblock,1,1,0,0,auf);dazu(G,"G2",[](V b){return zug(2,b);},1,1,0,0,auf);dazu(G,"G3",[](V b){return zug(3,b);},1,1,0,0,auf);alle(G,v[1]);
  Figur C;C.pal=PA;C.st=ST;C.deko=[](Probe&q,V b,V n,int f,float k,float sp){float x=b.x,y=b.y;if(q.m==C_KUG){ueber(q,1,4,.0f,1.03f,ei(x,y,-1.7f,4.7f,1.1f,.85f,.25f)+ei(x,y,-3.0f,3.2f,.4f,.5f,.15f));ueber(q,4,1,.35f,1.1f,.6f*ei(x,y,1.5f,1.0f,1.9f,1.4f,.9f));}
    if(q.m==C_FUSS)ueber(q,7,1,.3f,1,.55f*lin(y+3.3f+.04f*x*x,.22f));if(q.m==C_AUGE)ueber(q,1,4,.2f,1.1f,ei(fabsf(x),y,2.8f,-4.7f,.35f,.3f,.1f));};dazu(C,"C0",kristall,0,1,0,0,auf);alle(C,v[1]);
  Figur F;F.pal=PF;F.st=ST;F.deko=[](Probe&q,V b,V n,int f,float k,float sp){float r=hypotf(b.x,b.y);if(q.m==F_GOLD){ueber(q,1,6,.15f,1.05f,ss(1.7f,1.1f,r));ueber(q,7,5,.4f,.8f,.7f*lin(r-2.6f,.25f));}if(q.m==F_DORN)ueber(q,7,5,.3f,.9f,.0f);};
  dazu(F,"F0",[](V b){return falle(b,false);},0,1,8,-8,auf);dazu(F,"F1",[](V b){return falle(b,true);},1,.97f,8,-8,auf);alle(F,v[1]);
  Figur L;L.pal=PL;L.st=ST;L.kont=1;L.glanz=5;L.deko=[](Probe&q,V p,V n,int f,float k,float sp){float ir=f?2.1f:2.9f,ay=f?-.7f:.55f;float x=p.x,y=(p.y-ay)/.8f;if(q.m==L_AUGE){float r=hypotf(x,y);ueber(q,7,1,.35f,.9f,lin(r-ir*.74f,.32f));ueber(q,1,1,0,.9f,ss(ir*.50f,ir*.38f,r));ueber(q,5,5,0,1.35f,ei(x,y,-ir*.3f,ir*.3f,ir*.17f,ir*.17f,.1f));}else ueber(q,3,1,.2f,.9f,.42f*ss(.6f,.92f,sinf(p.x*.5f+p.y*3.4f)));};
  auto H=[](V p){V b=bild(p);return b;};auto V_=[](V p){V b=bild(p);return V{b.y,-b.x,b.z};}; // Wand rechts: Modell -y = Bild links
  Fn La=[](V b){return laser(b,3.35f,3.35f,.55f,2.9f);},Lb=[](V b){return laser(b,.55f,3.0f,-.7f,2.1f);},Lc=[](V b){return laser(b,2.95f,3.75f,.55f,2.9f);},Ld=[](V b){return laser(b,.95f,3.0f,-.7f,2.1f);};
  dazu(L,"L0",La,0,1,0,0,H,24,8);dazu(L,"L1",Lb,1,1,0,-.4f,H,24,8);auto VV=[](V p){V b=bild(p);return V{b.y,b.x,b.z};};(void)V_;dazu(L,"L2",Lc,0,1,.5f,0,VV,8,24);dazu(L,"L3",Ld,1,1,-.4f,0,VV,8,24);alle(L,v[1]);
  Figur B;B.pal=PB;B.st=ST;B.deko=[](Probe&q,V b,V n,int f,float k,float sp){V s{fabsf(b.x),fabsf(b.y),b.z};V d=s.x>s.y?s:V{s.y,s.x,s.z};if(q.m==B_ROLLE){float dk=(s.x+s.y)*.7071f,qu=fabsf(s.x-s.y)*.7071f;float a=dk<7&&s.x<6&&s.y<6?qu:fabsf(d.x-11.6f);ueber(q,1,6,.05f,1.03f,ss(.95f,.55f,a));}
    if(q.m==B_BLAU){float r=hypotf(b.x,b.y);ueber(q,3,5,.25f,.85f,.6f*lin(r-12.6f,.2f));ueber(q,4,1,.35f,1.05f,.55f*ei(s.x,s.y,7.6f,9.0f,1.6f,1.1f,.8f));ueber(q,5,3,.3f,.9f,ei(s.x,s.y,5.6f,5.6f,.55f,.55f));}};dazu(B,"B0",kreisel,0,1,8,-8,auf);alle(B,v[1]);
  Figur Z;Z.pal=PZ;Z.st=ST;Z.kont=1;Z.glanz=5;Z.deko=[](Probe&q,V b,V n,int f,float k,float sp){float ax=fabsf(b.x);if(f==1&&q.m==Z_DUNK&&ax<6){ueber(q,1,2,.0f,.95f,1);ueber(q,5,5,0,1.15f,ei(ax,b.y,3.6f,2.8f,.32f,.32f,.1f));}};
  dazu(Z,"Z0",[](V b){return zug(0,b);},0,1,0,0,auf);dazu(Z,"Z1",[](V b){return zug(1,b);},1,1,0,0,auf);alle(Z,v[1]);
  Figur S;S.pal=PS;S.st=ST;S.kont=1;S.glanz=5;S.deko=nz;dazu(S,"S0",druck,0,1,0,0,auf);
  auto W=[&](const char*n,V a,V e,float r,float g,int bw,int bh){dazu(S,n,[=](V b){return stab(b,a,e,r,g);},0,1,0,0,auf,bw,bh);};
  W("S1",{-5.3f,.1f,0},{4.1f,.1f,0},2.25f,.5f,16,8);W("S2",{0,9,0},{0,-1.3f,0},2.35f,0,8,8);W("S3",{0,.3f,0},{0,-9,0},2.35f,0,8,8);W("S4",{2.8f,2.4f,0},{-4.3f,-5.0f,0},2.2f,.5f,16,16);W("S5",{.5f,-.4f,0},{.5f,-.5f,0},1.2f,0,8,8);
  dazu(S,"S6",[](V b){Tr t=leer();b=b-V{.5f,-.5f,0};u(t,std::min(std::max(fabsf(b.x)-.9f,fabsf(b.y)-2.1f),std::max(fabsf(b.y)-.9f,fabsf(b.x)-2.1f))+std::max(0.f,fabsf(b.z)-1),S_STAB);u(t,len(b)-1.4f,S_STAB);return t;},0,1,0,0,auf,8,8);alle(S,v[1]);
  Figur T;T.pal=PT;T.st=ST;T.kont=1;T.glanz=6;T.deko=[](Probe&q,V b,V n,int f,float k,float sp){if(f!=1&&f!=2){float g=f==0?4.3f:f==3?2.6f:.75f;ueber(q,6,7,.1f,1.0f,.85f*ss(-g+.2f,-g-.2f,b.x));}if(f==1){float m=std::max(fabsf(b.x),fabsf(b.y));ueber(q,7,1,.55f,.8f,.75f*lin(m-3.7f,.24f));ueber(q,6,7,.2f,1.05f,.7f*lin(m-3.3f,.2f));{float w=atan2f(b.y,b.x)/1.5708f;w=fabsf(w-roundf(w));ueber(q,6,7,.05f,1.02f,.9f*lin(hypotf(b.x,b.y)-2.7f,.42f)*ss(.36f,.30f,w));}}};
  auto fl=[](V b){Tr t=leer();u(t,stumpf(b,5.6f,4.9f,.9f),T_FLIESE);return t;};dazu(T,"T0",fl,1,1,4,-4,auf,8,8);dazu(T,"T1",fl,1,.98f,4,-4,[](V p){return rz(bild(p),.7854f);},8,8);
  dazu(T,"T2",[](V b){return platte(b,5.6f,5.4f,.27f);},0,1,0,0,auf);dazu(T,"T3",[](V b){return platte(b,3.7f,3.9f,.40f);},3,1,-.1f,-.6f,auf);dazu(T,"T4",[](V b){return platte(b,1.2f,3.2f,.9f);},4,1,-.4f,-1.2f,auf);dazu(T,"T5",scherbe,2,1,0,0,auf,8,8);alle(T,v[1]);}
