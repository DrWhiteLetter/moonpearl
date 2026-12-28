// An der Wand haengende oder in sie eingelassene Teile: Fenster, Konsolen, Tueren, Risse, Regale, Kamin, Nische, Gatterkisten, Schraegwand
#include "haus.h"
#include "wand.h"
typedef std::initializer_list<int> Reihe;
struct P2{float x,y;};
// ---- Umfaerben von Farbreihe 2 nach 4 (Fenster) und Randleiste nach Farbreihe 2
static Pkt nach4(const Pkt&q){Pkt p=leer();p.boden=q.boden;const float*g=q.g;
  p.g[1]=g[1]+g[9];p.g[2]=g[2]+g[10];p.g[3]=g[3]+g[11]+.42f*(g[4]+g[12]);p.g[4]=.55f*(g[4]+g[12])+.80f*(g[5]+g[13])+.24f*(g[6]+g[14]);p.g[8]=.02f*(g[4]+g[12])+.22f*(g[5]+g[13])+.59f*(g[6]+g[14])+g[8];return p;}
static Pkt rand2(float u,float v){Pkt p=wand(u,v);if(u>=24){p.g[11]+=p.g[14];p.g[14]=0;}return p;}
static float strecke(float x,float y,float ax,float ay,float bx,float by){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-ax-t*dx,y-ay-t*dy);}
static const Reihe HO={9,10,11,12,13},HU={1,2,3,4,5};
// Brett mit Fase und Kontur; laengs = Maserung entlang x
static void brett(Pkt&p,float x,float y,float x0,float y0,float x1,float y1,float t,bool laengs,int s,int per=8,float kant=.3f){
  float dx=std::min(x-x0,x1-x),dy=std::min(y-y0,y1-y),d=std::min(dx,dy);if(d<-.1f)return;
  float g=laengs?maser(x,(y-y0)*.9f+s,s,per):maser(y,(x-x0)*.9f+s,s,0);
  float o=laengs?y-y0:std::min(x-x0,99.f),un=laengs?y1-y:x1-x;
  t+=.09f*g+.20f*ss(.85f,.4f,o)-.20f*ss(1.0f,.3f,un);Pkt q=ramp(HU,t);auf(q,ton(1,.85f),.92f*ss(kant+.1f,kant-.1f,d));auf(p,q,ss(-.08f,.08f,d));}
// ---- Gitterfenster, u von aussen, a = Abstand von der Mitte
static Pkt fenster(float u,float v,float ph){
  float a=fabsf(v-16),vv=16-a;Pkt p=wand(u,vv+ph);const float U0=3.6f,U1=20.6f;
  float hw=15.3f-2.3f*(u-U0)/(U1-U0),dr=std::min(hw-a,std::min(u-U0,U1-u));
  auf(p,ton(9,.9f),.50f*ss(1.5f,-.1f,-std::min(hw+.3f-a,std::min(u-U0,U1+.6f-u)))*(u>U0));
  if(dr>-.1f){float gw=hw-2.7f,gu0=7.0f,gu1=17.6f,di=std::min(gw-a,std::min(u-gu0,gu1-u));Pkt q;
    if(di>0){ // Glas
      float k=1.15f,f1=a+k*(u-12.3f),f2=a-k*(u-12.3f),P=5.0f;float w=.5f+.5f*sinf((a*.55f+u*.9f)*.7f+1.f);
      q=ton(8,.93f+.05f*w);auf(q,ton(13,1.25f),.36f+.14f*(1-w));
      float l1=fabsf(remainderf(f1-P*.5f,P))*.66f,l2=fabsf(remainderf(f2-P*.5f,P))*.66f,l=std::min(l1,l2);
      auf(q,ton(12,.95f),.28f*ss(.95f,.35f,l));                       // weicher Schatten der Sprossen auf dem Glas
      auf(q,ton(10,.85f),.95f*ss(.54f,.40f,l));auf(q,ton(12,1.08f),ss(.32f,.18f,l));auf(q,ton(13,1.08f),.6f*ss(.16f,.04f,l));
      auf(q,ton(9,.9f),.60f*ss(1.3f,.0f,di)*ss(4.f,.0f,u-gu0)+.35f*ss(.8f,.0f,di));}
    else{ // Rahmen auf Gehrung
      bool quer=(u<gu0&&hw-a>(u-U0)*.8f)||(u>gu1&&hw-a>(U1-u)*.9f);float g=quer?maser(vv,u*.9f,51,0):maser(u,(hw-a)*.9f,53,0);
      float t=quer?(u<gu0?.80f:.62f):.70f;t+=.10f*g+.20f*ss(1.0f,.45f,dr)-.26f*ss(-.9f,-.1f,di);
      q=ramp(HO,t);if(quer&&u<gu0)auf(q,ton(9,.9f),.5f*strich(u-(U0+1.35f),.08f,.13f));
      auf(q,ton(9,.9f),.95f*ss(-.42f,-.16f,di));}
    auf(q,ton(9,.9f),.95f*ss(.42f,.18f,dr));auf(p,q,ss(-.08f,.08f,dr));}
  return u<8?p:nach4(p);}
