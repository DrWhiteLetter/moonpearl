// Geteilte Boeden, Gelaender, Randsteine und Bodenobjekte der Dungeons (Paket boeden, Kuerzel bo_)
#include "mauer.h"
#include <cstdlib>
static const float TAU=6.2831853f;
// ---- Steinlagen: gewichtete Zellen {x,y,Radius}; k = Abstand zur Fuge (weich verrundet), n = Richtung zur naechsten Fuge
struct Lage{float k,nx,ny,ax,ay;int id;};
static Lage lage(float x,float y,const float K[][3],int n,int P=16,float sy=1,float weich_=.35f,float wurf=1.2f,int s=0){
  x+=wurf*(rau(x/2,y/2,P/2,P/2,s)-.5f);y+=wurf*(rau(x/2,y/2,P/2,P/2,s+1)-.5f);
  float M[256],A[256],B[256];int c=0,b=0;
  for(int i=0;i<n;i++)for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){A[c]=x-K[i][0]-P*j;B[c]=(y-K[i][1]-P*k)*sy;M[c]=A[c]*A[c]+B[c]*B[c]-K[i][2]*K[i][2];if(M[c]<M[b])b=c;c++;}
  float mi=99,W=0,nx=0,ny=0,S=0;for(int i=0;i<c;i++){if(i==b)continue;float dx=A[b]-A[i],dy=B[b]-B[i],L=hypotf(dx,dy),e=(M[i]-M[b])/(2*L);if(e>6)continue;mi=std::min(mi,e);float w=expf(-e/weich_);S+=w;w=expf(-e/.7f);W+=w;nx+=w*dx/L;ny+=w*dy/L;}
  Lage l;l.k=S>0?-weich_*logf(S)+.0f:mi;W=std::max(W,1e-6f);l.nx=nx/W;l.ny=ny/W;l.ax=A[b];l.ay=B[b]/sy;l.id=b/9;return l;}
static float riss(float x,float y,int P,int s,float b=.022f){return ss(b,.004f,fabsf(rau(x*.5f,y*.5f,P/2,P/2,s)-.5f))*ss(.5f,.66f,rau(x/4,y/4,P/4,P/4,s+1));}
static float korn(float x,float y,int P,int s){return .6f*(rau(x*3,y*3,P*3,P*3,s)-.5f)+.4f*(rau(x*1.5f,y*1.5f,P*3/2,P*3/2,s+1)-.5f);}
static float wrap(float a,float P){a=fmodf(a+P*8.5f,P);return a-P/2;}   // -P/2..P/2 um 0
// kleine Narbe: Delle mit Schatten oben, Licht unten
static float narbe(float x,float y,float cx,float cy,float r,int P=16){float a=wrap(x-cx,P),b=wrap(y-cy,P),d=hypotf(a,b*1.15f)/r;return d>1.4f?0:-.34f*ss(1.f,.55f,d)*ss(.7f,-.5f,b/r)+.28f*ss(1.35f,1.f,d)*ss(.6f,.85f,d)*ss(.1f,.8f,b/r);}

// 1 Schildkroetenpanzer (Wuestenpalast): graue Steinbaender um bemooste Felder
static const float K9[][3]={{4.2f,3.6f,4.4f},{12.4f,6.2f,4.9f},{5.6f,11.6f,4.9f},{13.2f,13.6f,3.6f}};
static Pkt b_panzer(float x,float y){
  Lage l=lage(x,y,K9,4,16,1,.45f,1.f,300);float f=fbm(x*.5f,y*.5f,8,8,302)-.5f,g=korn(x,y,16,303);
  float t=.86f+.22f*f+.16f*g+.30f*ss(1.1f,.55f,l.k)*l.ny-.10f*ss(1.2f,1.7f,l.k)*-l.ny;Pkt p=ramp({11,12},t,.97f+.10f*ss(1.1f,.5f,l.k)*l.ny);
  if(l.k>1.45f){Pkt q=ramp({10,11,12},.42f+.55f*f+.20f*g+.12f*(hsh(l.id,3,304)-.5f)-.22f*ss(2.6f,1.6f,l.k)*l.ny,.98f);
    auf(q,ton(12,.98f),.42f*strich(l.k-3.05f,.10f,.22f));auf(q,ton(10,.86f),.25f*strich(l.k-2.72f,.06f,.2f));auf(p,q,ss(1.45f,1.68f,l.k));}
  auf(p,ton(10,.80f),.80f*strich(l.k-1.55f,.05f,.22f));auf(p,ton(10,.78f),.90f*ss(.42f,.12f,l.k));return p;}
