// Bogen 032: Schleim (Zol), Stalfos-Ritter (24 Punkte breit), Schattengeist
#include "dungeon1_knochen.h"
enum{Z_GEL=T_FREI,Z_LOCH,R_ROT,R_GOLD,R_STIEFEL,R_KLINGE,R_GRIFF,G_NACHT,G_KLAUE};
static const float PZ[16][3]={{0},{255,255,255},{49,90,49},{230,98,24},{222,172,0},{41,41,41},{82,197,148},{65,139,90}};
static const float PR[16][3]={{0},{255,255,255},{213,32,65},{164,106,24},{222,189,82},{41,41,41},{123,222,0},{90,156,0}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{4,1,.0f,1.05f,.82f,1.03f,.4f},{3,4,.35f,1,.7f,1.1f,.4f},{5,3,.0f,.12f,.7f,1.0f,0},{4,1,.4f,1,.85f,1.03f,.4f},{4,1,.8f,.8f,1,1,0},
 {7,6,.0f,1.0f,.62f,1.12f,1.f},{5,7,.0f,.10f,.75f,1.0f,0},{2,2,0,0,.55f,1.15f,.55f},{3,4,.2f,1,.65f,1.15f,.9f},{7,6,.05f,1,.62f,1.05f,.6f},{7,6,.4f,1,.85f,1.15f,.8f},{3,4,.0f,.6f,.6f,1.1f,.6f},{5,5,0,0,.85f,1.75f,.12f},{5,1,.12f,.32f,.9f,1.1f,.2f}};
static Fn schleim(int f){return[=](V p){V b=bild(p);Tr t{1e9f,0};float w=atan2f(b.x,b.z+1);
  if(f==0){float k=kette(b,{{0,-3.2f,0},{-.1f,.6f,0},{.2f,3.2f,0}},{4.9f,3.5f,1.9f},3.0f);k=smin(k,ell(b-V{0,-4.6f,0},{5.4f,2.0f,4.6f}),1.6f);u(t,k,Z_GEL);}
  if(f==1){float k=smin(ell(b-V{0,-2.7f,0},{6.0f,4.2f,5.2f}),ell(b-V{-.8f,-.2f,0},{4.0f,2.7f,3.6f}),2.4f);k=smin(k,ell(b-V{0,-5.2f,0},{6.6f,1.5f,5.0f}),1.4f);u(t,k,Z_GEL);}
  if(f==2){u(t,ell(b-V{0,-4.6f,-1},{6.0f,2.2f,3.0f})+.14f*sinf(w*7),Z_LOCH);u(t,kette(b,{{0,-4.0f,1.0f},{0,-1.6f,1.0f}},{3.7f,2.5f},2),Z_GEL);}
  if(f==3){u(t,ell(b-V{0,.1f,-1},{6.0f,2.5f,3.0f})+.14f*sinf(w*7),Z_LOCH);u(t,ell(b-V{0,.3f,.8f},{3.7f,2.9f,3.0f}),Z_GEL);}
  return t;};}
// ---- Stalfos-Ritter. Lage in Bildpunkten: P(X,Zeile,Tiefe), X 0..24, Boden = Zeile 35
static V P(float X,float r,float z=0){return{X-12,((35-r)+.352f*z)/.936f,z};}
static void klinge(Tr&t,V p,V gr,V sp){V d=norm(sp-gr);float L=len(sp-gr);V n=norm(cross(d,V{0,0,1})),m=cross(n,d);V q=p-gr;float a=dot(q,d),x=dot(q,n),z=dot(q,m);float br=1.25f*cl((L-a)/2.2f,0,1);
  float k=std::max(std::max(fabsf(x)+fabsf(z)*1.6f-br,1.0f-a),a-L)*.6f;u(t,k,R_KLINGE);u(t,kap(p,gr+n*-1.9f+d*1.0f,gr+n*1.9f+d*1.0f,.6f),R_GRIFF);u(t,kap(p,gr-d*1.3f,gr+d*1.0f,.55f),R_GRIFF);u(t,len(p-gr+d*1.9f)-.8f,R_GOLD);}
