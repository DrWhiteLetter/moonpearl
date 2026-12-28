// Altarschrank im Sanktuarium (spr071): dunkles Holz mit Goldbeschlag. Gemaltes Relief statt 3D-Modell, damit die feinen Beschlaege der Vorlage Platz haben.
// Koordinaten in SNES-Punkten: x = Abstand von der Mitte (0..16, gespiegelt), y nach unten (0..32).
#include "rest1.h"
struct P2{float x,y,r;}; typedef std::vector<P2> Zug;
static const float PA[16][3]={{0},{49,49,32},{164,131,32},{238,205,115},{246,180,205},{205,131,164},{106,189,131},{74,139,74}};
enum{HOLZ,GOLD,JADE,ROSA};
static Zug weich(Zug z){for(int k=0;k<3;k++){Zug o{z[0]};for(size_t i=0;i+1<z.size();i++){P2 a=z[i],b=z[i+1];auto m=[&](float t){return P2{mixf(a.x,b.x,t),mixf(a.y,b.y,t),mixf(a.r,b.r,t)};};if(i)o.push_back(m(.25f));if(i+2<z.size())o.push_back(m(.75f));}o.push_back(z.back());z=o;}return z;}
static float hsh2(int a,int b){unsigned h=a*374761393u+b*668265263u;h=(h^(h>>13))*1274126177u;return((h^(h>>16))&1023)/1023.f;}
static float rau2(float x,float y){int i=floorf(x),j=floorf(y);float a=ss(0,1,x-i),b=ss(0,1,y-j);return mixf(mixf(hsh2(i,j),hsh2(i+1,j),a),mixf(hsh2(i,j+1),hsh2(i+1,j+1),a),b);}
// Abstand zum Zug, bezogen auf dessen Rand; quer = Lage quer zum Zug (-1..1)
static float zug(const Zug&z,float x,float y,float*rad=nullptr){float d=1e9f;for(size_t i=0;i+1<z.size();i++){float dx=z[i+1].x-z[i].x,dy=z[i+1].y-z[i].y,t=cl(((x-z[i].x)*dx+(y-z[i].y)*dy)/(dx*dx+dy*dy+1e-6f),0,1),r=mixf(z[i].r,z[i+1].r,t),e=hypotf(x-z[i].x-dx*t,y-z[i].y-dy*t)-r;if(e<d){d=e;if(rad)*rad=r;}}return d;}
static const std::vector<Zug> GOLDZUG={
  weich({{3.7f,1.95f,.62f},{8,1.95f,.88f},{12.0f,2.0f,.95f},{14.3f,3.9f,.95f},{14.6f,5.3f,.80f},{13.6f,5.6f,.50f}}),                        // Deckelrand mit Schnecke
  weich({{15.0f,7.5f,.50f},{11.5f,7.45f,.62f},{8.3f,7.5f,.80f},{6.7f,10.0f,.80f},{4.7f,12.4f,.74f},{3.9f,14.1f,.36f}}),                    // Schwinge, obere Feder
  weich({{14.2f,8.75f,.30f},{11.8f,8.9f,.62f},{10.4f,11.0f,.70f},{7.8f,12.9f,.84f},{5.2f,15.0f,.86f},{4.2f,17.0f,.80f},{3.1f,19.0f,.95f},{1.6f,20.9f,.95f},{0,21.7f,.90f}}), // untere Feder, trifft sich in der Mitte
  weich({{14.7f,10.4f,.60f},{14.4f,12.6f,.86f},{12.7f,14.6f,1.25f},{12.45f,17.5f,1.42f},{12.5f,20.5f,1.42f},{12.2f,23.2f,1.10f},{10.2f,24.45f,.80f},{6,24.6f,.74f},{0,24.6f,.72f}}), // Pfeiler und Gurt
  weich({{11.4f,17.55f,.46f},{8.5f,17.55f,.46f},{6.2f,17.5f,.30f}}),                                                                        // Sims ueber dem Fenster
  weich({{13.6f,25.4f,.42f},{13.6f,27.6f,.64f},{12.9f,29.5f,.72f},{10.8f,30.45f,.62f},{6,30.5f,.54f},{1.3f,30.45f,.36f}}),                  // Sockel
  weich({{10.4f,27.2f,.40f},{10.7f,28.6f,.58f},{11.6f,29.8f,.55f}}),                                                                       // Fuss-Schnecke
  weich({{2.55f,13.2f,.34f},{2.55f,15.0f,.60f},{1.9f,16.7f,.76f},{0,17.6f,.86f}}),                                                          // Kelch
  weich({{1.7f,15.2f,.30f},{1.0f,16.1f,.42f},{0,16.4f,.48f}}),
  weich({{1.75f,19.0f,.26f},{.9f,20.0f,.36f},{0,20.25f,.42f}})};
