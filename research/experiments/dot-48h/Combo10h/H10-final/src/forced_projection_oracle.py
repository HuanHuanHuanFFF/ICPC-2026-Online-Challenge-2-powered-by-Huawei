"""Independently enumerate forced assignments and an optimum absent from the whole supported price hull."""
from pathlib import Path
import itertools,random,json,math,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
d=Path('evidence/forced-projection-proof');d.mkdir(exist_ok=True,parents=True)
R=random.Random(139654746824)
word=lambda p:' '.join(map(str,p))
def graph(f,n,B,V,S,Ri,A,W):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Ri,(len(A),),*A,*W]))+'\n')
    return Instance(f)
def real(a,slots,l,perm):
    q=list(a)
    for i,j in enumerate(perm):
       x=slots[i]-1;y=slots[j]-1;q[y:y+l]=a[x:x+l]
    return q
def fee(a,V):
    L=1;c=0
    for x in a:
       _,o,p,q=V[x-1];c+=L*p+o*q;L+=o
    return c
def ask(f,I,a,slots,l,mode,i,j):
    req=f'{word(a)}\n{len(slots)} {l} {mode} {i} {j}\n{word(slots)}\n'.encode()
    z=subprocess.run(['bin/forcedprojection-replay'],input=f.read_bytes()+req,capture_output=True,check=True,timeout=4)
    stat=z.stderr.decode().split()[1:];ok=int(stat[0]);w=list(map(int,z.stdout.split()))
    J=I.judge(z.stdout)
    assert J['valid']
    return w,J,ok,int(stat[1]),[int(x)for x in stat[3:]]
proof=dict(domains=0,forced_found=0,forced_impossible=0,profiles=0,valid=0,max_cycle=0)
for t in range(240):
    k=R.randrange(3,8);l=R.randrange(1,4);n=k*(l+2)+1;a=list(range(1,n+1));P=[2+i*(l+2)for i in range(k)]
    M={x for p in P for x in range(p,p+l)}
    V=[]
    for x in a:
       p=R.randrange(1,9000);V.append((R.randrange(101),4*p+13 if x in M else R.randrange(50001),p,R.randrange(1,10001)))
    W=[(x,x)for x in a];A=[]
    for s in P:
       for off in range(l):
          x=s+off;W[x-1]=(R.randrange(P[0]+off,x+1),R.randrange(x,P[-1]+off+1))
          if off and R.random()<.8:A.append((x-1,x))
    B=10**13;G=[[R.randrange(101)for _ in a]for _ in a];rr=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
    f=d/'last.in';I=graph(f,n,B,V,G,rr,A,W);orig=I.judge(word(a).encode())
    i=R.randrange(k);j=R.randrange(k);mode=R.randrange(5)
    P0=[]
    for q in itertools.permutations(range(k)):
       if q[i]!=j:continue
       proof['profiles']+=1
       z=I.judge(word(real(a,P,l,q)).encode())
       if z['valid']:P0.append(z);proof['valid']+=1
    sol,J,ok,cycle,extra=ask(f,I,a,P,l,mode,i,j)
    assert bool(P0)==bool(ok),(t,i,j,P0,ok,J)
    if ok:
       assert sol[P[j]-1:P[j]+l-1]==a[P[i]-1:P[i]+l-1]
       q=orig['quality_milli'];fval=lambda x:-x['cost']if mode==0 else (x['quality_milli']-q*(.000002*x['risk_milli']+[0,.31,1.,3.1,11.][mode]*x['cost']/B))
       assert abs(fval(J)-max(map(fval,P0)))<2e-6,(J,t,i,j,mode)
    proof['forced_found']+=ok;proof['forced_impossible']+=not ok;proof['domains']+=1;proof['max_cycle']=max(proof['max_cycle'],cycle)
