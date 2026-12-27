// Dorfpersonen: gemeinsame Bausteine (Werkstoffe, Schaedel, Gesichter, Arme, Beine, Haende)
#pragma once
#include "kern.h"
enum{D_NIX,HAUT,HAAR,BART,HUT,BAND,KLEID,SAUM,HEMD,GURT,GOLD,HOSE,SCHUH,HAND,WEISS,DUNKEL,HOLZ,ROT,EX1,EX2,D_ANZ};
static const float PAL[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
struct Gesicht{int art=0;float ay=-1.7f,ax=2.05f,aw=1.1f,ah=1.45f;int iris=3;float irm=.5f;int bf=3;float bm=.45f,by=2.05f,bd=.27f,bx=1.25f,bn=0;int mart=0;float my=-4.4f,mw=.85f,mk=.2f;float falten=0,wange=.55f;bool wimpern=false;float lid=0;int rot=2;}; // rot: Farbe fuer Wangen und Lippen; 3, wo Index 2 gelb oder gruen ist
typedef std::function<void(Probe&,V,V,int,float,float)> Deko;
struct Person{Stoff st[D_ANZ];Gesicht g;Deko extra;std::vector<Teil>teile;
  Person(){for(auto&s:st)s={5,5,0,0,1,1,0};
    st[HAUT]={3,4,.62f,1,.90f,1.10f,0};st[HAND]={3,4,.62f,1,.85f,1.08f,0};st[HAAR]={7,6,0,.45f,.55f,1.08f,.3f};st[BART]={6,1,.3f,1,.72f,1.02f,0};
    st[HUT]={7,6,0,.55f,.6f,1.08f,.2f};st[BAND]={6,1,.3f,1,.7f,1.02f,0};st[KLEID]={7,6,0,.40f,.58f,1.06f,0};st[SAUM]={6,1,.35f,1,.7f,1.02f,0};st[HEMD]={6,1,.4f,1,.72f,1.02f,0};
    st[GURT]={3,3,0,0,.45f,1.0f,.3f};st[GOLD]={3,4,.2f,.95f,.7f,1.3f,1};st[HOSE]={7,6,0,.3f,.5f,1.0f,0};st[SCHUH]={2,1,0,.15f,.5f,1.05f,.5f};st[WEISS]={6,1,.45f,1,.75f,1.0f,.2f};st[DUNKEL]={5,1,0,.10f,.8f,1.1f,.3f};st[HOLZ]={3,4,0,.55f,.5f,1.05f,.2f};st[ROT]={2,1,0,.2f,.6f,1.08f,.5f};}
};
static const Stoff SCHWARZHAAR={5,1,.0f,.11f,.85f,1.05f,.45f};
// weiche Linie von a nach b in der Gesichtsebene
static inline float lin(float x,float y,float ax,float ay,float bx,float by,float d){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return ss(d,d*.45f,hypotf(x-ax-dx*t,y-ay-dy*t));}
static void antlitz(Probe&q,V p,float L,const Gesicht&G){
  if(p.z<1.0f)return;float x=p.x,y=p.y;
  if(G.wange>0)for(int s=-1;s<=1;s+=2)ueber(q,4,G.rot,G.rot==2?.55f:.42f,L*1.0f,G.wange*ei(x,y,s*(G.ax+1.25f),G.ay-1.6f,1.2f,.75f,.9f));
  for(int s=-1;s<=1;s+=2){float cx=s*G.ax,X=(x-cx)*s,Y=y-G.ay,f=1.1f/G.aw;
    if(G.falten>0){ueber(q,3,5,.1f,.85f*L,G.falten*lin(X,Y,-.9f,-G.ah-.35f,.85f,-G.ah-.15f,.20f));ueber(q,3,5,.1f,.85f*L,G.falten*std::max(lin(X,Y,G.aw+.35f,.1f,G.aw+1.1f,.55f,.17f),lin(X,Y,G.aw+.35f,-.3f,G.aw+1.1f,-.45f,.17f)));ueber(q,3,5,.1f,.85f*L,G.falten*lin(X,Y,-.75f,-1.7f,.35f,-3.0f,.19f));}
    if(G.art==1){float bg=Y+.42f*X*X-.35f;ueber(q,5,5,0,1,ss(.30f,.15f,fabsf(bg))*ss(1.45f,1.2f,fabsf(X)));}
    else{float h=G.ah,a=ei(X,Y,0,0,G.aw,h);if(G.lid>0){float lk=h-G.lid;float ab=ss(lk-.08f,lk+.12f,Y);ueber(q,3,4,.45f,.95f*L,a*ab);a*=1-ab;}
      ueber(q,1,1,0,.98f-.22f*ss(.2f,1.3f,Y),a);float iy=-.12f,ih=1.08f*h/1.45f,ir=ei(X,Y,-.1f,iy,.82f/f,ih)*a;
      ueber(q,5,G.iris,cl(.5f-.45f*(Y-iy)/1.1f,.05f,.95f)*G.irm*2,1.05f,ir);ueber(q,5,5,0,.75f,ei(X,Y,-.1f,iy+.1f,.42f/f,.52f*ih)*a);ueber(q,1,1,0,1,ei(x,Y,cx-.35f,iy+.42f*ih,.3f,.34f)*a);
      float yl=G.lid>0?h-G.lid:0,ob=h*sqrtf(std::max(0.f,1-X*X/(G.aw*G.aw*1.16f)));if(G.lid>0)ob=std::min(ob,yl);ueber(q,5,5,0,.9f,ss(.36f,.16f,fabsf(Y-ob+.02f))*ss(G.aw+.4f,G.aw+.1f,fabsf(X-.12f))*(Y>-.6f));
      if(G.wimpern)ueber(q,5,5,0,.9f,ss(.24f,.1f,fabsf(Y-.55f-(X-1.05f)*.75f))*(X>1.0f)*ss(1.85f,1.55f,X));}
    float by=Y-(G.by-.16f*X*X+G.bn*X);ueber(q,G.bf,5,G.bm,.85f,.92f*ss(G.bd,G.bd*.5f,fabsf(by))*ss(G.bx,G.bx-.3f,fabsf(X-.1f)));}
  if(G.falten>0)for(int i=0;i<2;i++)ueber(q,3,5,.1f,.85f*L,G.falten*.8f*ss(.18f,.07f,fabsf(y-(G.ay+3.3f+i*.75f)-.04f*x*x*-1.f))*ss(1.9f,1.3f,fabsf(x)));
  float my=y-G.my;
  if(G.mart==0)ueber(q,G.rot,5,.45f,.75f,ss(.30f,.13f,fabsf(my-(G.mk*x*x-.08f)))*ss(G.mw,G.mw-.25f,fabsf(x)));
  if(G.mart==1){float w=G.mw,o=my-(G.mk*x*x-.1f),a=ss(.0f,-.14f,o)*ss(-1.15f*(1-x*x/(w*w))-.05f,-1.15f*(1-x*x/(w*w))+.12f,o)*ss(w,w-.2f,fabsf(x));ueber(q,5,G.rot,.35f,.7f,a);ueber(q,1,1,0,1,a*ss(-.55f,-.4f,o));ueber(q,5,5,0,.8f,ss(.2f,.09f,fabsf(o))*ss(w+.15f,w-.1f,fabsf(x)));}
}
// Schaedel: breite, Kinnbreite, laenge des Kinns, Nase (Halbachsen, Hoehe), Ohren
struct Sch{float w=1,k=1,l=0;V n{.45f,.38f,.5f};float ny=-3.05f;float ohr=1;float spitz=0;};
static float schaedel(V p,const Sch&S){V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-.9f,-.1f},{4.95f*S.w,4.8f,4.8f});sk=smin(sk,ell(p-V{0,-3.2f-S.l*.5f,.9f},{3.75f*S.k,2.65f+S.l*.5f,3.8f}),1.2f);
  sk=smin(sk,ell(p-V{0,S.ny,4.55f+S.n.z*.6f},S.n),.4f);
  if(S.ohr>0){V e=ry(rz(s-V{4.85f*S.w,-1.7f,-.1f},-.22f),.45f);float g=S.ohr;float o=ell(e-V{.55f*g,.1f,0},{1.15f*g,1.55f*g,.62f});if(S.spitz>0)o=smin(o,kegel(e,{.5f*g,.4f,0},{(1.4f+S.spitz)*g,1.7f*g,0},.8f*g,.15f),.5f);o=std::max(o,-ell(e-V{.7f*g,.1f,.62f},{.62f*g,.95f*g,.45f}));sk=smin(sk,o,.3f);}
  return sk;}
