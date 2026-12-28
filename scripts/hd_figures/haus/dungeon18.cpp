// Dungeons Kachelsatz 18 und 5, Teil 1: Boeden, Maeanderpodest, Treppe, Bruecke, Bodenzeichen (d18_)
#include "dungeon18.h"
typedef std::initializer_list<int> Reihe;
static const float TAU_=6.2831853f;
// ================= Gravierte Platten (Raum 0): a Fuge, b Tiefe, c Flaeche; Spiralranke, verwittert =================
static float ranke(float x,float y){ // S-Ranke aus zwei grossen Spiralen um die Plattenmitte
  static std::vector<P2>K;static std::once_flag f;std::call_once(f,[]{std::vector<P2>A;for(int i=0;i<=30;i++){float q=i/30.f,w=-2.5f+q*TAU_*1.42f,r=.25f+2.75f*powf(q,.9f);A.push_back({-2.55f+r*cosf(w),-2.0f+r*sinf(w)*.95f});}
    K=A;for(int i=(int)A.size()-1;i>=0;i--)K.push_back({-A[i].x,-A[i].y});});
  return zug(x,y,K);}
static Pkt platte(float x,float y){
  float a=wrap(x-8,16),b=wrap(y-8,16),w=.22f*(rau(x*.75f,y*.75f,12,12,600)-.5f),d=-rund2(a,b,7.35f,7.35f,1.1f)+w;float f=fbm(x*.5f,y*.5f,8,8,601)-.5f,g=bo::korn(x,y,16,602);
  float t=.86f+.22f*f+.12f*g+.26f*ss(1.1f,.5f,d)*cl(-b*.6f,-1,1)*(fabsf(b)>fabsf(a)-.4f?1.f:.0f);
  float k=ranke(a,b),k2=ranke(a,b-.42f),ab=1-.55f*ss(.62f,.74f,rau(x*.5f,y*.5f,8,8,603)); // stellenweise abgetreten
  t-=.52f*ab*ss(.62f,.30f,k);t+=.20f*ab*ss(.62f,.30f,k2)*ss(.35f,.6f,k);
  for(P2 e:{P2{4.6f,-4.8f},P2{-4.6f,4.8f}}){float r=hypotf(a-e.x,b-e.y),r2=hypotf(a-e.x,b-.35f-e.y);t-=.42f*ss(.85f,.6f,r);t+=.2f*ss(.85f,.6f,r2)*ss(.6f,.85f,r);}
  t-=.30f*strich(d-1.35f,.07f,.2f);t-=.22f*bo::riss(x,y,16,605);
  Pkt p=ramp({10,11,12},t);auf(p,ton(10,.80f),.95f*ss(.22f,-.10f,d));return p;}
// ================= Moderfels (Raum 91): a dunkel, b, c hell; nasser Stein mit erhabenen Sinterrippen und Blasen =================
static Pkt moder(float x,float y){
  float f=fbm(x*.5f,y*.5f,8,8,613)-.5f,g=bo::korn(x,y,16,614);
  auto hoehe=[](float x,float y){float w=1.5f*sinf(TAU_*(x-y)/16)+.55f*sinf(TAU_*(x-y)/8+.8f)+1.1f*(rau(x*.5f,y*.5f,8,8,610)-.5f);float u=wrap(x+y+w-15.f,16)*.707f,h=1.05f*ss(1.5f,.1f,fabsf(u));
    float v=wrap(x+y-7.f-w*.8f,16)*.707f;h+=.42f*ss(.95f,.1f,fabsf(v))*ss(.42f,.62f,rau(x*.25f,y*.25f,4,4,611));                                                       // schwache Zwischenrippe
    static const float Bl[][3]={{4.6f,3.3f,1.75f},{11.9f,10.9f,1.45f},{2.2f,8.4f,.8f},{9.2f,1.6f,.7f},{13.6f,6.6f,.85f},{6.2f,13.8f,.8f},{9.f,6.4f,.6f}};
    for(auto&b:Bl){float a=wrap(x-b[0],16),c=wrap(y-b[1],16),r=hypotf(a,c)/b[2];if(r<1)h=std::max(h,1.15f*sqrtf(1-r*r)*std::min(b[2],1.2f));else h-=.30f*ss(1.5f,1.f,r);}
    return h+.55f*(fbm(x*.75f,y*.75f,12,12,612)-.5f);};
  const float e=.12f;float hx=(hoehe(x+e,y)-hoehe(x-e,y))/(2*e),hy=(hoehe(x,y+e)-hoehe(x,y-e))/(2*e),h=hoehe(x,y);
  float t=.44f+.26f*f+.12f*g-.20f*cl(hy,-2,2)*-1.f*-1.f-.06f*cl(hx,-2,2)+.12f*h;t+=.0f;t+=(hy<0?.12f*cl(-hy,0,1.5f):0);
  return ramp({10,11,12},t,.99f);}
