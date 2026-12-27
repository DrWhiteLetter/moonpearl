// Baukasten fuer Personen (Gruppe pers3): Koepfe mit Frisur/Bart/Hut/Brille, Koerper mit Tunika, Robe oder Kleid
#pragma once
#include "kern.h"
enum{H_NIX,H_HAUT,H_HAAR,H_WEISS,H_BART,H_HUT,H_BAND,H_BRILLE,H_GLAS,H_WAMS,H_SAUM,H_AERM,H_KRAGEN,H_GURT,H_GOLD,H_HEMD,H_HOSE,H_SCHUH,H_HAND,H_BODEN,H_STEIN,H_BAHN,H_TUCH,H_ANZ};
struct KP{int haar=1,bart=0,brille=0;float ohr=2.6f,nase=.5f,backe=0,pitch=.05f;};
struct GP{int auge=1,iris=5;float brau=.0f,dick=.3f;int ba=5,bb=5;int falten=0,mund=1,wange=0,zwinker=0;};
struct BP{int art=0;float yaw=0;V hl{-4.2f,4.2f,1.8f},hr{4.2f,4.2f,1.8f},fl{-1.7f,0,.2f},fr{1.7f,0,.2f};float breit=1,saum=3.0f,schw=0;int extra=0;};
static const Straehne H_AUF[]={ // nach oben hinten gekaemmt, Mittelscheitel
 {{.2f,2.5f,4.7f},{1.9f,4.7f,3.9f},{3.3f,5.3f,.6f},1.45f},{{1.3f,2.1f,4.6f},{3.7f,3.6f,3.2f},{5.3f,2.6f,.2f},1.35f},{{2.9f,1.5f,4.0f},{4.7f,1.5f,2.4f},{5.6f,-.6f,.2f},1.15f},{{.6f,4.2f,2.6f},{2.0f,5.4f,.8f},{2.4f,5.0f,-2.4f},1.4f},{{4.1f,1.4f,2.9f},{5.0f,-.3f,2.2f},{5.0f,-2.4f,1.8f},.7f}};
static const Straehne H_NACK[]={{{4.5f,0,-1.6f},{5.4f,-2.4f,-1.9f},{5.3f,-4.6f,-1.7f},1.4f},{{2.6f,0,-4.0f},{3.1f,-3.f,-4.6f},{2.8f,-5.4f,-4.3f},1.6f},{{.5f,0,-4.6f},{.7f,-3,-5.2f},{.6f,-5.7f,-4.8f},1.6f}};
static const Straehne H_KURZ[]={ // Junge: wuscheliger Pony
 {{-1.0f,3.6f,3.9f},{-2.6f,2.0f,4.6f},{-3.7f,-.3f,3.9f},1.0f},{{-.5f,3.8f,4.2f},{-1.3f,2.0f,5.1f},{-2.1f,.4f,5.0f},.95f},{{0,3.9f,4.3f},{-.1f,2.2f,5.3f},{-.7f,.6f,5.3f},.9f},{{.4f,3.8f,4.3f},{1.2f,2.2f,5.1f},{.9f,.5f,5.2f},.9f},{{.9f,3.6f,4.0f},{2.5f,2.1f,4.7f},{2.7f,.4f,4.7f},.95f},{{1.4f,3.4f,3.7f},{3.7f,1.7f,3.9f},{4.3f,-.6f,3.4f},1.0f}};
