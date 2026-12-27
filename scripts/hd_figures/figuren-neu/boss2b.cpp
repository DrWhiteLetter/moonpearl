// Blind: Kopf in sieben Drehungen, Gewand (linke Haelfte, gespiegelt), Haende, zusammengesunkenes Gewand
#include "boss2_form.h"
static const float PR[16][3]={{0},{255,255,255},{148,49,24},{222,90,0},{255,172,41},{41,41,41},{238,131,106},{180,65,57}};
static const float PW[16][3]={{0},{255,255,255},{74,74,180},{222,90,32},{255,172,65},{41,41,41},{172,172,255},{123,115,238}};
enum{B_NIX,B_HAUT,B_FELL,B_OHR,B_ZAHN,B_MAUL,B_KRALLE,B_GOLD,B_FUNKE,B_NASE};
static const Stoff SR[]={{5,5,0,0,1,1,0},{7,6,.0f,.60f,.55f,1.04f,.2f},{2,7,.0f,.85f,.55f,1.05f,.15f},{3,4,.0f,.85f,.65f,1.08f,0},{4,1,.6f,1,.8f,1.03f,.6f},{5,2,.0f,.55f,.8f,1,0},{4,1,.35f,1,.75f,1.03f,.6f},{3,4,.35f,1,.75f,1.2f,1},{6,1,.35f,.75f,1.0f,1.05f,0},{5,2,.2f,.5f,.9f,1.1f,1}};
static Tr kopfB(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=ell(p-V{0,-.2f,0},{5.7f,5.3f,5.5f});k=smin(k,ell(p-V{0,2.2f,1.6f},{4.9f,3.6f,4.4f}),1.2f);
  k=smin(k,kegel(s,{.55f,-1.7f,5.0f},{4.6f,-3.4f,3.4f},.75f,.85f),.45f); // Brauen
  k=smin(k,ell(p-V{0,1.6f,5.0f},{1.9f,1.3f,1.3f}),.6f);k=smin(k,kegel(p,{0,-2.0f,4.8f},{0,1.0f,5.7f},.6f,.7f),.6f);
  // Backenbart in Zacken
  for(int i=0;i<3;i++)k=smin(k,kegel(s,{4.6f,.6f+i*1.5f,.8f},{6.7f-.5f*i,1.2f+i*1.9f,.2f-.3f*i},1.1f,.10f),.35f);
  float ma=ell(V{p.x,p.y-3.5f+.09f*p.x*p.x,p.z-4.4f},{3.9f,1.6f,2.6f});float kk=std::max(k,-ma);u(t,kk,B_HAUT);u(t,k+.55f,B_MAUL);
  u(t,kegel(s,{1.5f,2.4f,5.5f},{1.55f,4.8f,5.8f},.72f,.08f),B_ZAHN);
  u(t,ell(p-V{0,1.0f,6.2f},{.95f,.62f,.6f}),B_NASE);
  // Ohren
  V e=s-V{3.6f,-3.0f,-.3f};e=ry(e,.25f);V f{e.x,e.y,e.z*1.6f};float o=kette(f,{{0,0,0},{1.4f,-2.2f,0},{3.0f,-4.6f,.2f}},{2.2f,1.8f,.12f},.6f)*.62f;float in=kette(V{e.x,e.y,(e.z-1.0f)*1.3f},{{.3f,-.2f,0},{1.4f,-1.8f,0},{2.1f,-3.3f,.1f}},{1.1f,.95f,.1f},.5f)*.7f;float o2=std::max(o,-in);u(t,o2,B_FELL);if(in<.14f&&t.m==B_FELL&&e.z>.2f)t.m=B_OHR;
  // Maehnenstreifen ueber den Scheitel bis in den Nacken
  for(int i=0;i<2;i++){float x=i*2.4f;u(t,kette(i?s:p,{{x*.8f,-3.6f,4.2f-.5f*i},{x,-5.9f+.5f*i,1.0f},{x*.9f,-4.6f+.4f*i,-3.6f},{x*.4f,-2.2f,-5.6f}},{.35f,1.0f,.9f,.2f},.5f),B_FELL);}
  if(p.z<0)for(int i=0;i<2;i++)u(t,kegel(s,{1.2f+i*2.3f,2.6f,-4.6f+.9f*i},{1.9f+i*2.6f,5.6f-.4f*i,-4.4f+1.2f*i},1.1f,.12f),B_FELL);
  return t;}
