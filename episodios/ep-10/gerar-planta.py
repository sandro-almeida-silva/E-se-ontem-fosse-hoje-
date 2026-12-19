import json
def casa_rua(z_carroca):
    objs=[]
    for nome,z in [("padeiro",-7),("17",0),("menino",7)]:
        objs.append({"id":f"casa_{nome}","tipo":"casa_terrea","centro":[-6.5,z],"tamanho":[5,6,3.6]})
        objs.append({"id":f"degrau_{nome}","tipo":"degrau","alturaReal":[0.12,0.25],"centro":[-3.7,z],"tamanho":[0.6,1.2,0.18]})
        objs.append({"id":f"garrafa_{nome}","tipo":"garrafa","alturaReal":[0.2,0.3],"centro":[-3.6,z+0.3],"tamanho":[0.09,0.09,0.25],"sobre":f"degrau_{nome}"})
    objs.append({"id":"placa17","tipo":"placa","alturaReal":[0.2,1.0],"centro":[-3.97,-0.9],"tamanho":[0.04,0.5,0.35],"base":2.0})
    z=z_carroca
    objs+= [
     {"id":"carroca","tipo":"carroca","centro":[-1.6,z+0.6],"tamanho":[1.4,2.6,1.3]},
     {"id":"burro_pipoca","tipo":"burro","centro":[-1.6,z-1.8],"tamanho":[0.55,1.8,1.25]},
     {"id":"engradado","tipo":"caixa","centro":[-1.6,z+1.2],"tamanho":[0.6,0.9,0.35],"sobre":"carroca"},
     {"id":"engradado_trincadas","tipo":"caixa","centro":[-1.75,z-0.2],"tamanho":[0.4,0.4,0.3],"sobre":"carroca"},
    ]
    return {"limites":{"x":[-10,6],"z":[-14,14]},"externo":True,"objetos":objs}

planta={
 "personagens":{
  "zica":{"tipo":"adulto","altura":1.62,"raio":0.26},
  "padeiro":{"tipo":"adulto","altura":1.75,"raio":0.28},
  "menino":{"tipo":"crianca","altura":1.22,"raio":0.2},
  "vizinha":{"tipo":"idoso","altura":1.55,"raio":0.26},
  "homem_hoje":{"tipo":"adulto","altura":1.78,"raio":0.27}},
 "cenarios":{
  "laticinio":{"limites":{"x":[-2.5,2.5],"z":[-3,3]},"alturaTeto":3.0,"objetos":[
    {"id":"tanque","tipo":"pia","centro":[0,-2.6],"tamanho":[1.6,0.7,0.9]},
    {"id":"garrafa_tanque","tipo":"garrafa","alturaReal":[0.2,0.3],"centro":[0.4,-2.45],"tamanho":[0.09,0.09,0.25],"sobre":"tanque"},
    {"id":"mesa","tipo":"mesa","centro":[1.6,0.5],"tamanho":[0.8,1.6,0.75]},
    {"id":"lampiao","tipo":"lampiao","centro":[1.6,0.9],"tamanho":[0.18,0.18,0.35],"sobre":"mesa"},
    {"id":"garrafa_mesa","tipo":"garrafa","alturaReal":[0.2,0.3],"centro":[1.45,0.4],"tamanho":[0.09,0.09,0.25],"sobre":"mesa"},
    {"id":"engradados_41","tipo":"caixa","centro":[-1.8,1.6],"tamanho":[0.6,0.9,0.6]},
    {"id":"placa_41","tipo":"placa","alturaReal":[0.2,1.0],"centro":[2.47,0.9],"tamanho":[0.04,0.6,0.4],"base":1.5}]},
  "rua_padeiro":casa_rua(-7),
  "rua_menino":casa_rua(7),
  "rua_17":casa_rua(0),
  "varanda_17":{"limites":{"x":[-3,3],"z":[-3,3]},"externo":True,"objetos":[
    {"id":"mesa","tipo":"mesa","centro":[0,-0.6],"tamanho":[1.2,0.8,0.76]},
    {"id":"cadeira","tipo":"cadeira","centro":[0,0.2],"tamanho":[0.45,0.45,0.9],"assento":0.45},
    {"id":"garrafa_cheia","tipo":"garrafa","alturaReal":[0.2,0.3],"centro":[0.2,-0.4],"tamanho":[0.09,0.09,0.25],"sobre":"mesa"},
    {"id":"muro_varanda","tipo":"muro","centro":[0,2.6],"tamanho":[6,0.3,2.2]}]},
  "calcada_predio":{"limites":{"x":[-3,3],"z":[-3,3.4]},"externo":True,"objetos":[
    {"id":"predio","tipo":"muro","alturaReal":[1.0,2.6],"centro":[0,-2.4],"tamanho":[6,0.4,2.5],"exagero":"fachada do prédio cortada na altura do muro para caber no 9:16"},
    {"id":"lixeira","tipo":"lixeira","alturaReal":[0.4,0.8],"centro":[-1.5,-0.6],"tamanho":[0.45,0.45,0.6]}]},
  "lixao":{"limites":{"x":[-15,15],"z":[-15,15]},"externo":True,"objetos":[
    {"id":"pilha_caixinhas","tipo":"pilha","alturaReal":[2,6],"exagero":"pilha gigante para ler o 61 de 100","centro":[0,-6],"tamanho":[6,5,4]}]}
 },
 "cenas":[]}
