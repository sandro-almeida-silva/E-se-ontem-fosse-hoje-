#!/bin/bash
# renderizar.sh PASTA prova t1 t2 ... | rascunho | final | folha | colide | medir | camera | compila
#   PASTA: pasta da historia, com historia.cpp e tempos.h (criada por nova_historia.py)
#   FORMATO=9x16 (padrao, historia curta) ou 16x9 (historia longa)      CHEIO=1: provas em tamanho final
#   TRABALHO: arquivos temporarios e videos     MATERIAIS: pasta dos materiais baixados     QUADROS: quadros por parte (8)
# Cada cena sai em um arquivo separado, com todos os nucleos. Parou no meio? Rode de novo: ele continua.
set -e; aqui=$(cd "$(dirname "$0")"; pwd); MOT=$(cd "$aqui/../assets/motor"; pwd); H=$(cd "$1"; pwd); modo=${2:-rascunho}; shift; shift || true
nome=$(basename "$H"); F=${FORMATO:-9x16}; T=${TRABALHO:-$HOME/.cache/ontem-hoje/$nome}; mkdir -p "$T"; T=$(cd "$T"; pwd); X=${MATERIAIS:-$HOME/.cache/ontem-hoje/tx}; N=$(nproc)
[ -d "$X/mat" ] || { echo "Faltam os materiais em $X. Rode antes: $aqui/preparar.sh"; exit 1; }; X=$(cd "$X"; pwd); D=$(ls -d "$X"/oidn-*.linux | head -1)
case $F in 9x16) L=1080; A=1920;; 16x9) L=1920; A=1080;; *) echo "FORMATO deve ser 9x16 ou 16x9"; exit 1;; esac
if [ "$modo" = final ] || [ -n "$CHEIO" ]; then O="-O3 -DTELA_L=$L -DTELA_A=$A -DTELA_TOPO=100"; q=final; else O="-O2 -DTELA_L=$((L/2)) -DTELA_A=$((A/2)) -DTELA_TOPO=50"; q=rascunho; fi; E=$T/programa-$F-$q
if [ ! -x "$E" ] || [ -n "$(find "$H" "$MOT" \( -name '*.cpp' -o -name '*.h' \) -newer "$E" 2>/dev/null)" ]; then echo "compilando ($F, $q)..."
  g++ -w -std=c++20 $O -march=native -ffast-math -DPASTA_MATERIAIS="\"$X/mat\"" -DPASTA_LETRAS="\"$MOT/linux\"" -I"$H" -I"$MOT" -I"$MOT/linux" -I"$MOT/biblioteca" -I"$D/include" -I/usr/include/freetype2 "$H/historia.cpp" -o "$E" -lfreetype -L"$D/lib" -Wl,-rpath,"$D/lib" -lOpenImageDenoise -lembree4 -pthread; fi
png() { ffmpeg -nostdin -v error -y -i "$1" "${1%.ppm}.png" && rm "$1"; }; export -f png; export E T
case $modo in
compila) echo "$E"; exit;;
medir) "$E" medir; exit;;
camera) for ((p=0;p<N;p++)); do "$E" camera $p $N > "$T/camera-$p.txt" & done; wait; for ((p=0;p<N;p++)); do cat "$T/camera-$p.txt"; done | sort -n; exit;;
prova) rm -rf "$T/prova"; mkdir -p "$T/prova"; printf '%s\n' "$@" | xargs -P $N -I{} bash -c '"$E" quadro "$T/prova/{}.ppm" {} && png "$T/prova/{}.ppm"'; echo "quadros em $T/prova"; exit;;
colide) for ((p=0;p<N;p++)); do "$E" colide $p $N & done; wait; echo "colisao: conferida (nada acima = camera livre)"; exit;;
folha) # um quadro a cada $1 (12) em folhas de 24 miniaturas: folha-1.png, folha-2.png...
  rm -rf "$T/folha"; mkdir -p "$T/folha"; for ((p=0;p<N;p++)); do "$E" amostra "$T/folha" $p $N ${1:-12} & done; wait; ls "$T"/folha/*.ppm | xargs -P $N -I{} bash -c 'png {}'
  if [ $F = 9x16 ]; then g=270:480; t=8x3; else g=480:270; t=6x4; fi; ffmpeg -nostdin -v error -y -pattern_type glob -i "$T/folha/a*.png" -vf "scale=$g,tile=$t:padding=6" "$T/folha/folha-%d.png"; echo "folhas em $T/folha (aCC-QQQ.png: cena CC, quadro QQQ)"; exit;;
rascunho|final) ;; *) sed -n 2,6p "$0"; exit 1;; esac
S=$T/cenas-$F-$modo; mkdir -p "$S/partes"; "$E" medir > "$S/q.txt"; P=${QUADROS:-8}
parte() { local o="$S/partes/$1"; [ "$o" -nt "$E" ] || { "$E" cena "$o.tmp.mp4" $2 $3 $4 && mv "$o.tmp.mp4" "$o"; }; }; export -f parte; export S
lista() { while read c n _; do k=$(( (n+P-1)/P )); for ((p=0;p<k;p++)); do printf "c%03d-%03d-de-%03d.mp4 %d %d %d\n" $c $p $k $c $p $k; done; done < "$S/q.txt"; }
# cena pesada pode estourar a memoria com todos os nucleos: o que caiu e refeito com menos partes por vez
lista | xargs -P $N -L1 bash -c 'parte "$@"' _ || { echo "algumas partes cairam: refazendo de 2 em 2"; lista | xargs -P 2 -L1 bash -c 'parte "$@"' _; }
while read c n _; do f=$(printf %03d $c); k=$(printf %03d $(( (n+P-1)/P ))); (cd "$S/partes"; ls c$f-*-de-$k.mp4 | sed "s/.*/file '&'/" > $f.txt); ffmpeg -nostdin -v error -y -f concat -safe 0 -i "$S/partes/$f.txt" -c copy "$S/cena-$f.mp4"
  v=$(ffprobe -v error -count_packets -select_streams v -show_entries stream=nb_read_packets -of csv=p=0 "$S/cena-$f.mp4"); [ "$v" = "$n" ] || { echo "cena $c: $v quadros, devia ter $n"; exit 1; }; done < "$S/q.txt"
(cd "$S"; while read c _; do printf "file 'cena-%03d.mp4'\n" $c; done < q.txt > lista.txt); ffmpeg -nostdin -v error -y -f concat -safe 0 -i "$S/lista.txt" -c copy "$S/mudo.mp4"; echo "pronto: $S/mudo.mp4"
