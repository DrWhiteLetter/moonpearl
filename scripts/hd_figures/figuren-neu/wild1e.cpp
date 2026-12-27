// Zora (Kopf im Wasser, laufend), Zorakoenig, Swamola
#include "wild1_h.h"
enum{N_,HAUT,HELL,LIP,RACH,ZAHN,AUG,FLO,KAMM,SCH,KRAL};
static const St ZO={{5,5,0,0,1,1,0},{3,4,.05f,.72f,.58f,1.04f,.9f},{6,1,.35f,.95f,.75f,1.03f,.3f},{2,7,.05f,.85f,.65f,1.06f,1.1f},{5,2,.1f,.3f,.7f,1,0},{1,1,0,0,.82f,1.02f,.3f},{1,1,0,0,.8f,1,.5f},{7,6,.0f,1,.65f,1.06f,.4f},{2,7,.0f,.9f,.65f,1.08f,.5f},{1,4,.35f,.0f,.85f,1.03f,0},{1,6,.3f,0,.8f,1,.3f}};
static const St KO={{5,5,0,0,1,1,0},{3,4,.05f,.62f,.55f,1.03f,1.0f},{4,1,.05f,.5f,.75f,1.03f,.6f},{2,7,.15f,1,.65f,1.08f,1.1f},{5,2,.05f,.25f,.6f,1,0},{1,1,0,0,.82f,1.02f,.4f},{1,1,0,0,.8f,1,.5f},{7,6,.0f,1,.65f,1.05f,.4f},{2,6,.25f,.95f,.65f,1.05f,.5f},{1,4,.35f,.0f,.85f,1.03f,0},{1,4,.2f,0,.8f,1,.3f}};
static float faecher(V p,V b,std::initializer_list<V>T,float r,float tief=.55f){const V*t=T.begin();int n=T.size();float d=1e9f;for(int i=0;i<n;i++)d=smin(d,kegel(p,b,b+t[i],r,r*.34f),.12f);
  for(int i=0;i+1<n;i++){V m=(t[i]+t[i+1])*(.5f*tief);d=smin(d,kegel(p,b,b+m,r*.7f,r*.55f)+.10f,.3f);}return d;}
static void zkopf(Tr&t,V p,int offen,bool gischt){V s=p;s.x=fabsf(p.x);float y0=gischt?.6f:.2f;V o=p-V{0,y0,0};V q=s-V{0,y0,0};
  float k=smin(eb(o,{0,.9f,0},4.9f,4.9f,4.6f),eb(o,{0,-3.0f,1.0f},5.2f,3.4f,4.3f),1.4f);k=smin(k,eb(q,{2.3f,2.6f,2.9f},1.9f,1.9f,1.7f),.6f);u(t,k,HAUT);
  // Lippen und Rachen
  V m=o-V{0,offen?-3.1f:-3.0f,4.6f};float w=offen?1.0f:.78f;V e{m.x*w,m.y*(offen?1.05f:1.9f)+(offen?0:.12f*m.x*m.x*.35f),m.z};float R=offen?3.0f:2.7f;float li=sqrtf(powf(sqrtf(e.x*e.x+e.y*e.y)-R,2)*.8f+e.z*e.z)-.95f;u(t,li*.62f,LIP);
  u(t,eb(o,{0,offen?-3.1f:-3.0f,4.1f},offen?3.0f:3.4f,offen?2.8f:1.3f,.9f),RACH);
  if(offen){for(int i=0;i<2;i++){u(t,kegel(q,{.7f+i*1.25f,-1.0f-.35f*i,4.9f},{.7f+i*1.15f,-2.3f-.35f*i,5.1f},.55f,.12f),ZAHN);}u(t,kegel(q,{1.7f,-5.3f,5.0f},{1.6f,-4.0f,5.2f},.55f,.12f),ZAHN);}
  else for(int i=0;i<3;i++)u(t,kegel(q,{.55f+i*1.05f,-2.2f-.1f*i,4.9f},{.55f+i*1.0f,-3.5f-.05f*i,5.2f},.52f,.14f),ZAHN);
  u(t,eb(q,{2.35f,2.35f,4.1f},1.6f,1.7f,1.0f),AUG);
  // Kiemenflossen
  float f=faecher(q,{4.3f,1.6f,-.4f},{{1.6f,4.6f,.2f},{2.9f,3.2f,.2f},{3.2f,1.2f,.2f},{2.8f,-1.0f,.2f}},.85f);u(t,f,FLO);
  // Scheitelkamm
  float c=std::max(eb(p,{0,y0+4.4f,.4f},.95f,2.8f,4.4f),-1e3f)+.14f*sinf(p.z*2.6f+p.y*2);u(t,c,KAMM);
  if(gischt){for(int i=0;i<7;i++){float x=-6.6f+i*2.2f;u(t,ku(p,{x,-6.35f+.5f*fabsf(sinf(i*2.1f)),2.8f+.8f*sinf(i*1.3f)},.95f+.25f*sinf(i*2.7f)),SCH);}}}
