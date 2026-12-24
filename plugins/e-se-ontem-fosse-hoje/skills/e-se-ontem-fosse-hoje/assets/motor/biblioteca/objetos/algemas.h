// Algemas fechadas em dois pulsos. a, b: centro de cada argola.
#pragma once
#include "../nucleo/desenho.h"

inline void algemas(P a, P b, double r = 36) { Em em({0, 0}, {0, 0}); for (int k = 0; k < 2; k++) linha({a, {(a.x + b.x) / 2, max(a.y, b.y) + 26}, b}, k ? 7 : 19, k ? hex(0xC9C6D2) : TINTA, false); for (P c : {a, b}) { paint(strokeM(elip(c.x, c.y, r, r * .62), 26, true), cor(TINTA)); paint(strokeM(elip(c.x, c.y, r, r * .62), 13, true), cor(hex(0xC9C6D2))); } }
// Algemas nos pulsos de uma figura. a, b: ponto da pega de cada mao; ga, gb: angulo do antebraco em graus (os dois valores que levaD e levaE entregam). fecha: 0 = no ar, 1 = presa.
inline void algemasNoPulso(P a, double ga, P b, double gb, double esc, double fecha = 1) {
    Em em({0, 0}, {0, 0}); const C aco = hex(0xC9C6D2); P c[2]; int k = 0; for (auto [p, g] : {pair{a, ga * PI / 180}, pair{b, gb * PI / 180}}) { const P d{cos(g), sin(g)}, n{-d.y, d.x}, o{p.x - d.x * 50 * esc, p.y - d.y * 50 * esc - 70 * (1 - fecha)}; c[k++] = o; const double r = 27 * esc; auto arco = [&](double w, C x) { linha({o + n * -r, o + n * (-r * .4) + d * (7 * esc), o + n * (r * .4) + d * (7 * esc), o + n * r}, w, x, false); }; arco(25 * esc, TINTA); arco(14 * esc, aco); arco(4 * esc, hex(0xF4F3F8)); }
    const double y = max(c[0].y, c[1].y) + 52 * esc; for (int i = 1; i < 8; i++) { const double u = i / 8., v = 1 - u, x = v * v * c[0].x + 2 * u * v * (c[0].x + c[1].x) / 2 + u * u * c[1].x, z = v * v * c[0].y + 2 * u * v * y + u * u * c[1].y; paint(strokeM(elip(x, z, i % 2 ? 11 * esc : 7 * esc, 7 * esc), 9 * esc, true), cor(TINTA)); paint(strokeM(elip(x, z, i % 2 ? 11 * esc : 7 * esc, 7 * esc), 4 * esc, true), cor(aco)); }
}
