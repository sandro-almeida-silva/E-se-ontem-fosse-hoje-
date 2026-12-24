// Peca do rosto: OLHO. Todos os valores sao numeros, para a mola poder passar de um olho a outro.
#pragma once
#include "../../nucleo/desenho.h"

struct Olho {
    double abre = 1;      // tamanho da abertura (1 = normal, 1.3 = arregalado)
    double cima = .1;     // quanto a palpebra de cima desce (0 a 1)
    double baixo = 0;     // quanto a palpebra de baixo sobe (0 a 1)
    double inclina = 0;   // palpebra de cima: + desce por dentro (raiva), - desce por fora (tristeza)
    double fecha = 0;     // 1 = fechado, vira uma linha
    double arco = 0;      // curva da linha fechada: + para cima (riso), - para baixo (sereno)
    double pupila = 1;    // tamanho da pupila
    double ox = 0, oy = 0;  // direcao do olhar (-1 a 1)
};
struct EstiloOlho { double rx, ry, prx, pry; bool contorno; double fio = 1; };  // contorno: olho branco com traco em volta; fio: grossura desse traco

// lado: -1 = olho da esquerda da imagem, +1 = da direita
inline void olho(P c, EstiloOlho s, const Olho& o, double lado) {
    const double ab = max(.05, o.abre), rx = s.rx * (1 + max(0., ab - 1) * .5), f = clamp(o.fecha, 0., 1.), ci = clamp(o.cima, 0., 1.), ba = clamp(o.baixo, 0., 1.); Ln up, lo, mid;
    for (int i = 0; i <= 28; i++) {
        double u = -1 + i / 14., e = sqrt(max(0., 1 - u * u));
        double a = max(-s.ry * ab * e, -s.ry * ab * (1 - 2 * ci) - s.ry * .28 * (1 - u * u) - o.inclina * s.ry * lado * u), b = min(s.ry * ab * e, s.ry * ab * (1 - 2 * ba * (1 - .5 * u * u)));
        if (a > b) a = b = (a + b) / 2;
        double m = s.ry * o.arco * (.3 - .8 * (1 - u * u));
        up.push_back({c.x + u * rx, c.y + a + (m - a) * f}); lo.push_back({c.x + u * rx, c.y + b + (m - b) * f}); mid.push_back({c.x + u * rx, c.y + m});
    }
    auto ponta = [&](double t) { return 12 * s.fio * (.5 + .5 * fino(t)); };
    if (f > .88) { paint(strokeM({mid}, ponta), cor(TINTA)); return; }
    Path p{up}; p[0].insert(p[0].end(), lo.rbegin(), lo.rend()); Mask m = fillM(p);
    if (s.contorno) paint(strokeM(p, 17 * s.fio * (traco < 1 ? .5 + .5 * traco : 1), true), cor(TINTA));
    paint(m, cor(hex(0xFFFAF0, s.contorno ? 1.f : (float)clamp(.25 + (ab - 1) * 2.4, 0., .95))));
    const double t = clamp(o.pupila, .2, 1.6), px = c.x + o.ox * s.rx * .5, py = c.y + o.oy * s.ry * .5;
    paint(cut(fillM(elip(px, py, s.prx * t, s.pry * t)), m), cor(TINTA));
    paint(cut(fillM(elip(px + s.prx * .33 * t, py - s.pry * .38 * t, s.prx * .34 * t, s.pry * .32 * t)), m), cor(hex(0xffffff)));
    if (!s.contorno || ci > .12) paint(strokeM({up}, ponta), cor(TINTA));
}
