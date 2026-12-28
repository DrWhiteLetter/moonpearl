// Bett, Theke mit Flaschen, Truhe (zu und offen), Tontopf, Lattenkiste, Baumstumpf-Hocker
#include "haus.h"
static float zyl(V p,float r,float y0,float y1,float k){float d=hypotf(p.x,p.z)-r+k,h=fabsf(p.y-(y0+y1)*.5f)-(y1-y0)*.5f+k;return std::min(std::max(d,h),0.f)+hypotf(std::max(d,0.f),std::max(h,0.f))-k;}
static float kasten(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
static Pkt ueber(const Pkt&o,const Pkt&un){Pkt p=o;for(int i=0;i<16;i++)p.g[i]+=o.boden*un.g[i];p.boden=o.boden*un.boden;return p;}
// ---- Bett 32x40, Farbreihe 5 (1 dunkel; 2,3,4 Holz; 7,6,8 Stoff). Decke laengs periodisch: 8 Bildpunkte = PZ
static const float KB=.92f,SB=.7956f,PZ=8/SB,Z0=-10.28f;
static void naht(float x,float z,float&dx,float&dz){dx=fabsf(remainderf(fabsf(x)-2.9f,5.8f));dz=fabsf(remainderf(z-Z0,PZ*.5f));}
static float decke(V p){float dx,dz;naht(p.x,p.z,dx,dz);float d=-log(expf(-2.2f*dx)+expf(-2.2f*dz))/2.2f;float h=1.25f*(1-expf(-.75f*std::max(d,0.f)));
  float w=rau(fabsf(p.x)*.7f,(p.z-Z0)/PZ*8,0,8,61)-.5f;V q{fabsf(p.x),p.y,0};
  return (kasten(q,{0,2.6f,0},{14.0f,3.1f,1e3f},2.3f)-h-.16f*w)*.8f;}
static float bogen(float x,float a,float b){float t=cl(fabsf(x)/12.6f,0,1);return a+b*(.5f+.5f*cosf(t*3.1416f));}
static float brett(V p,float z,float a,float b,float unten){float o=bogen(p.x,a,b);float d=std::max(std::max(fabsf(p.x)-13.6f,(p.y-o)*.9f),std::max(unten-p.y,fabsf(p.z-z)-.62f));
  float l=std::max(std::max(fabsf(p.x)-13.6f,fabsf(p.y-o+.1f)*.9f-.42f),fabsf(p.z-z)-.95f)-.05f;return std::min(d,l);}
static float pfosten(V s,float z,float h){float d=kasten(s,{14.0f,h*.5f-.5f,z},{1.25f,h*.5f,1.05f},.35f);d=std::min(d,kasten(s,{14.0f,h-.45f,z},{1.45f,.45f,1.25f},.4f));return d;}
static Tr bett(V p){Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};
  u(t,brett(p,-17.1f,6.9f,1.7f,0),1);u(t,pfosten(s,-16.9f,8.7f),1);
  u(t,kasten(p,{0,3.0f,-13},{13.6f,3.0f,4.2f},1.2f),4);
  {V q=p-V{0,7.0f,-14.0f};float k=1-.10f*cl(fabsf(q.x)/9,0,1)*cl(fabsf(q.z)/2.6f,0,1);float w=.22f*(rau(fabsf(p.x)*.5f,p.z*.8f,0,0,5)-.5f);u(t,(kasten(q*(1/k),{0,0,0},{9.6f,1.9f,2.9f},1.8f)*k-w-.45f*(1-ss(0,5.f,fabsf(q.x)))*(-.5f))*.85f,5);}
  {float w=.3f*(rau(fabsf(p.x)*.35f,2,0,0,8)-.5f);u(t,kasten(p-V{0,w*.4f,w},{0,4.2f,-11.55f},{14.9f,3.1f,1.05f},.95f)*.9f,6);}
  if(p.z>-11.4f&&p.z<24)u(t,std::max(decke(p),p.z-21.5f),2);
  // Fussteil mit geschnitztem Faecher
  float f=brett(p,22.7f,5.7f,2.0f,1.0f);if(p.z>22.9f){float r=hypotf(p.x,p.y-1.6f),w=atan2f(fabsf(p.x),p.y-1.6f);float fa=fabsf(remainderf(w,.449f))*r;f+=.16f*ss(.30f,.08f,fa)*ss(1.0f,1.3f,r)*ss(3.6f,3.3f,r)+.16f*strich(r-3.75f,.16f,.12f)*ss(1.4f,1.7f,p.y);}
  u(t,f,1);u(t,pfosten(s,22.6f,8.0f),1);return t;}