// zweigeteilter Haarwulst oben (Mittelscheitel) und spitze Straehne
static float wulst(V s,float x,float y,float z,V r){return ell(rz(s-V{x,y,z},-.25f),r)+.10f*sinf(s.x*2.6f+s.z*2.1f+s.y*.8f);}
static float spitze(V p,V a,V b,float r){return kegel(p,a,b,r,.10f);}
// Haarkappe hinter dem Gesicht
static float kappe(V p,V r,float vorn,float unten,float stirn=1.0f){float h=ell(p-V{0,-.2f,-.5f},r);h=std::max(h,(p.z-vorn)-std::max(0.f,p.y-stirn)*2.f);return std::max(h,unten-p.y);}
static inline void hand(Tr&t,V o,V ha,V d,float sg,float r=1,int m=HAND){V hc=ha+d*(.65f*r);u(t,smin(ell(o-hc,{.98f*r,.98f*r,.98f*r}),kegel(o,hc+d*.1f,hc+d*(.75f*r)+V{-sg*.65f*r,0,.25f*r},.45f*r,.34f*r),.3f),m);}
// Arm: Aermel bis anteil des Unterarms, Bund am Ende
static void arme(Tr&t,V o,V a,V el,V ha,float sg,float r,float anteil,int aer,int bund,float weit=0,float hr=1){
  V d=norm(ha-el);float L=len(ha-el);
  u(t,smin(kegel(o,a,el,r*.86f,r*.80f),kegel(o,el,ha,r*.82f,r*.68f),.3f),HAND);
  if(anteil<=-1){}else if(anteil<=0){V e2=a+(el-a)*(1+anteil);u(t,kegel(o,a,e2,r*1.12f,r*1.15f),aer);V dd=norm(el-a);float al=dot(o-e2,dd);if(bund)u(t,std::max(kegel(o,a,e2+dd*.4f,r*1.2f,r*1.24f),fabsf(al-.35f)-.25f),bund);}
  else{V e2=el+d*(L*anteil);float k=smin(kegel(o,a,el,r*1.1f,r*1.08f),kegel(o,el,e2,r*1.08f,r*1.08f+weit),.35f);k=std::max(k,dot(o-e2,d));k+=.05f*sinf(dot(o-a,norm(ha-a))*3.2f);u(t,k,aer);if(bund)u(t,std::max(kegel(o,el,e2+d*.3f,r*1.18f,r*1.2f+weit),fabsf(dot(o-e2,d)+.12f)-.28f),bund);}
  hand(t,o,ha,d,sg,hr);}
