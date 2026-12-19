# Ep. 10 · A Leiteira (Profissões que Sumiram)

## 1. Ângulo, variação e checagem

**Ângulo editorial:** a leiteira só sabia mesmo duas coisas, lavar e devolver, e a caixinha de hoje esqueceu as duas.

**Ficha de variação**

| Item | Ep. 10 | Comparado aos anteriores |
|---|---|---|
| Estrutura | E · Um dia de trabalho | Os eps 8 e 9 foram em formato de história com zombaria. Sem registro de estrutura para os eps 4, 5 e 7 |
| Gancho | Profissional começando o turno, com número (3 da madrugada, 25ª lavagem) | Não é zombaria nem pergunta |
| Herói | Mulher, a leiteira Zica, e o burro Pipoca | Sai do velho artesão (marceneiro) e da Lia/Cida |
| Rival | Nenhum (opcional na estrutura E). O contraste é a caixinha descartável | Sem incorporador nem empresa |
| Ameaça | Garrafa com trinca invisível | Não repete calor, prazo nem preço |
| Cenários | Laticínio de madrugada, rua de terra ao amanhecer, varanda, calçada de prédio, lixão | Novos |
| Abertura da revelação | "Era simples:" | Não usa "Sabe por quê?" |

**Verdade x invenção:** Zica, Pipoca, o padeiro, o menino e a casa 17 são inventados. É real que a garrafa de vidro retornável dura cerca de 25 reusos, que cavalos e burros de entrega decoravam a rota e paravam sozinhos, que se deixavam bilhetes nas garrafas vazias e que vidro trincado soa abafado ao toque. Também é real que a reciclagem da embalagem cartonada no Brasil ficou em 39,1%, o que deixa 61 de cada 100 fora.

**Fontes:** The Grocer (garrafa reusada em média cerca de 25 vezes; The Modern Milkman fala em 25 a 30) e Tetra Pak Brasil, fevereiro de 2024 (taxa de reciclagem de 39,1% em 2023, o dado mais recente publicado).

## 2. Roteiro (201 palavras, cerca de 68 s na voz a 1,2x, 1.043 caracteres)

1. Às 3 da madrugada, a leiteira Zica esfrega a mesma garrafa de vidro pela 25ª vez.
2. Ela confere 41 garrafas contra a luz do lampião, uma por uma, sem nenhuma pressa.
3. Lá fora, o burro Pipoca conhece a rota de cor e para sozinho em cada porta.
4. Na casa do padeiro, ele empaca no meio da rua e só anda depois de ganhar pão.
5. Zica troca a garrafa cheia pela vazia que já espera lavada no degrau de cada casa.
6. Um menino de pijama dispara atrás da carroça, abanando a garrafa que esqueceu de deixar.
7. Na casa 17, Zica pega uma vazia, olha contra o céu e franze a testa.
8. Ela bate a unha no vidro, encosta no ouvido e escuta um som abafado.
9. Era simples: vidro trincado não canta.
10. Cheia de leite, aquela trinca invisível estouraria a garrafa na mesa de alguém, no café.
11. Zica separa a garrafa num engradado próprio, porque até ela ainda vai virar vidro novo.
12. Hoje, a caixinha de leite é usada uma única vez e vai direto para o lixo.
13. No Brasil, de cada 100 caixinhas, 61 nunca chegam à reciclagem.
14. Se ontem fosse hoje, a caixinha de leite voltaria lavada para a sua porta.

Checado por código: frases de 11 a 17 palavras e punchline de 6, nenhum ano, nenhuma pergunta, números em algarismos. Humor nas frases 4 (burro chantagista) e 6 (menino de pijama).

## 3. Fichas dos personagens

| Personagem | Medidas da planta | Aparência fixa |
|---|---|---|
| Zica, leiteira | adulto, 1,62 m, raio 0,26 | Magra e ágil, lenço vermelho-tomate na cabeça (cabelo preso para trás, nunca no rosto), avental branco, botas de borracha. Objeto-assinatura: escova de cabo de madeira no bolso do avental |
| Pipoca, burro | 1,25 m, 0,55 x 1,8 m | Cinza com focinho branco, chapéu de palha com furos para as orelhas, sino de latão. Olhos sempre meio fechados |
| Padeiro | adulto, 1,75 m, raio 0,28 | Redondo, bigode, touca de farinha, braços enfarinhados, pão comprido debaixo do braço |
| Menino | criança, 1,22 m, raio 0,20 | Pijama listrado azul e branco, um pé de chinelo só, cabelo espetado |
| Vizinha da casa 17 | idosa, 1,55 m, raio 0,26 | Coque baixo atrás da cabeça, xale lilás, óculos na ponta do nariz |
| Homem de hoje | adulto, 1,78 m, raio 0,27 | Moletom cinza, fone no pescoço, olhar no celular |

