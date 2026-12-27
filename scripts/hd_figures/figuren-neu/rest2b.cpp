// rest2b: Felsviertel 001.10.0; Bogen 015 Baumkrone, fliegende Blaetter, Maennchengesicht; 026.0.0 liegendes gruenes Wesen
#include "waffen_g.h"
static const float LAUB[16][3]={{0},{190,214,150},{49,90,24},{198,82,90},{238,139,139},{41,41,41},{131,164,98},{90,123,57}};
static const float KOPF[16][3]={{0},{255,255,255},{246,222,60},{172,90,32},{246,164,106},{41,41,41},{139,222,49},{0,156,57}};
static const float KRO[16][3]={{0},{255,255,255},{197,65,131},{180,139,41},{238,197,115},{41,41,41},{148,213,57},{106,131,32}};
static float h1(float a){a=sinf(a*127.1f)*43758.5453f;return a-floorf(a);}
// Krone: Kuppel mit fuenf uebereinanderliegenden Blattkraenzen, x-Abstand von der Mitte (Bild wird gespiegelt)
struct Kz{float f,u,sp;int n;};
static Kz kranz(float x,float y){float Y=y-(y<20?20:20);float r=hypotf(x/(y<20?1.f:1.f),Y*(Y<0?1.42f:.80f));float a=atan2f(x,Y);
  const float B=4.7f;float g=r+cl(r/12,0,1)*(1.7f*sinf(a*2.6f+.6f)+1.1f*sinf(a*5.3f+r*.16f));int n=(int)floorf(cl(g/B,0,7.99f));Kz k{};for(int i=0;i<3;i++){float nb=floorf(3.2f*(n+1.f)+2);float w=a+.10f*sinf(a*9+n*2.1f);float u=w*nb/3.1416f*1.15f+n*.37f;float zn=floorf(u);u-=zn;float zack=1.75f*powf(fabsf(u-.5f)*2,1.6f)+1.1f*h1(zn*3.1f+n*7.7f);float R=(n+1)*B+.9f-zack;if(g>R){n++;continue;}
    float t=B+1.0f;k={cl(1-(R-g)/t,0,1),u-.5f,R-g,n};break;}
  return k;}
static float kroneR(float a){return 28.7f+.75f*fabsf(sinf(a*7.5f+.3f))+.35f*sinf(a*17.f);}
static float krone(V p){float x=fabsf(p.x-32),y=p.y-28.6f;float a=atan2f(x,y);float R=kroneR(a);float r=hypotf(x,y*1.055f);return (sqrtf(r*r+p.z*p.z*2.2f)-R)*.8f;}
static float blattD(V q,float l,float w){float t=cl((q.y+l)/(2*l),0,1);float b=w*powf(std::max(0.f,sinf(3.1416f*powf(t,.8f))),.8f);return std::max(std::max((fabsf(q.x)-b)*.8f,fabsf(q.y)-l),fabsf(q.z-.25f*fabsf(q.x))-.35f)*.85f;}
struct Lb{float x,y,l,w,a;int s;};
static void laub(Z&z,const std::vector<Lb>&L){float h=0;for(auto&b:L){V q=rz(z.p-V{b.x,b.y,h},-b.a);z.m(blattD(q,b.l,b.w),b.s);h+=.15f;}}
static void laubMal(Probe&q,V p,const std::vector<Lb>&L){float m=1e9f;V r{};const Lb*B=nullptr;float h=0;for(auto&b:L){V e=rz(p-V{b.x,b.y,h},-b.a);float d=blattD(e,b.l,b.w);if(d<m){m=d;r=e;B=&b;}h+=.15f;}
  if(!B)return;float x=fabsf(r.x),y=r.y;ueber(q,B->s==D2?2:7,B->s==D2?7:6,r.x<0?.75f:.15f,1.0f,.85f);ueber(q,6,1,.25f,1.f,.9f*li(r.x,.09f)*(B->l>1.2f));if(B->l>1.6f)ueber(q,2,7,.2f,.8f,.6f*li(sinf((y-x*.9f)*3.4f)*.28f,.06f)*(x>.2f));}
