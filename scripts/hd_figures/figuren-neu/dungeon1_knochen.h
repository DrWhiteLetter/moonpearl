// Schaedel und Knochen fuer Stalfos und Stalfos-Ritter
#pragma once
#include "dungeon1.h"
enum{T_NIX,T_KNO,T_GEL,T_DUNK,T_ZAHN,T_FLACH,T_FREI};
static Tr schaedel(V p,bool riss=true){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p-V{0,.7f,-.3f},{5.05f,5.3f,5.2f});k=smin(k,ell(s-V{2.6f,-1.7f,2.4f},{1.9f,1.5f,2.0f}),.9f);k=smin(k,ell(p-V{0,-2.9f,2.4f},{2.9f,1.7f,2.5f}),1.0f);
  k=smin(k,kegel(s,{1.0f,.9f,4.9f},{3.6f,1.2f,3.4f},.55f,.5f),.6f); // Brauenwulst
  V a=rz(s-V{2.3f,-.85f,4.7f},.18f);k=std::max(k,-ell(a,{1.85f,1.9f,2.4f}));k=std::max(k,-kegel(s,{.12f,-2.0f,5.2f},{.45f,-2.75f,5.2f},.22f,.42f));
  // Riss im Schaedeldach
  {float r=std::min({strich(p.x,p.z,1.3f,3.6f,2.3f,2.2f,.4f),1.f});float q=std::max(strich(p.x,p.y,2.2f,5.2f,1.6f,3.9f,.30f),std::max(strich(p.x,p.y,1.6f,3.9f,2.7f,3.3f,.28f),strich(p.x,p.y,2.7f,3.3f,2.2f,2.3f,.24f)));if(p.z>0&&riss)k+=.45f*q;(void)r;}
  u(t,k,T_KNO);
  float ki=ell(p-V{0,-5.45f,1.9f},{2.45f,1.0f,2.6f});ki=std::max(ki,-ell(p-V{0,-4.2f,.8f},{2.0f,1.5f,2.4f}));u(t,ki,T_KNO);
  u(t,ell(p-V{0,-4.35f,2.35f},{2.5f,1.05f,2.75f}),T_ZAHN);
  u(t,ell(s-V{2.2f,-.85f,2.5f},{1.6f,1.9f,1.2f}),T_DUNK);u(t,ell(p-V{0,-3.6f,-1.4f},{2.1f,1.7f,2.1f}),T_DUNK);
  return t;}
static void knochen(Tr&t,V p,V a,V b,float r=.56f,int m=T_KNO){V d=norm(b-a);V n=norm(cross(d,V{.3f,.2f,1}));float k=kap(p,a,b,r);for(V e:{a,b})for(int g=-1;g<=1;g+=2)k=smin(k,len(p-e-n*(g*r*.62f))-r*1.22f,.35f);u(t,k,m);}
static Tr knch(V p,V a,V b,float r,int m){Tr t{1e9f,0};knochen(t,p,a,b,r,m);return t;}
