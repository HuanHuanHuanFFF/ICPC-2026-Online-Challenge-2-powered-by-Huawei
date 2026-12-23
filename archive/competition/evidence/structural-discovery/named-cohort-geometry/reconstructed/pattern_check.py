"""Independent finite tests for the universal type-word dichotomy and rank splitting."""
from collections import Counter
from itertools import combinations,permutations,product,combinations_with_replacement
from random import Random
import json
from typed_skeleton import TypedGeometry,separators
from typed_patterns import normalize,transitions,crossing,least_noncrossing,common_type_partition,obstruction,positions

def parts(n):
    if n==0:yield ();return
    def rec(a,k):
        if len(a)==n:yield tuple(a);return
        for x in range(k+1):yield from rec(a+[x],max(x+1,k))
    yield from rec([0],1)
def nc_independent(w):
    return not any(w[a]==w[c] and w[b]==w[d] and w[a]!=w[b] for a,b,c,d in combinations(range(len(w)),4))
def lessfine(a,b):
    d={}
    for x,y in zip(a,b):
        if x in d and d[x]!=y:return False
        d[x]=y
    return True
def setpart():
    st=Counter()
    for n in range(1,8):
        for seq in parts(n):
            st['all_set_partitions']+=1;nc=nc_independent(seq);assert (not crossing(seq))==nc
            out=least_noncrossing(seq);assert nc_independent(out) and lessfine(seq,out)
            for co in parts(1+max(seq)):
                w=tuple(co[t] for t in seq)
                if nc_independent(w):
                    assert lessfine(out,w)
                    st['brutally_compared_noncrossing_coarsenings']+=1
            if nc:st['noncrossing']+=1
            for A,B in permutations(set(seq),2):
                nsep=len(transitions(seq,A,B));q=obstruction(seq,A,B)
                assert (q is not None)==(nsep>=2)
                if q is not None:
                    a,b,c,d=q['boundary'];k=len(seq)
                    t0=q['first_ext'];arr=[]
                    for i,j in product(range(2),repeat=2):
                        v=t0[:]
                        if i:v[a],v[c]=v[c],v[a]
                        if j:v[b],v[d]=v[d],v[b]
                        arr.append(v)
                    original=lambda pi:len(pi)==len(set(pi))==k+2 and all(l<=pi.index(u)<=r for u,(l,r) in enumerate(q['w'])) and all(pi.index(u)<pi.index(v) for u,v in q['e'])
                    assert all(original(pi) for pi in q['parent_words'])
                    bad=q['bad_ext_counts'];assert not any(original(positions(tuple(zip(bad,(k,k+1))),v)) for v in arr)
                    st['one_cross_arrow_physical_obstruction_embeddings']+=1
                # Maximal lower-upper products cover exactly all legal label-rank pairs.
                I=[i for i,t in enumerate(seq) if t==A];J=[i for i,t in enumerate(seq) if t==B];rs=separators(I,J)
                for i,j in product(I,J):
                    assert any(i<=a and b<=j for a,b in rs)==(i<j)
                    st['ordinal_rectangle_decisions']+=1
    rng=Random(86701)
    for n in range(2,9):
        for _ in range(30):
            p=list(range(n));q=p[:];rng.shuffle(q);r=p[:];rng.shuffle(r)
            base=common_type_partition([p,q,r]);out=least_noncrossing(base);assert nc_independent(out)
            assert [out[u] for u in p]==[out[u] for u in q]==[out[u] for u in r]
            st['three_parent_common_signatures']+=1
    return dict(st)
def stress():
    rng=Random(22134122);stats=Counter();n=7;ext=(0,1,2,3,4);marks=((5,),(6,));types={0:0,1:1,2:0,3:1,4:0};seq=(0,1,0,1,0)
    raw=[]
    for pi in permutations(range(n)):
        if pi.index(5)>=pi.index(6):continue
        if tuple(types[v] for v in pi if v in types)!=seq:continue
        raw.append((tuple(pi.index(v) for v in range(n)),(pi.index(5),pi.index(6))))
    for k in range(300):
        e=[(u,v) for u in ext for v in ext if u<v and types[u]!=types[v] and rng.random()<.24]
        if not e:e=[(0,1)]
        lbase=[0]*n;rbase=[n-1]*n
        for v in range(n):
            if rng.randrange(6)==0:lbase[v]=rng.randrange(3)
            if rng.randrange(6)==0:rbase[v]=rng.randrange(n-3,n)
        W=list(zip(lbase,rbase));T=TypedGeometry(W,e,marks,types,seq)
        clocks={s for p,s in raw if all(l<=p[v]<=r for v,(l,r) in enumerate(W)) and all(p[u]<p[v] for u,v in e)}
        for a in range(n):
            for b in range(a+1,n):
                assert T.accepts((a,b))==((a,b) in clocks)
                if (a,b) in clocks:assert T.witness((a,b)) is not None
        stats['models']+=1;stats['raw_native_permutations_in_mark_and_type_order']+=len(raw);stats['positive_input_native_clocks']+=len(clocks)
        stats['models_that_required_a_branch']+=bool(T.initial_residual);stats['positive_leaf_components']+=len(T.leaves)
        stats['largest_branch_count']=max(stats['largest_branch_count'],len(T.leaves))
    return dict(stats)
if __name__=='__main__':print(json.dumps({'universal_type_pattern':setpart(),'deliberate_cross_type_DAG':stress()},indent=2))
