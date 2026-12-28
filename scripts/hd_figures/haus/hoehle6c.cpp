// Hoehlen: Rohre, Felshaufen, rissiger Boden, Treppchen, Leiste, Gelaenderbalken, Lichtboden, Eisnischen, Eiszapfen
#include "tore6.h"
static float wrap(float a,float P){a=fmodf(a+P*8.5f,P);return a-P/2;}
static Pkt um(Pkt p,std::initializer_list<int> v,std::initializer_list<int> n){Pkt q=leer();q.boden=p.boden;for(int c=0;c<16;c++)if(p.g[c]!=0){int z=c;auto a=v.begin(),b=n.begin();for(;a!=v.end();++a,++b)if(*a==c){z=*b;break;}q.g[z]+=p.g[c];}return q;}
// ---- Rohr (Farbreihe 5: 1 dunkel 2 3 4 5 hell), w quer -8..8, s laengs (Muffe alle 8)
static Pkt rohr(float w,float s){w=fabsf(w);if(w>8)w=8;float a=fabsf(wrap(s-4,8)),r=6.35f+.35f*ss(1.05f,.75f,a),q=w/r;Pkt p=ton(1,.95f);if(q>=1)return p;
  float z=sqrtf(1-q*q),n=.10f*(fbm(w*.6f,s*.75f,0,6,501)-.5f)+.05f*(rau(w*3,s*3,0,24,502)-.5f);float t=.10f+.88f*powf(z,1.5f)+n;t-=.13f*strich(a-1.15f,.10f,.25f)+0;t+=.10f*ss(.9f,.5f,a);t-=.16f*ss(.80f,.88f,rau(w*1.3f,s*1.25f,0,10,503));
  p=ramp({2,3,4,5},t,1.f+.08f*ss(.9f,1.f,t));auf(p,ton(1,.95f),.8f*ss(.16f,.03f,fabsf(a-1.05f)));auf(p,ton(5,1.12f),.35f*ss(1.5f,.4f,w));auf(p,ton(1,.95f),ss(.93f,1.f,q));return p;}
// Knie 16x16: Rohr kommt von links und geht nach unten (sx, sy spiegeln)
static Pkt knie(float x,float y,bool sx,bool sy){if(sx)x=16-x;if(sy)y=16-y;float w,s;if(x<8&&y<8){w=8-y;s=x;}else if(x>=8&&y>=8){w=x-8;s=y;}
  else if(x>=8){w=hypotf(x-8,8-y);s=4+2.2f;}else{float a=std::max(.01f,8-x),b=std::max(.01f,y-8);w=powf(powf(a,-6)+powf(b,-6),-1/6.f);s=4+2.2f;}
  Pkt p=rohr(w,s);if((x>=8)!=(y>=8)){float d=fabsf((x-8)-(8-y));(void)d;}return p;}
