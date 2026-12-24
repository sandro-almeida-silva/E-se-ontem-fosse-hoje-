#!/bin/bash
cd "$(dirname "$0")"; B=../../../skills/animacao-e-se-ontem-fosse-hoje/assets/biblioteca; T=$TRABALHO; I="-I../codigo -I../codigo/linux -I$B -I/usr/include/freetype2"; O="-O2 -march=native -ffast-math -DTELA_L=540 -DTELA_A=960 -DTELA_TOPO=50"; g++ -w -std=c++20 $O -DPASTA_LETRAS="\"$PWD/../codigo/linux\"" $I ${1}.cpp -o $T/$1 -lfreetype -pthread
