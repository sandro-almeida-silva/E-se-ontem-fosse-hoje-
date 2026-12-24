// Estudio atual de gravacao: parede roxa, painel de luz e tela com texto. sala: apartamento de hoje.
#pragma once
#include "../nucleo/texto.h"

inline void estudio(double t, double aceso = 1) {  // aceso: 0 = tela apagada, 1 = tela com o curso
    Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 2100)), [](double x, double y) { return mix(mix(hex(0x8A4FC0), hex(0x33206A), sm(80, 900, hypot(x - 250, y - 500))), hex(0xE0507A), .7 * (1 - sm(0, 620, hypot(x - 1000, y - 1000)))); }); Est e; e.tr = 15; e.sx = -14; e.sy = -12; e.desf = 8;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) paint(fillM(ret(-30 + i * 128, 60 + j * 128, 112, 112, 12)), cor(hex((i + j) % 2 ? 0x5A3596 : 0x6C44AC)));
    if (aceso > 0) brilho(760, 430, 520, hex(0x7FD0FF, (float)(.45 * aceso))); forma(ret(530, 200, 470, 430, 26), cor(hex(0x1D1B38)), e); paint(fillM(ret(554, 224, 422, 382, 14)), gradV(224, mix(hex(0x2A2450), hex(0xFFD84A), aceso), 606, mix(hex(0x221C40), hex(0xF0803C), aceso))); const wchar_t* l[3] = {L"CURSO", L"RATO", L"RICO"}; if (aceso > .5) for (int i = 0; i < 3; i++) paint(fillM(texto(l[i], 765, 336 + i * 112, i ? 122 : 78, L"Arial Black")), cor(TINTA));
    paint(fillM(ret(-80, 1330, 1240, 700)), gradV(1330, hex(0x3A2468), 1900, hex(0x1D1440))); paint(fillM(ret(-80, 1324, 1240, 9)), cor(TINTA)); brilho(330, 1600, 420, hex(0xC090FF, .35f)); linha({{170, 450}, {170, 1420}}, 20, TINTA, false); for (double l : {-70., 70.}) linha({{170, 1330}, {170 + l, 1440}}, 14, TINTA, false);
    double p = 1 + .03 * sin(t * 9); paint(strokeM(elip(170, 330, 120 * p, 120 * p), 58, true), cor(TINTA)); brilho(170, 330, 420, hex(0xFFF0D0, .6f)); paint(strokeM(elip(170, 330, 120 * p, 120 * p), 36, true), cor(hex(0xFFFBEE)));
}
inline void salaAtual() {
    Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 2100)), [](double x, double y) { return mix(hex(0x9FD0C4), hex(0x3F6F88), sm(60, 1150, hypot(x - 300, y - 350))); }); Est e; e.tr = 14; e.sx = -14; e.sy = -12; e.desf = 8; forma(ret(700, 170, 300, 400, 8), cor(hex(0xF3E6D0)), e); paint(fillM(ret(724, 194, 252, 352)), gradV(194, hex(0x6FB8E8), 546, hex(0xFFE0B0))); for (int i = 0; i < 4; i++) paint(fillM(ret(734 + i * 60, 400 - 60 * hsh(i, 4), 48, 146 + 60 * hsh(i, 4))), cor(hex(0x6F7FA8)));
    forma(ret(40, 250, 260, 200, 8), cor(hex(0xE9A050)), e); paint(fillM(elip(170, 350, 62, 62)), cor(hex(0xC9402F))); forma(ret(-60, 860, 1200, 420, 90), gradV(860, hex(0xE0704A), 1280, hex(0x9A3A44)), e); for (double x : {260., 780.}) forma(ret(x, 900, 200, 180, 30), cor(hex(0xF0C860)), e); paint(fillM(ret(-80, 1260, 1240, 900)), cor(hex(0xB98A64))); paint(fillM(ret(-80, 1254, 1240, 10)), cor(TINTA));
}
