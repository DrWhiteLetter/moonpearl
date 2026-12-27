// Geldman, lauernde Augen, Krabbe unter Busch/Stein, Tektit, Stal, Steintafel, Steinfratze
#include "wild1_h.h"
enum{N_,SAND,BRAUE,AUG,LOCH};
static const St SA={{5,5,0,0,1,1,0},{2,6,.02f,.72f,.75f,1.06f,.4f},{7,6,.1f,.95f,.65f,1.08f,.5f},{1,1,0,0,.8f,1.02f,.3f},{5,2,.2f,.4f,.6f,1,0},{7,6,.2f,1,.6f,1.05f,.2f}};
static float riesel(V p){return .10f*sinf(p.y*3.1f+1.3f*sinf(p.x*1.1f)+p.z)+.06f*sinf(p.x*4.3f+p.y*1.7f);}
// Hand mit gespreizten Fingern
static float hand(V p,V c,float sg,float hoch){float d=eb(p,c,2.1f,1.9f,1.5f);static const float F[][2]={{-2.4f,2.6f},{.2f,4.8f},{3.0f,1.6f},{2.8f,-1.6f}};for(int i=0;i<4;i++){V a{F[i][0]*sg,F[i][1]*hoch,.4f},m=a*.6f+V{0,.35f,.7f};d=smin(d,smin(kegel(p,c+V{a.x*.3f,a.y*.3f,.3f},c+m,1.05f,.85f),kegel(p,c+m,c+a,.85f,.42f),.3f),.3f);}return d;}
static Tr geldman(V p){TR; // 48x16, waechst aus dem Sand
  auto Q=[](float x,float y,float z=0){return P(x,y,z,48,16);};
  float k=smin(eb(p,Q(24.f,5.0f,2.2f),4.4f,4.5f,3.6f),eb(p,Q(24.f,11.4f,.6f),6.6f,4.8f,3.8f),1.4f);
  float a=smin(kegel(p,Q(28.5f,7.0f,.6f),Q(32.6f,8.6f,.6f),3.2f,3.0f),kegel(p,Q(32.6f,8.6f,.6f),Q(37.5f,10.6f,1.4f),2.6f,1.9f),1.0f);a=smin(a,hand(p,Q(40.6f,9.6f,2.0f),1,1.0f),.8f);
  float b=smin(kegel(p,Q(19.5f,7.0f,.6f),Q(15.4f,8.4f,.6f),3.2f,3.0f),kegel(p,Q(15.4f,8.4f,.6f),Q(11.0f,10.8f,1.4f),2.6f,1.9f),1.0f);b=smin(b,hand(p,Q(9.7f,10.7f,2.0f),-1,1.0f),.8f);
  k=smin(k,smin(a,b,.8f),.7f);k=smin(k,smin(eb(p,Q(21.4f,9.8f,3.4f),2.7f,1.8f,1.6f),eb(p,Q(26.6f,9.8f,3.4f),2.7f,1.8f,1.6f),.35f),.35f);
  // auslaufender Sandfuss
  for(int i=0;i<9;i++)k=smin(k,eb(p,Q(12.5f+i*2.9f,14.6f+.5f*sinf(i*2.4f),1.6f),2.3f,1.3f+.3f*sinf(i*1.7f),2.0f),.5f);
  k+=riesel(p)*ss(8.f,3.f,p.y);k=std::max(k,-7.35f-p.y);u(t,k*.85f,SAND);
  u(t,smin(kegel(p,Q(20.6f,2.8f,5.0f),Q(23.7f,4.4f,5.7f),.95f,.8f),kegel(p,Q(27.4f,2.8f,5.0f),Q(24.3f,4.4f,5.7f),.95f,.8f),.3f),BRAUE);
  for(int s=-1;s<=1;s+=2)u(t,eb(p,Q(24+s*2.0f,5.5f,5.0f),1.55f,1.35f,.8f),AUG);u(t,eb(p,Q(24,8.3f,5.2f),1.7f,.55f,.5f),LOCH);
  return t;}
