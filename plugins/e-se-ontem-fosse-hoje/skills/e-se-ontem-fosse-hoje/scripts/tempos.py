#!/usr/bin/env python3
"""Segundo de cada palavra -> tempos.h (legendas de ate 3 palavras) e proposta de cortes.

tempos.py transcricao.json PASTA [--troca "17=1713,18=-,19=-,20=-"] [--sobra 1.0]
tempos.py --silencio voz.mp3 narracao.txt PASTA      sem transcricao: divide a fala pelas pausas (aproximado)

Aceita: [{palavra, ini, fim}], ElevenLabs ({words:[{text,start,end,type}]}) e Whisper ({segments:[{words:[...]}]}).
--troca: numero da palavra (a partir de 0) = texto da legenda; "-" junta a palavra com a anterior.
"""
import json, math, re, subprocess, sys
from pathlib import Path

def le(j):
    if isinstance(j, dict): j = j.get('words') or j.get('palavras') or [w for s in j.get('segments', []) for w in s.get('words', [])]
    r = []
    for w in j:
        if w.get('type', 'word') != 'word': continue
        t = next((w[k] for k in ('palavra', 'text', 'word') if k in w), '').strip()
        a = next(w[k] for k in ('ini', 'inicio', 'start') if k in w); b = next(w[k] for k in ('fim', 'end') if k in w)
        if t: r.append([t, float(a), float(b)])
    return r

def por_silencio(audio, texto):
    e = subprocess.run(['ffmpeg', '-nostdin', '-hide_banner', '-i', audio, '-af', 'silencedetect=n=-35dB:d=0.18', '-f', 'null', '-'], capture_output=True, text=True).stderr
    h, m, s = re.search(r'Duration: (\d+):(\d+):([\d.]+)', e).groups(); dur = int(h) * 3600 + int(m) * 60 + float(s)
    ini = [float(x) for x in re.findall(r'silence_start: (-?[\d.]+)', e)]; fim = [float(x) for x in re.findall(r'silence_end: ([\d.]+)', e)]
    fim += [dur] * (len(ini) - len(fim)); fala, p = [], 0.
    for a, b in zip(ini, fim):
        if a - p > .05: fala.append((p, a))
        p = b
    if dur - p > .05: fala.append((p, dur))
    ps = Path(texto).read_text(encoding='utf8').split(); peso = [len(re.sub(r'\W', '', x)) + 1.5 for x in ps]; k = sum(b - a for a, b in fala) / sum(peso)
    def real(x):
        for a, b in fala:
            if x <= b - a + 1e-9: return a + x
            x -= b - a
        return fala[-1][1]
    r, x = [], 0.
    for w, q in zip(ps, peso): r.append([w, real(x + 1e-6), real(x + q * k)]); x += q * k
    return r

def c(s): return 'L"' + s.replace('\\', '').replace('"', '') + '"'

def main():
    a = sys.argv[1:]; troca, sobra = {}, 1.0
    if '--troca' in a: i = a.index('--troca'); troca = {int(x.split('=')[0]): x.split('=')[1] for x in a[i + 1].split(',')}; del a[i:i + 2]
    if '--sobra' in a: i = a.index('--sobra'); sobra = float(a[i + 1]); del a[i:i + 2]
    if a and a[0] == '--silencio': P = por_silencio(a[1], a[2]); pasta = Path(a[3]); print('AVISO: tempos aproximados pelas pausas; confira a olho antes do final.')
    elif len(a) == 2: P = le(json.loads(Path(a[0]).read_text(encoding='utf8'))); pasta = Path(a[1])
    else: sys.exit(__doc__)
    ponto = lambda t: re.search(r'[.,;:!?…]$', t); fim = math.ceil((P[-1][2] + sobra) * 24) / 24
    g = []
    for n, (t, i, f) in enumerate(P):
        if troca.get(n) == '-' and g: g[-1][-1][1] = f; continue
        s = troca.get(n, t); s = re.sub(r'[.,;:"“”]', '', s).upper(); letras = sum(len(x[2]) for x in g[-1]) if g else 0
        if not g or len(g[-1]) >= 3 or letras + len(s) > 15 or ponto(P[n - 1][0]) or i - P[n - 1][2] > .25: g.append([])
        g[-1].append([i, f, s])
    h = ['// Segundo de cada palavra na voz e grupos da legenda. Gerado por tempos.py; nao edite a mao.', '#pragma once', '#include <string>', '#include <vector>', f'const double FIM = {fim:.4f};  // duracao do video, em segundos',
         'struct Palavra { double ini, fim; std::wstring txt; };', 'const double PALAVRA_INI[] = {' + ', '.join(f'{p[1]:.3f}' for p in P) + '};', 'inline const std::vector<std::vector<Palavra>>& legendas() { static const std::vector<std::vector<Palavra>> v = {']
    h += ['    {' + ', '.join(f'{{{i:.3f}, {f:.3f}, {c(s)}}}' for i, f, s in q) + '},' for q in g] + ['}; return v; }', '']
    pasta.mkdir(parents=True, exist_ok=True); (pasta / 'tempos.h').write_text('\n'.join(h), encoding='utf8')
    # corte proposto: na pontuacao, com pelo menos 1,6 s; oracao de mais de 3,6 s e dividida antes de "que", "e", "para"... perto do meio
    ini = [0]
    for n in range(1, len(P)):
        if ponto(P[n - 1][0]) and P[n][1] - P[ini[-1]][1] >= 1.6 and fim - P[n][1] >= 1.6: ini.append(n)
    liga = {'que', 'e', 'mas', 'para', 'pra', 'porque', 'quando', 'até', 'com', 'na', 'no', 'em', 'um', 'uma', 'onde', 'como'}; k = 0
    while k < len(ini):
        x, y = ini[k], ini[k + 1] if k + 1 < len(ini) else len(P); t0, t1 = P[x][1], P[y][1] if y < len(P) else fim
        op = [n for n in range(x + 2, y - 1) if P[n][1] - t0 >= 1.5 and t1 - P[n][1] >= 1.5 and re.sub(r'\W', '', P[n][0].lower()) in liga]
        if t1 - t0 > 3.4 and op: ini.insert(k + 1, min(op, key=lambda n: abs(P[n][1] - (t0 + t1) / 2)))
        else: k += 1
    L = [f'# Tempos de {pasta.name}', '', f'{len(P)} palavras, {fim:.2f} s de video, {len(ini)} cenas propostas.', '', '| Cena | Palavras | Início (s) | Dura (s) | Narração |', '|---|---|---|---|---|']
    for k, n in enumerate(ini):
        m = ini[k + 1] if k + 1 < len(ini) else len(P); t0 = P[n][1] if k else 0; t1 = P[m][1] if m < len(P) else fim
        L.append(f'| {k + 1} | {n} a {m - 1} | {t0:.2f} | {t1 - t0:.2f} | {" ".join(p[0] for p in P[n:m])} |')
    L += ['', '## Palavras', '', '| Nº | Palavra | Início | Fim |', '|---|---|---|---|'] + [f'| {n} | {t} | {i:.2f} | {f:.2f} |' for n, (t, i, f) in enumerate(P)]
    (pasta / 'tempos.md').write_text('\n'.join(L) + '\n', encoding='utf8'); (pasta / 'cortes.json').write_text(json.dumps(ini))
    print('\n'.join(L[2:6 + len(ini)])); curtas = [n for n, p in enumerate(P) if p[2] - p[1] < .04]
    if curtas: print('CONFERIR, palavras curtas demais:', curtas)
main()
