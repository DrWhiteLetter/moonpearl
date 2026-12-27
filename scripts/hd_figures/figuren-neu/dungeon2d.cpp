// Eiswesen (Bogen 038): Geist aus Eis, halbes Bild wird im Spiel gespiegelt. Arme hoch, schraeg hoch, seitlich; Fuesse; Schmelzklumpen
#include "dungeon2_kern.h"
enum{E_NIX,E_EIS,E_TIEF,E_FROST,E_ZAPF,E_AUGE,E_MAUL,E_ZAHN,E_SOHLE};
static const float PAL[16][3]={{0},{255,255,255},{74,74,180},{222,90,32},{255,172,65},{41,41,41},{172,172,255},{123,115,238}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.62f,.42f,1.10f,1},{2,7,.0f,.9f,.6f,1.1f,.9f},{6,1,.0f,.85f,.62f,1.03f,.8f},{6,1,.0f,.9f,.62f,1.05f,1},{3,4,.1f,1,1.0f,1.22f,1},{5,2,.0f,.5f,.8f,1,0},{6,1,.4f,1,.8f,1.04f,.5f},{5,2,.1f,.4f,.8f,1,0}};
static inline V X(float x,float y,float z){return{x,12-y,z};} // Mitte x=0, y in Bildpunkten von oben
static inline float kant(V p,V r,float s){return ell(p,r)+s*(fabsf(sinf(p.x*1.3f+p.y*.9f))+fabsf(sinf(p.y*1.4f-p.x*.8f+p.z)));} // leicht facettiert
static void zapfen(Tr&t,V p,V a,float l,float r){u(t,kegel(p,a,a+V{0,-l,.2f},r,.08f),E_ZAPF);}
static Tr rumpf(V p,int pose){Tr t{1e9f,0};V s=sx(p);
  float b=smin(ell(p-X(0,11.2f,0),{6.6f,4.2f,4.2f}),ell(p-X(0,6.2f,1.2f),{4.7f,5.5f,4.6f}),2.2f);b=smin(b,ell(s-X(5.4f,10.2f,0),{2.5f,2.4f,2.6f}),1.5f);u(t,b,E_EIS);
  // Schneekappe mit Zapfenrand, Brauen
  float ka=std::max(b-.38f,4.9f+.9f*fabsf(sinf(p.x*1.25f+1.57f))-.18f*fabsf(p.x)-(12-p.y));ka=std::max(b-.38f,-(4.7f+.9f*fabsf(sinf(p.x*1.3f))-.05f*p.x*p.x-(12-p.y)));u(t,ka*.8f,E_FROST);
  float au=ell(rz(s-X(2.15f,8.0f,5.2f),.30f),{1.45f,1.0f,1.0f});u(t,au,E_AUGE);
  u(t,kegel(s,X(.8f,7.6f,5.9f),X(3.9f,5.9f,4.7f),.62f,.5f),E_FROST);
  float mu=ell(p-X(0,11.4f,4.2f),{2.3f,1.5f,1.3f});u(t,mu,E_MAUL);for(float x:{.55f,1.55f}){u(t,kegel(s,X(x,10.1f+.12f*x,5.3f),X(x,11.6f-.2f*x,5.6f),.42f,.07f),E_ZAHN);u(t,kegel(s,X(x,12.8f-.15f*x,5.2f),X(x,11.8f,5.5f),.36f,.07f),E_ZAHN);}
  // Bart aus Eiszapfen am Rumpf
  for(int i=0;i<4;i++)u(t,kegel(s,X(.9f+i*1.35f,13.0f-.35f*i,3.9f-.5f*i),X(.9f+i*1.3f,15.6f-.4f*i-.5f*(i&1),4.1f-.5f*i),.62f,.08f),E_ZAPF);
  auto arm=[&](float d,int){t.d=smin(t.d,d,1.6f);if(d<t.d+.4f)t.m=E_EIS;};
  auto hd=[&](V h,V r,float sp){V q=norm(cross(r,V{0,0,1}));u(t,ell(p-h,{1.7f,1.7f,1.7f}),E_EIS);for(int i=-1;i<=2;i++){float a=(i-.5f)*sp;V d=norm(r*cosf(a)+q*sinf(a));u(t,kegel(p,h+d*.7f,h+d*2.9f+V{0,0,.3f},.62f,.09f),E_ZAPF);}};
  for(int g=-1;g<=1;g+=2){int q=pose>=2?((g<0)==(pose==2)?1:2):pose; // 0 beide hoch, 1 schraeg hoch, 2 seitlich unten
    auto Y=[&](float x,float y,float z){return X(g*x,y,z);};
    if(pose==0){arm(kette(p,{{Y(5.4f,10,0),2.4f},{Y(9.5f,8.4f,.6f),2.15f},{Y(10.5f,4.2f,1),1.75f}},.8f),E_EIS);hd(Y(10.7f,3.4f,1.2f),{g*.05f,1,0},.52f);for(int i=0;i<3;i++)zapfen(t,p,Y(8.0f+i*1.35f,10.2f-i*1.1f,1.2f),3.4f-.3f*i,.72f);}
    else if(q==1){arm(kette(p,{{Y(5.4f,10,0),2.4f},{Y(9.0f,7.2f,.6f),2.1f},{Y(11.7f,4.6f,1),1.7f}},.8f),E_EIS);hd(Y(12.3f,3.9f,1.2f),norm({g*.75f,.66f,0}),.50f);for(int i=0;i<3;i++)zapfen(t,p,Y(7.6f+i*1.6f,9.4f-i*1.5f,1.2f),2.7f-.25f*i,.68f);}
    else{arm(kette(p,{{Y(5.4f,10,0),2.4f},{Y(9.2f,11.0f,.8f),2.15f},{Y(11.9f,11.9f,1.4f),1.8f}},.8f),E_EIS);hd(Y(12.3f,12.0f,1.6f),norm({g*.95f,-.25f,0}),.52f);for(int i=0;i<3;i++)u(t,kegel(p,Y(7.4f+i*1.6f,9.8f+i*.5f,1),Y(8.0f+i*1.7f,7.4f+i*.5f,1.2f),.68f,.09f),E_ZAPF);}}
  return t;}
