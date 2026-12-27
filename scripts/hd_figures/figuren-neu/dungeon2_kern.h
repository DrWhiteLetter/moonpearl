// Kopie von kern.h fuer dungeon2: Werkstoff traegt zwei Zusatzwerte u,v (0..1), Licht je Teil waehlbar (lx=0 fuer gespiegelte Haelften), Kontaktbild bogen.ppm.
// Allgemeiner Renderer fuer neu modellierte Figuren (aus link-neu/link.cpp). Ein Block = 16x16 SNES-Punkte -> 64x64 Texel x (A,B,mix,shade,deckung).
#pragma once
#include "../link-neu/modell.h"
#include <string>
#include <thread>
#include <atomic>
#include <functional>
static const float KAM=.36f; static const int SS=4;
// Farbe eines Werkstoffs: Mischung a..b und Helligkeit im Schatten/Licht, Glanz, Glanzfarbe
struct Stoff{int a,b;float m0,m1,s0,s1,gl;};
struct Probe{bool da;float z;int m;float u,v;float g[16];};
static inline int M(int m,float u,float v=0){return m|(int)(cl(u,0,1)*1023)<<8|(int)(cl(v,0,1)*1023)<<18;}
struct Teil{std::string name;std::function<Tr(V)>f;std::function<V(V)>innen;float ox,oy;int gesicht=0;int bw=16,bh=16;float lx=-.45f;std::function<Tr(V)>nf;}; // bw,bh: Bildgroesse in SNES-Punkten (Vielfache von 8)
struct Figur{const float(*pal)[3];const Stoff*st;std::function<void(Probe&,V,V,int,float,float)>deko;std::vector<Teil>teile;};
static inline void misch(Probe&q,int a,int b,float m,float s){for(float&x:q.g)x=0;q.g[a]+=(1-m)*s;q.g[b]+=m*s;}
static inline void ueber(Probe&q,int a,int b,float m,float s,float al){al=cl(al,0,1);for(float&x:q.g)x*=1-al;q.g[a]+=(1-m)*s*al;q.g[b]+=m*s*al;}
static inline float ei(float x,float y,float cx,float cy,float a,float b,float w=.10f){float d=sqrtf((x-cx)*(x-cx)/(a*a)+(y-cy)*(y-cy)/(b*b));return ss(1+w/a,1-w/a,d);}
static bool strahl(const Teil&S,V o,V d,float&tt,int&m){float t=0;for(int i=0;i<190;i++){Tr r=S.f(o+d*t);if(r.d<.008f){tt=t;m=r.m;return true;}t+=r.d*.75f;if(t>84)return false;}return false;}
static float schatten(const Teil&S,V p,V l){float r=1,t=.25f;for(int i=0;i<16;i++){float d=S.f(p+l*t).d;r=std::min(r,5*d/t);if(r<0)return 0;t+=cl(d,.2f,1);if(t>9)break;}return cl(r,0,1);}
static void farbe(const Figur&F,const Teil&S,Probe&q,V p,V n,V d){
  const V L=norm({S.lx,1.0f,.75f});
  float dif=cl(dot(n,L)*.62f+.38f,0,1),sch=schatten(S,p+n*.12f,L),ao;{float o=0,w=1;for(int i=1;i<=4;i++){float h=.22f*i*i*.6f+.1f;o+=w*(h-S.f(p+n*h).d);w*=.62f;}ao=cl(1-o*.62f,.32f,1);}
  float l=dif*(.45f+.55f*sch),hell=cl(.36f+.80f*l+.12f*(.5f+.5f*n.y),0,1.25f)*mixf(.62f,1,ao);
  float k=ss(.38f,1.05f,hell);V H=norm(L-d);float sp=powf(cl(dot(n,H),0,1),24)*sch;const Stoff&s=F.st[q.m];
  misch(q,s.a,s.b,cl(mixf(s.m0,s.m1,k),0,1),mixf(s.s0,s.s1,k));if(s.gl>0)ueber(q,1,1,0,1,cl(sp*s.gl,0,.9f));
  F.deko(q,S.innen(p),n,S.gesicht,k,sp);
  float fr=powf(1-cl(-dot(n,d),0,1),3)*ss(-.2f,.6f,n.y)*.22f;for(float&x:q.g)x*=1+fr;}
