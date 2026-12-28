// Standardmauer der Dungeons (Farbreihe 2: 9 dunkel .. d hell) und Randsteine (Farbreihe 3: 9, f Fuellung, e Rahmen)
#pragma once
#include "haus.h"
// Quaderflaeche: X,Y ab Mitte des Steins, w,h halbe Masse; s = Zufallszahl des Steins; v,u fuer periodisches Rauschen (Periode per in v)
static Pkt quader(std::initializer_list<int> r,float X,float Y,float w,float h,float t,float v,float u,int per,int s){
  float rand=.35f*(rau(v*1.5f,u*1.5f,per*3/2,0,s+3)-.5f),d=-rund2(X,Y,w,h,.7f)+rand*.5f;
  float n=fbm(v*.75f,u*.75f,per*3/4,0,s)-.5f,k=rau(v*3,u*3,per*3,0,s+1)-.5f;
  float korn=rau(v*1.5f,u*4,per*3/2,0,s+7)-.5f;t+=.15f*n+.05f*k+.07f*korn+.10f*(hsh(s,(int)floorf(u/4),9)-.5f);
  t+=.38f*ss(.95f,.5f,d)*ss(.0f,-.6f,Y/h)*ss(-.1f,.25f,d);            // obere Fase im Licht
  t-=.30f*ss(1.2f,.3f,d)*ss(.0f,.6f,Y/h);                               // untere Fase im Schatten
  t+=.09f*ss(.9f,.4f,d)*ss(-.3f,-.8f,X/w)-.10f*ss(.9f,.3f,d)*ss(.4f,.9f,X/w);
  float a=rau(v*1.5f,u*1.5f,per*3/2,0,s+5),b=rau(v*1.5f,(u-.35f)*1.5f,per*3/2,0,s+5);t-=.20f*ss(.80f,.88f,a);t+=.16f*ss(.80f,.88f,b)*ss(.86f,.78f,a);   // kleine Narben mit Lichtkante
  float ri=fabsf(rau(v*.5f,u*.7f,per/2,0,s+6)-.5f);t-=.22f*ss(.022f,.004f,ri)*ss(.52f,.66f,rau(v*.25f,u*.3f,per/4,0,s+8)); // Haarriss
  Pkt p=ramp(r,t);auf(p,ton(9,.9f),.94f*ss(.16f,-.12f,d));return p;}
// u = Abstand von der Aussenkante 0..32, v laengs (Periode 16)
static Pkt mauer(float u,float v){
  v=fmodf(v+320,16);Pkt p;
  if(u<3.0f){ // Mauerkrone: geschliffene Platte (Kachel wiederholt sich alle 8 Punkte)
    float n=fbm(v*.5f,u*.8f,4,0,201)-.5f;p=ramp({11,12,13},.86f+.22f*n-.55f*ss(2.0f,2.7f,u)+.2f*ss(.7f,.2f,u));auf(p,ton(9,.9f),.9f*ss(2.65f,2.95f,u));}
  else if(u<8){ // Kehle unter der Krone
    float r=(u-3)/5,n=fbm(v*.75f,u,6,0,203)-.5f;p=ramp({9,10,11,12},.12f+.50f*ss(0,.7f,r)+.14f*n+.12f*ss(.8f,1.f,r));auf(p,ton(9,.9f),.8f*ss(7.55f,7.95f,u));auf(p,ton(9,.9f),.75f*ss(.45f,.1f,u-3));}
  else if(u<16){ // grosse Quader
    float X=fmodf(v+7.5f,16)-8;p=quader({9,10,11,12,13},X,u-12.0f,7.9f,3.95f,.60f,v,u,16,211);}
  else if(u<20){float X=fmodf(v+7.5f,16)-8;p=quader({9,10,11,12},X,u-18.05f,7.9f,1.95f,.55f,v,u,16,221);auf(p,ton(9,.9f),.25f*ss(17.4f,16.f,u));}
  else if(u<24){float X=fmodf(v+15.5f,16)-8;p=quader({9,10,11,12},X,u-22.0f,7.9f,1.95f,.40f,v,u,16,231);}
  else p=ton(9,.95f);
  return p;}