static Tr zerfall(V p){TR; // 32x16 spiegelgleich, Koerper zerrieselt
  V s=p;s.x=fabsf(p.x);float k=smin(eb(p,{0,3.0f,1.8f},4.0f,4.0f,3.3f),eb(p,{0,-3.6f,.4f},6.4f,3.6f,3.6f),1.2f);
  k=smin(k,smin(kegel(s,{4.2f,-.8f,.6f},{8.4f,-2.4f,.8f},2.5f,1.8f),hand(s,{10.6f,-1.6f,1.6f},1,.85f),.6f),.5f);
  static const float B[][3]={{5.8f,5.2f,.9f},{8.6f,5.6f,.6f},{7.4f,3.0f,.8f},{12.6f,4.6f,.7f},{14.2f,1.8f,.55f},{14.4f,5.8f,.45f},{10.6f,6.4f,.45f},{13.6f,-5.0f,.7f},{10.0f,-6.0f,.85f},{3.2f,6.7f,.55f},{14.6f,-2.2f,.45f}};
  for(auto&b:B)k=std::min(k,ku(s,{b[0],b[1],1.0f},b[2]));for(int i=0;i<4;i++)k=smin(k,eb(s,{1.6f+i*2.6f,-6.2f,1.4f},2.0f,1.0f+.2f*(i&1),1.8f),.4f);
  k+=1.6f*riesel(p)+.10f*flecken(s,3.0f);k=std::max(k,-7.4f-p.y);u(t,k*.75f,SAND);
  u(t,kegel(s,{3.4f,4.6f,4.6f},{.4f,2.9f,5.3f},.95f,.8f),BRAUE);u(t,eb(s,{2.0f,1.9f,4.6f},1.55f,1.3f,.8f),AUG);u(t,eb(p,{0,-.8f,4.7f},1.5f,.6f,.5f),LOCH);return t;}
static void sad(Probe&q,V p,V n,float k,float ex,float ey){
  if(q.m==AUG)for(int s=-1;s<=1;s+=2)auge(q,p,{ex+s*2.0f,ey,1.45f,1.2f,5,-s*.45f,-.2f,.42f,.42f},ex);
  if(q.m==SAND){float x=fabsf(p.x-ex);float r=sinf(p.y*2.7f+1.4f*sinf(x*.9f)+.3f*x);ueber(q,2,7,.15f,mixf(.75f,1.05f,k),.42f*ss(.45f,.95f,r));float g=fabsf(sinf(x*37.7f+floorf(p.y*3.2f)*4.7f)*sinf(p.y*29.3f+floorf(x*3.2f)*2.9f));ueber(q,6,1,.35f,1.05f,.40f*ss(.86f,.98f,g)*k);ueber(q,2,5,.3f,.9f,.30f*ss(.86f,.98f,1-g)*(g<.05f));}}
// ---- Lauerkrabbe 16x16: Oberteil liegt unter Busch oder Stein ----
enum{K_PA=1,K_BE,K_AUG,K_SP};
static const St LK={{5,5,0,0,1,1,0},{3,4,.0f,.62f,.60f,1.06f,.8f},{3,4,.10f,.9f,.6f,1.05f,.5f},{1,1,0,0,.8f,1,.4f},{1,4,.35f,0,.8f,1,.2f}};
static Tr lauer(V p,int f){TR;V s=p;s.x=fabsf(p.x);float ho=f?.9f:0,di=f?0:.35f*(p.x<0?1:-1);
  float r=smin(eb(p,{0,-2.0f+ho,0},5.2f,3.1f,3.6f),eb(p,{0,-3.6f+ho,1.6f},3.3f,2.4f,2.8f),.8f);u(t,r,K_PA);u(t,smin(kegel(p,{0,1.0f+ho,1.0f},{0,2.6f+ho,.6f},1.5f,1.0f),r+.2f,.4f),K_PA);
  u(t,eb(s,{2.1f,-3.2f+ho,4.0f},1.35f,1.5f,.9f),K_AUG);
  u(t,kette(s,{V{4.4f,-1.4f+ho,.4f},V{6.1f,1.2f+di,.8f},V{6.45f,-2.2f+di,1.4f}},1.05f,.75f),K_BE);u(t,smin(kegel(s,{6.35f,-2.0f+di,1.4f},{6.1f,-5.0f+di,1.8f},.9f,.6f),ku(s,{6.35f,-2.2f+di,1.4f},1.0f),.3f),K_BE);u(t,kegel(s,{6.1f,-4.9f+di,1.8f},{6.0f,-6.9f+di,2.0f},.6f,.14f),K_SP);
  u(t,kette(s,{V{3.8f,.6f+ho,.4f},V{4.6f,2.5f+ho*.6f-di,.6f},V{5.6f,.6f-di,1.4f}},.85f,.5f),K_BE);
  // Mundscheren
  u(t,smin(kegel(s,{2.6f,-4.8f+ho,3.0f},{1.5f,-6.0f+ho,3.6f},.85f,.65f),kegel(s,{1.5f,-6.0f+ho,3.6f},{.5f,-6.6f+ho,3.7f},.55f,.15f),.3f),K_BE);return t;}
