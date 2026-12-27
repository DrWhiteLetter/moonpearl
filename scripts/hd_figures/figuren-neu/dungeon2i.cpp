// Schaufelgraeber vom Grabspiel (Bogen 042): Glatze mit weissen Haarbueschen, lange Nase; Koerper in Weste, zwei Haltungen
#include "dungeon2_kern.h"
enum{S_NIX,S_HAUT,S_NASE,S_HAAR,S_WESTE,S_HEMD,S_HOSE,S_SCHUH,S_KNOPF,S_FAUST,S_BART};
static const float PAL[16][3]={{0},{255,255,255},{172,90,16},{148,49,106},{205,106,164},{41,41,41},{255,180,90},{230,123,32}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.80f,.60f,1.06f,.4f},{7,6,.0f,1,.60f,1.10f,.7f},{1,6,.45f,.0f,.75f,1.05f,0},{3,4,.0f,.75f,.55f,1.10f,.2f},{1,6,.55f,.05f,.7f,1.04f,0},{2,7,.0f,.35f,.42f,.95f,0},{2,7,.1f,1,.55f,1.08f,.6f},{6,1,.1f,.8f,.8f,1.12f,1},{7,6,.35f,1,.62f,1.10f,.3f},{1,6,.40f,.0f,.75f,1.04f,0}};
static Tr kopfS(V p){Tr t{1e9f,0};V s=sx(p);
  float k=smin(ell(p-V{0,1.0f,-.3f},{4.5f,4.6f,4.4f}),ell(p-V{0,-2.2f,.7f},{4.3f,2.5f,3.9f}),1.4f);k=smin(k,ell(s-V{3.0f,-1.7f,2.4f},{1.7f,1.5f,1.6f}),.8f);
  V e=s-V{4.2f,-.9f,-.3f};e.z*=1.6f;float oh=kette(e,{{{0,0,0},1.4f},{{2.0f,-.1f,0},1.35f},{{3.3f,-.9f,0},.35f}},.4f)*.62f;oh=std::max(oh,-ell(e-V{1.4f,-.1f,1.3f},{1.35f,.75f,.75f}));k=smin(k,oh,.5f);
  k=smin(k,kegel(s,{.6f,1.0f,4.0f},{3.0f,1.3f,3.1f},.75f,.6f),.4f);u(t,k,S_HAUT);
  u(t,kette(p,{{{0,.3f,4.2f},.85f},{{0,-1.6f,6.0f},1.15f},{{0,-3.3f,6.7f},1.25f},{{0,-4.6f,6.2f},.55f}},.5f),S_NASE);u(t,ell(s-V{1.0f,-2.9f,5.6f},{.75f,.7f,.8f}),S_NASE);
  // abstehende Bueschel ueber den Ohren, buschige Brauen, Schnurrbart
  static const V D[]={{2.2f,3.4f,-.3f},{3.4f,2.4f,.2f},{3.9f,.9f,.2f},{1.0f,3.9f,-.8f},{3.0f,3.3f,-1.4f}};float h=ell(s-V{3.9f,1.9f,-.8f},{1.4f,1.7f,1.9f});for(auto&d:D){V a=V{3.9f,2.0f,-.6f};h=smin(h,kette(p.x<0?s:s,{{a,1.0f},{a+d*.55f+V{0,.2f,0},.85f},{a+d*.98f,.12f}},.2f),.25f);}u(t,h,S_HAAR);
  u(t,kette(s,{{{.8f,1.55f,4.5f},.55f},{{2.2f,2.05f,4.1f},.6f},{{3.5f,1.7f,3.2f},.15f}},.2f),S_HAAR);
  u(t,kette(s,{{{.6f,-3.8f,4.9f},.85f},{{2.2f,-4.1f,4.6f},.8f},{{3.7f,-3.4f,3.7f},.12f}},.3f),S_BART);
  return t;}
