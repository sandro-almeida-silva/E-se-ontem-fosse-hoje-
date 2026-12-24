// Desenha cada item da biblioteca sozinho, com fundo transparente: <pasta>/<nome>.pam
// uso: catalogo pasta [parte total]   (parte/total divide o trabalho entre processos)
#include "../biblioteca.h"

static bool salvarPAM(const string& arq, bool cheio) {
    const int w = W / SS, h = H / SS; vector<unsigned char> o((size_t)w * h * 4);
    int ax = w, ay = h, bx = -1, by = -1;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        double r = 0, g = 0, b = 0, a = 0;
        for (int j = 0; j < SS; j++) for (int i = 0; i < SS; i++) { C& q = img[(size_t)(y * SS + j) * W + x * SS + i]; r += q.r; g += q.g; b += q.b; a += q.a; }
        if (a < .01) continue;
        ax = min(ax, x); bx = max(bx, x); ay = min(ay, y); by = max(by, y);
        unsigned char* p = &o[((size_t)y * w + x) * 4]; int k = 0;
        for (double c : {r, g, b}) p[k++] = (unsigned char)(clamp(c / a, 0., 1.) * 255 + .5);
        p[3] = (unsigned char)(clamp(a / (SS * SS), 0., 1.) * 255 + .5);
    }
    if (bx < 0) return false;
    if (cheio) ay = max(ay, TOPO);  // cenario de tela cheia: mesmo corte da cena
    FILE* f = fopen(arq.c_str(), "wb"); if (!f) return false;
    fprintf(f, "P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n", bx - ax + 1, by - ay + 1);
    for (int y = ay; y <= by; y++) fwrite(&o[((size_t)y * w + ax) * 4], 4, bx - ax + 1, f);
    fclose(f); return true;
}

int main(int c, char** v) {
    if (c < 2) { puts("uso: catalogo pasta [parte total]"); return 2; }
    int parte = c > 3 ? atoi(v[2]) : 0, total = c > 3 ? atoi(v[3]) : 1;
    struct Item { const char* nome; function<void()> f; bool cheio = false; };
    const Pos meio{540, 1308};
    vector<Item> itens = {
        {"dona_nena", [=] { donaNena(meio); donaNenaBraco(meio); }},
        {"vendedor", [=] { vendedor(meio); vendedorBraco(meio); tomada(430, 940); vendedorMao(meio); }},
        {"filtro_barro", [] { filtroBarro({540, 1300}); }},
        {"caneca_esmaltada", [] { canecaEsmaltada({540, 1000}); }},
        {"purificador", [] { purificador({540, 1000}); }},
        {"tomada", [] { tomada(540, 900); }},
        {"fio_eletrico", [] { fioEletrico({{802, 1330}, {844, 1300}, {842, 1190}, {808, 1090}, {732, 1050}, {612, 1068}, {552, 1030}, {540, 964}}); }},
        {"toalhinha_croche", [] { toalhinhaCroche({540, 900}); }},
        {"mesa", [] { mesa({540, 1308}); }},
        {"gaveta", [] { gaveta({540, 900}); }},
        {"panela", [] { panela(540, 900, 116, 62, hex(0x4B62A8)); }},
        {"pote_vidro", [] { poteVidro(540, 900, 84, 112, hex(0xC8542F)); }},
        {"caneca_louca", [] { canecaLouca(540, 900, 56, 60, hex(0xD9D4C8)); }},
        {"frigideira_cobre", [] { frigideiraCobre(540, 700, 52, 58); }},
        {"varao", [] { varao(400, 690, 700); }},
        {"prateleira", [] { prateleira(400, 700, 276, 28, 60, true); }},
        {"parede_reboco", [] { paredeReboco(); }, true},
        {"tijolo_aparente", [] { tijoloAparente({{460, 460}, {540, 420}, {600, 460}, {584, 530}, {610, 590}, {530, 630}, {460, 610}}, 1); }},
        {"azulejos", [] { azulejos(805); }, true},
        {"vigas_teto", [] { vigasTeto(); }},
        {"janela", [] { janela({540, 300}); }},
        {"legenda", [] { legenda(L"\u00C1GUA", L"FRESCA", 1498); }},
    };
    for (size_t i = 0; i < itens.size(); i++) {
        if ((int)(i % total) != parte) continue;
        limpar(); itens[i].f();
        if (!salvarPAM(string(v[1]) + "/" + itens[i].nome + ".pam", itens[i].cheio)) { printf("FALHOU %s\n", itens[i].nome); return 1; }
        printf("%s\n", itens[i].nome);
    }
    return 0;
}
