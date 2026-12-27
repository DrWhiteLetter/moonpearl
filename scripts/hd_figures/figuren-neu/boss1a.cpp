// Agahnim (Boegen 066, 067): ein Modell, Ansichten vorn/hinten (halb, gespiegelt), schraeg und seitlich nach links
#include "boss1_kern.h"
enum{A_NIX,A_HAUT,A_HELM,A_RAND,A_HAAR,A_ROBE,A_INNEN,A_BAHN,A_SAUM,A_GOLD,A_KRAGEN,A_ZAHN,A_AERMEL,A_HAND,A_SCHUH,A_STEIN};
static const float PAL[16][3]={{0},{255,255,255},{197,65,131},{180,139,41},{238,197,115},{41,41,41},{148,213,57},{106,131,32}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{3,4,.6f,1.05f,.85f,1.12f,0},{7,6,.10f,1.02f,.62f,1.10f,1.1f},{2,1,.0f,.25f,.6f,1.12f,.8f},{6,1,.35f,1.05f,.72f,1.02f,.3f},{7,6,.0f,.50f,.55f,1.05f,.15f},{5,7,.0f,.30f,.8f,1.05f,0},{6,1,.10f,.95f,.7f,1.03f,.2f},{2,1,.0f,.16f,.62f,1.12f,.4f},{3,4,.15f,1.f,.65f,1.22f,1},{5,7,.05f,.40f,.8f,1.05f,.2f},{4,1,.5f,1.1f,.75f,1.02f,.6f},{7,6,.0f,.70f,.55f,1.08f,.15f},{3,4,.15f,1.f,.62f,1.1f,.2f},{3,4,.0f,.8f,.55f,1.1f,.6f},{2,1,.0f,.5f,.8f,1.2f,1}};
static const V KM{0,20.2f,.6f};
static Tr kopf_(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-.6f,0},{4.45f,4.6f,4.5f});sk=smin(sk,ell(p-V{0,-3.6f,1.3f},{2.6f,2.3f,2.9f}),1.2f);
  sk=smin(sk,ell(s-V{2.5f,-1.9f,3.0f},{1.3f,.9f,1.2f}),.7f);                              // hohe Wangenknochen
  sk=smin(sk,kegel(p,{0,-.3f,4.5f},{0,-2.3f,5.7f},.55f,.62f),.5f);                       // Hakennase
  V e=rz(s-V{4.2f,-1.2f,.2f},-.5f);sk=smin(sk,kegel(V{e.x,e.y,e.z*1.6f},{0,0,0},{3.4f,.3f,0},1.0f,.12f)*.7f,.4f);u(t,sk,A_HAUT);
  // Helmkuppel mit Laengsrippen, Rand und Spitze
  V h=rx(p-V{0,1.75f,-.2f},-.12f);float w=atan2f(h.x,h.z);float he=ell(h-V{0,.5f,0},{5.7f,6.3f,5.7f});he=std::max(he,-h.y);u(t,he,A_HELM);
  float r=sqrtf(h.x*h.x+h.z*h.z);u(t,(sqrtf(powf(r-5.55f,2)+powf(h.y*.8f-.1f,2))-.72f),A_RAND);
  u(t,std::max(ell(h-V{0,.5f,0},{6.1f,6.7f,6.1f}),std::max(fabsf(h.x)-.55f,.3f-h.y))*.9f,A_GOLD);
  u(t,smin(ell(h-V{0,6.9f,0},{1.1f,.7f,1.1f}),kegel(h,{0,7.0f,0},{0,8.3f,0},.7f,.15f),.4f),A_GOLD);
  u(t,ell(p-V{0,2.5f,5.9f},{1.1f,1.35f,.7f}),A_GOLD);u(t,ell(p-V{0,2.5f,6.35f},{.68f,.9f,.6f}),A_STEIN);(void)w;
  // Schlaefenhaar
  float ha=smin(kegel(s,{4.6f,.6f,1.4f},{5.6f,-3.4f,1.8f},.8f,1.0f),kegel(s,{5.6f,-3.4f,1.8f},{5.2f,-7.4f,3.2f},1.0f,.2f),.5f);ha=smin(ha,smin(kegel(s,{4.6f,.6f,-.8f},{6.2f,-3.6f,-1.0f},1.0f,1.2f),kegel(s,{6.2f,-3.6f,-1.0f},{6.6f,-8.0f,-.6f},1.2f,.25f),.5f),.25f);u(t,ha,A_HAAR);
  return t;}
