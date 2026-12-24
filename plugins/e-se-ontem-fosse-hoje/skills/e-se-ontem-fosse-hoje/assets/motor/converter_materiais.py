# src/ -> mat/: texturas (.tx) e modelos (.m3d) em formato cru, para o C++ mapear na memoria
import json,glob,os,sys,struct,numpy as np
from PIL import Image
from concurrent.futures import ProcessPoolExecutor
S=os.environ.get('SRC','src'); O=os.environ.get('MAT','mat'); os.makedirs(O,exist_ok=True)
PRETO={'grass_medium_01','grass_medium_02','weed_plant_02','island_tree_01_leaves','island_tree_02_leaves','tree_small_02_leaves','potted_plant_01_leaves','potted_plant_02_leaves','dandelion_01'}
def lin(a): return np.where(a<=.04045,a/12.92,((a+.055)/1.055)**2.4)
def reduz(a): h,w=a.shape[:2]; return a.reshape(h//2,2,w//2,2,-1).mean((1,3))
def tex(j):
    base,diff,nor,rou,canal=j; out=f'{O}/{base}.tx'
    if os.path.exists(out): return
    d=np.asarray(Image.open(diff).convert('RGB'),np.float32)/255; n0=1024 if min(d.shape[:2])>=1024 else 512
    f=lambda p:np.asarray(Image.open(p).convert('RGB').resize((n0,n0),Image.BOX if 0 else Image.LANCZOS),np.float32)/255
    d=f(diff); n=f(nor) if nor else np.full((n0,n0,3),(.5,.5,1),np.float32); r=f(rou)[...,canal:canal+1] if rou else np.full((n0,n0,1),.8,np.float32)
    al=np.clip((d.max(2,keepdims=True)-.035)/.05,0,1) if base in PRETO else np.ones((n0,n0,1),np.float32)
    L=lin(d); m=(L*al).sum((0,1))/al.sum()
    A=np.concatenate([L*al,al],2); N=np.concatenate([n[...,:2]*2-1,r,al],2); blob=[]
    k=n0; niv=0
    while k>=4:
        a=A[...,:3]/np.maximum(A[...,3:],1e-4); a=np.where(A[...,3:]>.003,a,m); s=np.sqrt(np.clip(a,0,1))
        blob.append((np.concatenate([s,A[...,3:]],2)*255+.5).astype(np.uint8).tobytes()); blob.append((np.concatenate([N[...,:2]*.5+.5,N[...,2:3],np.zeros_like(N[...,3:])],2)*255+.5).astype(np.uint8).tobytes())
        A=reduz(A); N=reduz(N); k//=2; niv+=1
    open(out,'wb').write(struct.pack('<4sii3f',b'TX01',n0,niv,*m)+b'\0'*8+b''.join(blob))   # 32 bytes de cabeca
def acha(uris,q): 
    for u in uris:
        if q in os.path.basename(u): return u
def modelo(g):
    nome=g.split('/')[-3]; d=os.path.dirname(g); j=json.load(open(g)); bufs=[np.fromfile(f"{d}/{b['uri']}",np.uint8) for b in j['buffers']]; jobs=[]; partes=[]
    def ac(i):
        a=j['accessors'][i]; v=j['bufferViews'][a['bufferView']]; t={5126:np.float32,5123:np.uint16,5125:np.uint32,5121:np.uint8}[a['componentType']]; c={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4}[a['type']]; o=v.get('byteOffset',0)+a.get('byteOffset',0); sz=np.dtype(t).itemsize*c; st=v.get('byteStride',sz); b=bufs[v['buffer']]
        if st==sz: return b[o:o+a['count']*sz].view(t).reshape(-1,c) if o%np.dtype(t).itemsize==0 else np.frombuffer(b[o:o+a['count']*sz].tobytes(),t).reshape(-1,c)
        return np.frombuffer(np.lib.stride_tricks.as_strided(b[o:],(a['count'],sz),(st,1)).tobytes(),t).reshape(-1,c)
    img=[i['uri'] for i in j['images']]; mats=[]
    for m in j['materials']:
        g_=lambda t:f"{d}/{img[j['textures'][t['index']]['source']]}" if t else None; p=m.get('pbrMetallicRoughness',{}); a=g_(p.get('baseColorTexture')); n=g_(m.get('normalTexture')); r=g_(p.get('metallicRoughnessTexture')); b=m['name']; ex=lambda q:q if q and os.path.exists(q) else None
        if ex(a): jobs.append((b,a,ex(n),ex(r),1))
        mats.append((b if ex(a) else '',p.get('baseColorFactor',[1,1,1,1]),m.get('alphaMode','')!='' ))
    for ni,n in enumerate(j['nodes']):
        if 'mesh' not in n: continue
        q=n.get('rotation',[0,0,0,1]); s=n.get('scale',[1,1,1]); x,y,z,w=q; R=np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]],np.float32)
        for p in j['meshes'][n['mesh']]['primitives']:
            P=ac(p['attributes']['POSITION'])*np.float32(s)@R.T; N=ac(p['attributes']['NORMAL'])@R.T; U=ac(p['attributes']['TEXCOORD_0']) if 'TEXCOORD_0' in p['attributes'] else np.zeros((len(P),2),np.float32); I=ac(p['indices']).astype(np.int32).reshape(-1,3)
            tr=np.float32(n.get('translation',[0,0,0])); partes.append((ni,mats[p['material']],P.astype(np.float32),N.astype(np.float32),U.astype(np.float32),I,tr,n.get('name','')))
    with open(f'{O}/{nome}.m3d','wb') as f:
        f.write(struct.pack('<4si',b'M3D1',len(partes)))
        for ni,(b,c,al),P,N,U,I,tr,nn in partes: f.write(struct.pack('<i3f48s3fiii',ni,*tr,b.encode()[:47],*c[:3],int(al),len(P),len(I))); f.write(P.tobytes()); f.write(N.tobytes()); f.write(U.tobytes()); f.write(I.tobytes())
    print(nome,len(partes),[ (p[7],len(p[5])) for p in partes][:5]); return jobs
