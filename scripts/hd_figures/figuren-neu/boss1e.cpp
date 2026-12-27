// Arrghus mit Augenbaellen und Grosse Fee (057)
#include "boss1_kern.h"
enum{Q_NIX,Q_HAUT,Q_LID,Q_SAUM,Q_AUGE,Q_NACHT,Q_TENT,Q_WARZE,Q_FELL};
static const float PQ[16][3]={{0},{255,255,255},{148,49,24},{222,90,0},{255,172,41},{41,41,41},{238,131,106},{180,65,57}};
static const Stoff SQ[]={{5,5,0,0,1,1,0},{2,7,.0f,1.1f,.6f,1.12f,1},{2,7,.0f,.9f,.65f,1.1f,.8f},{7,6,.0f,.95f,.6f,1.08f,1},{6,1,.5f,1.05f,.7f,1.03f,1},{5,2,.0f,.2f,.7f,1.f,0},{3,4,.0f,1.f,.6f,1.15f,.7f},{7,6,.2f,.9f,.7f,1.1f,1},{3,4,.0f,1.f,.62f,1.1f,.2f}};
// Bild 32x32; Kuppel atmet: b = halbe Breite, o = Oberkante
static Tr qualle(V p,int g){Tr t{1e9f,0};static const float BB[]={13.3f,14.0f,14.9f},OO[]={13.0f,14.0f,15.0f};float b=BB[g],o=OO[g];V s=p;s.x=fabsf(p.x);
  float my=(o-9.f)*.5f+.3f,ry=(o+9.f)*.5f+.2f;float d=ell(p-V{0,my,-2},{b,ry,9.5f});d=smin(d,ell(p-V{0,-3.5f,-1},{b*.93f,7.8f,9}),3);
  // Bauchfalte ueber dem Auge
  float w=atan2f(p.y+5.5f,p.x);(void)w;u(t,d,Q_HAUT);
  // Lidwulst und Augapfel
  V a=p-V{0,-5.6f,6.6f};u(t,ell(a,{8.6f,7.7f,4.6f}),Q_LID);
  float ap=ell(a-V{0,-.7f,1.6f},{6.6f,5.9f,4.9f});float lid=ell(a-V{0,1.0f,1.0f},{7.6f,6.7f,5.4f});lid=std::max(lid,-(a.y-1.2f+.075f*a.x*a.x));u(t,ap,Q_AUGE);u(t,lid,Q_LID);
  // Randlappen
  for(int i=0;i<4;i++){static const float X[]={2.7f,7.1f,10.7f,13.3f},Y[]={-13.1f,-11.7f,-9.0f,-5.6f},R[]={2.35f,2.45f,2.3f,1.9f};float f=b/14.9f;u(t,ell(s-V{X[i]*f+.1f,Y[i],5.0f-i*1.3f},{R[i]*1.12f,R[i],2.7f}),Q_SAUM);}
  // Saugnaepfe und Warzen auf der Kuppel
  for(int i=0;i<5;i++){static const float X[]={9.0f,5.6f,11.4f,2.4f,10.6f},Y[]={8.2f,11.0f,4.6f,6.6f,1.0f},R[]={1.25f,.9f,.95f,.0f,.75f};if(R[i]==0)continue;float x=X[i]*b/14.9f,y=Y[i]*o/15.f;V e{x/b,(y-my)/ry,0};float z=-2+9.5f*sqrtf(std::max(.02f,1-e.x*e.x-e.y*e.y));u(t,ell(s-V{x,y,z},{R[i],R[i],.7f}),Q_WARZE);}
  return t;}
static Tr tentakel(V p){Tr t{1e9f,0};static const float T[][5]={{-6.0f,-5.6f,-6.6f,2.2f,0},{-3.7f,-4.4f,-3.4f,-1.4f,1},{-1.6f,-1.2f,-2.2f,-4.6f,0},{.6f,-.1f,.5f,-7.0f,2},{2.6f,3.2f,2.2f,-4.4f,0},{4.4f,3.7f,4.8f,-1.0f,1},{6.2f,6.6f,5.8f,-3.2f,0}};
  for(auto&k:T){V a{k[0],8.8f,k[4]},m{k[1],(8+k[3])*.5f,k[4]+.6f},b{k[2],k[3]-(k==T[0]?4.2f:0),k[4]};float d=smin(kegel(p,a,m,1.05f,.95f),kegel(p,m,b,1.0f,.35f),.5f);d+=.07f*sinf(p.y*4.2f);u(t,d*.9f,Q_TENT);}
  return t;}
