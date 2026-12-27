// Bogen 084 (Bloecke) und Reste von 010/011: Schaedel, Krug, Steinblock, Splitter, Blume, Felsblock, Schild, Graeten
#include "fallen.h"
enum{N_,B_GRUEN,B_GRAU,K_KNO,K_ZAHN,K_LOCH,T_TON,T_RAND,T_LOCH,Q_STEIN,Q_FLACH,M_HOLZ,M_DUNK,V_BLATT,V_LAUB,V_MITTE,R_FELS,H_BRETT,H_PFOST,X_KNO,Y_STEIN};
static const float PN[16][3]={{0},{24,24,24},{41,82,49},{49,123,57},{131,180,115},{189,222,172},{82,156,131},{65,131,106}};
static const float PR[16][3]={{0},{24,24,24},{65,65,65},{106,106,106},{148,148,148},{205,205,205},{98,115,98},{82,98,82}};
static const float PG[16][3]={{0},{49,49,49},{90,90,90},{172,123,82},{213,172,49},{123,74,74},{238,238,238},{164,164,164}};
static const float PV[16][3]={{0},{32,49,16},{74,115,65},{139,106,156},{156,180,230},{189,172,32},{164,205,156},{115,156,106}};
static const float PH[16][3]={{0},{41,32,24},{82,131,115},{41,123,57},{74,156,74},{190,150,98},{180,238,189},{123,189,148}};
static const float PX[16][3]={{0},{255,255,255},{205,49,24},{74,148,49},{156,213,115},{41,41,41},{255,213,57},{189,139,32}};
static const float PY[16][3]={{0},{0,0,90},{120,0,0},{0,110,0},{0,0,30},{140,20,120},{120,170,215},{190,130,95}}; // Rechenpalette
static const Stoff ST[]={{5,5,0,0,1,1,0},{3,4,.0f,1,.8f,1.06f,.2f},{2,4,.1f,.95f,.8f,1.06f,.2f},{3,4,.0f,.85f,.75f,1.12f,.7f},{4,6,.2f,.9f,.85f,1.02f,.3f},{1,2,0,.4f,.8f,1,0},{5,3,.0f,.8f,.75f,1.1f,.8f},{3,4,.1f,1,.8f,1.1f,.9f},{1,5,0,.3f,.8f,1,0},{1,2,.35f,1,.9f,1.12f,.05f},{7,6,.0f,.9f,.75f,1.03f,.1f},
 {5,3,.0f,.95f,.75f,1.1f,.1f},{1,5,.2f,.95f,.8f,1.1f,.1f},{3,4,.0f,.22f,.75f,1.12f,.3f},{1,2,.2f,.95f,.8f,1,0},{5,6,.0f,.15f,.75f,1.2f,.6f},{2,6,.0f,1,.8f,1.02f,.1f},{1,5,.3f,1,.8f,1.06f,.1f},{1,5,.25f,.85f,.8f,1,0},{5,1,.35f,1,.9f,1.02f,.2f},{7,6,.0f,.85f,.72f,1.05f,.2f}};
static Tr leer(){return{1e9f,0};}
static float poly(V p,std::initializer_list<V>n,float r){float k=-1e9f;for(V a:n)k=std::max(k,dot(p,norm(a)));return k-r;}
static float block(V b,float a,float i,float h){return std::max(stumpf(b-V{0,0,0},a,i,h),-9.f);}
static Tr wuerfel(V b,float ax,float ay,float i,float h,int m){Tr t=leer();V q=b;q.y*=ax/ay;q.y-=.045f*ax*b.z;u(t,stumpf(q,ax,i,h)*.9f,m);return t;}
static Tr schaedelding(V b){Tr t=leer();V s=b;s.x=fabsf(b.x);float k=smin(ell(b-V{0,.9f,0},{5.6f,5.4f,4.6f}),ell(b-V{0,-3.6f,1.3f},{3.6f,2.7f,3.3f}),1.4f);k=smin(k,ell(s-V{3.6f,-1.5f,2.4f},{1.8f,1.2f,1.5f}),.8f);
  k=std::max(k,-ell(s-V{2.55f,-.4f,5.0f},{1.65f,1.5f,2.4f}));k=std::max(k,-ell(b-V{0,-2.6f,5.0f},{.75f,1.0f,1.6f}));u(t,k,K_KNO);u(t,ell(s-V{2.5f,-.4f,2.4f},{1.7f,1.6f,1.0f}),K_LOCH);
  for(float x:{.55f,1.65f,2.65f})u(t,kap(s,{x,-4.7f,3.9f-.25f*x*x*.5f},{x*.98f,-5.9f,3.6f-.25f*x*x*.5f},.50f),K_ZAHN);return t;}
