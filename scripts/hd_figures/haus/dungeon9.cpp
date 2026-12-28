// Dungeons der Kachelsaetze 9 und 12: Wurzeln und Schaedel in der Mauer, Edelsteinrosette, Schleimtropfen, Eingangsfiguren, Bodenbild, Gebeine, Sandboden, Rohrenden, Gitterrost
#include "dungeon9.h"
typedef std::vector<Strang> Bund;
// ================= Wurzeln (v quer 0..16, u ab Aussenkante 0..32) =================
static const Bund&wurzeln(){static const Bund B=[]{Bund b;auto zwei=[&](std::vector<V>K,float z,float dz){b.push_back(strang(K,z));b.push_back(strang(K,z+dz,true,8));};
    zwei({{3.4f,2.6f,2.1f},{2.9f,7.f,2.2f},{4.6f,11.8f,2.1f},{8.f,15.8f,1.95f},{11.6f,19.8f,1.9f},{13.1f,24.2f,1.8f},{12.6f,28.f,1.5f},{10.6f,30.4f,.8f}},1.6f,1.5f);
    zwei({{3.0f,6.5f,1.3f},{5.4f,3.8f,1.1f},{6.4f,1.7f,.8f}},1.4f,0);
    zwei({{3.8f,10.5f,1.3f},{1.7f,14.2f,1.15f},{1.5f,18.6f,1.0f},{3.4f,22.4f,.9f},{3.6f,24.5f,.5f}},.8f,0);
    zwei({{12.6f,22.f,1.2f},{14.6f,26.f,1.f},{14.7f,30.0f,.55f}},1.0f,0);
    zwei({{8.f,8.4f,.7f},{6.9f,11.2f,.8f},{8.f,14.6f,.8f}},.2f,0);
    return b;}();return B;}
static Hm wurzelh(float v,float u){Hm h{TIEF,0};for(const auto&S:wurzeln()){Tref T=treffer(S,v,u);if(fabsf(T.q)>=1)continue;
    float w=T.q+.28f*sinf(T.s*.55f)+.35f*(rau(T.s*.45f,3,0,0,601)-.5f),z=S.z+rund(T,1.05f);z+=.16f*T.r*cosf(w*6.6f)*(1-T.q*T.q)+.22f*(rau(T.s*1.1f,T.q*2+9,0,0,603)-.5f);ob(h,z,1);}
  return h;}
static Pkt wand9(float u,float v,float t){Pkt p=mauer2(u,v);if(u>=24){float r=p.g[15],h=p.g[14];p.g[15]=p.g[14]=0;p=um15(p);p.g[7]+=r;p.g[6]+=h*.95f;}else p=um15(p);hell(p,t);return p;}
static Pkt wurzel(float v,float u,bool seite){auto f=[&](float a,float b){return seite?wurzelh(b,a):wurzelh(a,b);};Li l=seite?relief(f,u,v,-.62f,0):relief(f,v,u);float X=fabsf(v-8);
  if(l.h<=TIEF){float e=std::min(std::min(v,16-v)*.5f+.35f,1.f),k=ss(.4f,3.5f,u);Pkt p=wand9(u,v,mixf(1.f,.50f,k*e)+.2f*ss(27.f,32.f,u));float n=9;for(const auto&S:wurzeln()){Tref T=treffer(S,v,u-.8f);n=std::min(n,fabsf(T.q));}auf(p,ton(1,.9f),.55f*ss(1.1f,.7f,n));kante(p,l);return p;}
  float n=korn(X*1.4f,u*.8f,605);Pkt p=ramp({1,2,6,6,4},.0f+.92f*l.t+.26f*n);auf(p,ton(5,1.f),.50f*ss(.86f,1.05f,l.t+.3f*n));kante(p,l,.92f);return p;}
