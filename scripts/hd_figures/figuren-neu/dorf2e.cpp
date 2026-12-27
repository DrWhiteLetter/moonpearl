// Waldtiere und Floetenjunge (Bogen 078), Floetenspieler der Dunkelwelt mit Baum (076), Poe (014, 021), Knochenhuhn (021)
#include "dorf2_h.h"
static const float PR[16][3]={{0},{255,255,255},{180,189,49},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}};
static const float PB[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float PJ[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const float PT[16][3]={{0},{180,156,106},{82,57,8},{0,172,32},{0,230,90},{41,41,41},{139,115,65},{106,82,32}};
static const float P1[16][3]={{0},{238,238,238},{230,57,16},{164,115,16},{230,180,32},{41,41,41},{197,180,156},{139,115,82}};
static const float P2[16][3]={{0},{255,255,255},{139,82,8},{106,98,189},{148,156,230},{41,41,41},{238,189,24},{180,123,24}};
enum{N,FEDER,FLUEG,HAUT,SCHNAB,KRALLE,BUSCH,BAUCH,AUGE,FELL,OHRI,NASE,SCHWANZ,HAAR,KAPPE,HEMD,GURT,HOSE,SCHUH,FLOETE,RINDE,BLATT,LOCH,KNOCHEN,TUCH,SAUM,NACHT,LAMPE,GLAS,SCHN,ANZ};
typedef Stoff St[ANZ];
static St SR={{5,5,0,0,1,1,0},{7,6,.0f,.55f,.60f,1.10f,0},{7,6,.10f,.95f,.55f,1.08f,0},{3,4,.15f,1,.68f,1.10f,0},{2,1,.0f,.25f,.62f,1.20f,.5f},{1,2,.25f,.0f,.75f,1.02f,.3f},{2,1,.1f,.95f,.65f,1.06f,0},{4,1,.1f,.6f,.7f,1.05f,0},{1,1,0,0,.8f,1.03f,.5f},{6,1,.02f,.95f,.84f,1.03f,0},{7,6,.2f,.9f,.75f,1.05f,0},{7,6,.0f,.5f,.8f,1.2f,.6f},{6,1,.5f,1,.85f,1.03f,0},{},{},{7,6,.0f,.5f,.55f,1.06f,0},{2,1,.0f,.4f,.6f,1.1f,.3f},{3,3,0,0,.5f,.9f,0},{3,4,.1f,.7f,.6f,1.0f,0},{2,1,.1f,.7f,.75f,1.1f,.8f}};
static St SB={{5,5,0,0,1,1,0},{7,6,.0f,.80f,.55f,1.08f,0},{7,6,.0f,.45f,.48f,1.08f,0},{3,4,.2f,1,.68f,1.10f,0},{2,1,.0f,.25f,.58f,1.12f,.6f},{3,4,.2f,1,.7f,1.1f,.2f},{7,6,.3f,1,.65f,1.12f,0},{4,1,.15f,.95f,.78f,1.03f,0},{1,1,0,0,.8f,1.03f,.5f}};
static St SJ={{5,5,0,0,1,1,0},{},{},{3,4,.62f,1,.85f,1.10f,0},{},{},{},{},{},{},{},{},{},{3,4,.0f,.22f,.42f,1.0f,0},{7,6,.0f,.72f,.55f,1.08f,0},{2,1,.0f,.2f,.62f,1.04f,0},{7,6,.0f,.4f,.5f,1.0f,0},{7,6,.35f,.95f,.6f,1.08f,0},{3,4,.0f,.25f,.45f,1.05f,.2f},{2,1,.3f,.95f,.75f,1.03f,.6f}};
static St STt={{5,5,0,0,1,1,0},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{7,1,.0f,.75f,.55f,1.10f,0},{3,4,.0f,.85f,.65f,1.10f,.2f},{2,5,.4f,.1f,.5f,.9f,0}};
static St SK={{5,5,0,0,1,1,0},{},{},{},{3,4,.35f,1,.8f,1.12f,.4f},{3,4,.3f,1,.8f,1.1f,.2f},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{5,7,.0f,.2f,.8f,1,0},{6,1,.15f,1,.62f,1.03f,.15f}};
static St S1={{5,5,0,0,1,1,0},{},{},{6,1,.2f,.7f,.6f,1.0f,0},{},{},{},{},{6,1,.3f,.9f,1,1.1f,0},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{3,4,.0f,1,.55f,1.10f,0},{4,1,.2f,1,.70f,1.04f,0},{5,7,.0f,.12f,.9f,1.1f,0},{2,2,0,0,.6f,1.15f,.6f},{1,1,0,0,.85f,1.05f,.6f},{3,4,.2f,.9f,.7f,1.15f,.8f}};
static St S2={{5,5,0,0,1,1,0},{},{},{6,1,.2f,.9f,.7f,1.03f,0},{},{},{},{},{1,1,0,0,1,1.05f,0},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{7,6,.0f,1,.55f,1.10f,0},{6,1,.3f,1,.75f,1.03f,0},{5,3,.0f,.15f,.9f,1.1f,0},{2,7,.0f,.4f,.6f,1.15f,.6f},{1,1,0,0,.85f,1.05f,.6f},{7,6,.2f,1,.7f,1.15f,.8f}};
static float k3(V p,V a,V b,V c,float r1,float r2,float r3,float k=.4f){return smin(kegel(p,a,b,r1,r2),kegel(p,b,c,r2,r3),k);}
static void vfuss(Tr&t,V p,V f,float sc,float nei,int bein,int kr){for(int i=-1;i<=1;i++){V e=f+V{i*1.5f*sc,-.5f*sc-nei*1.2f,2.3f*sc-.5f*abs(i)*sc};u(t,kegel(p,f,e,.75f*sc,.5f*sc),bein);u(t,kegel(p,e,e+V{i*.4f*sc,-.35f*sc-nei*.5f,1.2f*sc},.45f*sc,.08f),kr);}u(t,kegel(p,f,f+V{0,-.3f*sc,-1.5f*sc},.6f*sc,.15f),kr);}
// ---- Strauss, Blick +z, Ursprung Bildmitte (24x32)
static Tr strauss(V p,int b){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=smin(ell(p-V{0,-.4f,-1.6f},{4.6f,4.9f,6.4f}),ell(p-V{0,.6f,-5.f},{3.2f,3.4f,3.4f}),1.5f)+.10f*sinf(p.z*2.6f+p.y*2.2f+s.x)*sinf(p.y*2.4f-p.z*1.3f);
  for(int i=0;i<6;i++)k=smin(k,kegel(s,{2.6f,-3.4f,3.f-i*1.7f},{3.2f,-5.6f+.3f*(i%2),2.2f-i*1.8f},1.4f,.25f),.4f);u(t,k,FEDER);
  float w=ell(rx(s-V{4.0f,.8f,-2.4f},.18f),{1.4f,3.3f,5.0f});for(int i=0;i<4;i++)w=smin(w,kegel(s,{4.4f,1.6f-1.3f*i,-3.f},{4.5f,2.6f-1.6f*i,-8.6f+.5f*i},1.2f,.2f),.3f);u(t,w+.07f*sinf(p.z*3+p.y*2),FLUEG);
  for(int i=0;i<4;i++){float a=(i-1.5f);V m{a*.7f,4.3f+.5f*fabsf(a)-.3f*i,-8.6f},e{a*1.5f,7.8f-1.1f*i,-9.4f-.75f*i};u(t,kegel(p,{0,2.0f,-6.2f},m,1.5f,1.2f),FLUEG);u(t,kegel(p,m,e,1.25f,.35f),BUSCH);}
  float h=k3(p,{0,-1.6f,3.2f},{0,.6f,6.0f},{0,6.6f,4.6f},2.9f,2.3f,1.7f,1.4f)+.07f*sinf(p.y*4);u(t,h,HAUT);u(t,sqrtf(powf(len(V{p.x,(p.y-6.4f)*1.4f,p.z-4.7f})-2.0f,2)+powf(p.y-6.4f,2))-.75f+.12f*sinf(atan2f(p.x,p.z-4.7f)*9),BUSCH);
  float ko=smin(ell(p-V{0,10.0f,4.6f},{3.3f,3.4f,3.7f}),ell(p-V{0,9.0f,6.4f},{2.3f,2.1f,2.3f}),.9f);u(t,ko,FEDER);
  float ob=smin(kegel(p,{0,9.3f,7.4f},{0,8.6f,12.0f},1.75f,.95f),ell(p-V{0,8.5f,11.6f},{1.35f,.65f,1.3f}),.5f);u(t,std::max(ob,8.25f-p.y-.05f*0),SCHNAB);u(t,std::max(kegel(p,{0,8.2f,7.0f},{0,7.3f,11.0f},1.35f,.8f),p.y-8.05f),SCHNAB);
  for(int i=0;i<3;i++){float a=i-1.f;u(t,k3(p,{a*.7f,12.6f,3.6f},{a*1.5f,14.2f-.2f*i,1.0f-.4f*i},{a*1.9f,11.8f-1.f*i,-1.2f-.2f*i},.95f,.85f,.25f),BUSCH);}u(t,ell(p-V{0,12.9f,4.6f},{1.9f,1.0f,2.3f}),HAUT);
  V hl{2.0f,-4.4f,1.0f},hr{-2.0f,-4.4f,-2.2f};struct B{V kn,an,fu;float n;};static const B Q[3][2]={{{{2.2f,-7.2f,5.3f},{2.2f,-9.6f,5.0f},{2.2f,-11.6f,5.6f},.1f},{{-2.2f,-6.6f,-7.7f},{-2.2f,-10.2f,-7.9f},{-2.2f,-13.4f,-6.6f},0}},{{{2.2f,-7.2f,5.3f},{2.2f,-7.6f,8.2f},{2.2f,-6.4f,9.4f},-.7f},{{-2.2f,-6.6f,-7.7f},{-2.2f,-8.8f,-9.2f},{-2.2f,-10.6f,-9.6f},.5f}},{{{2.2f,-7.0f,2.6f},{2.2f,-9.8f,1.0f},{2.2f,-11.6f,.6f},.9f},{{-2.2f,-6.6f,-2.0f},{-2.2f,-8.4f,-3.2f},{-2.2f,-9.6f,-3.0f},.6f}}};
  for(int i=0;i<2;i++){const B&q=Q[b][i];V a=i?hr:hl;u(t,kegel(p,a,q.kn,2.5f,1.25f),i?FEDER:FEDER);u(t,k3(p,q.kn,q.an,q.fu,1.15f,.95f,.8f,.3f),HAUT);vfuss(t,p,q.fu,1.0f,q.n,HAUT,KRALLE);}
  return t;}
// ---- Papagei: art 0 sitzt, 1 Fluegel unten, 2 Fluegel oben
static const V VK[]={{0,3.4f,1.6f},{0,1.8f,2.6f},{0,1.2f,2.8f}};
static Tr vogel(V p,int a){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);V h=p-VK[a];if(a)h=rx(h,.22f);V hs=h;hs.x=fabsf(h.x);
  V kb=a?V{0,-2.2f,-1.2f}:V{0,-2.2f,-1.0f};float k=smin(ell(rx(p-kb,a?-.5f:.15f),{3.5f,4.0f,4.0f}),ell(h,{3.1f,3.1f,3.2f}),1.3f)+.07f*sinf(p.y*3.4f+p.z*2)*sinf(p.z*3-p.y);u(t,k,FEDER);if(ell(p-V{0,-2.6f,1.6f},{2.7f,3.4f,2.7f})<.0f&&t.d<.35f)t.m=BAUCH;
  u(t,smin(kegel(h,{0,-.2f,2.6f},{0,-.6f,5.0f},1.65f,1.35f),kegel(h,{0,-.6f,5.0f},{0,-3.4f,5.6f},1.35f,.15f),.5f),SCHNAB);u(t,kegel(h,{0,-1.6f,2.6f},{0,-2.7f,4.2f},1.15f,.6f),SCHNAB);
  for(int i=0;i<3;i++)u(t,k3(h,{0,2.4f,.6f-.8f*i},{(i-1)*.6f,4.4f-.5f*i,-1.0f-1.1f*i},{(i-1)*1.0f,5.0f-1.0f*i,-3.0f-.8f*i},.85f,.7f,.12f),BUSCH);
  for(int i=-1;i<=1;i++)u(t,kegel(p,{0,-2.8f,-3.6f},{i*1.5f,a?-3.9f+.3f*i:-2.0f+.5f*i,-7.4f+.4f*abs(i)},1.5f,.6f),FLUEG);
  V W0{3.2f,.2f,.2f};for(int i=0;i<4;i++){V e=a==0?V{3.2f,-2.2f-.9f*i,-4.6f+1.2f*i}:a==1?V{5.0f,-4.6f-.3f*i,-5.8f+2.0f*i}:V{5.2f,6.6f-1.4f*i,-2.8f-1.35f*i};V m=a==0?V{3.7f,-1.4f-.4f*i,-1.8f+.5f*i}:(W0+e)*.5f+V{.8f,0,0};u(t,k3(s,W0+V{0,0,-.3f*i},m,e,1.35f,1.35f,.45f,.5f)+.05f*sinf(p.y*5+p.z*3),FLUEG);}
  for(int g=-1;g<=1;g+=2){V f=a?V{g*1.5f,-6.0f,-.4f+g*.8f}:V{g*1.7f,-6.4f,.4f+g*1.0f};u(t,kegel(p,{g*1.4f,-4.6f,-.4f},f,1.0f,.6f),KRALLE);for(int i=-1;i<=1;i++)u(t,kegel(p,f,f+V{i*.9f,-.35f-(a?.5f:0),1.7f-.4f*abs(i)-(a?.6f:0)},.6f,.3f),KRALLE);}
  return t;}
// ---- Kaninchen
struct HP{V ko,vo,hi,fv,fh;float ohr,ohr2,nick;};
static const HP HA[]={{{0,1.6f,2.6f},{0,-1.6f,.8f},{0,-3.4f,-1.8f},{1.3f,-6.0f,2.8f},{2.4f,-6.0f,-.2f},.05f,-.75f,0},{{0,2.0f,2.8f},{0,-1.2f,.8f},{0,-3.4f,-1.6f},{1.3f,-3.6f,3.8f},{2.2f,-6.2f,-.6f},-.75f,-1.0f,-.1f},{{0,1.2f,4.2f},{0,-.6f,1.6f},{0,-.6f,-3.2f},{1.3f,-4.4f,5.8f},{2.0f,-4.6f,-6.6f},-1.05f,-1.35f,-.1f},{{0,1.0f,3.8f},{0,-1.4f,1.0f},{0,-1.8f,-2.4f},{1.3f,-5.0f,3.8f},{2.4f,-5.0f,1.0f},-1.1f,-1.4f,.05f}};
static Tr hase(V p,const HP&H){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);V h=rx(p-H.ko,H.nick);V hs=h;hs.x=fabsf(h.x);
  float k=smin(ell(p-H.vo,{2.6f,2.9f,2.9f}),ell(p-H.hi,{3.3f,3.2f,3.4f}),1.6f);k=smin(k,kegel(p,H.vo,H.ko,2.4f,2.2f),.8f);k=smin(k,ell(s-H.hi-V{2.2f,-.4f,.6f},{1.4f,2.4f,2.7f}),.5f);u(t,k,FELL);
  float ko=smin(ell(h,{3.1f,2.9f,3.2f}),ell(hs-V{.8f,-.9f,2.2f},{1.4f,1.2f,1.5f}),.7f);u(t,ko,FELL);u(t,ell(h-V{0,-.25f,3.7f},{.6f,.45f,.45f}),NASE);
  for(int g=-1;g<=1;g+=2){V e=h-V{g*1.35f,2.0f,-.4f};e=rz(e,g*.22f);e=rx(e,-(g>0?H.ohr:H.ohr2));e.z*=1.6f;float o=smin(kegel(e,{0,0,0},{0,3.0f,0},.95f,1.4f),kegel(e,{0,3.0f,0},{0,5.6f,-.2f},1.4f,.35f),.4f)*.68f;float in=ell(e-V{g*.5f,2.9f,1.2f},{.85f,2.5f,1.0f});u(t,std::max(o,-in),in<.12f&&-in>o-.05f?OHRI:FELL);}
  u(t,smin(kegel(s,H.vo+V{1.4f,-.8f,.6f},H.fv,1.2f,.9f),ell(s-H.fv-V{0,0,.6f},{.95f,.75f,1.3f}),.4f),FELL);u(t,smin(kegel(s,H.hi+V{2.2f,-1.0f,.2f},H.fh+V{0,.3f,-.6f},1.7f,.95f),ell(s-H.fh-V{0,0,.7f},{1.0f,.75f,2.1f}),.5f),FELL);
  float sw=ell(p-H.hi-V{0,1.1f,-3.7f},{1.45f,1.5f,1.45f})+.12f*sinf(p.x*4)*sinf(p.y*4)*sinf(p.z*4);u(t,sw,SCHWANZ);return t;}
