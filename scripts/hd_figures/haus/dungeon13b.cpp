// Dungeons Kachelsatz 13, 15, 17, 20, Teil 2: Felspanzer, Augenpfosten, Eiszapfen, Treppenschacht, Gitter, Wehr, Meisterschloss (d13_)
#include "dungeon13.h"
#include <mutex>
#include "tore6.h"
using di::Hm;using di::Li;using di::relief;using di::woelb;using di::kugel;
// ================= Felspanzer (Raum a4) 80x64: Bruchplatten um einen Kamm, zwei Hoehlungen, unten der Hals. Reihe 4: 5 Fuge, 6 7 Schatten, 2 3 4 Licht, 1 Glanz =================
static const std::vector<Stein6>&platten(){static std::vector<Stein6>S;static std::once_flag f;std::call_once(f,[]{
  float P[][6]={{12.6f,8.0f,10.4f,7.6f,11.f,5.6f},{24.6f,12.8f,4.6f,5.0f,8.6f,4.6f},{30.0f,22.6f,8.6f,10.6f,8.8f,5.4f},{31.6f,36.4f,6.4f,6.0f,7.2f,5.0f},{21.6f,33.6f,7.0f,6.2f,8.6f,5.0f},{6.9f,32.6f,5.0f,6.8f,9.6f,4.4f},
    {13.8f,33.4f,4.6f,4.4f,8.4f,4.0f},{12.2f,43.6f,8.6f,7.4f,9.4f,4.8f},{25.4f,44.6f,6.8f,6.6f,7.8f,4.8f},{34.4f,46.8f,5.2f,7.4f,5.8f,4.6f},{4.2f,49.6f,4.2f,5.4f,7.0f,4.2f},{21.6f,53.6f,6.6f,5.0f,6.8f,4.6f},{12.4f,54.6f,5.4f,4.8f,6.8f,4.2f},{29.4f,54.8f,5.2f,4.8f,5.4f,4.2f},{9.6f,59.6f,4.6f,4.4f,5.2f,4.f},{16.2f,60.2f,5.0f,3.8f,5.0f,4.f},
    {20.6f,21.4f,3.6f,5.4f,6.8f,4.2f},{7.0f,20.4f,3.0f,4.4f,7.2f,3.8f},{19.6f,16.2f,3.8f,3.4f,7.2f,3.8f},{37.4f,30.8f,3.6f,5.6f,5.2f,4.f},{36.2f,56.f,4.f,4.f,4.2f,4.f}};
  int s=801;for(auto&p:P)S.push_back({p[0],p[1],p[2]*.95f,p[3]*.95f,p[4],p[5]*1.25f,s++,false,0});});return S;}
static float auge13(float X,float y){float n=1.9f*(rau(X*.42f+3,y*.42f+9,0,0,829)-.5f),a=X-13.2f,b=y-22.6f;return std::max(std::max(fabsf(a)-5.6f,fabsf(b)-5.4f),(fabsf(a+.25f*b)+fabsf(b)-7.6f)*.75f)+n;}
static Hm panzerh(float x,float y){float X=fabsf(x-40);Hm h{0,0};int i=1;for(auto&s:platten()){float a=stein6(s,X,y);if(a>h.h)h={a,i};i++;}
  float e=auge13(X,y);if(e<.5f)h.h-=6.5f*ss(.5f,-1.6f,e);                                                                                   // Hoehlung faellt nach innen ab
  float br=3.3f+.9f*ss(3.5f,.5f,fabsf(y-18.5f))-.9f*ss(24.f,46.f,y)-1.0f*ss(6.f,1.f,y),q=X/br;                                           // Kamm: Wirbel an Wirbel
  if(q<1&&y>1.2f&&y<53){float w=fabsf(w0(y-18.5f,7.2f)),k=11.8f-.075f*y+3.4f*sqrtf(1-q*q)*(1-.10f*(1-q))-1.7f*ss(2.7f,3.6f,w)*(.5f+.5f*q)+1.2f*ss(3.5f,.5f,fabsf(y-18.5f))-1.0f*ss(.3f,.0f,fabsf(X-.0f))*0;if(k>h.h)h={k,40};}
  h.h+=.55f*(fbm(X*.7f,y*.7f,0,0,830)-.5f)+.16f*(rau(X*2.4f,y*2.4f,0,0,831)-.5f);return h;}
