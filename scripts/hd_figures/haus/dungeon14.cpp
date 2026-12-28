// Dungeons Kachelsatz 14 und 8, Teil 1: Mauer, Risse, Schraegen, Boeden, Gelaender, Gitter (d14_)
#include "dungeon14.h"
#include <cstdlib>
// ================= Schraege Ziegelwand mit Dreiecksband (Ziegel wie mauern.cpp) =================
static Pkt ziegel(float u,float v,int s=0){static const float G[]={0,3.5f,6.5f,9.5f,11.5f,13.5f,15.5f,17.5f,19.5f,21.5f,23.5f,25.5f};int i=0;while(i<10&&u>=G[i+1])i++;float h=G[i+1]-G[i],f=u-G[i];
  float g=fbm(v*.75f,u*1.4f,6,0,131+s)-.5f,t=.90f+.26f*g+.10f*ss(.75f,.3f,f)-.24f*ss(h-.9f,h-.15f,f);Pkt p=ramp({9,10,11},.46f*t+.02f*ss(8,2,u));
  auf(p,ton(9,.85f),.92f*ss(.36f,.12f,std::min(i?f:9.f,h-f)));if(!i)auf(p,ton(9,.85f),.95f*ss(.62f,.35f,u));
  static const float J[]={.5f,4.5f,.5f,4.5f,7.5f,.5f,4.5f,.5f,4.5f,7.5f,.5f};auf(p,ton(9,.85f),.85f*ss(.34f,.12f,fabsf(remainderf(v-J[i],i<3?16:8))));return p;}
static Pkt zrand(float x,float y){float u=x+16+y;if(u<24)return ziegel(u,x-y+72);if(u>=32){Pkt p=ramp({10,11,12},.5f+.4f*(fbm(x*.5f,y*.5f,0,0,735)-.5f));schattig(p,9,.75f*ss(32.7f,32.f,u));return p;}return band14(u-24,(x-y)*.5f+4);} // x ab Kachel 09c
// ================= Mauerriss 32x24, v ab linker Kante =================
static Pkt riss14(float u,float v,bool eng=false){Pkt p=mauer14(u,v);if(eng)v=16+(v-16)*1.3f;
  static const std::vector<Q2>A={{16.2f,6.6f},{15.0f,9.0f},{17.4f,11.4f},{15.6f,14.0f},{17.0f,16.6f},{14.8f,19.4f},{16.0f,24.f}},
   B={{17.2f,11.6f},{20.4f,9.8f},{21.8f,7.0f}},C={{15.8f,13.8f},{12.0f,12.0f},{10.4f,8.6f},{9.0f,7.4f}},D={{16.8f,16.4f},{20.6f,15.4f},{23.4f,17.6f},{23.0f,20.0f}},E={{15.0f,19.2f},{11.6f,18.0f},{9.4f,20.2f},{8.8f,23.f}},F={{20.6f,15.4f},{22.6f,12.8f}},G={{12.f,12.f},{9.4f,14.2f}};
  float j=.7f*(rau(v*1.3f,u*1.3f,0,0,741)-.5f),x=v+j,y=u+.7f*(rau(v*1.3f,u*1.3f,0,0,742)-.5f);
  auto W=[&](float yy){return std::max(std::max(.95f-zug2(x,yy,A)*1.f,.50f-zug2(x,yy,B)),std::max(std::max(.60f-zug2(x,yy,C),.55f-zug2(x,yy,D)),std::max(.60f-zug2(x,yy,E),std::max(.32f-zug2(x,yy,F),.32f-zug2(x,yy,G)))));};
  float d=W(y),o=W(y-.55f);if(eng){float z=2*ss(8.9f,8.1f,u)+2*ss(9.2f,10.2f,fabsf(v-16));d-=z;o-=z;}float h=hypotf((v-16)/10,(u-14)/9);if(u>6){auf(p,ton(10,.9f),.35f*ss(1.1f,.3f,h));auf(p,ton(12,1.05f),.75f*ss(-.25f,.05f,o)*ss(.05f,-.2f,d));auf(p,ton(9,.80f),ss(-.16f,.14f,d));}
  return p;}