// ================= Schaedel mit Rippen =================
static const Bund&rippen(){static const Bund B{strang({{6.5f,4.6f,.9f},{10.2f,2.7f,1.15f},{13.4f,4.2f,1.f},{14.6f,7.6f,.35f}},1.0f),strang({{6.f,9.6f,.9f},{10.4f,7.7f,1.2f},{13.6f,9.6f,1.0f},{14.7f,13.2f,.35f}},1.2f),strang({{5.f,14.6f,.9f},{9.8f,12.9f,1.2f},{12.9f,14.8f,1.f},{13.6f,18.6f,.35f}},1.4f),strang({{4.f,19.2f,.8f},{8.6f,18.1f,1.05f},{11.f,19.6f,.8f},{11.4f,22.4f,.3f}},1.0f)};return B;}
static Hm schaedelh(float v,float y){float x=fabsf(v-16);Hm h{TIEF,0};for(const auto&S:rippen()){Tref T=treffer(S,x,y);if(fabsf(T.q)<1)ob(h,S.z+rund(T,1.1f),1);}
  { float w=fabsf(remainderf(y-20.2f,2.7f));if(y>17&&y<23.6f)ob(h,woelb(rund2(x,remainderf(y-20.2f,2.7f),1.9f,1.05f,.6f),.8f,1.3f,.6f),1);(void)w;}  // Wirbel
  float c=kugel(x,y-7.6f,6.6f,6.3f,5.2f,1.6f);ob(h,c,1);wb(h,woelb(rund2(x,y-12.6f,3.7f,2.6f,1.2f),1.8f,2.6f,2.6f),1.2f);wb(h,woelb(kap(x,y,4.8f,9.8f,3.4f,12.2f,1.5f,1.2f),1.4f,1.6f,3.6f),1.f);
  float br=woelb(kap(x,y,.9f,7.5f,4.6f,6.7f,.75f,.95f),.9f,.9f,5.4f);if(br>TIEF)wb(h,br,1.f);
  float au=elli(x-2.75f,y-9.3f,1.95f,1.75f);if(au<0){h.h=std::min(h.h,1.0f);h.m=3;}
  float na=std::max(fabsf(x)-(.25f+.55f*(y-11.2f)),std::max(11.0f-y,y-12.9f));if(na<0&&y<13){h.h=2.0f;h.m=3;}
  if(y>13.6f&&y<15.5f&&x<3.5f&&h.m==1){float r=remainderf(x,1.25f);h.h-=.75f*ss(.26f,.06f,fabsf(fabsf(r)-.625f));}
  static const Strang K=strang({{-4.7f,13.4f,1.0f},{-4.0f,16.4f,1.25f},{-1.6f,18.0f,1.35f},{1.6f,18.0f,1.35f},{4.0f,16.4f,1.25f},{4.7f,13.4f,1.f}},1.5f);Tref T=treffer(K,x,y);if(fabsf(T.q)<1){float z=K.z+rund(T,1.2f);if(z>h.h||h.m==0)h={z,1};}
  if(y>15.7f&&y<17.4f&&x<2.9f){float r=remainderf(x,1.2f),z=woelb(rund2(r,y-16.5f,.5f,.8f,.3f),.4f,.6f,2.6f);if(z>h.h)h={z,2};}
  return h;}
static Pkt schaedel(float v,float y){float X=fabsf(v-16);Li l=relief(schaedelh,v,y);
  if(l.h<=TIEF){float k=ss(16.f,13.f,X)*ss(.6f,3.f,y);Pkt p=wand9(y,v,mixf(1.f,.42f,k));
    if(y>8){float b=9;static const float T[][3]={{3.2f,22.6f,.8f},{6.4f,21.2f,.6f},{9.2f,23.4f,.75f},{13.2f,20.6f,.6f}};for(auto&t:T)b=std::min(b,kap(X,y,t[0],15.f,t[0],t[1]-.6f,.32f,t[2]));auf(p,ton(7,1.25f),.85f*ss(.12f,-.12f,b));auf(p,ton(7,1.9f),.5f*ss(.25f,.05f,fabsf(b+.42f))*(b<0));}
    kante(p,l);return p;}
  float n=korn(X,y,611);if(l.m==3){Pkt p=ton(1,.75f);auf(p,ton(2,1.f),.5f*ss(9.3f,11.f,y)*(y<11.2f));kante(p,l,.6f);return p;}
  Pkt p=ramp({1,2,3,4,5},.10f+.94f*l.t+.13f*n);if(l.m==1&&X<6.5f&&y<16){float ri=fabsf(X*.0f+(v-18.6f)+.5f*sinf(y*2.1f)-.25f*(y-2));(void)ri;}
  auf(p,ton(5,1.22f),.45f*l.gl);kante(p,l,.9f);return p;}
