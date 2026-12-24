// Parede pintada, com manchas leves e luz de um lado. y0 a y1. luz: ponto mais claro.
#pragma once
#include "../nucleo/materiais.h"

inline void paredeLisa(double y0, double y1, C c, P luz, int s = 3) { Em em({0, 0}, {0, 0}); const C e = mix(c, hex(0x3A1F45), .42), k = mix(c, hex(0xFFF0C8), .38); paint(fillM(ret(-80, y0, 1240, y1 - y0)), [=](double x, double y) { return mix(mix(k, c, sm(60, 620, hypot(x - luz.x, y - luz.y))), e, sm(520, 1350, hypot(x - luz.x, y - luz.y)) * .8 + fbm(x / 120, y / 150, s) * .16); }); }
inline void piso(double y, C a, C b) { Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, y, 1240, 2100 - y)), gradV(y, a, y + 700, b)); paint(fillM(ret(-80, y - 5, 1240, 10)), cor(TINTA)); }
inline void feixe(P a, P b, double la, double lb, C c) { Em em({0, 0}, {0, 0}); paint(soft(fillM({{{a.x - la, a.y}, {a.x + la, a.y}, {b.x + lb, b.y}, {b.x - lb, b.y}}}), 18), gradV(a.y, c, b.y, C{c.r, c.g, c.b, c.a * .1f}), SOMA); }
