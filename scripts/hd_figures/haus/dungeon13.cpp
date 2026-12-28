// Dungeons Kachelsatz 13, 15, 17, 20, Teil 1: Wasser, Boeden, Abgrundrand, kleine Steine, Teppichwappen (d13_)
#include "dungeon13.h"
#include "tore6.h"
// ================= Wasserschleier ueber dem Boden (Raum 54, Periode 8, nur die gesetzten Punkte zaehlen) =================
static Pkt schleier13(float x,float y){float n=.5f+.28f*sinf(TAU*(x+y)/8+.9f*sinf(TAU*y/8))+.22f*sinf(TAU*(x-y)/8+1.3f);return ramp({9,10,11},.38f+.34f*n);}
// ================= Laufband laengs x (1b0; in Raum 16 Stroemung): 8x8, oben/unten gespiegelt, Periode 8; Bauform wie bandg() in dinge.cpp, liegend =================
static Pkt band13(float x,float y,int ph){float X=8-y,v=(8-x)-2.45f+ph*8/3.f-1.45f*cosf(X*.7854f)+.2f,r=remainderf(v-2.2f,8);Pkt p=ramp({7,6},.18f+.10f*(rau(X*.75f,v*.5f+64,0,4,391)-.5f)+.5f*ss(2.6f,.4f,r)*ss(.1f,.5f,r));
  auf(p,ton(6,1.18f),.75f*strich(r-.62f,.16f,.16f));auf(p,ton(1,.95f),.95f*strich(r,.34f,.16f));auf(p,ton(1,.95f),.45f*ss(-1.5f,-.2f,r)*(r<0));
  auf(p,ton(1,.9f),ss(1.15f,.85f,y));auf(p,ton(6,1.15f),.55f*strich(y-1.3f,.10f,.14f));return p;}
// ================= Becken (Raum 35): ruhiges Blau 2,3 mit treibenden Lichtflecken 4 =================
static Pkt becken13(float x,float y,int ph){
  static const float B[][5]={{15.4f,.0f,3.9f,2.7f,-.1f},{4.6f,3.9f,3.0f,3.1f,.3f},{10.6f,8.9f,2.7f,1.9f,-.5f},{3.3f,10.8f,1.5f,2.0f,.4f}};static const float G[3]={1.f,.88f,.70f};
  float wx=.5f*sinf(TAU*y/8+ph*1.2f),wy=.45f*sinf(TAU*x/8+1.f+ph*1.2f),d=9,L=0;
  for(auto&b:B){float a=w0(x+wx-b[0],16),c=w0(y+wy-b[1],16),u=a*cosf(b[4])-c*sinf(b[4]),v=a*sinf(b[4])+c*cosf(b[4]),r=hypotf(u/(b[2]*G[ph]),v/(b[3]*G[ph]));if(r<d){d=r;L=-v/b[3];}}
  float n=fbm(x*.5f,y*.5f,8,8,701)-.5f,m=.5f+.5f*sinf(TAU*(x+2*y)/16+1.1f*sinf(TAU*(x-y)/16)+ph*.7f);
  Pkt p=ramp({2,3},.40f+.45f*m+.5f*n+.35f*ss(1.9f,1.1f,d));auf(p,ton(2,.96f),.55f*ss(.35f,.0f,fabsf(d-1.32f))*ss(.2f,-.6f,L));
  float k=ss(1.10f,.72f,d);auf(p,ramp({3,4},.60f+.40f*ss(.95f,.35f,d)+.12f*L),k);auf(p,ton(8,1.f),.42f*ss(.62f,.2f,d)*ss(.0f,.5f,L));
  return p;}
// ================= Glasfliese unter fliessendem Wasser (1ba-1bd): Bauform wie eisfliese() in dinge.cpp, dazu wandernder Glanz =================
static Pkt glasfliese(float x,float y){float e=std::min(x,y),r=rund2(8-x,8-y,7.2f,7.2f,1.1f);float n=.5f*(fbm(x*.6f,y*.6f,0,0,531)+fbm(y*.6f,x*.6f,0,0,531))-.5f;Pkt p=ton(3,1.f+.12f*n);
  auf(p,ton(4,1.f),.22f*ss(.12f,.3f,n)+.10f*ss(4,8,e));float ri=fabsf(.5f*(rau(x*.45f,y*.45f,0,0,533)+rau(y*.45f,x*.45f,0,0,533))-.5f);auf(p,ton(4,1.1f),.45f*ss(.035f,.008f,ri)*ss(1.6f,2.4f,e));
  auf(p,ton(4,1.02f),.92f*strich(r+.75f,.38f,.22f));auf(p,ton(2,.95f),.55f*strich(r+1.5f,.14f,.2f));auf(p,ton(2,.95f),ss(-.30f,-.02f,r));auf(p,ton(9,.9f),.45f*ss(.2f,.9f,r)*ss(.6f,.2f,e));return p;}
