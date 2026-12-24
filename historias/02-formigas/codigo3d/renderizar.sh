#!/bin/bash
# ./renderizar.sh prova t1 t2 ...   |   rascunho   |   final      cada cena num arquivo separado, com todos os nucleos
set -e; cd "$(dirname "$0")"; B=../../../skills/animacao-e-se-ontem-fosse-hoje/assets/biblioteca; T=${TRABALHO:-/tmp/formigas3d}; modo=${1:-rascunho}; N=$(nproc); X=$(cd ${MATERIAIS:-$T/tx}; pwd); D=$X/oidn-2.3.3.x86_64.linux; mkdir -p $T
if [ $modo = final -o "$2" = final ]; then O="-O3 -march=native -ffast-math"; else O="-O2 -march=native -ffast-math -DTELA_L=540 -DTELA_A=960 -DTELA_TOPO=50"; fi; E=$T/f3_$([ $modo = final -o "$2" = final ] && echo final || echo rascunho)
[ -z "$(find . ../codigo -name '*.cpp' -newer $E -o -name '*.h' -newer $E 2>/dev/null)" ] && [ -x $E ] || g++ -w -std=c++20 $O -DPASTA_MATERIAIS="\"$X/mat\"" -I$D/include -DPASTA_LETRAS="\"$(cd ../codigo/linux; pwd)\"" -I../codigo -I../codigo/linux -I$B -I/usr/include/freetype2 formigas3d.cpp -o $E -lfreetype -L$D/lib -Wl,-rpath,$D/lib -lOpenImageDenoise -lembree4 -pthread
[ $modo = compila ] && exit
if [ $modo = prova ]; then shift; rm -rf $T/p3; mkdir -p $T/p3; printf '%s\n' "$@" | xargs -P $N -I{} sh -c "$E quadro $T/p3/{}.ppm {} && ffmpeg -nostdin -v error -y -i $T/p3/{}.ppm $T/p3/{}.png && rm $T/p3/{}.ppm"; exit; fi
S=$T/cenas3d-$modo; mkdir -p $S/partes; $E medir > $S/q.txt; P=${QUADROS:-24}
# cada parte so entra com o nome certo quando fica pronta: se parar no meio, rode de novo que ele continua
parte() { o=$1; [ $o -nt $E ] || { $E cena $o.tmp.mp4 $2 $3 $4 && mv $o.tmp.mp4 $o; }; }; export -f parte; export E
while read c q _; do n=$(( (q+P-1)/P )); for ((p=0;p<n;p++)); do printf "$S/partes/c%02d-%02d-de-%02d.mp4 %d %d %d\n" $c $p $n $c $p $n; done; done < $S/q.txt | xargs -P $N -L1 bash -c 'parte "$@"' _
while read c q _; do f=$(printf %02d $c); ls $S/partes/c$f-*-de-$(printf %02d $(( (q+P-1)/P ))).mp4 | sed "s/.*/file '&'/" > $S/partes/$f.txt; ffmpeg -nostdin -v error -y -f concat -safe 0 -i $S/partes/$f.txt -c copy $S/cena-$f.mp4; k=$(ffprobe -v error -count_packets -select_streams v -show_entries stream=nb_read_packets -of csv=p=0 $S/cena-$f.mp4); [ "$k" = "$q" ] || { echo "cena $c: $k quadros, devia ter $q"; exit 1; }; done < $S/q.txt
ls $S/cena-*.mp4 | sed "s/.*/file '&'/" > $S/lista.txt; ffmpeg -nostdin -v error -y -f concat -safe 0 -i $S/lista.txt -c copy $S/mudo.mp4; echo "pronto: $S/mudo.mp4"