# Discover a deterministic supported-price counterexample in a fully allowed macro assignment.
k=6;l=2;n=k*(l+3)+1;a=list(range(1,n+1));P=[3+5*i for i in range(k)]
perms=list(itertools.permutations(range(k)))
V=[(1,30007,10000,1)for _ in a]
for i,s in enumerate(P):
   z=118-i*3
   for x in range(s,s+l):V[x-1]=(1,3*z+7,z,1)
costs=[fee(real(a,P,l,q),V)for q in perms]
groups=list(sorted(set(costs)));identity=tuple(range(k));base_cost=costs[perms.index(identity)]
assert base_cost==min(costs)
for iteration in range(2000):
    G=[[R.randrange(0,101)for _ in range(k)]for _ in range(k)]
    qualities=[sum(G[i][j]for i,j in enumerate(q))for q in perms]
    PARETO=[];record=-1
    for c in groups:
       q=max(v for v,fee0 in zip(qualities,costs)if fee0==c)
       if q>record:record=q;PARETO.append((c,q))
    hull=[]
    for c,g in PARETO:
       while len(hull)>=2 and (hull[-1][1]-hull[-2][1])*(c-hull[-1][0])<(g-hull[-1][1])*(hull[-1][0]-hull[-2][0]):
          hull.pop()
       hull.append((c,g))
    supportset=set(hull);kept=[p for p,c,q in zip(perms,costs,qualities)if (c,q)in supportset]
    got=None
    for B,high in PARETO[1:-1]:
       if (B,high)in supportset:continue
       A=[p for p,c,q in zip(perms,costs,qualities)if c==B and q==high]
       if len(A)!=1:continue
       target=A[0]
       for i,j in enumerate(target):
          if all(a[i]!=j for a in kept):
             U=[(q,-c,p)for p,c,q in zip(perms,costs,qualities)if p[i]==j]
             r=max(U)
             if r[2]==target and sum(x[:2]==r[:2]for x in U)==1:got=(B,target,i,j,high,hull);break
       if got:break
    if got:break
assert got
B,target,forcedI,forcedJ,high,hull=got
chosen={x for s in P for x in range(s,s+l)}
G0=[[0]*n for _ in a]
for x,y in zip(a,a[1:]):
   if x not in chosen and y not in chosen:G0[x-1][y-1]=60
for s in P:G0[s-1][s]=100
for i,s in enumerate(P):
   for j,v in enumerate(P):
      G0[v-2][s-1]=G[i][j]
      G0[s+l-2][v+l-1]=70
W=[(x,x)for x in a]
for s in P:
   for off in range(l):W[s+off-1]=(P[0]+off,P[-1]+off)
f=d/'unsupported-forced.in';I=graph(f,n,B,V,G0,[[0]*n for _ in a],[(s,s+1)for s in P],W)
A0=I.judge(word(a).encode());T=I.judge(word(real(a,P,l,target)).encode())
assert T['valid']and T['cost']==B and T['score']>A0['score']
physical=[I.judge(word(real(a,P,l,q)).encode())for q in perms]
assert abs(T['score']-max(q['score']for q in physical if q['valid']))<1e-12
forced=ask(f,I,a,P,l,2,forcedI,forcedJ)
checked=ask(f,I,a,P,l,9,0,0)
blind=ask(f,I,a,[],l,9,0,0)
assert T==forced[1]==checked[1]==blind[1],(T,forced,checked,blind)
proof['unsupported']=dict(n=n,blocks=k,l=l,search_index=iteration,chosen_forced=[forcedI,forcedJ],hull=hull,
   absent_edge_from_every_supported_assignment=True,original=A0,target=T,forced_cycle=forced[3],
   fixed_budget_penalty_stats=checked[4],blind_budget_penalty_stats=blind[4])
proof['scope']='optimal projected completion for one prescribed assignment edge; exact true budget scored over candidates only, except the separately brute-verified witness'
(d/'summary.json').write_text(json.dumps(proof,indent=2)+'\n')
print(json.dumps(proof),flush=True)