static Tr leib(V p,int i){Tr t{1e9f,0};V o=p,s=sx(p);float y=o.y;
  float r=smin(ell(o-V{0,6.0f,0},{4.0f,3.4f,3.2f}),ell(o-V{0,3.4f,.2f},{3.7f,2.2f,3.2f}),1.2f);u(t,r,S_HEMD);
  float we=std::max(r-.38f,o.z>0?(.55f+.16f*(y-2)-fabsf(o.x)):-9.f);we=std::max(we,1.9f-y);u(t,we,S_WESTE);u(t,std::max(std::max(r-.48f,fabsf(y-2.6f)-.55f),1.6f-y),S_SCHUH);u(t,quader(o-V{0,2.5f,3.75f},{.95f,.8f,.4f},.2f),S_KNOPF);
  for(float q:{4.2f,5.8f})u(t,len(s-V{1.55f,q,3.35f})-.38f,S_KNOPF);u(t,kegel(o,{0,8,0},{0,10,0},2,2),S_HAUT);
  for(int g=-1;g<=1;g+=2){V a{g*3.7f,7.3f,0},ha=i?V{g*5.6f,3.6f,3.0f}:V{g*5.7f,7.2f,3.2f};V el=i?V{g*5.9f,5.6f,.4f}:V{g*6.0f,4.9f,1.0f};
    u(t,kette(o,{{a,1.6f},{el,1.4f}}),S_HEMD);u(t,kegel(o,el+(ha-el)*.15f,ha,1.2f,1.1f),S_FAUST);V d=norm(ha-el);u(t,kegel(o,el-d*.2f,el+d*.6f,1.6f,1.6f),S_HEMD);
    V hc=ha+d*.8f;u(t,ell(o-hc,{1.4f,1.4f,1.4f}),S_FAUST);for(int k=0;k<4;k++)u(t,ell(o-hc-V{-g*(.9f),.95f-k*.62f,1.05f},{.75f,.38f,.5f}),S_FAUST);}
  for(int g=-1;g<=1;g+=2){float x=i?3.2f:2.2f;u(t,kegel(o,{g*1.8f,2.6f,0},{g*x,1.2f,.3f},1.8f,1.5f),S_HOSE);V b=ry(o-V{g*x,0,.6f},-g*.35f);u(t,std::max(ell(b-V{0,.8f,.9f},{1.6f,1.2f,2.3f}),-b.y),S_SCHUH);}
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=fabsf(p.x),y=p.y;
    if(q.m==S_HAUT&&ges&&p.z>1){ // Schlitzaugen, Falten, Bartschatten
      float X=x-1.95f,Y=y-.15f;ueber(q,2,5,.1f,.85f,.6f*ei(X,Y,0,0,1.35f,.9f,.5f));ueber(q,1,1,0,1,ei(X,Y,0,-.05f,1.05f,.55f));ueber(q,5,5,0,1,ei(X,Y,-.25f,-.05f,.36f,.55f));ueber(q,5,2,.1f,.9f,linie(Y-.45f+.25f*X*X,.2f)*ss(1.4f,1.1f,fabsf(X)));ueber(q,2,5,.1f,.9f,.6f*linie(Y+.95f-.2f*X*X,.15f)*ss(1.1f,.8f,fabsf(X)));
      for(float b:{3.2f,4.1f})ueber(q,2,7,.2f,.95f,.55f*linie(y-b+.05f*x*x,.13f)*ss(2.3f,1.6f,x));ueber(q,2,7,.2f,.95f,.5f*linie(x-2.9f-.25f*(y+2),.15f)*ss(-3.4f,-2.8f,y)*ss(-1.0f,-1.6f,y));}
    if(q.m==S_HAAR||q.m==S_BART)ueber(q,6,2,.25f,.9f,.35f*ss(.4f,.95f,sinf(atan2f(y-2,x-3.9f)*13+p.z*2)));
    if(q.m==S_WESTE){float a=fr((p.x+y)*.55f)-.5f,b=fr((p.x-y)*.55f)-.5f;ueber(q,4,1,.12f,mixf(.6f,1.05f,k),.45f*std::max(linie(a,.07f),linie(b,.07f)));}
    if(q.m==S_NASE)ueber(q,1,6,.3f,1.05f,.6f*ei(p.x,y,-.4f,-2.6f,.4f,.5f,.3f));};
  F.teile.push_back({"K",[](V p){return skal(kopfS(p*(1/.88f)),.88f);},[](V p){return p*(1/.88f);},0,-.3f,1,16,16,0});
  for(int i=0;i<2;i++)F.teile.push_back({i?"B1":"B0",[=](V p){return leib(p,i);},[](V p){return p;},0,-6.0f,0,16,16,0});alle(F,v[1]);}
