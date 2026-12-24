// O vendedor caminhando, filmado de varios angulos. uso: caminhada medir | prova pasta parte total | video saida.mp4 parte total
#include "../biblioteca.h"
#include "../nucleo/video.h"

struct Tomada { const wchar_t* nome; double graus; int lado, traje, feicao; TrilhaCamera cam; double dist = 3.4, inicio = 60; int direita = LIVRE; double de = 0; int esquerda = LIVRE; };  // lado: de que lado ficam as casas da calcada; direita e esquerda: o que cada mao faz; de: segundo em que o gesto da direita comeca
static TrilhaCamera cam(double y0, double z0, double y1, double z1, double x0 = 540, double x1 = 540) { return {{x0, 0, {{2.5, 3, x1 - x0}}}, {y0, 0, {{2.5, 3, y1 - y0}}}, {log(z0), .01, {{2.5, 3, log(z1 / z0)}}}}; }
static const double DURA = 2.4, CICLO = .98, K = .6, PY = 1600;
static const vector<Tomada>& tomadas() {
    static const vector<Tomada> t = {{L"DE FRENTE", 0, 1, 0, 1, cam(960, 1.0, 965, 1.1), 3.4, 60, TCHAU, .55}, {L"3/4 DE FRENTE", 315, 1, 2, 1, cam(975, 1.12, 960, 1.02), 3.4, 63.6, SEGURAR, -1}, {L"DE LADO", 90, 1, 8, 0, cam(960, 1.02, 975, 1.12), 3.7, 69.6}, {L"3/4 DE COSTAS", 135, 1, 3, 0, cam(975, 1.12, 960, 1.02), 3.7, 86}, {L"DE COSTAS", 180, -1, 4, 0, cam(960, 1.0, 970, 1.12), 3.4, 60, SACOLA, -1}, {L"DO OUTRO LADO", 270, 1, 5, 1, cam(975, 1.12, 960, 1.02), 3.7, 62.3, NO_CELULAR, -1}, {L"DE FRENTE, DE PERTO", 0, 1, 6, 7, cam(1010, 1.6, 990, 1.8), 3.4, 60, JOINHA, .5}, {L"P\u00C9S, DE LADO", 90, 1, 1, 0, cam(1500, 3.0, 1510, 3.4), 3.7, 61}}; return t;
}
static void desenha(double t) {
    const auto& ts = tomadas(); const int i = min((int)(t / DURA + 1e-6), (int)ts.size() - 1); const Tomada& a = ts[i]; const double u = t - i * DURA, fase = t / CICLO; const Quadro q = a.cam.em(u);
    tf = base = Transf{}; fill(img.begin(), img.end(), C{0, 0, 0}); Mundo m; m.graus = a.graus; m.anda = a.inicio + avanco(VEND_MEDIDA) * u / CICLO / METRO; m.pessoaK = K; m.chaoY = PY; m.dist = a.dist; m.tempo = t; Maos mm; mm.direita.tipo = a.direita; mm.direita.quanto = a.de < 0 ? 1 : sm(a.de, a.de + .5, u); mm.direita.t = u; mm.esquerda.tipo = a.esquerda; const Passo ps = passoGestos(VEND_MEDIDA, fase, 1, mm); vector<pair<V3, double>> copas;
    { Camera c(q); copas = ruaReal(m, {a.lado}, &ps, mm); } blurImg(.7 * TELA_L / 1080. * q.zoom); const vector<C> antes = img;
    { Camera c(q); Pose p{expressoes()[a.feicao].e}; double k = fmod(t + .4, 2.1), f = clamp(1.3 - fabs(k - 1.6) / .06, 0., 1.); p.e.oE.fecha = max(p.e.oE.fecha, f); p.e.oD.fecha = max(p.e.oD.fecha, f); vendedorVista({540, PY, K}, a.graus, p, fase, 1, guardaRoupa()[a.traje], mm); sombraNaPessoa(m, antes, copas); }
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { double r = (x - W / 2.) / (W / 2.), w = (y - H / 2.) / (H / 2.); float k = (float)(sm(.85, 1.55, sqrt(r * r * .85 + w * w)) * .28); C& d = img[(size_t)y * W + x]; d.r *= 1 - k; d.g *= 1 - k; d.b *= 1 - k * .85f; }
    { Camera c({540, 960, 1}); Em em({540, 1800, .94 + .06 * mola(u + .05)}, {0, 0}); Path x = texto(a.nome, 0, 0, 60, L"Arial Black"); paint(strokeM(x, 20, true), cor(TINTA)); paint(fillM(x), cor(hex(0xFFD84A))); }
}
int main(int n, char** a) {
    const double total = DURA * tomadas().size(); const string m = n > 1 ? a[1] : "";
    if (m == "medir") { for (auto& t : tomadas()) if (!t.cam.cabe(0, DURA)) printf("camera sai da cena: %ls\n", t.nome); printf("total %.1f s, %d tomadas\n", total, (int)tomadas().size()); return 0; }
    if (n < 5) return 2; const int p = atoi(a[3]), de = atoi(a[4]);
    if (m == "prova") { for (int i = p; i < 24; i += de) { desenha((i / 3) * DURA + .15 + (i % 3) * .83); char s[300]; snprintf(s, 300, "%s/c%02d.ppm", a[2], i); if (!salvarPPM(s)) return 1; } return 0; }
    return gravaVideo(a[2], (int)lround(total * 30), p, de, [](int i) { desenha(i / 30.); });
}