// ================= Rosette mit Edelstein: q quer zur Achse, u ab Aussenkante =================
static Hm rosetteh(float q,float u,float U){float x=fabsf(q),y=u-U,r=hypotf(x,y*.99f);Hm h{TIEF,0};const float R=11.35f;if(r>R)return h;
  ob(h,woelb(r-R,1.6f,1.2f,.6f),1);if(r<R-1.7f)h.h=.5f;                                             // Reif und Kehle
  float w=atan2f(x,-y),W=.7854f,k=floorf(w/W+.5f)*W,a=w-k,L=r*cosf(a),Q=fabsf(r*sinf(a));             // acht Blaetter
  float d=std::max(L-(R-2.1f),std::max(5.9f-L,(Q-L*.4142f)*.924f+.42f));if(d<0)ob(h,woelb(d,1.15f,1.5f,1.0f)+.9f*(1-Q/(L*.45f))+.10f*(L-6),1);
  float g=elli(x,y,5.3f,4.7f);if(g<0){h={1.6f+woelb(g,.8f,.9f),1};}float s=elli(x,y,4.15f,3.55f);if(s<0)h={1.7f+2.3f*sqrtf(std::max(0.f,1-(1+s/3.55f)*(1+s/3.55f))),2};
  return h;}
static Pkt rosette(float v,float u,bool seite){float U=12.2f;auto f=[&](float a,float b){return seite?rosetteh(b-16,a,U):rosetteh(a-16,b,U);};Li l=seite?relief(f,u,v,-.62f,0):relief(f,v,u);float X=fabsf(v-16);
  bool vier=u>=8;auto fertig=[&](Pkt p){if(vier){p.g[4]+=p.g[5]*1.38f;p.g[5]=0;}return p;}; // Reihe 4 kennt kein helles 5
  if(l.h<=TIEF){Pkt p=fertig(um15(seite?mauer2(u,v):mauer(u,v)));float r=hypotf(X,u-U);auf(p,ton(1,.9f),.6f*ss(3.2f,.2f,r-11.35f)*ss(.8f,3.f,u));kante(p,l);return p;}
  float n=korn(X,u,621);if(l.m==2){float a=v-16,b=u-U;float r=hypotf(X/4.15f,(u-U)/3.55f);Pkt p=ramp({5,6,7},.10f+.62f*l.t+.42f*ss(.2f,.95f,r)*ss(-1.f,2.6f,b));auf(p,ton(8,1.f),.92f*ss(.95f,.6f,hypotf(a*.62f+(seite?0:.0f),(b+1.75f)*1.5f)));auf(p,ton(1,.9f),.9f*ss(.88f,.98f,r));kante(p,l,.8f);return p;}
  Pkt p=stein({1,2,3,4,5},l,n,1.02f);if(!vier)auf(p,ton(5,1.f),.35f*l.gl);else auf(p,ton(4,1.35f),.35f*l.gl);p=fertig(p);kante(p,l,.9f);return p;}
// ================= Zaeher Schleim laeuft ueber die Mauer (Reihe 2: 6, 7 blaugruen, 5 Glanz), Periode 16 =================
static Hm tropfenh(float v,float y){Hm h{TIEF,0};static const Bund B{strang({{12.4f,.4f,3.0f},{12.6f,4.6f,2.3f},{12.0f,8.2f,1.45f},{12.1f,11.8f,1.9f},{12.2f,13.0f,1.7f}},.6f),strang({{4.0f,.6f,2.5f},{4.6f,4.4f,1.2f},{4.3f,8.6f,1.35f},{4.1f,13.f,2.7f},{4.1f,17.4f,3.3f}},.6f),strang({{8.6f,-.4f,1.5f},{8.4f,2.4f,1.1f},{8.5f,4.6f,1.2f}},.3f),strang({{12.4f,18.4f,.5f},{12.3f,20.6f,1.75f}},.5f)};
  for(const auto&S:B)for(int k=-1;k<=1;k++){Tref T=treffer(S,v+16*k,y);if(fabsf(T.q)<1)wb(h,S.z+rund(T,.95f),.8f);}
  float o=1.5f+.45f*cosf((v-4)*.7854f*.5f*2)-y;(void)o;return h;}
static Pkt tropfen(float v,float y){Li l=relief(tropfenh,v,y);if(l.h<=TIEF){Pkt p=um15(mauer2(y,v));hell(p,.90f);float n=0;for(float d:{.6f,1.2f,1.9f})n+=tropfenh(v,y-d).h>TIEF;auf(p,ton(1,.9f),.17f*n);kante(p,l);return p;}
  Pkt p=ramp({1,2,7,6,6},.06f+.98f*l.t);auf(p,ton(6,1.22f),.55f*ss(.7f,1.0f,l.t)*ss(9.f,17.f,y));
  auto gl=[&](float cx,float cy,float a,float b){float w=hypotf((v-cx)/a,(y-cy)/b);auf(p,ton(5,1.15f),.92f*ss(1.f,.55f,w));};gl(3.1f,14.8f,.75f,1.7f);gl(3.4f,12.2f,.3f,.7f);gl(11.4f,10.6f,.42f,.95f);gl(11.9f,19.9f,.42f,.7f);gl(11.0f,3.2f,.55f,1.3f);gl(3.4f,2.6f,.4f,.9f);
  auf(p,ton(6,1.25f),.45f*ss(.5f,.1f,fabsf(hypotf(v-4.1f,y-17.2f)-2.5f))*ss(17.8f,19.4f,y)*(v<8));kante(p,l,.95f);return p;}
