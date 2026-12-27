// Titelschwert (Bogen 050): Knauf, Griff, Fluegelparier, Klinge, Spitze in einem Bild 48x128. Ursprung = Klingenmitte, oben.
#include "boss3_form.h"
static const float PS[16][3]={{0},{255,222,106},{74,57,172},{255,148,41},{180,0,32},{24,16,90},{197,197,213},{123,123,197}};
enum{X_NIX,X_STAHL,X_BLAU,X_HELL,X_GOLD,X_ROT,X_STEIN,X_NUT};
static const Stoff SX[]={{5,5,0,0,1,1,0},{7,6,.0f,1,.80f,1.24f,0},{2,7,.0f,.85f,.72f,1.10f,0},{7,6,.0f,1,.70f,1.22f,0},{3,1,.0f,1,.70f,1.12f,0},{4,4,0,0,.75f,1.30f,0},{3,1,.0f,.7f,.8f,1.1f,0},{2,7,.0f,.45f,.85f,1.05f,0}};
static const V LN{-.45f,1.f,.75f};
static float hbr(float y){return y<112?3.75f:y<119?3.75f-(y-112)*(y-112)*.022f:std::max(2.67f-(y-119)*.345f,-1.f);} // halbe Klingenbreite
static Tr schwert(V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float y=p.y,r=hypotf(p.x,p.z);
  // Knauf: Kugel in Fassung mit Zapfen
  u(t,ell(p-V{0,3.9f,0},{3.85f,3.5f,3.85f}),X_BLAU);u(t,ell(p-V{0,.95f,0},{1.5f,.75f,1.5f}),X_HELL);
  u(t,ring(p,{0,5.6f,0},{0,1,0},3.35f,.42f),X_HELL);u(t,ring(p,{0,7.35f,0},{0,1,0},2.2f,.75f),X_GOLD);
  u(t,quader(V{r,y,0},{0,9.0f,0},{4.9f,.75f,9},.6f),X_HELL);
  // Griff mit Laengswulst links und rechts, Wicklung in der Mitte
  float gr=kegel(p,{0,10.f,0},{0,23.f,0},2.6f,2.6f);u(t,gr,X_NUT);
  u(t,kegel(s,{2.75f,10.6f,.5f},{2.75f,22.4f,.5f},.95f,.95f),X_HELL);
  u(t,std::max(kegel(p,{0,10.f,.9f},{0,23.f,.9f},2.15f,2.15f)-.10f*fabsf(sinf(y*1.5707963f)),std::max(10.4f-y,s.x-1.75f)),X_ROT);
  for(int i=0;i<6;i++){V q=p-V{0,11.6f+2.f*i,3.05f};u(t,(fabsf(q.x)*1.1f+fabsf(q.y)*.9f+fabsf(q.z)-.80f)*.55f,X_GOLD);}
  // Parierstange: Fluegel mit drei Federlagen
  float fl=kette(V{s.x,y,p.z*1.25f},{{0,27.6f,0},{6.0f,27.8f,0},{10.4f,30.6f,0},{11.3f,35.0f,0}},{3.1f,3.0f,3.15f,3.3f},1.4f)*.85f;fl=std::max(fl,(y-36.3f));
  fl=std::max(fl,-(ell(s-V{5.9f,34.6f,0},{3.0f,4.6f,9})));u(t,fl,X_BLAU);
  float ob=kette(V{s.x,y,p.z*1.1f},{{1.0f,26.1f,1.7f},{6.4f,26.0f,1.5f},{10.9f,28.9f,1.4f},{12.7f,33.6f,1.4f}},{1.55f,1.75f,1.75f,1.1f},1.2f);u(t,std::max(ob,s.x-14.3f),X_HELL);
  u(t,kette(s,{{3.6f,29.0f,2.7f},{7.0f,29.0f,2.4f},{9.7f,31.4f,2.3f},{10.5f,34.6f,2.2f}},{.35f,.62f,.62f,.25f},.8f),X_GOLD);
  u(t,quader(s,{11.4f,35.75f,0},{3.0f,.55f,2.7f},.35f),X_GOLD);
  // Mittelstueck: Kragen oben, Schild mit Edelstein
  u(t,quader(V{r,y,0},{0,23.7f,0},{3.4f,.75f,9},.5f),X_HELL);
  float sc=ell(p-V{0,30.6f,1.6f},{4.7f,6.4f,3.7f});u(t,sc,X_BLAU);u(t,std::max(sc-.3f,fabsf(ell(p-V{0,30.4f,1.6f},{3.4f,4.6f,9}))-.32f),X_HELL);
  {V q=p-V{0,31.0f,4.9f};u(t,(fabsf(q.x)*1.15f+fabsf(q.y)*.72f+fabsf(q.z)*.8f-2.05f)*.6f,X_STEIN);u(t,std::max((fabsf(q.x)*1.15f+fabsf(q.y)*.72f-2.75f)*.6f,fabsf(q.z+.2f)-.55f),X_GOLD);}
  // Zwinge unter der Parierstange
  u(t,quader(p,{0,37.6f,.2f},{4.1f,1.7f,2.6f},.8f),X_BLAU);u(t,quader(p,{0,36.3f,.3f},{4.2f,.5f,2.9f},.4f),X_HELL);u(t,quader(p,{0,40.4f,.1f},{3.35f,1.5f,2.1f},.6f),X_BLAU);u(t,quader(p,{0,41.9f,.2f},{3.7f,.45f,2.4f},.35f),X_GOLD);
  // Klinge: zwei Schneiden, Mittelgrat mit Hohlkehle. Ab y=46 ueber die Laenge gleich, darum passen alle Kacheln aneinander
  float hb=hbr(y);if(y>41){float dach=p.z-1.55f+.0f+std::max(0.f,s.x-1.55f)*.62f-(s.x<1.55f?0.f:0.f);float kl=std::max(std::max(s.x-hb,(s.x-hb)*.55f+fabsf(p.z)*.83f-.05f),fabsf(p.z)-1.55f+std::max(0.f,s.x-1.5f)*.30f);(void)dach;
    kl=std::max(kl*.8f,std::max(41.8f-y,y-126.6f)*.9f);float nu=kegel(p,{0,40.f,1.95f},{0,113.f,1.95f},.85f,.85f);u(t,std::max(kl,-nu),X_STAHL);if(nu<.06f&&t.m==X_STAHL)t.m=X_NUT;}
  else u(t,41.8f-y,X_STAHL);
  // Blauer Schildfuss mit Stein auf dem Klingenansatz
  {V q=p-V{0,43.2f,1.6f};float a=std::max(fabsf(q.x)*.9f+q.y*.72f-2.3f,-q.y-2.6f)*.75f;u(t,std::max(a,fabsf(q.z)-.55f),X_BLAU);u(t,std::max(fabsf(a)-.2f,fabsf(q.z)-.75f),X_HELL);u(t,ell(q-V{0,-.6f,.5f},{1.0f,1.1f,.6f}),X_STEIN);}
  return t;}