static void stern(Tr&t,V p,float x,float y,float r){float k=1/r;V q=(p-V{x,y,1})*k;float a=fabsf(q.x),b=fabsf(q.y);float d=std::max((sqrtf(a)+sqrtf(b)-1.0f)*.55f,fabsf(q.z)-.25f);u(t,std::max(d,len(q)-1.05f)*r*.8f,B_FUNKE);}
// Hand: Arm aus der rechten unteren Ecke, vier Krallenfinger nach oben
static Tr handB(V p,int n){Tr t{1e9f,0};
  static const float T[3][5][4]={{{5.2f,8.6f,3.6f,4.8f},{8.2f,6.2f,7.6f,1.8f},{11.0f,6.2f,12.0f,2.6f},{13.0f,8.0f,14.7f,5.6f},{6.4f,11.4f,3.6f,10.0f}},
    {{6.0f,8.0f,5.2f,4.2f},{8.6f,5.6f,9.0f,1.2f},{11.2f,6.4f,12.4f,3.8f},{13.0f,8.4f,14.6f,7.0f},{6.8f,11.2f,4.4f,8.8f}},
    {{5.0f,8.8f,2.8f,6.4f},{7.6f,6.0f,6.2f,2.6f},{10.8f,5.8f,11.2f,1.7f},{13.0f,7.6f,14.7f,4.2f},{6.4f,11.8f,3.4f,11.6f}}};
  float h=ell(p-V{9.8f,10.2f,0},{4.2f,3.7f,2.7f});h=smin(h,kegel(p,{10.6f,11.5f,0},{12.7f,13.2f,-.6f},2.7f,2.0f),1.f);
  for(int i=0;i<5;i++){auto&a=T[n][i];V m{a[0],a[1],1.3f},e{a[2],a[3],2.0f},b{mixf(a[0],9.8f,.45f),mixf(a[1],10,.45f),.8f};V k=norm(e-m);h=smin(h,kette(p,{b,m,e-k*1.2f},{1.35f,1.15f,.85f},.3f),.22f);u(t,kegel(p,e-k*1.6f+V{0,0,.3f},e+k*.3f,.72f,.08f),B_KRALLE);}
  u(t,h,B_HAUT);u(t,ring(p,{12.4f,12.9f,-.4f},norm({.75f,.65f,-.1f}),2.15f,.5f),B_GOLD);
  static const float F[3][3][3]={{{2.0f,1.9f,1.7f},{4.6f,2.0f,1.2f},{2.6f,13.6f,1.6f}},{{2.0f,2.2f,1.7f},{2.2f,12.4f,1.7f},{13.2f,1.8f,1.2f}},{{2.2f,2.8f,1.1f},{14.0f,1.6f,1.1f},{3.4f,14.4f,1.2f}}};for(auto&f:F[n])stern(t,p,f[0],f[1],f[2]);
  return t;}
