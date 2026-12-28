// Laden (111), Schmiede (121), Wahrsager (122): Vorhang, Theke, Esse, Amboss, Werkzeug, Baummoebel, Trog, Altar, Podest, Steinboden
#include "haus.h"
static inline float pm(float a,float m){a=fmodf(a,m);return a<0?a+m:a;}
static inline float spg(float x,float m,float per){return fabsf(remainderf(x-m,per));} // Abstand zur Spiegelachse
static Pkt mal(Pkt p,float s){hell(p,s);return p;}
static float kapsel(float x,float y,float ax,float ay,float bx,float by,float r){float px=x-ax,py=y-ay,dx=bx-ax,dy=by-ay,h=cl((px*dx+py*dy)/(dx*dx+dy*dy),0,1);return hypotf(px-dx*h,py-dy*h)-r;}
// ---- Goldrahmen: u von innen (0) nach aussen (8), Farbreihe 3 (5 rotbraun, 7 orange, 6 gold, 4 hell)
static Pkt goldrahmen(float u){Pkt p;
  if(u<4.4f){float r=(u-2.5f)/1.9f;p=ramp({5,7,6,4},.62f-.62f*r*fabsf(r)*(r>0?1.f:.55f)+.30f*ss(.55f,.0f,fabsf(r+.32f)),1.03f);auf(p,ton(1,.95f),std::max(ss(.75f,.5f,u),.75f*ss(4.1f,4.35f,u)));}
  else{float v=u-4.4f;p=ramp({5,7},.62f-.20f*v+.25f*ss(.9f,.4f,v),1.02f);auf(p,ton(1,.95f),std::max(ss(2.6f,3.2f,v),.6f*ss(.3f,.05f,v)));auf(p,ton(6,1.f),.7f*strich(v-1.75f,.16f,.14f));}
  return p;}
// ---- Raffvorhang 16 breit: y 0..8 Stange (Reihe 3), 8..32 Stoff (Reihe 7). Stoff mit Hoehe 8 periodisch, damit er kurz und lang passt
static void quaste(Pkt&p,float d,float y){bool o=y<8;auto g=[&](float t,float h=1){return o?ramp({5,7,6,4},t,h):ramp({2,4,8},t*.72f+.0f,h);};
  auf(p,ton(1,.9f),.9f*std::max(ss(2.35f,2.0f,hypotf(d,(y-5.7f)*1.05f)),ss(2.1f,1.8f,d)*ss(5.f,6.f,y)*ss(12.6f,12.2f,y)));
  float w=1.0f+.55f*ss(7.2f,11.5f,y);if(d<w&&y>6.5f&&y<11.9f){Pkt q=g(.70f-.35f*(d/w)*(d/w)-.12f*ss(9.5f,12,y)+.10f*cosf(d*7.f)*ss(8.f,9.f,y));auf(q,ton(o?5:2,.8f),.7f*strich(y-7.6f,.14f,.14f));auf(p,q,ss(w,w-.2f,d)*ss(11.9f,11.6f,y));}
  float r=hypotf(d,y-5.7f);if(r<1.75f){Pkt q=g(.74f-.12f*(y-5.7f)-.16f*r+.45f*ss(.9f,.2f,hypotf(d,y-5.1f)));auf(p,q,ss(1.75f,1.55f,r));}}
static Pkt vorhang(float x,float y){float X=fabsf(x-8);Pkt p;
  if(y<8){p=goldrahmen(y);}
  else{float Y=y-8,e=X/8,sag=4.3f*(1-e*e);float w=pm(Y-sag+.6f,8);bool a=w<4.5f;float f=a?w/4.5f:(w-4.5f)/3.5f;   // zwei Falten je 8 Punkte
    float l=sinf(3.1416f*powf(f,.62f)),n=rau(X*2.2f,(Y-sag)*.9f,0,8,51)-.5f; // Wulst: oben hell, unten im Schatten
    float t=.10f+.84f*l+.10f*n-.18f*ss(.55f,1.f,e)+.06f*cosf(X*1.9f);p=ramp({7,6},t,.80f+.26f*l);
    auf(p,ton(6,1.28f),.35f*ss(.30f,.0f,fabsf(f-.30f))*ss(.75f,.2f,e));
    auf(p,ton(1,.95f),.78f*ss(.86f,1.f,f)*ss(.98f,.6f,e)+.35f*ss(.10f,.0f,f));
    float rand=7.35f-.35f*fabsf(sinf(3.1416f*(Y+1.2f)/4));auf(p,ton(7,.42f),ss(rand-.15f,rand+.05f,X));auf(p,ton(1,.95f),ss(rand-.35f,rand+.0f,X)*.85f);
    auf(p,ton(1,.9f),.75f*ss(2.2f,.0f,Y));
    float yb=16.9f+4.9f*(1-e*e*.95f);                                       // Saum mit Goldborte
    if(Y>yb-2.4f&&Y>15.5f){float q=Y-(yb-1.9f);Pkt g=ramp({2,4},.95f-.35f*fabsf(q-.55f),1.08f);auf(g,ton(8,1.f),.45f*strich(q-.42f,.12f,.16f));
        float fr=fabsf(pm(X+.4f,.8f)-.4f);if(q>1.05f)g=ramp({2,4},.95f-1.9f*fr,1.0f);auf(g,ton(1,.9f),.7f*strich(q-1.05f,.05f,.14f));
        auf(p,ton(1,.95f),.85f*ss(-.5f,-.1f,q));auf(p,g,ss(-.1f,.1f,q));
        auf(p,ton(1,.95f),std::max(ss(1.95f,2.15f,q),ss(7.3f,7.6f,X)));}
    if(Y>yb+.3f)p=ton(1,.95f);}
  quaste(p,8-X,y);return p;}
static Pkt rahmenseite(float x,float y){return goldrahmen(8-x);}
static Pkt rahmenecke(float x,float y){Pkt p=goldrahmen(std::max(8-x,y));auf(p,ton(1,.95f),.45f*ss(.32f,.08f,fabsf(8-x-y)*.707f));quaste(p,x,y);return p;}
static Pkt samt(float x,float y){ // rotes Tuch hinter dem Rahmen, 8er-Muster
  float n=rau(x*2,y*4,16,32,61)-.5f,m=fbm(x/2,y/2,4,4,62)-.5f;Pkt p=ton(5,1+.08f*n+.10f*m);
  float a=spg(x,4,8),b=spg(y,4,8),r=a+b;auf(p,ton(5,1.22f),.65f*strich(r-1.9f,.22f,.2f));auf(p,ton(5,1.22f),.6f*ss(.8f,.5f,r));auf(p,ton(5,.80f),.5f*strich(r-2.7f,.12f,.2f));
  float c=8-a-b;auf(p,ton(5,1.18f),.5f*ss(.9f,.6f,c));return p;}
