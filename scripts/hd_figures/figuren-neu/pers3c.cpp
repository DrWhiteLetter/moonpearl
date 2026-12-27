// Zelda im Bogen 085 (liegend, gesenkter Kopf, stehend, mit ausgestrecktem Arm) aus zelda.cpp; Landstreicher (055)
#include "pers3_h.h"
namespace Z{
#define main zelda_haupt
#define alle(F,o) return ::alle(F,o),0
#include "zelda.cpp"
#undef alle
#undef main
}
static const float R4[16][3]={{0},{255,255,255},{222,98,98},{180,98,41},{246,164,106},{41,41,41},{180,148,255},{82,115,205}};
static const float R5L[16][3]={{0},{172,139,255},{222,24,49},{172,90,32},{246,164,106},{41,41,41},{255,255,255},{172,139,255}}; // Farbreihe der Zeremonie: 6 weiss, 1 und 7 flieder
static void zeldadeko(Probe&q,V p,V n,int ges,float k,int st,int zu){using namespace Z; // Muster wie in zelda.cpp; st = Stickfarbe
  if(q.m==Z_HAUT&&ges){if(zu){GP g;g.auge=2;g.dick=.24f;g.ba=3;g.bb=5;g.brau=-.08f;g.mund=1;g.wange=3;antlitz(q,p,mixf(.95f,1.1f,k),g);}else gesicht(q,p,mixf(.9f,1.08f,k),7,0,3,true);}
  if(q.m==Z_HAAR){float w=.5f+.5f*sinf(atan2f(p.x,-p.z)*22+p.y*.8f+2*sinf(p.y*.5f)),gl=ss(.72f,1,1-fabsf(n.y-.5f)*1.5f);ueber(q,3,4,cl(-.02f+.30f*k+.34f*(w-.5f)+.55f*gl*k,0,1),mixf(.50f,1.0f,k)+.16f*gl,.8f);}
  if((q.m==Z_KLEID||q.m==Z_BAHN)&&!ges){float w=atan2f(p.x,p.z),y=p.y,m=ss(.16f,.06f,fabsf(y-1.75f-.28f*sinf(w*14)))*.7f;if(q.m==Z_BAHN)m=std::max(ei(p.x,y,0,2.7f,.62f,.35f),std::max(ei(p.x,y,.5f,2.15f,.3f,.3f),std::max(ei(p.x,y,-.5f,2.15f,.3f,.3f),ei(p.x,y,0,3.25f,.3f,.3f))));ueber(q,st,6,st==7?.2f:0,mixf(.7f,1.0f,k),m*.85f);}}