C=planta["cenas"]
def cam(*pts): return {"pontos":[{"t":t,"pos":p,"alvo":a,"fov":f} for t,p,a,f in pts]}
def cena(**k): C.append(dict(n=len(C)+1,**k))
# F1
cena(frase=1,cenario="laticinio",escala="aberto",duracao=3.0,principal="zica",acaoNarrada="esfrega a garrafa",
 atores=[{"id":"zica","de":[0.55,-1.95],"acao":"esfrega a garrafa no tanque"}],
 hud=[{"id":"25a_lavagem","caixa":[0.08,0.06,0.62,0.14]}],objetosVisiveis=["tanque"],
 camera=cam((0,[-1.6,1.6,2.4],[0.0,0.9,-2.2],58),(1,[-1.55,1.6,2.2],[0.0,0.9,-2.2],58)))
cena(frase=1,cenario="laticinio",escala="detalhe",foco="garrafa_tanque",duracao=2.6,
 atores=[{"id":"zica","de":[0.55,-1.95],"acao":"esfrega com escova"}],visiveis=[],
 camera=cam((0,[1.45,1.7,-2.05],[0.4,1.0,-2.45],42),(1,[1.43,1.68,-2.08],[0.4,1.0,-2.45],40)))
# F2
cena(frase=2,cenario="laticinio",escala="medio",duracao=3.2,principal="zica",acaoNarrada="confere a garrafa contra a luz",
 atores=[{"id":"zica","de":[0.85,0.4],"acao":"ergue a garrafa contra o lampião"}],objetosVisiveis=["placa_41"],
 camera=cam((0,[-1.2,1.4,-1.2],[1.2,1.0,0.3],50),(1,[-1.1,1.4,-1.4],[1.2,1.0,0.3],48)))
cena(frase=2,cenario="laticinio",escala="detalhe",foco="lampiao",duracao=2.6,
 atores=[{"id":"zica","de":[0.85,0.4],"acao":"gira a garrafa na luz"}],visiveis=[],
 camera=cam((0,[0.55,1.35,2.1],[1.55,0.95,0.75],44),(1,[0.6,1.33,2.05],[1.55,0.95,0.75],42)))