// Trichter: s = 0 Muendung .. 48 Rohr, w quer -16..16
static Pkt trichter(float s,float w){float W=fabsf(w);
  float hb=s<3?11.2f+1.25f*(s-.4f):s<28?14.9f:s<45?14.9f-8.4f*(s-28)/17:6.5f;hb=std::min(hb,14.9f);float d=hb-W;d=std::min(d,s-.6f);if(s>45)d=8-W;
  float n=.14f*(fbm(W*.5f,s*.5f,0,0,511)-.5f)+.05f*(rau(W*3,s*3,0,0,512)-.5f);Pkt p;
  if(d<0){p=boden6(7);schattig(p,1,.75f*ss(-2.6f,0.f,d));return p;}
  float in=(s<18?8.6f:8.6f-(s-18)*.17f);if(s>40)in=std::max(3.3f,in-(s-40)*.25f);  // Oberseite
  float t;if(W<in){t=.80f+n+.10f*ss(in-1.2f,in-.3f,W);}else t=.60f-.50f*(W-in)/std::max(1.f,hb-in)+n;
  p=ramp({2,3,4,5},t);auf(p,ton(1,.9f),.35f*strich(W-in,.07f,.22f));
  if(s>16.9f&&s<42&&W<in){ // eingravierte Blume mit Stiel
    float X=W,Y=s-24.6f,g=99;for(int i=0;i<3;i++){float a=(i-1)*1.15f,cx=2.9f*sinf(a),cy=-2.9f*cosf(a);float ex=X-fabsf(cx),ey=Y-cy,ca=cosf(a),sa=sinf(a);float u1=ex*ca+ey*sa,v1=-ex*sa+ey*ca;g=std::min(g,fabsf(hypotf(u1/1.15f,v1/2.0f)-1)*1.1f);}
    g=std::min(g,fabsf(hypotf(X,Y)-.9f));float st=std::max(fabsf(X-1.35f)-.05f,std::max(1.6f-Y,Y-11.f));if(Y>1.6f&&Y<11.2f)g=std::min(g,std::max(st,0.f));g=std::min(g,Y>10.4f?fabsf(hypotf(X,Y-11.6f)-1.35f):99.f);
    auf(p,ton(5,1.1f),.55f*ss(.62f,.30f,g));auf(p,ton(3,.92f),.95f*ss(.36f,.12f,g));
    for(float k:{20.2f,31.f}){float r=hypotf(W-(k<20?6.3f:5.0f),s-k);auf(p,ton(3,.9f),ss(1.0f,.7f,r));auf(p,ton(5,1.12f),ss(.62f,.3f,hypotf(W-(k<20?6.3f:5.0f)+.2f,s-k+.2f)));}
    float zk=s-18.0f-.55f*fabsf(wrap(w,2.6f));auf(p,ton(3,.95f),.8f*ss(.35f,.1f,fabsf(zk)));}
  // Muendung: ovales Loch mit Lippe
  float e=powf(powf(fabsf(s-8.9f)/7.35f,4.f)+powf(W/12.7f,4.f),.25f);float dl=(1-e)*8;if(e<1.16f&&s<17.2f){Pkt l=ramp({2,3,4,5},.55f+.40f*ss(3.f,13.f,s)-.03f*W+n);auf(p,l,ss(-1.3f,-1.05f,dl));auf(p,ton(1,.95f),.7f*strich(dl+1.2f,.06f,.2f));}
  if(dl>0){Pkt l=ton(1,1.f);auf(l,ramp({1,2,3},.95f*ss(5.4f,1.4f,s)*ss(12.5f,8.f,W)+n),ss(6.2f,4.4f,s+.4f*sinf(w*2.4f)));auf(p,l,ss(0.f,.3f,dl));}
  if(s>=42.5f){float k=ss(44.2f,45.f,s);auf(p,rohr(w,s),k);auf(p,ton(1,.95f),.85f*ss(.28f,.05f,fabsf(s-44.4f))*(W<6.8f));}
  auf(p,ton(1,.95f),ss(.95f,.55f,d)*(s<45));return p;}
// ---- Felshaufen (Farbreihe 5): Spalten spiegeln bei x = 8 und 16, Mitte alle 8 Punkte gleich
static Maler haufen(){Feld6 F;F.bw=4;F.bh=6;F.P=8;auto st=[&](float x,float y,float rx,float ry,float top,float fall,int s){F.S.push_back({x,y,rx,ry,top,fall,s,true,1});};
  for(int i=0;i<3;i++){float X=i==0?8:i==1?16:24;bool m=i==1;for(int k=0;k<5;k++){float y=8*k+(m?4.3f:8.2f);if(y>36)continue;st(X,y,4.4f,4.5f,(m?14.6f:14.0f)-(y<6?1.2f:0),3.0f,m?(k==0?540:541):542);}
    st(X,m?39.6f:40.6f,m?4.5f:4.4f,5.2f,m?10.2f:9.2f,3.6f,m?544:545);}
  for(int s=0;s<2;s++){auto R=[&](float x,float y,float rx,float ry,float top,int sd){Stein6 q{s?32-x:x,y,rx,ry,top,3.8f,sd,false,0};q.sym=false;F.S.push_back(q);};
    for(int k=0;k<4;k++)R(3.6f,8*k+11.8f,3.5f,4.5f,9.2f,546);R(4.6f,4.9f,3.6f,3.9f,8.6f,547);R(3.9f,38.6f,3.6f,4.4f,7.2f,548);
    R(5.8f,43.4f,3.7f,3.6f,5.4f,549);}
  st(12,44.2f,4.2f,3.3f,5.6f,3.6f,550);st(20,44.2f,4.2f,3.3f,5.6f,3.6f,550);
  F.grund=[](float x,float y){float a=std::min(x,32-x);return a>4&&y>5&&y<43?2.f:-1.f;};F.tiefe=[](float x,float y){return 12.f;};F.licht=[](float x,float y,float&a,float&b){a=(x<16?-1:1)*-.0f;b=-.95f;};
  F.korn=[](float x,float y,float&a,float&b){a=falt6(x+8);b=y;};Maler M=fels6(F);auto FF=std::make_shared<Feld6>(F);
  return [=](float x,float y){float X=x>16?32-x:x;if(X>15.98f)X=15.98f;Pkt p=um(M(X,y),{9,10,11,12,13},{1,6,2,3,4});float f=y>35?1-.030f*(y-35):1;hell(p,f*(X<6?.86f+.023f*X:1));
    float h=hoehe6(*FF,X,y);if(h<.35f){float m=9;for(int i=0;i<12;i++)for(float r:{.45f,.9f,1.6f,2.4f}){float w=i*.5236f;if(hoehe6(*FF,X+r*cosf(w),y+r*sinf(w))>.35f){m=std::min(m,r);}}p=boden6(7);schattig(p,1,m<.5f?.95f:cl(.85f-.28f*m,0,1)*(y>30?1:.7f));}return p;};}