// ---- geschnitzte Holzkonsole vor dem Balken, a = Abstand von der Mitte
static Pkt konsole(float u,float v,float ph){float a=fabsf(v-8);Pkt p=wand(u,8-a+ph);
  // Umriss: Kopfplatte, Kehle, Volutenkoerper, Spitze
  float w;if(u<2.6f)w=7.3f;else if(u<3.6f)w=6.5f;else if(u<8.6f){float s=(u-3.6f)/5.f;w=6.0f-1.7f*s*s;}else if(u<9.7f)w=5.0f;else{float s=(u-9.7f)/5.5f;w=3.9f*sqrtf(std::max(0.f,1-s*s*.92f));}
  float d=std::min(w-a,15.3f-u);
  auf(p,ton(9,.9f),.55f*ss(1.8f,-.2f,-std::min(w+.2f-a,15.5f-u)));
  if(d<-.1f)return p;Pkt q;float n=a/std::max(w,.5f);
  if(u<2.6f){float g=maser(a+20,u,61,0);q=ramp(HO,.92f+.06f*g-.38f*ss(1.3f,2.5f,u));}
  else if(u<3.6f)q=ramp(HO,.36f);
  else if(u<8.6f){ // Block mit Rosette
    float g=maser(u,a*.9f+3,62,0);float r=hypotf(a,(u-6.0f)*1.05f);q=ramp(HO,.72f+.08f*g-.28f*n*n*n-.20f*ss(7.6f,8.6f,u)+.12f*ss(4.3f,3.7f,u));
    float w8=atan2f(a,u-6.0f),bl=fabsf(sinf(w8*3));if(r<2.35f){q=ramp(HO,.46f+.46f*bl*ss(2.2f,.9f,r));auf(q,ton(9,.9f),.8f*ss(1.95f,2.2f,r));auf(q,ton(13,1.08f),ss(.75f,.5f,r));auf(q,ton(9,.9f),.7f*strich(r-.8f,.10f,.13f));}
    auf(q,ton(9,.9f),.55f*strich(a-(w-1.0f),.09f,.13f));}
  else if(u<9.7f)q=ramp(HO,.88f-.35f*ss(9.0f,9.7f,u)-.12f*n);
  else{float g=maser(u,a*.8f+7,63,0);q=ramp(HO,.76f+.07f*g-.34f*n*n-.16f*ss(9.7f,15.f,u));    // Kehlen
    float k=fabsf(a-1.35f);auf(q,ton(10,.85f),.75f*strich(k,.20f,.18f)*ss(14.2f,13.2f,u)*ss(10.0f,10.7f,u));auf(q,ton(13,1.05f),.4f*strich(k-.42f,.10f,.13f)*ss(14.f,13.f,u)*ss(10.0f,10.7f,u));}
  auf(q,ton(9,.9f),.75f*std::max(strich(u-2.65f,.10f,.14f),std::max(strich(u-8.62f,.10f,.14f),strich(u-9.72f,.10f,.14f))));
  auf(q,ton(9,.9f),.95f*ss(.44f,.18f,d));auf(p,q,ss(-.08f,.08f,d));return p;}
// ---- Tuer (nur Farben 9..d, weil viele Hoehlen dieselben Kacheln nutzen; 1ef bleibt schwarz)
static Pkt tuer(float u,float v,float ph,bool seite=false){float a=fabsf(v-16),s=16-a;Pkt p=wand(u,s+ph);
  const float B=5.6f;if(u<24&&u>=6.0f){ // Gang und Pfosten
    if(s>B){float f=ss(16.f,24.f,u);p=ramp({9,10,11},.95f*f*f);           // Stufen, nach aussen dunkel
      for(float st:{18.6f,21.2f}){auf(p,ton(9,.9f),.75f*strich(u-st,.16f,.16f)*f);auf(p,ton(11,1.05f),.55f*strich(u-st-.42f,.16f,.16f)*f);}
      auf(p,ton(9,.9f),.85f*ss(B+2.6f,B,s));if(u<16)p=ton(9,1.f);}
    else{float g=maser(u,s*.9f+2,71,0);float r=(s-2.6f)/2.8f;p=ramp(HO,.70f+.04f*g-.22f*r*fabsf(r)+.16f*ss(1.2f,.6f,s)-.30f*ss(4.3f,5.4f,s)-.12f*ss(22.6f,23.8f,u));
      auf(p,ton(9,.9f),.55f*strich(s-3.9f,.09f,.13f));auf(p,ton(9,.9f),.95f*std::max(ss(.42f,.18f,s),ss(B-.42f,B-.16f,s)));
      auf(p,ton(9,.9f),.9f*ss(23.5f,23.8f,u));}}
  if(seite&&u<8){float f=fmodf(v,8);p=wand(u,8+std::min(f,8-f));auf(p,ton(9,.9f),.95f*ss(6.9f,7.2f,u));return p;} // Seitlich laeuft der Balken durch
  // Schwelle, leicht gewoelbt vorstehend
  float bog=.045f*a*a*.10f,u0=.35f+bog*1.0f,u1=7.4f+bog*.35f,h=std::min(15.6f-a,std::min(u-u0,u1-u));
  if(u<8.0f){if(u>u1-.05f&&s>B)p=ton(9,1.f);
    if(h<=.1f&&u<u0)auf(p,ton(9,.9f),.5f*ss(.8f,.0f,-h));
    if(h>-.1f){float g=maser(s,u*.8f+4,73,0);bool ob=u>3.0f+bog;Pkt q=ramp(HO,(ob?.84f:.56f)+.08f*g+.16f*ss(u0+1.0f,u0+.4f,u)*0+.14f*(ob?ss(3.9f+bog,3.2f+bog,u):0)-.22f*(ob?ss(6.0f,7.4f,u):0)-.16f*(ob?0:ss(1.6f,.4f,u-u0)));
      auf(q,ton(9,.9f),.75f*strich(u-3.0f-bog,.10f,.14f));auf(q,ton(9,.9f),.65f*ss(.26f,.08f,fabsf(a-5.4f)));auf(q,ton(13,1.06f),.35f*strich(a-5.8f,.12f,.14f));
      auf(q,ton(9,.9f),.95f*ss(.44f,.18f,h));auf(p,q,ss(-.08f,.08f,h));}}
  return p;}
