# Notas do Sandro (lista numerada)

Toda nota que o Sandro dá entra aqui com número e data. Antes de entregar qualquer vídeo, cada quadro da folha
de contato é conferido contra esta lista inteira (dica do tutorial de 23/12: "copie esta lista").
Ao lado, a checagem automática que segura a nota, quando existe.

| # | Data | Nota | Como é checada |
|---|---|---|---|
| 1 | 13/12 | Nada de piscada ou corte seco errado entre cenas | `npm run piscada` |
| 2 | 18/12 | Todo plano abre em aberto (entorno), depois médio, depois detalhe | validador: frase começa em aberto/médio (aviso) |
| 3 | 18/12 | Um corte novo a cada frase da narração | gerar-planta (cenas por frase) |
| 4 | 18/12 | Toda ação narrada tem plano de detalhe do gesto | validador: `acaoNarrada` sem detalhe = erro |
| 5 | 18/12 | Nada de movimento acelerado de câmera | validador: 1,2 m/s e 30°/s |
| 6 | 19/12 | Todo episódio vira commit e pull request | CLAUDE.md, passo 9 |
| 7 | 19/12 | Narração e trilha só com ok dele (créditos ElevenLabs) | CLAUDE.md, passo 8 |
| 8 | 20/12 | Usar a voz clonada dele na narração | memória do projeto |
| 9 | 20/12 | Personagens no estilo Ricks Clips (cabeça larga, contorno grosso, olhos ovais, boca em D) | revisão da folha |
| 10 | 20/12 | Mais cenas, detalhes e atividades dos personagens | `npm run acao` |
| 11 | 22/12 | Braço nunca entra no corpo, na cabeça ou em objeto | `npm run membros` |
| 12 | 22/12 | Mais ação enquanto a narração acontece; ninguém parado | `npm run acao`: parado ≤ 15%, 5+ camadas por cena |
| 13 | 22/12 | Fugir do padrão dos canais existentes | revisão do roteiro e da folha |
| 14 | 22/12 | Cenas cinematográficas, riqueza de detalhe em cada segundo | `npm run acao`: 9+ objetos por interior, 5+ tipos de câmera |
| 15 | 22/12 | Um harness muito bom que garanta a qualidade | validador + membros + acao + piscada + testes |
| 16 | 22/12 | Personagens precisam ser diferentes entre si (silhueta, cabelo, olhos) | `visual.forma` por personagem |
| 17 | 22/12 | Movimento nada robótico (peso, pisada, olhar, transição de gesto) | Personagem.tsx (movimento secundário) |
| 18 | 22/12 | Dentes não podem parecer de vampiro | boca arredondada + língua |
| 19 | 22/12 | Bem enquadrados: ninguém cortado, cabeça cabe no 9:16 | validador: cabeça real, cabeça ≤ 75% da largura |
| 20 | 23/12 | Movimentos reais: andar, carregar e passar objetos | `rota`/`anda`, `objetosMov` |
| 21 | 23/12 | Transições de cena e ângulos variados (plongée, contra-plongée, sobre o ombro) | `npm run acao`: nunca 3 movimentos iguais seguidos |
| 22 | 23/12 | Ninguém andando de costas para a câmera no plano principal | validador: "anda de costas" |
| 23 | 23/12 | Ninguém parece bravo sem a cena pedir; expressão, humor e olhar por cena | validador (`regrasDeCena: 2`), docs/regras-de-cena.md |
| 24 | 23/12 | Um personagem não pode ficar na frente do outro (pelo ângulo da câmera) | validador: "fica na frente de" |
| 25 | 23/12 | Roteiro que faça sentido com a mensagem do canal e impacto nos momentos certos | revisão do roteiro: virada, revelação e fecho com detalhe |
| 26 | 23/12 | Abertura com movimento desde o 1º quadro (nada parado nos 5 s iniciais) | `ferramentas/checar-parado.py` no vídeo |
| 27 | 23/12 | O movimento vem da atuação: câmera sem tremida nem tranco, um movimento suave por plano | validador: "câmera dá tranco" |
| 28 | 23/12 | Toda virada de corpo tem motivo na cena (olhar alguém, andar para algum lugar) | `olhaPara` e direção de caminhada; revisão |
| 29 | 23/12 | Mão nunca muda de cor | revisão da folha |
| 30 | 23/12 | Todo erro novo vira checagem e teste | `ferramentas/testes/` |
