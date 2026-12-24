// Elenco de "As formigas no tribunal": frades, juiz, defensor e sauvas. Rostos inventados. Habito e batina aproximados.
#pragma once
#include "figura_vestida.h"

enum Veste { HABITO, JUIZ, DEFENSOR };
struct Clero { Gente g; int tipo; };

// ---------- cabecas ----------
inline void tonsura(const Pessoa& s, double g, const Pose& pose) {  // coroa de cabelo em volta da careca raspada
    Achata ac({0, s.ry + 6}, pose.sx, pose.sy); const double rx = s.rx, ry = s.ry, d = 34 * g; Est e; e.tr = 13; e.sx = -20; e.sy = -12; e.desf = 8; e.borda = hex(0xFFD0A0, .35f);
    Ln cima, baixo; for (int i = 0; i <= 14; i++) { const double u = -1 + i / 7., c = sqrt(max(0., 1 - u * u)); cima.push_back({u * 1.07 * rx + d * c * .5, -.18 * ry - .66 * ry * pow(c, .62)}); baixo.push_back({u * 1.03 * rx + d * c * .5, .10 * ry - .70 * ry * pow(c, .42) + (i % 2 ? 9 : -5) * c}); }
    Ln t = cima; for (int i = 14; i >= 0; i--) t.push_back(baixo[i]); forma(curva(t, true), gradV(-ry, mix(s.cabelo, hex(0xffffff), .12), 0, mix(s.cabelo, hex(0x2B1230), .25)), e);
    paint(soft(fillM(elip(-30 + d * .5, -.90 * ry, 34, 9, -.15)), 4), cor(hex(0xFFFFFF, .5f)));  // brilho da careca
}
inline void barrete(const Pessoa& s, double g, const Pose& pose) {  // barrete preto de quatro pontas, com pompom
    Achata ac({0, s.ry + 6}, pose.sx, pose.sy); const double rx = s.rx, y = -.60 * s.ry, d = 30 * g; Est e; e.tr = 14; e.sx = -20; e.sy = -12; e.desf = 8; e.borda = hex(0xFFD0A0, .35f); const C c = hex(0x3A3048);
    forma({{{-.98 * rx, y}, {-1.06 * rx, y - 128}, {-.5 * rx, y - 108}, {d, y - 146}, {.5 * rx, y - 108}, {1.06 * rx, y - 128}, {.98 * rx, y}}}, gradV(y - 140, mix(c, hex(0xffffff), .14), y, c), e);
    for (double u : {-.5, .5}) linha({{u * rx, y - 104}, {u * 1.02 * rx, y - 8}}, 6, TINTA, false); linha({{d, y - 142}, {d, y - 8}}, 6, TINTA, false);
    forma(elip(d, y - 156, 26, 22), cor(hex(0x7A3550)), {11, hex(0x2B1230, .3f), -5, -5, 3});
}
inline void pena(const Pessoa& s) { Est e; e.tr = 10; e.sx = -6; e.sy = -5; e.desf = 3; forma(curva({{s.rx * .92, 10}, {s.rx * 1.12, -70}, {s.rx * 1.5, -190}, {s.rx * 1.66, -262}, {s.rx * 1.22, -180}, {s.rx * .98, -70}}, true), cor(hex(0xF7F0E2)), e); linha({{s.rx * .9, 24}, {s.rx * 1.18, -90}, {s.rx * 1.6, -240}}, 5, hex(0x9A8A80), false); }

