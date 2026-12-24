# Expressões e bounce

Veja `assets/referencia/expressoes.jpg`. O código está em `personagens/rosto/`.

## As 14 expressões, na ordem da tabela

`NEUTRO`, `FELIZ`, `BRAVO`, `ASSUSTADO`, `TRISTE`, `DESCONFIADO`, `GARGALHADA`, `DEBOCHADO`, `SURPRESO`, `PENSATIVO`, `ORGULHOSO`, `ENVERGONHADO`, `CANSADO`, `DESESPERADO`.

Olho, sobrancelha e boca são peças separadas (`olho.h`, `sobrancelha.h`, `boca.h`), mais os extras: gota de suor, lágrima, bochecha corada e marca de raiva (`extras.h`). Cada expressão é uma linha em `expressoes.h` que junta 2 olhos, 2 sobrancelhas, 1 boca e os extras. Para criar uma nova, acrescente uma linha; dá para usar o olho de uma e a boca de outra. As linhas são escritas para quem olha para a direita, e `espelha()` vira para o outro lado.

Quando usar, no tom do canal:

| Momento | Expressões |
|---|---|
| Quem está se dando bem | orgulhoso, debochado, gargalhada |
| Autoridade | orgulhoso, desconfiado, bravo |
| Vítima ou povo | triste, assustado, cansado |
| Virada | de feliz para assustado, de feliz para desesperado |
| Vergonha ou golpe descoberto | envergonhado, desconfiado |

## Bounce: a troca aprovada

A expressão muda como mola: passa do alvo em cerca de 30% e volta, e para em cerca de 0,6 s. Primeiro os olhos; a sobrancelha sai 1 quadro depois, a boca 2 e os extras 3. A cabeça encolhe um pouco antes e estica na troca, com uma piscada no instante exato. Os valores estão em `bounce.h` (`MOLA_FREQ`, `MOLA_FREIO`).

O guia de movimento usado para a câmera sugere passar só 8 a 14% do alvo. A pessoa viu o bounce de 30% e aprovou: mantenha.

## Em uma cena

O arquivo da história traz três atalhos:

```cpp
fica(FELIZ, t)                          // uma expressão, piscando e respirando
muda(FELIZ, ASSUSTADO, t, w(12))        // troca com bounce quando a palavra 12 começa
muda(NEUTRO, BRAVO, t, w(5) + .2, 1.7)  // o último número muda o ritmo da piscada, para dois personagens não piscarem juntos
```

- Prenda a troca à palavra mais forte da frase. Uma troca por personagem em cada cena costuma bastar.
- Quem reage muda um pouco depois de quem age, de 0,1 a 0,3 s.
- Ninguém fica congelado: até o figurante de fundo pisca e respira.

## Ficha de personagem

Para personagem com rosto próprio, entregue a ficha antes de usá-lo em cena: de frente e de três quartos, com as 14 expressões, mais um vídeo da troca com bounce.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File C:\videos\biblioteca\compilar.ps1 -Fichas -Quem vendedor
```

`-Quem` aceita `nena` e `vendedor`. Para outro personagem, acrescente-o em `ferramentas/ficha.cpp`, em `ferramentas/ficha_animada.cpp` e no nome do destino dentro de `compilar.ps1`.
