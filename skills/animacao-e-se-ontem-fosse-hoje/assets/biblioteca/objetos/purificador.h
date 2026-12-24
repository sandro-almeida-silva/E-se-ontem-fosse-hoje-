// Purificador eletrico inventado, sem marca, desligado. Ancora: centro da base.
#pragma once
#include "../nucleo/desenho.h"

inline void purificador(Pos p) {
    Em em(p, {904, 1486});
    sombraChao(912, 1494, 150, 22, .6f); Est e; e.tr = 13; e.sx = -20; e.sy = -10; e.desf = 7; e.sombra = hex(0x5A4A86, .5f); e.borda = hex(0xFFE2B0, .6f); forma(ret(796, 1156, 216, 330, 34), gradV(1156, hex(0xF6F1EA), 1486, hex(0xC9C6D6)), e); forma(ret(822, 1186, 164, 96, 14), gradV(1186, hex(0x2C2F55), 1282, hex(0x1C1B38)), {7, hex(0, 0)}); paint(fillM({{{836, 1190}, {880, 1190}, {846, 1278}, {826, 1278}, {826, 1206}}}), cor(hex(0xffffff, .10f)));
    forma(ret(836, 1330, 136, 126, 12), gradV(1330, hex(0x5E5A7C), 1456, hex(0x8D89A8)), {7, hex(0, 0)}); forma(ret(888, 1318, 34, 34, 7), cor(hex(0xDAD6E2)), {6, hex(0, 0)}); forma(ret(836, 1442, 136, 18, 6), cor(hex(0xDAD6E2)), {6, hex(0, 0)}); for (int i = 0; i < 3; i++) paint(fillM(elip(866 + i * 38., 1302, 7, 7)), cor(hex(0x8A86A0)));
}