static const std::vector<Zug> RITZ={ // feine Ranken im Holz
  weich({{4.3f,4.0f,.10f},{6.2f,5.8f,.13f},{8.6f,5.4f,.13f},{10.6f,4.0f,.13f},{12.3f,4.4f,.12f},{12.2f,5.7f,.10f},{11.1f,5.6f,.08f}}),weich({{7.4f,5.8f,.10f},{7.2f,4.3f,.10f},{8.2f,3.9f,.08f},{8.6f,4.6f,.06f}}),
  weich({{4.2f,8.6f,.08f},{5.2f,7.2f,.12f},{6.7f,7.0f,.10f}}),weich({{4.1f,10.6f,.08f},{4.7f,9.2f,.11f},{6.0f,8.7f,.09f}}),
  weich({{10.6f,16.4f,.10f},{9.2f,16.3f,.12f},{8.3f,15.2f,.11f},{9.2f,14.3f,.10f},{10.1f,14.9f,.08f},{9.5f,15.4f,.06f}}),
  weich({{4.4f,27.2f,.08f},{5.6f,28.7f,.12f},{7.3f,28.6f,.12f},{8.6f,27.3f,.11f},{8.0f,26.5f,.09f},{7.2f,27.1f,.07f}}),
  weich({{4.0f,23.0f,.10f},{2.4f,23.3f,.10f},{0,23.4f,.10f}})};
