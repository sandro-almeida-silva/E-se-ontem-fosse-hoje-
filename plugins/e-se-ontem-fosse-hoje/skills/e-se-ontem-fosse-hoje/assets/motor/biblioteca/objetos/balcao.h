// Balcao da reparticao, na frente dos personagens. y = tampo.
#pragma once
#include "../nucleo/materiais.h"

inline void balcao(double y) { Em em({0, 0}, {0, 0}); forma(ret(-60, y, 1200, 62, 8), madeira(hex(0xD09050), hex(0xA0602F), .01, 21), {13, hex(0, 0)}); paint(fillM(ret(-60, y + 70, 1200, 1100)), madeira(hex(0x9A5A34), hex(0x6A3826), 0, 22)); paint(soft(fillM(ret(-60, y + 66, 1200, 40)), 12), cor(hex(0x2B1230, .55f))); for (int i = 0; i < 4; i++) { double x = -20 + i * 290; paint(strokeM(ret(x, y + 140, 250, 560, 10), 13, true), cor(hex(0x4A2622))); paint(strokeM(ret(x + 16, y + 156, 218, 528, 8), 5, true), cor(hex(0xC98A4E, .7f))); } }
// Balcao com ponta: comeca em x0 e vai ate a direita. O cliente fica de corpo inteiro do lado de fora, e o funcionario atras.
inline void balcaoCanto(double x0, double y) {
    Em em({0, 0}, {0, 0}); sombraChao(x0 + 300, 1575, 420, 26, .4f); const double H = 1575 - y; forma(ret(x0, y + 40, 1300, H - 40), madeira(hex(0x9A5A34), hex(0x6A3826), 0, 22), {13, hex(0x2B1230, .4f), -16, 0, 9}); paint(soft(fillM(ret(x0, y + 62, 1300, 34)), 10), cor(hex(0x2B1230, .55f)));
    for (int i = 0; i < 4; i++) { const double x = x0 + 40 + i * 270; paint(strokeM(ret(x, y + 126, 226, H - 190, 10), 7, true), cor(hex(0x4A2620))); paint(strokeM(ret(x + 14, y + 140, 198, H - 218, 8), 4, true), cor(hex(0xB87545))); } paint(fillM(ret(x0, 1541, 1300, 34)), cor(hex(0x5A3024))); forma(ret(x0 - 28, y, 1330, 56, 9), madeira(hex(0xD09050), hex(0xA0602F), .01, 21), {13, hex(0, 0)});
}
