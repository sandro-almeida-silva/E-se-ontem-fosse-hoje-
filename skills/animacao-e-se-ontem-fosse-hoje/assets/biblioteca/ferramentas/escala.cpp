// Confere a rua: nada menor do que a pessoa e todas as sombras no mesmo angulo.  uso: escala
#include "../cenario/rua_real.h"

int main() {
    double casaMin = 99, casaMax = 0, arvMin = 99, arvMax = 0, erro = 0; for (int i = -2000; i < 4000; i++) { for (int t = 0; t < 4; t++) { double h = alturaCasa({0, LOTE, FRENTE, 1, t, i}); casaMin = min(casaMin, h); casaMax = max(casaMax, h); } double h = 0; for (auto& c : copa({{0, 0, 0}, i}, i * .1)) h = max(h, c.first.h + c.second); arvMin = min(arvMin, h); arvMax = max(arvMax, h); }
    for (double g : {0., 315., 90., 135., 180., 270.}) { Mundo m; m.graus = g; const V3 d = m.sol(); const double a = atan2(d.l, d.s); for (V3 p : {V3{0, 0, 1.75}, V3{1, -1, 5}, V3{4, -1.2, 8}, V3{9, -11, 6.5}, V3{3, -9, 1.45}}) { V3 q = m.noChao(p), w; double b = atan2(q.l - p.l, q.s - p.s); erro = max(erro, fabs(remainder(b - a, 2 * PI))); erro = max(erro, fabs(hypot(q.s - p.s, q.l - p.l) / p.h - hypot(d.s, d.l) / -d.h)); if (m.naParede(p, 20, w)) erro = max(erro, fabs(remainder(atan2(w.l - p.l, w.s - p.s) - a, 2 * PI))); } }
    printf("pessoa 1.75 m | casas %.1f a %.1f m | arvores %.1f a %.1f m | poste 8.0 m | diferenca de angulo entre sombras %.1e\n", casaMin, casaMax, arvMin, arvMax, erro); const bool ok = casaMin > 1.75 * 2 && arvMin > 1.75 * 2 && erro < 1e-9; puts(ok ? "ESCALA E SOL CORRETOS" : "ERRO DE ESCALA OU DE SOL"); return ok ? 0 : 1;
}