static Tr nurdecke(V p){Tr t{1e9f,0};u(t,decke(p),2);return t;}
static Pkt bettf(int m,V p,V n,float l,float gl){float X=fabsf(p.x);
  if(m==1){bool pf=X>12.7f;float g=pf?maser(p.y*2+3,X*1.6f+p.z,9):maser(X,p.y*1.5f+p.z,14);Pkt q=ramp({1,2,3,4},.20f+.84f*l+.055f*g,1.02f);auf(q,ton(4,1.12f),.35f*ss(.8f,1.f,n.y)+.3f*gl);
    if(!pf&&p.z>22.9f){float r=hypotf(p.x,p.y-1.6f),w=atan2f(X,p.y-1.6f);float fa=fabsf(remainderf(w,.449f))*r;auf(q,ton(1,1.f),.60f*std::max(ss(.26f,.06f,fa)*ss(1.0f,1.3f,r)*ss(3.6f,3.3f,r),strich(r-3.75f,.12f,.12f)*ss(1.3f,1.6f,p.y)));auf(q,ton(1,1.f),.5f*strich(p.y-bogen(p.x,5.7f,2.f)+.75f,.10f,.12f));auf(q,ton(2,1.f),.8f*ss(1.0f,.8f,r));}
    return q;}
  if(m==2){float dx,dz;naht(p.x,p.z,dx,dz);float d=std::min(dx,dz);Pkt q=ramp({7,6,8},-.22f+.98f*l,1.02f);auf(q,ton(7,.72f),.80f*ss(.42f,.08f,d));auf(q,ton(7,.72f),.65f*ss(13.2f,15.0f,X));return q;}
  if(m==4){Pkt q=ramp({7,6,8},.05f+.75f*l,1.0f);return q;}
  if(m==5){float a=X/9.6f,b=(p.z+14.f)/2.9f;Pkt q=ramp({7,6,8},.02f+.86f*l-.22f*ss(.1f,1.f,b)-.10f*ss(.7f,1.f,a),1.02f);float f=fabsf(b*2.2f-.8f*(a-.5f)+.5f);auf(q,ton(7,.95f),.45f*ss(.30f,.08f,f)*ss(.45f,.6f,a)*ss(.98f,.8f,a));auf(q,ton(7,.95f),.35f*ss(.26f,.08f,fabsf(b*2.2f+.35f*a+.6f))*ss(.62f,.5f,a)*ss(.1f,.25f,a));return q;}
  Pkt q=ramp({7,6,8},-.02f+.92f*l,1.03f);auf(q,ton(7,.85f),.4f*ss(13.6f,15.f,X));return q;}
// ---- Theke, Platte Farbreihe 3 (1 dunkel, 5 rotbraun, 7 Holzkante), Front Farbreihe 5
static Pkt platte(float e,float x,float y){Pkt p;  // e = Abstand vom Rand
  float n=fbm(x*.5f,y*.9f,4,0,71)-.5f,f=rau(x*1.f,y*5,8,0,72)-.5f;
  if(e<2.05f){p=ton(7,1.02f+.16f*ss(.9f,.6f,fabsf(e-1.25f))+.12f*f);auf(p,ton(5,.9f),.5f*ss(1.55f,2.0f,e));auf(p,ton(1,.95f),.92f*ss(.70f,.45f,e));}
  else{p=ton(5,1.03f+.12f*n+.07f*f);auf(p,ton(7,.95f),.10f+.10f*n);auf(p,ton(1,1.f),.42f*ss(3.0f,2.1f,e));}
  auf(p,ton(1,1.f),.75f*strich(e-2.1f,.12f,.14f));return p;}
