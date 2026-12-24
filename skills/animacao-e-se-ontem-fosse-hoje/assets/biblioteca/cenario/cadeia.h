// Frente da cadeia: muro de pedra, porta aberta e letreiro.
#pragma once
#include "../nucleo/texto.h"

inline void cadeia() {
    Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 1300)), [](double x, double y) { return mix(hex(0xA59AA8), hex(0x5F5474), sm(200, 1200, hypot(x - 800, y - 250)) + .15 * fbm(x / 70, y / 70, 5)); });
    for (int j = 0; j < 10; j++) for (int i = 0; i < 7; i++) if (hsh(i, j, 2) > .35) paint(strokeM(ret(-60 + i * 180 + (j % 2) * 90, 40 + j * 116, 168, 104, 16), 7, true), cor(hex(0x4F4464, .55f)));
    Est e; e.tr = 15; e.sx = -14; e.sy = -12; e.desf = 9; forma(ret(70, 330, 400, 900, 180), cor(hex(0x6E6280)), e); paint(fillM(ret(110, 370, 320, 860, 150)), gradV(370, hex(0x2A2140), 1200, hex(0x120E22))); for (int i = 0; i < 4; i++) { paint(fillM(ret(-60 + i * 36, 420, 15, 800)), cor(TINTA)); } forma(ret(640, 480, 300, 240, 10), cor(hex(0x2A2140)), e); for (int i = 0; i < 4; i++) forma(ret(672 + i * 68, 480, 22, 240), cor(hex(0x9A96AC)), {7, hex(0, 0)});
    forma(ret(170, 170, 760, 124, 12), cor(hex(0xE3C78E)), e); paint(fillM(texto(L"CADEIA", 550, 266, 92, L"Cambria")), cor(TINTA)); paint(fillM(ret(-80, 1200, 1240, 900)), gradV(1200, hex(0xD9A878), 1900, hex(0x8A5A50))); paint(fillM(ret(-80, 1194, 1240, 10)), cor(TINTA)); paint(soft(fillM({{{960, -80}, {1200, -80}, {900, 1900}, {380, 1900}}}), 30), cor(hex(0xFFD890, .22f)), SOMA);
}
