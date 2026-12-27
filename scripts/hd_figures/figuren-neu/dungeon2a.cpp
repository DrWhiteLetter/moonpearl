// Gibdo (Bogen 035): bandagierte Mumie. Koepfe vorn, seitlich, hinten, schraeg vorn, schraeg hinten; Koerper dazu
#include "dungeon2_kern.h"
enum{G_NIX,G_BAND,G_BAND2,G_HAUT,G_AUGE,G_NACHT,G_LOSE};
static const float PAL[16][3]={{0},{255,255,255},{164,65,16},{41,156,41},{115,222,189},{41,41,41},{255,156,74},{205,106,41}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{4,1,.0f,.92f,.52f,1.04f,0},{4,1,.0f,.80f,.48f,1.0f,0},{7,6,.0f,.95f,.62f,1.10f,.4f},{1,1,0,0,.9f,1.08f,0},{5,5,0,0,.8f,1,0},{4,1,.1f,1,.55f,1.05f,0}};
// Bandage: Lagen entlang ph, jede ueberlappt die naechste
static void binde(Tr&t,float d,float ph,float dick=.2f){float f=fr(ph);u(t,d-dick*f,M(((int)floorf(ph)&1)?G_BAND2:G_BAND,f,hsh(floorf(ph))));}
static Tr kopfG(V p,float hx=1.5f){Tr t{1e9f,0};
  float h=smin(ell(p-V{0,.5f,0},{5.35f,5.9f,5.2f}),ell(p-V{0,-3.0f,.7f},{4.3f,3.3f,4.3f}),1.6f);
  float ph=p.y*.52f+p.x*.17f+.35f*sinf(p.x*.55f+p.z*.5f)+20;
  V g=rz(p-V{1.35f,1.55f,0},.20f);float au=(sqrtf(g.x*g.x/(3.3f*3.3f)+g.y*g.y/(1.75f*1.75f))-1)*1.6f;au=std::max(au,1-p.z);
  V n=rz(p-V{-1.1f,-3.35f,0},-.22f);float mu=(sqrtf(n.x*n.x/(2.6f*2.6f)+n.y*n.y/(1.15f*1.15f))-1)*1.1f;mu=std::max(mu,1-p.z);
  V b=rz(p-V{hx,2.4f,0},-.3f);float hi=(sqrtf(b.x*b.x/(2.9f*2.9f)+b.y*b.y/(2.3f*2.3f))-1)*2.1f;hi=std::max(hi,p.z+1);
  float off=std::min(au,std::min(mu,hi));
  Tr w{1e9f,0};binde(w,h,ph,.22f);
  // Querbinden in anderer Richtung, laufen ueber Stirn und Wange
  float q=dot(p,norm(V{-.62f,.78f,.1f}));w.m=w.m;u(w,std::max(h-.34f,fabsf(q-.1f)-.95f),M(G_LOSE,(q+.85f)/1.9f,.3f));
  float q2=dot(p,norm(V{.45f,.88f,-.1f}));u(w,std::max(h-.30f,fabsf(q2+2.6f)-.8f),M(G_LOSE,(q2+3.4f)/1.6f,.7f));
  w.d=std::max(w.d,-off);u(t,w.d,w.m);
  u(t,h+.55f,G_HAUT);u(t,len(p-V{1.25f,1.45f,3.95f})-1.62f,G_AUGE);
  // loses Ende am Hinterkopf
  float s=kette(p,{{{4.4f,2.6f,-.6f},.75f},{{5.9f,4.2f,-.8f},.62f},{{6.1f,6.3f,-1.0f},.3f}});V e=p;e.z=(p.z+.8f)*2.2f-.8f;s=kette(e,{{{4.3f,2.4f,-.8f},.8f},{{6.0f,3.6f,-.8f},.62f},{{6.2f,5.8f,-.8f},.28f}})*.45f;u(t,s,M(G_LOSE,.5f,.4f));
  return t;}