static void hand(Tr&t,V p,V h,V d){float k=len(p-h)-1.25f;V n=norm(cross(d,V{0,1,.2f}));for(int i=-1;i<=1;i++)k=smin(k,kap(p,h+d*(i*.75f)+n*.8f+V{0,0,.6f},h+d*(i*.75f)-n*.6f+V{0,0,1.0f},.42f),.2f);u(t,k,T_KNO);}
static void stiefel(Tr&t,V p,V f,V zeh,V ob){V o=norm(zeh);V h=norm(ob);float k=smin(kegel(p,f+h*1.3f,f+h*3.6f,1.35f,1.75f),smin(kegel(p,f+h*.6f,f+h*.75f+o*2.7f,1.3f,.95f),kegel(p,f+h*.75f+o*2.4f,f+h*1.8f+o*3.9f,.8f,.2f),.6f),.7f);u(t,k,R_STIEFEL);V q=p-(f+h*3.6f);float a=dot(q,h);V s=q-h*a;u(t,hypotf(len(s)-1.55f,a)-.45f,R_GOLD);}
static void polster(Tr&t,V p,V c,float g,float kipp=0){V q=rz(p-c,g*(-.28f+kipp));float k=ell(q,{3.5f,2.5f,3.1f});k=std::max(k,-1.3f-q.y);u(t,k,R_ROT);float r=ell(q,{3.7f,2.7f,3.3f});u(t,std::max(r,fabsf(q.y+1.15f)-.42f),R_GOLD);u(t,kegel(q,{g*.8f,2.0f,0},{g*2.0f,3.6f,0},.8f,.12f),R_GOLD);for(float x:{-1.7f,1.7f})u(t,len(q-V{x,-.4f,2.9f})-.36f,R_GOLD);}
static void rumpf(Tr&t,V p,V br,V be){V a=norm(br-be);V q=p-br;float y=dot(q,a);V o{dot(q,norm(V{a.y,-a.x,0})),y,q.z};
  u(t,ell(o-V{0,-.2f,-.4f},{4.0f,4.4f,2.4f}),T_DUNK);for(int i=0;i<4;i++){V r=rx(o-V{0,3.0f-i*1.85f,0},.24f);r.z*=1.4f;u(t,ring(r,4.9f-fabsf(i-1.f)*.45f,.64f)*.78f,i&1?T_KNO:T_GEL);}
  u(t,kap(o,{0,3.4f,3.4f},{0,-2.4f,3.0f},.8f),T_KNO);float kr=ring(rx(o-V{0,4.6f,.2f},.30f),2.7f,.85f);u(t,kr,R_GOLD);u(t,ell(o-V{0,3.4f,3.5f},{1.05f,1.2f,.8f}),R_ROT);u(t,ring(rx(o-V{0,3.4f,3.75f},1.5708f),1.05f,.32f),R_GOLD);
  u(t,kap(p,br,be,.8f),T_KNO);for(int i=1;i<4;i++)u(t,len(p-(be+(br-be)*(i*.17f)))-1.15f,T_KNO);
  V s=p-be;V sb=s;s.x=fabsf(s.x);u(t,smin(ell(s-V{2.0f,.3f,0},{2.3f,1.7f,1.5f}),kap(s,{0,-.7f,.6f},{2.0f,-.2f,.5f},.8f),.6f),T_GEL);
  V g=sb-V{0,1.2f,0};g.z*=1.35f;u(t,ring(g,3.0f,.75f)*.8f,R_GRIFF);u(t,ell(sb-V{0,1.0f,2.5f},{1.3f,1.2f,.7f}),R_GOLD);}
