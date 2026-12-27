// Stellt das Modell in die Originalposen: vergleicht Flaechenklassen auf 32x32 Strahlen. Eingabe je Zeile: K|B name yaw 256 Hexziffern ; Ausgabe: Auftragszeile fuer link + Fehler
#define OHNE_MAIN
#include "link.cpp"
#include <random>
static const int R=32;
static int klB(int m){switch(m){case M_NIX:return 0;case M_HAND:return 2;case M_STULPE:case M_HEMD:return 3;case M_STIEFEL:case M_SOHLE:case M_STULPSTIEFEL:case M_HOSE:return 4;case M_HAUT:return 1;}return 1;}
static int klK(int m){switch(m){case M_NIX:return 0;case M_HAUT:return 2;case M_HAAR:return 3;}return 1;}
struct Ziel{char art;std::string n;float yaw;int px[256];std::vector<V>ha,fu;std::string ank;std::vector<float>wa;};
static V vor(V p,const Koerper&K){V q=rx(p+V{0,K.hoch-3,0},K.neig)+V{0,3,0};q=ry(q,K.yaw);return rz(q-V{0,3,0},K.roll)+V{0,3,0};}
static std::vector<V>flecken(const int*px,int a,int b){std::vector<V>r;bool g[256]={0};for(int i=0;i<256;i++){if(g[i]||(px[i]!=a&&px[i]!=b))continue;std::vector<int>st{i};g[i]=1;float X=0,Y=0,n=0;while(!st.empty()){int k=st.back();st.pop_back();X+=k%16+.5f;Y+=k/16+.5f;n++;for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++){int x=k%16+dx,y=k/16+dy;if(x<0||y<0||x>15||y>15)continue;int q=y*16+x;if(!g[q]&&(px[q]==a||px[q]==b)){g[q]=1;st.push_back(q);}}}if(n>=2)r.push_back({X/n,Y/n,n});}std::sort(r.begin(),r.end(),[](V a,V b){return a.z>b.z;});if(r.size()>2)r.resize(2);return r;}
static float paar(const std::vector<V>&z,V a,V b){auto d=[](V p,V q){return (p.x-q.x)*(p.x-q.x)+(p.y-q.y)*(p.y-q.y);};if(z.empty())return 0;if(z.size()==1)return std::min(d(z[0],a),d(z[0],b));return std::min(d(z[0],a)+d(z[1],b),d(z[0],b)+d(z[1],a));}
struct Lauf{Ziel z;std::vector<float>w;float f;};
static void setze(Szene&S,char a,const std::vector<float>&w,float yaw){
  if(a=='K'){S.art=0;S.k=Kopf();S.k.yaw=yaw+w[0];S.k.pitch=w[1];S.k.roll=w[2];S.k.ox=w[3];S.k.oy=w[4];S.k.sc=.95f;}
  else{S.art=1;S.b={yaw+w[0],w[1],w[2],w[3],w[4],1,{w[5],w[6],w[7]},{w[8],w[9],w[10]},{w[11],w[12],w[13]},{w[14],w[15],w[16]},0,0};S.v=vorb(S.b);}}
