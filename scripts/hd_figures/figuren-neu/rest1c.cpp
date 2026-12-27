// Fallender Zauberer (041), Eisenkugeln (046), Glasflasche (055), Sessel und Altarschrank (071), Goriya-Maul (044), Kolben des Druckschalters (082)
#include "rest1.h"
enum{N_,W_ROBE,W_HUT,W_BAND,W_BART,W_HAUT,W_SAUM,W_SCHUH,W_INNEN,K_EISEN,F_GLAS,F_LIPPE,T_ROT,T_POLSTER,A_GOLD,A_FELD,A_JADE,A_ROSA,G_FELL,G_HELL,G_MAUL,G_NASE,G_ZAHN,D_STAB};
static const float PW[16][3]={{0},{255,255,255},{164,164,164},{57,49,139},{115,106,197},{41,41,41},{222,139,49},{172,90,32}};
static const float P4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float P3[16][3]={{0},{255,255,255},{180,189,49},{180,98,41},{246,164,106},{41,41,41},{246,123,131},{189,65,74}};
static const float PA[16][3]={{0},{49,49,32},{164,131,32},{238,205,115},{246,180,205},{205,131,164},{106,189,131},{74,139,74}};
static const float PG[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const float PD[16][3]={{0},{255,255,255},{205,90,49},{180,41,41},{230,115,115},{41,41,41},{189,189,205},{123,123,139}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{3,4,.1f,1,.7f,1.08f,.15f},{7,6,.0f,1,.7f,1.1f,.1f},{3,4,.2f,.9f,.8f,1,.2f},{2,1,.25f,1,.85f,1.03f,.1f},{7,6,.35f,1,.9f,1.15f,.1f},{7,6,.4f,1,.85f,1.12f,.2f},{7,5,.55f,.1f,.7f,1.05f,.3f},{5,7,.2f,.5f,.8f,1,0},{5,7,0,.4f,1,1,0},{7,6,.35f,1,.8f,1.06f,1},{6,1,.4f,1,.85f,1.04f,1},{7,6,.0f,.8f,.65f,1.05f,.2f},{6,1,.45f,1,.85f,1.03f,.1f},{2,3,.0f,.62f,.62f,1.04f,1},{1,2,.0f,.16f,.8f,1.1f,.1f},{7,6,.0f,1,.7f,1.1f,1},{5,4,.0f,1,.75f,1.08f,1},{7,6,.0f,.72f,.55f,1.08f,.25f},{6,1,.05f,.35f,.7f,1.06f,.3f},{5,3,.0f,.45f,.7f,1,.2f},{5,7,.0f,.3f,.8f,1,.8f},{1,1,0,0,.8f,1.03f,.3f},{5,5,0,0,1,1,0}};
static Tr leer(){return{1e9f,0};}
// ---- Zauberer: Laengsachse y (Hut oben), liegt schraeg im Bild, Vorderseite +z
static Tr zauber(V p,int f){Tr t=leer();V s=sy(p);float w=f*.5f;
  float g=std::max((sqrtf(p.x*p.x+p.z*p.z)-mixf(2.2f,5.9f,cl((2.0f-p.y)/8.2f,0,1))-.3f*cosf(atan2f(p.x,p.z)*8)*cl((1-p.y)/7,0,1))*.8f,std::max(p.y-2.6f,-6.6f-p.y));float in=std::max(sqrtf(p.x*p.x+p.z*p.z)-mixf(1.6f,5.2f,cl((2.0f-p.y)/8.2f,0,1)),p.y+3.0f);u(t,std::max(g,-in),W_ROBE);u(t,std::max(in+.15f,-(p.y+6.0f)),W_INNEN);
  {float r=mixf(2.2f,5.9f,cl((2.0f-p.y)/8.2f,0,1))+.3f*cosf(atan2f(p.x,p.z)*8)*cl((1-p.y)/7,0,1);u(t,std::max((fabsf(sqrtf(p.x*p.x+p.z*p.z)-r)-.42f),fabsf(p.y+6.2f)-.55f),W_SAUM);}
  u(t,smin(kegel(s,{2.0f,1.8f,0},{5.0f,1.2f+w,2.0f},1.5f,1.7f),kegel(s,{5.0f,1.2f+w,2.0f},{7.6f,3.6f+w,3.0f},1.7f,2.2f),.8f),W_ROBE);{V e=s-V{7.7f,3.8f+w,3.05f};u(t,len(e)-1.95f,W_SAUM);u(t,len(e-V{1.2f,1.3f,.6f})-1.5f,W_HAUT);u(t,kap(e,{1.2f,1.6f,.8f},{2.4f,2.9f,.9f},.5f),W_HAUT);u(t,kap(e,{1.6f,1.2f,.8f},{3.1f,1.6f,.9f},.5f),W_HAUT);}
  for(int i=-1;i<=1;i+=2){V a{i*2.0f,-5,.6f},b{i*3.6f,-8.6f+i*.9f,1.6f+i*.8f};u(t,kegel(p,a,b,1.2f,1.1f),W_ROBE);u(t,ell(rz(p-b-V{i*.4f,-.7f,.6f},i*.35f),{1.5f,2.1f,1.7f}),W_SCHUH);}
  V k=p-V{0,5.0f,.8f},ks=sy(k);u(t,smin(ell(k,{3.2f,3.1f,3.0f}),ell(ks-V{3.0f,-.1f,0},{.8f,1.0f,.7f}),.3f),W_HAUT);u(t,ell(k-V{0,-.5f,3.2f},{.75f,.7f,.75f}),W_HAUT);
  float b=smin(ell(k-V{0,-2.3f,2.0f},{2.8f,1.8f,1.7f}),kegel(k,{0,-2.6f,2.4f},{1.2f,-6.4f,3.6f},2.1f,.4f),.9f);u(t,b,W_BART);u(t,kegel(ks,{.3f,-1.2f,3.3f},{2.6f,-1.9f,2.6f},.62f,.2f),W_BART);u(t,ell(ks-V{2.7f,.2f,-.6f},{1.0f,2.4f,1.9f}),W_BART);u(t,kegel(ks,{.6f,1.3f,2.8f},{2.0f,1.6f,2.3f},.42f,.25f),W_BART);
  V h=rx(k-V{0,2.2f,-.2f},-.18f);float r=sqrtf(h.x*h.x+h.z*h.z);u(t,std::max(r-5.3f,fabsf(h.y-.05f*r-.012f*r*r)-.42f)*.9f,W_HUT);u(t,smin(kegel(h,{0,.2f,0},{0,3.2f,-.3f},3.1f,1.9f),kegel(h,{0,3.2f,-.3f},{1.6f,6.2f,-1.0f},1.9f,.3f),.7f),W_HUT);u(t,ring(h-V{0,.8f,0},2.95f,.55f),W_BAND);return t;}
static Tr kugel(V b,float r){Tr t=leer();u(t,len(b)-r,K_EISEN);return t;}
static Tr flasche(V b){Tr t=leer();float a=smin(ell(b-V{0,-1.6f,0},{4.7f,4.6f,4.4f}),ell(b-V{0,-3.4f,0},{4.5f,2.9f,4.2f}),1.f);a=smin(a,std::max(hypotf(b.x,b.z)-2.6f,fabsf(b.y-3.4f)-1.7f),1.2f);u(t,a,F_GLAS);u(t,ring(b-V{0,4.0f,0},2.5f,.62f),F_LIPPE);float k=std::max(hypotf(b.x,b.z)-3.1f,fabsf(b.y-5.7f)-1.1f)-.25f;u(t,k,T_ROT+0);return t;}
static Tr sessel(V b){Tr t=leer();V p=ry(rx(b,-.30f)-V{0,-.6f,0},.62f); // Vorderseite nach rechts vorn
  for(int x=-1;x<=1;x+=2)for(int z=-1;z<=1;z+=2)u(t,kiste(p-V{x*3.0f,-4.3f,z*2.5f},{.6f,1.4f,.6f},.2f),T_ROT);
  u(t,kiste(p-V{0,-2.2f,0},{3.9f,1.2f,3.3f},.4f),T_ROT);u(t,kiste(p-V{.4f,-.6f,.0f},{3.4f,.75f,3.0f},.6f),T_POLSTER);
  u(t,kiste(p-V{-3.3f,1.6f,0},{.75f,3.9f,3.3f},.5f),T_ROT);u(t,kiste(p-V{-2.6f,2.0f,0},{.6f,2.6f,2.4f},.5f),T_POLSTER);return t;}
// ---- Altarschrank 32x32, Bildraum
static float band(V p,std::initializer_list<V>P,float r,float z,float h){float d=1e9f;const V*a=0;for(const V&e:P){if(a)d=std::min(d,kap({p.x,p.y,0},*a,e,r));a=&e;}V q{std::max(d,0.f),std::max(fabsf(p.z-z)-h,0.f),0};return hypotf(q.x,q.y)+std::min(std::max(d,fabsf(p.z-z)-h),0.f)-.25f;}
static Tr altar(V b){Tr t=leer();V s=sy(b);float x=s.x,y=b.y;auto K=[&](float X,float Y,float hx,float hy,float z,float hz,float r,int m){u(t,kiste(s-V{X,Y,z},{hx,hy,hz},r),m);};
  {float o=std::max(std::max(x-15.0f,(x*.62f+y*.78f)-20.0f),std::max(y-15.0f,-15.2f-y));float un=std::max(std::max(x-14.2f,y+8.8f),-15.2f-y);u(t,std::max(o,fabsf(b.z)-1.6f),A_FELD);(void)un;}
  // Aussenrahmen, Deckel oben, Sockel unten
  u(t,band(s,{{0,13.9f,0},{11.4f,13.9f,0},{13.9f,11.4f,0},{13.9f,8.6f,0}},.75f,1.6f,1.0f),A_GOLD);
  u(t,band(s,{{13.9f,3.2f,0},{12.3f,.6f,0},{12.6f,-7.0f,0},{11.4f,-9.0f,0},{0,-9.0f,0}},.8f,1.6f,1.2f),A_GOLD);
  u(t,band(s,{{13.8f,-9.4f,0},{13.8f,-14.1f,0},{0,-14.1f,0}},.65f,1.4f,.9f),A_GOLD);
  // Schwingen, die sich unten in der Mitte treffen
  u(t,band(s,{{14.2f,8.3f,0},{9.6f,8.0f,0},{5.6f,2.6f,0},{2.2f,-3.6f,0},{0,-5.6f,0}},.75f,2.0f,1.3f),A_GOLD);u(t,band(s,{{13.9f,6.0f,0},{11.0f,5.4f,0},{7.4f,.4f,0},{3.4f,-5.6f,0},{0,-7.6f,0}},.45f,1.6f,1.0f),A_GOLD);
  u(t,band(s,{{10.6f,1.2f,0},{8.6f,-1.6f,0},{12.0f,-1.6f,0}},.42f,1.5f,.7f),A_GOLD);
  for(int i=0;i<3;i++)u(t,ell(b-V{0,2.2f-i*2.2f,2.6f},{1.7f-.35f*i,.8f,1.0f}),A_GOLD);
  // Mittelstein in Fassung, Fenster, Seitensteine
  {V q=b-V{0,9.0f,2};float r=kiste(q,{2.5f,4.6f,1.7f},.9f);u(t,r,A_GOLD);u(t,kiste(q-V{0,.2f,1.5f},{1.35f,3.0f,.8f},.7f),A_JADE);}
  u(t,ell(rz(s-V{9.3f,5.0f,2.4f},.95f),{1.6f,.85f,1.0f}),A_JADE);
  K(8.2f,-4.9f,3.0f,2.2f,1.9f,.9f,.4f,A_JADE);u(t,std::max(std::max(fabsf(x-8.2f)-3.5f,fabsf(y+4.9f)-2.7f),std::max(-std::max(fabsf(x-8.2f)-2.8f,fabsf(y+4.9f)-2.0f),fabsf(b.z-2)-.8f)),A_GOLD);
  {V q=b-V{0,-11.4f,2.6f};float d=std::max(std::max(q.y-1.4f,(fabsf(q.x)*.62f-q.y*.78f)-1.75f),fabsf(q.z)-.6f)-.25f;u(t,d,A_ROSA);u(t,std::max(d-.7f,q.z+.4f),A_GOLD);}return t;}
// ---- Goriya mit offenem Maul: 0 von vorn, 1 Seite nach links
static Tr maul(V b,int f){Tr t=leer(); // nur Rachen und Unterkiefer: die Schnauze zeigt schon der Kopf darueber
  b.y-=f?1.5f:.8f;
  if(f==0){V s=sy(b);u(t,ell(b-V{0,1.0f,-.2f},{2.1f,1.7f,1.2f}),G_MAUL);u(t,ell(b-V{0,.2f,.9f},{1.1f,.7f,.6f}),G_FELL);{V q=b-V{0,.7f,.3f};float r=std::max(ell(q,{2.7f,2.6f,2.2f}),-ell(q-V{0,.9f,.8f},{2.0f,1.9f,3}));u(t,r*.8f,G_HELL);}u(t,kegel(s,{1.35f,-.6f,1.9f},{1.3f,.7f,2.1f},.42f,.08f),G_ZAHN);return t;}
  u(t,ell(b-V{2.2f,.9f,-.4f},{3.1f,1.7f,1.0f}),G_MAUL);u(t,kegel(b,{2.2f,.1f,.3f},{-.2f,.2f,.4f},.6f,.4f),G_FELL);
  u(t,smin(kegel(b,{3.0f,-.6f,0},{-.9f,-1.1f,0},1.35f,.75f),kegel(b,{-.9f,-1.1f,0},{-1.6f,-.5f,0},.75f,.5f),.3f),G_HELL);u(t,kegel(b,{-.9f,-.6f,.8f},{-1.0f,.7f,.9f},.38f,.08f),G_ZAHN);return t;}
static Tr stab(V b,int e){Tr t=leer();float d=fabsf(b.x)-3.9f;if(e)d=smin(kap(b,{0,-9,0},{0,9,0},3.9f),1e9f,.1f);if(e){V q=b;q.y=-q.y;d=std::max(hypotf(b.x,b.z)-3.9f,-(b.y+3.0f)-.25f*0);d=std::max(d,len(V{b.x,std::min(0.f,b.y+.0f),b.z})-3.9f);}else d=hypotf(b.x,b.z)-3.95f;u(t,d,D_STAB);return t;}
int main(int c,char**v){
  Figur W;W.pal=PW;W.st=ST;W.deko=[](Probe&q,V p,V n,int f,float k,float sp){V kk=p-V{0,5.0f,.8f};float x=fabsf(kk.x);
    if(q.m==W_HAUT&&x<3.5f&&kk.y<3&&kk.y>-3&&p.z>2.4f&&p.x*p.x<12){ueber(q,1,1,0,1,ei(x,kk.y,1.2f,.35f,.62f,.72f));ueber(q,5,5,0,1,ei(x,kk.y,1.15f,.3f,.3f,.42f));}
    if(q.m==W_ROBE&&p.y<1){float w=atan2f(p.x,p.z);ueber(q,3,5,.2f,.85f,.4f*ss(.5f,.95f,-cosf(w*8)));float m=ei(fmodf(w*3.2f+30,1.6f)-.8f,p.y,0,-3.6f,.22f,.62f);ueber(q,6,1,.2f,1.05f,.9f*m);}
    if(q.m==W_BART)ueber(q,2,5,.1f,.9f,.35f*ss(.5f,.95f,sinf(p.x*4.2f+p.y*.6f)));if(q.m==W_HUT)ueber(q,7,5,.2f,.9f,.35f*ss(.6f,.95f,sinf(p.y*2.6f+p.x)));};
  auto Z=[&](const char*n,int f,int g,float sc,float ox,float oy,float roll,float yaw,float pit){dazu(W,n,[f](V p){return zauber(p,f);},f,sc,ox,oy,[=](V w){return ry(rx(rz(bild(w),-roll),pit),yaw);},g,g);};
  Z("Z0",0,24,.92f,.5f,.5f,.80f,.25f,-.1f);Z("Z1",1,16,.62f,.3f,.2f,.95f,.2f,-.15f);Z("Z2",2,16,.46f,.0f,-.2f,1.35f,.15f,-.2f);Z("Z3",1,8,.29f,.0f,-.1f,1.9f,0,-.2f);alle(W,v[1]);
  Figur K;K.pal=P4;K.st=ST;K.deko=[](Probe&q,V b,V n,int g,float k,float sp){ // g: 0/1 kleine Kugel, 2/3 Viertel mit Glanz, 4 nur Rand
    float R=g<2?7.5f:15.5f,r=hypotf(b.x,b.y)/R;misch(q,5,7,.10f+.30f*ss(1.0f,.0f,r),mixf(.95f,1.0f,r));ueber(q,7,6,.25f*ss(.86f,.95f,r),1.02f,.85f*ss(.76f,.90f,r)*ss(1.0f,.955f,r));if(g==4)return;
    float ph=(g&1)?.18f:-.12f;float gx=-.36f*R,gy=.40f*R;V d=rz({b.x-gx,b.y-gy,0},.72f+ph);float a=d.x/R,e=d.y/R;float l=sqrtf(a*a/(.36f*.36f)+e*e/(.25f*.25f));float rand=g<2?1:ss(-.3f,-2.2f,b.x)*ss(.3f,2.2f,b.y);
    ueber(q,7,6,.1f,1,rand*.95f*ss(1.15f,.85f,l));ueber(q,6,7,.2f,1.03f,rand*ss(.88f,.62f,l));ueber(q,1,6,.05f,1.05f,rand*ss(.55f,.36f,l));ueber(q,1,6,.3f,1,rand*.9f*ei(b.x,b.y,gx-.20f*R,gy-.36f*R,.07f*R,.10f*R));};
  neu(K,"K0",[](V b){return kugel(b,7.4f);},0,16,16);neu(K,"K1",[](V b){return kugel(b,7.4f);},1,16,16);for(int g=2;g<5;g++)neu(K,"G"+std::to_string(g-2),[](V b){return kugel(b,15.4f);},g,32,32);alle(K,v[1]);
  Figur F;F.pal=P4;F.st=ST;F.deko=[](Probe&q,V b,V n,int g,float k,float sp){if(q.m==T_ROT){misch(q,3,4,.15f+.8f*k,.75f+.3f*k);ueber(q,3,5,.3f,.8f,.4f*ss(.6f,.95f,sinf(b.x*4+b.y*2.2f)));return;}
    if(q.m==F_GLAS){ueber(q,1,6,.45f,1.03f,.85f*ss(.55f,.2f,n.z));ueber(q,7,6,.35f,.95f,.55f*ei(b.x,b.y,.3f,-2.0f,2.6f,2.6f,1.2f));ueber(q,1,1,0,1.05f,.95f*ei(b.x,b.y,-2.3f,-.6f,.62f,1.5f,.2f));ueber(q,1,1,0,1.05f,.9f*ei(b.x,b.y,-2.0f,-3.4f,.45f,.45f,.2f));ueber(q,1,6,.3f,1.03f,.8f*ei(b.x,b.y,2.2f,-3.9f,1.3f,.55f,.3f));}};
  neu(F,"FL",flasche,0,16,16,false,1,0,.1f);alle(F,v[1]);
  Figur S;S.pal=P3;S.st=ST;S.deko=[](Probe&q,V b,V n,int g,float k,float sp){};neu(S,"SE",sessel,0,16,16,false,.98f,.3f,-.2f);alle(S,v[1]);
  Figur A;A.pal=PA;A.st=ST;A.kont=1;A.glanz=3;A.deko=[](Probe&q,V b,V n,int g,float k,float sp){float x=fabsf(b.x);if(q.m==A_JADE)ueber(q,6,4,.35f,1.1f,.6f*ss(.75f,.95f,sinf((x*.8f+b.y)*1.1f)));if(q.m==A_FELD)ueber(q,2,1,.5f,.8f,.5f*lin(sinf(x*1.3f)+.8f*sinf(b.y*1.1f+x*.4f),.16f));};neu(A,"AL",altar,0,32,32,true);alle(A,v[1]);
  Figur G;G.pal=PG;G.st=ST;G.deko=[](Probe&q,V b,V n,int g,float k,float sp){if(q.m==G_FELL)misch(q,3,4,.3f*k,.8f+.25f*k);};neu(G,"M0",[](V b){return maul(b,0);},0,8,8);neu(G,"M1",[](V b){return maul(b,1);},1,8,8);alle(G,v[1]);
  Figur D;D.pal=PD;D.st=ST;D.kst=.5f;D.deko=[](Probe&q,V b,V n,int g,float k,float sp){float x=fabsf(b.x),r=x;if(g&&b.y<0)r=hypotf(b.x,b.y);misch(q,5,5,0,1);ueber(q,3,4,.75f*ss(2.2f,1.2f,r)*(b.x<0?1:.35f),1.05f,ss(.55f,.8f,r)*ss(2.35f,2.1f,r));ueber(q,6,1,b.x<0?.95f:.45f,1,ss(2.75f,3.0f,r));};
  neu(D,"D0",[](V b){return stab(b,0);},0,8,8);neu(D,"D1",[](V b){return stab(b,1);},1,8,8);alle(D,v[1]);}
