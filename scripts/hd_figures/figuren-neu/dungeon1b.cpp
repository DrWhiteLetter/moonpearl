// Bogen 031: Stalfos (Kopf, Leib, Knochen), Knochenhaufen, Bari/Biri, Bari unter Strom
#include "dungeon1_knochen.h"
enum{B_GEL=T_FREI,B_SAUM,B_FANG,B_BLITZ,B_LICHT};
static const float P1[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float P2[16][3]={{0},{255,255,255},{74,82,213},{98,189,197},{164,255,222},{41,41,41},{139,213,255},{123,148,255}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{6,1,.0f,.96f,.80f,1.02f,.5f},{6,1,.0f,.30f,.72f,1.05f,.4f},{5,5,0,0,.75f,1.05f,0},{6,1,.35f,1,.8f,1.02f,.5f},{6,1,.93f,.93f,1,1,0},
 {2,7,.0f,.38f,.74f,1.12f,1.f},{6,1,.25f,1,.8f,1.03f,.4f},{3,4,.1f,1,.75f,1.05f,.4f},{1,1,0,0,1,1,0},{7,6,.2f,1,.95f,1.12f,1}};
struct Ger{V hl,hr,fl,fr;float neig=0;int ohne=0;V el{0,0,0},er{0,0,0};};
static Tr gerippe(V p,const Ger&G){Tr t{1e9f,0};V o=p;o=rx(o-V{0,4,0},G.neig)+V{0,4,0};V s=o;s.x=fabsf(o.x);
  u(t,ell(o-V{0,8.3f,-.2f},{2.75f,3.2f,1.75f}),T_DUNK);
  float R[]={3.35f,3.55f,3.1f},Y[]={10.0f,8.35f,6.75f};float ri=1e9f;for(int i=0;i<3;i++){V q=rx(o-V{0,Y[i],0},.22f);q.z*=1.35f;ri=std::min(ri,ring(q,R[i],.56f)*.8f);}u(t,ri,T_KNO);
  u(t,kap(o,{0,10.4f,2.5f},{0,6.6f,2.2f},.62f),T_KNO);u(t,kap(o,{0,4,-.8f},{0,12.0f,-.8f},.62f),T_KNO);
  for(float y:{5.7f,4.8f})u(t,ell(o-V{0,y,0},{1.05f,.5f,1.05f}),T_KNO);
  float be=smin(ell(s-V{1.5f,3.9f,0},{1.55f,1.15f,1.1f}),kap(s,{0,3.5f,.5f},{1.3f,3.7f,.4f},.6f),.5f);u(t,be,T_GEL);
  V S{3.7f,10.2f,0};u(t,kegel(s,{.4f,10.8f,1.6f},{3.4f,10.5f,.2f},.5f,.55f),T_KNO);u(t,len(s-S)-1.0f,T_GEL);
  for(int g=-1;g<=1;g+=2){if(g<0?G.ohne&1:G.ohne&2)goto bein;{V a=V{g*3.7f,10.2f,0};a=rx(a-V{0,4,0},-G.neig)+V{0,4,0};V h=g<0?G.hl:G.hr;V e=g<0?G.el:G.er;if(e.y==0)e=knick(a,h,3.3f,3.3f,{g*1.f,-.2f,-.5f});
    knochen(t,p,a,e);knochen(t,p,e,h,.52f);u(t,len(p-e)-.82f,T_GEL);V d=norm(h-e);V n=norm(cross(d,V{0,0,1}));float hd=len(p-h-d*.7f)-.85f;for(int i=-1;i<=1;i++)hd=smin(hd,kap(p,h+d*.9f+n*(i*.45f),h+d*2.0f+n*(i*.7f),.3f),.2f);u(t,hd,T_KNO);}
    bein:{V f=g<0?G.fl:G.fr;V hu{g*1.9f,3.7f,0},an=f+V{0,.8f,-.3f};V kn=knick(hu,an,2.0f,2.0f,{g*.35f,0,1});knochen(t,p,hu,kn,.55f);knochen(t,p,kn,an,.5f);u(t,smin(ell(p-f-V{0,.55f,.9f},{1.15f,.62f,1.75f}),len(p-f-V{0,.7f,-.4f})-.75f,.5f),T_KNO);}}
  return t;}
static Tr haufen(V p){Tr t{1e9f,0};
  V a[][2]={{{-6.2f,.9f,1.5f},{1.5f,.7f,4.2f}},{{-3.0f,.8f,4.4f},{5.8f,1.0f,2.2f}},{{-5.8f,1.4f,-1},{-4.2f,8.6f,-2.0f}},{{5.6f,1.4f,-1.4f},{4.6f,7.8f,-2.6f}},{{-5.4f,2.2f,.4f},{4.8f,2.4f,-.4f}},{{-1.5f,.7f,5.4f},{3.4f,.7f,5.2f}}};
  for(auto&k:a)knochen(t,p,k[0],k[1],.62f);for(int i=0;i<3;i++){V q=rx(p-V{0,1.5f+i*.9f,-.5f},.3f+.2f*i);u(t,ring(q,4.4f-i*.3f,.5f),i==1?T_GEL:T_KNO);}
  u(t,ell(p-V{0,.9f,0},{5.6f,1.6f,3.8f}),T_DUNK);
  V q=rz(ry(p-V{.6f,6.0f,.6f},.35f),-.16f)*(1/.82f);Tr s=schaedel(q);s.d*=.82f;if(s.d<t.d)t=s;return t;}
// Bari im Bildraum, W = Breite
static Fn bari(float W,int strom){return[=](V p){V b=bild(p);Tr t{1e9f,0};V s=b;s.x=fabsf(b.x);float a=atan2f(b.x,b.z);
  float g=ell(b-V{0,1.3f,0},{W,W*.86f,W*.9f});float un=-2.6f-b.y-.35f*cosf(a*8);g=std::max(g,un*.8f);u(t,g-.05f,strom?B_LICHT:B_GEL);
  V q{b.x,(b.y+2.2f+.35f*cosf(a*8))*1.0f,b.z};float R=W*.86f;float d=hypotf(q.x/1.f,q.z)-R;u(t,(hypotf(d*.75f,q.y)-1.0f)*.8f,B_SAUM);
  u(t,ell(b-V{0,-2.8f,-1},{W*.78f,1.6f,W*.6f}),B_SAUM);
  float X[]={1.35f,3.3f,W*.80f};for(int i=0;i<3;i++){float x=X[i],w=i*1.9f+W;u(t,kette(s,{{x,-2.6f,1.6f-i},{x+.5f*sinf(w)+.2f*i,-4.4f,1.8f-i},{x-.35f*sinf(w)+.25f*i,-5.9f,1.8f-i},{x+.35f*i,-6.7f,2.0f-i}},{1.05f,.85f,.7f,.35f},.4f),B_FANG);}
  if(strom)for(int i=0;i<9;i++){float w=i*.698f+.35f;V r{cosf(w),sinf(w),0},n{-sinf(w),cosf(w),0};float L=i%2?7.4f:7.9f;if(r.y<-.3f)continue;V o{0,1.0f,2};V c=o+r*(W*.75f),m=o+r*(W*.95f)+n*.7f,m2=o+r*(W*1.02f)-n*.5f,e=o+r*L;e.y=std::min(e.y,7.3f);e.x=cl(e.x,-7.4f,7.4f);u(t,std::min({kegel(b,c,m,.5f,.45f),kegel(b,m,m2,.45f,.4f),kegel(b,m2,e+n*.4f,.4f,.12f)}),B_BLITZ);}
  return t;};}
int main(int c,char**v){
  Figur F;F.pal=P1;F.st=ST;F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y,ax=fabsf(x);
    if(!ges){if(q.m==T_KNO)ueber(q,6,1,.05f,mixf(.8f,1.05f,k),.8f*ss(.55f,.12f,bild(n).z));return;}if(ges==2){V Q=rz(ry(p-V{.6f,6.0f,.6f},.35f),-.16f)*(1/.82f);x=Q.x;y=Q.y;ax=fabsf(x);if(q.m==T_KNO&&len(Q)>7)return;p=Q;}
    if(q.m==T_DUNK&&p.z>1&&y>-2.8f)for(int s=-1;s<=1;s+=2){ueber(q,6,1,.35f,1.05f,ei(x,y,s*2.05f,-.75f,.55f,.62f,.25f));}
    if(q.m==T_ZAHN)ueber(q,5,6,.15f,.9f,.95f*ss(.75f,.95f,fabsf(cosf(x*2.2f*(1+.03f*x*x)+.0f)))*(p.z>0));
    if(q.m==T_ZAHN)ueber(q,5,6,.1f,.9f,.9f*lin(y+4.35f,.16f)*(p.z>0));
    if(q.m==T_KNO){float z=0;V nb=bild(n);ueber(q,6,7,.06f,mixf(.82f,1.05f,k),.95f*ss(.84f,.50f,nb.z)*(ges==1));
      if(p.z>0){z=std::max(strich(x,y,2.2f,5.2f,1.6f,3.9f,.34f),std::max(strich(x,y,1.6f,3.9f,2.7f,3.3f,.3f),strich(x,y,2.7f,3.3f,2.2f,2.3f,.26f)));z=std::max(z,.8f*strich(x,y,2.7f,3.3f,3.5f,3.4f,.22f));ueber(q,6,1,.2f,.85f,.8f*ei(ax,y,3.1f,-2.4f,.9f,.45f,.5f));ueber(q,5,5,0,.8f,ss(.9f,.7f,hypotf(ax-.28f,(y+2.45f)*.75f)*1.6f));}
      else{z=.0f;ueber(q,6,7,.15f,.9f,.85f*lin(y-1.2f-.12f*x*x+.22f*sinf(x*6),.2f)*(ax<3.6f));ueber(q,6,7,.15f,.9f,.85f*lin(x+.2f*sinf(y*5),.2f)*(y>1.2f));ueber(q,6,7,.3f,.8f,.6f*ss(-2.6f,-4.2f,y));}
      ueber(q,5,6,.1f,.85f,z);}};
  auto D=[](float yaw){return[=](V p){return ry(p,-yaw);};};
  const float Q=-1.0f,H=3.1416f;
  auto SK=[](V p){return schaedel(p);};dazu(F,"K0",SK,1,.98f,-.5f,1.3f,D(0));dazu(F,"K1",SK,1,.98f,-.3f,1.3f,D(Q));dazu(F,"K2",SK,1,.98f,-.5f,1.3f,D(H));
  auto G=[&](const char*n,Ger g,float yaw,float ox=0){dazu(F,n,[=](V p){return gerippe(p,g);},0,.98f,ox,-5.75f,D(yaw));};
  G("G0",{{-5.6f,4.6f,1.4f},{5.6f,4.6f,1.4f},{-2.5f,1.7f,-1.2f},{2.5f,.1f,1.2f}},0);
  G("G1",{{-3.2f,5.2f,4.2f},{4.2f,6.6f,-2.2f},{-1.4f,3.0f,4.4f},{1.4f,.9f,2.6f},-.25f},Q,.8f);
  G("G2",{{-6.2f,11.7f,.5f},{6.2f,11.7f,.5f},{-5.0f,.3f,1.0f},{5.0f,.3f,1.0f},0,0,{-6.4f,8.8f,.2f},{6.4f,8.8f,.2f}},0);
  G("G3",{{-5.6f,4.6f,1.4f},{5.6f,4.6f,1.4f},{-3.0f,.1f,.8f},{3.0f,.1f,.8f}},0);
  G("G4",{{-3.4f,5.6f,4.4f},{3.6f,5.2f,-3.0f},{-1.3f,1.0f,-3.6f},{1.3f,.2f,3.4f},.12f},Q,.4f);
  G("G5",{{-3.2f,4.8f,1.8f},{3.2f,5,1},{-1.4f,.1f,-.2f},{1.4f,.1f,.9f},0,2},Q,.3f);
  G("G6",{{-5.9f,11.6f,.5f},{5.9f,11.6f,.5f},{-3.0f,.1f,.8f},{3.0f,.1f,.8f},0,0,{-5.9f,8.6f,.2f},{5.9f,8.6f,.2f}},0);
  dazu(F,"R0",[](V p){V b=bild(p);Tr t=knch(b,{-.2f,2.3f,0},{.3f,-1.6f,0},.62f,T_KNO);u(t,len(b-V{.35f,-2.2f,.2f})-1.0f,T_KNO);return t;},0,1,-.5f,.6f,nullptr,8,8);
  dazu(F,"R1",[](V p){V b=bild(p);Tr t=knch(b,{.5f,2.2f,0},{-.3f,-1.6f,0},.62f,T_KNO);u(t,len(b-V{-.4f,-2.2f,.2f})-1.0f,T_KNO);return t;},0,1,-.3f,.4f,nullptr,8,8);
  dazu(F,"R2",[](V p){return knch(bild(p),{-5.0f,-1.2f,0},{5.0f,1.2f,0},1.0f,T_FLACH);},0,1,0,0,nullptr,16,8);
  dazu(F,"R3",[](V p){return knch(bild(p),{-1.5f,5.0f,0},{1.5f,-5.0f,0},1.0f,T_FLACH);},0,1,0,0,nullptr,8,16);
  dazu(F,"HA",haufen,2,.93f,0,-5.6f);alle(F,v[1]);
  Figur B;B.pal=P2;B.st=ST;B.frei=B_BLITZ;B.deko=[](Probe&q,V p,V n,int ges,float k,float sp){V b=bild(p);float x=b.x,y=b.y,ax=fabsf(x);
    if(q.m==B_GEL){ueber(q,7,6,.55f,1.08f,.8f*ei(x,y,0,3.7f,2.0f,.95f,.9f));ueber(q,7,6,.60f,1.0f,.75f*ss(-.6f,-2.4f,y));
      float X=ax-2.35f,Y=y-.5f,ob=.55f+.42f*X;ueber(q,2,5,.75f,.8f,ei(X,Y,0,0,1.9f,1.75f)*ss(.45f,.1f,Y-ob));float a=ei(X,Y,0,-.1f,1.4f,1.35f)*ss(.12f,-.12f,Y-ob);ueber(q,1,1,0,1.03f,a);ueber(q,5,2,.25f,.9f,a*ei(X,Y,-.4f,-.35f,.5f,.72f));
      ueber(q,1,1,0,1,.9f*ei(ax,y,2.6f,4.6f,.7f,.4f,.3f));}
    if(q.m==B_LICHT){ueber(q,6,1,.35f,1.1f,.8f*ei(x,y,0,1.2f,5.0f,4.6f,2.2f));
      float s=std::max(ei(x,y,0,2.0f,3.1f,2.9f),ei(x,y,0,-.6f,1.9f,1.5f));ueber(q,7,2,.5f,.95f,.9f*std::max(ei(x,y,0,2.0f,3.6f,3.4f),ei(x,y,0,-.6f,2.4f,2.0f)));ueber(q,1,1,0,1.05f,s);ueber(q,5,5,0,.9f,ei(ax,y,1.35f,1.5f,.95f,1.05f));ueber(q,5,5,0,.9f,ei(ax,y,.18f,.1f,.32f,.42f));ueber(q,5,7,.2f,.9f,(ax<1.6f)*std::max(lin(y+.95f,.16f),(y<-.45f&&y>-1.8f?1.f:0.f)*lin(fmodf(ax+.35f,.7f)-.35f,.15f)));}};
  dazu(B,"B0",bari(6.0f,0),0,1,0,-.2f);dazu(B,"B1",bari(6.9f,0),0,1,0,-.2f);dazu(B,"B3",bari(5.6f,0),0,.5f,0,0,nullptr,8,8);dazu(B,"B4",bari(6.8f,0),0,.5f,0,0,nullptr,8,8);dazu(B,"B2",bari(5.9f,1),0,1,0,-.2f);alle(B,v[1]);}