inline Figurino batina(C c) { Figurino f; f.peca = CAMISETA; f.curta = false; f.cor = c; f.detalhe = c; f.saia = true; f.corSaia = c; f.saiaAte = 1660; f.calcado = CHINELO; f.corCalcado = hex(0x6B3B2A); return f; }
inline Clero clero(const wchar_t* nome, Pessoa r, C pano, int tipo, double alt, double larg, double cab = 1) {
    Gente g{nome, r, batina(pano), alt, larg, cab}; if (tipo == JUIZ) g.roupa.cor = g.roupa.detalhe = hex(0x3A3344); if (tipo != HABITO) { g.roupa.calcado = SOCIAL; g.roupa.corCalcado = hex(0x2E222A); g.roupa.saiaAte = 1684; }
    g.propria = [r, tipo](double w, const Pose& p0) { Pose p = p0; if (tipo != DEFENSOR) p.e.extras.raiva = 0; Origem o({0, -r.ry}, 1); if (tipo == DEFENSOR) pena(r); pes::cabeca(r, w, p); if (tipo == HABITO) tonsura(r, w, p); if (tipo == JUIZ) barrete(r, w, p); }; return {g, tipo};
}
// quatro frades, cada um com um corpo e um rosto
inline const Clero& frade(int i) {
    static const Clero v[4] = {
        clero(L"FREI GORDO", {.pele = hex(0xEFC59B), .cabelo = hex(0x7A4A30), .rx = 164, .ry = 172, .queixo = .84, .orelha = 1.1, .penteado = CALVO, .nariz = NARIZ_BOLA}, hex(0x8A6A4E), HABITO, .95, 1.22, 1.04),
        clero(L"FREI MAGRO", {.pele = hex(0xE3AC80), .cabelo = hex(0x3B2A2C), .rx = 128, .ry = 206, .queixo = .60, .orelha = 1.2, .penteado = CALVO, .nariz = NARIZ_L}, hex(0x7A6656), HABITO, 1.07, .90),
        clero(L"FREI NOVO", {.pele = hex(0x9A6240), .cabelo = hex(0x2A1C22), .rx = 144, .ry = 180, .queixo = .68, .orelha = 1.0, .penteado = CALVO, .nariz = NARIZ_BOLA}, hex(0x8F7358), HABITO, .98, .98),
        clero(L"FREI VELHO", {.pele = hex(0xE9B98E), .cabelo = hex(0xD9D2CC), .rx = 146, .ry = 186, .queixo = .70, .orelha = 1.35, .penteado = CALVO, .nariz = NARIZ_L, .bigode = BARBA}, hex(0x74624F), HABITO, .93, 1.0)};
    return v[i];
}
inline const Clero& juiz() { static const Clero c = clero(L"JUIZ", {.pele = hex(0xEDBE95), .cabelo = hex(0xCFC8C8), .rx = 150, .ry = 200, .queixo = .72, .orelha = 1.1, .penteado = CURTO, .nariz = NARIZ_BOLA}, hex(0x3A3344), JUIZ, 1.04, 1.12); return c; }
inline const Clero& defensor() { static const Clero c = clero(L"DEFENSOR", {.pele = hex(0xB87A50), .cabelo = hex(0x2E1D26), .rx = 138, .ry = 188, .queixo = .64, .orelha = 1.0, .penteado = CRESPO, .nariz = NARIZ_L, .bigode = BIGODE_FINO}, hex(0x2F4A5C), DEFENSOR, 1.0, .96); return c; }

