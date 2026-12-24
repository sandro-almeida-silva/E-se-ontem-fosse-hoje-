// Mundo em metros, com camera de verdade e um sol so.
// Rua: s = ao longo dela, no sentido em que a pessoa anda; l = para a mao esquerda da pessoa; h = altura.
// A pessoa anda em l = 0. O horizonte fica na altura da camera: quem e mais alto que ela passa do horizonte, em qualquer distancia.
#pragma once
#include "desenho.h"

const double METRO = 785;  // unidades do personagem em 1 metro: 1,75 m de altura
struct V3 { double s, l, h; };
inline V3 operator+(V3 a, V3 b) { return {a.s + b.s, a.l + b.l, a.h + b.h}; }
inline V3 operator*(V3 a, double k) { return {a.s * k, a.l * k, a.h * k}; }
typedef vector<V3> Face;

// preenche direto na tela, linha por linha, sem mascara: bem mais rapido para o cenario
inline void pinta(const Path& p, const Sh& s, Modo md = NORMAL) {
    double ax, ay, bx, by; bbox(p, ax, ay, bx, by); const int X0 = max(0, (int)floor(ax)), X1 = min(W, (int)ceil(bx) + 1), Y0 = max(0, (int)floor(ay)), Y1 = min(H, (int)ceil(by) + 1); if (X1 <= X0 || Y1 <= Y0) return;
    struct Ar { double ax, ay, bx, by; }; vector<Ar> ar; for (auto& l : p) for (size_t i = 0; i < l.size(); i++) { P a = px(l[i]), b = px(l[(i + 1) % l.size()]); if (a.y != b.y && max(a.y, b.y) >= Y0 && min(a.y, b.y) <= Y1) ar.push_back({a.x, a.y, b.x, b.y}); }
    vector<float> c(X1 - X0); vector<pair<double, int>> xs;
    for (int y = Y0; y < Y1; y++) {
        int m0 = X1, m1 = X0; for (int sub = 0; sub < 2; sub++) { const double Y = y + .25 + .5 * sub; xs.clear(); for (auto& e : ar) if ((e.ay <= Y) != (e.by <= Y)) xs.push_back({e.ax + (Y - e.ay) * (e.bx - e.ax) / (e.by - e.ay), e.ay < e.by ? 1 : -1}); sort(xs.begin(), xs.end()); int wn = 0;
            for (size_t i = 0; i + 1 < xs.size(); i++) { wn += xs[i].second; if (!wn) continue; const double a = max(xs[i].first, (double)X0), b = min(xs[i + 1].first, (double)X1); if (b <= a) continue; const int i0 = (int)a, i1 = min(X1 - 1, (int)b); m0 = min(m0, i0); m1 = max(m1, i1 + 1); for (int x = i0; x <= i1; x++) c[x - X0] += .5f * (float)max(0., min(b, x + 1.) - max(a, (double)x)); } }
        for (int x = m0; x < m1; x++) { float k = min(1.f, c[x - X0]); c[x - X0] = 0; if (k <= .002f) continue; C q = s(((x + .5) / SS - tf.ox) / tf.k / tf.ax, ((y + .5) / SS - tf.oy) / tf.k / tf.ay); k *= q.a; C& d = img[(size_t)y * W + x];
            if (md == NORMAL) { d.a += (1 - d.a) * k; d.r += (q.r - d.r) * k; d.g += (q.g - d.g) * k; d.b += (q.b - d.b) * k; } else if (md == SOMA) { d.r += q.r * k * (1 - d.r * .55f); d.g += q.g * k * (1 - d.g * .55f); d.b += q.b * k * (1 - d.b * .55f); } else { d.r *= 1 + (q.r - 1) * k; d.g *= 1 + (q.g - 1) * k; d.b *= 1 + (q.b - 1) * k; } }
    }
}

