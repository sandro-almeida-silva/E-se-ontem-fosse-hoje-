// Gestos: a cena escolhe o que cada mao faz, e daqui saem o braco, o giro do punho e a dobra de cada dedo.
// Anatomia: com o braco solto, a palma olha para a coxa, um pouco para tras, e o polegar fica na frente, do lado do corpo. Nunca para fora.
// giro do antebraco: 0 = polegar para a frente; + leva a palma para tras ou para baixo; - leva a palma para a frente ou para cima. Uma pessoa vai de -90 a +90.
#pragma once
#include "caminhada.h"

enum TipoGesto { LIVRE, SEGURAR, SACOLA, NO_CELULAR, TCHAU, APONTAR, JOINHA, OFERECER, PEGAR, APOIAR, ESPALMAR, TIPOS_GESTO };
// dobra de cada dedo em graus: na (junta da palma) e nb (junta do meio); a da ponta acompanha a do meio. Ordem: indicador, medio, anelar, minimo.
struct Dedos { double na[4], nb[4], abre, polegarAbre, polegarFecha, giro; };
constexpr Dedos DEDOS[TIPOS_GESTO] = {
    {{14, 18, 22, 26}, {26, 31, 35, 38}, 1.5, .42, .12, 16},   // LIVRE: dedos meio dobrados, sem forca
    {{42, 44, 46, 50}, {56, 58, 58, 58}, 1, .55, .9, 0},       // SEGURAR um copo
    {{70, 72, 74, 76}, {92, 94, 94, 92}, 0, .1, .95, 18},      // SACOLA: alca presa nos dedos
    {{10, 11, 14, 20}, {12, 14, 18, 26}, 2, .34, .34, -58},      // NO_CELULAR: aparelho deitado nos dedos, polegar por cima, tela virada para o rosto
    {{3, 2, 4, 6}, {5, 5, 7, 9}, 8, .85, .05, 82},             // TCHAU: mao toda aberta, palma para quem ve
    {{3, 76, 80, 82}, {5, 94, 95, 92}, 0, .1, .95, 58},        // APONTAR: so o indicador
    {{84, 86, 87, 88}, {96, 97, 97, 94}, 0, 1, 0, 0},          // JOINHA
    {{8, 10, 13, 17}, {12, 14, 17, 21}, 5, .75, .05, -74},     // OFERECER: palma para cima
    {{58, 62, 66, 70}, {80, 82, 84, 84}, 0, .22, .88, 12},     // PEGAR: cabo, rabo, alca ou borda de um objeto
    {{8, 10, 13, 17}, {16, 18, 21, 25}, 3, .45, .15, 60},      // APOIAR: mao pousada no balcao ou na cintura
    {{5, 4, 6, 8}, {8, 8, 10, 13}, 7, .8, .05, 70},            // ESPALMAR: maos abertas, de susto
};
constexpr double esticado(const Dedos& d, int i) { return 1 - (d.na[i] + d.nb[i]) / 185; }  // 1 = reto, 0 = fechado
// Trava: recusa gesto ofensivo e dobra impossivel. O gesto OK tambem e ofensivo no Brasil.
constexpr bool gestoSeguro(const Dedos& d) {
    const double i = esticado(d, 0), m = esticado(d, 1), a = esticado(d, 2), q = esticado(d, 3);
    for (int k = 0; k < 4; k++) if (d.na[k] < 0 || d.na[k] > 92 || d.nb[k] < 0 || d.nb[k] > 105) return false;
    if (d.giro < -90 || d.giro > 90 || d.abre < 0 || d.abre > 15) return false;
    if (m > i + .12 && m > a + .12) return false;                      // dedo do meio sozinho
    if (m > .55 && a < .35) return false;                              // medio esticado com o anelar fechado
    if (i > .55 && q > .55 && m < .4 && a < .4) return false;          // chifre
    if (i < .6 && a > .75 && q > .75 && d.polegarFecha > .4) return false;  // OK: polegar e indicador em circulo
    return true;
}
constexpr bool todosSeguros() { for (auto& d : DEDOS) if (!gestoSeguro(d)) return false; return true; }
static_assert(todosSeguros(), "gesto ofensivo ou impossivel na tabela DEDOS");