// ---- Floetenjunge
static Tr kopfJ(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,smin(schaedel(p,.3f),ohrR(s,3.4f,-.32f),.4f),HAUT);
  float h=std::max(ell(p-V{0,-.4f,-.4f},{5.35f,5.3f,5.2f}),(p.z-1.8f)-std::max(0.f,p.y-1.f)*2.f);for(auto&a:STIRN)h=smin(h,str(p,a),.10f);for(auto&a:SEITE)h=smin(h,str(s,a),.12f);for(auto&a:NACKEN)h=smin(h,str(s,a),.35f);u(t,h,HAAR);
  V b=rx(p-V{0,2.4f,-.3f},-.24f);float rr=sqrtf(b.x*b.x+b.z*b.z);float bu=sqrtf(powf(rr-5.0f,2)+b.y*b.y*.55f)-.7f;float ku=std::max(ell(b-V{0,.5f,0},{5.3f,3.0f,5.3f}),-b.y);float zi=k3(p,{0,3.2f,-1.6f},{.6f,5.0f,-5.2f},{1.6f,3.8f,-9.0f},3.4f,2.4f,.4f,1.2f);ku=smin(ku,zi,1.6f)+.14f*sinf(p.z*1.8f+p.x*.8f+p.y)*ss(0,-3,p.z);u(t,ku,KAPPE);u(t,bu,KAPPE);return t;}