struct Pose{float yaw;V hl,hr,fl,fr;};
static void glied(Tr&t,V o,V a,V m,V b,float r0,float r1,float r2,float k0){float d=kette(o,{{a,r0},{m,r1},{b,r2}},.6f);V c=o-m;float l1=len(m-a);float al=dot(o-a,norm(m-a));if(al>l1)al=l1+dot(c,norm(b-m));binde(t,d,al*.62f+k0+.12f*sinf(o.x*2+o.z*2.5f)+20,.17f);}
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p;
  float r=smin(ell(o-V{0,7.6f,0},{3.9f,3.7f,2.8f}),ell(o-V{0,4.0f,0},{3.2f,2.3f,2.5f}),1.6f);
  binde(t,r,o.y*.60f+.16f*o.x+.2f*sinf(o.x*.9f)+20,.22f);
  float q=dot(o,norm(V{.7f,.7f,0}));u(t,std::max(r-.32f,fabsf(q-5.3f)-.75f),M(G_LOSE,(q-4.55f)/1.5f,.6f));
  float q2=dot(o,norm(V{-.7f,.7f,0}));if(o.z<0)u(t,std::max(r-.32f,fabsf(q2-5.0f)-.75f),M(G_LOSE,(q2-4.25f)/1.5f,.2f));
  u(t,kegel(o,{0,10,0},{0,12,.2f},2.0f,1.8f),G_NACHT);
  for(int g=-1;g<=1;g+=2){V a{g*3.8f,9.2f,0},ha=g<0?P.hl:P.hr;V el=knick(a,ha,3.3f,3.3f,{g*.7f,-.6f,-.5f});glied(t,o,a,el,ha,1.75f,1.4f,1.3f,.3f*g);
    V d=norm(ha-el),hc=ha+d*.9f,qv=norm(cross(d,V{0,1,.2f}));u(t,ell(o-hc,{1.25f,1.2f,1.25f})-.05f,M(G_LOSE,.5f,.5f));
    for(int i=-1;i<=1;i++)u(t,kette(o,{{hc+qv*(i*.8f)+d*.5f,.5f},{hc+qv*(i*.95f)+d*1.55f+V{0,-.15f,0},.42f},{hc+qv*(i*.9f)+d*2.0f+V{0,-.75f,0},.22f}},.2f),G_HAUT);
    // herabhaengendes Bindenende am Unterarm
    V w=el+(ha-el)*.45f;V c=o;c.z=(o.z-w.z)*2+w.z;u(t,kette(c,{{w+V{0,-1,0},.6f},{w+V{g*.3f,-2.6f,0},.5f},{w+V{-g*.2f,-3.7f,0},.2f}})*.5f,M(G_LOSE,.5f,.2f));}
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;V hu{g*1.8f,3.4f,0},fu=f+V{0,1.4f,-.3f};V kn=knick(hu,fu,1.6f,1.6f,{0,0,1});glied(t,o,hu,kn,fu,1.7f,1.5f,1.4f,.2f*g);
    V b=ry(o-f,-g*.2f);float bo=ell(b-V{0,.95f,.85f},{1.65f,1.25f,2.35f});bo=std::max(bo,-b.y);binde(t,bo,b.z*.7f+20.3f,.16f);}
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y;
    if(q.m==G_BAND||q.m==G_BAND2||q.m==G_LOSE){float f=q.u;
      ueber(q,4,5,.45f,.62f,.75f*ss(.16f,.02f,f));            // Schatten unter der Lage
      ueber(q,1,1,0,1.05f,.35f*ss(.80f,.97f,f)*k);           // heller Saum
      float fa=sinf(x*9+y*2.3f)*sinf(p.z*8+y*3);ueber(q,4,5,.25f,.8f,.22f*ss(.45f,.9f,fa)); // Gewebe
      float mo=sinf(x*.9f+1.7f)*sinf(y*.8f+p.z*.7f+.6f)+.25f*sinf(x*3.1f+y*2.7f);ueber(q,3,4,.30f,mixf(.6f,1,k),.75f*ss(.80f,1.02f,mo));} // Moos
    if(q.m==G_HAUT&&ges){
      if(p.z>1&&y<-1.6f){V w=rz(p-V{-1.1f,-3.35f,0},-.22f);ueber(q,5,2,.15f,.9f,ei(w.x,w.y,0,-.05f,2.3f,.72f,.3f));float z=fabsf(fr(w.x*1.05f)-.5f);float zo=ss(-.02f,.12f,w.y-(.02f+.95f*z)),zu=ss(.02f,-.12f,w.y+(.62f-.6f*(.5f-z)));ueber(q,1,6,.12f,1,std::max(zo*ss(.62f,.5f,fabsf(w.y)),zu*ss(.68f,.56f,fabsf(w.y)))*ss(2.1f,1.8f,fabsf(w.x)));}
      else if(p.z<0){ueber(q,2,5,.3f,.8f,.7f*linie(sinf(x*1.3f+y*.6f)*.6f+(y-2.6f)*.7f,.22f));ueber(q,2,7,.3f,.9f,.6f*linie(y-3.6f+.3f*sinf(x*2),.18f));}
      else ueber(q,2,5,.4f,.75f,.55f*ei(x,y,1.25f,1.45f,2.3f,2.1f,.5f));}
    if(q.m==G_AUGE){float X=x-1.05f,Y=y-1.25f;ueber(q,6,7,.2f,1.15f,ei(X,Y,0,0,.82f,.88f));ueber(q,5,5,0,1,ei(X,Y,0,0,.38f,.52f));ueber(q,1,1,0,1.1f,ei(X,Y,-.35f,.4f,.24f,.26f));float ob=.75f-.30f*(x-1.2f);ueber(q,2,5,.45f,.8f,ss(-.05f,.12f,Y-ob));ueber(q,7,5,.3f,.9f,ss(.1f,-.1f,Y+1.15f));}
    if(q.m==G_HAUT&&!ges)ueber(q,2,5,.2f,.8f,.3f*(1-k));};
  auto K=[&](const char*n,float yaw,float ox,float hx=1.5f){F.teile.push_back({n,[=](V p){return skal(kopfG(ry(p*(1/.98f),-yaw),hx),.98f);},[=](V p){return ry(p*(1/.98f),-yaw);},ox,-.15f,1});};
  auto B=[&](const char*n,Pose P,float ox=0){F.teile.push_back({n,[=](V p){return leib(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},ox,-6.3f,0});};
  const float H=3.1416f,Q=-1.0f;K("K0",0,-.3f);K("K2",Q,.4f);K("K4",H,.3f);K("K6",-.5f,-.1f);K("K8",-2.55f,.4f,3.0f);
  V hl{-4.7f,5.3f,3.4f},hr{4.7f,5.3f,3.4f};
  B("B0",{0,hl,hr,{-1.9f,.8f,-1.2f},{1.9f,.1f,1.0f}});
  V sl{-3.0f,7.6f,4.2f},sr{3.0f,7.2f,4.7f};
  B("B2",{-1.15f,sl,sr,{-1.5f,.1f,1.6f},{1.5f,.7f,-1.6f}},.7f);B("B3",{-1.15f,sl+V{0,-.4f,0},sr+V{0,-.4f,0},{-1.5f,.5f,-1.8f},{1.5f,.1f,1.8f}},.7f);
  B("B4",{H,hl,hr,{-1.9f,.1f,1.0f},{1.9f,.9f,-1.0f}});
  B("B6",{-.6f,hl+V{.8f,1.6f,1.6f},hr+V{-.8f,1.2f,1.8f},{-1.7f,.1f,1.3f},{1.8f,.5f,-1.2f}},.8f);B("B8",{-2.4f,hl+V{.8f,.6f,.6f},hr+V{-.8f,1.4f,1.4f},{-1.8f,.1f,1.2f},{1.8f,.6f,-1.2f}},.7f);
  alle(F,v[1]);}