static Tr krug(V w){Tr t=leer();V p=w-V{0,-.6f,0};float a=ell(p-V{0,-1.2f,0},{5.7f,4.6f,5.4f});a=smin(a,ell(p-V{0,-4.6f,0},{3.9f,1.5f,3.7f}),1.0f);a=smin(a,std::max(hypotf(p.x,p.z)-2.9f,fabsf(p.y-3.4f)-1.7f),1.0f);float r=hypotf(p.x,p.z);a=std::max(a,-std::max(r-2.0f,1.0f-p.y));u(t,a,T_TON);
  u(t,ring(p-V{0,5.0f,0},2.75f,.95f),T_RAND);u(t,std::max(r-2.1f,fabsf(p.y-2.8f)-.2f),T_LOCH);u(t,ring(p-V{0,-.1f,0},5.45f,.32f),T_RAND);return t;}
static Tr gross(V b){Tr t=leer();u(t,stumpf(b,15.55f,8.6f,4.0f),Q_STEIN);u(t,stumpf(b-V{0,0,3.6f},8.9f,8.2f,1.0f),Q_FLACH);return t;}
static Tr blume(V b){Tr t=leer();u(t,ell(b-V{0,0,-1.2f},{5.6f,5.4f,.8f}),V_LAUB);V c=b-V{0,1.4f,0};
  for(int i=0;i<8;i++){float w=(i+.5f)*.785398f,l=6.0f;V d{cosf(w),sinf(w),0};float len2=d.y>0?l-.55f*d.y:l+1.0f*-d.y*.95f;V q=c-d*(len2*.72f)-V{0,0,.45f};float a=q.x*d.x+q.y*d.y,s=-q.x*d.y+q.y*d.x;float sz=q.z+.05f*a*a-.10f*s*s;
    u(t,ell({a,s,sz},{2.6f,1.75f,.75f})*.85f,V_BLATT);}
  u(t,ell(c-V{0,0,1.0f},{2.15f,2.05f,1.3f}),V_MITTE);return t;}
static Tr fels(V b){Tr t=leer();V s{fabsf(b.x),fabsf(b.y),b.z};float m=std::max(std::max(s.x,s.y)-15.5f,(s.x+s.y)*.7071f-16.7f);float w=.25f*sinf(s.x*.8f+.4f)+.25f*sinf(s.y*.9f+1);m+=.35f+w*.8f;
  float z=6.0f*powf(cl(-m/7.5f,0,1),.55f);float k=std::max(m*.9f,(b.z-z)*.62f);k=std::max(k,-b.z-1);
  k=smin(k,ell(s-V{3.6f,11.2f,3.9f},{4.4f,2.6f,2.3f}),2.4f);k=smin(k,ell(s-V{11.6f,2.8f,3.7f},{2.7f,3.9f,2.4f}),2.4f);k=smin(k,ell(s-V{9.9f,9.3f,3.6f},{3.4f,2.6f,2.2f}),2.4f);u(t,k*.85f,R_FELS);return t;}
static Tr schild(V b){Tr t=leer();V s=b;s.x=fabsf(b.x);u(t,kiste(b-V{0,.5f,-1.2f},{1.35f,7.6f,1.0f},.3f),H_PFOST);u(t,kiste(b-V{0,-6.4f,-.8f},{1.5f,1.2f,1.2f},.3f),H_PFOST);
  u(t,kiste(b-V{0,4.0f,.4f},{7.1f,2.35f,1.2f},.45f),H_BRETT);u(t,kiste(b-V{0,-1.6f,.2f},{6.1f,3.3f,1.1f},.35f),H_BRETT);return t;}
