// Hilfen fuer die Bosse: Modellraum = Bildebene (x rechts, y nach UNTEN in SNES-Punkten, z zum Betrachter), Ursprung frei je Bild
#pragma once
#include "boss3_kern.h"
static inline V bild(V p){V q=rx(p,KAM);return{q.x,-q.y,q.z};}
static const V MITTE{0,1.0f,.55f};
static inline float kette(V p,std::initializer_list<V>L,std::initializer_list<float>R,float k){auto a=L.begin();auto r=R.begin();float d=1e9f;for(size_t i=0;i+1<L.size();i++)d=i?smin(d,kegel(p,a[i],a[i+1],r[i],r[i+1]),k):kegel(p,a[i],a[i+1],r[i],r[i+1]);return d;}
static inline float quader(V p,V m,V h,float r){V q{fabsf(p.x-m.x)-h.x+r,fabsf(p.y-m.y)-h.y+r,fabsf(p.z-m.z)-h.z+r};V o{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(o)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static inline float ring(V p,V m,V ax,float R,float r){V d=p-m;float h=dot(d,ax);V q=d-ax*h;float a=len(q)-R;return sqrtf(a*a+h*h)-r;}
static inline float strich(float x,float y,float ax,float ay,float bx,float by){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-ax-dx*t,y-ay-dy*t);}
static inline float rausch(V p){return sinf(p.x*1.7f+1.3f*sinf(p.y*1.1f+p.z))*sinf(p.y*1.9f+1.1f*sinf(p.z*1.3f+p.x*.7f));}
// Teil, dessen Bild bw x bh Punkte misst; (cx,cy) = Modellursprung im Bild (von oben links)
static void teil(Figur&F,std::string n,int bw,int bh,float cx,float cy,int ges,V licht,std::function<Tr(V)>f,std::function<V(V)>innen=nullptr){
  Teil T;T.name=n;T.f=[=](V p){return f(bild(p));};T.innen=[=](V p){V q=bild(p);return innen?innen(q):q;};T.ox=cx-bw*.5f;T.oy=bh*.5f-cy;T.gesicht=ges;T.bw=bw;T.bh=bh;T.licht=licht;F.teile.push_back(T);}
