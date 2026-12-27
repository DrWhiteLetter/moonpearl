// Eichhoernchen des Abspanns (053): Modell aus wild2i.cpp, eigene Haltungen
#define main w2i_haupt
#include "wild2i.cpp"
#undef main
int main(int c,char**v){Bau H;H.F.pal=PAH;H.F.st=ST;H.F.deko=[](Probe&q,V p,V n,int g,float k,float sp){if(q.m==FELL){float f=sinf(p.x*5+sinf(p.y*3)*1.3f)*sinf(p.y*3.4f+p.z*4.1f);ueber(q,7,3,.45f,.8f,.4f*ss(.4f,.9f,f));ueber(q,3,7,.3f,.8f,.6f*ss(.45f,.2f,fabsf(p.x))*(p.z<1&&p.y>3.5f));}};
  H.bild("H0",[](V p){return horn(p,0);},-1.30f,-.3f,-5.0f,16,16,.92f,.06f);H.bild("H1",[](V p){return horn(p,1);},-1.42f,-.2f,-5.6f,16,16,.80f,-.12f);alle(H.F,v[1]);}
