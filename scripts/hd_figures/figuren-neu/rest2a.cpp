// rest2a: Enterhaken (Bogen 000) und uebrige Fundsymbole (005, 090, 091, 092)
#include "waffen_g.h"
static const float SKH[16][3]={{0},{115,148,255},{164,255,222},{172,57,57},{255,213,156},{57,57,57},{230,164,90},{180,41,41}};
static const float KRI[16][3]={{0},{255,255,255},{0,0,0},{57,65,180},{115,131,222},{41,41,41},{222,238,255},{148,156,238}};
static const float KSCH[16][3]={{0},{255,255,255},{255,255,74},{106,139,189},{255,255,255},{57,57,57},{131,131,246},{41,41,205}};
// Hakenkopf: Spitze oben Mitte (8,0), Nabe (8,6), Arme nach unten aussen
static void kopf(Z&z){float s=fabsf(z.p.x-8);z.p.x=8+s;
  float d=smin(z.K(8,1.7f,10.8f,2.4f,1.25f,1.15f),z.K(10.8f,2.4f,13.4f,5.2f,1.15f,.85f),.5f);z.m(d,H76);
  z.k(13.4f,5.2f,14.6f,7.2f,.85f,.12f,H61);z.k(13.2f,5.0f,12.3f,6.4f,.6f,.1f,H61);
  z.k(8,2.0f,8,5.0f,.8f,.7f,H76S);z.e(8,5.7f,1.55f,1.5f,1.5f,H61,.6f);z.e(8,1.7f,1.0f,.75f,.9f,H61,.9f);}
