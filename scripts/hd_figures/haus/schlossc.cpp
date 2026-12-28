// Paket schloss, Teil 3: Reliefs und Plastiken. Eberfratze und Triforce-Reliefs (Raum 0), Goldaltar (30), Steinsockel (4a), Torwaechter (e, 4a, db)
#define main di_main
#include "dinge.cpp"        // relief, woelb, kap, wb, ob, kugel, elli, korn
#undef main
#include <map>
#include <array>
static float zug(float x,float y,const float K[][3],int n){float m=99;for(int i=0;i+1<n;i++)m=std::min(m,kap(x,y,K[i][0],K[i][1],K[i+1][0],K[i+1][1],K[i][2],K[i+1][2]));return m;}
// Schlauch entlang eines Zuges: Hoehe = Rundung je Glied, o = Sockelhoehe
static float rohrh(float x,float y,const float K[][3],int n,float o,float H=1.f){float m=TIEF;for(int i=0;i+1<n;i++){float dx=K[i+1][0]-K[i][0],dy=K[i+1][1]-K[i][1],t=cl(((x-K[i][0])*dx+(y-K[i][1])*dy)/(dx*dx+dy*dy),0,1),r=mixf(K[i][2],K[i+1][2],t),d=hypotf(x-K[i][0]-dx*t,y-K[i][1]-dy*t);if(d<r)m=std::max(m,o+H*sqrtf(r*r-d*d));}return m;}
// dasselbe mit gerundetem Verlauf (Catmull-Rom, je Glied 5 Teile); nur fuer feste Felder, wird je Feld einmal berechnet
static float rohrs(float x,float y,const float K[][3],int n,float o,float H=1.f){struct Z{std::vector<std::array<float,3>>p;float x0,x1,y0,y1;};static thread_local std::map<const void*,Z> C;auto it=C.find(K);
  if(it==C.end()){Z z;z.x0=z.y0=99;z.x1=z.y1=-99;for(int i=0;i+1<n;i++)for(int j=0;j<(i+2==n?6:5);j++){float t=j/5.f;std::array<float,3>q;for(int c=0;c<3;c++){float a=K[std::max(i-1,0)][c],b=K[i][c],d=K[i+1][c],e=K[std::min(i+2,n-1)][c];q[c]=c==2?mixf(b,d,t):.5f*(2*b+(d-a)*t+(2*a-5*b+4*d-e)*t*t+(3*b-a-3*d+e)*t*t*t);}z.p.push_back(q);z.x0=std::min(z.x0,q[0]-q[2]);z.x1=std::max(z.x1,q[0]+q[2]);z.y0=std::min(z.y0,q[1]-q[2]);z.y1=std::max(z.y1,q[1]+q[2]);}it=C.emplace(K,z).first;}
  const Z&z=it->second;if(x<z.x0||x>z.x1||y<z.y0||y>z.y1)return TIEF;return rohrh(x,y,(const float(*)[3])z.p.data(),(int)z.p.size(),o,H);}
static void wm(Hm&a,float h,float k,int m){if(h<=TIEF)return;if(a.h<=TIEF){a.h=h;a.m=m;return;}int q=h>a.h?m:a.m;a.h=a.m==m?smx(a.h,h,k):std::max(a.h,h);a.m=q;}
// ===== Raum 0: Farben je nach Farbreihe
static Pkt sfarb(float t,int reihe){return reihe==5?ramp({1,10,7,6,13,14},t<.8f?t*.98f:t*.95f):ramp({1,2,3,4,5},t);}   // Stein
static Pkt jfarb(float t,int reihe){return reihe==5?ramp({1,2,3,4,5},t):ramp({1,15,7,6,8},t*.95f);}                         // Jade
static Pkt gfarb(float t,int){return ramp({1,3,4,5},t);}
// Steingesims am oberen Rand: helle Krone, laeuft an den Pfeilern spitz nach unten; Boden schliesst oben an
static bool krone(float a,float y,float mitte,Pkt&p){float e=(a-28)/2.9f,b=3.5f+3.4f*expf(-e*e)-.9f*expf(-(a-12)*(a-12)/40)*mitte+.35f*cosf(a*1.1f),o=.15f+1.3f*expf(-(a-28)*(a-28)/7)+1.2f*expf(-a*a/5)*mitte;
  if(y>b+.5f)return false;float n=fbm(a*.7f,y*.7f,0,0,801)-.5f;p=ramp({3,4,5},.97f+.18f*n-.80f*ss(b-1.5f,b,y));auf(p,ton(1,.9f),ss(b-.05f,b+.35f,y));auf(p,ton(4,1.f),ss(o+.25f,o-.25f,y));auf(p,ton(3,1.f),.35f*strich(y-o-.45f,.08f,.2f));return true;}
