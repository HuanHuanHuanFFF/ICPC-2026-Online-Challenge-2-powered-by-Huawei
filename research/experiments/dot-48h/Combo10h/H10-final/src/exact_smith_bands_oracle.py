"""Independent brute checks of fixed-rank-band objective and certification."""
from pathlib import Path
import itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/exact-smith-bands-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(242312571649)
word=lambda q:' '.join(map(str,q))
def fee(a,V):
 O=1;c=0
 for x in a:
    _,o,p,q=V[x-1];c+=O*p+q*o;O+=o
 return c
def setup(f,n,B,V,G,Ri,A,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(A),),*A,*W]))+'\n')
 return Instance(f)
def ask(f,I):
 box=subprocess.run(['bin/exactsmithbands-replay'],input=f.read_bytes(),capture_output=True,check=True,timeout=5)
 ok,solver,bands,width,steps,proven=map(int,box.stderr.decode().split()[1:7]);gap=float(box.stderr.decode().split()[-1])
 q=I.judge(box.stdout)
 assert ok and q['valid']and q['cost']==q['budget'],(q,box.stderr)
 return dict(score=q,solved=bool(solver),bands=bands,width=width,steps=steps,proved=bool(proven),gap=gap),list(map(int,box.stdout.split()))
rows=[]
for t in range(214):
 sk=[R.randrange(2,5)for _ in range(R.randrange(2,4))]
 n=sum(sk);a=list(range(1,n+1));R.shuffle(a);P=[];i=0;V=[None]*n
 W=[(1,n)]*n;A=[]
 for j,s in enumerate(sk):
    o=a[i:i+s];P.append(o);i+=s
    for x in o:
       p=R.randrange(1,10001//max(1,j));V[x-1]=(R.randrange(101),(j+1)*p,p,R.randrange(1,10001))
    Wg=R.randrange(4)
    for k,x in enumerate(o):
       rr=i-s+k+1
       if Wg==0:W[x-1]=(R.randrange(1,rr+1),R.randrange(rr,n+1))
       for y in o[k+1:]:
          if R.random()<.21:A.append((x,y))
 B=fee(a,V)
 G=[[R.randrange(101)for _ in a]for _ in a]
 Ri=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 f=D/'last.in';I=setup(f,n,B,V,G,Ri,A,W)
 d=[];count=0
 for q in itertools.product(*(itertools.permutations(o)for o in P)):
    path=sum((list(x)for x in q),[])
    v=I.judge(word(path).encode())
    if v['valid']:d.append(v['score'])
    count+=1
 assert d
 got,_=ask(f,I)
 v=max(d);assert got['solved'] and got['score']['score']<=v+2e-9
 if got['proved']:assert v-got['score']['score']<2e-9
 rows.append(dict(n=n,variants=count,valid=len(d),optimum=v,**got))
# An instance with 32 genuine sections (whole problem n=192).
n=192;a=list(range(1,n+1));K=6;P=[a[i:i+K]for i in range(0,n,K)]
V=[(1,100*(1+i//K),100,1)for i in range(n)]
target=sum((p[::-1]for p in P),[])
B=fee(a,V);assert B==fee(target,V)
E=set(zip(target,target[1:]));G=[[100 if(x,y)in E else 1 for y in a]for x in a]
f=D/'band-chain-192.in';I=setup(f,n,B,V,G,[[0]*n for _ in a],[],[(1,n)]*n)
got,seq=ask(f,I)
assert seq==target and got['solved']and got['proved'] and got['bands']==32 and got['width']==6
q=I.judge(word(target).encode());old=I.judge(word(a).encode());assert q==got['score']
result=dict(domains=len(rows),physical_profiles=sum(r['variants']for r in rows),
     legal_profiles=sum(r['valid']for r in rows),global_optima=sum(abs(x['score']['score']-x['optimum'])<2e-9 for x in rows),
     exact_certified=sum(r['proved']for r in rows),
     max_uncertified_error=max((r['optimum']-r['score']['score']for r in rows if not r['proved']),default=0.),
     wide=dict(n=n,original=old,target=q,**got),
     scope='complete affine DP inside fixed membership bands; true nonlinear optimality claimed only for closed log tangent or separately exhaustive cases')
(D/'summary.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result),flush=True)
