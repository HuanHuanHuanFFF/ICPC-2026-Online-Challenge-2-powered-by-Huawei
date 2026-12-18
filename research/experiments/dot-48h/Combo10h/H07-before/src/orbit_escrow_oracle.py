"""Exhaust all one/two disjoint relative-orbit arcs on owned small instances."""
from pathlib import Path
import random,itertools,subprocess,json,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
r=random.Random(41897762)
out=Path('evidence/orbit-escrow-proof');out.mkdir(parents=True,exist_ok=True)
def word(x):return ' '.join(map(str,x))
def score(I,a):return I.judge(word(a).encode())
def gen(n,signature=None):
 a=list(range(1,n+1));b=a[:];U=[(15,r.randrange(50),r.randrange(1,200),1)for _ in a]
 if signature is None:
    r.shuffle(a);r.shuffle(b)
    G=[[r.randrange(101)for _ in a]for _ in a];R=[[f'{r.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
    pa={x:i for i,x in enumerate(a,1)};pb={x:i for i,x in enumerate(b,1)}
    W=[(r.randint(1,min(pa[x],pb[x])),r.randint(max(pa[x],pb[x]),n))for x in range(1,n+1)]
    D=[(x,y)for x in a for y in a if pa[x]<pa[y]and pb[x]<pb[y]and r.random()<.22]
    name='last'
 else:
    U=[(1,150,1,1)]*n;W=[(i,i)for i in a]
    loc=[signature[0],signature[1]]
    for p,o in zip(loc,([0,20,0],[20,0,0])):
       b[p:p+3]=b[p+1:p+3]+b[p:p+1]
       for q in range(p,p+3):W[q]=(p+1,p+3);U[q]=(1,o[q-p],1,1)
    G=[[1]*n for _ in a];R=[[0]*n for _ in a];D=[]
    for x,y in zip(a,a[1:]):G[x-1][y-1]=45
    for i,p in enumerate(loc):
       z=a[:];z[p],z[p+1]=z[p+1],z[p]
       initial=set(zip(a,a[1:]));replacement=set(zip(z,z[1:]))-initial
       for x,y in replacement:G[x-1][y-1]=100 if i==0 else 39
    name='joint-budget-refund'
 def ct(q):
    O=1;v=0
    for x in q:_,od,p,s=U[x-1];v+=O*p+od*s;O+=od
    return v
 B=ct(a) if signature is not None or r.randrange(3) else max(ct(a),ct(b))
 f=out/(name+'.in')
 f.write_text('\n'.join(map(word,[(n,1,B),*U,*G,*R,(len(D),),*D,*W]))+'\n')
 return f,Instance(f),a,b
def children(a,b):
 pos={x:i for i,x in enumerate(a)};seen=set();out=[]
 for i in range(len(a)):
    q=[];j=i
    while j not in seen:seen.add(j);q.append(j);j=pos[b[j]]
    m=len(q)
    for p in range(m):
       for L in range(2,m):
          s=q[p:p+L] if p+L<=m else q[p:]+q[:p+L-m]
          z={i:b[i]for i in s[:-1]};z[s[-1]]=a[s[0]];out.append(z)
 return out
def oracle(I,a,b):
 c=children(a,b);A=score(I,a);B=score(I,b);initial=max(A['score'],B['score'] if B['valid']else -1)
 old=initial;results=[];count=0;win=None
 for z in c:
    w=a[:]
    for i,x in z.items():w[i]=x
    k=score(I,w)
    if k['valid']:old=max(old,k['score'])
    results.append(k)
 high=old
 for j,q in enumerate(c):
    for k,z in enumerate(c[:j]):
       if q.keys()&z.keys():continue
       w=a[:]
       for i,x in (q|z).items():w[i]=x
       h=score(I,w);count+=1
       if h['valid']and h['score']>high+1e-13:high=h['score'];win=(results[j],results[k],h)
 return dict(single=len(c),pairs=count,base=initial,bestSingle=old,bestJoint=high,both_witness=win)
def call(f,I,a,b,mode=0):
 z=subprocess.run(['bin/orbitescrow-replay'],input=f.read_text()+word(a)+'\n'+word(b)+'\n'+str(mode)+'\n',text=True,capture_output=True,timeout=8,check=True)
 h=I.judge(z.stdout.encode());assert h['valid'],(h,z.stderr)
 return h,z.stderr.strip()
small=[]
for i in range(200):
 f,I,a,b=gen(r.randrange(7,15));o=oracle(I,a,b);h,t=call(f,I,a,b)
 assert abs(o['bestJoint']-h['score'])<1e-9,(i,o,h,t)
 small.append(o)
f,I,a,b=gen(183,(14,139));proof=oracle(I,a,b);h,t=call(f,I,a,b,1)
assert proof['bestSingle']<=proof['base']+1e-13,proof
assert h['score']>proof['base']+1e-13 and h['cost']==h['budget'] and abs(h['score']-proof['bestJoint'])<1e-9,(proof,h,t)
summary=dict(small=dict(graphs=len(small),single=sum(x['single']for x in small),pairs=sum(x['pairs']for x in small),only_joint_gain=sum(x['bestSingle']<=x['base']+1e-13 and x['bestJoint']>x['base']+1e-13 for x in small),joint_beats_single=sum(x['bestJoint']>x['bestSingle']+1e-13 for x in small)),wide=dict(proof=proof,result=h,trace=t))
(out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
(out/'small.jsonl').write_text('\n'.join(map(json.dumps,small))+'\n')
print(json.dumps(summary),flush=True)