// ================= Eingang: steinerner Wurm (Saetze 9), 24x32, Mauer unten (u = 32-y) =================
static Hm wurmh(float x,float y){Hm h{TIEF,0};static const Strang A=strang({{4.9f,34.f,3.4f},{4.3f,25.f,3.4f},{4.7f,16.f,3.4f},{7.6f,9.6f,3.35f},{12.6f,7.4f,3.3f},{17.4f,9.6f,3.2f},{20.2f,16.f,3.0f},{20.8f,25.f,2.9f},{20.6f,34.f,2.8f}},1.8f),I=strang({{9.3f,34.f,1.7f},{9.0f,24.f,1.8f},{9.8f,17.f,1.9f},{12.7f,14.4f,1.9f},{15.6f,17.f,1.9f},{16.5f,24.f,1.8f},{16.3f,34.f,1.7f}},.4f);
  for(const Strang*S:{&A,&I}){Tref T=treffer(*S,x,y);if(fabsf(T.q)>=1)continue;float P=S==&A?3.35f:2.5f,s=fmodf(T.s+.45f*P*fabsf(T.q)*fabsf(T.q),P)/P;ob(h,S->z+rund(T,1.0f)*(.80f+.20f*sqrtf(std::max(0.f,1-powf(2*s-1,4)))) -.75f*ss(.12f,.0f,std::min(s,1-s)),1);}
  float k=kugel(x-12.7f,y-26.2f,4.1f,6.2f,3.0f,1.2f);if(k>TIEF)ob(h,k,1);
  float a=elli(x-12.7f,y-26.0f,2.75f,2.35f);if(a<.7f&&k>TIEF){h={std::max(k,3.6f)+woelb(fabsf(a-.3f)-.42f,.42f,.6f),1};if(a<0)h={2.7f+1.7f*sqrtf(std::max(0.f,1-(1+a/2.35f)*(1+a/2.35f))),2};}
  float b=rund2(x-11.7f,y-2.2f,11.2f,1.55f,.5f);if(b<0)ob(h,3.6f+woelb(b,.7f,.8f),3);return h;}
static Pkt saum9(Pkt p,float y,float o){if(y>o-.3f){Pkt q=ramp({3,4,5},.95f);auf(p,ton(1,.9f),ss(o-.3f,o-.1f,y));auf(p,q,ss(o,o+.2f,y));}return p;}
static Pkt wurm(float x,float y){Li l=relief(wurmh,x,y);Pkt p;if(l.h<=TIEF){p=y<8?ton(1,.9f):um15(mauer2(32-y,x+8));if(x>2)hell(p,.45f);if(x>21)p=ton(1,.9f);auf(p,ton(1,.9f),.6f*ss(.2f,2.f,x));kante(p,l);return y>30.6f?saum9(p,y,30.75f):p;}
  float n=korn(x,y,631);if(l.m==2){float r=hypotf((x-12.7f)/2.75f,(y-26.f)/2.35f);p=ramp({7,4,5},.05f+.55f*l.t+.3f*ss(.5f,1.f,r)*ss(25.f,28.f,y));auf(p,ton(1,.85f),.95f*ss(1.15f,.92f,hypotf((x-12.7f)*1.5f,(y-26.f)*.85f)));auf(p,ton(8,1.f),.95f*ss(.6f,.38f,hypotf(x-11.9f,y-25.1f)));auf(p,ton(1,.9f),.85f*ss(.85f,1.f,r));}
  else{p=stein({1,2,3,4,5},l,n,l.m==3?.9f:1.0f);auf(p,ton(5,1.1f),.28f*l.gl);}
  kante(p,l,.92f);return y>30.6f?saum9(p,y,30.75f):p;}
