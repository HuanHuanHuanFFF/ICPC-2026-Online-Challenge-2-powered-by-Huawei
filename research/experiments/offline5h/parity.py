"""Exact 1/2-marginal decomposition on the union of two assignments, and lifted cuts."""
from itertools import combinations,permutations,product
from collections import deque,Counter
from random import Random
from j10 import cost
def components(p,q):
    rev={s:i for i,s in enumerate(p)}
    root=[-1]*len(p);cnt=0
    for i,s in enumerate(p):
        if s==q[i] or root[i]>=0:continue
        j=i
        while root[j]<0:
            root[j]=cnt;j=rev[q[j]]
        assert j==i
        cnt+=1
    return root,cnt
def relation(p,q,edges):
    # Slots are distinct within each matching. Both must individually respect all windows.
    C,t=components(p,q);adj=[[] for _ in range(t)]
    for i,j in edges:
        x,y=C[i],C[j]
        if x==y or x<0 or y<0:
            if p[i]>=p[j] or q[i]>=q[j]:return None
            continue
        for a,b in product([0,1],repeat=2):
            if (p,q)[a][i]>=(p,q)[b][j]:
                w=a^b^1;adj[x].append((y,w));adj[y].append((x,w))
    sol=[-1]*t
    for s in range(t):
        if sol[s]!=-1:continue
        sol[s]=0;stack=[s]
        while stack:
            u=stack.pop()
            for v,w in adj[u]:
                if sol[v]<0:sol[v]=sol[u]^w;stack.append(v)
                elif sol[v]!=sol[u]^w:return None
    return [tuple((p,q)[(sol[c]^flip) if c>=0 else 0][i] for i,c in enumerate(C)) for flip in range(2)]
def brute_pair(p,q,E):
    ids,t=components(p,q)
    for pattern in range(1<<t):
        a=tuple(q[i] if v>=0 and pattern>>v&1 else p[i] for i,v in enumerate(ids))
        if all(a[i]<a[j] and p[i]+q[i]-a[i]<p[j]+q[j]-a[j] for i,j in E):return True
    return False
def test_pairs():
    counts=Counter()
    def test(x,y,E):
        ans=relation(x,y,E)
        assert (ans is not None)==brute_pair(x,y,E)
        counts['tests']+=1
        if ans is not None:
            counts['admitted']+=1
            for i in range(len(x)):assert sorted([a[i] for a in ans])==sorted((x[i],y[i]))
            for a in ans:assert sorted(a)==sorted(x) and all(a[i]<a[j] for i,j in E)
    n=4;arcs=list(combinations(range(n),2));perm=list(permutations(range(n)))
    for bits in range(1<<len(arcs)):
        E=[e for i,e in enumerate(arcs) if bits>>i&1]
        for a,b in product(perm,repeat=2):test(a,b,E)
    r=Random(27182818)
    for _ in range(2400):
        n=r.randrange(5,16);E=[a for a in combinations(range(n),2) if r.random()<.075]
        test(r.sample(range(n),n),r.sample(range(n),n),E)
    print('parity checks',dict(counts))
def flow(N,F,s,t):
    mat=[[0]*N for _ in range(N)]
    for i,j,c in F:mat[i][j]+=c
    out=0
    while True:
        parent=[-1]*N;parent[s]=s;queue=deque([s])
        while queue:
            x=queue.popleft()
            for i,c in enumerate(mat[x]):
                if c>0 and parent[i]<0:parent[i]=x;queue.append(i)
        if parent[t]<0:return out
        delta=10**9;y=t
        while y!=s:
            x=parent[y];delta=min(delta,mat[x][y]);y=x
        y=t
        while y!=s:
            x=parent[y];mat[x][y]-=delta;mat[y][x]+=delta;y=x
        out+=delta
def deficiency(center,others,n):
    # All input positions are one-based. Measurements are integer counts, not probabilities.
    m=len(others);s=n+m;t=s+1;best=0
    for r in range(1,n+1):
        q=sum(a<=r for a in center)
        F=[(s,i,q) for i in range(m)]+[(i,m+j-1,h) for i,p in enumerate(others) for j,h in Counter(p).items()]
        F.extend((m+j-1,t,sum(j<a<=r for a in center)) for j in range(1,n+1))
        best=max(best,q*m-flow(t+1,F,s,t))
    return best
