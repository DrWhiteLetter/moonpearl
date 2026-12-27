// Hinox (32x32 vorn/hinten, seitlich), Ropa
#include "wild1_h.h"
enum{N_,HAUT,AUG,ZAHN,GOLD,ZOPF,TUN,GURT,NAGEL,OHR,MUND};
static const St HI={{5,5,0,0,1,1,0},{3,4,.02f,.66f,.62f,1.06f,.35f},{1,1,0,0,.8f,1,.5f},{1,4,.2f,0,.82f,1.02f,.3f},{2,1,.0f,.3f,.65f,1.1f,1.2f},{1,4,.45f,.0f,.8f,1.02f,.2f},{7,6,.0f,.42f,.60f,1.10f,.1f},{2,3,.5f,.05f,.6f,1.12f,.8f},{1,4,.5f,.1f,.8f,1,.2f},{4,6,.5f,.3f,.6f,1,0},{5,7,.1f,.3f,.7f,1,0}};
// Kopf vorn (hint: Rueckseite)
static Tr hkopf(V p,bool hint){TR;V s=p;s.x=fabsf(p.x);
  float k=smin(eb(p,{0,.7f,0},5.6f,5.0f,5.2f),eb(p,{0,-3.2f,1.0f},5.9f,3.7f,4.7f),1.4f);
  if(!hint){k=smin(k,kegel(s,{.6f,2.6f,4.7f},{4.0f,3.1f,3.2f},1.0f,.8f),.7f);k=smin(k,eb(s,{3.6f,-1.6f,3.2f},1.8f,1.3f,1.5f),.6f);k=smin(k,eb(p,{0,-1.9f,5.3f},1.25f,.8f,.9f),.5f);}
  V e=s-V{5.5f,.3f,-.2f};float oh=smin(kegel(e,{0,0,0},{1.0f,1.3f,0},1.0f,.7f),kegel(e,{1.0f,1.3f,0},{1.5f,2.6f,0},.7f,.12f),.3f);k=smin(k,oh,.4f);u(t,k,HAUT);u(t,eb(e,{.7f,.8f,.8f},.4f,.9f,.4f),OHR);
  // Zopf mit Goldring
  float zy=hint?3.8f:6.0f;if(!hint){u(t,kegel(p,{0,4.9f,.6f},{0,5.6f,.8f},1.7f,1.35f),GOLD);u(t,smin(smin(kegel(p,{0,6.0f,.8f},{.5f,6.9f,.6f},1.05f,.7f),kegel(p,{0,6.2f,.8f},{-1.5f,6.6f,.8f},.8f,.3f),.3f),1e9f,.1f),ZOPF);}
  else{u(t,ring(rx(p-V{0,zy+1.1f,3.7f},1.2f),1.1f,.55f),GOLD);float z=1e9f;for(int i=0;i<3;i++)z=smin(z,smin(kegel(p,{(i-1)*.4f,zy+.4f,4.6f},{(i-1)*1.3f,zy-3.0f,6.0f},1.0f,1.1f),kegel(p,{(i-1)*1.3f,zy-3.0f,6.0f},{(i-1)*2.1f,zy-6.4f+fabsf(i-1.f)*1.0f,5.6f},1.1f,.2f),.5f),.18f);u(t,z,ZOPF);}
  if(!hint){u(t,eb(p,{0,.6f,4.9f},2.55f,2.35f,1.3f),AUG);
    u(t,eb(p,{0,-4.5f,4.9f},3.6f,.75f,.9f),MUND);u(t,smin(kegel(s,{2.7f,-5.2f,5.0f},{3.1f,-2.6f,5.6f},.85f,.14f),1e9f,.1f),ZAHN);for(int i=0;i<2;i++)u(t,kasten(s-V{.55f+i*1.05f,-4.0f,5.5f},{.42f,.5f,.3f},.15f),ZAHN);}
  return t;}