static Tr ritter(V p,int f){Tr t{1e9f,0}; // f 0 steht, 1 geduckt, 2 Sprung
  if(f<2){V br=P(11.8f,19.0f),be=P(11.8f,26.0f);rumpf(t,p,br,be);polster(t,p,P(4.2f,15.4f,0),-1);polster(t,p,P(19.8f,15.4f,0),1);
    V hl=P(5.4f,23.2f,3.2f),sp=P(2.6f,5.4f,3.2f);V el=P(2.2f,20.0f,-.5f),er=P(21.4f,20.2f,-.5f),hr=P(17.6f,24.2f,2.4f);
    knochen(t,p,P(4.0f,16.4f),el,.8f);knochen(t,p,el,hl,.72f);u(t,len(p-el)-1.2f,T_GEL);knochen(t,p,P(20.0f,16.4f),er,.8f);knochen(t,p,er,hr,.72f);u(t,len(p-er)-1.2f,T_GEL);
    klinge(t,p,hl,sp);hand(t,p,hl,norm(sp-hl));hand(t,p,hr,norm(er-hr));
    float d=f?-1:0;for(int g=-1;g<=1;g+=2){V hu=P(11.8f+g*2.4f,26.4f),kn=f?P(11.8f+g*8.0f,29.0f,1.5f):P(11.8f+g*5.3f,28.6f,1.0f),fu=P(11.8f+g*(f?5.6f:5.3f),35+d,.3f);
      knochen(t,p,hu,kn,.78f);knochen(t,p,kn,fu+V{0,3.0f,0},.72f);u(t,len(p-kn)-1.15f,T_GEL);stiefel(t,p,fu+V{0,.1f,0},{g*1.f,0,.45f},{0,1,0});}}
  else{V br=P(11.6f,15.6f,-1),be=P(12.2f,20.2f,1.0f);rumpf(t,p,br,be);polster(t,p,P(4.0f,5.2f,-2),-1,-.35f);polster(t,p,P(19.8f,11.6f,1),1,.2f);
    V hl=P(4.4f,14.2f,4.5f),hr=P(7.0f,16.2f,5.0f),sp=P(12.3f,30.8f,4.5f);V d=norm(sp-hl);knochen(t,p,P(3.6f,6.8f,-1),P(2.3f,11.0f,2),.8f);knochen(t,p,P(2.3f,11.0f,2),hl,.72f);knochen(t,p,P(19.2f,13.0f,1),P(15.6f,17.6f,3.5f),.8f);knochen(t,p,P(15.6f,17.6f,3.5f),hr+d*.8f,.72f);
    klinge(t,p,hl+d*2.0f,sp);u(t,kap(p,hl-d*.6f,hl+d*2.2f,.6f),R_GRIFF);hand(t,p,hl,d);hand(t,p,hr,d);
    V k1=P(2.6f,19.6f,2),k2=P(21.4f,19.6f,2),f1=P(5.4f,24.0f,1.5f),f2=P(17.6f,23.6f,2);knochen(t,p,P(10.0f,20.6f,1),k1,.8f);knochen(t,p,k1,f1,.72f);knochen(t,p,P(14.4f,20.6f,1),k2,.8f);knochen(t,p,k2,f2,.72f);u(t,len(p-k1)-1.2f,T_GEL);u(t,len(p-k2)-1.2f,T_GEL);
    stiefel(t,p,f1+V{-1.0f,-1.6f,.5f},{-1,.05f,.5f},{.45f,1,0});stiefel(t,p,f2+V{.2f,-3.4f,1},{.25f,-1,.5f},{-.1f,1,.4f});}
  return t;}
