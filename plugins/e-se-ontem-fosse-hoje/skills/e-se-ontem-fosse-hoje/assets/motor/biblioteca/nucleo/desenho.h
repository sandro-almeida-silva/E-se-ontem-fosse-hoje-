// Nucleo de desenho: mascaras, traco, sombra, luz e tela. Sem bibliotecas de imagem.
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>  // antes de "using namespace std", senao std::byte conflita
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>
using namespace std;

// Outro tamanho de tela: defina TELA_L, TELA_A e TELA_TOPO antes de incluir a biblioteca.
#ifndef TELA_L
#define TELA_L 1080
#define TELA_A 1920
#define TELA_TOPO 100
#endif
const int TELA_MENOR = TELA_L < TELA_A ? TELA_L : TELA_A;  // 1080 em pe e deitado
const int SS = 2, TOPO = TELA_TOPO, W = TELA_L * SS, H = (TELA_A + TOPO) * SS;  // desenha em 2x e reduz no fim; os TOPO px de cima sao cortados na saida
const double PI = 3.14159265358979;
struct P { double x, y; };
inline P operator+(P a, P b) { return {a.x + b.x, a.y + b.y}; }
inline P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
inline P operator*(P a, double k) { return {a.x * k, a.y * k}; }
struct C { float r, g, b, a = 1; };
inline C hex(int v, float a = 1) { return {((v >> 16) & 255) / 255.f, ((v >> 8) & 255) / 255.f, (v & 255) / 255.f, a}; }
inline C mix(C a, C b, double t) { float k = (float)clamp(t, 0., 1.); return {a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k, a.a + (b.a - a.a) * k}; }
inline double sm(double a, double b, double x) { double t = clamp((x - a) / (b - a), 0., 1.); return t * t * (3 - 2 * t); }
inline double hsh(int x, int y, int s = 0) { unsigned n = x * 374761393u + y * 668265263u + s * 2147483647u; n = (n ^ (n >> 13)) * 1274126177u; return ((n ^ (n >> 16)) & 0xffffff) / double(0xffffff); }
inline double noise(double x, double y, int s = 0) { int X = (int)floor(x), Y = (int)floor(y); double u = sm(0, 1, x - X), v = sm(0, 1, y - Y); return (hsh(X, Y, s) * (1 - u) + hsh(X + 1, Y, s) * u) * (1 - v) + (hsh(X, Y + 1, s) * (1 - u) + hsh(X + 1, Y + 1, s) * u) * v; }
inline double fbm(double x, double y, int s = 0) { return noise(x, y, s) * .5 + noise(x * 2, y * 2, s + 1) * .3 + noise(x * 4, y * 4, s + 2) * .2; }

typedef vector<P> Ln;
typedef vector<Ln> Path;
typedef function<C(double, double)> Sh;
inline Sh cor(C c) { return [c](double, double) { return c; }; }
inline Sh gradV(double y0, C a, double y1, C b) { return [=](double, double y) { return mix(a, b, (y - y0) / (y1 - y0)); }; }
inline Sh gradH(double x0, C a, double x1, C b) { return [=](double x, double) { return mix(a, b, (x - x0) / (x1 - x0)); }; }