// ================= Boden: gemeisselte Wirbel, Periode 16 =================
static float wirbel(float x,float y){float X=x*TAU14/16,Y=y*TAU14/16;return sinf(X+.9f*sinf(Y+.4f))+.9f*sinf(Y-.8f*sinf(X+1.1f)+.6f)+.35f*sinf(2*X-Y+2.f)+.25f*sinf(X+2*Y);}
static Pkt b_wirbel(float x,float y){
  const float e=.12f;float w=wirbel(x,y),gx=(wirbel(x+e,y)-wirbel(x-e,y))/(2*e),gy=(wirbel(x,y+e)-wirbel(x,y-e))/(2*e),g=std::max(hypotf(gx,gy),.10f);
  float ph=w*.86f,f=ph-floorf(ph+.5f),d=f/(g*.86f);   // Abstand zur Rille in Punkten
  float n=fbm(x*.5f,y*.5f,8,8,751)-.5f,k=.6f*(rau(x*3,y*3,48,48,752)-.5f)+.4f*(rau(x*1.5f,y*1.5f,24,24,753)-.5f),ny=gy/g*(d>0?1:-1);
  float st=ss(.10f,.22f,g),t=.50f+.36f*n+.14f*k;t+=st*(-.62f*ss(.80f,.15f,fabsf(d))-.46f*ny*ss(1.9f,.9f,fabsf(d))*ss(.35f,.75f,fabsf(d))*-1.f);
  t-=.18f*ss(.022f,.004f,fabsf(rau(x*.5f,y*.5f,8,8,755)-.5f))*ss(.5f,.66f,rau(x/4,y/4,4,4,756));return ramp({10,11,12},t);}
static void spalt(Pkt&p,float x,float y,const std::vector<std::vector<Q2>>&K,const std::vector<float>&b,float P){
  float jx=.8f*(rau(x*1.2f,y*1.2f,0,0,761)-.5f),jy=.8f*(rau(x*1.2f,y*1.2f,0,0,762)-.5f);auto W=[&](float yy){float m=-9;for(size_t i=0;i<K.size();i++)for(int a=-1;a<=1;a++)for(int c=-1;c<=1;c++){if(P==0&&(a||c))continue;m=std::max(m,b[i]-zug2(x+jx+a*P,yy+jy+c*P,K[i]));}return m;};
  float d=W(y),o=W(y-.6f);auf(p,ton(10,.86f),.45f*ss(-1.5f,-.1f,d));auf(p,ton(12,1.12f),.65f*ss(-.25f,.1f,o)*ss(.05f,-.2f,d));auf(p,ton(9,.85f),ss(-.18f,.12f,d));}
static Pkt b_spalt(float x,float y){Pkt p=b_wirbel(x,y);spalt(p,x,y,{{{-1.f,9.6f},{1.6f,11.2f},{3.2f,13.2f},{6.4f,14.4f},{8.6f,12.6f},{11.2f,10.0f},{12.4f,7.6f},{15.2f,5.6f},{17.f,4.2f}},{{3.2f,13.2f},{4.0f,10.4f},{3.4f,8.8f}},{{11.2f,10.f},{13.4f,11.4f}}},{.72f,.36f,.34f},0);return p;}
static Pkt b_bruch(float x,float y){Pkt p=b_wirbel(x,y);spalt(p,x,y,{{{0,8.4f},{3.4f,7.4f},{5.8f,9.4f},{9.0f,8.0f},{12.4f,9.6f},{16.f,8.4f}},{{5.8f,9.4f},{5.0f,12.6f},{7.0f,16.f}},{{7.f,0},{8.0f,2.6f},{5.6f,4.8f},{3.4f,7.4f}},{{9.f,8.f},{10.6f,4.8f},{8.0f,2.6f}},{{10.6f,4.8f},{13.8f,3.4f}},{{12.4f,9.6f},{11.6f,13.f}}},{.62f,.60f,.62f,.42f,.40f,.42f},16);return p;}
// ================= Rillenboden, fliesst nach links (1b0), Periode 8, spiegelgleich um y = 4 =================
static Pkt welle(float x,float y,int ph){float c=cosf(y*TAU14/8),v=x+ph*8/3.f-1.2f*c,r=wrp(v-3.9f,8);float n=fbm(fmodf(v+64,8)*.75f,fabsf(y-4)*.75f,6,0,771)-.5f;
  float h=.5f+.5f*cosf(r*TAU14/8);Pkt p=ramp({2,3},.04f+.92f*powf(h,1.5f)+.30f*n);auf(p,ton(2,.78f),.55f*strich(r-3.6f,.35f,.6f));auf(p,ton(3,1.16f),.55f*strich(r+.5f,.22f,.35f));
  auf(p,ton(7,1.05f+.4f*n),.92f*ss(.62f,.36f,fabsf(r+1.75f))*ss(1.4f,2.8f,y));return p;}
