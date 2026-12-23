# Enquadramento automático de câmera para o gerar-planta dos episódios (Python, sem dependências).
# Usa as mesmas medidas do render (cabeça real, cabelo alto, sentado) e as mesmas regras do validador:
# todo mundo visível inteiro no 9:16, rosto fora da faixa da legenda, câmera dentro da sala e
# ninguém tapando o rosto de ninguém. Cada cena pede um ângulo (yaw/pitch) e um tipo de movimento;
# o solver procura distância, lente e, se precisar, gira um pouco o ângulo até tudo caber.
#
# yaw 0 = câmera no lado -z olhando +z; yaw > 0 = câmera à direita (+x). pitch > 0 = câmera acima (plongée).
import math

ASP = 9 / 16
FAIXA_LEGENDA = 0.58  # rosto precisa ficar acima disto (a legenda começa em 0,62)


def ss(x):
    x = min(1, max(0, x))
    return x * x * x * (x * (6 * x - 15) + 10)


def proj(pos, alvo, fov, p, roll=0):
    f = [alvo[i] - pos[i] for i in range(3)]
    n = math.sqrt(sum(x * x for x in f)); f = [x / n for x in f]
    r = [-f[2], 0, f[0]]; rn = math.hypot(r[0], r[2]); r = [r[0] / rn, 0, r[2] / rn]
    u = [r[1] * f[2] - r[2] * f[1], r[2] * f[0] - r[0] * f[2], r[0] * f[1] - r[1] * f[0]]
    v = [p[i] - pos[i] for i in range(3)]
    z = sum(v[i] * f[i] for i in range(3))
    if z <= 0.05:
        return None
    th = math.tan(math.radians(fov) / 2)
    x = sum(v[i] * r[i] for i in range(3)) / (z * th * ASP)
    y = sum(v[i] * u[i] for i in range(3)) / (z * th)
    return (0.5 + x / 2, 0.5 - y / 2)


def cam(*pts):
    return {"pontos": [{"t": t, "pos": [round(x, 3) for x in p], "alvo": [round(x, 3) for x in a], "fov": round(f, 1), **({"roll": r} if r else {})} for t, p, a, f, r in pts]}


