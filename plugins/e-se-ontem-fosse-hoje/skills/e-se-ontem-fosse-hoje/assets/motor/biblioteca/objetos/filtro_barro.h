// Filtro de barro pintado a mao, com torneira de latao. Ancora: centro da base. agua: torneira aberta.
#pragma once
#include "../nucleo/desenho.h"

inline Sh barro(double cx, double w) { return [=](double x, double y) { double u = (x - cx) / w; C c = mix(hex(0xE08A52), hex(0x8A3C2E), sm(-.35, 1, u)); c = mix(c, hex(0x7A3230), sm(.55, 1.05, -u) * .5); c = mix(c, hex(0xFFC98A), .55 * exp(-pow((u + .45) / .13, 2))); return mix(c, hex(0x6E2C2A), .22 * sm(.5, .8, fbm(x / 26, y / 9, 5))); }; }
inline void filtroBarro(Pos p, bool agua = true) {
    Em em(p, {556, 1476});
    const double x = 556; Est e; e.tr = 14; e.sombra.a = 0; sombraChao(x + 26, 1478, 176, 26, .6f);
    forma(curva({{x - 118, 1196}, {x + 118, 1196}, {x + 134, 1300}, {x + 124, 1462}, {x + 60, 1476}, {x - 60, 1476}, {x - 124, 1462}, {x - 134, 1300}}, true), barro(x, 134), e);
    forma(curva({{x - 112, 952}, {x + 112, 952}, {x + 128, 1060}, {x + 116, 1190}, {x + 50, 1200}, {x - 50, 1200}, {x - 116, 1190}, {x - 128, 1060}}, true), barro(x, 128), e);
    forma(ret(x - 130, 1180, 260, 30, 13), barro(x, 130), {9, hex(0, 0)}); forma(ret(x - 124, 934, 248, 30, 13), barro(x, 124), {9, hex(0, 0)}); Path tp = curva({{x - 110, 934}, {x - 84, 892}, {x, 874}, {x + 84, 892}, {x + 110, 934}}); forma(tp, barro(x, 110), {11, hex(0, 0)}); forma(elip(x, 862, 25, 20), barro(x, 25), {10, hex(0, 0)});
    // pintura a mao: sol e ondas
    paint(strokeM(elip(x, 1064, 25, 25), 7, true), cor(hex(0xF6DDB4))); for (int i = 0; i < 12; i++) { double a = i * PI / 6; paint(strokeM({{{x + cos(a) * 36, 1064 + sin(a) * 36}, {x + cos(a) * 53, 1064 + sin(a) * 53}}}, 7), cor(hex(0xF6DDB4))); }
    for (int k = 0; k < 2; k++) { Ln l; for (int i = 0; i <= 40; i++) { double u = -1 + i / 20.; l.push_back({x + u * 118, 1250 + k * 24 + sin(i * .95) * 6 + (1 - u * u) * 8}); } paint(strokeM({l}, 6), cor(k ? hex(0x46548F) : hex(0xF6DDB4))); }
    // barro umido e gotas
    for (int i = 0; i < 16; i++) { double a = x - 105 + hsh(i, 1, 4) * 210, b = 1305 + hsh(i, 2, 4) * 130; if (fabs(a - x) < 34) continue; paint(fillM(elip(a, b, 4, 6)), cor(hex(0xFFE6C8, .75f))); }
    // torneira
    Est m; m.tr = 7; m.sombra = hex(0x5A2A20, .5f); m.sx = -4; m.sy = -5; m.desf = 3; forma(ret(x - 18, 1338, 36, 30, 8), cor(hex(0xE8B04A)), m); forma(ret(x - 11, 1360, 22, 32, 6), cor(hex(0xD89A3C)), m); forma(ret(x - 32, 1322, 64, 16, 8), cor(hex(0xF4CB6A)), m);
    if (agua) { paint(strokeM({{{x, 1392}, {x, 1430}}}, 13), cor(hex(0x5C86C4))); paint(strokeM({{{x - 1, 1392}, {x - 1, 1430}}}, 7), cor(hex(0xE2F3FF))); }
}
