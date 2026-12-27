// Bogen 037: Sluggula (Schnecke), Zauberer (Wizzrobe, 16x24 Punkte: Hutblock 16x8 + Leibblock 16x16)
#include "dungeon1.h"
enum{N_,S_LEIB,S_SOHLE,S_STIEL,S_AUGE,S_WARZE,Z_HUT,Z_KREMPE,Z_BAND,Z_NACHT,Z_ROBE,Z_PELZ,Z_FUTTER,Z_HAND,Z_SCHNALLE,Z_SAUM};
static const float PS[16][3]={{0},{255,255,255},{139,82,8},{106,98,189},{148,156,230},{41,41,41},{238,189,24},{180,123,24}};
static const float PZ[16][3]={{0},{255,255,255},{222,65,49},{98,172,41},{172,246,115},{41,41,41},{246,156,74},{197,98,24}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,1,.58f,1.08f,.9f},{2,7,.2f,1,.75f,1.05f,.4f},{7,6,.1f,1,.7f,1.08f,.5f},{6,1,.55f,1,.85f,1.04f,1},{3,4,.1f,1,.75f,1.15f,.8f},
 {7,6,.0f,.62f,.58f,1.12f,.2f},{7,6,.0f,.70f,.58f,1.1f,.15f},{7,5,.35f,.1f,.6f,1.0f,.2f},{5,5,0,0,.8f,1.15f,0},{3,4,.0f,.95f,.58f,1.08f,.15f},{4,1,.35f,1,.82f,1.03f,0},{2,2,0,0,.6f,1.1f,.2f},{7,6,.35f,1,.75f,1.12f,.2f},{6,1,.2f,.9f,.8f,1.1f,1},{4,1,.1f,.8f,.8f,1.03f,.1f}};
// ---- Schnecke, Welt, Blick +z. h = Streckung
struct Sl{float h,lg,sw;};
static V hals(const Sl&K,int i){V a[]={{0,2.0f,-1.4f},{0,3.6f+1.8f*K.h,-1.2f-.5f*K.h},{0,5.0f+2.8f*K.h,-.2f},{0,5.4f+3.6f*K.h,2.2f}};return a[i];}
static Fn schnecke(Sl K){return[=](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);
  float k=kette(p,{hals(K,0),hals(K,1),hals(K,2),hals(K,3)},{4.7f,mixf(4.6f,3.0f,K.h),mixf(3.7f,2.55f,K.h),3.25f},1.5f);k=smin(k,ell(p-V{0,1.9f,-.6f},{5.3f,2.6f,4.8f}),1.4f);k=smin(k,kette(p,{{0,1.6f,-3.2f},{.5f,1.5f,-5.4f-K.lg},{1.2f*K.sw,2.0f,-7.6f-1.6f*K.lg}},{3.2f,2.2f,.7f},1.2f),1.2f);
  float rk=sinf(p.y*2.5f-p.z*.5f);k-=.12f*rk*ss(-2,1,p.z+3)*(p.y>2);u(t,k,S_LEIB);
  float so=std::max(ell(p-V{0,.7f,-1.0f},{6.0f,1.2f,5.6f+K.lg}),-p.y);u(t,so-.1f*sinf(atan2f(p.x,p.z)*12),S_SOHLE);
  V H=hals(K,3);V st=H+V{0,2.0f,.2f};for(int g=-1;g<=1;g+=2){V e=H+V{g*3.9f,4.9f,.6f};u(t,kette(p,{H+V{g*1.4f,1.7f,.2f},H+V{g*2.4f,3.0f,.1f},e},{1.15f,.8f,.75f},.4f),S_STIEL);u(t,len(p-e)-1.3f,S_AUGE);}(void)st;
  return t;};}
