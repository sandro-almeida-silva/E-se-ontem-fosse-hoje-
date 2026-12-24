// Vendedor: alto e estreito, topete castanho, camisa listrada laranja, gravata azul, cracha, suor. Ancora: centro do corpo, na linha da mesa.
#pragma once
#include "membros.h"

const P VENDEDOR_ANCORA{858, 1408};
inline void vendedor(Pos p) {
    Em em(p, VENDEDOR_ANCORA);
    const C pele = hex(0xEFC59B); Est e; e.tr = 19; e.sx = -24; e.sy = -14; e.desf = 11; e.sombra = hex(0x45204F, .45f); e.borda = hex(0xFFD9A0, .6f);
    // pescoco e corpo alto e estreito
    forma(ret(812, 800, 62, 110), cor(mix(pele, hex(0x8A4B4A), .35)), e); Path corpo = curva({{742, 900}, {842, 866}, {944, 900}, {1000, 1040}, {1012, 1300}, {1014, 1530}, {700, 1530}, {704, 1300}, {704, 1040}}, true); Mask mc = forma(corpo, [](double x, double y) { C c = mix(hex(0xD9593A), hex(0x8F2F38), sm(900, 1500, y)); if (fabs(fmod(y + 1000, 88) - 44) < 7) c = mix(c, hex(0xF3D9B4), .75); return c; }, e);
    // gola, gravata curta e cracha
    paint(strokeM({{{784, 884}, {842, 962}, {902, 884}, {842, 906}}}, 14, true), cor(TINTA)); paint(fillM({{{784, 884}, {842, 962}, {902, 884}, {842, 906}}}), cor(hex(0xF3E6D6))); forma({{{826, 936}, {860, 936}, {872, 1080}, {843, 1112}, {814, 1080}}}, cor(hex(0x35457F)), {7, hex(0x1A1033, .4f), -8, -6, 4});
    forma(ret(902, 1000, 74, 92, 9), cor(hex(0xF3EDE2)), {6, hex(0x45204F, .3f), -6, -6, 4}); paint(fillM(elip(939, 1030, 14, 15)), cor(hex(0xEFC59B))); paint(fillM(ret(918, 1056, 42, 7, 3)), cor(hex(0x8A7484))); paint(fillM(ret(924, 1070, 30, 6, 3)), cor(hex(0x8A7484)));
    // cabeca oval, orelha e topete
    forma(elip(988, 660, 26, 38), cor(pele), e); Path cab = curva({{836, 452}, {940, 482}, {992, 600}, {976, 744}, {906, 838}, {812, 846}, {728, 784}, {690, 660}, {710, 530}}, true); Mask mh = forma(cab, [=](double x, double y) { return mix(hex(0xFBDDB2), pele, sm(0, 260, hypot(x - 740, y - 620))); }, e);
    Path top = curva({{700, 566}, {676, 470}, {720, 392}, {806, 356}, {900, 366}, {972, 420}, {1012, 520}, {1004, 640}, {972, 600}, {950, 540}, {880, 510}, {800, 528}, {742, 520}}, true); Est t = e; t.tr = 13; t.borda = hex(0xFFB878, .5f); forma(top, gradV(360, hex(0x7A3E3A), 640, hex(0x4A2436)), t); for (int i = 0; i < 4; i++) linha({{726 + i * 18., 500 - i * 4.}, {746 + i * 26., 428 + i * 4.}, {840 + i * 26., 396 + i * 14.}, {934 + i * 10., 450 + i * 22.}}, 7, hex(0xA9604A));
    // rosto: olhos arregalados para a tomada, sobrancelhas tortas, boca aberta
    for (double x : {764., 868.}) { paint(fillM(elip(x, 646, 41, 46)), cor(TINTA)); paint(fillM(elip(x, 646, 32, 37)), cor(hex(0xFFFAF0))); paint(fillM(elip(x - 9, 664, 13, 15)), cor(TINTA)); paint(fillM(elip(x - 5, 659, 4, 5)), cor(hex(0xffffff))); }
    linha({{722, 580}, {764, 566}, {798, 584}}, 15); linha({{838, 566}, {880, 554}, {914, 584}}, 15); linha({{808, 668}, {792, 712}, {822, 716}}, 9);
    Path boca = curva({{764, 762}, {812, 746}, {866, 758}, {858, 798}, {812, 812}, {772, 798}}, true); paint(strokeM(boca, 14, true), cor(TINTA)); Mask mb = fillM(boca); paint(mb, cor(hex(0x6A1F2E))); paint(cut(fillM(elip(818, 812, 34, 20)), mb), cor(hex(0xD9604F))); paint(cut(fillM(ret(760, 744, 110, 20)), mb), cor(hex(0xFFF7EA)));
    // suor
    for (P g : {P{716, 742}, P{722, 610}, P{952, 716}}) forma(curva({{g.x, g.y - 24}, {g.x + 13, g.y + 4}, {g.x, g.y + 16}, {g.x - 13, g.y + 4}}, true), gradV(g.y - 24, hex(0xE6F4FF), g.y + 16, hex(0x7FB4E8)), {5, hex(0, 0)});
}
// Braco e mao separados: o objeto segurado e desenhado entre os dois. mover: quanto a mao sai da pose aprovada, em px.
inline void vendedorBraco(Pos p, P mover = {0, 0}) {
    Em em(p, VENDEDOR_ANCORA);
    braco({{716, 960}, P{664, 1050} + mover * .35, P{690, 1130} + mover * .8, P{742, 1086} + mover}, 30, hex(0xD9593A));
}
inline void vendedorMao(Pos p, P mover = {0, 0}) {
    Em em(p, VENDEDOR_ANCORA);
    mao(752 + mover.x, 1072 + mover.y, 33, hex(0xEFC59B));
}
