// Wesen: Lynel, rosa Wesen und sein Quaelgeist (020), Kiki (089), Feen (007)
#include "pers3_h.h"
static const float R4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float RL[16][3]={{0},{255,255,255},{164,65,16},{41,156,41},{115,222,189},{41,41,41},{255,156,74},{205,106,41}};
static const float RR[16][3]={{0},{255,255,255},{230,139,180},{115,156,197},{164,205,255},{0,0,0},{255,205,255},{246,164,222}};
enum{L_NIX,L_FELL,L_MAEHNE,L_NASE,L_ZAHN,L_MAUL,L_GRUEN,L_MINT,L_PFOTE,L_KRALLE,L_QUASTE,L_HELL};
static const Stoff SL[]={{5,5,0,0,1,1,0},{2,6,.12f,.80f,.80f,1.05f,0},{4,1,.0f,.9f,.58f,1.04f,0},{5,2,.3f,.8f,.8f,1.1f,.8f},{4,1,.6f,1,.9f,1.05f,.6f},{5,2,.25f,.5f,.8f,1,0},{3,4,0,.18f,.5f,1.08f,0},{4,1,0,.45f,.75f,1.05f,.5f},{7,6,.0f,.85f,.8f,1.05f,0},{4,1,.6f,1,.85f,1.04f,.4f},{2,7,0,.6f,.55f,1.0f,0},{7,6,.35f,1,.85f,1.08f,0}};
static Tr lynelkopf(V p,bool offen){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float sk=ell(p-V{0,-1.0f,.6f},{4.1f,4.2f,4.3f});sk=smin(sk,ell(s-V{2.2f,-2.2f,3.3f},{1.5f,1.4f,1.4f}),.8f);sk=smin(sk,kegel(p,{0,.4f,4.4f},{0,-1.7f,5.5f},1.0f,1.05f),.6f);
  float br=kegel(s,{.6f,.15f,4.9f},{3.2f,1.15f,3.8f},.62f,.5f);sk=smin(sk,br,.35f);u(t,sk,L_FELL);
  float mz=smin(ell(s-V{1.15f,-2.9f,4.9f},{1.55f,1.15f,1.25f}),ell(p-V{0,-3.6f,4.0f},{1.8f,1.0f,1.4f}),.4f);u(t,mz,L_HELL);
  float kf=ell(p-V{0,offen?-5.4f:-4.7f,3.6f},{2.2f,1.0f,1.7f});u(t,kf,L_FELL);
  if(offen)u(t,ell(p-V{0,-4.3f,4.2f},{1.9f,1.15f,1.1f}),L_MAUL);
  u(t,smin(ell(p-V{0,-1.75f,6.3f},{.95f,.55f,.5f}),ell(p-V{0,-2.2f,6.3f},{.35f,.5f,.4f}),.3f),L_NASE);
  float za=kegel(s,{1.75f,-3.5f,5.5f},{1.95f,-5.7f,5.6f},.48f,.08f);za=std::min(za,kegel(s,{1.0f,-5.0f,5.2f},{1.05f,-3.9f,5.5f},.3f,.06f));u(t,za,L_ZAHN);
  // Ohren
  V e=s-V{4.2f,2.3f,1.2f};float oh=kegel(e,{0,0,0},{1.9f,1.7f,-.2f},1.15f,.35f);oh=std::max(oh,-ell(e-V{1.0f,.9f,.9f},{.7f,.8f,.6f}));u(t,oh,L_FELL);
  // Maehne: drei Kraenze dicker Straehnen
  float m=ell(p-V{0,.2f,-1.2f},{5.5f,5.4f,4.9f});m=std::max(m,p.z-1.6f-std::max(0.f,p.y-1.2f)*1.2f);
  for(int k=0;k<3;k++)for(int i=0;i<7;i++){float a=1.5f-i*.49f-(k&1)*.24f;float c=cosf(a),n=sinf(a);if(c<-.05f)continue;float r=k==0?4.0f:k==1?4.4f:4.2f,z=1.9f-k*1.7f;float dr=-.8f-.6f*k;
    Straehne q{{c*r,n*r+.2f,z},{c*(r+1.5f),n*(r+1.4f)+dr*.35f,z-1.3f},{c*(r+2.1f)+.1f,n*(r+1.6f)+dr*1.5f,z-3.1f},1.25f};m=smin(m,str(s,q),.28f);}
  for(int i=0;i<4;i++){float x=i*1.5f;Straehne q{{x,3.0f-.3f*i,-3.6f},{x*1.15f,-.5f,-6.3f+.35f*i},{x*1.2f,-6.0f+.3f*i,-5.6f+.4f*i},1.7f};m=smin(m,str(s,q),.3f);}
  for(int i=0;i<3;i++){Straehne q{{.3f+i*.9f,4.2f-.2f*i,3.0f},{.5f+i*1.3f,3.3f-.3f*i,4.7f-.4f*i},{.4f+i*1.35f,1.6f-.2f*i,4.95f-.45f*i},.8f};m=smin(m,str(s,q),.15f);}
  u(t,m,L_MAEHNE);return t;}