// ---- glattes Filztuch (Farbreihe 7, d)
static Pkt filz(float x,float y){float n=rau(x*2,y*4,16,32,71)-.5f,m=rau(x*4,y*2,32,16,72)-.5f,g=fbm(x/2,y/2,4,4,73)-.5f;float k=sinf(6.2832f*(x+y))*.5f;return ton(13,1.f+.07f*n+.06f*m+.05f*g+.022f*k);}
// ---- Ladentheke: Platte Reihe 3, Front Reihe 5, Mitte alle 8 Punkte gleich
static Pkt theke(float x,float y){Pkt p;float X=pm(x,8);float g=maser(X,y*.9f,17,8);
  if(y<13.6f){float fy=pm(y-1.7f,4.0f);p=ton(5,1.02f+.10f*g+.10f*ss(1.1f,.4f,fy)-.12f*ss(3.0f,3.8f,fy)+.05f*ss(14,0,y));
    float f=ss(.24f,.06f,std::min(fy,4.0f-fy))*ss(1.9f,2.3f,y)*ss(12.6f,12.f,y);auf(p,ton(1,1.f),.55f*f);
    auf(p,ramp({5,7},.75f+.2f*g,1.05f),std::max({ss(1.9f,1.6f,y),ss(11.7f,12.1f,y),ss(1.9f,1.6f,x)}));
    auf(p,ton(5,.62f),.8f*std::max({strich(y-1.85f,.08f,.14f)*ss(1.6f,1.9f,x),strich(y-11.85f,.08f,.14f)*ss(1.6f,1.9f,x),strich(x-1.85f,.08f,.14f)*ss(1.6f,1.9f,y)*ss(12,11.6f,y)}));
    auf(p,ton(6,1.05f),.55f*std::max(strich(y-.95f,.12f,.16f),strich(y-12.35f,.12f,.16f)));}
  else if(y<16){p=ton(5,.88f+.08f*g-.30f*ss(14.2f,15.6f,y));auf(p,ton(1,1.f),std::max(.8f*ss(13.95f,13.65f,y),.85f*ss(15.0f,15.6f,y)));}
  else{float a=fabsf(X-4);p=ramp({1,2,3},.58f+.09f*g-.22f*ss(18.6f,16.f,y),1.05f);                       // Rahmenholz
    float d=std::max(a-2.75f,fabsf(y-19.4f)-1.95f);if(d<0){p=ramp({1,2,3},.52f+.08f*maser(y,a*1.2f,5,8),1.f);auf(p,ton(1,.95f),.65f*ss(-.9f,-.1f,d)*(y<19.4f||a>2.3f?1.f:.0f));auf(p,ton(3,1.1f),.7f*strich(y-21.05f,.15f,.14f)*ss(2.6f,2.3f,a));}
    auf(p,ton(1,.95f),.7f*strich(d,.10f,.14f));auf(p,ton(4,1.f),.45f*strich(y-21.75f,.10f,.16f)*(d>0));
    auf(p,ton(1,.95f),.7f*strich(y-22.2f,.07f,.14f));}
  auf(p,ton(1,.95f),std::max({ss(.75f,.5f,x),ss(.6f,.35f,y),ss(23.2f,23.5f,y)}));return p;}
// ---- Steinquader: Abstand k zur naechsten Fuge, Helligkeit t auf 1..5 der Reihe 2
static Pkt stein2(float t,float x,float y,float k,int s,int py=0){float n=fbm(x*.8f,y,0,py,s)-.5f,m=rau(x*3,y*3,0,py*3,s+1)-.5f;Pkt p=ramp({1,2,3,4,5},t+.12f*n+.05f*m+.06f*ss(1.3f,.5f,k)*ss(.2f,.5f,k));auf(p,ton(1,.95f),.72f*ss(.34f,.10f,k));return p;}
// ---- Esse 48x64
static int PH=0; // Phase der animierten Kacheln 1b2 (Kerze), 1b3 und 1b4 (Glut)
template<int N,Pkt(*F)(float,float)> static Pkt phase(float x,float y){PH=N;Pkt p=F(x,y);PH=0;return p;}
static float rrect(float x,float y,float cx,float cy,float w,float h,float r){return rund2(x-cx,y-cy,w,h,r);}
static Pkt kohle(float X,float y){ // Reihe 7; X = Abstand zur Mitte, y 16..48, Mitte alle 8 Punkte gleich, unten Spiegelbild
  float Y=y>40?64-y:y,Q=pm(Y,8),un=fbm(X*.6f,Q*.75f,0,6,84)-.5f,e=ss(7.8f,4.6f,X+1.8f*un)*ss(.3f,4.6f,Y-16+1.4f*un);
  static const float K[][4]={{5.7f,6.9f,1.55f,.1f},{0,6.5f,1.75f,.55f},{3.0f,.3f,1.75f,.8f},{6.8f,4.5f,1.35f,.2f},{4.5f,3.7f,1.75f,.35f},{1.55f,3.9f,1.60f,.05f},{3.1f,6.6f,1.55f,.3f},{0,1.2f,1.55f,.95f},{5.6f,1.5f,1.55f,.6f}};
  Pkt p=ramp({1,7,6,4},cl(e*(.55f+.55f*e)*(.95f+.4f*un),0,1),1.f+.15f*e);          // Glut unter den Brocken
  for(int i=0;i<9;i++)for(int j=-1;j<=1;j++){float a=X-K[i][0],b=Q-K[i][1]-8*j,w=atan2f(b,a),R=.90f*K[i][2]*(1+.07f*cosf(3*w+i*2.1f)+.06f*cosf(5*w+i));float r=hypotf(a,b)/R;if(K[i][0]==0)r=hypotf(a,b)/(.90f*K[i][2]*(1+.08f*cosf(4*w+i*1.f)*0+.06f*sinf(3*w)));
    if(r>1.25f)continue;if(r<1){float h=K[i][3]+(PH?.30f*sinf(i*2.4f+PH*2.1f)*(1-.5f*K[i][3]):0.f),z=sqrtf(1-r*r*.96f),l=cl(.25f+.55f*z-.45f*b/R,0,1),f=rau(X*2.2f,Q*2.25f,0,18,87)-.5f;
      Pkt q=ramp({1,7,6},cl((-.02f+.40f*h+.36f*l+.22f*f),0,1)*(.30f+.80f*e));auf(q,ton(4,1.03f),ss(.5f,1.f,h)*ss(.9f,.1f,r)*.70f*e);auf(q,ton(6,1.12f),.65f*ss(.72f,.95f,r)*ss(-.3f,.7f,b/R)*e);auf(p,q,ss(1.f,.88f,r));}}
  auf(p,ton(1,.95f),1-ss(.0f,.32f,e));
  if(Y<24){float v=Y-16,zu=(PH==1?.45f:.95f)*cosf(X*2.36f+(PH==2?3.14f:0.f))+(PH==1?1.15f:.7f)*cosf(X*1.18f+(PH==2?2.4f:1.f))+1.1f*un,h=v-1.9f+zu*ss(7.5f,2.f,v)-7.5f*powf(ss(4.2f,8.6f,X),1.5f),g=0;  // Kachel 1b3 auch Wasserfall in 34 und 54
    Pkt q=ton(1,.95f);auf(q,ton(7,.75f+.10f*cl(h,0,3)),ss(-.25f,.30f,h));auf(q,ton(6,1.05f),ss(1.4f,2.1f,h));auf(q,ton(4,1.05f),ss(3.0f,3.9f,h));auf(q,ton(8,1.f),.35f*ss(4.3f,5.6f,h)*ss(3.5f,.5f,X));(void)g;
    for(float fx:{1.9f,4.6f})auf(q,ton(6,1.f),.8f*ss(.42f,.2f,hypotf(X-fx,(v-(fx>3?1.3f:.9f))*.8f)));
    auf(p,q,ss(7.9f,5.6f,v));}
  return p;}
