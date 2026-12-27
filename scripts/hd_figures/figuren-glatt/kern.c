// Zeichenkern: Farbindexfeld 16x16 (Kachel in der Mitte, Rand 4) -> 32x32 Felder A,B,mix,deckung.
// Fassung mit Treuetest (figuren-glatt): verliert ein Originalpunkt in seiner Mitte die Farbe, zaehlt er staerker und es wird neu gerechnet.
// 1. Diagonalen aufloesen (duenne Linien bleiben verbunden), 2. Ecken abschneiden, 3. je Farbe weichzeichnen, 4. staerkste Farbe gewinnt.
#include <math.h>
#include <string.h>
#define RUNDEN 9
#define N 16
#define S 8
#define M (N*S)
static float F[16][M*M],T[M*M];
static int laenge(const unsigned char*g,int x,int y,int px,int py){ // Laenge einer duennen Linie ab (x,y), Herkunft (px,py)
  int c=g[y*N+x],n=0;
  while(n<8){int k=0,nx=0,ny=0;
    for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){int X=x+i,Y=y+j;if((!i&&!j)||X<0||Y<0||X>=N||Y>=N)continue;if(X==px&&Y==py)continue;
      if(g[Y*N+X]==c){if(i&&j&&(g[y*N+X]==c||g[Y*N+x]==c))continue;k++;nx=X;ny=Y;}}
    n++;if(k!=1)break;px=x;py=y;x=nx;y=ny;}
  return n;}
