// Gente de qualquer ano, de 1860 a hoje. A historia diz o ano e o papel da pessoa; a roupa, o cabelo e o chapeu saem daqui.
//   gente(1904, TRABALHADOR, 7)   mesma semente = mesma pessoa; outra semente = outra pessoa
// Cada item so pode aparecer entre os anos da tabela. Para uma peca nova: uma linha a mais, com o periodo e quem usava.
// Tom de pele nao depende do papel: e sorteado igual para todos.
#pragma once
#include "figura.h"

enum Papel { TRABALHADOR = 1, COMERCIANTE = 2, SENHOR = 4, FARDADO = 8, MENINO = 16, TRABALHADORA = 32, SENHORA = 64, MENINA = 128 };
const int HOMENS = TRABALHADOR | COMERCIANTE | SENHOR, MULHERES = TRABALHADORA | SENHORA, TODOS = 255;
struct Item { int id, de, ate, papeis; double peso; };

const Item ITENS_CHAPEU[] = {  // de 1860 ate os anos 1950 quase ninguem saia de cabeca descoberta
    {CARTOLA, 1840, 1908, SENHOR, .8}, {COCO, 1865, 1932, SENHOR | COMERCIANTE, 1.2}, {PALHETA, 1888, 1942, SENHOR | COMERCIANTE, 1.1}, {BOINA, 1890, 1955, TRABALHADOR | MENINO | COMERCIANTE, 1.3}, {CHAPEU_PALHA, 1860, 1965, TRABALHADOR, 1},
    {QUEPE, 1860, 2100, FARDADO, 1}, {CHAPEU_FLOR, 1880, 1914, SENHORA, 2}, {BONE_ATUAL, 1982, 2100, TRABALHADOR | MENINO, .7}, {SEM_CHAPEU, 1860, 1955, MULHERES | MENINA | MENINO, 1}, {CHAPEU_PALHA, 1860, 1890, COMERCIANTE, .8}, {SEM_CHAPEU, 1930, 2100, TODOS & ~FARDADO, 2.5}};
const Item ITENS_CABELO[] = {{CURTO, 1860, 2100, HOMENS | MENINO | FARDADO, 2}, {CRESPO, 1860, 2100, HOMENS | MENINO | FARDADO, 1.4}, {CALVO, 1860, 2100, HOMENS, .35}, {COQUE, 1860, 1960, MULHERES | MENINA, 2}, {LENCO, 1860, 1965, TRABALHADORA, 1.6}, {LONGO, 1960, 2100, MULHERES | MENINA, 3}, {LONGO, 1860, 1959, MENINA, 4}, {CRESPO, 1965, 2100, MULHERES | MENINA, 1.3}, {COQUE, 1960, 2100, MULHERES, .7}};
const Item ITENS_BARBA[] = {{BIGODE_GROSSO, 1860, 1935, HOMENS | FARDADO, 1.4}, {BIGODE_FINO, 1880, 1958, HOMENS | FARDADO, 1.2}, {BARBA, 1860, 1908, SENHOR | TRABALHADOR, .8}, {CAVANHAQUE, 1870, 1915, SENHOR, .5}, {SEM_BIGODE, 1860, 2100, HOMENS | FARDADO, 1.2}, {BIGODE_GROSSO, 1970, 1992, HOMENS, .8}, {BARBA, 2010, 2100, HOMENS, .7}, {SEM_BIGODE, 1936, 2100, HOMENS | FARDADO, 2}};
enum Conjunto { TERNO_COLETE, PALETO_ABERTO, SO_COLETE, CAMISA_SUSPENSORIO, CAMISA_LENCO, TUNICA, SAIA_LONGA, SAIA_AVENTAL, TERNO_SIMPLES, CAMISA_CINTO, CAMISETA_JEANS, POLO_SARJA, MOLETOM_JOGGER, CAMISA_FLORAL, JAQUETA_JEANS, BLUSA_CALCA };
const Item ITENS_ROUPA[] = {
    {TERNO_COLETE, 1860, 1948, SENHOR | COMERCIANTE, 1.4}, {PALETO_ABERTO, 1870, 1948, SENHOR | COMERCIANTE, 1.4}, {SO_COLETE, 1860, 1935, COMERCIANTE | TRABALHADOR, 1}, {CAMISA_SUSPENSORIO, 1860, 1940, TRABALHADOR | MENINO, 1.8}, {CAMISA_LENCO, 1860, 1930, TRABALHADOR, 1}, {TUNICA, 1860, 1945, FARDADO, 1},
    {SAIA_LONGA, 1860, 1914, SENHORA | MENINA | TRABALHADORA, 1.4}, {SAIA_AVENTAL, 1860, 1935, TRABALHADORA, 2.2}, {SAIA_LONGA, 1914, 1965, MULHERES | MENINA, 1}, {TERNO_SIMPLES, 1949, 2100, SENHOR | COMERCIANTE, 1}, {CAMISA_CINTO, 1936, 1985, HOMENS | MENINO | FARDADO, 1.6}, {CAMISA_CINTO, 1986, 2100, COMERCIANTE | SENHOR | FARDADO, .8},
    {CAMISETA_JEANS, 1966, 2100, TRABALHADOR | MENINO | MENINA | MULHERES, 1.6}, {POLO_SARJA, 1972, 2100, HOMENS, .8}, {CAMISA_FLORAL, 1955, 2100, TRABALHADOR | COMERCIANTE, .6}, {JAQUETA_JEANS, 1972, 2100, TRABALHADOR | MULHERES, .6}, {MOLETOM_JOGGER, 1994, 2100, TRABALHADOR | MENINO | MENINA, .8}, {BLUSA_CALCA, 1968, 2100, MULHERES, 1}};
