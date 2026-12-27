// Broeckelnde Bodenplatte in Ganons Raum (051, Garnish03_FallingTile). Form und Stoff wie die fliegende Platte in fallena (082), Kante hier Index 2 statt 1
#include "fallen.h"
enum{N_,A_KNO,A_ROT,G_STEIN,G_HELL,G_DUNK,G_NISCHE,C_KUG,C_KLAUE,C_FUSS,C_AUGE,D_PLATTE,D_DORN,D_KAPPE,F_GOLD,F_DUNK,F_DORN,F_STEIN,L_HOLZ,L_AUGE,B_BLAU,B_ROLLE,B_RAHMEN,Z_STEIN,Z_DUNK,Z_SCHUPPE,Z_BUEGEL,S_PLATTE,S_STAB,S_KERN,T_FLIESE,Z_HELL,G_FASS,S_LOCH};
static const float PT[16][3]={{0},{120,20,120},{0,0,90},{120,0,0},{0,110,0},{0,0,30},{120,170,215},{190,130,95}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,1,.25f,1,.85f,1.02f,0},{3,4,.0f,.75f,.75f,1.12f,1},{2,7,.1f,.95f,.7f,1.08f,.3f},{7,6,.1f,1,.75f,1.03f,.5f},{1,2,.2f,1,.8f,1.1f,0},{1,2,.0f,.7f,.8f,1,0},
 {3,4,.0f,.8f,.75f,1.1f,1},{7,1,.25f,1,.8f,1.04f,.5f},{5,7,.0f,.75f,.8f,1.05f,.5f},{3,2,0,.5f,1,1.3f,1},{1,2,.35f,1,.8f,1.1f,.3f},{7,6,.25f,1,.8f,1.03f,.5f},{7,6,.15f,1,.8f,1.05f,.3f},
 {7,6,.0f,.72f,.62f,1.06f,.9f},{5,7,.0f,.35f,.8f,1,.2f},{7,1,.45f,1,.8f,1.04f,.4f},{3,4,.1f,1,.7f,1.1f,1},{4,5,.0f,1,.68f,1.08f,.2f},{7,6,.0f,1,.7f,1.05f,.6f},{3,4,.0f,.60f,.78f,1.06f,.7f},{7,6,.2f,1,.75f,1.08f,.8f},{5,3,.0f,.3f,.8f,1,0},
 {3,5,.15f,1,.68f,1.06f,.2f},{2,3,.0f,.7f,.7f,1.05f,0},{2,7,.2f,1,.75f,1.1f,.4f},{2,6,.12f,.85f,.75f,1.05f,.5f},{2,5,.05f,.68f,.75f,.98f,.35f},{2,5,-.15f,.72f,.75f,1.0f,.8f},{2,3,0,1,.7f,1.2f,.4f},{7,6,.0f,.10f,.72f,1.03f,.08f},{4,5,.0f,1,.7f,1.05f,.3f},{7,6,.0f,.8f,.68f,1.05f,.4f},{1,2,0,.5f,.8f,1,0}};
static Tr leer(){return{1e9f,0};}
static Tr platte(V b,float w,float h,float nei){Tr t=leer();V q=b;q.y+=nei*b.x;u(t,kiste(q,{w,h,.8f},.25f)*.9f,T_FLIESE);return t;}
int main(int c,char**v){auto auf=[](V p){return bild(p);};Figur T;T.pal=PT;T.st=ST;T.kont=2;T.glanz=6;
  T.deko=[](Probe&q,V b,V n,int f,float k,float sp){float g=f==0?4.3f:f==3?2.6f:.75f;ueber(q,6,7,.1f,1.0f,.85f*ss(-g+.2f,-g-.2f,b.x));
    static const float W[5]={5.6f,0,0,3.7f,1.2f},H[5]={5.4f,0,0,3.9f,3.2f},S[5]={.27f,0,0,.40f,.9f};if(n.z<.6f||f==4)return; // Eckwinkel und Mittelraute im Relief
    float m=(-g+W[f])*.5f,w=(W[f]+g)*.5f,x=(b.x-m)/w,y=(b.y+S[f]*b.x)/H[f],ax=fabsf(x),ay=fabsf(y);if(b.x<-g)return;
    float d=std::max(std::max(ax,ay)-.74f,std::min(.60f-ax,.60f-ay));d=std::max(d,std::max(.36f-ax,.36f-ay));d=std::min(d,fabsf(ax+ay-.26f)-.055f);
    float s=.028f*(f?1.4f:1);ueber(q,2,7,.35f,.8f,.7f*ss(s,-s,d+.0f-.045f)*ss(-s,s,d));ueber(q,6,7,.1f,1.05f,.9f*ss(s,-s,d));};
  dazu(T,"P0",[](V b){return platte(b,5.6f,5.4f,.27f);},0,1,0,0,auf);dazu(T,"P1",[](V b){return platte(b,3.7f,3.9f,.40f);},3,1,-.1f,-.6f,auf);dazu(T,"P2",[](V b){return platte(b,1.2f,3.2f,.9f);},4,1,-.4f,-1.2f,auf);alle(T,v[1]);}
