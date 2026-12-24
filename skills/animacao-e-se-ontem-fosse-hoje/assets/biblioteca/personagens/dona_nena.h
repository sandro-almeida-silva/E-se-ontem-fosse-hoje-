// Dona Nena: idosa, coque com pente vermelho, oculos dourados, vestido azul florido, avental mostarda. Ancora: centro do corpo, na linha da mesa.
#pragma once
#include "membros.h"

const P DONA_NENA_ANCORA{262, 1408};
inline void donaNena(Pos p) {
    Em em(p, DONA_NENA_ANCORA);
    const C pele = hex(0xC68453), cabelo = hex(0xD9D2D6), vest = hex(0x4B4F96); Est e; e.tr = 22; e.sx = -24; e.sy = -14; e.desf = 11; e.sombra = hex(0x3A1F55, .5f); e.borda = hex(0xFFCB80, .55f);
    // a luz vem da janela, a direita dela: a sombra cai a esquerda
    e.sx = 26;
    // corpo em sino
    Path corpo = curva({{150, 985}, {262, 950}, {374, 985}, {430, 1160}, {462, 1360}, {470, 1530}, {54, 1530}, {62, 1360}, {94, 1160}}, true); Mask mc = forma(corpo, [=](double x, double y) { C c = mix(vest, hex(0x353670), sm(1000, 1500, y) * .8); int i = (int)floor(x / 46), j = (int)floor((y + (i & 1) * 23) / 46); double u = x - i * 46. - 23, v = y + (i & 1) * 23 - j * 46. - 23, r = hypot(u, v); if (r < 9.5 * (.7 + .3 * cos(5 * atan2(v, u)))) c = r < 3 ? hex(0xE8B04A) : hex(0xE9DCD4); return c; }, e);
    // avental mostarda com bolso
    Path av = curva({{188, 1130}, {262, 1118}, {336, 1130}, {372, 1300}, {388, 1540}, {136, 1540}, {152, 1300}}, true); paint(cut(strokeM(av, 14, true), mc), cor(TINTA)); paint(cut(fillM(av), mc), gradV(1110, hex(0xE9A93C), 1500, hex(0xB87428))); for (double s : {-1., 1.}) { paint(cut(strokeM(curva({{262 + s * 58, 1130}, {262 + s * 66, 1040}, {262 + s * 52, 960}}), 30), mc), cor(TINTA)); paint(cut(strokeM(curva({{262 + s * 58, 1130}, {262 + s * 66, 1040}, {262 + s * 52, 960}}), 17), mc), cor(hex(0xE9A93C))); }
    forma(ret(206, 1262, 112, 96, 18), cor(hex(0xD08D30)), {5, hex(0x6A2F3A, .4f), 8, -8, 5}); linha({{214, 1284}, {262, 1290}, {310, 1284}}, 4, hex(0x8A4E22), false); forma(curva({{238, 1262}, {246, 1216}, {276, 1210}, {292, 1262}}, true), cor(hex(0xF1E7DC)), {5, hex(0x6A2F3A, .3f), 6, -4, 4}); linha({{250, 1256}, {256, 1226}}, 4, hex(0xB5533A), false); linha({{270, 1256}, {270, 1222}}, 4, hex(0xB5533A), false);
    // coque atras da cabeca, com pente vermelho
    Est co = e; co.tr = 18; forma(elip(216, 520, 84, 74), cor(cabelo), co); for (int i = 0; i < 3; i++) linha({{160 + i * 20., 540 - i * 6.}, {200 + i * 14., 486 + i * 8.}, {262 + i * 6., 505 + i * 14.}}, 6, hex(0x9A8FA0)); forma(ret(232, 520, 92, 40, 11), cor(hex(0xD8432F)), {7, hex(0x5A1F3A, .4f), 5, -4, 3});
    // cabeca
    Path cab = curva({{262, 572}, {402, 612}, {468, 742}, {446, 880}, {352, 968}, {236, 976}, {116, 916}, {56, 790}, {82, 654}, {160, 590}}, true); Mask mh = forma(cab, [=](double x, double y) { return mix(hex(0xDFA06A), pele, sm(0, 300, hypot(x - 380, y - 720))); }, e);
    // cabelo repartido
    Path cb = curva({{262, 552}, {420, 600}, {500, 760}, {452, 742}, {402, 684}, {318, 650}, {286, 640}, {190, 672}, {112, 742}, {74, 836}, {20, 830}, {60, 640}, {150, 572}}, true); paint(cut(strokeM(cb, 15, true), mh), cor(TINTA)); paint(cut(fillM(cb), mh), gradH(60, hex(0xA79BB0), 460, hex(0xF3EAE2)));
    Mask mcb = cut(fillM(cb), mh); auto fio = [&](Ln l, C c) { paint(cut(strokeM(curva(l), [](double t) { return 5 * (.35 + .65 * fino(t)); }), mcb), cor(c)); }; for (int i = 0; i < 4; i++) { fio({{286, 634 - i * 7.}, {200 - i * 10., 646 - i * 10.}, {120 - i * 10., 716 - i * 16.}}, hex(0x8D8196)); fio({{296, 632 - i * 7.}, {360 + i * 8., 646 - i * 7.}, {416 + i * 6., 692 - i * 13.}}, hex(0xA397A8)); }
    paint(cut(strokeM(cab, 5, true), mh), cor(TINTA));
    // brinco
    forma(elip(74, 878, 14, 18), cor(hex(0xF0B53C)), {7, hex(0, 0)});
    // oculos redondos dourados e olhar de lado para o vendedor
    for (double x : {236., 376.}) { paint(fillM(elip(x, 778, 58, 56)), cor(hex(0xFFF0DC, .38f))); paint(fillM(curva({{x - 30, 742}, {x - 6, 734}, {x - 34, 806}, {x - 48, 796}}, true)), cor(hex(0xffffff, .4f))); paint(strokeM(elip(x, 778, 58, 56), 17, true), cor(TINTA)); paint(strokeM(elip(x, 778, 58, 56), 7, true), cor(hex(0xF0B53C))); paint(fillM(elip(x + 20, 784, 15, 20)), cor(TINTA)); paint(fillM(elip(x + 25, 776, 5, 6)), cor(hex(0xffffff))); linha({{x - 30, 768}, {x + 14, 758}, {x + 44, 768}}, 11, TINTA, false); }
    linha({{294, 772}, {306, 764}, {318, 772}}, 13, TINTA, false); linha({{178, 770}, {120, 762}, {74, 776}}, 12); linha({{194, 704}, {232, 684}, {272, 698}}, 15, hex(0x7A6E84)); linha({{344, 690}, {386, 668}, {424, 692}}, 15, hex(0x7A6E84));
    // nariz, sorriso torto, rugas e bochecha
    linha({{310, 800}, {336, 836}, {306, 846}}, 10); linha({{226, 884}, {294, 916}, {372, 896}, {404, 858}}, 14); linha({{398, 846}, {414, 854}, {416, 872}}, 9); linha({{246, 920}, {290, 938}, {330, 930}}, 6, hex(0x7A4636)); linha({{140, 806}, {118, 822}}, 6, hex(0x7A4636)); linha({{146, 822}, {130, 842}}, 6, hex(0x7A4636));
    for (double x : {186., 410.}) paint(fillM(elip(x, 862, 44, 28)), [=](double a, double b) { return hex(0xE2573F, (float)(.42 * max(0., 1 - hypot((a - x) / 44, (b - 862) / 28)))); });
}
// Braco direito, desenhado depois da mesa. mover: quanto a mao sai da pose aprovada, em px.
inline void donaNenaBraco(Pos p, P mover = {0, 0}) {
    Em em(p, DONA_NENA_ANCORA);
    braco({{404, 1090}, P{462, 1190} + mover * .35, P{478, 1330} + mover * .8, P{496, 1428} + mover}, 34, hex(0x4B4F96)); mao(500 + mover.x, 1454 + mover.y, 34, hex(0xC68453));
}