static const float YK=14.6f; // Unterkante Platte
static Pkt theke(float x,float y){Pkt p;float ux=x; // linkes Ende, nach rechts Periode 8
  float xx=fmodf(x,8);
  if(y<YK){float e=std::min(ux,std::min(y,YK-y+.55f));return platte(e,xx,y);}
  if(y<16){float v=y-YK;p=ton(7,.80f-.18f*v);auf(p,ton(1,.95f),std::max(ss(.85f,1.15f,v),.9f*ss(.7f,.45f,ux)));auf(p,ton(1,.95f),.55f*ss(.25f,.0f,v));return p;}
  float v=y-16;p=frei();schattig(p,1,.94f*ss(8.3f,7.3f,v)*ss(0,.8f,ux));
  if(v<7.05f&&ux>.55f){float k=ux<8?ux-.0f:xx;float a=fabsf(xx-4),h=v-3.85f;float g=maser(xx,v*1.3f,23,8);float r=rund2(xx-4,h,3.05f,1.95f,.35f); // Kassette
    p=ramp({2,3,4},.42f+.12f*g-.10f*v/7,1.f);
    if(r<0){float i=-r;p=ramp({2,3},.48f+.35f*g-.25f*ss(1.2f,.2f,h+2.f),1.f);float ob=h<0&&fabsf(h)-1.95f>a-3.05f?1:0,un=h>0&&fabsf(h)-1.95f>a-3.05f?1:0;float b=ss(.62f,.45f,i);auf(p,ob?ton(1,1.f):un?ton(4,1.08f):ton(2,.8f),b*(ob?.85f:.8f));
      if(i>1.0f){p=ramp({2,3,4},.50f+.12f*g,1.f);auf(p,ton(4,1.1f),.7f*ss(1.35f,1.1f,i)*(h<0));auf(p,ton(1,1.f),.45f*ss(1.3f,1.05f,i)*(h>0));}}
    auf(p,ton(1,1.f),.60f*strich(r,.07f,.12f));
    auf(p,ton(4,1.1f),.55f*strich(v-6.15f,.10f,.14f));auf(p,ton(1,1.f),.55f*strich(v-5.95f,.06f,.10f));
    auf(p,ton(1,1.f),.72f*ss(1.5f,.2f,v));(void)k;
    auf(p,ton(1,.95f),.92f*std::max(ss(6.65f,6.9f,v),ss(1.1f,.85f,ux)));}
  return p;}
static Pkt thekev(float x,float y){float s=fabsf(y-4);return platte(x,s,x+20);}
static Tr flasche(V p){Tr t{1e9f,0};float r=hypotf(p.x,p.z);auto pr=[](float y){float a=2.55f;a=mixf(a,1.0f,ss(6.2f,9.6f,y));a+=.25f*ss(.35f,.1f,fabsf(y-12.4f));return a;};
  float d=std::max((r-pr(p.y))*.8f,std::max(-p.y,p.y-12.8f));u(t,d-.12f,1);u(t,zyl(p,.72f,12.f,14.2f,.25f),2);return t;}
static Pkt flaschef(int m,V p,V n,float l,float gl){
  if(m==2)return ramp({1,7,6},.25f+.70f*l,1.05f);
  float f=8.2f;bool voll=p.y<f;Pkt q=voll?ramp({5,7,6},.05f+1.0f*l,1.08f):ramp({2,3,4},.20f+.85f*l,1.f);
  if(p.y>2.0f&&p.y<5.4f&&fabsf(p.x)<2.0f&&p.z>0){q=ramp({3,4},.1f+.95f*l,1.04f);auf(q,ton(5,1.f),.8f*ss(.80f,.60f,hypotf(p.x,p.y-3.7f)));}
  auf(q,ton(8,1.f),std::max(.9f*gl,.75f*ss(.42f,.18f,fabsf(p.x+1.15f*(p.y<7?1.f:.42f)))*ss(12.f,11.4f,p.y)*ss(5.3f,5.8f,p.y)*(p.z>0)));
  if(!voll)auf(q,ton(1,1.f),.25f);return q;}
