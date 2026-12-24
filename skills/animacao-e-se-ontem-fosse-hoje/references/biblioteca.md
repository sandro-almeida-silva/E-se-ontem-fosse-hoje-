# Biblioteca: montar uma cena

Fica em `C:\videos\biblioteca`. O `LEIA-ME.md` de lá é o manual completo e o mais atual; esta página traz o que se usa em toda cena. `cenas/ratos.cpp` é o melhor exemplo, com 16 cenas aprovadas: copie dele a solução de um problema parecido.

## Onde está cada coisa

| Pasta | Conteúdo |
|---|---|
| `nucleo/` | `desenho` (traço, sombra, transparência), `texto`, `materiais`, `camera`, `mundo` (metros e sol), `som`, `video` |
| `personagens/` | `figura` (qualquer pessoa, qualquer ângulo), `epoca`, `pessoa` (rosto), `roupas`, `guarda_roupa`, `gestos`, `proporcao`, `caminhada`, `elenco_1904` |
| `personagens/rosto/` | `olho`, `sobrancelha`, `boca`, `extras`, `expressoes`, `bounce` |
| `objetos/` | Um arquivo por objeto: balcão, placa, moeda, saco, jornal, rato, gaiola, mala, bonde, casa, árvore, carro, celular e outros |
| `cenario/` | Um arquivo por lugar: repartição, quintal, rua antiga, beco, estação, cozinha, cadeia, estúdio, rua real e outros |
| `cenas/` | Uma história por arquivo, mais `_som.cpp` e `_tempos.h` |

A primeira linha de cada arquivo diz o que ele desenha e onde fica a âncora, o ponto do item que cai em (x, y). Leia essa linha antes de posicionar. `biblioteca.h` inclui tudo.

## Uma cena

A coordenada é sempre a da imagem final, 1080×1920, mesmo no rascunho.

```cpp
// 3. Rio de Janeiro, mil novecentos e quatro.
v.push_back({13, cam(540, 940, 1.05, 1.4, 1.4, 540, 880, 1.15, .045), [](double t, Quadro q) {
    fundo(q, .75, 2, [] { reparticao(); });                       // anda menos que os personagens e fica desfocado
    Camera c(q);                                                  // daqui para baixo, plano dos personagens
    Atitude f = mira({640, 860}, PEGAR, {915, 1000}, APOIAR);     // mão direita e mão esquerda da pessoa
    f.levaD = [](P g, double) { moeda({g.x - 8, g.y - 26, 1.1}); };
    gentil({830, 1545, .84}, 40, muda(NEUTRO, ORGULHOSO, t, w(16)), fiscal(), f);
    balcaoCanto(585, 1010);                                       // desenhado depois: fica na frente do fiscal
    Atitude pede = mira({395, 1100}, OFERECER, {0, 0}, LIVRE); pede.miraE = false;   // só a mão direita alcança; a esquerda fica solta
    figurante({255, 1560, .84}, 320, TRABALHADOR, 7, t, FELIZ, pede);
    placa({540, 240}, {L"COMPRA-SE", L"RATO"}, 78);
}});
```

- `{13, ...}`: a cena começa junto da palavra 13.
- `t`: segundos desde o começo da cena. `w(16)`: o instante da palavra 16, já nessa contagem.
- `gentil`: pessoa com sombra no chão. Recebe posição dos pés, ângulo, expressão, pessoa e atitude. `figurante` faz o mesmo com gente sorteada do ano.
- `passa(t, a, b)`: vai de 0 a 1 entre dois instantes, acelerando e freando. `meio(p, q, k)`: ponto entre dois pontos.
- Para algo de hoje, use `gente(HOJE, ...)`, porque `figurante` usa o ano da história.

## Medidas que ajudam

- Escala .84 deixa um adulto com cerca de 60% da altura da tela, dos pés ao chapéu. O centro da cabeça fica cerca de 1090 × escala acima dos pés, e o ombro, 830 × escala.
- A mão alcança cerca de 330 × escala a partir do ombro.
- De frente, a mão **direita** da pessoa aparece na **esquerda** da tela.
- A legenda ocupa a faixa de 66% a 83% da altura (y de 1267 a 1594). Rostos, placas e a ação principal ficam acima dela.

## Ordem de desenho

O que é desenhado depois fica na frente. Fundo, gente de trás, objeto grande, gente da frente, objeto na mão, placa. A legenda e os cantos escuros entram sozinhos no fim.

## Objeto, lugar ou personagem novo

Um arquivo por item, com a âncora na primeira linha, e um `#include` em `biblioteca.h`. Use `forma` (contorno, sombra e borda de luz) com cor da paleta. Em objeto que existe de verdade, confira a aparência em uma fonte da época. Sem marca real.

Desenhe o item sozinho em uma cena provisória e olhe com `olhar.ps1` antes de usá-lo na história.

## Tropeços que já custaram tempo

- `//` no meio de uma função de uma linha só comenta o resto dela. Use `/* */`.
- Não compile com `-march=native`: a imagem deixa de sair idêntica à aprovada.
- Dentro da cena, `q` é o quadro da câmera. Uma `Atitude q` em um bloco interno esconde esse nome.
- `-3 * v.size()` é conta sem sinal e vira um número enorme. Converta para `int` ou `double`.
- Acento em texto do código: escreva `L"R\u00C9IS"`; se a letra seguinte também for de 0 a 9 ou A a F, separe em `L"\u00C9" L"A"`.
- O tremor de corte e a legenda contam em quadros de 1/24 s. Arredonde como `cenas/ratos.cpp` faz.
