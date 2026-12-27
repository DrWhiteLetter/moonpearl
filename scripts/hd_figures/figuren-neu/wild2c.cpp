// Oktorok der Dunkelwelt mit Ruessel (024), Pikit mit Zunge (027)
#include "wild2.h"
enum{HAUT=A0,FLECK,KNAUF,FUSS,RUESSEL,LOCH,PANZER,FUGE,KNOSPE,ZUNGE,RACHEN,STERN,LIPPE};
static const float PAL[16][3]={{0},{255,255,255},{172,90,16},{148,49,106},{205,106,164},{41,41,41},{255,180,90},{230,123,32}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,4,.3f,0,.85f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,3,.1f,.3f,.8f,1,0},{},{},{},
 {3,4,.0f,.42f,.55f,1.10f,.4f},{7,6,.0f,.5f,.7f,1.08f,.2f},{7,6,.0f,.85f,.6f,1.08f,.7f},{2,7,.1f,1,.6f,1.1f,.3f},{4,1,.0f,.25f,.60f,1.08f,.4f},{5,3,.0f,.4f,.8f,1,0},
 {2,7,.15f,1.f,.6f,1.12f,.55f},{2,5,.4f,.2f,.6f,.9f,.1f},{3,4,.0f,.75f,.6f,1.08f,.4f},{3,4,.0f,.6f,.6f,1.08f,.5f},{5,2,.1f,.45f,.8f,1,0},{3,4,.1f,.8f,.65f,1.1f,.6f},{6,1,.0f,.3f,.65f,1.05f,.4f}};
static Tr okto(V p,float ph,bool seite){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=smin(ell(p-V{0,6.6f,0},{3.9f,4.1f,3.8f}),ell(p-V{0,4.0f,0},{4.4f,2.5f,4.1f}),1.4f);
  // sechs Fangarme mit Saugnaepfen, Spitzen orange
  for(int i=0;i<6;i++){float a=(i+.5f)*1.0472f,g=(i%2?1:-1)*ph;float sn=sinf(a),cs=cosf(a);V b{sn*2.7f,3.4f,cs*2.7f},m{sn*(5.2f)+cs*g*.5f,2.5f+.4f*g,cs*4.4f},e{sn*6.3f+cs*g*1.1f,.75f+.5f*std::max(g,0.f),cs*5.5f};
    float f=smin(kegel(p,b,m,1.6f,1.25f),kegel(p,m,e,1.25f,.85f),.5f);k=smin(k,f,.8f);u(t,len(p-e)-1.12f,FUSS);u(t,kegel(p,m+(e-m)*.55f,e,1.2f,1.12f),FUSS);}
  for(int g=-1;g<=1;g+=2){V q{3.2f,6.6f,0},e{6.7f,7.3f,0};k=smin(k,kegel(s,q,e,1.5f,.8f),.8f);u(t,kegel(s,e-V{.9f,.15f,0},e+V{.3f,.1f,0},1.1f,.75f),FUSS);}
  u(t,k,HAUT);
  // Augenstiele mit grossen Knaeufen
  {V a{2.5f,9.0f,0},e{4.7f,11.2f,0};u(t,kegel(s,a,e,1.25f,1.0f),HAUT);float kn=ell(rz(s-e-V{.2f,.5f,0},.6f),{2.05f,2.2f,2.05f});u(t,kn,KNAUF);
   if(seite)auge(t,s,e+V{.5f,.5f,1.05f},{.25f,-.05f,1},1.35f,.55f,KNAUF,.35f,.45f);
   else {V d=norm(V{.35f,1,.0f});float al=dot(s-e-V{.2f,.5f,0},d),r=len(s-e-V{.2f,.5f,0}-d*al);u(t,std::max(kn-.06f,std::max(r-1.35f,-al)),WEISS);u(t,std::max(kn-.12f,std::max(r-.7f,-al)),PUP);}}
  return t;}
