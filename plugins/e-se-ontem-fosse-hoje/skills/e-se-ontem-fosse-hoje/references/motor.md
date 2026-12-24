# Motor 3D

C++20, sem placa de vídeo: raios com Embree, limpeza de ruído com OIDN, materiais do Poly Haven (domínio público, CC0) baixados por `preparar.sh`.

Aprenda pelo exemplo: `assets/motor/exemplo/historia.cpp` é o vídeo modelo inteiro. Procure a cena parecida com a que vai fazer e leia só ela.

| Arquivo em `assets/motor/` | O que tem |
|---|---|
| `direcao3d.h` | Câmera por pontos (`rota`), tremor, gestos prontos, tipos de passagem |
| `montagem3d.h` | Junta as cenas, legenda, modos de uso. Vai na última linha do `historia.cpp` |
| `atores3d.h` | `Tipo3` (como é a pessoa), `Ator` (pose), `gente`, mãos, rosto, formigas |
| `lugares3d.h` | Peças (`cx` caixa, `pl` plano, `telhado`, `casa`, `arvore`, `palmeira3`, `vela`, `banco`) e os lugares do modelo |
| `detalhes3d.h` | Miudezas de época: azulejo, damasco, quadro, tinteiro, ampulheta, poço, carro de boi, galinha |
| `mar3d.h` | Mar com ondas (`mar`, `boia` para o que flutua, `marDia`, `marTarde`, `marManha`, `marNublado`), navios de guerra, pesqueiro, jangada, bandeiras, fumaça, respingo, lagosta e canguru. Inclua depois de `atores3d.h` |
| `raios3d.h`, `motor3d.h` | Luz, ar, lente, película e geometria; os ajustes estão em [cinema.md](cinema.md). Só mexa aqui para um defeito que vale para todos os vídeos |
| `materiais.sh` | Lista do que se baixa. Objeto novo: acrescente a linha `nome repositório` e rode de novo |

## Medidas

Metros. x para a direita, y para cima, z para quem vê. Gente de frente olha para +z, e a mão **direita** dela fica em -x. `vira` está em radianos.

## Uma cena

```cpp
Cam3 cena3(double t, double D) {              // t: segundos desde o começo da cena; D: duração
    luzDia(); rua1904(t);                     // luz e lugar
    const Tipo3& k = pessoa(0); Ator a; a.t = t; a.pos = v3(0, 0, .4); a.vira = .3;
    a.r = falando(cara(L"NEUTRO", L"SURPRESO", t, w(21)), t);   // muda de expressão na palavra 21
    a.d = indo(k, a, v3(-.12, 1.1, .7), v3(0, 0, 1), v3(0, -1, 0), APONTA);   // mão direita: ponto, dedos, palma, gesto
    a.e = cintura(-1); gente(k, a);           // mão esquerda na cintura
    Cam3 c = rota(t, {{0, v3(-3, 3.4, 6), v3(0, 1.2, 0), 48}, {D, v3(-.5, 1.6, 2.4), v3(0, 1.4, 0), 38}});
    c.abre = .3; return c;                    // abre: quanto o fundo desfoca; foco: distância (0 = no alvo)
}
```

- `rota` recebe pontos `{tempo, posição, alvo, lente, inclinação}` e passa por eles sem parar. Três pontos fazem dois movimentos.
- `w(n)` é o instante da palavra `n` dentro da cena. Prenda a ação a ela, e não a um número solto.
- `sm(a, b, t)` vai de 0 a 1 com suavidade. `salto(t)` passa do ponto e volta.
- Gestos prontos: `solto`, `cintura`, `cruzaPeito`, `alto`, `abre3`, `reza`, `pega` (segura um cabo), `mistura3` (de um gesto para outro). Mãos: `SOLTA, ABERTA, PUNHO3, APONTA, PEGA3, REZA3, CONCHA`. `Braco.leva` desenha o objeto preso à mão.
- `poe(malha, matriz, material)` põe uma coisa. Abra `Grupo g;` antes de um objeto de várias peças. `poeModelo("wooden_crate_01", T(...) * Ry(...))` põe um objeto escaneado.
- Placa: `letras({L"LINHA 1"}, largura, altura, fundo, tinta, L"Cambria", tamanho)` com `papelM`.
- Luz de vela ou lampião: `mu.luz.push_back({posição, cor, alcance})`. De dia: `luzDia()`.

A lista final:

```cpp
vector<Cena> cenas() { return {{0, cena1, CHICOTE, 1, 0}, {7, cena2, FUSAO}, {12, cena3, ESCURO}, {18, cena4, CORTE}}; }
```

Cada item é a palavra em que a cena começa, a função e como ela **sai** para a próxima. As opções são `CORTE, CHICOTE, VULTO, CLARAO, FOCO, ESCURO, FUSAO`. `CHICOTE` e `VULTO` levam a direção.

## Elenco novo

```cpp
{.pele = hex(0x8A5638), .cabelo = hex(0x231820), .pano = hex(0xB5533C), .alt = .92, .larg = .88, .veste = CAMISA3, .pent = 3, .nariz = 1, .semente = 12, .calcado = 1}
```

`veste`: `HABITO3, BATINA3, TOGA3, CAMISA3`. `pent`: 0 tonsura, 1 curto, 2 crespo, 3 chanel. `calcado`: 0 descalço, 1 sandália, 2 sapato, 3 tênis. Mantenha `larg` entre .85 e 1,04 e `barriga` até .10: acima disso o corpo deixa de ser cápsula magra. Roupa que falta (vestido, farda, terno, chapéu) se acrescenta em `gente()`, com a silhueta do mesmo corpo.

## Armadilhas

- Objeto escaneado pode vir com vários itens ou longe da origem. Veja antes: `$(renderizar.sh PASTA compila) vitrine saida.ppm nome1 nome2`. Escolha o item por número e use `centra`.
- Luz fraca em lugar fechado: ajuste `mu.luzK`, `mu.ambK` e `mu.expo` na cena, e não o motor.
- Perto demais: a câmera a menos de 1,2 cm de algo é acusada por `colide`.
- Nas fusões, a cena continua sendo calculada um pouco além de `D` e antes de 0. Prenda as contas com `sm` ou `clamp`.
- `-ffast-math` está ligado: não dependa de NaN ou infinito.
- **Navio escuro:** casco contra o sol vira silhueta. Ponha `mu.sol` do lado da câmera depois de escolher a luz do mar.
- **Texto cortado em placa:** `letras` corta o que passa de 800 pontos de largura. Use até 780 e aumente a peça, não a imagem.
- **Ordem dos campos de `Mat`:** `traco` vem antes de `foto`; fora da ordem não compila.
- **Relógio, telefone, microfone:** confira a época do modelo e a hora que a história pede.
