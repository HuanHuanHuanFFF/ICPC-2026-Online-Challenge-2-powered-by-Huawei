#!/usr/bin/env python3
"""Small original-format antecedents and exact lower certificates; no clock experiment."""
from pathlib import Path
from collections import defaultdict,deque
from itertools import permutations
from fractions import Fraction
import sys,argparse,json,random
sys.dont_write_bytecode=True
from recovered_invoice import Case,Invoice,sha

class Flow:
    def __init__(self,n):
        self.A=[[]for _ in range(n)]
    def add(self,a,b,w):
        k=[b,w,None];l=[a,0,k];k[2]=l
        self.A[a].append(k);self.A[b].append(l)
    def run(self,s,t):
        z=0
        while True:
            I={s:None};q=deque([s])
            while q and t not in I:
                u=q.popleft()
                for a in self.A[u]:
                    v,w,_=a
                    if w and v not in I:I[v]=a;q.append(v)
            if t not in I:return z,frozenset(I)
            v=t;d=10**60
            while v!=s:
                a=I[v];d=min(d,a[1]);v=a[2][0]
            v=t
            while v!=s:
                a=I[v];a[1]-=d;a[2][1]+=d;v=a[2][0]
            z+=d

def block_word(d,E):
    n=d.n;success={};prev={}
    for u,v in E:
        assert u not in success and v not in prev and u!=v
        success[u]=v;prev[v]=u
    allblocks=[];seen=set()
    for u in range(n):
        if u in prev:continue
        r=[u]
        while r[-1]in success:r.append(success[r[-1]])
        allblocks.append(r);seen.update(r)
    if len(seen)!=n:return None,None
    key=lambda r:Fraction(sum(d.o[i]for i in r),sum(d.p[i]for i in r))
    allblocks.sort(key=key)
    word=[u for a in allblocks for u in a]
    return (d.c.score(word)['C'],word)

def clauses(d,E):
    n=d.n;rho=d.rho
    universe={(i,j):d.delta[i][j]for i in range(n)for j in range(n)if d.delta[i][j]>0}
    # Full physical XOR uses originally forced true/false, selected cheap or expensive direction, and proven outsider sides.
    fixed={}
    for u,v in universe:
        if d.prec(u,v):fixed[(u,v)]=1
        if d.prec(v,u):fixed[(u,v)]=0
    Xedges=set();Oedges=set();bought=set()
    def pin(u,v):
        if rho[u]==rho[v]:return True
        k=(u,v)if rho[u]>rho[v] else (v,u);val=int(rho[u]>rho[v])
        f=fixed.get(k)
        if f is not None and f!=val:return False
        fixed[k]=val;return True
    def paid(u,v):
        if rho[u]>rho[v] and d.de[u][v]:
            bought.add((u,v))
    for u,v in E:
        if not (d.allow[u]>>v&1) or not pin(u,v):return None
        paid(u,v)
        l,h=(u,v)if rho[u]<=rho[v] else (v,u)
        for z in range(n):
            if z in (u,v):continue
            bef=not(d.prec(u,z)or d.prec(v,z));aft=not(d.prec(z,u)or d.prec(z,v))
            if not bef and not aft:return None
            if not aft:
                if not pin(z,u) or not pin(z,v):return None
                paid(z,u);paid(z,v)
            if not bef:
                if not pin(u,z) or not pin(v,z):return None
                paid(u,z);paid(v,z)
            if rho[l]<rho[z]<rho[h]:
                e=((h,z),(z,l));Xedges.add(e)
                # Both open sides each have exactly one optional positive invoice. One-sided payments are already in bought.
                if bef and aft and all(d.de[a][b]>0 for a,b in e):Oedges.add(e)
    return universe,fixed,Xedges,Oedges,bought

def colors(E):
    A=defaultdict(list)
    for l,r in sorted(E):A[l].append(r);A[r].append(l)
    comp=[];cid={}
    for u in sorted(A):
        if u in cid:continue
        cid[u]=0;Q=deque([u]);W=[[],[]]
        while Q:
            a=Q.popleft();val=cid[a];W[val].append(a)
            for b in A[a]:
                if b in cid:
                    if cid[b]==val:return None,None
                else:cid[b]=1-val;Q.append(b)
        comp.append(W)
    return cid,comp

