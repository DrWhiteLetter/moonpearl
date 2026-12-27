// Trinexx: Felskopf (Blick nach unten, schraeg, seitlich = ein Modell, in der Bildebene gedreht), Rumpfglied, Hals und Schwanzkugeln, Pranke, Feuer-/Eiskopf mit Unterkiefer und Halsglied
#include "boss2_form.h"
static const float PT[16][3]={{0},{255,255,255},{82,82,98},{123,139,148},{123,197,172},{41,41,41},{123,238,172},{82,57,98}};
static const float PE[16][3]={{0},{255,255,255},{74,82,213},{98,189,197},{164,255,222},{41,41,41},{139,213,255},{123,148,255}};
enum{N_NIX,N_FELS,N_HELL,N_VIOLETT,N_KRISTALL,N_LOCH,N_AUGE,N_KRALLE,N_BEIN};
static const Stoff ST[]={{5,5,0,0,1,1,0},{2,3,.0f,.68f,.50f,1.03f,.35f},{3,4,.05f,.85f,.60f,1.06f,.6f},{7,3,.0f,.28f,.60f,1.05f,.4f},{4,6,.15f,1,.70f,1.08f,1},{5,7,.0f,.35f,.7f,1,0},{4,6,.6f,1.f,1.0f,1.15f,1},{4,1,.45f,1,.75f,1.03f,.9f},{2,3,.0f,.65f,.5f,1.0f,.25f}};
// Felskopf von oben, Schnauze nach +y; spiegelgleich in x
static Tr felskopf(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float y=p.y,ri=.10f*rausch(p*.9f);
  // Tropfenform: Schaedelkuppel oben, Kieferspange laeuft unten zum Schnabel zusammen, dazwischen dunkle Hoehlen
  float ku=ell(p-V{0,-4.6f,-1},{12.6f,9.8f,7.6f});u(t,ku+ri,N_VIOLETT);
  u(t,ell(p-V{0,3.4f,-1.6f},{11.6f,9.6f,5.0f}),N_LOCH);
  float ki=kette(s,{{12.0f,-2.4f,-.6f},{10.6f,4.4f,.2f},{5.6f,10.8f,.8f},{0,13.0f,1.0f}},{2.3f,1.9f,1.9f,2.3f},1.5f);u(t,ki+ri,N_FELS);
  u(t,kette(s,{{11.4f,3.4f,2.4f},{6.6f,9.6f,3.2f},{2.6f,12.0f,3.6f}},{.35f,.85f,.4f},.6f),N_HELL);
  u(t,ell(p-V{0,13.2f,2.0f},{2.5f,2.0f,2.4f})+ri*.5f,N_FELS);
  // Oberschnabel und Backenschuppen
  float sn=kegel(p,{0,-1.0f,1.6f},{0,9.8f,2.6f},5.2f,1.9f);u(t,sn+ri*.5f,N_FELS);
  for(int i=0;i<2;i++){V q=rz(s-V{9.6f-.6f*i,-7.2f+5.4f*i,3.2f+.4f*i},-.75f+.55f*i);u(t,ell(q,{3.9f,2.7f,2.6f})+ri*.6f,i?N_BEIN:N_FELS);}
  // Glutaugen in den Hoehlen
  u(t,ell(rz(s-V{6.7f,4.9f,2.8f},.75f),{2.3f,1.25f,1.4f}),N_AUGE);
  // Kristallener Reif um die Stirn, geht in die Brauenleisten ueber und laeuft auf der Nase zusammen
  u(t,kette(s,{{1.9f,-13.2f,2.6f},{4.6f,-11.0f,5.0f},{6.9f,-6.6f,6.4f},{6.6f,-2.0f,7.2f}},{.55f,1.0f,1.15f,1.0f},.8f),N_HELL);
  u(t,kette(s,{{10.2f,-1.4f,4.2f},{7.0f,.6f,6.8f},{4.4f,3.6f,7.2f},{1.9f,8.6f,5.6f}},{.6f,1.5f,1.3f,.5f},.8f),N_HELL);
  // Mittelkamm: Halbkugelbuckel, Kristalle, Nasengrat
  u(t,ell(p-V{0,-6.2f,5.4f},{4.4f,5.0f,3.6f})+ri*.4f,N_BEIN);u(t,kette(p,{{0,-2.4f,7.6f},{0,3.0f,7.8f},{0,9.4f,5.6f}},{1.7f,1.45f,.6f},1.f),N_HELL);
  for(int i=0;i<3;i++){static const float yy[]={-8.8f,-4.8f,1.2f},zz[]={9.0f,9.6f,9.6f},rr[]={1.5f,1.9f,1.35f};V q=p-V{0,yy[i],zz[i]};float d=fabsf(q.x)*.80f+fabsf(q.y)*(i==2?.34f:.55f)+fabsf(q.z)*.55f-rr[i]*.95f;u(t,d*.85f,N_KRISTALL);}
  // Zaehne an der Kieferspange
  for(int i=0;i<2;i++){V a{6.4f-3.0f*i,9.6f+1.9f*i,2.6f};u(t,kegel(s,a,a+V{-.9f+.5f*i,-2.3f,1.2f},.75f,.10f),N_KRALLE);}
  return t;}
