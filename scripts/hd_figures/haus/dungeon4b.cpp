// Dungeons Kachelsatz 4 und 1, Teil 2: Wandpfeiler, Wandbehaenge, Rohre, Gitterfenster, Throne, Bruestung, Augenteppich, Wappenfliesen, Risse, Tuerteile
#include "dungeon4.h"
static const Reihe R2={1,2,3,4,5};
// ---- Uebernommen, damit gemeinsame Kacheln gleich aussehen: rissige Wand und Teppichfliese (mauern.cpp), Maeanderleiste (dinge.cpp)
struct P2{float x,y;};
static float strecke(float x,float y,P2 a,P2 b){return strecke(x,y,a.x,a.y,b.x,b.y);}
static float zug(float x,float y,const std::vector<P2>&K){float d=99;for(size_t i=0;i+1<K.size();i++)d=std::min(d,strecke(x,y,K[i],K[i+1]));return d;}
static float korn(float x,float y,int s){return fbm(x*.8f,y*.8f,0,0,s)-.5f+.35f*(rau(x*3,y*3,0,0,s+4)-.5f);}
static inline float kap(float x,float y,float ax,float ay,float bx,float by,float ra,float rb){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-ax-dx*t,y-ay-dy*t)-mixf(ra,rb,t);}
static Pkt riss(float u,float v,int wand,float ph){float a=v-16,A=fabsf(a);Pkt p=mauer(u,v+ph);if(u<8)return p;
  float m=ss(4.5f,7.5f,A),va=mixf(v,A+16,m);float x=a+(1-m)*1.1f*(rau(v*.8f,u*.8f,0,0,491)-.5f)*2+m*(a<0?-1:1)*1.1f*(rau(A*.8f+13,u*.8f,0,0,491)-.5f)*2,y=u-15.4f+1.0f*(mixf(rau(v*.8f,u*.8f,0,0,492),rau(A*.8f+13,u*.8f,0,0,492),m)-.5f)*2;
  float eng=wand==2?1.f:ss(-2.5f,.4f,u-15.4f);
  static const P2 K[]={{-7.0f,-2.4f},{-3.1f,-5.2f},{3.1f,-4.4f},{7.0f,-2.4f},{-1.8f,-.6f},{2.6f,1.0f},{-5.2f,2.6f},{-.6f,4.8f},{5.0f,4.2f}};
  float w=atan2f(y,fabsf(x)),R=(8.6f+.9f*sinf(w*5+1)+.6f*sinf(w*3+2.f)),e=hypotf(x*(.88f+.36f*eng),y*1.16f),d=R*.92f-e;if(d>-1.4f){float d1=99,d2=99;int id=0;P2 A1{0,0},B{0,0};for(int i=0;i<9;i++){float q=hypotf(x-K[i].x,y-K[i].y);if(q<d1){d2=d1;B=A1;d1=q;id=i;A1=K[i];}else if(q<d2){d2=q;B=K[i];}}
    float L=hypotf(A1.x-B.x,A1.y-B.y),k=(d2*d2-d1*d1)/(2*L),ny=(B.y-A1.y)/L;float n=fbm(va*.8f,u*.8f,0,0,493)-.5f;
    if(d>0){Pkt q=ramp({9,10,11,12},.50f+.24f*(hsh(id==3?0:id,4,494)-.5f)+.34f*n+(.26f*ss(1.3f,.6f,k))*ny);auf(p,q,.80f*ss(0.f,.8f,d));}
    float b=.28f+.26f*rau(fabsf(x)*.6f+9,y*.6f,0,0,495);float l=d>0?k:9;auf(p,ton(9,.8f),.97f*std::max(ss(b+.12f,b-.12f,l)*ss(-.1f,.2f,d),ss(b+.30f,b+.02f,fabsf(d))));auf(p,ton(13,1.05f),.40f*ss(.35f,.0f,fabsf(d+b+.45f)));}
  std::vector<std::vector<P2>>Z={{{3.6f,5.6f},{4.8f,7.0f},{5.0f,8.4f}},{{-3.0f,6.2f},{-4.6f,7.2f},{-5.4f,8.4f}}};if(wand==1){Z.push_back({{7.4f,-3.4f},{10.2f,-4.4f},{11.4f,-6.4f}});Z.push_back({{8.0f,-.6f},{10.6f,-.2f},{12.2f,-1.0f}});}
  for(const auto&Q:Z){float X=Q.size()&&fabsf(Q[0].x)>7?fabsf(x):x,q=zug(X,y,Q),l=hypotf(X-Q[0].x,y-Q[0].y)/5.f,b=.34f*std::max(0.f,1.2f-l);auf(p,ton(9,.8f),.95f*ss(b+.10f,b-.12f,q)*ss(8.f,8.8f,u)*(u<23.5f)*(b>0));}
  return p;}
static Pkt polster(float x,float y){ // Teppichfliese 16x16 (a Fuge, b Feld, c Rand)
  float X=x-8,Y=y-8,d=-rund2(X,Y,7.35f,7.35f,1.3f),n=fbm(x,y,16,16,511)-.5f,g=rau(x*4,y*4,64,64,512)-.5f;float e=-rund2(X,Y,5.6f,5.6f,1.7f);Pkt p=ton(10,.97f+.1f*g);if(d>-.1f){Pkt q=ton(12,1.f+.10f*g+.1f*n-.12f*ss(.9f,.2f,d));Pkt k=ton(11,1.f+.14f*n+.12f*g+.05f*sinf((X+Y)*2.2f)*sinf((X-Y)*2.2f));auf(k,ton(10,.95f),.5f*ss(.9f,.0f,e));auf(q,k,ss(-.10f,.12f,e));auf(q,ton(11,.95f),.5f*strich(e+1.f-.55f,.10f,.14f));auf(p,q,ss(-.06f,.16f,d));}return p;}
static float maeander(float s,float q){ // s laengs (Periode 8), q quer 0..4
  s=fmodf(s+80,8);auto seg=[&](float ax,float ay,float bx,float by){float m=9;for(int k=-1;k<=1;k++)m=std::min(m,kap(s+8*k,q,ax,ay,bx,by,0,0));return m;};
  float d=seg(0,3.6f,1.2f,3.6f);for(auto&e:{V{1.2f,3.6f,0},V{1.2f,.4f,0},V{6.4f,.4f,0},V{6.4f,2.6f,0},V{3.6f,2.6f,0}}){static thread_local V l{0,0,0};if(e.x!=1.2f||e.y!=3.6f)d=std::min(d,seg(l.x,l.y,e.x,e.y));l=e;}
  return std::min(d,std::min(seg(6.4f,3.6f,8,3.6f),seg(6.4f,2.6f,6.4f,3.6f)*1.f));}
static Pkt leiste(float u,float s,bool vorn){float n=korn(u,s*.5f,0)*0;(void)n;Pkt p=ramp({2,3,4,5},.66f+.10f*(rau(s*.5f,u,4,0,521)-.5f));
  auf(p,ton(5,1.02f),.7f*strich(u-(vorn?.55f:6.6f),.22f,.2f));if(!vorn)auf(p,ton(5,1.02f),.45f*strich(u-1.4f,.2f,.2f));
  float d=maeander(s,vorn?u-1.0f:u-2.0f);auf(p,ton(2,1.f),.85f*ss(.42f,.2f,d));auf(p,ton(5,1.f),.0f);return p;}