static void rechne(const Figur&F,const Teil&S,unsigned char*out){
  const int NX=S.bw*16,NY=S.bh*16,TX=S.bw*4,TY=S.bh*4;
  std::vector<Probe>B(NX*NY);float cp=cosf(KAM),sp=sinf(KAM);V d{0,-sp,-cp},up{0,cp,-sp};
  for(int y=0;y<NY;y++)for(int x=0;x<NX;x++){Probe&q=B[y*NX+x];memset(&q,0,sizeof q);float sx=(x+.5f)/16-S.bw*.5f-S.ox,sy=S.bh*.5f-(y+.5f)/16-S.oy;V o=V{sx,0,0}+up*sy-d*40;float t;int m;
    if(strahl(S,o,d,t,m)){q.da=true;q.z=t;q.m=m&255;q.u=(m>>8&1023)/1023.f;q.v=(m>>18&1023)/1023.f;V p=o+d*t;const float e=.03f;V n=norm({S.f(p+V{e,0,0}).d-S.f(p-V{e,0,0}).d,S.f(p+V{0,e,0}).d-S.f(p-V{0,e,0}).d,S.f(p+V{0,0,e}).d-S.f(p-V{0,0,e}).d});if(S.nf){V w=S.innen(p);n=rx(norm({S.nf(w+V{e,0,0}).d-S.nf(w-V{e,0,0}).d,S.nf(w+V{0,e,0}).d-S.nf(w-V{0,e,0}).d,S.nf(w+V{0,0,e}).d-S.nf(w-V{0,0,e}).d}),-KAM);} // Normale aus dem ungedehnten Bildraum-Modell
      farbe(F,S,q,p,n,d);}}
  static const int RI=4,RA=7;std::vector<float>li(NX*NY,0),au(NX*NY,0);
  for(int y=0;y<NY;y++)for(int x=0;x<NX;x++){Probe&q=B[y*NX+x];if(q.da){float w=0,s=0;for(int j=-RI;j<=RI;j++)for(int i=-RI;i<=RI;i++){int X=x+i,Y=y+j;float r=sqrtf(i*i+j*j);if(r>RI||X<0||Y<0||X>=NX||Y>=NY)continue;Probe&o=B[Y*NX+X];if(!o.da){s=std::max(s,ss(3.6f,1.5f,r));continue;}float dz=q.z-o.z,a=ss(.45f,1.3f,dz);if(o.m!=q.m)a=std::max(a,ss(.02f,.2f,dz)*.55f);w=std::max(w,a*ss(RI+.5f,RI-1.5f,r));}li[y*NX+x]=w;au[y*NX+x]=s;}
    else{float w=0;for(int j=-RA;j<=RA;j++)for(int i=-RA;i<=RA;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=NX||Y>=NY||!B[Y*NX+X].da)continue;w=std::max(w,ss(RA+.3f,RA-2.2f,sqrtf(i*i+j*j)));}au[y*NX+x]=w;}}
  for(int ty=0;ty<TY;ty++)for(int tx=0;tx<TX;tx++){float g[16]={0},al=0;
    for(int j=0;j<SS;j++)for(int i=0;i<SS;i++){int k=(ty*SS+j)*NX+tx*SS+i;Probe&q=B[k];if(q.da){float l=std::max(li[k]*.72f,au[k]*.85f);for(int c=0;c<16;c++)g[c]+=q.g[c]*(1-l*.80f);g[5]+=l*.5f;al+=1;}else if(au[k]>0){g[5]+=au[k]*.8f;al+=au[k];}}
    unsigned char*o=out+(ty*TX+tx)*5;memset(o,0,5);if(al<.35f)continue;
    float z[3]={0};for(int c=0;c<3;c++)for(int i=1;i<16;i++)z[c]+=g[i]*F.pal[i][c]/al;int id[16],n=0;for(int i=1;i<16;i++)if(g[i]>.02f*al)id[n++]=i;if(!n)id[n++]=5;
    float best=1e30f;for(int a=0;a<n;a++)for(int b=a;b<n;b++)for(int m=0;m<=(a==b?0:16);m++){float mm=m/16.f,zz=0,zw=0,ww=0;for(int c=0;c<3;c++){float w=F.pal[id[a]][c]*(1-mm)+F.pal[id[b]][c]*mm;zz+=z[c]*z[c];zw+=z[c]*w;ww+=w*w;}float s=cl(zw/ww,0,1.98f),e=zz-2*s*zw+s*s*ww;if(e<best-1e-3f){best=e;o[0]=id[a];o[1]=id[b];o[2]=roundf(mm*255);o[3]=roundf(s*128);}}
    o[4]=std::min(255.f,roundf(255*al/(SS*SS)));}}
