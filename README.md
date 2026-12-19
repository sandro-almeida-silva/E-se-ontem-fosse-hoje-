# E se ontem fosse hoje? · Motor de Shorts animados

O motor de produção dos Shorts animados do canal **[E se ontem fosse hoje?](https://www.youtube.com/@eseontemfossehoje)**.

Ele faz Shorts verticais de 55 a 75 s, com personagens cartoon de contorno grosso de tinta num mundo 3D pintado, desfoque de lente, câmera que desliza, legenda palavra a palavra e transições. Tudo é renderizado com three.js dentro do Remotion, a partir de uma **planta em metros**, sem nenhum gerador de vídeo por IA. Antes de gastar render, a planta passa por um validador que barra parede atravessada, objeto sobreposto, câmera colada e gente cortada no 9:16.

Testado no **Ep. 10 · A Leiteira**, de 68 s, sobre a garrafa de leite retornável ([PR #1](https://github.com/sandro-almeida-silva/E-se-ontem-fosse-hoje-/pull/1)).

## O que tem dentro

| Caminho | O que é |
|---|---|
| `src/nucleo/` | Contrato da planta, interpolação de câmera e personagens, cena 3D e pós-produção |
| `src/biblioteca/objetos/` | Objetos reaproveitáveis por tipo: garrafa, carroça, burro, mesa, cadeira, casa, placa, lampião, engradado, lixeira... |
| `src/biblioteca/personagens/` | Personagem cartoon com contorno, gesto escolhido pelo verbo da ação |
| `src/efeitos/` | Legenda, HUD com mask reveal e split text, etiqueta, grão, vinheta, glitch, wipe e match cut |
| `src/vendor/claude-animated-shorts/` | Desfoque de lente e correção de cor da skill aberta [claude-animated-shorts](https://github.com/mromidev/claude-animated-shorts) (MIT) |
| `ferramentas/` | Validador, storyboard de blocos, checagem de variação, prova de quadros, folha de contato, checagem de piscada, mixagem e testes |
| `canais/<canal>/perfil.json` | Identidade fixa de cada canal: voz, estilo, legenda, bordão e áudio |
| `episodios/` | Uma pasta por episódio, mais o `registro.json` usado no controle de repetição |
| `skills/roteiro-e-se-ontem-fosse-hoje/` | Cópia versionada da skill do Claude que escreve roteiro, planta e pacote de postagem |
| `docs/` | [Arquitetura](docs/arquitetura.md), [pipeline](docs/pipeline.md), [formato da planta](docs/planta.md), [checagens](docs/checagens.md) e [canais e monetização](docs/canais.md) |

## Instalação

1. Clone o repositório e rode `npm install`. Você precisa de Node 18 ou mais novo, Python 3 com Pillow e ffmpeg.
2. Em Linux sem GPU, aponte o Chrome: `export REMOTION_CHROME=/usr/bin/google-chrome`.
3. Confira que está tudo certo com `npm run tipos` e `npm run testes`.
4. No Claude, peça: *"Faz o próximo episódio do E se ontem fosse hoje"*.

O Claude segue o `CLAUDE.md` e a skill: tema e checagem de fatos, roteiro, planta, validação, storyboard, prova de quadros, render, checagem de piscada e um PR com tudo o que foi conferido. A narração só é gravada com a sua aprovação, porque gasta créditos da ElevenLabs.

## Uso manual

```bash
npm run variacao -- 11                                    # rodízio e semelhança com episódios anteriores
npm run validar -- episodios/ep-11/planta.json out/ep-11   # geometria, câmera e enquadramento 9:16
npm run storyboard -- episodios/ep-11/planta.json out/ep-11/storyboard.png
npm run prova -- ep-11 30 0.3 && npm run folha -- out/prova-ep-11
npm run render -- ep-11 out/ep-11-mudo.mp4
npm run piscada -- ep-11 out/ep-11-mudo.mp4
npm run mixar -- out/ep-11-mudo.mp4 episodios/ep-11/narracao.mp3 trilha.mp3 out/ep-11-final.mp4
```

Cada etapa sai com código 1 quando reprova, então serve de portão em CI ou em tarefa agendada. O passo a passo completo está em [docs/pipeline.md](docs/pipeline.md).

## Observações

- O render em resolução cheia leva cerca de 2,5 s por quadro numa máquina de 2 núcleos sem GPU, ou uns 70 a 85 minutos para 68 s. A prova de quadros (1 por segundo) sai em cerca de 1,5 minuto.
- A concorrência do render fica em 1 de propósito: concorrência alta já gerou quadros piscando.
- Desde 16/07/2026, o YouTube tira a monetização de vídeo repetitivo feito em série. Identidade fixa pode, episódio parecido com o anterior não. Veja [docs/canais.md](docs/canais.md).
- História, personagens e voz são sempre próprios. A skill de referência serve só como técnica, nunca como conteúdo.

## Contribuindo

Leia o [CONTRIBUTING.md](CONTRIBUTING.md). Em resumo: branch por mudança, `npm run tipos` e `npm run testes` passando, e todo erro novo vira um teste. As mudanças ficam registradas no [CHANGELOG.md](CHANGELOG.md).

## Licença

O código próprio é de uso privado, com todos os direitos reservados (veja `LICENSE`). Os arquivos em `src/vendor/claude-animated-shorts/` são MIT, © 2026 Mr omi, e estão listados em [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
