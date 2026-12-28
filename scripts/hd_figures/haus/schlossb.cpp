// Paket schloss, Teil 2: Raum 30 (Vorhangbahnen, Teppichstufen, Leistenecke, Augenteppiche) und Lichtzweige vor der grossen Tuer (6a)
#define main d4b_main
#include "dungeon4b.cpp"    // polster, leiste, teil, tinte, R2: gemeinsame Kacheln, an die hier angeschlossen wird
#undef main
static float bahn(float x,float y,const float K[][3],int n){float m=99;for(int i=0;i+1<n;i++)m=std::min(m,kap(x,y,K[i][0],K[i][1],K[i+1][0],K[i+1][1],K[i][2],K[i+1][2]));return m;} // Punkte mit Halbbreite
// ---- Vorhang 16x32 zwischen den Pfeilern: Gesims (Reihe 2), drei Lagen blaue Raffung mit Goldborte (Reihe 4)
static Pkt bahnen(float x,float y){float a=fabsf(x-8);float n=rau(a*1.6f,y*1.6f,0,0,701)-.5f,g=fbm(a*.6f,y*.6f,0,0,702)-.5f;
  if(y<8){float b=4-fabsf(a-4),k=4.35f+.75f*cosf(b*.785f)*.6f; // Kranz aus kleinen Boegen
    Pkt p=ton(4,1.f+.05f*n);auf(p,ton(5,1.02f+.06f*g),ss(k-.10f,k+.12f,y));auf(p,ramp({3,4},.55f+.5f*g),ss(k+1.25f,k+1.45f,y));auf(p,ton(1,.9f),.5f*strich(y-k-1.35f,.07f,.14f));auf(p,ton(1,.92f),ss(k+2.25f,k+2.75f,y));
    return p;}
  float q=a/8;Pkt p=ton(1,.95f);
  {float w=.5f+.5f*cosf(a*3.1416f*.75f);auf(p,ramp({1,2},.55f*w),ss(30.f,24.f,y));} // Rueckwand
  float bod=30.35f+.35f*cosf(a*.785f);
  static const float T[3]={8.4f,15.2f,20.4f},Z[3]={17.8f,24.0f,28.7f};  // Aufhaengung am Rand, tiefster Punkt der Lage
  for(int i=2;i>=0;i--){float s=powf(std::max(0.f,1-q*q),.80f),top=i==0?6.f:T[i]-3.0f,bot=T[i]+1.1f+(Z[i]-T[i]-1.1f)*s;if(i==2)bot=T[i]+2.4f+(Z[i]-T[i]-2.4f)*s;
    float ax=7.9f;if(a>ax)continue;float d=y-bot;if(y<top)continue;
    auf(p,ton(1,.9f),.75f*ss(1.5f,.1f,d));
    if(d<.35f){float o=T[i]-4.2f+.0f,f=(y-o)/std::max(bot-o,.3f),F=(1-f)*3.6f; // Falten laufen zu den Knoten zusammen
      float w=F+.10f*sinf(a*1.1f+i*2),h=w-floorf(w),t=.12f+.95f*powf(sinf(h*3.1416f),.8f)*(.45f+.55f*(1-h));t-=.22f*ss(.55f,1.f,q);t+=.06f*n+.10f*g;t*=mixf(.80f,1.f,ss(T[i]-3,T[i]+4,y));
      Pkt c=ramp({1,7,6},t,1.f+.18f*ss(.82f,1.02f,t));auf(p,c,ss(.12f,-.10f,d));
      float br=d+.55f;Pkt au=ramp({2,3,4},.72f-.55f*br+.18f*cosf(a*6.2832f*1.0f)+.1f*n);auf(p,ton(1,.9f),.7f*strich(br+.62f,.10f,.14f));auf(p,au,ss(.56f,.38f,fabsf(br)));}}
  for(int i=0;i<3;i++){float cy=T[i]+(i==2?1.6f:.9f),r=hypotf((8-a)*1.f,(y-cy)*.86f);auf(p,ton(1,.88f),ss(1.95f,1.65f,r));Pkt k=ramp({2,3,4},.98f-.30f*(y-cy)-.18f*(8-a));auf(p,k,ss(1.55f,1.30f,r));auf(p,ton(8,1.f),.55f*ss(.45f,.2f,hypotf(8-a-.3f,y-cy+.65f)));}
  auf(p,ton(5,1.f+.08f*n),ss(bod,bod+.35f,y));auf(p,ton(1,.9f),.35f*ss(1.2f,.2f,y-bod)*(y>bod));return p;}