// Gesicht im Stil von Link: iris = Farbindex der Augen, boese = zornige Brauen
static void gesicht(Probe&q,V p,float L,int iris,int augen,int haar,bool wimpern){
  if(p.z<1.2f)return;float x=p.x,y=p.y;
  for(int s=-1;s<=1;s+=2)ueber(q,4,2,.45f,L*1.03f,.6f*ei(x,y,s*3.3f,-3.3f,1.2f,.75f,.9f));
  for(int s=-1;s<=1;s+=2){float cx=s*2.05f,cy=-1.7f,X=(x-cx)*s,Y=y-cy;
    if(augen==1){float bg=Y+.35f*X*X-.05f;ueber(q,5,5,0,1,ss(.26f,.14f,fabsf(bg))*ss(1.35f,1.1f,fabsf(X)));}
    else{float h=1.45f,a=ei(X,Y,0,0,1.1f,h);ueber(q,1,1,0,.98f-.22f*ss(.2f,1.3f,Y),a);float iy=-.12f,ir=ei(X,Y,-.1f,iy,.82f,1.08f)*a;
      ueber(q,5,iris,cl(.5f-.45f*(Y-iy)/1.1f,.1f,.95f),1.1f,ir);ueber(q,5,5,0,.75f,ei(X,Y,-.1f,iy+.1f,.42f,.56f)*a);ueber(q,1,1,0,1,ei(x,Y,cx-.4f,iy+.5f,.3f,.36f)*a);ueber(q,1,1,0,1,.75f*ei(x,Y,cx+.2f,iy-.5f,.17f,.19f)*a);
      float ob=h*sqrtf(std::max(0.f,1-X*X/1.4f));ueber(q,5,5,0,.9f,ss(.36f,.16f,fabsf(Y-ob+.02f))*ss(1.5f,1.2f,fabsf(X-.12f))*(Y>-.1f));
      if(wimpern)ueber(q,5,5,0,.9f,ss(.24f,.1f,fabsf(Y-.55f-(X-1.05f)*.75f))*(X>1.0f)*ss(1.85f,1.55f,X));}
    float by=Y-(2.05f-.16f*X*X);ueber(q,haar,5,.35f,.8f,.8f*ss(.27f,.14f,fabsf(by))*ss(1.25f,.95f,fabsf(X-.1f)));}
  ueber(q,3,3,0,.95f,.5f*ei(x,y,.2f,-3.4f,.38f,.16f));
  float my=y+4.4f;ueber(q,2,5,.3f,.85f,ss(.30f,.13f,fabsf(my-(.2f*x*x-.08f)))*ss(.85f,.6f,fabsf(x)));}
static void alle(const Figur&F,const char*ord){size_t N=F.teile.size();std::vector<std::vector<unsigned char>>E(N);std::atomic<size_t>nx{0};auto arb=[&]{for(size_t i;(i=nx++)<N;){auto&b=E[i];b.resize(F.teile[i].bw*F.teile[i].bh*16*5);rechne(F,F.teile[i],b.data());FILE*g=fopen((std::string(ord)+"/"+F.teile[i].name).c_str(),"wb");fwrite(b.data(),1,b.size(),g);fclose(g);}};std::vector<std::thread>W;for(int i=0;i<3;i++)W.emplace_back(arb);for(auto&w:W)w.join();
  const int Z=3;int bx=0,by=0,sp=1;for(auto&t:F.teile){bx=std::max(bx,t.bw*4*Z+12);by=std::max(by,t.bh*4*Z+12);}sp=std::max(1,1600/bx);int zz=(N+sp-1)/sp,WW=sp*bx,H=zz*by;std::vector<unsigned char>B(WW*H*3);for(int i=0;i<WW*H;i++){B[i*3]=118;B[i*3+1]=150;B[i*3+2]=92;}
  for(size_t i=0;i<N;i++){int w=F.teile[i].bw*4,h=F.teile[i].bh*4,X=i%sp*bx+6,Y=i/sp*by+6;for(int y=0;y<h*Z;y++)for(int x=0;x<w*Z;x++){unsigned char*o=&E[i][(y/Z*w+x/Z)*5];float al=o[4]/255.f,m=o[2]/255.f,s=o[3]/128.f;for(int c=0;c<3;c++){unsigned char&d=B[((Y+y)*WW+X+x)*3+c];d=cl((F.pal[o[0]][c]*(1-m)+F.pal[o[1]][c]*m)*s,0,255)*al+d*(1-al);}}}
  FILE*g=fopen((std::string(ord)+"/bogen.ppm").c_str(),"wb");fprintf(g,"P6 %d %d 255\n",WW,H);fwrite(B.data(),1,B.size(),g);fclose(g);}
// ---- gemeinsame Helfer ----
static inline V blick(V p){return rx(p,KAM);} // Weltpunkt -> Bildraum: x rechts, y oben im Bild, z zum Betrachter
static inline V sx(V p){p.x=fabsf(p.x);return p;}
static inline float fr(float x){return x-floorf(x);}
static inline float hsh(float a,float b=0,float c=0){return fr(sinf(a*127.1f+b*311.7f+c*74.7f)*43758.5453f);}
static inline float quader(V p,V h,float r){V q{fabsf(p.x)-h.x+r,fabsf(p.y)-h.y+r,fabsf(p.z)-h.z+r};return len({std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)})+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-r;}
static inline float kette(V p,std::initializer_list<std::pair<V,float>>L,float k=.4f){float d=1e9f;auto a=L.begin();for(auto b=a+1;b!=L.end();a++,b++)d=smin(d,kegel(p,a->first,b->first,a->second,b->second),k);return d;}
static inline float linie(float d,float w){return ss(w,w*.4f,fabsf(d));}
static inline Tr skal(Tr t,float s){t.d*=s;return t;}