static Tr leibJ(V p,float tap,int art){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float w=atan2f(p.x,p.z),y=p.y; // sitzend; art 0 Junge, 1 Erdferkel floetend, 2 Erdferkel winkt
  float k=smin(ell(p-V{0,5.6f,0},{3.3f,3.3f,2.7f}),std::max((sqrtf(p.x*p.x+p.z*p.z*1.2f)-mixf(4.4f,2.9f,cl((y-1.6f)/3,0,1))-.2f*sinf(w*9))*.75f,std::max(y-4.8f,1.2f-y)),.6f)+.06f*sinf(p.x*2.4f+y*2);u(t,k,HEMD);u(t,std::max((sqrtf(p.x*p.x+p.z*p.z*1.3f)-3.15f)*.75f,fabsf(y-4.2f)-.55f)-.1f,GURT);u(t,std::max(k-.16f,y-1.75f),GURT);
  u(t,kegel(p,{0,7.5f,0},{0,9.8f,.3f},1.4f,1.3f),HAUT);if(art){float b=ell(p-V{0,5.4f,2.0f},{1.9f,2.6f,1.2f});u(t,b,BAUCH);}
  for(int g=-1;g<=1;g+=2){float hb=g<0?tap:0;V hu{g*1.6f,2.2f,1.2f},kn{g*2.7f,2.6f+hb*.5f,4.4f},fu{g*2.9f,.5f+hb,5.2f};u(t,k3(p,hu,kn,fu+V{0,.8f,-.3f},1.7f,1.5f,1.1f,.4f),art?HAUT:HOSE);V o=ry(p-fu,-g*.3f);o=rx(o,hb*.25f);float f=std::max(ell(o-V{0,.5f,.9f},{1.3f,1.15f,2.1f}),-o.y-.4f);u(t,f,art?HAUT:SCHUH);if(art)for(int i=-1;i<=1;i++)u(t,kegel(o,{i*.75f,.4f,2.4f},{i*.85f,.2f,3.4f},.45f,.1f),KRALLE);
    V a{g*3.0f,7.4f,0},ha=g<0?V{-2.6f,6.2f,4.6f}:V{-.4f,7.4f,4.6f};if(art==2)ha=g<0?V{-4.4f,4.0f,3.0f}:V{5.6f,10.6f,.6f};V e=knick(a,ha,2.9f,2.9f,{g*1.f,-.7f,-.2f});V d=norm(ha-e);u(t,smin(kegel(p,a,e,1.4f,1.3f),kegel(p,e,e+d*1.3f,1.3f,1.3f),.4f),HEMD);u(t,std::max(kegel(p,e,ha,1.5f,1.45f),fabsf(dot(p-e,d)-1.6f)-.35f),GURT);u(t,kegel(p,e,ha,.95f,.85f),HAUT);u(t,ell(p-ha-d*.5f,{1.1f,1.05f,1.05f}),HAUT);if(art)for(int i=-1;i<=1;i++)u(t,kegel(p,ha+d*1.2f+V{i*.5f,0,0},ha+d*2.2f+V{i*.8f,0,0},.35f,.08f),KRALLE);}
  if(art<2){V a{.6f,8.6f,4.4f},b{-5.0f,4.7f,6.0f},d=norm(b-a);float f=std::max(kegel(p,a,b,.62f,.85f),dot(p-b,d)-.1f);for(int i=0;i<4;i++)f=std::max(f,-(len(p-a-d*(2.2f+1.1f*i)-V{0,.35f,.75f})-.3f));u(t,f,FLOETE);u(t,ell(p-b,{1.0f,1.0f,1.0f}),FLOETE);}
  return t;}