enum{G_NIX,G_TUCH,G_SAUM,G_GOLD,G_INNEN,G_STEIN};
static const Stoff SW[]={{5,5,0,0,1,1,0},{6,1,.10f,.82f,.72f,1.02f,0},{7,6,.0f,.75f,.7f,1.03f,0},{3,4,.3f,1,.75f,1.25f,1},{5,2,.1f,.75f,.8f,1,0},{3,4,.0f,.5f,.7f,1.2f,1}};
// Gewand im Kasten 32x32, Mitte x=0. Das Spiel schiebt die Haelften beim Drehen um 4, 6 oder 7 Punkte uebereinander: an der Kante trifft
// Abstand w=0 der einen Haelfte auf w=4, 6 oder 7 der anderen. Darum ist die Form bis GL gleichbleibend, und die senkrechten Falten liegen
// so, dass sie bei w = 0, 4, 6 und 7 verschwinden. weht: Schwung des Saums, wirkt nur aussen.
static const float GL=7.1f;
static float wulst(float w,float m,float h){float a=fabsf(w-m)/h;return a<1?.5f+.5f*cosf(a*3.14159265f):0;}
static float falten(float w){return wulst(w,2.0f,1.9f)+.75f*wulst(w,5.0f,.95f);}
static float aussen(float w){float x=w-GL;return x>0?(.5f-.5f*cosf(x*2.1f))*ss(0,1.4f,x):0;}
static float fetzen(float w,float weht){return -ss(GL,GL+1.2f,w)*(1.1f*fabsf(sinf((w-GL)*1.15f+.35f*weht))-.35f);}
static Tr gewand(V p,float weht){Tr t{1e9f,0};float w=fabsf(p.x),y=p.y;V s{std::max(w,GL),p.y,p.z};float x=s.x-GL;
  auto rohr=[&](float r,float z){return(sqrtf(x*x+p.z*p.z*z)-r);};
  float to=std::max(rohr(mixf(3.7f,3.2f,ss(9,16,y)),1.0f)*.9f,std::max(6.6f-y,y-25.f));
  float ar=kegel(s,{8.0f,9.8f,.0f},{12.4f,4.7f,1.0f},3.7f,3.2f);V ax=norm({6.0f,-4.9f,.8f});float al=dot(s-V{12.7f,4.5f,1.0f},ax);ar=std::max(ar,al);float hohl=std::max(kegel(s,{8.5f,8.0f,.2f},{13.4f,4.1f,1.1f},2.2f,2.45f),-1.6f-al);
  float un=ss(20,29,y);float R=mixf(3.2f,5.3f,powf(ss(14.f,25,y),.9f))-.7f*ss(26,31,y)+weht*un*ss(GL,GL+3,w);
  float ro=rohr(R+.5f*aussen(w)*un,.8f)*.72f;float hem=28.9f-fetzen(w,weht)-.12f*x;ro=std::max(ro,std::max(13.f-y,(y-hem)*.55f));
  float k=smin(smin(to,ar,2.6f),ro,2.2f);
  k-=.42f*falten(w)*ss(12.5f,21,y);
  // Zugfalten nur an Aermel und Achsel
  k+=.22f*sinf((y-.55f*x)*1.9f)*ss(.3f,2.2f,x)*ss(5.5f,4.0f,x)*ss(7,9,y)*ss(17,13,y);
  k=std::max(k*.86f,-hohl);u(t,k,G_TUCH);u(t,std::max(hohl,al+1.2f)+.05f,G_INNEN);
  u(t,std::max(ro-.42f*falten(w)*.72f-.16f,(hem-1.7f-y)*.55f),G_SAUM);
  V c{12.4f,4.7f,1.0f};u(t,ring(s,c-ax*.1f,ax,3.05f,.55f),G_SAUM);u(t,ring(s,c-ax*1.2f,ax,3.25f,.32f),G_GOLD);
  // Halsborte: in der Mitte waagrecht, aussen hoch zur Schulter
  u(t,kette(s,{{0,7.5f,3.9f},{GL+.2f,7.5f,3.9f},{GL+1.9f,6.1f,3.7f},{GL+2.8f,4.2f,2.2f}},{1.05f,1.05f,.95f,.7f},.5f),G_SAUM);
  u(t,kette(s,{{0,8.9f,4.5f},{GL+.5f,8.9f,4.5f},{GL+2.8f,7.2f,4.6f}},{.34f,.34f,.28f},.3f),G_GOLD);
  return t;}
// Zusammengesunkenes Gewand im Kasten 32x16. oben > 0: laeuft oben als Rest des Gewands weiter, das im Spiel davor liegt
static Tr haufen(V p,float h,float bx,bool hoch){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float w=s.x,y=p.y;
  float k=ell(p-V{0,14.6f,0},{bx,h,8.0f});k=smin(k,kette(s,{{4,11.5f,4},{10.0f,12.0f,2.4f},{13.6f,12.0f,.6f}},{3.0f,2.4f,1.2f},1.2f),2.0f);
  if(hoch){k=smin(k,kette(s,{{0,5.6f,1.5f},{8.3f,6.0f,1.5f}},{4.6f,4.4f},.5f),2.0f);k=smin(k,kette(s,{{5,6.5f,2},{10.2f,6.6f,1.6f},{12.3f,9.2f,1.2f}},{3.2f,2.5f,1.7f},1.0f),1.0f);} // zusammengefallene Aermel
  k+=.22f*sinf(w*1.8f-y*.9f)*ss(6.5f,9,w);k-=.45f*falten(w)*ss(4,10,y);
  float hem=14.5f-.010f*w*w-.8f*fetzen(w,0);hem=std::min(hem,15.2f)+.5f*wulst(w,2.f,1.9f);k=std::max(k*.85f,(y-hem)*.55f);u(t,k,G_TUCH);
  u(t,std::max(k-.16f,(hem-1.5f-y)*.55f),G_SAUM);return t;}
