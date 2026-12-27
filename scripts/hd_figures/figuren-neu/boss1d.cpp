// Mothula (056) und Lanmola (049), Relief im Schirmraum
#include "boss1_kern.h"
#include <array>
enum{F_NIX,F_FLUEGEL,F_KANTE,F_HINTER,F_LEIB,F_PELZ,F_AUGE,F_FUEHLER,F_BEIN,F_ADER,F_INNEN};
static const float PM[16][3]={{0},{255,255,255},{74,74,180},{222,90,32},{255,172,65},{41,41,41},{172,172,255},{123,115,238}};
static const Stoff SM[]={{5,5,0,0,1,1,0},{3,4,.0f,.25f,.75f,1.08f,.2f},{5,2,.0f,.25f,.7f,1.f,.4f},{3,4,.35f,1.f,.7f,1.05f,.2f},{2,7,.0f,1.05f,.6f,1.12f,.8f},{7,6,.1f,1.f,.6f,1.05f,.1f},{3,4,.0f,.8f,.7f,1.2f,1},{1,6,.5f,.0f,.75f,1.05f,.3f},{2,7,.0f,.7f,.6f,1.f,.6f},{1,6,.3f,0,.8f,1.f,.2f},{4,1,.0f,.25f,.75f,1.05f,.3f}};
static float seg(float x,float y,float ax,float ay,float bx,float by){float ux=bx-ax,uy=by-ay,h=cl(((x-ax)*ux+(y-ay)*uy)/(ux*ux+uy*uy),0,1);return sqrtf(powf(x-ax-ux*h,2)+powf(y-ay-uy*h,2));}
// glattes Vieleck
typedef std::vector<std::array<float,2>> Poly;
template<int N>static Poly rund(const float(&P)[N][2]){Poly A;for(auto&p:P)A.push_back({p[0],p[1]});for(int k=0;k<2;k++){Poly B;int n=A.size();for(int i=0;i<n;i++){auto a=A[(i+n-1)%n],b=A[i],c=A[(i+1)%n],d=A[(i+2)%n];B.push_back(b);std::array<float,2>m;for(int j=0;j<2;j++)m[j]=(9*(b[j]+c[j])-a[j]-d[j])/16;B.push_back(m);}A=B;}return A;}
static float vieleck(float x,float y,const Poly&P){const int N=P.size();float d=1e9f;bool in=false;for(int i=0,j=N-1;i<N;j=i++){d=std::min(d,seg(x,y,P[j][0],P[j][1],P[i][0],P[i][1]));if((P[i][1]>y)!=(P[j][1]>y)&&x<(P[j][0]-P[i][0])*(y-P[i][1])/(P[j][1]-P[i][1])+P[i][0])in=!in;}return in?-d:d;}
static const float FLa[][2]={{4,-1},{6,4.5f},{11,9.5f},{17,12.8f},{23,13.6f},{28,11.4f},{29.7f,7},{28.8f,2},{27.4f,-3},{25.2f,-8},{21.5f,-11.6f},{16.6f,-13.4f},{15.4f,-9.5f},{12.5f,-6.0f},{8,-3.6f}};
static const float HFa[][2]={{3,-3},{9,-5},{12.4f,-7.8f},{12.2f,-10.6f},{8.4f,-11.6f},{4.5f,-9.6f}};
static const float FLb[][2]={{4,2},{7.4f,6.5f},{10.6f,12.3f},{13.2f,12.2f},{17.4f,7.6f},{19.8f,1},{20.8f,-6},{20.6f,-13.6f},{17.6f,-10.6f},{13.0f,-7.4f},{8.5f,-4.6f}};
static const float FLc[][2]={{4.0f,-13.2f},{4.6f,-3},{4.4f,3},{5.2f,10},{7.0f,14.2f},{9.0f,13.4f},{9.8f,6},{9.6f,-2},{8.4f,-9},{6.8f,-13.4f}};
static const Poly FL0=rund(FLa),HF0=rund(HFa),FL1=rund(FLb),FL2=rund(FLc);
static Tr mothula(V p,int f){if(p.z>12)return{p.z-9.5f,F_LEIB};Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float x=s.x,y=s.y;
  {float a,z,dk;V q=s;
   if(f==0){a=vieleck(x,y,FL0)-1.0f;z=-3+.10f*(x-4)+.5f*sinf(x*.55f+y*.22f);dk=.55f;}
   else if(f==1){a=vieleck(x,y,FL1)-1.0f;z=-3+.34f*(x-4)+.35f*sinf(y*.6f);dk=.6f;}
   else{a=vieleck(x,y,FL2)-.55f;z=-3+.5f*(x-4);dk=.6f;}
   float e=sqrtf(powf(std::max(a,0.f),2)+powf(std::max(fabsf(q.z-z)-dk,0.f),2))+std::min(std::max(a,fabsf(q.z-z)-dk),0.f)-.25f;u(t,e*.72f,F_FLUEGEL);
   // Aussenrand als Wulst
   if(f==0){float w=sqrtf(powf(a+.25f,2)+powf(q.z-z-.3f,2))-.72f;float vo=std::max(6.0f-x,-99.f);u(t,std::max(w,vo)*.7f,F_KANTE);}
  }
  if(f<2){float a=vieleck(x,y,HF0)-.9f;if(f==1)a=vieleck(x*1.05f,y+.2f,HF0)-.9f;float z=-1.6f+.04f*x;u(t,std::max(a,fabsf(s.z-z)-.5f)*.75f-.1f,F_HINTER);}
  // Hinterleib mit Ringen
  float hl=1e9f;for(int i=0;i<5;i++)hl=std::min(hl,ell(p-V{0,-4.6f-i*2.05f,1.6f-.25f*i},{4.3f-.68f*i,1.75f,3.5f-.5f*i}));hl=smin(hl,kegel(p,{0,-12.6f,.6f},{0,-14.4f,.4f},1.0f,.25f),.4f);u(t,hl,F_LEIB);
  // Beine
  for(int i=0;i<2;i++){V a{2.6f,1.0f-i*3.2f,2.6f},m{(f==2?4.0f:6.0f),2.2f-i*3.8f,3.8f},b{(f==2?4.4f:7.4f),-1.4f-i*3.9f,4.2f};u(t,smin(kegel(s,a,m,.62f,.55f),kegel(s,m,b,.55f,.2f),.3f),F_BEIN);}
  // Brust mit Pelzkragen
  u(t,ell(p-V{0,-.8f,2},{3.9f,3.7f,3.9f}),F_LEIB);
  {float d=ell(p-V{0,1.5f,2.6f},{4.5f,2.5f,4.0f});float w=atan2f(p.x,p.z);d+=.38f*sinf(w*13+sinf(y*2.2f)*1.2f)*(y<1.6f?1:.4f);u(t,d*.7f,F_PELZ);}
  // Kopf
  float ko=ell(p-V{0,4.4f,4.2f},{3.7f,2.9f,3.2f});ko=smin(ko,ell(p-V{0,2.7f,6.2f},{1.5f,1.4f,1.3f}),.7f);u(t,ko,F_LEIB);
  u(t,ell(rz(s-V{2.65f,4.1f,5.9f},.35f),{1.85f,1.6f,1.7f}),F_AUGE);
  for(float g:{.5f})u(t,kegel(s,{g,1.9f,7.0f},{.9f,.6f,7.3f},.42f,.12f),F_FUEHLER);
  // gefiederte Fuehler
  float ax=f==2?1.6f:f==1?2.4f:3.6f,bx=f==2?2.2f:f==1?3.8f:6.4f;V a{1.2f,6.6f,4.4f},m{ax,10.2f,4.6f},b{bx,14.6f,4.8f};u(t,smin(kegel(s,a,m,.42f,.36f),kegel(s,m,b,.36f,.22f),.3f),F_FUEHLER);
  for(int i=0;i<4;i++){float h=.12f+.26f*i;V o=m+(b-m)*h;V d=norm(b-m),n{-d.y,d.x,0};float l=(1.9f-.30f*i)*(f==2?.72f:1);for(int g=-1;g<=1;g+=2)u(t,kegel(s,o,o+n*(g*l)+d*(l*.75f),.27f,.16f),F_FUEHLER);}
  return t;}