// ---- Erdferkel (Floetenspieler der Dunkelwelt)
static Tr kopfE(V p,float zu){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=smin(ell(p-V{0,-.4f,-.2f},{4.0f,3.9f,4.0f}),ell(s-V{2.0f,-1.6f,1.6f},{2.0f,1.8f,2.2f}),1.f);k=smin(k,k3(p,{0,-1.2f,3.0f},{0,-2.8f,6.0f},{0,-4.6f,8.4f},2.3f,1.6f,1.15f,.6f),1.0f)+.05f*sinf(p.z*4)*ss(3.5f,5,p.z);u(t,k,HAUT);u(t,ell(p-V{0,-4.3f,9.3f},{1.0f,.8f,.6f}),NASE);
  V e=ry(rz(s-V{2.3f,2.2f,-.6f},.55f-.25f*zu),.4f);e.z*=2;float o=smin(kegel(e,{0,0,0},{0,2.7f,0},1.1f,1.5f),kegel(e,{0,2.7f,0},{.3f,5.6f,0},1.5f,.2f),.4f)*.55f;float in=ell(e-V{0,2.6f,1.5f},{.95f,2.5f,1.1f});u(t,std::max(o,-in),in<.12f&&-in>o-.05f?OHRI:HAUT);
  for(int i=0;i<3;i++)u(t,kegel(p,{0,3.0f-.7f*i,1.0f-1.8f*i},{0,4.6f-.9f*i,-.6f-2.2f*i},.75f,.1f),SCHUH);return t;}
