# Ep. 11 · Carne na lata (Avisos do Passado, estrutura B: mito ou verdade)

## 1. Ângulo, variação e checagem

**Ângulo editorial:** o freezer do neto segura o frio por 48 horas, e a lata da avó não depende de luz nenhuma: o apagão é o teste que o freezer não aguenta.

| Item | Ep. 11 | Comparado ao ep. 10 |
|---|---|---|
| Estrutura | B · Mito ou verdade | Ep. 10 foi E (um dia de trabalho) |
| Gancho | Crença dita como fato, com número (2 dias) | Ep. 10 abriu com profissional começando o turno |
| Herói e rival | Dona Nena (avó, 74 anos) e o neto Tito, dono de um freezer | Ep. 10: leiteira, sem rival |
| Ameaça | Apagão de 5 dias | Ep. 10: garrafa trincada |
| Cenários | Cozinha de fogão a lenha, cozinha moderna, rua à noite | Nenhum repetido |
| Abertura da revelação | "O segredo:" | Ep. 10: "Era simples:" |
| Padrão de título | "Por que..." | Ep. 10: número |

**Verdade x invenção:** Dona Nena, Tito e o bairro são inventados, e a carne intacta após 5 dias é a ficção que ilustra a ideia. É real que a carne de lata é frita e guardada coberta de banha, que se esfria antes de tampar e se mantém sempre coberta e sem umidade; que um freezer cheio e fechado segura a temperatura segura por cerca de 48 horas (24 horas se estiver pela metade); e que carne acima de 4 °C por mais de 2 horas deve ser descartada. Apagões de vários dias com perda de comida em freezers já aconteceram na Grande São Paulo.

**Fontes:** receitas e reportagens sobre carne de lata (TudoGostoso, Receiteria, Uai), orientação de conservação de alimentos sem energia (referência USDA, citada em matérias de apagão) e reportagens da SBT News e da Agência Brasil sobre moradores sem luz por mais de 5 dias em São Paulo.

## 2. Roteiro (213 palavras, 61,8 s na voz do Sandro a 1,2x; vídeo de 63,1 s)

1. Todo mundo jura que carne guardada sem geladeira estraga em apenas 2 dias.
2. Dona Nena, de 74 anos, frita 5 quilos de carne de porco numa panela de ferro.
3. Ela tira a carne dourada com a escumadeira e arruma tudo dentro de uma lata grande.
4. Depois despeja a banha quente por cima, cobre o último pedaço e deixa esfriar.
5. O neto Tito ri da lata e jura que o freezer dele é bem mais moderno.
6. Ele empilha 40 quilos de carne no freezer e tira uma foto, cheio de orgulho.
7. Numa noite de tempestade, um raio apaga o bairro inteiro e o freezer desliga.
8. Tito não abre a porta do freezer, que cheio segura o frio por apenas 48 horas.
9. A luz só volta no 5º dia, e a carne do freezer já virou uma poça.
10. Dona Nena abre a lata, e a carne está inteira, dourada e coberta de banha branca.
11. O segredo: a banha esfria como tampa e isola a carne do ar, sem energia.
12. Tito pede um prato à avó, e os 40 quilos do freezer vão para o lixo.
13. Regra de segurança: carne acima de 4 graus por mais de 2 horas vai fora.
14. Se ontem fosse hoje, todo freezer teria uma lata de carne na banha ao lado.

## 3. Fichas dos personagens

| Personagem | Medidas da planta | Aparência fixa |
|---|---|---|
| Dona Nena | idosa, 1,55 m, raio 0,27 | Xale amarelo-mostarda (cor-assinatura), vestido terracota, cabelo branco preso. Objeto-assinatura: escumadeira e a lata de carne |
| Tito | adulto, 1,78 m, raio 0,27 | Moletom verde-azulado com botões vermelhos, boné vermelho (cor-assinatura), sempre com o celular ou a lanterna |

## 4. Planta e validação

