// Motor 3D do canal: malhas em metros, sol com sombra projetada, luzes, traco de tinta, foco, borrao e brilho. So C++, sem placa de video.
// Mundo: x para a direita, y para cima, z para quem ve. Uma pessoa de frente olha para +z; a mao direita dela fica em -x.
#pragma once
#include "base.h"
#include <array>
#include <cfloat>
#include <map>
#include <memory>
namespace m3 {  // nomes separados dos da biblioteca 2D

// ---------- vetores ----------
struct V { float x = 0, y = 0, z = 0; };
inline V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V operator-(V a) { return {-a.x, -a.y, -a.z}; }
inline V operator*(V a, double k) { const float q = (float)k; return {a.x * q, a.y * q, a.z * q}; }
inline V operator*(double k, V a) { return a * k; }
inline V& operator+=(V& a, V b) { return a = a + b; }
inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V cruz(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V a) { return sqrtf(dot(a, a)); }
inline V uni(V a) { const float l = len(a); return l > 1e-9f ? a * (1 / l) : V{0, 1, 0}; }
inline V mix(V a, V b, double k) { return a + (b - a) * k; }
inline V v3(double x, double y, double z) { return {(float)x, (float)y, (float)z}; }
inline V giraEm(V v, V eixo, double a) { eixo = uni(eixo); return v * cos(a) + cruz(eixo, v) * sin(a) + eixo * (dot(eixo, v) * (1 - cos(a))); }

struct M { V x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1}, o; };  // colunas + origem
inline V dir(const M& m, V v) { return m.x * v.x + m.y * v.y + m.z * v.z; }
inline V pt(const M& m, V v) { return dir(m, v) + m.o; }
inline V nor(const M& m, V n) { return uni(cruz(m.y, m.z) * n.x + cruz(m.z, m.x) * n.y + cruz(m.x, m.y) * n.z); }
inline M operator*(const M& a, const M& b) { return {dir(a, b.x), dir(a, b.y), dir(a, b.z), pt(a, b.o)}; }
inline M T(V o) { M m; m.o = o; return m; }
inline M T(double x, double y, double z) { return T(v3(x, y, z)); }
inline M Esc(double x, double y, double z) { M m; m.x.x = (float)x; m.y.y = (float)y; m.z.z = (float)z; return m; }
inline M Esc(double k) { return Esc(k, k, k); }
inline M Rx(double a) { const float c = (float)cos(a), s = (float)sin(a); return {{1, 0, 0}, {0, c, s}, {0, -s, c}, {}}; }
inline M Ry(double a) { const float c = (float)cos(a), s = (float)sin(a); return {{c, 0, -s}, {0, 1, 0}, {s, 0, c}, {}}; }
inline M Rz(double a) { const float c = (float)cos(a), s = (float)sin(a); return {{c, s, 0}, {-s, c, 0}, {0, 0, 1}, {}}; }
const double GR = PI / 180;

