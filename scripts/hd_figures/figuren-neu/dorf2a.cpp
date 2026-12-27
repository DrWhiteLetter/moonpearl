// Diebe: Mensch (Bogen 014) und Fuchs der Dunkelwelt (021), je drei Koepfe und acht Koerper, gleiche Haltungen
#include "dorf2_h.h"
enum{N,HAUT,TUCH,KNOTEN,OHRI,SCHNAUZ,NASE,HEMD,BRUST,AERMEL,SAUM,GURT,SCHNALLE,HOSE,SCHUH,HAND,ZEHE,WEISS};
static const float PD[16][3]={{0},{255,255,255},{205,49,16},{172,90,32},{246,164,106},{41,41,41},{213,197,65},{156,139,24}};
static const float PF[16][3]={{0},{255,255,255},{139,82,8},{106,98,189},{148,156,230},{41,41,41},{238,189,24},{180,123,24}};
static const Stoff SD[]={{5,5,0,0,1,1,0},{3,4,.60f,1,.85f,1.1f,0},{7,6,.0f,.62f,.55f,1.08f,0},{7,6,.25f,1,.65f,1.12f,0},{3,3,0,0,.7f,.9f,0},{3,4,0,1,1,1,0},{5,5,0,0,1,1,0},{7,6,.0f,.42f,.52f,1.06f,0},{1,1,0,0,.66f,1.02f,0},{7,6,.05f,.60f,.55f,1.08f,0},{6,1,.0f,.25f,.62f,1.06f,0},{2,2,0,0,.6f,1.15f,.4f},{6,1,.2f,.7f,.8f,1.1f,1},{7,6,.0f,.35f,.45f,.95f,0},{2,4,.0f,.12f,.6f,1.12f,.5f},{3,4,.6f,1,.8f,1.1f,0},{1,1,0,0,.7f,1,0},{1,1,0,0,.7f,1,0}};
static const Stoff SF[]={{5,5,0,0,1,1,0},{7,6,.0f,.85f,.55f,1.10f,0},{7,6,0,1,.7f,1.1f,0},{7,6,0,1,.7f,1.1f,0},{3,4,.1f,.8f,.6f,1.05f,0},{6,1,.0f,.55f,.75f,1.05f,0},{5,5,0,0,1,1.3f,1},{3,4,.0f,.80f,.60f,1.1f,0},{1,1,0,0,.66f,1.02f,0},{3,4,.1f,.95f,.6f,1.1f,0},{4,1,.0f,.45f,.72f,1.1f,0},{2,7,.0f,.4f,.6f,1.15f,.4f},{6,1,.2f,.7f,.8f,1.1f,1},{3,3,0,0,.5f,1.0f,0},{7,6,.2f,1,.7f,1.1f,0},{7,6,.4f,1,.75f,1.1f,0},{1,1,0,0,.7f,1,0},{1,1,0,0,.7f,1,0}};
static float FW(V p){return p.y*2.1f-p.x*.55f+p.z*.25f+.9f*sinf(p.x*.5f+p.z*.35f);}
static Tr kopfD(V p){Tr t{1e9f,0};
  float sk=smin(schaedel(p,1.1f,1.05f),ohrR(p,1.7f),.4f);sk=smin(sk,ell(p-V{0,-5.2f,2.3f},{1.9f,1.1f,1.7f}),.7f);
  // Brauenwulst
  sk=smin(sk,ell(p-V{0,.1f,4.2f},{3.4f,.55f,.7f}),.6f);u(t,sk,HAUT);
  // Kopftuch: Kappe mit gerolltem Rand, links und hinten lang herunter
  V b=rz(p,-.10f);float lin=.9f+(p.z<1.5f?-1.2f*ss(1.5f,-1,p.z):0);float ko=ell(p-V{0,.15f,-.35f},{5.65f,5.75f,5.6f});
  float fa=.17f*sinf(FW(p));float ka=std::max(ko+fa,lin-b.y);
  float la=smin(ell(p-V{-4.4f,-1.8f,.4f},{1.75f,4.4f,2.7f}),kegel(p,{-4.6f,-3.5f,1.2f},{-5.4f,-6.3f,1.6f},1.4f,.3f),.6f)+.14f*sinf(p.z*2.6f+p.y*.5f);
  float na=std::max(std::max(ell(p-V{0,-1.2f,-1.2f},{5.3f,5.3f,5.0f}),p.z+1.6f),-5.6f-p.y)+.12f*sinf(p.x*2.2f+p.y*.4f);ka=smin(smin(ka,la,.6f),na,.5f);
  float zi=smin(kegel(p,{1.5f,-.6f,-5.0f},{2.8f,-3.2f,-6.4f},1.2f,1.7f),kegel(p,{2.8f,-3.2f,-6.4f},{2.4f,-6.3f,-6.2f},1.7f,.4f),.6f)+.15f*sinf(p.x*3+p.z*2);ka=smin(ka,zi,.3f);u(t,ka,TUCH);
  float ra=sqrtf(powf(ko-.05f,2)+powf((b.y-lin)*.75f,2))-.62f+.05f*sinf(atan2f(p.x,p.z)*11+p.y*3);u(t,ra*.9f,KNOTEN);u(t,ell(p-V{1.4f,-.4f,-5.6f},{1.2f,1.0f,.9f}),KNOTEN);
  return t;}
