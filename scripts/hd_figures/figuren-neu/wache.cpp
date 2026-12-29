// Schlosswache (Bogen 73): Helmkoepfe vorn/seitlich/hinten, Koerper vorn und hinten 24 Punkte breit (zwei Bloecke a und b, 8 versetzt), drei Schritte seitlich
#include "kern.h"
enum{W_NIX,W_HAUT,W_HELM,W_RAND,W_HORN,W_PANZER,W_PLATTE,W_KETTE,W_ROCK,W_LEDER,W_GOLD,W_ARM,W_SCHUH,W_HAND,W_NACHT};
static const float PAL[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{3,4,.55f,1,.75f,1.05f,0},{7,6,.0f,.40f,.50f,1.12f,1.f},{6,1,.10f,.75f,.62f,1.03f,1},{4,1,.35f,1,.70f,1.05f,.5f},{7,6,.0f,.35f,.48f,1.10f,.9f},{6,1,.0f,.55f,.60f,1.03f,1},{7,5,.35f,.1f,.6f,1.0f,.3f},{7,6,.25f,.75f,.5f,1.0f,0},{3,3,0,0,.42f,.95f,.4f},{3,4,.2f,.95f,.7f,1.3f,1},{3,4,.35f,1,.72f,1.05f,0},{2,3,.55f,.2f,.5f,1.0f,.5f},{1,6,.5f,.05f,.7f,1.02f,.2f},{5,5,0,0,.8f,1,0}};
static Tr kopfW(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float ge=smin(ell(p-V{0,-1.0f,.1f},{4.35f,4.6f,4.5f}),ell(p-V{0,-3.9f,1.4f},{3.0f,2.1f,3.2f}),1.0f);ge=smin(ge,ell(p-V{0,-2.7f,4.9f},{.85f,.75f,.95f}),.5f);u(t,ge,W_HAUT);
  // Helmglocke mit Gesichtsausschnitt, Wangenklappen und Nackenschutz
  float gl=ell(p-V{0,.3f,-.2f},{5.45f,5.7f,5.55f});float nk=kegel(p,{0,-1.f,-.5f},{0,-5.0f,-1.2f},5.2f,5.75f)*.9f;float aus=std::max(gl,-1.8f-p.y);float sch=std::max(std::max(nk,p.z-1.9f),-5.1f-p.y);sch=std::max(sch,-(kegel(p,{0,-1.f,-.5f},{0,-5.4f,-1.2f},4.7f,5.2f)));
  float he=smin(aus,sch,.7f);float of=std::max(std::max(fabsf(p.x)-3.75f+.16f*p.y*(p.y<0?-1:0),p.y-(.75f+.28f*s.x)),1.0f-p.z);he=std::max(he,-of);u(t,he,W_HELM);
  // Stirnband, Kamm, Nasenschutz
  float bd=p.y-(1.15f+.28f*s.x*(p.z>0)+(p.z<=0?-.9f*0:0));if(p.z<1)bd=p.y-1.9f;u(t,std::max(gl-.32f,fabsf(bd)-.42f)*.85f,W_RAND);
  u(t,std::max(gl-.62f-.25f*ss(0,4,p.y),std::max(fabsf(p.x)-.62f,1.2f-p.y))*.85f,W_RAND);
  u(t,kegel(p,{0,1.6f,5.35f},{0,-1.4f,5.35f},.55f,.34f),W_RAND);
  u(t,std::max(sch-.25f,fabsf(p.y+4.9f)-.38f)*.85f,W_RAND);
  // Hoerner mit Fassung
  V h=s-V{5.0f,1.7f,-.2f};u(t,ell(h,{1.15f,1.35f,1.35f}),W_GOLD);u(t,smin(kegel(h,{.3f,.2f,0},{1.55f,1.5f,.1f},.95f,.75f),kegel(h,{1.55f,1.5f,.1f},{1.35f,4.6f,.3f},.75f,.10f),.5f),W_HORN);
  for(float y:{3.4f})for(float z:{3.2f,-3.6f})u(t,len(s-V{2.6f,y,z})-.34f,W_GOLD);
  return t;}
