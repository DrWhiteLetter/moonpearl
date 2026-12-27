// Kholdstare (Wolke, Auge, Eisbrocken) und Vitreous (grosses Auge, kleine Augen)
#include "boss2_form.h"
static const float PK[16][3]={{0},{255,255,255},{230,139,180},{115,156,197},{164,205,255},{0,0,0},{255,205,255},{246,164,222}};
static const float PV[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
enum{K_NIX,K_WOLKE,K_AUGE,K_LID,K_EIS,K_KERN};
static const Stoff SK[]={{5,5,0,0,1,1,0},{7,1,.0f,.92f,.80f,1.03f,0},{4,1,.35f,1,.7f,1.03f,1},{2,7,.1f,.9f,.62f,1.05f,.4f},{4,1,.0f,.85f,.70f,1.04f,1},{4,1,.0f,.6f,.7f,1.0f,.5f}};
static Tr wolke(V p,float g,float dreh){Tr t{1e9f,0};p=p*(1/g);float k=ell(p,{10.5f,10.5f,7.0f});
  // Ballen genau auf den Achsen, damit die uebereinandergeschobenen Viertel des Spiels nicht versetzt wirken
  for(int i=0;i<12;i++){float a=i*6.2831853f/12,r=i%3?11.3f+.4f*sinf(i*2.4f+dreh*9):10.4f,q=i%3?3.55f+.35f*sinf(i*1.7f+1+dreh*9):4.35f;V m{r*cosf(a),r*sinf(a),i%3?-.8f:.3f},tn{-sinf(a),cosf(a),0};if(i%3)k=smin(k,len(p-m)-q,.45f);else k=smin(k,kegel(p,m*1.02f-tn*1.3f,m*1.02f+tn*1.3f,3.7f,3.7f),.45f);}
  for(int i=0;i<8;i++){float a=(i+.5f)*6.2831853f/8,r=6.7f+.5f*sinf(i*1.9f+dreh*9),q=3.55f+.4f*sinf(i*2.3f+dreh*9);k=smin(k,len(p-V{r*cosf(a),r*sinf(a),4.3f})-q,.5f);}
  k=smin(k,len(p-V{0,0,3.8f})-5.2f,2.4f);
  // Eiszapfen und Reif zwischen den Ballen
  u(t,k*g,K_WOLKE);for(int i=0;i<8;i++){float a=(i/2)*1.5707963f+(i%2?1.08f:.49f)+dreh*.25f;V b{8.7f*cosf(a),8.7f*sinf(a),4.6f},e{11.0f*cosf(a+.05f),11.0f*sinf(a+.05f),6.6f};u(t,kegel(p,b,e,1.05f,.10f)*g,K_EIS);}
  return t;}
static float eisball(V p,float r){float d=len(p)-r;static const V N[]={{1,0,0},{0,1,0},{0,0,1},{.707f,.707f,0},{.707f,-.707f,0},{.707f,0,.707f},{-.707f,0,.707f},{0,.707f,.707f},{0,-.707f,.707f},{.577f,.577f,.577f},{-.577f,.577f,.577f},{.577f,-.577f,.577f},{-.577f,-.577f,.577f}};float f=-1e9f;for(auto&n:N)f=std::max(f,fabsf(dot(p,n)));return std::max(d,f-r*.93f);}
enum{W_NIX,W_KUGEL,W_KLEIN};
static const Stoff SV[]={{5,5,0,0,1,1,0},{7,6,.0f,1,.70f,1.05f,1},{7,6,.0f,1,.70f,1.05f,1}};
struct Aug{float zu;float bx;};
static float winkel(float a){while(a>3.14159265f)a-=6.2831853f;while(a<-3.14159265f)a+=6.2831853f;return a;}
int main(int c,char**v){const V LN{-.45f,1.f,.75f};
  {Figur F;F.pal=PK;F.st=SK;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     if(q.m==K_WOLKE){ueber(q,2,7,.35f,1.0f,.70f*ss(.42f,.05f,k));ueber(q,6,7,.15f,1.f,.9f*ss(.97f,.60f,k)*ss(.1f,.35f,k));}
     if(q.m==K_AUGE){float bx=g==1?0:g==2?-2.4f:-2.6f,by=g==1?2.3f:g==2?2.4f:0;float X=p.x-bx,Y=p.y-by,ex=g==1?2.75f:g==2?2.55f:2.0f,ey=g==1?2.0f:g==2?2.35f:2.75f;if(g==2){float a=(X-Y)*.707f,b=(X+Y)*.707f;X=a;Y=b;ex=1.95f;ey=2.75f;}
        float r=hypotf(X/ex,Y/ey);ueber(q,7,2,.3f,1.f,.75f*ss(1.75f,1.25f,r)*0);ueber(q,5,5,0,1,ss(1.10f,.98f,r));ueber(q,3,4,cl(.5f+Y*.25f,0,1),1.12f,ss(.84f,.72f,r));ueber(q,5,5,0,1,ss(.48f,.36f,r));ueber(q,1,1,0,1,ei(p.x,p.y,bx-.75f,by-.85f,.62f,.52f));ueber(q,4,1,.5f,1.f,.9f*ei(p.x,p.y,bx+.7f,by+.8f,.36f,.3f));
        // feine rosa Aederchen am Rand
        float a=atan2f(p.y-by,p.x-bx),R=hypotf(p.x-bx,p.y-by);ueber(q,2,7,.2f,1.f,.75f*ss(.80f,.96f,cosf(a*7+.8f*sinf(R*2)))*ss(3.0f,4.2f,R));}
     if(q.m==K_EIS&&g>3){float w=.5f+.5f*sinf(dot(n,V{9.1f,6.3f,4.7f})*3);ueber(q,3,4,cl(.2f+.8f*k,0,1),mixf(.8f,1.08f,k),.85f*ss(.50f,.62f,w));ueber(q,4,1,.45f,1.f,.7f*ss(.45f,.35f,w)*ss(.2f,.3f,w));};};
   auto WO=[&](std::string n,float g,float d){teil(F,n,32,32,16,16,0,LN,[=](V p){return wolke(p,g,d);});};WO("W0",1.02f,0);WO("W1",.955f,.28f);
   for(int i=1;i<=3;i++){float cx=i==1?8.f:i==2?7.6f:8.0f,cy=i==1?8.0f:8.3f;auto in=[=](V p){return p-V{cx,cy,0};};teil(F,"A"+std::to_string(i),16,16,0,0,i,LN,[=](V p){V o=in(p);Tr t{1e9f,0};V b=i==1?V{0,1,.45f}:i==2?V{-.7f,.7f,.45f}:V{-1,0,.45f};b=norm(b);
        u(t,len(o)-5.1f,K_AUGE);float lid=std::max(len(o)-5.75f,dot(o,b)+.6f);u(t,lid,K_LID);u(t,ring(o,b*-.5f,b,5.35f,.55f),K_LID);return t;},in);}
   auto E=[&](std::string n,float r,float dr){teil(F,n,16,16,8,8,4,LN,[=](V p){Tr t{1e9f,0};V q=rz(ry(p,.35f+dr),.3f+dr);u(t,eisball(q,r),K_EIS);return t;});};E("E0",5.5f,0);E("E1",7.2f,.25f);E("E2",4.2f,.5f);
   alle(F,v[1]);}
  {Figur F;F.pal=PV;F.st=SV;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     bool kl=q.m==W_KLEIN;float S=kl?.47f:1;float x=p.x/S,y=p.y/S;int f=g-1; // 0 offen, 1 seitlich, 2 halb, 3 zu; klein: 4 zu 5 offen
     float bx=f==1?-2.6f:0,by=.6f;float zu=f==2?.5f:(f==3||f==4)?1.f:0.f;float a=atan2f(y-by,x-bx),r=hypotf(x-bx,y-by),R=hypotf(x,y);float L=mixf(.72f,1.05f,k);
     // Weisses der oberen Halbkugel, unten vom gruenen Schleim umschlossen; Lid zieht von unten zu
     float rand=y-(2.6f-1.0f*fabsf(cosf(x*.55f))-(f==2?3.6f:0)+.02f*x*x),au=ss(14.2f,13.4f,R);if(zu<1){float w=ss(.5f,-.1f,rand)*au;ueber(q,5,5,0,1,.6f*ss(1.0f,.4f,fabsf(rand))*au*ss(7,8,r));ueber(q,6,1,ss(.15f,.6f,k),mixf(.8f,1.03f,k),w);}
     // Adern
     static const float A[]={-2.92f,-2.35f,-1.85f,-1.29f,-.79f,-.22f,.62f,2.52f};for(int i=0;i<8;i++){float d=winkel(a-A[i]-.07f*sinf(r*1.1f+i)-(r>11?.05f*(r-11)*((i&1)?1:-1):0))*r;float br=(kl?.55f:.34f)*ss(7.4f,10.5f,r)+.10f;float m=ss(br+.2f,br-.12f,fabsf(d))*ss(8.2f,9.0f,r)*ss(14.4f,13.4f,R);bool un=rand>0;if(zu>=1||un)ueber(q,3,4,.05f,1.0f,.95f*m);else ueber(q,3,4,.75f,1.0f,.95f*m);
        if(!kl&&i!=2&&i!=3){float d2=winkel(a-A[i]-.10f-.055f*(r-10)-.05f*sinf(r*1.7f))*r;ueber(q,3,4,(zu>=1||un)?.05f:.7f,1.f,.85f*ss(.36f,.12f,fabsf(d2))*ss(10.2f,10.8f,r)*ss(13.8f,12.8f,R));}}
     // Iris mit Strahlen
     float ir=7.7f;ueber(q,5,2,.35f,1.f,ss(ir+.75f,ir+.35f,r));float str=.5f+.5f*sinf(a*22+2*sinf(a*5));float t=cl(r/ir,0,1);
     if(zu<1){ueber(q,7,6,cl(.15f+.95f*ss(.55f,.95f,t)-.25f*str+.25f*ss(-3,4,y),0,1),1.05f,ss(ir,ir-.4f,r));ueber(q,2,7,.35f*str,1.f,ss(5.4f,4.7f,r));}
     else{ueber(q,2,7,.35f*ss(.6f,1,t)+.25f*str,1.f,ss(ir,ir-.4f,r));}
     ueber(q,5,5,0,.75f,ss(3.6f,3.2f,r));
     ueber(q,1,1,0,1,ei(x,y,bx-2.7f,by-4.3f,kl?1.9f:1.45f,kl?1.5f:1.15f)*(zu>=1?.75f:1));ueber(q,6,1,.6f,1.f,.8f*ei(x,y,bx+2.9f,by+3.8f,.9f,.65f));
     ueber(q,1,1,0,1,cl(sp*.5f,0,.6f));};
   auto G=[&](std::string n,int g){teil(F,n,32,32,16,16,g+1,g==1?LN:MITTE,[=](V p){Tr t{1e9f,0};float d=len(V{p.x,p.y,p.z*1.15f})-15.1f;u(t,d*.87f,W_KUGEL);return t;});};for(int i=0;i<4;i++)G("V"+std::to_string(i),i);
   for(int i=0;i<2;i++)teil(F,"S"+std::to_string(i),16,16,8,8,5+i,LN,[=](V p){Tr t{1e9f,0};u(t,len(p)-7.0f,W_KLEIN);return t;});
   alle(F,v[1]);}}