// ---- gesprungener Boden: der echte Boden scheint durch, darauf Risse (Periode 16)
// Randsteine mit Periode 8, nur der Mittelstein jeder Kachel wechselt: jede Kachel passt an jede
static const float KR[][2]={{.5f,.3f},{8.5f,.3f},{.5f,8.3f},{8.5f,8.3f},{4.4f,-.6f},{12.4f,-.6f},{4.4f,7.4f},{12.4f,7.4f},{-.5f,4.3f},{7.5f,4.3f},{-.5f,12.3f},{7.5f,12.3f},{3.3f,3.7f},{12.2f,4.6f},{4.2f,12.6f},{11.4f,11.5f}};
static Pkt gesprungen(float x,float y){auto w=[&](float a,float b,int s){return 1.5f*(rau(a*.75f,b*.75f,6,6,s)-.5f)+.5f*(rau(a*2,b*2,16,16,s+1)-.5f);};float X=x+w(x,y,561),Y=y+w(x,y,563);
  auto kante=[&](float X,float Y){float d1=99,d2=99,ax=0,ay=0,bx=0,by=0;for(auto&k:KR)for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){float a=X-k[0]-16*i,b=Y-k[1]-16*j,d=hypotf(a,b);if(d<d1){d2=d1;bx=ax;by=ay;d1=d;ax=a;ay=b;}else if(d<d2){d2=d;bx=a;by=b;}}return (d2*d2-d1*d1)/(2*hypotf(ax-bx,ay-by));};
  float k=kante(X,Y),b=.12f+.36f*rau(x*.5f,y*.5f,4,4,565),k2=k-.22f;Pkt p=boden6();schattig(p,9,.30f*ss(1.6f,.3f,k));auf(p,ton(12,1.1f),.55f*ss(b+.35f,b,k2)*ss(b,b+.3f,k));
  auf(p,ton(9,.95f),ss(b+.12f,b-.12f,k));return p;}
// ---- Stufen (7 Tritt, 6 Kante) und geschnitzte Leiste (Reihe 2: 1 dunkel, 3, 4, 5)
static Pkt stufen(float x,float y){float a=fmodf(y,4),n=.16f*(fbm(x*.75f,y*1.5f,6,12,571)-.5f)+.08f*(rau(x*.5f,y*5,4,40,572)-.5f);Pkt p;
  if(a<1.15f){p=ramp({1,2},.35f+.5f*ss(.5f,1.1f,a));}else p=ramp({2,7,6},.42f+.42f*ss(1.2f,2.6f,a)+n+.25f*ss(.75f,.35f,4-a),1.02f);auf(p,ton(1,.9f),.9f*ss(.20f,.03f,std::min(a,4-a)));return p;}
