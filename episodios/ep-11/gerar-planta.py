import json, math, os

# ---------- cenários ----------
def cozinha_nena(lata, noite=False):
    """Cozinha da roça. lata: 'carne' (sem banha) ou 'banha' (coberta de gordura)."""
    objs = [
        {"id": "fogao", "tipo": "fogao_lenha", "centro": [-1.9, -2.0], "tamanho": [1.0, 0.7, 0.9]},
        {"id": "panela_carne", "tipo": "panela", "centro": [-2.1, -2.0], "tamanho": [0.42, 0.42, 0.22], "sobre": "fogao"},
        {"id": "mesa", "tipo": "mesa", "centro": [0.4, -1.0], "tamanho": [1.6, 0.8, 0.76]},
        {"id": "lata_banha" if lata == "banha" else "lata_carne", "tipo": "lata", "centro": [0.3, -1.0], "tamanho": [0.42, 0.42, 0.45], "sobre": "mesa"},
        {"id": "bancada", "tipo": "bancada", "centro": [-2.7, 0.3], "tamanho": [0.5, 1.6, 0.9]},
    ]
    if noite:
        objs.append({"id": "lampiao", "tipo": "lampiao", "centro": [0.9, -1.15], "tamanho": [0.18, 0.18, 0.35], "sobre": "mesa"})
    return {"limites": {"x": [-3, 3], "z": [-2.5, 2.5]}, "alturaTeto": 2.8, "objetos": objs}

def cozinha_tito(estado):
    """Cozinha moderna do Tito. estado: cheio | apagado | poca | final."""
    fx = -0.5 if estado == "final" else 0
    fz = {"cheio": "freezer_aberto", "apagado": "freezer_apagado", "poca": "freezer_poca", "final": "freezer_ligado"}[estado]
    objs = [
        {"id": fz, "tipo": "freezer", "centro": [fx, -1.9], "tamanho": [1.3, 0.7, 0.88]},
        {"id": "balcao", "tipo": "balcao", "centro": [0.7 if estado == "final" else 1.9, -1.9], "tamanho": [0.8 if estado == "final" else 1.0, 0.6, 0.92]},
    ]
    if estado == "poca":
        objs.append({"id": "lixeira_carne", "tipo": "lixeira", "alturaReal": [0.4, 0.8], "centro": [-1.7, -1.2], "tamanho": [0.5, 0.5, 0.7]})
    if estado == "final":
        objs.append({"id": "lata_fechada", "tipo": "lata", "centro": [0.7, -1.9], "tamanho": [0.42, 0.42, 0.45], "sobre": "balcao"})
    return {"limites": {"x": [-2.5, 2.5], "z": [-2.5, 2.5]}, "alturaTeto": 2.8, "objetos": objs}

planta = {
    "personagens": {
        "nena": {"tipo": "idoso", "altura": 1.55, "raio": 0.27},
        "tito": {"tipo": "adulto", "altura": 1.78, "raio": 0.27},
    },
    "cenarios": {
        "cozinha_nena": cozinha_nena("carne"),
        "cozinha_nena_banha": cozinha_nena("banha"),
        "cozinha_nena_noite": cozinha_nena("banha", noite=True),
        "tito_cheio": cozinha_tito("cheio"),
        "tito_apagado": cozinha_tito("apagado"),
        "tito_poca": cozinha_tito("poca"),
        "tito_final": cozinha_tito("final"),
        "rua_apagao": {"limites": {"x": [-10, 12], "z": [-9, 9]}, "externo": True, "objetos": [
            {"id": "casa_tito", "tipo": "casa_terrea", "centro": [-4, -2], "tamanho": [5, 6, 3.6]},
            {"id": "casa_vizinha", "tipo": "casa_terrea", "centro": [-4, 6], "tamanho": [5, 6, 3.6]},
            {"id": "poste", "tipo": "poste", "centro": [1.5, 1.5], "tamanho": [0.25, 0.25, 6.5]},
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
    ajustar(c)
    C.append(c)

# F1 ----------------------------------------------------------------
cena(frase=1, cenario="cozinha_nena", escala="aberto", duracao=4.4, principal="nena",
     atores=[{"id": "nena", "de": [-1.9, -1.3], "acao": "mexe a carne na panela"}],
     hud=[{"id": "mito", "caixa": [0.1, 0.06, 0.9, 0.17]}],
     camera=push([0.4, 1.9, 2.2], [-1.2, 0.95, -1.3], 56, 0.4))
# F2 ----------------------------------------------------------------
cena(frase=2, cenario="cozinha_nena", escala="medio", duracao=2.9, principal="nena", acaoNarrada="frita a carne",
     atores=[{"id": "nena", "de": [-1.9, -1.3], "acao": "mexe a carne na panela"}],
     camera=push([-0.3, 1.5, 1.2], [-1.9, 1.0, -1.4], 48, 0.25))
cena(frase=2, cenario="cozinha_nena", escala="detalhe", foco="panela_carne", duracao=2.5,
     atores=[{"id": "nena", "de": [-1.9, -1.3], "acao": "mexe a carne na panela"}], visiveis=[],
     camera=push([-0.4, 1.45, -1.9], [-2.1, 0.95, -2.0], 40, 0.1))
# F3 ----------------------------------------------------------------
cena(frase=3, cenario="cozinha_nena", escala="medio", duracao=3.0, principal="nena", acaoNarrada="arruma a carne na lata",
     atores=[{"id": "nena", "de": [-1.9, -1.3], "ate": [-0.8, -1.0], "acao": "tira a carne com a escumadeira"}],
     camera=push([-0.2, 1.5, 1.8], [-1.3, 1.0, -1.1], 52, 0.2))
cena(frase=3, cenario="cozinha_nena", escala="detalhe", foco="lata_carne", duracao=2.4,
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "arruma a carne na lata"}], visiveis=[],
     camera=push([0.3, 2.0, 0.4], [0.3, 1.1, -0.95], 38, 0.1))
# F4 ----------------------------------------------------------------
cena(frase=4, cenario="cozinha_nena_banha", escala="medio", duracao=2.6, principal="nena", acaoNarrada="despeja a banha",
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "despeja a banha quente na lata"}],
     camera=push([0.8, 1.5, 1.6], [-0.2, 1.0, -1.0], 50, 0.2))
