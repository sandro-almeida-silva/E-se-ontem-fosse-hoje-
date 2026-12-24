// Musica e efeitos de "A Guerra da Lagosta", por codigo, no tempo da voz.  uso: som pasta voz.f32
// Grava pasta/musica.wav e pasta/efeitos.wav (48 kHz). A musica ja sai abaixada onde ha fala.
#include "nucleo/banda_e_mar.h"
#include "tempos.h"
#include <atomic>
#include <memory>
#include <thread>
using namespace som;
const double DURA = FIM; const double* W = PALAVRA_INI;
static double corte(int palavra) { return palavra ? floor((W[palavra] - .03) * 24) / 24 : 0; }

// ---------- melodias originais ----------
const vector<N1> LAGOSTA{{67, .5}, {71, .5}, {74, .5}, {77, .5}, {76, 1}, {74, .5}, {71, .5}, {72, .5}, {76, .5}, {79, .5}, {76, .5}, {74, 1.5}, {0, .5}, {77, .5}, {76, .5}, {74, .5}, {71, .5}, {72, .5}, {69, .5}, {65, .5}, {69, .5}, {72, .5}, {74, .5}, {72, .5}, {69, .5}, {67, 1.5}, {0, .5}};  // 8 compassos de 2
const int BAIAO[8][4] = {{43, 59, 62, 65}, {43, 59, 62, 67}, {48, 60, 64, 67}, {43, 59, 62, 67}, {43, 59, 62, 65}, {41, 57, 60, 65}, {41, 57, 60, 65}, {43, 59, 62, 67}};
const vector<N1> BIOLOGIA{{76, 2}, {74, 1}, {72, 2}, {67, 1}, {69, 1}, {72, 1}, {77, 1}, {76, 3}, {74, 2}, {72, 1}, {71, 2}, {67, 1}, {69, 1}, {71, 1}, {74, 1}, {72, 2}, {0, 1}};  // 8 compassos de 3
const int VALSA[8][4] = {{48, 60, 64, 67}, {48, 60, 64, 67}, {41, 60, 65, 69}, {48, 60, 64, 67}, {50, 60, 65, 69}, {43, 59, 62, 65}, {43, 59, 62, 65}, {48, 60, 64, 67}};
const vector<N1> MARCHINHA{{72, .5}, {72, .5}, {77, .5}, {77, .5}, {81, 1}, {77, 1}, {82, .5}, {81, .5}, {79, .5}, {77, .5}, {79, 1.5}, {74, .5}, {76, .5}, {76, .5}, {79, .5}, {82, .5}, {81, 1}, {79, .5}, {76, .5}, {74, .5}, {76, .5}, {79, .5}, {76, .5}, {77, 1.5}, {0, .5}};
const int CARNAVAL[8][4] = {{41, 57, 60, 65}, {41, 57, 60, 65}, {46, 58, 62, 65}, {48, 58, 60, 64}, {48, 58, 60, 64}, {41, 57, 60, 65}, {48, 58, 60, 64}, {41, 57, 60, 65}};
enum Timbre { SANFONA, FLAUTA, CLARINETE, METAL, PINICADO, ASSOBIO };

struct Banda {
    Pista cor{DURA}, sop{DURA}, per{DURA}; Sorte s{41};
    double hum(double q = .007) { return s.em(-q, q); }
    void corda(const Corda& c, double t, double m, double d, double g, double lado) { poe(cor, dedilha(c, nota(m), d, clamp(g * s.em(.86, 1.08), .1, 1.1), s), max(0., t + hum()), .8, lado); }
    // toca a melodia a partir de t0; b = segundos por tempo; so entre [t0, ate]
    void canta(const vector<N1>& v, double t0, double b, double ate, int tim, double g, double tom = 0, double lado = .1, bool repete = true) {
        double t = t0; vector<Nota> ns; do { for (auto& n : v) { const double d = n.tempos * b; if (t + .05 >= ate) break; if (n.midi > 0) { const double dd = min(d * (n.tempos > .9 ? .92 : .8), ate - t), f = g * s.em(.88, 1.06), m = n.midi + tom, q = max(0., t + hum());
            if (tim == SANFONA) poe(sop, sanfona(m, dd, f, s), q, 1, lado); else if (tim == CLARINETE) poe(sop, clarinete(m, dd, f, s), q, 1, lado); else if (tim == METAL) poe(sop, metal(m, dd, f, s), q, 1, lado); else if (tim == PINICADO) corda(VIOLAO, q, m, min(dd, .24), f, lado); else ns.push_back({t - t0, dd, m, f}); } t += d; } } while (repete && t + .05 < ate);
        if (!ns.empty()) poe(sop, tim == FLAUTA ? flauta(ns, ate - t0 + .4, s) : assobio(ns, ate - t0 + .4, s), t0, 1, lado); }
    // baiao: zabumba, triangulo, baixo e violao
    void baiao(double t0, double ate, int compassos, double g, bool cheio = true) { const double C = (ate - t0) / compassos, b = C / 2; for (int k = 0; k < compassos; k++) { const double t = t0 + k * C; const int* a = BAIAO[k % 8]; corda(BAIXO, t, a[0] - (a[0] > 45 ? 12 : 0), b * .7, .8 * g, 0); corda(BAIXO, t + .75 * b, a[0] - (a[0] > 45 ? 12 : 0), b * .2, .6 * g, 0); corda(BAIXO, t + 1.5 * b, a[2] - 12, b * .4, .6 * g, 0);
            for (double x : {.5, 1., 1.75}) for (int i = 1; i < 4; i++) corda(VIOLAO, t + x * b + i * .007, a[i], b * .3, .34 * g, -.35);
            if (!cheio) continue; poe(per, bombo(g, s), t + hum(), .8, 0); poe(per, bombo(.75 * g, s), t + .75 * b + hum(), .8, 0); poe(per, bacalhau(.4 * g, s), t + 1.5 * b + hum(), .8, .1); for (int i = 0; i < 8; i++) poe(per, triangulo((i % 4 == 2 ? .30 : .15) * g * s.em(.85, 1.1), i % 4 == 2, s), t + i * b / 4 + hum(.004), 1, .4); } }
    void valsa(double t0, double ate, int compassos, double g) { const double C = (ate - t0) / compassos, b = C / 3; for (int k = 0; k < compassos; k++) { const double t = t0 + k * C; const int* a = VALSA[k % 8]; corda(BAIXO, t, a[0] - (a[0] > 45 ? 12 : 0), b * .8, .75 * g, -.1); for (int x : {1, 2}) for (int i = 1; i < 4; i++) corda(VIOLAO, t + x * b + i * .006, a[i], b * .28, .32 * g, -.35); } }
    void marcha(double t0, double ate, int compassos, double g, double cresce = 0) { const double C = (ate - t0) / compassos, b = C / 2; for (int k = 0; k < compassos; k++) for (int i = 0; i < 8; i++) { static const double f[8] = {1, 0, .35, .35, .75, .25, .4, .4}; if (f[i] > 0) poe(per, caixa(f[i] * g * (1 + cresce * k / compassos) * s.em(.85, 1.1) * .45, s), t0 + k * C + i * b / 4 + hum(.004), 1, -.2); if (i == 0) poe(per, bombo(.8 * g, s), t0 + k * C, .8, .05); } }
    void nota1(double t, double m, double d, double g, double lado = 0, double escuro = 2) { poe(sop, metal(m, d, g, s, escuro), t, 1, lado); }
};

