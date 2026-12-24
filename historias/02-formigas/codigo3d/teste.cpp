#include "atores3d.h"
#include "nucleo/video.h"
namespace m3 { int roda(int n, char** a); }
int main(int n, char** a) { return m3::roda(n, a); }
int m3::roda(int n, char** a) {
    mu = Mundo{}; mu.abre(); mu.somC = {0, 1, 0}; mu.somR = 3.4f; mu.sol = {-.5f, .8f, .6f}; Grupo* g = new Grupo; poe(plano(12, 12), Rx(-PI / 2), {.cor = hex(0xC08A62), .padrao = LADRILHO, .traco = false}); poe(plano(12, 5), T(0, 2.5, -2), {.cor = hex(0xE6C498), .padrao = REBOCO, .traco = false}); delete g;
    Ator f; f.pos = {-.95f, 0, 0}; f.vira = .3; f.r = cara(L"BRAVO"); f.d = {v3(-.32, 1.22, .42), v3(.25, .1, 1), v3(.2, -1, .1), APONTA}; f.e = solto(-1, 0); gente(frade3(0), f);
    Ator j; j.pos = {0, 0, -.2f}; j.r = cara(L"PENSATIVO"); j.d = {v3(-.05, 1.25, .30), v3(.05, 1, .1), v3(1, 0, 0), REZA3}; j.e = {v3(.05, 1.25, .30), v3(-.05, 1, .1), v3(-1, 0, 0), REZA3}; gente(juiz3(), j);
    Ator d; d.pos = {.9f, 0, .1f}; d.vira = -.5; d.r = cara(L"FELIZ"); d.d = solto(1, 0); d.e = {v3(.42, 1.45, .25), v3(.1, 1, .1), v3(0, -.1, 1), ABERTA, true}; d.fase = 1; d.anda = 1; gente(defensor3(), d);
    Ator v; v.pos = {-.1f, 0, .75f}; v.vira = -1.2; v.r = cara(L"TRISTE"); v.d = solto(1, 0); v.e = solto(-1, 0); if (n > 3) gente(frade3(3), v);
    Sauva s; s.pos = {.35f, 0, 1.0f}; s.esc = .05; s.r = cara(L"FELIZ"); sauva(s); for (int i = 0; i < 6; i++) { Sauva q; q.pos = v3(-.7 + i * .13, 0, 1.1); q.vira = PI / 2; q.pe = false; q.fase = i; q.carga = 1 + i % 3; q.detalhe = false; sauva(q); }
    Cam3 c; const int k = atoi(a[2]); if (k == 0) c = {{.2f, 1.5f, 4.2f}, {0, .95f, 0}, 38}; if (k == 1) c = {{-.2f, 1.5f, 1.7f}, {-.75f, 1.35f, .1f}, 40}; if (k == 2) c = {{.42f, .06f, 1.22f}, {.33f, .032f, 1.0f}, 30, 0, 0, .6}; if (k == 3) c = {{1.5f, 1.7f, 1.6f}, {.95f, 1.25f, 0}, 38}; if (k == 4) c = {{0, 1.5f, 1.1f}, {0, 1.32f, 0}, 40};
    revela(c); return !salvarPPM(a[1]);
}