static Tr zhint(V p){TR;V s=p;s.x=fabsf(p.x);float k=smin(eb(p,{0,.8f,0},4.9f,5.2f,4.6f),eb(p,{0,-3.2f,0},5.0f,3.3f,4.2f),1.4f);u(t,k,HAUT);u(t,faecher(s,{4.1f,1.4f,.3f},{{1.6f,4.8f,.2f},{2.9f,3.2f,.2f},{3.3f,.8f,.2f},{2.9f,-1.8f,.2f}},.85f),FLO);
  float c=1e9f;for(int i=0;i<5;i++){float y=5.4f-i*2.4f;c=smin(c,kegel(p,{0,y-.9f,5.0f-fabsf(y-1.0f)*.22f},{0,y+1.0f,5.3f-fabsf(y-1.0f)*.22f},1.05f,.55f),.4f);}u(t,c,KAMM);
  for(int i=0;i<3;i++)u(t,kegel(s,{1.9f,2.4f-i*2.0f,4.2f-.2f*i},{3.0f,1.9f-i*2.0f,3.6f-.2f*i},.5f,.3f)+.05f,HAUT);return t;}
static Tr zseit(V p){TR;auto Q=[](float x,float y,float z=0){return P(x,y,z);}; // Blick nach links
  float k=smin(eb(p,Q(8.6f,6.8f),5.0f,5.3f,4.6f),eb(p,Q(6.8f,10.8f,.4f),4.6f,3.5f,4.0f),1.4f);k=smin(k,eb(p,Q(4.9f,5.0f,2.0f),2.0f,2.0f,2.0f),.7f);u(t,k,HAUT);
  // Maul im Profil
  u(t,smin(kegel(p,Q(2.6f,9.2f,2.6f),Q(7.2f,10.1f,5.0f),1.15f,.75f),ku(p,Q(2.5f,9.2f,2.0f),1.2f),.4f),LIP);u(t,smin(kegel(p,Q(3.0f,12.0f,2.6f),Q(7.2f,10.9f,5.0f),1.1f,.7f),ku(p,Q(2.9f,12.0f,2.0f),1.15f),.4f),LIP);u(t,eb(p,Q(4.6f,10.6f,3.4f),2.6f,.95f,1.5f),RACH);for(int i=0;i<3;i++)u(t,kegel(p,Q(2.7f+i*1.35f,9.9f,3.9f+i*.6f),Q(2.8f+i*1.3f,11.2f,4.0f+i*.6f),.45f,.12f),ZAHN);
  u(t,eb(p,Q(4.9f,5.0f,3.5f),1.5f,1.7f,1.0f),AUG);
  u(t,faecher(p,Q(9.6f,8.0f,4.0f),{{3.4f,4.4f,-.8f},{4.9f,2.2f,-1.0f},{5.0f,-.4f,-1.0f},{3.6f,-3.0f,-.8f}},.95f),FLO);
  float c=1e9f;static const float C[][3]={{5.4f,2.0f,-.5f},{8.0f,1.2f,.2f},{10.8f,2.2f,.8f},{12.8f,4.4f,1.0f}};for(auto&a:C)c=smin(c,kegel(p,Q(a[0]+.3f,a[1]+1.6f,.3f),Q(a[0]+a[2],a[1]-.5f,.3f),1.0f,.4f),.5f);u(t,c,KAMM);return t;}