// Rumpfglied der fliegenden Form: vierfach gespiegelt
static Tr glied(V p){Tr t{1e9f,0};V s{fabsf(p.x),fabsf(p.y),p.z};float ri=.08f*rausch(p);float k=ell(p,{15.2f,15.2f,9.0f});u(t,k+ri,N_VIOLETT);
  u(t,ell(p-V{s.x>0?0.f:0.f,0,4.5f},{6.2f,14.2f,6.0f})+ri,N_FELS);u(t,ell(s-V{9.6f,0,4.2f},{4.0f,6.2f,4.0f})+ri,N_BEIN);u(t,ring(V{s.x,s.y,p.z},{9.4f,0,5.6f},norm({.45f,0,1}),5.2f,.75f),N_HELL);
  u(t,kette(s,{{5.6f,0,8.2f},{6.0f,7.0f,7.4f},{4.2f,13.0f,3.4f}},{1.1f,1.1f,.6f},.8f),N_HELL);u(t,kette(s,{{0,4.6f,9.6f},{5.0f,4.8f,8.8f}},{1.1f,.9f},.5f),N_HELL);
  {V q=s-V{0,10.0f,7.6f};u(t,(fabsf(q.x)*.70f+fabsf(q.y)*.62f+fabsf(q.z)*.55f-2.0f)*.85f,N_KRISTALL);}{V q=p-V{0,0,10.4f};u(t,(fabsf(q.x)*.62f+fabsf(q.y)*.55f+fabsf(q.z)*.6f-1.7f)*.85f,N_KRISTALL);}return t;}
// Kugelglied des Halses/Schwanzes, Kristall oben
static Tr kugel(V p,float r,bool kopf){Tr t{1e9f,0};float g=r/7.6f;V q=p*(1/g);V s=q;s.x=fabsf(q.x);float ri=.08f*rausch(q);auto U=[&](float d,int m){u(t,d*g,m);};
  U(ell(q,{7.3f,7.4f,6.4f})+ri,N_VIOLETT);
  for(int i=0;i<2;i++)U(kette(s,{{1.6f+2.6f*i,-5.6f+.9f*i,3.4f-.8f*i},{2.6f+2.9f*i,-.4f,6.2f-1.7f*i},{1.8f+2.7f*i,5.2f-1.0f*i,3.8f-.9f*i}},{.55f,1.35f,.5f},.8f),i?N_FELS:N_BEIN);
  U(kette(s,{{0,2.6f,6.6f},{3.2f,3.5f,5.6f},{6.0f,2.4f,3.0f}},{.75f,.8f,.4f},.6f),N_HELL);
  V k=q-V{0,-2.6f,6.0f};U((fabsf(k.x)*.78f+fabsf(k.y)*.50f+fabsf(k.z)*.5f-1.9f)*.85f,N_KRISTALL);
  if(kopf){U(ell(s-V{4.0f,3.6f,5.0f},{1.2f,.95f,1.0f}),N_AUGE);U(ell(q-V{0,5.6f,4.6f},{1.8f,.8f,1.3f}),N_LOCH);}
  return t;}
