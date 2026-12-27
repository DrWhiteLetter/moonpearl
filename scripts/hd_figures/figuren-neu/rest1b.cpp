// 054: Masterschwert im Sockel (16x24), Feenkoenigin der Lichtwelt (32x48, zwei Fluegelstellungen) und der Schattenwelt (32x48)
#include "rest1.h"
enum{N_,M_GRIFF,M_WICKEL,M_PARIER,M_ROT,M_STAHL,M_SCHATTEN,Q_HAUT,Q_HAAR,Q_KLEID,Q_FLUEG,Q_GOLD,Q_PERLE,Q_STEIN,Q_SAUM,Q_TIARA};
static const float P4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float P5[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.1f,1,.7f,1.05f,.6f},{7,5,.2f,.1f,.7f,1.1f,.2f},{7,6,.05f,.95f,.65f,1.1f,1},{2,1,.0f,.2f,.65f,1.12f,1},{6,1,.35f,1,.85f,1.04f,1},{5,5,0,0,1,1,0},{3,4,.4f,1,.82f,1.04f,.1f},{3,4,.0f,.42f,.6f,1.12f,.4f},{7,6,.0f,.55f,.7f,1.12f,.15f},{6,1,.1f,.95f,.88f,1.05f,.2f},{3,2,.2f,1,.8f,1.05f,1},{4,1,.35f,1,.82f,1.03f,.8f},{7,6,.2f,1,.8f,1.1f,1},{6,1,.35f,1,.85f,1.03f,.1f},{6,1,.6f,1,.9f,1.05f,1}};
static Tr leer(){return{1e9f,0};}
static float glocke(V b,float y0,float y1,float r0,float r1,float falt,float n,float e=1.f){float t=cl((y0-b.y)/(y0-y1),0,1),w=atan2f(b.x,b.z);float r=mixf(r0,r1,powf(t,e))+falt*t*cosf(w*n);return std::max((sqrtf(b.x*b.x+b.z*b.z*1.4f)-r)*.75f,std::max(b.y-y0,y1-b.y));}
static Tr schwert(V b){Tr t=leer();V q=b-V{2,0,0},s=sy(q);
  u(t,ell(q-V{0,8.8f,0},{1.55f,1.35f,1.4f}),M_PARIER);u(t,ell(q-V{0,8.9f,1.1f},{.6f,.55f,.5f}),M_ROT);
  float g=kap(q,{0,8,0},{0,2.6f,0},1.02f);g+=.10f*sinf((q.y+q.x*.5f)*5);u(t,g,M_GRIFF);
  // Parierstange: zwei nach unten geschwungene Fluegel
  float p=smin(kegel(s,{.4f,1.4f,0},{3.3f,1.0f,0},1.35f,1.25f),kegel(s,{3.3f,1.0f,0},{4.7f,-2.6f,0},1.25f,.35f),.7f);p=smin(p,kegel(s,{3.2f,1.4f,0},{5.0f,2.9f,0},.9f,.2f),.5f);u(t,p,M_PARIER);u(t,ell(q-V{0,.7f,.2f},{1.9f,2.0f,1.5f}),M_PARIER);u(t,ell(q-V{0,.7f,1.3f},{1.05f,1.2f,.8f}),M_ROT);
  // Klinge
  float y=q.y;float w=1.45f-.1f*ss(-2,-11,y);float k=std::max((fabsf(q.x)+fabsf(q.z)*1.6f-w)*.6f,std::max(y-.2f,-11.1f-y));u(t,k,M_STAHL);
  // Schatten auf dem Sockel
  u(t,kegel({b.x,b.y,b.z*3},{-7.2f,-5.2f,-4},{.6f,-7.4f,-4},.75f,1.15f),M_SCHATTEN);return t;}
