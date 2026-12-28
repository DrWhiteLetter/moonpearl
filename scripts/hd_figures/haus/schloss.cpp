// Paket schloss, Teil 1: Eiswand mit Zapfen (Raum e), Fischgraetboden (29, 3e), Pfeilplatten und Kanten (2a), Bodenriss (4a), Schlussstein (7)
#define main bo_main
#include "boeden_neu.cpp"   // b_sumpf, b_panzer: Boeden, an die hier angeschlossen wird
#undef main
// ---- Eiswand: u ab Aussenkante 0..32, v laengs (Periode P = 16 oder 8, bei 0 und 8 gespiegelt anschliessbar). lang = Laenge der Zapfen
static float zapfen(float u,float v,int P,float lang,float&q,float&s){static const float L[4]={11.6f,5.6f,8.9f,6.6f},A[4]={.14f,-.16f,.16f,-.12f},B[4]={1.f,.80f,.92f,.86f};
  float d=9;q=0;s=0;int i=(int)floorf(v/4);float c=v-4*i-2;i=((i%4)+4)%(P/4);float l=L[i]*lang,t=(u-1.2f)/(l-1.2f);
  if(t<1){float w=(t<0?2.2f:2.2f*powf(1-t,.80f)*(1-.26f*ss(0,.30f,t)*ss(1.f,.45f,t)))*mixf(1.f,B[i],ss(-.2f,.2f,t)),m=A[i]*6*t*t*.5f;d=fabsf(c-m)-w;q=cl((c-m)/std::max(w,.05f),-1,1);s=cl(t,0,1);}else d=hypotf(c-A[i]*3,u-l);return d;}
static Pkt eis(float u,float v,int P=16,float lang=1,float dick=0){
  v=fmodf(v+320,P);int F=P/2;Pkt p;
  float n=fbm(v*.75f,u*.5f,P*3/4,0,601)-.5f,k=rau(v*3,u*3,P*3,0,602)-.5f;
  if(u<15.0f){ // gefrorene Wand: senkrechte Rinnen, helle Bruchlinien
    float r=rau(v*.75f,u*.13f,P*3/4,0,603),r2=rau((v+.35f)*.75f,u*.13f,P*3/4,0,603);
    float t=.27f+.42f*ss(3,14.0f,u)+.22f*n+.04f*k+cl((r-r2)*2.6f,-.22f,.22f);
    float ri=fabsf(rau(v*.5f,u*.42f,F,0,604)-.5f);t+=.34f*ss(.030f,.006f,ri)*ss(.42f,.6f,rau(v*.25f,u*.25f,P/4,0,605))*ss(6,9,u);
    p=ramp({9,10,11,12},t);}
  else if(u<16.7f){p=ramp({10,11,12,13},.92f-.75f*ss(15.9f,16.7f,u)+.25f*n-.35f*ss(15.25f,15.f,u));}
  else if(u<20.4f){float X=fmodf(v+(P==16?0:4),P==16?16:8)-(P==16?8:4);X=P==16?(v<8?v:v-16):X;p=quader({9,10,11,12},X,u-18.55f,P==16?7.9f:3.9f,1.85f,.58f,v,u,P,611);auf(p,ton(12,1.f),.35f*ss(17.3f,16.8f,u));}
  else if(u<24.2f){float X=P==16?v-8:v-4;p=quader({9,10,11,12},X,u-22.3f,P==16?7.9f:3.9f,1.85f,.42f,v,u,P,621);}
  else p=ton(9,.95f);
  // Glanzpunkte im Eis
  for(int i=0;i<3;i++){float cx=(i==0?1.6f:i==1?5.7f:11.2f),cy=i==0?13.2f:i==1?11.4f:12.6f;if(cx>P)continue;float a=fabsf(v-cx),b=fabsf(u-cy);auf(p,ton(13,1.f),.75f*ss(.75f,.25f,a+b*.55f));}
  // Schatten der Zapfen auf der Wand
  float q,s,d=zapfen(u-1.5f,v-.0f,P,lang,q,s);if(u<15)auf(p,ton(9,.95f),.50f*ss(.9f,-.5f,d)*ss(15,12,u));
  d=zapfen(u,v,P,lang,q,s);auf(p,ton(9,1.f),.85f*ss(.48f,.22f,d)*(u<15));
  if(d<.2f){float g=1-(q+.30f)*(q+.30f)*.62f;float t=.40f+.62f*g-.26f*s*(q>-.1f?1.f:.4f)+.14f*n-.42f*ss(.45f,1.f,q);
    Pkt z=ramp({10,11,12,13},t);auf(z,ton(13,1.f),.9f*ss(.24f,.10f,fabsf(q+.38f))*ss(.95f,.75f,s)*ss(.02f,.15f,s));auf(z,ton(12,1.f),.55f*ss(.20f,.06f,fabsf(q-.62f))*ss(.1f,.3f,s));auf(p,z,ss(.14f,-.12f,d));}
  // Schneekante
  float w=6.2832f*v/8,us=2.45f+dick+.38f*cosf(w)+.22f*cosf(2*w+0.f);float h=u-us;
  if(h<.4f){Pkt z=ramp({11,12,13},.98f-.42f*ss(-1.0f,.1f,h)+.10f*n);auf(p,z,ss(.30f,-.25f,h));}
  float ra=.85f+.30f*cosf(w+3.14f);auf(p,ton(12,1.f),ss(ra+.25f,ra-.35f,u));
  return p;}