static Tr zleib(V p,int art){TR;V s=p;s.x=fabsf(p.x);auto Q=[](float x,float y,float z=0){return P(x,y,z);};
  if(art<2){bool h=art==1;float b=smin(eb(p,{0,2.6f,0},3.9f,3.6f,3.0f),eb(p,{0,-.8f,0},3.3f,2.6f,2.8f),1.0f);u(t,b,HAUT);if(!h)u(t,smin(eb(p,{0,2.0f,1.5f},2.5f,3.2f,2.0f),eb(p,{0,-.6f,1.5f},2.2f,2.0f,1.7f),.5f),HELL);
    // Arme mit Flossensaum
    float hb=h?.8f:0;u(t,kette(s,{V{3.2f,3.6f,.2f},V{5.6f,1.6f,.8f},V{6.0f,3.6f+hb,2.0f}},1.15f,.85f),HAUT);u(t,faecher(s,{5.6f,1.6f,.4f},{{1.6f,-.6f,-.3f},{1.2f,-1.9f,-.3f}},.55f),FLO);for(int i=-1;i<=1;i++)u(t,kegel(s,{6.0f,4.0f+hb,2.1f},{6.1f+i*.75f,5.3f+hb,2.3f},.48f,.18f),KRAL);
    // Beine: Schrittstellung
    for(int g=-1;g<=1;g+=2){float l=g<0?-.6f:.9f;V f{g*2.8f,-4.3f+l,1.2f+(g<0?.8f:-.4f)};u(t,kegel(p,{g*1.7f,-1.2f,.2f},f,1.5f,.95f),HAUT);float fu=1e9f;for(int i=-1;i<=1;i++)fu=smin(fu,kegel(p,f,f+V{g*.5f+i*1.0f,-.95f,1.0f},.75f,.38f),.4f);u(t,fu,FLO);}
    if(h){u(t,smin(kegel(p,{0,-1.4f,2.4f},{.5f,-4.2f,3.2f},1.5f,.8f),1e9f,.1f),HAUT);u(t,faecher(p,{.5f,-4.0f,3.4f},{{-1.5f,-2.2f,.3f},{.2f,-2.9f,.3f},{1.7f,-2.0f,.3f}},.7f),KAMM);for(int i=0;i<2;i++)u(t,kegel(p,{0,3.6f-i*2.4f,2.7f},{0,2.0f-i*2.4f,3.6f},.9f,.35f),KAMM);}
    u(t,std::max(b-.25f,fabsf(p.y+1.7f)-.45f)*.85f,KAMM);return t;}
  float d=art==3?1:0; // seitlich nach links
  float b=smin(eb(p,Q(6.6f,5.4f),3.5f,3.7f,2.9f),eb(p,Q(8.6f,8.6f),3.2f,2.4f,2.7f),1.2f);b=smin(b,kette(p,{Q(10.0f,8.6f),Q(12.2f,8.2f,-.2f),Q(13.4f,6.0f-d*.5f,-.2f)},1.6f,.8f),.8f);u(t,b,HAUT);u(t,eb(p,Q(5.0f,6.6f,1.1f),2.4f,3.0f,2.1f),HELL);
  u(t,faecher(p,Q(13.4f,6.2f-d*.5f,.2f),{{-.9f,2.6f,.2f},{.7f,2.9f,.2f},{1.7f,1.3f,.2f}},.7f),KAMM);
  u(t,kette(p,{Q(7.0f,5.0f,2.4f),Q(5.4f+d*.8f,7.8f,3.2f),Q(2.9f+d*.6f,6.9f-d*.6f,3.4f)},1.1f,.8f),HAUT);for(int i=-1;i<=1;i++)u(t,kegel(p,Q(2.9f+d*.6f,6.9f-d*.6f,3.4f),Q(1.5f+d*.6f,6.7f-d*.6f+i*.75f,3.5f),.45f,.17f),KRAL);
  for(int g=0;g<2;g++){float v=(g?1:-1)*(d?-2.2f:1.4f);V f=Q(7.4f+v,12.9f-(v>0?.7f:0),g?2.0f:-.8f);u(t,smin(kegel(p,Q(8.0f+v*.2f,9.4f,g?1.4f:-.6f),f+V{.3f,.6f,0},1.65f,1.0f),1e9f,.1f),HAUT);float fu=1e9f;for(int i=-1;i<=1;i++)fu=smin(fu,kegel(p,f,f+V{-2.0f,-.5f+i*.35f,.4f+i*.7f},.8f,.38f),.4f);u(t,fu,FLO);}
  u(t,std::max(b-.25f,fabsf((p.x-.5f)*.35f+p.y+.9f)-.45f)*.85f,KAMM);return t;}