// ---- Eber: 64x24, a = Abstand von der Mitte
static Hm eberh(float x,float y){float a=fabsf(x-32);Hm h{-2.0f,9};
  if(a>22.6f){float d=std::max(23.2f-a,-9.f);h={1.2f+woelb(d,1.6f,1.4f),1};float f=fabsf(a-28.2f);h.h-=.9f*ss(.6f,.15f,fabsf(y-14.f-.55f*f))-.0f;h.h-=.9f*ss(.6f,.15f,fabsf(y-20.f-.55f*f));
    h.h+=1.4f*ss(3.2f,.5f,f)*ss(20,8,y);return h;}
  wm(h,kugel(a,y-18.f,21.6f,12.5f,4.2f,-1.2f),.8f,2);                                     // Gesicht aus Jade
  wm(h,woelb(elli(a-17.9f,y-16.4f,3.5f,5.0f),3.4f,2.6f,1.9f),.7f,2);                        // Backe
  {static const float K[][3]={{16.4f,8.6f,1.6f},{12.6f,12.6f,2.0f},{9.4f,15.6f,2.0f},{12.4f,20.5f,1.5f}};wm(h,rohrs(a,y,K,4,3.0f,.85f),.7f,2);} // Lefzenwulst
  {static const float K[][3]={{23.5f,4.0f,2.6f},{14.f,5.6f,2.5f},{5.6f,8.9f,2.0f},{2.0f,9.4f,1.6f}};wm(h,rohrs(a,y,K,4,4.4f,.8f),.6f,1);}      // Brauen
  wm(h,woelb(kap(a,y,0,5.f,0,15.f,2.6f,4.6f),3.6f,2.4f,4.0f),1.0f,1);                        // Nasenruecken
  for(int i=0;i<2;i++){float w=y-10.9f-i*1.55f-.04f*a*a;if(h.m==1&&a<4.6f)h.h-=.55f*ss(.42f,.1f,fabsf(w));}
  {float d=elli(a,y-18.0f,8.0f,5.0f);if(d<0){float z=woelb(d,1.7f,1.7f,5.4f)-.5f*ss(-1.7f,-3.f,d);wm(h,z,.5f,1);}}          // Ruessel
  {float c=cosf(.35f),s=sinf(.35f),ex=a-3.5f,ey=y-18.2f,A=ex*c-ey*s,B=ex*s+ey*c;float d=elli(A,B,1.75f,2.25f);if(d<.55f&&h.m==1)h.h=std::max(h.h,0.f)+.5f*ss(.55f,.2f,d);if(d<0){h.h=3.4f;h.m=9;}}
  {float c=cosf(.50f),s=sinf(.50f),ex=a-10.6f,ey=y-10.3f,A=ex*c+ey*s,B=-ex*s+ey*c;(void)A;A=ex*c-ey*s;B=ex*s+ey*c;float d=elli(A,B,3.6f,1.55f);if(d<.7f){h.h=std::min(h.h,2.2f);h.m=9;}if(d<0){h.h=2.4f+1.2f*sqrtf(std::max(0.f,1-A*A/13.f-B*B/2.4f));h.m=3;}} // Auge
  {static const float K[][3]={{7.2f,22.4f,1.5f},{10.6f,21.2f,1.55f},{13.1f,18.0f,1.2f},{13.6f,14.2f,.35f}};float z=rohrs(a,y,K,4,5.8f,1.f);if(z>h.h)h={z,4};}   // Hauer
  return h;}
static Pkt eber(float x,float y){float a=fabsf(x-32);int re=y>=8&&a>=8&&a<24?5:2;Pkt p;if(krone(a,y,1.f,p))return p;
  if(y>23.2f)return ton(1,.9f);Li l=relief(eberh,x,y);float n=korn(a,y,811);
  if(l.m==9)p=ton(1,.85f);else if(l.m==1)p=sfarb(.05f+.95f*l.t+.16f*n,re);else if(l.m==2){float ad=fabsf(rau(a*.55f,y*.55f,0,0,813)-.5f);p=jfarb(.03f+.86f*l.t+.10f*n+.10f*ss(.05f,.01f,ad),re);auf(p,re==5?ton(5,1.f):ton(8,.95f),.65f*l.gl);}
  else if(l.m==3){float ex=a-10.6f,ey=y-10.3f,c=cosf(.5f),s=sinf(.5f),A=ex*c-ey*s,B=ex*s+ey*c;p=ramp({7,6,14},.35f+.75f*l.t-.5f*hypotf(A/3.6f,B/1.6f));auf(p,ton(1,.85f),ss(.72f,.50f,fabsf(A+.2f)*(1+.30f*B*B)));auf(p,ton(15,1.f),.9f*ss(.45f,.2f,hypotf(A+.95f,B+.5f)));}
  else p=re==5?ramp({7,6,14,15},.02f+1.0f*l.t):ramp({3,4,5,8},.02f+1.0f*l.t);
  auf(p,ton(1,.9f),.75f*ss(8.4f,6.2f,y)*(l.m==2)*ss(6,9,a)*.6f);auf(p,ton(1,.9f),.88f*l.li);auf(p,ton(1,.9f),.5f*ss(21.8f,23.2f,y));auf(p,ton(1,.9f),.9f*ss(31.45f,31.8f,a));return p;}
