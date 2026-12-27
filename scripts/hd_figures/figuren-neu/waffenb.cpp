// Bogen 001: Gegenstaende der Welt (Schild, Stein, Busch, Splitter, Fisch, Magiekruege, Pfeil, Kuerbiswesen, Schluessel, Bombe, Mine)
#include "waffen_g.h"
static float blattD(V p,V m,float w,float l,float b){V q=::rz(p-m,-w);q.x-=l*.55f;float x=q.x/l,br=b*(1-x*x)*(1.f-.25f*x);float d=std::max(fabsf(q.y)-br,fabsf(q.z+.35f*x*x-.12f*fabsf(q.y))-.34f);return std::max(d,fabsf(q.x)-l)*.62f;}
struct Bl{float x,y,w,l,b,z;};static std::vector<Bl>RUND;
static void blattMal(Probe&q,V p,const Bl&b){V r=::rz(p-V{b.x,b.y,0},-b.w);float x=r.x-b.l*.55f;ueber(q,3,4,.0f,.55f,.8f*ss(.17f,.06f,fabsf(r.y)));ueber(q,3,4,.3f,.75f,.5f*ss(.8f,.97f,sinf((x-fabsf(r.y)*1.1f)*5.5f)));if(r.y<-.1f)ueber(q,4,6,.18f,1.12f,.4f);}
static void kruke(Z&z,float s,float cy){ // grosser Magiekrug 8x16 (s=1)
  auto X=[&](float x){return 4+(x-4)*s;};auto Y=[&](float y){return cy+(y-8)*s;};
  z.e(4,Y(11.6f),3.1f*s,3.3f*s,3.0f*s,H34);z.k(4,Y(4.6f),4,Y(8.8f),1.45f*s,1.6f*s,H34S);z.ri(4,Y(8.7f),1.75f*s,.75f*s,H76,.5f,2.f);z.e(4,Y(2.6f),3.15f*s,1.6f*s,2.6f*s,H34);z.e(4,Y(1.75f),1.9f*s,.5f*s,1.2f*s,SW,1.9f);z.b(X(4),Y(14.6f),2.0f*s,.55f*s,1.9f*s,.4f*s,H76);}
static void kuerbisMal(Probe&q,V p,float k,float cx,float cy,float ab_,float mund,float rx){float x=p.x-cx,y=p.y-cy;
  if(q.m==H76)ueber(q,7,5,.2f,.9f,.45f*li(sinf(x*1.25f/(1+.03f*y*y))*.6f,.07f));
  if(q.m==WS)for(int s=-1;s<=1;s+=2){float X=(x-s*ab_)*s,Y=y;ueber(q,5,5,0,1,std::max(ei(X,Y,-.35f,.35f,.62f,.78f),ss(-.35f,-.55f,Y+.0f-.32f*X)));ueber(q,1,1,0,1,ei(x,Y,s*ab_-s*.35f-.22f,.12f,.2f,.22f,.05f));}
  if(q.m==H76){float b=fabsf(x),yy=y-mund;float m=ss(1.f,.8f,sqrtf(b*b/(rx*rx)+yy*yy/2.2f))*(yy>-.1f-.05f*b);ueber(q,5,2,.25f,.7f,m);ueber(q,2,1,.15f,1.05f,ei(x,yy,.3f,1.25f,rx*.55f,.62f)*m);ueber(q,1,1,0,1.05f,m*(yy<.55f)*(fabsf(fabsf(x)-rx*.45f)<.42f));}}
static void ranke(Z&z,float x,float y,float h){z.k(x,y,x+.3f,y-h,.42f,.36f,D3);Bl b[]={{x+.2f,y-h*.55f,3.5f,1.7f,1.0f,.5f},{x+.2f,y-h*.7f,-.35f,1.8f,1.0f,.6f},{x+.2f,y-h*.9f,-2.1f,1.5f,.9f,.3f}};for(auto&c:b)z.m(blattD(z.p,{c.x,c.y,c.z},c.w,c.l,c.b),H34S);}
static void fischleib(Z&z,V a,V b,V c,V f,V n){ // Kopf a, Mitte b, Schwanzansatz c, Flossenrichtungen
  float d=smin(kegel(z.p,a,b,1.65f,1.95f),kegel(z.p,b,c,1.95f,.62f),1.1f);z.m(d,H34);(void)f;(void)n;}
