// O Ratao: 16 cenas, sem audio. Roteiro e cenas em historias/01-ratos-cenas.md
// uso: ratos medir                          confere a camera de cada cena
//      ratos prova pasta parte total        3 quadros por cena, em PPM
//      ratos video saida.mp4 parte total    um trecho do video
// Tamanho: g++ -DTELA_L=540 -DTELA_A=960 -DTELA_TOPO=50 (rascunho) ou sem nada (1080 x 1920).
#include "../biblioteca.h"
#include "../nucleo/video.h"

enum Ex { NEUTRO, FELIZ, BRAVO, ASSUSTADO, TRISTE, DESCONFIADO, GARGALHADA, DEBOCHADO, SURPRESO, PENSATIVO, ORGULHOSO, ENVERGONHADO, CANSADO, DESESPERADO };
static const Expressao& X(int i) { return expressoes()[i].e; }
// piscar e respirar, para ninguem ficar parado
static Pose viva(Pose p, double t, double fase = 0) { p.sy *= 1 + .010 * sin(t * 4 + fase); double k = fmod(t + fase * .37 + .3, 2.1), f = clamp(1.3 - fabs(k - 1.6) / .06, 0., 1.); p.e.oE.fecha = max(p.e.oE.fecha, f); p.e.oD.fecha = max(p.e.oD.fecha, f); return p; }
static Pose muda(int a, int b, double t, double quando, double fase = 0) { return viva(t < quando - .09 ? Pose{X(a)} : troca(X(a), X(b), t - quando), t, fase); }
static Pose fica(int a, double t, double fase = 0) { return viva(Pose{X(a)}, t, fase); }
static double passa(double t, double a, double b) { return picoSuave((t - a) / (b - a)); }
static P meio(P a, P b, double k) { return a + (b - a) * k; }
struct GenteAntiga { Pos p; const Pessoa& s; double giro; P e, d; };  // maos em pontos da cena
static void poe(const GenteAntiga& g, const Pose& pose, double passo = 0, function<void()> obj = nullptr, bool pernas = true) { pessoa(g.p, g.s, {g.giro, naPessoa(g.p, g.e), naPessoa(g.p, g.d), passo, obj, pernas}, pose); }
static void fundo(Quadro q, double prof, double desfoque, function<void()> f) { { Camera c(q, prof); f(); } if (desfoque > 0) blurImg(desfoque * TELA_L / 1080. * q.zoom); }
static void chapeuSolto(Pos p) { Em em(p, {0, 0}); Est e; e.tr = 13; e.sx = -14; e.sy = -10; e.desf = 7; forma(curva({{-96, 0}, {-92, -70}, {-60, -128}, {0, -142}, {60, -128}, {92, -70}, {96, 0}}, true), cor(hex(0x4B3A50)), e); paint(fillM(ret(-94, -44, 188, 32)), cor(hex(0xC9402F))); forma(elip(0, 0, 138, 20), cor(hex(0x5B485F)), e); }

struct Cena { double dura; TrilhaCamera cam; vector<vector<wstring>> fala; function<void(double, Quadro)> desenha; };
static TrilhaCamera cam(double x, double y, double z, double chega, double dura, double x1, double y1, double z1, double deriva) {
    return {{x, 0, {{chega, dura, x1 - x}}}, {y, 0, {{chega, dura, y1 - y}}}, {log(z), deriva, {{chega, dura, log(z1 / z) - deriva * chega}}}};
}

