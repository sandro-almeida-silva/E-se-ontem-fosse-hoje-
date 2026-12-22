import json, math, os

# ---------- cenários ----------
def sala_zefa(papel=True):
    """Sala da Dona Zefa. Câmera sempre do lado -z (quem senta olha para -z)."""
    return {"limites": {"x": [-3, 3], "z": [-7.0, 2.5]}, "alturaTeto": 2.8, "objetos": [
        {"id": "tapete", "tipo": "tapete", "centro": [0, -0.2], "tamanho": [3.0, 2.8, 0.02]},
        {"id": "mesa_borda", "tipo": "mesa", "centro": [0, -0.1], "tamanho": [1.2, 0.8, 0.76]},
        {"id": "cadeira_zefa", "tipo": "cadeira", "centro": [0, 0.8], "tamanho": [0.45, 0.45, 0.9], "assento": 0.45},
        {"id": "aparador", "tipo": "balcao", "centro": [1.8, 2.1], "tamanho": [1.2, 0.5, 0.95]},
        {"id": "porta_retrato", "tipo": "placa", "alturaReal": [0.2, 0.5], "centro": [1.8, 2.1], "tamanho": [0.5, 0.04, 0.3], "sobre": "aparador"},
        {"id": "sofa", "tipo": "banco", "centro": [-1.6, 1.55], "tamanho": [1.5, 0.55, 0.5], "assento": 0.45},
        {"id": "estante", "tipo": "estante", "centro": [-2.4, 2.28], "tamanho": [0.9, 0.4, 1.9]},
        {"id": "janela", "tipo": "janela", "centro": [-0.9, 2.46], "tamanho": [1.1, 0.06, 1.0], "base": 1.0},
        {"id": "relogio", "tipo": "relogio", "centro": [0.45, 2.46], "tamanho": [0.4, 0.06, 0.4], "base": 1.7},
        {"id": "planta", "tipo": "planta", "centro": [2.6, 1.0], "tamanho": [0.5, 0.5, 0.9]},
        {"id": "quadro2", "tipo": "placa", "alturaReal": [0.2, 0.7], "centro": [1.8, 2.46], "tamanho": [0.4, 0.04, 0.35], "base": 1.6},
        {"id": "vaso", "tipo": "pote", "alturaReal": [0.2, 0.7], "centro": [-2.7, 0.4], "tamanho": [0.4, 0.4, 0.5]},
    ]}

def quarto_golpista():
    return {"limites": {"x": [-2.5, 2.5], "z": [-2.5, 2.5]}, "alturaTeto": 2.8, "objetos": [
        {"id": "mesa_g", "tipo": "mesa", "centro": [0, 0.2], "tamanho": [1.4, 0.7, 0.76]},
        {"id": "cadeira_g", "tipo": "cadeira", "centro": [0, 0.9], "tamanho": [0.45, 0.45, 0.9], "assento": 0.45},
        {"id": "tapete_g", "tipo": "tapete", "centro": [0, 0.5], "tamanho": [2.4, 2.4, 0.02]},
        {"id": "janela_g", "tipo": "janela", "centro": [-0.3, 2.46], "tamanho": [1.0, 0.06, 0.9], "base": 1.1},
        {"id": "estante_g", "tipo": "estante", "centro": [2.0, 2.2], "tamanho": [0.8, 0.4, 1.8]},
        {"id": "planta_g", "tipo": "planta", "centro": [-2.0, 0.6], "tamanho": [0.5, 0.5, 0.9]},
        {"id": "caixas", "tipo": "caixa", "centro": [-1.8, 2.0], "tamanho": [0.8, 0.6, 0.6]},
        {"id": "aviso_g", "tipo": "placa", "alturaReal": [0.2, 0.7], "centro": [1.2, 2.45], "tamanho": [0.95, 0.04, 0.4], "base": 1.3},
        {"id": "lampiao_g", "tipo": "lampiao", "centro": [-0.5, 0.2], "tamanho": [0.18, 0.18, 0.35], "sobre": "mesa_g"},
    ]}

