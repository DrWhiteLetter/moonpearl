// Gelaender, Kanten und Bodenobjekte zu boeden_neu.cpp
// ---- Helfer: Hoehenfeld-Relief (Licht von oben), Kasten, Riss
static float relief(const std::function<float(float,float)>&h,float x,float y,float st=1){const float e=.12f;float dy=(h(x,y+e)-h(x,y-e))/(2*e),dx=(h(x+e,y)-h(x-e,y))/(2*e);return st*dy/sqrtf(1+dx*dx+dy*dy);} // >0 = zum Licht
static float qu(V p,V c,V b,float k){V q{fabsf(p.x-c.x)-b.x+k,fabsf(p.y-c.y)-b.y+k,fabsf(p.z-c.z)-b.z+k};V m{std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-k;}
static float rad(V p,float y,float R,float r){return hypotf(hypotf(p.x,p.z)-R,p.y-y)-r;}
static float dose(V p,float r,float y0,float y1,float k){float d=hypotf(p.x,p.z)-r+k,h=fabsf(p.y-(y0+y1)*.5f)-(y1-y0)*.5f+k;return std::min(std::max(d,h),0.f)+hypotf(std::max(d,0.f),std::max(h,0.f))-k;}
struct Zg{float x0,y0,x1,y1,b0,b1;};
static float zug(float x,float y,const Zg*z,int n,float g){float a=0;x+=.8f*(rau(x*1.1f,y*1.1f,0,0,421)-.5f);y+=.8f*(rau(x*1.1f,y*1.1f,0,0,422)-.5f);
  for(int i=0;i<n;i++){float vx=z[i].x1-z[i].x0,vy=z[i].y1-z[i].y0,t=cl(((x-z[i].x0)*vx+(y-z[i].y0)*vy)/(vx*vx+vy*vy),0,1);float d=hypotf(x-z[i].x0-vx*t,y-z[i].y0-vy*t),b=mixf(z[i].b0,z[i].b1,t)*g;a=std::max(a,ss(b+.14f,b-.10f,d)*ss(.02f,.12f,b));}return a;}
// ---- Dickes Gelaender (Reihe 2: 9 a b c d). Rundwulst aus Trommeln, Periode 8
static float trommel(float v){float w=fabsf(wrap(v,8));return w;}   // Abstand zur Fuge 0..4
static Pkt wulst(float q,float v,float n,bool quer){ // q -1..1 quer zum Wulst (quer: -1 oben), v laengs
  float z=sqrtf(std::max(0.f,1-q*q)),w=trommel(v),t=quer?cl(.10f+.95f*powf(cl(.55f*z-.80f*(q-.08f)*.75f+.22f,0,1),1.1f),0,1.05f):.06f+.98f*powf(z,1.7f);
  t+=n;t-=.10f*ss(1.1f,.35f,w);if(quer)t+=0;else t+=.12f*ss(1.3f,.6f,wrap(v,8)>0?w:9.f)-.10f*ss(1.3f,.6f,wrap(v,8)<0?w:9.f);
  Pkt p=ramp({9,10,11,12,13},.12f+.86f*t);auf(p,ton(9,.95f),.85f*ss(.36f,.08f,w));return p;}
static Pkt gel_v(float x,float y){float a=fabsf(x-8),q=a/7.05f;if(q>1)return ton(9,.95f);float n=.12f*(fbm(a*.6f,y*.75f,0,6,430)-.5f)+.05f*(rau(a*3,y*3,0,24,431)-.5f);
  Pkt p=wulst(q,y,n,false);auf(p,ton(9,.95f),ss(.955f,1.f,q));return p;}
static Pkt gel_h(float x,float y){float n=.12f*(fbm(x*.75f,y*.6f,6,0,432)-.5f)+.05f*(rau(x*3,y*3,24,0,433)-.5f);Pkt p=ton(9,.95f);
  if(y<17.4f){float q=(y-9.f)/8.35f;if(fabsf(q)<1){p=wulst(q,x,n,true);auf(p,ton(9,.95f),ss(.955f,1.f,fabsf(q)));}}
  else if(y>18.3f&&y<21.6f){float a=y-18.3f,w=trommel(x);p=ramp({9,10,11},.62f+n*1.4f+.34f*ss(.9f,.3f,a)-.35f*ss(1.7f,3.f,a));auf(p,ton(9,.95f),std::max(.8f*ss(.32f,.08f,w),std::max(ss(.22f,.02f,a),ss(3.0f,3.25f,a))));}
  return p;}
// Pfosten 16 breit; unten = mit Sockelfront (24 hoch), sonst geht ab y 15 der Wulst nach unten weiter
static Pkt gel_pf(float x,float y,bool kugel,bool unten){
  float X=x-8,a=fabsf(X);float n=.13f*(fbm(a*.6f,y*.6f,0,0,434)-.5f)+.05f*(rau(a*3,y*3,0,0,435)-.5f);Pkt p;
  if(!unten&&y>14.6f){p=gel_v(x,y);auf(p,ton(9,.9f),.75f*ss(16.8f,14.8f,y));}
  else if(y>13.f){float v=y-13;p=ton(9,.95f);if(a<7.35f&&v<6.f){p=ramp({9,10,11,12},.50f+n-.07f*v+.22f*ss(.8f,1.2f,v)*ss(1.9f,1.3f,v)-.10f*ss(4,7.3f,a));auf(p,ton(9,.95f),std::max(ss(6.95f,7.3f,a),ss(5.6f,5.95f,v)));}
    if(v>6.4f&&v<9.2f&&a<7.6f){float b=v-6.4f;p=ramp({9,10,11},.60f+n+.34f*ss(.8f,.3f,b)-.35f*ss(1.4f,2.6f,b));auf(p,ton(9,.95f),std::max(ss(7.2f,7.55f,a),std::max(ss(.22f,.02f,b),ss(2.5f,2.78f,b))));}}
  else p=ton(9,.95f);
  float d=-rund2(X,y-7.2f,7.6f,7.0f,1.1f);   // Deckplatte
  if(d>0){float o=(7.2f-y)/std::max(.3f,std::max(fabsf(y-7.2f),a*.92f));o=fabsf(y-7.2f)>a*.92f?(y<7.2f?1.f:-1.f):0;Pkt q=ramp({9,10,11,12,13},.70f+n+.20f*o*ss(2.0f,1.2f,d)+.10f*ss(2.2f,2.6f,d));
    if(kugel){float r=hypotf(X,y-7.2f);auf(q,ton(9,.9f),.85f*ss(6.0f,5.5f,r));if(r<5.45f){float ny=(y-7.2f)/5.45f,z=sqrtf(std::max(0.f,1-r*r/29.7f));float t=.16f+.80f*cl(.50f*z-.62f*ny+.22f,0,1)+n;Pkt k=ramp({9,10,11,12,13},t);auf(k,ton(13,1.1f),.75f*ss(1.5f,.5f,hypotf(a,(y-4.9f)*1.35f)));auf(q,k,ss(5.45f,5.2f,r));}}
    else{float e=-rund2(X,y-7.2f,5.0f,4.6f,.5f);auf(q,ton(9,.92f),.88f*ss(-.45f,-.15f,e));
      if(e>0){float u=fabsf(y-7.2f)-a>-.4f?(y<7.2f?1.f:-1.f):0;Pkt k=ramp({9,10,11,12,13},.56f+n+.34f*u*ss(1.9f,1.5f,e));if(e>1.75f){k=ramp({10,11,12,13},.80f+1.2f*n);auf(k,ton(13,1.08f),.5f*ss(2.3f,1.9f,e)*(y<7.2f));}auf(k,ton(9,.9f),.45f*strich(e-1.72f,.06f,.18f));auf(q,k,ss(.0f,.25f,e));}}
    auf(q,ton(9,.95f),.95f*ss(.42f,.16f,d));auf(p,q,ss(0.f,.15f,d));}
  return p;}
// ---- duennes Gelaender 8 breit (Reihe 2)
static Pkt gel_d(float x,float y){float a=fabsf(x-4),q=a/2.75f,w=trommel(y);Pkt p=ton(9,.95f);float n=.12f*(fbm(a,y*.75f,0,6,436)-.5f);
  if(q<1){float z=sqrtf(1-q*q);p=ramp({9,10,11,12,13},.10f+.84f*powf(z,1.4f)+n-.10f*ss(1.2f,.4f,w)+.12f*ss(1.4f,.7f,wrap(y,8)>0?w:9.f));auf(p,ton(9,.95f),std::max(.85f*ss(.36f,.08f,w),ss(.90f,1.f,q)));}
  else if(a>3.1f){p=ramp({9,10},.55f+n);auf(p,ton(9,.9f),.8f*ss(.35f,.05f,a-3.1f));}
  return p;}
// ---- Mondlichteingang (Reihe 5: 9 dunkel .. f weiss): Schieferriemchen in Fischgraet, X ab Mitte, y ab Zeile 55
static Pkt schiefer(float X,float y){
  float x=-fabsf(X),Y=y-8;                                       // linke Haelfte, rechts gespiegelt
  float s=x+y+.5f,d=x-y;                                           // Riemchen laufen von links unten nach rechts oben
  float is=floorf(s/8),fs=s-is*8,qd=d-8*is;float e1=std::min(fs,8-fs)*.707f,id=floorf(qd/16),fd=qd-id*16,e2=std::min(fd,16-fd)*.707f,k=std::min(e1,e2);
  float o=e1<e2?(fs<4?1.f:-1.f):(fd>8?1.f:-1.f);
  float u=-x;float br=Y<20?mixf(4.5f,13.5f,ss(0,17,Y)):mixf(13.5f,8.f,ss(20,27,Y));float L=Y>0?powf(cl(Y/39.f,0,1),.95f)*ss(br,br*.35f,u)*ss(16.f,14.f,u)+.10f*ss(0,6,Y)*ss(br+2.5f,br-2,u)*ss(16.f,13.5f,u):0;
  float px=fmodf(x+80,8),py=fmodf(y,8);float n=.10f*(fbm(px*.75f,py*.75f,6,6,440)-.5f)+.05f*(rau(px*3,py*3,24,24,441)-.5f);
  float t=.045f+.98f*L+n*(1-.5f*L);t+=(.13f-.02f*L)*o*ss(1.15f,.45f,k)*ss(.1f,.35f,k)*(e1<e2||o>0?1.f:.6f);t+=.05f*(hsh((int)(px*0),(int)is&1,3)-.5f)*0;
  t+=.035f*(1-L);Pkt p=ramp({10,11,12,13,14,15},t);auf(p,ramp({9,10,11,12,13,14},.95f*L-.04f,.92f),.92f*ss(.36f,.06f,k)*(1-.35f*ss(.8f,1.f,L)));
  if(Y>16&&Y<24)auf(p,ton(9,.9f),.72f*ss(10.5f,15.5f,u)*ss(16.5f,22.f,Y));   // Schatten am Tuerpfosten
  return p;}
// Tuerlaibung neben dem Licht: x 0..8 (rechts Lichtkegel), y 0..16; Reihe 2: 1..5
static Pkt laibung(float x,float y){
  float n=.12f*(fbm(x*.8f,y*.8f,0,0,445)-.5f)+.05f*(rau(x*3,y*3,0,0,446)-.5f);float s=x+.5f*ss(16,0,y);float b=2.05f,i=floorf(s/b),f=(s-i*b)/b;float hoch=(6.2f-1.55f*i);  // Rippen setzen nach rechts immer hoeher an
  float L=.16f+.115f*i+.25f*ss(0,15,y)*ss(-1,7,x);float t=L+n+.30f*sinf(3.1416f*cl(f,0,1))*(.4f+.6f*ss(0,14,y))-.10f;Pkt p=ramp({1,2,3,4,5,5},t);(void)hoch;
  auf(p,ton(1,.95f),.80f*ss(.16f,.02f,std::min(f,1-f)));auf(p,ton(1,.95f),.8f*ss(3.4f-.45f*x,.6f-.3f*x,y));auf(p,ton(5,1.05f),.35f*ss(6.6f,7.6f,x)*ss(2,12,y));return p;}
// roter Randziegel 8x8 (Reihe 2: 9, e rot, f dunkel, a Mauergrau)
static Pkt rotstein(float x,float y){float X=x-4,Y=y-4,d=-rund2(X,Y,3.78f,3.78f,.9f),a=fabsf(X);float n=fbm(a*.7f,y*.7f,0,0,450)-.5f;
  float o=fabsf(Y)>a?(Y<0?1.f:-1.f):0;Pkt p=ton(14,1.02f+.35f*n+.30f*o*ss(1.15f,.6f,d));auf(p,ton(15,.9f),.70f*strich(d-1.25f,.08f,.2f));
  float r=(a+fabsf(Y));auf(p,ton(15,.95f),.75f*ss(1.75f,1.5f,r));auf(p,ton(14,1.45f),.55f*strich(r-1.85f,.08f,.2f)*ss(-.6f,.6f,Y));auf(p,ton(14,1.35f),.7f*ss(.75f,.5f,r));
  auf(p,ton(9,.95f),ss(.34f,.08f,d));return p;}
// ---- Riss in der senkrechten Mauer: 2x2 Kacheln, u = 24-x
static Pkt mauerriss(float x,float y){Pkt p=mauer(24-x,y);
  static const Zg Z[]={{2.2f,8.4f,6.2f,7.6f,1.0f,.85f},{6.2f,7.6f,10.2f,8.8f,.85f,.8f},{10.2f,8.8f,13.6f,7.4f,.8f,.5f},{13.6f,7.4f,15.6f,8.f,.45f,.1f},{2.2f,8.4f,.2f,7.f,.8f,.3f},{2.2f,8.4f,.8f,10.8f,.7f,.12f},{6.2f,7.6f,4.6f,4.2f,.75f,.45f},{4.6f,4.2f,5.6f,1.0f,.45f,.1f},{6.2f,7.6f,5.4f,11.6f,.75f,.45f},{5.4f,11.6f,6.8f,15.f,.45f,.1f},{10.2f,8.8f,9.4f,12.0f,.6f,.35f},{9.4f,12.f,11.f,14.6f,.35f,.08f},{10.2f,8.8f,11.4f,5.f,.6f,.35f},{11.4f,5.f,10.2f,2.2f,.35f,.08f}};
  auf(p,ton(10,.95f),.45f*zug(x,y,Z,14,2.2f));auf(p,ton(13,1.f),.75f*zug(x,y-.36f,Z,14,1.f));auf(p,ton(9,.80f),.97f*zug(x,y,Z,14,1.f));return p;}
// ---- brueechiger Boden (Reihe 3): 3x3 Stuecke, D wiederholt sich, deshalb kreuzen Risse jeden Rand an derselben Stelle (4,0 / 0,4)
static Pkt bruchboden(float x,float y){
  int tx=(int)(x/8),ty=(int)(y/8);float u=x-tx*8,v=y-ty*8;bool gx=tx&1,gy=ty&1;int art=!tx&&!ty?0:(gx&&!gy)?1:(!gx&&gy)?2:3;
  float f=fbm(u*.75f,v*.75f,6,6,460)-.5f,g=korn(u,v,8,461);
  // Rand rechts/unten (P) quert bei y 5,3 / x 2,8, Rand links/oben (Q) bei y 2,5 / x 5,6; B.links = C.links = P, B.oben = C.oben = P
  static const Zg A[]={{8,5.3f,5.6f,5.8f,.50f,.60f},{5.6f,5.8f,2.8f,8,.60f,.50f},{5.6f,5.8f,3.6f,3.4f,.55f,.35f},{3.6f,3.4f,1.f,3.8f,.32f,.06f},{3.6f,3.4f,4.4f,1.0f,.32f,.06f}};
  static const Zg Bb[]={{0,5.3f,2.2f,4.4f,.50f,.66f},{2.2f,4.4f,2.8f,0,.40f,.50f},{2.2f,4.4f,5.2f,5.4f,.70f,.60f},{5.2f,5.4f,5.6f,8,.55f,.34f},{5.2f,5.4f,6.4f,3.2f,.45f,.36f},{6.4f,3.2f,8,2.5f,.36f,.34f},{6.4f,3.2f,5.4f,1.2f,.3f,.06f}};
  static const Zg C[]={{2.8f,0,3.8f,2.8f,.50f,.62f},{3.8f,2.8f,0,5.3f,.42f,.50f},{3.8f,2.8f,6.2f,2.2f,.45f,.38f},{6.2f,2.2f,8,2.5f,.38f,.34f},{3.8f,2.8f,4.6f,5.8f,.62f,.45f},{4.6f,5.8f,5.6f,8,.45f,.34f},{4.6f,5.8f,2.6f,6.9f,.3f,.06f}};
  static const Zg D[]={{0,2.5f,2.4f,3.2f,.34f,.55f},{2.4f,3.2f,5.6f,0,.40f,.34f},{2.4f,3.2f,4.6f,5.0f,.62f,.72f},{4.6f,5.0f,8,5.3f,.66f,.50f},{4.6f,5.0f,2.8f,8,.62f,.50f},{4.6f,5.f,6.2f,2.8f,.4f,.06f},{2.4f,3.2f,.9f,6.2f,.36f,.06f}};
  const Zg*Z=art==0?A:art==1?Bb:art==2?C:D;int n=art==0?5:7;
  float t=.44f+.42f*f+.16f*g;Pkt p=ramp({10,11,12},t);
  auto Q=[&](float a,float b,float w){float q=0;q=zug(a,b,Z,n,w);return q;};float rand=std::min(std::min(u,8-u),std::min(v,8-v));(void)rand;
  auf(p,ton(10,.95f),.50f*Q(u,v,2.3f));auf(p,ton(12,1.12f),.75f*Q(u,v-.36f,1.f));auf(p,ton(9,.90f),.97f*Q(u,v,1.f));return p;}
// ---- konzentrische Rautenplatte (Reihe 3), vierfach gespiegelt
static Pkt rautenplatte(float x,float y){float a=fabsf(x-8),b=fabsf(y-8),d=-rund2(a,b,7.9f,7.9f,.4f),r=(a+b)*.707f;float n=.12f*(fbm(a*.7f,b*.7f,0,0,470)-.5f)+.04f*(rau(a*3,b*3,0,0,471)-.5f);
  float w=fabsf(remainderf(r-.95f,1.98f)),t=mixf(.98f,.36f,ss(.42f,.72f,w))+n;Pkt p=ramp({1,2,3},t);auf(p,ton(1,.95f),.75f*strich(w-.60f,.06f,.16f));auf(p,ton(4,.98f),.40f*ss(.22f,.05f,w));
  auf(p,ton(1,.95f),.85f*ss(.78f,.62f,r));auf(p,ramp({2,3},.35f+n),ss(1.35f,1.1f,d));auf(p,ton(3,1.05f),.55f*strich(d-.72f,.08f,.16f));auf(p,ton(1,.95f),.85f*strich(d-1.28f,.07f,.16f));auf(p,ton(1,.92f),ss(.40f,.14f,d));return p;}
// ---- Schiebeblock mit Pyramidenschliff (Reihe 2: 1..5)
static Pkt block(float x,float y){float X=x-8,Y=y-7.6f,d=-rund2(X,y-8,7.75f,7.75f,.5f);float n=.14f*(fbm(x*.6f,y*.6f,0,0,480)-.5f)+.06f*(rau(x*3,y*3,0,0,481)-.5f);
  float bx=5.f-fabsf(X),by=4.6f-fabsf(Y),in=std::min(bx,by);Pkt p;
  if(in>0){p=ramp({3,4,5},.96f+n*1.3f-.06f*(Y+4)/8);auf(p,ton(5,1.08f),.55f*strich(in-.35f,.10f,.2f)*(Y<0&&by<bx?1.f:X<0&&bx<by?.8f:.1f));auf(p,ton(4,.92f),.30f*ss(.60f,.70f,rau(x*.7f,y*.8f,0,0,482)));}
  else{bool h=by<bx;float t=h?(Y<0?.80f:.30f):(X<0?.68f:.42f);p=ramp({2,3,4,5},t+n*1.2f+(h&&Y>0?-.05f*(-in):.0f));float g=fabsf(bx-by)*.707f;auf(p,ton(Y<0||X<0?5:3,1.f),.5f*ss(.22f,.05f,g));auf(p,ton(2,.95f),.35f*strich(in+.12f,.08f,.18f));}
  if(y>14.1f)auf(p,ramp({1,2,3},.45f+n),ss(14.1f,14.3f,y));auf(p,ton(1,.95f),std::max(ss(.42f,.16f,d),.7f*strich(y-14.1f,.07f,.16f)));return p;}
// ---- Steinkasten mit Pfeil (Sockelfront, Reihe 3)
static Pkt pfeilkasten(float x,float y){float X=x-8,a=fabsf(X),d=-rund2(X,y-8,7.7f,7.9f,.5f),n=.12f*(fbm(a*.7f,y*.7f,0,0,490)-.5f)+.05f*(rau(a*3,y*3,0,0,491)-.5f);Pkt p;
  if(y<7.4f){float e=-rund2(X,y-4.f,7.2f,3.3f,.4f);p=ramp({2,3,4},.92f+n);float i=e-1.25f;if(i>0){p=ramp({2,3,4},.52f+n);auf(p,ton(2,.9f),.6f*ss(.5f,.05f,i)*(y<4.f?1.f:.25f));}auf(p,ton(2,.85f),.55f*strich(i,.06f,.16f));auf(p,ton(1,.95f),.8f*ss(7.0f,7.35f,y));}
  else{p=ramp({1,2,3},.80f+n-.03f*(y-7.4f));float e=-rund2(X,y-11.3f,5.5f,2.9f,.35f);if(e>0){p=ramp({1,2},.62f+n);auf(p,ton(1,.95f),.75f*ss(1.1f,.1f,y-8.4f)+.4f*ss(.5f,.1f,e));
      float q=(y-9.35f)*.80f-a*.80f,un=13.35f-y;float f=std::min(q,un);auf(p,ton(1,.9f),.8f*ss(-.45f,0.f,std::min((y-.5f-9.35f)*.8f-a*.8f,un+.45f)));auf(p,ramp({3,4},.75f+n*2-.09f*(y-9.3f)),ss(-.05f,.14f,f));auf(p,ton(2,.95f),.55f*strich(q-1.55f,.06f,.16f)*ss(.0f,.3f,un)*ss(1.5f,1.6f,q+.1f));}
    auf(p,ton(1,.95f),.7f*strich(e,.10f,.16f));}
  auf(p,ton(1,.95f),ss(.45f,.18f,d));return p;}
// ---- Speiendes Steinmaul (Reihe 3), 16x16
static Pkt maul(float x,float y){float a=fabsf(x-8);auto H=[](float X,float y){float a=fabsf(X-8);float h=1.7f*ss(0,1.5f,-rund2(a,y-8,7.4f,7.4f,1.6f));
    h+=1.7f*sqrtf(std::max(0.f,1-powf(a/6.6f,2)-powf((y-4.4f)/3.6f,2)));h+=.9f*ss(1.5f,.3f,fabsf(y-1.9f-.42f*(4.6f-a)))*ss(5.6f,4.8f,a)*ss(.9f,1.5f,a);h-=1.f*ss(.62f,.2f,hypotf(a-1.1f,(y-4.9f)*1.3f));return h;};
  float n=.10f*(fbm(a*.8f,y*.8f,0,0,500)-.5f)+.05f*(rau(a*3,y*3,0,0,501)-.5f);float t=.56f+.62f*relief(H,x,y)+n;Pkt p=ramp({1,2,3,4,8},t);
  float au=fabsf((y-3.15f)-.50f*(a-3.2f)*-1.f+.0f);auf(p,ton(1,.9f),.95f*ss(.52f,.26f,au)*ss(1.35f,1.7f,a)*ss(4.9f,4.5f,a));auf(p,ton(6,1.f),.8f*ss(.42f,.2f,hypotf(a-3.f,(y-3.3f)*1.4f)));
  float m=-rund2(x-8,y-10.6f,5.2f,3.9f,1.7f);m=std::min(m,y-6.6f-.35f*ss(0,2,a));   // Rachen
  if(m>-.5f){Pkt q=ton(1,.80f);float r=hypotf((x-8)/3.7f,(y-12.4f)/3.4f);if(r<1){float z=sqrtf(1-r*r);Pkt k=ramp({1,5,7,6},.10f+.62f*z+.25f*ss(9.f,14.5f,y)+n);auf(k,ton(5,.8f),.7f*ss(.34f,.1f,a)*ss(14.2f,13.f,y));auf(k,ton(8,1.f),.45f*ss(.55f,.2f,hypotf(a-1.5f,(y-12.7f)*.8f)));auf(q,k,ss(1.f,.93f,r));}
    auf(p,q,ss(-.05f,.12f,m));auf(p,ton(1,.95f),.6f*strich(m,.10f,.16f));}
  auto zahn=[&](float cx,float y0,float y1,float b){float s=(y-y0)/(y1-y0);if(s<-.1f||s>1)return;float w=b*(1-powf(cl(s,0,1),1.5f)),e=w-fabsf(a-cx);auf(p,ton(1,.95f),.8f*ss(-.35f,-.1f,e));Pkt z=ramp({3,4,8},.62f-.5f*(a-cx)/b*.6f);auf(p,z,ss(-.02f,.16f,e));};
  if(a<7.4f){zahn(2.9f,6.5f,9.9f,.95f);zahn(.95f,6.5f,8.1f,.62f);zahn(4.7f,14.6f,11.8f,.75f);}
  auf(p,ton(1,.95f),.95f*ss(.46f,.18f,-rund2(x-8,y-8,7.8f,7.8f,1.4f)));return p;}
// ---- Feuerschale ohne Feuer (Form wie schale in kueche.cpp), Reihe 3
static void becken_(Tr&t,V p,float o,float tief,float R){float r=hypotf(p.x,p.z),q=cl((o-p.y)/tief,0,1),w=R*(.42f+.58f*sqrtf(1-q*q*.96f));float d=std::max((r-w)*.8f,std::max(p.y-o,o-tief-p.y));
  d=std::max(d,-std::max(r-R+1.1f,o-1.9f-p.y));u(t,d,1);u(t,rad(p,o-.1f,R-.35f,.62f),2);u(t,std::max(fabsf(p.y-(o-tief*.45f))-.42f,fabsf(r-w)-.32f),4);
  float hk=o-2.3f+1.1f*rau(fabsf(p.x)*.75f+3,p.z*.75f+20,0,0,109)+.3f*(1-r/R);u(t,std::max((p.y-hk)*.55f,std::max(r-R+1.0f,o-3.2f-p.y)),3);}
static Tr kalt(V p){Tr t{1e9f,0};becken_(t,p,9.2f,6.6f,7.1f);V s{fabsf(p.x),p.y,p.z};u(t,kegel(s,{4.3f,4.5f,3.2f},{5.8f,.7f,4.6f},.95f,.75f),2);u(t,kegel(s,{4.3f,4.5f,-3.f},{5.6f,.7f,-4.f},.9f,.7f),2);return t;}
static Pkt kaltf(int m,V p,V n,float l,float gl){float g=.07f*(fbm(fabsf(p.x)*1.3f,(p.y+p.z)*1.3f,0,0,105)-.5f);Pkt q;
  if(m==3)return ramp({1,2,3},.02f+.42f*l+.35f*(rau(fabsf(p.x)*1.4f,p.z*1.4f,0,0,107)-.5f),.92f);
  q=ramp({1,2,3,4},.02f+.56f*l+g);auf(q,ramp({1,5,7,4},.02f+.66f*l+g),m==2?.62f:m==4?.75f:.40f);auf(q,ton(8,1.f),.55f*gl);auf(q,ton(6,1.f),m==2||m==4?.22f*l:0);return q;}
// ---- grosse Truhe 32x24 (Reihe 6 wie die kleine)
static const float GW=14.7f,GT=7.2f,GH=7.2f;
static Tr gtruhe(V p){Tr t{1e9f,0};float X=fabsf(p.x);
  u(t,qu(p,{0,GH*.5f,0},{GW,GH*.5f,GT},.3f),2);
  float b=std::min(std::min(fabsf(X-GW+1.f)-1.25f,fabsf(X-6.2f)-.95f),std::min(fabsf(p.y-.9f)-.9f,fabsf(p.y-GH+.5f)-.55f));u(t,std::max(qu(p,{0,GH*.5f,0},{GW+.35f,GH*.5f,GT+.35f},.35f),b),3);
  V q=p-V{0,GH+.05f,0};float r=hypotf(q.y*1.1f,q.z)-GT;float d=std::max(std::max(r*.9f,-q.y),X-GW);float fu=fabsf(remainderf(atan2f(q.y,q.z)-1.5708f,.46f))*GT;u(t,d+.12f*ss(.28f,.05f,fu)-.08f,1);
  float s=r-.42f;b=std::min(std::min(fabsf(X-GW+1.f)-1.25f,fabsf(X-6.2f)-.95f),X-0.f>99?1e9f:1e9f);u(t,std::max(std::max(s*.9f,-r-.3f),std::max(b,-q.y))-.08f,3);
  u(t,std::max(std::max(s*.9f,-r-.5f),std::max(fabsf(q.y-.55f)-.6f,X-GW-.2f))-.08f,3);
  u(t,qu(p,{0,GH-.3f,GT+.6f},{2.5f,2.7f,.65f},.5f),4);return t;}
static Pkt gtruhef(int m,V p,V n,float l,float gl){float X=fabsf(p.x);
  if(m<3){float g=maser(X+3,(p.y+p.z)*1.1f,4);Pkt q=ramp({1,2,3},.20f+.76f*l+.06f*g,1.03f);auf(q,ton(4,1.f),.22f*gl);if(m==2)auf(q,ton(1,1.f),.55f*strich(p.y-4.2f,.08f,.12f)*(p.z>0));return q;}
  Pkt q=ramp({1,6},.18f+.90f*l,1.08f);auf(q,ton(4,1.02f),.60f*gl*gl);
  if(m==4){float y=p.y-GH+.2f;auf(q,ton(1,1.f),.95f*std::max(ss(.80f,.62f,hypotf(p.x,y-.45f)),ss(.42f,.26f,fabsf(p.x))*(y<.45f&&y>-1.5f)));auf(q,ton(1,1.f),.4f*strich(-qu({p.x,p.y,0},{0,GH-.3f,0},{2.f,2.2f,9},.4f),.07f,.12f));}
  else{float a=1e9f;for(float y:{3.0f,5.2f})a=std::min(a,hypotf(std::min(fabsf(X-GW+1.f),fabsf(X-6.2f)),p.y-y));V q2=p-V{0,GH,0};float w=atan2f(q2.y,q2.z)*GT;for(float y:{3.5f,8.5f,13.5f})if(q2.y>1.2f)a=std::min(a,hypotf(std::min(fabsf(X-GW+1.f),fabsf(X-6.2f)),w-y));
    auf(q,ton(4,1.05f),.85f*ss(.50f,.30f,a));auf(q,ton(1,1.f),.6f*strich(a-.56f,.07f,.12f));}
  return q;}
// ---- Kesselgoetze 32x32: bauchiger Steinkessel mit Fratze auf Sockelplatte (Reihe 3)
static Tr kessel(V p){Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};
  u(t,qu(p,{0,.8f,0},{15.4f,.8f,14.2f},.4f),5);u(t,qu(s,{13.6f,1.7f,12.4f},{1.5f,.7f,1.5f},.35f),6);
  float r=hypotf(p.x,p.z);float b=ell(p-V{0,8.0f,0},{12.2f,8.2f,12.0f});b=smin(b,ell(s-V{6.2f,5.4f,8.4f},{4.6f,3.3f,4.2f}),1.4f);b=smin(b,ell(p-V{0,4.6f,11.0f},{4.0f,2.7f,3.0f}),1.2f);  // Backen, Schnauze
  b=std::max(b,p.y-13.2f);b=std::max(b,-(hypotf(r-0,std::max(0.f,(6.5f-p.y)*1.2f))-8.3f));
  float br=kegel(s,{1.2f,8.2f,12.4f},{8.6f,10.6f,8.6f},.9f,1.2f);b=smin(b,br,.7f);                             // Brauenwulst
  u(t,b,1);u(t,rad(p,13.2f,9.1f,1.15f),2);
  u(t,kegel(s,{9.6f,11.5f,-2.f},{13.0f,14.0f,-5.f},1.9f,1.3f),2);u(t,kegel(s,{13.0f,14.0f,-5.f},{12.4f,18.5f,-6.4f},1.3f,.25f),2);  // Hoerner
  u(t,ell(s-V{6.0f,7.3f,10.3f},{2.1f,1.6f,1.6f}),3);u(t,ell(p-V{0,4.7f,13.9f},{1.7f,1.3f,.9f}),4);
  u(t,kegel(s,{3.6f,3.6f,12.4f},{3.9f,1.5f,12.9f},.8f,.2f),2);return t;}
