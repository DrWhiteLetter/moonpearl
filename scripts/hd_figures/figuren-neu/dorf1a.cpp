// Dorfpersonen, Koepfe
#include "dorf1.h"
static const float Q=-1.05f,H=3.14159f;
int main(int c,char**v){const char*O=v[1];
 {Person P; // Mann mit Stirnband (079.0.0, 079.2.0)
  P.g.iris=7;P.g.bf=7;P.g.bm=.45f;P.g.bn=-.12f;P.g.bd=.34f;P.g.mk=.05f;P.g.wange=.25f;P.st[BAND]={6,1,.55f,1,.75f,1.02f,0};P.st[HAAR]={7,6,0,.55f,.5f,1.05f,.35f};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{1,1.05f,.2f,{.5f,.42f,.6f}}),HAUT);
    float h=kappe(p,{5.45f,5.5f,5.3f},1.2f,-3.6f,1.6f);
    static const Straehne S[]={{{-.6f,4.2f,3.0f},{-2.4f,3.2f,4.8f},{-4.4f,.9f,4.0f},1.15f},{{-.2f,4.4f,3.2f},{-.9f,3.0f,5.3f},{-2.3f,1.2f,5.2f},1.0f},{{.3f,4.4f,3.2f},{1.6f,3.3f,5.1f},{.3f,1.0f,5.5f},1.0f},{{.8f,4.3f,3.0f},{3.0f,3.2f,4.6f},{4.3f,.7f,4.1f},1.2f},{{1.0f,4.4f,2.4f},{3.9f,3.0f,3.4f},{5.2f,-.6f,2.6f},1.2f},{{-1.0f,4.4f,2.4f},{-3.9f,3.0f,3.4f},{-5.2f,-.8f,2.6f},1.2f}};
    for(auto&a:S)h=smin(h,str(p,a),.12f);
    static const Straehne N[]={{{0,2,-4.4f},{0,-2.5f,-5.7f},{0,-5.0f,-5.2f},1.7f},{{2.4f,2,-3.8f},{3.2f,-2.5f,-4.7f},{3.3f,-4.8f,-4.4f},1.6f},{{4.4f,2,-1.6f},{5.3f,-1.5f,-2.4f},{5.1f,-4.2f,-2.2f},1.4f}};
    for(auto&a:N)h=smin(h,str(s,a),.25f);h=smin(h,wulst(s,2.3f,2.9f,-.4f,{3.3f,2.9f,4.3f}),.7f);for(auto&z:{std::pair<V,V>{{3.4f,3.4f,0},{6.5f,4.6f,-1.4f}},{{-3.4f,3.4f,0},{-6.2f,4.9f,-1.0f}},{{1.4f,4.6f,.4f},{3.2f,7.0f,.4f}},{{-1.2f,4.6f,.6f},{-2.8f,6.9f,1.0f}},{{0,4,-3},{.6f,5.6f,-6.2f}}})h=smin(h,spitze(p,z.first,z.second,1.7f),.5f);u(t,h,HAAR);
    float b=std::max(std::min(h,schaedel(p,{}))-.28f,fabsf(p.y-1.05f-.05f*p.z)-.60f)*.8f;if(p.z<3.0f)u(t,b,BAND);
    V k=p-V{0,.6f,-6.0f};u(t,smin(ell(k,{.8f,.7f,.6f}),std::min(kegel(k,{0,0,0},{1.6f,-2.4f,-.8f},.5f,.7f),kegel(k,{0,0,0},{-1.2f,-2.8f,-.6f},.5f,.7f)),.3f),BAND);
    return t;};
  kopfbild(P,"stirn_v",f,0);kopfbild(P,"stirn_s",f,-Q,-.2f);los(P,O);}
 {Person P; // Laeufer (079.4.0, 079.8.0)
  P.st[HAAR]=SCHWARZHAAR;P.g.iris=3;P.g.bf=5;P.g.bm=0;P.g.bd=.36f;P.g.bn=.10f;P.g.by=1.95f;P.g.ah=1.4f;P.g.mart=1;P.g.my=-4.35f;P.g.mw=1.25f;P.g.mk=.10f;P.g.wange=.35f;P.g.ax=1.8f;P.g.aw=1.0f;P.st[BAND]={2,1,0,.2f,.65f,1.05f,0};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.86f,.88f,.7f,{.5f,.5f,.75f}}),HAUT);
    float h=kappe(p,{4.6f,5.3f,5.1f},.9f,-2.4f,1.8f);
    static const Straehne S[]={{{0,3.0f,3.6f},{.5f,4.4f,4.6f},{-1.3f,2.3f,5.6f},1.1f},{{-1,3,3.4f},{-2.0f,4.0f,4.2f},{-3.2f,1.5f,4.6f},1.2f},{{1,3,3.4f},{2.3f,4.0f,4.2f},{2.6f,1.7f,5.0f},1.2f},{{2,3,2},{3.6f,3.0f,2.8f},{4.2f,-.8f,2.9f},1.1f},{{-2,3,2},{-3.6f,3.0f,2.8f},{-4.2f,-.8f,2.9f},1.1f}};
    for(auto&a:S)h=smin(h,str(p,a),.14f);h=smin(h,wulst(s,1.9f,3.0f,-.4f,{3.0f,2.9f,4.2f}),.6f);
    static const V Z[][2]={{{0,4.4f,1.0f},{-1.6f,7.6f,1.6f}},{{1.6f,4.4f,.4f},{2.2f,7.7f,.2f}},{{3.0f,3.4f,-.4f},{5.6f,5.9f,-1.0f}},{{-3.0f,3.4f,-.2f},{-5.5f,5.6f,-.6f}},{{3.6f,1.6f,-1.6f},{6.4f,2.6f,-3.0f}},{{-3.6f,1.6f,-1.6f},{-6.4f,2.6f,-3.0f}},{{0,3.6f,-2.6f},{.4f,6.4f,-5.6f}},{{0,1.6f,-3.8f},{0,2.8f,-7.6f}},{{1.6f,-.6f,-3.8f},{2.2f,-1.6f,-7.0f}},{{-1.6f,-.6f,-3.8f},{-2.2f,-1.4f,-7.0f}},{{0,-1.6f,-3.8f},{0,-4.2f,-6.2f}}};for(auto&z:Z)h=smin(h,spitze(p,z[0],z[1],1.7f),.35f);u(t,h,HAAR);return t;};
  kopfbild(P,"lauf_v",f,0,0,-.75f,.96f);kopfbild(P,"lauf_s",f,Q,.4f,-.75f,.96f);los(P,O);}
 {Person P; // aelterer Mann mit gelbem Tuch und Brille (079.12.0, 079.14.0)
  P.g.rot=3;P.st[HUT]={2,1,.0f,.32f,.55f,1.10f,.4f};P.st[BAND]={2,5,.45f,.15f,.8f,1.0f,0};P.g.falten=.75f;P.g.ah=1.12f;P.g.aw=1.1f;P.g.iris=3;P.g.bf=1;P.g.bm=0;P.g.by=2.15f;P.g.bd=.42f;P.g.bx=1.4f;P.g.mk=-.10f;P.g.mw=1.0f;P.g.my=-4.95f;P.g.wange=.2f;P.g.lid=.45f;P.st[HAUT]={3,4,.38f,.92f,.88f,1.08f,.25f};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.98f,1.0f,.2f,{.95f,.8f,1.15f},-3.0f,.9f}),HAUT);
    // Tuch: in der Mitte gerafft, seitlich herabhaengend, hinten geknotet
    float a=ell(p-V{0,.1f,-.6f},{5.6f,5.75f,5.6f});float vorn=p.z-1.1f-std::max(0.f,p.y-1.9f+.22f*s.x)*2.6f;a=std::max(std::max(a,vorn),-4.4f+.5f*(p.z<-2)-p.y);
    float ro=1e9f;static const Straehne R[]={{{.5f,5.0f,2.6f},{3.4f,3.4f,4.1f},{5.2f,-.2f,2.7f},1.05f},{{.6f,5.6f,1.0f},{4.0f,4.3f,1.6f},{5.7f,-1.4f,1.0f},1.35f},{{5.1f,1.6f,1.6f},{5.9f,-1.8f,1.5f},{5.5f,-4.6f,1.8f},1.0f}};for(auto&r:R)ro=smin(ro,str(s,r),.15f);
    a=smin(a,ro,.2f);a+=.09f*sinf(s.x*2.2f+p.y*1.7f+p.z*1.1f);u(t,a,HUT);
    u(t,smin(ell(p-V{0,.2f,-6.0f},{1.7f,1.5f,1.2f}),smin(kegel(p,{.4f,-.4f,-6.0f},{1.8f,-4.4f,-6.0f},.8f,1.2f),kegel(p,{-.4f,-.4f,-6.0f},{-1.5f,-4.0f,-6.1f},.8f,1.1f),.2f),.4f),HUT);
    // Brille
    V b=s-V{2.05f,-1.75f,5.15f};b=ry(b,-.30f);float r=hypotf(b.x,b.y);u(t,hypotf(r-1.5f,b.z)-.17f,DUNKEL);u(t,kegel(s,{0,-1.45f,5.75f},{.7f,-1.55f,5.65f},.18f,.18f),DUNKEL);u(t,kegel(s,{3.4f,-1.6f,4.6f},{4.8f,-1.2f,1.5f},.2f,.2f),DUNKEL);
    return t;};
  kopfbild(P,"tuch_v",f,0,0,-.5f,.9f);kopfbild(P,"tuch_s",f,Q,-.3f,-.5f,.9f);los(P,O);}
 {Person P; // Betrunkener (079.2.2)
  P.st[HAAR]=P.st[BART]={6,1,.35f,1,.76f,1.02f,0};P.st[HAUT]={3,4,.45f,.95f,.9f,1.08f,0};P.g.lid=1.15f;P.g.ah=1.2f;P.g.ay=-1.3f;P.g.iris=3;P.g.bf=1;P.g.bm=0;P.g.by=1.75f;P.g.bd=.45f;P.g.bn=-.22f;P.g.bx=1.4f;P.g.wange=1.6f;P.g.mw=0;P.g.falten=.5f;P.st[ROT]={2,4,.05f,.3f,.8f,1.12f,1};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.95f,1.0f,0,{.3f,.3f,.3f},-3,.8f}),HAUT);u(t,ell(p-V{0,-2.55f,5.3f},{1.15f,.95f,1.0f}),ROT);
    float w=1e9f;static const Straehne S[]={{{4.4f,1.2f,1.5f},{6.0f,.4f,1.6f},{6.9f,-1.6f,2.0f},1.0f},{{4.6f,.6f,1.8f},{5.7f,-1.4f,2.0f},{6.6f,-3.6f,2.2f},1.1f},{{4.3f,0,-1.5f},{5.8f,-2.4f,-1.6f},{6.0f,-4.6f,-1.2f},1.4f}};for(auto&a:S)w=smin(w,str(s,a),.15f);u(t,w,HAAR);
    float b=1e9f;static const Straehne B[]={{{.2f,-3.7f,5.2f},{1.6f,-4.1f,5.3f},{3.7f,-3.5f,4.6f},.8f},{{0,-4.6f,4.0f},{.0f,-6.3f,4.7f},{.2f,-8.3f,4.6f},1.5f},{{1.4f,-4.6f,4.0f},{1.7f,-6.0f,4.5f},{1.5f,-7.6f,4.5f},1.3f},{{2.8f,-4.0f,3.2f},{3.4f,-5.4f,3.7f},{2.9f,-6.9f,4.0f},1.25f},{{4.1f,-2.4f,2.2f},{4.6f,-4.2f,2.8f},{4.3f,-6.0f,3.3f},1.1f}};for(auto&a:B)b=smin(b,str(s,a),.12f);u(t,b,BART);
    // Muetze, schief, mit Krempe
    V m=rz(rx(p-V{0,2.0f,-.2f},-.15f),.10f);float k=ell(m-V{0,.3f,0},{5.0f,4.0f,5.0f});k=std::max(k,-m.y)+.08f*sinf(m.x*1.8f+m.z);u(t,k,HUT);float r=hypotf(m.x,m.z);u(t,hypotf(r-5.0f,(m.y-.2f)*.75f)-.75f,BAND);u(t,ell(m-V{.3f,4.5f,0},{.9f,.7f,.9f}),BAND);
    return t;};
  P.st[HUT]={7,6,.05f,.55f,.6f,1.05f,.2f};P.st[BAND]={7,6,.0f,.25f,.5f,.95f,.2f};kopfbild(P,"trunk_v",f,0,0,.55f,.86f);los(P,O);}
 {Person P; // Frau im Gasthaus (079.4.2, 6.2, 8.2)
  P.st[HAAR]={3,4,0,.10f,.42f,.94f,.25f};P.st[BAND]={6,1,.6f,1,.8f,1,0};P.g.iris=3;P.g.wimpern=true;P.g.bf=3;P.g.bm=.4f;P.g.wange=.8f;P.g.mk=.28f;P.st[HAUT]={3,4,.8f,1,.95f,1.12f,0};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.97f,.94f,0,{.38f,.34f,.45f},-3.05f,0}),HAUT);
    float h=kappe(p,{5.5f,5.5f,5.4f},1.5f,-5.2f,1.2f);
    static const Straehne S[]={{{1.2f,4.6f,2.6f},{-.9f,3.0f,5.2f},{-3.6f,-.1f,4.7f},1.15f},{{1.2f,4.7f,2.2f},{-2.4f,3.4f,4.2f},{-5.0f,-.6f,3.4f},1.2f},{{1.3f,4.6f,2.8f},{.4f,2.6f,5.4f},{-1.2f,.2f,5.5f},.9f},{{1.4f,4.6f,2.8f},{3.0f,2.9f,4.7f},{4.4f,-.4f,4.1f},1.15f},{{1.5f,4.6f,2.8f},{2.0f,2.6f,5.2f},{2.0f,.3f,5.4f},.8f}};for(auto&a:S)h=smin(h,str(p,a),.10f);
    static const Straehne N[]={{{4.8f,1.0f,2.2f},{5.8f,-2.0f,2.6f},{4.2f,-5.0f,3.6f},1.1f},{{5.0f,.8f,.2f},{5.9f,-2.4f,.4f},{4.3f,-5.2f,1.2f},1.3f},{{4.6f,.4f,-2},{5.4f,-2.4f,-2.4f},{3.9f,-5.0f,-2.0f},1.6f},{{2.6f,0,-4},{3.1f,-2.8f,-4.9f},{2.2f,-5.0f,-4.0f},1.8f},{{.6f,0,-4.6f},{.8f,-3.0f,-5.5f},{.5f,-5.2f,-4.6f},1.8f}};for(auto&a:N)h=smin(h,str(s,a),.22f);u(t,h,HAAR);
    // Haarreif mit Schleife hinten
    V b=rx(p-V{0,0,.0f},.35f);u(t,std::max(h-.26f,std::max(fabsf(b.z-.2f)-.42f,-b.y+.6f))*.85f,BAND);
    V k=s-V{0,-2.2f,-7.1f};u(t,std::min(ell(k,{.65f,.65f,.6f}),ell(rz(k-V{1.7f,.35f,0},.35f),{1.45f,.95f,.5f})),BAND);
    return t;};
  kopfbild(P,"wirt_v",f,0,0,-.2f,.92f);kopfbild(P,"wirt_h",f,H,0,-.2f,.92f);kopfbild(P,"wirt_s",f,Q,0,-.2f,.92f);los(P,O);}
 {Person P; // Mann mit Hut (079.10.2 rechts, 12.2 hinten, 14.2 links)
  P.g.rot=3;P.st[HUT]={7,6,.0f,.72f,.62f,1.08f,.25f};P.st[BAND]={2,1,.0f,.2f,.6f,1.05f,0};P.st[HAAR]={2,1,0,.15f,.45f,1.0f,.2f};P.st[BART]={5,3,.15f,.6f,.8f,1.0f,.2f};P.g.iris=3;P.g.bf=5;P.g.bm=0;P.g.bd=.36f;P.g.bn=.06f;P.g.mw=.7f;P.g.my=-4.9f;P.g.wange=.2f;P.g.ah=1.25f;P.g.by=1.75f;
  auto mk=[](float yaw){return [yaw](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.93f,.97f,.35f,{.55f,.5f,.95f},-2.9f,.85f}),HAUT);
    float h=kappe(p,{5.0f,5.0f,5.1f},.2f,-3.9f,2.f);static const Straehne N[]={{{4.4f,1,1.2f},{4.8f,-1,1.6f},{4.5f,-2.8f,1.9f},.7f},{{4.2f,0,-2},{4.9f,-2.0f,-2.4f},{5.0f,-4.6f,-2.6f},1.2f},{{2.4f,0,-3.8f},{3.0f,-2.6f,-4.7f},{3.1f,-5.0f,-4.8f},1.3f},{{.6f,0,-4.3f},{.8f,-2.8f,-5.3f},{.7f,-5.2f,-5.4f},1.4f}};for(auto&a:N)h=smin(h,str(s,a),.2f);u(t,h,HAAR);
    u(t,smin(kegel(s,{.15f,-3.95f,4.95f},{1.5f,-4.3f,4.75f},.36f,.34f),kegel(s,{1.5f,-4.3f,4.75f},{2.7f,-3.6f,4.5f},.34f,.1f),.2f),BART);
    // Hut: drehungsgleich, damit alle Ansichten dieselben Kacheln teilen koennen
    V g=ry(p,yaw);V m=rx(g-V{0,1.75f,0},-.05f);float r=hypotf(m.x,m.z);float kr=fabsf(m.y-.045f*std::max(0.f,r-4.f)*r*.62f)-.32f;kr=std::max(kr*.8f,r-7.55f);u(t,kr-.1f,HUT);
    float ko=kegel(m,{0,.4f,0},{0,3.6f,0},4.5f,2.2f);ko=smin(ko,ell(m-V{0,4.4f,0},{1.9f,1.7f,1.9f}),1.2f);ko=std::max(ko,-m.y-.1f);ko+=.08f*sinf(atan2f(m.x,m.z)*6+m.y);u(t,ko,HUT);u(t,std::max(ko-.25f,fabsf(m.y-1.1f)-.55f),BAND);
    return t;};};
  kopfbild(P,"hut_r",mk(1.05f),1.05f,0,-.2f,.9f,0);kopfbild(P,"hut_l",mk(Q),Q,0,-.2f,.9f,0);kopfbild(P,"hut_h",mk(H),H,0,-.2f,.9f,0);los(P,O);}
 {Person P; // Frau mit Kopftuch (080.0.0, 0.2 hinten, 2.2 links)
  P.g.rot=3;P.st[HUT]={6,1,.0f,.74f,.74f,1.03f,0};P.st[HAAR]={3,4,0,.1f,.45f,.95f,.2f};P.g.iris=3;P.g.wimpern=true;P.g.falten=.28f;P.g.wange=.9f;P.g.mk=.25f;P.g.ah=1.25f;P.g.bf=3;P.g.bm=.5f;P.st[HAUT]={3,4,.55f,1,.92f,1.1f,0};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HUT){V d=norm(p-V{0,-1.0f,-.7f});float m=0;for(int i=0;i<64;i++){float y=1-(i+.5f)/32,r=sqrtf(1-y*y),w=i*2.39996f+.35f;m=std::max(m,dot(d,V{r*sinf(w),y,r*cosf(w)}));}ueber(q,7,6,.10f,mixf(.8f,1.08f,k),.9f*ss(.105f,.070f,sqrtf(std::max(0.f,2-2*m))));}};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.95f,.95f,0,{.5f,.42f,.6f},-3.05f,0}),HAUT);
    float h=1e9f;static const Straehne S[]={{{0,3.6f,3.8f},{1.6f,2.5f,4.9f},{3.9f,-.2f,4.1f},.9f},{{0,3.8f,4.0f},{.8f,2.6f,5.1f},{2.5f,.9f,5.1f},.75f},{{3.2f,2,3.4f},{4.4f,-.4f,3.4f},{3.9f,-3.2f,3.7f},.75f}};for(auto&a:S)h=smin(h,str(s,a),.1f);u(t,h,HAAR);
    // Tuch umschliesst den Kopf, Knoten im Nacken/unterm Kinn, Zipfel seitlich
    float a=ell(p-V{0,-.1f,-.7f},{5.9f,5.95f,5.7f});a=smin(a,ell(p-V{0,-3.4f,-1.0f},{5.6f,3.4f,4.9f}),1.5f);float of=std::max(ell(p-V{0,-1.4f,5.0f},{4.25f,4.75f,5.0f}),-1.f*(p.z-.4f));a=std::max(a,-of);a+=.10f*sinf(atan2f(s.x,p.z)*9+p.y*.9f)*ss(-1.f,-5.f,p.y+p.z*.3f);u(t,a,HUT);
    float ra=std::max(fabsf(of+.05f)-.42f,ell(p-V{0,-.1f,-.7f},{6.25f,6.3f,6.05f}));if(p.y>-4.6f)u(t,ra*.8f,HUT);
    u(t,ell(p-V{0,-6.3f,3.0f},{.95f,.75f,.8f}),HUT);u(t,kegel(s,{.4f,-6.3f,3.0f},{2.3f,-7.0f,3.4f},.4f,.75f),HUT);
    u(t,smin(kegel(s,{5.0f,-1.6f,-1},{6.3f,-3.2f,-1.6f},1.0f,.35f),kegel(s,{4.8f,-3.2f,-1},{5.9f,-5.4f,-1.2f},1.1f,.4f),.3f),HUT);
    return t;};
  kopfbild(P,"kopftuch_v",f,0,0,.15f,.86f);kopfbild(P,"kopftuch_h",f,H,0,.15f,.86f,.05f,0);kopfbild(P,"kopftuch_s",f,Q,0,.15f,.86f);los(P,O);}
 {Person P; // Mann mit Bart (080.4.0, 6.0 hinten, 8.0 links)
  P.g.rot=3;P.st[HAAR]=P.st[BART]=SCHWARZHAAR;P.g.iris=3;P.g.bf=5;P.g.bm=0;P.g.bd=.52f;P.g.bx=1.5f;P.g.bn=.22f;P.g.by=1.65f;P.g.ah=1.15f;P.g.mw=0;P.g.wange=0;P.g.falten=.25f;
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{1.04f,1.1f,0,{.95f,.75f,1.05f},-2.7f,1.05f}),HAUT);
    float h=kappe(p,{5.6f,5.6f,5.3f},.6f,-2.8f,1.9f);static const Straehne S[]={{{0,4.3f,3.2f},{2.0f,3.6f,4.7f},{4.5f,1.2f,3.9f},1.3f},{{0,4.4f,3.4f},{.9f,3.1f,5.1f},{2.6f,1.6f,5.0f},1.1f},{{1.0f,4.6f,2.0f},{4.4f,3.6f,2.6f},{5.6f,.0f,1.8f},1.4f}};for(auto&a:S)h=smin(h,str(s,a),.18f);h=smin(h,wulst(s,2.4f,2.9f,-.5f,{3.6f,3.1f,4.5f}),.7f);h=smin(h,ell(s-V{3.3f,.2f,-2.2f},{2.8f,3.6f,3.2f}),.7f);h+=.45f*ss(.5f,.0f,s.x)*ss(2.6f,4.0f,p.y);for(auto&z:{std::pair<V,V>{{3.6f,2.6f,1.6f},{6.4f,.9f,1.6f}},{{3.4f,4.0f,-.6f},{6.3f,3.9f,-1.0f}}})h=smin(h,spitze(s,z.first,z.second,1.5f),.4f);u(t,h,HAAR);
    float b=1e9f;static const Straehne B[]={{{4.7f,-1.2f,1.7f},{4.8f,-3.4f,2.4f},{3.9f,-5.4f,3.4f},.95f},{{3.6f,-3.6f,3.2f},{3.4f,-5.4f,3.7f},{2.7f,-7.0f,4.0f},1.2f},{{1.9f,-4.7f,4.0f},{2.0f,-6.2f,4.3f},{1.4f,-7.7f,4.4f},1.25f},{{.5f,-5.0f,4.2f},{.5f,-6.4f,4.6f},{.3f,-7.9f,4.6f},1.2f},{{.3f,-3.85f,5.1f},{1.6f,-3.95f,5.1f},{3.4f,-5.0f,4.3f},.72f}};for(auto&a:B)b=smin(b,str(s,a),.12f);u(t,b,BART);
    return t;};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==BART&&g&&p.z>3)ueber(q,3,5,.35f,.85f,ss(.3f,.16f,fabsf(p.y+5.05f))*ss(1.1f,.8f,fabsf(p.x)));};
  kopfbild(P,"bart_v",f,0,0,-.1f,.90f);kopfbild(P,"bart_h",f,H,0,-.1f,.90f);kopfbild(P,"bart_s",f,Q,0,-.1f,.90f);los(P,O);}
 {Person P; // Junge (074.0.0 rechts, 074.2.0)
  P.g.iris=7;P.g.bf=3;P.g.bm=.5f;P.g.by=2.0f;P.g.mart=1;P.g.my=-3.95f;P.g.mw=1.45f;P.g.mk=.12f;P.g.wange=.7f;P.st[HAAR]={3,4,0,.1f,.45f,.95f,.2f};P.g.ah=1.5f;P.st[HUT]={7,6,.05f,.7f,.62f,1.05f,.25f};P.st[HAUT]={3,4,.75f,1,.93f,1.12f,0};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HAUT&&g&&p.z>2)for(int s=-1;s<=1;s+=2)for(int i=0;i<3;i++)ueber(q,3,3,0,.95f,.8f*ei(p.x,p.y,s*(2.3f+i*.62f),-3.35f-(i==1)*.45f,.2f,.2f,.3f));if(q.m==HUT){float r=len(p-V{0,2.5f,5});V o=p;ueber(q,1,6,.2f,mixf(.8f,1,k),.8f*ss(.16f,.06f,fabsf(fabsf(o.y-2.35f)-.0f))*(o.y<2.6f)*0);}};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{1,1.02f,-.2f,{.42f,.36f,.45f},-3,1.05f}),HAUT);
    float h=1e9f;static const Straehne S[]={{{-.6f,1.9f,3.9f},{-1.4f,1.1f,4.75f},{-2.5f,.0f,4.8f},.65f},{{.2f,1.9f,4.0f},{.4f,1.1f,4.95f},{-.6f,.1f,5.2f},.65f},{{1.2f,1.9f,3.9f},{2.1f,1.1f,4.6f},{2.4f,.1f,4.8f},.65f}};static const Straehne N={{4.5f,1,1.6f},{5.0f,-.4f,1.9f},{4.7f,-2.0f,2.1f},.7f},N2={{3.0f,0,-4},{3.4f,-2,-4.6f},{3.2f,-4.4f,-4.2f},1.4f},N3={{.7f,0,-4.4f},{.8f,-2,-5.1f},{.8f,-4.6f,-4.7f},1.4f},N4={{4.4f,0,-2},{4.9f,-1.6f,-2.2f},{4.7f,-3.6f,-2},1.2f};for(auto*a:{&N,&N2,&N3,&N4})h=smin(h,str(s,*a),.2f);u(t,h,HAAR);
    // Kopftuch mit Knoten hinten
    V m=rx(p-V{0,1.3f,0},-.22f);float k=ell(m-V{0,-.6f,-.2f},{5.55f,5.0f,5.55f});k=std::max(k,-m.y-.1f)+.07f*sinf(m.x*1.5f+m.z*1.8f+m.y);u(t,k,HUT);float r=hypotf(m.x,m.z+.2f);u(t,hypotf(r-5.35f,(m.y-.2f)*.62f)-.42f,BAND);
    V z=p-V{0,-.4f,-5.9f};u(t,ell(z,{1.0f,.8f,.8f}),BAND);u(t,std::min(kegel(z,{0,0,0},{1.9f,-3.0f,-1.0f},.5f,.95f),kegel(z,{0,0,0},{-1.4f,-3.4f,-.8f},.5f,.9f)),HUT);
    return t;};
  P.st[BAND]={7,7,0,0,.48f,.92f,0};kopfbild(P,"junge_v",f,0,0,-.85f,.86f);kopfbild(P,"junge_s",f,-Q,.4f,-.85f,.86f);los(P,O);}
 {Person P; // kahler Alter mit Schnauzbart (074.4.0, 6.0 hinten)
  P.g.rot=3;P.st[HAAR]=P.st[BART]={6,1,.45f,1,.78f,1.02f,0};P.st[HAUT]={3,4,.5f,1,.88f,1.12f,.75f};P.g.falten=.8f;P.g.ah=.95f;P.g.aw=.95f;P.g.lid=.3f;P.g.bf=1;P.g.bm=0;P.g.bd=.5f;P.g.by=1.6f;P.g.bn=-.2f;P.g.bx=1.45f;P.g.mw=0;P.g.wange=.4f;P.g.ax=1.95f;
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=schaedel(p,{.98f,.98f,0,{.95f,.8f,1.1f},-3.0f,.9f});k=smin(k,ell(p-V{0,1.6f,-.3f},{4.7f,4.3f,4.8f}),.8f);u(t,k,HAUT);
    float h=1e9f;static const Straehne S[]={{{4.6f,1.2f,.4f},{6.0f,1.9f,.2f},{7.2f,3.2f,-.2f},1.0f},{{4.7f,.4f,0},{6.5f,.6f,-.2f},{7.6f,.2f,-.4f},1.1f},{{4.6f,-.6f,-1},{6.0f,-1.2f,-1.4f},{6.9f,-2.8f,-1.6f},1.2f},{{4.0f,-1.0f,-2.4f},{4.9f,-2.6f,-3.4f},{5.0f,-4.8f,-3.4f},1.2f},{{2.2f,-1.8f,-4.0f},{2.8f,-3.4f,-4.9f},{2.6f,-5.4f,-4.6f},1.2f},{{.5f,-2.0f,-4.4f},{.6f,-3.8f,-5.3f},{.6f,-5.8f,-4.9f},1.2f}};for(auto&a:S)h=smin(h,str(s,a),.2f);u(t,h,HAAR);
    float b=1e9f;static const Straehne B[]={{{.1f,-3.95f,5.2f},{1.9f,-4.5f,5.2f},{4.1f,-6.6f,4.2f},1.0f},{{.1f,-4.0f,5.3f},{1.5f,-5.0f,5.2f},{2.7f,-7.0f,4.8f},.9f}};for(auto&a:B)b=smin(b,str(s,a),.1f);u(t,b,BART);
    return t;};
  kopfbild(P,"alter_v",f,0,0,.1f,.88f);kopfbild(P,"alter_h",f,H,0,.1f,.88f);los(P,O);}
 {Person P; // alte Frau mit weissem Haar (074.14.0): Besenfrau und Sahasrahlas Frau
  P.g.rot=3;P.st[HAAR]={6,1,.40f,1,.72f,1.03f,0};P.st[HAUT]={3,4,.5f,1,.9f,1.1f,0};P.g.art=1;P.g.falten=.85f;P.g.bf=1;P.g.bm=.1f;P.g.bd=.36f;P.g.by=1.7f;P.g.mk=.30f;P.g.mw=1.3f;P.g.my=-4.75f;P.g.wange=1.0f;P.st[GOLD]={2,1,.1f,.4f,.8f,1.1f,1};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.95f,1.0f,-.1f,{.75f,.6f,.8f},-3.0f,0}),HAUT);
    float h=kappe(p,{5.8f,5.6f,5.4f},1.2f,-4.8f,1.0f);
    static const Straehne S[]={{{.1f,4.4f,3.4f},{1.8f,3.2f,4.9f},{4.0f,.9f,4.3f},1.15f},{{.2f,4.8f,2.6f},{3.2f,3.8f,3.8f},{5.2f,.2f,3.3f},1.3f}};for(auto&a:S)h=smin(h,str(s,a),.15f);h=smin(h,wulst(s,2.4f,3.2f,-.2f,{3.8f,3.0f,4.5f}),.5f);
    static const float L[][4]={{5.0f,1.6f,2.2f,1.7f},{5.7f,-.7f,2.2f,1.75f},{5.7f,-3.1f,2.4f,1.7f},{5.0f,-5.2f,2.8f,1.5f},{6.0f,-2.0f,-.2f,2.0f},{5.6f,-5.0f,.2f,1.8f},{5.6f,2.6f,-.2f,1.9f},{3.9f,5.0f,1.2f,1.7f},{1.5f,5.9f,1.0f,1.6f}};for(auto&l:L){V c=s-V{l[0],l[1],l[2]};float w=atan2f(c.y,c.x),e=hypotf(c.x,c.y);h=smin(h,len(c)-l[3]+.13f*sinf(e*5.5f-w),.14f);}
    u(t,h,HAAR);u(t,ell(s-V{4.9f,-5.0f,4.2f},{.42f,.5f,.42f}),GOLD);return t;};
  kopfbild(P,"weiss_v",f,0,0,-.2f,.88f);los(P,O);}
 {Person P; // Flaschenhaendler (074.12.2)
  P.st[HUT]={6,1,.0f,.95f,.78f,1.03f,0};P.st[HAUT]={3,4,.18f,.80f,.85f,1.05f,0};P.st[BART]=SCHWARZHAAR;P.g.iris=3;P.g.bf=5;P.g.bm=0;P.g.bd=.42f;P.g.by=1.75f;P.g.bn=.1f;P.g.bx=1.4f;P.g.ah=1.25f;P.g.wange=0;P.g.mw=0;P.st[GOLD]={2,1,.0f,.3f,.7f,1.15f,1.2f};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==BART&&g&&p.z>3){float o=p.y+4.75f-.12f*p.x*p.x;ueber(q,1,1,0,.98f,ss(.42f,.28f,fabsf(o))*ss(1.5f,1.25f,fabsf(p.x)));}if(q.m==HUT){float a=p.x+p.z*.2f;ueber(q,6,7,.25f,mixf(.75f,1.0f,k),.85f*ss(-.6f,-2.6f,a)*ss(.75f,-.3f,n.y));}};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);u(t,schaedel(p,{.98f,.95f,0,{1.0f,.75f,1.1f},-2.75f,1.45f}),HAUT);
    float b=1e9f;static const Straehne B[]={{{4.4f,-1.8f,1.9f},{4.5f,-3.8f,2.6f},{3.5f,-5.8f,3.6f},.85f},{{3.0f,-4.0f,3.6f},{2.9f,-5.4f,4.0f},{2.0f,-6.8f,4.4f},1.05f},{{.9f,-5.0f,4.2f},{1.0f,-6.2f,4.6f},{.4f,-7.8f,4.8f},1.15f},{{.2f,-3.75f,5.2f},{1.6f,-3.8f,5.2f},{3.4f,-3.1f,4.4f},.55f}};for(auto&a:B)b=smin(b,str(s,a),.12f);u(t,b,BART);
    // gewickelter Turban: vier schraege Wulste
    float k=1e9f;for(int i=0;i<4;i++){V m=rz(p-V{0,1.4f+i*1.42f,-.35f},(i&1?-.20f:.20f)*(i<3));m=rx(m,-.12f);float R=5.35f-.38f*i*i*.55f-.25f*i;k=smin(k,hypotf(hypotf(m.x,m.z)-R+1.0f,m.y*.95f)-1.25f,.03f);}k=std::min(k,ell(p-V{0,3.4f,-.3f},{4.0f,3.6f,4.0f}));k=smin(k,ell(p-V{.5f,7.1f,-.6f},{1.5f,1.0f,1.5f}),.5f);u(t,k,HUT);
    u(t,ell(p-V{0,2.0f,5.0f},{.75f,.9f,.6f}),GOLD);return t;};
  kopfbild(P,"flasche_v",f,0,0,-.75f,.84f);los(P,O);}
 {Person P; // Bogenschuetzenwirt mit Trommel (075.6.0): kahl, Stirnpunkte
  P.g.rot=3;P.st[HAUT]={3,4,.0f,.80f,.86f,1.10f,.6f};P.g.ah=.85f;P.g.aw=1.3f;P.g.lid=.45f;P.g.ax=2.15f;P.g.ay=-1.55f;P.g.bf=5;P.g.bm=0;P.g.bd=.55f;P.g.by=1.15f;P.g.bx=1.7f;P.g.bn=.16f;P.g.wange=0;P.g.mk=-.10f;P.g.mw=1.5f;P.g.my=-5.0f;P.g.iris=3;P.st[GOLD]={3,4,.4f,1,.8f,1.3f,1};
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HAUT&&g&&p.z>0){float a=0;for(V c:{V{-1.5f,2.5f,0},V{1.5f,2.5f,0},V{0,3.7f,0},V{0,1.5f,0},V{-2.9f,1.1f,0},V{2.9f,1.1f,0}})a=std::max(a,ei(p.x,p.y,c.x,c.y,.52f,.52f,.2f));ueber(q,7,2,.15f,mixf(.75f,1.05f,k),a);}};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=schaedel(p,{.98f,1.0f,.5f,{1.15f,.75f,1.0f},-3.1f,1.0f});k=smin(k,ell(p-V{0,1.4f,-.2f},{5.0f,4.9f,5.0f}),1.f);k=smin(k,kegel(s,{.4f,-.55f,4.55f},{3.2f,-.35f,3.7f},.75f,.6f),.5f);u(t,k,HAUT);
    u(t,hypotf(hypotf(s.x-6.0f,p.y+3.9f)-.75f,p.z-.1f)-.24f,GOLD);return t;};
  kopfbild(P,"trommel_v",f,0,0,-.35f,.87f);los(P,O);}
 {Person P; // Holzfaeller (074.8.2, Blick nach links)
  P.g.rot=3;P.st[HUT]={7,6,.25f,1.0f,.6f,1.06f,.2f};P.st[BAND]={6,1,.65f,1,.8f,1.02f,0};P.st[HAAR]={5,5,0,0,1,1,0};P.st[HAUT]={3,4,.45f,1,.85f,1.10f,0};P.g.ah=1.75f;P.g.aw=1.25f;P.g.ax=2.1f;P.g.ay=-.6f;P.g.bf=5;P.g.bm=0;P.g.bd=.4f;P.g.by=2.35f;P.g.bn=-.1f;P.g.mw=0;P.g.iris=5;P.g.wange=.5f;
  P.extra=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==HAUT&&g&&p.z>0){float x=fabsf(p.x),y=p.y+3.55f-.115f*x*x;float w=4.0f,a=ss(.05f,-.12f,y)*ss(-3.5f*(1-x*x/(w*w))-.05f,-3.5f*(1-x*x/(w*w))+.14f,y)*ss(w,w-.25f,x);ueber(q,5,3,.30f,.75f,a);ueber(q,1,1,0,1,a*ss(-1.2f,-1.05f,y));ueber(q,5,5,0,1,a*ss(-1.1f,-.9f,y)*ss(.13f,.05f,fabsf(fmodf(x+.55f,1.1f)-.55f))*.8f);ueber(q,5,5,0,.9f,ss(.24f,.1f,fabsf(y))*ss(w+.2f,w-.1f,x));
      float b=ss(-6.1f,-7.0f,p.y);ueber(q,3,5,.35f,.85f,.55f*b*ss(.1f,.7f,sinf(p.x*9)*sinf(p.y*9+p.z*7)));}};
  auto f=[](V p){Tr t{1e9f,0};V s=p;s.x=fabsf(p.x);float k=ell(p-V{0,.2f,-.4f},{4.3f,4.8f,4.5f});k=smin(k,ell(p-V{0,-4.6f,1.0f},{3.9f,3.3f,4.0f}),1.6f);k=smin(k,kegel(p,{0,-1.9f,3.4f},{0,-2.3f,7.6f},1.35f,.95f),.7f);
    V e=ry(rz(s-V{4.1f,-1.4f,-1.2f},-.2f),.5f);float o=std::max(ell(e-V{.8f,.5f,0},{1.4f,2.1f,.7f}),-ell(e-V{1.0f,.5f,.7f},{.8f,1.4f,.55f}));k=smin(k,o,.3f);u(t,k,HAUT);
    V m=rx(p-V{0,2.6f,-.5f},.10f);float c=std::max(ell(m-V{0,-.3f,0},{4.75f,4.0f,5.0f}),-m.y);c=smin(c,ell(m-V{.2f,2.2f,-2.6f},{3.0f,2.2f,3.0f}),1.f);c+=.08f*sinf(m.z*2.0f+m.x);u(t,c,HUT);u(t,hypotf(hypotf(m.x,m.z*.96f)-4.55f,(m.y-.1f)*.7f)-.55f,BAND);
    // zwei drahtige Stirnhaare
    u(t,smin(kegel(p,{.0f,4.0f,3.4f},{0,7.2f,4.0f},.42f,.38f),kegel(p,{0,7.2f,4.0f},{0,7.6f,6.6f},.38f,.26f),.2f),HAAR);u(t,smin(kegel(p,{0,3.6f,3.8f},{0,5.2f,6.6f},.42f,.38f),kegel(p,{0,5.2f,6.6f},{0,4.6f,8.6f},.38f,.26f),.2f),HAAR);
    static const Straehne N={{3.6f,1.8f,-2.4f},{4.0f,-1.0f,-3.4f},{3.6f,-3.0f,-3.2f},1.2f};u(t,str(s,N),HAAR);return t;};
  kopfbild(P,"holz_l",f,-1.2f,1.0f,.35f,.88f,.05f,1);los(P,O);}
}
