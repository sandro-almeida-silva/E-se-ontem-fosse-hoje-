// Musica e efeitos de @TEMA@, por codigo, no tempo da voz.  uso: @TEMA@_som pasta voz.f32
// Grava pasta/musica.wav e pasta/efeitos.wav (48 kHz). A musica ja sai abaixada onde ha fala.
#include "../nucleo/som.h"
#include "@TEMA@_tempos.h"
#include <thread>
using namespace som;
const double DURA = @FIM@; const double* W = PALAVRA_INI;
static double corte(int palavra) { return floor((W[palavra] - .03) * 24) / 24; }

// ---------- musica ----------
// PROVISORIA: so um dedilhado de violao. Escreva a musica do genero e do ano da historia, com as viradas dela no arranjo. Exemplo completo: ratos_som.cpp (maxixe).
static Pista musica() {
    Pista p(DURA); Sorte s(7); const double C = 2.0; const int ac[4][4] = {{43, 59, 62, 67}, {40, 59, 64, 67}, {45, 57, 60, 64}, {38, 57, 62, 66}};
    for (int b = 0; b * C < DURA - .3; b++) for (int i = 0; i < 8; i++) poe(p, dedilha(VIOLAO, nota(ac[b % 4][i % 4]), .5, clamp(.5 * s.em(.85, 1.1), .1, 1.), s), max(0., b * C + i * C / 8 + s.em(-.006, .006)), 1, -.15);
    sala(p, 0, DURA, 9, .9, .55, .22); return p;
}

// ---------- efeitos ----------
// Cada som e de algo que aparece na tela, na hora em que acontece: preso a palavra (W[n]) ou ao movimento da cena. tam, rt, ab, q: tamanho da sala, eco, abafado, quanto.
static Pista efeitos() {
    Pista f(DURA); const vector<int> pal{@PALAVRAS@}; const int N = (int)pal.size(); vector<double> c; for (int k = 0; k < N; k++) c.push_back(k ? corte(pal[k]) : 0); c.push_back(DURA);
    vector<Pista> v(N, Pista(0)); vector<thread> th; const double A = .28;  // A: sobra do ambiente depois do corte
    auto cena = [&](int n, double tam, double rt, double ab, double q, function<void(Pista&, Sorte&, double, double)> fz) { th.emplace_back([=, &v] { Pista p(DURA); Sorte s(100 + n); fz(p, s, c[n - 1], c[n] - c[n - 1]); sala(p, c[n - 1], min(DURA, c[n] + .5), tam, rt, ab, q); v[n - 1] = move(p); }); };
    auto fundo = [](Pista& p, Onda o, double t, double g, double lado = 0) { const double d = o.size() / (double)SR; for (size_t i = 0; i < o.size(); i++) o[i] *= (float)(sobe(i / (double)SR, .10) * sobe(d - i / (double)SR, .24)); poe(p, o, t, g, lado); };
    // PROVISORIO: vozes ao fundo e um passo. Troque pelos sons de cada cena.
    cena(1, 7, .55, .5, .20, [=](Pista& p, Sorte& s, double t, double D) { fundo(p, murmurio(D + A, 5, s), t, .30, -.4); poe(p, passo(0, s, .6), t + .5, .30, -.5); });
    for (auto& x : th) x.join(); for (auto& p : v) for (size_t i = 0; i < min(p.e.size(), f.e.size()); i++) { f.e[i] += p.e[i]; f.d[i] += p.d[i]; } return f;
}
int main(int n, char** a) {
    if (n < 3) return 2; const Onda voz = leF32(a[2]); if (voz.empty()) { fprintf(stderr, "nao achei a voz\n"); return 1; } Pista m(0), e(0); { thread t([&] { m = musica(); }); e = efeitos(); t.join(); }
    double env = 0; for (size_t i = 0; i < m.e.size(); i++) { const double x = i + SR / 20 < voz.size() ? min(1., fabs((double)voz[i + SR / 20]) * 9) : 0; env += (x - env) * (x > env ? .0012 : .00006); const float g = (float)((1 - .55 * min(1., env)) * sobe(DURA - i / (double)SR, .5) * sobe(i / (double)SR + .02, .05)), h = (float)((1 - .25 * min(1., env)) * sobe(DURA - i / (double)SR, .25)); m.e[i] *= g; m.d[i] *= g; e.e[i] *= h; e.d[i] *= h; }
    return salvaWav(string(a[1]) + "/musica.wav", m) && salvaWav(string(a[1]) + "/efeitos.wav", e) ? 0 : 1;
}