// ---------- malhas ----------
struct Malha { vector<V> p, n; vector<array<float, 2>> uv; vector<int> t; void vert(V a, V b, double u = 0, double v = 0) { p.push_back(a); n.push_back(b); uv.push_back({(float)u, (float)v}); } void quad(int a, int b, int c, int d) { for (int i : {a, b, c, a, c, d}) t.push_back(i); } };
typedef shared_ptr<Malha> Mp;
inline Mp nova() { return make_shared<Malha>(); }
// grade de pontos ligada; as normais saem da propria superficie
inline Mp grade(int nu, int nv, const function<V(double, double)>& f, bool fechaU = false) {
    Mp m = nova(); for (int j = 0; j <= nv; j++) for (int i = 0; i <= nu; i++) m->vert(f(i / (double)nu, j / (double)nv), {}, i / (double)nu, j / (double)nv);
    const int L = nu + 1; for (int j = 0; j < nv; j++) for (int i = 0; i < nu; i++) { const int a = j * L + i; m->quad(a, a + 1, a + L + 1, a + L); }
    for (size_t i = 0; i < m->t.size(); i += 3) { const V a = m->p[m->t[i]], b = m->p[m->t[i + 1]], c = m->p[m->t[i + 2]], n = cruz(b - a, c - a); for (int k = 0; k < 3; k++) m->n[m->t[i + k]] += n; }
    if (fechaU) for (int j = 0; j <= nv; j++) { const V s = m->n[j * L] + m->n[j * L + nu]; m->n[j * L] = m->n[j * L + nu] = s; }
    for (int j : {0, nv}) { V s; double d = 0; for (int i = 0; i <= nu; i++) { s += m->n[j * L + i]; d = max(d, (double)len(m->p[j * L + i] - m->p[j * L])); } if (d < 1e-5) for (int i = 0; i <= nu; i++) m->n[j * L + i] = s; }  // polo
    for (auto& n : m->n) n = uni(n); return m;
}
inline const Mp& esfera() { static const Mp m = [] { Mp g = grade(40, 26, [](double u, double v) { const double a = -2 * PI * u, b = PI * v; return v3(sin(b) * cos(a), cos(b), sin(b) * sin(a)); }, true); g->n = g->p; for (size_t i = 0; i < g->t.size(); i += 3) swap(g->t[i + 1], g->t[i + 2]); return g; }(); return m; }
// caixa de cantos arredondados, centro em 0
inline Mp caixa(double w, double h, double d, double r = .01) {
    r = min({r, w / 2, h / 2, d / 2}); Mp m = nova(); const V q = v3(w / 2 - r, h / 2 - r, d / 2 - r); const double k[6] = {-1, -.41, -.0001, .0001, .41, 1};
    for (int f = 0; f < 6; f++) { const int b0 = (int)m->p.size(); for (int j = 0; j < 6; j++) for (int i = 0; i < 6; i++) { const double a = k[i], b = k[j]; const V c = f == 0 ? v3(a, b, 1) : f == 1 ? v3(-a, b, -1) : f == 2 ? v3(1, b, -a) : f == 3 ? v3(-1, b, a) : f == 4 ? v3(a, 1, -b) : v3(a, -1, b); V n = c; const V s = v3(n.x < 0 ? -q.x : q.x, n.y < 0 ? -q.y : q.y, n.z < 0 ? -q.z : q.z); n = uni(v3(fabs(c.x) > .001 ? c.x : 0, fabs(c.y) > .001 ? c.y : 0, fabs(c.z) > .001 ? c.z : 0)); const V q0 = s + n * r; m->vert(q0, n, f ? -1 : q0.x / w + .5, f ? -1 : .5 - q0.y / h); }
        for (int j = 0; j < 5; j++) for (int i = 0; i < 5; i++) m->quad(b0 + j * 6 + i, b0 + j * 6 + i + 1, b0 + j * 6 + i + 7, b0 + j * 6 + i + 6); }
    return m;
}
inline Mp plano(double w, double h) { Mp m = nova(); const V n{0, 0, 1}; m->vert(v3(-w / 2, h / 2, 0), n, 0, 0); m->vert(v3(w / 2, h / 2, 0), n, 1, 0); m->vert(v3(w / 2, -h / 2, 0), n, 1, 1); m->vert(v3(-w / 2, -h / 2, 0), n, 0, 1); m->quad(0, 3, 2, 1); return m; }  // de frente para +z
// perfil (raio, altura) girado em volta de y
inline Mp torno(const Ln& pf, int seg = 32, const function<double(double, double)>& dobra = nullptr) { return grade(seg, (int)pf.size() - 1, [&](double u, double v) { const P q = pf[min(pf.size() - 1, (size_t)lround(v * (pf.size() - 1)))]; const double a = 2 * PI * u, r = q.x * (dobra ? dobra(a, q.y) : 1); return v3(sin(a) * r, q.y, cos(a) * r); }, true); }
inline vector<V> suave(const vector<V>& p, int k = 6) { if (p.size() < 3) return p; vector<V> r; const int n = (int)p.size(); for (int i = 0; i + 1 < n; i++) { const V a = i ? p[i - 1] : p[0] * 2 - p[1], b = p[i], c = p[i + 1], d = i + 2 < n ? p[i + 2] : p[n - 1] * 2 - p[n - 2]; for (int j = 0; j < k; j++) { const double t = j / (double)k; r.push_back((b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * (t * t) + (b * 3 - a - c * 3 + d) * (t * t * t)) * .5); } } r.push_back(p.back()); return r; }
// tubo liso por uma linha, pontas redondas; raio(t) de 0 a 1
inline Mp tubo(vector<V> c, const function<double(double)>& raio, int seg = 12, bool lisa = true, double achata = 1, V plano = {0, 0, 0}) {
    if (lisa) c = suave(c); vector<V> q; vector<double> r; const int n = (int)c.size(); double tot = 0; vector<double> ac(n, 0); for (int i = 1; i < n; i++) ac[i] = tot += len(c[i] - c[i - 1]); auto R = [&](int i) { return raio(tot > 0 ? ac[i] / tot : 0); };
    const V d0 = uni(c[1] - c[0]), d1 = uni(c[n - 1] - c[n - 2]); for (int k = 0; k < 4; k++) { const double a = PI / 2 * k / 4; q.push_back(c[0] - d0 * (R(0) * cos(a))); r.push_back(R(0) * sin(a)); } for (int i = 0; i < n; i++) { q.push_back(c[i]); r.push_back(R(i)); } for (int k = 1; k <= 4; k++) { const double a = PI / 2 * k / 4; q.push_back(c[n - 1] + d1 * (R(n - 1) * sin(a))); r.push_back(R(n - 1) * cos(a)); }
    const int N = (int)q.size(); vector<V> A(N), B(N); V a = len(plano) > 0 ? plano : fabs(d0.y) < .9 ? V{0, 1, 0} : V{1, 0, 0}; for (int i = 0; i < N; i++) { const V d = uni(q[min(N - 1, i + 1)] - q[max(0, i - 1)]); a = uni(a - d * dot(a, d)); A[i] = a; B[i] = cruz(d, a); }
    Mp m = grade(seg, N - 1, [&](double u, double v) { const int i = (int)lround(v * (N - 1)); const double w = 2 * PI * u; return q[i] + (A[i] * (cos(w) * achata) + B[i] * sin(w)) * r[i]; }, true); return m;
}
inline Mp tubo(const vector<V>& c, double r, int seg = 10, bool lisa = true) { return tubo(c, [r](double) { return r; }, seg, lisa); }
// parede de frente para +z, base em y = 0, com vaos em arco
struct Vao { double x, y, w, h; bool arco = true; };  // x = centro, y = peitoril, h = altura total
inline Mp parede(double w, double h, double e, vector<Vao> vs) {
    Mp m = nova(); auto face = [&](V a, V b, V c, V d) { const V n = uni(cruz(b - a, c - a)); const int k = (int)m->p.size(); for (V p : {a, b, c, d}) m->vert(p, n, p.x / w + .5, 1 - p.y / h); m->quad(k, k + 1, k + 2, k + 3); };
    auto bloco = [&](double x0, double x1, double y0, double y1) { if (x1 - x0 < 1e-4 || y1 - y0 < 1e-4) return; for (double z : {e / 2, -e / 2}) { if (z > 0) face(v3(x0, y0, z), v3(x1, y0, z), v3(x1, y1, z), v3(x0, y1, z)); else face(v3(x1, y0, z), v3(x0, y0, z), v3(x0, y1, z), v3(x1, y1, z)); } };
    sort(vs.begin(), vs.end(), [](auto& a, auto& b) { return a.x < b.x; }); double x = -w / 2; const double z = e / 2;
    for (auto& v : vs) { const double a = v.x - v.w / 2, b = v.x + v.w / 2, r = v.arco ? v.w / 2 : 0, yr = v.y + v.h - r; bloco(x, a, 0, h); bloco(a, b, 0, v.y); face(v3(a, v.y, z), v3(a, v.y, -z), v3(a, yr, -z), v3(a, yr, z)); face(v3(b, v.y, -z), v3(b, v.y, z), v3(b, yr, z), v3(b, yr, -z)); face(v3(a, v.y, z), v3(b, v.y, z), v3(b, v.y, -z), v3(a, v.y, -z));
        const int S = 14; for (int i = 0; i < S; i++) { auto q = [&](int k) { const double g = PI * k / S; return P{v.x - cos(g) * v.w / 2, yr + sin(g) * r}; }; const P p0 = q(i), p1 = q(i + 1); face(v3(p0.x, p0.y, z), v3(p1.x, p1.y, z), v3(p1.x, h, z), v3(p0.x, h, z)); face(v3(p1.x, p1.y, -z), v3(p0.x, p0.y, -z), v3(p0.x, h, -z), v3(p1.x, h, -z)); face(v3(p0.x, p0.y, z), v3(p0.x, p0.y, -z), v3(p1.x, p1.y, -z), v3(p1.x, p1.y, z)); } x = b; }
    bloco(x, w / 2, 0, h); face(v3(-w / 2, h, z), v3(w / 2, h, z), v3(w / 2, h, -z), v3(-w / 2, h, -z)); face(v3(-w / 2, 0, -z), v3(-w / 2, 0, z), v3(-w / 2, h, z), v3(-w / 2, h, -z)); face(v3(w / 2, 0, z), v3(w / 2, 0, -z), v3(w / 2, h, -z), v3(w / 2, h, z)); return m;
}