// ---- aufgesprengter Putz: Fleck mit freiliegenden Ziegeln, davon ausgehende Spruenge
struct Riss{float u,v,ru,rv;int s;};
static void loch(Pkt&p,float u,float v,const Riss&R){float x=(u-R.u)/R.ru,y=(v-R.v)/R.rv,w=atan2f(y,x);float r=hypotf(x,y)*(1+.30f*(rau(cosf(w)*1.5f+10,sinf(w)*1.5f+10,0,0,R.s)-.5f)*2+.24f*(rau(cosf(w)*4+30,sinf(w)*4+30,0,0,R.s+1)-.5f)*2);float mi=std::min(R.ru,R.rv),d=(1-r)*mi;
  auf(p,ton(13,1.1f),.55f*ss(.75f,.2f,-d)*(d<0));if(d<-.1f)return;
  float zu=u-floorf(u/2.7f)*2.7f;int z=(int)floorf(u/2.7f);float zv=v+(z&1?2.6f:0);zv-=floorf(zv/5.2f)*5.2f;float n=fbm(v,u,0,0,R.s+3)-.5f;
  Pkt q=ramp({9,10,11,12},.50f+.30f*n+.16f*(hsh(z,(int)floorf((v+(z&1?2.6f:0))/5.2f),R.s)-.5f)*2+.14f*ss(.9f,.4f,zu));
  auf(q,ton(9,.95f),.85f*std::max(ss(.36f,.12f,std::min(zu,2.7f-zu)),ss(.36f,.12f,std::min(zv,5.2f-zv))));
  auf(q,ton(9,.9f),.60f*ss(1.1f,.1f,d));auf(q,ton(9,.9f),.95f*ss(.36f,.12f,d));auf(p,q,ss(-.08f,.08f,d));}
static void sprung(Pkt&p,float u,float v,std::initializer_list<P2>K,float b){u+=.9f*(rau(v*.9f,u*.9f,0,0,201)-.5f);v+=1.2f*(rau(u*.9f,v*.9f,0,0,202)-.5f);b*=1.5f;float d=9,l=0;int n=(int)K.size();auto k=K.begin();for(int i=0;i+1<n;i++){float e=strecke(u,v,k[i].x,k[i].y,k[i+1].x,k[i+1].y);float br=b*(1-.75f*(i+.5f)/(n-1));e-=br;if(e<d)d=e;}(void)l;
  auf(p,ton(13,1.05f),.16f*ss(.4f,.15f,d));auf(p,ton(9,.9f),.92f*ss(.14f,-.06f,d));}
static Pkt rissklein(float u,float v,float ph){Pkt p=wand(u,v+ph);
  sprung(p,u,v,{{14.0f,8.4f},{16.2f,7.6f},{18.0f,8.9f},{20.2f,7.7f},{21.6f,6.4f},{23.4f,6.2f}},.46f);sprung(p,u,v,{{18.0f,8.9f},{19.6f,10.3f},{20.6f,12.6f},{22.4f,13.2f}},.24f);
  sprung(p,u,v,{{13.4f,5.0f},{15.6f,3.8f},{16.9f,2.2f},{18.6f,2.0f}},.17f);sprung(p,u,v,{{10.0f,5.6f},{9.4f,3.6f},{10.2f,1.6f}},.13f);sprung(p,u,v,{{10.6f,11.4f},{9.6f,13.2f},{10.3f,14.8f}},.13f);
  loch(p,u,v,{12.2f,8.2f,3.3f,5.4f,81});return p;}
static Pkt rissseite(float u,float v){Pkt p=wand(u,v+8); // Ergaenzung oben/unten, 8 hoch
  sprung(p,u,v,{{14.4f,4.2f},{16.6f,4.7f},{18.6f,3.6f},{20.8f,4.6f},{23.4f,3.8f}},.40f);sprung(p,u,v,{{18.6f,3.6f},{19.6f,2.0f},{21.0f,1.4f}},.18f);loch(p,u,v,{12.2f,4.1f,3.0f,3.0f,93});return p;}
