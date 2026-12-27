// Ganon: Koepfe, Arme, Fuesse (Reihe 6), Rumpf vorn/hinten (Reihe 5), Dreizack (Reihe 4)
#include "boss2_form.h"
static const float P6[16][3]={{0},{255,255,255},{57,82,139},{139,98,8},{197,164,41},{41,41,41},{139,205,164},{82,139,172}};
static const float P5[16][3]={{0},{255,255,255},{164,164,180},{189,49,16},{238,98,65},{41,41,41},{197,164,41},{139,98,8}};
static const float P4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
enum{H_NIX,H_HAUT,H_SCHN,H_OHR,H_INNEN,H_ZAHN,H_KRALLE,H_BRONZE,H_GOLD,H_MAUL,H_LEDER};
static const Stoff S6[]={{5,5,0,0,1,1,0},{2,6,.02f,.66f,.80f,1.06f,.12f},{7,6,.25f,.95f,.55f,1.08f,.2f},{2,6,.40f,1,.72f,1.06f,0},{2,7,.2f,.8f,.6f,1.f,0},{4,1,.45f,1,.75f,1.03f,.5f},{4,1,.6f,1,.8f,1.03f,.5f},{3,4,.0f,.75f,.62f,1.12f,.8f},{3,4,.45f,1,.8f,1.3f,1},{5,2,.0f,.2f,.7f,1,0},{3,5,.2f,.0f,.5f,.95f,.2f}};
// ---- Kopf: k = Kopfkoordinaten (x rechts, y unten, z Gesicht) ----
static Tr kopfG(V p,bool bruell){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-.6f,0},{5.7f,5.9f,6.0f});
  sk=smin(sk,ell(s-V{3.3f,2.4f,2.2f},{2.9f,2.7f,3.2f}),1.3f); // Backen
  float br=kegel(s,{.5f,.3f,5.7f},{4.9f,-2.0f,3.8f},1.05f,1.0f);sk=smin(sk,br,.55f); // Brauenwulst
  sk=smin(sk,kegel(p,{0,-5.0f,3.2f},{0,-1.0f,5.6f},.8f,.9f),1.2f);
  sk+=.10f*sinf(p.y*4.2f+.25f*p.x*p.x)*ss(-1.6f,-2.6f,p.y)*ss(3.4f,2.0f,s.x)*(p.z>2); // Stirnfalten
  float hb=bruell?-.6f:0;
  float sn=kegel(p,{0,2.0f+hb,4.0f},{0,3.3f+hb,8.0f},2.7f,2.35f);sn=smin(sn,ell(p-V{0,3.2f+hb,8.9f},{2.75f,2.05f,1.3f}),.5f);
  sn=smin(sn,ell(s-V{2.3f,3.9f+hb,6.2f},{1.7f,1.5f,2.0f}),.8f);
  sn+=.09f*sinf(p.z*5.5f)*ss(8.4f,7.6f,p.z)*ss(5.0f,6.0f,p.z);
  float nl=ell(s-V{1.15f,3.1f+hb,10.1f},{.62f,.85f,.9f});sn=std::max(sn,-nl);
  float ga=smin(sk,sn,.7f);
  if(bruell){float ma=ell(p-V{0,6.6f,6.6f},{2.9f,2.2f,3.6f});float uk=smin(ell(p-V{0,7.6f,4.6f},{3.7f,1.8f,3.9f}),ell(p-V{0,6.4f,2.0f},{4.2f,2.6f,3.0f}),1.f);ga=smin(ga,std::max(uk,-ma),.6f);u(t,ga,H_HAUT);u(t,ell(p-V{0,6.4f,4.4f},{3.0f,2.4f,3.0f}),H_MAUL);
    for(int i=0;i<3;i++)u(t,kegel(s,{.55f+i*.85f,4.9f,8.2f-i*.7f},{.55f+i*.85f,6.0f,8.3f-i*.7f},.42f,.12f),H_ZAHN);
  }else{float uk=ell(p-V{0,5.6f,4.6f},{3.8f,1.7f,3.6f});uk=std::max(uk,-(p.y-5.0f+.05f*s.x*s.x));ga=smin(ga,uk,.25f);u(t,ga,H_HAUT);}
  if(sn<sk-.05f&&t.m==H_HAUT&&p.z>7.2f)t.m=H_SCHN;
  // Hauer aus dem Unterkiefer nach oben, kleine Zaehne daneben
  float hy=bruell?1.6f:0;u(t,kette(s,{{2.95f,5.6f+hy,6.3f},{4.25f,4.4f+hy,7.2f},{4.35f,1.5f+hy,7.0f}},{.95f,.8f,.10f},.5f),H_ZAHN);
  if(!bruell)u(t,kegel(s,{1.6f,5.7f,7.6f},{1.75f,4.5f,8.3f},.45f,.12f),H_ZAHN);
  // Schlappohren
  V e=s-V{4.3f,-3.5f,-.6f};float o=kette(V{e.x,e.y,e.z*1.7f},{{0,0,0},{2.4f,-1.2f,0},{4.5f,.7f,.6f},{5.0f,4.6f,1.4f}},{1.5f,2.0f,2.1f,.8f},1.5f)*.6f;
  float oi=kette(V{e.x,e.y,(e.z-1.55f)*1.4f},{{1.2f,-.2f,0},{3.5f,.4f,.3f},{4.5f,3.4f,.8f}},{.5f,1.1f,.4f},.8f)*.7f;float o2=std::max(o,-oi);u(t,o2,H_OHR);if(oi<.16f&&o<.25f&&t.m==H_OHR&&p.z>-.6f)t.m=H_INNEN;
  u(t,ring(s,{8.5f,-.3f,.35f},norm({.4f,1,0}),1.5f,.33f),H_GOLD); // Ohrring
  // Nackenwulst, von hinten sichtbar
  if(p.z<0)u(t,smin(kegel(s,{0,4.2f,-3.6f},{3.6f,4.4f,-2.4f},2.2f,2.0f),kegel(s,{0,1.2f,-4.9f},{3.0f,1.6f,-3.4f},1.3f,1.1f),.25f),H_HAUT);
  return t;}