static Tr graete(V b){Tr t=leer();u(t,kette(b,{{-3.2f,.2f,0},{1.0f,.45f,0},{5.4f,.1f,0}},{.55f,.5f,.4f},.2f),X_KNO); // Kopf links, Schwanz rechts
  float k=smin(ell(b-V{-5.4f,-.1f,0},{2.0f,1.75f,1.3f}),kegel(b,{-5.9f,-.9f,0},{-7.1f,-1.6f,0},.7f,.3f),.4f);k=std::max(k,-(hypotf(b.x+5.6f,b.y-.45f)-.55f));k=std::max(k,-std::max(fabsf(b.y+.95f+.2f*(b.x+7))-.22f,b.x+5.6f));u(t,k,X_KNO);u(t,ell(b-V{-5.6f,.4f,-.3f},{.7f,.7f,.4f}),K_LOCH);
  for(int i=0;i<4;i++){float x=-2.5f+1.75f*i,h=2.2f-.28f*i;for(int s=-1;s<=1;s+=2)u(t,kette(b,{{x,.3f,.2f},{x+.35f,.3f+s*h*.6f,.5f},{x+.9f,.3f+s*h,.1f}},{.48f,.42f,.22f},.2f),X_KNO);}
  for(int s=-1;s<=1;s+=2)u(t,kegel(b,{5.2f,.1f,0},{7.1f,.1f+s*2.2f,0},.5f,.65f),X_KNO);return t;}
static Tr brocken(V b,float r,int m,float w=0){Tr t=leer();b=rz(b,w);u(t,poly(b,{{-1,.35f,.45f},{-.35f,1,.45f},{.75f,.75f,.5f},{1,-.3f,.4f},{.3f,-1,.35f},{-.7f,-.8f,.4f},{-.15f,.25f,1},{0,0,-1}},r)*.95f,m);return t;}
static Tr zwei(Tr a,Tr b){return a.d<b.d?a:b;}
static Tr splitter(V b,int m){Tr t=leer();V q=rz(b-V{0,.2f,0},.72f);u(t,poly(q*(1.f)-V{0,0,0},{{0,1,.4f},{0,-1,.4f},{1,.35f,.3f},{-1,-.5f,.3f},{0,.1f,1},{0,0,-1}},1.15f)*.9f,m);
  V c{cl(q.x,-1.6f,1.6f),0,0};V e=q-c;t={1e9f,0};u(t,poly(e,{{0,1,.5f},{0,-1,.5f},{1,.35f,.3f},{-1,-.35f,.3f},{0,.1f,1},{0,0,-1}},.95f)*.9f,m);return t;}
