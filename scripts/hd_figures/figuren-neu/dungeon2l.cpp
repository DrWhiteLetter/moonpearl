// Schaufel des Grabspiels (Bogen 042, 6/0 und 6/1): eigene Farbreihe, 8x16
#include "dungeon2_kern.h"
enum{L_NIX,L_HOLZ,L_BLATT,L_KANTE,L_GRIFF};
static const float PAL[16][3]={{0},{255,255,255},{222,180,98},{180,41,0},{246,139,74},{41,41,41},{164,164,172},{106,106,115}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{2,1,.0f,.25f,.60f,1.05f,.5f},{7,6,.0f,1,.60f,1.12f,1},{6,1,.1f,1,.8f,1.05f,1},{3,4,.0f,.4f,.6f,1.05f,.6f}};
static Tr schaufel(V p){Tr t{1e9f,0};u(t,kegel(p,{0,6.0f,0},{0,-2,0},.72f,.72f),L_HOLZ);u(t,kegel(p,{-2.0f,6.4f,0},{2.0f,6.4f,0},.75f,.75f),L_GRIFF);
  float w=std::max(fabsf(p.x)-3.0f+.05f*ss(-4,-7.2f,p.y)*22*ss(-5.6f,-7.4f,p.y),std::max(p.y+1.9f+.12f*p.x*p.x*.5f,-7.1f-p.y+.09f*p.x*p.x));float d=sqrtf(powf(std::max(w+.35f,0.f),2)+powf(p.z+.09f*p.x*p.x,2))-.42f;u(t,d*.8f,p.y<-6.2f+.09f*p.x*p.x?L_KANTE:L_BLATT);u(t,kegel(p,{0,-1.2f,.2f},{0,-4.2f,.2f},1.0f,.35f),L_BLATT);return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==L_HOLZ)ueber(q,3,2,.55f,.8f,.4f*ss(.4f,.9f,sinf(p.x*9+sinf(p.y*1.3f)*1.5f)));if(q.m==L_BLATT)ueber(q,1,6,.2f,1.05f,.6f*linie(p.x*.8f+p.y*.6f+4.4f,.35f));};
  F.teile.push_back({"S",[](V p){return schaufel(blick(p));},[](V p){return blick(p);},0,0,0,8,16});alle(F,v[1]);}
