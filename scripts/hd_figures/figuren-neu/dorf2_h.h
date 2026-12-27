// Gemeinsame Bausteine der Gruppe dorf2: Miene, Leib mit freien Haenden und Fuessen, Fell, Kopfgrundform
#pragma once
#include "dorf2_kern.h"
static inline float strich(float x,float y,float ax,float ay,float bx,float by,float r){float vx=bx-ax,vy=by-ay,t=cl(((x-ax)*vx+(y-ay)*vy)/(vx*vx+vy*vy),0,1),dx=x-ax-vx*t,dy=y-ay-vy*t;return ss(r+.10f,r-.06f,sqrtf(dx*dx+dy*dy));}
static inline float rausch(V p){return sinf(p.x*1.7f+2*sinf(p.y*1.1f))*sinf(p.y*1.9f+1.3f*sinf(p.z*1.4f))*sinf(p.z*1.6f+1.7f*sinf(p.x*.9f));}
struct Miene{int iris=5;float x=2.05f,y=-1.7f,b=1.1f,h=1.3f;float lid=9,neig=0;/*Oberlid: Hoehe, nach aussen steigend = zornig*/int bf=5,bg=5;float bm=0,bd=.30f,by=1.9f,bn=0;/*Braue*/float mund=.2f,mb=.85f,my=-4.4f;int zaehne=0;float falten=0,wange=.5f,zu=0;float pup=.8f;};
static void antlitz(Probe&q,V p,float L,const Miene&M){
  if(p.z<.8f)return;float x=p.x,y=p.y;
  for(int s=-1;s<=1;s+=2)ueber(q,4,2,.5f,L*1.03f,M.wange*ei(x,y,s*3.2f,-3.2f,1.2f,.75f,.9f));
  for(int s=-1;s<=1;s+=2){float cx=s*M.x,X=(x-cx)*s,Y=y-M.y;
    if(M.zu>0){float bg=Y+M.zu*.4f*X*X-.05f;ueber(q,5,5,0,1,ss(.26f,.14f,fabsf(bg))*ss(M.b*1.25f,M.b,fabsf(X)));}
    else{float lin=M.lid+M.neig*X,a=ei(X,Y,0,0,M.b,M.h)*ss(.06f,-.10f,Y-lin);ueber(q,1,1,0,1.f-.2f*ss(.2f,1.3f,Y),a);
      float ir=ei(X,Y,-.12f,-.12f,M.b*M.pup*.92f,M.h*M.pup)*a;ueber(q,5,M.iris,M.iris==5?0:cl(.5f-.45f*Y/M.h,.1f,.95f),1.05f,ir);ueber(q,5,5,0,.8f,ei(X,Y,-.12f,-.05f,M.b*M.pup*.5f,M.h*M.pup*.55f)*a);ueber(q,1,1,0,1,ei(x,Y,cx-.35f,.3f,.27f,.30f)*a);
      float ob=std::min(M.h*sqrtf(std::max(0.f,1-X*X/(M.b*M.b*1.15f))),lin);ueber(q,5,5,0,.9f,ss(.34f,.15f,fabsf(Y-ob))*ss(M.b*1.3f,M.b*1.05f,fabsf(X))*(Y>-M.h*.6f));}
    float by=Y-(M.by+M.bn*X-.12f*X*X);ueber(q,M.bf,M.bg,M.bm,.9f,.95f*ss(M.bd+.07f,M.bd-.07f,fabsf(by)*(1+.25f*fabsf(X)))*ss(M.b*1.5f,M.b*1.15f,fabsf(X)));
    if(M.falten>0){ueber(q,3,5,.35f,.85f*L,M.falten*ss(.17f,.07f,fabsf(Y+M.h+.55f-.25f*X*X))*ss(1.1f,.8f,fabsf(X)));ueber(q,3,5,.35f,.85f*L,M.falten*strich((x*s),y,1.0f,-3.1f,1.9f,-4.4f,.10f));}}
  if(M.falten>0)for(float h:{2.0f,2.9f})ueber(q,3,5,.25f,.9f*L,M.falten*.8f*ss(.16f,.06f,fabsf(y-h-.12f*cosf(x*1.8f)))*ss(2.6f,2.0f,fabsf(x)));
  if(M.mb>0){float my=y-M.my,k=M.mund*x*x-.08f;if(M.zaehne){float a=ei(x,my,0,-.1f-.1f*M.mund,M.mb*1.25f,.62f);ueber(q,5,5,0,1,a);ueber(q,1,1,0,1,ei(x,my,0,-.05f,M.mb*1.08f,.42f)*(1-.85f*ss(.12f,.05f,fabsf(fabsf(x)-.42f)))*(1-.7f*ss(.10f,.04f,fabsf(my+.05f))));}
    else ueber(q,2,5,.45f,.75f,ss(.28f,.13f,fabsf(my-k))*ss(M.mb,M.mb*.7f,fabsf(x)));}}
