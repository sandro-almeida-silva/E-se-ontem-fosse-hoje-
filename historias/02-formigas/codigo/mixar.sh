#!/bin/bash
# ./mixar.sh video-mudo.mp4 saida.mp4     voz + efeitos (-13 LU) + musica (-19 LU), total em -14 LUFS e pico ate -1 dBTP
set -e; cd "$(dirname "$0")"; B=../../../skills/animacao-e-se-ontem-fosse-hoje/assets/biblioteca; T=${TRABALHO:-/tmp/formigas}/som; mkdir -p $T; VOZ=../02-formigas-voz.mp3; MUS=${MUS:--19}; EFE=${EFE:--13}
ff="ffmpeg -nostdin -v error -y"; med() { ffmpeg -nostdin -hide_banner -i "$1" -af "${2:+$2,}ebur128=peak=true:framelog=quiet" -f null - 2>&1 | awk '/Summary/{s=1} s&&/ I:/{i=$2} s&&/Peak:/{p=$2} END{print i, p}'; }
$ff -i $VOZ -af apad -t 39 -ac 1 -ar 48000 -f f32le $T/voz.f32; $ff -f f32le -ar 48000 -ac 1 -i $T/voz.f32 -c:a pcm_f32le $T/voz.wav
g++ -w -std=c++20 -O2 -I$B formigas_som.cpp -o $T/som -pthread; $T/som $T $T/voz.f32
EQ="equalizer=f=2500:t=q:w=0.8:g=-3"; LI="alimiter=limit=0.35:level=0:attack=2:release=60"
read V _ < <(med $T/voz.wav); read M _ < <(med $T/musica.wav $EQ); read E _ < <(med $T/efeitos.wav $LI); echo "sozinhos: voz $V  musica $M  efeitos $E LUFS"
gm=$(awk "BEGIN{print $V+($MUS)-($M)}"); ge=$(awk "BEGIN{print $V+($EFE)-($E)}")
$ff -i $T/voz.wav -i $T/musica.wav -i $T/efeitos.wav -filter_complex "[0]pan=stereo|c0=c0|c1=c0[v];[1]$EQ,volume=${gm}dB[m];[2]$LI,volume=${ge}dB[e];[v][m][e]amix=3:normalize=0[o]" -map "[o]" -c:a pcm_f32le $T/soma.wav
g=$(awk "BEGIN{print -14-($(med $T/soma.wav | cut -d' ' -f1))}"); for i in 1 2 3; do $ff -i $T/soma.wav -af "volume=${g}dB,aresample=192000,alimiter=limit=0.84:level=0:attack=3:release=80,aresample=48000" -c:a pcm_f32le $T/total.wav; read I P < <(med $T/total.wav); g=$(awk "BEGIN{print $g+(-14-($I))}"); done
$ff -i "$1" -i $T/total.wav -map 0:v -map 1:a -c:v copy -c:a aac -b:a 256k -ar 48000 -movflags +faststart "$2"; echo "final: $(med "$2") (LUFS, dBTP)"
