// Hoehlen: Feenbrunnen, Drachenaltar, Eiskristall
#include "haus.h"
#include "aus/kristall_maske.h"  // siehe kristall_maske.py
static float kast(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
static float mn(float a,float b,float k){float h=cl(.5f+.5f*(b-a)/k,0,1);return mixf(b,a,h)-k*h*(1-h);}
static float kap(V p,V a,V b,float r1,float r2){V ab=b-a;float t=cl(dot(p-a,ab)/dot(ab,ab),0,1);return len(p-a-ab*t)-mixf(r1,r2,t);}
// ---- Feenbrunnen: Becken in U-Form, gefluegelte Steinfigur. Farbreihe 5: 1 dunkel, 6 2 3 4 Stein, 5 Wasser
static Tr brunnen(V p){Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};
  // Beckenrand: abgerundetes Achteck, innen ausgehoehlt
  float oct=std::max(std::max(s.x-13.4f,fabsf(p.z-1.2f)-10.9f),(s.x+(p.z-1.2f))*.7071f-14.0f);float in=oct+2.9f;
  float ho=5.4f,rand=std::max(std::max(oct,p.y-ho),-std::max(in,3.2f-p.y));u(t,mn(rand,1e3f,.1f)-.35f,1);u(t,std::max(oct+.2f,p.y-1.3f)-.7f,1);
  u(t,std::max(oct+2.6f,fabsf(p.y-3.4f)-.3f),2);
  // Figur
  float k=kap(p,{0,3.f,-2.2f},{0,11.f,-3.6f},3.9f,2.5f);k=mn(k,ell(p-V{0,14.6f,-3.4f},{2.5f,2.9f,2.5f}),1.0f);                         // Gewand, Kopf
  float kap_=std::max(ell(p-V{0,14.4f,-4.2f},{3.5f,4.5f,3.3f}),-ell(p-V{0,13.4f,-1.6f},{2.1f,3.0f,2.6f}));k=std::min(k,kap_);         // Kapuze
  k=mn(k,kap(s,{2.6f,10.2f,-2.8f},{3.6f,6.8f,1.2f},1.3f,1.0f),.6f);k=mn(k,kap(s,{3.6f,6.8f,1.2f},{.6f,7.0f,3.2f},1.0f,.85f),.5f);u(t,k,3);
  u(t,ell(p-V{0,6.6f,3.4f},{2.8f,1.5f,2.2f}),4);                                                                                         // Schale in den Haenden
  // Fluegel aus drei Federlagen
  for(int i=0;i<3;i++){float a=i*.27f;V A{2.6f,10.6f-1.2f*i,-4.4f-.3f*i},B{12.6f-1.4f*i,17.0f-4.0f*i,-6.2f-.2f*i};V q=s-A,ab=B-A;float T=cl(dot(q,ab)/dot(ab,ab),0,1);V r=q-ab*T;r.z*=2.0f;float w=(1.35f+1.1f*sinf(T*2.6f+.2f));(void)a;u(t,(len(r)-w)*.62f,5);}
  return t;}
static Pkt brunnenf(int m,V p,V n,float l,float gl){float X=fabsf(p.x),r=rau(X*1.6f,p.z*1.6f+p.y,0,0,701)-.5f,f=fbm(X*.4f,p.z*.4f+p.y*.4f,0,0,702)-.5f;
  if(m==2){float w=sinf(hypotf(X,p.z-1.f)*1.7f);Pkt q=ton(5,.86f+.16f*l+.10f*f);auf(q,ton(8,.95f),.38f*ss(.86f,.99f,w+.3f*f)*ss(12.f,6.f,X));auf(q,ton(1,.9f),.45f*ss(4.8f,2.8f,hypotf(X,p.z-.5f)));return q;}
  Pkt q=ramp({1,6,2,3,4},.0f+.55f*l+.42f*l*l+.07f*r+.12f*f);if(m==1){float w=atan2f(X,p.z-1.2f)*2.55f;float fu=fabsf(w-roundf(w));auf(q,ton(1,.95f),.75f*ss(.055f,.02f,fu)*ss(6.5f,9.5f,hypotf(X,p.z-1.2f)));if(n.y>.7f&&p.y>4)auf(q,ton(4,1.08f),.35f);}
  if(m==5){float d=fabsf(sinf((X-p.y*.2f)*1.35f));auf(q,ton(2,.8f),.35f*ss(.35f,.05f,d));auf(q,ton(4,1.1f),.25f*ss(.5f,.9f,l));}
  if(m==4)auf(q,ton(5,1.05f),ss(.7f,.9f,n.y));if(m==3&&p.y>11.2f&&p.z>-3.0f){float o=hypotf(X/1.9f,(p.y-14.2f)/2.5f);auf(q,ton(1,.95f),.8f*ss(.16f,.05f,fabsf(o-1)));auf(q,ton(2,.9f),.35f*ss(1.f,.7f,o));V e{X-1.0f,p.y-14.0f,0};auf(q,ton(1,.9f),.8f*ss(.62f,.3f,hypotf(e.x,e.y*1.6f)));}auf(q,ton(4,1.15f),.35f*gl);return q;}
