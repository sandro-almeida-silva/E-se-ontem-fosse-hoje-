# Changelog

Formato baseado em [Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/). Versões seguem [SemVer](https://semver.org/lang/pt-BR/).

## [Não lançado]

### Adicionado
- Documentação no padrão de projeto aberto: README, `docs/`, CONTRIBUTING, CHANGELOG, avisos de terceiros e modelos de PR e de issue.

## [0.1.0] · 2026-12-19

### Adicionado
- Motor Remotion + three.js que renderiza a partir da planta em metros: cenário, objetos, personagens, luz por ato e câmera.
- Biblioteca de objetos por tipo e personagem cartoon com contorno de tinta e gestos pelo verbo da ação.
- Pós-produção com desfoque de lente e correção de cor de [claude-animated-shorts](https://github.com/mromidev/claude-animated-shorts) (MIT).
- Legenda palavra a palavra, HUD com mask reveal e split text, etiqueta, grão, vinheta, glitch, wipe e match cut.
- Ferramentas: validador, storyboard de blocos, checagem de variação, prova de quadros, folha de contato, checagem de piscada e mixagem com ducking em -14 LUFS.
- 7 testes de regressão, um para cada erro já visto nos episódios.
- Perfil do canal E se ontem fosse hoje? e cópia versionada da skill de roteiro.

### Corrigido
- Queda do render na troca de cena (quadro 99 do ep. 10): os efeitos de lente eram descartados duas vezes.
