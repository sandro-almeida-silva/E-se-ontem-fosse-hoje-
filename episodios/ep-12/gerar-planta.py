# Ep. 12 "O golpe da vó", v4 (23/12): roteiro novo de 16 frases, cenas vivas (gente andando, objetos na mão),
# rosto e olhar declarados em toda cena (docs/regras-de-cena.md) e câmera enquadrada pelo solver de
# ferramentas/camera_auto.py (todo mundo inteiro no 9:16, ninguém tapando o rosto de ninguém).
import json, math, os, sys
D = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(D, "../../ferramentas"))
from camera_auto import Camera, cam

# ---------- cenários ----------
sala = {"limites": {"x": [-3, 3], "z": [-7.0, 2.5]}, "alturaTeto": 2.8, "objetos": [
    {"id": "tapete", "tipo": "tapete", "centro": [0, -0.2], "tamanho": [3.0, 2.8, 0.02]},
    {"id": "mesa_borda", "tipo": "mesa", "centro": [0, -0.1], "tamanho": [1.2, 0.8, 0.76]},
    {"id": "cadeira_zefa", "tipo": "cadeira", "centro": [0, 0.8], "tamanho": [0.45, 0.45, 0.9], "assento": 0.45},
    {"id": "aparador", "tipo": "balcao", "centro": [2.7, 0.9], "tamanho": [1.2, 0.5, 0.95], "rotacao": -90},
    {"id": "porta_retrato", "tipo": "placa", "alturaReal": [0.2, 0.5], "centro": [2.7, 0.9], "tamanho": [0.04, 0.5, 0.34], "sobre": "aparador"},
    {"id": "sofa", "tipo": "banco", "centro": [-1.9, 1.5], "tamanho": [1.5, 0.55, 0.5], "assento": 0.45},
    {"id": "estante", "tipo": "estante", "centro": [-2.4, 2.28], "tamanho": [0.9, 0.4, 1.9]},
    {"id": "janela", "tipo": "janela", "centro": [-0.6, 2.46], "tamanho": [1.1, 0.06, 1.0], "base": 1.0},
    {"id": "relogio", "tipo": "relogio", "centro": [0.75, 2.46], "tamanho": [0.4, 0.06, 0.4], "base": 1.7},
    {"id": "planta", "tipo": "planta", "centro": [2.55, 2.1], "tamanho": [0.5, 0.5, 0.9]},
    {"id": "quadro2", "tipo": "placa", "alturaReal": [0.2, 0.7], "centro": [1.6, 2.46], "tamanho": [0.4, 0.04, 0.35], "base": 1.6},
    {"id": "vaso", "tipo": "pote", "alturaReal": [0.2, 0.7], "centro": [-2.7, 0.3], "tamanho": [0.4, 0.4, 0.5]},
    {"id": "lampiao", "tipo": "lampiao", "centro": [0.42, 0.05], "tamanho": [0.18, 0.18, 0.35], "sobre": "mesa_borda"},
    {"id": "papel", "tipo": "papel", "centro": [-0.3, -0.2], "tamanho": [0.12, 0.09, 0.006], "sobre": "mesa_borda"},
]}
quarto = {"limites": {"x": [-2.5, 2.5], "z": [-5.0, 2.5]}, "alturaTeto": 2.8, "objetos": [
    {"id": "mesa_g", "tipo": "mesa", "centro": [0, 0.2], "tamanho": [1.4, 0.7, 0.76]},
    {"id": "cadeira_g", "tipo": "cadeira", "centro": [0, 0.9], "tamanho": [0.45, 0.45, 0.9], "assento": 0.45},
    {"id": "tapete_g", "tipo": "tapete", "centro": [0, 0.5], "tamanho": [2.4, 2.4, 0.02]},
    {"id": "janela_g", "tipo": "janela", "centro": [-1.9, 2.46], "tamanho": [0.8, 0.06, 0.9], "base": 1.1},
    {"id": "estante_g", "tipo": "estante", "centro": [2.0, 2.2], "tamanho": [0.8, 0.4, 1.8]},
    {"id": "planta_g", "tipo": "planta", "centro": [-2.0, 0.6], "tamanho": [0.5, 0.5, 0.9]},
    {"id": "caixas", "tipo": "caixa", "centro": [-1.9, -1.2], "tamanho": [0.6, 0.6, 0.6]},
    {"id": "nome_g", "tipo": "placa", "alturaReal": [0.2, 0.7], "centro": [-0.85, 2.45], "tamanho": [0.6, 0.04, 0.4], "base": 1.35},
    {"id": "foto_g", "tipo": "placa", "alturaReal": [0.2, 0.7], "centro": [0.0, 2.45], "tamanho": [0.6, 0.04, 0.4], "base": 1.35},
    {"id": "falas_g", "tipo": "placa", "alturaReal": [0.2, 0.7], "centro": [0.85, 2.45], "tamanho": [0.6, 0.04, 0.4], "base": 1.35},
    {"id": "lampiao_g", "tipo": "lampiao", "centro": [-0.5, 0.2], "tamanho": [0.18, 0.18, 0.35], "sobre": "mesa_g"},
]}
cozinha = {"limites": {"x": [-3, 3], "z": [-6.0, 2.5]}, "alturaTeto": 2.7, "objetos": [
    {"id": "fogao", "tipo": "fogao_lenha", "centro": [1.6, 2.05], "tamanho": [1.1, 0.7, 0.85]},
    {"id": "bancada", "tipo": "balcao", "centro": [-0.6, 2.2], "tamanho": [1.6, 0.6, 0.95]},
    {"id": "pia_c", "tipo": "pia", "centro": [-2.1, 2.2], "tamanho": [0.9, 0.6, 0.9]},
    {"id": "geladeira", "tipo": "geladeira", "centro": [-2.6, 0.4], "tamanho": [0.7, 0.7, 1.8]},
    {"id": "mesa_c", "tipo": "mesa", "centro": [0.2, -0.4], "tamanho": [1.2, 0.8, 0.76]},
    {"id": "cadeira_c", "tipo": "cadeira", "centro": [0.2, -1.2], "tamanho": [0.45, 0.45, 0.9], "assento": 0.45},
    {"id": "janela_c", "tipo": "janela", "centro": [0.3, 2.46], "tamanho": [0.9, 0.06, 0.9], "base": 1.2},
    {"id": "relogio_c", "tipo": "relogio", "centro": [-1.5, 2.46], "tamanho": [0.35, 0.06, 0.35], "base": 1.8},
    {"id": "planta_c", "tipo": "planta", "centro": [2.6, -0.6], "tamanho": [0.45, 0.45, 0.8]},
    {"id": "panela_c", "tipo": "panela", "centro": [1.35, 2.05], "tamanho": [0.3, 0.3, 0.2], "sobre": "fogao"},
    {"id": "bolo", "tipo": "bolo", "centro": [1.85, 2.0], "tamanho": [0.3, 0.3, 0.16], "sobre": "fogao"},
    {"id": "tapete_c", "tipo": "tapete", "centro": [0.2, -0.4], "tamanho": [2.0, 1.8, 0.02]},
]}

