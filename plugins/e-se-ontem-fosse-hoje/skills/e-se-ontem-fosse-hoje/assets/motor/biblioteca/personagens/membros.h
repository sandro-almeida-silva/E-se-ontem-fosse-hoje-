// Mao e braco: pecas comuns a todos os personagens.
#pragma once
#include "../nucleo/desenho.h"
#include "proporcao.h"

inline void mao(double x, double y, double r, C pele) { Est e; e.tr = 8; e.sx = -5; e.sy = -5; e.desf = 3; forma(elip(x, y, r, r * .92), cor(pele), e); }
inline void braco(const Ln& p, double w, C c) { P o = p[0]; paint(cut(strokeM(curva(p), w + 17), fillM(elip(o.x, o.y, w * .95, w * .95)), 0, 0, true), cor(TINTA)); paint(strokeM(curva(p), w), cor(c)); paint(strokeM(curva(p), [=](double t) { return w * .28 * sm(.12, .3, t); }), cor(mix(c, hex(0xffffff), .22))); }