int main(int c,char**v){const V LN{-.45f,1.f,.75f};
  {Figur F;F.pal=PR;F.st=SR;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     if(q.m==B_HAUT&&!g)ueber(q,7,2,.8f,.95f,.5f*ss(.5f,.15f,k));
     if(g&&q.m==B_HAUT){ueber(q,2,7,.3f,.95f,.55f*ss(.5f,.12f,k));
       if(p.z>2)for(int s=-1;s<=1;s+=2){float X=p.x*s-2.35f,Y=p.y+1.35f+.58f*X;float a=ei(X,Y,0,.1f,1.75f,1.3f)*ss(-.80f,-.5f,Y);ueber(q,5,5,0,.8f,ss(1.3f,1.02f,hypotf(X/1.7f,(Y-.05f)/1.25f)));ueber(q,1,4,.0f,1.04f,a);ueber(q,3,4,.3f,1.1f,.45f*a*ss(.6f,1.3f,Y));ueber(q,5,5,0,.7f,a*ei(X,Y,-.45f,.10f,.30f,.62f,.15f));}}
     if(q.m==B_FELL)ueber(q,7,6,.4f,1.05f,.4f*k*ss(.3f,.9f,sinf(p.x*5+p.z*2)));};
   static const float Y[7]={0,-.42f,-.85f,-1.30f,-1.90f,-2.50f,3.14159265f};
   for(int i=0;i<7;i++){float s=.98f,w=Y[i];auto in=[=](V p){return ry(p*(1/s),-w);};teil(F,"K"+std::to_string(i),16,16,8,8.9f,1,i%6?LN:MITTE,[=](V p){Tr t=kopfB(in(p));t.d*=s;return t;},in);}
   for(int i=0;i<3;i++)teil(F,"D"+std::to_string(i),16,16,0,0,0,LN,[=](V p){return handB(p,i);});
   alle(F,v[1]);}
  {Figur F;F.pal=PW;F.st=SW;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==G_TUCH||q.m==G_SAUM){float w=fabsf(p.x),y=p.y;bool st=q.m==G_SAUM;float un=g?ss(2,7,y):ss(12.5f,20,y);
       if(!st){ueber(q,7,6,.55f,1.0f,.60f*ss(.60f,.12f,k));ueber(q,7,2,.25f,1.f,.45f*ss(.22f,.0f,k));if(!g)ueber(q,6,7,.25f,1.f,.45f*ss(13.0f,9.5f,y)*ss(8.2f,9.0f,y));} // Schatten unter der Borte
       // Faltentaeler: feine Striche, die nach oben auslaufen; keiner liegt auf w = 0, 4, 6 oder 7
       auto tal=[&](float m,float b,float y0,float st){return st*ss(b,b*.15f,fabsf(w-m))*(g?ss(y0-13+(g==2?3.5f:0),y0-7+(g==2?3.5f:0),y):ss(y0,y0+6,y));};
       float f=std::max(std::max(tal(.95f,.55f,17,.75f),tal(3.05f,.60f,13.5f,.95f)),std::max(tal(5.05f,.60f,15.5f,.90f),std::max(tal(8.3f,.7f,16,.9f),tal(10.3f,.6f,19,.8f))));
       if(st)ueber(q,2,7,.45f,1.f,.6f*f);else{ueber(q,6,7,.45f,1.0f,.9f*f);ueber(q,1,1,0,1.03f,.75f*un*wulst(w,2.0f,.9f));}}};
   for(int i=0;i<3;i++)teil(F,"G"+std::to_string(i),32,32,16,0,0,MITTE,[=](V p){return gewand(p,(i-1)*.8f);});
   teil(F,"H0",32,16,16,0,1,MITTE,[](V p){return haufen(p,8.4f,12.f,false);});teil(F,"H1",32,16,16,0,2,MITTE,[](V p){return haufen(p,13.4f,10.5f,true);});
   alle(F,v[1]);}}
