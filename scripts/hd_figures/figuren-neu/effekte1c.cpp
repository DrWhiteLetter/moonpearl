// Von Hand gesetzte Effekte: Bombos-Saeule, Wolken, Ringe, Wirbel, Sterne, Kugeln, Gras, kleine Dinge aus 006/007/012/029/037/068/000
#include <array>
#include <vector>
#define GRUPPE 'c'
#include "effekte1_kern.h"
static const float
 ROT[8][3]={{0},{255,255,255},{205,90,49},{180,41,41},{230,115,115},{41,41,41},{189,189,205},{123,123,139}},
 STRAHL[8][3]={{0},{115,148,255},{164,255,222},{172,57,57},{255,213,156},{57,57,57},{230,164,90},{180,41,41}},
 HERZ[8][3]={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}},
 BIENE[8][3]={{0},{255,255,255},{180,189,49},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}},
 APFEL[8][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}},
 EISEN[8][3]={{0},{255,255,255},{222,180,98},{180,41,0},{246,139,74},{41,41,41},{164,164,172},{106,106,115}},
 PLAS[8][3]={{0},{255,255,255},{222,65,49},{98,172,41},{172,246,115},{41,41,41},{246,156,74},{197,98,24}};
static const Ramp GRUEN={3,{{.08f,3,.8f},{.45f,3,1.1f},{.95f,4,1.12f}}},METALL={4,{{.05f,7,.62f},{.35f,7,1.05f},{.65f,6,1.05f},{.97f,1,1.f}}},
 ORB={4,{{.05f,3,.72f},{.40f,3,1.05f},{.72f,4,1.05f},{.97f,1,1.f}}},WEISS={2,{{0,1,.9f},{.8f,1,1.f}}},PL={4,{{.05f,2,.85f},{.35f,2,1.05f},{.65f,7,1.15f},{.97f,6,1.1f}}},GELB={3,{{.05f,7,1.f},{.35f,6,1.f},{1.1f,1,1.f}}},SCHATT={1,{{0,5,1.f}}};
typedef std::vector<V> VV;
static float herz(float x,float y,float s){x=fabsf(x)/s;y=-y/s;auto q=[](float a){return a*a;};if(x+y>1)return (sqrtf(q(x-.25f)+q(y-.75f))-.35355f)*s;float m=std::min(q(x)+q(y-1),q(x-.5f*std::max(x+y,0.f))+q(y-.5f*std::max(x+y,0.f)));return sqrtf(m)*(x-y>0?1:-1)*s;}
// Strudel: Arme laufen spiralig um ein dunkles Auge
// Rauschen, in x mit Periode P
static float zuf(int x,int y){uint32_t h=x*374761393u+y*668265263u;h=(h^(h>>13))*1274126177u;return ((h^(h>>16))&0xffff)/65535.f;}
static float rau(float x,float y,int P){int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);auto z=[&](int a,int b){return zuf(((a%P)+P)%P,b);};return mixf(mixf(z(i,j),z(i+1,j),u),mixf(z(i,j+1),z(i+1,j+1),u),v);}
// n Arme, eng gewunden (Abstand der Baender lam); Schaum entlang der Baender zerrissen
static void wirbel(Bild&q,float cx,float cy,float R,int n,float lam,float auge,float ph){
  q.form([=](float x,float y,float&d,float&t){x-=cx;y-=cy;float r=hypotf(x,y),a=atan2f(y,x)+ph,u=r/R,A=a/6.28318f;float w=r/lam+n*A;int P=8;float N=rau(A*P+r*.18f,w-floorf(n*A)*0.f,1<<20),f=w-floorf(w),b=1-fabsf(2*f-1);
    float m=rau((A+w*.12f)*7+40,floorf(w)*3.7f+1,1<<20),L=.5f+.5f*sinf(a*3+floorf(w)*2.1f+u*2);b=ss(.12f,.95f,b);t=.24f+.38f*b+.62f*b*ss(.25f,.75f,L*.65f+m*.45f)+.10f*(N-.5f);t+=.22f*exp(-powf((u-.55f)/.22f,2))*b;
    float bis=ss(.45f,.95f,1-b)*(.6f+.4f*L);d=R*(1-.035f*(1+sinf(a*5+1)))-r-ss(.70f,.98f,u)*1.7f*bis;t=cl(t,.04f,1.05f)*ss(auge*.55f,auge*1.8f,r);});q.leg(FEUER,.15f);
  q.e(cx,cy,auge,auge,1,0);q.leg(SCHATT,.0f);}