static void dekoG(Probe&q,V p,V n,int ges,float k,float sp){
  if(q.m==H_HAUT||q.m==H_SCHN){
    float f=rausch(p*1.6f);ueber(q,2,7,.25f,1.f,.45f*ss(.45f,.1f,k)); // blaue Schatten
    if(q.m==H_HAUT)ueber(q,2,7,.6f,1.05f,.30f*ss(.45f,.75f,f)); }
  if(ges>=1&&ges<=3&&q.m==H_HAUT&&p.z>2.0f){float x=p.x,y=p.y;
    for(int s=-1;s<=1;s+=2){float X=x*s-2.95f,Y=y-.35f+.38f*X;
      float a=ei(X,Y,0,0,1.75f,ges==2?.72f:1.12f)*ss(-.95f,-.65f,Y);ueber(q,5,5,0,.8f,ss(1.35f,1.0f,hypotf(X/1.55f,Y/1.05f)));
      if(ges==3){a=ei(X,Y,0,.12f,1.8f,1.42f)*ss(-1.0f,-.7f,Y);ueber(q,5,5,0,.8f,ss(1.35f,1.0f,hypotf(X/1.6f,(Y-.12f)/1.3f)));ueber(q,1,1,0,1.03f,a);ueber(q,4,3,.1f,1.2f,ei(X,Y,-.35f,.15f,.85f,.95f,.15f)*a);ueber(q,5,5,0,.7f,ei(X,Y,-.35f,.15f,.32f,.72f,.12f)*a);ueber(q,1,1,0,1,ei(X,Y,-.75f,-.25f,.26f,.26f)*a);}
      else if(ges==2){ueber(q,1,4,.15f,1.03f,a);}
      else{ueber(q,4,1,.35f*ss(.6f,-.6f,Y),1.28f,a);ueber(q,5,5,0,.7f,ei(X,Y,-.25f,.05f,.40f,.95f,.2f)*a);ueber(q,1,1,0,1,ei(X,Y,-.65f,-.35f,.28f,.26f)*a);}
      ueber(q,5,2,.2f,.9f,ss(.42f,.2f,fabsf(Y+.98f))*ss(2.1f,1.7f,fabsf(X)));}
  }
  if(q.m==H_SCHN&&ges){for(int s=-1;s<=1;s+=2)ueber(q,5,5,0,.9f,ei(p.x,p.y,s*1.15f,(ges==2?2.5f:3.1f),.62f,.78f));}
  if(q.m==H_OHR)ueber(q,2,7,.5f,1.f,.35f*ss(.5f,.9f,sinf(p.y*3+p.x)));
  if(q.m==H_BRONZE)ueber(q,3,5,.3f,.9f,.55f*ss(.45f,.8f,sinf(p.x*3.3f+p.y*1.2f)*sinf(p.y*3.3f-p.x*1.2f)));}