// Pranke im Kasten 16x32 (Kante innen rechts)
static Tr pranke(V p){Tr t{1e9f,0};float ri=.10f*rausch(p);u(t,kegel(p,{10.3f,5.4f,-1.6f},{9.6f,14.0f,-.4f},4.4f,4.0f)+ri,N_BEIN);
  u(t,kegel(p,{9.4f,13.0f,.2f},{8.0f,22.0f,1.0f},4.0f,4.3f)+ri,N_BEIN);
  for(int i=0;i<3;i++){V m{9.5f-.7f*i,10.6f+4.2f*i,3.2f+.5f*i};u(t,ell(rz(p-m,.12f),{3.7f,2.7f,2.0f})+ri,i&1?N_VIOLETT:N_FELS);u(t,kette(p,{m+V{-3.4f,.9f,.6f},m+V{0,2.1f,1.7f},m+V{3.2f,.7f,.6f}},{.35f,.62f,.35f},.5f),N_HELL);}
  u(t,ell(p-V{7.6f,24.4f,1.6f},{5.6f,3.7f,4.2f})+ri,N_FELS);
  static const float K[3][4]={{4.0f,25.4f,1.7f,30.2f},{8.0f,26.6f,7.4f,31.2f},{11.8f,25.2f,13.6f,30.0f}};for(auto&k:K){V a{k[0],k[1],4.0f},m{k[0]+(k[2]-k[0])*.45f+(k[2]>k[0]?.7f:-.7f)*(k[0]!=8.0f),k[1]+2.4f,5.6f},e{k[2],k[3],4.8f};u(t,kegel(p,a+V{(7.6f-k[0])*.35f,-2.6f,-.6f},a,1.7f,1.7f),N_FELS);u(t,kette(p,{a,m,e},{1.35f,1.15f,.10f},.5f),N_KRALLE);}
  {V q=p-V{8.0f,21.6f,5.6f};u(t,(fabsf(q.x)*.78f+fabsf(q.y)*.5f+fabsf(q.z)*.5f-1.45f)*.85f,N_KRISTALL);}
  return t;}
// ---- Feuer-/Eiskopf: dieselben Kacheln in Rot und Blau; Farbe 3 meiden (gruen in der Feuerreihe) ----
enum{O_NIX,O_HAUT,O_PLATTE,O_SPITZE,O_MAUL,O_ZAHN,O_AUGE,O_ZUNGE,O_LOCH};
static const Stoff SO[]={{5,5,0,0,1,1,0},{2,7,.0f,.95f,.60f,1.06f,.5f},{7,6,.0f,.95f,.65f,1.05f,1},{6,4,.15f,1,.75f,1.05f,1},{5,2,.0f,.5f,.8f,1,0},{4,1,.6f,1,.85f,1.03f,.6f},{4,1,.3f,.9f,1.05f,1.12f,1},{6,4,.35f,1,.9f,1.15f,.8f},{5,5,0,0,.9f,1,0}};
static Tr drache(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float y=p.y; // Kasten 32x24, Mitte x=0
  float k=ell(p-V{0,6.6f,-.5f},{6.6f,6.0f,5.6f});k=smin(k,ell(s-V{7.0f,6.0f,-1.0f},{3.4f,3.8f,3.4f}),1.2f);k=smin(k,kegel(p,{0,9.0f,1.6f},{0,16.4f,2.6f},4.6f,2.7f),1.2f);u(t,k,O_HAUT);
  // Oberkiefer: Hoehlen seitlich dunkel, Lefzen
  u(t,ell(rz(s-V{4.4f,11.6f,3.0f},.30f),{1.9f,3.5f,2.2f}),O_MAUL);u(t,ell(rz(s-V{4.3f,10.6f,4.5f},.45f),{1.35f,.85f,1.0f}),O_AUGE);
  u(t,kette(s,{{8.0f,9.4f,1.2f},{6.9f,14.6f,2.0f},{4.0f,19.4f,2.4f},{0,21.6f,2.6f}},{1.3f,1.35f,1.35f,1.5f},.8f),O_HAUT);u(t,kette(s,{{7.6f,11.4f,2.2f},{6.2f,15.8f,3.0f},{3.4f,19.4f,3.6f}},{.5f,.7f,.5f},.6f),O_PLATTE);
  // Brauenplatten und Hoerner nach hinten
  u(t,kette(s,{{1.4f,9.4f,5.6f},{4.6f,8.0f,5.2f},{7.8f,6.0f,3.2f}},{1.0f,1.25f,.9f},.7f),O_PLATTE);u(t,kette(s,{{6.2f,4.6f,2.0f},{9.0f,3.0f,2.4f},{10.0f,.9f,2.4f}},{1.8f,1.25f,.12f},.6f),O_SPITZE);
  // Nasenruecken: helle Platte, vorn spitz
  u(t,kette(p,{{0,2.6f,4.6f},{0,8.0f,6.6f},{0,14.0f,6.0f},{0,18.0f,5.0f}},{1.7f,2.7f,1.9f,.8f},1.f),O_PLATTE);
  for(int i=0;i<3;i++){float yy=4.0f+i*3.3f;V q=p-V{0,yy,8.0f+.9f*(i==1)-.3f*i};u(t,(fabsf(q.x)*.7f+fabsf(q.y)*.6f+fabsf(q.z)*.5f-(1.7f-.2f*i))*.85f,O_SPITZE);}
  u(t,ell(s-V{1.15f,15.8f,7.2f},{.5f,.8f,.8f}),O_LOCH);
  u(t,kegel(s,{4.7f,17.2f,4.0f},{4.4f,20.4f,4.6f},.8f,.10f),O_ZAHN);u(t,kegel(s,{2.2f,19.2f,4.6f},{2.1f,21.8f,5.0f},.7f,.10f),O_ZAHN);u(t,kegel(s,{6.4f,14.6f,3.4f},{6.5f,17.2f,3.6f},.65f,.10f),O_ZAHN);
  return t;}