static Tr kopfF(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p-V{0,-.6f,0},{4.7f,4.1f,4.3f});k=smin(k,ell(s-V{3.3f,-1.7f,.8f},{1.9f,1.7f,2.2f}),1.0f);for(int i=0;i<3;i++)k=smin(k,kegel(s,{3.4f,-1.0f-i*.9f,.4f},{5.9f-i*.75f,-1.7f-i*1.25f,.2f},.95f,.12f),.5f);
  float m=smin(kegel(p,{0,-2.0f,2.6f},{0,-3.8f,7.0f},2.5f,.95f),ell(s-V{.75f,-3.6f,5.6f},{.95f,.8f,1.3f}),.5f);k=smin(k,kegel(p,{0,-.9f,3.0f},{0,-3.1f,6.8f},1.7f,.75f),1.0f);
  u(t,k,HAUT);u(t,m+.12f,SCHNAUZ);u(t,ell(p-V{0,-3.3f,7.75f},{.85f,.65f,.6f}),NASE);
  for(int g=-1;g<=1;g+=2){V e=V{p.x*g,p.y,p.z}-V{2.7f,2.2f,-.4f};e=ry(rz(e,.62f),.25f);e=rx(e,-.18f);e.z*=2.0f;float o=smin(kegel(e,{0,0,0},{0,3.0f,0},1.7f,1.75f),kegel(e,{0,3.0f,0},{.1f,6.3f,-.5f},1.75f,.15f),.5f)*.55f;float in=ell(e-V{0,2.7f,1.75f},{1.12f,2.9f,1.3f});u(t,std::max(o,-in),in<.12f&&-in>o-.05f?OHRI:HAUT);}
  // Stirnbueschel
  for(float x:{-.8f,0.f,.8f})u(t,kegel(p,{x*.7f,3.0f,2.0f},{x*1.6f,2.2f,4.6f},.8f,.1f),HAUT);
  return t;}
static Tr leibF(V p,const Haltung&P,const Kleid&K){Tr t=leibD(p,P,K);
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;V b=ry(p-f,-g*.25f);for(int i=-1;i<=1;i++)u(t,ell(b-V{i*.85f,.6f,2.75f-.25f*i*i},{.52f,.55f,.75f}),ZEHE);}
  return t;}
