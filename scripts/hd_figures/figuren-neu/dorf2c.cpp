// Hexe mit Kessel (Bogen 076), Sahasrahla (052, 076)
#include "dorf2_h.h"
static const float PB[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float PG[16][3]={{0},{255,255,255},{139,82,8},{106,98,189},{148,156,230},{41,41,41},{238,189,24},{180,123,24}};
static const float PS[16][3]={{0},{255,255,255},{205,49,16},{172,90,32},{246,164,106},{41,41,41},{213,197,65},{156,139,24}};
enum{N,HAUT,HAAR,HUT,BAND,SCHN,ROBE,SAUM,STOCK,NAGEL,TOPF,RAND,INNEN,SUD,BLASE,KRAG,STEIN,GOLD,FUSS};
static const Stoff SH[]={{5,5,0,0,1,1,0},{3,4,.55f,1,.80f,1.10f,0},{6,1,.35f,1,.62f,1.04f,0},{5,7,.0f,.22f,.80f,1.05f,.16f},{2,2,0,0,.55f,1.1f,.3f},{4,1,.2f,.8f,.8f,1.1f,1},{5,7,.0f,.20f,.80f,1.05f,.08f},{7,6,.2f,.9f,.7f,1.05f,0},{3,4,.1f,.9f,.6f,1.1f,.2f},{2,1,.0f,.3f,.8f,1.05f,.6f}};
static const Stoff SG[19]={{5,5,0,0,1,1,0},{},{},{},{},{},{},{},{},{},{2,7,.15f,1,.55f,1.12f,1},{7,6,.2f,1,.65f,1.15f,1},{2,5,.6f,.2f,.35f,.8f,0},{3,4,.0f,.7f,.75f,1.1f,.8f},{4,1,.1f,.6f,.8f,1.1f,1}};
static const Stoff SS_[19]={{5,5,0,0,1,1,0},{3,4,.62f,1,.85f,1.10f,.25f},{6,1,.72f,1,.84f,1.03f,0},{},{},{},{7,6,.0f,.55f,.52f,1.06f,0},{1,1,0,0,.62f,1.02f,0},{},{},{},{},{},{},{},{7,6,.3f,1,.65f,1.12f,0},{2,4,.0f,.25f,.8f,1.25f,1},{6,1,.1f,.6f,.7f,1.15f,1},{3,4,0,.3f,.5f,.95f,0}};
static Tr kopfH(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p-V{0,-1.0f,-.1f},{4.5f,4.5f,4.6f});k=smin(k,ell(p-V{0,-3.4f,1.0f},{3.2f,2.5f,3.4f}),1.2f);k=smin(k,kegel(p,{0,-4.6f,2.6f},{0,-5.3f,5.2f},1.5f,.65f),.9f);
  k=smin(k,smin(kegel(p,{0,-1.4f,4.0f},{0,-2.1f,7.0f},.95f,.95f),kegel(p,{0,-2.1f,7.0f},{0,-3.7f,7.6f},.95f,.3f),.5f),.6f);k=smin(k,ell(s-V{2.9f,-2.3f,2.9f},{1.2f,1.0f,1.2f}),.8f);k=smin(k,ohrR(s,2.6f,-.1f),.4f);u(t,k,HAUT);u(t,ell(p-V{.75f,-1.8f,6.8f},{.35f,.35f,.35f}),HAUT);
  float ri=.13f*sinf(p.y*.8f+p.z*3.2f+s.x*2);float h=1e9f;for(int i=0;i<5;i++){float z=.9f-1.35f*i;h=smin(h,kegel(s,{3.9f-.3f*i,-.6f,z},{5.3f-.5f*i,-3.2f,z-.5f-.2f*i},1.3f,1.25f),.4f);h=smin(h,kegel(s,{5.3f-.5f*i,-3.2f,z-.5f-.2f*i},{4.9f-.5f*i,-6.0f-.25f*(i%2),z-.2f-.5f*i},1.25f,.15f),.4f);}u(t,h+ri,HAAR);
  // Hut: breite, leicht gewellte Krempe, geknickte Spitze
  V b=p-V{0,1.7f,-.2f};float r=sqrtf(b.x*b.x+b.z*b.z),wl=.35f*sinf(atan2f(b.x,b.z)*3+.6f)*ss(4,8,r);float kr=std::max(r-7.7f,fabsf(b.y-wl+.05f*r)-.32f)*.8f-.12f;u(t,kr,HUT);
  float ku=smin(kegel(b,{0,.4f,0},{0,3.6f,-.6f},4.6f,2.3f),kegel(b,{0,3.6f,-.6f},{.2f,5.4f,-3.0f},2.0f,1.0f),1.0f);ku=smin(ku,kegel(b,{.2f,5.4f,-3.0f},{.3f,5.0f,-6.0f},1.0f,.15f),.5f)+.10f*sinf(b.y*2.6f+b.z);ku=std::max(ku,-b.y);u(t,ku,HUT);u(t,std::max(ku-.22f,fabsf(b.y-1.05f)-.6f),BAND);
  V q=ry(b,1.05f);u(t,std::max(std::max(std::max(fabsf(q.x)-.8f,fabsf(q.y-1.1f)-.85f),-std::max(fabsf(q.x)-.38f,fabsf(q.y-1.1f)-.42f)),std::max(ku-.45f,-q.z)),SCHN);return t;}