static Pkt leiste(float x,float y,bool r){float X=r?8-x:x;(void)X;float a=x;Pkt p=ton(1,.95f);if(a>.55f&&a<7.45f){float n=.22f*(fbm(x*2.2f,y*.25f,0,2,575)-.5f)+.08f*(rau(x*6,y*.5f,0,4,576)-.5f);float t=.70f+n+.28f*ss(1.5f,.9f,a)-.34f*ss(6.2f,7.1f,a);
    float m=std::max(fabsf(a-3.95f),fabsf(wrap(y-4,8)))-0;float g=std::min(fabsf(m-1.95f),fabsf(m-.62f)+(m<1.2f?0:9));g=std::min(g,std::max(fabsf(a-3.95f)-.25f,0.f)+(m>1.95f?0:9));
    p=ramp({3,4,5},t);auf(p,ton(5,1.05f),.45f*ss(.62f,.32f,g)*ss(.1f,.4f,fabsf(m-1.95f)));auf(p,ton(3,.80f),.92f*ss(.34f,.12f,g));auf(p,ton(1,.95f),std::max(ss(.85f,.55f,a),ss(7.1f,7.4f,a)));}
  return p;}
// ---- waagrechter Gelaenderbalken 24 hoch, Trommeln alle 8 (Reihe 2)
static Pkt balken6(float x,float y){float n=.12f*(fbm(x*.75f,y*.6f,6,0,432)-.5f)+.05f*(rau(x*3,y*3,24,0,433)-.5f),w=fabsf(wrap(x,8));Pkt p=ton(9,.95f);
  if(y<17.4f){float q=(y-9.f)/8.35f;if(fabsf(q)<1){float z=sqrtf(1-q*q),t=cl(.10f+.95f*powf(cl(.55f*z-.60f*(q-.08f)+.22f,0,1),1.1f),0,1.05f)+n-.10f*ss(1.1f,.35f,w);p=ramp({9,10,11,12,13},.12f+.86f*t);auf(p,ton(9,.95f),std::max(.85f*ss(.36f,.08f,w),ss(.955f,1.f,fabsf(q))));}}
  else if(y>18.3f&&y<21.6f){float a=y-18.3f;p=ramp({9,10,11},.62f+n*1.4f+.34f*ss(.9f,.3f,a)-.35f*ss(1.7f,3.f,a));auf(p,ton(9,.95f),std::max(.8f*ss(.32f,.08f,w),std::max(ss(.22f,.02f,a),ss(3.0f,3.25f,a))));}
  return p;}
// ---- Palastboden mit Fensterlicht (Reihe 6: d Grund, a Licht, e Linie): 0 ganz, 1 oben links hell, 2 unten rechts hell
static Pkt lichtboden(float x,float y,int art){auto platte=[&](int g,int l,float h){float a=8-x,b=8-y,d=-rund2(a,b,7.6f,7.6f,1.6f),f=fbm(a*.5f,b*.5f,0,0,400)-.5f,k=rau(a*3,b*3,0,0,401)-.5f;Pkt p=ton(g,h+.10f*f+.04f*k);auf(p,ton(l,1.02f),.78f*ss(.55f,.75f,d)*ss(1.35f,1.12f,d));auf(p,ton(g,.78f),.7f*strich(d-1.5f,.07f,.22f));auf(p,ton(g,.72f),.92f*ss(.20f,-.08f,d));return p;};
  Pkt h=platte(10,14,1.03f);if(!art)return h;Pkt p=platte(13,10,1.f);float s=x+y-8;auf(p,h,art==1?ss(.35f,-.35f,s):ss(-.35f,.35f,s));return p;}
// schraege Fusskante am Palastfenster (Reihe 2) und Bodenrand (Reihe 3)
static Pkt schraegleiste(float x,float y){float d=(x+y)*.7071f,l=(x-y)*.7071f,n=.16f*(rau(l*.7071f+9,d*2,16,0,581)-.5f);Pkt p=ramp({10,11},.55f-.16f*(d-2.75f)+n);auf(p,ton(9,.95f),ss(5.9f,6.3f,d));auf(p,ton(13,1.f+.3f*n),ss(2.95f,2.7f,d));auf(p,ton(9,.8f),.6f*strich(d-3.0f,.05f,.2f));
  float b=hypotf(l,d-8.9f);if(b<1.1f)auf(p,ramp({9,11,14},1.05f-.6f*b+n),ss(1.1f,.8f,b));return p;}