static Pkt panzer(float x,float y){Li l=relief(panzerh,x,y);float X=fabsf(x-40),n=fbm(X*.45f,y*.8f,0,0,833)-.5f,k=rau(X*3,y*3,0,0,834)-.5f,e=auge13(X,y);
  float hoch=.80f*ss(52.f,0.f,y)+.16f*ss(20.f,0.f,X);                                                                                     // Schein faellt von oben auf den Panzer
  float t=.03f+std::max(0.f,l.t-.22f)*(.62f+.85f*hoch)+.15f*n+.05f*k;t-=.10f*ss(.80f,.90f,rau(X*1.3f,y*1.3f,0,0,835));float ri=fabsf(fbm(X*.32f+3,y*.32f,0,0,836)-.5f);t-=.20f*ss(.016f,.003f,ri);
  if(l.m==40)t+=.10f*ss(50.f,20.f,y);t-=.16f*ss(4.f,1.5f,l.h);Pkt p=ramp({5,6,7,2,3,4},t);auf(p,ton(1,1.f),(.55f*l.gl+.35f*ss(.95f,1.1f,t))*ss(30.f,8.f,y));
  auf(p,ton(6,1.f),.35f*ss(.45f,.15f,l.t)*ss(.3f,.0f,fabsf(n)));auf(p,ton(5,.92f),.85f*l.li);auf(p,ton(5,.85f),.95f*ss(1.6f,.5f,l.h));
  auf(p,ton(5,.80f),ss(-.4f,-3.4f,e)*.97f);auf(p,ton(5,.8f),.6f*ss(.2f,-.6f,e));
  float um=y<33?powf(X/38.2f,2.4f)+powf((33-y)/32.f,2.4f):powf(X/38.2f,3)+powf((y-33)/30.5f,3);auf(p,ton(5,.9f),.92f*ss(.905f,1.0f,um));return p;}   // runder Umriss: aussen dunkel gefasst
// ================= Augenpfosten am Ausgang (Raum 24) 24x32: geschnitztes Astauge, Maserung umfliesst es, unten Wurzelfuss im Licht =================
static const float AX=11.6f,AY=14.6f;
static float stromlinie(float x,float y,float&r){float a=x-AX,b=(y-AY)*.86f;r=hypotf(a,b);float R=6.6f,q=r<R?0:1-R*R/(r*r);return a*q;}
static Hm pfosth(float x,float y){float r,s=stromlinie(x,y,r),k=(x-12)/13.5f;Hm h{4.6f*sqrtf(std::max(.05f,1-k*k)),1};
  float ok=std::max(fabsf(x-AX),std::max(fabsf(y-AY)*.86f,(fabsf(x-AX)+fabsf(y-AY)*.86f)*.7071f)),R=.55f*r+.45f*ok;                    // leicht achteckige Ringe
  float w=.8f*(rau(x*.35f,y*.22f,0,0,841)-.5f);if(R>6.5f)h.h+=1.05f*cosf((s+w)*TAU/2.55f)*ss(6.5f,7.4f,R);
  if(R<=6.9f){h.h=5.2f+1.5f*ss(6.9f,5.9f,R)-1.9f*ss(5.1f,4.5f,R)+1.7f*ss(4.0f,3.4f,R)-3.0f*ss(2.7f,2.0f,R);h.m=2;float p=hypotf(x-AX,y-AY-.3f);if(p<1.75f){h.h=4.6f+1.9f*sqrtf(1-p*p/3.1f);h.m=3;}}
  float fu=25.6f-.040f*(x-AX)*(x-AX);if(y>fu-.2f){float b=ss(fu-.2f,fu+1.2f,y);float z=6.9f+.9f*fabsf(cosf((x-AX)*TAU/(9.f+.35f*(y-26))))-.045f*(y-fu)*(y-fu);h.h=mixf(h.h,z,b);if(b>.5f)h.m=4;}
  if(y<1.6f)h.h-=2.2f*ss(1.6f,.2f,y);h.h+=.30f*(rau(s*3.1f+40,y*.35f,0,0,843)-.5f);return h;}
static Pkt pfosten13(float x,float y){Li l=relief(pfosth,x,y);float r,s=stromlinie(x,y,r);float n=rau(s*2.2f+50,y*.28f,0,0,845)-.5f,g=rau(s*5+90,y*.5f,0,0,846)-.5f;
  float t=.02f+.78f*l.t+.13f*n+.08f*g+(l.m==4?.16f+.16f*ss(25.f,30.5f,y):.06f*ss(20.f,26.f,y))-.10f*ss(9.f,12.5f,fabsf(x-12));if(l.m==3)t=.25f+.9f*l.t;
  Pkt p=ramp({1,2,3,4,5},t);auf(p,ton(5,1.08f),.35f*l.gl);auf(p,ton(1,.9f),.9f*l.li);auf(p,ton(1,.9f),.9f*ss(.9f,.3f,y));auf(p,ton(1,.9f),.7f*ss(31.0f,31.9f,y));auf(p,ton(1,.9f),.75f*std::max(ss(.7f,.1f,x),ss(23.3f,23.9f,x)));if(l.m==3)auf(p,ton(5,1.2f),.8f*ss(.7f,.35f,hypotf(x-AX+.5f,y-AY+.35f)));return p;}