static Tr leibH(V p,float g){Tr t{1e9f,0};float y=p.y; // gebueckt nach vorn (-x), Buckel hinten
  float k=smin(ell(p-V{2.2f,4.6f,-.4f},{4.9f,4.3f,3.8f}),ell(p-V{-2.6f,5.0f,.6f},{4.3f,3.2f,3.2f}),1.5f);float R=6.4f+.35f*sinf(atan2f(p.x,p.z)*8+g);float ro=(sqrtf((p.x-.4f)*(p.x-.4f)+p.z*p.z*1.7f)-mixf(R,3.5f,cl(y/6,0,1)))*.7f;ro=std::max(std::max(ro,y-5.f),.4f-y);k=smin(k,ro,1.0f)+.12f*sinf(p.x*1.6f+y*.9f+g);u(t,k,ROBE);
  u(t,std::max(std::max(k-.16f,y-1.05f-.12f*sinf(p.x*4)),.2f-y),SAUM);
  // Schultertuch mit Zackenrand
  float tu=std::max(k-.32f,5.6f+.45f*fabsf(sinf(p.x*1.5f+g*.4f))-y+.25f*(p.x-2));u(t,tu,ROBE);u(t,std::max(k-.36f,fabsf(5.6f+.45f*fabsf(sinf(p.x*1.5f+g*.4f))-y+.25f*(p.x-2)+.05f)-.24f),SAUM);
  u(t,smin(kegel(p,{-1.5f,6.0f,2.6f},{-5.0f,4.6f,3.6f},1.6f,1.7f),kegel(p,{1.0f,6.4f,1.6f},{-1.5f,6.0f,2.6f},1.6f,1.6f),.5f),ROBE);return t;}
static Tr hand(V p){Tr t{1e9f,0}; // Bild 8x16: Hand oben rechts, Ruehrholz nach links unten
  u(t,kegel(p,{1.3f,5.6f,0},{-1.7f,-4.9f,0},.78f,.85f)+.05f*sinf(p.y*3),STOCK);
  u(t,smin(kegel(p,{2.5f,4.6f,.9f},{1.3f,3.5f,1.1f},1.0f,1.15f),ell(p-V{.9f,3.1f,1.0f},{1.5f,1.35f,1.1f}),.4f),HAUT);
  for(int i=0;i<3;i++){float y=3.9f-.85f*i;u(t,smin(kegel(p,{1.4f,y,1.6f},{-.6f,y-.15f,1.7f},.46f,.42f),kegel(p,{-.6f,y-.15f,1.7f},{-1.1f,y-.5f,.7f},.42f,.36f),.2f),HAUT);u(t,ell(p-V{-1.15f,y-.5f,1.0f},{.32f,.3f,.45f}),NAGEL);}return t;}
static Tr kessel(V p){Tr t{1e9f,0};float r=sqrtf(p.x*p.x+p.z*p.z),y=p.y;
  float au=smin(ell(p-V{0,3.4f,0},{10.7f,5.6f,10.7f}),std::max(r-9.6f,fabsf(y-6.0f)-1.2f),1.2f);float in=std::max(r-8.1f,3.6f-y);float k=std::max(std::max(au,y-7.4f),-in);k=std::max(k,.3f-y);u(t,k,in<.2f?INNEN:TOPF);
  u(t,sqrtf(powf(r-9.0f,2)+powf(y-7.4f,2)*1.3f)-1.05f,RAND);u(t,std::max(std::max(au-.45f,fabsf(y-4.7f)-.5f),r<8?1.f:-1.f),RAND);
  V s=p;s.x=fabsf(p.x);float w=atan2f(s.x,p.z);for(float a:{0.f,.55f,1.1f,1.65f}){V n{10.55f*sinf(a),4.7f,10.55f*cosf(a)};u(t,len(s-n)-.62f,BLASE+0?RAND:RAND);}(void)w;
  u(t,std::max(r-8.3f,fabsf(y-5.6f-.08f*sinf(r*2.2f))-.3f),SUD);for(auto&b:{V{2.2f,5.9f,1.5f},V{4.6f,5.9f,-2.6f},V{0,5.9f,-3.6f}})u(t,ell(s-b,{.95f,.85f,.95f}),BLASE);return t;}
