// Vendedor em qualquer angulo, parado ou andando. 0 = frente, 45, 90 = lado (olhando para a esquerda), 135, 180 = costas.
// De 180 a 360 e o espelho. A cabeca tem 5 desenhos; corpo, bracos e pernas giram de verdade.
#pragma once
#include "roupas.h"
#include "vendedor_completo.h"
#include "../nucleo/texto.h"

const Medida VEND_MEDIDA{1726 - 1332, 54, 140, 64, 1726 - 962, 118, 330};  // ombro a 118 do eixo: mais largo que a cabeca, com o braco nascendo na ponta dele
const C VEND_PELE = hex(0xEFC59B);

namespace vend {
inline Sh pele(double x) { return [=](double a, double b) { return mix(hex(0xFBDDB2), VEND_PELE, sm(0, 260, hypot(a - x, b - 620))); }; }
inline void cabelo(const Ln& l) { Est t = est(); t.tr = 13; t.borda = hex(0xFFB878, .5f); forma(curva(l, true), gradV(360, hex(0x7A3E3A), 700, hex(0x4A2436)), t); }
inline void orelha(double x, double y, double rx) { Est e = est(); e.tr = 11; e.sx = -8; e.sy = -8; e.desf = 4; forma(elip(x, y, rx, 40), cor(VEND_PELE), e); linha({{x - rx * .3, y - 18}, {x + rx * .35, y - 8}, {x + rx * .1, y + 14}}, 7); }
inline void cabecaLado(const Pose& pose) {  // olhando para a esquerda
    const Expressao x = espelha(pose.e); Achata ac({850, 846}, pose.sx, pose.sy, {10, 10});
    Path r = curva({{720, 540}, {704, 612}, {702, 652}, {676, 694}, {668, 716}, {698, 732}, {700, 762}, {704, 800}, {736, 840}, {800, 850}, {884, 812}, {950, 760}, {1000, 640}, {980, 480}, {850, 400}}, true); forma(r, pele(760), est());
    cabelo({{712, 574}, {678, 520}, {676, 446}, {722, 384}, {806, 352}, {908, 362}, {988, 418}, {1024, 520}, {1020, 640}, {984, 744}, {934, 768}, {922, 706}, {920, 632}, {876, 606}, {868, 672}, {846, 668}, {838, 590}, {800, 534}, {752, 526}});
    for (int i = 0; i < 4; i++) linha({{728 + i * 22., 494 - i * 8.}, {776 + i * 28., 424 + i * 2.}, {872 + i * 22., 402 + i * 18.}, {950 + i * 10., 470 + i * 28.}}, 7, hex(0xA9604A)); orelha(896, 676, 28);
    bochecha({786, 738}, 34, 25, .62 * x.extras.corado); EstiloOlho o = VEND_OLHO; o.rx = 27; o.prx = 11; Olho a = x.oE; a.ox -= .35; olho({752, 648}, o, a, -1); EstiloSobrancelha s = VEND_SOBRANCELHA; s.meia = 31; sobrancelha({750, 576}, s, x.sE, -1);
    EstiloBoca b = VEND_BOCA; b.meia = 34; b.escala = .5; boca({738, 782}, b, x.boca); gota({776, 716}, .9 * x.extras.lagrima); gota({820, 612}, x.extras.suor); marcaRaiva({880, 470}, .9 * x.extras.raiva);
}
inline void cabecaTras34(const Pose& pose) {  // de costas, virada para a esquerda: aparece a bochecha
    Achata ac({850, 846}, pose.sx, pose.sy); forma(curva({{724, 540}, {706, 640}, {706, 716}, {724, 786}, {776, 838}, {850, 846}, {920, 806}, {980, 680}, {970, 480}, {850, 400}}, true), pele(740), est());
    bochecha({736, 736}, 20, 24, .5 * pose.e.extras.corado);
    cabelo({{716, 580}, {684, 520}, {686, 444}, {734, 382}, {822, 350}, {922, 364}, {998, 424}, {1028, 530}, {1018, 652}, {978, 752}, {910, 806}, {846, 806}, {822, 752}, {818, 660}, {786, 610}, {776, 672}, {756, 664}, {752, 596}});
    for (int i = 0; i < 5; i++) linha({{900 + i * 6., 446 + i * 10.}, {846 + i * 30., 520 + i * 6.}, {852 + i * 32., 640 + i * 4.}, {870 + i * 24., 744 - i * 14.}}, 7, hex(0xA9604A)); orelha(796, 680, 25);
}
inline void cabecaTras(const Pose& pose) {
    Achata ac({843, 846}, pose.sx, pose.sy); for (double l : {-1., 1.}) forma(elip(843 + l * 150, 664, 26, 38), cor(VEND_PELE), est()); forma(curva({{843, 460}, {980, 560}, {972, 730}, {900, 830}, {843, 844}, {786, 830}, {714, 730}, {706, 560}}, true), cor(mix(VEND_PELE, hex(0x8A4B4A), .18)), est());
    cabelo({{843, 352}, {946, 372}, {1006, 456}, {1010, 590}, {984, 706}, {930, 782}, {880, 802}, {843, 790}, {806, 802}, {756, 782}, {702, 706}, {676, 590}, {680, 456}, {740, 372}});
    linha({{862, 440}, {826, 430}, {812, 462}, {842, 484}, {884, 468}}, 8, hex(0xA9604A)); for (double l : {-1., 1.}) for (int i = 0; i < 3; i++) linha({{843 + l * (34 + i * 26), 510 - i * 16.}, {843 + l * (58 + i * 36), 610 - i * 14.}, {843 + l * (44 + i * 34), 726 - i * 26.}}, 7, hex(0xA9604A));
}
// acessorios da cabeca. d: 0 frente, 1 tres quartos, 2 lado, 3 tres quartos de costas, 4 costas
inline void acessoriosCabeca(int d, const Figurino& t, const Pose& pose, bool espelho) {
    Achata ac({846, 846}, pose.sx, pose.sy, d == 2 ? P{10, 10} : P{0, 0}); Est e = est(); e.tr = 14; const C c = t.corAcessorio, esc = mix(c, hex(0x120C2C), .35);
    if (t.bone) {
        const Ln copa[5] = {{{672, 532}, {680, 424}, {754, 344}, {846, 328}, {936, 344}, {1010, 424}, {1022, 532}, {930, 506}, {843, 498}, {756, 506}}, {{668, 520}, {676, 420}, {746, 344}, {850, 328}, {944, 348}, {1012, 424}, {1026, 560}, {964, 530}, {880, 502}, {776, 498}}, {{684, 520}, {682, 430}, {746, 350}, {850, 326}, {954, 350}, {1024, 430}, {1036, 552}, {944, 544}, {810, 516}}, {{680, 522}, {684, 420}, {758, 342}, {860, 326}, {954, 348}, {1026, 430}, {1036, 548}, {950, 566}, {850, 566}, {746, 550}}, {{668, 534}, {678, 422}, {756, 340}, {843, 326}, {930, 340}, {1008, 422}, {1018, 534}, {930, 566}, {843, 574}, {756, 566}}};
        if (d == 3) forma(curva({{696, 500}, {644, 516}, {640, 534}, {706, 540}}, true), cor(esc), e); Mask m = forma(curva(copa[d], true), [=](double x, double y) { (void)x; return mix(mix(c, hex(0xffffff), .12), esc, sm(340, 580, y)); }, e);
        auto r = [&](Ln l) { paint(cut(strokeM(curva(l), 5), m), cor(mix(c, hex(0x120C2C), .55))); }; if (d == 0 || d == 4) { r({{846, 328}, {780, 400}, {758, 520}}); r({{846, 328}, {912, 400}, {934, 520}}); } else { r({{850, 328}, {800, 400}, {770, 520}}); r({{850, 328}, {930, 400}, {960, 530}}); } forma(elip(846, 330, 15, 8), cor(esc), {8, hex(0, 0)});
        if (d == 4 || d == 3) { const double x = d == 4 ? 843 : 910; paint(fillM(elip(x, 556, d == 4 ? 50 : 40, 34, 0, PI, 2 * PI)), cor(hex(0x5A302F))); paint(strokeM(elip(x, 556, d == 4 ? 50 : 40, 34, 0, PI, 2 * PI), 6), cor(TINTA)); paint(strokeM({{{x - 48, 556}, {x + 48, 558}}}, 11), cor(esc)); }
        if (d == 0) { forma(curva({{688, 516}, {760, 492}, {843, 485}, {926, 492}, {998, 516}, {964, 548}, {843, 556}, {722, 548}}, true), cor(esc), e); paint(fillM(texto(L"HOJE", 843, 462, 44, L"Arial Black")), cor(hex(0xF7EEDD))); } if (d == 1) { forma(curva({{668, 520}, {704, 492}, {796, 484}, {886, 494}, {922, 518}, {880, 542}, {780, 556}, {686, 558}, {640, 546}}, true), cor(esc), e); { Achata le({800, 462}, espelho ? -.94 : .94, 1); paint(fillM(texto(L"HOJE", 800, 462, 40, L"Arial Black")), cor(hex(0xF7EEDD))); } } if (d == 2) forma(curva({{716, 500}, {650, 516}, {590, 540}, {598, 556}, {664, 552}, {740, 540}, {776, 524}}, true), cor(esc), e);
    }
    if (t.oculos && d < 4) {
        auto aro = [&](double x, double rx) { Path p = ret(x - rx, 602, rx * 2, 94, 34); paint(fillM(p), cor(hex(0xDDF0FF, .2f))); paint(strokeM(p, 11, true), cor(TINTA)); paint(strokeM(p, 4, true), cor(hex(0x7A5230))); linha({{x - rx * .45, 640}, {x - rx * .1, 618}}, 5, hex(0xffffff, .8f)); }; auto haste = [&](P a, P b) { paint(strokeM({{a, b}}, 10), cor(TINTA)); };
        if (d == 0) { haste({736, 640}, {700, 634}); haste({948, 640}, {986, 634}); aro(787, 50); aro(897, 50); haste({836, 642}, {848, 642}); } if (d == 1) { haste({914, 640}, {980, 636}); aro(764, 48); aro(868, 46); haste({811, 642}, {823, 642}); } if (d == 2) { haste({788, 640}, {888, 646}); aro(750, 38); } if (d == 3) haste({712, 640}, {782, 648});
    }
    if (t.fone) {
        auto arco = [&](Ln l) { Path p = curva(l); paint(strokeM(p, 34), cor(TINTA)); paint(strokeM(p, 24), cor(c)); }; auto concha = [&](double x, double y, double rx) { forma(elip(x, y, rx, 56), cor(c), e); paint(fillM(elip(x, y, rx * .5, 32)), cor(mix(c, hex(0xffffff), .3))); };
        if (d == 0 || d == 4) { arco({{690, 640}, {672, 540}, {682, 440}, {746, 366}, {843, 342}, {940, 366}, {1004, 440}, {1014, 540}, {996, 640}}); for (double l : {-1., 1.}) concha(843 + l * 156, 664, 30); } if (d == 1) { arco({{994, 640}, {1016, 540}, {1000, 440}, {940, 368}, {850, 342}, {770, 356}}); concha(990, 664, 32); } if (d == 2) { arco({{896, 630}, {896, 480}, {876, 346}}); concha(896, 676, 46); } if (d == 3) { arco({{800, 630}, {824, 480}, {868, 340}}); concha(800, 680, 40); }
    }
}
}  // namespace vend

