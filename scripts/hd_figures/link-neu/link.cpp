// Rendern: link <auftrag> ; Zeilen "K name yaw pitch roll ox oy sc augen mund zipfel bx by" / "B name yaw neig roll ox oy sc  hl3 hr3 fl3 fr3 hoch schwung"
// Ausgabe <name>.idx: 64x64 x (A,B,mix,shade,deckung)
#include "modell.h"
#include <string>
#include <thread>
#include <atomic>
static const float KAM=.36f; // Kameraneigung nach unten
static const int N=256,SS=4,T=64;
typedef float RGB[3];
static const float PAL[3][16][3]={
{{0},{255,255,255},{246,222,65},{189,106,32},{246,164,106},{41,41,41},{255,123,0},{197,24,32},{238,98,180},{57,148,106},{65,222,115},{82,148,16},{123,189,32},{230,148,82},{139,90,41},{197,131,246}},
{{0},{255,255,255},{246,222,65},{189,106,32},{246,164,106},{41,41,41},{255,123,0},{197,24,32},{238,98,180},{0,98,213},{139,164,238},{197,172,74},{255,222,131},{230,148,82},{205,98,32},{197,131,246}},
{{0},{255,255,255},{246,222,65},{189,106,32},{246,164,106},{41,41,41},{255,123,0},{197,24,32},{238,98,180},{189,16,32},{246,90,139},{156,123,222},{205,172,255},{230,148,82},{57,139,65},{197,131,246}}};
struct Farbe{float w[16];float s;}; // Gewichte je Index, Helligkeit
struct Probe{bool da;float z;int m;float g[16];}; // g: Gewicht*Helligkeit je Index
struct Szene{int art;Kopf k;Koerper b;Vorb v;};
static V inKopf(V p,const Kopf&K){p=p*(1/K.sc);p=ry(p,-K.yaw);p=rx(p,-K.pitch);p=rz(p,-K.roll);return p;}
static V inKoerper(V p,const Koerper&K){p=p*(1/K.sc);p=rz(p-V{0,3,0},-K.roll)+V{0,3,0};p=ry(p,-K.yaw);V q=p-V{0,3,0};q=rx(q,-K.neig);return q+V{0,3-K.hoch,0};}
static Tr karte(V p,const Szene&S,bool fein){if(S.art==0){Tr t=kopf(inKopf(p,S.k),S.k);t.d*=S.k.sc;return t;}Tr t=koerper(inKoerper(p,S.b),S.b,S.v,fein);t.d*=S.b.sc;return t;}
static bool strahl(const Szene&S,V o,V d,float&tt,int&m,bool fein,int n){float t=0;for(int i=0;i<n;i++){Tr r=karte(o+d*t,S,fein);if(r.d<.008f){tt=t;m=r.m;return true;}t+=r.d*.82f;if(t>(fein?44:24))return false;}return false;}
static float schatten(const Szene&S,V p,V l){float r=1,t=.25f;for(int i=0;i<14;i++){float d=karte(p+l*t,S,true).d;r=std::min(r,5*d/t);if(r<0)return 0;t+=cl(d,.2f,1);if(t>9)break;}return cl(r,0,1);}
static void misch(Probe&q,int a,int b,float m,float s){for(float&x:q.g)x=0;q.g[a]+=(1-m)*s;q.g[b]+=m*s;}
static void ueber(Probe&q,int a,int b,float m,float s,float al){for(float&x:q.g)x*=1-al;q.g[a]+=(1-m)*s*al;q.g[b]+=m*s*al;}
static float ei(float x,float y,float cx,float cy,float a,float b,float w=.10f){float d=sqrtf((x-cx)*(x-cx)/(a*a)+(y-cy)*(y-cy)/(b*b));return ss(1+w/a,1-w/a,d);}
static void gesicht(Probe&q,V p,const Kopf&K,float L){
  if(p.z<1.2f)return;float x=p.x,y=p.y;if(K.hase&&q.m!=M_FELL)return;
  // Wangenroete
  for(int s=-1;s<=1;s+=2){float a=ei(x,y,s*3.35f,-3.35f,1.15f,.75f,.9f);ueber(q,4,7,.38f,L,a*.55f);}
  for(int s=-1;s<=1;s+=2){float cx=s*2.05f,cy=-1.75f;float X=(x-cx)*s,Y=y-cy;
    if(K.augen==1){float bg=Y-.35f*(1-X*X)+.35f;float a=ss(.26f,.14f,fabsf(bg))*ss(1.35f,1.1f,fabsf(X));ueber(q,5,5,0,1,a);} // zu
    else if(K.augen==3){float bg=Y+.35f*(1-X*X)-.2f;float a=ss(.26f,.14f,fabsf(bg))*ss(1.35f,1.1f,fabsf(X));ueber(q,5,5,0,1,a);} // zusammengekniffen
    else{float h=K.augen==2?1.65f:1.42f;float a=ei(X,Y,0,0,1.08f,h);
      ueber(q,1,1,0,.97f-.25f*ss(.2f,1.3f,Y),a);
      float ix=-.12f+K.blickx*s,iy=-.1f+K.blicky;float r=K.augen==2?.66f:.8f;float ir=ei(X,Y,ix,iy,r,r*1.32f)*a;
      ueber(q,5,15,cl(.42f-.34f*(Y-iy)/1.1f,.08f,.8f),.98f,ir); // Iris unten heller
      ueber(q,5,5,0,.75f,ei(X,Y,ix,iy+.08f,r*.5f,r*.68f)*a);
      ueber(q,1,1,0,1,ei(x,Y,cx+(ix*s)-.3f,iy+.5f,.3f,.36f)*a);
      ueber(q,1,1,0,1,.75f*ei(x,Y,cx+(ix*s)+.3f,iy-.52f,.17f,.19f)*a);
      // Lidstrich mit Wimper
      float ob=h*sqrtf(std::max(0.f,1-X*X/1.35f));float li=ss(.34f,.16f,fabsf(Y-ob+.02f))*ss(1.42f,1.15f,fabsf(X-.12f));ueber(q,5,5,0,.9f,li*(Y>-.1f));
      float un=-h*sqrtf(std::max(0.f,1-X*X/1.2f));ueber(q,3,5,.4f,.9f,.45f*ss(.2f,.05f,fabsf(Y-un))*ss(1.0f,.7f,fabsf(X))*(Y<0));}
    // Braue
    float by=Y-(2.05f+(K.augen==2?.45f:0)-.16f*X*X+.22f*X*(K.mund==3?-1.4f:.2f));float br=ss(.32f,.18f,fabsf(by))*ss(1.35f,1.0f,fabsf(X-.1f));ueber(q,3,5,.35f,.8f,br*.9f);}
  if(K.hase)return;
  // Nase: Schattenpunkt, Mund
  ueber(q,3,3,0,.95f,.55f*ei(x,y,.22f,-3.42f,.42f,.17f));
  float my=y+4.45f;
  if(K.mund==0||K.mund==3){float s=K.mund==3?-1:1;float a=ss(.27f,.13f,fabsf(my-s*(.22f*x*x-.1f)))*ss(.95f,.75f,fabsf(x));ueber(q,7,5,.65f,.7f,a);}
  else{float hh=K.mund==2?.95f:.62f;float a=ei(x,my,0,-.05f,.85f,hh);ueber(q,7,5,.55f,.75f,a);ueber(q,7,8,.5f,1,a*ei(x,my,0,-.05f-hh*.55f,.6f,hh*.45f));ueber(q,1,1,0,.95f,a*ss(hh*.45f,hh*.62f,my));}
}
// Stofffalten und Straehnen: nur Licht und Farbe, der Umriss bleibt in jeder Pose gleich
static float welle(float t){float c=.5f+.5f*cosf(t);return c*c*(3-2*c);} // runder Ruecken, enges Tal
static float falten(int m,V q,const Szene&S){
  if(m==M_HUT){ // vom Bund aufsteigende Falten, quer gestauchter Zipfel, Mittelnaht
    float w=atan2f(q.x,q.z+.3f),vorn=ss(-3.2f,-.5f,q.z),hoch=q.y-2.6f+.24f*q.z;
    float a=.46f*welle(w*6.2f+1.1f*sinf(w*2.3f+.8f)+.34f*q.y+.6f)*ss(4.3f,.4f,hoch)*vorn;
    float b=.38f*welle(q.z*1.9f+q.x*.55f+.8f*sinf(q.x*.7f+q.y*.5f)+q.y*.9f)*ss(-1.2f,-3.6f,q.z);
    float c=.26f*welle(q.x*.75f+q.y*1.5f+q.z*.5f+1.6f*sinf(q.x*.45f))*ss(3.4f,5.2f,q.y)*vorn;
    return a+b+c;}
  if(m==M_HUTSAUM)return .10f*welle(atan2f(q.x,q.z)*13+q.y*1.2f);
  if(m==M_TUNIKA){
    for(int s=0;s<2;s++){V a=s?S.v.sr:S.v.sl,b=s?S.v.er:S.v.el,d=norm(b-a);float al=dot(q-a,d);V r=q-a-d*al;
      if(al>.35f&&len(r)<1.9f&&fabsf(q.x)>2.6f)return .24f*welle(al*3.3f+1.4f*atan2f(r.z,r.x*(s?1:-1))+.5f)*ss(.35f,.9f,al);}
    float w=atan2f(q.x,q.z);
    if(q.y>5.1f)return .38f*welle(w*5.2f+(q.x>0?-1:1)*(q.y-5.6f)*1.25f+.5f)*ss(8.4f,5.8f,q.y)+.10f*welle(q.y*2.6f+q.x*1.1f)*ss(5.6f,6.6f,q.y);
    return .30f*welle(w*9+1.5708f+S.b.schwung*2+.5f*sinf(w*3))*ss(5.0f,3.6f,q.y);}
  return 0;}
