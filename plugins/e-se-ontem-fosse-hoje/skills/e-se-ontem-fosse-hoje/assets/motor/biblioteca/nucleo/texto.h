// Texto como contorno vetorial, lido da fonte instalada no Windows.
#pragma once
#include "desenho.h"

inline Path texto(const wstring& s, double x, double y, double alt, const wchar_t* fonte, bool centro = true, double* larg = nullptr) {
    HDC dc = CreateCompatibleDC(nullptr); HFONT f = CreateFontW(-1000, 0, 0, 0, 900, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_ONLY_PRECIS, 0, ANTIALIASED_QUALITY, 0, fonte); SelectObject(dc, f); MAT2 id = {{0, 1}, {0, 0}, {0, 0}, {0, 1}}; Path out; double px = 0, k = alt / 1000; auto fx = [](FIXED v) { return v.value + v.fract / 65536.; };
    for (wchar_t ch : s) { GLYPHMETRICS g; DWORD n = GetGlyphOutlineW(dc, ch, GGO_NATIVE, &g, 0, nullptr, &id); if (n != GDI_ERROR && n) { vector<BYTE> b(n); GetGlyphOutlineW(dc, ch, GGO_NATIVE, &g, n, b.data(), &id);
            for (BYTE* q = b.data(); q < b.data() + n;) { auto* h = (TTPOLYGONHEADER*)q; BYTE* e = q + h->cb; Ln l{{fx(h->pfxStart.x), fx(h->pfxStart.y)}}; q += sizeof *h; while (q < e) { auto* c = (TTPOLYCURVE*)q; if (c->wType == TT_PRIM_LINE) for (int i = 0; i < c->cpfx; i++) l.push_back({fx(c->apfx[i].x), fx(c->apfx[i].y)}); else for (int i = 0; i < c->cpfx - 1; i++) { P a = l.back(), m{fx(c->apfx[i].x), fx(c->apfx[i].y)}, z{fx(c->apfx[i + 1].x), fx(c->apfx[i + 1].y)}; if (i < c->cpfx - 2) z = (m + z) * .5; for (int t = 1; t <= 8; t++) { double u = t / 8.; l.push_back(a * ((1 - u) * (1 - u)) + m * (2 * u * (1 - u)) + z * (u * u)); } } q += sizeof(TTPOLYCURVE) + (c->cpfx - 1) * sizeof(POINTFX); } for (auto& v : l) v = {px + v.x * k, -v.y * k}; out.push_back(l); q = e; } }
        else GetGlyphOutlineW(dc, ch, GGO_METRICS, &g, 0, nullptr, &id);
        px += g.gmCellIncX * k; }
    DeleteObject(f); DeleteDC(dc); if (larg) *larg = px; for (auto& l : out) for (auto& v : l) v = {v.x + x - (centro ? px / 2 : 0), v.y + y}; return out;
}
