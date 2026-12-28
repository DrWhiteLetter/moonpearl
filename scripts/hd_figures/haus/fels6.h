// Hoehlenfels: Waende aus gebrochenen Bloecken als Hoehenfeld (Paket th6). Masse in SNES-Punkten.
// Wand laengs v, Tiefe u = 0 Krone (Licht) .. 24 Fuss, 24..32 Fusssteine und Boden. art 0 = hohe Felswand, 1 = Grubenwand.
#pragma once
#include "haus.h"
struct Stein6{float x,y,rx,ry,top,fall;int s;bool sym;int achse;}; // achse: sym spiegelt 0 = y, 1 = x, 2 = Diagonale
struct Feld6{
  std::vector<Stein6>S;std::function<float(float,float)>grund;      // Steine und Grundhang
  std::function<void(float,float,float&,float&)>licht;                 // Lichtrichtung in der Bildebene
  std::function<float(float,float)>tiefe;                              // Wandtiefe u
  std::function<void(float,float,float&,float&)>korn;                  // Lage fuer das Gesteinskorn (periodisch 16)
  int art=0,bw=1,bh=1;float dunkel=1;int P=16;                        // P = Periode des Korns laengs
  std::function<bool(float,float)>fuss;                                // Kachel mit der Farbreihe des Fusses (3 bzw. 4)
  bool fussda(float x,float y)const{return fuss?fuss(x,y):tiefe(x,y)>=24;}
};
static float stein6(const Stein6&q,float x,float y){
  float a=x-q.x,b=y-q.y;if(fabsf(a)>q.rx*1.5f||fabsf(b)>q.ry*1.5f)return -9;
  if(q.sym){if(q.achse==0)b=fabsf(b);else if(q.achse==1)a=fabsf(a);else{float m=(a+b)/2,d=fabsf(a-b)/2;a=m+d;b=m-d;}}
  float wx=.55f*(rau(x*.8f+q.s*3.1f,y*.8f,0,0,q.s)-.5f),wy=.55f*(rau(x*.8f,y*.8f+q.s*1.7f,0,0,q.s+1)-.5f);if(q.sym)wx=wy=0;
  a=(a+wx)/q.rx;b=(b+wy)/q.ry;const int N=7;float d=0,r=0;
  for(int i=0;i<N;i++){float w=(i+.75f*(hsh(i,q.s,1)-.5f)+hsh(q.s,3,2))*6.2832f/N,k=a*cosf(w)+b*sinf(w),in=.18f+.38f*hsh(i,q.s,3),st=.75f+.6f*hsh(i,q.s,4);
    d=std::max(d,(k-in)*st*q.fall);r=std::max(r,k);}
  float e=.88f+.05f*hsh(q.s,5,5);if(r>e)d+=(r-e)*26;                    // Bruchkante faellt steil ab
  return q.top-d+(hsh(q.s,7,1)-.5f)*1.1f*a+(hsh(q.s,8,1)-.5f)*1.1f*b;}
static float hoehe6(const Feld6&F,float x,float y){float h=F.grund(x,y);for(auto&q:F.S)h=std::max(h,stein6(q,x,y));
  float a,b;F.korn(x,y,a,b);int P3=F.P*3/4;return h+.34f*(fbm(a*.75f,b*.75f,P3,P3,77)-.5f)+.10f*(rau(a*2.5f,b*2.5f,F.P*5/2,F.P*5/2,78)-.5f);}
struct Netz6{int NX,NY;std::vector<Pkt>P;};
static void weichz(std::vector<float>&A,int NX,int NY,int r){std::vector<float>B(A.size());for(int k=0;k<2;k++){
  for(int y=0;y<NY;y++){double s=0;for(int i=-r;i<=r;i++)s+=A[y*NX+std::min(NX-1,std::max(0,i))];for(int x=0;x<NX;x++){B[y*NX+x]=s/(2*r+1);s+=A[y*NX+std::min(NX-1,x+r+1)]-A[y*NX+std::max(0,x-r)];}}
  for(int x=0;x<NX;x++){double s=0;for(int i=-r;i<=r;i++)s+=B[std::min(NY-1,std::max(0,i))*NX+x];for(int y=0;y<NY;y++){A[y*NX+x]=s/(2*r+1);s+=B[std::min(NY-1,y+r+1)*NX+x]-B[std::max(0,y-r)*NX+x];}}}}
