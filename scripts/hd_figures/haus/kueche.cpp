// Kueche und Sonderteile: Bruchstein, Randfliese, Herd, Wasserbecken, Feuerschalen, Wandecken, Schraegen, Grube, Treppe, Gelaender, Risse, Kaefig
#define main flaechen_main
#include "flaechen.cpp"
#undef main
// ---- Bruchsteinboden 16x16 periodisch (Reihe 6: 9 Fuge, a b c)
struct St{float x,y;};
static const St STEIN[]={{3.0f,2.6f},{9.4f,1.4f},{14.6f,5.2f},{7.9f,6.9f},{1.9f,9.0f},{12.0f,11.6f},{6.3f,12.6f}};
static Pkt bruch(float x,float y){
  x=fmodf(x+160,16);y=fmodf(y+160,16);float wx=x+.9f*(rau(x*.5f,y*.5f,8,8,61)-.5f),wy=y+.9f*(rau(x*.5f,y*.5f,8,8,62)-.5f);
  float b=1e9f;int bi=0;St c{0,0};for(int i=0;i<7;i++)for(int a=-1;a<=1;a++)for(int e=-1;e<=1;e++){float dx=wx-STEIN[i].x-16*a,dy=wy-STEIN[i].y-16*e,d=dx*dx+dy*dy;if(d<b){b=d;bi=i;c={STEIN[i].x+16*a,STEIN[i].y+16*e};}}
  float r=9;V n{0,0,0};for(int i=0;i<7;i++)for(int a=-1;a<=1;a++)for(int e=-1;e<=1;e++){St o{STEIN[i].x+16*a,STEIN[i].y+16*e};float vx=o.x-c.x,vy=o.y-c.y,l=hypotf(vx,vy);if(l<.01f)continue;float d=l*.5f-((wx-c.x)*vx+(wy-c.y)*vy)/l;float k=ss(1.1f,0.f,d-r);if(d<r){n=V{mixf(n.x,vx/l,k),mixf(n.y,vy/l,k),0};}r=smin(r,d,1.0f);}
  float t=.56f+.16f*(hsh(bi,3,9)-.5f)+.20f*(fbm(x*.5f,y*.5f,8,8,63)-.5f)+.10f*(rau(x*2,y*2,32,32,64)-.5f);
  float fase=ss(1.25f,.45f,r);t+=fase*(-.26f*n.y-.12f*n.x);t-=.05f*ss(0,3,(wy-c.y));
  Pkt p=ramp({10,11,12},t,1.f);
  float ri=fabsf(rau(x*.5f,y*.5f,8,8,66)-.5f);auf(p,ton(10,1.f),.35f*ss(.022f,.006f,ri)*ss(.5f,.65f,rau(x*.25f,y*.25f,4,4,67)));
  auf(p,ramp({9,10},.80f,.97f),.90f*ss(.32f,.10f,r));return p;}
// ---- Randfliese 8x8 (Reihe 2: 2 3 4)
static Pkt fliese(float x,float y,int A=2,int M=3,int H=4,int K=3){float a=x-4,b=y-4,d=-rund2(a,b,3.8f,3.8f,.5f);float g=fbm(x,y,8,8,71)-.5f;
  float t=.55f+.22f*g+.07f*(rau(x*4,y*4,32,32,72)-.5f);float o=-(b/(fabsf(a)+fabsf(b)+.2f))*ss(-.6f,.6f,fabsf(b)-fabsf(a));
  t+=.32f*o*ss(.9f,.25f,d);Pkt p=ramp({A,M,H},t);
  float in=-rund2(a,b,2.45f,2.45f,.35f);if(K==7)auf(p,ton(7,1.02f+.3f*g-.10f*ss(.8f,.1f,in+.3f*b)),ss(-.1f,.1f,in));auf(p,ton(A,.88f),.75f*strich(in,.13f,.13f));auf(p,ton(H,1.03f),.45f*strich(in+.27f,.08f,.12f)*ss(0,1.5f,b));
  float r=fabsf(a)+fabsf(b);auf(p,ramp({A,K},.35f+.3f*g),.75f*ss(1.45f,1.25f,r));auf(p,ton(H,1.f),.5f*strich(r-1.4f,.07f,.12f)*ss(0,.8f,b));
  auf(p,ton(A,.62f),.95f*ss(.22f,.04f,d));return p;}
