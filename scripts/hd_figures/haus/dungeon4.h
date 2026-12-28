// Hilfen fuer dungeon4*.cpp (Kachelsaetze 4 und 1)
#pragma once
#include "mauer.h"
#include <array>
typedef std::initializer_list<int> Reihe;
static inline float pm(float a,float m){a=fmodf(a,m);return a<0?a+m:a;}
static inline float strecke(float x,float y,float ax,float ay,float bx,float by){float dx=bx-ax,dy=by-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);return hypotf(x-ax-t*dx,y-ay-t*dy);}
static inline Pkt tinte(int c=1){return ton(c,.88f);}
// Flaeche mit Abstand d (<0 innen) samt Kontur der Breite lw auftragen
static inline void teil(Pkt&p,float d,const Pkt&q,float lw=.42f,int c=1){auf(p,tinte(c),ss(lw+.10f,lw-.10f,d));auf(p,q,ss(.09f,-.09f,d));}
// Fase: Helligkeitsaenderung am Rand einer Form (Abstandsfunktion f), Licht von oben; w = Fasenbreite
template<class F> static float fase(F f,float x,float y,float w){float d=f(x,y);if(d>.1f||d<-w)return 0;const float e=.06f;float gx=f(x+e,y)-f(x-e,y),gy=f(x,y+e)-f(x,y-e),l=hypotf(gx,gy)+1e-5f;return -gy/l*ss(-w,-w*.35f,d);}
// Walze: q = -1..1 quer
static inline float walze(float q){q=cl(q,-1,1);return .10f+.62f*sqrtf(1-q*q)+.26f*exp(-q*q*14)-.10f*fabsf(q);}
// Umfaerben von Reihe 9..d (Farbreihe 2) nach 1..5 mit Helligkeiten
static inline Pkt um(const Pkt&q,float h2=1,float h3=1,float h4=1,float h5=1){Pkt p=leer();p.boden=q.boden;const float*g=q.g;p.g[1]=g[1]+g[9];p.g[2]=g[2]+g[10]*h2;p.g[3]=g[3]+g[11]*h3;p.g[4]=g[4]+g[12]*h4;p.g[5]=g[5]+g[13]*h5;p.g[6]=g[6];p.g[7]=g[7];p.g[8]=g[8];return p;}
static inline float poly(float x,float y,const float P[][2],int n){float d=1e9;bool in=false;for(int i=0,j=n-1;i<n;j=i++){d=std::min(d,strecke(x,y,P[i][0],P[i][1],P[j][0],P[j][1]));if((P[i][1]>y)!=(P[j][1]>y)&&x<(P[j][0]-P[i][0])*(y-P[i][1])/(P[j][1]-P[i][1])+P[i][0])in=!in;}return in?-d:d;}
// Bleiverglasung: id(x,y) = Scheibe (Farbindex*16+Nummer), 0 = Blei
template<class F> static Pkt glas(F id,float x,float y,float b=.42f){int c=id(x,y);float n=0;for(int i=0;i<12;i++){float w=i*.5236f;if(id(x+b*cosf(w),y+b*sinf(w))!=c)n+=1;}
  if(!c)return ton(1,.9f);float m=0;for(int i=0;i<12;i++){float w=i*.5236f;if(id(x+1.15f*cosf(w),y+1.15f*sinf(w))!=c)m+=1;}
  float k=rau(x*1.6f,y*1.6f,0,0,c)-.5f;Pkt p=ton(c>>4,1.14f+.16f*k-.040f*m);auf(p,ton(1,.8f),cl(n/3.2f,0,1));return p;}
