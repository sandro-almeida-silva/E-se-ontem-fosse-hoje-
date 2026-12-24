// Rato. De lado: ancora no meio do corpo, focinho para a direita. De frente: ancora no queixo. Vivo ou morto, sem sangue.
#pragma once
#include "../nucleo/desenho.h"

struct Rato { double ang = 0, passo = 0; bool vira = false, morto = false; C pelo = hex(0x8D7C88); };  // ang em graus: 90 = focinho para baixo; passo: fase da corrida
inline void rato(Pos p, const Rato& r = {}) {
    Em em(p, {0, 0}); const double a = r.ang * PI / 180, s = r.vira ? -1 : 1, ca = cos(a), sa = sin(a); auto M = [&](double x, double y) { x *= s; return P{x * ca - y * sa, x * sa + y * ca}; }; auto L = [&](Ln l) { for (P& q : l) q = M(q.x, q.y); return l; }; auto E = [&](double x, double y, double rx, double ry) { P c = M(x, y); return elip(c.x, c.y, rx, ry, a); };
    const C rosa = hex(0xE8A09A), esc = mix(r.pelo, hex(0x2B1230), .35); Est e; e.tr = 11; e.sx = -10; e.sy = -10; e.desf = 5; e.borda = hex(0xFFD9A0, .4f); Est e2 = e; e2.tr = 8; e2.sombra.a = 0; e2.borda.a = 0;
    const double b = r.morto ? 0 : sin(r.passo) * 14, o = r.morto ? 0 : 12 * sin(r.passo * .7);
    Path cauda = r.morto ? curva(L({{-84, 4}, {-130, 0}, {-180, 2}, {-232, 0}})) : curva(L({{-84, 10}, {-130, 26 + o}, {-170, -4 - o}, {-214, -26 + o}})); paint(strokeM(cauda, 22), cor(TINTA)); paint(strokeM(cauda, 10), cor(rosa));
    if (!r.morto) for (double l : {-1., 1.}) { forma(E(-46 + l * b, 52, 20, 10), cor(rosa), e2); forma(E(48 - l * b, 52, 16, 9), cor(rosa), e2); }
    forma(curva(L({{-100, 14}, {-78, -38}, {-10, -56}, {58, -44}, {104, -26}, {142, 10}, {110, 34}, {40, 48}, {-50, 48}}), true), cor(r.pelo), e); paint(fillM(E(-6, 30, 56, 14)), cor(hex(0xD9CBC8, .75f)));
    if (r.morto) for (double x : {-40., 34.}) { linha(L({{x, 40}, {x + 6, 62}, {x + 18, 66}}), 13, TINTA, false); linha(L({{x, 40}, {x + 6, 62}, {x + 18, 66}}), 5, rosa, false); }
    forma(E(46, -48, 26, 28), cor(esc), e2); paint(fillM(E(46, -46, 15, 17)), cor(rosa));
    if (r.morto) for (int k = 0; k < 2; k++) linha(L({{82, k ? -22. : -2.}, {102, k ? -2. : -22.}}), 8, TINTA, false); else { paint(fillM(E(90, -12, 9, 11)), cor(TINTA)); paint(fillM(E(93, -16, 3.5, 4)), cor(hex(0xffffff))); }
    forma(E(142, 8, 10, 9), cor(hex(0xE0736B)), {5, hex(0, 0)}); for (int i = 0; i < 2; i++) linha(L({{116, 12 + i * 8.}, {96, 20 + i * 16.}, {76, 20 + i * 22.}}), 5);
}
// humor: 0 = normal, 1 = feliz, 2 = encarando
inline void ratoFrente(Pos p, int humor = 0, C pelo = hex(0x8D7C88), double olhar = 0) {
    Em em(p, {0, 0}); const C rosa = hex(0xE8A09A); Est e; e.tr = 11; e.sx = -11; e.sy = -10; e.desf = 5; e.borda = hex(0xFFD9A0, .4f); Est e2 = e; e2.tr = 9; e2.sombra.a = 0;
    for (double l : {-1., 1.}) { forma(elip(l * 58, -128, 36, 38), cor(mix(pelo, hex(0x2B1230), .25)), e2); paint(fillM(elip(l * 58, -126, 21, 24)), cor(rosa)); }
    forma(curva({{0, -136}, {56, -112}, {70, -62}, {40, -12}, {0, 4}, {-40, -12}, {-70, -62}, {-56, -112}}, true), cor(pelo), e);
    for (double l : {-1., 1.}) { if (humor == 1) { linha({{l * 30 - 14, -68}, {l * 30, -84}, {l * 30 + 14, -68}}, 9); continue; } paint(strokeM(elip(l * 29, -74, 17, 20), 9, true), cor(TINTA)); paint(fillM(elip(l * 29, -74, 17, 20)), cor(hex(0xFFFAF0))); paint(fillM(elip(l * 29 + olhar * 8, -72, humor == 2 ? 6 : 9, humor == 2 ? 7 : 11)), cor(TINTA)); if (humor == 2) linha({{l * 29 - 20, -98 - l * -4}, {l * 29 + 20, -98 + l * -4}}, 9, TINTA, false); }
    for (double l : {-1., 1.}) for (int i = 0; i < 2; i++) linha({{l * 26, -32 + i * 7.}, {l * 58, -36 + i * 14.}, {l * 88, -44 + i * 24.}}, 5);
    forma(elip(0, -42, 14, 11), cor(hex(0xE0736B)), {6, hex(0, 0)}); for (double l : {-9., 1.}) forma(ret(l, -24, 8, 14, 2), cor(hex(0xFFF7EA)), {3, hex(0, 0)});
}
