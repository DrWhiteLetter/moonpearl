// Dungeons Kachelsatz 18 und 5, Teil 2: Wandverzierungen, Nischen, verfallene Mauern, Eispfeiler, Torwaechter (d18_)
#include "dungeon18.h"
typedef std::initializer_list<int> Reihe;
static const float TAU_=6.2831853f;
static const Reihe ST={9,10,11,12,13},S1={1,2,3,4,5};
static float korn3(float x,float y,int s){return fbm(x*.8f,y*.8f,0,0,s)-.5f+.35f*(rau(x*3,y*3,0,0,s+4)-.5f);}
// ================= Verfallene Schmuckmauer: Fries mit Rosette, darunter Bruchsteine mit tiefen Fugen; v Periode 16 =================
static const float BR[][3]={{3.6f,3.6f,4.2f},{11.6f,3.2f,4.4f},{7.8f,8.6f,3.6f},{15.4f,9.0f,3.4f},{3.4f,12.8f,3.4f},{11.8f,13.0f,3.8f}};
static Pkt ruine(float u,float v){v=fmodf(v+320,16);float n=fbm(v*.75f,u*.75f,12,0,800)-.5f,g=rau(v*3,u*3,48,0,801)-.5f;Pkt p=ton(9,.95f);
  if(u<8){float X=v-8,w=.35f*(rau(v,u,16,0,802)-.5f);if(u<1.35f+w){p=ramp({11,12,13},.92f+.2f*n);auf(p,ton(9,.9f),.8f*ss(1.05f,1.35f,u-w));}
    float d=-rund2(X,u-4.65f,7.35f,3.0f,.9f)+w;if(d>-.1f){float t=.70f+.24f*n+.06f*g+.24f*ss(.9f,.4f,d)*ss(.4f,-1.6f,u-4.6f)-.24f*ss(1.f,.3f,d)*ss(.4f,1.8f,u-4.6f);Pkt q=ramp(ST,t);
      float e=-rund2(X,u-4.65f,5.6f,1.95f,.5f)+w*.6f;if(e>-.1f){Pkt k=ramp({9,10,11},.42f+.3f*n+.35f*ss(-.8f,1.8f,u-4.6f));auf(k,ton(9,.9f),.85f*ss(.42f,.12f,e));auf(q,k,ss(-.08f,.1f,e));}
      float r=hypotf(X,u-4.65f);if(r<2.6f){float s=(u-4.65f)/std::max(r,.01f);Pkt k=ramp(ST,r>1.1f?.74f-.24f*s*ss(1.1f,2.f,r):.42f+.12f*s);auf(k,ton(9,.9f),.95f*std::max(ss(2.05f,2.35f,r),strich(r-1.12f,.14f,.14f)));auf(k,ton(12,1.f),ss(.62f,.38f,r));auf(q,k,ss(2.55f,2.4f,r));}
      auf(q,ton(9,.9f),.95f*ss(.38f,.12f,d));auf(p,q,ss(-.08f,.12f,d));}
    return p;}
  bo::Lage l=bo::lage(v,u-8,BR,6,16,1,.30f,1.7f,803);float k=std::min(l.k-.30f,std::min(u-8.35f,23.75f-u));if(k<-.2f)return p;float ny=l.ny;if(u-8.35f<1.2f)ny=-1;if(23.75f-u<1.2f)ny=1;ny=-ny*0+(k==u-8.35f?1.f:k==23.75f-u?-1.f:l.ny);
  float t=(u<13?.62f:u<18.5f?.52f:.44f)+.14f*(hsh(l.id,3,804)-.5f)+.36f*n+.10f*g+.34f*ss(1.5f,.5f,k)*ny-.18f*bo::riss(v,u,16,805);
  Pkt q=ramp({9,10,11,12,13},t);auf(q,ton(9,.9f),.95f*ss(.36f,.05f,k));auf(p,q,ss(-.12f,.12f,k));return p;}
