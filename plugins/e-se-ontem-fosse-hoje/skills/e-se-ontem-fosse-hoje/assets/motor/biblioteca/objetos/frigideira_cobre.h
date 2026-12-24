// Frigideira de cobre pendurada. (x, y) = ponto do gancho.
#pragma once
#include "../nucleo/desenho.h"
#include "../nucleo/materiais.h"

inline void frigideiraCobre(double x, double y, double r, double cabo) {
    y += TOPO;
    Est e; e.tr = 4; e.sx = -r * .3; e.sy = -r * .2; e.borda = hex(0xFFE0A0, .7f); linha({{x, y - 14}, {x, y - 2}}, 6, TINTA, false); forma(ret(x - 8, y, 16, cabo, 6), cor(hex(0x6B3B2A)), e); forma(elip(x, y + cabo + r * .85, r, r), [=](double a, double b) { double d = hypot(a - x + r * .3, b - y - cabo - r * .5) / r; return mix(hex(0xF0A25A), hex(0x9A4A2C), d * .8); }, e); paint(strokeM(elip(x, y + cabo + r * .85, r * .74, r * .74), 3, true), cor(hex(0x6B2E22, .7f)));
}