// ---- Herd 48x24: Platte Reihe 3 (1 2 3 4, 5 6 7), Sockel Reihe 2 (1, 6 hell, 7 Ziegel)
static void niete(Pkt&p,float X,float Y,float r,int dk,int hl){float d=hypotf(X,Y);auf(p,ton(dk,.9f),.75f*ss(r+.28f,r,d));auf(p,ramp({dk,hl},.60f-.35f*Y/r),ss(r,r-.18f,d));auf(p,ton(hl,1.05f),.8f*ss(r*.45f,r*.15f,hypotf(X,Y+r*.35f)));}
static Pkt herd(float x,float y){
  float X=fabsf(x-24),ux=24-X;Pkt p;
  if(y<16){float yv=std::min(y,16-y),d=std::min(ux,yv);{float a=std::max(1.6f-ux,0.f),b=std::max(1.6f-yv,0.f);if(a>0&&b>0)d=1.6f-hypotf(a,b);}
    float n=.5f*(rau(X*.35f,yv*5,0,0,81)-.5f)+.5f*(fbm(X*.4f,yv*.4f,0,0,82)-.5f);
    p=ramp({2,3,4},.31f+.16f*n);auf(p,ramp({3,4},.45f),.70f*ss(1.45f,.9f,d)*ss(.4f,.7f,d));auf(p,ton(5,1.1f),.10f);auf(p,ton(2,.95f),.55f*strich(d-1.75f,.10f,.16f));
    niete(p,ux-3.6f,yv-3.6f,.62f,2,4);niete(p,ux-12.2f,yv-3.6f,.62f,2,4);
    // Topf
    float py=y-7.9f,r=hypotf(X,py*1.04f);
    if(ux>15.5f){auf(p,ton(1,.95f),.60f*ss(8.4f,5.6f,hypotf(X,(y-9.3f)*1.05f))*ss(15.9f,15.2f,y));
      float gl=strich(hypotf(X,(y-8.6f)*1.02f)-6.75f,.28f,.35f)*ss(-1,3,y-9);auf(p,ramp({5,7,6},.75f),.55f*gl);
      float hk=fabsf(rund2(X-6.5f,py+.3f,1.25f,1.5f,1.0f));auf(p,ton(1,.95f),ss(.62f,.45f,hk));auf(p,ramp({2,3},.35f),.9f*ss(.26f,.10f,hk));
      if(r<6.6f){Pkt q=ramp({1,2,3},.42f-.34f*py/6.4f+.05f*(rau(X*3,y*3,0,0,83)-.5f));                         // Rand
        auf(q,ton(3,1.12f),.7f*strich(r-5.75f,.16f,.2f)*ss(1.5f,-3.5f,py));
        float in=ss(5.15f,4.95f,r);Pkt s=ramp({1,5,7},.62f+.14f*py/5+.20f*(fbm(X*.8f,y*.8f,0,0,84)-.5f),1.f);           // Eintopf
        auf(s,ton(1,.9f),.75f*ss(3.4f,5.0f,hypotf(X,(py-1.1f)*1.02f)));
        auf(s,ton(7,1.f),.45f*ss(.55f,.75f,rau(X*2.1f+3,py*2.1f+9,0,0,86)));auf(s,ton(6,.9f),.55f*ss(.80f,.92f,rau(X*2.7f+1,py*2.7f+5,0,0,87)));
        auf(s,ton(4,1.f),.22f*strich(hypotf(X,(py-.6f)*1.1f)-3.9f,.10f,.2f)*ss(1.f,-1.5f,py));
        auf(q,s,in);auf(q,ton(1,.8f),.75f*strich(r-5.05f,.13f,.14f));auf(q,ton(1,.95f),.95f*ss(6.2f,6.45f,r));auf(p,q,ss(6.6f,6.5f,r));}
      {float w=py>.2f?1.25f*sqrtf(cl(1-(py-1.5f)*(py-1.5f)/1.9f,0,1)):.52f;w=std::max(w,py<1.6f&&py>-6.9f?.52f:0.f);if(w>0&&py>-6.9f){auf(p,ton(1,.9f),.5f*ss(w+.75f,w,X)*ss(3.4f,2.4f,py));Pkt q=ramp({5,7,6},.52f+.10f*maser(y,X*2,88)-.25f*X/w);auf(q,ton(8,1.f),.18f*ss(.3f,.0f,X));if(py>.3f)auf(q,ton(5,.8f),.5f*ss(.9f,.3f,hypotf(X,py-1.6f)));auf(q,ton(1,.95f),.85f*ss(w-.22f,w-.05f,X));auf(p,q,ss(w+.02f,w-.05f,X)*ss(-6.9f,-6.7f,py));}}}
    auf(p,ton(1,.95f),.95f*ss(.48f,.26f,d));}
  else{float v=y-16,xx=ux<8?ux:fmodf(ux,8);if(ux>=16&&ux<=24)xx=ux-16;                       // Sockel: Mittelkachel alle 8 Punkte
    float yy=v-1.35f;int r=(int)floorf(yy/2.05f);float fy=yy-r*2.05f;
    if(yy<0){p=ramp({1,6},.50f+.25f*ss(.7f,.1f,v));auf(p,ton(1,.95f),.9f*ss(1.0f,1.3f,v));}
    else if(r<3){float k=r&1?fabsf(xx-4):std::min(xx,8-xx);float g=fbm(xx,y*.9f,8,0,85+r)-.5f;p=ramp({1,7,6},.60f+.18f*g+.14f*ss(.7f,.3f,fy)-.12f*ss(1.3f,1.85f,fy)-.06f*r);
      float rnd=std::max(ss(.34f,.12f,k),ss(.28f,.10f,std::min(fy,2.05f-fy)));auf(p,ton(1,1.f),.85f*rnd);auf(p,ton(1,.9f),.45f*ss(1.1f,0.f,yy));auf(p,ton(1,.95f),.95f*ss(.5f,.28f,ux));auf(p,ton(1,.95f),.9f*ss(5.85f,6.1f,yy));}
    else{p=frei();schattig(p,1,.75f*ss(8.2f,7.2f,v)*ss(0,1.2f,ux));}}
  return p;}
