// Gemeinsames fuer dungeon18*.cpp: fertige Maler der Nachbarn (Boeden, Mauern, Relief der Dinge) in eigenen Namensraeumen
#pragma once
#include "mauer.h"
#include <cstdlib>
#include <algorithm>
#include <mutex>
#include <map>
#define main main_bo
namespace bo{
#include "boeden_neu.cpp"
}
#undef main
#define main main_ma
namespace ma{
#include "mauern.cpp"
}
#undef main
#undef T
#undef S_
#include "dungeon18_relief.h"
using ma::P2;using ma::strecke;using ma::zug;using bo::wrap;using di::Hm;using di::Li;using di::relief;using di::TIEF;using di::woelb;using di::elli;using di::kap;using di::kugel;using di::ob;using di::wb;
