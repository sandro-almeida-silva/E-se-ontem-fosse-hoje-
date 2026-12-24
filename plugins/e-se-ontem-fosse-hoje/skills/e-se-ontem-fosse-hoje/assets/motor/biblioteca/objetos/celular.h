// Celular visto por tras (na mao) ou de frente, com texto. Ancora: centro.
#pragma once
#include "../nucleo/texto.h"

inline void celular(Pos p, bool frente = false, const vector<wstring>& linhas = {}) { Em em(p, {0, 0}); forma(ret(-62, -118, 124, 236, 20), cor(hex(0x2F3150)), {11, hex(0, 0)}); if (frente) { paint(fillM(ret(-51, -102, 102, 204, 9)), gradV(-100, hex(0x7A5BD0), 100, hex(0xE0607A))); for (size_t i = 0; i < linhas.size(); i++) paint(fillM(texto(linhas[i], 0, -30 + i * 32., 25, L"Arial Black")), cor(hex(0xffffff))); } else { forma(ret(-46, -102, 44, 60, 12), cor(hex(0x4A4E78)), {5, hex(0, 0)}); for (double y : {-86., -58.}) paint(fillM(elip(-24, y, 10, 10)), cor(TINTA)); } }
// Celular no tripe, mostrando na tela quem esta sendo gravado. rosto: desenha a cabeca em 0,0, com o tamanho da ficha.
inline void celularAoVivo(Pos p, const function<void()>& rosto, bool pisca) { Em em(p, {0, 0}); forma(ret(-92, -170, 184, 340, 26), cor(hex(0x2F3150)), {12, hex(0, 0)}); const Path v = ret(-78, -152, 156, 304, 12); paint(fillM(v), gradV(-150, hex(0x8A4FC0), 150, hex(0xE0607A))); { Em r({p.x - 0 * p.escala, p.y + 24 * p.escala, p.escala * .40}, {0, 0}); rosto(); } paint(fillM(ret(-64, -140, 128, 38, 9)), cor(hex(0xD9342F))); paint(fillM(texto(L"AO VIVO", 0, -112, 27, L"Arial Black")), cor(hex(0xffffff))); if (pisca) paint(fillM(elip(0, 128, 13, 13)), cor(hex(0xFF4A40))); }