// ---- Lanmola: w = Blickrichtung (0 = oben) im Uhrzeigersinn negativ
enum{L_NIX,L_PLATTE,L_KERN,L_BAUCH,L_GOLD,L_KIEFER,L_ZAHN,L_AUGE,L_RAND};
static const float PL[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const Stoff SL[]={{5,5,0,0,1,1,0},{2,7,.0f,.8f,.55f,1.05f,.7f},{7,6,.0f,.80f,.55f,1.03f,.7f},{5,2,.2f,.8f,.6f,1.f,.2f},{3,4,.45f,1.f,.7f,1.1f,.35f},{3,4,.0f,.55f,.75f,1.1f,.7f},{4,1,.45f,1.2f,.8f,1.02f,1},{3,4,.2f,.9f,.9f,1.2f,1},{2,7,.0f,.6f,.5f,1.f,.6f}};
static Tr kopfL(V p){Tr t{1e9f,0};p=p*(1/.91f);V s=p;s.x=fabsf(p.x);  // Blick nach oben
  float d=ell(p-V{0,-.6f,0},{6.5f,6.2f,4.6f});u(t,d,L_PLATTE);
  u(t,ell(p-V{0,3.3f,1.6f},{2.7f,3.4f,3.4f}),L_KERN);                            // Schnauzenschild
  u(t,ell(rz(s-V{4.2f,-.4f,2.0f},.30f),{1.9f,4.0f,2.6f}),L_KERN);                 // Wangenplatten
  u(t,ell(p-V{0,-1.0f,3.0f},{2.5f,2.3f,2.4f}),L_KERN);u(t,ell(s-V{2.5f,-4.2f,2.0f},{2.1f,2.0f,2.2f}),L_PLATTE);
  u(t,ell(p-V{0,-4.3f,2.6f},{2.3f,1.5f,2.3f}),L_GOLD);if(0){V q=p-V{0,-3.6f,4.0f};float r=sqrtf(q.x*q.x*.8f+(q.y-1.0f)*(q.y-1.0f));float si=std::max(fabsf(r-1.75f)-.62f,q.y-1.2f);u(t,std::max(si,fabsf(q.z)-1.0f)*.8f-.12f,L_GOLD);} // Nackensichel
  u(t,ell(rz(s-V{2.75f,1.7f,3.9f},.5f),{1.05f,1.5f,.9f}),L_AUGE);u(t,kegel(s,{1.5f,1.3f,4.9f},{3.9f,3.0f,3.9f},.55f,.4f),L_PLATTE);
  for(int i=0;i<3;i++)u(t,kegel(p,{0,5.2f-i*1.5f,4.2f},{0,5.9f-i*1.5f,5.2f},.75f,.15f),L_GOLD);
  float k=smin(kegel(s,{4.1f,3.2f,2.0f},{5.0f,4.9f,2.4f},1.5f,1.25f),kegel(s,{5.0f,4.9f,2.4f},{3.1f,6.7f,2.6f},1.2f,.18f),.6f);u(t,k,L_KIEFER);
  return t;}
static Tr hinterL(V p){Tr t{1e9f,0};p=p*(1/.90f);V s=p;s.x=fabsf(p.x); // Kopf von oben gesehen, Fangzaehne nach unten
  float d=ell(p-V{0,-.4f,-1},{6.5f,6.2f,4.0f});u(t,d,L_PLATTE);u(t,ell(p-V{0,-3.9f,1.2f},{4.9f,2.5f,2.6f}),L_RAND);
  u(t,ell(p-V{0,1.0f,1.0f},{5.0f,5.2f,4.6f}),L_KERN);
  u(t,kegel(p,{0,5.4f,3.4f},{0,-2.6f,4.2f},.55f,.35f),L_PLATTE);
  float k=smin(kegel(s,{5.2f,-1.8f,1.6f},{5.9f,-4.0f,2},1.3f,1.1f),kegel(s,{5.9f,-4.0f,2},{4.3f,-6.9f,2.4f},1.1f,.16f),.6f);u(t,k,L_KIEFER);
  return t;}
static Tr gliedL(V p){Tr t{1e9f,0};V s{fabsf(p.x),fabsf(p.y),p.z};
  u(t,ell(p,{6.9f,6.9f,4.0f}),L_PLATTE);
  u(t,ell(p-V{0,0,1.8f},{4.6f,4.6f,3.4f}),L_KERN);
  V q=s;if(q.y>q.x)std::swap(q.x,q.y);u(t,ell(q-V{5.2f,0,1.8f},{1.75f,2.5f,1.9f}),L_KERN);
  {float r=sqrtf((q.x-4.4f)*(q.x-4.4f)+q.y*q.y);float si=std::max(fabsf(r-1.75f)-.42f,5.0f-q.x);u(t,std::max(si,fabsf(q.z-3.0f)-1.0f)*.8f-.1f,L_GOLD);}
  {V e=q;float a=.7854f;e=rz(q-V{4.0f,4.0f,1.9f},-a);u(t,ell(e,{1.8f,1.5f,1.8f}),L_PLATTE);}
  u(t,ell(p-V{0,0,4.4f},{1.7f,1.7f,1.3f}),L_GOLD);return t;}
// ---- Erdhaufen und Brocken
enum{E_NIX,E_ERDE,E_STEIN};
static const float PE[16][3]={{0},{139,123,74},{74,65,24},{82,74,164},{139,148,230},{41,41,41},{123,115,65},{90,82,49}};
static const Stoff SE[]={{5,5,0,0,1,1,0},{2,7,.0f,.9f,.7f,1.1f,0},{7,6,.0f,1.f,.6f,1.12f,0}};
static float zf(int i,float s){float n=sinf(i*12.9898f+s*78.233f)*43758.547f;return n-floorf(n);}
static float stein(V p,float r,int i){V q=rz(rx(p,zf(i,1)*6),zf(i,2)*6);float d=ell(q,{r*(1.1f+.3f*zf(i,3)),r*(.8f+.2f*zf(i,4)),r});for(int k=0;k<5;k++){V n=norm({zf(i,k*3+5)-.5f,zf(i,k*3+6)-.5f,zf(i,k*3+7)-.5f});d=std::max(d,dot(q,n)-r*.74f);}return d-.12f;}
static Tr erde(V p,int g){Tr t{1e9f,0};
  if(g<3){float R=g==0?6.6f:g==1?5.5f:4.1f;float oy=0;u(t,ell(p-V{0,oy,-1.5f},{R*.92f,R*.92f,3}),E_ERDE);int n=g==0?11:g==1?9:7;for(int i=0;i<n;i++){float w=i*2.39996f+g*.8f,r=R*.80f*sqrtf((i+.4f)/n);u(t,stein(p-V{cosf(w)*r,oy+sinf(w)*r,1.5f+2.2f*(1-r/R)},R*(.33f+.10f*zf(i,g+.5f)),i+g*20)*.8f,i%3?E_STEIN:E_ERDE);}}
  else{static const float A[][3]={{-4.6f,4.3f,1.9f},{-.2f,2.6f,2.2f},{4.6f,3.4f,1.8f},{-3.6f,-1.6f,2.1f},{2.9f,-1.4f,1.7f},{-1.2f,-4.9f,1.6f},{5.0f,-4.9f,1.8f},{-5.6f,-5.2f,1.2f},{1.2f,6.1f,1.0f},{6.2f,.3f,.8f}},B[][3]={{-3.9f,5.6f,1.05f},{-5.4f,3.0f,1.35f},{5.0f,5.0f,1.5f},{1.0f,.9f,1.45f},{-4.7f,-3.6f,1.35f},{1.1f,-4.2f,1.3f}};
    if(g==3)for(int i=0;i<10;i++)u(t,stein(p-V{A[i][0],A[i][1],0},A[i][2],i+70)*.8f,i%3?E_STEIN:E_ERDE);else for(int i=0;i<6;i++)u(t,stein(p-V{B[i][0],B[i][1],0},B[i][2],i+90)*.8f,i%2?E_STEIN:E_ERDE);}
  return t;}
static float ring(float x,float y,float cx,float cy,float r0,float r1){float r=sqrtf((x-cx)*(x-cx)+(y-cy)*(y-cy));return ss(r0-.22f,r0+.22f,r)*ss(r1+.22f,r1-.22f,r);}
int main(int c,char**v){
  {Figur F;F.pal=PM;F.st=SM;licht({0,.85f,1.f});F.deko=[](Probe&q,V p,V n,int g,float k,float sp){float x=fabsf(p.x),y=p.y,L=mixf(.75f,1.05f,k);
     if(q.m==F_FLUEGEL&&g==0){
       float a=vieleck(x,y,FL0);
       // gelber Innenschein, Adern strahlenfoermig
       ueber(q,4,3,.15f,L,.8f*ss(-.6f,-3.5f,a)*ss(.0f,.9f,sinf(x*.45f-.6f)));
       float w=atan2f(y+2,x-3);float ad=fabsf(sinf(w*5.5f));ueber(q,5,3,.35f,.9f,.65f*ss(.16f,.05f,ad*(.35f+.05f*x))*ss(6,9,x)*ss(29,24,x));
       // blauer Saum unten
       float bl=ss(4.2f,3.2f,-a)*ss(2.5f,-.5f,y)*ss(14.5f,17,x);ueber(q,7,6,cl(.2f+.5f*sinf(x*1.2f+y),0,1),L,bl);ueber(q,5,5,0,.9f,.85f*ss(.55f,.25f,fabsf(-a-4.0f))*ss(2.0f,-.5f,y)*ss(14.5f,17,x));
       ueber(q,5,2,.15f,.95f,ss(.25f,-.25f,-a-3.7f*ss(5.5f,14.5f,x)*ss(1.0f,4.5f,y)));for(int i=0;i<6;i++)ueber(q,1,6,.2f,1.f,ei(x,y,13.6f+i*2.7f,12.5f-(i==0?1.2f:i>3?(i-3)*1.6f:0)+(i==1?.35f:i==2?.8f:0)+(i==3?.5f:0),.55f,.5f));
       // Augenflecken
       const float A[][3]={{22.6f,7.2f,4.3f},{21.4f,-1.7f,3.0f},{19.6f,-8.2f,2.7f}};for(auto&e:A){float cx=e[0],cy=e[1],R=e[2];ueber(q,4,1,.1f,L*1.05f,ring(x,y,cx,cy,-9,R));ueber(q,5,5,0,.9f,ring(x,y,cx,cy,-9,R*.80f));ueber(q,1,1,0,1.f,ring(x,y,cx,cy,-9,R*.68f));ueber(q,7,2,cl(.5f-(y-cy)/R,0,1),1.05f,ring(x,y,cx,cy,-9,R*.47f));ueber(q,5,5,0,.8f,ring(x,y,cx,cy,-9,R*.30f));ueber(q,1,1,0,1.1f,ei(x,y,cx-R*.17f,cy+R*.2f,R*.13f+.12f,R*.13f+.12f));}
       // weisses Zackenband
       float zx=x-(12.6f+1.3f*fabsf(fmodf(y+20,3.2f)-1.6f)*1.0f);if(y<7&&y>-5.5f)ueber(q,1,6,.1f,1.f,ss(.62f,.36f,fabsf(zx))*ss(-5.5f,-4.8f,y)*ss(7,6.3f,y));
       ueber(q,5,3,.15f,.8f,.55f*ss(9.5f,5,x)*(y<6));}
     if(q.m==F_FLUEGEL&&g>0){bool unten=g==1;const float a=g==1?vieleck(x,y,FL1):vieleck(x,y,FL2);float xi=g==1?(x-(13.f-.18f*fabsf(y)))/6:(x-6.9f)/2.6f; // aussen helle Unterseite, innen dunkle Oberseite
       float in=ss(.10f,-.10f,xi+(g==1?.55f-.05f*y*0:.15f));ueber(q,4,1,cl(.1f+.12f*k,0,1),L*1.05f,1-in);ueber(q,3,5,.12f+.25f*(g==1)*ss(1,8,y),.9f*L,in);
       ueber(q,1,6,.15f,1.02f,(1-in)*ss(1.2f,.7f,-a));ueber(q,3,4,.2f,.95f,(1-in)*ss(.35f,.0f,xi)*.8f);
       float ad=fabsf(sinf((g==1?.55f*y+.35f*x:.6f*y+.8f*x)));ueber(q,1,4,.25f,1.0f,.8f*(1-in)*ss(.22f,.08f,ad));if(unten&&y>8.5f)ueber(q,5,2,.2f,.9f,ss(8.5f,10.f,y)*in);}
     if(q.m==F_HINTER){ueber(q,3,5,.25f,.95f,.6f*ss(.35f,.12f,fabsf(sinf(atan2f(y+4,x-2)*7))));float a=vieleck(x,y,HF0);ueber(q,5,2,.2f,.9f,.85f*ss(1.1f,.5f,fabsf(a)));}
     if(q.m==F_LEIB&&y<-3){ueber(q,1,6,.45f,1.f,.65f*ss(1.5f-.03f*y*0,.7f,x)*k);}
     if(q.m==F_LEIB&&y>2.5f)ueber(q,6,1,.2f,1.f,.7f*ei(x,y,0,6.2f,.7f,1.3f));
     if(q.m==F_PELZ){float st=sinf(p.x*7+sinf(y*3)*1.4f);ueber(q,1,6,.2f,1,.45f*ss(.3f,.9f,st)*k);}
     if(q.m==F_AUGE){float hx=p.x*2.6f,hy=y*2.6f+1.3f*(int(floorf(p.x*2.6f+50))&1)*.5f;float fx=hx-floorf(hx)-.5f,fy=hy-floorf(hy)-.5f;ueber(q,3,5,.35f,.8f,.55f*ss(.36f,.5f,std::max(fabsf(fx),fabsf(fy))));ueber(q,1,1,0,1.05f,ei(x,y,2.3f,4.9f,.6f,.45f));}};
   const char*N[]={"W0","W1","W2"};for(int i=0;i<3;i++)F.teile.push_back({N[i],[=](V w){return mothula(schirm(w)-V{0,0,0},i);},[](V w){return schirm(w);},0,-.4f,i,i==2?32:64,32});alle(F,v[1]);}
  {Figur F;F.pal=PL;F.st=SL;licht({0,.45f,1.f});F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     if(q.m==L_KIEFER){float y=g==1?p.y:-p.y;ueber(q,4,1,cl((y-4.6f)*.8f,0,1),1.05f,ss(3.9f,5.0f,y));}
     if(q.m==L_PLATTE||q.m==L_KERN){float r=sqrtf(p.x*p.x+p.y*p.y);if(g==2)ueber(q,2,5,.3f,.9f,.45f*ss(.24f,.1f,fabsf(sinf(atan2f(p.y,p.x)*2)))*ss(1.8f,2.4f,r)*ss(5.6f,4.6f,r));if(g==3&&q.m==L_KERN)ueber(q,4,3,.2f,1.f,ei(fabsf(p.x),p.y,2.4f,2.2f,.75f,.75f));if(g==3)ueber(q,2,5,.2f,.9f,.7f*ss(.22f,.08f,fabsf(fabsf(p.y-1.0f+.10f*p.x*p.x)-1.6f))*(q.m==L_KERN));}
     if(q.m==L_AUGE)ueber(q,5,5,0,.8f,ei(fabsf(p.x),p.y,2.55f,1.55f,.35f,1.0f));};
   auto K=[&](std::string n,Tr(*f)(V),float w,int g){F.teile.push_back({n,[=](V q){Tr t=f(rz(schirm(q),-w));t.d*=.92f;return t;},[=](V q){return rz(schirm(q),-w);},0,0,g,16,16});};
   const float W[]={0,.42f,.80f,1.16f,1.5708f};for(int i=0;i<5;i++){K(std::string("LK")+char('0'+i),kopfL,W[i],1);K(std::string("LH")+char('0'+i),hinterL,W[i],3);}K("LG",gliedL,0,2);alle(F,v[1]);}
  {Figur F;F.pal=PE;F.st=SE;licht({0,.8f,1});F.deko=[](Probe&q,V p,V n,int g,float k,float sp){float m=sinf(p.x*3.7f+sinf(p.y*2.9f)*2)*sinf(p.y*4.1f+p.x);ueber(q,2,7,.3f,.9f,.35f*ss(.4f,.9f,m));ueber(q,1,6,.2f,1.1f,.45f*k*ss(.75f,.95f,sinf(p.x*8.3f+p.y*3)*sinf(p.y*7.1f-p.x*2)));};
   for(int i=0;i<5;i++)F.teile.push_back({std::string("E")+char('0'+i),[=](V w){return erde(schirm(w),i);},[](V w){return schirm(w);},0,0,i,16,16});alle(F,v[1]);}}
