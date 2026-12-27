// Feuer der Endgegner: Ganons Flammen (065/069), Feuerkugeln des Helmasaurus (062), Mothulas Ringe (056)
#include "boss4_glut.h"
#define FEUER {2,7,6,1}
// Flamme aus Tropfen: d = Abstand (negativ innen), heiss unten in der Mitte
static Px flamme(float d,float y,float unten,float tief,float kern=9){float t=-d/tief*3.f*(.62f+.38f*ss(unten-9,unten-2,y));t=std::max(t,std::min(2.4f-kern*1.9f,t*2.4f)); /* kern: Abstand zur inneren Zunge */return leiter(FEUER,stufe(t),ss(.12f,-.14f,d),1.04f);}
static Px kugel(float x,float y,float cx,float cy,float R,int arme,float dreh){float X=x-cx,Y=y-cy,r=hypotf(X,Y),a=atan2f(Y,X);
  float w=a*arme/6.2831853f+r*.34f+dreh;w-=floorf(w);float z=w<.72f?w/.72f:(1-w)/.28f;float rand=R*(.76f+.24f*z*z);float t=(1-r/rand);
  float hell=3.1f*powf(cl(1-r/(R*.98f),0,1),1.12f)+.55f*(z-.5f)*ss(.05f,.4f,r/R);return leiter(FEUER,stufe(hell),ss(-.02f,.035f,t),1.04f);}
static Px reif(float x,float y,float cx,float cy,float R,float b,float dreh){float X=x-cx,Y=y-cy,r=hypotf(X,Y),a=atan2f(Y,X),d=fabsf(r-R)-b;float t=1.35f+1.0f*sinf(2*a+dreh)-(d+b)/b*.55f+.35f*ss(.2f,-.6f,(r-R)/b);
  Px p=leiter({2,7,6,1},t,ss(.12f,-.12f,d),1.03f);return p;}
int main(int c,char**v){const char*o=v[1];
  bild(o,"f66",16,16,[](float x,float y){float d=li(x,y,8.1f,12.0f,8.4f,11.2f,3.7f,3.3f);d=smin(d,li(x,y,8.0f,10.0f,7.2f,6.6f,2.0f,1.0f),1.2f);d=smin(d,li(x,y,7.2f,6.6f,8.3f,3.4f,1.0f,.05f),.6f);
     d=smin(d,li(x,y,5.6f,10.4f,4.3f,7.4f,1.3f,.05f),.9f);d=smin(d,li(x,y,10.4f,10.2f,11.6f,7.6f,1.4f,.6f),.9f);d=smin(d,li(x,y,11.6f,7.6f,10.9f,5.4f,.6f,.05f),.4f);d=std::min(d,li(x,y,12.6f,4.4f,12.9f,3.6f,.55f,.1f));d=std::min(d,li(x,y,5.2f,5.0f,5.0f,4.2f,.45f,.08f));return flamme(d,y,15.5f,3.5f,smin(li(x,y,8.0f,12.4f,7.7f,8.4f,1.0f,.1f),li(x,y,8.9f,12.2f,10.2f,9.6f,.8f,.1f),.6f));});
  bild(o,"fac",16,16,[](float x,float y){float d=li(x,y,7.8f,12.4f,8.0f,11.8f,3.2f,2.9f);d=smin(d,li(x,y,8.2f,10.8f,9.3f,8.4f,1.9f,.9f),1.0f);d=smin(d,li(x,y,9.3f,8.4f,8.6f,5.6f,.9f,.05f),.5f);d=smin(d,li(x,y,6.2f,10.6f,5.5f,7.2f,1.2f,.05f),.8f);d=std::min(d,li(x,y,10.4f,4.8f,10.1f,3.6f,.62f,.1f));return flamme(d,y,15.f,3.0f,smin(li(x,y,7.8f,12.7f,8.7f,9.0f,.9f,.1f),li(x,y,7.0f,12.2f,6.2f,10.0f,.6f,.1f),.5f));});
  bild(o,"f8e",16,16,[](float x,float y){float d=li(x,y,8.0f,6.2f,7.4f,8.0f,1.9f,1.3f);d=smin(d,li(x,y,7.4f,8.0f,8.0f,11.4f,1.2f,.05f),.6f);d=smin(d,li(x,y,8.4f,5.6f,9.6f,4.0f,1.1f,.05f),.6f);d=std::min(d,li(x,y,11.4f,9.2f,11.7f,8.4f,1.15f,.7f));return flamme(d,y,6.f,1.75f);});
  bild(o,"k0",16,16,[](float x,float y){return kugel(x,y,8,8,7.8f,8,0);});bild(o,"k1",16,16,[](float x,float y){return kugel(x,y,7.6f,7.9f,6.4f,7,.3f);});
  bild(o,"r2",16,16,[](float x,float y){return reif(x,y,8,8,5.1f,1.15f,.6f);});bild(o,"r0",8,8,[](float x,float y){return reif(x,y,4.0f,4.0f,1.55f,.62f,.6f);});bild(o,"r1",8,8,[](float x,float y){return reif(x,y,4,4,2.9f,.85f,.6f);});}
