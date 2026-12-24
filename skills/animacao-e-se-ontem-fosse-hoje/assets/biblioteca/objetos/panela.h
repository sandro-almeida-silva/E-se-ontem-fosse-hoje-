// Panela esmaltada com tampa. (x, y) = centro da base.
#pragma once
#include "../nucleo/desenho.h"

inline void panela(double x, double y, double w, double h, C c) {
    y += TOPO;
    Est e; e.tr = 4; e.sx = -w * .16; e.sy = -5; e.desf = 5; e.borda = hex(0xFFD79A, .5f);
    forma(curva({{x - w * .46, y - h}, {x + w * .46, y - h}, {x + w * .5, y - h * .4}, {x + w * .42, y}, {x - w * .42, y}, {x - w * .5, y - h * .4}}, true), cor(c), e); forma(ret(x - w * .5, y - h - 8, w, 16, 7), cor(mix(c, hex(0xffffff), .35)), e); forma(elip(x, y - h - 16, 10, 9), cor(hex(0x3A2630)), e);
}
