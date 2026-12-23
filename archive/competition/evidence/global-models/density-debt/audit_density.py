#!/usr/bin/env python3
"""Private short exact probes of original-order cost, no solver clocks."""
import argparse,gzip,json,math,random,statistics
from dataclasses import replace
from fractions import Fraction as F
from itertools import permutations
from pathlib import Path
from recovered_invoice import Case,sha,idxbits
from density_atoms import Ledger,cost_exact,min_closure

LABELS=('pair_fixed','density','position_closure','convex_count','empty_full_cut','combined','exact_count')

def xnum(a):
    x=F(a)
    return x.numerator if x.denominator==1 else f'{x.numerator}/{x.denominator}'

def base(n,O,p,D=(),W=None,L=1):
    mat=((0,)*n,)*n
    if W is None:W=((0,n-1),)*n
    return Case(n,L,10**15,tuple((1000,o,a,1)for o,a in zip(O,p)),mat,mat,tuple(D),tuple(W))

def small(seed,n):
    r=random.Random(seed);perm=list(range(n));r.shuffle(perm);C=seed%4
    if C==0:O=[r.randrange(26)for i in range(n)];p=[r.randrange(1,8)for i in range(n)]
    if C==1:O=[r.randrange(31)for i in range(n)];p=[1 for i in range(n)]
    if C==2:
        p=[1+r.randrange(6)for i in range(n)]
        O=[p[i]*r.choice([0,1,2,2,3,3,4,5,8,9])for i in range(n)]
    if C==3:
        p=[r.randrange(1,5)for i in range(n)]
        O=[p[i]*(r.randrange(27)//3)+r.randrange(3)for i in range(n)]
    D=[];W=[None]*n
    for i,u in enumerate(perm):
        width=r.choice([1,2,3,n,n])
        W[u]=(max(0,i-r.randrange(1,width+1)),min(n-1,i+r.randrange(1,width+1)))
        for v in perm[i+1:]:
            if r.randrange(100)<(23 if C%2==0 else 14):D.append((u,v))
    return base(n,O,p,D,W,r.randrange(1,15))

def direct_atoms(L,maxwords):
    n=L.n;N=0;zero=0;geo=0
    # Exact topological extension of strengthened pair constraints, not just of original geometries.
    def rec(w,M):
        nonlocal N,zero,geo
        if N>=maxwords:return
        if len(w)==n:
            z,sort=L.exact(w);N+=1;zero+=z==0
            assert (z==0)==L.atom_geometry(w)
            x=L.c.score(w)
            assert x['C']==L.truefee(w)
            geo+=x['geometric']
            return
        for u in idxbits(L.all^M):
            if L.pred[u]&~M==0:rec(w+(u,),M|(1<<u))
    rec((),0);return N,zero,geo

def chart_verifier(L,charts):
    n=L.n;t=0
    def rec(w,M):
        nonlocal t
        if len(w)==n:
            dc,_=L.exact(w)
            for ch in charts:
                z=[ch[u][k]for k,u in enumerate(w)]
                assert all(q is not None for q in z)
                assert sum(z)<=dc
            t+=1;return
        k=len(w)
        for u in idxbits(L.all^M):
            if L.pred[u]&~M==0 and L.c.W[u][0]<=k<=L.c.W[u][1]:
                rec(w+(u,),M|(1<<u))
    rec((),0)
    assert t>0
    return t

def small_suite():
    rows=[];stats=dict(n_poset=0,n_zero=0,n_geom_pair=0,n_literal_windows=0,card_count_cases=0)
    LPstrict=patstrict=0
    for j in range(164):
        n=5+j%4;seed=718233+j
        c=small(seed,n)
        D=Ledger(c)
        D.verify_atoms()
        alt=Ledger(c,via='iterative')
        assert D.tiers==alt.tiers and D.atoms==alt.atoms
        q,chart=D.floors(audit=j<44)
        opt,w=cost_exact(c);check=c.score(w);assert check['geometric'] and opt==check['C']
        assert q[0]<=q[1]<=q[2]<=min(q[3],q[4])<=max(q[3],q[4])<=q[5]<=q[6]<=opt
        if j<54:
            X,_=D.fast_cut_floors()
            assert X==(q[0],q[1],q[2],q[4])
        a,b,g=direct_atoms(D,5000);stats['n_poset']+=a;stats['n_zero']+=b;stats['n_geom_pair']+=g
        if j<88:stats['n_literal_windows']+=chart_verifier(D,chart)
        patstrict+=q[4]>q[3];LPstrict+=q[3]>q[4]
        stats['card_count_cases']+=q[6]>q[5]
        rows.append(dict(seed=seed,n=n,partition=[[[xnum(t),[k+1 for k in idxbits(b)]]for b in a] for t,s,a in D.tiers],
                         cuts=(D.calls,alt.calls),bounds=dict(zip(LABELS,map(xnum,q))),ceil_bounds=dict(zip(LABELS,map(math.ceil,q))),
                         opt=opt,integer_residual=dict(zip(LABELS,(opt-math.ceil(x) for x in q))),geometry_witness=[i+1 for i in w]))
    P=[x['ceil_bounds']for x in rows]
    fin=[dict(label=h,above_pair=sum(a[h]>a[LABELS[0]]for a in P),
              exact=sum(a[h]==d['opt']for a,d in zip(P,rows)),
              total_closed=sum(a[h]-a[LABELS[0]]for a in P),
              median_residual=statistics.median(d['opt']-a[h]for a,d in zip(P,rows)))
         for h in LABELS]
    return dict(cases=len(rows),proper_strictly_above_convex=patstrict,convex_strictly_above_proper=LPstrict,
                **stats,rows=rows,summary=fin)

def validate_larger():
    out=[]
    for j in range(38):
        n=9+(j%7);seed=637294+j
        c=small(seed,n)
        L=Ledger(c);d,K=L.fast_cut_floors()
        B,w=cost_exact(c)
        assert d[0]<=d[1]<=d[2]<=d[3]<=B
        assert L.c.score(w)['geometric']and L.c.score(w)['C']==B
        out.append(dict(n=n,seed=seed,lower=dict(zip(('pair','density','unit','proper'),map(xnum,d))),
                        closed_to_integer=math.ceil(d[3])-d[0],real_optimum=B,same_ceiling=math.ceil(d[3])==B,
                        strictly_tighter=math.ceil(d[3])>d[0],phase_calls=L.calls,cached_queries=K))
    return dict(graphs=len(out),cached_slot_cut_contexts=sum(sum(r['cached_queries'])for r in out),
                improved=sum(r['strictly_tighter']for r in out),exact=sum(r['same_ceiling']for r in out),
                integer_fee_points_closed=sum(r['closed_to_integer']for r in out),rows=out)

def canonical_tie():
    p=(1,)*6;O=(6,0,5,1,4,2);E=((0,1),(2,3),(4,5),(1,2))
    c=base(6,O,p,E);L=Ledger(c);L.verify_atoms()
    assert len(L.tiers)==1 and len(L.atoms)==3 and all(q==3 for q,a in L.atoms)
    real=[]
    for w in permutations(range(c.n)):
        old=c.score(w)
        if not old['geometric']:continue
        q,z=L.exact(w)
        if not q:real.append(tuple(x+1 for x in w))
    assert len(real)==3 and all(L.atom_geometry(tuple(v-1 for v in e)) for e in real)
    ans,w=cost_exact(c)
    assert all(c.score(tuple(v-1 for v in e))['C']==ans for e in real)
    c=replace(c,B=ans)
    return c,dict(atoms=[[i+1 for i in idxbits(a)]for _,a in L.atoms],tiers=[xnum(t) for t,S,D in L.tiers],
                  all_fee_optimal_words=real,B=ans,native_input_sha=sha(c.to_bytes()),
                  all_valid=sum(c.score(w)['valid']for w in permutations(range(c.n))))

def four():
    n=4;D=((0,1),(2,3));O=(10,0,6,7);p=(1,)*4
    raw=base(n,O,p,D)
    c=replace(raw,B=67)
    T=replace(c,W=((0,3),(0,3),(0,3),(2,2)))
    results,charts=Ledger(T).floors(audit=True)
    b=tuple(map(math.ceil,results));assert b==(56,63,66,67,72,72,72)
    wh,wo=cost_exact(c);ch,co=cost_exact(T)
    assert wh==63 and ch==72 and c.score(wo)['valid'] and T.score(co)['geometric']and not T.score(co)['valid']
    assert charts[1][3][2]==0 and charts[2][3][2]==5
    return c,T,dict(B=c.B,bounds=dict(zip(LABELS,b)),original_min=wh,forced_min=ch,
        void_branch={'task':4,'position':3,'convex_slot_charge':0,'proper_slot_charge':5},
        original_word=[u+1 for u in wo],conditional_min_word=[u+1 for u in co],
        input_sha=sha(c.to_bytes()),conditional_input_not_claimed_feasible_sha=sha(T.to_bytes()))

def scale_four():
    c,T,z=four();N=100;n=5*N
    O=[];ps=[];W=[];E=[];best=[];target=[]
    q=[];cross=0;olds=0
    conditional_c=[]
    for room in range(N):
        bump=500*room;mulO=4;P=10000
        o=[bump+x*mulO for x in (10,0,6,7,100)];p=[P]*5
        A=[(0,3)]*4+[(4,4)];H=list(A);H[3]=(2,2)
        local=base(5,o,p,((0,1),(2,3)),A)
        cond=replace(local,W=tuple(H))
        w,wo=cost_exact(local);f,fo=cost_exact(cond)
        assert sum(local.score(x)['geometric'] for x in permutations(range(5)))==6
        assert sum(cond.score(x)['geometric'] for x in permutations(range(5)))==2
        bounds,_=Ledger(cond).floors(audit=room in (0,99))
        assert w!=f and bounds[4]==f and bsign(bounds[3]-bounds[4])==-1
        # Full date ranges separate 5-slot rooms. Cross cost is constant.
        cross+=olds*sum(p);olds+=sum(o)
        q.append((w,f,bounds))
        i=5*room;W.extend((i+a,i+b)for a,b in A);conditional_c.extend((i+a,i+b)for a,b in H)
        O.extend(o);ps.extend(p);E.extend(((i,i+1),(i+2,i+3)))
        best.extend(i+x for x in wo);target.extend(i+x for x in fo)
    tot0=cross+sum(row[0]for row in q);tot1=cross+sum(row[1]for row in q)
    bounds=[cross+sum(row[2][j]for row in q)for j in range(len(LABELS))]
    cap=math.ceil(bounds[3]) # original can be legal; pure convexified prefix charge still cannot reject chosen 100 fixed positions.
    assert tot0<=cap<bounds[4]==tot1
    b=replace(base(n,O,ps,E,W),B=cap)
    C=replace(b,W=tuple(conditional_c))
    b0=b.score(best);b1=C.score(target)
    assert b0['valid'] and b1['geometric']and not b1['valid'] and b0['C']==tot0 and b1['C']==tot1
    return b,C,dict(n=n,rooms=N,original_sha=sha(b.to_bytes()),conditional_not_input_sha=sha(C.to_bytes()),
         B=cap,original_min=tot0,conditional_exact_min=tot1,geometry_counts=[str(6**N),str(2**N)],bounds=dict(zip(LABELS,map(xnum,bounds))),
         certified_budget_rejection_margin=bounds[4]-cap,cross_cost=cross,condition='in each room fix the fourth named job at the third room slot',
         original_word=[u+1 for u in best],conditional_cheapest_word=[u+1 for u in target])

def bsign(q):return (q>0)-(q<0)

def main():
    p=argparse.ArgumentParser();p.add_argument('--emit',type=Path);a=p.parse_args()
    def emit(n,x):
        if a.emit:(a.emit/n).write_text(json.dumps(x,indent=2)+'\n')
    def dump(n,c,T,z):
        print(n,{k:v for k,v in z.items()if 'word'not in k},flush=True)
        if a.emit:
            (a.emit/(n+'.in.gz')).write_bytes(gzip.compress(c.to_bytes(),mtime=0))
            (a.emit/(n+'.conditional.in.gz')).write_bytes(gzip.compress(T.to_bytes(),mtime=0))
            emit(n+'.json',{k:xnum(v)if isinstance(v,F)else v for k,v in z.items()})
    dump('native-four-branch',*four())
    dump('native-500-window-atoms',*scale_four())
    c,v=canonical_tie();print('equal ratio canonical atom',v,flush=True)
    if a.emit:
        (a.emit/'canonical-equal-ratio.in').write_bytes(c.to_bytes())
        emit('canonical-equal-ratio.json',v)
    x=small_suite()
    print('fresh suite',{k:v for k,v in x.items()if k!='rows'},flush=True)
    emit('fresh-small-density-suite.json',x)
    x=validate_larger()
    print('independent cut pipeline at n9-15',{k:v for k,v in x.items()if k!='rows'},flush=True)
    emit('fresh-cut-pipeline.json',x)
if __name__=='__main__':main()
