// Fass, Hocker, Tisch (mit und ohne Gedeck)
#include "haus.h"
static float zyl(V p,float r,float y0,float y1,float k){float d=hypotf(p.x,p.z)-r+k,h=fabsf(p.y-(y0+y1)*.5f)-(y1-y0)*.5f+k;return std::min(std::max(d,h),0.f)+hypotf(std::max(d,0.f),std::max(h,0.f))-k;}
static float kasten(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
// ---- Fass: Farbreihe 2 (1 dunkel,2,3,4,5 Holz; 7,15 rotbraun; 6 hell)
static float fassr(float y){float t=(y-9.5f)/9.5f;return 6.95f-.95f*t*t;}
static Tr fass(V p){Tr t{1e9f,0};float r=hypotf(p.x,p.z),w=atan2f(p.x,p.z);float R=fassr(p.y);float d=(r-R)*.95f;float fu=fabsf(remainderf(w,6.2832f/14))*R;d+=.13f*ss(.32f,.05f,fu);
  float k=std::max(d,std::max(-p.y,p.y-19));float innen=std::max(r-R+.75f,18.1f-p.y);u(t,std::max(k,-innen),1);
  u(t,std::max(fabsf(r-5.4f)-5.6f,0.f)+0.f>0?1e9f:std::max(r-5.9f,fabsf(p.y-17.6f)-.55f),2);
  for(float b:{3.2f,6.1f,12.6f,15.6f}){float h=fabsf(p.y-b)-.72f;u(t,std::max(std::max(r-R-.22f,h),R-r-.6f)-.06f,3);}
  u(t,ell(p-V{0,18.35f,2.6f},{.85f,.45f,.85f}),4);return t;}
static Pkt fassf(int m,V p,V n,float l,float gl){float w=atan2f(p.x,p.z);
  if(m==1){float R=fassr(p.y);int s=(int)floorf(w/(6.2832f/14)+.5f);float g=maser(p.y+20*hsh(abs(s),1),fabsf(w)*R*1.3f+7*abs(s),3);Pkt q=ramp({1,2,3,4,5},.12f+.80f*l+.07f*g+.07f*(hsh(abs(s),4)-.5f),1.f);if(p.y>18.6f)auf(q,ton(5,1.02f),.45f);return q;}
  if(m==2){float X=fabsf(p.x);float br=fmodf(p.x+20.f+1.2f,2.4f)-1.2f;int s=(int)floorf((X+1.2f)/2.4f);float g=maser(p.z+9*s,X*1.2f+5*s,8);Pkt q=ramp({2,3,4,5},.10f+.72f*l+.12f*g+.12f*(hsh(s,9)-.5f),1.f);auf(q,ton(1,.9f),.75f*ss(.26f,.08f,fabsf(fabsf(br)-1.2f)));auf(q,ton(1,.9f),.5f*ss(4.9f,5.9f,hypotf(p.x,p.z)));return q;}
  if(m==4)return ramp({15,2,3},.3f+.6f*l);
  Pkt q=ramp({1,15,7},.15f+.95f*l,1.f);auf(q,ton(6,1.f),.75f*gl+.18f*ss(.75f,.95f,l));float ni=fabsf(remainderf(w,6.2832f/7));auf(q,ton(1,.8f),.5f*ss(.10f,.05f,ni)*0);return q;}
// ---- Hocker: Farbreihe 5 (1 dunkel,2,3,4 Holz; 7,6 heller Bezug)
static Tr hocker(V p){Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};float r=hypotf(p.x,p.z);
  u(t,zyl(p,6.6f,5.6f,8.0f,.75f),1);u(t,zyl(p,5.3f,7.2f,8.5f,.5f),2);
  for(int i=0;i<2;i++){float z=i?4.1f:-3.7f;u(t,kegel(s,{3.9f,6.2f,z},{4.6f,.55f,z*1.12f},.95f,.75f),3);}
  u(t,kegel(p,{-4,2.6f,4.3f},{4,2.6f,4.3f},.5f,.5f),3);(void)r;return t;}
