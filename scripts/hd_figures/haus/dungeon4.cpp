// Dungeons Kachelsatz 4 und 1, Teil 1: Rautenboden, Balkon (Raum d, 20), Heiligtum (Raum 12), Schienen, Kanten
#include "dungeon4.h"
// ---- Rautenboden 16x16, jede Kachel ist das Spiegelbild der anderen: Rauschen auf 0..8 gefaltet
static Pkt raute(float x,float y){float a=pm(x,16),b=pm(y,16);a=a<8?a:16-a;b=b<8?b:16-b;float s=(a+b)*.7071f,L=8*.7071f; // helle Raute um 0,0, dunkle um 8,8
  float n=fbm(a*.7f+3,b*.7f+3,0,0,401)-.5f,k=rau(a*3,b*3,0,0,402)-.5f,ad=fabsf(rau(a*.45f+b*.3f,b*.45f-a*.2f+7,0,0,403)-.5f);
  Pkt p;float d=s-L; // <0 hell
  if(d<-.55f){float t=.90f+.24f*n+.05f*k-.16f*ss(.05f,.01f,ad)+.16f*ss(1.4f,.6f,-d-.0f);p=ramp({11,12},t,1.0f+.05f*n);}
  else{float t=.10f+.16f*n+.05f*k;p=ramp({11,12},t,.99f+.06f*n);float e=d-2.05f;auf(p,ton(12,1.f),.82f*strich(e,.24f,.16f));auf(p,ton(11,.80f),.45f*strich(e-.62f,.14f,.2f));hell(p,1-.06f*ss(2.4f,4.f,d));}
  auf(p,ton(11,.74f),.85f*strich(d+.38f,.16f,.16f));auf(p,ton(12,1.08f),.35f*strich(d+.90f,.14f,.18f));return p;}
// ---- Balkonplatten: Viertel einer 16er Platte, symmetrisch. lichtd = Abstand zur Lichtkante (>0 beleuchtet)
static Pkt platte(float x,float y,float li){float a=fabsf(pm(x,16)-8),b=fabsf(pm(y,16)-8);float d=-rund2(a,b,7.86f,7.86f,2.4f);
  float n=fbm(a*.6f,b*.6f,0,0,411)-.5f,k=rau(a*3,b*3,0,0,412)-.5f;float t=.20f+.30f*n+.07f*k;
  t+=.62f*strich(d-1.35f,.34f,.30f)-.18f*ss(.9f,.2f,d)-.16f*strich(d-2.15f,.22f,.25f);
  Pkt o=ramp({10,11},t,1-.10f*ss(1.f,.3f,d)),h=ramp({13,14},t*.92f+.22f,1.f);auf(o,ton(10,.62f),.9f*ss(.34f,.02f,d));auf(h,ton(13,.72f),.9f*ss(.34f,.02f,d));auf(o,h,ss(-.45f,.45f,li));return o;}
