// Folha do guarda-roupa: cada traje de frente, em tres quartos e de costas.  uso: guarda_roupa saida.ppm
#define TELA_L 2880
#define TELA_A 2620
#define TELA_TOPO 0
#include "../nucleo/texto.h"
#include "../personagens/guarda_roupa.h"

int main(int c, char** v) {
    if (c < 2) { puts("uso: guarda_roupa saida.ppm"); return 2; }
    auto rot = [](const wstring& s, double x, double y, double a, C k, bool m) { paint(fillM(texto(s, x, y, a, L"Arial Black", m)), cor(k)); }; paint(fillM(ret(0, 0, 2880, 2620)), cor(hex(0xEFD9B8))); paint(fillM(ret(0, 0, 2880, 120)), cor(TINTA)); rot(L"GUARDA-ROUPA", 50, 86, 68, hex(0xFFD84A), false);
    const auto& g = guardaRoupa(); const Pose f{expressoes()[1].e};
    for (int i = 0; i < (int)g.size(); i++) { const double x = (i % 4) * 720, y = 870 + (i / 4) * 820; const double a[3] = {0, 315, 180}; if (i % 4) paint(fillM(ret(x - 1.5, 160, 3, 2420)), cor(hex(0xD3B68E))); for (int j = 0; j < 3; j++) { double q = x + 130 + j * 230; sombraChao(q, y + 2, 84, 11, .35f); vendedorVista({q, y, .5}, a[j], f, j == 0 ? 0 : .06, j == 0 ? 0 : 1, g[i]); } rot(g[i].nome, x + 360, y + 72, 36, TINTA, true); }
    return salvarPPM(v[1]) ? 0 : 1;
}
