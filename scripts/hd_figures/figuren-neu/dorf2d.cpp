// Bogen 077: Schmiede und Hammer, Haendler, Bombenhaendler, Kroeten, Bombe, Zauberer, Pilzwesen; Froschschmied (021)
#include "dorf2_h.h"
static const float PB[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float PH[16][3]={{0},{255,255,255},{255,148,189},{148,90,16},{197,139,74},{41,41,41},{180,139,238},{123,74,164}};
static const float PM[16][3]={{0},{255,255,255},{164,65,16},{41,156,41},{115,222,189},{41,41,41},{255,156,74},{205,106,41}};
static const float PP[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
enum{N,HAUT,BART,MUETZE,SAUM,HEMD,HOSE,GURT,SCHN,SCHUH,HAND,EISEN,HOLZ,BESCH,FELL,OHR,HORN,BAUCH,PFOTE,TUCH,AUGE,NACHT,GLUT,KUGEL,KAPPE,TUPF,WURZ,LUNTE,ANZ};
typedef Stoff St[ANZ];
static St SB={{5,5,0,0,1,1,0},{3,4,.55f,1,.82f,1.10f,0},{6,1,.45f,1,.70f,1.03f,0},{7,6,.35f,1,.60f,1.08f,0},{6,1,.2f,.8f,.75f,1.05f,0},{2,2,0,0,.55f,1.10f,0},{7,6,.0f,.35f,.50f,1.08f,0},{3,3,0,0,.45f,1.0f,.3f},{4,1,.2f,.7f,.8f,1.1f,1},{3,4,.0f,.35f,.45f,1.0f,.3f},{3,4,.6f,1,.8f,1.1f,0},{5,7,.0f,.10f,.85f,1.35f,.8f},{3,4,.15f,.95f,.6f,1.1f,.2f},{5,6,.3f,.8f,.7f,1.0f,1},{3,4,.05f,.75f,.6f,1.1f,.4f},{3,2,0,.6f,.7f,1,0},{1,1,0,0,.8f,1,0},{4,1,.35f,1,.75f,1.03f,0},{3,4,.2f,.8f,.65f,1.1f,.3f},{7,6,.0f,.4f,.50f,1.08f,0},{1,1,0,0,.75f,1.03f,.5f},{5,5,0,0,1,1,0},{1,1,0,0,1,1,0},{2,1,.0f,.18f,.45f,1.1f,1},{7,6,0,.7f,.45f,1.1f,0},{6,1,0,.6f,.7f,1.05f,0},{3,4,0,1,.6f,1,0},{4,1,.3f,1,.7f,1,0}};
static St SH={{5,5,0,0,1,1,0},{3,4,.2f,.9f,.6f,1.08f,0},{1,1,0,0,.7f,1,0},{},{6,1,.2f,.7f,.75f,1.05f,0},{},{},{7,6,.0f,.5f,.6f,1.05f,0},{4,1,.2f,.7f,.8f,1.1f,1},{},{2,1,.0f,.75f,.75f,1.03f,0},{},{},{},{3,4,.0f,.45f,.50f,1.06f,0},{4,2,.3f,.5f,.65f,.95f,0},{4,1,.6f,1,.8f,1.03f,.3f},{4,4,0,0,.65f,1.1f,0},{2,1,.0f,.7f,.75f,1.03f,0},{7,6,.0f,.85f,.55f,1.08f,0}};
static St SM={{5,5,0,0,1,1,0},{7,6,.0f,.85f,.55f,1.06f,0},{},{},{6,1,.1f,.6f,.75f,1.05f,0},{},{},{7,6,.4f,1,.7f,1.1f,.4f},{6,1,.2f,.7f,.8f,1.1f,1},{2,7,.0f,.6f,.6f,1.1f,.3f},{4,1,.1f,.7f,.7f,1.05f,0},{},{},{},{3,4,.0f,.22f,.45f,1.12f,.2f},{3,4,.2f,.6f,.5f,1,0},{4,1,.0f,.55f,.6f,1.04f,.5f},{4,1,.05f,.50f,.55f,1.03f,.3f},{4,1,.1f,.7f,.7f,1.04f,.3f},{2,7,.1f,.7f,.6f,1.1f,0},{1,1,0,0,.75f,1.03f,.5f},{5,5,0,0,1,1,0},{1,1,0,0,1,1,0},{4,1,.0f,.35f,.6f,1.15f,1},{2,7,.0f,.5f,.6f,1.1f,0}};
static St SP={{5,5,0,0,1,1,0},{3,4,.2f,1,.7f,1.08f,0},{},{7,6,.1f,.7f,.6f,1.1f,0},{2,1,.1f,.6f,.75f,1.04f,0},{7,6,.0f,.45f,.5f,1.08f,0},{},{2,1,0,.4f,.7f,1.05f,.6f},{},{3,4,.0f,.6f,.6f,1.05f,0},{4,1,.0f,.4f,.7f,1.05f,0},{},{},{},{7,6,.0f,.40f,.45f,1.15f,.2f},{},{2,1,.1f,.5f,.7f,1.05f,.4f},{6,2,.1f,.6f,.6f,1.08f,.3f},{4,2,.1f,.5f,.7f,1.05f,0},{},{1,1,0,0,.75f,1.03f,.5f},{5,5,0,0,1,1,0},{1,1,0,0,1,1,0},{3,4,.2f,1,.65f,1.12f,.8f},{7,6,.0f,.75f,.45f,1.05f,0},{6,2,.2f,.8f,.75f,1.08f,0},{3,4,.0f,.65f,.5f,1.05f,0}};
// Zwerg: Fuesse y=0, Kopf bei y=8
static const V ZK{0,8.0f,.5f};static const float ZS=.74f;
struct ZP{V hl,hr;float kn;};
static Tr zwerg(V p,const ZP&P){Tr t{1e9f,0};V q=(p-ZK)*(1/ZS);V s=q;s.x=fabsf(q.x);auto k=[&](float d,int m){u(t,d*ZS,m);};
  float sk=smin(schaedel(q,2.0f,1.0f),ohrR(s,2.6f,-.15f),.4f);sk=smin(sk,ell(s-V{2.6f,-2.5f,3.2f},{1.35f,1.1f,1.3f}),.7f);k(sk,HAUT);
  float ri=.15f*sinf(q.x*2.9f+.9f*sinf(q.y*1.1f));float b=1e9f;for(int i=0;i<4;i++)b=smin(b,kegel(s,{.2f+1.15f*i,-4.4f+.85f*i,3.9f-.75f*i},{.1f+1.25f*i,-9.4f+1.3f*i,4.2f-.75f*i},1.55f,.25f),.5f);k(b+ri,BART);k(smin(kegel(s,{.3f,-3.9f,5.3f},{2.2f,-4.2f,5.0f},.75f,.75f),kegel(s,{2.2f,-4.2f,5.0f},{4.3f,-3.2f,4.1f},.75f,.15f),.3f)+ri*.5f,BART);
  k(smin(kegel(s,{.9f,-.05f,4.9f},{2.3f,.5f,4.7f},.5f,.62f),kegel(s,{2.3f,.5f,4.7f},{3.7f,.0f,3.9f},.62f,.2f),.3f),BART);
  V c=q-V{0,1.3f,-.3f};c=rx(c,-.18f);float ku=ell(c,{5.4f,5.0f,5.4f});ku=smin(ku,smin(kegel(q,{0,3.8f,-1.5f},{.8f,5.2f,-5.0f},3.4f,2.2f),kegel(q,{.8f,5.2f,-5.0f},{1.4f,1.4f,-7.6f},2.2f,.9f),1.0f),1.2f)+.13f*sinf(q.z*1.9f+q.y*1.2f);ku=std::max(ku,-c.y);k(ku,MUETZE);float rr=sqrtf(c.x*c.x+c.z*c.z);k(sqrtf(powf(rr-5.2f,2)+powf(c.y-.1f,2)*.6f)-.72f+.05f*sinf(atan2f(c.x,c.z)*18),SAUM);k(ell(q-V{1.5f,.4f,-7.9f},{1.2f,1.2f,1.2f}),SAUM);
  // Leib
  float to=smin(ell(p-V{0,3.6f,0},{3.5f,2.9f,3.0f}),ell(p-V{0,5.2f,0},{2.9f,1.8f,2.4f}),1.f);u(t,to,HEMD);float ho=std::max(ell(p-V{0,2.9f,0},{3.75f,2.7f,3.25f}),p.y-3.5f);u(t,ho+.05f*sinf(p.x*4),HOSE);
  u(t,std::max(std::max(to-.28f,fabsf(p.x)-1.75f),std::max(p.y-5.0f,3.f-p.y)+(p.z<0?0:0)),HOSE);for(int g=-1;g<=1;g+=2){u(t,std::max(std::max(to-.3f,fabsf(p.x-g*1.35f)-.4f),4.4f-p.y),HOSE);u(t,len(p-V{g*1.35f,4.55f,2.75f})-.42f,SCHN);}
  for(int g=-1;g<=1;g+=2){V a{g*2.8f,5.6f,0},h=g<0?P.hl:P.hr;float al=std::max(2.3f,len(h-a)*.515f);V e=knick(a,h,al,al,{g*1.f,-.5f,-.4f});V d=norm(h-e);u(t,smin(kegel(p,a,e,1.25f,1.2f),kegel(p,e,e+d*1.2f,1.2f,1.15f),.3f),HEMD);u(t,kegel(p,e,h,.85f,.85f),HAUT);u(t,ell(p-h-d*.5f,{1.05f,1.05f,1.05f}),HAND);
    V f{g*1.75f,0,.4f+g*P.kn};V o=ry(p-f,-g*.3f);u(t,kegel(p,{g*1.5f,2.2f,0},f+V{0,1.2f,0},1.35f,1.2f),HOSE);float bo=std::max(ell(o-V{0,.8f,.7f},{1.35f,1.1f,1.95f}),-o.y);u(t,bo,SCHUH);}
  return t;}
static float kasten(V p,V h,float r){V q{fabsf(p.x)-h.x+r,fabsf(p.y)-h.y+r,fabsf(p.z)-h.z+r};return len(V{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)})+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static Tr hammer(V p,float unten){Tr t{1e9f,0};float k=kasten(p,{5.6f,3.6f,3.6f},.9f);k=std::max(k,-(fabsf(fabsf(p.x)-3.4f)-.0f)*0-1e3f*0+k);u(t,k,EISEN);float bd=std::max(kasten(p,{5.75f,3.85f,3.85f},.9f),fabsf(fabsf(p.x)-3.5f)-.42f);u(t,bd,BESCH);
  u(t,kegel(p,{0,-unten,0},{0,5.0f,0},1.05f,1.0f)+.05f*sinf(p.y*2.2f+p.x*3),HOLZ);u(t,std::max(kegel(p,{0,-6.f,0},{0,-3,0},1.35f,1.35f),fabsf(p.y+4.3f)-.5f),BESCH);return t;}
// Haendler der Dunkelwelt: Ruesseltier mit grossen Ohren
static Tr ruessel(V p){Tr t{1e9f,0};V h=p-V{0,8.6f,.8f};V s=h;s.x=fabsf(h.x);
  float k=smin(ell(h,{3.5f,3.6f,3.3f}),ell(h-V{0,-1.6f,1.6f},{2.4f,2.4f,2.4f}),1.0f);k=smin(k,ell(s-V{1.6f,1.4f,1.9f},{1.2f,.9f,1.1f}),.7f);
  V R[]={{0,-1.8f,3.2f},{0,-3.4f,5.0f},{.1f,-5.2f,5.0f},{.7f,-6.5f,5.6f}};float r[]={1.6f,1.25f,1.0f,.85f};for(int i=0;i<3;i++)k=smin(k,kegel(h,R[i],R[i+1],r[i],r[i+1]),.5f);k+=.07f*sinf(h.y*5)*ss(-2,-3,h.y)*(h.z>3);u(t,k,FELL);
  V e=ry(rz(s-V{2.6f,1.4f,-.4f},-.62f+1.0f),.25f);e.z*=2.2f;V e2=e;float o=smin(kegel(e2,{0,0,0},{2.6f,.9f,0},2.1f,2.3f),kegel(e2,{2.6f,.9f,0},{4.9f,.8f,-.4f},2.0f,.35f),.6f)*.5f;float in=ell(e-V{2.4f,.8f,2.0f},{2.3f,1.6f,1.4f});u(t,std::max(o,-in),in<.12f&&-in>o-.05f?OHR:FELL);
  u(t,kegel(s,{1.4f,-2.6f,3.0f},{2.3f,-4.4f,4.8f},.6f,.12f),HORN);for(float x:{-.6f,0.f,.6f})u(t,kegel(h,{x*.6f,3.2f,.8f},{x*2.f,4.7f,.4f},.6f,.1f),FELL);
  V b=p;V q=b;q.x=fabsf(b.x);float l=ell(b-V{0,3.4f,-.3f},{4.1f,3.6f,3.4f});u(t,l,FELL);if(ell(b-V{0,3.4f,2.2f},{2.6f,2.9f,1.9f})<0&&t.d<.3f&&t.m==FELL)t.m=BAUCH;
  float tu=std::max(ell(b-V{0,2.2f,-.2f},{4.35f,3.2f,3.65f}),b.y-2.9f-.35f*fabsf(b.x)*.5f);u(t,tu+.08f*sinf(b.x*3),TUCH);u(t,std::max(tu-.2f,2.35f-b.y+.17f*fabsf(b.x)),SAUM);
  for(int g=-1;g<=1;g+=2){V a{g*3.2f,5.2f,.2f},f{g*5.4f,3.8f,1.0f},d{g*5.3f,2.6f,3.0f};u(t,smin(kegel(p,a,f,1.5f,1.4f),kegel(p,f,d,1.4f,1.15f),.4f),FELL);u(t,ell(p-d-V{0,-.5f,.8f},{1.3f,1.2f,1.2f}),PFOTE);for(int i=-1;i<=1;i++)u(t,ell(p-d-V{i*.75f,-1.1f,1.8f},{.42f,.42f,.42f}),HORN);
    u(t,smin(kegel(p,{g*2.4f,1.6f,1.0f},{g*3.2f,1.1f,3.0f},1.6f,1.3f),ell(p-V{g*3.3f,1.2f,4.0f},{1.4f,1.35f,1.0f}),.4f),FELL);u(t,ell(p-V{g*3.3f,1.2f,4.8f},{.95f,.9f,.5f}),PFOTE);}
  return t;}
// Bombenhaendler: gehoerntes Drachentier; auf=0 Kopf gesenkt, 1 Maul offen
static Tr drache(V p,float auf){Tr t{1e9f,0};V h=p-V{0,8.4f,1.0f};h=rx(h,auf>0?-.12f:.10f);V s=h;s.x=fabsf(h.x);
  float k=smin(ell(h,{3.7f,3.3f,3.4f}),ell(s-V{1.9f,.9f,1.6f},{1.5f,1.2f,1.5f}),.7f);u(t,k,FELL);
  float sc=smin(kegel(h,{0,.4f,2.2f},{0,-2.6f,5.6f-auf*.5f},1.9f,1.75f),ell(s-V{.95f,-2.9f,5.9f-auf*.4f},{1.15f,1.0f,1.0f}),.6f);if(auf>0){u(t,ell(h-V{0,-4.0f,4.6f},{1.7f,1.3f,1.6f}),NACHT);u(t,kegel(h,{0,-3.6f,3.0f},{0,-5.0f,5.0f},1.7f,1.2f),PFOTE);u(t,ell(h-V{0,-4.1f,5.0f},{.85f,.4f,1.2f}),LUNTE==0?0:GURT);}else sc=smin(sc,kegel(h,{0,-2.6f,4.6f},{0,-3.9f,4.9f},1.6f,1.2f),.6f);u(t,sc,BAUCH);
  for(int i=0;i<2;i++)u(t,kegel(s,{.75f+.7f*i,-3.6f+.2f*i,6.0f-.5f*i},{.8f+.7f*i,-4.6f+.3f*i,6.0f-.5f*i},.3f,.06f),AUGE);
  u(t,smin(smin(kegel(s,{3.0f,.8f,0},{5.4f,.6f,.4f},1.35f,1.2f),kegel(s,{5.4f,.6f,.4f},{6.6f,2.6f,.6f},1.2f,.85f),.5f),kegel(s,{6.6f,2.6f,.6f},{6.1f,5.2f,.9f},.85f,.12f),.5f)+.05f*sinf(len(s-V{3,0,0})*5),HORN);
  u(t,std::max(ell(h,{3.95f,3.55f,3.65f}),fabsf(h.y-1.9f+.10f*h.z)-.55f),GURT);u(t,ell(h-V{0,1.65f,3.6f},{.7f,.7f,.4f}),SCHN);
  for(int i=-1;i<=1;i++)u(t,kegel(h,{i*1.2f,2.6f,.6f},{i*2.0f,4.7f-.4f*abs(i),-.6f},.85f,.1f),FELL);
  float l=smin(ell(p-V{0,3.7f,-.4f},{4.0f,3.8f,3.3f}),ell(p-V{0,2.2f,0},{4.3f,2.3f,3.5f}),1.f);u(t,l,HAUT);if(ell(p-V{0,3.2f,2.4f},{2.4f,3.2f,1.7f})<0&&t.d<.3f&&t.m==HAUT)t.m=BAUCH;
  for(int g=-1;g<=1;g+=2){V a{g*3.4f,5.6f,0},e{g*5.6f,4.6f,.8f},d{g*5.5f,3.2f,3.0f};u(t,smin(kegel(p,a,e,1.5f,1.4f),kegel(p,e,d,1.4f,1.1f),.4f),HAUT);u(t,std::max(kegel(p,e,d,1.6f,1.35f),fabsf(dot(p-d,norm(d-e))+.4f)-.4f),GURT);u(t,ell(p-d-V{0,-.4f,.6f},{1.2f,1.1f,1.15f}),PFOTE);
    V f{g*3.2f,0,1.6f};u(t,kegel(p,{g*2.6f,2.0f,.6f},f+V{0,1.4f,.3f},1.7f,1.4f),HAUT);u(t,std::max(ell(p-f-V{0,.9f,1.2f},{1.75f,1.3f,2.2f}),-p.y),SCHUH);for(int i=-1;i<=1;i++)u(t,kegel(p,f+V{i*.95f,.7f,2.9f-.3f*abs(i)},f+V{i*1.05f,.45f,3.9f-.3f*abs(i)},.42f,.08f),HORN);}
  return t;}
// Kroete mit Glotzaugen; art 0 mit Hut und Leuchtstein, 1 mit Fuehlern, 2 Froschschmied
static Tr kroete(V p,int art){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float hoch=art==2?1.2f:0;
  float k=smin(ell(p-V{0,4.0f,0},{4.3f-.7f*(art==2),4.2f,3.6f}),ell(p-V{0,8.0f+hoch*.4f,.7f},{4.3f,2.7f,3.4f}),1.4f);k=smin(k,ell(s-V{2.3f,10.1f+hoch*.4f,1.0f},{2.05f,2.0f,1.9f}),.7f);u(t,k,FELL);if(ell(p-V{0,4.6f,2.8f},{2.6f,3.5f,1.9f})<0&&t.d<.3f)t.m=BAUCH;
  V a=s-V{2.3f,10.3f+hoch*.4f,2.0f};u(t,ell(a,{1.7f,1.75f,1.45f}),AUGE);
  u(t,std::max(ell(a-V{0,.1f,-.1f},{1.95f,1.95f,1.7f}),.95f+(art==2?.5f:0)+(art==1?.25f*a.x:0)-a.y),art==0?KAPPE:FELL);
  for(int g=-1;g<=1;g+=2){V sch{g*3.4f,5.9f,.4f},e{g*5.6f,4.3f,.8f},h{g*(art==2?2.6f:4.9f),art==2?3.9f:2.4f,art==2?4.2f:3.0f};u(t,smin(kegel(p,sch,e,1.4f,1.2f),kegel(p,e,h,1.2f,.9f),.4f),FELL);for(int i=-1;i<=1;i++){V f=h+V{i*.8f-(art==2?g*.5f:0),-.7f,.7f};u(t,kegel(p,h,f,.55f,.35f),PFOTE);u(t,ell(p-f,{.45f,.42f,.42f}),PFOTE);}
    u(t,smin(kegel(p,{g*2.8f,2.0f,-.2f},{g*4.6f,2.6f,1.6f},1.8f,1.3f),kegel(p,{g*4.6f,2.6f,1.6f},{g*3.8f,.7f,1.8f},1.2f,.8f),.4f),FELL);for(int i=-1;i<=1;i++){V f{g*3.8f+i*1.2f+g*.3f,.45f,3.8f-.35f*abs(i)};u(t,kegel(p,{g*3.8f,.6f,1.8f},f,.65f,.38f),PFOTE);u(t,ell(p-f,{.55f,.45f,.5f}),PFOTE);}}
  if(art==0){u(t,ell(p-V{0,5.2f,4.4f},{1.7f,2.1f,1.2f}),KUGEL);V q=p-V{0,5.2f,4.1f};u(t,sqrtf(powf(sqrtf(q.x*q.x+q.y*q.y*.66f)-1.95f,2)+q.z*q.z)-.42f,FELL);for(int g=-1;g<=1;g+=2)u(t,smin(kegel(s,{1.2f,11.9f,.6f},{4.8f,12.6f,.4f},1.0f,.85f),kegel(s,{4.8f,12.6f,.4f},{6.4f,11.5f,.8f},.85f,.3f),.4f),KAPPE);}
  if(art==1){u(t,ell(p-V{0,5.0f,4.1f},{1.6f,2.2f,.9f}),KUGEL);u(t,smin(kegel(s,{1.4f,11.6f,.2f},{4.4f,13.0f,-.2f},.75f,.65f),kegel(s,{4.4f,13.0f,-.2f},{6.8f,11.3f,.6f},.65f,.35f),.4f),HORN);u(t,ell(s-V{6.6f,11.2f,.7f},{.8f,.8f,.8f}),HORN);}
  if(art==2){float ho=std::max(ell(p-V{0,3.4f,0},{4.0f,3.9f,3.9f}),p.y-3.7f);u(t,ho,TUCH);u(t,std::max(std::max(k-.35f,fabsf(p.x)-1.7f),std::max(p.y-5.6f,3.f-p.y)),TUCH);for(int g=-1;g<=1;g+=2){u(t,std::max(std::max(k-.38f,fabsf(p.x-g*1.5f)-.42f),std::max(4.8f-p.y,p.y-7)),TUCH);u(t,len(p-V{g*1.4f,5.1f,3.7f})-.45f,SCHN);}u(t,std::max(ho-.2f,fabsf(p.y-3.4f)-.3f),SAUM);}
  return t;}
static Tr bombe(V p){Tr t{1e9f,0};u(t,ell(p-V{0,-1.0f,0},{6.0f,5.7f,6.0f}),KUGEL);u(t,std::max(kegel(p,{0,4.2f,0},{0,5.6f,0},1.9f,1.9f),p.y-5.6f),BESCH);u(t,smin(kegel(p,{0,5.3f,0},{1.2f,7.0f,0},.55f,.5f),kegel(p,{1.2f,7.0f,0},{4.2f,6.6f,.4f},.5f,.35f),.4f)+.07f*sinf(p.x*7+p.y*4),LUNTE);return t;}
// Zauberer am Tisch, 24 Punkte breit, symmetrisch; art 0 spitze Kapuze, 1 gruener Kobold
static Tr zauber(V p,int art){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);V h=p-V{0,3.6f,.6f};V hs=h;hs.x=fabsf(h.x);
  if(art==0){float k=smin(ell(h-V{0,-.6f,0},{4.5f,4.1f,4.3f}),kegel(h,{0,1.0f,-.2f},{0,5.0f,-1.2f},3.4f,.5f),1.4f)+.10f*sinf(h.y*2.1f+hs.x*.8f);float o=ell(h-V{0,-1.2f,3.6f},{3.0f,2.7f,2.7f});k=std::max(k,-o);u(t,k,MUETZE);u(t,ell(h-V{0,-1.0f,1.2f},{3.4f,3.0f,2.2f}),NACHT);V q=h-V{0,-1.2f,3.2f};u(t,sqrtf(powf(sqrtf(q.x*q.x*.95f+q.y*q.y*1.1f)-2.95f,2)+q.z*q.z*.6f)-.42f,SAUM);u(t,ell(hs-V{1.15f,-1.0f,3.0f},{.48f,.95f,.5f}),GLUT);}
  else{float k=smin(ell(h-V{0,.2f,0},{4.0f,3.9f,3.9f}),ell(h-V{0,-2.0f,1.0f},{3.0f,2.0f,2.8f}),1.f);V e=rz(hs-V{3.6f,-.2f,.2f},-.35f);e.z*=1.6f;k=smin(k,kegel(e,{0,0,0},{3.0f,.3f,-.3f},1.2f,.15f)*.65f,.5f);k=smin(k,ell(h-V{0,-1.0f,3.9f},{.55f,.5f,.6f}),.4f);u(t,k,FELL);}
  float R=5.0f+.18f*sinf(atan2f(s.x,p.z)*9);float l=smin(ell(p-V{0,-2.6f,-.4f},{4.8f,2.6f,3.2f}),std::max((sqrtf(p.x*p.x+p.z*p.z*1.6f)-R)*.75f,p.y+3.0f),1.0f);u(t,l,HEMD);u(t,std::max(l-.2f,fabsf(s.x-.65f-.10f*(-1-p.y))-.35f)+(p.z<0?9:0),SAUM);
  u(t,sqrtf(powf(sqrtf(p.x*p.x+p.z*p.z*1.4f)-3.1f,2)+powf(p.y+1.0f+p.z*.25f,2))-.72f,SAUM);
  if(art==0){V a{4.4f,-2.4f,.4f},e{7.4f,-3.8f,1.2f},d{8.0f,-2.6f,3.0f};u(t,smin(kegel(s,a,e,1.9f,2.0f),kegel(s,e,d,2.0f,2.4f),.6f)+.09f*sinf(s.y*3),HEMD);V n=norm(d-e);u(t,std::max(kegel(s,e,d,2.25f,2.6f),fabsf(dot(s-d,n)-.8f)-.45f),SAUM);u(t,ell(s-d-n*2.3f,{1.25f,1.2f,1.2f}),HAND);}
  else{V a{4.2f,-2.3f,.2f},e{7.0f,-3.4f,1.4f},d{6.9f,.6f,2.6f};V n=norm(d-e);u(t,smin(kegel(s,a,e,1.8f,1.9f),kegel(s,e,e+n*2.0f,1.9f,2.0f),.6f)+.09f*sinf(s.y*3),HEMD);u(t,std::max(kegel(s,e,d,2.05f,2.1f),fabsf(dot(s-e,n)-2.4f)-.42f),SAUM);u(t,kegel(s,e,d,1.05f,1.0f),FELL);u(t,ell(s-d-n*.7f,{1.2f,1.2f,1.1f}),FELL);for(int i=-1;i<=1;i++)u(t,kegel(s,d+n*.9f,d+n*2.6f+V{i*1.0f,-.3f*abs(i),.2f},.5f,.35f),FELL);}
  return t;}
static Tr pilz(V p,float nei){Tr t{1e9f,0};V b=p;V q=p;q.x-=nei*std::max(0.f,p.y-4.f)*.12f;q=rz(q-V{0,8.6f,0},nei*.10f);
  float ka=ell(q-V{0,-1.6f,0},{7.4f,6.4f,6.6f});ka=std::max(ka,-2.2f-q.y);ka-=.30f*(sinf(q.x*1.9f+nei)*sinf(q.y*1.9f)*sinf(q.z*1.9f));ka=smin(ka,sqrtf(powf(sqrtf(q.x*q.x+q.z*q.z*1.25f)-5.9f,2)+powf(q.y+1.9f,2)*1.3f)-1.05f-.18f*sinf(atan2f(q.x,q.z)*9),1.0f);u(t,ka,KAPPE);
  for(auto&c:{V{-3.4f,2.2f,4.0f},V{.4f,3.7f,3.2f},V{3.6f,1.4f,4.3f},V{-.6f,.6f,5.9f},V{-5.9f,.2f,2.6f},V{5.8f,2.0f,1.0f},V{2.0f,-.6f,5.9f},V{-3.0f,-.8f,5.4f}}){float r=.85f;V n=norm(V{c.x/54,(c.y+1.6f)/41,c.z/43});V o=q-c;float d=dot(o,n);V w=o-n*d;u(t,std::max(std::max(len(w)-r,fabsf(ka-.05f)-.22f),-dot(o,n)-1.2f),TUPF);}
  float st=smin(kegel(b,{0,1.6f,.2f},{0,6.f,0},3.7f,3.3f),ell(b-V{0,3.0f,1.6f},{3.4f,2.2f,2.6f}),1.f);st+=.12f*sinf(atan2f(b.x,b.z)*12+.6f*b.y)*ss(3.4f,1.4f,b.y);for(int g=-1;g<=1;g+=2)for(int i=0;i<2;i++)st=smin(st,kegel(b,{g*(1.6f+1.2f*i),1.6f,1.6f-1.2f*i},{g*(2.0f+3.4f*i),.45f,4.2f-3.0f*i},1.2f,.4f),.7f);st=std::max(st,-b.y);u(t,st,WURZ);u(t,ell(b-V{0,2.8f,4.2f},{.7f,.55f,.6f}),HAUT);return t;}
static void auge(Probe&q,float X,float Y,float a,float b,float pu){ueber(q,1,1,0,1.03f,ei(X,Y,0,0,a,b));ueber(q,5,5,0,1,ei(X,Y,0,-.05f,pu,pu*1.3f));ueber(q,1,1,0,1,ei(X,Y,-pu*.35f,pu*.5f,.2f,.22f));}
int main(int c,char**v){
  {Figur F;F.pal=PB;F.st=SB;Miene M;M.x=1.75f;M.y=-1.35f;M.h=1.05f;M.b=.95f;M.bd=0;M.by=9;M.mb=0;M.pup=.85f;M.falten=0;M.wange=.6f;M.lid=.8f;M.neig=.1f;
   F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){
     if(g==1){V h=(p-ZK)*(1/ZS);if(q.m==HAUT&&h.y>-6&&fabsf(h.x)<5)antlitz(q,h,mixf(.88f,1.06f,k),M);if(q.m==BART)ueber(q,6,7,.35f,.9f,.45f*ss(.5f,.98f,sinf(h.x*2.9f+.9f*sinf(h.y*1.1f)+3.1f)));if(q.m==HOSE)ueber(q,6,1,.2f,1,.6f*ss(.12f,.05f,fabsf(fabsf(p.x)-1.45f))*(p.y>3.2f&&p.y<4.9f&&p.z>0)*(sinf(p.y*9)>0));}
     if(q.m==EISEN){ueber(q,6,1,.5f,1,.5f*ss(.8f,1,k)*ss(.35f,.1f,fabsf(p.y-2.7f)));ueber(q,6,7,.5f,.8f,.35f*ei(p.x,p.y,-1.2f,-1.0f,.9f,.25f));}
     if(q.m==HOLZ)ueber(q,3,5,.4f,.7f,.6f*ss(.6f,.95f,sinf(p.x*6+p.y*.8f)));
     if(g==2){float x=p.x,X=(fabsf(x)-2.3f),Y=p.y-10.75f;if(q.m==AUGE)auge(q,x-(x>0?2.15f:-2.15f),Y,1.9f,1.9f,.72f);if(q.m==FELL){float y=p.y-7.9f;if(p.z>1.5f){ueber(q,5,2,.3f,.8f,ss(.24f,.1f,fabsf(y-.07f*x*x+.3f))*ss(3.9f,3.2f,fabsf(x)));for(int s=-1;s<=1;s+=2)ueber(q,2,4,.2f,1.05f,.7f*ei(x,y,s*3.1f,-.1f,.8f,.6f));ueber(q,5,3,.3f,.8f,ei(fabsf(x),y,.45f,.95f,.2f,.17f));if(y<-.3f+.07f*x*x)ueber(q,4,1,.7f,mixf(.8f,1.02f,k),.75f*ss(0,.5f,-.3f+.07f*x*x-y));}
         ueber(q,3,5,.3f,.8f,.5f*std::max(ei(fabsf(p.x),p.y,3.6f,9.2f,.5f,.4f),ei(fabsf(p.x),p.y,4.9f,4.6f,.45f,.4f)));}(void)X;}
     if(g==4){if(q.m==HEMD)ueber(q,7,5,.4f,.8f,.5f*ss(.5f,.95f,sinf(atan2f(fabsf(p.x),p.z)*9+3)));if(q.m==MUETZE)ueber(q,1,6,.2f,1,.8f*ei(p.x,p.y,0,7.4f,.5f,.62f));}
     if(q.m==KUGEL)ueber(q,4,1,.35f,1.1f,.75f*ss(.86f,.97f,k)*ei(p.x,p.y,-2.0f,1.6f,1.8f,1.3f,.6f));};
   auto Z=[&](const char*n,ZP P,float y,float ox){F.teile.push_back(teil(n,[=](V p){return zwerg(p,P);},y,.95f,ox,-6.3f,1));};
   Z("Z0",{{-2.2f,3.2f,3.2f},{4.7f,11.6f,-.6f},.5f},-.75f,-.6f);Z("Z1",{{-1.2f,5.4f,6.0f},{1.6f,5.0f,6.0f},-.4f},-1.0f,.4f);Z("Z2",{{-3.9f,3.0f,2.0f},{3.9f,3.0f,2.0f},0},0,0);
   F.teile.push_back(teil("HA",[](V p){return hammer(p,12);},0,.97f,0,1.6f,0));F.teile.push_back(teil("HB",[](V p){return hammer(rz(p*(1/.9f),.72f),14);},0,.95f,.9f,1.6f,0));F.teile.push_back(teil("HC",[](V p){return hammer(rz(p,-1.5708f),14);},0,.95f,-1.9f,.0f,0));
   F.teile.push_back(teil("BO",bombe,0,1,0,-.3f,0));alle(F,v[1]);{static St S4;memcpy(S4,SB,sizeof S4);S4[FELL]={3,4,.0f,.42f,.5f,1.10f,.3f};S4[BAUCH]={4,1,.5f,1,.78f,1.03f,0};F.st=S4;F.teile.clear();F.teile.push_back(teil("FR",[](V p){return kroete(p,2);},0,.95f,0,-6.1f,2));alle(F,v[1]);}
   F.teile.clear();{static St S3;memcpy(S3,SB,sizeof S3);S3[HEMD]={5,7,.0f,.16f,.85f,1.1f,.05f};S3[MUETZE]={7,6,.0f,.55f,.5f,1.1f,0};S3[HAND]={7,6,.2f,1,.7f,1.1f,.6f};F.st=S3;}LICHTX=0;F.teile.push_back(teil("W0",[](V p){return zauber(p,0);},0,.92f,0,-.6f,4,0,24,16));alle(F,v[1]);LICHTX=-.45f;}
  {Figur F;F.pal=PH;F.st=SH;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){V h=p-V{0,8.6f,.8f};if(q.m==FELL){fell(q,p,3,4,k*.7f,.35f,1.2f);if(h.z>1.5f&&h.y>-2.5f&&p.y>5.5f)for(int s=-1;s<=1;s+=2){float X=(h.x-s*1.65f)*s,Y=h.y+.05f;ueber(q,1,1,0,1.03f,ei(X,Y,0,0,.85f,.95f));ueber(q,5,5,0,1,ei(X,Y,-.12f,-.05f,.45f,.62f));ueber(q,1,1,0,1,ei(h.x,Y,s*1.6f-.25f,.3f,.2f,.2f));ueber(q,5,3,.4f,.9f,ss(.25f,.1f,fabsf(Y-.85f+.3f*X))*ss(1.3f,.9f,fabsf(X)));}}
      if(q.m==TUCH)ueber(q,6,1,.4f,1,.6f*ss(.18f,.07f,fabsf(fabsf(sinf(p.x*1.5f))-.5f-.3f*(p.y-1.2f)))*(p.y<2.2f));};
   F.teile.push_back(teil("EL",ruessel,0,.94f,0,-6.2f,1));alle(F,v[1]);}
  {Figur F;F.pal=PM;F.st=SM;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     if(g==1||g==3){V h=rx(p-V{0,8.4f,1.0f},g==3?-.12f:.10f);if(q.m==FELL||q.m==BAUCH){if(p.y>6.2f&&h.z>1.f)for(int s=-1;s<=1;s+=2){float X=(h.x-s*2.0f)*s,Y=h.y-.35f,a=ei(X,Y,0,0,1.0f,.85f)*ss(.05f,-.1f,Y-.45f-.3f*X);ueber(q,1,1,0,1.05f,a);ueber(q,5,5,0,1,ei(X,Y,-.2f,-.05f,.42f,.55f)*a);ueber(q,5,5,0,.9f,ss(.26f,.1f,fabsf(Y-.48f-.3f*X))*ss(1.35f,1.0f,fabsf(X)));}
          if(q.m==BAUCH&&p.y>4&&h.z>4.4f)ueber(q,5,3,.3f,.8f,ei(fabsf(h.x),h.y,.75f,-2.3f,.3f,.24f));}
        if(q.m==BAUCH&&h.z<3.2f)ueber(q,3,4,.4f,.8f,.6f*ss(.75f,.97f,sinf(p.y*4.5f)));if(q.m==HAUT){float a=sinf(p.x*3.2f+p.y*3.2f),b=sinf(p.x*3.2f-p.y*3.2f);ueber(q,7,2,.4f,.85f,.4f*ss(.3f,.1f,std::min(fabsf(a),fabsf(b))));}}
     if(g==2){if(q.m==AUGE)auge(q,fabsf(p.x)-2.2f,p.y-10.9f,1.9f,1.9f,.6f);if(q.m==FELL||q.m==HAUT){float y=p.y-7.6f;if(p.z>1.5f)ueber(q,5,5,0,.9f,ss(.22f,.1f,fabsf(y-.06f*p.x*p.x+.2f))*ss(3.6f,3.0f,fabsf(p.x)));}}};
   St S2;memcpy(S2,SM,sizeof S2);
   F.teile.push_back(teil("B0",[](V p){return drache(p,0);},0,.92f,0,-6.3f,1));F.teile.push_back(teil("B1",[](V p){return drache(p,1);},0,.92f,0,-6.3f,3));alle(F,v[1]);
   F.teile.clear();S2[FELL]={7,6,.0f,.8f,.5f,1.08f,.3f};F.st=S2;F.teile.push_back(teil("K0",[](V p){return kroete(p,0);},0,.90f,0,-6.1f,2));alle(F,v[1]);}
  {Figur F;F.pal=PP;F.st=SP;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     if(g==2){if(q.m==AUGE){float X=(p.x>0?p.x-2.2f:-p.x-2.2f),Y=p.y-10.9f;auge(q,X,Y,1.9f,1.9f,.6f);}if(q.m==FELL){float y=p.y-7.6f;if(p.z>1.5f)ueber(q,5,5,0,.9f,ss(.22f,.1f,fabsf(y-.06f*p.x*p.x+.2f))*ss(3.6f,3.0f,fabsf(p.x)));ueber(q,7,5,.3f,.75f,.5f*std::max(ei(fabsf(p.x),p.y,3.7f,8.8f,.5f,.4f),ei(fabsf(p.x),p.y,4.9f,4.2f,.45f,.4f)));}if(q.m==KUGEL)ueber(q,3,5,.2f,.8f,.6f*ss(.75f,.97f,sinf(p.y*4.5f)));}
     if(g==3){if(q.m==KAPPE){float w=sinf(p.x*3.7f+sinf(p.z*2.f))*sinf(p.y*3.7f+p.z*1.6f);ueber(q,7,6,.8f,mixf(.7f,1.1f,k),.55f*ss(.1f,.5f,w)*k);ueber(q,7,5,.35f,.7f,.4f*ss(-.3f,-.8f,w));}
        if(q.m==WURZ){ueber(q,3,5,.35f,.7f,.4f*ss(.5f,.95f,sinf(atan2f(p.x,p.z)*12+.6f*p.y+3)));if(p.z>1.2f)for(int s=-1;s<=1;s+=2){float X=(p.x-s*1.45f)*s,Y=p.y-3.75f;ueber(q,1,1,0,1.03f,ei(X,Y,0,0,.75f,1.0f));ueber(q,5,5,0,1,ei(X,Y,-.12f,-.15f,.4f,.62f));ueber(q,5,3,.3f,.8f,ss(.25f,.1f,fabsf(Y-1.15f+.15f*X))*ss(1.1f,.8f,fabsf(X)));}ueber(q,5,2,.1f,.8f,ss(.2f,.09f,fabsf(p.y-1.75f-.18f*p.x*p.x))*ss(1.3f,.9f,fabsf(p.x))*(p.z>2));}}
     if(g==4&&q.m==FELL){V h=p-V{0,3.6f,.6f};if(h.z>1.2f&&h.y<3&&fabsf(h.x)<4){for(int s=-1;s<=1;s+=2){float X=(h.x-s*1.6f)*s,Y=h.y-.15f;ueber(q,1,2,.0f,1.05f,ei(X,Y,0,0,1.0f,1.25f));ueber(q,5,5,0,1,ei(X,Y,-.15f,-.1f,.48f,.75f));ueber(q,1,1,0,1,ei(h.x,Y,s*1.5f-.25f,.35f,.24f,.26f));ueber(q,5,7,.3f,.8f,ss(.27f,.1f,fabsf(Y-1.35f-.2f*X))*ss(1.4f,1.0f,fabsf(X)));}
        float a=ei(h.x,h.y,0,-2.3f-.0f,1.8f,.6f)*ss(.1f,-.15f,h.y+2.15f-.10f*h.x*h.x);ueber(q,5,5,0,1,a);ueber(q,1,1,0,1,ei(fabsf(h.x),h.y,.9f,-2.35f,.25f,.35f)*a);}}
     if(g==4&&q.m==HEMD)ueber(q,7,5,.4f,.8f,.5f*ss(.5f,.95f,sinf(atan2f(fabsf(p.x),p.z)*9+3)));};
   F.teile.push_back(teil("K1",[](V p){return kroete(p,1);},0,.90f,0,-6.1f,2));F.teile.push_back(teil("P0",[](V p){return pilz(p,0);},0,.92f,0,-6.1f,3));F.teile.push_back(teil("P1",[](V p){return pilz(p,1.6f);},0,.92f,-.3f,-6.1f,3));alle(F,v[1]);
   F.teile.clear();{static St S3;memcpy(S3,SP,sizeof S3);S3[HEMD]={7,5,.45f,.05f,.5f,.9f,0};F.st=S3;}LICHTX=0;F.teile.push_back(teil("W1",[](V p){return zauber(p,1);},0,.92f,0,.2f,4,0,24,16));alle(F,v[1]);}
}
