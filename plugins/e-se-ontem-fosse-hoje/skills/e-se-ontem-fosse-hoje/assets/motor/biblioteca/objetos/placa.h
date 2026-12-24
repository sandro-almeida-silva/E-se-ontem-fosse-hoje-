// Placa de madeira com texto. Ancora: centro. gira: 1 = de frente, 0 = de perfil (para virar a placa).
#pragma once
#include "../nucleo/texto.h"

inline const wchar_t* FONTE_PLACA = L"Arial Black";  // a cena troca pela letra da epoca
inline void placa(Pos p, const vector<wstring>& linhas, double alt = 64, double gira = 1, C fundo = hex(0xF3E2BE), bool corrente = true) {
    Em em(p, {0, 0}); double lg = 0; for (auto& l : linhas) { double a; texto(l, 0, 0, alt, FONTE_PLACA, true, &a); lg = max(lg, a); } const double w = lg / 2 + 44, h = linhas.size() * alt * .62 + 34;
    if (corrente) for (double l : {-.7, .7}) { linha({{l * w, -h - 400}, {l * w, -h}}, 12, TINTA, false); linha({{l * w, -h - 400}, {l * w, -h}}, 4, hex(0xB0A0A0), false); }
    Achata ac({0, 0}, max(.04, fabs(gira)), 1); Est e; e.tr = 16; e.sx = -12; e.sy = -10; e.desf = 6; forma(ret(-w, -h, 2 * w, 2 * h, 14), cor(hex(0x8A5230)), e); paint(fillM(ret(-w + 14, -h + 14, 2 * w - 28, 2 * h - 28, 8)), cor(fundo));
    for (size_t i = 0; i < linhas.size(); i++) paint(fillM(texto(linhas[i], 0, (i - (linhas.size() - 1) / 2.) * alt * 1.18 + alt * .36, alt, FONTE_PLACA)), cor(TINTA));
}