struct LP{float yaw;V fl,fr,hl2,hr2,al,ar;float schw;};
static Tr lynelleib(V p,const LP&P){Tr t{1e9f,0};V o=p,s=p;s.x=fabsf(p.x);float y=p.y;
  float b=ell(o-V{0,5.6f,-4.6f},{3.3f,3.0f,5.8f});b=smin(b,ell(o-V{0,6.0f,-8.0f},{4.4f,3.9f,3.6f}),1.f);b=smin(b,ell(o-V{0,5.6f,-.4f},{3.3f,3.3f,2.8f}),1.f);u(t,b,L_FELL);
  // Menschenrumpf
  float r=ell(o-V{0,10.6f,.4f},{5.1f,3.1f,2.9f});r=smin(r,ell(s-V{1.6f,11.2f,1.9f},{1.8f,1.4f,1.3f}),.5f);r=smin(r,kegel(o,{0,6.0f,.2f},{0,9.4f,.3f},2.9f,3.0f),1.2f);for(int i=0;i<2;i++)r=smin(r,ell(s-V{.8f,8.9f-1.5f*i,2.9f-.1f*i},{.85f,.7f,.6f}),.25f);u(t,r,L_FELL);
  // gruene Riemen mit heller Kante, Spange
  float g=s.x-(o.z>0?1.4f+.52f*(y-7.6f):1.6f+.3f*(y-7.6f));float st=std::max(std::max(r-.32f,fabsf(g)-.62f),6.7f-y);u(t,st,L_GRUEN);u(t,std::max(std::max(r-.42f,fabsf(g+.62f)-.17f),6.7f-y),L_MINT);
  float gu=std::max(smin(r,b,.8f)-.34f,fabsf(y-6.8f+.25f*o.z*(o.z>0))-.6f);gu=std::max(gu,-2.9f-o.z);u(t,gu,L_GRUEN);if(o.z>0)u(t,ell(o-V{0,6.6f,3.5f},{1.15f,.95f,.6f}),L_MINT);
  // Arme
  for(int k=-1;k<=1;k+=2){V a{k*5.2f,P.yaw>3?9.4f:11.4f,0},h=k<0?P.al:P.ar;V e=knick(a,h,3.4f,3.2f,{k*1.f,-.2f,-.5f});u(t,smin(ell(o-a,{2.35f,2.2f,2.3f}),smin(kegel(o,a,e,1.95f,1.55f),kegel(o,e,h,1.85f,1.3f),.4f),.5f),L_FELL);V d=norm(h-e);u(t,kegel(o,h-d*1.4f,h-d*.4f,1.68f,1.6f),L_GRUEN);u(t,std::max(kegel(o,h-d*1.4f,h-d*.4f,1.85f,1.76f),fabsf(dot(o-h,d)+.9f)-.2f),L_MINT);
    V hc=h+d*.9f;float f=ell(o-hc,{1.65f,1.6f,1.65f});V q=norm(cross(d,V{0,0,1}));for(int i=-1;i<=1;i++)f=smin(f,ell(o-hc-d*.7f-V{0,0,.6f}-q*(i*.75f),{.5f,.5f,.6f}),.12f);u(t,f,L_PFOTE);}
  // Beine und Pranken
  for(int i=0;i<4;i++){V f=i==0?P.fl:i==1?P.fr:i==2?P.hl2:P.hr2;float k=(i&1)?1:-1;bool hin=i>1;V hu{k*2.3f,5.0f,hin?-8.4f:-.2f};V kn=f+V{0,1.5f,-.5f};V m=knick(hu,kn,2.3f,2.1f,{k*.4f,0,hin?1.f:-.3f});float be=smin(kegel(o,hu,m,hin?2.7f:2.1f,1.65f),kegel(o,m,kn,1.45f,1.15f),.5f);u(t,be,L_FELL);
    float pf=ell(o-f-V{0,.95f,.4f},{1.65f,1.1f,1.9f});for(int j=-1;j<=1;j++)pf=smin(pf,ell(o-f-V{j*.95f,.7f,1.75f},{.6f,.65f,.8f}),.15f);u(t,std::max(pf,f.y-o.y),L_PFOTE);for(int j=-1;j<=1;j++)u(t,kegel(o,f+V{j*.95f,.65f,2.3f},f+V{j*.98f,.2f,3.0f},.3f,.08f),L_KRALLE);}
  // Schwanz
  V a{0,7.2f,-11.0f},m{P.schw*1.4f,8.6f,-13.4f},e{P.schw*2.2f,10.4f,-13.4f};if(P.yaw>3){m={P.schw*2.4f,5.8f,-12.6f};e={P.schw*4.6f,3.2f,-12.4f};}u(t,smin(kegel(o,a,m,.75f,.6f),kegel(o,m,e,.6f,.55f),.4f),L_FELL);V d=norm(e-m);u(t,smin(kegel(o,e,e+d*1.2f,.7f,1.1f),kegel(o,e+d*1.2f,e+d*3.0f,1.1f,.12f),.3f)+.07f*sinf((o.x+o.z)*5),L_QUASTE);
  return t;}
