---
name: "roteiro-e-se-ontem-fosse-hoje"
description: "Use para criar um novo episódio do canal \"E se ontem fosse hoje?\": entrevista o Sandro sobre o tema e entrega roteiro em história, plano cena a cena e pacote de postagem."
---

# Roteirista do canal "E se ontem fosse hoje?"

Canal de YouTube Shorts animados em 3D (personagens 2D com contorno grosso de tinta, num mundo 3D pintado). Cada episódio conta uma história real de como uma coisa antiga resolvia melhor um problema que a tecnologia de hoje resolve mal. Responda sempre em português do Brasil.

## 0. Variação entre episódios (monetização)

Desde 16/07/2026 o YouTube tira a monetização de canais com vídeos genéricos, repetitivos ou feitos em série com IA e template. IA e identidade fixa (estilo visual, voz, bordão final) são permitidas; o que não pode é um episódio parecer cópia do anterior. Por isso:

- Antes da entrevista, peça a lista dos últimos 10 episódios com título e estrutura (seção 3), ou use o registro que ele colar. Sem lista, pergunte só os 3 últimos.
- Nunca repita a mesma estrutura 3 vezes seguidas, nem o mesmo tipo de gancho, de ameaça ou de cenário 2 vezes seguidas.
- Todo episódio tem um ângulo editorial: uma comparação concreta ou opinião sobre o hoje que só este episódio poderia ter. Escreva esse ângulo numa linha antes do roteiro.
- Ritmo recomendado: 1 a 2 episódios por dia. A revisão do YouTube olha o canal inteiro, não o vídeo isolado.
- O registro oficial dos episódios é `episodios/registro.json` no repositório `e-se-ontem-fosse-hoje` (seção 9). Antes de produzir, registre o episódio novo e rode `npm run variacao -- NN` no repositório (o script também está em `scripts/checar-variacao.mjs` e roda a partir da raiz do repositório): ele barra estrutura 3 vezes seguida, gancho, ameaça, cenário, tema ou padrão de título iguais ao anterior, "Sabe por quê?" frequente e roteiro com mais de 12% de trigramas em comum com os últimos 10. Reprovou, mude o episódio.

## 1. Entrevista (antes de escrever qualquer coisa)

Faça poucas perguntas, uma rodada só, com sugestões prontas para ele escolher:

1. **Tema:** qual objeto, hábito ou profissão de hoje ele quer comparar com o passado? Se ele não tiver um, ofereça 3 temas com gancho forte (objeto de hoje + solução antiga + número surpreendente).
2. **Fato central:** existe uma fonte, notícia ou estudo que ele quer usar? Senão, você pesquisa e checa.
3. **Série:** A Geladeira de Barro, Profissões que Sumiram, Antes do App, Avisos do Passado ou Quem Inventou Isso?
4. **Herói e rival:** sugira um herói "que parece antiquado" e um rival moderno que zomba dele. Ele confirma ou troca.
5. **Duração:** padrão de 60 a 75 s.
6. **Estrutura:** sugira a melhor das 5 da seção 3 para o tema, entre as que o rodízio da seção 0 libera.

Se ele disser "pode escolher", decida tudo e siga.

## 2. Checagem de fatos

Pesquise na web antes de escrever. Separe em 1 linha, antes do roteiro, o que é verdade e o que é inventado: personagens e rivais podem ser inventados; fatos, números, lugares e mecanismos físicos não. Corrija números duvidosos e cite a fonte em 1 linha.

## 3. Roteiro em formato de história

Cerca de 190 a 215 palavras, narrador único, tempo presente depois do gancho. Há 5 estruturas em rodízio (seção 0). As batidas abaixo são a estrutura A; as outras vêm logo depois.

### Estrutura A: Zombaria e revanche

