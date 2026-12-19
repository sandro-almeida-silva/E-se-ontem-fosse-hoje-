# Canais e monetização

## Um motor, vários canais

O motor, a biblioteca de objetos e as ferramentas servem a qualquer canal. O que muda por canal fica em `canais/<canal>/perfil.json`: formato, estilo, voz, legenda, bordão, áudio e séries.

Para um canal novo:

1. Crie `canais/<canal>/perfil.json`, partindo do perfil do E se ontem fosse hoje.
2. Crie uma skill de roteiro própria em `skills/` (estruturas, tom e regras do canal).
3. Use `"canal": "<canal>"` nos episódios do `episodios/registro.json`. A checagem de variação compara só episódios do mesmo canal.

## Política do YouTube (desde 16/07/2026)

O YouTube tira a monetização de canais com vídeos genéricos, repetitivos ou feitos em série com IA e template. A revisão olha o canal inteiro, não só o vídeo.

| Pode repetir (identidade) | Precisa variar (conferido por `npm run variacao`) |
|---|---|
| Estilo visual, voz, bordão, legenda, objetos da biblioteca | Estrutura, gancho, ameaça, tema, cenário, padrão de título, abertura da revelação e o próprio texto |

Cuidado com vários canais: se todos usam o mesmo visual e o mesmo ritmo, mudando só a história, o conjunto pode ser lido como produção em série. Cada canal precisa de cara própria de verdade.

Ritmo recomendado pela skill: 1 a 2 episódios por dia em cada canal.
