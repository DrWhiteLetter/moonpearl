// Stilvorlage der Dungeons: Standardmauer, Ecke, Randsteine, Naturstein- und Plattenboden
#include "mauer.h"
static const float KF[][2]={{3.0f,2.6f},{8.6f,1.2f},{13.6f,4.2f},{7.2f,6.6f},{1.6f,8.4f},{12.2f,10.0f},{6.0f,12.2f},{14.6f,14.8f},{10.6f,15.0f},{1.2f,13.6f}};
static Pkt fels(float x,float y){return pflaster(x,y,KF,10,{10,11,12},.50f,251);}
int main(int,char**a){
  std::vector<Bild>B={{"dm_ecke",4,4,[](float x,float y){return mauerecke(x,y);}},{"dm_h",2,4,[](float x,float y){return mauerR(y,x);}},{"dm_v",4,2,[](float x,float y){return mauerR(x,y);}},{"dm_fels",2,2,fels}};
  schreibe(B,a[1]);}
