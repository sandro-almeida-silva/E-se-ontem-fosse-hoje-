// Cena aprovada: cozinha de sitio, Dona Nena, o filtro de barro e o vendedor.
#include "../biblioteca.h"

int main(int c, char** v) {
    if (c < 2) { puts("uso: cozinha_agua_fresca saida.ppm"); return 2; }
    const Pos nena{262, 1308}, vend{858, 1308}, jan{517, 50};
    // cenario
    paredeReboco();
    tijoloAparente({{-20, 460}, {60, 420}, {120, 460}, {104, 530}, {130, 590}, {50, 630}, {-20, 610}}, 1);
    tijoloAparente({{990, 230}, {1040, 200}, {1100, 230}, {1100, 380}, {1030, 360}, {1000, 300}}, 2);
    azulejos(805);
    vigasTeto();
    janela(jan);
    prateleira(-20, 272, 276, 28, 60, true);
    poteVidro(52, 270, 84, 112, hex(0xC8542F)); poteVidro(143, 270, 74, 88, hex(0xE0A63C)); canecaLouca(214, 270, 56, 60, hex(0xD9D4C8));
    prateleira(-20, 96, 276, 24, 61, false);
    panela(64, 94, 116, 62, hex(0x4B62A8)); panela(182, 94, 88, 54, hex(0xB8452F));
    varao(800, 1090, 30);
    frigideiraCobre(842, 46, 38, 74); frigideiraCobre(942, 46, 52, 58); frigideiraCobre(1044, 46, 34, 92);
    luzJanela(jan);
    blurImg(2.2);  // so o fundo fica fora de foco
    // personagens atras da mesa
    vendedor(vend);
    donaNena(nena);
    // mesa e objetos
    mesa({540, 1308}); gaveta({540, 1616});
    toalhinhaCroche({556, 1376}); filtroBarro({556, 1376}); canecaEsmaltada({556, 1402});
    purificador({904, 1386});
    // bracos na frente
    fioEletrico({{1010, 1330}, {1052, 1300}, {1050, 1190}, {1016, 1090}, {940, 1050}, {820, 1068}, {760, 1030}, {748, 964}});
    vendedorBraco(vend); tomada(748, 940); vendedorMao(vend);
    donaNenaBraco(nena);
    // acabamento
    poeira(); luzFrente(jan); vinheta();
    legenda(L"\u00C1GUA", L"FRESCA", 1498);
    return salvarPPM(v[1]) ? 0 : 1;
}