static float hz(float i){float n=sinf(i*12.9898f)*43758.547f;return n-floorf(n);}
static Tr puschel(V p,int g){Tr t{1e9f,0};static const float RR[]={6.5f,5.9f,5.0f};float R=RR[g];
  float d=len(p)-R*.86f;V e=norm(p);
  for(int i=0;i<34;i++){float z=1-(i+.5f)/34*1.55f,r=sqrtf(std::max(0.f,1-z*z)),w=i*2.39996f+g*.35f;V n{cosf(w)*r,sinf(w)*r,z};if(dot(e,n)<.55f)continue;if(z>.72f)continue;V tn=norm(V{-n.y,n.x,-.25f});V a=n*(R*.72f),b=n*(R*(1.0f+.06f*hz(i)))+tn*(.24f*R);d=smin(d,kegel(p,a,b,.29f*R,.05f*R),.35f);}
  u(t,d*.85f,Q_FELL);u(t,ell(p-V{0,0,R*.62f},{R*.50f,R*.50f,R*.42f}),Q_AUGE);
  float l=std::max(ell(p-V{0,0,R*.60f},{R*.58f,R*.57f,R*.47f}),-(p.y-R*.30f+.28f*p.x-.02f*p.x*p.x*(6/R)));u(t,l,Q_FELL);return t;}