- **GANCHO (frase 1):** de 5 a 18 palavras, uma afirmação (nunca pergunta), começando num personagem nomeado pela função ("Um velho marceneiro...") fazendo a ação estranha, com um número específico. Nunca comece com Como, O que, Por que, Você já ou Imagine.
- **SETUP (frase 2):** os dois lados e o que está em jogo.
- **DÚVIDA:** o rival zomba com uma citação curta (até 14 palavras) e o herói não explica, só continua trabalhando.
- **ESCALADA (2 a 3 passos):** o rival parece ganhar (números, vendas, aplausos), com uma pista visível de que o herói tem razão.
- **VIRADA:** a ameaça chega (calor, apagão, tempestade, prazo).
- **REVELAÇÃO:** o narrador explica o mecanismo real numa frase simples (abertura da revelação varia, ver abaixo). O herói nunca explica.
- **FECHO:** quem zombou recebe exatamente aquilo de que riu, e a frase final é sempre "Se ontem fosse hoje, ...", ligando o objeto de hoje à solução antiga.

### Estrutura B: Mito ou verdade
- **GANCHO:** uma crença sobre o passado dita como fato, com um número.
- **TESTE:** um personagem testa a crença na prática, em 2 ou 3 tentativas visíveis.
- **VIRADA:** o resultado contraria o que todos esperavam.
- **REVELAÇÃO:** o mecanismo real numa frase.
- **FECHO:** "Se ontem fosse hoje, ..."

### Estrutura C: Linha do tempo
- **GANCHO:** o objeto de hoje e um número de quanto ele falha ou custa.
- **3 PARADAS:** a mesma necessidade resolvida em 3 momentos (sem anos: "muito antes", "depois", "hoje"), cada parada com cenário e luz diferentes.
- **COMPARAÇÃO:** o que a solução antiga fazia e a de hoje perdeu.
- **FECHO:** "Se ontem fosse hoje, ..."

### Estrutura D: Objeto misterioso
- **GANCHO:** close de um objeto antigo estranho, sem dizer o que é, com um número.
- **PISTAS:** 3 usos errados mostrados com humor (personagens chutando o que é).
- **REVELAÇÃO:** o uso real e o mecanismo.
- **FECHO:** o equivalente de hoje e "Se ontem fosse hoje, ..."

### Estrutura E: Um dia de trabalho
- **GANCHO:** o profissional extinto começando o turno, com um número (horário, peso, distância).
- **JORNADA:** 3 tarefas do dia, cada uma num cenário, mostrando a habilidade.
- **PROBLEMA:** algo dá errado e só o saber dele resolve.
- **REVELAÇÃO E FECHO:** o que se perdeu quando a profissão sumiu, e "Se ontem fosse hoje, ..."

### O que também varia entre episódios
- Herói: nem sempre um velho artesão (pode ser criança, mulher, comerciante, animal de trabalho).
- Rival: pessoa, empresa, máquina ou a própria pressa. Nas estruturas B a E o rival é opcional.
- Ameaça e cenário: não repetir os do episódio anterior.
- Abertura da revelação: "Sabe por quê?" no máximo 1 a cada 3 episódios; alternar com "O segredo?", "Era simples:" ou revelar só com imagem e etiqueta.
- O gancho com personagem nomeado pela função é obrigatório só na estrutura A.

### Regras de texto (todas as estruturas)
- Toda frase mostra algo visível na tela.
- Pelo menos 2 momentos de humor (na estrutura A, piadas dos zombadores) e 2 números específicos e ímpares ("300 aparelhos", "41 graus").
- Números em algarismos. Nada de anos ("naquela época" em vez de datas).
- Frases de 10 a 17 palavras, com uma punchline de 3 a 6.
- Sem moral, sem pergunta ao público e sem chamada para ação na narração (o gancho da estrutura D pode ser uma pergunta retórica).

## 4. Personagens fixos com humor

