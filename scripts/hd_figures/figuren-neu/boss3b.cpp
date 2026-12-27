// Ganons Fledermaus (026, blau/gruen) und Feuerfledermaus (065/069). Bild = ganze Fledermaus 32x16, der Plan nimmt die linke Haelfte.
#include "boss3_form.h"
static const float PG[16][3]={{0},{255,255,255},{74,82,213},{98,189,197},{164,255,222},{41,41,41},{139,213,255},{123,148,255}};
static const float PF[16][3]={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}};
enum{F_NIX,F_HAUT,F_KNOCH,F_PELZ,F_BRUST,F_OHR,F_NASE,F_ZAHN,F_KRALLE,F_AUGE};
static const Stoff SG[]={{5,5,0,0,1,1,0},{2,7,.0f,.30f,.45f,1.0f,0},{2,7,.35f,1,.70f,1.10f,.30f},{2,7,.15f,1,.55f,1.08f,.12f},{7,6,.10f,1,.75f,1.05f,0},{2,3,.1f,.6f,.6f,1.f,0},{7,6,.3f,1,.75f,1.05f,.4f},{1,1,0,0,.8f,1.f,0},{4,1,.3f,1,.8f,1.f,.4f},{1,4,.1f,.1f,1,1,0}};
static const Stoff SF[]={{5,5,0,0,1,1,0},{2,7,.0f,.40f,.90f,1.08f,0},{2,7,.45f,1,1.0f,1.12f,0},{2,7,.25f,1,.98f,1.12f,0},{7,6,.35f,1,1.05f,1.12f,0},{2,7,.1f,.5f,.95f,1.05f,0},{7,6,.4f,1,1,1.1f,0},{1,1,0,0,1,1,0},{6,1,.0f,.5f,1,1.1f,0},{1,1,0,0,1,1,0}};
static const V LN_{-.45f,1.f,.75f};
struct P2{float x,y;};
static float vieleck(P2 p,const P2*v,int n){float d=1e9f,s=1;for(int i=0,j=n-1;i<n;j=i++){float ex=v[j].x-v[i].x,ey=v[j].y-v[i].y,wx=p.x-v[i].x,wy=p.y-v[i].y,t=cl((wx*ex+wy*ey)/(ex*ex+ey*ey),0,1),bx=wx-ex*t,by=wy-ey*t;d=std::min(d,bx*bx+by*by);bool a=p.y>=v[i].y,b=p.y<v[j].y,c=ex*wy>ey*wx;if((a&&b&&c)||(!a&&!b&&!c))s=-s;}return s*sqrtf(d);}
// Fluegel: s Schulter, w Handgelenk, f0 Spitze, f1/f2 Fingerenden, f3 Ansatz am Leib. Koordinaten = Bild, linker Fluegel
struct Fl{P2 s,w,f[4];float bg=.35f,r=.62f;};
static P2 ein(P2 a,P2 b,P2 w,float g){P2 m{(a.x+b.x)*.5f,(a.y+b.y)*.5f};return{mixf(m.x,w.x,g),mixf(m.y,w.y,g)};}
static void fluegel(Tr&t,V p,const Fl&F,float z0){P2 v[16];int n=0;v[n++]=F.s;v[n++]=F.w;v[n++]=F.f[0];
  for(int i=0;i<3;i++){P2 c=ein(F.f[i],F.f[i+1],F.w,F.bg);v[n++]={mixf(F.f[i].x,c.x,.55f)+(c.x-(F.f[i].x+F.f[i+1].x)*.5f)*.25f,mixf(F.f[i].y,c.y,.55f)+(c.y-(F.f[i].y+F.f[i+1].y)*.5f)*.25f};v[n++]=c;v[n++]={mixf(F.f[i+1].x,c.x,.55f)+(c.x-(F.f[i].x+F.f[i+1].x)*.5f)*.25f,mixf(F.f[i+1].y,c.y,.55f)+(c.y-(F.f[i].y+F.f[i+1].y)*.5f)*.25f};v[n++]=F.f[i+1];}
  float d2=vieleck({p.x,p.y},v,n);
  // Haut haengt zwischen den Fingern nach hinten durch
  float nah=1e9f;for(int i=0;i<4;i++)nah=std::min(nah,strich(p.x,p.y,F.w.x,F.w.y,F.f[i].x,F.f[i].y));float zz=z0-.75f*ss(0,1.6f,nah);
  u(t,std::max(d2,(fabsf(p.z-zz)-.22f)*.7f)*.85f,F_HAUT);
  float r=F.r;u(t,kegel(p,{F.s.x,F.s.y,z0+.6f},{F.w.x,F.w.y,z0+.5f},r*1.25f,r),F_KNOCH);
  {V a{F.w.x,F.w.y,z0+.5f},b{F.f[0].x,F.f[0].y,z0},m=(a+b)*.5f;P2 q{F.f[0].x-F.w.x,F.f[0].y-F.w.y};float l=hypotf(q.x,q.y);m=m+V{q.y/l,-q.x/l,0}*(F.w.x>F.f[0].x&&l>4?.55f:0.f)*-1.f*(q.x<0?-1.f:1.f);u(t,kette(p,{a,m,b},{r,r*.8f,.18f},.3f),F_KNOCH);}
  for(int i=1;i<3;i++)u(t,kegel(p,{F.w.x,F.w.y,z0+.35f},{F.f[i].x,F.f[i].y,z0},r*.62f,.14f),F_KNOCH);
  P2 k{F.w.x-(F.s.x-F.w.x)*.16f,F.w.y-1.5f*r/.62f};u(t,kegel(p,{F.w.x,F.w.y,z0+.6f},{k.x,k.y,z0+.9f},.36f,.08f),F_KRALLE);}