// ---- rosa Wesen ----
enum{B_NIX,B_HAUT,B_SCHUH,B_SOHLE,B_ARM};
static const Stoff SB[]={{5,5,0,0,1,1,0},{2,6,.0f,.50f,.80f,1.04f,1},{4,1,.25f,1,.8f,1.04f,.6f},{3,4,.2f,.9f,.8f,1.05f,0},{2,7,.1f,1,.88f,1.05f,.3f}};
static Tr rosa(V p,float br){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=ell(p-V{0,7.4f,0},{6.55f,5.75f,6.2f});k=smin(k,ell(p-V{0,5.6f,0},{6.3f,4.0f,6.0f}),1.5f);u(t,k,B_HAUT);
  u(t,ell(s-V{5.9f,5.6f,2.0f},{1.2f,1.5f,1.4f}),B_ARM);
  for(int g=-1;g<=1;g+=2){V f=p-V{g*br,.9f,1.6f};float b=ell(f,{1.95f,1.15f,2.5f});b=std::max(b,-.75f-f.y);u(t,b,B_SCHUH);u(t,std::max(b-.16f,f.y+.35f),B_SOHLE);}return t;}
// ---- Quaelgeist ----
enum{Q_NIX,Q_HAUT,Q_HORN,Q_OHR,Q_MAUL};
static const Stoff SQ[]={{5,5,0,0,1,1,0},{2,6,.12f,.66f,.78f,1.05f,.35f},{4,1,.05f,1,.75f,1.05f,.8f},{2,7,.0f,.5f,.7f,1,0},{5,2,.2f,.5f,.8f,1,0}};
static Tr quaelkopf(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=ell(p-V{0,-.2f,0},{5.5f,5.0f,5.0f});k=smin(k,ell(p-V{0,-2.7f,1.3f},{4.6f,2.6f,3.9f}),1.2f);k=smin(k,kegel(p,{0,-.4f,4.7f},{0,-1.3f,6.7f},.75f,.45f),.7f);k=smin(k,kegel(s,{.8f,1.3f,4.6f},{3.7f,2.7f,3.6f},.7f,.45f),.4f);
  V e=s-V{4.8f,.6f,-.6f};float o1=smin(kegel(e,{0,0,0},{2.3f,2.6f,-.6f},1.6f,1.35f),kegel(e,{2.3f,2.6f,-.6f},{3.0f,5.4f,-1.f},1.35f,.15f),.5f);float o2=ell(e-V{1.8f,2.2f,.7f},{.95f,2.2f,.9f});o1=std::max(o1,-o2);k=smin(k,o1,.5f);u(t,k,Q_HAUT);if(o2<.12f&&k<.2f&&t.m==Q_HAUT)t.m=Q_OHR;
  V h=s-V{2.6f,4.1f,1.5f};u(t,smin(kegel(h,{0,-.3f,0},{.9f,1.7f,.3f},1.05f,.7f),kegel(h,{.9f,1.7f,.3f},{.4f,3.5f,.6f},.7f,.08f),.4f),Q_HORN);return t;}
// ---- Kiki ----
enum{K_NIX,K_FELL,K_GES,K_OHR,K_BAUCH,K_HAND,K_PO,K_HELL};
static const Stoff SK[]={{5,5,0,0,1,1,0},{7,6,0,.20f,.50f,1.05f,0},{3,4,.65f,1,.9f,1.1f,0},{3,4,.1f,.6f,.75f,1.0f,0},{3,4,.7f,1,.9f,1.1f,0},{3,4,.3f,.95f,.75f,1.06f,0},{2,4,0,.35f,.8f,1.1f,.6f},{7,6,.3f,.8f,.75f,1.1f,0}};
static float fell(V p){return 0*p.x;}
static Tr kikikopf(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=ell(p-V{0,.2f,-.4f},{5.0f,4.9f,4.8f})+fell(p);for(int i=0;i<3;i++){Straehne q{{.1f+.5f*i,4.2f,1.0f-i*.8f},{.4f+.9f*i,5.4f,.6f-i},{.2f+1.6f*i,6.5f-.5f*i,.3f-1.4f*i},.8f};k=smin(k,str(p-V{0,-.4f,0},q),.3f);}k=smin(k,kegel(s,{4.2f,-1.6f,1.8f},{4.9f,-3.6f,1.4f},1.0f,.15f),.6f);u(t,k,K_FELL);
  float g=smin(ell(s-V{1.75f,-.5f,2.6f},{2.15f,2.2f,2.35f}),ell(p-V{0,-2.9f,2.6f},{3.3f,2.35f,2.7f}),.5f);g=smin(g,ell(p-V{0,-1.6f,5.0f},{.62f,.4f,.4f}),.4f);u(t,g,K_GES);
  V e=s-V{5.2f,-.6f,-.3f};float o=ell(e,{1.9f,2.05f,.95f});float in=ell(e-V{.15f,0,.9f},{1.15f,1.3f,.7f});o=std::max(o,-in);u(t,o,K_HAND);if(in<.1f&&o<.2f&&t.m==K_HAND)t.m=K_OHR;return t;}