static Pkt rissbalken(float u,float v){Pkt p=wand(u,v);sprung(p,u,v,{{8.0f,5.4f},{6.4f,4.8f},{5.0f,5.7f},{3.4f,4.8f},{1.6f,5.2f}},.34f);sprung(p,u,v,{{5.2f,5.5f},{4.6f,3.8f},{3.4f,2.8f}},.18f);return p;}
// ---- Gefaesse: X quer, Y hoch ab Standflaeche
static void gefaess(Pkt&p,float X,float Y,float h,const std::function<float(float)>&prof,Reihe far,float t0,float lipp=.34f){
  float w=prof(cl(Y/h,0,1));float b0=prof(0),rm=prof(1);float n=X/std::max(w,.2f),bg=std::max(0.f,1-(X/b0)*(X/b0));float un=Y+.26f*b0*sqrtf(bg)*(fabsf(X)<b0),ob=h-Y,d=std::min(w-fabsf(X),un);
  float e=hypotf(X/rm,(Y-h)/(rm*lipp));float de=(1-e)*rm*.6f;d=Y>h?de:std::max(std::min(d,ob+9),de);if(d<-.1f)return;
  Pkt q=ramp(far,t0+.26f-.62f*n*n-.12f*ss(h*.45f,0,Y)+.22f*ss(.34f,.05f,hypotf(n+.0f,(Y/h-.62f)*1.7f)));
  if(e<1.0f){q=ramp(far,t0+.38f);auf(q,ton(1,.8f),.95f*ss(.80f,.62f,e));}
  auf(q,ton(1,.85f),.95f*ss(.36f,.12f,d));auf(p,q,ss(-.08f,.08f,d));}
static float krugp(float t){return t<.62f?1.75f+1.35f*sinf(3.1416f*(t/.62f)*.86f+.12f):mixf(1.75f+1.35f*sinf(3.1416f*.86f+.12f),1.75f,ss(.62f,1.f,t))-.62f*exp(-powf((t-.82f)/.09f,2));}
static float becherp(float t){return 1.55f+.45f*t;}
static float schalep(float t){return 1.3f+1.75f*sqrtf(cl(t,0,1));}
// ---- Geschirrregal 48x32, Mitte alle 16 Punkte gespiegelt
static Pkt geschirr(float x,float y){float s=std::min(x,48-x),m=s<8?s-16:fabsf(remainderf(x-8,16)),L=s<8?s:8+m; // L: 0..16 vom Rand bzw. in der Mitte
  float K=m-4;Pkt p=rand2(y,s);
  if(y>=27)auf(p,ton(9,.8f),.75f*ss(32.f,29.5f,y)*ss(.0f,1.5f,s));
  auf(p,ton(9,.85f),.45f*ss(6.6f,8.6f,y)*ss(.0f,1.f,s)*(y<9));
  if(s>.2f&&y>8.6f){
    brett(p,L,y,s<8?.1f:-9,8.8f,99,15.0f,.86f,true,101,16);auf(p,ton(1,.85f),.42f*strich(y-11.9f,.09f,.13f)*(s>.6f));
    auf(p,ton(1,.85f),.30f*ss(1.6f,.6f,hypotf(fabsf(K)*.55f,(y-12.7f)*1.4f))*(s>8));
    if(s>.2f){ // Korpus
      if(y>17&&y<31){Pkt q=ramp({1,2},.30f+.55f*ss(17.2f,22.5f,y)*(y<23)+.5f*ss(24,28,y)*(y>=23));auf(p,q,1);auf(p,ton(1,.8f),.7f*ss(4.6f,3.0f,s));
        if(s>8){ // Schalen und Becher
          gefaess(p,K,21.8f-y,2.5f,schalep,{1,2,3,4,5},.62f,.30f);
          gefaess(p,K,28.0f-y,2.3f,becherp,{1,2,3,4,5,6},.66f,.34f);}
        else if(s>3){gefaess(p,s-5.7f,21.9f-y,2.9f,becherp,{1,7,3,5},.52f,.34f);gefaess(p,s-5.7f,28.0f-y,2.6f,becherp,{1,2,3,4,5},.60f,.34f);}
        brett(p,L,y,-9,21.9f,99,23.7f,.70f,true,103,16);brett(p,L,y,-9,28.0f,99,30.0f,.60f,true,104,16);}
      brett(p,L,y,s<8?.2f:-9,15.0f,99,17.2f,.60f,true,102,16);
      if(s<3.4f)brett(p,s,y,.2f,17.0f,3.4f,31.2f,.66f,false,105);}}
  // Kruege und Leuchter obenauf
  if(s>8){float h=fabsf(hypotf((fabsf(K)-2.35f)*1.1f,(y-6.0f)*.85f)-1.1f);if(fabsf(K)>2.3f){auf(p,ton(1,.85f),ss(.58f,.40f,h));auf(p,ton(4,1.f),ss(.32f,.14f,h));}
    float gr=0;(void)gr;gefaess(p,K,12.4f-y,9.0f,krugp,{1,2,3,4,5,6},.60f,.36f);
    float w=krugp(cl((12.4f-y)/9.f,0,1));if(fabsf(K)<w-.3f){auf(p,ton(7,1.05f),.85f*strich(y-7.6f-.10f*K*K*.5f,.34f,.14f));auf(p,ton(6,1.05f),.6f*strich(y-6.6f-.05f*K*K,.12f,.14f));}}
  else{float X=s-4.4f; // Kerze auf Leuchter
    gefaess(p,X,13.0f-y,1.0f,[](float t){return 1.5f+.9f*t;},{1,2,3,5},.6f,.32f);
    float d=std::min(1.0f-fabsf(X),std::min(y-4.4f,12.0f-y));if(d>-.1f){Pkt q=ramp({4,6,8},.75f-.55f*X*X-.35f*ss(8.f,12.f,y));auf(q,ton(1,.85f),.9f*ss(.30f,.10f,d));auf(p,q,ss(-.08f,.08f,d));}
    float fy=y-2.9f,fw=.85f*sqrtf(std::max(0.f,1-powf((fy-.25f)/1.7f,2)))*(fy<.2f?.55f+.45f*(fy+1.5f)/1.7f:1);float fd=fw-fabsf(X);auf(p,ton(5,1.2f),.45f*ss(3.6f,.6f,hypotf(X,fy)));if(fabsf(fy-.25f)<1.7f){auf(p,ton(3,1.7f),ss(-.05f,.14f,fd));auf(p,ton(8,.98f),ss(.28f,.5f,fd)*ss(-1.f,.4f,fy));}}
  return p;}