// ---- Grosse Fee, eigener Raum wie kern.h (x rechts, y oben, z vorn), Mitte x=0
enum{G_NIX,G_HAUT,G_HAAR,G_KLEID,G_GOLD,G_FLUEGEL,G_ADER,G_REIF,G_STEIN,G_SCHUH,G_BLATT};
static const float PG[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const Stoff SG[]={{5,5,0,0,1,1,0},{3,4,.72f,1,.95f,1.14f,0},{3,2,.35f,.95f,.7f,1.03f,.4f},{7,6,.0f,.8f,.6f,1.08f,.5f},{3,2,.4f,1,.8f,1.1f,1},{6,1,.25f,.95f,.8f,1.02f,.8f},{6,1,.0f,.4f,.8f,1.05f,.4f},{6,1,.65f,1.05f,.75f,1.02f,1},{7,6,.0f,.7f,.8f,1.2f,1},{7,6,.2f,1.f,.7f,1.05f,.6f},{7,6,.3f,1.f,.7f,1.05f,.4f}};
static float fl(V p,V a,V b,float r1,float r2){V q=p;float k=std::max(kegel(V{q.x,q.y,0},V{a.x,a.y,0},V{b.x,b.y,0},r1,r2),fabsf(q.z-a.z)-.28f);return k*.8f;}
static Tr fee(V p,int g){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x); // Schirmraum, y=0 Mitte von 32
  static const float HO[]={0,-1.f,-2.f};float ho=HO[g];p.y-=ho+.9f;s.y-=ho+.9f; // schwebt auf und ab
  // Fluegel
  {static const float A[][8]={{3,5.2f,6.2f,9.0f,2.2f,2.5f,6.0f,4.2f},{3,5.2f,8.2f,10.2f,2.4f,3.0f,8.6f,4.6f},{3,5.0f,9.0f,5.4f,2.0f,2.4f,8.8f,.2f}};auto&a=A[g];
   float f=std::min(fl(s,{a[0],a[1],-3.6f},{a[2],a[3],-3.6f},.8f,a[5]),fl(s,{a[0],a[1]-2,-4.2f},{a[6],a[7],-4.2f},.6f,1.7f));u(t,f,G_FLUEGEL);}
  // Haar hinten, lang und gewellt
  float h=ell(p-V{0,8.0f,-.6f},{5.5f,5.4f,4.6f});
  h=smin(h,smin(kegel(s,{4.0f,7,-.4f},{5.2f,2.0f,.2f},2.0f,1.55f),kegel(s,{5.2f,2.0f,.2f},{4.6f,-1.8f,1.4f},1.5f,.35f),.8f),.8f);h=smin(h,smin(kegel(s,{3.4f,6,-1.4f},{3.3f,1.0f,-1.4f},2.2f,1.9f),kegel(s,{3.3f,1.0f,-1.4f},{3.9f,-3.2f,-1.0f},1.8f,.4f),.8f),.6f);
  h=std::max(h,-ell(p-V{0,6.0f,4.6f},{4.0f,3.7f,3.2f}));
  h=smin(h,smin(kegel(s,{.4f,12.0f,3.0f},{2.6f,10.0f,4.1f},1.0f,1.15f),kegel(s,{2.6f,10.0f,4.1f},{4.4f,5.8f,3.2f},1.15f,.45f),.4f),.25f);h=smin(h,smin(kegel(s,{.1f,11.9f,3.4f},{1.2f,10.2f,4.5f},.8f,.7f),kegel(s,{1.2f,10.2f,4.5f},{2.6f,8.6f,4.6f},.7f,.15f),.3f),.2f);u(t,h,G_HAAR);
  // Kopf
  float k=ell(p-V{0,6.9f,.6f},{4.45f,4.3f,4.0f});k=smin(k,ell(p-V{0,4.9f,1.5f},{3.1f,2.3f,3.0f}),1.f);k=smin(k,ell(p-V{0,5.6f,4.55f},{.32f,.3f,.35f}),.35f);V e=rz(s-V{4.0f,6.4f,.8f},-.45f);k=smin(k,kegel(V{e.x,e.y,e.z*1.6f},{0,0,0},{3.1f,.4f,0},.85f,.1f)*.7f,.3f);
  // Hals, Schultern, Arme
  k=smin(k,kegel(p,{0,3.4f,0},{0,1.4f,0},1.0f,1.0f),.5f);k=smin(k,ell(p-V{0,.9f,.2f},{3.2f,1.4f,1.7f}),.6f);
  V sh{3.0f,.9f,.2f},el=g==2?V{6.0f,-2.6f,.6f}:V{6.4f,-1.6f,.6f},ha=g==0?V{9.1f,-2.0f,1.8f}:g==1?V{9.2f,-3.0f,1.8f}:V{8.6f,-4.7f,1.8f};
  k=smin(k,smin(kegel(s,sh,el,1.0f,.78f),kegel(s,el,ha,.78f,.58f),.3f),.5f);k=smin(k,ell(s-ha-V{.3f,0,0},{.85f,.8f,.8f}),.3f);V hd=g==2?V{.8f,-1.0f,.2f}:V{1.4f,.25f,.2f};for(int i=-1;i<2;i++)k=smin(k,kegel(s,ha+V{.4f,0,0},ha+hd+V{.3f,i*.45f,0},.38f,.24f),.15f);
  // Beine: zusammengelegt, ein Knie leicht vor
  k=smin(k,smin(kegel(s,{1.35f,-5.6f,.3f},{1.2f,-9.0f,.8f},1.45f,1.05f),kegel(s,{1.2f,-9.0f,.8f},{.75f,-12.4f,.3f},1.0f,.72f),.5f),.4f);u(t,k,G_HAUT);
  // Kleid
  float br=smin(ell(s-V{1.25f,-.6f,.9f},{1.6f,1.4f,1.5f}),kegel(p,{0,-1.0f,0},{0,-3.4f,0},2.35f,1.75f),.6f);br=smin(br,ell(p-V{0,-5.2f,0},{2.75f,1.7f,2.1f}),.8f);br=std::max(br,p.y-(.35f+.25f*s.x));u(t,br-.12f,G_KLEID);
  // Blattrock
  for(int i=-2;i<=2;i++){float w=i*.62f;V q=rz(p-V{i*1.15f,-4.6f,1.7f-.28f*i*i},-w*.55f);float b=smin(ell(q-V{0,-1.4f,0},{1.15f,2.1f,.5f}),kegel(q,{0,-2.4f,0},{0,-3.9f,.2f},.7f,.1f),.4f);u(t,b,G_BLATT);}
  u(t,std::max(fabsf(sqrtf(p.x*p.x+p.z*p.z*1.2f)-1.95f)-.38f,fabsf(p.y+3.7f-.3f*fabsf(p.x))-.42f)-.06f,G_GOLD);u(t,ell(p-V{0,-3.8f,2.2f},{.7f,.75f,.5f}),G_STEIN);
  u(t,ell(s-V{1.55f,.75f,2.0f},{.42f,.42f,.4f}),G_GOLD);u(t,ell(p-V{0,-.2f,2.35f},{.5f,.55f,.4f}),G_STEIN);
  for(float q:{.55f}){V m=el+(ha-el)*q;V d=norm(ha-el);float al=dot(s-m,d);u(t,std::max(kegel(s,el,ha,.98f,.80f),fabsf(al)-.45f),G_GOLD);}
  // Schuhe
  u(t,smin(kegel(s,{.75f,-11.6f,.4f},{.62f,-13.0f,.9f},.92f,.8f),kegel(s,{.62f,-13.0f,.9f},{.4f,-14.0f,1.6f},.75f,.25f),.4f),G_SCHUH);
  // Reif mit geschwungenen Fuehlern
  V b=p-V{0,9.4f,0};float ri=std::max(std::min(h,k)-.32f,fabsf(b.y-1.0f+.7f*ss(2.4f,0,s.x))-.38f);if(p.z>1)u(t,ri*.8f,G_REIF);u(t,ell(p-V{0,9.6f,5.2f},{.62f,.8f,.5f}),G_STEIN);
  V a{.9f,11.4f,4.2f},m{3.0f,g==0?13.6f:13.2f,4.0f},c{5.6f,g==2?12.4f:13.2f,3.6f},dd{6.9f,g==2?11.0f:12.2f,3.4f};u(t,smin(kegel(s,a,m,.5f,.5f),smin(kegel(s,m,c,.5f,.42f),kegel(s,c,dd,.42f,.5f),.3f),.5f),G_REIF);u(t,len(s-dd)-.72f,G_REIF);
  return t;}
