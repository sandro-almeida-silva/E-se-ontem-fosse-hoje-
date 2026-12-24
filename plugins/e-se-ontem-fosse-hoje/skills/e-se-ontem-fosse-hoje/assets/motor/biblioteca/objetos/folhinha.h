// Folhinha de parede: mes e ano. Ancora: centro. solta: 0 a 1, a folha de cima cai.
#pragma once
#include "../nucleo/texto.h"

inline void folhinha(Pos p, const wstring& mes, const wstring& ano, double solta = 0, const wstring& antes = L"") {
    Em em(p, {0, 0}); Est e; e.tr = 12; e.sx = -10; e.sy = -8; e.desf = 6; forma(ret(-130, -170, 260, 340, 8), cor(hex(0x8A4038)), e); auto folha = [&](const wstring& m, float a) { paint(fillM(ret(-112, -110, 224, 262, 4)), cor(hex(0xF7EDD6, a))); paint(fillM(texto(m, 0, -28, 48, L"Cambria")), cor(hex(0xB5332A, a))); paint(fillM(texto(ano, 0, 62, 76, L"Cambria")), cor(hex(0x2B1A26, a))); for (int i = 0; i < 3; i++) paint(fillM(ret(-84, 92 + i * 17, 168, 5)), cor(hex(0xB09A80, a))); };
    folha(mes, 1); for (double x : {-60., 60.}) forma(elip(x, -140, 12, 12), cor(hex(0xE9B53C)), {6, hex(0, 0)}); if (solta < 1 && !antes.empty()) { Achata a({0, -110}, 1 + .1 * solta, 1 - .5 * solta * solta, {60 * solta * solta, 420 * solta * solta}); folha(antes, (float)(1 - pow(solta, 4))); }
}