static Pista musica() {
    Banda B; auto& s = B.s; auto T = [](const char* c, int w) { (void)c; return corte(w); };
    // 1. abertura: caixa de marcha, metal grave, e o tema da lagosta pinicado quando ela aparece
    { const double a = T("a02", 13), b = T("a04", 28), c = T("a05", 41), d = T("a06", 53), e = T("b01", 62); B.marcha(0, a, 4, .8, .5); for (int i = 0; i < 4; i++) B.nota1(i * a / 4, i == 3 ? 44 : 43, a / 4 * .8, .55 + .08 * i, -.2); B.nota1(a - .02, 38, .5, .7);
      B.canta(LAGOSTA, a + .15, .30, a + 2.5, PINICADO, .7, 0, .15, false); B.marcha(T("a03", 20), b, 3, 1, .5); for (int i = 0; i < 3; i++) B.nota1(T("a03", 20) + i * (b - T("a03", 20)) / 3, 39 + i, .7, .7, 0);
      B.corda(BAIXO, b + .05, 31, 1.2, .7, 0); for (int i = 0; i < 3; i++) B.corda(VIOLAO, W[34] + i * .3, 55 - i, .2, .5, .2);  // a contagem da municao fica quase sem musica
      B.canta(LAGOSTA, c, .36, d - .1, FLAUTA, .5, 0, .2); B.valsa(d, e - .5, 3, .7); B.canta(BIOLOGIA, d, (e - .5 - d) / 9, e - .5, CLARINETE, .5, 0, .2, false); }
    // 2. Nordeste, 1961: baiao. Para em "a Marinha olhou" e em "Era pesca"
    { const double a = T("b01", 62), b = T("b05", 92), c = T("b06", 98), d = T("b08", 113), e = T("b09", 117), f = T("b14", 154), g = T("c01", 164); B.baiao(a, b, 12, 1); B.canta(LAGOSTA, a + (b - a) / 12, (b - a) / 24, b, SANFONA, .62);
      B.corda(VIOLAO, W[95], 55, .5, .5, 0); B.corda(VIOLAO, W[97], 53, .9, .55, .1); B.baiao(c, d, 5, .75, false); B.canta(LAGOSTA, c, (d - c) / 10, d, PINICADO, .65, 12); B.nota1(W[116], 41, .5, .6); B.nota1(W[116] + .32, 36, .9, .6);
      const double q = T("b10", 123); B.corda(BAIXO, e + .1, 31, 1.4, .6, 0); B.baiao(q, f, 12, 1); B.canta(LAGOSTA, q, (f - q) / 24, f, SANFONA, .62); B.corda(BAIXO, f + .1, 31, .8, .6, 0); B.corda(VIOLAO, W[156], 59, .3, .5, 0); B.corda(VIOLAO, W[156] + .3, 62, .3, .5, 0); B.corda(VIOLAO, W[156] + .6, 65, .7, .5, 0); B.nota1(T("b15", 158) + .02, 42, .35, .6); B.valsa(T("b15", 158) + .7, g, 2, .5); }
    // 3. a aula de biologia: valsa de salao, clarinete para o Brasil, sanfona francesa para a Franca. "Ninguem cedeu" cala tudo
    { const double a = T("c01", 164), m = T("c04", 192), n = T("c06", 210), z = T("c08", 225); B.valsa(a, m, 6, .85); B.canta(BIOLOGIA, a, (m - a) / 18, m, CLARINETE, .55, 0, .2); B.valsa(m, n, 4, .85); B.canta(BIOLOGIA, m, (n - m) / 12, n, SANFONA, .5, 0, -.1); B.valsa(n, z, 4, .7); B.canta(BIOLOGIA, n, (z - n) / 12, z, PINICADO, .65, 0, .1); B.corda(BAIXO, z + .1, 36, 1, .6, 0); }
    // 4. a corda estica: marcha que cresce, baixo que sobe meio tom por vez
    { const double a = T("d01", 227), b = T("d05", 257), c = T("d06", 263), e = T("d08", 279), z = T("d09", 286); B.marcha(a, b, 9, .55, .9); for (int i = 0; i < 9; i++) { const double C = (b - a) / 9; B.corda(BAIXO, a + i * C, 31 + i / 2, C * .4, .75, 0); B.corda(BAIXO, a + (i + .5) * C, 38 + i / 2, C * .4, .55, 0); if (i % 2) B.nota1(a + i * C, 43 + i / 2, C * .7, .42, -.2); } B.canta({{67, 1}, {68, 1}, {71, 1}, {68, 1}, {67, 2}, {0, 2}}, a, (b - a) / 18, b, CLARINETE, .38, 0, .3);
      B.nota1(W[259], 40, .8, .8); B.nota1(W[259], 46, .8, .6); B.marcha(c + .2, e, 4, .75, .5); for (int i = 0; i < 4; i++) B.nota1(c + .2 + i * (e - c - .2) / 4, 40 + i, .8, .5, -.1); B.marcha(e, z, 3, 1.1); B.canta(LAGOSTA, e, (z - e) / 9, z, CLARINETE, .5, 5); }
    // 5. Carnaval: marchinha original de 1963. A ordem corta a banda no meio
    { const double a = T("d09", 286), f = T("d11", 297), z = W[314] - .05; const double C = (f - a) / 5; auto banda = [&](double t0, double ate, double g, double b) { for (int k = 0; t0 + k * 2 * b < ate - .1; k++) { const double t = t0 + k * 2 * b; const int* h = CARNAVAL[k % 8]; B.nota1(t, h[0] - 5 + 5, b * .6, .6 * g, .1, 2.4); B.nota1(t + b, h[0] - 5, b * .6, .5 * g, .1, 2.4); for (int i = 1; i < 4; i++) { B.corda(CAVACO, t + b * .5 + i * .004, h[i] + 12, b * .22, .5 * g, -.4); B.corda(CAVACO, t + b * 1.5 + i * .004, h[i] + 12, b * .22, .5 * g, -.4); } poe(B.per, bombo(g, s), t, .8, 0); poe(B.per, bombo(.7 * g, s), t + b, .8, 0); for (int i = 0; i < 8; i++) poe(B.per, caixa((i % 4 == 2 ? .42 : .17) * g * s.em(.85, 1.1), s), t + i * b / 4 + B.hum(.004), 1, .2); if (k % 4 == 0) poe(B.per, prato(.35 * g, s), t, 1, .3); for (double x : {0., .5, 1., 1.5}) poe(B.per, pandeiro(x == 0 ? GRAVE : PLATINELA, .5 * g, s), t + x * b, .6, -.3); } };
      banda(a, f, 1, C / 2); B.canta(MARCHINHA, a, C / 2, f, METAL, .75, -12, -.15); B.canta(MARCHINHA, a, C / 2, f, CLARINETE, .42, 0, .3);
      B.corda(BAIXO, f + .1, 29, 1.2, .5, 0); const double g = T("d12", 305); banda(g, z, .6, C / 2); B.canta(MARCHINHA, g, C / 2, z, CLARINETE, .42, 0, .2); B.nota1(z, 40, .5, .5); }
    // 6. no cais: marcha torta, baixo e fagote. Quebra em "sem propulsao"
    { const double q = T("d15", 323); for (int i = 0; i < 4; i++) B.corda(VIOLAO, W[325] + i * .17, (int[]){67, 71, 74, 77}[i], .3, .6, .1); (void)q; const double a = T("e01", 326), b = T("e04", 346), c = T("e05", 354), d = W[359]; B.canta({{43, 1}, {46, .5}, {47, .5}, {50, 1}, {43, 1}, {41, 1}, {45, .5}, {46, .5}, {48, 1}, {41, 1}}, a, (b - a) / 16, b, CLARINETE, .62, 0, -.1); for (int i = 0; i < 16; i++) B.corda(BAIXO, a + i * (b - a) / 16, i % 8 < 4 ? (i % 2 ? 38 : 31) : (i % 2 ? 36 : 29), .3, .6, 0); B.marcha(b, c, 3, .8, .4); B.canta(LAGOSTA, b, (c - b) / 6, c, METAL, .62, -12, .1, false);
      B.marcha(c, d, 2, .7); double t = d; for (int i = 0; i < 5; i++) { B.nota1(t, 46 - 2 * i, .22 + .06 * i, .5 - .06 * i, 0, 1.6); t += .22 + .11 * i; } }
    // 7. alto-mar: quase nada. Um tambor de coracao, uma nota grave. "Silencio" e silencio
    { const double a = T("e07", 369), b = T("e11", 389), c = T("e13", 401), d = T("e15", 408); double t = a, p = 1.15; while (t < b - .3) { poe(B.per, bombo(.75, s), t, .7, 0); poe(B.per, bombo(.45, s), t + .26, .7, 0); t += p; p *= .955; } B.nota1(a, 31, b - a - .2, .34, 0, 3); B.nota1(T("e09", 379), 32, b - T("e09", 379) - .1, .30, .2, 3); B.nota1(T("e10", 382), 38, b - T("e10", 382) - .1, .34, -.2, 2.6);
      p = .8; for (t = c; t < d - .2; t += p, p *= .93) poe(B.per, bombo(.6, s), t, .7, 0); B.nota1(c, 31, d - c - .1, .3, 0, 3);
      const double z = T("f01", 422), q = (z - d) / 14; vector<N1> hino{{67, 1.5}, {71, .5}, {74, 2}, {76, 1}, {74, 1}, {72, 1}, {71, 1}, {69, 1.5}, {71, .5}, {72, 1}, {74, 1}, {67, 2}}; B.canta(hino, d + .1, q, z, METAL, .52, -12, -.1, false); B.canta(hino, d + .1, q, z, FLAUTA, .36, 12, .2, false); const int ac[4][3] = {{43, 59, 62}, {48, 60, 64}, {50, 57, 60}, {43, 59, 62}}; for (int k = 0; k < 4; k++) for (int i = 0; i < 3; i++) { B.corda(VIOLAO, d + .1 + k * 4 * q + i * .05, ac[k][i], 1.6, .5, -.2); if (k < 3) B.corda(VIOLAO, d + .1 + (k * 4 + 2) * q + i * .05, ac[k][i], 1.2, .4, .2); } }
    // 8. o acordo: baiao manso com sanfona; a valsa volta com a biologia e para antes do canguru
    { const double a = T("f01", 422), b = T("f03", 442), c = T("f06", 462), d = W[481]; B.baiao(a, b, 6, .6, false); B.canta(LAGOSTA, a, (b - a) / 12, b, FLAUTA, .42, 0, .15); B.baiao(b, c, 7, .95); B.canta(LAGOSTA, b, (c - b) / 14, c, SANFONA, .6); B.valsa(c, d, 5, .85); B.canta(BIOLOGIA, c, (d - c) / 15, d, CLARINETE, .52, 0, .2);
      const double e = W[486]; B.nota1(e, 41, .28, .7, 0, 1.4); B.nota1(e + .30, 46, .28, .7, 0, 1.4); B.nota1(e + .60, 53, .55, .75, 0, 1.2); poe(B.per, prato(.4, s), e + .60, 1, .2);
      const double f = T("f10", 488), g = T("f13", 512), h = T("g01", 524); const int ac[4][4] = {{43, 59, 62, 67}, {40, 59, 64, 67}, {45, 57, 60, 64}, {38, 57, 60, 66}}; const double C = (g - f) / 5; for (int k = 0; k < 5; k++) for (int i = 0; i < 6; i++) B.corda(VIOLAO, f + k * C + i * C / 6, ac[k % 4][(int[]){0, 1, 2, 3, 2, 1}[i]], .5, .42, -.15);
      const double q = (h - .55 - g) / 8; B.canta(LAGOSTA, g, q, h - .5, ASSOBIO, .42, 0, .15, false); for (int k = 0; k < 4; k++) for (int i = 0; i < 4; i++) B.corda(VIOLAO, g + k * 2 * q + i * .05, BAIAO[k][i], 1.4, .45, -.2); }
    // 9. se ontem fosse hoje: o mesmo tema com grave eletronico, palma e sanfona picotada
    { const double a = T("g01", 524), z = DURA - .9; const int n = 9; const double C = (z - a) / n, b = C / 2; for (int k = 0; k < n; k++) { const double t = a + k * C; const int m = BAIAO[k % 8][0] - 7; if (k == 7) { poe(B.per, palma(.8, s), t + b * 1.5, .8, 0); continue; } for (double x : {0., .75, 1.5}) poe(B.per, grave808(m, b * .7, x == 0 ? .95 : .7), t + x * b, .8, 0); for (double x : {.5, 1.25, 1.75}) poe(B.per, palma(x == .5 ? .55 : .35, s), t + x * b, .8, .15); for (int i = 0; i < 8; i++) poe(B.per, triangulo(i % 2 ? .13 : .2, false, s), t + i * b / 4, 1, .4); for (double x : {.25, 1., 1.6}) for (int i = 1; i < 4; i++) poe(B.sop, sanfona(BAIAO[k % 8][i] + 12, b * .16, .24, s), t + x * b, 1, -.3); }
      B.canta(LAGOSTA, a, b, z, SANFONA, .55, 0, .15); B.nota1(z, 43, .5, .7, -.1, 1.2); B.nota1(z, 55, .5, .6, .1, 1.2); B.nota1(z, 59, .5, .5, .1, 1.2); poe(B.per, bombo(1, s), z, .8, 0); poe(B.per, prato(.5, s), z, 1, .2); }
    Pista p(DURA); for (size_t i = 0; i < p.e.size(); i++) { p.e[i] = B.cor.e[i] * .8f + B.sop.e[i] * .62f + B.per.e[i] * .42f; p.d[i] = B.cor.d[i] * .8f + B.sop.d[i] * .62f + B.per.d[i] * .42f; }
    sala(p, 0, T("e07", 369), 10, .9, .5, .2); sala(p, T("e07", 369), T("f01", 422), 24, 1.8, .5, .3); sala(p, T("f01", 422), DURA, 10, .9, .5, .18); return p;
}