planta = {
    "regrasDeCena": 2,
    "personagens": {
        "zefa": {"tipo": "idoso", "altura": 1.5, "raio": 0.31},
        "davi": {"tipo": "adulto", "altura": 1.82, "raio": 0.22},
        "lari": {"tipo": "crianca", "altura": 1.3, "raio": 0.22},
        "bia": {"tipo": "crianca", "altura": 1.15, "raio": 0.25},
        "golpista": {"tipo": "adulto", "altura": 1.68, "raio": 0.3},
        "mae": {"tipo": "adulto", "altura": 1.64, "raio": 0.27},
    },
    "cenarios": {"sala": sala, "golpista": quarto, "cozinha": cozinha},
    "cenas": [],
}
EP = json.load(open(os.path.join(D, "episodio.json"), encoding="utf-8"))
VIS = EP["visual"]
VIS["mae"] = {"pele": "#f1d0b0", "roupa": "#3b8fd0", "assinatura": "#ffffff", "cabelo": "#3a2418", "acessorio": "avental", "calca": "#5b4a3a",
              "forma": {"cabeca": 1.0, "corpo": "pera", "bracos": 1.0, "cabelo": "franja", "olhos": "oval", "sobrancelha": "arqueada", "extras": ["bochechas"], "ritmo": "firme"}}
CAM = Camera(planta, VIS)
C = planta["cenas"]
META = {}


