"""Check precedence+position-window EDF and exact budget inversion implications independently."""
from pathlib import Path
import itertools,random,json,subprocess,sys
from fractions import Fraction
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/smith-fence-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(729417156822)
word=lambda x:' '.join(map(str,x))
def edf(n,A,W,order):
    L=[0]+[z[0]for z in W];H=[n+1]+[z[1]for z in W]
    succ={x:[]for x in order}
    for x,y in A:succ[x].append(y)
    for x in order:
       for y in succ[x]:L[y]=max(L[y],L[x]+1)
    for x in order[::-1]:
       for y in succ[x]:H[x]=min(H[x],H[y]-1)
    if any(L[x]>H[x]for x in order):return None
    left=set(order);out=[]
    for k in range(1,n+1):
       r=[x for x in left if L[x]<=k]
       if not r:return None
       x=min(r,key=lambda u:(H[u],-u))
       if k>H[x]:return None
       out.append(x);left.remove(x)
    return out
def fit(q,arcs,win):
    idx={x:i for i,x in enumerate(q,1)}
    return all(idx[x]<idx[y]for x,y in arcs)and all(l<=idx[x]<=h for x,(l,h)in enumerate(win,1))
def lower(seq,V,L0=1):
    c=0;l=L0
    for x in seq:
       _,o,p,q=V[x-1];c+=l*p+o*q;l+=o
    return c
def det(v,u,w):return v[u-1][1]*v[w-1][2]-v[w-1][1]*v[u-1][2]
domains=0;legal=0;without=0;scopes=0;positions=0;edges=0;spent=0
for z in range(530):
    n=R.randrange(3,8);a=list(range(1,n+1));R.shuffle(a)
    A=[(x,y)for x,y in itertools.combinations(a,2)if R.random()<.28]
    at={x:i+1 for i,x in enumerate(a)}
    if z%2:
       W=[(R.randint(1,at[x]),R.randint(at[x],n))for x in range(1,n+1)]
    else:
       W=[tuple(sorted(R.sample(range(1,n+1),2)))if R.random()<.85 else (1,n)for x in range(1,n+1)]
    v=[(1,R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
    S=sorted(a,key=lambda x:(Fraction(v[x-1][1],v[x-1][2]),x));cmin=lower(S,v)
    feasible=[q for q in itertools.permutations(a)if fit(q,A,W)]
    witness=edf(n,A,W,a)
    assert bool(witness)==bool(feasible)and(not witness or fit(witness,A,W))
    domains+=1;legal+=bool(feasible);without+=not feasible
    if not feasible:continue
    vals=sorted(lower(q,v)for q in feasible)
    B=R.choice(vals[:max(1,len(vals)//2)])+R.randrange(3)
    ancestry={x:set()for x in a}
    for x in a:
       for u,y in A:
          if u==x:ancestry[y].update(ancestry[x]|{x})
    U=[(x,y)for x,y in itertools.combinations(S,2)if y in ancestry[x]or W[y-1][1]<W[x-1][0]]
    forced=sum(det(v,y,x)for x,y in U);slack=B-cmin-forced
    assert slack>=0
    F=[(x,y)for x,y in itertools.combinations(S,2)if (x,y)not in U and det(v,y,x)>slack]
    edges+=len(F);spent+=bool(U);scopes+=1
    for q in feasible:
       idx={x:i for i,x in enumerate(q)}
       decomposition=sum(det(v,y,x)for x,y in itertools.combinations(S,2)if idx[y]<idx[x])
       assert lower(q,v)==cmin+decomposition and lower(q,v)>=cmin+forced
       if lower(q,v)<=B:
          assert all(idx[x]<idx[y]for x,y in F)
          positions+=1
def run_file(f,order=None):
   I=Instance(f)
   x=subprocess.run(['bin/smithfence-v2-replay'],input=f.read_bytes(),capture_output=True,check=True,timeout=5)
   yes,force,cy,minc,charged,slack=map(int,x.stderr.decode().split()[1:])
   assert yes and not cy,(f,yes,force,cy,minc,charged,slack)
   J=I.judge(x.stdout);assert J['valid']and J['cost']==J['budget'],(f,J)
   if order:assert list(map(int,x.stdout.split()))==order
   return dict(name=f.name,forced=force,minimum=minc,mandatory_cost=charged,unspent=slack,**J)
f=Path('inputs/in-spec-exact');pressure=[run_file(g)for g in sorted(f.glob('*.in'))]
n=71;a=list(range(1,n+1));X,Y=1,2
v=[(1,4,2,1)]*n;v[Y-1]=(1,1,2,1)
want=[X,Y,*a[:1:-1]];assert len(want)==n and len(set(want))==n
B=lower(want,v)
E=set(zip(want,want[1:]));S=[[100 if(x,y)in E else 1 for y in a]for x in a]
W=[(1,n)]*n;A=[(X,Y)]
f=D/'paid-mandatory.in';f.write_text('\n'.join(map(word,[(n,1,B),*v,*S,*[[0]*n]*n,(len(A),),*A,*W]))+'\n')
mandatory=run_file(f,want);assert mandatory['mandatory_cost']>0 and mandatory['unspent']==0 and mandatory['forced']==n-2
out=dict(edf_domains=domains,feasible_domains=legal,infeasible_domains=without,budget_domains=scopes,already_forced_in_some_pairs=spent,
         implied_pair_edges=edges,legal_words_under_B=positions,in_spec_pressure=pressure,wire=mandatory,
         scope='additional forcing uses unavoidable pair inversions only; exact minimum certificate only when remaining inversion budget is zero')
(D/'summary.json').write_text(json.dumps(out,indent=2)+'\n');print(json.dumps(out),flush=True)
