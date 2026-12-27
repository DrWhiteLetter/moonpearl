// Gibo (Bogen 040): durchscheinender Gallertstern in zwei Verformungen (24x24) und sein Kern
#include "dungeon2_kern.h"
enum{G_NIX,G_GEL};
static const float PAL[16][3]={{0},{255,255,255},{148,49,24},{222,90,0},{255,172,41},{41,41,41},{238,131,106},{180,65,57}};
static const Stoff ST[]={{5,5,0,0,1,1,0},{7,6,.0f,.50f,.60f,1.10f,0}};
struct Form{V m;float rm;V a[5];float r[5];};
static V X(float x,float y,float z){return{x-12,12-y,z};}
// Das Spiel zeigt dieselben vier Teile auch um 2 Punkte zusammengeschoben (22x22). Modelliert ist die enge Form; streck() dehnt sie in schmalen Baendern auf 24x24, so sind beide nahtlos.
// Damit die Dehnung im Inneren bleibt, deckt der Leib die Strecken x=16 (y 8..16) und y=16 (x 8..16) ganz ab.
static Form FO[2]={{X(10.9f,10.8f,0),5.9f,{X(10.6f,3.4f,0),X(3.7f,6.6f,.5f),X(19.0f,6.9f,0),X(4.0f,15.0f,.5f),X(16.2f,18.6f,.4f)},{2.7f,2.4f,2.3f,2.6f,2.6f}},
                   {X(10.9f,10.8f,0),5.9f,{X(12.2f,3.5f,0),X(5.0f,4.8f,.5f),X(19.2f,6.6f,0),X(3.6f,14.4f,.5f),X(15.4f,19.0f,.4f)},{2.5f,2.6f,2.2f,2.7f,2.4f}}};
static V streck(V p){float x=p.x+12,y=12-p.y,bx=cl((x-16)*.5f,0,1),by=cl((y-16)*.5f,0,1);return X(x-2*std::max(bx,by*cl((x-8)*.5f,0,1)),y-2*std::max(by,bx*cl((y-8)*.5f,0,1)),p.z);}
static float roh(V p,int i){const Form&f=FO[i];float d=ell(p-f.m,{f.rm,f.rm,4.0f});for(int k=0;k<5;k++){V z=f.a[k]+V{0,0,.6f};float a=smin(kegel(p,f.m+(z-f.m)*.35f,f.m+(z-f.m)*.75f,f.rm*.62f,f.r[k]*.80f),ell(p-z,{f.r[k],f.r[k],f.r[k]}),1.4f);d=smin(d,a,2.6f);}
  return d;}
static Tr gallert(V p,int i){Tr t{1e9f,0};float d=roh(p,i);
  d=-smin(-d,-(p.z-1.5f),2.6f); // flache Oberseite: Innenflaeche bleibt in beiden Anordnungen gleichmaessig
  u(t,(d+.05f*sinf(p.x*1.7f+p.y)*sinf(p.y*1.5f))*.8f,G_GEL);return t;}