static Pkt kesself(int m,V p,V n,float l,float gl){float X=fabsf(p.x),g=.08f*(fbm(X*.8f,(p.y+p.z)*.8f,0,0,510)-.5f)+.03f*(rau(X*3,(p.y+p.z)*3,0,0,511)-.5f);
  if(m==3){Pkt q=ramp({5,7,6,6},.15f+.85f*l,1.05f);auf(q,ton(1,.95f),.95f*ss(.60f,.36f,X-0>0?hypotf(X-5.7f,p.y-7.4f):9.f));auf(q,ton(8,1.f),.8f*gl);return q;}
  if(m==4){Pkt q=ramp({1,5,7,6},.10f+.78f*l);auf(q,ton(8,1.f),.5f*gl);auf(q,ton(1,.95f),.9f*ss(.42f,.25f,hypotf(X-.62f,p.y-4.7f)));return q;}
  if(m==5||m==6){Pkt q=ramp({1,2,3,4},(m==6?.14f:-.06f)+.60f*l+g);if(m==5){float e=std::min(15.4f-X,14.2f-fabsf(p.z));auf(q,ton(1,.95f),.5f*strich(e-1.5f,.12f,.2f));auf(q,ton(4,1.f),.35f*ss(1.1f,.4f,e)*(n.y>.6f));}return q;}
  float r=hypotf(p.x,p.z);if(m==1&&r<8.5f&&p.y<13.1f&&n.y>-.4f&&p.y>.5f&&(p.x*n.x+p.z*n.z)<.05f){return ramp({1,2},.60f*ss(7.5f,13.f,p.y)*l,.80f);}
  float hoehl=.16f*ss(9.5f,5.f,p.y)*(m==1)+.22f*ss(2.6f,1.2f,hypotf(X-6.f,p.y-7.6f))*(p.z>4);Pkt q=ramp({1,2,3,4},-.22f+1.10f*l-hoehl+g);auf(q,ton(8,1.f),.55f*gl);return q;}