// ---- Truhe: Farbreihe 6 (1 dunkel, 2,3 rot, 6 gold, 4 weiss)
static const float TW=6.9f,TT=4.6f,TH=5.6f;
static float gold(float x,float y0,float g){return x;}
static Tr deckel(V p,bool zu){ // Ursprung hinten unten, y oben, z nach vorn: Halbtonne
  Tr t{1e9f,0};float r=hypotf(p.y*1.12f,p.z-TT)-TT;float d=std::max(std::max(r*.9f,-p.y),fabsf(p.x)-TW);float X=fabsf(p.x);
  if(!zu)d=std::max(d,-std::max(std::max(r+.8f,-p.y-.2f),X-TW+.8f));
  float fu=fabsf(remainderf(atan2f(p.y,p.z-TT)-1.5708f,.62f))*TT;u(t,d+.10f*ss(.25f,.05f,fu)-.08f,1);
  float sch=r-.38f;float b=std::min(fabsf(X-TW+.75f)-.95f,X-1.15f);float h=std::max(std::max(sch*.9f,-r-.3f),std::max(b,-p.y));u(t,h-.08f,3);
  u(t,std::max(std::max(sch*.9f,-r-.5f),std::max(fabsf(p.y-.45f)-.5f,X-TW-.2f))-.08f,3);return t;}
static Tr truhe(V p,bool zu){Tr t{1e9f,0};float X=fabsf(p.x);V s{X,p.y,p.z};
  float k=kasten(p,{0,TH*.5f,0},{TW,TH*.5f,TT},.25f);if(!zu)k=std::max(k,-kasten(p,{0,TH,0},{TW-.95f,TH-1.f,TT-.95f},.2f));u(t,k,2);
  float g=kasten(p,{0,TH*.5f,0},{TW+.3f,TH*.5f,TT+.3f},.3f);float b=std::min(std::min(fabsf(X-TW+.7f)-.95f,fabsf(p.y-.75f)-.75f),zu?1e9f:fabsf(p.y-TH+.4f)-.45f);
  float in=-kasten(p,{0,TH*.5f,0},{TW-.95f,TH+2,TT-.95f},.2f);u(t,std::max(std::max(g,b),in),3);
  V q=p-V{0,TH+.05f,-TT};if(!zu){q=rx(q,1.57f);q.z*=2.0f;q.y*=1.15f;}Tr d=deckel(q,zu);if(!zu)d.d*=.55f;u(t,d.d,d.m==1&&!zu?5:d.m);
  if(zu){u(t,kasten(p,{0,TH-.2f,TT+.5f},{1.75f,1.75f,.55f},.35f),4);}
  else u(t,kasten(p,{0,TH-1.4f,TT+.35f},{1.5f,1.35f,.5f},.3f),4);
  return t;}
static Pkt truhef(int m,V p,V n,float l,float gl,bool zu){float X=fabsf(p.x);
  if(m==1||m==2||m==5){float g=maser(X+3,(p.y+p.z)*1.2f,4);bool innen=!zu&&(m==5||(m==2&&X<TW-.8f&&fabsf(p.z)<TT-.8f));
    if(innen){Pkt q=ramp({1,2,3},.08f+.62f*l+.04f*g,1.f);if(m==2)auf(q,ton(1,.9f),.35f+.55f*ss(TH-.3f,1.8f,p.y));return q;}
    Pkt q=ramp({1,2,3},.22f+.74f*l+.05f*g,1.03f);auf(q,ton(4,1.f),.22f*gl);if(m==2)auf(q,ton(1,1.f),.55f*strich(p.y-3.4f,.08f,.12f)*(p.z>0));return q;}
  Pkt q=ramp({1,6},.18f+.90f*l,1.08f);auf(q,ton(4,1.02f),.55f*gl*gl);
  if(m==4){float y=p.y-(zu?TH-.35f:TH-1.4f);auf(q,ton(1,1.f),.95f*std::max(ss(.52f,.36f,hypotf(p.x,y-.35f)),ss(.30f,.16f,fabsf(p.x))*(y<.35f&&y>-.85f)));}
  else if(m==3&&p.z>TT&&X>TW-1.7f)auf(q,ton(1,1.f),.6f*ss(.34f,.18f,hypotf(X-TW+.7f,p.y-3.2f)));return q;}
