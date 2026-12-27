// Bogen 034: Wasserlaeufer (Tektite), Kyameron (Wasserwesen), Pirogusu (Fisch)
#include "dungeon1.h"
enum{N_,W_AUGE,W_BRUST,W_HINTEN,W_BEIN,W_GELENK,W_WELLE,W_KOPF,K_WASSER,F_LEIB,F_BAUCH,F_KAMM,F_FLOSSE,F_ZAHN,F_GISCHT};
static const float PT[16][3]={{0},{255,255,255},{222,164,106},{90,164,65},{148,222,123},{41,41,41},{230,106,106},{172,65,65}};
static const float PK[16][3]={{0},{255,255,255},{74,82,213},{98,189,197},{164,255,222},{41,41,41},{139,213,255},{123,148,255}};
static const float PF[16][3]={{0},{255,255,255},{74,74,180},{222,90,32},{255,172,65},{41,41,41},{172,172,255},{123,115,238}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.2f,1,.75f,1.15f,1},{3,4,.0f,1,.62f,1.08f,.9f},{7,2,.1f,.75f,.75f,1.15f,.5f},{2,1,.45f,1,.8f,1.03f,.3f},{7,6,.3f,1,.8f,1.1f,.3f},{1,1,0,0,.95f,1,0},{2,1,.0f,.45f,.75f,1.08f,.3f},
 {7,6,.0f,.38f,.80f,1.08f,.5f},{3,4,.0f,.32f,.68f,1.15f,.7f},{4,1,.15f,.75f,.8f,1.05f,.3f},{2,7,.2f,1,.8f,1.15f,.6f},{4,1,.0f,.4f,.72f,1.1f,.3f},{1,1,0,0,.85f,1.02f,.3f},{6,1,.1f,1,.92f,1.04f,0}};
// ---- Wasserlaeufer, Welt, Wasser y=0, Blick +z
static Fn laeufer(int f){return[=](V p){Tr t{1e9f,0};float h=f==0?.8f:f==1?0:.4f,sp=f==0?-.2f:f==1?.7f:0;V o=p-V{0,h,0};V s=o;s.x=fabsf(o.x);
  float br=ell(o-V{0,7.0f,.2f},{2.7f,2.3f,3.0f});br-=.14f*ss(.3f,.0f,fabsf(o.x))*(o.y>7);u(t,br,W_BRUST);
  u(t,smin(ell(o-V{0,6.7f,3.6f},{2.1f,1.8f,1.9f}),kegel(s,{.7f,5.9f,4.8f},{.45f,4.7f,5.8f},.6f,.15f),.6f),W_KOPF);u(t,len(s-V{1.85f,7.7f,4.4f})-1.55f,W_AUGE);
  float ab=kette(o,{{0,7.0f,-2.4f},{0,7.8f,-4.8f},{0,9.4f,-7.0f}},{1.6f,2.4f,1.1f},1.2f);ab-=.13f*sinf((o.z-o.y*.6f)*3.0f);u(t,ab,W_HINTEN);u(t,kegel(o,{0,9.6f,-7.2f},{0,10.9f,-8.0f},.7f,.12f),W_GELENK);
  for(int g=-1;g<=1;g+=2)for(int v=0;v<2;v++){float z0=v?-1.4f:1.4f,q=v?-1:1;V a{g*1.9f,6.6f,z0},k{g*(3.7f+sp*.4f),9.6f-(f==1?.5f:0),z0+q*(2.2f+sp*.5f)},fu{g*(4.9f+sp),.35f-h,z0+q*(3.3f+sp)};
    u(t,kegel(o,a,k,.72f,.58f),W_BEIN);u(t,kegel(o,k,fu,.62f,.42f),W_BEIN);u(t,len(o-k)-.85f,W_GELENK);u(t,len(o-(k+(fu-k)*.55f))-.68f,W_GELENK);
    V w=p-V{fu.x,.1f,fu.z};float R=f==0?1.5f:f==1?1.9f:2.3f;u(t,ring(w,R,.30f),W_WELLE);if(f!=0)u(t,ring(w,R*.45f,.22f),W_WELLE);}
  return t;};}