static Pkt leistev(float x,float y){Pkt p=leiste(x,y,false);auf(p,ton(1,.9f),ss(.95f,.6f,x));auf(p,ton(2,1.f),.9f*ss(7.05f,7.4f,x));return p;}
static Pkt leistenende(float x,float y){float X=8-x;Pkt p=leistev(X,y);if(y<2.6f){p=ramp({2,3,4,5},.70f);auf(p,ton(5,1.02f),.7f*strich(y-1.35f,.22f,.2f));auf(p,ton(2,1.f),.8f*strich(y-2.45f,.14f,.14f));}auf(p,ton(1,.9f),std::max(ss(.95f,.6f,y),std::max(ss(.95f,.6f,X),.0f)));auf(p,ton(2,1.f),.9f*ss(7.05f,7.4f,X)*(y>1));return p;}
// ---- achteckiges Schlossfenster in der Seitenwand 24x32: blaues Glas, goldene Sprossen, rote Vorhaenge
static Pkt wand4(float u,float v,float ph,float h3){Pkt p=mauer(u,16-fabsf(v-16)+ph);if(u<8)return um(p);Pkt q=leer();q.g[1]=p.g[9];q.g[2]=p.g[10];q.g[3]=p.g[11]*h3;q.g[4]=p.g[12]*h3+p.g[13];return q;}
static Pkt sfenster60(float u,float v){float a=fabsf(v-16);Pkt p=wand4(u,v,8,.86f);auto o=[&](float U,float A,float hu,float hv,float k){float X=fabsf(U-11.4f)-hu,Y=A-hv;return std::max(std::max(X,Y),(X+Y+k)*.7071f);};
  float d=o(u,a,10.7f,14.6f,5.6f);auf(p,ton(1,.8f),.6f*ss(1.8f,.1f,d));if(d>.6f)return p;float n=rau(a*1.4f,u*1.4f,0,0,701)-.5f,ob=cl((13.f-u)/11.f,-1,1);
  Pkt s=u<8?ramp({1,2,3,4,5},(d>-1.7f?.80f+.18f*ob:.62f+.16f*ob)+.10f*n):ramp({2,3,4},(d>-1.7f?.55f+.40f*ob:.30f+.3f*(ob>0?ob:-ob*.3f))+.12f*n);auf(s,tinte(1),.6f*strich(d+1.75f,.09f,.14f));teil(p,d,s,.45f);
  float e=d+3.2f;if(e<.5f){bool l=u<8;Pkt g=l?ramp({1,2},.5f):ramp({7,6},.72f-.03f*(u-11)*1.f+.35f*ss(.35f,.0f,fabsf(remainderf(u*.8f-a*.6f,5.2f))-.5f),1.05f);
    if(!l){float r=std::min(fabsf(remainderf(u+a*1.0f-10.4f,4.6f)),fabsf(remainderf(u-a*1.0f-10.4f,4.6f)))*.7071f;auf(g,ton(1,.8f),.55f*ss(.30f,.12f,r));
      float k=a-(5.2f+.11f*(u-8)*(u-8)*.55f-.0f);Pkt r5=ton(5,.72f+.62f*(.5f+.5f*sinf(a*2.6f-u*.55f)));teil(g,-k,r5,.42f);auf(g,ton(4,1.f),.75f*strich(k-.45f,.18f,.14f));}
    for(float q:{a,fabsf(u-13.8f)}){Pkt m=l?ramp({3,4,5},.7f):ramp({3,4},1.f-.7f*q);if(q==a||a<8.f)teil(g,q-.62f,m,.38f);}
    auf(g,ton(1,.75f),.55f*ss(-1.8f,-.2f,e)*ss(14.f,6.f,u));teil(p,e,g,.5f);}
  return p;}
// ---- Daemonenmaske in der Seitenwand 24x32 (Stirn aussen), Augen und Hauer gold (Reihe 4: 6 7)
static float maskeh(float u,float a){auto k=[&](float U,float A,float ru,float ra,float H){float r=1-((u-U)*(u-U)/(ru*ru)+(a-A)*(a-A)/(ra*ra));return r>0?H*sqrtf(r):-4.f;};auto sm=[](float x,float y,float q){return -smin(-x,-y,q);};
  float h=k(6.0f,6.4f,6.4f,7.6f,4.6f);h=sm(h,k(9.0f,0,8.2f,5.2f,4.2f),1.2f);h=sm(h,k(14.6f,8.4f,5.8f,5.4f,4.0f),1.0f);h=sm(h,k(15.2f,0,4.6f,4.6f,6.4f),1.2f);h=sm(h,k(20.2f,0,2.9f,10.6f,4.0f),.8f);
  float br=strecke(u,a,8.2f,10.0f,11.0f,2.2f);h=sm(h,br<1.7f?5.2f*sqrtf(1-br*br/2.9f)+.9f:-4.f,.7f);  // Brauen
  float na=hypotf((u-16.6f)*1.1f,a-2.0f);h-=1.8f*ss(1.2f,.5f,na);h-=1.6f*ss(.75f,.2f,fabsf(u-18.5f-.05f*a*a*.3f))*(a<8.5f);h-=.9f*ss(.8f,.1f,a)*ss(9,5,u);return h;}
static Pkt maske(float u,float v){float a=fabsf(v-16);Pkt p=wand4(u,v,8,1.f);float h=maskeh(u,a);const float e=.12f;
  if(h<=0){float sh=0;for(int i=1;i<5;i++)sh=std::max(sh,ss(.0f,2.5f,maskeh(u-i*.7f,a))*(1.f-.17f*i));auf(p,ton(1,.8f),.75f*sh);bool na=false;for(int i=0;i<12;i++){float w=i*.5236f;if(maskeh(u+.42f*cosf(w),fabsf(a+.42f*sinf(w)))>0)na=true;}if(na)auf(p,tinte(1),.95f);return p;}
  float du=(maskeh(u+e,a)-maskeh(u-e,a))/(2*e),da=(maskeh(u,a+e)-maskeh(u,fabsf(a-e)))/(2*e),n=korn(a,u,711);float nz=1/sqrtf(1+du*du*.6f+da*da*.6f);float t=.16f+.46f*nz+.40f*cl(du*nz*.77f,-.7f,.8f)+.03f*h+.10f*n-.0f;
  p=ramp({1,2,3,4,5},t);
  {float U=u-11.6f,A=a-6.0f,c=cosf(.42f),s=sinf(.42f);float x=A*c-U*s,y=A*s+U*c;float d=std::max(hypotf(x,y+2.4f)-3.7f,hypotf(x,y-2.4f)-3.7f);Pkt g=u<8?ton(5,1.f):ramp({7,6},.95f-.3f*fabsf(y),1.12f);auf(g,ton(1,.8f),.95f*ss(.75f,.5f,fabsf(x)+.2f*fabsf(y)));teil(p,d,g,.5f);}
  for(int i=0;i<1;i++){float q=cl((21.2f-u)/6.6f,0,1),c=9.6f+1.0f*q*(1-q)*4*.6f+.9f*q,w=1.55f*sqrtf(std::max(0.f,1-q));float d=std::max(fabsf(a-c)-w,std::max(14.4f-u,u-21.2f));Pkt g=ramp({7,6},1.f-.55f*fabsf(a-c)/1.6f,1.12f);teil(p,d,g,.45f);}
  return p;}