// ---- Tontopf: Farbreihe 3 (1 dunkel, 5,7 Ton, 6 heller Glanz)
static float topfr(float y){float t=(y-4.6f)/4.9f;float b=6.2f*sqrtf(std::max(.02f,1-.62f*t*t*(t<0?1.0f:1.15f)));return mixf(b,3.55f,ss(7.6f,9.6f,y));}
static Tr topf(V p){Tr t{1e9f,0};float r=hypotf(p.x,p.z);float R=topfr(p.y);float d=std::max((r-R)*.72f,std::max(-p.y,p.y-10.4f));d=std::max(d,-std::max(r-R+.9f,5.f-p.y));d+=.10f*std::max(ss(.22f,.05f,fabsf(p.y-6.9f)),ss(.22f,.05f,fabsf(p.y-6.1f)));u(t,d-.1f,1);
  float dr=hypotf(r-4.05f,(p.y-10.7f)*1.05f)-.95f;u(t,dr,2);return t;}
static Pkt topff(int m,V p,V n,float l,float gl){float r=hypotf(p.x,p.z);bool in=r<topfr(p.y)-.5f&&n.y>-.5f&&p.y<10.2f&&m==1&&r<3.4f;
  if(in)return ramp({1,5},.55f*ss(6.f,10.4f,p.y)*l+.05f,.9f);
  float g=rau(fabsf(p.x)*.8f,p.y*1.3f+p.z*.3f,0,0,6)-.5f;Pkt q=ramp({1,5,7},.06f+.86f*l+.08f*g,1.06f);auf(q,ton(6,1.02f),.26f*ss(.80f,1.f,l)*(m==2?1.4f:.6f));auf(q,ton(8,1.f),.50f*gl);auf(q,ton(5,.95f),.22f);
  if(m==1)auf(q,ton(1,1.f),.45f*std::max(ss(.20f,.06f,fabsf(p.y-6.9f)),ss(.20f,.06f,fabsf(p.y-6.1f))));return q;}
// ---- Lattenkiste mit Deckel und Seilgriff: Farbreihe 2 (1 dunkel, 2,3,4,5 Holz, 6 Seil)
static const float KW=6.9f,KT=4.9f,KH=7.4f;
static Tr kiste(V p){Tr t{1e9f,0};float X=fabsf(p.x);V s{X,p.y,fabsf(p.z)};
  u(t,kasten(p,{0,KH*.5f,0},{KW-.5f,KH*.5f-.3f,KT-.5f},.1f),5);
  for(float y:{1.35f,3.7f})u(t,kasten(p,{0,y,0},{KW-.15f,.95f,KT-.15f},.2f),1);
  u(t,kasten(s,{KW-.8f,KH*.5f-.6f,KT-.55f},{.95f,KH*.5f-.6f,.8f},.2f),2);
  float x5=2.72f;float br=remainderf(p.x,x5);u(t,fabsf(p.x)<KW+.05f?kasten({br,p.y,p.z},{0,KH-.55f,0},{1.13f,.62f,KT+.25f},.25f)*.9f:1e9f,3); // Deckelbretter
  for(int i=0;i<2;i++)u(t,kasten(p,{0,KH+.15f,i?KT-1.3f:-KT+1.3f},{KW-.1f,.38f,.85f},.2f),6);                 // Querleisten
  {float a=hypotf(p.x,(p.y-4.1f)*1.15f)-2.1f;float d=p.y<4.1f?hypotf(a,p.z-KT-.35f)-.45f:hypotf(X-2.1f,hypotf(p.y-4.1f,p.z-KT-.35f))-.62f;u(t,d*.85f,4);}
  return t;}
static Pkt kistef(int m,V p,V n,float l,float gl){float X=fabsf(p.x);
  if(m==4){float w=p.y<4.1f?atan2f(p.x,4.1f-p.y)*4:0;return ramp({3,6,8},.10f+.60f*l+.14f*sinf(w*2.6f+p.z*3),1.f);}
  if(m==5)return ton(1,.95f);
  float g=m==2?maser(p.y*2+5,X*1.5f+p.z,31):m==3?maser(p.z+11*floorf(X/2.72f+.5f),X*1.7f,27):maser(X,p.y*1.4f+p.z,m*5);
  float b=m==3?.10f*(hsh((int)floorf(X/2.72f+.5f),3)-.5f):0;Pkt q=ramp({1,2,3,4,5},.12f+.82f*l+.06f*g+b,1.02f);auf(q,ton(5,1.05f),(m==6?.55f:.28f)*ss(.8f,1.f,n.y));
  if(m==6)auf(q,ton(1,.95f),.85f*ss(.40f,.22f,hypotf(fabsf(remainderf(X,2.72f)),fabsf(p.z)-KT+1.3f))*(X<6));
  if(m==2)for(float y:{1.35f,3.7f})auf(q,ton(1,.95f),.85f*ss(.36f,.2f,hypotf(X-6.1f,p.y-y))*(p.z>4.5f));
  return q;}