// Handgelenk so, dass die Faust im Bild am Griff der Waffe liegt: X,Y in Bildpunkten des Blocks (Mitte mx), Z zum Betrachter, g = Seite.
// Wo die Waffe liegt, bestimmt das Spiel (kSoldier_Draw2/3 in sprite_main.c); die Faust um den Schwertgriff malt waffena.cpp.
static V griff(int g,float yaw,float mx,float X,float Y,float Z){V T=ry(V{X-mx,(14.4f-Y+sinf(KAM)*Z)/cosf(KAM),Z},-yaw);return T-norm(T-V{g*4.4f,9.5f,0})*.95f;}
struct Pose{float yaw;V hl,hr;V fl,fr;float dreh;};
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p;V s=o;s.x=fabsf(o.x);float y=o.y;
  // Waffenrock
  float w=atan2f(o.x,o.z),R=mixf(4.7f,3.5f,cl((y-2.2f)/2.8f,0,1))+.2f*sinf(w*10)*ss(5,2.6f,y);float rs=sqrtf(o.x*o.x+o.z*o.z*1.3f);float ro=std::max(std::max((rs-R)*.75f,y-5.6f),2.0f+.25f*sinf(w*5)-y);ro=std::max(ro,-std::max((rs-R+.7f)*.75f,y-3.6f));u(t,ro,W_ROCK);u(t,std::max(ro-.18f,y-2.65f-.25f*sinf(w*5)),W_GOLD);
  float ke=std::max((rs-3.75f)*.75f,fabsf(y-5.3f)-1.0f);u(t,ke-.1f,W_KETTE);
  // Brustpanzer mit Mittelgrat, darunter Bauchplatten
  float br=ell(o-V{0,8.0f,0},{4.35f,3.2f,3.25f});br=smin(br,ell(o-V{0,7.7f,1.9f},{1.5f,2.6f,1.9f}),1.4f);br=std::max(br,5.6f-y);u(t,br,W_PANZER);
  u(t,std::max(br-.22f,fabsf(y-6.0f-.0f)-.34f),W_RAND);
  u(t,std::max(br-.2f,std::max(fabsf(fabsf(o.x)-(y-5.6f)*.62f)-.27f,o.z<0?1.f:-1.f)),W_GOLD);
  // Guertel und Schnalle, Vorderbahn
  u(t,std::max(fabsf(sqrtf(o.x*o.x+o.z*o.z*1.3f)-3.7f)-.45f,fabsf(y-5.0f)-.55f)-.08f,W_LEDER);u(t,std::max(std::max(fabsf(o.x)-.95f,fabsf(y-5.0f)-.75f),fabsf(o.z-3.45f)-.4f)-.15f,W_GOLD);
  if(o.z>0)u(t,std::max(std::max((rs-R-.25f)*.75f,fabsf(o.x)-1.15f),std::max(y-4.6f,1.55f+fabsf(o.x)*.45f-y)),W_PLATTE);
  u(t,kegel(o,{0,10.2f,0},{0,12,.2f},2.2f,2.0f),W_NACHT);
  // Arme: Schulterplatten zweilagig, Oberarm, Armschiene, Handschuh
  for(int g=-1;g<=1;g+=2){V a{g*4.4f,9.5f,0},ha=g<0?P.hl:P.hr;float al2=std::max(3.5f,len(ha-a)*.505f);V el=knick(a,ha,al2,al2,{g*1.f,-.25f,-.35f});
    float s1=ell(o-V{g*4.75f,9.7f,0},{2.35f,1.95f,2.3f});s1=std::max(s1,8.9f-y);u(t,s1,W_PLATTE);u(t,std::max(s1-.2f,y-9.3f),W_RAND);float s2=ell(o-V{g*5.05f,8.9f,0},{2.05f,1.6f,2.0f});s2=std::max(s2,8.0f-y);u(t,s2,W_PANZER);
    u(t,kegel(o,a,el,1.25f,1.2f),W_ARM);V d=norm(ha-el);float L=len(ha-el);u(t,kegel(o,el+d*(L*.05f),ha,1.25f,1.05f),W_ARM);
    float sn=kegel(o,el+d*(L*.35f),ha,1.52f,1.25f);u(t,sn,W_LEDER);float al=dot(o-el,d);for(float q:{.38f,.88f})u(t,std::max(sn-.17f,fabsf(al-L*q)-.22f),W_GOLD);
    V hc=ha+d*.95f;V q=norm(cross(d,V{0,0,1}));u(t,smin(ell(o-hc,{1.5f,1.45f,1.5f}),kegel(o,hc,hc+q*(-g*1.05f)+d*.3f+V{0,0,.3f},.55f,.45f),.3f),W_HAND);}
  // Beine und Stiefel
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;V hu{g*1.7f,3.2f,0};u(t,kegel(o,hu,f+V{0,1.6f,-.3f},1.35f,1.2f),W_KETTE);V b=ry(o-f,-g*.2f);float bo=smin(kegel(b,{0,2.2f,-.4f},{0,1,-.3f},1.55f,1.45f),ell(b-V{0,.95f,.9f},{1.55f,1.2f,2.35f}),.6f);bo=std::max(bo,-b.y);u(t,bo,W_SCHUH);u(t,std::max(bo-.18f,fabsf(b.y-2.55f)-.35f),W_GOLD);}
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){
    if(q.m==W_HAUT&&ges&&p.z>1){float x=p.x,y=p.y,L=mixf(.8f,1.05f,k);
      ueber(q,5,5,0,.9f,.62f*ss(-1.7f,.3f,y)*ss(4.2f,3.4f,fabsf(x))); // Schatten unter dem Helm
      for(int s=-1;s<=1;s+=2){float X=(x-s*2.0f)*s,Y=y+1.15f;float ob=.28f+.42f*X,a=ei(X,Y,0,0,1.25f,.98f)*ss(.06f,-.12f,Y-ob);ueber(q,1,1,0,1.0f,a);ueber(q,5,5,0,1,ei(X,Y,-.35f,-.18f,.42f,.52f)*a);ueber(q,5,5,0,1,ss(.3f,.14f,fabsf(Y-ob-.12f))*ss(1.6f,1.3f,fabsf(X)));}
      // Schnurrbart und Mund
      float bx=fabsf(x),by=y+3.75f+.16f*bx*bx*.9f;ueber(q,3,5,.45f,.8f*L,ss(.5f,.28f,fabsf(by)*(1+.25f*bx))*ss(2.5f,1.9f,bx)*ss(.02f,.16f,bx));ueber(q,5,3,.3f,.8f,ss(.2f,.09f,fabsf(y+4.75f))*ss(.95f,.7f,bx));}
    if(q.m==W_KETTE){float m=sinf(p.x*7+p.z*7)*sinf(p.y*8);ueber(q,6,6,0,mixf(.5f,1,k),.4f*ss(.2f,.8f,m));ueber(q,5,5,0,1,.35f*ss(-.2f,-.8f,m));}
    if(q.m==W_HORN)ueber(q,3,4,.3f,.8f,.35f*ss(.5f,.9f,sinf(p.y*6)));
    if(q.m==W_PLATTE&&!ges&&fabsf(p.x)<1.2f&&p.y<4.6f)ueber(q,7,5,.2f,.9f,std::max(ei(p.x,p.y,0,3.3f,.5f,.7f),ei(p.x,p.y,0,3.4f,.85f,.24f)));};
  auto K=[&](const char*n,float yaw,float ox){F.teile.push_back({n,[=](V p){Tr t=kopfW(ry(p*(1/.93f),-yaw));t.d*=.93f;return t;},[=](V p){return ry(p*(1/.93f),-yaw);},ox,-.35f,1});};
  auto B=[&](std::string n,Pose P,float ox){F.teile.push_back({n,[=](V p){return leib(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},ox,-6.4f,0});};
  auto W=[&](std::string n,Pose P){B(n+"a",P,4);B(n+"b",P,-4);};
  const float H=3.1416f,Q=-1.1f;K("K0",0,0);K("K1",Q,.2f);K("K2",H,0);
  V f0{-1.9f,0,.2f},f1{1.9f,0,.2f};
  W("V0",{0,griff(-1,0,12,4.4f,11.1f,2),griff(1,0,12,19.6f,11.1f,2),{-1.9f,.1f,1.5f},{1.9f,.5f,-1.0f}});W("V1",{0,griff(-1,0,12,4.1f,10.3f,2),griff(1,0,12,19.7f,10.3f,2),f0,f1});W("V2",{0,griff(-1,0,12,3.6f,14.0f,2),griff(1,0,12,19.4f,10.6f,2),{-1.9f,.6f,-1.2f},f1});
  auto G=[&](int g,float X,float Y){return griff(g,H,12,X,Y,-2.5f);};
  W("H0",{H,G(-1,19.4f,5.2f),G(1,4.6f,5.2f),f0,f1});W("H1",{H,G(-1,19.5f,4.2f),G(1,4.5f,4.2f),{-1.9f,.5f,-1.2f},{1.9f,.1f,1.3f}});W("H2",{H,G(-1,19.5f,4.2f),G(1,4.5f,-1.2f),f0,f1});
  auto L=[&](float X,float Y){return griff(-1,Q,8,X,Y,-1.5f);};auto R=[&](float X,float Y){return griff(1,Q,8,X,Y,3.0f);};
  B("S0",{Q,L(1.7f,7.4f),R(4.7f,11.5f),{-1.5f,.1f,.3f},{1.5f,.1f,.3f}},0);B("S1",{Q,L(1.7f,6.6f),R(4.7f,10.5f),{-1.5f,.6f,-2.2f},{1.5f,.1f,2.0f}},0);B("S2",{Q,L(1.8f,7.6f),R(1.8f,9.9f),{-1.5f,.1f,2.0f},{1.5f,.6f,-2.2f}},0);alle(F,v[1]);}