// ---- Baum, 16x24
static Tr baum(V p){Tr t{1e9f,0};float w=atan2f(p.x,p.z);float r=.22f*sinf(w*7+p.y*.35f+sinf(p.y*.7f));float k=kegel(p,{0,-7,0},{0,3.6f,0},3.4f,3.5f);k=smin(k,ell(p-V{0,2.6f,0},{4.1f,3.6f,3.6f}),1.f);
  auto A=[&](V a,V b,V c,float r1,float r2){k=smin(k,k3(p,a,b,c,r1,(r1+r2)*.5f,r2,.5f),1.1f);};
  A({-2,4.4f,0},{-4.4f,6.6f,0},{-5.6f,10.6f,.3f},1.7f,.25f);A({2,4.4f,0},{4.6f,6.4f,0},{6.4f,9.4f,0},1.7f,.25f);A({.2f,5.0f,-.4f},{.6f,7.0f,-.6f},{-.6f,9.0f,-.6f},1.3f,.2f);A({-3,-.4f,.6f},{-5.2f,-1.4f,1.4f},{-7.0f,.8f,1.8f},1.25f,.25f);A({3,-.8f,.6f},{5.2f,-2.2f,1.4f},{6.9f,-.4f,1.8f},1.25f,.25f);A({4.4f,6.2f,0},{4.2f,7.8f,.4f},{2.8f,9.0f,.6f},.7f,.15f);A({-4.5f,6.8f,0},{-5.8f,7.2f,.3f},{-7,6.4f,.4f},.7f,.15f);
  for(int i=0;i<5;i++){float a=(i-2)*.62f;V d{sinf(a),0,cosf(a)};A(V{0,-6.2f,0}+d*2.2f,V{0,-8.6f,0}+d*4.4f,V{0,-9.6f,0}+d*(6.0f+.8f*(i%2)),1.7f,.35f);}
  k+=r;V q=p;q.x=fabsf(p.x);float lo=std::min(ell(q-V{1.6f,2.9f,3.7f},{.9f,.85f,1.3f}),ell(p-V{0,-.6f+.0f,3.6f},{1.5f,.75f+.0f,1.4f}));u(t,std::max(k,-lo),-lo>k-.05f?LOCH:RINDE);u(t,kegel(p,{0,2.4f,3.6f},{.2f,1.0f,5.4f},.9f,.5f)+r*.5f,RINDE);u(t,kegel(q,{.8f,4.1f,3.7f},{2.7f,3.9f,3.2f},.5f,.45f)+r*.5f,RINDE);
  struct L{V p;float a;};for(auto&l:{L{{-3.9f,9.3f,.8f},.6f},L{{4.3f,9.6f,.8f},-.5f},L{{-6.7f,6.0f,.9f},1.2f},L{{6.4f,1.2f,2.0f},-.3f},L{{2.4f,8.6f,1.0f},.9f},L{{-6.6f,1.4f,2.2f},.4f},L{{5.9f,6.0f,.9f},-1.0f}}){V o=rz(p-l.p,l.a);u(t,ell(o,{1.35f,.8f,.5f}),BLATT);}return t;}
// ---- Poe: art 0 Kapuze (Lichtwelt), 1 kahler Geist (Dunkelwelt)
static Tr poe(V p,int art){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);V h=p-V{0,2.8f,1.0f};V hs=h;hs.x=fabsf(h.x);
  float k=ell(h,{4.7f,4.5f,4.7f});if(art==0){k=smin(k,k3(h,{0,2.8f,-1.6f},{0,3.6f,-4.6f},{0,4.4f,-6.6f},2.6f,1.4f,.3f),1.2f);k+=.10f*sinf(h.z*2.0f+h.y*1.6f);float o=ell(h-V{0,-1.0f,3.9f},{3.2f,2.9f,2.9f});k=std::max(k,-o);}
  // Umhang laeuft nach hinten in Zipfel aus
  float w=atan2f(p.x,p.z);float c=smin(ell(p-V{0,-2.0f,-.6f},{3.9f,3.4f,3.6f}),k3(p,{0,-3.0f,-1.6f},{0,-5.0f,-4.0f},{0,-4.8f,-8.4f},3.0f,2.0f,.25f,.8f),1.2f);for(int i=-1;i<=1;i++)c=smin(c,k3(p,{i*2.2f,-2.6f,-.6f},{i*3.0f,-5.0f,-1.4f+.5f*i},{i*3.3f,-6.6f,-3.8f+.8f*i},1.8f,1.4f,.2f),.6f);c+=.13f*sinf(w*8+p.y*.9f);
  u(t,c,TUCH);u(t,k,TUCH);
  if(art==0){V q=h-V{0,-1.0f,3.0f};u(t,ell(h-V{0,-.6f,1.4f},{3.6f,3.4f,2.8f}),NACHT);u(t,sqrtf(powf(sqrtf(q.x*q.x+q.y*q.y*1.15f)-3.3f,2)+q.z*q.z*.5f)-.45f,TUCH);u(t,ell(rz(hs-V{1.45f,-.8f,4.0f},-.35f),{.72f,1.35f,.45f}),AUGE);}
  else{u(t,ell(h-V{0,-2.7f,2.6f},{2.6f,1.7f,2.2f}),TUCH);u(t,ell(h-V{0,-2.8f,4.2f},{1.5f,.85f,.9f}),NACHT);for(int i=-1;i<=1;i++){u(t,kegel(h,{i*.75f,-2.1f,4.9f},{i*.7f,-2.9f,5.0f},.32f,.14f),AUGE);}u(t,kegel(h,{0,3.8f,0},{.4f,5.2f,-1.8f},.7f,.15f),SAUM);}
  u(t,sqrtf(powf(sqrtf(p.x*p.x+(p.z-.4f)*(p.z-.4f))-3.2f,2)+powf(p.y+1.4f,2))-.75f+.12f*sinf(w*9),SAUM);
  // Arm mit Laterne vorn
  V L{-.6f,-4.2f,6.4f};V sch{2.6f,-1.8f,1.2f},ha=L+V{0,3.6f,-.6f};u(t,kegel(p,sch,sch+(ha-sch)*.75f,1.5f,1.5f)+.08f*sinf(p.z*4),TUCH);u(t,ell(p-ha,{1.0f,.95f,1.0f}),HAUT);
  V l=p-L;float r=sqrtf(l.x*l.x+l.z*l.z);u(t,sqrtf(powf(sqrtf(l.x*l.x*.3f+(l.y-2.3f)*(l.y-2.3f)+l.z*l.z)-1.15f,2)+l.x*l.x*.5f)-.26f,SCHN);u(t,std::max(kegel(l,{0,1.2f,0},{0,2.4f,0},1.9f,.3f),1.0f-l.y),LAMPE);u(t,std::max(r-1.45f,fabsf(l.y)-1.1f),GLAS);u(t,std::max(r-1.85f,fabsf(l.y+1.45f)-.6f)-.08f,LAMPE);for(int i=0;i<4;i++){float a=i*1.571f+.6f;u(t,kegel(l,{1.6f*cosf(a),-1.2f,1.6f*sinf(a)},{1.6f*cosf(a),1.2f,1.6f*sinf(a)},.24f,.24f),LAMPE);}
  return t;}