static Pkt pl(float x,float y){return platte(x,y,-9);}
// ---- Gelaender: u quer 0..8; Handlauf und Sockel, v laengs (Periode 8)
static Pkt lauf(Reihe r,int c,float u,float v){float n=rau(v*1.0f,u*1.5f,8,0,421)-.5f;float t=u<3.2f?.98f-.10f*fabsf(u-1.7f):u<4.2f?.78f:.42f-.10f*(u-4.2f);Pkt p=ramp(r,t+.09f*n);auf(p,tinte(c),.55f*strich(u-3.75f,.10f,.16f));auf(p,tinte(c),.95f*std::max(ss(.75f,.45f,u),ss(7.05f,7.35f,u)));return p;}
static Pkt sockel(Reihe r,int c,float u,float v,bool zu=false){float n=rau(v*1.0f,u*1.5f,8,0,423)-.5f;float t=u<4.1f?.99f-.09f*fabsf(u-2.f):.46f-.05f*(u-4.1f);Pkt p=ramp(r,t+.09f*n);auf(p,tinte(c),.6f*strich(u-4.1f,.10f,.16f));auf(p,ton(*(r.begin()+2),1.05f),.4f*strich(u-4.6f,.16f,.18f));auf(p,tinte(c),.95f*std::max(ss(.75f,.45f,u),zu?ss(8.1f,8.6f,u):0.f));return p;}
static const Reihe R2={1,2,3,4,5};
static Pkt nach7(Pkt p){float d=p.g[3];p.g[6]=p.g[2]+.5f*d;p.g[14]=p.g[4]+.5f*d;p.g[2]=p.g[3]=p.g[4]=0;return p;} // Reihe 7: 6 = dunkel, e = hell
// Saeule: v quer -8..8, u laengs 0..32 (Kopfplatte zuerst)
static Pkt saeule(float u,float v){float a=fabsf(v);Pkt p=u<8?lauf(R2,1,u,a):u<16?tinte():sockel(R2,1,u-16,a);
  if(u>=24)p=tinte();
  if(u>28){Pkt s=ton(14,1.f+.1f*rau(a*2,u*2,0,0,425));auf(s,ton(3,1.05f),ss(30.3f,30.6f,u)+.0f);auf(s,tinte(),.95f*std::max(ss(28.9f,28.6f,u),ss(31.0f,31.3f,u)));auf(s,tinte(),.8f*strich(u-30.3f,.10f,.14f));p=s;}
  // Schaft
  if(u>10&&u<25){float w=5.6f+.9f*ss(20.f,24.5f,u);float q=a/w,k=.5f+.5f*cosf(q*3.1416f*2.5f);Pkt s=ramp(R2,walze(q)*.98f-.10f+.10f*k-.25f*ss(15.5f,12.f,u));auf(s,tinte(),.38f*strich(fabsf(a-2.0f),.10f,.22f)*ss(14.5f,15.5f,u));teil(p,std::max(a-w,u-25),s);}
  // Basis: Wulst und Platte
  {float w=7.2f,d=std::max(a-w,fabsf(u-24.6f)-1.0f);Pkt s=ramp(R2,.30f+.62f*sqrtf(std::max(0.f,1-(a/w)*(a/w)*.8f))-.30f*(u-24.4f));teil(p,d-.05f,s,.36f);}
  {float d=std::max(a-7.65f,fabsf(u-27.1f)-1.25f);Pkt s=ramp(R2,u<27.2f?.96f-.12f*a/8:.50f);auf(s,tinte(),.4f*strich(u-27.2f,.08f,.14f));teil(p,d,s,.36f);}
  // Kapitell: Kehle, Wulst, Deckplatte
  {float w=5.5f+2.0f*sqrtf(cl((13.2f-u)/5.f,0,1));float d=std::max(a-w,std::max(7.f-u,u-13.2f));Pkt s=ramp(R2,.16f+.62f*sqrtf(std::max(0.f,1-(a/w)*(a/w)))-.030f*(13-u)+.20f*strich(u-11.9f,.45f,.4f));auf(s,tinte(),.45f*strich(u-10.6f,.10f,.18f));teil(p,d,s,.36f);}
  {float w=6.4f,d=std::max(a-w,fabsf(u-14.0f)-.55f);Pkt s=ramp(R2,.35f+.55f*sqrtf(std::max(0.f,1-(a/w)*(a/w))));teil(p,d,s,.34f);}
  {float d=std::max(a-7.65f,fabsf(u-3.9f)-3.5f);Pkt s=ramp(R2,u<5.6f?.90f:.55f);auto f=[&](float X,float Y){return rund2(X,Y-2.9f,5.6f,1.75f,1.7f);};float e=f(a,u);
    if(e<.3f){float t=.80f-.42f*ss(.0f,-1.f,e)*ss(3.8f,1.6f,u)-.05f;Pkt m=ramp(R2,t);auf(m,tinte(),.75f*strich(e,.12f,.16f));auf(s,m,ss(.2f,.0f,e));}
    auf(s,tinte(),.6f*strich(u-5.7f,.09f,.14f));teil(p,d,s,.36f);}
  return p;}
// schraeges Gelaender 6x6 Kacheln: s = x + y (Raumlage 2..8, 36..42), gilt mit Periode 8 laengs
static Pkt schraeg(float x,float y){float s=x+y-48,v=pm(x,8);if(s<7||(s>=15.6f&&s<22.6f))return ton(7,1.f);
  auto g=[&](int c){return c;};(void)g;
  if(s<15.6f)return nach7(lauf(R2,1,s-7,v));if(s<32)return nach7(sockel(R2,1,s-23,v,false));
  return ton(1);}