static const std::vector<Lb> L0={{4.6f,5.2f,3.1f,1.6f,-.75f,D7},{10.4f,3.8f,3.6f,1.55f,.35f,D7},{13.4f,6.9f,2.2f,1.2f,.25f,D2},{2.4f,7.3f,2.1f,1.1f,-1.3f,D2},{7.9f,7.6f,3.0f,1.45f,1.45f,D7},{3.9f,12.3f,3.3f,1.5f,.75f,D7},{10.9f,12.2f,3.3f,1.5f,-.55f,D7}},
 L1={{5.3f,5.2f,3.4f,1.35f,-.80f,D7},{12.1f,4.4f,3.0f,1.25f,.95f,D7},{7.4f,12.2f,3.5f,1.4f,-.80f,D7},{12.5f,10.5f,1.15f,.8f,.4f,D2}},
 L2={{7.5f,2.4f,1.25f,.85f,.5f,D7},{2.9f,6.2f,1.8f,1.0f,-.45f,D2},{12.3f,5.6f,1.9f,.95f,.70f,D7},{4.2f,12.3f,1.8f,1.05f,.35f,D2},{11.2f,11.6f,2.1f,1.0f,-1.15f,D7}};
static float fels(V p){float x=fabsf(p.x-16),y=fabsf(p.y-16);float r=std::max(std::max(x,y),(x+y)*.735f);return std::max(std::max(r-15.3f,(r*.62f+p.z*.78f)-11.6f),std::max(fabsf(p.z)-5.2f,-p.z-2));}
int main(int c,char**v){
  ding("fels",32,32,STEIN,[](Z&z){z.m(fels(z.p)*.85f-.25f,D7);},[](Probe&q,V p,float k){float x=fabsf(p.x-16),y=fabsf(p.y-16),dg=(x+y)*.735f;float r=std::max(std::max(x,y),dg);float n=.35f*sinf(x*.9f+1.3f*sinf(y*.7f))+.2f*sinf(y*1.9f+x*.6f);
      bool sch=dg>std::max(x,y);float h=sch?.72f:x>y?.22f:.50f;float R=11.2f+.35f*n;
      if(r>R){float t=(r-R)/(15.3f-R);ueber(q,2,7,cl(h*1.1f-.25f*t+.10f*n,0,1),.98f-.22f*t+.06f*n,1);float e=fabsf(dg-std::max(x,y))*1.2f;ueber(q,7,6,.55f,1.05f,.75f*li(e,.16f));ueber(q,1,2,.55f,.85f,.65f*li(ab({x,y,0},12.2f,2.6f,15.6f,3.9f)+.25f*n-.05f,.12f));ueber(q,1,2,.55f,.85f,.6f*li(ab({x,y,0},10.0f,9.4f,11.4f,11.6f)+.2f*n,.11f));}
      else{float m=.42f+.20f*n+.16f*ss(9.f,2.f,r);ueber(q,7,6,cl(m,0,1),1.0f+.04f*n,1);ueber(q,6,6,0,1.06f,.92f*ss(9.2f,9.7f,r+.5f*n));ueber(q,2,7,.6f,.92f,.7f*li(r+.5f*n-9.1f,.16f));
        float d=hypotf((x-4.9f)/1.5f,(y-4.7f)/1.25f)+.12f*n;float c1=ab({x,y,0},3.6f,5.6f,6.0f,4.0f)+.45f*n;ueber(q,2,7,.55f,.9f,.75f*ss(.75f,.45f,c1));ueber(q,2,7,.2f,.85f,.6f*ss(.35f,.1f,c1-.05f*(x-y)));ueber(q,6,6,0,1.05f,.6f*li(c1-.95f,.11f)*(x*.7f+y<8.4f));(void)d;
        ueber(q,2,7,.35f,.9f,.65f*li(ab({x,y,0},6.2f,5.9f,9.3f,8.0f)+.25f*n-.05f,.11f));}},1);
  ding("krone",64,64,LAUB,[](Z&z){float d=krone(z.p);if(d<2.5f){Kz k=kranz(fabsf(z.p.x-32),z.p.y);d+=.7f*(1-k.f)-.35f;}z.m(d*.62f,D7);},
    [](Probe&q,V p,float k){float x=fabsf(p.x-32),y=p.y;Kz K=kranz(x,y);float hoch=ss(54.f,10.f,y+x*.18f);float h=.10f+.62f*hoch+.42f*(K.f-.55f)+.10f*sinf(x*.9f+y*1.3f)*sinf(y*.8f-x*.5f);h=cl(h,0,1);
      if(h<.5f)ueber(q,2,7,h*2,.86f+.22f*k,1);else ueber(q,7,6,(h-.5f)*1.7f,.90f+.18f*k,1);
      ueber(q,5,2,.55f,.80f,.75f*ss(.42f,.12f,K.f)*(K.n>0));ueber(q,5,2,.8f,.85f,.60f*li(K.sp-.02f,.12f)*(1));
      ueber(q,7,6,.35f+.6f*hoch,1.04f,.65f*li(K.sp-.55f,.16f)*(fabsf(K.u)<.40f));
      ueber(q,5,2,.7f,.85f,.45f*li(K.u-.45f*(K.u>0?1:-1),.05f)*ss(.45f,.75f,K.f));
      float a=atan2f(x,y-20),r=hypotf(x,y-20);float s=sinf(a*r*1.15f+3*sinf(r*1.05f))*sinf(r*2.0f+a*2);ueber(q,h>.5f?6:7,h>.5f?1:6,.12f,1.02f,.40f*ss(.62f,.85f,s));ueber(q,2,7,.3f,.85f,.35f*ss(.62f,.85f,-s));});
  ding("l0",16,16,LAUB,[](Z&z){laub(z,L0);},[](Probe&q,V p,float k){laubMal(q,p,L0);});
  ding("l1",16,16,LAUB,[](Z&z){laub(z,L1);},[](Probe&q,V p,float k){laubMal(q,p,L1);});
  ding("l2",16,16,LAUB,[](Z&z){laub(z,L2);},[](Probe&q,V p,float k){laubMal(q,p,L2);});
  // Gesicht mit gruener Muetze, langen Ohren und breitem Grinsen
  ding("ges",16,16,KOPF,[](Z&z){float s=fabsf(z.p.x-8);z.p.x=8+s;
      z.m(smin(z.E(8,8.6f,4.7f,5.0f,4.4f),z.E(8,11.6f,4.0f,3.6f,3.8f),1.0f),H34);
      {z.m(smin(kegel(z.p,{12.2f,8.8f,.2f},{14.0f,7.4f,0},1.35f,1.35f),kegel(z.p,{14.0f,7.6f,0},{14.1f,3.6f,-.2f},1.35f,.25f),.5f),H34);}
      z.m(std::max(z.E(8,5.2f,4.9f,4.9f,4.8f),z.p.y-4.6f-.04f*s*s*-1.f),H76);z.k(8,4.7f,12.0f,5.4f,.75f,.65f,WS,3.6f);z.k(8,4.7f,12.6f,5.6f,.7f,.6f,WS,2.f);
      z.e(9.9f,7.4f,1.15f,1.45f,.8f,SW,3.7f);z.e(8,9.0f,1.0f,.9f,1.2f,H34,4.6f);z.e(11.0f,10.2f,1.2f,1.0f,1.0f,H34,3.1f);},
    [](Probe&q,V p,float k){float x=fabsf(p.x-8),y=p.y;if(q.m==SW){ueber(q,1,1,0,1.05f,1);ueber(q,5,5,0,1,ei(x,y,1.65f,7.6f,.55f,.95f));ueber(q,1,1,0,1.1f,ei(p.x-8,y,p.x<8?-1.85f:1.45f,7.2f,.22f,.28f));}
      if(q.m==H76)ueber(q,6,1,.3f,1.05f,.6f*ei(p.x,y,6.6f,2.0f,1.1f,.6f));
      if(q.m==H34){if(x<4.4f&&y>10){float o=.055f*x*x;float m=std::max(y-(13.3f-o*2.2f),(11.0f-o*.6f)-y);ueber(q,5,5,0,1,ss(.12f,-.12f,m)*(x<3.4f));float t=std::max(y-(12.35f-o*1.6f),(11.25f-o*.6f)-y);ueber(q,1,1,0,1.03f,ss(.1f,-.1f,t)*(x<3.0f));ueber(q,5,1,.5f,1,.45f*li(sinf(x*3.9f)*.25f,.05f)*(t<0)*(x<3.f));}
        ueber(q,5,3,.1f,.75f,.9f*li(y-5.9f+.14f*(x-1.9f)*1.f,.26f)*(x>.8f&&x<3.3f));if(x>4.6f)ueber(q,3,5,.2f,.8f,.75f*ei(x,y,6.0f,6.8f,.5f,1.7f));}});
  // 026.0: gruenes Wesen, auf dem Bauch liegend und schlafend, Kopf links, Fuesse rechts
  ding("frosch",32,16,KRO,[](Z&z){z.m(smin(z.E(19.4f,8.4f,8.2f,6.3f,5.2f,-1.5f,.10f),z.E(24.2f,7.8f,4.6f,5.6f,4.4f,-1.5f),1.5f),H76);
      z.m(kegel(z.p,{21.6f,8.6f,1.5f},{18.0f,12.2f,3.0f},3.2f,2.2f),H76);z.m(kegel(z.p,{18.0f,12.4f,3.0f},{12.6f,13.6f,3.0f},1.7f,1.25f),H76);
      z.m(kegel(z.p,{26.2f,6.6f,.5f},{28.6f,9.6f,1.0f},2.2f,1.7f),H76);z.m(kegel(z.p,{28.4f,10.2f,1.2f},{25.2f,13.0f,2.2f},1.6f,1.5f),H76);z.e(24.9f,13.1f,2.3f,1.35f,1.5f,D2,3.0f,-.15f);for(int i=0;i<3;i++)z.e(22.9f+i*.95f,12.6f-i*.32f,.6f,.6f,.6f,H61,3.9f);
      z.m(smin(z.E(10.0f,6.3f,5.1f,4.6f,4.8f,2.0f),z.E(9.0f,9.2f,4.4f,2.6f,3.8f,2.6f),1.0f),H76);
      z.m(kegel(z.p,{14.6f,8.0f,1.8f},{15.1f,10.8f,3.6f},1.5f,1.0f),H76);
      z.m(kegel(z.p,{5.4f,8.6f,.8f},{2.9f,11.4f,1.4f},1.5f,1.35f),H76);z.m(kegel(z.p,{2.9f,11.6f,1.4f},{5.8f,13.0f,3.4f},1.4f,1.2f),H76);
      for(int i=0;i<3;i++)z.m(kegel(z.p,{3.2f+i*1.6f,12.9f,4.0f},{2.2f+i*1.75f,14.1f,4.6f},.75f,.45f),H34);
      z.e(14.6f,10.6f,1.45f,1.25f,1.3f,H76,4.2f);for(int i=0;i<3;i++)z.m(kegel(z.p,{14.2f-i*.35f,9.9f+i*.75f,5.0f},{12.2f-i*.1f,8.6f+i*1.05f,5.9f},.62f,.12f),H34);
      z.m(kegel(z.p,{7.4f,9.6f,6.0f},{7.1f,8.3f,6.4f},.5f,.1f),H34);z.m(kegel(z.p,{11.0f,9.6f,6.0f},{11.3f,8.3f,6.2f},.5f,.1f),H34);},
    [](Probe&q,V p,float k){float x=p.x,y=p.y;if(q.m==H76){if(p.z>3.2f&&x<14.6f&&y<11.6f){
          for(int g=-1;g<=1;g+=2){float X=x-(9.1f+g*2.05f);ueber(q,5,7,.1f,.8f,.95f*li(y-7.2f+.32f*X*X-.25f,.20f)*(fabsf(X)<1.15f));}
          float m=y-10.0f+.05f*(x-9.1f)*(x-9.1f);ueber(q,5,2,.25f,.75f,.95f*li(m,.20f)*(fabsf(x-9.1f)<3.2f));ueber(q,2,1,.1f,1.f,ss(.1f,-.1f,std::max(fabsf(x-9.2f)-1.1f,std::max(-m+.1f,m-1.05f+.35f*powf(x-9.2f,2)))));
          ueber(q,5,7,.3f,.8f,.7f*std::max(ei(x,y,8.6f,8.5f,.22f,.26f),ei(x,y,9.7f,8.5f,.22f,.26f)));ueber(q,1,1,0,1.05f,.92f*ei(x,y,9.0f,3.7f,1.9f,.95f));ueber(q,1,1,0,1,.6f*ei(x,y,6.4f,5.6f,.4f,.7f));}
        else if(y<9.5f&&x>13.5f&&x<27.5f){float t=y-2.4f-.03f*(x-20)*(x-20);ueber(q,1,1,0,1.05f,.9f*li(t-.35f,.42f)*ss(15.5f,17.f,x)*ss(26.f,24.5f,x));ueber(q,5,7,.45f,.8f,.7f*li(t-1.7f,.16f)*ss(15.5f,17.f,x)*ss(26.f,24.5f,x));ueber(q,5,7,.45f,.8f,.55f*li(t-3.4f,.15f)*ss(16.5f,18.f,x)*ss(24.5f,23.f,x));}
        if(x>15.5f&&y>4.8f)ueber(q,7,5,.05f,.95f,.6f*std::max(std::max(ei(x,y,17.4f,7.4f,.8f,.6f),ei(x,y,24.6f,6.9f,.9f,.65f)),std::max(ei(x,y,27.4f,8.0f,.55f,.8f),ei(x,y,20.3f,6.4f,.55f,.4f))));}
      if(q.m==D2)ueber(q,1,1,0,1,.55f*ei(x,y,24.4f,12.7f,.8f,.35f));});
  rechneAlle(v[1]);
}