static Pkt hockerf(int m,V p,V n,float l,float gl){float r=hypotf(p.x,p.z),w=atan2f(p.x,p.z);
  if(m==1){Pkt q=n.y>.6f?ramp({7,6},.1f+.95f*l,1.05f):ramp({2,3,4},.05f+.9f*l,1.f);if(n.y<=.6f){float g=maser(fabsf(w)*6,p.y*2,2);hell(q,1+.10f*g);auf(q,ton(1,.9f),.5f*strich(p.y-6.3f,.10f,.14f));for(int i=0;i<1;i++){float ni=fabsf(remainderf(w,.449f))*6.6f;auf(q,ton(4,1.15f),.9f*ss(.42f,.2f,hypotf(ni,p.y-7.0f)));}}return q;}
  if(m==2){float k=r+.35f*(rau(fabsf(p.x)*.6f,p.z*.6f,0,0,3)-.5f)*2;float ri=sinf(k*4.4f);Pkt q=ramp({2,3,4},.25f+.70f*l+.13f*ri,1.04f);float sp=fabsf(remainderf(w-.3f,2.2f))*r;auf(q,ton(2,.85f),.55f*ss(.22f,.06f,fabsf(fabsf(w)-1.9f)*r)*ss(.6f,1.4f,r)*ss(4.4f,3.6f,r));(void)sp;auf(q,ton(2,.8f),.8f*ss(.5f,.25f,r));return q;}
  Pkt q=ramp({1,2,3,4},.15f+.85f*l+.05f*maser(p.y*2,p.x*2,6),1.f);return q;}
// ---- Tisch: Farbreihe 5. Laenge beliebig: Mitte alle 16 Punkte gespiegelt, Mitte in y alle 8 Punkte gleich
static Pkt tisch(float x,float y,float W,float H){
  float ux=std::min(x,W-x);float mx=fabsf(remainderf(x-W*.5f,16));if(W==32)mx=fabsf(remainderf(x-8,16));float top=H-5.6f;Pkt p;
  if(ux<.45f||y<.45f){p=frei();schattig(p,1,.35f);return p;}
  if(y<top){float fy=fmodf(y+3.6f,8);int s=0;float ex=ux<8?ux:8+mx;   // Bretter
    float g=.75f*maser(ex*.45f,fy*1.0f+s*3,17)+.25f*sinf(fy*5.1f+.5f*sinf(ex*.5f));float t=.50f+.17f*g;
    t+=.22f*ss(1.1f,.4f,fy)-.20f*ss(6.9f,7.7f,fy);
    if(ux<3.1f){float g2=maser(y,ux*1.3f,9,8);t=.56f+.15f*g2+.25f*ss(1.3f,.6f,ux);}
    p=ramp({2,3,4},t,1.02f+.05f*ss(20,0,y));
    float f=ss(.26f,.08f,std::min(fy,8-fy))*ss(3.0f,3.2f,ux);f=std::max(f,ss(.26f,.08f,fabsf(ux-3.1f)));auf(p,ton(1,1.0f),.80f*f);
    for(float ny:{2.0f,6.0f}){float d=hypotf(ux-1.7f,fmodf(y+3.6f,8)-ny);auf(p,ton(1,.95f),.75f*ss(.5f,.28f,d));auf(p,ton(4,1.12f),.6f*ss(.24f,.08f,d));}
    auf(p,ton(4,1.12f),.75f*std::max(ss(1.25f,.8f,y),ss(1.15f,.75f,ux)*.8f));auf(p,ton(1,.95f),.92f*std::max(ss(.75f,.5f,y),ss(.75f,.5f,ux)));}
  else{float v=y-top;p=frei();
    float bein=fabsf(ux-3.6f);schattig(p,1,(.80f-.08f*v)*ss(.2f,2.2f,ux)*ss(5.6f,4.0f,v));
    if(bein<1.45f&&v<5.2f){float r=bein/1.45f;p=ramp({1,2,3,4},.78f-.62f*r*r-.25f*ss(1.6f,.9f,v)-.1f*ss(4,5.2f,v),1);auf(p,ton(1,.9f),.9f*std::max(ss(1.1f,1.35f,bein),ss(4.7f,5.0f,v)));}
    if(v<2.0f){float g=maser(ux<8?ux:8+mx,v*1.2f,4);p=ramp({1,2,3},.72f+.12f*g-.35f*ss(1.0f,2.f,v));auf(p,ton(4,1.12f),.8f*ss(.45f,.2f,v));auf(p,ton(1,.95f),.9f*std::max(ss(1.55f,1.85f,v),ss(.75f,.5f,ux)));}}
  return p;}