static void kopfMal(Probe&q,V p){float x=fabsf(p.x-8);if(q.m==H76)ueber(q,1,1,0,1.05f,.7f*li(ab({x,p.y,0},1.6f,1.25f,5.0f,4.2f),.2f));if(q.m==H61)ueber(q,1,1,0,1.1f,.8f*ei(p.x,p.y,7.5f,5.2f,.5f,.45f));}
// Kettenglied: vierzackiger Stern mit Oese, in jeder Spiegelung gleich
static void stern(Z&z){V q=z.p-V{3.5f,3.5f,0};float x=fabsf(q.x),y=fabsf(q.y);float a=std::max(x,y),b=std::min(x,y);float d=std::max((b+(a)*.42f-1.42f)*.92f,a-3.45f);z.m(z.X(d,.95f,.55f),H76);z.ri(3.5f,3.5f,1.05f,.36f,H61,.9f);}
static void sternMal(Probe&q,V p,float k){float r=hypotf(p.x-3.5f,p.y-3.5f);ueber(q,5,7,.25f,.9f,.9f*ss(.72f,.5f,r));float x=fabsf(p.x-3.5f),y=fabsf(p.y-3.5f);if(r>1.4f)ueber(q,1,1,0,1,.55f*li(std::min(x,y),.13f));}
// Fluegelflosse entlang w
int main(int c,char**v){
  ding("hv",16,8,ROT,[](Z&z){kopf(z);},[](Probe&q,V p,float k){kopfMal(q,p);});
  ding("hh",8,16,ROT,[](Z&z){z.p={z.p.y,8-z.p.x,z.p.z};kopf(z);},[](Probe&q,V p,float k){kopfMal(q,{p.y,8-p.x,p.z});});
  ding("k1",8,8,ROT,stern,sternMal);ding("k2",8,8,ROT,stern,sternMal);
  Mal gm=[](Probe&q,V p,float k){ueber(q,5,3,.35f,.8f,.6f*li(sinf(p.y*3.6f)*.28f,.08f));};
  ding("g1",8,8,ROT,[](Z&z){z.k(4,2.2f,4,6.6f,1.25f,1.25f,H34);z.k(2.9f,1.7f,5.1f,1.7f,.6f,.6f,H76,.3f);z.k(2.9f,6.9f,5.1f,6.9f,.6f,.6f,H76,.3f);},gm);
  ding("g2",8,8,ROT,[](Z&z){z.k(.9f,4,7.1f,4,1.25f,1.25f,H34);},[](Probe&q,V p,float k){ueber(q,5,3,.35f,.8f,.6f*li(sinf(p.x*3.6f)*.28f,.08f));});
  // 005: Amulettzeichen, Perlenkette mit rotem Stein
  ding("ket",16,16,ROT,[](Z&z){float s=fabsf(z.p.x-7.5f);V o=z.p;z.p.x=7.5f+s;
      for(int i=0;i<11;i++){float a=2.2f+i*.5712f;float x=10.95f+2.75f*cosf(a),y=4.3f+2.65f*sinf(a);z.e(x,y,.80f,.80f,.80f,WS);}
      z.e(7.5f,7.4f,1.25f,1.0f,1.2f,H76,1.0f);z.p=o;float r=z.E(7.5f,11.0f,3.7f,3.3f,2.6f);z.m(r,H34);},
    [](Probe&q,V p,float k){if(q.m!=H34)return;float x=p.x-7.5f,y=p.y-11.0f,a=std::max(fabsf(x)*.9f+fabsf(y)*.55f,fabsf(y)*1.05f);float in=ss(1.75f,1.6f,a);
      ueber(q,3,4,(y+x*.5f<0?.95f:.45f),1.04f,in);ueber(q,5,3,.55f,.8f,.7f*li(a-1.72f,.12f));if(a>1.7f)ueber(q,5,3,.5f,.75f,.55f*std::min(1.f,li(fabsf(x)-fabsf(y)*1.0f,.09f)));
      ueber(q,1,1,0,1.1f,.95f*ei(x,y,-1.5f,-1.5f,.75f,.5f,.1f));});
  // 090.0: Schale mit Stoessel
  ding("topf",16,16,ROT,[](Z&z){float d=z.E(8,9.6f,6.6f,5.6f,5.4f);float b=z.p.y-4.6f;z.m(std::max(d,-b),H34);z.m(z.X(fabsf(z.E(8,4.4f,5.9f,2.7f,1e3f)+.55f)-.55f,1.0f,.5f,2.0f),H34);z.m(z.X(z.E(8,4.4f,5.2f,2.1f,1e3f),.4f,.3f,1.6f),D5S);
      z.k(8.6f,5.0f,4.7f,1.3f,1.25f,1.0f,H76,3.4f);z.e(4.5f,1.4f,1.35f,1.1f,1.2f,H61,3.6f);},
    [](Probe&q,V p,float k){float x=p.x-8,y=p.y;if(q.m==D5S)ueber(q,5,3,.45f,.8f,.8f*ss(3.8f,5.8f,y));if(q.m==H34&&y>6.6f){float b=y-.10f*x*x*.35f;ueber(q,5,3,.3f,.75f,.85f*li(y+.06f*x*x-9.0f,.24f));ueber(q,4,1,.2f,1.f,.55f*li(y+.06f*x*x-9.5f,.14f));ueber(q,1,1,0,1.05f,.9f*ei(x,y,3.2f,10.2f,.95f,.6f,.1f));(void)b;}});
  // 090.10: goldener Panzerhandschuh
  ding("gold",16,16,GRUEN,[](Z&z){float h=smin(z.E(7.4f,7.4f,3.5f,3.3f,2.4f),z.K(7.6f,8,8.6f,11,2.6f,2.7f),.8f);z.m(h,H76);
      float F[4][5]={{4.6f,6.0f,4.6f,2.6f,1.1f},{6.8f,5.2f,7.1f,1.7f,1.2f},{9.1f,5.4f,9.8f,2.2f,1.15f},{4.6f,8.6f,2.0f,7.0f,1.2f}};
      for(int i=0;i<4;i++){auto*f=F[i];float mx=(f[0]+f[2])*.5f,my=(f[1]+f[3])*.5f;z.k(f[0],f[1],mx,my,f[4]*1.0f,f[4]*1.0f,H76,.8f);z.k(mx,my,f[2],f[3],f[4]*.98f,f[4]*.72f,H76,.3f);z.e(mx,my,f[4]*.8f,f[4]*.8f,.9f,H61,1.0f);}
      z.b(9.0f,11.0f,3.5f,.85f,3.0f,.5f,D2,0,-.28f);z.m(std::max(z.K(9.1f,11.4f,9.8f,14.3f,3.1f,4.2f),z.p.y-14.6f+.1f*(z.p.x-9)),H76);z.b(9.9f,14.0f,3.9f,.6f,3.9f,.4f,D2,0,-.12f);z.e(8.2f,7.9f,1.35f,1.35f,.9f,D2,2.2f);},
    [](Probe&q,V p,float k){if(q.m==D2){if(p.y<9.5f){ueber(q,1,1,0,1.1f,.9f*ei(p.x,p.y,7.8f,7.5f,.4f,.35f));}else{float t=p.x*.96f-p.y*.27f;ueber(q,1,1,0,1.02f,.95f*li(sinf(t*1.35f)*.75f,.28f));}}
      if(q.m==H76&&p.y>11.6f)ueber(q,5,7,.35f,.8f,.55f*li(sinf((p.x-(p.y-11)*.25f)*2.1f)*.45f,.10f));});
  // 091.8: Umhang, am Kragen gebunden, nach rechts wehend
  ding("umh",16,16,ROT,[](Z&z){float w=(z.p.x-z.p.y*.35f);float f=.55f*sinf(w*1.55f+.4f)*ss(3.5f,7.f,z.p.y);
      // Flaeche als weiches Vieleck: Schultern, rechter Zipfel, linker Zipfel
      V q=z.p;float d=smin(z.K2(4.6f,3.4f,8.9f,3.2f,1.7f,1.7f),z.K2(7.0f,4.6f,5.0f,12.6f,2.6f,2.2f),1.5f);d=smin(d,z.K2(8.0f,5.0f,12.8f,10.8f,2.5f,1.7f),1.5f);d=smin(d,z.K2(6.4f,9.5f,9.2f,10.2f,2.6f,1.8f),1.2f);d+=.28f*sinf(w*1.55f+.4f)*ss(8.5f,11.f,q.y+q.x*.18f);
      z.m(z.X(d,1.5f+f,1.1f)*.8f,H34);
      z.m(z.X(z.K2(3.6f,2.7f,6.9f,4.9f,.95f,1.1f),1.0f,.6f,1.7f),H34);z.m(z.X(z.K2(9.9f,2.3f,6.9f,4.9f,.95f,1.1f),1.0f,.6f,1.7f),H34);z.e(6.9f,5.0f,1.05f,1.0f,.8f,H61,2.8f);
      z.k(3.2f,2.4f,1.8f,1.9f,.6f,.35f,D3,1.7f);z.k(10.2f,2.0f,11.0f,.9f,.6f,.35f,D3,1.7f);},
    [](Probe&q,V p,float k){if(q.m!=H34)return;float w=p.x-p.y*.35f;auto K2=[&](float ax,float ay,float bx,float by,float r1,float r2){return kegel({p.x,p.y,0},{ax,ay,0},{bx,by,0},r1,r2);};
      float d=smin(K2(4.6f,3.4f,8.9f,3.2f,1.7f,1.7f),K2(7.0f,4.6f,5.0f,12.6f,2.6f,2.2f),1.5f);d=smin(d,K2(8.0f,5.0f,12.8f,10.8f,2.5f,1.7f),1.5f);d=smin(d,K2(6.4f,9.5f,9.2f,10.2f,2.6f,1.8f),1.2f);d+=.28f*sinf(w*1.55f+.4f)*ss(8.5f,11.f,p.y+p.x*.18f);
      float u=ss(6.2f,8.2f,p.y+p.x*.05f);ueber(q,1,1,0,.98f*(.85f+.2f*k),.95f*u*ss(-.95f,-.75f,d));ueber(q,5,3,.4f,.8f,.6f*u*li(d+1.05f,.10f)*ss(2.f,2.8f,hypotf(p.x-8.3f,p.y-8.3f)));
      if(p.y>6)ueber(q,5,3,.45f,.75f,.55f*li(sinf(w*1.55f+.4f)*.64f+.64f,.05f)*ss(6.5f,9.f,p.y)*(d<-1.f));});
  // 091.10: Kompass (Gegenstand 0x25): blaues Gehaeuse, orange Ring, weisses Blatt, rosa Nadel
  ding("kup",16,16,BLAU,[](Z&z){z.m(smin(z.E(8,9.4f,6.5f,5.4f,3.6f),z.E(8,7.4f,6.4f,5.9f,3.2f),.6f),H34);z.m(z.X(fabsf(z.E(8,6.9f,5.5f,4.9f,1e3f)+.75f)-.75f,1.1f,.7f,3.7f),H61);z.m(z.X(z.E(8,6.9f,4.2f,3.6f,1e3f),.5f,.2f,3.9f),SW);},
    [](Probe&q,V p,float k){float x=(p.x-8)/5.5f,y=(p.y-6.9f)/4.9f,r=hypotf(x,y);if(q.m==H61){float a=atan2f(y,x);ueber(q,7,6,.35f+.6f*k,1.02f,.9f);ueber(q,1,1,0,1.05f,.95f*li(sinf(a*4)*.25f*r,.06f)*(fabsf(sinf(a*2))<.2f||fabsf(cosf(a*2))<.2f)*(cosf(a*4)>0));}
      if(q.m==SW){float X=p.x-8,Y=p.y-6.9f;ueber(q,1,1,0,.80f+.25f*k,1);ueber(q,5,3,.6f,.9f,.75f*li(hypotf(X/4.2f,Y/3.6f)-.80f,.035f));V n=rz({X,Y,0},-.35f);float w=.95f*(1-fabsf(n.y)/3.1f);float d=fabsf(n.x)-w;if(fabsf(n.y)<3.1f){if(n.y<0)ueber(q,2,2,0,n.x<0?1.05f:.88f,ss(.08f,-.08f,d));else ueber(q,3,4,n.x<0?.8f:.2f,1,ss(.08f,-.08f,d));ueber(q,5,3,.2f,.8f,.7f*li(d-.08f,.07f));}ueber(q,7,6,.8f,1.05f,ei(X,Y,0,0,.62f,.6f));ueber(q,5,5,0,1,.8f*ei(X,Y,0,0,.2f,.2f));}
      if(q.m==H34){ueber(q,1,1,0,1.05f,.7f*ei(p.x,p.y,4.6f,12.0f,.9f,.45f));ueber(q,5,3,.3f,.75f,.6f*li(hypotf((p.x-8)/5.9f,(p.y-7.6f)/5.4f)-1,.03f)*(p.y>8));}});
  // 091.12.2: Karte (Gegenstand 0x33): Pergament mit zwei eingerollten Enden
  auto dr=[](V p){return rz(p-V{7.8f,8.0f,0},-.42f);};
  ding("flo",16,16,GRUEN,[=](Z&z){V q=dr(z.p);Z t=z;t.p=q+V{0,0,0};float b=sinf(q.x*.9f)*.25f;
      {V r=q-V{0,0,b};Z u=z;u.p=r;z.m(u.X(std::max(fabsf(r.x)-3.6f,fabsf(r.y+r.x*.10f)-5.3f-.12f*sinf(r.x*3.1f)),.45f,.25f),H61);}
      for(int g=-1;g<=1;g+=2){V r=q-V{g*3.5f,-g*.35f,1.0f};float c=hypotf(r.x,r.z);z.m(std::max(c-1.75f,fabsf(r.y)-5.75f)*.95f,H76);}},
    [=](Probe&q,V p,float k){V r=dr(p);if(q.m==H61){ueber(q,1,1,0,.82f+.22f*k,.92f);float y=r.y,x=r.x;ueber(q,7,5,.25f,.85f,.75f*li(std::max(fabsf(x)-1.25f,fabsf(y+2.6f)-1.3f),.11f));ueber(q,7,5,.25f,.85f,.75f*li(x-.55f*sinf(y*1.5f),.13f)*(y>-1.2f&&y<2.3f));float X=fabsf(fabsf(x)-fabsf(y-3.3f))*.7f;ueber(q,2,2,0,1,.95f*li(X,.18f)*(hypotf(x,y-3.3f)<1.05f));}
      if(q.m==H76){float g=r.x>0?1:-1;V e=r-V{g*3.5f,-g*.35f,1.0f};if(fabsf(e.y)>5.3f){float c=hypotf(e.x,e.z);ueber(q,7,5,.3f,.85f,.75f*li(sinf(c*4.2f+atan2f(e.z,e.x))*.24f,.08f));}else {ueber(q,1,1,0,1.06f,.75f*li(e.x+.65f,.18f)*ss(5.2f,4.4f,fabsf(e.y)));ueber(q,7,5,.5f,.85f,.5f*li(fabsf(e.y)-4.75f,.09f));}}});
  // 091.14: Schwertsymbol, Lichtklinge
  ding("sch",8,16,SKH,[](Z&z){z.m(klinge(z.p-V{3.5f,.2f,0},1.15f,12.8f,1.8f),WS);z.k(1.1f,13.6f,6.0f,13.6f,.75f,.75f,D3);z.e(3.5f,13.5f,.95f,.85f,1.2f,D3,.4f);z.k(3.5f,14.4f,3.5f,15.2f,.6f,.55f,D3);},[](Probe&q,V p,float k){if(q.m==WS){ueber(q,2,2,0,1.08f,.95f*ss(.55f,.40f,fabsf(p.x-3.5f))*ss(1.2f,2.2f,p.y));}},1);
  // 092.3: Fangnetz (Gegenstand 0x21): Beutel nach links, Reif rechts, Stiel nach unten
  ding("ham",16,16,ROT,[](Z&z){z.k(10.4f,8.4f,8.9f,15.0f,.95f,1.0f,D2);z.b(10.2f,8.9f,1.15f,.6f,1.2f,.4f,H76,0,.2f);
      float d=smin(z.E(5.6f,5.3f,4.6f,3.7f,3.4f,0,-.15f),z.K(5.6f,5.2f,10.6f,4.5f,3.4f,3.5f),.8f);d=std::max(d,z.p.x-11.2f);z.m(d,H61);
      V q=z.p-V{11.4f,4.5f,.6f};float r=sqrtf(q.x*q.x*4.2f+q.y*q.y);z.m(z.X((r-3.05f)*.72f,.5f,.3f,.8f),SW);z.m(z.X(fabsf(r-3.5f)*.8f-.55f,1.1f,.55f,.9f),H76);},
    [](Probe&q,V p,float k){if(q.m==H61){float x=p.x-10.5f,y=p.y-4.9f;float w=sqrtf(std::max(.12f,1-powf(std::min(0.f,p.x-5.6f)/5.0f,2)));float u=asinf(cl(y/(3.8f*w),-1,1))*2.6f,v=x*1.15f;ueber(q,1,1,0,.72f+.33f*k,.9f);float a=std::max(li(sinf((u+v)*1.45f)*.36f,.10f),li(sinf((u-v)*1.45f)*.36f,.10f));ueber(q,5,7,.75f,.85f,.8f*a);}
      if(q.m==SW){ueber(q,5,7,.15f,.75f,.95f);ueber(q,7,6,.3f,.8f,.55f*li(sinf((p.x+p.y)*2.2f)*.3f,.08f));}if(q.m==D2)ueber(q,5,2,.4f,.8f,.6f*li(sinf((p.y+p.x*.5f)*2.8f)*.35f,.09f));});
  // 092.5: Kristall, vier Flaechen
  ding("kri",16,16,KRI,[](Z&z){V q=z.p-V{8,8,0};float x=fabsf(q.x),y=q.y;float d=y<1?(x/5.0f+(1-y)/8.1f-1)*4.2f:(x/5.0f+(y-1)/6.1f-1)*3.8f;z.m(std::max(d,(x*.55f+fabsf(y-1)*.32f+fabsf(q.z)-2.9f)*.8f),D7);},
    [](Probe&q,V p,float k){float x=p.x-8,y=p.y-9+.12f*fabsf(p.x-8)*(1);bool o=y<0,l=x<0;int a=o?(l?7:6):(l?3:4);float s=o?(l?1.0f:1.05f):(l?1.0f:1.02f);ueber(q,a,a,0,s,1);float g=1-ss(0.f,7.5f,fabsf(y));
      if(o)ueber(q,l?6:1,l?6:1,0,1.05f,.45f*g*ss(3.2f,.6f,fabsf(x)));else ueber(q,l?4:7,l?4:7,0,1,.45f*g*ss(3.f,.5f,fabsf(x)));
      ueber(q,6,1,.6f,1.08f,.8f*li(x,.13f)*(o?1:.45f));ueber(q,6,1,.4f,1.05f,.65f*li(y,.13f));ueber(q,1,1,0,1.1f,.9f*li(ab(p,6.0f,6.6f,7.1f,3.9f),.2f));},3);
  // 092.15: kleiner Schild
  ding("ksch",8,16,KSCH,[](Z&z){float x=fabsf(z.p.x-4),y=z.p.y;float w=y<11.5f?3.0f:3.0f-.27f*(y-11.5f)*(y-11.5f);float d=std::max((x-w)*.85f,std::max(7.5f-.09f*x*x-y,y-14.8f));z.m(z.X(d,.9f,.5f),D44);z.m(z.X(d+.85f,1.25f,.4f),D7);},
    [](Probe&q,V p,float k){if(q.m!=D7)return;float x=fabsf(p.x-4),y=p.y;float w=y<11.5f?3.0f:3.0f-.27f*(y-11.5f)*(y-11.5f);float d=std::max((x-w)*.85f,std::max(7.5f-.09f*x*x-y,y-14.8f));ueber(q,6,6,0,.85f+.25f*k,ss(-1.35f,-1.5f,d));ueber(q,6,4,.55f,1.08f,.8f*li(ab(p,3.1f,11.6f,3.1f,9.8f),.2f));});
  rechneAlle(v[1]);
}