struct KiP{float yaw;V hue,hal,hl,hr,fl,fr,s1,s2,s3;};
static Tr kikileib(V p,const KiP&P){Tr t{1e9f,0};V o=p;V ax=norm(P.hal-P.hue);float L=len(P.hal-P.hue);
  float r=smin(ell(o-P.hue,{2.6f,2.45f,2.5f}),kegel(o,P.hue,P.hal,2.35f,2.0f),.8f)+fell(o);u(t,r,K_FELL);V vo=norm(cross(V{1,0,0},ax));float bx=dot(o-(P.hue+P.hal)*.5f,ax),bz=dot(o-P.hue,vo);if(bz>0)u(t,std::max(r-.12f,sqrtf(o.x*o.x/2.7f+bx*bx/(L*L*.36f+1.4f))-1.f),K_BAUCH);
  if(bz<0)u(t,ell(o-P.hue-vo*-2.0f-ax*-.9f,{1.7f,1.25f,1.1f}),K_PO);
  for(int k=-1;k<=1;k+=2){V a=P.hal+V{k*1.9f,-.3f,0},h=k<0?P.hl:P.hr;V e=knick(a,h,2.7f,2.6f,{k*1.f,.1f,-.6f});u(t,smin(kegel(o,a,e,1.15f,1.0f),kegel(o,e,h,1.0f,.9f),.3f)+fell(o),K_FELL);V d=norm(h-e);float f=ell(o-h-d*.6f,{.95f,.95f,.95f});for(int i=-1;i<=1;i++)f=smin(f,kegel(o,h+d*.8f+V{i*.45f,0,.1f},h+d*1.6f+V{i*.6f,0,.35f},.36f,.26f),.1f);u(t,f,K_HAND);
    V fu=k<0?P.fl:P.fr,hu=P.hue+V{k*1.5f,-.6f,0},kn=fu+V{0,1.0f,-.3f};V m=knick(hu,kn,1.9f,1.8f,{k*.6f,0,1});u(t,smin(kegel(o,hu,m,1.35f,1.1f),kegel(o,m,kn,1.1f,.85f),.3f)+fell(o),K_FELL);V q=o-fu;float b=ell(q-V{0,.75f,.7f},{1.15f,.85f,1.8f});for(int i=-1;i<=1;i++)b=smin(b,ell(q-V{i*.65f,.6f,2.1f},{.42f,.45f,.6f}),.1f);u(t,std::max(b,-q.y),K_HAND);}
  u(t,smin(smin(kegel(o,P.hue+V{0,0,-1.8f},P.s1,.7f,.62f),kegel(o,P.s1,P.s2,.62f,.58f),.4f),kegel(o,P.s2,P.s3,.58f,.62f),.4f),K_HELL);return t;}
