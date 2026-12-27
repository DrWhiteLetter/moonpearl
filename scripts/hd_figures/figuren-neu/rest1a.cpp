// Abspann-Figuren (053): Koenig (32x32, symmetrisch), Kruecke, Zelda im Hofkleid, Jungfrauenkleid, Schmiedezwerg, Lanze, Haende
#include "rest1.h"
#include <chrono>
enum{N_,G_ROBE,G_GOLD,G_HAUT,G_BART,G_LEDER,G_STEIN,Z_KLEID,Z_WEISS,Z_ROSA,Z_BORTE,J_KLEID,S_HUT,S_AERMEL,L_HOLZ,L_STAHL,G_BODEN};
static const float P5[16][3]={{0},{255,255,255},{246,222,65},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const float P4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float P6[16][3]={{0},{255,255,255},{205,49,16},{172,90,32},{246,164,106},{41,41,41},{213,197,65},{156,139,24}};
static const float P3[16][3]={{0},{255,255,255},{180,189,49},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.5f,.6f,1.08f,.15f},{3,2,.15f,1,.8f,1.05f,1},{3,4,.35f,1,.8f,1.05f,.1f},{4,1,.45f,1,.8f,1.02f,.05f},{3,4,.0f,.5f,.6f,1,.1f},{7,6,.2f,1,.8f,1.1f,1},
 {7,6,.15f,1,.7f,1.08f,.15f},{6,1,.35f,1,.85f,1.02f,.1f},{2,4,.0f,.35f,.75f,1.1f,.2f},{3,4,.2f,.9f,.8f,1.1f,.4f},{7,6,.1f,.95f,.65f,1.06f,.1f},{7,6,.05f,1,.7f,1.06f,.2f},{2,4,.0f,.3f,.65f,1.08f,.1f},{5,2,.35f,.95f,.8f,1,.1f},{5,1,.45f,1,.85f,1.03f,1},{5,5,0,0,1,1,0}};
