// Schnappdrache (023), Popo (044), Kettenhund mit Kettenglied (039)
#include "wild2.h"
enum{SCHALE=A0,KIEFER,ZAHN,ZUNGE,MAEHNE,BEIN,KRALLE,KUGEL,ROT,NIETE,BLATT,FUEHL,SPITZE,KERN,ERDE,AUGE,EISEN,DORN};
static const float PAL[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,6,.3f,0,.85f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.15f,.45f,.8f,1,0},{},{},{},
 {4,1,.0f,.42f,.60f,1.08f,.4f},{4,3,.5f,.0f,.65f,1.05f,.1f},{1,4,.3f,0,.8f,1.04f,.6f},{2,4,.0f,.25f,.6f,1.15f,.5f},{7,6,.0f,.75f,.5f,1.12f,.1f},{3,4,.0f,.4f,.55f,1.1f,.1f},{1,4,.4f,.1f,.8f,1.0f,.3f},
 {5,7,.0f,.16f,.7f,1.05f,.7f},{2,2,0,0,.7f,1.1f,.3f},{6,1,.1f,.8f,.5f,1.03f,1},{7,6,.0f,.75f,.5f,1.12f,.35f},{3,4,.05f,.85f,.55f,1.1f,.25f},{1,4,.4f,.0f,.85f,1.04f,.4f},{6,1,.1f,.4f,.7f,1.05f,1},{5,7,.0f,.3f,.8f,1.0f,.1f},{6,1,0,.5f,.8f,1.05f,1},{5,1,.0f,.30f,.8f,1.0f,.8f},{5,1,.45f,1,.9f,1.03f,.5f}};
static Tr drache(V p,float auf){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);const V G{0,7.2f,-3.2f};
  V o=rx(p-G,auf*.75f-.12f),un=rx(p-G,-auf*.85f+.30f);V os=o,us=un;os.x=fabsf(o.x);us.x=fabsf(un.x);
  // Oberschale: Ei mit Rippen, unten offen
  float ei0=ell(o-V{0,1.2f,5.2f},{4.9f,4.9f,6.9f});float ri=.10f*cosf(atan2f(o.x,o.y+1.5f)*9)*ss(-1,2,o.y);float ob=std::max(ei0+ri,-.4f-o.y);ob=smin(ob,kegel(os,{2.0f,4.6f,2.4f},{3.4f,3.9f,5.0f},.75f,.5f),.5f);u(t,ob,SCHALE);
  u(t,std::max(ei0-.32f,fabsf(o.y+.15f)-.5f),KIEFER);u(t,std::max(ei0+.7f,fabsf(o.y+.35f)-.35f),ZUNGE);
  float uk=std::max(ell(un-V{0,.4f,4.7f},{4.5f,3.4f,6.2f}),un.y+.7f);u(t,uk,KIEFER);u(t,std::max(ell(un-V{0,.4f,4.7f},{4.5f,3.4f,6.2f})-.28f,fabsf(un.y+.8f)-.42f),KIEFER);
  u(t,ell(un-V{0,-.5f,4.6f},{3.4f,.8f,4.7f}),DUNKEL);u(t,smin(ell(un-V{0,.1f,4.2f},{1.9f,.75f,3.8f}),ell(us-V{.7f,.15f,7.0f},{1.0f,.6f,1.4f}),.6f),ZUNGE);
  for(int i=0;i<7;i++){float a=i*.40f;V b{sinf(a)*4.25f,-.45f,5.2f+cosf(a)*6.1f};u(t,kegel(os,b,b+V{sinf(a)*.25f,-1.9f-(i==2?.8f:0),cosf(a)*.25f},.72f,.08f),ZAHN);float c=a+.2f;V d{sinf(c)*3.95f,-.7f,4.7f+cosf(c)*5.6f};u(t,kegel(us,d,d+V{sinf(c)*.2f,1.9f+(i==1?.8f:0),cosf(c)*.2f},.66f,.08f),ZAHN);}
  auge(t,os,{3.15f,4.0f,2.7f},{.5f,.1f,1},1.25f,.45f,SCHALE,.25f,.5f);
  // Maehne: Buesche in zwei Kraenzen
  u(t,ell(p-V{0,6.4f,-3.8f},{3.9f,4.2f,3.0f}),MAEHNE);
  for(int k=0;k<3;k++)for(int i=0;i<6;i++){float a=.15f+i*.53f+k*.22f,R=3.5f-k*.85f;V d{sinf(a),cosf(a),0};V b=V{0,6.4f,-3.0f-k*1.4f}+d*R;V m=b+d*(1.9f)+V{0,.5f,-1.2f};V e=m+d*.9f+V{0,-.9f,-1.9f};u(t,seil(s,b,m,e,1.05f,.95f,.12f),MAEHNE);}
  for(int g=-1;g<=1;g+=2){V f{g*2.3f,0,-.6f+g*.5f};u(t,kegel(p,{g*2.0f,4.5f,-1},f+V{0,1.4f,0},1.5f,1.0f),BEIN);u(t,fuss(p,f,g*.3f,1.12f),BEIN);for(int i=-1;i<=1;i++){V c=f+V{g*.5f+i*.95f,.75f,2.8f-.25f*abs(i)};u(t,kegel(p,c,c+V{0,-.3f,.9f},.5f,.12f),KRALLE);}}
  return t;}