static int grad(const unsigned char*g,int x,int y){int n=0;for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){int X=x+i,Y=y+j;if((i||j)&&X>=0&&Y>=0&&X<N&&Y<N&&g[Y*N+X]==g[y*N+x])n++;}return n;}
void zeichne(const unsigned char*g,const unsigned char*dunkel,const float*weich,float sigma,float kontur,unsigned char*out){
  static signed char D[N*N]; static float st[N*N]; unsigned char da[16]={0};
  memset(D,0,sizeof D);
  for(int y=0;y<N-1;y++)for(int x=0;x<N-1;x++){int a=g[y*N+x],b=g[y*N+x+1],c=g[y*N+N+x],d=g[y*N+N+x+1];
    int p=(a==d&&a!=b&&a!=c),q=(b==c&&b!=a&&b!=d);
    if(p&&q){float v=0;v+=laenge(g,x,y,x+1,y+1)+laenge(g,x+1,y+1,x,y);v-=laenge(g,x+1,y,x,y+1)+laenge(g,x,y+1,x+1,y);
      int sa=0,sb=0;for(int j=-2;j<4;j++)for(int i=-2;i<4;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=N||Y>=N)continue;sa+=g[Y*N+X]==a;sb+=g[Y*N+X]==b;}
      v+=(sb-sa)*.5f; if(grad(g,x,y)==1||grad(g,x+1,y+1)==1)v+=4; if(grad(g,x+1,y)==1||grad(g,x,y+1)==1)v-=4;
      if(!a)v-=6;if(!b)v+=6;if(dunkel[a])v+=3;if(dunkel[b])v-=3;
      if(v>=0)q=0;else p=0;}
    D[y*N+x]=p?1:q?2:0;}
  for(int y=0;y<N;y++)for(int x=0;x<N;x++){int c=g[y*N+x],n=0;da[c]=1;
    for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){int X=x+i,Y=y+j;if(!i&&!j)continue;if(X<0||Y<0||X>=N||Y>=N){n+=1;continue;}if(g[Y*N+X]!=c)continue;
      if(i&&j&&g[y*N+X]!=c&&g[Y*N+x]!=c){int cx=i<0?x-1:x,cy=j<0?y-1:y;if(D[cy*N+cx]!=((i==j)?1:2))continue;}
      n++;}
    float s=n==0?2.0f:n==1?1.5f:n==2?1.25f:1.f; if(!c)s=n<3?1.15f:1.f; else if(dunkel[c])s=n<2?s*1.12f:s*kontur; st[y*N+x]=s;}
  for(int rd=0;;rd++){
  for(int c=0;c<16;c++)if(da[c])memset(F[c],0,sizeof F[c]);
  for(int y=0;y<M;y++)for(int x=0;x<M;x++){int px=x/S,py=y/S;float u=(x%S+.5f)/S,v=(y%S+.5f)/S;int o=py*N+px;
    int ex=u<.5f?-1:1,ey=v<.5f?-1:1;float du=ex<0?u:1-u,dv=ey<0?v:1-v;int cx=ex<0?px-1:px,cy=ey<0?py-1:py;
    if(cx>=0&&cy>=0&&cx<N-1&&cy<N-1&&D[cy*N+cx]&&du+dv<.5f){int me=(ex==ey)?1:2;if(D[cy*N+cx]!=me)o=py*N+px+ex;}
    F[g[o]][y*M+x]=st[o];}
  float K[64];int R=(int)(1.75f*S);float su=0;for(int i=-R;i<=R;i++)su+=K[i+R]=expf(-.5f*i*i/(sigma*S*sigma*S));for(int i=0;i<=2*R;i++)K[i]/=su;
  int l=4*S-2,h=12*S+2;
  for(int c=0;c<16;c++)if(da[c]){float*f=F[c];
    for(int y=l-R;y<h+R;y++)for(int x=l;x<h;x++){float s=0;for(int i=-R;i<=R;i++)s+=K[i+R]*f[y*M+x+i];T[y*M+x]=s;}
    for(int y=l;y<h;y++)for(int x=l;x<h;x++){float s=0;for(int i=-R;i<=R;i++)s+=K[i+R]*T[(y+i)*M+x];f[y*M+x]=s;}}
  if(rd>=RUNDEN)break; int nochmal=0;
  for(int py=4;py<12;py++)for(int px=4;px<12;px++){int c=g[py*N+px],o=(py*S+S/2)*M+px*S+S/2,k=0;float e[16]={0},mx=0,sum=0;
    for(int q=0;q<16;q++)if(da[q])for(int v=-1;v<1;v++)for(int u=-1;u<1;u++)e[q]+=F[q][o+v*M+u];
    for(int q=1;q<16;q++)if(da[q]){sum+=e[q];if(q!=c&&e[q]>mx){mx=e[q];k=q;}}
    float soll; if(!c){mx=sum;soll=.75f;}
    else if(e[0]>mx){mx=e[0];soll=.95f;}
    else soll=weich[c*16+k]<1.2f?.75f:weich[c*16+k]<2.f?.95f:1.12f;   // aehnliche Farben duerfen verlaufen, starke Kontraste nicht
    if(e[c]<soll*mx&&st[py*N+px]<6.f){st[py*N+px]*=1.18f;nochmal=1;}}
  if(!nochmal)break;}
  for(int y=0;y<32;y++)for(int x=0;x<32;x++){unsigned char*q=out+(y*32+x)*4;float al=0,W[16]={0},mx=0;
    for(int j=0;j<2;j++)for(int i=0;i<2;i++){int o=(4*S+y*2+j)*M+4*S+x*2+i;float v=0;for(int c=1;c<16;c++)if(da[c]){v+=F[c][o];W[c]+=F[c][o]*.25f;}
      float dn=0;for(int c=1;c<16;c++)if(da[c]&&dunkel[c])dn+=F[c][o];
      float t=.5f+(v-(da[0]?F[0][o]:0)-(v>0?.16f*dn/v:0))*2.0f;al+=.25f*(t<0?0:t>1?1:t);}
    int a=0,b=0;for(int c=1;c<16;c++)if(W[c]>0){if(!a||W[c]>W[a]){b=a;a=c;}else if(!b||W[c]>W[b])b=c;}
    int A=(int)(al*255+.5f);if(!a||A<4){q[0]=q[1]=q[2]=q[3]=0;continue;}if(!b)b=a;
    mx=.5f-(W[a]-W[b])*weich[a*16+b];q[0]=a;q[1]=b;q[2]=a==b||mx<0?0:(int)(mx*255);q[3]=A;}
}
