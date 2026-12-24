// Caixote de madeira com ratos. Ancora: meio da base. ratos: 0 a 2 cabecas para fora.
#pragma once
#include "rato.h"

inline void caixote(Pos p, int ratos = 0, double pulo = 0, int humor = 0) {
    for (int i = 0; i < ratos; i++) ratoFrente({p.x + ((ratos == 1 ? 0 : i * 110 - 55)) * p.escala, p.y + (-148 - fabs(sin(pulo + i * 1.7)) * 16) * p.escala, p.escala * .82}, humor);
    Em em(p, {0, 0}); Est e; e.tr = 13; e.sx = -14; e.sy = -10; e.desf = 7; e.borda = hex(0xFFD9A0, .4f); forma(ret(-130, -170, 260, 170, 6), gradV(-170, hex(0xC98C4C), 0, hex(0x8A5530)), e);
    for (int i = 1; i < 3; i++) paint(fillM(ret(-130, -170 + i * 57 - 4, 260, 8)), cor(hex(0x4A2A24))); for (double x : {-130., 96.}) forma(ret(x, -170, 34, 170), cor(hex(0xB87A40)), {6, hex(0, 0)}); for (double x : {-113., 113.}) for (double y : {-140., -86., -30.}) paint(fillM(elip(x, y, 5, 5)), cor(TINTA));
}