// ---- Drachenaltar (Farbreihe 4: 1 dunkel, 2 3 4 gruen, 6 5 rote Kugel). Boden z = Bildhoehe/.795
static Tr altar(V p){Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};const float Z=1/.795f;
  // zwei Drachenleiber seitlich
  float x=s.x-24,z=p.z;V q{fabsf(x),p.y,z};
  float zp=cl(roundf((z+20*Z)/(8*Z))*8*Z-20*Z,-20*Z,-4*Z);u(t,ell(V{q.x-4.3f,p.y-2.6f,z-zp},{3.3f,3.0f,4.1f}),1);
  float k=kast(p,{0,0,0},{0,0,0},0);(void)k;u(t,kast(V{x,p.y,z},{0,1.0f,-9*Z},{7.4f,1.2f,19*Z},.7f),4);u(t,kap(V{x,p.y*.8f,z},{0,2.8f,-25*Z},{0,3.0f,3*Z},2.0f,2.4f),2);
  float h=kast(V{x,p.y,z},{0,3.0f,17.8f*Z},{6.2f,3.2f,7.1f*Z},1.8f);h=mn(h,ell(V{x,p.y-6.f,z-12.2f*Z},{4.6f,3.8f,6.2f}),1.6f);h=mn(h,ell(V{q.x-2.6f,p.y-7.4f,z-14.5f*Z},{1.9f,1.5f,3.2f}),.7f);
  h=std::max(h,-kast(V{x,p.y,z},{0,1.9f,25.6f*Z},{4.2f,1.5f,3.4f},.8f));u(t,h,3);u(t,kap(q,{3.6f,6.8f,13.f*Z},{6.0f,7.4f,10.5f*Z},1.3f,.4f),2);u(t,ell(V{q.x-2.9f,p.y-7.6f,z-17.2f*Z},{1.0f,.9f,1.2f}),6);
  for(float a:{1.2f,3.4f})u(t,kap(V{fabsf(x),p.y,z},{a,3.2f,25.0f*Z},{a,1.4f,25.3f*Z},.55f,.15f),7);
  // Altartisch, Schale, Krallenhaende
  u(t,kast(p,{0,2.2f,-.5f*Z},{14.4f,2.4f,4.6f*Z},.9f),4);u(t,kast(p,{0,4.5f,-1.2f*Z},{12.0f,.8f,3.2f*Z},.5f),2);u(t,kast(s,{13.2f,4.5f,-4.5f*Z},{1.7f,4.2f,6*Z},.8f),4);
  float b=std::max(ell(p-V{0,8.6f,-10*Z},{7.6f,6.4f,7.8f}),p.y-9.6f);b=std::max(b,-ell(p-V{0,10.6f,-10*Z},{6.3f,4.2f,6.5f}));u(t,b-.2f,3);{float r=hypotf(p.x,p.z+10*Z)-7.1f;u(t,hypotf(r,p.y-9.6f)-.75f,2);}
  u(t,ell(p-V{0,10.2f,-10*Z},{5.3f,4.7f,5.3f}),5);
  u(t,kap(s,{7.2f,3.5f,-1*Z},{12.0f,9.0f,-7.5f*Z},2.5f,1.7f),3);for(int i=0;i<4;i++){float w=-.65f+.42f*i;V A{11.8f,9.2f,-8*Z},K{11.6f-1.1f*fabsf(w)*2,12.4f,-10.f*Z+7.4f*w},E{8.0f-.5f*fabsf(w),10.6f,-10*Z+5.2f*w};u(t,mn(kap(s,A,K,1.05f,.85f),kap(s,K,E,.85f,.3f),.3f),2);}
  return t;}