static Tr ruessel(V p,float l,float w){Tr t{1e9f,0};V a{0,0,-1.5f},b{0,0,l};float k=smin(kegel(p,a,b,1.5f,1.6f),ell(p-b,{w,w*.94f,1.05f}),.7f);k=std::max(k,-kegel(p,b+V{0,0,.2f},b+V{0,0,3},w*.56f,w*.75f));u(t,k,RUESSEL);u(t,len(p-b+V{0,0,.5f})-w*.62f,LOCH);u(t,sqrtf(powf(sqrtf(p.x*p.x+p.y*p.y)-w*.72f,2)+powf(p.z-b.z-.62f,2))-.36f,RUESSEL);return t;}
static float schale(V p,V r){return ell(p,r);}
static Tr pikit(V p,float st){Tr t{1e9f,0};float hy=mixf(5.7f,4.6f,st),hx=mixf(5.9f,6.6f,st),cy=mixf(7.4f,6.1f,st);V o=p-V{0,cy,0};
  float w=atan2f(o.x,o.z);float ri=fabsf(sinf(w*3.f));float e=ell(o,{hx,hy,hx*.86f});float f=e+.42f*ss(.30f,.0f,ri)*ss(1.05f,.7f,fabsf(o.y)/hy);
  u(t,f,PANZER);u(t,e+.34f,FUGE);
  u(t,ell(p-V{0,cy+hy-.1f,-.2f},{1.35f,.65f,1.2f}),LIPPE);
  for(int i=0;i<6;i++){float a=i*1.0472f;V b{sinf(a)*3.2f,2.2f,cosf(a)*2.7f},m{sinf(a)*5.6f,1.7f,cosf(a)*4.2f},c{sinf(a)*(6.4f+st*.3f),1.1f+st*.0f+(1-st)*.9f,cosf(a)*5.0f};u(t,seil(p,b,m,c,1.5f,1.35f,.55f,.6f),KNOSPE);}
  u(t,ell(p-V{0,1.6f,0},{4.4f,1.5f,3.8f}),KNOSPE);
  V s=p;s.x=fabsf(p.x);auge(t,s,{1.65f,cy+.5f,hx*.86f-.75f},{-.05f,.1f,1},1.45f,.58f,FUGE,.22f,.5f);
  return t;}
static Tr pikitauf(V p,float w){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x); // zwei Schalen seitlich aufgeklappt, untere Lippe
  V o=rz(s-V{1.6f,3.6f,0},w);V c=o-V{3.0f-w*.0f,4.0f,0};c=rz(c,-.12f);float a=ell(c,{3.6f,5.2f,4.3f}),in=ell(c-V{-1.9f,.6f,.9f},{3.2f,4.7f,3.7f});float sc=std::max(a,-in);float ri=fabsf(sinf(atan2f(c.z,c.x)*2.2f));sc+=.30f*ss(.3f,0,ri)*(a>-.25f);u(t,sc,PANZER);if(in<.32f)u(t,std::max(sc-.03f,in-.3f),RACHEN);
  u(t,std::max(fabsf(in)-.30f,fabsf(a)-.34f),LIPPE);
  u(t,std::max(ell(p-V{0,4.4f,-1.6f},{3.4f+w*2.4f,4.2f,2.6f}),-9.f),RACHEN);
  float un=ell(p-V{0,3.1f,.9f},{4.8f,2.6f,4.4f});un=std::max(un,-ell(p-V{0,5.0f,1.4f},{3.7f,2.5f,3.5f}));u(t,un,PANZER);u(t,ell(p-V{0,3.4f,.9f},{3.7f,1.1f,3.3f}),RACHEN);
  u(t,smin(ell(p-V{0,3.7f,.8f},{1.7f,.9f,2.4f}),ell(p-V{0,3.4f,2.9f},{1.4f,.8f,1.3f}),.5f),ZUNGE);
  for(int i=-1;i<=1;i++)u(t,kegel(s,{1.1f+i*1.05f,4.05f+.2f*abs(i),4.7f-.5f*(i+1)},{1.1f+i*1.05f,5.5f+.2f*abs(i),4.8f-.5f*(i+1)},.5f,.08f),WEISS);
  u(t,seil(s,{3.0f,1.8f,1},{5.4f,1.6f,1.8f},{6.6f,1.3f,2.2f},1.4f,1.35f,.7f,.6f),KNOSPE);u(t,ell(p-V{0,1.0f,0},{4.6f,1.0f,3.9f}),KNOSPE);
  return t;}
