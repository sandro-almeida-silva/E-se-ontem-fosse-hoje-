#!/bin/bash
# conferir.sh video.mp4     tamanho, quadros, volume, tela preta, imagem parada e mudancas bruscas (devem cair nos cortes)
v=$1; ffprobe -v error -show_entries stream=codec_name,width,height,r_frame_rate,nb_frames -show_entries format=duration,size -of default=nw=1 "$v"
ffmpeg -nostdin -hide_banner -i "$v" -af ebur128=peak=true:framelog=quiet -vn -f null - 2>&1 | awk '/Summary/{s=1} s&&/ I:/{print "volume:",$2,"LUFS (alvo -14)"} s&&/Peak:/{print "pico:",$2,"dBTP (ate -1)"}'
ffmpeg -nostdin -hide_banner -i "$v" -an -vf "scale=270:-2,blackdetect=d=0.2:pix_th=0.05,freezedetect=n=-60dB:d=0.4,select='gt(scene,0.35)',showinfo" -f null - 2>&1 | grep -oE "black_start:[0-9.]+|freeze_start: [0-9.]+|pts_time:[0-9.]+" | sed 's/pts_time/mudanca brusca/' 
echo "Mudanca brusca fora de um corte pode ser piscada: olhe aquele instante."
