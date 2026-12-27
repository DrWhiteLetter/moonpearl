// Feine Fassung einer 8x8-Kachel aus ihrem Umfeld (24x24 Punkte, Kachel in der Mitte): schlanke eingefaerbte Konturen,
// weiche Verlaeufe zwischen aehnlichen Farben, Licht von oben ueber die Woelbung. Ausgabe 32x32 mal A,B,mix,shade,deckung.
#include <math.h>
#include <string.h>
#include <stdlib.h>
void zeichne(const unsigned char*g,const unsigned char*dunkel,const float*weich,float sigma,float kontur,unsigned char*out);
#define N 24
#define T (N*4)
typedef struct { float kern, fade, aussen, linie, licht, glatt, farbe; } Par;
static float bl[T*T],b2[T*T];
static void blur(float*f,float s){ float K[64]; int R=(int)(s*2.6f+1); if(R>31)R=31; float su=0; for(int i=-R;i<=R;i++) su+=K[i+R]=expf(-.5f*i*i/(s*s)); for(int i=0;i<=2*R;i++)K[i]/=su;
  static float t[T*T]; for(int y=0;y<T;y++)for(int x=0;x<T;x++){float v=0;for(int i=-R;i<=R;i++){int X=x+i;X=X<0?0:X>=T?T-1:X;v+=K[i+R]*f[y*T+X];}t[y*T+x]=v;}
  for(int y=0;y<T;y++)for(int x=0;x<T;x++){float v=0;for(int i=-R;i<=R;i++){int Y=y+i;Y=Y<0?0:Y>=T?T-1:Y;v+=K[i+R]*t[Y*T+x];}f[y*T+x]=v;} }