// ---- Kyameron, Bildraum
static Fn wasser(int f){return[=](V p){V b=bild(p);V s=b;s.x=fabsf(b.x);float k=1e9f;auto E=[&](V q,V c,V r,float w){k=k>1e8f?ell(q-c,r):smin(k,ell(q-c,r),w);};
  if(f==0){E(b,{0,-5.0f,0},{6.3f,1.9f,4.5f},1);k=smin(k,kegel(b,{0,-4.6f,0},{-.2f,.9f,0},3.0f,.5f),2.2f);}
  if(f==1){E(b,{0,0,0},{5.7f,5.6f,5.7f},1);}
  // Tropfen oben und Huegel unten beruehren sich genau an der Kachelkante y=0; beide sind fuer sich geschlossen (die Huegelhaelften werden einzeln und ueberlappend benutzt)
  if(f==2){E(b,{0,3.9f,0},{3.4f,3.2f,3.4f},1);k=smin(k,kegel(b,{0,3,0},{0,.75f,0},1.9f,.7f),1.2f);float h=smin(ell(s-V{2.3f,-4.6f,0},{3.3f,4.6f,4.2f}),ell(b-V{0,-4.6f,0},{3.5f,4.6f,4.4f}),.4f);h=smin(h,ell(b-V{0,-5.7f,0},{6.0f,1.7f,4.4f}),1.6f);h=-smin(-h,b.y+7.2f,1.0f);k=std::min(k,h);}
  if(f==3){E(b,{0,1.4f,0},{4.9f,5.2f,4.9f},1);E(s,{5.3f,.9f,.5f},{2.1f,2.2f,2.0f},1.4f);E(s,{3.7f,-3.6f,1.6f},{2.6f,2.6f,2.4f},1.3f);E(b,{0,-2.2f,.5f},{3.2f,2.4f,3.0f},1.4f);}
  if(f==4){E(b,{0,.8f,0},{5.4f,5.7f,5.4f},1);E(s,{3.5f,-3.7f,1.6f},{3.3f,2.2f,2.8f},.8f);}
  if(f==5){E(b,{0,1.6f,0},{4.7f,5.1f,4.7f},1);E(s,{5.3f,2.8f,-.4f},{1.7f,2.0f,1.6f},1.0f);E(s,{5.4f,-2.0f,1.2f},{2.0f,2.0f,2.0f},.8f);E(b,{0,-5.0f,1.8f},{2.0f,1.9f,1.9f},.8f);E(b,{0,-1.8f,1},{4.0f,3.0f,3.4f},1.2f);}
  if(f==6){E(b,{-.3f,.6f,0},{5.6f,5.4f,3.2f},1);E(b,{3.2f,-1.4f,0},{3.6f,3.0f,2.4f},2);E(b,{-1.6f,-4.0f,0},{3.0f,2.6f,2.2f},2);E(b,{-4.4f,-1.6f,0},{2.4f,2.6f,2},2);}
  if(f==7)k=kegel(b,{0,-1.35f,0},{0,-3.0f,0},1.9f,.5f);if(f==8)k=std::min({kegel(b,{-.5f,2.2f,0},{-.4f,3.1f,0},1.25f,.5f),kegel(b,{.6f,-2.0f,0},{.5f,-1.0f,0},1.05f,.4f),len(b-V{-2.4f,-.6f,0})-.45f});Tr t{k,K_WASSER};return t;};}