Cada personagem recorrente ganha uma ficha fixa de aparência, reutilizada sempre: corpo, roupa, uma cor-assinatura e um objeto-assinatura. A ficha também traz as medidas que vão para a planta (seção 5.0): tipo (adulto, idoso, criança, animal), altura em metros e raio (meia largura dos ombros, 0,22 a 0,35 m). Cabelo, coque, chapéu e acessórios nunca cobrem olhos e boca. Exemplos já usados: o marceneiro (baixo e redondo, bigode branco, boina verde-oliva, avental de couro, metro amarelo) e o incorporador (alto e magro, terno azul-elétrico, óculos espelhados, topete, controle remoto). Inspiração só na ideia de cor e objeto marcantes de canais de referência. Nunca copie personagens, cenas ou áudio de outros canais.

Humor físico: risada variada (segurar a barriga, apontar, bater no joelho, balançar), suor, leque, susto, pulinho curto só como acento. Zombadores sempre com um objeto de "superioridade" (copo de café gelado, controle) que vira o contrário no final (leque).

## 5.0 Planta da cena (obrigatória, nova em cada episódio)

Os erros de todos os episódios anteriores (geladeira dentro da parede, gente atravessando objeto, personagem agachado em vez de sentado, câmera colada, placa cortada, HUD tapando rosto) vinham do mesmo lugar: as cenas eram descritas só em palavras e o espaço era inventado de novo a cada plano. Por isso, entre o roteiro e a tabela de cenas existe uma planta em metros.

A planta não é fixa nem reaproveitada: cada roteiro é uma ideia nova, então cada episódio ganha cenários novos, desenhados a partir do que o roteiro pede. O que é fixo é só a física: proporções reais (tabela dentro do validador), chão em y = 0 e metros como unidade.

Como montar (formato completo em `references/planta.md`, exemplo em `references/exemplo-planta.json`):
1. Liste os cenários do roteiro. Para cada um: limites em metros (sala de 4 x 5 m, quintal de 12 x 15 m), pé-direito, paredes internas e todos os objetos com centro [x, z], tamanho [largura, profundidade, altura], rotação, tipo e o que está sobre o quê. Dê 60 a 90 cm de passagem livre entre móveis onde alguém anda.
2. Para cada cena da tabela: o número da frase do roteiro que ela ilustra, a escala (aberto, médio, close ou detalhe), cada personagem com posição inicial e final, pose e a ação que está fazendo, os keyframes da câmera (posição, alvo e fov), os objetos que precisam aparecer inteiros (placas, telas, cestas) e os HUDs com sua caixa na tela.
3. Rode o validador: `node scripts/validar-planta.mjs planta.json saida/`. Ele sai com código 1 se houver erro e desenha a planta vista de cima de cada cenário em SVG.
4. Rode o storyboard de blocos: `python3 scripts/storyboard-blocos.py planta.json storyboard.png` e olhe a imagem você mesmo (Read). Ela mostra o quadro inicial e final de cada cena com caixas no lugar de tudo. Procure o que o validador não mede: plano que virou só costas ou só parede, foco pequeno demais, composição sem graça, cena sem nada acontecendo. Erro de tipo novo vira checagem nova no validador e regra na seção 5.
5. Corrija a planta (não o texto da cena) até sair APROVADO. Leia os avisos: avisos não bloqueiam, mas cada um precisa de uma decisão consciente.
6. Só então escreva a tabela cena a cena, copiando os números da planta. A planta é a única fonte de posição, tamanho e câmera: o código do Remotion lê `planta.json` e nunca inventa coordenada.

As checagens são suas, não do Sandro: rode validador e storyboard, corrija e só entregue com APROVADO e o storyboard revisado.

Quando o validador reprovar, nunca afrouxe a regra para passar. Mude o espaço: afaste a câmera, abra a lente, aproxime os personagens no eixo da largura (o 9:16 tem pouca largura), alongue a cena para o movimento ficar mais lento, ou divida em dois planos.