# F3
cena(frase=3,cenario="rua_padeiro",escala="aberto",duracao=3.6,principal="zica",
 atores=[{"id":"zica","de":[-2.85,-5.6],"ate":[-2.85,-6.6],"acao":"caminha ao lado da carroça"}],
 camera=cam((0,[-0.2,1.8,-12.8],[-2.3,1.0,-6.4],55),(1,[-0.3,1.8,-12.4],[-2.3,1.0,-6.4],55)))
# F4
cena(frase=4,cenario="rua_padeiro",escala="medio",duracao=3.4,principal="padeiro",
 atores=[{"id":"padeiro","de":[-2.45,-9.6],"acao":"dá um pão ao burro, rindo"},{"id":"zica","de":[-2.85,-7.6],"acao":"cruza os braços, impaciente"}],
 camera=cam((0,[1.3,1.5,-12.4],[-2.6,1.0,-8.6],50),(1,[1.2,1.5,-12.1],[-2.6,1.0,-8.6],50)))
# F5
cena(frase=5,cenario="rua_padeiro",escala="medio",duracao=3.0,principal="zica",acaoNarrada="troca a garrafa cheia pela vazia",
 atores=[{"id":"zica","de":[-2.85,-6.0],"ate":[-3.1,-6.7],"acao":"pousa a cheia e pega a vazia"}],objetosVisiveis=["degrau_padeiro"],
 camera=cam((0,[-2.95,1.5,-10.6],[-3.35,0.8,-6.6],54),(1,[-2.95,1.5,-10.3],[-3.35,0.8,-6.6],54)))
cena(frase=5,cenario="rua_padeiro",escala="detalhe",foco="garrafa_padeiro",duracao=2.5,
 atores=[{"id":"zica","de":[-3.1,-6.7],"acao":"mãos trocando as garrafas"}],visiveis=[],
 camera=cam((0,[-3.55,0.75,-5.6],[-3.6,0.3,-6.7],40),(1,[-3.55,0.72,-5.65],[-3.6,0.3,-6.7],38)))
# F6
cena(frase=6,cenario="rua_menino",escala="aberto",duracao=3.4,principal="menino",
 atores=[{"id":"menino","de":[-3.0,11.5],"ate":[-2.9,9.8],"acao":"corre de pijama com a garrafa erguida"},{"id":"zica","de":[-2.85,7.4],"acao":"vira para trás e ri"}],
 camera=cam((0,[3.5,1.4,16.5],[-2.9,0.9,9.6],50),(1,[3.3,1.4,16.1],[-2.9,0.9,9.6],50)))
# F7
cena(frase=7,cenario="rua_17",escala="medio",duracao=3.0,principal="zica",
 atores=[{"id":"zica","de":[-3.1,0.4],"acao":"pega a vazia e franze a testa"}],objetosVisiveis=["placa17"],
 camera=cam((0,[-2.7,1.6,4.6],[-3.3,1.3,-0.2],46),(1,[-2.7,1.6,4.3],[-3.3,1.3,-0.2],45)))
# F8
cena(frase=8,cenario="rua_17",escala="medio",duracao=2.8,principal="zica",acaoNarrada="bate a unha no vidro",
 atores=[{"id":"zica","de":[-3.1,0.4],"acao":"leva a garrafa ao ouvido"}],
 camera=cam((0,[-2.9,1.45,-3.0],[-3.1,1.0,0.4],48),(1,[-2.9,1.45,-2.8],[-3.1,1.0,0.4],47)))
cena(frase=8,cenario="rua_17",escala="detalhe",foco="maos:zica",duracao=2.6,enquadramento="rosto",
 atores=[{"id":"zica","de":[-3.1,0.4],"acao":"unha batendo no vidro"}],visiveis=[],
 camera=cam((0,[-2.2,1.5,1.45],[-3.1,1.42,0.4],34),(1,[-2.22,1.5,1.4],[-3.1,1.42,0.4],32)))
