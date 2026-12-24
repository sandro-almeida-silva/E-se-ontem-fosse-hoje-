// Gaveta com puxador de latao. Ancora: meio da borda de cima.
#pragma once
#include "../nucleo/materiais.h"

inline void gaveta(Pos p) {
    Em em(p, {540, 1716});
    forma(ret(330, 1716, 420, 150, 10), madeira(hex(0x9A5E3A), hex(0x6E3E2D), 0, 90), {8, hex(0x2B1A3A, .4f), -12, -10, 8}); forma(elip(540, 1790, 26, 24), [](double x, double y) { return mix(hex(0xFFE09A), hex(0xA8682A), hypot(x - 531, y - 780 - 1000) / 34); }, {8, hex(0, 0)});
}