// ---- Baumstumpf-Hocker (Raum 111): Farbreihe 5 (1 dunkel, 2,3,4 Holz)
static Tr stumpf(V p){Tr t{1e9f,0};float w=atan2f(p.x,p.z),r=hypotf(p.x,p.z);float R=6.4f+.22f*cosf(w*5)+.5f*ss(2.4f,0,p.y)*(.5f+.5f*cosf(w*6));float ri=fabsf(remainderf(w,.449f))*R;float d=std::max((r-R)*.8f,std::max(-p.y,p.y-7.2f));d+=.16f*ss(.35f,.05f,ri)*ss(6.6f,6.2f,p.y);u(t,d-.12f,r<R-.75f&&p.y>6.9f?2:1);return t;}
static Pkt stumpff(int m,V p,V n,float l,float gl){float w=atan2f(p.x,p.z),r=hypotf(p.x,p.z);
  if(n.y>.75f&&p.y>6.9f){float k=r+.4f*(rau(fabsf(p.x)*.6f,p.z*.6f,0,0,3)-.5f)*2;Pkt q=ramp({2,3,4},.42f+.62f*l+.17f*sinf(k*4.1f),1.05f);auf(q,ton(2,.8f),.85f*ss(5.35f,5.75f,r));auf(q,ton(2,.85f),.7f*ss(.55f,.25f,r));auf(q,ton(2,.85f),.5f*ss(.20f,.06f,fabsf(fabsf(w)-1.9f)*r)*ss(.6f,1.4f,r)*ss(4.6f,3.8f,r));return q;}
  float g=maser(p.y*2,fabsf(w)*7,2);Pkt q=ramp({1,2,3},.12f+.86f*l+.09f*g,1.f);auf(q,ton(1,.9f),.5f*ss(.26f,.08f,fabsf(remainderf(w,.449f))*6.4f));return q;}
int main(int,char**a){(void)gold;
  Moebel B{bett,bettf,16,20};B.kipp=KB;auto b1=rendere(B,4,5);B.f=nurdecke;auto b2=rendere(B,4,5);auto m1=aus(b1),m2=aus(b2);
  Moebel F{flasche,flaschef,4,13.0f};F.kipp=.86f;F.schatten=.5f;auto fl=aus(rendere(F,1,2));
  auto T1=[](V p){return truhe(p,true);};auto T2=[](V p){return truhe(p,false);};
  Moebel Z{T1,[](int m,V p,V n,float l,float g){return truhef(m,p,n,l,g,true);},8,11.0f},O{T2,[](int m,V p,V n,float l,float g){return truhef(m,p,n,l,g,false);},8,11.0f};Z.kipp=O.kipp=.86f;
  Moebel P{topf,topff,8,11.15f};P.kipp=.86f;P.schatten=.34f;Moebel K{kiste,kistef,8,10.6f};K.kipp=.92f;Moebel S{stumpf,stumpff,8,9.9f};S.kipp=.92f;
  std::vector<Bild> L={{"bett",4,5,[=](float x,float y){return y>=8&&y<32?m2(x,8+fmodf(y,8)):m1(x,y);}},
   {"theke",2,3,theke},{"flasche",1,2,[=](float x,float y){return ueber(fl(x,y),theke(x+8,y));}},{"thekev",1,1,[](float x,float y){return thekev(8-x,y);}},
   {"thekeo",1,1,[](float x,float y){return platte(hypotf(std::max(x,0.f),std::max(YK+.55f-8-y,0.f)),x,y+8);}},{"thekeu",1,1,[](float x,float y){return platte(hypotf(x,y),x,y);}},
   {"truhe",2,2,aus(rendere(Z,2,2))},{"truheauf",2,2,aus(rendere(O,2,2))},{"topf",2,2,aus(rendere(P,2,2))},{"kiste",2,2,aus(rendere(K,2,2))},{"stumpf",2,2,aus(rendere(S,2,2))}};
  schreibe(L,a[1]);}