static const Zug OBEN=GOLDZUG[1],UNTEN=GOLDZUG[2];
static float kast(float x,float y,float a,float b,float r){float X=fabsf(x)-a+r,Y=fabsf(y)-b+r;return hypotf(std::max(X,0.f),std::max(Y,0.f))+std::min(std::max(X,Y),0.f)-r;}
static float leib(float x,float y){float o=std::max(std::max(x-15.9f,(x-y-11.9f)*.707f),std::max(-y+.1f,y-24.6f)),u=std::max(std::max(x-14.9f,(x+y-44.8f)*.707f),std::max(y-31.9f,20-y));return std::min(o,u);}
static float fenster(float x,float y){return std::max(kast(x-7.5f,y-20.95f,2.5f,2.0f,.35f),(x-y+11.2f+2.2f)*.707f-0.f>0?(x+y-32.1f)*.707f:-9.f);}
struct H{float h;int m;float d;};
// Hoehe des Reliefs an einem Punkt
static H hoehe(float X,float y){float x=fabsf(X);H o{0,HOLZ,9};
  auto rund=[&](float d,float r,float hoch,int m){o.d=std::min(o.d,m==HOLZ?9.f:d);if(d>=0)return;float q=cl(-d/std::max(r,.05f),0,1),h=hoch*sqrtf(1-(1-q)*(1-q));if(h>o.h)o=H{h,m,std::min(o.d,d)};};
  for(size_t i=0;i<GOLDZUG.size();i++){float r=1,d=zug(GOLDZUG[i],x,y,&r);rund(d,r,.55f+.75f*r,GOLD);}
  {float a=kast(x,y-6.1f,2.95f,4.9f,1.1f);a=std::max(a,(x+y-12.3f)*.707f);float in=kast(x,y-6.6f,1.75f,3.1f,.6f);rund(std::max(a,-in),.62f,1.25f,GOLD);   // Kartusche mit Krone und Tropfen
   rund(std::max(kast(x,y-2.35f,1.75f,1.25f,.8f),(1.0f-hypotf(x,y-4.4f))),.8f,1.7f,GOLD);rund(hypotf(x*.8f,y-10.3f)-.95f,.95f,1.75f,GOLD);
   float j=kast(x,y-6.95f,1.05f,2.15f,.45f);rund(std::max(j-.28f,-j),.16f,1.0f,GOLD);if(j<0){float q=std::min(-j,.42f);o=H{.6f+1.1f*q,JADE,j};}}
  rund(hypotf(x*1.15f,(y-12.9f)*.85f)-.92f,.92f,1.3f,GOLD);                                                                                               // Perle ueber dem Kelch
  {float a=x-9.05f,b=y-10.05f,c=.707f;float u=(a-b)*c,v=(a+b)*c;float d=(hypotf(u/1.25f,v/.62f)-1)*.62f;rund(d-.2f,.2f,.7f,GOLD);if(d<0)o=H{.5f+.9f*std::min(-d,.35f),JADE,d};} // Blattstein zwischen den Federn
  {float f=fenster(x,y);if(f<.62f){o.d=std::min(o.d,fabsf(f-.42f)-.2f);if(f>.2f){float q=1-fabsf(f-.42f)/.22f;if(q>0&&o.h<.9f)o=H{.75f*sqrtf(q),GOLD,-.1f};}else if(f<0&&o.m!=GOLD)o=H{.15f+.8f*std::min(-f,.55f),JADE,f};}}
  {float d=std::max(25.95f-y,(x*.72f+(y-29.35f)*.69f));rund(d-.42f,.42f,.95f,GOLD);if(d<0)o=H{.75f+1.1f*std::min(-d,.55f),ROSA,d};}                          // Rosenstein
  for(P2 z:{P2{12.45f,16.4f,.42f},P2{12.45f,21.4f,.42f}}){float r=hypotf(x-z.x,y-z.y);if(r<z.r)o.h+=.55f*sqrtf(1-r*r/(z.r*z.r));else if(r<z.r+.2f)o.h-=.35f;}      // Nieten
  if(o.m==GOLD&&x>11.6f&&x<13.4f&&y>17.4f&&y<20.6f)o.h-=.30f*ss(.18f,.05f,fabsf(remainderf(x-12.45f,.62f)));                                                // Rillen im Pfeiler
  if(o.m==HOLZ){float l=leib(x,y);o.h=-.5f*ss(-.9f,-.1f,l);for(auto&z:RITZ){float d=zug(z,x,y);o.h+=.22f*ss(.16f,-.08f,d);}}
  return o;}
