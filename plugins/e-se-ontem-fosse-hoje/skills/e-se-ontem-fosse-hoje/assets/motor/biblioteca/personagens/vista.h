// Vista do personagem: giro 0 = frente, 1 = tres quartos. Valores no meio giram a cabeca aos poucos.
#pragma once
#include "membros.h"
#include "rosto/bounce.h"

inline double g2(double frente, double lado, double giro) { return frente + (lado - frente) * giro; }
inline P g2(P frente, P lado, double giro) { return frente + (lado - frente) * giro; }
inline Ln g2(const Ln& frente, const Ln& lado, double giro) { Ln r; for (size_t i = 0; i < frente.size(); i++) r.push_back(g2(frente[i], lado[i], giro)); return r; }
