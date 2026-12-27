// Leuchtende Effekte (Feuer, Blitz, Eisfunken, Laser) direkt je Texel, ohne schwarze Kontur. Koordinaten in SNES-Punkten, y nach unten.
#pragma once
#include "../link-neu/modell.h"
#include <string>
#include <functional>
struct Px{int a=0,b=0;float m=0,s=1,al=0;};
// Farbleiter: t=0 erste, t=1 zweite Farbe usw.
static Px leiter(std::initializer_list<int>L,float t,float al,float s=1){const int*f=L.begin();int n=(int)L.size();t=cl(t,0,n-1.001f);int i=(int)t;Px p;p.a=f[i];p.b=f[i+1];p.m=t-i;p.al=cl(al,0,1);p.s=s;return p;}
static inline float stufe(float t,float w=.28f){float i=floorf(t),f=t-i;return i+ss(.5f-w,.5f+w,f);} // weich gestufte Farbflaechen
static inline Px drauf(Px u,Px o){if(o.al>=.5f){o.al=std::max(o.al,u.al);return o;}return o.al>u.al?o:u;}
static inline float li(float x,float y,float ax,float ay,float bx,float by,float r1,float r2){return kegel({x,y,0},{ax,ay,0},{bx,by,0},r1,r2);}
static void bild(const char*ord,std::string n,int w,int h,std::function<Px(float,float)>f){std::vector<unsigned char>B(w*h*16*5);
  for(int y=0;y<h*4;y++)for(int x=0;x<w*4;x++){float al=0;Px m=f((x+.5f)*.25f,(y+.5f)*.25f);for(int j=0;j<2;j++)for(int i=0;i<2;i++)al+=f((x+.25f+.5f*i)*.25f,(y+.25f+.5f*j)*.25f).al*.25f;
    unsigned char*o=&B[(y*w*4+x)*5];if(al<.03f||!m.a){if(al<.3f)continue;}o[0]=m.a;o[1]=m.b;o[2]=roundf(cl(m.m,0,1)*255);o[3]=roundf(cl(m.s,0,1.98f)*128);o[4]=roundf(cl(al,0,1)*255);}
  FILE*g=fopen((std::string(ord)+"/"+n).c_str(),"wb");fwrite(B.data(),1,B.size(),g);fclose(g);}
