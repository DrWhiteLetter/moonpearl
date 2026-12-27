// Gemeinsames fuer wild2*: Augen, Koerperteile, Bildanlage
#pragma once
#include "kern.h"
#include <map>
enum{NIX,WEISS,PUP,GLZ,DUNKEL,A0=8};
static float box(V p,V c,V h,float r){V q{fabsf(p.x-c.x)-h.x+r,fabsf(p.y-c.y)-h.y+r,fabsf(p.z-c.z)-h.z+r};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static float ring(V p,float R,float r){float a=sqrtf(p.x*p.x+p.z*p.z)-R;return sqrtf(a*a+p.y*p.y)-r;} // liegt in xz
static float seil(V p,V a,V m,V b,float r0,float r1,float r2,float k=.5f){return smin(kegel(p,a,m,r0,r1),kegel(p,m,b,r1,r2),k);}
// Augapfel mit Pupille in Richtung d, Lid (Werkstoff lid) schneidet oberhalb der Ebene durch lh mit Neigung ln (zornig: innen tief)
static void auge(Tr&t,V p,V c,V d,float R,float pr,int lid=0,float lh=.3f,float ln=0,int iris=0){V q=p-c;d=norm(d);float s=len(q)-R;u(t,s,WEISS);float al=dot(q,d),rad=len(q-d*al);if(al>0){if(iris)u(t,std::max(s-.05f,rad-pr*1.45f),iris);u(t,std::max(s-.09f,rad-pr),PUP);if(d.z>.3f){V g=c+d*(R*.92f)+V{-pr*.45f,pr*.55f,.12f};u(t,len(p-g)-pr*.42f,GLZ);}}
  if(lid){float l=std::max(len(q)-R-.22f,lh*R+ln*q.x-q.y);u(t,l,lid);}}
struct Bau{Figur F;
  void bild(const char*n,std::function<Tr(V)>f,float yaw,float ox,float oy,int bw=16,int bh=16,float sc=1,float pitch=0,float roll=0,int g=0){
    auto T=[=](V p){return rx(ry(rz(p*(1/sc),-roll),-yaw),-pitch);};
    F.teile.push_back({n,[=](V p){Tr t=f(T(p));t.d*=sc;return t;},T,ox,oy,g,bw,bh});}};
static void arm2(Tr&t,V p,V a,V h,float l1,float l2,V pol,float r,int m1,int m2,int mh,float hr=1.25f){V e=knick(a,h,l1,l2,pol);u(t,kegel(p,a,e,r*1.12f,r),m1);u(t,kegel(p,e,h,r*.98f,r*.86f),m2);V d=norm(h-e);float x=len(p-h-d*.5f)-hr;V q=norm(cross(d,V{0,0,1}));for(int i=-1;i<=1;i++){V b=h+d*(hr*.9f)+q*(i*hr*.55f);x=smin(x,len(p-b)-hr*.48f,.18f);}u(t,x,mh);}
static float fuss(V p,V f,float yaw,float g=1){V b=ry(p-f,-yaw)*(1/g);float x=smin(ell(b-V{0,1.0f,.7f},{1.45f,1.15f,2.1f}),kegel(b,{0,1.1f,-.2f},{0,2.4f,-.3f},1.2f,1.1f),.6f);return std::max(x,-b.y)*g;}
