// Bogen 030: Panzerkaefer (Hardhat), Mini-Moldorm, Mini-Helmasaurus samt Sturzbildern
#include "dungeon1.h"
enum{N_,H_HELM,H_KREMPE,H_HAUT,H_LEIB,H_BEIN,H_KLAUE,H_NIET,M_PANZ,M_BORSTE,M_AUGE,M_KERN,M_PLATTE_,S_MASKE,S_RAND,S_LEIB,S_BEIN,S_KLAUE,S_BAUCH,S_KAMM,S_SCHWANZ};
static const float PH[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float PM[16][3]={{0},{255,255,255},{180,189,49},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}};
static const float PS[16][3]={{0},{255,255,255},{213,205,74},{172,90,32},{246,164,106},{41,41,41},{123,205,32},{74,156,8}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.45f,.5f,1.12f,1.f},{6,1,.15f,.92f,.62f,1.04f,.6f},{3,4,.35f,1,.6f,1.05f,0},{3,5,.35f,.1f,.45f,.85f,0},{3,4,.2f,1,.65f,1.08f,.3f},{4,1,.35f,1,.75f,1.05f,.5f},{6,1,.3f,1,.8f,1.1f,1},
 {3,4,.0f,.85f,.55f,1.12f,.7f},{4,1,.5f,1,.8f,1.05f,0},{6,1,.35f,1,.72f,1.04f,1},{7,6,.0f,.7f,.6f,1.15f,1},{3,4,.35f,1,.7f,1.15f,.6f},
 {7,6,.0f,.85f,.5f,1.12f,1},{7,6,.45f,1,.65f,1.2f,.6f},{3,4,.0f,.5f,.55f,1.1f,.3f},{3,4,.35f,1,.65f,1.08f,.2f},{4,1,.45f,1,.75f,1.05f,.4f},{4,1,.05f,.6f,.72f,1.05f,0},{2,1,.0f,.5f,.6f,1.1f,.6f},{3,4,.3f,.95f,.65f,1.1f,.2f}};
// ---- Panzerkaefer, Bildraum, Mitte = Mitte des Helmblocks
static void helm(Tr&t,V b){V s=b;s.x=fabsf(b.x);
  float k=ell(b-V{0,2.5f,0},{5.4f,4.9f,5.2f});V w=welt(b-V{0,-1.0f,0});k=std::max(k,-1.6f-w.y);
  float naht=std::min(fabsf(b.x),1e9f);k-=.32f*ss(.75f,.45f,naht);u(t,k,H_HELM);
  float a=atan2f(w.x,w.z),R=5.75f+.28f*cosf(a*10),q=sqrtf(w.x*w.x+w.z*w.z*1.12f)-R;float yy=w.y+.35f-.045f*w.x*w.x*.6f-.18f*cosf(a*10);
  float kr=(sqrtf(q*q*.45f+yy*yy)-.78f)*.8f;kr=smin(kr,kette(s,{{5.6f,-1.0f,.4f},{6.6f,.4f,.2f},{6.75f,3.1f,0}},{1.0f,.85f,.12f}),.6f);u(t,kr,H_KREMPE);
  for(float x:{1.8f,4.3f})u(t,len(s-V{x,-.35f-.02f*x*x,5.2f-.11f*x*x})-.42f,H_NIET);
  u(t,ell(b-V{0,7.0f,.4f},{.8f,.65f,.8f}),H_NIET);}
static void gesichtH(Tr&t,V b){float f=smin(ell(b-V{0,-4.3f,.8f},{4.6f,2.75f,3.4f}),ell(b-V{0,-5.7f,3.0f},{1.7f,1.1f,1.6f}),.8f);u(t,f,H_HAUT);}
static void beine(Tr&t,V b,int ph){ // Mitte = Mitte des Beinblocks
  u(t,ell(b-V{0,.2f,-1.5f},{5.0f,3.6f,3.6f}),H_LEIB);V s=b;s.x=fabsf(b.x);
  V k1=ph?V{6.3f,-.3f,1.2f}:V{6.3f,1.7f,1.2f},f1=ph?V{6.1f,-4.0f,2.2f}:V{5.4f,-3.0f,2.4f},k2=ph?V{3.9f,-.2f,3.2f}:V{3.5f,-1.1f,3.2f},f2=ph?V{3.1f,-4.4f,4.4f}:V{2.7f,-5.5f,4.4f};
  u(t,kette(s,{{3.2f,1.4f,.8f},k1,k1+(f1-k1)*.62f},{1.1f,1.05f,.95f}),H_BEIN);u(t,kegel(s,k1+(f1-k1)*.6f,f1,1.05f,.35f),H_KLAUE);
  u(t,kette(s,{{1.6f,.8f,1.8f},k2,k2+(f2-k2)*.62f},{1.05f,1.1f,.95f}),H_BEIN);u(t,kegel(s,k2+(f2-k2)*.6f,f2,1.05f,.35f),H_KLAUE);}