planta = {
    "personagens": {
        "zefa": {"tipo": "idoso", "altura": 1.5, "raio": 0.31},
        "davi": {"tipo": "adulto", "altura": 1.82, "raio": 0.22},
        "lari": {"tipo": "crianca", "altura": 1.3, "raio": 0.22},
        "bia": {"tipo": "crianca", "altura": 1.15, "raio": 0.25},
        "golpista": {"tipo": "adulto", "altura": 1.68, "raio": 0.3},
    },
    "cenarios": {
        "sala": sala_zefa(),
        "golpista": quarto_golpista(),
        "rua": {"limites": {"x": [-10, 12], "z": [-9, 9]}, "externo": True, "objetos": [
            {"id": "casa_zefa", "tipo": "casa_terrea", "centro": [-4, -2], "tamanho": [5, 6, 3.6]},
            {"id": "casa_vizinha", "tipo": "casa_terrea", "centro": [-4, 6], "tamanho": [5, 6, 3.6]},
            {"id": "poste", "tipo": "poste", "centro": [1.5, 1.5], "tamanho": [0.25, 0.25, 6.5]},
            {"id": "burro", "tipo": "burro", "centro": [5.5, -0.5], "tamanho": [0.6, 1.5, 1.25]},
            {"id": "banco_rua", "tipo": "banco", "centro": [-0.2, -4.8], "tamanho": [1.4, 0.45, 0.5], "assento": 0.45},
            {"id": "carroca", "tipo": "carroca", "centro": [7.5, 5.5], "tamanho": [2.4, 1.2, 1.3]},
            {"id": "caixa_rua", "tipo": "caixa", "centro": [-0.2, 4.2], "tamanho": [0.7, 0.5, 0.45]},
            {"id": "casa_fundo", "tipo": "casa_terrea", "centro": [-4, -7.3], "tamanho": [5, 2.8, 3.6]},
        ]},
    },
    "cenas": [],
}
C = planta["cenas"]

def cam(*pts):
    return {"pontos": [{"t": t, "pos": p, "alvo": a, "fov": f} for t, p, a, f in pts]}

def push(pos, alvo, fov, d=0.25, fov2=None):
    """Câmera que se aproxima d metros do alvo (push-in lento)."""
    v = [alvo[i] - pos[i] for i in range(3)]
    n = math.sqrt(sum(x * x for x in v)) or 1
    p2 = [round(pos[i] + v[i] / n * d, 3) for i in range(3)]
    return cam((0, pos, alvo, fov), (1, p2, alvo, fov2 if fov2 is not None else fov))

def pull(pos, alvo, fov, d=0.25):
    return push(pos, alvo, fov, -d)


# ---------- ajuste automático da lente ----------
# O validador exige gente e foco inteiros no 9:16. Em vez de tentar fov na mão, calcula o fov mínimo que
# enquadra tudo (com folga) nos dois extremos da câmera e usa o maior entre ele e o fov pedido.
def _bases(cen):
    base = {}
    pend = list(cen["objetos"])
    g = 0
    while pend and g < 500:
        g += 1
        o = pend.pop(0)
        if o.get("sobre") and o["sobre"] not in base:
            pend.append(o); continue
        ap = next((x for x in cen["objetos"] if x["id"] == o.get("sobre")), None)
        base[o["id"]] = o.get("base", (base[ap["id"]] + ap["tamanho"][2]) if ap else 0)
    return base

def _th_needed(pos, alvo, pts, asp=9 / 16, lim=0.92):
    f = [alvo[i] - pos[i] for i in range(3)]
    n = math.sqrt(sum(x * x for x in f)); f = [x / n for x in f]
    r = [-f[2], 0, f[0]]; m = math.hypot(r[0], r[2]); r = [r[0] / m, 0, r[2] / m]
    u = [r[1] * f[2] - r[2] * f[1], r[2] * f[0] - r[0] * f[2], r[0] * f[1] - r[1] * f[0]]
    th = 0
    for p in pts:
        d = [p[i] - pos[i] for i in range(3)]
        z = sum(d[i] * f[i] for i in range(3))
        if z <= 0.1: return 9
        th = max(th, abs(sum(d[i] * r[i] for i in range(3))) / (z * asp * lim), abs(sum(d[i] * u[i] for i in range(3))) / (z * lim))
    return th

def ajustar(c):
    if c["escala"] == "close":
        return
    cen = planta["cenarios"][c["cenario"]]
    bases = _bases(cen)
    pts = []
    vis = c.get("visiveis")
    for a in c["atores"]:
        if vis is not None and a["id"] not in vis and vis == []:
            continue
        ficha = planta["personagens"][a["id"]]
        for xz in (a["de"], a.get("ate", a["de"])):
            for dx, dz in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                for y in (0, ficha["altura"]):
                    pts.append([xz[0] + dx * ficha["raio"], y, xz[1] + dz * ficha["raio"]])
    ids = list(c.get("objetosVisiveis", [])) + ([c["foco"]] if c.get("foco") and not str(c["foco"]).startswith("maos:") else [])
    for oid in ids:
        o = next(x for x in cen["objetos"] if x["id"] == oid)
        b = bases[oid]
        for sx in (-1, 1):
            for sz in (-1, 1):
                for y in (b, b + o["tamanho"][2]):
                    pts.append([o["centro"][0] + sx * o["tamanho"][0] / 2, y, o["centro"][1] + sz * o["tamanho"][1] / 2])
    if not pts:
        return
    need = 0
    for pt in c["camera"]["pontos"]:
        need = max(need, _th_needed(pt["pos"], pt["alvo"], pts))
    fov_need = math.degrees(2 * math.atan(need)) * 1.02
    for pt in c["camera"]["pontos"]:
        pt["fov"] = round(min(74, max(pt["fov"], fov_need)), 1)