static const Straehne H_OBEN[]={{{.8f,4.4f,.6f},{2.4f,4.7f,-.2f},{4.0f,5.0f,-1.4f},1.1f},{{2.6f,3.4f,.6f},{4.5f,3.7f,0},{6.2f,3.3f,-1.2f},1.1f},{{3.6f,1.6f,.4f},{5.3f,1.0f,.2f},{6.4f,-1.0f,-.4f},1.1f},{{4.3f,.6f,1.8f},{5.1f,-1.0f,1.9f},{4.9f,-3.0f,1.9f},.8f}};
static const Straehne H_PONY[]={ // Maid: voller gescheitelter Pony
 {{.2f,4.3f,3.1f},{1.3f,2.9f,4.9f},{1.5f,.75f,5.15f},.9f},{{.6f,4.4f,2.8f},{2.5f,2.8f,4.3f},{3.3f,.2f,4.4f},1.0f},{{1.0f,4.2f,2.2f},{3.7f,2.6f,3.2f},{4.8f,-1.2f,3.1f},1.1f}};
static const Straehne H_LANG[]={{{4.7f,1.0f,2.0f},{5.6f,-2.4f,2.4f},{4.5f,-6.0f,3.3f},1.15f},{{5.0f,1.0f,.4f},{6.5f,-2.8f,.5f},{5.3f,-6.4f,1.0f},1.35f},{{4.6f,.5f,-1.8f},{6.1f,-3.2f,-2.0f},{4.7f,-6.7f,-2.0f},1.6f},{{2.7f,0,-4.0f},{3.6f,-4.0f,-4.7f},{2.6f,-6.8f,-4.4f},1.8f},{{.6f,0,-4.6f},{.9f,-4,-5.4f},{.7f,-6.9f,-5.0f},1.8f}};
static Tr kopfM(V p,const KP&K){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float br=K.backe;float sk=ell(p-V{0,-.9f,-.1f},{4.95f,4.8f,4.8f});sk=smin(sk,ell(p-V{0,-3.2f,.9f},{3.85f+br,2.65f,3.8f+br*.3f}),1.2f);
  sk=smin(sk,ell(p-V{0,-3.0f+K.nase*.15f,4.75f+K.nase*.35f},{.32f+K.nase*.55f,.28f+K.nase*.45f,.35f+K.nase*.55f}),.5f);
  if(K.haar==0||K.haar==3||K.haar==5)sk=smin(sk,ell(p-V{0,.6f,-.2f},{4.9f,4.7f,4.9f}),.8f);
  {V e=ry(rz(s-V{4.6f,-1.2f,.6f},-.42f),.35f);e.z*=1.7f;float oh=kegel(e,{0,0,0},{K.ohr,.4f,0},1.3f,.3f)*.62f;oh=std::max(oh,-ell(e-V{1.0f,.05f,1.15f},{1.5f,.7f,.75f}));sk=smin(sk,oh,.4f);}
  u(t,sk,H_HAUT);
  float ri=.10f*sinf(atan2f(s.x,-p.z)*13+p.y*.35f);
  if(K.haar==1||K.haar==7){ // Onkel, Schwarzhaariger: hochgekaemmt
    float h=ell(p-V{0,.2f,-.6f},{5.45f,5.3f,5.2f});h=std::max(h,(p.z-1.4f)-std::max(0.f,p.y-.9f)*2.2f);h=std::max(h,-4.8f-p.y);
    for(auto&a:H_AUF)h=smin(h,str(s,a),.30f);for(auto&a:H_NACK)h=smin(h,str(s,a)+ri*.6f,.35f);u(t,h,H_HAAR);}
  if(K.haar==2){float h=ell(p-V{0,.1f,-.5f},{5.6f,5.5f,5.4f});h=std::max(h,(p.z-1.6f)-std::max(0.f,p.y-1.f)*2.f);h=std::max(h,-4.4f-p.y);
    for(auto&a:H_KURZ)h=smin(h,str(p,a),.12f);for(auto&a:H_OBEN)h=smin(h,str(s,a),.3f);for(auto&a:H_NACK)h=smin(h,str(s,a)+ri*.6f,.35f);u(t,h,H_HAAR);}
  if(K.haar==4){float h=ell(p-V{0,-.2f,-.5f},{5.5f,5.45f,5.3f});h=std::max(h,(p.z-1.7f)-std::max(0.f,p.y-1.0f)*2.f);
    for(auto&a:H_PONY)h=smin(h,str(s,a),.12f);for(auto&a:H_LANG)h=smin(h,str(s,a)+ri*.6f,.35f);u(t,h,H_HAAR);
    V b=rx(p-V{0,2.9f,-.2f},.10f);u(t,std::max(h-.34f,fabsf(b.y)-.45f)*.85f,H_BAND);}
  if(K.haar==6){ // Landstreicher: struppig, Bart geht ins Haar ueber
    float n=.16f*sinf(p.x*3+p.y*2)*sinf(p.z*3-p.y*1.5f);float h=ell(p-V{0,.1f,-.5f},{5.6f,5.4f,5.4f})+n;h=std::max(h,(p.z-1.6f)-std::max(0.f,p.y-1.6f)*2.f);
    for(auto&a:H_KURZ)h=smin(h,str(p-V{0,.7f,0},a),.12f);for(auto&a:H_OBEN)h=smin(h,str(s,a),.25f);for(auto&a:H_NACK)h=smin(h,str(s,a)+ri,.35f);u(t,h,H_HAAR);}
  if(K.haar==3||K.haar==5){ // Kranz weisser Haare
    float w=1e9f;for(int i=0;i<7;i++){float a=1.15f+i*.33f,r=5.0f;V c{sinf(a)*r,-.9f-.25f*i*(i<3?.7f:.5f),cosf(a)*r};float R=1.35f+.12f*sinf(i*2.4f);w=smin(w,ell(s-c,{R,R*1.35f,R}),.35f);w=smin(w,kegel(s,c,c+V{sinf(a)*.9f,-1.9f,cosf(a)*.9f},R*.8f,.2f),.3f);}
    if(K.haar==5)w=smin(w,ell(s-V{5.1f,.9f,1.0f},{1.0f,1.5f,1.2f}),.4f);else w=smin(w,kegel(s,{4.7f,.9f,1.6f},{5.4f,2.7f,1.0f},1.2f,.3f),.4f);
    w+=.07f*sinf(s.x*5+p.y*3+p.z*4);u(t,w,H_WEISS);}
  if(K.haar==3){V b=rx(p-V{0,3.6f,-.5f},.06f);float k=std::max(ell(b,{3.75f,2.45f,3.75f}),-b.y);float r=sqrtf(b.x*b.x+b.z*b.z);u(t,k,H_HUT);u(t,sqrtf((r-3.7f)*(r-3.7f)+b.y*b.y*.6f)-.42f,H_BAND);u(t,ell(b-V{0,2.5f,0},{.5f,.42f,.5f}),H_BAND);}
  if(K.bart==1){ // Vollbart mit Schnauzer
    float b=ell(p-V{0,-3.9f,.9f},{4.55f+br,3.0f,4.35f});float ob=-2.75f+.34f*std::max(0.f,s.x-1.6f)*1.3f;b=std::max(b,p.y-ob);b=std::max(b,-1.2f-p.z);b=std::max(b,-ell(p-V{0,-4.15f,5.2f},{1.15f,.62f,1.6f}));
    b=smin(b,kegel(s,{.7f,-5.2f,3.9f},{.35f,-6.7f,3.6f},1.3f,.35f),.8f);b+=.09f*sinf(s.x*5.2f+p.y*.8f)*ss(1.5f,3,p.z);
    b=smin(b,smin(kegel(s,{.25f,-3.45f,5.25f},{1.7f,-3.75f,4.75f},.52f,.62f),kegel(s,{1.7f,-3.75f,4.75f},{3.2f,-4.5f,3.5f},.62f,.25f),.3f),.12f);u(t,b,H_BART);}
  if(K.bart==2){ // weisser Schnauzer, haengend, kleiner Kinnbart
    float b=smin(kegel(s,{.3f,-3.6f,5.2f},{2.0f,-4.2f,4.8f},.62f,.85f),kegel(s,{2.0f,-4.2f,4.8f},{3.1f,-6.3f,3.9f},.85f,.2f),.4f);b+=.07f*sinf(s.x*6+p.y*2);u(t,b,H_WEISS);
    float br2=kegel(s,{1.1f,.45f,4.75f},{3.0f,.35f,4.05f},.42f,.55f);br2=smin(br2,kegel(s,{3.0f,.35f,4.05f},{4.5f,-1.1f,3.3f},.5f,.12f),.2f);u(t,br2,H_WEISS);}
  if(K.bart==3){float b=ell(p-V{0,-3.8f,.8f},{4.4f,3.0f,4.2f});b=std::max(b,p.y+2.5f-.5f*std::max(0.f,s.x-1.7f));b=std::max(b,-1.f-p.z);b=std::max(b,-ell(p-V{0,-4.2f,5.1f},{1.3f,.6f,1.6f}));b+=.10f*sinf(s.x*5+p.y*3);b=smin(b,kegel(s,{.2f,-3.55f,5.2f},{2.4f,-4.1f,4.4f},.5f,.4f),.15f);u(t,b,H_HAAR);}
  if(K.brille){V g=s-V{2.15f,-1.5f,5.0f};g=ry(g,-.36f);float r=sqrtf(g.x*g.x+g.y*g.y);u(t,sqrtf((r-1.75f)*(r-1.75f)+g.z*g.z)-.27f,H_BRILLE);u(t,kegel(p,{-.6f,-1.2f,5.6f},{.6f,-1.2f,5.6f},.24f,.24f),H_BRILLE);u(t,kegel(s,{3.8f,-1.2f,4.7f},{5.3f,-1.0f,.8f},.2f,.2f),H_BRILLE);}
  return t;}
