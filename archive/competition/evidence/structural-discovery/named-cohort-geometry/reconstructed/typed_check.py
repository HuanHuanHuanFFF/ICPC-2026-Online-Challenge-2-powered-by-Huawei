"""Independent complete-native enumeration, minimal cross-type obstruction, a n=500 physical crossover."""
from itertools import permutations,combinations,combinations_with_replacement
from collections import Counter,defaultdict
from random import Random
import json
from typed_skeleton import TypedGeometry,separators

def fee(pi,O,p,q,L0):
    current=L0;total=0
    for v in pi:total+=current*p[v]+O[v]*q[v];current+=O[v]
    return total

def micro():
 rng=Random(19122026);stat=Counter()
 for k in range(180):
    n=(5,6,7,6,7,8)[k%6] if k<48 else (4,5,6,7,7)[k%5]
    hid=list(range(n));rng.shuffle(hid)
    g=rng.choice((1,2,2,min(3,n-2)));chosen=sorted(rng.sample(range(n),g))
    words=[]
    for ix in chosen:
        if words and rng.randrange(5)==0 and hid[ix-1]==words[-1][-1]:words[-1].append(hid[ix])
        else:words.append([hid[ix]])
    mark={u for b in words for u in b};E=[u for u in hid if u not in mark];c=len(E)
    ids={u:rng.randrange(rng.randrange(1,min(4,c)+1)) for u in E}
    seq=[ids[u] for u in E]
    if k%5==3:rng.shuffle(seq)
    dates=[(0,n-1)]*n
    for t,u in enumerate(hid):
        if rng.random()<(0.4 if k%3 else 0.85):dates[u]=(rng.randrange(t+1),rng.randrange(t,n))
    ed=[(u,v) for i,u in enumerate(hid) for v in hid[i+1:] if rng.random()<(0.2 if k%2 else .35)]
    bound={}
    if k%4==0:
        for r,u in enumerate(E):
            if rng.random()<.35:bound[u]=(rng.randrange(r+1),rng.randrange(r,c))
    T=TypedGeometry(dates,ed,words,ids,seq,bound);stat['models']+=1;stat['rank_split_nodes']+=T.branch_nodes
    stat['positive_leaf_components']+=len(T.leaves);stat['models_needing_residual_cross_DAG_split']+=bool(T.initial_residual)
    tp={t:(rng.randrange(6),rng.randrange(1,8)) for t in seq};O=[rng.randrange(6) for _ in hid];p=[rng.randrange(1,8) for _ in hid];q=[rng.randrange(1,5) for _ in hid];L0=3
    for u in E:O[u],p[u]=tp[ids[u]]
    orig={}
    for pi in permutations(range(n)):
        stat['raw_complete_permutations']+=1
        pos=[0]*n
        for i,u in enumerate(pi):pos[u]=i
        if any(not l<=pos[u]<=r for u,(l,r) in enumerate(dates)) or any(pos[u]>=pos[v] for u,v in ed):continue
        starts=tuple(pos[b[0]] for b in words)
        if any(s+len(b)>t for s,t,b in zip(starts,starts[1:],words)) or any(tuple(pi[s:s+len(b)])!=tuple(b) for s,b in zip(starts,words)):continue
        out=[u for u in pi if u not in mark]
        if [ids[u] for u in out]!=seq or any(not l<=out.index(v)<=r for v,(l,r) in bound.items()):continue
        f=fee(pi,O,p,q,L0)
        if starts in orig:assert f==orig[starts];stat['distinct_assignments_same_clock_same_fee']+=1
        orig[starts]=f
    W=T.base;pre=[sum(len(b) for b in words[:j]) for j in range(len(words))]
    good={}
    for x in combinations_with_replacement(range(c+1),len(words)):
        s=tuple(a+b for a,b in zip(x,pre));yes=T.accepts(s)
        assert yes==(s in orig),(k,dates,ed,words,ids,seq,x,orig)
        if yes:
            pi=T.witness(s);assert fee(pi,O,p,q,L0)==orig[s];stat['labelled_witness_clocks_and_invoices']+=1
            good[s]=pi
    for leaf in T.leaves:
        clocks=[s for s in good if leaf[0].accepts(s)]
        for a,b in combinations(clocks,2):
            lo=tuple(map(min,zip(a,b)));hi=tuple(map(max,zip(a,b)))
            assert lo in orig and hi in orig and orig[a]+orig[b]==orig[lo]+orig[hi]
            stat['within_branch_budget_balances']+=1
    v=T.exact_invoice(O,p,q,L0)
    if orig:assert v['cost']==min(orig.values());stat['global_original_typed_fee_minima']+=1
    else:assert v is None
 return dict(stat)

