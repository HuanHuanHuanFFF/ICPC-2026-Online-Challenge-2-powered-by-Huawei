"""Paired known parents only: exact affine cut on balanced gauges, and rejection otherwise."""
from pathlib import Path
import itertools,random,subprocess,json,sys,re
sys.path.insert(0,'bench_evidence')
from judge import Instance
folder=Path('evidence/cyclegauge-proof');folder.mkdir(parents=True,exist_ok=True)
R=random.Random(485014018)
def word(x):return ' '.join(map(str,x))
def mk(name,V,S,Ri,W,D,B,L=1):
 p=folder/(name+'.in');p.write_text('\n'.join(map(word,[(len(V),L,B),*V,*S,*Ri,(len(D),),*D,*W]))+'\n')
 return p,Instance(p)
def generated(m):
 n=m*2;a=list(range(1,n+1));b=a[:];R.shuffle(a);R.shuffle(b)
 A={x:i for i,x in enumerate(a,1)};B={x:i for i,x in enumerate(b,1)}
 W=[(R.randint(1,min(A[x],B[x])),R.randint(max(A[x],B[x]),n))for x in range(1,n+1)]
 D=[(x,y)for x in a for y in a if A[x]<A[y]and B[x]<B[y]and R.random()<.18]
 v=[(R.randrange(101),R.randrange(50001),R.randint(1,10000),R.randint(1,10000))for x in a]
 g=[[R.randrange(101)for _ in a]for _ in a];rr=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 def cost(w):
    o=1;c=0
    for i in w:_,x,y,z=v[i-1];c+=o*y+x*z;o+=x
    return c
 return *mk('last',v,g,rr,W,D,max(cost(a),cost(b))),a,b
def rotatewords(a,b):
 at={v:i for i,v in enumerate(a)};seen=set();cuts=[]
 for i in range(len(a)):
    e=[];p=i
    while p not in seen:seen.add(p);e.append(p);p=at[b[p]]
    if len(e)>1:cuts.append(e)
 for w in itertools.product([0,1],repeat=len(cuts)):
    z=a[:]
    for s,c in zip(w,cuts):
       if s:
          for i in c:z[i]=b[i]
    yield z
def planted(m,large=False,negative=False):
 P=list(range(m))
 if large:
    while True:
        v=R.sample(P,m);g=P+v
        arcs=list(zip(g,g[1:]))
        if len(set(arcs))==len(arcs)and all(x!=y for x,y in arcs):break
 else:g=P+P;arcs=list(zip(g,g[1:]))
 n=2*m;a=list(range(1,n+1));b=a[:];at={}
 for i,k in enumerate(g):at.setdefault(k,[]).append(i)
 for (i,j) in at.values():b[i],b[j]=a[j],a[i]
 wanted=[R.randrange(2)for _ in P]
 W=[(at[u][0]+1,at[u][1]+1)for u in g]
 weights={}
 for i,(u,v) in enumerate(arcs):
    for x,y in itertools.product([0,1],repeat=2):
       chosen=(b if x else a)[i],(b if y else a)[i+1]
       same=(x^wanted[u])==(y^wanted[v])
       if negative and (u,v)==(m-1,0):same=not same
       val=100 if same else 1
       assert chosen not in weights or weights[chosen]==val
       weights[chosen]=val
 G=[[weights.get((x,y),1)for y in a]for x in a];rr=[[0]*n for i in a]
 f,I=mk(('wide'if large else 'frustrated'if negative else 'tinybalanced'),[(1,1,1,1)]*n,G,rr,W,[],n*(n+3)//2)
 expected=[(b if wanted[u] else a)[i]for i,u in enumerate(g)]
 nei={i:set()for i in P}
 for x,y in arcs:nei[x].add(y);nei[y].add(x)
 wide=max(sum(any(y>=i for y in nei[x])for x in range(i))for i in P)
 return f,I,a,b,expected,wide
def evaluate(f,I,a,b,mode):
 G0=max(I.judge(word(a).encode())['quality_milli'],I.judge(word(b).encode())['quality_milli'],1)
 original_B=I.B;I.B=10**18
 q=subprocess.run(['bin/cyclegauge-replay'],input=f.read_text()+word(a)+'\n'+word(b)+'\n'+str(mode)+'\n3\n',text=True,capture_output=True,timeout=7,check=True)
 z=I.judge(q.stdout.encode());assert z['valid']
 status='exactScalar 1' in q.stderr
 def val(t):
    if mode==0:return t['quality_milli']
    return t['quality_milli']*original_B*500000-mode*t['cost']*G0*500000-t['risk_milli']*original_B*G0
 optimal=None;count=0
 if I.n<=24 and status:
    scores=[I.judge(word(w).encode())for w in rotatewords(a,b)]
    count=sum(k['valid']for k in scores);optimal=max(val(k)for k in scores if k['valid'])
    assert val(z)==optimal,(mode,original_B,G0,z,optimal,q.stderr)
 I.B=original_B
 return status,count,I.judge(q.stdout.encode()),q.stderr.strip()
record=[]
for k in range(350):
 if k%3==0:f,I,a,b,_,_=planted(R.randrange(3,11))
 else:f,I,a,b=generated(R.randrange(4,11))
 m=k%3
 state,count,q,trace=evaluate(f,I,a,b,m)
 record.append(dict(k=k,mode=m,n=I.n,accepted=state,independent_geometry=count,output=q,trace=trace))
f,I,a,b,goal,w=planted(240,large=True)
x,n,z,log=evaluate(f,I,a,b,0)
assert x and z==I.judge(word(goal).encode()) and w>10,(log,w,z)
wide=dict(n=480,raw=240,minimum_order_width=w,old=I.judge(word(a).encode()),other=I.judge(word(b).encode()),result=z,trace=log)
d,q=Path('evidence/cyclecut-proof/wide.parents'),Path('evidence/cyclecut-proof/wide.optimal')
d.write_text(word(a)+'\n'+word(b)+'\n');q.write_text(word(goal)+'\n')
f,I,a,b,goal,w=planted(3,negative=True)
ok,n,x,log=evaluate(f,I,a,b,0);assert ok and 'branches 1 fullyCovered 1' in log,log
s=dict(small=dict(cases=len(record),accepted=sum(q['accepted']for q in record),all_words_in_checked_scopes=sum(q['independent_geometry']for q in record),skipped=sum(not q['accepted']for q in record)),large=wide,frustrated=log)
(folder/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
(folder/'small.jsonl').write_text('\n'.join(map(json.dumps,record))+'\n')
print(json.dumps(s),flush=True)
