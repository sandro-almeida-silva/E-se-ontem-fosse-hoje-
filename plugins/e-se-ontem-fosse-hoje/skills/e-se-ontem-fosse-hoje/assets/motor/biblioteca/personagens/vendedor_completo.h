// Vendedor de corpo inteiro, com rosto montado em pecas. Em tres quartos ele olha para a esquerda.
#pragma once
#include "vista.h"

const P VEND_PES{843, 1730}, VEND_CABECA{842, 640};  // ancoras: entre os pes; centro da cabeca
const EstiloOlho VEND_OLHO{36, 40, 13, 15, true};
const EstiloSobrancelha VEND_SOBRANCELHA{37, 16, TINTA, 11};
const EstiloBoca VEND_BOCA{60, .64, 13};

constexpr Corpo VEND_CORPO{846, 1726, ROUPA_CAMISA}; static_assert(VEND_CORPO.proporcional(), "blusa do vendedor fora da proporcao");

namespace vend {
inline Est est() { Est e; e.tr = 19; e.sx = -24; e.sy = -14; e.desf = 11; e.sombra = hex(0x45204F, .45f); e.borda = hex(0xFFD9A0, .6f); return e; }
inline void cabeca(double g, const Pose& pose) {
    const C pele = hex(0xEFC59B); const Est e = est(); const Expressao x = espelha(pose.e);
    Achata ac({842, 846}, pose.sx, pose.sy);
    forma(elip(g2(986, 988, g), 660, 26, 38), cor(pele), e); forma(elip(g2(698, 760, g), 660, 26, 38), cor(pele), e);
    Path cab = curva(g2({{842, 452}, {946, 486}, {992, 604}, {972, 744}, {898, 836}, {786, 836}, {712, 744}, {692, 604}, {738, 486}}, {{836, 452}, {940, 482}, {992, 600}, {976, 744}, {906, 838}, {812, 846}, {728, 784}, {690, 660}, {710, 530}}, g), true);
    forma(cab, [=](double a, double b) { return mix(hex(0xFBDDB2), pele, sm(0, 260, hypot(a - g2(800, 740, g), b - 620))); }, e);
    Path top = curva(g2({{694, 606}, {668, 490}, {710, 400}, {800, 354}, {900, 360}, {982, 416}, {1016, 516}, {992, 606}, {962, 556}, {924, 518}, {856, 508}, {784, 526}, {726, 544}}, {{700, 566}, {676, 470}, {720, 392}, {806, 356}, {900, 366}, {972, 420}, {1012, 520}, {1004, 640}, {972, 600}, {950, 540}, {880, 510}, {800, 528}, {742, 520}}, g), true);
    Est t = e; t.tr = 13; t.borda = hex(0xFFB878, .5f); forma(top, gradV(360, hex(0x7A3E3A), 640, hex(0x4A2436)), t); for (int i = 0; i < 4; i++) linha({{726 + i * 18., 500 - i * 4.}, {746 + i * 26., 428 + i * 4.}, {840 + i * 26., 396 + i * 14.}, {934 + i * 10., 450 + i * 22.}}, 7, hex(0xA9604A));
    bochecha({g2(744, 738, g), 730}, 38, 26, .62 * x.extras.corado); bochecha({g2(940, 912, g), 730}, 38, 26, .62 * x.extras.corado);
    // olhos, sobrancelhas, nariz e boca
    const double xE = g2(787, 764, g), xD = g2(897, 868, g); EstiloOlho oE = VEND_OLHO, oD = VEND_OLHO; oE.rx *= g2(1, .9, g); Olho a = x.oE, b = x.oD; a.ox -= .3 * g; b.ox -= .3 * g;
    olho({xE, 648}, oE, a, -1); olho({xD, 648}, oD, b, 1);
    sobrancelha({xE, 578}, VEND_SOBRANCELHA, x.sE, -1); sobrancelha({xD, 574}, VEND_SOBRANCELHA, x.sD, 1);
    linha(g2({{840, 676}, {828, 714}, {856, 718}}, {{808, 668}, {792, 712}, {822, 716}}, g), 9);
    boca({g2(842, 814, g), 776}, VEND_BOCA, x.boca);
    for (double l : {0., 1.}) gota({l ? xD + 22 : xE - 22, 716}, .9 * x.extras.lagrima);
    gota({g2(716, 712, g), 610}, x.extras.suor); gota({g2(950, 940, g), 778}, x.extras.suor);
    marcaRaiva({g2(930, 926, g), 470}, .9 * x.extras.raiva);
}
inline void corpo(double g, const P* alvo = nullptr) {  // alvo: onde vai a mao direita da imagem (coordenada do personagem)
    const C pele = hex(0xEFC59B), camisa = hex(0xD9593A); const Est e = est(); const double barra = VEND_CORPO.yBarra();
    // calca e sapatos
    { const double a = g2(72, 62, g); calca(843, 122, barra - 50, VEND_CORPO.yGancho(), {843 - a, 1672}, {843 + a, 1672}, 43, gradV(barra, hex(0x3C4A86), 1670, hex(0x283063)), {16, hex(0x1F1840, .5f), -14, -6, 8}); }
    for (double l : {-1., 1.}) { double a = 843 + l * g2(72, 62, g); double f = g2(l * 12, -22, g); forma(elip(a + f, 1692, 68, 34), cor(hex(0x6B3B2A)), {15, hex(0x2B1230, .5f), -12, -10, 7}); }
    auto br = [&](double l) { Ln p{{736, 966}, {688, 1060}, {674, 1180}, {686, 1272}}; P m{688, 1300}; if (l > 0) { for (P& q : p) q.x = 1686 - q.x; m.x = 1686 - m.x; if (alvo) { m = *alvo; P o = p[0]; p = {o, o + (m - o) * .35 + P{34, 46}, o + (m - o) * .7 + P{26, 40}, m}; } } braco(p, 30, camisa); mao(m.x, m.y, 33, pele); };
    if (g > .5) br(-1);
    forma(ret(812, 800, 62, 110), cor(mix(pele, hex(0x8A4B4A), .35)), e);
    Path corpo = curva(g2({{742, 900}, {843, 866}, {944, 900}, {982, 1020}, {984, 1150}, {974, barra}, {712, barra}, {702, 1150}, {704, 1020}}, {{742, 900}, {842, 866}, {944, 900}, {996, 1020}, {996, 1150}, {982, barra}, {714, barra}, {704, 1150}, {704, 1020}}, g), true);
    forma(corpo, [barra](double x, double y) { C c = mix(hex(0xD9593A), hex(0x8F2F38), sm(900, barra + 70, y)); if (fabs(fmod(y + 1000, 88) - 44) < 7) c = mix(c, hex(0xF3D9B4), .75); return c; }, e);
    // gola, gravata e cracha
    const double d = -22 * g; auto mv = [&](Ln l) { for (P& q : l) q.x += d; return l; };
    Path go{mv({{784, 884}, {842, 962}, {902, 884}, {842, 906}})}; paint(strokeM(go, 14, true), cor(TINTA)); paint(fillM(go), cor(hex(0xF3E6D6))); forma({mv({{826, 936}, {860, 936}, {872, 1080}, {843, 1112}, {814, 1080}})}, cor(hex(0x35457F)), {7, hex(0x1A1033, .4f), -8, -6, 4});
    const double c = -15 - 3 * g; forma(ret(902 + c, 1000, 74, 92, 9), cor(hex(0xF3EDE2)), {6, hex(0x45204F, .3f), -6, -6, 4}); paint(fillM(elip(939 + c, 1030, 14, 15)), cor(hex(0xEFC59B))); paint(fillM(ret(918 + c, 1056, 42, 7, 3)), cor(hex(0x8A7484))); paint(fillM(ret(924 + c, 1070, 30, 6, 3)), cor(hex(0x8A7484)));
    if (g <= .5) br(-1);
    br(1);
}
}  // namespace vend

inline void vendedorCompleto(Pos p, double giro, const Pose& pose) { Em em(p, VEND_PES); vend::corpo(giro); vend::cabeca(giro, pose); }
inline void vendedorCorpo(Pos p, double giro, const P* alvo = nullptr) { Em em(p, VEND_CABECA); vend::corpo(giro, alvo); }
inline void vendedorCabeca(Pos p, double giro, const Pose& pose) { Em em(p, VEND_CABECA); vend::cabeca(giro, pose); }