// ---- Ritterstatue 16x24 (Reihe 3)
static Tr ritter(V p){Tr t{1e9f,0};V s{fabsf(p.x),p.y,p.z};
  u(t,qu(p,{0,.9f,0},{7.35f,.9f,5.1f},.35f),5);u(t,qu(p,{0,2.2f,0},{6.2f,.55f,4.2f},.3f),5);
  u(t,kegel(s,{2.1f,2.8f,.8f},{1.9f,8.f,0},1.35f,1.5f),1);u(t,ell(s-V{2.2f,3.2f,1.6f},{1.4f,.9f,2.0f}),1);
  float k=kegel(p,{0,7.f,0},{0,10.5f,0},3.4f,2.5f);k=smin(k,ell(p-V{0,13.f,0},{3.7f,3.4f,2.7f}),.8f);u(t,k,3);
  u(t,ell(s-V{4.3f,15.0f,0},{1.9f,1.7f,1.9f}),1);u(t,kegel(s,{4.7f,14.2f,.3f},{4.9f,10.6f,2.4f},1.1f,.9f),1);u(t,ell(p-V{4.9f,10.0f,3.f},{1.15f,1.1f,1.15f}),1);
  float h=ell(p-V{0,18.9f,.3f},{2.45f,2.8f,2.5f});u(t,h,2);u(t,std::max(h-.30f,fabsf(p.y-18.9f)-.35f),1);u(t,kegel(p,{0,19.5f,2.4f},{0,22.0f,-.6f},.45f,.6f),1);
  u(t,kegel(s,{2.2f,19.6f,0},{4.6f,21.2f,-.3f},.95f,.75f),1);u(t,kegel(s,{4.6f,21.2f,-.3f},{5.6f,24.2f,-.3f},.75f,.15f),1);
  V q=p-V{-3.4f,9.4f,4.3f};float sd=hypotf(q.x/3.3f,(q.y<0?q.y/5.3f:q.y/3.6f))-1;float sch=std::max(sd*2.6f,fabsf(q.z+.10f*q.x*q.x)-.5f)-.15f;u(t,sch*.8f,4);
  u(t,kegel(p,{5.f,9.4f,3.9f},{5.2f,2.4f,4.6f},.62f,.35f),6);u(t,kegel(p,{3.5f,9.2f,4.f},{6.6f,9.2f,3.8f},.42f,.42f),1);u(t,kegel(p,{4.95f,9.2f,3.9f},{4.8f,12.2f,3.3f},.4f,.5f),1);return t;}
