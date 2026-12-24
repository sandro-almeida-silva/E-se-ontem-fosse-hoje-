// Mala de viagem com rabos de rato para fora. Ancora: alca.
#pragma once
#include "../nucleo/desenho.h"

inline void mala(Pos p, double fase = 0) {
    Em em(p, {0, 0}); for (int i = 0; i < 5; i++) { double x = -110 + i * 54, o = 16 * sin(fase + i * 1.3); Path c = curva({{x, 70}, {x + o * .4 - 14, 22}, {x + 22 + o, -22}, {x + 2 + o * 1.4, -72}, {x + 22 + o * 1.8, -96}}); if (i == 2) continue; paint(strokeM(c, 25), cor(TINTA)); paint(strokeM(c, 13), cor(hex(0xE8A09A))); }
    linha({{-40, 48}, {-30, 2}, {30, 2}, {40, 48}}, 18, TINTA, false); Est e; e.tr = 14; e.sx = -14; e.sy = -10; e.desf = 7; e.borda = hex(0xFFD9A0, .4f); forma(ret(-155, 46, 310, 200, 22), gradV(46, hex(0xA9603A), 246, hex(0x6E3829)), e); for (double x : {-100., 70.}) paint(fillM(ret(x, 46, 30, 200)), cor(hex(0xD9A85C))); paint(fillM(ret(-155, 92, 310, 7)), cor(TINTA));
}