struct Pose{float yaw;V hl,hr,el,er;V dl,dr;};
static void hand(Tr&t,V p,V h,V d,V q,float sg){ // d Fingerrichtung, q Spreizrichtung
  float b=ell(p-h-d*.7f,{1.5f,1.5f,1.5f});V n=norm(cross(d,q));if(n.z<0)n=n*-1;
  for(int i=0;i<4;i++){float o=(i-1.5f);V a=h+d*1.2f+q*(o*.80f),m=a+d*(1.7f-.12f*o*o)+q*(o*.55f)+n*.6f,e=m+d*1.6f+q*(o*.05f)+n*.1f;b=smin(b,smin(kegel(p,a,m,.60f,.52f),kegel(p,m,e,.52f,.14f),.15f),.18f);}
  V a=h+d*.5f+q*(sg*1.1f);b=smin(b,smin(kegel(p,a,a+q*(sg*1.1f)+d*.7f,.58f,.5f),kegel(p,a+q*(sg*1.1f)+d*.7f,a+q*(sg*1.3f)+d*2.0f,.5f,.16f),.15f),.2f);u(t,b,A_HAND);
  u(t,sqrtf(powf(len((p-h)-d*dot(p-h,d))-1.05f,2)+powf(dot(p-h,d)+.35f,2))-.42f,A_GOLD);}