def cena(**k):
    c = dict(n=len(C) + 1, **k)
    c.setdefault("lado", None)
    if c["lado"] is None: c.pop("lado")
    # planos abertos e médios da sala: câmera centrada no elenco e recuada o bastante para caber tudo no 9:16
    if c["cenario"] == "sala" and c["escala"] in ("aberto", "medio") and c["atores"]:
        ps = []
        for a in c["atores"]:
            fi = planta["personagens"][a["id"]]
            for xz in (a["de"], a.get("ate", a["de"])):
                for dx, dz in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                    for y in (0, fi["altura"]):
                        ps.append([xz[0] + dx * fi["raio"], y, xz[1] + dz * fi["raio"]])
        xs = [p[0] for p in ps]; zs = [p[2] for p in ps]
        cx, cz = (min(xs) + max(xs)) / 2, (min(zs) + max(zs)) / 2
        p0 = c["camera"]["pontos"][0]
        lado = c.pop("lado", None) or (0.35 if p0["pos"][0] >= cx else -0.35)
        alvoY = p0["alvo"][1]
        alvo = [round(cx, 3), alvoY, round(cz, 3)]
        alt = p0["pos"][1]
        meta = 58 if c["escala"] == "medio" else 64
        dist = 1.8
        while dist < 6.0:
            pos = [round(cx + lado, 3), alt, round(cz - dist, 3)]
            if math.degrees(2 * math.atan(_th_needed(pos, alvo, ps))) <= meta: break
            dist += 0.15
        pos = [round(cx + lado, 3), alt, round(cz - dist, 3)]
        c["camera"] = push(pos, alvo, 50 if c["escala"] == "medio" else 56, 0.3 if c["escala"] == "aberto" else 0.2)
    if str(c.get("foco", "")).startswith("maos:"):
        a = next(x for x in c["atores"] if x["id"] == c["foco"][5:])
        h = planta["personagens"][a["id"]]["altura"] * (0.72 if a.get("pose") == "sentado" else 1)
        lado = 0.45 if len(C) % 2 == 0 else -0.45
        pos = [round(a["de"][0] + lado, 3), round(h * 0.74, 3), round(a["de"][1] - (1.9 if a.get("pose") == "sentado" else 1.7), 3)]
        alvo = [round(a["de"][0], 3), round(h * 0.6, 3), round(a["de"][1], 3)]
        c["camera"] = push(pos, alvo, 46, 0.12)
    ajustar(c)
    C.append(c)

Z = [0, 0.8]  # Zefa sentada
def zefa_sent(acao): return {"id": "zefa", "de": Z, "pose": "sentado", "assento": "cadeira_zefa", "acao": acao}
H1 = [{"id": "mito", "caixa": [0.1, 0.06, 0.9, 0.17]}]
def hud(i): return [{"id": i, "caixa": [0.1, 0.06, 0.9, 0.17]}]

# F1 ---------------------------------------------------------------- gancho
cena(frase=1, cenario="sala", escala="aberto", duracao=3.0, principal="zefa",
     atores=[zefa_sent("borda uma toalha"), {"id": "lari", "de": [0.9, -0.9], "ate": [0.5, -0.9], "acao": "pede dinheiro"}],
     camera=push([1.6, 1.7, -2.2], [0.0, 1.0, 0.3], 56, 0.4))
cena(frase=1, cenario="sala", escala="medio", duracao=2.2, principal="zefa", lado=-2.6,
     atores=[zefa_sent("pergunta e mostra o papel"), {"id": "lari", "de": [1.0, -0.6], "acao": "recua assustada"}],
     camera=push([0.0, 1.4, -1.5], [0.2, 1.0, 0.5], 50, 0.2))
cena(frase=1, cenario="sala", escala="detalhe", foco="porta_retrato", duracao=2.0, atores=[], objetosVisiveis=["aparador", "porta_retrato"],
     camera=push([1.8, 1.5, -0.3], [1.8, 1.1, 2.1], 42, 0.15))
# F2 ----------------------------------------------------------------
cena(frase=2, cenario="sala", escala="medio", duracao=2.8, principal="zefa", acaoNarrada="esconde o papel",
     atores=[{"id": "zefa", "de": [0.9, 0.9], "ate": [0.9, 1.5], "acao": "pega o papel dobrado e esconde"}],
     camera=push([0.5, 1.5, -1.6], [1.0, 1.0, 1.3], 52, 0.2))
