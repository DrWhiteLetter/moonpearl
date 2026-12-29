// Link als 3D-Modell aus Abstandsfunktionen. Einheit = 1 SNES-Punkt. Koerperkoordinaten: x = Betrachterrechts bei Blick nach vorn, y oben, z nach vorn.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
struct V{float x,y,z;};
static inline V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
static inline V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V operator*(V a,float s){return{a.x*s,a.y*s,a.z*s};}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V norm(V a){float l=len(a);return a*(1/(l>1e-9f?l:1e-9f));}
static inline V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static inline float cl(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float mixf(float a,float b,float t){return a+(b-a)*t;}
static inline float ss(float a,float b,float x){float t=cl((x-a)/(b-a),0,1);return t*t*(3-2*t);}
static inline float smin(float a,float b,float k){float h=std::max(k-fabsf(a-b),0.f)/k;return std::min(a,b)-h*h*k*.25f;}
static inline V rx(V p,float a){float c=cosf(a),s=sinf(a);return{p.x,p.y*c-p.z*s,p.y*s+p.z*c};}
static inline V ry(V p,float a){float c=cosf(a),s=sinf(a);return{p.x*c+p.z*s,p.y,-p.x*s+p.z*c};}
static inline V rz(V p,float a){float c=cosf(a),s=sinf(a);return{p.x*c-p.y*s,p.x*s+p.y*c,p.z};}
static inline float ell(V p,V r){V q{p.x/r.x,p.y/r.y,p.z/r.z};V g{q.x/r.x,q.y/r.y,q.z/r.z};float k0=len(q),k1=len(g);return k1<1e-6f?-std::min(r.x,std::min(r.y,r.z)):k0*(k0-1)/k1;}
static inline float kegel(V p,V a,V b,float r1,float r2){ // runder Kegel
  V ba=b-a;float l2=dot(ba,ba),rr=r1-r2,a2=l2-rr*rr,il2=1/l2;V pa=p-a;float y=dot(pa,ba),z=y-l2;V q=pa*l2-ba*y;float x2=dot(q,q),y2=y*y*l2,z2=z*z*l2;
  float k=(rr>0?1:rr<0?-1:0)*rr*rr*x2;
  if((z>0?1:-1)*a2*z2>k)return sqrtf(x2+z2)*il2-r2;
  if((y>0?1:-1)*a2*y2<k)return sqrtf(x2+y2)*il2-r1;
  return(sqrtf(x2*a2*il2)+y*rr)*il2-r1;}
enum Mat{M_NIX,M_HAUT,M_HAND,M_HAAR,M_HUT,M_HUTSAUM,M_TUNIKA,M_SAUM,M_GUERTEL,M_SCHNALLE,M_HEMD,M_HOSE,M_STULPE,M_STIEFEL,M_SOHLE,M_STULPSTIEFEL,M_FELL,M_FELLHELL,M_OHRINNEN,M_ANZ};
struct Tr{float d;int m;};
static inline void u(Tr&t,float d,int m){if(d<t.d){t.d=d;t.m=m;}}
struct Kopf{float yaw=0,pitch=0,roll=0,ox=0,oy=0,sc=1;int augen=0,mund=0;float zipfel=0,blickx=0,blicky=0;int hase=0;};
struct Koerper{float yaw=0,neig=0,roll=0,ox=0,oy=0,sc=1;V hl{-5,5,1},hr{5,5,1},fl{-2,0,0},fr{2,0,0};float hoch=0,schwung=0;int hase=0,nurarm=0;};
// ---------- Kopf ----------
struct Straehne{V a,m,b;float r;};
static const Straehne STIRN[]={
 {{-1.9f,2.9f,3.8f},{-3.3f,1.6f,4.35f},{-4.35f,-1.7f,3.7f},.95f},{{-1.1f,3.0f,4.2f},{-2.2f,1.6f,4.9f},{-3.2f,.1f,4.6f},.95f},
 {{-.4f,3.0f,4.4f},{-1.0f,1.7f,5.2f},{-1.75f,.35f,5.0f},.9f},{{.3f,3.0f,4.5f},{.2f,1.6f,5.35f},{-.35f,-1.15f,5.35f},.85f},
 {{.8f,3.0f,4.3f},{1.4f,1.8f,5.05f},{1.1f,.05f,5.15f},.85f},{{1.2f,3.0f,4.2f},{2.6f,1.7f,4.75f},{2.7f,.35f,4.75f},.9f},{{1.8f,2.9f,3.8f},{3.5f,1.6f,4.15f},{4.35f,-1.4f,3.7f},.95f}};
static const Straehne SEITE[]={{{4.4f,1.5f,2.0f},{5.1f,-1.0f,2.1f},{4.75f,-4.3f,2.5f},.85f},{{4.6f,1.4f,.8f},{5.4f,-1.2f,.4f},{5.2f,-3.6f,.2f},.9f}};
static const Straehne NACKEN[]={{{0,0,-4.6f},{0,-3,-5.2f},{0,-5.8f,-4.6f},1.7f},{{2.3f,0,-4.1f},{2.8f,-3,-4.5f},{2.5f,-5.6f,-4.1f},1.6f},{{4.1f,0,-2.6f},{4.8f,-2.6f,-2.8f},{4.7f,-5.0f,-2.5f},1.5f}};
static inline float str(V p,const Straehne&s){float a=kegel(p,s.a,s.m,s.r*.8f,s.r),b=kegel(p,s.m,s.b,s.r,.12f);return smin(a,b,.5f);}
static Tr hasenkopf(V p,const Kopf&K){
  Tr t{1e9f,M_NIX};V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-1.4f,0},{4.9f,4.2f,4.5f});sk=smin(sk,ell(s-V{2.6f,-2.9f,1.9f},{2.2f,1.9f,2.4f}),1.f);sk=smin(sk,kegel(p,{0,2.2f,2.2f},{0,3.7f,2.4f},.9f,.25f),.6f);
  V e=s-V{1.9f,1.6f,-.6f};e=rz(e,.20f);e.z*=1.6f;float ohr=smin(kegel(e,{0,0,0},{.35f,4.6f,0},1.1f,1.55f),kegel(e,{.35f,4.6f,0},{.1f,7.6f,-.4f},1.55f,.45f),.4f)*.65f;
  float in=ell(e-V{.3f,4.3f,1.35f},{.85f,3.0f,1.1f});float o2=std::max(ohr,-in);sk=smin(sk,o2,.7f);u(t,sk,M_FELL);
  if(o2<sk+.08f&&in<.12f)t.m=M_OHRINNEN;
  float m=smin(ell(s-V{.85f,-3.2f,3.9f},{1.25f,1.05f,1.2f}),ell(p-V{0,-4.3f,3.3f},{1.2f,.8f,1.2f}),.4f);u(t,m,M_FELLHELL);
  u(t,ell(p-V{0,-2.45f,5.0f},{.62f,.42f,.45f}),M_OHRINNEN);
  return t;}
