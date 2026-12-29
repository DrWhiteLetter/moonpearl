// Bogen 013: Schweinewache der Dunkelwelt. Aufteilung wie Bogen 073 (Rumpf vorn/hinten 24 Punkte breit), dazu Dreizack und Knochenkeule
#include "wachen2_g.h"
static float fell(V p,float a){return a*(sinf(p.x*3.1f+p.y*1.3f)*sinf(p.y*2.3f+p.z*2.9f));}
static Tr kopfP(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-1.7f,-.2f},{5.0f,4.5f,4.7f});sk=smin(sk,ell(s-V{2.9f,-3.4f,1.6f},{2.4f,2.1f,2.7f}),1.0f); // Schaedel, Backen
  sk=smin(sk,ell(p-V{0,-2.7f,4.3f},{2.75f,2.0f,3.0f}),1.1f);sk=smin(sk,kegel(s,{1.0f,-.25f,4.2f},{3.7f,.75f,3.3f},.75f,.8f),.5f);
  for(float z:{4.0f,5.1f})sk+=.10f*ss(.35f,.1f,fabsf(p.z-z))*(p.y>-2.6f&&s.x<2.3f);u(t,sk+fell(p,.05f)*(p.z<2.5f),X_FELL);
  u(t,smin(ell(p-V{0,-5.0f,2.9f},{2.6f,1.25f,2.8f}),ell(p-V{0,-4.6f,1.5f},{3.3f,1.6f,2.6f}),.6f),X_BAUCH); // Unterkiefer
  float na=ell(p-V{0,-2.55f,7.1f},{2.15f,1.65f,.85f});na=std::max(na,-ell(s-V{.85f,-2.6f,8.05f},{.48f,.75f,.75f}));u(t,na,X_NASE);
  u(t,smin(kegel(s,{2.15f,-4.9f,4.4f},{2.75f,-4.0f,5.1f},.62f,.55f),kegel(s,{2.75f,-4.0f,5.1f},{2.6f,-2.3f,5.4f},.55f,.10f),.3f),X_ZAHN);
  // Ohren haengen unter dem Helm hervor
  V e=rz(s-V{4.5f,-.9f,-.4f},.62f);e=ry(e,.35f);float oh=ell(e-V{1.5f,0,0},{2.3f,1.35f,.75f});float oi=ell(e-V{1.7f,-.05f,.75f},{1.6f,.8f,.6f});u(t,std::max(oh,-oi),X_FELL);if(oi<.15f&&t.m==X_FELL&&oh<.3f)t.m=X_NASE;
  // Helm: flache Glocke, gezackter Stirnschutz, Grat, zwei kleine und zwei grosse Hoerner
  float gl=ell(p-V{0,1.1f,-.5f},{5.25f,4.75f,5.3f});float ra=p.z>0?1.05f+.50f*s.x-1.6f*ss(1.3f,0,s.x):.9f;ra=mixf(.9f,ra,ss(-1,2,p.z));float he=std::max(gl,ra-p.y);u(t,he,W_HELM);
  u(t,std::max(gl-.36f,fabsf(p.y-ra-.3f)-.42f)*.8f,W_RAND);u(t,std::max(gl-.55f,std::max(fabsf(p.x)-.55f,ra-p.y))*.85f,W_RAND);
  for(float z:{3.4f,-3.4f})u(t,len(s-V{3.0f,3.0f,z})-.36f,W_GOLD);
  u(t,ell(s-V{2.0f,4.7f,1.7f},{.85f,.6f,.85f}),W_GOLD);u(t,kegel(s,{2.0f,4.8f,1.7f},{2.45f,7.3f,1.9f},.62f,.08f),W_HORN);
  V h=s-V{4.7f,2.3f,-.3f};u(t,ell(h,{1.0f,1.6f,1.6f}),W_GOLD);float ho=smin(kegel(h,{.3f,0,0},{2.3f,.7f,.3f},1.25f,1.05f),kegel(h,{2.3f,.7f,.3f},{2.75f,4.6f,.9f},1.05f,.10f),.9f);u(t,ho,W_HORN);
  return t;}
