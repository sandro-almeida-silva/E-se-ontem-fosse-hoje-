// Moeda de 200 reis de 1901: niquel, 25 mm, com o valor no meio. Para ouro, troque o metal. Ancora: centro. gira: angulo do giro no ar.
#pragma once
#include "../nucleo/texto.h"

inline void moeda(Pos p, double gira = 0, C metal = hex(0xD6D8DE)) { Em em(p, {0, 0}); const double w = max(.18, fabs(cos(gira))); const C esc = mix(metal, hex(0x2B1230), .5); forma(elip(0, 0, 30 * w, 30), cor(metal), {9, hex(0x4A3A5A, .45f), -6, -6, 3, hex(0xFFFFFF, .7f)}); paint(strokeM(elip(0, 0, 24 * w, 24), 3, true), cor(esc)); if (w > .55) { Achata a({0, 0}, w, 1); paint(fillM(texto(L"200", 0, 8, 22, L"Arial Black")), cor(esc)); } }
