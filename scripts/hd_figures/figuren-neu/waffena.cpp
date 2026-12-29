// Bogen 073 Waffen und Schilde der Wachen; Bogen 000 Gegenstaende in Links Hand, Pfeile, Herzen
#include "waffen_g.h"
static V quer(V p,float cy=4.5f,float cx=3.5f){return{cx+(p.y-cy),p.x,p.z};} // stehende Form liegend, Spitze links
static void schwert(Z&z){z.m(klinge(z.p-V{3.5f,.6f,0},1.75f,9.9f,2.7f),H61);z.k(1.35f,11.15f,5.65f,11.15f,.72f,.72f,D2);z.e(3.5f,11.1f,1.05f,.95f,1.3f,D4);z.k(3.5f,11.8f,3.5f,13.6f,.72f,.68f,D3);z.e(3.5f,14.3f,.95f,.85f,.95f,D2);
  // Faust um den Griff, Handgelenk zum Kachelrand: dort setzt der Arm der Wache an (griff() in wache.cpp)
  z.k(3.5f,14.6f,3.5f,18.f,1.05f,1.2f,WS,.5f);z.e(3.5f,13.7f,1.55f,1.35f,1.5f,WS,.6f);for(int i=0;i<3;i++)z.e(3.5f,12.9f+.8f*i,1.35f,.48f,.7f,WS,1.7f);}
static void schwertMal(Probe&q,V p,float k){if(q.m==WS)for(float y:{13.3f,14.1f})ueber(q,6,7,.25f,.75f,.8f*li(p.y-y,.12f)*ss(1.3f,1.0f,fabsf(p.x-3.5f)));if(q.m==H61){ueber(q,7,6,.55f,1.0f,.85f*li(p.x-3.5f,.30f)*ss(2.2f,3.2f,p.y));ueber(q,1,1,0,1.08f,.8f*li(p.x-2.45f,.28f)*ss(1.8f,3.f,p.y));}if(q.m==D3)ueber(q,5,5,0,1,.6f*li(sinf((p.y+p.x*.5f)*4.5f)*.22f,.06f));}
static void dreizack(Z&z){z.k(3.5f,2.f,3.5f,7.4f,.58f,.62f,H61);z.m(klinge(z.p-V{3.5f,.45f,0},.95f,2.6f,2.0f),H61);
  for(int g=-1;g<=1;g+=2){float x=3.5f+g*2.15f;z.k(3.5f,5.6f,x-g*.35f,5.35f,.62f,.55f,H61);z.k(x-g*.35f,5.35f,x,4.4f,.55f,.52f,H61);z.m(klinge(z.p-V{x,2.0f,0},.75f,2.7f,1.8f),H61);}
  z.k(3.5f,7.8f,3.5f,17.f,.80f,.80f,D2);z.b(3.5f,7.9f,.95f,.55f,.95f,.3f,D4);z.b(3.5f,9.6f,.95f,.25f,.95f,.2f,D4);}
static void dreiMal(Probe&q,V p,float k){if(q.m==D2)ueber(q,5,2,.45f,.75f,.45f*li(sinf((p.y+p.x*.45f)*2.6f)*.38f,.09f));}
static float schildD(V p){float x=fabsf(p.x-4),y=p.y;float w=y<8.5f?3.25f:3.25f-.115f*(y-8.5f)*(y-8.5f);return std::max((x-w)*.85f,std::max(2.9f+.10f*x*x-y,y-13.6f));}
static void schildF(Z&z){float d=schildD(z.p);z.m(z.X(d,.8f,.5f),H41);z.m(z.X(d+.85f,1.05f,.4f),D3);}
static void pfeilK(Z&z,V sp,V d,float l,float r,int m){V q=z.p-sp;float y=dot(q,d),x=q.x*-d.y+q.y*d.x;z.m(std::max(std::max((fabsf(x)-r*cl(y/l,0,1)*(y>l*.75f?1.f:1.f))*.75f,-y),std::max(y-l+fabsf(x)*-.35f-.1f,fabsf(q.z)-.65f+fabsf(x)*.35f)),m);}
static void stab(Z&z,float cx,float yo,float yu,float g,int kopf=0){ // Zauberstab: Kugel in weisser Klaue; g=+1 Kugel oben
  float o=g>0?yo:yu;auto Y=[&](float a){return o+g*a;};z.k(cx,Y(5.f),cx,g>0?yu:yo,1.2f,1.05f,WS);z.m(len(z.p-V{cx,Y(1.9f),.3f})-2.15f,H34);for(int s=-1;s<=1;s+=2){z.k(cx,Y(5.0f),cx+s*2.2f,Y(4.2f),.8f,.75f,WS);z.k(cx+s*2.2f,Y(4.2f),cx+s*2.1f,Y(2.0f),.75f,.25f,WS);}z.e(cx,Y(4.7f),1.5f,1.05f,1.6f,WS,.7f);}