static Tr popo(V p,int ph){Tr t{1e9f,0};u(t,std::max(ell(p-V{0,1.6f,0},{5.6f,2.1f,4.6f}),-p.y),ERDE);
  float kn=ell(p-V{0,4.6f,0},{3.9f,4.2f,3.5f});u(t,kn,KERN);
  // Blaetter aussen
  for(int g=-1;g<=1;g+=2){float o=ph?.8f:0;for(int k=0;k<2;k++){float z=k?-1.6f:1.7f,w=k?.75f:1.f;V a{g*2.6f,1.2f,z},m{g*(5.3f+o*.2f)*w,3.0f,z*1.1f},e{g*(5.7f+o*(g>0?1:-.6f))*w,6.6f+k*1.5f,z*.8f};u(t,seil(p,a,m,e,1.5f,1.45f,.35f,1.f),BLATT);}}
  // Vorderrippe
  u(t,seil(p,{0,.9f,3.3f},{-.1f,3.6f,4.1f},{0,6.6f,3.0f},1.25f,1.2f,.95f,.6f),FUEHL);
  for(int g=-1;g<=1;g+=2)u(t,seil(p,{g*2.1f,1.1f,2.9f},{g*2.6f,3.6f,3.3f},{g*1.9f,6.2f,2.5f},.9f,.95f,.5f,.6f),BLATT);
  // Auge in der Mitte
  auge(t,p,{0,8.0f,1.3f},{ph?.12f:-.12f,.0f,1},1.75f,.62f,BLATT,.45f,0,AUGE);
  // Fuehler
  struct F{V a,m,b,c;};static const F A[2][5]={
   {{{-1.6f,7.8f,-.2f},{-3.2f,10.9f,0},{-5.4f,11.4f,.3f},{-6.4f,9.7f,.6f}},{{1.7f,7.8f,-.2f},{3.1f,10.8f,-.2f},{4.9f,12.0f,0},{6.2f,11.2f,.5f}},{{.2f,8.4f,-1.3f},{.3f,11.4f,-1.6f},{1.0f,13.0f,-1.2f},{2.2f,13.2f,-.8f}},{{-3.0f,5.8f,1.3f},{-4.8f,7.8f,1.8f},{-6.2f,7.3f,2.1f},{-6.5f,6.0f,2.3f}},{{3.0f,5.8f,1.3f},{4.6f,7.6f,1.8f},{6.1f,7.6f,2.1f},{6.6f,6.4f,2.3f}}},
   {{{-1.6f,7.8f,-.2f},{-3.3f,10.0f,0},{-5.2f,11.9f,.0f},{-6.5f,12.8f,.2f}},{{1.7f,7.8f,-.2f},{3.7f,9.6f,-.2f},{4.3f,11.8f,0},{4.2f,13.8f,-.2f}},{{.2f,8.4f,-1.3f},{-.1f,10.8f,-1.6f},{-.6f,12.4f,-1.2f},{-1.7f,13.0f,-.8f}},{{-3.0f,5.8f,1.3f},{-4.8f,6.9f,1.8f},{-6.2f,8.3f,2.1f},{-6.6f,9.5f,2.2f}},{{3.0f,5.8f,1.3f},{4.8f,6.8f,1.8f},{6.2f,7.9f,2.1f},{6.7f,9.2f,2.2f}}}};
  for(int i=0;i<5;i++){const F&f=A[ph][i];float r=i<3?1.0f:.8f;u(t,smin(kegel(p,f.a,f.m,r,r*.95f),kegel(p,f.m,f.b,r*.95f,r*.85f),.5f),FUEHL);u(t,seil(p,f.m+(f.b-f.m)*.7f,f.b,f.c,r*.7f,r*.88f,r*.55f),FUEHL);u(t,len(p-f.c)-r*.82f,SPITZE);}
  return t;}