static Tr leer(){return{1e9f,0};}
static float glocke(V b,float y0,float y1,float r0,float r1,float falt,float n){float t=cl((y0-b.y)/(y0-y1),0,1),w=atan2f(b.x,b.z);float r=mixf(r0,r1,t*t*.35f+t*.65f)+falt*t*cosf(w*n);return std::max((sqrtf(b.x*b.x+b.z*b.z*1.3f)-r)*.8f,std::max(b.y-y0,y1-b.y));}
static Tr koenig(V b){Tr t=leer();V s=sy(b);
  float r=smin(ell(b-V{0,2.2f,-.5f},{8.6f,5.6f,5.4f}),glocke(b,3,-13.6f,7.6f,9.6f,.35f,9),2.0f);u(t,r,G_ROBE);
  u(t,std::max(glocke(b,-11.9f,-13.9f,9.5f,9.9f,.35f,9)-.25f,-14.2f-b.y),G_GOLD);u(t,ell(s-V{3.0f,-14.2f,4.5f},{2.4f,1.1f,2.6f}),G_LEDER);
  // Pelzkragen, Aermel, Haende
  {V q=rx(b-V{0,3.9f,.2f},.42f);q.x*=.86f;float w=atan2f(q.x,q.z);u(t,ring(q,5.6f,1.55f+.12f*cosf(w*18)),G_BART);}
  float ar=smin(kegel(s,{7.6f,3.4f,1.0f},{11.3f,-1.4f,2.6f},3.0f,2.9f),kegel(s,{11.3f,-1.4f,2.6f},{11.6f,-4.2f,3.6f},2.9f,3.2f),1.f);// Puffschulter: fuellt die Ecke der Kachel 053.14.0, die dieselbe Form wie 089.8.2 (pers3b) hat
  ar=smin(ar,ell(s-V{9.7f,4.9f,.4f},{4.3f,4.7f,4.0f}),.8f);u(t,ar,G_ROBE);
  {V q=s-V{11.6f,-4.9f,3.8f};u(t,ell(q,{3.5f,1.05f,3.3f}),G_GOLD);u(t,ell(q-V{.1f,-1.9f,.5f},{1.9f,1.9f,1.9f}),G_HAUT);u(t,kap(q,{-1.2f,-1.3f,2.0f},{-1.4f,-2.7f,2.2f},.62f),G_HAUT);}
  // Guertel
  u(t,std::max(glocke(b,-4.0f,-6.0f,8.3f,8.7f,0,9)-.15f,-fabsf(b.z)*0-9),G_LEDER);u(t,kiste(b-V{0,-5.0f,7.6f},{1.7f,1.5f,.7f},.4f),G_GOLD);u(t,ell(b-V{0,-5.0f,8.2f},{.85f,.75f,.6f}),G_STEIN);
  // Kopf
  float k=ell(b-V{0,8.2f,1.2f},{4.7f,4.9f,4.5f});k=smin(k,ell(s-V{4.6f,7.6f,.6f},{.95f,1.35f,.8f}),.3f);u(t,k,G_HAUT);u(t,ell(b-V{0,6.9f,6.0f},{1.0f,.95f,1.0f}),G_HAUT);
  float h=1e9f;for(int i=0;i<4;i++)h=smin(h,kegel(s,{4.2f+.2f*i,9.6f-i*1.2f,.4f-i*.5f},{5.4f+.25f*i,5.4f-i*.9f,.2f-i*.6f},1.1f,.55f),.4f);u(t,h,G_BART);
  float ba=smin(ell(b-V{0,3.7f,3.9f},{4.3f,3.1f,2.5f}),kegel(b,{0,3.2f,5.0f},{0,-2.4f,6.3f},3.0f,.5f),1.2f);for(int i=0;i<4;i++)ba+=.12f*sinf(b.x*2.6f+i)*0;ba=std::max(ba,-ell(b-V{0,5.7f,6.6f},{1.5f,.6f,1.2f}));u(t,ba,G_BART);
  u(t,smin(kegel(s,{.4f,6.1f,6.2f},{2.6f,5.3f,5.6f},.85f,.7f),kegel(s,{2.6f,5.3f,5.6f},{4.0f,3.9f,4.6f},.7f,.2f),.3f),G_BART);u(t,kegel(s,{.9f,10.2f,5.0f},{2.9f,10.5f,4.2f},.5f,.32f),G_BART);
  // Krone
  {V q=b-V{0,12.0f,.9f};float w=atan2f(q.x,q.z),rr=sqrtf(q.x*q.x+q.z*q.z);float z=1.1f+2.2f*powf(fabsf(cosf(w*3)),1.5f);u(t,std::max(fabsf(rr-4.5f-.10f*q.y)-.45f,std::max(-1.0f-q.y,(q.y-z)*.55f)),G_GOLD);u(t,ell(q-V{0,-.1f,.2f},{4.2f,1.6f,4.2f}),G_ROBE);u(t,ring(q-V{0,-.8f,0},4.6f,.42f),G_GOLD);
   u(t,ell(q-V{0,.5f,4.9f},{.75f,.8f,.5f}),G_STEIN);u(t,ell(sy(q)-V{3.6f,.2f,3.1f},{.55f,.6f,.5f}),G_STEIN);for(int i=-1;i<=1;i++){float a=i*1.0472f;u(t,len(q-V{sinf(a)*4.9f,3.3f,cosf(a)*4.9f})-.5f,G_GOLD);}}
  return t;}