// Kopfgrundform mit Nase; nase: Groesse
static float schaedel(V p,float nase,float kinn=1){float k=ell(p-V{0,-.9f,-.1f},{4.9f,4.8f,4.8f});k=smin(k,ell(p-V{0,-3.2f,.9f},{3.75f*kinn,2.65f,3.8f}),1.2f);return smin(k,ell(p-V{0,-3.0f,4.75f+.25f*nase},{.5f+.3f*nase,.4f+.3f*nase,.5f+.45f*nase}),.5f);}
static float ohrR(V p,float l,float n=-.3f){V e=ry(rz(p-V{4.6f,-1.4f,.3f},n),.4f);e.z*=1.7f;float o=kegel(e,{0,0,0},{l,.4f,0},1.25f,.2f+.5f*(l<2))*.62f;return std::max(o,-ell(e-V{.9f,.05f,1.1f},{1.3f,.65f,.7f}));}
struct Haltung{float yaw;V hl,hr,fl,fr;float neig=0;};
struct Kleid{int hemd,brust,aermel,saum,guertel,schnalle,hose,schuh,hand;float weit=1;float rock=2.7f;};
static void handD(Tr&t,V o,V ha,V d,float g,int m){V hc=ha+d*.6f;V q=norm(cross(d,V{0,0,1}));u(t,smin(ell(o-hc,{1.12f,1.12f,1.12f}),kegel(o,hc,hc+q*(-g*.95f)+d*.3f+V{0,0,.3f},.48f,.38f),.3f),m);}
static Tr leibD(V p,const Haltung&P,const Kleid&K){Tr t{1e9f,0};V o=p;o=V{o.x,o.y,o.z-P.neig*std::max(0.f,o.y-3.5f)};float y=o.y,w=atan2f(o.x,o.z);
  float br=ell(o-V{0,6.9f,0},{3.35f*K.weit,2.6f,2.5f});br=smin(br,ell(o-V{0,4.7f,.05f},{3.0f*K.weit,1.9f,2.45f}),.9f);br+=.07f*sinf(o.x*2.2f+y*1.8f)*ss(7.5f,5,y);u(t,br,K.hemd);
  // Schoss der Weste
  float R=mixf(3.9f,3.0f,cl((y-2.5f)/2.f,0,1))*K.weit+.16f*sinf(w*9);float rs=sqrtf(o.x*o.x+o.z*o.z*1.35f);float ro=std::max(std::max((rs-R)*.75f,y-4.8f),K.rock-y);u(t,ro,K.hemd);u(t,std::max(ro-.16f,y-K.rock-.42f),K.saum);
  if(K.brust&&o.z>0){float v=fabsf(o.x)-(y-4.4f)*.52f;u(t,std::max(br-.10f,v),K.brust);u(t,std::max(br-.28f,fabsf(v)-.26f),K.saum);}
  float gu=std::max((rs-3.15f*K.weit)*.75f,fabsf(y-4.25f)-.55f)-.12f;u(t,gu,K.guertel);
  if(K.schnalle){float sx=fabsf(o.x),sy=fabsf(y-4.25f);float s=std::max(std::max(sx-.85f,sy-.75f),fabsf(o.z-2.85f)-.45f)-.1f;s=std::max(s,-std::max(sx-.42f,sy-.34f));u(t,s,K.schnalle);}
  u(t,kegel(o,{0,8.2f,0},{0,10.2f,.3f},1.3f,1.25f),K.hand);
  float kr=sqrtf(powf(sqrtf(o.x*o.x+o.z*o.z)-1.8f,2)+powf(y-8.9f+o.z*.3f,2))-.5f;u(t,kr,K.saum);
  for(int g=-1;g<=1;g+=2){V a{g*3.15f*K.weit,7.9f,0},ha=g<0?P.hl:P.hr;V el=knick(a,ha,2.75f,2.75f,{g*1.f,-.4f,-.5f});V d=norm(ha-el);float L=len(ha-el);
    float ae=smin(kegel(o,a,el,1.45f,1.3f),kegel(o,el,el+d*(L*.45f),1.3f,1.25f),.4f)+.07f*sinf(dot(o-a,norm(el-a))*4);u(t,ae,K.aermel);
    V c=el+d*(L*.5f);float al=dot(o-c,d);u(t,std::max(kegel(o,el,ha,1.5f,1.45f),fabsf(al)-.38f),K.saum);
    u(t,kegel(o,el,ha,1.0f,.85f),K.hand);handD(t,o,ha,d,g,K.hand);}
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;V hu{g*1.45f,3.4f,0},fk=f+V{0,1.5f,-.3f};V k=knick(hu,fk,1.6f,1.6f,{g*.3f,0,1});u(t,smin(kegel(p,hu,k,1.5f,1.5f),kegel(p,k,fk,1.5f,1.15f),.4f)+.06f*sinf(p.y*5),K.hose);
    V b=ry(p-f,-g*.25f);float bo=smin(kegel(b,{0,1.9f,-.4f},{0,.9f,-.3f},1.3f,1.3f),ell(b-V{0,.95f,.95f},{1.45f,1.15f,2.2f}),.6f);bo=std::max(bo,-b.y);u(t,bo,K.schuh);u(t,std::max(bo-.2f,fabsf(b.y-2.1f)-.32f),K.saum);}
  return t;}
// Drehen und Groesse in einem
static Teil teil(std::string n,std::function<Tr(V)>f,float yaw,float sc,float ox,float oy,int ges,float pitch=0,int bw=16,int bh=16){auto in=[=](V p){return rx(ry(p*(1/sc),-yaw),pitch);};return{n,[=](V p){Tr t=f(in(p));t.d*=sc;return t;},in,ox,oy,ges,bw,bh};}
static void fell(Probe&q,V p,int a,int b,float k,float al=.45f,float f=1){float w=sinf((p.x*3.1f+p.z*2.3f)*f+1.5f*sinf(p.y*1.7f*f))*sinf(p.y*2.4f*f+1.2f*sinf(p.x*2.f*f+p.z));ueber(q,a,b,cl(.5f*k+.4f*w,0,1),mixf(.6f,1.08f,k),al*ss(.15f,.5f,fabsf(w)));}