static void glanz(Pkt&p,float a,float b,float R){a=fabsf(a);b=fabsf(b);float s=sqrtf(a/R)+sqrtf(b/R);auf(p,ton(4,1.12f),ss(1.12f,.86f,s));auf(p,ton(8,1.f),.6f*ss(.8f,.45f,s));}
static Pkt fliese13(float x,float y,int ph){Pkt p=glasfliese(std::min(x,16-x),std::min(y,16-y));
  static const float A[3]={2.9f,2.0f,1.0f},C[3]={.7f,1.5f,2.2f};glanz(p,x-12.f,y-5.4f,A[ph]);glanz(p,x-5.4f,y-12.2f,C[ph]);return p;}
// ================= Gischt am Fuss des Wasserfalls (1b5), Periode 8 =================
static Pkt gischt(float x,float y,int ph){float k=ph*.9f;Pkt p=ramp({5,6},.35f+.25f*sinf(TAU*x/8+k)*ss(8,3,y),1.f);
  static const float B[][3]={{1.0f,4.4f,2.7f},{5.0f,3.6f,3.2f},{7.4f,6.0f,1.9f},{3.0f,6.5f,1.7f}};
  auto h=[&](float X,float Y){float m=0;int i=0;for(auto&b:B){float a=w0(X-b[0]-.45f*sinf(k+i*2),8),c=Y-b[1]-.4f*sinf(k*1.3f+i),q=1-(a*a+c*c)/(b[2]*b[2]);if(q>0)m=std::max(m,b[2]*sqrtf(q)+.4f*i);i++;}return m;};
  float H=h(x,y);if(H>0){float gy=(h(x,y+.12f)-h(x,y-.12f))/.24f,gx=(h(x+.12f,y)-h(x-.12f,y))/.24f;float l=1/sqrtf(1+gx*gx+gy*gy),t=.30f+.55f*l+.42f*cl(-gy*-1.f*-1.f,-1,1)*(-1)*-1*l;t=.34f+.40f*l+.36f*gy*l;p=ramp({5,6,7},t);auf(p,ton(4,1.05f),.8f*ss(.80f,1.02f,t));auf(p,ton(5,.9f),.8f*ss(.75f,.0f,H));}
  auf(p,ton(5,.85f),.6f*ss(7.0f,8.f,y));return p;}
// ================= Rautenparkett (Raum b4): Steinrauten mit eingeschnittenen Rillen; a Fuge, b, c =================
static Pkt rauten13(float x,float y){float a=w0(x-8,16),b=w0(y,16),e=8-fabsf(a)-fabsf(b);int id=0;if(e<0){a=w0(x,16);b=w0(y-8,16);e=8-fabsf(a)-fabsf(b);id=1;}
  float w=.30f*(rau(x*.75f,y*.75f,12,12,710)-.5f),d=e*.7071f+w;float f=fbm(x*.5f,y*.5f,8,8,711)-.5f,g=bo::korn(x,y,16,712);
  float t=.50f+(id?.05f:0)+.30f*f+.13f*g+.34f*ss(1.35f,.55f,d)*cl(-b*.5f,-1,1);                       // Fase oben hell, unten dunkel
  if(d>1.75f){float r=fabsf(w0(a+.12f*sinf(b*1.4f),2.9f)),in=ss(1.75f,2.15f,d);t+=in*(.16f*ss(.25f,.85f,r)-.30f*ss(.55f,.12f,r));t+=in*.12f*ss(.6f,.2f,fabsf(w0(a+.5f,2.9f)));}
  t-=.22f*strich(d-1.62f,.08f,.2f);t-=.16f*bo::riss(x,y,16,714);
  Pkt p=ramp({10,11,12},t);auf(p,ton(10,.72f),.95f*ss(.42f,.02f,d));return p;}
// ================= Grund des abgelassenen Beckens (0ca): nasse Bruchsteine =================
static Pkt grund13(float x,float y){static const float K[][2]={{3.2f,3.0f},{10.4f,1.4f},{7.4f,7.6f},{13.6f,7.2f},{2.6f,11.0f},{9.8f,13.0f},{15.2f,13.6f}};
  Pkt p=pflaster(x,y,K,7,{10,11,12},.46f,720,16,.62f);float n=rau(x*.375f,y*.375f,6,6,725);auf(p,ton(10,1.05f),.35f*ss(.60f,.78f,n));                                    // Schlick in den Senken
  auf(p,ton(12,1.12f),.35f*ss(.80f,.90f,rau(x*1.5f,y*1.5f,24,24,726))*ss(.55f,.4f,n));return p;}
