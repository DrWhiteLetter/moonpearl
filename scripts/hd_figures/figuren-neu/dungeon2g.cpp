// Zauberer (Bogen 041): Hut, Vollbart, lila Robe. Der Hut liegt in zwei Kacheln, die alle Posen teilen: er steht deshalb fest, nur die Figur darunter dreht sich
#include "dungeon2_kern.h"
enum{W_NIX,W_ROBE,W_INNEN,W_HUT,W_BAND,W_STERN,W_NACHT,W_BART,W_HAND,W_SAUM,W_SCHUH,W_SCHNALLE};
static const float PAL[16][3]={{0},{255,255,255},{164,164,164},{57,49,139},{115,106,197},{41,41,41},{222,139,49},{172,90,32}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{3,4,.05f,.95f,.62f,1.12f,.2f},{5,3,.2f,.7f,.8f,1.0f,0},{7,6,.0f,.95f,.50f,1.10f,.2f},{3,4,.1f,.8f,.7f,1.1f,.3f},{6,1,.0f,.4f,.9f,1.15f,.9f},{5,3,.0f,.15f,.6f,.9f,0},{2,1,.0f,1,.62f,1.04f,0},{2,1,.1f,1,.66f,1.05f,.3f},{6,1,.0f,.3f,.65f,1.1f,.7f},{7,6,.0f,.6f,.5f,1.0f,.3f},{6,1,.1f,.6f,.8f,1.15f,1}};
struct Pose{float yaw;V hl,hr;float weh;};
static Tr hut(V p){Tr t{1e9f,0};V o=p-V{0,16.6f,0};float r=sqrtf(o.x*o.x+o.z*o.z),w=atan2f(o.x,o.z);
  // Krempe: gewellt, hoert spitz auf
  float h=.35f*sinf(w*3+.8f)+.18f*sinf(w*5)-.035f*r*r*.35f;float kr=std::max(fabsf(o.y-h)-.42f+.02f*r,r-7.25f-.25f*sinf(w*4+1))*.7f;
  // Spitze, zweimal geknickt
  float sp=kette(o,{{{0,.4f,0},3.5f},{{.1f,2.6f,-.3f},2.2f},{{.9f,4.3f,-.6f},1.3f},{{.2f,5.3f,-.7f},.75f},{{-1.3f,5.3f,-.4f},.35f}},.7f)+.14f*sinf(o.y*2.6f+o.x*1.2f)*ss(1.5f,3,o.y);
  u(t,smin(kr,sp,.8f),W_HUT);u(t,std::max(sp-.28f,fabsf(o.y-1.5f+.1f*o.x)-.62f),W_BAND);
  u(t,quader(rz(o-V{0,1.5f,3.6f},.1f),{1.0f,.85f,.4f},.2f),W_SCHNALLE);return t;}
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p,s=sx(p);float y=o.y,w=atan2f(o.x,o.z+P.weh*ss(6,0,y));
  V q=o;q.z+=P.weh*powf(ss(7,-1,y),1.3f);float g=sqrtf(q.x*q.x+q.z*q.z*1.15f);float R=mixf(6.1f,2.9f,powf(cl(y/8.5f,0,1),.75f))+.30f*sinf(w*9)*ss(7,1.5f,y);
  float ro=std::max(std::max((g-R)*.7f,y-10.2f),.25f+.2f*sinf(w*4.5f)-y);ro=smin(ro,ell(o-V{0,8.9f,0},{3.9f,2.2f,3.0f}),.8f);u(t,ro,W_ROBE);
  u(t,std::max(std::max((g-R-.12f)*.7f,y-1.25f-.2f*sinf(w*4.5f)),.2f+.2f*sinf(w*4.5f)-y),W_SAUM);
  if(o.z>0){float a=fabsf(o.x)-.35f-.13f*(6-y);u(t,std::max(std::max((g-R-.16f)*.7f,fabsf(a)-.20f),std::max(y-6.2f,.3f-y)),W_SAUM);}
  u(t,std::max(fabsf(g-R)-.45f,fabsf(y-6.0f)-.45f)-.1f,W_BAND);u(t,ell(o-V{0,5.9f,3.9f},{.95f,.85f,.6f}),W_SCHNALLE);
  // Kopf: Gesicht im Schatten, Bart, Brauen, Haar
  V k=o-V{0,12.9f,.4f},ks=sx(k);u(t,ell(k,{3.7f,3.7f,3.6f}),W_NACHT);
  u(t,smin(ell(k-V{0,1.0f,-1.7f},{4.3f,3.8f,3.2f}),kegel(k,{0,-1,-2.4f},{0,-4.6f,-2.6f},3.2f,2.2f),1)+.12f*sinf(k.x*4),W_BART);
  float ba=smin(ell(ks-V{1.5f,-1.9f,3.0f},{2.2f,1.4f,1.6f}),kette(k,{{{0,-2.4f,2.8f},2.6f},{{0,-4.6f,3.5f},1.9f},{{0,-6.9f,3.9f},.35f}},.8f),.9f);ba=smin(ba,kegel(ks,{3.5f,.6f,1.5f},{2.7f,-2.6f,2.6f},.95f,1.2f),.7f);
  float st=.16f*sinf(atan2f(k.x,k.z+3)*17+.9f*sinf(k.y*.9f));u(t,ba+st,W_BART);
  u(t,kette(ks,{{{.5f,-1.1f,4.3f},.75f},{{2.1f,-1.5f,4.4f},.7f},{{3.6f,-2.6f,3.8f},.12f}},.3f),W_HAND);
  u(t,ell(k-V{0,-.35f,4.0f},{.75f,.7f,.8f}),W_HUT);
  u(t,kegel(ks,{.7f,1.35f,3.6f},{3.2f,2.3f,3.0f},.62f,.35f),W_HAND);
  for(int gi=-1;gi<=1;gi+=2){V a{gi*3.5f,9.4f,0},ha=gi<0?P.hl:P.hr;V el=knick(a,ha,3.1f,3.1f,{gi*.8f,-.7f,-.3f});V d=norm(ha-el);
    float ar=kette(o,{{a,1.7f},{el,1.55f},{ha,2.0f}},.6f);float al=dot(o-ha,d);ar=std::max(ar,al-.1f);u(t,ar,W_ROBE);u(t,std::max(kegel(o,el,ha,1.6f,2.12f),fabsf(al+.25f)-.32f),W_SAUM);u(t,std::max(kegel(o,el,ha,1.2f,1.65f),al-.25f),W_INNEN);
    V hc=ha+d*.9f,qv=norm(cross(d,V{0,0,1}));u(t,ell(o-hc,{1.2f,1.2f,1.2f}),W_HAND);for(int i=-1;i<=1;i++)u(t,kegel(o,hc+qv*(i*.7f)+d*.4f,hc+qv*(i*.85f)+d*1.7f,.48f,.36f),W_HAND);}
  for(int gi=-1;gi<=1;gi+=2)u(t,std::max(ell(ry(o-V{gi*1.9f,.6f,4.6f-P.weh*.3f},-gi*.2f),{1.3f,.9f,2.0f}),-o.y),W_SCHUH);
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  static float Y=0;(void)Y;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y; // p: Koerperraum
    if(q.m==W_NACHT&&p.z>0){float X=fabsf(x)-1.75f,Yy=y-13.45f;ueber(q,6,7,.3f,1.0f,.55f*ei(X,Yy,0,0,1.5f,1.1f,.9f));ueber(q,1,6,.12f,1.15f,ei(X,Yy,0,0,.95f,.62f)*ss(.14f,-.1f,Yy-.35f-.35f*X));ueber(q,5,5,0,1,ei(X,Yy,-.2f,-.05f,.24f,.42f));}
    if(q.m==W_ROBE){ueber(q,3,5,.35f,.8f,.35f*ss(.35f,.95f,-sinf(atan2f(x,p.z)*9))*ss(7,3,y));
      // eingestickte Sterne und Monde
      float a=atan2f(x,p.z)*2.55f,r=y*.42f;float ci=floorf(a+.5f*floorf(r)),cj=floorf(r);float X=(fr(a+.5f*floorf(r))-.5f)*2.0f,Yy=(fr(r)-.5f)*2.4f;if(y<7.5f&&y>1.4f){float rr=hypotf(X,Yy),w=atan2f(Yy,X);float s=((int)(ci+cj+40)&1)?ss(.12f,-.02f,rr-(.30f+.22f*cosf(w*5-1.57f))):std::min(ss(.58f,.48f,rr),ss(.38f,.48f,hypotf(X-.25f,Yy-.1f)));ueber(q,6,1,.35f,mixf(.75f,1.12f,k),.9f*s);}}
    if(q.m==W_BART)ueber(q,2,5,.18f,.9f,.40f*ss(.35f,.95f,sinf(atan2f(x,p.z+3)*17+.9f*sinf((y-12.9f)*.9f))));
    if(q.m==W_HUT&&y>14.5f){ueber(q,7,5,.3f,.85f,.4f*linie(fr((hypotf(x,p.z)+.4f*sinf(atan2f(x,p.z)*3))*.55f)-.5f,.07f)*(y<18));ueber(q,7,5,.35f,.8f,.4f*ss(.6f,.95f,sinf(y*2.6f+x*1.2f))*(y>19));}
    if(q.m==W_HUT&&y<14.5f)ueber(q,6,1,.25f,1,.4f*k);};
  auto T=[&](const char*n,Pose P){F.teile.push_back({n,[=](V w){V p=w*(1/.93f);Tr a=hut(p),b=leib(ry(p,-P.yaw),P);return skal(a.d<b.d?a:b,.93f);},[=](V w){V p=w*(1/.93f);return p.y>15.2f?p:ry(p,-P.yaw);},0,-9.2f,0,16,24});};
  const float H=3.1416f,Q=-1.0f;
  T("V0",{0,{-5.3f,5.9f,2.4f},{5.3f,5.9f,2.4f},0});T("V1",{0,{-5.3f,10.6f,3.0f},{5.3f,10.6f,3.0f},0});
  T("S0",{Q,{-3.4f,10.4f,4.6f},{4.4f,9.6f,3.4f},2.2f});T("S1",{Q,{-3.2f,8.6f,4.8f},{4.0f,6.6f,4.4f},2.2f});
  T("H0",{H,{-5.3f,10.6f,2.0f},{5.3f,10.6f,2.0f},0});T("H1",{H,{-4.8f,5.9f,2.0f},{4.8f,5.9f,2.0f},0});alle(F,v[1]);}
