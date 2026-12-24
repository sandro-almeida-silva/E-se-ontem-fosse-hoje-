// Camera continua: os movimentos se somam, um comeca antes de o outro acabar, e a imagem nunca para.
// Baseado no guia https://paullabs.github.io/historias-em-codigo/movimento.md
#pragma once
#include "desenho.h"

// ---------- curvas de tempo (0 a 1), iguais ao cubic-bezier ----------
inline double bezier(double x, double x1, double y1, double x2, double y2) {
    if (x <= 0) return 0; if (x >= 1) return 1;
    double a = 0, b = 1; for (int i = 0; i < 40; i++) { double u = (a + b) / 2, q = 1 - u; (3 * x1 * u * q * q + 3 * x2 * u * u * q + u * u * u < x ? a : b) = u; }
    double u = (a + b) / 2, q = 1 - u; return 3 * y1 * u * q * q + 3 * y2 * u * u * q + u * u * u;
}
inline double pico(double x) { return bezier(x, .825, 0, .15, 1); }        // troca de enquadramento
inline double picoSuave(double x) { return bezier(x, .695, 0, .29, 1); }   // empurrao, movimentos emendados
inline double freioLongo(double x) { return bezier(x, .35, 0, 0, 1); }     // entrada de objeto ou palavra
inline double arranque(double x) { return bezier(x, 1, 0, .75, 1); }       // saida de cena
inline double geo(double x) { return bezier(x, .37, 0, .33, .98); }        // deriva longa, fundo

// ---------- trilha: valor(t) = comeca + deriva * t + soma dos movimentos ----------
struct Movimento { double chega, dura, quanto; double (*curva)(double) = picoSuave; };  // chega: segundo em que o movimento termina, na palavra importante
struct Trilha {
    double comeca = 0, deriva = 0; vector<Movimento> m;
    double operator()(double t) const { double v = comeca + deriva * t; for (auto& k : m) v += k.quanto * k.curva((t - k.chega + k.dura) / k.dura); return v; }
};
struct Quadro { double x = 540, y = 960, zoom = 1; };  // ponto da cena no centro da tela
// O zoom muda por multiplicacao, entao a trilha guarda o logaritmo dele: log(1.5) = 50% mais perto.
struct TrilhaCamera {
    Trilha x{540}, y{960}, logZoom{0};
    Quadro em(double t) const { return {x(t), y(t), exp(logZoom(t))}; }
    // velocidade percebida na tela, em larguras de tela por segundo
    double velocidade(double t) const { const double d = 1 / 240.; Quadro a = em(t - d), b = em(t + d); return hypot(hypot(b.x - a.x, b.y - a.y) * em(t).zoom / 1080, log(b.zoom / a.zoom) * .5) / (2 * d); }
    // menor velocidade entre dois picos, dividida pelo menor dos dois picos. Continua: de .10 a .85. Devolve o pior caso (1 = menos de dois picos).
    double continuidade(double t0, double t1) const {
        vector<double> v; for (double t = t0; t <= t1; t += 1 / 60.) v.push_back(velocidade(t));
        vector<size_t> pk; const double mx = *max_element(v.begin(), v.end()); double pior = 1;
        for (size_t i = 1; i + 1 < v.size(); i++) if (v[i] > v[i - 1] && v[i] >= v[i + 1] && v[i] > .12 * mx) pk.push_back(i);
        for (size_t i = 0; i + 1 < pk.size(); i++) pior = min(pior, *min_element(v.begin() + pk[i], v.begin() + pk[i + 1]) / min(v[pk[i]], v[pk[i + 1]]));
        return pior;
    }
    // a imagem mostra algo fora da cena de 1080 x 1920?
    bool cabe(double t0, double t1) const { for (double t = t0; t <= t1; t += 1 / 60.) { Quadro q = em(t); if (q.zoom < 1 || fabs(q.x - 540) > 540 - 540 / q.zoom + .5 || fabs(q.y - 960) > 960 - 960 / q.zoom + .5) return false; } return true; }
};

// ---------- aplica a camera a tudo o que for desenhado enquanto ela existir ----------
// prof: 1 = plano dos personagens; menor = mais longe, anda menos; 0 = preso na tela (legenda).
struct Camera {
    Transf b0 = base, t0 = tf;
    Camera(Quadro q, double prof = 1) {
        const double k = pow(q.zoom, prof) * TELA_MENOR / 1080., x = 540 + (q.x - 540) * prof, y = 960 + (q.y - 960) * prof;
        base = tf = {TELA_L / 2. - x * k, TOPO + TELA_A / 2. - (y + TOPO) * k, k};
    }
    ~Camera() { base = b0; tf = t0; } Camera(const Camera&) = delete;
};