// ---- Feenkoenigin hell
static Tr feeH(V b,int f){Tr t=leer();V s=sy(b);
  // Fluegel: im zweiten Bild schmaler, aber nur ausserhalb von |x|>8 (die inneren Kacheln teilen sich beide Bilder)
  {V c=s-V{2.4f,3.0f,-3.5f};if(f)c.x+=.95f*std::max(0.f,s.x-8.0f);
   auto fl=[&](V e,float r){V d=norm(e);float l=len(e);float u_=dot(c,d),v=-c.x*d.y+c.y*d.x;float x=(u_-l*.52f)/(l*.55f);return ell({x*l*.55f,v,c.z*2.2f},{l*.55f,r*(1+.25f*x),1.0f})*.6f;};
   u(t,fl({10.4f,14.5f,0},4.0f),Q_FLUEG);u(t,fl({11.6f,3.2f,0},3.2f),Q_FLUEG);u(t,fl({8.6f,-6.4f,0},2.3f),Q_FLUEG);}
  // langes Haar hinter dem Leib
  u(t,std::max(smin(ell(b-V{0,15.6f,-1.6f},{6.7f,6.6f,4.6f}),glocke(b-V{0,0,-2.4f},16,-2.5f,5.6f,7.4f,.35f,8,.7f),2),b.z+.8f),Q_HAAR);
  // Rock
  u(t,glocke(b,2.4f,-21.2f,2.9f,9.0f,.45f,11,.75f),Q_KLEID);u(t,glocke(b,-19.9f,-21.8f,8.8f,9.2f,.45f,11)-.25f,Q_SAUM);
  u(t,ell(s-V{2.2f,-21.9f,4.6f},{1.5f,.9f,1.8f}),Q_GOLD);
  float o=smin(ell(b-V{0,6.0f,.6f},{3.7f,3.4f,2.9f}),kegel(b,{0,5,0},{0,1.8f,0},3.1f,2.5f),1);u(t,o,Q_KLEID);u(t,ell(b-V{0,8.3f,1.2f},{2.7f,1.3f,2.3f}),Q_HAUT);u(t,kap(b,{0,11,0},{0,7.5f,0},1.25f),Q_HAUT);
  u(t,ring(b-V{0,2.2f,0},2.8f,.62f),Q_GOLD);u(t,ell(b-V{0,2.2f,3.2f},{.95f,.95f,.6f}),Q_STEIN);
  // Arme, Haende vor der Brust
  u(t,ell(s-V{4.3f,7.4f,.3f},{1.9f,1.8f,1.8f}),Q_SAUM);u(t,smin(kegel(s,{4.7f,6.6f,.5f},{5.9f,2.6f,2.2f},1.2f,1.1f),kegel(s,{5.9f,2.6f,2.2f},{1.2f,4.7f,5.2f},1.1f,.85f),.5f),Q_HAUT);u(t,ell(s-V{.85f,5.3f,5.4f},{.95f,1.35f,.9f}),Q_HAUT);
  {V a{5.9f,2.6f,2.2f},e{1.2f,4.7f,5.2f};V m=a+(e-a)*.72f,d=norm(e-a);V q=s-m;float h=dot(q,d);u(t,std::max(fabsf(h)-.45f,len(q-d*h)-1.25f),Q_GOLD);}
  // Kopf
  V k=b-V{0,15.3f,1.4f},ks=sy(k);float h=smin(ell(k,{5.3f,5.2f,4.7f}),ell(k-V{0,-2.2f,.8f},{3.7f,2.9f,3.5f}),.9f);h=smin(h,kegel(ks,{4.8f,-.8f,-.3f},{7.9f,1.0f,-1.2f},.85f,.12f),.4f);u(t,h,Q_HAUT);
  float ha=ell(k-V{0,.9f,-.5f},{6.0f,5.7f,5.2f});ha=std::max(ha,k.z-1.4f-std::max(0.f,k.y-1.9f)*1.6f);for(int i=0;i<3;i++)ha=smin(ha,smin(kegel(ks,{.3f,5.0f-i*.3f,3.2f},{3.0f+.3f*i,3.3f-i*.2f,4.0f},1.0f,.95f),kegel(ks,{3.0f+.3f*i,3.3f-i*.2f,4.0f},{5.4f,-.8f-i*1.6f,1.8f},.95f,.55f),.4f),.18f);
  ha=smin(ha,smin(kegel(ks,{5.3f,0,1.2f},{6.0f,-6.0f,1.6f},1.3f,1.2f),kegel(ks,{6.0f,-6.0f,1.6f},{5.6f,-11.5f,2.6f},1.2f,.35f),.8f),.4f);u(t,ha,Q_HAAR);
  // Tiara
  u(t,smin(kegel(ks,{0,3.4f,5.1f},{2.6f,4.4f,4.4f},.55f,.5f),kegel(ks,{2.6f,4.4f,4.4f},{5.2f,3.4f,1.8f},.5f,.35f),.2f),Q_TIARA);for(int i=0;i<3;i++)u(t,kegel(ks,{i*1.7f,4.0f+.1f*i,4.9f-.6f*i},{i*2.0f,7.2f-1.2f*i,4.0f-.6f*i},.62f,.12f),Q_TIARA);u(t,ell(k-V{0,3.8f,5.5f},{.85f,1.0f,.6f}),Q_STEIN);
  u(t,len(ks-V{5.1f,-2.8f,1.4f})-.6f,Q_GOLD);return t;}