static float kasten(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
// ---- Wandpfeiler: u von aussen 0..32, v quer -8..8. fuss = 1: letzte Kachel mit Randstein (Reihe 2: 6 Fuellung), 2: Standplatte
static Pkt pfeiler(float u,float v,int fuss){float a=fabsf(v);Pkt p=tinte(1);float n=rau(a*1.6f,u*1.2f,0,0,501)-.5f;
  if(u>4&&u<8&&a>6){}
  {float w=5.9f-.25f*ss(12,20,u)+.5f*ss(24,28,u);float q=a/w,k=.5f+.5f*cosf(a*3.1416f*2/2.55f);Pkt s=ramp(R2,walze(q)*.86f-.06f+.13f*k+.06f*n-.40f*ss(14.5f,11.5f,u)-.10f*ss(20,27,u));auf(s,tinte(1),.30f*ss(.22f,0,k));teil(p,std::max(a-w,u-26.5f),s);}
  // Basis
  if(u>23){float d=std::max(a-7.0f,fabsf(u-26.6f)-1.5f);Pkt s=ramp(R2,.24f+.56f*sqrtf(std::max(0.f,1-(a/7.f)*(a/7.f)))-.10f*(u-26.6f));auf(s,tinte(1),.5f*strich(u-26.9f,.1f,.15f));teil(p,d,s,.4f);}
  if(u>27.6f){if(fuss==1){Pkt s=ton(6,1.f+.2f*n);auf(s,ton(3,1.f),ss(29.1f,28.9f,u)*.0f);p=s;auf(p,ton(3,1.05f),.0f);auf(p,tinte(1),.95f*std::max(ss(29.1f,28.7f,u),ss(31.0f,31.4f,u)));auf(p,ton(3,1.05f),.9f*strich(u-30.6f,.28f,.12f));auf(p,ton(3,1.05f),.9f*ss(6.9f,7.1f,a)*(u>29&&u<31));}
    else{float d=std::max(a-7.65f,fabsf(u-29.2f)-1.35f);Pkt s=ramp(R2,u<29.4f?.66f-.03f*a:.40f);auf(s,tinte(1),.4f*strich(u-29.4f,.08f,.14f));if(u>30.8f)p=tinte(1);teil(p,d,s,.4f);}}
  // Ringe unter dem Kopf
  auto ring=[&](float um_,float h,float w,float t){float b=um_+.045f*a*a*.8f*0;float d=std::max(a-w,fabsf(u-b)-h);Pkt s=ramp(R2,t+.52f*sqrtf(std::max(0.f,1-(a/w)*(a/w)))-.22f*(u-b)/h);teil(p,d,s,.4f);};
  ring(14.6f,.75f,6.5f,.18f);
  {float w=7.4f-.42f*std::max(0.f,u-9.0f);float d=std::max(a-w,std::max(8.f-u,u-13.3f));Pkt s=ramp(R2,.14f+.62f*sqrtf(std::max(0.f,1-(a/w)*(a/w)))-.05f*(u-8.5f)+.10f*n);auf(s,tinte(1),.45f*strich(u-11.7f,.09f,.16f));teil(p,d,s,.4f);}
  // Kopf von oben: Platte mit Rundung nach innen
  {auto f=[&](float U,float A){return std::max(.25f-U,rund2(U-0.f,A,8.6f,7.7f,4.2f));};float d=f(u,a),in=d+1.15f;Pkt s=in>0?ramp(R2,.98f-.10f*ss(6,8,u)):ramp(R2,.74f+.12f*n-.10f*ss(-.7f,.0f,in)+.05f*ss(6,1,u));auf(s,tinte(1),.40f*strich(in,.08f,.16f));teil(p,d,s,.42f);}
  return p;}
// ---- blauer Wandvorhang, zwischen den Pfeilern: 32x16, u von aussen, v -8..8. Spalte 0 Reihe 2, sonst Reihe 4 (6/7 blau, 3/4 gold)
static Pkt vorhang(float u,float v){float a=fabsf(v),U=5.0f+.8f*(1-a/8)*(1-a/8);bool r2=u<8;Pkt p;
  if(u<U){float n=rau(a*1.4f,u*1.4f,0,0,511)-.5f;p=ramp({4,5},.02f+.0f*n+.98f*ss(U-1.5f,U-1.1f,u));p=u<U-1.3f?ton(4,1.f):ton(5,1.0f+.1f*n);auf(p,tinte(1),.9f*ss(U-.32f,U-.05f,u));return p;}
  float s=u+.060f*a*a,E=29.2f-.0f;float w=pm(s-1.0f,4.6f)/4.6f;float n=rau(u*2,a*2,0,0,513)-.5f;float t=.16f+.86f*sinf(w*3.1416f)*(.55f+.45f*w);t=t-.16f*ss(4.f,8.f,a)+.05f*n;
  Pkt c=r2?ramp({1,2,3},t*.6f):ramp({1,7,6},t,1.0f+.22f*ss(.8f,1.05f,t));auf(c,ton(1,.8f),.55f*ss(U+3.0f,U,u));if(!r2)auf(c,ton(1,.8f),.35f*ss(24,28,s));p=c;
  if(!r2){ // Goldborte am Saum und Raffknoten
    float e=s-26.6f;if(e>-1.0f&&e<2.6f){Pkt g=ramp({3,4},.45f+.5f*sinf(a*3.4f)-.3f*e*.6f,.96f);teil(p,std::max(-.55f-e,e-1.35f),g,.36f);}
    if(e>1.7f){p=tinte(1);}
    for(float k:{10.0f,17.6f}){float d=hypotf((u-k)*1.0f,(8.0f-a)*1.0f)-1.25f;Pkt g=ramp({3,4},.95f-.35f*hypotf(u-k+.3f,8-a));teil(p,d,g,.4f);}
    if(u>30.2f){p=ton(5,.95f);auf(p,tinte(1),.9f*ss(30.9f,30.4f,u));}}
  auf(p,ton(1,.85f),.45f*ss(7.3f,8.f,a));return p;}
// ---- Kronenbehang 32x24 (Raum 1): Reihe 0 Mauerkrone mit Haltebuegeln, darunter Wappentuch (Reihe 4: 5 rot, 6/7 blau, 3/4 gold)
static Pkt krone(float x,float y){float a=fabsf(x-16);Pkt p=mauer(y,(16-a)+8);
  if(y>=8){Pkt q=leer();q.g[1]=p.g[9];q.g[2]=p.g[10];q.g[3]=p.g[11]*.86f;q.g[4]=p.g[12]*.86f+p.g[13];p=q;}else p=um(p);
  // Tuchumriss: unten drei Zacken
  auto tuch=[&](float A,float Y){float z=fabsf(A)<4.0f?21.2f-fabsf(fabsf(A)-0.f)*-.55f*0-1.1f*fabsf(fabsf(A)-0)*.0f-(4.0f-fabsf(A))*-.45f:0;(void)z;float k=pm(fabsf(A)+3.6f,7.2f)-3.6f;float un=23.3f-.75f*fabsf(k)*1.05f-(fabsf(A)>11.0f?(fabsf(A)-11.0f)*.9f:0);return std::max(std::max(fabsf(A)-14.6f,(6.0f-Y)),(Y-un)*.8f);};
  float d=tuch(a,y);auf(p,ton(y<8?1:1,.8f),.55f*ss(1.5f,.0f,tuch(a,y-.9f)));
  if(d<.6f&&y>5.5f){float n=rau(x*2.4f,y*2.4f,0,0,521)-.5f,fa=.5f+.5f*cosf(a*.98f);Pkt c;if(y<8)c=ramp({6,7},.5f);
    float in=d+2.5f;c=in>0?ramp({7,6},.25f+.55f*fa+.3f*n,1.03f):ton(5,.92f+.26f*fa+.12f*n);
    if(y<8)c=ramp({1,2},.5f);
    auf(c,ramp({3,4},.55f+.4f*fa),strich(in,.34f,.12f));auf(c,tinte(1),.6f*std::max(strich(in-.48f,.08f,.12f),strich(in+.48f,.08f,.12f)));
    // Zeichen: Schwingenkrone in Gold
    if(y>8){auto g=[&](float A,float Y){float d1=strecke(A,Y,0,16.9f,3.2f,14.4f)-.62f;d1=std::min(d1,strecke(A,Y,3.2f,14.4f,6.0f,16.0f)-.62f);d1=std::min(d1,strecke(A,Y,6.0f,16.0f,8.6f,12.2f)-.58f);d1=std::min(d1,strecke(A,Y,8.6f,12.2f,6.9f,11.6f)-.50f);d1=std::min(d1,hypotf(A,Y-12.6f)-1.35f);d1=std::min(d1,hypotf(A-4.4f,Y-18.2f)-.75f);return std::min(d1,poly(A,Y,(const float[][2]){{-1.5f,18.4f},{1.5f,18.4f},{0,20.6f}},3));};
      float e=g(a,y);Pkt m=ramp({3,4},.62f+.5f*fase(g,a,y,.6f)+.1f);teil(c,e,m,.34f);}
    auf(c,ton(1,.8f),.55f*ss(9.8f,8.2f,y));teil(p,d,c,.42f);}
  // Mauerkrone ueber dem Tuch: Platte mit zwei Kerben
  if(y<8){float k=fabsf(a-6.6f);float dd=std::max(std::max(a-15.3f,y-6.9f),.0f-y);Pkt m=ramp({9,10,11,12,13},(y<4.4f?.95f:.62f)+.12f*(fbm(a*.6f,y*.8f,0,0,523)-.5f)-.10f*ss(4.4f,6.9f,y));auf(m,tinte(9),.6f*strich(y-4.4f,.1f,.15f));auf(m,ton(13,1.03f),.5f*strich(y-5.0f,.18f,.18f));teil(p,dd,m,.42f,9);
    if(y<3.6f){float e=rund2(k,y-.6f,2.3f,2.2f,1.1f);Pkt q=ton(12,1.0f);teil(p,e,q,.0f,9);auf(p,ton(9,.85f),.45f*strich(e,.10f,.18f));}}
  return p;}
// ---- Rohrmuendung in der Mauer: u quer zur Mauer 0..24, v laengs, Mitte 16. Reihe 2 und 4 gleichfarbig, ph Lage der Quader
static Pkt rohr(float u,float v,bool r4){float a=fabsf(v-16);Pkt p=um(mauer(u,(16-a)+8));
  auto okt=[&](float U,float A,float r){float X=fabsf(U-11.9f),Y=A*.93f;return std::max(std::max(X,Y)-r,(X+Y)*.7071f-r*1.07f);};
  // Halteklammern
  for(int i=0;i<1;i++){auto f=[&](float U,float A){return rund2(U-6.2f,A-12.6f,3.2f,2.5f,.6f);};float d=f(u,a);Pkt s=ramp(R2,.62f+.22f*fase([&](float A,float U){return f(U,A);},a,u,.9f)+.1f*(rau(a*2,u*2,0,0,531)-.5f));float b=hypotf(u-6.2f,a-13.3f);auf(s,tinte(1),.9f*ss(1.15f,.95f,b));auf(s,ramp(R2,.95f-.25f*b),ss(.85f,.7f,b));auf(p,ton(1,.8f),.4f*ss(1.3f,.1f,d));teil(p,d,s,.42f);
    auto f2=[&](float U,float A){return rund2(U-17.4f,A-12.2f,2.0f,2.0f,.6f);};d=f2(u,a);s=ramp(R2,.46f+.2f*fase([&](float A,float U){return f2(U,A);},a,u,.9f));auf(p,ton(1,.8f),.4f*ss(1.3f,.1f,d));teil(p,d,s,.42f);}
  float d=okt(u,a,10.9f);auf(p,ton(1,.75f),.6f*ss(1.8f,.0f,d));
  if(d<.6f){float X=u-11.9f,Y=a*.93f,w=atan2f(Y,-X);int i=(int)floorf(w/(3.14159f/4)+.5f);float wm=i*3.14159f/4,fu=fabsf(w-wm);fu=(3.14159f/8-fu)*hypotf(X,Y);float n=fbm(u*.8f,a*.8f,0,0,533+i)-.5f;
    float li=cosf(wm)*.5f+.5f; // oben hell
    float R=d+10.9f;Pkt s=ramp(R2,.36f+.42f*li+.16f*n+.20f*ss(-1.1f,-.5f,d)*(li-.35f)-.0f*R);
    auf(s,ramp(R2,.80f-.55f*li),ss(-2.9f,-3.1f,d));                                   // innere Fase
    auf(s,tinte(1),.75f*ss(.36f,.12f,fu));auf(s,tinte(1),.5f*strich(d+3.0f,.08f,.14f));auf(s,ton(5,1.f),.45f*strich(d+2.6f,.13f,.15f)*li);
    float nn=hypotf(fu-2.1f,d+1.6f);(void)nn;teil(p,d,s,.45f);
    float e=okt(u,a,6.7f);Pkt in=ramp({1,2},.05f+.42f*ss(-6.5f,-.5f,e)*(1-li)*1.0f+.10f*ss(-1.2f,-.2f,e));auf(in,ton(2,.85f),.30f*strich(e+1.9f,.22f,.3f)*(1.1f-li));teil(p,e,in,.5f);}
  (void)r4;return p;}
// ---- Gitterfenster der Diebesstadt 32x24
static Pkt gitter(float x,float y){float a=fabsf(x-16);Pkt p=um(mauer(y,(16-a)));float n=rau(a*1.5f,y*1.5f,0,0,541)-.5f;
  auto f=[&](float A,float Y){return std::max(A-15.5f,std::max(.4f-Y,Y-18.6f));};float d=f(a,y);
  if(d<.7f){Pkt s=ramp(R2,.74f+.10f*n-.25f*ss(17.4f,18.6f,y));
    if(y<7.4f){s=ramp(R2,(y<1.7f?.98f:y<5.6f?.52f:.86f)+.10f*n);auf(s,tinte(1),.8f*std::max(strich(y-1.75f,.10f,.14f),strich(y-5.6f,.10f,.14f)));
      if(y>1.9f&&y<5.4f){float k=fabsf(remainderf(x-16,9.6f)),e=rund2(k,y-3.7f,2.9f,1.05f,.5f);if(a<14){Pkt h=ramp({1,2},.1f+.2f*ss(3,4.7f,y));teil(s,e,h,.0f);auf(s,ton(5,.95f),.6f*strich(e-.28f,.12f,.12f)*(y>3.7f));}}}
    teil(p,d,s,.42f);
    float e=std::max(a-13.6f,std::max(7.6f-y,y-16.4f)); // Lichte
    if(e<.6f){Pkt g=ton(5,1.10f-.012f*(y-7)*(y-7)*.35f);auf(g,ton(4,1.f),.35f+.0f*n);float str=.5f+.5f*sinf((a*.9f+y*.7f)*1.3f);auf(g,ton(8,.96f),.30f*str);auf(g,ton(3,.9f),.7f*ss(9.6f,7.6f,y));
      float b=std::min(fabsf(a-4.6f),fabsf(a-14.2f));float w=1.0f;Pkt st=ramp(R2,.66f-.40f*(b/w)*(b/w));auf(st,ton(5,1.f),.5f*ss(.4f,.1f,b));teil(g,b-w,st,.45f);
      {float q=fabsf(y-12.2f)-.45f;Pkt h=ramp(R2,.52f-.5f*(y-12.2f));teil(g,q,h,.36f);if(b<1.7f){float k=rund2(b,y-12.2f,1.35f,1.0f,.4f);teil(g,k,ramp(R2,.62f-.3f*(y-12.2f)),.36f);}}
      teil(p,e,g,.5f);}
    if(y>16.2f){float k=std::max(a-15.4f,fabsf(y-17.6f)-1.2f);Pkt s2=ramp(R2,(y<17.7f?.92f:.50f)+.1f*n);auf(s2,tinte(1),.55f*strich(y-17.8f,.09f,.14f));teil(p,k,s2,.42f);}}
  auf(p,ton(1,.8f),.5f*ss(20.6f,18.9f,y)*(y>18.9f));return p;}
// ---- Lichtbahnen vom Fenster auf den Boden (Ebene 1, wird aufaddiert): 32 breit, senkrecht gleichmaessig; unten auslaufend
static Pkt licht(float x,float y,bool ende){float a=fabsf(x-16),b=fabsf(a<5.4f?a:a-10.6f),w=a<5.4f?4.6f:4.4f;float t=ss(w+.7f,w-1.9f,b);t*=.93f+.07f*sinf(x*2.1f);if(ende)t*=.25f+.75f*ss(8.f,1.5f,y);Pkt p=ramp({1,2,3},t*.98f,1.f);auf(p,ton(4,.9f),.12f*ss(2.6f,.0f,b)*(ende?ss(6.f,.5f,y):1.f));return p;}
// ---- Augenteppich: Randstein 8x8, Stickerei 32x24 (Mitte 16), Matte
static Pkt randq(float x,float y){float d=-rund2(x-4,y-4,3.72f,3.72f,.6f),n=fbm(x*.8f,y*.8f,8,8,551)-.5f;Pkt p=ton(9,.95f);if(d>-.1f){float o=(4-y)/3.7f;Pkt q=d<1.15f?ton(11,1.02f+.25f*n+(d<1.1f?.24f*cl(o*1.2f,-1,1)*ss(2.0f,3.2f,fabsf(y-4)):0)):ton(14,1.02f+.3f*n+.10f*ss(2.2f,1.2f,d)*-o);auf(q,ton(9,.9f),.6f*strich(d-1.15f,.08f,.14f));auf(p,q,ss(-.08f,.12f,d));}return p;}
static Pkt auge(float x,float y){float a=fabsf(x-16),Y=y-12;Pkt p=ton(15,1.f);
  auto f=[&](float A,float B){float R=11.6f;float lid=std::max(hypotf(A,B+7.0f)-R,hypotf(A,B-7.0f)-R);float d=fabsf(lid+.55f)-.62f; // Mandel
    d=std::min(d,fabsf(hypotf(A,B)-2.35f)-.55f);d=std::min(d,hypotf(A,B)-.72f);d=std::min(d,strecke(A,B,8.4f,0,10.1f,0)-.55f);
    // Wimpern oben, Tropfen unten
    d=std::min(d,strecke(A,B,0,-6.6f,0,-9.8f)-.62f);d=std::min(d,strecke(A,B,2.4f,-6.6f,3.6f,-9.2f)-.55f);d=std::min(d,strecke(A,B,4.9f,-5.6f,6.9f,-7.7f)-.52f);
    d=std::min(d,strecke(A,B,0,6.6f,0,9.6f)-.62f);d=std::min(d,strecke(A,B,2.4f,6.6f,3.6f,9.0f)-.52f);d=std::min(d,strecke(A,B,4.9f,5.4f,6.7f,7.3f)-.52f);return d;};
  float d=f(a,Y);auf(p,ton(15,.70f),.8f*ss(.75f,.1f,f(a,Y-.35f)));float st=.5f+.5f*sinf((a+Y)*5.5f);auf(p,ton(14,1.0f+.16f*st),ss(.10f,-.10f,d));return p;}
static Pkt matte(float x,float y){float a=fabsf(x-8);Pkt p=ton(15,1.f);float g=ss(10.8f,3.0f,hypotf(a*.95f,(16.5f-y)*1.0f));Pkt q=ramp({15,11,12},g);p=y>8?q:p;if(y>8)auf(p,ton(15,1.f),ss(9.2f,8.f,y));auf(p,ton(9,.9f),.95f*ss(7.15f,7.4f,a)*(y<11.6f?1:ss(13.f,11.6f,y)));return p;}
// ---- Torpfeiler 24x32: Tonnen, vorn (unten) die Stirnseite von oben gesehen
static Pkt torpf(float x,float y){float a=fabsf(x-12);Pkt p=tinte(1);const float W=11.6f;float h=1-sqrtf(std::max(0.f,1-(a/12.2f)*(a/12.2f)));float s=y-8.6f*h; // Bogenkoordinate
  float n=rau(a*1.3f,y*1.3f,0,0,561)-.5f;
  if(y<3.f&&s<.2f){Pkt q=ton(6,1.f);p=q;auf(p,tinte(1),.95f*ss(-1.0f,-.4f,s));auf(p,ton(3,1.f),.8f*ss(1.4f,1.1f,y)*0);}
  static const float Z[]={.3f,5.9f,10.9f,15.9f,21.4f};
  for(int i=0;i<4;i++){float s0=Z[i],s1=Z[i+1],w=W-.15f*i;if(s>=s0&&s<s1+.4f&&a<w+.4f){float f=(s-s0)/(s1-s0);float q=a/w;Pkt m=ramp(R2,.10f+.62f*f*f*.9f+.20f*ss(.0f,.5f,f)-.16f*q*q+.08f*n);auf(m,ton(5,1.f),(i==3?.9f:.55f)*ss(.70f,.92f,f)*(1-.5f*q*q));auf(m,tinte(1),.55f*strich(f-.38f,.02f,.03f));auf(m,tinte(1),.95f*std::max(ss(.10f,.03f,f),ss(w-.45f,w-.15f,a)));p=m;}}
  // Stirnplatte
  float c=33.f,rx=hypotf(a,(y-c)*.92f);auto g=[&](float A,float Y){return hypotf(A,(Y-33.f)*.96f)-11.4f;};float d=g(a,y);(void)rx;
  if(d<.6f&&y>20){Pkt m=ramp(R2,.95f+.10f*n-.10f*ss(-1.2f,-2.4f,d));auf(m,tinte(1),.35f*strich(d+1.7f,.08f,.14f));teil(p,d,m,.45f);
    float e=d+3.6f;Pkt r=ton(6,.86f+.25f*n+.14f*ss(-3,0,e));auf(r,ton(1,.8f),.6f*ss(-1.6f,.0f,e));teil(p,e,r,.5f);
    float k=hypotf(a,(y-32.2f)*1.0f)-4.3f;Pkt o=ramp(R2,.98f-.016f*(k+4.3f)*(k+4.3f)*1.6f-.05f*fabsf(a)*.6f+.0f*y);auf(o,ton(8,1.f),.25f*ss(1.6f,.4f,hypotf(a,y-29.8f)));teil(p,k,o,.5f);}
  return p;}
// ---- Bruestung (Raum b0): Pfosten mit Kugel, Deckplatte, Dockenreihe
static Pkt stein2(float t,float x,float y,int s=571){return ramp(R2,t+.10f*(fbm(x*.7f,y*.7f,0,0,s)-.5f));}
static Pkt kopfplatte(float a,float y,float y1){Pkt p=tinte(1);auto f=[&](float A,float Y){return rund2(A,Y-(y1+.5f)*.5f,7.7f,(y1-.5f)*.5f,.8f);};float d=f(a,y);Pkt q=stein2(.86f,a,y);auf(q,stein2(.72f,a,y),ss(-1.3f,-1.6f,d));auf(q,ton(5,1.02f),.7f*ss(-1.4f,-.6f,d)*ss(4,1,y));auf(q,tinte(1),.35f*strich(d+1.45f,.08f,.14f));teil(p,d,q,.4f);
  float r=hypotf(a,(y-7.2f));auf(p,ton(1,.8f),.60f*ss(6.6f,4.4f,hypotf(a,y-8.4f))*(d<0));Pkt k=ramp(R2,1.02f-.012f*r*r-.055f*(y-6.6f)-.0f);auf(k,ton(5,1.12f),ss(1.9f,.5f,hypotf(a,(y-4.7f)*1.15f)));auf(k,ramp(R2,.55f),.35f*ss(3.8f,5.0f,r)*ss(7,11,y));teil(p,r-5.15f,k,.45f);return p;}
static Pkt pfosten(float x,float y,bool front){float a=fabsf(x-8);if(y<14.2f||!front){if(y<15.6f)return kopfplatte(a,y,13.8f);}
  if(!front){return tinte(1);}
  Pkt p=kopfplatte(a,std::min(y,13.9f),13.8f);if(y>14.0f){p=tinte(1);auto f=[&](float A,float Y){return std::max(A-7.35f,std::max(14.2f-Y,Y-22.9f));};float d=f(a,y);Pkt q=stein2(.55f-.030f*(y-14),a,y,573);
    float e=rund2(a,y-18.2f,3.6f,2.3f,.8f);Pkt n=ramp(R2,.30f+.06f*(y-16));auf(n,ton(1,.8f),.5f*ss(17.6f,16.2f,y));teil(q,e,n,.36f);auf(q,ton(4,1.f),.5f*strich(e-.62f,.14f,.14f)*(y>18));auf(q,ton(1,.8f),.55f*ss(15.4f,14.2f,y));
    if(y>21.1f){q=stein2(.78f-.22f*(y-21.1f),a,y);auf(q,tinte(1),.6f*ss(21.4f,21.1f,y));}teil(p,d,q,.4f);}
  return p;}
static Pkt decke(float x,float y,bool ansatz){float a=fabsf(x-8);Pkt p=tinte(1);float t=.80f-.030f*a*a*.35f;Pkt q=stein2(t,a,fabsf(pm(y,8)-4),575);auf(q,ton(5,1.02f),.75f*strich(a-5.2f,.40f,.3f));auf(q,tinte(1),.40f*strich(a-6.1f,.08f,.14f));auf(q,ramp(R2,.45f),.6f*ss(6.1f,6.5f,a));teil(p,a-7.45f,q,.35f);if(ansatz)auf(p,ton(1,.8f),.75f*ss(2.2f,.0f,y));return p;} // senkrechte Deckplatte
static Pkt brust(float x,float y){ // 8 breit periodisch, 24 hoch
  float a=fabsf(x-4);Pkt p=tinte(1);
  if(y<14.3f){float d=std::max(1.2f-y,y-13.9f),n=fbm(x*.75f,y*.75f,6,0,577)-.5f;Pkt q=ramp(R2,.76f+.10f*n);auf(q,ton(5,1.03f),.8f*strich(y-3.0f,.55f,.3f));auf(q,tinte(1),.40f*std::max(strich(y-4.1f,.08f,.14f),strich(y-10.4f,.08f,.14f)));auf(q,ton(5,1.0f),.7f*strich(y-11.0f,.30f,.25f));auf(q,ramp(R2,.52f),.9f*ss(11.6f,12.1f,y));teil(p,d,q,.4f);}
  else{float yy=y-14.3f;p=ramp({1,2},.10f);if(yy>6.0f){float d=fabsf(yy-7.5f)-1.05f;Pkt q=ramp(R2,.62f-.22f*(yy-7.f));teil(p,d,q,.38f);}
    float w=1.15f+1.55f*powf(cl(sinf((yy+.6f)/6.4f*3.1416f),0,1),2.f);if(yy<1.0f||(yy>5.2f&&yy<6.6f))w=2.5f;float d=std::max((a-w)*.8f,yy-6.3f);Pkt q=ramp(R2,.22f+.66f*sqrtf(std::max(0.f,1-(a/w)*(a/w)))-.02f*yy);auf(q,ton(1,.8f),.55f*ss(1.6f,.1f,yy));teil(p,d,q,.36f);if(yy>8.8f)p=tinte(1);}
  return p;}
// ---- Wasserschleier vor der Mauer, 8x8 periodisch, Phase 0..2 faellt um je 8/3
static Pkt schleier(float x,float y,int ph){float Y=pm(y-ph*8/3.f,8);float w=.55f*sinf(x*.7854f)+.35f*sinf(x*1.5708f+1);float s=pm(Y+w,4)/4;float n=rau(x*1.0f,Y*.5f,8,4,581)-.5f,m=rau(x*2,Y*.5f,16,4,582)-.5f;
  float t=.30f+.55f*powf(sinf(s*3.1416f),2)+.35f*n+.2f*m;Pkt p=ramp({1,5,2,6},t,1.f);auf(p,ton(7,1.f),.75f*ss(.80f,1.02f,t));auf(p,ton(1,.9f),.75f*ss(.16f,.02f,std::min(s,1-s)));return p;}
// ---- Kopfstein am Beckenrand 8x8
static Pkt kopfst(float x,float y){float a=x-4,b=y-4;float n=fbm(x*.8f,y*.8f,0,0,591)-.5f,k=rau(x*3,y*3,0,0,592)-.5f;auto f=[&](float A,float B){return rund2(A,B,3.62f,3.62f,1.3f)+.25f*(rau(A*1.2f+9,B*1.2f+9,0,0,593)-.5f);};float d=f(a,b);Pkt p=ton(1,.85f);Pkt q=ramp({1,7,6},.86f+.24f*n+.08f*k+.42f*fase(f,a,b,1.5f),1.03f);float ri=fabsf(rau(x*.55f+3,y*.55f,0,0,594)-.5f);auf(q,ton(1,.9f),.35f*ss(.03f,.0f,ri)*ss(-.8f,-1.6f,d));teil(p,d,q,.3f);return p;}
// ---- Falterzeichen 32x16 ueber zwei Teppichfliesen
static Pkt falter(float x,float y){float a=fabsf(x-16),Y=y-7.6f;Pkt p=polster(fmodf(x,16),fmodf(y+8,16));
  auto voll=[&](float A,float B){float o=poly(A,B,(const float[][2]){{.9f,-1.2f},{3.0f,-4.6f},{7.5f,-6.4f},{14.6f,-6.3f},{13.0f,-3.2f},{13.9f,-1.4f},{11.2f,.6f},{8.0f,1.2f},{10.4f,2.6f},{9.6f,5.4f},{6.4f,6.6f},{3.4f,4.6f},{.9f,1.8f}},13)-.25f;return o;};
  auto loch=[&](float A,float B){float l=ell({A-8.3f,B+2.9f,0},{3.0f,1.9f,1});l=std::min(l,ell({A-6.6f,B-3.6f,0},{1.7f,1.3f,1}));l=std::min(l,ell({A-12.1f,B+4.7f,0},{1.2f,.7f,1}));l=std::min(l,ell({A-3.4f,B+1.6f,0},{.8f,1.7f,1}));return l;};
  auto f=[&](float A,float B){float d=std::max(voll(A,B),.42f-loch(A,B));d=std::min(d,hypotf(A-8.3f,B+2.9f)-.95f);float k=std::max(fabsf(A)-(1.25f-.1f*fabsf(B)),fabsf(B-.4f)-5.6f);d=std::min(d,k);d=std::min(d,strecke(A,B,.6f,-5.0f,2.6f,-7.0f)-.42f);return d;};
  float d=f(a,Y);auf(p,ton(9,.85f),.65f*ss(1.0f,.1f,f(a,Y-.45f)));bool leib=a<1.3f&&fabsf(Y)<6.2f;float n=rau(a*2,y*2,0,0,603)-.5f;Pkt q=leib?ramp({13,14},.15f+.35f*(Y<0)):ramp({13,14,15},.72f+.3f*n-.035f*Y+.25f*fase(f,a,Y,.6f));auf(p,ton(9,.9f),.95f*ss(.42f,.24f,d));auf(p,q,ss(.08f,-.1f,d));return p;}
// ---- Tuerteile
static Pkt sturz(float x,float y){float a=fabsf(x-16);Pkt p=ton(9,.95f); // Raum 1: Tuersturz mit roten Feldern und Pfeil
  auto f=[&](float A,float Y){return std::max(rund2(A,Y-6.2f,15.6f,6.0f,3.4f),Y-7.75f);};float d=f(a,y);Pkt q=ramp({9,10,11,12,13},y<1.9f?.98f:.76f);auf(q,tinte(9),.5f*strich(d+1.5f,.09f,.15f));teil(p,d,q,.4f,9);
  float e=std::max(rund2(a-9.0f,y-4.5f,4.6f,1.9f,1.2f),-99.f);Pkt r=ton(15,1.0f+.25f*ss(3.4f,5.8f,y));auf(r,ton(9,.85f),.5f*ss(4.0f,2.8f,y));teil(p,e,r,.45f,9);
  if(a>4.0f&&a<14.2f)auf(p,ton(9,.9f),0);
  {auto g=[&](float A,float Y){return poly(A,Y,(const float[][2]){{-2.1f,.9f},{2.1f,.9f},{2.1f,3.2f},{4.0f,3.2f},{0,7.6f},{-4.0f,3.2f},{-2.1f,3.2f}},7);};float k=g(x-16,y);Pkt m=ramp({11,12,13},.80f+.3f*fase(g,x-16,y,.9f));teil(p,k,m,.5f,9);}
  return p;}
static Pkt stufen(float x,float y){float a=fabsf(x-8);Pkt p=tinte(9); // Raum 32: drei Stufen abwaerts, 16x16
  static const float S[][3]={{.1f,5.6f,6.6f},{4.8f,10.6f,7.2f},{10.0f,14.4f,7.6f}};static const float T[]={.62f,.72f,.62f};
  for(int i=0;i<3;i++){float y0=S[i][0]-(i==0?.6f:0),y1=S[i][1];if(i==1&&y<5.0f)continue;if(i==2&&y<10.2f)continue;float hw=S[i][2];float d=std::max(a-hw,std::max(y0+.2f-y,y-y1+1.4f));float n=maser(a,y*1.2f,621+i,0);Pkt q=ramp({9,10,11,12,13},T[i]+.05f*n-.05f*(y-y0));auf(q,ton(12,1.05f),.8f*ss(1.5f,1.0f,y-y0)*(i>0));teil(p,d,q,.42f,9);
    float e=std::max(a-hw,std::max(y1-1.3f-y,y-y1));Pkt r=ramp({9,10},.7f);auf(p,r,ss(.05f,-.12f,e));}
  return p;}
// Fratze ueber der Falltuer (Raum 2 und 71): 32x16 (y ab Oberkante), Boden 9..d
static Pkt fratze(float x,float y){float a=fabsf(x-16);Pkt p=tinte(9);
  {float r=pm(y,3.0f);p=ramp({9,10},.72f+.2f*ss(.9f,.4f,r)-.3f*ss(2.1f,2.8f,r));auf(p,tinte(9),.92f*ss(.38f,.14f,std::min(r,3-r)));if(a<14)p=tinte(9);}
  auto g=[&](float A,float Y){float o=2.4f+1.6f*fabsf(remainderf(A-2.4f,4.8f))*.8f;return std::max(std::max(A-(9.6f+.12f*Y),Y-14.6f),(o-Y)*.8f);};float d=g(a,y);
  Pkt m=ramp({9,10,11,12,13},.60f+.22f*ss(7,3,y)+.12f*(fbm(a*.7f,y*.7f,0,0,631)-.5f)+.28f*fase(g,a,y,1.1f));
  {auto e=[&](float A,float Y){return poly(A,Y,(const float[][2]){{1.8f,11.6f},{3.6f,8.9f},{8.0f,6.4f},{7.2f,9.4f},{4.6f,11.4f}},5);};float k=e(a,y);teil(m,k,ton(9,.85f),.0f,9);auf(m,ton(13,1.f),.55f*strich(k-.35f,.16f,.16f)*(y>9));auf(m,ton(9,.9f),.5f*strich(k-.75f,.1f,.15f)*(y<9));}
  teil(p,d,m,.45f,9);
  // Hauer aussen
  {float c=12.7f+.07f*(y-1)*1.3f,w=1.55f-.02f*y+(y>12?.35f:0);float dd=std::max(fabsf(a-c)-w*ss(-.5f,3.5f,y),std::max(.4f-y,y-15.4f));float ri=pm(y-.6f,4.1f);Pkt q=ramp({9,10,11,12,13},.88f-.42f*fabsf(a-c+.4f)/w-.12f*ss(2,4,ri));auf(q,tinte(9),.8f*ss(.30f,.08f,std::min(ri,4.1f-ri))*(y>2));teil(p,dd,q,.45f,9);}
  return p;}
static Pkt schwelle(float x,float y){float a=fabsf(x-16);Pkt p=tinte(9);float s=a+y*0;float o=15.2f-y; // Rahmenunterkante 32x8
  {float r=pm(y,2.7f);p=ramp({9,10},.7f-.3f*ss(1.8f,2.5f,r));auf(p,tinte(9),.9f*ss(.4f,.15f,std::min(r,2.7f-r)));}
  if(a<o+.6f){p=tinte(9);if(y<4.4f&&a<10.6f){float k=fabsf(remainderf(a-1.7f,3.3f));Pkt q=ramp({9,10,11,12},.75f-.14f*y-.12f*k);teil(p,std::max(k-1.15f,y-3.4f+.5f*k),q,.36f,9);}
    float d=fabsf(o-a-1.4f)*.8f-.85f;if(y<5.6f&&a>9)teil(p,d,ramp({10,11,12},.55f+.4f*ss(1.6f,.6f,o-a)),.4f,9);}
  {float d=std::max(fabsf(y-6.05f)-1.35f,a-(o+.3f)*1.0f);Pkt q=ramp({11,12,13},y<6.0f?.55f:.95f);teil(p,d,q,.4f,9);}(void)s;return p;}
// ---- Grubenrand: Ziegelkanten wie grubv/grubh, letzte Fuge dunkel
static Pkt grubenrand(float u,float v,int s){static const float G[]={0,3.0f,6.0f,8.2f};int i=u>=6?2:u>=3?1:0;float h=G[i+1]-G[i],f=u-G[i];float n=fbm(v*.75f,u*1.4f,6,0,641+s)-.5f;Pkt p=ramp({9,10,11},.41f+.12f*n+.05f*ss(.75f,.3f,f)-.11f*ss(h-.9f,h-.15f,f));if(i==2)p=tinte(9);auf(p,ton(9,.85f),.92f*ss(.36f,.12f,std::min(f,h-f)));float q=i==1?3.5f:7.5f;auf(p,ton(9,.85f),.85f*ss(.34f,.12f,fabsf(remainderf(v-q,8))));return p;}
// ---- Thron (3D)
static Tr thron(V p){p=p*(1/1.08f);Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};
  u(t,kasten(p,{0,4.2f,.5f},{10.4f,3.4f,8.0f},.7f),1);                                             // Sitzkasten
  u(t,kasten(p,{0,9.0f,1.6f},{8.2f,2.0f,7.2f},1.7f),2);                                              // Polster
  for(float z:{-5.8f,7.4f})u(t,kegel(s,{9.6f,1.2f,z},{9.8f,4.5f,z},1.5f,1.1f),1);
  {float d=kasten(s,{11.2f,11.6f,1.0f},{1.7f,1.25f,7.6f},1.0f);u(t,d,1);u(t,kasten(s,{11.2f,8.2f,1.0f},{1.0f,3.6f,6.4f},.4f),3);u(t,ell(s-V{11.2f,12.0f,8.4f},{2.1f,2.0f,1.7f}),1);u(t,kasten(s,{11.2f,12.7f,1.2f},{1.05f,.8f,5.0f},.7f),2);}
  // Lehne
  {float b=10.2f-.10f*std::max(0.f,p.y-14),h=22.4f+1.4f*cosf(s.x*.42f);float d=std::max(std::max(s.x-b,p.y-h),std::max(-p.y,fabsf(p.z+7.2f)-1.5f));u(t,d*.85f-.3f,1);
    u(t,ell(p-V{0,16.4f,-5.6f},{6.6f,5.2f,1.7f}),2);{float r=hypotf(p.x/7.6f,(p.y-16.4f)/6.1f);u(t,hypotf((r-1)*7.0f,p.z+5.5f)-.75f,1);}}
  for(float x:{0.f,5.2f,10.2f}){float y=x<1?25.4f:x<6?23.0f:23.8f;V q{s.x-x,p.y-y,p.z+7.2f};u(t,len(q)-(x<1?1.9f:1.45f),x<1?4:1);if(x<1)u(t,kasten(q,{0,-2.0f,0},{2.4f,.9f,1.6f},.4f),1);else u(t,kegel(q,{0,.8f,0},{0,3.0f,0},1.0f,.2f),1);}
  // Fluegelwangen und Kronenkamm
  {V q=s-V{10.6f,17.0f,-6.4f};q=rz(q,-.30f);u(t,ell(q,{2.7f,5.4f,1.5f}),1);u(t,ell(q-V{.1f,.3f,1.0f},{1.5f,3.7f,1.1f}),2);}
  t.d*=1.08f*.95f;return t;}
