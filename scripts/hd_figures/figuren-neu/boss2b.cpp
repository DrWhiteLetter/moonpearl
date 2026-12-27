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
static const Stoff SW[]={{5,5,0,0,1,1,0},{6,1,.0f,.95f,.66f,1.03f,0},{7,6,.0f,.75f,.7f,1.03f,0},{3,4,.3f,1,.75f,1.25f,1},{5,2,.1f,.75f,.8f,1,0},{3,4,.0f,.5f,.7f,1.2f,1}};
// Gewand im Kasten 32x32, Mitte x=0. weht: Schwung des Saums. Nahe der Mitte bleibt alles waagrecht gleich, weil das Spiel die Haelften uebereinanderschiebt
static float fetzen(float w,float weht){float z=fabsf(fmodf(w+1.6f+.5f*weht,3.4f)-1.7f)/1.7f;return ss(4.2f,7.0f,w)*(z*2.0f-1.0f);}
static Tr gewand(V p,float weht){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float y=p.y,w=s.x;
  float to=kette(s,{{0,10.8f,0},{0,17.0f,0}},{6.7f,6.9f},1.f);
  float ar=kegel(s,{4.5f,9.6f,.2f},{12.4f,4.7f,1.0f},4.4f,3.2f);V ax=norm({6.6f,-4.4f,.8f});float al=dot(s-V{12.7f,4.5f,1.0f},ax);ar=std::max(ar,al);float hohl=std::max(kegel(s,{6.0f,8.4f,.2f},{13.4f,4.1f,1.1f},2.2f,2.45f),-1.6f-al);
  float un=ss(17,29,y);float R=mixf(6.6f,12.6f,powf(ss(12.5f,25,y),.8f))-1.1f*ss(25,31,y)+weht*un*ss(3,9,w);float fa=(.60f*cosf(w*1.25f)+.22f*cosf(w*2.9f+weht))*ss(14,25,y)*ss(.5f,6,w);
  float ro=(sqrtf(p.x*p.x+p.z*p.z*1.6f)-R-fa)*.62f;float hem=29.2f-.045f*w*w*.35f+1.1f*fetzen(w,weht);ro=std::max(ro,std::max(12.f-y,(y-hem)*.7f));
  float k=smin(smin(to,ar,4.2f),ro,2.6f);
  // Zugfalten: von den Aermeln schraeg in die Mitte, in der Mitte durchhaengende Boegen
  k+=.20f*sinf((y-.42f*w+.02f*w*w)*1.75f)*ss(13,10,w)*ss(6,8,y)*ss(18,12,y);
  k=std::max(k,-hohl);u(t,k,G_TUCH);u(t,std::max(hohl,al+1.2f)+.05f,G_INNEN);
  u(t,std::max(ro-.16f,(hem-2.2f+.5f*fetzen(w,weht)-y)*.7f),G_SAUM);
  V c{12.4f,4.7f,1.0f};u(t,ring(s,c-ax*.1f,ax,3.05f,.55f),G_SAUM);u(t,ring(s,c-ax*1.2f,ax,3.25f,.32f),G_GOLD);
  // Kragenwulst
  u(t,kette(s,{{0,4.9f,6.0f},{4.9f,4.9f,5.2f},{6.9f,3.4f,2.8f}},{1.3f,1.3f,.8f},.4f),G_SAUM);
  return t;}
// Zusammengesunkenes Gewand im Kasten 32x16
static Tr haufen(V p,float h,float bx){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float w=s.x,y=p.y;
  float k=ell(p-V{0,14.6f,0},{bx,h,8.0f});k=smin(k,kette(s,{{4,10.5f,4},{10.0f,11.0f,2.4f},{14.6f,9.2f,.6f}},{3.0f,2.2f,.15f},1.2f),2.0f);if(h>10)k=smin(k,kette(s,{{4,7,2},{9.5f,5.4f,1},{13.8f,2.0f,.5f}},{3.4f,2.4f,.15f},1.2f),1.6f);
  k+=(.40f*sinf((y+.5f*w)*1.35f)+.2f*sinf(w*1.8f-y*.6f))*ss(1,6,w);float hem=14.4f-.012f*w*w+.7f*fetzen(w,0);k=std::max(k,(y-hem)*.7f);u(t,k,G_TUCH);
  u(t,std::max(k-.16f,(hem-1.6f-y)*.7f),G_SAUM);return t;}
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
  {Figur F;F.pal=PW;F.st=SW;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==G_TUCH){float w=fabsf(p.x);ueber(q,6,1,.12f,mixf(.8f,1.03f,k),.80f*ss(4.5f,10.5f,w+(g?0:1.6f*ss(20,25,p.y)+1.3f*sinf(p.y*1.1f))));ueber(q,7,6,.45f,1.0f,.55f*ss(.52f,.12f,k));ueber(q,7,2,.25f,1.f,.45f*ss(.22f,.0f,k));if(!g)ueber(q,6,7,.25f,1.f,.7f*ss(.2f,-.9f,cosf(w*1.25f))*ss(15,24,p.y)*ss(.5f,6,w));}};
   for(int i=0;i<3;i++)teil(F,"G"+std::to_string(i),32,32,16,0,0,MITTE,[=](V p){return gewand(p,(i-1)*.8f);});
   teil(F,"H0",32,16,16,0,1,MITTE,[](V p){return haufen(p,8.4f,12.f);});teil(F,"H1",32,16,16,0,1,MITTE,[](V p){return haufen(p,13.4f,10.5f);});
   alle(F,v[1]);}}