// ================= Eingang: Kroetenkopf (Satz 12), 24x32 =================
static Hm kroeteh(float x,float y){Hm h{TIEF,0};static const Bund B{strang({{1.8f,10.5f,1.8f},{3.6f,6.4f,2.3f},{8.2f,4.6f,2.6f},{12.4f,7.4f,2.2f},{12.6f,12.f,1.6f}},3.0f),strang({{15.2f,6.9f,1.4f},{18.0f,3.9f,2.2f},{21.2f,5.9f,2.3f},{20.9f,9.2f,1.5f}},2.6f),strang({{12.f,11.4f,1.9f},{15.4f,11.9f,2.4f},{18.2f,15.2f,2.6f},{17.f,20.0f,2.2f},{15.0f,22.4f,1.4f}},2.6f),strang({{20.8f,13.4f,1.3f},{21.7f,17.5f,1.9f},{21.0f,23.2f,2.3f},{19.6f,27.4f,2.1f}},2.4f),strang({{2.0f,22.4f,1.6f},{6.8f,24.3f,2.4f},{11.8f,23.6f,2.4f},{15.6f,26.4f,2.1f}},2.2f)};
  float g=woelb(rund2(x-11.6f,y-15.4f,11.2f,13.2f,6.f),4.f,2.2f,0);if(g>TIEF)ob(h,g,1);for(const auto&S:B){Tref T=treffer(S,x,y);if(fabsf(T.q)<1)wb(h,S.z-1+rund(T,1.05f),.7f);}
  float e=elli(x-6.4f,y-15.2f,4.2f,5.3f);if(e<1.25f){if(e>0){h.h=std::max(h.h,3.0f)+woelb(fabsf(e-.6f)-.62f,.6f,.9f);h.m=1;}else h={2.5f+3.0f*sqrtf(std::max(0.f,1-(1+e/4.2f)*(1+e/4.2f))),2};}
  if(h.m==1&&h.h>TIEF)for(auto w:{V{8.4f,3.9f,.8f},V{5.f,5.4f,.6f},V{11.4f,5.8f,.65f},V{16.6f,13.1f,.8f},V{17.9f,16.6f,.65f},V{17.2f,19.2f,.55f},V{21.4f,18.4f,.75f},V{20.8f,22.4f,.9f},V{20.2f,25.8f,.6f},V{5.4f,24.0f,.75f},V{9.f,24.7f,.9f},V{12.6f,24.2f,.6f},V{20.3f,7.6f,.6f}}){float d=hypotf(x-w.x,y-w.y)/w.z;if(d<1)h.h+=.75f*w.z*sqrtf(1-d*d);}
  float nl=elli(x-18.7f,y-5.f,1.1f,.75f);if(nl<0&&h.m==1){h.h=1.f;h.m=3;}
  return h;}
static float kbogen(float x){return 30.75f-2.9f*ss(.6f,7.f,x)*ss(18.4f,12.f,x);}
static Pkt kroete(float x,float y){float o=kbogen(x);Li l=relief(kroeteh,x,y);Pkt p;if(y>o+1.3f){p=ton(4,1.f);auf(p,ton(5,1.f),ss(o+1.6f,o+1.3f,y));return p;}
  if(l.h<=TIEF){p=y<8?ton(1,.9f):um15(mauer2(32-y,x+8));if(x>3)p=ton(1,.9f);auf(p,ton(1,.9f),.5f*ss(.0f,1.5f,x));kante(p,l);return saum9(p,y,o);}
  float n=korn(x,y,641);if(l.m==2){float a=x-6.4f,b=y-15.2f,r=hypotf(a/4.2f,b/5.3f);p=ramp({7,6},.1f+.9f*l.t);auf(p,ton(6,1.3f),.6f*ss(.45f,.95f,r)*ss(-1.f,3.5f,b));auf(p,ton(1,.85f),.96f*ss(1.0f,.86f,hypotf(a/1.25f,b/3.5f)));auf(p,ton(8,1.f),.95f*ss(1.05f,.75f,hypotf(a+1.3f,(b+2.3f)*.8f)));auf(p,ton(5,1.f),.6f*ss(.55f,.3f,hypotf(a-1.5f,b-2.4f)));auf(p,ton(1,.9f),.85f*ss(.88f,.99f,r));}
  else if(l.m==3)p=ton(1,.8f);
  else{p=stein({1,2,3,3,4,5},l,n,.98f);float w=rau(x*.8f,y*.8f,0,0,643);auf(p,ton(2,1.f),.35f*ss(.68f,.80f,w));auf(p,ton(5,1.1f),.45f*l.gl);}
  kante(p,l,.92f);return saum9(p,y,o);}