// ================= Gefrorener Quell in der Eiswand (Raum 1e) 16x24, Periode 16: Zapfen ueber Zapfen, zwei blaue Eisaugen =================
static Hm eish(float x,float y){float a=w0(x-7.6f,16),A=fabsf(a);Hm h{.4f,0};auto o=[&](float v,int m){if(v>h.h)h={v,m};};
  float br=2.5f+.255f*y+.45f*sinf(y*.9f+a*.3f);if(y>.8f&&A<br)o(1.2f+4.6f*sqrtf(std::max(0.f,1-(A/br)*(A/br)))*ss(.8f,3.f,y)*1.f,A<br?1:0);                    // Hauptzapfen, nach unten breiter
  float B=8-A;{float bb=1.5f*ss(9.f,15.f,y);if(bb>.1f&&B<bb)o(.8f+2.4f*sqrtf(1-B*B/(bb*bb)),2);}                              // schmaler Zapfen in der Luecke
  o(kugel(A,y-20.8f,8.6f,5.6f,5.6f,1.6f),3);
  float wx=1.3f*(rau(x*.5f,y*.5f,8,0,855)-.5f),wy=1.3f*(rau(x*.5f,y*.5f,8,0,856)-.5f);float r=hypotf(a+wx+.3f,(y+wy-6.4f)*.78f)*1.15f,q=hypotf(a+wx-.3f,(y+wy-14.2f)*.80f);h.h+=.9f*ss(.9f,.1f,fabsf(r-2.75f))-1.3f*ss(2.2f,1.2f,r);h.h+=.8f*ss(1.0f,.1f,fabsf(q-3.7f))-2.2f*ss(3.0f,1.6f,q);
  if(r<2.1f||q<2.9f)h.m=5;h.h-=.45f*ss(.42f,.05f,fabsf(w0(a+.5f*sinf(y*.7f),3.4f)))*(h.m==1&&r>3.6f&&q>4.7f?1:0);if(h.m)h.h+=.35f*(fbm(x*.5f,y*.75f,8,0,851)-.5f);return h;}
static Pkt eisquell(float x,float y){Li l=relief(eish,x,y);float n=fbm(x*.5f,y*.5f,8,0,853)-.5f,k=rau(x*2,y*2,32,0,854)-.5f;float t=.02f+.84f*l.t+.20f*n+.06f*k+.16f*ss(12.f,23.f,y);
  if(l.m==5)t=.12f+.38f*l.t+.15f*n;Pkt p=ramp({1,2,3,4,5},t);if(l.m==0)p=ramp({1,2},.34f+.5f*n+.25f*ss(4.f,20.f,y));auf(p,ton(5,1.05f),(l.m?.55f:0.f)*l.gl);auf(p,ton(1,.95f),.7f*l.li);auf(p,ton(1,.9f),.8f*ss(1.2f,.1f,y));return p;}
// ================= Treppe im Schacht (Raum 1f) 16x24: drei Stufen, nach unten dunkler; Reihe 2: 9 a b c =================
static Pkt schachtstufen(float x,float y){float X=fabsf(x-8);Pkt p=ton(9,.95f);static const float Y[][4]={{.9f,5.6f,8.4f,8.6f},{9.6f,12.8f,15.2f,7.2f},{16.0f,18.2f,20.0f,6.2f}};
  for(int i=0;i<3;i++){auto&s=Y[i];if(y<s[0]||y>s[2]||X>s[3]+.2f)continue;float n=fbm(X*.7f,y*.7f,0,0,861+i)-.5f,un=.5f*(rau(X*.7f,i*3.f,0,0,865)-.5f),k=s[1]+un,t,dz=1-.23f*i;
    if(y<k)t=.62f+.20f*n+.34f*ss(k-1.4f,k-.4f,y)-.30f*ss(s[0]+1.1f,s[0],y)-.12f*ss(2.8f,.5f,X)*ss(s[0]+.5f,k-1,y);else t=.36f+.16f*n-.20f*ss(k,s[2],y);
    t-=.20f*ss(.22f,.05f,fabsf(X-(i&1?4.6f:2.9f)-.4f*n));Pkt q=ramp({9,10,11,12},t*dz);auf(q,ton(9,.9f),.85f*ss(.2f,.04f,fabsf(y-k-.12f)));auf(p,q,ss(s[3]+.05f,s[3]-.25f,X)*ss(s[0],s[0]+.25f,y)*ss(s[2],s[2]-.3f,y));}
  return p;}
