// Reparticao da saude publica, 1904: parede verde, armario de frascos, janela e quadro.
#pragma once
#include "parede_lisa.h"

inline void reparticao() {
    paredeLisa(-80, 1300, hex(0xB7B07A), {330, 330}); Em em({0, 0}, {0, 0}); Est e; e.tr = 12; e.sx = -12; e.sy = -10; e.desf = 7;
    paint(fillM(ret(-80, 900, 1240, 500)), madeira(hex(0x9A6038), hex(0x74422A), PI / 2, 31)); paint(fillM(ret(-80, 890, 1240, 22)), cor(hex(0xB97B45))); for (double y : {886., 912.}) paint(fillM(ret(-80, y, 1240, 6)), cor(TINTA));
    piso(1400, hex(0x8A5A3C), hex(0x54322C)); forma(ret(60, 330, 230, 430, 100), cor(hex(0x8A5532)), e); paint(fillM(ret(82, 352, 186, 386, 84)), gradV(352, hex(0x8FD0E0), 738, hex(0xFFE9B0))); for (double x : {171.}) paint(fillM(ret(x, 350, 10, 390)), cor(hex(0x6B3F28))); for (double y : {480., 610.}) paint(fillM(ret(80, y, 190, 10)), cor(hex(0x6B3F28)));
    forma(ret(800, 380, 250, 440, 8), madeira(hex(0x9A6038), hex(0x74422A), 0, 32), e); for (int j = 0; j < 3; j++) { paint(fillM(ret(818, 400 + j * 138, 214, 122)), cor(hex(0x4A2A28))); for (int i = 0; i < 4; i++) { const C f[4] = {hex(0x6FA7A0), hex(0xC9703F), hex(0xD9C08A), hex(0x7A6AA0)}; double x = 832 + i * 50, h = 62 + 26 * hsh(i, j, 5); forma(ret(x, 520 + j * 138 - h, 38, h, 8), cor(f[(i + j) % 4]), {6, hex(0x2B1230, .3f), -5, -3, 3}); paint(fillM(ret(x + 9, 510 + j * 138 - h, 20, 12)), cor(hex(0x8A5A34))); } }
    feixe({175, 380}, {560, 1500}, 90, 260, hex(0xFFD890, .34f));
}