static Tr kruecke(V b){Tr t=leer();u(t,kap(b,{2.3f,3.4f,0},{2.3f,-9,0},.95f),G_GOLD);u(t,kette(b,{{2.3f,3.2f,0},{2.0f,5.6f,0},{.3f,6.1f,0},{-.9f,5.0f,0}},{.95f,1.0f,1.1f,.9f},.4f),G_GOLD);u(t,len(b-V{-.2f,5.6f,1.0f})-.75f,G_STEIN);u(t,ell(b-V{2.3f,1.8f,0},{1.35f,.5f,1.3f}),G_STEIN);return t;}
static Tr hofkleid(V b){Tr t=leer();V s=sy(b);
  u(t,kap(b,{0,8.5f,0},{0,5,0},1.3f),G_HAUT);float o=smin(ell(b-V{0,3.6f,.2f},{3.7f,3.2f,2.8f}),kegel(b,{0,3,0},{0,-.6f,0},3.0f,2.5f),1.f);u(t,o,Z_KLEID);
  u(t,ell(b-V{0,5.3f,.8f},{2.5f,1.2f,2.4f}),G_HAUT);u(t,glocke(b,-.2f,-7.0f,2.9f,8.3f,.45f,10),Z_KLEID);
  {float y=cl((-.2f-b.y)/6.8f,0,1);float zz=sqrtf(std::max(0.f,(mixf(2.9f,8.3f,y*y*.35f+y*.65f)+.65f)*(mixf(2.9f,8.3f,y*y*.35f+y*.65f)+.65f)-b.x*b.x)/1.3f);u(t,std::max(std::max(fabsf(b.x)-1.3f-1.5f*y,(b.z-zz)*.7f),std::max(b.y+.6f,-6.7f-b.y)),Z_WEISS);}
  u(t,ring(b-V{0,-.3f,0},2.75f,.62f),Z_ROSA);u(t,ell(b-V{0,-.3f,3.2f},{.8f,.85f,.6f}),G_GOLD);u(t,glocke(b,-6.3f,-7.3f,8.2f,8.5f,.45f,10)-.1f,Z_WEISS);
  u(t,ell(s-V{4.9f,4.0f,.3f},{2.6f,2.3f,2.4f}),Z_WEISS);u(t,ring(rz(s-V{5.6f,2.2f,.4f},-.5f),1.25f,.36f),Z_ROSA);u(t,kegel(s,{5.6f,2.2f,.4f},{6.9f,-.4f,1.2f},1.05f,.95f),G_HAUT);
  u(t,smin(kegel(s,{6.9f,-.4f,1.2f},{5.2f,-2.6f,4.6f},1.15f,.9f),ell(s-V{4.7f,-3.1f,5.4f},{1.05f,1.1f,.9f}),.4f),Z_WEISS);return t;}
static Tr jungfer(V b){Tr t=leer();V s=sy(b);
  u(t,kap(b,{0,7.5f,0},{0,4,0},1.2f),G_HAUT);u(t,smin(ell(b-V{0,3.0f,0},{3.9f,3.0f,2.7f}),glocke(b,2.4f,-7.1f,3.0f,6.4f,.35f,9),1.0f),J_KLEID);
  {float w=kegel(s,{.4f,3.2f,2.9f},{4.9f,5.2f,.8f},.85f,1.25f);w=smin(w,ell(s-V{4.6f,4.4f,.4f},{1.9f,1.5f,1.8f}),.5f);u(t,w,Z_WEISS);}u(t,ell(b-V{0,2.9f,3.5f},{.95f,1.0f,.6f}),S_AERMEL);
  u(t,kegel(s,{5.1f,3.2f,.6f},{5.3f,.4f,1.6f},1.25f,1.1f),G_HAUT);u(t,smin(kegel(s,{5.3f,.4f,1.6f},{1.4f,-1.1f,4.6f},1.1f,.9f),ell(s-V{.7f,-1.3f,4.9f},{1.1f,1.1f,.9f}),.4f),G_HAUT);u(t,ring(b-V{0,.6f,0},3.25f,.45f),Z_WEISS);u(t,glocke(b,-6.3f,-7.4f,6.2f,6.5f,.35f,9)-.12f,Z_WEISS);return t;}