struct Mundo {
    double graus = 0, anda = 0, pessoaK = .62, chaoY = 1540, dist = 3.3, altCam = 1.45, tempo = 0;  // graus: angulo da pessoa na camera; anda: metros ja andados; pessoaK: escala dela na tela; dist: metros ate a camera
    double sx = .56, sy = -.70, sz = .44;  // sol: para onde a luz vai, visto da camera (direita, cima, fundo). Vem da esquerda, como a luz do personagem.
    double sen() const { return sin(graus * PI / 180); } double cs() const { return cos(graus * PI / 180); }
    double foco() const { return pessoaK * METRO * dist; } double horizonte() const { return chaoY - altCam * pessoaK * METRO; }
    double camS() const { return anda + dist * cs(); } double camL() const { return dist * sen(); }
    V3 sol() const { return {-sen() * sx - cs() * sz, cs() * sx - sen() * sz, sy}; }  // o mesmo sol em coordenadas da rua
    double fundo(V3 p) const { return dist - (p.s - anda) * cs() - p.l * sen(); }
    double lado(V3 p) const { return -(p.s - anda) * sen() + p.l * cs(); }
    P tela(V3 p) const { const double z = max(.05, fundo(p)); return {540 + foco() * lado(p) / z, horizonte() - foco() * (p.h - altCam) / z}; }
    double metro(V3 p) const { return foco() / max(.05, fundo(p)); }  // pixels por metro ali
    Ln poli(const Face& f, double perto = .3) const { Face r; for (size_t i = 0; i < f.size(); i++) { V3 a = f[i], b = f[(i + 1) % f.size()]; double za = fundo(a) - perto, zb = fundo(b) - perto; if (za >= 0) r.push_back(a); if ((za >= 0) != (zb >= 0)) r.push_back(a + (b + a * -1) * (za / (za - zb))); } Ln l; for (auto& p : r) l.push_back(tela(p)); return l; }
    Path face(const Face& f) const { Ln l = poli(f); return l.size() < 3 ? Path{} : Path{mesmoSentido(l)}; }
    // ponto do chao (h = 0) debaixo de um pixel da cena
    bool chao(double x, double y, double& s, double& l, double& z) const { const double d = y - horizonte(); if (d < .5) return false; z = foco() * altCam / d; const double X = (x - 540) * z / foco(), t = dist - z; s = anda - X * sen() + t * cs(); l = X * cs() + t * sen(); return true; }
    // ponto de uma parede paralela a rua, em l = lw
    void parede(double x, double y, double lw, double& s, double& h, double& z) const { const double xr = (x - 540) / foco(); double d = xr * cs() - sen(); if (fabs(d) < 1e-6) d = 1e-6; z = (lw - dist * sen()) / d; s = anda - xr * z * sen() + (dist - z) * cs(); h = altCam - (y - horizonte()) / foco() * z; }
    double ilumina(V3 n) const { V3 d = sol(); return max(0., -(n.s * d.s + n.l * d.l + n.h * d.h)); }  // 0 = na sombra
    C longe(C c, double z) const { return mix(c, hex(0xE9E4D6), sm(12, 95, z) * .72); }
    C cor3(C c, V3 n, double z) const { const double i = ilumina(n); return longe(mix(mix(c, hex(0x2E2A5C), .46), mix(c, hex(0xFFE9BE), .10), sm(0, .42, i)), z); }
    // sombras: onde a luz que passa por um ponto encontra o chao ou uma parede
    V3 noChao(V3 p) const { V3 d = sol(); return p + d * (p.h / -d.h); }
    bool naParede(V3 p, double lw, V3& r) const { V3 d = sol(); if (fabs(d.l) < 1e-4) return false; double t = (lw - p.l) / d.l; if (t < 0) return false; r = p + d * t; return true; }
    Face disco(V3 c, double r, int n = 14) const { V3 d = sol(); double m = sqrt(d.s * d.s + d.l * d.l + d.h * d.h); d = d * (1 / m); double q = hypot(d.s, d.l); V3 u{-d.l / q, d.s / q, 0}, w{-d.h * d.s / q, -d.h * d.l / q, q}; Face f; for (int i = 0; i < n; i++) f.push_back(c + u * (r * cos(2 * PI * i / n)) + w * (r * sin(2 * PI * i / n))); return f; }  // contorno de uma esfera visto do sol
};
inline Face corta(const Face& f, const function<double(V3)>& dentro) { Face r; for (size_t i = 0; i < f.size(); i++) { V3 a = f[i], b = f[(i + 1) % f.size()]; double x = dentro(a), y = dentro(b); if (x >= 0) r.push_back(a); if ((x >= 0) != (y >= 0)) r.push_back(a + (b + a * -1) * (x / (x - y))); } return r; }
// Todas as sombras projetadas entram aqui e sao pintadas de uma vez: onde duas se cruzam, nao escurece em dobro.
struct Sombras {
    const Mundo& m; Path chao, parede; double lw = 0; bool temParede = false; int ladoParede = 1; vector<pair<V3, double>> copas;
    void cai(const Face& f) {  // f: pontos no ar, contorno convexo
        Ln c; for (auto& p : f) { V3 q = m.noChao(p); c.push_back({q.s, q.l}); } c = casca(c); Face g; for (P p : c) g.push_back({p.x, p.y, 0}); if (temParede) g = corta(g, [&](V3 p) { return (lw - p.l) * ladoParede; }); if (g.size() > 2) { Path r = m.face(g); junta(chao, r); }
        if (temParede) { Ln w; for (auto& p : f) { V3 q; if (!m.naParede(p, lw, q)) return; w.push_back({q.s, q.h}); } w = casca(w); Face k; for (P p : w) k.push_back({p.x, lw, p.y}); k = corta(k, [](V3 p) { return p.h; }); if (k.size() > 2) junta(parede, m.face(k)); }
    }
    void bola(V3 c, double r) { cai(m.disco(c, r)); }
    void tubo(V3 a, V3 b, double ra, double rb) { Face f = m.disco(a, ra, 10), g = m.disco(b, rb, 10); f.insert(f.end(), g.begin(), g.end()); cai(f); }
};
const C SOMBRA = hex(0x7A74A8);  // cor que multiplica o que esta na sombra
