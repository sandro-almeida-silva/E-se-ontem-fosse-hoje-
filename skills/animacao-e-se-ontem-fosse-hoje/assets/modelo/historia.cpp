// @TEMA@: cenas no tempo da voz.
// uso: @TEMA@ medir                               confere camera, cortes e epoca
//      @TEMA@ prova pasta parte total [n]         n quadros por cena (padrao 3), em PPM
//      @TEMA@ quadro saida.ppm segundo            um quadro qualquer do video
//      @TEMA@ cena saida.mp4 numero parte total   um trecho de uma cena, 24 quadros por segundo, sem audio
// Tamanho: g++ -DTELA_L=540 -DTELA_A=960 -DTELA_TOPO=50 (rascunho) ou sem nada (1080 x 1920).
#include "../biblioteca.h"
#include "../nucleo/video.h"
#include "@TEMA@_tempos.h"

const int FPS = 24; const double FIM = @FIM@;  // cerca de 1 s depois da voz, para o olhar final
const int ANO = @ANO@, HOJE = 2026;
enum Ex { NEUTRO, FELIZ, BRAVO, ASSUSTADO, TRISTE, DESCONFIADO, GARGALHADA, DEBOCHADO, SURPRESO, PENSATIVO, ORGULHOSO, ENVERGONHADO, CANSADO, DESESPERADO };
static const Expressao& X(int i) { return expressoes()[i].e; }
// piscar e respirar, para ninguem ficar parado
static Pose viva(Pose p, double t, double fase = 0) { p.sy *= 1 + .010 * sin(t * 4 + fase); double k = fmod(t + fase * .37 + .3, 2.6), f = clamp(1.3 - fabs(k - 1.9) / .06, 0., 1.); p.e.oE.fecha = max(p.e.oE.fecha, f); p.e.oD.fecha = max(p.e.oD.fecha, f); return p; }
static Pose muda(int a, int b, double t, double quando, double fase = 0) { return viva(t < quando - .09 ? Pose{X(a)} : troca(X(a), X(b), t - quando), t, fase); }
static Pose fica(int a, double t, double fase = 0) { return viva(Pose{X(a)}, t, fase); }
static double passa(double t, double a, double b) { return picoSuave((t - a) / (b - a)); }
static P meio(P a, P b, double k) { return a + (b - a) * k; }
static void fundo(Quadro q, double prof, double desfoque, function<void()> f) { { Camera c(q, prof); f(); } if (desfoque > 0) blurImg(desfoque * TELA_L / 1080. * q.zoom); }
static void sombra(double x, double y, double esc) { Em em({0, 0}, {0, 0}); sombraChao(x + 14, y - 6, 150 * esc, 18 * esc, .42f); }
static void gentil(Pos p, double graus, const Pose& pose, const Gente& g, const Atitude& a = {}) { if (a.pernas) sombra(p.x, p.y, p.escala); figura(p, graus, pose, g, a); }  // figura com sombra no chao
static void figurante(Pos p, double graus, int papel, int sem, double t, int ex = NEUTRO, Atitude a = {}) { a.d.t = a.e.t = t; gentil(p, graus, fica(ex, t, sem * 1.7), gente(ANO, papel, sem), a); }
static void ratoPendurado(P g, double esc, double balanco) { const double r = balanco * PI / 180; rato({g.x - sin(r) * 205 * esc, g.y + cos(r) * 205 * esc, esc}, {90 + balanco, 0, false, true}); }
static void poeira(double x, double y, double t, int n = 6) { Em em({0, 0}, {0, 0}); for (int i = 0; i < n; i++) { const double u = fmod(t * 1.1 + hsh(i, 8), 1.); paint(soft(fillM(elip(x - 110 * u + 60 * hsh(i, 9), y - 44 * u, 14 + 30 * u, 10 + 20 * u)), 5), cor(hex(0xF0D8B8, (float)(.5 * (1 - u))))); } }
static void ciscos(double t) { Em em({0, 0}, {0, 0}); for (int i = 0; i < 16; i++) { const double x = 120 + 640 * hsh(i, 21) + 26 * sin(t * .8 + i), y = fmod(300 + 900 * hsh(i, 22) - t * 24 + 900, 900) + 200; paint(fillM(elip(x, y, 3.2, 3.2)), cor(hex(0xFFF0C0, .5f)), SOMA); } }  // poeira no feixe de luz

struct Cena { int palavra; TrilhaCamera cam; function<void(double, Quadro)> desenha; double ini = 0, fim = 0; };  // comeca junto da palavra
static double W0;  // inicio da cena que esta sendo desenhada
static double w(int n) { return PALAVRA_INI[n] - W0; }
static TrilhaCamera cam(double x, double y, double z, double chega, double dura, double x1, double y1, double z1, double deriva) { return {{x, 0, {{chega, dura, x1 - x}}}, {y, 0, {{chega, dura, y1 - y}}}, {log(z), deriva, {{chega, dura, log(z1 / z) - deriva * chega}}}}; }

