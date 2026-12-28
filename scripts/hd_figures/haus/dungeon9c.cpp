// Oberster Abschnitt der Holztreppe in Raum b und 96, schliesst an treppe() aus kueche.cpp an (dort senkrecht gespiegelt benutzt)
// kueche.cpp bringt sein eigenes main mit; dessen Ausgabe wird auf das eine Bild hier umgelenkt
#include "haus.h"
static void nur_antritt(const std::vector<Bild>&,const char*ord);
#define schreibe nur_antritt
#include "kueche.cpp"
#undef schreibe
static Pkt antritt(float x,float y){float X=fabsf(x-16);Pkt p=treppe(x,32-y);if(y>5.5f)return p;Pkt q=ton(9,.95f);
  if(X>=8.6f&&X<=15.5f){float d=-rund2(X-12.05f,y-3.6f,3.45f,2.9f,.6f),g=maser(y*.7f,X*1.2f,147);if(d>0){q=ramp({10,11,12,13},.72f+.14f*g-.09f*(y-2));auf(q,ton(13,1.08f),.75f*ss(1.15f,.7f,d)*ss(3.2f,1.6f,y));float in=-rund2(X-12.05f,y-3.6f,2.0f,1.6f,.3f);auf(q,ton(10,1.f),.75f*strich(in,.12f,.14f));auf(q,ton(9,.9f),.95f*ss(.36f,.14f,d));}
    auf(q,p,ss(6.0f,6.3f,y));}
  else if(X<8){float g=maser(X*.8f,y*1.1f,149);if(y>.8f&&y<2.4f)q=ramp({9,10,11},.55f+.12f*g);else if(y>2.7f)q=p;auf(q,ton(9,.9f),.9f*ss(8.f-.9f,8.f-.4f,X));}
  return q;}
static void nur_antritt(const std::vector<Bild>&,const char*ord){schreibe({{"d9_antritt",4,1,antritt}},ord);}