static void arm(Tr&t,V o,V a,V ha,float l,float sg,float r,float anteil,int aer,int bund,V pol,float weit=0,float hr=1){arme(t,o,a,knick(a,ha,l,l,pol),ha,sg,r,anteil,aer,bund,weit,hr);}
static void bein(Tr&t,V o,V hu,V f,float dreh,float r,int hose,int schuh,float schaft=1.6f,float gr=1){
  u(t,kegel(o,hu,f+V{0,1.4f,-.3f},r,r*.88f),hose);V b=ry(o-f,-dreh);float bo=smin(kegel(b,{0,schaft,-.35f},{0,.9f,-.25f},1.22f*gr,1.2f*gr),ell(b-V{0,.85f,.75f},{1.38f*gr,1.05f*gr,2.0f*gr}),.5f);bo=std::max(bo,-b.y);u(t,bo,schuh);
  float so=std::max(ell(b-V{0,.85f,.75f},{1.5f*gr,1.15f*gr,2.12f*gr}),std::max(b.y-.35f,-b.y));u(t,so,DUNKEL);}
static float rumpf(V o,V a,V b,float r0,float r1,float ez=1.2f){float w=sqrtf(ez);return kegel({o.x,o.y,o.z*w},{a.x,a.y,a.z*w},{b.x,b.y,b.z*w},r0,r1)*.9f;}
static float ring(V o,float R,float y,float d,float h,float ez=1.2f){return std::max(fabsf(sqrtf(o.x*o.x+o.z*o.z*ez)-R)-d,fabsf(o.y-y)-h)-.08f;}
// Kopfbild 16x16
static void kopfbild(Person&P,std::string n,std::function<Tr(V)>f,float yaw,float ox=0,float oy=-.35f,float sc=.94f,float pit=.05f,int ges=1){auto in=[=](V p){return rx(ry(p*(1/sc),-yaw),pit);};P.teile.push_back({n,[=](V p){Tr t=f(in(p));t.d*=sc;return t;},in,ox,oy,ges});}
static void leibbild(Person&P,std::string n,std::function<Tr(V)>f,float yaw,float ox=0,float oy=-6.4f,float sc=1,int bw=16,int bh=16,int ges=0){auto in=[=](V p){return ry(p*(1/sc),-yaw);};P.teile.push_back({n,[=](V p){Tr t=f(in(p));t.d*=sc;return t;},in,ox,oy,ges,bw,bh});}
// Rock: Glocke von Radius oben (yo) nach unten (yu), n Falten
static float rock(V o,float yu,float yo,float ru,float ro,int n,float tief,float schw=0,float ez=1.15f){float w=atan2f(o.x,o.z),k=cl((o.y-yu)/(yo-yu),0,1);float R=mixf(ru,ro,powf(k,.75f))+tief*sinf(w*n+schw)*ss(1,.25f,k);float d=(sqrtf(o.x*o.x+o.z*o.z*ez)-R)*.74f;d=std::max(d,o.y-yo);return std::max(d,yu+.12f*sinf(w*n+schw)-o.y);}
static void straehnen(Probe&q,const Stoff&s,V p,V n,float k,float dicht=20,float al=.75f){float st=.5f+.5f*sinf(atan2f(p.x,-p.z)*dicht+p.y*.8f+2*sinf(p.y*.6f)),gl=ss(.72f,1,1-fabsf(n.y-.5f)*1.5f);ueber(q,s.a,s.b,cl(mixf(s.m0,s.m1,k)+.38f*(s.m1-s.m0+.12f)*(st-.5f)+.45f*(s.m1-s.m0)*gl*k,0,1),mixf(s.s0,s.s1,k)*(.88f+.16f*st)+.10f*gl,al);}
static void los(Person&P,const char*ord,const char*nur=nullptr){Figur F;F.pal=PAL;F.st=P.st;F.teile=P.teile;Person*Q=&P;
  F.deko=[Q](Probe&q,V p,V n,int ges,float k,float sp){
    if(q.m==HAUT&&ges)antlitz(q,p,mixf(.9f,1.08f,k),Q->g);
    if(q.m==HAAR||q.m==BART)straehnen(q,Q->st[q.m],p,n,k);
    if(Q->extra)Q->extra(q,p,n,ges,k,sp);};
  alle(F,ord);}