// ---- Triforce in Drachenklauen: 64x24
static float dreieck(float a,float y,float oben,float unten,float halb){float s=halb/(unten-oben),L=hypotf(1,s);return std::max((a-(y-oben)*s)/L,y-unten);}
static Hm triforceh(float x,float y){float a=fabsf(x-32);Hm h{-1.8f,9};
  {float d=std::max(27.6f-a+.35f*fabsf(y-15)*.0f,-9.f);if(d<0)h={.6f+woelb(d,1.8f,1.5f),1};if(h.m==1)h.h-=.8f*ss(.5f,.12f,fabsf(remainderf(y-11.5f+.35f*(a-28),5.6f)));}
  {float d=dreieck(a,y,5.4f,20.9f,16.6f);if(d<0){h={2.2f+woelb(d,.9f,1.1f),5};if(dreieck(a,y,7.9f,19.6f,12.4f)<0)h={1.6f,9};}
   float t=std::min(dreieck(a,y,9.0f,13.9f,5.2f),dreieck(fabsf(a-6.1f),y,14.7f,19.4f,5.0f));if(t<0)h={1.7f+woelb(t,1.7f,1.3f),6};}
  auto fing=[&](const float K[][3],int n,const float C[][3],int m){float z=rohrs(a,y,C,m,2.6f,.95f);wm(h,z,.4f,2);z=rohrs(a,y,K,n,3.4f,.9f);if(z>h.h){float t=0;for(int i=1;i+1<n;i++)t=std::max(t,ss(.75f,.2f,fabsf(hypotf(a-K[i][0],y-K[i][1])-K[i][2]*.95f)));h={z-.35f*t,1};}};
  static const float F1[][3]={{23.5f,6.8f,2.6f},{18.4f,5.6f,2.8f},{14.2f,7.2f,2.6f},{13.2f,9.4f,2.2f}},C1[][3]={{13.0f,9.8f,2.2f},{11.8f,12.4f,1.7f},{10.4f,15.2f,.3f}},
   F2[][3]={{30.f,10.5f,3.0f},{25.6f,9.0f,2.9f},{22.0f,11.2f,2.7f}},C2[][3]={{21.6f,11.8f,2.3f},{19.0f,14.6f,1.8f},{15.6f,16.0f,.3f}},
   F3[][3]={{31.f,18.5f,3.0f},{27.6f,16.6f,2.8f},{25.0f,18.4f,2.5f}},C3[][3]={{24.6f,18.8f,2.1f},{21.8f,20.4f,1.5f},{17.6f,20.9f,.3f}};
  fing(F1,4,C1,3);fing(F2,3,C2,3);fing(F3,3,C3,3);return h;}
static Pkt triforce(float x,float y){float a=fabsf(x-32);int re=(a<8&&y>=8&&y<16)||(a<16&&y>=16)||(a<8&&y<8)?4:2;Pkt p;if(krone(a,y,0.f,p))return p;
  if(y>21.6f){p=ramp({1,2,3},y>22.1f&&y<23.4f?.52f:.0f);return p;}Li l=relief(triforceh,x,y);float n=korn(a,y,821);
  if(l.m==9)p=ramp({1,2},.12f+.3f*n+.35f*ss(12,20,y)*(a>14));else if(l.m==1)p=sfarb(.05f+.95f*l.t+.16f*n,2);
  else if(l.m==2){p=re==4?ramp({1,2,3,4,5},l.t):jfarb(.06f+.90f*l.t+.12f*n,2);if(re!=4)auf(p,ton(8,1.f),.75f*l.gl);}
  else if(l.m==5){p=ramp({2,3,4,5},.04f+1.02f*l.t+.08f*n);auf(p,ton(8,1.f),.5f*l.gl);}
  else {p=re==4?ramp({1,7,7},.12f+.95f*l.t,1.f+.12f*ss(.8f,1.f,l.t)):ramp({2,3},l.t);if(re==4)auf(p,ton(6,1.05f),.95f*ss(1.25f,.95f,y<14.2f?13.9f-y:19.4f-y));auf(p,ton(6,1.05f),.45f*l.gl);}
  auf(p,ton(1,.9f),.88f*l.li);auf(p,ton(1,.9f),.9f*ss(31.45f,31.8f,a));return p;}
