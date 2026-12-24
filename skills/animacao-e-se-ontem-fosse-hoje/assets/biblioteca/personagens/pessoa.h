// Base dos personagens de epoca: corpo, roupa, chapeu, bigode e bracos que alcancam um ponto.
// Cada personagem e um arquivo que so escolhe os valores de Pessoa. O rosto usa as mesmas pecas de rosto/.
#pragma once
#include "vista.h"

enum Chapeu { SEM_CHAPEU, COCO, QUEPE, PALHETA, BOINA, CARTOLA, CHAPEU_FLOR, CHAPEU_PALHA, BONE_ATUAL };
enum Penteado { CURTO, COQUE, LENCO, CALVO, CRESPO, LONGO };
enum Traje { PALETO, UNIFORME, VESTIDO, SUSPENSORIO };
enum Nariz { NARIZ_L, NARIZ_RATO, NARIZ_BOLA };
enum Bigode { SEM_BIGODE, BIGODE_RATO, BIGODE_GROSSO, BIGODE_FINO, BARBA, CAVANHAQUE };
struct Pessoa {
    C pele, cabelo, roupa, roupa2, calca, corChapeu;
    double rx = 150, ry = 185, queixo = .70, orelha = 1, torso = 132, barriga = 6;
    int chapeu = SEM_CHAPEU, penteado = CURTO, traje = PALETO, nariz = NARIZ_L, bigode = SEM_BIGODE;
    bool monoculo = false, oculos = false; double luz = -1;  // lado da sombra: -1 = direita da imagem, +1 = esquerda
};
// Maos na coordenada do personagem (cabeca em 0,0). objeto: desenhado sobre os bracos e embaixo das maos.
struct Gesto { double giro = 0; P maoE{-168, 610}, maoD{168, 610}; double passo = 0; function<void()> objeto = nullptr; bool pernas = true; };
const P PES{0, 1010}, CABECA{0, 0};  // ancoras
inline P naPessoa(Pos p, P tela) { return {(tela.x - p.x) / p.escala, (tela.y - p.y) / p.escala}; }  // ponto da cena -> coordenada do personagem preso pela cabeca

// Medidas do corpo: saem da especificacao em proporcao.h, conforme o traje.
constexpr int ROUPA_DO_TRAJE[] = {ROUPA_CASACO, ROUPA_FARDA, ROUPA_VESTIDO, ROUPA_CAMISA_DENTRO};  // na ordem de Traje
inline Corpo corpoDe(const Pessoa& s) { return {s.ry, 1010, ROUPA_DO_TRAJE[s.traje]}; }

