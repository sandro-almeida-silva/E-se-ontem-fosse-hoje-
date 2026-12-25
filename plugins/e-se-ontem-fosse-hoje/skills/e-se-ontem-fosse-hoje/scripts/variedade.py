#!/usr/bin/env python3
"""Confere se o video varia de verdade: camera, lugar, passagem, ritmo e luz. Diz o que se repete e em que cena.

variedade.py PASTA [video.mp4]     com o video (rascunho serve), confere tambem luz e cor de cada cena
Usa as mesmas variaveis de renderizar.sh (FORMATO, MATERIAIS, TRABALHO). Sai com 1 se algo passou do limite.
Os limites saem da comparacao entre as formigas (o modelo) e a lagosta. Aviso nao e defeito: olhe a cena e decida.
"""
import math, re, subprocess, sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from os import cpu_count
from pathlib import Path
if len(sys.argv) < 2: sys.exit(__doc__)
aqui, p = Path(__file__).resolve().parent, Path(sys.argv[1]).resolve(); video = sys.argv[2] if len(sys.argv) > 2 else None
r = subprocess.run([str(aqui / 'renderizar.sh'), str(p), 'camera'], capture_output=True, text=True)
if r.returncode: sys.exit(r.stderr or r.stdout)
PASSA = ['corte', 'chicote', 'fusao', 'escuro', 'vulto', 'clarao', 'foco']

# ---------- em que lugar cada cena acontece: lido do codigo ----------
fontes = [f for f in list(p.glob('*.h')) + list(p.glob('*.cpp')) if f.name not in ('som.cpp', 'tempos.h')]
txt = '\n'.join(f.read_text(encoding='utf8') for f in fontes)
def blocos(s):  # nome -> corpo de cada funcao
    d = {}
    for m in re.finditer(r'^(?:inline |static )*(?:Cam3|void|double) (\w+)\(([^)]*)\)\s*\{', s, re.M):
        n, i = 1, m.end()
        while n and i < len(s): n += {'{': 1, '}': -1}.get(s[i], 0); i += 1
        d[m[1]] = (m[2], s[m.end():i])
    return d
func = blocos(txt); motor = '\n'.join(f.read_text(encoding='utf8') for f in (aqui.parent / 'assets/motor').glob('*.h'))
lugares = {n for s in (txt, motor) for n, (a, _) in blocos(s).items() if re.match(r'double t\b', a) and n not in ('baque', 'salto', 'treme', 'respira', 'rota', 'rota0') and not n.startswith('mar')} - {n for n, (a, b) in func.items() if 'rota(' in b}
lugares -= {n for n in lugares if any(re.search(r'\b' + q + r'\(', func.get(n, ('', ''))[1]) for q in lugares - {n})}  # quem chama um lugar e so um arranjo dele
def lugar(corpo, fundo=0):
    for n in re.findall(r'\b(\w+)\(', corpo):
        if n in ('mar', 'marDia', 'marTarde', 'marManha', 'marNublado'): return 'mar'
        if n in lugares: return n
        if fundo < 2 and n in func and n not in ('rota', 'cara', 'em', 'sentado'):
            q = lugar(func[n][1], fundo + 1)
            if q: return q
    return ''
nomes = [m[1] for m in re.finditer(r'\{\s*\d+\s*,\s*(\w+)', re.sub(r'//.*', '', txt[txt.index('vector<Cena> cenas()'):]))]

# ---------- medidas ----------
def tira(v):  # 7 numeros -> distancia, altura do quadro no alvo (m), angulo de cima/baixo e lado, em graus
    d = [v[i] - v[i + 3] for i in range(3)]; L = math.sqrt(sum(x * x for x in d)) or 1e-6
    return {'quadro': 2 * L * math.tan(math.radians(v[6] / 2)), 'alto': math.degrees(math.asin(d[1] / L)), 'lado': math.degrees(math.atan2(d[0], d[2]))}
cs = []
for i, x in enumerate(q for q in map(str.split, r.stdout.splitlines()) if len(q) == 25):
    v = [float(q) for q in x[4:]]; c = dict(n=int(x[0]), sai=PASSA[int(x[1])], ini=float(x[2]), dur=float(x[3]), a=tira(v[:7]), m=tira(v[7:14]), b=tira(v[14:])); c['nome'] = nomes[i] if i < len(nomes) else '?'
    c['lugar'] = lugar(func.get(c['nome'], ('', ''))[1]) or '?'; k = math.log2(c['b']['quadro'] / c['a']['quadro']); giro = abs((c['b']['lado'] - c['a']['lado'] + 180) % 360 - 180); sobe = c['b']['alto'] - c['a']['alto']
    c['giro'], c['zoom'] = giro, k; c['mov'] = 'arco' if giro > 25 else 'sobe/desce' if abs(sobe) > 14 else 'chega perto' if k < -.18 else 'recua' if k > .18 else 'quase parada' if giro < 8 else 'desliza'; cs.append(c)
if not cs: sys.exit('nenhuma cena lida')
N, ruim = len(cs), []; longa = N >= 30; pct = lambda q: round(100 * q / N)
def limite(ok, frase): print(('  ok     ' if ok else '  MUDAR  ') + frase); ok or ruim.append(frase)
print(f'{N} cenas, {cs[-1]["ini"] + cs[-1]["dur"]:.0f} s\n')

