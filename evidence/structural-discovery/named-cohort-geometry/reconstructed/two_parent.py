"""Exact two-parent external-rank union via cycles, optimal whole-type portal cover and moving parser.
No new native edges or proxy fee inserted; parent-only allowed ranks are the explicit domain restriction.
"""
from bisect import bisect_left
from collections import defaultdict
from itertools import product
from math import prod
from moving_cactus import MovingNoncross,weak_budget_frontier
from typed_patterns import least_noncrossing
from type_cactus import cmp_score,prune,no_alternation

def donor_cycles(A,B,words):
    A,B=tuple(A),tuple(B);n=len(A)
    if len(set(A))!=n or set(A)!=set(range(n)) or set(B)!=set(A) or len(B)!=n:raise ValueError("genuine parents over 0..n-1 required")
    W=tuple(tuple(z) for z in words);mark=set(v for g in W for v in g)
    if any(not g for g in W) or len(mark)!=sum(map(len,W)) or not mark<=set(A):raise ValueError("bad disjoint named events")
    for pi in (A,B):
        where={v:i for i,v in enumerate(pi)};xs=[where[g[0]] for g in W]
        if any(i+len(g)>j for i,g,j in zip(xs,W,xs[1:])) or any(tuple(pi[x:x+len(g)])!=g for x,g in zip(xs,W)):raise ValueError("the requested ordered labelled words must occur in both parents")
    E=[v for v in A if v not in mark];F=[v for v in B if v not in mark];image=dict(zip(E,F));types={};nc=0
    for v in E:
        if v in types:continue
        x=v
        while x not in types:types[x]=nc;x=image[x]
        nc+=1
    seq=tuple(types[v] for v in E);wordsBy=defaultdict(list);w1=defaultdict(list);w2=defaultdict(list)
    for u,v in zip(E,F):assert types[u]==types[v];w1[types[u]].append(u);w2[types[v]].append(v)
    for t in range(nc):wordsBy[t]=list(dict.fromkeys((tuple(w1[t]),tuple(w2[t]))))
    return seq,types,dict(wordsBy)
def best_noncross_backbone(seq,weights):
    n=len(seq);slot=defaultdict(list)
    for i,t in enumerate(seq):slot[t].append(i)
    if set(weights)!=set(slot) or any(not isinstance(w,int) or w<1 for w in weights.values()):raise ValueError("whole-type positive integer state cardinalities")
    # dp[i][j] is the largest retained product among complete classes wholly inside [i,j).
    dp=[[1]*(n+1) for _ in range(n+1)];take=[bytearray(n+1) for _ in range(n)]
    for i in reversed(range(n)):
        t=seq[i];I=slot[t];first=I[0]==i;end=I[-1]+1
        inside=weights[t]*prod(dp[a+1][b] for a,b in zip(I,I[1:])) if first else 0
        for j in range(i+1,n+1):
            keep=inside*dp[end][j] if first and end<=j else 0
            if keep>=dp[i+1][j]:dp[i][j]=keep;take[i][j]=1
            else:dp[i][j]=dp[i+1][j]
    U=set();todo=[(0,n)]
    while todo:
        i,j=todo.pop()
        while i<j and not take[i][j]:i+=1
        if i==j:continue
        t=seq[i];U.add(t);I=slot[t];todo.append((I[-1]+1,j));todo.extend((a+1,b) for a,b in zip(I,I[1:]))
    portals=set(slot)-U;assert no_alternation([t for t in seq if t in U])
    assert prod(weights[t] for t in U)==dp[0][n]
    return U,portals,prod(weights[t] for t in portals)
def original(pi,w,e,O,p,q,L0,S,R):
    if len(pi)!=len(w) or set(pi)!=set(range(len(w))):raise ValueError("not genuine")
    pos={v:i for i,v in enumerate(pi)}
    if any(not a<=pos[u]<=b for u,(a,b) in enumerate(w)) or any(pos[u]>=pos[v] for u,v in e):raise ValueError("not native-legal parent")
    cost=0;pref=L0
    for u in pi:cost+=pref*p[u]+O[u]*q[u];pref+=O[u]
    return cost,sum(S(u,v) for u,v in zip(pi,pi[1:])),sum(R(u,v) for u,v in zip(pi,pi[1:]))
