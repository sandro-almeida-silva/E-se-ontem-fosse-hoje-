# Biblioteca visual: E se ontem fosse hoje?

Visual aprovado em 23/12/2026. A imagem de referência é `visual/aprovado.png`; todos os itens juntos estão em `visual/catalogo.png`.

## Regras do visual aprovado

| Regra | Valor |
|---|---|
| Formato | 1080×1920 |
| Cor do traço | `#2B1A26` (vinho escuro, nunca preto puro) |
| Contorno da cabeça | 19 a 22 px, de 5 a 6% da largura da cabeça |
| Contorno de objeto principal | 13 a 14 px |
| Contorno de objeto de fundo | 4 a 6 px |
| Luz | Vem da janela; sombra em lua do lado oposto e borda quente do lado da luz |
| Luz média / contraste (0–255) | 104 / 62 |
| Saturação média | 44% |
| Área quente / fria | 73% / 8% |
| Fundo | Desfoque de 2,2 px; personagens e mesa nítidos |
| Legenda | Arial Black, 92 px, linha de base em y = 1498; palavra falada em `#FFD84A` |

Paleta: `#3A2327` 29%, `#754436` 22%, `#BF7953` 15%, `#EDC48D` 12%, `#4C4D7F` 7%, `#90828F` 7%, `#E2DDDC` 5%, `#DEA43B` 4%.

## Arquivos

| Pasta | Conteúdo |
|---|---|
| `personagens/` | `dona_nena`, `vendedor` (pose da cena aprovada); `dona_nena_completa`, `vendedor_completo` (corpo inteiro, frente e 3/4, com expressões); `membros` e `vista`, comuns aos dois |
| `personagens/rosto/` | Peças do rosto: `olho`, `sobrancelha`, `boca`, `extras` (gota, bochecha, marca de raiva), mais `expressoes` e `bounce` |
| `fichas/` | Ficha em PNG e vídeo das expressões de cada personagem |
| `objetos/` | `filtro_barro`, `caneca_esmaltada`, `purificador`, `tomada`, `fio_eletrico`, `toalhinha_croche`, `mesa`, `gaveta`, `panela`, `pote_vidro`, `caneca_louca`, `frigideira_cobre`, `varao`, `prateleira` |
| `cenario/` | `parede_reboco`, `tijolo_aparente`, `azulejos`, `vigas_teto`, `janela`, `paisagem_sitio`, `luz`, `legenda` |
| `nucleo/` | `desenho` (traço, sombra, tela), `materiais` (madeira), `texto` |
| `cenas/` | `cozinha_agua_fresca`, a cena aprovada |
| `catalogo/` | Um PNG com fundo transparente por item (menos `luz`, que só existe sobre uma cena, e `paisagem_sitio`, que aparece na janela) |

## Como usar

Uma cena nova é um arquivo em `cenas/` que inclui `../biblioteca.h`. Copie `cozinha_agua_fresca.cpp` como ponto de partida.

- **Posição:** sempre em pixels da imagem final. O comentário no topo de cada arquivo diz qual ponto do item cai em (x, y).
- **Escala:** itens que recebem `Pos` aceitam um terceiro valor. `donaNena({262, 1308, 0.5})` desenha com metade do tamanho, com traço proporcional.
- **Ordem:** o que é desenhado depois fica na frente. Corpo, mesa, objetos e só então os braços.
- **Mão:** `donaNenaBraco(pos, {dx, dy})` move a mão a partir da pose aprovada. Funciona bem até cerca de 40 px; acima disso o cotovelo dobra de forma estranha.
- **Objeto na mão do vendedor:** desenhe entre `vendedorBraco` e `vendedorMao`.

### Expressões e bounce

São 14, nesta ordem: neutro, feliz, bravo, assustado, triste, desconfiado, gargalhada, debochado, surpreso, pensativo, orgulhoso, envergonhado, cansado, desesperado.

```cpp
const auto& ex = expressoes();
donaNenaCompleta({540, 1700, 0.8}, 0, {ex[1].e});                  // frente, feliz
vendedorCompleto({540, 1700, 0.8}, 1, troca(ex[1].e, ex[2].e, t));  // 3/4, de feliz para bravo
```