// ---- Arm im Kasten 16x24: Schulter S, Ellbogen E, Handgelenk W, Handrichtung ----
struct Arm{V s,e,w,h;int hand;V q;float lb;}; // hand 0 Faust Handflaeche, 1 Faust Knoechel, 2 offene Klaue, 3 Faust von hinten, 9 keine
static Tr armG(V p,const Arm&A){Tr t{1e9f,0};V d=norm(A.e-A.s),f=norm(A.w-A.e);float L=len(A.e-A.s),l=len(A.w-A.e);
  float m=kegel(p,A.s,A.e,2.7f,2.55f);m=smin(m,ell(p-(A.s+d*(L*.52f)+V{0,-.5f,.8f}),{2.9f,2.9f,2.9f}),1.f);m=smin(m,kegel(p,A.e,A.w,2.5f,1.9f),1.f);m=smin(m,ell(p-(A.e+f*(l*.32f)+V{0,0,.5f}),{2.75f,2.75f,2.75f}),1.f);
  u(t,m,H_HAUT);
  // Bronzene Armspange nahe der Schulter
  V a=A.s,b=A.s+d*A.lb;V v=p-a;float h=dot(v,d);float r=len(v-d*h);float sp=std::max(r-3.35f-.12f*h,std::max(-h-1.2f,h-A.lb))*.9f-.15f;u(t,sp,H_BRONZE);u(t,ring(p,b,d,3.35f+.12f*A.lb,.46f),H_GOLD);u(t,ring(p,a-d*.9f,d,3.2f,.42f),H_GOLD);
  if(A.hand==9)return t;
  // Lederriemen am Handgelenk
  float hh=dot(p-A.w,f),rr=len(p-A.w-f*hh);u(t,std::max(rr-2.25f,fabsf(hh)-.75f)*.9f-.1f,H_LEDER);u(t,ring(p,A.w+f*.85f,f,2.1f,.3f),H_GOLD);
  V g=norm(A.h),c=A.w+g*3.0f,q=norm(A.q);V vv{0,0,1};
  if(A.hand==2){float ha=ell(p-(A.w+g*2.2f),{2.35f,2.35f,1.9f});for(int i=0;i<4;i++){float k=i-1.5f;V b0=A.w+g*3.1f+q*(k*1.15f),b1=b0+g*2.0f+q*(k*.45f)+vv*.6f,b2=b1+g*1.5f-q*(k*.15f)-vv*.5f;ha=smin(ha,kette(p,{b0,b1,b2},{.85f,.8f,.6f},.3f),.35f);u(t,kegel(p,b2,b2+g*1.5f-vv*.9f,.55f,.08f),H_KRALLE);}
    V d0=A.w+g*1.6f-q*2.0f,d1=d0+g*1.6f-q*1.3f+vv*.8f;ha=smin(ha,kegel(p,d0,d1,.9f,.7f),.4f);u(t,kegel(p,d1,d1+g*1.4f+q*.3f,.6f,.08f),H_KRALLE);u(t,ha,H_HAUT);return t;}
  float ha=ell(p-c,{3.1f,3.0f,2.5f});float fi=1e9f;
  for(int i=0;i<4;i++){float k=i-1.5f;V o=c+q*(k*1.62f)-g*(.30f*k*k);
    if(A.hand==0){V b0=o+g*2.0f+vv*.9f,b1=o+g*1.1f+vv*2.5f,b2=o-g*.7f+vv*2.4f;fi=std::min(fi,kette(p,{b0,b1,b2},{1.0f,.98f,.8f},.3f));}
    if(A.hand==1){V b0=o+g*1.5f+vv*1.9f,b1=o+g*2.4f+vv*.4f,b2=o+g*1.6f-vv*1.2f;fi=std::min(fi,kette(p,{b0,b1,b2},{1.05f,.95f,.7f},.3f));fi=smin(fi,kegel(p,o-g*1.f+vv*1.7f,b0,.5f,.75f),.3f);}
    if(A.hand==3){V b0=o+g*1.6f+vv*1.4f,b1=o+g*2.2f-vv*.4f;fi=std::min(fi,kegel(p,b0,b1,1.0f,.9f));}}
  ha=smin(ha,fi,.06f);
  if(A.hand!=3){V d0=c-g*1.3f-q*2.3f+vv*.8f,d1=c-g*1.0f-q*1.6f+vv*3.0f,d2=c-g*1.1f+q*.6f+vv*3.9f;if(A.hand==1){d1=c+g*.2f-q*3.0f+vv*1.2f;d2=c+g*1.6f-q*2.6f+vv*1.6f;}ha=smin(ha,kette(p,{d0,d1,d2},{1.0f,.95f,.7f},.3f),.12f);}
  u(t,ha,H_HAUT);return t;}
