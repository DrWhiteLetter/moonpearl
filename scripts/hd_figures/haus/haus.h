// Zeichenkern fuer Innenraeume. Ein Bild = bw x bh Kacheln (8x8 SNES-Punkte), Koordinaten x,y in SNES-Punkten ab links oben.
// Farbe = Gewichte je Palettenindex (g[1..15]), boden = Anteil, mit dem der Boden unter dem Moebel durchscheint (0 = deckend).
#pragma once
#include "../link-neu/modell.h"
#include <string>
#include <memory>
#include <thread>
#include <atomic>
#include <functional>
#include <initializer_list>
#include <cstring>
#include <cstdio>
struct Pkt{float g[16];float boden;};
typedef std::function<Pkt(float x,float y)> Maler;
struct Bild{std::string name;int bw,bh;Maler f;};
// ---- Farben
static inline Pkt leer(){Pkt p;memset(&p,0,sizeof p);return p;}
static inline Pkt frei(){Pkt p=leer();p.boden=1;return p;}
// t 0..1 entlang einer Farbreihe dunkel -> hell, hell = Helligkeit (1 = Originalfarbe)
static inline Pkt ramp(std::initializer_list<int> r,float t,float hell=1){Pkt p=leer();int n=(int)r.size();const int*c=r.begin();t=cl(t,0,1)*(n-1);int i=std::min((int)t,n-1);float f=t-i;p.g[c[i]]+=(1-f)*hell;if(i+1<n)p.g[c[i+1]]+=f*hell;return p;}
static inline Pkt ton(int c,float hell=1){Pkt p=leer();p.g[c]=hell;return p;}
static inline void auf(Pkt&p,const Pkt&o,float al){al=cl(al,0,1);float k=al;for(int i=0;i<16;i++)p.g[i]=p.g[i]*(1-k)+o.g[i]*k;p.boden=p.boden*(1-k)+o.boden*k;}
static inline void hell(Pkt&p,float s){for(float&x:p.g)x*=s;}
// Schatten auf durchscheinendem Boden: dunkler Index c mit Deckung al
static inline void schattig(Pkt&p,int c,float al){Pkt q=ton(c,.7f);auf(p,q,al);}
// ---- Rauschen, auf Wunsch periodisch (px,py in Zellen, 0 = nicht)
static inline float hsh(int x,int y,int s=0){unsigned h=(unsigned)x*374761393u+(unsigned)y*668265263u+(unsigned)s*2246822519u;h=(h^(h>>13))*1274126177u;h^=h>>16;return (h&0xffffff)/16777215.f;}
static inline int md(int a,int m){return m?((a%m)+m)%m:a;}
static inline float rau(float x,float y,int px=0,int py=0,int s=0){int ix=(int)floorf(x),iy=(int)floorf(y);float u=x-ix,v=y-iy;u=u*u*(3-2*u);v=v*v*(3-2*v);auto h=[&](int a,int b){return hsh(md(ix+a,px),md(iy+b,py),s);};return (h(0,0)*(1-u)+h(1,0)*u)*(1-v)+(h(0,1)*(1-u)+h(1,1)*u)*v;}
static inline float fbm(float x,float y,int px=0,int py=0,int s=0){return .57f*rau(x,y,px,py,s)+.28f*rau(x*2,y*2,px*2,py*2,s+7)+.15f*rau(x*4,y*4,px*4,py*4,s+13);}
// Holzmaserung laengs x: -1..1. laenge = Periode in x (SNES-Punkte, Vielfaches von 8), 0 = keine
static inline float maser(float x,float y,int s=0,int laenge=0){float w=fbm(x/8,y*.45f,laenge/8,0,s)*7+y*1.15f;float l=sinf(w*3.1f+1.6f*rau(x/4,y*.8f,laenge/4,0,s+3));float f=rau(x/2,y*6,laenge/2,0,s+5)-.5f;return cl(.62f*l*fabsf(l)+.75f*f,-1,1);}
static inline float rund2(float x,float y,float w,float h,float r){float a=fabsf(x)-w+r,b=fabsf(y)-h+r;return sqrtf(std::max(a,0.f)*std::max(a,0.f)+std::max(b,0.f)*std::max(b,0.f))+std::min(std::max(a,b),0.f)-r;}
static inline float strich(float d,float b,float w=.12f){return ss(b+w,b-w,fabsf(d));}
// ---- 3D-Moebel. Ursprung = Bildpunkt (cx,cy), y oben, z zum Betrachter, Boden y = 0. kipp = Blick von oben in Radiant.
struct Holz3{int m;};
struct Moebel{std::function<Tr(V)>f;std::function<Pkt(int m,V p,V n,float licht,float glanz)>farbe;float cx,cy,kipp=.92f;int kontur=1;float schatten=.6f;bool symm=true;float konturst=1;};
struct Rend{int bw,bh,NX,NY;std::vector<Pkt>P;};
static float weich(const std::function<Tr(V)>&f,V p,V l){float r=1,t=.3f;for(int i=0;i<18;i++){float d=f(p+l*t).d;r=std::min(r,6*d/t);if(r<0)return 0;t+=cl(d,.2f,1.2f);if(t>12)break;}return cl(r,0,1);}
static std::shared_ptr<Rend> rendere(const Moebel&K,int bw,int bh){
  auto R=std::make_shared<Rend>();R->bw=bw;R->bh=bh;int NX=R->NX=bw*8*16,NY=R->NY=bh*8*16;R->P.assign(NX*NY,leer());
  std::vector<float>Z(NX*NY,1e9f);std::vector<int>M(NX*NY,-1);
  float c=cosf(K.kipp),s=sinf(K.kipp);V d{0,-s,-c},up{0,c,-s};V L=norm(K.symm?V{0,1.f,.62f}:V{-.45f,1.f,.62f});
  std::atomic<int>zeile{0};auto arb=[&]{for(int y;(y=zeile++)<NY;)for(int x=0;x<NX;x++){
    float sx=(x+.5f)/16-K.cx,sy=K.cy-(y+.5f)/16;V o=V{sx,0,0}+up*sy-d*50;float tb=o.y/s,t=0;int m=-1;Tr r;
    for(int i=0;i<220&&t<tb;i++){r=K.f(o+d*t);if(r.d<.008f){m=r.m;break;}t+=r.d*.8f;}
    Pkt&q=R->P[y*NX+x];if(m>=0){V p=o+d*t;const float e=.03f;auto D=[&](V a){return K.f(p+a).d-K.f(p-a).d;};V n=norm({D({e,0,0}),D({0,e,0}),D({0,0,e})});
      float ao=0,w=1;for(int i=1;i<=4;i++){float h=.13f*i*i+.12f;ao+=w*(h-std::min(K.f(p+n*h).d,(p+n*h).y+.02f));w*=.62f;}ao=cl(1-ao*.55f,.35f,1);
      float dif=cl(dot(n,L)*.6f+.4f,0,1),li=(cl(.30f+.80f*dif*(.55f+.45f*weich(K.f,p+n*.12f,L)),0,1.1f))*mixf(.6f,1,ao);float gl=powf(cl(dot(n,norm(L-d)),0,1),28);
      q=K.farbe(m,p,n,cl(li,0,1),gl);q.boden=0;Z[y*NX+x]=t;M[y*NX+x]=m;}
    else{V p=o+d*tb;q=frei();float a=0;for(int i=1;i<=5;i++){float h=.5f*i;float dd=std::min(K.f(p+V{0,h*.7f,0}).d,K.f(p+V{0,h,h*.35f}).d);a=std::max(a,cl(1-dd/(.35f+h*.95f),0,1)*(1.15f-.13f*i));}
      float sh=1-weich(K.f,p+V{0,.05f,0},norm({0,1.f,-.55f}));float bx=(x+.5f)/16,by=(y+.5f)/16,rb=ss(0,1.4f,std::min(bx,bw*8-bx))*ss(0,1.2f,std::min(by,bh*8-by));float al=cl(std::max(a*.85f,sh*.62f)*K.schatten*1.35f,0,.86f)*rb;schattig(q,K.kontur,al);}}};
  std::vector<std::thread>W;for(int i=0;i<2;i++)W.emplace_back(arb);for(auto&w:W)w.join();
  // schlanke Kontur aussen und an Tiefenspruengen
  std::vector<float>li(NX*NY,0);const int RA=5;
  for(int y=0;y<NY;y++)for(int x=0;x<NX;x++){int k=y*NX+x;float w=0;for(int j=-RA;j<=RA;j++)for(int i=-RA;i<=RA;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=NX||Y>=NY)continue;float r=sqrtf(i*i+j*j);if(r>RA)continue;int o=Y*NX+X;if(M[k]<0){if(M[o]>=0)w=std::max(w,ss(RA+.3f,RA-1.8f,r));}else if(M[o]>=0){float dz=Z[k]-Z[o],a=ss(.5f,1.4f,dz)*.8f;if(M[o]!=M[k])a=std::max(a,ss(.03f,.25f,dz)*.5f);w=std::max(w,a*ss(4.f,2.f,r));}}li[k]=w*K.konturst;}
  for(int k=0;k<NX*NY;k++)if(li[k]>0)auf(R->P[k],ton(K.kontur,.85f),li[k]*.92f);
  return R;}