static Pkt bandg(float x,float y,int ph){float X=fabsf(x-8);float v=y+ph*8/3.f-1.45f*cosf(X*.7854f)+.2f;float r=remainderf(v-2.2f,8);Pkt p=ramp({7,6},.18f+.10f*(rau(X*.75f,v*.5f+64,0,4,391)-.5f)+.5f*ss(2.6f,.4f,r)*ss(.1f,.5f,r)); // wie dinge.cpp
  auf(p,ton(6,1.18f),.75f*strich(r-.62f,.16f,.16f));auf(p,ton(1,.95f),.95f*strich(r,.34f,.16f));auf(p,ton(1,.95f),.45f*ss(-1.5f,-.2f,r)*(r<0));
  float e=8-X;auf(p,ton(1,.9f),ss(1.15f,.85f,e));auf(p,ton(6,1.15f),.55f*strich(e-1.3f,.10f,.14f));return p;}
// ================= Glasboden (Rahmen c, Schlieren b) =================
static Pkt glas(float x,float y){float d=-rund2(x-8,y-8,7,7,.6f);Pkt p=ton(12,1.f);auf(p,ton(11,1.f),ss(1.0f,1.2f,d));return p;}
// ================= Gelaender aus Wirbelknochen =================
static const std::initializer_list<int> KN={10,11,12,13};
static Pkt schuerze(float y,float x,float P){ // Vorderseite y 0..8 mit Zahnkante
  float X=fabsf(wrp(x-P/2,P)),n=korn14(X,y,781),z=2.6f-1.5f*X/(P/2);Pkt p;
  if(y<z){p=ramp({10,11,12},.62f+.3f*n-.35f*ss(1.2f,.3f,z-y)-.2f*ss(1.f,0.f,y));auf(p,ton(9,.9f),.95f*ss(.36f,.08f,z-y));}
  else{p=ramp({9,10,11},.50f+.35f*n-.42f*ss(1.7f,.2f,y-z)-.15f*ss(5.f,7.f,y));auf(p,ton(11,.95f),.45f*strich(y-z-2.2f,.16f,.25f));}
  auf(p,ton(9,.92f),ss(6.95f,7.3f,y));return p;}
static Pkt gel_h(float x,float y){ // 8 x 24
  if(y>=16)return schuerze(y-16,x,8);float X=fabsf(x-4),n=korn14(X,y,783),kx=1-powf(X/4,2.4f),ky=(y-.7f)/15.3f;
  float t=.40f+.42f*kx+.26f*n+.30f*ss(.0f,.18f,ky)*ss(.62f,.2f,ky)-.42f*ss(.55f,1.f,ky)-.10f*ss(.12f,0,ky);t-=.12f*strich(y-3.2f-.5f*(X/4),.25f,.5f)+.12f*strich(y-12.4f+.6f*X/4,.25f,.5f);
  Pkt p=ramp(KN,t);auf(p,ton(10,.86f),.85f*ss(.55f,.12f,4-X));auf(p,ton(9,.92f),ss(.95f,.62f,y)+ss(15.6f,15.95f,y)*.5f);return p;}
static Pkt gel_v(float x,float y){ // 16 x 8, Glied laengs y
  float X=fabsf(x-8),Y=fabsf(y-4),n=korn14(X,y,785),ky=1-powf(Y/4,2.4f),kx=X/7.2f;float t=.46f+.36f*ky+.24f*n-.46f*ss(.55f,1.f,kx)+.10f*ss(2.5f,.5f,X)-.10f*(y-4)/4;
  t-=.12f*strich(X-4.9f+.5f*Y/4,.25f,.5f);Pkt p=ramp(KN,t);auf(p,ton(10,.86f),.85f*ss(.55f,.12f,4-Y));auf(p,ton(9,.92f),ss(7.05f,7.4f,X));return p;}
static float pfosth(float x,float y,float s){float X=fabsf(x),Y=fabsf(y),m=std::max(X,Y)/s;float h=m>1?-1:m>.80f?1.2f*ss(1.f,.9f,m)+.6f:m>.70f?1.1f:1.1f+2.1f*(1-m/.70f)*1.2f;float r=hypotf(x,y)/s;if(r<.36f)h=std::max(h,2.3f+.5f*sqrtf(std::max(0.f,1-powf((r-.25f)/.11f,2))));if(r<.17f)h=1.9f;return h;}
static Pkt pfosten_o(float x,float y,float s,int k){ // Deckplatte von oben, Mitte 0,0
  auto f=[&](float a,float b)->Hm{return{pfosth(a,b,s),1};};Li l=relief(f,x,y);float n=korn14(fabsf(x),y,787);Pkt p=ramp(KN,.06f+.92f*l.t+.22f*n);auf(p,ton(9,.9f),.5f*l.li);if(hypotf(x,y)<.17f*s)auf(p,ton(10,.8f),.8f);
  float m=std::max(fabsf(x),fabsf(y))/s;auf(p,ton(9,.9f),.55f*strich((m-.76f)*s,.12f,.18f));auf(p,ton(9,.92f),ss(.985f,1.01f,m));(void)k;return p;}