static Fn kaefer(int was,int ph){return[=](V p){Tr t{1e9f,0};V b=bild(p);if(was&1){helm(t,b);gesichtH(t,b);}if(was&2)beine(t,b-V{0,was&1?-4.6f:0,was&1?-1.6f:0},ph);return t;};}
// ---- Mini-Moldorm, Bildraum
static Fn glied(int n){return[=](V p){V b=bild(p);Tr t{1e9f,0};
  if(n==0||n==1){float R=n?4.3f:6.35f;float r=hypotf(b.x,b.y),a=atan2f(b.y,b.x);float k=len(b)-R;
    // Schalenringe wie Schuppenpanzer
    float s1=r/R;k-=.42f*ss(.93f,.80f,s1)*(s1>.55f?ss(.55f,.62f,s1):0)*(1+.35f*cosf(a*8));k-=n?0:.30f*ss(.52f,.44f,s1);u(t,k,M_PANZ);
    for(int i=0;i<4;i++)for(int g=-1;g<=1;g+=2){float w=i*1.5708f+g*(n?.33f:.22f);V d{cosf(w),sinf(w),.12f};u(t,kegel(b,d*(R-.3f),d*(R+1.35f),.55f,.12f),M_BORSTE);}
    if(n){u(t,ring(rx(b-V{0,0,R-.25f},1.5708f),1.75f,.55f),M_AUGE);u(t,ell(b-V{0,0,R-.4f},{1.35f,1.35f,1.0f}),M_KERN);}}
  if(n==2)u(t,len(b)-2.85f,M_AUGE);
  if(n==3){u(t,len(b)-2.35f,M_PANZ);u(t,ring(rx(b,.35f),2.1f,.5f),M_PLATTE_);}
  return t;};}
// ---- Mini-Helmasaurus, Welt, Boden y=0, Blick nach +z
static Fn saurus(float lauf,float hut){return[=](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float ru=smin(ell(p-V{0,3.7f,-1.7f},{3.5f,3.2f,3.4f}),ell(p-V{0,3.6f,.6f},{2.9f,2.8f,2.6f}),1.2f);ru-=.16f*ss(.2f,.9f,sinf(p.z*2.3f))*ss(2.5f,4.5f,p.y);u(t,ru,S_LEIB);
  u(t,ell(p-V{0,2.6f,-1.5f},{2.7f,2.35f,3.2f}),S_BAUCH);
  // Maske: grosser glatter Schild, unten zur Schnauze gezogen
  V m=rx(p-V{0,4.7f+hut,2.7f},.12f);float ma=ell(m,{4.9f,4.5f,3.7f});ma=smin(ma,ell(m-V{0,-2.6f,2.5f},{2.3f,1.9f,1.7f}),1.8f);ma-=.25f*ss(.7f,.35f,fabsf(m.x))*ss(-.5f,1,m.y);float ha=std::max(ma,.1f-m.z-.35f*fabsf(m.y)*.3f);ha=std::max(ha,-ell(m-V{0,-.5f,-.6f},{4.3f,3.9f,3.2f}));u(t,ha*.9f,S_MASKE);
  u(t,std::max(ma-.35f,fabsf(m.z-.45f)-.5f)*.85f,S_RAND);
  for(int i=0;i<3;i++)u(t,kegel(m,{0,3.9f-i*.2f-(i==2?1.1f:0),1.2f+i*1.05f-(i==0?.5f:0)},{0,5.4f-i*.75f-(i==2?.7f:0),.2f+i*1.1f},.75f-.1f*i,.12f),S_KAMM);
  u(t,kegel(m,{0,-2.0f,4.0f},{0,-1.1f,5.2f},.8f,.15f),S_KAMM);
  for(int g=-1;g<=1;g+=2)for(int v=0;v<2;v++){float q=lauf*g*(v?1:-1);V hu{g*2.7f,2.6f,v?-2.9f:1.4f},f{g*3.5f,.75f+std::max(0.f,q)*.8f,hu.z+.5f+q*1.5f};u(t,kegel(p,hu,f,1.45f,1.05f),S_BEIN);u(t,ell(p-f-V{0,-.05f,.6f},{1.2f,.8f,1.4f}),S_BEIN);for(float o:{-.65f,0.f,.65f})u(t,kegel(p,f+V{o,-.2f,1.4f},f+V{o*1.3f,-.45f,2.3f},.38f,.12f),S_KLAUE);}
  float w=.6f*lauf;V a[]={{0,4.6f,-4.0f},{w,6.2f,-5.7f},{1.0f+w,8.2f,-5.6f},{2.4f+w,9.2f,-4.2f}};float sw=kette(p,{a[0],a[1],a[2],a[3]},{1.5f,1.15f,.85f,.6f});sw-=.1f*sinf(p.y*4.5f);u(t,sw,S_SCHWANZ);u(t,ell(p-V{3.0f+w,9.2f,-3.8f},{1.05f,.95f,.95f}),S_KLAUE);
  return t;};}
