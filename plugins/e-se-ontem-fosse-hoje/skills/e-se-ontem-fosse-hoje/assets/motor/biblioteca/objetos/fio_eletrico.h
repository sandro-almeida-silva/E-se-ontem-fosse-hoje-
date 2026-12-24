// Fio eletrico solto. Pontos do caminho na imagem final.
#pragma once
#include "../nucleo/desenho.h"

inline void fioEletrico(Ln f) {
    for (P& q : f) q.y += TOPO;
    paint(strokeM(curva(f), 21), cor(TINTA)); paint(strokeM(curva(f), 9), cor(hex(0xD8D2DE)));
}