int main(int c,char**v){
  ding("tafel",16,16,STEIN,[](Z&z){z.k(8,9,8,15.0f,1.1f,.95f,D5S);z.b(8,3.4f,6.6f,2.0f,1.2f,.6f,D5S,-.2f);z.b(8,9.0f,5.6f,3.3f,1.5f,.7f,D5S,.4f);for(int g=-1;g<=1;g+=2){z.e(8+g*4.9f,6.5f,.45f,.45f,.5f,SW,2.f);z.e(8+g*4.9f,11.5f,.45f,.45f,.5f,SW,2.f);}},
    [](Probe&q,V p,float k){if(q.m!=D5S)return;float x=p.x-8,y=p.y;if(y>5.7f){for(float Y:{7.6f,9.1f,10.6f})ueber(q,1,5,.2f,.8f,.85f*li(y-Y-.10f*sinf(x*5+Y),.24f)*ss(3.9f,3.6f,fabsf(x)-(Y>10?-1.2f:0))*(sinf(x*2.3f+Y*3)>-.75f));}ueber(q,1,5,.55f,.8f,.35f*li(sinf(y*3.3f+.5f*sinf(x*.8f))*.3f,.05f)*(y<5.7f||fabsf(x)>4.3f));},1);
  // Hebestein: Achteck, je Seite eine Facette, oben eine helle Bruchflaeche
  ding("stein",16,16,STEIN,[](Z&z){float d=std::max(z.B(8,8,6.6f,6.6f)-.6f,(fabsf(z.p.x-8)+fabsf(z.p.y-8))*.7071f-7.0f);z.m(z.X(d,3.f,2.2f),D2);},
    [](Probe&q,V p,float k){float x=p.x-8,y=p.y-7.6f;float r=std::max(std::max(fabsf(x),fabsf(y)),(fabsf(x)+fabsf(y))*.7071f);int se=(int)floorf((atan2f(y,x)+.3927f+6.2832f)/.7854f)&7;static const float H[]={.62f,.35f,.18f,.42f,.70f,.95f,1.0f,.85f};float h=H[se];
      if(r>4.3f){if(h<.5f)misch(q,2,7,h,mixf(.70f,1.02f,h*2));else misch(q,7,6,(h-.5f)*1.2f,1.02f);float a=(atan2f(y,x)+.3927f)/.7854f;a-=floorf(a);float e=std::min(a,1-a)*r*.785f;ueber(q,6,7,.3f,1.05f,.55f*li(e,.13f));}
      else{misch(q,7,6,.45f+.35f*ss(3.f,-3.f,y+x*.4f),1.03f);ueber(q,6,6,0,1.12f,.7f*ei(x,y,-1.2f,-1.8f,1.9f,1.1f,.3f));float ri=std::min(std::min(ab(p,8.6f,4.2f,7.8f,6.6f),ab(p,7.8f,6.6f,9.4f,8.6f)),std::min(ab(p,9.4f,8.6f,8.7f,11.0f),ab(p,7.8f,6.6f,5.7f,7.6f)));ueber(q,2,1,.35f,.8f,.85f*li(ri,.15f));}
      ueber(q,6,6,0,1.1f,.8f*li(r-4.3f,.16f)*(y<1.5f));ueber(q,2,7,.2f,.8f,.6f*li(r-4.3f,.14f)*(y>=1.5f));},1);
  {RUND.clear();for(int i=0;i<11;i++){float a=i*.5712f+.2f;RUND.push_back({8+4.0f*cosf(a),8+4.0f*sinf(a),a,2.6f,1.9f,0});}for(int i=0;i<8;i++){float a=i*.785f+.45f;RUND.push_back({8+2.3f*cosf(a),8+2.2f*sinf(a),a,2.4f,1.7f,1.0f});}for(int i=0;i<5;i++){float a=i*1.2566f-.3f;RUND.push_back({8+.5f*cosf(a),7.8f+.5f*sinf(a),a,2.1f,1.4f,1.9f});}}
  ding("busch",16,16,STEIN,[](Z&z){z.e(8,8,6.0f,6.0f,1.6f,D3,-1.2f);for(auto&b:RUND)z.m(blattD(z.p,{b.x,b.y,b.z},b.w,b.l,b.b),H34S);},[](Probe&q,V p,float k){if(q.m!=H34S)return;float be=1e9f;const Bl*B=0;for(auto&b:RUND){float d=blattD(p,{b.x,b.y,b.z},b.w,b.l,b.b);if(d<be){be=d;B=&b;}}blattMal(q,p,*B);if(B->z<.5f)ueber(q,3,5,.12f,.8f,.55f);else if(B->z<1.5f)ueber(q,3,4,.1f,.9f,.3f);},1);
  // Splitter
  auto brock=[](float cx,float cy,float r){return [=](Z&z){float x=z.p.x-cx,y=z.p.y-cy;float d=std::max(std::max(fabsf(x)*.95f+.12f*y-r,fabsf(y)-r*.82f),std::max((fabsf(x-.2f)+fabsf(y))*.72f-r*.92f,(-x*.8f-y*.6f)-r*.86f));z.m(z.X(d,1.8f,.7f),D6);};};
  auto gr=[](float cx,float cy,float r){return [=](Probe&q,V p,float k){float x=(p.x-cx)/r,y=(p.y-cy)/r;float u1=y+.10f-.25f*fabsf(x+.1f),li_=x-.15f-.2f*y;if(u1<0)misch(q,6,6,0,1.0f-.08f*(x>.1f));else if(li_<0)misch(q,7,6,.35f,.95f);else misch(q,7,5,.15f,.75f);ueber(q,6,6,0,1.1f,.8f*std::max(li(u1*r,.12f),li(li_*r,.1f)*(u1>0)));};};
  ding("s1",8,8,STEIN,brock(3.5f,4.0f,2.4f),gr(3.5f,4.0f,2.4f),1);ding("s2",8,8,STEIN,brock(3.8f,4.2f,3.1f),gr(3.8f,4.2f,3.1f),1);
  auto lb=[](float x,float y,float w,float l,float b){return [=](Z&z){z.m(blattD(z.p,{x,y,0},w,l,b),H34S);};};auto lm=[](Bl b){return [=](Probe&q,V p,float k){blattMal(q,p,b);};};
  ding("l1",8,8,STEIN,lb(2.6f,2.3f,.72f,2.7f,1.3f),lm({2.6f,2.3f,.72f,2.7f,1.3f,0}),1);ding("l2",8,8,STEIN,lb(2.0f,6.0f,-.78f,3.7f,1.5f),lm({2.0f,6.0f,-.78f,3.7f,1.5f,0}),1);
  auto span=[](float x,float y,float hx,float hy,float w){return [=](Z&z){z.b(x,y,hx,hy,.9f,.4f,D5S,0,w);};};Mal sm=[](Probe&q,V p,float k){ueber(q,1,5,.55f,.8f,.5f*li(sinf((p.y*1.2f-p.x*.5f)*2.6f)*.38f,.07f));};
  ding("h1",8,8,STEIN,span(3.9f,3.9f,2.7f,1.6f,.35f),sm,1);ding("h2",8,8,STEIN,span(4.0f,3.9f,2.2f,1.2f,-.6f),sm,1);
  // Magiekruege
  Mal km=[](Probe&q,V p,float k){if(q.m==H34){bool g=p.y>8.5f;float x=p.x-4;ueber(q,1,1,0,1.05f,.9f*(g?ei(p.x,p.y,2.6f,10.4f,.55f,.8f):ei(p.x,p.y,2.4f,2.2f,.8f,.32f)));if(g)ueber(q,6,1,.2f,1.05f,.95f*std::max(ei(x,p.y,.3f,12.0f,.36f,1.15f,.05f),ei(x,p.y,.3f,12.0f,1.1f,.36f,.05f)));}};
  ding("k2",8,16,GRUEN,[](Z&z){kruke(z,1,8);},km);ding("k1",8,8,GRUEN,[](Z&z){z.e(4,5.3f,2.55f,2.0f,2.2f,H34);z.k(4,2.4f,4,4,1.0f,1.2f,H34S);z.e(4,1.6f,2.0f,.95f,1.7f,H34);z.b(4,3.7f,1.45f,.42f,1.7f,.3f,H76);},[](Probe&q,V p,float k){if(q.m==H34)ueber(q,1,1,0,1.05f,.9f*ei(p.x,p.y,3.0f,4.7f,.5f,.5f));});
  ding("pf",8,16,BLAU,[](Z&z){z.k(3.5f,2.5f,3.5f,14.2f,.6f,.6f,H76);V q=z.p-V{3.5f,.6f,0};z.m(std::max(std::max((fabsf(q.x)-2.0f*cl(q.y/3.4f,0,1))*.75f,-q.y),std::max(q.y-3.4f+.35f*(2-fabsf(q.x))*.6f,fabsf(q.z)-.65f+.3f*fabsf(q.x))),WS);feder(z,{3.5f,14.6f,0},{0,-1,0},5.0f,2.35f,H34S);},[](Probe&q,V p,float k){if(q.m==H34S)federMal(q,p,{3.5f,14.6f,0},{0,-1,0},3);if(q.m==WS)ueber(q,5,1,.6f,.95f,.6f*li(p.x-3.5f,.1f)*(p.y>1.6f));});
  // Kuerbiswesen
  ding("kw",16,16,GRUEN,[](Z&z){float d=smin(z.E(5.6f,10.9f,4.6f,3.9f,4.2f),z.E(10.4f,10.9f,4.6f,3.9f,4.2f),2.5f);d=smin(d,z.E(8,10.6f,4.4f,4.3f,4.6f),1.5f);z.m(d,H76);z.e(5.5f,10.0f,1.65f,1.7f,1.2f,WS,3.9f);z.e(10.5f,10.0f,1.65f,1.7f,1.2f,WS,3.9f);ranke(z,8,7.0f,4.6f);},[](Probe&q,V p,float k){kuerbisMal(q,p,k,8,10.0f,2.5f,2.0f,2.4f);});
  ding("kh",16,16,GRUEN,[](Z&z){float d=smin(z.E(8,10.6f,5.8f,4.3f,4.4f),z.E(8.2f,6.0f,3.4f,3.4f,3.3f),2.6f);z.m(d,H76);z.e(5.9f,7.6f,1.6f,1.75f,1.2f,WS,3.6f);z.e(10.3f,7.6f,1.6f,1.75f,1.2f,WS,3.6f);ranke(z,8.4f,3.6f,1.7f);},[](Probe&q,V p,float k){kuerbisMal(q,p,k,8.1f,7.6f,2.2f,2.9f,2.3f);});
  // Schluessel
  ding("key",8,16,GRUEN,[](Z&z){float d=z.X(std::max(z.B(4,3.8f,2.2f,2.4f)-.6f,-(z.B(4,3.8f,.55f,.75f)-.35f)),1.0f,.6f);for(int g=-1;g<=1;g+=2)d=std::min(d,z.E(4+g*2.5f,1.7f,.95f,.95f,.95f));z.m(d,H76);z.k(3.5f,7.2f,3.5f,14.0f,.85f,.8f,H76);z.ri(3.5f,8.0f,.8f,.42f,D6,0,5.f);z.b(5.0f,10.3f,1.35f,.6f,.75f,.3f,H76);z.b(5.2f,12.9f,1.5f,.7f,.75f,.3f,H76);},[](Probe&q,V p,float k){ueber(q,1,1,0,1.05f,.85f*std::max(li(ab(p,1.9f,2.6f,1.9f,5.2f),.18f),li(ab(p,3.15f,9.0f,3.15f,12.5f),.14f)));});
  ding("bombe",16,16,BLAU,[](Z&z){bombe(z,7.5f,9.2f,5.05f);},[](Probe&q,V p,float k){bombeMal(q,p,7.5f,9.2f,5.05f,k);});
  // Fische: liegend mit hochgeschlagenem Schwanz, stehend gekruemmt
  auto fm=[](V auge,V d,bool st){return [=](Probe&q,V p,float k){if(q.m!=H34)return;V n{-d.y,d.x,0};V r=p-auge;float x=dot(r,d),y=dot(r,n);
    ueber(q,1,4,.12f,1.05f,.92f*ss(.35f,.75f,st?(6.0f-p.x)*-1.f+1.2f:(p.y-3.4f+.06f*(p.x-6)*(p.x-6)))*1.f);ueber(q,3,5,.2f,.8f,.6f*ss(.75f,.95f,sinf(x*4.2f)*sinf(y*4.4f+1.57f*floorf(x*1.33f)))*(x>1.6f)*(st?p.x<5.6f:p.y<3.2f));ueber(q,3,5,.4f,.75f,.8f*li(sqrtf((x+.1f)*(x+.1f)+y*y)-1.55f,.13f)*(x>0));
    ueber(q,1,1,0,1.05f,ei(p.x,p.y,auge.x,auge.y,.62f,.62f));ueber(q,5,5,0,1,ei(p.x,p.y,auge.x-.1f,auge.y,.36f,.36f));};};
  ding("f1",16,8,BLAU,[](Z&z){fischleib(z,{3.0f,3.6f,0},{6.4f,4.7f,0},{11.2f,4.1f,0},{0,0,0},{0,0,0});z.m(z.X(smin(z.K(11.0f,4.2f,13.4f,1.7f,.6f,.85f),z.K(11.0f,4.2f,14.3f,5.0f,.6f,.9f),.5f),.6f,.4f),H76);z.m(z.X(z.K(6.5f,3.1f,8.6f,1.5f,.8f,.35f),.5f,.3f),H76);z.m(z.X(z.K2(6.6f,5.4f,8.4f,6.7f,.55f,.35f),2.0f,.3f),H76);},fm({2.7f,3.0f,1.5f},{1,.15f,0},false));
  ding("f2",8,16,BLAU,[](Z&z){fischleib(z,{5.2f,2.8f,0},{3.5f,6.4f,0},{4.1f,10.9f,0},{0,0,0},{0,0,0});z.m(z.X(smin(z.K(4.1f,10.7f,2.6f,14.0f,.6f,.85f),z.K(4.1f,10.7f,6.2f,13.9f,.6f,.9f),.5f),.6f,.4f),H76);z.m(z.X(z.K(1.9f,6.2f,1.1f,8.6f,.75f,.35f),.5f,.3f),H76);z.m(z.X(z.K2(4.8f,7.2f,6.5f,8.6f,.55f,.35f),2.0f,.3f),H76);},fm({4.4f,2.6f,1.5f},{-.35f,.93f,0},true));
  // Mine: linke Haelfte, gespiegelt ergaenzt
  ding("mine",16,8,BLAU,[](Z&z){z.m(z.E(8,3.5f,3.8f,2.3f,3.0f),H34);for(int g=-1;g<=1;g+=2){z.k(8+g*2.6f,1.9f,8+g*4.5f,.55f,.42f,.22f,SW,-.5f);z.k(8+g*3.2f,3.5f,8+g*6.6f,3.4f,.55f,.20f,SW,-.5f);z.k(8+g*2.9f,5.0f,8+g*3.3f,6.2f,.55f,.45f,SW,-.5f);z.k(8+g*3.3f,6.2f,8+g*4.5f,7.4f,.45f,.22f,SW,-.5f);}},
    [](Probe&q,V p,float k){if(q.m!=H34)return;float x=fabsf(p.x-8),y=p.y;float h=ss(5.4f,2.0f,y+x*x*.13f);misch(q,3,4,h,mixf(.72f,1.04f,ss(5.6f,3.6f,y+x*x*.08f)));ueber(q,1,1,0,1.05f,.95f*ei(x,y,0,2.5f,1.15f,.55f,.25f));ueber(q,5,3,.35f,.8f,.7f*li(y-4.55f+x*x*.05f,.14f));}); // Licht mittig, damit die gespiegelte Haelfte ohne Naht anschliesst
  rechneAlle(v[1]);}
