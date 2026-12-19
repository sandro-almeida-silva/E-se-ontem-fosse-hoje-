# Pipeline de um episódio

Cada etapa tem um portão. Nenhuma etapa seguinte começa enquanto a anterior não sai com APROVADO.

| # | Etapa | Comando | Portão |
|---|---|---|---|
| 1 | Tema, estrutura e fatos | skill `roteiro-e-se-ontem-fosse-hoje` | Fatos checados na web, com fonte |
| 2 | Registro | editar `episodios/registro.json` | Campos do episódio preenchidos |
| 3 | Variação | `npm run variacao -- NN` | APROVADO no rodízio e na semelhança |
| 4 | Planta | `episodios/ep-NN/gerar-planta.py` (recomendado) ou `planta.json` direto | — |
| 5 | Validação | `npm run validar -- episodios/ep-NN/planta.json out/ep-NN` | APROVADO; avisos com decisão anotada no PR |
| 6 | Storyboard de blocos | `npm run storyboard -- episodios/ep-NN/planta.json out/ep-NN/storyboard.png` | Revisado com visão |
| 7 | Prova de quadros | `npm run prova -- ep-NN 30 0.3` e `npm run folha -- out/prova-ep-NN` | Folha revisada; trechos que atravessam cortes sem erro |
| 8 | Render | `npm run render -- ep-NN out/ep-NN-mudo.mp4` | Termina sem erro |
| 9 | Piscada | `npm run piscada -- ep-NN out/ep-NN-mudo.mp4` | Nenhuma mudança brusca fora dos cortes |
| 10 | Narração | ElevenLabs, voz do perfil do canal | **Aprovação do Sandro** (gasta créditos) |
| 11 | Mixagem | `npm run mixar -- vídeo voz [trilha] saída` | -14 LUFS, pico até -1 dBTP |
| 12 | PR | branch `ep-NN-<tema>` → `main` | Tabela de checagens no corpo do PR |

## Arquivos de um episódio

```
episodios/ep-NN/
├── roteiro.txt          uma frase por linha; a linha N é a frase N da planta
├── gerar-planta.py      gera a planta (mais fácil de ajustar que o JSON)
├── planta.json          cenários, objetos, personagens e cenas
├── episodio.json        luz, transição, textos de HUD e etiqueta por cena; cores dos personagens
├── EPISODIO.md          ângulo, ficha de variação, fatos, roteiro, tabela cena a cena, pacote de postagem
├── relatorio-validador.txt
└── qa/                  storyboard de blocos e folha de contato
```

Depois, acrescente a linha do episódio em `src/episodios.ts`.

## Tempos de referência (2 núcleos, sem GPU)

| Etapa | Tempo |
|---|---|
| Validação e storyboard | segundos |
| Prova de quadros, 68 quadros a 0,3x | cerca de 1,5 min |
| Render completo de 68 s em 1080x1920 | 70 a 85 min |