def ceu(h):
    out=f"{O}/{os.path.basename(h)[:-4]}.ceu"; b=open(h,'rb').read(); i=b.index(b'\n\n')+2; e=b.index(b'\n',i); t=b[i:e].split(); H,W=int(t[1]),int(t[3]); p=e+1; img=np.zeros((H,W,4),np.uint8); a=np.frombuffer(b,np.uint8)
    for y in range(H):
        p+=4
        for c in range(4):
            x=0
            while x<W:
                n=int(a[p]); p+=1
                if n>128: img[y,x:x+n-128,c]=a[p]; p+=1; x+=n-128
                else: img[y,x:x+n,c]=a[p:p+n]; p+=n; x+=n
    f=img[...,:3].astype(np.float32)*np.exp2(img[...,3:].astype(np.float32)-136); y,x=np.unravel_index(f.sum(2).argmax(),(H,W)); print('ceu',W,H,'sol em',x/W,y/H,'max',f.max(),'media',f[:H//2].mean((0,1)))
    open(out,'wb').write(struct.pack('<4sii2f',b'CEU1',W,H,x/W,y/H)+b'\0'*12+f.tobytes())
if __name__=='__main__':
    J=[]
    for g in sorted(glob.glob(S+'/*/1k/*.gltf')):
        try: J+=modelo(g)
        except Exception as e: print('ERRO',g,repr(e))
    for t in sorted(glob.glob(S+'/*/1k')):
        n=t.split('/')[-2]
        if glob.glob(t+'/*.gltf'): continue
        fs=glob.glob(t+'/*.jpg')+glob.glob(t+'/*.png'); dd=acha(fs,'_diff_') or acha(fs,'_albedo_') or acha(fs,'_col'); no=acha(fs,'_nor_gl_'); ro=acha(fs,'_rough_'); ar=acha(fs,'_arm_')
        if dd: J.append((n,dd,no,ro or ar,1))
        else: print('sem cor',n,fs)
    with ProcessPoolExecutor(4) as e: list(e.map(tex,J))
    for h in glob.glob(S+'/hdr/*.hdr'): ceu(h)