def at(i, de, acao, expr, olhar="camera", ate=None, rota=None, anda=None, seq=None, pose=None, assento=None, olha=None):
    d = {"id": i, "de": de, "acao": acao, "expressao": expr, "olhar": olhar}
    if olha: d["olhaPara"] = olha
    if ate: d["ate"] = ate
    if rota: d["rota"] = rota
    if anda: d["anda"] = anda
    if seq: d["sequencia"] = [dict(zip(("t", "acao", "expressao", "olhar"), s)) for s in seq]
    if pose: d["pose"] = pose; d["assento"] = assento
    return d


def hud(i):
    return [{"id": i, "caixa": [0.12, 0.06, 0.88, 0.16]}]


def cena(frase, cenario, escala, dur, humor, atores, principal=None, visiveis=None, luz="sol_duro", telas=None, textos=None, transicao=None, telaCheia=None, tremor=False, **k):
    c = {"n": len(C) + 1, "frase": frase, "cenario": cenario, "escala": escala, "duracao": dur, "humor": humor, "atores": atores}
    if principal: c["principal"] = principal
    c["visiveis"] = visiveis if visiveis is not None else [a["id"] for a in atores]
    if escala in ("medio", "close", "detalhe"): c["enquadramento"] = "busto"
    c.update(k)
    C.append(c)
    m = {"luz": luz}
    if telas: m["telas"] = telas
    if textos: m["textos"] = textos
    if transicao: m["transicao"] = transicao
    if telaCheia: m["telaCheia"] = telaCheia
    if tremor: m["tremor"] = True
    META[c["n"]] = m
    return c


def caixa(cen, oid):
    cs = planta["cenarios"][cen]["objetos"]; o = next(x for x in cs if x["id"] == oid)
    base = o.get("base", 0)
    if o.get("sobre"):
        ap = next(x for x in cs if x["id"] == o["sobre"]); base = ap["tamanho"][2]
    w, d_ = o["tamanho"][0], o["tamanho"][1]
    if abs(o.get("rotacao", 0)) == 90: w, d_ = d_, w
    return [o["centro"][0] - w / 2, base, o["centro"][1] - d_ / 2, o["centro"][0] + w / 2, base + o["tamanho"][2], o["centro"][1] + d_ / 2]


Z = [0, 0.8]          # Zefa sentada na cadeira dela
DV = [-1.15, -0.95]    # lugar do Davi na sala
ZD = [-0.4, -1.15]     # Zefa ao lado do Davi
TELA_PIX = "PIX|R$ 1.500 · CONFIRMAR"
MSG = "Filho, troquei de número! Preciso de 1.500, urgente!"
zs = lambda acao, expr, olhar="camera", seq=None: at("zefa", Z, acao, expr, olhar, seq=seq, pose="sentado", assento="cadeira_zefa")

# F1 gancho: a avó não manda um centavo sem a pergunta ----------------------------------------
cena(1, "sala", "aberto", 2.6, "comico", [
    zs("borda uma toalha", "calma", "lari", seq=[(0.45, "ergue o papel e pergunta", "curiosa", "lari")]),
    at("lari", [1.9, -1.9], "corre e pede dinheiro", "alegre", "zefa", ate=[0.75, -0.75], anda=[0, 0.5], seq=[(0.5, "gesticula pedindo dinheiro", "alegre", "zefa"), (0.75, "dá de ombros", "surpresa", "zefa")])],
    principal="zefa", textos={"idade": "71 ANOS"}, hud=hud("idade"), _cam=("auto", 28, 24, 50, "segue"))
cena(1, "sala", "close", 1.9, "comico", [zs("ergue o papel e pergunta", "curiosa", "camera", seq=[(0.55, "aponta e mostra o papel", "debochada", "camera")])],
     principal="zefa", _cam=("auto", -14, 10, 34, "inclina", True))
# F2 esconde a resposta atrás do porta-retrato --------------------------------------------------
cena(2, "sala", "medio", 2.0, "misterio", [at("zefa", [0.95, 1.75], "leva o papel dobrado", "concentrada", "baixo", ate=[2.0, 1.75], anda=[0, 0.85], seq=[(0.85, "ajeita o porta-retrato", "calma", "camera")])],
     principal="zefa", acaoNarrada="esconde o papel", objetosMov={"papel": {"mao": {"ator": "zefa", "t": [0, 1.01]}}}, _cam=("auto", 38, 10, 44, "segue", True))