// ---- Feenkoenigin dunkel: sehr rund
static Tr feeD(V b,int f){Tr t=leer();V s=sy(b);
  if(f==2){u(t,ell(rz(s-V{12.0f,14.4f,2.0f},-.22f),{2.9f,6.6f,.9f})*.7f,Q_FLUEG);return t;}
  {V c=rz(s-V{9.0f,11.0f,-3.0f},-.35f);u(t,ell(c-V{2.6f,2.8f,0},{2.4f,5.2f,.9f})*.7f,Q_FLUEG);u(t,ell(rz(c,-.9f)-V{1.6f,2.4f,0},{1.7f,3.6f,.8f})*.7f,Q_FLUEG);}
  u(t,smin(glocke(b,-3,-20.6f,11.3f,14.3f,.55f,13,.8f),ell(b-V{0,-5.0f,0},{12.9f,7.2f,8.6f}),2),Q_KLEID);
  for(int i=0;i<13;i++){float a=(i-6)*.235f;V c{sinf(a)*14.4f,-20.7f-.3f*cosf(a),cosf(a)*12.2f};u(t,len(b-c)-1.25f,Q_PERLE);}
  u(t,ell(b-V{0,1.5f,.4f},{10.6f,7.0f,7.4f}),Q_KLEID);u(t,ell(b-V{0,6.6f,2.6f},{7.0f,3.0f,5.2f}),Q_HAUT);
  u(t,ell(s-V{9.8f,4.6f,.8f},{4.3f,3.9f,4.2f}),Q_SAUM);u(t,smin(kegel(s,{11.4f,2.6f,1.6f},{12.0f,-3.0f,4.6f},3.0f,2.7f),kegel(s,{12.0f,-3.0f,4.6f},{4.8f,-5.0f,9.6f},2.7f,2.0f),1),Q_HAUT);u(t,ell(s-V{3.0f,-4.9f,10.2f},{2.6f,2.2f,1.9f}),Q_HAUT);for(int i=0;i<3;i++)u(t,kap(s,{2.4f,-4.0f-i*1.0f,11.8f},{.9f,-4.2f-i*1.0f,11.9f},.58f),Q_HAUT);
  {V a{12.0f,-3.0f,4.6f},e{4.8f,-5.0f,9.6f};V m=a+(e-a)*.78f,d=norm(e-a);V q=s-m;float h=dot(q,d);u(t,std::max(fabsf(h)-.75f,len(q-d*h)-2.6f),Q_GOLD);}
  // Kopf
  V k=b-V{0,12.9f,3.4f},ks=sy(k);float h=smin(ell(k,{6.7f,5.6f,5.3f}),ell(ks-V{3.4f,-2.4f,1.6f},{3.9f,3.3f,3.7f}),1);h=smin(h,ell(k-V{0,-4.6f,1.4f},{4.3f,1.9f,3.4f}),.7f);h=smin(h,kegel(ks,{6.3f,-.4f,-.6f},{9.4f,1.2f,-1.4f},.95f,.12f),.4f);u(t,h,Q_HAUT);u(t,ell(k-V{0,-.7f,5.6f},{1.05f,.85f,.8f}),Q_HAUT);
  float ha=ell(k-V{0,1.4f,-1.2f},{7.4f,6.2f,5.6f});ha=std::max(ha,k.z-1.2f-std::max(0.f,k.y-2.4f)*1.7f);for(int i=0;i<3;i++)ha=smin(ha,kegel(ks,{.2f,6.0f-i*.5f,3.0f},{5.0f+.5f*i,3.0f-i*1.1f,3.6f-.7f*i},1.15f,.85f),.2f);
  ha=smin(ha,ell(k-V{0,8.0f,-.6f},{3.2f,2.7f,2.8f}),.5f);u(t,ha,Q_HAAR);
  for(int i=0;i<5;i++)u(t,ell(ks-V{7.6f+.5f*i-(i>2?.5f*(i-2):0),.2f-i*2.6f,.6f+.5f*i},{1.75f-.12f*i,1.7f,1.6f}),i==4?Q_PERLE:Q_HAAR);
  u(t,smin(kegel(ks,{0,4.3f,5.6f},{5.6f,4.6f,2.6f},.62f,.45f),1e9f,.1f),Q_TIARA);for(int i=0;i<3;i++)u(t,kegel(ks,{i*2.0f,4.6f,5.5f-.7f*i},{i*2.3f,7.2f-.9f*i,4.9f-.7f*i},.7f,.12f),Q_TIARA);u(t,ell(k-V{0,4.7f,6.1f},{.95f,1.05f,.6f}),Q_STEIN);
  for(int i=-3;i<=3;i++){float a=i*.32f;u(t,len(b-V{sinf(a)*7.4f,6.4f-2.0f*cosf(a),2.8f+cosf(a)*5.7f})-.8f,Q_PERLE);}return t;}
