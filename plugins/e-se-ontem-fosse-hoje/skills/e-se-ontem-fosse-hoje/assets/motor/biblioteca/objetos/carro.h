// Carro generico estacionado, em escala real: 4 metros por 1,45 m de altura.
#pragma once
#include "../nucleo/mundo.h"

struct Carro { double s, l; C c; int sentido = 1; };  // l: centro; sentido: para onde aponta a frente
const double CARRO_PERFIL[][2] = {{-2, .35}, {-2.03, .72}, {-1.9, .95}, {-1.45, 1.02}, {-1.0, 1.42}, {.35, 1.45}, {1.02, 1.0}, {1.8, .88}, {2.02, .66}, {2.0, .35}};
inline void sombraCarro(Sombras& s, const Carro& c) { for (int k = 0; k < 2; k++) { Face f; for (auto& p : CARRO_PERFIL) if (k == 0 ? p[1] < 1.1 : p[1] > .9 && fabs(p[0]) < 1.5) for (double w : {-.84, .84}) f.push_back({c.s + c.sentido * p[0], c.l + w * (k ? .82 : 1), p[1] - (k == 0 && p[1] < .4 ? .3 : 0)}); s.cai(f); } }
inline void carro(const Mundo& m, const Carro& c) {
    const V3 o{c.s, c.l, 0}; const double z = m.fundo(o); if (z < 2.6 || z > 110) return; auto T = [&](double f, double w, double h) { return V3{c.s + c.sentido * f, c.l + w, h}; }; const double q = m.camL() > c.l ? 1 : -1, e = max(1., .016 * m.metro(o)); auto larg = [](double h) { return h > 1.03 ? .84 - (h - 1.03) * .42 : .84; };
    auto face = [&](const Face& f, C a, V3 n, bool tr = true) { Path p = m.face(f); if (p.empty()) return; if (tr) paint(strokeM(p, e * 2, true), cor(m.longe(hex(0x2E2436), z))); pinta(p, cor(m.cor3(a, n, z))); }; const int N = 10; const auto& k = CARRO_PERFIL;
    for (int i = 0; i + 1 < N; i++) { const double df = k[i + 1][0] - k[i][0], dh = k[i + 1][1] - k[i][1], h = hypot(df, dh); V3 n{-c.sentido * dh / h, 0, df / h}, a = T(k[i][0], 0, k[i][1]); if (n.s * (m.camS() - a.s) + n.h * (m.altCam - a.h) <= 0) continue; const double w0 = larg(k[i][1]), w1 = larg(k[i + 1][1]); Face f{T(k[i][0], -w0, k[i][1]), T(k[i][0], w0, k[i][1]), T(k[i + 1][0], w1, k[i + 1][1]), T(k[i + 1][0], -w1, k[i + 1][1])}; face(f, c.c, n);
        if (i == 3 || i == 5) { auto me = [&](double u, double v) { double F = k[i][0] + df * u, H = k[i][1] + dh * u; return T(F, v * larg(H) * .86, H + .01); }; face({me(.1, -1), me(.1, 1), me(.9, 1), me(.9, -1)}, hex(0x86B4C4), n); }
        if (i == 0 || i == 8 || i == 7) for (double w : {-1., 1.}) if (i != 8) face({T(k[i][0] + (i ? .19 : -.02), w * .8, .74), T(k[i][0] + (i ? .19 : -.02), w * .5, .74), T(k[i][0] + (i ? .12 : -.02), w * .5, i ? .84 : .9), T(k[i][0] + (i ? .12 : -.02), w * .8, i ? .84 : .9)}, i ? hex(0xFFF6D8) : hex(0xD9383A), n); }
    const V3 nl{0, q, 0}; Face p; for (auto& a : k) p.push_back(T(a[0], q * larg(a[1]), a[1])); face(p, c.c, nl); face({T(-1.98, q * .845, .35), T(-1.98, q * .845, .48), T(1.98, q * .845, .48), T(1.98, q * .845, .35)}, mix(c.c, hex(0x1A1030), .45), nl, false);
    face({T(-1.28, q * .8, 1.05), T(-.94, q * .7, 1.36), T(-.38, q * .69, 1.38), T(-.38, q * .82, 1.05)}, hex(0x5E8C9E), nl); face({T(-.28, q * .82, 1.05), T(-.28, q * .69, 1.38), T(.3, q * .69, 1.38), T(.84, q * .81, 1.05)}, hex(0x5E8C9E), nl); { V3 a = T(-.33, q * .845, .98), b = T(-.33, q * .845, .42); P A = m.tela(a), B = m.tela(b); pinta({fita({A, B}, [&](double) { return e * 1.2; })}, cor(m.longe(hex(0x2E2436), z))); }
    for (double f : {-1.25, 1.28}) for (int j = 0; j < 3; j++) { const double r = j == 0 ? .34 : j == 1 ? .2 : .07; Face d; for (int i = 0; i < 24; i++) d.push_back(T(f + r * cos(i * PI / 12), q * .86, .33 + r * sin(i * PI / 12))); face(d, j == 0 ? hex(0x2A2430) : j == 1 ? hex(0xC9C4C8) : hex(0x7A7480), nl, false); }
}
