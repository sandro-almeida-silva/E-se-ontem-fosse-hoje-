# Cena de teste "sala viva" do ep. 12: gente andando por rotas, objetos carregados e passados de mão, 6 ângulos e transições.
import json, math, copy, os
D = os.path.dirname(os.path.abspath(__file__))
base = json.load(open(os.path.join(D, "../ep-12/planta.json")))
ep12 = json.load(open(os.path.join(D, "../ep-12/episodio.json")))
sala = copy.deepcopy(base["cenarios"]["sala"])
sala["objetos"] += [
    {"id": "caixa", "tipo": "caixa", "centro": [-0.3, -0.3], "tamanho": [0.34, 0.26, 0.24], "sobre": "mesa_borda"},
    {"id": "lata", "tipo": "lata", "centro": [0.35, -0.15], "tamanho": [0.14, 0.14, 0.18], "sobre": "mesa_borda", "exagero": "lata pequena de biscoito, de mão"},
    {"id": "cadeira2", "tipo": "cadeira", "centro": [0.95, -0.1], "tamanho": [0.45, 0.45, 0.9], "rotacao": -90, "assento": 0.45},
]
planta = {"personagens": base["personagens"], "cenarios": {"sala": sala}, "cenas": []}

def cam(*pts):
    return {"pontos": [{"t": t, "pos": list(p), "alvo": list(a), "fov": f, **({"roll": r} if r else {})} for t, p, a, f, r in pts]}
def at(i, de, acao, ate=None, rota=None, anda=None, seq=None, pose=None, assento=None, olha=None):
    d = {"id": i, "de": de, "acao": acao}
    if olha: d["olhaPara"] = olha
    if ate: d["ate"] = ate
    if rota: d["rota"] = rota
    if anda: d["anda"] = anda
    if seq: d["sequencia"] = [{"t": t, "acao": a} for t, a in seq]
    if pose: d["pose"] = pose; d["assento"] = assento
    return d
C = planta["cenas"]
def cena(**k):
    k.setdefault("frase", len(C) + 1); k["n"] = len(C) + 1
    k.setdefault("visiveis", [a["id"] for a in k["atores"]])
    C.append(k)

# 1. Plongée do canto: Davi entra com a caixa; Zefa borda sentada; Lari corre em volta da mesa
cena(cenario="sala", escala="medio", duracao=3.4, principal="davi",
     atores=[at("zefa", [0, 0.8], "borda uma toalha", pose="sentado", assento="cadeira_zefa", seq=[(0.6, "fala e gesticula")]),
             at("davi", [2.3, 0.4], "carrega a caixa", ate=[0.55, -1.0], rota=[[1.7, -0.95]], anda=[0, 0.85]),
             at("lari", [-1.6, 0.5], "corre e comemora", ate=[0.3, -2.3], rota=[[-1.6, -1.3]], anda=[0.05, 1])],
     visiveis=["davi", "zefa"],
     objetosMov={"caixa": {"mao": {"ator": "davi", "t": [0, 1.01]}}},
     camera=cam((0, [2.3, 2.45, -4.3], [-0.6, 0.5, -0.9], 52, 0), (1, [1.9, 2.35, -4.0], [-0.6, 0.55, -0.9], 52, 0)))
# 2. Travelling lateral: Davi chega à mesa e põe a caixa em cima
cena(cenario="sala", escala="medio", duracao=2.8, principal="davi",
     atores=[at("davi", [0.55, -1.0], "pousa a caixa na mesa", ate=[-0.3, -0.85], anda=[0, 0.5], seq=[(0.6, "aponta e fala")]),
             at("zefa", [0, 0.8], "borda uma toalha", pose="sentado", assento="cadeira_zefa")],
     objetosMov={"caixa": {"mao": {"ator": "davi", "t": [0, 0.58]}, "quadros": [{"t": 0.58, "centro": [-0.3, -0.42], "base": 0.95}, {"t": 0.7, "centro": [-0.3, -0.3], "base": 0.76}]}},
     camera=cam((0, [-2.0, 1.2, -3.6], [-1.3, 0.95, -0.9], 46, 0), (1, [-0.6, 1.15, -3.4], [-0.3, 0.95, -0.6], 46, 0)))
# 3. Contra-plongée: Zefa em pé ergue a lata de biscoito e ri
cena(cenario="sala", escala="close", duracao=2.6, principal="zefa", transicao="zoom",
     atores=[at("zefa", [0.45, -0.98], "pega a lata", seq=[(0.3, "ergue a lata"), (0.7, "ri")])],
     objetosMov={"lata": {"quadros": [{"t": 0, "centro": [0.35, -0.15], "base": 0.76}], "mao": {"ator": "zefa", "t": [0.22, 1.01]}}},
     camera=cam((0, [0.9, 0.42, -2.6], [0.45, 1.15, -0.75], 52, 0), (1, [0.6, 0.38, -2.4], [0.45, 1.2, -0.75], 52, 0)))
