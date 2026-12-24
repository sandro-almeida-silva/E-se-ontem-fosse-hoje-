// Rio de Janeiro antigo. rioMorros: ceu e morros (fundo). rioSobrados: casario. lampiao: poste a gas.
#pragma once
#include "parede_lisa.h"

inline void rioMorros(bool noite = false) {
    Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 1500)), noite ? gradV(0, hex(0x161B44), 1000, hex(0x4A3F78)) : gradV(0, hex(0x6FB8D6), 900, hex(0xFFDFA6))); Est e; e.tr = 13; e.sx = -30; e.sy = -14; e.desf = 18; e.borda = hex(0xFFE0A0, noite ? .1f : .5f); if (!noite) brilho(300, 260, 460, hex(0xFFE6A8, .7f));
    forma(curva({{-120, 900}, {60, 560}, {240, 470}, {420, 640}, {620, 760}, {900, 800}, {1200, 900}}, true), cor(noite ? hex(0x2A2F5C) : hex(0x6FA08C)), e); forma(curva({{640, 900}, {720, 560}, {800, 330}, {880, 300}, {950, 400}, {1010, 640}, {1090, 900}}, true), cor(noite ? hex(0x232850) : hex(0x7A8F96)), e);
}
inline void rioSobrados(bool noite = false) {
    Em em({0, 0}, {0, 0}); const C cs[5] = {hex(0xE9B45C), hex(0xD9765A), hex(0x7FB0A8), hex(0xF0D9B0), hex(0xC98AA0)}; Est e; e.tr = 13; e.sx = -20; e.sy = -12; e.desf = 12; e.borda = hex(0xFFE0A0, noite ? 0.f : .35f);
    for (int i = 0; i < 5; i++) { double x = -70 + i * 246, t = 560 + 90 * hsh(i, 9); C c = noite ? mix(cs[i], hex(0x1F2350), .72) : cs[i], j = noite ? hex(0x2A2348) : hex(0x5A7F92); forma(ret(x, t, 246, 700), gradV(t, c, t + 700, mix(c, hex(0x5A2A4A), .35)), e); forma({{{x - 14, t}, {x + 123, t - 80}, {x + 260, t}, {x + 260, t + 22}, {x - 14, t + 22}}}, cor(noite ? hex(0x4A2F4C) : hex(0xB5533A)), {11, hex(0x2B1230, .35f), -10, -8, 6});
        for (int k = 0; k < 2; k++) { double a = x + 34 + k * 104; forma(ret(a, t + 80, 74, 150, 36), cor(j), {9, hex(0, 0)}); paint(fillM(ret(a + 33, t + 82, 8, 146)), cor(hex(0xF3E6D0, noite ? .3f : 1.f))); forma(ret(a - 12, t + 232, 98, 22, 4), cor(hex(0xF3E6D0)), {7, hex(0, 0)}); forma(ret(a, t + 350, 74, 360, 36), cor(noite ? hex(0x33263F) : hex(0x7A4630)), {9, hex(0, 0)}); } if (noite) paint(fillM(ret(x, t - 80, 246, 800)), cor(hex(0x1A1F4A, .18f))); }
    paint(fillM(ret(-80, 1190, 1240, 40)), cor(noite ? hex(0x4A4468) : hex(0xD9C6A4))); piso(1225, noite ? hex(0x3A3560) : hex(0xB59A80), noite ? hex(0x1F1C3C) : hex(0x7A5A54)); for (int j = 0; j < 9; j++) for (int i = 0; i < 9; i++) paint(strokeM(elip(-30 + i * 140 + (j % 2) * 70, 1262 + j * 62, 58, 22), 5, true), cor(noite ? hex(0x241F44, .8f) : hex(0x7A5A54, .55f)));
}
inline void lampiao(Pos p, bool aceso = false) {
    Em em(p, {0, 0}); Est e; e.tr = 11; e.sx = -8; e.sy = -6; e.desf = 4; forma(ret(-13, -640, 26, 640), cor(hex(0x3F4A5C)), e); forma(ret(-34, -60, 68, 60, 8), cor(hex(0x3F4A5C)), e); if (aceso) brilho(0, -730, 420, hex(0xFFC860, .75f)); forma({{{-44, -790}, {44, -790}, {28, -650}, {-28, -650}}}, cor(aceso ? hex(0xFFE9A0) : hex(0xBFD9D9)), e); forma({{{-60, -790}, {60, -790}, {0, -850}}}, cor(hex(0x3F4A5C)), e);
}
