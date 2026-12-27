// Wandgreifer (Bogen 035): schwebende Riesenhand, gespreizt und zugreifend. 24x24, im Bildraum modelliert
#include "dungeon2_kern.h"
enum{H_NIX,H_HAUT,H_FING,H_NAGEL,H_WUNDE,H_KNOCHEN,H_DAUMEN};
static const float PAL[16][3]={{0},{255,255,255},{172,90,16},{148,49,106},{205,106,164},{41,41,41},{255,180,90},{230,123,32}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.92f,.40f,1.06f,.35f},{7,6,.0f,.92f,.40f,1.06f,.35f},{6,1,.0f,.75f,.62f,1.05f,1},{3,4,.0f,.8f,.6f,1.05f,.8f},{6,1,.4f,1,.7f,1.05f,.3f},{7,6,.0f,.92f,.40f,1.06f,.35f}};
static V px(float x,float y,float z){return{x-12,12-y,z};}
struct F3{V a,b,c,d;float r;}; // Knoechel, Mittelgelenk, Endgelenk, Krallenspitze
struct Hand{F3 f[4];V d0,d1,d2,d3,pa,ha;};
static void finger(Tr&t,V p,const F3&f,int m){V e=f.c+(f.d-f.c)*.45f;float r=f.r;
  float d=kette(p,{{f.a,r*1.08f},{f.a+(f.b-f.a)*.5f,r*.88f},{f.b,r*1.06f},{f.b+(f.c-f.b)*.5f,r*.84f},{f.c,r*.95f},{e,r*.72f}},.3f);
  // Lauflaenge als u: 0..1 ueber drei Glieder
  float l1=len(f.b-f.a),l2=len(f.c-f.b),s1=dot(p-f.a,norm(f.b-f.a)),s2=dot(p-f.b,norm(f.c-f.b));float s=s2>0?(l1+s2):std::min(s1,l1);u(t,d,M(m,cl(s/(l1+l2),0,1)*.8f+.1f,l1/(l1+l2)));
  V n=norm(f.d-f.c);u(t,kette(p,{{f.c+(f.d-f.c)*.42f+V{0,.12f,.3f},r*.66f},{f.c+(f.d-f.c)*.8f+V{0,.05f,.2f},r*.45f},{f.d+n*.7f,.10f}},.2f),H_NAGEL);}
static Tr hand(V p,const Hand&H){Tr t{1e9f,0};V q=p-H.pa;
  float d=smin(ell(rz(q,-.35f),{4.7f,4.9f,3.0f}),kegel(p,H.pa+V{1.2f,-.4f,0},H.ha,3.6f,2.9f),1.5f);
  for(int i=0;i<4;i++)d=smin(d,kegel(p,H.pa+(H.f[i].a-H.pa)*.25f+V{0,0,1.4f},H.f[i].a+V{0,0,.2f},.7f,H.f[i].r*.95f),.7f); // Sehnen und Knoechel
  d=smin(d,kegel(p,H.pa+V{1,-1,1.f},H.d0,2.6f,1.9f),1.2f);u(t,d,H_HAUT);
  V w=p-H.ha;V n=norm(H.ha-H.pa);float l=dot(w,n);float rad=len(w-n*l);u(t,std::max(rad-2.45f+.25f*sinf(atan2f(w.z,w.y)*7),fabsf(l-1.6f)-1.45f)*.7f,H_WUNDE);u(t,kegel(p,H.ha,H.ha+n*3.5f,.85f,1.0f),H_KNOCHEN);
  for(int i=0;i<4;i++)finger(t,p,H.f[i],i&1?H_FING:H_DAUMEN);finger(t,p,{H.d0,H.d1,H.d2,H.d3,1.75f},H_DAUMEN);return t;}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y;
    if(q.m==H_FING||q.m==H_DAUMEN){float s=(q.u-.1f)/.8f,g=q.v;float w=0;for(float o:{-.055f,0.f,.055f}){w=std::max(w,linie(s-g-o,.022f));w=std::max(w,linie(s-1.0f+.02f-o,.018f)*(s<.995f));}ueber(q,2,2,0,.80f,.62f*w*ss(.1f,.5f,n.z));
      ueber(q,6,1,.35f,1.05f,.35f*ei(s,0,g,0,.16f,1,.05f)*ss(.75f,1,k));}
    if(q.m==H_HAUT){float a=sinf(x*1.1f-y*2.2f+sinf(x*.8f)*1.2f);ueber(q,2,5,.1f,.85f,.35f*ss(.22f,.05f,fabsf(a))*ss(.5f,.9f,n.z));
      float ad=linie(y-1.2f-.8f*sinf(x*.9f)-.25f*(x-5),.3f)*ss(.6f,.9f,n.z);ueber(q,3,7,.45f,.95f,.30f*ad);}
    if(q.m==H_NAGEL)ueber(q,7,2,.2f,.9f,.55f*ss(.5f,.9f,1-n.z));
    ueber(q,2,5,.25f,.75f,.45f*ss(.42f,.1f,k)*(q.m!=H_NAGEL));};
  Hand A,B;
  A={{{px(15,4.6f,-1),px(9.4f,2.5f,-.8f),px(6.0f,3.3f,-1),px(4.0f,5.2f,-1),1.35f},{px(14.2f,6,1),px(7.4f,5.7f,2),px(3.6f,8.4f,1.5f),px(2.1f,12.2f,.8f),1.5f},{px(13.8f,9,2.2f),px(8.2f,10,3.4f),px(4.4f,13,2.8f),px(2.4f,17.0f,2),1.55f},{px(14.8f,12,2.6f),px(10.6f,14.6f,4.2f),px(7.0f,17.6f,3.6f),px(5.2f,21.6f,2.6f),1.5f}},
     px(19.2f,11,1.6f),px(21.4f,15.4f,2),px(19.6f,19.0f,2.4f),px(15.6f,20.8f,2.6f),px(17.2f,7.6f,0),px(19.4f,4.6f,-1.6f)};
  B={{{px(12.8f,4.4f,-1),px(8.6f,2.6f,-.8f),px(5.8f,4.6f,-1),px(5.0f,7.0f,-1),1.35f},{px(12.6f,5.6f,1),px(6.6f,4.9f,2),px(3.4f,8.2f,1.5f),px(3.0f,12.4f,.8f),1.5f},{px(12.2f,8.4f,2.2f),px(7.0f,9,3.4f),px(4.6f,12.6f,2.8f),px(4.4f,16.8f,2),1.55f},{px(12.8f,10.8f,2.6f),px(9.0f,12.8f,4.2f),px(7.0f,16.0f,3.6f),px(7.6f,20.0f,2.6f),1.5f}},
     px(16.4f,10.6f,1.6f),px(18.0f,14.4f,2),px(15.4f,17.6f,2.4f),px(11.0f,18.6f,2.6f),px(15.0f,7.2f,0),px(17.0f,4.4f,-1.6f)};
  auto T=[&](const char*n,Hand H){F.teile.push_back({n,[=](V p){return hand(blick(p),H);},[](V p){return blick(p);},0,0,0,24,24});};
  T("A",A);T("B",B);alle(F,v[1]);}
