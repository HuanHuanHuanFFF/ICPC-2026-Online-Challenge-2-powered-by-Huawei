from itertools import permutations,combinations,combinations_with_replacement,product
from random import Random
from math import prod
import json
from ordered_blocks import OrderedBlocks

def direct_ok(p,w,edges,B):
    pos={u:i for i,u in enumerate(p)}
    if len(pos)!=len(p) or any(not l<=pos[u]<=r for u,(l,r) in enumerate(w)):return None
    if any(pos[i]>=pos[j] for i,j in edges):return None
    s=tuple(pos[b[0]] for b in B)
    if any(tuple(p[t:t+len(b)])!=tuple(b) for t,b in zip(s,B)):return None
    if any(s[i]+len(B[i])>s[i+1] for i in range(len(B)-1)):return None
    return s

def fee(p,o,q):
    prefix=0;z=0
    for x in p:z+=prefix*q[x];prefix+=o[x]
    return z

def main():
    r=Random(202612190816);full=grids=actual=wits=meetjoin=cuts=hom=0;cases=220;positive=0
    incomparable=nonrect=holes=bad_order=interleave_roles=0;enough=0
    for z in range(cases):
        n=3+z%5;g=r.randrange(1,min(4,n)+1);others=n-g
        more=[0]*g
        for j in range(others//2):
            if r.random()<.35:more[r.randrange(g)]+=1
        lens=[1+x for x in more];c=n-sum(lens)
        tags=list(range(g))+[-1]*c;r.shuffle(tags);gorder=[b for b in tags if b>=0];IDs=list(range(n));r.shuffle(IDs)
        start=0;A=[];planted=[]
        for t in tags:
            if t<0:planted.append(IDs[start]);start+=1
            else:
                b=IDs[start:start+lens[t]];A.append(b);planted+=b;start+=len(b)
        tpos={v:i for i,v in enumerate(planted)}
        windows=[];edges=[]
        for v in range(n):
            p=tpos[v]
            if z%5 in (0,1):windows.append((0,n-1))
            elif z%5==2 and r.random()<.25:windows.append((p,p))
            else:windows.append((r.randrange(p+1),r.randrange(p,n)))
            for u in range(n):
                if tpos[u]<p and r.random()<(0,.07,.2,.3)[z%4]:edges.append((u,v))
        if z%8==0 and g>=2:A=A[::-1];bad_order+=1
        if z%12==3:A=[b[::-1] for b in A]
        s=OrderedBlocks(windows,edges,A)
        words=[]
        for p in permutations(range(n)):
            full+=1;st=direct_ok(p,windows,edges,A)
            if st is not None:words.append((p,st))
        truth={x for p,x in words};actual+=len(truth);positive+=bool(truth)
        assert bool(truth)==s.valid
        if not truth:continue
        if any(s.p[v] and s.q[v]<len(s.marked) for v in s.Ext):interleave_roles+=1
        for X in combinations_with_replacement(range(s.c+1),g):
            starts=tuple(x+s.T[i] for i,x in enumerate(X));grids+=1
            ok=starts in truth
            assert s.accepts(starts)==ok
            w=s.witness(starts);assert (w is not None)==ok
            if w is not None:wits+=1;assert direct_ok(w,windows,edges,A)==starts
        mink,maxk=s.extrema()
        assert mink==tuple(min(x[i] for x in truth) for i in range(g)) and maxk==tuple(max(x[i] for x in truth) for i in range(g))
        assert mink in truth and maxk in truth
        for x,y in combinations(truth,2):
            meetjoin+=2;lo=tuple(map(min,x,y));hi=tuple(map(max,x,y));incomparable+=(lo not in (x,y))
            assert lo in truth and hi in truth
        proj=[sorted({x[i] for x in truth}) for i in range(g)]
        nonrect+=len(truth)<prod(map(len,proj));holes+=any(max(d)-min(d)+1>len(d) for d in proj)
        for rep in range(3):
            U=[[r.randrange(-10,11) for i in range(s.c+1)] for b in A]
            best=max(sum(U[i][t-s.T[i]] for i,t in enumerate(x)) for x in truth)
            val,x=s.maximize(U);assert val==best and x in truth and sum(U[i][t-s.T[i]] for i,t in enumerate(x))==val;cuts+=1
        # Exact independent raw pair cost for every native permutation of a homogeneous-exterior variant.
        o0=r.randrange(0,5);p0=r.randrange(1,6)
        o=[o0]*n;q=[p0]*n
        for v in s.marked:o[v]=r.randrange(0,5);q[v]=r.randrange(1,6)
        U=[]
        for b in A:
            O=sum(o[v] for v in b);Q=sum(q[v] for v in b)
            U.append([-(i*o0*Q+(c-i)*O*p0) for i in range(c+1)])
        v,x=s.maximize(U);rawmin=min(fee(p,o,q) for p,_ in words);wit=s.witness(x)
        assert fee(wit,o,q)==rawmin
        const=fee(s.marked,o,q)+c*(c-1)//2*o0*p0
        assert const-v==rawmin;hom+=1
    B=[[0],[1]];o=[0,0,1,1];q=[1]*4
    legal=OrderedBlocks([(0,3)]*4,[(0,1)],B)
    X=[(0,3),(1,2),(0,2),(1,3)]
    cost=[6+fee(legal.witness(x),o,q) for x in X]
    assert cost==[9,9,8,10]
    print(json.dumps({"scope":"new small original-permutation confirmation; no archived roots or hidden inputs","models":cases,"feasible_models":positive,"full_native_permutations_examined":full,"nonoverlapping_start_vectors_decided_on_feasible_models":grids,"true_multiword_start_vectors":actual,"full_labelled_witnesses_rechecked":wits,"coordinate_meet_join_results":meetjoin,"incomparable_true_pairs":incomparable,"noncartesian_models":nonrect,"nonconvex_single_projection_models":holes,"models_with_task_forced_between_named_blocks":interleave_roles,"arbitrary_separable_integer_rewards_vs_all_permutations":cuts,"original_pair_fee_homogeneous_exterior_vs_all_permutations":hom,"hard_B9_counterexample_starts":X,"actual_costs":cost},indent=2))

if __name__=="__main__":main()