static Pkt schraeg2(float x,float y){float s=x+y-48,v=pm(x,8); // Kachel 0f5 (Reihe 2) und 0d8 (Reihe 3), Laengsstoss je 8
  bool r3=(int)floorf(x/8)+(int)floorf(y/8)>=10;Pkt p=r3?tinte(9):tinte(1);
  if(s<32.4f)return sockel({9,10,11,12,13},9,s-23,v,true);
  if(s>40.2f){if(!r3)return tinte(9);float d=(s-40.2f)*.707f;p=ramp({13,14},.10f+.7f*strich(d-1.5f,.30f,.3f)+.12f*(rau(x*2,y*2,16,16,431)-.5f),1.f);auf(p,tinte(9),.9f*ss(.4f,.0f,d));return p;}
  float q=pm(x-y,16);q=std::min(q,16-q);float dl=(q)*.707f,dq=std::min(s-33.2f,39.4f-s)*.707f,d=std::min(dl-.25f,dq);float n=rau(x*1.5f,y*1.5f,12,12,433)-.5f;
  Pkt st=d<.85f?ton(r3?14:11,(s<36?1.22f:.92f)+.2f*n):ton(r3?15:14,1.02f+.25f*n);auf(st,tinte(9),.5f*strich(d-.85f,.07f,.14f));auf(p,st,ss(-.08f,.12f,d));return p;}
// ---- Heiligtum, Stirnwand 32x48: A = Pfeiler (Mitte 8), B = Fenster (Mitte 24)
static int rosette(float a,float y,float r1){float r=hypotf(a,y);if(r>r1)return 0;float w=atan2f(a,-y)/3.14159f;if(r<1.55f)return 6*16+15;
  if(r<3.7f){int i=(int)floorf(w*4+.5f);static const int C[]={7,6,4,6,7};return C[i]*16+1+i;}
  int i=(int)floorf(w*5);static const int C[]={5,4,6,5,6};return C[std::min(i,4)]*16+6+i;} // Nummern: 4 gold, 5 blau, 6 rot, 7 gruen
static int bild12(float x,float y){float a=fabsf(x);
  if(y<27){float ry=y-20.4f;int c=rosette(a,ry,6.3f);if(c)return c;if(a<6.9f&&y>13.2f){if(ry<0&&hypotf(a,ry)<7.3f&&hypotf(a,ry)>6.3f)return 5*16+12;if(hypotf(a,ry)>7.0f&&ry>2)return 6*16+13;}return 0;}
  // untere Lanzette: Kelch mit Strahlen
  float oben=27.3f+.0f*a;if(y<oben||y>43.4f||a>6.9f)return 0;float bog=43.4f-.10f*a*a*.7f;if(y>bog)return 0;
  if(y<31.4f-.05f*a*a){return a<3.9f?6*16+1:4*16+2;}
  if(a<1.15f&&y<40.0f)return 4*16+3;
  if(a<3.9f&&y<33.7f)return 4*16+3;
  if(a>3.9f&&y<35.3f)return 4*16+4;
  if(a<3.9f-.0f*y&&y<39.8f)return 5*16+5;
  if(a>3.9f&&y>=35.3f)return y<39.8f?7*16+6:7*16+7;
  return 6*16+8;}
