#!/usr/bin/env python3
"""Independent exact short verification, including a genuine 500-job B rejection."""
import argparse,gzip,json,random
from pathlib import Path
from fractions import Fraction
from itertools import permutations
from scipy.optimize import linprog
from scipy.sparse import coo_matrix
from xor_invoice import Case,Invoice,sha,show,clauses,free,deeper,or_with_units

def literal_share_lp(d,E):
    n=d.n;keys={};rows=[];weights={}
    def id(t):
        if t not in keys:keys[t]=len(keys)
        return keys[t]
    for i in range(n):
        for j in range(n):
            w=d.de[i][j]
            if w<=0:continue
            L=[(id((i,j,k)),1)for k in range(4)]
            rows.append((L,w))
    def roles(E):
        return [id((u,v,k))for u,v,k in E if d.de[u][v]>0]
    for u,v in E:
        a=roles([(u,v,1),(u,v,2)])
        for t in a:weights[t]=weights.get(t,0)+1
        for z in range(n):
            if z in (u,v):continue
            b=[]
            if not(d.prec(u,z)or d.prec(v,z)):b.append(roles([(z,u,3),(z,v,2)]))
            if not(d.prec(z,u)or d.prec(z,v)):b.append(roles([(u,z,1),(v,z,0)]))
            assert b
            if any(not t for t in b):continue
            j=id(('min',u,v,z));weights[j]=1
            for cols in b:rows.append(([(j,1)]+[(i,-1)for i in cols],0))
    if not keys:return d.Cf
    r=[];j=[];a=[];b=[];q=[0]*len(keys)
    for i,(cols,v) in enumerate(rows):
        b.append(v)
        for k,c in cols:r.append(i);j.append(k);a.append(c)
    for k,v in weights.items():q[k]=-v
    W=coo_matrix((a,(r,j)),shape=(len(rows),len(keys))).tocsr()
    z=linprog(q,A_ub=W,b_ub=b,bounds=(0,None),method='highs')
    assert z.success,z
    t=[Fraction(float(p)).limit_denominator(100000)for p in z.x]
    assert all(u>=0 for u in t)and all(sum(t[i]*c for i,c in cols)<=val for cols,val in rows)
    return d.Cf+sum(t[i]*v for i,v in weights.items())

def toy():
    rng=random.Random(171140833);allr=[];cwords=0;greater=0;greater_same=0;xor_rejects=0
    for s in range(140):
        n=3+s%4;P=list(range(n));rng.shuffle(P);O=rng.sample(range(22),n)
        ps=[rng.randrange(1,16)for _ in O];Z={u:i for i,u in enumerate(P)}
        D=[];W=[(0,n-1)]*n
        if s%3!=0:
            D=[(a,b)for i,a in enumerate(P)for b in P[i+1:]if rng.randrange(8)==0]
        if s%3==2:
            W=[(rng.randrange(Z[u]+1),rng.randrange(Z[u],n)) for u in range(n)]
        c=free(O,ps,D,W);A=Invoice(c);E=[(u,v)for u,v in zip(P,P[1:])if rng.randrange(5)<4]
        q=show(c,E);assert q is not None
        exp=literal_share_lp(A,E)
        assert q['optimal_port']==exp
        U,B,X,O,F=clauses(A,E)
        same=or_with_units(A,U,X,B);assert same<=q['xor']
        greater+=q['xor']>exp;greater_same+=q['xor']>same
        true=[]
        for x in permutations(range(n)):
            cwords+=1;g=c.score(x)
            if not g['geometric']:continue
            if set(E)<=set(zip(x,x[1:])):
                true.append(g['C'])
                assert g['C']>=q['xor']
                pos={a:i for i,a in enumerate(x)}
                def val(p):return int(pos[p[0]]<pos[p[1]])
                assert all(val(j)==r for j,r in B.items())
                assert all(val(u)+val(v)==1 for u,v in X)
        assert true
        if not D and W==[(0,n-1)]*n:assert q['block_smith']==min(true)
        xor_rejects+=min(true)>q['xor']>same
        allr.append(dict(seed=s,n=n,possible_hard_relaxed=len(true),same_units_OR=same,QOR=int(exp),QXOR=q['xor'],exact_geometry_fee=min(true)))
    return dict(small_cases=len(allr),literal_words=cwords,greater_than_optimal_port=greater,greater_than_OR_with_same_units=greater_same,
                lower_still_strict_below_true= xor_rejects,rows=allr)