def xor_floor(d,U,fixed,E):
    q,C=colors(E)
    if q is None:return None
    bill=d.Cs+sum(U[u]*v for u,v in fixed.items()if u not in q)
    detail=[]
    for L,R in C:
        v0=sum(U[u]for u in L);v1=sum(U[u]for u in R)
        need0=any(fixed.get(u)==1 for u in L) or any(fixed.get(u)==0 for u in R)
        need1=any(fixed.get(u)==1 for u in R) or any(fixed.get(u)==0 for u in L)
        if need0 and need1:return None
        v=v0 if need0 else v1 if need1 else min(v0,v1)
        bill+=v;detail.append(dict(color0=L,color1=R,w0=v0,w1=v1,must0=need0,must1=need1,paid=v))
    return bill,detail

def best_port_floor(d,U,E,bought):
    # OR optimum. In physically realizable cases the graph is bipartite (color by a realizing chronology).
    E={t for t in E if not (set(t)&bought)}
    col,C=colors(E)
    if col is None:return None
    V=sorted(col);ix={u:i for i,u in enumerate(V)};s,t=len(V),len(V)+1
    F=Flow(len(V)+2);INF=1+sum(U.values())
    for u in V:
        i=ix[u]
        if col[u]==0:F.add(s,i,U[u])
        else:F.add(i,t,U[u])
    for u,v in E:
        if col[u]==1:u,v=v,u
        F.add(ix[u],ix[v],INF)
    z,reach=F.run(s,t)
    cv={u for u in V if (col[u]==0 and ix[u]not in reach)or(col[u]==1 and ix[u]in reach)}
    assert sum(U[u]for u in cv)==z and all(u in cv or v in cv for u,v in E)
    return d.Cf+sum(U[u]for u in bought)+z,cv|bought

def show(c,E,full=True):
    d=Invoice(c);g=clauses(d,E)
    if g is None:return None
    U,f,X,O,F=g
    r=xor_floor(d,U,f,X)
    if r is None:return None
    p,C=best_port_floor(d,U,O,F)
    x,detail=r
    quoted,den=d.quotes();u=Fraction(d.Cf)+Fraction(sum(quoted[e]for e in E),den)
    w,b=block_word(d,E)
    assert u<=p<=x and (w is None or x<=w or c.D or any(l!=0 or r!=d.n-1 for l,r in c.W))
    return dict(C_S=d.Cs,C_F=d.Cf,uniform_port=str(u),optimal_port=p,xor=x,block_smith=w,block_best_word=b,
                supported_oredges=sorted(O),all_xoredges=sorted(X),must=f,cover=sorted(C),components=detail)

def free(O,p=None,D=(),W=None):
    n=len(O);p=p or [1]*n
    return Case(n,1,10**15,tuple((100000,o,b,1)for o,b in zip(O,p)),((0,)*n,)*n,((0,)*n,)*n,tuple(D),
                 tuple(W)if W is not None else ((0,n-1),)*n)

def explicit():
    d=free([0,1,50000-1,50000])
    E=[(0,2),(1,3)]
    q=show(d,E);assert q is not None and q['xor']-q['C_F']==2 and q['block_smith']-q['C_F']==49998
    return d,E,q

def minimal_gap():
    rng=random.Random(39316224)
    for n in range(3,8):
        for z in range(3600):
            O=sorted(rng.sample(range(20),n))
            p=[1]*n if z%2 else [rng.randrange(1,12)for _ in O]
            w=list(range(n));rng.shuffle(w)
            if z%3==0:
                if n<4:continue
                ix=[j for j in range(n-1)if rng.randrange(2)]
                e=[(w[j],w[j+1])for j in ix]
            else:e=list(zip(w,w[1:]))
            if not e:continue
            case=free(O,p)
            d=show(case,e)
            if d['xor']>d['optimal_port']:
                return case,e,w,d,n,z
    return None

def or_with_units(d,U,E,fixed):
    forced=dict(fixed)
    for u,v in E:
        if forced.get(u)==0:
            if forced.get(v)==0:return None
            forced[v]=1
        if forced.get(v)==0:
            if forced.get(u)==0:return None
            forced[u]=1
    done={u for u,w in forced.items()if w==1}
    # Unlike the port model, we use *exactly the same* declared unit equations as the XOR certificate.
    # best_port_floor below expects original paid inverse pairs to be removed from its extra payment.
    unpaid=done-{u for u in U if d.prec(*u)}
    return best_port_floor(d,U,{t for t in E if not(set(t)&done)},unpaid)[0]