static Pkt esse(float x,float y){float ux=std::min(x,48-x),X=fabsf(x-24);Pkt p=ton(1,.95f);
  // dunkle Rueckwand
  if(ux>6&&y>3&&y<20){float k=std::min(spg(y,0,4),spg(X,(int)floorf(y/4)&1?0:4,8));p=stein2(.30f-.13f*ss(6,11,y),X,y,k,91);auf(p,ton(1,.95f),ss(7,13,y));}
  // Becken: Quaderring mit Vorderseite
  float d=rrect(x,y,24,32.2f,15.2f,23.2f,8),df=rrect(x,y-5.2f,24,32.2f,15.2f,23.2f,8);
  if(df<0&&d>=0&&y>40){float k=std::min(fabsf(spg(X,0,9.0f)),9.f);k=std::min(k,fabsf(df+2.4f)+.05f);p=stein2(.56f-.045f*(y-50)+.14f*ss(.9f,.1f,d),X,y,k,92);auf(p,ton(1,.95f),ss(-.75f,-.4f,df));}
  if(d<0){if(d>-5.0f){float k=9;bool gerade=y>16&&y<48;if(gerade)k=spg(y,0,8);else{float cy=y<=16?17.f:47.4f,a=atan2f(fabsf(y-cy),std::max(X-7.2f,0.f));k=X<7.2f?std::min(fabsf(X-2.6f)+0.f,7.2f-X):std::min(fabsf(a-.79f)*(hypotf(X-7.2f,y-cy)),X-7.2f);}
      float oben=y<16?1:y>48?-1:0;float t=.80f;t-=.30f*ss(-1.7f,-.6f,d)*(oben>0?.4f:1.f);t+=.14f*ss(.55f,.1f,fabsf(d+1.9f));t-=.34f*ss(-3.7f,-4.6f,d);
      p=stein2(t,X,gerade?pm(y,8):y,k,93,gerade?8:0);auf(p,ton(1,.95f),std::max(ss(-.7f,-.35f,d),ss(-4.55f,-4.85f,d)));}
    else{p=ton(1,.90f);if(X<8&&y>=16&&y<48)p=kohle(X,y);}}
  // Pfeiler und Sturz
  if(ux<8&&y<48){float k=spg(y,4,8);if(y<8)k=9;float t=.66f+.20f*ss(1.7f,.9f,ux)-.10f*ss(4.8f,5.6f,ux);if(ux>5.7f)t=.26f;Pkt q=stein2(t,ux,pm(y,8),k,94,8);auf(q,ton(1,.95f),std::max(ss(.7f,.4f,ux),.85f*std::max(ss(7.0f,7.5f,ux),strich(ux-5.75f,.10f,.14f))));p=q;}
  if(y<5.4f&&y<ux+.0f){float t=.66f+.20f*ss(1.7f,.9f,y)-.10f*ss(3.4f,4.0f,y);if(y>4.2f)t=.30f;float k=spg(X,0,16);p=stein2(t,X,y,k,95);auf(p,ton(1,.95f),std::max(ss(.7f,.4f,y),.85f*strich(y-4.25f,.10f,.14f)));}
  else if(y<5.4f&&ux<8)auf(p,ton(1,.95f),.7f*ss(.35f,.1f,(y-ux)*.707f));
  if(ux<8&&y>=48){float v=y-48;int r=(int)(v/4);float k=std::min(spg(v,0,4),fabsf(ux-(r&1?2.6f:5.2f)));p=stein2(.44f-.07f*r,ux,y,k,96);auf(p,ton(5,.9f),.45f*ss(.9f,.4f,v)*ss(.0f,.3f,v));auf(p,ton(1,.95f),std::max(ss(.7f,.4f,ux),ss(7.0f,7.5f,ux)));}
  if(y>60){float k=spg(X,8,16);p=stein2(.62f+.18f*ss(61.4f,60.9f,y)-.10f*ss(61.5f,62.6f,y),X,y,k,97);auf(p,ton(1,.95f),std::max(ss(60.55f,60.25f,y),ss(62.7f,63.1f,y)));}
  return p;}