static Tr leibP(V o,const Haltung&P){Tr t{1e9f,0};float y=o.y;V s=o;s.x=fabsf(o.x);float w=atan2f(o.x,o.z),rs=sqrtf(o.x*o.x+o.z*o.z*1.2f);
  float to=smin(ell(o-V{0,8.2f,-.1f},{4.3f,3.1f,3.3f}),ell(o-V{0,5.6f,.5f},{4.35f,3.3f,3.75f}),1.2f);to=smin(to,ell(s-V{1.7f,8.6f,1.9f},{1.9f,1.4f,1.5f}),.7f);to=smin(to,kegel(o,{0,9.5f,-.2f},{0,12.f,.1f},2.9f,2.5f),1.0f);
  float bauch=ell(o-V{0,8.4f,3.0f},{2.3f,1.7f,1.6f});u(t,to+fell(o,.06f),X_FELL);if(bauch<.05f&&t.d<.3f)t.m=X_BAUCH;
  // Lendenschurz: ausgestellt, unten in Zacken gerissen
  float R=mixf(5.0f,4.15f,cl((y-1.9f)/3.2f,0,1))+.2f*sinf(w*8)*ss(5,2.4f,y);float za=2.75f+.42f*fabsf(sinf(w*4+.8f));float ro=std::max(std::max((rs-R)*.75f,y-5.5f),za-y);ro=std::max(ro,-std::max((rs-R+.6f)*.75f,y-3.9f));u(t,ro,W_ROCK);u(t,std::max(ro-.16f,y-za-.5f),W_RAND);
  // Bauchplatte: helle Sichel wie in der Vorlage, vorn und hinten
  float pl=std::max((rs-4.75f)*.75f,fabsf(y-5.75f-.07f*o.x*o.x)-.85f);u(t,std::max(pl,s.x-4.3f),W_PLATTE);
  u(t,std::max(fabsf(rs-4.3f)-.42f,fabsf(y-4.5f)-.5f)-.08f,W_LEDER);u(t,ell(o-V{0,4.4f,4.05f},{1.25f,1.1f,.6f}),X_ZAHN);
  // Schultergurte gekreuzt
  {float bd=fabsf(s.x-(y-5.4f)*.62f)-.55f;u(t,std::max(std::max(to-.28f,bd),std::max(5.4f-y,y-11.f)),W_PANZER);u(t,std::max(std::max(to-.36f,fabsf(bd+.55f)-.13f),std::max(5.4f-y,y-11.f)),W_RAND);}
  // Ringelschwanz
  for(int i=0;i<7;i++){float a=i*.95f,b=a+.95f;V A{.75f*sinf(a),4.0f+.75f*cosf(a)+.07f*i,-4.7f-.12f*i},B{.75f*sinf(b),4.0f+.75f*cosf(b)+.07f*(i+1),-4.7f-.12f*(i+1)};u(t,kegel(o,A,B,.38f-.03f*i,.35f-.03f*i),X_NASE);}
  for(int g=-1;g<=1;g+=2){const Arm&A=g<0?P.l:P.r;V a{g*4.7f,9.2f,0},ha=A.h;V pol=len(A.pol)>0?A.pol:V{g*1.f,-.15f,-.3f};float al2=std::max(3.4f,len(ha-a)*.505f);V el=knick(a,ha,al2,al2,pol);
    float m=smin(ell(o-a,{2.3f,2.25f,2.2f}),kegel(o,a,el,1.85f,1.45f),.8f);V d=norm(ha-el);float L=len(ha-el);m=smin(m,kegel(o,el,el+d*(L*.4f),1.5f,1.75f),.5f);m=smin(m,kegel(o,el+d*(L*.4f),ha,1.75f,1.25f),.4f);u(t,m+fell(o,.05f),X_FELL);
    float al=dot(o-el,d);u(t,std::max(kegel(o,el,ha,1.98f,1.52f),std::max(L*.52f-al,al-L*.98f)),W_RAND);u(t,std::max(kegel(o,el,ha,2.12f,1.66f),fabsf(al-L*.75f)-.2f),W_PANZER);
    V hc=ha+d*.95f;V q=norm(cross(d,V{0,0,1}));float f=ell(o-hc,{1.5f,1.5f,1.5f});for(int i=-1;i<=1;i++)f=smin(f,ell(o-hc-d*.75f-q*(i*.85f)-V{0,0,.55f},{.62f,.62f,.62f}),.2f);u(t,f,X_BAUCH);}
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;V hu{g*1.9f,3.6f,0};u(t,smin(kegel(o,hu,f+V{0,1.8f,-.4f},1.9f,1.35f),ell(o-f-V{0,1.5f,.1f},{1.6f,1.2f,1.8f}),.5f)+fell(o,.05f),X_FELL);V b=ry(o-f,-g*.2f);
    float hf=ell(V{b.x,b.y-.75f,b.z-.85f},{1.7f,1.05f,2.1f});hf=std::max(std::max(hf,-b.y),-(std::max(fabsf(b.x)-.16f,1.5f-b.z)));u(t,hf,X_HUF);}
  return t;}