// 2 runde Scheiben mit Zwickelsteinen (Schaedelwald)
static Pkt b_scheiben(float x,float y){
  float a=wrap(x-8,16),b=wrap(y-8,16),w=.35f*(rau(x*.75f,y*.75f,12,12,310)-.5f),r=hypotf(a,b),d=7.55f-r+w;
  float f=fbm(x*.5f,y*.5f,8,8,311)-.5f,g=korn(x,y,16,312);float ny=-b/std::max(r,.1f);Pkt p;
  if(d>0){float t=.52f+.30f*f+.10f*g+.40f*ss(1.0f,.45f,d)*ny*ss(.1f,.4f,d);
    t+=.26f*strich(d-1.75f,.10f,.22f)-.22f*strich(d-1.45f,.05f,.2f);t-=.05f*ss(2.f,6.f,d);
    t+=narbe(x,y,5.2f,6.f,.75f)+narbe(x,y,10.6f,9.4f,.6f)+narbe(x,y,7.4f,11.2f,.5f)+narbe(x,y,10.2f,4.8f,.42f);t-=.22f*riss(x,y,16,316);
    p=ramp({10,11,12},t);auf(p,ton(10,.92f),.90f*ss(.34f,.04f,d));}
  else{float c=wrap(x,16),e=wrap(y,16),k=2.05f-fabsf(c)*.72f-fabsf(e)*.72f; // Zwickelstein
    p=ton(10,.95f);float t=.48f+.3f*f+.1f*g-.35f*ss(.7f,.2f,k)*cl(e,-1,1);auf(p,ramp({10,11,12},t),ss(.05f,.28f,std::min(k,-d*1.0f-.12f)));}
  return p;}
// 3 Hoehlenboden: gestampfte Erde mit flachen Felsplatten und Kieseln
static const float KH[][3]={{4.f,4.5f,3.6f},{11.8f,3.f,2.6f},{12.2f,10.4f,4.1f},{4.4f,12.6f,2.8f},{8.2f,8.4f,1.2f},{15.6f,6.f,1.f},{7.8f,15.2f,1.f}};
static Pkt b_hoehle(float x,float y){
  Lage l=lage(x,y,KH,7,16,1.1f,.5f,2.4f,320);float f=fbm(x*.5f,y*.5f,8,8,322)-.5f,g=korn(x,y,16,323),m=ss(.30f,.62f,rau(x*.375f,y*.375f,6,6,325));
  float stein=l.id==0||l.id==2||l.id==3?1:.6f;float t=.46f+.50f*f+.20f*g+.05f*stein*ss(.5f,1.4f,l.k);
  t+=(.34f*ss(1.5f,.65f,l.k)*l.ny*ss(.2f,.6f,l.k)-.34f*ss(.55f,.15f,l.k))*(.25f+.75f*m);
  float fl=rau(x*1.5f,y*1.5f,24,24,327),fu=rau(x*1.5f,(y-.4f)*1.5f,24,24,327);t+=.24f*ss(.82f,.9f,fl)-.24f*ss(.82f,.9f,fu)*ss(.88f,.80f,fl);
  t-=.18f*riss(x,y,16,328);Pkt p=ramp({10,11,12},t);auf(p,ton(10,.86f),.45f*ss(.35f,.05f,l.k)*m);return p;}
