# Checagens

Cada regra aqui nasceu de um erro real num episódio. Quando aparece um erro novo, ele vira uma checagem nesta lista e um teste em `ferramentas/testes/`.

## Validador (`npm run validar`)

**Erro (bloqueia):**

| Regra | Origem |
|---|---|
| Objeto dentro da parede, fora da sala ou atravessando o teto | Ep. 1: geladeira dentro da parede |
| Objeto atravessando outro, ou flutuando fora do apoio | Episódios 1 a 9 |
| Altura fora da proporção real do tipo (exagero só declarado) | "Fica tudo desproporcional" |
| Personagem atravessando objeto, parede ou outro personagem em qualquer ponto do caminho | Episódios 1 a 9 |
| Sentado fora da cadeira, ou andando sentado | Ep. 2: personagens agachados no chão |
| Câmera a menos de 30 cm da parede, dentro de objeto ou dentro do corpo de alguém | Ep. 1: câmera colada |
| Câmera acima de 1,2 m/s ou girando acima de 30°/s | Ep. 8: "sem movimentos acelerados" |
| Alvo da câmera a menos de 60 cm da lente | Ep. 6: quadros vazios |
| Gente, placa ou foco cortado na borda do 9:16 | Ep. 9: placa SUPERMERCADO cortada |
| Rosto na faixa da legenda; HUD grande, fora da tela, na legenda ou sobre rosto | Ep. 9: recibo tapando a tela |
| Personagem entre a câmera e o foco do detalhe | Ep. 10: corpo tapando a garrafa |
| Plano aberto com o personagem ocupando mais de 55% da altura | Episódios 1 e 8: câmera perto demais |
| Ação narrada sem plano de detalhe | Episódios 8 e 9: ação sem quadro de detalhe |

**Aviso (decisão consciente, anotada no PR):** personagem parado sem ação, frase que começa fechada, close com cabeça pequena ou grande demais, objeto tapando o rosto do principal, dois cortes seguidos com a mesma escala e ângulo parecido, objeto sem tipo.

## Variação (`npm run variacao`)

Estrutura 3 vezes seguida; gancho, ameaça, tema, cenário ou padrão de título iguais ao episódio anterior; "Sabe por quê?" mais de 1 vez a cada 3; roteiro com mais de 12% de trigramas em comum com os últimos 10. O bordão "Se ontem fosse hoje" não conta. Origem: política de monetização do YouTube de 16/07/2026. No ep. 10, ela pegou a cozinha repetida do ep. 9.

## Revisão visual (storyboard e prova de quadros)

O que o código ainda não mede: alguém de costas no plano principal, braço ou cabelo cobrindo rosto ou foco, luz estourada, objeto ilegível (a pilha de caixinhas do ep. 10), animação parada, marca real, texto quebrado.

## Render e áudio

| Checagem | Origem |
|---|---|
| Trechos curtos atravessando os 3 primeiros cortes, dentro da prova | Ep. 10: render caiu no quadro 99, na troca de cena |
| Concorrência 1 | Ep. 1: quadros piscando da metade da tela para baixo |
| Mudança brusca fora de corte (`npm run piscada`) | Ep. 1 |
| Master em -14 LUFS, trilha 7 dB abaixo, com ducking (`npm run mixar`) | Formato fixo do canal |
