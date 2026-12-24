// Rua de bairro em escala real. Calcada com arvores e postes, asfalto, carros parados e casas dos dois lados.
// Nada aqui e menor do que deveria: porta 2,2 m, casa 3,7 a 15 m, arvore 6 a 7 m, poste 8 m, pessoa 1,75 m.
#pragma once
#include "../personagens/gestos.h"
#include "../objetos/arvore.h"
#include "../objetos/carro.h"
#include "../objetos/casa.h"
#include "../objetos/poste.h"

struct RuaReal { int lado = 1; };  // de que lado (l) ficam as casas da calcada da pessoa; do outro lado passa a rua
const double PERTO = 2.35, MEIOFIO = -1.55, OUTRO = -8.6, FRENTE = -11.2, LOTE = 7.4;  // medidas a partir da pessoa; negativo = para o lado da rua

inline void ceuReal(const Mundo& m) {
    const double y0 = m.horizonte(), g = m.graus * .02; pinta(ret(-600, -700, 2280, y0 + 720), [=](double x, double y) { C c = mix(hex(0x5FA9D6), hex(0xF6E9CC), pow(clamp((y + 300) / (y0 + 300), 0., 1.), 1.5)); const double n = fbm(x / 330 + g * 9 + m.tempo * .012, y / 120 + 3, 5), k = sm(.52, .74, n); return mix(c, mix(hex(0xE4DEE6), hex(0xFFFFFF), sm(.5, .8, fbm(x / 330 + g * 9 + m.tempo * .012 + .05, y / 120 + 3.16, 5) + .1)), k * .85 * sm(y0, y0 - 260, y)); });
    for (int k = 0; k < 2; k++) { Ln l{{-600, y0 + 4}}; for (int i = 0; i <= 80; i++) { double x = -600 + 28.5 * i; l.push_back({x, y0 - (k ? 26 : 60) - (k ? 60 : 130) * noise(x / (k ? 210. : 330.) + m.graus * .07 + k * 9, 1, 7)}); } l.push_back({1680, y0 + 4}); pinta({l}, cor(k ? hex(0xA9C3A8) : hex(0xB9CBD4))); }
}
inline void chaoReal(const Mundo& m, int lado) {
    pinta(ret(-600, m.horizonte() + 1, 2280, 2600 - m.horizonte()), [&m, lado](double x, double y) {
        double s, l, z; if (!m.chao(x, y, s, l, z)) return hex(0xE9E4D6); const double a = l * lado, f = 1 - sm(7, 26, z); auto linhaA = [&](double v, double passo, double w) { double u = v / passo; u = fabs(u - floor(u + .5)) * passo; return 1 - sm(w, w + .004 * z, u); }; C c;
        if (a > MEIOFIO || (a < OUTRO && a > FRENTE - 3)) { const int i = (int)floor(s / .6), j = (int)floor(a / .6); c = mix(hex(0xE3D2BA), hex(0xC9B49C), .75 * hsh(i, j, 3) * f + .3 * noise(s * .7, a * .7, 2)); if (z < 9) c = mix(c, hex(0x9A8272), .22 * sm(.62, .8, noise(s * 23, a * 23, 4)) * (1 - sm(5, 9, z))); c = mix(c, hex(0x8E7A6C), .75 * f * max(linhaA(s, .6, .008), linhaA(a, .6, .008))); const double b = a > MEIOFIO ? a - MEIOFIO : OUTRO - a; if (b < .17) c = mix(hex(0xD8D2CA), hex(0x8E8480), .7 * linhaA(s, 1., .012) * f); if (a > PERTO - .5) c = mix(c, hex(0x5A4A5A), .35 * sm(PERTO - .5, PERTO, a)); }
        else { c = mix(hex(0x77717C), hex(0x625D6A), noise(s * .5, a * .9, 8)); if (z < 16) c = mix(c, hex(0x9A94A0), .3 * sm(.6, .85, noise(s * 30, a * 30, 9)) * (1 - sm(7, 16, z))); if (a > MEIOFIO - .32 || a < OUTRO + .32) c = mix(c, hex(0x3E3A48), .4); if (fabs(a + 5.1) < .07 && s / 4 - floor(s / 4) < .5) c = mix(c, hex(0xF4E3A8), .9); }
        return m.longe(c, z);
    });
}
inline V3 capsula3(const P3& p, double s) { return {s + p.f / METRO, p.l / METRO, p.alto / METRO}; }
inline void sombraPessoa(Sombras& s, const Passo& p, double onde, const Maos& g = {}) {  // a sombra anda junto: sai do mesmo esqueleto do desenho
    auto v = [&](P3 a) { return capsula3(a, onde); }; const double u = 1 / METRO; for (const Perna* k : {&p.pE, &p.pD}) { s.tubo(v(k->quadril), v(k->joelho), 46 * u, 40 * u); s.tubo(v(k->joelho), v(k->pe), 40 * u, 30 * u); P3 t = k->pe; const double a = k->ponta * PI / 180; s.tubo(v({t.f - 20, t.l, max(14., t.alto - 38)}), v({t.f + 85 * cos(a), t.l, max(12., t.alto - 40 + 85 * sin(a))}), 24 * u, 18 * u); }
    for (const Braco3* k : {&p.bE, &p.bD}) { s.tubo(v(k->ombro), v(k->cotovelo), 32 * u, 27 * u); s.tubo(v(k->cotovelo), v(k->mao), 27 * u, 20 * u); const GestoMao& q = k == &p.bE ? g.esquerda : g.direita; const EixosMao e = eixosMao(*k, dedosDe(q).giro); s.tubo(v(k->mao), v(k->mao + e.u * (q.tipo == TCHAU || q.tipo == LIVRE || q.tipo == OFERECER ? 68 : 40)), 25 * u, 17 * u); if (q.tipo == SACOLA && q.quanto > .5) { const P3 c = k->mao + e.u * 47; Face cx; for (double f : {-52., 52.}) for (double l : {-22., 22.}) for (double h : {-60., -168.}) cx.push_back(v({c.f + f, c.l + l, c.alto + h})); s.cai(cx); } }
    Face t; for (auto q : {P3{0, 105, 1726 - 962}, P3{0, -105, 1726 - 962}, P3{0, 80, 440}, P3{0, -80, 440}}) { Face d = s.m.disco(v(q), 60 * u, 10); t.insert(t.end(), d.begin(), d.end()); } s.cai(t); s.tubo(v({0, 0, 800}), v({0, 0, 920}), 40 * u, 60 * u); s.tubo(v({0, 0, 1040}), v({0, 0, 1210}), 135 * u, 150 * u);
}
// Desenha a rua inteira. Devolve as copas perto da pessoa, para a sombra delas tambem passar por cima dela.
inline vector<pair<V3, double>> ruaReal(const Mundo& m, const RuaReal& r, const Passo* pessoa = nullptr, const Maos& maos = {}) {
    Em em({0, 0}, {0, 0}); const int L = r.lado; auto ll = [&](double a) { return a * L; }; Sombras sb{m}; const bool perto = (PERTO - m.camL() * L) > .7; if (perto) { sb.lw = ll(PERTO); sb.temParede = true; sb.ladoParede = L; }
    const bool livre = perto && fabs(m.sen()) > .4; const double arvL = livre ? min(MEIOFIO + .55, m.camL() * L - 1.3) : MEIOFIO + .55;  /* camera do lado da rua: as arvores ficam atras dela, so a sombra aparece */
    const double cS = m.camS(); const int alc = 13; const int i0 = (int)floor(cS / LOTE); vector<Casa> cs; vector<Arvore> ar; vector<V3> po; vector<Carro> ca;
    for (int i = i0 - alc; i <= i0 + alc; i++) { auto tp = [&](int k, bool longe) { const double h = hsh(i, k, 41); return longe ? (h < .22 ? TERREA : h < .52 ? SOBRADO : h < .8 ? LOJA : PREDIO) : (h < .25 ? TERREA : h < .5 ? SOBRADO : LOJA); }; if (perto) cs.push_back({i * LOTE, LOTE, ll(PERTO), -L, tp(1, false), i * 2 + 1000}); cs.push_back({i * LOTE + 2, LOTE, ll(FRENTE), L, tp(2, true), i * 2 + 1001}); ar.push_back({{i * LOTE + 1.2, ll(arvL), 0}, i * 2 + 300}); if (i % 2 == 0) ar.push_back({{i * LOTE + 4.6, ll(OUTRO - .6), 0}, i * 2 + 301}); }
    for (int i = i0 / 3 - 5; i <= i0 / 3 + 5; i++) po.push_back({i * LOTE * 3 + 4.9, ll(livre ? arvL - .4 : MEIOFIO + .3), 0}); for (int i = i0 - alc; i <= i0 + alc; i++) { const C cc[6] = {hex(0xC8472F), hex(0xE9E4DA), hex(0x3F6FA8), hex(0x8C8A94), hex(0xE2A02E), hex(0x2F6B5B)}; if (hsh(i, 51) > .45) ca.push_back({i * LOTE + 5, ll(OUTRO + 1.15), cc[(int)(hsh(i, 52) * 5.99)], -1}); if (!livre && hsh(i, 53) > .62) ca.push_back({i * LOTE + 4.4, ll(MEIOFIO - 1.2), cc[(int)(hsh(i, 54) * 5.99)], 1}); }
    ceuReal(m); chaoReal(m, L);
    for (auto& c : cs) if (c.normal == L) sombraCasa(sb, c); for (auto& a : ar) if (fabs(a.p.s - cS) < 45) sombraArvore(sb, a, m.tempo); for (V3 p : po) sombraPoste(sb, p); for (auto& c : ca) if (fabs(c.s - cS) < 45) sombraCarro(sb, c); if (pessoa) sombraPessoa(sb, *pessoa, m.anda, maos);
    if (!sb.chao.empty()) pinta(sb.chao, cor(SOMBRA), MULT);
    sort(cs.begin(), cs.end(), [&](const Casa& a, const Casa& b) { return fabs(a.s0 + LOTE / 2 - cS) > fabs(b.s0 + LOTE / 2 - cS); }); for (auto& c : cs) if (c.normal == L) casa(m, c); struct Ob { double z; function<void()> f; }; vector<Ob> ob;
    for (auto& a : ar) if (a.p.l * L < OUTRO) ob.push_back({m.fundo(a.p), [&m, a] { arvore(m, a, m.tempo); }}); for (auto& c : ca) ob.push_back({m.fundo({c.s, c.l, 0}), [&m, c] { carro(m, c); }}); auto solta = [&]() { sort(ob.begin(), ob.end(), [](const Ob& a, const Ob& b) { return a.z > b.z; }); for (auto& o : ob) o.f(); ob.clear(); };
    if (perto) { for (auto& c : cs) if (c.normal == -L) casa(m, c); if (!sb.parede.empty()) pinta(sb.parede, cor(hex(0x958FBE)), MULT); }
    for (size_t i = 0; i + 1 < po.size(); i++) if (m.fundo(po[i]) < 90 || m.fundo(po[i + 1]) < 90) fios(m, po[i], po[i + 1]);
    for (auto& a : ar) if (a.p.l * L > OUTRO) ob.push_back({m.fundo(a.p), [&m, a] { arvore(m, a, m.tempo); }}); for (V3 p : po) ob.push_back({m.fundo(p), [&m, p, L] { poste(m, p, -L); }}); solta();
    vector<pair<V3, double>> pt; for (auto& c : sb.copas) if (fabs(c.first.s - m.anda) < 9 && c.first.l * L > OUTRO) pt.push_back(c); return pt;
}
// Sombra das copas sobre a pessoa: antes = copia da tela sem ela. So muda os pixels que ela ocupa.
inline void sombraNaPessoa(const Mundo& m, const vector<C>& antes, const vector<pair<V3, double>>& copas) {
    if (copas.empty()) return; const V3 d = m.sol(); const double k = sqrt(d.s * d.s + d.l * d.l + d.h * d.h); const double f = m.foco() / m.dist;
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { C& q = img[(size_t)y * W + x]; const C& o = antes[(size_t)y * W + x]; if (q.r == o.r && q.g == o.g && q.b == o.b) continue; const double X = (((x + .5) / SS - base.ox) / base.k - 540) / f, h = m.altCam - (((y + .5) / SS - base.oy) / base.k - TOPO - m.horizonte()) / f; const V3 p{m.anda - X * m.sen(), X * m.cs(), h}; double s = 0;
        for (auto& c : copas) { V3 v = c.first + p * -1; const double t = -(v.s * d.s + v.l * d.l + v.h * d.h) / k; if (t < 0) continue; const double r2 = v.s * v.s + v.l * v.l + v.h * v.h - t * t; s = max(s, 1 - sm(c.second * .9, c.second * 1.06, sqrt(max(0., r2)))); }
        if (s > 0) { const float e = (float)s * .42f; q.r *= 1 + (SOMBRA.r - 1) * e; q.g *= 1 + (SOMBRA.g - 1) * e; q.b *= 1 + (SOMBRA.b - 1) * e; } }
}
