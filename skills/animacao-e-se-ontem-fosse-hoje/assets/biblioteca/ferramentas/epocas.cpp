// Gente de cada epoca.  uso: epocas saida.ppm parte total | epocas medir
#define TELA_L 2880
#define TELA_A 3700
#define TELA_TOPO 0
#include "../nucleo/texto.h"
#include "../personagens/epoca.h"
int main(int n, char** a) {
    const int papeis[8] = {TRABALHADOR, COMERCIANTE, SENHOR, FARDADO, TRABALHADORA, SENHORA, MENINO, MENINA};
    if (n > 1 && string(a[1]) == "medir") { int ruim = 0, tot = 0; for (int ano = 1860; ano <= 2030; ano++) for (int p : papeis) for (int s = 0; s < 40; s++) { const Escolhas e = escolhe(ano, p, s); tot++; const bool ok = e.roupa >= 0 && e.cabelo >= 0 && cabeNoAno(ITENS_ROUPA, e.roupa, ano, p) && cabeNoAno(ITENS_CABELO, e.cabelo, ano, p) && (e.chapeu == SEM_CHAPEU || cabeNoAno(ITENS_CHAPEU, e.chapeu, ano, p)); if (!ok) { if (ruim++ < 5) printf("%d papel %d semente %d: roupa %d cabelo %d chapeu %d\n", ano, p, s, e.roupa, e.cabelo, e.chapeu); } } printf("%d pessoas sorteadas de 1860 a 2030, %d fora da epoca\n", tot, ruim); return ruim > 0; }
    if (n < 2) return 2; auto rot = [](const wstring& s, double x, double y, double h, C k, bool m) { paint(fillM(texto(s, x, y, h, L"Arial Black", m)), cor(k)); };
    paint(fillM(ret(0, 0, 2880, 3700)), cor(hex(0xEFD9B8))); paint(fillM(ret(0, 0, 2880, 120)), cor(TINTA)); rot(L"GENTE DE CADA \u00C9POCA", 50, 86, 68, hex(0xFFD84A), false); const wchar_t* nm[8] = {L"TRABALHADOR", L"COMERCIANTE", L"SENHOR", L"FARDADO", L"TRABALHADORA", L"SENHORA", L"MENINO", L"MENINA"}; const int anos[5] = {1875, 1904, 1938, 1975, 2026}; const int ex[8] = {0, 1, 7, 6, 1, 10, 1, 1}; const double an[8] = {0, 325, 30, 0, 330, 25, 340, 20};
    for (int j = 0; j < 5; j++) { const double y = 830 + j * 700; if (j % 2 == 0) paint(fillM(ret(0, y - 690, 2880, 700)), cor(hex(0xE6CCA4))); rot(to_wstring(anos[j]), 24, y - 600, 74, hex(0x9A3A34), false); for (int i = 0; i < 8; i++) { const double x = 230 + i * 345; sombraChao(x, y - 34, 80, 10, .35f); Atitude at; if (i % 3 == 1) at.d.tipo = APOIAR, at.miraD = true, at.alvoD = {x - 48, y - 230}; figura({x, y - 36, .385}, an[i], Pose{expressoes()[1].e}, gente(anos[j], papeis[i], j * 11 + i), at); if (!j) rot(nm[i], x, y + 0, 30, TINTA, true); } (void)ex; }
    return salvarPPM(a[1]) ? 0 : 1;
}