// ---------- pecas por cima do tronco ----------
inline void sobreVeste(int tipo, C pano, const Vista3& v, double bal) {
    const double cx = v.cx, d = -44 * v.sen, q = max(.55, fabs(v.cs)); Est e; e.tr = 14; e.sx = -22; e.sy = -12; e.desf = 10; e.sombra = hex(0x2A1848, .40f); e.borda = hex(0xFFE2B0, .35f);
    if (tipo == HABITO) {
        forma(curva({{cx - 116 * q, 884}, {cx - 60 * q, 852}, {cx + 60 * q, 852}, {cx + 116 * q, 884}, {cx + 126 * q, 936}, {cx + 70 * q + d * .3, 972}, {cx + d * .4, 984}, {cx - 70 * q + d * .3, 972}, {cx - 126 * q, 936}}, true), gradV(850, mix(pano, hex(0xffffff), .10), 984, mix(pano, hex(0x2A1848), .06)), {11, hex(0x2A1848, .22f), -10, -8, 8});
        linha({{cx - 74 * q, 886}, {cx + d * .5, 920}, {cx + 74 * q, 886}}, 9, mix(pano, hex(0x1C0E30), .55));
        const C c = hex(0xF1E4C6); Ln r; for (int i = -6; i <= 6; i++) { const double u = i / 6.; r.push_back({cx + u * 126 * hypot(v.cs, .74 * v.sen), 1228 + 12 * (1 - u * u)}); } paint(strokeM({r}, 37), cor(TINTA)); paint(strokeM({r}, 25), cor(c)); for (int i = 1; i < 12; i++) linha({{r[i].x - 5, r[i].y - 11}, {r[i].x + 5, r[i].y + 11}}, 4, hex(0xB89A6A), false);
        const double x = cx + 52 * q + d; for (int k = 0; k < 2; k++) { const double x0 = x + k * 24, fim = 1500 - k * 70; Ln l = curva({{x0, 1238}, {x0 + 6 + 8 * bal, 1340}, {x0 + 4 + 22 * bal, fim}})[0]; paint(strokeM({l}, 27), cor(TINTA)); paint(strokeM({l}, 16), cor(c)); for (int n = 0; n < 3; n++) { const P p = l[l.size() * (n + 2) / 5]; forma(elip(p.x, p.y, 14, 11), cor(c), {8, hex(0x6A4A3A, .3f), -4, -4, 3}); } }  // cordao com tres nos
    } else if (tipo == JUIZ) {
        const C m = hex(0x453A4E); forma(curva({{cx - 78 * q, 868}, {cx + 78 * q, 868}, {cx + 150 * q, 950}, {cx + 156 * q, 1080}, {cx + d, 1130}, {cx - 156 * q, 1080}, {cx - 150 * q, 950}}, true), cor(m), e); linha({{cx + d * .7, 890}, {cx + d, 1126}}, 6, TINTA, false); for (int i = 0; i < 5; i++) paint(fillM(elip(cx + d * .8 + 14, 984 + i * 36, 8, 8)), cor(hex(0xB04A62)));
        forma(ret(cx - 52 * q, 860, 104 * q, 36, 8), cor(hex(0xF7F0E2)), {10, hex(0, 0)});
        for (double l : {-1., 1.}) forma({{{cx + d * .7 + l * 3, 890}, {cx + d * .7 + l * 34, 890}, {cx + d + l * 42, 972}, {cx + d + l * 5, 972}}}, cor(hex(0xF7F0E2)), {10, hex(0x6A4A6A, .28f), -6, -6, 4});  // volta branca, sem cruz de bispo
    } else {
        linha({{cx + d, 900}, {cx + d, 1640}}, 5, mix(pano, hex(0x120C2C), .6), false); for (int i = 0; i < 8; i++) paint(fillM(elip(cx + d + 12, 1010 + i * 52, 7, 7)), cor(mix(pano, hex(0xffffff), .45)));
        forma(ret(cx - 56 * q, 858, 112 * q, 34, 8), cor(hex(0xF7F0E2)), {10, hex(0, 0)}); for (double l : {-1., 1.}) forma({{{cx + d * .7 + l * 3, 886}, {cx + d * .7 + l * 34, 886}, {cx + d + l * 44, 984}, {cx + d + l * 5, 984}}}, cor(hex(0xF7F0E2)), {10, hex(0x6A4A6A, .28f), -6, -6, 4});  // volta branca
        Ln r; for (int i = -6; i <= 6; i++) { const double u = i / 6.; r.push_back({cx + u * 126 * hypot(v.cs, .74 * v.sen), 1228 + 12 * (1 - u * u)}); } paint(strokeM({r}, 50), cor(TINTA)); paint(strokeM({r}, 38), cor(mix(pano, hex(0x120C2C), .35)));
    }
}
// maos que seguram algo: palma e dedos sao UMA silhueta, como nas maos da biblioteca
inline void maoUnida(const Path& p, C pele, const Path& riscos, double k) { auto j = [&](bool t) { Mask f = fillM(p); return lisa(t ? uniao(f, strokeM(p, 21 * traco, true)) : f, 2.6 * k); }; paint(j(true), cor(TINTA)); const Mask m = j(false); paint(m, cor(pele)); paint(cut(cut(m, soft(cut(m, m, -8, -5), 5), 0, 0, true), m), cor(hex(0x8A3A4A, .30f))); for (auto& l : riscos) paint(cut(strokeM(curva(l), 4 * k), m), cor(mix(pele, hex(0x5A2028), .5))); }
inline void dedos(P e, P d, double k, C pele, int quais = 3) {  // e, d: beiradas do papel; dedos por cima dele, palma por fora
    for (int i = 0; i < 2; i++) { if (!(quais >> i & 1)) continue; const P c = i ? d : e; const double l = i ? -1 : 1; Path p, r; p.push_back(capsula({c.x - l * 20 * k, c.y - 10 * k}, {c.x - l * 20 * k, c.y + 20 * k}, 23 * k, 21 * k)); for (int j = 0; j < 4; j++) { const double y = c.y + (j * 16 - 21) * k; p.push_back(capsula({c.x - l * 14 * k, y}, {c.x + l * (24 - 3 * fabs(j - 1.3)) * k, y + 1}, 9.6 * k, 8.2 * k)); if (j) r.push_back({{c.x - l * 2 * k, y - 8 * k}, {c.x + l * 18 * k, y - 8 * k}}); } maoUnida(p, pele, r, k); } }
