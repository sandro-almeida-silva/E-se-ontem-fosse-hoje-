// Parede de reboco quente, mais clara em volta da janela.
#pragma once
#include "../nucleo/desenho.h"

inline void paredeReboco() {
    paint(fillM(ret(0, 0, 1080, 1500)), [](double x, double y) { double d = hypot((x - 517) / 1.0, (y - 420) / 1.35); C c = mix(hex(0xEDB982), hex(0x7C4A48), sm(150, 900, d)); double n = fbm(x / 90, y / 70, 3); return mix(c, hex(0x5B3340), .20 * sm(.45, .8, n) + .05 * hsh((int)(x * 1), (int)(y * 1))); });
}
