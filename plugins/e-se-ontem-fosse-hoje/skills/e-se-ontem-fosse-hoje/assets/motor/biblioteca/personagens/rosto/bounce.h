// Troca de expressao com bounce: mola amortecida, uma peca atras da outra, e a cabeca achata e estica.
#pragma once
#include "expressoes.h"

const double MOLA_FREQ = 3.1, MOLA_FREIO = 7;  // balancos por segundo e rapidez com que para; passa do alvo em ~30%
// 0 antes da troca, passa de 1, volta e para em 1. t em segundos desde a troca.
inline double mola(double t) { return t <= 0 ? 0 : 1 - exp(-MOLA_FREIO * t) * cos(2 * PI * MOLA_FREQ * t); }
inline double vai(double a, double b, double k) { return a + (b - a) * k; }

inline Olho mistura(const Olho& a, const Olho& b, double k) { return {vai(a.abre, b.abre, k), vai(a.cima, b.cima, k), vai(a.baixo, b.baixo, k), vai(a.inclina, b.inclina, k), vai(a.fecha, b.fecha, k), vai(a.arco, b.arco, k), vai(a.pupila, b.pupila, k), vai(a.ox, b.ox, k), vai(a.oy, b.oy, k)}; }
inline Sobrancelha mistura(const Sobrancelha& a, const Sobrancelha& b, double k) { return {vai(a.altura, b.altura, k), vai(a.angulo, b.angulo, k), vai(a.arco, b.arco, k)}; }
inline Boca mistura(const Boca& a, const Boca& b, double k) { return {vai(a.larg, b.larg, k), vai(a.curva, b.curva, k), vai(a.inclina, b.inclina, k), vai(a.abre, b.abre, k), vai(a.forma, b.forma, k), vai(a.dentes, b.dentes, k), vai(a.lingua, b.lingua, k), vai(a.range, b.range, k), vai(a.onda, b.onda, k), vai(a.dx, b.dx, k)}; }
inline Extras mistura(const Extras& a, const Extras& b, double k) { return {vai(a.suor, b.suor, k), vai(a.lagrima, b.lagrima, k), vai(a.corado, b.corado, k), vai(a.raiva, b.raiva, k)}; }

struct Pose { Expressao e; double sx = 1, sy = 1; };  // sx, sy: achatar e esticar a cabeca, com o queixo parado
// Olhos saem primeiro; sobrancelhas 1 quadro depois, boca 2, extras 3 (a 30 qps).
inline Pose troca(const Expressao& a, const Expressao& b, double t) {
    const double q = 1 / 30.; Pose p;
    p.e = {mistura(a.oE, b.oE, mola(t)), mistura(a.oD, b.oD, mola(t)), mistura(a.sE, b.sE, mola(t - q)), mistura(a.sD, b.sD, mola(t - q)), mistura(a.boca, b.boca, mola(t - 2 * q)), mistura(a.extras, b.extras, mola(t - 3 * q))};
    const double pisca = clamp(1.25 - fabs(t) / .055, 0., 1.); p.e.oE.fecha = max(p.e.oE.fecha, pisca); p.e.oD.fecha = max(p.e.oD.fecha, pisca);
    const double antes = .09;  // a cabeca se encolhe um pouco antes, e solta na troca
    p.sy = t < -antes ? 1 : t < 0 ? 1 - .08 * sm(-antes, 0, t) : 1 - .08 * exp(-6 * t) * cos(2 * PI * MOLA_FREQ * t); p.sx = 1 / sqrt(p.sy);
    return p;
}