// ================= Abflussgitter in der Seitenwand (Raum 16) 16x32: rostiger Rahmen, zum Becken offen; 6 7 Rost, 4 Niete, 1 dunkel =================
static float stab(float d,float w){float q=d/w;return q*q>=1?0:sqrtf(1-q*q);}
static Pkt abfluss(float x,float y){if(y>16)y=32-y;float b=y-16,B=fabsf(b);Pkt p=ton(1,.92f);float n=fbm(x*.7f,B*.7f,0,0,871)-.5f,k=rau(x*3,B*3,0,0,872)-.5f;
  auto f=[](float X,float Y){return rund2(X-16.f,Y-16,15.0f,14.8f,3.6f);};auto g=[](float X,float Y){return rund2(X-16.f,Y-16,10.8f,10.4f,2.6f);};float d=f(x,y),i=g(x,y);
  if(i<0){p=ton(1,.80f);auf(p,ramp({1,2},.5f),.35f*ss(6.f,14.f,x)*ss(9,2,B));
    auto st=[&](float q,float l){float w=1.05f,z=stab(q,w);if(z<=0)return;float t=.05f+.75f*z-.30f*q/w+.25f*n+.12f*k;(void)l;Pkt r=ramp({1,7,6},t,1.f+.35f*ss(.5f,.9f,z)*ss(.2f,-.5f,q));auf(p,r,ss(1.f,.8f,fabsf(q)/w));};
    auto sch=[&](float q){auf(p,ton(1,.7f),.6f*ss(1.9f,.9f,fabsf(q-.6f)));};
    for(float v:{8.8f,13.2f}){sch(x-v);st(x-v,y);}for(float v:{-4.6f,4.6f}){auf(p,ton(1,.7f),.7f*ss(1.8f,.9f,fabsf(b-v-.5f)));st(b-v,x);for(float u:{8.8f,13.2f}){float r=hypotf(x-u,b-v);auf(p,ton(1,.8f),.8f*ss(1.55f,1.25f,r));auf(p,ramp({7,6,4},.55f+.5f*ss(.8f,-.8f,b-v)-.2f*r),ss(1.3f,1.05f,r));}}
    auf(p,ton(1,.8f),.75f*ss(-1.8f,.0f,i));}
  else if(d<0){auto R=[&](float X,float Y){return std::max(f(X,Y),-g(X,Y));};float t=.70f+.32f*n+.12f*k+.42f*fase(R,x,y,1.4f);t-=.35f*ss(.60f,.72f,rau(x*.8f,B*.8f,0,0,874));Pkt q=ramp({1,7,6},t,1.10f);auf(q,ton(1,.9f),.55f*strich(std::max(d,-i)+.35f,.12f,.14f));
    for(auto&z:{Pt2{2.9f,0.f},Pt2{2.9f,6.2f},Pt2{3.4f,11.2f},Pt2{8.8f,12.7f},Pt2{13.4f,12.7f}}){float r=hypotf(x-z.x,B-z.y);auf(q,ton(1,.9f),.8f*ss(1.15f,.85f,r));auf(q,ramp({2,4,5},.35f+.6f*ss(.7f,-.7f,b-(b<0?-z.y:z.y))),ss(.85f,.6f,r));}
    p=q;auf(p,ton(1,.9f),ss(-.4f,-.1f,d));}
  return p;}
