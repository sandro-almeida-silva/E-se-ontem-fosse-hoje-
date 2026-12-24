// Peca do rosto: SOBRANCELHA.
#pragma once
#include "../../nucleo/desenho.h"

struct Sobrancelha {
    double altura = 0;  // + sobe, - desce (1 = um passo do estilo)
    double angulo = 0;  // + ponta de dentro sobe (tristeza), - desce (raiva)
    double arco = 1;    // curvatura
};
struct EstiloSobrancelha { double meia, grossura; C cor; double passo = 20; };  // passo: px por unidade de altura

inline void sobrancelha(P c, EstiloSobrancelha s, const Sobrancelha& b, double lado) {
    const double y = c.y - b.altura * s.passo, d = b.angulo * 20 * lado;  // lado -1: a ponta de dentro fica a direita
    linha({{c.x - s.meia, y - d + 6 * b.arco}, {c.x, y - 9 * b.arco}, {c.x + s.meia, y + d + 6 * b.arco}}, s.grossura, s.cor);
}