namespace pes {
inline Est est(const Pessoa& s) { Est e; e.tr = 19; e.sx = 24 * s.luz; e.sy = -14; e.desf = 11; e.sombra = hex(0x40204C, .45f); e.borda = hex(0xFFD9A0, .55f); return e; }
inline Path lados(const Ln& d, bool fechado = true) { Ln l = d; for (int i = (int)d.size() - 1; i >= 0; i--) if (fabs(d[i].x) > 1) l.push_back({-d[i].x, d[i].y}); return curva(l, fechado); }

inline void cabeca(const Pessoa& s, double g, const Pose& pose) {
    const Est e = est(s); const double rx = s.rx, ry = s.ry, d = 34 * g; const Expressao x = g < 0 ? espelha(pose.e) : pose.e;
    Achata ac({0, ry + 6}, pose.sx, pose.sy);
    if (s.penteado == LONGO) forma(lados({{0, -1.0 * ry}, {.95 * rx, -.8 * ry}, {1.2 * rx, 0}, {1.18 * rx, .8 * ry}, {.8 * rx, 1.1 * ry}, {0, 1.0 * ry}}), gradV(-ry, mix(s.cabelo, hex(0x2B1230), .15), ry, mix(s.cabelo, hex(0x2B1230), .4)), e);
    if (s.penteado == COQUE) forma(elip(-d * .8, -ry * 1.22, 74, 62), cor(s.cabelo), e);
    for (double l : {-1., 1.}) { const double some = l * g > 0 ? fabs(g) : 0; forma(elip(l * (rx + 2) - l * 34 * some + d * -.2, 22, 26 * s.orelha, 36 * s.orelha), cor(s.pele), e); if (s.orelha > 1.2 && some < .5) paint(fillM(elip(l * (rx + 8) - d * .2, 22, 13 * s.orelha, 20 * s.orelha)), cor(mix(s.pele, hex(0xD96A5A), .45))); }
    Path cab = lados({{0, -ry}, {.72 * rx, -.82 * ry}, {rx, -.2 * ry}, {.93 * rx, .3 * ry}, {s.queixo * rx, .78 * ry}, {.2 * rx, ry}});
    Mask mc = forma(cab, [=](double a, double b) { return mix(mix(s.pele, hex(0xFFF0CC), .35), s.pele, sm(0, 250, hypot(a + 30 * s.luz * -1, b + 40))); }, e);
    if (s.bigode == BARBA) { Path b = curva({{-.99 * rx, -.05 * ry}, {-.86 * rx, .34 * ry}, {-.5 * rx + d * .5, .5 * ry}, {d, .42 * ry}, {.5 * rx + d * .5, .5 * ry}, {.86 * rx, .34 * ry}, {.99 * rx, -.05 * ry}, {1.0 * rx, .5 * ry}, {.66 * rx, .98 * ry}, {0, 1.12 * ry}, {-.66 * rx, .98 * ry}, {-1.0 * rx, .5 * ry}}, true); Est q = e; q.tr = 13; forma(b, gradV(0, s.cabelo, ry, mix(s.cabelo, hex(0x2B1230), .3)), q); for (int i = -2; i <= 2; i++) linha({{i * 44., .78 * ry}, {i * 40. + 6, .92 * ry}, {i * 36., 1.03 * ry}}, 5, mix(s.cabelo, hex(0xffffff), .2)); }
    if (s.bigode == CAVANHAQUE) forma(curva({{d - 26, .84 * ry}, {d + 26, .84 * ry}, {d + 20, 1.1 * ry}, {d, 1.2 * ry}, {d - 20, 1.1 * ry}}, true), cor(s.cabelo), {11, hex(0x2B1230, .35f), -5, -5, 3});
    // cabelo
    Est t = e; t.tr = 13; t.borda = hex(0xFFD0A0, .35f);
    if (s.penteado != CALVO) {
        const double baixo = s.penteado == CURTO ? 6 : 60; const C cc = s.penteado == LENCO ? s.corChapeu : s.cabelo;
        Path cap = curva({{-1.05 * rx, baixo}, {-1.08 * rx, -.45 * ry}, {-.72 * rx, -.98 * ry}, {0, -1.14 * ry}, {.72 * rx, -.98 * ry}, {1.08 * rx, -.45 * ry}, {1.05 * rx, baixo}, {.88 * rx, -28}, {.74 * rx + d * .3, -.5 * ry}, {.1 * rx + d, -.62 * ry}, {-.1 * rx + d, -.61 * ry}, {-.74 * rx + d * .3, -.5 * ry}, {-.88 * rx, -28}}, true);
        forma(cap, gradV(-ry * 1.1, mix(cc, hex(0xffffff), .12), 0, mix(cc, hex(0x2B1230), .3)), t);
        if (s.penteado == CRESPO) for (int i = 0; i < 11; i++) { const double a = PI * (1.06 + i * .088), x = cos(a) * rx * 1.02, y = sin(a) * ry * 1.02; forma(elip(x, y, 27, 25), cor(mix(cc, hex(0xffffff), .05)), {11, hex(0x2B1230, .3f), -6, -6, 4}); } if (s.penteado == CRESPO) paint(fillM(curva({{-.93 * rx, -30}, {-.98 * rx, -.5 * ry}, {-.6 * rx, -.96 * ry}, {0, -1.08 * ry}, {.6 * rx, -.96 * ry}, {.98 * rx, -.5 * ry}, {.93 * rx, -30}, {.72 * rx + d * .3, -.53 * ry}, {d, -.64 * ry}, {-.72 * rx + d * .3, -.53 * ry}}, true)), cor(mix(cc, hex(0xffffff), .05)));
        if (s.penteado == LENCO) { for (int i = 0; i < 9; i++) { double a = -PI * (.12 + i * .095); paint(fillM(elip(cos(a) * rx * .9, sin(a) * ry * .86, 9, 9)), cor(hex(0xFFF3DC))); } forma(curva({{-1.0 * rx, 60}, {-1.28 * rx, 92}, {-1.16 * rx, 128}, {-.94 * rx, 86}}, true), cor(cc), t); }
        else if (s.penteado != CRESPO) for (int i = 0; i < 3; i++) linha({{-.6 * rx + i * 34. + d, -.72 * ry}, {-.35 * rx + i * 38. + d, -.95 * ry + i * 4}, {.2 * rx + i * 36. + d, -.86 * ry + i * 6}}, 6, mix(cc, hex(0xffffff), .28));
    } else for (double l : {-1., 1.}) forma(curva({{l * 1.02 * rx, 20}, {l * 1.1 * rx, -40}, {l * .98 * rx, -86}, {l * .86 * rx, -40}}, true), cor(s.cabelo), t);
    // chapeu: a aba fica acima das sobrancelhas
    const C ch = s.corChapeu, chE = mix(ch, hex(0x1E1026), .45); const double ab = -.62 * ry;
    if (s.chapeu == COCO) { forma(lados({{0, ab - 175}, {.62 * rx, ab - 150}, {.92 * rx, ab - 60}, {.93 * rx, ab + 4}}), gradV(ab - 170, mix(ch, hex(0xffffff), .12), ab, chE), e); paint(fillM({{{-.93 * rx, ab - 44}, {.93 * rx, ab - 44}, {.94 * rx, ab - 6}, {-.94 * rx, ab - 6}}}), cor(s.roupa2)); forma(elip(d * .3, ab, 1.34 * rx, 25), cor(ch), e); }
    if (s.chapeu == PALHETA) { forma({{{-.86 * rx, ab - 96}, {.86 * rx, ab - 96}, {.9 * rx, ab}, {-.9 * rx, ab}}}, cor(ch), e); paint(fillM({{{-.87 * rx, ab - 58}, {.87 * rx, ab - 58}, {.9 * rx, ab - 14}, {-.9 * rx, ab - 14}}}), cor(s.roupa2)); forma(elip(d * .3, ab, 1.38 * rx, 24), cor(ch), e); }
    if (s.chapeu == QUEPE) { forma(curva({{-.95 * rx, ab + 6}, {-1.0 * rx, ab - 60}, {-1.12 * rx, ab - 128}, {0, ab - 158}, {1.12 * rx, ab - 128}, {1.0 * rx, ab - 60}, {.95 * rx, ab + 6}, {0, ab + 18}}, true), gradV(ab - 150, mix(ch, hex(0xffffff), .10), ab, chE), e); paint(strokeM(curva({{-.97 * rx, ab - 34}, {0, ab - 20}, {.97 * rx, ab - 34}}), 13), cor(hex(0xE9B53C))); forma(elip(d, ab - 84, 25, 28), cor(hex(0xF0B53C)), {8, hex(0x7A3A20, .4f), -5, -5, 3}); forma(curva({{-.86 * rx + d, ab - 4}, {d, ab + 10}, {.86 * rx + d, ab - 4}, {.7 * rx + d, ab + 26}, {d, ab + 38}, {-.7 * rx + d, ab + 26}}, true), cor(hex(0x2C2038)), {10, hex(0, 0)}); }
    if (s.chapeu == BOINA) { forma(curva({{-1.06 * rx, ab + 6}, {-1.16 * rx, ab - 58}, {-.5 * rx, ab - 118}, {.5 * rx, ab - 112}, {1.18 * rx, ab - 50}, {1.04 * rx, ab + 8}, {0, ab - 8}}, true), gradV(ab - 110, mix(ch, hex(0xffffff), .12), ab, chE), e); forma(curva({{-.6 * rx + d, ab}, {d, ab - 6}, {.6 * rx + d, ab}, {.5 * rx + d, ab + 24}, {-.5 * rx + d, ab + 24}}, true), cor(chE), {10, hex(0, 0)}); }
    if (s.chapeu == CARTOLA) { forma({{{-.8 * rx, ab - 205}, {.8 * rx, ab - 205}, {.74 * rx, ab - 100}, {.8 * rx, ab}, {-.8 * rx, ab}, {-.74 * rx, ab - 100}}}, gradH(-rx, mix(ch, hex(0xffffff), .2), rx, chE), e); paint(fillM({{{-.79 * rx, ab - 52}, {.79 * rx, ab - 52}, {.8 * rx, ab - 10}, {-.8 * rx, ab - 10}}}), cor(s.roupa2)); forma(elip(d * .3, ab, 1.26 * rx, 23), cor(ch), e); }
    if (s.chapeu == CHAPEU_PALHA) { const auto palha = [=](double x, double y) { return mix(ch, hex(0x9A6A34), fabs(fmod(x * .5 + y + 3000, 18) - 9) < 2 ? .4 : 0); }; forma(lados({{0, ab - 130}, {.55 * rx, ab - 118}, {.8 * rx, ab - 40}, {.84 * rx, ab}}), palha, e); paint(fillM({{{-.83 * rx, ab - 34}, {.83 * rx, ab - 34}, {.84 * rx, ab - 6}, {-.84 * rx, ab - 6}}}), cor(s.roupa2)); forma(curva({{-1.7 * rx, ab + 10}, {-.9 * rx, ab - 24}, {0, ab - 28}, {.9 * rx, ab - 24}, {1.7 * rx, ab + 10}, {.9 * rx, ab + 22}, {0, ab + 26}, {-.9 * rx, ab + 22}}, true), palha, e); }
    if (s.chapeu == CHAPEU_FLOR) { forma(lados({{0, ab - 104}, {.6 * rx, ab - 96}, {.86 * rx, ab - 34}, {.88 * rx, ab}}), cor(ch), e); forma(curva({{-1.62 * rx, ab - 14}, {-.9 * rx, ab - 34}, {0, ab - 32}, {.9 * rx, ab - 40}, {1.62 * rx, ab - 34}, {.9 * rx, ab + 14}, {0, ab + 22}, {-.9 * rx, ab + 18}}, true), gradV(ab - 40, mix(ch, hex(0xffffff), .15), ab + 20, chE), e); paint(strokeM(curva({{-.88 * rx, ab - 38}, {0, ab - 28}, {.88 * rx, ab - 42}}), 22), cor(s.roupa2)); const C fl[3] = {hex(0xD9594A), hex(0xF3D9B4), hex(0xE9A0A8)}; for (int i = 0; i < 5; i++) { const P c{(.28 + .16 * i) * rx, ab - 66 - 22. * (i % 2)}; Path r; for (int k = 0; k < 5; k++) { const double a = k * 2 * PI / 5 + i; junta(r, elip(c.x + cos(a) * 14, c.y + sin(a) * 14, 14, 14)); } forma(r, cor(fl[i % 3]), {8, hex(0x2B1230, .25f), -4, -4, 3}); paint(fillM(elip(c.x, c.y, 8, 8)), cor(hex(0xF0C050))); } }
    if (s.chapeu == BONE_ATUAL) { forma(lados({{0, ab - 128}, {.7 * rx, ab - 108}, {1.02 * rx, ab - 30}, {1.04 * rx, ab + 6}}), gradV(ab - 130, mix(ch, hex(0xffffff), .12), ab, chE), e); forma(curva({{-.9 * rx + d, ab}, {d, ab - 14}, {.9 * rx + d, ab}, {.74 * rx + d, ab + 26}, {d, ab + 34}, {-.74 * rx + d, ab + 26}}, true), cor(chE), {10, hex(0, 0)}); }
    // rosto
    for (double l : {-1., 1.}) bochecha({l * 92 + d * .8, 78}, 38, 26, .15 + .6 * x.extras.corado);
    EstiloOlho oE{34, 38, 12, 14, true}, oD = oE; oE.rx *= 1 - .12 * max(0., -g); oD.rx *= 1 - .12 * max(0., g); Olho a = x.oE, b = x.oD; a.ox += .3 * g; b.ox += .3 * g;
    const double xE = -54 + d, xD = 54 + d; olho({xE, 8}, oE, a, -1); olho({xD, 8}, oD, b, 1);
    const EstiloSobrancelha sb{36, 16, s.penteado == CALVO || s.penteado == CURTO ? mix(s.cabelo, TINTA, .55) : TINTA, 10}; sobrancelha({xE, -58}, sb, x.sE, -1); sobrancelha({xD, -58}, sb, x.sD, 1);
    const bool big = s.bigode != SEM_BIGODE && s.bigode != CAVANHAQUE; const P bc{d * .9, big ? .67 * ry : .61 * ry};
    boca(bc, {54, big ? .56 : .62, 12}, x.boca);
    if (s.bigode == BIGODE_RATO && x.boca.abre < 6) for (double l : {-13., 1.}) forma(ret(bc.x + l, bc.y - 1, 12, 17, 3), cor(hex(0xFFF7EA)), {4, hex(0, 0)});
    const double ny = 52;
    if (s.nariz == NARIZ_L) linha({{d - 2, 26}, {d + 14 * (g < 0 ? -1 : 1), ny + 8}, {d - 12 * (g < 0 ? -1 : 1), ny + 12}}, 9);
    if (s.nariz == NARIZ_BOLA) forma(elip(d * 1.35, ny + 4, 31, 26), cor(mix(s.pele, hex(0xD9604F), .28)), {9, hex(0x40204C, .3f), 7 * s.luz, -6, 4});
    if (s.bigode == BIGODE_GROSSO) forma(curva({{d, ny + 26}, {d + 46, ny + 20}, {d + 96, ny + 34}, {d + 118, ny + 8}, {d + 104, ny + 56}, {d + 46, ny + 56}, {d, ny + 42}, {d - 46, ny + 56}, {d - 104, ny + 56}, {d - 118, ny + 8}, {d - 96, ny + 34}, {d - 46, ny + 20}}, true), cor(s.cabelo), {10, hex(0x2B1230, .35f), -5, -5, 3});
    if (s.bigode == BIGODE_RATO) for (double l : {-1., 1.}) for (int i = 0; i < 3; i++) linha({{d * 1.3 + l * 26, ny + 22 + i * 5.}, {d * 1.1 + l * 74, ny + 6 + i * 17.}, {d + l * 116, ny - 6 + i * 26.}}, 8);
    if (s.bigode == BIGODE_FINO) for (double l : {-1., 1.}) forma(curva({{d, ny + 28}, {d + l * 40, ny + 24}, {d + l * 78, ny + 30}, {d + l * 104, ny + 4}, {d + l * 98, ny + 38}, {d + l * 60, ny + 46}, {d + l * 20, ny + 44}}, true), cor(s.cabelo), {9, hex(0x2B1230, .3f), -4, -4, 3});
    if (s.oculos || s.monoculo) for (int k = s.oculos ? 0 : 1; k < 2; k++) { const double cx = k ? xD : xE; paint(strokeM(elip(cx, 10, 45, 47), 13, true), cor(TINTA)); paint(strokeM(elip(cx, 10, 45, 47), 6, true), cor(hex(0xD9A84A))); if (s.oculos && k) linha({{xE + 45, 4}, {(xE + xD) / 2, -4}, {xD - 45, 4}}, 9, TINTA, false); }
    if (s.nariz == NARIZ_RATO) { forma(curva({{d * 1.2, 32}, {d * 1.4 + 25, ny + 10}, {d * 1.5, ny + 30}, {d * 1.4 - 25, ny + 10}}, true), cor(s.pele), {9, hex(0x40204C, .3f), 7 * s.luz, -6, 4}); forma(elip(d * 1.5, ny + 18, 17, 13), cor(hex(0xE0736B)), {6, hex(0, 0)}); paint(fillM(elip(d * 1.5 - 5, ny + 13, 5, 3.5)), cor(hex(0xFFE3DA))); }
    for (double l : {-1., 1.}) gota({d + l * 80, 74}, .95 * x.extras.lagrima);
    gota({-rx * .86, -30}, x.extras.suor); gota({rx * .8, 96}, x.extras.suor); marcaRaiva({.62 * rx, -.72 * ry}, .8 * x.extras.raiva);
}
// a mesma cabeca, vista por tras
inline void cabecaTras(const Pessoa& s, const Pose& pose) {
    const Est e = est(s); const double rx = s.rx, ry = s.ry; Achata ac({0, ry + 6}, pose.sx, pose.sy); const bool coberto = s.penteado == LENCO; const C cc = coberto ? s.corChapeu : s.cabelo;
    for (double l : {-1., 1.}) forma(elip(l * (rx + 2), 22, 24 * s.orelha, 36 * s.orelha), cor(s.pele), e);
    forma(lados({{0, -ry}, {.72 * rx, -.82 * ry}, {rx, -.2 * ry}, {.93 * rx, .3 * ry}, {s.queixo * rx, .78 * ry}, {.2 * rx, ry}}), cor(mix(s.pele, hex(0x8A4B4A), .14)), e);
    const double b = s.penteado == LONGO ? 1.1 : coberto ? .62 : s.penteado == COQUE ? .42 : .5; if (s.penteado == CALVO) forma(lados({{0, .02 * ry}, {.7 * rx, -.02 * ry}, {1.05 * rx, -.2 * ry}, {1.0 * rx, .25 * ry}, {.6 * rx, .5 * ry}, {0, .52 * ry}}), cor(cc), e); else forma(lados({{0, -1.14 * ry}, {.72 * rx, -.98 * ry}, {1.08 * rx, -.45 * ry}, {1.05 * rx, .1 * ry}, {.8 * rx, b * ry}, {0, (b + .06) * ry}}), gradV(-ry, mix(cc, hex(0xffffff), .10), ry * .6, mix(cc, hex(0x2B1230), .35)), e);
    if (coberto) { for (int i = 0; i < 14; i++) paint(fillM(elip(-.8 * rx + (i % 5) * .4 * rx + (i / 5 % 2) * 26, -.75 * ry + (i / 5) * .42 * ry, 9, 9)), cor(hex(0xFFF3DC))); forma(curva({{-14, .5 * ry}, {-74, .82 * ry}, {-44, 1.02 * ry}, {0, .66 * ry}, {44, 1.02 * ry}, {74, .82 * ry}, {14, .5 * ry}}, true), cor(cc), e); }
    if (s.penteado == COQUE) forma(elip(0, -.35 * ry, 82, 76), cor(mix(cc, hex(0xffffff), .06)), e);
    if (!coberto && s.penteado != CALVO) for (int i = -2; i <= 2; i++) linha({{i * 44., -.4 * ry}, {i * 50., .05 * ry}, {i * 40., .36 * ry}}, 6, mix(cc, hex(0xffffff), .22));
    const C ch = s.corChapeu, chE = mix(ch, hex(0x1E1026), .45); const double ab = -.40 * ry, h = s.chapeu == CARTOLA ? 215 : s.chapeu == COCO ? 185 : 140;
    if (s.chapeu == COCO || s.chapeu == CHAPEU_PALHA || s.chapeu == CHAPEU_FLOR) forma(lados({{0, ab - h}, {.62 * rx, ab - h + 22}, {.95 * rx, ab - 60}, {.96 * rx, ab + 4}}), gradV(ab - h, mix(ch, hex(0xffffff), .12), ab, chE), e);
    if (s.chapeu == CARTOLA || s.chapeu == PALHETA) forma({{{-.86 * rx, ab - h + 30}, {.86 * rx, ab - h + 30}, {.9 * rx, ab}, {-.9 * rx, ab}}}, cor(ch), e);
    if (s.chapeu == COCO || s.chapeu == CARTOLA || s.chapeu == PALHETA || s.chapeu == CHAPEU_PALHA || s.chapeu == CHAPEU_FLOR) { paint(fillM({{{-.94 * rx, ab - 44}, {.94 * rx, ab - 44}, {.95 * rx, ab - 6}, {-.95 * rx, ab - 6}}}), cor(s.roupa2)); forma(elip(0, ab, (s.chapeu == CHAPEU_PALHA || s.chapeu == CHAPEU_FLOR ? 1.66 : 1.34) * rx, 27), cor(ch), e); }
    if (s.chapeu == QUEPE) { forma(curva({{-.98 * rx, ab + 6}, {-1.0 * rx, ab - 60}, {-1.12 * rx, ab - 128}, {0, ab - 158}, {1.12 * rx, ab - 128}, {1.0 * rx, ab - 60}, {.98 * rx, ab + 6}, {0, ab + 18}}, true), gradV(ab - 150, mix(ch, hex(0xffffff), .10), ab, chE), e); paint(strokeM(curva({{-.98 * rx, ab - 34}, {0, ab - 22}, {.98 * rx, ab - 34}}), 13), cor(hex(0xE9B53C))); }
    if (s.chapeu == BOINA || s.chapeu == BONE_ATUAL) forma(curva({{-1.06 * rx, ab + 6}, {-1.18 * rx, ab - 58}, {-.5 * rx, ab - 126}, {.5 * rx, ab - 126}, {1.18 * rx, ab - 58}, {1.06 * rx, ab + 6}, {0, ab + 20}}, true), gradV(ab - 110, mix(ch, hex(0xffffff), .12), ab, chE), e);
}
inline void corpo(const Pessoa& s, const Gesto& q) {
    const Est e = est(s); const double t = s.torso, b = s.barriga, d = 26 * q.giro; const Corpo med = corpoDe(s); const double sai = med.yBarra(); const bool saia = s.traje == VESTIDO, dentro = s.traje == SUSPENSORIO; const C roE = mix(s.roupa, hex(0x24123A), .32);
    P tz[2]; const Est ec{15, hex(0x1F1840, .45f), 14 * s.luz, -6, 8}; const Sh cc = gradV(sai, s.calca, 960, mix(s.calca, hex(0x1F1840), .3)); auto veste = [&](double meia, double y) { calca(0, meia, y, med.yGancho(), tz[0], tz[1], 41, cc, ec, q.pernas); };
    for (double l : {-1., 1.}) { double f = l * sin(q.passo), sobe = max(0., l * cos(q.passo)) * (q.passo != 0 ? 34 : 0), a = l * 62 + f * 46 * (q.passo != 0), topo = sai - 60; tz[l > 0] = {a, 958 - sobe};
        if (saia && q.pernas) forma({{{l * 60 - 40, topo}, {l * 60 + 40, topo}, {a + 32, 958 - sobe}, {a - 32, 958 - sobe}}}, cor(s.pele), {15, hex(0x1F1840, .45f), 14 * s.luz, -6, 8}); if (q.pernas) forma(elip(a + 16 * (q.giro >= 0 ? 1 : -1) * min(1., fabs(q.giro) + .2), 978 - sobe, 62, 32), cor(hex(0x5B3426)), {15, hex(0x2B1230, .5f), 12 * s.luz, -10, 7}); }
    if (!saia && !dentro) veste(t + b * .8 - 12, sai - 60);
    forma(ret(-32, 150, 64, 90), cor(mix(s.pele, hex(0x8A4B4A), .35)), {16, hex(0, 0)});
    Path tr = s.traje == VESTIDO ? lados({{0, 196}, {.6 * t, 212}, {t, 330}, {.86 * t, 500}, {1.22 * t, sai - 180}, {1.45 * t, sai}, {.5 * t, sai + 14}}) : lados({{0, 194}, {.62 * t, 208}, {t, 320}, {t + b, 320 + (sai - 320) * .55}, {t + b * .8, sai}, {.4 * t, sai + 8}});
    Mask m = forma(tr, gradV(240, s.roupa, 780, roE), e); auto den = [&](const Path& p, const Sh& c, double w = 12) { if (w > 0) paint(cut(strokeM(p, w, true), m), cor(TINTA)); paint(cut(fillM(p), m), c); };
    if (s.traje == PALETO) {
        den({{{d - 62, 190}, {d + 62, 190}, {d + 48, 560}, {d + 76, 740}, {d - 76, 740}, {d - 48, 560}}}, gradV(300, s.roupa2, 740, mix(s.roupa2, hex(0x24123A), .3))); den({{{d - 48, 190}, {d + 48, 190}, {d, 330}}}, cor(hex(0xF5EBDB)), 9);
        for (double l : {-1., 1.}) den({{{d + l * 30, 214}, {d + l * 74, 226}, {d + l * 100, 330}, {d + l * 60, 400}}}, cor(mix(s.roupa, hex(0xffffff), .10)), 9);
        forma(curva({{d, 232}, {d + 42, 214}, {d + 42, 256}, {d, 244}, {d - 42, 256}, {d - 42, 214}}, true), cor(hex(0xC9402F)), {8, hex(0x2B1230, .3f), -4, -4, 3});
        for (int i = 0; i < 3; i++) paint(fillM(elip(d, 390 + i * 76., 9, 9)), cor(hex(0xF0C860))); linha({{d - 58, 520}, {d - 30, 556}, {d, 540}}, 7, hex(0xF0C860), false);
    } else if (s.traje == UNIFORME) {
        den({{{d - 6, 190}, {d + 6, 190}, {d + 6, 760}, {d - 6, 760}}}, cor(TINTA), 0); for (int i = 0; i < 4; i++) for (double l : {-1., 1.}) { paint(fillM(elip(d + l * 40, 290 + i * 64., 14, 14)), cor(TINTA)); paint(fillM(elip(d + l * 40, 290 + i * 64., 10, 10)), cor(hex(0xF0C050))); }
        den({{{d - 56, 180}, {d + 56, 180}, {d + 50, 236}, {d, 252}, {d - 50, 236}}}, cor(s.roupa2), 9); const double ct = med.yCintura(); den(ret(-t - 40, ct, 2 * t + 80, 38), cor(hex(0x4A2C26)), 9); den(ret(d - 26, ct - 6, 52, 50, 6), cor(hex(0xF0C050)), 9);
    } else if (s.traje == VESTIDO) {
        den(curva({{d - 58, 372}, {d + 58, 372}, {d + 80, 520}, {d + 118, sai - 36}, {d - 118, sai - 36}, {d - 80, 520}}, true), gradV(370, s.roupa2, 860, mix(s.roupa2, hex(0x7A4A50), .35))); den(ret(-t - 20, 490, 2 * t + 40, 30), cor(mix(s.roupa2, hex(0x7A4A50), .25)), 9); den({{{d - 44, 190}, {d + 44, 190}, {d, 300}}}, cor(hex(0xF5EBDB)), 9);
    } else {
        for (double l : {-1., 1.}) den(curva({{d + l * 66 - 13, 180}, {d + l * 66 + 13, 180}, {d + l * 74 + 13, 740}, {d + l * 74 - 13, 740}}, true), cor(s.roupa2), 9); linha({{d, 226}, {d + 4, 400}, {d, sai}}, 6, TINTA, false); den({{{d - 46, 184}, {d + 46, 184}, {d, 268}}}, cor(mix(s.roupa, hex(0xffffff), .35)), 9);
        veste(t + b * .9 + 3, med.yCintura()); linha({{-t - b * .9, med.yCintura() + 32}, {0, med.yCintura() + 36}, {t + b * .9, med.yCintura() + 32}}, 6, TINTA, false); for (double l : {-1., 1.}) paint(fillM(elip(d + l * 72, med.yCintura() + 16, 9, 9)), cor(hex(0xF0C860)));
    }
}
// ombro -> cotovelo -> mao, com o cotovelo para fora
inline void umBraco(const Pessoa& s, double l, P mao) {
    const P o{l * (s.torso - 22), 270}; P v = mao - o; double L = hypot(v.x, v.y); const double A = 196; double h = L < 2 * A ? sqrt(A * A - L * L / 4) : 0; P n = L > 1 ? P{-v.y / L, v.x / L} : P{l, 0}; if (n.x * l < 0 || (fabs(n.x) < .2 && n.y < 0)) n = n * -1.; P c = o + v * .5 + n * (h * .82);
    braco({o, o + (c - o) * .55 + n * (h * .06), c, c + (mao - c) * .5 + n * (h * .05), mao}, 32, s.traje == SUSPENSORIO ? mix(s.roupa, hex(0xffffff), .06) : s.roupa);
}
}  // namespace pes

// Personagem inteiro preso pela cabeca (padrao) ou pelos pes.
inline void pessoa(Pos p, const Pessoa& s, const Gesto& q, const Pose& pose, P ancora = CABECA) {
    Em em(p, ancora); pes::corpo(s, q); pes::cabeca(s, q.giro, pose);
    pes::umBraco(s, -1, q.maoE); pes::umBraco(s, 1, q.maoD); if (q.objeto) q.objeto(); mao(q.maoE.x, q.maoE.y, 33, s.pele); mao(q.maoD.x, q.maoD.y, 33, s.pele);
}
