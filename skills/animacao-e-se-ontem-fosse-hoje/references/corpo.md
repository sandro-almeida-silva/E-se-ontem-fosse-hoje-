# Corpo, mãos, roupas e escala

Tudo nesta página nasceu de uma correção da pessoa; o motivo de cada uma está em [correcoes.md](correcoes.md).

## Proporção

`personagens/proporcao.h` mede o corpo do queixo (0%) ao chão (100%) e diz onde cada roupa termina:

| Roupa | Mínimo | Ideal | Máximo |
|---|---|---|---|
| Camisa por dentro da calça | 40% | 43% | 46% |
| Camisa ou blusa solta | 46% | 50% | 53% |
| Farda | 52% | 55% | 58% |
| Casaco | 54% | 58% | 61% |
| Vestido | 68% | 80% | 86% |

Cintura em 43%, mão em repouso em 51,5%, gancho da calça em 60%. Personagem novo declara um `Corpo{queixo, chao, roupa}` e confere com `static_assert(NOME.proporcional())`: uma roupa fora da faixa nem compila.

## Braços

- O braço nasce na **ponta do ombro** e afina até o punho, sem linha entre a manga e o tronco. Braço saindo do meio do peito parece pata de aranha.
- Quem decide se o braço passa atrás ou na frente do tronco é o **ombro** (`bracoAtras`), nunca a mão. Se a mão decidisse, o braço trocaria de lado no meio do passo e pareceria atravessar o corpo.
- Alcance: cerca de 330 × escala a partir do ombro. Se o alvo estiver mais longe, aproxime o personagem em vez de esticar o braço.

## Mãos

Veja `assets/referencia/maos.jpg`. A mão é **uma peça só**, lisa, com um contorno por fora, saindo de dentro da manga. Sem risco nos nós dos dedos, sem junta no punho, no cotovelo ou no ombro.

A cena sempre diz o que cada mão faz:

| Gesto | Uso |
|---|---|
| `LIVRE` | Andando ou parado: palma para a coxa, polegar na frente |
| `SEGURAR`, `PEGAR` | Copo ou cabo; coisa pequena, pela ponta dos dedos |
| `SACOLA` | Alça, com o braço para baixo |
| `OFERECER` | Palma aberta para cima, só com o antebraço perto da horizontal |
| `APOIAR` | Mão pousada em balcão ou no corpo |
| `ESPALMAR` | Palma aberta para a frente, em espanto ou pedido de calma |
| `NO_CELULAR`, `TCHAU`, `APONTAR`, `JOINHA` | O que o nome diz |

- Palma para fora e polegar para fora ao caminhar não existem em gente de verdade.
- `gestoSeguro` impede compilar dedo do meio sozinho, chifre e o gesto de OK, que é ofensivo no Brasil. Gesto novo entra na tabela `DEDOS` de `gestos.h` e passa pela mesma trava. Não contorne a trava.
- Objeto na mão: use `levaD` ou `levaE`, que recebem o ponto da pega e o ângulo do antebraço. O gesto tem de combinar com o objeto.

## Roupas e acessórios

Veja `assets/referencia/guarda_roupa.jpg`. `Figurino`, em `roupas.h`, escolhe peça, cor, estampa, calça, calçado e acessórios (relógio, pulseira, corrente, crachá, gravata, óculos, boné, mochila, fone, suspensório, colete, avental, lenço). `guarda_roupa.h` tem 12 trajes atuais prontos. Varie: figurante repetido se nota na hora.

Barra, gravata, cordão e aba balançam com o passo. Nenhum acessório cobre olho ou boca.

## Caminhada e ângulos

`figura` aceita qualquer ângulo: 0 de frente, 45 virado para a esquerda da tela, 90 de lado, 180 de costas, 315 virado para a direita. `fase` 1 é um ciclo de dois passos, e `anda` vai de 0 (parado) a 1. O pé não pode escorregar: o avanço em x acompanha a fase.

## Escala e sol

Para rua e lugar aberto, use `nucleo/mundo.h`, que trabalha em metros:

- Pessoa de 1,75 m; casa de 3,7 a 12,6 m; árvore de 6 a 7 m; poste de 8 m; carro de 1,45 m de altura. Ninguém é maior que casa ou árvore no mesmo plano.
- Um sol só (`Mundo::sol`) para pessoa, árvore, poste, casa e carro. Todas as sombras do chão têm o mesmo ângulo.

## Conferir

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File C:\videos\biblioteca\compilar.ps1 -Maos
```

Troque `-Maos` por `-Elenco` (proporção de todos), `-Angulos`, `-Roupas`, `-Escala` ou `-Epocas`. Cada um refaz a sua ficha em `fichas\`. Olhe a ficha: a conferência automática pega medida errada, mas não pega desenho feio.
