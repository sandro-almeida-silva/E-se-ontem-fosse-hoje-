// Dona Nena de corpo inteiro, com rosto montado em pecas. Em tres quartos ela olha para a direita.
#pragma once
#include "vista.h"

const P NENA_PES{262, 1730}, NENA_CABECA{262, 772};  // ancoras: entre os pes; centro da cabeca
const EstiloOlho NENA_OLHO{42, 36, 15, 20, false};
const EstiloSobrancelha NENA_SOBRANCELHA{40, 19, hex(0x5E5270)};
const EstiloBoca NENA_BOCA{92, .88, 14};

constexpr Corpo NENA_CORPO{978, 1726, ROUPA_VESTIDO, 1530}; static_assert(NENA_CORPO.proporcional(), "vestido da Dona Nena fora da proporcao");

namespace nena {
inline Est est() { Est e; e.tr = 22; e.sx = 26; e.sy = -14; e.desf = 11; e.sombra = hex(0x3A1F55, .5f); e.borda = hex(0xFFCB80, .55f); return e; }
// Desenha so a cabeca, na coordenada propria do corpo.
inline void cabeca(double g, const Pose& pose) {
    const C pele = hex(0xC68453), cabelo = hex(0xD9D2D6); const Est e = est(); const Expressao& x = pose.e;
    Achata ac({262, 976}, pose.sx, pose.sy);
    // coque com pente e brincos
    const double bx = g2(262, 216, g), by = g2(508, 520, g); Est co = e; co.tr = 18; forma(elip(bx, by, 84, 74), cor(cabelo), co);
    for (int i = 0; i < 3; i++) linha({{bx - 56 + i * 20., by + 20 - i * 6.}, {bx - 16 + i * 14., by - 34 + i * 8.}, {bx + 46 + i * 6., by - 15 + i * 14.}}, 6, hex(0x9A8FA0));
    forma(ret(g2(216, 232, g), g2(512, 520, g), 92, 40, 11), cor(hex(0xD8432F)), {7, hex(0x5A1F3A, .4f), 5, -4, 3});
    forma(elip(g2(462, 420, g), g2(866, 878, g), 14, 18), cor(hex(0xF0B53C)), {7, hex(0, 0)});
    // cabeca e cabelo repartido
    Path cab = curva(g2({{262, 572}, {392, 602}, {464, 712}, {456, 850}, {378, 946}, {262, 978}, {146, 946}, {68, 850}, {60, 712}, {132, 602}}, {{262, 572}, {402, 612}, {468, 742}, {446, 880}, {352, 968}, {236, 976}, {116, 916}, {56, 790}, {82, 654}, {160, 590}}, g), true);
    Mask mh = forma(cab, [=](double a, double b) { return mix(hex(0xDFA06A), pele, sm(0, 300, hypot(a - g2(300, 380, g), b - 720))); }, e);
    Path cb = curva(g2({{262, 552}, {404, 590}, {504, 780}, {452, 800}, {414, 716}, {342, 664}, {262, 644}, {182, 664}, {110, 716}, {72, 800}, {20, 780}, {70, 640}, {150, 574}}, {{262, 552}, {420, 600}, {500, 760}, {452, 742}, {402, 684}, {318, 650}, {286, 640}, {190, 672}, {112, 742}, {74, 836}, {20, 830}, {60, 640}, {150, 572}}, g), true);
    paint(cut(strokeM(cb, 15, true), mh), cor(TINTA)); paint(cut(fillM(cb), mh), gradH(60, hex(0xA79BB0), 460, hex(0xF3EAE2)));
    Mask mcb = cut(fillM(cb), mh); auto fio = [&](Ln l, C c) { paint(cut(strokeM(curva(l), [](double t) { return 5 * (.35 + .65 * fino(t)); }), mcb), cor(c)); };
    for (int i = 0; i < 4; i++) { fio(g2({{256, 638 - i * 7.}, {176 - i * 8., 652 - i * 9.}, {104 - i * 5., 712 - i * 16.}}, {{286, 634 - i * 7.}, {200 - i * 10., 646 - i * 10.}, {120 - i * 10., 716 - i * 16.}}, g), hex(0x8D8196)); fio(g2({{268, 638 - i * 7.}, {348 + i * 8., 652 - i * 9.}, {420 + i * 5., 712 - i * 16.}}, {{296, 632 - i * 7.}, {360 + i * 8., 646 - i * 7.}, {416 + i * 6., 692 - i * 13.}}, g), hex(0xA397A8)); }
    paint(cut(strokeM(cab, 5, true), mh), cor(TINTA));
    if (g < .95) forma(elip(g2(62, 74, g), g2(866, 878, g), 14, 18), cor(hex(0xF0B53C)), {7, hex(0, 0)}); else forma(elip(74, 878, 14, 18), cor(hex(0xF0B53C)), {7, hex(0, 0)});
    // rugas, bochechas e nariz
    for (double l : {-1., 1.}) { if (l > 0 && g > .4) continue; double a = 262 + l * g2(152, 122, g); linha({{a, 806}, {a + l * 20, 822}}, 6, hex(0x7A4636)); linha({{a + l * 0, 824}, {a + l * 15, 843}}, 6, hex(0x7A4636)); }
    const double corado = .3 + .6 * clamp(x.extras.corado, 0., 1.2); bochecha({g2(134, 186, g), 866}, 46, 30, corado); bochecha({g2(390, 410, g), g2(866, 862, g)}, 46, 30, corado);
    linha(g2({{246, 832}, {262, 848}, {278, 832}}, {{310, 800}, {336, 836}, {306, 846}}, g), 10);
    // oculos: lente, olho, armacao
    const double xE = g2(184, 236, g), xD = g2(340, 376, g), rD = g2(58, 53, g); const EstiloOlho& oE = NENA_OLHO; EstiloOlho oD = oE; oD.rx *= rD / 58; Olho a = x.oE, b = x.oD; a.ox += .3 * g; b.ox += .3 * g;
    for (int k = 0; k < 2; k++) { double cx = k ? xD : xE, r = k ? rD : 58; paint(fillM(elip(cx, 778, r, 56)), cor(hex(0xFFF0DC, .38f))); olho({cx + g2(0, 4, g), 780}, k ? oD : oE, k ? b : a, k ? 1 : -1); paint(fillM(curva({{cx - 30, 742}, {cx - 6, 734}, {cx - 34, 806}, {cx - 48, 796}}, true)), cor(hex(0xffffff, .28f))); paint(strokeM(elip(cx, 778, r, 56), 17, true), cor(TINTA)); paint(strokeM(elip(cx, 778, r, 56), 7, true), cor(hex(0xF0B53C))); }
    const double p0 = xE + 58, p1 = xD - rD; linha({{p0, 772}, {(p0 + p1) / 2, 764}, {p1, 772}}, 13, TINTA, false); linha({{xE - 58, 770}, {g2(92, 120, g), g2(764, 762, g)}, {g2(64, 74, g), g2(772, 776, g)}}, 12); if (g < .6) linha({{xD + rD, 770}, {432, 764}, {460, 772}}, 12);
    sobrancelha({xE, g2(697, 696, g)}, NENA_SOBRANCELHA, x.sE, -1); sobrancelha({xD + 6 * g, g2(697, 690, g)}, NENA_SOBRANCELHA, x.sD, 1);
    // boca e extras
    boca({g2(262, 316, g), 890}, NENA_BOCA, x.boca);
    for (double l : {0., 1.}) gota({(l ? xD + 26 : xE - 26), 862}, 1.05 * x.extras.lagrima);
    gota({g2(118, 128, g), 690}, 1.2 * x.extras.suor); gota({g2(424, 446, g), g2(700, 668, g)}, 1.2 * x.extras.suor); gota({g2(92, 98, g), 916}, x.extras.suor);
    marcaRaiva({g2(380, 392, g), 628}, .95 * x.extras.raiva);
}
inline void corpo(double g, const P* alvo = nullptr) {  // alvo: onde vai a mao direita da imagem (coordenada do personagem)
    const C vest = hex(0x4B4F96), pele = hex(0xC68453); const Est e = est();
    // pernas e chinelos
    for (double l : {1., -1.}) { double a = 262 + l * g2(74, 60, g); forma(ret(a - 24, 1480, 48, 190, 16), cor(pele), {14, hex(0x3A1F55, .45f), 9, -4, 6}); double f = g2(l * 8, 16, g); forma(elip(a + f, 1692, 58, 34), cor(hex(0xD8432F)), {15, hex(0x3A1F55, .45f), 12, -10, 7}); linha({{a + f - 34, 1690}, {a + f, 1668}, {a + f + 34, 1690}}, 9, hex(0xF0B53C), false); }
    auto br = [&](double l) { Ln p{{138, 1080}, {78, 1180}, {62, 1290}, {80, 1372}}; P m{84, 1398}; if (l > 0) { for (P& q : p) q.x = 524 - q.x; m.x = 524 - m.x; if (alvo) { m = *alvo; P o = p[0]; p = {o, o + (m - o) * .35 + P{34, 46}, o + (m - o) * .7 + P{26, 40}, m}; } } braco(p, 34, vest); mao(m.x, m.y, 34, pele); };
    if (g > .5) br(1);  // o braco de la fica atras do corpo
    Path corpo = curva({{150, 985}, {262, 950}, {374, 985}, {430, 1160}, {462, 1360}, {470, 1530}, {54, 1530}, {62, 1360}, {94, 1160}}, true);
    Mask mc = forma(corpo, [=](double x, double y) { C c = mix(vest, hex(0x353670), sm(1000, 1500, y) * .8); int i = (int)floor(x / 46), j = (int)floor((y + (i & 1) * 23) / 46); double u = x - i * 46. - 23, v = y + (i & 1) * 23 - j * 46. - 23, r = hypot(u, v); if (r < 9.5 * (.7 + .3 * cos(5 * atan2(v, u)))) c = r < 3 ? hex(0xE8B04A) : hex(0xE9DCD4); return c; }, e);
    // avental: em tres quartos ele acompanha o giro
    const double d = 30 * g; auto mv = [&](Ln l) { for (P& q : l) q.x += d; return l; };
    Path av = curva(mv({{188, 1130}, {262, 1118}, {336, 1130}, {372, 1300}, {384, 1494}, {140, 1494}, {152, 1300}}), true); paint(cut(strokeM(av, 14, true), mc), cor(TINTA)); paint(cut(fillM(av), mc), gradV(1110, hex(0xE9A93C), 1500, hex(0xB87428)));
    for (double s : {-1., 1.}) { Path al = curva(mv({{262 + s * 58, 1130}, {262 + s * 66, 1040}, {262 + s * 52, 960}})); paint(cut(strokeM(al, 30), mc), cor(TINTA)); paint(cut(strokeM(al, 17), mc), cor(hex(0xE9A93C))); }
    forma(ret(206 + d, 1262, 112, 96, 18), cor(hex(0xD08D30)), {5, hex(0x6A2F3A, .4f), 8, -8, 5}); linha(mv({{214, 1284}, {262, 1290}, {310, 1284}}), 4, hex(0x8A4E22), false);
    forma(curva(mv({{238, 1262}, {246, 1216}, {276, 1210}, {292, 1262}}), true), cor(hex(0xF1E7DC)), {5, hex(0x6A2F3A, .3f), 6, -4, 4}); linha(mv({{250, 1256}, {256, 1226}}), 4, hex(0xB5533A), false); linha(mv({{270, 1256}, {270, 1222}}), 4, hex(0xB5533A), false);
    if (g <= .5) br(1);
    br(-1);
}
}  // namespace nena

inline void donaNenaCompleta(Pos p, double giro, const Pose& pose) { Em em(p, NENA_PES); nena::corpo(giro); nena::cabeca(giro, pose); }
inline void donaNenaCorpo(Pos p, double giro, const P* alvo = nullptr) { Em em(p, NENA_CABECA); nena::corpo(giro, alvo); }
inline void donaNenaCabeca(Pos p, double giro, const Pose& pose) { Em em(p, NENA_CABECA); nena::cabeca(giro, pose); }
