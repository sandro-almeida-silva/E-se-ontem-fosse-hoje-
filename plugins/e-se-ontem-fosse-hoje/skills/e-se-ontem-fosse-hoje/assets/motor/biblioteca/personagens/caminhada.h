// Caminhada em 3D simples, vista de qualquer angulo. Serve para qualquer personagem que tenha um Corpo (proporcao.h).
// Angulo em graus: 0 = de frente, 90 = de lado (olhando para a esquerda), 180 = de costas.
#pragma once
#include "membros.h"

struct Vista3 { double sen, cs, cx, chao, esp = 1; };  // cx: eixo do corpo; chao: y do solado; esp: -1 quando o desenho sai espelhado (l > 0 passa a ser a direita da pessoa)
inline Vista3 vista3(double graus, double cx, double chao) { const double a = graus * PI / 180; return {sin(a), cos(a), cx, chao}; }
// f: para onde a pessoa anda; l: para a mao esquerda dela; alto: acima do chao
struct P3 { double f, l, alto; };
inline double perto(const Vista3& v, P3 p) { return p.f * v.cs + p.l * v.sen; }  // distancia na direcao da camera
inline P proj(const Vista3& v, P3 p) { return {v.cx - p.f * v.sen + p.l * v.cs, v.chao - p.alto + perto(v, p) * .28}; }

struct Perna { P3 quadril, joelho, pe; double ponta; };   // ponta: angulo do pe, + levanta a ponta
struct Braco3 { P3 ombro, cotovelo, mao; };
struct Passo { Perna pE, pD; Braco3 bE, bD; double sobe; };  // E e D: esquerda e direita da pessoa; sobe: o corpo sobe e desce

struct Medida { double quadril, tornozelo, passada, abre; double ombroAlto, ombroAbre, braco; };  // alturas acima do chao
// fase: 1 = um ciclo (dois passos). anda: 0 = parado, 1 = andando
inline Passo passo(const Medida& m, double fase, double anda = 1) {
    Passo r; auto fr = [](double x) { return x - floor(x); }; r.sobe = anda * 9 * cos(4 * PI * (fase - .27));
    auto perna = [&](double u, double l) {
        const double APOIO = .56; double f, h = 0, pt; const double S = m.passada * anda;
        if (u < APOIO) { double k = u / APOIO; f = S * (1 - 2 * k); pt = k < .15 ? 20 * (1 - k / .15) : k > .7 ? -30 * (k - .7) / .3 : 0; h = k > .7 ? 26 * (k - .7) / .3 : 0; }
        else { double k = (u - APOIO) / (1 - APOIO), s = k * k * (3 - 2 * k); f = -S + 2 * S * s; h = 26 * (1 - k) + 50 * sin(PI * k); pt = k < .5 ? -30 - 20 * sin(PI * k) : -50 + 70 * (k - .5) * 2; }
        P3 q{0, l * m.abre, m.quadril + r.sobe}, a{f, l * m.abre * .94, m.tornozelo + h * anda}; const double L = (m.quadril - m.tornozelo) * .5 + 5 * anda; double dx = a.f - q.f, dy = a.alto - q.alto, D = min(hypot(dx, dy), 2 * L - .01), ab = sqrt(L * L - D * D / 4) * anda; dx /= hypot(dx, dy); dy = -sqrt(max(0., 1 - dx * dx));
        return Perna{q, {q.f + dx * D / 2 - dy * ab, l * m.abre * .97, q.alto + dy * D / 2 + dx * ab}, a, pt * anda};
    };
    auto braco3 = [&](double u, double l) {  // balanca ao contrario da perna do mesmo lado
        const double s = -sin(2 * PI * (u + .25)), atraso = -sin(2 * PI * (u + .18)), A = .44 * s * anda, b = anda * (.34 + .2 * atraso) + .03, h = m.braco / 2; P3 o{12 * s * anda, l * m.ombroAbre, m.ombroAlto + r.sobe};  // o antebraco chega um pouco depois do braco
        P3 c{o.f + h * sin(A), l * (m.ombroAbre + 24), o.alto - h * cos(A)}; return Braco3{o, c, {c.f + h * sin(A + b), l * (m.ombroAbre + 30 - 9 * anda * (1 + s)), c.alto - h * cos(A + b)}};
    };
    const double u = fr(fase), w = fr(fase + .5); r.pE = perna(u, 1); r.pD = perna(w, -1); r.bE = braco3(u, 1); r.bD = braco3(w, -1); return r;
}
// Quanto a pessoa anda por ciclo, para o chao acompanhar o pe sem escorregar.
inline double avanco(const Medida& m) { return 2 * m.passada / .56; }

// O ombro decide a ordem, nunca a mao: assim o braco nao troca de lado do corpo no meio do balanco.
// De lado e em tres quartos, o braco do lado de la fica sempre atras do tronco. De frente e de costas, os dois ficam por fora dele.
inline bool bracoAtras(const Vista3& v, const Braco3& b) { return fabs(v.sen) > .4 && b.ombro.l * v.sen < 0; }
