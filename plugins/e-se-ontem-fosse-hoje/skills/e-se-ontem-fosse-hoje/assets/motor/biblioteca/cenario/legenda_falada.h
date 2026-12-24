// Legenda com ate 3 palavras; a palavra falada fica amarela. y = linha de base.
#pragma once
#include "../nucleo/texto.h"

inline void legendaFalada(const vector<wstring>& pal, int ativa, double y, double pulo = 1) {  // pulo: tamanho na entrada, para o bounce
    Em em({540, y, pulo}, {0, 0}); double lg = 0, alt = 92; vector<double> ls; for (int k = 0; k < 2; k++) { ls.clear(); lg = -26; for (auto& s : pal) { double a; texto(s, 0, 0, alt, L"Arial Black", false, &a); ls.push_back(a); lg += a + 26; } if (lg <= 880) break; alt *= 880 / lg; }
    double x = -lg / 2; vector<Path> ps; Path t; for (size_t i = 0; i < pal.size(); i++) { ps.push_back(texto(pal[i], x, 0, alt, L"Arial Black", false)); junta(t, ps.back()); x += ls[i] + 26; } paint(soft(strokeM(t, 30, true), 8), cor(hex(0x1A0F1C, .6f))); paint(strokeM(t, 25, true), cor(hex(0x1F131D))); for (size_t i = 0; i < ps.size(); i++) paint(fillM(ps[i]), cor((int)i == ativa ? hex(0xFFD84A) : hex(0xFFFFFF)));
}