// ---- Fee ----
enum{F_NIX,F_HAUT,F_HAAR,F_KLEID,F_BAND,F_FLUEG,F_STAB,F_SCHUH};
static const Stoff SF[]={{5,5,0,0,1,1,0},{3,4,.75f,1,.95f,1.12f,0},{2,4,0,.30f,.62f,1.10f,.2f},{7,6,.0f,.7f,.75f,1.1f,0},{6,1,.4f,1,.9f,1.05f,0},{6,1,.5f,1,.92f,1.05f,.3f},{6,1,.7f,1,1,1.1f,0},{7,6,.1f,.6f,.7f,1.05f,0}};
static Tr fee(V p,float fl){Tr t{1e9f,0};V k=ry(rz(p-V{-2.0f,3.1f,1.0f},-.12f),.62f);
  float sk=smin(ell(k-V{0,0,0},{2.75f,2.6f,2.6f}),ell(k-V{0,-.9f,.4f},{2.2f,1.8f,2.1f}),.6f);{V e=k;e.x=fabsf(e.x);sk=smin(sk,kegel(e,{2.3f,-.4f,-.1f},{4.1f,.3f,-.6f},.6f,.1f),.3f);}u(t,sk,F_HAUT);
  float h=ell(k-V{0,.35f,-.45f},{3.1f,3.0f,2.95f});h=std::max(h,k.z-.9f-std::max(0.f,k.y-.7f)*2.2f);{Straehne S[]={{{.3f,2.4f,1.7f},{-1.2f,1.7f,2.7f},{-2.5f,-.2f,2.0f},.62f},{{.3f,2.4f,1.7f},{1.3f,1.6f,2.6f},{2.6f,0,1.8f},.62f},{{.2f,2.5f,1.8f},{.2f,1.8f,2.8f},{-.6f,.7f,2.9f},.5f}};for(auto&a:S)h=smin(h,str(k,a),.1f);}
  {Straehne S[]={{{0,5.6f,.0f},{2.2f,4.7f,-.4f},{4.4f,3.0f,-.6f},1.15f},{{.2f,4.0f,-.4f},{2.6f,3.2f,-.6f},{4.6f,1.3f,-.6f},1.15f},{{-1.6f,5.2f,.4f},{.2f,6.1f,-.3f},{2.6f,5.8f,-.9f},.95f}};for(auto&a:S)h=smin(h,str(p,a),.25f);}u(t,h,F_HAAR);
  // Leib schraeg nach rechts unten
  V a{-.7f,.6f,.3f},b{1.2f,-2.2f,.1f};u(t,kegel(p,a,b,1.15f,.95f),F_KLEID);V d=norm(b-a);V q=p-b;float al=dot(q,d);float rr=len(q-d*al);float w=atan2f(dot(q,V{d.y,-d.x,0}),q.z);float ro=std::max((rr-(.95f+.52f*al)-.2f*sinf(w*7)*ss(0,1.5f,al))*.75f,std::max(-al-.2f,al-2.5f-.35f*fabsf(sinf(w*3.5f))));u(t,ro,F_KLEID);u(t,std::max(fabsf(dot(p-b,d)+.1f)-.32f,rr-1.2f),F_BAND);
  // Beine
  V c=b+d*1.6f;u(t,smin(kegel(p,c+V{-.3f,0,.4f},{1.9f,-5.2f,.9f},.72f,.52f),kegel(p,{1.9f,-5.2f,.9f},{3.0f,-6.6f,.4f},.52f,.4f),.2f),F_HAUT);u(t,smin(kegel(p,c+V{.4f,.1f,-.3f},{3.7f,-4.2f,-.3f},.72f,.52f),kegel(p,{3.7f,-4.2f,-.3f},{5.2f,-4.9f,-.6f},.52f,.36f),.2f),F_HAUT);
  u(t,kegel(p,{2.55f,-6.0f,.6f},{3.4f,-7.0f,.3f},.56f,.3f),F_SCHUH);u(t,kegel(p,{4.6f,-4.65f,-.5f},{5.7f,-5.1f,-.7f},.56f,.3f),F_SCHUH);
  // Arme, Zauberstab
  u(t,smin(kegel(p,{-1.5f,.3f,1.0f},{-3.1f,-1.2f,1.7f},.58f,.5f),kegel(p,{-3.1f,-1.2f,1.7f},{-5.0f,-1.7f,2.0f},.5f,.5f),.2f),F_HAUT);u(t,smin(kegel(p,{.4f,.6f,.7f},{2.3f,-.3f,1.6f},.58f,.5f),kegel(p,{2.3f,-.3f,1.6f},{4.2f,-1.0f,1.7f},.5f,.45f),.2f),F_HAUT);
  u(t,kegel(p,{-4.7f,-2.4f,2.3f},{-6.3f,.3f,2.4f},.24f,.2f),F_STAB);{V e=p-V{-6.35f,.9f,2.4f};float r=sqrtf(e.x*e.x+e.y*e.y),an=atan2f(e.y,e.x);u(t,std::max((r-(.78f+.36f*cosf(5*(an-1.57f))))*.6f,fabsf(e.z)-.3f),F_STAB);}
  // Fluegel
  for(int i=0;i<2;i++){V e=p-V{1.0f,1.0f,-1.2f-i*.7f};float w1=fl>0?.98f-.42f*i:-.05f-.40f*i+.35f;V o=rz(e,-w1);float lg=i?2.2f:2.9f;float f=ell(o-V{lg+.4f,0,0},{lg,i?1.35f:1.75f,.38f});u(t,smin(f,kegel(o,{0,0,0},{lg*1.7f,.6f,0},.3f,.3f),.4f)*.8f,F_FLUEG);
    if(!i){V o2=rz(e,-(w1-.62f));u(t,ell(o2-V{2.7f,0,-.3f},{2.1f,1.1f,.34f})*.8f,F_FLUEG);}}
  return t;}