`planta.json` com 8 cenários e 25 cenas, gerada por `gerar-planta.py` (com ajuste automático de lente para gente e foco inteiros no 9:16). Validador: **APROVADO**, 0 erros e 0 avisos (`relatorio-validador.txt`). Objetos novos na biblioteca: panela, lata, fogão a lenha, freezer (fechado, aberto, com poça) e poste.

## 5. Plano cena a cena

| # | Frase | Escala | Ação | Câmera | Luz | s (casado à voz) | Texto na tela | Transição |
|---|---|---|---|---|---|---|---|---|
| 1 | 1 | aberto | nena: mexe a carne na panela | push-in lento, fov 56→56 | amanhecer | 5,97 | 2 DIAS? | corte |
| 2 | 2 | medio | nena: mexe a carne na panela | push-in lento, fov 48→48 | amanhecer | 3,30 | — | corte |
| 3 | 2 | detalhe | nena: mexe a carne na panela | push-in lento, fov 40→40 | amanhecer | 2,87 | — | corte |
| 4 | 3 | medio | nena: tira a carne com a escumadeira | push-in lento, fov 57.0→57.0 | amanhecer | 2,90 | — | corte |
| 5 | 3 | detalhe | nena: arruma a carne na lata | push-in lento, fov 38→38 | amanhecer | 2,30 | — | match |
| 6 | 4 | medio | nena: despeja a banha quente na lata | push-in lento, fov 59.0→59.0 | amanhecer | 2,10 | — | corte |
| 7 | 4 | detalhe | nena: despeja a banha quente na lata | push-in lento, fov 38→38 | amanhecer | 1,70 | — | corte |
| 8 | 5 | medio | tito: ri da lata; nena: cruza os braços | push-in lento, fov 67.6→67.6 | sol_duro | 2,10 | — | corte |
| 9 | 5 | close | tito: ri da lata | push-in lento, fov 26→26 | sol_duro | 1,43 | — | corte |
| 10 | 6 | medio | tito: empilha a carne no freezer | push-in lento, fov 50→50 | fria | 2,10 | — | corte |
| 11 | 6 | detalhe | tito: tira uma foto do freezer cheio | push-in lento, fov 74→74 | fria | 1,73 | — | corte |
| 12 | 7 | aberto | — | push-in lento, fov 67.9→67.9 | madrugada | 3,93 | SEM LUZ | glitch |
| 13 | 8 | medio | tito: vigia o freezer com a lanterna | push-in lento, fov 50→50 | madrugada | 2,40 | 48 H | corte |
| 14 | 8 | detalhe | tito: vigia a porta | push-in lento, fov 70.9→70.9 | madrugada | 1,93 | — | corte |
| 15 | 9 | medio | tito: abre o freezer | push-in lento, fov 50→50 | nublado | 2,10 | 5º DIA | corte |
| 16 | 9 | detalhe | tito: abre o freezer | push-in lento, fov 69.1→69.1 | nublado | 1,70 | — | wipe |
| 17 | 10 | medio | nena: abre a lata | push-in lento, fov 59.0→59.0 | madrugada | 2,23 | — | corte |
| 18 | 10 | detalhe | nena: tira um pedaço de carne da lata | push-in lento, fov 38→38 | madrugada | 1,77 | — | corte |
| 19 | 11 | medio | nena: mostra a lata | push-in lento, fov 62.3→62.3 | madrugada | 2,10 | — | corte |
| 20 | 11 | detalhe | nena: mostra a lata | push-in lento, fov 36→36 | madrugada | 2,00 | BANHA = TAMPA / SEM AR | corte |
| 21 | 12 | medio | tito: pede um prato; nena: serve o prato | push-in lento, fov 67.6→67.6 | dourado | 1,47 | — | corte |
| 22 | 12 | medio | tito: joga a carne no lixo | push-in lento, fov 50→50 | nublado | 1,43 | — | match |
| 23 | 12 | detalhe | tito: joga a carne no lixo | push-in lento, fov 42.6→42.6 | nublado | 1,10 | — | corte |
| 24 | 13 | medio | nena: serve a carne | push-in lento, fov 52→52 | dourado | 4,67 | 4 °C · 2 H | corte |
| 25 | 14 | aberto | tito: olha a lata de banha | push-in lento, fov 64.3→64.3 | dourado | 5,73 | — | corte |