// ================= Sandduenen: dunkel u, hell o =================
static Pkt duene(float x,float y,int u,int o){
  float w=2.6f*(rau(x*.25f,y*.25f,4,4,620)-.5f)+1.3f*sinf(TAU_*(x-y)/16)+.5f*sinf(TAU_*(x-2*y)/16+1.f),f=fbm(x*.5f,y*.5f,8,8,621)-.5f,g=rau(x*4,y*4,64,64,622)-.5f,g2=rau(x*2,y*2,32,32,623)-.5f;
  float ph=(x+y+w)/16;ph-=floorf(ph);float h=ph<.66f?ss(0,.66f,ph):1-ss(.66f,1.f,ph);            // flacher Luvhang, steilerer Leehang
  float q=(x+y*2+w*1.6f)/4;q-=floorf(q);float r=q<.7f?q/.7f:(1-q)/.3f;                           // feine Rippeln
  float t=.12f+.74f*h+.20f*(r-.5f)*(.35f+.65f*h)+.24f*f+.12f*g+.10f*g2;
  Pkt p=ramp({u,o},t,1.f+.05f*f+.06f*g+.05f*ss(.52f,.64f,ph)*ss(.76f,.68f,ph)-.07f*ss(.72f,.86f,ph)*ss(1.f,.9f,ph));return p;}
// ================= Maeander =================
// Haken der Periode 8 zwischen zwei Leisten; v laengs, h quer 0..H; Abstand zur Linie
static float key(float v,float h,float H){v=fmodf(v+80,8);float d=std::min(h,H-h);d=fabsf(d);
  std::vector<P2>K;(void)K;P2 A{1.3f,H},B{1.3f,1.55f},C{6.6f,1.55f},D{6.6f,H-1.5f},E{3.9f,H-1.5f};if(H<3.5f){B.y=C.y=.0f;D.y=E.y=H*.58f;}
  float k=std::min(std::min(strecke(v,h,A,B),strecke(v,h,B,C)),std::min(strecke(v,h,C,D),strecke(v,h,D,E)));return std::min(d,k);}
static const Reihe BL={1,5,6,7};
// Bruestung: u von aussen 0..16, v laengs. Deckplatte mit eingelegtem Band, dann Innenwand im Schatten
static Pkt brust(float u,float v){float n=fbm(v*.75f,u*.75f,6,0,630)-.5f,g=rau(v*4,u*4,32,0,631)-.5f;Pkt p;
  if(u<10.3f){float t=.66f+.10f*n+.04f*g+.30f*ss(1.9f,1.2f,u)-.10f*ss(3.0f,3.7f,u);p=ramp(BL,t);
    float h=u-4.35f;if(h>-.45f){p=ramp({5,6},.10f+.25f*n,.92f);float k=key(v,h,5.35f),ks=key(v,h-.38f,5.35f);auf(p,ton(1,.95f),.55f*ss(.75f,.35f,ks));auf(p,ramp({6,7},.88f+.4f*n+.2f*g),ss(.52f,.30f,k));}
    auf(p,ton(1,.9f),.55f*strich(u-3.72f,.06f,.16f));}
  else{float r=(u-10.3f)/5;p=ramp({5,6},.18f+.22f*n+.05f*g,1.02f-.22f*r);auf(p,ton(1,.9f),.65f*ss(1.0f,.0f,u-10.3f));auf(p,ton(1,.95f),.35f*strich(fabsf(fmodf(v+4,8)-4)-3.98f,.1f,.14f)*ss(10.8f,11.4f,u));}
  auf(p,ton(1,.95f),std::max(ss(.95f,.65f,u),ss(15.05f,15.35f,u)));return p;}