// 4 Sumpfpalast: nasse Platten mit schraegen Wellenrinnen und Blasen
static Pkt b_sumpf(float x,float y){
  float f=fbm(x*.5f,y*.5f,8,8,330)-.5f,g=korn(x,y,16,331);
  float s=(x+y)/16+.075f*sinf(TAU*(x-y)/16+.6f)+.05f*sinf(TAU*(x-y)/8)+.05f*f;float u=wrap(s*8,8),v=wrap(s*8-3.1f,8);   // zwei Rinnen je Periode, ungleich breit
  float t=.48f+.40f*f+.10f*g;auto rinne=[&](float a,float st){t-=st*.46f*ss(.62f,.15f,fabsf(a));t+=st*.34f*ss(1.5f,.8f,a)*ss(.35f,.7f,a);t-=st*.10f*ss(-1.6f,-.7f,a)*ss(-.4f,-.6f,a);};
  rinne(u,1);rinne(v,.62f*ss(.25f,.6f,rau(x*.25f,y*.25f,4,4,334)));
  static const float Bl[][3]={{3.2f,2.6f,.95f},{9.3f,3.4f,.6f},{14.f,7.2f,.85f},{6.4f,8.8f,.7f},{11.4f,12.6f,.9f},{2.4f,14.4f,.55f}};
  for(auto&b:Bl){float a=wrap(x-b[0],16),c=wrap(y-b[1],16),d=hypotf(a,c)/b[2];if(d<1.6f){t-=.30f*ss(1.45f,1.05f,d)*ss(.55f,.95f,d)*ss(-.6f,.7f,c/b[2]);t+=ss(1.05f,.8f,d)*(.10f-.24f*cl(c/b[2],-1,1));}}
  Pkt p=ramp({10,11,12},t);auf(p,ton(10,.92f),.4f*ss(.4f,.1f,fabsf(u)));return p;}
// 5 grobes Kopfsteinpflaster: ein grosser Stein, ringsum kleine
static const float K5[][3]={{8.f,8.2f,5.3f},{1.4f,3.4f,2.4f},{6.2f,.4f,2.2f},{11.4f,.8f,2.5f},{15.6f,.2f,1.6f},{15.2f,8.4f,2.4f},{.8f,12.6f,2.2f},{15.0f,4.6f,1.4f},{3.4f,15.4f,1.5f}};
static Pkt b_kopf(float x,float y){
  Lage l=lage(x,y,K5,9,16,1,.4f,1.3f,340);float f=fbm(x*.5f,y*.5f,8,8,342)-.5f,g=korn(x,y,16,343);
  float t=(l.id?.52f:.66f)+.18f*(hsh(l.id,5,344)-.5f)+.34f*f+.14f*g+.42f*ss(1.7f,.6f,l.k)*l.ny+.08f*ss(.6f,2.4f,l.k);
  if(!l.id)t+=narbe(x,y,6.f,6.4f,.7f)+narbe(x,y,9.8f,9.8f,.6f)+narbe(x,y,10.f,5.6f,.4f);t-=.2f*riss(x,y,16,345);
  Pkt p=ramp({10,11,12},t);auf(p,ton(10,.84f),.92f*ss(.56f,.20f,l.k));return p;}
// 6 breite Sechseckplatten mit hellem Moertel
static const float K6[][3]={{4.f,4.f,4.f},{12.f,12.f,4.f}};
static Pkt b_sechs(float x,float y){
  Lage l=lage(x,y,K6,2,16,1.45f,.25f,.9f,350);float f=fbm(x*.5f,y*.5f,8,8,352)-.5f,g=korn(x,y,16,353);
  float t=.11f+.08f*(l.id-.5f)+.28f*f+.12f*g-.14f*ss(1.9f,.8f,l.k)*l.ny;static const float N[][3]={{2.f,3.2f,.6f},{6.f,5.2f,.7f},{4.6f,2.2f,.4f},{9.8f,11.f,.7f},{13.6f,12.8f,.6f},{12.2f,9.8f,.42f},{2.6f,6.2f,.4f},{14.6f,10.6f,.4f}};
  for(auto&n:N)t+=.9f*narbe(x,y,n[0],n[1],n[2]);t-=.18f*riss(x,y,16,355);
  Pkt p=ramp({10,11,12},t);float m=ss(.62f,.36f,l.k);auf(p,ramp({10,11,12},.60f+.4f*f+.3f*g-.18f*l.ny*ss(.1f,.5f,l.k)),m);auf(p,ton(13,.86f),.85f*strich(l.k-.68f,.05f,.2f));return p;}