static Tr kopfS(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=smin(schaedel(p,1.35f,.95f),ell(p-V{0,2.2f,-.5f},{4.5f,5.0f,4.6f}),1.2f);k=smin(k,ell(s-V{2.7f,-2.6f,2.9f},{1.25f,1.0f,1.2f}),.8f);k=smin(k,ell(p-V{0,-.05f,4.1f},{3.0f,.5f,.7f}),.6f);
  V e=ry(rz(s-V{4.3f,-1.6f,.3f},-1.02f),.4f);e.z*=1.7f;float o=kegel(e,{0,0,0},{5.2f,.3f,0},1.35f,.2f)*.62f;o=std::max(o,-ell(e-V{1.7f,.05f,1.15f},{2.4f,.7f,.75f}));k=smin(k,o,.4f);u(t,k,HAUT);
  float ri=.13f*sinf(p.x*3.6f+.8f*sinf(p.y*1.3f));float b=1e9f;V E[]={{0,-8.3f,4.6f},{1.2f,-7.9f,4.2f},{2.3f,-7.2f,3.7f},{3.3f,-5.8f,3.0f}};for(int i=0;i<4;i++)b=smin(b,kegel(s,{.0f+.95f*i,-4.9f+.75f*i,3.9f-.55f*i},E[i],1.35f,.15f),.4f);u(t,b+ri,HAAR);
  float sb=smin(kegel(s,{.35f,-3.85f,5.2f},{1.9f,-4.5f,4.9f},.6f,.6f),kegel(s,{1.9f,-4.5f,4.9f},{3.2f,-6.6f,4.2f},.6f,.12f),.3f);u(t,sb+ri*.5f,HAAR);
  u(t,smin(kegel(s,{.9f,.15f,4.8f},{2.5f,.75f,4.4f},.5f,.62f),kegel(s,{2.5f,.75f,4.4f},{4.5f,-.6f,3.6f},.62f,.12f),.3f)+ri*.5f,HAAR);return t;}
static Tr leibS(V p,float g){Tr t{1e9f,0};float y=p.y,w=atan2f(p.x,p.z);V s=p;s.x=fabsf(p.x);
  float rs=sqrtf(p.x*p.x+p.z*p.z*1.4f);float R=mixf(5.0f,2.9f,powf(cl(y/7,0,1),.8f))+.20f*sinf(w*9+g*1.2f)*ss(6,2,y);float ro=std::max(std::max((rs-R)*.74f,y-8.f),.3f-y);float k=smin(ro,ell(p-V{0,7.2f,0},{3.6f,2.2f,2.6f}),.7f);u(t,k,ROBE);u(t,std::max(k-.14f,y-1.0f),KRAG);
  if(p.z>0){float bx=fabsf(p.x);u(t,std::max(k-.22f,bx-1.15f-.10f*(6-y)),SAUM);u(t,std::max(k-.30f,fabsf(bx-1.15f-.10f*(6-y))-.2f),GOLD);}
  u(t,std::max((rs-3.3f)*.75f,fabsf(y-4.7f)-.42f)-.12f,GOLD);u(t,ell(p-V{0,4.7f,3.1f},{1.15f,1.1f,.65f}),STEIN);{V q=p-V{0,4.7f,2.95f};u(t,sqrtf(powf(sqrtf(q.x*q.x+q.y*q.y)-1.25f,2)+q.z*q.z)-.28f,GOLD);}
  // hoher Umhangkragen
  float um=std::max(ell(p-V{0,8.0f,-.2f},{5.2f,1.9f,3.2f}),-(ell(p-V{0,9.6f,.6f},{3.5f,2.0f,3.3f})));u(t,um,KRAG);u(t,kegel(p,{0,7.5f,0},{0,10,.2f},1.6f,1.5f),HAUT);
  for(int i=-1;i<=1;i+=2){V a{i*3.6f,7.6f,0},e{i*5.0f,5.0f,.4f},h{i*4.3f,3.5f+.5f*g*i,2.4f};float ae=smin(kegel(p,a,e,1.6f,1.6f),kegel(p,e,h,1.6f,2.0f),.5f)+.09f*sinf(y*3.1f);V d=norm(h-e);float al=dot(p-h,d);ae=std::max(ae,al-.6f);u(t,ae,ROBE);u(t,std::max(kegel(p,e,h,1.75f,2.15f),fabsf(al-.35f)-.38f),SAUM);u(t,smin(ell(p-h-d*1.3f,{1.05f,1.0f,1.05f}),kegel(p,h+d*1.3f,h+d*2.2f+V{-i*.5f,0,.2f},.5f,.35f),.3f),HAUT);}
  for(int i=-1;i<=1;i+=2)u(t,ell(p-V{i*1.6f,.6f,4.0f},{1.2f,.8f,1.3f}),FUSS);return t;}