struct Mask {
    int x0 = 0, y0 = 0, w = 0, h = 0; vector<float> a;
    void init(double ax, double ay, double bx, double by) { x0 = max(0, (int)floor(ax) - 2); y0 = max(0, (int)floor(ay) - 2); w = max(0, min(W, (int)ceil(bx) + 2) - x0); h = max(0, min(H, (int)ceil(by) + 2) - y0); a.assign((size_t)w * h, 0); }
    float at(int x, int y) const { x -= x0; y -= y0; return x < 0 || y < 0 || x >= w || y >= h ? 0 : a[(size_t)y * w + x]; }
};
// Posicao de um item na imagem final (0-1080 x 0-1920). A ancora de cada item cai em (x, y).
struct Pos { double x, y, escala = 1; };
struct Transf { double ox = 0, oy = 0, k = 1, ax = 1, ay = 1; };  // ax, ay: achatar e esticar
inline Transf base;  // camera (nucleo/camera.h); parada = identidade
inline Transf tf;  // transformacao atual: coordenada propria do item -> tela
struct Em { Transf antes = tf; Em(Pos p, P ancora) { tf = {base.ox + base.k * (p.x - ancora.x * p.escala), base.oy + base.k * (p.y + TOPO - ancora.y * p.escala), base.k * p.escala}; } ~Em() { tf = antes; } Em(const Em&) = delete; };
// Achata ou estica em volta de um ponto (coordenada propria do item) e desloca.
struct Achata { Transf antes = tf; Achata(P c, double sx, double sy, P d = {0, 0}) { tf.ox += c.x * tf.k * tf.ax * (1 - sx) + d.x * tf.k; tf.oy += c.y * tf.k * tf.ay * (1 - sy) + d.y * tf.k; tf.ax *= sx; tf.ay *= sy; } ~Achata() { tf = antes; } Achata(const Achata&) = delete; };
inline P px(P p) { return {(p.x * tf.k * tf.ax + tf.ox) * SS, (p.y * tf.k * tf.ay + tf.oy) * SS}; }
inline void bbox(const Path& p, double& ax, double& ay, double& bx, double& by) { ax = ay = 1e9; bx = by = -1e9; for (auto& l : p) for (auto& v : l) { P q = px(v); ax = min(ax, q.x); bx = max(bx, q.x); ay = min(ay, q.y); by = max(by, q.y); } }
inline Mask fillM(const Path& p) {  // regra nao-zero
    Mask m; double ax, ay, bx, by; bbox(p, ax, ay, bx, by); m.init(ax, ay, bx, by);
    vector<pair<double, int>> xs;
    for (int j = 0; j < m.h; j++) for (int sub = 0; sub < 2; sub++) {
        double y = m.y0 + j + .25 + .5 * sub; xs.clear();
        for (auto& l : p) for (size_t i = 0; i < l.size(); i++) { P a = px(l[i]), b = px(l[(i + 1) % l.size()]); if ((a.y <= y) == (b.y <= y)) continue; xs.push_back({a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y), a.y < b.y ? 1 : -1}); }
        sort(xs.begin(), xs.end()); int wn = 0;
        for (size_t i = 0; i + 1 < xs.size(); i++) { wn += xs[i].second; if (!wn) continue; double a = xs[i].first - m.x0, b = xs[i + 1].first - m.x0; for (int x = max(0, (int)floor(a)); x < m.w && x < b; x++) m.a[(size_t)j * m.w + x] += .5f * (float)max(0., min(b, x + 1.) - max(a, (double)x)); }
    }
    for (auto& v : m.a) v = min(v, 1.f);
    return m;
}
// traco com largura variavel: w(t), t de 0 a 1 ao longo da linha
inline Mask strokeM(const Path& p, function<double(double)> wd, bool fechado = false) {
    Mask m; double ax, ay, bx, by, mw = 0; bbox(p, ax, ay, bx, by); for (int i = 0; i <= 20; i++) mw = max(mw, wd(i / 20.)); mw *= SS * tf.k; m.init(ax - mw, ay - mw, bx + mw, by + mw);
    for (auto& l : p) { size_t n = l.size(), segs = fechado ? n : n - 1; double tot = 0, acc = 0; for (size_t i = 0; i < segs; i++) { P d = l[(i + 1) % n] - l[i]; tot += hypot(d.x, d.y); }
        for (size_t i = 0; i < segs; i++) { P a = px(l[i]), b = px(l[(i + 1) % n]), d = b - a; double L = hypot(d.x, d.y); if (L < 1e-6) continue; double t0 = acc / tot, t1 = (acc + L / SS / tf.k) / tot; acc += L / SS / tf.k; double r0 = wd(t0) * SS / 2 * tf.k, r1 = wd(t1) * SS / 2 * tf.k, R = max(r0, r1) + 1;
            for (int y = max(m.y0, (int)(min(a.y, b.y) - R)); y < min(m.y0 + m.h, (int)(max(a.y, b.y) + R) + 1); y++) for (int x = max(m.x0, (int)(min(a.x, b.x) - R)); x < min(m.x0 + m.w, (int)(max(a.x, b.x) + R) + 1); x++) {
                double u = clamp(((x + .5 - a.x) * d.x + (y + .5 - a.y) * d.y) / (L * L), 0., 1.); float c = (float)clamp(r0 + (r1 - r0) * u - hypot(x + .5 - a.x - d.x * u, y + .5 - a.y - d.y * u) + .5, 0., 1.); float& q = m.a[(size_t)(y - m.y0) * m.w + x - m.x0]; q = max(q, c); } } }
    return m;
}
inline Mask strokeM(const Path& p, double w, bool f = false) { return strokeM(p, [w](double) { return w; }, f); }
inline Mask cut(Mask a, const Mask& b, double dx = 0, double dy = 0, bool inv = false) { for (int y = 0; y < a.h; y++) for (int x = 0; x < a.w; x++) { float v = b.at(a.x0 + x - (int)(dx * SS * tf.k), a.y0 + y - (int)(dy * SS * tf.k)); a.a[(size_t)y * a.w + x] *= inv ? 1 - v : v; } return a; }
inline Mask soft(const Mask& s, double r) {  // desfoque de caixa em 3 passadas, com margem
    int R = max(1, (int)(r * SS * tf.k / 1.7)); Mask m; m.init(s.x0 - 3 * R, s.y0 - 3 * R, s.x0 + s.w + 3 * R, s.y0 + s.h + 3 * R); for (int y = 0; y < m.h; y++) for (int x = 0; x < m.w; x++) m.a[(size_t)y * m.w + x] = s.at(m.x0 + x, m.y0 + y);
    vector<float> t(max(m.w, m.h)); for (int k = 0; k < 3; k++) {
        for (int y = 0; y < m.h; y++) { float* q = &m.a[(size_t)y * m.w]; double c = 0; for (int x = -R; x < m.w; x++) { if (x + R < m.w) c += q[x + R]; if (x - R - 1 >= 0) c -= q[x - R - 1]; if (x >= 0) t[x] = (float)(c / (2 * R + 1)); } copy(t.begin(), t.begin() + m.w, q); }
        for (int x = 0; x < m.w; x++) { double c = 0; for (int y = -R; y < m.h; y++) { if (y + R < m.h) c += m.a[(size_t)(y + R) * m.w + x]; if (y - R - 1 >= 0) c -= m.a[(size_t)(y - R - 1) * m.w + x]; if (y >= 0) t[y] = (float)(c / (2 * R + 1)); } for (int y = 0; y < m.h; y++) m.a[(size_t)y * m.w + x] = t[y]; } }
    return m;
}
inline vector<C> img((size_t)W * H);  // tela; a = cobertura, usada so no catalogo
enum Modo { NORMAL, SOMA, MULT };
inline void paint(const Mask& m, const Sh& s, Modo md = NORMAL) {
    for (int y = 0; y < m.h; y++) for (int x = 0; x < m.w; x++) { float k = m.a[(size_t)y * m.w + x]; if (k <= .002f) continue; C c = s(((m.x0 + x + .5) / SS - tf.ox) / tf.k / tf.ax, ((m.y0 + y + .5) / SS - tf.oy) / tf.k / tf.ay); k *= c.a; C& d = img[(size_t)(m.y0 + y) * W + m.x0 + x];
        if (md == NORMAL) { d.a += (1 - d.a) * k; d.r += (c.r - d.r) * k; d.g += (c.g - d.g) * k; d.b += (c.b - d.b) * k; } else if (md == SOMA) { d.r += c.r * k * (1 - d.r * .55f); d.g += c.g * k * (1 - d.g * .55f); d.b += c.b * k * (1 - d.b * .55f); } else { d.r *= 1 + (c.r - 1) * k; d.g *= 1 + (c.g - 1) * k; d.b *= 1 + (c.b - 1) * k; } }
}
inline void blurImg(double r) { int R = max(1, (int)(r * SS / 1.7)); vector<C> t(max(W, H)); for (int k = 0; k < 2; k++) {
    for (int y = 0; y < H; y++) { C* q = &img[(size_t)y * W]; double a = 0, b = 0, c = 0; auto g = [&](int x) { return q[clamp(x, 0, W - 1)]; }; for (int x = -R; x <= R; x++) { C v = g(x); a += v.r; b += v.g; c += v.b; } for (int x = 0; x < W; x++) { t[x] = {float(a / (2 * R + 1)), float(b / (2 * R + 1)), float(c / (2 * R + 1))}; C u = g(x + R + 1), v = g(x - R); a += u.r - v.r; b += u.g - v.g; c += u.b - v.b; } copy(t.begin(), t.begin() + W, q); }
    for (int x = 0; x < W; x++) { double a = 0, b = 0, c = 0; auto g = [&](int y) { return img[(size_t)clamp(y, 0, H - 1) * W + x]; }; for (int y = -R; y <= R; y++) { C v = g(y); a += v.r; b += v.g; c += v.b; } for (int y = 0; y < H; y++) { t[y] = {float(a / (2 * R + 1)), float(b / (2 * R + 1)), float(c / (2 * R + 1))}; C u = g(y + R + 1), v = g(y - R); a += u.r - v.r; b += u.g - v.g; c += u.b - v.b; } for (int y = 0; y < H; y++) img[(size_t)y * W + x] = t[y]; } } }

