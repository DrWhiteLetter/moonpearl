// Hoehlen: Tore, Verschluesse, Treppen in der Felswand
#include "tore6.h"
static Maler teil(Maler f,int x0,int y0){return [=](float x,float y){return f(x+8*x0,y+8*y0);};}
int main(int,char**a){std::vector<Bild>B;auto T=[](int art,bool q,int typ,float ph,int z=0,bool st=false,bool sl=false){Tor6 t;t.art=art;t.quer=q;t.typ=typ;t.ph=ph;t.zeichen=z;t.stufen=st;t.schloss=sl;return tor6(t);};
  B.push_back({"h6_tq",4,3,T(0,true,OFFEN,0,-1)});B.push_back({"h6_tt",4,3,T(0,true,OFFEN,0,1,true)});B.push_back({"h6_tg",4,3,T(1,true,OFFEN,0,-1)});
  B.push_back({"h6_tl",3,4,T(0,false,OFFEN,8)});B.push_back({"h6_tgl",3,4,T(1,false,OFFEN,0)});
  B.push_back({"h6_zq",4,3,T(0,true,VERSCHLUSS,0)});B.push_back({"h6_zl",3,4,T(0,false,VERSCHLUSS,8)});B.push_back({"h6_zg",3,4,T(1,false,VERSCHLUSS,0)});
  B.push_back({"h6_sq",4,3,T(0,true,OFFEN,0,0,false,true)});
  B.push_back({"h6_sl",3,4,T(0,false,OFFEN,8,0,false,true)});
  B.push_back({"h6_bq",2,2,teil(T(0,true,BRUECHIG,0),1,1)});B.push_back({"h6_bl",2,2,teil(T(0,false,BRUECHIG,8),1,1)});
  Feld6 G=gerade6(1,true,4);G.bh=1;B.push_back({"h6_gkq",4,1,fels6(G)});G=gerade6(1,false,4);G.bw=1;B.push_back({"h6_gkl",1,4,fels6(G)});
  auto au=T(0,true,AUSGANG,0);B.push_back({"h6_aus",4,4,[=](float x,float y){return au(x,31.999f-y);}});B.push_back({"h6_st",4,4,T(1,true,STIEGE,0)});
  schreibe(B,a[1]);}