def deeper():
    rng=random.Random(71091855)
    keep={};limit=25000
    for n in range(4,8):
        for k in range(limit):
            o=rng.sample(range(40),n)
            p=[1]*n if k%3==0 else [rng.randrange(1,17)for _ in o]
            w=list(range(n));rng.shuffle(w)
            e=[(u,v)for u,v in zip(w,w[1:])if rng.randrange(5)>0]
            if not e or len(e)>=n-1:continue
            c=free(o,p);d=Invoice(c)
            U,B,X,O,F=clauses(d,e)
            cl=xor_floor(d,U,B,X)
            q=or_with_units(d,U,X,B)
            if cl[0]>q and 'same_units' not in keep:
                keep['same_units']=(c,e,w,show(c,e),q,n,k)
            if cl[0]>q and any(not a['must0'] and not a['must1'] for a in cl[1]) and 'not_only_fixed' not in keep:
                keep['not_only_fixed']=(c,e,w,show(c,e),q,n,k)
            if len(keep)==2:return keep
    return keep

def finite_hard_fixture(c,E,w,z):
    target=z['xor']-1
    CC=Case(c.n,c.L,target,c.V,c.S,c.R,c.D,c.W)
    allr=[]
    for p in permutations(range(c.n)):
        gg=CC.score(p)
        allr.append((p,gg,set(E)<=set(zip(p,p[1:]))))
    good=[g for p,g,k in allr if g['valid']]
    tracts=[g['C']for p,g,k in allr if g['geometric']and k]
    assert good and tracts
    assert dkey(z['optimal_port'])<=target<min(tracts)
    return CC,dict(B=target,ordinary_valid_count=len(good),structure_fixed_arcs=len(tracts),min_true_with_fixed_arcs=min(tracts),
                   native_witness_under_B=[p for p,g,k in allr if g['valid']][0])

def dkey(x):return int(x)
def main():
    a=argparse.ArgumentParser();a.add_argument('--emit',type=Path);x=a.parse_args()
    c,E,d=explicit()
    print('sharp remaining block order',d['C_S'],d['uniform_port'],d['optimal_port'],d['xor'],d['block_smith'])
    z=minimal_gap()
    if z is None:print('no small strict OR→XOR gap found')
    else:
        c0,e,w,v,n,j=z
        print('strict OR→XOR',n,j,[q[1:3]for q in c0.V],e,w,v['C_F'],v['uniform_port'],v['optimal_port'],v['xor'],v['block_smith'])
        if x.emit:
            src=c0.to_bytes()
            (x.emit/'native-xor-vs-max-port.in').write_bytes(src)
            payload=dict(n=n,trial=j,input_sha=sha(src),original_incidence_zero_based=e,legal_word_zero_based=w,
                         old_summary={p:t for p,t in v.items()if p!='must'},
                         fixed_pair_readout=[[list(k),a]for k,a in sorted(v['must'].items())])
            (x.emit/'native-xor-vs-max-port.json').write_text(json.dumps(payload,indent=2)+'\n')
    if z is not None:
        c0,e,w,v,n,j=z
        cc,vd=finite_hard_fixture(c0,e,w,v)
        print('conditional true B no-good',vd)
        if x.emit:
            (x.emit/'native-xor-budget.in').write_bytes(cc.to_bytes())
            (x.emit/'native-xor-budget.json').write_text(json.dumps(dict(input_sha=sha(cc.to_bytes()),arcs=e,proof=vd,xor=v['xor'],optimal_port=v['optimal_port']),indent=2)+'\\n')
    for q,(cc,e,w,v,g,n,k) in deeper().items():
        dd=Invoice(cc);U,B,X,O,F=clauses(dd,e)
        assert v['xor']>g
        print(q,n,k,[u[1:3]for u in cc.V],e,w,v['C_F'],v['optimal_port'],g,v['xor'],v['block_smith'])
        if x.emit:
            (x.emit/f'{q}.in').write_bytes(cc.to_bytes())
            (x.emit/f'{q}.json').write_text(json.dumps(dict(input_sha=sha(cc.to_bytes()),arcs=e,physical_word=w,
                         clauses_without_units=sorted(X),same_units=[[list(k),t]for k,t in sorted(B.items())],
                         same_one_sided_min=g,proof={p:q for p,q in v.items()if p!='must'}),indent=2)+'\\n')
    if x.emit:
        (x.emit/'native-xor-vs-block.in').write_bytes(c.to_bytes())
        (x.emit/'native-xor-vs-block.json').write_text(json.dumps(dict(input_sha=sha(c.to_bytes()),arcs_zero_based=E,
            value={p:t for p,t in d.items()if p!='must'}),indent=2)+'\n')
if __name__=='__main__':main()
