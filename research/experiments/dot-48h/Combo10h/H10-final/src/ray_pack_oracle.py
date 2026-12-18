"""Independent sparse swap physical oracle over collinear, nested, and hard-budget menus."""
from pathlib import Path
import hashlib,itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/ray-pack-proof');d.mkdir(exist_ok=True,parents=True)
rng=random.Random(7325460191);W=lambda x:' '.join(map(str,x))
def put(name,a,V,G,R,A,T,B):
 f=d/name;f.write_text('\n'.join(map(W,[(len(a),1,B),*V,*G,*R,(len(A),),*A,*T]))+'\n')
 return f,Instance(f)
def cost(a,V):
 h=1;c=0
 for i in a:
  _,o,p,q=V[i-1];c+=p*h+q*o;h+=o
 return c
def words(a,pairs,mask):
 b=a[:]
 for i,(l,r) in enumerate(pairs):
  if mask>>i&1:b[l-1],b[r-1]=b[r-1],b[l-1]
 return b
def run(f,I,a,menu=()):
 body=f.read_bytes()+(W(a)+'\n'+str(len(menu))+'\n'+''.join(W(p)+'\n'for p in menu)).encode()
 x=subprocess.run(['bin/raypack-replay'],input=body,capture_output=True,check=True,timeout=5)
 y=I.judge(x.stdout);t=x.stderr.decode().split();assert y['valid']and t[0]=='RAYCASE'
 return y,list(map(int,x.stdout.split())),t
K=T=L=S=0
for test in range(210):
 m=rng.randrange(3,9);n=6*m+3;a=list(range(1,n+1));p=rng.randrange(1,10000)
 mode=test%3
 A=[3*i+2 for i in range(m)];B=[3*(m+i)+2 for i in range(m)]
 if mode==1:rng.shuffle(B)
 if mode==2:B=B[::-1]
 pairs=list(zip(A,B));V=[(rng.randrange(101),rng.randrange(50001),p if mode<2 else rng.randrange(1,10001),rng.randrange(1,10001))for _ in a]
 G=[[rng.randrange(101)for _ in a]for _ in a]
 R=[[f'{rng.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 locked=set(a)-set(A)-set(B)
 arcs=[(x,y)for x,y in itertools.combinations(sorted(locked),2)if rng.random()<.042]
 f,I=put('last.in',a,V,G,R,arcs,[(1,n)]*n,cost(a,V)+rng.randrange(25000000))
 forms=[words(a,pairs,b)for b in range(1<<m)]
 base=cost(a,V);delta=[cost(w,V)-base for w in forms]
 assert all(delta[mask]==sum(delta[1<<q]for q in range(m)if mask>>q&1)for mask in range(1<<m))
 hits=[I.judge(W(q).encode())for q in forms]
 good=[q for q in hits if q['valid']]
 y,w,t=run(f,I,a,pairs)
 assert abs(y['score']-max(q['score']for q in good))<2.e-10 and int(t[6])==1,(test,y,w,t)
 T+=len(hits);K+=1;L+=len(good);S+=int(t[1])
wide=[]
for n,pairs in [(121,[(20,39),(85,104)]),(247,[(15,203),(43,231)])]:
 a=list(range(1,n+1));p=700;G=[[0]*n for i in a];R0=[[0]*n for i in a];V=[(24,30000,p,10000)for i in a]
 V[pairs[0][1]-1]=(24,30001,p,10000)
 V[pairs[1][0]-1]=(24,30001,p,10000)
 for x,y in zip(a,a[1:]):G[x-1][y-1]=30
 for j,(l,r) in enumerate(pairs):
  u=words(a,pairs,1<<j)
  for z in (l-2,l-1,r-2,r-1):
   G[u[z]-1][u[z+1]-1]=95 if j==0 else 20
 b=cost(a,V);joint=words(a,pairs,3);assert cost(joint,V)==b
 w=[(x,x)for x in a]
 for l,r in pairs:w[l-1]=w[r-1]=(l,r)
 f,I=put('wide-'+str(n)+'.in',a,V,G,R0,[],w,b)
 root=I.judge(W(a).encode());best=I.judge(W(joint).encode())
 u=I.judge(W(words(a,pairs,1)).encode());v=I.judge(W(words(a,pairs,2)).encode())
 assert not u['valid'] and v['valid'] and v['score']<root['score'] and best['valid'] and best['score']>root['score']
 x,z,t=run(f,I,a,pairs);y,c,u0=run(f,I,a)
 assert z==joint and y['score']>=best['score']-1.e-11,(n,t,u0)
 wide.append(dict(n=n,fees=[cost(words(a,pairs,k),V)for k in range(4)],root=root['score'],
           saving_alone=v['score'],joint=best['score'],blind=y['score'],blind_exact=c==joint,
           conditional_trace=t,blind_trace=u0,sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
s=dict(tiny_scopes=K,physical=T,legal=L,returned_better=S,wide=wide)
(d/'summary.json').write_text(json.dumps(s,indent=2)+'\n');print(json.dumps(s),flush=True)