- **Vista:** o segundo valor é 0 para frente e 1 para três quartos. Dona Nena olha para a direita e o vendedor para a esquerda.
- **Tempo:** `t` é o tempo em segundos desde a troca. A troca se acomoda em cerca de 0,6 s.
- **Bounce:** olhos primeiro, sobrancelhas 1 quadro depois, boca 2, gotas e bochechas 3. O movimento passa do alvo em cerca de 30% e volta. Força e velocidade ficam em `MOLA_FREIO` e `MOLA_FREQ`, em `rosto/bounce.h`.
- **Expressão nova:** acrescente uma linha na tabela de `rosto/expressoes.h`. Dá para combinar o olho de uma com a boca de outra.

Refazer fichas e vídeos (leva cerca de 2 minutos):

```powershell
powershell -ExecutionPolicy Bypass -File C:\videos\biblioteca\compilar.ps1 -Fichas
```

### Compilar

Compilar a cena aprovada e conferir se continua idêntica:

```powershell
powershell -ExecutionPolicy Bypass -File C:\videos\biblioteca\compilar.ps1
```

Compilar outra cena de `cenas/` (o resultado vai para `saida/`):

```powershell
powershell -ExecutionPolicy Bypass -File C:\videos\biblioteca\compilar.ps1 -Cena nome_da_cena
```

Refazer o catálogo:

```powershell
powershell -ExecutionPolicy Bypass -File C:\videos\biblioteca\compilar.ps1 -Catalogo
```

## Limites

- `dona_nena` e `vendedor` têm uma só pose e um só rosto, para ficar atrás da mesa. Use as versões completas nas cenas novas.
- Em `vendedor_completo` e `dona_nena_completa`, os braços ficam parados ao lado do corpo, e o corpo muda pouco entre frente e três quartos.
- `parede_reboco` e `vigas_teto` têm posição fixa.
- `legenda` depende da fonte Arial Black do Windows.

## Câmera contínua