// Vorderseite unten: b 0..16 ab Oberkante der Deckplatte
static Pkt front(float b,float v){float n=fbm(v*.75f,b*.75f,6,0,640)-.5f,g=rau(v*4,b*4,32,0,641)-.5f;Pkt p;
  if(b<8){float t=.66f+.10f*n+.04f*g+.30f*ss(1.2f,.3f,b);p=ramp(BL,t);float h=b-2.35f;if(h>-.45f){p=ramp({5,6},.10f+.25f*n,.92f);float k=key(v,h,5.1f),ks=key(v,h-.38f,5.1f);auf(p,ton(1,.95f),.55f*ss(.75f,.35f,ks));auf(p,ramp({6,7},.88f+.4f*n+.2f*g),ss(.52f,.30f,k));}
    auf(p,ton(1,.9f),.55f*strich(b-1.72f,.06f,.16f));}
  else{float r=(b-8)/7;p=ramp({5,6},.30f+.25f*n+.06f*g-.25f*r,1.04f-.12f*r);auf(p,ton(1,.9f),.70f*ss(1.1f,.0f,b-8));auf(p,ton(6,1.05f),.35f*strich(b-14.3f,.18f,.2f));
    auf(p,ton(1,.95f),.55f*ss(.30f,.08f,fabsf(fmodf(v+4,8)-4)<3.7f?1.f:fabsf(fabsf(fmodf(v+4,8)-4)-4.f)));}
  auf(p,ton(1,.95f),ss(15.05f,15.35f,b));return p;}
static void gehrung(Pkt&p,float d){auf(p,ton(1,.9f),.75f*ss(.36f,.10f,fabsf(d)*.707f));}
static Pkt podo(float x,float y){bool h=y<x;Pkt p=brust(h?y:x,h?x:y);if(std::min(x,y)<15)gehrung(p,x-y);
  if(std::min(x,y)>3.8f&&std::max(x,y)<8.f){} return p;} // Ecke links oben
static Pkt podu(float x,float y){ // Ecke links unten, Bild ab Zeile 19; Gehrung von (16,8) nach (0,24)
  float b=y-8,e=16-x;if(b<e){Pkt p=brust(x,y);if(b>0)gehrung(p,b-e);if(x+y<23.2f&&0)return p;return p;}
  Pkt p=front(b,x);gehrung(p,b-e);return p;}
static Pkt podend(float x,float y){ // Abschluss der Vorderseite an der Treppe und Treppenwange (8x16)
  if(y<8){Pkt p=front(y,x);if(x>5.6f){float n=fbm(x,y,0,0,650)-.5f;p=ramp(BL,.62f+.12f*n+.3f*ss(6.6f,6.1f,x));auf(p,ton(1,.9f),.8f*strich(x-5.7f,.10f,.16f));}auf(p,ton(1,.95f),ss(7.05f,7.35f,x));return p;}
  y=fmodf(y,8);float n=fbm(x*.75f,y*.75f,0,6,651)-.5f,g=rau(x*4,y*4,0,32,652)-.5f;Pkt p=ramp(BL,.62f+.12f*n+.05f*g+.22f*ss(1.9f,1.2f,x)-.22f*ss(5.0f,6.4f,x)+.16f*ss(1.3f,.7f,y)-.12f*ss(6.6f,7.4f,y));
  float d=-rund2(x-3.6f,y-4,1.55f,2.45f,.3f);auf(p,ton(1,.95f),.75f*ss(-.35f,-.05f,d));auf(p,ramp({5,6},.35f+.3f*n+.25f*ss(-.5f,1.8f,y-4)),ss(-.05f,.15f,d)); // Kassette
  auf(p,ton(1,.92f),.85f*std::max(ss(.42f,.18f,y),ss(7.25f,7.55f,y)));auf(p,ton(1,.95f),std::max(ss(.95f,.65f,x),ss(6.75f,7.05f,x)));return p;}