inline void punho(P c, double k, C pele, double ang = 0) {  // mao fechada num cabo que passa na direcao ang (0 = em pe)
    auto R = [&](double x, double y) { return P{c.x + (x * cos(ang) - y * sin(ang)) * k, c.y + (x * sin(ang) + y * cos(ang)) * k}; }; Path p{capsula(R(12, -14), R(12, 16), 22 * k, 21 * k)}, r; for (int j = 0; j < 4; j++) { const double y = j * 14 - 20; p.push_back(capsula(R(8, y), R(-17 + 2 * fabs(j - 1.4), y), 9.4 * k, 8.8 * k)); if (j) r.push_back({R(-20, y - 7), R(0, y - 7)}); } p.push_back(capsula(R(20, -26), R(-4, -31), 9 * k, 8 * k)); r.push_back({R(14, -21), R(-6, -23)}); maoUnida(p, pele, r, k); }
inline void apontando(P c, double k, C pele, double lado = -1) {  // punho fechado com o indicador reto na direcao lado
    auto q = [&](double x, double y) { return P{c.x - lado * x * k, c.y + y * k}; }; Path p{capsula(q(18, -4), q(16, 18), 27 * k, 24 * k), capsula(q(4, -18), q(-66, -20), 11 * k, 8.6 * k), capsula(q(20, -24), q(-8, -36), 9 * k, 8 * k)}, r; for (int j = 0; j < 3; j++) { p.push_back(capsula(q(6, j * 14), q(-14 + 3 * j, j * 14), 9.4 * k, 9 * k)); r.push_back({q(-18, j * 14 - 8), q(4, j * 14 - 8)}); } maoUnida(p, pele, r, k); }
inline void mangaAte(P de, P ate, double k, C pano) { const Path m{capsula(de, ate, 42 * k, 33 * k)}; paint(strokeM(m, 22 * traco, true), cor(TINTA)); paint(fillM(m), cor(mix(pano, hex(0x2A1848), .08))); linha({{ate.x - 24 * k, ate.y - 14 * k}, {ate.x, ate.y - 6 * k}, {ate.x + 24 * k, ate.y - 14 * k}}, 5, mix(pano, hex(0x1C0E30), .6), false); }  // manga larga do habito
inline void palmasJuntas(P c, double k, C pele, double lado = 0) {  // rezando: palmas coladas, dedos para cima
    Path p, r; auto q = [&](double x, double y) { return P{c.x + x * k + lado * (40 - y) * .10 * k, c.y + y * k}; }; for (double l : {-1., 1.}) { p.push_back(capsula(q(l * 13, 30), q(l * 15, -4), 18 * k, 17 * k)); p.push_back(capsula(q(l * 9, -8), q(l * 4.5, -78), 10 * k, 7.5 * k)); p.push_back(capsula(q(l * 19, -6), q(l * 10, -66), 9.5 * k, 7 * k)); p.push_back(capsula(q(l * 27, 2), q(l * 17, -48), 8.5 * k, 6.5 * k)); p.push_back(capsula(q(l * 16, 14), q(l * 4, -24), 9 * k, 7.5 * k)); r.push_back({q(l * 14, -18), q(l * 9, -54)}); } r.push_back({q(0, 36), q(0, -40), q(0, -80)}); maoUnida(p, pele, r, k); }