static Pkt apsis(float x,float y){float A=x-8,a=fabsf(A),B=x-24,b=fabsf(B);bool g5=y>=16&&a<8;static const Reihe G={1,2,3,4};Pkt p=ton(1,.9f);
  float l=std::min(a,16-a);float n=rau(l*1.2f,y*1.6f,0,0,441)-.5f;
  if(b<=8&&y>12){ // Fensternische
    p=ton(1,.8f);if(y<44.0f){auto id=[&](float X,float Y){return bild12(X-24,Y);};float r=b-7.25f;Pkt q=glas(id,x,y);auf(p,q,ss(.05f,-.12f,r));
      auf(p,ramp(G,.55f),.8f*strich(y-27.05f,.18f,.12f)*(b<6.9f));}
    else{p=ramp(G,.40f+.12f*n+.34f*ss(45.0f,44.5f,y)-.16f*ss(46.5f,48,y));auf(p,tinte(),.95f*std::max(ss(44.5f,44.2f,y),ss(47.5f,47.8f,y)));}}
  if(a<8&&y>14){ // Pfeiler aus drei Trommeln mit Zungenblatt
    const Reihe V7={1,2,7},V2={1,2,2};const Reihe&V=y<16?V2:V7;auto trommel=[&](float y0,float y1,float w0,float w1,int s){float f=(y-y0)/(y1-y0),w=mixf(w0,w1,cl(f,0,1)),ende=y1-.042f*a*a*1.2f+0*s;float d=std::max(a-w,y-ende);if(y<y0-6)return;
      float q=a/w,t=.12f+.95f*sqrtf(std::max(0.f,1-q*q))-.22f*ss(.35f,0,f)+.0f*n;Pkt m=ramp(V,t,1.0f+.30f*ss(.55f,.0f,q));
      auf(m,ton(3,1.1f),.80f*ss(1.35f,1.0f,a)*ss(1.f,.65f,f*.8f));auf(m,ton(1,.9f),.55f*strich(a-1.55f,.10f,.16f)*ss(ende-y,1.f,0));auf(m,ton(1,.8f),.5f*strich(a-3.9f,.12f,.25f));
      auf(m,ton(3,1.25f),.75f*strich(y-ende+.75f,.24f,.16f));teil(p,d,m,.42f);};
    trommel(34,46.6f,4.9f,4.7f,3);trommel(24,38.0f,5.5f,5.3f,2);trommel(13,28.6f,6.1f,5.9f,1);
    if(y>43.4f){float d=std::max(a-6.9f,fabsf(y-46.0f)-1.7f);Pkt m=ramp({1,3,4},y<45.6f?.92f-.10f*a/7:.48f);auf(m,tinte(),.6f*strich(y-45.6f,.09f,.14f));teil(p,d,m,.4f);}}
  if(y<17){ // Gesims
    if(y>7&&y<13.2f){float r=(y-7.2f)/5.2f;Pkt m=ramp(G,.62f-.30f*r+.22f*ss(.26f,.06f,fabsf(r-.35f))+.08f*n);auf(m,tinte(),.7f*strich(y-10.6f,.10f,.14f));auf(m,tinte(),.95f*ss(12.5f,12.8f,y));p=m;}
    if(y<8){float t=y<1.9f?.98f:y<5.1f?.60f+.10f*n-.10f*ss(3.2f,2.f,y):.95f-.3f*ss(5.9f,7.f,y);Pkt m=ramp(G,t);auf(m,tinte(),.75f*std::max(strich(y-1.95f,.10f,.13f),strich(y-5.0f,.09f,.13f)));auf(m,tinte(),.95f*std::max(ss(.55f,.25f,y),ss(7.2f,7.5f,y)));p=m;}
    // Kragstein mit Diamantflaeche
    {auto f=[&](float X,float Y){float w=Y<6.2f?7.7f:7.7f-(Y-6.2f)*.78f;return std::max((X-w)*.85f,std::max(.35f-Y,Y-11.3f));};float d=f(a,y);
      if(y>11&&y<16){float w=5.6f+.5f*(y-13);float e=std::max(a-6.8f,fabsf(y-13.7f)-1.15f);(void)w;Pkt m=ramp(G,.72f-.26f*(y-13.2f)-.2f*(a/7)*(a/7));teil(p,e,m,.4f);}
      if(y>14.4f&&y<17){}
      float in=d+1.5f;Pkt m=in>0?ramp(G,.97f-.40f*ss(8.2f,11,y)-.0f):ramp(G,.66f+.10f*n+.10f*ss(6,2,y)-.14f*ss(5,9,y)+.12f*fase([&](float X,float Y){return f(X,Y)+1.5f;},a,y,1.0f)*-1);
      auf(m,tinte(),.55f*strich(in,.09f,.14f));auf(m,ton(4,1.1f),.5f*ss(1.5f,.4f,hypotf(a*.7f,y-4.2f)));teil(p,d,m,.42f);}
    if(g5&&y>=16){Pkt q=leer();q.g[1]=p.g[1];q.g[2]=p.g[2]*.0f;q.g[3]=p.g[2]+p.g[3]*1.15f;q.g[4]=p.g[4]*1.2f;q.g[7]=p.g[7];if(p.g[2]>.01f&&p.g[7]+p.g[3]<.01f)q=p;else if(y>15.9f)q=p;p=q;}}
  return p;}