// ---- 3D: Amboss auf Holzklotz mit gluehender Klinge (Reihe 3)
static float quad(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
static Tr amboss(V p){Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};
  u(t,quad(s,{0,2.4f,0},{10.4f,2.4f,7.4f},.8f),1);u(t,quad(s,{0,2.5f,0},{10.65f,.75f,7.65f},.2f),5);
  float g=cl(p.y-4.8f,0,2.2f);float a=quad(s,{0,5.8f,0},{8.4f-1.2f*g,1.2f,6.0f-.9f*g},.5f)*.7f;float b=quad(s,{0,8,0},{4.4f+.30f*(p.y-8)*(p.y-8),3.f,3.0f+.16f*(p.y-8)*(p.y-8)},.6f)*.7f;
  float o=quad(s,{0,12.1f,0},{8.6f,1.7f,5.9f},.5f);V hq=s;hq.z*=.55f;float h=kegel(hq,{7.6f,12.0f,0},{14.6f,13.2f,0},1.9f,.35f)*.85f;
  u(t,smin(smin(a,b,1.f),smin(o,h,.5f),.7f),2);
  float L=12.4f,w=1.45f*ss(L,L-3.0f,s.x)+.05f;float kl=(fabsf(p.z-.6f)/std::max(w,.1f)+fabsf(p.y-14.1f)/.6f-1)*.5f;u(t,std::max(kl,s.x-L)*.8f,3);return t;}
static Pkt ambossf(int m,V p,V n,float l,float gl){float X=fabsf(p.x);
  if(m==1){float g=n.y>.6f?maser(p.z,X*.9f,5):maser(p.y*1.5f,X*1.2f,6);Pkt q=ramp({1,5,7},.18f+.62f*l+.10f*g,.95f);return q;}
  if(m==5){Pkt q=ramp({1,2,3},.10f+.75f*l+.3f*gl);auf(q,ton(1,.9f),.7f*ss(.45f,.25f,hypotf(remainderf(p.x,4.6f),p.y-2.5f)));return q;}
  if(m==3){float h=X/12+.10f*(rau(X*.9f,p.z,0,0,8)-.5f);Pkt q=ramp({8,4,6,7,5},.10f+.78f*h*h+.20f*fabsf(p.z-.5f),1.10f);auf(q,ton(8,1.f),.40f*ss(.35f,.05f,fabsf(p.z-.5f))*ss(.8f,.3f,h));return q;}
  float sch=rau(X*1.2f,p.z*1.2f+p.y,0,0,9)-.5f;Pkt q=ramp({1,2,3,4},.04f+(n.y>.7f?.50f:.52f)*l+.10f*sch+.16f*gl,.98f);
  if(n.y>.55f&&p.y>12.6f){float g=ss(12.5f,6,X)*ss(4.6f,1.f,fabsf(p.z-.6f));auf(q,ton(7,.95f),.55f*g);auf(q,ton(4,.95f),.6f*ss(.75f,.45f,5.9f-fabsf(p.z))*ss(8.7f,8.3f,X));}if(p.y<10.4f)hell(q,.80f);return q;}
// ---- 3D: Baumstumpf-Hocker und Baumscheiben-Tisch (Reihe 5: 1 2 3 4)
static float jahr(float k){float s=sinf(k*6.2832f);return s*fabsf(s);}
static Tr stumpf(V p){Tr t{1e9f,0};float w=atan2f(p.x,p.z),r=hypotf(p.x,p.z);float R=6.1f+.22f*cosf(7*w+1.f*0)+.12f*cosf(11*w)+.9f*ss(3.2f,0.f,p.y)*(.5f-.5f*cosf(6*w));float ri=p.y<6.6f?.16f*fabsf(sinf(10*w)):0;
  float d=std::max(r-R+ri+.35f*ss(6.4f,7.4f,p.y),fabsf(p.y-3.7f)-3.7f)*.75f;u(t,d,p.y>7.0f&&r<R-.75f?2:1);return t;}
static Pkt stumpff(int m,V p,V n,float l,float gl){float w=atan2f(p.x,p.z),r=hypotf(p.x,p.z);float R=6.1f+.22f*cosf(7*w)+.12f*cosf(11*w);
  if(m==2){float k=r/R*4.3f+.12f*cosf(3*w);Pkt q=ramp({2,3,4},.52f+.42f*l-.20f*ss(.1f,.9f,jahr(k))+.06f*maser(fabsf(p.x),p.z,4),1.10f);float ri=std::min(fabsf(fabsf(w)-2.25f),fabsf(fabsf(w)-.7f)+.05f)*r;auf(q,ton(2,.85f),.6f*ss(.22f,.05f,ri)*ss(.5f,1.f,r)*ss(4.2f,2.6f,r));auf(q,ton(2,.9f),.7f*ss(.55f,.3f,r));return q;}
  if(p.y>6.9f)return ramp({2,3},.35f+.6f*l,1.f);
  float b=fabsf(sinf(10*w));Pkt q=ramp({1,2,3,4},.16f+.52f*l+.10f*b+.10f*maser(p.y*2,fabsf(w)*9,7),1.02f);auf(q,ton(1,.95f),.55f*ss(.22f,.05f,b));return q;}
static float scheibe(V p,float&w){w=atan2f(p.x/15.0f,p.z/13.6f);float a=fabsf(p.x)/14.6f,b=fabsf(p.z)/13.4f;float r=powf(powf(a,3.2f)+powf(b,3.2f),1/3.2f);return r/(1+.030f*cosf(8*w)+.018f*cosf(13*w)+.012f*cosf(5*w));}
static Tr btisch(V p){Tr t{1e9f,0};float w,k=scheibe(p,w);float d=std::max((k-1)*13.f+.5f*ss(11.2f,12.2f,p.y)-.0f,fabsf(p.y-10.6f)-1.7f)*.6f;u(t,d,p.y>12.0f&&k<.945f?2:1);V s{fabsf(p.x),p.y,p.z};
  for(float z:{-7.5f,8.6f})u(t,(kegel(s,{9.2f,9,z},{10.0f,1.2f,z*1.06f},2.0f,2.5f)-.12f*cosf(6*atan2f(s.x-9.5f,p.z-z)))*.9f,3);u(t,1e8f,0);return t;}