static Tr trumm(V p){Tr t{1e9f,0};auto Q=[](float X,float r,float z=0){return P(X,r+20,z);}; // Zeile 0..16
  V a[][2]={{Q(5.5f,5,-1),Q(14.5f,3,-1)},{Q(7,8.4f,1),Q(16.5f,6.2f,0)},{Q(8.5f,2.6f,-3),Q(12.5f,7.4f,-1)},{Q(6.4f,12.4f,3),Q(15.6f,13.4f,3)},{Q(12,10.6f,1),Q(20.6f,8.4f,0)},{Q(13.4f,14.0f,4),Q(17.6f,8.0f,2)},{Q(2.4f,6.8f,-2),Q(6.2f,3.4f,-3)},{Q(16,10.6f,1),Q(20.8f,13.0f,2)}};
  int i=0;for(auto&k:a)knochen(t,p,k[0],k[1],.72f,i++%3==2?T_GEL:T_KNO);
  for(int k=0;k<4;k++){V r=rz(rx(p-Q(12.2f+k*.9f,9.2f-k*1.5f,-1),.5f),-.35f);u(t,std::max(ring(r,4.4f-.3f*k,.62f),-r.z-2.8f),k&1?T_KNO:T_GEL);}u(t,ell(p-Q(12,9.6f,-2),{7.4f,3.6f,3.0f}),T_DUNK);
  polster(t,p,Q(19.2f,4.8f,0),1,.25f);polster(t,p,Q(4.4f,10.6f,3),-1,-.3f);
  stiefel(t,p,Q(6.6f,15.0f,4),{-1,0,.4f},{.1f,1,0});stiefel(t,p,Q(18.6f,15.0f,4),{1,0,.4f},{-.1f,1,0});klinge(t,p,Q(3.4f,3.2f,4),Q(14.4f,14.8f,7));return t;}
// ---- Schattengeist, Bildraum: Kopf im Ursprung, Schwanz nach +y, Blick -y und z
static void geist(Tr&t,V b,float w,int art){
  float k=kette(b,{{0,0,0},{.2f*w,4.6f,-.5f},{-.8f*w,9.4f,-1},{.5f*w,13.2f,-1},{-.3f*w,17.0f,-1}},{3.9f,3.7f,2.3f,1.2f,.15f},2.0f);k=smin(k,ell(b-V{0,-1.0f,.5f},{3.4f,3.2f,3.0f}),1.0f);k-=.22f*sinf(b.x*2.4f+1.5f*sinf(b.y*.7f))*ss(1.5f,6,b.y);
  for(int g=-1;g<=1;g+=2)k=smin(k,kegel(b,{g*2.2f,2.4f,-.6f},{g*4.2f,4.4f+art,-1},.9f,.1f),.7f);u(t,k,G_NACHT);
  for(int g=-1;g<=1;g+=2){V e{g*5.2f,1.8f+(art&&g>0?-1.5f:0),.6f},h{g*6.3f,-1.6f+(art&&g>0?-2.4f:0),1.4f};float a=kette(b,{{g*2.6f,1.2f,0},e,h},{1.2f,.85f,.7f},.6f);u(t,a,G_NACHT);u(t,len(b-h)-1.0f,G_NACHT);for(int i=-1;i<=1;i++)u(t,kegel(b,h+V{i*.55f,-.5f,.2f},h+V{i*.95f-g*.3f,-2.1f,.5f},.40f,.10f),G_KLAUE);}}