// ===== Goldaltar 64x40 (Reihe 4: 1..4 Gold, 5 rot, 6/7 blau)
static Hm altarh(float x,float y){float a=fabsf(x-32);Hm h{0,0};
  float r=rund2(a,y-20,31.7f,19.7f,1.2f);if(r>0)return{TIEF,0};h={.5f+woelb(r,.8f,.6f),2};
  {float d=rund2(a,y-16.4f,20.5f,10.4f,1.2f);if(d<0)h={-1.2f,9};}
  {float X=a-8.1f,Y=y-16.6f,q=powf(fabsf(X)/8.0f,2.6f)+powf(fabsf(Y)/9.6f,2.6f);if(q<1){float z=-.9f+3.4f*powf(1-q,.42f);float kn=hypotf(X-.4f,Y+.6f);z-=1.0f*ss(1.5f,.2f,kn);float w=atan2f(Y+.6f,X-.4f);z-=.42f*ss(5.4f,1.2f,kn)*(.5f+.5f*cosf(w*6+1.f));h={z,5};}}   // zwei Polster mit Knopf
  auto o=[&](float z,int m){if(z>h.h)h={z,m};};
  o(woelb(rund2(a-29.4f,y-16.6f,1.15f,10.6f,.9f),1.0f,1.1f,1.0f),3);                          // Seitenleisten
  o(woelb(rund2(a,y-4.6f,16.f,1.15f,.8f),1.1f,1.5f,1.4f),3);o(woelb(rund2(a,y-29.0f,15.f,1.35f,.8f),1.2f,1.6f,1.4f),3);   // Quer oben, unten
  o(kugel(a-7.6f,y-2.5f,2.4f,1.5f,1.6f,1.6f),3);o(woelb(rund2(a,y-2.3f,3.2f,.8f,.5f),.7f,.6f,1.0f),2);
  {static const float K[][3]={{20.0f,4.6f,2.5f},{23.0f,6.4f,3.2f},{23.4f,13.f,3.6f},{23.2f,20.f,3.5f},{21.4f,26.f,3.2f}};float z=rohrs(a,y,K,5,1.8f,1.f);
    if(z>0){for(float cy:{8.3f,13.2f,18.6f}){float e=hypotf((a-23.6f)*1.05f,(y-cy)*.95f);z+=.55f*ss(2.2f,1.7f,e)*ss(1.15f,1.5f,e);if(e<1.25f){z=2.4f;if(z>h.h||true){h={z,9};goto loch;}}}o(z,3);}loch:;}       // Rueckenwirbel mit drei Loechern
  for(float cy:{6.9f,12.8f,20.4f}){const float K[][3]={{20.4f,cy-.3f,1.5f},{18.0f,cy-.1f,1.15f},{14.9f,cy+1.f,.15f}};o(rohrh(a,y,K,3,2.6f,1.1f),3);}         // Klauen
  {float e=hypotf(a-19.4f,(y-28.f)*1.08f);o(e<5.5f?2.4f+2.2f*sqrtf(std::max(0.f,1-(e-3.9f)*(e-3.9f)/2.6f)):TIEF,3);if(e<2.95f)h={3.4f+2.0f*sqrtf(std::max(0.f,1-e*e/8.8f)),6};}
  {float e=hypotf(a-20.8f,(y-2.4f)*1.2f);if(e<2.3f)o(e<1.5f?2.6f+1.4f*sqrtf(1-e*e/2.3f):3.2f,e<1.5f?6:3);}
  {static const float A[][3]={{24.6f,5.6f,1.4f},{27.4f,3.4f,1.1f},{30.4f,1.4f,.2f}},B[][3]={{24.4f,27.f,1.6f},{27.6f,28.0f,1.4f},{31.0f,30.2f,.2f}},C[][3]={{25.6f,24.4f,1.1f},{27.4f,24.8f,.8f},{28.4f,26.2f,.2f}};o(rohrs(a,y,A,3,2.2f),3);o(rohrs(a,y,B,3,2.4f),3);o(rohrs(a,y,C,3,2.4f),3);}
  {static const float K[][3]={{29.8f,32.6f,.5f},{29.0f,35.4f,1.2f},{26.6f,36.8f,1.4f},{14.6f,36.8f,1.45f},{11.0f,34.6f,1.6f},{8.2f,31.6f,1.7f},{5.6f,32.8f,1.5f},{4.0f,35.2f,1.25f},{4.9f,37.6f,1.0f},{7.2f,38.0f,.8f},{8.2f,36.4f,.35f}};o(rohrs(a,y,K,11,1.6f,1.05f),3);}       // Volute
  o(woelb(rund2(a,y-35.2f,1.0f,2.9f,.5f),.8f,.8f,.8f),2);return h;}