static Pkt ritterf(int m,V p,V n,float l,float gl){float g=.07f*(fbm(p.x*1.2f,(p.y+p.z)*1.2f,0,0,520)-.5f);Pkt q=ramp({1,2,3,4},(m==5?-.08f:-.10f)+(m==3?.62f:1.0f)*l+g);
  if(m==2){float y=p.y-18.9f;auf(q,ton(1,.95f),.95f*ss(.42f,.24f,fabsf(y+.95f))*ss(1.9f,1.5f,fabsf(p.x))*(p.z>0));auf(q,ton(1,.95f),.8f*ss(.26f,.1f,fabsf(p.x))*(p.z>0&&y<-.9f));}
  if(m==4&&p.z>4.f){float x=p.x+3.4f,y=p.y-9.4f,d=1-hypotf(x/3.3f,(y<0?y/5.3f:y/3.6f));auf(q,ton(1,.95f),.8f*strich(d-.20f,.03f,.06f));auf(q,ton(8,1.f),.35f*ss(.22f,.3f,d)*ss(.1f,.5f,l));float k=std::min(fabsf(x)-.42f,std::max(fabsf(y-.4f)-.42f,fabsf(x)-1.8f));auf(q,ton(1,.9f),.8f*ss(.16f,0.f,k)*ss(.24f,.30f,d));}
  if(m==3){auf(q,ton(1,.95f),.6f*strich(p.y-10.2f,.35f,.15f));auf(q,ton(1,.95f),.35f*ss(.22f,.06f,fabsf(remainderf(p.x,1.5f)))*(p.y<9.6f));}
  if(m==6)auf(q,ton(8,1.f),.4f*l);auf(q,ton(8,1.f),.40f*gl);return q;}