// roupa de sempre do vendedor
inline const Figurino& trajeVendedor() { static const Figurino t{.nome = L"VENDEDOR", .peca = CAMISA, .cor = hex(0xD9593A), .detalhe = hex(0xF3D9B4), .estampa = LISTRAS, .curta = false, .calcado = SOCIAL, .gravata = true, .cracha = true}; return t; }

// Presa pelos pes. fase: 1 = um ciclo de dois passos; anda: 0 = parado, 1 = andando. O contorno sai com metade da espessura do visual antigo.
inline void vendedorVista(Pos p, double graus, const Pose& pose, double fase = 0, double anda = 0, const Figurino& t = trajeVendedor(), const Maos& maos = {}) {
    const double tr0 = traco; traco = .5; graus = fmod(fmod(graus, 360) + 360, 360); const bool esp = graus > 180; if (esp) graus = 360 - graus; Em em(p, VEND_PES); Achata ac(VEND_PES, esp ? -1 : 1, 1);
    Vista3 v = vista3(graus, 843, 1726); v.esp = esp ? -1 : 1; if (esp) fase += .5;  // no espelho, a perna esquerda do desenho e a direita da pessoa
    const GestoMao &gE = esp ? maos.direita : maos.esquerda, &gD = esp ? maos.esquerda : maos.direita; Passo s = passo(VEND_MEDIDA, fase, anda); s.bE = bracoGesto(s.bE, gE); s.bD = bracoGesto(s.bD, gD); const Corpo corpo{VEND_CORPO.queixo, VEND_CORPO.chao, roupaDe(t)}, camisa{VEND_CORPO.queixo, VEND_CORPO.chao, ROUPA_CAMISA};
    const bool costas = v.cs < -.3; if (t.mochila && !costas) { Achata sb({843, 0}, 1, 1, {0, -s.sobe}); bolsa(v, t, fase, anda); }
    Mask m; bool alto = false;
    auto br = [&](Braco3 b, const GestoMao& g, bool atras) { const bool na_frente = v.cs < -.3 && fabs(v.sen) <= .4 && g.tipo != LIVRE && b.mao.f > 60; const bool acima = fabs(v.sen) > .4 && !bracoAtras(v, b) && b.mao.alto > 800; if ((bracoAtras(v, b) || na_frente) != atras || acima != alto) return; if (v.cs < -.9 && !na_frente) b.mao.l += (b.mao.l > 0 ? 1 : -1) * max(0., b.mao.f) * .12; bracoRoupa(v, b, t, VEND_PELE, m, fase, anda, g); };  // de costas, a mao que vai para a frente nao cruza as costas
    br(s.bE, gE, true); br(s.bD, gD, true);  // o braco de la passa atras das pernas e do tronco
    pernasRoupa(v, s, t, VEND_CORPO.yCintura() - 10 - s.sobe, VEND_CORPO.yGancho() - s.sobe, VEND_PELE, fase, anda);
    { Achata sb({843, 0}, 1, 1, {0, -s.sobe}); m = troncoRoupa(v, t, VEND_PELE, camisa.yBarra(), corpo.yBarra(), fase, anda); if (t.mochila && costas) bolsa(v, t, fase, anda); } br(s.bE, gE, false); br(s.bD, gD, false);
    { Achata sb({843, 0}, 1, 1, {0, -s.sobe * 1.15}); const int d = graus < 22 ? 0 : graus < 68 ? 1 : graus < 113 ? 2 : graus < 158 ? 3 : 4; if (d < 2) vend::cabeca(d, pose); else if (d == 2) vend::cabecaLado(pose); else if (d == 3) vend::cabecaTras34(pose); else vend::cabecaTras(pose); vend::acessoriosCabeca(d, t, pose, esp); } alto = true; br(s.bE, gE, false); br(s.bD, gD, false);  // mao erguida do lado de ca passa na frente da cabeca
    traco = tr0;
}
