# Arquitetura

## Ideia central

O espaço de cada cena é decidido **uma vez**, na planta (`episodios/ep-NN/planta.json`), em metros. Validador, storyboard e motor de render leem o mesmo arquivo e calculam câmera e personagens com a mesma interpolação. Por isso, o que o validador aprova é exatamente o que vai para a tela.

```
roteiro.txt ─┐
             ├─► planta.json ──► ferramentas/validar-planta.mjs   (geometria, câmera, 9:16)
episodio.json┘        │     └──► ferramentas/storyboard-blocos.py  (caixas do ponto de vista da câmera)
                      ▼
              src/Episodio.tsx ──► Cena3D (three.js) ──► PosProducao ──► efeitos 2D ──► MP4
```

## Camadas

| Camada | Arquivos | Responsabilidade |
|---|---|---|
| Contrato | `src/nucleo/planta.ts` | Tipos da planta e da direção de arte do episódio |
| Tempo | `src/nucleo/tempo.ts` | `smootherstep`, `cameraEm`, `posAtor`, respiração de câmera e linha do tempo. Espelha o validador |
| Cena | `src/nucleo/Cena3D.tsx` | Cenário (sala ou externo), objetos, personagens, luz por ato e câmera, como função pura do quadro |
| Pós | `src/nucleo/PosProducao.tsx` | Desfoque de lente com foco no principal, brilho, tone mapping neutro e correção de cor por luz |
| Biblioteca | `src/biblioteca/` | Estilo toon com contorno de tinta, objetos por tipo e o personagem |
| Efeitos | `src/efeitos/` | Legenda, HUD, etiqueta, grão, vinheta e transições |
| Composição | `src/Episodio.tsx`, `src/Root.tsx`, `src/episodios.ts` | Monta as cenas em sequência e registra uma composição por episódio |

## Decisões

- **Função pura do quadro.** Nenhum estado passa de um quadro para o outro, então qualquer quadro pode ser renderizado sozinho. É isso que permite a prova de quadros a 1 por segundo.
- **Contorno por casco invertido** (`Peca` e `Bloco` em `estilo.tsx`): uma cópia da malha desenhada por dentro, em quase preto. É barato e estável, e o `Bloco` usa espessura absoluta para objetos grandes não ganharem contorno gigante.
- **Direção dos personagens.** Andando, o personagem olha para onde vai. Parado, fica em três quartos para a câmera (70% câmera, 30% objeto); no detalhe, olha para o foco; sentado, olha para a mesa.
- **Transições sem encurtar o tempo.** Wipe e match cut mantêm a cena anterior renderizada por baixo durante 14 quadros, em vez de sobrepor durações. Assim, a legenda e a narração continuam batendo com a planta.
- **Código de terceiros intacto.** `src/vendor/` é copiado sem alteração, para poder atualizar a partir do original.

## Estender

- **Objeto novo:** crie o componente em `src/biblioteca/objetos/index.tsx`, registre em `OBJETOS` pelo tipo e acrescente a faixa de altura real em `ALTURAS`, no validador.
- **Gesto novo:** acrescente o verbo em `gestoDe()` e a pose dos braços em `Personagem.tsx`.
- **Luz nova:** acrescente o preset em `LUZES`, no `Cena3D.tsx`, e o tipo em `planta.ts`.
- **Canal novo:** veja [canais.md](canais.md).