// ---- Zauberer. Boden Zeile 22 der 24er Figur. arm: 0 seitlich gestreckt, 1 erhoben, 2 vorgestreckt, 3 unten
static float hutrand(float w){return .55f*sinf(w*2+.6f)+.25f*sinf(w*5);}
static Tr hut(V p){Tr t{1e9f,0};V o=rx(p-V{0,14.6f,-.4f},.20f);float r=hypotf(o.x,o.z*1.12f),w=atan2f(o.x,o.z);float y=o.y+.05f*r*r*.55f-.55f*hutrand(w)*ss(3,7,r)-.4f;
  float kr=std::max(fabsf(y)-.55f,r-7.05f)*.72f;kr=smin(kr,sqrtf((r-6.9f)*(r-6.9f)*.8f+y*y)*.8f-.62f,.4f);u(t,kr,Z_KREMPE);
  float ko=kette(o,{{0,.6f,0},{0,2.2f,0},{.1f,4.2f,.4f},{.5f,6.2f,1.0f},{1.2f,7.5f,1.9f}},{4.0f,3.1f,2.0f,1.15f,.55f},.9f);ko-=.13f*sinf(o.y*3.2f+o.x*.9f);ko=std::max(ko,-o.y);u(t,ko,Z_HUT);
  float bd=std::max(hypotf(o.x,o.z)-4.15f+.22f*o.y,fabsf(o.y-1.5f)-.62f);u(t,bd*.9f,Z_BAND);u(t,std::max(ring(rx(o-V{0,1.4f,4.0f},1.5708f),.95f,.32f),-10.f),Z_SCHNALLE);return t;}
struct Zb{int arm;float schleppe;bool offen;};
static Fn zauberer(Zb Z,float yaw){return[=](V p){Tr t{1e9f,0};if(p.y>8.5f){t=hut(p);if(p.y>20)return t;}V o=ry(p,-yaw);float y=o.y,w=atan2f(o.x,o.z);
  u(t,ell(o-V{0,10.9f,.3f},{3.9f,3.6f,3.7f}),Z_NACHT);
  // Robe: Glocke mit Falten, beim Gleiten nach hinten ausgezogen
  float hz=Z.schleppe*powf(cl((7-y)/7,0,1),1.6f);V r=o;float tl=o.z<0?1+hz*.10f:1;r.z=o.z/tl;float rs=hypotf(r.x,r.z*1.05f);float R=mixf(5.9f,2.7f,powf(cl(y/9.2f,0,1),.85f))+.32f*sinf(w*9)*ss(7,1.5f,y);
  float ro=std::max((rs-R)*.7f,y-8.8f);ro=std::max(ro,.25f+.18f*sinf(w*9)-y);u(t,ro,Z_ROBE);u(t,std::max(ro-.2f,y-1.25f-.18f*sinf(w*9)),Z_SAUM);
  if(Z.offen&&o.z>0){float br=.7f+.24f*(8.2f-y);float v=std::max(std::max(ro-.18f,fabsf(o.x)-br),std::max(y-8.2f,2.4f+.35f*fabsf(o.x)-y));u(t,v,Z_FUTTER);u(t,std::max(ro-.38f,std::max(fabsf(fabsf(o.x)-br)-.5f,std::max(y-8.6f,2.2f-y))),Z_PELZ);}
  else if(o.z>0)u(t,std::max(ro-.3f,std::max(fabsf(o.x)-.45f,y-8.6f)),Z_SAUM);
  // Pelzkragen
  float kr=ring(rx(o-V{0,7.9f,.2f},.28f),3.1f,1.05f)-.16f*sinf(w*11)-.1f*sinf(y*6+w*5);u(t,kr*.85f,Z_PELZ);
  for(int g=-1;g<=1;g+=2){V a{g*2.6f,7.4f,0},e,h;if(Z.arm==0){e={g*4.9f,6.4f,1.0f};h={g*6.2f,6.9f,2.6f};}else if(Z.arm==1){e={g*5.2f,7.8f,.6f};h={g*6.0f,11.0f,2.0f};}else if(Z.arm==2){e={g*3.9f,6.3f,2.4f};h={g*2.6f,7.6f+g*.9f,6.2f};}else{e={g*4.4f,5.4f,-.2f};h={g*4.6f,3.8f,1.6f};}
    V d=norm(h-e);float ae=smin(kegel(o,a,e,1.7f,1.9f),kegel(o,e,h-d*.9f,1.7f,2.05f),.7f);u(t,ae,Z_ROBE);V q=o-(h-d*.6f);float al=dot(q,d);u(t,hypotf(len(q-d*al)-1.75f,al)-.55f,Z_PELZ);
    V hc=h+d*.7f;float ha=len(o-hc)-1.15f;V n=norm(cross(d,V{0,.3f,1}));for(int i=-1;i<=1;i++)ha=smin(ha,kegel(o,hc,hc+d*1.5f+n*(i*.8f)+V{0,.3f,0},.5f,.3f),.2f);u(t,ha,Z_HAND);}
  return t;};}