int main(int c,char**v){using namespace Z;const char*A=v[1];char*za[]={v[0],v[1]};auto will=[&](const char*n){return c<3||strstr(v[2],n);};
  static Stoff L[13];for(int i=0;i<13;i++)L[i]=Z::ST[i];L[Z_REIF]={7,6,.35f,1,.85f,1.05f,1};L[Z_STEIN]={2,6,0,.35f,.8f,1.15f,1};L[Z_KLEID]={7,6,.10f,.85f,.70f,1.03f,0};L[Z_BAHN]={7,6,.5f,1,.8f,1.03f,0};L[Z_MIEDER]={7,2,.45f,.25f,.72f,1.05f,0};L[Z_AERMEL]={7,6,.45f,1,.8f,1.03f,0};L[Z_SAUM]={7,6,0,.25f,.62f,.98f,0};
  if(will("zelda")){zelda_haupt(2,za); // K0, B0 usw. unveraendert
    Figur F;F.pal=R5L;F.st=L;F.deko=[](Probe&q,V p,V n,int g,float k,float){if(g==3){Probe r=q;(void)r;} // Kopf und Leib nach Werkstoff
        zeldadeko(q,p,n,g?1:0,k,7,g==1);};
    // liegend: ganzes Modell gekippt, Kopf links
    auto liegt=[&](const char*n,float roll,float yaw,float sc,Pose P,float ox,float oy,bool haengt){
      auto T=[=](V p){V q=rx(p,KAM);return ry(rz(q*(1/sc),-roll),-yaw);};auto kp=[=](V q){return rx(ry(q-V{0,13.2f,.6f},.12f)*(1/.94f),.02f);};
      F.teile.push_back({n,[=](V p){V q=T(p);Tr t=leib(q,P);if(t.m==Z_BODEN)t.d=1e9f;
          for(int s=-1;s<=1;s+=2){V f=q-V{s*1.5f,-.1f,.9f};u(t,ell(f,{1.15f,1.5f,1.0f}),Z_HAND);}
          if(haengt)u(t,smin(kegel(q,{-3.6f,7.4f,.6f},{-6.0f,8.4f,1.4f},.85f,.8f),kegel(q,{-6.0f,8.4f,1.4f},{-7.0f,8.3f,1.6f},.8f,.65f),.2f),Z_AERMEL),u(t,ell(q-V{-7.6f,8.2f,1.7f},{1.0f,.85f,.8f}),Z_HAND);
          Tr k=kopfZ(kp(q));k.d*=.94f;u(t,k.d,k.m);t.d*=sc;return t;},
        [=](V p){V q=T(p);return q;},ox,oy,1,24,16});};
    // Koordinaten fuer das Muster: Kopfstoffe im Kopfsystem, Kleid im Leibsystem
    F.deko=[=](Probe&q,V p,V n,int g,float k,float){if(q.m==Z_HAUT&&p.y<9)return;if(q.m==Z_HAUT||q.m==Z_HAAR){V h=rx(ry(p-V{0,13.2f,.6f},.12f)*(1/.94f),.02f);zeldadeko(q,h,n,1,k,7,1);}else zeldadeko(q,p,n,0,k,7,1);};
    liegt("ZL0",1.42f,.25f,.98f,{0,.2f,.2f},6.7f,-1.5f,false);liegt("ZL1",1.62f,.12f,.92f,{0,-.3f,.2f},7.6f,.7f,true);alle(F,A);
    // gesenkter Kopf
    Figur G;G.pal=R5L;G.st=L;G.deko=[](Probe&q,V p,V n,int g,float k,float){zeldadeko(q,p,n,1,k,7,1);};{auto T=[](V p){return rx(p*(1/.90f),-.32f);};G.teile.push_back({"ZK4",[=](V p){Tr t=kopfZ(T(p));t.d*=.90f;return t;},T,0,-.5f,1});}alle(G,A);
    // Seitenansicht mit ausgestrecktem Arm nach links oben
    Figur B;B.pal=R5L;B.st=L;B.deko=[](Probe&q,V p,V n,int g,float k,float){zeldadeko(q,p,n,0,k,7,0);};
    for(int i=0;i<2;i++){auto T=[](V p){return ry(p,1.05f);};float sw=i?-.4f:.5f;B.teile.push_back({i?"ZB1":"ZB0",[=](V p){V o=T(p);Tr t=leib(o,{-1.05f,sw,i?-.6f:.5f});V a=ry(V{-2.0f,7.9f,1.4f},-1.05f);(void)a;V h{-6.6f,10.6f,.6f},s{-2.2f,8.0f,1.2f};V q=p;u(t,kegel(q,s,h,.95f,.72f),Z_AERMEL);V d=norm(h-s);u(t,kegel(q,h-d*2.0f,h-d*1.4f,1.05f,1.05f),Z_STEIN);u(t,smin(ell(q-h-d*.1f,{1.05f,1.05f,1.05f}),kegel(q,h+d*.4f,h+d*1.0f+V{-.2f,-.3f,.2f},.5f,.35f),.3f),Z_HAND);return t;},T,.6f,-5.4f,0});}alle(B,A);}
  if(will("stromer")){static Stoff S[H_ANZ],K_[H_ANZ];for(auto&x:S)x={5,5,0,0,1,1,0};
    S[H_HAUT]={3,4,.70f,1,.92f,1.1f,0};S[H_HAAR]={3,4,0,.12f,.36f,.88f,0};S[H_WAMS]={6,1,.0f,.75f,.66f,1.04f,0};S[H_SAUM]={6,7,.3f,0,.7f,1.0f,0};S[H_AERM]={6,1,.15f,.85f,.7f,1.04f,0};S[H_KRAGEN]={6,1,.4f,1,.8f,1.04f,0};S[H_GURT]={3,4,0,.3f,.45f,.95f,.2f};S[H_GOLD]={3,4,.4f,1,.8f,1.2f,.8f};S[H_HEMD]={3,4,.4f,.9f,.8f,1.05f,0};S[H_HOSE]={7,6,0,.25f,.5f,1.05f,0};S[H_SCHUH]={2,4,0,.35f,.55f,1.05f,.2f};S[H_HAND]={3,4,.6f,1,.85f,1.1f,0};S[H_BAHN]={3,4,0,.1f,.6f,.95f,0};
    for(int i=0;i<3;i++){Figur F;F.pal=R4;F.st=S;bool wach=i==2,arm=i==1;const float ro=1.22f,sc=.93f;KP K;K.haar=6;K.bart=3;K.nase=.95f;K.ohr=1.7f;K.pitch=0;BP P;P.saum=3.4f;P.breit=1.1f;P.hl={-3.4f,5.2f,3.2f};P.hr={3.6f,4.8f,3.0f};if(arm)P.hr={7.2f,9.6f,1.6f};P.fl={-1.8f,.2f,1.0f};P.fr={2.2f,.9f,.6f};
      auto T=[=](V p){V q=rx(p,KAM);return ry(rz(q*(1/sc),-ro),-.12f);};auto kp=[=](V q){return rx(ry(rz(q-V{.2f,14.3f,1.2f},.10f),.05f),.68f);};
      F.deko=[=](Probe&q,V p,V n,int g,float k,float){V h=kp(p);if(q.m==H_HAUT&&p.y>8.8f){GP g2;g2.auge=wach?1:2;g2.zwinker=1;g2.iris=3;g2.dick=.42f;g2.ba=3;g2.bb=5;g2.brau=.08f;g2.falten=1;g2.mund=0;antlitz(q,h,mixf(.9f,1.08f,k),g2);ueber(q,2,4,.55f,1.03f,.55f*ei(h.x,h.y,0,-2.7f,.9f,.6f,.6f));}
        if(q.m==H_HAAR){haarglanz(q,h,n,k,3,4,0,.22f,.42f,.95f,0,0);}
        if(q.m==H_HOSE){float x=p.x-1.7f,y=p.y-3.0f,m=ss(.8f,.7f,std::max(fabsf(x),fabsf(y)))*(p.z>0);ueber(q,6,1,.15f,mixf(.75f,1.05f,k),m);ueber(q,5,7,.3f,1,m*ss(.5f,.6f,std::max(fabsf(x),fabsf(y)))*ss(0,.4f,sinf((x+y)*11)));}
        if(q.m==H_WAMS&&p.z>0){float x=p.x+1.6f,y=p.y-7.0f,m=ss(.7f,.6f,std::max(fabsf(x),fabsf(y)));ueber(q,3,4,.35f,mixf(.75f,1.0f,k),m);}};
      F.teile.push_back({i==0?"HL0":i==1?"HL1":"HL2",[=](V p){V q=T(p);Tr t=leibM(q,P);Tr k=kopfM(kp(q),K);u(t,k.d,k.m);t.d*=sc;return t;},T,7.0f,-3.4f,1,24,16});alle(F,A);}}
}