static Tr hkseit(V p){TR;auto Q=[](float x,float y,float z=0){return P(x,y,z);}; // nach links
  float k=smin(eb(p,Q(7.0f,6.8f),5.6f,5.5f,5.0f),eb(p,Q(5.6f,10.8f,.6f),4.9f,3.6f,4.4f),1.4f);k=smin(k,kegel(p,Q(2.0f,4.8f,2.2f),Q(5.6f,3.8f,4.0f),1.0f,.9f),.6f);k=smin(k,eb(p,Q(1.6f,9.0f,1.8f),1.0f,.8f,1.0f),.5f);k=smin(k,eb(p,Q(5.8f,9.4f,3.8f),2.0f,1.3f,1.3f),.6f);
  V e=p-Q(9.4f,7.8f,4.2f);k=smin(k,smin(kegel(e,{0,0,0},{1.0f,1.2f,.2f},1.1f,.8f),kegel(e,{1.0f,1.2f,.2f},{2.4f,2.4f,.2f},.8f,.12f),.3f),.4f);u(t,k,HAUT);u(t,eb(e,{.5f,.5f,.95f},.55f,.7f,.4f),OHR);
  u(t,eb(p,Q(3.4f,7.0f,3.4f),2.0f,2.2f,1.4f),AUG);u(t,eb(p,Q(3.9f,12.0f,3.6f),2.7f,.7f,1.2f),MUND);u(t,kegel(p,Q(5.0f,12.6f,4.8f),Q(5.0f,9.8f,5.3f),.85f,.14f),ZAHN);u(t,kegel(p,Q(2.2f,12.5f,3.8f),Q(2.0f,10.3f,4.3f),.7f,.14f),ZAHN);
  u(t,kegel(p,Q(8.4f,2.6f,.6f),Q(9.8f,1.9f,.6f),1.6f,1.25f),GOLD);float z=1e9f;for(int i=0;i<3;i++)z=smin(z,smin(kegel(p,Q(10.0f,2.2f,.4f),Q(12.6f,1.8f+i*.9f,.6f),.95f,1.0f),kegel(p,Q(12.6f,1.8f+i*.9f,.6f),Q(15.0f-i*.35f,2.0f+i*2.3f,.4f),1.0f,.2f),.5f),.18f);u(t,z,ZOPF);return t;}
static float muskel(V p,V a,V e,V h,float r){float d=smin(kegel(p,a,e,r,r*.86f),eb(p,(a+e)*.5f+V{0,.2f,.5f},r*1.08f,r*1.25f,r*1.0f),.5f);d=smin(d,smin(kegel(p,e,h,r*.9f,r*.62f),eb(p,(e*.65f+h*.35f)+V{0,0,.2f},r*1.0f,r*1.15f,r*.95f),.5f),.5f);return d;}
static float reif(V p,V c,V d,float R,float r){d=norm(d);V q=p-c;float al=dot(q,d);return sqrtf(powf(len(q-d*al)-R,2)+al*al*.6f)-r;}
static void faust(Tr&t,V p,V h,float r){float d=eb(p,h,r,r*.95f,r);for(int i=-1;i<=1;i++)d=smin(d,ku(p,h+V{i*r*.52f,-r*.45f,r*.72f},r*.42f),.12f);u(t,d,HAUT);}
// Rumpf 32x32; Ursprung = Kopfblock bei (8,0). teil: 1 Arme+Rumpf, 2 Rumpf+Beine
static Tr hrumpf(V p,int teil,bool hoch,bool hint){TR;auto Q=[](float x,float y,float z=0){return P(x,y,z,32,32);};V s=p;s.x=fabsf(p.x);
  if(teil==2){for(int g=-1;g<=1;g+=2){float v=g<0?-1.4f:.2f,tz=g<0?-1.0f:1.6f;V f=Q(16+g*3.7f,27.4f+v,tz);u(t,smin(kegel(p,Q(16+g*2.6f,20.6f,0),Q(16+g*4.0f,24.4f+v*.6f,tz*.7f+.6f),2.7f,2.1f),kegel(p,Q(16+g*4.0f,24.4f+v*.6f,tz*.7f+.6f),f,2.1f,1.7f),.5f),HAUT);float fu=eb(p,f+V{g*.3f,-.5f,1.0f},2.2f,1.25f,2.2f);u(t,fu,HAUT);for(int i=-1;i<=1;i++)u(t,eb(p,f+V{g*.3f+i*1.25f,-.9f,2.9f},.6f,.45f,.5f),NAGEL);}}
  float br=smin(eb(p,Q(16,14.6f,0),6.2f,5.0f,4.6f),eb(p,Q(16,19.2f,.4f),5.2f,3.6f,4.4f),1.6f);br=smin(br,smin(eb(p,Q(13.3f,14.0f,3.0f),3.0f,2.3f,2.0f),eb(p,Q(18.7f,14.0f,3.0f),3.0f,2.3f,2.0f),.5f),hint?2.f:.6f);
  br+=.09f*sinf(s.x*1.9f+p.y*.8f)*ss(1.f,-3.f,p.y);br=std::max(br,-6.4f-p.y);u(t,br,TUN);
  u(t,std::max(br-.35f,fabsf(p.y+3.9f+.03f*s.x*s.x)-.75f)*.85f,GURT);if(!hint){u(t,kasten(p-Q(16,20.1f,5.2f),{1.5f,1.15f,.6f},.3f),GOLD);}
  if(teil==2){float lz=std::max(eb(p,Q(16,22.6f,1.6f),3.5f,3.2f,3.4f),p.y+5.0f);u(t,lz+.08f*sinf(p.x*3),TUN);}
  // nackter Hals und Traeger
  if(!hint)u(t,std::max(eb(p,Q(16,10.6f,1.4f),4.4f,2.7f,4.4f),-(p.z-.5f)),HAUT);
  if(teil==1){for(int g=-1;g<=1;g+=2){if(hoch&&g<0){float a=muskel(p,Q(10.2f,12.2f,.4f),Q(7.2f,19.4f,1.6f),Q(4.6f,12.6f,3.0f),2.45f);u(t,a,HAUT);faust(t,p,Q(4.2f,10.6f,3.2f),1.9f);u(t,ring(rx(p-Q(4.8f,13.0f,3.0f),1.4f),1.75f,.55f),GOLD);continue;}
      V a=Q(16+g*7.6f,12.4f,0),e=Q(16+g*12.3f,16.8f,.6f),h=Q(16+g*10.2f,20.5f,3.0f);float m=smin(muskel(p,a,e,h,2.55f),eb(p,a+V{g*.6f,.2f,.4f},3.2f,2.9f,2.9f),.6f);u(t,m,HAUT);u(t,reif(p,e+(h-e)*.62f,h-e,1.75f,.55f),GOLD);faust(t,p,h+V{-g*.3f,-.6f,.3f},2.1f);}}
  return t;}
