// Ganon auf Bogen 051: Sprung zur Seite und Flug nach vorn, aus den Modellen von boss2a.cpp
#define main boss2a_main
#include "boss2a.cpp"
#undef main
// Rumpf seitlich im Sprung (Kasten 32x32): Brust nach links, Umhang umweht den Ruecken, oben bleibt Platz fuer das Gesicht
static Tr rumpfS(V p){Tr t{1e9f,0};float x=p.x,y=p.y;
  // Fernes Schulterstueck mit Dorn
  V q=rz(p-V{5.2f,5.4f,-1.5f},-.30f);float k=ell(q,{4.1f,3.5f,4.0f});k=std::max(k,q.y-2.0f);u(t,k,R_ROT);u(t,std::max(k-.32f,fabsf(q.y-1.7f)-.38f)*.9f,R_GOLD);
  u(t,kette(p,{{4.0f,3.4f,-.4f},{2.4f,2.4f,0},{1.9f,.9f,0}},{1.2f,.8f,.08f},.5f),R_HORN);u(t,ring(p,{3.8f,3.4f,-.4f},norm({-.75f,-.65f,.1f}),1.1f,.4f),R_GOLD);
  // Brust, Harnisch, Rock
  float to=ell(p-V{12.0f,16.0f,-1},{8.2f,8.0f,6.6f});to=std::max(to,10.3f-y+.12f*(x-12));u(t,to,R_BAUCH);
  float pl=std::max(to-.7f,std::max(y-19.4f-.25f*(x-6),9.4f-y));u(t,std::max(pl,x-7.4f-.12f*(y-9)),R_PLATTE);u(t,std::max(to-1.0f,std::max(std::min(fabsf(x-7.4f-.12f*(y-9)),fabsf(y-19.4f-.25f*(x-6)))-.4f,8.8f-y)+std::max(0.f,x-7.8f-.12f*(y-9))*9),R_GOLD);
  u(t,std::max(to-1.1f,std::max(fabsf(y-20.6f-.18f*(x-6))-1.0f,-9.f)),R_ROT);u(t,std::max(to-1.3f,fabsf(fabsf(y-20.6f-.18f*(x-6))-1.0f)-.26f),R_GOLD);
  float ro=ell(p-V{12.0f,22.5f,-1.2f},{8.0f,6.6f,6.0f});ro=std::max(ro,y-28.0f+.35f*sinf(x*1.6f));u(t,ro+.10f*sinf(x*1.9f),R_ROBE);
  for(int i=0;i<3;i++){V o=rz(p-V{6.6f+4.1f*i,24.6f+.75f*i,3.9f+.9f*(i==1)+.4f*(i==2)},.26f-.16f*i);float a=quader(o,{0,0,0},{2.1f,2.8f,.8f},.7f);a=std::max(a,fabsf(o.x)*.75f+o.y-3.5f);u(t,a,R_PLATTE);u(t,std::max(a-.28f,std::max(fabsf(fabsf(o.x)*.75f+o.y-3.4f)-.35f,-1.f-o.y))*.8f,R_GOLD);}
  // Perlen und Schaedel auf der Brust
  for(int i=0;i<6;i++){float w=i/5.f;V m=V{12.6f,11.9f,5.6f}*((1-w)*(1-w))+V{12.8f,14.0f,7.4f}*(2*w*(1-w))+V{10.6f,17.6f,7.0f}*(w*w);u(t,len(p-m)-(.95f+.2f*w),R_PERLE);}
  {V m{9.2f,20.6f,6.6f};schaedel(t,m+ry(p-m,.45f),m,.86f);}
  // Umhang: vom Kragen ueber den Ruecken, Saum schwingt nach rechts aus
  float cx=mixf(22.4f,22.3f,ss(6,24,y)),R=mixf(3.4f,8.1f,powf(ss(5.5f,18,y),.7f));V c{x-cx,y,p.z+1.0f};float w=atan2f(c.x,c.z);float um=(sqrtf(c.x*c.x+c.z*c.z*1.25f)-R-.55f*cosf(w*7.5f)*ss(9,18,y))*.68f;
  float hem=28.6f+.16f*(x-20)-.035f*(x-20)*(x-20)+.35f*cosf(w*7.5f);um=std::max(um,std::max(9.6f-.42f*(x-20)+.045f*(x-20)*(x-20)-y,(y-hem)*.85f));
  float zi=kette(p,{{25.0f,22.0f,0},{27.8f,24.6f,.8f},{30.0f,21.8f,1.0f}},{3.8f,2.1f,.15f},1.2f);um=smin(um,zi,1.4f);u(t,um,R_CAPE);
  u(t,std::max(um-.25f,std::max(fabsf(y-hem+1.6f)-.38f,x-27.6f)),R_GOLD);u(t,std::max(um-.15f,std::max(hem-1.4f-y,x-27.4f)),R_ROT);
  // Vorderkante mit Borte, Kragen mit Spange
  u(t,kette(p,{{18.2f,11.2f,4.2f},{15.8f,14.4f,5.0f},{14.4f,19.0f,5.2f},{15.4f,26.6f,5.0f}},{.75f,.65f,.65f,.6f},.6f),R_GOLD);
  u(t,kette(p,{{18.2f,10.8f,4.2f},{22.0f,8.7f,4.4f},{27.0f,9.0f,1.6f}},{1.1f,1.25f,.8f},.5f),R_LEDER);u(t,ell(p-V{18.2f,11.0f,5.4f},{1.4f,1.4f,1.0f}),R_GOLD);u(t,ell(p-V{18.2f,11.0f,6.2f},{.75f,.75f,.6f}),R_ROT);
  return t;}