// Coisas de rua e de casa, para a cena conferir antes de usar.
enum Coisa { LAMPIAO_GAS, POSTE_ELETRICO, BONDE_DE_BURRO, BONDE_ELETRICO, AUTOMOVEL, TREM_VAPOR, CAMERA_CAIXA, RADIO, TELEVISAO, CELULAR /* de tela, na mao */, CONTO_DE_REIS, REAL_MOEDA, QUIOSQUE };
const Item COISAS[] = {{LAMPIAO_GAS, 1854, 1933, 0, 0}, {POSTE_ELETRICO, 1905, 2100, 0, 0}, {BONDE_DE_BURRO, 1859, 1928, 0, 0}, {BONDE_ELETRICO, 1892, 2100, 0, 0}, {AUTOMOVEL, 1891, 2100, 0, 0}, {TREM_VAPOR, 1854, 1960, 0, 0}, {CAMERA_CAIXA, 1888, 1960, 0, 0}, {RADIO, 1923, 2100, 0, 0}, {TELEVISAO, 1950, 2100, 0, 0}, {CELULAR, 2007, 2100, 0, 0}, {CONTO_DE_REIS, 1833, 1942, 0, 0}, {REAL_MOEDA, 1994, 2100, 0, 0}, {QUIOSQUE, 1871, 1911, 0, 0}};
inline bool existe(int coisa, int ano) { for (auto& c : COISAS) if (c.id == coisa && ano >= c.de && ano <= c.ate) return true; return false; }

template <size_t N> int sorteia(const Item (&t)[N], int ano, int papel, double h) { double s = 0; for (auto& i : t) if (ano >= i.de && ano <= i.ate && (i.papeis & papel)) s += i.peso; if (s <= 0) return -1; h *= s; for (auto& i : t) if (ano >= i.de && ano <= i.ate && (i.papeis & papel)) { h -= i.peso; if (h <= 0) return i.id; } return -1; }
template <size_t N> bool cabeNoAno(const Item (&t)[N], int id, int ano, int papel) { for (auto& i : t) if (i.id == id && ano >= i.de && ano <= i.ate && (i.papeis & papel)) return true; return false; }