static Pkt thronf(int m,V p,V n,float l,float gl){p=p*(1/1.08f);Pkt q;float a=fabsf(p.x);
  if(m==1){q=ramp({1,2,3,4},.10f+1.02f*l+.05f*(rau(a*2,p.y*2+p.z,0,0,651)-.5f));auf(q,ton(8,1.f),.45f*gl);auf(q,ton(4,1.12f),.35f*ss(.8f,1,l));}
  else if(m==2){q=ramp({5,7,6},.10f+.98f*l,1.f);auf(q,ton(8,1.f),.30f*gl);if(p.y>12.8f&&p.z<-3&&a<6.6f){for(auto c:{std::array<float,2>{0,16.6f},{3.2f,18.2f},{3.2f,14.8f},{0,13.6f},{0,19.8f}}){float d=hypotf(a-c[0],p.y-c[1]);auf(q,ton(5,.95f),.75f*ss(.75f,.35f,d));auf(q,ton(6,1.05f),.8f*ss(.3f,.1f,hypotf(a-c[0],p.y-c[1]-.2f)));}}
    if(p.y<12&&a<8.2f){float e=rund2(a,p.z-1.6f,6.2f,5.2f,1.4f);auf(q,ton(7,.9f),.55f*strich(e,.16f,.2f));}}
  else if(m==3)q=ramp({1,2,3},.1f+.8f*l);
  else{q=ramp({5,7,6},.25f+.9f*l);auf(q,ton(8,1.f),gl);}
  (void)n;return q;}
