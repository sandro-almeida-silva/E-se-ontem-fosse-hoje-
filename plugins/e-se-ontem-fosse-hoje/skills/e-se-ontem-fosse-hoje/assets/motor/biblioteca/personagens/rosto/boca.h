// Peca do rosto: BOCA.
#pragma once
#include "../../nucleo/desenho.h"

struct Boca {
    double larg = .7;     // largura (1 = boca toda)
    double curva = 6;     // + sorriso, - boca caida
    double inclina = 0;   // + canto da direita mais alto
    double abre = 0;      // altura da abertura
    double forma = .3;    // parte da abertura que vai para cima (0 = riso em D, .5 = O)
    double dentes = 0;    // faixa de dentes de cima (0 a 1)
    double lingua = 0;    // tamanho da lingua (0 a 1)
    double range = 0;     // 1 = dentes cerrados
    double onda = 0;      // boca tremida
    double dx = 0;        // desloca para o lado
};
struct EstiloBoca { double meia, escala, traco, fio = 1; };  // fio: espessura do contorno (menor = sem labio grosso)

inline void boca(P c, EstiloBoca s, const Boca& b) {
    const double ab = max(0., b.abre), hw = s.meia * max(.12, b.larg); Ln up, lo, mid; c.x += b.dx;
    for (int i = 0; i <= 40; i++) {
        double u = -1 + i / 20., m = b.curva * (.5 - u * u) - b.inclina * u + b.onda * 7 * sin(2.5 * PI * u), q = pow(max(0., 1 - pow(fabs(u), 2.4)), .6);
        up.push_back({c.x + u * hw, c.y + s.escala * (m - ab * b.forma * q)}); lo.push_back({c.x + u * hw, c.y + s.escala * (m + ab * (1 - b.forma) * q)}); mid.push_back({c.x + u * hw, c.y + s.escala * m});
    }
    if (ab < 6) { double w = s.traco * sqrt(s.fio); paint(strokeM({mid}, [w](double t) { return w * (.45 + .55 * fino(t)); }), cor(TINTA)); return; }
    Path p{up}; p[0].insert(p[0].end(), lo.rbegin(), lo.rend()); Mask m = fillM(p); paint(strokeM(p, s.traco * 1.7 * s.fio, true), cor(TINTA)); paint(m, cor(hex(0x6A1F2E)));
    const double h = ab * s.escala, base = c.y + s.escala * (b.curva * .5 + ab * (1 - b.forma)), topo = base - h;
    if (b.lingua > .05) paint(cut(fillM(elip(c.x + hw * .08, base + h * .08, hw * .62, h * .48 * b.lingua)), m), cor(hex(0xD9604F)));
    const C dente = hex(0xFFF7EA); const double r = clamp(b.range, 0., 1.);
    if (r > .5) { paint(m, cor(dente)); paint(cut(strokeM({mid}, 5 * sqrt(s.fio)), m), cor(TINTA)); for (int i = -3; i <= 3; i++) paint(cut(strokeM({{{c.x + i * hw * .27, topo - 40}, {c.x + i * hw * .27, base + 40}}}, 4 * sqrt(s.fio)), m), cor(TINTA)); }
    else if (b.dentes > .05) { Ln d = up; for (int i = 40; i >= 0; i--) d.push_back({up[i].x, up[i].y + h * .30 * b.dentes}); paint(cut(fillM({d}), m), cor(dente)); }
}