// Randstein davor (Reihe 3): 15 Stein, 14 Reif, dann Boden (bx,by = Lage fuer das Bodenmuster)
static Pkt eisrand(float u,float v,float bx,float by){float a=u-24,w=6.2832f*v/8,n=fbm(v*.75f,u*.75f,6,0,631)-.5f;v=fmodf(v+320,8);
  Pkt p=ton(9,.95f);float in=6.35f+.32f*cosf(w);
  if(a>1.5f){p=ramp({9,15,14},.44f+.22f*n+.24f*ss(2.3f,1.8f,a));auf(p,ton(9,.9f),.8f*ss(1.75f,1.5f,a));
    float fr=4.15f+.55f*cosf(w)+.25f*cosf(2*w);Pkt q=ton(14,1.03f+.16f*n-.10f*ss(.9f,1.9f,a-fr));auf(p,ton(9,.9f),.30f*ss(.55f,.1f,fr-a)*ss(-.1f,.0f,fr-a));auf(p,q,ss(-.12f,.14f,a-fr));
    float fu=fabsf(v-4);auf(p,ton(9,.9f),.55f*ss(.22f,.08f,fu)*ss(fr+.2f,fr-.1f,a));}
  auf(p,ton(9,.95f),ss(in-.12f,in+.12f,a));if(a>in+.6f)auf(p,b_sumpf(bx,by),ss(in+.62f,in+.95f,a));
  return p;}
static Pkt eisr(float u,float v,float bx,float by){return u<24?eis(u,v):eisrand(u,v,bx,by);}
static Pkt eisecke(float x,float y){bool h=y<x;float u=h?y:x,v=h?x:y,d=fabsf(x-y)*.7071f;if(u>=24){Pkt p=eisrand(u,v,x,y);return p;}Pkt p=eis(u,v);
  auf(p,ton(9,.95f),(u<2.2f?.0f:.92f)*ss(.42f,.16f,d));auf(p,ton(12,1.f),.55f*strich(d-.62f,.12f,.14f)*(x>y)*ss(2,4,u)*ss(16,15,u));return p;}
static Pkt eisvor(float x,float y){bool s=x>y;float u=s?x:y,v=s?y:x+8,d=fabsf(x-y)*.7071f;Pkt p=eis(u,v);auf(p,ton(9,.95f),.75f*ss(.34f,.12f,d)*ss(3,5,u));auf(p,ton(12,1.f),.5f*strich(d-.5f,.12f,.14f)*ss(3,5,u)*ss(16,15,u));return p;}
// schraege Wand: ein Kachelzug je Reihe, u senkrecht gemessen (schliesst oben und links an die gerade Wand an)
static Pkt eisschraeg(float x,float y){float u=x+y-8,v=(x-y)*.5f+80;if(u<0)return ton(12,1.f);if(u<24)return eis(u,v,8,1.f,.9f);Pkt p=eisrand(u,v+4,x+8,y);  // +4: Welle trifft an beiden Enden den Scheitel der geraden Wand
  if(x<32){Pkt q=leer();const float*g=p.g;if(u>30.6f&&g[9]<.5f){q=ramp({15,14},.45f);return q;}q.g[9]=g[9];q.g[14]=g[14];q.g[10]=g[15]*.5f;q.g[11]=g[15]*.42f;q.g[9]+=g[15]*.08f;return q;}return p;}
