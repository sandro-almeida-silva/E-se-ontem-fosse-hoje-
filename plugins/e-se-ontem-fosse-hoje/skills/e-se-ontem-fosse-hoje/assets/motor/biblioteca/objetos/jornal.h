// Folha de jornal com manchete. Ancora: centro. A foto fica livre entre y = -230 e 430 para desenhar por cima.
#pragma once
#include "../nucleo/texto.h"

inline void jornal(Pos p, const wstring& nome, const wstring& manchete) {
    Em em(p, {0, 0}); Est e; e.tr = 16; e.sx = -20; e.sy = -16; e.desf = 12; e.sombra = hex(0x7A5230, .35f); forma({{{-480, -790}, {470, -800}, {484, 800}, {-474, 790}}}, [](double x, double y) { return mix(hex(0xF2E4C4), hex(0xD9C196), fbm(x / 90, y / 90, 4) * .8); }, e);
    const C t = hex(0x33222B); paint(fillM(texto(nome, 0, -690, 58, L"Georgia")), cor(t)); for (double y : {-664., -652.}) paint(fillM(ret(-440, y, 880, 5)), cor(t)); paint(fillM(texto(manchete, 0, -430, 200, L"Arial Black")), cor(t)); paint(fillM(ret(-440, -380, 880, 8)), cor(t));
    for (int c = 0; c < 2; c++) for (int i = 0; i < 9; i++) paint(fillM(ret(-440 + c * 460, 500 + i * 30, 420 - (i % 4 == 3 ? 150 : hsh(i, c) * 40), 11, 4)), cor(hex(0x8A7060))); paint(strokeM(ret(-400, -330, 800, 780), 12, true), cor(t)); paint(fillM(ret(-400, -330, 800, 780)), gradV(-330, hex(0xDDB982), 450, hex(0xB98A55)));
}