// ---- gemauerter Kamin 32x32
static Pkt stein(float g,float t){return ramp({1,2,4,6},t+g);}
static Pkt kamin(float x,float y){float a=fabsf(x-16),s=16-a;Pkt p=rand2(y,s);auf(p,ton(9,.85f),.7f*(y>24)*ss(32,30,y));
  if(s<.15f)return p;const float cy=15.5f;float R=hypotf(a,y-cy),in=8.0f;bool bogen=y<cy;
  float r=bogen?R:a;float n=fbm(a*.9f,y*.9f,0,0,111)-.5f;
  if(r<in&&y<29.5f){ // Feuerraum
    p=ramp({1,2},.10f+.35f*ss(20,29,y));
    {float zy=y-floorf(y/2.6f)*2.6f;int z=(int)floorf(y/2.6f);float zx=a+(z&1?0:2.4f);zx-=floorf(zx/4.8f)*4.8f;auf(p,ton(2,.85f),.35f*ss(.15f,.4f,std::min(std::min(zy,2.6f-zy),std::min(zx,4.8f-zx))));}
    float gl=ss(9.f,1.f,hypotf(a*.9f,(y-28.f)));auf(p,ramp({7,3},.5f,1.25f),.70f*gl);
    if(y>26.6f){Pkt b=stein(.3f*n,.36f);auf(p,b,.6f*(y>27.4f));}
    // Scheite und Glut
    for(int i=0;i<2;i++){float d=i?strecke(a,y,-1,28.6f,5.6f,27.0f)-.95f:strecke(a,y,1.2f,26.8f,5.2f,28.7f)-.95f;if(d<.3f){Pkt q=ramp({1,2,3},.50f-.35f*d+.15f*maser(a,y,113,0));auf(q,ramp({7,3},.6f,1.6f),.55f*ss(3.2f,.6f,a));auf(q,ton(1,.8f),.95f*ss(-.12f,.10f,d));auf(p,q,ss(.32f,.2f,d));}}
    {float fl=0;for(int i=0;i<3;i++){float fx=a-i*2.1f,hh=3.6f-1.05f*i,fy=(28.2f-y)/hh;if(fy>0&&fy<1){float w=(1.15f-.15f*i)*powf(1-fy,.8f)*(.75f+.7f*fy)*1.05f;fl=std::max(fl,ss(-.1f,.45f,w-fabsf(fx+.25f*sinf(fy*4)*(i>0))));}}auf(p,ton(3,1.7f),fl);auf(p,ton(5,1.2f),.9f*ss(.55f,1.f,fl));}
    // Stange, Haken, Kessel
    {float d=fabsf(y-13.4f)-.42f;Pkt q=ramp({1,6},.42f-.5f*(y-13.2f));auf(q,ton(1,.7f),.9f*ss(-.18f,.05f,d));auf(p,q,ss(.12f,-.05f,d));}
    {float h=fabsf(hypotf(a,(y-19.0f)*.86f)-3.9f);if(y<19.4f){auf(p,ton(1,.7f),ss(.62f,.45f,h));auf(p,ramp({1,6},.62f),ss(.34f,.16f,h));}float k=std::max(a-.30f,fabsf(y-14.4f)-1.3f);auf(p,ton(1,.7f),ss(.3f,.12f,k));auf(p,ramp({1,6},.6f),ss(.08f,-.1f,k));}
    {float yy=(y-22.0f)/3.9f,w=4.9f*sqrtf(std::max(0.f,1-yy*yy));float d=y<19.4f?-1:w-a;if(y>19.3f&&d>-.1f){float nn=a/4.9f;Pkt q=ramp({1,6},.40f-.36f*nn*nn-.10f*yy+.30f*ss(.40f,.10f,hypotf(nn-.38f,yy+.15f)));auf(q,ramp({7,3},.4f,1.4f),.40f*ss(.45f,1.f,yy)*ss(1.f,.3f,nn));auf(q,ton(1,.7f),.95f*ss(.42f,.16f,d));auf(p,q,ss(-.08f,.08f,d));}
     float e=hypotf(a/4.7f,(y-19.5f)/1.45f),de=(1-e)*1.45f;if(de>-.1f){Pkt q=ramp({1,6},.62f);auf(q,ton(1,.7f),ss(.90f,.76f,e)*.9f);auf(q,ton(3,1.05f),ss(.74f,.64f,hypotf(a/4.7f,(y-19.8f)/1.45f)));auf(q,ton(5,1.0f),.5f*ss(.3f,.15f,hypotf((a-1.4f)/2,(y-19.7f)/.6f)));auf(q,ton(1,.7f),.95f*ss(.26f,.08f,de));auf(p,q,ss(-.08f,.08f,de));}}
    auf(p,ton(1,.75f),.75f*ss(1.8f,.1f,in-r));}
  else{float t=.62f,fu=9;
    if(r<12.2f&&(bogen||a<12.2f)&&y<29.6f){ // Gewoelbesteine und Pfeiler
      if(bogen){float w=atan2f(a,cy-y);const float D=3.1416f/2/4.5f;float k=w/D+.5f;int i=(int)floorf(k);k-=i;fu=std::min(std::min(k,1-k)*D*R,std::min(r-in,12.2f-r));t=.74f+.12f*(hsh(i,3,115)-.5f)*2;}
      else{float z=(y-cy)/3.6f;int i=(int)floorf(z);z-=i;fu=std::min(std::min(z,1-z)*3.6f,std::min(r-in,12.2f-r));t=.70f+.12f*(hsh(i,5,116)-.5f)*2;}
      t+=.12f*ss(12.f,10.f,r)*0;}
    else if(y>=29.6f){float k=fmodf(a+2.6f,5.2f);fu=std::min(std::min(k,5.2f-k),std::min(y-29.6f,31.7f-y));t=.66f;}   // Herdplatte
    else{int z=(int)floorf((y+.2f)/3.4f);float zy=y+.2f-z*3.4f,q=a+(z&1?3.1f:0);int i=(int)floorf(q/6.2f);q-=i*6.2f;fu=std::min(std::min(zy,3.4f-zy),std::min(q,6.2f-q));if(r<13.2f)fu=std::min(fu,r-12.2f);t=.52f+.15f*(hsh(i,z,117)-.5f)*2;
      Pkt b=stein(0,0);(void)b;}
    t+=.16f*n;t+=.14f*ss(1.1f,.5f,fu)-.10f*ss(.7f,.35f,fu);
    p=stein(0,t);auf(p,ton(7,1.15f),(r<12.2f?.10f:.30f)*(.5f+n));auf(p,ton(1,.85f),.90f*ss(.40f,.15f,fu));
    if(y<1.8f){p=stein(0,.84f+.1f*n);auf(p,ton(1,.85f),.9f*std::max(ss(.4f,.15f,y),strich(y-1.7f,.12f,.14f)));}
    auf(p,ton(1,.85f),.95f*ss(.42f,.2f,r-in)*(y<29.6f));}
  auf(p,ton(1,.85f),.95f*std::max(ss(.46f,.22f,s),ss(31.4f,31.7f,y)));return p;}