def direct(center,others,n,tails=False):
    m=len(others);best=0
    sets=[set(range(j,n+1)) for j in range(1,n+1)] if tails else [{j+1 for j in range(n) if mask>>j&1} for mask in range(1<<n)]
    for U in sets:
        a=[sum(t in U for t in seq) for seq in others]
        k=[sum(j<t for j in U) for t in center]
        for S in range(1<<m):
            s=S.bit_count()
            best=max(best,sum(x for j,x in enumerate(a) if S>>j&1)-sum(min(s,c) for c in k))
    return best
def test_flow():
    r=Random(111777);count=0
    for n in range(2,8):
        for rep in range(55):
            m=r.randrange(1,min(n,6));terms=r.randrange(1,11)
            others=[r.choices(range(1,n+1),k=terms) for i in range(m)];center=r.choices(range(1,n+1),k=terms)
            assert deficiency(center,others,n)==direct(center,others,n)
            count+=1
    print('mincut checks',count)
def stars(p,q,legal,E):
    # Each center independently uses both its predecessors and successors with exact half marginals.
    for i in range(len(p)):
        S=sorted({i}|{x for x,y in E if y==i}|{y for x,y in E if x==i})
        ok=False
        for z in product((0,1),repeat=len(S)):
            pair=[{j:(p,q)[b^k][j] for j,b in zip(S,z)} for k in (0,1)]
            if all(len(set(a.values()))==len(S) and all(a[u]<a[v] for u,v in E if u in S and v in S) for a in pair):
                ok=True;break
        if not ok:return False
    return True
def five():
    O=[14,0,8,6,0];n=len(O);op=[(x,1) for x in O]
    E=[(0,1),(0,4),(2,4)]
    legal=[a for a in permutations(range(1,6)) if all(a[i]<a[j] for i,j in E)]
    points=lambda a:cost(sorted(range(n),key=lambda x:a[x]),op)
    assert len(legal)==25 and min(map(points,legal))==105
    forced=[(i,j) for i,j in permutations(range(n),2) if all(a[i]<a[j] for a in legal)]
    assert forced==E
    assert max((u[1]==2)+(u[0]==3)+(u[4]==3) for u in legal)==1
    p=(1,2,4,5,3);assert points(p)==97
    for j,q in enumerate([(3,4,1,2,5),(3,4,2,1,5)]):
        assert points(q)==(111,109)[j]
        for u,v in combinations(range(n),2):
            support={(a[u],a[v])for a in legal}
            assert ((p[u],p[v])in support and (q[u],q[v])in support) or ((p[u],q[v])in support and (q[u],p[v])in support)
        best=0
        for y in range(n):
            for sign in (0,1):
                pair=lambda u:[u1 if not sign else n+1-u1 for u1 in (p[u],q[u])]
                S=[pair(x) for x,b in E if b==y] if not sign else [pair(x) for b,x in E if b==y]
                d=direct(pair(y),S,n);best=max(d,best)
                assert direct(pair(y),S,n,True)==0 and deficiency(pair(y),S,n)==d
        assert best==1-j and stars(p,q,legal,E)==bool(j)
        assert relation(p,q,E) is None and q in legal
        # Check the global extension of the contradiction. Every realized event
        # (late A, early B) or (late C, early E) pays one forbidden-pair slack.
        for a in legal:
            outside=sum(a[k] not in (p[k],q[k]) for k in range(n))
            slack=2-(a[0]==3)-(a[1]==2)-(a[2]==4)-(a[4]==3)
            assert outside+slack>=1
        print('five',j+1,'legal',len(legal),'true',min(map(points,legal)),'witness average',(points(p)+points(q))/2,
              'deficiency in halves',best,'cycles',components(p,q)[1],'full star local',stars(p,q,legal,E))
if __name__=='__main__':five();test_pairs();test_flow()
