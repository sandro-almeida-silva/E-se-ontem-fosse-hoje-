// Grade de cadeia. y = base das barras: fora da tela em cima ate 1920 embaixo.
#pragma once
#include "../nucleo/desenho.h"

inline void grade(double y) { Em em({0, 0}, {0, 0}); for (int i = 0; i < 6; i++) { double x = -85 + i * 250; paint(strokeM({{{x, y - 2100}, {x, y}}}, 58), cor(TINTA)); paint(strokeM({{{x, y - 2100}, {x, y}}}, 36), gradH(x - 18, hex(0xB4B2C4), x + 18, hex(0x5E5A74))); } for (double d : {180., 1650.}) { paint(fillM(ret(-40, y - d - 34, 1160, 68)), cor(TINTA)); paint(fillM(ret(-40, y - d - 23, 1160, 46)), gradV(y - d - 23, hex(0xB4B2C4), y - d + 23, hex(0x5E5A74))); } }