// ---- Wasserbecken: Reihe 4 (1 2 3 4 Holz, 5 6 Wasser, 7 weiss). Mitte alle 8 Punkte gleich, seitlich gespiegelt
static Pkt becken(float x,float y,float W,float H,int tief=5){
  float ux=std::min(x,W-x),ex=ux<8?ux:12-fabsf(remainderf(ux-4,8));float fuss=H-2.4f,front=H-5.6f;Pkt p;
  float da=-rund2(x-W*.5f,y-fuss*.5f,W*.5f-.02f,fuss*.5f-.02f,1.2f);
  if(y>fuss||da<0){p=frei();float s=.72f*ss(H-.1f,fuss,y)*ss(0,1.6f,ux);if(y<fuss)s=.25f;schattig(p,1,s);
    float b=fabsf(ux-2.9f);if(y>fuss-.3f&&b<1.5f&&y<H-.5f){p=ramp({1,2,3},.62f-.4f*b/1.5f-.2f*ss(fuss+.8f,fuss,y));auf(p,ton(1,.95f),.95f*std::max(ss(1.1f,1.35f,b),ss(H-1.0f,H-.7f,y)));}return p;}
  float ix=ux-4.6f,iy=y>H-8?front-2.4f-y:y-4.4f,in=y>H-8?std::min(ix,iy):std::min(ix,y-4.4f);{float a=1.1f-ix,b=1.1f-iy;if(a>0&&b>0)in=1.1f-hypotf(a,b);}      // Innenkante
  if(y>front){float v=y-front,g=maser(ex*.9f,v*1.2f,91);p=ramp({1,2,3,4},.52f+.10f*g-.10f*ss(1.5f,3.4f,v));auf(p,ton(1,1.f),.75f*ss(.75f,.05f,v));   // Vorderseite
    float f=fabsf(v-2.05f);auf(p,ton(1,1.f),.55f*ss(.18f,.05f,f));if(ux<5)niete(p,ux-2.9f,v-1.2f,.42f,1,4);}
  else if(in<0){bool waag=iy<ix;float g=waag?maser(ex,y*1.1f,92):maser(y,ux*1.1f,93,8);float l=waag?(y<8?y-.4f:front-y):ux-.4f;   // Rand
    p=ramp({2,3,4},.62f+.17f*g);auf(p,ton(4,1.12f),.60f*ss(1.15f,.55f,waag&&y>8?9.f:l));if(y>8&&waag)auf(p,ton(4,1.12f),.55f*ss(1.0f,.4f,y-front+2.4f)*ss(.2f,.4f,y-front+2.4f));
    auf(p,ton(2,.9f),.40f*ss(-.7f,-.1f,in));float m=fabsf(ix-iy)*.707f;if(in>-4.5f&&ux<5.2f)auf(p,ton(1,1.f),.55f*ss(.24f,.08f,m));}
  else{float fy=fmodf(y,8),mx=4-fabsf(remainderf(ux-4,8));if(ux<8)mx=8-ux;                           // Wasser
    float t=.10f+.62f*ss(.6f,3.2f,in-1.6f*ss(8.f,5.5f,y));p=ramp({tief,6},t+.31f,1.0f);
    float w=y+.55f*sinf(mx*.785f+.6f);float ca=0;for(float c:{2.6f,6.3f}){bool l=c<4;float q=remainderf(y-c+(l?.10f:-.06f)*(mx-2)*(mx-2)*.5f,8);ca=std::max(ca,ss(.24f,.05f,fabsf(q))*(l?ss(.6f,1.8f,mx):.7f*ss(2.6f,1.2f,mx)));}(void)w;(void)fy;
    auf(p,ton(8,1.f),.24f*ca*ss(.9f,2.0f,in));
    auf(p,ton(1,.95f),.80f*ss(.75f,.2f,in));auf(p,ton(8,1.f),.40f*strich(in-1.05f,.10f,.14f)*(y>8&&iy<ix?1.f:.45f));}
  auf(p,ton(1,.92f),.88f*strich(in,.15f,.14f)*(y<front?1:0));auf(p,ton(1,.92f),.95f*ss(.46f,.24f,da));return p;}
