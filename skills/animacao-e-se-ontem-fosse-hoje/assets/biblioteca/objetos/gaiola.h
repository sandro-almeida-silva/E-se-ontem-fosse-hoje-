// Gaiola de arame com um rato dentro. Ancora: meio da base.
#pragma once
#include "rato.h"

inline void gaiola(Pos p, double fase = 0, int humor = 0) {
    { Em em(p, {0, 0}); Est e; e.tr = 9; e.sombra.a = 0; forma(ret(-105, -190, 210, 190, 22), cor(hex(0x5A3F48)), e); paint(fillM(ret(-105, -34, 210, 34)), cor(hex(0xD9B060))); }
    ratoFrente({p.x + 10 * sin(fase) * p.escala, p.y + (-22 - fabs(sin(fase * 2)) * 8) * p.escala, p.escala * .9}, humor, hsh((int)p.x, (int)p.y) > .5 ? hex(0x8D7C88) : hex(0xA78A74), sin(fase));
    Em em(p, {0, 0}); for (int i = 0; i < 7; i++) { double x = -96 + i * 32; paint(strokeM({{{x, -190}, {x, 0}}}, 11), cor(TINTA)); paint(strokeM({{{x, -190}, {x, 0}}}, 5), cor(hex(0xC9C2C8))); } forma(ret(-112, -12, 224, 18, 5), cor(hex(0x9A8E96)), {7, hex(0, 0)}); forma(ret(-112, -200, 224, 16, 5), cor(hex(0x9A8E96)), {7, hex(0, 0)}); linha({{-26, -204}, {0, -238}, {26, -204}}, 10, TINTA, false);
}