// ================= Vom Sand zerfressene Mauer: Fugen und Lagen wie mauer(), Kanten rund, Auswaschungen =================
static Pkt sandstein(float u,float v){v=fmodf(v+320,16);
  if(u<8)return mauer(u,v);
  static const float O[]={8,16,20,24};int i=u<16?0:u<20?1:2;float h=(O[i+1]-O[i])/2,X=fmodf(v+(i==2?15.5f:7.5f),16)-8,Y=u-O[i]-h;
  float w1=rau(v*.75f,u*.75f,12,0,822+i)-.5f,w2=rau(v*1.5f,u*1.5f,24,0,825+i)-.5f,am=ss(0.f,.9f,7.9f-fabsf(X));                     // an der Steinfuge ohne Verwerfung
  float d=-rund2(X,Y,7.75f,h-.12f,i?1.1f:1.7f)+(.9f*w1+.35f*w2)*(.35f+.65f*am);float n=fbm(v*.5f,u*.9f,8,0,828)-.5f,g=rau(v*3,u*3,48,0,829)-.5f;
  float sch=sinf(TAU_*(u*.42f+.9f*(rau(v*.5f,u*.25f,8,0,830)-.5f)));                                                          // Sedimentlagen
  float t=(i==0?.58f:i==1?.47f:.38f)+.26f*n+.08f*g+.10f*sch+.28f*ss(1.7f,.5f,d)*(Y<0?1.f:-.9f)*ss(.0f,.5f,fabsf(Y)/h);
  float ho=rau(v*.5f,u*.7f,8,0,831),ho2=rau(v*.5f,(u-.6f)*.7f,8,0,831);t-=.22f*ss(.72f,.84f,ho);t+=.14f*ss(.72f,.84f,ho2)*ss(.84f,.72f,ho);       // Auswaschungen
  Pkt p=ton(9,.95f);float sa=ss(.5f,-.9f,Y/h-1.f+.35f);(void)sa;Pkt q=ramp({9,10,11,12,13},t);auf(q,ton(9,.9f),.80f*ss(.40f,.0f,d));auf(p,q,ss(-.35f,.15f,d));
  if(d<.1f&&Y>0)auf(p,ramp({10,11},.35f+.5f*g),.55f*ss(.35f,.65f,rau(v*.5f,u*.2f,8,0,833)));                                        // Sand in den Fugen
  return p;}
// ================= Moorwurzeln ueber der Mauer (rechte Wand, x 0 innen .. 24 aussen), y Periode 16 =================
static Hm wurzelh(float x,float y){x+=1.5f*(rau(x*.375f,y*.375f,0,6,843)-.5f)+.5f*(rau(x,y,0,16,844)-.5f);y+=1.5f*(rau(x*.375f,y*.375f,0,6,845)-.5f)+.5f*(rau(x,y,0,16,846)-.5f);Hm h{TIEF,0};
  auto k=[&](float ax,float ay,float bx,float by,float ra,float rb,float H,float b){for(int j=-1;j<=1;j++)wb(h,woelb(kap(x,y+16*j,ax,ay,bx,by,ra,rb),std::max(ra,rb),H,b),1.3f);};
  k(14.4f,3.7f,20.0f,3.7f,2.2f,3.0f,3.0f,1.4f);k(5.2f,10.6f,10.6f,10.4f,2.7f,3.2f,3.2f,1.8f);k(3.6f,4.4f,4.8f,4.7f,1.7f,1.7f,2.0f,.8f);      // drei Knollen
  k(10.8f,9.6f,13.8f,5.2f,1.5f,1.1f,1.4f,.8f);k(20.6f,5.2f,21.2f,10.4f,1.9f,1.0f,1.6f,.6f);k(16.0f,11.4f,19.8f,12.2f,1.7f,1.9f,1.9f,.7f);k(11.2f,11.6f,16.2f,11.8f,1.3f,1.2f,1.3f,.6f);
  if(h.h>TIEF){h.h+=.35f*(fbm(x*.9f,y*.9f,0,0,847)-.5f)*2;
    static const float L[][4]={{20.2f,3.5f,1.35f,1.25f},{14.8f,3.6f,1.0f,.7f},{8.4f,10.4f,2.3f,.95f},{18.6f,11.9f,.7f,.55f}};for(auto&l:L){float e=elli(x-l[0],wrap(y-l[1],16),l[2],l[3]);if(e<1.1f){h.h+=.6f*ss(1.1f,.5f,e)*ss(-.05f,.35f,e);if(e<.15f)h.h-=2.6f*ss(.15f,-.3f,e);if(e<-.05f)h.m=2;}}}
  return h;}
