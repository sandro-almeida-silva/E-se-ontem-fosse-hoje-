// Plataforma de trem. estacaoFundo: trem que se desloca dx; estacaoFrente: chao e colunas.
#pragma once
#include "parede_lisa.h"

inline void estacaoFundo(double dx, double t) {
    Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 1300)), gradV(0, hex(0x86C0CC), 800, hex(0xFFDDA4))); Est e; e.tr = 14; e.sx = -16; e.sy = -14; e.desf = 9; e.borda = hex(0xFFD9A0, .4f);
    for (int i = 0; i < 4; i++) { double a = fmod(t * .5 + i * .25, 1.); paint(soft(fillM(elip(840 + dx - a * 420, 330 - a * 240, 60 + a * 130, 44 + a * 80)), 14), cor(hex(0xFFF6E6, (float)(.75 * (1 - a))))); }
    forma(ret(800 + dx, 370, 80, 170), cor(hex(0x3A3550)), e); forma(ret(560 + dx, 520, 420, 300, 90), gradV(520, hex(0x5A6E8C), 820, hex(0x2E3558)), e); forma(ret(400 + dx, 400, 200, 420, 10), cor(hex(0xB5432F)), e); paint(fillM(ret(436 + dx, 440, 128, 130, 10)), cor(hex(0xFFE3A0))); for (int i = 0; i < 2; i++) { double x = -420 - i * 860 + dx; forma(ret(x, 430, 800, 390, 14), cor(hex(0xD98A3C)), e); for (int k = 0; k < 5; k++) forma(ret(x + 36 + k * 152, 490, 112, 150, 12), cor(hex(0xFFE9B8)), {10, hex(0, 0)}); paint(fillM(ret(x, 690, 800, 24)), cor(hex(0xB5432F))); }
    for (int i = 0; i < 9; i++) forma(elip(-300 + i * 150 + dx, 850, 54, 54), cor(hex(0x4A4058)), e);
}
inline void estacaoFrente() {
    Em em({0, 0}, {0, 0}); Est e; e.tr = 14; e.sx = -14; e.sy = -10; e.desf = 8; piso(920, hex(0xD9B484), hex(0x8A5A48)); paint(fillM(ret(-80, 925, 1240, 34)), cor(hex(0xF3E2B8))); forma(ret(-80, 60, 1240, 60), cor(hex(0x7A4030)), e); for (int i = 0; i < 14; i++) forma({{{-80 + i * 90., 120}, {10 + i * 90., 120}, {-35 + i * 90., 176}}}, cor(hex(0x8A5232)), {8, hex(0, 0)}); for (double x : {60., 960.}) forma(ret(x, 120, 50, 900), cor(hex(0x4F7F78)), e);
}