static Pkt altarf(int m,V p,V n,float l,float gl){float X=fabsf(p.x),r=rau(X*1.7f,p.z*1.7f+p.y,0,0,711)-.5f,f=fbm(X*.4f,p.z*.4f+p.y,0,0,712)-.5f;
  if(m==5){Pkt q=ramp({1,6,5},.18f+.66f*l+.05f*f);auf(q,ton(5,1.7f),.85f*ss(.35f,.9f,gl));return q;}if(m==6){Pkt q=ton(5,1.f);auf(q,ton(1),ss(.6f,.9f,1-l));return q;}if(m==7)return ramp({3,4},.5f+l,1.15f);
  Pkt q=ramp({1,2,3,4},(m==2?.10f:-.06f)+.80f*l*l+.12f*l+.07f*r+.10f*f);if(m==1){V c=p;(void)c;auf(q,ton(4,1.1f),.45f*gl);}auf(q,ton(4,1.2f),.35f*gl);return q;}
// Pflaster vor dem Altar: Erdquader mit dunklen Fugen (Farbreihe 4: 7 Erde, 1 Fuge), Periode 8
static Pkt pflast(float x,float y){float a=fmodf(x,8)-4,b=fmodf(y,8)-4;a=fabsf(a);float un=.5f*(rau(a*1.3f,b*1.3f,0,0,721)-.5f),d=-rund2(a,b,3.55f+un,3.45f+un,1.1f),f=fbm(a*.6f,b*.6f,0,0,722)-.5f;Pkt p=ton(1,.95f);if(d>-.1f){Pkt q=ton(7,1.02f+.4f*f+.22f*ss(1.f,.3f,d)*ss(.2f,-1.f,b/3)-.26f*ss(1.1f,.2f,d)*ss(-.2f,1.f,b/3));auf(p,q,ss(-.1f,.15f,d));}return p;}
static Pkt boden6x(){Pkt p=leer();p.g[7]=.004f;p.boden=.996f;return p;}
// ---- Eiskristall: Facetten als Vielecke, rechte Haelfte (dx,y), links gespiegelt. Farbreihe 5: 1 2 6 3 7 4 5 8
struct Fac{int n;float p[7][2];float hell;int art;float gx,gy;};
static const Fac FA[]={
 {5,{{0,0},{17.5f,0},{17.5f,14},{11.5f,20},{0,20}},.62f,0,.02f,-.018f},
 {4,{{17.5f,0},{25,1.5f},{29.5f,9},{17.5f,13}},.80f,1,-.02f,-.02f},
 {3,{{17.5f,13},{29.5f,9},{19,21}},.36f,1,.0f,-.02f},
 {4,{{25,1.5f},{34.5f,14},{31,17},{29.5f,9}},.55f,1,.02f,-.03f},
 {4,{{29.5f,9},{31,17},{22,27},{19,21}},.68f,1,-.03f,-.02f},
 {4,{{31,17},{34.5f,14},{40,25},{30,29}},.42f,1,.02f,-.02f},{4,{{22,27},{31,17},{30,29},{24,32}},.88f,1,-.02f,.0f},
 {4,{{30,29},{40,25},{40,34},{33,38}},.70f,1,.0f,-.03f},{4,{{24,32},{30,29},{33,38},{27,38}},.30f,1,.0f,-.02f},
 {5,{{0,20},{11.5f,20},{12.5f,31},{8.5f,37},{0,39.5f}},.50f,2,.0f,-.025f},
 {5,{{11.5f,20},{17.5f,14},{19,21},{22,27},{12.5f,31}},.26f,1,.02f,-.01f},{4,{{12.5f,31},{22,27},{24,32},{14,35}},.60f,1,.01f,-.03f},
 {4,{{14,35},{24,32},{27,38},{25,45}},.78f,1,-.02f,-.02f},{4,{{27,38},{34.5f,39},{37.5f,46},{29,49}},.60f,1,.02f,-.02f},{3,{{25,45},{27,38},{29,49}},.38f,1,0,0},
 {4,{{29,49},{37.5f,46},{31,58},{25,45}},.34f,1,.01f,-.01f},{4,{{8.5f,37},{12.5f,31},{14,35},{25,45}},.46f,1,.01f,-.02f},{4,{{8.5f,37},{25,45},{21,51},{9,46}},.72f,1,-.01f,-.02f},{4,{{9,46},{21,51},{19.5f,56},{10.5f,63.3f}},.40f,1,.0f,-.02f},{3,{{21,51},{25,45},{31,58}},.22f,1,0,0},
 {4,{{0,39.5f},{8.5f,37},{9,46},{0,47}},.34f,2,0,.02f},{4,{{0,47},{9,46},{10.5f,63.3f},{0,63.3f}},.56f,0,.0f,-.012f}};