// Leib mit Kopf, Ursprung Brustmitte; feuer: Ohren als Flammen, keine Fuesse
static void leib(Tr&t,V p,float g,bool feuer){V q=p*(1/g),s=q;s.x=fabsf(q.x);Tr k{1e9f,0};
  float b=smin(ell(q-V{0,1.6f,0},{2.9f,3.7f,2.5f}),ell(q-V{0,4.0f,0},{1.7f,2.3f,1.5f}),1.0f);b+=.10f*sinf(q.y*4.5f+s.x*3)*ss(.4f,1.6f,q.y);u(k,b,F_PELZ);
  u(k,ell(q-V{0,1.9f,1.35f},{1.75f,2.2f,1.55f})+.08f*sinf(q.y*5.f+s.x*2),F_BRUST);
  float h=ell(q-V{0,-2.3f,1.3f},{2.75f,2.35f,2.4f});h=smin(h,ell(s-V{1.3f,-1.2f,2.4f},{1.2f,.9f,1.2f}),.5f);u(k,h,F_PELZ);
  if(feuer){u(k,kette(s,{{1.4f,-3.9f,.8f},{2.2f,-5.4f,.8f},{4.3f,-5.6f,.7f}},{.85f,.6f,.08f},.4f),F_KNOCH);}
  else{float o=kegel(V{s.x,q.y,(q.z-.7f)*1.8f},{1.9f,-3.7f,0},{2.75f,-6.5f,0},1.15f,.10f)*.6f;u(k,o,F_PELZ);u(k,kegel(V{s.x,q.y,(q.z-1.35f)*1.8f},{1.95f,-3.8f,0},{2.6f,-5.8f,0},.62f,.05f)*.6f,F_OHR);}
  // Schweineruessel, Hauer: Ganons Zuege
  u(k,ell(q-V{0,-1.35f,3.75f},{1.05f,.80f,.75f}),F_NASE);u(k,kegel(s,{.75f,-.35f,3.3f},{.85f,.75f,3.4f},.30f,.06f),F_ZAHN);
  if(!feuer){for(int i=0;i<2;i++)u(k,kegel(s,{1.35f+.7f*i,5.2f-.35f*i,.4f},{1.7f+1.0f*i,6.8f-.5f*i,.7f},.38f,.08f),F_KRALLE);u(k,kegel(s,{.9f,4.4f,.2f},{1.6f,5.4f,.4f},.55f,.42f),F_PELZ);}
  k.d*=g;u(t,k.d,k.m);}
