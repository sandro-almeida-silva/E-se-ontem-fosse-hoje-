// Por do sol no sitio, com morros, cafezal e coqueiro. Desenhada dentro da mascara v, pela janela.
#pragma once
#include "../nucleo/desenho.h"

const double JX = 352, JY = 150, JW = 330, JH = 490;  // janela
inline void paisagemSitio(const Mask& v) {
    paint(v, [](double, double y) { double t = (y - JY) / JH; return t < .5 ? mix(hex(0xF08A5C), hex(0xFFC471), t * 2) : mix(hex(0xFFC471), hex(0xFFE9AE), t * 2 - 1); });
    auto dentro = [&](Mask q, Sh s) { paint(cut(q, v), s); };
    double sx = 560, sy = 440; dentro(fillM(elip(sx, sy, 190, 190)), [=](double x, double y) { return hex(0xFFF3C0, (float)pow(max(0., 1 - hypot(x - sx, y - sy) / 190), 1.4)); }); dentro(fillM(elip(sx, sy, 56, 56)), cor(hex(0xFFF9DC)));
    for (int i = 0; i < 3; i++) { double cx = 400 + i * 120., cy = 235 + (i % 2) * 62.; dentro(fillM(curva({{cx - 58, cy}, {cx - 30, cy - 17}, {cx + 5, cy - 24}, {cx + 45, cy - 11}, {cx + 66, cy}, {cx, cy + 9}}, true)), cor(hex(0xD96F62, .75f))); }
    dentro(fillM(curva({{330, 500}, {430, 455}, {520, 495}, {610, 460}, {720, 505}, {720, 700}, {330, 700}}, true)), gradV(455, hex(0xB97A78), 560, hex(0x8E6B72))); dentro(fillM(curva({{330, 560}, {440, 520}, {560, 556}, {720, 525}, {720, 700}, {330, 700}}, true)), gradV(520, hex(0x8C8A45), 640, hex(0x5C6A3A)));
    for (int i = 0; i < 7; i++) for (int j = 0; j < 3; j++) { double x = 380 + i * 48. + j * 18, y = 582 + j * 24.; dentro(fillM(elip(x, y, 17, 12)), cor(hex(0x43562F))); dentro(fillM(elip(x - 4, y - 4, 10, 6)), cor(hex(0x9FA04A))); }
    // coqueiro ao longe
    dentro(strokeM(curva({{432, 580}, {438, 500}, {452, 420}}), 9), cor(hex(0x5A3540))); for (int i = 0; i < 7; i++) { double a = -PI + i * PI / 6; dentro(strokeM(curva({{452, 420}, {452 + cos(a) * 34, 420 + sin(a) * 26 - 8}, {452 + cos(a) * 64, 420 + sin(a) * 18 + 20}}), [](double t) { return 13 * (1 - t) + 2; }), cor(hex(0x48502F))); }
}