static Pkt wurzeln(float x,float y){Li l=relief(wurzelh,x,y);float n=fbm(x*.8f,y*.5f,0,8,840)-.5f,m=rau(x*2,y*2,0,32,841)-.5f;
  if(l.h<=TIEF){Pkt p=mauer(24-x,y);float s=0;for(int i=1;i<5;i++)if(wurzelh(x,y-i*.5f).h>TIEF)s=std::max(s,.75f-.14f*i);auf(p,ton(9,.85f),s);auf(p,ton(9,.9f),.9f*l.li);
    float mo=rau(x*.75f,y*.75f,0,12,842);auf(p,ramp({15,10,7},.4f+.5f*m),.55f*ss(.60f,.72f,mo)*ss(21.f,20.f,x));return p;}                 // Moos
  if(l.m==2)return ton(9,.75f);Pkt p=ramp({9,7,6,12},.02f+.72f*l.t+.34f*n+.10f*m);auf(p,ton(13,1.f),.45f*l.gl);auf(p,ton(9,.9f),.9f*l.li);return p;}
// ================= Eispfeiler an der Wand (Raum 3e), x 0..16 symmetrisch, y 0..32 =================
static Hm eish(float x,float y){float a=fabsf(x-8);Hm h{TIEF,0};
  {float s=1.4f*(1-a*a/50);static const float O[]={9.f,18.2f,22.4f,26.0f},W[]={5.7f,7.0f,7.4f};for(int i=0;i<3;i++){float o=O[i]+s-.8f,un=O[i+1]+s,d=std::max(a-W[i],std::max(o-y,y-un));if(d<0){float z=1.2f+.5f*i+3.4f*sqrtf(std::max(0.f,1-a*a/(W[i]*W[i]*1.1f)))+woelb(d,1.1f,1.3f);if(i==0)z-=.8f*ss(.0f,1.f,cosf(a*2.1f));ob(h,z,1);}}}
  {float d=rund2(a,y-29.4f,7.35f,1.9f,.7f);ob(h,woelb(d,.8f,1.1f,.8f),3);}
  static const float Z[][4]={{0,8.f,17.6f,1.9f},{3.5f,7.f,13.4f,1.35f},{6.2f,7.f,15.6f,1.25f}};for(auto&z:Z){float q=(y-z[1])/(z[2]-z[1]);if(q<0||q>1)continue;float w=z[3]*(1-powf(q,1.5f)*.93f)*(1+.07f*sinf(y*2.4f+z[0])),e=fabsf(a-z[0]);if(e<w)ob(h,4.6f+1.8f*sqrtf(1-e*e/(w*w)),2);}
  {float un=8.1f+.9f*cosf(a*1.75f)+.02f*a*a,d=std::max(rund2(a,y-3.6f,7.7f,5.4f,3.0f),y-un);wb(h,woelb(d,2.6f,2.6f,4.2f),.1f);if(d<0)h.m=2;}
  return h;}
static Pkt eispfeiler(float x,float y){float a=fabsf(x-8);Li l=relief(eish,x,y);if(l.h<=TIEF){Pkt p=di::wandp2(y,x);auf(p,ton(1,.9f),.55f*ss(3.f,.2f,a-6.f)*(y<28)*(y>7));auf(p,ton(1,.9f),.9f*l.li);return p;}
  float n=korn3(a,y,850);Pkt p;if(l.m==2)p=ramp({2,3,4,5},.02f+.92f*l.t+.14f*n-.10f*ss(2.f,.3f,y));else if(l.m==3){p=ramp({1,7,6,4},.05f+.80f*l.t+.10f*n);}
  else{p=ramp({1,2,3,4,5},.02f+.80f*l.t+.16f*n);float s=fabsf(rau(a*.6f,y*.45f,0,0,851)-.5f);auf(p,ton(4,1.f),.45f*ss(.05f,.01f,s));}
  auf(p,ton(8,1.f),(l.m==2?.25f:.55f)*l.gl);auf(p,ton(1,.9f),.85f*l.li);return p;}