// Handgelenk so, dass die Faust im Bild am Waffenende liegt (wie griff() in wache.cpp)
static V griffP(int g,float yaw,float mx,float X,float Y,float Z){V T=ry(V{X-mx,(14.4f-Y+sinf(KAM)*Z)/cosf(KAM),Z},-yaw);return T-norm(T-V{g*4.7f,9.2f,0})*.95f;}
// Waffen in der Bildebene; Griff unten, reicht bis zum Kachelrand
static Tr zack(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float z=smin(kegel(p,{0,-1.2f,0},{0,5.6f,0},.62f,.50f),kegel(p,{0,5.6f,0},{0,7.2f,0},.62f,.05f),.15f);float a=smin(kegel(s,{0,-.6f,0},{2.35f,1.2f,0},.6f,.6f),kegel(s,{2.35f,1.2f,0},{2.45f,5.0f,0},.55f,.46f),.4f);a=smin(a,kegel(s,{2.45f,4.7f,0},{2.35f,6.7f,0},.62f,.05f),.15f);u(t,std::min(z,a),X_STAHL);
  u(t,ell(p-V{0,-1.0f,0},{1.05f,.85f,1.0f}),W_PLATTE);u(t,kegel(p,{0,-1,0},{0,-6.8f,0},.6f,.6f),X_STIEL);for(float y:{-2.4f,-3.4f})u(t,ring(V{p.x,p.z,p.y-y},.52f,.28f),W_PLATTE);
  u(t,kiste(p-V{0,-6.5f,0},{1.25f,1.15f,1.1f},.35f),W_GOLD);u(t,len(p-V{0,-6.5f,1.1f})-.5f,X_STIEL);return t;}
static Tr keule(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=smin(kegel(p,{0,-8.5f,0},{0,1.5f,0},.85f,.75f),kegel(p,{0,1.5f,0},{0,5.0f,0},.75f,1.1f),.6f);k=smin(k,ell(s-V{1.25f,5.55f,0},{1.4f,1.45f,1.3f}),.5f);k=smin(k,ell(s-V{1.15f,1.4f,0},{.95f,.8f,.9f}),.4f);u(t,k,X_ZAHN);
  for(int g=-1;g<=1;g+=2)for(float y:{1.4f,3.6f}){float l=y>2?1.0f:1.7f;u(t,kegel(p,{g*l,y,.1f},{g*(l+1.4f),y+.9f,.2f},.5f,.05f),X_STAHL);}
  for(float y:{-1.2f,-2.3f,-5.9f})u(t,ring(V{p.x+.12f*(y+2),p.z,p.y-y+.25f*p.x},.85f,.32f),W_LEDER);u(t,kegel(p,{0,-3.0f,0},{0,-5.4f,0},.93f,.93f),W_LEDER);return t;}