// Schale mit Fruechten und zwei Becher (Reihe 5: 5 gruen, 6/7 helles Geschirr)
static void teller(Pkt&p,float X,float Y,float r,bool frucht){float d=hypotf(X,Y);auf(p,ton(1,.9f),.55f*ss(r+1.0f,r-.4f,hypotf(X,Y-.8f)));if(d<r+.5f){Pkt q=ramp({7,6},.55f-.35f*Y/r,1.04f);float in=r-(frucht?1.25f:.85f);auf(q,ton(7,.72f),ss(in+.15f,in-.1f,d)*(.55f+.3f*ss(in,-in,Y)));auf(q,ton(1,.95f),.85f*strich(d-r+.05f,.16f,.14f));auf(q,ton(8,1.f),.55f*strich(d-r+.62f,.10f,.14f)*ss(.2f,-r,Y));auf(p,q,ss(r+.3f,r+.1f,d));}}
static Pkt gedeck(float x,float y){Pkt p=tisch(x,y,48,32);float X=x-24,Y=y-7.2f;teller(p,X,Y,6.2f,true);
  struct F{float x,y,r;};for(F f:{F{0,-2.5f,2.0f},F{-2.7f,-.6f,2.0f},F{2.7f,-.6f,2.0f},F{-1.55f,2.0f,2.0f},F{1.55f,2.0f,2.0f},F{0,-.2f,2.15f}}){float a=X-f.x,b=Y-f.y,d=hypotf(a,b)/f.r;if(d<1.12f){Pkt q=ton(5,mixf(.92f,.42f,ss(.1f,1.f,d))+.18f*cl(-b/f.r,-1,1));auf(q,ton(8,1.f),.75f*ss(.30f,.12f,hypotf(a,b+f.r*.42f)/f.r));auf(q,ton(1,.9f),.9f*ss(.80f,1.0f,d));auf(q,ton(2,.8f),.9f*ss(.13f,.05f,fabsf(a)/f.r)*ss(-.35f,-.75f,b/f.r)*0);auf(p,q,ss(1.12f,1.0f,d));}}
  for(int s=-1;s<=1;s+=2){float a=(X-s*11.5f)*1,b=Y-2.6f;teller(p,a,b,3.0f,false);auf(p,ton(2,.72f),.92f*ss(1.75f,1.45f,hypotf(a,b)));auf(p,ton(4,1.1f),.7f*ss(.7f,.3f,hypotf(a,b+.8f)));}
  return p;}
int main(int,char**a){
  Moebel F{fass,fassf,8,18.4f};F.kipp=.90f;F.kontur=1;Moebel H{hocker,hockerf,8,10.6f};H.kipp=.92f;H.kontur=1;
  std::vector<Bild>B={{"fass",2,3,aus(rendere(F,2,3))},{"hocker",2,2,aus(rendere(H,2,2))},
   {"tisch",6,4,[](float x,float y){return tisch(x,y,48,32);}},{"gedeck",6,4,gedeck}};
  schreibe(B,a[1]);}
