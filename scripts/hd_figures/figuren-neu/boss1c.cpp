// Moldorm (048), Armos-Ritter, Pfosten der Blitzsperre und Fledermausgeist (029)
#include "boss1_kern.h"
enum{A_NIX,A_STAHL,A_PLATTE,A_HORN,A_GESICHT,A_NACHT,A_KLINGE,A_GRIFF,A_SCHILD,A_BEHANG,A_GOLD,A_HAND,A_ROCK,A_JUWEL};
static float RA[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const Stoff SA[]={{5,5,0,0,1,1,0},{7,6,.0f,.45f,.5f,1.12f,.9f},{7,6,.25f,1.f,.6f,1.08f,.9f},{6,1,.0f,.85f,.6f,1.05f,1},{7,6,.0f,.5f,.4f,.9f,.4f},{5,7,0,.18f,.6f,1.f,.3f},{4,1,.35f,1.2f,.75f,1.03f,1},{3,4,.0f,.8f,.6f,1.1f,.8f},{5,3,.45f,.95f,.6f,.95f,.4f},{7,6,.1f,.8f,.5f,1.05f,0},{3,4,.15f,1.f,.65f,1.2f,1},{3,4,.35f,1.f,.7f,1.1f,.4f},{7,5,.55f,.15f,.6f,1,0},{1,1,0,0,.8f,1.1f,1}};
static float kasten(V p,V b,float r){V q{fabsf(p.x)-b.x+r,fabsf(p.y)-b.y+r,fabsf(p.z)-b.z+r};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static Tr armos(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x); // Schirmraum, Mitte 32x32, y -16..16; Statue leicht untersetzt
  // Rumpf
  u(t,ell(p-V{0,-4.5f,-1},{9.0f,6.8f,5}),A_STAHL);float br=smin(ell(s-V{3.6f,-2.6f,2.6f},{4.6f,3.9f,3}),ell(p-V{0,-6.5f,2.4f},{4.6f,3.6f,2.6f}),1);u(t,br,A_PLATTE);
  u(t,std::max(ell(p-V{0,-9.9f,-.5f},{8.6f,3.2f,4.8f}),p.y+9.4f),A_ROCK);
  for(int i=-2;i<=2;i++){V q=rz(p-V{i*3.3f,-11.2f,3.6f-.25f*i*i},-i*.06f);u(t,kasten(q,{1.55f,2.5f,.7f},.6f),A_PLATTE);u(t,kasten(q-V{0,-2.1f,.25f},{1.55f,.38f,.7f},.3f),A_GOLD);}
  u(t,kasten(p-V{0,-9.0f,3.4f},{7.2f,.9f,1.5f},.6f),A_GOLD);
  // Stiefel
  for(int g=-1;g<=1;g+=2){u(t,smin(kegel(p,{g*3.6f,-11,0},{g*4.0f,-13,.6f},2.3f,2.1f),ell(p-V{g*4.4f,-13.6f,2.4f},{3.1f,1.75f,2.9f}),.8f),A_STAHL);u(t,ell(p-V{g*4.7f,-13.9f,4.2f},{2.0f,1.2f,1.6f}),A_PLATTE);}
  // Schultern
  for(int g=-1;g<=1;g+=2){V q=p-V{g*8.6f,.2f,.6f};float sc=ell(q,{4.0f,3.3f,3.8f});u(t,std::max(sc,-q.y-1.2f),A_PLATTE);u(t,std::max(sc-.3f,fabsf(q.y+.9f)-.45f),A_GOLD);u(t,ell(q-V{g*.4f,-2.0f,-.2f},{3.3f,2.5f,3.2f}),A_STAHL);}
  // Kopf: Helmglocke mit Kinnschutz, dunkler Sehspalt
  float gl=ell(p-V{0,5.6f,2},{6.7f,7.4f,6});gl=smin(gl,ell(s-V{2.6f,.9f,4.6f},{3.2f,3.4f,3.2f}),1.6f);
  float spalt=std::max(fabsf(p.y-(3.9f+.42f*s.x))-1.55f,std::max(s.x-5.2f,4.5f-p.z));float mund=std::max(std::max(s.x-.6f,p.y-2.2f),std::max(-2.4f-p.y,4.5f-p.z));
  u(t,std::max(gl,-std::min(spalt,mund)),A_STAHL);u(t,gl+1.1f,A_NACHT);
  float bw=p.y-(5.7f+.42f*s.x);u(t,std::max(gl-.55f,std::max(fabsf(bw)-.62f,2.f-p.z)),A_PLATTE);
  u(t,std::max(gl-.6f,std::max(s.x-1.0f,5.7f-p.y))*.9f,A_PLATTE);u(t,kegel(p,{0,5.6f,8.6f},{0,1.9f,9.1f},1.0f,.62f),A_PLATTE);
  for(float y:{.9f,-.6f})u(t,std::max(gl-.25f,kasten(s-V{3.1f,y,7},{1.1f,.28f,3},.2f)),A_NACHT);
  u(t,ell(p-V{0,9.6f,7.0f},{2.3f,2.5f,1.4f}),A_GOLD);u(t,ell(p-V{0,9.6f,7.8f},{1.6f,1.8f,1.4f}),A_JUWEL);
  // Hoerner
  float h=smin(kegel(s,{6.0f,7.4f,1.5f},{9.3f,8.0f,1.8f},2.2f,1.9f),kegel(s,{9.3f,8.0f,1.8f},{10.8f,11.2f,2},1.9f,1.25f),.8f);h=smin(h,kegel(s,{10.8f,11.2f,2},{9.9f,15.0f,2.4f},1.25f,.2f),.7f);h+=.09f*sinf((s.x+s.y)*3.2f);u(t,h*.9f,A_HORN);
  u(t,ell(s-V{6.1f,7.3f,1.6f},{1.4f,2.7f,2.7f}),A_GOLD);
  // Schwertarm links, Klinge nach oben
  u(t,kegel(p,{-9.2f,-2.2f,2.0f},{-11.0f,-6.6f,5},2.1f,1.9f),A_STAHL);
  {V q=p-V{-10.9f,-2.6f,7};float k=std::max(kasten(p-V{-10.9f,3.2f,7},{1.95f,7.0f,.9f},.3f),(fabsf(q.x)+(p.y-9.8f)*1.05f)*.69f-0.2f);k=std::max(k,(fabsf(q.x)*.45f+fabsf(q.z)-1.05f)*.9f);u(t,k,A_KLINGE);
   u(t,smin(kasten(p-V{-10.9f,-4.0f,7},{3.6f,.75f,1.1f},.5f),ell(s-V{14.1f,-3.4f,7},{.95f,1.0f,1.0f})+(p.x>0?99:0),.5f),A_GOLD);u(t,kegel(p,{-10.9f,-4,7},{-10.9f,-9,7},.75f,.75f),A_GRIFF);u(t,len(p-V{-10.9f,-9.6f,7})-1.2f,A_GOLD);
   u(t,ell(p-V{-10.9f,-6.6f,7.2f},{2.1f,1.75f,1.9f}),A_HAND);for(float x:{-1.3f,0.f,1.3f})u(t,ell(p-V{-10.9f+x,-6.5f,8.7f},{.68f,1.35f,.7f}),A_HAND);}
  // Schild rechts
  u(t,kegel(p,{9.2f,-2.2f,2.0f},{10.0f,-5.6f,5},2.1f,1.9f),A_STAHL);
  {V q=p-V{8.6f,-7.0f,8};float w=5.9f-.030f*powf(std::max(0.f,-q.y),2.f)*1.3f;float f=std::max(fabsf(q.x)-w,fabsf(q.y)-7.4f);f=smin(f,f,.1f);float ru=len(V{std::max(fabsf(q.x)-w+2,0.f),std::max(fabsf(q.y)-5.4f,0.f),0})-2;float zz=q.z+.045f*q.x*q.x;
   u(t,std::max(ru,fabsf(zz)-.7f)*.8f,A_SCHILD);u(t,std::max(fabsf(ru+.65f)-.65f,fabsf(zz-.3f)-.95f)*.8f,A_GOLD);
   V z=q;z.x=fabsf(q.x);float zi=1e9f;zi=std::min(zi,std::max(fabsf(q.x)-.38f,fabsf(q.y)-5.2f));zi=std::min(zi,ell(V{q.x,q.y+.2f,0},{1.5f,1.7f,9}));
   auto lin=[&](V a,V b,float r){V pa=V{z.x,z.y,0}-a,ba=b-a;float h=cl(dot(pa,ba)/dot(ba,ba),0,1);zi=std::min(zi,len(pa-ba*h)-r);};lin({0,1.4f,0},{2.8f,1.6f,0},.38f);lin({2.8f,1.6f,0},{3.3f,3.9f,0},.38f);lin({3.3f,3.9f,0},{2.1f,4.6f,0},.3f);lin({0,-1.6f,0},{2.6f,-2.0f,0},.38f);lin({2.6f,-2.0f,0},{2.7f,-4.3f,0},.38f);lin({2.7f,-4.3f,0},{1.4f,-4.4f,0},.3f);
   u(t,std::max(zi,fabsf(zz-.5f)-.6f)*.8f,A_GOLD);}
  return t;}
// ---- Pfosten 8x16, Kugel gelb oder rot
static Tr pfosten(V p,int rot){Tr t{1e9f,0};
  u(t,ell(p-V{0,-6.0f,0},{3.35f,1.55f,3}),1);u(t,ell(p-V{0,-4.7f,0},{2.5f,1.3f,2.3f}),2);u(t,kegel(p,{0,-4.5f,0},{0,1.0f,0},1.05f,.8f),1);
  for(float y:{-2.4f,-.5f})u(t,ell(p-V{0,y,0},{1.5f,.5f,1.5f}),2);for(int g=-1;g<=1;g+=2)u(t,smin(kegel(p,{0,.3f,.6f},{g*2.0f,1.0f,.8f},.6f,.6f),kegel(p,{g*2.0f,1.0f,.8f},{g*2.6f,3.0f,1.2f},.6f,.2f),.4f),2);
  u(t,len(p-V{0,4.3f,.4f})-2.95f,rot?4:3);return t;}
// ---- Fledermausgeist 16x16
static Tr geist(V p,int zu){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float ko=smin(ell(p-V{0,1.2f,0},{3.3f,3.0f,3}),ell(p-V{0,-2.0f,.2f},{3.6f,3.5f,3}),1.2f);u(t,ko,2);u(t,ell(p-V{0,-2.6f,1.8f},{2.5f,2.3f,1.8f}),3);
  u(t,kegel(s,{2.0f,2.8f,0},{3.2f,4.6f,0},1.0f,.2f),2);
  float f=smin(kegel(s,{1.0f,3.6f,1},{2.4f,5.7f,1},.42f,.4f),kegel(s,{2.4f,5.7f,1},{5.6f,7.0f,1},.42f,.45f),.3f);u(t,f,3);
  V q=s-V{0,0,-1.6f};float X=q.x,Y=q.y;float sp=zu?6.0f:7.2f,ob=zu?3.2f-.35f*powf(fabsf(X-4.2f),1.6f):5.2f-.34f*powf(fabsf(X-6.0f),1.55f);float bo=zu?-6.6f+.5f*fabsf(sinf((X-3.f)*2.1f)):-3.2f+.4f*X-1.3f+.9f*fabsf(sinf((X-1.f)*1.25f));
  float fl=std::max(std::max(X-sp,Y-ob),bo-Y);u(t,std::max(fl*.55f,fabsf(q.z+.05f*(X-4)*(X-4))-.5f)*.8f,1);
  for(int i=0;i<3;i++){float xx=zu?3.4f+i*1.15f:3.4f+i*1.75f;u(t,kegel(s,{zu?3.f:2.f,zu?2.4f:2.2f,-1.f},{std::min(xx,sp-.3f),zu?-5.4f:(-3.2f+.4f*xx),-1.0f},.42f,.2f),3);}
  u(t,kegel(s,{1.7f,-4.6f,1},{zu?2.0f:3.2f,-6.6f,1.4f},1.0f,.75f),2);for(float a:{-.6f,.6f})u(t,kegel(s,{zu?2.0f:3.2f,-6.6f,1.5f},{(zu?2.0f:3.2f)+a*1.6f+.3f,-7.3f,1.9f},.45f,.15f),4);
  return t;}
// ---- Moldorm
struct Borste{V a,m,b;float r;};
static std::vector<Borste> borsten(float R,int n,float l,float seed){std::vector<Borste>B;for(int k=0;k<2;k++)for(int i=0;i<n;i++){float w=6.2832f*(i+.5f*k)/n+.10f*sinf(i*3.7f+seed),L=l*(.85f+.25f*sinf(i*2.3f+k+seed)),z=k?1.6f:-.6f,q=R*(k?.95f:.985f);float dw=(i&1?1:-1)*.10f*L/R*3;V e{cosf(w),sinf(w),0},f{cosf(w+dw*.6f),sinf(w+dw*.6f),0},g{cosf(w+dw*1.6f),sinf(w+dw*1.6f),0};B.push_back({e*(q-.8f)+V{0,0,z},f*(q+L*.55f)+V{0,0,z},g*(q+L)+V{0,0,z},.62f});}return B;}
static Tr kugel(V p,float R,const std::vector<Borste>&B){Tr t{1e9f,0};float r=sqrtf(p.x*p.x+p.y*p.y);
  // Panzerkugel aus drei Ringplatten und Kappe
  float d=len(p)-R;float th=atan2f(r,p.z);for(float a:{.62f,1.08f})d+=.30f*ss(.075f,.0f,fabsf(th-a))*(R>5?1:.6f)-(th<a?.10f:0);u(t,d*.85f,1);
  if(r>R-1.6f){float b=1e9f;for(auto&x:B){if(len(p-x.m)>6.5f)continue;b=std::min(b,std::min(kegel(p,x.a,x.m,x.r,x.r*.75f),kegel(p,x.m,x.b,x.r*.75f,.12f)));}u(t,std::min(b,std::max(r-R-3.f,.4f))==b?b:std::max(.2f,std::min(b,1.f)),2);}
  return t;}
static Tr auge(V p){Tr t{1e9f,0};u(t,len(p)-4.55f,1);return t;}
static Tr rosette(V p){Tr t{1e9f,0};for(int i=0;i<4;i++){V q=rz(p,-(i*1.5708f+.38f));q=q-V{3.7f,0,0};q=rz(q,-.35f);float b=ell(q,{3.3f,2.5f,2.4f});b=smin(b,kegel(q,{1.6f,.6f,.4f},{3.9f,2.6f,.6f},1.7f,.12f),.6f);b=std::max(b,-(ell(q-V{1.6f,-2.5f,1.2f},{2.4f,1.1f,2.4f})));u(t,b,3);}u(t,len(p-V{0,0,1.8f})-1.7f,2);return t;}
int main(int c,char**v){
  {Figur F;F.pal=RA;F.st=SA;licht({-.35f,.9f,.95f});F.deko=[](Probe&q,V p,V n,int g,float k,float sp){float x=fabsf(p.x);
     if(q.m==A_NACHT){float X=x-2.7f,Y=p.y-4.75f;ueber(q,4,1,.1f,1.f,ei(X*.93f-Y*.37f*0,Y-.42f*X,0,0,1.55f,.95f));ueber(q,1,1,0,1.1f,ei(X,Y-.42f*X,-.1f,0,.85f,.6f));}
     if(q.m==A_KLINGE)ueber(q,3,4,.3f,.8f,.7f*ss(.34f,.12f,fabsf(p.x+10.9f))*ss(8,6.5f,p.y));
     if(q.m==A_STAHL||q.m==A_PLATTE){float m=sinf(p.x*2.1f+sinf(p.y*1.7f))*sinf(p.y*2.3f+sinf(p.x*1.3f)*2);ueber(q,5,7,.5f,.8f,.16f*ss(.55f,.9f,m));}
     if(q.m==A_STAHL&&p.y<-5&&p.y>-9)ueber(q,5,5,0,.8f,.3f*ss(.2f,.08f,fabsf(p.x)));
     if(q.m==A_JUWEL){ueber(q,7,6,.5f,1.f,.75f*ss(.9f,1.6f,len(V{p.x,p.y-9.6f,0})));ueber(q,1,1,0,1.1f,ei(p.x,p.y,-.4f,10.1f,.7f,.7f));}};
   F.teile.push_back({"AR",[](V p){return armos(schirm(p));},[](V p){return schirm(p);},0,0,1,32,32});alle(F,v[1]);}
  {static const float P[16][3]={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}};static const Stoff S[]={{5,5,0,0,1,1,0},{3,4,.0f,.5f,.6f,1.1f,.8f},{4,1,.0f,.6f,.7f,1.1f,.9f},{7,6,.25f,1.f,.85f,1.12f,1},{2,7,.0f,1.f,.7f,1.15f,1}};Figur F;F.pal=P;F.st=S;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m>=3){float x=p.x,y=p.y-4.3f;ueber(q,q.m==3?6:6,1,q.m==3?.7f:.0f,1.1f,.8f*ei(x,y,-.4f,.5f,1.5f,1.4f,.7f));ueber(q,1,1,0,1.1f,ei(x,y,-.9f,1.1f,.65f,.6f));}};
   for(int i=0;i<2;i++)F.teile.push_back({std::string("P")+char('0'+i),[=](V p){return pfosten(schirm(p),i);},[](V p){return schirm(p);},0,.35f,i,8,16});alle(F,v[1]);}
  {static const float P[16][3]={{0},{255,255,255},{164,197,246},{148,32,189},{213,65,246},{41,41,41},{255,172,0},{238,106,32}};static const Stoff S[]={{5,5,0,0,1,1,0},{3,4,.0f,.35f,.45f,.95f,0},{3,4,.05f,.75f,.6f,1.1f,.4f},{4,1,.0f,.4f,.7f,1.05f,.4f},{1,2,.6f,0,.8f,1.f,.3f}};licht({0,.9f,1});Figur F;F.pal=P;F.st=S;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){float x=p.x,y=p.y;if(p.z<.6f||(q.m!=2&&q.m!=3))return;for(int s=-1;s<=1;s+=2){float X=(x-s*1.45f)*s,Y=y-1.25f;float a=ei(X,Y,0,0,1.15f,.95f)*ss(.05f,-.15f,Y-.35f-.55f*X);ueber(q,1,1,0,1,a);ueber(q,5,5,0,1,ei(X,Y,-.35f,-.15f,.38f,.5f)*a);ueber(q,5,5,0,.9f,ss(.26f,.1f,fabsf(Y-.45f-.55f*X))*ss(1.5f,1.2f,fabsf(X)));}
     float m=ei(x,y,0,-1.7f,1.75f,1.0f)*ss(.0f,-.2f,y+1.35f);ueber(q,5,5,0,.9f,m);ueber(q,7,6,.3f,1.1f,.95f*ei(x,y,0,-2.3f,.9f,.45f));for(int s=-1;s<=1;s+=2)ueber(q,1,1,0,1,ss(.36f,.2f,fabsf(x-s*1.0f)+(-1.35f-y)*.35f)*ss(-2.3f,-2.1f,y)*ss(-1.2f,-1.4f,y));};
   for(int i=0;i<2;i++)F.teile.push_back({std::string("F")+char('0'+i),[=](V p){return geist(schirm(p),i);},[](V p){return schirm(p);},0,0,i,16,16});alle(F,v[1]);}
  {static const float P[16][3]={{0},{255,255,255},{82,57,24},{205,189,24},{255,213,24},{41,41,41},{172,156,24},{131,106,24}};static const Stoff S[]={{5,5,0,0,1,1,0},{7,4,.0f,1.05f,.55f,1.02f,1},{7,4,.15f,1.f,.7f,1.05f,.4f}};licht({0,.65f,1.0f});static Figur F;F.pal=P;F.st=S;
   F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m!=1)return;float R=g/10.f,r=sqrtf(p.x*p.x+p.y*p.y),th=atan2f(r,p.z);
     ueber(q,2,7,.35f,.95f,.85f*ss(1.12f,1.5f,th));ueber(q,4,3,.3f,1.08f,.65f*ss(.75f,.2f,atan2f(sqrtf(p.x*p.x+(p.y-R*.25f)*(p.y-R*.25f)),p.z)));
     float w=atan2f(p.y,p.x);if(R>5)ueber(q,2,7,.5f,.95f,.5f*ss(.8f,.97f,sinf(w*(R>8?16:12)+(th>1.08f?1.6f:0)))*ss(.64f,.72f,th)*ss(1.5f,1.35f,th));
     ueber(q,1,1,0,1,ei(p.x,p.y,-R*.22f*0,R*.42f,R*.23f,R*.15f,.35f));ueber(q,4,1,.7f,1.05f,.9f*ei(p.x,p.y,0,R*.12f,R*.12f,R*.08f,.3f));};
   auto K=[&](const char*n,float R,int nb,float l,float ox,float oy,int b){auto B=borsten(R,nb,l,R);if(R==9.f)B.push_back({{-8.0f,3.4f,0},{-12.0f,5.4f,0},{-14.3f,8.6f,0},.62f});F.teile.push_back({n,[=](V w){return kugel(schirm(w),R,B);},[](V w){return schirm(w);},ox,oy,int(R*10),b,b});};
   K("M0",12.4f,17,2.6f,0,0,32);K("M1",9.0f,14,2.2f,0,0,32);K("M2",5.5f,10,1.9f,0,0,16);alle(F,v[1]);}
  {static const float P[16][3]={{0},{255,255,255},{148,49,24},{222,90,0},{255,172,41},{41,41,41},{238,131,106},{180,65,57}};static const Stoff S[]={{5,5,0,0,1,1,0},{7,6,.0f,1.1f,.6f,1.1f,1},{4,1,.0f,.6f,.8f,1.1f,1},{2,7,.0f,.8f,.65f,1.12f,.8f}};Figur F;F.pal=P;F.st=S;licht({0,.65f,1});
   F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(g==9){if(q.m==3){float r=sqrtf(p.x*p.x+p.y*p.y),w=atan2f(p.y,p.x);ueber(q,2,5,.3f,.8f,.5f*ss(3.4f,2.2f,r));ueber(q,6,1,.35f,1.0f,.6f*ss(5.4f,7.2f,r));ueber(q,2,5,.4f,.8f,.35f*ss(.8f,.97f,sinf(r*4.2f))*ss(6,5,r));}return;}
     static const V D[]={{0,1,0},{.66f,-.66f,0},{1,0,0},{0,-1,0}};V e=norm(D[g]+V{0,0,1.25f});float a=acosf(cl(dot(norm(p),e),-1,1));
     ueber(q,6,1,.45f,mixf(.75f,1.05f,k),.8f*ss(1.5f,.9f,a));float ad=sinf(atan2f(p.y,p.x)*9+4*sinf(a*3));ueber(q,7,2,.4f,1,.45f*ss(.86f,.98f,ad)*ss(.85f,1.1f,a));
     ueber(q,5,3,.35f,.9f,ss(.70f,.64f,a));ueber(q,3,4,cl(1.3f-a*1.6f,0,1),1.1f,ss(.62f,.56f,a));ueber(q,5,5,0,.8f,ss(.31f,.26f,a));ueber(q,1,1,0,1.1f,ei(p.x,p.y,e.x*4.5f-1.0f,e.y*4.5f+1.1f,.75f,.65f));};
   for(int i=0;i<4;i++)F.teile.push_back({std::string("A")+char('0'+i),[](V w){return auge(schirm(w));},[](V w){return schirm(w);},0,0,i,16,16});
   F.teile.push_back({"RO",[](V w){return rosette(schirm(w));},[](V w){return schirm(w);},0,0,9,16,16});alle(F,v[1]);}}