// ---- Buecherregal 48x32: Mitte mit Periode 8, zweite Reihe auch gespiegelt gueltig
struct Buch{float b,h;int c;int zier;};
static void buecher(Pkt&p,float x,float y,float y0,float y1,const Buch*B,int n){ // Reihe steht auf y1
  float X=0;for(int i=0;i<n;i++){float b=B[i].b;if(x>=X&&x<X+b){float o=y1-(y1-y0)*B[i].h,m=(x-X)/b*2-1,d=std::min(std::min(x-X,X+b-x),y-o);if(d<-.05f)return;
      Reihe rot={1,7,7},cr={2,5,6},br={1,2,3},ta={1,3,4},go={2,4,5};const Reihe&f=B[i].c==0?rot:B[i].c==1?cr:B[i].c==2?br:B[i].c==3?ta:go;
      float t=.92f-.50f*m*m-.12f*ss(y1-1.5f,y1,y);Pkt q=ramp(f,t,B[i].c==0?1.18f:1.06f);float v=(y-o)/(y1-o);int zc=B[i].c==1?7:5;
      if(B[i].zier&1)auf(q,ton(zc,1.05f),.9f*std::max(strich(v-.20f,.045f,.03f),strich(v-.80f,.045f,.03f)));
      if(B[i].zier&2)auf(q,ton(zc,1.f),.85f*(fabsf(m)<.62f)*ss(.16f,.12f,fabsf(v-.42f)));
      auf(q,ton(6,1.f),.55f*ss(.75f,.45f,y-o)*ss(.3f,.45f,y-o));auf(q,ton(1,.8f),.92f*ss(.27f,.08f,d));auf(p,q,ss(-.05f,.08f,d));return;}X+=b;}}