// ---------- texturas desenhadas pela biblioteca 2D ----------
struct Tex { int w = 0, h = 0; vector<C> d; C em(double u, double v) const { if (u < 0 || v < 0 || u >= 1 || v >= 1 || !w) return {0, 0, 0, 0}; const double x = u * w - .5, y = v * h - .5; const int X = (int)floor(x), Y = (int)floor(y); const float a = (float)(x - X), b = (float)(y - Y); auto q = [&](int i, int j) { return d[(size_t)clamp(j, 0, h - 1) * w + clamp(i, 0, w - 1)]; }; const C p = q(X, Y), r = q(X + 1, Y), s = q(X, Y + 1), t = q(X + 1, Y + 1); C o; auto f = [&](float C::*m) { const float A = p.a, B = r.a, G = s.a, H = t.a, sa = (A * (1 - a) + B * a) * (1 - b) + (G * (1 - a) + H * a) * b; return sa < 1e-4f ? 0 : ((p.*m * A * (1 - a) + r.*m * B * a) * (1 - b) + (s.*m * G * (1 - a) + t.*m * H * a) * b) / sa; }; o.r = f(&C::r); o.g = f(&C::g); o.b = f(&C::b); o.a = (p.a * (1 - a) + r.a * a) * (1 - b) + (s.a * (1 - a) + t.a * a) * b; return o; } };
typedef shared_ptr<Tex> Tp;
inline Tp pinta(double w, double h, const function<void()>& f, double k = 1) {  // f desenha em 0..w, 0..h
    const Transf a = tf, b = base; const int X = min(W, (int)(w * k * SS)), Y = min(H, (int)(h * k * SS)); vector<C> g((size_t)X * Y); for (int y = 0; y < Y; y++) for (int x = 0; x < X; x++) { C& q = img[(size_t)y * W + x]; g[(size_t)y * X + x] = q; q = {0, 0, 0, 0}; }
    tf = base = Transf{0, 0, k, 1, 1}; f(); Tp t = make_shared<Tex>(); t->w = X; t->h = Y; t->d.resize((size_t)X * Y); for (int y = 0; y < Y; y++) for (int x = 0; x < X; x++) { t->d[(size_t)y * X + x] = img[(size_t)y * W + x]; img[(size_t)y * W + x] = g[(size_t)y * X + x]; } tf = a; base = b; return t;
}