int main(int c,char**v){const float Q=-1.05f,H=3.1416f;const char*A=v[1];auto will=[&](const char*n){return c<3||strstr(v[2],n);};
  if(will("lynel")){Figur F;F.pal=RL;F.st=SL;F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){
      if(q.m==L_MAEHNE){float w=.5f+.5f*sinf(atan2f(p.y,p.x)*19+p.z*1.4f);ueber(q,4,1,cl(-.25f+1.2f*k+.75f*(w-.5f),0,1),mixf(.62f,1.04f,k),.8f);}
      if((q.m==L_FELL||q.m==L_PFOTE)&&!ges){float w=sinf(p.x*5+p.y*2.6f)*sinf(p.y*5.2f+p.z*4);ueber(q,2,7,.3f,mixf(.8f,1,k),.22f*ss(.2f,.8f,w));}
      if(ges&&q.m==L_FELL&&p.z>1.5f){float x=p.x,y=p.y;for(int s=-1;s<=1;s+=2){float X=(x-s*2.05f)*s,Y=y+.75f;float ob=.15f+.42f*X,a=ei(X,Y,0,0,1.35f,.95f)*ss(.08f,-.12f,Y-ob);ueber(q,1,1,0,1.02f,a);ueber(q,5,5,0,1,ei(X,Y,-.3f,-.18f,.40f,.52f)*a);ueber(q,5,5,0,1,.95f*ss(.32f,.14f,fabsf(Y-ob-.10f))*ss(1.75f,1.4f,fabsf(X)));ueber(q,5,2,.2f,1,.7f*ss(.24f,.1f,fabsf(Y+.75f-.1f*X))*ss(1.3f,1.f,fabsf(X)));
          ueber(q,2,5,.15f,.95f,.6f*ss(.2f,.08f,fabsf(X-1.3f-.4f*Y))*ss(1.6f,1.2f,fabsf(Y+1.7f)));}
        for(int i=0;i<2;i++)ueber(q,2,5,.1f,.95f,.7f*ss(.2f,.08f,fabsf(fabsf(x)-.35f-.35f*i))*ss(.7f,.3f,fabsf(y-1.0f)));}
      if(ges&&q.m==L_HELL&&p.z>4){float x=fabsf(p.x),y=p.y;ueber(q,5,2,.2f,1,ss(.22f,.1f,x)*(y<-2.4f));for(int i=0;i<3;i++)ueber(q,5,2,.3f,.9f,ei(x,y,1.1f+.45f*(i%2)+.2f*i,-2.6f-.35f*i,.17f,.17f));}};
    auto K=[&](const char*n,float yaw,bool of,float ox){const float z=yaw==0?.98f:yaw>3?.91f:.92f;auto T=[=](V p){return rx(ry(p*(1/z),-yaw),.08f);};F.teile.push_back({n,[=](V p){Tr t=lynelkopf(T(p),of);t.d*=z;return t;},T,ox,yaw>3?1.2f:.35f,1});};
    K("LK0",0,true,0);K("LK1",0,false,0);K("LK2",H,false,0);K("LK3",Q,true,-.75f);K("LK4",Q,false,-.75f);
    auto B=[&](const char*n,LP P,float ox,float oy){const float z=1.0f;auto T=[=](V p){return ry(p*(1/z),-P.yaw);};F.teile.push_back({n,[=](V p){Tr t=lynelleib(T(p),P);t.d*=z;return t;},T,ox,oy,0,24,16});};
    V al{-8.4f,6.4f,2.0f},ar{8.4f,6.4f,2.0f};
    B("LB0",{0,{-5.9f,1.2f,1.0f},{5.9f,0,1.0f},{-3.0f,0,-8.6f},{3.0f,0,-8.6f},al,ar,1},0,-6.1f);
    const float QL=-1.22f;B("LB1",{QL,{-2.2f,.1f,2.6f},{2.2f,.1f,-1.2f},{-2.4f,0,-8.0f},{2.4f,0,-10.4f},{-5.6f,7.6f,3.6f},{5.8f,7.4f,2.6f},0},-3.7f,-6.7f);B("LB2",{QL,{-2.2f,.1f,-.8f},{2.2f,.7f,2.9f},{-2.4f,0,-10.4f},{2.4f,0,-7.6f},{-5.6f,7.0f,2.4f},{5.8f,7.8f,3.6f},.5f},-3.9f,-6.7f);
    B("LB3",{H,{-2.4f,0,1.5f},{2.4f,0,1.5f},{-3.2f,0,-8.6f},{3.2f,1.0f,-7.2f},{-8.2f,5.6f,1.0f},{8.2f,5.6f,1.0f},-1},0,-2.9f);alle(F,A);}
  if(will("rosa")){Figur F;F.pal=RR;F.st=SB;F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(q.m!=B_HAUT)return;ueber(q,1,6,.35f,1.03f,.75f*ei(p.x,p.y,1.9f,10.6f,1.9f,1.35f,.8f)*(p.z>0));ueber(q,1,1,0,1.03f,.95f*ei(p.x,p.y,2.2f,11.0f,.85f,.6f)*(p.z>0));if(p.z<1)return;
      for(int s=-1;s<=1;s+=2){float X=p.x-s*2.05f,Y=p.y-6.6f;ueber(q,5,5,0,1,ss(.36f,.17f,fabsf(Y+.62f*fabsf(X)-.45f))*ss(1.35f,1.1f,fabsf(X)));ueber(q,2,2,0,.98f,.75f*ei(p.x,p.y,s*3.7f,5.0f,1.1f,.7f,.6f));}
      float my=p.y-4.75f;ueber(q,5,2,.25f,.9f,ss(.26f,.11f,fabsf(my-.28f*fabsf(sinf(p.x*2.4f))+.1f))*ss(1.35f,1.1f,fabsf(p.x)));};
    auto K=[&](const char*n,float br,float ox){auto T=[](V p){return ry(p*(1/.95f),.42f);};F.teile.push_back({n,[=](V p){Tr t=rosa(T(p),br);t.d*=.95f;return t;},T,ox,-5.9f,0});};K("RB0",1.3f,-.3f);K("RB1",2.9f,0);alle(F,A);}
  if(will("quael")){Figur F;F.pal=RL;F.st=SQ;F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(q.m!=Q_HAUT||p.z<1)return;float x=p.x,y=p.y;
      for(int s=-1;s<=1;s+=2){float X=(x-s*2.3f)*s,Y=y-.35f,ob=.35f+.45f*X,a=ei(X,Y,0,0,1.6f,1.15f)*ss(.08f,-.14f,Y-ob);ueber(q,1,1,0,1.03f,a);ueber(q,5,2,.2f,1,ei(X,Y,-.45f,-.2f,.42f,.55f)*a);ueber(q,5,5,0,1,ss(.32f,.14f,fabsf(Y-ob-.08f))*ss(1.9f,1.6f,fabsf(X)));}
      float my=y+2.75f-.13f*x*x,off=1.15f*ss(3.5f,1.2f,fabsf(x));float m=ss(3.7f,3.4f,fabsf(x))*ss(.1f,-.1f,my)*ss(-off-.12f,-off+.12f,my);ueber(q,5,2,.25f,1,m);float zz=fabsf(asinf(sinf(x*2.9f)))/1.571f;ueber(q,1,1,0,1.02f,m*ss(.12f,-.05f,-my-.62f*zz-.05f));ueber(q,1,1,0,1.02f,m*ss(.1f,-.05f,my+off-.4f*(1-zz)));ueber(q,5,5,0,1,ss(.22f,.1f,fabsf(my))*ss(4.0f,3.7f,fabsf(x)));
      for(int s=-1;s<=1;s+=2)ueber(q,2,5,.2f,1,.8f*ei(x,y,s*.35f,-1.55f,.16f,.14f)*(p.z>5));};
    auto T=[](V p){return ry(p*(1/.99f),.62f);};F.teile.push_back({"QK0",[=](V p){Tr t=quaelkopf(T(p));t.d*=.99f;return t;},T,-.7f,-1.2f,1});alle(F,A);
    static Stoff S[H_ANZ];for(auto&x:S)x={7,6,.1f,.9f,.8f,1.05f,0};S[H_WAMS]={3,4,0,.18f,.5f,1.08f,0};S[H_SAUM]={4,1,0,.6f,.8f,1.05f,0};S[H_KRAGEN]=S[H_SAUM];S[H_GURT]={2,7,0,.2f,.5f,1.0f,.3f};S[H_GOLD]={4,1,.1f,.9f,.85f,1.1f,.8f};S[H_HEMD]={4,1,.0f,.7f,.8f,1.05f,0};S[H_SCHUH]={2,6,.1f,.6f,.7f,1.05f,.2f};
    Figur B;B.pal=RL;B.st=S;B.deko=[](Probe&q,V p,V n,int,float k,float){if(q.m==H_WAMS)ueber(q,4,3,.3f,1,.6f*ss(.14f,.05f,fabsf(fabsf(p.x-2.0f)-.55f*(p.y>5.7f)))*(p.y>5.7f)*(p.z>0)*ss(-.1f,.3f,sinf(p.y*8)));};
    BP P;P.yaw=-.75f;P.hl={-4.8f,6.6f,2.4f};P.hr={5.2f,7.6f,-.6f};P.fl={-1.9f,0,1.6f};P.fr={1.9f,.3f,-1.4f};P.saum=3.0f;teilB(B,"QB0",P,.98f,0,-6.0f);P.hl={-4.0f,5.0f,2.6f};P.hr={4.4f,6.8f,-1.6f};P.fl={-1.2f,0,.2f};P.fr={1.2f,0,.5f};teilB(B,"QB1",P,.98f,0,-6.0f);alle(B,A);}
  if(will("kiki")){Figur F;F.pal=R4;F.st=SK;F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(q.m==K_FELL){float w=sinf(p.x*5+p.y*2+p.z*3)*sinf(p.y*2.6f+p.z*1.5f);ueber(q,7,6,.45f,mixf(.7f,1.05f,k),.35f*ss(.3f,.9f,w));}if(q.m==K_GES&&ges&&p.z>2){float x=p.x,y=p.y;
        for(int s=-1;s<=1;s+=2){float X=(x-s*1.65f)*s,Y=y+.15f,a=ei(X,Y,0,0,1.0f,1.2f);ueber(q,1,1,0,1,a);ueber(q,5,3,.25f,.9f,ei(X,Y,-.12f,-.12f,.62f,.86f)*a);ueber(q,1,1,0,1,ei(x-s*1.65f,Y,-.25f,.28f,.24f,.28f)*a);ueber(q,5,5,0,1,ss(.32f,.14f,fabsf(Y-1.2f*sqrtf(std::max(0.f,1-X*X/1.2f))+.03f))*ss(1.25f,1.0f,fabsf(X))*(Y>0));ueber(q,5,5,0,.9f,.8f*ei(x,y,s*.28f,-1.65f,.15f,.13f));ueber(q,2,4,.45f,1.03f,.5f*ei(x,y,s*2.6f,-2.3f,.7f,.5f,.8f));}
        float my=y+3.15f-.10f*x*x;ueber(q,5,3,.25f,.85f,ss(.26f,.11f,fabsf(my))*ss(2.2f,1.8f,fabsf(x)));float zu=ei(x,my,.3f,-.35f,.85f,.42f)*(my<0);ueber(q,2,5,.1f,.95f,zu);}};
    auto K=[&](const char*n,float yaw,float ox){const float z=.95f;auto T=[=](V p){return rx(ry(p*(1/z),-yaw),.05f);};F.teile.push_back({n,[=](V p){Tr t=kikikopf(T(p));t.d*=z;return t;},T,ox,-.2f,1});};K("KK0",0,0);K("KK1",H,0);K("KK2",-.85f,.2f);
    auto B=[&](const char*n,KiP P,float ox=0,float oy=-5.8f){auto T=[=](V p){return ry(p,-P.yaw);};F.teile.push_back({n,[=](V p){return kikileib(T(p),P);},T,ox,oy,0});};
    B("KB0",{0,{0,4.2f,0},{0,7.6f,.3f},{-5.2f,5.6f,2.0f},{5.2f,8.0f,1.6f},{-2.2f,.8f,-.6f},{2.2f,0,.9f},{2.6f,2.6f,-3.0f},{4.6f,3.0f,-3.6f},{5.6f,5.0f,-3.6f}});
    B("KB1",{H,{0,4.4f,0},{0,7.6f,.3f},{-5.0f,5.6f,1.4f},{5.0f,8.0f,1.2f},{-2.2f,0,-.4f},{2.2f,.8f,.6f},{.4f,2.6f,-3.4f},{.2f,.9f,-3.9f},{1.8f,.5f,-4.2f}});
    B("KB2",{Q,{0,4.3f,-2.2f},{0,6.2f,2.2f},{-2.6f,1.6f,5.0f},{2.6f,1.6f,1.6f},{-1.9f,.3f,-3.4f},{1.9f,0,.2f},{0,4.0f,-5.2f},{0,2.8f,-6.6f},{0,4.6f,-7.6f}},-.6f);
    B("KB3",{Q,{0,4.3f,-2.2f},{0,6.2f,2.2f},{-2.6f,1.6f,2.2f},{2.6f,1.6f,4.6f},{-1.9f,0,-.6f},{1.9f,.3f,-3.2f},{0,4.6f,-5.0f},{0,4.2f,-6.8f},{0,6.2f,-7.2f}},-.6f);alle(F,A);}
  if(will("fee")){Figur F;F.pal=R4;F.st=SF;F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){V o=ry(rz(p-V{-2.0f,3.1f,1.0f},-.12f),.62f);
      if(q.m==F_HAUT&&o.z>.8f&&o.y>-2.4f&&p.y>.2f){for(int s=-1;s<=1;s+=2){float X=(o.x-s*1.12f),Y=o.y+.65f,a=ei(X,Y,0,0,.68f,.98f);ueber(q,1,1,0,1,a*.9f);ueber(q,5,7,cl(.45f-.5f*Y,.05f,.8f),1,ei(X,Y,s*-.05f,-.05f,.5f,.82f)*a);ueber(q,1,1,0,1,ei(X,Y,-.16f,.3f,.2f,.24f));ueber(q,5,5,0,1,ss(.26f,.1f,fabsf(Y-.85f*sqrtf(std::max(0.f,1-X*X/.75f))))*(Y>.1f));ueber(q,2,4,.4f,1.05f,.6f*ei(o.x,o.y,s*1.8f,-1.5f,.5f,.32f,.8f));}ueber(q,2,5,.25f,.9f,ei(o.x,o.y,0,-1.95f,.42f,.18f));}
      if(q.m==F_HAAR){float w=sinf(p.x*2.2f+p.y*5.f+2*sinf(p.x));ueber(q,2,4,.05f+.35f*k*ss(0,1,w),mixf(.62f,1.08f,k),.6f);}
      if(q.m==F_FLUEG){float w=atan2f(p.y-1.0f,p.x-1.0f);ueber(q,6,1,.1f,.95f,.6f*ss(.75f,.97f,fabsf(sinf(w*9))));ueber(q,6,4,.0f,1.0f,.25f*(1-k));}
      if(q.m==F_KLEID)ueber(q,1,6,.3f,1,.7f*ei(p.x,p.y,-.3f,.2f,.3f,.3f));};
    for(int i=0;i<2;i++)F.teile.push_back({i?"FE1":"FE0",[=](V p){V o=rx(p,KAM);return fee(o,i?-1.f:1.f);},[](V p){return rx(p,KAM);},.2f,-.05f,0});alle(F,A);}
}