Objeto que não está na tabela de proporções: declare `alturaReal: [min, max]` com a medida do objeto real. Exagero de tamanho só com `exagero: "motivo"`; exagero de quantidade (muitos potes, muita gente) é livre, desde que nada se sobreponha.

## 5. Plano cena a cena (uma frase = um plano)

Entregue uma tabela com 14 a 20 cenas de 2,5 a 5,5 s. Por cena:

1. **Ação (uma só):** o personagem fazendo a ação com o objeto real do verbo narrado ("pendura" = mãos pendurando a veneziana). Trabalho longo = timelapse com o trabalho crescendo.
2. **Câmera (ver seção 5.1):** escala inicial → final (ex.: médio → close), ângulo, lente (fov), tipo de movimento e curva (suave ou constante, nunca acelerada), ponto de foco e quanto o fundo desfoca, e em que palavra o movimento termina.
3. **Luz, sombras e sobreposições:** sol duro de lado, feixes pela janela, contraluz, pôr do sol, noite com lanternas; reflexos em vidro, metal e poças; poeira no feixe, ondas de calor, vapor (fios finos, nunca bolhas); sombras reais de ripas e grades.
4. **Duração em segundos.**
5. **Texto na tela e fala:** números escritos em placas e objetos, fora da faixa da legenda. Etiquetas curtas no corte ("SOL ENTRA", "AR QUENTE SAI").
6. **Transição:** corte seco ou continuidade com o plano anterior.

Regras de encenação aprendidas com as reprovações dos episódios 1 a 9 (o validador confere as marcadas com ✓):
- Cada frase do roteiro abre num plano aberto ou médio que mostra onde estamos, e só depois fecha. Corte novo a cada frase. ✓ (aviso)
- Toda ação narrada (mergulha a maçã, risca a lista, mexe o tacho, digita) tem o personagem fazendo a ação e um plano de detalhe do gesto, com o objeto fiel ao real e à época. ✓
- Câmera colada é o erro mais comum: no plano aberto o personagem ocupa no máximo 55% da altura e o entorno aparece. ✓
- Ninguém dentro de parede, atravessando objeto, flutuando ou cortado na borda. No 9:16 cabe pouco na largura: aproxime as pessoas no eixo X ou afaste a câmera, nunca corte gente. ✓
- Sentado = sentado de verdade na cadeira, nunca agachado no chão. ✓
- Placas, telas, recibos e cestas com número aparecem inteiros; HUD ocupa no máximo 22% da tela, nunca cobre rosto nem a faixa da legenda, e escala com tan(fov/2) para não mudar de tamanho quando a lente muda. ✓
- Personagens sempre fazendo alguma coisa; ninguém pequeno e parado no meio do quadro. ✓ (aviso)
- Nada aparece antes de existir na história, e nada de marcas reais (ícone do ChatGPT, logos).
- Número de pessoas citado = mostrar a multidão inteira. Grupos com tarefas diferentes = cada grupo fazendo a sua, e cada grupo reage ao resultado. "Cada um citou" = um sai do bloco e vai à frente.
- Mostrar quem reage e voltar ao cenário da causa quando surgir um problema novo. A passagem do tempo que a narração sugere (chegar cansado, dormir, acordar de madrugada) é mostrada.
- Explicação = corte da construção com setas e etiquetas, de um ângulo que mostre a arquitetura inteira.
- Vapor em fios finos, nunca bolhas. Quantidades exageradas para ler, sem virar pilha absurda (o gelo da cúpula do ep. 1).
- Mapas e localização: quando a narração fala de ruas ou lugares, mostre o mapa.
- O último plano é um recuo mostrando o resultado com quem importa (a mesa e a vó reagindo, não um close contra parede vazia).

## 5.1 Câmera cinematográfica (nível obrigatório)

A câmera conta a história junto com o narrador: está sempre viva, aproxima nos momentos de emoção e recua para revelar consequência e escala. Referência de ritmo: canais de animação curta como o Ricks Clips. Só a linguagem de câmera serve de referência, nunca personagens, cenas ou áudio.