static Pkt altar(float x,float y){float a=fabsf(x-32);Li l=relief(altarh,x,y);if(l.h<=TIEF)return ton(1,.9f);float n=korn(a,y,831);Pkt p;
  if(l.m==9)p=ton(1,.85f);else if(l.m==5){float g=rau(a*3,y*3,0,0,832)-.5f;p=ramp({1,5},.10f+1.12f*l.t+.05f*g,1.f+.28f*ss(.75f,1.f,l.t));}
  else if(l.m==6){p=ramp({1,7,6,6},.15f+1.0f*l.t,1.05f);auf(p,ton(6,1.35f),.5f*ss(.3f,1.f,(y>14?y-28.f:y-2.4f)/2.4f));auf(p,ton(8,1.f),.95f*std::min(1.f,l.gl*1.6f));}
  else if(l.m==2)p=ramp({1,2,3},.05f+.72f*l.t+.14f*n);else{p=ramp({1,2,3,3,4,4},-.02f+1.0f*l.t+.14f*n);auf(p,ton(8,1.f),.45f*l.gl);}
  auf(p,ton(1,.88f),.9f*l.li);auf(p,ton(1,.9f),ss(.45f,.15f,std::min(std::min(32-a,y),40-y)));return p;}
// ===== Steinsockel 32x32 (Reihe 5: 1..4 grau, 8 weiss)
static Hm sockelh(float x,float y){float a=fabsf(x-16);Hm h{0,2};
  if(y>24.2f){h={.2f,2};float n=std::max(rund2(a,y-28.8f,5.4f,3.0f,2.4f),-9.f);h.h+=1.2f*ss(0.f,.7f,n);if(n<0)h={-.9f,9};float k=kugel(a,y-28.9f,2.3f,2.3f,2.6f,-.6f);if(k>h.h)h={k,3};
    h.h+=.8f*ss(.9f,.4f,fabsf(y-30.4f))*(a>6.3f);h.h-=.6f*ss(.5f,.15f,fabsf(a-9.4f))*(y<29.6f);if(a>13.4f)h.h-=.9f*ss(13.4f,13.9f,a);return h;}
  if(a>14.2f)h.h-=.8f*ss(14.2f,14.7f,a);
  float d=rund2(a,y-12.4f,12.7f,11.7f,2.6f);if(d<0)h={1.6f+woelb(d,1.6f,2.2f),3};
  if(d<-1.6f){float b=fabsf(y-11.8f),g=fabsf(std::min(rund2(a,b,8.9f,7.6f,.6f),rund2(a-7.7f,b-6.6f,2.3f,2.2f,.7f)));h.h-=1.0f*ss(.72f,.3f,g);
    for(auto&q:{V{0,0,1.0f},V{4.6f,3.4f,.75f}}){float e=hypotf(a-q.x,fabsf(y-11.8f)-q.y)/q.z;h.h-=.8f*ss(1.15f,.6f,e);} // Bohrungen
    float e=rund2(a,y-11.8f,2.7f,2.4f,.9f);h.h-=.6f*ss(.45f,.15f,fabsf(e));}
  return h;}
static Pkt sockel(float x,float y){float a=fabsf(x-16);Li l=relief(sockelh,x,y);float n=korn(a,y,841);Pkt p;
  if(l.m==9)p=ton(1,.95f);else if(l.m==3){p=ramp({2,3,4,4},-.10f+1.18f*l.t+.12f*n,1.f);auf(p,ton(8,1.f),.35f*l.gl+.18f*ss(.8f,1.f,l.t));}else p=ramp({1,2,3,4},.02f+.80f*l.t+.14f*n);
  auf(p,ton(1,.95f),.85f*l.li);auf(p,ton(1,.95f),.75f*strich(y-24.1f,.12f,.2f));auf(p,ton(1,.95f),ss(.62f,.30f,std::min(std::min(16-a,y),32-y)));return p;}