cena(2, "sala", "detalhe", 1.6, "misterio", [at("zefa", [2.0, 1.75], "tira o papel e ajeita atrás do porta-retrato", "calma", "baixo", seq=[(0.6, "alisa o porta-retrato", "orgulhosa", "baixo")])],
     principal="zefa", foco="porta_retrato", visiveis=[], objetosVisiveis=["porta_retrato"],
     objetosMov={"papel": {"mao": {"ator": "zefa", "t": [0, 0.5]}, "quadros": [{"t": 0.5, "centro": [2.8, 0.9], "base": 1.0}]}},
     _cam=("det", "porta_retrato", -0.9, 0.35, 1.0, 34, "empurra"))
# F3 Davi e os 3 bancos, rindo com os primos ----------------------------------------------------
cena(3, "sala", "aberto", 2.3, "comico", [
    at("davi", [-1.95, -1.6], "anda rindo com o celular", "debochada", "lari", ate=DV, anda=[0, 0.7], seq=[(0.7, "mostra o celular e ri", "rindo", "camera")]),
    at("lari", [0.25, -1.3], "ri", "rindo", "davi", seq=[(0.6, "bate palmas rindo", "alegre", "davi")]),
    at("bia", [0.95, -0.75], "ri", "alegre", "davi", seq=[(0.55, "dá risada e coça a cabeça", "rindo", "davi")]),
    zs("borda uma toalha", "calma", "davi")],
    principal="davi", visiveis=["davi", "lari", "bia"], textos={"bancos": "3 BANCOS"}, hud=hud("bancos"),
    telas={"davi": "3 apps de banco abertos e prontos"}, _cam=("auto", 18, 18, 52, "arco"))
cena(3, "sala", "detalhe", 1.6, "comico", [at("davi", DV, "mostra a tela do celular e ri", "rindo", "baixo", seq=[(0.5, "toca na tela do celular", "debochada", "baixo")])],
     principal="davi", foco="maos:davi", visiveis=[], telas={"davi": "3 apps de banco abertos e prontos"}, telaCheia="APPS|3", _cam=("maos", "davi", 0.5, "sobe"))
# F4 "Vó, isso é coisa de museu!" -------------------------------------------------------------
cena(4, "sala", "close", 1.7, "comico", [at("davi", DV, "zomba falando e gesticula", "debochada", "zefa", seq=[(0.55, "dá de ombros zombando", "rindo", "zefa")])],
     principal="davi", textos={"seg": "2 SEG"}, hud=hud("seg"), _cam=("auto", 22, -6, 36, "gira", True, 3))
cena(4, "sala", "medio", 1.6, "comico", [
    zs("borda em silêncio", "calma", "baixo", seq=[(0.5, "borda e puxa a linha", "simpatica", "davi")]),
    at("lari", [0.85, -1.2], "aponta e ri", "rindo", "davi", seq=[(0.5, "dá de ombros rindo", "alegre", "bia")]),
    at("bia", [1.55, -0.75], "ri", "rindo", "lari", seq=[(0.45, "bate palmas e comemora", "alegre", "davi")])],
    principal="zefa", _cam=("auto", -26, 14, 46, "arco"))
# F5 Zefa só sorri e borda --------------------------------------------------------------------
cena(5, "sala", "detalhe", 1.8, "leve", [zs("borda uma toalha", "concentrada", "baixo", seq=[(0.6, "borda e puxa a linha", "simpatica", "baixo")])],
     principal="zefa", foco="maos:zefa", visiveis=[], textos={"flores": "12 FLORES"}, hud=hud("flores"), _cam=("maos", "zefa", -0.5, "arco"))
cena(5, "sala", "close", 1.7, "leve", [zs("borda e sorri", "calma", "baixo", seq=[(0.55, "ergue a toalha", "orgulhosa", "camera")])],
     principal="zefa", _cam=("auto", 10, 4, 34, "empurra", True))
# F6 a mensagem chega ------------------------------------------------------------------------
cena(6, "sala", "aberto", 2.0, "tenso", [
    at("davi", [-1.95, -1.35], "lê a mensagem no celular", "simpatica", "baixo", ate=DV, anda=[0, 0.45], seq=[(0.5, "ergue o celular espantado", "surpresa", "baixo")]),
    zs("borda uma toalha", "calma", "baixo", seq=[(0.6, "borda e olha de lado", "curiosa", "davi")])],
    principal="davi", luz="nublado", transicao="zoom", telas={"davi": MSG}, _cam=("auto", 18, 18, 50, "recua"))