struct GestoMao { int tipo = LIVRE; double quanto = 1, t = 0; C cor = hex(0xD9593A); P3 alvo{1, 0, .12}; bool mira = false; P3 destino{}; double giro = 999; };  // mira: a mao vai ate o ponto destino (no corpo); giro: troca o giro do punho  // quanto: 0 = braco da caminhada, 1 = gesto completo; t: segundos, para o tchau; alvo: para onde aponta (frente, para fora, cima)
struct Maos { GestoMao direita, esquerda; };

inline P3 operator+(P3 a, P3 b) { return {a.f + b.f, a.l + b.l, a.alto + b.alto}; }
inline P3 operator*(P3 a, double k) { return {a.f * k, a.l * k, a.alto * k}; }
inline double esc3(P3 a, P3 b) { return a.f * b.f + a.l * b.l + a.alto * b.alto; }
inline P3 uni(P3 a) { return a * (1 / max(1e-9, sqrt(esc3(a, a)))); }
inline P3 vet(P3 a, P3 b) { return {a.l * b.alto - a.alto * b.l, a.alto * b.f - a.f * b.alto, a.f * b.l - a.l * b.f}; }

inline Dedos dedosDe(const GestoMao& g) { Dedos r = DEDOS[LIVRE]; const Dedos& d = DEDOS[g.tipo]; const double k = clamp(g.quanto, 0., 1.); auto m = [k](double a, double b) { return a + (b - a) * k; }; for (int i = 0; i < 4; i++) { r.na[i] = m(r.na[i], d.na[i]); r.nb[i] = m(r.nb[i], d.nb[i]); } r.abre = m(r.abre, d.abre); r.polegarAbre = m(r.polegarAbre, d.polegarAbre); r.polegarFecha = m(r.polegarFecha, d.polegarFecha); r.giro = m(r.giro, g.giro < 900 ? g.giro : d.giro); return r; }
// Braco que alcanca um ponto: dobra no cotovelo, com o cotovelo para baixo e para fora. Longe demais, estica e para.
inline Braco3 bracoAlcanca(const Braco3& b, const GestoMao& g) {
    const double lado = b.ombro.l > 0 ? 1 : -1, k = clamp(g.quanto, 0., 1.), h1 = sqrt(esc3(b.cotovelo + b.ombro * -1, b.cotovelo + b.ombro * -1)), h2 = sqrt(esc3(b.mao + b.cotovelo * -1, b.mao + b.cotovelo * -1)), pega = g.tipo == APOIAR ? 30 : 42; Braco3 r = b; P3 u = uni(b.mao + b.cotovelo * -1); const P3 fim = b.mao * (1 - k) + g.destino * k + P3{60 * sin(PI * k), 0, 0};
    for (int i = 0; i < 4; i++) { P3 d = fim + u * (-pega * k) + b.ombro * -1; double L = sqrt(esc3(d, d)); const P3 w = d * (1 / max(1., L)); L = clamp(L, 70., h1 + h2 - 1); const double a = (h1 * h1 - h2 * h2 + L * L) / (2 * L), h = sqrt(max(0., h1 * h1 - a * a)); P3 p{-.25, .62 * lado, -1}; p = uni(p + w * -esc3(p, w)); r.cotovelo = b.ombro + w * a + p * h; r.mao = b.ombro + w * L; u = uni(r.mao + r.cotovelo * -1); }
    return r;
}
// O braco do gesto. Direcoes: frente, para fora do corpo, para cima. O cotovelo so dobra para a frente.
inline Braco3 bracoGesto(const Braco3& b, const GestoMao& g) {
    if (g.mira && g.quanto > 0) return bracoAlcanca(b, g);
    if (g.tipo == LIVRE || g.quanto <= 0) return b; const double lado = b.ombro.l > 0 ? 1 : -1, h1 = sqrt(esc3(b.cotovelo + b.ombro * -1, b.cotovelo + b.ombro * -1)), h2 = sqrt(esc3(b.mao + b.cotovelo * -1, b.mao + b.cotovelo * -1)); P3 a, c;
    switch (g.tipo) {
        case SEGURAR: a = {.10, .16, -1}; c = {.90, -.06, .30}; break;
        case SACOLA: a = {b.cotovelo.f > b.ombro.f ? .05 : -.03, .17, -1}; c = {.07, .06, -1}; break;
        case NO_CELULAR: a = {.22, .16, -1}; c = {.74, -.30, .62}; break;
        case TCHAU: a = {-.02, .88, -.42}; c = {-.04, .36 + .22 * sin(2 * PI * 1.7 * g.t), 1}; break;
        case APONTAR: c = g.alvo; a = {g.alvo.f * .8, g.alvo.l * .8 + .12, -.55}; break;
        case JOINHA: a = {.12, .22, -1}; c = {.78, .10, .52}; break;
        default: a = {.24, .20, -1}; c = {.90, .20, .22};
    }
    a.l *= lado; c.l *= lado; const double k = clamp(g.quanto, 0., 1.); P3 u = uni(uni(b.cotovelo + b.ombro * -1) * (1 - k) + uni(a) * k), w0 = uni(b.mao + b.cotovelo * -1), w = uni(w0 * (1 - k) + uni(c) * k);
    if (g.tipo == TCHAU || g.tipo == NO_CELULAR) w = uni(w0 * ((1 - k) * (1 - k)) + P3{1, .3 * lado, 0} * (2 * k * (1 - k)) + uni(c) * (k * k));  // a mao sobe pela frente do corpo, sem virar de uma vez
    Braco3 r = b; r.cotovelo = b.ombro + u * h1; r.mao = r.cotovelo + w * h2; return r;
}