// Farbe des Bodens unter dem Fels: der echte Boden scheint durch, Ersatzfarbe b (falls keiner zu finden ist)
static Pkt boden6(int c=11){Pkt p=leer();p.g[c]=.004f;p.boden=.996f;return p;}
static Maler fels6(const Feld6&F){
  const int A=16,R=3*A;int NX=(F.bw*8+6)*A,NY=(F.bh*8+6)*A;auto N=std::make_shared<Netz6>();N->NX=NX;N->NY=NY;N->P.resize(NX*NY);std::vector<float>H(NX*NY);
  std::atomic<int>z{0};auto arb=[&]{for(int y;(y=z++)<NY;)for(int x=0;x<NX;x++)H[y*NX+x]=hoehe6(F,(x+.5f-R)/A,(y+.5f-R)/A);};std::vector<std::thread>W;for(int i=0;i<2;i++)W.emplace_back(arb);for(auto&w:W)w.join();
  std::vector<float>B1=H,B2=H,M(H.size());weichz(B1,NX,NY,5);weichz(B2,NX,NY,16);
  auto ist=[&](int k){return H[k]>.35f;};for(size_t k=0;k<M.size();k++)M[k]=ist(k);std::vector<float>MS=M;weichz(MS,NX,NY,12);
  for(int y=1;y<NY-1;y++)for(int x=1;x<NX-1;x++){int k=y*NX+x;float X=(x+.5f-R)/A,Y=(y+.5f-R)/A,u=F.tiefe(X,Y);
    const int e=2;auto g=[&](int i,int j){return H[std::min(NY-1,std::max(0,y+j))*NX+std::min(NX-1,std::max(0,x+i))];};
    float gx=(g(e,0)-g(-e,0))*A/(2*e),gy=(g(0,e)-g(0,-e))*A/(2*e);float l=1/sqrtf(gx*gx*.55f+gy*gy*.55f+1),nx=-gx*.74f*l,ny=-gy*.74f*l,lx,ly;F.licht(X,Y,lx,ly);
    float dif=nx*lx+ny*ly,c1=H[k]-B1[k],c2=H[k]-B2[k];                  // Neigung zum Licht, Kante, Mulde
    float t=.52f+.60f*dif-.14f*(1-l)+cl(c1*.55f,-.55f,.16f)+cl(c2*.16f,-.42f,.10f);
    float a,b;F.korn(X,Y,a,b);t+=.13f*(fbm(a*.5f,b*1.0f,F.P/2,F.P,81)-.5f)+.05f*(rau(a*3,b*3,F.P*3,F.P*3,82)-.5f);
    float n1=rau(a*1.25f,b*1.25f,F.P*5/4,F.P*5/4,83);t-=.17f*ss(.86f,.93f,n1);        // Narben
    float ri=fabsf(fbm(a*.375f,b*.375f,F.P*3/8,F.P*3/8,84)-.5f);t-=.20f*ss(.016f,.004f,ri)*ss(.50f,.62f,rau(a*.25f,b*.25f,F.P/4,F.P/4,85)); // Risse
    Pkt p;bool fu=F.fussda(X,Y);
    if(fu){p=ramp({9,14},t*1.05f+(F.art?-.02f:.02f)-.10f*ss(26.f,30.f,u));}
    else if(F.art==0){float kr=ss(7.f,1.f,u)*.10f-ss(12.f,24.f,u)*.17f;p=ramp({9,10,11,12,13},(t+kr)*1.02f);auf(p,ton(9,.92f),.75f*ss(23.2f,24.6f,u)*(F.fuss?0:1));}
    else p=ramp({9,10,11,12,13},(t+ss(6.f,2.f,u)*.10f)*(1-.62f*ss(5.f,22.f,u)));
    if(u>=24&&H[k]<.35f){float m=MS[k];if(!fu)p=ton(9,.9f);else{Pkt q=boden6();float rest=F.fuss?0:.92f-.66f*ss(29.4f,32.f,u);schattig(q,9,std::max(rest,cl(.25f+1.5f*m,0,.93f)*ss(0.f,.16f,m)));p=q;}}
    if(u<0){if(F.art==0)p=ton(9);else if(H[k]<11.5f){Pkt q=boden6(10);schattig(q,9,.75f*ss(-3.5f,0.f,u));p=q;}}
    N->P[k]=p;}
  return [N,R,A](float x,float y){int X=std::min(N->NX-2,std::max(1,(int)floorf(x*A)+R)),Y=std::min(N->NY-2,std::max(1,(int)floorf(y*A)+R));return N->P[Y*N->NX+X];};}