// ---------- efeitos ----------
struct Cena { Pista p; double a, t, D; Sorte s; Cena(double t0, double d, int k) : p(d + 3.2), a(t0 - .4), t(t0), D(d), s(500 + k) {}
    void operator()(const Onda& o, double q, double g, double lado = 0) { poe(p, o, q - a, g, lado); }
    void fundo(Onda o, double g, double lado = 0, double q = -1) { const double d = o.size() / (double)SR; for (size_t i = 0; i < o.size(); i++) o[i] *= (float)(sobe(i / (double)SR, .10) * sobe(d - i / (double)SR, .24)); (*this)(o, q < 0 ? t : q, g, lado); } };
struct Sala { double tam, rt, ab, q; }; const Sala ABERTO{30, .5, .6, .07}, SALAO{13, 1.1, .4, .24}, QUARTO{6, .5, .55, .18}, CAIS{34, 1.1, .5, .16}, AGUA{5, .9, .9, .3}, ESTUDIO{5, .3, .7, .12}, ARQUIVO{8, .5, .75, .12};
struct Plano { int palavra; Sala sala; char tr; function<void(Cena&)> fz; };  // tr: c = a cena sai com virada rapida (som de ar no fim), - = nada

static vector<Plano> planos() {
    const double A = .28; auto agua = [=](Cena& c, double g, double perto = .5) { c.fundo(mar(c.D + A, c.s, perto), g, -.25); c.fundo(mar(c.D + A, c.s, perto * .7), g * .8, .35); }; auto conversa = [=](Cena& c, int n, double g) { c.fundo(murmurio(c.D + A, n, c.s), g, .1); };
    return {
    {0, ABERTO, 'c', [=](Cena& c) { agua(c, .26, .7); c.fundo(maquina(c.D + A, c.s, 8), .20); c(buzina(.8, 40, c.s), .15, .22, -.7); c(buzina(.8, 45, c.s), W[8], .20, .7); c(onda(c.s, .8), W[11], .30, 0); }},
    {13, ABERTO, '-', [=](Cena& c) { agua(c, .22, .8); for (int i = 0; i < 3; i++) c(ferro(c.s, 1.5, .8, .5), c.t + .3 + i * .9, .16, -.2); c(patas(.6, 11, c.s), W[18], .26, .1); c(gaivota(c.s), c.t + 1.1, .10, .6); }},
    {20, ABERTO, 'c', [=](Cena& c) { agua(c, .24, .8); c.fundo(maquina(c.D + A, c.s, 10, 1.2), .30); c(onda(c.s, 1.2, 1.9), c.t + .45, .42, -.4); c(onda(c.s, 1.2, 1.9), c.t + .6, .40, .4); c(buzina(1.1, 38, c.s), W[24], .26, 0); }},
    {28, QUARTO, '-', [=](Cena& c) { for (int i = 0; i < 3; i++) { c(ferro(c.s, 1.1, .22, .9), W[34] - .9 + i * .36, .26, -.3 + .2 * i); c(madeira(c.s, .9, .6), W[34] - .9 + i * .36, .24, -.3 + .2 * i); } for (double x = .1; x < c.D; x += .25) c(tique(c.s, fmod(x, .5) > .3), c.t + x, .20, .35); c(telefoneToca(.55, c.s), W[39], .15, .35); }},
    {41, AGUA, '-', [=](Cena& c) { c.fundo(fundoMar(c.D + A, c.s), .40); c.fundo(maquina(c.D + A, c.s, 5), .22, .3); c(bolhas(c.D, 34, c.s), c.t, .20, .2); c(patas(.5, 9, c.s), c.t + .7, .10, 0); }},
    {53, SALAO, '-', [=](Cena& c) { conversa(c, 7, .20); for (int i = 0; i < 6; i++) c(talher(c.s), c.t + .1 + i * .42 + c.s.em(0, .12), .09, c.s.em(-.7, .7)); c(ferro(c.s, .55, .5, .7), W[58], .22, 0); c(pano(.3, .4, c.s), W[58], .2, 0); }},
    {62, ABERTO, '-', [=](Cena& c) { agua(c, .40, 1); c(gaivota(c.s), c.t + .4, .16, -.6); c(gaivota(c.s), c.t + 1.9, .13, .6); c(range(.6, 14, 22, c.s), c.t + 1.2, .10, .3); }},
    {69, SALAO, 'c', [=](Cena& c) { conversa(c, 3, .10); c(papel(.35, .7, c.s), c.t + .25, .28, -.2); c(pano(.3, .4, c.s), c.t + .9, .2, .2); c(carimba(c.s), W[76], .46, .1); }},
    {77, ABERTO, '-', [=](Cena& c) { agua(c, .28); c.fundo(maquina(c.D + A, c.s, 13, .7), .26); c(corneta(.3, 60, c.s), c.t + .9, .07, .5); }},
    {81, ABERTO, '-', [=](Cena& c) { agua(c, .26); c.fundo(maquina(c.D + A, c.s, 13, .6), .18); for (int i = 0; i < 5; i++) c(papel(.10, .7, c.s), W[81] + i * .2, .20, -.3); for (int i = 0; i < 4; i++) c(passo(0, c.s), W[86] + i * .30, .26, .5 - .25 * i); }},
    {92, ABERTO, '-', [=](Cena& c) { c.fundo(vento(c.D + A, c.s, 360), .22); c(range(.7, 12, 18, c.s), c.t + .3, .14, -.3); c(gota(c.s), W[97] + .35, .16, .2); }},
    {98, AGUA, 'c', [=](Cena& c) { c.fundo(fundoMar(1.2, c.s), .36); c(bolhas(1.3, 26, c.s), c.t, .22, 0); c(range(1.5, 20, 34, c.s), c.t + .2, .16, .2); c(onda(c.s, .7, 1.1), W[103], .34, 0); for (int i = 0; i < 9; i++) c(gota(c.s), W[103] + .25 + i * .07, .10, c.s.em(-.4, .4)); }},
    {105, ABERTO, '-', [=](Cena& c) { agua(c, .14); for (int k = 0; k < 6; k++) c(patas(c.D - .2, 5.5, c.s), c.t + .03 * k, .15, -.6 + .24 * k); c(madeira(c.s, 1.2, .8), W[112] + .1, .30, .5); }},
    {113, CAIS, '-', [=](Cena& c) { agua(c, .10); c(range(.4, 26, 44, c.s), c.t + .05, .18, 0); c(madeira(c.s, 1.5, 1), W[116], .42, 0); c(patas(.9, 14, c.s), W[116] + .15, .20, 0); }},
    {117, SALAO, '-', [=](Cena& c) { c(papel(.3, .6, c.s), c.t + .2, .24, -.2); c(carimba(c.s), W[122], .55, .1); c(datilo(1.2, c.s), c.t + .1, .07, -.7); }},
    {123, ABERTO, '-', [=](Cena& c) { agua(c, .28); c.fundo(maquina(c.D + A, c.s, 12, .8), .28, .4); c(onda(c.s, .6), W[127] - .1, .30, 0); c(corneta(.22, 62, c.s), W[127] + .05, .08, .1); c(corneta(.22, 62, c.s), W[127] + .32, .08, .1); }},
    {129, ABERTO, 'c', [=](Cena& c) { agua(c, .28); c.fundo(maquina(c.D + A, c.s, 9), .24); c(gaivota(c.s), c.t + .5, .12, .5); c(onda(c.s, .6), c.t + 1.1, .24, -.3); }},
    {138, ABERTO, '-', [=](Cena& c) { agua(c, .26, .7); c.fundo(maquina(c.D + A, c.s, 9), .26, -.3); c.fundo(maquina(c.D + A, c.s, 13, .6), .16, .5); c(buzina(.7, 45, c.s), W[142], .20, -.3); c(onda(c.s, .9), W[144], .32, 0); c(ferro(c.s, 2.4, .8, .6), c.t + 3.4, .18, .1); }},
    {151, ABERTO, 'c', [=](Cena& c) { agua(c, .20); c(patas(1.4, 9, c.s), c.t + .2, .24, .2); c(gota(c.s), c.t + 1.1, .16, -.2); for (int i = 0; i < 3; i++) c(passo(0, c.s, .7), c.t + .3 + i * .3, .24, -.3); }},
    {154, ABERTO, '-', [=](Cena& c) { agua(c, .16); for (int i = 0; i < 3; i++) c(madeira(c.s, .8, .8), W[154] + .15 + i * .22, .34, 0); c(passo(0, c.s, 1), W[156], .32, .4); c(passo(0, c.s, 1), W[156] + .05, .28, .4); c(gaivota(c.s), c.t + 1.7, .10, -.6); }},
    {158, SALAO, '-', [=](Cena& c) { conversa(c, 3, .08); c(pano(.4, .6, c.s), W[162] - .3, .32, 0); c(pano(.18, .5, c.s), W[162] + .2, .30, .1); c(range(.18, 30, 60, c.s), W[162] + .25, .10, 0); for (int i = 0; i < 4; i++) c(passo(0, c.s), c.t + .3 + i * .33, .24, -.5 + .3 * i); }},
    {164, SALAO, '-', [=](Cena& c) { conversa(c, 6, .24); for (int i = 0; i < 3; i++) c(papel(.2, .5, c.s), c.t + .3 + i * .9, .15, -.5 + .5 * i); c(giz(.35, c.s), W[171], .20, 0); c(giz(.22, c.s), W[171] + .5, .20, 0); }},
    {174, AGUA, '-', [=](Cena& c) { c.fundo(fundoMar(c.D + A, c.s), .40); c(bolhas(c.D, 30, c.s), c.t, .18, -.2); c(patas(1.2, 7, c.s), W[178], .20, .1); }},
    {182, AGUA, '-', [=](Cena& c) { c.fundo(fundoMar(c.D + A, c.s), .36); c(bolhas(c.D, 24, c.s), c.t, .16, .2); c(passo(2, c.s, 1.3), W[191] - .05, .40, 0); c(pano(.4, .5, c.s), W[191], .22, 0); }},
    {192, SALAO, 'c', [=](Cena& c) { conversa(c, 3, .10); for (int i = 0; i < 4; i++) { c(patas(.07, 40, c.s), W[196] + i * .42, .30, -.4 + .25 * i); c(madeira(c.s, .5, .4), W[196] + i * .42, .22, -.4 + .25 * i); } }},
    {200, AGUA, '-', [=](Cena& c) { c.fundo(fundoMar(c.D + A, c.s), .34); c(bolhas(c.D, 36, c.s), c.t, .20, 0); c(pano(.35, .5, c.s), W[207], .26, .4); c(range(.5, 24, 36, c.s), W[207] + .1, .12, .4); }},
    {210, SALAO, '-', [=](Cena& c) { conversa(c, 5, .20); c(talher(c.s), c.t + .7, .08, .5); c(papel(.25, .5, c.s), c.t + 1.3, .16, -.4); }},
    {215, SALAO, '-', [=](Cena& c) { conversa(c, 2, .08); c(patas(.45, 12, c.s), W[220], .30, -.3); c(bolhas(.4, 9, c.s), W[222], .30, 0); c(gota(c.s), W[222], .24, 0); c(madeira(c.s, .5, .6), W[224] + .12, .34, .3); c(patas(.12, 40, c.s), W[224] + .12, .28, .3); }},
    {225, SALAO, '-', [=](Cena& c) { for (double x = .1; x < c.D; x += .5) c(tique(c.s, fmod(x, 1.) > .5), c.t + x, .22, .5); c(range(.3, 14, 20, c.s), c.t + .5, .10, -.3); }},
    {227, CAIS, '-', [=](Cena& c) { agua(c, .22, .8); c(gaivota(c.s), c.t + .3, .14, .6); for (int i = 0; i < 3; i++) c(ferro(c.s, 1.6, .5, .7), W[236] + i * .42, .24, -.4 + .4 * i); for (int i = 0; i < 6; i++) c(passo(1, c.s), c.t + .3 + i * .4, .24, -.6 + .2 * i); c(range(1, 12, 18, c.s), c.t + 2.6, .12, .2); }},
    {240, SALAO, '-', [=](Cena& c) { c(datilo(1.5, c.s), c.t, .08, -.7); c(papel(.3, .6, c.s), c.t + .7, .24, 0); c(carimba(c.s), W[246], .52, .1); }},
    {248, SALAO, 'c', [=](Cena& c) { conversa(c, 6, .22); c(telefoneToca(.7, c.s), c.t + .1, .15, -.5); c(telefoneToca(.7, c.s), c.t + .9, .15, .5); c(telefoneToca(.7, c.s), c.t + 1.5, .13, 0); }},
    {255, SALAO, '-', [=](Cena& c) { c(carimba(c.s), W[256] + .25, .55, .1); c(papel(.3, .9, c.s, .8), c.t + .05, .24, 0); }},
    {257, SALAO, '-', [=](Cena& c) { conversa(c, 3, .10); c(madeira(c.s, 1.7, 1), W[259] + .1, .55, 0); for (int i = 0; i < 4; i++) c(talher(c.s), W[259] + .13 + i * .05, .14, c.s.em(-.6, .6)); c(papel(.6, .9, c.s), W[259] + .2, .30, .3); }},
    {263, SALAO, '-', [=](Cena& c) { conversa(c, 5, .14); c(papel(.2, .5, c.s), c.t + .3, .2, 0); for (int i = 0; i < 5; i++) c(camera(c.s), W[268] + i * .27 + c.s.em(0, .1), .24, c.s.em(-.8, .8)); }},
    {271, ABERTO, 'c', [=](Cena& c) { agua(c, .28, .8); c.fundo(maquina(c.D + A, c.s, 9, 1.2), .30); c(buzina(1.3, 38, c.s), W[276] - .2, .28, 0); c(onda(c.s, 1.2, 1.9), c.t + .7, .40, .2); }},
    {279, QUARTO, '-', [=](Cena& c) { conversa(c, 5, .18); c(telefoneToca(.8, c.s), c.t + .1, .14, .4); for (int i = 0; i < 10; i++) c(passo(0, c.s, .9), c.t + .1 + i * .21, .26, i % 2 ? .6 - .1 * i : -.6 + .1 * i); c(papel(.5, .8, c.s), c.t + .9, .24, -.4); c(datilo(1.6, c.s), c.t + .5, .09, -.7); }},
    {286, CAIS, '-', [=](Cena& c) { c.fundo(folia(c.D + A, c.s), .46); c(apito(.3, c.s), W[288], .12, .5); for (int i = 0; i < 12; i++) c(passo(1, c.s), c.t + i * .22, .16, c.s.em(-.8, .8)); }},
    {290, CAIS, '-', [=](Cena& c) { c.fundo(folia(c.D + A, c.s, 11), .42); for (int i = 0; i < 4; i++) c(palma(.4, c.s), c.t + .2 + i * .5, .2, c.s.em(-.7, .7)); c(papel(.6, .4, c.s), c.t + .8, .12, .3); }},
    {297, QUARTO, '-', [=](Cena& c) { c.fundo(radio(c.D + A, c.s), .20, -.4); c.fundo(grilos(c.D + A, c.s), .14, .6); c(tique(c.s), c.t + .5, .16, .2); c(tique(c.s, true), c.t + 1, .16, .2); c(papel(.3, .7, c.s), W[303], .26, 0); }},
    {305, CAIS, '-', [=](Cena& c) { c.fundo(folia(c.D + A, c.s, 10), .30); c(graos(.6, 12, c.s), W[309], .10, .1); }},
    {312, CAIS, 'c', [=](Cena& c) { c.fundo(folia(max(.4, W[314] - c.t), c.s, 9), .30); for (int i = 0; i < 3; i++) c(passo(1, c.s, 1.1), c.t + .1 + i * .22, .30, .6 - .2 * i); c(papel(.25, .9, c.s, .4), W[314] - .05, .36, 0); c.fundo(vento(1.4, c.s, 330), .14, 0, W[314] + .1); }},
    {319, ABERTO, '-', [=](Cena& c) { agua(c, .20); c(pano(.5, .7, c.s), W[321], .32, .1); c(range(.4, 18, 26, c.s), c.t + .3, .08, 0); }},
    {323, AGUA, '-', [=](Cena& c) { c.fundo(fundoMar(c.D + A, c.s), .26); c(bolhas(.8, 9, c.s), W[325], .24, 0); c(patas(.35, 12, c.s), W[325] + .25, .26, 0); }},
    {326, CAIS, '-', [=](Cena& c) { agua(c, .14); for (int i = 0; i < 9; i++) c(martelo(c.s), c.t + .15 + i * .38 + c.s.em(0, .07), .13, c.s.em(-.7, .7)); c(soldador(.7, c.s), c.t + .6, .20, .5); c(soldador(.9, c.s), c.t + 2.1, .20, .4); c(ferro(c.s, 2.6, 1, .8), W[327], .22, .2); }},
    {334, CAIS, '-', [=](Cena& c) { c(range(.6, 14, 34, c.s), c.t + .05, .26, 0); c(madeira(c.s, 1.3, .8), W[336] - .1, .34, 0); for (int i = 0; i < 7; i++) c(pano(.05, .3, c.s), W[336] + .2 + i * .09, .14, .2); }},
    {338, CAIS, '-', [=](Cena& c) { c(graos(2.6, 120, c.s), c.t + .1, .16, -.3); c(graos(2.4, 90, c.s), c.t + .3, .13, .4); for (int i = 0; i < 9; i++) c(ferro(c.s, .9 + .04 * i, .22, .6), W[342] + i * .16, .17, -.6 + .15 * i); }},
    {346, ABERTO, '-', [=](Cena& c) { agua(c, .26, .8); c.fundo(maquina(c.D + A, c.s, 9, 1.1), .30); c(buzina(.9, 43, c.s), c.t + .3, .22, -.3); c(onda(c.s, .9), W[353] - .2, .30, .3); }},
    {354, ABERTO, 'c', [=](Cena& c) { agua(c, .20); c.fundo(maquina(max(.5, W[359] - c.t), c.s, 7), .30); double q = W[359]; for (int i = 0; i < 5; i++) { c(vira(maquina(.12, c.s, 5, 1.6), 1 - .15 * i), q, .34, 0); c(sopro(.25, c.s, [](double t) { return sobe(t, .01) * exp(-t * 16); }, [](double) { return 700.; }, .6), q, .30 - .04 * i, 0); q += .22 + .09 * i; } c(ferro(c.s, 3, .7, .5), q, .18, 0); }},
    {363, ABERTO, '-', [=](Cena& c) { agua(c, .24, .4); c(gaivota(c.s), c.t + .6, .13, .4); c(range(.9, 10, 15, c.s), c.t + 1.2, .14, -.2); c(sopro(.8, c.s, [](double t) { return .5 * sin(TAU / 2 * t / .8); }, [](double t) { return 1300 - 600 * t; }, .8), W[366] + .3, .16, .2); }},
    {369, ABERTO, '-', [=](Cena& c) { agua(c, .32, .9); c.fundo(vento(c.D + A, c.s, 380), .20, .3); c(gaivota(c.s), c.t + 1.2, .08, -.6); }},
    {374, ABERTO, '-', [=](Cena& c) { agua(c, .28, .8); c.fundo(maquina(c.D + A, c.s, 9), .26); c(onda(c.s, .8), c.t + .8, .28, -.3); }},
    {379, QUARTO, '-', [=](Cena& c) { c.fundo(vento(c.D + A, c.s, 300), .18); c(bate({{1700, .008, .4}, {3200, .005, .3}}, c.s, .0001, .3), c.t + .08, .26, 0); c(arrasta(.3, c.s, 1500), c.t + .5, .12, .1); c(bate({{1500, .008, .4}}, c.s, .0001, .3), c.t + .85, .20, 0); }},
    {382, ABERTO, 'c', [=](Cena& c) { agua(c, .22); c.fundo(maquina(c.D + A, c.s, 7), .20); c(range(1.1, 34, 46, c.s), W[385], .20, -.5); c(range(1.1, 30, 42, c.s), W[385] + .35, .20, .5); c(ferro(c.s, 2.8, .7, .9), W[388], .28, -.5); c(ferro(c.s, 3.1, .7, .9), W[388] + .22, .28, .5); }},
    {389, ABERTO, '-', [=](Cena& c) { c.fundo(vento(c.D + A, c.s, 260), .10); c(gota(c.s), W[390] + .5, .22, .1); for (int i = 0; i < 4; i++) c(bate({{58, .08, .8}, {90, .05, .4}}, c.s, .003, 0), c.t + .2 + i * .52, .20, 0); }},
    {393, ARQUIVO, '-', [=](Cena& c) { c(papel(.45, .8, c.s, .3), c.t + .15, .34, -.2); c(papel(.4, .7, c.s, .3), W[396], .30, .2); c(madeira(c.s, 1.2, .5), W[396] + .35, .26, 0); c(patas(.3, 12, c.s), W[396] + .6, .20, .2); }},
    {401, ABERTO, '-', [=](Cena& c) { agua(c, .26, .8); c.fundo(maquina(c.D + A, c.s, 8), .26, -.3); c.fundo(maquina(c.D + A, c.s, 7), .22, .4); }},
    {406, ABERTO, '-', [=](Cena& c) { agua(c, .32, 1); c.fundo(maquina(c.D + A, c.s, 8, 1.2), .30); c(onda(c.s, .8), c.t + .2, .30, -.5); c(range(.6, 9, 13, c.s), c.t + .4, .14, .3); }},
    {408, ABERTO, '-', [=](Cena& c) { agua(c, .14); c(apitoContramestre(1.5, c.s), c.t + .1, .14, -.3); for (int i = 0; i < 9; i++) c(passo(0, c.s, 1), W[411] + c.s.em(-.02, .03), .13, -.6 + .15 * i); c(pano(.16, .5, c.s), W[411] - .1, .24, 0); }},
    {413, ABERTO, '-', [=](Cena& c) { agua(c, .14); for (int i = 0; i < 9; i++) c(passo(0, c.s, 1), c.t + .35 + c.s.em(-.02, .03), .13, .6 - .15 * i); c(pano(.16, .5, c.s), c.t + .25, .24, 0); }},
    {416, ABERTO, '-', [=](Cena& c) { agua(c, .26, .6); c(gaivota(c.s), c.t + .8, .12, .5); c(ferro(c.s, 1.5, .9, .5), c.t + 1.6, .14, 0); c(patas(.3, 10, c.s), W[420] + .2, .18, 0); c(gota(c.s), W[418], .12, -.2); }},
    {422, ABERTO, '-', [=](Cena& c) { agua(c, .28, .7); c(range(.8, 11, 17, c.s), c.t + .4, .16, -.2); c(range(.7, 12, 16, c.s), c.t + 1.9, .14, -.2); c(buzina(1, 40, c.s), W[428], .12, .5); c(pano(.5, .5, c.s), c.t + 1.3, .18, -.3); }},
    {433, SALAO, '-', [=](Cena& c) { conversa(c, 5, .16); c(papel(.3, .6, c.s), c.t + .4, .22, 0); c(pano(.2, .5, c.s), W[439] - .35, .24, 0); c(bate({{190, .02, .5}, {420, .012, .3}}, c.s, .001, .3), W[439] - .15, .34, 0); for (int i = 0; i < 5; i++) c(palma(.3, c.s), W[439] + .3 + i * .16, .16, i % 2 ? .6 : -.6); }},
    {442, ABERTO, 'c', [=](Cena& c) { agua(c, .26); c(gaivota(c.s), c.t + .3, .14, .5); c(patas(.8, 10, c.s), c.t + .5, .20, -.3); c(range(.4, 20, 30, c.s), c.t + 1.1, .10, -.6); }},
    {446, QUARTO, '-', [=](Cena& c) { c(madeira(c.s, .9, .5), c.t + .5, .24, -.4); c.fundo(vira(graos(c.D - .5, 260, c.s), .7), .09, -.4, c.t + .5); c(ferro(c.s, .5, .4, .5), W[451], .24, .4); c(patas(.3, 12, c.s), W[451] + .1, .20, .4); c(range(.5, 30, 42, c.s), W[451] + .15, .08, .3); }},
    {454, QUARTO, '-', [=](Cena& c) { for (int i = 0; i < 9; i++) c(moedaCai(c.s, 2, .8), W[454] + .25 + i * .22, .13, i % 2 ? .5 : -.5); c(arrasta(.4, c.s, 1900), W[457], .10, 0); }},
    {462, SALAO, 'c', [=](Cena& c) { for (int i = 0; i < 3; i++) c(bate({{720, .014, .6}, {1580, .008, .4}, {310, .02, .3}}, c.s, .0002, .4), W[463] + i * .26, .30, 0); }},
    {467, SALAO, '-', [=](Cena& c) { conversa(c, 4, .12); c(passo(0, c.s), c.t + .3, .24, 0); c(pano(.25, .4, c.s), W[472], .22, 0); }},
    {476, SALAO, '-', [=](Cena& c) { conversa(c, 2, .06); c(patas(.12, 40, c.s), W[481] - .35, .28, 0); c(pano(.5, .5, c.s), W[481] - .3, .24, 0); c(madeira(c.s, .6, .6), W[481] + .32, .30, 0); }},
    {483, SALAO, '-', [=](Cena& c) { for (int i = 0; i < 3; i++) c(salto(c.s, 1), c.t + .15 + i * .42, .40, -.3 + .15 * i); for (int i = 0; i < 6; i++) c(pano(.15, .7, c.s), W[486] + i * .15, .28, i % 2 ? .4 : -.4); c.fundo(folia(1.2, c.s, 6), .18, 0, W[486] + .2); }},
    {488, ARQUIVO, '-', [=](Cena& c) { for (int i = 0; i < 9; i++) c(papel(c.s.em(.15, .35), .8, c.s), c.t + .1 + i * .31, .26, c.s.em(-.6, .6)); c(madeira(c.s, 1.1, .5), c.t + 1.4, .22, .4); }},
    {496, ARQUIVO, '-', [=](Cena& c) { for (int i = 0; i < 7; i++) c(papel(.14, .9, c.s, .9), c.t + .2 + i * .36, .28, i % 2 ? .3 : -.3); for (int i = 0; i < 5; i++) c(passo(1, c.s, .8), c.t + .35 + i * .5, .24, i % 2 ? .5 : -.5); }},
    {505, ARQUIVO, '-', [=](Cena& c) { c(madeira(c.s, 1.2, .7), c.t + .35, .32, -.3); c(salto(c.s, .7), c.t + .1, .30, .3); c(pano(.25, .4, c.s), c.t + .7, .16, 0); }},
    {512, ABERTO, '-', [=](Cena& c) { agua(c, .28, .6); c(pano(.6, .5, c.s), c.t + .5, .14, .1); c(gaivota(c.s), c.t + 1.4, .11, -.5); c(onda(c.s, .7, 1.1), W[523] - .2, .34, .4); for (int i = 0; i < 6; i++) c(gota(c.s), W[523] + .2 + i * .12, .12, .4); }},
    {524, ESTUDIO, '-', [=](Cena& c) { c(bate({{240, .02, .6}, {900, .008, .3}}, c.s, .0008, .3), c.t + .1, .26, 0); for (int i = 0; i < 9; i++) c(pop(c.s, 520 + 45 * i), W[529] + i * .17, .16, .5); c(bolhas(1, 10, c.s), W[532], .14, 0); }},
    {534, ESTUDIO, '-', [=](Cena& c) { c(pop(c.s, 440), W[538], .30, .3); c(bate({{1568, .25, .3}, {2349, .22, .25}, {4700, .1, .1}}, c.s, .00006, .05), W[538] + .05, .20, .3); c(patas(.3, 12, c.s), c.t + .3, .18, 0); }},
    {539, ESTUDIO, 'c', [=](Cena& c) { for (int i = 0; i < 4; i++) c(camera(c.s), c.t + .3 + i * .42, .22, c.s.em(-.7, .7)); c(madeira(c.s, .7, .5), W[541] + .1, .28, -.4); c(talher(c.s), W[543], .18, .3); c(ferro(c.s, .5, .3, .4), W[543] + .02, .16, .3); }},
    {544, ESTUDIO, '-', [=](Cena& c) { for (int i = 0; i < 4; i++) c(salto(c.s, .9), W[546] + i * .40, .40, .7 - .2 * i); c(pano(.3, .5, c.s), W[551], .24, .2); }},
    {553, ESTUDIO, '-', [=](Cena& c) { c.fundo(folia(c.D - .1, c.s, 12), .34); for (int i = 0; i < 16; i++) c(palma(.4, c.s), W[554] + i * .085, .16, c.s.em(-.8, .8)); c(ferro(c.s, .8, .7, .8), W[554] + .05, .24, 0); c(papel(.7, .5, c.s), W[554] + .1, .16, 0); }},
    };
}
static Pista efeitos() {
    const vector<Plano> pl = planos(); const int N = (int)pl.size(); vector<double> c; for (auto& x : pl) c.push_back(corte(x.palavra)); c.push_back(DURA); fprintf(stderr, "%d planos com som\n", N);
    vector<unique_ptr<Cena>> v(N); vector<thread> th; atomic<int> k{0}; for (int q = 0; q < 4; q++) th.emplace_back([&] { for (int i; (i = k++) < N;) { v[i] = make_unique<Cena>(c[i], c[i + 1] - c[i], i); Cena& x = *v[i]; pl[i].fz(x); if (pl[i].tr == 'c') x(pano(.30, .55, x.s), c[i + 1] - .15, .36, i % 2 ? .3 : -.3); const Sala& s = pl[i].sala; sala(x.p, 0, x.D + .9, s.tam, s.rt, s.ab, s.q); } });
    for (auto& x : th) x.join(); Pista f(DURA); for (auto& x : v) { const long d = lround(x->a * SR); const Sala& r = pl[&x - &v[0]].sala; const float g = r.tam == ABERTO.tam ? .8f : r.tam == CAIS.tam || r.tam == AGUA.tam && r.rt == AGUA.rt ? 1.f : 1.7f;  /* dentro de casa o mar some: sobe o detalhe */ for (size_t i = 0; i < x->p.e.size(); i++) { const long j = d + (long)i; if (j < 0 || j >= (long)f.e.size()) continue; f.e[j] += x->p.e[i] * g; f.d[j] += x->p.d[i] * g; } } return f;
}
int main(int n, char** a) {
    if (n < 3) return 2; const Onda voz = leF32(a[2]); if (voz.empty()) { fprintf(stderr, "nao achei a voz\n"); return 1; } Pista m(0), e(0); { thread t([&] { m = musica(); }); e = efeitos(); t.join(); }
    double env = 0; for (size_t i = 0; i < m.e.size(); i++) { const double x = i + SR / 20 < voz.size() ? min(1., fabs((double)voz[i + SR / 20]) * 9) : 0; env += (x - env) * (x > env ? .0012 : .00006); const float g = (float)((1 - .55 * min(1., env)) * sobe(DURA - i / (double)SR, .5) * sobe(i / (double)SR + .02, .05)), h = (float)((1 - .25 * min(1., env)) * sobe(DURA - i / (double)SR, .25)); m.e[i] *= g; m.d[i] *= g; e.e[i] *= h; e.d[i] *= h; }
    return salvaWav(string(a[1]) + "/musica.wav", m) && salvaWav(string(a[1]) + "/efeitos.wav", e) ? 0 : 1;
}