// ================= Loch in der Eismauer (Raum 3e): x 0..16, y 0..16 = u 8..24; Mitte ist im Spiel leer =================
static Pkt eisloch(float x,float y){bo::Lage e0=bo::lage(x,y,BR,6,16,1,.3f,1.6f,863);Pkt p=ramp({10,11,12},.40f+.45f*(hsh(e0.id,2,864)-.5f)+.35f*korn3(x,y,865)+.35f*ss(1.2f,.3f,e0.k)*e0.ny);auf(p,ton(9,.9f),.55f*ss(.35f,.05f,e0.k)); // gesprungenes Eis, passt an Mauer und Eisfels
  float X=x-8,Y=y-7.6f,w=atan2f(Y,X);float R=1.02f+.05f*sinf(w*5+.6f)+.04f*sinf(w*9+2.f),r=hypotf(X/7.3f,Y/(Y<0?4.5f:5.7f))/R;float d=(r-1)*5.6f;d=std::min(d,std::max(fabsf(fabsf(X)-3.5f)-.75f+.1f*Y*0,-Y));
  for(P2 z:{P2{6.4f,5.2f},P2{10.4f,4.6f}}){float q=(y-2.4f)/(z.y+1.4f-2.4f),b=.95f*(1-q);if(q>0&&q<1)d=std::max(d,(b-fabsf(x-z.x))*1.2f+.05f);}
  if(d<3.0f){ // aufgeworfene Eisbrocken
    int i=(int)floorf((w+3.1416f)/TAU_*11);float z=(w+3.1416f)/TAU_*11-i,ra=std::min(z,1-z)*3.6f,au=2.5f+.8f*(hsh(i,3,860)-.5f),e=std::min(std::min(d-.35f,au-d),ra);float n=korn3(x,y,861);
    auf(p,ton(9,.9f),.8f*ss(3.0f,2.2f,d));if(e>-.1f){float t=.60f+.20f*(hsh(i,5,862)-.5f)+.25f*n+.22f*ss(1.1f,.4f,e)*(Y>0?1.f:-.3f)-.06f;Pkt q=ramp(ST,t);auf(q,ton(9,.9f),.8f*ss(.34f,.08f,e));auf(p,q,ss(-.08f,.12f,e));}}
  auf(p,ton(9,.45f),ss(.35f,.0f,d));return p;}
// ================= Nische mit Rohrrahmen (Raeume d9, b9): u von aussen, s vom Ende =================
static float rahmen(float u,float s){return rund2(std::max(20-s,0.f),u-12.2f,16.2f,8.75f,5.4f);} // Mittellinie des Rohres; Ende bei s = 0
static Hm nischeh(float u,float s,float v){float d=fabsf(rahmen(u,s)),r=2.95f;Hm h{TIEF,0};if(d<r){float z=2.8f*sqrtf(1-d*d/(r*r));float g=s>7.f?fabsf(remainderf(v,8)):u>7&&u<17?fabsf(u-12.f):9;z-=.55f*ss(.42f,.12f,g);z+=.45f*ss(1.3f,.9f,g)*ss(.42f,.7f,g);h={z,1};}return h;}
static Pkt nische(float x,float y,bool quer,Pkt aussen){ // quer: Wand oben (u = y), sonst linke Wand (u = x)
  auto f=[&](float a,float b)->Hm{float u=quer?b:a,s=quer?a:std::min(b,32-b);return nischeh(u,s,quer?a:b);};Li l=relief(f,x,y);float u=quer?y:x,s=quer?x:std::min(y,32-y),d=rahmen(u,s);float n=fbm(fabsf(remainderf(quer?x:s,8))*.75f+(quer?0:s*.5f),u*.75f,0,0,870)-.5f;
  if(l.h<=TIEF){if(d>0){Pkt p=aussen;auf(p,ton(1,.9f),.7f*ss(5.2f,2.9f,d));auf(p,ton(1,.9f),.9f*l.li);return p;}
    Pkt p=ramp({1,2},.62f*ss(16.f,18.5f,u)*ss(0.f,2.5f,s-6.f),1.f);auf(p,ton(1,.9f),.9f*l.li);return p;}   // Mitte (u 8..16) einfarbig: dieselbe Kachel fuellt anderswo Tueren
  Pkt p=ramp(S1,-.06f+.80f*l.t+.13f*n-.12f*ss(12.f,18.f,u));auf(p,ton(5,1.05f),.45f*l.gl);auf(p,ton(1,.9f),.85f*l.li);return p;}
