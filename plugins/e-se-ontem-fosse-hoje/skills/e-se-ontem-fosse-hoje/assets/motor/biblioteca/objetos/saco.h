// Saco de estopa cheio de ratos. Ancora: boca do saco.
#pragma once
#include "../nucleo/desenho.h"

inline void saco(Pos p, double fase = 0) { Em em(p, {0, 0}); double o = 6 * sin(fase); Est e; e.tr = 13; e.sx = -14; e.sy = -10; e.desf = 8; Path c = curva({{-26, 0}, {-88 - o, 90}, {-96 + o, 190}, {0, 226}, {96 + o, 190}, {88 - o, 90}, {26, 0}}, true); forma(c, cor(hex(0xC9A26A)), e); for (int i = 0; i < 3; i++) linha({{-14 + i * 14., 14}, {-34 + i * 34., 80}, {-26 + i * 26., 130}}, 6, hex(0x8A6238)); Path r = curva({{84, 180}, {124, 196 + o}, {150, 160 - o}}); paint(strokeM(r, 19), cor(TINTA)); paint(strokeM(r, 8), cor(hex(0xE8A09A))); forma(ret(-34, -10, 68, 20, 8), cor(hex(0x8A4A30)), {8, hex(0, 0)}); forma(curva({{-30, -8}, {-46, -44}, {0, -30}, {46, -44}, {30, -8}}, true), cor(hex(0xD9B47C)), {10, hex(0, 0)}); }
