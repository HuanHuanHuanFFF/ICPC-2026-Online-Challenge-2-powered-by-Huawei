from itertools import combinations,combinations_with_replacement,product,permutations
from random import Random
from time import process_time
from json import dumps
from ordered_blocks import OrderedBlocks
from ordered_check import direct_ok,fee

def main():
    opt=[(p,q,l,r) for p in range(3) for q in range(p,3) for l in range(4) for r in range(l,4)];g=total=pos=dec=grids=0
    fold=0
    for pair in combinations_with_replacement(opt,2):
        w=[(0,3),(0,3)]+[(x[2],x[3]) for x in pair];edge=[(0,1)]
        for v,(p,q,_,_) in enumerate(pair,2):
            if p:edge.append((p-1,v))
            if q<2:edge.append((v,q))
        B=[[0],[1]];S=OrderedBlocks(w,edge,B);truth=set()
        for order in permutations(range(4)):
            total+=1;t=direct_ok(order,w,edge,B)
            if t is not None:truth.add(t)
        assert bool(truth)==S.valid;g+=1;pos+=bool(truth)
        if S.valid:
            for x,y in combinations(range(4),2):
                ok=(x,y) in truth
                assert S.accepts((x,y))==ok and (S.witness((x,y)) is not None)==ok
                dec+=1;fold+=ok
    n=500;B=[list(range(l,l+k)) for l,k in [(37,2),(113,4),(201,3),(300,2),(415,5)]];r=Random(37918)
    w=[(max(0,i-40-r.randrange(60)),min(n-1,i+40+r.randrange(60))) if (i%79!=0) else (i,i) for i in range(n)]
    edge=set()
    for i in range(n):
        for j in range(2):
            t=i+r.randrange(1,73)
            if t<n:edge.add((i,t))
    for i in range(len(B)-1):
        mid=(B[i][-1]+B[i+1][0])//2;edge.add((B[i][-1],mid));edge.add((mid,B[i+1][0]))
    st=process_time();S=OrderedBlocks(w,sorted(edge),B);build=process_time()-st;assert S.valid
    U=[[(r.randrange(-9,17)*19+i%11) for i in range(S.c+1)] for _ in B]
    st=process_time();val,x=S.maximize(U);cut=process_time()-st
    assert direct_ok(S.witness(x),w,edge,B)==x and val==sum(U[b][t-S.T[b]] for b,t in enumerate(x))
    lo,hi=S.extrema()
    for xx in (lo,hi,tuple(b[0] for b in B)):
        assert S.accepts(xx) and direct_ok(S.witness(xx),w,edge,B)==xx
    print(dumps({"scope":"new bounded native checks only","n4_all_pairs_of_external_role_and_window_types":g,"n4_true_models":pos,"n4_original_permutations":total,"n4_grid_checks_on_positive_models":dec,"n4_true_coordinates":fold,"n500_synthetic":{"n":n,"ordered_lengths":list(map(len,B)),"exteriors":S.c,"original_DAG_edges":len(edge),"closure_nodes":len(S.G),"deduplicated_implications":sum(map(len,S.G)),"earliest_actual":lo,"latest_actual":hi,"arbitrary_price_optimum":val,"attaining_actual_positions":x,"build_process_cpu_seconds_one_run":round(build,6),"integer_cut_process_cpu_seconds_one_run":round(cut,6),"note":"one Python experiment, not judge time or proof by timing"}},indent=2))
if __name__=="__main__":main()
