// Gegenstaende in Bildpunkt-Koordinaten der Kachel: x nach rechts, y nach UNTEN, z zum Betrachter; Pixelmitte = i+.5
#pragma once
#include "waffen_kern.h"
#include <map>
typedef const float(*Pal)[3];
static const float P4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float ROT[16][3]={{0},{255,255,255},{205,90,49},{180,41,41},{230,115,115},{41,41,41},{189,189,205},{123,123,139}};
static const float BLAU[16][3]={{0},{255,255,255},{255,131,180},{82,106,172},{148,172,238},{41,41,41},{255,180,82},{189,98,41}};
static const float GRUEN[16][3]={{0},{255,255,255},{205,49,24},{74,148,49},{156,213,115},{41,41,41},{255,213,57},{189,139,32}};
static const float STEIN[16][3]={{0},{41,41,41},{82,131,115},{41,123,57},{74,156,74},{164,139,98},{180,238,189},{123,189,148}};
// Werkstoffe nach Farbrolle: WS weiss, D? dunkle Farbe, H?? Verlauf dunkel nach hell
enum{WS=1,D2,D3,D4,D6,D7,H34,H41,H76,H61,SW,H53,H27,H76S,H34S,GLAS,D5S,H71,D44};
static const Stoff MT[]={{5,5,0,0,1,1,0},{1,1,0,0,.66f,1.05f,.6f},{2,1,0,.03f,.50f,1.0f,.8f},{3,4,0,.16f,.50f,1.0f,.7f},{4,1,0,.10f,.60f,1.02f,.6f},{6,1,0,.22f,.60f,1.05f,.9f},{7,6,0,.22f,.52f,1.06f,.6f},
 {3,4,.0f,.42f,.52f,1.02f,.45f},{4,1,.0f,.45f,.70f,1.05f,1},{7,6,.0f,.85f,.60f,1.04f,1},{6,1,.0f,.95f,.62f,1.05f,1},{5,1,0,.10f,.7f,1.05f,.8f},{5,3,.0f,.5f,.6f,1,0},{2,7,.0f,.9f,.55f,1.05f,0},{7,6,.0f,.8f,.55f,1.05f,0},{3,4,.0f,.55f,.52f,1.02f,0},{1,1,0,0,.8f,1.05f,1},{5,1,0,.12f,.55f,1.15f,0},{7,1,0,.75f,.6f,1.05f,1},{4,4,0,0,.66f,1.05f,0}};
struct Z{Tr t{1e9f,0};V p;float sk=1;
  void m(float d,int s){u(t,d,s);}
  float K(float ax,float ay,float bx,float by,float r1,float r2,float z=0)const{return kegel(p,{ax,ay,z},{bx,by,z},r1,r2);}
  void k(float ax,float ay,float bx,float by,float r1,float r2,int s,float z=0){m(K(ax,ay,bx,by,r1,r2,z),s);}
  float K2(float ax,float ay,float bx,float by,float r1,float r2)const{return kegel({p.x,p.y,0},{ax,ay,0},{bx,by,0},r1,r2);}
  float E(float x,float y,float rx,float ry,float rz,float z=0,float w=0)const{V q=p-V{x,y,z};if(w)q=::rz(q,-w);return ell(q,{rx,ry,rz});}
  void e(float x,float y,float rx,float ry,float rz,int s,float z=0,float w=0){m(E(x,y,rx,ry,rz,z,w),s);}
  float X(float d,float hz,float r,float z=0)const{float a=d+r,b=fabsf(p.z-z)-hz+r;return sqrtf(powf(std::max(a,0.f),2)+powf(std::max(b,0.f),2))+std::min(std::max(a,b),0.f)-r;} // 2D-Form d zu Platte
  float B(float x,float y,float hx,float hy,float w=0)const{V q=p-V{x,y,0};q.z=0;if(w)q=::rz(q,-w);float a=fabsf(q.x)-hx,b=fabsf(q.y)-hy;return sqrtf(powf(std::max(a,0.f),2)+powf(std::max(b,0.f),2))+std::min(std::max(a,b),0.f);}
  void b(float x,float y,float hx,float hy,float hz,float r,int s,float z=0,float w=0){m(X(B(x,y,hx,hy,w),hz,r,z),s);}
  void ri(float x,float y,float R,float r,int s,float z=0,float e=1){float a=sqrtf((p.x-x)*(p.x-x)+(p.y-y)*(p.y-y)*e)-R;m(sqrtf(a*a+(p.z-z)*(p.z-z))-r,s);}
};
typedef std::function<void(Z&)> Form;typedef std::function<void(Probe&,V,float)> Mal;
struct Ding{std::string n;int bw,bh;Pal pal;Form f;Mal d;int kont;};
static std::vector<Ding>DINGE;
static void ding(const char*n,int bw,int bh,Pal pal,Form f,Mal d=nullptr,int kont=5){DINGE.push_back({n,bw,bh,pal,f,d,kont});}
static void rechneAlle(const char*ord){std::map<std::pair<Pal,int>,Figur>G;std::map<std::pair<Pal,int>,std::vector<Mal>>D;
  for(auto&g:DINGE){auto s=std::make_pair(g.pal,g.kont);auto&F=G[s];auto&L=D[s];F.pal=g.pal;F.st=MT;float bw=g.bw*.5f,bh=g.bh*.5f;auto um=[=](V p){float c=cosf(KAM),q=sinf(KAM);V r{p.x,p.y*c-p.z*q,p.y*q+p.z*c};return V{r.x+bw,bh-r.y,r.z};};Form f=g.f;
    F.teile.push_back({g.n,[=](V p){Z z;z.p=um(p);f(z);return z.t;},um,0,0,(int)L.size(),g.bw,g.bh});L.push_back(g.d);}
  for(auto&e:G){auto&L=D[e.first];e.second.deko=[&L](Probe&q,V p,V n,int i,float k,float sp){if(L[i])L[i](q,p,k);};KONT=e.first.second;alle(e.second,ord);}}
