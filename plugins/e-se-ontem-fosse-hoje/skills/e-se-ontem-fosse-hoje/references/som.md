# Música e efeitos

Tudo é calculado em C++ (`assets/motor/biblioteca/nucleo/som.h`), sem banco de sons. O exemplo completo é `assets/motor/exemplo/som.cpp`.

| Faixa | Nível |
|---|---|
| Música | 19 LU abaixo da voz, e baixa mais quando ela fala |
| Efeitos | 13 LU abaixo da voz |
| Total | -14 LUFS, pico até -1 dBTP |

## Efeitos

A pessoa recusou efeito genérico ("whoosh", "plim", impacto de cinema). O som é **daquilo que está na tela**, no tamanho e no material certos.

1. Cada cena tem um ambiente baixo (murmúrio, vento, mar, grilo) e o eco daquele lugar.
2. Cada ação visível tem o seu som, preso à palavra (`W[n]`) ou ao instante usado no desenho. Mudou na imagem, mude no som.
3. Nada se repete idêntico: `Sorte` varia altura, força e tempo.
4. O ambiente entra e sai em curva, para o corte não estalar.

Prontos: `passo` (0 madeira, 1 pedra, 2 terra), `casco`, `moedaCai`, `papel`, `papelao`, `madeira`, `janelaBate`, `range`, `ferro`, `algema`, `arrasta`, `graos`, `guincho`, `patinhas`, `murmurio`, `grilos`, `vento`, `passarinho`, `sinoBonde`, `vapor`, `apito`, `corneta`, `assobio`. Em `nucleo/banda_e_mar.h` há mais: sanfona, metal, clarinete, caixa, bombo, triângulo, prato, palma, grave eletrônico; mar, onda, máquina de navio, buzina, gaivota, bolhas, carimbo, telefone, datilografia, martelo, solda, rádio, folia, câmera, salto. Um som novo nasce de `bate` (as frequências em que o objeto vibra) ou de `sopro` (ruído moldado).

## Música

- Gênero do lugar e do ano, com melodia original.
- O arranjo segue a história: segura no suspense, para no susto, volta na virada.
- Em "E se ontem fosse hoje", a mesma melodia ganha batida de hoje.
- Na longa, um tema por personagem ou lugar e pausas de verdade. Dez minutos do mesmo laço cansam. Cada plano deve usar uma pista curta, do tamanho dele, e não do vídeo inteiro: com 80 planos a memória acaba.

Medir não é ouvir: avise que o som foi medido e peça que a pessoa ouça com fone e no celular.