static Pkt btischf(int m,V p,V n,float l,float gl){float w,k=scheibe(p,w);
  if(m==2){float kk=k*7.5f+.22f*cosf(4*w)+.25f*(fbm(fabsf(p.x)*.25f,p.z*.25f,0,0,12)-.5f);Pkt q=ramp({2,3,4},.46f+.44f*l-.17f*ss(.0f,.95f,jahr(kk))+.05f*maser(fabsf(p.x),p.z,14)-.10f*ss(.45f,.0f,k),1.10f);
    float aw=fabsf(w),r=hypotf(p.x,p.z);float ri=std::min({fabsf(aw-.62f-.05f*sinf(r)),fabsf(aw-1.75f+.04f*sinf(r*1.3f)),fabsf(aw-2.7f)})*r;auf(q,ton(1,1.f),.50f*ss(.30f,.06f,ri)*ss(1.f,2.f,r)*ss(8.5f,4.f,r));auf(q,ton(1,1.f),.85f*ss(1.25f,.8f,r));auf(q,ton(2,.9f),.6f*strich(r-1.7f,.12f,.2f));return q;}
  if(m==1){if(p.y>12.f)return ramp({2,3,4},.25f+.6f*l,1.04f);Pkt q=ramp({1,2,3},.20f+.66f*l+.14f*maser(p.y*2,fabsf(w)*16,3),1.f);return q;}
  return ramp({1,2,3,4},.10f+.66f*l+.08f*maser(p.y,fabsf(p.x)*1.4f,8),1.f);}
// ---- Werkzeugbrett 64x16 (Reihe 3)
static Pkt brett(float x,float y){float ux=std::min(x,64-x);Pkt p;float mx=ux<16?ux:32-spg(x,16,16);if(ux>=16)mx=16+spg(x,16,16);
  {float g=maser(mx*.8f,y*.8f,21);float fy=pm(y-2.6f,5.9f);p=ramp({1,2,3},.47f+.07f*g+.07f*ss(1.2f,.4f,fy)-.08f*ss(4.6f,5.6f,fy));auf(p,ton(1,1),.65f*ss(.22f,.05f,std::min(fy,5.9f-fy))*(y>4));
   if(y<2.7f){p=ramp({2,3,4},.80f+.07f*g-.35f*ss(1.8f,2.6f,y)+.2f*ss(1.3f,.8f,y));auf(p,ton(1,1),.7f*ss(2.45f,2.65f,y));}
   else auf(p,ton(1,1),.35f*ss(4.2f,2.7f,y));
   if(ux<1.9f){auf(p,ramp({2,3},.62f+.1f*maser(y,ux,5)),.9f);auf(p,ton(1,1),.6f*ss(1.65f,1.85f,ux));}
   auf(p,ton(1,.95f),std::max({ss(.7f,.45f,ux),ss(.6f,.35f,y),ss(14.9f,15.3f,y)}));}
  auto ding=[&](float d,Pkt q,float sx=0){(void)sx;auf(p,ton(1,1),.92f*ss(.55f,.35f,d));auf(p,q,ss(.06f,-.10f,d));};
  auto schatt=[&](float d){auf(p,ton(1,1),.40f*ss(.9f,-.2f,d));};
  // Kerzenhalter unter der Kerze von Kachel 193 (Wandteile)
  {float a=ux-4.1f,sch=std::max(fabsf(a)-.62f,y-6.6f),te=hypotf(a,(y-3.0f)*2.2f)-2.1f,kn=hypotf(a,y-7.2f)-.95f;schatt(std::min({kapsel(a-.4f,y-.7f,0,2,0,7.2f,.8f),hypotf(a-.4f,(y-3.6f)*2.2f)-2.1f}));
    ding(sch,ramp({2,3,4},.75f-.7f*fabsf(a+.15f)));ding(kn,ramp({2,3,4},.75f-.35f*(y-7.2f)));ding(te,ramp({2,3,4},.80f-.45f*(y-3.0f)));if(y<2.6f){Pkt w=ramp({3,4},.95f-.5f*fabsf(a+.2f));auf(p,ton(1,1),.9f*ss(1.35f,1.15f,fabsf(a)));auf(p,w,ss(.98f,.8f,fabsf(a)));}}
  if(ux<16){float X=ux-12.2f; // Hammer, Kopf unten
    auto st=[&](float a,float b){return kapsel(a,b,0,3.4f,0,10,.62f);};auto ko=[&](float a,float b){return rund2(a,b-11.3f,2.9f-.25f*ss(.8f,2.f,fabsf(a))*0,1.55f,.45f);};
    schatt(std::min(st(X-.5f,y-.6f),ko(X-.5f,y-.6f)));Pkt h=ramp({5,7},.75f-1.1f*fabsf(X+.1f)+.15f*maser(y,X*2,3),1.05f);ding(st(X,y),h);
    Pkt k=ramp({2,3,4},.78f-.30f*(y-11.3f)-.25f*ss(1.7f,1.5f,fabsf(X))*0);auf(k,ton(2,.9f),.7f*strich(fabsf(X)-1.75f,.10f,.14f));ding(ko(X,y),k);auf(p,ton(1,1),.6f*ss(.3f,.15f,hypotf(X,y-4.1f)));}
  else{float X=spg(x,24,16);  // Zange, zwei gekreuzte Arme als Spiegelbild
    auto z=[&](float a,float b){float s=1e9f;for(int i=-1;i<=1;i+=2){float q=a*i;s=std::min({s,kapsel(q,b,4.6f,3.4f,3.3f,6.0f,.50f),kapsel(q,b,3.3f,6.0f,-1.7f,10.6f,.58f),kapsel(q,b,-1.7f,10.6f,-2.5f,12.2f,.62f),kapsel(q,b,-2.5f,12.2f,-.75f,13.9f,.5f)});}return s;};
    schatt(z(X,y-.7f));float e=.12f,nx=z(X+e,y)-z(X-e,y),ny=z(X,y+e)-z(X,y-e);(void)nx;ding(z(X,y),ramp({2,3,4},.70f-ny*1.4f));float r=hypotf(X,y-9.05f);ding(r-.85f,ramp({2,3,4},.8f-.4f*(y-9)));auf(p,ton(1,1),.7f*ss(.35f,.2f,r));}
  return p;}
