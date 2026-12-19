# Storyboard de blocos: desenha o primeiro e o último quadro de cada cena, do ponto de vista exato da câmera da planta.
# Uso: python3 storyboard-blocos.py planta.json storyboard.png   (precisa de Pillow)
# Vermelho = personagens, azul = objetos, branco = garrafas, amarelo = placas, faixa amarela = legenda, retângulo preto = HUD.
import json,math
from PIL import Image,ImageDraw,ImageFont
import sys
P=json.load(open(sys.argv[1]))
SAIDA=sys.argv[2] if len(sys.argv)>2 else 'storyboard-blocos.png'
W,H=270,480
def basis(cam):
    pos,alvo=cam['pos'],cam['alvo'];f=[alvo[i]-pos[i] for i in range(3)];l=math.hypot(*f);f=[x/l for x in f]
    r=[-f[2],0,f[0]];rl=math.hypot(*r);r=[x/rl for x in r]
    u=[r[1]*f[2]-r[2]*f[1],r[2]*f[0]-r[0]*f[2],r[0]*f[1]-r[1]*f[0]];return pos,f,r,u
def proj(cam,B,p):
    pos,f,r,u=B;d=[p[i]-pos[i] for i in range(3)];z=sum(d[i]*f[i] for i in range(3))
    if z<0.05: return None
    th=math.tan(math.radians(cam['fov'])/2)
    return ((sum(d[i]*r[i] for i in range(3))/(z*th*0.5625)+1)/2*W,(1-sum(d[i]*u[i] for i in range(3))/(z*th))/2*H,z)
def boxes(cen):
    out={}
    objs=list(cen['objetos']);pend=objs[:]
    while pend:
        o=pend.pop(0);s=o.get('sobre')
        if s and s not in out: pend.append(o);continue
        base=o.get('base',out[s][1]+0 if s else 0) if not s else out[s][1]
        if 'base' in o: base=o['base']
        out[o['id']]=(base,base+o['tamanho'][2],o)
    return out
def solid(cx,cz,hx,hz,y0,y1,rot=0):
    c,s=math.cos(math.radians(rot)),math.sin(math.radians(rot))
    k=[(cx+i*hx*c-j*hz*s,cz+i*hx*s+j*hz*c) for i,j in[(-1,-1),(1,-1),(1,1),(-1,1)]]
    faces=[[(x,y0,z) for x,z in k],[(x,y1,z) for x,z in k]]
    for i in range(4):
        a,b=k[i],k[(i+1)%4];faces.append([(a[0],y0,a[1]),(b[0],y0,b[1]),(b[0],y1,b[1]),(a[0],y1,a[1])])
    return faces
def frame(cena,t):
    cen=P['cenarios'][cena['cenario']];ps=cena['camera']['pontos'];cam=ps[0] if t==0 else ps[-1];B=basis(cam)
    im=Image.new('RGB',(W,H),(235,228,210) if not cen.get('externo') else (190,215,235));d=ImageDraw.Draw(im)
    # chão
    L=cen['limites'];polys=[]
    for face in solid((L['x'][0]+L['x'][1])/2,(L['z'][0]+L['z'][1])/2,(L['x'][1]-L['x'][0])/2,(L['z'][1]-L['z'][0])/2,-0.01,0)[:1]:
        polys.append((face,(170,160,140),'chão'))
    if not cen.get('externo'):
        ht=cen.get('alturaTeto',2.8)
        for face in solid((L['x'][0]+L['x'][1])/2,(L['z'][0]+L['z'][1])/2,(L['x'][1]-L['x'][0])/2,(L['z'][1]-L['z'][0])/2,0,ht)[2:]:
            polys.append((face,(205,195,175),'parede'))
    for id_,(y0,y1,o) in boxes(cen).items():
        col=(120,150,190) if 'garrafa' not in id_ else (240,240,255)
        if 'placa' in id_: col=(250,210,60)
        for face in solid(o['centro'][0],o['centro'][1],o['tamanho'][0]/2,o['tamanho'][1]/2,y0,y1,o.get('rotacao',0)): polys.append((face,col,id_))
    for a in cena['atores']:
        pp=P['personagens'][a['id']];x,z=(a.get('ate') or a['de']) if t==1 else a['de']
        h=pp['altura']*(0.72 if a.get('pose')=='sentado' else 1)
        for face in solid(x,z,pp['raio'],pp['raio'],0,h): polys.append((face,(200,70,70),a['id']))
    drawn=[]
    for face,col,id_ in polys:
        pr=[proj(cam,B,p) for p in face]
        if any(p is None for p in pr): continue
        drawn.append((max(p[2] for p in pr) if id_ in('chão','parede') else sum(p[2] for p in pr)/len(pr),pr,col,id_))
    for z,pr,col,id_ in sorted(drawn,key=lambda x:-x[0]):
        d.polygon([(p[0],p[1]) for p in pr],fill=col,outline=(40,40,40))
    f0,f1=0.62*H,0.78*H;d.rectangle([0,f0,W,f1],outline=(255,220,0))
    for h in cena.get('hud',[]):
        x0,y0,x1,y1=h['caixa'];d.rectangle([x0*W,y0*H,x1*W,y1*H],outline=(0,0,0),width=2);d.text((x0*W+3,y0*H+3),h['id'],fill=(0,0,0))
    d.text((4,H-14),f"c{cena['n']} F{cena['frase']} {cena['escala']} {'ini' if t==0 else 'fim'}",fill=(0,0,0))
    return im
rows=(len(P['cenas'])+4)//5
sheet=Image.new('RGB',(W*10,H*rows),(255,255,255))
for i,c in enumerate(P['cenas']):
    for t in(0,1):
        col=(i%5)*2+t;row=i//5
        sheet.paste(frame(c,t),(col*W,row*H))
sheet.save(SAIDA)
print('storyboard salvo em',SAIDA)
