// Azulejo com flor de quatro petalas e barra de madeira em cima. y = topo do azulejo.
#pragma once
#include "../nucleo/materiais.h"

inline void azulejos(double y0) {
    const double ty = y0 + TOPO, tl = 118; paint(fillM(ret(0, ty, 1080, 600)), [=](double x, double y) { int c = (int)floor((x + 20) / tl), l = (int)floor((y - ty) / tl); double u = (x + 20) / tl - c - .5, v = (y - ty) / tl - l - .5, r = hypot(u, v), t = atan2(v, u); C base = mix(hex(0xC9BEB4), hex(0xB3A3A4), hsh(c, l, 8)); C az = hex(0x46548F); if (fabs(u) > .475 || fabs(v) > .475) return hex(0x5B4550); double pet = .30 * fabs(cos(2 * t)); if (r < pet && r > pet - .07) base = az; if (r < pet - .11) base = mix(base, az, .55); if (r < .05) base = hex(0xD89A3C); double cr = hypot(fabs(u) - .5, fabs(v) - .5); if (cr < .23 && cr > .17) base = az; if (cr < .11) base = hex(0xB5533A); return mix(base, hex(0x4A2F4C), sm(200, 760, fabs(x - 517)) * .45); });
    Est m; m.tr = 5; m.sombra.a = 0; forma(ret(-20, ty - 26, 1120, 28), madeira(hex(0x8A5236), hex(0x6A3A2C), 0, 4), m);
}