static void deko(Probe&q,V p,V n,int g,float k,float sp){bool fe=g==1;float x=p.x,y=p.y;
  if(q.m==F_KNOCH||(q.m==F_PELZ&&g==0))ueber(q,fe?7:7,6,.75f,1.06f,(q.m==F_PELZ?.5f:.75f)*ss(.72f,.98f,k)); // Lichtkante
  if(q.m==F_PELZ&&p.z>1.6f&&y<-.2f){for(int s=-1;s<=1;s+=2){float X=x*s-1.32f,Y=y+2.55f+.38f*X;if(fe){ueber(q,2,5,.1f,.95f,ei(X,Y,0,0,1.0f,.62f,.1f)*ss(-.45f,-.2f,Y));ueber(q,1,6,.0f,1.1f,ei(X,Y,-.05f,.08f,.45f,.32f,.1f));}
      else{ueber(q,5,5,0,.8f,ei(X,Y,0,0,1.28f,.95f,.12f));ueber(q,1,4,.25f,1.05f,ei(X,Y,0,.08f,.95f,.62f,.1f)*ss(-.5f,-.3f,Y));ueber(q,5,5,0,.6f,ei(X,Y,-.15f,.1f,.26f,.55f,.1f));}}}
  if(q.m==F_NASE)for(int s=-1;s<=1;s+=2)ueber(q,fe?2:5,fe?2:5,0,.9f,ei(x,y,s*.40f,-1.35f,.24f,.34f,.08f));
  if(fe&&q.m==F_BRUST){float r=hypotf(x/1.5f,(y-1.8f)/1.8f);ueber(q,6,1,ss(1.0f,.35f,r),1.1f,ss(1.15f,.7f,r));}
  if(!fe&&q.m==F_BRUST)ueber(q,6,4,.8f,1.05f,.7f*ss(.75f,.98f,k));
  if(q.m==F_HAUT&&!fe){float f=.5f+.5f*sinf(x*.8f+y*3.1f);ueber(q,2,5,.25f,.9f,.25f*f);}
  if(q.m==F_HAUT&&fe){float f=.5f+.5f*sinf(p.x*1.1f+1.4f*sinf(p.y*.9f));ueber(q,7,6,.35f,1.08f,.55f*ss(.55f,.95f,f));}}