static Tr fussV(V p){Tr t{1e9f,0};float b=smin(kegel(p,{10.5f,1.5f,-1},{8.6f,6.5f,.5f},4.0f,3.3f),ell(p-V{7.6f,9.0f,2.0f},{4.4f,3.0f,3.6f}),1.2f);
  for(int i=0;i<4;i++){V a{5.2f+i*1.75f-.3f*(i==0),9.2f,3.6f},c{3.9f+i*2.15f,11.4f+(i==1||i==2?.7f:0),5.6f};b=smin(b,kegel(p,a,c,1.35f,1.15f),.22f);u(t,kegel(p,c+V{-.1f,.4f,.7f},c+V{-.30f+.12f*i,2.0f,1.0f},.72f,.12f),H_KRALLE);}
  u(t,b,H_HAUT);V d=norm({-.35f,1,.2f});V m{9.3f,4.2f,0};float h=dot(p-m,d),r=len(p-m-d*h);u(t,std::max(r-3.95f,fabsf(h)-.8f)*.9f-.1f,H_BRONZE);u(t,ring(p,m+d*1.0f,d,3.8f,.36f),H_GOLD);return t;}
static Tr fussH(V p){Tr t{1e9f,0};float b=smin(ell(p-V{10,5.4f,0},{4.4f,3.6f,3.6f}),ell(p-V{8.8f,8.6f,.6f},{5.2f,2.6f,3.2f}),1.0f);
  for(int i=0;i<3;i++){V a{6.0f,8.2f+i*.5f,-.6f+i*1.5f},c{3.9f,8.4f+i*.95f,-.6f+i*1.8f};b=smin(b,kegel(p,a,c,1.35f,1.0f),.25f);u(t,kegel(p,c,c+V{-2.1f,.5f,.2f},.75f,.10f),H_KRALLE);}
  b=smin(b,ell(p-V{12.0f,8.7f,2.2f},{2.0f,1.9f,1.6f}),.5f);u(t,b,H_HAUT);u(t,ring(p,{10.2f,3.6f,0},norm({.1f,1,.25f}),4.0f,.55f),H_BRONZE);return t;}
// ---- Rumpf (Reihe 5), Ursprung = Mitte oben des Kastens 32x32 ----
enum{R_NIX,R_ROBE,R_PLATTE,R_GOLD,R_ROT,R_KNOCHEN,R_PERLE,R_FUTTER,R_CAPE,R_HORN,R_LOCH,R_FELL,R_LEDER,R_BAUCH};
static const Stoff S5[]={{5,5,0,0,1,1,0},{5,7,.0f,.55f,.8f,1.0f,.05f},{7,6,.0f,.42f,.50f,1.06f,.8f},{7,6,.60f,1,.75f,1.28f,1},{3,4,.0f,.85f,.55f,1.08f,1},{2,1,.15f,1,.62f,1.02f,.2f},{2,1,.35f,1,.6f,1.03f,1},{5,3,.15f,.55f,.7f,.95f,0},{3,4,.0f,.85f,.55f,1.05f,0},{2,1,.5f,1,.7f,1.02f,.8f},{5,5,0,0,.7f,.9f,0},{7,5,.35f,.0f,.6f,1.1f,0},{7,5,.45f,.1f,.6f,1.05f,.3f},{3,5,.55f,.25f,.6f,.95f,.1f}};
static void schaedel(Tr&t,V p,V m,float s){V q=(p-m)*(1/s);V a=q;a.x=fabsf(q.x);float k=smin(ell(q-V{0,-.9f,0},{3.4f,3.0f,2.6f}),quader(q,{0,2.0f,.4f},{1.75f,1.5f,1.5f},.7f),.9f);k=smin(k,ell(a-V{2.1f,.9f,.9f},{1.1f,.8f,1.0f}),.5f);
  float au=ell(a-V{1.4f,-.1f,2.3f},{1.0f,.95f,1.5f});float na=kegel(q,{0,1.0f,2.3f},{0,1.6f,2.3f},.18f,.42f);float z=std::max(fabsf(fabsf(fabsf(q.x)-.75f)-.0f)-.10f,std::max(2.4f-q.y,1.2f-q.z));z=std::min(z,std::max(fabsf(q.x)-.1f,std::max(2.4f-q.y,1.2f-q.z)));
  float kk=std::max(std::max(std::max(k,-au),-na),-z);u(t,kk*s,R_KNOCHEN);u(t,std::max(k+.45f,-1e9f)*s,R_LOCH);
  u(t,kette(a,{{2.6f,-2.6f,-.2f},{4.6f,-3.2f,.2f},{5.2f,-5.0f,.6f}},{.95f,.7f,.1f},.4f)*s,R_HORN);}
