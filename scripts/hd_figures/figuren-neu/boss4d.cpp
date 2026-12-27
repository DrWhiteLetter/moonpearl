// Feuerkugel aus Bogen 031 (Funke 5B/5C, Feuerstange 7E/7F, Feuerschlange 80 samt Spur), kleiner Biri unter Strom, kleine Feuerkugel
#include "boss4_glut.h"
#define FEUER {2,7,6,1}
// Lodernde Kugel wie in boss4a, nur unregelmaessiger. Das Spiel kippt sie laufend um die Mitte 8,8
static Px feuerball(float x,float y){float X=x-8,Y=y-8,r=hypotf(X,Y),a=atan2f(Y,X);float R=7.3f+.18f*sinf(2*a+.8f)+.25f*sinf(3*a-1.1f);
  float w=a*7/6.2831853f+r*.36f+.2f*sinf(2*a);w-=floorf(w);float z=w<.72f?w/.72f:(1-w)/.28f,rand=R*(.79f+.21f*z*z),t=1-r/rand;
  float hell=4.7f*powf(cl(1-r/(R*.95f),0,1),1.35f)+.6f*(z-.5f)*ss(.05f,.45f,r/R);Px p=leiter(FEUER,stufe(hell),ss(-.02f,.035f,t),1.04f);
  float g=1e9f;for(auto&f:{V{2.0f,2.6f,.62f},V{13.9f,1.7f,.55f},V{14.3f,13.3f,.6f},V{2.4f,13.4f,.5f}}){float dx=f.x-8,dy=f.y-8,l=hypotf(dx,dy);dx/=l;dy/=l;g=std::min(g,li(x,y,f.x,f.y,f.x+dx*1.0f-dy*.4f,f.y+dy*1.0f+dx*.4f,f.z,.08f));}
  return drauf(p,leiter(FEUER,stufe(-g*3.6f+.2f),ss(.12f,-.12f,g),1.04f));}
static Px strom(float x,float y){float X=x-4,Y=y-4,r=hypotf(X,Y);float d=1e9f;const float L[7]={3.9f,3.5f,3.9f,3.4f,3.9f,3.6f,3.8f};
  for(int i=0;i<7;i++){float a=i*6.2831853f/7+.35f,c=cosf(a),s=sinf(a),l=L[i],k=i%2?.55f:-.55f;float mx=c*l*.68f-s*k,my=s*l*.68f+c*k;d=std::min(d,std::min(li(X,Y,c*1.2f,s*1.2f,mx,my,.66f,.50f),li(X,Y,mx,my,c*l,s*l,.50f,.10f)));}
  Px z;z.a=6;z.b=1;z.m=ss(.16f,-.02f,d);z.s=1.04f;z.al=std::max(ss(.13f,-.13f,d),.35f*ss(.9f,.0f,d));
  float R=1.85f;Px k=leiter({7,6,1},stufe(2.1f*powf(cl(1-hypotf(X+.45f,Y+.5f)/(R*1.25f),0,1),.8f)),ss(.12f,-.12f,r-R),1.03f);return drauf(z,k);}
static Px klein(float x,float y){float X=x-4,Y=y-4,r=hypotf(X,Y),R=3.7f;if(r>R-.55f){Px p;p.a=p.b=5;p.al=ss(.13f,-.13f,r-R);Px q=leiter(FEUER,.1f,1,1);if(r<R-.45f){q.b=5;q.a=2;q.m=.5f;q.al=1;return q;}return p;}
  return leiter(FEUER,stufe(3.2f*powf(cl(1-hypotf(X+.8f,Y+.8f)/4.1f,0,1),.95f)),1,1.03f);}
int main(int c,char**v){const char*o=v[1];bild(o,"f28",16,16,feuerball);bild(o,"b21",8,8,strom);bild(o,"f31",8,8,klein);}
