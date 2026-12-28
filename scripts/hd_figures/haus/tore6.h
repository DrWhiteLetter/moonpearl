// Oeffnungen in der Hoehlenwand: Tore, Steinverschluss, Schloss, Treppe, bruechige Stelle. Koordinaten u = Tiefe ab Krone, w = Abstand von der Mitte (-16..16).
#pragma once
#include "fels6.h"
enum{OFFEN,VERSCHLUSS,BRUECHIG,AUSGANG,STIEGE};
// ph = Lage der geraden Wand (v = w+16+ph); quer: Krone oben, sonst links
static Feld6 torfeld6(int art,bool quer,int typ,float ph){
  Feld6 F=gerade6(art,quer,4);F.S.clear();std::vector<Stein6>S;reihe6(S,art,quer,-20,60);
  auto uw=[=](float x,float y,float&u,float&w){u=quer?y:x;w=(quer?x:y)-16;};
  for(auto q:S){(quer?q.x:q.y)-=ph;float u,w;uw(q.x,q.y,u,w);w=fabsf(w);
    bool weg=typ==BRUECHIG?(w<7.5f&&u<22):typ==STIEGE?w<17:(u>8&&u<23&&w<14.5f)||(u<8&&w<14)||(typ==AUSGANG&&w<14);if(!weg)F.S.push_back(q);}
  auto neu=[&](float u,float w,float ru,float rw,float top,float fall,int s){for(int i=0;i<(w?2:1);i++){float a=i?-w:w;F.S.push_back({quer?a+16:u,quer?u:a+16,quer?rw:ru,quer?ru:rw,top,fall,s,w==0,quer?1:0});if(i)F.S.back().s=s;}};
  int o=quer?0:17;
  if(typ==OFFEN||typ==VERSCHLUSS){
    if(art==1){neu(3.9f,4,4.2f,4.25f,15,4,321);neu(4.f,12,4.1f,4.25f,15,3.8f,322);}
    else if(ph==0)neu(3.6f,0,4.3f,9.2f,13.2f,4.4f,402+o);else {neu(4.0f,8.2f,4.5f,8.6f,13.6f,4.6f,403+o);}
    neu(12.0f,12.9f,4.5f,3.6f,12.2f,4.2f,404+o);neu(20.0f,13.0f,4.2f,3.7f,9.2f,4.0f,405+o);
  }else if(typ==AUSGANG){
    neu(3.6f,12.6f,4.2f,4.4f,13.6f,4.6f,420);neu(11.6f,12.8f,4.4f,4.2f,11.6f,4.2f,421);neu(19.6f,12.4f,4.2f,4.0f,9.f,4.0f,422);neu(27.0f,12.0f,3.8f,3.8f,4.8f,3.6f,423);
    neu(4.4f,4.2f,4.2f,4.4f,6.0f,2.6f,424);
  }else if(typ==STIEGE){for(int k=0;k<4;k++)neu(k==0?4.0f:4.1f+8*k-.3f*k,12.8f,k==3?3.6f:4.2f,3.2f,16.f-2.6f*k,3.4f,440+k);
  }else if(typ==BRUECHIG){ // zerbrochene kleine Brocken
    float P[][4]={{4.2f,-1,4.6f,8.0f},{11.2f,-4.6f,3.4f,3.4f},{10.6f,1.2f,2.9f,3.1f},{12.0f,5.6f,3.3f,2.7f},{16.4f,-1.6f,2.8f,2.9f},{17.4f,3.2f,2.9f,2.6f},{16.6f,-6.2f,2.6f,2.4f},{20.6f,-4.4f,2.9f,3.0f},{21.2f,1.0f,2.7f,2.9f},{20.4f,6.2f,3.0f,2.6f}};int k=0;
    for(auto&p:P){float u=p[0],w=p[1];F.S.push_back({quer?w+16:u,quer?u:w+16,quer?p[3]:p[2],quer?p[2]:p[3],u<8?13.f:11.f-.32f*(u-8),3.6f,430+k++,false,0});}
  }
  F.grund=[=](float x,float y){float u,w;uw(x,y,u,w);w=fabsf(w);if((typ==OFFEN||typ==VERSCHLUSS)&&w<12&&u>5&&u<24.5f)return -6.f;if(typ==AUSGANG&&w<11)return u<5?1.f:-1.f;if(typ==STIEGE&&w<17)return .6f;return hang6(art,u);};
  F.korn=[=](float x,float y,float&a,float&b){float u,w;uw(x,y,u,w);if(typ!=BRUECHIG)w=fabsf(w);a=quer?w:u;b=quer?u:w;};
  return F;}
