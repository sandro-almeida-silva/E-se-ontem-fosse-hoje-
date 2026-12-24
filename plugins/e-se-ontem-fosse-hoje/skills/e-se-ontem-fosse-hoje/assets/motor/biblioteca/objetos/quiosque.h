// Quiosque de rua do Rio antigo: madeira, seis lados e telhado em ponta. Vendia cafe, pao e bilhete. Ancora: meio da base.
#pragma once
#include "../nucleo/materiais.h"

inline void quiosque(Pos p) {
    Em em(p, {0, 0}); sombraChao(20, 0, 190, 18, .4f); Est e; e.tr = 13; e.sx = -18; e.sy = -10; e.desf = 9; e.borda = hex(0xFFE0A0, .4f); const C v = hex(0x3F7A62), f = hex(0xE9C27A); forma({{{-150, -190}, {150, -190}, {138, 0}, {-138, 0}}}, cor(v), e); for (double x : {-58., 58.}) linha({{x * 1.05, -186}, {x, -4}}, 6, mix(v, TINTA, .55), false); for (double x : {-100., 0., 100.}) paint(strokeM(ret(x - 34, -160, 68, 126, 6), 5, true), cor(mix(v, TINTA, .4)));
    forma(ret(-150, -430, 300, 240), cor(hex(0x4A2E34)), e); for (int i = 0; i < 5; i++) { const C g[3] = {hex(0xC9703F), hex(0x6FA7A0), hex(0xD9C08A)}; forma(ret(-118 + i * 50, -330 - 14 * (i % 2), 30, 60 + 14 * (i % 2), 8), cor(g[i % 3]), {7, hex(0, 0)}); } paint(fillM(ret(-140, -268, 280, 10)), cor(hex(0x8A5A34))); for (double x : {-150., -56., 46., 138.}) forma(ret(x, -430, 14, 240), cor(v), {7, hex(0, 0)}); forma(ret(-176, -204, 352, 28, 6), cor(f), {10, hex(0, 0)});
    for (int i = 0; i < 6; i++) forma({{{-186. + i * 62, -432}, {-124. + i * 62, -432}, {-130. + i * 62, -386}, {-155. + i * 62, -374}, {-180. + i * 62, -386}}}, cor(i % 2 ? hex(0xF3E2B8) : hex(0xC9402F)), {7, hex(0, 0)}); forma({{{-200, -432}, {200, -432}, {92, -520}, {-92, -520}}}, cor(hex(0xA8452F)), e); forma({{{-92, -520}, {92, -520}, {16, -600}, {-16, -600}}}, cor(hex(0xB9553A)), e); forma(elip(0, -612, 13, 16), cor(hex(0xF0C050)), {8, hex(0, 0)});
}
