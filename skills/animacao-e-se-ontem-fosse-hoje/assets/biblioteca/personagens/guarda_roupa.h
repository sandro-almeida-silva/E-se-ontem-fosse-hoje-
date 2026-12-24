// Trajes prontos do vendedor. Para criar outro, copie uma linha e troque pecas, cores e acessorios.
#pragma once
#include "vendedor_vistas.h"

inline const vector<Figurino>& guardaRoupa() {
    static const vector<Figurino> g = {
        trajeVendedor(),
        {.nome = L"CAMISETA", .peca = CAMISETA, .cor = hex(0x2F8F86), .detalhe = hex(0xF2B33D), .estampa = FAIXA, .calca = JEANS, .calcado = TENIS, .corCalcado = hex(0xD9483A), .relogio = true, .pulseira = true},
        {.nome = L"JAQUETA JEANS", .peca = JAQUETA, .cor = hex(0x5580B0), .dentro = hex(0xF4EEE2), .calca = JEANS, .corCalca = hex(0x3A3550), .calcado = BOTA, .corCalcado = hex(0xA8682F), .relogio = true, .corrente = true, .corAcessorio = hex(0x6B3B2A)},
        {.nome = L"MOLETOM E FONE", .peca = MOLETOM, .cor = hex(0x7A5AA8), .calca = JOGGER, .corCalca = hex(0x4A4A5C), .calcado = TENIS, .corCalcado = hex(0xF2B33D), .fone = true, .corAcessorio = hex(0xD9483A)},
        {.nome = L"BLAZER", .peca = BLAZER, .cor = hex(0x34476F), .detalhe = hex(0xD9483A), .dentro = hex(0xF7F2E8), .calca = CALCA_SOCIAL, .corCalca = hex(0x2C3A5E), .calcado = SOCIAL, .corCalcado = hex(0x5A2E22), .gravata = true, .corGravata = hex(0xB03A3A), .relogio = true, .oculos = true, .corAcessorio = hex(0x3A2A2A)},
        {.nome = L"FLORAL E BERMUDA", .peca = CAMISA, .cor = hex(0x1F6F86), .detalhe = hex(0xF28C5A), .estampa = FLORAL, .calca = BERMUDA, .corCalca = hex(0xD8BE8E), .calcado = CHINELO, .corCalcado = hex(0x2F5FA8), .pulseira = true, .corrente = true},
        {.nome = L"XADREZ", .peca = CAMISA, .cor = hex(0xB8403A), .detalhe = hex(0x2A2440), .estampa = XADREZ, .curta = false, .calca = JEANS, .corCalca = hex(0x4A6A9A), .calcado = BOTA, .corCalcado = hex(0x8A5230), .relogio = true, .bone = true, .corAcessorio = hex(0x2E6B4F)},
        {.nome = L"POLO", .peca = POLO, .cor = hex(0x2E7D5B), .detalhe = hex(0xF7F0DF), .calca = CALCA_SOCIAL, .corCalca = hex(0xC2A578), .calcado = TENIS, .corCalcado = hex(0xEDE6DA), .relogio = true, .corAcessorio = hex(0x7A4A2A)},
        {.nome = L"MOCHILA", .peca = CAMISETA, .cor = hex(0xF2EEE4), .detalhe = hex(0x34476F), .estampa = LISTRAS, .calca = JEANS, .corCalca = hex(0x35507F), .calcado = TENIS, .corCalcado = hex(0x2F8F86), .pulseira = true, .bone = true, .mochila = true, .corAcessorio = hex(0xC8472F)},
        {.nome = L"COLETE", .peca = COLETE, .cor = hex(0x6B4A3A), .detalhe = hex(0xC49A6A), .estampa = RISCA, .dentro = hex(0xF4E8D0), .calca = CALCA_SOCIAL, .corCalca = hex(0x4A3A3A), .calcado = SOCIAL, .corCalcado = hex(0x3A2420), .gravata = true, .corGravata = hex(0x2F6F5F), .relogio = true, .corAcessorio = hex(0x3A2A2A)},
        {.nome = L"JAQUETA BORDO", .peca = JAQUETA, .cor = hex(0x8A2F3A), .dentro = hex(0x2C2A3A), .calca = JEANS, .corCalca = hex(0x2F3C5E), .calcado = TENIS, .corCalcado = hex(0xF4EFE6), .pulseira = true, .oculos = true},
        {.nome = L"MOLETOM VERDE", .peca = MOLETOM, .cor = hex(0x5F8A4A), .calca = BERMUDA, .corCalca = hex(0x3A3F55), .calcado = TENIS, .corCalcado = hex(0x3A3A4A), .relogio = true, .bone = true, .corAcessorio = hex(0xE2A02E)},
    };
    return g;
}