static float q2(float x){return x*x;}
static float kosten(const Ziel&z,const std::vector<float>&w,float grenze=1e9f){
  Szene S;setze(S,z.art,w,z.yaw);float cp=cosf(KAM),sp=sinf(KAM);V d{0,-sp,-cp},up{0,cp,-sp};float cx=z.art=='K'?S.k.ox:S.b.ox,cy=z.art=='K'?S.k.oy:S.b.oy;
  float p=0;
  if(z.art=='B'){p+=30*q2(w[0])+22*q2(w[1])+40*q2(w[2])+2*q2(w[3])+3*q2(w[4]+6.6f);
    V sl{-2.9f,8.1f,0},sr{2.9f,8.1f,0};float a=len(V{w[5],w[6],w[7]}-sl),b=len(V{w[8],w[9],w[10]}-sr);p+=18*q2(std::max(0.f,a-5.0f))+18*q2(std::max(0.f,b-5.0f))+10*q2(std::max(0.f,2.4f-a))+10*q2(std::max(0.f,2.4f-b));
    p+=.4f*(q2(w[5]+4.6f)+q2(w[6]-4.4f)+q2(w[7]-1)+q2(w[8]-4.6f)+q2(w[9]-4.4f)+q2(w[10]-1));p+=20*q2(std::max(0.f,w[5]+1))+20*q2(std::max(0.f,1-w[8]))*1.f;
    p+=3*(q2(w[11]+1.8f)+q2(w[14]-1.8f))+.5f*(q2(w[13])+q2(w[16]))+2*(q2(w[12])+q2(w[15]))+60*(q2(std::min(0.f,w[12]))+q2(std::min(0.f,w[15])))+8*q2(std::max(0.f,1.9f-(w[14]-w[11])));}
  if(!z.wa.empty()){static const float sw[17]={.15f,.15f,.12f,.5f,.6f,1,1,1,1,1,1,1.2f,1.2f,2,1.2f,1.2f,2};float q=0;for(int i=0;i<17;i++)q+=q2((w[i]-z.wa[i])/sw[i]);p+=9*q;}
  if(z.art=='B'){auto bild=[&](V q){q=vor(q,S.b);return V{8+cx+q.x,8-cy-(q.y*cp-q.z*sp),0};};V hl=S.b.hl+norm(S.b.hl-S.v.el)*.75f,hr=S.b.hr+norm(S.b.hr-S.v.er)*.75f;p+=5*paar(z.ha,bild(hl),bild(hr));V f{0,.9f,.8f};p+=5*paar(z.fu,bild(S.b.fl+f),bild(S.b.fr+f));}
  else p+=60*q2(w[0])+40*q2(w[1]+.05f)+60*q2(w[2])+2*q2(w[3])+2*q2(w[4]+1.6f);
  float c=p;if(c>=grenze)return c;
  for(int yy=0;yy<R;yy++)for(int x=0;x<R;x++){int y=(yy*13)%R;if(!x&&c>=grenze)return c;int o=z.px[(y/2)*16+x/2];if(o==16)continue;float sx=(x+.5f)/2-8-cx,sy=8-(y+.5f)/2-cy;float t;int m=M_NIX;if(!strahl(S,V{sx,0,0}+up*sy-d*11,d,t,m,false,36))m=M_NIX;
    if(z.art=='B'){int k=klB(m);bool kopfda=y<11&&x>5&&x<26;
      if(o==0){if(k)c+=kopfda?.05f:1.0f+(k==2?.6f:0);}
      else if(o==5){if(k==0)c+=.18f;else if(k==2||k==4)c+=.25f;}
      else{int zk=o==13||o==3||o==4?2:o==14?3:o==7||o==6?4:1;if(k==0)c+=kopfda?.2f:1.1f;else if(k!=zk)c+=zk==2?1.6f:zk==4?2.2f:k==2?1.4f:k==4?.9f:zk==3?.8f:.3f;}}
    else{int k=klK(m);if(o==0){if(k)c+=1;}else if(o==5){if(!k)c+=.18f;}
      else{int zk=o==3||o==4||o==1||o==13||o==7?2:o==8?3:1;if(!k)c+=1.1f;else if(k!=zk)c+=zk==2?.9f:zk==1&&k==2?1.3f:.15f;}}}
  return c;}
static void loese(Lauf&l){std::vector<float>a,s;
  if(l.z.art=='B'){a={0,0,0,0,-6.6f,-4.6f,4.4f,1,4.6f,4.4f,1,-1.8f,0,0,1.8f,0,0};s={.15f,.15f,.12f,.5f,.6f,1,1,1,1,1,1,.7f,.6f,1,.7f,.6f,1};}
  else{a={0,-.05f,0,0,-1.6f};s={.2f,.2f,.2f,.7f,.7f};}
  if(!l.z.wa.empty())a=l.z.wa;
  std::mt19937 g(7);std::normal_distribution<float>N01;l.f=1e9;int n=a.size();
  for(int st=0;st<(l.z.art=='B'?3:3);st++){auto b=a;if(st)for(int i=0;i<n;i++)b[i]+=s[i]*1.2f*N01(g);float f=kosten(l.z,b),si=1;
    for(int i=0;i<(l.z.art=='B'?1000:350);i++){auto c=b;if(i%3==0)for(int k=0;k<n;k++)c[k]+=si*.4f*s[k]*N01(g);else{int k0=g()%n;for(int k=k0;k<n&&k<k0+(i%3);k++)c[k]+=si*s[k]*N01(g);}float h=kosten(l.z,c,f);if(h<f){f=h;b=c;si=std::min(si*1.25f,1.6f);}else si=std::max(si*.985f,.12f);}
    if(f<l.f){l.f=f;l.w=b;}}}
int main(int c,char**v){FILE*f=fopen(v[1],"r");std::vector<Lauf>L;char a,n[128],px[300],an[128];float y;while(fscanf(f," %c %127s %f %299s %127s",&a,n,&y,px,an)==5){Lauf l;l.z.art=a;l.z.n=n;l.z.yaw=y;l.z.ank=an;for(int i=0;i<256;i++)l.z.px[i]=px[i]<='9'?px[i]-'0':px[i]-'a'+10;l.z.ha=flecken(l.z.px,13,13);l.z.fu=flecken(l.z.px,7,6);L.push_back(l);}
  for(int runde=0;runde<2;runde++){for(auto&l:L)if(runde&&l.z.ank!="-")for(auto&k:L)if(k.z.n==l.z.ank)l.z.wa=k.w;
    std::atomic<size_t>nx{0};auto arb=[&]{for(size_t i;(i=nx++)<L.size();)if((L[i].z.ank!="-")==(runde==1))loese(L[i]);};std::vector<std::thread>W;for(int i=0;i<7;i++)W.emplace_back(arb);for(auto&w:W)w.join();}
  for(auto&l:L){auto&w=l.w;printf("%s %.1f",l.z.n.c_str(),l.f);if(l.z.art=='K')printf(" %.3f %.3f %.3f %.3f %.3f",l.z.yaw+w[0],w[1],w[2],w[3],w[4]);else{printf(" %.3f %.3f %.3f %.3f %.3f",l.z.yaw+w[0],w[1],w[2],w[3],w[4]);for(int i=5;i<17;i++)printf(" %.3f",w[i]);}printf("\n");}}