static Tr kiefer(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float a=kegel(p,{0,2.0f,-1},{0,10.6f,0},5.2f,2.6f);u(t,a,O_HAUT);u(t,kegel(p,{0,1.8f,2.2f},{0,9.8f,2.4f},3.6f,1.4f),O_MAUL);u(t,kegel(p,{0,1.4f,4.2f},{0,9.0f,3.6f},2.3f,.9f),O_ZUNGE);
  u(t,kegel(s,{3.9f,5.4f,2.6f},{4.0f,3.2f,4.6f},.75f,.1f),O_ZAHN);u(t,kegel(s,{2.6f,9.4f,2.4f},{2.6f,7.4f,4.6f},.7f,.1f),O_ZAHN);return t;}
static Tr halsring(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,ell(p,{5.6f,5.7f,4.8f}),O_HAUT);u(t,kette(s,{{0,-4.2f,3.0f},{3.4f,-2.6f,3.4f},{4.7f,1.4f,2.4f},{3.8f,4.2f,1.0f}},{1.25f,1.2f,1.0f,.5f},.7f),O_PLATTE);V q=p-V{0,-1.6f,5.2f};u(t,(fabsf(q.x)*.75f+fabsf(q.y)*.5f+fabsf(q.z)*.5f-1.45f)*.85f,O_SPITZE);u(t,kette(s,{{0,2.8f,4.6f},{2.6f,3.0f,3.6f}},{.8f,.45f},.4f),O_PLATTE);return t;}
int main(int c,char**v){const V LO{0,.62f,.95f};
  {Figur F;F.pal=PT;F.st=ST;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){
     if(q.m==N_FELS||q.m==N_VIOLETT||q.m==N_BEIN){float r=rausch(p*1.15f);ueber(q,5,7,.45f,1.f,.55f*ss(.10f,.02f,fabsf(r-.18f))*ss(.1f,.5f,k));ueber(q,3,4,.35f,1.02f,.40f*ss(.55f,.85f,r)*k);ueber(q,7,2,.2f,1.f,.45f*ss(.4f,.1f,k));}
     if(q.m==N_AUGE){if(g==1){V o=rz(V{fabsf(p.x)-6.7f,p.y-4.9f,0},.75f);ueber(q,6,1,.75f,1.1f,ei(o.x,o.y,0,0,1.7f,.8f,.5f));ueber(q,5,5,0,.8f,ei(o.x,o.y,-.2f,0,.42f,1.1f,.15f));}else ueber(q,1,1,0,1.05f,.8f*ss(.6f,1.f,k));}};
   auto R=[&](std::string n,float w){auto in=[=](V p){return rz(p,w)*(1/.985f);};teil(F,n,32,32,16,16,1,LO,[=](V p){Tr t=felskopf(in(p));t.d*=.985f;return t;},in);};
   R("R0",0);R("R1",-.78539816f);R("R2",-1.57079633f);
   teil(F,"R3",32,32,16,16,0,LO,glied);
   const V LN{-.45f,1.f,.75f};teil(F,"B0",16,16,8,8,0,LN,[](V p){return kugel(p,7.6f,true);});teil(F,"B1",16,16,8.2f,8,0,LN,[](V p){return kugel(p,6.6f,false);});teil(F,"B2",16,16,8,8,0,LN,[](V p){return kugel(p,5.1f,false);});
   teil(F,"P0",16,32,0,0,0,LN,pranke);alle(F,v[1]);}
  {Figur F;F.pal=PE;F.st=SO;F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==O_HAUT){float a=sinf(p.x*2.7f+p.y*1.6f)*sinf(p.y*2.7f-p.x*1.6f);ueber(q,2,5,.35f,1.f,.45f*ss(.10f,.02f,fabsf(a)));ueber(q,7,6,.3f,1.f,.30f*ss(.4f,.8f,a)*k);}if(q.m==O_AUGE)ueber(q,5,5,0,.8f,ei(fabsf(p.x),p.y,4.1f,10.8f,.35f,.75f,.15f));};
   const V LN{-.45f,1.f,.75f};teil(F,"O0",32,24,16,0,0,MITTE,drache);teil(F,"O1",16,16,8,0,0,LN,kiefer);teil(F,"O2",16,16,8,8,0,LN,halsring);alle(F,v[1]);}}
