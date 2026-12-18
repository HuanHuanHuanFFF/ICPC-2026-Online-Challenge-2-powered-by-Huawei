"""Physical check of both-lane budget and adjacency plus a pure joint seam witness."""
from pathlib import Path
import itertools,random,json,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/joint-docks-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(20831657601)
word=lambda xs:' '.join(map(str,xs))
def graph(f,n,B,V,S,Ri,W):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Ri,(0,),*W]))+'\n')
    return Instance(f)
def costs(q,V):
    length=1;c=0
    for x in q:
       _,o,p,z=V[x-1];c+=length*p+z*o;length+=o
    return c
def wq(a,slots,L,Ri):
    q=list(a)
    for h,s in enumerate(slots):q[s-1]=a[slots[L[h]]-1];q[s]=a[slots[Ri[h]]]
    return q
def ask(f,I,a,S):
    req=f'{word(a)}\n{len(S)}\n{word(S)}\n'.encode()
    q=subprocess.run(['bin/jointdocks-replay'],input=f.read_bytes()+req,capture_output=True,check=True,timeout=5)
    meta=list(map(int,q.stderr.decode().split()[1:]));J=I.judge(q.stdout)
    assert J['valid'],(meta,J)
    return J,meta,list(map(int,q.stdout.split()))
def pair_cost(old,new,slots,V):
    fixed=set(old)-{old[s-1+k]for s in slots for k in (0,1)}
    pos={x:i+1 for i,x in enumerate(old)}
    vals=lambda l,r:(V[l-1][1]+V[r-1][1],V[l-1][2]+V[r-1][2])
    def pieces(q):
       left=sum(sum(V[z-1][1]for z in fixed if pos[z]<s)*vals(q[s-1],q[s])[1]+
                vals(q[s-1],q[s])[0]*sum(V[z-1][2]for z in fixed if pos[z]>s+1)for s in slots)
       within=sum(V[q[s-1]-1][1]*V[q[s]-1][2]for s in slots)
       across=sum(vals(q[i-1],q[i])[0]*vals(q[j-1],q[j])[1]for i,j in itertools.combinations(slots,2))
       return left+within+across
    return pieces(new)-pieces(old)
rows=[];count=0
for t in range(120):
    k=3 if t%3 else 4;n=k*6+3;a=list(range(1,n+1));S=[3+6*i for i in range(k)]
    Z=list(itertools.permutations(range(k)))
    v=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for x in a]
    B=costs(a,v)+(R.randrange(10**8,2*10**9)if t%3==1 else 0)
    W=[(x,x)for x in a]
    for s in S:
       if t%4==0:W[s-1]=(S[0],S[-1]);W[s]=(S[0]+1,S[-1]+1)
       else:W[s-1]=(R.randint(S[0],s),R.randint(s,S[-1]));W[s]=(R.randint(S[0]+1,s+1),R.randint(s+1,S[-1]+1))
    if t%8==0:B=10**13
    G=[[R.randrange(101)for x in a]for y in a];rr=[[f'{R.randrange(1001)/1000:.3f}'for x in a]for y in a]
    f=D/'last.in';I=graph(f,n,B,v,G,rr,W);root=I.judge(word(a).encode())
    allQ=[]
    for l,r in itertools.product(Z,Z):
       q=wq(a,S,l,r)
       assert costs(q,v)-root['cost']==pair_cost(a,q,S,v)
       count+=1
       val=I.judge(word(q).encode())
       if val['valid']:allQ.append(val)
    got,metrics,res=ask(f,I,a,S)
    assert got['score']<=max(q['score']for q in allQ)+2e-9
    assert got['score']>=root['score']-2e-9
    rows.append(dict(n=n,max=max(q['score']for q in allQ),got=got['score'],root=root['score'],
         opted=bool(metrics[0]),valid=len(allQ),fresh=metrics[4]))
# Three separated adjacent docks. Both single-lane directions provably lose
# for every nonidentity assignment, yet a coupled solution makes 3 new inner edges.
n=36;a=list(range(1,n+1));S=[5,14,28];P=list(range(3));l=[1,2,0];r=[2,0,1]
K=list(itertools.permutations(P));t=wq(a,S,l,r);B=n*(n+3)//2
V=[(1,1,1,1)]*n;W=[(x,x)for x in a];sel={z for p in S for z in(p,p+1)}
E=[[0]*n for _ in a]
for x,y in zip(a,a[1:]):
   if x not in sel and y not in sel:E[x-1][y-1]=60
for i,s in enumerate(S):
   W[s-1]=(S[0],S[-1]);W[s]=(S[0]+1,S[-1]+1)
   E[s-2][s-1]=80;E[s][s+1]=80;E[s-1][s]=86
   E[s-2][t[s-1]-1]=87;E[t[s]-1][s+1]=87;E[t[s-1]-1][t[s]-1]=100
f=D/'only-joint.in';I=graph(f,n,B,V,E,[[0]*n for _ in a],W)
old=I.judge(word(a).encode());target=I.judge(word(t).encode())
both=[I.judge(word(wq(a,S,x,y)).encode())for x,y in itertools.product(K,K)]
single=[I.judge(word(wq(a,S,x,y)).encode())for x,y in itertools.product(K,K)if tuple(P)in (x,y)and(list(x)!=P or list(y)!=P)]
assert all(v['valid']and v['score']<old['score']for v in single)
assert all(v['valid']for v in both)and target['score']==max(v['score']for v in both)and sum(v['score']==target['score']for v in both)==1
fixed=ask(f,I,a,S);blind=ask(f,I,a,[])
assert fixed[0]==blind[0]==target
q=dict(domains=len(rows),products=count,legal_products=sum(x['valid']for x in rows),
       honestly_improved=sum(x['opted']for x in rows),also_global_in_given_docks=sum(x['max']==x['got']for x in rows),
       joint_only=dict(n=n,docks=3,single_count=len(single),base=old,joint=target,
        fixed=fixed[1],blind=blind[1]),
       scope='all true physical products checked; heuristic joint generation; exact scope result only for the separately enumerated two-lane witness')
(D/'summary.json').write_text(json.dumps(q,indent=2)+'\n')
print(json.dumps(q),flush=True)