// ---- Knochenhuhn: art 0 steht, 1 flattert
static Tr knochen(V p,int a){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);V h=p-V{0,3.0f,3.2f};V hs=h;hs.x=fabsf(h.x);
  float k=smin(ell(h,{2.9f,2.8f,3.1f}),ell(h-V{0,-1.2f,1.4f},{1.9f,1.5f,2.0f}),.6f);float au=ell(hs-V{1.75f,.1f,1.7f},{1.35f,1.45f,1.6f});k=std::max(k,-au);u(t,k,-au>k-.05f?LOCH:KNOCHEN);u(t,ell(h,{2.0f,2.0f,2.2f}),LOCH);
  u(t,smin(kegel(h,{0,-.8f,2.8f},{0,-1.2f,4.6f},1.15f,.85f),kegel(h,{0,-1.2f,4.6f},{0,-3.0f,5.2f},.85f,.12f),.4f),SCHNAB);u(t,kegel(h,{0,-2.2f,1.8f},{0,-3.0f,3.6f},.65f,.3f),SCHNAB);
  if(a)u(t,kegel(h,{0,2.4f,-.2f},{0,4.3f,-.6f},.55f,.35f),KNOCHEN);
  // Wirbelsaeule
  for(int i=0;i<9;i++){float q=i/8.f;V w{0,1.2f-6.6f*q+2.2f*q*q+(a?1.2f*q:0),1.2f-8.4f*q};u(t,ell(p-w,{.95f-.4f*q,.85f-.35f*q,.62f}),KNOCHEN);if(i<8)u(t,kegel(p,w,w+V{0,1.2f-.5f*q,-.6f},.32f,.1f),KNOCHEN);
    if(i>1&&i<6){float R=2.7f-.35f*fabsf(i-3.f);V m=w+V{0,-R*.95f,.5f};V o=p-m;float rr=sqrtf(o.x*o.x*.95f+o.y*o.y)-R;u(t,std::max(sqrtf(rr*rr+o.z*o.z)-.38f,-.5f*R-o.y),KNOCHEN);}}
  u(t,kegel(p,{0,-4.0f,1.6f},{0,-5.0f,-2.6f},.6f,.45f),KNOCHEN);
  V S{2.0f,-.2f,.4f};if(a){V e{4.0f,2.6f,-1.6f},f{4.6f,5.2f,-4.6f};u(t,k3(s,S,e,f,.55f,.6f,.3f),KNOCHEN);for(int i=0;i<3;i++)u(t,kegel(s,e+(f-e)*(.35f*i+.2f),V{5.0f,.8f+1.7f*i,-5.2f-1.0f*i},.42f,.18f),KNOCHEN);u(t,ell(s-e,{.8f,.8f,.8f}),KNOCHEN);}
  else{V e{3.4f,-1.6f,-2.6f},f{3.4f,-3.8f,.2f};u(t,k3(s,S,e,f,.55f,.6f,.3f),KNOCHEN);for(int i=0;i<3;i++)u(t,kegel(s,e+(f-e)*(.35f*i),V{3.6f,-3.4f-.8f*i,-4.6f+1.4f*i},.42f,.18f),KNOCHEN);u(t,ell(s-e,{.78f,.78f,.78f}),KNOCHEN);}
  for(int g=-1;g<=1;g+=2){V b{g*1.3f,-3.6f,-1.6f},kn{g*1.6f,-4.6f,.6f+(a?g*1.4f:0)},f{g*1.6f,-6.7f,-.4f+(a?g*2.2f:g*.7f)};u(t,kegel(p,b,kn,.6f,.45f),KNOCHEN);u(t,kegel(p,kn,f,.42f,.42f),KNOCHEN);u(t,ell(p-kn,{.62f,.62f,.62f}),KNOCHEN);for(int i=-1;i<=1;i++)u(t,kegel(p,f,f+V{i*.9f,-.3f,1.7f-.3f*abs(i)},.42f,.2f),KRALLE);}
  return t;}
