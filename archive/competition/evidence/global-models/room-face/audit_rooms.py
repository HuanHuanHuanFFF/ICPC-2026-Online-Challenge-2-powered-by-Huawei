#!/usr/bin/env python3
"""Exact projected-oracle checks and two original-format examples. No baseline runs."""
import argparse,gzip,json,random
from dataclasses import replace
from decimal import Decimal as D,getcontext
from fractions import Fraction as F
from itertools import permutations,product
from math import exp,prod
from pathlib import Path
from recovered_invoice import Case,sha
from room_face import Rooms,Option,direct

getcontext().prec=65

def native_decompose(c,rooms,baseorder=None):
    if baseorder is None:baseorder=tuple(x for a in rooms for x in a)
    assert baseorder==tuple(x for a in rooms for x in a)
    g=c.score(baseorder);assert g['geometric']
    opts=[]
    h=g['H'];C=g['C'];r=g['R'];offset=0
    owner={v:i for i,b in enumerate(rooms)for v in b}
    assert all(owner[u]<=owner[v] for u,v in c.D)
    def scan(b):
        H=sum(c.S[u][v]for u,v in zip(b,b[1:]))
        R=sum(c.R[u][v]for u,v in zip(b,b[1:]))
        flow=Cp=0
        for u in b:
            Cp+=flow*c.V[u][2];flow+=c.V[u][1]
        return Option(H,Cp,R,b)
    for b in rooms:
        o=scan(b)
        h-=o.h;C-=o.c;r-=o.r
        row=[]
        for w1 in permutations(b[1:-1]) if len(b)>2 else [()]:
            w=(b[0],)+w1+(b[-1],)if len(b)>1 else b
            po={u:j+offset for j,u in enumerate(w)}
            if not all(c.W[u][0]<=po[u]<=c.W[u][1] for u in w):continue
            if any(u in po and v in po and po[u]>=po[v] for u,v in c.D):continue
            row.append(scan(w))
        assert row
        opts.append(row);offset+=len(b)
    assert min(h,C,r)>=0
    return Rooms(opts,c.B,(h,C,r))

def word(m,ids):
    return tuple(z for p,j in zip(m.opts,ids)for z in p[j].w)

def check_choice(m,c,p):
    y=m.choose(p);w=word(m,p);v=c.score(w)
    assert v['geometric'] and (v['H'],v['C'],v['R'])==y and v['valid']==(y[1]<=m.B)
    return v

def decimal(x):
    f=F(x)
    return D(f.numerator)/D(f.denominator)

def eval_hq(B,y):
    return decimal(y[0]).ln()-decimal(F(y[1],B)+F(y[2],500000))

def audit_exact(m,c,z):
    small={}
    n=0;nfrac=0
    def add(y):
        h,_,_ =y;t=m.t(y)
        if h not in small or t<small[h]:small[h]=t
    best=0;bestp=None
    ranges=[range(len(a))for a in m.opts]
    for w in product(*ranges):
        k=m.choose(w)
        x=check_choice(m,c,w);n+=1
        if not x['valid']:continue
        if x['points']>=best:best=x['points'];bestp=w
        add(k)
        for j,p in enumerate(w):
            old=m.opts[j][p]
            for b in m.opts[j]:
                dh,dc,dr=b.h-old.h,b.c-old.c,b.r-old.r
                if k[1]+dc<=m.B:continue
                a=(m.B-k[1])/dc
                assert 0<=a<1
                add((k[0]+a*dh,m.B,k[2]+a*dr));nfrac+=int(a>0)
    hull=[]
    def cross(a,b,d):return (b[0]-a[0])*(d[1]-a[1])-(d[0]-a[0])*(b[1]-a[1])
    for y in sorted(small.items()):
        while len(hull)>1 and cross(hull[-2],hull[-1],y)<=0:hull.pop()
        hull.append(y)
    assert hull==[(p[0],m.t(p)) for p in z['front']]
    h,C,r=z['opt']
    hq=eval_hq(m.B,z['opt'])
    if bestp is not None and m.choose(bestp)[0]>0:
        delta=hq-eval_hq(m.B,m.choose(bestp))
        assert delta>=-D('1e-62')
    else:delta=D('Infinity')
    for u in hull:
        if u[0]>0:assert hq>=decimal(u[0]).ln()-decimal(u[1])-D('1e-62')
    rr,pp,py=z['best']
    if py[0]>0:
        x=hq-eval_hq(m.B,py)
        assert abs(float(x)-rr)<1e-12
        for w in product(*ranges):
            y=m.choose(w)
            if y[1]>m.B or not y[0]:continue
            actual=float(hq-eval_hq(m.B,y));cert=m.gap(h,z['ν'],z['gaps'],w,y)
            assert abs(actual-cert)<1e-12
    return n,nfrac,best,bestp,float(delta)

