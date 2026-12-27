// Ganons Erscheinung (PhantomGanon_Draw, 026): Modelle aus boss2a.cpp, vorgebeugt mit gewaltigen Armen, dunklere Farbreihe
#define main boss2a_main
#include "boss2a.cpp"
#undef main
static const float PP[16][3]={{0},{156,156,156},{32,57,106},{148,74,8},{197,123,24},{0,0,0},{189,49,8},{49,115,139}};
static void nach(float*g,const float(*M)[8]){float z[16]={0};for(int i=1;i<8;i++)for(int j=1;j<8;j++)z[j]+=g[i]*M[i][j];for(int i=0;i<16;i++)g[i]=z[i];}
// Umrechnung der Farbrollen: Zeile = Index in Reihe 6 bzw. 5 des Kampf-Ganon, Spalte = Index hier
static const float MH[8][8]={{0},{0,1.55f},{0,0,1.25f},{0,0,0,.95f},{0,0,0,0,1.25f},{0,0,0,0,0,1},{0,.42f,0,0,0,0,0,.80f},{0,.05f,0,0,0,0,0,1.10f}};
static const float MR[8][8]={{0},{0,1.55f},{0,.95f},{0,0,0,0,0,0,.90f},{0,.12f,0,0,0,0,1.18f},{0,0,0,0,0,1},{0,0,0,0,1.15f},{0,0,0,.85f}};
static const int RV=20;static Stoff ST[40];
int main(int c,char**v){for(int i=0;i<11;i++)ST[i]=S6[i];for(int i=0;i<14;i++)ST[RV+i]=S5[i];
  Figur F;F.pal=PP;F.st=ST;
  const float ks=.92f;auto K=[=](V p){return rx((p-V{24,7.7f,6.5f})*(1/ks),.16f);};
  F.deko=[=](Probe&q,V p,V n,int g,float k,float sp){if(q.m>=RV){q.m-=RV;dekoR(q,p-V{24,1.5f,0},n,0,k,sp);q.m+=RV;nach(q.g,MR);}else{V h=K(p);dekoG(q,h,n,len(h-V{0,1,3})<8.5f?1:0,k,sp);if(q.m==H_OHR)ueber(q,1,2,.25f,.75f,.75f*ss(-2.2f,-4.6f,h.y));nach(q.g,MH);}for(float&x:q.g)x*=.70f+.24f*ss(.1f,.9f,k);};
  teil(F,"P0",48,32,0,0,0,MITTE,[=](V p){Tr t{1e9f,0};
    V b=p-V{24,1.5f,0};Tr r=rumpfV(b,{0,0});if(p.y>22)r.d=std::max(r.d,p.y-(28.6f-.35f*fabsf(b.x)));u(t,r.d,r.m+RV);
    Tr h=kopfG(K(p),false);u(t,h.d*ks,h.m);
    const float s=1.42f;V a{24-fabsf(p.x-24),p.y,p.z};Tr m=armG((a-V{0,0,3.0f})*(1/s),{{8.6f,8.6f,-1.4f},{4.3f,11.6f,-.3f},{5.9f,15.3f,1.4f},{.42f,1,.25f},1,{-1,.35f,0},1.9f});u(t,m.d*s,m.m);
    return t;});
  alle(F,v[1]);}
