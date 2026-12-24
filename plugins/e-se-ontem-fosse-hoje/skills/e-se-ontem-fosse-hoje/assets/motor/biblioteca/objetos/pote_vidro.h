// Pote de vidro com tampa de madeira e mantimento colorido. (x, y) = centro da base.
#pragma once
#include "../nucleo/desenho.h"

inline void poteVidro(double x, double y, double w, double h, C c) {
    y += TOPO;
    Est e; e.tr = 4; e.sx = -w * .16; e.sy = -5; e.desf = 5; e.borda = hex(0xFFD79A, .5f);
    forma(ret(x - w * .5, y - h, w, h, 14), cor(hex(0xD8D3C4)), e); paint(fillM(ret(x - w * .5 + 5, y - h * .74, w - 10, h * .74 - 5, 9)), cor(c)); forma(ret(x - w * .42, y - h - 17, w * .84, 20, 5), cor(hex(0xB5793A)), e); paint(fillM(ret(x - w * .34, y - h * .85, 7, h * .6, 3)), cor(hex(0xffffff, .55f)));
}