def large():
    # 100 disjoint original windows, 5 slots each. Inter-room relative orders are genuinely forced.
    O=(4,9,17,23,26);p=(13,2,6,4,5);K=100;Z=200000;n=K*5
    V=tuple((100000,O[j%5]*1000,p[j%5]*200,1)for j in range(n))
    W=tuple((5*(j//5),5*(j//5)+4)for j in range(n))
    mat=((0,)*n,)*n
    local=[(4,2),(0,1),(1,3)]
    E=[(i*5+u,i*5+v)for i in range(K)for u,v in local]
    tmp=Case(n,1,10**15,V,mat,mat,(),W);lo=Invoice(tmp).Cf
    B=lo+101*K*Z
    c=Case(n,1,B,V,mat,mat,(),W)
    z=show(c,E)
    assert z['C_F']==lo
    assert z['optimal_port']-lo==98*K*Z
    assert z['xor']-lo==102*K*Z
    # Cross-room fee is fixed; each room has exactly two ways to put the two actual words.
    loc=free([o*1000 for o in O],[q*200 for q in p])
    vals=[]
    for w in permutations(range(5)):
        if set(local)<=set(zip(w,w[1:])):vals.append((loc.score(w)['C'],w))
    assert len(vals)==2
    p0=sorted(range(5),key=lambda u:Fraction(V[u][1],V[u][2]))
    sortedroot=[5*i+u for i in range(K)for u in p0]
    attempted=[5*i+u for i in range(K)for u in min(vals)[1]]
    good=c.score(sortedroot);bad=c.score(attempted)
    assert good['valid']and good['C']==lo
    assert bad['geometric']and not bad['valid'] and bad['C']==lo+172*K*Z
    U,B0,X,O,F=clauses(Invoice(c),E)
    same=or_with_units(Invoice(c),U,X,B0)
    assert same==z['optimal_port']
    return c,dict(n=n,rooms=K,rescale=Z,E_selected=len(E),C_F=lo,B=B,optimal_port=z['optimal_port'],same_units_OR=same,
        xor=z['xor'],conditional_true_min=bad['C'],conditional_geometric_count=str(2**K),
        xor_margin=z['xor']-B,actual_site_LP_port_margin=B-z['optimal_port'],
        tested_true_under_B=good,cheapest_fixed_arc_true=bad,input_sha=sha(c.to_bytes()),
        original_selected_zero_based=E,ordinary_hard_witness=[u+1 for u in sortedroot],conditional_cheapest_word=[u+1 for u in attempted])

def main():
    x=argparse.ArgumentParser();x.add_argument('--emit',type=Path);a=x.parse_args()
    z=toy();print(json.dumps({k:v for k,v in z.items()if k!='rows'}))
    c,r=large();print(json.dumps({k:v for k,v in r.items()if k not in ('ordinary_hard_witness','conditional_cheapest_word','original_selected_zero_based')}))
    if a.emit:
        (a.emit/'local-allocation-oracle.json').write_text(json.dumps(z,indent=2)+'\n')
        (a.emit/'native-500-room-xor.in.gz').write_bytes(gzip.compress(c.to_bytes(),mtime=0))
        (a.emit/'native-500-room-xor.json').write_text(json.dumps(r,indent=2)+'\n')
if __name__=='__main__':main()