// ================= Gesprungener Boden (Raum 1e): Boden wie nebenan, Bruchstern in der Mitte =================
static Pkt sprung13(float x,float y){Pkt p=bo::b_sumpf(x,y);static const float Z[][6]={{8.2f,7.9f,5.0f,4.2f,1.2f,3.4f},{8.2f,7.9f,11.4f,5.4f,13.4f,1.3f},{8.2f,7.9f,12.2f,9.6f,15.0f,12.4f},{8.2f,7.9f,6.8f,11.8f,8.4f,15.0f},{8.2f,7.9f,4.4f,9.4f,1.4f,12.2f},{11.4f,5.4f,13.4f,6.0f,15.0f,5.2f},{5.0f,4.2f,5.8f,2.6f,5.0f,1.0f},{12.2f,9.6f,11.6f,12.0f,12.4f,14.0f}};
  auto D=[&](float X,float Y){float wx=.8f*(rau(X*.9f,Y*.9f,0,0,730)-.5f),wy=.8f*(rau(X*.9f,Y*.9f,0,0,731)-.5f),d=9;for(auto&z:Z){float r=hypotf(X-8,Y-8),b=.62f*ss(9.f,1.f,r)+.10f;d=std::min(d,std::min(lin(X+wx,Y+wy,z[0],z[1],z[2],z[3]),lin(X+wx,Y+wy,z[2],z[3],z[4],z[5]))-b);}
    return std::min(d,hypotf(X+wx-8.2f,(Y+wy-7.9f)*1.15f)-1.45f);};
  float d=D(x,y),u=D(x,y-.55f);auf(p,ton(10,.8f),.45f*ss(1.0f,.1f,d));auf(p,ton(12,1.25f),.75f*ss(.18f,-.1f,u)*ss(-.05f,.2f,d));auf(p,ton(9,.9f),ss(.12f,-.14f,d));return p;}
// ================= Abgrund: letzte Steinlage versinkt im Schwarz. u ab Wandfuss 0..16, v laengs (Periode 8), Reihe 7 =================
static Pkt abgrund(float x,float y){float u=std::min(x,y),v=std::max(x,y);if(fabsf(x-y)<.01f)v=u;
  auto f=[&](float X,float Y)->di::Hm{float U=std::min(X,Y),V=std::max(X,Y);bool q=Y<X;di::Hm h{-3,0};for(int r=0;r<3;r++){float o=r&1?0:4,V0=w0(V-o,8);Stein6 s{0,0,4.4f,3.9f,4.2f-1.2f*r,3.4f,741+r,true,1};float a=stein6(s,V0,U-(r*4.6f+.6f));if(a>h.h)h={a,1+r};}(void)q;return h;};
  di::Li l=di::relief(f,x,y);float n=fbm(x*.75f,y*.75f,6,6,745)-.5f,fa=ss(12.f,-1.f,u);Pkt p=ramp({9,10},(.10f+1.05f*l.t)*fa+.25f*n*fa,.42f+.58f*fa);if(u>8)hell(p,ss(17.f,7.f,u)*.9f+.05f);auf(p,ton(9,.55f*fa+.1f),.8f*l.li);return p;}
// ================= Randsteine =================
static Pkt klotz(float x,float y){float a=x-4,b=y-4;auto f=[&](float A,float B){return rund2(A,B,3.55f,3.55f,.9f)+.18f*(rau(A*1.3f+9,B*1.3f+9,0,0,750)-.5f);};float d=f(a,b),n=fbm(x*.8f,y*.8f,0,0,751)-.5f,k=rau(x*3,y*3,0,0,752)-.5f;
  Pkt p=ton(1,.9f),q=ramp({1,7,6},.84f+.22f*n+.08f*k+.42f*fase(f,a,b,1.3f),1.04f);auf(q,ton(7,.8f),.6f*strich(d+1.35f,.10f,.18f));                              // eingetiefter Spiegel
  float r=fabsf(a*.8f+b*.35f-.7f+.7f*(rau(b*1.2f+5,3,0,0,753)-.5f));auf(q,ton(1,.9f),.4f*ss(.16f,.03f,r)*ss(-.6f,-1.4f,d)*ss(-1.2f,.4f,b));teil(p,d,q,.3f);return p;}