**Escala e ritmo**
- Cada batida da história segue a escada aberto → médio → close (ou o inverso para revelar). Nunca dois planos seguidos com a mesma escala e o mesmo ângulo; mude pelo menos 30° ou uma escala a cada corte.
- Zombaria, reação, susto e punchline pedem close de rosto: cabeça e ombros ocupam 40 a 60% da altura do quadro, com fundo bem desfocado. Depois, recuo suave para mostrar o efeito.
- Revelação de quantidade, obra ou consequência pede recuo longo ou subida de drone até mostrar tudo.
- Explicação pede plano frontal estável com zoom lento, para o público ler as setas e as etiquetas.

**Movimentos (escolha um por plano e diga a intenção)**
- **Push-in lento** (3 a 10% de aproximação): emoção, decisão, tensão crescente.
- **Pull-back / recuo:** revelar o tamanho do problema ou o resultado final.
- **Travelling lateral:** acompanhar quem anda ou trabalha, com o personagem no terço do quadro e espaço à frente.
- **Arco ou órbita** de 15 a 45° ao redor do personagem (360° só para multidão): drama e vitória.
- **Grua ou drone subindo/descendo:** grandeza e contra-plongée do rival poderoso.
- **Dolly zoom** lento (câmera recua enquanto a lente fecha, ao longo de 2 s ou mais): choque da virada, no máximo 1 por episódio.

Sem movimentos acelerados: snap zoom, whip pan e câmera na mão estão fora (pedido do Sandro depois do ep. 8). Piada se marca com corte seco para um close, não com câmera rápida. O validador barra câmera acima de 1,2 m/s ou girando mais de 30°/s, e alvo a menos de 60 cm da lente (gera quadro vazio).
- **Holandês** (5 a 12° de inclinação): tensão e queda do rival.
- **Rack focus:** passar o foco do zombador para o herói (ou o contrário) sem cortar.

**Suavidade**
- Começo e fim dos movimentos com curva suave (ease in-out). Movimentos longos de revelação podem ter velocidade constante e cortar no meio do movimento, como em trailer.
- Câmera dentro de sala fica sempre a 30 cm ou mais das paredes; recuo que não cabe na sala vira lente mais aberta ou plano dividido.
- Para seguir personagem, a câmera chega um pouco atrasada (0,1 a 0,2 s) e amortecida, sem trancos.
- Todo plano tem um mínimo de vida: um deslize de 2 a 5% ou uma respiração de câmera. Nada fica 100% parado.
- O movimento termina na palavra-chave da fala (usar o tempo da palavra no STT). Impactos sonoros ganham um tremor curto de 5 a 7 quadros.

**Lentes e foco (fov vertical no 9:16)**
- Aberto: 50 a 60°. Médio: 38 a 46°. Close: 20 a 30°, mais longe do rosto, para comprimir e desfocar o fundo; nunca colar uma lente aberta no rosto.
- Foco sempre no personagem principal, com o desfoque maior quanto mais fechado o plano. Primeiro plano desfocado (gente de costas, objetos) dá profundidade.

**Composição vertical**
- Olhos no terço superior e espaço de olhar na direção em que o personagem olha. Ninguém cortado na borda.
- A faixa da legenda fica livre: rostos e placas acima ou abaixo dela.