cena(frase=4, cenario="cozinha_nena_banha", escala="detalhe", foco="lata_banha", duracao=2.1,
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "despeja a banha quente na lata"}], visiveis=[],
     camera=push([0.3, 2.0, 0.4], [0.3, 1.1, -0.95], 38, 0.1))
# F5 ----------------------------------------------------------------
cena(frase=5, cenario="cozinha_nena_banha", escala="medio", duracao=3.2, principal="tito",
     atores=[{"id": "tito", "de": [0.0, 0.1], "acao": "ri da lata"}, {"id": "nena", "de": [-0.8, -1.0], "acao": "cruza os braços"}],
     camera=push([0.3, 1.6, 2.2], [-0.4, 1.0, -0.45], 52, 0.2))
cena(frase=5, cenario="cozinha_nena_banha", escala="close", enquadramento="busto", duracao=2.2, principal="tito",
     atores=[{"id": "tito", "de": [0.0, 0.1], "acao": "ri da lata"}],
     camera=push([-0.3, 1.5, 1.9], [0.0, 1.45, 0.1], 34, 0.1))
# F6 ----------------------------------------------------------------
cena(frase=6, cenario="tito_cheio", escala="medio", duracao=2.8, principal="tito", acaoNarrada="empilha a carne no freezer",
     atores=[{"id": "tito", "de": [0, -1.2], "acao": "empilha a carne no freezer"}],
     camera=push([-1.2, 1.5, 1.6], [0, 1.0, -1.5], 50, 0.2))
cena(frase=6, cenario="tito_cheio", escala="detalhe", foco="freezer_aberto", duracao=2.3,
     atores=[{"id": "tito", "de": [-0.9, -0.9], "acao": "tira uma foto do freezer cheio"}], visiveis=[],
     camera=push([1.4, 1.7, -0.6], [0, 0.9, -1.9], 42, 0.1))
# F7 ----------------------------------------------------------------
cena(frase=7, cenario="rua_apagao", escala="aberto", duracao=4.7, atores=[], objetosVisiveis=["casa_tito", "poste"],
     hud=[{"id": "sem_luz", "caixa": [0.1, 0.06, 0.9, 0.17]}],
     camera=push([10, 3.2, 3.5], [-2, 1.6, -0.5], 58, 0.4))
# F8 ----------------------------------------------------------------
cena(frase=8, cenario="tito_apagado", escala="medio", duracao=3.0, principal="tito",
     atores=[{"id": "tito", "de": [0, -1.2], "acao": "vigia o freezer com a lanterna"}],
     hud=[{"id": "48h", "caixa": [0.1, 0.06, 0.9, 0.17]}],
     camera=push([-1.3, 1.5, 1.4], [0, 1.0, -1.5], 50, 0.2))
