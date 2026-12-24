// Varao de ferro para pendurar panelas, de x0 a x1.
#pragma once
#include "../nucleo/desenho.h"

inline void varao(double x0, double x1, double y) {
    y += TOPO;
    linha({{x0, y}, {x1, y}}, 11, TINTA, false); linha({{x0, y}, {x1, y}}, 4, hex(0x8D7C74), false);
}
