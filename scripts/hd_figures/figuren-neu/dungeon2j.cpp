// Eyegore (Bogen 046): einaeugiger Steinwaechter. Vorn 24x24 spiegelsymmetrisch mit offenem, halbem, geschlossenem Lid und Schrittphase; Seite in zwei Schritten; Ruecken mit Schritt
#include "dungeon2_kern.h"
enum{O_NIX,O_PANZ,O_HELL,O_AUGE,O_LID,O_GOLD,O_LEDER,O_DUNK,O_CAPE,O_KNOPF};
static const float PAL[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.55f,.45f,1.10f,.8f},{7,6,.35f,1,.55f,1.12f,1},{1,1,0,0,.84f,1.05f,1},{7,6,.2f,.9f,.5f,1.05f,.6f},{3,4,.1f,1,.6f,1.12f,1},{3,4,.0f,.35f,.52f,1.10f,.5f},{5,7,.0f,.35f,.8f,1.0f,0},{3,4,.0f,.55f,.46f,1.12f,.4f},{6,1,.2f,.9f,.8f,1.08f,1}};
struct Pose{float yaw;int lid;float hl,hr,vl,vr;}; // Fusshoehe und -vorschub links/rechts
static Tr figur(V p,const Pose&P,int teil){Tr t{1e9f,0};V o=p,s=sx(p);float y=o.y; // teil: 1 Kopf, 2 Leib, 3 beide
  if(teil&1){
    // Helmkopf aus Stein mit runden Hoernern, Stirnbuckel, Wangenrippe
    float k=smin(ell(o-V{0,13.0f,0},{5.7f,5.6f,5.0f}),ell(o-V{0,9.6f,.4f},{4.7f,3.0f,4.4f}),1.6f);
    float hoe=std::max(hypotf(o.x/4.05f,(y-11.9f)/3.75f)-1,-.5f-o.z*.1f)*3.6f;float loch=ell(o-V{0,11.9f,5.2f},{4.0f,3.8f,2.3f});k=std::max(k,-loch);u(t,k,O_PANZ);
    float ri=sqrtf(powf((hypotf(o.x/3.9f,(y-11.9f)/3.65f)-1)*3.7f,2)+powf(o.z-3.9f+.035f*o.x*o.x,2)*.6f)-.55f;if(o.z>0)u(t,ri*.8f,O_HELL);(void)hoe;
    u(t,smin(ell(o-V{0,17.4f,1.6f},{2.6f,1.9f,2.5f}),kegel(o,{0,17.6f,0},{0,15.5f,-4.4f},1.5f,1.0f),.8f),O_HELL);u(t,ell(o-V{0,17.3f,3.6f},{1.0f,.95f,.8f}),O_KNOPF);
    V h=s-V{6.0f,16.4f,-.6f};u(t,kegel(s,{4.0f,15.0f,-.4f},{6.0f,16.4f,-.6f},2.2f,1.9f),O_PANZ);u(t,ell(h-V{.35f,.35f,0},{2.35f,2.35f,2.3f}),O_HELL);u(t,sqrtf(powf(len(V{h.x-.35f,h.y-.35f,0})-1.25f,2)+powf(h.z-2.05f,2))-.32f,O_PANZ);
    u(t,sqrtf(powf(hypotf(h.y-.35f,h.z)-1.2f,2)+powf(h.x-2.5f,2))-.32f,O_PANZ);
    // Auge und Lider, bleibt innerhalb von +-4
    float au=ell(o-V{0,11.9f,2.6f},{3.35f,3.2f,2.9f});u(t,au,O_AUGE);
    float g=P.lid==0?1.75f:P.lid==1?-.1f:-2.2f;float li=std::max(ell(o-V{0,11.9f,2.6f},{3.52f,3.38f,3.15f}),(g+(P.lid==1?.32f*fabsf(o.x):P.lid==2?.10f*o.x*o.x:-.06f*o.x*o.x))-(y-11.9f));u(t,li,O_LID);
    float ul=std::max(ell(o-V{0,11.9f,2.6f},{3.52f,3.38f,3.15f}),(y-11.9f)-(P.lid==2?-2.45f+.10f*o.x*o.x:-2.3f+.08f*o.x*o.x));u(t,ul,O_LID);
    // Kinnplatte mit Nieten, Kiefernaehte
    float ki=std::max(ell(o-V{0,8.9f,1.4f},{4.6f,2.6f,4.6f}),y-8.6f);u(t,ki,O_PANZ);for(float x:{1.4f,3.3f})u(t,len(s-V{x,7.6f,5.55f-.16f*x*x})-.34f,O_KNOPF);}
  if(teil&2){
    u(t,smin(ell(o-V{0,6.4f,0},{5.2f,3.3f,4.2f}),ell(o-V{0,3.8f,0},{4.4f,2.0f,3.8f}),1.2f),O_PANZ);
    u(t,smin(ell(s-V{1.9f,6.6f,3.0f},{2.0f,1.6f,1.5f}),ell(o-V{0,4.7f,3.3f},{1.7f,1.2f,1.2f}),.3f),O_HELL);
    float g=sqrtf(o.x*o.x+o.z*o.z*1.3f);u(t,std::max(fabsf(g-4.7f)-.5f,fabsf(y-3.2f)-.7f)-.08f,O_LEDER);u(t,ell(o-V{0,3.1f,4.5f},{1.2f,1.05f,.7f}),O_GOLD);
    float w=atan2f(o.x,o.z);u(t,std::max(std::max((g-5.0f-.14f*sinf(w*10))*.75f,y-3.0f),1.5f+.4f*fabsf(sinf(w*5))-y),O_LEDER);
    // Arme: Schulterkugel, Armschiene mit Goldrand, Faust
    for(int q=-1;q<=1;q+=2){V a{q*5.6f,9.0f,0},e{q*8.0f,6.7f,.4f},h{q*7.3f,3.9f,2.2f};u(t,ell(o-V{q*5.9f,9.0f,0},{2.2f,2.1f,2.3f}),O_HELL);u(t,kegel(o,a,e,1.5f,1.5f),O_PANZ);
      float b=kegel(o,e,h,2.0f,1.75f);u(t,b,O_LEDER);V d=norm(h-e);float al=dot(o-e,d),L=len(h-e);for(float c:{.0f,1.0f})u(t,std::max(b-.24f,fabsf(al-L*c)-.35f),O_GOLD);u(t,kegel(o,e,e+V{q*1.4f,.7f,-.3f},.7f,.1f),O_GOLD);
      V hc=h+d*1.3f;u(t,ell(o-hc,{1.55f,1.5f,1.55f}),O_HELL);for(int i=-1;i<=1;i++)u(t,ell(o-hc-V{q*i*.85f,-.55f,1.1f},{.55f,.65f,.55f}),O_PANZ);}
    for(int q=-1;q<=1;q+=2){float hb=q<0?P.hl:P.hr,vo=q<0?P.vl:P.vr;V f{q*2.7f,hb,.4f+vo};u(t,kegel(o,{q*2.3f,3.0f,0},f+V{0,1.4f,-.3f},1.7f,1.5f),O_PANZ);V b=ry(o-f,-q*.2f);u(t,std::max(ell(b-V{0,.9f,.8f},{1.85f,1.3f,2.5f}),-b.y),O_HELL);for(int i=-1;i<=1;i++)u(t,ell(b-V{i*1.05f,.5f,2.7f},{.6f,.55f,.7f}),O_KNOPF);}
    // Rueckenpanzer: ueberlappende Schuppen in Orange und Gold
    float ca=ell(o-V{0,6.6f,-2.2f},{5.6f,4.7f,3.9f});float r;{float R=y*.62f+20;int z=(int)floorf(R);float ph=fr(o.x*.40f+(z&1)*.5f)-.5f;r=R-1.5f*ph*ph;}ca-=.28f*(1-fr(r));ca=std::max(ca*.8f,std::max(o.z+1.1f,3.5f-y));u(t,ca,O_CAPE);}
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=fabsf(p.x),y=p.y; // ges: Lid+1
    if(q.m==O_AUGE&&p.z>0){float X=p.x,Y=y-11.75f-(ges==2?-.9f:0);ueber(q,7,6,.6f,.95f,.55f*ss(2.3f,3.6f,hypotf(X,y-11.9f)));for(int i=0;i<8;i++){float a=i*.785f+.39f,c=X*cosf(a)+Y*sinf(a),d=-X*sinf(a)+Y*cosf(a);ueber(q,3,1,.2f,1,.5f*linie(d+.18f*sinf(c*3+i),.13f)*ss(1.9f,2.6f,c));}
      ueber(q,3,4,.35f+.4f*ss(1.5f,.6f,hypotf(X,Y)),1.12f,ei(X,Y,0,0,1.75f,1.75f));ueber(q,3,5,.5f,.8f,.7f*linie(hypotf(X,Y)-1.7f,.2f));ueber(q,5,5,0,1,ei(X,Y,0,0,.85f,1.0f));ueber(q,1,1,0,1.06f,ei(X,Y,0,.85f,.45f,.40f));}
    if(q.m==O_LID){ueber(q,2,7,.2f,.8f,.6f*linie(fr((y-11.9f)*.62f+.05f*x*x)-.5f,.09f));}
    if(q.m==O_PANZ||q.m==O_HELL){float a=sinf(x*2.1f+y*1.3f)*sinf(y*1.9f-p.z*1.7f+x*.4f);ueber(q,2,7,.25f,.9f,.45f*ss(.10f,.02f,fabsf(a-.25f))*ss(.2f,.6f,fr(x*.31f+y*.23f)));ueber(q,2,7,.1f,.9f,.35f*ss(.45f,.1f,k));}
    if(q.m==O_CAPE){float R=y*.62f+20;int z=(int)floorf(R);float ph=fr(p.x*.40f+(z&1)*.5f)-.5f,f=fr(R-1.5f*ph*ph);ueber(q,3,5,.35f,.72f,.75f*ss(.16f,.04f,f));ueber(q,4,1,.12f,mixf(.6f,1.1f,k),.55f*ss(.62f,.95f,f));}};
  auto T=[&](const char*n,Pose P,int teil,int w,int h,float ox,float oy,float lx){const float S=P.yaw<0?(teil==1?.87f:.92f):1.07f;F.teile.push_back({n,[=](V p){return skal(figur(ry(p*(1/S),-P.yaw),P,teil),S);},[=](V p){return ry(p*(1/S),-P.yaw);},ox,oy,P.lid+1,w,h,lx});};
  const float H=3.1416f,Q=-1.05f;
  T("V0",{0,0,0,0,0,0},3,24,24,0,-9.5f,0);T("V1",{0,1,0,0,0,0},3,24,24,0,-9.5f,0);T("V2",{0,2,0,0,0,0},3,24,24,0,-9.5f,0);
  // P: links unten, rechts gehoben; Ps gespiegelt
  T("P",{0,0,0,1.1f,.7f,-1.2f},3,24,24,0,-9.5f,0);T("Ps",{0,0,1.1f,0,-1.2f,.7f},3,24,24,0,-9.5f,0);
  T("H",{H,0,0,0,0,0},3,24,24,0,-9.5f,0);T("HP",{H,0,1.1f,0,-1.2f,.7f},3,24,24,0,-9.5f,0);T("HPs",{H,0,0,1.1f,.7f,-1.2f},3,24,24,0,-9.5f,0);
  T("K",{Q,0,0,0,0,0},1,16,16,1.0f,-12.0f,-.45f);T("S0",{Q,0,0,0,0,0},2,16,16,.3f,-5.6f,-.45f);T("S1",{Q,0,.9f,0,-1.8f,1.6f},2,16,16,.3f,-5.6f,-.45f);alle(F,v[1]);}