static void schulter(Tr&t,V s,float dy){V m{10.2f,5.4f+dy,.8f};V q=rz(s-m,.38f);float k=ell(q,{4.1f,3.5f,4.6f});k=std::max(k,q.y-2.0f);u(t,k,R_ROT);float k2=std::max(ell(q-V{.3f,1.6f,0},{4.0f,3.2f,4.6f}),q.y-3.6f);u(t,k2,R_ROT);
  u(t,std::max(std::max(k-.32f,fabsf(q.y-1.75f)-.38f),-9.f)*.9f,R_GOLD);u(t,std::max(std::max(k2-.3f,fabsf(q.y-3.4f)-.38f),-9.f)*.9f,R_GOLD);
  u(t,kette(s,{{11.6f,3.6f+dy,1.6f},{13.5f,2.2f+dy,2.0f},{13.9f,.6f+dy*.6f,2.1f}},{1.25f,.8f,.08f},.5f),R_HORN);u(t,ring(s,{11.8f,3.4f+dy,1.7f},norm({.75f,-.65f,.1f}),1.15f,.42f),R_GOLD);}
struct Rumpf{float d;int art;}; // art 0 Grundhaltung, 1 geduckt mit Fellbuckel, 2 Arme erhoben
static Tr rumpfV(V p,const Rumpf&R){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float y=p.y,d=R.d,w=atan2f(p.x,std::max(p.z+2,.01f));
  // Umhangfutter hinten
  float cy=cl((y-8-d)/(29-8-d),0,1);float cw=mixf(11.0f,14.3f,cy);float fu=std::max(fabsf(p.z+4.0f+.6f*sinf(s.x*1.3f))-.9f,s.x-cw)*.7f;fu=std::max(fu,std::max(5+d-y,y-29.0f+.5f*sinf(s.x*1.1f)))-.3f;const bool flug=R.art==3;
  if(flug){float ob=1.7f+1.2f*ss(6,0,s.x)+.55f*cosf(s.x*1.25f)*ss(4,8,s.x),rb=14.6f-.10f*(y-3)*(y>3)-.5f*sinf(y*.9f);fu=std::max((fabsf(p.z+4.4f+.8f*sinf(s.x*1.25f))-1.0f)*.7f,std::max((s.x-rb)*.8f,std::max((ob-y)*.7f,y-21.5f+.3f*s.x)));u(t,fu,R_CAPE);u(t,std::max(fu-.25f,std::min(fabsf(y-ob-.9f),fabsf(s.x-rb+.9f))*.7f-.25f),R_GOLD);}
  else u(t,fu,R_FUTTER);
  // Rumpf und Rock
  float to=ell(p-V{0,13.5f+d*.6f,-.5f},{10.8f,11.0f-d*.5f,7.2f});to=smin(to,ell(p-V{0,17.5f+d*.4f,1.0f},{8.8f,6.5f,6.6f}),2.f);to=std::max(to,3.5f+d-y);u(t,to,R_BAUCH);
  float rr=mixf(9.2f,12.0f,cl((y-19)/9,0,1))+.35f*sinf(w*9);float ro=std::max((sqrtf(p.x*p.x+(p.z+.5f)*(p.z+.5f)*1.9f)-rr)*.7f,std::max(20.f-y,y-(flug?23.4f:28.3f)+.4f*sinf(w*9)));u(t,ro,R_ROBE);
  // Brustplatten links und rechts, vernietet, mit Goldrand
  float ph=to-.75f;float l=(3.9f+.10f*(y-6)-s.x),un=y-(17.6f+d*.75f-.32f*(8-s.x)*(s.x<8?-.6f:0));float pl=std::max(ph,std::max(l,std::max(un,8.0f+d-y)));u(t,pl,R_PLATTE);
  u(t,std::max(ph-.28f,std::max(std::max(l-.3f,un-.3f),std::max(std::min(fabsf(l),fabsf(un))-.36f,7.f+d-y))),R_GOLD);
  {V b=s-V{7.6f,13.2f+d*.8f,6.6f-.0f};u(t,ell(b,{1.7f,1.9f,1.3f}),R_GOLD);u(t,ell(b-V{0,0,1.0f},{.85f,.95f,.7f}),R_ROT);}
  // Roter Winkelgurt
  {float gy=y-(19.6f+d*.62f+(s.x>6.2f?-.62f*(s.x-6.2f):.0f)-.35f*(6.2f-s.x)*(s.x<6.2f?1:0));u(t,std::max(to-1.05f,std::max(fabsf(gy)-1.0f,2.4f-s.x))*.8f,R_ROT);u(t,std::max(to-1.3f,std::max(fabsf(fabsf(gy)-1.0f)-.24f,2.4f-s.x))*.8f,R_GOLD);}
  // Guertel mit Schaessplatten und Mittelschild
  for(int i=0;i<2;i++){float hf=flug?1.0f:0;V q=rz(s-V{5.2f+i*4.2f,23.6f+d*.25f-i*.5f-2.2f*hf,6.4f-i*2.4f},.18f+.16f*i+.12f*hf);q.y*=1+.25f*hf;float a=quader(q,{0,0,0},{2.25f,2.9f,.8f},.7f);a=std::max(a,fabsf(q.x)*.75f+q.y-3.6f);u(t,a,R_PLATTE);u(t,std::max(a-.28f,std::max(fabsf(fabsf(q.x)*.75f+q.y-3.5f)-.35f,-1.f-q.y))*.8f,R_GOLD);}
  u(t,std::max(to-1.0f,fabsf(y-20.9f-d*.35f+.05f*s.x*s.x*.4f)-.85f)*.8f,R_LEDER);
  {V q=p-V{0,24.6f+d*.12f,7.8f};float a=quader(q,{0,0,0},{2.9f,3.9f,.9f},.8f);a=std::max(a,(fabsf(q.x)*1.1f+q.y-3.7f)*.75f);u(t,a,R_GOLD);u(t,std::max(quader(q,{0,-.3f,.7f},{1.9f,2.9f,.7f},.5f),(fabsf(q.x)*1.1f+q.y-2.6f)*.75f),R_PLATTE);}
  // Perlenkette zum Schaedel
  {V a{7.0f,4.6f+d,5.6f},b{5.0f,11.6f+d*.85f,8.6f},c{2.6f,17.6f+d*.6f,8.6f};if(R.art==2){}
   for(int i=0;i<7;i++){float q=i/6.f;V m=a*((1-q)*(1-q))+b*(2*q*(1-q))+c*(q*q);u(t,len(s-m)-(1.02f+.22f*q),R_PERLE);}}
  schaedel(t,p,{0,18.6f+d*.42f,8.6f},.98f);
  if(R.art==2){for(int i=0;i<3;i++){float yy=7.2f+i*2.5f;u(t,kette(s,{{0,yy+.9f,8.0f-.2f*i},{2.4f-.2f*i,yy+.2f,7.6f},{3.9f-.3f*i,yy-1.0f,6.4f}},{.95f,.8f,.35f},.3f),R_KNOCHEN);}}
  if(R.art==1||flug){float hu=kette(s,{{0,5.0f,-2.6f},{6.0f,4.4f,-2.4f},{11.5f,8.0f,-2.6f}},{2.8f,3.2f,2.4f},1.5f);hu+=.28f*sinf(s.x*3.4f+y*.9f)*ss(9,5,y);u(t,hu*.8f,R_FELL);}
  schulter(t,s,d);
  return t;}