static void zd(Probe&q,V p,V n,float k,float ay,float ax,int art,int offen=0){
  if(offen&&(q.m==HAUT||q.m==RACH)){float r=ei(p.x,p.y,0,-2.5f,2.75f,2.6f,.1f)*(p.z>2);ueber(q,5,2,.25f,.75f,r);ueber(q,7,4,.3f,1,r*ei(p.x,p.y,0,-4.3f,1.7f,.9f));} // art 0 vorn, 1 seitlich
  if(q.m==AUG){if(art==0)for(int s=-1;s<=1;s+=2)auge(q,p,{s*ax,ay,1.45f,1.5f,2,-s*.3f,-.1f,.42f,.58f});else auge(q,p,{ax,ay,1.4f,1.55f,2,-.4f,-.1f,-.40f,.58f},99);}
  if(q.m==HAUT){float sh=sinf(p.x*3.4f+(int(floorf(p.y*1.5f+40))&1)*1.57f);float yy=p.y*1.5f+40-floorf(p.y*1.5f+40);float c=fabsf(yy-.35f-.35f*sh*sh);ueber(q,3,5,.35f,.85f,.38f*ss(.20f,.06f,c)*ss(1.0f,3.0f,p.y+3)); }
  if(q.m==FLO)ueber(q,2,7,.3f,.9f,.25f*ss(.4f,.9f,sinf(p.y*3+p.x*2)));if(q.m==HELL)ueber(q,6,7,.3f,.9f,.5f*ss(.25f,.1f,fabsf(sinf(p.y*2.4f))));}
