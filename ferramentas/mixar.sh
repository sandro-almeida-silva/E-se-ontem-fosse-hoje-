#!/usr/bin/env bash
# Mixagem final: voz + trilha (ducking automático sob a voz, cerca de 7 dB abaixo) + vídeo mudo,
# master em -14 LUFS e pico real até -1 dBTP (perfil do canal, seção 6 da skill).
# Uso: ferramentas/mixar.sh out/ep-10-mudo.mp4 episodios/ep-10/narracao.mp3 [trilha.mp3] out/ep-10-final.mp4
set -euo pipefail
video="$1"; voz="$2"
if [ $# -eq 4 ]; then trilha="$3"; saida="$4"; else trilha=""; saida="$3"; fi
if [ -n "$trilha" ]; then
  ffmpeg -y -hide_banner -loglevel error -i "$video" -i "$voz" -stream_loop -1 -i "$trilha" -filter_complex \
    "[2:a]volume=-7dB[bg];[1:a]asplit=2[v][vk];[bg][vk]sidechaincompress=threshold=0.03:ratio=6:attack=60:release=450[duck];\
     [v][duck]amix=inputs=2:duration=first:normalize=0,loudnorm=I=-14:TP=-1:LRA=9[a]" \
    -map 0:v -map "[a]" -c:v copy -c:a aac -b:a 192k -shortest "$saida"
else
  ffmpeg -y -hide_banner -loglevel error -i "$video" -i "$voz" -filter_complex "[1:a]loudnorm=I=-14:TP=-1:LRA=9[a]" \
    -map 0:v -map "[a]" -c:v copy -c:a aac -b:a 192k -shortest "$saida"
fi
echo "mixado: $saida"