cena(frase=2, cenario="sala", escala="detalhe", foco="porta_retrato", duracao=2.4,
     atores=[{"id": "zefa", "de": [0.9, 1.5], "acao": "esconde o papel dobrado"}], visiveis=[],
     camera=push([1.8, 1.55, 0.7], [1.8, 1.1, 2.1], 38, 0.1))
# F3 ----------------------------------------------------------------
cena(frase=3, cenario="sala", escala="medio", duracao=2.8, principal="davi",
     atores=[{"id": "davi", "de": [-0.9, -0.7], "acao": "ri e levanta o celular"}, {"id": "lari", "de": [0.4, -0.8], "acao": "ri"}, {"id": "bia", "de": [1.0, -0.5], "acao": "ri"}],
     hud=hud("apps"), camera=push([-0.1, 1.5, -2.0], [0.0, 1.0, -0.7], 56, 0.2))
cena(frase=3, cenario="sala", escala="detalhe", foco="maos:davi", duracao=1.8,
     atores=[{"id": "davi", "de": [-0.9, -0.7], "acao": "mostra a tela do celular com 3 aplicativos"}], visiveis=[],
     camera=push([-0.4, 1.35, -1.6], [-0.9, 1.25, -0.7], 36, 0.1))
cena(frase=3, cenario="sala", escala="close", enquadramento="busto", duracao=1.8, principal="davi",
     atores=[{"id": "davi", "de": [-0.9, -0.7], "acao": "ri da vó"}],
     camera=push([-0.4, 1.55, -2.7], [-0.9, 1.5, -0.7], 40, 0.1))
# F4 ----------------------------------------------------------------
cena(frase=4, cenario="sala", escala="medio", duracao=2.6, principal="davi",
     atores=[{"id": "davi", "de": [-0.9, -0.7], "acao": "zomba da vó e gesticula"}, {"id": "lari", "de": [0.4, -0.8], "acao": "ri"}, {"id": "bia", "de": [1.0, -0.5], "acao": "ri"}],
     camera=push([0.4, 1.5, -2.0], [-0.2, 1.05, -0.7], 56, 0.2))
cena(frase=4, cenario="sala", escala="close", enquadramento="busto", duracao=2.0, principal="davi",
     atores=[{"id": "davi", "de": [-0.9, -0.7], "acao": "zomba falando"}],
     hud=hud("seg"), camera=push([-0.5, 1.55, -2.7], [-0.9, 1.5, -0.7], 40, 0.1))
cena(frase=4, cenario="sala", escala="medio", duracao=1.8, principal="zefa",
     atores=[zefa_sent("borda em silêncio"), {"id": "davi", "de": [-0.9, -0.7], "acao": "zomba falando"}],
     camera=push([0.8, 1.4, -1.5], [-0.2, 1.05, 0.2], 52, 0.15))
# F5 ----------------------------------------------------------------
cena(frase=5, cenario="sala", escala="aberto", duracao=2.6, principal="zefa", lado=-2.4,
     atores=[zefa_sent("borda uma toalha"), {"id": "davi", "de": [-1.1, -0.9], "acao": "ri"}, {"id": "lari", "de": [1.2, -0.8], "acao": "ri"}],
     camera=push([-1.5, 1.8, -2.2], [0.0, 1.0, 0.2], 58, 0.4))
cena(frase=5, cenario="sala", escala="detalhe", foco="maos:zefa", duracao=2.8,
     atores=[zefa_sent("borda uma toalha")], visiveis=[], hud=hud("flores"),
     camera=push([0.2, 1.3, -0.5], [0.0, 0.95, 0.5], 34, 0.1))
# F6 ----------------------------------------------------------------
cena(frase=6, cenario="sala", escala="medio", duracao=2.4, principal="davi",
     atores=[{"id": "davi", "de": [-0.8, -0.7], "acao": "faz um Pix com um toque no celular"}, {"id": "bia", "de": [0.5, -0.8], "acao": "olha"}],
     camera=push([0.1, 1.5, -2.0], [-0.4, 1.05, -0.7], 54, 0.2))
cena(frase=6, cenario="sala", escala="detalhe", foco="maos:davi", duracao=1.7,
     atores=[{"id": "davi", "de": [-0.8, -0.7], "acao": "toca na tela e confirma o Pix"}], visiveis=[],
     camera=push([-0.3, 1.35, -1.6], [-0.8, 1.2, -0.7], 34, 0.1))