// ===== Torwaechter 24x32 neben dem Ausgang: Deckplatte oben, unten die Mauerkrone
static Hm platteh(float x,float y,Hm h){float d=std::max(fabsf(x-12)-11.2f+.5f*std::max(0.f,y-1.f)*.0f,std::max(.6f-y,y-4.6f));if(d<0)h={4.2f+woelb(d,.9f,.9f)-(d<-1.f?.55f*ss(-1.f,-1.4f,d):0),1};return h;}
static Hm drachenh(float x,float y){ // Eisdrache: Leib in einer Schleife, Kopf links
  Hm h{-1.5f,2};{float w=fabsf(remainderf(x-1.5f,4.2f));h.h+=.7f*ss(1.6f,.4f,w);}
  static const float S[][3]={{9.5f,26.5f,2.2f},{14.6f,26.6f,3.0f},{18.6f,23.4f,3.4f},{19.0f,17.6f,3.3f},{17.4f,12.0f,3.1f},{13.6f,8.6f,3.0f},{9.4f,8.9f,2.9f},{7.0f,11.8f,2.8f}},T[][3]={{9.6f,26.6f,2.2f},{7.8f,22.6f,2.0f},{10.4f,19.2f,1.7f},{13.4f,19.4f,1.2f},{14.0f,22.0f,.4f}};
  float s=0,best=TIEF,q=0;for(int i=0;i<7;i++){float dx=S[i+1][0]-S[i][0],dy=S[i+1][1]-S[i][1],L=hypotf(dx,dy),t=cl(((x-S[i][0])*dx+(y-S[i][1])*dy)/(L*L),0,1),r=mixf(S[i][2],S[i+1][2],t),d=hypotf(x-S[i][0]-dx*t,y-S[i][1]-dy*t);if(d<r){float z=.4f+1.05f*sqrtf(r*r-d*d)+.12f*i;if(z>best){best=z;q=s+t*L;h.m=3;}}s+=L;}
  if(best>h.h){float w=remainderf(q,2.6f);h={best-.42f*ss(.5f,.1f,fabsf(w)),3};}else h.m=2;
  {float z=rohrs(x,y,T,5,.2f,1.f);if(z>h.h)h={z,3};}
  static const float K[][3]={{7.8f,12.0f,3.3f},{5.4f,15.0f,2.3f},{3.9f,17.4f,1.9f}};{float z=rohrs(x,y,K,3,2.2f,1.05f);if(z>h.h)h={h.m==3&&h.h>2?smx(h.h,z,.6f):z,3};}   // Kopf, Schnauze
  static const float J[][3]={{7.2f,15.6f,1.6f},{5.9f,18.6f,1.2f},{4.8f,20.2f,.4f}};{float z=rohrs(x,y,J,3,1.5f,1.f);if(z>h.h)h={z,3};}
  static const float H1[][3]={{8.8f,11.4f,1.0f},{11.6f,12.6f,.8f},{13.2f,15.4f,.12f}},H2[][3]={{6.6f,9.6f,1.0f},{4.4f,8.0f,.75f},{3.0f,5.6f,.12f}};{float z=std::max(rohrs(x,y,H1,3,4.4f,1.f),rohrs(x,y,H2,3,3.6f,1.f));if(z>h.h)h={z,4};}
  {float e=hypotf(x-3.3f,(y-17.3f)*1.3f);h.h-=1.2f*ss(.75f,.3f,e);static const float U[][3]={{4.6f,11.4f,.8f},{7.2f,12.3f,1.0f},{9.2f,14.0f,.5f}};float z=rohrs(x,y,U,3,4.7f,1.f);if(z>h.h)h={z,3};}
  {float e=hypotf(x-6.2f,(y-14.0f)*1.2f);if(e<1.15f)h={e<.8f?4.9f:5.6f,e<.8f?5:3};}
  // Rueckenzacken aussen
  for(auto&k:{V{22.2f,24.0f,0},V{22.8f,18.6f,0},V{21.0f,12.4f,0},V{17.2f,7.4f,0}}){float dx=k.x-14.5f,dy=k.y-17.5f,L=hypotf(dx,dy);dx/=L;dy/=L;float X=(x-k.x)*dx+(y-k.y)*dy,Y=-(x-k.x)*dy+(y-k.y)*dx;float d=fabsf(Y)-1.4f*(1.4f-X)/2.8f;if(X>-1.6f&&X<1.4f&&d<0)ob(h,1.6f-.4f*X+.4f*sqrtf(-d),4);}
  return platteh(x,y,h);}