int main(int c,char**v){
  Figur Z;Z.pal=PZ;Z.st=ST;Z.deko=[](Probe&q,V p,V n,int f,float k,float sp){V b=bild(p);float x=b.x,y=b.y;
    if(q.m==Z_LOCH)return;if(q.m!=Z_GEL)return;float cx=f<2?1.1f:0,cy=f==0?-1.0f:f==1?-2.2f:f==2?-2.0f:.7f,sc=f<2?1:.82f;float ab=f==0?1.9f:f==1?2.2f:1.7f;
    ueber(q,7,2,.45f*(f<2),.72f,.6f*ss(f==3?.2f:-3.2f,f==3?-2.4f:-7.0f,y));if(f>1)ueber(q,5,7,.12f,.9f,.95f*ss(f==3?-.4f:-3.4f,f==3?-1.7f:-5.0f,y));
    ueber(q,6,1,.35f,1.05f,.55f*ei(x,y,f==1?-3.2f:-1.7f,f==0?2.2f:f==1?-.2f:9,1.5f,1.9f,1.2f)*(f<2));ueber(q,1,1,0,1,.95f*ei(x,y,f==1?-2.6f:-1.0f,f==0?3.3f:.9f,.7f,.5f,.25f)*(f<2));
    for(int s=-1;s<=1;s+=2){float X=x-cx-s*ab*.82f,Y=y-cy;ueber(q,2,5,.35f,.85f,ei(X,Y,0,0,1.35f*sc,1.95f*sc));float a=ei(X,Y,0,0,1.05f*sc,1.65f*sc)*ss(.14f,-.14f,Y-(.75f+.42f*s*X)*sc);ueber(q,1,1,0,1.03f,a);ueber(q,5,2,.15f,.8f,a*ei(X,Y,.18f*(f<2),-.3f,.55f*sc,.95f*sc));ueber(q,1,1,0,1.05f,ei(X,Y,-.15f,.1f,.26f,.32f));ueber(q,5,2,.2f,.85f,lin(Y-(.8f+.42f*s*X)*sc,.26f)*ss(1.45f*sc,1.2f*sc,fabsf(X)));}
    if(f<2)ueber(q,2,5,.4f,.8f,.9f*lin(y-cy+2.7f+.16f*(x-cx)*(x-cx),.24f)*ss(1.6f,1.2f,fabsf(x-cx)));};
  dazu(Z,"Z0",schleim(2),2);dazu(Z,"Z1",schleim(0),0,1,0,.4f);dazu(Z,"Z2",schleim(1),1,1,0,.3f);dazu(Z,"Z3",schleim(3),3,1,0,0,nullptr,16,8);alle(Z,v[1]);
  Figur R;R.pal=PR;R.st=ST;R.deko=[](Probe&q,V p,V n,int ges,float k,float sp){float x=p.x,y=p.y,ax=fabsf(x);
    if(ges==1){if(q.m==T_DUNK&&p.z>1&&y>-3.2f)for(int s=-1;s<=1;s+=2){ueber(q,2,2,0,1.15f,ei(x,y,s*2.15f,-.95f,.95f,1.0f,.35f));ueber(q,1,2,.25f,1.1f,ei(x,y,s*2.15f-.2f,-.75f,.36f,.4f,.15f));}
      if(q.m==T_ZAHN){ueber(q,5,3,.3f,.9f,.95f*ss(.75f,.95f,fabsf(cosf(x*2.1f)))*(p.z>0));ueber(q,5,3,.2f,.9f,.9f*lin(y+4.35f,.16f)*(p.z>0));}
      if(q.m==T_KNO){V nb=bild(n);ueber(q,4,3,.12f,mixf(.8f,1.08f,k),.9f*ss(.68f,.25f,nb.z));ueber(q,4,3,.35f,.95f,.85f*ei(ax,y,3.1f,-2.6f,.8f,.6f,.5f));ueber(q,5,5,0,.8f,ss(.9f,.7f,hypotf(ax-.28f,(y+2.45f)*.75f)*1.6f));
        ueber(q,3,4,.3f,.9f,.7f*std::max({strich(ax,y,.9f,2.6f,2.4f,3.0f,.22f),strich(x,y,-1.5f,5.0f,-2.1f,3.9f,.24f),strich(x,y,-2.1f,3.9f,-1.4f,3.4f,.2f)})*(p.z>0));}}
    if(q.m==R_KLINGE)ueber(q,1,6,.05f,1.05f,.95f*ss(-.1f,.12f,n.x*.8f+n.y*.3f));
    if(q.m==R_STIEFEL)ueber(q,1,6,.3f,1.05f,.6f*ss(.75f,.95f,n.y));};
  auto D=[](float yaw){return[=](V p){return ry(p,-yaw);};};auto K=[](V p){return schaedel(p,false);};
  dazu(R,"K0",K,1,1.16f,0,.75f,D(0));dazu(R,"K1",K,1,1.13f,.2f,.8f,D(-.85f));
  auto T=[&](const char*n,int f,float cx,float cz,int bw,int bh){dazu(R,n,[=](V p){return ritter(p,f);},0,1,12-cx,-(35-cz),nullptr,bw,bh);};
  T("RK",0,12,16,24,24);T("L0",0,5,32,8,8);T("L1",1,5,31,8,8);
  dazu(R,"SP",[](V p){Tr t=ritter(p,2);V q=(p-P(12.0f,8.2f,2))*(1/1.1f);Tr s=schaedel(q,false);s.d*=1.1f;if(s.d<t.d){t=s;}return t;},5,1,0,-19,nullptr,24,32);
  auto alt=R.deko;R.deko=[alt](Probe&q,V p,V n,int ges,float k,float sp){if(ges==5){V s=(p-P(12.0f,8.2f,2))*(1/1.1f);if(len(s)<8.2f&&(q.m==T_KNO||q.m==T_ZAHN||q.m==T_DUNK)&&s.y>-6.3f)alt(q,s,n,1,k,sp);else alt(q,p,n,0,k,sp);}else alt(q,p,n,ges,k,sp);};
  dazu(R,"TR",trumm,0,1,0,-7,nullptr,24,16);alle(R,v[1]);
  Figur G;G.pal=PR;G.st=ST;G.deko=[](Probe&q,V p,V n,int ges,float k,float sp){if(q.m!=G_NACHT)return;float x=p.x,y=p.y;if(p.z<0)return;
    if(ges<2){for(int s=-1;s<=1;s+=2){float X=(x-s*1.75f)*s,Y=y+.9f,ob=.35f+.4f*X;ueber(q,2,5,.45f,.9f,.9f*ei(X,Y,0,0,1.7f,1.25f,.4f));float a=ei(X,Y,0,0,1.25f,.95f)*ss(.12f,-.12f,Y-ob);ueber(q,2,1,.12f,1.25f,a);ueber(q,1,2,.1f,1.1f,a*ei(X,Y,-.25f,-.1f,.35f,.45f));}
      ueber(q,2,5,.35f,1.0f,.85f*lin(y+2.75f-.12f*x*x-.28f*fabsf(fmodf(fabsf(x)+.4f,.8f)-.4f)*2,.24f)*(fabsf(x)<1.9f));}
    else for(int s=-1;s<=1;s+=2){ueber(q,1,1,0,1.03f,ei(x,y,s*1.15f,-.3f,.8f,1.0f));ueber(q,5,5,0,.8f,ei(x,y,s*1.0f,-.4f,.36f,.5f));}};
  auto GG=[](int art){return[=](V b){Tr t{1e9f,0};geist(t,b,1,art);return t;};};
  dazu(G,"GH",GG(0),0,.98f,-7.3f,.4f,[](V p){V b=bild(p);return rz(b,1.5708f);},24,16);dazu(G,"GV",GG(1),1,.98f,0,-6.6f,[](V p){return bild(p);},16,24);
  for(int i=0;i<2;i++)dazu(G,i?"G2":"G1",[=](V b){Tr t{1e9f,0};float a=atan2f(b.y,b.x);float k=len(b)-(i?2.35f:2.75f);k-=.55f*powf(.5f+.5f*cosf(a*(i?9:11)+i),2)*ss(1.2f,2.4f,hypotf(b.x,b.y));u(t,k*.7f,G_NACHT);return t;},2,1,0,0,[](V p){return bild(p);},8,8);
  alle(G,v[1]);}