static vector<Cena> cenas() {
    vector<Cena> v;
    // 1. balcao: rato por moeda
    v.push_back({2.3, cam(540, 922, 1.05, 2.0, 2.3, 525, 835, 1.2, .012), {{L"O", L"GOVERNO"}, {L"BRASILEIRO"}, {L"COMPRAVA"}, {L"RATO", L"MORTO"}}, [](double t, Quadro q) {
        fundo(q, .75, 2, [] { reparticao(); }); Camera c(q); placa({540, 235}, {L"COMPRA-SE", L"RATO"}, 78);
        poe({{20, 700, .72}, RATOEIRO, .6, {-40, 1000}, {110, 1010}}, fica(CANSADO, t, 2));
        poe({{810, 640, .92}, FISCAL, -.5, meio({640, 1000}, {585, 1010}, passa(t, .5, 1.2)), {970, 1105}}, fica(ORGULHOSO, t));
        const P m{500, 745}; poe({{270, 690, .9}, MORADOR, .6, {400, 1070}, m}, fica(FELIZ, t, 1), 0, nullptr);
        const double a = 7 * sin(t * 5), r = a * PI / 180; rato({m.x + sin(-r) * 190, m.y + cos(r) * 190, .82}, {90 + a, 0, false, true}); { Em em({m.x, m.y, .9}, {0, 0}); mao(0, 0, 33, MORADOR.pele); }
        const double k = passa(t, 1.1, 1.75); moeda({585 - 185 * k, 985 + 60 * k - 150 * k * (1 - k), 1.15}, k * 9); balcao(1120); }});
    // 2. criacao de ratos
    v.push_back({2.0, cam(665, 830, 1.7, 1.7, 2.1, 540, 950, 1.05, -.015), {{L"E", L"TEVE", L"GENTE"}, {L"QUE", L"ABRIU"}, {L"CRIA\u00C7\u00C3O"}}, [](double t, Quadro q) {
        fundo(q, .7, 2, [] { quintal(); }); Camera c(q); for (int j = 0; j < 3; j++) for (double x : {105., 975.}) gaiola({x, 1120. - j * 226, .98}, t * 5 + j + x, 1); for (double x : {325., 755.}) gaiola({x, 1120, .95}, t * 5 + x, 1);
        for (int i = 0; i < 4; i++) rato({170. + i * 245, 1215 - fabs(sin(t * 9 + i)) * 16, .72}, {-6 * sin(t * 9 + i), t * 12 + i, i % 2 == 1, false, i % 2 ? hex(0xA78A74) : hex(0x8D7C88)});
        const double a = sin(t * 7), s = cos(t * 7); const P m{735 + 60 * a, 850 - 70 * a}; poe({{540, 560, .95}, RATAO, .25, {390, 900}, m}, fica(FELIZ, t), 0, [] { lata({-158, 358, .9}); });
        for (int i = 0; i < 16; i++) { double u = fmod(t * 1.3 + hsh(i, 1), 1.); double x = m.x + (60 + 260 * hsh(i, 2)) * u * (hsh(i, 3) > .35 ? 1 : -1.4), y = m.y - 130 * u + 480 * u * u; Em em({x, y}, {0, 0}); forma(elip(0, 0, 9, 11), cor(hex(0xFFD040)), {5, hex(0, 0)}); } (void)s;
    }});
    // 3. Rio, 1904
    v.push_back({2.3, cam(485, 900, 1.17, 2.2, 2.6, 595, 890, 1.19, .012), {{L"RIO", L"DE", L"JANEIRO"}, {L"1904"}}, [](double t, Quadro q) {
        fundo(q, .35, 0, [] { rioMorros(); }); fundo(q, .7, 1.4, [] { rioSobrados(); }); Camera c(q); lampiao({930, 1270, .95});
        const double x = 150 + 60 * t; Pessoa co = MORADOR; co.chapeu = QUEPE; co.corChapeu = hex(0x35457F); co.roupa = hex(0x4B5F9A); poe({{x + 192, 936 + 3 * sin(t * 14), .38}, co, .7, {x + 168, 1085}, {x + 262, 1070}}, fica(CANSADO, t), 0, nullptr, false); bondeBurro({x, 1270, .92}, t * 7);
        placa({540, 330}, {L"RIO DE JANEIRO", L"1904"}, 68); }});
    // 4. peste no beco
    v.push_back({2.0, cam(520, 925, 1.08, 1.7, 2.1, 600, 890, 1.34, .012), {{L"A", L"PESTE"}, {L"BUB\u00D4NICA"}, {L"MATAVA"}}, [](double t, Quadro q) {
        Camera c(q); becoFundo(); poe({{640, 610, .88}, MORADORA, -.25, {540, 850}, {740, 850}}, muda(DESCONFIADO, ASSUSTADO, t, .55)); becoParede(); becoJanela(1 - passa(t, 1.55, 1.85)); lampiao({190, 1235, 1.05}, true);
        const double x = -60 + 390 * t; rato({x, 1190, 1.0}, {0, t * 16}); for (int i = 0; i < 11; i++) { double u = fmod(t * 2.2 + hsh(i, 4), 1.); Em em({x - 80 + 190 * hsh(i, 5), 1130 - 150 * u * (1 - u) * 4 * (.4 + hsh(i, 6))}, {0, 0}); paint(fillM(elip(0, 0, 7, 6)), cor(hex(0xFFD070))); paint(fillM(elip(0, 0, 4.5, 4)), cor(hex(0x3A1420))); } }});
    // 5. etiqueta de 200 reis
    v.push_back({2.2, cam(430, 900, 1.6, 1.9, 2.1, 570, 815, 1.24, -.012), {{L"E", L"CADA", L"RATO"}, {L"VALIA"}, {L"200", L"R\u00C9IS"}}, [](double t, Quadro q) {
        fundo(q, .75, 2.4, [] { reparticao(); }); Camera c(q); const P m{385, 560}; const double a = 4 * sin(t * 4); poe({{800, 650, .95}, MORADOR, -.45, {665, 1075}, {860, 1085}}, muda(SURPRESO, FELIZ, t, 1.15));
        poe({{-60, 470, 1.0}, FISCAL, .5, {-90, 1000}, m}, fica(NEUTRO, t)); rato({m.x - 4 * a, m.y + 215, .93}, {90 + a, 0, false, true}); { Em em({m.x, m.y}, {0, 0}); mao(0, 0, 33, FISCAL.pele); }
        { Em em({0, 0}, {0, 0}); linha({{m.x - 5 * a, 850}, {m.x - 5 * a, 945}}, 7, hex(0xF3E6D0), false); } placa({m.x - 5 * a, 990, .92}, {L"200 R\u00C9IS"}, 72, 1, hex(0xFFE9A8), false);
        for (int i = 0; i < 5; i++) { double u = fmod(t * .9 + i * .2, 1.), y = 560 + 500 * u * u; if (t * .9 + i * .2 > .5) moeda({636. + 12 * sin(i * 2.), y, 1.1}, t * 11 + i); } { Em em({0, 0}, {0, 0}); for (int i = 0; i < 3; i++) { Em e2({622. + i * 26, 1052 - 8. * (i % 2)}, {0, 0}); forma(elip(0, 0, 26, 12), cor(hex(0xF0BE48)), {7, hex(0, 0)}); } } }});
    // 6. ratos na cozinha
    v.push_back({2.0, cam(410, 930, 1.55, 1.7, 2.1, 540, 930, 1.05, -.012), {{L"A\u00CD", L"O", L"POVO"}, {L"CRIOU", L"RATO"}, {L"EM", L"CASA"}}, [](double t, Quadro q) {
        fundo(q, .75, 2, [] { cozinhaAntiga(); }); Camera c(q); poe({{560, 580, .92}, MORADORA, .1, {425, 1030}, {700, 1030}}, muda(FELIZ, ORGULHOSO, t, .9)); auto sobe = [&](double a) { return mola(t - a); };
        const double p0 = sobe(.15), p1 = sobe(.65), p2 = sobe(1.05); ratoFrente({230, 1010 - 60 * p0, .95}, 1); ratoFrente({870, 1078 - 14 * p2, .92}, 0, hex(0xA78A74), sin(t * 6)); chapeuSolto({870, 1070 - 128 * p2, 1.0});
        { Em em({0, 0}, {0, 0}); Est e; e.tr = 13; e.sx = -14; e.sy = -10; e.desf = 8; const double o = 60 * p0; forma(ret(126, 940, 208, 122, 26), gradV(940, hex(0xD8553A), 1062, hex(0x8F2F38)), e); forma(ret(112, 934, 236, 24, 10), cor(hex(0xB8452F)), {9, hex(0, 0)}); forma(ret(120, 838 - o * 1.1, 220, 26, 12), cor(hex(0xD8553A)), {10, hex(0, 0)}); forma(elip(230, 828 - o * 1.1, 20, 15), cor(hex(0xF0C050)), {8, hex(0, 0)});
          forma(ret(-60, 1060, 1200, 58, 8), madeira(hex(0xD09050), hex(0xA0602F), .01, 41), {13, hex(0, 0)}); paint(fillM(ret(-60, 1124, 1200, 900)), madeira(hex(0x9A5A34), hex(0x6A3826), 0, 42)); paint(fillM(ret(390, 1150, 330, 120, 8)), cor(hex(0x2E1826))); }
        ratoFrente({555, 1262 - 60 * p1, .85}, 1, hex(0x9A8C9C)); { Em em({0, 0}, {0, 0}); forma(ret(375, 1216, 360, 130, 10), madeira(hex(0xC98A4E), hex(0x9A5A30), 0, 43), {13, hex(0, 0)}); forma(elip(555, 1282, 20, 18), cor(hex(0xF0C050)), {8, hex(0, 0)}); } }});
    // 7. mala no trem
    v.push_back({2.0, cam(445, 900, 1.24, 1.9, 2.3, 640, 890, 1.27, .012), {{L"TROUXE"}, {L"DE", L"OUTRAS"}, {L"CIDADES"}}, [](double t, Quadro q) {
        fundo(q, .55, 1.6, [&] { estacaoFundo(40 - 30 * t, t); }); Camera c(q); estacaoFrente(); const double x = 330 + 150 * t, y = 560 - 9 * fabs(sin(t * 9)); Expressao e = X(DEBOCHADO); e.boca = {.24, 0, 0, 26, .5}; e.oE.ox = e.oD.ox = -.6; e.oE.oy = e.oD.oy = -.4;
        const P m{x + 175, 940 - 6 * sin(t * 18)}; poe({{x, y, .88}, PASSAGEIRO, .7, {x - 120 - 40 * sin(t * 9), 960}, m}, viva({e}, t), t * 9); mala({m.x, m.y, .82}, t * 10); { Em em({m.x, m.y, .88}, {0, 0}); mao(0, 0, 33, PASSAGEIRO.pele); }
        for (int i = 0; i < 3; i++) { double u = fmod(t * .8 + i / 3., 1.); Em em({x + 130 + 110 * u + 16 * sin(u * 9), 640 - 210 * u, .7 + .3 * u}, {0, 0}); Path n = elip(0, 0, 17, 13, -.4); junta(n, ret(11, -66, 8, 66)); junta(n, {{{11, -66}, {42, -50}, {42, -34}, {11, -48}}}); C k = hex(0x2B1A26, (float)(1 - u * u)); paint(fillM(n), cor(k)); } }});
    // 8. rato de papelao
    v.push_back({2.3, cam(530, 890, 1.32, 1.9, 2.2, 550, 890, 1.13, -.012), {{L"E", L"ENTREGOU"}, {L"AT\u00C9", L"RATO"}, {L"DE", L"PAPEL\u00C3O"}}, [](double t, Quadro q) {
        fundo(q, .75, 2.2, [] { reparticao(); }); Camera c(q); const double d = mola(t - 1.35); poe({{850, 640, .92}, FISCAL, -.55, {735, 1100}, {985, 1100}}, muda(NEUTRO, DESCONFIADO, t, 1.45, 1));
        const Pos n{250, 670, .92}; const P m{430, 975}, a{262 + (m.x - n.x) / n.escala, 772 + (m.y - n.y) / n.escala}; donaNenaCorpo(n, .4, &a); donaNenaCabeca(n, .4, muda(ORGULHOSO, ENVERGONHADO, t, 1.55)); ratoPapelao({560, 925 + 14 * sin(t * 6), .82}, .06 + d * .5); { Em em({m.x, m.y, .92}, {0, 0}); mao(0, 0, 34, hex(0xC68453)); } balcao(1120); }});
    // 9. dono do negocio
    v.push_back({2.2, cam(540, 1010, 1.27, 1.8, 2.2, 540, 818, 1.18, -.008), {{L"UM", L"TAL", L"AMARAL"}, {L"DOMINOU"}, {L"O", L"NEG\u00D3CIO"}}, [](double t, Quadro q) {
        fundo(q, .5, 0, [] { rioMorros(); }); fundo(q, .7, 2.4, [] { rioSobrados(); }); Camera c(q); poe({{540, 520, .98}, RATAO, .1, {400, 800}, {680, 800}}, muda(NEUTRO, DEBOCHADO, t, 1.2));
        for (int j = 2; j >= 0; j--) for (int i = 0; i < 4; i++) { double x = 150 + i * 260 + (j == 1 ? 40 : 0); if (j == 2 && (i == 0 || i == 3)) continue; caixote({x, 1240. - j * 176}, hsh(i, j, 3) > .42 && j < 2 ? 1 : 0, t * 6 + i + j, 1); } caixote({410, 888}, 0); caixote({670, 888}, 0);
        const double o = 14 * sin(t * 8); poe({{205, 1000, .74}, RATOEIRO, .5, {110, 1220}, {325, 1110}}, fica(FELIZ, t, 1)); corneta({255, 1078 + o * .3, .8}, 1); lata({110, 1215, .9}); poe({{875, 1000, .74}, MORADOR, -.5, {760, 1100 + o}, {970, 1220}}, fica(CANSADO, t, 2)); lata({760, 1100 + o, .9}); }});
    // 10. jornal
    v.push_back({2.0, cam(540, 950, 1.03, 1.6, 2.0, 540, 840, 1.24, .025), {{L"E", L"VIROU"}, {L"O", L"RAT\u00C3O"}}, [](double t, Quadro q) {
        Camera c(q); { Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 2100)), madeira(hex(0x8A5232), hex(0x5F3426), .03, 51)); } jornal({540, 850, .98}, L"O BOATO DO RIO", L"RAT\u00C3O");
        { Em em({540, 850, .98}, {0, 0}); Mask f = fillM(ret(-394, -324, 788, 768)); Path o = curva({{-330, 460}, {-300, 310}, {-120, 235}, {120, 235}, {300, 310}, {330, 460}}, true); paint(cut(strokeM(o, 38, true), f), cor(TINTA)); paint(cut(fillM(o), f), cor(RATAO.roupa)); Path g = {{{-70, 240}, {70, 240}, {0, 420}}}; paint(cut(strokeM(g, 12, true), f), cor(TINTA)); paint(cut(fillM(g), f), cor(hex(0xF5EBDB))); }
        Em em({540, 905, 1.22}, {0, 0}); pes::cabeca(RATAO, .15, muda(ORGULHOSO, GARGALHADA, t, .95)); }});
    // 11. a conta
    v.push_back({2.8, cam(580, 930, 1.36, 2.3, 2.6, 540, 912, 1.07, -.012), {{L"EM", L"JULHO"}, {L"FOI", L"RECEBER"}, {L"QUASE", L"10", L"CONTOS"}, {L"DE", L"R\u00C9IS"}}, [](double t, Quadro q) {
        fundo(q, .75, 2, [] { reparticao(); }); Camera c(q); for (int j = 0; j < 5; j++) for (int i = 0; i < 3 - j / 2; i++) caixote({70. + i * 232 + (j % 2) * 30, 1120. - j * 172, .92}, (i + j) % 2, t * 6 + i * 2 + j, 1);
        const double k = passa(t, 1.65, 2.05); poe({{860, 660, .9}, FISCAL, -.45, meio({745, 1095}, {740, 660}, k), meio({985, 1095}, {985, 660}, k)}, muda(NEUTRO, DESESPERADO, t, 1.75, 1)); poe({{330, 650, .92}, RATAO, .5, {215, 1040}, {345, 1045}}, fica(FELIZ, t)); placa({575, 955, .88}, {L"QUASE", L"10 CONTOS", L"DE R\u00C9IS"}, 66, 1, hex(0xF7EBCB), false); { Em em({345, 1045, .92}, {0, 0}); mao(0, 0, 33, RATAO.pele); } balcao(1120); }});
    // 12. algemas e grade
    v.push_back({3.0, cam(540, 930, 1.10, 2.7, 3.2, 540, 780, 1.33, .02), {{L"RECEBEU?"}, {L"RECEBEU"}, {L"CADEIA"}, {L"POR"}, {L"ESTELIONATO!"}}, [](double t, Quadro q) {
        const double bate = 1.62, s = t > bate && t < bate + .2 ? (1 - (t - bate) / .2) : 0; q.x += 16 * s * sin(t * 190); q.y += 20 * s * cos(t * 170); fundo(q, .75, 2.2, [] { reparticao(); }); Camera c(q);
        const double k = clamp((t - .95) / .17, 0., 1.), cai = t < 1.12 ? 0 : 26 * exp(-7 * (t - 1.12)) * cos(18 * (t - 1.12)), abre = 90 - 26 * k; const P e{540 - abre, 1030 + cai}, d{540 + abre, 1030 + cai}; if (t > bate - .1) { Em em({0, 0}, {0, 0}); paint(fillM(ret(-80, -80, 1240, 2100)), cor(hex(0x1A1238, (float)(.62 * sm(bate - .1, bate + .1, t))))); }
        poe({{540, 600, 1.08}, RATAO, 0, e, d}, t < 1.45 ? muda(FELIZ, SURPRESO, t, 1.1) : muda(SURPRESO, ASSUSTADO, t, bate + .02)); if (t > .85) algemas({e.x, 1030 + cai - 760 * (1 - k * k) + 30}, {d.x, 1030 + cai - 760 * (1 - k * k) + 30}, 44); const double g = clamp((t - bate + .22) / .22, 0., 1.); if (g > 0) grade(1980 * g * g); }});
    // 13. sai da cadeia
    v.push_back({2.0, cam(460, 900, 1.21, 1.9, 2.3, 620, 880, 1.23, .012), {{L"DIAS", L"DEPOIS"}, {L"SAIU"}}, [](double t, Quadro q) {
        fundo(q, .8, 1.4, [] { cadeia(); }); Camera c(q); const double x = 350 + 140 * t, y = 590 - 8 * fabs(sin(t * 7)); poe({{x, y, .88}, RATAO, .5, {x - 130 - 26 * sin(t * 7), 1090}, {x + 130 + 26 * sin(t * 7), 1090}}, muda(CANSADO, DESCONFIADO, t, 1.15), t * 7); ratoFrente({x + 108, y + 212, .5}, 0, hex(0xA78A74), sin(t * 4));
        for (int i = 0; i < 7; i++) { double u = fmod(t * 1.2 + hsh(i, 8), 1.); Em em({0, 0}, {0, 0}); paint(soft(fillM(elip(x - 60 - 130 * u + 60 * hsh(i, 9), 1478 - 50 * u, 16 + 32 * u, 12 + 22 * u)), 5), cor(hex(0xF0D8B8, (float)(.6 * (1 - u))))); } }});
    // 14. acabou
    v.push_back({2.0, cam(540, 630, 1.56, 1.8, 2.0, 540, 930, 1.05, -.012), {{L"J\u00C1", L"A", L"COMPRA"}, {L"DE", L"RATOS"}, {L"ACABOU"}}, [](double t, Quadro q) {
        fundo(q, .75, 2, [] { reparticao(); }); Camera c(q); const double g = passa(t, .1, .7) * PI, gi = cos(g); if (gi > 0) placa({540, 320}, {L"COMPRA-SE", L"RATO"}, 78, gi); else placa({540, 320}, {L"N\u00C3O COMPRAMOS", L"MAIS RATO"}, 74, gi);
        poe({{840, 700, .86}, FISCAL, 0, {715, 1095}, {965, 1095}}, fica(ORGULHOSO, t)); const Pessoa* f[3] = {&RATOEIRO, &MORADORA, &MORADOR}; for (int i = 0; i < 3; i++) { const double x = 95 + i * 218, y = 790 - 30. * (i % 2); poe({{x, y, .68}, *f[i], .5, {x - 75, 1080}, {x + 60, 985}}, muda(FELIZ, TRISTE, t, .75 + i * .08, i)); saco({x + 60, 985, .56}, t * 9 + i); } balcao(1120);
        for (int i = 0; i < 3; i++) ratoFrente({640. + i * 150, 1118 - 70 * fabs(sin(t * 6 + i * 1.1)), .66}, 1, i % 2 ? hex(0xA78A74) : hex(0x8D7C88)); }});
    // 15. curso
    v.push_back({2.7, cam(560, 900, 1.08, 2.6, 3.1, 525, 850, 1.21, .012), {{L"E", L"SE", L"ONTEM"}, {L"FOSSE", L"HOJE"}, {L"O", L"RAT\u00C3O"}, {L"VENDIA", L"CURSO"}}, [](double t, Quadro q) {
        fundo(q, .8, .8, [&] { estudio(t); }); Camera c(q); poe({{325, 710, .98}, RATAO, .4, {190, 1090 + 10 * sin(t * 5)}, {565, 810 + 14 * sin(t * 9)}}, muda(FELIZ, DEBOCHADO, t, 1.5)); { Em em({0, 0}, {0, 0}); linha({{860, 1180}, {860, 1500}}, 24, TINTA, false); linha({{860, 1480}, {760, 1900}}, 24, TINTA, false); linha({{860, 1480}, {960, 1900}}, 24, TINTA, false); } celular({860, 1080, 1.15}); { Em em({0, 0}, {0, 0}); if (fmod(t, .8) < .5) brilho(925, 975, 40, hex(0xFF3030)); } }});
    // 16. comprador
    v.push_back({2.3, cam(560, 760, 1.5, 1.7, 2.1, 480, 960, 1.21, .012), {{L"DE", L"COMO"}, {L"ENRIQUECER"}, {L"CRIANDO", L"RATO"}}, [](double t, Quadro q) {
        fundo(q, .8, 2, [] { salaAtual(); }); Camera c(q); const Pos p{640, 640, .92}; const P m{770, 960 + 5 * sin(t * 5)}, a{842 + (m.x - p.x) / p.escala, 640 + (m.y - p.y) / p.escala}; vendedorCorpo(p, .4, &a); vendedorCabeca(p, .4, muda(FELIZ, DESESPERADO, t, 1.5)); celular({m.x + 6, m.y - 60, .95}, true, {L"CURSO", L"PAGO!"}); { Em em({m.x, m.y + 20, .92}, {0, 0}); mao(0, 0, 33, hex(0xEFC59B)); }
        const double k = freioLongo((t - .35) / .7), x = -260 + 620 * k, s = mola(t - 1.3); Est e; e.tr = 14; e.sx = -14; e.sy = -10; e.desf = 8; { Em em({x, 1330}, {0, 0}); paint(fillM(ret(-170, -240, 340, 60)), cor(hex(0x6A4028))); for (double l : {-1., 1.}) { double w = 150 - 60 * s; forma({{{l * 170, -240}, {l * (170 - (t < 1.3 ? 168 : -w)), t < 1.3 ? -248. : -300.}, {l * (170 - (t < 1.3 ? 168 : -w)), t < 1.3 ? -232. : -262.}, {l * 170, -210}}}, cor(hex(0xD9A868)), {11, hex(0, 0)}); } }
        if (t > 1.3) ratoFrente({x, 1200 - 105 * s, 1.35}, 2); { Em em({x, 1330}, {0, 0}); forma(ret(-170, -240, 340, 240, 6), gradV(-240, hex(0xD9A868), 0, hex(0xA87440)), e); paint(fillM(ret(-28, -240, 56, 240)), cor(hex(0xEBD0A0))); paint(fillM(texto(L"FR\u00C1GIL", 0, -90, 58, L"Arial Black")), cor(hex(0xB5402F))); } }});
    return v;
}

