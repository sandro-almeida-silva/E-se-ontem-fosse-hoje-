// Caneca de louca da prateleira. (x, y) = centro da base.
#pragma once
#include "../nucleo/desenho.h"

inline void canecaLouca(double x, double y, double w, double h, C c) {
    y += TOPO;
    Est e; e.tr = 4; e.sx = -w * .16; e.sy = -5; e.desf = 5; e.borda = hex(0xFFD79A, .5f);
    paint(strokeM(elip(x + w * .5, y - h * .55, w * .22, h * .25), 13), cor(TINTA)); paint(strokeM(elip(x + w * .5, y - h * .55, w * .22, h * .25), 6), cor(c)); forma(ret(x - w * .5, y - h, w, h, 8), cor(c), e); paint(fillM(ret(x - w * .5, y - h, w, 9, 4)), cor(hex(0x35457F)));
}