// ---- Sonnenwappen 32x24
static Pkt wappen(float x,float y){float a=fabsf(x-16);static const Reihe G={1,2,3,4};Pkt p=ton(1,.85f);float X=a,Y=y-12.8f;
  if(y<2.4f){float t=y<1.7f?.98f:.5f;p=ramp(G,t);auf(p,tinte(),.95f*std::max(ss(.55f,.25f,y),ss(1.9f,2.2f,y)));}
  float r=hypotf(X,Y),w=atan2f(X,-Y); // 0 oben .. pi unten
  // Strahlen
  const int N=11;float k=w/3.14159f*N;int i=(int)floorf(k+.5f);float dw=(k-i)*3.14159f/N;float len=(i&1)?10.6f:13.6f;{float cw=fabsf(cosf(i*3.14159f/N)),sw=fabsf(sinf(i*3.14159f/N));len=std::min(len,std::min(cw>.01f?10.1f/cw:99,sw>.01f?15.2f/sw:99));}
  {float q=fabsf(r*sinf(dw)),L=r*cosf(dw),b=((i&1)?1.05f:1.45f)*cl((len-L)/(len-6.2f),0,1.0f);b*=ss(len,len-.6f,L)*.2f+.8f;float d=std::max(q-b,L-len);if(L>5&&y>2.2f&&y<23.8f){Pkt m=ramp(G,.62f+.42f*ss(.8f,.1f,q)-.25f*ss(9,14,L)+.10f*(-Y/10));auf(m,ton(2,1.f),.35f*ss(.6f,1.f,q/std::max(b,.2f)));teil(p,d,m,.38f);}}
  // Reif
  {float d=fabsf(r-7.0f)-.75f;Pkt m=ramp(G,.62f-.40f*(Y/7)*(r>7?1:-1)*.8f);teil(p,d,m,.38f);}
  {float d=r-5.7f;Pkt m=ramp(G,.60f-.07f*Y-.012f*r*r+.25f*ss(2.4f,.4f,hypotf(X,Y+3.4f)));teil(p,d,m,.38f);}
  // Dreieck
  {static const float T[][2]={{-3.9f,2.6f},{3.9f,2.6f},{0,-3.7f}};auto f=[&](float A,float B){return poly(A,B,T,3);};float d=f(x-16,Y);Pkt m=ramp(G,.86f+.22f*fase(f,x-16,Y,1.0f));auf(m,tinte(2),.5f*strich(d+1.0f,.09f,.14f));teil(p,d,m,.36f);}
  return p;}
// ---- Seitenfenster 48x32 (senkrecht gespiegelt): Laibung, Achteckrosette, Lanzette. x 0..8 Reihe 2, sonst Reihe 4
static int bild12s(float x,float y){float b=fabsf(y-16);
  if(x<21.2f){float X=(x-14.2f)*1.35f,r=hypotf(X,b*.80f);if(r>8.3f||x<9.2f)return 0;float w=atan2f(b*.80f,-X)/3.14159f;if(r<2.1f)return 5*16+1;if(r<4.9f){int i=(int)floorf(w*4+.5f);static const int C[]={7,5,6,5,7};return C[i]*16+2+i;}
    int i=(int)floorf(w*5);static const int C[]={6,7,5,6,4};return C[std::min(i,4)]*16+8+i;}
  float h=9.6f-(x-23)*.27f;if(x<23.4f||x>38.4f||b>h)return 0;if(b>h-1.0f&&0)return 0;
  if(x<27.6f)return b<4.6f?7*16+1:5*16+2;
  if(b<1.4f&&x<36)return 5*16+3;if(x<30.4f&&b<4.4f)return 5*16+3;if(x<31.4f)return 5*16+4;
  if(b<4.2f&&x<36)return 7*16+5;if(x<36)return 6*16+6;return 4*16+7;}
