// Ganon geduckt von hinten noch einmal, nur fuer die mit dem Hinox geteilte Kachel (siehe plan_boss4g.py)
#define main boss2a_main
#include "boss2a.cpp"
#undef main
int main(int c,char**v){Figur F;F.pal=P5;F.st=S5;F.deko=dekoR;teil(F,"H1",32,32,16,0,1,MITTE,[](V p){return rumpfH(p,4.2f);});alle(F,v[1]);}
