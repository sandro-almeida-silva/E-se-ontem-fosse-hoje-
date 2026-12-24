// Folha de angulos do vendedor: parado em 8 angulos e 8 quadros da caminhada em 5 angulos.
// uso: angulos saida.ppm
#define TELA_L 2560
#define TELA_A 3560
#define TELA_TOPO 0
#include "../nucleo/texto.h"
#include "../personagens/vendedor_vistas.h"

static void rot(const wstring& s, double x, double y, double alt, C c = TINTA, bool centro = true) { paint(fillM(texto(s, x, y, alt, L"Arial Black", centro)), cor(c)); }
int main(int c, char** v) {
    if (c < 2) { puts("uso: angulos saida.ppm"); return 2; }
    paint(fillM(ret(0, 0, 2560, 3560)), cor(hex(0xEFD9B8))); paint(fillM(ret(0, 0, 2560, 120)), cor(TINTA)); rot(L"VENDEDOR: \u00C2NGULOS", 50, 86, 68, hex(0xFFD84A), false); const Pose n{expressoes()[0].e}, f{expressoes()[1].e};
    const wchar_t* nm[8] = {L"FRENTE", L"3/4 FRENTE", L"LADO", L"3/4 COSTAS", L"COSTAS", L"3/4 COSTAS", L"LADO", L"3/4 FRENTE"};
    for (int i = 0; i < 8; i++) { double x = 170 + i * 317; sombraChao(x, 880, 130, 16, .35f); vendedorVista({x, 875, .52}, i * 45, n); rot(nm[i], x, 940, 28); }
    for (int j = 0; j < 5; j++) { double y = 1420 + j * 510; paint(fillM(ret(0, y - 440, 2560, 44)), cor(hex(0x754436))); rot(wstring(L"ANDANDO: ") + (j == 1 ? L"3/4 DE FRENTE" : j == 3 ? L"3/4 DE COSTAS" : j == 0 ? L"DE FRENTE" : j == 2 ? L"DE LADO" : L"DE COSTAS"), 50, y - 407, 28, hex(0xF7E8D0), false); for (int i = 0; i < 8; i++) { double x = 170 + i * 317; sombraChao(x, y + 38, 90, 10, .35f); vendedorVista({x, y + 36, .3}, j * 45, f, i / 8., 1); } }
    return salvarPPM(v[1]) ? 0 : 1;
}