# F9
cena(frase=9,cenario="rua_17",escala="medio",duracao=3.0,principal="zica",
 atores=[{"id":"zica","de":[-3.1,0.4],"acao":"ergue a garrafa, séria"}],
 hud=[{"id":"onda_som","caixa":[0.1,0.06,0.9,0.22]}],
 camera=cam((0,[-2.2,1.4,4.4],[-3.1,1.0,0.4],48),(1,[-2.25,1.4,4.2],[-3.1,1.0,0.4],47)))
# F10
cena(frase=10,cenario="varanda_17",escala="medio",duracao=3.2,principal="vizinha",
 atores=[{"id":"vizinha","de":[0,0.2],"pose":"sentado","assento":"cadeira","acao":"serve o leite e a garrafa estoura"}],
 camera=cam((0,[1.1,1.35,-1.65],[0,0.75,0.0],56),(1,[1.05,1.35,-1.6],[0,0.75,0.0],55)))
# F11
cena(frase=11,cenario="rua_17",escala="medio",duracao=3.0,principal="zica",acaoNarrada="separa a garrafa no engradado",
 atores=[{"id":"zica","de":[-3.0,0.6],"ate":[-2.6,-0.3],"acao":"leva a garrafa até a carroça"}],
 camera=cam((0,[-3.0,1.5,-3.7],[-2.5,1.0,0.2],50),(1,[-3.0,1.5,-3.5],[-2.5,1.0,0.2],50)))
cena(frase=11,cenario="rua_17",escala="detalhe",foco="engradado_trincadas",duracao=2.6,
 atores=[{"id":"zica","de":[-2.6,-0.3],"acao":"pousa a garrafa trincada"}],visiveis=[],
 camera=cam((0,[-2.6,2.1,-1.4],[-1.75,1.45,-0.2],52),(1,[-2.58,2.08,-1.36],[-1.75,1.45,-0.2],51)))
# F12
cena(frase=12,cenario="calcada_predio",escala="medio",duracao=3.0,principal="homem_hoje",acaoNarrada="joga a caixinha no lixo",
 atores=[{"id":"homem_hoje","de":[-0.8,0.0],"ate":[-1.0,-0.15],"acao":"joga a caixinha sem olhar, no celular"}],objetosVisiveis=["lixeira"],
 camera=cam((0,[-0.95,1.3,2.45],[-1.2,0.85,-0.3],60),(1,[-0.95,1.3,2.3],[-1.2,0.85,-0.3],60)))
cena(frase=12,cenario="calcada_predio",escala="detalhe",foco="lixeira",duracao=2.5,
 atores=[{"id":"homem_hoje","de":[-1.0,-0.15],"acao":"mão soltando a caixinha"}],visiveis=[],
 camera=cam((0,[-1.62,1.05,0.65],[-1.5,0.4,-0.6],58),(1,[-1.62,1.03,0.62],[-1.5,0.4,-0.6],57)))
# F13
cena(frase=13,cenario="lixao",escala="aberto",duracao=3.6,objetosVisiveis=["pilha_caixinhas"],atores=[],
 hud=[{"id":"61_de_100","caixa":[0.15,0.06,0.85,0.18]}],
 camera=cam((0,[0,3.0,9.0],[0,2.0,-6],60),(1,[0,3.8,10.5],[0,2.0,-6],60)))
# F14
cena(frase=14,cenario="rua_17",escala="aberto",duracao=5.0,atores=[],objetosVisiveis=["degrau_17","carroca"],
 camera=cam((0,[1.8,3.4,5.0],[-2.0,0.7,0.5],58),(1,[2.8,6.0,6.5],[-2.0,0.7,0.5],58)))
for c in C: c["duracao"]=round(c["duracao"]*1.1,1)
json.dump(planta,open(__import__('os').path.join(__import__('os').path.dirname(__file__),'planta.json'),'w'),ensure_ascii=False,indent=1)
print(len(C),"cenas",sum(c["duracao"] for c in C),"s")