static Hm schnauzeh(float x,float y){ // Steinbestie im Profil, blickt zur Tuer, haelt eine Jadekugel im Maul
  Hm h{-1.5f,2};{static const float K[][3]={{2.4f,8.f,1.9f},{2.4f,28.f,1.9f}};float z=rohrs(x,y,K,2,-1.0f,.9f);if(z>h.h)h={z-.4f*ss(.4f,.1f,fabsf(remainderf(y-10.5f,5.f))),1};}   // Saeule hinten
  for(int i=0;i<3;i++){float oy=i*5.0f;const float K[][3]={{9.8f-i*.3f,9.2f+oy,2.3f},{6.6f,11.4f+oy,1.9f},{4.9f,15.2f+oy,.3f}};ob(h,rohrh(x,y,K,3,.6f+.3f*i,1.f),3);}   // Maehne
  {float z=kugel(x-15.f,y-15.f,9.0f,9.6f,4.6f,-.2f);if(z>h.h)h={z,3};}                       // Schaedel
  {float e=hypotf(x-17.6f,y-13.0f);if(e<4.4f){h={3.6f+1.2f*sqrtf(std::max(0.f,1-(e-3.5f)*(e-3.5f)/.9f)),3};if(e<2.75f)h={3.2f+1.7f*sqrtf(1-e*e/7.6f),5};}}   // Auge
  {static const float K[][3]={{8.4f,17.f,1.5f},{9.8f,12.2f,2.0f},{13.4f,9.0f,2.2f},{18.2f,9.4f,2.1f},{23.0f,11.6f,1.6f}};float z=rohrs(x,y,K,5,3.6f,1.f);if(z>h.h)h={z,3};}   // Braue, verdeckt das Auge oben
  {static const float O[][3]={{9.8f,8.6f,1.9f},{7.6f,5.8f,1.3f},{6.4f,3.2f,.2f}};ob(h,rohrs(x,y,O,3,3.6f,1.f),4);}            // Horn
  if(y>16.8f){float d=std::max(8.2f-x-.0f,17.6f+.05f*(x-15)*(x-15)*.4f-y);if(d<0&&x>9.0f){h={-1.2f,9};}}                       // Maul
  {float e=1-(x-15.2f)*(x-15.2f)/16.f-(y-21.0f)*(y-21.0f)/9.0f;if(e>0)h={.6f+3.2f*sqrtf(e),6};}                     // Kugel
  for(auto&k:{V{10.6f,17.4f,0},V{20.6f,17.0f,0}}){const float K[][3]={{k.x,k.y,1.1f},{k.x+.5f,k.y+2.0f,.7f},{k.x+.9f,k.y+3.7f,.1f}};ob(h,rohrh(x,y,K,3,3.f,1.f),4);}
  {static const float K[][3]={{7.8f,19.6f,2.0f},{9.2f,24.0f,2.4f},{13.6f,26.4f,2.4f},{18.4f,25.6f,2.3f},{22.4f,21.4f,1.9f}};float z=rohrs(x,y,K,5,2.0f,1.1f);if(z>h.h)h={z,3};}        // Unterkiefer
  return platteh(x,y,h);}
static Hm klaueh(float x,float y){ // Klaue haelt eine grosse Steinkugel
  Hm h{-1.5f,2};{float w=fabsf(remainderf(x-2.f,5.f));h.h+=.6f*ss(1.6f,.5f,w);}
  {float e=1-((x-11.f)*(x-11.f)+(y-15.4f)*(y-15.4f))/72.f;if(e>0){float r=hypotf(x-10.4f,y-14.6f);h={-.6f+5.0f*sqrtf(e),1};h.h-=.55f*ss(.42f,.12f,fabsf(r-5.4f))+.45f*ss(.40f,.12f,fabsf(r-2.6f));}}
  auto o=[&](const float K[][3],int n,float s,int m){float z=rohrs(x,y,K,n,s,1.05f);if(z>h.h)h={z,m};};
  static const float A[][3]={{1.6f,29.5f,2.4f},{1.9f,24.4f,2.4f},{3.4f,20.2f,2.0f}},a_[][3]={{3.5f,20.4f,1.7f},{4.6f,17.4f,1.2f},{6.6f,15.0f,.2f}},B[][3]={{10.6f,31.f,2.9f},{10.6f,26.6f,2.8f},{11.0f,23.2f,2.3f}},b_[][3]={{11.0f,23.2f,1.9f},{11.3f,20.2f,1.35f},{11.4f,16.8f,.2f}},
   C[][3]={{20.4f,29.5f,2.8f},{20.6f,23.8f,2.7f},{18.6f,19.2f,2.2f}},c_[][3]={{18.5f,19.2f,1.8f},{16.8f,16.4f,1.3f},{14.4f,14.4f,.2f}},D[][3]={{21.8f,20.f,2.0f},{21.4f,12.f,2.1f},{18.8f,8.4f,1.8f}},d_[][3]={{18.8f,8.6f,1.5f},{16.4f,8.8f,1.f},{13.8f,10.6f,.2f}},E[][3]={{2.4f,17.f,1.7f},{2.6f,11.f,1.9f},{5.0f,7.2f,1.7f}},e_[][3]={{5.0f,7.4f,1.4f},{7.2f,8.2f,1.f},{9.2f,10.4f,.2f}};
  o(D,3,1.6f,3);o(d_,3,2.6f,4);o(E,3,1.4f,3);o(e_,3,2.6f,4);o(A,3,2.4f,3);o(a_,3,3.2f,4);o(C,3,2.4f,3);o(c_,3,3.4f,4);o(B,3,2.8f,3);o(b_,3,4.2f,4);
  return platteh(x,y,h);}