## 4. Planta e validação

`planta.json` com 7 cenários e 20 cenas. Validador: **APROVADO**, 0 erros e 0 avisos. O storyboard de blocos foi revisado em duas rodadas. A primeira pegou 4 planos de detalhe com o corpo da personagem tapando o foco, e isso virou uma checagem nova no validador. A segunda rodada saiu limpa.

## 5. Plano cena a cena (68 s)

Luz: madrugada com lampião (frases 1 e 2), amanhecer azulado na rua (3 a 6), primeiro sol duro e lateral na virada (7 a 11), luz fria no hoje (12 e 13) e amanhecer dourado no fecho (14). O "noite no fecho" foi trocado de propósito, porque o turno começa de madrugada e o fecho é o dia raiando.

| # | Frase | Escala | Ação (uma só) | Câmera (início → fim, fov, intenção) | Luz e sobreposições | s | Texto na tela | Transição |
|---|---|---|---|---|---|---|---|---|
| 1 | 1 | aberto | Zica esfrega a garrafa no tanque, ao lado da pia | Diagonal lateral, push-in lento de 20 cm, 58°. Termina em "25ª" | Lampião quente, vapor em fios finos saindo do tanque | 3,3 | HUD "25ª LAVAGEM" no topo | abre |
| 2 | 1 | detalhe | Escova girando dentro do gargalo | Por cima do ombro, de lado, 40→38°, quase parada | Gotas brilhando no vidro | 2,9 | — | corte seco |
| 3 | 2 | médio | Ergue a garrafa contra o lampião | Contraplano diagonal, recuo de 20 cm, 50→48° | Contraluz no vidro, poeira no feixe | 3,5 | Placa "41" na parede | corte seco |
| 4 | 2 | detalhe | Gira a garrafa na frente da chama | Frontal estável, zoom lento 40→38° | Glow na chama refletida no vidro | 2,9 | — | match cut (círculo da chama vira o sol nascendo) |
| 5 | 3 | aberto | Zica caminha ao lado da carroça, Pipoca para sozinho | Frente da rua, push-in de 40 cm, 55° | Amanhecer azul, neblina baixa | 4,0 | — | corte seco |
| 6 | 4 | médio | Padeiro dá pão ao burro, Zica de braços cruzados | Lateral da frente do burro, push-in de 30 cm, 50° | Janela da padaria quente ao fundo | 3,7 | — | corte seco |
| 7 | 5 | médio | Pousa a cheia e pega a vazia no degrau | Pela calçada, recuo de 30 cm, 50° | Sombra longa da Zica no degrau | 3,3 | — | corte seco |
| 8 | 5 | detalhe | Mãos trocando as garrafas no degrau | Baixa, de lado, 40→38° | Orvalho na garrafa vazia | 2,8 | Bilhete visível dentro da vazia | corte seco |
| 9 | 6 | aberto | Menino corre de pijama com a garrafa erguida | Diagonal de trás, push-in leve, 50° | Poeira levantando dos pés | 3,7 | — | wipe (o menino empurra o quadro) |
| 10 | 7 | médio | Zica pega a vazia e franze a testa | Pela calçada, push-in de 30 cm, 46→45° | Primeiro sol duro de lado | 3,3 | Placa "17" na casa | corte seco |
| 11 | 8 | médio | Leva a garrafa ao ouvido | Contraplano pela calçada (180°), push-in de 20 cm, 48→47° | Sol duro, rosto meio iluminado | 3,1 | — | corte seco |
| 12 | 8 | detalhe | Unha batendo no vidro, na altura do peito | Frontal, 32→30°, respiração de câmera | Glow sutil no ponto do toque | 2,9 | "tic" no som, sem texto | corte seco |
| 13 | 9 | médio | Ergue a garrafa, séria | Diagonal, push-in de 20 cm, 48→47° | Contraluz revela a trinca brilhando | 3,3 | HUD com a onda sonora: "TIM" limpo x "tóc" abafado. Etiqueta "TRINCA" | glitch (único do episódio) |
| 14 | 10 | médio | Vizinha sentada na varanda serve o leite e a garrafa estoura | Diagonal da varanda, push-in leve, 56→55° | Sol da janela, respingo branco em câmera lenta | 3,5 | — | corte seco |
| 15 | 11 | médio | Zica leva a garrafa até a carroça | Pela calçada, push-in de 20 cm, 50° | Sol mais alto | 3,3 | — | corte seco |
| 16 | 11 | detalhe | Pousa a trincada no engradado separado | Por cima, de lado, 52→51° | Reflexo do sol nas garrafas | 2,9 | Etiqueta "VIRA VIDRO NOVO" | match cut (garrafa vira caixinha) |
| 17 | 12 | médio | Homem joga a caixinha na lixeira da calçada, no celular | Frontal da calçada, push-in de 15 cm, 60° | Luz fria de LED, sem sol | 3,3 | — | corte seco |
| 18 | 12 | detalhe | Mão soltando a caixinha na lixeira cheia | Por cima da lixeira, 50→49° | Lixeira transbordando caixinhas | 2,8 | — | corte seco |
| 19 | 13 | aberto | Pilha gigante de caixinhas no lixão | Recuo e subida lentos, 60° | Céu cinza, poeira | 4,0 | HUD "61 DE 100", split text no tempo da voz | corte seco |
| 20 | 14 | aberto | Rua da Zica com garrafas em todos os degraus | Recuo de drone subindo, 58°, velocidade dentro do limite | Amanhecer dourado, grão leve | 5,5 | — | fim |

