// fitn: wie fit.c, aber fuer np Farbreihen zugleich (die erste zaehlt doppelt). Sonst waehlt eine graue Reihe beliebige Farbpaare, die in bunten Raeumen falsch aussehen.
#include <math.h>
#include <stdint.h>
void fitn(const float*q,int n,const float*pal,int np,uint8_t*out){
  for(int t=0;t<n;t++,q+=17,out+=4){float al=1-q[16];int id[16],k=0;float z[8][3]={{0}},best=1e30f;
    for(int i=1;i<16;i++)if(q[i]>.015f*al+1e-5f)id[k++]=i;if(!k)id[k++]=1;if(al<1e-3f)al=1e-3f;
    for(int r=0;r<np;r++)for(int c=0;c<3;c++)for(int i=1;i<16;i++)z[r][c]+=q[i]*pal[(r*16+i)*3+c]/al;
    for(int a=0;a<k;a++)for(int b=a;b<k;b++)for(int m=0;m<=(a==b?0:20);m++){float mm=m/20.f,zz=0,zw=0,ww=0;
      for(int r=0;r<np;r++){const float*P=pal+r*48;float g=r?1:2;for(int c=0;c<3;c++){float w=P[id[a]*3+c]*(1-mm)+P[id[b]*3+c]*mm;zz+=g*z[r][c]*z[r][c];zw+=g*z[r][c]*w;ww+=g*w*w;}}
      float s=ww>0?zw/ww:0;if(s<0)s=0;if(s>1.98f)s=1.98f;float e=zz-2*s*zw+s*s*ww;if(e<best-1e-3f){best=e;out[0]=id[a]|id[b]<<4;out[1]=lroundf(mm*255);out[2]=lroundf(s*128);}}
    int d=255-(int)lroundf(127*q[16]);out[3]=d>253?255:d<129?129:d;}}