// ---- Wassertrog 48x24 (Reihe 4: 1..4 Stein, 7 6 5 Wasser)
static Pkt trog(float x,float y){float ux=std::min(x,48-x),mx=ux<8?ux:8+(8-spg(x,16,16));if(ux>=8)mx=8+spg(x,8,16);Pkt p;
  float in=std::min(ux-4.6f,std::min(y-3.8f,17.0f-y));
  auto st=[&](float t,float k,int s){float n=fbm(mx*.8f,y*.9f,0,0,s)-.5f;Pkt q=ramp({1,2,3,4},t+.13f*n+.05f*(rau(mx*3,y*3,0,0,s+1)-.5f));auf(q,ton(1,.95f),.6f*ss(.32f,.1f,k));return q;};
  if(in>0){float w=sinf(y*1.5708f+.9f*sinf(mx*.785f)+.4f),b=ux<8?1.f:0.f;p=ramp({7,6},.36f+.50f*ss(0,3.6f,y-3.8f)+.09f*w,1.f);   // Kachel 1a3 (y 8..16) auch in den Spuelen: in y periodisch, ohne Einzelwelle
    if(y>=8)p=ton(6,.93f+.055f*w);   // nur Farbe 6: 5 und 7 sind im Dorf anders belegt
    auf(p,ton(5,1.f),.60f*strich(y-6.5f-.45f*cosf(mx*.785f),.13f,.16f)*ss(1.5f,.6f,fabsf(cosf(mx*.3927f+.4f))*1.6f));
    auf(p,ton(7,.6f),.75f*ss(1.5f,.0f,y-3.8f));auf(p,y<8?ton(5,1.f):ton(6,1.35f),.45f*strich(in-.55f,.10f,.14f)*std::max(b*ss(5.f,8.f,y),ss(16.f,16.4f,y)));auf(p,ton(1,.95f),ss(.35f,.12f,in));}
  else if(y<19.2f){float d=std::min(ux,y);float t=.74f+.24f*ss(1.6f,.9f,d)-.30f*ss(-.9f,-.2f,in);if(y>17.0f)t=.82f+.18f*ss(17.9f,17.5f,y)-.2f*ss(18.6f,19.1f,y);float k=y>4.2f&&ux<5?fabsf(y-10):ux>=8?8-0*mx:9;if(ux>=5)k=spg(x,8,16);p=st(t,k,41);if(ux<5&&y<5)auf(p,ton(1,.95f),.5f*ss(.3f,.08f,fabsf(ux-y*1.15f)*.7f));}
  else{float k=std::min(fabsf(spg(x,0,16)),9.f);p=st(.52f-.05f*(y-19.2f),k,43);auf(p,ton(1,.95f),.65f*ss(.35f,.05f,y-19.2f)+.75f*ss(21.2f,22.6f,y));}
  float ek=rund2(x-24,y-11.6f,23.9f,11.7f,1.6f);auf(p,ton(1,.95f),std::max(ss(-.75f,-.45f,ek),ss(22.6f,23.0f,y)));return p;}