// ---- Feuerschalen, Reihe 3 (1 2 3 4 Eisen, 5 7 6 8 Glut). ph = Phase der Glut
static Pkt glut(float X,float y,float k){ // Kohlen und Flammen
  float b=9,b2=9;int bi=0;for(int j=-1;j<=9;j++)for(int i=0;i<=6;i++){float px=i*1.5f+(j&1?.75f:0)+.5f*(hsh(i,j,101)-.5f),py=j*1.25f+.4f*(hsh(i,j,102)-.5f);float d=hypotf(X-px,y-py);if(d<b){b2=b;b=d;bi=i+9*j;}else b2=std::min(b2,d);}
  float e=ss(.05f,.40f,b2-b);float h=.42f+.42f*k-.10f*e+.25f*(hsh(bi+20,3,103)-.5f);Pkt p=ramp({1,5,7,6,8},h);auf(p,ton(5,.85f),.45f*e*ss(.62f,.3f,h));return p;}
static float kast(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
static float ringt(V p,float y,float R,float r){return hypotf(hypotf(p.x,p.z)-R,p.y-y)-r;}
static float scheibe(V p,float r,float y0,float y1,float k){float d=hypotf(p.x,p.z)-r+k,h=fabsf(p.y-(y0+y1)*.5f)-(y1-y0)*.5f+k;return std::min(std::max(d,h),0.f)+hypotf(std::max(d,0.f),std::max(h,0.f))-k;}
// Becken: Hoehe o oben, Tiefe t, Radius R
static void beckenrund(Tr&t,V p,float o,float tief,float R){float r=hypotf(p.x,p.z),q=cl((o-p.y)/tief,0,1),w=R*(.42f+.58f*sqrtf(1-q*q*.96f));float d=std::max((r-w)*.8f,std::max(p.y-o,o-tief-p.y));
  d=std::max(d,-std::max(r-R+1.1f,o-1.9f-p.y));u(t,d,1);u(t,ringt(p,o-.1f,R-.35f,.62f),2);u(t,std::max(fabsf(p.y-(o-tief*.45f))-.42f,fabsf(r-w)-.32f),4);
  float a=atan2f(fabsf(p.x),p.z);(void)a;float hk=o-1.8f+.55f*sinf(fabsf(p.x)*2.6f+.8f)*sinf(p.z*2.5f+.4f)+.5f*(1-r/R);u(t,std::max((p.y-hk)*.55f,std::max(r-R+1.0f,o-3.2f-p.y)),3);}
static Pkt metall(int m,V p,V n,float l,float gl,float o,float R){float g=.07f*(fbm(fabsf(p.x)*1.3f,(p.y+p.z)*1.3f,0,0,105)-.5f);Pkt q;
  if(m==3){float h=.30f+.50f*(p.y-(o-1.9f))-.28f*powf(hypotf(p.x,p.z)/R,2)+.4f*(rau(fabsf(p.x)*1.4f,p.z*1.4f,0,0,107)-.5f);q=ramp({1,5,7,6},h+.18f);return q;}
  if(m==5){q=ramp({1,2,3,4},.10f+.62f*l+g);auf(q,ramp({1,5,7},l),.18f);return q;}                          // Steinplatte
  q=ramp({1,2,3,4},.02f+.56f*l+g);auf(q,ramp({1,5,7,4},.02f+.66f*l+g),m==2?.62f:m==4?.75f:.40f);auf(q,ton(8,1.f),.55f*gl);
  float in=ss(R+.2f,R-1.5f,hypotf(p.x,p.z))*ss(o-2.6f,o-.4f,p.y);auf(q,ton(6,1.f),.55f*in);return q;}
static float zunge(float X,float y,float cx,float fuss,float hoch,float br){float t=(fuss-y)/hoch;if(t>1)return 0;if(t<0)return cl(1-hypotf((X-cx)/br,(y-fuss)/(br*.7f)),0,1);return cl(1-fabsf(X-cx-(cx>0?.30f:0.f)*br*sinf(t*4.6f+cx))/(br*powf(1-t,.85f)*(1+.5f*t)+.02f),0,1);}
static void flamme(Pkt&p,float X,float y,float cy,int ph=0){ // ph = Phase 0..2: die Zungen wachsen und fallen gegeneinander
  static const float M[3]={7.2f,6.2f,7.8f},S[3]={4.8f,5.9f,3.9f},R[3]={2.6f,1.9f,3.4f};
  float f=std::max(zunge(X,y,0,cy+1.2f,M[ph],2.5f),std::max(zunge(X,y,2.5f,cy+1.5f,S[ph],1.6f),.8f*zunge(X,y,4.2f,cy+.8f,R[ph],1.0f)));
  auf(p,ton(6,1.f),.22f*ss(6.5f,1.5f,hypotf(X,(y-cy)*1.3f)));if(f>0){Pkt q=ramp({5,7,6,6,8},.10f+f*.88f+.08f*ss(cy-4,cy+1,y));auf(p,q,ss(.0f,.16f,f)*.97f);}}
static Tr fackel3(V p){Tr t{1e9f,0};u(t,kast(p,{0,1.1f,0},{7.35f,1.1f,6.7f},.45f),5);u(t,scheibe(p,5.0f,2.0f,3.2f,.5f),1);u(t,ringt(p,3.1f,3.6f,.5f),2);
  u(t,kegel(p,{0,3,0},{0,8,0},2.5f,1.25f),1);u(t,kegel(p,{0,8,0},{0,21,0},1.25f,1.45f),1);u(t,ell(p-V{0,12.5f,0},{2.3f,1.2f,2.3f}),2);beckenrund(t,p,29.5f,9.f,7.1f);return t;}
static Tr schale3(V p){Tr t{1e9f,0};beckenrund(t,p,9.2f,6.6f,7.1f);V s{fabsf(p.x),p.y,p.z};u(t,kegel(s,{4.3f,4.5f,3.2f},{5.8f,.7f,4.6f},.95f,.75f),2);u(t,kegel(s,{4.3f,4.5f,-3.f},{5.6f,.7f,-4.f},.9f,.7f),2);return t;}
// ---- Wand: innere Ecke des Winkelraums und 45-Grad-Schraege
static Pkt eckein(float x,float y){float X=32-x;bool h=y>X;float u=h?y:X;Pkt p=wand(u,h?x:y);float d=fabsf(X-y)*.707f;
  if(u<24)auf(p,ton(u<8?10:u<15.2f?11:9,.95f),(u>=8&&u<15.2f?.65f:.8f)*ss(.42f,.14f,d));return p;}
static Pkt schraeg(float x,float y){ // 8x40, y ab Raumzeile 36: u waechst nach rechts unten
  float u=x+y-8,v=x-y+8;if(u<0){Pkt p=ton(9,1.f);return p;}
  if(u>32)return dielen(x+8,y-32);Pkt p=wand(u,v);if(y<32&&u>24){p.g[11]+=p.g[14];p.g[14]=0;}return p;}
// ---- Risse. Strecken mit Breite, ausgefranst
struct Z{float x0,y0,x1,y1,b0,b1;};
static float zug(float x,float y,const Z*z,int n,float g){float a=0;x+=.9f*(rau(x*1.1f,y*1.1f,0,0,121)-.5f);y+=.9f*(rau(x*1.1f,y*1.1f,0,0,122)-.5f);
  for(int i=0;i<n;i++){float vx=z[i].x1-z[i].x0,vy=z[i].y1-z[i].y0,t=cl(((x-z[i].x0)*vx+(y-z[i].y0)*vy)/(vx*vx+vy*vy),0,1);float d=hypotf(x-z[i].x0-vx*t,y-z[i].y0-vy*t),b=mixf(z[i].b0,z[i].b1,t)*g;a=std::max(a,ss(b+.14f,b-.10f,d)*ss(.02f,.12f,b));}return a;}
static void risse(Pkt&p,float x,float y,const Z*z,int n,float lx,float ly){
  float hof=zug(x,y,z,n,2.3f);auf(p,ton(11,1.f),.42f*hof);float l=zug(x+lx,y+ly,z,n,1.05f);auf(p,ton(13,1.08f),.70f*l);auf(p,ton(9,.85f),.97f*zug(x,y,z,n,1.f));}
static const Z RV[]={{8,16,8.3f,12.0f,1.15f,.9f},{8.3f,12,6.2f,9.2f,.9f,.65f},{6.2f,9.2f,7.4f,6.0f,.65f,.42f},{7.4f,6,5.2f,2.6f,.42f,.12f},{8.3f,12,12.4f,9.6f,.7f,.45f},{12.4f,9.6f,13.0f,5.6f,.45f,.12f},
 {8,16,10.2f,19.2f,1.15f,.9f},{10.2f,19.2f,6.2f,22.8f,.9f,.65f},{6.2f,22.8f,7.4f,26,.65f,.42f},{7.4f,26,5.2f,29.4f,.42f,.12f},{10.2f,19.2f,12.4f,22.4f,.7f,.45f},{12.4f,22.4f,13,26.4f,.45f,.12f},
 {8,16,3.6f,14.6f,.8f,.5f},{3.6f,14.6f,.9f,16.8f,.5f,.1f},{9,17,14.2f,15.4f,.8f,.5f},{14.2f,15.4f,18.6f,17.0f,.5f,.1f}};
static Pkt rissv(float x,float y){float u=24-x;bool sp=y<8||y>24;float Y=sp&&y>16?32-y:y;float v=y+8;Pkt p=wand(u,sp?Y+8:v);risse(p,x,Y,RV,16,.32f,.0f);return p;}
static const Z RH[]={{8.2f,.6f,8.6f,4.2f,.2f,.75f},{8.6f,4.2f,7.4f,7.4f,.75f,.95f},{7.4f,7.4f,9.6f,10.6f,.95f,.6f},{9.6f,10.6f,8.9f,14.4f,.6f,.1f},{7.4f,7.4f,3.6f,9.4f,.75f,.45f},{3.6f,9.4f,2.2f,13,.45f,.1f},{8.6f,4.2f,12.2f,5.8f,.6f,.4f},{12.2f,5.8f,13.6f,9.8f,.4f,.1f},{8.4f,4.2f,4.4f,3.2f,.45f,.1f}};
static Pkt rissh(float x,float y){Pkt p=wand(24-y,x+8);risse(p,x,y,RH,9,0,.32f);return p;} // Raum 106 x 47, y 59: u ab unten
// ---- Grube: Ziegelschichten (Reihe 2: 9 a). u von aussen, v laengs. Fugen wie im Spiel, damit alle Kacheln zusammenpassen
static Pkt schicht(float u,float v,int s,const std::vector<St>&F){static const float G[]={-.0f,3.5f,6.5f,9.5f,11.5f,13.5f,15.5f,17.5f,19.5f,21.5f,23.5f,25.5f};
  int i=0;while(i<10&&u>=G[i+1])i++;float h=G[i+1]-G[i],f=u-G[i];float uu=u>=8?8+fmodf(u-8,8):u;float g=fbm(v*.75f,uu*1.4f,6,0,131+s)-.5f;
  float t=.90f+.26f*g-.10f*ss(8,0,u)*0;t+=.10f*ss(.75f,.3f,f)-.24f*ss(h-.9f,h-.15f,f);Pkt p=ramp({9,10,11},.46f*t+.02f*ss(8,2,u));
  auf(p,ton(9,.85f),.92f*ss(.36f,.12f,std::min(i?f:9.f,h-f)));if(!i)auf(p,ton(9,.85f),.95f*ss(.62f,.35f,u));
  for(auto&q:F){if(fabsf(G[i]-q.x)<.6f)auf(p,ton(9,.85f),.85f*ss(.34f,.12f,fabsf(remainderf(v-q.y,8))));}return p;}
static Pkt grubeck(float x,float y){bool h=y<x;float u=h?y:x,v=h?x:y;static const std::vector<St> FH{{3.5f,.5f},{11.5f,4.5f},{13.5f,7.5f},{17.5f,.5f},{19.5f,4.5f},{21.5f,7.5f}},FV{{3.5f,7.5f},{6.5f,4.5f},{11.5f,3.5f},{15.5f,4.5f},{13.5f,7.5f}};
  Pkt p=schicht(u,v,h?0:1,h?FH:FV);if(h&&(u<3.5f||(u>=6.5f&&u<9.5f))&&fabsf(v-16.5f)<1)auf(p,ton(9,.85f),.85f*ss(.34f,.12f,fabsf(v-16.5f)));if((int)(x/8)==(int)(y/8))auf(p,ton(9,.9f),.75f*ss(.40f,.14f,fabsf(x-y)*.707f));return p;}
static Pkt grubinn(float X,float Y){float x=24-X,y=24-Y;bool h=y>x;float u=h?y:x,v=h?x:y;static const std::vector<St> FH{{3.5f,.5f},{9.5f,.5f},{11.5f,4.5f},{13.5f,7.5f},{17.5f,.5f},{19.5f,4.5f},{21.5f,7.5f}},FV{{3.5f,7.5f},{6.5f,4.5f},{11.5f,3.5f},{15.5f,4.5f},{19.5f,3.5f}}; // vorspringende Ecke, wie in Raum 55
  Pkt p=schicht(u,v,h?0:1,h?FH:FV);auf(p,ton(11,1.f),.45f*ss(.75f,.35f,fabsf(x-y)*.707f)*(u>.8f));auf(p,ton(9,.9f),.75f*ss(.30f,.10f,fabsf(x-y)*.707f));return p;}
static Pkt grubh(float x,float y){static const std::vector<St> F{{9.5f,.5f},{11.5f,4.5f},{13.5f,7.5f}};return schicht(y+8,x,0,F);}
static Pkt grubv(float x,float y){static const std::vector<St> F{{6.5f,4.5f},{11.5f,3.5f},{15.5f,4.5f}};return schicht(x+8,y,1,F);}
// ---- Treppe 32x32: unten oben, oben tief (Reihe 2: 9 a b c d)
static Pkt treppe(float x,float y){float X=fabsf(x-16);Pkt p;static const float S[]={0.f,5.5f,10.5f,15.5f,21.5f,31.6f};
  if(X<8.4f){int i=0;while(i<4&&y>=S[i+1])i++;float h=S[i+1]-S[i],f=y-S[i],g=maser(X*.8f,y*1.1f,141+i);p=ramp({9,10,11,12,13},.36f+.075f*i+.09f*g-.13f*ss(h*.5f,h,f));
    auf(p,ramp({11,12,13},.25f+.16f*i),.80f*ss(1.15f,.8f,f)*ss(.3f,.5f,f));auf(p,ton(10,.8f),.6f*strich(f-1.35f,.10f,.16f));if(i==4)auf(p,ton(9,.9f),.55f*strich(f-5.6f,.10f,.14f));
    auf(p,ton(9,.9f),.95f*std::max(ss(.40f,.2f,f),ss(.42f,.2f,h-f)));auf(p,ton(9,.9f),.55f*ss(6.4f,8.2f,X));niete(p,X-6.2f,f-h*.5f-.3f,.32f,9,13);}
  if(X>=7.7f){float l=16-3.1f+2.5f*ss(0,27,y),q=(X-8)/(l-8.4f);if(X>l){p=ton(9,.95f);return p;}
    float g=maser(y,X*1.2f,147);p=ramp({10,11,12,13},.40f+.012f*y+.12f*g-.45f*(q-.45f)*(q-.45f));auf(p,ton(13,1.f),.40f*strich(q-.25f,.09f,.12f));
    if(y>25.6f){float v=y-25.6f;p=ramp({10,11,12,13},v<2.4f?.88f+.08f*g:.56f+.12f*g-.05f*v);auf(p,ton(9,.9f),.75f*strich(v-2.45f,.14f,.14f));auf(p,ton(9,.9f),.85f*ss(.32f,.12f,v));auf(p,ton(9,.9f),.95f*ss(31.4f,31.7f,y));}
    auf(p,ton(9,.9f),.95f*std::max(ss(8.35f,8.1f,X),ss(l-.45f,l-.2f,X)));}
  return p;}
// ---- Gelaender (Reihe 2)
static Pkt pfosten(float x,float y){float a=x-4,b=y-3.2f,d=-rund2(a,b,3.7f,3.1f,.7f);Pkt p=ramp({9,10,11},.62f-.1f*(y-6)+.1f*maser(y,x,151));if(d>0){float g=maser(x,y*1.2f,152,8);p=ramp({11,12,13},.62f+.16f*g-.05f*b);auf(p,ton(13,1.08f),.7f*ss(1.05f,.6f,d)*ss(1,-1,b));float in=-rund2(a,b,1.9f,1.5f,.4f);auf(p,ton(10,1.f),.75f*strich(in,.14f,.14f));auf(p,ton(11,1.f),.45f*ss(0,.4f,in));auf(p,ton(9,.9f),.9f*ss(.38f,.16f,d));}
  auf(p,ton(9,.9f),.95f*std::max(std::max(ss(.42f,.2f,y),ss(7.45f,7.7f,y)),std::max(ss(.42f,.2f,x),ss(7.58f,7.8f,x))));return p;}
static Pkt balken(float x,float y){float g=maser(x,y*1.1f,153,8);Pkt p=y<4.7f?ramp({11,12,13},.40f+.22f*g):ramp({9,10,11},.66f+.12f*g-.10f*(y-4.7f));auf(p,ton(13,1.06f),.65f*ss(1.2f,.8f,y));auf(p,ton(10,.8f),.75f*strich(y-4.7f,.14f,.14f));
  niete(p,x-4,y-2.7f,.42f,10,13);auf(p,ton(9,.9f),.6f*ss(.26f,.08f,std::min(x,8-x)));auf(p,ton(9,.9f),.95f*std::max(ss(.55f,.3f,y),ss(7.35f,7.6f,y)));return p;}
// ---- Kaefig 16x16 (Reihe 2: 1 dunkel, 2 3 4 5 Holz, 6 hell)
static Pkt kaefig(float x,float y){float X=fabsf(x-8);float d=-rund2(X,y-7.7f,7.55f,7.35f,.7f);if(d<0){Pkt p=frei();schattig(p,1,.55f);return p;}
  Pkt p;auto latte=[&](float q,float b,float t,int s,bool senk){float g=senk?maser(y,X*1.2f,s):maser(X,y*1.2f,s);Pkt w=ramp({2,3,4,5},t+.12f*g-.16f*fabsf(q)/b);auf(w,ton(1,.95f),.85f*ss(b-.30f,b-.10f,fabsf(q)));auf(p,w,ss(b,b-.06f,fabsf(q)));};
  if(y<7){p=ton(1,.85f);auf(p,ramp({2,3},.4f+.5f*fbm(X*2,y*2,0,0,161)),.45f*ss(.45f,.65f,rau(X*2.2f,y*3,0,0,162)));      // Deckel aus Latten
    for(float c:{1.45f,3.55f,5.65f})latte(X-c,.80f,.82f,163+(int)c,true);latte(y-1.3f,1.0f,.92f,166,false);latte(X-6.95f,.95f,.90f,167,true);
    }
  else{p=ton(1,.80f);auf(p,ramp({2,5},.35f+.5f*rau(X*2.5f,y*4,0,0,168)),.75f*ss(11.4f,12.6f,y+.8f*rau(X*2,1,0,0,169)));                    // Front mit Staeben, Stroh
    for(float c:{0.f,2.2f,4.4f})latte(X-c,.55f,.62f,170+(int)c,true);latte(X-6.8f,1.05f,.66f,174,true);latte(y-14.0f,1.15f,.62f,175,false);latte(y-7.4f,1.1f,.98f,176,false);niete(p,X-6.7f,y-14,.36f,1,5);niete(p,X-6.7f,y-7.4f,.36f,1,5);
    auf(p,ton(1,.9f),.4f*ss(9.8f,8.5f,y)*ss(8.4f,8.6f,y));}
  {float c=-rund2(X,y-7.4f,1.15f,1.7f,.5f);if(c>-.2f){Pkt q=ramp({4,5,6},.75f-.12f*(y-7.4f));auf(q,ton(2,.9f),.7f*strich(remainderf(y+X*.35f,.95f),.10f,.14f));auf(q,ton(1,.95f),.9f*ss(.2f,.0f,c));auf(p,q,ss(-.2f,-.05f,c));}}
  auf(p,ton(1,.92f),.95f*ss(.42f,.2f,d));return p;}
int main(int,char**a){
  Moebel F{fackel3,[](int m,V p,V n,float l,float g){return metall(m,p,n,l,g,29.5f,7.1f);},8,25.0f};F.kipp=.90f;Moebel C{schale3,[](int m,V p,V n,float l,float g){return metall(m,p,n,l,g,9.2f,7.1f);},8,11.7f};C.kipp=.90f;
  Maler f0=aus(rendere(F,2,4)),c0=aus(rendere(C,2,2));auto fackel=[f0](int ph){return [f0,ph](float x,float y){Pkt p=f0(x,y);flamme(p,fabsf(x-8),y,7.0f,ph);return p;};};auto schale=[c0](int ph){return [c0,ph](float x,float y){Pkt p=c0(x,y);flamme(p,fabsf(x-8),y,6.5f,ph);return p;};};
  Moebel K{schale3,[](int m,V p,V n,float l,float){if(m==3){float h=.16f+.34f*(p.y-7.3f)+.45f*(rau(fabsf(p.x)*1.4f,p.z*1.4f,0,0,107)-.5f);return ramp({1,2,3},h);}Pkt q=metall(m,p,n,l,0,30.f,7.1f);return q;},8,11.7f};K.kipp=.90f;auto kalt=aus(rendere(K,2,2)); // erloschen: dieselbe Schale, kalte Kohlen
  std::vector<Bild>B={{"kalt",2,2,kalt},{"bruch",2,2,bruch},{"fliese",1,1,[](float x,float y){return fliese(x,y);}},{"fliese2",1,1,[](float x,float y){return fliese(x,y,2,3,4,7);}},{"becken2",6,3,[](float x,float y){return becken(x,y,48,24,7);}},{"herd",6,3,herd},{"becken",3,5,[](float x,float y){return becken(x,y,24,40);}},
   {"fackel",2,4,fackel(0)},{"fackelb",2,4,fackel(1)},{"fackelc",2,4,fackel(2)},{"schale",2,2,schale(0)},{"schaleb",2,2,schale(1)},{"schalec",2,2,schale(2)},{"eckein",4,4,eckein},{"schraeg",1,5,schraeg},{"rissv",3,4,rissv},{"rissh",2,2,rissh},
   {"grubeck",3,3,grubeck},{"grubinn",3,3,grubinn},{"grubh",1,1,grubh},{"grubv",1,1,grubv},{"treppe",4,4,treppe},{"pfosten",1,1,pfosten},{"balken",1,1,balken},{"kaefig",2,2,kaefig}};
  schreibe(B,a[1]);}