// Fusssohle von unten: Zehen oben, Ballen und Ferse als hellere Polster
static Tr sohle(V p){p.y-=1.0f;Tr t{1e9f,0};float b=smin(ell(p-V{9.4f,7.6f,0},{4.7f,4.0f,3.0f}),ell(p-V{9.8f,10.8f,-.6f},{3.5f,3.0f,3.0f}),1.4f);b=smin(b,kegel(p,{11.5f,5,-3},{12.6f,3.4f,-4},3.0f,2.4f),1.f);
  for(int i=0;i<4;i++){V a{6.2f+i*2.05f,5.6f-.5f*(i==1||i==2),1.2f},c{5.3f+i*2.55f,3.9f-.9f*(i==1||i==2),2.6f};b=smin(b,kegel(p,a,c,1.35f,1.25f),.2f);u(t,kegel(p,c+V{0,.1f,.8f},c+V{(i-1.5f)*.35f,-1.5f,2.2f},.75f,.10f),H_KRALLE);}
  u(t,b,H_HAUT);u(t,ell(p-V{9.3f,8.0f,2.5f},{3.2f,2.0f,1.1f}),H_SCHN);u(t,ell(p-V{9.8f,11.4f,2.0f},{2.1f,1.7f,1.0f}),H_SCHN);return t;}
int main(int c,char**v){const V LN{-.45f,1.f,.75f},LA{-.35f,1.f,.75f};
  {Figur F;F.pal=P6;F.st=S6;F.deko=dekoG;const float s=.95f;
   auto K=[&](std::string n,float yaw,float cx,float cy,V li){auto in=[=](V p){return rx(ry(p*(1/s),-yaw),.10f);};teil(F,n,32,16,cx,cy,3,li,[=](V p){Tr t=kopfG(in(p),false);t.d*=s;return t;},in);};
   K("K5",-.80f,18.f,7.9f,LN);K("K6",0,16.f,8.0f,MITTE);
   teil(F,"A8",16,16,0,0,0,LA,[](V p){return armG(p,{{10.4f,11.4f,-1},{4.6f,10.8f,.5f},{4.6f,7.6f,2.0f},{.14f,-1,.15f},1,{1,.12f,0},2.0f});});
   // Kachel 13,3 teilt sich das Spiel mit dem Drachenkopf (064.5.2): rechts unten muss leer bleiben
   teil(F,"A9",16,16,0,0,0,LA,[](V p){V q{(p.x-15)/.88f+15,p.y/.88f,p.z/.88f};Tr t=armG(q,{{12.8f,4.5f,-1},{7.2f,4.2f,.3f},{4.2f,7.2f,1.4f},{-.10f,1,.1f},2,{-1,-.1f,0},1.7f});t.d*=.88f;return t;});
   teil(F,"F2",16,16,0,0,0,LA,sohle);alle(F,v[1]);}
  {Figur F;F.pal=P5;F.st=S5;F.deko=dekoR;
   teil(F,"S0",32,32,0,0,2,LN,rumpfS);teil(F,"V3",32,32,16,0,0,MITTE,[](V p){return rumpfV(p,{4.2f,3});});alle(F,v[1]);}}