cena(6, "sala", "detalhe", 1.8, "tenso", [at("davi", DV, "lê a mensagem no celular", "preocupada", "baixo", seq=[(0.5, "rola a tela do celular", "preocupada", "baixo")])],
     principal="davi", foco="maos:davi", visiveis=[], luz="nublado", telas={"davi": MSG}, telaCheia="Mãe (número novo)|" + MSG, tremor=True, _cam=("maos", "davi", -0.5, "gira"))
# F7 foto da mãe, jeito de escrever, apelido ---------------------------------------------------
cena(7, "golpista", "medio", 2.0, "tenso", [at("golpista", [0, 0.9], "digita as mensagens", "concentrada", "baixo", pose="sentado", assento="cadeira_g", seq=[(0.55, "esfrega as mãos rindo", "debochada", "camera")])],
     principal="golpista", luz="fria", transicao="chicote", telas={"golpista": "Enviando foto da mãe... 'Davizinho, é a mamãe'"}, _cam=("auto", 16, 12, 44, "arco"))
cena(7, "sala", "close", 1.9, "tenso", [at("davi", DV, "lê a mensagem no celular", "preocupada", "baixo", seq=[(0.5, "coça a cabeça", "preocupada", "baixo")])],
     principal="davi", luz="nublado", telas={"davi": "Davizinho, é a mamãe. Manda logo, filho"}, textos={"mae": "É A MÃE?"}, hud=hud("mae"), _cam=("auto", -12, 4, 36, "inclina", True))
# F8 o dedo no botão de confirmar -------------------------------------------------------------
cena(8, "sala", "detalhe", 1.9, "susto", [at("davi", DV, "tremendo toca no botão do Pix", "apavorada", "baixo", seq=[(0.6, "aperta o botão do Pix", "apavorada", "baixo")])],
     principal="davi", foco="maos:davi", visiveis=[], luz="nublado", telas={"davi": TELA_PIX}, telaCheia="PIX|R$ 1.500", tremor=True, _cam=("maos", "davi", 0.35, "empurra"))
cena(8, "sala", "close", 1.6, "susto", [at("davi", DV, "tremendo digita a senha do Pix", "apavorada", "baixo", seq=[(0.5, "gesticula em pânico", "apavorada", "camera")])],
     principal="davi", luz="nublado", telas={"davi": TELA_PIX}, _cam=("auto", 16, -14, 38, "gira", True, -4))
# F9 Zefa segura a mão do neto e tira o papel ---------------------------------------------------
cena(9, "sala", "medio", 1.8, "tenso", [
    at("zefa", [1.0, -0.95], "segura a mão do neto", "calma", "davi", ate=ZD, anda=[0, 0.6]),
    at("davi", DV, "tremendo toca no botão do Pix", "apavorada", "baixo", seq=[(0.6, "encolhe os braços", "surpresa", "zefa")])],
    principal="zefa", acaoNarrada="segura a mão do neto", luz="nublado", telas={"davi": TELA_PIX}, _cam=("auto", 22, 10, 46, "segue"))
cena(9, "sala", "detalhe", 1.4, "tenso", [
    at("zefa", ZD, "segura a mão do neto", "calma", "davi", olha="davi", seq=[(0.6, "pega o celular", "desconfiada", "baixo")]),
    at("davi", DV, "dá o celular", "surpresa", "zefa", olha="zefa", seq=[(0.6, "encolhe os braços", "preocupada", "zefa")])],
    principal="zefa", foco="maos:zefa", visiveis=[], luz="nublado", _cam=("maos", "zefa", 0.6, "arco"))
cena(9, "sala", "detalhe", 1.5, "tenso", [at("zefa", [2.0, 1.75], "tira o papel do porta-retrato", "desconfiada", "baixo", seq=[(0.5, "ergue o papel", "calma", "camera")])],
     principal="zefa", foco="porta_retrato", visiveis=[], objetosVisiveis=["porta_retrato"], luz="nublado",
     objetosMov={"papel": {"quadros": [{"t": 0, "centro": [2.8, 0.9], "base": 1.0}], "mao": {"ator": "zefa", "t": [0.35, 1.01]}}},
     _cam=("det", "porta_retrato", -0.9, 0.2, 1.0, 34, "sobe"))