def finite_case(seed,length,ordinary=False):
    rng=random.Random(seed);n=sum(length)
    b=0;rooms=[]
    for l in length:rooms.append(tuple(range(b,b+l)));b+=l
    V=tuple((rng.randrange(20000,80001),rng.randrange(30,50000),rng.randrange(50,10000),rng.randrange(1,10000))for _ in range(n))
    S=tuple(tuple(rng.randrange(100001)for _ in range(n))for _ in range(n))
    R=tuple(tuple(rng.randrange(1001)for _ in range(n))for _ in range(n))
    edges=tuple((u,v) for u in range(n)for v in range(u+1,n)if rng.randrange(1000)<(12 if ordinary else 40))
    width=15 if ordinary else 5
    W=tuple((max(0,u-rng.randrange(1,width)),min(n-1,u+rng.randrange(1,width)))for u in range(n))
    tmp=Case(n,3000,10**15,V,S,R,edges,W)
    t=native_decompose(tmp,rooms)
    cmin=t._min;cap=t.base[1]+sum(max(q.c for q in a)for a in t.opts)
    if ordinary:
        p=rng.choice([9,14,20,29,41,53,63])
    else:
        p=rng.choice([0,4,9,15,25,35,52,73,99,100])
    cc=replace(tmp,B=cmin+(cap-cmin)*p//100)
    return cc,rooms,p

def true_points(c,y):
    return 100*float(y[0])/(c.Q+100000*(c.n-1))*exp(-float(F(y[1],c.B)+F(y[2],500000)))

def closure(m,z=None):
    ids=[min(range(len(a)),key=lambda j:a[j].c)for a in m.opts]
    y=m.choose(ids);assert y[1]<=m.B
    v=direct(y,m.B);n=0
    while True:
        best=v;winner=None
        for i,p in enumerate(ids):
            b=m.opts[i][p]
            for j,a in enumerate(m.opts[i]):
                yy=(y[0]+a.h-b.h,y[1]+a.c-b.c,y[2]+a.r-b.r)
                if yy[1]>m.B:continue
                f=direct(yy,m.B)
                if f>best+1e-12:best=f;winner=(i,j,yy)
        if winner is None:return tuple(ids),y,n
        i,j,y=winner;ids[i]=j;v=best;n+=1

def toy():
    row=[];allw=0;allf=0;mixed2=0;not_exact=0
    for i in range(96):
        rng=random.Random(i*389+17)
        rooms=[rng.choice([4,4,5,5])for _ in range(2+i%3)]
        c,b,budget=finite_case(0x4adf22b+i,rooms)
        m=native_decompose(c,b)
        z=m.optimize()
        n,f,p,w,delta=audit_exact(m,c,z);allw+=n;allf+=f
        # Direct primal-dual certificates tested at every hard-legal product.
        mx=sum(len(x)-1 for x in z['support']);mixed2+=mx==2;not_exact+=delta>1e-12
        row.append(dict(seed=0x4adf22b+i,n=c.n,B=c.B,budget_level=budget,menus=[len(x)for x in m.opts],
                        physical_product=n,intersection_vertices_tested=f,lower_hull_len=len(z['front']),
                        best_int_points=p,upper_points=true_points(c,z['opt']),best_face_round_points=true_points(c,z['best'][2]),
                        gap_exact_to_upper_log=delta,mixed_extras=mx))
    return dict(cases=len(row),literal_products=allw,one_room_intersections=allf,two_extras=mixed2,strictly_nontight=not_exact,row=row)

def larger():
    row=[]
    for s in range(28):
        # Fresh artificial broad-window/DAG cases. No timing, competition score or old roots.
        c,b,budget=finite_case(0x1c05c3+s,[5]*(18+s%7),True)
        m=native_decompose(c,b)
        z=m.optimize()
        p,y,no=closure(m);old=check_choice(m,c,p)
        a,u,t=z['best'];new=check_choice(m,c,u)
        assert m.choose(u)==t
        up=true_points(c,z['opt'])
        assert old['points']<=up+1e-10 and new['points']<=up+1e-10
        f=eval_hq(m.B,z['opt'])-eval_hq(m.B,y)
        extra=sum(len(x)-1 for x in z['support'])
        nd=sum(j!=k for j,k in zip(p,u))
        alive=sum(decimal(A)<=f+D('1e-57') for r in z['gaps']for A in r)
        raw=sum(map(len,m.opts))
        row.append(dict(seed=0x1c05c3+s,n=c.n,B=c.B,budget_level=budget,dag=len(c.D),rooms=len(b),
                        nominal_products=str(prod(map(len,m.opts))),options=raw,profile_eligible_options=alive,
                        old_points=old['points'],joint_round_points=new['points'],upper_points=up,
                        joint_minus_closed=new['points']-old['points'],uncertified_gap=up-max(old['points'],new['points']),
                        local_closure_moves=no,group_changes=nd,mixed_extras=extra,hu=xnum(z['opt'][0]),
                        projected_lower_vertices=len(z['front']),linear_oracle_calls=z['oracle']))
    return dict(rows=row,wins=sum(x['joint_minus_closed']>1e-10 for x in row),
                ties=sum(abs(x['joint_minus_closed'])<=1e-10 for x in row),losses=sum(x['joint_minus_closed']<-1e-10 for x in row),
                average_best_retained_gain=sum(max(x['joint_minus_closed'],0)for x in row)/len(row),
                average_upper_residual_gap=sum(x['uncertified_gap'] for x in row)/len(row),
                excluded=sum(x['options']-x['profile_eligible_options'] for x in row),total=sum(x['options']for x in row))

def xnum(s):
    x=F(s)
    return int(x) if x.denominator==1 else f'{x.numerator}/{x.denominator}'

def witness(two_mixed):
    n=10 if two_mixed else 500
    K=2 if two_mixed else 125
    q=99650 if two_mixed else 1000; o=1 if two_mixed else 48000
    W=[(i,i) for i in range(n)]
    V=[(q,0,1,1)for _ in range(n)]
    S=[[0 for _ in range(n)]for _ in range(n)]
    R=[[0 for _ in range(n)]for _ in range(n)]
    rooms=[]
    for i in range(K):
        s,a,b,t=range(i*4,i*4+4)
        rooms.append((s,a,b,t));V[a]=(q,o,1,1)
        S[a][b]=(4000-1000*i)if two_mixed else o
        W[a]=W[b]=(a,b)
        if i==0 and two_mixed:R[a][b]=500
    for i in range(K*4,n):rooms.append((i,))
    tmp=Case(n,200000,10**15,tuple(V),tuple(map(tuple,S)),tuple(map(tuple,R)),(),tuple(W))
    m=native_decompose(tmp,rooms)
    gap=1 if two_mixed else 31*o-1
    c=replace(tmp,B=m._min+gap)
    m=native_decompose(c,rooms);z=m.optimize()
    x=m.choose([1]*K+[0]*(len(rooms)-K))
    y,_,_=z['opt'];p=z['support']
    m1=z['best'][1]
    left=check_choice(m,c,m1)
    real=word(m,m1)
    earliest=[1]*K+[0]*(len(rooms)-K)
    assert check_choice(m,c,earliest)['valid']
    assert z['ν']>0 and z['opt'][1]==c.B and all(j==0 for a in z['gaps'] for j in a)
    r0=len([x for x in p if len(x)>1]);assert r0==(2 if two_mixed else 1)
    if two_mixed:
        assert y==1000000 and all(x==F(1,2) for a in p[:2] for x in a.values())
        assert audit_exact(m,c,z)[2]==left['points']
        assert left['C']==m._min+1
    else:
        assert y==x[0]+31*o-1 and left['C']==m._min+30*o
        assert c.B-left['C']==o-1
    return c,dict(name='tight-two-mixed'if two_mixed else'native-500-atomic-gap',modes=str(2**K),native_sha=sha(c.to_bytes()),
                  Cmin=m._min,Cmax=m.base[1]+sum(max(b.c for b in a)for a in m.opts),B=c.B,
                  fractional_features=list(map(xnum,z['opt'])),dual_price=xnum(z['ν']),mixed_rooms=r0,
                  support={i:{k:xnum(v) for k,v in u.items()} for i,u in enumerate(p)if len(u)>1},
                  upper_points=true_points(c,z['opt']),integral=left,gap_points=true_points(c,z['opt'])-left['points'],
                  physical_word=[v+1 for v in real],lowcost_word=[v+1 for v in word(m,earliest)])

def main():
    t=argparse.ArgumentParser();t.add_argument('--emit',type=Path);a=t.parse_args()
    def emit(name,x):
        if a.emit:(a.emit/name).write_text(json.dumps(x,indent=2)+'\n')
    toyres=toy();print('literal/exact:',{k:v for k,v in toyres.items()if k!='row'},flush=True);emit('toy-projected-verifier.json',toyres)
    more=larger();print('new artificial DAG:',{k:v for k,v in more.items()if k!='rows'},flush=True);emit('fresh-artificial-dag.json',more)
    for x in [True,False]:
        c,z=witness(x);print(z['name'],{k:v for k,v in z.items()if k not in ('physical_word','lowcost_word')},flush=True)
        if a.emit:
            n=z['name'];raw=c.to_bytes()
            (a.emit/(n+'.in.gz')).write_bytes(gzip.compress(raw,mtime=0))
            emit(n+'.json',z)
if __name__=='__main__':main()
