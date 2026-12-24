# Música e efeitos por código

Tudo é calculado em `nucleo/som.h`, sem amostra gravada nem banco de sons. O exemplo aprovado é `cenas/ratos_som.cpp`. O programa recebe a pasta de saída e a voz, e grava `musica.wav` e `efeitos.wav`; `mixar.ps1` faz isso sozinho.

## Volumes aprovados

| Faixa | Nível |
|---|---|
| Música | 19 LU abaixo da voz, e ainda abaixa quando ela fala |
| Efeitos | 13 LU abaixo da voz |
| Total | -14 LUFS, pico de até -1 dBTP |

Para mudar: `mixar.ps1 -Musica -21 -Efeitos -14`. A voz sempre ganha: se um som atrapalha uma palavra, abaixe ou mude de lugar o som.

## Efeitos

A pessoa recusou efeito genérico, como "whoosh", "plim" e impacto de cinema. O som tem de ser **daquilo que está na tela**, com o tamanho e o material certos.

1. **Lugar:** cada cena tem um ambiente baixo (vozes na fila, grilos no beco, trem na estação) e uma sala com o tamanho dela.
2. **Ação:** cada movimento visível tem o seu som, preso à palavra (`W[n]`) ou ao mesmo instante usado no desenho. Mudou o tempo na cena, mude no som.
3. **Variação:** nada se repete idêntico. `Sorte` muda um pouco altura, força e tempo de cada passo, moeda ou guincho.
4. O ambiente entra e sai em curva, para o corte não estalar.

Prontos em `som.h`: `passo` (0 madeira, 1 pedra, 2 terra), `casco`, `moedaCai`, `papel`, `papelao`, `madeira`, `janelaBate`, `range`, `ferro`, `algema`, `arrasta`, `graos`, `guincho`, `patinhas`, `murmurio`, `grilos`, `vento`, `passarinho`, `sinoBonde`, `vapor`, `apito`, `corneta`, `assobio`. Um som novo nasce de `bate`, que soma as frequências em que o objeto vibra, ou de `sopro`, que é ruído moldado.

```cpp
cena(5, 7, .55, .5, .20, [=](Pista& p, Sorte& s, double t, double D) {
    fundo(p, murmurio(D + A, 6, s), t, .22, -.4);        // fila, à esquerda
    poe(p, moedaCai(s, 2, 1), W[28] + .44, .42, -.35);   // moeda cai na mão, logo depois da palavra 28
});
```

Os números de `cena` são: cena, tamanho da sala, eco em segundos, quanto abafa e quanto se ouve da sala. Os de `poe`: instante, volume e lado, de -1 a 1.

## Música

- Gênero do lugar e do ano. "O Ratão" usa um maxixe de violão, cavaquinho, flauta e pandeiro, porque se passa no Rio de 1904.
- O arranjo segue a história: quase para na peste, fica suspenso na pergunta, leva um susto na prisão, volta alegre no fim.
- Em "E se ontem fosse hoje", a mesma melodia ganha batida atual. O público sente a virada sem ninguém explicar.
- Componha uma melodia original. Não copie música existente, nem antiga conhecida.

Instrumentos prontos: `VIOLAO` e `CAVACO` com `dedilha`, `flauta`, `pandeiro`. Notas em número MIDI, com `nota(m)`.

## Conferir

`mixar.ps1 -SoMedir` mostra os volumes sem gerar o som de novo. Medir não é ouvir: avise que o som não foi escutado e peça à pessoa que ouça com fone e no celular.