static Pkt schicht4(float u,float v){float r=pm(u,2.6f),n=fbm(v*.7f,u,0,0,451)-.5f;int i=(int)floorf(u/2.6f);float q=pm(v+(i&1?2.f:6.f),8);Pkt p=ramp({1,2},.80f+.3f*n+.15f*ss(.8f,.3f,r)-.3f*ss(1.9f,2.5f,r));p.g[12]=p.g[2]*.55f;p.g[2]*=.45f;auf(p,ton(1,.85f),.9f*std::max(ss(.40f,.14f,std::min(r,2.6f-r)),ss(.34f,.12f,std::min(q,8-q))));return p;}
static Pkt sfenster(float x,float y){float b=fabsf(y-16);Pkt p;bool l=x<8;
  if(x<24){p=mauer(x,b+8);if(!l){Pkt q=um(p,.95f,.62f,1.f,1.f);q.g[3]=0;q.g[12]=(p.g[11])*1.25f;q.g[4]=q.g[5]=0;q.g[2]=p.g[10];q.g[12]+=p.g[12]*1.7f;q.g[12]+=p.g[13]*2.1f;p=q;}}
  else p=schicht4(x-24,y<16?y:32-y);
  // Rahmenform: Laibung (dunkelbraun) und Olivrahmen
  auto f1=[&](float X,float Y){float c=std::max(fabsf(X-14.4f)*1.0f-7.4f,Y-13.6f);return std::max(c,(fabsf(X-14.4f)+Y*.62f-13.1f)*.86f);};
  auto f2=[&](float X,float Y){return std::max(std::max(21.0f-X,X-40.4f),std::max(Y-(12.0f-(X-22)*.27f),(X+Y-45.6f)*.72f));};
  auto rahmen=[&](auto f,float t0){float d=f(x,b);if(d>1.6f)return;int o=l?3:3;(void)o;Pkt m=l?ramp({1,2,3,4,5},.62f+t0):ramp({1,2,3},.96f+t0,1.05f+.35f*strich(d+1.0f,.3f,.3f));
    auf(p,ton(l?10:2,.75f),.8f*ss(1.5f,.9f,d));teil(p,d,m,.45f);if(d<-1.9f){auf(p,ton(1,.85f),ss(-1.8f,-2.1f,d));}};
  rahmen(f2,-.06f);
  if(x>21){float d=f2(x,b);if(d<-2.0f)auf(p,glas([](float X,float Y){return bild12s(X,Y);},x,y),ss(-2.0f,-2.3f,d));}
  rahmen(f1,0.f);
  {float d=f1(x,b);if(d<-2.0f)auf(p,glas([](float X,float Y){return bild12s(X,Y);},x,y),ss(-2.0f,-2.3f,d));}
  if(x<6.6f){Pkt q=mauer(x,b+8);q=ton(5,1.f);float n=fbm(x*.8f,b*.8f,0,0,455)-.5f;q=ramp({3,4,5},.93f+.2f*n-.5f*ss(5.2f,6.3f,x));auf(p,q,ss(6.6f,6.4f,x));auf(p,tinte(),.8f*strich(x-6.5f,.16f,.16f));}
  auf(p,ton(l?9:1,.85f),.8f*ss(.42f,.1f,16-b));
  return p;}
// ---- Kirchenbank 48x24, Reihe 5
static Pkt bank(float x,float y){float s=std::min(x,48-x),m=fabsf(pm(x,16)-8);Pkt p=frei();schattig(p,1,.72f*ss(.2f,1.2f,std::min(s,24-y))*ss(14,16,y)+.0f);
  static const Reihe H={1,2,3,4};
  if(y<12.4f){ // Lehne: drei geschnitzte Felder
    float d=std::max(.35f-s,std::max(.35f-y,y-12.2f));Pkt q=ramp(H,.60f+.05f*maser(y,m+20,461,0));auf(q,ton(4,1.f),.75f*strich(y-1.0f,.38f,.2f));
    auto f=[&](float X,float Y){return rund2(X,Y-6.7f,6.5f,4.3f,1.4f);};float e=f(m,y);if(e<.2f){float r=hypotf(m,(y-11.4f)*1.02f),w=.5f+.5f*cosf(r*3.1416f*2/2.35f);Pkt k=ramp({2,3,4},.18f+.40f*w+.14f*ss(3,0,m)-.12f*ss(7,10,r));auf(k,ton(1,.85f),.55f*ss(.22f,.0f,w));auf(k,ton(1,.8f),.55f*ss(3.4f,2.4f,y));auf(k,tinte(),.85f*ss(-.45f,-.10f,e));auf(q,k,ss(.05f,-.1f,e));}
    auf(q,tinte(),.75f*ss(.36f,.12f,8-m)*(s>1));auf(q,ton(4,1.f),.4f*strich(8-m-.62f,.16f,.16f)*(s>1.f));teil(p,d,q,.4f);}
  if(y>11.6f&&y<16.4f){float d=std::max(.2f-s,fabsf(y-13.9f)-1.95f);Pkt q=ramp(H,(y<14.6f?.98f:.55f)+.07f*maser(m,y*1.3f,463,0)-.16f*ss(12.8f,12.f,y));auf(q,tinte(),.65f*strich(y-14.65f,.09f,.14f));teil(p,d,q,.4f);}
  if(y>15.6f){float k=std::min(fabsf(s-3.0f),s>9?8-m:99.f);if(s<9&&s>6)k=99;float yy=y-15.8f,w=1.9f-.35f*sinf(cl(yy/6.5f,0,1)*3.1416f);float d=std::max(k-w,std::max(15.8f-y,y-22.9f));Pkt q=ramp({1,2,7,3},.30f+.62f*sqrtf(std::max(0.f,1-(k/w)*(k/w)))-.05f*yy*.6f);auf(q,ton(4,1.f),.65f*strich(y-16.7f,.35f,.2f)*(k<w));auf(q,tinte(),.5f*strich(y-17.3f,.08f,.14f));
    float t=std::max(fabsf(y-19.3f)-.75f,2.0f-s);Pkt z=ramp(H,.42f-.2f*(y-19.3f));teil(p,t,z,.36f);teil(p,d,q,.4f);}
  return p;}
