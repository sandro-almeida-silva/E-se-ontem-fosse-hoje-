// Beco a noite: duas paredes, janela com moradora e calcada. A janela vai de x 420 a 860, y 330 a 860. vento: veneziana batendo (1 = aberta, 0 = fechada).
#pragma once
#include "rua_antiga.h"

inline C becoCor(double x, double y) { return mix(mix(hex(0x5A4A80), hex(0x2C2656), sm(150, 900, hypot(x - 150, y - 500))), hex(0x8A5A70), .25 * fbm(x / 80, y / 60, 8)); }
inline void becoParede() { Em em({0, 0}, {0, 0}); paint(fillM(ret(380, 880, 520, 306)), becoCor); piso(1185, hex(0x4A4270), hex(0x1F1A3A)); }  // parede embaixo da janela e calcada, na frente da moradora
inline void becoFundo() {
    rioMorros(true); Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 1270)), becoCor); for (int i = 0; i < 22; i++) { double x = hsh(i, 1) * 1000, y = 100 + hsh(i, 2) * 1040; paint(strokeM(ret(x, y, 74, 34, 6), 5, true), cor(hex(0x221C44, .55f))); }
    paint(fillM(ret(440, 350, 400, 500)), gradV(350, hex(0xF0B458), 850, hex(0xA85A3C))); piso(1185, hex(0x4A4270), hex(0x1F1A3A));
}
inline void becoJanela(double vento) {
    Em em({0, 0}, {0, 0}); Est e; e.tr = 13; e.sx = -10; e.sy = -10; e.desf = 6; paint(strokeM(ret(430, 340, 420, 520), 44, true), cor(TINTA)); paint(strokeM(ret(430, 340, 420, 520), 22, true), cor(hex(0x7A5A78))); forma(ret(390, 860, 500, 42, 6), cor(hex(0x8A6A88)), e);
    for (double l : {0., 1.}) { double w = 60 + 150 * (1 - vento), x = l ? 850 - w : 430; if (vento > .5) x = l ? 862 : 418 - w * 1.0; forma(ret(x, 346, w, 508, 4), cor(hex(0x3F5F7C)), e); for (int i = 0; i < 9; i++) paint(fillM(ret(x + 8, 372 + i * 53, w - 16, 9)), cor(hex(0x24304F))); }
}
