// Leuchtende Effekte: Bilder aus Waermefeldern. Jede Form liefert Tiefe D (Punkte unter dem Rand) und Waerme H (0 Rand .. 1 Kern); die Rampe macht daraus Farbe.
// Koordinaten in SNES-Punkten, x nach rechts, y nach UNTEN, ganze Zahl = Punktmitte.
#pragma once
#include "../link-neu/modell.h"
#include <string>
#include <functional>
#include <thread>
#include <atomic>
#include "effekte1_rand.h"
typedef const float(*Pal)[3];
struct Ramp{int n;struct{float h;int i;float s;}p[6];};
static const Ramp
 FEUER={4,{{.10f,2,1.f},{.38f,7,1.f},{.66f,6,1.f},{.95f,1,1.f}}},      // 006/007: rot-orange-gelb-weiss, als Eis blau-hellblau-weiss
 ZAUB={4,{{.08f,3,1.f},{.36f,4,1.f},{.66f,5,1.f},{.95f,6,1.f}}},       // 002/003: Aether, Bombos
 BEBEN={3,{{.08f,3,1.f},{.45f,4,1.f},{.92f,5,1.06f}}},                 // 004
 EIS={3,{{.10f,7,1.f},{.55f,6,1.f},{.92f,1,1.f}}},                     // ohne dunklen Rand
 GRAU={5,{{.05f,5,1.f},{.30f,7,.9f},{.58f,6,1.f},{.9f,1,1.f},{1.f,1,1.f}}};
