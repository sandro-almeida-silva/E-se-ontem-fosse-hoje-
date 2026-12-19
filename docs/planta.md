# Formato da planta (planta.json)

Unidade: metros. Eixo Y para cima, chão em y = 0. X é a largura, Z é a profundidade. Uma planta nova por episódio. Exemplo completo e aprovado em `exemplo-planta.json`.

## quadro (opcional)
```json
"quadro": { "aspecto": 0.5625, "margem": 0.03, "faixaLegenda": [0.62, 0.78] }
```
`faixaLegenda` é a faixa vertical da legenda queimada, em fração da altura a partir do topo. Ajuste se a legenda mudar de lugar.

## personagens
```json
"personagens": {
  "marceneiro": { "tipo": "idoso", "altura": 1.55, "raio": 0.30 }
}
```
Tipos com proporção conhecida: adulto, idoso, crianca, bebe, cachorro, cavalo, burro, galinha. Outro tipo: acrescente `"alturaReal": [min, max]`.

## cenarios
```json
"oficina": {
  "limites": { "x": [-3, 3], "z": [-4, 4] },
  "alturaTeto": 3.0,
  "externo": false,
  "paredes": [ { "de": [0, -4], "ate": [0, -1], "espessura": 0.15 } ],
  "objetos": [
    { "id": "bancada", "tipo": "bancada", "centro": [0, -2.5], "tamanho": [2.0, 0.8, 0.92], "rotacao": 0 },
    { "id": "pote", "tipo": "filtro_barro", "centro": [0.5, -2.5], "tamanho": [0.35, 0.35, 0.5], "sobre": "bancada" },
    { "id": "cadeira", "tipo": "cadeira", "centro": [2, 0], "tamanho": [0.5, 0.5, 0.9], "assento": 0.45 },
    { "id": "placa", "tipo": "placa", "alturaReal": [0.3, 1.0], "centro": [0, -3.9], "tamanho": [1.2, 0.05, 0.6], "base": 1.6 }
  ]
}
```
- `limites`: as paredes externas da sala (ou a área do cenário externo, com `"externo": true`).
- `paredes`: só as internas (divisórias). Uma porta é um vão entre dois segmentos.
- `tamanho`: [largura em X, profundidade em Z, altura] antes da rotação. `rotacao` em graus em torno do Y.
- `sobre`: id do apoio; a base passa a ser o topo do apoio. `base` fixa a altura do pé do objeto (quadro na parede, luminária).
- `assento`: altura do topo do assento, obrigatória em cadeira, banco e sofá.
- `exagero`: texto com o motivo, quando o tamanho foge do real de propósito.

## cenas
```json
{
  "n": 2, "frase": 1, "cenario": "oficina", "escala": "detalhe", "foco": "pote", "duracao": 3,
  "acaoNarrada": "lixa a tampa do pote",
  "principal": "marceneiro",
  "atores": [ { "id": "marceneiro", "de": [0.5, -1.75], "ate": [0.5, -1.75], "acao": "lixa a tampa" } ],
  "visiveis": [],
  "objetosVisiveis": ["placa"],
  "primeiroPlano": [],
  "hud": [ { "id": "etiqueta", "caixa": [0.1, 0.08, 0.5, 0.16] } ],
  "camera": { "pontos": [
    { "t": 0, "pos": [0.5, 1.6, -1.2], "alvo": [0.5, 1.1, -2.5], "fov": 40 },
    { "t": 1, "pos": [0.5, 1.55, -1.3], "alvo": [0.5, 1.1, -2.5], "fov": 40, "roll": 0 }
  ] }
}
```
- `frase`: número da frase do roteiro. Cada frase com `acaoNarrada` precisa de uma cena `detalhe`.
- `escala`: aberto, medio, close ou detalhe. Close usa também `"enquadramento": "busto"` ou `"rosto"`; os demais usam o corpo inteiro.
- Ator sentado: `"pose": "sentado", "assento": "cadeira"`, com `de` dentro da cadeira e sem `ate`.
- `visiveis`: quem precisa caber inteiro no quadro (padrão: todos os atores). Em close, só o `principal` é conferido.
- `objetosVisiveis`: placas, telas, cestas e recibos que precisam aparecer inteiros.
- `primeiroPlano`: objetos que podem tapar o rosto de propósito (desfocados na frente).
- `hud`: retângulos na tela em fração [x0, y0, x1, y1] a partir do canto superior esquerdo.
- `camera.pontos`: t de 0 a 1, interpolados em linha reta com smootherstep. O Remotion usa exatamente esta interpolação. `velocidadeMax` na cena muda o limite de 1,2 m/s só quando a história pede (alguém correndo).

## O que o validador barra (erro) e só aponta (aviso)
Erro: objeto fora da proporção real, objeto atravessando outro, parede ou teto, objeto flutuando fora do apoio, personagem atravessando objeto, parede ou outro personagem em qualquer ponto do caminho, sentado fora da cadeira ou andando sentado, câmera a menos de 30 cm da parede, dentro de objeto ou dentro do corpo de um personagem, personagem entre a câmera e o foco ou um objeto que precisa aparecer, câmera rápida, alvo colado na lente, fov fora de 14 a 75°, gente, placa ou foco cortado no 9:16, rosto na faixa da legenda, HUD grande, fora da tela, na legenda ou sobre rosto, plano aberto com câmera colada, ação narrada sem detalhe, cena sem frase.

Aviso: personagem sem ação, frase que começa fechada, close com cabeça pequena ou grande demais, objeto tapando o rosto do principal, dois cortes seguidos com a mesma escala e ângulo parecido, objeto sem tipo.

O que ele não vê, e fica para a prova de quadros: cabelo ou acessório cobrindo o rosto, mão atravessando objeto segurado, animação fraca, marca real, texto quebrado, vapor e partículas, luz.
