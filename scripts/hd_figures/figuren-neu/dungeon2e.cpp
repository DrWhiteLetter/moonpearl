// Zazak (Bogen 040): aufrechter Echsenkrieger mit Flammenmaehne. Koepfe vorn, seitlich, hinten, vorn/seitlich mit offenem Maul; Koerper vorn, hinten (24 breit), zwei Schritte seitlich
#include "dungeon2_kern.h"
enum{Z_NIX,Z_SCHUPP,Z_HELL,Z_AUGE,Z_FLAMME,Z_ZAHN,Z_MAUL,Z_ZUNGE,Z_LEDER,Z_GOLD,Z_CAPE,Z_NACHT,Z_NAGEL,Z_BRUST};
static const float PAL[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.42f,.48f,1.08f,.6f},{7,6,.35f,1,.6f,1.05f,.5f},{1,1,0,0,.92f,1.06f,0},{4,1,.05f,.85f,.85f,1.12f,.2f},{4,1,.35f,1,.7f,1.05f,.6f},{5,3,.0f,.25f,.8f,1,0},{4,3,.4f,.1f,.7f,1.05f,.6f},{3,4,.0f,.4f,.48f,1.02f,.6f},{4,1,.0f,.55f,.68f,1.08f,1},{2,2,0,0,.50f,1.12f,.35f},{5,5,0,0,.8f,1,0},{1,4,.25f,.0f,.7f,1.04f,.8f},{3,4,.35f,1,.6f,1.06f,.4f}};
static Tr kopfZ(V p,int maul){Tr t{1e9f,0};V s=sx(p);
  float k=smin(ell(p-V{0,.6f,-.7f},{4.9f,4.8f,4.6f}),ell(s-V{2.9f,-2.0f,.3f},{2.2f,2.3f,2.9f}),1.2f);
  k=smin(k,kegel(s,{.9f,1.9f,4.0f},{3.9f,3.3f,2.2f},.9f,.75f),.5f);                       // Brauenwulst
  float sn=smin(ell(p-V{0,-1.7f,3.2f},{3.0f,1.9f,3.7f}),ell(s-V{1.2f,-1.35f,5.9f},{1.25f,1.1f,1.3f}),.8f);k=smin(k,sn,.9f);
  k=smin(k,kegel(s,{4.4f,.2f,-1.0f},{6.5f,1.7f,-3.0f},1.0f,.15f),.6f);                    // Wangenstachel
  u(t,k,Z_SCHUPP);float tief=maul?-4.6f:0;
  float uk=smin(ell(p-V{0,-3.5f+tief*.62f,2.7f},{2.9f,1.15f,3.3f}),ell(s-V{2.5f,-3.0f+tief*.4f,.2f},{1.6f,1.5f,2.4f}),1.0f);u(t,uk,Z_HELL);
  if(maul){u(t,ell(p-V{0,-3.9f,2.2f},{2.75f,2.6f,2.7f}),Z_MAUL);u(t,kette(p,{{{0,-5.4f,1.5f},1.2f},{{0,-5.4f,4.2f},1.1f},{{0,-5.4f,5.6f},.6f}}),Z_ZUNGE);
    for(float x:{.8f,1.9f})u(t,kegel(s,{x,-5.8f,5.4f-.5f*x},{x,-4.3f,5.7f-.5f*x},.42f,.08f),Z_ZAHN);}
  // Hauer
  u(t,kette(s,{{{2.3f,-2.6f,4.6f},.62f},{{2.75f,-4.2f,5.0f},.55f},{{2.55f,-5.6f-(maul?-.6f:0),5.5f},.08f}},.2f),Z_ZAHN);for(float x:{.7f,1.5f})u(t,kegel(s,{x,-2.9f,6.0f-.4f*x},{x,-3.9f,6.2f-.4f*x},.34f,.06f),Z_ZAHN);
  u(t,ell(s-V{2.55f,.95f,3.0f},{1.45f,1.25f,1.3f}),Z_AUGE);
  // Flammenmaehne: Zungen von der Stirn bis in den Nacken
  static const V FA[]={{0,3.9f,2.6f},{0,5.0f,.6f},{0,5.0f,-1.8f},{0,3.6f,-3.8f},{0,1.2f,-4.9f},{0,-1.0f,-5.0f}},FB[]={{0,7.6f,3.0f},{0,9.0f,-.4f},{0,8.8f,-3.6f},{0,6.6f,-6.4f},{0,3.2f,-7.6f},{0,-.6f,-7.2f}};
  float f=1e9f;for(int i=0;i<6;i++){V m=(FA[i]+FB[i])*.5f+V{(i&1)?.35f:-.35f,-.2f,-.3f};f=smin(f,kette(p,{{FA[i],1.5f},{m,1.15f},{FB[i]+V{(i&1)?-.5f:.5f,0,0},.10f}}),.35f);
    if(i<5)f=smin(f,kette(s,{{FA[i]+V{1.2f,-.5f,-.4f},1.1f},{FA[i]+(FB[i]-FA[i])*.45f+V{1.9f,-.3f,-.4f},.85f},{FA[i]+(FB[i]-FA[i])*.85f+V{1.7f,-.2f,-.6f},.10f}}),.35f);}
  u(t,f,Z_FLAMME);return t;}