# F10 a pergunta e o golpista travado ----------------------------------------------------------
cena(10, "sala", "detalhe", 2.0, "revelacao", [at("zefa", ZD, "digita a pergunta no celular", "concentrada", "baixo", seq=[(0.7, "toca na tela do celular", "desconfiada", "camera")]),
                                               at("davi", DV, "olha o celular", "preocupada", "zefa")],
     principal="zefa", foco="maos:zefa", visiveis=[], luz="nublado", telas={"zefa": "Qual era o nome do cachorro do sítio?"}, telaCheia="Mãe (número novo)|>Qual era o nome do cachorro do sítio?", _cam=("maos", "zefa", -0.45, "empurra"))
cena(10, "golpista", "close", 1.9, "revelacao", [at("golpista", [0, 0.9], "lê o celular em pânico", "travada", "baixo", pose="sentado", assento="cadeira_g", seq=[(0.55, "esfrega o rosto", "travada", "camera")])],
     principal="golpista", luz="fria", transicao="chicote", telas={"golpista": "Qual era o nome do cachorro do sítio?"}, _cam=("auto", -10, -8, 36, "gira", True, 3))
# F11 digita, apaga... e some -----------------------------------------------------------------
cena(11, "golpista", "detalhe", 1.6, "comico", [at("golpista", [0, 0.9], "digita e apaga no celular", "travada", "baixo", pose="sentado", assento="cadeira_g", seq=[(0.5, "digita de novo no celular", "preocupada", "baixo")])],
     principal="golpista", foco="maos:golpista", visiveis=[], luz="fria", telas={"golpista": "digitando..."}, telaCheia="DIGITANDO|Davi (filho)", tremor=True, _cam=("maos", "golpista", 0.45, "sobe"))
cena(11, "golpista", "medio", 1.7, "comico", [at("golpista", [1.6, -0.3], "corre e foge", "envergonhada", "esquerda", ate=[-0.3, -1.7], anda=[0.1, 0.9], seq=[(0.5, "corre em pânico", "apavorada", "esquerda")])],
     principal="golpista", luz="fria", _cam=("auto", -12, 10, 48, "segue"))
cena(11, "sala", "medio", 1.6, "alivio", [
    at("zefa", ZD, "dá de ombros", "orgulhosa", "davi", seq=[(0.5, "mostra o celular", "orgulhosa", "camera")]),
    at("davi", DV, "agradece juntando as mãos", "aliviada", "zefa", seq=[(0.55, "coça a cabeça", "envergonhada", "baixo")])],
    principal="zefa", telas={"zefa": "Visto por último há 1 minuto"}, _cam=("auto", 18, 8, 44, "recua"))
# F12 o golpista comprou nome, foto e roteiro -------------------------------------------------
cena(12, "golpista", "medio", 2.0, "revelacao", [at("golpista", [1.2, 1.65], "aponta e mostra", "debochada", "camera", ate=[-1.3, 1.65], anda=[0, 0.85], seq=[(0.5, "arruma as fotos", "desconfiada", "esquerda")])],
     principal="golpista", luz="fria", _cam=("auto", -8, 10, 50, "segue"))
# travelling pelo quadro: NOME, FOTO, FALAS passam na ordem em que a narração fala
cena(12, "golpista", "medio", 1.6, "revelacao", [at("golpista", [-1.3, 1.65], "arruma as fotos", "desconfiada", "esquerda", seq=[(0.5, "aponta e mostra", "debochada", "camera")])],
     principal="golpista", visiveis=[], luz="fria", _cam=("fixo", [(0, [0.5, 1.55, 0.05], [0.85, 1.55, 2.45], 34, 0), (1, [-0.5, 1.55, 0.05], [-0.85, 1.55, 2.45], 34, 0)]))
# F13 o que a família lembra junto (impacto) ---------------------------------------------------
cena(13, "sala", "medio", 2.0, "emocionante", [
    at("zefa", [0.25, -1.05], "aponta e mostra", "orgulhosa", "davi", seq=[(0.55, "ri baixinho", "alegre", "davi")]),
    at("davi", [-0.5, -1.25], "olha a foto do sítio", "envergonhada", "zefa", seq=[(0.5, "ri", "alegre", "zefa")])],
    principal="zefa", textos={"familia": "SÓ A FAMÍLIA SABE"}, hud=hud("familia"),
    _cam=("auto", 14, 6, 42, "recua"))
