// As 14 expressoes. Cada uma junta 2 olhos, 2 sobrancelhas, 1 boca e os extras.
// Escritas para quem olha para a DIREITA; espelha() vira para a esquerda.
#pragma once
#include "boca.h"
#include "extras.h"
#include "olho.h"
#include "sobrancelha.h"

struct Expressao { Olho oE, oD; Sobrancelha sE, sD; Boca boca; Extras extras; };
struct ExpressaoNomeada { const wchar_t* nome; Expressao e; };

inline const vector<ExpressaoNomeada>& expressoes() {
    //        olho: abre cima baixo incl fecha arco pupila ox oy | sobrancelha: altura angulo arco | boca: larg curva incl abre forma dentes lingua range onda dx | suor lagrima corado raiva
    static const vector<ExpressaoNomeada> v = {
        {L"NEUTRO",       {{1, .25}, {1, .25}, {0, 0, 1}, {0, 0, 1}, {.55, 5}, {}}},
        {L"FELIZ",        {{1.05, .05, .22}, {1.05, .05, .22}, {.6, 0, 1.3}, {.6, 0, 1.3}, {.9, 24, 0, 44, .08, 1, .8}, {0, 0, .5, 0}}},
        {L"BRAVO",        {{1, .34, .12, .42, 0, 0, .9}, {1, .34, .12, .42, 0, 0, .9}, {-.9, -1, .1}, {-.9, -1, .1}, {.72, -14, 0, 34, .5, 0, 0, 1}, {0, 0, .35, 1}}},
        {L"ASSUSTADO",    {{1.32, 0, 0, 0, 0, 0, .55}, {1.32, 0, 0, 0, 0, 0, .55}, {1.3, .5, 1.2}, {1.3, .5, 1.2}, {.6, -8, 0, 50, .45, .8, .7}, {1, 0, 0, 0}}},
        {L"TRISTE",       {{.95, .3, 0, -.38, 0, 0, 1.05, 0, .35}, {.95, .3, 0, -.38, 0, 0, 1.05, 0, .35}, {.2, .95, .4}, {.2, .95, .4}, {.55, -20}, {0, 1, 0, 0}}},
        {L"DESCONFIADO",  {{1, .58, .2, .12, 0, 0, .95, .8, 0}, {1, .44, .22, 0, 0, 0, .95, .8, 0}, {-.7, -.45, .3}, {1, -.1, 1.5}, {.5, -7, 7, 0, .3, 0, 0, 0, 0, 8}, {}}},
        {L"GARGALHADA",   {{1, 0, 0, 0, 1, 1}, {1, 0, 0, 0, 1, 1}, {.8, .1, 1.4}, {.8, .1, 1.4}, {1, 20, 0, 64, .06, 1, 1}, {0, .7, .7, 0}}},
        {L"DEBOCHADO",    {{1, .38, 0, 0, 0, 0, 1, .7, .2}, {1, .38, 0, 0, 0, 0, 1, .7, .2}, {-.1, 0, 1}, {.8, 0, 1.4}, {.95, 24, 14}, {0, 0, .4, 0}}},
        {L"SURPRESO",     {{1.25, 0, 0, 0, 0, 0, .85}, {1.25, 0, 0, 0, 0, 0, .85}, {1.5, 0, 1.6}, {1.5, 0, 1.6}, {.3, 0, 0, 48, .4, 0, .5}, {}}},
        {L"PENSATIVO",    {{1, .15, 0, 0, 0, 0, 1, .55, -.6}, {1, .15, 0, 0, 0, 0, 1, .55, -.6}, {-.2, -.2, .7}, {1, .1, 1.5}, {.4, -5, 6, 0, .3, 0, 0, 0, 0, 16}, {}}},
        {L"ORGULHOSO",    {{1, 0, 0, 0, 1, -.75}, {1, 0, 0, 0, 1, -.75}, {.9, .1, 1.4}, {.9, .1, 1.4}, {.8, 26}, {0, 0, .6, 0}}},
        {L"ENVERGONHADO", {{1, .25, 0, -.2, 0, 0, .95, -.75, .5}, {1, .25, 0, -.2, 0, 0, .95, -.75, .5}, {.5, .8, .6}, {.5, .8, .6}, {.6, 3, 0, 0, .3, 0, 0, 0, .8}, {.8, 0, 1, 0}}},
        {L"CANSADO",      {{.95, .56, .1, -.15, 0, 0, 1, 0, .4}, {.95, .56, .1, -.15, 0, 0, 1, 0, .4}, {-.2, .55, .5}, {-.2, .55, .5}, {.42, -8, 0, 34, .35, 0, 1}, {1, 0, .4, 0}}},
        {L"DESESPERADO",  {{1.32, 0, 0, 0, 0, 0, .42}, {1.32, 0, 0, 0, 0, 0, .42}, {1.2, 1, .8}, {1.2, 1, .8}, {.85, -16, 0, 72, .4, .9, 1}, {1, 1, 0, 0}}},
    };
    return v;
}
inline Expressao espelha(Expressao e) { swap(e.oE, e.oD); swap(e.sE, e.sD); e.oE.ox *= -1; e.oD.ox *= -1; e.boca.inclina *= -1; e.boca.dx *= -1; return e; }