// ---- Tektit 32x16 ----
enum{E_LE=1,E_AUGE,E_BE,E_SP,E_GE};
static const St TE={{5,5,0,0,1,1,0},{7,6,.0f,.34f,.62f,1.10f,1.0f},{1,1,0,0,.82f,1.02f,.7f},{3,4,.10f,1,.65f,1.05f,.4f},{1,4,.3f,0,.8f,1,.2f},{7,5,.3f,0,.6f,.95f,.3f}};
static Tr tektit(V p,int f){TR;V s=p;s.x=fabsf(p.x);float ky=f==0?.5f:f==1?0:.8f; // 0 stehend, 1 tief, 2 Sprung
  float r=smin(eb(p,{0,1.4f+ky,0},5.9f,4.3f,4.4f),eb(s,{4.6f,2.0f+ky,.2f},2.6f,2.0f,2.4f),1.0f);r=smin(r,eb(p,{0,4.6f+ky,0},3.0f,2.0f,2.4f),1.2f);for(int i=0;i<2;i++)r=smin(r,kegel(s,{1.4f+i*2.0f,4.8f-i*.9f+ky,.4f},{1.9f+i*2.6f,6.2f-i*1.1f+ky,.0f},.9f,.2f),.35f);u(t,r,E_LE);
  float g=smin(eb(p,{0,-2.0f+ky,1.4f},4.6f,3.3f,3.6f),r+.3f,.4f);u(t,g,E_LE);
  u(t,eb(p,{0,-2.1f+ky,3.0f},3.3f,2.7f,2.6f),E_AUGE);
  float lid=std::max(eb(p,{0,-1.9f+ky,2.9f},3.75f,3.1f,3.0f),-(p.y-ky-.05f+.0f*s.x)-.10f*s.x*s.x*.8f);u(t,lid,E_LE);
  auto Q=[](float x,float y,float z){return V{16-x,8-y,z};};
  auto bein=[&](V a,V k,V k2,V e,float r0){float d=smin(kegel(s,a,k,r0*.95f,r0*.9f),kegel(s,k,k2,r0*1.05f,r0*.9f),.4f);d=smin(d,kegel(s,k2,e,r0*.9f,r0*.55f),.4f);u(t,d,E_BE);u(t,ku(s,k,r0*1.12f),E_BE);};
  if(f==0){bein({5.2f,1.0f,-.6f},Q(5.2f,3.3f,.4f),Q(3.9f,8.4f,1.0f),Q(3.1f,12.6f,1.6f),1.35f);u(t,smin(kegel(s,Q(3.2f,12.4f,1.6f),Q(2.0f,14.1f,2.0f),.8f,.5f),kegel(s,Q(2.0f,14.1f,2.0f),Q(.8f,14.6f,2.2f),.5f,.12f),.2f),E_SP);u(t,smin(kegel(s,Q(8.6f,8.6f,.4f),Q(7.0f,10.4f,1.0f),.95f,.75f),kegel(s,Q(7.0f,10.4f,1.0f),Q(7.6f,13.0f,1.4f),.75f,.2f),.3f),E_GE);}
  if(f==1){bein({4.6f,2.6f,-.6f},Q(7.0f,2.2f,-.2f),Q(4.6f,7.0f,.8f),Q(5.0f,11.8f,1.6f),1.35f);u(t,smin(kegel(s,Q(4.9f,11.6f,1.6f),Q(3.4f,14.0f,2.0f),.85f,.5f),kegel(s,Q(3.4f,14.0f,2.0f),Q(1.2f,14.6f,2.2f),.5f,.12f),.2f),E_SP);u(t,smin(kegel(s,Q(8.8f,9.0f,.4f),Q(7.4f,11.2f,1.0f),.95f,.75f),kegel(s,Q(7.4f,11.2f,1.0f),Q(8.2f,13.6f,1.4f),.75f,.2f),.3f),E_GE);}
  if(f==2){bein({5.0f,1.8f,-.6f},Q(7.0f,3.4f,.2f),Q(5.8f,8.2f,.8f),Q(8.2f,12.2f,1.4f),1.35f);u(t,kegel(s,Q(8.1f,12.0f,1.4f),Q(9.4f,15.0f,1.8f),.75f,.12f),E_SP);u(t,smin(kegel(s,Q(9.2f,9.2f,.0f),Q(6.6f,10.4f,.3f),.95f,.75f),kegel(s,Q(6.6f,10.4f,.3f),Q(5.8f,12.8f,.5f),.75f,.2f),.3f),E_GE);}
  return t;}