// ---- Altar 64x32: Reihe 5, Kerzenflammen Reihe 6, Behang Reihe 7
static Pkt altar(float x,float y){float ux=std::min(x,64-x),X=x-32,ax=fabsf(X);Pkt p;bool r6=y<8&&ux>=8&&ux<16;
  auto holz=[&](float t,float h=1){Pkt q=ramp({1,2,3,4,6},t*.92f,h);if(!r6)return q;Pkt z=leer();z.g[1]=q.g[1];z.g[2]=.36f*q.g[2]+.65f*q.g[3]+.80f*q.g[4];z.g[3]=.42f*q.g[2]+.30f*q.g[3]+.38f*q.g[4];z.g[4]=q.g[6];return z;};auto du=[&]{return r6?ton(1,.95f):ton(1,.95f);};auto blau=[&](float h){return r6?ton(3,h):ton(7,h*.99f);};
  if(y>=24){float d=spg(x,16,16);float v=y-24;float f=.5f+.5f*cosf(d*2.3562f);p=ramp({7,6},.10f+.55f*f*ss(5.5f,1.f,v)+.35f*ss(1.6f,.7f,v),1.02f);auf(p,ton(1,.95f),.55f*ss(1.1f,.3f,v));
    float yb=5.0f+1.35f*fabsf(sinf(3.1416f*d/8*1.f+1.5708f)); float q=v-(yb-1.55f);  // Bogenborte
    if(q>-.3f){Pkt g=ramp({2,4},.95f-.35f*fabsf(q-.5f),1.08f);auf(g,ton(8,1),.4f*strich(q-.4f,.1f,.15f));auf(p,ton(1,.95f),.8f*ss(-.3f,0,q));auf(p,g,ss(0,.15f,q));if(q>.95f){auf(p,ramp({2,4},.9f-1.6f*fabsf(pm(d+.4f,.8f)-.4f)),1);auf(p,ton(1,.95f),.6f*strich(q-.98f,.05f,.12f));}auf(p,ton(1,.95f),ss(1.75f,1.95f,q));}
    float r=hypotf(d-0.f,v-2.9f);auf(p,ton(4,1.05f),.9f*ss(.75f,.5f,r));auf(p,ton(2,.9f),.6f*strich(r-.95f,.1f,.14f));
    auf(p,ton(1,.95f),std::max(ss(.75f,.5f,ux),ss(7.2f,7.5f,v)));return p;}
  float in=std::min(ux-4.6f,std::min(y-3.9f,17.2f-y));float mx=ux<8?ux:pm(ux,8);
  if(in>0){float n=rau(mx*2,y*4,16,0,55)-.5f;p=blau(1.f+.08f*n-.30f*ss(1.6f,0,y-3.9f)-.10f*ss(1.2f,0,in));
    auf(p,blau(1.45f),.8f*strich(in-1.35f,.13f,.14f));
    for(auto s:{std::pair<float,float>{19.5f,7.6f},{20.6f,14.0f},{7.6f,8.4f}}){float a=fabsf(ux-s.first),b=fabsf(y-s.second);auf(p,blau(1.6f),.85f*ss(.5f,.25f,a*b*3+(a+b)*.55f));}
    auf(p,du(),ss(.36f,.12f,in));}
  else{float d=std::min(ux,y);float g=maser(ux<5&&y>4&&y<17?y:mx,ux<5?ux:y,15,8);float t;
    if(y>17.2f&&y>17.2f+(4.6f-ux)*1.2f){t=y<20.8f?.74f+.10f*g+.22f*ss(18.6f,18.0f,y)-.15f*ss(20.2f,20.8f,y):.40f+.10f*g-.10f*(y-21);p=holz(t);auf(p,du(),.75f*strich(y-20.95f,.09f,.14f));}
    else{t=.60f+.10f*g+.26f*ss(1.7f,1.f,d)-.28f*ss(-1.1f,-.3f,in);p=holz(t);if(ux<4.6f&&y<4.2f)auf(p,du(),.55f*ss(.3f,.08f,fabsf(ux-y*1.15f)*.7f));}
    auf(p,du(),std::max({ss(.7f,.45f,ux),ss(.65f,.4f,y),ss(23.0f,23.4f,y)}));}
  if(y>17&&ax<8){float r=hypotf(ax*.8f,(y-20.3f)*1.1f);auf(p,du(),.9f*ss(3.0f,2.7f,r));auf(p,holz(.80f-.14f*(y-20)),ss(2.65f,2.45f,r));auf(p,ton(15,.95f),ss(1.55f,1.35f,r));auf(p,ton(14,1.05f),.8f*ss(.7f,.3f,hypotf(ax,y-19.7f)));auf(p,du(),.7f*strich(r-1.55f,.09f,.14f));}
  Pkt grund=p;
  if(ux>7&&ux<17){float K=ux-12;float a=fabsf(K); // Kerze im Messingfuss
    if(y>=8||a<4){auf(p,du(),.45f*ss(4.2f,3.0f,hypotf(a,(y-14.2f)*1.9f)));
      if(y>=8){float te=hypotf(a,(y-13.4f)*2.1f);auf(p,du(),ss(3.85f,3.6f,te));auf(p,holz(.72f-.17f*(y-13.4f)+.2f*ss(3.1f,2.9f,te)*ss(2.3f,2.6f,te)),ss(3.45f,3.2f,te));auf(p,holz(.35f),ss(2.2f,1.9f,te));}
      float sd=std::max(a-1.35f,std::max(7.6f-y,y-13.2f));auf(p,du(),ss(.5f,.3f,sd));Pkt wx=r6?ramp({6,4,8},.72f-.25f*a):ramp({4,6,8},.62f-.34f*a+.2f*(K<0?1:.8f));auf(p,wx,ss(.06f,-.1f,sd));
      if(r6){p=ton(1,0);p=grund;float fy=PH?2.7f-(6.4f-y)*(PH==1?1.14f:.90f):y-3.7f;float w=(PH==1?1.75f:PH==2?2.1f:1.95f)*sqrtf(cl((fy+3.5f)/3.6f,0,1))*sqrtf(cl((2.7f-fy)/2.0f,0,1));float f=a-w; // Kachel auch Wasserspeier in 34 und 54: nur Tropfenform
        auf(p,ton(6,1.05f),.45f*ss(4.0f,1.4f,hypotf(a,fy)));if(w>.02f){auf(p,ton(1,.95f),.55f*ss(.55f,.25f,f));auf(p,ton(7,1.05f),ss(.18f,-.05f,f));auf(p,ton(6,1.15f),ss(-.35f,-.65f,f));auf(p,ton(4,1.06f),ss(.95f,.55f,hypotf(a*1.15f,(fy-1.f)*.8f)));}
        auf(p,ton(1,.95f),ss(.34f,.2f,a)*ss(6.1f,6.5f,y));}}}
  if(ax<11&&y<18.5f){ // Kissen und Kristallkugel
    float dx=ax/9.6f,dy=(y-11.6f)/5.2f,k=powf(powf(dx,2.6f)+powf(fabsf(dy),2.6f),1/2.6f);auf(p,ton(1,.95f),.55f*ss(1.16f,.98f,hypotf(ax/9.8f,(y-12.8f)/5.2f)));
    auf(p,ton(1,.95f),ss(1.04f,1.01f,k));if(k<1){Pkt q=ramp({15,14},.10f+.55f*ss(.55f,.8f,k)*ss(1.f,.8f,k)*(dy>-.2f?1.f:.6f)-.0f,mixf(1.02f,.62f,ss(.75f,1.f,k)*ss(-.3f,1.f,dy)));float fa=fabsf(remainderf(atan2f(dx,dy),.62f));auf(q,ton(15,.62f),.55f*ss(.09f,.02f,fa)*ss(.5f,.75f,k));auf(q,ton(1,1),.55f*ss(.86f,.70f,hypotf(ax/7.2f,(y-10.2f)/4.8f))*(y>9));auf(p,q,ss(1.f,.965f,k));}
    float r=hypotf(X,y-7.0f)/6.1f;auf(p,ton(9,.95f),ss(1.03f,.99f,r));if(r<.97f){float z=sqrtf(1-r*r*.98f);float l=cl(.30f+.55f*z-.42f*(y-7)/6.1f,0,1.3f);Pkt q=ramp({9,10,11},.34f+.60f*l);
      float wi=sinf(ax*.95f+(y-7)*1.3f+2.2f*rau(ax*.35f,y*.35f,0,0,77));auf(q,ton(11,1.12f),.38f*ss(.45f,.95f,wi)*ss(.9f,.5f,r));auf(q,ton(11,1.25f),.75f*ss(.13f,.0f,fabsf(r-.83f))*ss(1.f,4.5f,y-7));
      auf(q,ton(13,1.f),.95f*ss(1.f,.75f,hypotf(ax/2.6f,(y-3.7f)/1.25f)));auf(q,ton(13,1.f),.35f*ss(1.f,.2f,hypotf(ax/3.6f,(y-7.6f)/3.0f)));auf(p,q,ss(.97f,.93f,r));}}
  return p;}
// ---- Podest: Quaderkante, Ecke, Stufen (Reihe 2)
static Pkt kante(float u,float v){v=pm(v,8);float k=std::min(v,8-v);float t=.80f+.16f*ss(1.9f,1.0f,u)-.16f*ss(5.6f,6.6f,u);Pkt p=stein2(t,u,v,k,101,8);auf(p,ton(4,.92f),.55f*strich(u-5.35f,.10f,.16f));auf(p,ton(1,.95f),std::max(ss(.8f,.5f,u),ss(7.1f,7.45f,u)));return p;}
static Pkt fuss(float v,float y){v=pm(v,8);float k=std::min(v,8-v);Pkt p;if(y<5.1f){p=stein2(.80f+.16f*ss(4.0f,4.7f,y)-.16f*ss(1.8f,.9f,y),v,y,k,102);}else{p=stein2(.46f-.05f*(y-5.1f),v,y,9,103);float q=fabsf(v-4);auf(p,ton(1,.95f),.7f*ss(.34f,.1f,q));auf(p,ton(1,.95f),.7f*ss(.35f,.08f,y-5.1f));}
  auf(p,ton(1,.95f),std::max(ss(.75f,.5f,y),ss(7.2f,7.5f,y)));return p;}
