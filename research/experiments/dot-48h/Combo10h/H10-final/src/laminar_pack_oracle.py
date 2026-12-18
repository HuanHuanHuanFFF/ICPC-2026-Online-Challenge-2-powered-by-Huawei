"""Blind holdout where differently directed shifts cancel a hard-budget tax."""
from pathlib import Path
import hashlib,json,math,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/laminar-pack-proof');D.mkdir(exist_ok=True,parents=True)
def W(a):return ' '.join(map(str,a))
def cost(a,V):
 h=1;c=0
 for x in a:
  _,o,p,q=V[x-1]
  c+=p*h+o*q;h+=o
 return c
def plan(a,pairs,bit):
 w=a.copy()
 for i,(x,y) in enumerate(pairs):
  if bit>>i&1:w[x-1],w[y-1]=w[y-1],w[x-1]
 return w
def score(I,w):return I.judge(W(w).encode())
def run(f,I,model,root,given=()):
 r=subprocess.run(['bin/'+model+'-replay'],input=f.read_bytes()+
    (W(root)+'\n'+str(len(given))+'\n'+''.join(W(z)+'\n'for z in given)).encode(),
    capture_output=True,check=True,timeout=5)
 q=I.judge(r.stdout);t=r.stderr.decode().split()
 assert q['valid'],(q,t)
 return q,list(map(int,r.stdout.split())),t
rng=random.Random(473935408012)
R=[]
for t in range(36):
 h=rng.randrange(9,51);k=rng.randrange(10,45);a=rng.randrange(3,11)
 if t%2==0:
   g=[(a,a+h),(a+h+4,a+h+4+k)]
 else:
   g=[(a,a+h+k+12),(a+4,a+4+k)]
 n=max(y for x,y in g)+rng.randrange(5,18)
 root=list(range(1,n+1));P=rng.randrange(750,1001);b=rng.randrange(2,17)
 V=[(24,P,P,10000)for _ in root]
 l,r=g[0];y,z=g[1]
 V[r-1]=(24,P+b,P,10000)
 d=max(1,((r-l)*b)//(z-y));V[z-1]=(24,P,P+d,10000)
 F=[plan(root,g,j)for j in range(4)]
 C=[cost(q,V)for q in F];B=max(C[0],C[3])
 assert 0<=C[3]-C[0]<=C[1]-C[0] and C[1]>B and C[2]<C[0] and C[3]==C[1]+C[2]-C[0],(t,C,g)
 # The sorted coordinates make the switch on each separate component well defined.
 # The outside switch and the inner one are nested, not crossing.
 S=[[0]*n for i in root]
 for u,v in zip(root,root[1:]):S[u-1][v-1]=47
 for i,(p,q)in enumerate(g):
    for j in (p-2,p-1,q-2,q-1):S[F[1<<i][j]-1][F[1<<i][j+1]-1]=99 if i==0 else 35
 T=[(i,i)for i in root]
 for p,q in g:T[p-1]=T[q-1]=(p,q)
 file=D/(f'geometry-{t}.in'if t<2 else 'last.in')
 file.write_text('\n'.join(map(W,[(n,1,B),*V,*S,*([[0]*n]*n),(0,),*T]))+'\n')
 I=Instance(file);rs=[score(I,w)for w in F]
 assert rs[0]['valid']and not rs[1]['valid']and rs[2]['valid']and rs[3]['valid']
 assert rs[2]['score']<rs[0]['score']<rs[3]['score']
 z,word,c=run(file,I,'laminarpack',root)
 x,blind_trace,ot=run(file,I,'raypack',root)
 q,wo,condition=run(file,I,'laminarpack',root,g)
 assert word==F[3] and wo==F[3] and blind_trace!=F[3],(t,n,c,ot,condition)
 R.append(dict(geometry='nested'if t%2 else 'disjoint',n=n,pairs=g,ray_vectors=[[b,0],[0,d]],
       determinant=b*d,fees=C,B=B,root=rs[0]['score'],cheaper_single=rs[2]['score'],target=rs[3]['score'],
       new_blind=z['score'],old_blind=x['score'],new_trace=c,old_trace=ot,conditioned_trace=condition,
       input_hash=hashlib.sha256(file.read_bytes()).hexdigest()))
s=dict(blind=R,n_cases=len(R),both_ways=len(R),old_missed=len(R),
   varied_n=[min(z['n']for z in R),max(z['n']for z in R)],
   raw_gain=[min(z['target']-z['root']for z in R),max(z['target']-z['root']for z in R)])
(D/'summary.json').write_text(json.dumps(s,indent=2)+'\n');print({k:v for k,v in s.items()if k!='blind'},flush=True)