static Pkt gel_p(float x,float y){if(y<16)return pfosten_o(x-8,y-8.1f,7.35f,0);Pkt p=schuerze(y-16,x,16);auf(p,ton(9,.92f),ss(7.05f,7.4f,fabsf(x-8)));return p;}
static Pkt gel_pv(float x,float y){return y<16?pfosten_o(x-8,y-8.1f,7.35f,0):gel_v(x,y-16);}
// klein: 8 breit
static Pkt kl_h(float x,float y){float X=fabsf(wrp(x-2,4)),n=korn14(X,y,791);Pkt p;if(y<5.4f){float ky=(y-1)/4.4f,t=.42f+.44f*(1-powf(X/2,2.2f))+.2f*n+.12f*ss(.7f,.2f,ky)-.40f*ss(.6f,1.f,ky);p=ramp(KN,t);auf(p,ton(10,.86f),.75f*ss(.42f,.08f,2-X));auf(p,ton(9,.92f),ss(.95f,.65f,y));}
  else{p=ramp({9,10,11},.60f+.3f*n-.55f*ss(.8f,.1f,y-5.4f)-.2f*ss(6.2f,7.f,y));auf(p,ton(9,.92f),ss(6.95f,7.3f,y));}return p;}
static Pkt kl_v(float x,float y){float X=fabsf(x-4),Y=fabsf(wrp(y-2,4)),n=korn14(X,Y,793),t=.46f+.40f*(1-powf(Y/2,2.2f))+.2f*n-.44f*ss(1.6f,3.2f,X);Pkt p=ramp(KN,t);auf(p,ton(10,.86f),.75f*ss(.42f,.08f,2-Y));auf(p,ton(9,.92f),ss(3.0f,3.3f,X));return p;}
static Pkt kl_p(float x,float y){if(y<5.7f)return y<.4f?ton(9,.9f):pfosten_o((x-4)*1.f,(y-3.05f)*1.32f,3.4f,0);float n=korn14(fabsf(x-4),y,795);Pkt p=ramp({9,10,11},.66f+.3f*n-.5f*ss(.7f,.1f,y-5.7f)-.2f*ss(6.2f,7.f,y));auf(p,ton(9,.92f),ss(6.95f,7.3f,y)+ss(3.05f,3.4f,fabsf(x-4)));return p;}
static Pkt kl_e(float x,float y){return x<8?kl_p(x,y):kl_h(x,y);}
// ================= Zellengitter (Reihe 2: 1 dunkel .. 5 hell), 3x4 Kacheln ab 43,16 =================
static Pkt stahl(float t){return ramp({1,2,3,4,5},t);}
static void stab(Pkt&p,float x,float y,float y0,float y1){if(y<y0||y>y1)return;float X=fmodf(x+80,8)-6.5f;if(fabsf(X)>1.6f)return;auf(p,ton(1,.9f),1);float t=.92f-.5f*fabsf(X+.15f)+.04f*(rau(x*2,y*.7f,0,0,801)-.5f);auf(p,stahl(t),ss(.95f,.72f,fabsf(X)));}
static Pkt gitter(float x,float y){Pkt p=ton(1,.9f);float n=.10f*(maser(x,y,803,8)*.5f+rau(x*2,y*3,16,0,804)-.5f);auto holm=[&](float a,float b,float t0,float t1){if(y<a||y>b)return;float f=(y-a)/(b-a);p=stahl(mixf(t0,t1,f)+n+.12f*ss(.25f,.0f,f));auf(p,ton(1,.9f),.9f*std::max(ss(.22f,.02f,y-a),ss(.22f,.02f,b-y)));};
  if(y<8){holm(.35f,2.15f,1.f,.72f);holm(4.8f,7.1f,1.05f,.42f);if(x<8){float e=x;auf(p,stahl(.96f-.2f*e/3+n),ss(2.6f,2.3f,e)*ss(.05f,.2f,e)*(y<2.2f||y>4.8f));auf(p,ton(1,.9f),.7f*strich(e-2.6f,.12f,.16f)*(y<2.2f||y>4.8f));}return p;}
  if(y<16){stab(p,x,y,8,16);return p;}
  if(y<24){float yy=y-16;if(yy>4.6f)stab(p,x,y,16,24);if(yy<=4.9f){holm(16.1f,17.9f,1.05f,.80f);holm(17.8f,20.3f,.62f,.40f);float X=fmodf(x,8)-6.5f,r=hypotf(X,yy-2.9f);if(x>=16){auf(p,ton(1,.9f),.7f*ss(.95f,.7f,r));auf(p,stahl(.9f-.3f*(yy-2.9f)),ss(.7f,.45f,r));}}return p;}
  float yy=y-24;holm(24.9f,28.2f,.50f,.74f);holm(28.0f,29.5f,1.05f,.90f);holm(29.4f,31.2f,.52f,.30f);if(yy<3.4f)stab(p,x,y,24,27.4f);return p;}