int main(int c,char**v){
  Figur S;S.pal=PS;S.st=ST;S.deko=[](Probe&q,V p,V n,int f,float k,float sp){float hh=f==1||f==3?.35f:f==4?.75f:1.0f;V H{0,5.4f+3.6f*hh,2.2f};V o=p-H;float x=o.x,y=o.y,ax=fabsf(x);
    if(q.m==S_AUGE){V e=o-V{(x<0?-1:1)*3.9f,4.9f,.6f};V r=norm(V{.05f*(x<0?-1:1),.15f,1});float a=acosf(cl(dot(norm(e),r),-1,1));ueber(q,5,5,0,.8f,ss(.58f,.45f,a));ueber(q,1,1,0,1.05f,ss(.24f,.15f,acosf(cl(dot(norm(e),norm(r+V{-.3f,.4f,0})),-1,1))));}
    if(q.m==S_LEIB){
      if(p.z>0&&y<-2.6f){ueber(q,6,1,.38f,mixf(.8f,1.05f,k),.8f*ss(3.0f,2.3f,ax));ueber(q,7,2,.4f,.9f,.75f*lin(sinf(p.y*2.5f-p.z*.5f)+.75f,.45f)*ss(3.1f,2.5f,ax));}
      if(o.z>1.2f){float my=y+.85f;float off=f<2?1:.0f;if(off>0){ueber(q,2,5,.6f,.85f,ei(x,my,0,0,1.75f,1.45f));ueber(q,5,2,.1f,.8f,ei(x,my,0,0,1.4f,1.12f));ueber(q,1,1,0,1.02f,ei(ax,my,.62f,.80f,.3f,.42f,.1f)+ei(ax,my,.55f,-.85f,.26f,.32f,.1f));}else ueber(q,2,5,.7f,.8f,.95f*lin(my+.1f-.10f*x*x,.24f)*ss(2.2f,1.8f,ax));
}
      {float a=fabsf(atan2f(p.x,p.z+1.2f)),v=(p.y-1.5f)/(4.0f+3.6f*hh);float F[][3]={{1.75f,.18f,1.15f},{2.55f,.42f,1.2f},{1.9f,.66f,.95f},{3.14f,.12f,1.1f},{3.14f,.80f,.95f},{2.45f,.95f,.7f},{1.42f,.42f,.65f},{2.35f,-.02f,.7f}};
        for(auto&w0:F){float w[3]={w0[0],w0[1],w0[2]*(hh<.5f?.72f:1)};float d=hypotf((a-w[0])*(3.6f-1.2f*w[1]),(v-w[1])*(4.0f+3.6f*hh)*.9f);ueber(q,3,5,.25f,.85f,ss(w[2]+.32f,w[2]+.08f,d));ueber(q,3,4,.35f+.5f*k,mixf(.8f,1.15f,k),ss(w[2],w[2]-.2f,d));}}
      ueber(q,2,7,.35f,.85f,.55f*ss(-.5f,-.95f,sinf(p.y*2.5f-p.z*.5f))*(p.z<=0||y>-2.6f)*(o.z<1.2f));}
    if(q.m==S_LEIB)ueber(q,2,7,.2f,.95f,.55f*ss(3.4f,1.2f,p.y));
    if(q.m==S_WARZE)ueber(q,3,5,.2f,.9f,.6f*ss(.5f,.15f,bild(n).z));};
  auto N=[&](const char*n,Sl K,int f,float yaw,float sc,float ox,float oy){dazu(S,n,schnecke(K),f,sc,ox,oy,[=](V p){return ry(p,-yaw);});};
  const float H=3.1416f;N("S0",{1,0,1},0,H,.80f,0,-6.0f);N("S1",{.35f,.2f,1},3,H,.90f,0,-5.6f);N("S2",{1,-.4f,1},0,-1.05f,.80f,-.7f,-5.6f);N("S3",{.75f,.7f,1},4,-1.05f,.80f,-1.3f,-5.4f);N("S4",{1,0,1},0,0,.80f,0,-5.5f);N("S5",{.35f,.2f,1},1,0,.90f,0,-5.0f);N("S6",{1.1f,-.3f,1},2,0,.80f,0,-5.7f);alle(S,v[1]);
  Figur Z;Z.pal=PZ;Z.st=ST;Z.deko=[](Probe&q,V p,V n,int f,float k,float sp){float yaw=f==1?-1.0f:f==2?3.1416f:0;V o=ry(p,-yaw);float x=o.x,y=o.y;
    if(q.m==Z_NACHT&&o.z>0)for(int s=-1;s<=1;s+=2){float X=(x-s*1.65f)*s,Y=y-10.7f,ob=.8f+.36f*X;ueber(q,2,5,.6f,.8f,.4f*ei(X,Y,0,0,1.5f,2.0f,.4f));float a=ei(X,Y,0,0,1.05f,1.6f)*ss(.12f,-.12f,Y-ob);ueber(q,1,1,0,1.05f,a);ueber(q,5,2,.3f,.8f,a*ei(X,Y,-.12f,-.2f,.3f,.6f));}
    if(q.m==Z_PELZ)ueber(q,4,3,.25f,.9f,.45f*ss(.2f,.8f,sinf(o.x*3.1f+o.y*4.3f)*sinf(o.y*3.3f-o.z*3.9f)));
    if(q.m==Z_FUTTER){ueber(q,2,5,.45f,.8f,.7f*lin(x,.2f));for(float yy:{6.4f,4.9f,3.6f})ueber(q,6,1,.4f,1.1f,ei(x,y,0,yy,.42f,.42f));}
    if(q.m==Z_ROBE&&y<3.4f){float w=atan2f(o.x,o.z);ueber(q,4,1,.25f,mixf(.75f,1.05f,k),.75f*lin(y-2.3f-.35f*sinf(w*12),.24f));}
    if(q.m==Z_HUT||q.m==Z_KREMPE){ueber(q,6,1,.25f,1.0f,.35f*ss(.75f,.98f,n.y*.7f-n.x*.4f+n.z*.35f));if(q.m==Z_KREMPE)ueber(q,7,5,.3f,.85f,.55f*lin(hypotf(p.x,p.z*1.12f)-6.2f,.16f));
      if(q.m==Z_HUT){ueber(q,7,5,.35f,.8f,.75f*strich(p.x,p.y,-1.1f,18.3f,.3f,17.5f,.2f));}}};
  auto W=[&](const char*n,Zb B,int f){float yaw=f==1?-1.0f:f==2?3.1416f:0;dazu(Z,n,zauberer(B,yaw),f,.93f,0,-9.4f,nullptr,16,24);};
  W("W0",{1,0,true},0);W("W1",{0,0,true},0);W("W2",{2,4,true},1);W("W3",{3,4.5f,false},1);W("W4",{1,0,false},2);W("W5",{3,0,false},2);alle(Z,v[1]);}