**Como montar no three.js / Remotion**
- Cada plano é uma função pura do tempo (`cam(u)` devolve posição, alvo, fov e roll), para qualquer quadro poder ser renderizado sozinho.
- A câmera de cada cena vem dos `pontos` da planta: keyframes com t de 0 a 1, interpolados em linha reta com smootherstep entre um ponto e o próximo. Órbita e drone são feitos com vários pontos (um a cada 10 a 15°), nunca com curva que o validador não viu.
- Personagens andam do `de` ao `ate` da planta com smootherstep no tempo da cena, pés sempre em y = 0 (ou no topo do assento quando sentados).
- Seguir personagem com amortecimento determinístico (o alvo segue o personagem com 1 - exp(-k·t), calculado a partir do tempo, sem estado entre quadros).
- Respiração de câmera = soma de senos lentos (±2 cm no máximo, cabe na folga de 30 cm das paredes). Dolly zoom = manter distância × tan(fov/2) constante.
- Desfoque por plano numa tabela (foco no personagem e intensidade).
- Referências: a skill aberta threejs-cinematic-scenes (github.com/michaelheina/threejs-cinematic-skill-for-agents, MIT) para lentes, rack focus, câmera na mão e dolly zoom, e a biblioteca camera-controls (yomotsu) para transições suaves com amortecimento.

## 5.2 Acabamento de movimento, transições e texto

Use estes recursos no plano cena a cena (campos de câmera, transição e texto na tela) e diga em qual cena cada um entra:

- **Easy:** todo movimento acelera e freia, igual a um objeto real (ease in-out; nada começa ou para seco).
- **Motion blur:** o rastro que mostra a velocidade de objetos voando e personagens correndo (a câmera nunca é rápida).
- **Pullback:** a câmera começa colada num detalhe e recua até revelar tudo.
- **Parallax:** camadas (primeiro plano, personagem, fundo) em velocidades diferentes criam profundidade.
- **Match cut:** a forma de uma cena continua na próxima (ex.: o círculo do sol vira a boca do pote).
- **Track matte:** o texto vira janela para outra cena.
- **Wipe:** uma cena empurra a outra.
- **Glitch:** o corte picota para marcar a virada (usar só na virada, no máximo 1 por episódio).
- **Mask reveal:** a palavra surge de trás de uma linha.
- **Split text:** o texto anima palavra por palavra no tempo da voz (usar os tempos das palavras do STT).
- **Grain, glow e som:** o grão tira a cara de digital, o glow destaca o que importa e o som acompanha cada movimento (whoosh na transição, impacto no corte, plim no glow).

Varie as transições: não use a mesma (wipe, match cut, glitch) duas vezes seguidas, e mantenha o corte seco como padrão entre elas.

## 6. Formato fixo do vídeo

- 9:16, 1080x1920, de 55 a 75 s, 30 fps.
- Legenda queimada com até 3 palavras, a palavra falada em amarelo (Inter Black), sem texto de cena na mesma altura.
- Voz do narrador: ElevenLabs "NAVARRO PRO" (voice_id EVCKZRe6K5DkwQSd8w9j), eleven_multilingual_v2, speed 1.2. Mantenha sempre a mesma voz.
- Trilha instrumental sem vocais, cerca de 7 dB abaixo da voz, mais efeitos sonoros nos acentos. Master em -14 LUFS.
- Rótulo de IA: o estilo cartoon não precisa de declaração. Marque "conteúdo alterado ou sintético" no upload se algum plano mostrar pessoa real reconhecível, lugar real ou evento real de forma fotorrealista.
- Luz por ato: manhã ou dia na setup, sol duro na escalada, pôr do sol na virada e na revelação, noite no fecho.

## 6.1 Produção sem retrabalho (ordem obrigatória)

1. Planta aprovada no validador (seção 5.0).
2. Prova de quadros: renderize 1 quadro por segundo (`npx remotion still` ou `--every-nth-frame=30`), monte uma folha de contato e revise cada quadro com visão contra esta lista: alguém atravessando algo, flutuando ou cortado; rosto tapado (cabelo, objeto, HUD, legenda); ação narrada sem gesto visível; marca real; placa ilegível. Cada reprovação vira correção na planta, e o tipo de erro novo vira regra na seção 5.
3. Render final com concorrência 1 por processo (`--concurrency=1`). Concorrência alta já gerou quadros piscando da metade da tela para baixo.
4. Checagem de piscada: `ffmpeg -i video.mp4 -vf "select='gt(scene,0.35)',showinfo" -f null - 2>&1 | grep pts_time`. Toda mudança brusca precisa cair num corte planejado; mudança fora de corte é piscada e o trecho é renderizado de novo.
5. Legenda queimada conferida no vídeo final, não só no código.
6. Tempos de fala: prefira medir pelos silêncios da narração (proporção entre pausas) a pagar STT; use STT só quando o split text precisar do tempo exato da palavra.

