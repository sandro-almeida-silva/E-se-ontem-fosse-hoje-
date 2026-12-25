# O que já foi reprovado

Leia antes de desenhar e outra vez antes de entregar. Cada linha é um erro que aconteceu.

| O que a pessoa disse ou se viu | Como fica |
|---|---|
| "Muito cara de desenho animado", cenário chapado | Luz física, textura fotografada, objeto escaneado, três planos de profundidade |
| "A câmera sempre na mesma posição, de frente" | Distância, altura ou lado mudam a cada cena; [camera.md](camera.md) |
| "Não tem transição de cenas" | Passagem escolhida para cada corte, sem repetir a anterior |
| "Personagens robóticos, traços de bonecos nas juntas" | Palito em curva contínua, sem bola nem emenda |
| "O polegar do lado errado" | Polegar calculado por dedos × palma; olhe a mão com zoom |
| "Se movimentam quase que iguais" | Gesto, ritmo e expressão próprios para cada um |
| "Contorno de lábios muito grossos" | Boca é uma linha fina |
| "Braços e pernas não são de palito", "gordinhos com as roupas" | Palito de 3 cm à vista; a roupa não aumenta o volume |
| "Formigas muito grandes em relação aos humanos" | Tamanho quase real; a câmera é que chega perto |
| "Atente-se aos mínimos detalhes" | Pesquisa de época antes de montar, e vida nos cantos |
| "Só muda os pontos que falei" | Corrija o que foi pedido e preserve o resto |
| "Tudo em 3D realista e cinematográfico, padrão de qualidade de filmagens" | Luz lateral com volume, ar, matéria gasta, lente e obturador de cinema, passagens dentro do mundo; [cinema.md](cinema.md) |
| "Variar mais, melhorar os detalhes reais de cada cena, igual a um trailer de filme" | Ondas de ritmo, preto no quadro, tamanhos alternados, cinco detalhes por cena; [trailer.md](trailer.md) e `variedade.py` |
| Efeito sonoro genérico | Som do objeto que está na tela |
| Narração com marcas de pausa | Só o texto falado |

## O que a revisão pegou

- Planta na frente de placa. O modelo do arbusto estava deslocado da origem; `centra()` resolve.
- Borracha cor-de-rosa flutuando: era um kit de papelaria com peças soltas. Olhe cada objeto novo em `vitrine`.
- Anunciar uma correção sem abrir o quadro. O arbusto errado foi retirado e a placa continuou coberta. Veja a imagem antes de dizer que está pronto.
- Objeto atrás da manga, mão que não fecha no cabo, papel que atravessa o braço.
- Coisa de época errada no fundo, que ninguém olha até alguém comentar.
- Chapéu, cabelo ou mão tapando olho e boca.

- Na longa, a repetição não aparece cena a cena, só no conjunto: meça com `variedade.py` e olhe a folha inteira de longe.
- Cabeça ou chapéu cortado na borda e texto de celular fora da tela: confira o quadro do começo, do meio e do fim, porque a câmera anda.
- Pessoa afundada ou solta em coisa que balança (jangada, barco): prenda a posição à matriz do objeto com `pt(matriz, ponto)`.
- Som de virada rápida fora do lugar: ele acontece no **fim** da cena, em cima do corte. Tire a lista de passagens de `historia.cpp`, e não da memória.
- Objeto que a narração cita e a câmera não mostra (a munição): a palavra forte precisa da coisa visível, e não só da caixa.
- Fato conferido só por resumo de busca: abra as fontes **antes** da narração. Depois da voz gravada, corrigir custa crédito.
- Névoa demais deixa o interior leitoso; onda demais na parede vira caverna. Efeito de cinema aparece quando falta, e não quando sobra.

## Rodada de crítica

No máximo duas. Primeiro, olhe você com zoom e corrija o que está mais feio. Depois, se a pessoa pediu agentes, passe a folha de quadros, a tabela de cenas e esta página para um crítico no papel de **diretor de animação bem chato**, que devolve defeitos com cena, segundo e gravidade. Sem agentes, faça você esse papel.

Pergunte em cada cena: dá para entender sem som? O verbo narrado está acontecendo? Alguma coisa flutua, atravessa ou some? O objeto existia naquele ano? A câmera é diferente da anterior? Tem preto e claro de verdade? Onde estão os cinco detalhes reais? O rosto e a placa estão livres? As mãos estão certas?

Correção nova da pessoa vira linha nesta tabela.
