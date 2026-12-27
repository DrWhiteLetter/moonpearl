// Bogen 070: geschlossener Helm mit Hoernern und Rossschweif (Schwertkaempfer, Speerwerfer, Bombenwerfer, Kugelwache), Rumpf mit erhobenem Arm, einzelne Hand
#include "wachen2_g.h"
static float busch(V p){ // Rossschweif: Tuelle vorn oben, ueber den Kamm nach hinten, faellt in den Nacken
  static const V K[]={{0,5.0f,3.6f},{0,6.55f,1.2f},{0,6.2f,-2.2f},{0,4.6f,-5.2f},{0,1.2f,-6.7f},{0,-2.6f,-6.5f},{0,-4.6f,-7.3f}};static const float R[]={.9f,1.5f,1.6f,1.85f,2.0f,1.65f,.35f};
  float d=1e9f;for(int i=0;i<6;i++)d=smin(d,kegel(p,K[i],K[i+1],R[i],R[i+1]),.5f);
  d=smin(d,kegel(p,{0,1.0f,-6.6f},{0,-3.2f,-5.6f},1.3f,.25f),.3f);
  float w=atan2f(p.y+1,-p.z);return d+.10f*sinf(p.x*7+1.5f*sinf(w*3));}
static Tr kopfB(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float he=smin(ell(p-V{0,.2f,-.2f},{5.35f,5.5f,5.45f}),ell(p-V{0,-3.4f,.9f},{4.3f,2.7f,4.3f}),1.6f);
  float oben=-1.75f+.34f*s.x,unten=-3.75f+.05f*s.x*s.x;float sl=std::max(std::max(p.y-oben,unten-p.y),std::max(1.0f-p.z,s.x-4.6f));
  float h2=std::max(he,-std::max(sl,-(he+.9f)));u(t,h2,W_HELM);u(t,he+.75f,X_SCHLITZ);
  // Visierkante, Nasensteg, Kinnplatte, Halsrand
  u(t,std::max(std::max(he-.38f,fabsf(p.y-oben-.42f)-.42f),std::max(.4f-p.z,s.x-5.4f))*.85f,W_RAND);
  u(t,std::max(std::max(he-.30f,fabsf(p.y-unten+.30f)-.30f),std::max(1.0f-p.z,s.x-4.7f))*.85f,W_RAND);
  u(t,std::max(std::max(he-.34f,fabsf(p.x)-.36f),std::max(1.0f-p.z,p.y+3.2f))*.85f,W_RAND);
  u(t,std::max(he-.28f,fabsf(p.y+5.2f+.12f*p.z)-.40f)*.85f,W_GOLD);
  // Schlaefenscheibe mit Horn
  V h=s-V{4.9f,.9f,.2f};u(t,ell(h,{.85f,1.75f,1.75f}),W_RAND);u(t,ell(h-V{.35f,0,0},{1.05f,1.15f,1.15f}),W_GOLD);
  float ho=smin(kegel(h,{.4f,.1f,0},{1.9f,1.3f,.2f},1.05f,.85f),kegel(h,{1.9f,1.3f,.2f},{1.75f,5.2f,.8f},.85f,.10f),.6f);u(t,ho,W_HORN);
  u(t,kegel(p,{0,3.5f,4.5f},{0,4.7f,3.9f},.95f,1.15f),W_RAND);u(t,busch(p),X_BUSCH);
  for(float y:{2.6f})for(float z:{3.9f,-3.9f})u(t,len(s-V{2.9f,y,z})-.34f,W_GOLD);
  return t;}
int main(int c,char**v){Figur F;F.pal=PAL;auto S=stoffe();F.st=S.data();
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){dekoW(q,p,ges,k);
    if(q.m==X_SCHLITZ)for(int s=-1;s<=1;s+=2){float X=(p.x-s*2.0f)*s,Y=p.y+2.35f,ob=.10f+.45f*X,a=ei(X,Y,0,0,1.25f,.85f)*ss(.08f,-.08f,Y-ob);ueber(q,1,1,0,1.05f,a);ueber(q,5,5,0,1,ei(X,Y,-.35f,-.22f,.38f,.42f)*a);}
    if(q.m==X_BUSCH){float st=sinf(p.x*9+2.f*sinf(p.y*.5f+p.z*.4f));ueber(q,3,5,.35f,.8f,.55f*ss(.45f,.95f,st));ueber(q,4,1,.35f,1.1f,.6f*ss(-.6f,-.98f,st)*k);}
    if(q.m==W_HELM&&ges==1&&p.z>1&&p.y<-4.0f&&p.y>-5.0f)ueber(q,5,5,0,.9f,ss(.24f,.12f,fabsf(fabsf(fabsf(p.x)-1.5f)-.45f))*ss(.45f,.3f,fabsf(p.y+4.5f)));};
  kopfDazu(F,"K0",kopfB,0,0);kopfDazu(F,"K1",kopfB,QS,-.9f);kopfDazu(F,"K2",kopfB,HI,0);
  V hl{-5.4f,3.9f,3.0f},hr{5.4f,3.9f,3.0f},f0{-1.9f,0,.2f},f1{1.9f,0,.2f};
  Arm dl{hl},dr{hr},hol{{-7.6f,13.0f,.4f},{-1,-.4f,-.2f},true},hor{{7.6f,13.0f,.4f},{1,-.4f,-.2f},true};
  rumpf(F,"V1r",{0,dl,hor,f0,f1},0,24);
  rumpf(F,"V0l",{0,hol,dr,{-1.9f,.1f,1.5f},{1.9f,.5f,-1.0f}},0,24);rumpf(F,"V0r",{0,dl,hor,{-1.9f,.1f,1.5f},{1.9f,.5f,-1.0f}},0,24);
  // Rueckansicht: rechte Modellseite liegt links im Bild
  Arm bl{{-5.9f,9.4f,3.2f}},br{{5.9f,9.4f,3.2f}};
  rumpf(F,"H1l",{HI,bl,hor,f0,f1},0,24);rumpf(F,"H0l",{HI,bl,hor,f0,f1},0,24);rumpf(F,"H0r",{HI,hol,br,f0,f1},0,24);
  // Seite: linker Arm haelt den Gurt, rechter Arm (zum Betrachter) erhoben
  Arm sl{{-4.2f,5.6f,4.6f}},so{{3.6f,12.3f,3.3f},{.25f,-1,.55f},true};
  rumpf(F,"S0",{QS,sl,so,{-1.5f,.1f,.3f},{1.5f,.1f,.3f}},0);rumpf(F,"S1",{QS,sl,so,{-1.5f,.6f,-2.2f},{1.5f,.1f,2.0f}},0);
  // Hand mit Armschiene
  flach(F,"hand",[](V p){Tr t{1e9f,0};p.x+=.5f;float sn=kegel(p,{0,-.6f,0},{0,-2.6f,0},1.15f,1.55f);sn=std::max(sn,-2.9f-p.y);u(t,sn,W_LEDER);for(float y:{-.5f,-2.45f})u(t,std::max(sn-.18f,fabsf(p.y-y)-.24f),W_GOLD);
    float f=ell(p-V{0,1.35f,0},{1.55f,1.5f,1.4f});for(int i=-1;i<=2;i++)f=smin(f,ell(p-V{-1.35f+.9f*(i+1)-.0f,1.75f,1.05f},{.52f,.85f,.6f}),.15f);u(t,f,W_HAND);u(t,kegel(p,{1.2f,.6f,.9f},{-.3f,.55f,1.6f},.55f,.45f),W_HAND);return t;},8,8);
  alle(F,v[1]);}