inline Figurino vestir(int conjunto, int ano, int papel, int sem) {
    // tintas: antes de 1950, la e algodao em tons fechados; depois, cores vivas
    static const C terno[] = {hex(0x4A4258), hex(0x5E4A3E), hex(0x3E4F5A), hex(0x6B6152), hex(0x7A5A48), hex(0x3C3A44)}, colete[] = {hex(0xB98A3E), hex(0x8A4038), hex(0x4F6A62), hex(0x7A6A8A), hex(0xC9B48A)}, pano[] = {hex(0xEADFC8), hex(0xD9C8A4), hex(0xC4CDC8), hex(0xD8B48E), hex(0xB7C3CF)}, saia[] = {hex(0x5A4468), hex(0x3F6670), hex(0x7A3F3A), hex(0x4F5F42), hex(0x8A6A40), hex(0x40466E)}, viva[] = {hex(0xD9483A), hex(0x2F8F86), hex(0x3F6FB8), hex(0xF0B53C), hex(0x7A5AA8), hex(0x4F8A4A)};
    auto h = [&](int k) { return hsh(sem, k, 91); }; auto pega = [&](const auto& v, int k) { return v[(size_t)(h(k) * .9999 * (sizeof(v) / sizeof(v[0])))]; }; const bool antigo = ano < 1950; Figurino f; f.curta = false; f.calca = CALCA_SOCIAL; f.corCalca = mix(pega(terno, 1), hex(0x20182E), .2); f.calcado = h(2) < .5 ? BOTA : SOCIAL; f.corCalcado = h(3) < .5 ? hex(0x4A2C22) : hex(0x2E222A); if (papel == SENHOR) f.calcado = SOCIAL; const C neutro = pega(pano, 4);
    switch (conjunto) {
        case TERNO_COLETE: case PALETO_ABERTO: f.peca = BLAZER; f.cor = pega(terno, 5); f.corCalca = mix(f.cor, hex(0x20182E), .18); f.dentro = hex(0xF4ECDD); f.aberto = conjunto == PALETO_ABERTO; f.coleteBaixo = true; f.corColete = conjunto == TERNO_COLETE ? mix(f.cor, hex(0xffffff), .1) : pega(colete, 6); f.correnteRelogio = f.aberto; if (h(7) < .5) f.gravata = true; else f.borboleta = true; f.corGravata = pega(colete, 8); f.detalhe = f.corGravata; break;
        case SO_COLETE: f.peca = CAMISA; f.cor = neutro; f.porDentro = true; f.coleteBaixo = true; f.corColete = pega(terno, 6); f.borboleta = h(7) < .5; f.lenco = !f.borboleta; f.corGravata = pega(colete, 8); f.correnteRelogio = papel == COMERCIANTE; break;
        case CAMISA_SUSPENSORIO: f.peca = CAMISA; f.cor = neutro; f.porDentro = true; f.suspensorio = true; f.corSuspensorio = pega(terno, 6); f.lenco = h(7) < .3; f.corGravata = hex(0xB5433A); if (h(9) < .35) { f.estampa = RISCA; f.detalhe = hex(0x7A8AA0); } break;
        case CAMISA_LENCO: f.peca = CAMISA; f.cor = neutro; f.porDentro = true; f.lenco = true; f.corGravata = pega(colete, 8); break;
        case TUNICA: f.peca = FARDA; f.cor = hex(0x35506A); f.corGravata = hex(0xA8382E); f.corCalca = hex(0x2C3F55); f.calcado = BOTA; f.corCalcado = hex(0x2E222A); break;
        case SAIA_LONGA: case SAIA_AVENTAL: f.peca = BLUSA; f.saia = true; f.cor = conjunto == SAIA_AVENTAL ? pega(saia, 5) : h(5) < .5 ? neutro : pega(saia, 5); f.detalhe = hex(0xF4ECDD); f.corSaia = pega(saia, 6); f.avental = conjunto == SAIA_AVENTAL; if (f.avental) f.corSaia = mix(f.cor, hex(0x20182E), .2); f.calcado = BOTA; if (ano >= 1920) { f.saiaAte = ano < 1930 ? 1560 : 1490; f.calcado = SOCIAL; } break;
        case TERNO_SIMPLES: f.peca = BLAZER; f.cor = pega(terno, 5); f.corCalca = mix(f.cor, hex(0x20182E), .15); f.gravata = true; f.corGravata = pega(viva, 8); f.dentro = hex(0xF7F2E8); f.calcado = SOCIAL; f.relogio = true; break;
        case CAMISA_CINTO: f.peca = CAMISA; f.cor = neutro; f.porDentro = true; f.curta = h(7) < .5; f.relogio = !antigo && h(8) < .6; break;
        case CAMISETA_JEANS: f.peca = CAMISETA; f.curta = true; f.cor = pega(viva, 5); f.detalhe = hex(0xF7EEDD); f.estampa = h(6) < .4 ? FAIXA : h(6) < .6 ? LISTRAS : LISO; f.calca = JEANS; f.corCalca = h(7) < .5 ? hex(0x3C5A8A) : hex(0x35406A); f.calcado = ano >= 1978 ? TENIS : BOTA; f.corCalcado = ano >= 1978 ? pega(viva, 9) : f.corCalcado; f.relogio = h(8) < .5; f.oculos = false; break;
        case POLO_SARJA: f.peca = POLO; f.curta = true; f.cor = pega(viva, 5); f.detalhe = hex(0xF7EEDD); f.corCalca = hex(0xB89C70); break;
        case CAMISA_FLORAL: f.peca = CAMISA; f.curta = true; f.cor = pega(viva, 5); f.detalhe = hex(0xF3D9B4); f.estampa = FLORAL; f.corCalca = hex(0xD8BE8E); f.calcado = ano > 1965 ? CHINELO : SOCIAL; f.calca = ano > 1965 ? BERMUDA : CALCA_SOCIAL; break;
        case JAQUETA_JEANS: f.peca = JAQUETA; f.cor = hex(0x5580B0); f.dentro = hex(0xF4EEE2); f.calca = JEANS; f.corCalca = hex(0x3A3550); f.calcado = BOTA; break;
        case MOLETOM_JOGGER: f.peca = MOLETOM; f.cor = pega(viva, 5); f.calca = JOGGER; f.corCalca = hex(0x4A4A5C); f.calcado = TENIS; f.corCalcado = pega(viva, 9); break;
        case BLUSA_CALCA: f.peca = CAMISA; f.curta = h(7) < .5; f.cor = h(5) < .5 ? pega(viva, 5) : hex(0xF4EEE2); f.detalhe = pega(viva, 6); f.estampa = h(8) < .3 ? FLORAL : LISO; f.calca = JEANS; f.calcado = ano >= 1978 ? TENIS : SOCIAL; f.corCalcado = hex(0xEDE6DA); f.pulseira = h(9) < .5; break;
    }
    if (ano < 1920 && f.porDentro && !f.suspensorio) { f.suspensorio = true; f.corSuspensorio = pega(terno, 10); }  // cinto com fivela em calca de homem so depois de 1920
    if (papel == MENINA && f.saia) f.saiaAte = min(f.saiaAte, 1500.);  // menina usava a saia mais curta que a da mulher
    return f;
}
struct Escolhas { int chapeu, cabelo, barba, roupa; };
inline Escolhas escolhe(int ano, int papel, int sem) { auto h = [&](int k) { return hsh(sem * 7 + papel, k, 17); }; Escolhas e{sorteia(ITENS_CHAPEU, ano, papel, h(1)), sorteia(ITENS_CABELO, ano, papel, h(2)), sorteia(ITENS_BARBA, ano, papel, h(3)), sorteia(ITENS_ROUPA, ano, papel, h(4))}; if (e.barba < 0) e.barba = SEM_BIGODE; if (e.cabelo == LENCO) e.chapeu = SEM_CHAPEU; return e; }
inline Gente gente(int ano, int papel, int sem) {
    auto h = [&](int k) { return hsh(sem * 13 + 5, k, 23); }; static const C pele[] = {hex(0xF0C9A4), hex(0xE3AC80), hex(0xC68453), hex(0xA86C46), hex(0x8A5638), hex(0x6E4430)}, cab[] = {hex(0x3B2630), hex(0x5A3A2E), hex(0x2E1D26), hex(0x8A5A34), hex(0xB9AEB4)}, chap[] = {hex(0x4B3A50), hex(0x6B5A48), hex(0x3E4F5A), hex(0x7D6A48), hex(0x7A4038)};
    const Escolhas e = escolhe(ano, papel, sem); Gente g; Pessoa& r = g.rosto; const bool crianca = papel & (MENINO | MENINA); r.pele = pele[(int)(h(1) * 5.99)]; r.cabelo = cab[(int)(h(2) * (crianca ? 3.99 : 4.99))]; r.corChapeu = chap[(int)(h(3) * 4.99)]; r.roupa2 = h(4) < .5 ? hex(0x8A3A34) : hex(0x2E2638);
    if (e.chapeu == PALHETA) { r.corChapeu = hex(0xF0D690); r.roupa2 = h(4) < .5 ? hex(0x3F5C8C) : hex(0xA8382E); } if (e.chapeu == CHAPEU_PALHA) r.corChapeu = hex(0xD9B368); if (e.chapeu == QUEPE) r.corChapeu = hex(0x35506A); if (e.cabelo == LENCO) { const C l[] = {hex(0xD8553A), hex(0x3F7F8C), hex(0xE9A93C), hex(0x7A5AA8)}; r.corChapeu = l[(int)(h(5) * 3.99)]; }
    r.rx = 138 + 16 * h(6); r.ry = 174 + 22 * h(7); r.queixo = (papel & MULHERES ? .62 : .66) + .1 * h(8); r.orelha = .9 + .25 * h(9); r.nariz = h(10) < .5 ? NARIZ_BOLA : NARIZ_L; r.chapeu = e.chapeu < 0 ? SEM_CHAPEU : e.chapeu; r.penteado = e.cabelo; r.bigode = e.barba; r.monoculo = papel == SENHOR && ano < 1920 && h(11) < .2; r.oculos = !r.monoculo && !crianca && h(12) < .14;
    g.roupa = vestir(e.roupa, ano, papel, sem); g.altura = (papel & MULHERES ? .93 : 1) * (.95 + .09 * h(13)); g.largura = .94 + .2 * h(14); if (crianca) { g.altura = .66 + .1 * h(13); g.cabeca = 1.22; g.largura = .92; r.orelha = 1.05; if (g.roupa.calca == CALCA_SOCIAL && !g.roupa.saia) { g.roupa.calca = BERMUDA; } if (papel == MENINO && ano < 1930 && h(15) < .6) g.roupa.calcado = DESCALCO; } return g;
}
