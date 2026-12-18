"""Check disjoint corridor capacity, blind multiple long swaps and hard-fee lanes."""
from pathlib import Path
import hashlib,json,math,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/corridor-weave-proof');D.mkdir(exist_ok=True,parents=True)
word=lambda z:' '.join(map(str,z))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def fee(a,V):
   O=1;c=0
   for x in a:
      _,o,p,q=V[x-1];c+=O*p+o*q;O+=o
   return c
def write(f,n,B,V,G,Ri,arcs,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(arcs),),*arcs,*W]))+'\n')
 return Instance(f)
def go(exe,f,I,base,scout):
    wire=f.read_bytes()+(word(base)+'\n'+word(scout)+'\n').encode()
    r=subprocess.run(['bin/'+exe],input=wire,capture_output=True,check=True,timeout=5)
    q=I.judge(r.stdout);assert q['valid'],(f,r.stderr,q)
    path=list(map(int,r.stdout.split()));t=r.stderr.decode().splitlines()
    return q,path,t
wide=[]
for hard in (False,True):
    n=396;a=list(range(1,n+1));b=a[:]
    V=[(3,1+(x*17)%48,1,1)for x in a];W=[(1,n)]*n
    for k in range(6):
       x=8+64*k;y=x+27
       v=50 if k%2 else 46
       V[x-1]=(3,v,1,1);V[y-1]=(3,96-v,1,1)
       b[x-1],b[y-1]=b[y-1],b[x-1]
       needle=(x+y)//2
       W[needle-1]=(needle,needle)
    C=fee(a,V);assert fee(b,V)==C
    B=C if hard else 10**12
    E=[[0]*n for _ in a];Ri=[[0]*n for _ in a]
    for x,y in zip(a,a[1:]):E[x-1][y-1]=24
    for x,y in zip(b,b[1:]):E[x-1][y-1]=100
    f=D/('hard-396.in'if hard else 'loose-396.in')
    I=write(f,n,B,V,E,Ri,[],W)
    opt=I.judge(word(b).encode());root=I.judge(word(a).encode());assert root['valid']and opt['valid']
    former,p0,t0=go('shadowpairs-replay',f,I,a,a)
    q,p,u=go('corridorweave-replay',f,I,a,a)
    assert q['score']<=opt['score']+2e-8
    span=max(abs(i-x)for i,x in enumerate(p,1))
    wide.append(dict(hard=hard,file_sha256=sha(f),n=n,original=root['score'],target=opt['score'],
       old4=former['score'],old4_trace=t0,flow=q['score'],flow_trace=u,matched_target=p==b,
       travelers_real=sum(x!=y for x,y in zip(p,a)),span=span,exact_C=q['cost']==B))
ordinary=[]
for row in map(json.loads,Path('bench_evidence/shadow-early/roots.jsonl').read_text().splitlines()):
    f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert sha(f)==row['case']['sha256']
    I=Instance(f);a,b=[list(map(int,z['order'].split()))for z in row['roots']]
    base=I.judge(word(a).encode())
    q,path,t=go('corridorweave-replay',f,I,a,b)
    p={x:i for i,x in enumerate(a)}
    ordinary.append(dict(name=f.name,time=row['seconds'],source_sha256=sha(f),ordinary_gain=q['score']-base['score'],
       changed=sum(x!=y for x,y in zip(a,path)),span=max(abs(i-p[x])for i,x in enumerate(path)),trace=t))
r=dict(ordinary_direct=sum(z['ordinary_gain']>1e-12 for z in ordinary),ordinary_long=sum(z['span']>=8 for z in ordinary),
    ordinary=ordinary,wide=wide)
(D/'summary.json').write_text(json.dumps(r,indent=2)+'\n')
print(json.dumps({k:v for k,v in r.items()if k!='ordinary'},indent=2),flush=True)
