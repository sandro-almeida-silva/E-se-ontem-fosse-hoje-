// Acha na voz gravada o instante de cada palavra, comparando com uma fala guia que tem os instantes conhecidos.
// Primeiro alinha a narracao inteira (de 10 em 10 ms) para achar cada frase; depois alinha frase por frase (de 5 em 5 ms).
// uso: alinha pasta     le voz16.wav, frases.txt, marcas.txt e guia0.wav, guia1.wav...  escreve "palavra@segundo", uma frase por linha
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <vector>
using namespace std; using V = vector<double>; const double PI = 3.14159265358979; const int W = 400, N = 512, B = 26; const double TX = 16000;

static V leWav(const string& f) { ifstream i(f, ios::binary); string s((istreambuf_iterator<char>(i)), {}); V x; size_t p = s.find("data"); if (p == string::npos) return x; for (p += 8; p + 1 < s.size(); p += 2) x.push_back(*(const short*)&s[p] / 32768.); return x; }
static double mel(double f) { return 2595 * log10(1 + f / 700); }

// timbre do som a cada "salto" amostras (13 numeros mais a variacao deles), sem depender do volume nem do microfone
struct Som { vector<V> t; V en; };
static Som timbre(const V& x, int salto) {
    Som r; const double lo = mel(100), hi = mel(7000);
    for (size_t a = 0; a + W <= x.size(); a += salto) {
        vector<complex<double>> z(N); double e = 0; for (int i = 0; i < W; i++) { e += x[a + i] * x[a + i]; z[i] = (x[a + i] - .97 * (a + i ? x[a + i - 1] : 0)) * (.54 - .46 * cos(2 * PI * i / (W - 1))); }
        for (int i = 1, j = 0; i < N; i++) { int b = N >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) swap(z[i], z[j]); }
        for (int l = 2; l <= N; l <<= 1) { const auto w = polar(1., -2 * PI / l); for (int i = 0; i < N; i += l) { complex<double> q = 1; for (int k = 0; k < l / 2; k++) { auto u = z[i + k], v = z[i + k + l / 2] * q; z[i + k] = u + v; z[i + k + l / 2] = u - v; q *= w; } } }
        V m(B), c; for (int k = 1; k < N / 2; k++) { const double q = (mel(k * TX / N) - lo) / (hi - lo) * (B + 1); if (q < 0) continue; const int b = (int)q; const double f = q - b, p = norm(z[k]); if (b >= 1 && b <= B) m[b - 1] += p * (1 - f); if (b + 1 <= B) m[b] += p * f; }
        for (int k = 1; k <= 12; k++) { double s = 0; for (int b = 0; b < B; b++) s += log(m[b] + 1e-7) * cos(PI * k * (b + .5) / B); c.push_back(s / 6); }
        const double le = 10 * log10(e / W + 1e-9); r.en.push_back(le); c.push_back(max(-60., le) / 8); r.t.push_back(c);
    }
    const int n = (int)r.t.size(); V me(13), dp(13); int q = 0; for (int i = 0; i < n; i++) if (r.en[i] > -45) { q++; for (int k = 0; k < 13; k++) me[k] += r.t[i][k]; } for (auto& v : me) v /= max(1, q);
    for (int i = 0; i < n; i++) if (r.en[i] > -45) for (int k = 0; k < 13; k++) dp[k] += pow(r.t[i][k] - me[k], 2); for (auto& v : dp) v = sqrt(v / max(1, q)) + 1e-6;
    for (auto& v : r.t) for (int k = 0; k < 13; k++) v[k] = (v[k] - me[k]) / dp[k];
    const auto s = r.t; const int viz = 320 / salto; for (int i = 0; i < n; i++) for (int k = 0; k < 13; k++) r.t[i].push_back(1.2 * (s[min(n - 1, i + viz)][k] - s[max(0, i - viz)][k])); return r;
}
// para cada instante da guia, o primeiro instante correspondente da voz
static vector<int> casa(const Som& a, int a0, int a1, const Som& b, int b0, int b1) {
    const int n = a1 - a0 + 1, k = b1 - b0 + 1; vector<float> ant(k, 1e18f), at(k); vector<unsigned char> R((size_t)n * k);
    for (int i = 0; i < n; i++) { const float pa = a.en[a0 + i] < -42 ? 0 : 1; for (int j = 0; j < k; j++) {
        double z = 0; for (int c = 0; c < 26; c++) z += pow(a.t[a0 + i][c] - b.t[b0 + j][c], 2); const float c = (float)sqrt(z), pb = b.en[b0 + j] < -42 ? 0 : 1; float m = 1e18f; unsigned char r = 0;
        if (!i && !j) m = c; else { if (i && j) m = ant[j - 1] + c; if (i && ant[j] + c * .7f + pa < m) { m = ant[j] + c * .7f + pa; r = 1; } if (j && at[j - 1] + c * .7f + pb < m) { m = at[j - 1] + c * .7f + pb; r = 2; } } at[j] = m; R[(size_t)i * k + j] = r; } swap(ant, at); }
    vector<int> ini(k, 1 << 30); int i = n - 1, j = k - 1; for (;;) { ini[j] = min(ini[j], i); if (!i && !j) break; const int r = R[(size_t)i * k + j]; if (r != 2) i--; if (r != 1) j--; } return ini;
}
static pair<int, int> aparado(const V& e) { int p = 0, q = (int)e.size() - 1; while (p < q && e[p] < -42) p++; while (q > p && e[q] < -42) q--; return {p, q}; }

