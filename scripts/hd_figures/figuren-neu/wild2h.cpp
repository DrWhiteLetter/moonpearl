// Bogen 047: Leever (drei Hoehen, gedrehte Ansicht), Kanone nach vorn/zur Seite (normal, Rueckstoss), Kugel, Debirando, Sandtrichter
#include "wild2.h"
enum{BASIS=A0,BLATT,BLATTI,DORN,KELCH,LAUF,BAND,LOCH,HALT,GLUT,KUGEL,HORN,ZHAUT,ZAUGE,ZFELL,ZZAHN,SAND};
static const float PAL[16][3]={{0},{255,255,255},{205,49,16},{57,131,57},{82,180,148},{41,41,41},{255,205,32},{255,115,49}};
static const float PAK[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const float PAD[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float PAS[16][3]={{0},{139,123,74},{74,65,24},{82,74,164},{139,148,230},{41,41,41},{123,115,65},{90,82,49}};
static const Stoff AL[8]={{5,5,0,0,1,1,0},{1,4,.2f,0,.88f,1.02f,.4f},{5,5,0,0,.9f,1,0},{1,1,0,0,1,1.05f,0},{5,2,.15f,.4f,.8f,1,0},{},{},{}};
static const float PAR[16][3]={{0},{255,255,255},{180,189,49},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}};
static Stoff SK2[32],SL[32],SK[32],SD[32],SS2[32];
static Tr leever(V p,float h,float dreh){Tr t{1e9f,0};V b=ry(p,-dreh); // h: Hoehe der Bluete
  u(t,std::max(ell(p-V{0,1.6f,0},{5.7f,2.6f,5.0f}),-p.y),BASIS);
  float ko=kegel(p,{0,2.2f,0},{0,h*.72f,0},4.4f,3.2f);float w=atan2f(b.x,b.z);u(t,ko+.16f*cosf(w*8),BASIS);
  u(t,ell(p-V{0,h*.80f,0},{4.2f,3.5f,3.9f}),KELCH);
  V s=b;s.x=fabsf(b.x);auge(t,s,{1.65f,h*.86f,2.75f},{-.02f,.05f,1},1.45f,.58f,KELCH,.30f,.60f);
  {V m=b-V{0,h*.86f-2.7f,3.5f};u(t,ell(m,{1.6f,.7f,.9f}),DUNKEL);for(int g=-1;g<=1;g+=2)u(t,kegel(b,{g*.8f,h*.86f-2.3f,4.3f},{g*.8f,h*.86f-3.3f,4.4f},.36f,.06f),DORN);}
  // fuenf Bluetenarme, biegen sich nach aussen und unten
  for(int i=0;i<5;i++){float a=(i+.5f)*1.2566f;if(i==0)a=.95f;if(i==4)a=-.95f;if(i==2)a=3.1416f;if(i==1)a=2.1f;if(i==3)a=-2.1f;float sn=sinf(a),cs=cosf(a);V a0{sn*1.9f,h*.92f,cs*1.7f},m{sn*4.9f,h*1.06f,cs*4.0f},c{sn*6.3f,h*.72f,cs*5.2f},e{sn*5.7f,h*.34f,cs*4.9f};
    float f=smin(kegel(b,a0,m,1.0f,1.5f),kegel(b,m,c,1.5f,1.35f),.6f);f=smin(f,kegel(b,c,e,1.35f,.15f),.6f);u(t,f,BLATT);
    V m2=m*1.0f+V{sn*.55f,.55f,cs*.55f},c2=c+V{sn*.7f,.1f,cs*.7f};u(t,smin(kegel(b,m2,c2,.85f,.75f),kegel(b,c2,e+V{sn*.5f,.5f,cs*.5f},.75f,.1f),.5f),BLATTI);}
  for(int i=0;i<8;i++){float a=i*.7854f+.39f;V n{sinf(a)*5.3f,1.6f,cosf(a)*4.7f};u(t,kegel(b,n,n*1.18f+V{0,.7f,0},.62f,.08f),DORN);}
  return t;}
static Tr kanone(V p,float ruck){Tr t{1e9f,0}; // Muendung +z
  float q=1-ruck*.16f;V o=p;o.z=(p.z+2.f)/q;float r=sqrtf(o.x*o.x+o.y*o.y),z=o.z;
  float k=smin(ell(o-V{0,0,-.6f},{6.1f,5.7f,4.6f}),kegel(o,{0,0,1},{0,0,3.6f},4.9f,4.5f),1.0f);k=std::max(k,z-6.4f);k=std::max(k,-std::max(r-3.0f,2.2f-z));u(t,k*.85f,LAUF);
  u(t,(sqrtf(powf(r-3.9f,2)+powf(z-6.1f,2))-1.15f)*.85f,BAND);u(t,std::max(r-3.1f,fabsf(z-3.0f)-.5f)*.85f,LOCH);
  u(t,std::max(fabsf(r-5.75f)-.5f,fabsf(z-.2f)-.6f)*.85f,BAND);for(int i=0;i<8;i++){float a=i*.7854f+.39f;u(t,(len(o-V{sinf(a)*6.1f,cosf(a)*5.9f,.2f})-.5f)*.85f,GLUT);}
  // Zuendring hinten mit Glut, dahinter Halterung
  u(t,ell(p-V{0,4.8f,-4.2f},{2.0f,1.7f,1.7f}),GLUT);u(t,kegel(p,{0,3.6f,-4.6f},{0,4.6f,-4.5f},2.2f,2.0f),HALT);
  u(t,std::max(r-2.8f,fabsf(p.z+6.2f)-1.6f),HALT);u(t,box(p,{0,0,-7.6f},{4.4f,2.6f,.8f},.4f),HALT);
  return t;}
static Tr debir(V p,bool auf){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  u(t,smin(ell(p-V{0,2.4f,0},{4.4f,3.0f,3.8f}),ell(p-V{0,4.6f,.4f},{3.7f,2.7f,3.3f}),.8f),ZHAUT);for(int i=0;i<3;i++)u(t,ell(p-V{0,1.6f+i*1.3f,3.0f-i*.25f},{2.6f-i*.3f,.62f,1.2f}),DUNKEL);
  for(int i=0;i<3;i++){V a{3.0f,2.6f-i*.2f,1.9f-i*1.7f};u(t,seil(s,a,a+V{2.3f,1.3f,.5f-i*.3f},a+V{3.0f,-1.3f,1.0f-i*.4f},.85f,.65f,.15f),ZFELL);}
  u(t,ell(p-V{0,5.9f,1.6f},{2.9f,1.9f,2.4f}),ZAUGE);auge(t,s,{1.35f,6.5f,3.3f},{-.05f,0,1},1.05f,.42f,ZHAUT,.3f,.6f);u(t,ell(p-V{0,4.5f,3.4f},{1.7f,.75f,.9f}),DUNKEL);
  // grosse Zangenhoerner
  V a{2.6f,5.9f,.8f},b,c,d;if(auf){b={5.6f,7.0f,1.0f};c={6.1f,10.4f,.6f};d={5.6f,13.8f,0};}else{b={5.9f,7.6f,1.0f};c={5.0f,11.6f,.6f};d={1.2f,13.4f,.4f};}
  float h=smin(kegel(s,a,b,1.5f,1.6f),kegel(s,b,c,1.6f,1.15f),.8f);h=smin(h,kegel(s,c,d,1.15f,.12f),.8f);u(t,h,HORN);
  for(int i=0;i<2;i++){V q=b+(c-b)*(.35f+.5f*i);u(t,kegel(s,q,q+V{-1.9f,.5f,.3f},.65f,.08f),ZZAHN);}
  return t;}
static Tr haufen(V p,bool breit){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float e=breit?ell(p-V{0,-3.2f,0},{7.0f,5.6f,3.4f}):ell(p-V{0,-3.2f,0},{5.3f,5.4f,3.2f});
  for(int i=0;i<4;i++){float a=i*.42f+.1f,R=breit?6.0f:4.4f;V c{sinf(a)*R,-3.0f+cosf(a)*(breit?4.4f:4.2f),1.2f+.5f*(i&1)};e=smin(e,len(s-c)-1.35f-.35f*(i&1),.5f);}if(breit)e=std::max(e,-ell(p-V{0,-4.4f,2.5f},{4.2f,3.6f,3.6f}));e+=.09f*sinf(p.x*5)*sinf(p.y*4.6f)*sinf(p.z*4+1);u(t,std::max(e,-3.4f-p.y),SAND);if(breit)u(t,std::max(ell(p-V{0,-3.6f,0},{5,4,1.2f}),-3.3f-p.y),DUNKEL);return t;}
// Sandtrichter: Viertel (links oben), Ringe wandern nach innen; ohne Lichtrichtung, damit alle Spiegelbilder zusammenpassen
static void trichter(const char*o,const char*n,int B,float R,float ph,float lob,float R2=0){if(!R2)R2=R;int N=B*4;std::vector<unsigned char>b(N*N*5,0);
  for(int y=0;y<N;y++)for(int x=0;x<N;x++){float M=0,A=0,S=0;for(int j=0;j<4;j++)for(int i=0;i<4;i++){float X=B-(x+(i+.5f)/4)/4,Y=B-(y+(j+.5f)/4)/4,r=sqrtf(X*X+Y*Y),w=atan2f(Y,X);float rr=r/R,al=cosf(w*8)*.055f*lob+cosf(w*4)*.025f*lob;float rand=r/R2-1+al*.6f;if(rand>0)continue;
      float q=powf(rr,.72f)*3.1f+al*2.6f+ph;float f=q-floorf(q);float kamm=f<.72f?ss(0,.72f,f):ss(1,.72f,f);float korn=.10f*sinf(X*7.1f+sinf(Y*5.3f)*2)*sinf(Y*6.7f+sinf(X*4.9f)*2);
      A+=ss(0,-.07f,rand);M+=cl(.12f+.80f*kamm+korn,0,1);S+=mixf(.62f,1.06f,ss(.0f,.75f,rr))*(1+.10f*ss(.6f,.75f,f)*ss(.9f,.75f,f));}
    unsigned char*q=&b[(y*N+x)*5];if(A<.5f)continue;int cnt=0;(void)cnt;float k=0;for(int j=0;j<4;j++)for(int i=0;i<4;i++){float X=B-(x+(i+.5f)/4)/4,Y=B-(y+(j+.5f)/4)/4,r=sqrtf(X*X+Y*Y),w=atan2f(Y,X),al=cosf(w*8)*.055f*lob+cosf(w*4)*.025f*lob;k+=(r/R2-1+al*.6f)<=0;}
    q[0]=2;q[1]=1;q[2]=(unsigned char)roundf(255*cl(M/k,0,1));q[3]=(unsigned char)roundf(128*S/k);q[4]=(unsigned char)std::min(255.f,roundf(255*A/16));}
  FILE*f=fopen((std::string(o)+"/"+n).c_str(),"wb");fwrite(b.data(),1,b.size(),f);fclose(f);}
int main(int c,char**v){for(int i=0;i<8;i++)SK2[i]=SL[i]=SK[i]=SD[i]=SS2[i]=AL[i];SK[4]={5,2,0,.3f,.8f,1,0};
  SL[BASIS]={3,4,.0f,.62f,.55f,1.08f,.4f};SL[BLATT]={7,6,.0f,.62f,.62f,1.08f,.4f};SL[BLATTI]={6,1,.0f,.3f,.8f,1.05f,.3f};SL[DORN]={1,6,.3f,.0f,.85f,1.04f,.3f};SL[KELCH]={2,7,.05f,.70f,.60f,1.08f,.4f};
  SK[LAUF]={7,6,.0f,.72f,.52f,1.06f,1.f};SK[BAND]={2,7,.2f,.9f,.6f,1.1f,.8f};SK[LOCH]={5,5,0,0,.5f,.8f,0};SK[HALT]={5,2,.2f,.85f,.8f,1.1f,.4f};SK[GLUT]={3,4,.1f,.75f,.8f,1.1f,1.f};
  SK2[KUGEL]={5,7,.0f,.62f,.75f,1.15f,1.f};SD[HORN]={4,1,.15f,1.f,.7f,1.05f,.6f};SD[ZHAUT]={7,6,.0f,.70f,.58f,1.08f,.4f};SD[ZFELL]={2,4,.0f,.35f,.6f,1.1f,.2f};SD[ZAUGE]={7,6,.0f,.25f,.6f,1.08f,.5f};SD[ZZAHN]={1,4,.3f,0,.85f,1.03f,.4f};
  SS2[SAND]={7,1,.3f,.7f,1,1,0};
  Bau L;L.F.pal=PAL;L.F.st=SL;L.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==BASIS){float f=sinf(p.x*2.7f+.5f)*sinf(p.y*2.4f+p.z*2.2f);ueber(q,3,5,.3f,.8f,.5f*ss(.45f,.7f,f));}if(q.m==KELCH){float f=sinf(p.x*3.6f)*sinf(p.y*3.6f)*sinf(p.z*3.3f+.6f);ueber(q,6,7,.3f,1.0f,.7f*ss(.4f,.6f,f));}};
  auto E=[&](const char*n,float h,float d,float sc){L.bild(n,[=](V p){return leever(p,h,d);},0,0,-6.4f,16,16,sc);};E("L0",9.6f,0,.97f);E("L1",7.4f,0,.99f);E("L2",9.6f,.62f,.97f);alle(L.F,v[1]);
  Bau K;K.F.pal=PAK;K.F.st=SK;K.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==LAUF){ueber(q,2,5,.3f,.8f,.55f*ss(.14f,.05f,fabsf(sinf(atan2f(p.x,p.y)*4))*.6f)*(p.z>1));}};
  auto C=[&](const char*n,float r,float y,float ox,float oy){K.bild(n,[=](V p){return kanone(p,r);},y,ox,oy,16,16,y?.85f:.93f,.10f);};
  C("C0",1,0,0,-.6f);C("C1",0,0,0,-.4f);C("C2",0,-1.12f,-.8f,-.5f);C("C3",1,-1.12f,-1.0f,-.5f);alle(K.F,v[1]);
  Bau D;D.F.pal=PAR;D.F.st=SD;D.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HORN)ueber(q,3,5,.2f,.85f,.4f*ss(.6f,.95f,sinf(p.y*3.6f+fabsf(p.x)))*(p.y<10.5f));if(q.m==KUGEL)ueber(q,6,1,.4f,1.05f,.9f*ss(.32f,.18f,len(n-norm(V{.38f,.75f,.55f}))));};
  D.bild("D0",[](V p){return debir(p,0);},0,0,-6.0f,16,16,.95f);D.bild("D1",[](V p){return debir(p,1);},0,0,-6.0f,16,16,.95f);
  alle(D.F,v[1]);D.F.teile.clear();D.F.pal=PAD;D.F.st=SK2;SK2[DUNKEL]={5,7,0,.2f,.8f,1,0};D.bild("KU",[](V p){Tr t{1e9f,0};u(t,len(p)-5.9f,KUGEL);u(t,std::max(fabsf(len(p)-5.9f)-.2f,fabsf(p.y-p.x*.3f+.4f)-.35f),DUNKEL);return t;},0,0,0,16,16,1);alle(D.F,v[1]);
  Bau S;S.F.pal=PAS;SS2[SAND]={2,1,.12f,.85f,.75f,1.1f,.05f};S.F.st=SS2;S.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){};S.bild("H0",[](V p){return haufen(p,0);},0,0,0,16,8);S.bild("H1",[](V p){return haufen(p,1);},0,0,0,16,8);alle(S.F,v[1]);
  trichter(v[1],"T0",16,15.8f,0,1);trichter(v[1],"T1",16,15.8f,.33f,1);trichter(v[1],"T2",16,15.8f,.67f,1);trichter(v[1],"T3",16,15.8f,.67f,1,13.0f);trichter(v[1],"T4",8,7.7f,.5f,1);trichter(v[1],"T5",8,5.0f,.8f,1.2f);}
