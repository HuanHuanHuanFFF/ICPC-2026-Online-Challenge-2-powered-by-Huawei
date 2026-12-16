#!/usr/bin/env python3
"""Independent two-fixture exact-budget support verifier (stdlib only)."""
from itertools import permutations,product
import json,math

def fee(seq,O,p,q,L):
    total=0
    for x in seq:
        total+=L*p[x]+O[x]*q[x]
        L+=O[x]
    return total

def structure(seq,win,edges):
    pos={x:t for t,x in enumerate(seq,1)}
    return all(l<=pos[x]<=r for x,(l,r) in enumerate(win)) and all(pos[x]<pos[y] for x,y in edges)

def hungarian(A):
    # First algorithm: min-cost potentials using augmenting paths.
    n=len(A); INF=10**50
    u=[0]*(n+1);v=u.copy();p=u.copy();way=u.copy()
    for i in range(1,n+1):
        p[0]=i;j0=0;dist=[INF]*(n+1);seen=[False]*(n+1)
        while True:
            seen[j0]=True;i0=p[j0];delta=INF;j1=0
            for j in range(1,n+1):
                if not seen[j]:
                    w=A[i0-1][j-1]-u[i0]-v[j]
                    if w<dist[j]:dist[j],way[j]=w,j0
                    if dist[j]<delta:delta,j1=dist[j],j
            assert j1 and delta<INF
            for j in range(n+1):
                if seen[j]:u[p[j]]+=delta;v[j]-=delta
                else:dist[j]-=delta
            j0=j1
            if not p[j0]:break
        while j0:
            j1=way[j0];p[j0]=p[j1];j0=j1
    return tuple(x-1 for x in p[1:]),u[1:],v[1:]

def scc(graph):
    n=len(graph);rev=[[]for _ in graph];seen=set();order=[]
    for i,arcs in enumerate(graph):
        for j in arcs:rev[j].append(i)
    def post(i):
        seen.add(i)
        for j in graph[i]:
            if j not in seen:post(j)
        order.append(i)
    for i in range(n):
        if i not in seen:post(i)
    out=[-1]*n
    def color(i,num):
        out[i]=num
        for j in rev[i]:
            if out[j]<0:color(j,num)
    for i in reversed(order):
        if out[i]<0:color(i,i if not any(x>=0 for x in out) else max(out)+1)
    # SCC labels are in increasing topological-order IDs (possibly with gaps).
    return out

def d(a,b):
    return a[0]*b[1]-a[1]*b[0]

def prepare(O,p,q,L,win,edges,anchor,ref):
    n=len(O);vec=list(zip(O,p));w=[d(anchor,a)for a in vec]
    shifted=[(a[0]-anchor[0],a[1]-anchor[1])for a in vec]
    r=[[max(0,d(a,b))for b in shifted]for a in shifted]
    K=fee(ref,O,p,q,L)-sum(w[x]*t for t,x in enumerate(ref,1)) - sum(r[x][y]for i,x in enumerate(ref)for y in ref[i+1:])
    forbidden=10**20
    match,u,v=hungarian([[w[i]*t if win[i][0]<=t<=win[i][1] else forbidden for t in range(1,n+1)]for i in range(n)])
    g=[[w[i]*t-u[i]-v[t-1] for t in range(1,n+1)]for i in range(n)]
    assert structure(match,win,[])
    assert all(g[i][t-1]>=0 for i,(a,b)in enumerate(win)for t in range(a,b+1))
    assert all(g[x][t-1]==0 for t,x in enumerate(match,1))
    fixed={(min(i,j),max(i,j)) for i,j in edges}
    assert len(fixed)==len(edges)
    floor=K+sum(u)+sum(v)+sum(r[i][j]for i,j in edges)
    return w,r,K,match,g,floor,fixed

def free_r(seq,r,fixed):
    return sum(r[i][j]for k,i in enumerate(seq) for j in seq[k+1:] if (min(i,j),max(i,j))not in fixed)

