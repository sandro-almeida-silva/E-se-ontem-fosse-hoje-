---
name: e-se-ontem-fosse-hoje
description: Produz os vídeos do canal "E se ontem fosse hoje?" (histórias reais, antigas e absurdas do Brasil), curtos em 9:16 e longos em 16:9, no visual atual do canal - personagens de palito com traço fino em cenários 3D realistas de época, com câmera de cinema. Use sempre que a pessoa pedir história, roteiro, narração, divisão em cenas, animação, rascunho, render, trilha, efeitos, título, descrição, legenda de Instagram, thumbnail ou postagem para este canal, disser "próximo vídeo", "história nova", "história longa", "as formigas", "o canal", ou quiser configurar ou produzir o canal no Fluintech, mesmo sem citar o nome do canal ou desta skill. Substitui o visual e o formato das skills antigas `roteiro-e-se-ontem-fosse-hoje` e `animacao-e-se-ontem-fosse-hoje`.
---

# E se ontem fosse hoje?

Canal de histórias **reais, antigas e absurdas do Brasil**, contadas com humor e fechadas com uma piada sobre hoje. O modelo é o vídeo das formigas (São Luís, 1713): veja `assets/referencia/01-folha-do-video-modelo.jpg` antes de qualquer trabalho visual. Todo vídeo novo, curto ou longo, tem de parecer do mesmo canal que aquele.

Responda em português do Brasil, em linguagem simples: quem pede cria o canal, não programa.

## Os dois formatos

| | Curta | Longa |
|---|---|---|
| Tela | 9:16, 1080×1920, 24 quadros por segundo | 16:9, 1920×1080, 24 quadros por segundo |
| Duração | 35 a 45 s | 3 a 15 min (comece por 5 a 8) |
| Texto | até 90 palavras | cerca de 140 palavras por minuto |
| Estrutura | absurdo, lugar e ano, problema crescendo, virada, final surpresa, fecho | abertura de 30 s e capítulos de 60 a 90 s, cada um com a sua virada |
| Cenas | 2 a 3 s | 3 a 6 s |
| Igual nos dois | visual, câmera viva, checagem de fatos, som natural, voz do canal e o fecho **"E se ontem fosse hoje, ..."** | |

Sem formato no pedido, faça a curta.

## Etapas

Descubra em que etapa a pessoa está e siga dali. Se ela pedir várias de uma vez, vá até a última sem parar para confirmar. Se pedir uma só, entregue e pare.

| # | Etapa | Entrega | Leia |
|---|---|---|---|
| 1 | História | um caso real por vez, com fonte e o que é dúvida | [roteiro.md](references/roteiro.md) |
| 2 | Roteiro | texto, número de palavras, fato × dúvida × invenção | [roteiro.md](references/roteiro.md) |
| 3 | Cenas | tabela com ação, expressão, lugar, tamanho, luz, detalhes reais, câmera e passagem | [roteiro.md](references/roteiro.md), [camera.md](references/camera.md), [trailer.md](references/trailer.md) |
| 4 | Narração | texto limpo para gravar ou gerar; depois, o segundo de cada palavra | [producao.md](references/producao.md) |
| 5 | Animação | rascunho com metade do tamanho | [visual.md](references/visual.md), [cinema.md](references/cinema.md), [camera.md](references/camera.md), [motor.md](references/motor.md) |
| 6 | Crítica | `variedade.py` aprovado e defeitos corrigidos, no máximo duas rodadas | [correcoes.md](references/correcoes.md), [trailer.md](references/trailer.md) |
| 7 | Final | uma cena por arquivo, vídeo mudo, trilha, efeitos e mixagem | [som.md](references/som.md), [producao.md](references/producao.md) |
| 8 | Postagem | título, descrição, legenda do Instagram, hashtags e prompt da thumbnail | [postagem.md](references/postagem.md) |

Para produzir ou configurar pelo Fluintech, leia [fluintech.md](references/fluintech.md).

## O visual em oito regras

Cada uma nasceu de uma reprovação. Os detalhes estão em [visual.md](references/visual.md).

1. **Personagem de palito.** Cabeça grande de bola, corpo de cápsula magra, braços e pernas finos como palito, à vista. Roupa não engorda ninguém.
2. **Traço fino.** Boca é uma linha, sem lábio. Nariz e orelhas pequenos. Contorno fino, cor de vinho, só nos personagens.
3. **Cenário com qualidade de filmagem.** Ambiente, luz, objetos e passagens em 3D realista de cinema, sem contorno. Tirando o personagem, o quadro passa por uma foto. Leia [cinema.md](references/cinema.md).
4. **Época certa nos mínimos detalhes.** Telha, piso, janela, louça, luz, roupa e transporte daquele ano e daquela cidade. Pesquise antes de montar.
5. **Escala de verdade.** Tudo em metros. Formiga ao lado de gente é pequena; para ela aparecer, a câmera é que se aproxima.
6. **Câmera de cinema.** De longe, de perto, de cima, rente ao chão, entrando e saindo. Nunca parada de frente, nunca igual à cena anterior.
7. **Corpo vivo.** Cada pessoa com pose, gesto e expressão próprios. Mão com cinco dedos e polegar do lado certo. Sem junta de boneco.
8. **Cara de trailer.** Ritmo em ondas, preto de verdade no quadro, tamanhos que se alternam e cinco detalhes reais por cena. Nenhum vídeo repete o anterior. Leia [trailer.md](references/trailer.md).

## Regras que valem sempre

- **Fato é fato.** Confira na web, de preferência em fonte primária ou institucional. O que é tradição ganha "contam que" na narração. Diga à pessoa o que não achou.
- **Original.** As referências ensinam ritmo, luz e câmera. Não copie personagem, cena, música nem piada de outro canal.
- **Gasto e publicação dependem da pessoa.** Voz paga, geração paga, envio para o YouTube e qualquer publicação só com o sim dela.
- **A gravação bruta da voz não vai para o repositório.**
- **Olhe antes de entregar.** Abra os quadros, dê zoom em mãos, rostos e placas. Medir o som não é ouvir: diga que não foi escutado.
- **Conte o que mudou e o que ficou.** Sem prometer correção que você não viu na imagem.

## O que funciona em cada ambiente

| Ambiente | Vai até onde |
|---|---|
| Claude Code no Linux, na nuvem ou no WSL2 | Tudo, inclusive o render. Rode `scripts/preparar.sh confere` no começo |
| Claude Code no Windows sem WSL2 ou no Mac | Etapas 1 a 4 e 8, e o Fluintech |
| Claude.ai e aplicativo | Etapas 1 a 4 e 8, e o Fluintech se o conector estiver ligado |

Sem o motor, não improvise outro visual: entregue até a tabela de cenas e diga onde dá para renderizar.