inline void padre(Pos p, double graus, const Pose& pose, const Clero& c, const Atitude& a = {}) {
    if (a.pernas) { Em em({0, 0}, {0, 0}); sombraChao(p.x + 14, p.y - 6, 190 * p.escala * c.g.largura, 20 * p.escala, .42f); }
    const C pano = c.g.roupa.cor; const int t = c.tipo; figuraVestida(p, graus, pose, c.g, a, [=](const Vista3& v, double b) { sobreVeste(t, pano, v, b); });
}

// ---------- sauvas ----------
const C SAUVA = hex(0xB5502F);
struct Formiga { C c = SAUVA; P maoE{-104, -150}, maoD{104, -150}; double t = 0, vira = 1, anda = 0; int traje = 0; bool pernas = true; };  // traje: 0 = nenhum, 1 = gravata, 2 = pena na cabeca; vira: lado do abdome (+1 = direita)
// De pe, de frente. Ancora: meio dos pes. Cerca de 420 de altura.
inline void formiga(Pos p, const Pose& pose, const Formiga& f = {}) {
    Em em(p, {0, 0}); Est e; e.tr = 13; e.sx = -16; e.sy = -12; e.desf = 8; e.sombra = hex(0x3A1240, .42f); e.borda = hex(0xFFC890, .5f); const C esc = mix(f.c, hex(0x2B1230), .30); const double r = 2.5 * sin(f.t * 5);
    auto perna = [&](Ln l, double w) { const Path q = curva(l); paint(strokeM(q, w + 12), cor(TINTA)); paint(strokeM(q, w), cor(esc)); };
    if (f.pernas) { forma(elip(f.vira * 78, -92 + r, 84, 70, f.vira * -.25), gradV(-160, mix(f.c, hex(0xffffff), .08), -30, esc), e); for (int i = 0; i < 2; i++) linha({{f.vira * (66 + i * 34), -152 + i * 14 + r}, {f.vira * (92 + i * 30), -96 + r}, {f.vira * (80 + i * 34), -36 + r}}, 7, mix(f.c, hex(0x2B1230), .55));
        for (double l : {-1., 1.}) { const double s = f.anda * 26 * sin(f.t * 11 + (l > 0 ? PI : 0)); perna({{l * 20, -98 + r}, {l * 46, -52}, {l * 36 + s, -6 - max(0., s * .5)}, {l * 60 + s, -4 - max(0., s * .5)}}, 14); } }
    for (double l : {-1., 1.}) perna({{l * 34, -140 + r}, {l * 84, -118 + r}, {l * 66, -86 + r + 3 * sin(f.t * 6 + l)}}, 12);  // par do meio: maos na cintura
    forma(curva({{-46, -206 + r}, {46, -206 + r}, {54, -150 + r}, {32, -86 + r}, {-32, -86 + r}, {-54, -150 + r}}, true), gradV(-210, f.c, -80, esc), e);
    if (f.traje == 3) for (double l : {-1., 1.}) forma({{{l * 3, -204 + r}, {l * 34, -206 + r}, {l * 40, -138 + r}, {l * 6, -134 + r}}}, cor(hex(0xF7F0E2)), {9, hex(0x6A4A6A, .28f), -5, -5, 3});  // volta branca, como a do defensor
    if (f.traje == 1) { forma({{{-34, -206 + r}, {34, -206 + r}, {0, -166 + r}}}, cor(hex(0xF7F0E2)), {9, hex(0, 0)}); forma({{{-10, -188 + r}, {10, -188 + r}, {18, -116 + r}, {0, -98 + r}, {-18, -116 + r}}}, cor(hex(0x3F6FB8)), {9, hex(0x1A1033, .35f), -5, -5, 3}); }
    { const double hy = -300 + r; Achata ac({0, -214 + r}, pose.sx, pose.sy);
        for (double l : {-1., 1.}) { const double b = 9 * sin(f.t * 4.3 + l * 1.3); perna({{l * 38, hy - 70}, {l * 66, hy - 142}, {l * 98 + b * .5, hy - 158 + b}, {l * 134 + b, hy - 116 + b}}, 9); forma(elip(l * 136 + b, hy - 112 + b, 13, 12), cor(f.c), {8, hex(0, 0)}); }
        for (double l : {-1., 1.}) forma(curva({{l * 46, hy + 58}, {l * 78, hy + 74}, {l * 66, hy + 108}, {l * 22, hy + 112}, {l * 46, hy + 92}, {l * 34, hy + 76}}, true), cor(esc), {9, hex(0, 0)});  // mandibulas
        forma(curva({{0, hy - 82}, {62, hy - 96}, {116, hy - 50}, {120, hy + 14}, {74, hy + 74}, {0, hy + 90}, {-74, hy + 74}, {-120, hy + 14}, {-116, hy - 50}, {-62, hy - 96}}, true), [=](double x, double y) { return mix(mix(f.c, hex(0xFFD0A0), .35), f.c, sm(0, 130, hypot(x + 40, y - hy + 40))); }, e);
        const EstiloOlho o{36, 40, 13, 15, true}; olho({-46, hy - 4}, o, pose.e.oE, -1); olho({46, hy - 4}, o, pose.e.oD, 1); const EstiloSobrancelha sb{30, 13, TINTA, 10}; sobrancelha({-46, hy - 62}, sb, pose.e.sE, -1); sobrancelha({46, hy - 62}, sb, pose.e.sD, 1);
        boca({0, hy + 52}, {42, .46, 11}, pose.e.boca); for (double l : {-1., 1.}) gota({l * 78, hy + 40}, .8 * pose.e.extras.lagrima); gota({-104, hy - 30}, .9 * pose.e.extras.suor); marcaRaiva({88, hy - 76}, .7 * pose.e.extras.raiva);
    }
    for (int i = 0; i < 2; i++) { const P m = i ? f.maoD : f.maoE; const double l = i ? 1 : -1; const P o{l * 44, -184 + r}, c = (o + m) * .5 + P{l * 22, 20}; perna({o, c, m}, 14); forma(elip(m.x, m.y, 16, 15), cor(f.c), {9, hex(0x3A1240, .35f), -4, -4, 3}); }
}
enum Carga { VAZIA, FARINHA, TERRA, TROUXA, FOLHA, VELA };
// De lado, andando para a direita (vira = true: esquerda). Ancora: chao, embaixo do corpo. Cerca de 240 de largura.
inline void operaria(Pos p, double fase, int carga = VAZIA, bool vira = false, C c = SAUVA) {
    Em em(p, {0, 0}); Achata ac({0, 0}, vira ? -1 : 1, 1); Est e; e.tr = 11; e.sx = -12; e.sy = -9; e.desf = 6; e.sombra = hex(0x3A1240, .42f); e.borda = hex(0xFFC890, .45f); const C esc = mix(c, hex(0x2B1230), .32); const double y = -4 * fabs(sin(fase));
    auto pata = [&](double x, double f, bool longe) { const double s = 24 * sin(f), a = max(0., cos(f)) * 14; const Path q = curva({{x * .35, -52 + y}, {x * .9 + s * .4, -78 + y}, {x * 1.35 + s, -a}, {x * 1.35 + s + 12, -a}}); paint(strokeM(q, longe ? 19 : 21), cor(TINTA)); paint(strokeM(q, 10), cor(longe ? mix(esc, hex(0x2B1230), .3) : esc)); };
    for (int i = 0; i < 3; i++) pata(-52 + i * 48, fase + PI * (i % 2 ? 0 : 1), true);
    forma(elip(-88, -58 + y, 62, 44, -.12), gradV(-100, mix(c, hex(0xffffff), .08), -20, esc), e); for (int i = 0; i < 2; i++) linha({{-100 - i * 26., -96 + i * 7 + y}, {-90 - i * 26., -58 + y}, {-102 - i * 24., -22 - i * 6 + y}}, 6, mix(c, hex(0x2B1230), .55));
    forma(elip(-26, -58 + y, 14, 13), cor(esc), {8, hex(0, 0)}); forma(elip(8, -62 + y, 36, 27), cor(c), e); for (int i = 0; i < 3; i++) pata(-44 + i * 50, fase + PI * (i % 2 ? 1 : 0), false);
    for (int i = 0; i < 2; i++) { const double b = 7 * sin(fase * .7 + i * 1.4); const Path q = curva({{70, -106 + y}, {82 + i * 14, -146 + y}, {108 + i * 16, -148 + b + y}, {128 + i * 14, -120 + b + y}}); paint(strokeM(q, 16), cor(TINTA)); paint(strokeM(q, 7), cor(esc)); }
    forma(curva({{36, -106 + y}, {78, -118 + y}, {112, -88 + y}, {108, -52 + y}, {72, -34 + y}, {38, -48 + y}, {26, -78 + y}}, true), cor(mix(c, hex(0xFFD0A0), .12)), e);
    paint(strokeM(elip(80, -82 + y, 17, 19), 9, true), cor(TINTA)); paint(fillM(elip(80, -82 + y, 17, 19)), cor(hex(0xFFFAF0))); paint(fillM(elip(86, -81 + y, 8, 10)), cor(TINTA)); paint(fillM(elip(89, -85 + y, 3, 3.5)), cor(hex(0xffffff))); linha({{74, -48 + y}, {90, -46 + y}, {102, -56 + y}}, 6);
    const double cy = -150 + y; Est g = e; g.tr = 10;
    if (carga == FARINHA) { forma(curva({{40, cy + 28}, {34, cy - 14}, {70, cy - 40}, {116, cy - 26}, {128, cy + 10}, {108, cy + 34}}, true), cor(hex(0xF6DC96)), {10, hex(0xB08A6A, .4f), -9, -8, 5}); for (int i = 0; i < 4; i++) paint(fillM(elip(54 + i * 18, cy - 12 + 14 * (i % 2), 4, 3)), cor(hex(0xB98A48))); }
    if (carga == TERRA) forma(curva({{42, cy + 28}, {38, cy - 6}, {74, cy - 30}, {112, cy - 18}, {122, cy + 16}, {104, cy + 34}}, true), cor(hex(0x8A5230)), g);
    if (carga == TROUXA) { forma(curva({{44, cy + 30}, {30, cy - 4}, {64, cy - 34}, {100, cy - 34}, {130, cy - 2}, {112, cy + 32}}, true), cor(hex(0x3F7F8C)), g); forma(curva({{78, cy - 32}, {56, cy - 62}, {82, cy - 48}, {106, cy - 64}, {88, cy - 32}}, true), cor(hex(0x3F7F8C)), g); }
    if (carga == FOLHA) { forma(curva({{30, cy + 26}, {40, cy - 40}, {96, cy - 74}, {150, cy - 60}, {140, cy - 8}, {96, cy + 26}}, true), cor(hex(0x6FAA4A)), g); linha({{40, cy + 20}, {90, cy - 24}, {144, cy - 56}}, 6, hex(0x3F7A3A)); }
    if (carga == VELA) { forma(ret(66, cy - 60, 26, 92, 4), cor(hex(0xF7F0E2)), g); brilho(79, cy - 82, 90, hex(0xFFC860, .6f)); forma(curva({{79, cy - 112}, {92, cy - 82}, {79, cy - 66}, {66, cy - 82}}, true), cor(hex(0xFFC040)), {6, hex(0, 0)}); }
}
// so a cabeca saindo do buraco. Ancora: queixo
inline void formigaEspia(Pos p, const Pose& pose, double t) { Formiga f; f.t = t; f.pernas = false; f.maoE = {-86, -196}; f.maoD = {86, -196}; formiga({p.x, p.y + 200 * p.escala, p.escala}, pose, f); }