static void lappen(Bild&q,VV L,float kern,float rand){float k=q.k;q.k=.55f;q.pr=1.12f;for(V p:L)q.e(p.x,p.y,p.z,p.z*.96f,kern,rand);q.k=k;}
int main(int c,char**v){
  auto D=[](const char*n,int w,int h,Pal p,const Ramp&R,std::function<void(Bild&)>f,float gl=.15f){ding(n,w,h,p,[=](Bild&q){f(q);q.leg(R,gl);});};
  // Bombos: Feuersaeule in Phasen
  auto BO=[=](const char*n,std::function<void(Bild&)>f){D(n,16,16,BOMBOS,ZAUB,[f](Bild&q){q.k=.6f;f(q);});};
  BO("f0",[](Bild&q){q.e(7.3f,12.0f,6.9f,3.3f,.78f);q.l(3.6f,10.5f,4.1f,5.0f,2.4f,.35f,.8f);q.l(7.6f,10.5f,7.3f,4.9f,2.6f,.35f,.86f);q.l(11.4f,11,11.2f,6.9f,2.2f,.35f,.76f);q.l(1.7f,11.6f,1.3f,8.6f,1.5f,.3f,.6f);q.l(13,12,13.3f,9.3f,1.4f,.3f,.6f);q.s({{3.6f,12,.8f},{5.6f,11,1.6f},{7.5f,10,1.9f},{10,11.4f,1.5f},{12,12,.7f}},1.0f,.62f);});
  BO("f2",[](Bild&q){q.s({{8.2f,-3,3.6f},{8.4f,.6f,4.4f},{8.7f,3,5.4f},{8.6f,6,6.0f},{7.6f,9.2f,7.1f}},.70f);q.s({{8.7f,-3,2.4f},{9.3f,1,2.2f},{9.8f,3.6f,2.2f},{8.2f,6.6f,2.1f},{5.2f,9,2.0f},{5.0f,11,1.2f}},1.05f,.66f);q.s({{11,6,.9f},{11.6f,9,1.6f},{9.6f,11.6f,1.3f}},.98f,.66f);q.ton({{4.6f,1,.5f},{5,4,.9f},{3.2f,7,.5f}},.30f);q.ton({{13.7f,3,.3f},{12.6f,6.6f,.8f},{13.8f,10,.5f}},.32f);q.ton({{7.4f,13.4f,.5f},{8.4f,10.4f,.8f},{9.6f,8,.3f}},.40f);});
  BO("f4",[](Bild&q){q.s({{3.5f,2.4f,2.5f},{4.6f,5.6f,4.3f},{7.6f,8.8f,4.4f},{8.4f,12,4.9f},{8.6f,15.5f,4.6f},{8.4f,19,4.0f}},.68f);q.s({{7.8f,3.4f,1.4f},{10.6f,5.2f,2.0f},{12.2f,7.8f,2.0f},{12.2f,10.6f,1.7f}},.62f);q.s({{3.6f,12.4f,2.5f},{5,11.6f,2.6f}},.66f);q.s({{2.8f,4.8f,1.0f},{5.2f,5.4f,2.0f},{7.4f,8,1.9f},{9.2f,10.8f,2.0f},{9.5f,13.6f,1.9f},{8.9f,15.6f,2.3f},{8.7f,19,2.4f}},1.05f,.66f);q.s({{2.9f,12.8f,.5f},{4.6f,12.2f,1.1f},{6.4f,13.2f,.6f}},.98f,.64f);q.ton({{9.3f,5.2f,.3f},{10.6f,7.6f,.9f},{12,11,.5f}},.26f);q.ton({{3.4f,8.6f,.3f},{5.8f,10.6f,.9f},{7.6f,14,.5f}},.28f);});
  BO("f8",[](Bild&q){q.e(7.8f,5.4f,6.4f,5.6f,.66f);q.e(7.2f,12.4f,5.9f,3.6f,.64f);q.e(3.6f,12.4f,2.7f,2.6f,.7f);q.s({{3.2f,7,1.0f},{4.4f,4.4f,1.8f},{7.2f,5.4f,2.0f},{9.8f,3.8f,2.0f},{12,5.4f,1.2f}},1.05f,.64f);q.s({{8,12.6f,1.2f},{10.4f,11.4f,1.7f},{12,11.8f,.7f}},.96f,.62f);q.s({{3.0f,13,1.0f},{4.6f,12.2f,1.2f}},.96f,.62f);q.ton({{2.6f,9,.5f},{6,9.2f,.9f},{8.6f,8,.6f},{12.6f,8.6f,.5f}},.32f);q.ton({{6.3f,14.6f,.4f},{6.6f,11.6f,.6f}},.34f);});
  BO("f10",[](Bild&q){q.s({{1.4f,1.0f,1.2f},{4.0f,2.6f,2.3f},{6.6f,1.4f,1.6f},{8.2f,2.2f,.5f}},.66f);q.s({{8.8f,.6f,1.2f},{12,1.6f,2.5f},{14.8f,1.4f,1.4f}},.66f);q.s({{12.6f,2.6f,1.9f},{11.2f,5,1.7f},{9.2f,6.8f,1.2f},{7.6f,8.6f,.3f}},.58f);q.k=.4f;q.s({{6.2f,9.2f,.3f},{5.0f,11.6f,1.7f},{6.6f,13.4f,1.7f},{9.4f,12.4f,1.8f},{11.4f,10.6f,1.5f},{11.8f,8.8f,.3f}},.72f);q.s({{5.2f,11.8f,.5f},{6.8f,12.9f,.9f},{9.4f,11.9f,.8f}},1.05f,.6f);q.s({{2.8f,2.2f,.6f},{5.4f,2.2f,1.3f},{7,1.8f,.6f}},1.0f,.6f);q.s({{10.8f,1.4f,.6f},{12.6f,1.9f,1.2f}},1.f,.6f);});
  BO("f12",[](Bild&q){q.s({{7.4f,.6f,1.6f},{9.8f,2.4f,1.4f},{10.4f,5.6f,1.1f},{10.4f,8.6f,1.5f},{9.2f,12,1.6f},{7.6f,14.8f,.8f}},.8f);q.s({{5.3f,7,.8f},{3.2f,8.8f,1.6f},{2.6f,11,1.4f},{5,12.6f,.7f}},.88f);q.st(3.9f,3,2.5f,.40f,4,0,1.1f,.55f);q.l(12.2f,4,11.8f,6.6f,.7f,.5f,.4f);q.e(7.1f,11,.8f,.8f,1,.5f);});
  BO("g0",[](Bild&q){q.k=.25f;q.k=.8f;static const float Rr[9]={2.6f,1.7f,2.3f,2.9f,1.9f,2.5f,1.6f,2.7f,2.1f},Aa[9]={.1f,.85f,1.5f,2.2f,3.0f,3.6f,4.3f,4.9f,5.65f};for(int i=0;i<9;i++){float r=6.75f-Rr[i];q.e(7.4f+r*cosf(Aa[i]),7.7f+r*1.03f*sinf(Aa[i]),Rr[i],Rr[i],.60f,.05f,0);}q.e(7.4f,7.7f,5.2f,5.4f,.66f);q.k=.5f;q.e(7.6f,7.6f,3.3f,3.4f,1.1f,.55f);q.st(4,3.6f,3.0f,.42f,4,0,1.1f,.55f);q.st(11.5f,12,3.0f,.42f,4,0,1.1f,.55f);q.ton({{3,8.6f,.4f},{4.4f,10.6f,.7f},{7,12,.4f}},.24f);q.ton({{8.6f,3,.4f},{11,4.4f,.7f},{12,7,.4f}},.26f);});
  // 006: Rauch und Dunst
  D("c6",16,16,FROT,FEUER,[](Bild&q){lappen(q,{{4.6f,4.8f,4.4f},{11.0f,4.3f,3.8f},{3.6f,8.8f,3.0f},{11.6f,8.4f,3.8f},{5.8f,11.2f,3.9f},{11.2f,12,2.9f},{7.9f,7.4f,3.7f}},1.15f,.30f);});
  D("d8",8,16,FEIS,FEUER,[](Bild&q){lappen(q,{{2.9f,3.8f,2.9f},{6.8f,4.2f,3.7f},{4.0f,7.6f,3.2f},{3.2f,12,3.3f},{7.2f,11.2f,3.7f}},1.1f,.36f);q.ton({{3,5.6f,.3f},{4,4.6f,.4f}},.5f,.6f);});
  D("d9",8,8,FEIS,FEUER,[](Bild&q){q.e(3.5f,3.4f,3.95f,3.9f,1.1f,.52f);for(V p:VV{{2.4f,2.4f,.5f},{5,2.2f,.42f},{3.7f,4.2f,.55f},{1.6f,4.8f,.42f},{5.3f,5,.5f}})q.ton({{p.x,p.y,p.z},{p.x+.3f,p.y+.2f,p.z}},.46f);});
  ding("d10",16,16,FROT,[](Bild&q){q.st(7.6f,7.5f,8.0f,.50f,8,.2f,1.f,1.f);q.zack(7.6f,7.5f,6.8f,4.3f,8,.59f,1.f,1.f);for(V p:VV{{3.2f,2.2f},{12.9f,3.0f},{2.0f,11.4f},{12.6f,12.2f}})q.st(p.x,p.y,1.3f,.5f,4,0,1,1);q.leg(EIS,.2f);q.zack(7.6f,7.5f,5.6f,3.7f,8,.59f,.70f,.70f);q.leg(FEUER,.5f);q.zack(7.6f,7.5f,3.9f,2.2f,8,.2f,.30f,.62f);q.leg(FEUER,.3f);});
  // Bombenball, Feuerball: Viertel, vierfach gespiegelt
  D("c12",8,8,FROT,FEUER,[](Bild&q){q.form([](float x,float y,float&d,float&t){float r=6.7f-hypotf(x-7.5f,y-7.5f);d=r;t=cl(.05f+r/4.6f,0,1);});});
  D("c13",8,8,FROT,FEUER,[](Bild&q){q.e(3.4f,3.1f,3.75f,3.7f,.62f,.30f);q.e(2.5f,2.2f,1.5f,1.4f,1.1f,.5f);});
  D("c22",8,8,FROT,FEUER,[](Bild&q){q.st(3,3.1f,2.5f,.62f,4,0,.75f,.3f);});
  D("c23",8,8,FROT,FEUER,[](Bild&q){q.e(3.5f,3.5f,2.3f,2.3f,.62f,.30f);q.e(3,2.9f,.95f,.9f,1.05f,.5f);});
  D("i9",8,8,FROT,FEUER,[](Bild&q){q.form([](float x,float y,float&d,float&t){float X=7.5f-x,Y=7.5f-y,r=8.15f-powf(powf(std::max(0.f,X),5)+powf(std::max(0.f,Y),5),.2f);d=r;t=cl((r-.8f)/4.6f,.02f,1);});q.kontur(5,0);q.form([](float,float,float&,float&){});for(float&x:q.D)if(x>-3)x-=.85f;});
  // 006/007: Funkeln
  auto S=[=](const char*n,Pal p,const Ramp&R,VV L,float q_,float w,float rand=.3f,int sp=4){D(n,8,8,p,R,[=](Bild&q){for(V s:L)q.st(s.x,s.y,s.z,q_,sp,w,1.15f,rand);},.3f);};
  S("b0",FEIS,FEUER,{{3,4,3.1f}},.42f,0,.42f);S("c0b",FROT,EIS,{{3,3,1.4f}},.6f,0,.9f);D("e6",8,8,FEIS,FEUER,[](Bild&q){q.kreuz(3.5f,3.5f,3.9f,.62f,.34f,.785f,1.0f,.30f);});D("e63",8,8,FEIS,FEUER,[](Bild&q){q.kreuz(4,4,3.9f,.58f,.34f,.785f,.9f,.24f);});D("e73",8,8,FEIS,FEUER,[](Bild&q){q.kreuz(3,4,3.7f,.85f,.32f,0,1.0f,.36f);});S("h7",FEIS,FEUER,{{3,3,2.2f}},.5f,.785f,.42f);
  D("b1",8,8,FROT,FEUER,[](Bild&q){q.s({{1.8f,.6f,.5f},{4,3,1.9f},{10,9,2.9f}},.60f);q.s({{3,2.4f,.4f},{5.6f,4.9f,1.1f},{10,9,1.7f}},1.1f,.55f);});
  D("b01",8,8,FEIS,EIS,[](Bild&q){q.l(.9f,.9f,6.4f,6.2f,.55f,.45f,.8f,.4f);q.st(3.4f,3.2f,2.2f,.35f,4,.785f,1,.45f);q.e(3.2f,.3f,.45f,.45f,.7f,.5f);q.e(6,2.8f,.4f,.4f,.7f,.5f);});
  D("b11",8,8,FROT,GELB,[](Bild&q){q.k=.6f;q.zack(3.4f,4.0f,4.6f,2.35f,5,-1.5708f,.72f,.22f);});
  D("c0",8,8,FROT,FEUER,[](Bild&q){q.form([](float x,float y,float&d,float&t){float r=hypotf(x-8.2f,y-8.2f),a=fabsf(r-6.7f);d=1.0f-a;t=.12f+.8f*ss(0,1,d);});});
  D("c02",8,8,FROT,FEUER,[](Bild&q){q.kreuz(3.5f,3.5f,4.0f,1.9f,1.0f,.785f,.74f,.06f);});
  D("c03",8,8,FROT,GELB,[](Bild&q){q.l(6.2f,0,2.9f,1.9f,.65f,.55f,.7f,.3f);q.e(1,4,.75f,.65f,.6f,.3f,.8f);q.l(.4f,5.8f,-.4f,7.2f,.6f,.6f,.6f,.3f);});
  D("d43",16,8,FEIS,FEUER,[](Bild&q){q.s({{-.4f,-.4f,.7f},{2.6f,2.5f,1.35f},{5.4f,4.9f,1.8f},{10.5f,9.8f,2.0f}},1.1f,.40f);});
  D("e7",8,8,FEIS,FEUER,[](Bild&q){q.st(3,3.1f,4.1f,.85f,4,0,.62f,.12f);q.e(3,3.1f,2.4f,2.5f,.62f,.2f);q.e(2.3f,2.3f,1.0f,1.0f,1.1f,.5f);});
  D("e93",8,8,FEIS,FEUER,[](Bild&q){q.s({{.6f,1,1.0f},{3.6f,3.8f,1.15f},{8.5f,8.6f,.9f}},1.1f,.46f);});
  // Bild 007: Tropfringe, Glitzern
  D("h11",16,16,FEIS,FEUER,[](Bild&q){q.form([](float x,float y,float&d,float&t){float X=x-7.4f,Y=y-7.9f,r=hypotf(X,Y),a=atan2f(Y,X),u=.5f+.5f*sinf(a),b=.85f+1.25f*u;b*=1-.75f*exp(-powf((a+1.45f)/.40f,2));float m=6.55f-b;d=b-fabsf(r-m);t=.42f+.62f*ss(0,.9f*b,d)*(.75f+.25f*sinf(a*5+r*2));});q.st(4,4.6f,2.6f,.62f,4,0,1.1f,.4f);q.e(3.4f,8.6f,.9f,1.6f,.9f,.45f);q.e(12.9f,.6f,.9f,.8f,1,.6f);q.e(11.6f,2.6f,1.2f,1.0f,1,.5f,.7f);});
  D("h13",16,16,FEIS,FEUER,[](Bild&q){q.form([](float x,float y,float&d,float&t){float X=x-7.4f,Y=y-8.2f,r=hypotf(X,Y),a=atan2f(Y,X),b=1.05f+.30f*sinf(a*3+.6f);b*=1-.95f*exp(-powf((a+1.5708f)/.62f,2));float m=5.7f;d=b-fabsf(r-m);t=.44f+.6f*ss(0,.9f*b,d);});q.s({{2.6f,5,1.2f},{4.6f,3.8f,1.4f},{6.4f,5.6f,1.5f},{7.4f,8,1.3f}},1,.45f);q.s({{12.2f,5,1.2f},{10.2f,3.8f,1.4f},{8.6f,5.6f,1.5f},{7.6f,8,1.3f}},1,.45f);for(V p:VV{{2,1.4f,1.0f},{12.6f,2.4f,1.3f},{9,1.4f,.7f},{.8f,2.4f,.6f},{14,1,.6f},{7.4f,3.2f,.6f}})q.e(p.x,p.y,p.z,p.z*.9f,1,.55f);});
  D("h15",8,16,FEIS,FEUER,[](Bild&q){q.st(5,2,2.1f,.5f,4,0,1.1f,.6f);q.st(1,3,2.2f,.55f,4,0,.8f,.36f);q.st(4,6,2.3f,.5f,4,0,1.1f,.5f);q.st(1,11,.95f,.7f,4,0,1,.8f);q.st(4,14,.95f,.7f,4,0,1,.8f);});
  D("h72",8,8,FROT,GELB,[](Bild&q){q.zack(3.5f,3.5f,4.7f,2.6f,8,.0f,1.15f,.30f);q.e(3.5f,3.5f,2.4f,2.4f,1.2f,.6f);});
  // Gras am Fuss und Wasserkringel
  for(int i=0;i<3;i++){static const char*N[]={"r8","r9","r10"};D(N[i],8,8,FROT,GRUEN,[i](Bild&q){q.k=.05f;static const float X[7]={.2f,1.5f,2.8f,4.0f,5.2f,6.4f,7.2f},Hh[3][7]={{2.4f,.6f,1.6f,-.2f,1.8f,.4f,2.0f},{1.0f,1.8f,.2f,1.6f,-.2f,1.6f,.8f},{1.4f,.2f,2.0f,.6f,1.2f,-.1f,1.8f}};for(int j=0;j<7;j++){float s=(X[j]-3.5f)*.22f+((j+i)%3-1)*.5f;q.s({{X[j]+(3.6f-X[j])*.18f,6.9f,.95f},{X[j]+s*.2f,4.2f,.85f},{X[j]+s,Hh[i][j],.22f}},(j+i)%2?1.f:.55f,.10f);}q.kontur(5,.32f);},.0f);}
  for(int i=0;i<3;i++){static const char*N[]={"w8","w9","w10"};D(N[i],8,8,FEIS,FEUER,[i](Bild&q){float o=i*.45f;q.s({{2.1f-o*.5f,-.3f,.6f},{1.2f,2.2f,1.35f},{2.0f,4.4f,1.6f},{4.4f,5.6f,1.5f},{8.4f,6.2f,1.3f}},.78f,.10f);q.s({{3.6f+o*.4f,1.2f,.4f},{4,3.0f,.8f},{6,3.9f-o*.3f,.7f},{8.4f,4.0f,.6f}},.95f,.30f);});}
  // Blaetter
  auto blatt=[](Bild&q,float x0,float y0,float x1,float y1,float b){float mx=(x0+x1)/2,my=(y0+y1)/2;q.s({{x0,y0,.25f},{mx,my,b},{x1,y1,.2f}},.95f,.25f);q.kontur(5,.7f);q.leg(GRUEN,0);q.l(x0+.4f*(x1-x0)*.3f,y0+.4f*(y1-y0)*.3f,x1-(x1-x0)*.12f,y1-(y1-y0)*.12f,.16f,.12f,0,0);q.leg({1,{{0,3,.6f}}},0,.8f);};
  ding("i2",8,8,FROT,[=](Bild&q){blatt(q,1.9f,2.2f,6.4f,5.2f,1.5f);});ding("i23",8,8,FROT,[=](Bild&q){blatt(q,1.2f,6.6f,6.9f,1.0f,2.2f);});
  // Herzteil
  ding("i0",16,16,HERZ,[](Bild&q){auto H=[&](float s,float oy,float k,float r){q.form([=](float x,float y,float&d,float&t){d=-herz(x-7.5f,y-13.6f+oy,s);t=r+(k-r)*ss(0,1.6f,d);});};H(11.7f,-.4f,1,0);q.leg(WEISS,.0f);H(9.9f,.55f,0,0);q.farb(5,1.0f);H(7.6f,1.75f,1,0);q.leg(WEISS,0);H(5.4f,2.95f,.42f,.12f);q.leg(FEUER,0);q.e(5.7f,6.9f,.75f,.6f,1,.8f,-.5f);q.leg(WEISS,0,.95f);});
  // Biene (zwei Fluegelschlaege), Apfel
  for(int i=0;i<2;i++)ding(i?"i43":"i42",8,8,BIENE,[=](Bild&q){float w=i?.1f:-.35f;q.e(4.9f,4.4f,2.3f,1.5f,.8f,.2f,.35f);q.e(1.9f,3.1f,1.45f,1.4f,.8f,.2f);q.kontur(5,.6f);for(float&d:q.D)d=-99;q.e(4.9f,4.4f,2.3f,1.5f,.8f,.2f,.35f);q.leg({2,{{.2f,2,.8f},{.7f,2,1.2f}}},0);for(float x:{4.3f,5.7f}){q.l(x+.25f,3.2f+(x-4)*.35f,x-.15f,5.4f+(x-4)*.35f,.30f,.26f,0,0);q.leg(SCHATT,0);}q.e(1.9f,3.1f,1.45f,1.4f,.8f,.2f);q.leg({3,{{.2f,7,1.f},{.45f,6,1.f},{.8f,4,1.1f}}},0);q.e(1.4f,3.1f,.32f,.45f,0,0);q.leg(SCHATT,0);
    q.e(4.6f,i?1.5f:1.9f,1.0f,1.55f,1,.4f,w+.5f);q.e(6.0f,i?1.7f:2.6f,.8f,1.4f,1,.4f,w+1.0f);q.kontur(5,.32f);q.leg({2,{{.4f,1,.86f},{.8f,1,1.f}}},0);});
  ding("i5",16,16,HERZ,[](Bild&q){auto K=[&]{q.k=1.0f;q.e(5.2f,8.6f,4.0f,5.0f,.34f,.10f,.10f);q.e(9.6f,8.6f,4.0f,5.0f,.34f,.10f,-.10f);};K();q.kontur(5,.7f);q.k=.5f;q.e(10.0f,7.4f,2.6f,3.4f,.58f,.2f);q.e(10.4f,6.4f,1.2f,1.5f,1.05f,.55f);q.ton({{7.4f,2.6f,.6f},{7.4f,5,.5f}},.05f);q.leg(FEUER,0);q.s({{7.3f,5,.42f},{7.5f,3,.45f},{8.4f,.9f,.6f}},.9f,.2f);q.kontur(5,.55f);q.leg({2,{{.2f,3,.9f},{.8f,4,1.f}}},0);});
  // liegender Stern
  D("i93",8,8,FEIS,FEUER,[](Bild&q){q.s({{0,4,.35f},{4,4,.75f},{9,4,1.5f}},1.1f,.5f);q.l(6.8f,1.6f,7.6f,4,.35f,1,1,.5f);q.l(6.8f,6.4f,7.6f,4,.35f,1,1,.5f);});
  // Strudel
  ding("i14",16,16,FEIS,[](Bild&q){wirbel(q,7.5f,7.5f,8.0f,2,3.1f,.95f,.4f);});ding("k0",32,32,FEIS,[](Bild&q){wirbel(q,15.5f,15.7f,14.6f,3,4.1f,1.7f,.9f);for(V p:VV{{29.8f,17.6f,.8f},{26.6f,27.2f,1.0f},{2.0f,24.4f,.8f},{27.4f,4.4f,.8f}})q.e(p.x,p.y,p.z,p.z,.8f,.4f);q.leg(FEUER);});ding("p8",8,8,FEIS,[](Bild&q){wirbel(q,3.5f,3.5f,3.95f,2,2.2f,.4f,.8f);});
  // 012: Eisenkugel, Platzen, kleine Kugeln, Laubkugel
  auto ku=[](Bild&q,float x,float y,float r){q.e(x,y,r,r,.62f,.08f);q.kontur(5,std::min(.8f,r*.4f));q.leg(METALL,0);q.e(x-r*.12f,y-r*.14f,r*.78f,r*.76f,.70f,.40f);q.leg(METALL,0,.55f);q.e(x-r*.33f,y-r*.36f,r*.32f,r*.28f,1,.75f);q.leg(METALL,0);};
  ding("m4",16,16,EISEN,[=](Bild&q){q.e(7.5f,12.5f,4.1f,2.05f,0,0);q.leg(SCHATT,0);ku(q,7.5f,5.4f,3.35f);});
  // Viertel, 4-fach gespiegelt mit 16 und mit 8 Punkten Abstand: Kreis um den Punkt 4,4 vom Innenrand, bei 8 Punkten Abstand decken sich alle vier
  ding("p6",16,16,EISEN,[=](Bild&q){const float M=11.5f;for(int i=0;i<12;i++){float a=(15+30*i)*.0174533f,r=i%3==1?10.4f:8.5f;q.l(M+5*cosf(a),M+5*sinf(a),M+r*cosf(a),M+r*sinf(a),1.7f,.3f,.5f,.05f);}
    q.form([=](float x,float y,float&d,float&t){float a=atan2f(y-M,x-M);d=7.0f+.35f*cosf(12*a+3.14159f)*-1-hypotf(x-M,y-M);t=cl(.1f+d/1.35f,0,1);});
    q.kontur(5,.7f);q.leg(METALL,.2f);ku(q,2.4f,3.2f,1.7f);ku(q,1.6f,10.2f,1.35f);ku(q,11.4f,1.2f,.95f);q.st(5.2f,1.4f,1.0f,.5f,4,0,1,.7f);q.leg(METALL,0);});
  ding("p12",8,8,EISEN,[=](Bild&q){ku(q,1.9f,2.0f,1.65f);ku(q,5,5,.85f);});
  ding("p83",8,8,FROT,[](Bild&q){q.e(3.5f,3.5f,3.3f,3.3f,.75f,.12f);q.kontur(5,.65f);q.leg(GRUEN,0);q.e(2.4f,2.3f,1.3f,.9f,1,.5f,-.6f);q.leg(GRUEN,0,.9f);for(V p:VV{{5,3,.4f},{3.4f,4.8f,.45f},{5,5.2f,.3f}}){q.l(p.x-.6f,p.y+.4f,p.x+.6f,p.y-.4f,p.z*.5f,p.z*.4f,0,0);q.leg({1,{{0,5,1}}},0,.7f);}});
  // 037: Plasmakugeln
  auto pk=[](Bild&q,float x,float y,float r,int n,float R,float f){for(int i=0;i<n;i++){float a=i*6.2832f/n+f,l=R*(i%3==0?1.f:i%3==1?.90f:.96f);q.l(x+r*.75f*cosf(a),y+r*.75f*sinf(a),x+l*cosf(a),y+l*sinf(a),.95f,.22f,.95f,.55f);}q.leg({3,{{.1f,2,1.f},{.55f,6,1.f},{.95f,1,1.f}}},.3f);q.e(x,y,r,r,.58f,.05f);q.leg(PL,.2f);q.e(x-r*.12f,y-r*.15f,r*.72f,r*.70f,.80f,.45f);q.leg(PL,0,.75f);q.e(x-r*.32f,y-r*.36f,r*.30f,r*.26f,1,.7f);q.leg(WEISS,.0f);};
  ding("l6",16,16,PLAS,[=](Bild&q){pk(q,7.5f,7.6f,6.0f,16,8.2f,.12f);});ding("l8",16,16,PLAS,[=](Bild&q){pk(q,7.4f,7.6f,4.1f,8,7.6f,-.05f);});
  // 029: Blitzwesen, Funkenkette, Kreuz, Blitz
  auto GB=Ramp{3,{{.10f,7,1.f},{.45f,6,1.f},{.95f,1,1.f}}};
  ding("j12",16,16,FROT,[=](Bild&q){q.s({{7,.8f,.2f},{7,5,1.5f},{7,9,1.7f},{7,14.3f,.2f}},1,1);for(float g:{-1.f,1.f}){q.s({{7+g*1.5f,7,1.6f},{7+g*4,8.6f,1.7f},{7+g*5.9f,10.2f,.7f},{7+g*6,11.4f,.2f}},1,1);q.l(7+g*4,8,7+g*4,3.6f,1.3f,.3f,1,1);q.l(7+g*4,9,7+g*3.8f,12.6f,1.3f,.25f,1,1);}q.leg(WEISS,.3f);
    q.s({{7,2.6f,.2f},{7,5,1.0f},{7,9,1.1f},{7,12.4f,.2f}},.62f,.35f);for(float g:{-1.f,1.f})q.s({{7+g*1.2f,7.2f,1.0f},{7+g*3.4f,8.7f,1.0f},{7+g*5,10,.3f}},.62f,.35f);q.leg(GB,0);for(float g:{-1.f,1.f})q.l(7+g*.95f,7.7f,7+g*2.3f,6.4f,.62f,.45f,0,0);q.leg(SCHATT,0);});
  D("j62",16,16,FROT,GB,[](Bild&q){q.s({{-2,7.6f,1.2f},{0,7,1.3f},{2.6f,8.6f,1.3f},{5,6.6f,1.1f},{7.6f,8.6f,1.0f},{10,6.4f,1.0f},{12.4f,8.2f,1.1f},{14,7.6f,1.3f},{16,7,1.3f},{18.6f,8.6f,1.2f}},1.05f,.42f,false);q.l(2.6f,8.4f,4.4f,10.6f,.8f,.25f,.9f,.4f);q.l(5,6.6f,3.4f,4.6f,.8f,.25f,.9f,.4f);q.l(7.6f,8.6f,9.4f,10.4f,.8f,.25f,.9f,.4f);q.l(10,6.4f,8.4f,4.2f,.8f,.25f,.9f,.4f);q.l(12.4f,8.2f,13.8f,10.2f,.8f,.25f,.9f,.4f);for(V p:VV{{3,3,1.3f},{9,2.4f,1.1f},{12.6f,4.4f,1.0f},{5,12,1.0f},{11.4f,12.6f,1.2f},{6,13,.9f}})q.st(p.x,p.y,p.z,.5f,4,0,.8f,.45f);},.35f);
  ding("j82",16,16,FROT,[=](Bild&q){q.s({{7,.2f,.2f},{7,4.6f,1.1f},{7,10,1.1f},{7,14.8f,.2f}},1,1);q.leg(WEISS,.3f);for(float g:{-1.f,1.f})q.s({{7+g*7.0f,2.0f,.25f},{7+g*6.4f,6,1.1f},{7+g*4,7.4f,2.2f},{7+g*1.4f,7,2.6f}},.62f,.34f);for(float g:{-1.f,1.f}){q.l(7+g*5,7.6f,7+g*6.8f,10.4f,1.0f,.25f,.5f,.4f);q.l(7+g*2.8f,8.2f,7+g*4,10.8f,1.1f,.25f,.5f,.4f);}q.s({{7,1.6f,.3f},{7,5,1.6f},{7,9,1.7f},{7,13.2f,.3f}},.62f,.34f);q.leg(GB,.3f);q.s({{7,2.8f,.2f},{7,6,1.15f},{7,9,1.15f},{7,12,.2f}},.06f,.36f);q.leg(FEUER,0);for(float g:{-1.f,1.f})q.l(7+g*1.0f,7.4f,7+g*1.9f,6.3f,.5f,.4f,1,1);q.leg(WEISS,0);});
  D("j15",8,8,FROT,GELB,[](Bild&q){q.zack(3.6f,3.5f,.01f,.01f,3,0);q.s({{5.6f,-.6f,.35f},{2.6f,3,1.0f},{5.4f,3.9f,1.0f},{1.8f,7.8f,.3f}},.85f,.1f,false);},.35f);
  ding("j42",16,16,FROT,[](Bild&q){q.e(16.0f,7.5f,12.6f,7.1f,0,0);q.leg(SCHATT,0);});
  // 000: Schwertstrahl, Funkenkreuz, Zauberstaebe von vorn und quer, kleine Schatten
  Ramp ST={2,{{.12f,1,1.f},{.85f,2,1.05f}}};
  D("s14",8,8,STRAHL,ST,[](Bild&q){q.l(-1,3,9,3,.62f,.62f,.0f,.0f);},.3f);
  D("s15",8,8,STRAHL,ST,[](Bild&q){q.s({{2.4f,-1.4f,1.7f},{3.6f,3,1.6f},{6.8f,9,1.6f}},1.1f,.1f);},.3f);D("s143",8,8,STRAHL,ST,[](Bild&q){q.s({{-1.4f,.4f,1.5f},{3.2f,3.8f,1.6f},{7.8f,8.6f,1.6f}},1.1f,.1f);},.3f);D("s153",8,8,STRAHL,ST,[](Bild&q){q.s({{-1.4f,2,1.5f},{3.6f,4.2f,1.5f},{9,6.8f,1.5f}},1.1f,.1f);},.3f);
  Ramp SI={3,{{.10f,7,1.f},{.5f,6,1.f},{1.f,1,1.f}}};
  D("s7",8,8,ROT,SI,[](Bild&q){q.kreuz(4,3,3.6f,1.45f,1.05f,.785f,.62f,.06f);});D("s71",8,8,ROT,SI,[](Bild&q){q.kreuz(4,4,3.6f,1.45f,1.05f,.785f,.62f,.06f);});
  auto orb=[](Bild&q,float x,float y,float r){q.e(x,y,r,r,.60f,.05f);q.kontur(5,.45f);q.leg(ORB,0);q.e(x-r*.3f,y-r*.34f,r*.34f,r*.3f,1,.7f);q.leg(WEISS,0);};
  ding("s3",8,8,ROT,[=](Bild&q){for(int i=0;i<4;i++){float a=.785f+i*1.5708f;q.l(3.5f+1.6f*cosf(a),3.6f+1.6f*sinf(a),3.5f+3.8f*cosf(a),3.6f+3.8f*sinf(a),1.1f,.5f,1,.4f);}q.kontur(5,.55f);q.leg(WEISS,0);orb(q,3.5f,3.6f,2.1f);});
  ding("s31",8,8,ROT,[=](Bild&q){q.l(2.6f,7.2f,2.0f,4.6f,1.0f,.6f,1,.4f);q.l(4.6f,7.2f,5.2f,4.6f,1.0f,.6f,1,.4f);q.s({{1.4f,6.4f,1},{5.8f,6.4f,1}},1,.4f);q.kontur(5,.55f);q.leg(WEISS,0);orb(q,3.6f,3.7f,1.9f);});
  ding("s5",8,8,ROT,[=](Bild&q){q.l(1,3.5f,2.6f,1.9f,1.3f,.6f,1,.4f);q.l(1,3.5f,2.6f,5.1f,1.3f,.6f,1,.4f);q.kontur(5,.55f);q.leg(WEISS,0);orb(q,4.2f,3.5f,2.0f);});
  ding("s51",8,8,ROT,[](Bild&q){q.l(2.3f,3.5f,9.5f,3.5f,1.35f,1.35f,1,.35f);q.kontur(5,.7f);q.leg({2,{{.3f,1,.8f},{.9f,1,1.f}}},0);});
  ding("s8",8,8,ROT,[](Bild&q){q.e(6.6f,3.5f,3.1f,1.9f,0,0);q.leg(SCHATT,0);});ding("s83",8,8,ROT,[](Bild&q){q.e(3.5f,3.5f,3.1f,1.6f,0,0);q.leg(SCHATT,0);});
  alle(v[1]);}
