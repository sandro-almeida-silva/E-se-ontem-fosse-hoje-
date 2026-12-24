// Ficha do personagem em uma folha: corpo de frente e 3/4, pecas do rosto, cores e as 14 expressoes nas duas vistas.
// uso: ficha nena|vendedor saida.ppm
#define TELA_L 2160
#define TELA_A 3240
#define TELA_TOPO 0
#include "../nucleo/texto.h"
#include "../personagens/dona_nena_completa.h"
#include "../personagens/vendedor_completo.h"

static void rotulo(const wstring& s, double x, double y, double alt, C c = TINTA, bool centro = true) { paint(fillM(texto(s, x, y, alt, L"Arial Black", centro)), cor(c)); }
static void cartao(double x, double y, double w, double h) { paint(strokeM(ret(x, y, w, h, 22), 5, true), cor(hex(0xC9A98A))); paint(fillM(ret(x, y, w, h, 22)), cor(hex(0xF7E8D0))); }

int main(int c, char** v) {
    if (c < 3) { puts("uso: ficha nena|vendedor saida.ppm"); return 2; }
    const bool n = string(v[1]) == "nena"; const auto& ex = expressoes();
    paint(fillM(ret(0, 0, 2160, 3240)), cor(hex(0xEFD9B8))); paint(fillM(ret(0, 0, 2160, 130)), cor(TINTA));
    rotulo(n ? L"DONA NENA" : L"VENDEDOR", 60, 92, 74, hex(0xFFD84A), false); rotulo(L"E SE ONTEM FOSSE HOJE?", 1790, 86, 40, hex(0xF7E8D0));
    auto corpo = [&](Pos p, double g, const Expressao& e) { if (n) donaNenaCompleta(p, g, {e}); else vendedorCompleto(p, g, {e}); };
    auto cab = [&](Pos p, double g, const Expressao& e) { if (n) donaNenaCabeca(p, g, {e}); else vendedorCabeca(p, g, {e}); };
    // corpo inteiro
    const double k = n ? .80 : .76; for (int g = 0; g < 2; g++) { double x = 330 + g * 500; sombraChao(x, 1250, 200, 24, .35f); corpo({x, 1240, k}, g, ex[0].e); rotulo(g ? L"TR\u00CAS QUARTOS" : L"FRENTE", x, 1330, 36); }
    // pecas separadas
    const int amostra[4] = {0, 2, 3, 6}; const wchar_t* nomes[3] = {L"OLHO", L"SOBRANCELHA", L"BOCA"};
    for (int l = 0; l < 3; l++) { double y = 180 + l * 268; cartao(1130, y, 970, 246); rotulo(nomes[l], 1160, y + 46, 30, TINTA, false);
        for (int i = 0; i < 4; i++) { const Expressao& e = ex[amostra[i]].e; Em em({1250 + i * 240., y + (l == 2 ? 124 : 128), l == 0 ? (n ? 1.3 : 1.05) : l == 1 ? 1.35 : 1.05}, {0, 0}); if (l == 0) olho({0, 0}, n ? NENA_OLHO : VEND_OLHO, e.oE, -1); if (l == 1) sobrancelha({0, 0}, n ? NENA_SOBRANCELHA : VEND_SOBRANCELHA, e.sE, -1); if (l == 2) { EstiloBoca b = n ? NENA_BOCA : VEND_BOCA; b.meia = 62; b.escala = .72; boca({0, 0}, b, e.boca); } }
        for (int i = 0; i < 4; i++) rotulo(ex[amostra[i]].nome, 1250 + i * 240., y + 228, 20, hex(0x8A5A44)); }
    // cores
    struct Cr { int h; const wchar_t* n; }; const vector<Cr> cores = n ? vector<Cr>{{0xC68453, L"PELE"}, {0xD9D2D6, L"CABELO"}, {0x4B4F96, L"VESTIDO"}, {0xE9A93C, L"AVENTAL"}, {0xF0B53C, L"\u00D3CULOS"}, {0xD8432F, L"PENTE"}, {0x2B1A26, L"TRA\u00C7O"}} : vector<Cr>{{0xEFC59B, L"PELE"}, {0x7A3E3A, L"CABELO"}, {0xD9593A, L"CAMISA"}, {0xF3D9B4, L"LISTRA"}, {0x35457F, L"GRAVATA"}, {0x3C4A86, L"CAL\u00C7A"}, {0x2B1A26, L"TRA\u00C7O"}};
    cartao(1130, 990, 970, 350); rotulo(L"CORES", 1160, 1036, 30, TINTA, false);
    for (int i = 0; i < 7; i++) { double x = 1200 + i * 138.; wchar_t h[10]; swprintf(h, 10, L"#%06X", cores[i].h); paint(strokeM(elip(x, 1140, 50, 50), 10, true), cor(TINTA)); paint(fillM(elip(x, 1140, 50, 50)), cor(hex(cores[i].h))); rotulo(cores[i].n, x, 1240, 20); rotulo(h, x, 1276, 19, hex(0x8A5A44)); }
    // expressoes
    for (int g = 0; g < 2; g++) { double y0 = 1380 + g * 930; paint(fillM(ret(0, y0, 2160, 50)), cor(hex(0x754436))); rotulo(g ? L"EXPRESS\u00D5ES: TR\u00CAS QUARTOS" : L"EXPRESS\u00D5ES: FRENTE", 60, y0 + 37, 32, hex(0xF7E8D0), false);
        for (int i = 0; i < 14; i++) { double x = 168 + (i % 7) * 304., y = y0 + 262 + (i / 7) * 432; cab({x, y + (n ? 20 : 0), n ? .58 : .62}, g, ex[i].e); rotulo(ex[i].nome, x, y + 178, 23); } }
    return salvarPPM(v[2]) ? 0 : 1;
}
