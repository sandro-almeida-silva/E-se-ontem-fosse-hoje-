// Balcao de madeira de ponta a ponta. Ancora: meio da borda de tras do tampo.
#pragma once
#include "../nucleo/materiais.h"

inline void mesa(Pos p) {
    Em em(p, {540, 1408});
    // sombra de contato e tampo em perspectiva
    Est e; e.tr = 9; e.sombra.a = 0; forma({{{-30, 1408}, {1110, 1408}, {1130, 1522}, {-50, 1522}}}, [](double x, double y) { C c = madeira(hex(0xC07A46), hex(0x8E5235), 0, 70)(x, y * 2.2); double t = (y - 1408) / 114; c = mix(hex(0x7A4440), c, .35 + .65 * t); return mix(c, hex(0xFFD08A), .50 * exp(-pow((x - 470) / 250, 2))); }, e);
    for (int i = 0; i < 2; i++) linha({{-20, 1440 + i * 36.}, {1100, 1440 + i * 36.}}, 4, hex(0x5E3230), false);
    forma(ret(-30, 1522, 1140, 46), madeira(hex(0xA9663C), hex(0x7B4530), 0, 71), e); paint(fillM(ret(-30, 1522, 1140, 8)), cor(hex(0xF3B878, .75f)));
    for (int i = 0; i < 5; i++) forma(ret(-40 + i * 236., 1572, 228, 470), [i](double x, double y) { return mix(madeira(hex(0x86502F + 0x040200 * (i % 3)), hex(0x5E352B), PI / 2, 80 + i)(x, y), hex(0x35203A), sm(1572, 2000, y) * .30); }, {6, hex(0, 0)});
    paint(soft(fillM(ret(-30, 1572, 1140, 30)), 12), cor(hex(0x2B1A26, .55f)));
    forma(ret(-30, 1948, 1140, 100), madeira(hex(0x6E4030), hex(0x4C2C2A), 0, 91), {7, hex(0, 0)});
}
