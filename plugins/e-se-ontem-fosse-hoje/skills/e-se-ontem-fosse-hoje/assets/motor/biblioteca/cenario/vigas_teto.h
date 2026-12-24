// Vigas de madeira do teto. Na cena aprovada quase tudo fica acima do corte.
#pragma once
#include "../nucleo/materiais.h"

inline void vigasTeto() {
    Est m; m.tr = 5; m.sombra.a = 0;
    for (int i = 0; i < 4; i++) { double x = 40 + i * 300.; forma({{{x, -10}, {x + 78, -10}, {x + 66, 66}, {x + 12, 66}}}, madeira(hex(0x7A4630), hex(0x57302A), PI / 2, 20 + i), m); } forma(ret(-20, 62, 1120, 40), madeira(hex(0x8E5838), hex(0x66392C), 0, 31), m);
}
