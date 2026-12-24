// Cozinha de 1904: parede, fogao a lenha e prateleira.
#pragma once
#include "parede_lisa.h"

inline void cozinhaAntiga() {
    paredeLisa(-80, 1300, hex(0xD99A64), {700, 420}, 9); Em em({0, 0}, {0, 0}); Est e; e.tr = 13; e.sx = -14; e.sy = -12; e.desf = 8; e.borda = hex(0xFFD9A0, .35f);
    for (int k = 0; k < 2; k++) { double y = 330 + k * 250; forma(ret(-20, y, 330, 26, 4), cor(hex(0x8A5230)), e); for (int i = 0; i < 3; i++) { const C c[3] = {hex(0xA8583A), hex(0x9AA0A4), hex(0xC99A62)}; forma(ret(10 + i * 96, y - 92 + 16 * ((i + k) % 2), 72, 92 - 16 * ((i + k) % 2), 16), cor(c[(i + k) % 3]), {9, hex(0x2B1230, .3f), -8, -6, 5}); } }
    forma(ret(800, 300, 210, 300, 6), cor(hex(0x8A5230)), e); paint(fillM(ret(820, 320, 170, 260)), gradV(320, hex(0x8FD0E0), 580, hex(0xFFE9B0))); paint(fillM(ret(900, 320, 10, 260)), cor(hex(0x6B3F28))); feixe({905, 330}, {500, 1500}, 85, 240, hex(0xFFD890, .32f));
}