static Tr rumpfH(V p,float d){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float y=p.y;
  // Umhang mit tiefen Falten, unten ausgestellt, Mitte geschlitzt und hochgezogen
  float q=cl((y-6-d)/(29-6-d),0,1);float R=mixf(9.6f,13.6f,powf(q,.8f)),f=.8f*cosf(s.x*1.22f)*ss(.1f,.6f,q);float z=p.z*1.55f;float um=(sqrtf(p.x*p.x+z*z)-R-f)*.55f;float sa=29.2f-2.4f*ss(4.5f,9.5f,s.x)*ss(15,11,s.x)*.8f+.25f*cosf(s.x*2.44f);
  um=std::max(um,std::max(4.5f+d*1.3f-y,y-sa));um=std::max(um,-3-p.z);u(t,um,R_CAPE);
  u(t,std::max(um-.22f,std::max(sa-1.7f-y,-9.f)),R_ROT);u(t,std::max(um-.34f,fabsf(y-sa+1.75f)-.3f),R_GOLD);
  // Lederkragen mit Goldborten, laeuft in eine Spitze aus
  float sp=16.6f+d*.62f-(s.x)*.98f;float kr=ell(p-V{0,9.5f+d,-1.0f},{11.5f,9.5f,8.6f});kr=smin(kr,um-.7f,1.f);float ko=d>0?1.5f:0;kr=std::max(kr,std::max(3.0f+d+ko+.04f*s.x*s.x-y,(y-sp)*.7f));kr=std::max(kr,-3-p.z);u(t,kr,R_LEDER);
  u(t,std::max(kr-.3f,(fabsf(y-sp+.75f)-.75f)*.7f),R_GOLD);u(t,std::max(kr-.3f,(fabsf(y-sp+4.1f)-.4f)*.7f),R_GOLD);
  u(t,kette(s,{{0,4.0f+d+ko,5.6f},{4.0f,4.0f+d+ko,5.0f},{8.2f,4.6f+d,2.6f}},{1.05f,1.0f,.9f},.4f),R_GOLD);
  {V m=p-V{0,11.0f+d*.85f,8.1f-.1f*d};V a=m;a.x=fabsf(m.x);u(t,ell(m,{1.5f,1.8f,.9f}),R_GOLD);u(t,ell(m-V{0,0,.7f},{.85f,1.1f,.6f}),R_ROT);}
  schulter(t,s,d+.2f);
  return t;}