int main(int,char**a){
  Moebel T{thron,thronf,16,23.7f};T.kipp=1.0f;T.kontur=1;
  std::vector<Bild>B={{"d4_pfeiler",4,2,[](float x,float y){return pfeiler(x,y-8,1);}},{"d4_pfeilerh",2,4,[](float x,float y){return pfeiler(32-y,x-8,2);}},
   {"d4_vorhang",4,2,[](float x,float y){return vorhang(x,y-8);}},{"d4_krone",4,3,krone},{"d4_rohrs",3,4,[](float x,float y){return rohr(x,y,x>=8);}},{"d4_rohr",4,3,[](float x,float y){return rohr(y,x,y>=8);}},
   {"d4_gitter",4,3,gitter},{"d4_licht",4,1,[](float x,float y){return licht(x,y,false);}},{"d4_lichtu",4,1,[](float x,float y){return licht(x,y,true);}},
   {"d4_randq",1,1,randq},{"d4_auge",4,3,auge},{"d4_matte",2,2,matte},{"d4_torpf",3,4,torpf},
   {"d4_pfo",2,3,[](float x,float y){return pfosten(x,y,true);}},{"d4_pfom",2,2,[](float x,float y){return y<8?pfosten(x,y+8,false):decke(x,y-8,false);}},{"d4_brust",1,3,brust},
   {"d4_kopfst",1,1,kopfst},{"d4_falter",4,2,falter},
   {"d4_rissu",4,3,[](float x,float y){return riss(y,x,1,0);}},{"d4_risss",3,4,[](float x,float y){return riss(x,y,1,8);}},{"d4_sfen60",3,4,sfenster60},{"d4_maske",3,4,maske},{"d4_leiste",1,1,leistev},{"d4_lende",1,1,leistenende},
   {"d4_sturz",4,1,sturz},{"d4_stufen",2,2,stufen},{"d4_fratzeu",4,2,fratze},{"d4_fratzes",2,4,[](float x,float y){return fratze(y,x);}},{"d4_schwelle",4,1,schwelle},{"d4_schwelles",1,4,[](float x,float y){return schwelle(y,x);}},
   {"d4_grubs",1,1,[](float x,float y){return grubenrand(x,y,0);}},{"d4_grubu",1,1,[](float x,float y){return grubenrand(y,x,1);}},
   {"d4_thron",4,4,aus(rendere(T,4,4))}};
  for(int i=0;i<3;i++)B.push_back({std::string("d4_schleier")+char('0'+i),1,1,[i](float x,float y){return schleier(x,y,i);}});
  schreibe(B,a[1]);}