static Tr kopf(V p,const Kopf&K){
  if(K.hase)return hasenkopf(p,K);
  Tr t{1e9f,M_NIX};V q=p;V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-.9f,-.1f},{5.05f,4.9f,4.9f}); sk=smin(sk,ell(p-V{0,-3.1f,.9f},{4.1f,2.7f,3.9f}),1.2f);
  sk=smin(sk,ell(p-V{0,-3.05f,4.95f},{.52f,.42f,.55f}),.5f);
  // Ohren: flach, spitz
  V e=s-V{4.7f,-1.5f,.1f};V er=rz(e,-.32f);er=ry(er,.42f);er.z*=1.7f;float ohr=kegel(er,{0,0,0},{3.7f,.3f,0},1.3f,.18f)*.62f;
  float mul=ell(er-V{1.1f,.05f,1.15f},{1.7f,.75f,.75f});ohr=std::max(ohr,-mul);
  sk=smin(sk,ohr,.45f);u(t,sk,M_HAUT);
  // Haar: Kappe hinter dem Gesicht und Straehnen
  float kap=ell(p-V{0,-.5f,-.4f},{5.35f,5.3f,5.2f});kap=std::max(kap,(p.z-1.9f)-std::max(0.f,p.y-1.2f)*2.f);kap=std::max(kap,-4.6f-p.y);
  float h=kap;for(auto&a:STIRN)h=smin(h,str(p,a),.10f);for(auto&a:SEITE)h=smin(h,str(s,a),.12f);for(auto&a:NACKEN)h=smin(h,str(s,a),.35f);
  u(t,h,M_HAAR);
  // Muetze: Bund schraeg (vorn hoch), Kuppel, Zipfel nach hinten
  V b=rx(p-V{0,2.3f,-.3f},-.24f);float rr=sqrtf(b.x*b.x+b.z*b.z*1.02f);float bund=sqrtf((rr-5.0f)*(rr-5.0f)+b.y*b.y*.55f)-.72f;
  float kup=ell(b-V{0,.6f,0},{5.3f,3.15f,5.3f});kup=std::max(kup,-b.y);
  float z=K.zipfel;V a0{0,3.1f,-2.0f},a1{.3f+z*.4f,3.6f,-5.0f},a2{.7f+z,1.9f,-8.2f},a3{.9f+z*1.4f,-2.0f,-9.6f};
  float zi=smin(kegel(p,a0,a1,3.1f,2.5f),kegel(p,a1,a2,2.5f,1.85f),1.2f);zi=smin(zi,kegel(p,a2,a3,1.85f,.4f),.8f);
  kup=smin(kup,zi,1.6f);
  // Falten
  kup+=.20f*sinf(p.z*2.0f+p.x*.9f+p.y*.8f)*ss(-.5f,-4.f,p.z)+.12f*sinf(p.x*1.5f+p.y*1.3f+p.z*.6f)*ss(1.5f,4,p.y);
  {float na=fabsf(p.x-.35f*sinf(p.z*.6f));kup+=.10f*ss(.28f,.05f,na)*(p.y>1);}
  u(t,kup,M_HUT);u(t,bund,M_HUTSAUM);
  return t;}
