// Satz 12, Raum 90: Schleimsee (BG1, Reihe 5: 1 dunkel 2 3 4 5 Glanz) mit pulsendem Becken; das Becken teilt Kacheln mit den Wasserfaellen in Raum 66. Boden darunter.
#define main boeden_main
#include "boeden_neu.cpp"
#undef main
struct P2{float x,y;};
#include "dungeon9k.h"
static Pkt see(float x,float y){return ton(4,1.f+.05f*(fbm(x,y,8,8,701)-.5f));}
// Die Umrisskacheln sind nur in groben Stufen durchsichtig: ausserhalb der Kontur Bodenton, damit die Stufen verschwinden
static void aussen(Pkt&p,float d){auf(p,ton(4,.64f),ss(-.25f,-.55f,d));}
// d = Abstand vom Rand in den Schleim hinein, ny = -1 Rand liegt oberhalb, 1 unterhalb
static Pkt lippe(float x,float y,float d,float ny,float gl){Pkt p=see(x,y);float b=2.9f+.5f*ny;auf(p,ramp({2,3,4},ss(.2f,b,d)),ss(b+.1f,b-.5f,d));if(ny<0)auf(p,ton(4,1.12f),-.5f*ny*ss(.8f,1.4f,d)*ss(2.6f,1.6f,d));
  auf(p,ton(5,1.f),gl*ss(.52f,.26f,fabsf(d-2.75f)));auf(p,ton(1,.9f),ss(.62f,.36f,d));aussen(p,d);return p;}
static float abst(const Strang&S,float x,float y,float&ny){auto D=[&](float a,float b){float m=99;Tref T=treffer(S,a,b);m=T.q*T.r;return fabsf(T.q)>1?30.f:m;};float d=D(x,y);ny=0;if(d<8){float e=.15f,g=D(x,y+e)-D(x,y-e);ny=-cl(g/(2*e),-1,1);}return d<20?d-.3f:d;}
static const float RR=7;
static Pkt insel(float x,float y){static const Strang S=strang({{2.7f,8.f,RR},{3.1f,5.6f,RR},{4.6f,3.4f,RR},{6.4f,2.4f,RR},{8.f,2.2f,RR},{9.8f,2.4f,RR},{11.7f,3.6f,RR},{13.0f,5.7f,RR},{13.4f,8.f,RR},{12.9f,10.2f,RR},{11.4f,12.1f,RR},{9.6f,13.2f,RR},{8.f,13.6f,RR},{6.2f,13.3f,RR},{4.3f,12.0f,RR},{3.0f,10.2f,RR},{2.7f,8.f,RR}},0);
  float ny,d=abst(S,x,y,ny);if(hypotf(x-8,y-7.9f)<3)d=-3;float w=atan2f(y-7.9f,x-8),g=std::max(ss(.45f,.2f,fabsf(remainderf(w+2.36f,6.2832f))),.8f*ss(.4f,.15f,fabsf(remainderf(w-.75f,6.2832f))));return lippe(x,y,d,ny,g);}