// CENA PROVISORIA: so mostra gente da epoca no tempo certo. Troque todas, uma por uma, pela cena desenhada; nenhuma pode sobrar no video.
static void provisoria(double t, Quadro q, int n) {
    fundo(q, .75, 2, [] { paredeLisa(0, 1330, hex(0xB9B48A), {260, 420}, 3); piso(1330, hex(0x8A5A3C), hex(0x6A4030)); }); Camera c(q);
    Atitude pede = mira({440, 1110}, OFERECER, {0, 0}, LIVRE); pede.miraE = false; figurante({300, 1560, .80}, 320, TRABALHADOR, n, t, FELIZ, pede); figurante({790, 1560, .78}, 40, SENHORA, n + 20, t, DESCONFIADO);
    placa({540, 300}, {L"CENA " + to_wstring(n)}, 84);
}

static vector<Cena> cenas() {
    vector<Cena> v;
    //@CENAS@
    for (size_t i = 0; i < v.size(); i++) { v[i].ini = i ? floor((PALAVRA_INI[v[i].palavra] - .03) * FPS) / FPS : 0; if (i) v[i - 1].fim = v[i].ini; } v.back().fim = FIM; return v;
}

// ---------- legenda, luz final e saida ----------
static void fala(double T) {
    const auto& l = legendas(); for (size_t g = 0; g < l.size(); g++) { auto q = [](double s) { return floor((s - .03) * FPS + 1e-6) / FPS - 1e-4; };  /* mesmo quadro do corte */ const double a = q(l[g][0].ini), b = min(g + 1 < l.size() ? q(l[g + 1][0].ini) : 1e9, l[g].back().fim + .28); if (T < a || T >= b) continue; vector<wstring> p; int ativa = 0; for (size_t i = 0; i < l[g].size(); i++) { p.push_back(l[g][i].txt); if (T >= l[g][i].ini - .03) ativa = (int)i; } Camera k({540, 960, 1}); legendaFalada(p, ativa, 1498, .86 + .14 * mola((T - a) * 1.5 + .03)); return; }
}
static void desenha(const Cena& c, double t) {
    FONTE_PLACA = ANO < 1950 ? L"Cambria" : L"Arial Black"  /* na cena que se passa hoje, use Arial Black */; traco = .55; W0 = c.ini; tf = base = Transf{}; fill(img.begin(), img.end(), C{0, 0, 0}); c.desenha(t, c.cam.em(t));
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { double u = (x - W / 2.) / (W / 2.), z = (y - H / 2.) / (H / 2.); float k = (float)(sm(.70, 1.5, sqrt(u * u * .85 + z * z)) * .42); C& d = img[(size_t)y * W + x]; d.r *= 1 - k; d.g *= 1 - k * 1.03f; d.b *= 1 - k * .82f; }
    fala(c.ini + t);
}
int main(int n, char** a) {
    const vector<Cena> cs = cenas(); const string modo = n > 1 ? a[1] : "";
    if (modo == "medir") {
        int ruim = 0; for (size_t i = 0; i < cs.size(); i++) { const double D = cs[i].fim - cs[i].ini; double mn = 1e9, mx = 0, parada = 0, pior = 0; for (double t = 0; t <= D; t += 1 / 60.) { double s = cs[i].cam.velocidade(t); mn = min(mn, s); mx = max(mx, s); parada = s < .02 ? parada + 1 / 60. : 0; pior = max(pior, parada); } const bool cabe = cs[i].cam.cabe(0, D); ruim += !cabe || pior > .4; printf("cena %2d  %6.3f a %6.3f  (%.2f s, %d quadros)  camera %.3f a %.2f, quase parada %.2f s, cabe %s\n", (int)i + 1, cs[i].ini, cs[i].fim, D, (int)lround(D * FPS), mn, mx, pior, cabe ? "sim" : "NAO"); }
        for (int c : vector<int>{/* coisas usadas nas cenas antigas, ex.: LAMPIAO_GAS, BONDE_DE_BURRO */}) if (!existe(c, ANO)) { printf("coisa %d nao existia em %d\n", c, ANO); ruim++; } printf("total %.2f s, %d quadros. %s\n", FIM, (int)lround(FIM * FPS), ruim ? "ERRO" : "TUDO CERTO"); return ruim > 0; }
    if (modo == "quadro" && n > 3) { const double T = atof(a[3]); for (auto& c : cs) if (T >= c.ini && T < c.fim) { desenha(c, T - c.ini); return salvarPPM(a[2]) ? 0 : 1; } return 1; }
    if (n < 5) return 2;
    if (modo == "prova") { const int parte = atoi(a[3]), total = atoi(a[4]), m = n > 5 ? atoi(a[5]) : 3; int k = 0; for (size_t i = 0; i < cs.size(); i++) for (int f = 0; f < m; f++) if (k++ % total == parte) { desenha(cs[i], (cs[i].fim - cs[i].ini) * (m == 1 ? .6 : .05 + .9 * f / (m - 1))); char nome[300]; snprintf(nome, 300, "%s/p%02d.ppm", a[2], k - 1); if (!salvarPPM(nome)) return 1; } return 0; }
    if (modo == "cena" && n > 5) { const Cena& c = cs.at(atoi(a[3]) - 1); return gravaVideo(a[2], (int)lround((c.fim - c.ini) * FPS), atoi(a[4]), atoi(a[5]), [&](int i) { desenha(c, i / (double)FPS); }, FPS, TELA_L < 1080 ? "-preset veryfast -crf 18" : "-preset medium -crf 15"); }
    return 2;
}