// 7 Rautenplatten: grosse gerahmte und kleine schlichte im Wechsel
static Pkt b_raute(float x,float y){
  float w=.25f*(rau(x*.75f,y*.75f,12,12,360)-.5f),a=wrap(x-8,16),b=wrap(y-8,16),c=wrap(x,16),e=wrap(y,16);float f=fbm(x*.5f,y*.5f,8,8,361)-.5f,g=korn(x,y,16,362);
  float d1=(9.7f-sqrtf(a*a+.12f)-sqrtf(b*b+.12f))*.707f+w,d2=(6.3f-sqrtf(c*c+.12f)-sqrtf(e*e+.12f))*.707f-w;bool gr=d1>d2;float k=gr?d1:d2,yy=gr?b:e;
  float ny=cl(-yy*.8f,-1,1),t=(gr?.50f:.36f)+.32f*f+.12f*g+.34f*ss(1.0f,.45f,k)*ny*ss(.15f,.4f,k);
  if(gr){t+=.42f*strich(k-1.75f,.14f,.22f)*(.75f+.25f*ny)-.32f*strich(k-2.12f,.05f,.22f)*(.6f+.4f*ny)-.14f*strich(k-1.38f,.05f,.2f);}
  t-=.2f*riss(x,y,16,364);Pkt p=ramp({10,11,12},t);auf(p,ton(10,.74f),.92f*ss(.34f,.06f,k));return p;}
// 8 Sandsteinplatten, uebereck verlegt, jede zweite geteilt
static Pkt b_sand(float x,float y){
  float w=.3f*(rau(x*.75f,y*.75f,12,12,370)-.5f),a=wrap(x-8,16),b=wrap(y-8,16),c=wrap(x,16),e=wrap(y,16);float f=fbm(x*.5f,y*.5f,8,8,371)-.5f,g=korn(x,y,16,372);
  float d1=(8-fabsf(a)-fabsf(b))*.707f+w,d2=-d1+2*w-w;bool A=d1>0;d2=(8-fabsf(c)-fabsf(e))*.707f-w;float k=A?d1:d2,yy=A?b:e,ny=cl(-yy*.7f,-1,1);int id=A?0:1;
  if(!A){float q=fabsf(e+.35f*(rau(x*.5f,3.f,8,0,374)-.5f));if(q<k){k=q;ny=e<0?-1:1;}id=e<0?1:2;}
  float t=.50f+.16f*(hsh(id,1,375)-.5f)+.42f*f+.20f*g+.05f*sinf(TAU*(y+1.2f*f)/2.f)+.36f*ss(.95f,.4f,k)*ny*ss(.12f,.35f,k);
  t+=.8f*(narbe(x,y,6.4f,7.f,.6f)+narbe(x,y,10.f,9.6f,.45f)+narbe(x,y,1.f,13.6f,.45f));t-=.24f*riss(x,y,16,376);Pkt p=ramp({10,11,12},t);auf(p,ton(10,.76f),.92f*ss(.30f,.05f,k));return p;}
// 9 Wasserpalast: grosse glatte Bloecke mit tiefen breiten Fugen
static const float K8[][3]={{4.6f,5.4f,5.0f},{12.6f,12.4f,5.2f},{12.4f,3.2f,3.0f},{4.2f,13.4f,2.8f}};
static Pkt b_wasser(float x,float y){
  Lage l=lage(x,y,K8,4,16,1.f,.55f,1.8f,380);float f=fbm(x*.5f,y*.5f,8,8,382)-.5f,g=korn(x,y,16,383),k=l.k-.75f;
  float t=.60f+.12f*(hsh(l.id,2,384)-.5f)+.34f*f+.08f*g+.36f*ss(1.3f,.5f,k)*l.ny*ss(.05f,.4f,k);t+=.18f*ss(.60f,.72f,rau((x+y)*.25f,(x-y)*.75f,8,24,385))*ss(.8f,1.6f,k);
  t+=.8f*(narbe(x,y,3.6f,4.6f,.5f)+narbe(x,y,12.f,13.4f,.6f)+narbe(x,y,14.6f,10.8f,.4f));Pkt p=ramp({10,11,12},t);auf(p,ramp({10,11},.16f+.3f*f,.86f),ss(.18f,-.08f,k));auf(p,ton(10,.66f),.6f*ss(.1f,-.15f,k)*ss(.5f,-.5f,l.ny)*ss(-.65f,-.2f,k));return p;}