class Camera:
    def __init__(self, planta, visual):
        self.planta, self.visual = planta, visual

    # ---------- medidas (iguais a medidasDe em poses.ts) ----------
    def medidas(self, i):
        f = self.planta["personagens"][i]; fo = self.visual.get(i, {}).get("forma", {})
        cr = f["tipo"] == "crianca"; bt, bl = (0.85, 1.0) if cr else (1.1, 1.4)
        HH = f["altura"] / (1 + bt + bl); cab = HH * 0.52 * fo.get("cabeca", 1)
        extra = 0.35 if fo.get("cabelo") in ("coque", "topete", "cacho") else 0.05
        return {"topo": HH * (bt + bl) + cab * (1.84 + extra), "rc": cab * 1.15, "r": f["raio"]}

    def limites(self, c):
        cen = self.planta["cenarios"][c["cenario"]]
        L = cen["limites"]
        if cen.get("externo"):
            return {"x": (L["x"][0], L["x"][1]), "z": (L["z"][0], L["z"][1]), "y": (0.3, 12)}
        return {"x": (L["x"][0] + 0.35, L["x"][1] - 0.35), "z": (L["z"][0] + 0.35, L["z"][1] - 0.35), "y": (0.3, cen.get("alturaTeto", 2.8) - 0.3)}

    def dentro(self, c, p):
        b = self.limites(c)
        return b["x"][0] < p[0] < b["x"][1] and b["z"][0] < p[2] < b["z"][1] and b["y"][0] < p[1] < b["y"][1]

    @staticmethod
    def caminho(a):
        return [a["de"], *a.get("rota", []), a.get("ate", a["de"])]

    def pos_em(self, a, t):
        c = self.caminho(a); segs = [math.dist(c[i - 1], c[i]) for i in range(1, len(c))]; L = sum(segs)
        if L < 1e-6:
            return c[0]
        t0, t1 = a.get("anda", [0, 1]); d = ss((t - t0) / max(1e-6, t1 - t0)) * L
        for i, sg in enumerate(segs):
            if d <= sg or i == len(segs) - 1:
                u = min(1, d / sg) if sg else 1
                return [c[i][0] + (c[i + 1][0] - c[i][0]) * u, c[i][1] + (c[i + 1][1] - c[i][1]) * u]
            d -= sg

    def topo(self, a):
        return self.medidas(a["id"])["topo"] * (0.72 if a.get("pose") == "sentado" else 1)

    def pontos(self, c, so_busto=False, ts=(0, 0.25, 0.5, 0.75, 1)):
        P = []
        for a in c["atores"]:
            if a["id"] not in c["visiveis"]:
                continue
            m = self.medidas(a["id"]); tp = self.topo(a)
            for (x, z) in [self.pos_em(a, t) for t in ts]:
                for ang in range(8):
                    ca, sa = math.cos(ang * math.pi / 4), math.sin(ang * math.pi / 4)
                    P.append([x + ca * m["rc"], tp, z + sa * m["rc"]])
                    P.append([x + ca * m["r"], tp * (0.55 if so_busto else 0), z + sa * m["r"]])
        for (x0, y0, z0, x1, y1, z1) in c.get("_caixasVis", []):
            for x in (x0, x1):
                for y in (y0, y1):
                    for z in (z0, z1):
                        P.append([x, y, z])
        return P

    # ---------- ninguém na frente de ninguém (mesma regra do validador) ----------
    def tapa(self, c, pos, al, f, ts=(0, 0.25, 0.5, 0.75, 1)):
        sobre = set(c.get("sobreOmbro", []))
        vis = [a for a in c["atores"] if a["id"] in c["visiveis"]]
        for t in ts:
            for tr in vis:
                if tr["id"] in sobre:
                    continue
                mt = self.medidas(tr["id"]); x, z = self.pos_em(tr, t); yc = self.topo(tr) - mt["rc"] * 1.05; rc = mt["rc"] * 0.75
                am = [proj(pos, al, f, [x + dx, yc + dy, z]) for dx, dy in [(0, 0)] + [(math.cos(i * math.pi / 4) * rc, math.sin(i * math.pi / 4) * rc) for i in range(8)]]
                if any(p is None for p in am):
                    continue
                dtr = math.dist([x, yc, z], pos)
                for fr in vis:
                    if fr is tr:
                        continue
                    mf = self.medidas(fr["id"]); fx, fz = self.pos_em(fr, t); tpf = self.topo(fr); fc = tpf - mf["rc"] * 1.05
                    if math.dist([fx, fc, fz], pos) >= dtr - 0.05:
                        continue
                    cab = proj(pos, al, f, [fx, fc, fz]); bor = proj(pos, al, f, [fx + mf["rc"], fc, fz])
                    om = proj(pos, al, f, [fx, self.planta["personagens"][fr["id"]]["altura"] * (0.72 if fr.get("pose") == "sentado" else 1) * 0.62, fz])
                    pe = proj(pos, al, f, [fx, 0, fz]); la = proj(pos, al, f, [fx + mf["r"], self.planta["personagens"][fr["id"]]["altura"] * 0.4, fz])
                    if not (cab and bor and om and pe and la):
                        continue
                    rr = abs(bor[0] - cab[0]) * ASP * 1.12; meia = abs(la[0] - om[0]) * 1.12
                    n = sum(1 for (sx, sy) in am if math.hypot((sx - cab[0]) * ASP, sy - cab[1]) < rr or (abs(sx - om[0]) < meia and om[1] < sy < pe[1]))
                    if n >= 3:
                        return True
        return False

    def cabe(self, c, pos, al, f, P, cab, margem):
        q = [proj(pos, al, f, p) for p in P]
        if not all(x and margem < x[0] < 1 - margem and margem < x[1] < 1 - margem for x in q):
            return False
        return all(proj(pos, al, f, p)[1] < FAIXA_LEGENDA for p in cab)

    def enquadra(self, c, yaw, pitch, fov, alvo=None, margem=0.07, so_busto=False, ts=(0, 0.25, 0.5, 0.75, 1), oclusao=True, dmin=0.5):
        P = self.pontos(c, so_busto, ts)
        topo_max = max(p[1] for p in P)
        cab = [p for p in P if p[1] >= topo_max * 0.6 and p[1] > 0.5]
        cx = sum(p[0] for p in P) / len(P); cz = sum(p[2] for p in P) / len(P)
        ys = [p[1] for p in P]; cy = (min(ys) + max(ys)) / 2; H = max(ys) - min(ys)
        for dyaw in (0, 10, -10, 20, -20, 32, -32):
            y = yaw + dyaw
            for f in range(int(fov), 76, 3):
                for dy in (0, -0.12, -0.25, -0.38):
                    al = alvo or [cx, cy + dy * H, cz]
                    dv = [math.sin(math.radians(y)) * math.cos(math.radians(pitch)), math.sin(math.radians(pitch)), -math.cos(math.radians(y)) * math.cos(math.radians(pitch))]
                    for d in [x * 0.05 for x in range(int(dmin * 20), 260)]:
                        pos = [al[i] + dv[i] * d for i in range(3)]
                        if not self.dentro(c, pos):
                            break
                        q = [proj(pos, al, f, p) for p in P]
                        if not all(x and margem < x[0] < 1 - margem and margem < x[1] < 1 - margem for x in q):
                            continue
                        if not all(proj(pos, al, f, p)[1] < FAIXA_LEGENDA for p in cab):
                            break
                        if oclusao and self.tapa(c, pos, al, f, ts):
                            break
                        return pos, al, f, y
        if pitch > 6:
            return self.enquadra(c, yaw, pitch - 5, fov, alvo, margem, so_busto, ts, oclusao, dmin)
        if margem > 0.035:
            return self.enquadra(c, yaw, pitch, fov, alvo, margem - 0.02, so_busto, ts, oclusao, dmin)
        raise SystemExit(f"cena {c['n']}: não cabe com yaw {yaw} pitch {pitch}")

    def mira(self, c, pos, fov, so_busto, ts, margem=0.06):
        P = self.pontos(c, so_busto, ts); topo_max = max(p[1] for p in P); cab = [p for p in P if p[1] >= topo_max * 0.6 and p[1] > 0.5]
        cx = sum(p[0] for p in P) / len(P); cz = sum(p[2] for p in P) / len(P); ys = [p[1] for p in P]; cy = (min(ys) + max(ys)) / 2; H = max(ys) - min(ys)
        for f in range(int(fov), 68, 2):
            for dy in (0, -0.12, -0.25, -0.38):
                al = [cx, cy + dy * H, cz]
                if self.cabe(c, pos, al, f, P, cab, margem) and not self.tapa(c, pos, al, f, ts):
                    return al, f
        return None

    def auto(self, c, yaw, pitch, fov, mov="arco", amp=1.0, so_busto=False, roll=0, yaw1=None):
        """Câmera da cena c: enquadra no ângulo pedido e aplica um movimento.
        mov: arco | sobe | inclina | recua | empurra | gira | segue | desce."""
        if mov == "segue":
            # um só movimento suave (acelera, chega ao pico uma vez e desacelera): 2 pontos, nunca para no meio
            jan = ((0, (0, 0.1, 0.2, 0.3)), (1, (0.7, 0.8, 0.9, 1)))
            pos, al, f0, y = self.enquadra(c, yaw, pitch, fov, so_busto=so_busto)
            r = [self.mira(c, pos, fov, so_busto, j) for _, j in jan]
            if all(r):
                f = max(x[1] for x in r)
                drift = [math.sin(math.radians(y)) * 0.2 * amp, 0.04, 0.0]
                if not all(self.dentro(c, [pos[i] + drift[i] * s_ for i in range(3)]) for s_ in (-1, 1)):
                    drift = [0, 0.04, 0]
                c["camera"] = cam(*[(t, [pos[i] + drift[i] * (t - 0.5) * 2 for i in range(3)], x[0], f, roll if t == 1 else 0) for (t, _), x in zip(jan, r)])
                return
            mov = "arco"
        P = self.pontos(c, so_busto)
        topo_max = max(p[1] for p in P); cab = [p for p in P if p[1] >= topo_max * 0.6 and p[1] > 0.5]
        pos, al, f, y = self.enquadra(c, yaw, pitch, fov, so_busto=so_busto)
        ok = lambda p, a, ff: self.dentro(c, p) and self.cabe(c, p, a, ff, P, cab, 0.03) and not self.tapa(c, p, a, ff)
        dirv = [pos[i] - al[i] for i in range(3)]; dist = math.sqrt(sum(x * x for x in dirv)); un = [x / dist for x in dirv]
        if mov == "arco":
            for dy in ((yaw1 - y) if yaw1 is not None else 14 * amp, -14 * amp, 9 * amp, -9 * amp):
                try:
                    p1, a1, f1, _ = self.enquadra(c, y + dy, pitch, f, so_busto=so_busto)
                except SystemExit:
                    continue
                if abs(f1 - f) < 0.1 and abs(math.degrees(math.atan2(p1[0] - a1[0], p1[2] - a1[2]) - math.atan2(pos[0] - al[0], pos[2] - al[2]))) > 6:
                    c["camera"] = cam((0, pos, al, f, 0), (1, p1, a1, f, roll)); return
                ff = max(f, f1)
                try:
                    p0b, a0b, _, _ = self.enquadra(c, y, pitch, ff, so_busto=so_busto); p1b, a1b, _, _ = self.enquadra(c, y + dy, pitch, ff, so_busto=so_busto)
                except SystemExit:
                    continue
                if abs(math.degrees(math.atan2(p1b[0] - a1b[0], p1b[2] - a1b[2]) - math.atan2(p0b[0] - a0b[0], p0b[2] - a0b[2]))) > 6:
                    c["camera"] = cam((0, p0b, a0b, ff, 0), (1, p1b, a1b, ff, roll)); return
            mov = "empurra"
        if mov in ("sobe", "desce"):
            s = 1 if mov == "sobe" else -1
            for k in (0.4, 0.32, 0.27):
                p0 = [pos[0], pos[1] - s * k * amp / 2, pos[2]]; p1 = [pos[0], pos[1] + s * k * amp / 2, pos[2]]
                a0 = [al[0], al[1] - s * 0.05, al[2]]; a1 = [al[0], al[1] + s * 0.05, al[2]]
                if ok(p0, a0, f) and ok(p1, a1, f):
                    c["camera"] = cam((0, p0, a0, f, 0), (1, p1, a1, f, roll)); return
            mov = "empurra"
        if mov == "inclina":
            for k in (0.24, 0.18):
                a0 = [al[0], al[1] - k / 2, al[2]]; a1 = [al[0], al[1] + k / 2, al[2]]
                if ok(pos, a0, f) and ok(pos, a1, f):
                    c["camera"] = cam((0, pos, a0, f, 0), (1, pos, a1, f, roll)); return
            mov = "recua"
        if mov == "recua":
            for k in (0.45, 0.35, 0.3):
                p1 = [pos[i] + un[i] * k * amp for i in range(3)]
                if ok(p1, al, f):
                    c["camera"] = cam((0, pos, al, f, 0), (1, p1, al, f, roll)); return
            mov = "empurra"
        if mov == "gira":
            p1 = [pos[i] + un[i] * 0.12 for i in range(3)]
            p1 = p1 if ok(p1, al, f) else pos
            c["camera"] = cam((0, pos, al, f, 0), (1, p1, al, f, roll or 3)); return
        # empurra: começa mais longe e termina no enquadramento justo
        for k in (0.4, 0.3, 0.2, 0.12):
            p0 = [pos[i] + un[i] * k * amp for i in range(3)]
            if self.dentro(c, p0):
                c["camera"] = cam((0, p0, al, f, 0), (1, pos, al, f, roll)); return
        c["camera"] = cam((0, pos, al, f, 0), (1, pos, al, f, roll or 3))

    def detalhe(self, c, alvo, lado=0.5, altura=0.35, dist=1.0, fov=34, mov="empurra", caixa=None):
        """Plano de detalhe olhando um ponto (mãos, tela, papel). caixa = objeto que precisa caber inteiro."""
        dv = [lado, altura, -1.0]; n = math.sqrt(sum(x * x for x in dv)); dv = [x / n for x in dv]
        for d in [dist + k * 0.1 for k in range(0, 25)]:
            pos = [alvo[i] + dv[i] * d for i in range(3)]
            pos[1] = max(pos[1], alvo[1] + 0.15)
            if not self.dentro(c, pos):
                continue
            if caixa:
                pts = [[x, y, z] for x in (caixa[0], caixa[3]) for y in (caixa[1], caixa[4]) for z in (caixa[2], caixa[5])]
                q = [proj(pos, alvo, fov, p) for p in pts]
                if not all(x and 0.08 < x[0] < 0.92 and 0.08 < x[1] < 0.92 for x in q):
                    continue
            break
        un = [pos[i] - alvo[i] for i in range(3)]; nn = math.sqrt(sum(x * x for x in un)); un = [x / nn for x in un]
        if mov == "sobe":
            c["camera"] = cam((0, [pos[0], pos[1] - 0.12, pos[2]], alvo, fov, 0), (1, [pos[0], pos[1] + 0.2, pos[2]], alvo, fov, 0))
        elif mov == "arco":
            ang = 0.22
            v = [pos[0] - alvo[0], pos[2] - alvo[2]]
            r = [v[0] * math.cos(ang) - v[1] * math.sin(ang), v[0] * math.sin(ang) + v[1] * math.cos(ang)]
            p1 = [alvo[0] + r[0], pos[1], alvo[2] + r[1]]
            c["camera"] = cam((0, pos, alvo, fov, 0), (1, p1 if self.dentro(c, p1) else pos, alvo, fov, 0 if self.dentro(c, p1) else 3))
        elif mov == "gira":
            c["camera"] = cam((0, pos, alvo, fov, 0), (1, [pos[i] - un[i] * 0.08 for i in range(3)], alvo, fov, -4))
        else:
            p0 = [pos[i] + un[i] * 0.3 for i in range(3)]
            c["camera"] = cam((0, p0 if self.dentro(c, p0) else pos, alvo, fov, 0), (1, pos, alvo, fov if self.dentro(c, p0) else fov - 3, 0))

    # ---------- acabamento: tamanho do plano e velocidade (mesmos limites do validador) ----------
    def _altura_tela(self, c, p, aid, t=0.5):
        a = next(x for x in c["atores"] if x["id"] == aid); x, z = self.pos_em(a, t); tp = self.topo(a)
        q0 = proj(p["pos"], p["alvo"], p["fov"], [x, 0, z]); q1 = proj(p["pos"], p["alvo"], p["fov"], [x, tp, z])
        return (q0[1] - q1[1]) if q0 and q1 else 0

    def _largura_cabeca(self, c, p, aid, t=0.5):
        a = next(x for x in c["atores"] if x["id"] == aid); x, z = self.pos_em(a, t); m = self.medidas(a["id"]); yc = self.topo(a) - m["rc"]
        e1 = proj(p["pos"], p["alvo"], p["fov"], [x - m["rc"], yc, z]); e2 = proj(p["pos"], p["alvo"], p["fov"], [x + m["rc"], yc, z])
        return abs(e2[0] - e1[0]) if e1 and e2 else 0

    def acabamento(self, c):
        pr = c.get("principal")
        if pr and pr in c["visiveis"]:
            for p in c["camera"]["pontos"]:
                for _ in range(40):
                    larga = c["escala"] == "close" and max(self._largura_cabeca(c, p, pr, t) for t in (0, 0.5, 1)) > 0.68
                    alta = c["escala"] == "aberto" and max(self._altura_tela(c, p, pr, t) for t in (0, 0.25, 0.5, 0.75, 1)) > 0.5
                    if not (larga or alta):
                        break
                    if larga and p["fov"] < 52:
                        p["fov"] = round(p["fov"] + 1.5, 1); continue
                    v = [p["pos"][i] - p["alvo"][i] for i in range(3)]; n = math.sqrt(sum(x * x for x in v))
                    nova = [round(p["pos"][i] + v[i] / n * 0.1, 3) for i in range(3)]
                    if not self.dentro(c, nova):
                        if p["fov"] >= 70: break
                        p["fov"] = round(p["fov"] + 1.5, 1); continue
                    p["pos"] = nova
        # velocidade: até 1,1 m/s de câmera e 27°/s de giro; se passar, encurta o movimento na direção do início
        ps = c["camera"]["pontos"]; dur = c["duracao"]
        for i in range(1, len(ps)):
            a, b = ps[i - 1], ps[i]; dt = (b["t"] - a["t"]) * dur
            for _ in range(30):
                vel = math.dist(a["pos"], b["pos"]) / dt
                fa = [a["alvo"][k] - a["pos"][k] for k in range(3)]; fb = [b["alvo"][k] - b["pos"][k] for k in range(3)]
                cosv = sum(fa[k] * fb[k] for k in range(3)) / (math.sqrt(sum(x * x for x in fa)) * math.sqrt(sum(x * x for x in fb)))
                giro = math.degrees(math.acos(max(-1, min(1, cosv)))) / dt
                # a câmera interpola com aceleração suave: o pico é ~1,9x a média
                if vel * 1.9 <= 1.1 and giro * 1.9 <= 27:
                    break
                for key in ("pos", "alvo"):
                    b[key] = [round(a[key][k] + (b[key][k] - a[key][k]) * 0.85, 3) for k in range(3)]
