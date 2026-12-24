---
name: animacao-e-se-ontem-fosse-hoje
description: Produz os vídeos curtos do canal "E se ontem fosse hoje?" em animação 2D desenhada por código C++ (biblioteca em C:\videos\biblioteca), da pesquisa da história real absurda do Brasil até o MP4 final 1080x1920 com voz, música e efeitos. Use sempre que a pessoa pedir a próxima história, "escrever essa", roteiro de até 90 palavras, dividir em cenas, texto para gravar a voz, montar cenas no tempo do áudio, rascunho, render final, ou quiser criar ou corrigir personagem, expressão, mão, roupa, objeto, cenário, câmera ou som no visual aprovado (Dona Nena, Vendedor, Ratão), mesmo que não diga "skill" nem "C++". Não use para o formato 3D em three.js e Remotion com 190 a 215 palavras (skill roteiro-e-se-ontem-fosse-hoje) nem para palitinhos de cabeça branca em mundo 3D (skill historias-em-codigo).
---

# Animação 2D do canal "E se ontem fosse hoje?"

Vídeos verticais de cerca de 40 segundos que contam uma história real e absurda do Brasil e terminam trazendo o caso para hoje. Tudo é desenhado, animado e sonorizado por código, no computador da pessoa. O padrão de qualidade é "O Ratão", aprovado em 23/12/2026: veja `assets/referencia/ratao_quadros.jpg` antes de desenhar qualquer coisa.

Responda em português do Brasil. Esta skill reúne o que já foi aprovado e corrigido; o pedido atual da pessoa vale mais do que qualquer regra daqui.

## Antes de começar

Rode, com o caminho completo desta skill no lugar de `<skill>`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File <skill>\scripts\preparar.ps1
```

Ele confere g++, FFmpeg e Node, usa `C:\videos\biblioteca` se existir, e só restaura a cópia de `assets/biblioteca` se ela faltar. A biblioteca do computador é sempre a mais nova: não a substitua pela cópia. No fim, ele compila a cena aprovada e confirma "IDENTICO ao visual aprovado."

Se faltar algum programa, explique para que serve e peça permissão antes de instalar. Se a biblioteca estiver em outra pasta, passe `-Raiz <pasta>` a todos os scripts da skill.

## O caminho de um episódio

Cada etapa termina com algo que a pessoa vê e aprova. Ela separou o trabalho assim para corrigir cedo, quando ainda é barato. Se ela pedir várias etapas de uma vez, siga até a última pedida, sem parar para confirmar as do meio.

| # | Etapa | O que entregar | Leia antes |
|---|---|---|---|
| 1 | História | Uma por vez, com a fonte; ela escolhe | [roteiro.md](references/roteiro.md) |
| 2 | Roteiro | `NN-tema-roteiro.txt`, até 90 palavras | [roteiro.md](references/roteiro.md) |
| 3 | Cenas | `NN-tema-cenas.md`: 2 a 3 s cada, com o que aparece, expressão e câmera | [roteiro.md](references/roteiro.md), [camera.md](references/camera.md) |
| 4 | Narração | `NN-tema-narracao.txt`: só o texto falado | [roteiro.md](references/roteiro.md) |
| 5 | Tempos | `NN-tema-tempos.json` e `.md`, a partir do áudio gravado | [producao.md](references/producao.md) |
| 6 | Rascunho | 540×960, cenas no tempo da voz | [biblioteca.md](references/biblioteca.md), [estilo.md](references/estilo.md), [corpo.md](references/corpo.md) |
| 7 | Crítica | Até duas rodadas, com o que mudou em cada uma | [producao.md](references/producao.md) |
| 8 | Final | 1080×1920, 24 quadros por segundo, um arquivo por cena, com som | [producao.md](references/producao.md), [som.md](references/som.md) |

Os arquivos ficam em `C:\videos\historias`. As histórias já pesquisadas estão em `C:\videos\historias\historias-absurdas.md`: comece por elas e não ofereça uma que já virou vídeo.

Antes da etapa 6 e de qualquer mudança em personagem, leia também [correcoes.md](references/correcoes.md). São os erros que a pessoa já apontou, com o motivo; repetir um deles custa a confiança dela.

## Regras que valem em tudo

- **O fecho é sempre "E se ontem fosse hoje, ..."**, completado com o tema. É a assinatura do canal.
- **A voz manda no tempo.** Cortes, legendas, gestos e sons se prendem à palavra em que acontecem, e não a segundos escolhidos a olho. É isso que faz o vídeo parecer montado para aquela fala.
- **Tudo é do ano da história.** Gente, roupa, objeto e rua saem de `gente(ano, papel, semente)` e `existe(coisa, ano)`. Diga à pessoa o que foi inventado, como farda ou rosto sem retrato.
- **Desenho original.** Os canais de referência serviram para medir ritmo, cor e traço. Personagens, cenas e áudio deles nunca são copiados. Marcas reais também ficam de fora.
- **Defeito em um personagem se corrige na regra comum** (`proporcao.h`, `gestos.h`, `caminhada.h`, `epoca.h`), e depois se olham todos. Assim o próximo personagem já nasce certo.
- **Olhe antes de entregar.** Compilar não prova que ficou bom. Desenhe quadros com `scripts/olhar.ps1`, amplie rostos e mãos e corrija o mais feio primeiro.
- **A voz da pessoa não sai do computador.** Transcrição e mixagem são locais; não envie o áudio a nenhum serviço sem pedido dela.
- **Diga o que não conferiu.** O som é medido, não ouvido: conte isso e peça que a pessoa escute.

## Scripts da skill

| Script | Para quê |
|---|---|
| `scripts/preparar.ps1` | Conferir as ferramentas e a biblioteca |
| `scripts/tempos_da_voz.ps1` | Marcar o segundo de cada palavra da gravação |
| `scripts/nova_historia.ps1` | Criar as legendas, as cenas provisórias e o som, já no tempo da voz |
| `scripts/olhar.ps1` | Desenhar quadros lado a lado, inteiros ou ampliados |
| `scripts/conferir_final.ps1` | Conferir tamanho, quadros, cortes e volume do vídeo pronto |

`renderizar.ps1`, `mixar.ps1` e `compilar.ps1` ficam na própria biblioteca. Os comandos completos estão em [producao.md](references/producao.md).

## Outros pedidos

- **"Muda a expressão" ou "cria um personagem":** [expressoes.md](references/expressoes.md) e [corpo.md](references/corpo.md).
- **"Esse braço, essa mão ou essa roupa está estranha":** [corpo.md](references/corpo.md) e [correcoes.md](references/correcoes.md).
- **"Gente de 1930", "roupa da época":** [epoca.md](references/epoca.md).
- **"Analisa esse vídeo" ou "deixa no estilo":** [estilo.md](references/estilo.md).
- **Refazer só uma cena:** `renderizar.ps1 -Final -Historia tema -Cenas 3` e depois `mixar.ps1`.

Quando a pessoa aprovar algo novo ou pedir uma correção, registre a regra no `LEIA-ME.md` da biblioteca, para ela valer no próximo episódio.