// ---- Teppichkante (8 breit) und Podestrand
static Pkt borte(float x,float y){float a=fabsf(x-4);Pkt p=ton(6,1.f);float w=pm(y,4)-2,z=pm(y+2,4)-2;float n=rau(x*3,y*3,24,24,471)-.5f;
  if(a>3.0f){p=ton(7,1.16f+.12f*n-.2f*ss(3.5f,4,a));}
  else{float r=fabsf(w)+a*.95f,r2=fabsf(z)+fabsf(a-3)*.9f;p=ton(6,.92f+.12f*n);auf(p,ton(7,1.08f+.1f*n),.95f*ss(1.75f,1.5f,r));auf(p,ton(6,.85f),.95f*ss(.85f,.6f,r));auf(p,ton(7,1.05f),.8f*ss(1.0f,.75f,r2));auf(p,ton(7,.62f),.7f*strich(a-2.85f,.12f,.16f));}
  return p;}
static Pkt kord(Pkt p,float q,float v){float d=fabsf(q)-1.75f;if(d>.5f)return p;float s=pm(v+q*1.05f,2.667f)/2.667f;float t=.40f+.62f*sinf(s*3.1416f)-.16f*fabsf(q);Pkt m=ramp({1,3,4,5},t);auf(m,ton(3,.55f),.7f*ss(.14f,.02f,std::min(s,1-s)));teil(p,d,m,.34f);return p;}
static Pkt podest(float q,float v){float n=rau(q*1.5f,v*1.5f,0,12,473)-.5f;Pkt p=ramp({1,2,3,4,5},.66f+.12f*n+.2f*ss(1.5f,.9f,q)*(q>.4f)-.30f*ss(6.4f,7.2f,q));p=kord(p,q-4.0f,v);auf(p,tinte(),.92f*std::max(ss(.55f,.25f,q),ss(7.4f,7.7f,q)));return p;} // q quer 0..8, Aussenkante bei 0
static Pkt podend(float x,float y){Pkt p=podest(8-x,y);if(y<2.4f){Pkt q=ramp({1,2,3,4,5},.80f-.15f*y);auf(p,q,ss(2.0f,1.8f,y));auf(p,tinte(),.7f*strich(y-2.0f,.1f,.14f));}auf(p,tinte(),.95f*ss(.6f,.3f,y));auf(p,tinte(),.92f*std::max(ss(.55f,.25f,8-x),ss(7.4f,7.7f,8-x)));return p;}
static Pkt podecke(float x,float y){float a=x,b=8-y;Pkt p=a<b?podest(a,y):podest(b,x);auf(p,tinte(),.6f*ss(.3f,.1f,fabsf(a-b)*.707f)*(std::min(a,b)>.4f));return p;}
// ---- Schienen (Raum b5, c6, c7): weisse Stahlglieder, v laengs, q quer
static Pkt glied(float q,float v,bool kopf=true){float a=fabsf(q),e=kopf?std::min(v,8-v):4;Pkt p=ramp({2,3,4},.55f+.75f*sqrtf(std::max(0.f,1-q*q/1.7f)),1.f+.0f*v);if(q>0)hell(p,1-.16f*q/1.3f);auf(p,ton(8,1.f),.55f*strich(q+.45f,.20f,.25f));auf(p,tinte(1),.95f*std::max(ss(1.12f,1.38f,a),ss(1.0f,.72f,e)));return p;}
static Pkt schieneh(float x,float y){return glied(y-4,x);}
static Pkt schienev(float x,float y){Pkt p=glied(x-4,y);return p;}
static Pkt knotenkugel(float x,float y,float r){float X=x-4,Y=y-4,d=hypotf(X,Y);Pkt p=ramp({2,3,4,8},.98f-.06f*(d*d)*.5f-.09f*Y);auf(p,ton(8,1.f),ss(1.5f,.6f,hypotf(X+.8f,Y+1.1f)));auf(p,tinte(1),.6f*strich(d-1.5f,.10f,.16f));auf(p,tinte(1),.95f*ss(r-.5f,r-.2f,d));return p;}
static Pkt kreuzung(float x,float y){float a=fabsf(x-4);if(a<1.6f)return glied(x-4,y);Pkt p=a<2.0f?tinte(1):glied(y-4,x,false);if(a>2)auf(p,tinte(1),.9f);return p;}
static Pkt stern(float x,float y,int arme){ // Bits: 1 links 2 rechts 4 oben 8 unten
  Pkt p=tinte(1);float X=x-4,Y=y-4;if((arme&1&&X<0)||(arme&2&&X>0)){if(fabsf(Y)<2)p=glied(Y,4,false);}if((arme&4&&Y<0)||(arme&8&&Y>0)){if(fabsf(X)<1.4f)p=glied(X,4,false);}
  Pkt k=knotenkugel(x,y,3.6f);auf(p,k,ss(3.7f,3.5f,hypotf(X,Y)));return p;}