int main(int c,char**v){auto auf=[](V p){return bild(p);};auto nz=[](Probe&,V,V,int,float,float){};
  auto deckel=[](Probe&q,V b,V n,int f,float k,float sp){V m=n;V bn=bild(m);if(bn.z>.985f)ueber(q,5,4,.06f+.12f*ss(2,-4,b.y),1.0f,.95f);else if(bn.y<-.3f)ueber(q,3,2,.25f,1,.85f);else if(bn.x>.3f)ueber(q,3,4,.2f,1,.8f);else if(bn.y>.3f)ueber(q,4,5,.45f,1,.7f);};
  Figur N;N.pal=PN;N.st=ST;N.kont=1;N.glanz=5;N.deko=deckel;dazu(N,"N0",[](V b){return wuerfel(b,7.45f,7.45f,5.0f,2.3f,B_GRUEN);},0,1,0,0,auf);alle(N,v[1]);
  Figur R;R.pal=PR;R.st=ST;R.kont=1;R.glanz=5;R.deko=deckel;dazu(R,"R0",[](V b){return wuerfel(b,5.55f,5.55f,3.5f,2.2f,B_GRAU);},0,1,0,0,auf);dazu(R,"R1",[](V b){return wuerfel(b,4.5f,4.5f,2.7f,1.9f,B_GRAU);},0,1,0,0,auf);dazu(R,"R2",[](V b){return wuerfel(b,2.55f,2.55f,1.3f,1.2f,B_GRAU);},0,1,0,0,auf);alle(R,v[1]);
  Figur G;G.pal=PG;G.st=ST;G.kont=1;G.glanz=6;G.deko=[](Probe&q,V b,V n,int f,float k,float sp){float ax=fabsf(b.x);if(q.m==K_KNO){ueber(q,6,4,.1f,1,.8f*ei(b.x,b.y,-1.5f,3.6f,1.9f,1.2f,.7f));ueber(q,6,4,.2f,1,.6f*ei(b.x,b.y,0,-.9f,.5f,.9f,.3f));ueber(q,3,5,.3f,.9f,.65f*strich(b.x,b.y,1.2f,5.6f,.5f,4.2f,.17f)+.65f*strich(b.x,b.y,.5f,4.2f,1.3f,3.1f,.15f));ueber(q,3,1,.3f,.8f,.7f*(b.y<-4.6f)*ss(.0f,.5f,k));}
    if(q.m==Q_STEIN){float d=fabsf(fabsf(b.x)-fabsf(b.y));ueber(q,7,6,.35f,1.0f,.85f*ss(.8f,.35f,d));}
    if(q.m==Q_FLACH){float m=std::max(ax,fabsf(b.y));ueber(q,6,6,0,1.0f,ss(6.9f,7.5f,m));ueber(q,7,2,.12f,1,.8f*ss(7.3f,6.7f,m));}};
  dazu(G,"G0",schaedelding,0,1,0,-.6f,auf);dazu(G,"G1",krug,0,1,0,.1f,[](V p){return rx(p,-.42f);});dazu(G,"G2",gross,0,1,8,-8,auf);
  dazu(G,"G3",[](V b){return zwei(brocken(b-V{0,0,0},1.88f,M_HOLZ,.4f),leer());},0,1,0,0,auf,8,8);dazu(G,"G4",[](V b){return splitter(b,M_HOLZ);},0,1,0,0,auf,8,8);alle(G,v[1]);
  Figur V_;V_.pal=PV;V_.st=ST;V_.kont=1;V_.glanz=4;V_.deko=[](Probe&q,V b,V n,int f,float k,float sp){if(q.m==V_BLATT){V c=b-V{0,1.4f,0};float r=hypotf(c.x,c.y*(c.y<0?.86f:1.08f)),w=atan2f(c.y,c.x)/.785398f;float m=fabsf(w-floorf(w)-.5f);ueber(q,4,4,0,1.06f,.92f*ss(5.3f,6.1f,r));ueber(q,3,1,.45f,.85f,.6f*ss(.07f,.02f,m)*ss(5.2f,4.2f,r));}
    if(q.m==V_MITTE){V c=b-V{0,1.4f,0};ueber(q,5,1,.45f,.9f,.7f*ss(.55f,.95f,sinf(c.x*4.6f)*sinf(c.y*4.6f)*1.3f));}
    if(q.m==R_FELS){float ax=fabsf(b.x),ay=fabsf(b.y),r=std::max(std::max(ax,ay),(ax+ay)*.78f);{float e=std::max(std::max(ax,ay),(ax+ay)*.7071f-1.2f);ueber(q,7,2,.25f,.98f,.55f*ss(10.5f,13.0f,e));ueber(q,2,1,.1f,1.0f,.85f*ss(12.8f,15.0f,e));float lo=ax>ay?ay:ax;ueber(q,2,7,.35f,.95f,.75f*ss(9.8f,12.0f,e)*(lin(lo-2.4f,.8f)+lin(lo-7.0f,.7f)));}
    ueber(q,7,2,.05f,1.0f,.8f*ss(9.2f,7.6f,r+.6f*sinf(ax*1.1f)*cosf(ay*.9f)));
    for(V c:{V{2.2f,5.6f,.55f},V{5.4f,2.0f,.6f},V{4.6f,5.2f,.4f},V{1.2f,1.6f,.5f}}){ueber(q,2,1,.1f,.95f,.8f*ei(ax,ay,c.x,c.y,c.z*1.2f,c.z));ueber(q,6,6,0,1,.6f*ei(ax,ay,c.x+.1f,c.y-c.z*1.3f,c.z,c.z*.35f));}}};
  V_.kst=.7f;dazu(V_,"V0",blume,0,1.05f,0,-.45f,auf);dazu(V_,"V1",fels,0,1,8,-8,auf);alle(V_,v[1]);
  Figur H;H.pal=PH;H.st=ST;H.kont=1;H.glanz=5;H.deko=[](Probe&q,V b,V n,int f,float k,float sp){if(q.m==H_BRETT){float m=0;V bn=bild(n);if(b.y<1.7f&&bn.z>.8f)for(float y:{.25f,-1.5f,-3.2f})for(int i=0;i<4;i++){float x=-3.6f+i*2.4f;m=std::max(m,strich(b.x,b.y,x-.65f,y,x+(i%2?.7f:.5f),y,.42f));}ueber(q,1,1,0,1,.9f*m);ueber(q,5,1,.45f,.9f,.4f*ss(.75f,.95f,sinf(b.y*4.2f+.5f*sinf(b.x*.8f)))*(b.y>1.7f));for(int s=-1;s<=1;s+=2)ueber(q,1,1,0,1,.85f*ei(b.x,b.y,s*5.6f,4.0f,.42f,.42f,.1f));}};
  dazu(H,"H0",schild,0,1,0,.3f,auf);alle(H,v[1]);
  Figur X;X.pal=PX;X.st=ST;X.glanz=1;X.kst=.6f;X.deko=[](Probe&q,V b,V n,int f,float k,float sp){if(q.m==K_LOCH)ueber(q,5,5,0,.9f,1);};
  dazu(X,"X0",graete,0,1,0,.0f,auf,16,8);dazu(X,"X1",graete,0,1,0,0,[](V p){V b=bild(p);return V{-b.y,b.x,b.z};},8,16);alle(X,v[1]);
  Figur Y;Y.pal=PY;Y.st=ST;Y.deko=nz;
  dazu(Y,"Y0",[](V b){return zwei(brocken(b-V{-.9f,.1f,0},2.00f,Y_STEIN),brocken(b-V{2.4f,1.9f,0},0.72f,Y_STEIN,1));},0,1,0,0,auf,8,8);
  dazu(Y,"Y1",[](V b){return brocken(b,2.20f,Y_STEIN,.5f);},0,1,0,0,auf,8,8);dazu(Y,"Y2",[](V b){return brocken(b-V{-.4f,-.4f,0},1.28f,Y_STEIN,.9f);},0,1,0,0,auf,8,8);dazu(Y,"Y3",[](V b){return zwei(zwei(brocken(b-V{1.9f,2.0f,0},0.84f,Y_STEIN,.3f),brocken(b-V{-1.8f,.2f,0},1.00f,Y_STEIN,1.2f)),brocken(b-V{2.0f,-2.1f,0},0.64f,Y_STEIN));},0,1,0,0,auf,8,8);alle(Y,v[1]);
  Figur M;M.pal=PH;M.st=ST;M.kont=1;M.kst=.5f;static const float PM[16][3]={{0},{140,20,120},{40,110,190},{190,120,60},{0,150,0},{0,0,30},{0,90,90},{90,90,0}};M.pal=PM;static Stoff SM[24];for(int i=0;i<21;i++)SM[i]=ST[i];SM[M_DUNK]={2,3,.05f,.95f,.8f,1.08f,.2f};M.st=SM;M.deko=nz;
  dazu(M,"M0",[](V b){return zwei(brocken(b-V{-1.4f,-1.3f,0},1.68f,M_DUNK),brocken(b-V{2.4f,1.9f,0},0.92f,M_DUNK,1));},0,1,0,0,auf,8,8);dazu(M,"M1",[](V b){return zwei(brocken(b-V{-.2f,.2f,0},2.20f,M_DUNK,.5f),brocken(b-V{2.7f,-3.0f,0},0.56f,M_DUNK));},0,1,0,0,auf,8,8);alle(M,v[1]);}
