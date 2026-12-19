from itertools import combinations,combinations_with_replacement,permutations,product
from random import Random
from json import dumps
from local_groups import LocalGroups,inner_fee
from projected_fee import raw_full,possible_ranks
from pin_oracle import Pins

def own_positions(a,win,edge,G,langs):
    pos={v:i for i,v in enumerate(a)}
    if any(not l<=pos[v]<=r for v,(l,r) in enumerate(win)) or any(pos[u]>=pos[v] for u,v in edge):return None
    starts=[]
    for family,words in zip(G,langs):
        s=min(pos[v] for v in family);w=a[s:s+len(family)]
        if set(w)!=set(family) or words is not None and w not in words:return None
        if starts and starts[-1]+len(G[len(starts)-1])>s:return None
        starts.append(s)
    return tuple(starts)

def mini():
    R=Random(190923);models=216;perm=combinations_checked=wits=fee=avail=localonly=alternating=positive=0
    for rep in range(models):
        n=4+rep%4;G=[];i=0
        while i<n-1:
            if R.random()<.62:
                k=R.randrange(1,min(3,n-i)+1);G.append(tuple(range(i,i+k)));i+=k
            else:i+=1
        if not G:G=[(0,1)]
        if rep%9==0 and len(G)>1:G=G[::-1]
        ids=list(range(n));R.shuffle(ids);G=[tuple(ids[v] for v in group) for group in G]
        # Native preferred order is the shuffled ID list; branch languages may deliberately conflict.
        rank={v:i for i,v in enumerate(ids)};win=[(0,n-1) if rep%4==0 else (R.randrange(rank[v]+1),R.randrange(rank[v],n)) for v in range(n)]
        edge=[(u,v) for u in range(n) for v in range(n) if rank[u]<rank[v] and R.random()<(0,.08,.22)[rep%3]]
        langs=[]
        for group in G:
            pp=list(permutations(group));R.shuffle(pp);langs.append(None if R.random()<.5 else tuple(pp[:R.randrange(1,len(pp)+1)]))
        H=LocalGroups(win,edge,G,langs);ext=set(range(n))-set(sum((list(b) for b in G),[]))
        O=[3 if v in ext else R.randrange(8) for v in range(n)];p=[5 if v in ext else R.randrange(1,9) for v in range(n)];q=[R.randrange(1,5) for _ in range(n)];L0=3
        truth={}
        for a in permutations(range(n)):
            perm+=1;t=own_positions(a,win,edge,G,langs)
            if t is None:continue
            z=raw_full(a,O,p,q,L0);truth[t]=min(truth.get(t,10**40),z)
        assert bool(truth)==H.valid
        if not H.valid:continue
        positive+=1;S=H.S
        for X in combinations_with_replacement(range(S.c+1),len(G)):
            t=tuple(x+S.T[b] for b,x in enumerate(X));combinations_checked+=1
            assert H.accepts(t)==(t in truth)
            if t in truth:
                a=H.witness(t);assert own_positions(a,win,edge,G,langs)==t
                b=H.witness(t,O,p);assert raw_full(b,O,p,q,L0)==truth[t];wits+=1
        a=H.homogeneous_fee(O,p,q,L0);fee+=1;assert a['cost']==min(truth.values())
        for b,spec in enumerate(langs):
            if spec is not None:continue
            original_members=G[b]
            native={t for ww in permutations(original_members) for t in range(n-len(ww)+1) if all(H.L[v]<=t+j<=H.R[v] for j,v in enumerate(ww))
                    and all(ww.index(u)<ww.index(v) for u,v in edge if u in original_members and v in original_members)}
            want={s for s in range(n-len(original_members)+1) if H.local_word(b,s) is not None};assert native==want;localonly+=1
            if len({H.local_word(b,s,O,p) for s in want})>1:alternating+=1
    return dict(models=models,raw_complete_permutations=perm,feasible_models=positive,all_external_rank_vectors_checked=combinations_checked,
                genuine_legal_clock_witnesses_and_per_clock_fee_minima=wits,full_event_global_homogeneous_fee_minima=fee,
                unrestricted_inner_calendar_vs_every_topological_order=localonly,groups_whose_internal_optimum_varies_by_start=alternating)

def large():
    n=500;g=8;groups=[tuple(range(4*b,4*b+4)) for b in range(g)];center=[40,44,100,104,170,174,250,254];win=[(0,n-1)]*n
    for b,z in enumerate(center):win[groups[b][0]]=(z,z)
    edge=[]
    for b in range(0,g,2):
        v=32+b//2;edge.extend([(groups[b][2],v),(v,groups[b+1][1])])
    H=LocalGroups(win,edge,groups);S=H.S;assert H.valid
    O=[3]*n;p=[7]*n;q=[1]*n;L0=1
    for b,group in enumerate(groups):
        for j,v in enumerate(group):O[v]=[2,15,1,6][(j+b)%4];p[v]=[3,1,11,7][(j+2*b)%4]
    out=H.homogeneous_fee(O,p,q,L0);marg=possible_ranks(S);pins=Pins(S)
    feasible=0;best=None;options=1;costtable=[]
    for b,group in enumerate(groups):
        opt={};allp=list(permutations(group))
        for s in range(center[b]-3,center[b]+1):
            w=[a for a in allp if a[center[b]-s]==group[0]]
            assert len(w)==6
            z=min(inner_fee(a,O,p) for a in w);x=s-S.T[b]
            opt[s]=z+x*3*sum(p[v] for v in group)+sum(O[v] for v in group)*(S.c-x)*7
        costtable.append(opt)
    base=L0*sum(p)+sum(O)+S.c*(S.c-1)//2*3*7;prior=0
    for group in groups:base+=prior*sum(p[v] for v in group);prior+=sum(O[v] for v in group)
    for r in product(range(4),repeat=g):
        t=tuple(z-3+v for z,v in zip(center,r));truth=all(r[b]<r[b+1] for b in range(0,g,2))
        actual=pins.accepts([(j+1,s-S.T[j]) for j,s in enumerate(t)])
        assert actual==truth
        if truth:
            feasible+=1;cost=base+sum(costtable[b][s] for b,s in enumerate(t));best=cost if best is None else min(cost,best)
    assert best==out['cost'] and feasible==6**4
    return dict(n=n,groups=[4]*g,free_exteriors=S.c,original_cross_DAG_edges=len(edge),nominal_internal_words_product=24**8,
                independent_internal_choices_per_joint_clock=6**8,candidate_local_start_vectors=4**8,native_joint_clocks=feasible,
                min_cost_by_one_closure=out['cost'],independent_direct_all_clock_min=best,attaining_physical_starts=out['starts'],
                raw_permutation_revalidated=own_positions(out['word'],win,edge,groups,[None]*g)==out['starts'],
                scope='synthetic structured proof, no ordinary or online gain claim')

def examples():
    W=[(2,2)]+[(0,4)]*4;G=[(0,1,2)]
    free=LocalGroups(W,[],G);two=LocalGroups(W,[],G, [[(0,1,2),(2,1,0)]])
    assert [free.accepts((s,)) for s in range(3)]==[True,True,True]
    assert [two.accepts((s,)) for s in range(3)]==[True,False,True]
    impossible=LocalGroups([(0,2)]*3,[(0,2),(2,1)],[(0,1)])
    assert not impossible.valid
    return {'unrestricted_local_starts':[0,1,2],'two_orientations_only_starts':[0,2],'outside_path_leaves_and_reenters_group_detected':True}

if __name__=='__main__':print(dumps(dict(scope='new original-geometry validation only',micro=mini(),examples=examples(),n500=large()),indent=2))