// ---- Dreizack: k laengs (Spitze = -k), q quer ----
enum{T_NIX,T_STAHL,T_SCHAFT,T_GOLD,T_STEIN};
static const Stoff S4[]={{5,5,0,0,1,1,0},{6,1,.0f,.95f,.62f,1.03f,1},{6,1,.0f,.65f,.55f,1.0f,.8f},{3,4,.3f,1,.75f,1.3f,1},{7,6,.0f,.5f,.8f,1.3f,1}};
static Tr zackK(V p,float sp,float zw){V s=p;s.x=fabsf(p.x);Tr t{1e9f,0};
  float a=kette(V{p.x,p.y,p.z*1.0f},{{0,1.0f,0},{0,-2.4f,0},{0,sp,0}},{.85f,1.15f,.08f},.3f);u(t,a,T_STAHL);
  u(t,kette(s,{{0,2.0f,0},{3.2f,2.2f,0},{4.9f,.2f,0},{4.7f,-zw,0}},{1.0f,1.05f,1.0f,.08f},.8f),T_STAHL);
  u(t,kegel(s,{4.6f,1.4f,0},{5.6f,3.2f,0},.6f,.08f),T_STAHL);
  u(t,ell(p-V{0,2.0f,.6f},{1.75f,1.75f,1.5f}),T_GOLD);u(t,ell(p-V{0,2.0f,1.9f},{.85f,.85f,.6f}),T_STEIN);u(t,kegel(p,{0,4.0f,0},{0,4.9f,0},1.05f,1.05f),T_GOLD);return t;}
static float schaft(V p,V a,V b){return kegel(p,a,b,.86f,.86f);}
static void dekoR(Probe&q,V p,V n,int g,float k,float sp){
     if(q.m==R_BAUCH){ueber(q,5,5,0,.9f,.45f*ss(.2f,.8f,sinf(p.x*3.6f)*sinf(p.y*3.6f)));}
     if(q.m==R_CAPE&&g==2){float w=atan2f(p.x-22.f,p.z+1.f),c=cosf(w*7.5f),b=ss(8,15,p.y);ueber(q,3,5,.30f,.85f,.80f*ss(.25f,-.75f,c)*b);ueber(q,4,1,.12f,1.08f,.5f*ss(.6f,1.f,c)*b);}
     else if(q.m==R_CAPE){float c=cosf(p.x*1.22f),b=ss(9,17,p.y+fabsf(p.x)*.9f);ueber(q,3,5,.30f,.85f,.80f*ss(.25f,-.75f,c)*b);ueber(q,4,1,.12f,1.08f,.5f*ss(.6f,1.f,c)*b);}
     if(q.m==R_PLATTE&&!g)ueber(q,7,5,.35f,.9f,.45f*ss(.55f,.85f,sinf(p.x*2.6f+p.y*1.3f)*sinf(p.y*2.6f-p.x*1.3f)));
     if(q.m==R_LEDER&&g)ueber(q,7,5,.5f,.9f,.5f*ss(.5f,.85f,sinf(p.x*2.4f+p.y*2.4f)*sinf(p.y*2.4f-p.x*2.4f)));
     if(q.m==R_FELL)ueber(q,6,7,.3f,1.f,.6f*ss(.4f,.95f,sinf(fabsf(p.x)*3.4f+p.y*.9f+1.5f*sinf(p.y*1.7f)))*k);
     if(q.m==R_FUTTER)ueber(q,5,5,0,.8f,.5f*ss(.0f,.9f,sinf(p.x*1.3f)));}
