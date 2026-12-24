// Montagem: junta as cenas no tempo da voz, faz as passagens, poe a legenda e atende os modos de uso. Incluido no FIM do historia.cpp.
#pragma once
namespace m3 {
const double LEGENDA_Y = TELA_L > TELA_A ? 1390 : 1498;  // linha de base: 78% da altura em pe, 90% deitado
vector<Cena> prontas() {
    vector<Cena> v = cenas();
    for (size_t i = 0; i < v.size(); i++) { v[i].ini = i ? floor((PALAVRA_INI[v[i].palavra] - .03) * FPS) / FPS : 0; if (i) v[i - 1].fim = v[i].ini; } v.back().fim = FIM; return v;
}
static void legenda(double T0) { const auto& l = legendas(); for (size_t g = 0; g < l.size(); g++) { auto q = [](double s) { return floor((s - .03) * FPS + 1e-6) / FPS - 1e-4; }; const double a = q(l[g][0].ini), b = min(g + 1 < l.size() ? q(l[g + 1][0].ini) : 1e9, l[g].back().fim + .28); if (T0 < a || T0 >= b) continue; vector<wstring> p; size_t letras = 0; for (auto& x : l[g]) letras += x.txt.size() + 1; int at = 0; for (size_t i = 0; i < l[g].size(); i++) { p.push_back(l[g][i].txt); if (T0 >= l[g][i].ini - .03) at = (int)i; } tf = base = Transf{}; Camera k({540, 960, 1}); legendaFalada(p, at, LEGENDA_Y, (letras > 13 ? .85 : 1) * (.86 + .14 * mola((T0 - a) * 1.5 + .03))); tf = base = Transf{}; return; } }
inline double MAO = 1;  // 0: tripe; 1: camera no ombro, bem leve
static void pintaCena(const vector<Cena>& cs, int i, double t) {
    const Cena& c = cs[i]; INI = c.ini; traco = .55; const double D = c.fim - c.ini; mu = Mundo{}; Cam3 k = c.f(t, D); const double S = .15; auto gira = [&](double a, double dx, double dy) { V d = k.alvo - k.pos; d = giraEm(d, {0, 1, 0}, -a * dx); d = giraEm(d, cruz(d, {0, 1, 0}), a * dy); k.alvo = k.pos + d; }; const double GRA = .75, px = 1500;
    if (c.sai == CHICOTE && t > D - S) { const double u = (t - (D - S)) / S; gira(GRA * u * u * u, c.dx, c.dy); k.borra = {k.borra.x + c.dx * px * GRA * .33 * u * u, k.borra.y + c.dy * px * GRA * .33 * u * u}; } if (i && cs[i - 1].sai == CHICOTE && t < S) { const double u = 1 - t / S; gira(-GRA * u * u * u, cs[i - 1].dx, cs[i - 1].dy); k.borra = {k.borra.x + cs[i - 1].dx * px * GRA * .33 * u * u, k.borra.y + cs[i - 1].dy * px * GRA * .33 * u * u}; }
    const double tm = c.ini + t, dl = len(k.alvo - k.pos); { const V d = uni(k.alvo - k.pos), r = uni(cruz(d, fabs(d.y) > .99 ? V{0, 0, 1} : V{0, 1, 0})), u = cruz(r, d); const double b = .0022 * dl * MAO; k.alvo += r * (float)(b * (sin(tm * 1.7) + .6 * sin(tm * 2.9 + 1) + .25 * sin(tm * 6.1))) + u * (float)(b * (sin(tm * 2.1 + 2) + .5 * sin(tm * 3.7))); }  // peso de camera de verdade
    const double SP = .21; auto passa = [&](Passa p, double q) { if (p == VULTO) mu.vulto = (float)q; if (p == CLARAO) mu.clarao = (float)(1 - fabs(q)); if (p == FOCO) mu.desfoca = (float)sm(0, 1, 1 - fabs(q)); };  // q: -1 comeca, 0 corte, 1 acabou
    if (t > D - SP) passa(c.sai, min(-.02, (t + .5 / FPS - D) / SP)); if (i && t < SP) passa(cs[i - 1].sai, max(.02, t / SP));
    if (mu.vulto && (i && t < SP ? cs[i - 1].dx : c.dx) < 0) mu.vulto = -mu.vulto;
    mu.t = tm; revelaLuz(k); float e = 1; if (c.sai == ESCURO) e = (float)(1 - sm(D - .15, D, t + 1. / FPS)); if (i && cs[i - 1].sai == ESCURO) e *= (float)sm(-.05, .15, t); if (e < 1) for (auto& q : img) { q.r *= e; q.g *= e; q.b *= e; }
}
static void desenha(const vector<Cena>& cs, int i, double t) {
    const Cena& c = cs[i]; const double D = c.fim - c.ini, F = .15; pintaCena(cs, i, t); double k = 0; int o = -1; if (c.sai == FUSAO && t > D - F) { k = .5 * (t - (D - F)) / F; o = i + 1; } if (i && cs[i - 1].sai == FUSAO && t < F) { k = .5 * (1 - t / F); o = i - 1; }
    if (o >= 0 && k > .02) { const vector<C> a = img; pintaCena(cs, o, c.ini + t - cs[o].ini); for (size_t j = 0; j < img.size(); j++) { const float q = (float)k; img[j] = {a[j].r + (img[j].r - a[j].r) * q, a[j].g + (img[j].g - a[j].g) * q, a[j].b + (img[j].b - a[j].b) * q, 1}; } } legenda(c.ini + t);
}
int roda(int n, char** a) {
    const vector<Cena> cs = prontas(); const string modo = n > 1 ? a[1] : "";
    if (modo == "medir") { for (size_t i = 0; i < cs.size(); i++) printf("%d %d %.3f\n", (int)i + 1, (int)lround((cs[i].fim - cs[i].ini) * FPS), cs[i].ini); return 0; }
    if (modo == "colide") { const int p = atoi(a[2]), tot = atoi(a[3]); int ruim = 0, n0 = 0; for (size_t i = 0; i < cs.size(); i++) for (int f = 0; f < (int)lround((cs[i].fim - cs[i].ini) * FPS); f++) if (n0++ % tot == p) { INI = cs[i].ini; mu = Mundo{}; const Cam3 k = cs[i].f(f / (double)FPS, cs[i].fim - cs[i].ini); const V ds[5] = {{.01f, 1, .02f}, {.02f, -1, .01f}, uni(k.alvo - k.pos), {1, .03f, .02f}, {-1, .02f, .03f}}; int dentro = 0; float perto = 9; Raios& R = ra(); R.monta(); for (V d : ds) { d = uni(d); RTCRayHit h; if (!R.toca(k.pos, d, 0, 1e4f, 1, h)) continue; const Toque q = abreToque(h, k.pos, d); const Item& it = mu.it[q.it]; perto = min(perto, q.z); dentro += !it.k.folha && it.m->t.size() > 60 && dot(nor(it.mt, q.ln), d) > 0; } if (dentro >= 3 || perto < .012f) { ruim++; printf("cena %d t %.2f: costas %d perto %.3f\n", (int)i + 1, f / (double)FPS, dentro, perto); } } return ruim > 0; }
    if (modo == "quadro" && n > 3) { const double X = atof(a[3]); for (int i = 0; i < (int)cs.size(); i++) if (X >= cs[i].ini - 1e-6 && X < cs[i].fim - 1e-6) { desenha(cs, i, X - cs[i].ini); return !salvarPPM(a[2]); } return 1; }
    if (modo == "amostra") { const int p = atoi(a[3]), tot = atoi(a[4]), passo = atoi(a[5]); int k = 0; for (int i = 0; i < (int)cs.size(); i++) for (int f = 2; f < (int)lround((cs[i].fim - cs[i].ini) * FPS); f += passo) if (k++ % tot == p) { desenha(cs, i, f / (double)FPS); char o[400]; snprintf(o, 400, "%s/a%02d-%03d.ppm", a[2], i + 1, f); if (!salvarPPM(o)) return 1; } return 0; }  // folha de conferencia
    if (modo == "vitrine") { mu = Mundo{}; luzDia(); chao(60, 60, reb()); for (int i = 3; i < n; i++) { V lo{9e9f, 9e9f, 9e9f}, hi = lo * -1; for (auto& q : modelo(a[i])) for (V p : q.m->p) { p += q.lugar; lo = {min(lo.x, p.x), min(lo.y, p.y), min(lo.z, p.z)}; hi = {max(hi.x, p.x), max(hi.y, p.y), max(hi.z, p.z)}; } printf("%d %s x %.2f..%.2f y %.2f..%.2f z %.2f..%.2f\n", i - 3, a[i], lo.x, hi.x, lo.y, hi.y, lo.z, hi.z); const V d = hi - lo; const double e = .85 / max({d.x, d.y, d.z}); poeModelo(a[i], T(((i - 3) % 6 - 2.5) * 1.0, 0, ((i - 3) / 6 - 4) * 1.25) * Ry(.35) * Esc(e) * T(-(lo.x + hi.x) / 2, -lo.y, -(lo.z + hi.z) / 2)); } revelaLuz({v3(0, 11, 9.5), v3(0, 0, .1), 46}); return !salvarPPM(a[2]); }  // confere modelos: medidas e aparencia
    if (modo == "cena" && n > 5) { const int i = atoi(a[3]) - 1; return gravaVideo(a[2], (int)lround((cs[i].fim - cs[i].ini) * FPS), atoi(a[4]), atoi(a[5]), [&](int f) { desenha(cs, i, f / (double)FPS); }, FPS, TELA_MENOR < 1080 ? "-preset veryfast -crf 18" : "-preset medium -crf 15"); }
    return 2;
}
}  // namespace m3
int main(int n, char** a) { return m3::roda(n, a); }