// Zeichen auf dem Sturz: Pfeil nach oben (Treppe hinauf) oder unten
static void pfeil6(Pkt&p,float u,float w,bool hoch){w=fabsf(w);float d; // d < 0 innen
  if(hoch){d=std::min(std::max(w*.75f-(u-.9f)*.75f,u-5.6f),std::max(w-1.9f,u-9));}
  else{d=std::max(std::max(w*.72f-(8.1f-u)*.72f,2.9f-u),w-5.4f);}
  if(d>1.1f)return;auf(p,ton(9,.9f),.92f*ss(1.0f,.45f,d));float k=ss(.12f,-.12f,d);if(k>0){float r=ss(-.95f,-.35f,d);Pkt q=ton(14,.92f+.10f*rau(w*3,u*3)-.12f*(u-4)/4);auf(q,ton(13),.75f*r*(hoch?ss(6.5f,2.f,u)*.9f+.1f:ss(5.2f,3.f,u)));auf(p,q,k);}
}
static void loch6(Pkt&p,float u,float w,int art){ // Schwelle im dunklen Durchgang: zwei ausgetretene Stufen
  w=fabsf(w);p=ton(9,.98f);float n=fbm(u*.7f,w*.7f,0,0,91)-.5f;float a=u-(17.6f+.05f*w*w*.3f+.8f*n),b=u-(20.8f+.02f*w*w+.7f*n);
  if(a>0){Pkt q=ramp({9,10,11,12},(b>0?.44f+.34f*ss(1.4f,.2f,b)+.16f*n-.05f*b:.20f+.26f*ss(1.1f,.1f,a)+.14f*n-.05f*a)*(art?.75f:1));auf(p,q,ss(0.f,.3f,a)*ss(9.6f,7.4f,w));if(b<0)auf(p,ton(9),.7f*ss(-.7f,-.05f,b));}
}
static void treppe6(Pkt&p,float u,float w){w=fabsf(w);p=ton(9,.98f);const int N=5;float h=3.1f;
  for(int i=0;i<N;i++){float o=8.6f+i*h,br=3.8f+i*1.05f;if(u<o||u>=o+h)continue;float a=u-o,n=fbm(w*.8f,u*.8f,0,0,93+i)-.5f;
    float t=(.22f+.13f*i)+.16f*n;if(a<1.7f)t+=.10f+.16f*ss(1.0f,1.6f,a);else t*=.42f;t-=.12f*ss(.35f,.0f,fabsf(w-(i%2?1.7f:3.1f)-.4f*n));   // Trittflaeche hell, Stirn dunkel
    auf(p,ramp({9,10,11,12,13},t),ss(br+.15f,br-.15f,w)*ss(.0f,.18f,a));}}
struct Tor6{int art=0;bool quer=true;int typ=OFFEN;float ph=0;int zeichen=0;bool stufen=false;bool nurunten=false;bool schloss=false;};
static void schloss6(Pkt&p,float u,float w){ // Metalltuer mit Schluessellochplatte, Lage u 7..23
  float W=fabsf(w),d=-rund2(W,u-15.2f,9.3f,7.9f,2.6f);if(d<-.4f)return;Pkt q=ton(9,.95f);
  if(d>.5f){float n=.5f*(rau(u*5,w*.8f,0,0,95)-.5f)+.3f*(fbm(u*.6f,w*.6f,0,0,96)-.5f);
    float X=fmodf(W+.0f,4.7f)-2.35f,f=-rund2(X,0,2.05f,9,.4f);float t=.55f+.16f*n+.30f*ss(-.9f,-1.8f,X)*ss(0,.3f,f)-.24f*ss(.9f,1.8f,X);q=ramp({9,15,14},t);q=[&]{Pkt z=q;hell(z,1.0f+.12f*ss(12.f,8.f,u));return z;}();auf(q,ton(9),.9f*ss(.16f,-.1f,f));
    for(float b:{10.4f,20.2f}){float e=fabsf(u-b)-1.25f;if(e<.2f){Pkt z=ramp({9,15,14},.80f+.25f*ss(.2f,-.8f,u-b)-.3f*ss(.2f,1.f,u-b)+.1f*n);float ni=hypotf(X,u-b);auf(z,ton(9),.5f*strich(ni-.75f,.05f,.18f));auf(z,ton(14,1.35f),ss(.6f,.2f,hypotf(X+.15f,u-b+.2f)));auf(q,ton(9),.8f*ss(.2f,.0f,e));auf(q,z,ss(.05f,-.12f,e));}}
  }
  float k=-rund2(w,u-15.4f,3.7f,3.3f,1.3f);if(k>-.5f){auf(q,ton(9),ss(-.5f,-.2f,k));if(k>0){Pkt z=ramp({10,11,12,13},.62f+.35f*ss(1.f,-2.5f,u-15.4f)-.25f*ss(.5f,3.f,u-15.4f));auf(z,ton(9),.55f*strich(k-.8f,.06f,.15f));float l=std::min(hypotf(w,u-14.7f)-1.05f,std::max(fabsf(w)-.35f-.16f*(u-14.6f),fabsf(u-16.1f)-1.35f));auf(z,ton(9,.8f),ss(.15f,-.12f,l));auf(q,z,ss(0.f,.2f,k));}}
  auf(p,q,ss(-.4f,.1f,d));}