cena(frase=6, cenario="sala", escala="aberto", duracao=2.4, principal="davi",
     atores=[{"id": "davi", "de": [-1.0, -0.7], "acao": "levanta o celular e vibra"}, {"id": "lari", "de": [0.3, -0.8], "acao": "aplaude"}, {"id": "bia", "de": [1.0, -0.6], "acao": "aplaude"}, zefa_sent("borda em silêncio")],
     camera=push([1.6, 1.8, -2.3], [0.0, 1.0, 0.1], 58, 0.4))
# F7 ----------------------------------------------------------------
cena(frase=7, cenario="rua", escala="aberto", duracao=2.4, atores=[], objetosVisiveis=["casa_zefa", "poste"],
     camera=push([10, 3.0, 3.5], [-2, 1.6, -0.5], 58, 0.4))
cena(frase=7, cenario="sala", escala="medio", duracao=2.6, principal="zefa",
     atores=[zefa_sent("lê a mensagem no celular")],
     hud=hud("r2800"), camera=push([-0.6, 1.4, -1.5], [0.0, 1.1, 0.7], 50, 0.2))
cena(frase=7, cenario="sala", escala="detalhe", foco="maos:zefa", duracao=2.2,
     atores=[zefa_sent("lê a mensagem no celular")], visiveis=[],
     camera=push([0.3, 1.3, -0.4], [0.0, 1.0, 0.6], 34, 0.1))
# F8 ----------------------------------------------------------------
cena(frase=8, cenario="golpista", escala="medio", duracao=2.4, principal="golpista",
     atores=[{"id": "golpista", "de": [0, 0.9], "pose": "sentado", "assento": "cadeira_g", "acao": "digita as mensagens"}],
     camera=push([0.7, 1.4, -1.5], [0.0, 1.05, 0.9], 52, 0.2))
cena(frase=8, cenario="sala", escala="medio", duracao=2.4, principal="davi",
     atores=[{"id": "davi", "de": [-0.8, -0.7], "acao": "lê a mensagem no celular"}, zefa_sent("borda em silêncio")],
     camera=push([0.2, 1.5, -2.0], [-0.3, 1.05, -0.3], 54, 0.2))
cena(frase=8, cenario="sala", escala="detalhe", foco="maos:davi", duracao=1.8,
     atores=[{"id": "davi", "de": [-0.8, -0.7], "acao": "lê a mensagem no celular"}], visiveis=[],
     camera=push([-0.3, 1.35, -1.6], [-0.8, 1.2, -0.7], 34, 0.1))
# F9 ----------------------------------------------------------------
cena(frase=9, cenario="sala", escala="medio", duracao=2.4, principal="davi",
     atores=[{"id": "davi", "de": [-0.8, -0.7], "acao": "tremendo digita a senha do Pix"}],
     hud=hud("r1500"), camera=push([0.0, 1.5, -2.0], [-0.8, 1.05, -0.7], 52, 0.2))
cena(frase=9, cenario="sala", escala="close", enquadramento="busto", duracao=1.7, principal="davi",
     atores=[{"id": "davi", "de": [-0.8, -0.7], "acao": "pálido e tremendo"}],
     camera=push([-0.4, 1.55, -2.7], [-0.8, 1.5, -0.7], 40, 0.1))
cena(frase=9, cenario="sala", escala="detalhe", foco="maos:davi", duracao=1.8,
     atores=[{"id": "davi", "de": [-0.8, -0.7], "acao": "tremendo digita a senha do Pix"}], visiveis=[],
     camera=push([-0.3, 1.35, -1.6], [-0.8, 1.2, -0.7], 34, 0.1))
# F10 ---------------------------------------------------------------
cena(frase=10, cenario="sala", escala="medio", duracao=3.0, principal="zefa", acaoNarrada="segura a mão do neto",
     atores=[{"id": "zefa", "de": [1.0, -0.8], "ate": [-0.2, -0.8], "acao": "segura a mão do neto"}, {"id": "davi", "de": [-0.8, -0.8], "acao": "tremendo digita a senha do Pix"}],
     camera=push([0.6, 1.5, -2.1], [0.0, 1.05, -0.8], 56, 0.2))
cena(frase=10, cenario="sala", escala="detalhe", foco="maos:zefa", duracao=2.2,
     atores=[{"id": "zefa", "de": [-0.2, -0.8], "acao": "mostra o papel com a pergunta"}], visiveis=[],
     camera=push([0.2, 1.3, -1.7], [-0.2, 1.15, -0.8], 34, 0.1))
cena(frase=10, cenario="sala", escala="detalhe", foco="maos:zefa", duracao=2.0,
     atores=[{"id": "zefa", "de": [-0.2, -0.8], "acao": "escreve a pergunta no celular"}], visiveis=[],
     camera=push([1.4, 1.4, -1.4], [-0.2, 1.2, -0.8], 34, 0.1))