def ring_fixture():
    n=8;m=4
    pospair=[(i+1,i+5)for i in range(m)]
    win=[pospair[i//2]for i in range(n)]
    O=[2*n-l-h for l,h in win];p=q=[1]*n;L=1
    def synth(bits):
        a=[-1]*n
        for i,(l,r) in enumerate(pospair):
            a[l-1]=2*i+bits[i];a[r-1]=2*i+1-bits[i]
        return tuple(a)
    ref=synth((0,0,0,0)); target=synth((1,0,1,0))
    edges=[(2*i,2*i+3)for i in range(m-1)]
    B=fee(ref,O,p,q,L)
    w,r,K,match,g,floor,fixed=prepare(O,p,q,L,win,edges,(0,1),ref)
    assert floor==B and not any(any(row)for row in r)
    graph=[[t-1 for t in range(win[x][0],win[x][1]+1) if g[x][t-1]==0]for x in match]
    cc=scc(graph)
    supports={x:{t for t in graph[j] if cc[t]==cc[j]} for j,x in enumerate(match)}
    assert all(supports[x]=={l-1,h-1} for x,(l,h)in enumerate(win))

    # Independent clauses from reconstructed positions of actual DAG endpoints.
    implication=[[]for _ in range(2*m)]; forbidden=[]
    for x,y in edges:
        a,b=x//2,y//2
        for av,bv in product(range(2),repeat=2):
            px=pospair[a][(x%2)^av];py=pospair[b][(y%2)^bv]
            if px>=py:
                forbidden.append((a,av,b,bv))
                implication[2*a+av].append(2*b+1-bv)
                implication[2*b+bv].append(2*a+1-av)
    co=scc(implication)
    assert all(co[2*i]!=co[2*i+1]for i in range(m))
    feasible_sat=tuple(int(co[2*i+1]>co[2*i])for i in range(m))
    assert structure(synth(feasible_sat),win,edges) and fee(synth(feasible_sat),O,p,q,L)==B
    accepted=[]
    for bits in product(range(2),repeat=m):
        valid=not any(bits[a]==av and bits[b]==bv for a,av,b,bv in forbidden)
        order=synth(bits)
        assert structure(order,win,edges)==valid
        if valid:accepted.append((bits,order))

    target_edges=set(zip(target,target[1:]))
    S=[[100 if (x,y)in target_edges else 3 for y in range(n)]for x in range(n)]
    R=[[(97*x+43*y+13*x*y)%1001 for y in range(n)]for x in range(n)]
    def score(quality,risk,cost):
        return 100*(40+quality)/(40+100*(n-1))*math.exp(-cost/B-.002*risk/1000)
    fac=[];owner=[i%4 for i in range(n)]
    for t in range(n-1):
        a,b=owner[t],owner[t+1]
        table={}
        for av,bv in product(range(2),repeat=2):
            if a==b and av!=bv:continue
            bits=[0]*m;bits[a]=av;bits[b]=bv;r0=synth(bits)
            x,y=r0[t:t+2];table[av,bv]=(S[x][y],R[x][y])
        fac.append((a,b,table))
    objectives={}
    for bits,seq in accepted:
        v=[tab[bits[a],bits[b]]for a,b,tab in fac]
        q1=sum(x for x,y in v);r1=sum(y for x,y in v)
        assert (q1,r1)==(sum(S[x][y] for x,y in zip(seq,seq[1:])),sum(R[x][y] for x,y in zip(seq,seq[1:])))
        objectives[seq]=score(q1,r1,B)
    legal={}
    best_lp=10**50;total=0
    for seq in permutations(range(n)):
        total+=1
        c=fee(seq,O,p,q,L)
        if structure(seq,win,[]):
            best_lp=min(best_lp,sum(w[x]*t for t,x in enumerate(seq,1)))
        if structure(seq,win,edges) and c<=B:
            legal[seq]=score(sum(S[x][y] for x,y in zip(seq,seq[1:])),sum(R[x][y] for x,y in zip(seq,seq[1:])),c)
    assert best_lp==sum(w[x]*t for t,x in enumerate(match,1))
    assert legal==objectives and max(legal,key=legal.get)==target
    return dict(case="independent-eight-ring",n=n,permutations=total,budget=B,assignment_floor=floor,scc_sizes=sorted([cc.count(v)for v in set(cc)]),
                clauses=len(forbidden),feasible=len(legal),root=list(ref),best=list(target),root_score=legal[ref],best_score=legal[target])

def mixed_fixture():
    n=7;O=[3,4,5,8,9,10,11]; p=[11,11,11,12,12,12,12];q=[2,1,3,5,7,4,2];L=3
    ref=tuple(range(n));win=[(1,n)]*n;edges=[(0,6),(1,4)]
    vals=[(seq,fee(seq,O,p,q,L))for seq in permutations(range(n))]
    admissible=[(seq,c)for seq,c in vals if structure(seq,win,edges)]
    unique=sorted({c for seq,c in admissible})
    assert len(unique)>1
    B,loose=unique[:2]
    assert fee(ref,O,p,q,L)==B
    rows=[]
    for anchor in [(2,10),(0,1),(11,13)]:
        w,r,K,match,g,floor,fixed=prepare(O,p,q,L,win,edges,anchor,ref)
        assert floor<=B and any(any(row)for row in r)
        for seq,c in vals:
            x=sum(w[i]*j for j,i in enumerate(seq,1))
            y=sum(r[i][j]for t,i in enumerate(seq)for j in seq[t+1:])
            assert K+x+y==c
        for threshold in (B,loose):
            S=threshold-floor;accepted=0
            for seq,c in admissible:
                gaps=[g[x][t]for t,x in enumerate(seq)]
                residual=free_r(seq,r,fixed)
                assert c==floor+sum(gaps)+residual
                accepted+=sum(gaps)+residual<=S
                if c<=threshold:
                    assert max(gaps)<=S and residual<=S
                    for i,x in enumerate(seq):
                        assert all(r[x][y]<=S for y in seq[i+1:] if (min(x,y),max(x,y))not in fixed)
            assert accepted==sum(c<=threshold for seq,c in admissible)
            rows.append(dict(anchor=anchor,threshold=threshold,floor=floor,slack=S,feasible=accepted,
                pruned_cells=sum(v>S for row in g for v in row),
                pruned_orientations=sum(r[i][j]>S for i in range(n)for j in range(n) if i!=j and (min(i,j),max(i,j))not in fixed)))
    assert rows[0]["slack"]==0 and rows[1]["slack"]>0 and rows[0]["pruned_cells"]>0
    return dict(case="independent-seven-mixed",n=n,permutations=len(vals),structurally_legal=len(admissible),rows=rows)

if __name__=="__main__":
    print(json.dumps(ring_fixture(),sort_keys=True))
    print(json.dumps(mixed_fixture(),sort_keys=True))