static float deck(float x,float y){float s=0,g=0;int X=(int)floorf(x),Y=(int)floorf(y);for(int j=-3;j<=3;j++)for(int i=-3;i<=3;i++){int a=X+i,b=Y+j;float dx=a+.5f-x,dy=b+.5f-y,k=expf(-(dx*dx+dy*dy)/1.1f);g+=k;if(a>=0&&b>=0&&a<80&&b<64&&KM[b][a]=='#')s+=k;}return s/g;}
static Pkt kristall(float x,float y){float w=x-40,W=fabsf(w),D=deck(x,y);Pkt p=boden6x();float aussen=99;
  int best=-1;float bd=-9;for(int i=0;i<(int)(sizeof FA/sizeof*FA);i++){const Fac&F=FA[i];float d=99;for(int k=0;k<F.n;k++){const float*a=F.p[k],*b=F.p[(k+1)%F.n];if(a[0]<.1f&&b[0]<.1f)continue;float ex=b[0]-a[0],ey=b[1]-a[1],L=hypotf(ex,ey);d=std::min(d,(ex*(y-a[1])-ey*(W-a[0]))/L);}if(d>bd){bd=d;best=i;}}
  (void)aussen;(void)p;
  const Fac&F=FA[best];float cx=0,cy=0;for(int k=0;k<F.n;k++){cx+=F.p[k][0]/F.n;cy+=F.p[k][1]/F.n;}
  float n=fbm(W*.35f+best*3,y*.35f,0,0,731)-.5f,t=F.hell+3.f*(F.gx*(W-cx)+F.gy*(y-cy))*.35f+.16f*n;
  float sx=mixf(W,w,ss(8.f,6.f,W)),st=(sx-y)*.7071f+best*5.3f;float S=rau(st*.42f,best*7.f,0,0,732);t+=.26f*ss(.62f,.80f,S)-.14f*ss(.35f,.2f,S);  // Lichtbahnen im Eis
  Pkt q=ramp({1,6,2,3,3,4},t);auf(q,ton(7,1.05f),.22f+.12f*n);
  if(F.art!=1){float g=fmodf(st+40.f,9.f),e=std::min(fabsf(g-3.0f)-.55f,fabsf(g-4.7f)-.16f);auf(q,ton(5,1.05f),.85f*ss(.25f,-.1f,e)*ss(1.0f,2.4f,bd)*ss(.38f,.55f,rau((sx+y)*.12f,best*3.f,0,0,733)));}
  else{float g=fabsf(S-.70f);auf(q,ton(5,1.f),.45f*ss(.03f,.008f,g)*ss(.8f,2.f,bd));}
  auf(q,ton(1,.95f),.35f*ss(2.0f,.7f,bd)*ss(cy-1,cy+3,y));auf(q,ton(4,1.12f),.95f*ss(.52f,.22f,bd));auf(q,ton(5,1.1f),.7f*ss(.35f,.12f,bd)*ss(cy+1,cy-3,y));
  auf(q,ton(4,1.02f),.55f*ss(.93f,.84f,D));Pkt o=leer();o.g[7]=.62f;o.g[6]=.26f;auf(o,q,ss(.62f,.80f,D));o.boden=0;return o;}