static Tr figur(V p,const Pose&P){Tr t{1e9f,0};V o=p;V s=o;s.x=fabsf(o.x);float y=o.y;
  {float k=len(o-KM);if(k<14){Tr q=kopf_(o-KM);u(t,q.d,q.m);}else u(t,k-12,A_HELM);}
  // Untergewand (dunkel) und Robe, vorn offen
  float w=atan2f(o.x,o.z),rs=sqrtf(o.x*o.x+o.z*o.z*1.25f);
  float hem=1.2f+(o.z<0?-.6f:.3f)*ss(0,4,fabsf(o.z)),R=mixf(8.1f,4.3f,powf(cl((y-.8f)/13.f,0,1),.75f))+.34f*sinf(w*9+.6f*sinf(w*3))*ss(11,2,y);
  float inn=std::max((rs-(R-1.1f))*.75f,std::max(y-13,.5f-y));u(t,inn,A_INNEN);
  float ro=std::max((rs-R)*.72f,std::max(y-14.5f,hem-y));ro=std::max(ro,-(rs-(R-.9f))*.72f);float sp=o.z>0?s.x-(1.0f+.26f*(13.5f-y)):9;u(t,std::max(ro,-sp*.9f),A_ROBE);
  float sa=std::max(ro-.16f,-sp*.9f);u(t,std::max(sa,std::min(y-hem-.95f,o.z>0?sp-.95f:9.f)),A_SAUM);
  // Mittelbahn mit Goldzeichen
  if(o.z>0){float b=1.35f+.07f*(12-y);u(t,std::max(std::max((rs-(R-.45f))*.72f,s.x-b),std::max(y-12.5f,1.6f+.35f*s.x-y)),A_BAHN);u(t,std::max(std::max((rs-(R-.35f))*.72f,fabsf(s.x-b)-.22f),std::max(y-12.5f,1.6f+.35f*s.x-y)),A_GOLD);}
  // Schultermantel
  float ma=ell(o-V{0,12.9f,-.2f},{6.9f,3.4f,5.0f});ma=smin(ma,ell(s-V{5.0f,13.2f,0},{2.8f,2.4f,2.9f}),1.2f);ma=std::max(ma,(o.z>1?(2.6f-s.x*.9f+(y-13.f)*.55f):-9.f)*.6f);u(t,ma,A_ROBE);
  // Kragen, Zahnkette, Brustschmuck
  float kr;kr=ell(o-V{0,13.2f,.3f},{4.8f,2.7f,4.7f});u(t,kr,A_KRAGEN);
  {float hk=fabsf(sqrtf(o.x*o.x+(o.z+.2f)*(o.z+.2f))-mixf(3.8f,6.3f,cl((y-14.5f)/3.6f,0,1)))-.32f;hk=std::max(hk,std::max(fabsf(y-15.4f)-1.5f-.4f*ss(0,-4,o.z),o.z-1.0f+.0f*s.x));hk=std::max(hk,-3.f-o.z);u(t,hk*.8f,A_SAUM);}
  {V q=o-V{0,15.6f,.4f};u(t,(sqrtf(powf(sqrtf(q.x*q.x+q.z*q.z)-3.5f,2)+powf(q.y+q.z*.16f,2))-.5f)*.9f,A_GOLD);} // Stehkragen
  for(int i=0;i<5;i++){float a=(i-2)*.36f;V b{sinf(a)*4.7f,12.9f+.55f*fabsf(i-2.f),.3f+cosf(a)*4.9f};u(t,kegel(o,b,b+V{0,-1.5f,.5f},.50f,.1f),A_ZAHN);}
  {float kx=s.x;float ky=12.0f+.16f*kx*kx;V q=o-V{0,ky,0};float z=sqrtf(std::max(0.f,1-powf(kx/7.1f,2)-powf((ky-12.9f)/3.6f,2)))*5.2f;u(t,(sqrtf(powf(q.y,2)+powf(o.z-z-.1f,2))-.5f+std::max(0.f,kx-4.4f))*.8f,A_GOLD);u(t,ell(o-V{0,11.2f,5.3f},{1.25f,1.35f,.8f}),A_GOLD);u(t,ell(o-V{0,11.2f,5.9f},{.75f,.85f,.6f}),A_STEIN);}
  // langes weisses Rueckenhaar
  {float h=1e9f;for(int i=0;i<3;i++){float x=1.9f+i*1.75f;V a{x*.8f,19.f,-3.9f+.5f*i},m{x*1.02f+.3f,12.f,-6.2f+.4f*i},b{x*1.1f+.5f*(i==2),3.8f+i*1.5f,-7.7f+.5f*i};h=smin(h,smin(kegel(s,a,m,1.1f,1.25f),kegel(s,m,b,1.25f,.2f),.5f),.12f);}h=smin(h,ell(o-V{0,17.4f,-2.0f},{4.6f,3.4f,3.4f}),.6f);for(int i=0;i<2;i++)h=smin(h,kegel(s,{.7f+i*1.5f,17.f,-4.8f},{.5f+i*1.6f,12.6f+i*.6f,-6.0f},1.0f,.2f),.15f);u(t,h,A_HAAR);}
  // Schnabelschuhe
  u(t,smin(ell(s-V{3.0f,1.1f,4.6f},{1.9f,1.25f,2.6f}),kegel(s,{3.1f,1.0f,6.2f},{3.4f,1.8f,7.7f},.95f,.2f),.6f),A_SCHUH);
  // Arme mit weiten Aermeln
  for(int g=-1;g<=1;g+=2){V a{g*5.0f,13.4f,0},el=g<0?P.el:P.er,h=g<0?P.hl:P.hr,d=norm(g<0?P.dl:P.dr);V f=norm(h-el);float L=len(h-el);
    float ar=smin(kegel(o,a,el,2.2f,2.1f),kegel(o,el,h-f*1.4f,2.0f,2.35f),1.2f);
    V m=h-f*1.7f;V dn=V{0,-1,0};dn=dn-f*dot(dn,f);float dl=len(dn);dn=dl>.05f?dn*(1/dl):V{0,0,-1};
    float hg=mixf(2.6f,5.0f,cl(f.y,0,1));V tip=f.y>.3f?el+V{g*1.4f,-hg-.6f,.2f}:m+V{0,-4.6f,-.6f};
    float dr=f.y>.3f?smin(kegel(o,h-f*2.6f,tip,1.5f,.7f),kegel(o,el,tip,2.0f,.7f),2.0f):kegel(o,m-f*.6f,tip,2.1f,.75f);
    ar=smin(ar,dr,2.2f);ar+=.10f*sinf(dot(o,V{1.1f,1.9f,.8f})*1.3f);ar=std::max(ar,dot(o-(h-f*1.0f),f));u(t,ar*.85f,A_AERMEL);
    float al=dot(o-(h-f*1.0f),f);u(t,std::max(ar-.2f,fabsf(al+.45f)-.5f)*.85f,A_SAUM);u(t,std::max(ar+.5f,al-.1f)*.85f,A_INNEN);
    (void)L;u(t,kegel(o,h-f*1.8f,h,.85f,.8f),A_HAND);
    V q=norm(cross(d,V{0,0,1}));hand(t,o,h,d,q,q.x*g>0?-1:1);}
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;LICHT=norm({-.22f,1.0f,.85f});
  F.deko=[](Probe&q,V o,V n,int g,float k,float sp){V p=o-KM;float x=p.x,y=p.y,L=mixf(.8f,1.05f,k);
    if(q.m==A_HAUT&&p.z>1.2f){
      ueber(q,3,5,.1f,.9f,.45f*ss(.2f,1.5f,y)*ss(4.6f,3.2f,fabsf(x))); // Schatten unter dem Helmrand
      for(int s=-1;s<=1;s+=2){float X=(x-s*2.0f)*s,Y=y+.75f;ueber(q,3,2,.35f,.75f,.6f*ei(X,Y,.05f,-.15f,1.65f,1.25f,.6f));
        float ob=.55f+.38f*X,a=ei(X,Y,0,0,1.35f,1.1f)*ss(.06f,-.10f,Y-ob);ueber(q,1,1,0,1.03f,a);ueber(q,2,5,.1f,1.f,ei(X,Y,-.2f,-.02f,.62f,.74f)*a);ueber(q,5,5,0,.6f,ei(X,Y,-.2f,-.02f,.24f,.42f)*a);ueber(q,5,5,0,1,ss(.34f,.16f,fabsf(Y-ob-.14f))*ss(1.75f,1.4f,fabsf(X-.05f)));
        ueber(q,3,5,.35f,.8f,.7f*ss(.2f,.07f,fabsf(Y+1.15f+.12f*X*X-.1f*X))*ss(1.3f,1.0f,fabsf(X)));        // Traenensack
        ueber(q,3,5,.45f,.8f,.7f*ss(.22f,.08f,fabsf((x*s-1.35f)-.55f*(-2.6f-y)))*ss(-2.5f,-2.9f,y)*ss(-4.6f,-4.1f,y));} // Falte zum Mund
      // hoehnischer Mund mit Zaehnen
      float my=y+4.35f-.10f*x*x-.10f*x;float mu=ei(x,my,0,0,1.55f,.62f);ueber(q,2,5,.45f,.8f,mu);ueber(q,1,4,.2f,1.f,ss(.42f,.28f,fabsf(my-.12f))*ss(1.25f,1.05f,fabsf(x))*(.35f+.65f*ss(.05f,.13f,fabsf(fmodf(x+10.f,.62f)-.31f))));ueber(q,5,5,0,.9f,ss(.2f,.08f,fabsf(my-.5f))*ss(1.7f,1.4f,fabsf(x)));}
    if(q.m==A_HELM){float w=atan2f(p.x,p.z);ueber(q,7,5,.2f,.9f,.5f*ss(.16f,.05f,fabsf(sinf(w*4+.785f)))*ss(7.2f,5.5f,y));}
    if(q.m==A_HAAR){float st=sinf(atan2f(o.x,-o.z)*26+y*.7f+1.4f*sinf(y*.6f));ueber(q,6,7,.15f,L,.42f*ss(.35f,.95f,st));}
    if(q.m==A_ROBE||q.m==A_AERMEL){float w=atan2f(o.x,o.z),yy=o.y; // eingewebtes Rautenmuster
      if(q.m==A_ROBE&&yy<10){float X=w*7,Y=yy*.95f;float a=fabsf(X-roundf(X))+fabsf(Y-roundf(Y));ueber(q,6,1,.05f,L,.40f*ss(.24f,.14f,a)*ss(1.8f,2.8f,yy));}}
    if(q.m==A_BAHN){float yy=o.y;float m=0;for(float c:{4.0f,7.0f})m=std::max(m,std::max(ss(.75f,.6f,fabsf(o.x)*1.0f+fabsf(yy-c)*.7f)-ss(.40f,.25f,fabsf(o.x)+fabsf(yy-c)*.7f),0.f));ueber(q,2,5,.1f,.9f,.9f*m);}};
  auto T=[&](const char*n,Pose P,float ox){F.teile.push_back({n,[=](V p){return figur(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},ox,-13.3f,1,32,32});};
  auto sy=[](V a){a.x=-a.x;return a;};const float H=3.14159265f;
  auto B=[&](const char*n,float yaw,V h,V e,V d){T(n,{yaw,h,sy(h),e,sy(e),d,sy(d)},0);};
  B("F0",0,{-11.6f,22.0f,2.0f},{-10.0f,14.6f,.5f},{-.05f,1,.1f});
  B("F1",0,{-10.4f,12.2f,5.6f},{-9.0f,11.2f,0},{-.35f,.75f,.55f});
  B("FX",0,{-5.6f,10.2f,7.2f},{-9.2f,9.4f,1.2f},{.65f,.6f,.45f});
  B("B0",H,{-10.2f,19.0f,3.2f},{-9.8f,13.2f,1.2f},{-.05f,1,.2f});
  B("B1",H,{-10.2f,23.6f,2.2f},{-9.6f,16.0f,.4f},{-.05f,1,.1f});
  B("BX",H,{-7.0f,12.0f,6.2f},{-9.6f,10.0f,.6f},{.3f,.8f,.4f});
  T("D0",{-.66f,{-8.6f,17.4f,8.2f},{2.8f,11.0f,8.6f},{-8.8f,12.4f,2.2f},{7.4f,10.2f,3.4f},{-.2f,1,.25f},{-.35f,.8f,.5f}},.6f);
  T("D1",{-.66f,{-9.6f,22.6f,5.6f},{2.8f,15.0f,8.8f},{-9.0f,14.8f,1.6f},{7.6f,11.2f,3.4f},{-.2f,1,.2f},{-.3f,.9f,.4f}},.6f);
  T("S0",{-1.15f,{-3.6f,18.4f,9.0f},{4.2f,17.4f,8.0f},{-6.0f,13.0f,3.0f},{6.2f,12.0f,4.0f},{-.1f,1,.25f},{-.1f,1,.25f}},1.75f);
  T("S1",{-1.15f,{-3.6f,18.4f,10.6f},{4.0f,10.8f,9.6f},{-6.0f,13.0f,3.0f},{6.2f,12.0f,4.0f},{-.1f,1,.35f},{-.1f,.9f,.6f}},1.75f);
  alle(F,v[1]);}
