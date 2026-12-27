// Dorfpersonen, Koerper
#include "dorf1.h"
static const float Q=-1.05f,H=3.14159f;
static V sp(V o){o.x=fabsf(o.x);return o;}
int main(int c,char**v){const char*O=v[1];
 {Person P; // verschraenkte Arme (079.0.2)
  P.st[HOSE]={7,6,.0f,.5f,.55f,1.05f,0};P.st[GURT]={3,3,0,0,.45f,1.0f,.3f};P.st[GOLD]={6,1,.4f,1,.8f,1.1f,1};
  leibbild(P,"b_stirn",[](V o){Tr t{1e9f,0};V s=sp(o);
    float ru=smin(rumpf(o,{0,5.6f,0},{0,9.0f,0},2.7f,3.5f),ell(o-V{0,9.6f,0},{4.0f,1.9f,2.6f}),.8f);u(t,ru,HAUT);
    // Weste offen, helle Kante
    float of=fabsf(o.x)-(.55f+.22f*(o.y-5.2f));float w=std::max(ru-.32f,-(o.z>0?of:1.f));w=std::max(w,-(len(s-V{4.6f,9.6f,0})-1.5f));w=std::max(w,5.0f-o.y);u(t,w,KLEID);if(o.z>0)u(t,std::max(ru-.44f,fabsf(of-.25f)-.26f),SAUM);
    u(t,kegel(o,{0,9.6f,0},{0,12.5f,.2f},1.5f,1.4f),HAUT);
    arme(t,o,{4.2f,9.7f,0},{5.6f,7.1f,1.0f},{-1.9f,7.1f,3.9f},1,1.42f,-1,0,0,0,1.05f);arme(t,o,{-4.2f,9.7f,0},{-5.6f,7.0f,1.2f},{2.3f,8.3f,3.6f},-1,1.42f,-1,0,0,0,1.05f);
    for(float g:{-1.f,1.f}){V e{g*5.6f,7.05f,1.1f};V h{-g*1.9f,g>0?7.1f:8.3f,3.8f};V d=norm(h-e);float al=dot(o-e,d);u(t,std::max(kegel(o,e,h,1.42f,1.2f),fabsf(al-4.6f)-.4f),GURT);}
    u(t,ring(o,2.95f,4.9f,.4f,.5f),GURT);u(t,std::max(std::max(fabsf(o.x)-.85f,fabsf(o.y-4.9f)-.7f),fabsf(o.z-2.9f)-.35f)-.12f,GOLD);
    float ho=ell(o-V{0,4.0f,0},{3.1f,1.5f,2.5f});for(int g=-1;g<=1;g+=2){V k{g*2.5f,1.9f,.3f};float b=smin(kegel(o,{g*1.6f,3.6f,0},k,1.7f,1.75f),ell(o-k,{1.95f,1.25f,1.9f}),.4f);ho=smin(ho,b+.07f*sinf(atan2f(o.x-k.x,o.z-k.z)*7),.35f);bein(t,o,{g*2.5f,2.0f,.2f},{g*2.7f,0,.4f},g*.35f,1.0f,HOSE,SCHUH,1.2f,1);}u(t,ho,HOSE);return t;},0,0,-6.3f);
  los(P,O);}
 {Person P; // Laeufer (079.10.0)
  P.st[HOSE]={7,5,.2f,.0f,.5f,.95f,0};P.st[EX1]={1,1,0,0,.75f,1.02f,0};P.st[KLEID]={7,6,0,.6f,.55f,1.06f,0};
  leibbild(P,"b_lauf",[](V o){Tr t{1e9f,0};V s=sp(o);
    float ru=smin(rumpf(o,{0,6.4f,0},{0,10.6f,0},2.25f,2.9f),ell(o-V{0,11.4f,0},{3.7f,1.8f,2.4f}),.8f);u(t,ru,HAUT);
    float of=.5f+.42f*std::max(0.f,o.y-7.2f);float w=std::max(ru-.3f,o.z>0?of-fabsf(o.x):-1.f);w=std::max(w,6.2f-o.y);u(t,w,KLEID);if(o.z>0)u(t,std::max(ru-.42f,fabsf(fabsf(o.x)-of-.2f)-.24f),SAUM);
    if(o.z>0)for(int i=0;i<3;i++)for(int g=-1;g<=1;g+=2){float y=7.4f+i*1.25f;V a{-g*(.6f+.42f*std::max(0.f,y-7.2f)),y,2.75f},b{g*(.6f+.42f*(y-6.0f)),y+1.2f,2.75f};u(t,kegel(o,a,b,.24f,.24f),EX1);}
    u(t,kegel(o,{0,11.4f,0},{0,14,.2f},1.4f,1.3f),HAUT);
    for(int g=-1;g<=1;g+=2){arme(t,o,{g*4.0f,11.5f,0},{g*5.6f,8.7f,-.3f},{g*5.3f,5.7f,1.0f},g,1.28f,-.35f,KLEID,SAUM,0,1.1f);V e{g*5.6f,8.7f,-.3f},h{g*5.3f,5.7f,1.0f},d=norm(h-e);u(t,std::max(kegel(o,e,h,1.3f,1.12f),fabsf(dot(o-e,d)-2.5f)-.5f),EX1);}
    u(t,ring(o,2.35f,5.9f,.35f,.4f),GURT);
    float ho=ell(o-V{0,5.0f,0},{2.75f,1.3f,2.2f});for(int g=-1;g<=1;g+=2){ho=smin(ho,kegel(o,{g*1.4f,5.0f,0},{g*2.0f,3.5f,.2f},1.45f,1.6f),.3f);bein(t,o,{g*1.8f,4.2f,.1f},{g*2.6f,0,.3f},g*.4f,1.05f,HAUT,SCHUH,1.9f,1.0f);u(t,hypotf(hypotf(o.x-g*2.55f,o.z+.1f)-1.15f,(o.y-2.25f)*.7f)-.32f,SAUM);}u(t,ho,HOSE);return t;},0,0,-6.4f);
  los(P,O);}
 // ---- Frauenkleid (080.2.0 vorn, 8.2 hinten, 4.2 und 6.2 seitlich) ----
 {Person P;P.st[HEMD]={6,1,.35f,1,.74f,1.03f,0};P.st[KLEID]={7,6,0,.5f,.55f,1.06f,0};P.st[EX1]={6,1,.0f,.55f,.7f,1.02f,0};
  auto f=[](float sch,float ar){return [=](V o){Tr t{1e9f,0};V s=sp(o);float y=o.y;
    float ro=rock(o,.35f,4.9f,4.75f,2.1f,9,.26f,sch*1.2f);u(t,ro,KLEID);u(t,std::max(ro-.14f,y-1.05f),HEMD);
    float bu=smin(rumpf(o,{0,4.9f,0},{0,6.6f,.1f},2.0f,2.35f),ell(o-V{0,6.7f,.1f},{2.6f,1.7f,2.1f}),.5f);u(t,bu,KLEID);
    // Schuerze mit Tasche
    if(o.z>0){float br=1.25f+.30f*(4.8f-y);u(t,std::max(std::max(ro-.24f,fabsf(o.x)-br),1.75f-y),EX1);}
    u(t,ring(o,2.12f,4.75f,.36f,.36f),EX1);V k=s-V{0,4.7f,-2.6f};u(t,std::min(ell(rz(k-V{.95f,.1f,0},.3f),{1.0f,.6f,.4f}),kegel(k,{.2f,0,0},{.9f,-2.2f,-.9f},.3f,.42f)),EX1);
    // breiter Schulterkragen
    float w=atan2f(o.x,o.z);V m=o-V{0,8.6f,.1f};float r=sqrtf(m.x*m.x+m.z*m.z*1.25f);float kr=std::max(fabsf(m.y+.42f*r-.1f)-.26f,r-3.75f-.2f*sinf(w*8));u(t,kr*.8f,HEMD);
    u(t,kegel(o,{0,7.8f,0},{0,10.2f,.2f},1.2f,1.1f),HAUT);u(t,ell(o-V{0,7.1f,2.55f},{.55f,.6f,.4f}),ROT);
    arme(t,o,{-2.9f,7.5f,0},{-4.7f,5.4f,.3f-ar*.7f},{-3.7f,3.7f,2.2f-ar*1.5f},-1,1.02f,.62f,KLEID,HEMD,.12f,.95f);arme(t,o,{2.9f,7.5f,0},{4.9f,5.5f,ar*.7f},{5.0f,3.2f,1.3f+ar*1.5f},1,1.02f,.62f,KLEID,HEMD,.12f,.95f);
    for(int g=-1;g<=1;g+=2){V b=o-V{g*1.5f,0,3.4f+g*sch*1.1f};u(t,std::max(ell(b-V{0,.55f,0},{1.05f,.85f,1.6f}),-b.y),SCHUH);}return t;};};
  leibbild(P,"b_kleid_v",f(0,0),0,0,-6.0f);leibbild(P,"b_kleid_h",f(0,0),H,0,-6.0f);leibbild(P,"b_kleid_s1",f(1,.8f),Q,0,-6.0f);leibbild(P,"b_kleid_s2",f(-1,-.8f),Q,0,-6.0f);los(P,O);}
 // ---- Rock und Schaerpe, Maenner (080.10.0 vorn, 14.2 hinten, 12.0 und 14.0 seitlich) ----
 {Person P;P.st[EX1]={2,1,.0f,.22f,.55f,1.05f,0};P.st[HOSE]={5,7,.1f,.35f,.8f,1.0f,0};P.st[SCHUH]={3,4,.0f,.25f,.55f,1.05f,.4f};P.st[KLEID]={7,6,0,.5f,.55f,1.06f,0};P.st[HEMD]={1,6,.35f,0,.75f,1.02f,0};
  auto f=[](float sch,float ar){return [=](V o){Tr t{1e9f,0};V s=sp(o);float y=o.y;
    float ro=rock(o,2.0f,5.1f,3.95f,2.6f,8,.2f,.5f);ro=std::max(ro,o.z>0?.35f+.16f*(5-y)-fabsf(o.x):-1.f);u(t,ro,KLEID);u(t,std::max(ro-.16f,y-2.55f),EX1);
    float bu=smin(rumpf(o,{0,5.0f,0},{0,7.2f,0},2.5f,2.85f),ell(o-V{0,7.4f,0},{3.3f,1.8f,2.35f}),.6f);u(t,bu,KLEID);
    if(o.z>0){u(t,std::max(std::max(bu-.22f,fabsf(o.x)-.95f),4.6f-y),EX1);float r2=sqrtf(o.x*o.x+o.z*o.z*1.15f)-3.55f;u(t,std::max(std::max(r2*.8f,fabsf(o.x)-1.15f),std::max(y-4.8f,1.35f-y)),EX1);u(t,std::max(std::max(r2*.8f-.1f,fabsf(o.x)-1.25f),std::max(y-2.2f,1.25f-y)),HEMD);u(t,std::max(bu-.34f,fabsf(fabsf(o.x)-1.1f)-.2f),HEMD);}
    u(t,ring(o,2.72f,4.9f,.42f,.5f),GURT);u(t,std::max(std::max(fabsf(o.x)-.8f,fabsf(y-4.9f)-.65f),fabsf(o.z-2.75f)-.35f)-.12f,GOLD);
    float kr=hypotf(hypotf(o.x,o.z-.1f)-1.65f,(y-8.6f)+o.z*.3f)-.5f;u(t,kr,HEMD);u(t,kegel(o,{0,7.8f,0},{0,10.4f,.2f},1.35f,1.3f),HAUT);
    arme(t,o,{-3.4f,7.9f,0},{-5.2f,5.8f,.1f-ar*.8f},{-4.9f,3.6f,1.6f-ar*1.8f},-1,1.18f,.70f,KLEID,HEMD,.3f,1.05f);arme(t,o,{3.4f,7.9f,0},{5.3f,6.0f,ar*.8f},{4.9f,4.1f,2.0f+ar*1.8f},1,1.18f,.70f,KLEID,HEMD,.3f,1.05f);
    for(int g=-1;g<=1;g+=2)bein(t,o,{g*1.4f,2.6f,0},{g*1.7f,sch*g>0?.0f:.15f,.2f+g*sch*1.7f},g*.25f,1.15f,HOSE,SCHUH,1.6f,.98f);return t;};};
  leibbild(P,"b_rock_v",f(.35f,0),0,0,-6.2f);leibbild(P,"b_rock_h",f(-.5f,.2f),H,0,-6.2f);leibbild(P,"b_rock_s1",f(.8f,.7f),Q,0,-6.2f);leibbild(P,"b_rock_s2",f(-1.1f,-.8f),Q,0,-6.2f);los(P,O);}
 {Person P; // Betrunkener im Schneidersitz mit Krug (079.6.0) in Farbreihe 0: 2 = hellgruen, 6/7 = orange/rot
  P.st[HOSE]={5,7,.08f,.34f,.8f,1.0f,0};P.st[KLEID]={7,6,0,.65f,.6f,1.06f,0};P.st[HEMD]={2,1,.2f,1,.75f,1.02f,0};P.st[SCHUH]={3,4,.1f,.6f,.6f,1.05f,.3f};P.st[EX1]={3,4,0,.6f,.55f,1.1f,.4f};
  leibbild(P,"b_trunk",[](V o){Tr t{1e9f,0};V s=sp(o);float y=o.y;
    float bu=smin(ell(o-V{0,4.2f,.2f},{3.7f,3.4f,3.1f}),ell(o-V{0,7.6f,0},{3.9f,1.9f,2.6f}),1.2f);u(t,bu,HEMD);float w=std::max(bu-.35f,o.z>0?1.0f+.20f*(8-y)-fabsf(o.x):-1.f);u(t,w,KLEID);if(o.z>0)u(t,std::max(bu-.46f,fabsf(fabsf(o.x)-1.15f-.20f*(8-y))-.24f),GOLD);
    u(t,ring(o,3.55f,2.9f,.42f,.55f,1.35f),GURT);u(t,std::max(std::max(fabsf(o.x)-.9f,fabsf(y-3.0f)-.75f),fabsf(o.z-3.2f)-.35f)-.12f,GOLD);
    float b=1e9f;b=smin(kegel(s,{1.8f,1.9f,0},{5.6f,1.7f,2.0f},1.9f,1.7f),kegel(s,{5.6f,1.7f,2.0f},{1.6f,1.1f,4.4f},1.65f,1.25f),.4f);b=std::max(b,-y)+.06f*sinf(s.x*2.2f+o.z);u(t,b,HOSE);
    for(int g=-1;g<=1;g+=2){V f=ry(o-V{g*3.5f,0,4.6f},g*.95f);u(t,std::max(smin(ell(f-V{0,.95f,.3f},{1.15f,1.05f,1.9f}),ell(f-V{0,1.2f,1.7f},{1.0f,1.1f,.9f}),.3f),-f.y),SCHUH);}
    arme(t,o,{-3.8f,7.8f,0},{-5.6f,5.4f,.6f},{-5.2f,6.6f,3.0f},-1,1.2f,.62f,KLEID,SAUM,.2f,1.05f);arme(t,o,{3.8f,7.8f,0},{5.5f,5.2f,.5f},{3.6f,5.4f,3.2f},1,1.2f,.62f,KLEID,SAUM,.2f,1.05f);
    V k=o-V{-5.0f,9.4f,3.4f};k=rz(k,-.18f);float r=hypotf(k.x,k.z);float kr=std::max(r-1.35f,fabsf(k.y)-1.6f)-.1f;kr=std::max(kr,-std::max(r-1.0f,-k.y));u(t,kr,EX1);u(t,std::max(fabsf(r-1.42f)-.16f,std::min(fabsf(k.y-.9f),fabsf(k.y+1.0f))-.22f),GOLD);u(t,smin(ell(k-V{0,1.7f,0},{1.35f,.75f,1.35f}),ell(k-V{.7f,1.9f,.5f},{.75f,.65f,.7f}),.3f),HEMD);
    return t;},0,0,-5.9f);los(P,O);}
 {Person P; // Flaschen in der Hand des Betrunkenen (074.14.2, 15.2)
  P.st[EX1]={2,1,.0f,.75f,.75f,1.05f,1.4f};P.st[EX2]={7,6,0,.5f,.7f,1.1f,.8f};P.st[KLEID]={7,6,0,.65f,.6f,1.06f,0};
  auto f=[](V h,float rot){return [=](V o){Tr t{1e9f,0};hand(t,o,h-V{-.9f,.2f,-1.2f},{-.9f,.35f,0},1,1.0f);V k=rz(o-h-V{0,.2f,.2f},rot);float r=hypotf(k.x,k.z);float b=smin(ell(k-V{0,.6f,0},{1.35f,1.75f,1.35f}),kegel(k,{0,1.6f,0},{0,3.2f,0},.62f,.55f),.5f);u(t,b,EX1);u(t,std::max(b-.05f,fabsf(k.y-.1f)-.62f),EX2);u(t,kegel(k,{0,3.2f,0},{0,3.7f,0},.55f,.6f),HOLZ);return t;};};
  leibbild(P,"flasche1",f({-.5f,-1.2f,0},-.12f),0,0,-.5f,1,8,8);leibbild(P,"flasche2",f({1.0f,-1.0f,0},-1.0f),0,.1f,.2f,1,8,8);los(P,O);}
 {Person P; // Junge (074.10.2 vorn, 0.2 rechts)
  P.st[HOSE]={7,6,0,.35f,.55f,1.06f,0};P.st[SCHUH]={3,4,0,.3f,.55f,1.05f,.4f};P.st[HEMD]={6,1,.4f,1,.78f,1.03f,0};
  auto f=[](float sch,float ar){return [=](V o){Tr t{1e9f,0};V s=sp(o);float y=o.y;
    float bu=smin(rumpf(o,{0,4.0f,0},{0,6.2f,0},2.35f,2.45f),ell(o-V{0,6.5f,0},{2.9f,1.6f,2.1f}),.5f);u(t,bu,HEMD);
    // Latzhose
    if(o.z>0)u(t,std::max(std::max(bu-.28f,fabsf(o.x)-1.35f),std::max(y-5.9f,3.4f-y)),HOSE);u(t,std::max(bu-.28f,std::max(fabsf(s.x-1.25f)-.36f,5.0f-y)),HOSE);u(t,ell(s-V{1.2f,5.6f,2.45f},{.38f,.38f,.35f}),GOLD);
    float ho=ell(o-V{0,3.4f,0},{2.75f,1.4f,2.3f});for(int g=-1;g<=1;g+=2){V k{g*1.65f,1.75f,.1f+g*sch*.6f};ho=smin(ho,kegel(o,{g*1.3f,3.3f,0},k,1.45f,1.55f),.25f);bein(t,o,{g*1.6f,2.4f,0},{g*1.8f,0,.2f+g*sch*1.3f},g*.3f,.95f,HAUT,SCHUH,1.2f,.9f);u(t,std::max(kegel(o,{g*1.3f,3.3f,0},k,1.5f,1.72f),fabsf(o.y-.95f)-.3f),SAUM);}u(t,ho,HOSE);
    u(t,hypotf(hypotf(o.x,o.z)-1.5f,(y-7.75f)+o.z*.3f)-.42f,SAUM);u(t,kegel(o,{0,7,0},{0,9.4f,.2f},1.15f,1.1f),HAUT);
    for(int g=-1;g<=1;g+=2)arme(t,o,{g*2.9f,6.9f,0},{g*4.5f,5.3f,.0f+g*ar*.6f},{g*4.6f,3.5f,1.1f+g*ar*1.6f},g,.98f,-.05f,HEMD,SAUM,0,.95f);return t;};};
  leibbild(P,"b_junge_v",f(0,0),0,0,-6.1f);leibbild(P,"b_junge_s",f(-.9f,-.7f),-Q,-.4f,-6.1f);los(P,O);}
 {Person P; // Frau mit Besen (074.10.0 links gefegt, 12.0 Mitte)
  P.st[KLEID]={7,6,0,.75f,.6f,1.08f,0};P.st[EX1]={2,1,.0f,.35f,.72f,1.08f,0};P.st[EX2]={2,1,.35f,1,.8f,1.05f,0};
  auto f=[](V u0,V o1){return [=](V o){Tr t{1e9f,0};float y=o.y;V a=u0,d=norm(o1-u0);
    float ro=rock(o,.3f,4.6f,4.3f,2.1f,9,.24f);u(t,ro,KLEID);if(o.z>0)u(t,std::max(std::max(ro-.26f,fabsf(o.x)-(1.7f+.35f*(4.6f-y))),1.2f-y),EX1);u(t,std::max(ro-.16f,y-.85f),EX1);
    float bu=smin(rumpf(o,{0,4.6f,0},{0,6.6f,0},2.05f,2.5f),ell(o-V{0,7.0f,0},{2.9f,1.7f,2.2f}),.5f);u(t,bu,KLEID);u(t,ring(o,2.15f,4.5f,.4f,.4f),EX1);
    u(t,hypotf(hypotf(o.x,o.z)-1.7f,(y-8.2f)+o.z*.3f)-.55f,EX1);u(t,kegel(o,{0,7.4f,0},{0,9.6f,.2f},1.2f,1.1f),HAUT);
    // Besen
    float L=len(o1-u0);u(t,kegel(o,a+d*2.6f,o1,.42f,.38f),HOLZ);V q=o-a;float al=dot(q,d);V r=q-d*al;V qx=norm(cross(d,V{0,0,1}));float bx=dot(r,qx),bz=dot(r,cross(qx,d));float br=mixf(2.75f,.85f,cl(al/3.2f,0,1));float be=std::max(std::max(hypotf(bx,bz*1.5f)-br-.13f*sinf(bx*7),al-3.3f)*.7f,-al+.25f*sinf(bx*5.2f));u(t,be,EX2);u(t,std::max(hypotf(bx,bz*1.4f)-br-.2f,fabsf(al-2.75f)-.33f)*.8f,GURT);
    V h1=a+d*(L*.70f),h2=a+d*(L*.92f);
    arme(t,o,{-3.0f,7.5f,0},{-5.0f,5.6f,1.4f},h1+V{-.7f,0,.1f},-1,1.12f,.66f,KLEID,EX1,.25f,.95f);arme(t,o,{3.0f,7.5f,0},{4.9f,5.8f,1.4f},h2+V{.7f,0,.1f},1,1.12f,.66f,KLEID,EX1,.25f,.95f);return t;};};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==EX2)ueber(q,3,5,.2f,.85f,.6f*ss(.35f,.9f,sinf(p.x*6.5f+p.z*1.5f)));};
  leibbild(P,"b_besen_l",f({-4.9f,.2f,7.4f},{1.7f,7.4f,3.4f}),0,0,-3.4f);leibbild(P,"b_besen_m",f({.0f,.0f,8.6f},{.2f,8.0f,3.6f}),0,0,-3.4f);los(P,O);}
 {Person P; // Holzfaeller (074.4.2 zieht, 6.2 schiebt; Blick links) und Saege (074.14.3, 15.3)
  P.st[KLEID]={7,6,.0f,1.0f,.6f,1.06f,0};P.st[HOSE]={6,1,.5f,1,.72f,1.02f,0};P.st[SCHUH]={2,3,.3f,.0f,.6f,1.06f,.5f};P.st[EX1]={7,7,0,0,.55f,1.0f,0};P.st[HEMD]={6,1,.5f,1,.8f,1.03f,0};
  auto f=[](float vor,V hl,V hr,V fl,V fr){return [=](V o){Tr t{1e9f,0};V g=o-V{0,0,vor*ss(2,8.5f,o.y)};float y=o.y;V s=sp(g);
    float bu=smin(rumpf(g,{0,5.4f,0},{0,8.6f,.1f},2.35f,2.75f),ell(g-V{0,9.1f,0},{3.4f,1.9f,2.5f}),.7f);u(t,bu,KLEID);u(t,std::max(bu-.1f,fabsf(fabsf(g.x)-1.5f)-.38f)-.18f,EX1);
    u(t,ring(g,2.55f,5.3f,.4f,.45f),GURT);u(t,std::max(std::max(fabsf(g.x)-.75f,fabsf(y-5.3f)-.6f),fabsf(g.z-2.55f)-.35f)-.12f,GOLD);u(t,kegel(g,{0,9.6f,0},{0,12.6f,.6f},1.35f,1.3f),HAUT);u(t,hypotf(hypotf(g.x,g.z)-1.7f,(g.y-10.5f)+g.z*.3f)-.5f,HEMD);
    float ho=ell(g-V{0,4.4f,-.1f},{2.85f,1.5f,2.5f});V F[2]={fl,fr};for(int i=0;i<2;i++){float q=i?1:-1;V k=knick({q*1.5f,4.2f,0},F[i]+V{0,1.8f,-.2f},1.9f,1.9f,{0,0,1});ho=smin(ho,smin(kegel(o,{q*1.5f,4.2f,0},k,1.6f,1.5f),kegel(o,k,F[i]+V{0,2.2f,-.2f},1.5f,1.45f),.3f),.3f);bein(t,o,k,F[i],q*.15f,1.0f,HAUT,SCHUH,1.7f,1.05f);}u(t,ho,HOSE);
    V z{0,0,vor*.95f};arm(t,o,V{-3.4f,9.3f,0}+z,hl,3.5f,-1,1.22f,.55f,KLEID,HEMD,{-.5f,-1,0},.15f,1.15f);arm(t,o,V{3.4f,9.3f,0}+z,hr,3.5f,1,1.22f,.55f,KLEID,HEMD,{.5f,-1,0},.15f,1.15f);return t;};};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==KLEID){float a=ss(.72f,.92f,sinf(p.y*3.1f)),b=ss(.72f,.92f,sinf((p.x+p.z)*2.6f));ueber(q,7,7,0,mixf(.6f,1,k),.55f*std::max(a,b));}};
  leibbild(P,"b_holz_zieh",f(-.6f,{-1.6f,8.6f,6.1f},{1.4f,7.9f,6.5f},{-1.7f,0,2.4f},{1.7f,.7f,-3.4f}),-1.2f,1.3f,-6.2f);leibbild(P,"b_holz_schieb",f(1.8f,{-1.6f,8.4f,5.8f},{1.4f,7.6f,6.3f},{-1.7f,0,2.0f},{1.7f,.9f,-3.4f}),-1.2f,1.3f,-6.2f);
  P.st[WEISS]={7,6,.0f,1.0f,.6f,1.08f,1.f};
  leibbild(P,"saege",[](V o){Tr t{1e9f,0};float x=o.x;float zz=fabsf(fmodf(x+200.f,2.f)-1.f);float ob=.9f+zz*1.65f;float b=std::max(std::max((o.y-ob)*.52f,-2.9f-o.y),fabsf(o.z)-.35f);b=std::max(b,-9.4f-x);u(t,b,WEISS);
    V g=o-V{-9.6f,-.4f,0};u(t,smin(kegel(g,{0,-1.6f,0},{0,2.2f,0},.95f,.8f),ell(g-V{0,2.4f,0},{.95f,.8f,.95f}),.2f),HOLZ);return t;},0,0,0,1,24,8,7);
  auto alt=P.extra;P.extra=[alt](Probe&q,V p,V n,int g,float k,float sp){alt(q,p,n,g,k,sp);if(q.m==WEISS){float y=p.y;ueber(q,6,1,ss(-.6f,1.6f,y),1.0f,ss(-1.0f,-.2f,y));ueber(q,7,6,.3f*ss(-3,-1,y),.95f,ss(-.7f,-1.2f,y));ueber(q,1,1,0,1.05f,.8f*ss(.16f,.06f,fabsf(y+.85f)));}};
  los(P,O);}
 {Person P; // Flaschenhaendler im Schneidersitz (074.8.0, 2.2), auch kahler Alter
  P.st[KLEID]={7,6,0,.55f,.55f,1.06f,0};P.st[HOSE]={6,1,.0f,.85f,.72f,1.02f,0};P.st[HEMD]={1,6,.4f,.0f,.75f,1.0f,0};P.st[SCHUH]={2,1,0,.2f,.6f,1.08f,.5f};P.st[EX1]={5,7,.05f,.3f,.8f,1.0f,0};
  auto f=[](V hl,V hr,V el){return [=](V o){Tr t{1e9f,0};V s=sp(o);float y=o.y;
    float bu=smin(ell(o-V{0,4.0f,-.2f},{3.6f,3.6f,2.9f}),ell(o-V{0,8.0f,-.2f},{4.3f,2.0f,2.6f}),1.2f);u(t,bu,EX1);float w=std::max(bu-.35f,o.z>0?1.3f+.14f*(8-y)-fabsf(o.x):-1.f);u(t,w,KLEID);if(o.z>0)u(t,std::max(bu-.47f,fabsf(fabsf(o.x)-1.45f-.14f*(8-y))-.28f),HEMD);
    u(t,ring(o,3.45f,2.9f,.45f,.6f,1.4f),ROT);
    float b=smin(kegel(s,{1.8f,1.9f,0},{5.4f,1.8f,2.0f},2.0f,1.85f),kegel(s,{5.4f,1.8f,2.0f},{1.7f,1.2f,4.3f},1.8f,1.35f),.4f);b=std::max(b,-y)+.09f*sinf(s.x*2.4f+o.z*1.3f+y);u(t,b,HOSE);
    for(int g=-1;g<=1;g+=2){V f=ry(o-V{g*1.9f,0,5.1f},g*1.15f);u(t,std::max(smin(ell(f-V{0,.9f,.2f},{1.0f,.95f,1.7f}),kegel(f,{0,.8f,1.2f},{0,1.9f,2.2f},.7f,.2f),.4f),-f.y),SCHUH);}
    arme(t,o,{-4.1f,8.1f,0},el,hl,-1,1.3f,.70f,KLEID,HEMD,.45f,1.05f);arme(t,o,{4.1f,8.1f,0},{5.9f,5.6f,1.0f},hr,1,1.3f,.70f,KLEID,HEMD,.45f,1.05f);return t;};};
  leibbild(P,"b_haendler1",f({-1.0f,5.2f,4.6f},{1.4f,5.0f,4.4f},{-5.8f,5.4f,1.0f}),0,0,-5.9f);leibbild(P,"b_haendler2",f({-5.4f,3.4f,4.4f},{1.4f,5.0f,4.4f},{-5.9f,5.8f,.2f}),0,0,-5.9f);los(P,O);}
 {Person P; // Sahasrahlas Frau (075.8.2)
  P.st[KLEID]={7,6,0,.40f,.58f,1.06f,0};P.st[HEMD]={6,1,.0f,.75f,.75f,1.03f,0};P.st[EX1]={1,6,.35f,0,.8f,1.03f,0};P.st[SCHUH]={2,1,0,.15f,.6f,1.05f,.4f};P.st[EX2]={2,1,0,.2f,.65f,1.08f,0};
  leibbild(P,"b_weiss",[](V o){Tr t{1e9f,0};V s=sp(o);float y=o.y;
    float ro=rock(o,1.0f,5.4f,4.7f,2.7f,9,.24f);u(t,ro,KLEID);u(t,std::max(ro-.16f,y-1.65f),EX2);if(o.z>0){u(t,std::max(std::max(ro-.25f,fabsf(o.x)-(1.3f+.26f*(5.4f-y))),2.1f-y),EX1);}
    float bu=smin(rumpf(o,{0,5.2f,0},{0,7.6f,0},2.6f,2.9f),ell(o-V{0,8.0f,0},{3.4f,1.9f,2.5f}),.6f);u(t,bu,KLEID);u(t,ring(o,2.75f,5.2f,.4f,.42f),EX2);
    // Schultertuch, vorn ueberkreuzt
    V m=o-V{0,9.7f,.0f};float r=sqrtf(m.x*m.x+m.z*m.z*1.3f);float tu=std::max(fabsf(m.y+.55f*r-.25f)-.34f,r-4.35f-.16f*sinf(atan2f(o.x,o.z)*12));tu=smin(tu,kegel(s,{1.9f,8.0f,2.5f},{.1f,6.4f,3.3f},.8f,.55f),.3f);u(t,tu*.8f,HEMD);u(t,ell(o-V{0,6.6f,3.6f},{.7f,.7f,.45f}),GOLD);
    u(t,kegel(o,{0,8.6f,0},{0,11.4f,.2f},1.3f,1.2f),HAUT);
    for(int g=-1;g<=1;g+=2){arme(t,o,{g*3.5f,8.3f,0},{g*5.3f,6.2f,.2f},{g*5.0f,4.1f,2.0f},g,1.22f,.66f,KLEID,EX1,.2f,1.0f);V b=ry(o-V{g*2.0f,0,3.0f},-g*.35f);u(t,std::max(ell(b-V{0,.8f,0},{1.4f,1.1f,2.0f}),-b.y),SCHUH);}return t;},0,0,-6.2f);los(P,O);}
 {Person P; // Trommler (075.6.2, 8.0 mit erhobenem Arm) und Stock (075.10.3)
  P.st[EX1]={1,4,.3f,.0f,.8f,1.02f,.3f};P.st[EX2]={5,7,.05f,.28f,.8f,1.0f,0};P.st[HOLZ]={3,4,.05f,.55f,.55f,1.05f,.4f};P.st[HOSE]={5,7,.05f,.28f,.8f,1.0f,0};P.st[WEISS]={6,1,.1f,.6f,.75f,1.05f,.3f};P.st[KLEID]={7,6,0,.55f,.55f,1.06f,0};
  auto f=[](int hoch){return [=](V o){Tr t{1e9f,0};V s=sp(o);float y=o.y;
    float bu=smin(ell(o-V{0,4.4f,-.3f},{3.7f,3.6f,2.9f}),ell(o-V{0,9.0f,-.2f},{4.3f,2.1f,2.7f}),1.4f);u(t,bu,EX2);float w=std::max(bu-.35f,o.z>0?.9f+.16f*(9-y)-fabsf(o.x):-1.f);u(t,w,KLEID);if(o.z>0)u(t,std::max(bu-.47f,fabsf(fabsf(o.x)-1.05f-.16f*(9-y))-.28f),SAUM);
    if(o.z>0)u(t,std::max(bu-.2f,fabsf(o.x)-.5f-.1f*(y-4)),SAUM);
    u(t,ring(o,3.6f,3.6f,.45f,.65f,1.4f),ROT);u(t,smin(kegel(o,{-2.6f,3.6f,3.0f},{-3.4f,1.5f,4.2f},.55f,.75f),ell(o-V{-2.6f,3.6f,3.1f},{.75f,.75f,.6f}),.2f),ROT);
    float b=smin(kegel(s,{1.8f,1.9f,0},{5.2f,1.7f,1.6f},2.0f,1.8f),kegel(s,{5.2f,1.7f,1.6f},{1.7f,1.1f,4.0f},1.7f,1.3f),.4f);b=std::max(b,-y);u(t,b,HOSE);V fu=ry(o-V{-2.6f,0,4.6f},-1.0f);u(t,std::max(ell(fu-V{0,.85f,0},{1.05f,.95f,1.8f}),-fu.y),SCHUH);
    // Trommel liegt schraeg rechts vor ihm: Fell links, Reifen, Spannschnuere
    V k=o-V{3.35f,3.0f,3.7f};k=ry(k,-.55f);k=rz(k,-.12f);float r=hypotf(k.y,k.z),ax=k.x;float ra=2.25f+.35f*cosf(ax*.62f);float tr=std::max(r-ra,fabsf(ax)-2.45f)-.1f;u(t,tr,HOLZ);u(t,std::max(r-2.05f,fabsf(ax+2.55f)-.22f)-.08f,EX1);for(float q:{-2.25f,2.25f})u(t,std::max(fabsf(r-2.4f)-.14f,fabsf(ax-q)-.3f)-.06f,GOLD);
    {float w2=atan2f(k.y,k.z),z=fabsf(fmodf(w2*2.55f+20,2.f)-1.f)*2-1;u(t,std::max(r-ra-.28f,fabsf(ax-z*1.9f)-.22f)*.6f,EX1);}
    arme(t,o,{4.2f,8.9f,0},{6.0f,6.6f,1.4f},{4.4f,5.6f,4.2f},1,1.25f,.6f,KLEID,SAUM,.25f,1.05f);
    if(hoch){arme(t,o,{-4.0f,9.2f,0},{-6.0f,9.0f,1.4f},{-6.3f,12.2f,1.8f},-1,1.2f,.45f,KLEID,SAUM,.2f,1.0f);}
    else{V h{-3.6f,5.6f,4.4f};arme(t,o,{-4.2f,8.9f,0},{-6.0f,6.6f,1.6f},h,-1,1.25f,.6f,KLEID,SAUM,.25f,1.05f);V d=norm(V{4.4f,-2.2f,.8f});u(t,kegel(o,h+V{.2f,-.1f,.9f}-d*1.6f,h+V{.2f,-.1f,.9f}+d*4.4f,.36f,.42f),WEISS);u(t,ell(o-h-V{.2f,-.1f,.9f}-d*4.6f,{.72f,.72f,.72f}),ROT);}
    return t;};};
  leibbild(P,"b_trommel1",f(0),0,0,-6.0f);leibbild(P,"b_trommel2",f(1),0,0,-6.0f);
  leibbild(P,"stock",[](V o){Tr t{1e9f,0};u(t,kegel(o,{-2.5f,2.3f,0},{2.2f,-2.0f,0},.5f,.62f),WEISS);u(t,ell(o-V{2.3f,-2.1f,0},{1.0f,1.0f,1.0f}),ROT);return t;},0,0,0,1,8,8);los(P,O);}
}