# 4. Sobre o ombro do Davi: Zefa fala e gesticula
cena(cenario="sala", escala="medio", duracao=2.6, principal="zefa", transicao="chicote",
     atores=[at("davi", [-1.0, -2.1], "cruza os braços e desconfia", olha="zefa", seq=[(0.6, "ri")]),
             at("zefa", [0.45, -0.98], "fala e gesticula", seq=[(0.55, "aponta e mostra")])],
     visiveis=["zefa"],
     camera=cam((0, [-1.5, 1.45, -3.5], [0.28, 1.12, -0.98], 30, 0), (1, [-1.45, 1.43, -3.4], [0.28, 1.12, -0.98], 30, 0)))
# 5. Detalhe: a lata passa da mão da Zefa para a do Davi
cena(cenario="sala", escala="detalhe", foco="maos:zefa", duracao=2.0,
     atores=[at("zefa", [0.25, -0.98], "dá a lata"), at("davi", [-0.35, -1.0], "pega a lata", seq=[(0.75, "fala e gesticula")])],
     objetosMov={"lata": {"mao": [{"ator": "zefa", "t": [0, 0.5]}, {"ator": "davi", "t": [0.5, 1.01]}]}},
     camera=cam((0, [0.6, 1.35, -2.0], [-0.05, 0.95, -0.9], 38, 0), (1, [0.25, 1.3, -1.9], [-0.1, 0.95, -0.9], 38, 0)))
# 6. Aberto girando: crianças correm em volta da mesa, Bia empurra a cadeira, Davi vai até a janela
cena(cenario="sala", escala="aberto", duracao=3.6, principal="bia", transicao="wipe",
     atores=[at("lari", [-1.5, -1.8], "corre e comemora", ate=[1.5, 1.3], rota=[[-1.7, 0.75], [-0.5, 1.05], [-0.3, 1.42], [0.9, 1.42]], anda=[0, 0.9]),
             at("bia", [1.75, 0.9], "empurra a cadeira", ate=[1.7, -1.3], anda=[0.1, 0.75], seq=[(0.75, "bate palmas e comemora")]),
             at("davi", [-0.5, -1.2], "carrega a lata", ate=[-0.4, 1.95], rota=[[-1.0, -0.2], [-0.6, 0.95]], anda=[0.15, 0.95]),
             at("zefa", [0.6, -0.98], "ri", seq=[(0.5, "bate palmas e comemora")])],
     visiveis=["zefa", "bia"],
     objetosMov={"lata": {"mao": {"ator": "davi", "t": [0, 1.01]}},
                 "cadeira2": {"quadros": [{"t": 0.3, "centro": [0.95, -0.1], "rotacao": -90}, {"t": 0.7, "centro": [1.0, -0.6], "rotacao": -50}]}},
     camera=cam((0, [-1.6, 1.9, -5.0], [0, 0.7, -0.2], 54, 0), (0.6, [0.2, 1.75, -5.4], [0, 0.75, -0.1], 54, -2), (1, [1.4, 1.8, -5.0], [0, 0.75, 0.0], 54, -3)))

# ---------- enquadramento automático: afasta a câmera até todos caberem inteiros no 9:16 ----------
VIS = ep12["visual"]
def medidas(i):
    f = planta["personagens"][i]; fo = VIS.get(i, {}).get("forma", {})
    cr = f["tipo"] == "crianca"; bt, bl = (0.85, 1.0) if cr else (1.1, 1.4)
    HH = f["altura"] / (1 + bt + bl); cab = HH * 0.52 * fo.get("cabeca", 1)
    extra = 0.35 if fo.get("cabelo") in ("coque", "topete", "cacho") else 0.05
    return {"topo": HH * (bt + bl) + cab * (1.84 + extra), "rc": cab * 1.15, "r": f["raio"]}
def caminho(a):
    return [a["de"], *a.get("rota", []), a.get("ate", a["de"])]
def proj(pos, alvo, fov, p, roll=0):
    f = [alvo[i] - pos[i] for i in range(3)]; n = math.sqrt(sum(x * x for x in f)); f = [x / n for x in f]
    up = [0, 1, 0]; r = [f[1] * up[2] - f[2] * up[1], f[2] * up[0] - f[0] * up[2], f[0] * up[1] - f[1] * up[0]]
    rn = math.sqrt(sum(x * x for x in r)); r = [x / rn for x in r]
    u = [r[1] * f[2] - r[2] * f[1], r[2] * f[0] - r[0] * f[2], r[0] * f[1] - r[1] * f[0]]
    v = [p[i] - pos[i] for i in range(3)]; z = sum(v[i] * f[i] for i in range(3))
    if z <= 0.05: return None
    th = math.tan(math.radians(fov) / 2); asp = 9 / 16
    x = sum(v[i] * r[i] for i in range(3)) / (z * th * asp); y = sum(v[i] * u[i] for i in range(3)) / (z * th)
    return (0.5 + x / 2, 0.5 - y / 2)