static Tr hseite(V p,int f){TR;auto Q=[](float x,float y,float z=0){return P(x,y,z,16,24);}; // nach links, Koerper 16x24
  float v=f?1.f:0;
  // Beine
  for(int g=0;g<2;g++){float x=f?(g?-3.0f:2.6f):(g?-.6f:.9f);V f0=Q(7.4f+x*(f?.55f:1),20.4f-(f&&!g?.7f:0),g?2.4f:-1.6f);V kn=Q(6.8f+x*.6f-(f?0:.4f),16.6f,g?2.8f:-1.2f);u(t,smin(kegel(p,Q(9.0f,13.6f,g?1.6f:-1.2f),kn,2.6f,2.1f),kegel(p,kn,f0,2.1f,1.6f),.5f),HAUT);u(t,eb(p,f0+V{-1.2f,-.5f,.3f},2.5f,1.25f,1.8f),HAUT);for(int i=0;i<2;i++)u(t,eb(p,f0+V{-3.3f+i*.4f,-.75f,.8f+i*1.0f},.5f,.5f,.6f),NAGEL);}
  float br=smin(eb(p,Q(9.2f,6.4f,0),4.7f,5.2f,4.4f),eb(p,Q(9.4f,11.4f,0),4.4f,4.0f,4.2f),1.5f)+.07f*sinf(p.x*1.7f+p.y*1.3f);br=std::max(br,-4.0f-p.y);u(t,br,TUN);V gq=p-Q(9.4f,12.6f);u(t,std::max(br-.35f,fabsf(gq.y-.12f*gq.x)-.75f)*.85f,GURT);
  u(t,std::max(eb(p,Q(9.9f,14.6f,.4f),3.3f,2.7f,3.7f),p.y+1.4f),TUN);
  u(t,eb(p,Q(6.6f,2.0f,1.0f),3.2f,2.8f,3.2f),HAUT);
  V a=Q(8.8f,4.8f,3.0f),e=f?Q(8.6f,10.6f,4.4f):Q(6.2f,10.4f,4.4f),h=f?Q(3.6f,8.8f,5.2f):Q(3.6f,14.2f,5.0f);float m=smin(muskel(p,a,e,h,2.2f),eb(p,a+V{0,.2f,.4f},3.0f,2.8f,2.5f),.6f);u(t,m,HAUT);V d=norm(h-e);V q=p-(h-d*1.5f);float al=dot(q,d);V rr=q-d*al;u(t,sqrtf(powf(len(rr)-1.55f,2)+al*al)-.55f,GOLD);faust(t,p,h,1.8f);return t;}
