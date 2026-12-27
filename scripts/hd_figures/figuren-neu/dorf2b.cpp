// Bogen 028: Ratte (von oben, seitlich, aufgerichtet), Schlange, Fledermaus, Alter Mann
#include "dorf2_h.h"
static const float PR[16][3]={{0},{255,255,255},{222,180,98},{180,41,0},{246,139,74},{41,41,41},{164,164,172},{106,106,115}};
static const float PB[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
enum{N,FELL,BAUCH,ROSA,OHRI,NASE,ZAHN,SCHUPP,RACHEN,ZUNGE,KRALLE,FLUEGEL,FINGER,HAUT,HAAR,ROBE,SAUM,GURT,STAB};
static const Stoff SR[]={{5,5,0,0,1,1,0},{7,6,.0f,.45f,.45f,1.04f,0},{6,1,.0f,.45f,.6f,1.05f,0},{3,4,.35f,1,.7f,1.12f,.3f},{3,4,.1f,.7f,.6f,1.0f,0},{3,5,.3f,.0f,.7f,1.2f,1},{1,2,.25f,.0f,.8f,1.02f,.3f},{7,6,.0f,.60f,.42f,1.08f,.5f},{3,3,0,0,.35f,.9f,0},{3,4,.2f,.8f,.8f,1.2f,.5f},{1,2,.4f,0,.7f,1.02f,.3f}};
static const Stoff SB[]={{5,5,0,0,1,1,0},{7,6,.0f,.55f,.55f,1.12f,0},{6,1,.0f,.65f,.7f,1.05f,0},{3,4,.3f,1,.7f,1.1f,0},{3,4,.1f,.85f,.6f,1.05f,0},{2,5,.4f,.1f,.7f,1.2f,1},{1,1,0,0,.75f,1.02f,.3f},{7,6,0,1,.6f,1,0},{2,5,.6f,.2f,.5f,.9f,0},{2,2,0,0,.7f,1.1f,.3f},{4,1,.3f,.9f,.7f,1.05f,.3f},{7,6,.05f,.95f,.50f,1.08f,0},{7,6,.0f,.35f,.45f,1.0f,0},{3,4,.62f,1,.85f,1.10f,.15f},{6,1,.45f,1,.62f,1.04f,0},{7,6,.0f,.55f,.52f,1.08f,0},{6,1,.0f,.6f,.7f,1.05f,0},{2,2,0,0,.6f,1.08f,0},{3,4,.0f,.5f,.6f,1.05f,0}};
static float kette(V p,const V*a,const float*r,int n,float k=.5f){float d=1e9f;for(int i=0;i+1<n;i++)d=smin(d,kegel(p,a[i],a[i+1],r[i],r[i+1]),k);return d;}
// ---- Ratte: Schnauze nach +z, Kopf auf Ursprung
static void rattenkopf(Tr&t,V p,float sc){p=p*(1/sc);Tr q{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p,{3.1f,2.75f,3.2f});k=smin(k,kegel(p,{0,-.5f,1.2f},{0,-1.1f,5.0f},2.3f,.85f),1.0f);k=smin(k,ell(s-V{1.9f,-1.0f,1.0f},{1.3f,1.2f,1.5f}),.8f);u(q,k,FELL);
  u(q,ell(p-V{0,-.85f,5.75f},{.72f,.62f,.55f}),NASE);
  V e=s-V{2.6f,2.5f,-.7f};e=ry(rz(e,-.5f),.3f);float o=std::max(ell(e,{1.75f,1.95f,.75f}),-ell(e-V{0,-.1f,.75f},{1.25f,1.45f,.7f}));u(q,o,ell(e-V{0,-.1f,.6f},{1.25f,1.45f,.7f})<.12f?OHRI:FELL);
  V z=s-V{.27f,-2.05f,4.7f};u(q,std::max(std::max(fabsf(z.x)-.22f,fabsf(z.y)-.55f),fabsf(z.z)-.12f)-.05f,ZAHN);u(t,q.d*sc,q.m);}
struct RP{float g,sw;};// Schritt, Schwanzschwung
static const V KO{0,3.6f,3.6f};
static Tr ratte(V p,const RP&P){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=smin(ell(p-V{0,3.4f,-2.2f},{3.5f,3.1f,4.0f}),ell(p-V{0,3.3f,1.0f},{2.8f,2.6f,3.0f}),1.2f);k=smin(k,ell(s-V{2.4f,2.4f,-3.0f},{1.7f,2.1f,2.2f}),.6f);u(t,k,FELL);
  rattenkopf(t,p-KO,1.f);
  for(int g=-1;g<=1;g+=2){float v=g*P.g;V a{g*2.2f,1.7f,2.4f},b{g*2.7f,.45f,3.6f+v};u(t,kegel(p,a,b,.95f,.6f),FELL);for(int i=-1;i<=1;i++)u(t,kegel(p,b,b+V{i*.55f,-.05f,1.0f-.2f*abs(i)},.42f,.2f),ROSA);
    V c{g*2.9f,1.4f,-3.0f},d{g*3.4f,.45f,-2.0f-v};u(t,kegel(p,c,d,1.1f,.65f),FELL);for(int i=-1;i<=1;i++)u(t,kegel(p,d,d+V{i*.6f+g*.2f,-.05f,1.35f-.2f*abs(i)},.45f,.22f),ROSA);}
  float w=P.sw;V T[]={{0,2.6f,-5.6f},{w*.8f,2.6f,-7.2f},{w*2.4f,3.6f,-8.0f},{w*4.2f,5.2f,-7.6f}};float r[]={.85f,.68f,.52f,.22f};u(t,kette(p,T,r,4,.3f),ROSA);return t;}
static const V KS{0,8.6f,2.0f};
static Tr sitzratte(V p,float g){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=smin(ell(p-V{0,3.3f,-.6f},{3.5f,3.4f,3.3f}),ell(p-V{0,6.0f,.3f},{2.6f,2.9f,2.5f}),1.3f);k=smin(k,ell(s-V{2.3f,2.0f,.6f},{1.7f,2.0f,2.4f}),.6f);u(t,k,FELL);if(ell(p-V{0,4.5f,2.2f},{2.0f,3.6f,1.8f})<.0f&&t.d<.3f)t.m=BAUCH;
  V h=p-KS;rattenkopf(t,rx(rz(h,g*.10f),.12f+.10f*g),.98f);
  for(int i=-1;i<=1;i+=2){V a{i*2.2f,6.3f,1.2f},b{i*1.5f,4.9f+.7f*g*i,4.0f};u(t,kegel(p,a,b,.95f,.6f),FELL);for(int j=-1;j<=1;j++)u(t,kegel(p,b,b+V{j*.4f,-.7f,.6f},.38f,.18f),ROSA);
    V f{i*2.3f,.5f,2.2f};for(int j=-1;j<=1;j++)u(t,kegel(p,f,f+V{j*.7f,-.1f,2.0f},.6f,.25f),ROSA);}
  V T[]={{0,1.0f,-3.4f},{0,.9f,-5.6f},{.4f,2.0f+g*.4f,-7.2f},{.8f,4.2f+g*.8f,-7.3f}};float r[]={.9f,.72f,.55f,.22f};u(t,kette(p,T,r,4,.3f),ROSA);return t;}
// ---- Schlange
static void schlangenkopf(Tr&t,V p,float maul){V s=p;s.x=fabsf(p.x);float k=ell(p-V{0,.3f,-.3f},{3.7f,2.9f,3.5f});k=smin(k,ell(p-V{0,-.5f,2.6f},{2.6f,1.7f,2.7f}),1.2f);k=smin(k,ell(s-V{2.2f,1.2f,1.4f},{1.2f,.8f,1.5f}),.6f);
  float un=ell(rx(p-V{0,-1.6f,.6f},maul*.6f)-V{0,-.3f,1.2f},{2.2f,.8f,3.0f});float ra=ell(p-V{0,-1.5f-maul*.8f,2.6f},{1.8f,.5f+maul*1.0f,2.6f});
  if(maul>0){k=std::max(k,-ra);u(t,ell(p-V{0,-1.5f-maul*.5f,1.0f},{2.0f,1.2f,2.4f}),RACHEN);}
  u(t,k,SCHUPP);u(t,un,BAUCH);for(int i=0;i<1;i++){V f=s-V{1.15f,-1.3f,4.0f};u(t,kegel(f,{0,.2f,0},{-.1f,-1.5f-.4f*maul,.1f},.42f,.08f),ZAHN);}
  if(maul>0){u(t,kegel(p,{0,-2.0f,3.0f},{0,-2.9f,5.6f},.32f,.26f),ZUNGE);for(int g=-1;g<=1;g+=2)u(t,kegel(p,{0,-2.9f,5.6f},{g*.7f,-3.7f,6.3f},.24f,.08f),ZUNGE);}}
static const V SK{-3.0f,3.6f,1.0f};
struct SP{float w;};
static Tr schlangeS(V p,float w){Tr t{1e9f,0};V h=ry(p-SK,1.05f);
  V A[]={{-1.9f,2.6f,0},{-1.6f,-.6f,0},{-2.2f,-3.6f,.6f},{-.6f,-5.8f,1.2f},{2.2f,-5.6f+w*.5f,.4f},{3.6f,-3.0f+w*1.4f,-.4f},{5.6f,-2.8f+w*.2f,-.4f},{6.8f,-4.6f-w*.6f,0}};float r[]={2.0f,2.1f,2.15f,2.1f,1.8f,1.45f,1.0f,.25f};
  u(t,kette(p,A,r,8,.9f),SCHUPP);schlangenkopf(t,h,.0f);return t;}
static Tr schlangeV(V p,float back){Tr t{1e9f,0};V A[]={{0,4.0f,-1.0f},{0,.6f,-.4f},{0,-2.6f,-.8f},{2.0f,-5.0f,-.6f},{-.6f,-6.0f,1.0f},{-3.2f,-5.0f,-.6f},{-1.0f,-2.6f,-3.2f},{2.6f,-1.5f,-3.6f}};float r[]={2.3f,2.5f,2.3f,1.9f,1.8f,1.5f,1.1f,.25f};
  if(back>0){V B[]={{0,4.0f,1.0f},{0,.6f,.4f},{.3f,-2.4f,.2f},{2.0f,-4.4f,.4f},{0,-6.0f,1.2f},{-2.6f,-5.4f,1.6f},{-1.6f,-4.2f,2.6f},{1.0f,-4.9f,3.3f},{2.9f,-5.9f,3.2f}};float q[]={2.3f,2.6f,2.4f,2.0f,1.9f,1.6f,1.2f,.8f,.22f};u(t,kette(p,B,q,9,.8f),SCHUPP);V h=ry(p-V{0,3.8f,.2f},3.14159f);schlangenkopf(t,h,0);}
  else{u(t,kette(p,A,r,8,.8f),SCHUPP);{Tr q{1e9f,0};schlangenkopf(q,(p-V{0,2.9f,1.0f})*(1/1.35f),1);u(t,q.d*1.35f,q.m);}}
  return t;}
// ---- Fledermaus: art 0 ausgebreitet, 1 halb, 2 angelegt
static Tr fleder(V p,int art){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p,{3.4f,3.1f,3.1f});k=smin(k,ell(p-V{0,-2.6f,-.3f},{2.4f,2.5f,2.2f}),1.f);u(t,k,FELL);if(ell(p-V{0,-3.3f,1.3f},{1.7f,2.0f,1.6f})<0&&t.d<.3f)t.m=BAUCH;
  V e=ry(rz(s-V{2.0f,2.0f,-.3f},.38f*-1),.25f);e.z*=2;float o=smin(kegel(e,{0,0,0},{0,1.6f,0},1.25f,1.25f),kegel(e,{0,1.6f,0},{.1f,4.3f,0},1.25f,.12f),.4f)*.55f;float in=ell(e-V{0,1.7f,1.2f},{.8f,1.9f,.9f});u(t,std::max(o,-in),in<.12f&&-in>o-.05f?OHRI:FELL);
  u(t,ell(p-V{0,-.55f,3.1f},{.62f,.45f,.45f}),NASE);u(t,kegel(s-V{.62f,-1.35f,2.7f},{0,.2f,0},{-.05f,-1.05f,.15f},.26f,.05f),ZAHN);
  // Fluegel: drei Finger, dazwischen gespannte Haut
  V S{2.4f,-.6f,-.8f},W,F[4];if(art==0){W={5.2f,2.6f,-1.2f};F[0]={7.1f,-1.6f,-1.4f};F[1]={5.6f,-3.6f,-1.2f};F[2]={3.9f,-3.9f,-1.0f};F[3]={2.0f,-3.6f,-.9f};}
  else if(art==1){W={5.0f,1.4f,-.2f};F[0]={5.6f,-5.0f,.4f};F[1]={4.4f,-6.1f,.6f};F[2]={3.1f,-5.4f,.4f};F[3]={2.0f,-4.0f,-.2f};}
  else{W={4.7f,.6f,.6f};F[0]={4.3f,-4.6f,1.0f};F[1]={3.2f,-6.6f,1.2f};F[2]={2.3f,-5.6f,1.0f};F[3]={1.7f,-4.0f,.2f};}
  float fi=kegel(s,S,W,.7f,.5f);for(int i=0;i<3;i++)fi=std::min(fi,kegel(s,W,F[i],.40f,.16f));u(t,fi,FINGER);u(t,kegel(s,W,W+V{.3f,1.5f,.2f},.42f,.08f),KRALLE);
  auto drei=[&](V a,V b,V c){V n=norm(cross(b-a,c-a));float d=fabsf(dot(s-a,n))-.13f;V E[3]={a,b,c};float m=-1e9f,sg=dot(cross(b-a,c-a),n);for(int i=0;i<3;i++){V q=E[(i+1)%3]-E[i];V no=norm(cross(q,n));if(sg<0)no=no*-1;float bo=(i==1)?.45f*sinf(3.14159f*cl(dot(s-E[i],q)/dot(q,q),0,1)):0;m=std::max(m,dot(s-E[i],no)+bo);}return std::max(d,m);};
  float ha=drei(W,F[0],F[1]);ha=std::min(ha,drei(W,F[1],F[2]));ha=std::min(ha,drei(W,F[2],F[3]));ha=std::min(ha,drei(W,F[3],S));u(t,ha*.8f,FLUEGEL);
  if(art==0)for(int i=-1;i<=1;i++)u(t,kegel(s,{1.3f,-4.5f,.4f},{1.5f+i*.55f,-6.2f+.2f*abs(i),1.0f},.42f,.12f),KRALLE);else u(t,kegel(s,{.9f,-4.8f,.4f},{1.0f,-5.8f,.9f},.5f,.2f),KRALLE);
  return t;}