// ---- Saeulenstumpf mit Deckplatte 16x32 (Reihe 2: 9 a b c d, e/f farbiger Sockelrand)
static Tr saeule(V p){Tr t{1e9f,0};float w=atan2f(p.x,p.z),r=hypotf(p.x,p.z);
  u(t,qu(p,{0,.7f,0},{7.5f,.7f,6.6f},.3f),2);u(t,qu(p,{0,1.5f,0},{6.2f,.8f,5.5f},.3f),1);u(t,rad(p,2.8f,4.6f,.8f),1);
  float R=mixf(4.3f,5.3f,ss(3,27,p.y)),fl=.38f*powf(fabsf(cosf(w*6)),.6f);u(t,std::max((r-R-.2f+fl)*.7f,std::max(2.f-p.y,p.y-27.5f)),3);
  u(t,rad(p,25.6f,5.2f,.75f),1);u(t,qu(p,{0,27.9f,0},{6.4f,.9f,5.8f},.4f),1);u(t,qu(p,{0,30.3f,0},{7.45f,1.6f,6.7f},.45f),4);return t;}
static Pkt saeulef(int m,V p,V n,float l,float gl){float X=fabsf(p.x),g=.10f*(fbm(X*.8f,(p.y+p.z)*.8f,0,0,530)-.5f)+.04f*(rau(X*3,(p.y+p.z)*3,0,0,531)-.5f);
  if(m==2){float e=std::min(7.5f-X,6.6f-fabsf(p.z));(void)e;return ramp({9,15,14},.15f+.95f*l+g,1.05f);}
  Pkt q=ramp({9,10,11,12,13},.04f+.86f*l+g);
  if(m==4&&n.y>.7f){float Z=p.z*1.0f,e=std::min(7.45f-X,(6.7f-fabsf(Z)));float i=e-1.5f;q=ramp({10,11,12,13},.86f+g);if(i>0){q=ramp({10,11,12},.72f+g*1.3f);auf(q,ton(10,.95f),.55f*ss(.7f,.1f,i)*(Z<0?1.f:.3f));
      float ro=X+fabsf(Z);auf(q,ton(10,.9f),.7f*strich(ro-3.6f,.13f,.2f));auf(q,ton(13,1.f),.4f*strich(ro-3.25f,.08f,.2f)*(Z>0));auf(q,ton(10,.9f),.7f*ss(1.25f,1.0f,ro));auf(q,ton(10,.9f),.6f*ss(.62f,.4f,hypotf(X-4.4f,fabsf(Z)-3.7f)));}
    auf(q,ton(10,.85f),.75f*strich(i,.10f,.16f));}
  if(m==3)auf(q,ton(9,.95f),.45f*ss(24.5f,27.f,p.y));auf(q,ton(13,1.05f),.25f*gl);return q;}