int main(int c,char**v){
  {Figur F;F.pal=P6;F.st=S6;F.deko=dekoG;const V LN{-.45f,1.f,.75f};
   auto K=[&](std::string n,float yaw,float cy,float nick,int g,V li){float s=.95f;auto in=[=](V p){return rx(ry(p*(1/s),-yaw),-nick);};teil(F,n,32,16,g==1&&yaw!=0?18.f:g==0&&yaw>-3&&yaw<0?16.6f:16.f,cy,g,li,[=](V p){Tr t=kopfG(in(p),g==2);t.d*=s;return t;},in);};
   K("K0",0,8.0f,-.10f,1,MITTE);K("K1",-.80f,7.9f,-.10f,1,LN);K("K2",3.14159265f,8.1f,.0f,0,MITTE);K("K3",-2.40f,8.0f,0,0,LN);K("K4",0,7.0f,.10f,2,MITTE);
   auto A=[&](std::string n,Arm a){teil(F,n,16,24,0,0,0,{-.35f,1.f,.75f},[=](V p){return armG(p,a);});};
   A("A0",{{12.1f,13.2f,-1},{7.0f,16.0f,0},{6.4f,9.6f,1.5f},{.0f,-1,.1f},0,{1,0,0},2.3f});
   A("A3",{{12.1f,13.2f,-1},{7.0f,16.0f,0},{6.0f,9.6f,1.5f},{.05f,-1,.1f},1,{1,.12f,0},2.3f});
   A("A1",{{12.6f,4.4f,0},{6.6f,8.6f,.5f},{8.4f,13.8f,2},{.10f,1,.2f},1,{-1,0,.0f},2.3f});
   A("A4",{{12.6f,4.0f,0},{6.6f,8.0f,.5f},{4.6f,12.6f,2},{-.22f,1,.1f},2,{-1,-.2f,0},2.3f});
   A("A2",{{9.4f,4.4f,-.5f},{5.2f,11.8f,.5f},{9.6f,14.8f,2.5f},{1,.22f,.1f},1,{0,1,0},2.3f});
   A("A5",{{12.1f,13.2f,-1},{7.0f,16.0f,0},{5.8f,9.6f,1.0f},{.05f,-1,.0f},3,{1,.12f,0},2.0f});
   A("A6",{{12.2f,13.2f,-1},{6.8f,15.8f,0},{5.4f,9.8f,1.0f},{.0f,-1,.0f},3,{1,-.15f,0},2.0f});
   A("A7",{{12.6f,3.6f,-1},{10.4f,8.2f,0},{11.4f,11.6f,0},{0,1,0},9,{1,0,0},1.9f});
   teil(F,"F0",16,16,0,0,0,{-.35f,1.f,.75f},fussV);teil(F,"F1",16,16,0,0,0,{-.35f,1.f,.75f},fussH);
   alle(F,v[1]);}
  {Figur F;F.pal=P5;F.st=S5;F.deko=dekoR;
   auto V0=[&](std::string n,Rumpf r){teil(F,n,32,32,16,0,0,MITTE,[=](V p){return rumpfV(p,r);});};V0("V0",{0,0});V0("V1",{4.2f,1});V0("V2",{0,2});
   auto H0=[&](std::string n,float d){teil(F,n,32,32,16,0,1,MITTE,[=](V p){return rumpfH(p,d);});};H0("H0",0);H0("H1",4.2f);
   alle(F,v[1]);}
  {Figur F;F.pal=P4;F.st=S4;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==T_SCHAFT){float a=g==1?p.x:g==2?p.y:(p.x+p.y)*.7071f;ueber(q,7,5,.3f,.9f,0*a);}};
   auto D=[](V p){float r=.70710678f;return V{(p.x-p.y)*r,(p.x+p.y)*r,p.z};}; // Spitze nach oben links
   teil(F,"T0",16,16,0,0,0,{-.45f,1.f,.75f},[=](V p){V q=D(p);q.y-=11.6f;Tr t=zackK(q*(1/.92f),-8.0f,4.6f);t.d*=.92f;u(t,schaft(q,{0,3,-.2f},{0,14,-.2f}),T_SCHAFT);return t;});
   teil(F,"T1",16,16,0,0,1,{-.45f,1.f,.75f},[=](V p){V q{p.y-7.5f,p.x-8.0f,p.z};Tr t=zackK(q,-6.8f,3.6f);u(t,schaft(q,{0,3,-.2f},{0,14,-.2f}),T_SCHAFT);return t;});
   teil(F,"T2",16,16,0,0,2,{-.45f,1.f,.75f},[=](V p){V q{p.x-7.5f,p.y-8.0f,p.z};Tr t=zackK(q,-6.8f,3.6f);u(t,schaft(q,{0,3,-.2f},{0,14,-.2f}),T_SCHAFT);return t;});
   teil(F,"T3",8,8,0,0,0,{-.45f,1.f,.75f},[=](V p){return Tr{schaft(D(p),{0,-9,-.2f},{0,9.2f,-.2f}),T_SCHAFT};});
   teil(F,"T4",8,8,0,0,2,{-.45f,1.f,.75f},[=](V p){return Tr{schaft(p,{3.5f,-9,-.2f},{3.5f,6.75f,-.2f}),T_SCHAFT};});
   teil(F,"T5",8,8,0,0,1,{-.45f,1.f,.75f},[=](V p){return Tr{schaft(p,{-9,4.5f,-.2f},{6.75f,4.5f,-.2f}),T_SCHAFT};});
   alle(F,v[1]);}}