def ss(x):
    x = min(1, max(0, x)); return x * x * x * (x * (6 * x - 15) + 10)
def pos_em(a, t):
    c = caminho(a); segs = [math.dist(c[i - 1], c[i]) for i in range(1, len(c))]; L = sum(segs)
    if L < 1e-6: return c[0]
    t0, t1 = a.get("anda", [0, 1]); d = ss((t - t0) / max(1e-6, t1 - t0)) * L
    for i, sg in enumerate(segs):
        if d <= sg or i == len(segs) - 1:
            u = min(1, d / sg) if sg else 1
            return [c[i][0] + (c[i + 1][0] - c[i][0]) * u, c[i][1] + (c[i + 1][1] - c[i][1]) * u]
        d -= sg
def pontos(c, so_busto=False, ts=(0, 0.25, 0.5, 0.75, 1)):
    P = []
    for a in c["atores"]:
        if a["id"] not in c["visiveis"]: continue
        m = medidas(a["id"]); sent = a.get("pose") == "sentado"; topo = m["topo"] * (0.72 if sent else 1)
        for (x, z) in [pos_em(a, t) for t in ts]:
            for ang in range(8):
                ca, sa = math.cos(ang * math.pi / 4), math.sin(ang * math.pi / 4)
                P.append([x + ca * m["rc"], topo, z + sa * m["rc"]])
                P.append([x + ca * m["r"], topo * (0.55 if so_busto else 0), z + sa * m["r"]])
    return P
SALA = {"x": (-2.7, 2.7), "z": (-6.7, 2.2), "y": (0.25, 2.5)}
def dentro_sala(p):
    return SALA["x"][0] < p[0] < SALA["x"][1] and SALA["z"][0] < p[2] < SALA["z"][1] and SALA["y"][0] < p[1] < SALA["y"][1]
def enquadra(c, yaw, pitch, fov, alvo=None, margem=0.07, so_busto=False, ts=(0, 0.25, 0.5, 0.75, 1)):
    P = pontos(c, so_busto, ts)
    topo_max = max(p[1] for p in P)
    cabecas = [p for p in P if p[1] >= topo_max * 0.6]
    cx = sum(p[0] for p in P) / len(P); cz = sum(p[2] for p in P) / len(P)
    ys = [p[1] for p in P]; cy = (min(ys) + max(ys)) / 2; H = max(ys) - min(ys)
    for f in range(int(fov), 76, 3):
        for dy in (0, -0.12, -0.25, -0.38):
            al = alvo or [cx, cy + dy * H, cz]
            dv = [math.sin(math.radians(yaw)) * math.cos(math.radians(pitch)), math.sin(math.radians(pitch)), -math.cos(math.radians(yaw)) * math.cos(math.radians(pitch))]
            for d in [x * 0.05 for x in range(10, 200)]:
                pos = [al[i] + dv[i] * d for i in range(3)]
                if not dentro_sala(pos): break
                q = [proj(pos, al, f, p) for p in P]
                if not all(x and margem < x[0] < 1 - margem and margem < x[1] < 1 - margem for x in q): continue
                qc = [proj(pos, al, f, p) for p in cabecas]
                if all(x[1] < 0.58 for x in qc):
                    return [round(v, 3) for v in pos], [round(v, 3) for v in al], f
                break
    if pitch > 6: return enquadra(c, yaw, pitch - 4, fov, alvo, margem, so_busto, ts)
    if margem > 0.03: return enquadra(c, yaw, pitch, fov, alvo, margem - 0.02, so_busto, ts)
    raise SystemExit(f"cena {c['n']}: não cabe com yaw {yaw} pitch {pitch}")
def mira(c, pos, fov, so_busto, ts, margem=0.06):
    # câmera parada em "pos" que só gira (pan/tilt) e abre a lente o mínimo para caber todo mundo daquele instante
    P = pontos(c, so_busto, ts); topo_max = max(p[1] for p in P); cab = [p for p in P if p[1] >= topo_max * 0.6]
    cx = sum(p[0] for p in P) / len(P); cz = sum(p[2] for p in P) / len(P); ys = [p[1] for p in P]; cy = (min(ys) + max(ys)) / 2; H = max(ys) - min(ys)
    for f in range(int(fov), 68, 2):
        for dy in (0, -0.12, -0.25, -0.38):
            al = [cx, cy + dy * H, cz]
            q = [proj(pos, al, f, p) for p in P]
            if all(x and margem < x[0] < 1 - margem and margem < x[1] < 1 - margem for x in q) and all(proj(pos, al, f, p)[1] < 0.58 for p in cab):
                return [round(v, 3) for v in al], f
    return None
