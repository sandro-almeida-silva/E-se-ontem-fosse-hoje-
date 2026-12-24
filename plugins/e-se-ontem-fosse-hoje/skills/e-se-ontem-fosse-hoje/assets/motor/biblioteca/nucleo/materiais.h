// Texturas usadas por mais de um item.
#pragma once
#include "desenho.h"

inline Sh madeira(C a, C b, double ang, int s) { return [=](double x, double y) { double u = x * cos(ang) + y * sin(ang), v = -x * sin(ang) + y * cos(ang); double n = fbm(u / 150, v / 11, s), f = sm(.62, .7, noise(u / 260, v / 5, s + 9)); return mix(mix(a, b, n * 1.1), hex(0x3A1F1C), f * .28); }; }
