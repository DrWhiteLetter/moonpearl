// Gemeinsame Helfer der Gruppe rest1. Bildraum b: x rechts, y oben im Bild, z zum Betrachter; Weltraum w wie kern.h
#pragma once
#include "rest1_kern.h"
typedef std::function<Tr(V)> Fn;
static inline V bild(V w){return rx(w,KAM);} static inline V welt(V b){return rx(b,-KAM);}
static inline float kap(V p,V a,V b,float r){return kegel(p,a,b,r*1.001f,r);}
static inline float ring(V p,float R,float r){float q=sqrtf(p.x*p.x+p.z*p.z)-R;return sqrtf(q*q+p.y*p.y)-r;} // um y
static inline float kette(V p,std::vector<V>a,std::vector<float>r,float k=.6f){float d=1e9f;for(size_t i=0;i+1<a.size();i++)d=smin(d,kegel(p,a[i],a[i+1],r[i],r[i+1]==r[i]?r[i]*.999f:r[i+1]),k);return d;}
static inline float lin(float d,float w){return ss(w,w*.45f,fabsf(d));}
static inline float strich(float x,float y,float ax,float ay,float bx,float by,float w){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return ss(w,w*.5f,hypotf(x-ax-dx*t,y-ay-dy*t));}
static void dazu(Figur&F,std::string n,Fn f,int ges=0,float sc=1,float ox=0,float oy=0,std::function<V(V)>dreh=nullptr,int bw=16,int bh=16,float alpha=1){ // dreh: Welt -> Modell
  auto D=dreh?dreh:[](V p){return p;};F.teile.push_back({n,[=](V p){Tr t=f(D(p*(1/sc)));t.d*=sc;return t;},[=](V p){return D(p*(1/sc));},ox,oy,ges,bw,bh,alpha});}
static inline float kiste(V p,V h,float r){V q{fabsf(p.x)-h.x+r,fabsf(p.y)-h.y+r,fabsf(p.z)-h.z+r};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static inline float stumpf(V b,float a,float i,float h){float m=std::max(fabsf(b.x),fabsf(b.y));float nx=h,nz=a-i,l=hypotf(nx,nz);return std::max(std::max(((m-a)*nx+b.z*nz)/l,b.z-h),std::max(m-a,-b.z-1));} // Pyramidenstumpf zum Betrachter, Grundkante a, Deckkante i
static inline V dreh(V b,float a){return rz(b,-a);}

static const V MITTE{0,1.0f,.85f};
// Bild im Bildraum b; sym: Licht von vorn oben
static void neu(Figur&F,std::string n,Fn f,int g,int bw,int bh,bool sym=false,float sc=1,float ox=0,float oy=0){dazu(F,n,[=](V p){return f(bild(p));},g,sc,ox,oy,nullptr,bw,bh);auto&T=F.teile.back();T.innen=[=](V p){return bild(p*(1/sc));};if(sym)T.licht=MITTE;}
static inline V sy(V b){b.x=fabsf(b.x);return b;}
// Augen in Bildraumkoordinaten: Mitte cx,cy; Hoehe h
static void augen(Probe&q,V b,float cx,float cy,float w,float h,int iris,float zmin){if(b.z<zmin)return;float x=fabsf(b.x)-cx,y=b.y-cy;float a=ei(x,y,0,0,w,h);ueber(q,5,5,0,1,ei(x,y,0,.12f*h,w*1.22f,h*1.18f));ueber(q,1,1,0,1.02f,a);ueber(q,iris,5,.25f,1,a*ei(x,y,-.15f*w,-.05f*h,w*.68f,h*.8f));ueber(q,5,5,0,1,a*ei(x,y,-.15f*w,0,w*.38f,h*.5f));ueber(q,1,1,0,1.05f,ei(b.x-(b.x>0?cx:-cx),y,-.3f*w,.38f*h,w*.28f,h*.25f));}
