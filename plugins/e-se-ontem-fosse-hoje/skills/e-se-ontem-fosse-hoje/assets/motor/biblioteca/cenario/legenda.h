// Legenda: primeira parte em branco, palavra falada em amarelo. y = linha de base.
#pragma once
#include "../nucleo/texto.h"

inline void legenda(const wstring& branco, const wstring& amarelo, double y) {
    y += TOPO;
    double a, b; const double alt = 92, esp = 26; texto(branco, 0, 0, alt, L"Arial Black", false, &a); texto(amarelo, 0, 0, alt, L"Arial Black", false, &b); double x = 540 - (a + b + esp) / 2; Path p = texto(branco, x, y, alt, L"Arial Black", false), q = texto(amarelo, x + a + esp, y, alt, L"Arial Black", false), t = p; junta(t, q); paint(soft(strokeM(t, 30, true), 8), cor(hex(0x1A0F1C, .6f))); paint(strokeM(t, 25, true), cor(hex(0x1F131D))); paint(fillM(p), cor(hex(0xFFFFFF))); paint(fillM(q), cor(hex(0xFFD84A)));
}