// ---- Wandleuchter mit zwei Oellampen: v quer (0..16), u ab Wand (0..16); ph = Phase
static Pkt leuchter(float v,float u,int ph){float b=fabsf(v-8),c=b-4.1f;float n=.10f*(fbm(b*.7f,u*.7f,0,0,540)-.5f);Pkt p=ton(1,.95f);
  if(u<7.8f){p=ramp({1,2,3,4},.58f+n+.34f*ss(2.2f,1.3f,u)-.42f*ss(3.f,7.8f,u));auf(p,ton(1,.95f),.9f*ss(.55f,.25f,u));auf(p,ton(1,.95f),.5f*strich(u-2.1f,.08f,.16f));auf(p,ton(2,1.f),.35f*ss(.4f,.1f,b));}
  float sr=hypotf(c/3.5f,(u-10.4f)/(u<10.4f?1.5f:4.6f));                        // Schalen
  if(u>7.4f){auf(p,ton(1,.9f),.7f);if(b<1.4f&&u<12.4f)auf(p,ramp({1,2,3},.55f+n-.05f*(u-8)),ss(1.4f,1.1f,b)*ss(12.4f,12.f,u));}
  if(sr<1){float t=.50f-.34f*ss(10.f,14.8f,u)+.26f*sqrtf(std::max(0.f,1-c*c/12.3f))+n+.18f*ss(.0f,-2.5f,c)*0;Pkt q=ramp({1,2,3,4},t);auf(q,ton(4,1.05f),.8f*strich(hypotf(c/3.1f,(u-10.2f)/1.15f)-.98f,.07f,.1f)*ss(11.8f,10.8f,u));auf(q,ton(5,1.f),.9f*ss(1.f,.85f,hypotf(c/2.8f,(u-10.2f)/.95f)));auf(q,ton(1,.95f),.75f*strich(u-12.5f+.10f*c*c,.12f,.2f));auf(p,q,ss(1.f,.93f,sr));}
  float hoch=ph==1?7.6f:ph==2?8.9f:8.3f,s=(10.9f-u)/hoch,w=ph==1?.35f:ph==2?-.3f:0;   // Flamme
  auf(p,ton(6,1.f),.20f*ss(6.f,1.5f,hypotf(c,(u-7.5f)*.8f)));
  float f;if(s<0)f=cl(1-hypotf(c/2.2f,(u-10.9f)/.9f),0,1);else if(s>1)f=0;else{float br=2.35f*powf(1-s,.75f)*(.75f+.9f*s*(1-s)*2.2f);f=cl(1-fabsf(c-w*sinf(s*3.6f))/(br+.02f),0,1);}
  if(f>0){Pkt q=ramp({5,7,6,6,8},.12f+f*.86f+.12f*ss(.6f,.1f,s)-.20f*ss(.5f,1.f,s));auf(p,q,ss(0,.16f,f));}
  auf(p,ton(1,.95f),.95f*std::max(ss(7.55f,7.85f,b),ss(15.4f,15.8f,u)));return p;}
