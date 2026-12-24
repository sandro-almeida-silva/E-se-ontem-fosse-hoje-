#!/usr/bin/env python3
"""Cria historia.cpp e som.cpp na PASTA, que ja deve ter tempos.h e cortes.json (feitos por tempos.py).

nova_historia.py PASTA "Titulo da historia" [--palavras 0,7,12,18]     --palavras: a primeira palavra de cada cena da tabela aprovada
Nao sobrescreve arquivos que ja existem.
"""
import json, sys
from pathlib import Path
a = sys.argv[1:]
if len(a) < 2: sys.exit(__doc__)
p = Path(a[0]); ini = [int(x) for x in a[a.index('--palavras') + 1].split(',')] if '--palavras' in a else json.loads((p / 'cortes.json').read_text())
m = Path(__file__).resolve().parent.parent / 'assets' / 'modelo'; sai = ['CORTE', 'FUSAO', 'CHICOTE', 'CORTE', 'ESCURO']
cenas = '\n'.join(f'Cam3 cena{i + 1}(double t, double D) {{ return provisoria(t, D, {i}); }}  // palavras {n} em diante' for i, n in enumerate(ini))
lista = ', '.join(f'{{{n}, cena{i + 1}, {"CORTE" if i == len(ini) - 1 else sai[i % 5]}}}' for i, n in enumerate(ini))
for f in ('historia.cpp', 'som.cpp'):
    if (p / f).exists(): print('mantido, ja existia:', p / f); continue
    s = (m / f).read_text(encoding='utf8').replace('@TITULO@', a[1]).replace('//@CENAS@', cenas).replace('/*@LISTA@*/', lista).replace('@PALAVRAS@', ', '.join(map(str, ini)))
    (p / f).write_text(s, encoding='utf8'); print('criado:', p / f)
print(len(ini), 'cenas provisorias. Troque cada uma pela cena da tabela; nenhuma provisoria pode sobrar no video.')
