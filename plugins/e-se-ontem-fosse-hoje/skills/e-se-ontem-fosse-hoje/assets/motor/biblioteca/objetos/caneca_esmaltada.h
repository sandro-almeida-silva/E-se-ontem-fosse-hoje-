// Caneca esmaltada branca com borda azul, cheia de agua. Ancora: centro da base.
#pragma once
#include "../nucleo/desenho.h"

inline void canecaEsmaltada(Pos p) {
    Em em(p, {556, 1502});
    const double x = 556;
    sombraChao(x + 10, 1500, 62, 13, .5f); paint(strokeM(elip(x + 50, 1462, 21, 22), 21, true), cor(TINTA)); paint(strokeM(elip(x + 50, 1462, 21, 22), 8, true), cor(hex(0xEDE6DC))); forma(curva({{x - 46, 1420}, {x + 46, 1420}, {x + 42, 1494}, {x + 34, 1502}, {x - 34, 1502}, {x - 42, 1494}}, true), gradH(x - 46, hex(0xFFF8EC), x + 46, hex(0xB9AEB8)), {9, hex(0, 0)}); forma(elip(x, 1420, 47, 12), cor(hex(0x46548F)), {8, hex(0, 0)}); paint(fillM(elip(x, 1421, 38, 7)), cor(hex(0xBFE2FA)));
}
