#!/bin/bash
# preparar.sh            instala o que falta e baixa os materiais (uns 3,5 GB, so na primeira vez)
# preparar.sh confere    so diz o que falta, sem instalar nada
# Linux (Ubuntu/Debian), WSL2 no Windows ou sessao na nuvem do Claude Code. Sem placa de video.
aqui=$(cd "$(dirname "$0")"; pwd); X=${MATERIAIS:-$HOME/.cache/ontem-hoje/tx}; falta=()
[ "$(uname -s)-$(uname -m)" = Linux-x86_64 ] || { echo "O motor 3D precisa de Linux x86-64 (no Windows, use WSL2). Roteiro, cenas e Fluintech funcionam em qualquer lugar."; exit 2; }
for p in "g++:g++" "ffmpeg:ffmpeg" "git:git" "curl:curl" "python3:python3"; do command -v ${p%%:*} >/dev/null || falta+=(${p##*:}); done
[ -e /usr/include/embree4/rtcore.h ] || falta+=(libembree-dev); [ -e /usr/include/freetype2/ft2build.h ] || falta+=(libfreetype-dev)
python3 -c 'import numpy' 2>/dev/null || falta+=(python3-numpy); python3 -c 'import PIL' 2>/dev/null || falta+=(python3-pil)
livre=$(df -Pk "$HOME" | awk 'NR==2{print int($4/1048576)}'); echo "nucleos: $(nproc)   disco livre: ${livre} GB   materiais: $([ -d "$X/mat" ] && echo prontos em "$X" || echo faltam)"
[ ${#falta[@]} = 0 ] && echo "programas: todos instalados" || echo "programas que faltam: ${falta[*]}"
[ "$1" = confere ] && exit 0
if [ ${#falta[@]} -gt 0 ]; then S=; [ "$(id -u)" = 0 ] || S=sudo; $S apt-get update -qq && $S apt-get install -y -qq "${falta[@]}" || { echo "Nao consegui instalar: ${falta[*]}"; exit 1; }; fi
[ -d "$X/mat" ] || { [ "$livre" -ge 10 ] || echo "aviso: pouco disco, os materiais pedem cerca de 10 GB durante o preparo"; MATERIAIS=$X "$aqui/../assets/motor/materiais.sh" || exit 1; }
echo "pronto. Teste: $aqui/renderizar.sh $aqui/../assets/motor/exemplo prova 2.6"
