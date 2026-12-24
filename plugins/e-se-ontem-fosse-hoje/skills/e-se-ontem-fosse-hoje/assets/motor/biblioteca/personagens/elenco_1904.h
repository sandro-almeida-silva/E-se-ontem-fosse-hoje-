// Elenco da historia do Ratao (Rio, 1904) com o corpo novo. O rosto de cada um continua no arquivo dele; aqui entram a roupa e as medidas.
#pragma once
#include "dona_nena_completa.h"
#include "epoca.h"
#include "fiscal.h"
#include "morador.h"
#include "moradora.h"
#include "passageiro.h"
#include "ratao.h"
#include "ratoeiro.h"

inline const Gente& ratao() { static const Gente g{L"RATAO", RATAO, {.peca = BLAZER, .cor = hex(0x6B5A78), .detalhe = hex(0xC9402F), .dentro = hex(0xF5EBDB), .calca = CALCA_SOCIAL, .corCalca = hex(0x4A3F5C), .calcado = SOCIAL, .corCalcado = hex(0x5B3426), .corGravata = hex(0xC9402F), .borboleta = true, .aberto = true, .coleteBaixo = true, .correnteRelogio = true, .corColete = hex(0xD9A23C)}, 1, 1.1}; return g; }
// o mesmo Ratao, vestido de hoje: so o chapeu e o bigode ficam
inline const Gente& rataoHoje() { static const Gente g{L"RATAO DE HOJE", RATAO, {.peca = JAQUETA, .cor = hex(0x6B5A98), .dentro = hex(0xE9A93C), .calca = JEANS, .corCalca = hex(0x35406A), .calcado = TENIS, .corCalcado = hex(0xD9483A), .relogio = true, .corrente = true, .corAcessorio = hex(0x2E2638)}, 1, 1.1}; return g; }
inline const Gente& fiscal() { static const Gente g{L"FISCAL", FISCAL, {.peca = FARDA, .cor = hex(0x2F6B6A), .calca = CALCA_SOCIAL, .corCalca = hex(0x274B55), .calcado = BOTA, .corCalcado = hex(0x3A2622), .corGravata = hex(0xC9402F)}, 1.02, 1}; return g; }
inline const Gente& morador() { static const Gente g{L"MORADOR", MORADOR, {.peca = CAMISA, .cor = hex(0xE4D3B0), .curta = false, .calca = CALCA_SOCIAL, .corCalca = hex(0x5C5470), .calcado = BOTA, .corCalcado = hex(0x5B3426), .suspensorio = true, .porDentro = true, .corSuspensorio = hex(0x9A4B32)}, .98, 1}; return g; }
inline const Gente& moradora() { static const Gente g{L"MORADORA", MORADORA, {.peca = BLUSA, .cor = hex(0x3F7F8C), .detalhe = hex(0xF5EBDB), .calcado = BOTA, .corCalcado = hex(0x4A2C22), .saia = true, .avental = true, .corSaia = hex(0x356A78)}, .95, 1}; return g; }
inline const Gente& passageiro() { static const Gente g{L"PASSAGEIRO", PASSAGEIRO, {.peca = BLAZER, .cor = hex(0xC98B4A), .detalhe = hex(0xF5EBDB), .dentro = hex(0xF5EBDB), .calca = CALCA_SOCIAL, .corCalca = hex(0x8A5A3A), .calcado = SOCIAL, .corCalcado = hex(0x5B3426), .corGravata = hex(0xC9402F), .borboleta = true, .aberto = true, .coleteBaixo = true, .corColete = hex(0x3F5C8C)}, 1, .98}; return g; }
inline const Gente& ratoeiro() { static const Gente g{L"RATOEIRO", RATOEIRO, {.peca = CAMISA, .cor = hex(0x8FA06A), .curta = false, .calca = CALCA_SOCIAL, .corCalca = hex(0x6A5040), .calcado = BOTA, .corCalcado = hex(0x3A2622), .corGravata = hex(0xC9402F), .suspensorio = true, .porDentro = true, .lenco = true, .corSuspensorio = hex(0x5A3A2C)}, .97, 1.02}; return g; }
// Dona Nena com o rosto dela e roupa de 1904
inline const Gente& nena1904() { static const Gente g = [] { Gente q{L"DONA NENA", MORADORA, {.peca = BLUSA, .cor = hex(0x4B4F96), .detalhe = hex(0xF5EBDB), .calcado = BOTA, .corCalcado = hex(0x4A2C22), .saia = true, .avental = true, .corSaia = hex(0x3E427E), .corAvental = hex(0xE9A93C)}, .92, 1.12}; q.rosto.pele = hex(0xC68453); q.propria = [](double w, const Pose& p) { Origem o({0, 0}, .76); if (w < 0) { Achata a({0, 0}, -1, 1); Origem k({-262, -978}, 1); nena::cabeca(-w, p); } else { Origem k({-262, -978}, 1); nena::cabeca(w, p); } }; return q; }(); return g; }
