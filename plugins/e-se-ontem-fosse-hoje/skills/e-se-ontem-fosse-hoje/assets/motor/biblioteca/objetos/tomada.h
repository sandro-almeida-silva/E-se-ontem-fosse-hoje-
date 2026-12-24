// Plugue de dois pinos dourados. (x, y) = centro do corpo, perto da base.
#pragma once
#include "../nucleo/desenho.h"

inline void tomada(double x, double y) {
    y += TOPO;
    Est e; e.tr = 8; e.sombra = hex(0x5A4A86, .45f); e.sx = -8; e.sy = -5; e.desf = 4; for (double s : {-15., 15.}) forma(ret(x + s - 5, y - 74, 10, 34, 3), cor(hex(0xE2B65A)), {6, hex(0, 0)}); forma(ret(x - 32, y - 44, 64, 56, 13), cor(hex(0xF4EFE8)), e);
}
