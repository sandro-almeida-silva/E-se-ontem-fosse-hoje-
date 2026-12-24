# Instruções para o Claude neste repositório

Este repositório é o motor de produção dos canais de Shorts animados do Sandro. Ele quer pedir um episódio com poucas palavras ("faz o próximo do E se ontem fosse hoje") e receber tudo pronto. As checagens são suas, não dele.

## Vídeo novo: use a skill `e-se-ontem-fosse-hoje`

História nova, curta ou longa, segue `plugins/e-se-ontem-fosse-hoje/skills/e-se-ontem-fosse-hoje/SKILL.md`. O modelo de qualidade é o vídeo das formigas. As seções abaixo valem só para os episódios antigos, em three.js.

Mudou a skill? Gere de novo `instalar/e-se-ontem-fosse-hoje.skill`, suba a versão em `plugin.json` e mantenha os textos de `assets/fluintech/` iguais aos do canal.

## Pedido de episódio: ordem obrigatória

1. Leia `canais/<canal>/perfil.json`, `episodios/registro.json` e a skill do canal (`roteiro-e-se-ontem-fosse-hoje`).
2. Escolha tema, estrutura e herói respeitando o rodízio. Pesquise e cheque os fatos na web antes de escrever.
3. Crie `episodios/ep-NN/` com `roteiro.txt`, `planta.json` (de preferência gerada por `gerar-planta.py`, como no ep. 10), `episodio.json` e `EPISODIO.md`. Registre o episódio em `episodios/registro.json` e em `src/episodios.ts`.
4. `npm run variacao -- NN` → APROVADO.
5. `npm run validar -- episodios/ep-NN/planta.json out/ep-NN` → APROVADO. Corrija a planta, nunca afrouxe a regra.
6. `npm run storyboard` e olhe a imagem. `npm run prova` e olhe a folha de contato. Procure: alguém de costas no plano principal, rosto tapado, foco tapado por braço ou corpo, HUD estourando, objeto que não se lê. Todo erro novo vira checagem no validador e teste em `ferramentas/testes/`.
7. `npm run render`, depois `npm run piscada`.
8. Narração e trilha só com aprovação do Sandro (gastam créditos da ElevenLabs), a menos que ele tenha liberado.
9. Commit em branch `ep-NN-<tema>`, PR para `main` com o relatório do validador, a folha de contato e a lista do que foi checado.

## Ao mexer no motor

- `npm run tipos` e `npm run testes` precisam passar.
- Objeto novo: componente em `src/biblioteca/objetos/` registrado por tipo, e a faixa de altura real na tabela `ALTURAS` do validador.
- Mudou interpolação de câmera ou personagem em `src/nucleo/tempo.ts`? Mude igual em `ferramentas/validar-planta.mjs`.
- Não use concorrência maior que 1 no render.

## Histórias em 2D

Os Shorts em animação 2D por C++ (skill `animacao-e-se-ontem-fosse-hoje`) seguem `historias/ROADMAP.md`. Vídeo final aprovado pelo Sandro: faça um commit que marca a história como feita e inclui os arquivos gerados em `historias/NN-tema/`. A gravação bruta da voz não entra.
