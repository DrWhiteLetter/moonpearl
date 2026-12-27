// Hilfen fuer die Gruppe wild1. Modelle stehen in Bildachsen: x rechts, y hoch, z zum Betrachter; Ursprung Bildmitte, Einheit SNES-Punkt.
#pragma once
#include "wild1_kern.h"
#include <initializer_list>
#include <memory>
typedef float Pal[16][3];typedef std::vector<Stoff> St;
static inline V flach(V p){float c=cosf(KAM),s=sinf(KAM);return{p.x,p.y*c-p.z*s,p.y*s+p.z*c};}
static inline V P(float x,float y,float z=0,float W=16,float H=16){return{x-W/2,H/2-y,z};} // Bildpunkt (y nach unten) -> Modell
static inline float kette(V p,std::initializer_list<V>a,float r0,float r1,float k=.4f){float d=1e9f;const V*q=a.begin();int n=a.size();for(int i=0;i+1<n;i++){float f=mixf(r0,r1,i/(n-1.f)),g=mixf(r0,r1,(i+1)/(n-1.f));float e=kegel(p,q[i],q[i+1],f,g);d=i?smin(d,e,k):e;}return d;}
static inline float ku(V p,V c,float r){return len(p-c)-r;}
static inline float eb(V p,V c,float x,float y,float z){return ell(p-c,{x,y,z});}
static inline float kasten(V p,V r,float rd){V q{fabsf(p.x)-r.x+rd,fabsf(p.y)-r.y+rd,fabsf(p.z)-r.z+rd};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-rd;}
static inline float ring(V p,float R,float r){float a=sqrtf(p.x*p.x+p.y*p.y)-R;return sqrtf(a*a+p.z*p.z)-r;} // Ring in Bildebene
struct Aug{float x,y,rx,ry;int iris=5;float lx=0,ly=0,zorn=0;float gr=.62f;int lid=5;};
// Auge aufmalen; zorn>0: Lid faellt zur Mitte (x=0) hin ab
static void auge(Probe&q,V p,const Aug&A,float mitte=0){float s=A.x<mitte?-1:1,X=(p.x-A.x)*s,Y=p.y-A.y;float a=ei(X,Y,0,0,A.rx,A.ry,.14f),rd=ei(X,Y,0,0,A.rx+.32f,A.ry+.32f,.14f);
  float ob=A.ry*.55f+A.zorn*X;float off=A.zorn!=0?ss(.08f,-.10f,Y-ob):1;
  ueber(q,5,5,0,.9f,rd*(A.zorn!=0?ss(.42f,.2f,Y-ob):1));ueber(q,1,1,0,1.0f-.18f*ss(.0f,A.ry,Y),a*off);
  float ir=ei(X,Y,A.lx*s,A.ly,A.rx*A.gr,A.ry*A.gr,.14f)*a*off;ueber(q,5,A.iris,A.iris==5?0:cl(.65f-.5f*(Y-A.ly)/A.ry,.1f,1),1.15f,ir);
  ueber(q,5,5,0,.6f,ei(X,Y,A.lx*s,A.ly,A.rx*A.gr*.55f,A.ry*A.gr*.58f,.12f)*a*off);
  ueber(q,1,1,0,1.05f,ei(p.x,p.y,A.x+A.lx-.25f*A.rx,A.y+A.ly+.28f*A.ry,.24f*A.rx,.26f*A.ry,.10f)*a*off);}
static float flecken(V p,float f){return sinf(p.x*f+1.3f*sinf(p.y*f*.7f))*sinf(p.y*f+1.1f*sinf(p.z*f*.8f+p.x*f*.5f));}
typedef std::function<void(Probe&,V,V,float,float)> Dk;
static std::vector<std::shared_ptr<Figur>> ALLE;static std::vector<std::shared_ptr<St>> STO;static const char*NUR=nullptr;
static void neu(const Pal&pal,const St&st,std::string name,int bw,int bh,std::function<Tr(V)>f,Dk dk,int sym=0,int kon=5){
  if(NUR&&name.find(NUR)==std::string::npos)return;auto s=std::make_shared<St>(st);STO.push_back(s);auto F=std::make_shared<Figur>();F->kon=kon;F->sym=sym;F->pal=pal;F->st=s->data();
  F->deko=[dk](Probe&q,V p,V n,int,float k,float sp){dk(q,p,n,k,sp);};
  F->teile.push_back({name,[f](V p){return f(flach(p));},[](V p){return flach(p);},0,0,0,bw,bh});ALLE.push_back(F);}
static void los(const char*ord){std::atomic<size_t>nx{0};auto arb=[&]{for(size_t i;(i=nx++)<ALLE.size();){Teil&T=ALLE[i]->teile[0];std::vector<unsigned char>b(T.bw*T.bh*16*5);rechne(*ALLE[i],T,b.data());FILE*g=fopen((std::string(ord)+"/"+T.name).c_str(),"wb");fwrite(b.data(),1,b.size(),g);fclose(g);}};std::vector<std::thread>W;for(int i=0;i<3;i++)W.emplace_back(arb);for(auto&w:W)w.join();}
#define TR Tr t{1e9f,0}
static const Pal R_FELS={{0},{255,255,255},{222,180,98},{180,41,0},{246,139,74},{41,41,41},{164,164,172},{106,106,115}};      // Oktorok, Armos
static const Pal R_GRUEN={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};       // Krabbe
static const Pal R_BLAU={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};      // Kraehe, Toppo, Schnappdrache
static const Pal R_GEIER={{0},{255,255,255},{164,197,246},{148,32,189},{213,65,246},{41,41,41},{255,172,0},{238,106,32}};
static const Pal R_SCHLEIM={{0},{255,255,255},{197,65,131},{180,139,41},{238,197,115},{41,41,41},{148,213,57},{106,131,32}};
static const Pal R_MUND={{0},{255,255,255},{246,222,65},{189,106,32},{246,164,106},{41,41,41},{255,123,0},{197,24,32}};
static const Pal R_ROT={{0},{255,255,255},{180,189,49},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}};       // Schlosser, Tektit
static const Pal R_HINOX={{0},{255,255,255},{222,189,24},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}};
static const Pal R_SAND={{0},{255,255,255},{139,82,8},{106,98,189},{148,156,230},{41,41,41},{238,189,24},{180,123,24}};
static const Pal R_WESEN={{0},{255,255,255},{255,148,189},{148,90,16},{197,139,74},{41,41,41},{180,139,238},{123,74,164}};
static const Pal R_ZORA={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}};
static const Pal R_KOENIG={{0},{255,255,255},{164,65,16},{41,156,41},{115,222,189},{41,41,41},{255,156,74},{205,106,41}};
static const Pal R_WURM={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const Pal R_STEIN={{0},{255,255,255},{49,90,24},{197,82,90},{238,139,139},{41,41,41},{131,164,98},{90,123,57}};
static const Pal R_STAL={{0},{32,49,16},{74,115,65},{139,106,156},{156,180,230},{189,172,32},{164,205,156},{115,156,106}};
static const Pal R_ROPA={{0},{255,255,255},{205,49,16},{123,139,49},{172,189,98},{41,41,41},{255,205,32},{255,115,49}};
#define HAUPT int main(int c,char**v){if(c>2)NUR=v[2];bauen();los(v[1]);}
