# Como contribuir

Vale para pessoas e para o Claude. As instruções específicas do Claude ficam em `CLAUDE.md`.

## Fluxo

1. Uma branch por mudança, a partir do `main`: `ep-NN-<tema>` para episódio, `feat/<assunto>`, `fix/<assunto>` ou `docs/<assunto>` para o motor.
2. Antes de cada commit: `npm run tipos` e `npm run testes`.
3. Mensagem de commit em português, no imperativo, com uma linha de resumo e um parágrafo dizendo o porquê.
4. PR para o `main` usando o modelo de `.github/pull_request_template.md`. Episódio só entra com o validador e a variação APROVADOS e a folha de contato em `episodios/ep-NN/qa/`.
5. Registre a mudança no `CHANGELOG.md`, na seção "Não lançado".

## Regras do motor

- A planta é a única fonte de posição, tamanho e câmera. O motor nunca inventa coordenada.
- `src/nucleo/tempo.ts` e `ferramentas/validar-planta.mjs` usam a mesma interpolação. Mudou um, mude o outro, com teste.
- Todo erro novo achado em episódio vira uma checagem no validador e um teste em `ferramentas/testes/`. Nunca afrouxe uma regra para um episódio passar: mude a planta.
- Não altere `src/vendor/`. Para atualizar, copie de novo do repositório original e anote no `THIRD_PARTY_NOTICES.md`.
- Render com concorrência 1.

## Estilo de código

TypeScript estrito, componentes React como funções, nomes em português alinhados ao vocabulário da skill (planta, cena, ator, foco). Comente o porquê, não o quê.