`nucleo/camera.h` move a câmera sem parar, segundo o [guia de movimento](https://paullabs.github.io/historias-em-codigo/movimento.md).

- `Trilha`: começa num valor, tem uma deriva lenta e soma vários movimentos. Cada movimento informa o segundo em que **chega**, quanto dura e quanto anda.
- `TrilhaCamera`: trilhas de x, y e zoom. `cabe` confere se a imagem não mostra nada fora da cena. `continuidade` compara a menor velocidade entre dois picos com o menor pico: fica bom entre 0,10 e 0,85.
- `Camera c(quadro, prof)`: tudo o que for desenhado enquanto `c` existir segue a câmera. `prof` 1 é o plano dos personagens; valores menores andam menos e dão profundidade.
- A câmera chega na palavra importante e nunca fica quase parada por mais de 1 segundo.

## Proporção do corpo

Vale para todo personagem, atual ou novo. `personagens/proporcao.h` mede o corpo pela altura entre o queixo (0%) e o chão (100%) e diz onde cada roupa termina:

| Roupa | Mínimo | Ideal | Máximo |
|---|---|---|---|
| Camisa por dentro da calça | 40% | 43% | 46% |
| Camisa ou blusa solta | 46% | 50% | 53% |
| Farda | 52% | 55% | 58% |
| Casaco | 54% | 58% | 61% |
| Vestido | 68% | 80% | 86% |

Cintura em 43%, mão em repouso em 51,5% e gancho da calça em 60%.

Personagem novo declara um `Corpo{queixo, chao, roupa}` e tira dele a barra (`yBarra`), a cintura, a mão e o gancho. O `static_assert(CORPO.proporcional())` impede compilar uma roupa fora da faixa. Os personagens de `pessoa.h` já usam o ideal de cada roupa.

`compilar.ps1 -Elenco` desenha todos lado a lado, com a porcentagem de cada um, em `fichas/elenco.png`.

## Ângulos e caminhada

- `personagens/caminhada.h`: passo em 3D simples (pernas, joelhos, pés e braços), visto de qualquer ângulo. Serve para qualquer personagem com `Corpo`; as medidas ficam em `Medida`.
- Ordem dos braços: quem decide é o ombro (`bracoAtras`), nunca a mão. De lado e em três quartos, o braço do lado de lá fica sempre atrás do tronco; de frente e de costas, os dois ficam por fora. Assim nenhum braço parece atravessar o corpo.
- `personagens/vendedor_vistas.h`: `vendedorVista(pos, graus, pose, fase, anda)`. 0 é de frente, 90 de lado, 180 de costas, e de 180 a 360 é o espelho. `fase` 1 é um ciclo de dois passos; `anda` 0 fica parado. Por enquanto só o vendedor tem lado e costas.
- `compilar.ps1 -Angulos` refaz `fichas/vendedor_angulos.png`. O vídeo sai de `ferramentas/video.ps1 -Cena caminhada -Inteiro`.
- Ombros: o braço nasce na ponta do ombro (`Medida::ombroAbre`), sem contorno entre a manga e o tronco. O braço afina do ombro para o punho.
- Contorno: `traco` em `nucleo/desenho.h`. 1 é o do quadro aprovado; `vendedorVista` usa .5, mais fino.

## Guarda-roupa

- `personagens/roupas.h`: a estrutura `Figurino` escolhe tudo. Peças: camiseta, polo, camisa, jaqueta, moletom, blazer e colete. Estampas: liso, listras, risca, xadrez, floral e faixa. Calças: jeans, social, bermuda e jogger. Calçados: tênis, social, bota e chinelo.
- Acessórios: relógio, pulseiras, corrente, crachá, gravata, óculos, boné, mochila e fone. Nenhum cobre olhos ou boca.
- Todo detalhe é posto na superfície do corpo, por ângulo e altura, e por isso gira junto com ele. Barra, gravata, cordões e abas da jaqueta balançam com o passo.
- `personagens/maos_pes.h`: mãos em 3D; calçados com sola, cadarço e a sola visível quando o pé sobe.
- `personagens/guarda_roupa.h`: 12 trajes prontos. Para criar outro, copie uma linha e troque peças, cores e acessórios. `compilar.ps1 -Roupas` refaz `fichas/guarda_roupa.png`.

## Mãos e gestos

A cena escolhe o que cada mão faz; a mão nunca é desenhada solta. `personagens/gestos.h` define o braço, o giro do punho e a dobra de cada dedo.

- Gestos: `LIVRE` (andando ou parado), `SEGURAR` (copo), `SACOLA`, `NO_CELULAR`, `TCHAU`, `APONTAR`, `JOINHA` e `OFERECER`.
- Uso: `Maos m; m.direita.tipo = TCHAU; m.direita.quanto = sm(.5, 1, t); m.direita.t = t;` e passar `m` no fim de `vendedorVista`. `quanto` leva o braço da caminhada ao gesto sem salto. Use pelo menos meio segundo. Direita e esquerda são as da pessoa, mesmo nos ângulos espelhados.
- Mão solta: a palma olha para a coxa e o polegar fica na frente, do lado do corpo. Nunca palma para fora nem polegar para fora.
- Limites humanos: o punho gira de -90 a +90 graus, os dedos só dobram para a palma e o cotovelo só dobra para a frente.
- Trava `gestoSeguro`: dedo do meio sozinho, chifre e o gesto de OK (ofensivo no Brasil) não compilam. Todo gesto novo entra na tabela `DEDOS`, e a trava confere na hora.
- `compilar.ps1 -Maos` confere a anatomia em todas as fases do passo e refaz `fichas/maos.png`.

## Mundo em escala real

- `nucleo/mundo.h`: cenário em metros, com câmera de verdade. A pessoa tem 1,75 m e 1 m vale 785 unidades do desenho. O horizonte fica na altura da câmera (1,45 m), e quem é mais alto que ela sempre passa do horizonte.
- Regra: casa, árvore e poste nunca são menores que a pessoa. Casa de 3,7 a 12,6 m, árvore de 6 a 7 m, poste de 8 m, carro de 1,45 m de altura.
- Um sol só (`Mundo::sol`). Pessoa, árvores, postes, carros, casas, toldos e janelas usam a mesma direção de luz. As sombras do chão são juntadas e pintadas uma vez, para não escurecer em dobro.
- `cenario/rua_real.h`: rua de bairro com `objetos/casa.h`, `arvore.h`, `poste.h` e `carro.h`. `compilar.ps1 -Escala` confere tamanhos e ângulo das sombras.

## Personagens de época

Para pôr na cena gente de qualquer ano, basta pedir:

```cpp
Atitude a = mira({395, 1100}, OFERECER, {505, 712}, PEGAR);              // mão direita e mão esquerda, com o ponto que cada uma alcança
figura({255, 1560, .84}, 320, pose, gente(1904, TRABALHADOR, 7), a);     // ano, papel e semente
```

- `personagens/epoca.h`: `gente(ano, papel, semente)` sorteia roupa, chapéu, cabelo, barba, pele, idade e porte. Só usa itens que existiam no ano pedido. A mesma semente dá sempre a mesma pessoa. Papéis: `TRABALHADOR`, `COMERCIANTE`, `SENHOR`, `FARDADO`, `TRABALHADORA`, `SENHORA`, `MENINO` e `MENINA`.
- Item novo: uma linha na tabela, com o primeiro e o último ano. A tabela `COISAS` faz o mesmo com objetos do cenário (bonde de burro, quiosque, automóvel, celular), e `existe(coisa, ano)` responde se cabe na cena.
- `compilar.ps1 -Epocas` sorteia 54.720 pessoas de 1860 a 2030, falha se alguma vestir algo fora do seu ano e refaz `fichas/epocas.png`.
- `personagens/figura.h`: `figura(pos, graus, pose, gente, atitude)` desenha qualquer pessoa de qualquer ângulo, parada ou andando. `Atitude` traz o passo, o gesto e o alvo de cada mão, e o que ela leva (`levaD`, `levaE`). Com `soBracos`, só o braço que segura algo é redesenhado, na frente de outra pessoa.
- `personagens/elenco_1904.h`: o elenco fixo de "O Ratão".
- As datas das tabelas são aproximadas. As fardas são inventadas: não achei registro do uniforme dos funcionários da Saúde Pública de 1904.

### Mãos inteiras

A mão é uma silhueta só, com um contorno por fora, e sai de dentro da manga. Não há traço nos nós dos dedos, punho fechado não tem risco nenhum e a manga passa por cima do pulso. Gestos somados aos anteriores: `PEGAR`, `APOIAR` e `ESPALMAR`.

## Vídeo com a voz

1. **Tempos:** a transcrição com o segundo de cada palavra fica em `historias/01-ratos-tempos.json`. `ferramentas/tempos.mjs` gera `cenas/ratos_tempos.h`, e a cena usa `w(n)`, o instante da palavra `n`.
2. **Cenas:** `cenas/ratos.cpp`. Cada cena é uma função do tempo, com câmera própria. `ratos.exe medir` confere duração, câmera e enquadramento.
3. **Render:** um arquivo por cena, com todos os núcleos, a 24 quadros por segundo. `-Cenas 3,12` refaz só as cenas pedidas.

```powershell
powershell -ExecutionPolicy Bypass -File C:\videos\biblioteca\renderizar.ps1
```

```powershell
powershell -ExecutionPolicy Bypass -File C:\videos\biblioteca\renderizar.ps1 -Final
```

O primeiro é o rascunho em 540 × 960 (cerca de 2 minutos); o segundo é o final em 1080 × 1920, compilado com `-O3`.

4. **Som:** `nucleo/som.h` gera cordas, flauta, pandeiro, batidas de madeira, metal e papel, passos e salas, tudo por conta, sem amostra gravada. `cenas/ratos_som.cpp` escreve a música (um maxixe, que vira batida atual no fim) e os efeitos, presos às palavras. `mixar.ps1` junta tudo com a música 19 LU abaixo da voz, em -14 LUFS.

```powershell
powershell -ExecutionPolicy Bypass -File C:\videos\biblioteca\mixar.ps1
```

A versão antiga, sem áudio, está em `cenas/ratos_sem_audio.cpp`.