// ---- Stal: huepfender Schaedel ----
static Tr stal(V p){TR;V s=p;s.x=fabsf(p.x);float r=smin(eb(p,{0,1.5f,0},6.7f,5.6f,5.8f),eb(p,{0,-3.2f,1.2f},4.3f,3.3f,3.8f),1.4f);r=smin(r,eb(s,{4.4f,-2.0f,2.4f},2.0f,1.4f,1.7f),.8f);r=smin(r,smin(kegel(s,{1.0f,1.1f,5.3f},{4.3f,1.5f,4.0f},.75f,.7f),r+.5f,.3f),.5f);
  float au=eb(s,{2.75f,-.9f,5.4f},1.75f,1.6f,2.2f),na=kegel(s,{.2f,-1.7f,6.2f},{.75f,-3.2f,5.6f},.5f,.75f);float o=std::max(r,-std::min(au,na));u(t,o,1);if(o>r-.02f){}if(-std::min(au,na)>r-.02f)t.m=t.d==o?2:t.m;
  u(t,eb(s,{2.65f,-1.0f,4.2f},.62f,.62f,.5f),4);
  for(int i=0;i<3;i++)u(t,kasten(s-V{.62f+i*1.22f,-5.0f+.12f*i*i,4.3f-i*.55f},{.55f,.95f,.5f},.28f),3);for(int i=0;i<3;i++)u(t,kasten(s-V{.60f+i*1.05f,-6.5f+.25f*i*i,3.6f-i*.5f},{.46f,.55f,.4f},.2f),3);return t;}
// ---- Steintafel 32x32 (24 breit) und Fratze ----
static Tr tafel(V p){TR;V s=p;s.x=fabsf(p.x);V c=p-V{0,.4f,0};
  float pl=kasten(p-V{0,-2.6f,0},{10.6f,11.2f,2.2f},.7f);float in=kasten(p-V{0,-3.0f,2.4f},{8.6f,9.3f,1.0f},.3f);pl=std::max(pl,-in);u(t,pl,1);
  // Dachstein
  float da=smin(kasten(p-V{0,9.4f,1.2f},{11.4f,4.6f,2.8f},1.5f),kasten(p-V{0,5.6f,1.8f},{11.0f,.9f,2.6f},.5f),.4f);da+=.10f*flecken(s,1.1f);u(t,da,2);(void)c;
  // Sockelstufen
  u(t,kasten(p-V{0,-13.6f,1.0f},{12.4f,1.5f,2.8f},.5f),1);
  // Rautenzeichen mit Fluegeln
  V m=p-V{0,-.6f+1.0f,2.0f};float ra=std::max((fabsf(m.x)+fabsf(m.y))*.7071f-1.5f,fabsf(m.z)-.9f)-.2f;u(t,ra,3);u(t,smin(kegel(s,{2.2f,.7f,1.9f},{5.2f,1.5f,1.7f},.75f,.25f),kegel(s,{2.0f,-.2f,1.9f},{4.4f,.0f,1.7f},.55f,.2f),.2f),3);u(t,kegel(p,{0,-1.8f,1.9f},{0,-3.8f,1.7f},.65f,.2f),3);return t;}