// ================= Torwaechter neben dem Eingang (Raum 28), 24x32: liegender Drachenkopf, darunter Mauerkrone =================
static float krone28(float x,float y){return x<15.8f?std::min(x-.2f,y-24.2f):std::min(x-.2f,(y-24.2f-(x-15.8f)*.93f)*.732f);} // Kronenlinie: links hoch, rechts schraeg abwaerts; > 0 im Mauerkoerper
static const float AX=13.6f,AY=18.2f;
static float auge28(float x,float y,float&X,float&Y){X=(x-AX)*.80f+(y-AY)*.60f;Y=-(x-AX)*.60f+(y-AY)*.80f;return elli(X,Y,1.95f,3.0f);}
static Hm waechterh(float x,float y){Hm h{TIEF,0};float g=std::max(rund2(x-12.1f,y-16.9f,11.3f,16.2f,3.4f),krone28(x,y)+.55f);if(g>0)return h;h={woelb(g,2.6f,2.6f,.4f),1};
  // Steinmaehne: Straehnen in Boegen um das Auge, nach aussen breiter
  float dx=x-25.5f,dy=y-25.5f,r=hypotf(dx,dy*1.06f),w=atan2f(-dy,-dx),q=r+1.5f*sinf(w*3.2f+.8f)+1.7f*(rau(w*5,r*.16f,0,0,882)-.5f)+.8f*(rau(x*.45f,y*.45f,0,0,883)-.5f);
  float z=q/2.55f;int i=(int)floorf(z);float f=z-i;float s=f<.72f?sinf(f/.72f*1.5708f):cosf((f-.72f)/.28f*1.5708f);float X,Y,e=auge28(x,y,X,Y),fern=ss(.9f,3.2f,e);
  h.h+=(1.35f*s+.35f*hsh(i,4,884))*fern*ss(.0f,1.8f,-g);float z2=z*2.f+.3f*sinf(w*7);h.h-=.28f*ss(.16f,.02f,fabsf(z2-floorf(z2)-.5f))*fern*ss(.4f,.5f,rau(w*4,i*3.f,0,0,885));
  float br=kap(X,Y,-2.9f,2.6f,-2.0f,-3.4f,.9f,1.1f);wb(h,woelb(br,1.1f,1.5f,3.0f),.8f);                          // Braue
  if(e<1.6f)h.h=mixf(h.h,2.7f+.9f*ss(1.6f,.7f,e)*ss(.05f,.5f,e),ss(1.6f,1.0f,e));if(e<.35f){h.h-=1.0f*ss(.35f,.05f,e);if(e<0){h.h=2.2f+1.4f*sqrtf(std::max(0.f,1-X*X/3.8f-Y*Y/9.f));h.m=2;}}
  return h;}
static Pkt waechter(float x,float y){
  float e=krone28(x,y);
  if(e>-.35f){float n=fbm(x*.75f,y*.75f,0,0,880)-.5f;Pkt p=ma::putz(fmodf(x,8),fmodf(y,8));{Pkt q=leer();q.g[12]=p.g[14];q.g[11]=p.g[15];q.boden=0;p=q;}auf(p,ramp({11,12,13},.90f+.15f*n),ss(2.0f,1.7f,e));auf(p,ton(11,1.f),.55f*strich(e-2.05f,.12f,.2f));auf(p,ton(9,.9f),ss(.12f,-.12f,e));return p;}
  Li l=relief(waechterh,x,y);if(l.h<=TIEF)return ton(9,.95f);float n=korn3(x,y,881);Pkt p;
  if(l.m==2){float X,Y;auge28(x,y,X,Y);p=ramp({7,6,5},.10f+.62f*l.t);auf(p,ton(7,.55f),.95f*ss(.62f,.36f,fabsf(X)+.10f*Y*Y*.6f));auf(p,ton(13,1.1f),.95f*ss(.60f,.35f,hypotf(X+.75f,Y+1.1f)));}
  else{p=ramp(ST,.0f+.84f*l.t+.20f*n);auf(p,ton(13,1.f),.25f*l.gl);}
  auf(p,ton(9,.9f),.9f*l.li);return p;}