static Pkt findling(float x,float y){auto f=[](float X,float Y)->di::Hm{Stein6 s{4.0f,3.75f,3.95f,3.85f,3.8f,3.0f,763,false,0};float h=stein6(s,X,Y);return h>.2f?di::Hm{h+.35f*(fbm(X,Y,8,8,764)-.5f),1}:di::Hm{.1f,0};};
  di::Li l=di::relief(f,x,y,-.25f,-.62f);float n=fbm(x*.9f,y*.9f,7,7,765)-.5f;Pkt p;if(!l.m)p=ramp({9,10},.55f+.4f*n);else{p=ramp({9,10,11,12,13},.04f+.80f*l.t+.18f*n);auf(p,ton(9,.9f),.55f*ss(.80f,.88f,rau(x*1.4f+3,y*1.4f,0,0,766)));}auf(p,ton(9,.9f),.8f*l.li);return p;}
// ================= Fragezeichenblock (Schienenziel) =================
static Pkt frage(float x,float y){auto K=[](float a,float b){return rund2(a-4,b-4,3.75f,3.75f,.8f);};float d=K(x,y);Pkt p=ton(1,.95f);Pkt q=ton(5,1.02f+.10f*(rau(x*2,y*2,0,0,770)-.5f)+.30f*fase(K,x,y,1.0f));auf(q,ton(1,.8f),.35f*strich(d+1.0f,.07f,.12f));
  auto z=[](float a,float b){float r=hypotf(a-4.f,b-2.75f),w=atan2f(b-2.75f,a-4.f),k=9;if(w<1.25f||w>2.95f)k=fabsf(r-1.42f);k=std::min(k,hypotf(a-2.6f,b-2.75f));k=std::min(k,lin(a,b,4.45f,4.05f,4.05f,5.05f));return std::min(k-.62f,hypotf(a-4.05f,b-6.6f)-.72f);};
  float e=z(x,y),s=z(x-.35f,y-.45f);auf(q,ton(1,.85f),.75f*ss(.12f,-.12f,s));auf(q,ton(1,.9f),.9f*ss(.30f,.10f,e));Pkt g=ramp({6,4},.12f+.95f*ss(5.2f,1.6f,y),1.08f);auf(q,g,ss(.08f,-.08f,e));auf(p,q,ss(.05f,-.12f,d));return p;}
// ================= Teppich mit Wappen (Reihe 5: a dunkel, b Feld, c Rand, d, e, f Elfenbein) =================
static Pkt matte(float x,float y){float a=w0(x-8,16),b=w0(y-8,16),A=fabsf(a),B=fabsf(b),d=-rund2(a,b,7.55f,7.55f,.7f);float web=.5f*sinf(x*TAU*1.5f)*sinf(y*TAU*1.5f),n=fbm(A*.5f,B*.5f,0,0,781)-.5f;
  float mu=ss(.30f,-.05f,fabsf(hypotf(8-A,8-B)-3.4f)-.12f)*(d>1.9f);                                      // Viertelkreise in den Ecken
  float t=.50f+.16f*n+.07f*web;Pkt p=ramp({10,11,12},t);float bo=ss(.95f,1.15f,d)*ss(2.15f,1.95f,d);auf(p,ramp({11,12},.85f+.25f*n+.18f*web),bo);auf(p,ton(10,.95f),.6f*strich(d-2.35f,.10f,.18f));auf(p,ton(12,1.f),.55f*mu);
  auf(p,ton(12,1.05f),.45f*ss(.25f,.0f,fabsf(A+B-2.2f)-.18f));auf(p,ramp({10,11},.25f+.2f*web),ss(1.05f,.85f,d));auf(p,ton(9,.95f),ss(.26f,.0f,d));return p;}