static Pkt kante1(float x,float y){static const Strang S=strang({{-6,2.4f,RR},{0,2.35f,RR},{4.f,2.25f,RR},{8.f,2.0f,RR},{14,1.8f,RR}},0);float ny,d=abst(S,x,y,ny);return lippe(x,8+y,-d<-20?30:d,ny,0);}
static Pkt kante3(float x,float y){static const Strang S=strang({{-5,.6f,RR},{0,1.5f,RR},{2.6f,2.7f,RR},{5.f,3.9f,RR},{7.f,5.6f,RR},{9.4f,6.9f,RR},{13.f,7.35f,RR},{17.f,7.2f,RR},{19.4f,6.2f,RR},{21.2f,4.6f,RR},{22.6f,3.4f,RR},{24.f,2.7f,RR},{29,2.3f,RR}},0);float ny,d=abst(S,x,y,ny);return lippe(x,y,d,ny,ss(3.f,1.4f,fabsf(x-5.4f))+.9f*ss(2.4f,1.f,fabsf(x-18.6f)));}
static Pkt klecks(float x,float y){float X=fabsf(x-8),Y=fabsf(y-8),r=powf(powf(X/7.0f,2.9f)+powf(Y/7.25f,2.9f),1/2.9f),d=(1-r)*7.0f,ny=(y-8)/8;return lippe(x,y,d+.35f,ny,.95f*ss(.75f,.45f,fabsf(atan2f(y-8,x-8)+2.2f))+.6f*ss(.35f,.1f,fabsf(atan2f(y-8,x-8)-.9f)));}
static Pkt spritzer(float x,float y){float r=hypotf(x-4,(y-4)*.98f),d=3.75f-r;Pkt p=ramp({2,3,4},ss(.2f,2.8f,d)*(1.f)-.12f*(y-4)/4);auf(p,ton(5,1.f),.95f*ss(.85f,.45f,hypotf(x-3.0f,y-2.8f)));auf(p,ton(1,.9f),ss(.75f,.4f,d));aussen(p,d-.1f);return p;}
// Becken: linkes oberes Viertel 48x32, Mitte bei (48,32). ph schiebt den Rand nach innen.
static Pkt becken(float x,float y,int ph){static const float R=12;static const Strang A=strang({{.95f,40.f,R},{.95f,32.f,R},{.95f,27.4f,R},{1.0f,24.2f,R},{2.9f,21.7f,R},{6.2f,18.9f,R},{10.f,15.1f,R},{15.1f,10.f,R},{18.6f,6.6f,R},{21.f,4.7f,R},{24.f,3.75f,R},{28.f,3.9f,R},{31.f,4.3f,R},{34.f,3.6f,R},{36.8f,2.1f,R},{40.f,1.0f,R},{44.f,.9f,R},{48.f,.9f,R},{54.f,.9f,R}},0),
   I=strang({{26.9f,38.f,R},{26.9f,32.f,R},{27.1f,29.4f,R},{26.4f,26.8f,R},{25.0f,24.6f,R},{24.8f,22.2f,R},{26.2f,19.8f,R},{28.8f,17.9f,R},{30.6f,16.95f,R},{32.f,16.15f,R},{33.4f,15.1f,R},{35.4f,13.5f,R},{38.f,12.2f,R},{41.f,11.55f,R},{44.f,11.5f,R},{48.f,11.5f,R},{54.f,11.5f,R}},0);
  bool fall=x<8&&y>=24;float ny,d=(fall?.65f-x:abst(A,x,y,ny))+.0f;if(d>20)d=(x+y<30||y<2)?20:-20;d=-d-ph*.42f;   // d > 0: im Becken
  if(d<-6)return see(x,y);if(d<0){Pkt p=see(x,y);auf(p,ton(4,1.10f),.6f*ss(2.4f,.8f,-d));auf(p,ton(1,.9f),ss(.72f,.42f,-d));return p;}
  Pkt p=ton(3,1.f+.05f*(fbm(x,y,8,8,703)-.5f));auf(p,ton(2,1.f),.95f*ss(1.9f,.6f,d));auf(p,ton(1,.9f),ss(.62f,.38f,d));
  float l=fall?.5f+.5f*cosf((y-24)*.7854f+ph*0):.5f+.5f*sinf((x-y)*.42f);auf(p,ton(5,1.f),(.80f-.12f*ph)*ss(.45f,.2f,fabsf(d-1.75f))*ss(.35f,.65f,l));
  if(fall)hell(p,1.f+.035f*sinf(x*2.36f)*ss(8.f,6.5f,x)*ss(2.4f,3.4f,x));
  if(x>=24&&y>=8){float e,q=abst(I,x,y,e);if(q>20)q=(x<26||y<11)?20:-20;auf(p,ton(3,1.12f),.45f*ss(1.6f,.4f,q)*(q>0));if(q<0){p=ton(2,1.f+.0f*q);auf(p,ton(2,.72f),.75f*ss(-2.6f,-.3f,q)*(e>.0f?.4f:1.f));}auf(p,ton(4,1.f),ss(.42f,.2f,fabsf(q-.1f)));}
  return p;}
// Boden: Pfuetzenboden b_sumpf in Reihe 4 (a b c d -> 5 6 7 1)
static Pkt grund(float x,float y){Pkt p=b_sumpf(x,y);p.g[5]=p.g[10];p.g[6]=p.g[11];p.g[7]=p.g[12];p.g[10]=p.g[11]=p.g[12]=0;return p;}
int main(int,char**arg){
  std::vector<Bild>B={{"d9_see",1,1,see},{"d9_insel",2,2,insel},{"d9_rand1",1,1,kante1},{"d9_rand3",3,1,kante3},{"d9_klecks",2,2,klecks},{"d9_spritz",1,1,spritzer},{"d9_grund",2,2,grund}};
  for(int i=0;i<3;i++)B.push_back({std::string("d9_becken")+(char)('0'+i),6,4,[i](float x,float y){return becken(x,y,i);}});
  schreibe(B,arg[1]);}