// ================= Versenkte Treppe, Mitte (Raum 1b): 16x24, passt an ma_grubr =================
static Pkt schachttreppe(float x,float y){float a=fabsf(x-8);Pkt p=ton(9,.95f);float n=fbm(a*.9f,y,0,0,890)-.5f,g=rau(a*3,y*3,0,0,891)-.5f;
  static const float O[]={1.1f,9.3f,16.7f},T[]={4.8f,12.6f,19.3f},U[]={7.5f,14.9f,20.8f},W[]={9.f,7.0f,6.0f},K[]={1.f,.78f,.55f};
  for(int i=0;i<3;i++){float d=std::min(W[i]-a,std::min(y-O[i],U[i]-y));if(d<-.1f)continue;float t=y<T[i]?.62f+.24f*n+.10f*g+.20f*ss(1.1f,.3f,T[i]-y):.88f-.5f*ss(T[i]+1.3f,U[i]+.1f,y)+.12f*n;
    Pkt q=ramp({9,10,11,12},t*K[i]);auf(q,ton(9,.9f),.6f*strich(y-T[i],.08f,.14f));auf(q,ton(9,.95f),(W[i]>8?ss(1.3f,.9f,y):.95f*ss(.34f,.08f,d)));auf(p,q,ss(-.05f,.12f,d));}
  return p;}
// ================= Anschlussstuecke =================
static Pkt zeck(float x,float y){float u=16+x+y,v=x+24-y;if(u<24)return ma::ziegel(u,v+64);return randstein(std::min(u,31.9f),v+8);}
static Pkt schnitt(float x,float y,bool spiegel){float X=spiegel?24-x:x;Pkt p=mauer(X,y+(spiegel?8:0));auf(p,ton(9,.9f),.55f*ss(1.1f,.3f,(y-X)*.707f));return p;}
int main(int c,char**a){(void)c;
  std::vector<Bild>B={{"d18_ruineh",2,3,[](float x,float y){return ruine(y,x);}},{"d18_ruinev",3,2,[](float x,float y){return ruine(x,y);}},{"d18_sandh",2,3,[](float x,float y){return sandstein(24-y,x);}},{"d18_sandv",3,2,[](float x,float y){return sandstein(x,y);}},
   {"d18_wurzeln",3,2,wurzeln},{"d18_eispf",2,4,eispfeiler},{"d18_eisloch",2,2,eisloch},{"d18_fratze",3,4,[](float x,float y){return di::fratze(y,x);}},
   {"d18_nischeh",2,3,[](float x,float y){Pkt o=ma::ziegel(y,x+64);return nische(x,y,true,o);}},{"d18_nischev",3,4,[](float x,float y){return nische(x,y,false,mauer(x,std::min(y,32-y)+8));}},
   {"d18_waechter",3,4,waechter},{"d18_schacht",2,3,schachttreppe},{"d18_zeck",1,1,zeck},{"d18_schnitt",3,3,[](float x,float y){return schnitt(x,y,false);}},{"d18_schnitts",3,3,[](float x,float y){return schnitt(x,y,true);}},
   {"d18_torfuss",1,1,[](float x,float y){return ma::tuer(y+16,x,ma::SCHLOSS,1);}},{"d18_zyklop",1,1,[](float x,float y){return di::zyklop(x,y+24);}}};
  if(const char*n=getenv("NUR")){std::vector<Bild>C;for(auto&b:B)if(b.name.find(n)!=std::string::npos)C.push_back(b);B=C;}
  schreibe(B,a[1]);}