static Pkt podecke(float x,float y){float X=x>=32?40-x:x;bool wange=x>=32;
  if(y<8){Pkt p=kante(X,y);if(wange)auf(p,ton(1,.95f),ss(.8f,.5f,y));return p;}
  float Y=y-8;if(x>=8&&x<32)return fuss(x,Y);
  bool seite=Y<5.1f&&(8-X)*.70f>Y;Pkt p=seite?stein2(.80f+.16f*ss(1.9f,1.f,X),X,Y,9,101):fuss(X>4?X:4.6f+0*X,Y);
  if(!seite&&X<=4.6f){p=Y<5.1f?stein2(.80f+.16f*ss(4.0f,4.7f,Y),X,Y,9,102):stein2(.46f-.05f*(Y-5.1f),X,Y,9,103);if(Y>=5.1f)auf(p,ton(1,.95f),.7f*ss(.35f,.08f,Y-5.1f));auf(p,ton(1,.95f),ss(7.2f,7.5f,Y));}
  if(Y<5.1f){auf(p,ton(1,.95f),.6f*ss(.34f,.1f,fabsf((8-X)*.70f-Y)*.8f));auf(p,ton(1,.95f),ss(.75f,.5f,hypotf(8-X,Y)));}
  float e=std::max(2.2f-X,0.f),f=std::max(Y-5.6f,0.f);auf(p,ton(1,.95f),std::max(ss(.8f,.5f,X),ss(1.6f,1.9f,hypotf(e,f))));return p;}
static Pkt stufe(float x,float y){float v=pm(y,4);float n=fbm(x/2,y*.5f,4,4,111)-.5f,m=rau(x*4,y*4,32,32,112)-.5f;Pkt p;
  if(v<2.5f)p=ramp({3,4,5},.44f+.38f*ss(1.7f,2.1f,v)-.40f*ss(.7f,.0f,v)+.14f*n+.06f*m);else p=ramp({1,2,3},.72f-.14f*(v-2.5f)+.12f*n);
  auf(p,ton(1,.95f),std::max(.55f*strich(v-2.5f,.07f,.14f),.85f*ss(3.5f,3.8f,v)));return p;}
static Pkt randfliese(float x,float y){float n=fbm(x,y,8,8,121)-.5f;float a=fabsf(x-3.5f),b=fabsf(y-3.5f),d=std::max(a,b);Pkt p=ramp({2,3,4,5},.62f+.16f*n+.22f*(y<1.2f)*ss(.3f,.6f,y)-.18f*ss(5.6f,6.6f,y));
  if(d<2.55f){p=ton(7,1.02f+.10f*n);auf(p,ton(1,1),.40f*ss(1.0f,2.4f,3.5f-y));float r=a+b;auf(p,ton(6,.9f),.75f*strich(r-1.75f,.16f,.14f));auf(p,ton(6,1.f),.85f*ss(.75f,.5f,r));}
  auf(p,ton(1,.95f),.75f*strich(d-2.6f,.10f,.14f));auf(p,ton(1,.95f),std::max({ss(3.2f,3.45f,a),ss(7.0f,7.3f,y),ss(.22f,.05f,y)}));return p;}
// ---- Bruchsteinboden 16x16 (Reihe 4: 9 a b c)
static Pkt steinboden(float x,float y){static const float P[][2]={{2.6f,2.4f},{8.3f,1.6f},{13.6f,3.4f},{5.0f,7.4f},{10.8f,7.8f},{.2f,9.4f},{6.6f,12.8f},{12.6f,12.6f},{1.6f,14.6f}};
  float w1=1.1f*(rau(x/2,y/2,8,8,131)-.5f),w2=1.1f*(rau(x/2,y/2,8,8,132)-.5f);float d1=99,d2=99,ax=0,ay=0,bx=0,by=0;int id=0;for(int i=0;i<9;i++)for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){float a=x+w1-P[i][0]-16*j,b=y+w2-P[i][1]-16*k,d=hypotf(a,b);if(d<d1){d2=d1;bx=ax;by=ay;d1=d;id=i;ax=a;ay=b;}else if(d<d2){d2=d;bx=a;by=b;}}
  float L=hypotf(ax-bx,ay-by),k=(d2*d2-d1*d1)/(2*L);float ny=(by-ay)/L; // Kante zum Nachbarn: ny>0 = Nachbar liegt oben
  float n=fbm(x/2,y/2,8,8,133)-.5f,m=rau(x*3,y*3,48,48,134)-.5f;float ka=ss(1.35f,.55f,k);
  Pkt p=ramp({9,10,11,12},.60f+.16f*(hsh(id,5,135)-.5f)+.20f*n+.05f*m+.24f*ka*cl(ny,-1,1)*(ny>0?1.f:1.1f),1.f);
  float ri=fabsf(rau(x/2,y/2,8,8,136)-.5f);auf(p,ton(10,.9f),.4f*ss(.022f,.005f,ri)*ss(.5f,.65f,rau(x/4,y/4,4,4,137)));
  auf(p,ton(9,.95f),.92f*ss(.48f,.20f,k));return p;}
int main(int,char**a){
  Moebel A{amboss,ambossf,16,15.6f};A.kipp=.92f;Moebel S{stumpf,stumpff,8,9.9f};S.kipp=.92f;Moebel T{btisch,btischf,16,18.6f};T.kipp=.92f;T.schatten=.42f;
  std::vector<Bild>B={{"la_vorhang",2,4,vorhang},{"la_seite",1,1,rahmenseite},{"la_ecke",1,1,rahmenecke},{"la_samt",1,1,samt},{"la_filz",1,1,filz},{"la_theke",2,3,theke},
   {"la_esse",6,8,esse},{"la_amboss",4,3,aus(rendere(A,4,3))},{"la_stumpf",2,2,aus(rendere(S,2,2))},{"la_btisch",4,4,aus(rendere(T,4,4))},{"la_brett",8,2,brett},{"la_trog",6,3,trog},
   {"la_altar",8,4,altar},{"la_altarb",8,4,phase<1,altar>},{"la_altarc",8,4,phase<2,altar>},{"la_esseb",6,8,phase<1,esse>},{"la_essec",6,8,phase<2,esse>},{"la_podecke",5,2,podecke},{"la_stufe",1,1,stufe},{"la_rand",1,1,randfliese},{"la_stein",2,2,steinboden}};
  schreibe(B,a[1]);}