// ---- Pirogusu, Bildraum: Kopf nach -y, Ruecken zum Betrachter
static Tr fisch(V b,float bieg){Tr t{1e9f,0};{float y=b.y-1;b.x-=bieg*.055f*(y>0?y*y:.25f*y*y);}V s=b;s.x=fabsf(b.x);
  float k=kette(b,{{0,-4.4f,0},{0,-.6f,0},{0,3.6f,-.3f},{0,6.2f,-.4f}},{3.5f,3.9f,2.1f,.9f},1.4f);k=smin(k,ell(s-V{1.6f,-5.6f,.6f},{1.9f,1.7f,1.9f}),.9f);u(t,k,F_LEIB);
  u(t,ell(b-V{0,-1.4f,-1.6f},{3.7f,5.2f,3.1f}),F_BAUCH);
  for(int i=0;i<4;i++)u(t,kegel(b,{0,-4.6f+i*2.0f,2.6f-(i==3)*.7f},{0,-3.4f+i*2.0f,4.9f-.55f*i},1.0f-.12f*i,.15f),F_KAMM);u(t,kap(b,{0,-6.2f,2.6f},{0,1.6f,3.3f},.75f),F_KAMM);
  {V q=s-V{.2f,6.2f,-.4f};q.z*=2.2f;float fl=smin(kegel(q,{0,-.3f,0},{2.3f,1.9f,0},.7f,.35f),kegel(q,{0,-.3f,0},{.9f,1.6f,0},.7f,.5f),.6f)*.5f;u(t,fl,F_FLOSSE);}
  {V q=s-V{3.1f,-1.2f,.2f};q.z*=2.0f;float fl=kegel(q,{0,0,0},{2.2f,2.3f,0},1.2f,.35f);fl=smin(fl,kegel(q,{0,0,0},{2.4f,.8f,0},1.1f,.3f),.4f)*.55f;u(t,fl,F_FLOSSE);}
  for(float x:{.5f,1.35f,2.15f})u(t,kegel(s,{x,-6.7f+.12f*x*x,1.5f},{x*.95f,-7.9f+.2f*x*x,1.9f},.42f,.1f),F_ZAHN);
  return t;}
static float gischt(V b,int f){float d=1e9f;auto R=[](int i,float k){return fabsf(fmodf(sinf(i*k+1.3f)*4375.85f,1));};
  // Strudel hinter dem Fisch: grosse Blasen, aussen Tropfen
  for(int i=0;i<13;i++){float a=(i/12.f)*3.5f-.18f;float ry_=4.9f+.5f*(i&1),rx_=4.6f+.5f*(i&1);V c{cosf(a)*rx_,.2f+sinf(a)*ry_,-2.2f};d=smin(d,len(b-c)-(1.35f+.55f*R(i,12.99f)),.5f);}
  for(int i=0;i<16;i++){float a=(i/15.f)*5.0f-.95f;V c{cosf(a)*(6.7f+.2f*R(i,7.1f)),.1f+sinf(a)*(6.7f+.2f*R(i,3.7f)),-1};d=std::min(d,len(b-c)-(.38f+.42f*R(i,78.23f)));}
  (void)f;return d;}
