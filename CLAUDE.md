# Instruções para o Claude neste repositório

Este repositório é o motor de produção dos canais de Shorts animados do Sandro. Ele quer pedir um episódio com poucas palavras ("faz o próximo do E se ontem fosse hoje") e receber tudo pronto. As checagens são suas, não dele.

## Pedido de episódio: ordem obrigatória

1. Leia `canais/<canal>/perfil.json`, `episodios/registro.json` e a skill do canal (`roteiro-e-se-ontem-fosse-hoje`).
2. Escolha tema, estrutura e herói respeitando o rodízio. Pesquise e cheque os fatos na web antes de escrever.
3. Crie `episodios/ep-NN/` com `roteiro.txt`, `planta.json` (de preferência gerada por `gerar-planta.py`, como no ep. 10), `episodio.json` e `EPISODIO.md`. Registre o episódio em `episodios/registro.json` e em `src/episodios.ts`.
4. `npm run variacao -- NN` → APROVADO.
5. `npm run validar -- episodios/ep-NN/planta.json out/ep-NN` → APROVADO. Corrija a planta, nunca afrouxe a regra.
   Harness de qualidade (todos APROVADO antes de renderizar): `npm run membros -- episodios/ep-NN/planta.json x` (braço ou mão atravessando corpo, cabeça ou objeto, usando as mesmas poses do render) e `npm run acao -- episodios/ep-NN/planta.json` (5+ camadas de movimento por cena, ninguém parado mais de 15% do tempo, 5+ gestos por personagem, 9+ objetos por interior). Use `sequencia` nos atores para trocar de gesto durante a frase.
   Câmera nova de um plano: `node ferramentas/enquadrar.mjs --alvos x,z:altura ... --tamanho close|medio|inteiro|aberto --yaw 20 --angulo olho|baixo|alto|topo` devolve `pos/alvo/fov` com todas as cabeças dentro do 9:16 e acima da legenda. Use o resultado como ponto da câmera em vez de chutar. O validador avisa se a câmera já se mexe nos primeiros 0,45 s.
6. `npm run storyboard` e olhe a imagem. `npm run prova` e olhe a folha de contato. Procure: alguém de costas no plano principal, rosto tapado, foco tapado por braço ou corpo, HUD estourando, objeto que não se lê. Todo erro novo vira checagem no validador e teste em `ferramentas/testes/`.
7. `npm run render` (opcional: `-- --props='{"desfoqueMovimento":3}'` liga desfoque de movimento por subquadros; cada amostra renderiza a cena de novo), depois `npm run piscada`.
8. Narração e trilha só com aprovação do Sandro (gastam créditos da ElevenLabs), a menos que ele tenha liberado.
9. Commit em branch `ep-NN-<tema>`, PR para `main` com o relatório do validador, a folha de contato e a lista do que foi checado.

## Ao mexer no motor

- `npm run tipos` e `npm run testes` precisam passar.
- Objeto novo: componente em `src/biblioteca/objetos/` registrado por tipo, e a faixa de altura real na tabela `ALTURAS` do validador.
- Mudou interpolação de câmera ou personagem em `src/nucleo/tempo.ts`? Mude igual em `ferramentas/validar-planta.mjs`.
- Não use concorrência maior que 1 no render.