// ================= Daemonengesicht als Einlage im Boden, 32x16 (Reihe 5) =================
static float gesicht(float X,float y){float x=X,b=y-8.f;float d=9;d=std::min(d,fabsf(elli(x,b-.1f,8.3f,6.9f))-.62f);
  d=std::min(d,std::max(fabsf(x)-5.7f,std::max(-3.7f-b+.0f,b-(-1.9f)-1.5f*fabsf(remainderf(x-1.5f,3.0f))*1.0f+.9f)));            // Zackenkrone
  float ex=x-3.5f,ey=b-.7f;d=std::min(d,std::max(elli(ex*.94f-ey*.34f,ex*.34f+ey*.94f,2.0f,.95f),-(ey+.62f-.36f*(-ex))));                // Augen
  d=std::min(d,fabsf(elli(x,b-3.1f,1.85f,1.5f))-.48f);d=std::min(d,kap(x,b,2.6f,4.5f,4.9f,3.4f,.5f,.25f));
  auto kl=[&](float cx,float cy,float s){return std::max(hypotf(x-cx,(b-cy)*1.f)-2.0f,1.75f-hypotf(x-cx+1.1f,b-cy-s*.95f));};
  d=std::min(d,kl(12.3f,-4.7f,1));d=std::min(d,kl(12.3f,4.7f,-1));d=std::min(d,kap(x,b,10.0f,-1.5f,13.2f,-1.0f,.62f,.25f));d=std::min(d,kap(x,b,10.0f,1.5f,13.2f,1.0f,.62f,.25f));return d;}
static Pkt bodenbild(float x,float y){Pkt p=polster(fmodf(x,16),fmodf(y+8,16));float X=fabsf(x-16),d=gesicht(X,y),dl=gesicht(X,y-.5f),n=fbm(X*.7f,y*.7f,0,0,651)-.5f,g=rau(X*3,y*3,0,0,652)-.5f;
  float fu=std::min(fabsf(remainderf(X,16)),fabsf(remainderf(y-8,16)));auf(p,ton(9,1.f),.7f*ss(.42f,.05f,fabsf(d)));auf(p,ton(9,.9f),.35f*ss(.4f,-.1f,dl)*(d>0));
  Pkt q=ramp({12,13,14},.86f+.30f*n+.16f*g+.2f*ss(-.1f,-.45f,d)*(gesicht(X,y-.4f)>-.1f));auf(q,ton(10,1.f),.5f*ss(.4f,.15f,fu));auf(p,q,ss(.02f,-.16f,d));return p;}
// ================= Gebeine auf dem Boden, je 8x8 (Reihe 6: 9 Kontur, e, f) =================
static Hm gebeinh(int art,float x,float y){Hm h{TIEF,0};auto S=[&](const Strang&s,float k=1.f){Tref T=treffer(s,x,y);if(fabsf(T.q)<1)ob(h,s.z+rund(T,k),1);};
  if(art==0){static const Strang W=strang({{.7f,4.7f,.75f},{2.6f,2.4f,.8f},{5.0f,1.1f,.75f}},.8f);static const Bund R{strang({{1.2f,4.4f,.42f},{2.6f,4.7f,.5f},{3.0f,6.9f,.2f}},.6f),strang({{2.2f,3.0f,.42f},{4.0f,3.7f,.5f},{4.5f,6.7f,.2f}},.7f),strang({{3.4f,2.f,.42f},{5.3f,2.8f,.5f},{6.0f,6.0f,.2f}},.7f),strang({{4.7f,1.3f,.42f},{6.5f,2.0f,.5f},{7.4f,4.8f,.2f}},.6f)};for(auto&r:R)S(r);S(W);if(h.h>1.2f&&kap(x,y,.7f,4.7f,5,1.1f,1.2f,1.2f)<0)h.h-=.3f*ss(.3f,.05f,fabsf(remainderf(x+y*.3f,1.1f)));}
  if(art==1){static const Strang K=strang({{1.3f,1.7f,.75f},{.95f,3.2f,.6f},{2.3f,5.3f,.8f},{4.6f,5.6f,.8f},{6.4f,3.9f,.65f},{6.7f,2.0f,.7f}},.5f);S(K);for(float q:{1.9f,2.9f,3.9f,4.9f,5.7f}){float Y=4.6f-.12f*(q-3.4f)*(q-3.4f)*1.0f;float z=woelb(rund2(x-q,y-Y+.3f,.33f,.62f,.2f),.3f,.4f,1.f);if(z>h.h)h={z,2};}}
  if(art==2){float X=x-4.f;ob(h,kugel(X,y-3.0f,3.3f,2.75f,2.8f,.6f),1);wb(h,woelb(rund2(X-.1f,y-5.4f,1.9f,1.5f,.6f),1.f,1.6f,1.0f),.8f);float A=fabsf(X);if(elli(A-1.35f,y-3.8f,.88f,.82f)<0)h={.3f,3};if(fabsf(X)<.42f&&y>4.6f&&y<5.4f)h={.6f,3};if(y>5.8f&&h.m==1)h.h-=.6f*ss(.2f,.06f,fabsf(remainderf(X+.4f,.8f)));}
  if(art==3){static const Strang K=strang({{1.9f,1.9f,.62f},{4.f,4.f,.55f},{6.1f,6.1f,.62f}},.4f);S(K,1.1f);for(auto k:{P2{1.05f,2.3f},P2{2.3f,1.05f},P2{5.7f,6.95f},P2{6.95f,5.7f}})ob(h,kugel(x-k.x,y-k.y,.95f,.95f,1.0f,.5f),1);}
  return h;}