// ---- Steinreihen einer geraden Wand, v von v0 bis v1; quer = true: Wand laengs x (Krone oben), sonst laengs y (Krone links)
static void reihe6(std::vector<Stein6>&S,int art,bool quer,float v0,float v1,std::function<bool(float u,float v)>darf=nullptr){
  auto setz=[&](float u,float v,float ru,float rv,float top,float fall,int s,bool sym=false){if(v<v0||v>v1||(darf&&!darf(u,v)))return;if(quer)S.push_back({v,u,rv,ru,top,fall,s,sym,1});else S.push_back({u,v,ru,rv,top,fall,s,sym,0});};
  int o=quer?0:40;
  if(art==0)for(int k=-3;k<8;k++){float b=k*16;
    setz(6.8f,b,7.4f,8.1f,13.f,6.2f,301+o);
    setz(17.8f,b+4.1f,5.6f,4.3f,8.6f,4.6f,302+o);setz(17.4f,b+12.1f,5.2f,4.2f,8.2f,4.4f,303+o);
    setz(27.0f,b,3.9f,4.5f,4.6f,3.6f,304+o,true);setz(27.1f,b+8,3.7f,4.0f,4.4f,3.5f,305+o,true);}
  else for(int k=-3;k<8;k++){float b=k*16;
    setz(3.9f,b+4,4.2f,4.25f,15.f,4.0f,321+o);setz(4.0f,b+12,4.1f,4.25f,15.f,3.8f,322+o);
    for(int h=0;h<16;h+=8){setz(11.8f,b+h,4.5f,4.3f,10.f,4.0f,324+o);setz(19.7f,b+h+4,4.2f,4.2f,6.2f,3.6f,326+o);}
    setz(27.0f,b,3.9f,4.5f,4.6f,3.6f,304+o,true);setz(27.1f,b+8,3.7f,4.0f,4.4f,3.5f,305+o,true);}
}
static float hang6(int art,float u){if(u>28.2f)return -1;return art==0?std::max(.1f,(28.f-u)*.32f-1.0f):std::max(.1f,(28.f-u)*.42f-1.2f);}
// Licht: Krone hell, dazu Licht von oben links bzw. oben
static void lichtq(float u,float&x,float&y){float k=ss(24.5f,22.f,u);x=-.42f*k;y=-.86f;}
static void lichtl(float u,float&x,float&y){float k=ss(24.5f,22.f,u);x=-.70f-.12f*(1-k);y=-.62f*k;}
static float falt6(float v){v=fmodf(v+320,16);return v<8?v:16-v;}
static Feld6 gerade6(int art,bool quer,int nk=2){Feld6 F;F.P=art?8:16;F.art=art;reihe6(F.S,art,quer,-20,nk*8+20);F.bw=quer?nk:4;F.bh=quer?4:nk;
  F.grund=[=](float x,float y){return hang6(art,quer?y:x);};F.tiefe=[=](float x,float y){return quer?y:x;};
  F.licht=[=](float x,float y,float&a,float&b){quer?lichtq(y,a,b):lichtl(x,a,b);};
  F.korn=[=](float x,float y,float&a,float&b){float u=quer?y:x,v=quer?x:y;if(u>=24)v=falt6(v);if(art==1)v=fmodf(v+320,8);a=quer?v:u;b=quer?u:v;};return F;}