static Tr leibM(V o,const BP&P){Tr t{1e9f,0};float y=o.y,b=P.breit,w=atan2f(o.x,o.z);V s=o;s.x=fabsf(o.x);
  float ax=o.x/b;
  if(P.art==0){ // Tunika, Hose, Stiefel
    float br=smin(ell(V{ax,y-7.4f,o.z},{3.35f,2.5f,2.6f}),kegel({ax,y,o.z*1.15f},{0,7,0},{0,5,0},2.7f,2.75f)*.9f,.6f);
    float R=mixf(4.1f,2.8f,cl((y-P.saum)/(5.2f-P.saum),0,1))+.2f*sinf(w*9)*ss(5,P.saum,y);float rs=sqrtf(powf(ax-P.schw*ss(5,2,y),2)+o.z*o.z*1.2f);
    float ro=std::max(std::max((rs-R)*.78f,y-5.4f),P.saum+.18f*sinf(w*5)-y);ro=std::max(ro,-std::max((rs-R+.7f)*.78f,y-P.saum-.7f));
    float to=smin(br,ro,.35f)+.05f*sinf(o.x*2.3f+y*1.9f);u(t,to,P.extra==1&&y<5.2f?H_HOSE:H_WAMS);u(t,std::max(ro-.2f,y-P.saum-.18f*sinf(w*5)-.45f),H_SAUM);
    u(t,std::max(fabsf(sqrtf(ax*ax+o.z*o.z*1.25f)-2.8f)-.42f,fabsf(y-5.15f)-.5f)-.08f,H_GURT);
    if(o.z>0){float sn=std::max(std::max(fabsf(o.x)-.85f,fabsf(y-5.15f)-.75f),fabsf(o.z-2.75f)-.4f)-.12f;sn=std::max(sn,-(std::max(fabsf(o.x)-.38f,fabsf(y-5.15f)-.3f)));u(t,sn,H_GOLD);
      u(t,std::max(to-.12f,s.x-(y-6.4f)*.62f),H_HEMD);}
    float kr=sqrtf(powf(sqrtf(ax*ax+o.z*o.z)-1.9f,2)+powf(y-9.4f+o.z*.3f,2))-.5f;u(t,kr,H_KRAGEN);u(t,kegel(o,{0,8.6f,0},{0,11,.2f},1.5f,1.5f),H_HAUT);
    if(P.extra==1){for(int g=-1;g<=1;g+=2)u(t,std::max(to-.24f,fabsf(s.x-1.9f)-.42f)+(y<5?1.f:0),H_BAHN);u(t,std::max(std::max(to-.26f,fabsf(o.x)-2.4f),std::max(y-7.6f,4.8f-y))+(o.z<0?1.f:0),H_BAHN);u(t,len(s-V{1.9f,7.0f,2.75f})-.33f,H_GOLD);}
    if(P.extra==2){float ts=ell(s-V{2.9f*b,4.2f,.9f},{.9f,1.1f,1.0f});if(o.x>0)u(t,ts,H_GURT);}
    for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr,hu{g*1.4f*b,3.9f,0},kn=f+V{0,1.6f,-.2f};V k=knick(hu,kn,1.6f,1.6f,{g*.15f,0,1});float ho=smin(kegel(o,hu,k,1.45f*b,1.3f),kegel(o,k,kn,1.3f,1.25f),.4f);u(t,ho,H_HOSE);
      V q=ry(o-f,-g*.2f);float bo=smin(kegel(q,{0,1.8f,-.2f},{0,.95f,-.2f},1.4f,1.3f),ell(q-V{0,.95f,.85f},{1.45f,1.15f,2.1f}),.6f);bo=std::max(bo,-q.y);u(t,bo,H_SCHUH);u(t,std::max(bo-.17f,fabsf(q.y-2.05f)-.28f),H_GOLD);}}
  else{ // Robe oder Kleid
    float fuss=P.extra&4?P.saum:P.art==1?.25f:.35f,top=P.art==1?6.6f:5.8f,un=(P.art==1?5.05f:5.6f)*b,ob=(P.art==1?2.75f:2.35f)*b;float schw=P.schw*ss(5,0,y);float rx_=o.x-schw*cosf(P.yaw),rz_=o.z+schw*sinf(P.yaw);
    float rs=sqrtf(rx_*rx_+rz_*rz_*1.15f),wf=atan2f(rx_,rz_);float R=mixf(un,ob,powf(cl(y/top,0,1),P.art==1?.95f:.72f))+(P.art==1?.20f:.26f)*sinf(wf*(P.art==1?8:10))*ss(top-.5f,1.2f,y);
    float ro=std::max(std::max((rs-R)*.74f,y-top-.1f),fuss-y);float br=smin(ell(V{o.x/b,y-7.2f,o.z-.1f},{P.art==1?3.1f:2.75f,2.2f,2.3f}),kegel({o.x/b,y,o.z*1.15f},{0,5.6f,0},{0,7.6f,0},P.art==1?2.6f:2.05f,2.55f)*.9f,.5f);
    if(P.extra&4)for(int g=-1;g<=1;g+=2){V f=g<0?P.fl:P.fr,q=ry(o-f,-g*.2f);float bo=smin(kegel(q,{0,2.6f,-.2f},{0,.95f,-.2f},1.2f,1.2f),ell(q-V{0,.95f,.85f},{1.4f,1.1f,2.1f}),.6f);u(t,std::max(bo,-q.y),H_SCHUH);}
    if(P.art==1)ro=smin(ro,br,.8f);u(t,br,P.art==1?H_WAMS:H_HEMD);u(t,ro,H_WAMS);u(t,std::max(ro-.13f,y-fuss-.85f-.1f*sinf(wf*10)),H_SAUM);
    if(P.extra&1&&o.z>0){float bw=.9f+.12f*(top-y);u(t,std::max(ro-.24f,fabsf(rx_)-bw),H_BAHN);u(t,std::max(ro-.3f,fabsf(fabsf(rx_)-bw)-.16f),H_GOLD);}
    float gy=y-(P.art==1?5.2f:5.6f)+(o.z>0?.5f*ss(2.2f,0,s.x):0);u(t,std::max(fabsf(sqrtf(o.x*o.x/b/b+o.z*o.z*1.15f)-(P.art==1?3.0f:2.35f))-.38f,fabsf(gy)-.4f)-.08f,H_GURT);
    if(P.art==1){ // breiter Kragen mit Spange
      float kr=std::max(ell(o-V{0,8.6f,.1f},{3.5f*b,1.75f,3.0f}),-(y-7.5f)-1.0f*ss(1.8f,0,s.x)*(o.z>0)-.3f*sinf(w*6)*.5f);u(t,kr,H_KRAGEN);u(t,ell(o-V{0,7.5f,2.95f},{.75f,.62f,.5f}),H_STEIN);}
    else{u(t,std::max(ell(o-V{0,8.7f,.5f},{2.3f,1.0f,2.2f}),-(o.z+.6f)),H_HAUT);float kr=std::max(fabsf(sqrtf(o.x*o.x+(o.z-.2f)*(o.z-.2f))-2.35f)-.38f,fabsf(y-8.35f+.35f*(o.z>0)*ss(2,0,s.x))-.42f)-.1f;u(t,kr,H_KRAGEN);}
    u(t,kegel(o,{0,8.2f,0},{0,10.5f,.2f},1.15f,1.1f),H_HAUT);
    if(!(P.extra&4))u(t,ell(o-V{0,.1f,0},{un+.35f,.5f,un*.85f}),H_BODEN);
    if(P.extra&2){float tu=std::max(std::max((rs-R-.5f)*.74f,o.z+.8f),y-6.2f);tu=std::max(tu,1.f-y);tu=smin(tu,std::max(ell(o-V{0,7.2f,-.2f},{3.0f,2.2f,2.6f}),o.z+.9f),.8f);u(t,tu,H_TUCH);u(t,ell(s-V{.95f,5.7f,-2.95f},{1.15f,.75f,.55f}),H_BAND);u(t,len(o-V{0,5.7f,-3.15f})-.5f,H_STEIN);}}
  // Arme
  float sw=P.art==0?2.85f*b:2.95f*b,sy=P.art==0?8.1f:8.0f;
  for(int g=-1;g<=1;g+=2){V a{g*sw,sy,0},ha=g<0?P.hl:P.hr;V el=knick(a,ha,2.6f,2.6f,{g*1.f,-.5f,-.4f});V d=norm(ha-el);float L=len(ha-el);
    if(P.art==0){float ku=kegel(o,a,el,1.4f,1.35f);u(t,ku+.05f*sinf(dot(o-a,norm(el-a))*5),H_WAMS);u(t,std::max(ku-.18f,fabsf(dot(o-a,norm(el-a))-len(el-a)*.92f)-.26f),H_SAUM);u(t,kegel(o,el,ha,1.05f,.92f),H_AERM);u(t,kegel(o,el+d*(L*.62f),ha,1.2f,1.12f),H_GURT);}
    else if(P.art==1){u(t,ell(o-a,{1.6f,1.5f,1.6f}),H_AERM);float ku=smin(kegel(o,a,el,1.3f,1.3f),kegel(o,el,ha-d*.1f,1.3f,1.75f),.4f);ku=std::max(ku,dot(o-ha,d)-.1f);u(t,ku+.07f*sinf(dot(o-el,d)*4+o.x),H_AERM);u(t,std::max(ku-.2f,fabsf(dot(o-ha,d)+.3f)-.33f),H_BAND);}
    else{float pu=ell(o-V{g*3.3f*b,7.9f,0},{1.6f,1.5f,1.6f})+.08f*sinf(atan2f(y-7.9f,o.z)*8);u(t,pu,H_AERM);u(t,smin(kegel(o,a,el,.8f,.8f),kegel(o,el,ha,.82f,.7f),.3f),H_HAUT);u(t,kegel(o,ha-d*.75f,ha-d*.1f,.98f,.98f),H_BAND);}
    V hc=ha+d*.65f;V q=norm(cross(d,V{0,0,1}));u(t,smin(ell(o-hc,{.98f,.98f,.98f}),kegel(o,hc,hc+q*(-g*.95f)+d*.35f+V{0,0,.3f},.5f,.38f),.3f),H_HAND);}
  return t;}