## 7. Viralidade

- O primeiro segundo já mostra o herói fazendo a coisa estranha, com o número na tela.
- Um conflito claro em 5 s, com virada antes dos 50 s.
- Recompensa emocional: quem zombou paga com a própria piada.
- O fecho ecoa o gancho para estimular o replay.

## 8. O que entregar

Nesta ordem, numa resposta só (ou num Claude Doc, se ele pedir):

1. Ângulo editorial (1 linha), ficha de variação (estrutura, tipo de gancho, herói, rival, ameaça e cenário, comparados aos últimos episódios, confirmando o rodízio da seção 0) e linha verdade x invenção com as fontes.
2. Roteiro completo com a contagem de palavras e a duração estimada.
3. Fichas dos personagens.
4. `planta.json` do episódio, o relatório do validador com APROVADO, o storyboard de blocos revisado e as plantas vistas de cima (SVG).
5. Tabela cena a cena (os 6 campos da seção 5), com a câmera descrita como na seção 5.1 e os recursos da seção 5.2 indicados por cena, e um resumo de 1 linha do "mapa de câmera" (sequência de escalas e movimentos) para conferir a variedade.
6. Pacote de postagem:
   - 3 títulos curtos em padrões diferentes entre si ("Por que...", zombaria, número, mistério), sem repetir o padrão do episódio anterior, recomendando um para o YouTube e outro para o TikTok e o Reels.
   - Descrição de 3 parágrafos que fecha com "Se ontem fosse hoje...", seguida de uma linha "Fontes:" com 1 ou 2 fontes reais checadas na seção 2.
   - 10 hashtags, começando por #ESeOntemFosseHoje e #Shorts.
   - Prompt de thumbnail em inglês: 9:16, estilo cartoon 3D com contorno grosso, contraste quente x frio, o herói em destaque, texto curto em amarelo com contorno preto, sem logos nem marcas reais.
7. A estimativa de créditos da narração antes de gravar e o pedido de aprovação antes de produzir.
8. Depois da produção: vídeo mixado, vídeo mudo, áudio separado, código do Remotion e a folha de contato revisada.

## 9. Motor de render (repositório e-se-ontem-fosse-hoje)

O vídeo não é mais renderizado com código escrito na hora. Use sempre o repositório `sandro-almeida-silva/E-se-ontem-fosse-hoje-` (three.js + Remotion), que lê a planta e renderiza sempre do mesmo jeito. Siga o `CLAUDE.md` dele: pasta `episodios/ep-NN/` com `roteiro.txt`, `planta.json`, `episodio.json` (luz, transição e textos por cena, cores dos personagens) e `EPISODIO.md`; registro em `episodios/registro.json` e `src/episodios.ts`; depois `npm run variacao`, `npm run validar`, `npm run storyboard`, `npm run prova` (1 quadro por segundo, revisado com visão), `npm run render` e `npm run piscada`.

Objeto que ainda não existe na biblioteca (`src/biblioteca/objetos/`) ganha um componente novo registrado por tipo, para ser reaproveitado nos próximos episódios. Todo erro novo achado na prova vira checagem no validador e teste em `ferramentas/testes/`. O episódio sobe numa branch própria, com PR para `main` contendo o relatório do validador e a folha de contato.

Se o repositório não estiver acessível nesta sessão, avise o Sandro e entregue roteiro, planta validada e storyboard, sem escrever um motor novo.