// ---------- legenda, luz final e saida ----------
static double silabas(const wstring& s) { if (s == L"1904") return 8; if (s == L"200") return 3; if (s == L"10") return 1; double n = 0; bool antes = false; for (wchar_t c : s) { bool vo = wcschr(L"AEIOU\u00C1\u00C3\u00C9\u00CA\u00CD\u00D3\u00D4\u00DA", c) != nullptr; if (vo && !antes) n++; antes = vo; } return max(1., n); }
static void fala(const Cena& c, double t) {
    double tot = 0; for (auto& g : c.fala) for (auto& p : g) tot += silabas(p); double u = 0; const double alvo = clamp(t / (c.dura - .12), 0., .9999) * tot;
    for (auto& g : c.fala) for (size_t i = 0; i < g.size(); i++) { u += silabas(g[i]); if (alvo < u) { Camera k({540, 960, 1}); legendaFalada(g, (int)i, 1498); return; } }
}
static void desenha(const Cena& c, double t) {
    tf = base = Transf{}; fill(img.begin(), img.end(), C{0, 0, 0}); c.desenha(t, c.cam.em(t));
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { double u = (x - W / 2.) / (W / 2.), w = (y - H / 2.) / (H / 2.); float k = (float)(sm(.70, 1.5, sqrt(u * u * .85 + w * w)) * .42); C& d = img[(size_t)y * W + x]; d.r *= 1 - k; d.g *= 1 - k * 1.03f; d.b *= 1 - k * .82f; }
    fala(c, t);
}
int main(int n, char** a) {
    const vector<Cena> cs = cenas(); const string modo = n > 1 ? a[1] : "";
    if (modo == "medir") { double tot = 0; for (size_t i = 0; i < cs.size(); i++) { double mn = 1e9, mx = 0, parada = 0, pior = 0; for (double t = 0; t <= cs[i].dura; t += 1 / 60.) { double v = cs[i].cam.velocidade(t); mn = min(mn, v); mx = max(mx, v); parada = v < .02 ? parada + 1 / 60. : 0; pior = max(pior, parada); } printf("cena %2d  %.1f s  velocidade %.3f a %.2f  quase parada %.2f s  cabe %s\n", (int)i + 1, cs[i].dura, mn, mx, pior, cs[i].cam.cabe(0, cs[i].dura) ? "sim" : "NAO"); tot += cs[i].dura; } printf("total %.1f s\n", tot); return 0; }
    if (n < 5) return 2; const int parte = atoi(a[3]), total = atoi(a[4]);
    if (modo == "prova") { int k = 0; for (size_t i = 0; i < cs.size(); i++) for (double f : {.04, .55, .94}) if (k++ % total == parte) { desenha(cs[i], cs[i].dura * f); char nome[300]; snprintf(nome, 300, "%s/p%02d.ppm", a[2], k - 1); if (!salvarPPM(nome)) return 1; } return 0; }
    vector<pair<int, double>> qs; double ini = 0; int feitos = 0; for (size_t i = 0; i < cs.size(); i++) { int fim = (int)lround((ini + cs[i].dura) * 30); for (; feitos < fim; feitos++) qs.push_back({(int)i, feitos / 30. - ini}); ini += cs[i].dura; }
    return gravaVideo(a[2], (int)qs.size(), parte, total, [&](int i) { desenha(cs[qs[i].first], max(0., qs[i].second)); });
}