struct Kap{float x,y,w,l,r0,r1,b,p,e;}; // Mitte, Winkel, Laenge, Radien, Biegung, Kernwaerme, Randwaerme
static const int SQ=16;
struct Bild{int bw,bh,W,H;std::vector<float>D,T,A;std::vector<std::array<float,8>>g;
  Bild(int w,int h):bw(w),bh(h),W(w*SQ),H(h*SQ),D(W*H,-99.f),T(W*H,0),A(W*H,0),g(W*H){for(auto&q:g)q.fill(0);}
  std::vector<Sperre>sp; // Randstrecken, vor denen die Form rund auslaeuft
  void sperren(){if(!sp.empty())for(int j=0;j<H;j++)for(int i=0;i<W;i++){int q=j*W+i;if(D[q]<-1.5f)continue;float x=(i+.5f)/SQ-.5f,y=(j+.5f)/SQ-.5f,L=9;for(auto&s:sp){float u=s.s=='l'||s.s=='r'?y:x,v=s.s=='l'?x+.5f:s.s=='r'?bw-.5f-x:s.s=='o'?y+.5f:bh-.5f-y,o=std::max(0.f,std::max(s.a-.1f-u,u-s.b-.1f));L=std::min(L,hypotf(o,v)-.42f+s.w*.35f);}if(L<4){D[q]=std::min(D[q],smin(D[q],L,.5f));T[q]=std::min(T[q],cl(.06f+L*.42f,0,2));}}}
  float k=.35f; // Weichheit der Verschmelzung
  template<class F>void form(F f){for(int j=0;j<H;j++)for(int i=0;i<W;i++){float d=-99,t=0;f((i+.5f)/SQ-.5f,(j+.5f)/SQ-.5f,d,t);int q=j*W+i;if(d>-3){D[q]=-smin(-D[q],-d,k);T[q]=std::max(T[q],t*ss(-.55f,.02f,d));}}}
  float pr=.80f; // Schwelle des Kerns
  float prof(float t)const{return ss(0,pr,t);}
  // Strich durch Punkte {x,y,r}; glatt = Rundung der Ecken
  void s(std::vector<V>L,float kern=1,float rand=.05f,bool glatt=true){
    if(glatt&&L.size()>2){std::vector<V>N;int n=L.size();for(int i=0;i+1<n;i++){V a=L[i?i-1:0],b=L[i],c=L[i+1],d=L[i+2<n?i+2:n-1];for(int u=0;u<6;u++){float s=u/6.f;auto f=[&](float A,float B,float C,float E){return .5f*(2*B+(C-A)*s+(2*A-5*B+4*C-E)*s*s+(3*B-A-3*C+E)*s*s*s);};N.push_back({f(a.x,b.x,c.x,d.x),f(a.y,b.y,c.y,d.y),mixf(b.z,c.z,s)});}}N.push_back(L.back());L=N;}
    form([&](float x,float y,float&d,float&t){for(size_t i=0;i+1<L.size();i++){V a=L[i],b=L[i+1];float X=b.x-a.x,Y=b.y-a.y,q=X*X+Y*Y,u=q>0?cl(((x-a.x)*X+(y-a.y)*Y)/q,0,1):0,r=mixf(a.z,b.z,u),e=r-hypotf(x-a.x-X*u,y-a.y-Y*u);d=std::max(d,e);if(e>-.5f)t=std::max(t,rand+(kern-rand)*prof(e/std::max(.3f,r)));}});}
  void l(float x0,float y0,float x1,float y1,float r0,float r1,float kern=1,float rand=.05f){s({{x0,y0,r0},{x1,y1,r1}},kern,rand);}
  // Ellipse, w = Drehung
  void e(float cx,float cy,float a,float b,float kern=1,float rand=.05f,float w=0){float c=cosf(w),s=sinf(w),m=std::min(a,b);form([&](float x,float y,float&d,float&t){x-=cx;y-=cy;float X=(x*c+y*s)/a,Y=(y*c-x*s)/b,r=sqrtf(X*X+Y*Y);d=(1-r)*m;t=rand+(kern-rand)*prof(1-r);});}
  // Stern mit n Zacken: Aussenradius R, Taille q (0..1), w = Drehung; Zacken laufen spitz zu
  void st(float cx,float cy,float R,float q,int n=4,float w=0,float kern=1,float rand=.10f){form([&](float x,float y,float&d,float&t){x-=cx;y-=cy;float r=hypotf(x,y),a=atan2f(y,x)-w,p=6.28318f/n;a-=roundf(a/p)*p;float u=r*cosf(a),v=fabsf(r*sinf(a)),br=q*R*powf(cl(1-u/R,0,1),1.5f)+.12f*cl(4*(1-u/R),0,1);d=u>R?-hypotf(u-R,v):(br-v);if(d<0)d=std::max(d,-hypotf(v,std::max(0.f,u-R)));float z=ss(R*1.02f,0,r);t=rand+(kern-rand)*cl(.25f*prof(cl(d/std::max(.25f,br),0,1))+.95f*z*ss(-.1f,.5f,d/std::max(.25f,br)),0,1);});}
  // duennes Kreuz mit spitzen oder stumpfen Enden: Laenge R, Dicke r innen, r1 aussen
  void kreuz(float cx,float cy,float R,float r,float r1,float w,float kern=1,float rand=.3f){for(int i=0;i<4;i++){float a=w+i*1.5708f;s({{cx,cy,r},{cx+R*.5f*cosf(a),cy+R*.5f*sinf(a),mixf(r,r1,.6f)},{cx+R*cosf(a),cy+R*sinf(a),r1}},kern,rand);}}
  // Stern mit geraden Kanten: Spitzen R, Kehlen ri
  void zack(float cx,float cy,float R,float ri,int n,float w,float kern=1,float rand=.1f){float p=3.14159f/n;V a{R,0,0},b{ri*cosf(p),ri*sinf(p),0};float X=b.x-a.x,Y=b.y-a.y,L=hypotf(X,Y);form([&](float x,float y,float&d,float&t){x-=cx;y-=cy;float r=hypotf(x,y),q=atan2f(y,x)-w;q-=roundf(q/(2*p))*2*p;float u=r*cosf(q),v=fabsf(r*sinf(q));d=-((u-a.x)*Y-(v-a.y)*X)/L;t=rand+(kern-rand)*prof(cl(d/(ri*.9f),0,1));});}
  // Waerme innerhalb eines Strichs auf val ziehen (Kuehlen/Heizen ohne neue Flaeche)
  void ton(std::vector<V>L,float val,float st=1){Bild q(bw,bh);q.k=.3f;q.pr=.9f;q.s(L,1,0);for(int i=0;i<W*H;i++)if(q.D[i]>-.4f){float a=st*ss(-.35f,.5f,q.D[i]);T[i]=T[i]*(1-a)+val*a;}}
  // dunkle Kontur um die aktuelle Form (nur wo das Original eine hat)
  void kontur(int i=5,float b=.75f){std::vector<float>d=D,t=T;for(float&x:D)if(x>-3)x+=b;for(float&x:T)x=0;Ramp R={1,{{0,i,1}}};leg(R,0);D=d;T=t;}
  void kap(const Kap&K){float c=cosf(K.w),s=sinf(K.w);std::vector<V>L;for(int i=0;i<=6;i++){float u=i/6.f,q=(u-.5f)*K.l,o=K.b*K.l*(1-4*(u-.5f)*(u-.5f));L.push_back({K.x+c*q-s*o,K.y+s*q+c*o,mixf(K.r0,K.r1,u)});}s2(L,K.p,K.e);}
  void s2(const std::vector<V>&L,float p,float e){s(L,p,e,false);}
  void kaps(const Kap*K,int n){for(int i=0;i<n;i++)kap(K[i]);}
  // Ebene auf das Bild legen: glut = schwacher Hof ausserhalb, satt = Deckung
  void leg(const Ramp&R,float glut=.15f,float satt=1){sperren();for(int q=0;q<W*H;q++){float d=D[q];if(d>-1.1f){float a=std::max(ss(-.22f,.22f,d),glut*ss(-1.f,-.05f,d))*satt,t=T[q];int i=0;while(i<R.n-1&&t>R.p[i+1].h)i++;auto&P=R.p[i];auto&N=R.p[std::min(i+1,R.n-1)];float m=N.h>P.h?cl((t-P.h)/(N.h-P.h),0,1):0;m=m*m*(3-2*m)*.6f+m*.4f;for(float&x:g[q])x*=1-a;g[q][P.i]+=a*(1-m)*P.s;g[q][N.i]+=a*m*N.s;A[q]=A[q]*(1-a)+a;}D[q]=-99;T[q]=0;}}
  // feste Farbe auf die aktuelle Form
  void farb(int i,float s=1,int j=0,float m=0){Ramp R={2,{{0,i,s},{1,j?j:i,s}}};if(j)for(float&t:T)t=m;leg(R,0);}
  void aus(const std::string&f,Pal pal){int TX=bw*4,TY=bh*4,S=SQ/4;std::vector<unsigned char>O(TX*TY*5,0);
    for(int y=0;y<TY;y++)for(int x=0;x<TX;x++){float G[8]={0},al=0;for(int j=0;j<S;j++)for(int i=0;i<S;i++){int q=(y*S+j)*W+x*S+i;for(int c=1;c<8;c++)G[c]+=g[q][c];al+=A[q];}
      unsigned char*o=&O[(y*TX+x)*5];if(al<.9f)continue;float z[3]={0};for(int c=0;c<3;c++)for(int i=1;i<8;i++)z[c]+=G[i]*pal[i][c]/al;int id[8],n=0;for(int i=1;i<8;i++)if(G[i]>.02f*al)id[n++]=i;if(!n)continue;
      float best=1e30f;for(int a=0;a<n;a++)for(int b=a;b<n;b++)for(int m=0;m<=(a==b?0:32);m++){float mm=m/32.f,zz=0,zw=0,ww=0;for(int c=0;c<3;c++){float w=pal[id[a]][c]*(1-mm)+pal[id[b]][c]*mm;zz+=z[c]*z[c];zw+=z[c]*w;ww+=w*w;}float s=cl(zw/ww,0,1.98f),e=zz-2*s*zw+s*s*ww;if(e<best-1e-3f){best=e;o[0]=id[a];o[1]=id[b];o[2]=roundf(mm*255);o[3]=roundf(s*128);}}
      o[4]=std::min(255.f,roundf(255*al/(S*S)));}
    FILE*h=fopen(f.c_str(),"wb");fwrite(O.data(),1,O.size(),h);fclose(h);}
};
struct Ding{std::string n;int bw,bh;Pal pal;std::function<void(Bild&)>f;};
static std::vector<Ding>DINGE;
static void ding(const char*n,int w,int h,Pal p,std::function<void(Bild&)>f){DINGE.push_back({n,w,h,p,f});}
#ifndef GRUPPE
#define GRUPPE 0
#endif
static const char GR=GRUPPE;
static void alle(const char*ord){std::atomic<size_t>nx{0};auto ar=[&]{for(size_t i;(i=nx++)<DINGE.size();){auto&d=DINGE[i];Bild b(d.bw,d.bh);for(auto&s:SPERREN)if(s.n[0]==GR&&d.n==s.n+1)b.sp.push_back(s);d.f(b);b.aus(std::string(ord)+"/"+d.n,d.pal);}};std::vector<std::thread>W;for(int i=0;i<3;i++)W.emplace_back(ar);for(auto&w:W)w.join();}
static const float
 AETHER[8][3]={{0},{32,49,41},{90,90,90},{65,123,156},{115,172,205},{164,222,255},{238,238,238},{164,164,164}},
 BOMBOS[8][3]={{0},{32,49,41},{90,90,90},{255,65,0},{255,123,0},{255,246,0},{238,238,238},{164,164,164}},
 QUAKE[8][3]={{0},{32,49,41},{90,90,90},{115,74,197},{164,106,189},{205,180,246},{238,238,238},{164,164,164}},
 FROT[8][3]={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}},
 FEIS[8][3]={{0},{255,255,255},{74,82,213},{98,189,197},{164,255,222},{41,41,41},{139,213,255},{123,148,255}};
