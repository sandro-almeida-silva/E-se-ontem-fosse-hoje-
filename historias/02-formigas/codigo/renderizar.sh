#!/bin/bash
# Linux: ./renderizar.sh prova [quadros por cena] | rascunho | final     cada cena num arquivo separado, com todos os nucleos
set -e; cd "$(dirname "$0")"; B=../../../skills/animacao-e-se-ontem-fosse-hoje/assets/biblioteca; T=${TRABALHO:-/tmp/formigas}; modo=${1:-rascunho}; N=$(nproc); mkdir -p $T
if [ $modo = final ]; then O="-O3 -flto"; else O="-O2 -DTELA_L=540 -DTELA_A=960 -DTELA_TOPO=50"; fi
I="-Ilinux -I$B -I/usr/include/freetype2"; D="$T/pch-$([ $modo = final ] && echo f || echo r)"; mkdir -p $D
[ $D/base.h.gch -nt base.h ] || g++ -w -std=c++20 $O -DPASTA_LETRAS="\"$PWD/linux\"" $I -x c++-header base.h -o $D/base.h.gch
g++ -w -std=c++20 $O -DPASTA_LETRAS="\"$PWD/linux\"" -I$D $I formigas.cpp -o $T/formigas_$modo -lfreetype -pthread; E=$T/formigas_$modo
if [ $modo = prova ]; then rm -rf $T/p; mkdir -p $T/p; $E medir | grep -v "cabe sim" || true; seq 0 $((N-1)) | xargs -P $N -I{} $E prova $T/p {} $N ${2:-3}; ls $T/p | sed 's/.ppm//' | xargs -P $N -I{} ffmpeg -v error -y -i $T/p/{}.ppm $T/p/{}.png; exit; fi
S=$T/cenas-$modo; rm -rf $S; mkdir -p $S/partes; $E medir > $S/medida.txt || { cat $S/medida.txt; exit 1; }
sed -n 's/^cena *\([0-9]*\) .*, \([0-9]*\) quadros.*/\1 \2/p' $S/medida.txt > $S/q.txt
while read c q; do n=$(( (q+11)/12 )); for ((p=0;p<n;p++)); do printf "$S/partes/c%02d-%02d.mp4 %d %d %d\n" $c $p $c $p $n; done; done < $S/q.txt | xargs -P $N -L1 $E cena
while read c q; do f=$(printf %02d $c); ls $S/partes/c$f-*.mp4 | sed "s/.*/file '&'/" > $S/partes/$f.txt; ffmpeg -nostdin -v error -y -f concat -safe 0 -i $S/partes/$f.txt -c copy $S/cena-$f.mp4; k=$(ffprobe -v error -count_packets -select_streams v -show_entries stream=nb_read_packets -of csv=p=0 $S/cena-$f.mp4); [ "$k" = "$q" ] || { echo "cena $c: $k quadros, devia ter $q"; exit 1; }; done < $S/q.txt
ls $S/cena-*.mp4 | sed "s/.*/file '&'/" > $S/lista.txt; ffmpeg -nostdin -v error -y -f concat -safe 0 -i $S/lista.txt -c copy $S/mudo.mp4; echo "pronto: $S"; tail -1 $S/medida.txt