// Junges Gesicht wie gesicht() in kern.h, mit waehlbarer Wangen- und Mundfarbe
static void jung(Probe&q,V p,float L,const GP&G,int wang,int mund){if(p.z<1.2f)return;float x=p.x,y=p.y;
  for(int s=-1;s<=1;s+=2)ueber(q,4,wang,.45f,L*(wang==3?.98f:1.03f),.55f*ei(x,y,s*3.3f,-3.3f,1.2f,.75f,.9f));
  Probe k=q;gesicht(k,p,L,G.iris,0,G.ba,G.falten==0);bool wm=fabsf(y+3.3f)<1.9f*0+.0f||y<-3.2f;if(!wm||fabsf(x)<0)q=k;
  if(y>-3.6f&&wm){}
  ueber(q,3,3,0,.95f,.5f*ei(x,y,.2f,-3.4f,.38f,.16f));float my=y+4.4f;ueber(q,mund,5,.3f,.85f,ss(.30f,.13f,fabsf(my-(.2f*x*x-.08f)))*ss(.85f,.6f,fabsf(x)));}
// Gesichter der Erwachsenen: kleinere Augen, kraeftige Brauen, Falten
static void antlitz(Probe&q,V p,float L,const GP&G){if(p.z<1.2f)return;float x=p.x,y=p.y,ax=fabsf(x);
  if(G.auge==0){jung(q,p,L,G,G.wange?G.wange:3,G.wange?G.wange:3);return;}
  for(int s=-1;s<=1;s+=2)ueber(q,4,G.wange?G.wange:3,.4f,L*1.0f,.5f*ei(x,y,s*3.2f,-2.9f,1.1f,.75f,.9f));
  ueber(q,3,3,0,.85f*L,.35f*ei(x,y,0,-1.2f,.55f,1.2f,.6f)*ss(-.2f,.4f,-x)); // Nasenruecken
  for(int s=-1;s<=1;s+=2){float X=(x-s*2.05f)*s,Y=y+1.55f;const int au=G.zwinker&&s<0?2:G.auge;
    if(au==1){float h=.98f,a=ei(X,Y,0,0,1.12f,h);ueber(q,1,1,0,.98f,a);float ir=ei(X,Y,-.12f,-.05f,.68f,.82f)*a;ueber(q,5,G.iris,G.iris==5?0:.45f,1.0f,ir);ueber(q,5,5,0,.8f,ei(X,Y,-.12f,0,.38f,.48f)*a);ueber(q,1,1,0,1,ei(x,Y,s*-.12f-.25f+0*s,.32f,.24f,.26f)*0);
      ueber(q,1,1,0,1,ei(x-s*2.05f,Y,-.35f,.3f,.24f,.26f)*a);float ob=h*sqrtf(std::max(0.f,1-X*X/1.4f));ueber(q,5,5,0,.9f,ss(.36f,.15f,fabsf(Y-ob+.05f))*ss(1.5f,1.2f,ax>0?fabsf(X-.08f):9)*(Y>-.05f));}
    if(au==2)ueber(q,5,5,0,1,ss(.30f,.14f,fabsf(Y+.35f-.32f*X*X+.1f))*ss(1.4f,1.1f,fabsf(X)));
    if(au==3){ueber(q,1,G.iris,.35f,1.02f,ei(X-.1f,Y+.05f,0,0,1.5f,1.5f)*.85f);ueber(q,5,5,0,1,ei(X,Y,-.25f,-.05f,.50f,.68f));ueber(q,1,1,0,1.1f,ss(.35f,.12f,fabsf(X*s+Y*.9f-1.05f))*ei(X,Y,0,0,1.5f,1.5f)*.8f);ueber(q,3,3,0,.8f,0);}
    if(au==4)ueber(q,5,5,0,1,ss(.30f,.14f,fabsf(Y-.1f+.36f*X*X-.2f))*ss(1.4f,1.1f,fabsf(X)));
    if(G.dick>0){float by=Y-(1.55f+G.brau*(X)-.12f*X*X);ueber(q,G.ba,G.bb,.35f,.85f,ss(G.dick+.12f,G.dick-.06f,fabsf(by)*(1+.22f*std::max(0.f,X)))*ss(1.7f,1.35f,fabsf(X-.05f)));}
    if(G.falten){ueber(q,3,5,.2f,.85f,.55f*ss(.2f,.07f,fabsf(Y+1.35f-.22f*X*X+.12f))*ss(1.1f,.7f,fabsf(X)));ueber(q,3,5,.15f,.85f,.6f*ss(.18f,.06f,fabsf(X-1.75f))*ss(.7f,.3f,fabsf(Y+.1f)));}}
  if(G.falten>1)for(int i=0;i<2;i++)ueber(q,3,5,.1f,.9f,.5f*ss(.2f,.07f,fabsf(y-1.75f-i*.95f-.08f*x*x*.5f))*ss(2.3f-.4f*i,1.6f-.4f*i,ax));
  ueber(q,3,3,0,.8f,.6f*ei(x,y,0,-3.5f,.75f,.2f));
  float my=y+4.35f;if(G.mund==1)ueber(q,3,5,.6f,.8f,ss(.28f,.12f,fabsf(my-.12f*x*x))*ss(1.15f,.85f,ax));
  if(G.mund==2){float a=ei(x,my,0,-.1f,1.15f,.62f);ueber(q,5,2,.15f,.8f,a);ueber(q,1,1,0,1,a*ss(.05f,.2f,my));ueber(q,2,2,0,1,a*ei(x,my,0,-.6f,.7f,.35f));}
  if(G.mund==3)ueber(q,3,5,.6f,.8f,ss(.28f,.12f,fabsf(my+.12f*x*x))*ss(1.0f,.7f,ax));
  if(G.mund==4)ueber(q,2,5,.3f,.9f,ei(x,my,0,-.05f,.95f,.38f));}