static Pkt bogen(float x,float y){ // links oben: verbindet rechts und unten, Mittelpunkt (8,8), r = 4
  float r=hypotf(x-8,y-8);return glied(r<4.f?(4-r):-(r-4),4,false);}
int main(int,char**a){
  std::vector<Bild>B={{"d4_raute",2,2,raute},{"d4_himmel",1,1,[](float,float){return ton(15,1.f);}},
   {"d4_plo",2,2,pl},{"d4_plk",1,1,[](float x,float y){return platte(x,y,9);}},
   {"d4_pla",1,1,[](float x,float y){return platte(x,y+8,(y-x)*.707f);}},{"d4_plb",1,1,[](float x,float y){return platte(x,y+8,(x-y)*.707f);}},
   {"d4_saeule",2,4,[](float x,float y){return saeule(y,x-8);}},{"d4_saeules",4,2,[](float x,float y){return saeule(x,y-8);}},
   {"d4_lauf",1,1,[](float x,float y){return lauf(R2,1,y,x);}},{"d4_sockel",1,1,[](float x,float y){return sockel(R2,1,y,x);}},{"d4_leere",1,1,[](float,float){return ton(7,1.f);}},
   {"d4_laufs",1,1,[](float x,float y){return lauf(R2,1,x,y);}},{"d4_sockels",1,1,[](float x,float y){return sockel(R2,1,x,y);}},
   {"d4_schraeg",1,3,[](float x,float y){return schraeg(x+48,y);}},{"d4_schraeg2",1,2,[](float x,float y){return schraeg2(x+48,y+24);}},
   {"d4_apsis",4,6,apsis},{"d4_wappen",4,3,wappen},{"d4_sfenster",6,4,sfenster},{"d4_bank",6,3,bank},{"d4_borte",1,1,borte},
   {"d4_sh",1,1,schieneh},{"d4_sv",1,1,schienev},{"d4_sbogen",1,1,bogen},{"d4_skreuz",1,1,kreuzung},{"d4_sknoten",1,1,[](float x,float y){return stern(x,y,15);}},
   {"d4_sunten",1,1,[](float x,float y){return stern(x,y,3+8);}},{"d4_slinks",1,1,[](float x,float y){return stern(x,y,1+4+8);}},{"d4_sbogen2",1,1,[](float x,float y){return bogen(8-x,8-y);}}};
  schreibe(B,a[1]);}
