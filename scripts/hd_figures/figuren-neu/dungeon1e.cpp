// Bogen 036: Chasupa (Augenfledermaus), gruene Echsenratte der Dunkelwelt, Schaedelnatter
#include "dungeon1.h"
enum{N_,C_AUGE,C_LID,C_FINGER,C_HAUT,C_ZAHN,E_LEIB,E_BAUCH,E_AUGE,E_KRALLE,E_KAMM,S_SCHAEDEL,S_HOEHLE,S_NATTER,S_ZAHN};
static const float PC[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float PE[16][3]={{0},{255,255,255},{213,32,65},{164,106,24},{222,189,82},{41,41,41},{123,222,0},{90,156,0}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{6,1,.35f,1,.82f,1.03f,.8f},{7,6,.0f,.8f,.55f,1.12f,.6f},{7,6,.0f,.6f,.6f,1.1f,.4f},{3,4,.1f,1,.7f,1.05f,0},{6,1,.6f,1,.85f,1.03f,.4f},
 {7,6,.0f,1,.58f,1.08f,.6f},{4,1,.1f,.5f,.8f,1.05f,0},{4,1,.6f,1,.9f,1.05f,.8f},{4,1,.4f,1,.85f,1.05f,.2f},{6,1,.0f,.55f,.8f,1.12f,.3f},
 {4,1,.0f,1.05f,.8f,1.03f,.5f},{5,5,0,0,.8f,1,0},{7,6,.0f,1,.55f,1.1f,.7f},{4,1,.5f,1,.85f,1.03f,.5f}};
static float dreieck(V p,V a,V b,V c,float d){V ba=b-a,pa=p-a,cb=c-b,pb=p-b,ac=a-c,pc=p-c;V n=cross(ba,ac);auto sg=[](float x){return x<0?-1.f:1.f;};auto d2=[](V v){return dot(v,v);};
  float q=(sg(dot(cross(ba,n),pa))+sg(dot(cross(cb,n),pb))+sg(dot(cross(ac,n),pc))<2)?std::min(std::min(d2(ba*cl(dot(ba,pa)/d2(ba),0,1)-pa),d2(cb*cl(dot(cb,pb)/d2(cb),0,1)-pb)),d2(ac*cl(dot(ac,pc)/d2(ac),0,1)-pc)):dot(n,pa)*dot(n,pa)/d2(n);return sqrtf(q)-d;}
// ---- Chasupa, Bildraum
static Fn chasupa(int f){return[=](V p){V b=bild(p)-V{0,.35f,0};Tr t{1e9f,0};V s=b;s.x=fabsf(b.x);V o=b-V{0,-3.2f,.6f};V os=o;os.x=fabsf(o.x);
  u(t,ell(o,{4.7f,3.7f,3.9f}),C_AUGE);float li=ell(o-V{0,.15f,-.1f},{5.1f,4.1f,4.3f});li=std::max(li,1.15f+.10f*o.x*o.x*.35f-o.y);float lu=std::max(ell(o-V{0,-.1f,-.1f},{5.0f,4.0f,4.2f}),o.y+2.5f-.03f*o.x*o.x);u(t,li,C_LID);u(t,lu,C_LID);u(t,std::max(ell(o-V{0,0,-1.2f},{5.0f,4.0f,4.0f}),o.z-.2f),C_LID);
  u(t,kegel(os,{2.2f,3.0f,-.2f},{3.3f,5.0f,-.4f},.95f,.15f),C_LID);u(t,kegel(os,{1.25f,-3.4f,2.2f},{1.15f,-4.9f,2.5f},.55f,.12f),C_ZAHN);
  V a{3.0f,1.0f,-1.2f},e,f1,f2,f3,w;a=a+V{0,-2.2f,0};
  if(f==0){a={2.8f,-.4f,-1.4f};e={4.6f,3.7f,-1.2f};f1={7.2f,-.4f,-.6f};f2={5.7f,-1.4f,-.4f};f3={3.9f,-.9f,-.6f};w=a;}
  if(f==1){a={2.6f,-.2f,-1.4f};e={3.7f,3.4f,-1.4f};f1={5.0f,7.0f,-1.0f};f2={6.5f,3.6f,-1.4f};f3={6.3f,.9f,-1.8f};w=a;}
  if(f==2){a={2.6f,-.2f,.8f};e={5.6f,2.4f,1.6f};f1={5.9f,-6.6f,2.4f};f2={6.9f,-3.8f,.4f};f3={6.4f,-1.0f,-.8f};w=a;}
  u(t,kegel(s,a,e,.75f,.6f),C_FINGER);u(t,kegel(s,e,f1,.5f,.22f),C_FINGER);u(t,kegel(s,e,f2,.36f,.18f),C_FINGER);u(t,kegel(s,e,f3,.36f,.18f),C_FINGER);u(t,kegel(s,e,e+V{-.2f,1.3f,.6f},.5f,.1f),C_ZAHN);
  float m=1e9f;V P[]={f1,f2,f3,w};for(int i=0;i<3;i++){V mi=(P[i]+P[i+1])*.5f;mi=mi+(e-mi)*.2f;m=std::min({m,dreieck(s,e,P[i],mi,.24f),dreieck(s,e,mi,P[i+1],.24f)});}u(t,m*.9f,C_HAUT);
  return t;};}
// ---- Echsenratte, Bildraum, Kopf nach -y, Ruecken zum Betrachter; ph = Schrittlage, bi = Biegung
static Tr echse(V b,float ph,float bi){Tr t{1e9f,0};b.x-=bi*.05f*(b.y+1)*fabsf(b.y+1)*(b.y>-1?1:.4f);V s=b;s.x=fabsf(b.x);
  float k=kette(b,{{0,-4.6f,0},{0,-1.4f,0},{0,1.6f,0},{0,4.3f,-.4f},{0,7.5f,-.8f}},{2.1f,2.75f,2.6f,1.25f,.22f},1.2f);k=smin(k,ell(b-V{0,-4.9f,.3f},{2.75f,2.1f,2.1f}),.8f);k=smin(k,kegel(b,{0,-5.2f,0},{0,-6.7f,0},1.6f,.8f),.8f);
  for(float y:{1.4f,-2.4f})k=smin(k,ell(s-V{1.9f,y,-.3f},{1.5f,1.6f,1.4f}),.6f);u(t,k,E_LEIB);
  for(int i=0;i<7;i++){float y=-2.6f+i*1.3f;u(t,kegel(b,{0,y,1.9f-(i>3)*(i-3)*.55f},{0,y+.9f,3.5f-(i>3)*(i-3)*.72f},.75f-.07f*i,.12f),E_KAMM);}
  u(t,len(s-V{1.75f,-5.0f,1.5f})-1.15f,E_AUGE);
  for(int g=-1;g<=1;g+=2)for(int v=0;v<2;v++){float q=ph*g*(v?1:-1);V a{g*2.0f,v?-2.6f:1.6f,-.3f},kn{g*4.0f,a.y+(v?-.9f:1.3f)-q*.7f,.4f},fu{g*4.95f,a.y+(v?-1.9f:.4f)-q*1.35f,-.4f};
    u(t,kette(b,{a,kn,fu},{1.15f,.85f,.65f},.5f),E_LEIB);V r=norm(V{g*.75f,v?-1.f:.55f,0});V n{-r.y,r.x,0};float h=len(b-fu)-.75f;u(t,h,E_LEIB);for(int i=-1;i<=1;i++)u(t,kegel(b,fu,fu+r*1.55f+n*(i*1.15f),.48f,.22f),i==5?E_KRALLE:E_LEIB);for(int i=-1;i<=1;i++)u(t,len(b-fu-r*1.65f-n*(i*1.22f))-.30f,E_KRALLE);}
  return t;}
// ---- Schaedelnatter, Welt, Blick +z
static Tr maske(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=ell(p-V{0,.6f,-.4f},{4.7f,4.4f,4.7f});k=smin(k,ell(p-V{0,-2.0f,3.4f},{2.5f,2.3f,2.8f}),1.3f);k=smin(k,ell(s-V{3.0f,-.6f,2.4f},{1.7f,1.3f,1.7f}),.8f);k=smin(k,kegel(s,{.8f,1.6f,4.2f},{3.7f,2.1f,2.7f},.6f,.6f),.6f);
  V a=rz(s-V{2.25f,.1f,4.4f},.30f);k=std::max(k,-ell(a,{1.65f,1.45f,2.6f}));k=std::max(k,-kegel(s,{.55f,-1.9f,6.3f},{.75f,-2.5f,6.2f},.25f,.38f));k=std::max(k,-4.0f-p.y);k=std::max(k,-ell(p-V{0,-3.6f,-1},{3.4f,2.6f,4.6f}));u(t,k,S_SCHAEDEL);
  u(t,ell(s-V{2.2f,.1f,2.4f},{1.6f,1.5f,1.2f}),S_HOEHLE);u(t,kegel(s,{1.45f,-3.4f,4.6f},{1.25f,-6.2f,4.9f},.72f,.12f),S_ZAHN);for(float x:{.45f})u(t,kegel(s,{x,-3.6f,5.5f},{x,-4.6f,5.7f},.42f,.12f),S_ZAHN);
  for(int g=-1;g<=1;g+=2)u(t,kegel(p,{g*3.4f,3.2f,-1.4f},{g*4.5f,5.1f,-2.8f},.95f,.12f),S_ZAHN);return t;}
static float ringel(V p,int f){float w=f?.9f:0;V b[]={{0,8.2f,.4f},{.4f,5.2f,-1.6f},{-2.6f,1.9f,.6f},{-1.2f,1.7f,3.8f},{2.8f,1.7f,3.6f},{4.4f,1.7f,.2f},{4.0f+w*.4f,2.4f,-3.0f},{4.6f+w*.3f,5.6f+w*.6f,-4.2f},{5.6f-w,8.2f+w*.5f,-3.8f}};
  float r[]={2.3f,2.1f,1.9f,1.9f,1.95f,1.9f,1.6f,1.1f,.2f};float d=1e9f;for(int i=0;i<8;i++)d=smin(d,kegel(p,b[i],b[i+1],r[i],r[i+1]+(r[i]==r[i+1]?.001f:0)),.35f);return d;}
int main(int c,char**v){
  Figur C;C.pal=PC;C.st=ST;C.deko=[](Probe&q,V p,V n,int f,float k,float sp){V b=bild(p);float x=b.x,y=b.y+3.0f;
    if(q.m==C_AUGE){float Y=y+.35f;ueber(q,2,6,.5f,1.0f,.45f*ss(2.6f,4.4f,hypotf(x,Y*1.15f)));ueber(q,7,5,.35f,.85f,ei(x,Y,0,0,2.35f,2.2f));ueber(q,6,7,cl(.35f+.25f*Y,0,1),1.1f,ei(x,Y,0,0,1.95f,1.8f));ueber(q,5,5,0,.8f,ei(x,Y,0,0,1.0f,1.35f));ueber(q,1,1,0,1.05f,std::max(ei(x,Y,-.85f,.75f,.58f,.6f),ei(x,Y,.8f,-.7f,.26f,.28f)));
      for(int s=-1;s<=1;s+=2){float X=x*s;ueber(q,2,2,0,1,.7f*std::max(strich(X,Y,4.2f,.4f,2.9f,.1f,.16f),strich(X,Y,3.5f,.2f,2.9f,.8f,.14f)));}}
    if(q.m==C_HAUT)ueber(q,3,5,.25f,.8f,.35f*ss(.4f,.9f,sinf(b.y*3.1f+fabsf(x)*1.3f)));if(q.m==C_LID)ueber(q,7,5,.3f,.8f,.5f*lin(sinf(x*2.1f),.2f)*(y>1.6f)*(y<2.6f));};
  for(int f=0;f<3;f++)dazu(C,"C"+std::to_string(f),chasupa(f),f,1,0,f==1?0:0);alle(C,v[1]);
  Figur E;E.pal=PE;E.st=ST;E.deko=[](Probe&q,V p,V n,int f,float k,float sp){float x=p.x,y=p.y,ax=fabsf(x);
    if(q.m==E_AUGE){V e{ax-1.75f,y+5.0f,p.z-1.5f};ueber(q,5,5,0,.8f,ss(.42f,.3f,fabsf(e.x-.15f))*ss(.95f,.7f,fabsf(e.y+.25f)));ueber(q,1,1,0,1.05f,ei(e.x,e.y,-.35f,.35f,.24f,.24f));}
    if(q.m==E_LEIB){float sc=fabsf(sinf(x*2.6f+y*2.6f))*fabsf(sinf(x*2.6f-y*2.6f));ueber(q,7,5,.25f,.85f,.42f*ss(.16f,.03f,sc)*ss(2.9f,2.3f,ax)*(y>-3.4f)*(y<5));ueber(q,6,1,.35f,1.05f,.5f*ei(x,y,0,-.6f,1.5f,2.8f,.9f)*k);
      ueber(q,7,5,.5f,.8f,.6f*ss(.45f,.8f,sinf(y*4.4f))*ss(2.4f,4.6f,y));for(int s=-1;s<=1;s+=2)ueber(q,5,5,0,.8f,ei(x,y,s*.5f,-6.7f,.22f,.28f,.1f));ueber(q,7,5,.4f,.8f,.5f*ei(ax,y,1.75f,-5.0f,1.45f,1.45f,.2f));}};
  auto auf=[](V p){return bild(p);};auto quer=[](V p){return rz(bild(p),1.5708f);};
  auto T=[&](const char*n,float ph,float bi,bool q){Fn f=[=](V b){return echse(b,ph,bi);};if(q)dazu(E,n,f,0,.95f,0,0,quer);else dazu(E,n,f,0,.95f,0,0,auf);};
  T("E0",.8f,.45f,false);T("E1",0,0,false);T("E2",.8f,.4f,true);T("E3",-.8f,-.4f,true);T("E4",0,0,true);alle(E,v[1]);
  Figur S;S.pal=PE;S.st=ST;S.deko=[](Probe&q,V p,V n,int f,float k,float sp){
    if(q.m==S_NATTER){float w=atan2f(p.x-.8f,p.z-1.5f);bool hals=p.y>4.2f&&p.x<3;ueber(q,7,5,.45f,.8f,.6f*ss(.35f,.75f,hals?sinf(p.y*3.4f):sinf(w*11)));ueber(q,6,1,.45f,1.05f,.45f*ss(.55f,.9f,n.y)*k);return;}
    V m=p-V{0,9.4f,1.0f};float x=m.x,y=m.y,ax=fabsf(x);
    if(q.m==S_HOEHLE&&m.z>0){ueber(q,6,1,.15f,1.25f,ei(ax,y,2.15f,.0f,.85f,.8f,.3f));ueber(q,5,5,0,.8f,ei(ax,y,2.1f,.0f,.24f,.7f));}
    if(q.m==S_SCHAEDEL){V nb=bild(n);ueber(q,4,3,.18f,mixf(.8f,1.08f,k),.9f*ss(.66f,.25f,nb.z));ueber(q,3,5,.2f,.85f,.7f*std::max({strich(x,y,1.0f,4.6f,1.7f,3.6f,.24f),strich(x,y,1.7f,3.6f,1.1f,2.9f,.22f)})*(m.z>0));ueber(q,4,3,.4f,.95f,.8f*lin(ax,.2f)*(y>.6f)*(m.z>1));ueber(q,3,5,.3f,.8f,.7f*lin(y-2.4f+.3f*sinf(x*5),.22f)*(m.z<-1.4f));}};
  auto N=[&](const char*n,int f,float yaw,float ox,float oy){dazu(S,n,[=](V p){Tr t=maske(p-V{0,9.4f,1.0f});u(t,ringel(p,f),S_NATTER);return t;},0,.88f,ox,oy,[=](V p){return ry(p,-yaw);});};
  N("S0",0,0,-.5f,-5.4f);N("S1",0,3.1416f,.4f,-5.6f);N("S2",0,-1.0f,.2f,-5.1f);N("S3",1,-1.0f,.2f,-5.1f);alle(S,v[1]);}
