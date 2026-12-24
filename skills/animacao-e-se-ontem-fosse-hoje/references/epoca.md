# Gente e objetos de cada época

Cada episódio se passa em um ano diferente. `personagens/epoca.h` evita refazer figurantes à mão e impede que algo fora do ano entre na cena. Veja `assets/referencia/epocas.jpg`.

```cpp
gente(1904, TRABALHADOR, 7)   // mesma semente, mesma pessoa; outra semente, outra pessoa
existe(BONDE_DE_BURRO, 1904)  // true
```

- **Papéis:** `TRABALHADOR`, `COMERCIANTE`, `SENHOR`, `FARDADO`, `TRABALHADORA`, `SENHORA`, `MENINO`, `MENINA`. O tom de pele é sorteado igual para todos os papéis.
- **O que a tabela decide:** chapéu, cabelo, barba, roupa, calçado e acessórios. Exemplo: de 1860 aos anos 1950, quase ninguém saía de cabeça descoberta.
- **Coisas conferidas:** `LAMPIAO_GAS`, `POSTE_ELETRICO`, `BONDE_DE_BURRO`, `BONDE_ELETRICO`, `AUTOMOVEL`, `TREM_VAPOR`, `CAMERA_CAIXA`, `RADIO`, `TELEVISAO`, `CELULAR`, `CONTO_DE_REIS`, `REAL_MOEDA`, `QUIOSQUE`.

As tabelas cobrem de 1860 a hoje. Para uma história anterior, como a de 1808, pesquise a roupa da época e acrescente as linhas antes de desenhar; sem isso, `gente` não acha o que vestir.

## Acrescentar um item

1. Confira em uma fonte o primeiro e o último ano de uso no Brasil. As datas são aproximadas; registre a fonte em um comentário.
2. Acrescente uma linha na tabela certa (`ITENS_CHAPEU`, `ITENS_CABELO`, `ITENS_BARBA`, `ITENS_ROUPA` ou `COISAS`): item, de, até, quem usava, peso.
3. Rode `compilar.ps1 -Epocas`, que sorteia mais de 50 mil pessoas de 1860 a 2030 e falha se alguém vestir algo fora do ano.
4. Ponha a coisa na lista conferida pelo `medir` da história.

## Personagem fixo da história

O elenco com rosto próprio fica em um arquivo por personagem (só os valores de `Pessoa`) e um arquivo de elenco da história, como `personagens/elenco_1904.h`, com roupa e medidas. Exemplo de rosto: `personagens/ratao.h`.

Dê ao protagonista uma marca que o público reconheça em qualquer cena, como o chapéu-coco e o bigode de rato do Ratão. Quando ele aparece no "hoje", a roupa muda e a marca fica.

Se a pessoa real existiu, procure retrato. Se não achar, invente o rosto e avise. Farda sem registro, placa e nome de jornal seguem o mesmo aviso.