static Maler aus(std::shared_ptr<Rend>R){return [R](float x,float y){int X=(int)floorf(x*16),Y=(int)floorf(y*16);X=std::min(R->NX-1,std::max(0,X));Y=std::min(R->NY-1,std::max(0,Y));return R->P[Y*R->NX+X];};}
// ---- Ausgabe: je Texel 16 float Gewichte + boden (4x4 Abtastung); haus.py waehlt Farbpaar, Mischung und Helligkeit
static void schreibe(const std::vector<Bild>&B,const char*ord){for(auto&b:B){int TX=b.bw*32,TY=b.bh*32;std::vector<float>o(TX*TY*17,0);std::atomic<int>z{0};auto arb=[&]{for(int y;(y=z++)<TY;)for(int x=0;x<TX;x++){float*q=&o[(y*TX+x)*17];for(int j=0;j<4;j++)for(int i=0;i<4;i++){Pkt p=b.f((x+(i+.5f)/4)/4,(y+(j+.5f)/4)/4);for(int c=0;c<16;c++)q[c]+=p.g[c]/16;q[16]+=p.boden/16;}}};
  std::vector<std::thread>W;for(int i=0;i<2;i++)W.emplace_back(arb);for(auto&w:W)w.join();FILE*f=fopen((std::string(ord)+"/"+b.name+".f32").c_str(),"wb");int k[2]={b.bw,b.bh};fwrite(k,4,2,f);fwrite(o.data(),4,o.size(),f);fclose(f);}}