// Teppich im Podest: a vom Rand, v laengs; 2 Grund, 3 und 4 Muster
static float stoff(float x,float y){return .5f*(sinf(TAU_*x*1.5f)*sinf(TAU_*y*1.5f))+.5f*(rau(x*3,y*3,24,24,660)-.5f);}
static Pkt feld(float x,float y){float n=fbm(x*.5f,y*.5f,4,4,661)-.5f;return ton(2,1.f+.05f*stoff(x,y)+.07f*n);}
static Pkt borte(float a,float v,float x,float y){Pkt p=feld(x,y);float s=stoff(x,y);
  auf(p,ton(2,.80f),.75f*ss(.6f,.9f,a)*ss(6.3f,6.0f,a));float h=a-1.55f,k=key(v,h,4.1f);auf(p,ramp({3,4},.45f+.30f*s,1.f+.06f*s),ss(.56f,.32f,k));auf(p,ton(1,.95f),ss(.95f,.65f,a));return p;}
static Pkt bortecke(float x,float y){bool h=y<x;Pkt p=borte(h?y:x,h?x:y,x,y);float d=fabsf(x-y)*.707f,a=std::min(x,y);if(a>1.2f&&a<6.0f)auf(p,ton(3,1.05f),.9f*ss(.45f,.22f,d));auf(p,ton(1,.95f),ss(.95f,.65f,a));return p;}
static Pkt medaillon(float x,float y){ // Viertel, Mitte (8,8), zu sich selbst gespiegelt
  float a=8-x,b=8-y,r=hypotf(a,b),o=std::max(std::max(a,b),(a+b)*.7071f)*1.02f;Pkt p=feld(x,y);float d=7.75f-o;auf(p,ton(1,.9f),.5f*ss(-.5f,.1f,d));if(d<-.05f)return p;
  float s=stoff(x,y),w=atan2f(b,a);Pkt q=ramp({6,7},.92f+.15f*s);if(d>.95f)q=ramp({5,6},.62f+.2f*s);float bl=2.1f+3.9f*powf(fabsf(cosf(2*w)),1.4f);
  auf(q,ton(5,.95f),.7f*ss(-.45f,-.15f,bl-r)*(d>1.1f));if(d>1.1f)auf(q,ramp({6,7},.95f-.25f*ss(.9f,.1f,bl-r)+.12f*s),ss(-.12f,.14f,bl-r));
  float mi=std::min(a,b);if(r<5.4f&&r>1.9f)auf(q,ton(5,.95f),.65f*ss(.30f,.08f,mi)*ss(5.2f,4.4f,r));auf(q,ton(5,.95f),.9f*strich(r-1.55f,.16f,.16f));auf(q,ton(5,.95f),.85f*strich(d-1.02f,.08f,.16f));
  auf(p,q,ss(-.05f,.18f,d));return p;}
// ================= Treppe: zwei Stufen je Kachel (1 Fuge, 2 Setzstufe, 3 Tritt, 4 Kante) =================
static Pkt stufen(float x,float y){int i=y>=4;float s=y-4*i;float n=fbm(x*.75f,y*1.5f,6,0,670)-.5f,g=rau(x*4,y*4,32,0,671)-.5f;Pkt p;
  if(s<2.05f)p=ramp({2,3,4},.52f+.24f*n+.10f*g+.42f*ss(1.35f,1.75f,s)-.12f*ss(.5f,.0f,s));else p=ramp({1,2},.95f+.25f*n+.1f*g-.75f*ss(2.3f,3.6f,s),1.f);
  auf(p,ton(1,.9f),.55f*strich(s-2.1f,.06f,.14f)+.95f*ss(3.35f,3.7f,s)+.5f*ss(.16f,.0f,s));return p;}
