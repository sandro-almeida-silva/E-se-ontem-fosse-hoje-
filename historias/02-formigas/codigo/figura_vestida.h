// Igual a figura() da biblioteca, com um gancho a mais: sobreTronco desenha capelo, cordao ou murca por cima do tronco e por baixo dos bracos.
#pragma once
#include "base.h"
inline void sandalia(const Vista3& v, const Perna& p, C c, C pele) {  // couro: sola escura, duas tiras cruzadas e tira no calcanhar
    calcado(v, p, DESCALCO, c, pele); const double a = p.ponta * PI / 180, lado = p.pe.l > 0 ? 1 : -1, esc = 1.08 * (1 + perto(v, p.pe) * .0004), S = -54;
    auto q = [&](double f, double l, double h) { h += S; const double F = (f * cos(a) - h * sin(a)) * esc, A = (h * cos(a) + f * sin(a)) * esc; return proj(v, {p.pe.f + F, p.pe.l + lado * f * .16 + l * esc, p.pe.alto + A}); };
    auto tira = [&](Ln l) { l = curva(l)[0]; paint(strokeM({l}, 21), cor(TINTA)); paint(strokeM({l}, 12), cor(c)); }; if (v.cs < -.5) return;
    tira({q(58, -30, 8), q(48, -10, 26), q(30, 12, 34), q(14, 27, 14)}); tira({q(58, 30, 8), q(48, 10, 26), q(30, -12, 34), q(14, -27, 14)}); for (double z : {-1., 1.}) if (v.sen * z > .3) tira({q(-32, 18 * z, 22), q(-8, 25 * z, 30), q(12, 27 * z, 18)});
}
inline void figuraVestida(Pos p, double graus, const Pose& pose, const Gente& g, const Atitude& at, const function<void(const Vista3&, double)>& sobreTronco) {
    const Figurino& t = g.roupa; const C pele = g.rosto.pele; p.escala *= g.altura; graus = fmod(fmod(graus, 360) + 360, 360); const bool esp = graus > 180; if (esp) graus = 360 - graus;
    const Transf cena = base; Em em(p, VEND_PES); Achata ac(VEND_PES, (esp ? -1 : 1) * g.largura, 1); Vista3 v = vista3(graus, 843, 1726); v.esp = esp ? -1 : 1; const double fase = at.fase + (esp ? .5 : 0), anda = at.anda;
    Passo s = passo(VEND_MEDIDA, fase, anda); const bool costas = v.cs < -.3;
    auto braco = [&](Braco3& b, GestoMao gm, bool mirar, P alvo) {
        if (mirar) { const double X = (alvo.x - p.x) / (p.escala * g.largura) * (esp ? -1 : 1), alto = 1726 - ((alvo.y - p.y) / p.escala + 1730), lado = b.ombro.l > 0 ? 1 : -1, f0 = costas ? 150 : 120, l0 = lado * 60, d = X - (-f0 * v.sen + l0 * v.cs); gm.mira = true; gm.destino = {f0 - d * v.sen, l0 + d * v.cs, alto}; }
        b = bracoGesto(b, gm); return gm; };
    const GestoMao gE = esp ? braco(s.bE, at.d, at.miraD, at.alvoD) : braco(s.bE, at.e, at.miraE, at.alvoE), gD = esp ? braco(s.bD, at.e, at.miraE, at.alvoE) : braco(s.bD, at.d, at.miraD, at.alvoD);
    Mask m; const bool saia = t.saia; const Corpo c{846, 1726, roupaDe(t)}, camisa{846, 1726, t.porDentro ? ROUPA_CAMISA_DENTRO : ROUPA_CAMISA};
    auto br = [&](Braco3 b, const GestoMao& gm, const function<void(P, double)>& leva, int camada) {  // 0 = atras de tudo, 1 = na frente do tronco, 2 = na frente da cabeca
        const bool livre = gm.tipo == LIVRE && !gm.mira, tras = bracoAtras(v, b) || (costas && fabs(v.sen) <= .5 && !livre && b.mao.f > 40), alta = !tras && b.mao.alto > 790 && (gm.mira || fabs(v.sen) > .4); if ((tras ? 0 : alta ? 2 : 1) != camada) return;
        if (v.cs < -.9 && livre) b.mao.l += (b.mao.l > 0 ? 1 : -1) * max(0., b.mao.f) * .12;
        if (leva) { const P3 u = uni(b.mao + b.cotovelo * -1), k = b.mao + u * 42; const P q{v.cx - k.f * v.sen + k.l * v.cs, v.chao - k.alto}, w = px(q); const P z{(w.x / SS - cena.ox) / cena.k, (w.y / SS - cena.oy) / cena.k - TOPO}; const double ux = (-u.f * v.sen + u.l * v.cs) * (esp ? -1 : 1); const Transf a = tf; tf = base; leva(z, atan2(-u.alto, ux) * 180 / PI); tf = a; }
        bracoRoupa(v, b, t, pele, m, fase, anda, gm); };
    auto &lE = esp ? at.levaD : at.levaE, &lD = esp ? at.levaE : at.levaD;
    if (at.soBracos) { const vector<C> antes = img; { Achata sb({843, 0}, 1, 1, {0, -s.sobe}); m = troncoRoupa(v, t, pele, camisa.yBarra(), c.yBarra(), fase, anda); } img = antes; for (int l = 0; l < 3; l++) { if (gE.tipo == PEGAR) br(s.bE, gE, lE, l); if (gD.tipo == PEGAR) br(s.bD, gD, lD, l); } return; }  // so a forma do tronco interessa: com ela a manga nasce do ombro sem emenda
    br(s.bE, gE, lE, 0); br(s.bD, gD, lD, 0);
    if (at.pernas) { if (saia && t.saiaAte > 1600) for (const Perna* k : {&s.pE, &s.pD}) t.calcado == CHINELO ? sandalia(v, *k, t.corCalcado, pele) : calcado(v, *k, t.calcado, t.corCalcado, pele); else if (saia) { Figurino b = t; b.calca = BERMUDA; b.corCalca = t.corSaia; if (b.calcado == TENIS) b.calcado = SOCIAL; pernasRoupa(v, s, b, camisa.yCintura() - s.sobe, camisa.yGancho() - s.sobe, pele, fase, anda); } else pernasRoupa(v, s, t, camisa.yCintura() - 10 - s.sobe, camisa.yGancho() - s.sobe, pele, fase, anda); }
    { Achata sb({843, 0}, 1, 1, {0, -s.sobe}); m = troncoRoupa(v, t, pele, camisa.yBarra(), c.yBarra(), fase, anda); if (saia) saiaRoupa(v, t, VEND_CINTURA - 6, t.saiaAte, fase, anda); sobreTronco(v, anda * sin(2 * PI * fase)); }
    br(s.bE, gE, lE, 1); br(s.bD, gD, lD, 1);
    { Achata sb({843, 0}, 1 / g.largura, 1, {0, -s.sobe * 1.15}); const double k = .98 * g.cabeca; Origem o({843, 850 - g.rosto.ry * k}, k); if (v.cs < -.35) pes::cabecaTras(g.rosto, pose); else { const double w = clamp(-sin(min(graus, 90.) * PI / 180) * 1.25 + at.olha * (esp ? -1 : 1), -1., 1.); if (g.propria) { Origem q({0, g.rosto.ry}, 1); g.propria(w, pose); } else pes::cabeca(g.rosto, w, pose); } }
    br(s.bE, gE, lE, 2); br(s.bD, gD, lD, 2);
}