static Pkt schloss(float x,float y){float X=x-8,A=fabsf(X);Pkt p=ton(1,.9f);float d=-rund2(A,y-8.2f,7.1f,7.2f,.9f),n=.10f*(rau(A*2,y*2,0,0,811)-.5f)+.12f*(fbm(A*.7f,y*.7f,0,0,812)-.5f);if(d<-.1f)return p;
  float t=y<3?.95f-.10f*(y-1):.50f+.06f*(8-y)/8;t+=.42f*ss(1.2f,.5f,d)*(y<13?1:.55f)*(A>5?1:.4f);Pkt q=stahl(t+n);auf(q,ton(1,.9f),.7f*strich(y-3.1f,.12f,.16f)*(A<6.2f));float i=-rund2(A,y-8.7f,5.3f,5.0f,.5f);auf(q,ton(1,.9f),.55f*strich(i,.12f,.16f)*(y>3.4f));
  if(A>5.4f&&(fabsf(y-5.2f)<.8f||fabsf(y-12.2f)<.8f)){float r=hypotf(A-6.1f,fabsf(y-8.7f)-3.5f);auf(q,stahl(.9f),ss(.55f,.35f,r));}
  float r=hypotf(X,y-7.0f),k=std::max(1.75f-r,std::min(.55f+.20f*(y-7.6f)-A,std::min(y-7.f,11.6f-y)));auf(q,stahl(.95f),.8f*ss(-.75f,-.35f,k));auf(q,ton(1,.6f),ss(-.15f,.12f,k));auf(q,ton(1,.9f),.95f*ss(.32f,.08f,d));auf(p,q,ss(-.08f,.1f,d));return p;}
int main(int c,char**a){
  std::vector<Bild>B={{"d14_ecke",4,4,[](float x,float y){return wandecke14(x,y);}},{"d14_h",2,4,[](float x,float y){return wand14(y,x);}},{"d14_v",4,2,[](float x,float y){return wand14(x,y);}},
   {"d14_vor",3,3,[](float x,float y){return wandecke14(x,y,true);}},{"d14_vorr",1,1,[](float x,float y){return wandecke14(32-x,24+y,true);}},{"d14_schraeg",5,1,schraeg14},{"d14_zrand",2,1,zrand},
   {"d14_riss",4,3,[](float x,float y){return riss14(24-y,x);}},{"d14_srissk",2,2,[](float x,float y){return riss14(24-x,y+8,true);}},{"d14_wirbel",2,2,b_wirbel},{"d14_spalt",2,2,b_spalt},{"d14_bruch",2,2,b_bruch},{"d14_glas",2,2,glas},{"d14_bandgc",2,1,[](float x,float y){return bandg(x,y,2);}},
   {"d14_gelh",1,3,gel_h},{"d14_gelp",2,3,gel_p},{"d14_gelpv",2,3,gel_pv},{"d14_kle",2,1,kl_e},{"d14_klv",1,1,kl_v},{"d14_gitter",3,4,gitter},{"d14_schloss",2,2,schloss}};
  for(int i=0;i<3;i++)B.push_back({std::string("d14_welle")+"abc"[i],1,1,[i](float x,float y){return welle(x,y,i);}});
  if(const char*n=getenv("NUR")){std::vector<Bild>C;for(auto&b:B)if(strstr(b.name.c_str(),n))C.push_back(b);B=C;}(void)c;
  schreibe(B,a[1]);}