// ---- Zorakoenig 32x32 ----
static Tr koenig(V p,int m){TR;V s=p;s.x=fabsf(p.x);bool of=m>0;float ey=of?10.4f:1.8f; // Augenhoehe
  float k=smin(eb(p,{0,ey-(of?2.4f:1.6f),0},9.4f,of?6.0f:7.2f,7.4f),eb(p,{0,of?-4.0f:-5.0f,.6f},10.2f,of?9.6f:7.6f,6.4f),2.4f);k=smin(k,eb(s,{4.4f,ey+.4f,4.6f},3.4f,3.2f,2.8f),1.0f);k=smin(k,kegel(s,{1.6f,ey+(of?2.6f:3.6f),4.0f},{7.6f,ey+(of?2.8f:4.0f),2.6f},1.3f,1.0f),.8f);u(t,k,HAUT);
  // Krone aus Stacheln mit Haut
  float ky=of?13.0f:7.0f;float kr=1e9f;for(int i=0;i<3;i++){float h=(of?2.6f:8.0f)-i*(of?.6f:1.9f);kr=smin(kr,kegel(s,{i*2.3f,ky-i*.7f,1.8f},{i*2.9f,ky+h,.8f},1.25f,.35f),.3f);if(i)kr=smin(kr,kegel(s,{i*2.3f-1.2f,ky-i*.5f,1.6f},{i*2.9f-1.4f,ky+h*.5f,1.0f},1.1f,.7f),.4f);}u(t,kr,KAMM);
  // Ohrflossen
  V b{7.6f,ey-1.4f,-.4f};float dy=of?-5.4f:3.4f;u(t,faecher(s,b,{{4.2f,8.0f+dy*.8f,.4f},{7.2f,5.4f+dy*.7f,.4f},{7.6f,1.6f+dy*.6f,.4f},{6.4f,-2.0f+dy*.5f,.4f},{4.6f,-4.6f+dy*.3f,.4f}},1.45f,.68f),FLO);
  // Augen
  u(t,eb(s,{4.4f,ey+.1f,6.4f},2.7f,2.1f,1.8f),AUG);
  float lid=std::max(eb(s,{4.4f,ey+.1f,6.4f},3.1f,2.5f,2.2f),-(p.y-ey-(m==2?-1.0f:.75f)-.30f*(s.x-4.4f)));u(t,lid,HAUT);
  // Lippen
  float ly=of?-5.2f:-5.6f;V o=p-V{0,ly,7.2f};float R=of?6.0f:6.6f;V e{o.x*(of?.80f:.80f),o.y*(of?1.0f:2.7f)+(of?0:.035f*o.x*o.x),o.z};float li=sqrtf(powf(sqrtf(e.x*e.x+e.y*e.y)-R,2)*(of?1:.55f)+e.z*e.z*.8f)-(of?1.65f:2.1f);
  if(of){u(t,li*.8f,LIP);u(t,eb(p,{0,ly,6.4f},7.0f,5.8f,1.4f),RACH);u(t,smin(eb(s,{1.7f,ly-3.6f,7.0f},2.4f,1.7f,1.2f),1e9f,.1f),KAMM);
    for(int i=0;i<4;i++)u(t,kegel(s,{.95f+i*1.55f,ly+4.7f-.28f*i*i,7.8f},{.95f+i*1.4f,ly+(i==2?1.6f:3.0f)-.28f*i*i,8.2f},.75f,.14f),ZAHN);u(t,kegel(s,{4.6f,ly-4.2f,7.9f},{4.3f,ly-1.2f,8.3f},1.05f,.15f),ZAHN);}
  else{float ob=smin(kegel(s,{0,ly+1.0f,8.0f},{5.2f,ly+.3f,6.6f},2.0f,1.7f),kegel(s,{5.2f,ly+.3f,6.6f},{8.4f,ly-1.7f,4.4f},1.7f,1.0f),.6f),un=smin(kegel(s,{0,ly-2.0f,7.6f},{4.6f,ly-2.2f,6.4f},1.9f,1.6f),kegel(s,{4.6f,ly-2.2f,6.4f},{8.0f,ly-2.4f,4.4f},1.6f,.9f),.6f);u(t,ob,LIP);u(t,un,LIP);u(t,kegel(s,{3.9f,ly-1.0f,8.0f},{4.0f,ly-4.0f,8.8f},1.05f,.15f),ZAHN);u(t,kegel(s,{1.4f,ly-.9f,8.8f},{1.4f,ly-2.3f,9.4f},.7f,.15f),ZAHN);}
  // Arme auf dem Wasserrand
  float ar=smin(eb(s,{9.6f,-7.0f,3.0f},3.4f,3.6f,3.0f),kegel(s,{10.0f,-8.0f,4.4f},{8.6f,-11.0f,6.6f},2.3f,1.7f),1.0f);u(t,ar,HAUT);for(int i=-1;i<=1;i++)u(t,smin(kegel(s,{8.6f,-10.8f,6.8f},{8.3f+i*1.7f,-12.6f,8.0f},1.05f,.7f),1e9f,.1f),HAUT);for(int i=-1;i<=1;i++)u(t,kegel(s,{8.3f+i*1.75f,-12.5f,8.2f},{8.2f+i*1.9f,-13.8f,8.8f},.6f,.14f),KRAL);
  u(t,smin(kegel(s,{12.0f,-5.4f,2.4f},{14.4f,-4.0f,1.8f},1.0f,.3f),kegel(s,{12.2f,-7.2f,2.4f},{14.6f,-7.2f,1.8f},1.0f,.3f),.6f),FLO);
  // Gischt
  for(int i=0;i<8;i++){float x=.4f+i*1.95f;u(t,ku(s,{x,-13.7f+.9f*fabsf(sinf(i*1.9f+.4f))+(i>5?1.4f:0),5.0f-.3f*i},1.35f+.35f*sinf(i*2.3f)),SCH);}return t;}