static void einlage(Pkt&p,float d,float t){if(d>.8f)return;auf(p,ton(10,.85f),.85f*ss(.55f,.25f,d));auf(p,ramp({13,14,15},t),ss(.10f,-.12f,d));}
static Pkt wappenA(float x,float y){Pkt p=matte(x,y+8);float X=fabsf(x-16),n=fbm(X*.8f,y*.8f,0,0,783)-.5f; // Daemonenmaske mit Strahlenkranz
  static const float S[][3]={{11.6f,2.0f,.85f},{13.4f,4.6f,.95f},{14.0f,7.8f,1.0f},{13.2f,11.0f,.95f},{11.4f,13.6f,.85f}};for(auto&s:S)einlage(p,hypotf(X-s[0],y-s[1])-s[2],.25f+.3f*ss(.6f,-.6f,y-s[1])+.2f*n);
  float kopf=std::max(elli4(X,y-6.4f,9.6f,6.3f),y-10.6f+.02f*X*X);kopf=std::min(kopf,rund2(X,y-10.6f,5.6f,3.6f,1.4f));
  float auge=lin(X,y,2.6f,7.9f,6.6f,4.9f)-(1.15f+.25f*ss(6.f,3.f,X)),iris=hypotf(X-4.4f,y-7.0f)-.72f,nase=lin(X,y,.75f,8.6f,1.2f,9.8f)-.45f,sch=std::min(fabsf(X-2.1f),fabsf(X-4.2f))-.22f;if(y<11.4f)sch=9;sch=std::max(sch,-9.f);float mund=fabsf(y-11.2f+.04f*X*X)-.30f;if(X>5.f)mund=9;
  float loch=std::min(std::min(auge,nase),std::min(sch,mund)),d=std::max(kopf,-loch);d=std::min(d,iris);
  float t=.62f+.25f*n+.32f*ss(7.f,1.f,y)-.25f*ss(9.f,14.f,y)-.22f*ss(6.5f,9.5f,X);t-=.30f*ss(.55f,.12f,X)*ss(9.f,8.f,y);t+=.18f*ss(.5f,.0f,fabsf(X-.85f))*ss(9.f,7.f,y);
  float br=lin(X,y,1.6f,5.7f,6.4f,2.7f);t+=.22f*ss(.6f,.1f,br)-.24f*ss(.6f,.1f,fabsf(br-.9f))*(y>3.6f);einlage(p,d,t);return p;}
static Pkt wappenB(float x,float y){Pkt p=matte(x,y+8);float X=fabsf(x-16),n=fbm(X*.8f,y*.8f,0,0,787)-.5f; // Drachenschaedel zwischen zwei kleinen Totenkoepfen
  float a=X-11.6f,k=std::min(elli4(a,y-4.1f,3.9f,3.5f),rund2(a,y-7.4f,2.1f,2.3f,.7f));float lo=std::min(elli4(fabsf(a)-1.6f,y-4.7f,1.0f,1.25f),hypotf(a,y-6.6f)-.42f);if(y>7.9f)lo=std::min(lo,fabsf(fabsf(a)-.75f)-.2f);
  einlage(p,std::max(k,-lo),.56f+.25f*n+.3f*ss(5.f,1.f,y)-.2f*ss(7.f,9.6f,y));
  float s=std::min(elli4(X,y-5.2f,5.4f,3.5f),kappe(X,y,1.5f,6.5f,.4f,13.6f,3.5f,1.75f));float h=std::min(lin(X,y,3.6f,2.9f,5.8f,1.5f)-.75f,lin(X,y,5.8f,1.5f,6.4f,.4f)-.42f);s=std::min(s,h);
  float l=std::min(lin(X,y,2.2f,6.9f,3.9f,5.4f)-.75f,lin(X,y,.75f,12.4f,1.0f,13.2f)-.32f);if(y>9.6f&&y<13.f)l=std::min(l,fabsf(X-2.55f)-.16f);
  float t=.60f+.25f*n+.30f*ss(6.f,2.f,y)-.38f*ss(9.f,15.f,y)-.25f*ss(.5f,.1f,fabsf(X-1.25f))*ss(5.f,7.f,y)-.2f*ss(.4f,.1f,X);einlage(p,std::max(s,-l),t);return p;}
int main(int,char**a){std::vector<Bild>B;auto tq=tor6({0,true,OFFEN,0,-1});(void)tq;
  B.push_back({"d13_schleier",1,1,schleier13});B.push_back({"d13_raute",2,2,rauten13});B.push_back({"d13_grund",2,2,grund13});B.push_back({"d13_sprung",2,2,sprung13});B.push_back({"d13_abgrund",3,3,abgrund});
  B.push_back({"d13_klotz",1,1,klotz});B.push_back({"d13_findling",1,1,findling});B.push_back({"d13_frage",1,1,frage});B.push_back({"d13_matte",2,2,matte});B.push_back({"d13_wappena",4,2,wappenA});B.push_back({"d13_wappenb",4,2,wappenB});
  for(int i=0;i<3;i++){std::string z(1,"abc"[i]);B.push_back({"d13_band"+z,1,1,[i](float x,float y){return band13(x,y,i);}});B.push_back({"d13_becken"+z,2,2,[i](float x,float y){return becken13(x,y,i);}});
    B.push_back({"d13_fliese"+z,2,2,[i](float x,float y){return fliese13(x,y,i);}});B.push_back({"d13_gischt"+z,1,1,[i](float x,float y){return gischt(x,y,i);}});}
  schreibe(B,a[1]);}