struct Bild{const char*n;float cy,g;Fl f;};
int main(int c,char**v){
  auto baue=[&](Figur&F,const Bild&b,int fe){float g=b.g,cy=b.cy;Fl f=b.f;teil(F,b.n,32,16,16,0,fe,MITTE,[=](V p){Tr t{1e9f,0};V a{16-fabsf(p.x),p.y,p.z};fluegel(t,a,f,-1.2f);leib(t,p-V{0,cy,0},g,fe);return t;},[=](V p){return(p-V{0,cy,0})*(1/g);});};
  {Figur F;F.pal=PG;F.st=SG;F.deko=deko;
   Bild B[]={
    {"B0",8.0f,.86f,{{13.4f,6.6f},{8.4f,4.0f},{{.9f,1.6f},{3.2f,10.2f},{8.3f,11.6f},{13.2f,11.0f}}}},
    {"B1",7.7f,.86f,{{13.4f,6.0f},{8.0f,4.1f},{{.9f,7.6f},{4.6f,10.9f},{8.4f,11.2f},{13.2f,10.8f}}}},
    {"B2",6.7f,.86f,{{13.4f,5.4f},{9.6f,5.0f},{{4.9f,14.6f},{7.4f,12.8f},{10.2f,11.8f},{13.2f,10.0f}}}},
    {"B3",8.1f,.70f,{{13.6f,6.4f},{10.4f,5.8f},{{6.9f,12.7f},{9.0f,12.0f},{11.2f,10.8f},{13.6f,10.2f}},.35f,.52f}},
    {"B4",7.3f,.70f,{{13.6f,5.4f},{9.6f,3.9f},{{4.8f,2.0f},{6.2f,8.0f},{9.9f,9.6f},{13.6f,9.2f}},.35f,.52f}}};
   for(auto&b:B)baue(F,b,0);
   // Grosse Fledermaus mit hoch aufgestellten Fluegeln (32x32)
   teil(F,"B5",32,32,16,0,0,MITTE,[](V p){Tr t{1e9f,0};V a{16-fabsf(p.x),p.y,p.z};
     Fl f{{12.8f,18.4f},{8.9f,9.0f},{{1.3f,.9f},{1.0f,15.4f},{3.9f,23.4f},{12.4f,26.2f}},.24f,.95f};fluegel(t,a,f,-1.6f);leib(t,p-V{0,21.2f,0},1.5f,false);
     return t;},[](V p){return(p-V{0,21.2f,0})*(1/1.5f);});
   // Ferne Fledermaus in Schraeglage: zwei Fluegel und ein kleiner Leib, je Bild frei gesetzt
   struct Fern{const char*n;int w;V m;float g;P2 l,lk,lh,r,rk,rh;};
   Fern K[]={{"C0",16,{8.6f,6.0f,0},.40f,{4.6f,1.6f},{6.6f,2.8f},{6.2f,6.0f},{13.2f,10.6f},{11.6f,8.0f},{9.0f,9.4f}},
             {"C1",16,{8.9f,6.4f,0},.42f,{2.5f,7.3f},{5.8f,5.6f},{6.6f,8.0f},{8.6f,13.0f},{10.4f,9.6f},{7.4f,9.6f}},
             {"C2",8,{4.8f,2.4f,0},.24f,{.6f,1.6f},{2.6f,1.2f},{3.2f,2.8f},{5.6f,5.8f},{6.2f,3.8f},{4.6f,4.4f}},
             {"C3",8,{2.7f,4.2f,0},.24f,{1.0f,.9f},{1.6f,2.4f},{1.4f,4.0f},{6.5f,6.5f},{4.7f,5.2f},{3.0f,6.0f}}};
   for(auto&k:K)teil(F,k.n,k.w,k.w,0,0,2,LN_,[=](V p){Tr t{1e9f,0};float g=k.g;auto fl=[&](P2 s,P2 kn,P2 h){P2 v[]={{k.m.x,k.m.y},kn,s,{mixf(s.x,h.x,.5f)+(kn.x-(s.x+h.x)*.5f)*.35f,mixf(s.y,h.y,.5f)+(kn.y-(s.y+h.y)*.5f)*.35f},h};float d=vieleck({p.x,p.y},v,5);u(t,std::max(d,(fabsf(p.z+.5f)-.2f)*.8f)*.85f,F_HAUT);u(t,kette(p,{{k.m.x,k.m.y,-.2f},{kn.x,kn.y,-.1f},{s.x,s.y,-.3f}},{g*1.2f,g*1.0f,.1f},.2f),F_KNOCH);};
        fl(k.l,k.lk,k.lh);fl(k.r,k.rk,k.rh);V q=(p-k.m)*(1/g);V s=q;s.x=fabsf(q.x);u(t,smin(ell(q,{2.6f,2.9f,2.4f}),ell(q-V{0,-2.0f,1.2f},{2.1f,1.9f,1.9f}),.6f)*g,F_PELZ);u(t,kegel(s,{1.2f,-3.0f,1.0f},{2.1f,-5.2f,1.0f},.85f,.15f)*g,F_PELZ);return t;});
   alle(F,v[1]);}
  {Figur F;F.pal=PF;F.st=SF;F.deko=deko;F.kont=2;F.kn=1.25f;
   Bild B[]={
    {"E0",7.6f,.62f,{{13.8f,7.0f},{12.0f,4.2f},{{8.6f,10.2f},{10.2f,10.2f},{11.6f,9.6f},{14.0f,9.8f}},.25f,.5f}},
    {"E1",7.6f,.66f,{{13.8f,7.4f},{10.2f,4.2f},{{6.2f,3.5f},{8.4f,6.6f},{10.8f,8.6f},{14.0f,10.0f}},.12f,.55f}},
    {"E2",7.9f,.78f,{{13.6f,7.0f},{7.4f,3.4f},{{3.0f,.9f},{5.4f,8.6f},{9.2f,10.6f},{13.6f,10.4f}},.32f,.6f}},
    {"E3",7.7f,.74f,{{13.6f,6.8f},{8.8f,6.2f},{{2.3f,9.9f},{5.6f,10.2f},{9.0f,9.8f},{13.6f,10.2f}},.35f,.58f}},
    {"E4",7.7f,.74f,{{13.6f,6.8f},{10.6f,7.0f},{{6.2f,14.4f},{8.0f,12.8f},{10.4f,11.4f},{13.6f,10.2f}},.35f,.58f}}};
   for(auto&b:B)baue(F,b,1);alle(F,v[1]);}}