static Tr fratze(V p){TR;V s=p;s.x=fabsf(p.x);
  float ok=std::max(std::max(s.x,fabsf(p.y))-15.2f,(s.x+fabsf(p.y))*.7071f-15.6f);float pl=std::max(ok,fabsf(p.z)-1.6f)*.9f-.2f;u(t,pl,1);
  float ra=std::max(std::max(ok,-(ok+1.7f)),fabsf(p.z)-2.6f)*.9f-.15f;u(t,ra,2);
  // Gesicht: Stirnkegel, Wangen, Schnauze
  float g=smin(eb(p,{0,6.6f,1.6f},4.6f,7.0f,3.4f),eb(p,{0,-2.0f,1.6f},6.2f,6.0f,4.4f),2.f);g=smin(g,eb(s,{10.0f,-6.6f,1.4f},4.2f,4.2f,2.4f),2.f);g=smin(g,smin(kegel(p,{-5.5f,-9.6f,2.6f},{5.5f,-9.6f,2.6f},3.4f,3.4f),kegel(p,{-3.5f,-7.4f,3.4f},{3.5f,-7.4f,3.4f},2.2f,2.2f),1.f),1.2f);g=std::max(g,ok+1.9f);u(t,g,3);
  // Hoernerspiralen
  V h=s-V{9.0f,7.4f,2.0f};float R=sqrtf(h.x*h.x+h.y*h.y),a=atan2f(h.y,h.x);(void)a;u(t,sqrtf(powf(R-3.1f,2)+h.z*h.z)-1.25f,3);u(t,eb(h,{0,0,0},1.5f,1.5f,1.3f),2);u(t,kegel(s,{6.4f,9.4f,2.0f},{4.0f,12.6f,1.6f},1.5f,.8f),3);
  // Augen
  V e=rz(s-V{8.0f,-2.9f,3.4f},-.55f);u(t,sqrtf(powf(len(V{e.x*.85f,e.y*1.15f,0})-3.0f,2)+e.z*e.z)-.95f,2);u(t,eb(e,{0,0,-.6f},2.7f,1.95f,1.7f),4);u(t,kegel(s,{3.6f,-1.8f,4.8f},{10.4f,1.7f,4.2f},1.1f,.9f),3);
  u(t,sqrtf(powf(len(V{p.x,p.y-.1f,0})-1.9f,2)+powf(p.z-5.4f,2))-.75f,2);u(t,eb(p,{0,.1f,5.2f},1.35f,1.35f,1.1f),4);
  float mu=eb(p,{0,-11.4f,5.4f},4.2f,1.7f,2.4f);if(-mu>t.d){t.d=-mu;t.m=5;}
  u(t,sqrtf(powf((len(V{p.x*.42f,p.y+11.4f,0})-1.95f)*1.1f,2)+powf(p.z-5.2f,2)*.6f)-.55f,2);for(int i=0;i<2;i++)u(t,kegel(s,{1.0f+i*1.7f,-10.1f-.1f*i,5.2f},{1.0f+i*1.6f,-11.4f-.1f*i,5.4f},.55f,.12f),6);
  return t;}
