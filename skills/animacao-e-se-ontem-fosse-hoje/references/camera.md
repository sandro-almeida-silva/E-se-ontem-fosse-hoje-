# Câmera contínua

A câmera conta a história junto com a voz: não para e não anda em velocidade constante. O código é `nucleo/camera.h`; a base foi o guia https://paullabs.github.io/historias-em-codigo/movimento.md, indicado pela pessoa.

## Regras

1. Todo movimento começa devagar, acelera e freia por muito tempo.
2. A chegada cai na palavra importante. Por isso o movimento é descrito pelo instante em que **chega**, e não por aquele em que sai.
3. Em cena com mais de um movimento, o próximo começa de 0,3 a 1,3 s antes de o anterior acabar. A menor velocidade entre dois picos fica entre 10% e 85% do pico menor.
4. No fim sobra uma deriva lenta, para a imagem nunca congelar. `medir` reprova câmera quase parada por mais de 0,4 s.
5. O zoom se soma em logaritmo, para aproximar e afastar terem o mesmo peso. O construtor `cam` já faz isso.
6. O plano dos personagens tem `prof` 1. O fundo usa de .7 a .75 e anda menos, o que dá profundidade. `prof` 0 fica preso na tela.
7. A imagem nunca mostra nada fora de 1080×1920. `medir` confere com `cabe`. Com zoom `z`, o centro só pode se afastar de 960 até `960 - 960 / z` na vertical, e de 540 até `540 - 540 / z` na horizontal: perto de zoom 1, fique no centro.

Ficam de fora zoom brusco, chicote e câmera na mão. A piada se marca com corte seco. A exceção é um tremor curto, de 5 a 7 quadros, quando algo pesado bate, como a grade da cadeia.

## Na cena

```cpp
//  x    y    zoom  chega dura  x1   y1   zoom1 deriva
cam(540, 940, 1.04, 2.9,  2.9,  520, 868, 1.20, .043)
```

A câmera começa olhando para (540, 940) com zoom 1,04 e chega a (520, 868) com 1,20 no segundo 2,9 da cena. A `deriva` é a variação do logaritmo do zoom por segundo: positiva aproxima, negativa afasta. Use de .04 a .055; abaixo disso, ou em cena de mais de 4 s, `medir` pode acusar câmera parada. Em cena longa, aumente também a diferença entre os dois zooms: a deriva vezes `chega` precisa ser menor que o logaritmo de zoom1 ÷ zoom, senão o movimento puxa para o lado contrário da deriva e a imagem para. O zoom final deve sobrar um pouco acima de 1, porque a deriva negativa continua andando depois da chegada.

Para mais de um movimento, monte `TrilhaCamera{x, y, logZoom}`, onde cada `Trilha` tem um valor inicial, uma deriva e uma lista de `Movimento{chega, dura, quanto, curva}`.

## Qual movimento usar

| Intenção | Movimento |
|---|---|
| Emoção, decisão, piada no rosto | Aproximar cerca de 6% por segundo |
| Medo | Aproximar devagar, cerca de 3% por segundo |
| Revelar quantidade ou consequência | Começar fechado no detalhe e afastar |
| Mostrar o lugar | Plano aberto que desliza, com o fundo mais lento |
| Quem anda | Acompanhar de lado |
| Quem manda | Subir dos pequenos até ele |

Não repita o mesmo movimento em duas cenas seguidas.