int main(int c,char**v){Figur F;F.pal=PAL;auto S=stoffe();S[W_HORN]={1,4,.35f,.0f,.72f,1.06f,.7f};S[X_STIEL]={2,1,.0f,.12f,.6f,1.05f,.8f};F.st=S.data();
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(ges!=2)dekoW(q,p,1,k);
    if(q.m==X_FELL||q.m==X_BAUCH){float a=sinf(p.x*5.2f+1.4f*sinf(p.y*1.3f)+p.z*4.4f)*sinf(p.y*1.9f+1.8f*sinf(p.x*2.7f+p.z*1.9f));if(ges!=2&&(ges==0||p.z<3.2f)){ueber(q,3,5,.4f,.75f,.42f*ss(.62f,.95f,a));ueber(q,4,4,0,1.0f,.35f*ss(-.5f,-.9f,a)*k);}}
    if(ges==1&&p.z>1.5f&&(q.m==X_FELL||q.m==W_HELM))for(int s=-1;s<=1;s+=2){float X=(p.x-s*2.55f)*s,Y=p.y+.95f,ob=.05f+.50f*X,a=ei(X,Y,0,0,1.65f,1.28f)*ss(.08f,-.10f,Y-ob);
      if(q.m==X_FELL){ueber(q,5,5,0,.9f,.95f*ei(X,Y,0,-.05f,1.85f,1.42f,.2f)*ss(.55f,.35f,Y-ob));ueber(q,1,1,0,1.08f,a);ueber(q,2,5,.15f,.95f,ei(X,Y,-.45f,-.32f,.50f,.55f)*a);ueber(q,5,5,0,1,ei(X,Y,-.45f,-.32f,.25f,.32f)*a);}}
    if(q.m==X_NASE&&ges==1&&p.z>5)ueber(q,5,3,.2f,.6f,ei(fabsf(p.x),p.y,.85f,-2.6f,.50f,.72f,.2f));
    if(q.m==X_BAUCH&&ges==1&&p.z>3)ueber(q,5,3,.3f,.7f,ss(.2f,.08f,fabsf(p.y+4.75f-.05f*p.x*p.x))*ss(2.4f,2.0f,fabsf(p.x)));
    if(q.m==X_ZAHN&&ges==0){ueber(q,5,5,0,1,std::max(ei(fabsf(p.x),p.y,.48f,4.55f,.32f,.34f),ss(.12f,.05f,fabsf(fabsf(p.x)-.2f))*ss(.35f,.25f,fabsf(p.y-3.75f))));}
    if(q.m==X_ZAHN&&ges==2)ueber(q,3,4,.4f,.8f,.6f*ss(.13f,.05f,fabsf(p.x-.3f-.25f*sinf(p.y*2.4f)))*ss(.5f,1.f,p.y)*ss(4.8f,4.f,p.y));
    if(q.m==W_ROCK){float m=ss(.18f,.08f,fabsf(fabsf(sinf(atan2f(p.x,p.z)*6))-.5f-(p.y-3.2f)*.8f))*ss(.7f,.5f,fabsf(p.y-3.2f));ueber(q,6,1,.3f,mixf(.7f,1.05f,k),.55f*m);}};
  kopfDazu(F,"K0",kopfP,0,0,.90f);kopfDazu(F,"K1",kopfP,QS,.6f,.90f);kopfDazu(F,"K2",kopfP,HI,0,.90f);
  auto B=[&](std::string n,Haltung P,float ox,int bw){F.teile.push_back({n,[=](V p){return leibP(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},ox,-6.4f,0,bw,16});};
  V hr{6.1f,4.2f,2.8f},f0{-2.1f,0,.2f},f1{2.1f,0,.2f};Arm R{hr};auto L=[](float X,float Y){return Arm{griffP(-1,0,12,X,Y,2.4f)};};
  B("V0",{0,L(4.8f,11.2f),R,{-2.1f,.1f,1.5f},{2.1f,.5f,-1.0f}},0,24);B("V1",{0,L(4.2f,10.3f),R,f0,f1},0,24);B("V2",{0,L(4.0f,14.2f),R,{-2.1f,.6f,-1.2f},f1},0,24);
  Arm br{{6.7f,9.6f,3.6f}};auto G=[](int g,float X,float Y){return Arm{griffP(g,HI,12,X,Y,-2.5f)};};
  B("H0",{HI,G(-1,19.4f,6.0f),br,f0,f1},0,24);B("H1",{HI,G(-1,19.4f,5.0f),br,{-2.1f,.5f,-1.2f},{2.1f,.1f,1.3f}},0,24);B("H2",{HI,G(-1,19.4f,5.0f),G(1,4.5f,-.2f),f0,f1},0,24);
  Arm sl{{-3.6f,5.6f,4.4f}},sr[]={{griffP(1,QS,8,3.7f,12.3f,3.8f)},{griffP(1,QS,8,3.7f,11.3f,3.8f)},{griffP(1,QS,8,1.9f,10.0f,3.8f)}};
  B("S0",{QS,sl,sr[0],{-1.7f,.1f,.3f},{1.7f,.1f,.3f}},0,16);B("S1",{QS,sl,sr[1],{-1.7f,.6f,-2.2f},{1.7f,.1f,2.0f}},0,16);B("S2",{QS,{{-3.6f,5.9f,4.9f}},sr[2],{-1.7f,.1f,2.0f},{1.7f,.6f,-2.2f}},0,16);
  auto quer=[](Tr(*f)(V)){return [f](V p){return f(V{p.y,-p.x,p.z});};}; // Spitze nach links
  flach(F,"zv",zack,8,16);flach(F,"zh",quer(zack),16,8);flach(F,"kv",keule,8,16);flach(F,"kh",quer(keule),16,8);
  alle(F,v[1]);}