// ---- Schlangensaeule in der Wand 16x32 (Reihe 2: 1..5): Kapitell, Auge, drei Windungen
static Pkt schlange(float x,float y){
  auto H=[](float x,float y){float h=0,X=fabsf(x-8);
    h=std::max(h,2.f*ss(0,.8f,-rund2(X,y-3.5f,7.9f,3.6f,.5f))-.8f*ss(0,.7f,-rund2(X,y-2.6f,5.7f,1.9f,.3f)));
    float cx[3]={0.f,.7f,-.2f};for(int i=0;i<3;i++){float a=(x-8-cx[i])/7.3f,yy=20.2f+4.4f*i+2.3f*(1-a*a)*1.f-2.f+(i==1?.35f:-.35f)*a*2;float q=(y-yy)/2.75f;if(fabsf(a)<1&&fabsf(q)<1)h=std::max(h,(2.6f-.2f*i)*sqrtf(1-q*q)*sqrtf(sqrtf(1-a*a)));}
    float r=hypotf(x-8.2f,(y-13.2f)*1.12f);if(r<6.9f){float to=1-powf((r-5.f)/1.9f,2);h=std::max(h,3.4f*sqrtf(std::max(0.f,to)));if(r<4)h=std::max(h,2.6f*sqrtf(1-r*r/16));}return h;};
  float h=H(x,y),n=.10f*(fbm(x*.7f,y*.7f,0,0,550)-.5f)+.05f*(rau(x*3,y*3,0,0,551)-.5f);if(y>8&&h<.25f){Pkt p=ramp({1,2},.35f+n+.2f*ss(.0f,.25f,h));if(y<24)auf(p,ton(1,.9f),.5f);auf(p,ton(1,.95f),.95f*std::max(ss(.5f,.2f,std::min(x,16-x)),ss(31.2f,31.6f,y)));return p;}
  float t=.56f+.62f*relief(H,x,y)+n;bool kap=y<7.2f;Pkt p=kap?ramp({2,3,4,5},t+.16f):ramp({1,2,3,4,5},t+.06f);
  if(!kap){float sc=.5f+.5f*sinf(x*3.1f+y*1.2f)*sinf(y*2.7f-x*.8f);auf(p,ton(2,1.f),.16f*ss(.55f,.8f,sc));auf(p,ton(1,.9f),.55f*ss(.9f,.25f,h));
    float r=hypotf(x-8.2f,(y-13.2f)*1.12f);if(r<3.95f){Pkt q=ramp({3,4,5},.62f-.30f*(y-13.2f)/-3.5f*-1.f+n);float ir=hypotf(x-8.2f,(y-13.4f)*1.05f);auf(q,ramp({1,2},.4f*ss(1.4f,2.5f,ir)),ss(2.75f,2.45f,ir));auf(q,ton(5,1.15f),.95f*ss(.85f,.55f,hypotf(x-7.3f,y-12.2f)));auf(q,ton(1,.92f),.85f*ss(3.35f,3.9f,r));auf(p,q,ss(3.95f,3.8f,r));}}
  else auf(p,ton(1,.95f),.9f*ss(6.8f,7.15f,y));
  auf(p,ton(1,.95f),.9f*ss(.4f,.12f,std::min(x,16-x))*(kap?.35f:1.f));auf(p,ton(1,.95f),.9f*ss(31.3f,31.7f,y));return p;}