static void hd(Probe&q,V p,V n,float k,int art){float x=p.x,y=p.y; // 0 Kopf vorn, 1 hinten, 2 seite, 3 Rumpf
  if(art==0){if(q.m==AUG){auge(q,p,{0,.55f,2.4f,2.2f,3,0,-.3f,0,.56f});}if(q.m==AUG||q.m==HAUT){float Y=y-2.15f-.26f*sqrtf(x*x+.3f);ueber(q,5,3,.18f,.9f,.95f*ss(.75f,.5f,fabsf(Y))*ss(4.1f,3.5f,fabsf(x))*(p.z>2));}
    if(q.m==HAUT){for(int s=-1;s<=1;s+=2){ueber(q,3,5,.35f,.8f,ei(x,y,s*.5f,-2.2f,.26f,.2f)*(p.z>4));ueber(q,7,3,.3f,1,.75f*ss(.45f,.25f,fabsf(x*s-3.9f-.25f*sinf(y)))*(y<-.2f)*(y>-2.6f)*(p.z>1));}ueber(q,3,5,.2f,.85f,.6f*ss(.2f,.08f,fabsf(y-4.6f+.07f*x*x))*(fabsf(x)<2.4f)*(p.z>1));}}
  if(art==2){if(q.m==AUG){V c=P(3.2f,7.0f);auge(q,p,{c.x,c.y,1.75f,2.1f,3,-.35f,-.25f,0,.58f},99);}if(q.m==HAUT||q.m==AUG){V c=P(4.2f,4.1f);ueber(q,5,3,.25f,.9f,.9f*ss(.5f,.3f,fabsf(y-c.y+.75f-.22f*(x-c.x)))*ss(2.7f,2.2f,fabsf(x-c.x))*(p.z>1.5f));V w=P(6.6f,9.0f);ueber(q,7,3,.3f,1,.75f*ss(.42f,.22f,fabsf(x-w.x-.25f*sinf(y)))*(fabsf(y-w.y)<1.3f));}}
  if(q.m==ZOPF)ueber(q,6,3,.5f,.85f,.4f*ss(.4f,.95f,sinf((art==2?y:x)*5+sinf((art==2?x:y)*1.3f))));
  if(q.m==TUN){float g=sinf(x*6)*sinf(y*6);ueber(q,7,5,.2f,.85f,.18f*ss(.3f,.8f,g));if(art==3)ueber(q,7,5,.35f,.8f,.6f*ss(.16f,.06f,fabsf(fabsf(x)-4.6f))*(fabsf(sinf(y*3.2f))>.35f));}
  if(q.m==GURT)ueber(q,3,5,.2f,.85f,.6f*ss(.5f,.9f,sinf(x*4.5f)));}
