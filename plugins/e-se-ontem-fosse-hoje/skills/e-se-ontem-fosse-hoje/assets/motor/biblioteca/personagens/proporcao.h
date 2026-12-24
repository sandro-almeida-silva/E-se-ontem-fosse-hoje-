// Especificacao de proporcao do corpo, igual para todos os personagens.
// Tudo e fracao da altura entre o queixo (0) e o chao (1): a cabeca pode ter qualquer tamanho.
// Quem sai da faixa nao compila: cada personagem declara seu Corpo e confere com static_assert.
#pragma once
#include "../nucleo/desenho.h"

enum Roupa { ROUPA_CAMISA, ROUPA_CAMISA_DENTRO, ROUPA_FARDA, ROUPA_CASACO, ROUPA_VESTIDO };
struct Faixa { double min, ideal, max; };
// ate onde desce a barra da roupa de cima
constexpr Faixa BARRA[] = {
    {.46, .50, .53},  // camisa, camiseta e blusa por fora da calca: termina no quadril, na altura da mao
    {.40, .43, .46},  // camisa por dentro da calca: termina na cintura
    {.52, .55, .58},  // farda e tunica: cobre o quadril
    {.54, .58, .61},  // paleto e casaco: ate o alto da coxa
    {.68, .80, .86},  // vestido e saia: abaixo do joelho, com a canela a mostra
};
constexpr double CINTURA = .43, MAO_REPOUSO = .515, GANCHO = .60;  // mao com o braco solto; gancho: onde as pernas se separam

struct Corpo {
    double queixo, chao; int roupa; double barra = 0;  // barra em pixels; 0 = o ideal da roupa
    constexpr double y(double fracao) const { return queixo + (chao - queixo) * fracao; }
    constexpr double fracao(double py) const { return (py - queixo) / (chao - queixo); }
    constexpr double yBarra() const { return barra > 0 ? barra : y(BARRA[roupa].ideal); }
    constexpr double yCintura() const { return y(CINTURA); }
    constexpr double yGancho() const { return y(GANCHO); }
    constexpr double yMao() const { return y(MAO_REPOUSO); }
    constexpr bool proporcional() const { return fracao(yBarra()) >= BARRA[roupa].min - 1e-9 && fracao(yBarra()) <= BARRA[roupa].max + 1e-9; }
};

// Calca com quadril e pernas numa peca so. pE e pD: centro de cada tornozelo (y ja com o passo).
inline void calca(double cx, double meia, double yCima, double gancho, P pE, P pD, double meiaPe, const Sh& s, const Est& e, bool pernas = true) {
    Path p = {{{cx - meia, yCima}, {cx + meia, yCima}, {cx + meia, gancho}, {cx - meia, gancho}}};
    if (pernas) { junta(p, {{{cx - meia, gancho - 20}, {cx - 6, gancho - 20}, {pE.x + meiaPe, pE.y}, {pE.x - meiaPe, pE.y}}}); junta(p, {{{cx + 6, gancho - 20}, {cx + meia, gancho - 20}, {pD.x + meiaPe, pD.y}, {pD.x - meiaPe, pD.y}}}); }
    forma(p, s, e); if (pernas) linha({{cx, gancho - 6}, {(cx + 6 + pD.x - meiaPe) / 2, (gancho + pD.y) / 2}, {pD.x - meiaPe, pD.y}}, 12, TINTA, false);
}
