# Junta os quadros da prova numa folha de contato numerada (tempo em segundos em cada quadro).
# Uso: python3 ferramentas/folha-de-contato.py out/prova-ep-10 [colunas=10]
import sys, glob, os
from PIL import Image, ImageDraw
pasta = sys.argv[1]; cols = int(sys.argv[2]) if len(sys.argv) > 2 else 10
arqs = sorted(glob.glob(os.path.join(pasta, "q*.jpg")))
ims = [Image.open(a) for a in arqs]
w, h = ims[0].size
linhas = (len(ims) + cols - 1) // cols
folha = Image.new("RGB", (w * cols, h * linhas), "white")
for i, (im, a) in enumerate(zip(ims, arqs)):
    x, y = (i % cols) * w, (i // cols) * h
    folha.paste(im, (x, y))
    q = int(os.path.basename(a)[1:6])
    d = ImageDraw.Draw(folha); d.rectangle([x, y, x + 64, y + 18], fill="black"); d.text((x + 4, y + 3), f"{q/30:.1f}s", fill="yellow")
folha.save(os.path.join(pasta, "folha.jpg"), quality=85)
print("folha:", os.path.join(pasta, "folha.jpg"), len(ims), "quadros")