// 10 glasierte Fliese, vierfach gespiegelt (6 hell, 7 Grund)
static Pkt b_fliese(float x,float y){
  float a=fabsf(wrap(x-8,16)),b=fabsf(wrap(y-8,16)),m=std::max(a,b);float d=-rund2(a,b,7.45f,7.45f,.8f),f=fbm(a*.6f,b*.6f,0,0,390)-.5f,g=rau(a*3,b*3,0,0,391)-.5f;(void)m;
  Pkt p=ramp({7,6},.16f+.34f*f+.10f*g,.97f+.10f*f);auf(p,ton(6,1.02f+.1f*f),.80f*ss(.10f,.30f,d)*ss(1.25f,1.0f,d));auf(p,ton(7,.80f),.75f*strich(d-1.42f,.08f,.22f));auf(p,ton(7,.74f),.90f*ss(.14f,-.10f,d));
  float r=hypotf(a-3.9f,b-3.9f);auf(p,ton(7,.82f),.6f*ss(.95f,.7f,r));auf(p,ton(6,1.08f),.85f*ss(.62f,.40f,r));
  float q=(a+b)-2.6f;auf(p,ton(6,1.f),.40f*strich(q,.10f,.25f));auf(p,ton(7,.84f),.35f*strich(q+.42f,.06f,.2f));return p;}
// 11 polierte Palastplatte (d Grund, a Linie)
static Pkt b_palast(float x,float y){
  float a=fabsf(wrap(x-8,16)),b=fabsf(wrap(y-8,16));float d=-rund2(a,b,7.6f,7.6f,1.6f),f=fbm(a*.5f,b*.5f,0,0,400)-.5f,g=rau(a*3,b*3,0,0,401)-.5f;
  float ad=fabsf(rau(a*.45f,b*.45f,0,0,402)-.5f);Pkt p=ramp({13,10},.10f+.35f*f+.08f*g+.22f*ss(.05f,.01f,ad),1.f+.10f*f);
  auf(p,ton(10,1.02f),.78f*ss(.55f,.75f,d)*ss(1.35f,1.12f,d));auf(p,ton(13,.78f),.7f*strich(d-1.5f,.07f,.22f));auf(p,ton(13,.72f),.92f*ss(.20f,-.08f,d));auf(p,ton(10,.9f),.30f*ss(.2f,.4f,d)*ss(.6f,.45f,d));return p;}
// 12 blauer Glanzboden mit feinem Punktraster (8er-Periode)
static Pkt b_blau(float x,float y){
  float f=fbm(x,y,8,8,410)-.5f;Pkt p=ton(5,1.f+.16f*f);
  for(int i=0;i<2;i++){float cx=i?5.5f:2.5f,cy=i?6.5f:1.5f,a=wrap(x-cx,8),b=wrap(y-cy,8),r=fabsf(a)+fabsf(b);auf(p,ton(5,.72f),.6f*ss(1.05f,.7f,hypotf(a,b-.25f)));auf(p,ton(7,1.02f),ss(.72f,.50f,r));auf(p,ton(8,.95f),.35f*ss(.35f,.1f,hypotf(a+.12f,b+.15f)));}
  for(int i=0;i<3;i++){float cx=i==0?5.5f:i==1?1.5f:2.5f,cy=i==0?2.5f:i==1?3.5f:6.5f,a=wrap(x-cx,8),b=wrap(y-cy,8);auf(p,ton(5,1.22f),.5f*ss(.72f,.5f,hypotf(a,b-.28f)));auf(p,ton(1,.95f),.95f*ss(.55f,.36f,hypotf(a,b)));}
  return p;}
#include "boeden_neu2.h"
int main(int c,char**a){
  std::vector<Bild>B={{"bo_panzer",2,2,b_panzer},{"bo_scheiben",2,2,b_scheiben},{"bo_hoehle",2,2,b_hoehle},{"bo_sumpf",2,2,b_sumpf},{"bo_kopf",2,2,b_kopf},{"bo_sechs",2,2,b_sechs},{"bo_raute",2,2,b_raute},{"bo_sand",2,2,b_sand},{"bo_wasser",2,2,b_wasser},{"bo_fliese",2,2,b_fliese},{"bo_palast",2,2,b_palast},{"bo_blau",1,1,b_blau}};
  dinge(B,getenv("NUR"));schreibe(B,a[1]);}
