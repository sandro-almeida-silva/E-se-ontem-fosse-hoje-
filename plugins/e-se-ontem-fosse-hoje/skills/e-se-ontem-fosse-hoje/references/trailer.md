# Cara de trailer de filme

Pedido do dono do canal depois da Guerra da Lagosta: **o próximo varia mais, tem detalhe real em cada cena e parece um trailer de filme.** Leia antes da tabela de cenas e outra vez antes do rascunho. Trailer aqui é imagem, contraste e ritmo. O tom continua sendo comédia, e o som continua natural: nada de pancada grave, "braaam" ou voz de locutor.

## O que a medição mostrou

| | Formigas (modelo, 17 cenas) | Lagosta (79 cenas) | Meta do próximo |
|---|---|---|---|
| Cortes com enquadramento parecido | 0% | 15% | até 8% |
| Movimento mais usado | 35% | 58%, "chega perto" | até 40% |
| Três cenas seguidas com o mesmo movimento | nenhuma | 16 vezes | nenhuma |
| Câmera olhando de frente para o cenário | 53% | 82% | até 50% |
| Cenas sem preto no quadro | 12% | 59% | até 15% |
| Fusões | nenhuma | 18% | até 10% |
| Rajada de cenas curtas | tem | não tem | pelo menos uma |

A Lagosta foi aprovada, mas ficou mais clara, mais frontal e mais igual que o modelo. No vídeo longo, cada cena é boa sozinha e a repetição só aparece no conjunto. Por isso ela é medida, e não julgada no olho:

```bash
python3 <skill>/scripts/variedade.py PASTA rascunho.mp4      # FORMATO=16x9 na frente para a longa
```

Rode sem o vídeo assim que as câmeras existirem, e com o vídeo depois do rascunho. Mude as cenas apontadas até sair APROVADO, ou diga à pessoa qual limite ficou de fora e por quê. Não afrouxe o limite para passar.

## 1. Ritmo em ondas

Cena toda com 2,8 s embala e cansa. Escreva a duração na tabela pensando em ondas:

- **Respiro:** um plano de 5 a 7 s por capítulo, aberto, com o lugar vivo e pouca fala.
- **Subida:** cenas de 2 a 3 s.
- **Rajada:** de 3 a 6 detalhes de 0,6 a 1,5 s, cada um uma ação que já começou: a mão puxa o cabo, a bota bate no ferro, a chave gira, o olho abre. Uma antes da virada; na longa, uma por capítulo que tenha urgência.
- **Parada:** depois da rajada, um plano quieto. O silêncio é que dá peso.

A narração tem que permitir isso: deixe no roteiro frases de uma palavra e pausas, porque a imagem segue a voz.

## 2. Escada de tamanhos

Marque o tamanho de cada cena na tabela: **gigante** (lugar, horizonte), **aberto** (corpo inteiro e lugar), **médio**, **rosto**, **detalhe** (mão, objeto, textura). Duas cenas vizinhas nunca têm o mesmo tamanho **e** o mesmo lado.

- A cada 5 cenas, pelo menos um gigante e um detalhe.
- O detalhe mostra matéria: ferrugem, pano, suor, sal na madeira, tinta na pena.
- A pessoa pequena no lugar enorme aparece pelo menos uma vez por capítulo. É a imagem que mais lembra cinema.

## 3. Câmera fora da frente

"Chegar perto" é o vício. Para cada cena, escolha o lugar da câmera **antes** do movimento e escreva por que ela está ali.

| Em vez de chegar perto de frente | Use |
|---|---|
| Conversa | Por cima do ombro, de perfil, ou de um canto com objeto na frente da lente |
| Lugar novo | De cima, descendo; ou por trás de alguém que entra |
| Poder, navio, prédio | Do chão ou da linha d'água, com o casco subindo no quadro |
| Trabalho | Lateral, andando junto com quem trabalha |
| Descoberta | Começa atrás de algo e sai de lado até revelar |
| Reação | Parada e perto, com o mundo se mexendo atrás |

Um quarto das cenas vê o mundo de cima ou de baixo. O cenário se monta em volta da câmera: faça três paredes e teto, e não um fundo de palco, senão todo ângulo volta para a frente.

## 4. Luz com preto

O defeito mais visível da Lagosta foi a imagem creme, clara por igual.

- Todo quadro tem um **preto de verdade** e um **claro de verdade**. Comece escuro e acenda só o que importa.
- Luz de trás ou de lado, com recorte claro na beira do personagem. Rosto metade na sombra vale mais que rosto todo aceso, desde que o olho apareça.
- Cada capítulo tem a sua hora e o seu tempo: madrugada, chuva, neblina, sol a pino, fim de tarde, tempestade longe. Não use a mesma luz em dois capítulos.
- Ajuste `mu.expo`, `mu.ambK` e `mu.enche` para baixo antes de mexer em cor. `mu.ar` alto lava o preto.
- Dia claro no mar também tem preto: casco na sombra, silhueta na frente, porta aberta.

## 5. Ficha de detalhes reais

Cada cena leva cinco detalhes, escritos na tabela antes de programar. Sem ficha, a cena não começa.

1. **Objeto de época** com nome, material e medida ("lampião de latão a querosene, 32 cm"), visto em foto ou acervo, com a fonte.
2. **Marca de uso** no que está perto da lente: ferrugem que escorre, rebite, verniz gasto na borda, remendo, sal, graxa, dedo no vidro.
3. **Tempo e ar**: vento que move algo, respingo, vapor, poeira, chuva, calor.
4. **Vida ao fundo**: alguém fazendo um trabalho com começo e fim, e não figurante virado para a câmera.
5. **Consequência física** da ação: a corda estica, a mesa treme, a água espirra, o papel voa, a sombra passa.

Faltou na Lagosta, e se corrige no próximo: casco e parede de navio lisos demais, a mesma parede clara atrás das pessoas no convés, multidão de frente para a câmera e dois cômodos reaproveitados em quase um terço do vídeo. Lugar que volta tem que voltar diferente: outra parede, outra hora, outra bagunça.

## 6. Montagem que puxa

- **Primeiro quadro já em ação**, no pior momento, e não no plano de localização.
- **Ligação entre cenas:** o movimento, a forma ou o som de uma continua na outra (a boia redonda vira o carimbo redondo, a onda bate e vira porta batendo).
- **Som que chega antes:** o som da próxima cena entra até 0,4 s antes do corte.
- **Silêncio** de 0,5 a 1 s antes da maior virada. Depois, o som real mais forte da história.
- **Revelação em dois tempos:** primeiro a reação de quem viu, depois o que foi visto.
- Corte seco é o padrão. Passagem é tempero, e a fusão só marca tempo que passou.

## 7. Um vídeo diferente do outro

Anote cada vídeo pronto em `historias/VARIEDADE.md`, no repositório do canal, e leia a lista antes de escrever o próximo. Em relação aos **dois** últimos, mudam: tipo de abertura, lugar principal, hora e cor dominante, tipo de conflito, gênero da música, tipo de piada do fecho e bicho ou objeto que estrela. Continuam iguais: personagens de palito com traço fino, voz, legenda e a frase "E se ontem fosse hoje".

## Prova antes do rascunho

Monte uma folha com o quadro do meio de cada cena e olhe de longe, sem ler:

- Dá para trocar duas cenas de lugar sem ninguém notar? Então são iguais: mude uma.
- As folhas de dois capítulos têm cores diferentes?
- Escolha seis quadros. Eles serviriam no cartaz de um filme? Se não achar seis, falta gigante, contraluz ou detalhe.