print('CAMERA')
iguais = [(a, b) for a, b in zip(cs, cs[1:]) if abs(math.log2(b['a']['quadro'] / a['b']['quadro'])) < .5 and abs(b['a']['alto'] - a['b']['alto']) < 10 and abs((b['a']['lado'] - a['b']['lado'] + 180) % 360 - 180) < 25]
limite(len(iguais) <= N * .08, f'{len(iguais)} cortes ({pct(len(iguais))}%) caem em enquadramento parecido (limite 8%)' + (': ' + ', '.join(f'{a["n"]}-{b["n"]}' for a, b in iguais) if iguais else ''))
mv = Counter(c['mov'] for c in cs); top, q = mv.most_common(1)[0]; limite(q <= N * .4, 'movimentos: ' + ', '.join(f'{k} {v}' for k, v in mv.most_common()) + f'. O mais usado tem {pct(q)}% (limite 40%)')
fila = [(a, b, c) for a, b, c in zip(cs, cs[1:], cs[2:]) if a['mov'] == b['mov'] == c['mov']]; limite(not fila, 'tres cenas seguidas com o mesmo movimento' + (': ' + ', '.join(f'{a["n"]}-{c["n"]} ({a["mov"]})' for a, _, c in fila) if fila else ': nenhuma'))
def alt(c): z = max((c[k]['alto'] for k in 'amb'), key=abs); return 'de cima' if z > 22 else 'de baixo' if z < -8 else 'na altura'
al = Counter(alt(c) for c in cs); limite(al['na altura'] <= N * .75, 'altura: ' + ', '.join(f'{k} {v}' for k, v in al.most_common()) + ' (na altura dos olhos, ate 75%)')
fr = sum(abs(c['m']['lado']) < 20 for c in cs); limite(fr <= N * .5, f'{fr} cenas ({pct(fr)}%) olham quase de frente para o cenario (limite 50%)')

print('\nLUGAR'); lg = Counter(c['lugar'] for c in cs); top, q = lg.most_common(1)[0]
limite(q <= N * (.25 if longa else .4), ', '.join(f'{k} {v}' for k, v in lg.most_common()) + f'. "{top}" ocupa {pct(q)}% (limite {25 if longa else 40}%)')

print('\nPASSAGEM'); ps = Counter(c['sai'] for c in cs[:-1]); print('         ' + ', '.join(f'{k} {v}' for k, v in ps.most_common()))
esp = [c for c in cs[:-1] if c['sai'] != 'corte']; rep = [(a, b) for a, b in zip(esp, esp[1:]) if a['sai'] == b['sai'] and b['n'] - a['n'] < (4 if longa else 2)]
limite(not rep, 'mesma passagem repetida perto demais' + (': ' + ', '.join(f'{a["n"]} e {b["n"]} ({a["sai"]})' for a, b in rep) if rep else ': nenhuma')); limite(ps['fusao'] <= N * .1, f'fusao em {pct(ps["fusao"])}% das cenas (limite 10%)')

print('\nRITMO'); ds = sorted(c['dur'] for c in cs); me = ds[N // 2]; dp = math.sqrt(sum((d - sum(ds) / N) ** 2 for d in ds) / N)
limite(dp >= (.35 if longa else .28) * me, f'cenas de {ds[0]:.1f} a {ds[-1]:.1f} s, metade abaixo de {me:.1f} s, variacao {100 * dp / me:.0f}% (minimo {35 if longa else 28}%)')
curta = lambda i: all(c['dur'] < 1.8 for c in cs[i:i + 3]); limite(any(curta(i) for i in range(N - 2)), 'pelo menos uma rajada de 3 cenas curtas (menos de 1,8 s)')
if longa: limite(any(c['dur'] >= 1.8 * me for c in cs), 'pelo menos um plano longo, para respirar')

if video:
    print('\nLUZ E COR'); W, A = 64, 36
    def le(c):
        d = subprocess.run(['ffmpeg', '-nostdin', '-v', 'error', '-ss', f'{c["ini"] + c["dur"] / 2:.3f}', '-i', video, '-frames:v', '1', '-vf', f'scale={W}:{A}:flags=area', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True).stdout
        px = [d[i:i + 3] for i in range(0, W * int(A * .78) * 3, 3)]; y = sorted(.2126 * r + .7152 * g + .0722 * b for r, g, b in px)
        if not y: return False
        c['esc'], c['cla'] = y[len(y) // 20], y[-len(y) // 20]; c['cor'] = [sum(q[j] for q in px) / len(px) for j in range(3)]; return True
    with ThreadPoolExecutor(cpu_count()) as ex:
        if not all(ex.map(le, cs)): sys.exit('nao li o video')
    ch = [c for c in cs if c['cla'] - c['esc'] < 95]; limite(len(ch) <= N * .1, f'{len(ch)} cenas sem claro e escuro de verdade (limite 10%)' + (': ' + ', '.join(str(c['n']) for c in ch) if ch else ''))
    se = [c for c in cs if c['esc'] > 60]; limite(len(se) <= N * .15, f'{len(se)} cenas sem preto no quadro (limite 15%)' + (': ' + ', '.join(str(c['n']) for c in se) if se else ''))
    md = [sum(c['cor']) / 3 for c in cs]; limite(max(md) - min(md) >= 70, f'do quadro mais escuro ({min(md):.0f}) ao mais claro ({max(md):.0f}); a diferenca deve passar de 70')

print('\nCENA A CENA (quadro: altura do que se ve no ponto de interesse, em metros)')
for c in cs: print(f'{c["n"]:3d} {c["nome"]:8s} {c["ini"]:6.1f}s {c["dur"]:4.1f}s  {c["lugar"]:12s} {c["mov"]:13s} {alt(c):10s} quadro {c["a"]["quadro"]:6.1f} > {c["b"]["quadro"]:6.1f}  sai: {c["sai"]}')
print(f'\n{len(ruim)} ponto(s) para mudar.' if ruim else '\nAPROVADO: o video varia.'); sys.exit(bool(ruim))
