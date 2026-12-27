// Ganze Figuren: Kapuzenmann, Wahrsager, Wesen der Schattenwelt, Hand, Huhn
#include "dorf1.h"
static const float Q=-1.05f,H=3.14159f;
static V sp(V o){o.x=fabsf(o.x);return o;}
int main(int c,char**v){const char*O=v[1];
 {Person P; // Trankhaendler/Truhenspiel (075.0.0, 16x24)
  P.st[HUT]={7,6,.0f,.95f,.62f,1.06f,0};P.st[KLEID]={7,6,.0f,.72f,.55f,1.05f,0};P.st[SAUM]={6,1,.0f,.45f,.65f,1.05f,0};P.st[HAUT]={3,4,.2f,.95f,.72f,1.05f,0};P.st[EX1]={1,2,.15f,.0f,.85f,1.03f,1.3f};P.st[EX2]={2,2,0,0,.7f,1.1f,.8f};P.st[HOLZ]={3,4,0,.6f,.6f,1.05f,.2f};
  P.g.rot=3;P.g.lid=.35f;P.g.ah=1.5f;P.g.aw=1.15f;P.g.ax=1.95f;P.g.iris=5;P.g.bf=5;P.g.bm=0;P.g.bd=.36f;P.g.bn=.16f;P.g.by=1.7f;P.g.mk=.18f;P.g.mw=1.5f;P.g.wange=.0f;
  const V K{0,13.4f,.3f};const float S=.98f;
  P.extra=[&P,K,S](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HAUT&&p.y>8.5f){V h=(p-K)*(1/S);ueber(q,5,3,.12f,.8f,.93f*ss(-1.2f,1.0f,h.y+.1f*fabsf(h.x)));antlitz(q,h,mixf(.85f,1.05f,k),P.g);}
    if(q.m==EX2)ueber(q,1,2,.2f,1.05f,.85f*ei(p.x,p.y,-.75f,2.1f,.26f,.62f,.3f));
    if(q.m==KLEID&&p.z>0){ueber(q,6,1,.1f,mixf(.65f,1.05f,k),.9f*ss(.17f,.07f,fabsf(p.y-1.6f-.35f*fabsf(sinf(atan2f(p.x,p.z)*5)))));}};
  leibbild(P,"kapuze",[=](V o){Tr t{1e9f,0};V s=sp(o);V h=(o-K)*(1/S);V hs=h;hs.x=s.x/S;
    u(t,schaedel(h,{.92f,.95f,.1f,{.6f,.5f,.7f},-3.05f,0})*S,HAUT);
    float a=ell(h-V{0,.2f,-.5f},{6.5f,6.3f,6.0f});a=smin(a,kegel(h,{0,3.0f,-.6f},{0,8.2f,-1.6f},4.2f,.5f),1.6f);a=smin(a,ell(h-V{0,-3.6f,-.6f},{6.0f,3.2f,5.0f}),1.4f);
    float of=std::max(kegel({h.x,h.y,(h.z-6.0f)*.55f},{0,-2.4f,0},{0,1.2f,0},4.5f,3.7f),.2f-h.z);a=std::max(a,-of);a+=.09f*sinf(hs.x*1.5f-h.y*1.1f+h.z*.8f)*ss(-1,3,h.y);u(t,a*S,HUT);
    float ra=std::max(fabsf(of+.12f)-.48f,ell(h-V{0,.2f,-.5f},{6.8f,6.6f,6.35f}));if(h.y>-5.6f&&h.z>0)u(t,ra*.8f*S,SAUM);
    // Mantel
    float ro=rock(o,.4f,8.4f,5.7f,3.3f,9,.22f,1.57f,1.2f);ro=smin(ro,ell(o-V{0,7.4f,0},{4.6f,2.4f,3.4f}),.9f);u(t,ro,KLEID);if(o.z>0)u(t,std::max(ro-.2f,fabsf(fabsf(o.x)-.35f)-.28f),SAUM);
    // weite Aermel, Haende gefaltet
    for(int g=-1;g<=1;g+=2){V a0{g*4.0f,8.0f,0},e{g*5.6f,5.4f,1.6f},b{g*2.0f,5.3f,4.6f};float k=smin(kegel(o,a0,e,1.6f,1.7f),kegel(o,e,b,1.6f,1.75f),.5f)+.06f*sinf(o.x*3+o.y*2);u(t,k,KLEID);V d=norm(b-e);u(t,std::max(kegel(o,e,b+d*.3f,1.75f,1.95f),fabsf(dot(o-b,d)-.9f)-.35f),SAUM);u(t,smin(ell(o-V{g*1.05f,5.45f,6.1f},{1.1f,1.05f,1.0f}),kegel(o,{g*1.1f,5.9f,6.6f},{g*.25f,6.5f,6.9f},.42f,.34f),.25f),HAND);}
    // Flaeschchen vor dem Mantel
    V f=o-V{0,2.1f,6.1f};float fl=smin(kegel(f,{0,-.45f,0},{0,1.5f,0},1.75f,.62f),kegel(f,{0,1.4f,0},{0,2.5f,0},.55f,.55f),.3f);fl=std::max(fl,-1.6f-f.y);u(t,fl,EX1);u(t,std::max(fl-.06f,f.y-.75f),EX2);u(t,kegel(f,{0,2.5f,0},{0,3.0f,0},.6f,.66f),HOLZ);
    return t;},0,0,-9.4f,.93f,16,24);los(P,O);}
 {Person P; // Wahrsager (075.12.0 und 10.0, 16x24): unten spiegelgleich
  P.st[HUT]={7,6,.0f,.80f,.65f,1.08f,.4f};P.st[HAUT]={7,6,.0f,.22f,.55f,1.0f,.25f};P.st[KLEID]={7,6,.0f,.45f,.6f,1.05f,0};P.st[SAUM]={6,1,.0f,.25f,.65f,1.05f,0};P.st[HAND]={3,4,.2f,1,.85f,1.1f,.2f};P.st[EX1]={6,1,.05f,.6f,.8f,1.05f,0};P.st[HOLZ]={3,4,.0f,.7f,.6f,1.1f,.2f};P.st[ROT]={2,1,.0f,.25f,.75f,1.1f,1.3f};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==HAUT&&p.z>1){for(int s=-1;s<=1;s+=2){ueber(q,5,7,.35f,.8f,.75f*ei(p.x,p.y,s*2.0f,11.6f,1.25f,1.8f,.3f));ueber(q,1,1,0,1.02f,ei(p.x,p.y,s*1.95f,11.6f,.62f,1.35f));ueber(q,6,1,.4f,1,.5f*ss(1,.5f,fabsf(p.y-11.6f))*ei(p.x,p.y,s*1.95f,10.9f,.5f,.5f));}}
    if(q.m==EX1){float x=p.x,y=p.y-4.3f,r=hypotf(x,y);ueber(q,7,6,.35f,.95f,.75f*ss(1.1f,2.1f,r));ueber(q,1,1,0,1.05f,.9f*ei(x,y,0,.2f,.75f,.8f,.7f));float a=atan2f(y,fabsf(x));ueber(q,2,1,.2f,1.05f,.8f*ss(.28f,.1f,fabsf(r-1.15f-.25f*sinf(a*2)))*ss(.2f,.9f,sinf(a*3+1.3f)));}
    if(q.m==HUT){float a=atan2f(p.x,p.z)*1.6f+p.y*.25f,b=p.y*.55f;float x=(a-floorf(a)-.5f)*2.2f,y=(b-floorf(b)-.5f)*1.8f;float st=fabsf(x)+fabsf(y);if(p.y>15.5f&&p.y<20)ueber(q,1,2,.2f,1.0f,.0f*st);}
    if(q.m==KLEID&&p.y<2.6f)ueber(q,6,1,.1f,mixf(.7f,1.05f,k),.9f*ss(.18f,.07f,fabsf(p.y-1.35f-.3f*cosf(fabsf(p.x)*2.6f))));};
  auto f=[](int hoch){return [=](V o){Tr t{1e9f,0};V s=sp(o);
    float ge=smin(ell(o-V{0,12.0f,.2f},{5.0f,4.4f,4.7f}),ell(o-V{0,10.2f,.6f},{4.6f,2.6f,4.2f}),1.f);u(t,ge,HAUT);
    // Zipfelmuetze, Spitze nach links gebogen
    float m=ell(o-V{0,13.6f,0},{5.35f,3.4f,5.2f});m=std::max(m,-(o.y-13.0f+(o.z>0?-.55f*fabsf(o.x)*.35f:0)));m=smin(m,kegel(o,{0,14.6f,-.2f},{-.4f,18.6f,-.6f},4.3f,2.5f),1.0f);m=smin(m,kegel(o,{-.4f,18.6f,-.6f},{-2.2f,21.6f,-.4f},2.4f,1.35f),.8f);m=smin(m,kegel(o,{-2.2f,21.6f,-.4f},{-5.2f,20.6f,.2f},1.3f,.55f),.6f);m+=.09f*sinf(o.y*2.1f+o.x*1.2f)*ss(15,17,o.y);u(t,m,HUT);
    float r=sqrtf(o.x*o.x+o.z*o.z*1.04f);u(t,hypotf(r-5.2f,(o.y-13.3f)*.7f)-.5f,SAUM);u(t,ell(o-V{0,14.1f,5.6f},{.95f,1.05f,.6f}),ROT);
    // Umhang
    float ro=rock(o,.4f,8.0f,6.2f,3.4f,8,.25f,1.57f,1.25f);ro=smin(ro,ell(o-V{0,7.4f,0},{5.0f,2.3f,3.5f}),.9f);u(t,ro,KLEID);if(o.z>0)u(t,std::max(ro-.24f,fabsf(fabsf(o.x)-.9f-.16f*(8-o.y))-.36f),SAUM);
    float kr=hypotf(hypotf(o.x,o.z)-3.6f,(o.y-8.6f)+o.z*.12f)-.75f;u(t,kr+.08f*sinf(atan2f(s.x,o.z)*12),SAUM);
    for(int g=-1;g<=1;g+=2){V a{g*4.2f,7.7f,0},e,b;if(hoch){e={g*6.3f,6.9f,1.6f};b={g*6.0f,10.6f,2.8f};}else{e={g*6.0f,5.2f,1.8f};b={g*3.9f,4.3f,4.9f};}
      u(t,smin(kegel(o,a,e,1.45f,1.55f),kegel(o,e,b,1.45f,1.6f),.5f)+.06f*sinf(o.y*3),KLEID);V d=norm(b-e);u(t,std::max(kegel(o,e,b+d*.2f,1.6f,1.75f),fabsf(dot(o-b,d)-.75f)-.32f),SAUM);V h=b+d*1.7f;float hd=ell(o-h,{1.15f,1.1f,1.05f});for(int i=-1;i<=1;i++){V q=hoch?V{i*.62f,1.7f-.25f*i*i,.4f}:V{-g*(1.15f-.2f*i*i),i*.62f+.35f,.9f};hd=smin(hd,kegel(o,h+q*.4f,h+q,.42f,.33f),.22f);}u(t,hd,HAND);}
    // Kristallkugel auf Holzfuss
    u(t,len(o-V{0,4.3f,5.7f})-2.05f,EX1);float w=hypotf(o.x,o.z-5.7f);u(t,std::max(w-1.55f-.35f*fabsf(o.y-1.7f),fabsf(o.y-1.7f)-.80f)*.8f-.12f,HOLZ);
    return t;};};
  leibbild(P,"wahr1",f(0),0,0,-9.3f,.94f,16,24);leibbild(P,"wahr2",f(1),0,0,-9.3f,.94f,16,24);los(P,O);}
 {Person P; // weisses Maulwesen (075.4.0): Wuschelkugel mit grossem Maul
  P.st[HAAR]={6,1,.0f,.95f,.72f,1.03f,0};P.st[ROT]={2,1,.0f,.18f,.65f,1.1f,.8f};P.st[WEISS]={6,1,.5f,1,.8f,1.04f,.4f};P.st[EX1]={7,6,.0f,.8f,.6f,1.05f,.3f};P.st[HAND]={6,1,.2f,1,.75f,1.03f,0};
  leibbild(P,"maul",[](V o){Tr t{1e9f,0};V s=sp(o);
    float a=ell(o-V{0,8.2f,0},{5.6f,5.3f,5.2f});a=smin(a,ell(o-V{0,4.4f,.2f},{4.9f,3.4f,4.4f}),1.6f);
    a+=.13f*sinf(atan2f(s.x,o.y-7.5f)*11+o.z*.8f)*ss(1.5f,-2.5f,o.z)+.07f*sinf(s.x*3.3f+o.y*2.6f);for(int i=0;i<3;i++)a=smin(a,kegel(o,{(i-1)*1.2f,12.6f,.4f},{(i-1)*2.6f,14.4f-(i!=1)*.6f,.8f},1.0f,.12f),.5f);
    for(int i=0;i<4;i++){float y=8.8f-i*1.9f;a=smin(a,kegel(s,{4.6f,y,-.4f},{6.7f,y-1.0f,-.2f},1.2f,.12f),.4f);}
    float mu=ell(o-V{0,4.6f,4.4f},{2.75f,2.35f,2.6f});a=smin(a,ell(o-V{0,4.8f,3.4f},{3.7f,3.2f,2.2f}),.9f);u(t,std::max(a,-mu),HAAR);if(mu<.12f&&-mu>a-.02f)t.m=DUNKEL;
    u(t,ell(o-V{0,3.55f,4.3f},{2.0f,1.35f,1.9f})+.10f*ss(.35f,.0f,s.x),ROT);
    for(float x:{.75f,2.0f})u(t,kegel(s,{x,6.55f,5.35f-x*.25f},{x*.97f,5.45f-(x>1)*.3f,5.65f-x*.25f},.55f,.10f),WEISS);u(t,kegel(s,{1.75f,2.75f,5.1f},{1.7f,3.9f,5.4f},.5f,.10f),WEISS);
    // Aermchen mit Krallen und Fuesse
    for(int g=-1;g<=1;g+=2){V h{g*5.5f,3.8f,3.0f};u(t,smin(kegel(o,{g*4.2f,4.8f,1},h,1.1f,1.0f),ell(o-h,{1.25f,1.1f,1.1f}),.4f),HAND);for(int i=-1;i<=1;i++)u(t,kegel(o,h+V{i*.7f,-.5f,.5f},h+V{i*.95f,-1.7f,1.1f},.4f,.1f),EX1);V f=o-V{g*2.3f,0,2.6f};float fu=std::max(ell(f-V{0,.9f,0},{1.6f,1.15f,2.0f}),-f.y);u(t,fu,HAND);for(int i=-1;i<=1;i++)u(t,kegel(f,{i*.85f,.6f,1.4f},{i*1.0f,.25f,2.5f},.42f,.12f),EX1);}
    return t;},0,0,-6.2f,.94f);
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HAAR&&p.z>1&&p.y>6)for(int s=-1;s<=1;s+=2){float X=(p.x-s*2.0f)*s,Y=p.y-9.4f;ueber(q,7,6,.6f,.95f,.35f*ei(X,Y,0,0,1.25f,1.45f,.35f));ueber(q,5,5,0,1,ei(X,Y,0,0,.82f,1.1f));ueber(q,1,1,0,1.05f,ei(p.x,Y,s*2.0f-.28f,.4f,.3f,.34f));}};
  los(P,O);}
 {Person P; // grosse Hand aus dem Boden (075.4.2): weisse Handschuhfinger, Haut, dunkle Stulpe mit Knopf
  P.st[WEISS]={4,1,.12f,1,.78f,1.03f,0};P.st[HAND]={3,4,.55f,1,.85f,1.1f,0};P.st[EX1]={5,7,.08f,.35f,.85f,1.05f,.3f};P.st[GOLD]={3,4,.3f,1,.75f,1.2f,1};
  leibbild(P,"hand",[](V o){Tr t{1e9f,0};float pa=ell(o-V{0,5.6f,.2f},{4.0f,3.2f,2.2f});pa=smin(pa,ell(o-V{-2.3f,4.7f,1.1f},{1.9f,2.1f,1.5f}),.7f);pa=smin(pa,kegel(o,{0,1.0f,0},{0,4.4f,0},2.0f,2.5f),.8f);u(t,pa,HAND);
    struct F{V a,b,c;float r;};static const F L[]={{{-3.0f,6.0f,.8f},{-5.4f,6.6f,1.5f},{-6.5f,8.0f,1.9f},1.12f},{{-2.5f,7.6f,.2f},{-3.6f,10.8f,.6f},{-4.0f,13.1f,1.3f},1.08f},{{-.2f,8.2f,.2f},{.0f,12.2f,.5f},{.1f,14.7f,1.2f},1.14f},{{2.2f,7.6f,.2f},{3.4f,11.1f,.6f},{4.0f,13.3f,1.3f},1.08f},{{3.6f,5.8f,.4f},{5.4f,7.6f,1.0f},{6.5f,8.9f,1.6f},.98f}};
    float w=1e9f;for(auto&f:L){u(t,smin(kegel(o,f.a,f.b,f.r*1.02f,f.r),pa,.5f),HAND);V d=norm(f.b-f.a);V m=f.a+(f.b-f.a)*.42f;w=std::min(w,smin(kegel(o,m,f.b,f.r*1.16f,f.r*1.12f),kegel(o,f.b,f.c,f.r*1.12f,f.r*.88f),.35f));}u(t,w,WEISS);
    float r=sqrtf(o.x*o.x+o.z*o.z*1.2f);u(t,std::max(r-2.8f-.32f*(2.6f-o.y)*.8f,fabsf(o.y-1.5f)-1.35f)*.85f-.15f,EX1);u(t,hypotf(r-2.85f,(o.y-2.9f))-.42f,WEISS);u(t,ell(o-V{0,1.45f,3.5f},{.8f,.8f,.5f}),GOLD);return t;},0,0,-6.0f,.92f);
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HAND&&p.z>1){float a=std::max(lin(p.x,p.y,-2.9f,6.9f,1.2f,6.2f,.26f),std::max(lin(p.x,p.y,-.8f,7.4f,2.9f,6.9f,.24f),lin(p.x,p.y,-1.6f,6.0f,-.4f,3.4f,.26f)));ueber(q,3,3,0,.8f,.8f*a);}if(q.m==WEISS&&p.y>4)ueber(q,3,4,.5f,.95f,.0f);};
  los(P,O);}
 {Person P; // Hornwesen (075.14.0 Ohren hoch, 14.2 Ohren seitlich)
  P.st[HAUT]={3,4,.0f,.62f,.62f,1.05f,0};P.st[WEISS]={6,1,.55f,1,.75f,1.03f,.4f};P.st[EX2]={2,1,.0f,.4f,.7f,1.1f,.6f};P.st[EX1]={3,4,.6f,1,.85f,1.1f,0};P.st[HAND]={3,4,.4f,1,.8f,1.1f,0};P.st[KLEID]={7,6,.0f,.85f,.6f,1.06f,0};P.st[HAAR]={1,4,.35f,0,.8f,1.02f,0};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){
    if(q.m==HAUT&&p.y>6&&p.z>1)for(int s=-1;s<=1;s+=2){float X=(p.x-s*2.15f)*s,Y=p.y-9.3f,ob=.35f+.5f*X;float a=ei(X,Y,0,0,1.5f,1.15f)*ss(.06f,-.12f,Y-ob);ueber(q,1,2,.0f,1.0f,a);ueber(q,5,5,0,1,ei(X,Y,-.45f,-.15f,.42f,.6f)*a);ueber(q,5,5,0,1,ss(.36f,.17f,fabsf(Y-ob-.14f))*ss(1.85f,1.5f,fabsf(X)));}
    if(q.m==HAUT)ueber(q,3,5,.25f,.7f,.4f*ss(.4f,.9f,sinf(p.x*5.5f+2*sinf(p.y*2))*sinf(p.y*3.6f+p.z*2)));
    if(q.m==EX1&&p.z>2){ueber(q,5,3,.15f,.8f,std::max(ei(p.x,p.y,-.55f,7.4f,.3f,.24f),ei(p.x,p.y,.55f,7.4f,.3f,.24f)));ueber(q,5,3,.1f,.8f,ss(.2f,.09f,fabsf(p.y-6.35f-.12f*p.x*p.x))*ss(1.5f,1.2f,fabsf(p.x)));}
    if(q.m==EX2)ueber(q,3,5,.1f,.85f,.5f*ss(.45f,.9f,sinf(p.y*5.5f)));};
  auto f=[](int hoch){return [=](V o){Tr t{1e9f,0};V s=sp(o);
    float k=ell(o-V{0,9.0f,.2f},{3.9f,3.5f,3.7f});k=smin(k,ell(s-V{2.0f,10.1f,2.4f},{1.7f,.8f,1.4f}),.7f);u(t,k,HAUT);u(t,smin(ell(o-V{0,7.2f,3.6f},{1.75f,1.5f,1.7f}),kegel(o,{0,8,3.2f},{0,10.0f,3.2f},.8f,.5f),.6f),EX1);
    for(float x:{.95f})u(t,kegel(s,{x,6.15f,4.9f},{x+.1f,7.15f,5.25f},.4f,.1f),WEISS);
    // Hoerner mit gelben Spitzen
    V a{1.5f,12.0f,.6f},b{2.6f,13.6f,.7f},e{4.3f,14.9f,.9f};float h=smin(kegel(s,a,b,.95f,.72f),kegel(s,b,e,.72f,.38f),.3f);h+=.06f*sinf(s.y*6);u(t,h,WEISS);u(t,std::max(h-.1f,14.25f-s.y+.35f*(3.6f-s.x)),EX2);
    // Ohren
    if(hoch){V q0{3.5f,10.4f,-.4f},q1{5.5f,12.0f,-.2f},q2{5.9f,14.6f,.1f};V q=s;q.z=(q.z)*1.5f;float r=smin(kegel(q,q0,q1,.8f,1.25f),kegel(q,q1,q2,1.25f,.25f),.4f)*.7f;u(t,r,HAAR);}
    else{V q=s;q.z*=1.5f;float r=smin(kegel(q,{3.5f,10.3f,-.4f},{5.8f,10.8f,-.2f},.8f,1.2f),kegel(q,{5.8f,10.8f,-.2f},{7.7f,9.9f,.1f},1.2f,.2f),.4f)*.7f;u(t,r,HAAR);}
    // gedrungener Leib, gelbes Brustfell, verschraenkte Arme
    float l=smin(ell(o-V{0,3.8f,-.2f},{4.2f,3.5f,3.4f}),ell(o-V{0,6.0f,-.4f},{4.6f,1.8f,2.9f}),1.f);u(t,l,HAUT);if(o.z>0){float w=std::max(l-.38f+.09f*sinf(s.x*5+o.y*3),s.x-(.6f+.55f*(o.y-1.0f)));w=std::max(w,1.1f-o.y);u(t,w*.8f,EX2);}
    for(int g=-1;g<=1;g+=2){V sc{g*4.4f,6.2f,.2f},el{g*6.5f,4.3f,1.4f},ha{g*3.6f,3.5f,4.3f};u(t,smin(kegel(o,sc,el,1.5f,1.25f),kegel(o,el,ha,1.25f,1.05f),.4f),HAUT);u(t,ell(o-ha-V{-g*.6f,0,.4f},{1.15f,1.1f,1.0f}),HAND);for(int i=-1;i<=1;i++)u(t,kegel(o,ha+V{-g*.9f,i*.55f,1.0f},ha+V{-g*1.9f,i*.75f-.2f,1.3f},.35f,.1f),WEISS);
      V f=ry(o-V{g*3.0f,0,2.2f},-g*.45f);float b=smin(kegel(f,{0,2.3f,-.7f},{0,1,-.2f},1.4f,1.3f),ell(f-V{0,.95f,.9f},{1.55f,1.15f,2.1f}),.5f);u(t,std::max(b,-f.y),KLEID);u(t,std::max(b-.18f,fabsf(f.y-2.35f)-.38f),EX2);u(t,kegel(f,{0,.9f,2.6f},{0,2.0f,3.5f},.6f,.15f),KLEID);}
    return t;};};
  leibbild(P,"horn1",f(1),0,0,-6.3f,.96f);leibbild(P,"horn2",f(0),0,0,-6.3f,.96f);los(P,O);}
 {Person P; // Huhn (080.10.2 stehend, 12.2 flatternd), Blick links
  P.st[WEISS]={6,1,.0f,.98f,.74f,1.03f,0};P.st[HAAR]={7,6,.35f,1,.75f,1.04f,0};P.st[ROT]={2,1,.0f,.12f,.6f,1.08f,.4f};P.st[GOLD]={3,4,.3f,1,.8f,1.12f,.5f};P.st[HOLZ]={3,4,.3f,1,.75f,1.08f,0};
  auto f=[](int fl){return [=](V o){Tr t{1e9f,0};V s=sp(o);V b=rx(o-V{0,5.0f,-.6f},fl?-.10f:-.22f);V bs=b;bs.x=s.x;
    float k=ell(b,{3.9f,3.7f,4.7f});V kh=o-V{0,fl?9.6f:10.3f,fl?4.7f:3.7f};k=smin(k,kegel(o,{0,6.2f,2.2f},{0,fl?9.2f:9.9f,fl?4.3f:3.4f},3.0f,2.0f),1.2f);k=smin(k,ell(kh,{2.35f,2.35f,2.45f}),.6f);k+=.09f*sinf(atan2f(o.x,o.y-6)*9+o.z*2.2f)*ss(9.2f,7.6f,o.y);u(t,k,WEISS);
    // Schwanzfedern
    for(int i=-1;i<=1;i++){float y=i*.0f;u(t,smin(kegel(o,{i*.8f,6.4f,-3.8f},{i*1.8f,9.6f-fabsf((float)i)*.9f,-6.2f},1.35f,1.15f),kegel(o,{i*1.8f,9.6f-fabsf((float)i)*.9f,-6.2f},{i*2.4f,10.6f-fabsf((float)i)*1.4f,-7.0f},1.15f,.3f),.3f),i?HAAR:WEISS);}
    // Fluegel: drei Federlagen
    for(int i=0;i<4;i++){V a,e;if(fl){a=V{3.2f,6.8f-i*.5f,1.2f-i*.9f};e=V{6.6f-i*.3f,8.6f-i*1.5f,-1.8f-i*1.2f};}else{a=V{3.5f,6.4f-i*.55f,1.4f-i*.5f};e=V{4.1f,4.9f-i*.75f,-2.6f-i*.35f+i*i*.25f};}V q=s;float r=smin(kegel(q,a,(a+e)*.5f,1.0f,1.15f),kegel(q,(a+e)*.5f,e,1.15f,.35f),.3f);u(t,r,i&1?HAAR:WEISS);}
    // Kamm, Schnabel, Kehllappen
    for(int i=0;i<3;i++)u(t,kegel(kh,{0,1.7f,1.2f-i*1.2f},{0,3.3f-.35f*i,1.0f-i*1.45f},.8f,.62f),ROT);u(t,smin(kegel(kh,{0,-.1f,2.0f},{0,-.35f,4.1f},.95f,.15f),ell(kh-V{0,-.6f,2.4f},{.6f,.4f,.8f}),.2f),GOLD);u(t,ell(s-(V{0,fl?9.6f:10.3f,fl?4.7f:3.7f})-V{.55f,-2.0f,2.1f},{.6f,1.15f,.6f}),ROT);
    // Beine
    for(int g=-1;g<=1;g+=2){V fu{g*1.5f,0,fl?g*2.4f-.4f:g*.6f+.4f};if(fl&&g<0)fu.y=.5f;u(t,kegel(o,{g*1.4f,2.4f,-.4f},fu+V{0,.5f,0},.62f,.42f),HOLZ);for(int i=-1;i<=1;i++)u(t,kegel(o,fu+V{0,.4f,0},fu+V{i*1.05f,.3f,1.8f-.3f*i*i},.42f,.22f),HOLZ);u(t,kegel(o,fu+V{0,.4f,0},fu+V{0,.3f,-1.1f},.4f,.2f),HOLZ);}
    return t;};};
  auto A=[](int fl){return [fl](Probe&q,V p,V n,int g,float k,float sp){if(q.m==WEISS){V h=p-V{0,fl?9.6f:10.3f,fl?4.7f:3.7f};float w=h.z-.7f,y=h.y-.45f;if(fabsf(p.x)>1.2f&&h.y>-1.5f){ueber(q,5,5,0,1,ei(w,y,0,0,.62f,.78f));ueber(q,1,1,0,1.05f,ei(w,y,.2f,.28f,.24f,.26f));}
      if(p.y<9)ueber(q,6,7,.15f,mixf(.75f,1.0f,k),.45f*ss(.62f,.9f,sinf(p.z*3.4f+(fmodf(floorf(p.y*1.1f)+20,2.f))*3.14f)*sinf(p.y*3.45f)));}};};
  P.extra=A(0);leibbild(P,"huhn1",f(0),-1.25f,.4f,-6.2f,.95f);los(P,O);P.teile.clear();P.extra=A(1);leibbild(P,"huhn2",f(1),-1.25f,.6f,-6.0f,.86f);los(P,O);}
}