static Pkt schraegfuss(float x,float y){float d=(x+y)*.7071f,l=(x-y)*.7071f,n=.16f*(rau(l*.7071f+9,d*2,16,0,583)-.5f),e=-rund2(l,d-3.1f,2.75f,1.7f,.7f);Pkt p=ton(13,1.f);auf(p,ton(9,.95f),.95f*ss(6.6f,5.1f,d));if(e>-.1f){Pkt q=ramp({9,15,15},1.05f-.17f*(d-1.6f)+n);auf(q,ton(9,.9f),.45f*ss(.55f,.2f,e));auf(p,q,ss(-.05f,.2f,e));}return p;}
// ---- Eisnische im Fels: v = 0 leer, 1 Daemon (Reihe 4: 1 2 3 7? 6 7 4, Augen 5). u ab Krone, w ab Mitte
struct Hf{float h;int m;};
static Hf daemon6(float w,float u){float W=fabsf(w);Hf r{-9,0};auto ku=[&](float cx,float cy,float a,float b,float h,int m){float q=(W-cx)*(W-cx)/(a*a)+(u-cy)*(u-cy)/(b*b);if(q<1){float z=h*sqrtf(1-q);if(z>r.h)r={z,m};}};
  auto ka=[&](float x0,float y0,float x1,float y1,float r0,float r1,float h,int m){float vx=x1-x0,vy=y1-y0,t=cl(((W-x0)*vx+(u-y0)*vy)/(vx*vx+vy*vy),0,1),q=hypotf(W-x0-vx*t,u-y0-vy*t)/mixf(r0,r1,t);if(q<1){float z=h*mixf(1,.7f,t)*sqrtf(1-q*q);if(z>r.h)r={z,m};}};
  ku(0,12.6f,4.6f,4.4f,5.2f,1);ku(0,17.4f,2.5f,3.8f,4.4f,2);ka(1.6f,14.8f,5.0f,13.6f,1.2f,.9f,3.6f,2);
  ka(4.2f,13.8f,8.2f,12.0f,2.08f,1.69f,3.0f,2);ka(8.2f,12.0f,11.2f,9.6f,1.69f,0.45f,2.8f,2);ka(8.0f,12.4f,10.6f,17.5f,1.43f,0.39f,2.4f,2);ka(6.2f,13.2f,7.2f,18.6f,1.43f,0.39f,2.6f,2);   // Schwingen
  ka(4.0f,15.6f,5.8f,19.0f,1.56f,1.69f,3.2f,2);ka(5.8f,19.0f,2.8f,21.6f,1.69f,0.65f,3.4f,2);                                                                        // Hauer
  ku(2.0f,15.9f,1.05f,.75f,6.f,3);ku(0,20.0f,1.2f,.9f,6.f,4);return r;}