static void moos(Probe&q,V p,float k){V s{fabsf(p.x),p.y,p.z};float f=flecken(s,1.5f),r=fabsf(sinf(s.x*.55f+1.9f*sinf(s.y*.45f+.6f)+s.y*.30f));ueber(q,2,7,.3f,mixf(.7f,1,k),.22f*ss(.2f,.8f,f));ueber(q,2,5,.6f,.8f,.55f*ss(.05f,.015f,r));float g=fabsf(sinf(s.x*31.f+floorf(s.y*2.6f)*3.1f)*sinf(s.y*27.f+floorf(s.x*2.6f)*2.3f));ueber(q,6,1,.12f,1.03f,.35f*ss(.88f,.98f,g)*k);}
static void bauen(){
  neu(R_SAND,SA,"GE",48,16,geldman,[](Probe&q,V p,V n,float k,float){sad(q,p,n,k,0,2.5f);});
  neu(R_SAND,SA,"GZ",32,16,zerfall,[](Probe&q,V p,V n,float k,float){sad(q,p,n,k,0,1.9f);},true);
  neu(R_SAND,SA,"GA",8,8,[](V p){TR;V s=p;s.x=fabsf(p.x);float h=eb(p,{0,-1.2f,-1.0f},2.3f,3.6f,2.0f)+.08f*sinf(p.x*3+p.y*4);h=std::max(h,-2.9f-p.y);u(t,h*.9f,SAND);u(t,kegel(s,{2.9f,.35f,1.4f},{.4f,-.75f,1.9f},.55f,.5f),BRAUE);u(t,eb(s,{1.95f,-1.45f,1.0f},1.45f,1.15f,.8f),AUG);return t;},
    [](Probe&q,V p,V n,float k,float){if(q.m==AUG)for(int s=-1;s<=1;s+=2)auge(q,p,{s*1.95f,-1.45f,1.4f,1.05f,5,-s*.4f,-.1f,.42f,.42f});},true);
  for(int f=0;f<2;f++)neu(R_GRUEN,LK,f?"LK1":"LK0",16,16,[=](V p){return lauer(p,f);},[=](Probe&q,V p,V n,float k,float){float ho=f?.9f:0;if(q.m==K_AUG)for(int s=-1;s<=1;s+=2)auge(q,p,{s*2.1f,-3.2f+ho,1.25f,1.4f,5,-s*.25f,-.25f,.45f,.5f});if(q.m==K_BE)ueber(q,3,5,.1f,.85f,.45f*ss(.55f,.95f,sinf(p.y*3.6f+fabsf(p.x))));if(q.m==K_PA)ueber(q,3,5,.3f,.8f,.55f*ss(.24f,.1f,fabsf(fabsf(p.x)-1.6f-.3f*p.y))*(p.y>-1.6f));},f==1);
  for(int f=0;f<3;f++)neu(R_ROT,TE,(std::string("TE")+"012"[f]).c_str(),32,16,[=](V p){return tektit(p,f);},[=](Probe&q,V p,V n,float k,float){float ky=f==0?.5f:f==1?0:.8f,x=p.x,y=p.y-ky;
      if(q.m==E_AUGE){float Y=y+2.35f;ueber(q,7,5,.35f,.9f,ei(x,Y,0,0,1.85f,1.75f));ueber(q,7,6,cl(.55f-.5f*Y,0,1),1.1f,ei(x,Y,0,-.05f,1.5f,1.4f));ueber(q,6,1,.3f,1.05f,.5f*ei(x,Y,0,-.7f,1.0f,.45f,.3f));ueber(q,5,5,0,.7f,ei(x,Y,0,0,.62f,.95f));ueber(q,1,1,0,1.05f,ei(x,Y,-.55f,.65f,.42f,.42f));
        for(int s=-1;s<=1;s+=2)ueber(q,6,7,.3f,1,.6f*ss(.13f,.04f,fabsf(Y+.3f-.25f*sinf(fabsf(x)*4)))*ss(1.95f,2.3f,fabsf(x)));}
      if(q.m==E_LE){float a=0;static const float W[][3]={{0,4.9f,.8f},{2.3f,3.7f,.62f},{4.3f,2.4f,.5f},{1.1f,2.9f,.42f}};for(auto&w:W)a=std::max(a,ei(fabsf(x),y,w[0],w[1],w[2],w[2]*.8f));ueber(q,6,1,.35f,mixf(.75f,1.05f,k),.95f*a);ueber(q,7,5,.3f,.85f,.5f*ss(.2f,.08f,fabsf(fabsf(x)-3.2f-.2f*y))*(y>1.2f));}
      if(q.m==E_BE)ueber(q,3,5,.1f,.85f,.42f*ss(.6f,.95f,sinf(p.y*3.4f-fabsf(p.x)*1.2f)));},true);
  static const St ST={{1,1,0,0,1,1,0},{7,6,.0f,.9f,.62f,1.12f,.0f},{1,2,.0f,.5f,.8f,1,0},{6,6,0,0,.75f,1.22f,0},{4,6,.2f,.6f,1.1f,1.5f,0}};
  neu(R_STAL,ST,"SK",16,16,stal,[](Probe&q,V p,V n,float k,float sp){if(q.m==1){ueber(q,6,6,0,1.35f,.6f*cl(sp,0,1));float x=p.x,y=p.y;float c=fabsf(x-2.2f-.55f*sinf(y*3.2f)-.25f*(y-4));ueber(q,1,2,.35f,1,.85f*ss(.22f,.08f,c)*ss(1.9f,2.6f,y)*ss(6.6f,6.0f,y));c=fabsf(y-4.4f-.5f*(x-2.6f)-.2f*sinf(x*5));ueber(q,1,2,.4f,1,.7f*ss(.18f,.07f,c)*(x>2.4f)*(x<4.2f));ueber(q,2,7,.4f,1,.4f*ss(.45f,.85f,flecken(p,1.9f)));}},false,1);
  static const St TA={{5,5,0,0,1,1,0},{2,7,.15f,.85f,.75f,1.08f,.1f},{7,6,.25f,1,.65f,1.10f,.2f},{6,1,.0f,.22f,.6f,1.06f,.4f}};
  neu(R_STEIN,TA,"TA",32,32,tafel,[](Probe&q,V p,V n,float k,float){if(q.m<3)moos(q,p,k);
    // eingemeisselte hylianische Zeilen, spiegelgleich
    if(q.m==1&&p.z<1.75f&&p.y<-2.5f&&p.y>-11.8f){float x=fabsf(p.x),y=p.y;for(int r=0;r<3;r++){float cy=-5.0f-r*2.7f,Y=y-cy;if(fabsf(Y)>1.2f)continue;for(int i=0;i<4;i++){float X=x-1.0f-i*1.95f;int g=(r*2+i*5+i*i*r)%6;float d=9;auto L=[&](float ax,float ay,float bx,float by){V a{ax,ay,0},b{bx,by,0};d=std::min(d,kegel(V{X,Y,0},a,b,.01f,.012f));};
        if(g==0){L(-.4f,-.7f,-.4f,.7f);L(-.4f,.7f,.5f,.35f);L(.35f,-.1f,.35f,-.65f);}if(g==1){L(-.5f,.7f,0,.1f);L(.5f,.7f,0,.1f);L(0,.1f,-.1f,-.7f);L(.4f,-.6f,.5f,-.6f);}if(g==2){L(.4f,.7f,-.5f,.1f);L(-.5f,.1f,.4f,-.6f);L(.45f,.05f,.5f,.05f);}if(g==3){L(-.5f,.6f,-.45f,-.4f);L(-.45f,-.4f,0,-.7f);L(0,-.7f,.45f,-.4f);L(.45f,-.4f,.5f,.6f);L(0,.6f,0,.1f);}if(g==4){L(-.5f,.6f,.5f,.6f);L(-.2f,.6f,-.4f,-.7f);L(.3f,.1f,.3f,-.7f);}if(g==5){L(0,.75f,0,-.75f);L(-.5f,.3f,.45f,.45f);L(-.45f,-.6f,0,-.3f);}
        ueber(q,6,1,.2f,1.05f,.8f*ss(.30f,.16f,d-.0f));ueber(q,5,2,.25f,.8f,ss(.21f,.11f,d));}}}},true);
  static const St FR={{5,5,0,0,1,1,0},{2,7,.0f,.6f,.6f,1.0f,.1f},{2,7,.25f,1,.65f,1.08f,.2f},{7,6,.1f,1,.62f,1.08f,.3f},{3,4,.1f,.9f,.8f,1.1f,1.3f},{5,5,0,0,.5f,.9f,0},{6,1,.1f,.5f,.8f,1.05f,.4f}};
  neu(R_STEIN,FR,"FR",32,32,fratze,[](Probe&q,V p,V n,float k,float){if(q.m<4)moos(q,p,k);if(q.m==4){float x=fabsf(p.x),y=p.y;ueber(q,5,3,.25f,.8f,std::max(ei(x,y,7.6f,-3.2f,.6f,1.2f),ei(x,y,0,.1f,.35f,.75f)));}},true);
}
HAUPT