static float straehnen(V q,float&laengs){ // naechste Straehne: 0 Rille .. 1 Ruecken
  V s=q;s.x=fabsf(q.x);float d1=1e9f,d2=1e9f;int id=0,n=0;const Straehne*z=nullptr;V qq=q;
  auto nimm=[&](const Straehne&a,V p){float d=str(p,a);n++;if(d<d1){d2=d1;d1=d;id=n;z=&a;qq=p;}else if(d<d2)d2=d;};
  for(auto&a:STIRN)nimm(a,q);for(auto&a:SEITE)nimm(a,s);for(auto&a:NACKEN)nimm(a,s);
  V ach=z->b-z->a;laengs=cl(dot(qq-z->a,ach)/dot(ach,ach),0,1);V quer=norm(cross(ach,norm(qq-z->a-ach*laengs+V{0,0,.01f})));
  float t=dot(qq-z->a,quer)/z->r; // feine Haare laufen in der Straehne auf die Spitze zu
  float fein_=.5f+.5f*sinf(t*(5.2f+1.3f*(id%3))*(1+.8f*laengs)+id*1.7f);
  return ss(.0f,.42f,d2-d1)*.72f+.28f*fein_;}
static void farbe(Probe&q,V p,V n,V nl,const Szene&S,V d){
  static const V L=norm({-.55f,.95f,.75f});
  float tal=1;V qf=S.art==0?inKopf(p,S.k):inKoerper(p,S.b);
  if(!(S.art==0?S.k.hase:S.b.hase)&&(q.m==M_HUT||q.m==M_HUTSAUM||q.m==M_TUNIKA)){
    auto hf=[&](V a){return falten(q.m,S.art==0?inKopf(a,S.k):inKoerper(a,S.b),S);};const float e=.06f;float h0=hf(p);
    V g{(hf(p+V{e,0,0})-h0)/e,(hf(p+V{0,e,0})-h0)/e,(hf(p+V{0,0,e})-h0)/e};g=g-n*dot(g,n);float gl=len(g);if(gl>1.1f)g=g*(1.1f/gl);n=norm(n-g);
    float um=0;for(int i=0;i<4;i++){V r=i==0?V{.5f,0,0}:i==1?V{-.5f,0,0}:i==2?V{0,.5f,0}:V{0,-.5f,0};um+=hf(p+r)*.25f;}tal=cl(1-3.2f*(um-h0),.60f,1.12f);}
  float dif=cl(dot(n,L)*.62f+.38f,0,1);float sch=schatten(S,p+n*.12f,L);float ao=1;{float o=0,w=1;for(int i=1;i<=4;i++){float h=.22f*i*i*.6f+.1f;o+=w*(h-karte(p+n*h,S,true).d);w*=.62f;}ao=cl(1-o*.62f,.32f,1);}
  float him=.5f+.5f*n.y;float l=dif*(.45f+.55f*sch);
  float hell=cl(.36f+.80f*l+.12f*him,0,1.25f)*mixf(.62f,1,ao)*tal; // 0.3..1.2
  float fr=powf(1-cl(-dot(n,d),0,1),3);V H=norm(L-d);float sp=powf(cl(dot(n,H),0,1),28)*sch;
  float k=ss(.38f,1.05f,hell); // Licht/Schatten fuer den Farbwechsel
  float ks=ss(.30f,1.36f,hell); // Stoff: Falten sollen auch im vollen Licht zeichnen
  V q0=S.art==0?inKopf(p,S.k):inKoerper(p,S.b);
  if(S.art==1&&S.b.hase){if(q.m==M_HAND||q.m==M_STIEFEL||q.m==M_SOHLE||q.m==M_STULPSTIEFEL)q.m=M_FELLHELL;else if(q.m==M_HAUT||q.m==M_STULPE||q.m==M_HEMD||q.m==M_HOSE)q.m=M_FELL;}
  if(S.art==0&&S.k.pitch<-2&&(q.m==M_HUT||q.m==M_HUTSAUM)&&q0.z>3.2f&&q0.y<3.f)q.m=M_HAAR; // Kopf im Nacken: Bund von unten nicht zwischen den Straehnen zeigen
  switch(q.m){
  case M_HAUT:misch(q,3,4,mixf(.72f,1,ss(.25f,.65f,hell)),mixf(.90f,1.09f,k));if(S.art==0){gesicht(q,q0,S.k,mixf(.85f,1.05f,k));}break;
  case M_HAND:misch(q,13,13,0,mixf(.68f,1.12f,k));break;
  case M_HAAR:{float la,st=straehnen(q0,la);float gl=ss(.70f,1,1-fabsf(n.y-.42f)*1.4f)*sch;
    float ton=cl(.10f+.62f*k+.34f*(st-.55f)+.26f*gl*st-.10f*ss(.65f,1,la),0,1);misch(q,3,2,ton,mixf(.74f,1.05f,k)*mixf(.80f,1.03f,st)+.12f*gl*st);break;}
  case M_HUT:misch(q,9,10,cl(ks*.90f-.10f,0,1),mixf(.50f,1.06f,ks));break;
  case M_HUTSAUM:{misch(q,9,10,cl(k*.5f,0,1),mixf(.46f,.88f,k));break;}
  case M_TUNIKA:misch(q,9,10,cl(ks*.84f-.08f,0,1),mixf(.48f,1.05f,ks));break;
  case M_SAUM:misch(q,9,2,.42f*k+.25f,mixf(.55f,1.0f,k));break;
  case M_FELL:misch(q,8,1,mixf(.05f,.42f,k),mixf(.72f,1.10f,k));if(S.art==0)gesicht(q,q0,S.k,1);break;
  case M_FELLHELL:misch(q,1,8,mixf(.42f,.06f,k),mixf(.75f,1.0f,k));break;
  case M_OHRINNEN:misch(q,8,7,.22f,mixf(.72f,1.05f,k));break;
  case M_GUERTEL:misch(q,3,3,0,mixf(.36f,.80f,k)+.35f*sp);break;
  case M_SCHNALLE:misch(q,3,2,mixf(.35f,1,k),mixf(.75f,1.06f,k));if(sp>.2f)ueber(q,1,1,0,1,cl(sp,0,1)*.8f);break;
  case M_HEMD:misch(q,1,4,mixf(.55f,.16f,k),mixf(.66f,1.0f,k));break;
  case M_HOSE:misch(q,1,4,mixf(.6f,.3f,k),mixf(.55f,.95f,k));break;
  case M_STULPE:misch(q,3,3,0,mixf(.42f,.92f,k)+.25f*sp);break;
  case M_STIEFEL:misch(q,3,7,.22f,mixf(.42f,.92f,k)+.45f*sp);break;
  case M_STULPSTIEFEL:misch(q,3,4,.35f,mixf(.55f,.98f,k));break;
  case M_SOHLE:misch(q,5,3,.4f,mixf(.6f,.9f,k));break;}
  float rim=fr*ss(-.2f,.6f,n.y)*.22f;for(float&x:q.g)x*=1+rim;
}
static void rechne(const Szene&S,float*out){
  std::vector<Probe>B(N*N);float cp=cosf(KAM),sp=sinf(KAM);V d{0,-sp,-cp},up{0,cp,-sp};
  float cx=S.art==0?S.k.ox:S.b.ox,cy=S.art==0?S.k.oy:S.b.oy;
  for(int y=0;y<N;y++)for(int x=0;x<N;x++){Probe&q=B[y*N+x];memset(&q,0,sizeof q);float sx=(x+.5f)/16-8-cx,sy=8-(y+.5f)/16-cy;V o=V{sx,0,0}+up*sy-d*20;float t;int m;
    if(strahl(S,o,d,t,m,true,110)){q.da=true;q.z=t;q.m=m;V p=o+d*t;const float e=.03f;float f0=karte(p,S,true).d;(void)f0;V n=norm({karte(p+V{e,0,0},S,true).d-karte(p-V{e,0,0},S,true).d,karte(p+V{0,e,0},S,true).d-karte(p-V{0,e,0},S,true).d,karte(p+V{0,0,e},S,true).d-karte(p-V{0,0,e},S,true).d});farbe(q,p,n,n,S,d);}}
  // Innenlinien: naehere Flaeche wirft eine Linie auf die fernere; Aussenlinie
  static const int RI=4;std::vector<float>li(N*N,0),au(N*N,0);const int RA=7;
  for(int y=0;y<N;y++)for(int x=0;x<N;x++){Probe&q=B[y*N+x];if(q.da){float w=0;for(int j=-RI;j<=RI;j++)for(int i=-RI;i<=RI;i++){int X=x+i,Y=y+j;float r=sqrtf(i*i+j*j);if(r>RI||X<0||Y<0||X>=N||Y>=N)continue;Probe&o=B[Y*N+X];if(!o.da)continue;float dz=q.z-o.z;float a=ss(.45f,1.3f,dz);if(o.m!=q.m)a=std::max(a,ss(.02f,.2f,dz)*.55f);w=std::max(w,a*ss(RI+.5f,RI-1.5f,r));}li[y*N+x]=w;
      float s=0;for(int j=-3;j<=3;j++)for(int i=-3;i<=3;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=N||Y>=N)continue;if(!B[Y*N+X].da)s=std::max(s,ss(3.6f,1.5f,sqrtf(i*i+j*j)));}au[y*N+x]=s;}
    else{float w=0;for(int j=-RA;j<=RA;j++)for(int i=-RA;i<=RA;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=N||Y>=N||!B[Y*N+X].da)continue;w=std::max(w,ss(RA+.3f,RA-2.2f,sqrtf(i*i+j*j)));}au[y*N+x]=w;}}
  for(int ty=0;ty<T;ty++)for(int tx=0;tx<T;tx++){float g[16]={0},al=0;
    for(int j=0;j<SS;j++)for(int i=0;i<SS;i++){int k=(ty*SS+j)*N+tx*SS+i;Probe&q=B[k];if(q.da){float l=std::max(li[k]*.72f,au[k]*.85f);for(int c=0;c<16;c++)g[c]+=q.g[c]*(1-l*.80f);g[5]+=l*.5f;al+=1;}else if(au[k]>0){g[5]+=au[k]*.8f;al+=au[k];}}
    float*o=out+(ty*T+tx)*5;if(al<.35f){for(int c=0;c<5;c++)o[c]=0;continue;}
    float ziel[3][3];for(int P=0;P<3;P++)for(int c=0;c<3;c++){ziel[P][c]=0;for(int i=1;i<16;i++)ziel[P][c]+=g[i]*PAL[P][i][c]/al;}
    int idx[16],n=0;for(int i=1;i<16;i++)if(g[i]>.02f*al)idx[n++]=i;if(!n)idx[n++]=5;
    float best=1e30f;for(int a=0;a<n;a++)for(int b=a;b<n;b++)for(int m=0;m<=(a==b?0:32);m++){float mm=m/32.f,zz=0,zw=0,ww=0;for(int P=0;P<3;P++)for(int c=0;c<3;c++){float w=PAL[P][idx[a]][c]*(1-mm)+PAL[P][idx[b]][c]*mm;zz+=ziel[P][c]*ziel[P][c];zw+=ziel[P][c]*w;ww+=w*w;}float s=cl(zw/ww,0,1.98f);float e=zz-2*s*zw+s*s*ww;if(e<best-1e-3f){best=e;o[0]=idx[a];o[1]=idx[b];o[2]=roundf(mm*255);o[3]=roundf(s*128);}}
    o[4]=roundf(255*al/(SS*SS));}
}
#ifndef OHNE_MAIN
int main(int c,char**v){FILE*f=fopen(v[1],"r");std::string z;char buf[2048];std::vector<std::pair<std::string,Szene>>J;
  while(fgets(buf,sizeof buf,f)){char a,n[256];int o=0;if(sscanf(buf," %c %255s%n",&a,n,&o)<2)continue;Szene S;std::vector<float>w;char*p=buf+o,*e;for(;;){float x=strtof(p,&e);if(e==p)break;w.push_back(x);p=e;}w.resize(32);
    if(a=='K'){S.art=0;S.k={w[0],w[1],w[2],w[3],w[4],w[5],(int)w[6],(int)w[7],w[8],w[9],w[10],(int)w[11]};}else{S.art=1;S.b={w[0],w[1],w[2],w[3],w[4],w[5],{w[6],w[7],w[8]},{w[9],w[10],w[11]},{w[12],w[13],w[14]},{w[15],w[16],w[17]},w[18],w[19],(int)w[20],(int)w[21]};S.v=vorb(S.b);}J.push_back({n,S});}
  std::atomic<size_t>nx{0};auto arb=[&]{for(size_t i;(i=nx++)<J.size();){std::vector<float>o(T*T*5);rechne(J[i].second,o.data());std::vector<unsigned char>b(o.begin(),o.end());FILE*g=fopen(J[i].first.c_str(),"wb");fwrite(b.data(),1,b.size(),g);fclose(g);}};
  std::vector<std::thread>W;for(int i=0;i<6;i++)W.emplace_back(arb);for(auto&w:W)w.join();}
#endif
