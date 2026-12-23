#!/usr/bin/env python3
# Medidor de "quadro parado" (dica do tutorial de 23/12): mede quanto a imagem muda a cada meio segundo.
# Nota: média da diferença absoluta (0-255) entre quadros 0,5 s distantes, em cinza 72x128.
# Escala calibrada no ep.12 v3 (que o Sandro achou parado): trechos sem corte entre 3,5 e 20, mediana ~15.
# Regra: nos 5 s iniciais nenhum meio segundo abaixo do limiar; no vídeo todo, no máximo 10% abaixo.
# O movimento tem que vir da atuação: o validador já reprova câmera com tranco, então nota alta aqui
# não pode ser comprada com câmera tremendo.
# Uso: python3 ferramentas/checar-parado.py video.mp4 [limiar]
import subprocess, sys
arq = sys.argv[1]; LIM = float(sys.argv[2]) if len(sys.argv) > 2 else 5.0
CORTE = 30.0  # acima disto é corte de cena, não movimento: fica fora da mediana
W, H = 72, 128
raw = subprocess.run(["ffmpeg", "-loglevel", "error", "-i", arq, "-vf", f"fps=2,scale={W}:{H},format=gray", "-f", "rawvideo", "-"], capture_output=True, check=True).stdout
n = len(raw) // (W * H)
q = [raw[i * W * H:(i + 1) * W * H] for i in range(n)]
notas = [sum(abs(a - b) for a, b in zip(q[i], q[i + 1])) / (W * H) for i in range(n - 1)]
baixos = [i for i, x in enumerate(notas) if x < LIM]
abertura = [i for i in baixos if i < 10]
print("notas a cada 0,5 s:", " ".join(f"{x:.1f}" for x in notas))
sem = sorted(x for x in notas if x < CORTE)
med = sem[len(sem) // 2] if sem else 0
print(f"mediana sem os cortes {med:.1f} | abaixo de {LIM}: {len(baixos)}/{len(notas)} | na abertura (5 s): {len(abertura)}")
erros = []
if abertura: erros.append(f"abertura parada em {', '.join(f'{i / 2:.1f}s' for i in abertura)}")
if notas and len(baixos) / len(notas) > 0.1: erros.append(f"{len(baixos)} trechos parados ({100 * len(baixos) / len(notas):.0f}% do vídeo, máx 10%)")
print("REPROVADO: " + "; ".join(erros) if erros else "APROVADO: nada parado.")
sys.exit(1 if erros else 0)