static void kd(Probe&q,V p,V n,float k,int m){float ey=m?10.4f:1.8f;V s{fabsf(p.x),p.y,p.z};
  if(q.m==AUG&&s.x<8)for(int g=-1;g<=1;g+=2)auge(q,p,{g*4.4f,ey-.1f,2.4f,1.9f,6,-g*.7f,-.35f,0,.56f});
  if(q.m==HAUT){float r=floorf(p.y*.85f+60),yy=p.y*.85f+60-r,sh=sinf(s.x*2.0f+(int(r)&1)*1.57f);float c=fabsf(yy-.30f-.45f*sh*sh);ueber(q,3,5,.35f,.85f,.42f*ss(.17f,.05f,c)*ss(-10.f,-6.f,p.y));for(auto&w:{V{1.6f,3.4f,.8f},V{6.4f,5.0f,.7f},V{.0f,5.2f,.6f},V{8.0f,1.6f,.6f}}){float a=ei(s.x,p.y,w.x,ey+w.y-.6f,w.z,w.z*.8f);ueber(q,4,1,.25f,mixf(.7f,1,k),.7f*a);}}
  if(q.m==LIP)ueber(q,2,5,.3f,.9f,.45f*ss(.90f,.99f,sinf(s.x*2.6f))*(m==0));if(q.m==LIP&&m){float a=atan2f(s.x,p.y+5.2f);ueber(q,2,5,.25f,.9f,.5f*ss(.93f,.995f,cosf(a*14)));}if(q.m==FLO)ueber(q,2,7,.2f,.95f,.30f*ss(.3f,.9f,sinf(s.x*1.6f+p.y*1.1f)));}
// ---- Swamola (Aufsicht) ----
enum{S_PAN=1,S_KNO,S_KIE,S_GOLD,S_KERN,S_KOP,S_AUG};
static const St SW={{5,5,0,0,1,1,0},{2,6,.15f,.85f,.70f,1.05f,.9f},{3,4,.0f,.6f,.7f,1.1f,.8f},{4,1,.35f,1,.8f,1.03f,.7f},{4,1,.0f,.3f,.7f,1.05f,1.f},{4,1,.0f,.45f,.85f,1.1f,1.4f},{7,6,.0f,.6f,.7f,1.05f,.6f},{3,1,.0f,.3f,.9f,1.15f,1.f}};
static Tr skopf(V p,float w){TR;V o=rz(p,-w);V s=o;s.x=fabsf(o.x); // w=0: Zangen nach oben
  float b=eb(o,{0,-2.0f,0},4.6f,4.0f,3.4f);u(t,b,S_PAN);u(t,std::max(b-.25f,fabsf(o.x)-.42f)*.85f,S_KOP);u(t,smin(kegel(s,{2.6f,-2.6f,2.4f},{3.3f,-4.4f,1.4f},.75f,.4f),1e9f,.1f),S_KNO);
  float h=smin(eb(o,{0,2.4f,.4f},2.5f,2.3f,2.2f),eb(s,{1.4f,2.6f,.6f},1.4f,1.3f,1.3f),.4f);u(t,h,S_KOP);u(t,eb(s,{1.25f,3.3f,1.9f},.7f,.8f,.6f),S_AUG);u(t,kegel(s,{.0f,1.2f,2.4f},{.0f,2.8f,2.4f},.55f,.35f),S_KNO);
  u(t,eb(s,{5.0f,.2f,.2f},1.45f,1.35f,1.3f),S_KNO);u(t,eb(s,{4.1f,1.6f,.6f},1.25f,1.0f,1.1f),S_GOLD);
  float k=smin(kegel(s,{4.2f,2.0f,.6f},{4.9f,4.4f,.8f},1.05f,.95f),kegel(s,{4.9f,4.4f,.8f},{2.5f,6.7f,.9f},.95f,.15f),.6f);k=smin(k,kegel(s,{4.6f,3.2f,.8f},{3.7f,5.4f,.9f},.9f,.5f),.5f);u(t,k,S_KIE);return t;}
