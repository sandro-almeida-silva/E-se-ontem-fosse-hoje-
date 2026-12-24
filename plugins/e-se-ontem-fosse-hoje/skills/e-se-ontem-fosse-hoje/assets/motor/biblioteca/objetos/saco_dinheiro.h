// Saco de dinheiro com o valor escrito. Ancora: boca do saco.
#pragma once
#include "../nucleo/texto.h"

inline void sacoDinheiro(Pos p, const vector<wstring>& linhas) { Em em(p, {0, 0}); Est e; e.tr = 13; e.sx = -14; e.sy = -10; e.desf = 8; forma(curva({{-28, 0}, {-104, 84}, {-122, 190}, {-70, 238}, {70, 238}, {122, 190}, {104, 84}, {28, 0}}, true), cor(hex(0xE3CB98)), e); for (size_t i = 0; i < linhas.size(); i++) paint(fillM(texto(linhas[i], 0, 146 + i * 50., i ? 40 : 58, L"Cambria")), cor(hex(0x3A2230))); forma(curva({{-30, -6}, {-54, -50}, {0, -34}, {54, -50}, {30, -6}}, true), cor(hex(0xEBD8AC)), {10, hex(0, 0)}); forma(ret(-36, -10, 72, 20, 8), cor(hex(0x8A4A30)), {8, hex(0, 0)}); }
