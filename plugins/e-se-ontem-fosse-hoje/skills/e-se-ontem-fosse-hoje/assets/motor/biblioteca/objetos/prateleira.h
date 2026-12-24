// Prateleira de madeira. (x, y) = canto de cima, a esquerda. veio: semente da textura.
#pragma once
#include "../nucleo/materiais.h"

inline void prateleira(double x, double y, double larg, double esp, int veio, bool suportes) {
    y += TOPO;
    Est q; q.tr = 5; q.sombra.a = 0;
    if (suportes) for (double a : {x + 58, x + larg - 44}) forma({{{a, y + 26}, {a + 18, y + 26}, {a + 18, y + 80}, {a, y + 48}}}, cor(hex(0x5E3429)), q);
    forma(ret(x, y, larg, esp, 4), madeira(hex(0xA0623C), hex(0x70402C), 0, veio), q);
}
