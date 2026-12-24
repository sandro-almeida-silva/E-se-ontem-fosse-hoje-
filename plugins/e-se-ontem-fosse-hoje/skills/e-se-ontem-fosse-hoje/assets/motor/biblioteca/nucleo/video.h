// Grava um trecho (parte de total) de um video de N quadros, 30 por segundo (ou fps), sem audio.
#pragma once
#include "desenho.h"

inline int gravaVideo(const char* arq, int N, int parte, int total, const function<void(int)>& desenha, int fps = 30, const char* ajuste = "-preset veryfast -crf 16") {
    const int de = N * parte / total, ate = N * (parte + 1) / total; char cmd[600]; snprintf(cmd, 600, "ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s %dx%d -r %d -i - -c:v libx264 %s -threads 1 -pix_fmt yuv420p \"%s\"", TELA_L, TELA_A, fps, ajuste, arq);
    FILE* f = _popen(cmd, "wb"); if (!f) return 1; vector<unsigned char> o((size_t)TELA_L * TELA_A * 3);
    for (int i = de; i < ate; i++) {
        desenha(i);
        for (int y = 0; y < TELA_A; y++) for (int x = 0; x < TELA_L; x++) { float r = 0, g = 0, b = 0; for (int j = 0; j < SS; j++) for (int h = 0; h < SS; h++) { C& w = img[(size_t)((y + TOPO) * SS + j) * W + x * SS + h]; r += w.r; g += w.g; b += w.b; } int d = 0; for (float w : {r, g, b}) o[((size_t)y * TELA_L + x) * 3 + d++] = (unsigned char)(clamp(w / (SS * SS), 0.f, 1.f) * 255 + .5f); }
        if (fwrite(o.data(), 1, o.size(), f) != o.size()) return 1;
    }
    return _pclose(f);
}
