// Falha no reboco com tijolo aparente. f: contorno na imagem final; s: semente das cores.
#pragma once
#include "../nucleo/desenho.h"

inline void tijoloAparente(Ln f, int s) {
    for (P& q : f) q.y += TOPO;
    Mask m = fillM(curva(f, true)); paint(strokeM(curva(f, true), 9, true), cor(hex(0x5B3038))); paint(m, [=](double x, double y) { int l = (int)floor(y / 26); double u = x + (l & 1) * 32; int c = (int)floor(u / 64); double fx = u - c * 64., fy = y - l * 26.; if (fx < 5 || fy < 5) return hex(0x5A3238); return mix(hex(0xA85A3C), hex(0x7E3E34), hsh(c, l, s)); });
}