inline Passo passoGestos(const Medida& m, double fase, double anda, const Maos& g) { Passo s = passo(m, fase, anda); s.bE = bracoGesto(s.bE, g.esquerda); s.bD = bracoGesto(s.bD, g.direita); return s; }  // para a sombra acompanhar o gesto

// Eixos da mao: u = para onde os dedos apontam, t = lado do polegar, n = para onde a palma olha
struct EixosMao { P3 u, t, n; };
inline EixosMao eixosMao(const Braco3& b, double giro) {
    const double lado = b.ombro.l > 0 ? 1 : -1, g = giro * PI / 180; const P3 u = uni(b.mao + b.cotovelo * -1); P3 t{-u.alto + .5 * fabs(u.l), 0, u.f + .5 * fabs(u.l)}; t = uni(t + u * -esc3(t, u)); const P3 n = vet(u, t) * lado; return {u, uni(t * cos(g) + n * sin(g)), uni(n * cos(g) + t * -sin(g))};
}
// Juntas em coordenadas do corpo, a partir do punho. dedo 0 a 3 = indicador a minimo, 4 = polegar
struct Mao3 { EixosMao e; P3 d[5][4]; };
inline Mao3 mao3(const EixosMao& e, const Dedos& q) {
    Mao3 m; m.e = e; const double x[4] = {18.5, 6.4, -6, -17.5}, y[4] = {42, 45, 43, 38}, c[4] = {38, 43, 39, 30}; auto pt = [&](double a, double b, double z) { return e.u * a + e.t * b + e.n * z; };
    for (int i = 0; i < 4; i++) { const double s = (1.5 - i) * q.abre * PI / 180; P3 p = pt(y[i], x[i], 0), v = uni(e.u * cos(s) + e.t * sin(s)); m.d[i][0] = p; double a = 0; const double g[3] = {q.na[i], q.nb[i], q.nb[i] * .62}, l[3] = {.45, .31, .24}; for (int j = 0; j < 3; j++) { a += g[j] * PI / 180; p = p + (v * cos(a) + e.n * sin(a)) * (c[i] * l[j]); m.d[i][j + 1] = p; } }
    const double A = q.polegarAbre, F = q.polegarFecha; P3 p = pt(8, 13, 4); m.d[4][0] = p; const P3 v[3] = {uni(e.u * (.85 - .45 * A) + e.t * (.55 + .5 * A) + e.n * (.25 + .5 * F)), uni(e.u * (1 - .95 * A * (1 - F)) + e.t * (.12 + .95 * A - .5 * F) + e.n * (.12 + .75 * F)), uni(e.u * (1 - .9 * A * (1 - F) - .5 * F) + e.t * (.02 + .95 * A - 1.35 * F) + e.n * (.05 + .35 * F))}; const double l[3] = {20, 17, 14}; for (int j = 0; j < 3; j++) { p = p + v[j] * l[j]; m.d[4][j + 1] = p; } return m;
}