// ---- Fischgraetboden: Stabbretter 2:1 unter 45 Grad, Periode 16 x 8 (Reihe 3: a Fuge, b Holz, c Lichtkante)
static Pkt graet(float x,float y){x-=.0f;float P=(x+y)/8,Q=(y-x)/8;int i=(int)floorf(P),j=(int)floorf(Q),k=(((i-j)%4)+4)%4;float a,b;bool h=k<2;if(h){a=P-i+k;b=Q-j;}else{a=Q-j+3-k;b=P-i;}
  const float W=5.657f;float X=a*W-W,Y=(b-.5f)*W,d=-rund2(X,Y,W-.30f,W/2-.30f,.55f);int id=h?1:2;
  float g=fbm(a*1.5f+id*7,b*5,0,0,641+id)-.5f,m=sinf((b*9+1.6f*rau(a*2.2f+id*5,b*2,0,0,643))*3.1f);float t=.50f+.20f*g+.07f*m+(h?.05f:-.03f);
  float oben=h?ss(1.25f,.45f,b*W-.3f):0,unten=h?ss(1.2f,.3f,W-.3f-b*W):0;float li=h?0:ss(1.1f,.4f,b*W-.3f);   // Fase: "\\"-Bretter oben rechts, "/"-Bretter oben links hell
  if(h){t+=.52f*oben-.30f*unten;}else{t+=.52f*li-.30f*ss(1.2f,.3f,W-.3f-b*W);}
  Pkt p=ramp({10,11,12},t);float na=hypotf(fabsf(X)-W+1.5f,Y);auf(p,ton(10,.85f),.8f*ss(.52f,.34f,na));auf(p,ton(12,1.f),.45f*ss(.3f,.1f,hypotf(fabsf(X)-W+1.4f,Y+.28f)));
  auf(p,ton(10,.80f),.92f*ss(.16f,-.16f,d));return p;}
// ---- Pfeilplatte 16x16, Pfeil nach unten (Reihe 7: 2 Grund, 3 Stein, 4 Messing)
static Pkt pfeilplatte(float x,float y){float X=x-8,a=fabsf(X),Y=y-8,d=-rund2(X,Y,7.75f,7.75f,.9f);float n=.5f*(fbm(a*.6f,y*.6f,0,0,651)-.5f)+.2f*(rau(a*3,y*3,0,0,652)-.5f);
  float e=-rund2(X,Y,5.7f,5.7f,1.2f);Pkt p=ramp({2,3},.86f+.5f*n);hell(p,1.02f+.16f*ss(1.0f,.35f,d)*(Y<-5.6f?1:0)-.16f*ss(1.0f,.35f,d)*(Y>5.6f?1:0));
  Pkt q=ramp({2,3},.10f+.45f*n);auf(q,ton(2,.72f),.65f*ss(1.1f,.1f,e)*(Y<0?1.f:.35f));auf(p,q,ss(-.10f,.12f,e));
  float r=hypotf(a-6.65f,fabsf(Y)-6.65f);auf(p,ton(2,.75f),.7f*ss(.62f,.45f,r));auf(p,ton(3,1.2f),.9f*ss(.42f,.2f,r));
  auto f=[&](float a,float Y){float s=std::max(a-1.05f,std::max(-4.9f-Y,Y-2.5f));float k=(a*.80f+Y-4.7f)*.78f,o=-(a*.62f+Y-1.0f)*.85f;float h=std::max(std::max(k,o),a-5.0f);return std::min(s,h);};
  float D=f(a,Y);auf(p,ton(2,.55f),.85f*ss(.55f,.25f,std::min(D,f(a,Y-.45f))));Pkt g=ton(4,1.0f+.25f*n);float hy=(f(a,Y+.1f)-f(a,Y-.1f))/.2f;hell(g,1.f-.22f*hy*ss(-.75f,-.25f,D));auf(p,g,ss(.10f,-.12f,D));
  auf(p,ton(1,.95f),.95f*ss(.12f,-.12f,d));return p;}
// ---- schmale Kante ueber dem Abgrund
static Pkt kantenstrich(float x,float y){(void)x;return y<1.05f?ton(12,1.08f-.10f*y):ramp({9,12},.55f*ss(1.35f,1.0f,y));}
static Pkt schwarz(float x,float y){(void)x;(void)y;return ton(9,.02f);}
// ---- lose Platte im Schildkroetenboden (4a)
static Pkt bodenriss(float x,float y){Pkt p=b_panzer(x+8,y+8);static const float K[][2]={{-1,9.6f},{1.4f,10.4f},{2.6f,11.9f},{3.7f,12.4f},{4.6f,14.4f},{6.4f,15.5f},{9.4f,15.4f},{10.7f,13.6f},{12.0f,12.7f},{12.9f,11.2f},{14.6f,10.1f},{15.2f,8.2f},{14.9f,6.f},{15.5f,3.2f}};
  auto dist=[&](float x,float y){float m=99;for(int i=0;i<13;i++){float ax=K[i][0],ay=K[i][1],dx=K[i+1][0]-ax,dy=K[i+1][1]-ay,t=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy),0,1);m=std::min(m,hypotf(x-ax-dx*t,y-ay-dy*t));}return m;};
  float w=.35f*(rau(x*1.2f,y*1.2f,0,0,661)-.5f),b=.30f+.22f*rau(x*.6f,y*.6f,0,0,662)-.25f*ss(6,3,y);float d=dist(x,y)+w*.5f,u=dist(x,y-.75f)+w*.5f;
  auf(p,ton(12,1.12f),.65f*ss(b+.10f,b-.15f,u));auf(p,ton(9,.9f),.35f*ss(b+1.1f,b,d));auf(p,ton(9,.9f),.96f*ss(b+.12f,b-.12f,d));return p;}
