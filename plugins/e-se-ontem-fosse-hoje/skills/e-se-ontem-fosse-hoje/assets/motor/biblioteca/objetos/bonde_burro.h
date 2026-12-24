// Bonde puxado por burro, indo para a direita. Ancora: chao, no meio do bonde. fase: passo do burro. O condutor vai em (190, -330).
#pragma once
#include "../nucleo/materiais.h"

inline void burro(Pos p, double fase) {
    Em em(p, {0, 0}); const C c = hex(0x9A7F78); Est e; e.tr = 13; e.sx = -12; e.sy = -10; e.desf = 7; e.borda = hex(0xFFD9A0, .4f); for (int i = 0; i < 4; i++) { double x = -92 + (i / 2) * 150 + (i % 2) * 34, o = sin(fase + i * PI * .75) * 26; Path l = curva({{x, -120}, {x + o * .4, -60}, {x + o, -6}}); paint(strokeM(l, 44), cor(TINTA)); paint(strokeM(l, 24), cor(i % 2 ? mix(c, hex(0x2B1230), .3) : c)); }
    linha({{-126, -190}, {-158, -150}, {-150, -90}}, 14, TINTA, false); forma(curva({{-130, -200}, {0, -214}, {110, -220}, {130, -150}, {90, -96}, {-90, -92}, {-140, -130}}, true), cor(c), e); const double b = 5 * sin(fase * 2); forma(curva({{70, -200}, {118, -306 + b}, {170, -330 + b}, {246, -262 + b}, {236, -226 + b}, {168, -240 + b}, {132, -140}}, true), cor(c), e);
    for (double l : {0., 32.}) forma(curva({{122 + l, -318 + b}, {104 + l, -400 + b}, {140 + l, -400 + b}, {152 + l, -326 + b}}, true), cor(c), e); paint(fillM(elip(178, -286 + b, 9, 11)), cor(TINTA)); forma(elip(238, -244 + b, 24, 21), cor(hex(0xE0CFC4)), {8, hex(0, 0)}); linha({{40, -216}, {60, -150}, {44, -96}}, 15, hex(0x5A2F28), false);
}
inline void bondeBurro(Pos p, double fase) {
    burro({p.x + 470 * p.escala, p.y, p.escala}, fase); Em em(p, {0, 0}); Est e; e.tr = 14; e.sx = -16; e.sy = -12; e.desf = 8; e.borda = hex(0xFFD9A0, .4f); linha({{220, -110}, {350, -150}}, 12, TINTA, false);
    for (int i = 0; i < 4; i++) forma(ret(-240 + i * 130, -430, 20, 330), cor(hex(0x8A5230)), {9, hex(0, 0)}); for (int i = 0; i < 3; i++) forma(ret(-205 + i * 130, -240, 84, 120, 8), cor(hex(0xB87A44)), {9, hex(0x2B1230, .3f), -8, -6, 5}); forma(ret(-270, -130, 520, 74, 10), cor(hex(0xD8553A)), e); forma(ret(-300, -470, 580, 46, 20), cor(hex(0xF0C560)), e); for (double x : {-150., 130.}) { forma(elip(x, -34, 42, 42), cor(hex(0x5A4A5C)), e); for (int i = 0; i < 3; i++) { double a = fase + i * PI / 3; paint(strokeM({{{x - cos(a) * 34, -34 - sin(a) * 34}, {x + cos(a) * 34, -34 + sin(a) * 34}}}, 7), cor(TINTA)); } }
}