int main(int c,char**v){
  {Figur F;F.pal=PB;F.st=SH;Miene M;M.x=1.75f;M.y=-1.35f;M.h=.95f;M.b=1.05f;M.lid=.4f;M.neig=.25f;M.pup=.62f;M.iris=7;M.by=1.15f;M.bn=.35f;M.bd=.34f;M.bf=6;M.bg=1;M.bm=.5f;M.mund=.35f;M.mb=1.5f;M.my=-4.15f;M.zaehne=0;M.falten=.9f;M.wange=.3f;
   F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){if(g==1&&q.m==HAUT)antlitz(q,p,mixf(.85f,1.06f,k),M);if(q.m==HAAR)ueber(q,6,7,.4f,.8f,.6f*ss(.4f,.95f,sinf(p.y*.8f+p.z*3.2f+fabsf(p.x)*2+3.1f)));
     if(q.m==HUT||q.m==ROBE)ueber(q,7,6,.4f,.9f,.45f*ss(.55f,1.f,k)*ss(.3f,.9f,sinf(p.x*1.6f+p.y*(q.m==HUT?2.6f:.9f)+(q.m==HUT?p.z:0))));if(q.m==STOCK)ueber(q,3,5,.4f,.7f,.6f*ss(.6f,.95f,sinf(p.x*6+p.y*1.2f)));};
   F.teile.push_back(teil("HK",kopfH,-1.12f,.88f,.3f,-.9f,1,.0f));F.teile.push_back(teil("H0",[](V p){return leibH(p,0);},0,1,-.3f,-6.2f,0));F.teile.push_back(teil("H1",[](V p){return leibH(p,1.6f);},0,1,-.3f,-6.2f,0));F.teile.push_back(teil("HH",hand,0,.92f,-.1f,.6f,0,0,8,16));alle(F,v[1]);}
  {Figur F;F.pal=PG;F.st=SG;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){float x=fabsf(p.x),w=atan2f(p.x,p.z);
     if(q.m==TOPF&&p.y<4.2f){float m=ss(.2f,.08f,fabsf(p.y-2.4f-.55f*sinf(w*8+1.57f)));ueber(q,6,7,.2f,mixf(.8f,1.1f,k),m*.8f);ueber(q,2,5,.4f,.7f,.5f*ss(1.4f,.6f,p.y));(void)x;}
     if(q.m==SUD){float r=sqrtf(p.x*p.x+p.z*p.z);ueber(q,4,1,.3f,1.05f,.55f*ss(.75f,.98f,sinf(r*2.0f+1.6f*sinf(atan2f(fabsf(p.x),p.z)*2))));}};
   F.teile.push_back(teil("KE",kessel,0,.98f,0,-4.4f,0,0,24,16));LICHTX=0;alle(F,v[1]);LICHTX=-.45f;}
  {Figur F;F.pal=PS;F.st=SS_;Miene M;M.x=1.95f;M.y=-1.5f;M.h=.85f;M.b=1.0f;M.lid=.3f;M.neig=-.25f;M.pup=.8f;M.bd=0;M.by=9;M.mb=0;M.falten=.9f;M.wange=.4f;
   F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){if(g==1&&q.m==HAUT){antlitz(q,p,mixf(.88f,1.06f,k),M);ueber(q,3,5,.2f,.9f,.6f*ss(.16f,.06f,fabsf(p.y-4.0f-.12f*cosf(p.x*1.8f)))*ss(2.4f,1.8f,fabsf(p.x))*(p.z>0));}
     if(q.m==HAAR)ueber(q,6,7,.5f,.9f,.34f*ss(.5f,.98f,sinf(p.x*3.6f+.8f*sinf(p.y*1.3f)+3.14f)));
     if(q.m==SAUM&&p.y<4.f&&fabsf(p.x)<1.6f){float m=0;for(float y:{1.5f,2.9f})m=std::max(m,ss(.18f,.06f,fabsf(fabsf(p.x)+fabsf(p.y-y)-.5f)));ueber(q,2,6,.1f,1,m*.8f);}
     if(q.m==ROBE)ueber(q,7,5,.35f,.75f,.45f*ss(.6f,.98f,sinf(atan2f(p.x,p.z)*9+3.1f))*(p.y<6));};
   F.teile.push_back(teil("SK",kopfS,0,.86f,0,-.2f,1,.03f));F.teile.push_back(teil("S0",[](V p){return leibS(p,0);},0,1,0,-5.2f,2));F.teile.push_back(teil("S1",[](V p){return leibS(p,1);},0,1,0,-5.4f,2));alle(F,v[1]);}
}
