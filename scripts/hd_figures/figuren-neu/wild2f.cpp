// Pokey (039): Kopf und Koerperkugel je normal und gestaucht; Stachelwalze senkrecht und waagerecht (039)
#include "wild2.h"
enum{HAUT=A0,KERBE,DORN,OHR,BLUETE,WALZE,RING,KAPPE,NABE,ACHSE,STAHL};
static const float PAL[16][3]={{0},{255,255,255},{164,65,16},{41,156,41},{115,222,189},{41,41,41},{255,156,74},{205,106,41}};
static const Stoff ST[32]={{5,5,0,0,1,1,0},{1,6,.2f,0,.88f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.1f,.4f,.8f,1,0},{},{},{},
 {7,6,.0f,.85f,.55f,1.06f,.5f},{2,7,.0f,.5f,.6f,1,.1f},{6,1,.3f,1,.8f,1.03f,.4f},{3,4,.0f,.45f,.6f,1.08f,.3f},{4,1,.0f,.4f,.7f,1.03f,.3f},{7,6,.0f,.80f,.5f,1.05f,.6f},{2,7,.0f,.6f,.6f,1.05f,.5f},{5,1,.0f,.18f,.8f,1.f,.7f},{6,1,.0f,.65f,.7f,1.05f,.9f},{4,1,.0f,.3f,.6f,1.03f,.8f},{4,1,.35f,1.f,.7f,1.05f,1}};
static Tr kugel(V p,float hx,float hy,bool stich){Tr t{1e9f,0};float w=atan2f(p.x,p.z);float r=fabsf(sinf(w*4+.0f));float e=ell(p,{hx,hy,hx*.92f});float f=e+.36f*ss(.34f,0,r)*ss(1.02f,.75f,fabsf(p.y)/hy);u(t,f,HAUT);u(t,e+.33f,KERBE);
  if(stich)for(int j=-1;j<=1;j++)for(int i=0;i<8;i++){float a=(i+.5f)*.7854f+(j?0:0),h=j*.62f;V n{sinf(a)*cosf(h),sinf(h),cosf(a)*cosf(h)};V b{n.x*hx,n.y*hy,n.z*hx*.92f};if(fabsf(p.x-b.x)+fabsf(p.y-b.y)+fabsf(p.z-b.z)<5)u(t,kegel(p,b-n*.3f,b+n*1.0f,.42f,.06f),DORN);}
  return t;}
static Tr kopfP(V p,float hx,float hy,float oh){Tr t=kugel(p,hx,hy,false);V s=p;s.x=fabsf(p.x);
  auge(t,s,{1.95f,.35f,hx*.92f-1.35f},{-.05f,.0f,1},1.55f,.60f,HAUT,.25f,.75f);
  // Maul mit Zaehnen
  V m=p-V{0,-hy*.52f,hx*.80f};float mu=std::max(ell(m,{2.5f,.95f,1.6f}),m.y-.45f+.10f*m.x*m.x);u(t,mu,DUNKEL);for(int i=-1;i<=1;i+=2)u(t,kegel(p,{i*1.3f,-hy*.52f+.45f,hx*.80f+1.35f},{i*1.3f,-hy*.52f-.45f,hx*.80f+1.45f},.45f,.08f),WEISS);
  // Hoerner mit gruenen Bluetenkelchen
  V a{2.7f,hy*.72f,0},b{4.0f,hy+oh*.55f,0},c{5.5f,hy+oh,0};u(t,seil(s,a,b,c,1.45f,1.15f,.95f,.7f),HAUT);V n=norm(c-b);
  for(int i=0;i<5;i++){float g=i*1.2566f;V x{cosf(g)*n.y,-cosf(g)*n.x,sinf(g)};V q=c+n*.7f+x*.85f;u(t,kegel(s,c,q+n*.6f,.75f,.55f),OHR);}u(t,len(s-c-n*.95f)-.62f,BLUETE);
  for(int i=-1;i<=1;i++)u(t,kegel(p,{i*1.3f,hy*.93f,.3f},{i*1.7f,hy+1.3f-.3f*abs(i),.2f},.5f,.06f),DORN);
  return t;}
static Tr walze(V p,bool ende){Tr t{1e9f,0}; // Achse y (Bildebene), Periode 8, Stachelkraenze bei y=-4+8k; Bild 16 x 32, Walze ab y<8
  float r=sqrtf(p.x*p.x+p.z*p.z),y=p.y;float yy=y-8*floorf(y/8)-4;float w=atan2f(p.x,p.z);
  float oben=9.0f;float k=std::max(r-4.75f+.10f*cosf(w*14),y-oben);k=std::max(k,r-4.75f+std::max(0.f,y-oben+.8f));u(t,k*.9f,WALZE);
  u(t,std::max(r-5.05f,std::max(fabsf(fabsf(yy)-4.0f)-.42f,y-oben)),RING);
  if(y<oben+1){for(int i=0;i<6;i++){float a=i*1.0472f+1.5708f;V n{sinf(a),0,cosf(a)};V q{p.x,yy,p.z};u(t,kegel(q,n*4.7f,n*7.1f,.85f,.07f),STAHL);u(t,ell(q-n*4.7f,{1.25f,1.25f,1.25f}),RING);}}
  if(ende){u(t,kegel(p,{0,8,0},{0,12,0},1.0f,1.0f),ACHSE);float c=std::max(r-4.9f,fabsf(y-13.0f)-2.1f)-.0f;c=std::max(c,r-4.9f+std::max(0.f,fabsf(y-13.0f)-1.5f));u(t,c*.9f,KAPPE);u(t,std::max(r-5.15f,fabsf(y-13.0f)-.95f),NABE);}
  return t;}
int main(int c,char**v){Bau B;B.F.pal=PAL;B.F.st=ST;
  B.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==HAUT){float f=sinf(p.x*3.7f+1)*sinf(p.y*3.3f)*sinf(p.z*3.1f+.5f);ueber(q,7,2,.5f,.95f,.55f*ss(.35f,.6f,f));}
    if(q.m==WALZE){float f=sinf(atan2f(p.x,p.z)*5+sinf(p.y*.785398f*2)*.7f);ueber(q,7,2,.55f,.85f,.4f*ss(.75f,.97f,f));}};
  const float P=-KAM*.5f;
  B.bild("K0",[](V p){return kopfP(p,6.3f,4.6f,2.9f);},0,0,-1.9f,16,16,.97f,P*.4f);B.bild("K1",[](V p){return kopfP(p,5.5f,5.5f,3.4f);},0,0,-2.2f,16,16,.95f,P*.4f);
  B.bild("R0",[](V p){return kugel(p,6.6f,4.7f,true);},0,0,-.6f,16,16,1,P);B.bild("R1",[](V p){return kugel(p,5.9f,5.9f,true);},0,0,-.0f,16,16,1,P);
  // Walze: Kippung der Kamera aufheben; x-Mitte 8.4 Punkte
  B.bild("W",[](V p){return walze(p,true);},0,.4f,0,16,32,1,-KAM);
  B.bild("Q",[](V p){V q=rx(p,KAM);return walze(rz(q,-1.5708f),true);},0,0,.0f,32,16,1);
  alle(B.F,v[1]);}
