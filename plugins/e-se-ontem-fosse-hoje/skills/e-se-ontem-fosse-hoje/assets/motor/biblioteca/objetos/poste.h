// Poste de rua com 8 metros, luminaria e fios.
#pragma once
#include "../nucleo/mundo.h"

inline void sombraPoste(Sombras& s, V3 p) { s.tubo(p, p + V3{0, 0, 8}, .13, .09); s.tubo(p + V3{0, -.9, 7.4}, p + V3{0, .9, 7.4}, .06, .06); }
inline void poste(const Mundo& m, V3 p, double braco) {  // braco: para que lado vai a luminaria (l)
    const double z = m.fundo(p); if (z < .5 || z > 130) return; auto L = [&](C c) { return m.longe(c, z); }; auto barra = [&](V3 a, V3 b, double ra, double rb, C c) { if (m.fundo(a) < .4 || m.fundo(b) < .4) return; P A = m.tela(a), B = m.tela(b); const double ka = m.metro(a), kb = m.metro(b); Ln f = fita({A, (A + B) * .5, B}, [&](double u) { return 2 * (ra * ka + (rb * kb - ra * ka) * u); }); pinta({fita({A, (A + B) * .5, B}, [&](double u) { return 2 * (ra * ka + (rb * kb - ra * ka) * u) + max(1.5, .025 * ka); })}, cor(L(hex(0x3A3344)))); const double x = A.x, r = ra * ka; pinta({f}, [=](double X, double) { return mix(c, mix(c, hex(0x2E2A5C), .5), sm(-r * .3, r, X - x)); }); };
    barra(p, p + V3{0, 0, 8}, .15, .1, L(hex(0xB9B0A6))); barra(p + V3{0, -.95, 7.4}, p + V3{0, .95, 7.4}, .06, .06, L(hex(0x8A6A54))); barra(p + V3{0, 0, 6.3}, p + V3{0, braco * 1.5, 6.7}, .04, .04, L(hex(0x9A94A0))); barra(p + V3{0, braco * 1.4, 6.68}, p + V3{0, braco * 1.95, 6.7}, .1, .07, L(hex(0xE8E2D2)));
    for (double l : {-.85, -.3, .3, .85}) barra(p + V3{0, l, 7.45}, p + V3{0, l, 7.66}, .045, .04, L(hex(0x6FA0A8)));
}
inline void fios(const Mundo& m, V3 a, V3 b) { for (double l : {-.85, -.3, .3, .85}) { Ln r; double w = 1.2; for (int i = 0; i <= 18; i++) { const double u = i / 18.; V3 p = a + (b + a * -1) * u + V3{0, l, 7.66 - 1.6 * u * (1 - u) - (l > 0 ? .1 : 0)}; if (m.fundo(p) < .5) continue; r.push_back(m.tela(p)); w = max(w, min(5., .014 * m.metro(p))); } if (r.size() > 1) pinta({fita(r, [=](double) { return w * .8; })}, cor(hex(0x3A3344, .8f))); } }