// ---- Alter Mann
static Tr greis(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=smin(schaedel(p,1.3f,1.0f),ell(p-V{0,1.4f,-.4f},{5.0f,4.6f,4.9f}),1.0f);k=smin(k,ohrR(s,1.1f,-.1f),.4f);k=smin(k,ell(p-V{0,-.1f,4.1f},{3.0f,.55f,.7f}),.6f);u(t,k,HAUT);
  float ri=.13f*sinf(s.x*2.f+p.y*3.2f+p.z*2.2f);float h=1e9f;for(int i=0;i<5;i++){float z=1.4f-i*1.35f;h=smin(h,kegel(s,{4.6f,.8f,z},{6.0f-.1f*i,-1.4f-.3f*i,z-.5f},1.15f,.9f),.5f);h=smin(h,kegel(s,{5.1f,1.0f,z},{5.9f,2.6f,z-.9f},1.0f,.25f),.4f);}h=smin(h,std::max(ell(p-V{0,-1.8f,-2.6f},{4.9f,3.3f,3.2f}),p.z+1.2f),.6f);u(t,h+ri,HAAR);
  float b=1e9f;for(int i=0;i<3;i++)b=smin(b,kegel(s,{.4f+.9f*i,-3.8f+.1f*i,4.9f-.5f*i},{1.5f+1.1f*i,-5.6f+.2f*i,4.4f-.6f*i},.72f,.2f),.3f);b=smin(b,ell(p-V{0,-5.5f,3.1f},{2.6f,1.6f,1.6f}),.5f);u(t,b+ri*.7f,HAAR);
  u(t,smin(kegel(s,{.9f,.25f,4.9f},{2.4f,.75f,4.5f},.55f,.6f),kegel(s,{2.4f,.75f,4.5f},{3.7f,-.1f,3.7f},.6f,.2f),.3f)+ri*.5f,HAAR);return t;}
