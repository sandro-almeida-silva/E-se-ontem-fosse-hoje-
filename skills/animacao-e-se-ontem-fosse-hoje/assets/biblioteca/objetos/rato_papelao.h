// Rato de papelao com rabo de barbante. Ancora: meio, na dobra. dobra: 0 = reto, 1 = dobrado.
#pragma once
#include "../nucleo/desenho.h"

inline void ratoPapelao(Pos p, double dobra) {
    Em em(p, {0, 0}); const C pap = hex(0xC99A5E); Est e; e.tr = 11; e.sx = -6; e.sy = -6; e.desf = 3; const double a = .85 * dobra; auto G = [&](double s, Ln l) { for (P& q : l) { double c = cos(a * s), n = sin(a * s); q = {q.x * c - q.y * n, q.x * n + q.y * c}; } return l; };
    linha(G(-1, {{-150, 10}, {-190, 40}, {-215, 8}, {-250, 34}}), 9, hex(0xE9DCC0), false);
    auto tex = [=](double x, double y) { return mix(pap, hex(0x9A6E3C), fmod(fabs(x + y * .2) + 1000, 16) < 3 ? .35 : 0); };
    forma({G(-1, {{0, -72}, {-70, -78}, {-140, -40}, {-158, 20}, {-130, 62}, {0, 62}})}, tex, e); forma({G(1, {{0, -72}, {46, -70}, {44, -112}, {82, -122}, {100, -76}, {150, -40}, {206, 16}, {150, 48}, {0, 62}})}, tex, e);
    paint(fillM({G(1, elip(118, -24, 12, 13)[0])}), cor(TINTA)); linha(G(1, {{160, 26}, {130, 34}, {108, 24}}), 7); for (int i = 0; i < 3; i++) linha(G(1, {{168, 4 + i * 8.}, {210, -14 + i * 18.}}), 4, TINTA, false); linha(G(0, {{0, -70}, {0, 60}}), 5, hex(0x8A5E34), false);
}