static Tr sglied(V p,float R,bool ecken){TR;V o=p-V{0,-.1f,0};float r=len(V{o.x,o.y,0}),a=atan2f(o.y,o.x);float b=ell(o,{R,R,R*.72f})+.06f*cosf(a*8)*ss(R*.4f,R,r);u(t,b,S_PAN);u(t,sqrtf(powf(r-R*.62f,2)+powf(o.z-R*.60f,2))-.22f,S_KOP);
  u(t,eb(o,{0,0,R*.66f},R*.30f,R*.30f,R*.22f),S_KERN);if(ecken){V s{fabsf(o.x),fabsf(o.y),o.z};u(t,smin(eb(s,{R*.58f,R*.58f,R*.38f},.95f,.95f,.8f),kegel(s,{R*.58f,R*.58f,R*.4f},{R*.80f,R*.80f,.8f},.7f,.2f),.4f),S_KNO);}return t;}
static void swd(Probe&q,V p,V n,float k){if(q.m==S_AUG)ueber(q,5,5,0,.7f,.0f);}
static void bauen(){
  for(int o=0;o<2;o++){neu(R_ZORA,ZO,o?"Z1":"Z0",16,16,[=](V p){TR;zkopf(t,p,o,true);return t;},[=](Probe&q,V p,V n,float k,float){zd(q,p,n,k,2.9f,2.35f,0,o);},1);}
  neu(R_ZORA,ZO,"Z2",16,16,[](V p){TR;zkopf(t,p,0,false);return t;},[](Probe&q,V p,V n,float k,float){zd(q,p,n,k,2.5f,2.35f,0);});
  neu(R_ZORA,ZO,"Z3",16,16,zhint,[](Probe&q,V p,V n,float k,float){zd(q,p,n,k,0,0,2);});
  neu(R_ZORA,ZO,"Z4",16,16,zseit,[](Probe&q,V p,V n,float k,float){zd(q,p,n,k,2.9f,-3.15f,1);});
  for(int a=0;a<4;a++)neu(R_ZORA,ZO,(std::string("ZL")+"0123"[a]).c_str(),16,16,[=](V p){return zleib(p,a);},[](Probe&q,V p,V n,float k,float){zd(q,p,n,k,0,0,2);});
  for(int m=0;m<3;m++)neu(R_KOENIG,KO,(std::string("ZK")+"012"[m]).c_str(),32,32,[=](V p){return koenig(p,m);},[=](Probe&q,V p,V n,float k,float){kd(q,p,n,k,m);},1);
  static const float W[]={0,.3927f,.7854f,1.1781f,1.5708f};for(int i=0;i<5;i++)neu(R_WURM,SW,(std::string("W")+"01234"[i]).c_str(),16,16,[=](V p){return skopf(p,W[i]);},[](Probe&q,V p,V n,float k,float){swd(q,p,n,k);},2);
  neu(R_WURM,SW,"G0",16,16,[](V p){return sglied(p,4.45f,true);},[](Probe&q,V p,V n,float k,float){swd(q,p,n,k);},2);
  neu(R_WURM,SW,"G1",16,16,[](V p){return sglied(p,3.6f,false);},[](Probe&q,V p,V n,float k,float){swd(q,p,n,k);},2);
  neu(R_WURM,SW,"G2",16,16,[](V p){return sglied(p,2.55f,false);},[](Probe&q,V p,V n,float k,float){swd(q,p,n,k);},2);
}
HAUPT
