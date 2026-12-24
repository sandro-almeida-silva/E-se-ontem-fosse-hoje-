// Folha das maos e conferencia de anatomia.  uso: maos saida.ppm | maos medir
#define TELA_L 2880
#define TELA_A 3560
#define TELA_TOPO 0
#include "../nucleo/texto.h"
#include "../personagens/guarda_roupa.h"

static int medir() {
    int ruim = 0, n = 0; for (int a = 0; a < TIPOS_GESTO; a++) for (int i = 0; i <= 100; i++) { GestoMao g; g.tipo = a; g.quanto = i / 100.; n++; if (!gestoSeguro(dedosDe(g))) { printf("gesto %d inseguro em %d%%\n", a, i); ruim++; } }
    for (int i = 0; i < 200; i++) for (int anda = 0; anda < 2; anda++) { const Passo s = passo(VEND_MEDIDA, i / 200., anda); for (const Braco3* b : {&s.bE, &s.bD}) { n++; const double l = b->ombro.l > 0 ? 1 : -1; const Dedos d = DEDOS[LIVRE]; const Mao3 m = mao3(eixosMao(*b, d.giro), d); const bool fora = m.e.n.l * l > -.3 || m.d[4][3].l * l > 0 || m.e.t.f + m.e.t.alto < .3, frente = m.e.n.f > .3 && b->mao.f < b->ombro.f; const P3 u = b->cotovelo + b->ombro * -1, w = b->mao + b->cotovelo * -1; const bool cot = u.f * w.alto - u.alto * w.f < 0; if (fora || frente || cot) { printf("fase %d: palma %.2f polegar %.1f cotovelo %d\n", i, m.e.n.l * l, m.d[4][3].l * l, cot); ruim++; } } }
    for (int a = 0; a < TIPOS_GESTO; a++) for (int i = 0; i < 40; i++) { GestoMao g; g.tipo = a; P3 antes{}; for (int q = 0; q <= 15; q++) { const Passo s = passo(VEND_MEDIDA, i / 40. + q / 30. * .9, 1); g.quanto = sm(0, 15, q); g.t = q / 30.; const Braco3 b = bracoGesto(s.bD, g); const P3 w = uni(b.mao + b.cotovelo * -1); n++; if (q && esc3(w, antes) < cos(32 * PI / 180)) { printf("gesto %d: antebraco gira %.0f graus num quadro\n", a, acos(esc3(w, antes)) * 180 / PI); ruim++; } antes = w; } }  // gesto de meio segundo, sem tranco
    Dedos mau = DEDOS[JOINHA]; mau.na[1] = mau.nb[1] = 3; Dedos chifre = DEDOS[JOINHA]; chifre.na[0] = chifre.nb[0] = chifre.na[3] = chifre.nb[3] = 3; Dedos ok = DEDOS[TCHAU]; ok.na[0] = 45; ok.nb[0] = 60; ok.polegarFecha = .9; for (auto& d : {mau, chifre, ok}) { n++; if (gestoSeguro(d)) { puts("a trava deixou passar um gesto ofensivo"); ruim++; } }
    printf("%d posicoes conferidas, %d erradas\n%s\n", n, ruim, ruim ? "ERRO NAS MAOS" : "MAOS CORRETAS"); return ruim ? 1 : 0;
}
int main(int c, char** v) {
    if (c < 2) { puts("uso: maos saida.ppm | medir"); return 2; } if (string(v[1]) == "medir") return medir();
    auto rot = [](const wstring& s, double x, double y, double a, C k, bool m) { paint(fillM(texto(s, x, y, a, L"Arial Black", m)), cor(k)); }; paint(fillM(ret(0, 0, 2880, 3560)), cor(hex(0xEFD9B8))); paint(fillM(ret(0, 0, 2880, 120)), cor(TINTA)); rot(L"M\u00C3OS E GESTOS", 50, 86, 68, hex(0xFFD84A), false);
    const wchar_t* nome[8] = {L"SOLTA, ANDANDO", L"SEGURAR COPO", L"LEVAR SACOLA", L"NO CELULAR", L"TCHAU", L"APONTAR", L"JOINHA", L"OFERECER"}; const auto& g = guardaRoupa(); const int tr[8] = {1, 7, 5, 2, 0, 6, 3, 4}; const double an[4] = {0, 45, 90, 180}; const Pose f{expressoes()[1].e};
    for (int i = 0; i < 8; i++) { const double x = (i % 2) * 1440, y = 920 + (i / 2) * 850; if (i % 2) paint(fillM(ret(x - 1.5, 160, 3, 3360)), cor(hex(0xD3B68E))); for (int j = 0; j < 4; j++) { const double q = x + 215 + j * 330; Maos m; m.direita.tipo = i; m.direita.t = .15; if (i == 5 && j == 0) m.direita.alvo = {.35, .9, .25}; sombraChao(q, y + 2, 84, 11, .35f); vendedorVista({q, y, .5}, j == 1 ? 315 : j == 2 ? 270 : an[j], f, .08, i ? 0 : 1, g[tr[i]], m); } rot(nome[i], x + 720, y + 72, 40, TINTA, true); }
    return salvarPPM(v[1]) ? 0 : 1;
}