// ---------- materiais e lista da cena ----------
enum Padrao { LISO, MADEIRA, REBOCO, TERRA, TELHA, PANO, PEDRA, AGUA, GRAMA, FARINHA3, LADRILHO, TIJOLO, AZULEJO };
struct Mat { C cor = hex(0xffffff); int padrao = LISO; float brilho = .15f, luz = 0, rim = .25f, esc = 1; Tp tex; bool frente = false, traco = true; float fx = 1, fy = 1; Tp tex2; };  // frente: textura projetada de frente (rosto), em -fx..fx, -fy..fy da malha; luz: brilha sozinho
struct Item { Mp m; M mt; Mat k; int grupo; bool sombra = true, visivel = true; };
struct Luz { V p; C c; float raio; };
struct Vidro { Mp m; M mt; function<C(double, double)> f; bool soma = true; };  // feixe de luz, fumaca: sem traco nem sombra
struct Cam3 { V pos{0, 1.5f, 5}, alvo{0, 1.2f, 0}; double fov = 40, roll = 0, foco = 0, abre = 0; P borra{0, 0}; };  // foco 0 = no alvo; borra: rastro em px de 1080
struct Mundo {
    vector<Item> it; vector<Luz> luz; vector<Vidro> vd; int grupo = 0, prox = 1; V sol{-.4f, .8f, .45f}; C solC = hex(0xFFE9CC), ceu = hex(0xA6A2CC), chao = hex(0x7A5E74), nevoa = hex(0xBFD0D8, 0); float solF = .98f, ambF = .86f, fora = 1, enche = .16f, nevoa0 = 10, nevoa1 = 60, traco = 1; V somC; float somR = 5; function<C(V)> fundo; double bloom = .22;
    int abre() { return grupo = prox++; }
    void poe(const Mp& m, const M& t, const Mat& k, bool s = true) { it.push_back({m, t, k, grupo, s}); }
};
inline Mundo mu;
struct Grupo { int a; Grupo() : a(mu.grupo) { mu.abre(); } ~Grupo() { mu.grupo = a; } };  // tudo que entra num Grupo ganha um contorno so
inline void poe(const Mp& m, const M& t, const Mat& k, bool s = true) { mu.poe(m, t, k, s); }
inline void soSombra(const Mp& m, const M& t) { mu.poe(m, t, {}); mu.it.back().visivel = false; }

inline C vezes(C a, double k) { return {(float)(a.r * k), (float)(a.g * k), (float)(a.b * k), a.a}; }
inline C pinta3(const Mat& k, V l, V n, float u, float v) {
    C c = k.cor; const double e = k.esc; const V a{fabsf(n.x), fabsf(n.y), fabsf(n.z)}; double s, t; if (a.y > a.x && a.y > a.z) { s = l.x; t = l.z; } else if (a.x > a.z) { s = l.z; t = l.y; } else { s = l.x; t = l.y; } s *= e; t *= e; const C esc{.17f, .08f, .14f, 1};
    switch (k.padrao) {
        case MADEIRA: { const bool dt = k.esc < 0; if (dt) swap(s, t); s = fabs(s) < 1e6 ? s : 0; const double g = noise(s * 1.6 + 5, t * 26, 3) * .6 + noise(s * 5, t * 70, 4) * .4; c = mix(c, vezes(c, .62), sm(.35, .85, g) * .75); break; }
        case REBOCO: c = mix(c, vezes(c, .80), .55 * fbm(s * 1.3 + 9, t * 1.3, 5) + .10 * noise(s * 14, t * 14, 6)); break;
        case TERRA: { const double g = fbm(s * 2.2 + 3, t * 2.2, 7), h = noise(s * 21, t * 21, 8); c = mix(mix(c, vezes(c, .66), g * .8), vezes(c, 1.15), h > .84 ? .5 : 0); break; }
        case TELHA: { const double f = fabs(s * 5 - floor(s * 5) - .5) * 2, g = t * 3 - floor(t * 3); c = mix(c, vezes(c, .55), sm(.5, 1, f) * .8 + sm(.82, 1, g) * .5); c = mix(c, vezes(c, .8), hsh((int)floor(s * 5), (int)floor(t * 3), 4) * .6); break; }
        case PANO: { const double g = noise(s * 60, t * 60, 2); c = mix(c, vezes(c, .86), .5 * g + .4 * fbm(s * 5, t * 5, 3)); break; }
        case PEDRA: case TIJOLO: { const double A = k.padrao == PEDRA ? .30 : .16, L = k.padrao == PEDRA ? .62 : .34; const int j = (int)floor(t / A); const double q = s / L + (j & 1) * .5; const double fx = q - floor(q), fy = t / A - j; const double b = min({fx * L, (1 - fx) * L, fy * A, (1 - fy) * A}); c = mix(vezes(c, .84 + .2 * hsh((int)floor(q), j, 3)), vezes(c, .5), 1 - sm(.006, .022, b)); c = mix(c, vezes(c, .8), .5 * fbm(s * 6, t * 6, 2)); break; }
        case LADRILHO: { const double A = .42; const int i = (int)floor(s / A), j = (int)floor(t / A); const double fx = s / A - i, fy = t / A - j, b = min({fx, 1 - fx, fy, 1 - fy}) * A; c = mix(vezes(c, .82 + .24 * hsh(i, j, 6)), vezes(c, .45), 1 - sm(.004, .016, b)); c = mix(c, vezes(c, .8), .5 * fbm(s * 4, t * 4, 2)); break; }
        case AGUA: { const double g = noise(s * 1.2, t * 5, 3); c = mix(c, hex(0xE8FBF4), sm(.72, .86, g) * .7); break; }
        case GRAMA: { const double g = fbm(s * 1.4, t * 1.4, 3), h = noise(s * 16, t * 16, 5); c = mix(mix(c, vezes(c, .62), g), hex(0xC9C468), h > .8 ? .22 : 0); break; }
        case AZULEJO: if (k.tex2) { const double A = .56; const C q = k.tex2->em(s / A - floor(s / A), t / A - floor(t / A)); const double b = min({s / .28 - floor(s / .28), t / .28 - floor(t / .28)}); c = b < .04 ? vezes(q, .72) : q; } break;
        case FARINHA3: c = mix(c, hex(0xB58A48), noise(s * 90, t * 90, 5) > .72 ? .45 : 0); break;
    }
    if (k.tex) { C q; if (k.frente) q = l.z > 0 ? k.tex->em(.5 + .5 * l.x / k.fx, .5 - .5 * l.y / k.fy) : C{0, 0, 0, 0}; else q = k.tex->em(u, v); c = mix(c, C{q.r, q.g, q.b, 1}, q.a); }
    c.a = 1; return c;
}