static Pkt gebein(int art,float x,float y){auto f=[&](float a,float b){return gebeinh(art,a,b);};Li l=relief(f,x,y);if(l.h<=TIEF){Pkt p=frei();float s=0;for(float d:{.35f,.75f,1.15f})s+=f(x,y-d).h>TIEF?.17f:0;float r=99;for(int i=0;i<8;i++)for(float q:{.35f,.8f})if(f(x+q*cosf(i*.785f),y+q*sinf(i*.785f)).h>TIEF)r=std::min(r,q);if(r<1)s+=.16f;schattig(p,9,s*ss(0,.5f,std::min(std::min(x,8-x),std::min(y,8-y))));
    float k=0;for(int i=0;i<12;i++)if(f(x+.2f*cosf(i*.5236f),y+.2f*sinf(i*.5236f)).h>TIEF)k+=1/7.f;auf(p,ton(9,.9f),.9f*cl(k,0,1));return p;}
  if(l.m==3)return ton(9,.7f);Pkt p=ramp({9,14,15},.16f+.92f*l.t+.12f*korn(x*1.5f,y*1.5f,661));auf(p,ton(15,1.08f),.4f*l.gl);kante(p,l,.75f,9);return p;}
// ================= Sandboden: Steinplatten mit hellem Sand in den Fugen, 16x16 periodisch (Reihe 6) =================
static Pkt sandplatten(float x,float y){static const float K[][2]={{3.2f,3.f},{10.6f,1.8f},{14.6f,7.4f},{7.6f,8.0f},{2.2f,11.4f},{11.4f,13.0f}};
  float wx=1.7f*(rau(x/2,y/2,8,8,671)-.5f),wy=1.7f*(rau(x/2,y/2,8,8,672)-.5f),d1=99,d2=99,ax=0,ay=0,bx=0,by=0;int id=0;for(int i=0;i<6;i++)for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){float a=x+wx-K[i][0]-16*j,b=y+wy-K[i][1]-16*k,d=hypotf(a,b);if(d<d1){d2=d1;bx=ax;by=ay;d1=d;id=i;ax=a;ay=b;}else if(d<d2){d2=d;bx=a;by=b;}}
  float L=hypotf(ax-bx,ay-by),k=(d2*d2-d1*d1)/(2*L),ny=(by-ay)/L,f=fbm(x*.5f,y*.5f,8,8,673)-.5f,g=rau(x*3,y*3,48,48,674)-.5f,m=rau(x*.75f,y*.75f,12,12,675);
  Pkt p=ramp({10,11,12},.50f+.20f*(hsh(id,2,676)-.5f)+.34f*f+.09f*g+.30f*ss(1.7f,.9f,k)*ny);auf(p,ton(10,1.02f),.55f*ss(.66f,.80f,m)*ss(1.2f,2.f,k));
  float b=.72f+.35f*(rau(x,y,16,16,677)-.5f);Pkt s=ton(12,1.f+.10f*g+.12f*f);auf(p,ton(10,.88f),.75f*ss(b+.45f,b+.05f,k));auf(p,s,ss(b+.05f,b-.22f,k));auf(p,ton(12,1.12f),.5f*strich(k-.12f,.12f,.2f)*ss(-.2f,.4f,-ny+.3f));return p;}