// ================= Wehr in der Beckenwand (Raum 16) 32x16: Steinpfosten, dunkler Schlitz, zwei Eisenstangen; Reihe 2 1..5 =================
static Pkt wehr(float x,float y){float X=fabsf(x-16);Pkt p=ton(1,.85f);float n=fbm(X*.7f,y*.7f,0,0,881)-.5f,k=rau(X*3,y*3,0,0,882)-.5f;
  if(X<10.4f){float r=w0(y-1.f,3.4f);auf(p,ramp({1,2},.55f+.4f*n),.55f*ss(1.1f,.3f,fabsf(r))*ss(13.f,2.f,y));                                           // Rueckwand, Fugen im Dunkel
    for(auto&s:{Pt2{4.9f,1.25f},Pt2{9.3f,1.05f}}){auf(p,ton(1,.75f),.8f*ss(s.y+1.1f,s.y+.1f,fabsf(y-s.x-.7f)));float q=(y-s.x)/s.y;if(fabsf(q)<1){float t=.30f+.62f*sqrtf(1-q*q)-.32f*q+.12f*n+.06f*k;auf(p,ramp({1,2,3,4,5},t-(s.x>7?.10f:0)),ss(1.f,.82f,fabsf(q)));}}}
  if(y>12.2f){float t=.42f+.25f*n+.06f*k+.34f*ss(13.4f,12.5f,y)-.30f*ss(13.6f,15.8f,y);Pkt q=ramp({1,2,3,4},t);auf(q,ton(1,.9f),.7f*ss(.2f,.05f,fabsf(fabsf(X-5.4f)-0.f)));auf(p,q,ss(12.2f,12.5f,y)*ss(15.9f,15.6f,X));}
  auto f=[](float A,float Y){return rund2(A-12.3f,Y-6.8f,2.35f+.05f*Y,6.6f,.7f);};float d=f(X,y);if(d<.6f){float q=(X-12.3f)/2.6f;Pkt s=ramp({1,2,3,4,5},.34f+.50f*sqrtf(std::max(0.f,1-q*q))-.24f*q+.16f*n+.06f*k+.25f*fase(f,X,y,1.1f)-.022f*y);
    auf(s,ton(1,.9f),.6f*strich(y-2.7f,.10f,.14f)+.5f*strich(y-10.9f,.10f,.14f));for(float v:{4.9f,9.3f}){float r=hypotf(X-10.6f,y-v);auf(s,ton(1,.9f),.7f*ss(1.7f,1.2f,r));}teil(p,d,s,.42f);}
  if(X>15.0f)auf(p,ton(1,.9f),.7f*ss(15.0f,15.9f,X));auf(p,ton(1,.9f),.85f*ss(.5f,.0f,y));return p;}
// ================= Meisterschloss im Hoehlentor (001, 011): gekreuzte Baender ueber der Tuer aus tore6.h, grosse Schluessellochplatte =================
static Maler meister(){Tor6 t;t.typ=OFFEN;t.zeichen=0;t.schloss=true;Maler T=tor6(t);return [T](float x,float y){Pkt p=T(x,y);float w=x-16,W=fabsf(w),u=y-15.2f,U=fabsf(u);if(W>9.2f||U>8)return p;float n=fbm(W*.8f,y*.8f,0,0,891)-.5f;
  float b=fabsf(W*.72f-U*.80f)*.93f-1.25f;if(W<8.2f&&U<7.2f){if(b<.7f)auf(p,ton(9,.85f),.85f*ss(.75f,.2f,b));if(b<0){Pkt q=ramp({9,10,11,12,13},.60f+.2f*n+.30f*ss(-.3f,-1.f,b)*(u<0?1.f:.5f)-.018f*(y-8));float r=hypotf(W-6.0f,U-5.4f);auf(q,ton(9,.9f),.7f*ss(1.1f,.8f,r));auf(q,ton(13,1.08f),ss(.8f,.55f,r));auf(p,q,ss(0.f,-.2f,b));}}
  auto K=[](float a,float v){a=fabsf(a);return std::max(std::max(a-4.9f,fabsf(v)-5.0f),(a+fabsf(v)-7.2f)*.7071f);};float d=K(w,u);if(d<.7f){auf(p,ton(9,.85f),.9f*ss(.7f,.25f,d));Pkt q=ramp({9,10,11,12,13},.62f+.18f*n+.36f*fase(K,w,u,1.3f)-.012f*(y-10));auf(q,ton(9,.9f),.55f*strich(d+1.4f,.09f,.15f));
    float l=std::min(hypotf(w,u+1.1f)-1.75f,std::max(W-.62f-.22f*(u+.2f),fabsf(u-1.2f)-2.0f));auf(q,ton(13,1.05f),.6f*ss(.5f,.15f,l)*(u>-.5f||1));auf(q,ton(9,.7f),ss(.12f,-.12f,l));auf(p,q,ss(.05f,-.15f,d));}
  return p;};}
int main(int,char**a){std::vector<Bild>B;const char*N=getenv("NUR");auto neu=[&](const char*n,int w,int h,Maler f){if(!N||strstr(n,N))B.push_back({n,w,h,f});};
  neu("d13_panzer",10,8,panzer);neu("d13_pfosten",3,4,pfosten13);neu("d13_eisquell",2,3,eisquell);neu("d13_stufen",2,3,schachtstufen);neu("d13_abfluss",2,4,abfluss);neu("d13_wehr",4,2,wehr);neu("d13_meister",4,3,meister());
  schreibe(B,a[1]);return 0;}