// Steinplatte als Verschluss: grob behauen, oben breite Lichtfase, zwei schraege Schlitze
static void pfropf6(Pkt&p,float u,float w,int art){float W=fabsf(w),un=.5f*(rau(W*.7f,u*.7f,0,0,98)-.5f),d=-rund2(w,u-15.4f,10.6f-.10f*(u-15.4f)+un,7.7f+un,3.4f);if(d<-1)return;
  auf(p,ton(9,.95f),ss(-1.f,-.1f,d));if(d<0)return;float n=fbm(W*.45f,u*.45f,0,0,99)-.5f,k=rau(W*2.6f,u*2.6f,0,0,100)-.5f,dk=art?.86f:1;
  float t=.60f+.22f*n+.06f*k-.010f*(u-15);float f=ss(2.3f,1.5f,d),o=ss(3.f,-6.f,u-12.f);t+=f*(.34f*o-.30f*(1-o));t-=.16f*strich(d-2.0f,.10f,.25f);
  t-=.18f*ss(.84f,.92f,rau(W*1.2f,u*1.2f,0,0,101));float ri=fabsf(fbm(W*.3f+3,u*.3f,0,0,102)-.5f);t-=.24f*ss(.02f,.004f,ri)*ss(1.5f,2.5f,d);
  float a=(W-4.6f)*.80f+(u-15.6f)*-.60f,b=(W-4.6f)*.60f+(u-15.6f)*.80f,e=rund2(a,b,2.7f,1.15f,.9f);t+=.30f*ss(.9f,.25f,e)*ss(-.3f,1.f,b)-.25f*ss(.7f,.2f,e)*ss(.3f,-1.f,b);
  Pkt q=ramp({9,10,11,12,13},t*dk);auf(q,ton(9,.85f),ss(.18f,-.18f,e));auf(p,q,ss(0.f,.25f,d));}
// Ausgang ins Freie (Farbreihe 5: b Erde .. f Licht), u = 0 aussen
static Pkt licht6(float u,float w){float W=fabsf(w),h=ss(27.f,8.f,u),n=fbm(W*.55f,u*.55f,0,0,103)-.5f;
  float a=W*.9f+.9f*n,b=u*.8f;int i=(int)floorf(b/2.6f);float X=fmodf(a+(i&1?2.f:0)+40,4.f)-2,Y=b-2.6f*i-1.3f,d=-rund2(X,Y,1.95f,1.28f,.8f),z=hsh((int)floorf((a+(i&1?2.f:0))/4),i,104)-.5f;
  float t=h*(.92f-.0016f*W*W)+.16f*z*(1-.5f*h)+.16f*n+(.13f*ss(.55f,.1f,d)*(Y<0?1:-1))-.20f*ss(.12f,-.1f,d)*(1-.55f*h);
  t*=1-.45f*ss(6.5f,9.5f,W)*(1-.4f*h);Pkt p=ramp({11,12,13,14,15},t);auf(p,ton(9),.45f*ss(7.5f,10.f,W)*(1-.5f*h));Pkt g=boden6();schattig(g,9,.25f*ss(6.f,10.f,W));auf(p,g,ss(29.f,31.8f,u));return p;}