static Tr zwerg(V b){Tr t=leer();V s=sy(b);
  u(t,ell(b-V{0,-2.6f,-.6f},{4.7f,4.0f,3.6f}),S_AERMEL);u(t,ell(s-V{2.3f,-6.6f,1.4f},{1.7f,1.0f,2.0f}),G_LEDER);
  u(t,ell(b-V{0,.6f,1.6f},{3.9f,3.0f,3.5f}),G_HAUT);u(t,ell(s-V{3.9f,.3f,1.2f},{.9f,1.1f,.8f}),G_HAUT);
  float h=smin(ell(b-V{0,2.3f,.9f},{4.5f,2.5f,4.1f}),kegel(b,{0,3.4f,.4f},{.0f,6.3f,-.6f},2.6f,.8f),1.0f);u(t,h,S_HUT);u(t,ring(b-V{0,1.75f,1.0f},4.1f,.62f),Z_WEISS);
  float ba=smin(ell(b-V{0,-2.2f,3.7f},{3.4f,2.2f,1.8f}),kegel(b,{0,-2.6f,4.4f},{0,-6.0f,4.6f},2.4f,.4f),.9f);u(t,ba,G_BART);u(t,kegel(s,{.3f,-.75f,5.3f},{2.5f,-1.3f,4.8f},.75f,.3f),G_BART);u(t,ell(b-V{0,.2f,5.2f},{.95f,.8f,.8f}),G_HAUT);
  u(t,kegel(s,{4.1f,-1.6f,.4f},{5.4f,-3.4f,2.0f},1.7f,1.5f),S_AERMEL);u(t,ell(s-V{5.3f,-5.0f,2.7f},{1.45f,1.5f,1.4f}),G_HAUT);return t;}
