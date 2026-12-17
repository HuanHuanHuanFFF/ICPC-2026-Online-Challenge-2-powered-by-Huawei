"""NOT RUN. T282/T286 archive domain on T281 seven-job core.
python3 -B residual_audit.py --r 4
python3 -B residual_audit.py --r 2 --shift 1
Negative arc weights are deliberate: potential shifts cancel on complete words.
No files, no network; run with Python >=3.10, assertions enabled.
"""
from argparse import ArgumentParser
from collections import Counter, defaultdict
from functools import lru_cache
from itertools import permutations

def audit(r,shift):
    names="abzxyef"
    n=len(names)
    gen=dict(zip(names,[(1,15),(1,35),(4,80),(1,19),(4,72),(1,3),(1,23)],strict=True))
    bit={x:1<<i for i,x in enumerate(names)}
    first,last=0,(1<<n)-1
    window={x:(1,n) for x in names}
    window.update(a=(1,2),f=(6,7))
    def direct(w):
        z,L,k,age,peak=0,1,0,0,0
        for x in w:
            p,o=gen[x]
            k|=bit[x]
            z+=L*p+o
            L+=o
            age=0 if k in seen else age+1
            peak=max(peak,age)
        return z,peak
    archive="abyxzef"
    seen={sum(bit[x] for x in archive[:i]) for i in range(n+1)}
    budget=direct(names)[0]-20
    assert budget==1626 and direct(archive)==(1606,0)
    correct=Counter()
    for t in permutations(names):
        if all(window[x][0]<=j<=window[x][1] for j,x in enumerate(t,1)):
            q,g=direct(t)
            if q<=budget and g<=r:
                correct[''.join(t)]+=1
    # Build the annotated structural DAG independently. L,R domains are inclusive.
    groups=[]
    R=r+1
    assert 0<=r<=n-1
    def divide(lo,hi):
        if lo==hi:
            groups.append((lo,lo,hi,hi))
            return
        mid=(lo+hi)//2
        groups.append((lo,mid,mid+1,hi))
        divide(lo,mid)
        divide(mid+1,hi)
    divide(R-n,0)
    def potential(i):
        return shift*(0 if i in (first,last) else (i%5-2)*1000)
    @lru_cache(None)
    def children(a):
        i,t=a
        assert (i in seen)==(t is None)
        level=i.bit_count()+1
        L=1+sum(gen[x][1] for x in names if i&bit[x])
        out=[]
        for x in names:
            if i&bit[x] or not window[x][0]<=level<=window[x][1]: continue
            j=i|bit[x]
            p,o=gen[x]
            w=L*p+o+potential(i)-potential(j)
            if j in seen:
                right=min(0,R-level)
                if t is None or t[2]<=right<=t[3]:
                    out.append((x,(j,None),w))
            elif t is not None:
                out.append((x,(j,t),w))
            else:
                left=max(R-n,1-level)
                for z in groups:
                    if z[0]<=left<=z[1]:
                        out.append((x,(j,z),w))
        return out
    source=(first,None)
    target=(last,None)
    INF=10**15
    @lru_cache(None)
    def minimum(a):
        if a==target: return 0
        return min((w+minimum(b) for _,b,w in children(a) if minimum(b)!=INF),
                   default=INF)
    @lru_cache(None)
    def tails(a):
        if a==target: return [('',0)]
        return [(x+y,w+q) for x,b,w in children(a) for y,q in tails(b)]
    def clip(z,w):
        return z if abs(z)==INF else z+w
    store=defaultdict(list)
    edges=[[]]  # target id 0; dead id -1
    def visit(a,amount):
        if amount<minimum(a):
            return -1,-INF,(minimum(a)-1 if minimum(a)!=INF else INF)
        for idx,lo,hi in store[a]:
            if lo<=amount<=hi: return idx,lo,hi
        if a==target:
            item=(0,0,INF)
        else:
            lo,hi=-INF,INF
            nxt=[]
            for x,b,w in children(a):
                child,l,h=visit(b,amount-w)
                if child>=0:
                    nxt.append((x,child))
                lo=max(lo,clip(l,w))
                hi=min(hi,clip(h,w))
            assert nxt and lo<=amount<=hi
            item=(len(edges),lo,hi)
            edges.append(nxt)
        idx,lo,hi=item
        assert all(hi<l or lo>h for _,l,h in store[a])
        store[a].append(item)
        return item
    head,_,_=visit(source,budget)
    assert head>=0
    @lru_cache(None)
    def words(idx):
        if idx==0: return ('',)
        return tuple(x+w for x,b in edges[idx] for w in words(b))
    assert Counter(words(head))==correct
    rows=defaultdict(set)
    def brute(a,amount):
        T=tails(a)
        ok=frozenset(w for w,q in T if q<=amount)
        if not ok: return
        rows[a].add(ok)
        for _,b,w in children(a):
            brute(b,amount-w)
    brute(source,budget)
    assert set(store)==set(rows)
    for a,entries in store.items():
        T=tails(a)
        assert len({w for w,_ in T})==len(T)
        assert {frozenset(words(i)) for i,_,_ in entries}==rows[a]
        assert len(entries)==len(rows[a])
        for i,l,h in entries:
            assert l==max(q for _,q in T if q<=l)
            assert h==min((q-1 for _,q in T if q>l),default=INF)
    print(dict(r=r,shift=shift,budget=budget,words=len(correct),
               residual_states=len(edges),annotated_live=len(store),
               arcs=sum(map(len,edges))))

if __name__=='__main__':
    if not __debug__: raise SystemExit("require assertions")
    p=ArgumentParser()
    p.add_argument('--r',type=int,default=4,choices=range(7))
    p.add_argument('--shift',type=int,default=0,choices=[0,1])
    a=p.parse_args()
    audit(a.r,a.shift)