static Tr fuss(V p,int pose){Tr t{1e9f,0};
  for(int g=-1;g<=1;g+=2){int q=pose==0?0:g<0?1:2;float x=q==1?5.0f:q==2?4.4f:4.6f,y=q==2?15.4f:16.0f;auto Y=[&](float a,float b,float z){return X(g*a,b,z);};
    u(t,smin(kegel(p,Y(3.0f,12.6f,-1),Y(x,y-1.0f,0),2.1f,1.7f),ell(p-Y(x,y,.8f),{2.2f,1.5f,2}),.9f),E_EIS);
    if(q==1)u(t,ell(p-Y(x-.1f,y+1.0f,1.4f),{1.8f,1.0f,1.5f}),E_SOHLE);
    for(int i=-1;i<=1;i++)u(t,kegel(p,Y(x+i*1.1f,y+.6f,2.2f),Y(x+i*1.35f,y+2.0f-(q==2?.5f:0),2.8f),.6f,.10f),E_ZAPF);}
  return t;}
static Tr klumpen(V p,float r){Tr t{1e9f,0};V s=sx(p);V c{0,-.1f,0};float d=kant(s-c,{7.2f*r,5.2f*r,4.6f*r},.10f);d=smin(d,ell(s-V{3.6f*r,1.6f*r,1.2f},{2.8f*r,3.0f*r,2.6f*r}),1.f);u(t,d,E_EIS);
  float ka=std::max(d-.3f,1.5f*r+.8f*fabsf(sinf(p.x*1.2f))-p.y);u(t,ka*.8f,E_FROST);for(float x:{1.8f,4.4f})u(t,kegel(s,V{x*r,2.0f*r,3.9f*r-.25f*x},V{x*r,-1.2f*r,4.3f*r-.25f*x},.65f,.08f),E_ZAPF);
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=fabsf(p.x),y=p.y;
    if(q.m==E_EIS){ // Tiefe, Lichtsaum unten, Spruenge
      float f=ss(.55f,.95f,n.z);ueber(q,2,7,.25f,.95f,.6f*ss(.75f,.95f,n.z)*ss(.95f,.4f,k));ueber(q,6,1,.35f,1.05f,.55f*ss(.75f,.25f,n.z)*ss(.1f,-.6f,n.y));
      float a=y*.9f+x*.55f+.5f*sinf(x*2.1f+y),b=x*1.1f-y*.5f+.4f*sinf(y*2.3f);float r=linie(fr(a*.32f)-.5f,.045f)*ss(.35f,.7f,fr(b*.27f+.2f));float r2=linie(fr(b*.36f)-.5f,.045f)*ss(.45f,.75f,fr(a*.33f+.6f));ueber(q,1,6,.15f,1.02f,.75f*std::max(r,r2)*f);
      ueber(q,1,1,0,1,.8f*ei(fr(x*.45f+y*.1f)-.5f,fr(y*.45f)-.5f,.1f,.1f,.09f,.09f,.03f)*(hsh(floorf(x*.45f+y*.1f),floorf(y*.45f))>.62f));}
    if(q.m==E_AUGE&&ges){float X=x-2.15f,Y=y-4.0f;ueber(q,4,1,.55f,1.15f,ei(X,Y,-.1f,-.05f,.75f,.62f,.3f));ueber(q,5,3,.1f,.9f,ei(X,Y,-.35f,-.1f,.26f,.55f));}
    if(q.m==E_FROST)ueber(q,6,7,.3f,.95f,.45f*ss(.75f,.95f,sinf(x*1.1f+y*2.6f+.7f*sinf(x*2.3f))));};
  auto T=[&](const char*n,std::function<Tr(V)>f,int g,int w,int h){F.teile.push_back({n,[=](V p){return f(blick(p));},[](V p){return blick(p);},0,0,g,w,h,0});};
  T("A",[](V p){return rumpf(p,0);},1,32,24);T("B",[](V p){return rumpf(p,2);},1,32,24);
  T("C",[](V p){return rumpf(p,3);},1,32,24);T("F0",[](V p){return fuss(p-V{0,3,0},0);},0,32,24);T("F1",[](V p){return fuss(p-V{0,3,0},1);},0,32,24);T("K0",[](V p){return klumpen(p,1);},0,16,16);T("K1",[](V p){return klumpen(p,.86f);},0,16,16);alle(F,v[1]);}