static Tr zunge(V p,V d){Tr t{1e9f,0};d=norm(d);float al=dot(p,d);float r=len(p-d*al);u(t,r-(d.x*d.y!=0?1.15f:1.45f+.15f*cosf(al*1.5708f)),ZUNGE);return t;}
static Tr spitze(V p){Tr t{1e9f,0};float k=ell(p,{2.0f,2.0f,1.4f});for(int i=0;i<4;i++){float a=i*1.5708f+.35f;V d{sinf(a),cosf(a),0},q{cosf(a),-sinf(a),0};k=smin(k,seil(p,d*1.0f,d*2.5f,d*3.1f+q*.9f,1.2f,.8f,.12f,.3f),.4f);}u(t,k,STERN);return t;}
int main(int c,char**v){Bau B;B.F.pal=PAL;B.F.st=ST;
  B.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==HAUT){ // Sternzeichnung auf Bauch und Ruecken, helle Tupfen
      float r=len(V{p.x,p.y-5.6f,0}),a=atan2f(p.x,p.y-5.6f);float st=r-(1.15f+.95f*cosf(a*5));float al=ss(.22f,-.10f,st)*(p.y>2.6f)*(fabsf(p.z)>1.5f);ueber(q,7,6,.65f*k,mixf(.65f,1.1f,k),al);ueber(q,2,5,.2f,.85f,.8f*ss(.30f,.12f,fabsf(st-.1f))*(p.y>2.6f)*(fabsf(p.z)>1.5f)*(1-al));
      float f=sinf(p.x*3.1f+.6f)*sinf(p.y*2.7f+p.z*2.9f);ueber(q,4,1,.35f,1.0f,.6f*ss(.62f,.85f,f)*(r>2.6f));}
    if(q.m==PANZER){float f=sinf(p.y*4.3f+sinf(p.x*2)*.6f);ueber(q,2,7,.35f,.8f,.22f*ss(.5f,.95f,f));}
    if(q.m==ZUNGE&&g==1)ueber(q,4,1,.45f,1.0f,.5f*ss(.4f,.9f,cosf((p.x*0+p.y+p.x)*3.14159f)));};
  auto O=[&](const char*n,float y,float ph,float ox){B.bild(n,[=](V p){return okto(p,ph,y!=0);},y,ox,y?-6.2f:-6.0f,16,16,y?.88f:.94f);};
  O("O0",0,-.5f,0);O("O1",0,.9f,0);O("O2",-1.0f,-.5f,.4f);O("O3",-1.0f,.9f,.4f);
  auto R=[&](const char*n,float y,float l,float w,float ox,float oy){B.bild(n,[=](V p){return ruessel(p,l,w);},y,ox,oy,8,8,1,-KAM*.6f);};
  R("RS0",-1.25f,1.2f,2.5f,.9f,0);R("RS1",-1.25f,.2f,3.1f,-.3f,0);R("RS2",-1.25f,1.6f,2.1f,1.1f,0);R("RF0",0,1.4f,2.9f,0,.1f);R("RF1",0,1.0f,2.5f,0,.1f);R("RF2",0,1.2f,2.75f,0,.1f);
  B.bild("K0",[](V p){return pikit(p,0);},0,0,-6.4f,16,16,.98f);B.bild("K1",[](V p){return pikit(p,1);},0,0,-6.0f,16,16,.98f);
  B.bild("K2",[](V p){return pikitauf(p,-.12f);},0,0,-6.2f,32,16,.98f);B.bild("K3",[](V p){return pikitauf(p,.60f);},0,0,-6.2f,32,16,.98f);
  B.bild("Z0",[](V p){return zunge(p,{0,1,0});},0,0,0,8,8,1,-KAM,0,1);B.bild("Z1",[](V p){return zunge(p,{1,0,0});},0,0,0,8,8,1,-KAM,0,1);B.bild("Z2",[](V p){return zunge(p,{1,-1,0});},0,0,0,8,8,1,-KAM,0,1);B.bild("Z3",spitze,0,0,0,8,8,1.02f,-KAM);
  alle(B.F,v[1]);}