static Pkt regal(float x,float y){float s=std::min(x,48-x);bool mi=s>=8;float X=fmodf(x+80,8);Pkt p=ton(1,.85f);
  static const Buch A[]={{1.7f,.92f,0,3},{1.3f,.78f,1,1},{1.6f,.98f,3,0},{1.2f,.84f,0,1},{2.2f,.90f,1,2}},
    C[]={{1.9f,.86f,3,1},{1.4f,.95f,2,1},{1.7f,.80f,1,1},{1.5f,.93f,0,1},{1.5f,.84f,2,0}},
    D[]={{1.5f,.88f,0,1},{1.8f,.96f,2,1},{1.3f,.80f,4,0},{1.9f,.92f,0,2},{1.5f,.85f,3,1}};
  static const Buch RA[]={{1.8f,.86f,2,1},{2.3f,.96f,0,3}},RC[]={{2.2f,.92f,0,2},{1.9f,.82f,4,1}},RD[]={{1.9f,.84f,1,1},{2.2f,.95f,3,0}};
  if(y<8){ // Deckplatte von oben
    float d=std::min(s-.35f,std::min(y,8-y));float g=maser(mi?X:s,y*.9f,121,8);p=ramp({3,4,5},.74f+.16f*g);
    float in=std::min(s-2.2f,std::min(y-1.5f,6.6f-y));if(in>0){p=ramp({4,5,6},.80f+.14f*maser(mi?X:s,y*.8f+5,122,8)-.25f*ss(1.1f,.2f,y-1.5f));auf(p,ton(2,.95f),.35f*strich(y-4.1f,.08f,.13f));}
    auf(p,ton(2,.8f),.75f*ss(.26f,.08f,fabsf(in)));auf(p,ton(5,1.06f),.5f*strich(y-7.1f,.18f,.16f));auf(p,ton(1,.85f),.92f*std::max(ss(.34f,.12f,y),ss(.1f,-.1f,d)));auf(p,ton(1,.85f),.9f*ss(.5f,.25f,s-.2f));return p;}
  if(s<1.0f){return p;}
  p=ramp({1,2},.08f);
  auto reihe=[&](float y0,float y1,const Buch*M,const Buch*R){if(y<y0-.2f||y>y1)return;auf(p,ton(1,.85f),1);auf(p,ton(2,.8f),.30f*ss(y0,y1,y));if(mi)buecher(p,X,y,y0,y1,M,5);else if(s>3.9f)buecher(p,s-3.9f,y,y0,y1,R,2);auf(p,ton(1,.75f),.55f*ss(y0+1.7f,y0,y));if(s<8)auf(p,ton(1,.75f),.45f*ss(5.2f,3.8f,s));};
  reihe(10.0f,15.7f,A,RA);reihe(17.7f,23.0f,C,RC);reihe(24.9f,28.4f,D,RD);
  float L=mi?X:s;auto bo=[&](float y0,float y1,float t,int sd){float lo=y-y0,un=y1-y,d=std::min(lo,un);if(d<-.1f)return;Pkt q=ramp(HU,t+.07f*maser(L,y,sd,8)+.22f*ss(.8f,.4f,lo)-.18f*ss(.8f,.3f,un));auf(q,ton(1,.85f),.9f*ss(.32f,.12f,d));auf(p,q,ss(-.08f,.08f,d));};
  bo(15.7f,17.7f,.64f,124);bo(23.0f,24.9f,.60f,125);bo(28.4f,31.0f,.50f,126);
  if(s<3.9f)brett(p,s,y,1.0f,9.6f,3.9f,31.0f,.64f,false,127);
  if(y<10.3f){Pkt q=ramp(HU,.74f+.07f*maser(L,y,123,8)-.34f*ss(8.6f,10.2f,y));auf(q,ton(1,.85f),.9f*std::max(ss(9.95f,10.2f,y),ss(.5f,.25f,s-.7f)));auf(p,q,1);}
  auf(p,ton(1,.8f),ss(30.8f,31.1f,y));return p;}
// ---- Wandnische 32x16 (Wand 8..24): Rahmen, roter Stoff, Kanne und Becher
static Pkt nische(float x,float y){float a=fabsf(x-16),u=y+8;Pkt p=wand(u,16-a);float hw=13.3f-2.7f*(y-.4f)/15.f,d=std::min(hw-a,std::min(y-.3f,15.4f-y));
  auf(p,ton(9,.85f),.5f*ss(1.3f,-.1f,-std::min(hw+.2f-a,15.6f-y))*(y>.3f));if(d<-.1f)return p;
  float iw=hw-2.7f,di=std::min(iw-a,std::min(y-2.9f,12.7f-y));Pkt q;
  if(di>0){float f=sinf(a*1.75f+.5f)*.5f+.5f;q=ramp({1,7},.62f+.38f*f,1.f);auf(q,ton(1,.8f),.75f*ss(3.2f,.2f,y-2.9f));auf(q,ton(1,.8f),.55f*ss(1.6f,0,iw-a));
    if(y>11.0f){q=ramp({2,3,4},.55f+.25f*maser(a,y,131,0));auf(q,ton(1,.85f),.7f*strich(y-11.05f,.12f,.14f));}
    auf(q,ton(1,.8f),.4f*ss(1.5f,.5f,hypotf((a-5.6f)*.5f,(y-11.7f)*1.6f)));
    {float h=fabsf(hypotf(a-2.9f,(y-7.6f)*.9f)-1.2f);if(a>2.5f){auf(q,ton(1,.85f),ss(.52f,.36f,h));auf(q,ton(5,1.f),ss(.28f,.12f,h));}}
    gefaess(q,a,11.8f-y,6.6f,[](float t){return .88f*krugp(t);},{2,4,5,6,8},.50f,.34f);
    if(a<2.2f)auf(q,ton(7,1.05f),.85f*strich(y-8.5f-.05f*a*a,.28f,.14f));
    gefaess(q,a-6.2f,11.9f-y,2.8f,becherp,{1,2,3,4,5},.66f,.34f);
    auf(q,ton(1,.85f),.9f*ss(.3f,.05f,di));}
  else{bool quer=(y<2.9f&&hw-a>(y-.3f))||(y>12.7f&&hw-a>(15.4f-y));float g=quer?maser(a+8,y,132,0):maser(y,hw-a,133,0);float t=(quer?(y<3?.80f:.70f):.62f)+.09f*g+.18f*ss(1.f,.5f,d)-.22f*ss(-.9f,-.1f,di);q=ramp(HU,t);auf(q,ton(1,.85f),.9f*ss(-.4f,-.15f,di));
    float e=fabsf((hw-a)-(y<8?(y-.3f):(15.4f-y)))*.7f;if(y<3||y>12.6f)auf(q,ton(1,.85f),.6f*ss(.26f,.08f,e));}
  auf(q,ton(1,.85f),.95f*ss(.42f,.18f,d));auf(p,q,ss(-.08f,.08f,d));return p;}