// ---------- desenho ----------
struct Tri { V p[3], n[3], l[3]; float uv[3][2]; int it; V ln[3]; };
struct Tela { int w, h; vector<float> z; vector<int> id; vector<array<float, 2>> b; void ini(int W0, int H0) { w = W0; h = H0; z.assign((size_t)w * h, FLT_MAX); id.assign((size_t)w * h, -1); b.resize((size_t)w * h); } };
// vertice projetado: x, y em px; q = 1/z (perspectiva) ou z direto (sol)
struct VP { double x, y, z; double a, b; };
inline void risca(Tela& t, VP A, VP B, VP D, int id, bool persp, const function<void(int, int, float, double, double)>* sai = nullptr) {
    const double ar = (B.x - A.x) * (D.y - A.y) - (B.y - A.y) * (D.x - A.x); if (fabs(ar) < 1e-9) return; const int x0 = max(0, (int)floor(min({A.x, B.x, D.x}))), x1 = min(t.w - 1, (int)ceil(max({A.x, B.x, D.x}))), y0 = max(0, (int)floor(min({A.y, B.y, D.y}))), y1 = min(t.h - 1, (int)ceil(max({A.y, B.y, D.y}))); const double k = 1 / ar, dx1 = (D.y - A.y) * k, dx2 = -(B.y - A.y) * k;
    const double ia = persp ? 1 / A.z : A.z, ib = persp ? 1 / B.z : B.z, id_ = persp ? 1 / D.z : D.z;
    for (int y = y0; y <= y1; y++) { const double Y = y + .5 - A.y; double u = ((x0 + .5 - A.x) * (D.y - A.y) - Y * (D.x - A.x)) * k, v = ((B.x - A.x) * Y - (B.y - A.y) * (x0 + .5 - A.x)) * k; for (int x = x0; x <= x1; x++, u += dx1, v += dx2) { if (u < 0 || v < 0 || u + v > 1) continue; const double w = 1 - u - v, q = w * ia + u * ib + v * id_, z = persp ? 1 / q : q; const size_t i = (size_t)y * t.w + x; if (z >= t.z[i]) continue;
            double a, b; if (persp) { a = (w * A.a * ia + u * B.a * ib + v * D.a * id_) * z; b = (w * A.b * ia + u * B.b * ib + v * D.b * id_) * z; } else { a = b = 0; } if (sai) { (*sai)(x, y, (float)z, a, b); continue; } t.z[i] = (float)z; t.id[i] = id; if (persp) t.b[i] = {(float)a, (float)b}; } }
}
struct Vista { V o, r, u, f; double k, cx, cy; };
inline Vista vista(const Cam3& c) { Vista v; v.o = c.pos; v.f = uni(c.alvo - c.pos); v.r = uni(cruz(v.f, fabs(v.f.y) > .995 ? V{0, 0, -1} : V{0, 1, 0})); v.u = cruz(v.r, v.f); if (c.roll) { const V r = v.r; v.r = r * cos(c.roll) + v.u * sin(c.roll); v.u = v.u * cos(c.roll) - r * sin(c.roll); } v.k = TELA_A * SS / 2. / tan(c.fov * GR / 2); v.cx = W / 2.; v.cy = (TELA_A / 2. + TOPO) * SS; return v; }
inline void projeta(Tela& t, const Vista& c, const V* p, int id, const function<void(int, int, float, double, double)>* sai = nullptr) {
    VP q[4]; int n = 0; const double perto = .004; VP a[3]; for (int i = 0; i < 3; i++) { const V d = p[i] - c.o; a[i] = {dot(d, c.r), dot(d, c.u), dot(d, c.f), i == 1 ? 1. : 0., i == 2 ? 1. : 0.}; }
    for (int i = 0; i < 3; i++) { const VP &A = a[i], &B = a[(i + 1) % 3]; if (A.z > perto) q[n++] = A; if ((A.z > perto) != (B.z > perto)) { const double k = (perto - A.z) / (B.z - A.z); q[n++] = {A.x + (B.x - A.x) * k, A.y + (B.y - A.y) * k, perto, A.a + (B.a - A.a) * k, A.b + (B.b - A.b) * k}; } }
    for (int i = 0; i < n; i++) { q[i].x = c.cx + q[i].x / q[i].z * c.k; q[i].y = c.cy - q[i].y / q[i].z * c.k; } for (int i = 2; i < n; i++) risca(t, q[0], q[i - 1], q[i], id, true, sai);
}
inline void borraCaixa(vector<C>& a, int w, int h, int r) { vector<C> t(max(w, h)); for (int k = 0; k < 2; k++) { for (int y = 0; y < h; y++) { C* q = &a[(size_t)y * w]; C s{0, 0, 0, 0}; auto ad = [&](const C& c, float m) { s.r += c.r * m; s.g += c.g * m; s.b += c.b * m; s.a += c.a * m; }; for (int x = -r; x < w; x++) { if (x + r < w) ad(q[x + r], 1); if (x - r - 1 >= 0) ad(q[x - r - 1], -1); if (x >= 0) t[x] = {s.r / (2 * r + 1), s.g / (2 * r + 1), s.b / (2 * r + 1), s.a / (2 * r + 1)}; } copy(t.begin(), t.begin() + w, q); }
        for (int x = 0; x < w; x++) { C s{0, 0, 0, 0}; auto ad = [&](const C& c, float m) { s.r += c.r * m; s.g += c.g * m; s.b += c.b * m; s.a += c.a * m; }; for (int y = -r; y < h; y++) { if (y + r < h) ad(a[(size_t)(y + r) * w + x], 1); if (y - r - 1 >= 0) ad(a[(size_t)(y - r - 1) * w + x], -1); if (y >= 0) t[y] = {s.r / (2 * r + 1), s.g / (2 * r + 1), s.b / (2 * r + 1), s.a / (2 * r + 1)}; } for (int y = 0; y < h; y++) a[(size_t)y * w + x] = t[y]; } } }