cena(frase=8, cenario="tito_apagado", escala="detalhe", foco="freezer_apagado", duracao=2.4,
     atores=[{"id": "tito", "de": [-0.9, -0.9], "acao": "vigia a porta"}], visiveis=[],
     camera=push([0.9, 1.5, 0.0], [0, 0.8, -1.9], 40, 0.1))
# F9 ----------------------------------------------------------------
cena(frase=9, cenario="tito_poca", escala="medio", duracao=3.0, principal="tito", acaoNarrada="abre o freezer",
     atores=[{"id": "tito", "de": [0, -1.2], "acao": "abre o freezer"}],
     hud=[{"id": "5dia", "caixa": [0.1, 0.06, 0.9, 0.17]}],
     camera=push([-1.2, 1.5, 1.6], [0, 1.0, -1.5], 50, 0.2))
cena(frase=9, cenario="tito_poca", escala="detalhe", foco="freezer_poca", duracao=2.4,
     atores=[{"id": "tito", "de": [-0.9, -0.9], "acao": "abre o freezer"}], visiveis=[],
     camera=push([0.9, 1.7, 0.0], [0, 0.85, -1.9], 42, 0.1))
# F10 ---------------------------------------------------------------
cena(frase=10, cenario="cozinha_nena_noite", escala="medio", duracao=3.0, principal="nena", acaoNarrada="abre a lata",
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "abre a lata"}],
     camera=push([0.8, 1.5, 1.6], [-0.2, 1.0, -1.0], 50, 0.2))
cena(frase=10, cenario="cozinha_nena_noite", escala="detalhe", foco="lata_banha", duracao=2.4,
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "tira um pedaço de carne da lata"}], visiveis=[],
     camera=push([0.3, 2.0, 0.4], [0.3, 1.1, -0.95], 38, 0.1))
# F11 ---------------------------------------------------------------
cena(frase=11, cenario="cozinha_nena_noite", escala="medio", duracao=2.6, principal="nena",
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "mostra a lata"}],
     camera=push([-0.4, 1.5, 1.8], [-0.3, 1.0, -1.0], 50, 0.2))
cena(frase=11, cenario="cozinha_nena_noite", escala="detalhe", foco="lata_banha", duracao=2.5,
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "mostra a lata"}], visiveis=[],
     hud=[{"id": "banha_tampa", "caixa": [0.1, 0.06, 0.9, 0.17]}],
     camera=push([0.3, 2.0, 0.4], [0.3, 1.1, -0.95], 36, 0.1))
# F12 ---------------------------------------------------------------
cena(frase=12, cenario="cozinha_nena_banha", escala="medio", duracao=2.0, principal="tito",
     atores=[{"id": "tito", "de": [0.0, 0.1], "acao": "pede um prato"}, {"id": "nena", "de": [-0.8, -1.0], "acao": "serve o prato"}],
     camera=push([0.3, 1.6, 2.2], [-0.4, 1.0, -0.45], 52, 0.2))
cena(frase=12, cenario="tito_poca", escala="medio", duracao=1.9, principal="tito", acaoNarrada="joga a carne no lixo",
     atores=[{"id": "tito", "de": [-1.0, -0.5], "acao": "joga a carne no lixo"}],
     camera=push([0.8, 1.5, 1.4], [-1.2, 0.9, -1.0], 50, 0.2))
cena(frase=12, cenario="tito_poca", escala="detalhe", foco="lixeira_carne", duracao=1.5,
     atores=[{"id": "tito", "de": [-1.0, -0.5], "acao": "joga a carne no lixo"}], visiveis=[],
     camera=push([0.4, 1.5, -1.5], [-1.7, 0.7, -1.2], 40, 0.1))
# F13 ---------------------------------------------------------------
cena(frase=13, cenario="cozinha_nena_banha", escala="medio", duracao=5.1, principal="nena",
     atores=[{"id": "nena", "de": [-0.8, -1.0], "acao": "serve a carne"}],
     hud=[{"id": "regra", "caixa": [0.1, 0.06, 0.9, 0.17]}],
     camera=push([0.3, 1.6, 2.2], [-0.4, 1.0, -0.45], 52, 0.3))
# F14 ---------------------------------------------------------------
cena(frase=14, cenario="tito_final", escala="aberto", duracao=5.1, principal="tito",
     atores=[{"id": "tito", "de": [1.15, -1.0], "acao": "olha a lata de banha"}],
     camera=pull([0.0, 1.9, 1.8], [0.6, 0.9, -1.7], 62, 0.3))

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

json.dump(planta, open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "planta.json"), "w"), ensure_ascii=False, indent=1)
print(len(C), "cenas", round(sum(c["duracao"] for c in C), 1), "s")
