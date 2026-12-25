# Da narração ao vídeo final

`<skill>` é a pasta desta skill. Cada história tem uma pasta de trabalho, por exemplo `historias/03-tema/` no repositório do canal, com `historia.cpp`, `som.cpp`, `tempos.h` e `voz.mp3`.

## 1. Narração

`narracao.txt` tem **só o que será falado**: sem título, pausa, tom ou dica. Números por extenso ("mil setecentos e treze"), pontuação normal. A pessoa lê direto da tela.

A voz vem de um destes caminhos:
- **Gravação da pessoa.** É a preferida quando ela mandar o áudio.
- **ElevenLabs**, com a voz do canal, `sandro-almeida-silva` (procure pelo nome em "minhas vozes"). Gasta crédito: diga quantos caracteres são e gere depois do sim dela. Uma geração só.

Copie para `voz.mp3` na pasta da história. Esse arquivo não vai para o repositório: confira `.gitignore` ou `.git/info/exclude` antes do commit.

## 2. Segundo de cada palavra

Transcreva com tempos por palavra (ElevenLabs, Whisper) e gere:

```bash
python3 <skill>/scripts/tempos.py transcricao.json PASTA --troca "14=1713,15=-,16=-,17=-"
```

`--troca` põe o ano em algarismos no lugar das palavras faladas. Saem `tempos.h` (legendas), `tempos.md` (tabela com cortes propostos) e `cortes.json`. Compare a transcrição com o texto e corrija palavra errada. Sem transcrição, `tempos.py --silencio voz.mp3 narracao.txt PASTA` estima pelas pausas; serve para o rascunho.

## 3. Preparar e montar

```bash
<skill>/scripts/preparar.sh confere                                   # o que falta nesta máquina
<skill>/scripts/preparar.sh                                           # instala e baixa os materiais (3,5 GB, uma vez)
python3 <skill>/scripts/nova_historia.py PASTA "Título" --palavras 0,7,12,18
```

`--palavras` são as primeiras palavras de cada cena da tabela aprovada. O esqueleto sai com cenas provisórias: troque **todas**. Como escrever cena, lugar e elenco está em [motor.md](motor.md).

Na longa, ponha cada capítulo em um arquivo (`cap01.h`, `cap02.h`...) incluído por `historia.cpp`, e aprove um capítulo antes de animar o próximo.

## 4. Olhar, corrigir, rascunhar

```bash
<skill>/scripts/renderizar.sh PASTA prova 0.4 2.6 8.3     # quadros soltos
<skill>/scripts/renderizar.sh PASTA folha 12              # um quadro a cada 12, em folhas
<skill>/scripts/renderizar.sh PASTA colide                # câmera dentro de objeto
<skill>/scripts/renderizar.sh PASTA rascunho              # metade do tamanho
python3 <skill>/scripts/variedade.py PASTA [rascunho.mp4] # câmera, lugar, ritmo e luz se repetem?
```

Para a longa, ponha `FORMATO=16x9` na frente de cada comando. Faça o rascunho, a crítica e só então o final.

## 5. Final

```bash
<skill>/scripts/renderizar.sh PASTA final
<skill>/scripts/mixar.sh PASTA <pasta-de-trabalho>/cenas-9x16-final/mudo.mp4 PASTA/final.mp4
<skill>/scripts/conferir.sh PASTA/final.mp4
```

Compilado no modo otimizado, usa todos os núcleos, grava cada cena em um arquivo e continua de onde parou. Rode em segundo plano.

**Tempo.** Medido em 4 núcleos, no tribunal cheio: perto de 7 s por quadro em 1920×1080. Uma curta de 39 s leva de uma a duas horas. Cinco minutos de vídeo longo são 7.200 quadros, cerca de 13 horas em 4 núcleos ou 3 a 4 em 16. A Guerra da Lagosta (3min39s, 79 cenas, 5.249 quadros) levou de 8 a 9 horas em 4 núcleos. Diga isso à pessoa antes de começar uma longa e ofereça os caminhos: renderizar por capítulos, usar uma máquina maior ou produzir a longa no Fluintech.

**O que atrapalha um render longo:**
- **Não toque no código durante o render.** Mudou um `.h` ou `.cpp` da história ou do motor, tudo é refeito, inclusive por causa do `som.cpp`. Termine o som antes.
- **Limite do ambiente.** Na nuvem, uma tarefa em segundo plano pode ser encerrada depois de 2 horas. O mesmo comando continua das partes prontas. Avise a pessoa a cada etapa, com quanto falta.
- **Memória.** Cena com muitas cópias (uma pilha de 95 lagostas) usou 4 GB por parte. O script refaz de 2 em 2 o que cair. "Error submitting packet" é só consequência da queda.
- **Conferência no fim.** Compare as mudanças bruscas de `conferir.sh` com os inícios em `q.txt`. `cortes.json` guarda número de palavra, e não segundos.

## 6. Entregar

Mostre o vídeo com duração, volume medido, o que é inventado e o que não foi conferido. Se passar do limite de envio, faça uma cópia leve (`-crf 21 -maxrate 14M -bufsize 28M`: 1,3 GB viraram 315 MB no mesmo tamanho de tela). Junto, entregue o pacote de [postagem.md](postagem.md).

No repositório do canal, só com a **aprovação explícita** do vídeo final: um commit que marca a história como feita em `historias/ROADMAP.md` e inclui roteiro, narração, cenas, tempos, código, vídeo final e vídeos por cena. A gravação bruta fica de fora. O GitHub recusa arquivo acima de 100 MB: para a longa, guarde uma cópia em 1920×1080 abaixo disso e avise que o original ficou só com a pessoa. Anote o vídeo em `historias/VARIEDADE.md`.