static void stiege6(Pkt&p,float u,float w){float W=fabsf(w);if(W>10.6f)return;float o=.9f,h=5.0f;int i=(int)floorf((u-o)/h);float a=u-o-h*i,un=.6f*(rau(W*.6f,i*3.f,0,0,105)-.5f);a+=un;
  float n=fbm(W*.5f,u*.5f,0,0,106)-.5f,k=rau(W*2.5f,u*2.5f,0,0,107)-.5f,t;const float tr=3.1f;float dz=1-.075f*i;
  if(a<tr){t=.66f+.18f*n+.05f*k+.22f*ss(tr-.9f,tr-.2f,a)-.26f*ss(.9f,.0f,a)-.10f*ss(2.2f,.2f,W)*ss(.3f,2.f,a);}
  else{t=.27f+.12f*n-.14f*ss(tr,h,a);}
  float c=fabsf(W-(i%2?5.6f:2.6f)-.5f*(rau(u,i*5.f,0,0,108)-.5f));if(i%3!=1)t-=.16f*ss(.22f,.05f,c);
  Pkt q=ramp({9,10,11,12,13},t*dz);auf(q,ton(9,.9f),.8f*ss(.16f,.02f,fabsf(a-tr-.12f)));auf(q,ton(9,.9f),ss(30.4f,31.3f,u));auf(p,q,ss(10.6f,10.1f,W));}
static Maler tor6(const Tor6&T){auto F=torfeld6(T.art,T.quer,T.typ,T.ph);Maler E=fels6(F),G=fels6(gerade6(T.art,T.quer,6));auto FF=std::make_shared<Feld6>(F);
  return [=](float x,float y){float u=T.quer?y:x,w=(T.quer?x:y)-16,W=fabsf(w);Pkt p=E(x,y);
    if(T.typ==OFFEN||T.typ==VERSCHLUSS){if(W<11.5f&&u>5.5f&&u<24){float h=hoehe6(*FF,x,y);if(h<2.5f){Pkt q;if(T.typ==VERSCHLUSS||T.schloss)q=ton(9,.95f);else if(T.stufen)treppe6(q,u,w);else loch6(q,u,w,T.art);auf(p,q,ss(2.5f,1.2f,h));}}}
    if(T.typ==VERSCHLUSS)pfropf6(p,u,w,T.art);
    if(T.typ==AUSGANG){float h=hoehe6(*FF,x,y);if(W<10.5f&&h<2.f&&u>7){Pkt q=licht6(u,w);if(u<8)q=ton(13);auf(p,q,ss(2.f,1.f,h));}
      if(u<8&&W<8){float n=fbm(W*.6f,u*.6f,0,0,109)-.5f;Pkt q=ramp({9,10,11,12,13},.80f+.35f*n+.12f*ss(2.f,7.f,u)-.5f*ss(.8f,.0f,u));float f=std::min(fabsf(W-2.9f-.5f*n),fabsf(u-(W<2.9f?4.8f:3.4f)-.6f*n));auf(q,ton(9,.9f),.7f*ss(.35f,.08f,f));auf(p,q,ss(8.f,7.f,W));}
}
    if(T.typ==STIEGE){if(u>=24){p.g[11]+=p.g[14]*.95f;p.g[14]=0;}stiege6(p,u,w);float r=16-W;auf(p,ton(9,.9f),ss(.9f,.2f,r));return p;}
    if(T.schloss)schloss6(p,u,w);
    if(T.zeichen)pfeil6(p,u,w,T.zeichen>0);
    if(T.typ==BRUECHIG){float z=.9f*(fbm(u*.5f,7.3f,0,0,97)-.5f)*7+1.2f*sinf(u*1.1f),d=fabsf(w-z)*.8f;auf(p,ton(9,.8f),.9f*ss(.42f+.02f*(u-8),.12f,d)*ss(8.4f,10.5f,u));
      for(int i=0;i<4;i++){float u0=10+i*3.6f,s=i%2?-1:1,L=3.4f+hsh(i,5)*2.4f,t=(w-z)*s;float e=fabsf(u-u0-(hsh(i,6)-.3f)*t*.9f-.4f*sinf(t*2));auf(p,ton(9,.8f),.85f*ss(.32f,.08f,e)*ss(-.1f,.2f,t)*ss(L,L*.4f,t));}
      float r=std::min(8-W,std::min(u-8,24-u));if(W<8&&u>8&&u<24)auf(p,T.quer?G(x+T.ph,y):G(x,y+T.ph),ss(1.4f,.2f,r));return p;}
    float r=16-W;auf(p,T.quer?G(x+T.ph,y):G(x,y+T.ph),ss(1.5f,.2f,r));if(T.typ==AUSGANG&&u>=24&&W>=8){p.g[2]+=p.g[14];p.g[14]=0;}
    return p;};}