static Maler nische6(bool daemon,bool quer){Tor6 T;T.quer=quer;T.ph=quer?0:0;auto F=gerade6(0,quer,4);std::vector<Stein6>S;for(auto q:F.S){float w=fabsf((quer?q.x:q.y)-16),u=quer?q.y:q.x;if(w<15.4f&&u<24)continue;S.push_back(q);}F.S=S;
  auto neu=[&](float u,float w,float ru,float rw,float top,int s){for(int i=0;i<2;i++){float a=i?-w:w;F.S.push_back({quer?a+16:u,quer?u:a+16,quer?rw:ru,quer?ru:rw,top,3.6f,s,false,0});}};
  neu(3.4f,5.2f,4.2f,5.6f,13.6f,601);neu(3.6f,14.6f,4.4f,4.6f,13.4f,602);neu(11.6f,15.2f,4.2f,2.9f,11.f,603);neu(18.6f,15.2f,4.2f,2.9f,9.f,604);
  F.korn=[=](float x,float y,float&a,float&b){float u=quer?y:x,w=fabsf((quer?x:y)-16);a=quer?w:u;b=quer?u:w;};Maler E=fels6(F),G=fels6(gerade6(0,quer,6));
  return [=](float x,float y){float u=quer?y:x,w=(quer?x:y)-16,W=fabsf(w);Pkt p=E(x,y);auto far=[&](std::initializer_list<int> r,float t){return ramp(r,t);};
    float d=-rund2(w,u-15.1f,12.7f,7.9f,2.6f);
    if(d>-1){Pkt q=ramp({9,10},.25f+.35f*ss(9.f,22.f,u)*ss(13.f,3.f,W)+.2f*(fbm(W*.5f,u*.5f,0,0,611)-.5f));auf(q,ton(9,.9f),.85f*ss(3.f,.4f,d));
      if(daemon){auf(q,ton(9,.9f),.55f*ss(12.f,5.f,hypotf(W,u-16)));const float e=.12f;Hf a=daemon6(w,u);if(a.h>-1){float gx=(daemon6(w+e,u).h-daemon6(w-e,u).h)/(2*e),gy=(daemon6(w,u+e).h-daemon6(w,u-e).h)/(2*e);gx=cl(gx,-4,4);gy=cl(gy,-4,4);float l=1/sqrtf(gx*gx+gy*gy+1),t=cl((-(-.80f)*gy*1.f+.62f)*l,0,1);(void)gx;
          Pkt k;if(a.m==3){k=ton(5,1.05f);auf(k,ton(4,1.2f),.8f*ss(.45f,.15f,hypotf(W-1.7f,u-15.7f)));}else if(a.m==4)k=ton(1,.8f);else k=ramp({2,6,7,4},(a.m==1?.18f:.02f)+1.02f*t);
          if(a.m<3)auf(k,ton(1,.95f),.85f*ss(.55f,.1f,a.h));if(a.m==1){float f=fabsf(W-.35f-.25f*sinf(u*2.2f));auf(k,ton(6,.9f),.5f*ss(.3f,.08f,f)*ss(15.f,12.f,u));}q=k;}}
      else{ // leere Fassung: zwei Paar Eisschalen um eine dunkle Mulde, Sims unten
        struct A{float cx,cy,rx,ry,b,a0;};for(A k:{A{0,13.2f,10.6f,8.6f,1.15f,.0f},A{0,13.6f,6.0f,6.2f,1.0f,.1f}}){float r=hypotf(W/k.rx,(u-k.cy)/k.ry),f=(r-1)*std::min(k.rx,k.ry);float b=k.b*ss(-1.0f,-.2f,-fabsf((u-k.cy-1.f)/k.ry))*1.0f;b=k.b*sqrtf(std::max(0.f,1-powf((u-k.cy)/(k.ry*1.02f),2)))*ss(.1f,.5f,W/k.rx);float e=b-fabsf(f);if(e>-.35f){Pkt z=ramp({10,11,12,13},.60f-.45f*f/std::max(.3f,b)-.028f*(u-10)+.15f*(rau(W*2,u*1.4f,0,0,613)-.5f));auf(q,ton(9,.9f),ss(-.35f,-.05f,e));auf(q,z,ss(-.02f,.2f,e));}}
        float s=-rund2(w,u-21.6f,5.6f,1.2f,.4f);if(s>-.3f){auf(q,ton(9,.9f),ss(-.3f,0.f,s));auf(q,ramp({10,11,12},.75f-.35f*(u-20.6f)),ss(0.f,.2f,s));}}
      auf(q,ton(9,.95f),ss(.5f,.0f,d));auf(p,q,ss(-.2f,.15f,d));
    }
    // Eiszapfen am Sturz
    float P=fmodf(W+.3f,3.4f)-1.7f;int i=(int)floorf((W+.3f)/3.4f);float L=2.2f+2.4f*hsh(i,7,615),v=u-6.6f,b=1.75f*(1-powf(cl(v/L,0,1),1.25f));if(W<12.6f&&v>-1.4f&&v<L){float e=b-fabsf(P);Pkt z=ramp({10,11,12,13},.92f-.22f*v/L-.24f*P-.3f*ss(.5f,.05f,e));auf(p,ton(9,.9f),ss(-.4f,-.1f,e)*ss(-1.f,.4f,v));auf(p,z,ss(-.05f,.2f,e)*ss(-1.4f,-.2f,v));}
    float r=16-W;auf(p,G(x,y),ss(1.2f,.15f,r));return p;};}