// pinta o mundo 'mu' em img
inline void revela(const Cam3& cam) {
    const Vista c = vista(cam); static vector<Tri> tr; tr.clear(); static Tela g, s; g.ini(W, H); const int NS = TELA_L < 1080 ? 1536 : 3072; s.ini(NS, NS);
    for (size_t q = 0; q < mu.it.size(); q++) { const Item& it = mu.it[q]; const Malha& m = *it.m; vector<V> P(m.p.size()), N(m.p.size()); for (size_t i = 0; i < P.size(); i++) { P[i] = pt(it.mt, m.p[i]); N[i] = nor(it.mt, m.n[i]); } for (size_t i = 0; i < m.t.size(); i += 3) { Tri t; for (int k = 0; k < 3; k++) { const int j = m.t[i + k]; t.p[k] = P[j]; t.n[k] = N[j]; t.l[k] = m.p[j]; t.ln[k] = m.n[j]; t.uv[k][0] = m.uv[j][0]; t.uv[k][1] = m.uv[j][1]; } t.it = (int)q; tr.push_back(t); } }
    for (size_t i = 0; i < tr.size(); i++) if (mu.it[tr[i].it].visivel) projeta(g, c, tr[i].p, (int)i);
    // sol
    const V L = uni(mu.sol), sr = uni(cruz(L, fabs(L.y) > .98 ? V{0, 0, 1} : V{0, 1, 0})), su = cruz(sr, L); const double sk = NS / 2. / mu.somR; auto noSol = [&](V p) { const V d = p - mu.somC; return VP{NS / 2. + dot(d, sr) * sk, NS / 2. - dot(d, su) * sk, -dot(d, L), 0, 0}; };
    for (size_t i = 0; i < tr.size(); i++) if (mu.it[tr[i].it].sombra) risca(s, noSol(tr[i].p[0]), noSol(tr[i].p[1]), noSol(tr[i].p[2]), (int)i, false);
    // cor de cada ponto
    static vector<V> po; po.assign((size_t)W * H, {}); static vector<V> no; no.assign((size_t)W * H, {}); const double foco = cam.foco > 0 ? cam.foco : len(cam.alvo - cam.pos);
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { const size_t i = (size_t)y * W + x; const V rd = uni(c.f + c.r * ((x + .5 - c.cx) / c.k) + c.u * ((c.cy - y - .5) / c.k)); if (g.id[i] < 0) { img[i] = mu.fundo ? mu.fundo(rd) : hex(0x1A1420); continue; }
        const Tri& t = tr[g.id[i]]; const Item& it = mu.it[t.it]; const float a = g.b[i][0], b = g.b[i][1], w = 1 - a - b; auto me = [&](const V* q) { return q[0] * w + q[1] * a + q[2] * b; }; const V p = me(t.p); V n = uni(me(t.n)); const V lo = me(t.l), ln = me(t.ln); if (dot(n, rd) > 0) n = -n; po[i] = p; no[i] = n;
        const C al = pinta3(it.k, lo, ln, t.uv[0][0] * w + t.uv[1][0] * a + t.uv[2][0] * b, t.uv[0][1] * w + t.uv[1][1] * a + t.uv[2][1] * b); if (it.k.luz > .99f) { img[i] = {al.r * it.k.luz, al.g * it.k.luz, al.b * it.k.luz, 1}; continue; }
        const float nl = dot(n, L); float lz = 0; if (nl > -.1f) { const VP q = noSol(p + n * (float)(mu.somR * .0035)); if (q.x < 2 || q.y < 2 || q.x > NS - 3 || q.y > NS - 3) lz = mu.fora; else { const float bias = (float)(mu.somR * .0022); float so = 0; const double rot = hsh(x & 3, y & 3, 5) * 6.28, cr = cos(rot), srr = sin(rot); for (int k = 0; k < 9; k++) { const double rr = sqrt((k + .5) / 9) * NS / 520., an = k * 2.4; const double ox = cos(an) * rr, oy = sin(an) * rr; const int X = (int)(q.x + ox * cr - oy * srr), Y = (int)(q.y + ox * srr + oy * cr); so += s.z[(size_t)clamp(Y, 0, NS - 1) * NS + clamp(X, 0, NS - 1)] > q.z - bias; } lz = so / 9; } }
        const float d = (float)(.72 * sm(-.02, .30, nl) + .28 * sm(.25, .85, nl)) * lz * mu.solF, am = mu.ambF * (.62f + .38f * n.y); const C ab = mix(mu.chao, mu.ceu, .5 + .5 * n.y); float R = ab.r * am + mu.solC.r * d, G = ab.g * am + mu.solC.g * d, Bz = ab.b * am + mu.solC.b * d;
        { const float k = mu.enche * (float)sm(.0, .9, -dot(n, rd)); R += k; G += k * .96f; Bz += k * .95f; }
        for (auto& u : mu.luz) { const V q = u.p - p; const float di = len(q), at = (float)pow(max(0.f, 1 - di / u.raio), 1.6); if (at <= 0) continue; const float k = (float)sm(-.15, .55, dot(n, q) / di) * at * u.c.a; R += u.c.r * k; G += u.c.g * k; Bz += u.c.b * k; }
        const V hv = uni(L - rd); const float sp = it.k.brilho * (float)sm(.90, .985, dot(n, hv)) * (.35f + .65f * lz), ri = it.k.rim * powf(1 - min(1.f, fabsf(dot(n, rd))), 3) * (.35f + .65f * max(0.f, n.y + .3f)); C o{al.r * R + sp + ri * .9f * mu.solC.r, al.g * G + sp + ri * .9f * mu.solC.g, al.b * Bz + sp + ri * .9f * mu.solC.b, 1}; if (it.k.luz > 0) o = {o.r + al.r * it.k.luz, o.g + al.g * it.k.luz, o.b + al.b * it.k.luz, 1};
        if (mu.nevoa.a > 0) { const float k = mu.nevoa.a * (float)sm(mu.nevoa0, mu.nevoa1, g.z[i]); o.r += (mu.nevoa.r - o.r) * k; o.g += (mu.nevoa.g - o.g) * k; o.b += (mu.nevoa.b - o.b) * k; } img[i] = o; }
    // cantos escuros (oclusao), em 1/3 do tamanho
    { const int e = 3, aw = W / e, ah = H / e; vector<C> ao((size_t)aw * ah); const float R = (float)(foco * .055); for (int y = 0; y < ah; y++) for (int x = 0; x < aw; x++) { const int X = x * e + 1, Y = y * e + 1; const size_t i = (size_t)Y * W + X; C& o = ao[(size_t)y * aw + x]; o = {1, 0, 0, 0}; if (g.id[i] < 0) continue; const float z = g.z[i], pr = (float)min(90. * SS, R * c.k / z); float s0 = 0; const double rot = hsh(x & 3, y & 3, 9) * 6.28; for (int k = 0; k < 12; k++) { const double an = rot + k * 2.399, rr = pr * sqrt((k + .5) / 12); const int xx = (int)(X + cos(an) * rr), yy = (int)(Y + sin(an) * rr); if (xx < 0 || yy < 0 || xx >= W || yy >= H) continue; const size_t j = (size_t)yy * W + xx; if (g.id[j] < 0) continue; const V d = po[j] - po[i]; const float dl = len(d); if (dl < 1e-6f || dl > R * 1.6f) continue; s0 += max(0.f, dot(no[i], d) / dl - .12f) * (1 - dl / (R * 1.6f)); } o.r = max(.35f, 1 - s0 / 12 * 2.1f); }
      borraCaixa(ao, aw, ah, 2); for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { const size_t i = (size_t)y * W + x; if (g.id[i] < 0 || mu.it[tr[g.id[i]].it].k.luz > .99f) continue; const float k = ao[(size_t)min(ah - 1, y / e) * aw + min(aw - 1, x / e)].r; C& o = img[i]; o.r *= k; o.g *= .06f + .94f * k; o.b *= .10f + .90f * k; } }
    // traco de tinta: nasce fora da silhueta de quem esta na frente, mais fino longe
    { static vector<float> tz; tz.assign((size_t)W * H, 0); const double bpx = 4.6 * mu.traco * SS * TELA_L / 1080.; float cs[12], sn[12]; for (int k = 0; k < 12; k++) { cs[k] = (float)cos(k * PI / 6); sn[k] = (float)sin(k * PI / 6); }
      for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { const size_t i = (size_t)y * W + x; const float z = g.z[i]; const int gi = g.id[i] < 0 ? -1 : mu.it[tr[g.id[i]].it].grupo; float ma = 0; for (int an = 0; an < 3; an++) { const float r = (float)(bpx * 1.35 * (an + 1) / 3); for (int k = 0; k < 12; k++) { const int X = x + (int)lroundf(cs[k] * r), Y = y + (int)lroundf(sn[k] * r); if (X < 0 || Y < 0 || X >= W || Y >= H) continue; const size_t j = (size_t)Y * W + X; if (g.id[j] < 0 || g.z[j] >= z) continue; const Item& q = mu.it[tr[g.id[j]].it]; if (!q.k.traco) continue; const float zj = g.z[j]; const bool outro = q.grupo != gi; if (outro ? (z - zj < zj * .004f) : (z - zj < zj * .035f)) continue; const float lim = (float)(bpx * clamp(foco / zj, .30, 1.35)) * (outro ? 1 : .6f); ma = max(ma, clamp(lim - r + 1.2f, 0.f, 1.f)); } } tz[i] = ma; }
      for (size_t i = 0; i < tz.size(); i++) if (tz[i] > 0) { C& o = img[i]; const float k = tz[i] * .93f; o.r += (.115f - o.r) * k; o.g += (.065f - o.g) * k; o.b += (.095f - o.b) * k; } }
    // feixes, fumaca, brilhos
    for (auto& v : mu.vd) { const Malha& m = *v.m; for (size_t i = 0; i < m.t.size(); i += 3) { V p[3]; const array<float, 2>* q[3]; for (int k = 0; k < 3; k++) { p[k] = pt(v.mt, m.p[m.t[i + k]]); q[k] = &m.uv[m.t[i + k]]; } const function<void(int, int, float, double, double)> f = [&](int x, int y, float z, double a, double b) { const double w = 1 - a - b; C k = v.f((*q[0])[0] * w + (*q[1])[0] * a + (*q[2])[0] * b, (*q[0])[1] * w + (*q[1])[1] * a + (*q[2])[1] * b); const size_t j = (size_t)y * W + x; k.a *= (float)clamp((g.z[j] - z) / (foco * .03), 0., 1.); C& o = img[j]; if (v.soma) { o.r += k.r * k.a; o.g += k.g * k.a; o.b += k.b * k.a; } else { o.r += (k.r - o.r) * k.a; o.g += (k.g - o.g) * k.a; o.b += (k.b - o.b) * k.a; } }; projeta(g, c, p, 0, &f); } }
    // foco: longe e perto demais desfocam
    const int hw = W / 2, hh = H / 2; if (cam.abre > 0) { static vector<C> q; q.resize((size_t)hw * hh); vector<float> co((size_t)hw * hh); const double mx = 15. * TELA_L / 1080; for (int y = 0; y < hh; y++) for (int x = 0; x < hw; x++) { C o{0, 0, 0, 0}; float z = FLT_MAX; for (int j = 0; j < 4; j++) { const size_t i = (size_t)(y * 2 + j / 2) * W + x * 2 + j % 2; const C& k = img[i]; o.r += k.r / 4; o.g += k.g / 4; o.b += k.b / 4; z = min(z, g.z[i]); } q[(size_t)y * hw + x] = o; const double d = z > 1e6 ? 1 : fabs(z - foco) / z; co[(size_t)y * hw + x] = (float)min(mx, max(0., d - .10) * cam.abre * TELA_L / 1080 * 20); }
        for (int y = 0; y < hh; y++) for (int x = 0; x < hw; x++) { const size_t i = (size_t)y * hw + x; const float r0 = co[i]; C o = q[i]; float so = 1; const double rot = hsh(x & 3, y & 3, 2) * 6.28; for (int k = 0; k < 22; k++) { const double rr = mx * sqrt((k + .5) / 22), an = rot + k * 2.399; const int X = (int)(x + cos(an) * rr), Y = (int)(y + sin(an) * rr); if (X < 0 || Y < 0 || X >= hw || Y >= hh) continue; const size_t j = (size_t)Y * hw + X; const float cj = min(co[j], g.z[(size_t)Y * 2 * W + X * 2] > g.z[(size_t)y * 2 * W + x * 2] ? r0 : 1e9f); if (cj + .7f < rr) continue; o.r += q[j].r; o.g += q[j].g; o.b += q[j].b; so++; } o = {o.r / so, o.g / so, o.b / so, 1}; const float m = max(clamp(r0 / 1.6f, 0.f, 1.f), so > 9 ? 1.f : so / 14); if (m > .02f) for (int j = 0; j < 4; j++) { C& d = img[(size_t)(y * 2 + j / 2) * W + x * 2 + j % 2]; d.r += (o.r - d.r) * m; d.g += (o.g - d.g) * m; d.b += (o.b - d.b) * m; } } }
    // brilho das luzes
    { const int e = 8, bw = W / e, bh = H / e; vector<C> q((size_t)bw * bh); for (int y = 0; y < bh; y++) for (int x = 0; x < bw; x++) { C o{0, 0, 0, 0}; for (int j = 0; j < 4; j++) { const C& k = img[(size_t)(y * e + 2 + j / 2 * 4) * W + x * e + 2 + j % 2 * 4]; const float l = max({k.r, k.g, k.b}), f = max(0.f, l - .86f) / max(l, .01f); o.r += min(3.f, k.r) * f / 4; o.g += min(3.f, k.g) * f / 4; o.b += min(3.f, k.b) * f / 4; } q[(size_t)y * bw + x] = o; } borraCaixa(q, bw, bh, max(2, bw / 26)); for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { const double fx = clamp(x / (double)e - .5, 0., bw - 1.001), fy = clamp(y / (double)e - .5, 0., bh - 1.001); const int X = (int)fx, Y = (int)fy; const float a = (float)(fx - X), b = (float)(fy - Y); const C &k0 = q[(size_t)Y * bw + X], &k1 = q[(size_t)Y * bw + min(bw - 1, X + 1)], &k2 = q[(size_t)min(bh - 1, Y + 1) * bw + X], &k3 = q[(size_t)min(bh - 1, Y + 1) * bw + min(bw - 1, X + 1)]; const float m = (float)mu.bloom * 4; C& o = img[(size_t)y * W + x]; o.r += m * ((k0.r * (1 - a) + k1.r * a) * (1 - b) + (k2.r * (1 - a) + k3.r * a) * b); o.g += m * ((k0.g * (1 - a) + k1.g * a) * (1 - b) + (k2.g * (1 - a) + k3.g * a) * b); o.b += m * ((k0.b * (1 - a) + k1.b * a) * (1 - b) + (k2.b * (1 - a) + k3.b * a) * b); } }
    // rastro do movimento rapido de camera
    if (hypot(cam.borra.x, cam.borra.y) > 3) { const vector<C> a = img; const double bx = cam.borra.x * SS * TELA_L / 1080., by = cam.borra.y * SS * TELA_L / 1080.; const int n = 24; for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { C o{0, 0, 0, 1}; for (int k = 0; k < n; k++) { const double u = (k + hsh(x & 3, y & 3)) / n - .5; const int X = clamp((int)(x + bx * u), 0, W - 1), Y = clamp((int)(y + by * u), 0, H - 1); const C& q = a[(size_t)Y * W + X]; o.r += q.r / n; o.g += q.g / n; o.b += q.b / n; } img[(size_t)y * W + x] = o; } }
    // curva final: segura o claro, cantos escuros
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { C& o = img[(size_t)y * W + x]; const double u = (x - W / 2.) / (W / 2.), v = (y - c.cy) / (H / 2.); const float k = 1 - (float)(sm(.65, 1.5, sqrt(u * u * .8 + v * v)) * .40); auto f = [&](float q) { q = max(0.f, q * k); return q < .7f ? q : .7f + .3f * (1 - expf(-(q - .7f) / .3f)); }; const float l = .3f * o.r + .59f * o.g + .11f * o.b, sa = 1.13f; o = {f(l + (o.r - l) * sa), f(l + (o.g - l) * sa), f(l + (o.b - l) * sa), 1}; }
}
}  // namespace m3