static Tr lanze(V b){Tr t=leer();V q=b;q.x+=1.5f;u(t,kap(q,{0,2,0},{0,-9,0},.75f),L_HOLZ);u(t,ring(q-V{0,1.7f,0},.62f,.55f),G_GOLD);V e=q-V{0,4.6f,0};e.z*=2.0f;float f=smin(ell(e,{1.7f,2.0f,1.4f}),kegel(e,{0,1,0},{0,3.0f,0},1.0f,.1f),.5f);u(t,f*.6f,L_STAHL);return t;}
static Fn hand(int s){return[=](V b){Tr t=leer();V q=s?b-V{-.1f,.2f,0}:rz(b-V{0,.2f,0},.55f);u(t,smin(ell(q-V{0,1.6f,0},{1.25f,1.35f,1.1f}),kap(q,{-.9f,1.0f,.6f},{-.8f,2.0f,.8f},.42f),.3f),G_HAUT);u(t,kegel(q,{0,.2f,0},{0,-2.2f,0},1.05f,1.35f),Z_KLEID);u(t,ring(q-V{0,.3f,0},.9f,.42f),Z_WEISS);return t;};}
int main(int c,char**v){
  Figur K;K.pal=P5;K.st=ST;K.deko=[](Probe&q,V b,V n,int g,float k,float sp){float x=fabsf(b.x),y=b.y;
    if(g==0){if(q.m==G_HAUT&&y>5){augen(q,b,1.95f,8.4f,.78f,1.05f,3,3);ueber(q,3,4,.35f,1,.5f*ei(x,y,3.0f,6.9f,.9f,.6f,.7f));}
      if(q.m==G_ROBE&&y>4&&x>5)ueber(q,7,6,.12f,.98f,.95f*ss(4.8f,7.9f,y));if(q.m==G_ROBE&&y<3&&x<8.5f){float w=atan2f(x,std::max(.1f,b.z));ueber(q,2,3,.15f,mixf(.75f,1.05f,k),(y<-5.5f)*ss(.16f,.09f,fabsf(w-.50f)));ueber(q,7,5,.35f,.8f,.5f*ss(.5f,.95f,cosf(w*9+3.14f))*(y<-6));float m=ei(fmodf(w*6+30,1.5f)-.75f,y,0,-9.2f,.32f,.75f);ueber(q,6,2,.4f,1.05f,.8f*m*(w>.62f));}
      if(q.m==G_BART)ueber(q,4,3,.3f,.85f,.45f*ss(.55f,.95f,sinf(b.x*4.2f+(b.x>0?1:-1)*y*.5f))*(y<6&&y>-3.f));}};
  neu(K,"KO",koenig,0,32,32,true,1,0,.0f);neu(K,"KR",kruecke,1,8,16);alle(K,v[1]);
  Figur Z;Z.pal=P4;Z.st=ST;Z.deko=[](Probe&q,V b,V n,int g,float k,float sp){float x=fabsf(b.x),y=b.y;
    if(g==0&&q.m==Z_KLEID&&y<-.4f){float w=atan2f(b.x,b.z);ueber(q,7,5,.15f,.85f,.4f*ss(.5f,.95f,-cosf(w*10)));}
    if(g==0&&q.m==Z_WEISS&&y<-1&&y>-6.4f&&x<2.9f&&b.z>3){float e=1.3f+1.5f*cl((-.2f-y)/6.8f,0,1);ueber(q,4,3,.25f,1,ss(.55f,.4f,fabsf(x-e+.25f)));ueber(q,2,4,.15f,1.05f,ss(1.05f,.85f,x*1.1f+fabsf(y+3.9f)));}
    if(g==1&&q.m==G_HAUT){augen(q,b,1.5f,.55f,.55f,.72f,3,3);}if(g==1&&q.m==G_BART)ueber(q,6,1,.3f,.85f,.4f*ss(.5f,.9f,sinf(b.x*5+(b.x>0?y:-y)*.4f)));if(g==1&&q.m==S_HUT)ueber(q,7,5,.2f,.85f,.45f*ss(.6f,.95f,sinf(b.y*3.4f+x*.8f)));};
  neu(Z,"ZB",hofkleid,0,32,16,true,1,0,-.1f);neu(Z,"SW",zwerg,1,16,16,false,.98f);neu(Z,"H0",hand(0),2,8,8);neu(Z,"H1",hand(1),2,8,8);alle(Z,v[1]);
  Figur J;J.pal=P6;J.st=ST;J.deko=[](Probe&q,V b,V n,int g,float k,float sp){if(q.m==J_KLEID&&b.y<0){float w=atan2f(b.x,b.z);ueber(q,7,5,.2f,.85f,.4f*ss(.5f,.95f,-cosf(w*9)));}};neu(J,"JB",jungfer,0,16,16,false,.98f);alle(J,v[1]);
  Figur L;L.pal=P3;L.st=ST;L.deko=[](Probe&q,V b,V n,int g,float k,float sp){if(q.m==L_STAHL){ueber(q,5,1,.35f,.9f,.8f*ei(b.x,b.y,-1.5f,4.5f,.42f,.8f));}if(q.m==L_HOLZ)ueber(q,2,5,.45f,.9f,.4f*lin(sinf(b.y*1.1f+b.x),.2f));};neu(L,"LA",lanze,0,8,16);alle(L,v[1]);
  // Zelda im Hofkleid: Kopf aus pers3c, Diadem hier golden statt weiss (obere Bildhaelfte)
  {std::string o=v[1];std::vector<unsigned char>d(64*64*5);size_t n=0;FILE*f=0;
   for(int i=0;i<240&&n!=d.size();i++){if(i)std::this_thread::sleep_for(std::chrono::milliseconds(500));f=fopen((o+"/../pers3c/K0").c_str(),"rb");if(f){n=fread(d.data(),1,d.size(),f);fclose(f);}} // alles.sh baut gleichzeitig: auf pers3c warten
   if(n!=d.size()){puts("pers3c/K0 fehlt: zuerst pers3c bauen");return 1;}
   for(int y=0;y<34;y++)for(int x=0;x<64;x++)for(int c=0;c<2;c++){auto&e=d[(y*64+x)*5+c];if(e==1)e=2;}f=fopen((o+"/ZK").c_str(),"wb");fwrite(d.data(),1,d.size(),f);fclose(f);}}