int main(int c,char**v){
  const float H=3.1416f;Haltung P[]={ // 0 vorn, 1 hinten Schritt, 2 hinten, 3 Schritt vorn, 4 seitlich eng, 5 seitlich weit, 6 Arme verschraenkt
   {0,{-5.3f,4.2f,1.3f},{5.3f,4.2f,1.3f},{-3.3f,0,.4f},{3.3f,0,.4f}},{H,{-5.3f,5.3f,1.0f},{4.6f,3.9f,1.8f},{-3.6f,.0f,-.4f},{1.8f,.9f,1.0f}},{H,{-5.3f,4.2f,1.3f},{5.3f,4.2f,1.3f},{-3.2f,0,0},{3.2f,0,0}},
   {-.35f,{-4.9f,4.6f,3.0f},{5.0f,5.6f,-1.2f},{-1.9f,1.0f,-1.2f},{4.0f,0,.6f}},{-1.15f,{-3.4f,4.2f,1.0f},{3.5f,3.9f,.9f},{-1.3f,.7f,-.6f},{1.3f,0,.5f}},{-1.15f,{-3.1f,5.4f,-3.2f},{3.6f,4.7f,3.4f},{-1.2f,1.0f,-4.4f},{1.4f,.2f,3.9f},.18f},{0,{1.7f,5.6f,3.0f},{-1.7f,6.3f,3.4f},{-3.3f,0,.4f},{3.3f,0,.4f}}};
  {Figur F;F.pal=PD;F.st=SD;Miene M;M.h=1.0f;M.b=1.25f;M.lid=.35f;M.neig=.42f;M.by=.85f;M.bn=.42f;M.bd=.42f;M.pup=.55f;M.zaehne=0;M.mund=-.28f;M.mb=1.5f;M.my=-4.75f;M.wange=.15f;
   F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){float L=mixf(.85f,1.08f,k);
     if(q.m==HAUT&&g){float r=rausch(p*3.4f);if(p.z>0)ueber(q,3,5,.42f,.9f*L,ss(-3.4f,-4.5f,p.y+.12f*p.x*p.x*0)*(.42f+.25f*ss(0,.3f,r))*ss(1.0f,2.2f,p.z));antlitz(q,p,L,M);ueber(q,2,4,.4f,.9f*L,.8f*strich(p.x,p.y,2.2f,-2.9f,3.6f,-4.2f,.13f)*(p.z>0));}
     if(q.m==TUCH){float w=sinf(FW(p)+3.14f);ueber(q,7,5,.25f,.8f,.55f*ss(.72f,.98f,w));}
     if(q.m==HEMD){ueber(q,5,7,.5f,.8f,.5f*ss(.12f,.05f,fabsf(p.y-5.2f+.1f*p.x))*(p.z>0)*ss(1.4f,1.7f,fabsf(p.x)));if(p.z<0)ueber(q,7,5,.4f,.8f,.6f*ss(.16f,.07f,fabsf(p.x)));}
     if(q.m==HOSE)ueber(q,5,7,.5f,.8f,.6f*ss(.5f,.9f,sinf(p.x*3+p.y*.6f)));if(q.m==BRUST)ueber(q,5,3,.4f,.9f,.7f*std::max(strich(fabsf(p.x),p.y,0,6.7f,.8f,7.3f,.08f),ss(.10f,.03f,fabsf(p.x))*(p.y<6.9f)));};
   Kleid K{HEMD,BRUST,AERMEL,SAUM,GURT,SCHNALLE,HOSE,SCHUH,HAND,1.02f,3.25f};
   F.teile.push_back(teil("DK0",kopfD,0,.95f,.2f,-.5f,1,.05f));F.teile.push_back(teil("DK1",kopfD,-1.05f,.95f,-.5f,-.5f,1,.05f));
   {Teil T=teil("DK2",[](V p){return kopfD({-p.x,p.y,p.z});},H,.93f,0,.0f,1,.05f);F.teile.push_back(T);}
   for(int i=0;i<7;i++){Haltung h=P[i];float y=h.yaw;h.yaw=0;F.teile.push_back(teil("DB"+std::to_string(i),[=](V p){return leibD(p,h,K);},y,1,i==4?-.2f:0,-5.7f,0));}alle(F,v[1]);}
  {Figur F;F.pal=PF;F.st=SF;Miene M;M.x=1.95f;M.y=-.5f;M.h=.95f;M.b=1.2f;M.lid=.2f;M.neig=.55f;M.by=.62f;M.bn=.58f;M.bd=.26f;M.pup=.5f;M.mb=0;M.wange=0;
   F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){
     if(q.m==HAUT){fell(q,p,7,6,k,.4f);if(g){float z=p.y>2.6f?1:0;ueber(q,2,7,.3f,.9f,.75f*z*ss(5.4f,6.8f,p.y+.25f*fabsf(p.x)));ueber(q,6,1,.35f,1.05f,.8f*ei(p.x,p.y,0,1.1f,.55f+.12f*p.y,2.4f)*(p.z>2));if(p.z>1.2f)antlitz(q,p,1,M);}}
     if(q.m==SCHNAUZ){ueber(q,5,2,.4f,.8f,ss(.16f,.07f,fabsf(p.y+4.05f-.12f*fabsf(p.x)+.23f*(p.z-6)))*(p.z>3.2f));for(int i=0;i<3;i++)ueber(q,5,2,.3f,.9f,ei(fabsf(p.x),p.z,.75f+.1f*i,4.7f+.65f*i,.14f,.14f)*(p.y>-4));}
     if(q.m==BRUST){float a=fabsf(sinf((p.y+p.x)*2.1f)),b=fabsf(sinf((p.y-p.x)*2.1f));ueber(q,5,5,0,1,ss(.34f,.16f,std::min(a,b)));}
     if(q.m==HOSE||q.m==HEMD)ueber(q,3,5,.5f,.9f,.45f*ss(.6f,.95f,sinf(p.x*2.6f+p.y*.9f+p.z)));if(q.m==HEMD&&p.z<0)ueber(q,3,5,.4f,.8f,.6f*ss(.16f,.07f,fabsf(p.x)));if(q.m==HAND||q.m==SCHUH)fell(q,p,7,6,k,.35f);};
   Kleid K{HEMD,BRUST,AERMEL,SAUM,GURT,SCHNALLE,HOSE,SCHUH,HAND,1.0f};
   F.teile.push_back(teil("FK0",kopfF,0,.93f,0,-.9f,1,.0f));F.teile.push_back(teil("FK1",kopfF,-1.0f,.89f,.9f,-1.3f,1,.0f));F.teile.push_back(teil("FK2",kopfF,H,.93f,0,-.6f,1,.05f));
   for(int i=0;i<6;i++){Haltung h=P[i];float y=h.yaw;h.yaw=0;F.teile.push_back(teil("FB"+std::to_string(i),[=](V p){return leibF(p,h,K);},y,1,i==4?-.2f:0,-5.5f,0));}alle(F,v[1]);}
}