# F11 ---------------------------------------------------------------
cena(frase=11, cenario="golpista", escala="medio", duracao=2.6, principal="golpista",
     atores=[{"id": "golpista", "de": [0, 0.9], "pose": "sentado", "assento": "cadeira_g", "acao": "tremendo de susto lê a pergunta no celular"}],
     hud=hud("golpe"), camera=push([-0.7, 1.4, -1.5], [0.0, 1.05, 0.9], 50, 0.2))
cena(frase=11, cenario="golpista", escala="detalhe", foco="maos:golpista", duracao=2.0,
     atores=[{"id": "golpista", "de": [0, 0.9], "pose": "sentado", "assento": "cadeira_g", "acao": "trava e larga o celular"}], visiveis=[],
     camera=push([0.4, 1.3, -0.4], [0.0, 1.0, 0.9], 36, 0.1))
cena(frase=11, cenario="sala", escala="medio", duracao=2.0, principal="zefa",
     atores=[{"id": "zefa", "de": [-0.2, -0.8], "acao": "lê o chat sem resposta"}, {"id": "davi", "de": [-0.9, -0.8], "acao": "respira aliviado"}],
     camera=push([0.5, 1.5, -2.1], [-0.4, 1.05, -0.8], 56, 0.2))
# F12 ---------------------------------------------------------------
cena(frase=12, cenario="sala", escala="medio", duracao=2.8, principal="zefa",
     atores=[{"id": "zefa", "de": [-0.2, -0.8], "acao": "fala e ergue o papel"}, {"id": "davi", "de": [-1.0, -0.8], "acao": "ouve de olhos arregalados"}, {"id": "lari", "de": [0.7, -0.7], "acao": "olha"}],
     hud=hud("familia"), camera=push([0.5, 1.5, -2.1], [-0.3, 1.05, -0.8], 56, 0.2))
cena(frase=12, cenario="sala", escala="close", enquadramento="busto", duracao=2.2, principal="zefa",
     atores=[{"id": "zefa", "de": [-0.2, -0.8], "acao": "explica falando"}],
     camera=push([0.3, 1.45, -2.25], [-0.2, 1.4, -0.8], 40, 0.1))
# F13 ---------------------------------------------------------------
cena(frase=13, cenario="sala", escala="medio", duracao=2.8, principal="zefa",
     atores=[{"id": "zefa", "de": [-0.2, -0.8], "acao": "liga para o número antigo no celular"}, {"id": "davi", "de": [-1.0, -0.8], "acao": "olha"}],
     hud=hud("antigo"), camera=push([0.5, 1.5, -2.1], [-0.3, 1.05, -0.8], 56, 0.2))
cena(frase=13, cenario="sala", escala="detalhe", foco="maos:zefa", duracao=2.4,
     atores=[{"id": "zefa", "de": [-0.2, -0.8], "acao": "toca na tela do celular para ligar"}], visiveis=[],
     camera=push([0.3, 1.35, -1.6], [-0.2, 1.2, -0.8], 34, 0.1))
# F14 ---------------------------------------------------------------
cena(frase=14, cenario="sala", escala="medio", duracao=2.6, principal="davi",
     atores=[{"id": "davi", "de": [-0.9, -0.8], "acao": "pede o papel emprestado falando"}, {"id": "zefa", "de": [0.0, -0.8], "acao": "dá o papel"}],
     camera=push([0.4, 1.5, -2.1], [-0.4, 1.05, -0.8], 56, 0.2))
cena(frase=14, cenario="sala", escala="detalhe", foco="maos:davi", duracao=2.4,
     atores=[{"id": "davi", "de": [-0.9, -0.8], "acao": "cola o papel atrás do celular"}], visiveis=[],
     camera=push([-0.4, 1.35, -1.7], [-0.9, 1.2, -0.8], 34, 0.1))
# F15 ---------------------------------------------------------------
cena(frase=15, cenario="sala", escala="aberto", duracao=5.4, principal="zefa",
     atores=[zefa_sent("borda sorrindo"), {"id": "davi", "de": [-1.0, -0.8], "acao": "mostra o papel colado no celular"}, {"id": "lari", "de": [0.5, -0.9], "acao": "cola o papel atrás do celular"}, {"id": "bia", "de": [1.2, -0.7], "acao": "cola o papel atrás do celular"}],
     camera=pull([0.6, 1.5, -1.9], [0.0, 1.0, -0.2], 56, 0.5))



# ---------- câmera variada e planos de mão apertados ----------
def _rot_y(v, ang):
    c, s_ = math.cos(ang), math.sin(ang)
    return [v[0] * c + v[2] * s_, v[1], -v[0] * s_ + v[2] * c]

