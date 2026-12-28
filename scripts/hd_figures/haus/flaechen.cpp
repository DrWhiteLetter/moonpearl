// Boeden, Waende, Teppich der Haeuser
#include "haus.h"
#include "wand.h"
// Dielen 16x16 periodisch: zwei Reihen, Stoss um 8 versetzt. Farben 9 (Fuge) a b c
static Pkt dielen(float x,float y){
  y=fmodf(y+160,16);int r=(int)(y/8);float fy=y-r*8;float X=x+(r?0:8);X=fmodf(X+160,16);int s=r?31:47;
  float g=maser(X,fy*.8f+r*5,s,16);float ast=0;{float dx=X-(r?11.2f:4.6f),dy=(fy-(r?3.0f:5.1f))*1.7f,d=sqrtf(dx*dx+dy*dy);ast=ss(1.9f,.2f,d);g=mixf(g,sinf(d*5.2f),ss(3.2f,.6f,d)*.8f);}
  float t=.50f+.17f*g-(r?.05f:0)-.22f*ast*ss(.8f,.1f,fabsf(ast-.75f));
  float kx=std::min(X,16-X),ky=std::min(fy,8-fy);
  float fase=ss(.55f,1.15f,fy);t+=.30f*(1-fase)*ss(.2f,.5f,fy);           // helle Oberkante
  t-=.22f*ss(6.6f,7.7f,fy)+.10f*ss(1.1f,.4f,kx);
  Pkt p=ramp({9,10,11,12},.33f+.62f*t,1.0f);
  for(float nx:{1.5f,14.5f})for(float ny:{2.3f,5.7f}){float d=hypotf(X-nx,fy-ny);auf(p,ton(9,.9f),.75f*ss(.42f,.22f,d));auf(p,ton(12,1.05f),.5f*ss(.2f,.05f,hypotf(X-nx,fy-ny+.16f)));}
  float fuge=std::max(ss(.34f,.10f,ky),ss(.30f,.08f,kx));auf(p,ramp({9,10},.25f,.95f),fuge*.9f);
  return p;}
// Teppich, Farbreihe 7: 1 dunkel, 2 gelbgruen hell, 3 Grund, 4 Punkt
static Pkt flor(float x,float y,int c,float h){float n=rau(x*2.0f,y*4.0f,16,32,41)-.5f,m=rau(x*4,y*4,32,32,42)-.5f;return ton(c,h*(1+.10f*n+.07f*m));}
static Pkt teppmitte(float x,float y){x=fmodf(x+80,8);y=fmodf(y+80,8);Pkt p=flor(x,y,3,1.f);
  auto bl=[&](float cx,float cy){for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){float a=fabsf(x-cx-8*i),b=fabsf(y-cy-8*j);auf(p,ton(4,1.05f),.8f*ss(1.75f,1.45f,a+b));auf(p,ton(2,1.05f),.9f*ss(.85f,.6f,a+b));auf(p,ton(3,.82f),.55f*strich(a+b-2.15f,.10f,.15f));}};
  bl(4,4);{float a=fabsf(x-roundf(x/8)*8)+fabsf(y-roundf(y/8)*8);auf(p,ton(4,.98f),.6f*ss(.9f,.6f,a));}return p;}
// Rand: u von aussen 0..8 (danach Mitte), v laengs, Periode 8
static Pkt teppich(float x,float y,float W,float H){
  float ux=std::min(x,W-x),uy=std::min(y,H-y);bool waag=uy<ux;float u=std::min(ux,uy),v=waag?x:y;Pkt p;
  if(u<1.7f){float f=fmodf(v+80,1.f)-.5f;float l=1.45f-.35f*hsh((int)floorf(fmodf(v+80,8)),waag);float da=ss(.40f,.22f,fabsf(f))*ss(.15f,.5f,u-(1.7f-l));p=frei();schattig(p,1,.40f*ss(.2f,1.3f,u));auf(p,ton(2,.72f+.35f*ss(.4f,1.6f,u)),da);auf(p,ton(1,.9f),.6f*strich(u-1.62f,.10f,.12f));}
  else if(u<7.0f){p=flor(x,y,2,.60f);float w=fmodf(v+80,4)-2,h=u-4.35f;float r=fabsf(w)+fabsf(h)*.95f;auf(p,ton(1,1.05f),.80f*ss(2.05f,1.85f,r));auf(p,ton(2,1.12f),.95f*ss(1.28f,1.08f,r));auf(p,ton(3,.9f),.95f*ss(.62f,.42f,r));
    float k=std::max(strich(u-2.05f,.22f,.10f),strich(u-6.65f,.22f,.10f));auf(p,ton(2,1.18f),k);hell(p,.97f+.06f*(rau(x*4,y*4,0,0,44)));}
  else{p=teppmitte(x,y);hell(p,1-.22f*ss(8.0f,7.0f,u));}
  float d=fabsf(ux-uy)*.707f;if(u>1.7f&&u<7)auf(p,ton(2,1.15f),.85f*ss(.32f,.14f,d));return p;}
int main(int,char**a){
  std::vector<Bild>B={{"dielen",2,2,dielen},
   {"wandh",2,4,[](float x,float y){return wand(y,x);}},{"wandv",4,2,[](float x,float y){return wand(x,y);}},
   {"ecke",4,4,[](float x,float y){return ecke(x,y,false);}},
   {"teppmitte",1,1,teppmitte},{"teppich",9,6,[](float x,float y){return teppich(x,y,72,48);}}};
  schreibe(B,a[1]);}
