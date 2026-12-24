// Sinais que acompanham a expressao: gota, bochecha corada e marca de raiva. t = tamanho (0 some).
#pragma once
#include "../../nucleo/desenho.h"

struct Extras { double suor = 0, lagrima = 0, corado = 0, raiva = 0; };

inline void gota(P g, double t) {
    if (t < .08) return;
    forma(curva({{g.x, g.y - 24 * t}, {g.x + 13 * t, g.y + 4 * t}, {g.x, g.y + 16 * t}, {g.x - 13 * t, g.y + 4 * t}}, true), gradV(g.y - 24, hex(0xE6F4FF), g.y + 16, hex(0x7FB4E8)), {5, hex(0, 0)});
}
inline void bochecha(P c, double rx, double ry, double t) {
    paint(fillM(elip(c.x, c.y, rx, ry)), [=](double a, double b) { return hex(0xE2573F, (float)(clamp(t, 0., 1.) * max(0., 1 - hypot((a - c.x) / rx, (b - c.y) / ry)))); });
}
inline void marcaRaiva(P c, double t) {
    if (t < .08) return;
    for (int k = 0; k < 2; k++) for (int i = 0; i < 4; i++) { double a = i * PI / 2 + .3; auto q = [&](double x, double y) { return P{c.x + t * (x * cos(a) - y * sin(a)), c.y + t * (x * sin(a) + y * cos(a))}; }; paint(strokeM(curva({q(7, 30), q(9, 9), q(30, 7)}), (k ? 9 : 20) * min(1., t)), cor(k ? hex(0xE8432F) : TINTA)); }
}