static void feegesicht(Probe&q,float x,float y,float L){ // Mitte Augenlinie y=0
  for(int s=-1;s<=1;s+=2){ueber(q,4,3,.35f,1.05f,.5f*ei(x,y,s*2.55f,-1.45f,.85f,.5f,.8f));float X=(x-s*1.65f)*s,Y=y;
    float a=ei(X,Y,0,0,.95f,1.2f);ueber(q,1,1,0,1,a);float ir=ei(X,Y,-.08f,-.1f,.72f,.98f)*a;ueber(q,7,6,cl(.35f-.5f*Y,0,1),1.f,ir);ueber(q,5,7,.1f,.8f,ei(X,Y,-.08f,.0f,.36f,.55f)*a);ueber(q,1,1,0,1.05f,ei(x,Y,s*1.65f-.32f,.42f,.3f,.34f)*a);
    float ob=1.2f*sqrtf(std::max(0.f,1-X*X/1.05f));ueber(q,5,5,0,.9f,ss(.32f,.14f,fabsf(Y-ob+.02f))*ss(1.3f,1.0f,fabsf(X-.1f))*(Y>-.05f));ueber(q,5,5,0,.9f,ss(.22f,.09f,fabsf(Y-.42f-(X-.9f)*.8f))*(X>.8f)*ss(1.65f,1.4f,X));
    ueber(q,3,2,.25f,.8f,.8f*ss(.22f,.1f,fabsf(Y-1.85f+.14f*X*X))*ss(1.0f,.75f,fabsf(X)));}
  ueber(q,3,5,.1f,1.0f,ss(.26f,.12f,fabsf(y+2.35f-.24f*x*x))*ss(.85f,.6f,fabsf(x)));}