// ================= Holzbruecke (Raum a2): Bohlen quer, zwei Seile laengs =================
static Pkt bruecke(float x,float y){float yy=fmodf(y,8);int i=y>=8;Pkt p=ton(1,.75f);
  float k=.5f*(rau(x*.5f,i*3.f,8,0,680)-.5f),o=1.35f+k,u=6.75f+.5f*(rau(x*.5f,i*3.f+1,8,0,681)-.5f),d=std::min(yy-o,u-yy);
  float st=fabsf(fmodf(x+(i?4.f:12.f)+.15f,16)-8); // Stossfuge, je Bohle versetzt
  d=std::min(d,st-.02f);if(d>0){float g=maser(x,y*1.4f+i*11,682+i,16);float t=.58f+.26f*g+.10f*(i?1:-1)*.6f+.30f*ss(1.1f,.4f,yy-o)-.40f*ss(1.5f,.2f,u-yy);p=ramp({1,7,6,12},.16f+.72f*t);
    for(float nx:{1.6f,8.9f,14.3f}){float r=hypotf(fabsf(fmodf(x-nx-(i?1.5f:0)+24,16)-8)-8.f,yy-4.1f);r=hypotf(8-fabsf(fmodf(x-nx-(i?1.5f:0)+32,16)-8),yy-4.1f);auf(p,ton(1,.9f),.75f*ss(.42f,.2f,r));}
    auf(p,ton(1,.85f),.92f*ss(.40f,.12f,d));}
  for(float c:{3.5f,12.5f}){float z=x-c-.12f*sinf(TAU_*y/8);float e=1.12f-fabsf(z);auf(p,ton(1,.8f),.65f*ss(-.9f,-.1f,e));if(e>-.05f){float w=z*1.1f+y*1.f;float r=.5f+.5f*sinf(TAU_*w/2);Pkt q=ramp({9,11,12,13},.30f+.55f*r+.22f*(1-fabsf(z))-.10f*z);auf(q,ton(1,.9f),.75f*ss(.26f,.04f,e));auf(p,q,ss(-.05f,.12f,e));}}
  return p;}
// ================= Widderschaedel im Fliesenfeld (Raum 17), 32x16, symmetrisch =================
static Pkt fliesen(float x,float y){x=fmodf(x+160,16);y=fmodf(y+160,16);return ma::polster(x>8?16-x:x,y>8?16-y:y);}
static float horn(float a,float y,float&l,float&br){static const P2 K[]={{1.9f,4.3f},{3.8f,2.5f},{6.8f,1.5f},{10.0f,1.8f},{12.7f,3.9f},{13.7f,7.2f},{12.7f,10.4f},{10.0f,11.9f},{7.5f,10.9f},{6.9f,8.7f},{8.3f,7.5f}};
  float b=99,L=0;for(int i=0;i<10;i++){float dx=K[i+1].x-K[i].x,dy=K[i+1].y-K[i].y,q=hypotf(dx,dy),t=cl(((a-K[i].x)*dx+(y-K[i].y)*dy)/(q*q),0,1),d=hypotf(a-K[i].x-t*dx,y-K[i].y-t*dy),s=L+t*q,r=1.9f*(1-s/33.f);if(d-r<b){b=d-r;l=s;br=r;}L+=q;}return b;}
static Hm schaedelh(float x,float y){float a=fabsf(x-16);Hm h{TIEF,0};float l=0,r=1;float d=horn(a,y,l,r);if(d<0){float q=cl(-d/r,0,1);ob(h,2.2f*sqrtf(1-(1-q)*(1-q))+.38f*(1-l/33)*cosf(TAU_*l/1.75f)*ss(.0f,.5f,-d),1);}
  float s=std::max(elli(a,y-5.9f,3.5f,3.4f),TIEF);wb(h,woelb(s,2.6f,2.4f,1.2f),.8f);wb(h,woelb(kap(a,y,0,7.f,0,13.2f,2.3f,1.35f),1.7f,2.2f,1.2f),.8f);wb(h,woelb(kap(a,y,2.2f,5.2f,3.9f,6.3f,.9f,.5f),.8f,1.2f,1.6f),.6f);
  if(h.h>TIEF){float e=elli((a-1.85f)*.9f+(y-7.1f)*.35f,(y-7.1f)-(a-1.85f)*.3f,.95f,1.15f);if(e<.25f){h.h=std::min(h.h,.6f+2.f*ss(-.1f,.25f,e));if(e<0)h.m=2;}float na=hypotf((a-.6f)*1.3f,y-12.6f);if(na<.5f){h.h-=1.2f*ss(.5f,.2f,na);if(na<.34f)h.m=2;}
    if(a<.3f&&y>8.6f&&y<11.8f)h.h-=.25f;}
  return h;}
static Pkt schaedel(float x,float y){Pkt p=fliesen(x,y+8);Li l=relief(schaedelh,x,y);if(l.h<=TIEF){float s=0;for(int i=1;i<4;i++)if(schaedelh(x,y-i*.35f).h>TIEF)s=std::max(s,.55f-.12f*i);auf(p,ton(9,.9f),s);auf(p,ton(9,.9f),.75f*l.li);return p;}
  if(l.m==2)return ton(10,.62f);float n=fbm(fabsf(x-16)*.9f,y*.9f,0,0,690)-.5f;p=ramp({9,13,14,15},.24f+.80f*l.t+.14f*n);auf(p,ton(9,.9f),.8f*l.li);return p;}