// ---- Teppichstufen 8x8 mit Messingstangen, zwei Stufen (Reihe 2: 6 rot, 7 dunkelrot, 3 Messing)
static Pkt stufe(float x,float y){float u=fmodf(y,4),a=fabsf(x-4),n=rau(a*2,y*2,0,0,711)-.5f,m=rau(a*4,y*4,0,0,712)-.5f;Pkt p;
  if(u<1.25f)p=ton(6,1.12f-.10f*u+.10f*n+.06f*m);
  else if(u<2.05f){float h=(u-1.65f)/.4f;p=ramp({2,3,4},.62f-.45f*h);}
  else p=ramp({7,6},.02f+.22f*ss(2.6f,4.f,u)+.16f*n+.08f*m,.88f+.12f*ss(2.1f,3.4f,u));
  auf(p,ton(1,.9f),.75f*strich(u-1.25f,.05f,.12f));auf(p,ton(1,.9f),.8f*strich(u-2.10f,.10f,.16f));return p;}
// ---- Ecke oben links der Maeanderleiste
static Pkt leistoben(float x,float y){Pkt p=ramp({2,3,4,5},.66f+.10f*(rau(x*.8f,y*.8f,0,0,721)-.5f));auf(p,ton(5,1.02f),.7f*std::max(strich(y-.55f,.22f,.2f),strich(x-1.4f,.2f,.2f)));
  float d=std::max(fabsf(x-4.2f),fabsf(y-3.7f));auf(p,ton(2,1.f),.85f*strich(d-1.55f,.18f,.16f));auf(p,ton(2,1.f),.85f*ss(.6f,.35f,d));auf(p,ton(1,.9f),ss(.95f,.6f,x));auf(p,ton(2,1.f),.9f*ss(7.05f,7.4f,x)*ss(5,6,y));return p;}
// ---- grosses gesticktes Auge im blauen Teppich 32x32 (Reihe 6: d Filz, e Garn)
static Pkt filz2(float x,float y){float n=rau(x*2,y*4,16,32,71)-.5f,m=rau(x*4,y*2,32,16,72)-.5f,g=fbm(x/2,y/2,4,4,73)-.5f;float k=sinf(6.2832f*(x+y))*.5f;return ton(13,1.f+.07f*n+.06f*m+.05f*g+.022f*k);}
static float mandel(float a,float b,float w,float h){float R=(w*w+h*h)/(2*h);return hypotf(a,b+R-h)-R;}  // Spitzen bei a = w
static Pkt teppauge(float x,float y){float a=fabsf(x-16),b=fabsf(y-16);Pkt p=filz2(x,y);
  float m=mandel(a,b,15.8f,8.0f);float d=std::max(m,-(m+1.75f));if(a>12.6f)d=std::min(d,std::max(m,b-3));
  float ir=hypotf(a,b)-4.9f;ir=std::max(ir,-(hypotf(a/1.15f,b/3.3f)-1)*1.15f);d=std::min(d,ir);
  d=std::min(d,std::max(kap(a,b,0,9.6f,0,15.6f,1.5f,.62f),-99.f));                         // Strahl
  static const float W[][3]={{2.8f,9.6f,.35f},{4.4f,10.4f,.85f},{5.2f,12.2f,1.05f},{6.6f,13.8f,.95f},{8.6f,14.3f,.3f}};d=std::min(d,bahn(a,b,W,5));   // Wimpern
  float st=sinf((a*1.0f+b*2.2f)*4.2f);Pkt q=ton(14,1.03f+.09f*st+.06f*(rau(a*3,b*3,0,0,731)-.5f));auf(p,ton(13,.74f),.75f*ss(.55f,.15f,d));auf(p,q,ss(.12f,-.16f,d));auf(p,ton(14,1.22f),.5f*strich(d+.42f,.09f,.14f));return p;}
