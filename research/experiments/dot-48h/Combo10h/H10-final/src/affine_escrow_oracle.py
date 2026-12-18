"""Independent physical mixes of two assignment parents, including a separate exact-budget witness."""
from pathlib import Path
import json,subprocess,random,itertools,sys,math
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/affine-escrow-proof');d.mkdir(exist_ok=True,parents=True)
R=random.Random(16571594509)
word=lambda w:' '.join(map(str,w))
def cost(w,v):
    L=1;tot=0
    for x in w:
       _,o,p,q=v[x-1];tot+=L*p+q*o;L+=o
    return tot
def data(f,n,B,V,S,Ri,A,W):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Ri,(len(A),),*A,*W]))+'\n')
    return Instance(f)
def scope(a,b):
    fromslot={s:i for i,s in enumerate(a)}
    visited=set();C=[]
    for k in range(len(a)):
       if a[k]==b[k]or k in visited:continue
       z=k;p=[]
       while z not in visited:
          visited.add(z);p.append(z);z=fromslot[b[z]]
       assert z==k;C.append(p)
    return C
def physical(a,P,to):
    w=list(a)
    for i,j in enumerate(to):w[P[j]-1]=a[P[i]-1]
    return w
def run(f,I,a,P,one=None,two=None):
    arg=f'{word(a)}\n{len(P)} {int(one is not None)}\n{word(P)}\n'
    if one is not None:arg+=word(one)+'\n'+word(two)+'\n'
    out=subprocess.run(['bin/affineescrow-replay'],input=f.read_bytes()+arg.encode(),capture_output=True,
         check=True,timeout=5)
    A,N,C,O,K,T,W=map(int,out.stderr.decode().split()[1:]);q=I.judge(out.stdout);assert q['valid']
    return dict(active=A,fitted=N,cycles=C,over=O,both=K,profiles=T,above_parents=W),q,list(map(int,out.stdout.split()))
rows=[]
for t in range(390):
    k=R.randrange(5,11);n=2*k+1;a=list(range(1,n+1));P=list(range(2,n,2))
    for _ in range(100):
       p=list(range(k));q=p[:];R.shuffle(p);R.shuffle(q);cs=scope(p,q)
       if len(cs)>=2:break
    assert len(cs)>=2
    f=d/'last.in'
    V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
    if t%3==0:
       for i in P:
          v,o,s,z=V[i-1];V[i-1]=(v,2*s+31,s,z)
    p1=physical(a,P,p);p2=physical(a,P,q)
    B=(cost(a,V)if t%5!=0 else max(cost(w,V)for w in (a,p1,p2)))+R.randrange(23)
    x={i:j for j,i in enumerate(p1,1)};y={i:j for j,i in enumerate(p2,1)}
    W=[(R.randint(1,min(z,x[z],y[z])),R.randint(max(z,x[z],y[z]),n))if z in P else (z,z)for z in a]
    S=[[R.randrange(101)for _ in a]for _ in a];Ris=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
    I=data(f,n,B,V,S,Ris,[],W)
    parents=[I.judge(word(b).encode())for b in (p1,p2)]
    allQ=[]
    for flags in itertools.product((False,True),repeat=len(cs)):
       choose=p[:]
       for yes,c in zip(flags,cs):
          if yes:
             for i in c:choose[i]=q[i]
       w=physical(a,P,choose);T=I.judge(word(w).encode())
       if T['valid']:allQ.append(T)
    meta,E,path=run(f,I,a,P,p,q)
    assert meta['cycles']==len(cs) and meta['profiles']==1<<len(cs)
    assert bool(meta['active'])==bool(allQ)
    if allQ:
       assert abs(E['score']-max(s['score']for s in allQ))<2e-9,(t,cs,meta,E,allQ)
    rows.append(dict(kind='affine'if t%3==0 else 'general',n=n,P=P,legal=len(allQ),**meta))
# All costs are affine-collinear, two separated groups. High quality route exceeds B,
# low-fee route is lower scoring. Combining relative cycles reaches legal optimum target.
n=80;a=list(range(1,n+1));S1=list(range(4,33,4));S2=list(range(46,75,4));P=S1+S2
def same(a,P,order):
    q=list(a)
    for p,x in zip(P,order):q[p-1]=x
    return q
gainOnly=same(a,S1,S1[1:]+S1[:1]);cheapOnly=same(a,S2,S2[::-1]);target=same(gainOnly,S2,S2[::-1])
def v(x):
    if x in S1:t=4000+3*(7-S1.index(x))
    elif x in S2:t=4000+S2.index(x)
    else:t=10000
    return (1,3*t+7,t,1)
V=list(map(v,a));B=cost(a,V)
assert cost(gainOnly,V)>B and cost(cheapOnly,V)<B and cost(target,V)==B,[(w,cost(w,V))for w in (a,gainOnly,cheapOnly,target)]
baseE=set(zip(a,a[1:]));newG=set(zip(gainOnly,gainOnly[1:]));newC=set(zip(cheapOnly,cheapOnly[1:]));frozen={x for x in a if x not in P}
def s(x,y):
    if x in frozen and y in frozen:return 100 if (x,y)in baseE else 0
    if x in S1 or y in S1:return 100 if (x,y)in newG else (64 if (x,y)in baseE else 0)
    return 100 if (x,y)in baseE else 99 if (x,y)in newC else 0
S=[[s(x,y)for y in a]for x in a];W=[(S1[0],S1[-1])if x in S1 else (S2[0],S2[-1])if x in S2 else(x,x)for x in a]
f=d/'sixteen-escrow.in';I=data(f,n,B,V,S,[[0]*n for _ in a],[],W)
origin=I.judge(word(a).encode());targetscore=I.judge(word(target).encode())
cheap=I.judge(word(cheapOnly).encode())
assert origin['valid']and targetscore['valid']and cheap['valid']and cheap['score']<origin['score']<targetscore['score']
fixed=run(f,I,a,P)
blind=run(f,I,a,[])
assert fixed[2]==target and blind[2]==target,(fixed,blind,targetscore,target)
r=dict(cases=len(rows),scope_profiles=sum(x['profiles']for x in rows),
       legal_profiles=sum(x['legal']for x in rows),with_legal_solution=sum(x['active']for x in rows),
       both_donors_over=sum(x['both']for x in rows),
       rescued_even_though_both_over=sum(x['both']and x['active']for x in rows),
       beats_best_legal_donor=sum(x['above_parents']for x in rows),
       wide=dict(n=n,chosen=len(P),original=origin,cheap=cheap,excess_gain_only=cost(gainOnly,V)-B,
                 target=targetscore,fixed=fixed[0],blind=blind[0]),
       scope='per pair exact feasible subset of all relative cycles, both parents geometrically legal; beyond that only heuristic generated assignments')
(d/'summary.json').write_text(json.dumps(r,indent=2)+'\n')
(d/'records.jsonl').write_text(''.join(json.dumps(a)+'\n'for a in rows))
print(json.dumps(r),flush=True)