static Tr hund(V p,bool oese){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);const float R=6.75f;
  float k=len(p)-R;V m=rx(p,.10f);V q=m-V{0,-2.1f,3.4f};float wi=.16f*m.x*m.x-.6f; // Maul: Keil mit laechelndem Rand
  float maul=std::max(std::max((m.y+1.0f-.06f*m.x*m.x)*.9f,-(m.y+5.0f-.20f*m.x*m.x)*.8f),1.6f-m.z);k=std::max(k,-maul);
  float naht=fabsf(p.z+1.2f);k+=.22f*ss(.34f,.10f,naht);u(t,k,KUGEL);
  u(t,len(p-V{0,-.6f,-.2f})-5.3f,DUNKEL);u(t,ell(p-V{0,-4.0f,3.6f},{2.7f,1.1f,2.6f}),ZUNGE);
  for(int i=0;i<4;i++){float a=.18f+i*.29f;V o{sinf(a)*6.1f,-1.05f+.06f*sinf(a)*sinf(a)*36,cosf(a)*6.1f};u(t,kegel(s,o+V{0,.4f,0},o+V{-.05f,-1.75f,.1f},.95f,.10f),ZAHN);
    float b=a*.9f-.02f;V w{sinf(b)*5.6f,-4.9f+.17f*sinf(b)*sinf(b)*31,cosf(b)*4.6f};u(t,kegel(s,w+V{0,-.4f,0},w+V{0,1.6f,.35f},.85f,.10f),ZAHN);}
  auge(t,s,{2.45f,2.1f,5.0f},{.02f,.0f,1},1.75f,.62f,KUGEL,.22f,.55f,ROT);
  for(float a:{.5f,1.35f,2.2f,2.9f})u(t,len(s-V{sinf(a)*6.6f,cosf(a)*6.6f,-2.6f})-.5f,NIETE);
  u(t,std::max(len(V{p.x,p.y,0})-2.0f,fabsf(p.z+6.5f)-.5f),NIETE);if(oese){V r=p-V{0,0,-7.6f};float a=sqrtf(r.x*r.x+r.y*r.y)-1.25f;u(t,sqrtf(a*a+r.z*r.z)-.5f,NIETE);}
  return t;}
static Tr glied(V p){Tr t{1e9f,0};u(t,len(p)-2.35f,EISEN);V s=p;for(int i=0;i<8;i++){float a=i*.7854f;V d{sinf(a),cosf(a),.0f};u(t,kegel(p,d*2.0f,d*3.45f,.85f,.12f),DORN);}u(t,ring(rx(p,1.5708f),1.9f,.45f),DORN);u(t,ell(p-V{0,0,2.3f},{.8f,.8f,.5f}),DORN);return t;}
int main(int c,char**v){Bau B;B.F.pal=PAL;B.F.st=ST;
  B.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==KUGEL){float r=1-cl(n.y*.352f+n.z*.936f,0,1);ueber(q,7,6,.6f*ss(.7f,.95f,r),1.1f,.95f*ss(.55f,.72f,r));ueber(q,6,1,.35f,1.0f,.85f*ei(n.x,n.y,-.40f,.72f,.20f,.12f,.05f));}
    if(q.m==SCHALE){V o=p;float f=sinf(o.x*3.3f+1)*sinf(o.y*3.1f+.5f)*sinf(o.z*3.0f);ueber(q,4,3,.55f,.95f,.65f*ss(.35f,.6f,f)*(o.y>6));}
    if(q.m==MAEHNE){float a=sinf(atan2f(p.x,p.y-6.4f)*24+p.z*1.5f);ueber(q,7,5,.25f,.75f,.4f*ss(.45f,.9f,a));}
    if(q.m==FUEHL&&g==2){ueber(q,3,5,.25f,.75f,.5f*ss(.55f,.9f,sinf(p.y*4.2f)));}
    if(q.m==BLATT&&g==2){ueber(q,1,6,.4f,1,.7f*ss(5.4f,7.f,p.y+.0f)*ss(5.2f,5.8f,fabsf(p.x)));}
    if(q.m==BEIN)ueber(q,3,5,.3f,.75f,.5f*ss(.5f,.9f,sinf(p.y*5)));};
  auto D=[&](const char*n,float auf,float y,float ox,float oy,float pi=0,float sc=.98f){B.bild(n,[=](V p){return drache(p,auf);},y,ox,oy,24,24,sc,pi);};
  D("D0",.0f,-.95f,1.2f,-8.0f);D("D1",.72f,-.95f,1.5f,-8.9f,0,.95f);D("D2",0,-1.95f,.6f,-8.6f,-.30f);D("D3",.62f,-1.7f,-1.1f,-9.3f,-.16f,.93f);
  for(int i=0;i<2;i++)B.bild(i?"P1":"P0",[=](V p){return popo(p,i);},0,0,-6.1f,16,16,.95f,0,0,2);
  auto H=[&](const char*n,float y){B.bild(n,[=](V p){return hund(p,y>3);},y,0,0,16,16,1.06f,-.12f);};H("H0",0);H("H1",-.45f);H("H2",-.8f);H("H3",-1.35f);H("H4",3.1416f);
  B.bild("G",[](V p){return glied(p);},0,0,0,8,8,.98f,-KAM);
  alle(B.F,v[1]);}