cena(13, "sala", "detalhe", 1.4, "emocionante", [at("zefa", [2.0, 1.75], "alisa o porta-retrato", "orgulhosa", "baixo", seq=[(0.5, "ri baixinho", "alegre", "camera")])],
     principal="zefa", foco="porta_retrato", visiveis=[], objetosVisiveis=["porta_retrato"], _cam=("det", "porta_retrato", -0.7, 0.2, 1.0, 34, "empurra"))
# F14 a mãe verdadeira, tranquila, tirando bolo do forno ----------------------------------------
cena(14, "cozinha", "aberto", 2.4, "alivio", [at("mae", [1.6, 1.3], "pega o bolo do forno", "alegre", "baixo", ate=[0.6, 0.35], anda=[0.25, 0.75], seq=[(0.75, "fala no celular", "alegre", "camera")])],
     principal="mae", transicao="wipe", telas={"mae": "Davi chamando..."},
     objetosMov={"bolo": {"mao": {"ator": "mae", "t": [0.15, 0.78]}, "quadros": [{"t": 0.78, "centro": [0.45, -0.25], "base": 0.76}]}}, _cam=("auto", -22, 16, 48, "segue"))
cena(14, "sala", "close", 1.9, "alivio", [at("davi", DV, "fala no celular e ri", "aliviada", "cima", seq=[(0.55, "agradece juntando as mãos", "alegre", "camera")])],
     principal="davi", telas={"davi": "Mãe · chamada 0:12"}, _cam=("auto", -18, 0, 36, "arco", True))
# F15 de noite, o papel atrás da capinha -------------------------------------------------------
cena(15, "sala", "medio", 2.0, "reflexivo", [at("davi", [0, 0.8], "escreve a pergunta no papel", "concentrada", "baixo", pose="sentado", assento="cadeira_zefa", seq=[(0.6, "ergue o papel", "simpatica", "camera")])],
     principal="davi", luz="madrugada", transicao="zoom", _cam=("auto", 12, 14, 42, "empurra"))
cena(15, "sala", "detalhe", 1.7, "reflexivo", [at("davi", [0, 0.8], "alisa o papel atrás do celular", "concentrada", "baixo", pose="sentado", assento="cadeira_zefa", seq=[(0.6, "mostra o celular", "orgulhosa", "camera")])],
     principal="davi", foco="maos:davi", visiveis=[], luz="madrugada", telas={"davi": "Pergunta secreta salva"}, telaCheia="SALVO|Pergunta secreta: qual era o nome do cachorro do sítio?", _cam=("maos", "davi", -0.4, "sobe"))
# F16 se ontem fosse hoje -------------------------------------------------------------------
cena(16, "sala", "medio", 3.4, "emocionante", [
    at("zefa", [0.15, -0.9], "levanta o celular e vibra", "orgulhosa", "camera", seq=[(0.5, "bate palmas e comemora", "alegre", "davi")]),
    at("davi", [-0.95, -1.35], "mostra o celular", "alegre", "camera", seq=[(0.45, "levanta o celular e vibra", "rindo", "zefa")]),
    at("lari", [2.2, -2.3], "levanta o celular bem alto", "alegre", "camera", ate=[1.1, -1.4], anda=[0, 0.4], seq=[(0.55, "pula e comemora", "rindo", "bia")]),
    at("bia", [1.95, 0.25], "mostra o celular", "rindo", "camera", ate=[1.8, -0.75], anda=[0.05, 0.45], seq=[(0.5, "bate palmas e comemora", "alegre", "lari")])],
    principal="zefa", telas={"zefa": "Pergunta secreta salva", "davi": "Pergunta secreta salva", "lari": "Pergunta secreta salva", "bia": "Pergunta secreta salva"},
    _cam=("auto", 6, 16, 50, "arco"))

# ---------- tempo: cada frase dura o que a narração leva (0,29 s por palavra a 1,2x) ----------
ROT = [l.strip() for l in open(os.path.join(D, "roteiro.txt"), encoding="utf-8") if l.strip()]
FPS = 30
if EP.get("tempos"):
    ini, k = {}, 0
    for f, linha in enumerate(ROT, 1):
        ini[f] = EP["tempos"][k]["inicio"]; k += len(linha.split())
    corte = {f: (0.0 if f == 1 else max(0.0, ini[f] - 0.1)) for f in ini}
    corte[len(ROT) + 1] = EP["tempos"][-1]["fim"] + 1.3