// ---- Teppichfliesen 32x32 mit Auge ueber der Mitte (Reihe 5): zwei hohe Fliesen
static Pkt hochpolster(float x,float y){float Y=y;if(y>=8){float u=fmodf(y-8+2.f,8.f);u=u<4?u-2:6-u;Y=y>24?y-16:8+u;}return polster(fmodf(x,16),Y);}
static Pkt fliesauge(float x,float y){float a=fabsf(x-16),b=fabsf(y-16),n=rau(a*2,b*2,0,0,742)-.5f;Pkt p=hochpolster(x,y);float fu=a;
  float m=mandel(a,b,12.6f,5.6f);Pkt rot=ton(15,1.02f+.12f*n);
  auf(p,ton(12,1.10f+.08f*n-.10f*ss(-1.8f,-.8f,m)),ss(.1f,-.1f,m));auf(p,ton(9,.9f),.35f*strich(m+.95f,.35f,.2f));auf(p,rot,ss(.12f,-.12f,std::max(m,-(m+1.15f))));if(a>10.6f)auf(p,rot,ss(.12f,-.12f,m));
  float ir=hypotf(a,b);auf(p,rot,ss(3.75f,3.5f,ir));auf(p,ton(9,.95f),.75f*strich(ir-3.62f,.10f,.14f));auf(p,ton(9,.95f),ss(1.12f,.92f,hypotf(a/1.75f,b/2.75f)));auf(p,ton(12,1.35f),.9f*ss(.62f,.40f,hypotf(a-1.75f,b-1.5f)*(y<16?1.f:9.f)));
  static const float W[][3]={{2.9f,6.0f,.65f},{4.0f,6.8f,.58f},{6.0f,7.3f,.45f},{7.6f,6.9f,.15f}},V[][3]={{.8f,6.2f,.55f},{1.8f,7.5f,.15f}};float d=std::min(bahn(a,b,W,4),bahn(a,b,V,2));auf(p,rot,ss(.12f,-.12f,d));auf(p,ton(10,1.f),ss(.62f,.42f,fu));auf(p,ton(9,.9f),.25f*ss(.62f,.42f,fu)*ss(6,4,b));return p;}
// ---- Lichtzweige (6a): leuchtende Risse, die von der Mitte ausgehen (e hell, d Hof, f Kern)
static Pkt zweige(float x,float y){Pkt p=polster(fmodf(x,16),fmodf(y,16));float a=fabsf(x-16),w=.9f*(rau(a*.9f,y*.9f,0,0,751)-.5f),v=.9f*(rau(a*.9f,y*.9f,0,0,752)-.5f);float X=a+w*ss(0,2,a),Y=y+v*ss(0,2,a);
  static const float A[][3]={{-.5f,15.5f,1.0f},{3.2f,14.4f,.95f},{6.2f,12.2f,.85f},{8.4f,12.4f,.8f},{10.6f,15.3f,.5f}},B[][3]={{7.6f,12.2f,.7f},{8.9f,10.2f,.65f},{11.8f,9.0f,.25f}},C[][3]={{9.3f,13.6f,.7f},{12.4f,12.4f,.75f},{15.2f,10.2f,.3f}},D[][3]={{1.6f,14.4f,.7f},{2.4f,11.2f,.6f},{4.6f,9.0f,.25f}},
   E[][3]={{-.5f,16.5f,1.0f},{1.6f,19.0f,.9f},{6.0f,19.3f,.75f},{8.6f,19.0f,.65f},{9.8f,21.6f,.25f}},F[][3]={{6.4f,19.2f,.6f},{7.6f,17.4f,.6f},{10.2f,16.6f,.25f}},G[][3]={{4.8f,19.4f,.65f},{5.6f,21.4f,.6f},{7.6f,22.9f,.2f}},H[][3]={{5.6f,21.2f,.5f},{4.2f,22.9f,.2f}};
  float d=std::min(std::min(std::min(bahn(X,Y,A,5),bahn(X,Y,B,3)),std::min(bahn(X,Y,C,3),bahn(X,Y,D,3))),std::min(std::min(bahn(X,Y,E,5),bahn(X,Y,F,3)),std::min(bahn(X,Y,G,3),bahn(X,Y,H,2))));
  auf(p,ton(13,1.f),.42f*ss(2.2f,.1f,d)*ss(8.f,9.3f,y)*ss(24.f,22.7f,y));auf(p,ton(10,.9f),.35f*strich(d-.42f,.12f,.2f));auf(p,ton(14,1.02f),ss(.20f,-.05f,d));auf(p,ton(15,1.f),.9f*ss(-.22f,-.55f,d));return p;}
int main(int c,char**a){std::vector<Bild>B={{"sc_bahn",2,4,bahnen},{"sc_stufe",1,1,stufe},{"sc_leisto",1,1,leistoben},{"sc_tauge",4,4,teppauge},{"sc_fauge",4,4,fliesauge},{"sc_zweige",4,4,zweige}};(void)c;schreibe(B,a[1]);}