static void federn(Probe&q,V p,int a,int b,float k,float al=.5f){float y=p.y*1.5f+p.z*.5f,z=p.z*1.6f+floorf(y)*.5f;float u1=z-floorf(z)-.5f,v=y-floorf(y);float d=v-1.6f*u1*u1;ueber(q,a,5,.25f,.8f,al*ss(.16f,.04f,fabsf(d-.12f)));ueber(q,b,b,0,mixf(.8f,1.12f,k),al*.5f*ss(.4f,.9f,d));}
static void auge(Probe&q,float X,float Y,float a,float b,float pu,float zu=0){if(zu>0){ueber(q,5,5,0,1,ss(.3f,.14f,fabsf(Y+.35f*X*X-.2f))*ss(a*1.2f,a*.9f,fabsf(X)));return;}ueber(q,5,5,0,.9f,ei(X,Y,0,0,a+.25f,b+.25f));ueber(q,1,1,0,1.03f,ei(X,Y,0,0,a,b));ueber(q,5,5,0,1,ei(X,Y,-.05f,-.05f,pu,pu*1.2f));ueber(q,1,1,0,1,ei(X,Y,-pu*.4f,pu*.45f,.2f,.22f));}
int main(int c,char**v){const float Q=-1.15f;
  {Figur F;F.pal=PR;F.st=SR;
   F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     if(g==1){if(q.m==FEDER&&p.y<6)federn(q,p,7,6,k,.5f);if(q.m==FLUEG)federn(q,p,7,6,k,.7f);if(q.m==FEDER&&p.y>6&&fabsf(p.x)>1){auge(q,-(p.z-6.0f),p.y-10.7f,1.25f,1.4f,.62f);ueber(q,5,7,.3f,.8f,strich(-p.z,p.y,-7.4f,12.0f,-4.4f,12.7f,.24f));}
        if(q.m==SCHNAB)ueber(q,5,2,.3f,.7f,ei(p.z,p.y,9.4f,9.6f,.4f,.22f));if(q.m==HAUT)ueber(q,3,5,.2f,.8f,.4f*ss(.5f,.95f,sinf(p.y*4+p.z)));if(q.m==BUSCH)ueber(q,2,5,.3f,.7f,.4f*ss(.6f,.95f,sinf(p.y*3+p.z*3)));}
     if(g>=20){const HP&H=HA[g-20];V h=rx(p-H.ko,H.nick);if(q.m==FELL){fell(q,p,6,1,.6f+.6f*k,.30f,1.2f);if(len(h)<4.5f&&h.z>0){float X=(h.z-1.6f),Y=h.y-.5f;if(fabsf(h.x)>1.2f){ueber(q,5,7,.45f,.8f,ei(X,Y,0,0,.95f,1.15f));ueber(q,7,5,.1f,.9f,ei(X,Y,-.05f,-.3f,.6f,.6f));ueber(q,1,1,0,1,ei(X,Y,.25f,.4f,.3f,.32f));}
           ueber(q,6,7,.3f,1,.55f*ei(h.z,h.y,1.7f,-1.3f,.8f,.5f));ueber(q,5,7,.4f,.8f,ss(.17f,.07f,fabsf(h.y+1.1f-.35f*fabsf(h.x)))*(h.z>2.8f)*(fabsf(h.x)<1.2f));}}}
     if(g==3||g==4){if(q.m==HAUT){fell(q,p,3,4,k*.8f,.35f);if(p.z>.5f)for(int s=-1;s<=1;s+=2){float X=(p.x-s*2.0f)*s,Y=p.y-.5f;if(g==4){ueber(q,5,5,0,1,ss(.28f,.13f,fabsf(Y+.35f*X*X))*ss(1.3f,1.0f,fabsf(X)));}else{ueber(q,1,1,0,1.03f,ei(X,Y,0,0,1.05f,1.15f));ueber(q,5,5,0,1,ei(X,Y,-.15f,-.1f,.55f,.72f));ueber(q,1,1,0,1,ei(p.x,Y,s*1.9f-.3f,.3f,.22f,.24f));ueber(q,5,3,.3f,.8f,ss(.26f,.1f,fabsf(Y-1.15f+.2f*X*X))*ss(1.35f,1.0f,fabsf(X)));}}
           ueber(q,3,5,.35f,.8f,.55f*ss(.4f,.9f,sinf(p.z*3.4f))*(p.z>4)*(p.y>-4.5f));}}
     if(g==5){if(q.m==HEMD)ueber(q,7,5,.4f,.8f,.5f*ss(.5f,.95f,sinf(atan2f(p.x,p.z)*9)));if(q.m==HAUT)fell(q,p,3,4,k*.8f,.3f);if(q.m==HEMD)ueber(q,2,1,.2f,1,.6f*ss(.20f,.09f,fabsf(p.y-6.4f))*(fabsf(p.x)<3.4f));}};
   for(int b=0;b<3;b++)F.teile.push_back(teil("O"+std::to_string(b),[=](V p){return strauss(p,b);},Q,.95f,-.2f,.2f,1,0,24,32));
   const float ox[]={-.3f,0,.2f,.2f},oy[]={-.3f,.2f,.2f,.2f};for(int i=0;i<4;i++)F.teile.push_back(teil("K"+std::to_string(i),[=](V p){return hase(p,HA[i]);},Q,i==2?.88f:i==0?.88f:.93f,ox[i],oy[i],20+i));
   F.teile.push_back(teil("E0",[](V p){return kopfE(p,0);},-.8f,.86f,1.5f,-.4f,3));F.teile.push_back(teil("E1",[](V p){return kopfE(p,1);},-.8f,.86f,1.5f,-.4f,4));F.teile.push_back(teil("EB0",[](V p){return leibJ(p,0,1);},-.55f,.92f,.6f,-5.2f,5));F.teile.push_back(teil("EB1",[](V p){return leibJ(p,0,2);},-.35f,.90f,-.3f,-5.2f,5));alle(F,v[1]);}
  {Figur F;F.pal=PB;F.st=SB;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){int a=g%10;V h=p-VK[a];if(a)h=rx(h,.22f);if(q.m==FEDER){if(len(h)>3.6f)federn(q,p*1.3f,7,6,k,.45f);else if(fabsf(h.x)>.8f){ueber(q,1,6,.15f,1.03f,ei(h.z,h.y,1.2f,.4f,1.75f,1.75f));if(g<10)auge(q,-(h.z-1.4f),h.y-.5f,1.0f,1.15f,.6f);else auge(q,-(h.z-1.4f),h.y-.3f,1.1f,1.1f,.6f,1);}}
        if(q.m==FLUEG)federn(q,p*1.25f,7,6,k,.6f);if(q.m==SCHNAB)ueber(q,5,2,.4f,.8f,ei(h.z,h.y,3.4f,.45f,.3f,.2f));};
   F.teile.push_back(teil("V0",[](V p){return vogel(p,0);},Q,.90f,-.3f,.0f,0));F.teile.push_back(teil("VZ",[](V p){return vogel(p,0);},Q,.90f,-.3f,.0f,10));F.teile.push_back(teil("V1",[](V p){return vogel(p,1);},Q,.90f,.3f,.1f,1));F.teile.push_back(teil("V2",[](V p){return vogel(p,2);},Q,.84f,.2f,-.5f,2));alle(F,v[1]);}
  {Figur F;F.pal=PJ;F.st=SJ;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(g==1&&q.m==HAUT){Miene M;M.iris=7;M.h=1.25f;M.lid=.55f;M.neig=-.15f;M.bf=3;M.bg=5;M.bm=.6f;M.bd=.26f;M.by=2.0f;M.mund=0;M.mb=.45f;antlitz(q,p,mixf(.9f,1.08f,k),M);}
        if(q.m==KAPPE)ueber(q,7,5,.3f,.8f,.35f*ss(.7f,.98f,sinf(p.z*1.8f+p.x*.8f+p.y+3)));if(q.m==HAAR)ueber(q,4,3,.4f,1,.35f*ss(.4f,.95f,sinf(atan2f(p.x,p.z)*18+p.y))*k);if(q.m==HEMD)ueber(q,3,2,.4f,.85f,.5f*ss(.5f,.95f,sinf(atan2f(p.x,p.z)*9)));};
   F.teile.push_back(teil("JK",kopfJ,-.6f,.90f,-.5f,-.9f,1));const float bx=.7f,by=-4.5f;F.teile.push_back(teil("JB",[](V p){return leibJ(p,0,0);},-.55f,.92f,bx,by,2));F.teile.push_back(teil("JT",[](V p){return leibJ(p,0,0);},-.55f,.92f,bx,by,2));F.teile.push_back(teil("JA",[](V p){return leibJ(p,0,0);},-.55f,.92f,bx+1,by-1,2));alle(F,v[1]);}
  {Figur F;F.pal=PT;F.st=STt;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==RINDE){float w=atan2f(p.x,p.z);ueber(q,2,7,.2f,.8f,.6f*ss(.55f,.95f,sinf(w*7+p.y*.35f+sinf(p.y*.7f)+3.14f)));ueber(q,2,7,.5f,.8f,.35f*ss(.7f,.95f,sinf(p.y*3.3f+2*sinf(w*4))));}if(q.m==BLATT)ueber(q,3,3,0,.7f,.5f*ss(.4f,.8f,sinf(p.x*4+p.y*3)));};
   F.teile.push_back(teil("BA",baum,0,.96f,0,.3f,0,0,16,24));alle(F,v[1]);}
  for(int a=0;a<2;a++){Figur F;F.pal=a?P2:P1;F.st=a?S2:S1;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){V h=p-V{0,2.8f,1.0f};if(q.m==TUCH){float f=sinf(p.z*1.9f+p.y*2.3f+.8f*sinf(p.x));int d=g?7:3,l=g?6:4;ueber(q,l,1,.8f,1,.7f*ss(.72f,.98f,k)*ss(-.6f,.5f,f+(h.y>0?.8f:0))*(h.y>0||g==0));ueber(q,d,5,.35f,.75f,(h.y>-3.f&&len(h)<5.4f?(g?0.f:.22f):.45f)*ss(-.6f,-.95f,f));
          if(g){if(h.z>0)for(int s=-1;s<=1;s+=2){float X=(h.x-s*1.75f)*s,Y=h.y+.1f,a=ei(X,Y,0,0,.95f,1.75f)*ss(.05f,-.15f,Y-1.0f-.35f*X);ueber(q,5,5,0,1,a);ueber(q,1,6,.2f,1.05f,ei(X,Y,-.05f,-.35f,.30f,.45f)*a);}
             ueber(q,5,2,.5f,.8f,.7f*ei(fabsf(h.x),h.y,.35f,-1.4f,.22f,.35f)*(h.z>2));}}};
   std::string n="G"+std::to_string(a);F.teile.push_back(teil(n,[=](V p){return poe(p,a);},-.72f,.92f,.4f,-.2f,a));alle(F,v[1]);}
  {Figur F;F.pal=PB;F.st=SK;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==KNOCHEN)ueber(q,7,5,.3f,.8f,.5f*ei(p.z,p.y,1.6f,4.4f,.12f,1.0f)*(p.y>2));if(q.m==LOCH){V h=p-V{0,3.0f,3.2f};ueber(q,2,4,.4f,1.2f,ei(h.z,h.y,1.7f,.15f,.45f,.5f)*(fabsf(h.x)>.5f));}};
   F.teile.push_back(teil("N0",[](V p){return knochen(p,0);},Q,.88f,.4f,-.2f,0));F.teile.push_back(teil("N1",[](V p){return knochen(p,1);},Q,.84f,.1f,-.2f,0));alle(F,v[1]);}
}
