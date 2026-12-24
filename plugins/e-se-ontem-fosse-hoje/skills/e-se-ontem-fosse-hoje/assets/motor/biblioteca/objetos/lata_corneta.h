// Lata e corneta do ratoeiro. Ancora: alca da lata e bocal da corneta.
#pragma once
#include "../nucleo/desenho.h"

inline void lata(Pos p) { Em em(p, {0, 0}); linha({{-50, 40}, {0, -6}, {50, 40}}, 10, TINTA, false); forma({{{-62, 36}, {62, 36}, {54, 170}, {-54, 170}}}, gradH(-60, hex(0xD5D2DC), 60, hex(0x85809A)), {12, hex(0x2B1230, .3f), -10, -6, 6}); paint(fillM(ret(-60, 80, 120, 34)), cor(hex(0xC9402F))); }
inline void corneta(Pos p, double lado = 1) { Em em(p, {0, 0}); Achata ac({0, 0}, lado, 1); forma({{{0, -9}, {110, -16}, {170, -56}, {170, 56}, {110, 16}, {0, 9}}}, gradV(-50, hex(0xF6CF62), 50, hex(0xC08530)), {11, hex(0x7A3A20, .4f), -6, -8, 4}); forma(elip(170, 0, 15, 56), cor(hex(0x8A5524)), {9, hex(0, 0)}); }