struct Pose{float yaw;V hl,hr,fl,fr;};
static Tr leib(V p,const Pose&P){Tr t{1e9f,0};V o=p,s=sx(p);
  float r=smin(ell(o-V{0,7.6f,0},{4.5f,3.6f,3.2f}),ell(o-V{0,4.2f,0},{3.5f,2.3f,2.9f}),1.5f);u(t,r,Z_SCHUPP);
  u(t,kegel(o,{0,9.5f,0},{0,12,.4f},2.6f,2.3f),Z_NACHT);
  float kr=sqrtf(powf(sqrtf(o.x*o.x+o.z*o.z*1.2f)-3.0f,2)+powf(o.y-10.0f+.18f*o.z,2)*1.2f)-.85f;u(t,kr,Z_SCHUPP);
  // Brustplatte, Lendengurt mit Schnalle, Schurz
  float br=std::max(ell(o-V{0,7.6f,.35f},{4.35f,3.3f,3.35f}),std::max(-o.z+.2f,o.y-9.4f));u(t,br-.15f,Z_BRUST);u(t,std::max(std::max(br-.42f,-o.z+.2f),std::max(fabsf(o.y-8.9f)-.42f,-o.z)),Z_LEDER);
  float g=sqrtf(o.x*o.x+o.z*o.z*1.3f);u(t,std::max(fabsf(g-3.75f)-.5f,fabsf(o.y-4.9f)-.75f)-.08f,Z_LEDER);u(t,ell(o-V{0,4.8f,3.6f},{1.25f,1.15f,.75f}),Z_GOLD);
  for(float x:{2.3f})u(t,len(s-V{x,4.9f,2.95f})-.42f,Z_GOLD);
  float rs=g-mixf(4.6f,3.6f,cl((o.y-2.2f)/2.4f,0,1))-.15f*sinf(atan2f(o.x,o.z)*9);u(t,std::max(std::max(rs*.75f,o.y-4.6f),2.3f+.35f*fabsf(sinf(atan2f(o.x,o.z)*4.5f))-o.y),Z_LEDER);
  // Umhang hinten
  float y=o.y;float ca=(g-mixf(6.0f,3.9f,cl((y-1.8f)/8.0f,0,1))-.28f*sinf(atan2f(o.x,-o.z)*8)*ss(9,4,y))*.7f;ca=std::max(ca,std::max(std::max(y-10.1f,1.9f+.35f*sinf(o.x*2.1f)-y),o.z+.7f));ca=std::max(ca,-(ca+.9f)*.0f-9);u(t,ca,Z_CAPE);
  for(int g=-1;g<=1;g+=2){V a{g*4.5f,9.0f,0},ha=g<0?P.hl:P.hr;V el=knick(a,ha,3.0f,3.0f,{g*.8f,-.4f,-.5f});
    u(t,ell(o-V{g*4.7f,9.3f,0},{2.1f,1.7f,2.1f}),Z_SCHUPP);
    for(int i=0;i<3;i++)u(t,kegel(o,{g*(4.2f+i*.9f),10.2f-i*.7f,.4f-i*.2f},{g*(5.2f+i*1.35f),12.3f-i*1.35f,.2f-i*.3f},.72f,.08f),Z_ZAHN);
    u(t,kette(o,{{a,1.45f},{el,1.25f},{ha,1.2f}}),Z_SCHUPP);V d=norm(ha-el);float L=len(ha-el),al=dot(o-el,d);float st=kegel(o,el+d*(L*.30f),ha,1.55f,1.45f);u(t,st,Z_LEDER);for(float q:{.32f,.98f})u(t,std::max(st-.2f,fabsf(al-L*q)-.26f),Z_GOLD);
    V hc=ha+d*.95f,q=norm(cross(d,V{0,1,.3f}));u(t,ell(o-hc,{1.35f,1.3f,1.35f}),Z_HELL);for(int i=-1;i<=1;i++)u(t,kegel(o,hc+q*(i*.85f)+d*.6f,hc+q*(i*1.05f)+d*2.1f,.5f,.10f),Z_NAGEL);}
  for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr;u(t,kegel(o,{g*1.9f,3.3f,0},f+V{0,1.5f,-.4f},1.7f,1.25f),Z_SCHUPP);V b=ry(o-f,-g*.3f);float bo=ell(b-V{0,.8f,.7f},{1.6f,1.05f,2.1f});bo=std::max(bo,-b.y);u(t,bo,Z_HELL);for(int i=-1;i<=1;i++)u(t,kegel(b,{i*.95f,.55f,2.1f},{i*1.15f,.2f,3.4f},.5f,.08f),Z_NAGEL);}
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y,z=p.z;
    if(q.m==Z_SCHUPP||q.m==Z_HELL){float a=atan2f(x,z+.01f)*(ges?5.5f:5.0f),r=(ges?y:y)*1.35f;int zi=(int)floorf(r+20);float ph=fr(a*.75f+(zi&1)*.5f)-.5f,b=fr(r)-1.7f*ph*ph;ueber(q,7,5,.35f,.72f,.42f*linie(b,.2f));ueber(q,6,1,.1f,1,.18f*ss(.2f,.45f,b)*ss(.8f,.45f,b)*k);
      if(ges&&q.m==Z_SCHUPP){float X=fabsf(x)-1.15f,Y=y+.95f;if(z>5.2f)ueber(q,5,5,0,1,ei(X,Y,0,0,.42f,.36f));ueber(q,6,1,.05f,1,.45f*ei(x,z,0,3.8f,1.5f,2.6f,.7f)*(n.y>.2f));}}
    if(q.m==Z_AUGE){float X=fabsf(x)-2.4f,Y=y-.75f;float o0=ges==2?.5f:-.2f;ueber(q,2,5,.1f,.9f,ei(X,Y,o0,-.15f,.62f,.72f));ueber(q,5,5,0,1,ei(X,Y,o0,-.15f,.30f,.62f));ueber(q,1,1,0,1.05f,ei(X,Y,o0-.25f,.15f,.18f,.18f));float o=.55f+.36f*X;ueber(q,7,5,.6f,.7f,ss(-.08f,.12f,Y-o));}
    if(q.m==Z_FLAMME){float w=sinf(x*4.2f+y*.9f+sinf(y*1.1f)*1.3f)*.5f+.5f;ueber(q,4,3,.35f,1.0f,.55f*ss(.55f,.95f,w));ueber(q,1,1,0,1.05f,.55f*ss(.35f,.05f,w)*k);}
    if(q.m==Z_BRUST){ueber(q,3,5,.35f,.8f,.7f*linie(x,.16f)*(y<8.2f));ueber(q,3,5,.35f,.8f,.65f*linie(y-6.9f+.06f*x*x,.17f));ueber(q,3,5,.35f,.8f,.5f*linie(y-5.9f+.04f*x*x,.15f));}
    if(q.m==Z_CAPE){float m=std::max(linie(fr(x*.33f+.5f*floorf(y*.42f)+.02f)-.5f,.05f)*ss(.2f,.35f,fr(y*.42f))*0,0.f);float w=sinf(atan2f(x,-z)*8);ueber(q,2,5,.35f,.78f,.45f*ss(-.55f,-.95f,w));
      // Risse und dunkle Tupfen wie in der Vorlage
      float a=y*.8f+.6f*sinf(x*1.7f);ueber(q,2,5,.6f,.75f,.75f*linie(fr(a)-.5f,.07f)*ss(.50f,.75f,fr(x*.37f+floorf(a)*.43f)));ueber(q,2,1,.35f,1.05f,.6f*linie(y-2.35f-.35f*sinf(x*2.1f),.17f));}
    if(q.m==Z_LEDER)ueber(q,4,3,.3f,1,.35f*ss(.6f,.9f,sinf(atan2f(x,z)*18))*(y<4.2f));};
  auto K=[&](const char*n,float yaw,int maul,float ox){const float S=.86f;F.teile.push_back({n,[=](V p){return skal(kopfZ(rx(ry(p*(1/S),-yaw),maul*.42f),maul),S);},[=](V p){return rx(ry(p*(1/S),-yaw),maul*.42f);},ox,-1.1f-(maul?.2f:0),yaw<0?2:1});};
  auto B=[&](const char*n,Pose P,int bw,float ox=0){F.teile.push_back({n,[=](V p){return leib(ry(p,-P.yaw),P);},[=](V p){return ry(p,-P.yaw);},ox,-6.0f,0,bw,16});};
  const float H=3.1416f,Q=-1.1f;K("K0",0,0,0);K("K1",Q,0,.2f);K("K2",H,0,0);K("K3",0,1,0);K("K4",Q,1,.2f);
  V hl{-6.4f,4.6f,2.4f},hr{6.4f,4.6f,2.4f};
  B("V",{0,hl,hr,{-2.2f,0,1.2f},{2.2f,.9f,-1.0f}},24);B("H",{H,hl,hr,{-2.2f,.9f,-1.0f},{2.2f,0,1.0f}},24);
  B("S0",{Q,{-4.0f,4.8f,3.0f},{4.0f,4.8f,2.6f},{-1.7f,0,.3f},{1.7f,0,.3f}},16,.5f);B("S1",{Q,{-4.0f,5.2f,3.6f},{4.0f,4.7f,.6f},{-1.7f,.7f,-1.9f},{1.7f,0,1.9f}},16,.5f);alle(F,v[1]);}