// ---------- Koerper ----------
struct Vorb{V sl,sr,el,er,hl,hr,kl,kr,hul,hur;};
static inline V knick(V a,V b,float l1,float l2,V pol){V d=b-a;float L=len(d);float m=(l1*l1-l2*l2+L*L)/(2*std::max(L,.01f));if(L>=l1+l2)return a+d*(l1/(l1+l2));float h=sqrtf(std::max(0.f,l1*l1-m*m));V n=norm(d);V q=pol-n*dot(pol,n);return a+n*m+norm(q)*h;}
static Vorb vorb(const Koerper&K){Vorb v;v.sl={-2.9f,8.1f,0};v.sr={2.9f,8.1f,0};v.hl=K.hl;v.hr=K.hr;v.el=knick(v.sl,v.hl,2.6f,2.6f,{-1,-.6f,-.5f});v.er=knick(v.sr,v.hr,2.6f,2.6f,{1,-.6f,-.5f});
  v.hul={-1.35f,3.9f,0};v.hur={1.35f,3.9f,0};V fl=K.fl+V{0,1.0f,-.2f},fr=K.fr+V{0,1.0f,-.2f};v.kl=knick(v.hul,fl,1.9f,1.9f,{-.2f,0,1});v.kr=knick(v.hur,fr,1.9f,1.9f,{.2f,0,1});return v;}
static void arm(Tr&t,V p,V s,V e,V h,float sg){
  float ku=kegel(p,s,s+(e-s)*.95f,1.35f,1.55f);V r=e-s;float al=dot(p-s,norm(r)),L=len(r);ku=std::max(ku,al-L*.92f);
  u(t,ku,M_TUNIKA);
  V d=norm(h-e);float LL=len(h-e);u(t,smin(kegel(p,s,e,1.0f,.98f),kegel(p,e,e+d*(LL*.5f),.98f,.95f),.4f),M_HEMD);
  float st=kegel(p,e+d*(LL*.28f),h,1.22f,.98f);u(t,st,M_STULPE);
  V hc=h+d*.75f;float hd=ell(p-hc,{1.18f,1.18f,1.18f});V q=norm(cross(d,V{0,0,1}));hd=smin(hd,kegel(p,hc,hc+q*(-sg*1.0f)+d*.35f+V{0,0,.3f},.5f,.4f),.3f);u(t,hd,M_HAND);}
static void bein(Tr&t,V p,V hu,V k,V f,float yaw){
  V kn=f+V{0,1.0f,-.2f};u(t,smin(kegel(p,hu,k,1.25f,1.1f),kegel(p,k,kn,1.1f,.95f),.4f),M_HOSE);
  V o=ry(p-f,-yaw);float sch=kegel(o,{0,2.0f,-.25f},{0,.95f,-.2f},1.45f,1.35f);float fu=ell(o-V{0,.95f,.8f},{1.5f,1.15f,2.2f});float bo=smin(sch,fu,.7f);bo=std::max(bo,-o.y);
  u(t,bo,M_STIEFEL);V c=o-V{0,2.2f,-.25f};float r=sqrtf(c.x*c.x+c.z*c.z);u(t,sqrtf((r-1.35f)*(r-1.35f)+c.y*c.y*.5f)-.36f,M_STULPSTIEFEL);
  float so=ell(o-V{0,.95f,.8f},{1.62f,1.25f,2.32f});so=std::max(so,o.y-.42f);so=std::max(so,-o.y);u(t,so,M_SOHLE);}
