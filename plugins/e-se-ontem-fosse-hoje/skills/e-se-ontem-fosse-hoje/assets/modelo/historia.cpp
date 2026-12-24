// "@TITULO@" em 3D, no tempo da voz.
// Lugares novos: escreva em lugares.h nesta pasta (veja lugares3d.h). Elenco novo: declare um Tipo3 por pessoa, como abaixo.
// Medidas em metros. x: direita, y: cima, z: para quem ve. Gente de frente olha para +z; a mao direita dela fica em -x.
#include "lugares3d.h"
#include "nucleo/video.h"
#include "tempos.h"
#include "cenario/legenda_falada.h"
#include "direcao3d.h"
namespace m3 {
// ---------- elenco ----------
inline const Tipo3& pessoa(int i) { static const Tipo3 v[3] = {  // rosto, corpo e roupa diferentes para cada um
    {.pele = hex(0xC98B62), .cabelo = hex(0x33232A), .pano = hex(0xD9CBB0), .alt = .98, .larg = .92, .veste = CAMISA3, .pent = 1, .bigode = true, .semente = 11, .calcado = 1, .calca = hex(0x6E5A44)},
    {.pele = hex(0x8A5638), .cabelo = hex(0x231820), .pano = hex(0xB5533C), .alt = .92, .larg = .88, .cab = {.150f, .188f, .154f}, .veste = CAMISA3, .pent = 3, .nariz = 1, .semente = 12, .calcado = 3, .corCalcado = hex(0xC8402E)},
    {.pele = hex(0xEFC29A), .cabelo = hex(0xCFC8CC), .pano = hex(0x2B4C66), .alt = 1.02, .larg = .95, .cab = {.148f, .200f, .152f}, .veste = BATINA3, .pent = 1, .barba = true, .semente = 13}}; return v[i % 3]; }

// ---------- cenas ----------
// PROVISORIA: so para testar tempo, corte e camera. Troque pela cena da tabela.
Cam3 provisoria(double t, double D, int n) {
    luzDia(); chao(60, 60, fotoM("red_laterite_soil_stones", 2.2f)); casa(T(-2.6, 0, -4.2) * Ry(.12), 4, 3.2, 4, 0xE9D9B4, 0x2F6B52, n); casa(T(2.9, 0, -5) * Ry(-.2), 4.4, 3.4, 4, 0xB8CBD6, 0x7A3E2A, n + 1); palmeira3(v3(.4, 0, -8), 6.5, t, n);
    for (int i = 0; i < 26; i++) tufo(v3((hsh(i, 1) - .5) * 9, 0, -1.2 - hsh(i, 2) * 5), .5 + .5 * hsh(i, 3), i);
    const wchar_t* cs[] = {L"SURPRESO", L"FELIZ", L"BRAVO", L"DESCONFIADO", L"GARGALHADA"}; const Tipo3& k = pessoa(n); Ator a; a.t = t; a.vira = .25 * sin(n); a.cr = .05 * sin(t * 2.1); a.r = falando(cara(L"NEUTRO", cs[n % 5], t, D * .45), t, .7);
    a.d = mistura3(solto(1, t), abre3(1), sm(D * .35, D * .5, t)); a.e = cintura(-1); gente(k, a);
    switch (n % 4) {  // quatro jeitos diferentes de mover a camera
    case 0: return rota(t, {{0, v3(-3.2, 3.4, 6.5), v3(0, 1.2, -1), 48}, {D, v3(-.5, 1.6, 2.6), v3(0, 1.35, 0), 40}});            // de longe ate a pessoa
    case 1: { Cam3 c = rota(t, {{0, v3(.7, 1.45, 1.3), v3(0, 1.5, 0), 34}, {D, v3(1.8, 1.9, 4.4), v3(0, 1.1, 0), 46}}); c.abre = .4; return c; }  // do rosto para fora
    case 2: return rota(t, {{0, v3(-2.2, .25, 2.2), v3(.1, 1.1, 0), 50, .05}, {D, v3(1.6, .45, 2.4), v3(0, 1.3, 0), 48, -.03}});     // rente ao chao, em arco
    default: return rota(t, {{0, v3(.3, 5.2, 3.2), v3(0, .4, -.6), 50}, {D, v3(.9, 1.7, 2.7), v3(0, 1.3, 0), 42}}); }                  // de cima, mergulhando
}
//@CENAS@

// palavra em que a cena comeca, funcao, e como ela SAI para a proxima: CORTE, CHICOTE e VULTO (com direcao dx, dy), CLARAO, FOCO, ESCURO ou FUSAO
vector<Cena> cenas() { return {/*@LISTA@*/}; }
}  // namespace m3
#include "montagem3d.h"