int main(int c,char**v){
  {Figur F;F.pal=PQ;F.st=SQ;licht({0,.95f,.9f});F.deko=[](Probe&q,V p,V n,int g,float k,float sp){float x=fabsf(p.x),y=p.y;
     if(g<3){static const float BB[]={13.3f,14.0f,14.9f},OO[]={13.0f,14.0f,15.0f};float b=BB[g],o=OO[g];
       if(q.m==Q_HAUT){ueber(q,6,1,.12f,1.03f,.8f*ei(p.x,y,0,o*.60f,b*.52f,o*.26f,1.6f));ueber(q,1,1,0,1.05f,.95f*ei(p.x,y,0,o*.72f,b*.24f,o*.075f,.5f));
         // gebogene Laengsfurchen und Bauchfalte
         float w=atan2f(p.x,y+16);ueber(q,2,5,.35f,.85f,.45f*ss(.20f,.06f,fabsf(sinf(w*8.5f)))*ss(9,7,fabsf(y-1.f))*ss(.12f,.3f,fabsf(w)));
         float bf=fabsf(y-(1.6f-.055f*x*x*.6f));ueber(q,2,5,.45f,.8f,.75f*ss(.8f,.3f,bf)*ss(6,8,x));ueber(q,6,7,.3f,1.f,.6f*ss(.6f,.2f,fabsf(y-(2.9f-.033f*x*x)))*ss(6,8,x));}
       if(q.m==Q_AUGE){float yy=y+7.0f,r=sqrtf(p.x*p.x+yy*yy);float ad=sinf(atan2f(yy,p.x)*11+3*sinf(r*1.1f));ueber(q,7,2,.2f,1.f,.5f*ss(.84f,.98f,ad)*ss(4.0f,5.0f,r));ueber(q,5,3,.25f,.9f,ss(3.75f,3.45f,r));float st=sinf(atan2f(yy,p.x)*18);ueber(q,3,4,cl(1.35f-r*.36f+.2f*st,0,1),1.12f,ss(3.35f,3.05f,r));ueber(q,5,5,0,.8f,ss(1.65f,1.4f,r));ueber(q,1,1,0,1.05f,ei(p.x,yy,-1.0f,1.35f,.75f,.65f));ueber(q,1,1,0,1.f,.7f*ei(p.x,yy,1.1f,-1.1f,.35f,.35f));}
       if(q.m==Q_LID)ueber(q,2,5,.4f,.85f,.5f*ss(.35f,.12f,fabsf(y+1.0f+.06f*x*x))*ss(6,4.5f,x));}
     if(q.m==Q_TENT){ueber(q,1,4,cl((y+2.f)*.18f,0,.6f),1.02f,ss(-.6f,-3.2f,y+(x>5?-1.5f:0)));ueber(q,3,5,.35f,.8f,.35f*ss(.75f,.95f,sinf(y*4.2f)));ueber(q,3,2,.5f,.8f,.75f*ss(4.5f,8,y));}
     if(g>=10){static const float RR[]={6.5f,5.9f,5.0f};float R=RR[g-10];
       if(q.m==Q_FELL){float r=len(V{p.x,p.y,0});ueber(q,4,1,cl(.7f-r/R*.9f,0,.7f),1.05f,.6f*ei(p.x,p.y,R*.15f,R*.45f,R*.5f,R*.4f,1.2f));float w=atan2f(p.y,p.x);ueber(q,3,5,.3f,.85f,.4f*ss(.55f,.95f,sinf(w*13+r*1.7f)));}
       if(q.m==Q_AUGE){float r=sqrtf(p.x*p.x+p.y*p.y)/R;ueber(q,1,6,.05f,1.f,.8f);ueber(q,5,2,.5f,.9f,ss(.31f,.27f,r));ueber(q,3,4,.5f,1.1f,ss(.26f,.22f,r));ueber(q,5,5,0,.8f,ss(.15f,.11f,r));ueber(q,1,1,0,1.05f,ei(p.x,p.y,-R*.1f,R*.11f,R*.07f+.1f,R*.07f+.1f));}}};
   auto K=[&](std::string n,int g,std::function<Tr(V)>f,int b,int h){F.teile.push_back({n,[=](V w){return f(schirm(w));},[](V w){return schirm(w);},0,0,g,b,h});};
   for(int i=0;i<3;i++){K(std::string("Q")+char('0'+i),i,[=](V p){return qualle(p,i);},32,32);K(std::string("B")+char('0'+i),10+i,[=](V p){return puschel(p,i);},16,16);}K("T",5,tentakel,16,16);alle(F,v[1]);}
  {Figur F;F.pal=PG;F.st=SG;licht({0,.95f,1.f});F.deko=[](Probe&q,V p,V n,int g,float k,float sp){static const float HO[]={0,-1.f,-2.f};float y=p.y-HO[g]-.9f,x=p.x,L=mixf(.8f,1.05f,k);
     if(q.m==G_HAUT&&p.z>1.5f&&y>3.2f)feegesicht(q,x,y-6.3f,L);
     if(q.m==G_HAAR){float st=.5f+.5f*sinf(fabsf(x)*5.5f+y*.7f+2*sinf(y*.55f));ueber(q,3,2,cl(.35f+.55f*k+.4f*(st-.5f),0,1),mixf(.7f,1.05f,k),.8f);ueber(q,2,1,.45f,1.05f,.55f*ss(.6f,.95f,k)*st*ss(.8f,1.6f,fabsf(y-8.6f)<1.3f?1.6f:.8f));}
     if(q.m==G_FLUEGEL){float X=fabsf(x);float w=atan2f(y-4.5f,X-3);ueber(q,6,7,.25f,.95f,.7f*ss(.24f,.08f,fabsf(sinf(w*5))));ueber(q,6,1,.1f,1.f,.7f*ss(.3f,.9f,sinf(X*1.1f+y*.6f+2)));ueber(q,1,1,0,1.02f,.8f*ei(X,y,g==2?9.6f:7.5f,g==2?6.0f:10.0f,1.0f,1.2f,.6f));}
     if(q.m==G_KLEID)ueber(q,2,2,0,1.f,.8f*ss(.22f,.1f,fabsf(fabsf(x)+ (y+2.4f)*.9f-.0f))*(y<-.6f&&y>-3.2f));
     if(q.m==G_BLATT)ueber(q,2,6,.4f,1.f,.5f*ss(.8f,.96f,sinf(x*4)));};
   for(int i=0;i<3;i++)F.teile.push_back({std::string("G")+char('0'+i),[=](V w){return fee(schirm(w),i);},[](V w){return schirm(w);},0,0,i,24,32});alle(F,v[1]);}}