def n6():
    dates=[(0,5),(1,5),(0,5),(0,5),(0,5),(3,5)]
    mark=[(0,),(4,)];ed=[(1,2)];types={1:0,3:0,2:1,5:1};seq=[0,1,0,1]
    T=TypedGeometry(dates,ed,mark,types,seq);ok=lambda s:T.witness(s)
    rows={str(s):ok(s) for s in ((0,4),(1,2),(0,2),(1,4))}
    assert all(rows[str(s)] for s in ((0,4),(1,2),(0,2))) and rows[str((1,4))] is None
    assert len(T.leaves)==2 and len(T.initial_residual)==1
    return {'n':6,'native_arcs':ed,'nondefault_windows':{'1':[1,5],'5':[3,5]},'marks':mark,'exterior_type_word':seq,'parents_and_children':rows,'leaf_components':len(T.leaves),'rank_separators':separators([0,2],[1,3])}
def assemble(x,E):
    ws=[];i=0
    for j in range(len(E)+1):
        while i<len(x) and x[i]==j:ws.append(i);i+=1
        if j<len(E):ws.append(E[j])
    return tuple(ws)
def n500():
 n=500;c=498;seq=[0,1]*248+[0,0];E=list(range(2,n));typ=dict(zip(E,seq));E2=E[:]
 for t in set(seq):
    I=[i for i,s in enumerate(seq) if s==t]
    if t==0:E2[I[0]],E2[I[-1]]=E2[I[-1]],E2[I[0]];I=I[1:-1]
    for l,r in zip(I[::2],I[1::2]):E2[l],E2[r]=E2[r],E2[l]
 xa=(100,330);xb=(160,270);A=assemble(xa,E);B=assemble(xb,E2)
 pa={u:i for i,u in enumerate(A)};pb={u:i for i,u in enumerate(B)};dates=[(min(pa[u],pb[u]),max(pa[u],pb[u])) for u in range(n)]
 # The optional native-rank hull is constructed directly from the two specified legal parents,
 # not inferred from any hidden or competition data.
 ia={u:i for i,u in enumerate(E)};ib={u:i for i,u in enumerate(E2)};bounds={u:(min(ia[u],ib[u]),max(ia[u],ib[u])) for u in E}
 ed=[]
 for i,u in enumerate(E):
    for d in (2,4,7,9):
        if i+d>=c:continue
        v=E[i+d]
        if pa[u]<pa[v] and pb[u]<pb[v] and (typ[u]==typ[v] or bounds[u][1]<bounds[v][0]):ed.append((u,v))
 T=TypedGeometry(dates,ed,[(0,),(1,)],typ,seq,bounds,max_nodes=10);assert len(T.leaves)==1
 A0=(xa[0],xa[1]+1);B0=(xb[0],xb[1]+1);lo=tuple(map(min,zip(A0,B0)));hi=tuple(map(max,zip(A0,B0)))
 assert A[0]==B[-1] and lo not in (A0,B0) and hi not in (A0,B0)
 assert all(T.accepts(x) for x in (A0,B0,lo,hi))
 O=[0,0]+[1 if t==0 else 3 for t in seq];p=[7,7]+[2 if t==0 else 5 for t in seq];q=[1]*n
 f=[fee(z,O,p,q,1) for z in (A,B,T.witness(lo),T.witness(hi))]
 assert f[0]==f[1] and f[2]+f[3]==f[0]+f[1] and f[2]<f[0]<f[3]
 best=T.exact_invoice(O,p,q,1);assert best['cost']<=f[2]
 return dict(n=n,exterior_count=c,exterior_types=2,native_edges=len(ed),native_cross_type_edges=sum(typ[u]!=typ[v] for u,v in ed),parents_rank_differ_count=sum(x!=y for x,y in zip(E,E2)),nontrivial_common_labelled_prefix_sets=0,geometric_leaf_components=len(T.leaves),parent_starts=[A0,B0],genuinely_new_child_starts=[lo,hi],original_fees=f,hard_B=f[0],minimum_entire_typed_region=best['cost'],geometric_scope="native windows and edges plus common exterior type sequence and each label's two-parent rank hull; no ordinary/online score claim")
if __name__=='__main__':
 print(json.dumps({'micro':micro(),'minimal_obstruction':n6(),'n500':n500()},indent=2))
