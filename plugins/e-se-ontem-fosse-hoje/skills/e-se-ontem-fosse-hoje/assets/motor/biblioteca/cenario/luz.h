// Luz da cena: feixes da janela, poeira no ar e vinheta. Os feixes usam a mesma posicao da janela.
#pragma once
#include "janela.h"

// Feixes atras dos personagens.
inline void luzJanela(Pos p) {
    Em em(p, JANELA_ANCORA);
    for (int i = 0; i < 4; i++) { double a = JX + 8 + i * 82., b = a + 66; Path p = {{{a, JY + 40}, {b, JY + 40}, {b - 330 + i * 150, 1500}, {a - 420 + i * 150, 1500}}}; paint(soft(fillM(p), 16), gradV(JY, hex(0xFFD48A, .30f), 1450, hex(0xFFB566, .03f)), SOMA); }
    brilho(560, 440, 560, hex(0xFFB45E, .50f));
}
// Feixes na frente dos personagens, mais fracos.
inline void luzFrente(Pos p) {
    Em em(p, JANELA_ANCORA);
    for (int i = 1; i < 3; i++) { double a = JX + 8 + i * 82.; Path p = {{{a, JY + 480}, {a + 66, JY + 480}, {a - 60, 1500}, {a - 180, 1500}}}; paint(soft(fillM(p), 20), cor(hex(0xFFC77A, .09f)), SOMA); }
}
inline void poeira() {
    for (int i = 0; i < 46; i++) { double x = hsh(i, 5) * 1080, y = 200 + hsh(i, 6) * 1250, r = 3 + hsh(i, 7) * 9; brilho(x, y, r * 2, hex(0xFFE2A8, (float)(.25 + .4 * hsh(i, 8)))); }
}
// Cantos frios e mais escuros.
inline void vinheta() {
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { double u = (x - W / 2.) / (W / 2.), w = (y - 960. * SS) / (960. * SS); float k = (float)(sm(.62, 1.5, sqrt(u * u * .85 + w * w)) * .50); C& d = img[(size_t)y * W + x]; d.r *= 1 - k; d.g *= 1 - k * 1.03f; d.b *= 1 - k * .82f; }
}