// ---- Schlussstein ueber dem Eingang in Raum 7 (gespiegelt an x = 8): Keil d mit Kerbe e
static Pkt schluss(float x,float y){float a=8-x;float g=.25f*(fbm(x*.4f,y*1.2f,0,0,671)-.5f);Pkt p=y<.9f?ton(12,1.f):y<4.0f?ramp({10,11,12},.45f+g-.12f*(y-2.4f)):ramp({11,12,13},.62f+g-.30f*ss(6.2f,7.3f,y));auf(p,ton(9,.9f),.8f*std::max(strich(y-1.0f,.10f,.14f),strich(y-4.0f,.05f,.14f)));auf(p,ton(9,.9f),ss(7.2f,7.5f,y));
  float w=3.75f-.22f*y-.08f*std::max(y-4.f,0.f)*std::max(y-4.f,0.f)*.6f,d=std::max(a-w,y-7.7f);Pkt q=ramp({12,13},.92f+.4f*(rau(a*2,y*2,0,0,672)-.5f)-.6f*ss(-1.0f,-.3f,d)*(y>1.5f));
  auf(q,ton(14,1.f),ss(1.05f,.75f,y));float k=std::max(a-1.9f+.2f*(y-3),fabsf(y-3.5f)-.55f);auf(q,ton(14,1.f),.95f*ss(.12f,-.1f,k));auf(q,ton(9,.9f),.5f*strich(k,.07f,.12f));auf(p,ton(9,.92f),ss(.62f,.38f,d));auf(p,q,ss(.12f,-.10f,d));return p;}
// ---- Triforce aus Messing im Fliesenboden (Raum 0): x,y ab Kachel 43,13; Fliesenfugen laufen als Kerben durch
static Pkt bodentri(float x,float y){Pkt p=b_fliese(x,y);float cx=y<31.5f?40.f:x<40?24.f:56.f,o=y<31.5f?7.6f:33.6f,a=fabsf(x-cx),Y=y-o;auto D=[&](float a,float Y){return std::max((a-Y*.68f)*.827f,Y-21.4f);};
  float d=D(a,Y),n=fbm(a*.6f,Y*.6f,0,0,681)-.5f,k=rau(a*4,Y*4,0,0,682)-.5f;auf(p,ton(7,.72f),.80f*ss(.75f,.15f,d));if(d>.3f)return p;
  float gy=D(a,Y+.1f)-D(a,Y-.1f);Pkt q=ramp({4,5},.88f+.26f*n+.06f*k);hell(q,1.02f-.55f*gy*ss(-1.25f,-.9f,d)*1.f);auf(q,ton(4,.88f),.65f*strich(d+1.32f,.10f,.16f));auf(q,ton(5,1.12f),.35f*ss(-1.5f,-2.f,d)*ss(.35f,.1f,fabsf(fmodf(a+Y*.45f+40,9.f)-3.f)-.6f)*.6f);
  float fx=fabsf(remainderf(x,16)),fy=fabsf(remainderf(y,16)),f=std::min(fx,fy);auf(q,ton(4,.90f),.85f*ss(.62f,.38f,f));auf(q,ton(5,1.12f),.55f*strich(f-.80f,.08f,.14f));auf(p,q,ss(.12f,-.10f,d));return p;}
int main(int c,char**a){
  std::vector<Bild>B={{"sc_eh",2,4,[](float x,float y){return eisr(y,x,x,y);}},{"sc_ev",4,2,[](float x,float y){return eisr(x,y,x,y);}},{"sc_eck",4,4,eisecke},{"sc_vor",3,3,eisvor},
   {"sc_schr",6,1,[](float x,float y){return eisschraeg(x,y);}},{"sc_et",2,1,[](float x,float y){return eis(y,x,16,.60f);}},{"sc_es",1,2,[](float x,float y){return eis(8-x,y,16,.60f);}},
   {"sc_graet",2,1,graet},{"sc_pfu",2,2,pfeilplatte},{"sc_pfr",2,2,[](float x,float y){return pfeilplatte(y,x);}},{"sc_strich",1,1,kantenstrich},{"sc_schwarz",1,1,schwarz},
   {"sc_briss",2,2,bodenriss},{"sc_schluss",1,1,schluss},{"sc_btri",10,8,bodentri}};
  (void)c;schreibe(B,a[1]);}