// ---------- formas ----------
inline Path elip(double cx, double cy, double rx, double ry, double rot = 0, double a0 = 0, double a1 = 2 * PI) { Ln l; int n = 96; bool full = a1 - a0 > 6.28; for (int i = 0; i < n + (full ? 0 : 1); i++) { double t = a0 + (a1 - a0) * i / n, x = cos(t) * rx, y = sin(t) * ry; l.push_back({cx + x * cos(rot) - y * sin(rot), cy + x * sin(rot) + y * cos(rot)}); } return {l}; }
inline Path ret(double x, double y, double w, double h, double r = 0) { if (r <= 0) return {{{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}}; Ln l; double cx[4] = {x + w - r, x + r, x + r, x + w - r}, cy[4] = {y + h - r, y + h - r, y + r, y + r}; for (int k = 0; k < 4; k++) for (int i = 0; i <= 10; i++) { double t = (k + i / 10.) * PI / 2; l.push_back({cx[k] + cos(t) * r, cy[k] + sin(t) * r}); } return {l}; }
inline Path curva(const Ln& p, bool fechado = false) { Ln l; int n = (int)p.size(); auto g = [&](int i) { return fechado ? p[(i % n + n) % n] : p[clamp(i, 0, n - 1)]; }; for (int i = 0; i < (fechado ? n : n - 1); i++) for (int k = 0; k < 16; k++) { double t = k / 16.; P a = g(i - 1), b = g(i), c = g(i + 1), d = g(i + 2); l.push_back((b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * (t * t) + (b * 3 - a - c * 3 + d) * (t * t * t)) * .5); } if (!fechado) l.push_back(p.back()); return {l}; }
inline void junta(Path& a, const Path& b) { a.insert(a.end(), b.begin(), b.end()); }

const C TINTA = hex(0x2B1A26);  // traco: vinho escuro, nunca preto puro
inline double fino(double t) { return sin(PI * clamp(t, .02, .98)); }
inline double traco = 1;  // espessura dos contornos: 1 = visual aprovado; .5 = contorno fino
// Fita com largura variavel em volta de um eixo (bracos, dedos, mangas). Todas saem no mesmo sentido, para poder juntar num Path so.
inline Ln mesmoSentido(Ln l) { double a = 0; for (size_t i = 0; i < l.size(); i++) { P p = l[i], q = l[(i + 1) % l.size()]; a += p.x * q.y - q.x * p.y; } if (a < 0) reverse(l.begin(), l.end()); return l; }
inline Ln fita(const Ln& e, const function<double(double)>& w) {
    Ln r; const int n = (int)e.size(); vector<double> c(n, 0.); for (int i = 1; i < n; i++) c[i] = c[i - 1] + hypot(e[i].x - e[i - 1].x, e[i].y - e[i - 1].y); const double tot = max(1e-6, c[n - 1]);
    auto nor = [&](int i) { P d = e[min(n - 1, i + 1)] - e[max(0, i - 1)]; double h = max(1e-9, hypot(d.x, d.y)); return P{-d.y / h, d.x / h}; };
    for (int i = 0; i < n; i++) r.push_back(e[i] + nor(i) * (w(c[i] / tot) / 2)); { P k = nor(n - 1); double a = atan2(k.y, k.x), m = w(1) / 2; for (int j = 1; j < 10; j++) { double b = a - PI * j / 10; r.push_back({e[n - 1].x + cos(b) * m, e[n - 1].y + sin(b) * m}); } }
    for (int i = n - 1; i >= 0; i--) r.push_back(e[i] - nor(i) * (w(c[i] / tot) / 2)); { P k = nor(0); double a = atan2(-k.y, -k.x), m = w(0) / 2; for (int j = 1; j < 10; j++) { double b = a - PI * j / 10; r.push_back({e[0].x + cos(b) * m, e[0].y + sin(b) * m}); } }
    return mesmoSentido(r);
}
// envoltorio convexo
inline Ln casca(Ln p) { sort(p.begin(), p.end(), [](P a, P b) { return a.x < b.x || (a.x == b.x && a.y < b.y); }); auto vz = [](P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }; Ln h(2 * p.size() + 2); size_t k = 0; for (size_t i = 0; i < p.size(); i++) { while (k >= 2 && vz(h[k - 2], h[k - 1], p[i]) <= 0) k--; h[k++] = p[i]; } for (size_t i = p.size() - 1, t = k + 1; i-- > 0;) { while (k >= t && vz(h[k - 2], h[k - 1], p[i]) <= 0) k--; h[k++] = p[i]; } h.resize(max<size_t>(1, k - 1)); return mesmoSentido(h); }
// trecho de uma linha, de t0 a t1 (fracao do comprimento)
inline Ln trecho(const Ln& e, double t0, double t1) { vector<double> c(e.size(), 0.); for (size_t i = 1; i < e.size(); i++) c[i] = c[i - 1] + hypot(e[i].x - e[i - 1].x, e[i].y - e[i - 1].y); auto em = [&](double t) { double d = clamp(t, 0., 1.) * c.back(); size_t i = 1; while (i + 1 < e.size() && c[i] < d) i++; double u = (d - c[i - 1]) / max(1e-9, c[i] - c[i - 1]); return e[i - 1] + (e[i] - e[i - 1]) * u; }; Ln r; for (int i = 0; i <= 24; i++) r.push_back(em(t0 + (t1 - t0) * i / 24)); return r; }
// forma completa: contorno por fora, cor, sombra em lua do lado oposto a luz e luz de borda
struct Est { double tr = 6; C sombra = hex(0x4A2A5A, .45f); double sx = -20, sy = -14, desf = 8; C borda = hex(0xFFD79A, .0f); };
inline Mask forma(const Path& p, const Sh& s, Est e = {}) {
    Mask m = fillM(p); if (e.tr > 0) paint(strokeM(p, e.tr * 2 * traco, true), cor(TINTA)); paint(m, s);
    if (e.sombra.a > 0) paint(cut(m, soft(cut(m, m, e.sx, e.sy, false), e.desf), 0, 0, true), cor(e.sombra), NORMAL);
    if (e.borda.a > 0) paint(cut(m, soft(cut(m, m, -e.sx * .45, -e.sy * .45, false), 3), 0, 0, true), cor(e.borda), SOMA);
    return m;
}
inline void linha(const Ln& p, double w, C c = TINTA, bool afina = true) { paint(strokeM(curva(p), [=](double t) { return afina ? w * (.35 + .65 * fino(t)) : w; }), cor(c)); }
inline void brilho(double x, double y, double r, C c) { paint(fillM(elip(x, y, r, r)), [=](double a, double b) { double d = hypot(a - x, b - y) / r; C k = c; k.a *= (float)pow(max(0., 1 - d), 2); return k; }, SOMA); }
inline void sombraChao(double x, double y, double rx, double ry, float a) { paint(soft(fillM(elip(x, y, rx, ry)), 9), cor(hex(0x2B1230, a))); }
inline void limpar() { fill(img.begin(), img.end(), C{0, 0, 0, 0}); }
inline bool salvarPPM(const char* arq) {
    FILE* f = fopen(arq, "wb"); if (!f) return false; fprintf(f, "P6\n%d %d\n255\n", W / SS, H / SS - TOPO);
    for (int y = TOPO; y < H / SS; y++) for (int x = 0; x < W / SS; x++) { double r = 0, g = 0, b = 0; for (int j = 0; j < SS; j++) for (int i = 0; i < SS; i++) { C& q = img[(size_t)(y * SS + j) * W + x * SS + i]; r += q.r; g += q.g; b += q.b; } double n = (hsh(x, y, 77) - .5) * .018; for (double k : {r, g, b}) fputc((int)(clamp(k / (SS * SS) + n, 0., 1.) * 255 + .5), f); }
    fclose(f); return true;
}