// Kern: flach gemalt statt gerendert, damit keine schwarze Kontur entsteht. Farbkette 7 -> 6 -> 1 (g 0..2), Rand nur abgedunkelte 7; so stimmt er in beiden Farbreihen.
static void kern(const char*ord){const int N=64,Z=3;std::vector<unsigned char>B(N*N*5,0),P(N*Z*N*Z*3);
  for(int ty=0;ty<N;ty++)for(int tx=0;tx<N;tx++){float x=(tx+.5f)/4-8,y=8-(ty+.5f)/4,r=hypotf(x,y),w=atan2f(y,x);
    float R=5.75f+.50f*sinf(w*3+.5f)+.32f*sinf(w*5+1.7f),d=r-R,q=r/R;               // weiche, unregelmaessige Zellhaut
    float g=.10f+.62f*ss(1.f,.45f,q),s=mixf(.88f,1.05f,ss(1.f,.6f,q));
    float f=sinf(w*4+1.5f*sinf(r*1.05f)+.6f)*sinf(r*1.9f+.8f*sinf(w*3));g+=.30f*ss(.35f,.85f,f)*ss(1.f,.8f,q)*ss(.38f,.55f,q);  // Koernung
    float sa=ss(-1.35f,-.85f,d)*ss(-.35f,-.75f,d);g=mixf(g,.95f,.75f*sa*(.55f+.45f*sinf(w-.7f)));   // heller Hautsaum
    s=mixf(s,.58f,ss(-.55f,-.12f,d));g=mixf(g,0,ss(-.6f,-.2f,d));
    float h=ss(3.9f,1.5f,r);g=mixf(g,1.25f,h);s=mixf(s,1.12f,h);                                    // Schein
    float st=std::min(fabsf(x)*1.9f+fabsf(y)*.62f,fabsf(y)*1.9f+fabsf(x)*.62f);float c=std::max(ss(2.0f,1.0f,r),ss(2.1f,.9f,st));g=mixf(g,2,c);s=mixf(s,1.03f,c);
    float gl=ei(x,y,-2.5f,3.0f,1.35f,.65f,.5f);g=mixf(g,1.8f,.75f*gl);
    float al=ss(.22f,-.22f,d);g=cl(g,0,2);unsigned char*o=&B[(ty*N+tx)*5];if(al<.03f)continue;
    bool u=g>=1;o[0]=u?6:7;o[1]=u?1:6;o[2]=roundf((u?g-1:g)*255);o[3]=roundf(cl(s,0,1.9f)*128);o[4]=roundf(al*255);}
  FILE*f=fopen((std::string(ord)+"/K").c_str(),"wb");fwrite(B.data(),1,B.size(),f);fclose(f);
  for(int y=0;y<N*Z;y++)for(int x=0;x<N*Z;x++){unsigned char*o=&B[(y/Z*N+x/Z)*5];float a=o[4]/255.f,m=o[2]/255.f;static const float G[3]={118,150,92};for(int c=0;c<3;c++)P[(y*N*Z+x)*3+c]=cl((PAL[o[0]][c]*(1-m)+PAL[o[1]][c]*m)*o[3]/128.f,0,255)*a+G[c]*(1-a);}
  f=fopen((std::string(ord)+"/kern.ppm").c_str(),"wb");fprintf(f,"P6 %d %d 255\n",N*Z,N*Z);fwrite(P.data(),1,P.size(),f);fclose(f);}
int main(int c,char**v){Figur F;F.pal=PAL;F.st=ST;
  F.deko=[](Probe&q,V p,V n,int ges,float k,float sp){V e=streck(p);float x=e.x,y=e.y;const Form&f=FO[ges-1];
    // Gallerte: Schattierung nur aus dem Abstand zum Rand, ohne Lichtrichtung. Innen gleichmaessig, darum bleiben die Dehnbaender unsichtbar
    float t=1.6f;for(int i=0;i<20;i++){float a=i*.31416f,ca=cosf(a),sa=sinf(a);for(float r=.1f;r<t;r+=.1f)if(roh(streck({p.x+ca*r,p.y+sa*r,.3f}),ges-1)>0){t=r;break;}} // Abstand zum sichtbaren Umriss
    misch(q,7,6,.36f,1.0f);
    ueber(q,7,2,.45f,.92f,.70f*ss(.95f,.2f,t));                       // dunkler Rand
    ueber(q,7,6,.85f,1.06f,.50f*ss(.5f,.9f,t)*ss(1.55f,1.0f,t));         // durchscheinender Saum
    for(int i=0;i<5;i++){V a=f.a[i];float r=f.r[i];ueber(q,6,1,.12f,1.05f,.55f*ei(x,y,a.x,a.y,r*.75f,r*.75f,1.1f));ueber(q,1,6,.12f,1.03f,.85f*ei(x,y,a.x-r*.25f,a.y+r*.30f,r*.30f,r*.20f,.25f));}
    auto X0=[&](float bx,float by){return V{bx-12,12-by,0};};
    V g=X0(7.6f,7.0f),h=rz(p-g,.62f);ueber(q,6,1,.35f,1.04f,.50f*ei(h.x,h.y,0,0,2.6f,1.0f,.9f));  // weicher Glanz links oben, ausserhalb der Baender
    static const float BL[][3]={{6.2f,10.4f,.55f},{8.0f,13.2f,.42f},{12.9f,7.2f,.48f},{10.4f,6.0f,.3f},{13.6f,12.6f,.55f},{6.6f,13.0f,.28f},{13.4f,9.6f,.28f}};
    for(auto&b:BL){V c=X0(b[0]+(ges==2?.5f:0),b[1]-(ges==2?.4f:0));float d=hypotf(x-c.x,y-c.y);ueber(q,6,1,.25f,1.05f,.6f*linie(d-b[2],.17f));ueber(q,1,1,0,1.03f,.85f*ss(.2f,.08f,hypotf(x-c.x+b[2]*.4f,y-c.y-b[2]*.4f)));}};
  auto T=[&](const char*n,int g){F.teile.push_back({n,[=](V p){return gallert(streck(blick(p)),g-1);},[](V p){return blick(p);},0,0,g,24,24,-.45f,[=](V q){return gallert(streck(q),g-1);}});};
  T("A",1);T("B",2);alle(F,v[1]);kern(v[1]);}
