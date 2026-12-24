// Video da troca de expressao com bounce: frente em cima, 3/4 embaixo.
// uso: ficha_animada nena|vendedor saida.mp4 parte total   (cada processo faz um trecho)
#include "../nucleo/texto.h"
#include "../personagens/dona_nena_completa.h"
#include "../personagens/vendedor_completo.h"

const int QPS = 30, QUADROS = 36;  // 1,2 s por expressao

int main(int c, char** v) {
    if (c < 5) { puts("uso: ficha_animada nena|vendedor saida.mp4 parte total"); return 2; }
    const bool n = string(v[1]) == "nena"; const auto& ex = expressoes(); const int N = (int)ex.size(), total = (N + 1) * QUADROS;  // volta ao neutro no fim
    const int a = total * atoi(v[3]) / atoi(v[4]), b = total * (atoi(v[3]) + 1) / atoi(v[4]);
    const double k = n ? 1.12 : 1.16; const Pos cima{540, n ? 500. : 470., k}, baixo{540, n ? 1460. : 1430., k};
    // o corpo nao se mexe: desenha uma vez e guarda
    auto fundo = [](double y, C x, C z) { paint(fillM(ret(0, y + TOPO, 1080, 960)), [=](double px, double py) { return mix(x, z, sm(100, 760, hypot(px - 540, py - TOPO - y - 460))); }); };
    fundo(0, hex(0xF6DDB4), hex(0xD9A877)); if (n) donaNenaCorpo(cima, 0); else vendedorCorpo(cima, 0);
    fundo(960, hex(0xEFC9A0), hex(0xBF7953)); if (n) donaNenaCorpo(baixo, 1); else vendedorCorpo(baixo, 1);
    paint(fillM(ret(0, 954 + TOPO, 1080, 12)), cor(TINTA)); paint(fillM(texto(L"FRENTE", 36, 64 + TOPO, 34, L"Arial Black", false)), cor(TINTA)); paint(fillM(texto(L"TR\u00CAS QUARTOS", 36, 1024 + TOPO, 34, L"Arial Black", false)), cor(TINTA));
    const vector<C> base = img;
    FILE* f = _popen((string("ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -c:v libx264 -preset veryfast -threads 2 -crf 15 -pix_fmt yuv420p \"") + v[2] + "\"").c_str(), "wb"); if (!f) return 1;
    vector<unsigned char> o(1080 * 1920 * 3);
    for (int q = a; q < b; q++) {
        img = base; const int i = q / QUADROS; double t = (q % QUADROS) / (double)QPS;
        // perto do fim do trecho ja comeca o encolhimento da troca seguinte
        const Expressao &antes = ex[(i + N - 1) % N].e, &agora = ex[i % N].e, &depois = ex[(i + 1) % N].e; const double falta = t - QUADROS / (double)QPS;
        Pose p = i == 0 ? Pose{agora} : troca(antes, agora, t); if (falta > -.1 && i < N) { Pose s = troca(agora, depois, falta); p = s; }
        if (n) { donaNenaCabeca(cima, 0, p); donaNenaCabeca(baixo, 1, p); } else { vendedorCabeca(cima, 0, p); vendedorCabeca(baixo, 1, p); }
        // nome da expressao, com o mesmo bounce
        double m = i == 0 ? 1 : .6 + .4 * mola(t + .03); { Em em({540, 984, m}, {0, 0}); Path tx = texto(ex[i % N].nome, 0, 0, 84, L"Arial Black"); paint(strokeM(tx, 26, true), cor(TINTA)); paint(fillM(tx), cor(hex(0xFFD84A))); }
        for (int y = 0; y < 1920; y++) for (int x = 0; x < 1080; x++) { float r = 0, g = 0, z = 0; for (int j = 0; j < SS; j++) for (int h = 0; h < SS; h++) { C& w = img[(size_t)((y + TOPO) * SS + j) * W + x * SS + h]; r += w.r; g += w.g; z += w.b; } int d = 0; for (float w : {r, g, z}) o[(y * 1080 + x) * 3 + d++] = (unsigned char)(clamp(w / (SS * SS), 0.f, 1.f) * 255 + .5f); }
        if (fwrite(o.data(), 1, o.size(), f) != o.size()) return 1;
    }
    return _pclose(f);
}