static void deko(Probe&q,V p,V n,int g,float k,float sp){float y=p.y,x=p.x;
  if(q.m==X_STAHL&&y>42){ // Spiegelung: links gold, rechts kuehl; untere Haelfte mit Lichtbaendern
    float un=ss(80.f,90.f,y);
    if(x<-1.0f){ueber(q,1,6,.12f,1.10f,ss(-2.35f,-2.75f,x)*.95f);ueber(q,6,1,.05f,1.24f,.75f*ss(-2.45f,-2.15f,x));
      float b=ss(.35f,.75f,sinf((y-80)*.42f+x*1.1f)+.35f*sinf((y-80)*.17f));ueber(q,1,6,.25f,1.14f,.85f*un*(1-b)*ss(-1.3f,-1.7f,x));ueber(q,6,1,.1f,1.27f,.9f*un*b);}
    if(x>1.0f){ueber(q,7,6,.12f,1.06f,.9f*ss(2.7f,2.4f,x));ueber(q,6,1,.05f,1.22f,ss(2.35f,2.75f,x)*.95f);
      ueber(q,1,6,.15f,1.10f,.9f*ss(80.5f,87.5f,y)*ss(2.45f,2.75f,x));ueber(q,6,1,.1f,1.22f,.75f*ss(104.5f,111.5f,y)*ss(2.6f,2.3f,x));}
    ueber(q,6,1,.1f,1.28f,ss(116.f,122.f,y)*.55f);}
  if(q.m==X_NUT&&y>42)ueber(q,2,5,.12f,1.f,.55f*ss(.5f,.1f,fabsf(x+.25f)));
  if(q.m==X_BLAU){ueber(q,6,6,0,1.25f,.75f*sp);if(y<8)ueber(q,6,6,0,1.28f,.95f*(ei(x,y,-1.1f,2.9f,.85f,.6f)+.6f*ei(x,y,1.6f,5.0f,.5f,.3f)));
    if(y>24&&y<37&&fabsf(x)>4.5f)ueber(q,2,5,.45f,.9f,.55f*ss(.35f,.9f,sinf(fabsf(x)*2.4f-y*1.1f)));}
  if(q.m==X_HELL||q.m==X_STAHL)ueber(q,6,1,.08f,1.30f,.8f*sp*(y<42));
  if(q.m==X_GOLD)ueber(q,1,6,.35f,1.2f,.8f*sp);
  if(q.m==X_STEIN){float d=fabsf(x)*1.15f+fabsf(y-(y>40?42.6f:31.0f))*.72f;misch(q,3,1,cl(.15f+.5f*k-(x>0)*.12f-(y>(y>40?42.6f:31.0f))*.15f,0,1),1.05f);ueber(q,4,3,.3f,1.05f,.75f*ss(1.2f,1.9f,d));ueber(q,1,6,.35f,1.2f,ei(x,y,-.45f,y>40?42.2f:30.0f,.42f,.55f));}
  if(q.m==X_ROT)ueber(q,4,3,.55f,1.15f,.55f*sp);}
int main(int c,char**v){Figur F;F.pal=PS;F.st=SX;F.deko=deko;teil(F,"S",48,128,23.5f,0,0,LN,schwert);alle(F,v[1]);}