// Haarglanz mit Straehnen; a..b = Farbpaar, gl = Glanzfarbe
static void haarglanz(Probe&q,V p,V n,float k,int a,int b,float m0,float m1,float s0,float s1,int gl,float st){
  float w=.5f+.5f*sinf(atan2f(p.x,-p.z)*22+p.y*.8f+2*sinf(p.y*.5f)),g=ss(.72f,1,1-fabsf(n.y-.5f)*1.5f);ueber(q,a,b,cl(mixf(m0,m1,k)+.3f*(w-.5f)*(m1-m0+.15f),0,1),mixf(s0,s1,k)*(1+.22f*(w-.5f)),.9f);if(gl)ueber(q,b,gl,.55f,1.0f,st*g*k*(.35f+.65f*w));}
static void teilK(Figur&F,const char*n,KP K,float yaw,float ox,float oy,int ges,float sc=.94f,float roll=0){auto T=[=](V p){return rx(ry(rz(p*(1/sc),-roll),-yaw),K.pitch);};F.teile.push_back({n,[=](V p){Tr t=kopfM(T(p),K);t.d*=sc;return t;},T,ox,oy,ges});}
static void teilB(Figur&F,const char*n,BP P,float sc,float ox=0,float oy=-5.4f,float neig=0){auto T=[=](V p){return ry(rz(p*(1/sc),neig),-P.yaw);};F.teile.push_back({n,[=](V p){Tr t=leibM(T(p),P);t.d*=sc;return t;},T,ox,oy,0});}