// ---- Eiszapfenfeld an der linken Wand, Periode 16: grosse Spitzen zeigen in den Raum
static Pkt zapfen(float x,float y){Pkt p=ramp({9,10},.35f+.3f*(fbm(x*.5f,y*.5f,0,8,621)-.5f)-.02f*x);auto sp=[&](float cy,float x0,float L,float b0,float hl,int s){float v=wrap(y-cy,16),a=(x-x0)/L;if(a>1)return;float b=b0*powf(1-std::max(a,0.f),.8f)*(1+.10f*sinf(a*17+s)),e=b-fabsf(v);if(e<-.5f)return;float q=v/std::max(.3f,b);
    float n=rau(x*.9f,v*2.4f+9,0,0,622+s)-.5f;float t=hl-.42f*q-.30f*std::max(a,0.f)+.24f*n+.18f*ss(.35f,.0f,fabsf(q+.35f))-.20f*ss(.18f,.0f,fabsf(q-.12f-.1f*sinf(a*9)));Pkt z=ramp({9,10,11,12,13},t);auf(p,ton(9,.92f),ss(-.5f,-.1f,e));auf(p,z,ss(0.f,.3f,e));};
  sp(0,1,13.5f,3.4f,.58f,1);sp(8,3,20.6f,5.0f,.78f,2);sp(3.2f,1,8.5f,2.0f,.80f,3);sp(12.8f,1,8.f,2.0f,.74f,4);
  float r=4.2f+1.5f*cosf((y-8)*.3927f)+1.1f*(rau(1,y*.5f,0,8,626)-.5f);if(x<r+.6f){float n=fbm(x*.5f,y*.5f,0,8,627)-.5f;Pkt z=ramp({10,11,12,13},.86f+.4f*n-.50f*ss(r-1.8f,r,x)+.10f*ss(2.f,.5f,x));auf(p,z,ss(r+.5f,r-.1f,x));}
  auf(p,ton(9,.9f),.7f*ss(22.8f,24.f,x));return p;}
static Maler nurp4(Maler f){return [=](float x,float y){return um(f(x,y),{9,10,11,12,13},{1,2,3,4,4});};}
int main(int,char**a){std::vector<Bild>B;
  B.push_back({"h6_rv",2,1,[](float x,float y){return rohr(x-8,y);}});B.push_back({"h6_rh",1,2,[](float x,float y){return rohr(y-8,x);}});
  B.push_back({"h6_rk1",2,2,[](float x,float y){return knie(x,y,false,false);}});B.push_back({"h6_rk2",2,2,[](float x,float y){return knie(x,y,true,false);}});B.push_back({"h6_rk3",2,2,[](float x,float y){return knie(x,y,true,true);}});
  B.push_back({"h6_rtv",4,6,[](float x,float y){return trichter(y,x-16);}});B.push_back({"h6_rth",6,4,[](float x,float y){return trichter(x,y-16);}});
  B.push_back({"h6_hf",4,6,haufen()});B.push_back({"h6_ri",2,2,gesprungen});B.push_back({"h6_tr",1,1,stufen});B.push_back({"h6_le",1,1,[](float x,float y){return leiste(x,y,false);}});B.push_back({"h6_gb",1,3,balken6});
  B.push_back({"h6_l0",1,1,[](float x,float y){return lichtboden(x,y,0);}});B.push_back({"h6_l1",1,1,[](float x,float y){return lichtboden(x,y,1);}});B.push_back({"h6_l2",1,1,[](float x,float y){return lichtboden(x,y,2);}});
  B.push_back({"h6_sl2",1,1,schraegleiste});B.push_back({"h6_sf",1,1,schraegfuss});
  auto N0=nische6(false,true),N1=nische6(true,true),L1=nische6(true,false);B.push_back({"h6_n0",4,3,N0});B.push_back({"h6_n1",4,3,nurp4(N1)});
  B.push_back({"h6_n2",3,4,[=](float x,float y){Pkt p=L1(23.999f-x,y);return x<16?um(p,{9,10,11,12,13},{1,2,3,4,4}):p;}});B.push_back({"h6_za",3,2,zapfen});
  schreibe(B,a[1]);}