// ---- Gischt am Fuss des Wasserspeiers (Farbreihe 7: 5 6 7 Wasser, 4 Glanz), Periode 8, drei Phasen
static float wrap8(float a){return remainderf(a,8);}
static Pkt schaum(float x,float y,int ph){float P=ph*2.0944f,A=x*.7854f,n=rau(x,y,8,0,741)-.5f;Pkt p=ramp({5,6},.75f+.18f*n+.2f*ss(4.f,8.f,y));
  float k=2.1f+.55f*sinf(A+P)+.3f*sinf(2*A-P),e=k-y;auf(p,ton(5,.95f),.6f*ss(-1.3f,-.2f,e)*ss(.4f,-.1f,e));auf(p,ton(7,.98f+.25f*n),ss(-.1f,.3f,e));
  for(int i=0;i<4;i++){float cx=fmodf(2*i+.7f+.6f*sinf(P+i*2.1f)+8,8),cy=1.1f+.8f*hsh(i,ph,743),r=.55f+.4f*hsh(i,ph,744),d=hypotf(wrap8(x-cx),y-cy);auf(p,ton(4,1.05f),.85f*ss(r,r-.35f,d));auf(p,ton(6,1.f),.45f*strich(d-r-.12f,.08f,.15f));}
  for(int i=0;i<2;i++){float q=y-(4.1f+2.f*i+.7f*ph/3.f)-.45f*cosf(A+i*3.1416f+P*.0f),br=ss(-.5f,.5f,cosf(A+i*3.1416f));auf(p,ton(7,1.f),(.75f-.35f*i)*br*strich(q,.20f,.25f));auf(p,ton(5,1.f),.45f*br*strich(q-.55f,.2f,.3f));}
  return p;}
// ---- Wasser im Maul des Speiers: fallende Straehnen, Periode 8 quer und laengs, drei Phasen, unten Gischt
static Pkt fall(float x,float y,int ph){float v=y-8.f*ph/3,A=x*.7854f,n=rau(x*2,v*.5f,16,4,751)-.5f,m=rau(x,v,8,8,752)-.5f;float t=.50f+.22f*sinf(2*A+.9f*sinf(A))+.42f*n+.16f*m-.30f*ss(2.6f,.3f,y);Pkt p=ramp({5,6,7},t);
  float k=5.6f+.4f*sinf(A+ph*2.0944f);auf(p,ton(7,1.f),.75f*ss(k-.6f,k+.5f,y));for(int i=0;i<3;i++){float cx=fmodf(2.7f*i+1.1f+.5f*sinf(ph*2.0944f+i*2)+8,8),r=.5f+.35f*hsh(i,ph,753);auf(p,ton(4,1.05f),.8f*ss(r,r-.35f,hypotf(wrap8(x-cx),y-6.4f)));}auf(p,ton(5,.9f),.8f*ss(7.3f,7.8f,y));return p;}
int main(int,char**a){
  Moebel F{brunnen,brunnenf,16,20.6f};F.kipp=.86f;Moebel A{altar,altarf,40-8,29.f};A.kipp=.92f;auto RA=rendere(A,8,7);auto MA=aus(RA);
  std::vector<Bild>B={{"h6_fee",4,4,aus(rendere(F,4,4))},{"h6_alt",8,7,[=](float x,float y){if(x>=16&&x<48&&y>=32)return pflast(x-16,y);Pkt p=MA(x,y);if(x>=16&&x<48)auf(p,ton(1,.95f),.9f*ss(31.4f,31.9f,y));if(p.boden>.001f){float b=p.boden;Pkt q=ton(1,.95f);float sch=1-b;p.boden=0;for(int i=0;i<16;i++)p.g[i]+=q.g[i]*b;(void)sch;}return p;}},{"h6_kri",10,8,kristall}};
  for(int ph=0;ph<3;ph++){static const char*N[3]={"h6_fl0","h6_fl1","h6_fl2"};B.push_back({N[ph],1,1,[ph](float x,float y){return fall(x,y,ph);}});}
  for(int ph=0;ph<3;ph++){static const char*N[3]={"h6_sch0","h6_sch1","h6_sch2"};B.push_back({N[ph],1,1,[ph](float x,float y){return schaum(x,y,ph);}});}
  schreibe(B,a[1]);}