int main(int c,char**v){
  Figur M;M.pal=P4;M.st=ST;M.frei=M_SCHATTEN;M.deko=[](Probe&q,V b,V n,int g,float k,float sp){float x=b.x-2;if(q.m==M_STAHL){ueber(q,x<0?1:6,x<0?4:7,x<0?.12f:.35f,x<0?1.04f:.95f,.85f*ss(.05f,.25f,fabsf(x)));ueber(q,7,1,.3f,.9f,.8f*ss(.24f,.10f,fabsf(x))*(b.y>-9.5f));}if(q.m==M_GRIFF)ueber(q,7,5,.25f,.8f,.75f*ss(.3f,.8f,-sinf((b.y+x*.5f)*5)));if(q.m==M_ROT)ueber(q,1,1,0,1.05f,ei(x,b.y,-.35f,1.2f,.28f,.32f)*(b.y<3));};
  neu(M,"MS",schwert,0,16,24);alle(M,v[1]);
  Figur Q;Q.pal=P5;Q.st=ST;Q.deko=[](Probe&q,V b,V n,int g,float k,float sp){float x=fabsf(b.x),y=b.y;
    if(q.m==Q_FLUEG){ueber(q,7,6,.45f,1.0f,.55f*ss(.62f,.35f,n.z));V c=sy(b)-(g?V{10.5f,8.5f,0}:V{2.4f,3.0f,0});float w=atan2f(c.y,c.x),r=len({c.x,c.y,0});ueber(q,6,7,.45f,1,.6f*lin(sinf(w*7+r*.12f),.22f)*ss(1.5f,4,r));}
    if(q.m==Q_HAAR){float f=g?sinf(x*2.9f-y*.5f):sinf(x*3.3f+y*.12f);ueber(q,3,5,.3f,.75f,.35f*ss(.4f,.95f,f));ueber(q,4,3,.35f,1.05f,.3f*ss(.6f,1,-f)*k);}
    if(q.m==Q_KLEID&&g&&y>-1.2f&&y<6){ueber(q,6,1,.35f+.65f*k,.8f+.24f*k,ss(-1.2f,-.7f,y));ueber(q,7,6,.3f,.9f,.5f*ss(.5f,.95f,cosf(atan2f(b.x,b.z)*15))*ss(3,0,y));}if(q.m==Q_KLEID&&!g&&y>1.5f&&y<8){float l=sinf(y*2.4f+x*1.2f);ueber(q,6,1,.35f,1.05f,.45f*ss(.6f,.95f,l));}if(q.m==Q_KLEID&&y<(g?-6:1)){float w=atan2f(b.x,b.z*1.18f);ueber(q,7,5,.18f,.82f,.45f*ss(.4f,.95f,-cosf(w*(g?13:11))));if(!g)ueber(q,6,1,.55f,1.05f,.55f*ss(.75f,1,cosf(w*11))*ss(-4,-16,y));}
    if(q.m==Q_HAUT&&!g&&y>11){augen(q,b,2.15f,14.6f,.95f,1.35f,7,3);ueber(q,3,5,.4f,.85f,.8f*lin(y-(16.75f-.10f*(x-2.1f)*(x-2.1f)),.22f)*(x>1.0f&&x<3.4f));ueber(q,2+1,4,.2f,.95f,.55f*lin(y-11.75f-.18f*x*x,.22f)*ss(1.2f,.8f,x));ueber(q,3,4,.55f,1.05f,.35f*ei(x,y,3.3f,12.7f,.9f,.6f,.8f));ueber(q,3,4,.3f,.9f,.5f*ei(x,y,0,13.1f,.35f,.2f,.3f));}
    if(q.m==Q_HAUT&&g&&y>7){augen(q,b,2.7f,13.4f,1.0f,1.15f,7,5);ueber(q,7,6,.4f,1,.7f*lin(y-14.95f+.08f*(x-2.7f)*(x-2.7f),.35f)*(x>1.4f&&x<4.1f));ueber(q,3,5,.4f,.85f,.8f*lin(y-(16.0f-.09f*(x-2.6f)*(x-2.6f)),.24f)*(x>1.2f&&x<4.4f));ueber(q,3,5,.25f,.9f,.9f*lin(y-9.7f-.13f*x*x,.26f)*ss(1.9f,1.5f,x));ueber(q,3,4,.45f,1.05f,.5f*ei(x,y,4.6f,10.9f,1.4f,1.0f,.9f));ueber(q,3,5,.2f,.85f,.6f*lin(y-7.7f-.05f*x*x,.24f)*ss(3.0f,2.0f,x));}
    if(q.m==Q_HAUT&&g&&y<8&&y>3&&b.z>5)ueber(q,3,5,.2f,.85f,.5f*lin(b.x,.2f));};
  for(int f=0;f<2;f++)neu(Q,"Q"+std::to_string(f),[f](V b){return feeH(b,f);},0,32,48,true);
  neu(Q,"D0",[](V b){return feeD(b,0);},1,32,48,true);neu(Q,"D1",[](V b){return feeD(b,2);},1,32,48,true);alle(Q,v[1]);}
