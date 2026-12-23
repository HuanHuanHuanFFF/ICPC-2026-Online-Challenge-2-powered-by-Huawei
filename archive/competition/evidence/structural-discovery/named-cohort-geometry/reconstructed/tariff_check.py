from itertools import combinations, combinations_with_replacement, permutations, product
from random import Random
from json import dumps
from ordered_blocks import OrderedBlocks
from ordered_check import direct_ok
from projected_fee import FeeGate,raw_full
from tariff_cut import TariffCut,run_form

def scalar_value(gamma,X,weights):
    c=len(weights);Y=[0]+list(X)+[c]
    sorted_slots=sorted(x for t,x in enumerate(gamma) for _ in range(Y[t+1]-Y[t]))
    return sum(w*t for w,t in zip(sorted(weights,reverse=True),sorted_slots))

def universal():
    tally={'tariff_words':0,'circular':0,'noncircular':0,'incomparable_lattice_checks':0,'noncircular_with_two_identity_violation':0}
    for n in range(2,7):
        for gam in product(range(3),repeat=n):
            valid=all(run_form([v<=b for v in gam]) is not None for b in sorted(set(gam))[:-1])
            tally['tariff_words']+=1;tally['circular' if valid else 'noncircular']+=1
            D={x:scalar_value(gam,x,[2,1]) for x in combinations_with_replacement(range(3),n-1)};bad=False
            for a,b in combinations(D,2):
                lo=tuple(map(min,a,b))
                if lo in (a,b):continue
                tally['incomparable_lattice_checks']+=1;hi=tuple(map(max,a,b))
                if D[lo]+D[hi]>D[a]+D[b]:bad=True
            assert bad != valid
            tally['noncircular_with_two_identity_violation']+=bad
    return tally

def finite():
    rnd=Random(2026121933);models=165;PN=queries=skips=direct=zero_better=cuts=ray=hetero=refinc=exact_general=0
    for rep in range(models):
        n=4+rep%4;g=1+rep%min(4,n-1);marked=sorted(rnd.sample(range(n),g));B=[[v] for v in marked]
        windows=[(0,n-1) if rep%3<2 else (rnd.randrange(v+1),rnd.randrange(v,n)) for v in range(n)]
        edges=[] if rep%3==0 else [(a,b) for a in range(n) for b in range(a+1,n) if rnd.random()<.15]
        S=OrderedBlocks(windows,edges,B);assert S.valid
        p=[rnd.randrange(1,7) for _ in range(n)];o=[rnd.randrange(8) for _ in range(n)];q=[rnd.randrange(1,5) for _ in range(n)];L0=2
        if rep%3==0:
            for v in S.Ext:o[v]=p[v]
        f=FeeGate(S,o,p,q,L0);old=f.solve()['lower'];C={};pTotal=0
        for perm in permutations(range(n)):
            PN+=1;st=direct_ok(perm,windows,edges,B)
            if st is None:continue
            val=raw_full(perm,o,p,q,L0);C[st]=min(C.get(st,10**30),val)
        true=min(C.values())
        for u,v in [(0,1),(1,1),(2,1),(1,2),(3,2)]:
            weak=TariffCut(f,u,v,False);tight=TariffCut(f,u,v,True)
            if not weak.supported:
                skips+=1;assert not tight.supported;continue
            aw=weak.solve();at=tight.solve();queries+=2
            assert aw['min_scaled']<=at['min_scaled']<=v*true
            assert min(weak.direct(t) for t in C)==aw['min_scaled'] and min(tight.direct(t) for t in C)==at['min_scaled']
            delta=sorted(v*o[j]-u*p[j] for j in S.Ext)
            for t,real in C.items():
                X=S._ranks(t)
                independent= v*f.base+scalar_value(weak.gamma,X,[p[j] for j in S.Ext])+sum(sum(p[j] for j in b)*sum(delta[:x]) for b,x in zip(B,X))
                assert independent==weak.direct(t)<=tight.direct(t)<=v*real;direct+=1
            cuts+=2;zero_better+=at['lower_ceil']>old;refinc+=at['min_scaled']>aw['min_scaled']
            exact_general+=at['min_scaled']==v*true
            if u==v and rep%3==0:
                ray+=1;assert at['certified_exact'] and at['min_scaled']==v*true and at['sorted_identity_witness_cost']==true
            elif u==v:hetero+=1
    return dict(models=models,native_permutations=PN,ratio_settings_noncircular_correctly_skipped=skips,
                geometry_cuts_and_true_minimum_inequalities=queries,per_coordinate_independent_scaled_computations=direct,
                role_tightened_instances_stronger=refinc,ratio_cut_instances_stronger_than_unsigned_zero_identity_gate=zero_better,
                ratio_bound_equal_true_minimum=exact_general,proved_exact_common_ray_free_exteriors=ray)

def sample500():
    n=500;B=[[0,1],[2,3]];ext=[1]*248+[10000]*248;O=[0,0,2,2]+ext;p=[1]*4+ext;q=[1]*n
    win=[(0,n-1)]*n;win[:4]=[(170,180),(171,181),(292,302),(293,303)]
    S=OrderedBlocks(win,[],B);fg=FeeGate(S,O,p,q,1);cut=TariffCut(fg,1,1,True).solve()
    assert cut['certified_exact'] and cut['lower_ceil']==3063427352126==cut['sorted_identity_witness_cost']
    # Native concrete non-Monge case, not merely a vector field.
    N=5;SS=OrderedBlocks([(0,4)]*5,[],[[0],[1],[2]]);o=[2,0,2,2,1];pp=[1,1,1,2,1]
    T=TariffCut(FeeGate(SS,o,pp,[1]*N,1),1);assert T.gamma==[3,4,3,4] and not T.supported
    native={}
    for w in permutations(range(N)):
        t=direct_ok(w,[(0,4)]*5,[],[[0],[1],[2]])
        if t is not None:
            X=tuple(x-i for i,x in enumerate(t));v=raw_full(w,o,pp,[1]*N,1);native[X]=min(native.get(X,10**20),v)
    a=(0,1,2);b=(1,1,1);lo=tuple(map(min,a,b));hi=tuple(map(max,a,b))
    assert native[lo]+native[hi]-native[a]-native[b]==1
    return cut,dict(n=5,native_O=o,native_p=pp,X=[a,b,lo,hi],true_original_min_costs=[native[x] for x in (a,b,lo,hi)],actual_supermodular_violation=1)

if __name__=='__main__':
    c,x=sample500();print(dumps(dict(scope='new bounded exact self-generated evidence only',universal_small=universal(),finite_original=finite(),n500_without_identity_multiplier=c,n5_counterexample=x),indent=2))
