// Terrorpin (Bogen 042): dunkle Panzerschildkroete, zwei Schritte und auf dem Ruecken liegend
#include "dungeon2_kern.h"
enum{T_NIX,T_PANZ,T_PLATTE,T_RAND,T_HAUT,T_ROT,T_BAUCH,T_NAGEL,T_AUGE};
static const float PAL[16][3]={{0},{255,255,255},{205,49,16},{172,90,32},{246,164,106},{41,41,41},{213,197,65},{156,139,24}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{5,7,.0f,.20f,.80f,1.25f,.6f},{5,7,.0f,.26f,.9f,1.55f,.45f},{7,6,.1f,1,.62f,1.10f,.9f},{3,4,.1f,1,.62f,1.05f,.2f},{2,4,.0f,.22f,.65f,1.18f,1},{4,1,.0f,.28f,.70f,1.05f,.2f},{4,1,.4f,1,.7f,1.05f,.5f},{1,1,0,0,.95f,1.05f,0}};
static void bein(Tr&t,V p,V a,V b,float r){V d=norm(b-a),q=norm(cross(d,V{0,1,.1f}));float f=smin(kegel(p,a,b,r*.95f,r),ell(p-b,{r*1.12f,r*.95f,r*1.12f}),.5f);u(t,f,T_HAUT);for(int i=-1;i<=1;i++)u(t,kegel(p,b+q*(i*r*.62f)+d*(r*.6f),b+q*(i*r*.75f)+d*(r*1.35f),.42f,.12f),T_NAGEL);}
static Tr steh(V p,int s){Tr t{1e9f,0};V m=sx(p);float g=hypotf(p.x,p.z),w=atan2f(p.x,p.z);float hub=s?-.35f:0;V o=p-V{0,hub,0};
  float k=ell(o-V{0,2.3f,-.4f},{6.6f,7.6f,6.4f});k=std::max(k,1.7f-o.y);u(t,k,T_PANZ);
  // Platten: Kranz aus sechs, darueber die Mittelplatte
  for(int i=0;i<6;i++){float a=i*1.0472f+.5236f;V n=norm({sinf(a)*1.0f,.62f,cosf(a)*1.0f});float d=dot(o-V{0,2.3f,-.4f},n);V r=(o-V{0,2.3f,-.4f})-n*d;u(t,std::max(k-.30f,len(r)-2.35f),T_PLATTE);}
  u(t,std::max(k-.30f,hypotf(p.x,p.z+.3f)-2.2f)*.8f,T_PLATTE);
  float ra=sqrtf(powf(hypotf(p.x,p.z+.4f)-6.6f-.18f*sinf(w*12),2)+powf(o.y-1.9f,2)*1.4f)-.78f;u(t,ra*.8f,T_RAND);
  // Edelstein vorn oben und rote Noppen
  auto pk=[&](float x,float yy,float z,float r){V n=norm(V{x,yy,z});V c=V{0,2.3f,-.4f}+V{n.x*6.5f,n.y*7.4f,n.z*6.3f};u(t,ell(p-V{0,hub,0}-c,{r,r,r}),T_ROT);};
  pk(0,.80f,.55f,1.85f);for(int g2=-1;g2<=1;g2+=2){pk(g2*.72f,.85f,-.35f,1.15f);pk(g2*.88f,.50f,.42f,.85f);pk(g2*.42f,.22f,.95f,.72f);}pk(0,.62f,-.95f,.95f);
  float l=s?1.0f:0;for(int g2=-1;g2<=1;g2+=2){bein(t,p,{g2*4.0f,1.4f,3.6f},{g2*(5.4f+.5f*l*(g2>0?1:-.4f)),1.15f,5.2f+(g2>0?l:-l)*.8f},1.35f);bein(t,p,{g2*4.4f,1.4f,-3.4f},{g2*(6.2f),1.2f,-4.4f+(g2>0?-l:l)*.9f},1.25f);}
  // Kopf unter dem Rand
  u(t,smin(ell(p-V{0,1.6f,7.3f},{1.75f,1.45f,1.6f}),kegel(p,{0,1.3f,8.2f},{0,.8f,9.2f},.8f,.4f),.5f),T_HAUT);u(t,ell(m-V{.95f,2.1f,8.35f},{.52f,.5f,.42f}),T_AUGE);
  return t;}
static V B(float x,float y,float z){return{x-8,8-y,z};}
static Tr liegt(V p){Tr t{1e9f,0};V m=sx(p);float g=hypotf(p.x*.97f,p.y),w=atan2f(p.y,p.x);
  float sch=ell(p-V{0,0,-1.5f},{6.6f,6.7f,3.6f});u(t,sch,T_PANZ);float ra=sqrtf(powf(g-5.9f-.16f*sinf(w*12),2)+powf(p.z-.4f,2))-.75f;u(t,ra*.85f,T_RAND);
  float ba=ell(p-V{0,.5f,.4f},{4.9f,4.8f,2.7f});u(t,ba,T_BAUCH);
  for(auto&q:{B(2.6f,2.4f,2),B(13.2f,3.2f,2),B(2.8f,11.6f,2),B(13.4f,10.8f,2)}){V a=V{q.x*.62f,q.y*.62f,1.0f};bein(t,p,a,V{q.x,q.y,2.4f},1.35f);}
  u(t,smin(ell(p-B(8,14.0f,2.4f),{1.8f,1.35f,1.5f}),kegel(p,B(8,13.0f,2),B(8,11.6f,1.6f),1.2f,1.1f),.5f),T_HAUT);u(t,ell(m-V{.9f,-6.1f,3.4f},{.55f,.55f,.45f}),T_AUGE);u(t,kegel(p,B(8,2.2f,1),B(8,.9f,1.2f),.8f,.25f),T_HAUT);
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y,z=p.z;
    if(q.m==T_PLATTE)ueber(q,7,6,.2f,.9f,.55f*linie(fr((hypotf(x,z)*.9f+.1f*y)*.62f)-.5f,.09f));
    if(q.m==T_HAUT)ueber(q,3,5,.15f,.85f,.40f*ss(.55f,.9f,sinf(x*4.3f+y)*sinf(z*3.7f+y*4)));
    if(q.m==T_RAND)ueber(q,7,5,.4f,.75f,.55f*ss(.55f,.95f,-sinf(atan2f(x,ges==1?z:y)*12)));
    if(q.m==T_BAUCH){float w=.65f*std::max(linie(x,.2f),std::max(linie(y-2.4f,.18f),std::max(linie(y-.4f,.18f),linie(y+1.7f,.18f))));ueber(q,3,5,.12f,.85f,w);}
    if(q.m==T_AUGE){float X=fabsf(x);if(ges==1){ueber(q,5,5,0,1,ei(X,y,.80f,2.0f,.26f,.34f));ueber(q,3,5,.3f,.8f,ss(-.05f,.1f,y-2.12f-.45f*(X-.85f)));}else{float a=X-.9f,b=y+6.1f;ueber(q,5,5,0,1,std::max(linie(a-b,.24f),linie(a+b,.24f)));}}
    if(q.m==T_ROT)ueber(q,1,4,.2f,1.05f,.8f*ss(.90f,.96f,dot(n,norm(V{-.35f,.8f,.6f}))));};
  auto S=[&](const char*n,int s){F.teile.push_back({n,[=](V p){return skal(steh(p*(1/.97f),s),.97f);},[=](V p){return p*(1/.97f);},0,-3.6f,1});};
  S("A",0);S("B",1);F.teile.push_back({"C",[](V p){return liegt(blick(p));},[](V p){return blick(p);},0,0,2});alle(F,v[1]);}
