# Correções que a pessoa já pediu

Leia antes de desenhar gente ou de entregar um rascunho. Cada linha é um erro que já aconteceu, o motivo e onde a correção vive hoje.

## Desenho

| O que ela reprovou | Por que incomoda | Como fica |
|---|---|---|
| Blusa do vendedor até 66% do corpo | Desproporcional; as pernas somem | Faixas por roupa em `proporcao.h`, valendo para todos. Ela pediu a correção "de maneira genérica" |
| Braço parecendo passar por dentro do corpo | Quebra a ilusão de corpo sólido | O ombro decide a ordem do braço (`bracoAtras`) |
| Balanço dos braços de costas em três quartos | Movimento falso | Mesma regra do ombro, conferida em todos os ângulos com `-Angulos` |
| "Braços de aranha" | Nasciam no meio do peito e eram finos | Nascem na ponta do ombro e afinam até o punho |
| Contorno preto grosso | Pesado, menos real | `traco` .5 a .55, cor vinho |
| Pessoa maior que casas e árvores | Fora da realidade | Cenário em metros, `mundo.h` |
| Sombras em ângulos diferentes | Parece colagem | Um sol só para tudo |
| Roupas sempre iguais | Pobre | `Figurino`, 12 trajes e sorteio por época, com acessórios e tecido que balança |
| Palma para fora e polegar para fora ao andar | Ninguém anda assim | `LIVRE`: palma na coxa, polegar na frente |
| Risco de gesto obsceno | Prejudica o canal | Trava `gestoSeguro` |
| Riscos nos dedos, como luva sem dedos | Ela mostrou com setas vermelhas | Punho fechado sem risco nenhum |
| Mão de boneca de encaixe | A mão parecia uma peça solta | Mão inteira com o corpo, saindo de dentro da manga |

## Texto e som

| O que ela reprovou | Por que incomoda | Como fica |
|---|---|---|
| Narração com marcas de pausa e tom | Ela lê direto da tela | Só o texto falado, números por extenso |
| Fecho diferente | É a assinatura do canal | Sempre "E se ontem fosse hoje, ..." |
| Efeito sonoro genérico | Parece vídeo de modelo pronto | Som do que está na tela, feito por código |
| Música competindo com a voz | A história está na voz | 19 LU abaixo da voz, abaixando mais quando ela fala |

## O que a revisão achou antes dela

- Objeto segurado atrás da manga: desenhe com `levaD` ou `levaE`, ou depois da figura.
- Braço que entrega algo escondido por outra pessoa: redesenhe só o braço, com `soBracos`.
- Mesma moeda servindo para dois ratos: conte os objetos de uma cena para a outra.
- Legenda que passa do corte: ela começa no mesmo quadro do corte.
- Mão aberta com o antebraço erguido vira punho: `OFERECER` só perto da horizontal.

## Como receber uma correção nova

1. Ache a regra comum que causou o defeito. O exemplo apontado raramente é o único caso.
2. Corrija ali, refaça a ficha e olhe todos os personagens afetados.
3. Rode `compilar.ps1`: a cena aprovada precisa continuar idêntica, a não ser que a mudança seja nela.
4. Mostre o antes e o depois.
5. Registre a regra no `LEIA-ME.md` da biblioteca.