static Tr sitz(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=smin(ell(p-V{0,3.8f,-.6f},{4.2f,3.8f,3.2f}),ell(s-V{3.0f,1.2f,1.4f},{3.0f,1.7f,2.6f}),1.2f);k+=.10f*sinf(p.x*2.4f+p.y*.8f);k=std::max(k,-p.y);u(t,k,ROBE);
  for(int g=-1;g<=1;g+=2){V a{g*3.7f,6.2f,0},e{g*5.4f,3.6f,1.4f},h{g*1.6f,2.9f,4.6f};u(t,smin(kegel(p,a,e,1.7f,1.7f),kegel(p,e,h,1.7f,1.5f),.5f)+.08f*sinf(p.y*3+p.x),ROBE);V d=norm(h-e);float al=dot(p-h,d);u(t,std::max(kegel(p,e,h,1.95f,1.75f),fabsf(al+.2f)-.4f),SAUM);u(t,ell(p-h-d*1.0f,{1.05f,1.0f,1.0f}),HAUT);}
  u(t,std::max(k-.25f,fabsf(p.x)-.95f+.0f*p.y),SAUM);if(p.z>0)u(t,std::max(k-.4f,fabsf(p.y-1.9f+.12f*fabsf(p.x))-.45f),GURT);u(t,sqrtf(powf(len(V{p.x,(p.y-6.9f)*1.3f,p.z})-2.6f,2)+powf(p.y-6.9f,2))-.7f,SAUM);
  return t;}
