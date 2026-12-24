# Produção: da voz ao vídeo final

Nos comandos, troque `<skill>` pela pasta desta skill. Tarefas que passam de dois minutos (render final) vão para segundo plano.

## 1. Segundo de cada palavra

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File <skill>\scripts\tempos_da_voz.ps1 -Narracao C:\videos\historias\02-tema-narracao.txt -Audio C:\caminho\gravacao.mp3
```

Copia o áudio para `02-tema-voz.mp3` e grava `02-tema-tempos.json` e `.md`. Tudo roda no computador: uma voz do Windows em português fala o texto, e o programa compara as duas falas para achar cada palavra. Em "O Ratão", metade das palavras caiu no mesmo centésimo da marcação aprovada, 9 em cada 10 ficaram a até 0,01 s, e o maior erro foi 0,21 s.

- Se houver um modelo Whisper no computador, ele mostra também a transcrição. Compare com a narração. Se a pessoa mudou uma palavra ao gravar, corrija o `-narracao.txt` para o que foi **dito** e rode de novo.
- `CONFERIR:` lista palavras curtas demais. Confira essas e as que comandam corte ou piada, e ajuste o `.json` se precisar.

## 2. Esqueleto da história

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File <skill>\scripts\nova_historia.ps1 -Nome 02-tema -Ano 1959 -Trocas "4=1959,5=-,6=-"
```

- Cria `cenas\tema_tempos.h` (legendas), `cenas\tema.cpp` (uma cena provisória por oração) e `cenas\tema_som.cpp`. Hífen no nome vira `_`.
- `-Trocas` troca a palavra falada pelo texto da legenda: `4=1959` põe o ano no lugar da palavra 4, e `5=-` junta a palavra 5 com a anterior.
- `-Grupos "2,1,3"` define quantas palavras entram em cada legenda, se a divisão automática não agradar.
- Rodar de novo refaz só as legendas; as cenas que já existem ficam como estão.
- As cenas provisórias existem para testar tempo e corte. Ajuste a palavra inicial de cada uma à tabela aprovada em `-cenas.md` e desenhe todas. Nenhuma placa "CENA N" pode sobrar no vídeo.
- Ponha na lista de `medir` as coisas de época usadas (`LAMPIAO_GAS`, `AUTOMOVEL`...), para o ano ser conferido.

## 3. Olhar enquanto desenha

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File <skill>\scripts\olhar.ps1 -Historia tema -Tempos "0.4,2.6,8.3,21.8"
```

Para ampliar em tamanho final, some `-Cheio -Recorte "1080:900:0:480"` (largura, altura, x, y). A imagem sai em `C:\videos\biblioteca\saida\olhar.png`. Ele mostra também o que `medir` reprovou: câmera parada, imagem fora da cena ou coisa fora da época.

Olhe o começo, o meio e o fim de cada cena, e o quadro exato em que um objeto troca de mão. É ali que aparecem os defeitos.

## 4. Rascunho

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File C:\videos\biblioteca\renderizar.ps1 -Historia tema
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File C:\videos\biblioteca\mixar.ps1 -Rascunho -Historia tema -Nome 02-tema
```

540×960, um arquivo por cena em `saida\cenas-rascunho\`, e o vídeo com som em `C:\videos\historias\02-tema-rascunho.mp4`. Leva cerca de 2 minutos em 16 núcleos.

## 5. Crítica, no máximo duas rodadas

1. Primeiro, olhe você mesmo com zoom e corrija o que está mais feio.
2. Depois, se a pessoa pediu agentes ou concordou com eles, chame um para criticar como **um diretor de animação bem chato**. Sem agentes, faça você esse papel, com a folha de quadros aberta. Entregue ao crítico os quadros, a tabela de cenas e [correcoes.md](correcoes.md), e peça defeitos com cena, segundo e gravidade.
3. Corrija do mais grave para o mais leve e desenhe de novo só as cenas tocadas.
4. Pare na segunda rodada. Conte à pessoa o que mudou e o que ficou.

O crítico deve procurar: mão ou braço impossível, objeto flutuando ou atrás da manga, rosto coberto, ação narrada que não aparece, item fora da época, sombra torta, texto na faixa da legenda, câmera que não chega na palavra, cena parecida demais com a anterior e piada que não dá para entender sem som.

## 6. Final

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File C:\videos\biblioteca\renderizar.ps1 -Final -Historia tema
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File C:\videos\biblioteca\mixar.ps1 -Historia tema -Nome 02-tema
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File <skill>\scripts\conferir_final.ps1 -Nome 02-tema -Historia tema
```

1080×1920, 24 quadros por segundo, compilado com `-O3` e com todos os núcleos; leva cerca de 7 minutos em 16 núcleos. Para refazer só algumas cenas, use `-Cenas 3,12` e mixe de novo.

`conferir_final.ps1` confere tamanho, quadros, cortes e volume, e monta `saida\folha_final.png`. Mudança brusca fora de um corte pode ser piscada: olhe aquele instante. Abra a folha antes de entregar.

## 7. Entregar

Mostre o vídeo e diga: duração, número de cenas, volume medido, o que foi inventado, o que não foi conferido. Quando a pessoa aprovar, atualize o status em `NN-tema-cenas.md` e em `historias-absurdas.md`.
