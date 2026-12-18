"""Exhaustive independent set-level check; computes no hidden or official data."""
from pathlib import Path
import itertools,json,random
R=random.Random(1727731039)
sizes=range(4,11)
def bits(s):return sum(1<<x for x in s)
def items(x):return (i for i in range(x.bit_length()) if (x>>i)&1)
def close(rows,x):return (1<<x)|rows[x]
def build(n,k,A,anc,desc,fw,uw,literals):
    F,U=fw,uw
    for x,inside in literals:
        if inside:F|=close(anc,x)
        else:U|=close(desc,x)
    mask=(1<<n)-1
    if F&U or F.bit_count()>k or (mask^U).bit_count()<k:return None
    Q=(A|F)&~U
    while Q.bit_count()>k:
        i=next(x for x in items(Q&~F) if not (desc[x]&Q))
        Q^=1<<i
    while Q.bit_count()<k:
        i=next(x for x in items(mask&~(Q|U)) if not (anc[x]&~Q))
        Q|=1<<i
    assert (Q^A).bit_count()==2*max((F&~A).bit_count(),(U&A).bit_count())
    return Q
checked=0
witness={}
counts=dict(feasible=0,infeasible=0,full_union=0,empty_intersection=0,
            signature_positive_controls=0,needs_two_or_three=0,total_valid_ideals=0)
for trial in range(900):
    n=R.choice(sizes);k=R.randint(1,n-1);a=list(range(n));R.shuffle(a)
    A=bits(a[:k]);poss=(1<<n)-1
    anc=[0]*n
    for j in range(n):
        for i in range(j):
            if R.random()<.19: anc[a[j]]|=close(anc,a[i])
    des=[bits(j for j in range(n) if (anc[j]>>i)&1) for i in range(n)]
    LI=bits(i for i in a[:k] if R.random()<.21)
    LE=bits(i for i in a[k:] if R.random()<.21)
    for i in list(items(LI)):LI|=anc[i]
    for i in list(items(LE)):LE|=des[i]
    allS=[S for S in range(1<<n) if S.bit_count()==k and (S&LI)==LI and not(S&LE)
          and all(not(anc[x]&~S) for x in items(S))]
    assert A in allS
    counts['total_valid_ideals']+=len(allS)
    for q in range(24):
        lit=[(i,R.randrange(2))for i in R.sample(range(n),R.randrange(min(n,4)+1))]
        match=[S for S in allS if all(((S>>x)&1)==v for x,v in lit)]
        built=build(n,k,A,anc,des,LI,LE,lit);checked+=1
        if not match:
            assert built is None,(n,k,A,anc,LI,LE,lit,built)
            counts['infeasible']+=1
        else:
            assert built in match and (built^A).bit_count()==min((S^A).bit_count()for S in match)
            counts['feasible']+=1
    if len(allS)>3:
        archive=[A,*R.sample([s for s in allS if s!=A],2)]
        U=archive[0]|archive[1]|archive[2]
        I=archive[0]&archive[1]&archive[2]
        counts['full_union']+=(U==poss);counts['empty_intersection']+=(not I)
        T=R.choice([S for S in allS if S not in archive])
        M=[sum(int(((S^T)>>i)&1)<<j for j,S in enumerate(archive))for i in range(n)]
        lo=next(t for t in range(1,4)
            if any(M[i]|(M[j] if j is not None else 0)|(M[k0] if k0 is not None else 0)==7
              for g in itertools.combinations(range(n),t)
              for i,j,k0 in (g+(None,)*(3-t),)))
        m=next(g for g in itertools.combinations(range(n),lo)
               if sum(1<<b for b in range(3) if any((M[x]>>b)&1 for x in g))==7)
        built=build(n,k,A,anc,des,LI,LE,[(x,(T>>x)&1)for x in m])
        assert built in allS and built not in archive
        counts['signature_positive_controls']+=1
        counts['needs_two_or_three']+=lo>1
# Small explicit example including nontrivial cover requiring positive and negative signs.
A=0b0011;archive=[0b0011,0b0110,0b1100];T=0b1001
assert archive[0]|archive[1]|archive[2]==15 and not (archive[0]&archive[1]&archive[2])
assert build(4,2,A,[0]*4,[0]*4,0,0,[(0,1),(3,1)])==T
assert build(4,2,A,[0]*4,[0]*4,0,0,[(3,1),(2,0)])==0b1010
witness=dict(archive=[[1,2],[2,3],[3,4]],output=[1,4],both_positive=['+1','+4'],mixed=['+4','-3'],mixed_output=[2,4])
out=Path('evidence/signature-ideal-proof');out.mkdir(parents=True,exist_ok=True)
summary=dict(n_min=min(sizes),n_max=max(sizes),instances=900,literal_specs=checked,**counts,witness=witness,
             scope='cardinality ideals with necessary prefix-window propagation, independently brute verified; not schedule feasibility')
(out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps(summary),flush=True)