static void punkt(float X,float y,Probe&q){const float e=.045f;float x=fabsf(X);H o=hoehe(X,y);float hx=(hoehe(X+e,y).h-hoehe(X-e,y).h)/(2*e),hy=(hoehe(X,y+e).h-hoehe(X,y-e).h)/(2*e);V n=norm({-cl(hx,-3,3)*.8f,cl(hy,-3,3)*.8f,1}); // y des Bildes zeigt nach unten
  V L=norm({0,.95f,.62f});float dif=cl(dot(n,L),0,1),sp=powf(cl(dot(n,norm(L+V{0,0,1})),0,1),18);float k=.85f+.15f*rau2(X*1.1f+40,y*1.1f);
  if(o.m==GOLD){float t=cl((dif-.12f)*1.30f*k,0,1);misch(q,2,3,ss(.30f,.92f,t),.42f+.72f*t);ueber(q,3,3,0,1.16f,.85f*sp);ueber(q,2,1,.35f,.75f,.55f*ss(-.26f,-.02f,o.d)*(n.y<.2f));}
  else if(o.m==JADE){bool gr=x>4;float cx=gr?7.5f:0,cy=gr?20.9f:6.9f;float t=.40f+.65f*(dif-.53f)+.18f*ss(1.5f,-1.8f,y-cy);misch(q,7,6,cl(t,0,1),.80f+.35f*cl(t,0,1));                      // Facetten
    float s=(x-cx)+(y-cy)*.9f;if(gr&&x<11&&y>18){ueber(q,6,1,.0f,1.22f,.55f*ss(.42f,.30f,fabsf(s+1.0f)));ueber(q,6,1,0,1.18f,.35f*ss(.2f,.1f,fabsf(s+.1f)));ueber(q,7,1,.35f,.8f,.5f*ss(.4f,1.8f,y-cy));}
    ueber(q,3,6,.35f,1.15f,.8f*sp);if(!gr)ueber(q,6,3,.45f,1.2f,.85f*ei(x,y,0,5.75f,.62f,.40f,.2f));}
  else if(o.m==ROSA){float t=cl(.55f+.9f*(dif-.5f)-.14f*(y-27.1f),0,1);misch(q,5,4,t,.86f+.24f*t);float f=fabsf(x-(29.2f-y)*.42f);ueber(q,4,4,0,1.1f,.6f*ss(.16f,.05f,f)*(y>26.6f));ueber(q,4,3,.15f,1.12f,.8f*ei(x,y,.0f,26.55f,1.5f,.22f,.2f));}
  else{float m=.10f+.16f*rau2(x*.8f,y*3.2f)+.10f*rau2(x*2.3f+9,y*9);float t=dif/.546f;misch(q,1,2,cl(m*.55f,0,1),cl(.46f+.38f*t*k,.4f,1.3f));
    float r=9;for(auto&z:RITZ)r=std::min(r,zug(z,x,y));ueber(q,2,3,.12f,.86f,.72f*ss(.10f,-.06f,r));
    {float a=zug(OBEN,x,y),b=zug(UNTEN,x,y);if(y>8&&y<14.6f&&x<12.4f&&x>4.4f&&a+b<2.1f&&x+y>16.5f-0){float s=remainderf((x-y)*.9f,.92f);ueber(q,2,3,.0f,.80f,.95f*ss(.22f,.08f,fabsf(s))*ss(.05f,.25f,a)*ss(.05f,.2f,b));}} // Federkiele
    float sch=std::min(hoehe(X,y-.55f).d,hoehe(X,y-.25f).d);ueber(q,1,1,0,.42f,.80f*ss(.35f,-.15f,sch));ueber(q,1,1,0,.45f,.75f*ss(.26f,.04f,o.d));
    float l=leib(x,y);ueber(q,2,1,.45f,.95f,.60f*ss(.22f,.08f,fabsf(l+.62f))*(y<24||x>13));ueber(q,1,1,0,.45f,ss(-.42f,-.25f,l));}}
int main(int,char**v){const int N=128,S=4;std::vector<unsigned char>B(N*N*5);std::vector<std::thread>W;std::atomic<int>nx{0};
  for(int w=0;w<4;w++)W.emplace_back([&]{for(int ty;(ty=nx++)<N;)for(int tx=0;tx<N/2;tx++){float g[16]={0};int al=0;
    for(int j=0;j<S;j++)for(int i=0;i<S;i++){float x=(tx+(i+.5f)/S)/4-16,y=(ty+(j+.5f)/S)/4;if(leib(fabsf(x),y)>0)continue;Probe q;memset(&q,0,sizeof q);punkt(x,y,q);for(int c=0;c<16;c++)g[c]+=q.g[c];al++;}
    unsigned char o[5]={0};if(al*3>=S*S){float z[3]={0};for(int c=0;c<3;c++)for(int i=1;i<8;i++)z[c]+=g[i]*PA[i][c]/al;float best=1e30f;
      for(int a=1;a<8;a++)for(int b=a;b<8;b++){if(g[a]<.02f*al||g[b]<.02f*al)continue;for(int m=0;m<=(a==b?0:16);m++){float mm=m/16.f,zz=0,zw=0,ww=0;for(int c=0;c<3;c++){float p=PA[a][c]*(1-mm)+PA[b][c]*mm;zz+=z[c]*z[c];zw+=z[c]*p;ww+=p*p;}float s=cl(zw/ww,0,1.98f),e=zz-2*s*zw+s*s*ww;if(e<best-1e-3f){best=e;o[0]=a;o[1]=b;o[2]=roundf(mm*255);o[3]=roundf(s*128);}}}
      o[4]=std::min(255,al*255/(S*S));}
    memcpy(&B[(ty*N+tx)*5],o,5);memcpy(&B[(ty*N+N-1-tx)*5],o,5);}});for(auto&t:W)t.join();
  FILE*f=fopen((std::string(v[1])+"/AL").c_str(),"wb");fwrite(B.data(),1,B.size(),f);fclose(f);}