def variar(c, estilo):
    p0 = c["camera"]["pontos"][0]
    pos, alvo, fov = list(p0["pos"]), list(p0["alvo"]), p0["fov"]
    v = [pos[i] - alvo[i] for i in range(3)]
    pos2, alvo2, roll = list(pos), list(alvo), 0
    if estilo == "arco":
        lado = 1 if (c["n"] % 2) else -1
        vv = _rot_y(v, lado * 0.2)
        pos2 = [alvo[i] + vv[i] for i in range(3)]
    elif estilo == "sobe":
        pos2[1] += 0.4; alvo2[1] += 0.12
    elif estilo == "recua":
        n = math.sqrt(sum(x * x for x in v)); pos2 = [pos[i] + v[i] / n * 0.5 for i in range(3)]
    elif estilo == "gira":
        roll = 3 if (c["n"] % 2) else -3
        n = math.sqrt(sum(x * x for x in v)); pos2 = [pos[i] - v[i] / n * 0.12 for i in range(3)]
    elif estilo == "inclina":
        alvo2[1] += 0.28
    else:
        return
    c["camera"] = cam((0, pos, alvo, fov), (1, [round(x, 3) for x in pos2], [round(x, 3) for x in alvo2], fov))
    c["camera"]["pontos"][1]["roll"] = roll
    c["estiloCamera"] = estilo

import os
_MAOS = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "maos.json"))) if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)), "maos.json")) else {}

def maos_apertado(c):
    aid = c["foco"][5:]
    m = _MAOS.get(str(c["n"]), {}).get(aid)
    a = next(x for x in c["atores"] if x["id"] == aid)
    if m is None:
        h = planta["personagens"][aid]["altura"]
        m = [a["de"][0], h * 0.58, a["de"][1] - 0.3]
    lado = 0.55 if c["n"] % 2 else -0.55
    alvo = [round(m[0], 3), round(m[1], 3), round(m[2], 3)]
    pos = [round(m[0] + lado, 3), round(m[1] + 0.18, 3), round(m[2] - 0.95, 3)]
    k = c["n"] % 3
    if k == 0:    # arco lateral
        pos2 = [round(m[0] + lado * 0.45, 3), round(m[1] + 0.1, 3), round(m[2] - 0.8, 3)]
    elif k == 1:  # empurra reto para a mão
        pos = [round(m[0] + lado * 0.3, 3), round(m[1] + 0.2, 3), round(m[2] - 1.1, 3)]
        pos2 = [round(m[0] + lado * 0.3, 3), round(m[1] + 0.2, 3), round(m[2] - 0.7, 3)]
    else:         # sobe olhando as mãos
        pos2 = [pos[0], round(m[1] + 0.55, 3), pos[2]]
    # câmera sempre bem acima do tampo de mesa/balcão (nunca dentro de objeto)
    pos[1] = max(pos[1], 1.25); pos2[1] = max(pos2[1], 1.2)
    c["camera"] = cam((0, pos, alvo, 32), (1, pos2, alvo, 30))

ESTILOS = ["arco", "empurra", "sobe", "recua", "gira", "inclina", "arco", "sobe"]
_k = 0
for c in C:
    if str(c.get("foco", "")).startswith("maos:"):
        maos_apertado(c); c["estiloCamera"] = "arco"; continue
    if c["cenario"] == "rua": continue
    est = ESTILOS[_k % len(ESTILOS)]; _k += 1
    if c["escala"] == "close": est = "gira" if _k % 2 else "empurra"
    variar(c, est)
    if c["escala"] != "close": ajustar(c)

