# Padrão de filmagem

A meta é que o quadro **sem os personagens** passe por uma filmagem de um filme de época. Só o personagem é cartoon. Cenário, ambiente, objetos, luz e passagens são 3D realista.

O motor já aplica o básico sozinho. Seu trabalho é dirigir: escolher a hora do dia, a origem da luz, a lente e o que passa na frente.

## O que o motor faz em todo quadro

| Recurso | Como age | Ajuste |
|---|---|---|
| Luz com volume | A poeira do ar mostra o sol entre as sombras | `mu.ar` (.006 rua, .013 sala, .016 capela), `mu.arLonge` |
| Grãos no feixe | Poeira solta que brilha só onde bate sol | `mu.poeira` (0 a 1,5) |
| Obturador de cinema | O cenário deixa rastro conforme a câmera anda; o personagem segue legível | vem de `rota` |
| Lente | Fundo e primeiro plano desfocam como em câmera de verdade | `c.abre`, `c.foco`, `c.fov` |
| Peso de câmera | Oscilação mínima de quem segura a câmera | `MAO` (0 tripé, 1 padrão) |
| Película | Claros que não estouram, sombra fria, luz quente, brilho e grão fino | `mu.pelicula`, `mu.grao` |
| Matéria | Parede ondulada e escorrida, reboco caído, madeira em tábuas, desbotada e suja de barro | `calR(cor, sujo)`, `mad(cor)` |

## Dirigir a luz

1. **Uma origem, vinda de lado ou de trás.** Sol de frente achata tudo. O sol de fora já vem baixo, da lateral (`mu.sol`).
2. **Claro e escuro no mesmo quadro.** Rosto na luz e fundo na sombra, ou o contrário. Se tudo está visível por igual, falta sombra.
3. **Hora do dia escolhida.** Manhã: sol baixo e ar frio. Meio-dia: só quando o calor é assunto. Fim de tarde: sol laranja, quase deitado. Noite: vela ou lampião e lua azulada na janela.
4. **Interior tem entrada de luz.** Janela, porta ou fresta que se vê ou se entende. Depois dela vêm a poeira e o desenho no chão.
5. **Preto existe.** Na Lagosta, 47 de 79 cenas saíram sem nenhum preto, e a imagem ficou creme. Baixe `mu.expo`, `mu.ambK` e `mu.enche` até a sombra fechar, e só então acenda o que importa.
6. **Névoa é tempero.** Se o contraste do fundo some, diminua `mu.ar`. No teste do modelo, .055 numa sala deixou tudo leitoso.

## Dirigir os objetos

- Modelo escaneado antes de forma montada em código. Para algo que falta, procure primeiro no Poly Haven.
- Nada novo em folha. Objeto de uso tem mancha, quina gasta e poeira. Nada alinhado com régua.
- Quina viva entrega o computador: use `cx` com canto arredondado ou `cx2`.
- Repetição entrega também: gire, varie a escala e troque a cor de cada barril, telha, planta.
- Algo se mexe no ambiente: pano, folha, fumaça, chama, bicho, sombra de árvore.

## Passagens dentro do mundo 3D

| Nome | O que se vê | Quando |
|---|---|---|
| `VULTO` | Alguém ou uma coluna passa colado na lente e esconde o corte; `dx` 1 ou -1 dá o lado | Trocar de lugar com elegância, chegada |
| `CLARAO` | A câmera pega o sol, estoura e volta no outro lugar | Reviravolta, passagem para o dia, ideia |
| `FOCO` | A imagem sai de foco e entra em foco no outro plano | Pensamento, dúvida, tempo que passa |
| `CHICOTE` | Virada rápida com rastro | Reação, mudança de lado |
| `ESCURO` | Mergulho em buraco, porta, saco | Entrar em outro mundo |
| `FUSAO` | Mistura curta | Uso raro |
| `CORTE` | Seco | Piada e resposta |

Nunca use efeito de editor: cortina, giro, estrela, deslizar de tela.

## Prova de realismo

Antes do rascunho, tire um quadro de cada lugar e responda olhando com zoom:

- De onde vem a luz? As sombras concordam?
- Existe preto de verdade e claro de verdade no quadro?
- Alguma superfície está lisa, limpa ou repetida demais?
- O fundo tem distância, ar e vida?
- Tirando o personagem, alguém acreditaria que é uma foto?

Um "não" se corrige no lugar, e não com mais desfoque ou grão por cima.