int main(int c,char**v){static const float H=3.14159f;
  {Figur F;F.pal=PR;F.st=SR;
   F.deko=[](Probe&q,V p,V n,int g,float k,float sp){V h=g==1?p-KO:g==2?p-KS:p;
     if(q.m==FELL){fell(q,p,7,6,k,.35f,1.2f);if(h.z>.3f&&g<3){for(int s=-1;s<=1;s+=2){float X=(h.x-s*1.45f)*s,Y=h.y-.75f,a=ei(X,Y,0,0,.95f,.85f)*ss(.05f,-.12f,Y-.35f-.45f*X);ueber(q,1,2,.15f,1.05f,a);ueber(q,3,5,.4f,.9f,ei(X,Y,-.2f,-.1f,.42f,.55f)*a);ueber(q,5,5,0,.9f,ss(.28f,.13f,fabsf(Y-.38f-.45f*X))*ss(1.35f,1.0f,fabsf(X)));}
        if(h.z>2.2f)for(int i=0;i<3;i++)ueber(q,5,7,.2f,.9f,ei(fabsf(h.x),h.z,.62f,3.0f+.55f*i,.12f,.12f)*(h.y<-.2f));}}
     if(q.m==ROSA)ueber(q,3,5,.2f,.75f,.45f*ss(.4f,.9f,sinf(len(p-V{0,2,-4})*5)));if(q.m==BAUCH&&g<3)fell(q,p,6,1,k,.3f);
     if(g>=3){V hh=g==3?ry(p-SK,1.05f):g==4?(p-V{0,2.9f,1.0f})*(1/1.35f):ry(p-V{0,3.8f,.2f},H);bool kopf=len(hh)<4.6f;
       if(q.m==SCHUPP){bool ba=g==3?(n.x<-.25f&&!kopf&&p.x<1.5f):g==4?(fabsf(p.x)<1.35f&&p.z>.4f&&!kopf&&p.y>-4.4f):false;
         float a=sinf(p.x*3.4f+p.y*3.4f),b=sinf(p.x*3.4f-p.y*3.4f);
         if(ba){float w=sinf(p.y*3.6f);misch(q,3,4,cl(.35f+.6f*k,0,1),mixf(.7f,1.12f,k));ueber(q,1,2,.1f,1,.75f*ss(.2f,.7f,w));ueber(q,5,3,.4f,.8f,.8f*ss(-.6f,-.92f,w));}
         else{ueber(q,5,7,.45f,.8f,.42f*ss(.35f,.10f,std::min(fabsf(a),fabsf(b))));ueber(q,6,1,.25f,1,.22f*ss(.5f,.9f,a*b)*k);if(!kopf||g==5){float r=(g==5||g==4)?p.x:0;(void)r;}}
         if(kopf){for(int s=-1;s<=1;s+=2){float X=(hh.x-s*1.75f)*s,Y=hh.y-.75f;if(hh.z>1.f){float a=ei(X,Y,0,0,1.15f,1.0f)*ss(.05f,-.12f,Y-.25f-.5f*X);ueber(q,1,2,.1f,1.05f,a);ueber(q,5,5,0,1,ei(X,Y,-.15f,-.1f,.26f,.75f)*a);ueber(q,5,5,0,.9f,ss(.32f,.14f,fabsf(Y-.3f-.5f*X))*ss(1.6f,1.2f,fabsf(X)));}ueber(q,5,5,0,.9f,ei(hh.x*s,hh.y,.55f,-.1f,.17f,.24f)*(hh.z>4.6f));}
           ueber(q,7,5,.25f,.85f,.6f*ss(.35f,.15f,fabsf(fabsf(hh.x)-.75f-.12f*(2-hh.z)))*(hh.y>1.2f)*(hh.z<1.6f));}}
       if(q.m==BAUCH)misch(q,6,1,cl(.2f+.6f*k,0,1),mixf(.65f,1.02f,k));}};
   auto R=[&](const char*n,RP P,float yaw,float pit,float ox,float oy,float sc){F.teile.push_back(teil(n,[=](V p){return ratte(p,P);},yaw,sc,ox,oy,1,pit));};
   R("R0",{1.1f,-1},0,-.95f,.0f,-.1f,.75f);R("R1",{-1.1f,1},0,-.95f,.0f,-.1f,.75f);R("R2",{1.0f,.5f},-1.2f,0,.3f,-3.4f,.82f);R("R3",{-1.0f,.8f},-1.2f,0,.3f,-3.4f,.82f);
   F.teile.push_back(teil("R4",[](V p){return sitzratte(p,1);},-1.05f,.91f,-.7f,-5.9f,2));F.teile.push_back(teil("R5",[](V p){return sitzratte(p,-1);},-1.05f,.91f,-.7f,-5.9f,2));
   F.teile.push_back(teil("S0",[](V p){return schlangeV(p,0);},0,.92f,0,.1f,4));F.teile.push_back(teil("S1",[](V p){return schlangeV(p,1);},0,.92f,0,.2f,5));
   F.teile.push_back(teil("S2",[](V p){return schlangeS(p,0);},0,.95f,0,.1f,3));F.teile.push_back(teil("S3",[](V p){return schlangeS(p,1);},0,.95f,0,.1f,3));alle(F,v[1]);}
  {Figur F;F.pal=PB;F.st=SB;Miene G;G.h=.85f;G.b=1.0f;G.y=-1.35f;G.lid=.25f;G.neig=-.3f;G.pup=.75f;G.mb=0;G.bd=0;G.by=9;G.falten=1;G.wange=.35f;
   F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){
     if(g==1){if(q.m==FELL){fell(q,p,7,6,k,.45f,1.3f);if(p.z>.6f){ueber(q,6,1,.2f,1,.5f*ei(p.x,p.y,0,1.4f,.7f,1.6f));for(int s=-1;s<=1;s+=2){float X=(p.x-s*1.5f)*s,Y=p.y-.45f,a=ei(X,Y,0,0,1.1f,1.0f)*ss(.05f,-.12f,Y-.3f-.4f*X);ueber(q,1,1,0,1.02f,a);ueber(q,2,5,.35f,1,ei(X,Y,-.2f,-.05f,.5f,.65f)*a);ueber(q,5,5,0,1,ei(X,Y,-.2f,-.05f,.22f,.4f)*a);ueber(q,5,5,0,.9f,ss(.3f,.13f,fabsf(Y-.33f-.4f*X))*ss(1.5f,1.1f,fabsf(X)));}
           ueber(q,5,2,.4f,.8f,ss(.2f,.08f,fabsf(p.y+1.15f-.10f*p.x*p.x))*ss(1.5f,1.1f,fabsf(p.x))*(p.y<0));}}
       if(q.m==BAUCH)fell(q,p,6,1,k,.4f,1.4f);if(q.m==FLUEGEL)ueber(q,7,5,.2f,.8f,.35f*ss(.6f,.95f,sinf(fabsf(p.x)*4+p.y*1.2f)));}
     if(g==2&&q.m==HAUT){antlitz(q,p,mixf(.88f,1.06f,k),G);ueber(q,3,5,.2f,.95f,.35f*ei(p.x,p.y,1.8f,3.6f,.35f,.25f)*(p.z>0));ueber(q,3,5,.2f,.95f,.3f*ei(p.x,p.y,-2.1f,2.9f,.25f,.2f)*(p.z>0));}
     if(g>1&&q.m==HAAR)ueber(q,6,7,.3f,.85f,.55f*ss(.55f,.95f,sinf(fabsf(p.x)*2.f+p.y*3.2f+p.z*2.2f+3.1f)));
     if(q.m==ROBE)ueber(q,7,5,.4f,.8f,.5f*ss(.6f,.95f,sinf(p.x*2.4f+p.y*.8f+3)));if(q.m==SAUM)ueber(q,7,7,0,.9f,.6f*ss(.2f,.1f,fabsf(fabsf(p.x)-.3f))*(fabsf(p.x)<.9f)*(p.y<6)*(p.z>3)*ss(0,.4f,sinf(p.y*5)));};
   F.teile.push_back(teil("F0",[](V p){return fleder(p,0);},0,.98f,0,.3f,1));F.teile.push_back(teil("F1",[](V p){return fleder(p,1);},0,.96f,0,-.4f,1));F.teile.push_back(teil("F2",[](V p){return fleder(p,2);},0,.98f,0,.6f,1));
   F.teile.push_back(teil("AK",greis,0,.92f,0,-.5f,2,.12f));F.teile.push_back(teil("AB",sitz,0,1,0,-4.3f,3));alle(F,v[1]);}
}
