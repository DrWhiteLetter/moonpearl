// Vitreous-Blitz (061), Trinexx-Eisatem (063), Kholdstare-Funken (060), Blinds Laser (044)
#include "boss4_glut.h"
struct P2{float x,y;};
// Blitz: gezackter weisser Kern mit farbigem Hof. An den Kachelecken schmal und an fester Stelle, damit die Stuecke aneinander passen
static Px blitz(float x,float y,std::initializer_list<P2>L,std::initializer_list<P2>Z){float d=1e9f,k=1e9f;auto p=L.begin();int n=(int)L.size();
  for(int i=0;i+1<n;i++){float r1=i==0?.42f:.85f,r2=i+2==n?.42f:.85f;d=std::min(d,li(x,y,p[i].x,p[i].y,p[i+1].x,p[i+1].y,r1,r2+.001f));k=std::min(k,li(x,y,p[i].x,p[i].y,p[i+1].x,p[i+1].y,r1*.45f,r2*.45f+.001f));}
  auto z=Z.begin();for(size_t i=0;i+1<Z.size();i+=2){d=std::min(d,li(x,y,z[i].x,z[i].y,z[i+1].x,z[i+1].y,.6f,.08f));k=std::min(k,li(x,y,z[i].x,z[i].y,z[i+1].x,z[i+1].y,.22f,.02f));}
  Px q;q.a=4;q.b=1;q.m=ss(.16f,-.10f,k);q.s=1.05f;q.al=std::max(ss(.16f,-.16f,d),.34f*ss(1.1f,.0f,d)*ss(0,1.8f,std::min(y,16-y)));return q;}
static float stern4(float X,float Y,float r){X=fabsf(X)/r;Y=fabsf(Y)/r;return (sqrtf(X)+sqrtf(Y)-1)*r*.5f;}
static float flocke(float X,float Y,float r){float d=1e9f;for(int i=0;i<3;i++){float a=1.5707963f+i*1.0471976f,c=cosf(a),s=sinf(a),u=fabsf(X*c+Y*s),w=fabsf(-X*s+Y*c);d=std::min(d,std::max(w-.23f,u-r));float q=(u-r*.55f);d=std::min(d,std::max(fabsf(w-q)*.7071f-.17f,std::max(-q,q-r*.30f)));}return std::min(d,hypotf(X,Y)-.55f);}
struct St{float x,y,r;int art;};
static Px funken(float x,float y,std::initializer_list<St>L,int hof,int hell){Px b;for(auto&s:L){float X=x-s.x,Y=y-s.y,d=s.art==2?hypotf(X,Y)-s.r:s.art?flocke(X,Y,s.r):stern4(X,Y,s.r);float r=hypotf(X,Y)/s.r;Px q;q.a=hof;q.b=r<.55f?1:hell;if(r<.55f){q.a=hell;q.m=ss(.6f,.2f,r);}else q.m=ss(1.05f,.6f,r);q.s=1.05f;q.al=std::max(ss(.12f,-.12f,d),.38f*ss(1.15f,.25f,r)*(s.art!=2));if(q.al>b.al)b=q;}return b;}
static Px laser(float d){Px q;q.a=7;q.b=1;q.m=.9f*ss(-.42f,-.95f,d);q.s=mixf(.9f,1.12f,ss(.1f,-.5f,d));q.al=std::max(ss(.12f,-.12f,d),.35f*ss(.8f,0,d));return q;}
int main(int c,char**v){const char*o=v[1];
  bild(o,"z0",16,16,[](float x,float y){return blitz(x,y,{{15.5f,-1},{15.5f,0},{12.2f,3.2f},{10.6f,5.6f},{6.2f,6.8f},{7.0f,9.6f},{4.8f,12.2f},{.5f,16},{.5f,17}},{{10.6f,5.6f},{12.4f,8.6f},{6.2f,6.8f},{3.4f,7.6f}});});
  bild(o,"z1",16,16,[](float x,float y){return blitz(x,y,{{.5f,-1},{.5f,0},{3.6f,3.6f},{6.8f,4.8f},{8.6f,8.0f},{5.2f,10.2f},{5.4f,12.6f},{.5f,16},{.5f,17}},{{6.8f,4.8f},{10.2f,4.2f},{5.2f,10.2f},{2.6f,10.0f}});});
  bild(o,"z2",16,16,[](float x,float y){return blitz(x,y,{{.5f,-1},{.5f,0},{3.0f,2.6f},{8.2f,3.4f},{12.0f,6.6f},{7.6f,9.8f},{11.6f,12.0f},{15.5f,16},{15.5f,17}},{{12.0f,6.6f},{14.8f,7.0f},{7.6f,9.8f},{4.6f,10.8f}});});
  bild(o,"z3",16,16,[](float x,float y){return blitz(x,y,{{15.5f,-1},{15.5f,0},{12.8f,2.4f},{6.2f,4.6f},{11.4f,8.2f},{5.6f,10.4f},{9.6f,13.2f},{15.5f,16},{15.5f,17}},{{6.2f,4.6f},{3.4f,4.2f},{11.4f,8.2f},{14.0f,8.6f}});});
  bild(o,"e4",16,16,[](float x,float y){return funken(x,y,{{3.6f,11.6f,3.3f,1},{11.4f,8.4f,3.4f,1},{7.4f,2.6f,2.3f,0},{11.7f,3.4f,2.0f,0},{7.2f,9.0f,1.9f,0},{3.3f,3.4f,.45f,2},{5.6f,5.4f,.5f,2},{9.6f,12.0f,.45f,2}},7,6);});
  bild(o,"e6",16,16,[](float x,float y){return funken(x,y,{{11.2f,8.5f,3.2f,1},{6.4f,5.5f,2.4f,0},{7.4f,10.6f,.5f,2}},7,6);});
  bild(o,"e8",16,16,[](float x,float y){return funken(x,y,{{11.4f,8.5f,2.4f,0},{5.6f,11.4f,.5f,2},{9.5f,11.6f,.42f,2}},7,6);});
  bild(o,"kf",16,16,[](float x,float y){return funken(x,y,{{13.2f,3.2f,2.4f,0},{4.5f,4.5f,2.7f,1},{7.3f,8.0f,1.9f,0},{13.0f,10.6f,2.7f,1},{4.4f,12.4f,2.4f,0},{10.8f,13.6f,.5f,2}},2,6);});
  bild(o,"l0",8,8,[](float x,float y){return laser(fabsf(x-4)-1.05f);});bild(o,"l1",8,8,[](float x,float y){return laser(fabsf(y-4)-1.05f);});
  bild(o,"l2",8,8,[](float x,float y){return laser(fabsf(x-(5.f-.5f*y))*.894f-1.0f);});bild(o,"l3",8,8,[](float x,float y){return laser(fabsf(y-(6.f-.5f*x))*.894f-1.0f);});}