// Ecken, Krone links oben. vor = false: Raumecke, true: vorspringende Ecke. Nur die Diagonalkacheln (k,k) sind neu.
static Feld6 ecke6(int art,bool vor){Feld6 F;F.art=art;F.bw=F.bh=4;
  if(!vor){auto d=[](float u,float v){return v>=u-1.2f;};reihe6(F.S,art,true,-2,52,d);reihe6(F.S,art,false,-2,52,d);}
  else{auto d=[](float u,float v){return v<=u+1.2f;};reihe6(F.S,art,true,-20,34,d);reihe6(F.S,art,false,-20,34,d);}
  if(art==0){if(!vor){F.S.push_back({4.3f,4.3f,5.0f,5.0f,14.8f,4.6f,361,false,2});F.S.push_back({12.0f,12.0f,4.6f,4.6f,10.4f,4.6f,362,false,2});F.S.push_back({26.9f,26.9f,4.2f,4.2f,5.6f,3.8f,364,true,2});}
    else{F.S.push_back({4.2f,4.2f,4.6f,4.6f,13.6f,5.f,365,false,2});F.S.push_back({11.8f,11.8f,4.3f,4.3f,11.6f,4.4f,366,false,2});F.S.push_back({19.8f,19.8f,4.2f,4.2f,8.6f,4.2f,367,false,2});F.S.push_back({26.9f,26.9f,4.2f,4.2f,5.6f,3.8f,368,true,2});}}
  else{float T[4]={15.4f,10.6f,6.4f,4.f};for(int k=0;k<4;k++)F.S.push_back({k*8+(k==3?2.7f:4.f),k*8+(k==3?2.7f:4.f),k==3?3.9f:4.3f,k==3?3.9f:4.3f,T[k],3.8f,370+k+(vor?9:0),k==3,2});}
  F.grund=[=](float x,float y){return hang6(art,vor?std::max(x,y):std::min(x,y));};F.tiefe=[=](float x,float y){int i=(int)floorf(x/8),j=(int)floorf(y/8);return i==j?8*i+std::min(7.99f,std::max(0.f,(vor?std::max(x,y):std::min(x,y))-8*i)):vor?std::max(x,y):std::min(x,y);};
  F.licht=[=](float x,float y,float&a,float&b){bool q=vor?y>x:y<x;float w=ss(-1.5f,1.5f,vor?y-x:x-y),u=vor?std::max(x,y):std::min(x,y),a0,b0,a1,b1;(void)q;lichtq(u,a0,b0);lichtl(u,a1,b1);a=mixf(a1,a0,w);b=mixf(b1,b0,w);};
  F.korn=[](float x,float y,float&a,float&b){a=x;b=y;};return F;}
// Schraege, Krone links oben: Tiefe u = x+y-8, laengs v = x-y (Steine um .71 verkleinert); 5 x 2 Kacheln
static Feld6 schraeg6(int art){Feld6 F;F.art=art;F.bw=5;F.bh=1;F.fuss=[](float x,float y){return (int)floorf(x/8)+(int)floorf(y/8)>=4;};auto G=std::make_shared<Feld6>(gerade6(art,false,2));G->S.clear();reihe6(G->S,art,false,-60,60);
  F.grund=[G](float x,float y){float u=x+y-8,v=y-x+8;float h=G->grund(u,v);for(auto&q:G->S)h=std::max(h,stein6(q,u,v));return h;};
  F.tiefe=[](float x,float y){return x+y-8;};
  F.licht=[](float x,float y,float&a,float&b){float u=x+y-8;float k=ss(24.5f,22.f,u);a=-.60f-.05f*k;b=-.74f+.05f*(1-k);};
  F.korn=[](float x,float y,float&a,float&b){a=x+y;b=y-x+320;};return F;}
// Eckkacheln (k,k): an den vier Raendern genau das Bild der geraden Wand, innen der Eckstein
static Maler eckbild6(int art,bool vor){Maler E=fels6(ecke6(art,vor)),Q=fels6(gerade6(art,true,4)),L=fels6(gerade6(art,false,4));
  return [=](float x,float y){Pkt p=E(x,y);int k=(int)floorf(x/8);if(k!=(int)floorf(y/8))return p;float X=x-8*k,Y=y-8*k,o=std::min(Y,8-X),u=std::min(X,8-Y); // o = Rand oben/rechts, u = Rand links/unten
    bool r=o<u;Pkt q=(r!=vor)?Q(x,y):L(x,y);auf(p,q,ss(1.9f,.25f,std::min(o,u))*ss(0.f,.5f,fabsf(o-u)+.35f));return p;};}