// ================= Rohrende (Reihe 5), Rohr wie in hoehle6c.cpp: w quer -8..8, s laengs =================
static float wrap(float a,float P){a=fmodf(a+P*8.5f,P);return a-P/2;}
static Pkt rohr(float w,float s){w=fabsf(w);if(w>8)w=8;float a=fabsf(wrap(s-4,8)),r=6.35f+.35f*ss(1.05f,.75f,a),q=w/r;Pkt p=ton(1,.95f);if(q>=1)return p;
  float z=sqrtf(1-q*q),n=.10f*(fbm(w*.6f,s*.75f,0,6,501)-.5f)+.05f*(rau(w*3,s*3,0,24,502)-.5f);float t=.10f+.88f*powf(z,1.5f)+n;t-=.13f*strich(a-1.15f,.10f,.25f)+0;t+=.10f*ss(.9f,.5f,a);t-=.16f*ss(.80f,.88f,rau(w*1.3f,s*1.25f,0,10,503));
  p=ramp({2,3,4,5},t,1.f+.08f*ss(.9f,1.f,t));auf(p,ton(1,.95f),.8f*ss(.16f,.03f,fabsf(a-1.05f)));auf(p,ton(5,1.12f),.35f*ss(1.5f,.4f,w));auf(p,ton(1,.95f),ss(.93f,1.f,q));return p;}
static Pkt rohrende(float w,float s){float k=cl((s-1.6f)/5.0f,0,1),q=sqrtf(std::max(0.f,1-k*k)),W=fabsf(w);if(s<=1.6f)return rohr(w,s);if(W>6.35f*q)return ton(1,.95f); // Halbkugel als Kappe
  float r2=(W*W)/(6.35f*6.35f)+k*k,z=sqrtf(std::max(0.f,1-r2)),n=.10f*(fbm(W*.6f,s*.75f,0,6,501)-.5f)+.05f*(rau(W*3,s*3,0,24,502)-.5f);Pkt p=ramp({2,3,4,5},.10f+.88f*powf(z,1.5f)+n);auf(p,ton(1,.95f),.8f*ss(.45f,.1f,s-1.6f)*0);auf(p,ton(5,1.12f),.35f*ss(1.5f,.4f,W)*(1-k));auf(p,ton(1,.95f),ss(.90f,1.f,sqrtf(r2)));return p;}
// ================= Gitterrost ueber dem Abgrund: gekreuzte Staebe (Reihe 7: d, f), Rest schwarz =================
static Pkt rost(float x,float y){Pkt p=ton(1,0);auto stab=[&](float a,float l,bool oben){float r=.98f;float q=a/r;if(fabsf(q)>1.25f)return;float z=sqrtf(std::max(0.f,1-q*q));Pkt g=ramp({15,13},.15f+.75f*z-.45f*q);hell(g,.62f+.62f*z-.22f*q+.10f*cosf(l*6.2832f/2.828f));if(!oben)hell(g,1.f-.6f*ss(2.0f,1.0f,fabsf(remainderf(l,5.657f))));auf(p,g,ss(1.12f,.9f,fabsf(q)));};
  float c=.35f,b=remainderf(x+y-7.5f-c+.0f,8)*.7071f,a=remainderf(x-y+c-.0f,8)*.7071f;stab(b,(x-y)*.7071f+2.83f*0,false);stab(-a,(x+y-7.5f)*.7071f,true);return p;}
int main(int,char**arg){
  std::vector<Bild>B={{"d9_wq",2,4,[](float x,float y){return wurzel(x,y,false);}},{"d9_wl",4,2,[](float x,float y){return wurzel(y,x,true);}},{"d9_schaedel",4,3,schaedel},
   {"d9_roq",4,3,[](float x,float y){return rosette(x,y,false);}},{"d9_rol",3,4,[](float x,float y){return rosette(y,x,true);}},{"d9_tropfen",2,3,tropfen},{"d9_wurm",3,4,wurm},{"d9_kroete",3,4,kroete},
   {"d9_bild",4,2,bodenbild},{"d9_sand",2,2,sandplatten},{"d9_rohrv",2,1,[](float x,float y){return rohrende(x-8,y);}},{"d9_rohrh",1,2,[](float x,float y){return rohrende(y-8,x);}},{"d9_rost",1,1,rost}};
  for(int i=0;i<4;i++)B.push_back({"d9_bein"+std::to_string(i),1,1,[i](float x,float y){return gebein(i,x,y);}});
  schreibe(B,arg[1]);}