static void hkopf(Z&z,float x,float y,float hx,float hy,bool quer){z.b(x,y,hx,hy,2.4f,1.0f,D2);if(quer){z.b(x-hx+.75f,y,.45f,hy+.25f,2.6f,.35f,D6);z.b(x+hx-.75f,y,.45f,hy+.25f,2.6f,.35f,D6);}else{z.b(x,y-hy+.75f,hx+.25f,.45f,2.6f,.35f,D6);z.b(x,y+hy-.75f,hx+.25f,.45f,2.6f,.35f,D6);}}
static void holz(Probe&q,V p,float k,bool quer){if(q.m!=D2)return;float a=quer?p.y:p.x,b=quer?p.x:p.y;ueber(q,5,2,.6f,.8f,.35f*li(sinf(a*3.1f+.5f*sinf(b*1.1f))*.32f,.05f));}
int main(int c,char**v){
  ding("sv",8,16,P4,schwert,schwertMal);ding("sh",16,8,P4,[](Z&z){z.p=quer(z.p);schwert(z);},[](Probe&q,V p,float k){schwertMal(q,quer(p),k);});
  ding("dv",8,16,P4,dreizack,dreiMal);ding("dh",16,8,P4,[](Z&z){z.p=quer(z.p);dreizack(z);},[](Probe&q,V p,float k){dreiMal(q,quer(p),k);});
  ding("sf",8,16,P4,schildF,[](Probe&q,V p,float k){float x=fabsf(p.x-4);if(q.m==D3){float w=std::max(ab({x,p.y,0},0,8.9f,2.0f,6.3f),0.f);ueber(q,1,1,0,1.05f,.95f*std::max(li(w,.42f)*(p.y<9.4f),li(ab({x,p.y,0},.55f,9.7f,1.5f,8.5f),.28f)));ueber(q,4,1,.2f,1.1f,ei(x,p.y,0,6.2f,.62f,.75f));}
    if(q.m==H41)for(float y:{4.6f,8.2f,11.3f})ueber(q,3,5,.2f,.8f,.8f*ei(x,p.y,y>10?1.9f:2.85f,y,.26f,.26f,.06f));});
  ding("ss",8,16,P4,[](Z&z){float y=(z.p.y-7.5f)/4.7f;z.p.x-=.45f*y*y;float d=std::max(fabsf(z.p.y-7.5f)-4.6f,fabsf(z.p.x-4.0f)-.95f);z.m(z.X(d,1.8f,.7f),D3);z.m(std::max(z.X(d-.3f,2.1f,.5f),2.6f-fabsf(z.p.y-7.5f+0.f)-0.f+1.2f),H41);z.m(z.X(z.B(3.2f,7.5f,.55f,4.7f),2.1f,.4f),H41);z.e(2.75f,7.5f,.75f,1.3f,1.2f,WS,.8f);});
  // Bogen 000
  ding("stab",8,16,ROT,[](Z&z){stab(z,4,1.0f,12.6f,1);});ding("stabk",8,16,ROT,[](Z&z){stab(z,4,5.0f,13.6f,1);});ding("stabu",8,16,ROT,[](Z&z){stab(z,4,3.4f,13.2f,-1);});
  ding("stabd",16,16,ROT,[](Z&z){V q=z.p-V{8,8,0};q=rz(q,-.82f);z.p=q+V{4,8,0};z.p.y+=-.1f;stab(z,4,1.8f,14.0f,1);});
  // Bogen: schraeg, stehend (obere Haelfte), liegend (linke Haelfte)
  auto Bo=[](Z&z,V p){V s=p;s.x=fabsf(p.x);z.p=s;z.m(smin(kegel(s,{0,0,0},{3.6f,-1.0f,0},1.1f,1.05f),kegel(s,{3.6f,-1.0f,0},{6.6f,-4.6f,0},1.05f,.55f),1.2f),D2);z.m(kegel(s,{0,0,0},{1.3f,-.3f,0},1.15f,1.1f),D3);z.m(kegel(s,{0,-4.6f,.1f},{6.6f,-4.7f,.1f},.26f,.26f),WS);};
  ding("bv",8,16,ROT,[=](Z&z){Bo(z,{z.p.y-8,-(z.p.x-1.75f),z.p.z});});ding("bh",16,8,ROT,[=](Z&z){Bo(z,{z.p.x-8,(z.p.y-6.1f),z.p.z});});
  ding("bd",16,16,ROT,[](Z&z){z.m(smin(smin(z.K(11.5f,2.f,13.0f,5.2f,.55f,1.05f),z.K(13.0f,5.2f,10.3f,10.0f,1.05f,1.1f),1.2f),smin(z.K(10.3f,10.0f,5.6f,12.1f,1.1f,1.05f),z.K(5.6f,12.1f,2.2f,11.2f,1.05f,.55f),1.2f),.8f),D2);z.k(11.5f,8.6f,9.3f,10.7f,1.25f,1.25f,D3);z.k(11.4f,2.4f,2.6f,11.0f,.26f,.26f,WS,.2f);});
  // Hammer
  ding("ho",8,16,ROT,[](Z&z){z.k(4,7,4,12.6f,.95f,.9f,H76);hkopf(z,4,4.1f,3.05f,3.2f,false);},[](Probe&q,V p,float k){holz(q,p,k,false);});
  ding("hd",16,16,ROT,[](Z&z){z.k(3.9f,11.1f,9.5f,6.3f,.95f,.9f,H76);V q=rz(z.p-V{10.2f,5.7f,0},.72f);z.p=q+V{8,8,0};hkopf(z,8,8,3.1f,3.0f,true);},[](Probe&q,V p,float k){V r=rz(p-V{10.2f,5.7f,0},.72f)+V{8,8,0};holz(q,r,k,true);});
  ding("hs",8,8,ROT,[](Z&z){z.b(4,4.0f,2.1f,3.05f,2,1.f,D2);z.b(4,4.0f,1.05f,1.05f,2.3f,.5f,D6);});
  ding("hf",8,8,ROT,[](Z&z){z.b(4,4.2f,3.1f,2.75f,2,.9f,D2);z.b(4,4.2f,2.0f,1.7f,2.3f,.5f,D6);z.b(4,4.2f,1.2f,.9f,2.5f,.4f,D2);});
  ding("hv",8,16,ROT,[](Z&z){z.k(4,2.2f,4,4,.95f,.95f,H76);z.b(4,5.6f,3.1f,1.9f,2.0f,1.f,D2);z.b(4,10.3f,3.15f,3.1f,2.6f,1.1f,D2,.4f);z.b(4,10.6f,1.9f,1.9f,3.3f,.5f,D6,.3f);z.b(4,10.6f,1.0f,1.0f,3.6f,.4f,D2,.3f);});
  ding("hq",8,8,ROT,[](Z&z){z.k(5,4,7.2f,4,.9f,.9f,H76);hkopf(z,2.95f,4,2.75f,2.75f,true);},[](Probe&q,V p,float k){holz(q,p,k,true);});
  ding("hg",8,8,ROT,[](Z&z){z.k(4.8f,4.0f,12,4.0f,.9f,.9f,H76);});
  ding("hu",8,16,ROT,[](Z&z){z.k(4,11,4,14.2f,.95f,.9f,H76);hkopf(z,4,7.6f,3.05f,3.8f,false);},[](Probe&q,V p,float k){holz(q,p,k,false);});
  // Bumerang: Kante aus zwei Fluegeln, Beschlaege
  ding("bum",16,16,ROT,[](Z&z){float a=smin(z.K(6.6f,6.7f,13.6f,6.0f,1.6f,1.15f),z.K(6.6f,6.7f,6.0f,12.6f,1.6f,1.15f),.8f);z.m(z.X(a,.8f,.7f),H34);z.m(std::max(z.X(a-.2f,1.f,.5f),12.4f-z.p.x),WS);z.m(std::max(z.X(a-.2f,1.f,.5f),11.4f-z.p.y),WS);z.e(6.5f,6.6f,.95f,.95f,1.3f,WS);},[](Probe&q,V p,float k){if(q.m==H34)ueber(q,3,5,.15f,.8f,.7f*std::max(li(ab(p,8.6f,6.5f,11.8f,6.2f),.16f),li(ab(p,6.35f,8.6f,6.1f,10.8f),.16f)));});
  auto hm=[](Probe&q,V p,float k){ueber(q,1,1,0,1.08f,.95f*ei(p.x,p.y,2.15f,2.35f,.72f,.58f));ueber(q,4,1,.4f,1.05f,.6f*ei(p.x,p.y,5.7f,2.6f,.5f,.8f));};
  ding("h1",8,8,ROT,[](Z&z){z.m(herzD(z.p-V{4,3.75f,0},.96f),H34);},hm,3);
  ding("h2",8,8,ROT,[](Z&z){z.m(herzD(rz(z.p-V{4.25f,3.75f,0},-.95f),.90f),H34);},[](Probe&q,V p,float k){ueber(q,1,1,0,1.08f,.95f*ei(p.x,p.y,5.0f,3.3f,.62f,.55f));},3);
  // Pfeile: Schaft Farbe 6, Federn 3/4
  auto schaft=[](Z&z,float ax,float ay,float bx,float by){z.k(ax,ay,bx,by,.55f,.55f,H76);};
  ding("p1",8,8,GRUEN,[=](Z&z){schaft(z,3.5f,3.f,3.5f,12);feder(z,{3.5f,2.5f,0},{0,1,0},3.9f,1.9f,H34S);},[](Probe&q,V p,float k){if(q.m==H34S)federMal(q,p,{3.5f,2.5f,0},{0,1,0},3);});
  ding("p2",8,8,GRUEN,[=](Z&z){schaft(z,3.5f,-4,3.5f,4);pfeilK(z,{3.5f,7.0f,0},{0,-1,0},3.4f,2.1f,H61);});
  ding("p3",8,8,GRUEN,[=](Z&z){schaft(z,3.f,3.5f,12,3.5f);feder(z,{2.5f,3.5f,0},{1,0,0},3.9f,1.9f,H34S);},[](Probe&q,V p,float k){if(q.m==H34S)federMal(q,p,{2.5f,3.5f,0},{1,0,0},3);});
  ding("p4",8,8,GRUEN,[=](Z&z){schaft(z,-4,3.5f,4,3.5f);pfeilK(z,{7.4f,3.5f,0},{-1,0,0},3.6f,2.1f,H61);});
  ding("p5",8,8,BLAU,[=](Z&z){schaft(z,-4,4.5f,4.4f,4.5f);});
  ding("p6",8,16,BLAU,[=](Z&z){schaft(z,5.3f,3.6f,3.7f,12.2f);V d=norm(V{-1.6f,8.6f,0});feder(z,V{5.5f,2.7f,0},d,4.0f,1.75f,H34S);},[](Probe&q,V p,float k){if(q.m==H34S)federMal(q,p,{5.5f,2.7f,0},norm(V{-1.6f,8.6f,0}),3);});
  ding("p7",8,8,BLAU,[=](Z&z){schaft(z,2.8f,3.0f,12,4.3f);feder(z,{2.4f,2.9f,0},norm(V{1,.14f,0}),4.2f,1.9f,H34S);},[](Probe&q,V p,float k){if(q.m==H34S)federMal(q,p,{2.4f,2.9f,0},norm(V{1,.14f,0}),3);});
  rechneAlle(v[1]);}
