<div align="center">

# E se ontem fosse hoje?

**Motor de Shorts animados: da planta em metros ao vídeo 9:16, sem parede atravessada.**

[![Remotion](https://img.shields.io/badge/Remotion-4-0B84F3?logo=remotion&logoColor=white)](https://www.remotion.dev/)
[![three.js](https://img.shields.io/badge/three.js-0.170-000000?logo=three.js&logoColor=white)](https://threejs.org/)
[![TypeScript](https://img.shields.io/badge/TypeScript-estrito-3178C6?logo=typescript&logoColor=white)](tsconfig.json)
[![Node](https://img.shields.io/badge/Node-18%2B-339933?logo=node.js&logoColor=white)](package.json)
[![Testes](https://img.shields.io/badge/testes-7%2F7-2ea44f)](ferramentas/testes/)
[![Versão](https://img.shields.io/badge/vers%C3%A3o-0.1.0-informational)](CHANGELOG.md)
[![Licença](https://img.shields.io/badge/licen%C3%A7a-privada-lightgrey)](LICENSE)

<img src="docs/assets/ep10-trecho.gif" alt="Trecho do episódio 10: a leiteira confere a garrafa contra a luz do lampião" width="260">

<img src="docs/assets/ep10-quadros.jpg" alt="Seis quadros do episódio 10, A Leiteira" width="100%">

<sub>Ep. 10 · A Leiteira, 68 s, renderizado inteiro por este motor.</sub>

</div>

---

## Sumário

- [Por que existe](#por-que-existe)
- [Destaques](#destaques)
- [Como funciona](#como-funciona)
- [Início rápido](#início-rápido)
- [Comandos](#comandos)
- [A planta](#a-planta)
- [Checagens](#checagens)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Desempenho](#desempenho)
- [Roadmap](#roadmap)
- [Perguntas frequentes](#perguntas-frequentes)
- [Contribuindo](#contribuindo)
- [Licença e agradecimentos](#licença-e-agradecimentos)

## Por que existe

Os episódios 1 a 9 do canal [@eseontemfossehoje](https://www.youtube.com/@eseontemfossehoje) tiveram o código de render escrito do zero, em cada conversa com o Claude. Cada vídeo saía de um motor diferente, e os mesmos erros voltavam:

- geladeira dentro da parede, gente atravessando objeto, tudo fora de proporção;
- personagem agachado no chão quando devia estar sentado;
- câmera colada, placa cortada na borda, HUD tapando rosto;
- quadros piscando da metade da tela para baixo.

A causa era uma só: o espaço era descrito em palavras e inventado de novo a cada plano. Este motor resolve na raiz. **O espaço é decidido uma vez, numa planta em metros, e conferido por código antes de qualquer render.** Cada correção fica no repositório e vale para todos os episódios seguintes.

## Destaques

| | |
|---|---|
| 📐 **Planta em metros** | Cenários, objetos, personagens e câmera em um único JSON. O motor nunca inventa coordenada |
| 🛡️ **Validador antes do render** | Barra parede atravessada, sobreposição, proporção irreal, câmera rápida ou colada, gente cortada no 9:16 e corpo tapando o foco |
| 🔁 **Anti-repetição** | Confere o rodízio de estrutura, gancho, ameaça e cenário, e a semelhança do texto com os últimos 10 episódios, para proteger a monetização |
| 🎨 **Visual do canal** | Toon shading em 3 faixas, contorno grosso de tinta, luz por ato e desfoque de lente com foco no personagem |
| 💬 **Acabamento** | Legenda palavra a palavra, HUD com mask reveal e split text, etiquetas, grão, vinheta, glitch, wipe e match cut |
| 🧱 **Biblioteca reaproveitável** | Objetos por tipo (garrafa, carroça, burro, mesa, casa, placa, lampião...) e personagem com gestos escolhidos pelo verbo da ação |
| 🔍 **QA em camadas** | Storyboard de blocos, prova de quadros a 1 por segundo, trechos atravessando cortes e checagem de piscada |
| 🔊 **Mixagem pronta** | Trilha 7 dB abaixo da voz, com ducking, e master em -14 LUFS |

## Como funciona

```mermaid
flowchart LR
    A[Pedido de uma frase] --> B[Pesquisa e<br/>checagem de fatos]
    B --> C[roteiro.txt]
    C --> D[planta.json<br/>em metros]
    D --> V{Validador}
    C --> X{Variação}
    V -- reprovou --> D
    X -- reprovou --> C
    V -- aprovado --> S[Storyboard<br/>de blocos]
    X -- aprovado --> S
    S --> P[Prova de quadros<br/>1 por segundo]
    P --> R[Render<br/>three.js + Remotion]
    R --> F{Piscada}
    F -- aprovado --> M[Narração e mixagem<br/>com seu ok]
    M --> PR[PR no GitHub]
```

Validador, storyboard e motor leem a mesma planta e calculam câmera e personagens com **a mesma interpolação** (`src/nucleo/tempo.ts` espelha `ferramentas/validar-planta.mjs`). O que o validador aprova é exatamente o que vai para a tela. Detalhes em [docs/arquitetura.md](docs/arquitetura.md).

## Início rápido

**Pré-requisitos:** Node 18 ou mais novo, Python 3 com Pillow, ffmpeg e Chrome ou Chromium.

```bash
git clone https://github.com/sandro-almeida-silva/E-se-ontem-fosse-hoje-.git
cd E-se-ontem-fosse-hoje-
npm install
npm run tipos && npm run testes          # 7 de 7 devem passar

# Linux sem GPU
export REMOTION_CHROME=/usr/bin/google-chrome

npm run estudio                          # abre o Remotion Studio para ver os episódios
```

**Com o Claude**, basta pedir: *"Faz o próximo episódio do E se ontem fosse hoje"*. Ele segue o [`CLAUDE.md`](CLAUDE.md) e a skill em [`skills/`](skills/roteiro-e-se-ontem-fosse-hoje/), faz todas as checagens e abre um PR com o que foi conferido. A narração só é gravada com a sua aprovação, porque gasta créditos da ElevenLabs.

## Comandos

| Comando | O que faz | Sai com erro quando |
|---|---|---|
| `npm run variacao -- NN` | Rodízio e semelhança com os episódios anteriores do canal | Repete estrutura, gancho, cenário ou texto |
| `npm run validar -- <planta> <saída>` | Geometria, câmera e enquadramento 9:16, e desenha a planta vista de cima | Qualquer regra de erro falha |
| `npm run storyboard -- <planta> <png>` | Primeiro e último quadro de cada cena, com caixas | — |
| `npm run prova -- ep-NN 30 0.3` | 1 quadro por segundo e trechos atravessando os 3 primeiros cortes | Erro de montagem de cena |
| `npm run folha -- out/prova-ep-NN` | Folha de contato numerada para revisar com visão | — |
| `npm run render -- ep-NN <mp4>` | Render completo, concorrência 1 | Erro de render |
| `npm run piscada -- ep-NN <mp4>` | Mudança brusca de imagem fora dos cortes planejados | Encontra piscada |
| `npm run mixar -- <mp4> <voz> [trilha] <saída>` | Voz e trilha com ducking, master em -14 LUFS | — |
| `npm run tipos` / `npm run testes` | TypeScript estrito e testes de regressão | Falha de tipo ou de teste |

Passo a passo completo, com os portões de cada etapa: [docs/pipeline.md](docs/pipeline.md).

## A planta

Um trecho real da planta do episódio 10. Tudo em metros, com o Y para cima e o chão em y = 0:

```json
{
  "personagens": { "zica": { "tipo": "adulto", "altura": 1.62, "raio": 0.26 } },
  "cenarios": {
    "laticinio": {
      "limites": { "x": [-2.5, 2.5], "z": [-3, 3] }, "alturaTeto": 3.0,
      "objetos": [
        { "id": "tanque", "tipo": "pia", "centro": [0, -2.6], "tamanho": [1.6, 0.7, 0.9] },
        { "id": "garrafa_tanque", "tipo": "garrafa", "centro": [0.4, -2.45], "tamanho": [0.09, 0.09, 0.25], "sobre": "tanque" }
      ]
    }
  },
  "cenas": [{
    "n": 2, "frase": 1, "cenario": "laticinio", "escala": "detalhe", "foco": "garrafa_tanque", "duracao": 2.9,
    "atores": [{ "id": "zica", "de": [0.55, -1.95], "acao": "esfrega com escova" }],
    "camera": { "pontos": [
      { "t": 0, "pos": [1.45, 1.7, -2.05], "alvo": [0.4, 1.0, -2.45], "fov": 42 },
      { "t": 1, "pos": [1.43, 1.68, -2.08], "alvo": [0.4, 1.0, -2.45], "fov": 40 }
    ] }
  }]
}
```

A direção de arte (luz, transição, textos de HUD e cores dos personagens) fica separada, em `episodio.json`. Referência completa: [docs/planta.md](docs/planta.md).

<details>
<summary><b>Storyboard de blocos gerado a partir da planta</b></summary>
<br>
<img src="docs/assets/storyboard-blocos.jpg" alt="Storyboard de blocos: cada cena desenhada com caixas, do ponto de vista exato da câmera">
</details>

## Checagens

Cada regra nasceu de um erro real. Alguns exemplos:

| Erro que já aconteceu | Quem pega agora |
|---|---|
| Geladeira dentro da parede (ep. 1) | Validador: objeto fora dos limites da sala |
| Personagens agachados em vez de sentados (ep. 2) | Validador: sentado fora da cadeira |
| Câmera perto demais para ver o trabalho (eps. 1 e 8) | Validador: plano aberto com personagem acima de 55% da altura |
| Placa cortada na borda (ep. 9) | Validador: objeto visível cortado no 9:16 |
| Corpo tapando a garrafa no detalhe (ep. 10) | Validador: personagem entre a câmera e o foco |
| Cozinha repetida do episódio anterior (ep. 10) | Variação: cenário igual ao anterior |
| Render caindo na troca de cena (ep. 10) | Prova: trechos atravessando cortes |
| Quadros piscando (ep. 1) | Concorrência 1 e checagem de piscada |

Erro novo vira checagem nova e teste em `ferramentas/testes/`. Lista completa em [docs/checagens.md](docs/checagens.md).

## Estrutura do projeto

```
.
├── canais/<canal>/perfil.json      identidade fixa: voz, estilo, legenda, bordão, áudio
├── episodios/
│   ├── registro.json               todos os episódios (rodízio e anti-repetição)
│   └── ep-NN/                      roteiro, planta, direção de arte, EPISODIO.md, qa/
├── ferramentas/                    validador, storyboard, variação, prova, folha, piscada, mixagem
│   └── testes/                     testes de regressão (node --test)
├── skills/roteiro-e-se-ontem-fosse-hoje/   skill do Claude, versionada junto com o motor
├── src/
│   ├── nucleo/                     contrato da planta, tempo, cena 3D, pós-produção
│   ├── biblioteca/                 estilo toon, objetos por tipo, personagem
│   ├── efeitos/                    legenda, HUD, etiqueta, grão, vinheta, transições
│   ├── vendor/claude-animated-shorts/   lente e cor (MIT)
│   ├── Episodio.tsx · Root.tsx · episodios.ts
└── docs/                           arquitetura, pipeline, planta, checagens, canais
```

## Desempenho

Medido numa máquina de 2 núcleos, sem GPU (renderização WebGL por software):

| Etapa | Tempo |
|---|---|
| Validação, variação e storyboard | segundos |
| Prova de quadros (68 quadros a 0,3x, mais 3 cortes) | cerca de 2 min |
| Render completo de 68 s em 1080x1920 a 30 fps | 70 a 85 min (cerca de 2,5 s por quadro) |

Com GPU, o render cai bastante. A concorrência continua em 1 de propósito, para evitar quadros piscando.

## Roadmap

- [x] Planta em metros, validador e storyboard de blocos
- [x] Motor three.js + Remotion com biblioteca de objetos e personagem
- [x] Anti-repetição contra o registro de episódios
- [x] Prova de quadros, checagem de piscada e mixagem
- [ ] Personagem andando também em três quartos quando é o principal do plano
- [ ] Tempos reais das palavras pela narração, para a legenda bater no milissegundo
- [ ] Trilha e efeitos sonoros gerados por episódio
- [ ] CI no GitHub rodando tipos, testes, variação e validador em cada PR
- [ ] Tarefa agendada para 1 episódio por dia, com portão de aprovação antes da narração
- [ ] Segundo canal com perfil próprio

## Perguntas frequentes

<details>
<summary><b>Por que não usar um modelo de vídeo como Veo, Kling ou Seedance?</b></summary>
<br>
Porque modelo de vídeo chuta a geometria a cada geração, e o canal precisa de consistência e de controle. Aqui nada atravessa parede, porque a parede existe na planta e o validador confere. A troca é o visual: o 3D tende a parecer mais "jogo" do que um modelo de vídeo bem dirigido. Vale testar os dois com o mesmo roteiro e comparar a retenção.
</details>

<details>
<summary><b>Posso usar o motor em mais de um canal?</b></summary>
<br>
Pode. Cada canal ganha a sua pasta em <code>canais/</code> e a sua skill de roteiro. A biblioteca serve a todos, mas cada canal precisa de cara própria de verdade. Veja <a href="docs/canais.md">docs/canais.md</a>.
</details>

<details>
<summary><b>O YouTube não vai considerar isso produção em massa?</b></summary>
<br>
A política de 16/07/2026 permite IA e identidade fixa (estilo, voz, bordão). O que derruba a monetização é episódio parecido com o anterior. Por isso a variação é conferida por código antes de produzir, e o ritmo recomendado é de 1 a 2 episódios por dia.
</details>

<details>
<summary><b>Preciso pagar a licença do Remotion?</b></summary>
<br>
Não para pessoa física nem para empresas de até 3 pessoas, com uso comercial ilimitado. Acima disso, o Remotion exige licença de empresa. Veja <a href="https://www.remotion.dev/docs/license/faq">o FAQ de licença</a>.
</details>

## Contribuindo

Branch por mudança, `npm run tipos` e `npm run testes` passando, PR com a tabela de checagens preenchida e todo erro novo virando teste. Detalhes no [CONTRIBUTING.md](CONTRIBUTING.md). As mudanças ficam no [CHANGELOG.md](CHANGELOG.md).

## Licença e agradecimentos

O código próprio é de uso privado, com todos os direitos reservados ([LICENSE](LICENSE)).

O desfoque de lente e a correção de cor vêm da skill aberta **[claude-animated-shorts](https://github.com/mromidev/claude-animated-shorts)**, de Mr omi, sob licença MIT, e estão copiados sem alteração em `src/vendor/`. As demais dependências e licenças estão em [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Feito com [Remotion](https://www.remotion.dev/), [three.js](https://threejs.org/), [React Three Fiber](https://docs.pmnd.rs/react-three-fiber) e [postprocessing](https://github.com/pmndrs/postprocessing).