int main(int c,char**v){
  Figur H;H.pal=PH;H.st=ST;H.deko=[](Probe&q,V p,V n,int ges,float k,float sp){V b=bild(p);float x=b.x,y=b.y,ax=fabsf(x);
    if(q.m==H_HAUT){ueber(q,5,3,.3f,.7f,.75f*ss(-4.6f,-3.0f,y));
      for(int s=-1;s<=1;s+=2){float X=(x-s*2.45f)*s,Y=y+4.95f,ob=.55f+.35f*X;float a=ei(X,Y,0,0,1.55f,1.25f)*ss(.12f,-.12f,Y-ob);ueber(q,5,5,0,.9f,ei(X,Y,0,0,1.95f,1.65f));ueber(q,2,1,.05f,1.25f,a);ueber(q,1,2,.15f,1.1f,ei(X,Y,-.1f,-.1f,.62f,.7f)*a);ueber(q,5,5,0,1,ei(X,Y,-.15f,-.1f,.28f,.5f)*a);}
      ueber(q,5,5,0,.9f,.9f*lin(y+6.45f-.10f*x*x,.26f)*(ax<1.5f));}
    if(q.m==H_HELM){ueber(q,7,5,.25f,.8f,.65f*(lin(ax-.75f,.2f)));ueber(q,1,6,.2f,1.0f,.9f*ei(x,y,2.7f,4.6f,1.0f,1.3f,.5f)+.8f*ei(x,y,3.6f,2.7f,.4f,.5f,.4f));ueber(q,7,5,.3f,.8f,.5f*lin(hypotf(x*.93f,y-2.5f+.4f*0)-20,.1f));}
    if(q.m==H_KREMPE&&y>-.2f)ueber(q,7,6,.6f,.95f,.5f*ss(.7f,1.f,sinf(y*5)));};
  dazu(H,"H0",kaefer(1,0));dazu(H,"H1",kaefer(2,0));dazu(H,"H2",kaefer(2,1));
  auto K=[&](const char*n,float sc,float oy,int bw,int bh){dazu(H,n,kaefer(3,1),0,sc,0,oy,nullptr,bw,bh);};K("H3",.82f,.95f,16,16);K("H4",.66f,.6f,16,16);K("H5",.48f,.5f,16,16);K("H6",.36f,.45f,8,8);alle(H,v[1]);
  Figur M;M.pal=PM;M.st=ST;M.deko=[](Probe&q,V p,V n,int ges,float k,float sp){V b=bild(p);float r=hypotf(b.x,b.y),a=atan2f(b.y,b.x);
    if(q.m==M_PANZ&&ges<2){float R=ges?4.3f:6.35f,z=r/R;ueber(q,3,5,.45f,.75f,.75f*lin(z-.55f,.05f*(ges?1.4f:1)));ueber(q,3,5,.45f,.75f,.6f*(z>.56f)*ss(.965f,1.f,fabsf(cosf(a*4+.785f))));
      if(!ges){ueber(q,4,1,.55f+.4f*ss(3.2f,0,r),mixf(.85f,1.1f,k),ss(3.35f,2.6f,r));ueber(q,3,4,.3f,.95f,.8f*lin(r-1.9f,.24f));ueber(q,1,1,0,1.05f,ss(1.4f,.9f,r));}}
    if(q.m==M_AUGE&&ges==2){ueber(q,5,5,0,.8f,ei(b.x,b.y,0,0,1.35f,1.35f,.2f));ueber(q,1,1,0,1.1f,ei(b.x,b.y,-.55f,.6f,.5f,.5f,.15f));ueber(q,6,1,.4f,1,.7f*ei(b.x,b.y,.55f,-.5f,.28f,.28f,.1f));}};
  dazu(M,"M0",glied(0),0);dazu(M,"M1",glied(1),1);dazu(M,"M2",glied(2),2,1,0,0,nullptr,8,8);dazu(M,"M3",glied(3),3,1,0,0,nullptr,8,8);alle(M,v[1]);
  Figur S;S.pal=PS;S.st=ST;S.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y;
    if(q.m==S_MASKE&&p.z>3){for(int s=-1;s<=1;s+=2){float X=(x-s*2.35f)*s,Y=y-4.35f-.35f*X;ueber(q,5,5,0,.9f,ei(X,Y,.1f,0,1.55f,.95f));float a=ei(X,Y,.1f,-.1f,1.15f,.6f);ueber(q,2,1,.45f,1.2f,a);ueber(q,5,5,0,.9f,a*ei(X,Y,-.15f,0,.32f,.8f));
        ueber(q,5,7,.3f,.8f,.9f*ei(x,y,s*.75f,2.6f,.3f,.24f));ueber(q,7,5,.35f,.85f,.6f*strich(X,y,1.7f,6.6f,.5f,7.6f,.22f));ueber(q,7,5,.35f,.85f,.6f*strich(X,y,2.1f,2.6f,.5f,1.9f,.22f));}
      ueber(q,1,6,.15f,1.05f,.75f*ei(x,y,-1.9f,6.6f,1.1f,.8f,.5f));}
    if(q.m==S_LEIB){ueber(q,3,5,.4f,.85f,.55f*ss(-.7f,-.95f,sinf(p.z*2.3f))*ss(2.2f,3.4f,y));}
    if(q.m==S_BAUCH)ueber(q,3,4,.35f,.95f,.8f*std::max(ss(.6f,.9f,sinf(p.z*2.4f)),lin(x,.22f)));
    if(q.m==S_SCHWANZ)ueber(q,3,5,.2f,.9f,.5f*ss(.5f,.9f,sinf(y*4.5f)));};
  auto D=[](float yaw){return[=](V p){return ry(p,-yaw);};};
  dazu(S,"S0",saurus(.25f,0),0,1.0f,-.5f,-4.7f,[](V p){return rx(p-V{0,4,0},-.42f)+V{0,4,0};});dazu(S,"S1",saurus(.55f,0),0,1.03f,.8f,-4.5f,D(-1.15f));dazu(S,"S2",saurus(-.55f,-.35f),0,1.03f,.8f,-4.5f,D(-1.15f));dazu(S,"S3",saurus(.3f,0),0,1.03f,0,-3.2f,D(3.1416f));
  auto U=[](float rol){return[=](V p){V q=rz(bild(p),rol);q=rx(q,1.45f);return q+V{0,4.2f,-.6f};};};
  dazu(S,"S4",saurus(.5f,0),0,.98f,0,0,U(.65f));dazu(S,"S5",saurus(.5f,0),0,.76f,0,0,U(.8f));dazu(S,"S6",saurus(.5f,0),0,.56f,0,0,U(1.1f));dazu(S,"S7",saurus(.5f,0),0,.38f,0,0,U(1.7f),8,8);alle(S,v[1]);}