**Mapa de câmera:** aberto, detalhe, médio, detalhe, aberto, médio, médio (eixo virado), detalhe, aberto, médio, médio (180°), detalhe, médio, médio (outro cenário), médio, detalhe, médio, detalhe, aberto, drone. Toda frase com ação narrada tem um plano de detalhe. Sem snap, sem whip e sem câmera na mão.

## 6. Pacote de postagem

**Títulos**
1. A garrafa que voltava 25 vezes pra sua porta (número) · **recomendado para o YouTube**
2. O burro que só trabalhava depois do pão (humor/mistério) · **recomendado para TikTok e Reels**
3. Vidro trincado não canta (mistério)

**Descrição**

Às 3 da madrugada, a leiteira Zica já está lavando a mesma garrafa de vidro pela vigésima quinta vez. O burro Pipoca sabe a rota de cor, para sozinho em cada porta e cobra pedágio em pão na casa do padeiro.

Na casa 17, uma garrafa vazia parece perfeita, mas a Zica bate a unha no vidro e escuta o que ninguém veria: uma trinca escondida que estouraria no café de alguém.

Hoje a caixinha de leite é usada uma vez e vai para o lixo, e a maioria nem chega à reciclagem. Se ontem fosse hoje...

Fontes: The Grocer (reúso médio de garrafas de leite retornáveis) e Tetra Pak Brasil, 2024 (taxa de reciclagem de embalagens cartonadas de 39,1% em 2023).

**Hashtags:** #ESeOntemFosseHoje #Shorts #ProfissoesQueSumiram #Leiteiro #Reciclagem #Sustentabilidade #Nostalgia #HistoriaDoBrasil #Curiosidades #Animacao

**Prompt de thumbnail:** 9:16 vertical, 3D cartoon style with thick ink outlines in a painted 3D world, warm golden dawn on the left versus cold blue fluorescent light on the right, a cheerful milkwoman with a tomato-red headscarf and white apron holding a glass milk bottle up to the sunrise, a grey donkey with a straw hat peeking from behind her, a messy pile of generic milk cartons on the cold side, short bold yellow text with black outline reading "25 VEZES", no logos, no real brands.

## 7. Antes de produzir

Narração: 1.043 caracteres na voz NAVARRO PRO (eleven_multilingual_v2, velocidade 1,2), o que dá cerca de 1.050 créditos da ElevenLabs. Confira no seu plano antes de gravar.

Ordem de produção: narração, depois a prova de quadros a 1 por segundo revisada, depois o render com `--concurrency=1` e por fim a checagem de piscada.