// Randstein: u 24..32 ab Mauer, v laengs; Fugen bei 4,5 und 11,5 (die Kachel wird gespiegelt)
static Pkt randstein(float u,float v){
  v=fmodf(v+320,16);v=v<8?v:16-v;float a=u-24;  // rechte Kachel ist das Spiegelbild
Pkt p=ton(9,.95f);float c0=v<4.5f||v>=11.5f?0:8,w=c0?3.5f:4.5f,X=v<4.5f?v:v>=11.5f?v-16:v-8;(void)X;
  X=c0?v-8:v;float d=-rund2(X,a-4.6f,w-.28f,2.55f,.6f);
  if(d>-.1f){float n=fbm(v*.75f,u*.75f,12,0,241)-.5f;Pkt q;
    if(d<1.05f){q=ramp({9,15,14},.86f+.25f*n+.22f*ss(-.6f,-1.8f,a-4.6f)-.26f*ss(.6f,1.8f,a-4.6f));}
    else{q=ton(15,1.02f+.30f*n-.22f*ss(2.0f,1.1f,d)*ss(.3f,-.6f,a-4.6f)+.14f*ss(1.7f,1.1f,d)*ss(0,.8f,a-4.6f));}
    auf(q,ton(9,.9f),.55f*strich(d-1.05f,.07f,.14f));auf(p,q,ss(-.08f,.12f,d));}
  return p;}
static Pkt mauerR(float u,float v){return u<24?mauer(u,v):randstein(u,v);}
// Gehrung: aussen = einspringende Raumecke wie links oben (u = min), sonst vorspringende (u = max)
static Pkt mauerecke(float x,float y,bool vor=false){
  bool h=vor?y>x:y<x;float u=h?y:x,v=h?x:y;Pkt p=u<24?mauer(u,v):ton(9,.95f);float d=fabsf(x-y)*.707f;
  if(u<24)auf(p,ton(9,.9f),(u<3?.45f:.8f)*ss(.40f,.12f,d));
  else{ // Eckstein des Randes
    float a=x-24,b=y-24,m=vor?std::max(a,b):std::min(a,b);(void)m;
    if(!vor){float dd=-rund2(a-4.75f-0.f,b-4.75f,2.75f,2.75f,.6f);bool oben=b<a;float n=fbm(x*.75f,y*.75f,0,0,243)-.5f;
      if(a>7.5f||b>7.5f){Pkt q=randstein(24+(a>7.5f?b:a),a>7.5f?x:y);return q;}
      if(dd>-.1f){Pkt q=dd<1.05f?ramp({9,15,14},.86f+.25f*n+(oben?.15f:-.05f)):ton(15,1.02f+.3f*n);auf(q,ton(9,.9f),.55f*strich(dd-1.05f,.07f,.14f));auf(p,q,ss(-.08f,.12f,dd));}}}
  return p;}
// Natursteinpflaster, Periode P (16) in beiden Richtungen. K = Mittelpunkte; r = Farben dunkel..hell (erste = Fuge)
static Pkt pflaster(float x,float y,const float K[][2],int n,std::initializer_list<int> r,float t0,int s,int P=16,float fuge=.42f){
  float wx=1.5f*(rau(x/2,y/2,P/2,P/2,s)-.5f),wy=1.5f*(rau(x/2,y/2,P/2,P/2,s+1)-.5f);float d1=99,d2=99,ax=0,ay=0,bx=0,by=0;int id=0;
  for(int i=0;i<n;i++)for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){float a=x+wx-K[i][0]-P*j,b=y+wy-K[i][1]-P*k,d=hypotf(a,b);if(d<d1){d2=d1;bx=ax;by=ay;d1=d;id=i;ax=a;ay=b;}else if(d<d2){d2=d;bx=a;by=b;}}
  float L=hypotf(ax-bx,ay-by),k=(d2*d2-d1*d1)/(2*L),ny=(by-ay)/L;float f=fbm(x*.5f,y*.5f,P/2,P/2,s+2)-.5f,g=rau(x*3,y*3,P*3,P*3,s+3)-.5f;
  float t=t0+.30f*(hsh(id,3,s)-.5f)+.26f*f+.06f*g+(.36f*ss(1.3f,.75f,k)+.10f*ss(3.f,1.2f,k))*cl(ny,-1,1);
  float ri=fabsf(rau(x*.5f,y*.5f,P/2,P/2,s+5)-.5f);t-=.16f*ss(.020f,.004f,ri)*ss(.5f,.66f,rau(x/4,y/4,P/4,P/4,s+6));
  Pkt p=ramp(r,t);auf(p,ton(*r.begin(),.80f),.95f*ss(fuge+.08f,fuge-.22f,k));return p;}