static inline float li(float d,float w){return ss(w+.09f,w-.06f,fabsf(d));} // Linie der halben Breite w
static inline float ab(V p,float ax,float ay,float bx,float by){float dx=bx-ax,dy=by-ay,h=cl(((p.x-ax)*dx+(p.y-ay)*dy)/(dx*dx+dy*dy),0,1);float X=p.x-ax-h*dx,Y=p.y-ay-h*dy;return sqrtf(X*X+Y*Y);}
// ---- Bauteile ----
// Klinge von der Spitze (0) bis l entlang +y, Mitte x=0; Koordinaten q
static float klinge(V q,float w,float l,float sp){float b=w*cl(q.y/sp,0,1);return std::max(std::max((fabsf(q.x)-b)*.8f,-q.y),std::max(q.y-l,fabsf(q.z)-.75f+fabsf(q.x)*.45f));}
static float herzD(V q,float s){q=q*(1/s);float a=kegel(q,{-1.55f,-1.05f,0},{0,2.75f,0},1.72f,.22f),b=kegel(q,{1.55f,-1.05f,0},{0,2.75f,0},1.72f,.22f);return smin(a,b,.35f)*s;} // Breite ~6.5*s, Hoehe ~6*s
static void feder(Z&z,V a,V d,float l,float w,int s){V n{-d.y,d.x,0};V q=z.p-a;float y=dot(q,d),x=dot(q,n);float yy=y+fabsf(x)*.75f;float f=std::max(std::max(fabsf(x)-w,-yy),yy-l);z.m(std::max(f,fabsf(q.z)-.35f)*.75f,s);}
static void federMal(Probe&q,V p,V a,V d,int s){V n{-d.y,d.x,0};V r=p-a;float y=dot(r,d),x=dot(r,n);ueber(q,5,s,.4f,.8f,.55f*li(sinf((y+fabsf(x)*.75f)*4.2f)*.24f,.05f)*(fabsf(x)>.5f));}
static void flasche(Z&z){ // 091.6.2: runde Flasche
  float k=smin(z.E(8,10,5.6f,5.0f,4.5f),z.K(8,3.2f,8,6,1.9f,1.9f),1.3f);z.m(k,GLAS);z.ri(8,2.4f,2.0f,.75f,GLAS,0,3.0f);z.k(6.3f,1.7f,9.7f,1.7f,.7f,.7f,WS,1.2f);z.ri(8,5.3f,1.6f,.6f,GLAS,.4f,4.f);}
static void flascheMal(Probe&q,V p,float k,int in1,int in2,float hoch){if(q.m!=GLAS)return;float r=sqrtf(powf((p.x-8)/5.6f,2)+powf((p.y-10)/5.0f,2));
  if(p.y>5.6f){float in=ss(.80f,.72f,r);if(in1)ueber(q,in1,in2,.15f+.75f*k,.95f,in*ss(hoch-.1f,hoch+.1f,p.y+.12f*sinf(p.x*1.3f)));ueber(q,5,in2?in2:6,.12f,1.f,in*(in1?ss(hoch+.1f,hoch-.1f,p.y+.12f*sinf(p.x*1.3f)):1)*.88f);
    if(in1)ueber(q,in2,1,.45f,1.1f,in*li(p.y+.12f*sinf(p.x*1.3f)-hoch-.2f,.2f));
    ueber(q,1,1,0,1.1f,.95f*std::max(ei(p.x,p.y,10.3f,7.7f,.9f,.7f),ei(p.x,p.y,11.4f,9.2f,.45f,.6f)));ueber(q,1,1,0,1,.5f*li(sqrtf(powf(p.x-8,2)+powf(p.y-10,2))-3.6f,.25f)*(p.x<7&&p.y>9.5f&&p.y<12.8f));}}
static void bombe(Z&z,float x,float y,float r,bool lunte=true){z.m(len(z.p-V{x,y,0})-r,H34);z.k(x+r*.05f,y-r*.86f,x+r*.08f,y-r*1.06f,r*.32f,r*.32f,D3,.3f);if(lunte){float a=x+r*.1f,b=y-r*1.1f;V L[]={{a,b,.3f},{a+.1f,b-1.7f,.3f},{a+1.3f,b-2.3f,.3f},{a+2.6f,b-1.2f,.3f},{a+3.9f,b-1.0f,.3f},{a+4.9f,b-2.0f,.3f}};for(int i=0;i<5;i++)z.m(kegel(z.p,L[i],L[i+1],.42f,.42f),WS);}}
static void bombeMal(Probe&q,V p,float x,float y,float r,float k){if(q.m!=H34)return;float X=(p.x-x)/r,Y=(p.y-y)/r;ueber(q,1,1,0,1.05f,.95f*std::max(ei(X,Y,.42f,-.45f,.24f,.17f,.05f),ei(X,Y,.68f,-.14f,.09f,.11f,.03f)));ueber(q,4,1,.15f,1,.55f*li(sqrtf(X*X+Y*Y)-.80f,.05f)*(X<.1f&&Y>.1f));}