def camera_auto(c, yaw0, yaw1, pitch0, pitch1, fov, roll1=0, so_busto=False, segue=False):
    if segue:
        # acompanha quem anda girando a câmera (pan), com um leve deslocamento: rápido de ler e nunca acima de 1,2 m/s
        jan = ((0, (0, 0.1, 0.2, 0.3)), (0.5, (0.35, 0.5, 0.65)), (1, (0.7, 0.8, 0.9, 1)))
        pos, _, f0 = enquadra(c, (yaw0 + yaw1) / 2, (pitch0 + pitch1) / 2, fov, so_busto=so_busto, ts=(0.35, 0.5, 0.65))
        for recua in (0, 0.3, 0.6, 0.9, 1.2):
            al_m = enquadra(c, (yaw0 + yaw1) / 2, (pitch0 + pitch1) / 2, fov, so_busto=so_busto, ts=(0.35, 0.5, 0.65))[1]
            pos_r = [pos[i] + (pos[i] - al_m[i]) / max(1e-6, math.dist(pos, al_m)) * recua for i in range(3)]
            if not dentro_sala(pos_r): break
            r = [mira(c, pos_r, fov, so_busto, j) for _, j in jan]
            if all(r):
                f = max(x[1] for x in r)
                drift = [math.sin(math.radians(yaw1)) * 0.25, 0.05, 0.0]
                c["camera"] = cam(*[(t, [round(pos_r[i] + drift[i] * (t - 0.5) * 2, 3) for i in range(3)], x[0], f, roll1 if t == 1 else 0) for (t, _), x in zip(jan, r)])
                return
    p0, a0, f0 = enquadra(c, yaw0, pitch0, fov, so_busto=so_busto)
    p1, a1, f1 = enquadra(c, yaw1, pitch1, max(f0, fov), so_busto=so_busto)
    f = max(f0, f1)
    if f1 < f: p1, a1, f1 = enquadra(c, yaw1, pitch1, f, so_busto=so_busto)
    c["camera"] = cam((0, p0, a0, f, 0), (1, p1, a1, f, roll1))

# yaw 0 = câmera no lado -z olhando +z; pitch > 0 = câmera acima (plongée), < 0 = abaixo (contra-plongée)
camera_auto(C[0], 25, 5, 28, 24, 52, segue=True)                      # plongée do canto
camera_auto(C[1], -10, -30, 8, 10, 46, so_busto=True, segue=True)       # travelling lateral
camera_auto(C[2], 18, 10, -18, -20, 50, so_busto=True)     # contra-plongée
camera_auto(C[4], 25, 12, 30, 34, 40, so_busto=True)       # detalhe por cima das mãos
camera_auto(C[5], -30, 20, 24, 26, 56, roll1=-3, segue=True)           # aberto em arco
# variedade de movimento: o detalhe sobe por cima das mãos; a contra-plongée inclina acompanhando a lata
q = C[4]["camera"]["pontos"]; q[-1]["pos"] = list(q[0]["pos"]); q[-1]["alvo"] = list(q[0]["alvo"]); q[0]["pos"] = [q[0]["pos"][0], round(q[0]["pos"][1] - 0.35, 3), q[0]["pos"][2]]
q = C[2]["camera"]["pontos"]; q[-1]["pos"] = list(q[0]["pos"]); q[-1]["alvo"] = [q[0]["alvo"][0], round(q[0]["alvo"][1] + 0.22, 3), q[0]["alvo"][2]]
for c in C:
    if c["escala"] in ("medio", "detalhe", "close"): c["enquadramento"] = "busto"

json.dump(planta, open(os.path.join(D, "planta.json"), "w"), ensure_ascii=False, indent=1)
ep = copy.deepcopy(ep12)
ep["roteiro"] = [""] * len(C)
base_c = ep12["cenas"]["1"]
ep["cenas"] = {}
for c in C:
    m = copy.deepcopy(base_c); m.pop("telas", None); m.pop("textos", None)
    if c.get("transicao"): m["transicao"] = c.pop("transicao")
    ep["cenas"][str(c["n"])] = m
ep["objetos"] = {**ep12.get("objetos", {}), "lata": {"cor": "#c8362e"}, "caixa": {"cor": "#b27a46"}}
json.dump(planta, open(os.path.join(D, "planta.json"), "w"), ensure_ascii=False, indent=1)
json.dump(ep, open(os.path.join(D, "episodio.json"), "w"), ensure_ascii=False, indent=1)
print(len(C), "cenas", round(sum(c["duracao"] for c in C), 1), "s")