static Tr koerper(V p,const Koerper&K,const Vorb&v,bool fein){
  if(K.nurarm){Tr a{1e9f,M_NIX};arm(a,p,{-4.5f,0,0},{1.0f,0,0},{5.0f,0,0},1);return a;} // gestreckter Schwertarm: eigene Kachel, kommt links aus dem Koerper
  Tr t{1e9f,M_NIX};
  V o=p;float w=atan2f(o.x,o.z);
  float rad=sqrtf(o.x*o.x+o.z*o.z*1.35f);
  // Oberkoerper
  float br=ell(o-V{0,7.0f,0},{3.35f,2.9f,2.6f});float ta=kegel({o.x,o.y,o.z*1.18f},{0,7.0f,0},{0,5.0f,0},2.75f,2.85f)*.88f;float to=smin(br,ta,.8f);
  // Rock: ausgestellt, mit Falten
  float y=o.y;float fal=(fein?.24f:.0f)*sinf(w*9+K.schwung*2)*ss(5.0f,2.8f,y);
  float R=mixf(4.1f,2.8f,cl((y-2.7f)/2.4f,0,1))+fal;float xs=o.x-K.schwung*ss(5,2,y);float rs=sqrtf(xs*xs+o.z*o.z*1.2f);float ro=(rs-R)*.8f;ro=std::max(ro,y-5.3f);float hem=2.8f+(fein?.18f*sinf(w*4.5f+1):0);ro=std::max(ro,hem-y);
  float in=(rs-R+.7f)*.8f;ro=std::max(ro,-std::max(in,y-3.6f));
  to=smin(to,ro-.12f,.35f);
  if(fein)to+=.06f*sinf(o.x*2.3f+o.y*1.9f)*ss(5.2f,6.2f,y);
  u(t,to,M_TUNIKA);
  float sa=std::max(ro-.24f,y-hem-.42f);u(t,sa,M_SAUM);
  // Guertel
  float g=sqrtf(o.x*o.x+o.z*o.z*1.3f);float gu=std::max(fabsf(g-2.85f)-.42f,fabsf(y-5.1f)-.62f)-.08f;u(t,gu*.9f,M_GUERTEL);
  V sn=o-V{0,5.05f,2.75f};float sc=std::max(std::max(fabsf(sn.x)-.95f,fabsf(sn.y)-.85f),fabsf(sn.z)-.4f)-.12f;if(fein)sc=std::max(sc,-(std::max(fabsf(sn.x)-.42f,fabsf(sn.y)-.34f)));u(t,sc,M_SCHNALLE);
  // Schultergurt (Schwertgehenk) ueber die rechte Schulter
  if(fein){V n=norm(V{.66f,-.75f,0});float bd=fabsf(dot(o-V{0,6.7f,0},n))-.52f;float gt=std::max(std::max(to-.3f,bd),5.2f-y);u(t,gt,M_GUERTEL);
    // Tasche an der Huefte
    V ts=o-V{2.95f,4.0f,.9f};float tz=ell(ts,{.95f,1.05f,.95f});u(t,tz,M_GUERTEL);}
  // Kragen und Hals
  float kr=sqrtf(powf(sqrtf(o.x*o.x+(o.z-.15f)*(o.z-.15f))-1.75f,2)+powf((o.y-9.25f)+o.z*.35f,2))-.5f;u(t,kr,M_SAUM);
  if(fein){float vv=std::max(to-.1f,fabsf(o.x)-(o.y-7.6f)*.55f);if(o.z>0)u(t,vv,M_HEMD);}
  u(t,kegel(o,{0,8.5f,0},{0,10.5f,.2f},1.35f,1.3f),M_HAUT);
  arm(t,p,v.sl,v.el,v.hl,-1);arm(t,p,v.sr,v.er,v.hr,1);
  bein(t,p,v.hul,v.kl,K.fl,-.18f);bein(t,p,v.hur,v.kr,K.fr,.18f);
  return t;}