# ---------- sequências de ações: ninguém fica parado enquanto a narração acontece ----------
SEQ = {
 1: {"lari": [(0.45, "gesticula pedindo dinheiro"), (0.8, "encolhe os braços com medo")]},
 2: {"zefa": [(0.5, "ergue o papel dobrado e pergunta")], "lari": [(0.5, "cruza os braços emburrada")]},
 4: {"zefa": [(0.6, "ajeita o papel atrás do porta-retrato")]},
 5: {"zefa": [(0.5, "ajeita o porta-retrato")]},
 6: {"davi": [(0.4, "mostra a tela do celular e ri"), (0.75, "gesticula zombando")], "lari": [(0.5, "bate palmas rindo")], "bia": [(0.3, "ri"), (0.7, "coça a cabeça rindo")]},
 7: {"davi": [(0.5, "toca na tela do celular")]},
 8: {"davi": [(0.5, "gesticula zombando")]},
 9: {"davi": [(0.35, "gesticula zombando"), (0.7, "dá de ombros zombando")], "lari": [(0.4, "bate palmas rindo")], "bia": [(0.5, "dá risada")]},
 10: {"davi": [(0.5, "gesticula zombando")]},
 11: {"zefa": [(0.5, "borda e balança a cabeça")], "davi": [(0.5, "dá de ombros zombando")]},
 12: {"zefa": [(0.5, "borda e ri baixinho")], "davi": [(0.5, "coça a cabeça")], "lari": [(0.5, "dá de ombros")]},
 13: {"zefa": [(0.5, "borda e puxa a linha")]},
 14: {"davi": [(0.5, "confirma o Pix no celular"), (0.8, "levanta o celular e vibra")], "bia": [(0.5, "aplaude")]},
 16: {"zefa": [(0.5, "borda sem levantar os olhos")], "davi": [(0.5, "levanta o celular e vibra")]},
 18: {"zefa": [(0.5, "lê a mensagem no celular e franze a testa")]},
 19: {"zefa": [(0.6, "rola a tela do celular")]},
 20: {"golpista": [(0.55, "esfrega as mãos rindo")]},
 21: {"davi": [(0.5, "toca na tela do celular")], "zefa": [(0.5, "borda e olha de lado")]},
 23: {"davi": [(0.5, "tremendo toca no botão do Pix")]},
 26: {"zefa": [(0.7, "ergue o papel dobrado")], "davi": [(0.7, "tremendo recua o celular")]},
 24: {"davi": [(0.4, "gesticula espantado")]},
 29: {"golpista": [(0.5, "gesticula em pânico")]},
 30: {"golpista": [(0.5, "esfrega o rosto")]},
 31: {"davi": [(0.5, "agradece juntando as mãos")], "zefa": [(0.5, "dá de ombros")]},
 32: {"zefa": [(0.35, "ergue o papel dobrado"), (0.7, "gesticula explicando")], "davi": [(0.5, "coça a cabeça")], "lari": [(0.5, "dá de ombros")]},
 33: {"zefa": [(0.5, "gesticula explicando")]},
 34: {"zefa": [(0.5, "toca na tela do celular e liga")], "davi": [(0.6, "gesticula espantado")]},
 36: {"davi": [(0.5, "gesticula pedindo")], "zefa": [(0.5, "dá o papel e sorri")]},
 37: {"davi": [(0.5, "alisa o papel colado")]},
 38: {"zefa": [(0.5, "borda e sorri")], "davi": [(0.5, "cola o papel atrás do celular")], "lari": [(0.4, "mostra o papel colado")], "bia": [(0.5, "dá risada")]},
}
for _n, _d in SEQ.items():
    for _a in C[_n - 1]["atores"]:
        if _a["id"] in _d:
            _a["sequencia"] = [{"t": t, "acao": ac} for t, ac in _d[_a["id"]]]

for _n in (2, 6, 9, 11, 26, 32):
    C[_n - 1]["escala"] = "aberto"

# ---------- encaixe na narração ----------
# Com a voz gravada, cada frase dura do início da sua 1ª palavra até o início da 1ª palavra da próxima
# (corte 0,1 s antes da palavra). As cenas de uma frase dividem esse tempo na proporção das durações
# acima. As fronteiras são calculadas em quadros inteiros para o corte cair no quadro certo.
_ep = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "episodio.json"), encoding="utf-8"))
if _ep.get("tempos"):
    FPS, CAUDA = 30, 1.3
    rot = [l.strip() for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "roteiro.txt"), encoding="utf-8") if l.strip()]
    ini, k = {}, 0
    for f, linha in enumerate(rot, 1):
        ini[f] = _ep["tempos"][k]["inicio"]
        k += len(linha.split())
    fim_voz = _ep["tempos"][-1]["fim"]
    corte = {f: (0.0 if f == 1 else max(0.0, ini[f] - 0.1)) for f in ini}
    corte[len(rot) + 1] = fim_voz + CAUDA
    for f in ini:
        cs = [c for c in C if c["frase"] == f]
        a, b = round(corte[f] * FPS), round(corte[f + 1] * FPS)
        tot = sum(c["duracao"] for c in cs)
        acc = 0.0
        q0 = a
        for c in cs:
            acc += c["duracao"]
            q1 = round(a + (b - a) * acc / tot)
            c["duracao"] = round((q1 - q0) / FPS, 4)
            q0 = q1

if not _ep.get("tempos"):
    # sem voz ainda: comprime para ~67 s (duração estimada da narração a 1,2x), em quadros inteiros
    k = 67.0 / sum(c["duracao"] for c in C)
    for c in C:
        c["duracao"] = round(round(c["duracao"] * k * 30) / 30, 4)

json.dump(planta, open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "planta.json"), "w"), ensure_ascii=False, indent=1)
print(len(C), "cenas", round(sum(c["duracao"] for c in C), 1), "s")
