// Todos os personagens de corpo inteiro, de frente e em tres quartos, com a medida da barra da roupa.
// uso: elenco saida.ppm   (devolve 1 se alguem estiver fora da proporcao)
#define TELA_L 2560
#define TELA_A 1720
#define TELA_TOPO 0
#include "../biblioteca.h"

int main(int c, char** v) {
    if (c < 2) { puts("uso: elenco saida.ppm"); return 2; }
    struct Item { const wchar_t* nome; Corpo corpo; double k; function<void(Pos, double)> d; }; vector<Item> t; const Pose n{expressoes()[0].e};
    t.push_back({L"DONA NENA", NENA_CORPO, 640 / 1230., [&](Pos p, double g) { donaNenaCompleta(p, g, n); }}); t.push_back({L"VENDEDOR", VEND_CORPO, 726 / 1376., [&](Pos p, double g) { vendedorCompleto(p, g, n); }});
    struct Ep { const wchar_t* nome; const Pessoa* s; }; for (auto& e : {Ep{L"RAT\u00C3O", &RATAO}, Ep{L"FISCAL", &FISCAL}, Ep{L"MORADORA", &MORADORA}, Ep{L"MORADOR", &MORADOR}, Ep{L"PASSAGEIRO", &PASSAGEIRO}, Ep{L"RATOEIRO", &RATOEIRO}}) t.push_back({e.nome, corpoDe(*e.s), .56, [&n, s = e.s](Pos p, double g) { pessoa(p, *s, {g * .6}, n, PES); }});
    paint(fillM(ret(0, 0, 2560, 1720)), cor(hex(0xEFD9B8))); bool ok = true;
    for (int g = 0; g < 2; g++) for (size_t i = 0; i < t.size(); i++) {
        const double x = 170 + i * 317., y = 760 + g * 850; const Item& a = t[i]; sombraChao(x, y, 130, 16, .35f); a.d({x, y, a.k}, g); paint(fillM(texto(a.nome, x, y + 50, 26, L"Arial Black")), cor(TINTA));
        if (!g) { const Faixa f = BARRA[a.corpo.roupa]; wchar_t s[60]; swprintf(s, 60, L"%.0f%% (%.0f a %.0f)", a.corpo.fracao(a.corpo.yBarra()) * 100, f.min * 100, f.max * 100); paint(fillM(texto(s, x, y + 82, 20, L"Arial Black")), cor(hex(0x8A5A44))); printf("%-10ls barra em %ls %s\n", a.nome, s, a.corpo.proporcional() ? "ok" : "FORA"); ok &= a.corpo.proporcional(); }
    }
    return salvarPPM(v[1]) && ok ? 0 : 1;
}