int main(int c,char**v){
  Figur T;T.pal=PT;T.st=ST;T.frei=W_WELLE;T.deko=[](Probe&q,V p,V n,int f,float k,float sp){float h=f==0?.8f:f==1?0:.4f;V o=p-V{0,h,0};V s=o;s.x=fabsf(o.x);
    if(q.m==W_AUGE){V e=s-V{1.85f,7.7f,4.4f};V r=norm({.62f,.12f,.75f});float a=acosf(cl(dot(norm(e),r),-1,1));ueber(q,5,5,0,.8f,ss(.62f,.5f,a));V g=norm(r+V{-.12f,.42f,.1f});ueber(q,1,1,0,1.05f,ss(.27f,.18f,acosf(cl(dot(norm(e),g),-1,1))));}
    if(q.m==W_BRUST){ueber(q,3,5,.35f,.8f,.75f*(lin(o.z-.3f-.1f*o.x*o.x,.24f)+.8f*lin(o.x,.16f)));ueber(q,4,1,.45f,1.05f,.7f*ei(s.x,o.z,1.25f,1.5f,.45f,.6f,.3f)*(o.y>7));}
    if(q.m==W_HINTEN){ueber(q,2,1,.1f,mixf(.8f,1.05f,k),ss(.15f,-.25f,o.y-7.9f-.28f*(-o.z-3.4f)*.9f));ueber(q,7,5,.3f,.85f,.6f*ss(-.6f,-.95f,sinf((o.z-o.y*.6f)*3.0f)));}
    if(q.m==W_BEIN)ueber(q,2,5,.15f,.9f,.45f*ss(.55f,.85f,sinf(o.y*3.2f)));};
  for(int f=0;f<3;f++)dazu(T,"T"+std::to_string(f),laeufer(f),f,.86f,-.1f,-4.6f,[](V p){return ry(p,1.12f);});alle(T,v[1]);
  Figur K;K.pal=PK;K.st=ST;K.kont=2;K.kst=.85f;K.deko=[](Probe&q,V p,V n,int f,float k,float sp){V b=bild(p),nb=bild(n);float x=b.x,y=b.y;
    ueber(q,2,7,.35f,1.05f,.9f*ss(.66f,.2f,nb.z));if(f==2&&y<.05f){float qx=nb.x*nb.x;ueber(q,7,6,mixf(.45f,.15f,qx)*ss(-7.5f,-1.5f,y)+.1f,mixf(1.04f,.84f,qx)*mixf(.86f,1.04f,ss(-7.4f,-3.f,y)),1);ueber(q,6,1,.15f,1.06f,.75f*ss(-1.0f,-2.0f,y)*ss(-3.9f,-2.7f,y)*ss(.45f,.75f,nb.z));ueber(q,3,6,.35f,1.0f,.45f*ss(-4.6f,-5.6f,y)*ss(.5f,.8f,nb.z));return;}bool sock=false;if(f>6||sock){ueber(q,6,1,.2f,1.05f,.6f*ss(.80f,.99f,nb.z)*(f==7?ss(2.f,-1.f,y):1));if(f==8)ueber(q,1,6,.1f,1.03f,.9f*ei(x,y,f==8?-.9f:-9,f==8?3.0f:0,.45f,.5f,.15f));return;}
    ueber(q,6,1,.25f,1.05f,.75f*ss(.86f,.99f,dot(nb,norm(V{.40f,-.46f,.80f}))));
    ueber(q,1,1,0,1.03f,.95f*ss(.968f,.985f,dot(nb,norm(V{-.36f,.46f,.8f}))));ueber(q,1,6,.2f,1.03f,.8f*ss(.985f,.995f,dot(nb,norm(V{.02f,.62f,.78f}))));
    for(int i=0;i<5;i++){float bx=2.6f*sinf(i*2.4f+f),by=-1.2f+2.4f*cosf(i*1.7f+f*2),r=.35f+.13f*(i%3);float d=hypotf(x-bx,y-by);ueber(q,1,6,.3f,1.0f,.7f*ss(.2f,.08f,fabsf(d-r)));}
    if(f==6)ueber(q,2,7,.7f,1.0f,.35f);};
  for(int f=0;f<7;f++)dazu(K,"Y"+std::to_string(f),wasser(f),f,1,0,f==2?-.3f:f==0?-.2f:0,nullptr,16,16,f==6?.55f:.94f);for(int f=7;f<9;f++)dazu(K,"Y"+std::to_string(f),wasser(f),f,1,0,0,nullptr,8,8,.94f);alle(K,v[1]);
// Y7: geschlossener Tropfen, dessen Oberkante auf der Kontur der Kugel liegt
  Figur F;F.pal=PF;F.st=ST;F.frei=F_GISCHT;F.deko=[](Probe&q,V p,V n,int f,float k,float sp){if(q.m==F_GISCHT){{V o=p;float a=atan2f(o.y,o.x),rr=hypotf(o.x,o.y);ueber(q,7,6,.45f,1.0f,.9f*ss(.62f,.25f,n.z)*(rr<6.4f));ueber(q,6,7,.4f,1.0f,.7f*lin(sinf(a*3+rr*1.9f),.35f)*(rr<6.2f));}return;}
    V b=p;float bieg=f==4?1.6f:f==1?.8f:f==2?-.8f:0;{float y=b.y-1;b.x-=bieg*.055f*(y>0?y*y:.25f*y*y);}float x=b.x,y=b.y,ax=fabsf(x);
    if(q.m==F_LEIB&&b.z>-.5f){for(int s=-1;s<=1;s+=2){float X=(x-s*2.3f)*s,Y=y+4.7f,ob=.55f-.0f*X-.35f*X;float a=ei(X,Y,0,0,1.3f,1.35f);ueber(q,5,3,.2f,.8f,ei(X,Y,0,0,1.62f,1.68f));ueber(q,1,1,0,1.03f,a);ueber(q,5,2,.35f,.9f,a*ei(X,Y,-.1f,-.35f,.62f,.78f));ueber(q,1,1,0,1.05f,ei(x,Y,s*2.3f-.25f,0,.24f,.28f));ueber(q,3,5,.35f,.8f,a*ss(-.1f,.1f,Y-.55f+.45f*X));}
      float sch=ss(.35f,.9f,sinf(y*3.4f)*cosf((x+((int)floorf(y*3.4f/3.1416f)&1)*.0f)*2.6f));ueber(q,3,5,.2f,.85f,.35f*sch*ss(-3.0f,-1.8f,y));ueber(q,4,1,.2f,1.0f,.8f*ss(2.2f,3.2f,ax)*ss(-1,-.2f,-fabsf(y))*0);
      ueber(q,3,5,.4f,.75f,.9f*lin(y+6.55f-.12f*x*x,.24f)*ss(2.8f,2.2f,ax));for(int i=0;i<2;i++)ueber(q,3,5,.3f,.8f,.7f*lin(hypotf(ax-1.0f,(y+1.9f-i*.8f)*.8f)-2.1f,.2f)*(ax>2.4f));}
    if(q.m==F_FLOSSE)ueber(q,3,4,.3f,.95f,.7f*ss(.1f,.8f,sinf((ax*1.2f-y)*3.6f)));if(q.m==F_KAMM)ueber(q,6,1,.3f,1.05f,.6f*ss(.7f,.95f,n.y*.6f+n.z*.5f));};
  auto X=[](float bieg,int gi){return[=](V b){Tr t=fisch(gi>=0?(b-V{0,-1.8f,0})*(1/.78f):b,bieg);if(gi>=0)t.d*=.78f;return t;};};
  auto auf=[](V p){return bild(p);};auto quer=[](V p){return rz(bild(p),1.5708f);};
  auto G=[=](int gi,bool q){return[=](V b){V c=(b-V{0,-1.4f,0})*(1/.80f);Tr t=fisch(c,0);t.d*=.80f;u(t,gischt(q?rz(b,-1.5708f):b,gi),F_GISCHT);return t;};};(void)X;
  dazu(F,"F0",[](V b){return fisch(b,.8f);},1,.93f,-.2f,-.2f,auf);dazu(F,"F1",G(0,false),0,1,0,0,auf);dazu(F,"F2",[](V b){return fisch(b,-.8f);},2,.93f,-.1f,.1f,quer);dazu(F,"F3",G(1,true),0,1,0,0,quer);
  dazu(F,"F4",[](V b){return fisch(b,1.6f);},4,.85f,-1.0f,.2f,[](V p){V b=rz(bild(p),.75f);return ry(b,-.6f);});
  auto alt=F.deko;F.deko=[alt](Probe&q,V p,V n,int f,float k,float sp){if(f==0&&q.m!=F_GISCHT)p=(p-V{0,-1.4f,0})*(1/.80f);alt(q,p,n,f,k,sp);};alle(F,v[1]);}
