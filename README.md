# E se ontem fosse hoje? · motor de Shorts animados

Motor fixo de render dos canais de Shorts animados do Sandro. Um episódio entra como **planta em metros** e sai como vídeo 9:16, sempre pelo mesmo código. Cada correção fica no repositório e vale para todos os episódios seguintes.

```
pedido de uma frase → pesquisa e checagem → roteiro → planta.json → validador ─┐
                                                                               ├→ storyboard de blocos → prova de quadros → render → checagem de piscada → mixagem
                               checagem de variação (anti-repetição) ──────────┘
```

## Skill do canal: instalar em qualquer Claude

A skill `e-se-ontem-fosse-hoje` leva o canal inteiro: pesquisa, roteiro, cenas, animação 3D, som, postagem e Fluintech, para histórias curtas (9:16) e longas (16:9).

**Claude Code** (terminal, aplicativo ou nuvem):

```
/plugin marketplace add sandro-almeida-silva/E-se-ontem-fosse-hoje-
/plugin install e-se-ontem-fosse-hoje@ontem-hoje
```

**Claude.ai e aplicativo:** baixe [`e-se-ontem-fosse-hoje.skill`](https://github.com/sandro-almeida-silva/E-se-ontem-fosse-hoje-/raw/main/instalar/e-se-ontem-fosse-hoje.skill) e envie em Configurações, na parte de skills.

**À mão:** copie `plugins/e-se-ontem-fosse-hoje/skills/e-se-ontem-fosse-hoje` para `~/.claude/skills/`.

Roteiro, cenas e postagem funcionam em todos. O render 3D precisa de Linux, da nuvem do Claude Code ou do Windows com WSL2.

O que vem abaixo é o motor antigo, em three.js, dos primeiros episódios.

## Por que existe

Nos episódios 1 a 9, o código de render era escrito do zero em cada conversa. Cada vídeo saía de um motor diferente, e os mesmos erros voltavam: geladeira dentro da parede, gente atravessando objeto, personagem agachado em vez de sentado, câmera colada, HUD tapando rosto, quadros piscando. Aqui o espaço é definido uma vez, na planta, e conferido por código antes de gastar render.

## Estrutura

| Pasta | O que tem |
|---|---|
| `src/nucleo/` | Contrato da planta (`planta.ts`), interpolação idêntica à do validador (`tempo.ts`), cena 3D e pós-produção |
| `src/biblioteca/objetos/` | Objetos reaproveitáveis por **tipo** (garrafa, carroça, burro, mesa, cadeira, casa, placa, lampião...) |
| `src/biblioteca/personagens/` | Personagem cartoon com contorno; gesto escolhido pelo verbo do campo `acao` |
| `src/efeitos/` | Legenda palavra a palavra, HUD com mask reveal e split text, etiqueta, grão, vinheta, glitch, wipe e match cut |
| `src/vendor/claude-animated-shorts/` | Desfoque de lente e correção de cor da skill aberta [claude-animated-shorts](https://github.com/mromidev/claude-animated-shorts) (MIT) |
| `canais/<canal>/perfil.json` | Identidade fixa de cada canal: voz, estilo, legenda, bordão, áudio |
| `episodios/ep-NN/` | `planta.json`, `episodio.json` (direção de arte), `roteiro.txt`, `EPISODIO.md`, relatório do validador |
| `episodios/registro.json` | Todos os episódios, para o rodízio e o controle de repetição |
| `ferramentas/` | Validador, storyboard de blocos, checagem de variação, prova de quadros, folha de contato, checagem de piscada, testes |

## Produzir um episódio

```bash
npm install
npm run variacao -- 11                                   # rodízio + semelhança com os episódios anteriores
npm run validar -- episodios/ep-11/planta.json out/ep-11  # geometria, câmera, enquadramento 9:16
npm run storyboard -- episodios/ep-11/planta.json out/ep-11/storyboard.png
npm run prova -- ep-11 30 0.3 && npm run folha -- out/prova-ep-11   # 1 quadro por segundo
npm run render -- ep-11 out/ep-11-mudo.mp4
npm run piscada -- ep-11 out/ep-11-mudo.mp4
npm run mixar -- out/ep-11-mudo.mp4 episodios/ep-11/narracao.mp3 trilha.mp3 out/ep-11-final.mp4
```

Cada etapa só passa com APROVADO. Validador e checagem de variação saem com código 1 quando reprovam, então servem de portão em CI ou em tarefa agendada.

No Linux sem GPU, aponte o Chrome com `REMOTION_CHROME=/usr/bin/google-chrome` (ou `--browser-executable`). Render em resolução cheia leva uns 2,5 s por quadro numa máquina de 2 núcleos (cerca de 1 hora para 68 s).

## Regras que o código garante

- **Planta é a única fonte de posição, tamanho e câmera.** O motor não inventa coordenada. A interpolação em `src/nucleo/tempo.ts` é a mesma de `ferramentas/validar-planta.mjs`: se mudar uma, mude a outra.
- **Concorrência 1** no render (concorrência alta gerou quadros piscando no ep. 1).
- **Proporção real**: tabela de alturas no validador; exagero de tamanho só declarado.
- **Câmera suave**: até 1,2 m/s e 30°/s, nunca dentro de parede, objeto ou corpo.
- **Rosto legível**: personagem principal em três quartos para a câmera; cabelo e acessórios nunca cobrem olhos e boca.
- **Erro novo vira teste** em `ferramentas/testes/` e checagem no validador. `npm run testes` precisa passar antes de cada commit.

## Monetização (YouTube, desde 16/07/2026)

Vídeo genérico, repetitivo ou feito em série com template perde monetização. Identidade fixa pode: estilo, voz e bordão ficam em `canais/<canal>/perfil.json`. O que precisa variar (estrutura, gancho, ameaça, cenário, padrão de título e o próprio texto) é conferido por `npm run variacao` contra o registro. Reaproveitar objetos da biblioteca é permitido; repetir cenário do episódio anterior não é.

## Vários canais

Cada canal ganha sua pasta em `canais/` com perfil próprio. A biblioteca de objetos e personagens serve a todos, mas o canal precisa ter cara própria de verdade (estilo, ritmo, voz), não só trocar a história.

## Licenças

Código próprio: uso privado. `src/vendor/claude-animated-shorts/`: MIT, © 2026 Mr omi (licença na pasta).