template<class F> static Pkt waechter(const F&f,float x,float y,int art){Li l=relief(f,x,y,.0f);float n=korn(x,y,851+art);Pkt p;
  if(y<5.4f&&l.m==1){p=art==0?ramp({7,6,4,5},.10f+.9f*l.t+.1f*n):ramp({1,2,3,4},(art==1?.10f:.15f)+.80f*l.t+.12f*n);if(art==0&&l.h<4.75f)p=ramp({7,6},.35f+.6f*n);}
  else if(l.m==9)p=ton(1,.9f);
  else if(l.m==2)p=ramp({1,2,3},.02f+.55f*l.t+.16f*n);
  else if(l.m==6){p=ramp({1,7,6,6},.10f+1.05f*l.t+.1f*n,1.05f);auf(p,ton(5,1.f),std::min(1.f,l.gl*1.3f));}
  else if(l.m==5){float dx=art==0?x-6.2f:x-17.9f,dy=art==0?(y-14.0f)*1.2f:y-13.2f,r=hypotf(dx,dy);if(art==0){p=ton(1,.85f);auf(p,ton(5,1.f),ss(.35f,.15f,hypotf(dx+.2f,dy+.25f)));}else{p=ramp({2,3,4,5},.25f+.85f*l.t);auf(p,ton(1,.9f),ss(1.45f,1.2f,hypotf(dx*1.35f,dy*.9f)));auf(p,ton(5,1.15f),.95f*ss(.6f,.35f,hypotf(dx+.65f,dy+.8f)));(void)r;}}
  else if(l.m==4)p=ramp({2,3,4,5,5},.08f+1.0f*l.t+.05f*n);
  else if(art==0){p=ramp({1,2,3,4,5},-.06f+.94f*l.t+.14f*n);auf(p,ton(5,1.f),.8f*l.gl);auf(p,ton(5,1.f),.30f*ss(.70f,.85f,l.t)*ss(.55f,.8f,rau(x*1.2f,y*1.2f,0,0,861)));}
  else if(l.m==1&&art==2)p=ramp({1,2,3,4},.08f+.78f*l.t+.16f*n);
  else{p=ramp({1,2,3,4,5},-.02f+.92f*l.t+.22f*n);auf(p,ton(5,1.f),.25f*l.gl);}
  auf(p,ton(1,.9f),.9f*l.li);auf(p,ton(1,.9f),.75f*ss(2.2f,.0f,y-4.9f)*(y>4.7f));
  // Mauerkrone unten
  if(art==0){float k=27.6f-1.9f*expf(-(x-3)*(x-3)/9)-1.7f*expf(-(x-22.5f)*(x-22.5f)/5)+1.5f*expf(-(x-12)*(x-12)/22)+.3f*cosf(x*2.1f);Pkt q=ramp({3,4,5},.35f+.7f*ss(k-.1f,k+1.6f,y)+.12f*n);auf(p,ton(2,1.f),.6f*ss(k-1.1f,k-.1f,y));auf(p,q,ss(k-.2f,k+.25f,y));float e=31.0f+.4f*cosf(x*1.57f);auf(p,ton(4,1.f),ss(e-.3f,e+.4f,y));}
  else{float k=art==1?29.0f:29.4f;auf(p,ton(1,.9f),.9f*ss(k-.55f,k-.2f,y));Pkt q=ramp({3,4,5},.95f-.5f*ss(k+.9f,k+.1f,y)+.12f*n);auf(q,ton(5,1.03f),ss(30.7f,31.0f,y));auf(q,ton(1,.9f),.35f*strich(y-30.6f,.06f,.16f));auf(p,q,ss(k-.15f,k+.15f,y));}
  auf(p,ton(1,.9f),.95f*ss(.55f,.25f,std::min(x,24-x))*(y<(art==0?26.5f:32.f)));auf(p,ton(1,.9f),.95f*ss(.75f,.40f,y));return p;}
int main(int c,char**a){std::vector<Bild>B={{"sc_eber",8,3,eber},{"sc_tri",8,3,triforce},{"sc_altar",8,5,altar},{"sc_sockel",4,4,sockel},
   {"sc_wd",3,4,[](float x,float y){return waechter(drachenh,x,y,0);}},{"sc_wb",3,4,[](float x,float y){return waechter(schnauzeh,x,y,1);}},{"sc_wk",3,4,[](float x,float y){return waechter(klaueh,x,y,2);}}};(void)c;schreibe(B,a[1]);}