else:
    corte, t = {}, 0.0
    for f, linha in enumerate(ROT, 1):
        corte[f] = t; t += len(linha.split()) * 0.29 + 0.12
    corte[len(ROT) + 1] = t + 1.2
for f in range(1, len(ROT) + 1):
    cs = [c for c in C if c["frase"] == f]
    a, b = round(corte[f] * FPS), round(corte[f + 1] * FPS)
    tot = sum(c["duracao"] for c in cs); acc = 0.0; q0 = a
    for c in cs:
        acc += c["duracao"]; q1 = round(a + (b - a) * acc / tot)
        c["duracao"] = round((q1 - q0) / FPS, 4); q0 = q1

# ---------- câmeras ----------
MAOS = json.load(open(os.path.join(D, "maos.json"))) if os.path.exists(os.path.join(D, "maos.json")) else {}
for c in C:
    spec = c.pop("_cam")
    c["_caixasVis"] = [caixa(c["cenario"], o) for o in c.get("objetosVisiveis", [])] if spec[0] == "auto" else []
    if spec[0] == "fixo":
        c["camera"] = cam(*spec[1])
    elif spec[0] == "auto":
        _, yaw, pitch, fov, mov, *resto = spec
        busto = resto[0] if resto else False
        roll = resto[1] if len(resto) > 1 else 0
        CAM.auto(c, yaw, pitch, fov, mov, so_busto=busto or c["escala"] == "close", roll=roll)
    elif spec[0] == "det":
        _, oid, lado, alt, dist, fov, mov = spec
        b = caixa(c["cenario"], oid)
        alvo = [(b[0] + b[3]) / 2, (b[1] + b[4]) / 2, (b[2] + b[5]) / 2]
        CAM.detalhe(c, alvo, lado, alt, dist, fov, mov, caixa=b)
    else:
        # detalhe das mãos em ponto de vista: câmera por cima do ombro, olhando as mãos e a tela do celular
        # (de frente, a cabeça e o tronco enormes tapavam as mãos)
        _, aid, lado, mov = spec
        a = next(x for x in c["atores"] if x["id"] == aid)
        sent = a.get("pose") == "sentado"
        F = (0.0, -1.0) if sent else ((0.55 if lado > 0 else -0.55), -0.835)
        if not sent:
            a["olhaPara"] = [round(a["de"][0] + F[0] * 3, 3), round(a["de"][1] + F[1] * 3, 3)]
        m = MAOS.get(str(c["n"]), {}).get(aid)
        h = planta["personagens"][aid]["altura"] * (0.72 if sent else 1)
        hy = m[1] if m else h * 0.58
        alvo = [a["de"][0] + F[0] * 0.4, hy - 0.08, a["de"][1] + F[1] * 0.4]
        lat = (-F[1], F[0])  # lado direito do ator
        topo = CAM.topo(a)
        sl = 1 if lado > 0 else -1
        p1 = [alvo[0] + lat[0] * 0.85 * sl + F[0] * 0.6, alvo[1] + 0.12, alvo[2] + lat[1] * 0.85 * sl + F[1] * 0.6]
        un = [p1[i] - alvo[i] for i in range(3)]; nn = math.sqrt(sum(x * x for x in un)); un = [x / nn for x in un]
        p0 = [p1[i] + un[i] * 0.12 for i in range(3)]
        if mov == "sobe":
            p0 = [p1[0], p1[1] - 0.06, p1[2]]; p1 = [p1[0], p1[1] + 0.08, p1[2]]
        c["camera"] = cam((0, p0, alvo, 44, 0), (1, p1, alvo, 44, -3 if mov == "gira" else 0))
        c["sobreOmbro"] = [aid]
    CAM.acabamento(c)

for c in C: c.pop("_caixasVis", None)
json.dump(planta, open(os.path.join(D, "planta.json"), "w"), ensure_ascii=False, indent=1)
EP["roteiro"] = ROT
EP["cenas"] = {str(n): m for n, m in META.items()}
EP["objetos"] = {"porta_retrato": {"texto": "SÍTIO"}, "quadro2": {"texto": "LAR"}, "nome_g": {"texto": "FALAS"}, "foto_g": {"texto": "FOTO"},
                 "falas_g": {"texto": "NOME"}, "papel": {"cor": "#fbf8ef"}}
json.dump(EP, open(os.path.join(D, "episodio.json"), "w"), ensure_ascii=False, indent=1)
print(len(C), "cenas", round(sum(c["duracao"] for c in C), 1), "s")