**Mapa de câmera:** aberto, médio, detalhe, médio, detalhe, médio, detalhe, médio, close, médio, detalhe, aberto, médio, detalhe, médio, detalhe, médio, detalhe, médio, detalhe, médio, médio, detalhe, médio, aberto.

## 6. Pacote de postagem

**Títulos**
1. Por que a carne da vovó sobreviveu ao apagão? (por que) · **recomendado para o YouTube**
2. O neto riu da lata. Cinco dias sem luz depois... (zombaria) · **recomendado para TikTok e Reels**
3. 40 quilos de carne no lixo (número)

**Descrição**

Todo mundo diz que carne sem geladeira estraga em dois dias. Dona Nena frita 5 quilos de porco, arruma tudo numa lata e cobre com banha quente, enquanto o neto Tito ri e enche o freezer moderno.

Quando um raio apaga o bairro por 5 dias, o freezer cheio segura o frio só por cerca de 48 horas. A lata da vovó continua intacta, porque a banha esfria como uma tampa e isola a carne do ar. A história é ficção; as regras de conservação são reais: carne acima de 4 °C por mais de 2 horas deve ser descartada.

Se ontem fosse hoje, todo freezer teria uma lata de carne na banha ao lado.

Fontes: orientação de conservação de alimentos sem energia (USDA) e receitas tradicionais de carne de lata (TudoGostoso, Receiteria).

**Hashtags:** #ESeOntemFosseHoje #Shorts #CarneDeLata #Apagao #ComidaDaRoca #Vovo #Curiosidades #Nostalgia #DicasDeCozinha #Animacao

**Prompt de thumbnail:** 9:16 vertical, 3D cartoon style with thick ink outlines in a painted 3D world, warm golden kitchen light on the left with a smiling grandmother in a mustard shawl holding up a big tin full of golden pork covered in white lard, cold blue blackout light on the right with a worried young man in a green hoodie opening a chest freezer full of melted red puddle, short bold yellow text with black outline reading "5 DIAS SEM LUZ", no logos, no real brands.

## 7. Antes de gravar

Personagens no formato dos eps. 1 a 8 (pedido do Sandro em 19/12): corpo de feijão, cabeça grande, pernas e braços de traço fino, olhos de ponto e contorno de tinta.

## 8. Áudio (gravado em 20/12 com o ok do Sandro)

- **Narração:** voz clonada do Sandro "sandro-almeida-silva" (ElevenLabs 88NMHRjBN5BsSXzi9yZZ; nenhuma voz se chama "voz-sandro", esta é a clonagem mais recente), eleven_multilingual_v2, velocidade 1,2. 61,8 s, 532 créditos. Arquivo `narracao.mp3`.
- **Trilha:** eleven_music_v2_5, instrumental de roça com violão e tensão no apagão, 85 s (cortada em 63 s com fade), 900 créditos. Arquivo `trilha.mp3`, -7 dB com ducking sob a voz.
- **Tempos das palavras:** transcrição Scribe (0 crédito) em `episodio.json` → `tempos`; as cenas são reencaixadas por `gerar-planta.py` para cada frase começar no corte (0,1 s antes da 1ª palavra).
- **Efeitos:** 20 entradas em `sfx.json` (fritura, banha, tempestade, raio, freezer desligando, carimbos dos números, plim da revelação), reaproveitados da biblioteca do projeto, 0 crédito novo.
- **Mixagem:** `python3 ferramentas/mixar-sfx.py out/ep-11-mudo.mp4 episodios/ep-11/narracao.mp3 episodios/ep-11/trilha.mp3 episodios/ep-11/sfx.json out/ep-11-final.mp4` (loudnorm em duas passadas, -14 LUFS, pico até -1,5 dBTP).
- Gasto total: cerca de 1.430 créditos (voz 532 + trilha 900); uma transcrição de teste da trilha gastou mais 708.