// ---- Tuersturz 32x8 (Reihe 2: 9 a b c d, f Einlage)
static Pkt sturz(float x,float y){float a=fabsf(x-16);float n=.10f*(fbm(a*.6f,y*.8f,0,0,560)-.5f)+.04f*(rau(a*3,y*3,0,0,561)-.5f);
  auto H=[](float x,float y){float a=fabsf(x-16);float d=std::min(-rund2(a,y-3.6f,15.4f,3.65f,.4f),(17.8f-a-(2.6f-y)*.9f)*.74f);float h=1.6f*ss(0,.9f,d);float e=-rund2(a-8.7f,y-3.9f,4.6f-.0f,1.55f,.3f);e=std::min(e,(13.6f-a-(3.6f-y)*.7f)*.8f);h-=1.3f*ss(-.1f,.45f,e);
    float k=std::min(3.6f-a-ss(4.f,8.f,y)*3.7f,y-.9f);k=std::max(k,std::min(5.4f-a-(y>3.2f?(y-3.2f)*1.6f:0.f),std::min(y-1.7f,4.6f-y)));h=std::max(h,2.6f*ss(-.1f,.9f,k));return h;};
  float d=std::min(-rund2(a,y-3.6f,15.4f,3.65f,.4f),(17.8f-a-(2.6f-y)*.9f)*.74f);Pkt p=y<1.f&&a>15?mauer(y,a):ton(9,.92f);
  if(d>-.1f){Pkt q=ramp({10,11,12,13},.66f+.62f*relief(H,x,y)+n);float e=std::min(-rund2(a-8.7f,y-3.9f,4.6f,1.55f,.3f),(13.6f-a-(3.6f-y)*.7f)*.8f);if(e>0){Pkt k=ton(15,1.f+.9f*n+.25f*ss(-1.f,1.4f,y-3.9f));auf(k,ton(9,.9f),.7f*ss(.55f,.05f,y-2.4f));auf(q,k,ss(0,.15f,e));}auf(q,ton(9,.92f),.8f*strich(e,.09f,.16f));
    float k=std::min(3.6f-a-ss(4.f,8.f,y)*3.7f,y-.9f);k=std::max(k,std::min(5.4f-a-(y>3.2f?(y-3.2f)*1.6f:0.f),std::min(y-1.7f,4.6f-y)));if(k>-.4f){auf(q,ton(9,.92f),.85f*ss(-.36f,-.12f,k)*ss(.12f,-.04f,k));if(k>0){auf(q,ramp({11,12,13},.72f+.5f*relief(H,x,y)+n),ss(0,.15f,k));auf(q,ton(10,.95f),.55f*ss(.75f,.5f,fabsf(a)+fabsf(y-3.2f)));}}
    auf(p,q,ss(-.05f,.12f,d));auf(p,ton(9,.92f),.85f*strich(d,.10f,.16f)*ss(.3f,.8f,y));}
  auf(p,ton(9,.95f),ss(7.25f,7.5f,y)*(a>3?1.f:.7f));return p;}
static void dinge(std::vector<Bild>&B,const char*){
  auto R=[](std::function<Tr(V)>f,std::function<Pkt(int,V,V,float,float)>c,float cx,float cy,float k,int w,int h,bool sy=true,float sch=.6f){Moebel M{f,c,cx,cy};M.kipp=k;M.symm=sy;M.schatten=sch;return aus(rendere(M,w,h));};
  std::vector<Bild> L={{"bo_gelv",2,1,gel_v},{"bo_gelh",1,3,gel_h},{"bo_pfo",2,2,[](float x,float y){return gel_pf(x,y,false,false);}},{"bo_pfu",2,3,[](float x,float y){return gel_pf(x,y,false,true);}},
   {"bo_kuo",2,2,[](float x,float y){return gel_pf(x,y,true,false);}},{"bo_kuu",2,3,[](float x,float y){return gel_pf(x,y,true,true);}},{"bo_geld",1,1,gel_d},
   {"bo_mond",4,6,[](float x,float y){return schiefer(x-32,y);}},{"bo_laib",1,2,laibung},{"bo_rot",1,1,rotstein},{"bo_wriss",2,2,mauerriss},{"bo_brboden",3,3,bruchboden},
   {"bo_rautpl",2,2,rautenplatte},{"bo_block",2,2,block},{"bo_pfeil",2,2,pfeilkasten},{"bo_maul",2,2,maul},{"bo_kalt",2,2,R(kalt,kaltf,8,11.7f,.90f,2,2)},
   {"bo_gtruhe",4,3,R(gtruhe,gtruhef,16,17.2f,.86f,4,3)},{"bo_kessel",4,4,R(kessel,kesself,16,20.0f,.92f,4,4)},{"bo_ritter",2,3,R(ritter,ritterf,8,19.6f,.70f,2,3)},{"bo_saeule",2,4,R(saeule,saeulef,8,25.6f,.90f,2,4)},
   {"bo_schlange",2,4,schlange},{"bo_sturz",4,1,sturz}};
  for(int i=0;i<3;i++){std::string z=i==0?"":i==1?"b":"c";L.push_back({"bo_leuo"+z,2,2,[i](float x,float y){return leuchter(x,y,i);}});L.push_back({"bo_leus"+z,2,2,[i](float x,float y){return leuchter(y,x,i);}});}
  B.insert(B.end(),L.begin(),L.end());}
