# Fluintech

Produz e agenda vídeos do canal pela nuvem. Use quando a pessoa pedir para produzir ou configurar ali, ou para uma longa que levaria muitas horas no motor próprio.

**Seja honesto sobre a diferença.** O Fluintech renderiza com o motor dele. Os textos e as imagens MODELO guiam roteiro, câmera, elenco e clima, mas a imagem final não é igual à do motor desta skill. Para o visual idêntico ao das formigas, renderize com `scripts/renderizar.sh`.

## Regras

- Canal do E se ontem fosse hoje: `channel_profile_id = 4`. Passe esse número em **toda** chamada. Confira o nome com `get_channel_config` antes de escrever. Nunca altere outro canal da conta.
- Criar a produção não gasta: ela para no roteiro pronto. Voz, render e publicação dependem da aprovação da pessoa na tela do Fluintech.
- Nunca peça chave ou senha no chat. A chave de voz e as conexões se colocam em Configurações, no Fluintech.

## Produzir

`start_production` com `formato: "historia"`, `modelo: "cenas_3d"`, `rodadas_revisao: 3` e `opcoes: {"musica": true, "efeitos": true, "pesquisa": true, "faixa_gancho": "off"}`.

| | Curta | Longa |
|---|---|---|
| `proporcao` | `9:16` | `16:9` |
| `duracao` | `30-59` | `300-600` (ou `180-300`, `600-900`) |
| `esqueleto` | `livre` | `livre` |
| `estrutura` | texto de `assets/fluintech/estrutura_curta.txt` | texto de `assets/fluintech/estrutura_longa.txt` |

Em `tema`, ponha a história já checada: o absurdo em uma frase, cidade, ano, fatos em ordem, o que é tradição, fontes e a piada do fecho. Tema vago dá história genérica.

Depois, leia o roteiro com `get_production` e compare com [roteiro.md](roteiro.md). Corrija com `edit_production_script` e avise a pessoa para aprovar.

## Configurar de novo

Os textos dos agentes ficam em `assets/fluintech/`: `brief_do_canal`, `criterio_viralidade`, `guia_beats`, `guia_metadados`. Estão em inglês, por convenção da plataforma. Mudou uma regra nesta skill? Mude o texto e envie com `set_channel_prompts`. Leia e guarde o que estava lá antes de trocar.

Legenda: frase de até 3 palavras, maiúsculas, zona segura de baixo, sem gancho fixo na tela. A biblioteca tem os arquivos com nome começado em MODELO, vindos da pasta `modelos/` do repositório.
