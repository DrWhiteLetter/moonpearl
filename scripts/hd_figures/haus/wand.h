// Wand der Haeuser (Farbreihe 2, Randleiste Farbreihe 3)
#pragma once
#include "haus.h"
// Wandprofil: u = Abstand von der Aussenkante 0..32, v laengs (Periode 16)
static Pkt wand(float u,float v){
  v=fmodf(v+160,16);Pkt p;
  if(u<8){ // Balken: helle Fase, Maserung, dunkler Fuss, helle Leiste
    float g=maser(v,u*.9f,11,16);
    if(u<2.0f){p=ramp({12,13},.80f+.12f*g-.35f*ss(1.5f,2.f,u),1.0f+.05f*ss(.8f,.2f,u));}
    else if(u<6.3f){float r=(u-2)/4.3f;p=ramp({10,11,12,13},.52f+.17f*g-.42f*(r-.35f)*r,1.f);auf(p,ton(10,.9f),.55f*strich(u-2.05f,.10f,.14f));}
    else if(u<7.0f)p=ramp({9,10},.62f+.1f*g);
    else p=ramp({12,13},.85f+.1f*g-.45f*ss(7.6f,8.f,u));}
  else if(u<15.2f){ // Putz
    float a=fbm(v/2,u*.5f,8,0,21)-.5f,b=fbm(v*1.0f,u*1.0f,16,0,22)-.5f;p=ton(14,1.0f+.07f*a+.04f*b);
    float f=ss(.60f,.72f,fbm(v/4+.3f,u*.28f,4,0,25));auf(p,ton(13,1.02f),.20f*f);                        // warme Stellen
    float r=fabsf(rau(v/2,u*.35f,8,0,27)-.5f);auf(p,ton(12,1.f),.35f*ss(.018f,.004f,r)*ss(.55f,.7f,rau(v/8,u*.2f,2,0,28)));  // feine Risse
    auf(p,ton(11,.95f),.42f*ss(10.2f,8.f,u));auf(p,ton(13,1.f),.3f*ss(13.8f,15.2f,u));}
  else if(u<24){ // Sockel: Deckleiste und zwei Reihen Ziegel
    if(u<16.6f){p=ramp({11,12,13},.62f-.45f*ss(15.9f,16.6f,u)+.06f*maser(v,u,5,16)+.25f*ss(15.5f,15.2f,u));}
    else{int r=u<20.4f?0:1;float h=r?3.6f:3.8f,y=u-(r?20.4f:16.6f),X=fmodf(v+(r?0:8)+.0f,16),k=std::min(X,16-X);float n=fbm(v/2,u*.6f,8,0,33)-.5f;
      float t=r?.40f:.52f;t+=.26f*n+.16f*ss(1.0f,.35f,y)-.22f*ss(h-1.1f,h-.2f,y)-.12f*ss(1.f,.4f,k);p=ramp({9,10,11,12},.10f+.80f*t);
      float f=std::max(ss(.42f,.14f,k),ss(.36f,.10f,std::min(y,h-y)));auf(p,ton(9,.95f),.88f*f);}}
  else{ // Boden-Rand: Schattenfuge, dunkle Leiste, helle Kante (Farbreihe 3/4: 9 f e)
    float g=maser(fmodf(v,8),u*.8f,3,8);
    if(u<26)p=ton(9,.95f);else if(u<30){p=ton(15,1.f+.10f*g-.30f*ss(26.9f,26.f,u));auf(p,ton(14,1.f),.18f*ss(.2f,.8f,g));}
    else if(u<31)p=ton(14,1.05f+.10f*g-.25f*ss(30.6f,31.f,u));else p=ton(9,.95f);}
  return p;}
static Pkt ecke(float x,float y,bool aussen){ // Gehrung
  bool h=aussen?y>x:y<x;float u=h?y:x,v=h?x:y;Pkt p=wand(u,v);float d=fabsf(x-y)*.707f;
  if(u<24)auf(p,ton(u<8?10:u<15.2f?11:9,.95f),(u>=8&&u<15.2f?.65f:.8f)*ss(.42f,.14f,d));return p;}
