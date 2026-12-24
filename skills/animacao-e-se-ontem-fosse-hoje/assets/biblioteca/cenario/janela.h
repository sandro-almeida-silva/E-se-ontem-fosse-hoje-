// Janela de madeira com folhas azuis abertas. Ancora: meio da borda de cima do vao.
#pragma once
#include "../nucleo/materiais.h"
#include "paisagem_sitio.h"

const P JANELA_ANCORA{517, 150};
inline void janela(Pos p) {
    Em em(p, JANELA_ANCORA);
    Est f; f.tr = 6; f.sx = -8; f.sy = -8; f.borda = hex(0xFFD79A, .5f);
    for (int k = 0; k < 2; k++) { double x = k ? JX + JW + 26 : JX - 26, d = k ? 88 : -88; Path folha = {{{x, JY - 10}, {x + d, JY + 26}, {x + d, JY + JH + 40}, {x, JY + JH + 10}}}; forma(folha, madeira(hex(0x4A62A0), hex(0x39497F), PI / 2, 40 + k), f); for (int i = 0; i < 13; i++) { double y = JY + 34 + i * 35.; linha({{x + d * .16, y}, {x + d * .84, y + 14}}, 5, hex(0x232B55), false); } }
    forma(ret(JX - 26, JY - 26, JW + 52, JH + 52, 6), madeira(hex(0xA9683E), hex(0x7C452F), 0, 50), f);
    paisagemSitio(fillM(ret(JX, JY, JW, JH)));
    paint(strokeM(ret(JX, JY, JW, JH), 6, true), cor(TINTA)); forma(ret(JX + JW / 2 - 8, JY, 16, JH), cor(hex(0x9A5C38)), {4, hex(0, 0)}); forma(ret(JX, JY + 205, JW, 15), cor(hex(0x9A5C38)), {4, hex(0, 0)});
}