int main(int argc, char** argv) {
    if (argc < 2) return 2; const string d = string(argv[1]) + "/"; const V voz = leWav(d + "voz16.wav"); if (voz.empty()) { fprintf(stderr, "nao abri voz16.wav\n"); return 1; }
    vector<string> fr, mk; { ifstream F(d + "frases.txt"), M(d + "marcas.txt"); string l, m; while (getline(F, l) && getline(M, m)) { if (!l.empty() && l.back() == '\r') l.pop_back(); fr.push_back(l); mk.push_back(m); } }
    // 1. a narracao inteira: frases guia emendadas com um silencio curto
    V tudo; vector<pair<size_t, size_t>> onde; for (size_t i = 0; i < fr.size(); i++) { V g = leWav(d + "guia" + to_string(i) + ".wav"); if (g.empty()) { fprintf(stderr, "falta guia%d.wav\n", (int)i); return 1; } const Som s = timbre(g, 80); auto [p, q] = aparado(s.en); g = V(g.begin() + p * 80, g.begin() + min(g.size(), (size_t)q * 80 + W)); onde.push_back({tudo.size(), tudo.size() + g.size()}); tudo.insert(tudo.end(), g.begin(), g.end()); tudo.insert(tudo.end(), 3200, 0.); }
    const Som A = timbre(voz, 160), G = timbre(tudo, 160); auto [a0, a1] = aparado(A.en); auto [g0, g1] = aparado(G.en); const vector<int> ini = casa(A, a0, a1, G, g0, g1);
    auto naVoz = [&](size_t am) { return a0 + ini[clamp((int)(am / 160) - g0, 0, (int)ini.size() - 1)]; };
    vector<int> lim{0}; for (size_t i = 0; i + 1 < fr.size(); i++) { const int p = naVoz(onde[i].second), q = naVoz(onde[i + 1].first); int melhor = (p + q) / 2; for (int k = max(0, p - 12); k <= min((int)A.en.size() - 1, q + 12); k++) if (A.en[k] < A.en[melhor] - .01) melhor = k; lim.push_back(max(melhor, lim.back() + 1)); } lim.push_back((int)A.en.size());  // divisa: o ponto mais quieto perto da emenda
    // 2. frase por frase
    for (size_t f = 0; f < fr.size(); f++) {
        const size_t de = (size_t)lim[f] * 160, ate = min(voz.size(), (size_t)lim[f + 1] * 160 + W); const Som a = timbre(V(voz.begin() + de, voz.begin() + ate), 80), b = timbre(leWav(d + "guia" + to_string(f) + ".wav"), 80); auto [p0, p1] = aparado(a.en); auto [q0, q1] = aparado(b.en); const vector<int> t = casa(a, p0, p1, b, q0, q1);
        map<int, double> m; { stringstream S(mk[f]); string q; while (S >> q) { int c; double v; if (sscanf(q.c_str(), "%d@%lf", &c, &v) == 2 && !m.count(c)) m[c] = v; } }
        string pal; int letra = 0, com = 0; const string& s = fr[f]; for (size_t p = 0; p <= s.size(); p++) { if (p < s.size() && s[p] != ' ') { if (((unsigned char)s[p] & 0xC0) != 0x80) letra++; pal += s[p]; continue; } if (!pal.empty()) { const double seg = m.count(com) ? de / TX + (p0 + t[clamp((int)(m[com] * 200) - q0, 0, (int)t.size() - 1)]) * .005 + .0125 : -1; printf("%s@%.3f ", pal.c_str(), seg); } pal.clear(); letra++; com = letra; } puts("");
    }
}