// ================= Bewegliche Bodenscheibe (Raum a9): dicker Stein, unten sichtbare Kante (9) =================
static Pkt scheibe(float x,float y){Pkt p=bo::b_scheiben(x,y);float a=x-8,b=y-7.35f,f=fbm(x*.6f,y*.6f,0,0,700)-.5f,g=bo::korn(x,y,16,701);auto okt=[](float a,float b){a=fabsf(a);b=fabsf(b);return std::max(std::max(a,b),(a+b)*.735f);};
  float d=7.0f-okt(a,b),k=7.0f-okt(a,std::min(b,b-1.25f>0?b-1.25f:(b>0?0.f:b)));bool in=d>0;if(!in){if(b>0&&k>-.3f){auf(p,ton(9,.9f),ss(-.3f,.0f,k));auf(p,ton(10,1.f),.45f*strich(b-7.4f,.12f,.2f)*ss(3.5f,2.5f,fabsf(a))*0);}else auf(p,ton(10,.72f),.75f*ss(-.8f,-.1f,d));return p;}
  float ny=-b/7;float t=.62f+.28f*f+.10f*g+.42f*ss(1.2f,.5f,d)*cl(ny*1.6f,-1,1)-.02f*b;t+=.22f*strich(d-1.9f,.10f,.2f)-.26f*strich(d-1.55f,.06f,.2f);
  float r=hypotf(a,b);t-=.34f*strich(r-1.9f,.12f,.2f);t+=.2f*strich(r-2.25f,.10f,.2f)*ss(-.5f,1.f,b/2);Pkt q=ramp({10,11,12},t,1.03f);auf(q,ton(10,.80f),.9f*ss(.32f,.05f,d));return q;}
// ================= Strom (animiert): 2 Grund, 3 Band, 7 Kern; Wellen treffen Kachelgrenzen waagerecht, die Kachel wird gekippt =================
static Pkt strom(float x,float y,int ph){float w=cosf(TAU_*y/8),X=fmodf(x+80-3.9f-1.15f*w+ph*8/3.f,8)-4;X=-X;(void)X;float z=fmodf(x+84-3.9f-1.15f*w+ph*8/3.f,8)-4; // -4..4 um das Band
  float n=rau(x*.5f,fabsf(y-4)*.5f,4,0,710)-.5f;Pkt p=ramp({2,3},.06f+.12f*n+.16f*strich(fabsf(z)-3.2f,.3f,.5f),1.f+.12f*n);float b=1.75f+.25f*w;auf(p,ton(2,.84f),.6f*ss(b+1.1f,b+.1f,fabsf(z)));auf(p,ramp({2,3},.80f+.25f*ss(.9f,.1f,fabsf(z))+.2f*n,1.02f),ss(b+.12f,b-.25f,fabsf(z)));
  float k=z+.55f;auf(p,ton(7,1.06f),.95f*ss(.62f,.28f,fabsf(k)));auf(p,ton(6,1.15f),.55f*ss(.28f,.05f,fabsf(k)));return p;}
int main(int c,char**a){(void)c;
  std::vector<Bild>B={{"d18_platte",2,2,platte},{"d18_moder",2,2,moder},{"d18_duene",2,2,[](float x,float y){return duene(x,y,12,11);}},{"d18_duene5",2,2,[](float x,float y){return duene(x,y,7,6);}},
   {"d18_podo",3,3,podo},{"d18_podu",4,3,podu},{"d18_podend",1,2,podend},{"d18_borte",2,1,[](float x,float y){return x<8?bortecke(x,y):borte(y,x,x,y);}},{"d18_bortv",1,1,[](float x,float y){return borte(x,y,x,y);}},{"d18_feld",1,1,feld},{"d18_medaillon",1,1,medaillon},
   {"d18_stufen",1,1,stufen},{"d18_bruecke",2,2,bruecke},{"d18_schaedel",4,2,schaedel},{"d18_scheibe",2,2,scheibe}};
  for(int i=0;i<3;i++)B.push_back({std::string("d18_strom")+"abc"[i],1,1,[i](float x,float y){return strom(x,y,i);}});
  schreibe(B,a[1]);}
