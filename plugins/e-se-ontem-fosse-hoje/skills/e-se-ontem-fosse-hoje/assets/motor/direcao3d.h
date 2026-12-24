// Direcao: camera por pontos, gestos prontos e a lista de cenas. Incluido por todas as historias, depois de tempos.h.
#pragma once
namespace m3 {
const int FPS = 24; inline double INI = 0;
inline double w(int i) { return PALAVRA_INI[i] - INI; }  // palavra i, no tempo da cena

// ---------- camera ----------
struct K { double t; V p, a; double fov = 42, roll = 0; };
inline Cam3 rota0(double t, const vector<K>& k) {  // curva lisa, sem parar no meio; nas pontas ainda anda
    const int n = (int)k.size(); int i = 0; while (i + 2 < n && t >= k[i + 1].t) i++; const double d = k[i + 1].t - k[i].t, u = clamp((t - k[i].t) / d, 0., 1.), h1 = u * u * (3 - 2 * u), h2 = u * u * u - 2 * u * u + u, h3 = u * u * u - u * u;
    auto um = [&](auto f) { auto m = [&](int j) { return (f(j + 1) - f(j)) / (k[j + 1].t - k[j].t); }; auto tg = [&](int j) { if (j == 0) return .45 * m(0); if (j == n - 1) return .22 * m(n - 2); const double a = m(j - 1), b = m(j); return a * b <= 0 ? 0. : 2 * a * b / (a + b); }; return f(i) * (1 - h1) + f(i + 1) * h1 + tg(i) * (h2 * d) + tg(i + 1) * (h3 * d); };  // nunca passa do ponto: a camera nao entra em parede nem mesa
    auto h = [&](auto f) { return v3(um([&](int j) { return (double)f(j).x; }), um([&](int j) { return (double)f(j).y; }), um([&](int j) { return (double)f(j).z; })); };
    Cam3 c; c.pos = h([&](int j) { return k[j].p; }); c.alvo = h([&](int j) { return k[j].a; }); c.fov = um([&](int j) { return (double)k[j].fov; }); c.roll = um([&](int j) { return k[j].roll; }); return c;
}
inline Cam3 rota(double t, const vector<K>& k) { Cam3 c = rota0(t, k); const Cam3 d = rota0(t + .4 / FPS, k); c.vp = d.pos - c.pos; c.va = d.alvo - c.alvo; c.vf = d.fov - c.fov; return c; }  // obturador de cinema, perto de 150 graus
inline void treme(Cam3& c, double t, double forca) { const V d = v3(sin(t * 71) + .5 * sin(t * 113), sin(t * 83 + 1) + .5 * sin(t * 127), 0) * (forca * len(c.alvo - c.pos)); c.alvo += d; }
inline double baque(double t) { return t < 0 ? 0 : exp(-7 * t); }

// ---------- ajudas de atuacao ----------
const double R3 = 1.22;
inline Braco indo(const Tipo3& k, const Ator& a, V alvo, V dedos, V palma, int g, bool abre = false) { return {noCorpo(k, a, alvo), vetCorpo(a, dedos), vetCorpo(a, palma), g, abre}; }  // tudo no mundo
// segura um cabo fino que passa por P (no corpo): dedos fecham em volta dele; o cabo corre no eixo u x n
inline Braco pega(V P, V u, V n, int g = PEGA3) { u = uni(u); n = uni(n - u * dot(n, u)); return {P - u * .037 - n * .030, u, n, g}; }
inline Braco mistura3(const Braco& a, const Braco& b, double k) { Braco r = k > .5 ? b : a; auto u = [](V x, V y, double q) { return len(x) < .01 ? y : len(y) < .01 ? x : mix(uni(x), uni(y), q); }; r.alvo = mix(a.alvo, b.alvo, k); r.u = u(a.u, b.u, k); r.n = u(a.n, b.n, k); return r; }
inline Braco reza(int l, double t) { return {v3(-l * .020, 1.19 + .006 * sin(t * 3), .270), v3(l * .04, 1, .16), v3(l, 0, 0), REZA3}; }
inline Braco cintura(int l) { return {v3(-l * .205, .985, .08), v3(l * .75, -.25, .62), v3(l * .55, -.1, -.6), CONCHA}; }
inline Braco cruzaPeito(int l) { return {v3(l * .07, 1.17, .195), v3(l * .95, .25, .18), v3(-.05 * l, .05, -1), SOLTA}; }
inline Braco alto(int l, double t, double f = 0) { return {v3(-l * (.34 + .03 * sin(t * 13 + f)), 1.60 + .03 * sin(t * 17 + f + l), .14), v3(-l * .25, 1, .05), v3(0, .05, 1), ABERTA, true}; }
inline Braco abre3(int l, double k = 1) { return {v3(-l * (.30 + .20 * k), 1.12 + .10 * k, .28), v3(-l * (.5 + .4 * k), .35, .55), v3(0, .85, .5), ABERTA, true}; }
inline Rosto troca3(const wchar_t* a, const wchar_t* b, double t, double q) { return cara(a, b, t, q); }

enum Passa { CORTE, CHICOTE, FUSAO, ESCURO, VULTO, CLARAO, FOCO };  // como a cena SAI para a proxima
struct Cena { int palavra; Cam3 (*f)(double, double); Passa sai = CORTE; double dx = 1, dy = 0; double ini = 0, fim = 0; };
}  // namespace m3