// Abstand zum naechsten Texel mit m>=.5, dazu dessen Ort (Suche bis r)
static float naechst(const float*m,int x,int y,int r,int*o){ float b=1e9f; *o=-1; for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=T||Y>=T)continue;float v=m[Y*T+X];if(v<.5f)continue;float d=sqrtf(i*i+j*j)-(v-.5f);if(d<b){b=d;*o=Y*T+X;}} return b; }
static float st(float a,float b,float x){x=(x-a)/(b-a);x=x<0?0:x>1?1:x;return x*x*(3-2*x);}
// g: 24x24 Farbnummern (0 leer), eigen[c]: Index in der eigenen Palette oder 0, rgb[c*3]
void fein(const unsigned char*g,const unsigned char*rgb,const unsigned char*eigen,const unsigned char*dk,const Par*p,unsigned char*out){
  static unsigned char la[T*T],lb[T*T]; static float lm[T*T],al[T*T],dn[T*T],he[T*T]; memset(la,0,sizeof la);memset(lb,0,sizeof lb);memset(al,0,sizeof al);memset(lm,0,sizeof lm);
  // 1. geglaettete Farbfelder aus dem bisherigen Kern, kachelweise
  for(int ty=0;ty<3;ty++)for(int tx=0;tx<3;tx++){ unsigned char w[256],ma[256]={0},zu[16]={0},d2[16]={0},o[4096]; int n=0;
    for(int y=0;y<16;y++)for(int x=0;x<16;x++){int X=tx*8+x-4,Y=ty*8+y-4,c=X<0||Y<0||X>=N||Y>=N?0:g[Y*N+X]; if(c&&!ma[c]){ if(n<15){ma[c]=++n;zu[n]=c;d2[n]=dk[c];} else ma[c]=1; } w[y*16+x]=ma[c];}
    float we[256]; for(int i=0;i<256;i++)we[i]=1.4f; zeichne(w,d2,we,p->kern,.96f,o);
    for(int y=0;y<32;y++)for(int x=0;x<32;x++){int i=(ty*32+y)*T+tx*32+x;unsigned char*q=o+(y*32+x)*4;la[i]=zu[q[0]];lb[i]=zu[q[1]];lm[i]=q[2]/255.f;al[i]=q[3]/255.f;} }
  // 2. dunkler und heller Anteil
  for(int i=0;i<T*T;i++){ float d=al[i]>0?(dk[la[i]]?1-lm[i]:0)+(dk[lb[i]]?lm[i]:0):0; dn[i]=d; he[i]=al[i]*(1-d); bl[i]=he[i]; b2[i]=al[i]; }
  // Groesse der dunklen Flecken: kleine Merkmale (Augen) bleiben kraeftig
  static short fl[N*N]; static short st_[N*N]; memset(fl,0,sizeof fl);
  for(int s=0;s<N*N;s++) if(g[s]&&dk[g[s]]&&!fl[s]){ int n=0,k=0; st_[n++]=s; fl[s]=-1; while(k<n){int q=st_[k++],qx=q%N,qy=q/N;for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){int X=qx+i,Y=qy+j;if(X<0||Y<0||X>=N||Y>=N)continue;int u=Y*N+X;if(g[u]&&dk[g[u]]&&!fl[u]){fl[u]=-1;st_[n++]=u;}}} for(k=0;k<n;k++)fl[st_[k]]=n; }
  blur(bl,3.6f); blur(b2,9.f);
  static float leer[T*T]; for(int i=0;i<T*T;i++)leer[i]=1-al[i];
  // 3. Farbgewichte je Texel (mit Rand 3), danach leicht verwischt, damit Farbkanten nicht treppen
  enum{R3=3,G=38}; static float E[16][G*G],LL[G*G],LI[G*G],AA[G*G]; memset(E,0,sizeof E); memset(LL,0,sizeof LL); static unsigned char rein[G*G]; memset(rein,0,sizeof rein);
  int nah[256]; for(int c=1;c<256;c++){ nah[c]=eigen[c]; if(!nah[c]&&rgb[c*3]+rgb[c*3+1]+rgb[c*3+2]>0){float b=1e9f;for(int k=1;k<256;k++)if(eigen[k]&&!dk[k]){float d=0;for(int z=0;z<3;z++)d+=(rgb[k*3+z]-rgb[c*3+z])*(rgb[k*3+z]-rgb[c*3+z]);if(d<b){b=d;nah[c]=eigen[k];}}} }
  int rr=(int)(p->glatt*2.4f)+1; float s2=2*p->glatt*p->glatt;
  for(int y=0;y<G;y++)for(int x=0;x<G;x++){ int X=x+32-R3,Y=y+32-R3,i=Y*T+X,z0=y*G+x,oh,ol; AA[z0]=al[i]; if(al[i]<.02f)continue;
    float di=0; oh=i; if(he[i]<.5f)di=naechst(he,X,Y,14,&oh); float da=naechst(leer,X,Y,5,&ol);
    if(oh<0){rein[z0]=1;continue;}
    int ref=(lm[oh]>.5f&&!dk[lb[oh]])||dk[la[oh]]?lb[oh]:la[oh]; const unsigned char*R=rgb+ref*3; int cx=oh%T,cy=oh/T; float su=0,W[16]={0};
    for(int j=-rr;j<=rr;j++)for(int k=-rr;k<=rr;k++){int U=cx+k,V=cy+j;if(U<0||V<0||U>=T||V>=T)continue;int o=V*T+U;if(al[o]<.3f)continue;float gw=expf(-(j*j+k*k)/s2)*al[o];
      for(int h=0;h<2;h++){int c=h?lb[o]:la[o];float m=(h?lm[o]:1-lm[o])*gw;if(!c||dk[c]||m<=0||!nah[c])continue;const unsigned char*C=rgb+c*3;float d=0;for(int z=0;z<3;z++)d+=(C[z]-R[z])*(C[z]-R[z]);m*=expf(-d/(p->farbe*p->farbe));W[nah[c]]+=m;su+=m;}}
    if(su>0)for(int c=1;c<16;c++)E[c][z0]=W[c]/su;
    int fz=fl[(Y/4)*N+X/4]; float fade=fz>0&&fz<4?p->fade*.45f:p->fade; LL[z0]=st(fade*.25f,fade*1.35f,di-.15f)*(he[i]>=.5f?0:1);
    float gy=(bl[i+2*T]-bl[i-2*T])*.25f, ky=(b2[i+4*T]-b2[i-4*T])*.125f; float li=1+p->licht*(gy*3.2f+ky*5.5f)-(1-bl[i])*.10f*p->licht; LI[z0]=li<.62f?.62f:li>1.3f?1.3f:li;
    if(dn[i]>.3f&&di>.6f&&di+da>2.4f){ float t=da-p->aussen; AA[z0]*=t<-.5f?0:t>.5f?1:t+.5f; } }
  static const float K3[5]={.06f,.24f,.40f,.24f,.06f};
  for(int y=0;y<32;y++)for(int x=0;x<32;x++){ unsigned char*q=out+(y*32+x)*5; memset(q,0,5); int z0=(y+R3)*G+x+R3,i=(y+32)*T+x+32; if(AA[z0]<.016f)continue;
    if(rein[z0]){ int e=eigen[la[i]]; if(!e)e=eigen[lb[i]]; if(!e)continue; q[0]=q[1]=e;q[3]=128;q[4]=(int)(AA[z0]*255); continue; }
    float W[16]={0},l=0,lw=0; for(int j=-2;j<=2;j++)for(int k=-2;k<=2;k++){int o=z0+j*G+k;float g2=K3[j+2]*K3[k+2]; for(int c=1;c<16;c++)W[c]+=E[c][o]*g2; }
    for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){int o=z0+j*G+k; if(al[i+j*T+k]<.02f||rein[o])continue; float g2=(j?.2f:.6f)*(k?.2f:.6f); l+=LL[o]*g2; lw+=g2;} l/=lw>0?lw:1;
    int a=0,b=0;for(int c=1;c<16;c++)if(W[c]>.002f){if(!a||W[c]>W[a]){b=a;a=c;}else if(!b||W[c]>W[b])b=c;} if(!a)continue; if(!b)b=a;
    float m=a==b?0:W[b]/(W[a]+W[b]),C[3]; {int ia=0,ib=0;for(int k=1;k<256;k++){if(eigen[k]==a&&!ia)ia=k;if(eigen[k]==b&&!ib)ib=k;} for(int z=0;z<3;z++)C[z]=rgb[ia*3+z]*(1-m)+rgb[ib*3+z]*m;} float lum=.3f*C[0]+.59f*C[1]+.11f*C[2]+1;
    float dz=p->linie/lum; if(dz>.6f)dz=.6f; float s=(LI[z0]*(1-l)+dz*l)*128; q[0]=a;q[1]=b;q[2]=(int)(m*255);q[3]=s>255?255:(int)s;q[4]=(int)(AA[z0]*255+.5f); if(q[4]<4)memset(q,0,5); }
}
