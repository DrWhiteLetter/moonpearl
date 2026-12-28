// Hoehlen (Kachelsatz 6): Felswaende, Ecken, Schraegen
#include "fels6.h"
int main(int,char**a){std::vector<Bild>B;
  auto neu=[&](const char*n,const Feld6&F){B.push_back({n,F.bw,F.bh,fels6(F)});};
  neu("h6_wq",gerade6(0,true));neu("h6_wl",gerade6(0,false));B.push_back({"h6_we",4,4,eckbild6(0,false)});B.push_back({"h6_wv",4,4,eckbild6(0,true)});neu("h6_ws",schraeg6(0));
  neu("h6_gq",gerade6(1,true));neu("h6_gl",gerade6(1,false));B.push_back({"h6_ge",4,4,eckbild6(1,false)});B.push_back({"h6_gv",4,4,eckbild6(1,true)});neu("h6_gs",schraeg6(1));
  schreibe(B,a[1]);}