// ---- Gatterkiste 16x16: offener Lattenkasten mit Griffbuegel
static Pkt kiste(float x,float y){float a=fabsf(x-8);Pkt p=frei();float da=std::min(7.75f-a,std::min(y-.3f,15.7f-y));schattig(p,1,.75f*ss(-.3f,.3f,da));
  if(a<7.6f&&y>.4f&&y<15.4f){
    if(y<8.2f){p=ramp({1,2},.22f+.3f*ss(2,8,y));auf(p,ton(1,.8f),.6f*ss(4.5f,1.5f,y));
      auto H=[&](float y0,float y1,float t,int s){brett(p,8-a,y,.4f,y0,99,y1,t,true,s,0);};
      H(.5f,2.7f,.86f,141);H(6.3f,8.4f,.92f,142);for(float q:{6.4f,3.5f}){brett(p,q+1.1f-a,y,0,q>5?.5f:1.9f,2.2f,8.2f,q>5?.88f:.74f,false,143);}
      float h=std::max(fabsf(rund2(a,y-5.2f,1.9f,2.6f,1.7f)+.0f)-.0f,y-6.3f);if(y<6.6f){auf(p,ton(1,.85f),ss(.66f,.5f,h));auf(p,ton(6,1.05f),ss(.40f,.22f,h));}}
    else{p=ramp({1,2},.15f);for(int i=0;i<3;i++){float c=i*2.62f;float l=fabsf(a-c);if(l<1.12f)brett(p,a-c+1.1f,y,0,8.4f,2.2f,15.3f,.56f+.05f*hsh(i,2,144),false,145+i);}
      brett(p,8-a,y,.4f,8.2f,99,9.9f,.74f,true,148,0);brett(p,8-a,y,.4f,12.9f,99,15.2f,.60f,true,149,0);if(a>5.3f)brett(p,7.6f-a,y,0,8.2f,2.2f,15.2f,.68f,false,150);
      for(float ny:{9.1f,14.0f}){float n=hypotf(a-6.5f,y-ny);auf(p,ton(1,.85f),.85f*ss(.46f,.26f,n));auf(p,ton(5,1.1f),.7f*ss(.2f,.06f,n));}}}
  auf(p,ton(1,.85f),.92f*ss(.42f,.2f,std::min(7.7f-a,std::min(y-.35f,15.5f-y)))*(da>-.1f));return p;}
int main(int,char**o){
  std::vector<Bild>B={
   {"fensterunten",4,3,[](float x,float y){return fenster(24-y,x,0);}},{"fensterseite",3,4,[](float x,float y){return fenster(x,y,8);}},
   {"konsole",2,2,[](float x,float y){return konsole(y,x,0);}},{"konsoleseite",2,2,[](float x,float y){return konsole(x,y,8);}},
   {"tuerunten",4,3,[](float x,float y){return tuer(24-y,x,0);}},{"tuerseite",3,4,[](float x,float y){return tuer(24-x,y,8,true);}},
   {"rissunten",2,2,[](float x,float y){return rissklein(24-y,x,8);}},{"rissseite",2,2,[](float x,float y){return rissklein(8+x,y,0);}},
   {"rissrand",2,1,[](float x,float y){return rissseite(24-x,y);}},{"rissbalken",1,1,[](float x,float y){return rissbalken(8-x,y);}},
   {"geschirr",6,4,geschirr},{"kamin",4,4,kamin},{"regal",6,4,regal},{"nische",4,2,nische},{"wt_kiste",2,2,kiste},
   {"wt_schraeg",5,1,[](float x,float y){float u=x+y-8;Pkt p;if(u<0)return ton(9,.95f);if(u>=32){p=frei();schattig(p,9,.5f*ss(34,32,u));return p;}return x<32?rand2(u,2*x):wand(u,2*x);}},
   {"winkel",4,4,[](float x,float y){return ecke(32-x,32-y,true);}}};
  schreibe(B,o[1]);}
