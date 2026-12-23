# Regras de cena: rosto, humor, olhar e quem fica na frente de quem

Pedido do Sandro (23/12): "eles parecem tudo bravo e a cena não pede isso. Precisa detalhar nas regras de cenas
quais são as expressões, humor, expressões dos olhos, olhar. Evitar ficar um na frente do outro considerando o ângulo da câmera."

Planta com `"regrasDeCena": 2` (obrigatório do ep. 12 em diante). O validador reprova o que estiver fora daqui.

## 1. Toda cena declara o humor

`cena.humor`: `leve`, `comico`, `tenso`, `conflito`, `susto`, `alivio`, `emocionante`, `revelacao`, `misterio`, `reflexivo`.
O humor vem da frase da narração, não do personagem. Ele decide a luz, a trilha e as expressões possíveis.

## 2. Todo personagem visível declara expressão e olhar

- `expressao` (no ator e, se mudar durante a frase, em cada passo de `sequencia`). Lista em `src/biblioteca/personagens/rosto.ts`.
- `olhar`: `camera`, `baixo`, `cima`, `esquerda`, `direita` ou o id de outro personagem (os olhos seguem ele).
- O padrão sem expressão é `simpatica`. Nunca `brava`.

| Expressão | Sobrancelha | Olhos | Boca | Usar quando |
|---|---|---|---|---|
| simpatica | relaxada, levemente erguida | ovais normais | sorriso leve | conversa comum, neutro |
| alegre | erguida | ovais abertos | sorrisão | aplauso, festa, deu certo |
| rindo | alta | `> <` fechados | aberta | gargalhada, zombaria em grupo |
| debochada | uma sobe, outra desce | meio fechados | sorriso de lado | quem zomba do antigo |
| calma | baixa e reta | semicerrados | sorriso leve | a sábia que sabe o que faz |
| concentrada | levemente juntas | meio fechados, olhar baixo | reta | bordar, digitar, contar dinheiro |
| curiosa | uma erguida | abertos | "o" pequeno | ouvir a pergunta, notar algo |
| desconfiada | juntas e baixas | estreitos | de lado | ler a mensagem estranha |
| preocupada | pontas de dentro sobem | abertos | triste | perceber o problema |
| apavorada | altas, pontas de dentro sobem | brancos com pupila tremendo, suor | tremida | o susto do golpe |
| surpresa | muito altas | abertos | "o" | a virada, a revelação |
| brava | pontas de dentro descem | estreitos | reta | **só** em humor `conflito` ou `tenso` |
| aliviada | erguidas | semicerrados | sorrisão | depois do susto |
| orgulhosa | altas | semicerrados | sorrisão | o antigo venceu |
| envergonhada | pontas de dentro sobem | olhar baixo, bochecha vermelha | sorriso sem graça | quem zombou admite |
| travada | altas | brancos, suor | reta | o golpista sem resposta |
| triste | pontas de dentro sobem | olhar baixo | triste | perda, saudade |

## 3. O rosto conta o arco

- Quem aparece em 6+ cenas precisa de 4+ expressões diferentes no episódio.
- Estrutura A (zombaria → virada → revelação): o personagem antigo vai de `calma` a `desconfiada` na virada e a `orgulhosa` no fim.
  O moderno vai de `debochada`/`alegre` a `apavorada` e termina `aliviada` ou `envergonhada`.
- Num momento de impacto (a virada, a revelação, o susto), o rosto troca na mesma palavra da narração (`sequencia` com `t`).
- Em grupo, cada um reage diferente: não repita a mesma expressão em todos os visíveis da cena.

## 4. Olhar

- Quem fala olha para quem ouve (`olhar: "<id>"`), quem ouve olha para quem fala.
- Concentração e vergonha: `baixo`. Pensar ou lembrar: `cima`.
- `camera` só no gancho e no final (quebra a quarta parede de propósito).

## 5. Ninguém na frente de ninguém

- O validador projeta as cabeças e os corpos na câmera de cada instante: se quem está mais perto tapa o rosto de quem está
  atrás em 20% da cena ou mais, reprova.
- Arrume abrindo os personagens em diagonal para a câmera (um mais à esquerda e perto, outro à direita e longe),
  subindo um pouco a câmera, ou mudando a rota de quem anda.
- Sobre o ombro proposital: liste em `sobreOmbro` o id de quem fica de costas (o rosto dele não precisa aparecer).
  O ator da frente fica a uns 1,5 m da câmera e a lente em 30.
