// Toalhinha de croche com bico de renda. Ancora: centro.
#pragma once
#include "../nucleo/desenho.h"

inline void toalhinhaCroche(Pos onde) {
    Em em(onde, {556, 1476});
    Ln b; for (int i = 0; i <= 12; i++) { double x = 388 + i * 28.; b.push_back({x, 1494 + (i & 1) * 18.}); } Path p = {{{404, 1452}, {708, 1452}, {724, 1492}}}; for (int i = 12; i >= 0; i--) p[0].push_back(b[i]); p[0].push_back({388, 1492});
    sombraChao(556, 1496, 176, 18, .35f); forma(p, gradV(1452, hex(0xF7E3C4), 1566, hex(0xD8C3BA)), {6, hex(0, 0)}); for (int i = 0; i < 12; i++) { double x = 402 + i * 28.; paint(fillM(elip(x, 1488, 5, 5)), cor(hex(0x7E5150))); }
}
