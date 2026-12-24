// So para Linux: faz o papel das poucas funcoes do Windows que a biblioteca usa (contorno das letras e envio do video ao FFmpeg).
// A biblioteca nao muda. Letras: "Arial Black" vira Archivo Black; "Cambria" vira Caladea, que tem as mesmas medidas.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <map>
#include <string>
#include <vector>
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H
using BYTE = unsigned char; using WORD = unsigned short; using DWORD = uint32_t;
struct FIXED { WORD fract; short value; }; struct MAT2 { FIXED a, b, c, d; }; struct POINTFX { FIXED x, y; };
struct GLYPHMETRICS { int gmBlackBoxX, gmBlackBoxY; int ox, oy; short gmCellIncX, gmCellIncY; };
struct TTPOLYGONHEADER { DWORD cb, dwType; POINTFX pfxStart; }; struct TTPOLYCURVE { WORD wType, cpfx; POINTFX apfx[1]; };
enum { TT_PRIM_LINE = 1, TT_PRIM_QSPLINE = 2, GGO_METRICS = 0, GGO_NATIVE = 2, DEFAULT_CHARSET = 1, OUT_TT_ONLY_PRECIS = 7, ANTIALIASED_QUALITY = 4 };
constexpr DWORD GDI_ERROR = 0xFFFFFFFFu;
struct DcFalso { FT_Face f = nullptr; }; using HDC = DcFalso*; using HFONT = FT_Face;
inline FILE* _popen(const char* c, const char*) { return popen(c, "w"); }
inline int _pclose(FILE* f) { return pclose(f); }
inline HDC CreateCompatibleDC(void*) { return new DcFalso; }
inline void DeleteDC(HDC d) { delete d; }
inline void DeleteObject(HFONT) {}
inline HFONT CreateFontW(int, int, int, int, int, int, int, int, int, int, int, int, int, const wchar_t* nome) {
    static FT_Library lib = [] { FT_Library l; FT_Init_FreeType(&l); return l; }(); static std::map<std::wstring, FT_Face> m; auto it = m.find(nome); if (it != m.end()) return it->second;
    const std::wstring n = nome; const std::string arq = n == L"Arial Black" || n == L"Impact" ? std::string(PASTA_LETRAS) + "/ArchivoBlack-Regular.ttf" : std::string(PASTA_LETRAS) + "/Caladea-Bold.ttf";
    FT_Face f; if (FT_New_Face(lib, arq.c_str(), 0, &f)) { fprintf(stderr, "letra nao encontrada: %s\n", arq.c_str()); exit(3); } return m[nome] = f; }
inline void SelectObject(HDC d, HFONT f) { d->f = f; }
inline DWORD GetGlyphOutlineW(HDC d, wchar_t ch, unsigned modo, GLYPHMETRICS* g, DWORD n, void* b, const MAT2*) {
    if (FT_Load_Char(d->f, ch, FT_LOAD_NO_SCALE)) return GDI_ERROR; const double k = 1000. / d->f->units_per_EM; memset(g, 0, sizeof *g); g->gmCellIncX = (short)lround(d->f->glyph->metrics.horiAdvance * k); if (modo == GGO_METRICS) return 0;
    static thread_local std::vector<BYTE> s; s.clear(); const FT_Outline& o = d->f->glyph->outline; auto poe = [](const void* p, size_t t) { s.insert(s.end(), (const BYTE*)p, (const BYTE*)p + t); };
    auto fx = [k](FT_Vector v) { auto c = [k](double w) { const double r = w * k, i = floor(r); return FIXED{(WORD)((r - i) * 65535), (short)i}; }; return POINTFX{c(v.x), c(v.y)}; }; int ini = 0;
    for (int c = 0; c < o.n_contours; c++) { const int fim = o.contours[c], N = fim - ini + 1; std::vector<FT_Vector> p; std::vector<bool> on; int s0 = 0; while (s0 < N && !(o.tags[ini + s0] & 1)) s0++; if (s0 == N) { ini = fim + 1; continue; }
        for (int i = 0; i <= N; i++) { const int q = ini + (s0 + i) % N; const bool a = o.tags[q] & 1; if (!a && !on.empty() && !on.back()) { p.push_back({(p.back().x + o.points[q].x) / 2, (p.back().y + o.points[q].y) / 2}); on.push_back(true); } p.push_back(o.points[q]); on.push_back(a); }
        const size_t pos = s.size(); TTPOLYGONHEADER h{0, 24, fx(p[0])}; poe(&h, sizeof h);
        for (size_t i = 1; i < p.size();) { const bool lin = on[i]; TTPOLYCURVE t{(WORD)(lin ? TT_PRIM_LINE : TT_PRIM_QSPLINE), (WORD)(lin ? 1 : 2), {fx(p[i])}}; poe(&t, sizeof t); if (!lin) { POINTFX z = fx(p[i + 1]); poe(&z, sizeof z); } i += lin ? 1 : 2; }
        ((TTPOLYGONHEADER*)(s.data() + pos))->cb = (DWORD)(s.size() - pos); ini = fim + 1; }
    if (b && n >= s.size()) memcpy(b, s.data(), s.size()); return (DWORD)s.size(); }
