// Quintal de casa simples: ceu da manha, muro, roupa no varal e chao de terra.
#pragma once
#include "parede_lisa.h"

inline void quintal() {
    Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 900)), gradV(0, hex(0x7FC4D8), 700, hex(0xFFE3AC))); brilho(880, 180, 420, hex(0xFFE09A, .7f)); Est e; e.tr = 12; e.sx = -18; e.sy = -12; e.desf = 10;
    for (int i = 0; i < 5; i++) forma(elip(60 + i * 250, 560 + (i % 2) * 40, 190, 170), cor(mix(hex(0x5F9A54), hex(0x3F7A5A), hsh(i, 3))), e);
    forma(ret(-80, 610, 1240, 420), [](double x, double y) { return mix(hex(0xD98A5C), hex(0xA55A42), fbm(x / 100, y / 70, 6) + (y - 610) / 900); }, e); paint(fillM(ret(-80, 600, 1240, 34)), cor(hex(0xE9B07A))); paint(fillM(ret(-80, 634, 1240, 7)), cor(TINTA));
    linha({{-60, 300}, {540, 352}, {1140, 290}}, 8, TINTA, false); const C r[4] = {hex(0xF7F0E2), hex(0xE6DCC8), hex(0xF3E6D0), hex(0xC9D3D6)}; for (int i = 0; i < 4; i++) { double x = 40 + i * 270; /* camisa de manga comprida, ceroula e lencol: roupa branca de 1904 */ forma(i == 1 ? Path{{{x + 42, 322}, {x + 60, 334}, {x + 92, 335}, {x + 110, 324}, {x + 140, 346}, {x + 184, 474}, {x + 150, 488}, {x + 124, 402}, {x + 128, 524}, {x + 24, 522}, {x + 28, 402}, {x + 2, 486}, {x - 32, 472}, {x + 12, 344}}} : i == 3 ? Path{{{x + 18, 322}, {x + 132, 326}, {x + 146, 530}, {x + 94, 532}, {x + 76, 396}, {x + 56, 532}, {x + 4, 528}}} : Path{{{x, 322}, {x + 150, 326}, {x + 156, 480}, {x + 78, 488}, {x - 6, 482}}}, cor(r[i]), {10, hex(0x40204C, .35f), -12, -8, 6}); }
    piso(1030, hex(0xD9A868), hex(0x9A6238)); for (int i = 0; i < 30; i++) paint(fillM(elip(hsh(i, 1) * 1080, 1060 + hsh(i, 2) * 800, 12 + hsh(i, 3) * 16, 5)), cor(hex(0x8A5530, .5f)));
}