def merged_languages(seq,types,langs,limit):
    """A whole crossing component is a single noncrossing macrotype; materialize only small languages."""
    if not limit:return seq,types,langs,0,0
    comp=least_noncrossing(seq);slots=defaultdict(list)
    for i,h in enumerate(comp):slots[h].append(i)
    cls={};out={};merges=0;maxlang=0
    for h,I in slots.items():
        T=list(dict.fromkeys(seq[i] for i in I));w=prod(len(langs[s]) for s in T)
        if len(T)>1 and w<=limit:
            key=('M',h);merges+=1;maxlang=max(maxlang,w)
            for s in T:cls[s]=key
            opts=[]
            for cfg in product(*(langs[s] for s in T)):
                nexts={s:iter(z) for s,z in zip(T,cfg)};opts.append(tuple(next(nexts[seq[i]]) for i in I))
            out[key]=opts
        else:
            for s in T:
                key=('O',s);cls[s]=key;out[key]=langs[s]
    return tuple(cls[s] for s in seq),{v:cls[s] for v,s in types.items()},out,merges,maxlang

def solve_two(A,B,words,w,e,O,p,q,L0,S,R,cap,Qm,max_portal_assignments=256,max_rules=2500000,merge_limit=0,frontier_style="by_fee"):
    pa=original(A,w,e,O,p,q,L0,S,R);pb=original(B,w,e,O,p,q,L0,S,R)
    seq,types,langs=donor_cycles(A,B,words);rawsz={t:len(ss) for t,ss in langs.items()}
    _,rawdrop,rawcount=best_noncross_backbone(seq,rawsz)
    seq,types,langs,merged,largest=merged_languages(seq,types,langs,merge_limit)
    sizes={t:len(ss) for t,ss in langs.items()}
    keep,drop,count=best_noncross_backbone(seq,sizes)
    if count>max_portal_assignments:raise RuntimeError("minimum whole-cycle portal assignment count exceeds allowed reference budget")
    P=sorted(drop);oc=defaultdict(list)
    for i,t in enumerate(seq):oc[t].append(i)
    fronts={};best=None;minCost=None;floor_pi=None;leaves=aff=0;nodes=rules=goodrules=0;branchcost=[]
    for assignments in product(*(langs[t] for t in P)):
        ty={u:('K',t) for u,t in types.items() if t in keep};ww=[('K',t) for t in seq]
        opts={('K',t):langs[t] for t in keep}
        for t,order in zip(P,assignments):
            for i,v in zip(oc[t],order):ty[v]=('P',v);ww[i]=('P',v)
        F=MovingNoncross(w,e,words,ty,ww,O,p,q,L0,S,R,max_rules=max_rules,languages=opts)
        if not F.valid:branchcost.append(None);continue
        leaves+=1;nodes+=len(F.rules);rules+=F.nrules;branchcost.append(F.floor)
        if minCost is None or F.floor<minCost:minCost=F.floor;floor_pi=F.minimum_witness()
        if F.floor>cap:continue
        aff+=1;z=F.solve(cap,Qm,frontier_style=frontier_style);goodrules+=z['paid_rules']
        if best is None or cmp_score(z['triple'],best['triple'],Qm,cap)>0:best={k:z[k] for k in ('triple','word','starts')}
        for c,g,r in z['root_frontier']:
            if (c,g) not in fronts or r<fronts[c,g][0]:fronts[c,g]=(r,None)
    if best is not None:
        assert best['triple']==original(best['word'],w,e,O,p,q,L0,S,R)
        assert all(cmp_score(best['triple'],x,Qm,cap)>=0 for x in (pa,pb) if x[0]<=cap)
    return dict(parent_triples=[pa,pb],minimum_fee=minCost,minimum_word=floor_pi,optimum=best,full_rank_union_choices=prod(rawsz.values()),nontrivial_cycles=sum(s>1 for s in rawsz.values()),
               before_merge_minimum_whole_cycle_portal_assignments=rawcount,before_merge_portals=sorted(rawdrop),merged_crossing_components=merged,largest_materialized_component_language=largest,
               portals=P,portal_assignment_count=count,geometric_portal_assignments=leaves,affordable_portal_assignments=aff,portal_floors=branchcost,hypernodes=nodes,hyperrules=rules,
               budget_active_rules=goodrules,frontier=[(c,g,r) for (c,g),(r,_) in (prune(fronts) if frontier_style=="by_fee" else weak_budget_frontier(fronts,cap)).items()])