// ---- Ropa 16x24 ----
enum{R_BL=1,R_BLA,R_HER,R_WUR,R_STB};
static const St RO={{5,5,0,0,1,1,0},{7,6,.0f,1,.70f,1.05f,.5f},{3,4,.0f,.72f,.55f,1.08f,.4f},{2,7,.0f,.5f,.7f,1.1f,.7f},{3,4,.1f,.6f,.5f,.95f,.1f},{6,1,0,.5f,.9f,1.05f,.6f}};
static Tr ropa(V p,int f){TR;auto Q=[](float x,float y,float z=0){return P(x,y,z,16,24);};
  // Blaetterknolle
  float b=eb(p,Q(8.0f,18.0f,0),4.6f,4.0f,4.0f);for(int i=0;i<7;i++){float a=-1.5f+i*.5f,z=cosf(a);V q=p-Q(8.0f+4.1f*sinf(a),18.2f+.8f*z,2.6f*z);q=rz(q,-.45f*sinf(a));b=smin(b,smin(eb(q,{0,0,0},1.75f,3.6f,1.2f),kegel(q,{0,-2.0f,.2f},{.5f*sinf(a),-4.1f,.9f},.9f,.15f),.4f),.12f);}u(t,b,R_BLA);
  for(int i=0;i<4;i++){float x=4.8f+i*2.1f;u(t,kegel(p,Q(x,20.8f,1.4f),Q(x+(i-1.5f)*.6f,22.9f-.3f*((i+f)&1),2.2f),.8f,.3f),R_WUR);}
  // Bluetenblaetter: geschwungene Zungen
  V c=Q(8.2f,11.2f,2.8f);struct B{float mx,my,ex,ey;};static const B T[2][6]={{{5.2f,6.3f,3.4f,1.6f},{11.6f,6.3f,14.2f,6.6f},{4.0f,10.4f,1.9f,15.6f},{13.0f,11.0f,14.4f,15.2f},{6.4f,13.6f,4.8f,17.4f},{10.4f,13.6f,10.6f,17.6f}},
    {{5.2f,6.3f,1.7f,5.6f},{11.6f,6.3f,13.4f,2.6f},{4.0f,10.5f,2.0f,14.4f},{12.6f,10.5f,13.6f,14.6f},{7.4f,14.2f,5.8f,18.2f},{10.6f,13.0f,12.0f,16.6f}}};
  for(int i=0;i<6;i++){B a=T[f][i];float z=i<2?.2f:i<4?1.4f:2.6f;V m=Q(a.mx,a.my,2.8f+z),e=Q(a.ex,a.ey,1.8f+z);float d=smin(kegel(p,c,m,.95f,1.25f),kegel(p,m,e,1.25f,.35f),.8f);u(t,d,R_BL);}
  u(t,eb(p,c+V{0,0,1.6f},1.9f,1.6f,1.3f),R_HER);for(int i=0;i<5;i++){float a=i*1.2566f+.3f;u(t,ku(p,c+V{1.05f*cosf(a),.9f*sinf(a),2.7f},.36f),R_STB);}return t;}
static void rd(Probe&q,V p,V n,float k,int f){V c=P(8.2f,11.2f,0,16,24);float x=p.x-c.x,y=p.y-c.y,r=sqrtf(x*x+y*y),a=atan2f(y,x);
  if(q.m==R_BL){ueber(q,2,7,.25f,mixf(.75f,1.05f,k),.75f*ss(4.2f,1.6f,r));ueber(q,6,1,.25f,1.05f,.65f*ss(4.5f,7.5f,r)*k);float s=sinf(r*6.5f+a*3)*sinf(a*17);ueber(q,2,2,0,1.0f,.6f*ss(.55f,.8f,s)*ss(6.5f,4.f,r));}
  if(q.m==R_BLA){float bx=p.x;float v=fabsf(sinf(bx*1.3f+p.y*.15f));ueber(q,3,5,.15f,.85f,.55f*ss(.12f,.03f,v));ueber(q,3,5,.1f,.9f,.35f*ss(.12f,.04f,fabsf(sinf(p.y*2.4f+fabsf(sinf(bx*1.3f))*2.2f))));
  }}
static void bauen(){
  auto H=[](const char*n,std::function<Tr(V)>f,int art,int w=16,int h=16,int sym=0){neu(R_HINOX,HI,n,w,h,f,[=](Probe&q,V p,V n,float k,float){hd(q,p,n,k,art);},sym);};
  H("HV",[](V p){return hkopf(p,false);},0);H("HH",[](V p){return hkopf(p,true);},1);H("HS",hkseit,2);
  H("HA",[](V p){return hrumpf(p,1,false,false);},3,32,32,1);H("HR",[](V p){return hrumpf(p,1,true,false);},3,32,32,1);
  H("HB",[](V p){V q=p;q.y+=2;return hrumpf(q,2,false,false);},3,32,32,1); // um 2 versetzt: Block beginnt bei y=14
  H("H0",[](V p){return hseite(p,0);},4,16,24);H("H1",[](V p){return hseite(p,1);},4,16,24);
  for(int f=0;f<2;f++)neu(R_ROPA,RO,f?"R1":"R0",16,24,[=](V p){return ropa(p,f);},[=](Probe&q,V p,V n,float k,float){rd(q,p,n,k,f);});
}
HAUPT
