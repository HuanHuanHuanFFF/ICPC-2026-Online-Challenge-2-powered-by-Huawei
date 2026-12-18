"""T66. Rebuild the T278 rectangle example from the algebra and its literal two cuts.
The proof check uses no M script. Optional --compare runs a three-line change to the
pinned M H21-before driver in an ignored folder, leaving the original unchanged.
"""
from lab import *
ITEMS=dict(zip('abczxyef',[(1,1),(2501,4501),(1,5),(4,8),(3,23),(38,314),(5,41),(11,91)]))
W='baczxyef';P='abcyxzef';MID='bazcxeyf'
HARD=(('bcazxefy','azbcxyfe','baczexyf','abczexfy','abzcyxfe'),('bcazxefy','azbcxyfe','bazxcyef'))
COVERS=(((1,28),(3,16),(2,24),(1,20),(3,-52)),((1,28),(3,16),(2,20)))
S=np.arange(493,dtype=np.int64)
def poly(w):
    # Fee without fillers, change per filler, plus common 9*binomial(s,2).
    v=1;fee=0
    for a in w:
        p,o=ITEMS[a]
        fee+=v*p+o;v+=o
    d=1+sum(ITEMS[a][1] for a in w[:4])+9+9*sum(ITEMS[a][0] for a in w[4:])
    return fee+S*d+9*(S*(S-1)//2)
def direct(w,s):
    z=1;total=0
    for x in w[:4]+'.'*s+w[4:]:
        p,o=ITEMS[x] if x!='.' else (1,9)
        total+=z*p+o;z+=o
    return total
def valid(w):
    return 3<=w.index('x')<=5 and w.index('f')>=6
def scan(k):
    rows=sorted({''.join(a) for a in itertools.permutations(W[:k]) if valid(''.join(a)+W[k:])})
    cols=sorted({''.join(a) for a in itertools.permutations(W[k:]) if valid(W[:k]+''.join(a))})
    covered={};links={};lcount=np.zeros_like(S)
    for r in rows:
        for c in cols:
            w=r+c
            assert valid(w) and len(set(w))==8
            agree=[i for i in range(9) if set(w[:i])==set(P[:i])]
            assert 4 not in agree and 5 not in agree
            gap=max(b-a-1 for a,b in zip(agree,agree[1:]))
            left=max(i for i in agree if i<k);right=min(i for i in agree if i>k)
            # For 8 jobs, any unmatched run outside this one has length <= 3.
            assert gap==right-left-1
            v=poly(w);u=poly(r+W[k:]);t=poly(W[:k]+c)
            assert np.array_equal(v,u+t-poly(W))
            a,b=4-left,24+u-poly(W)
            A,B=4-(right-5),20+poly(W)-t
            ok=(gap<=4)&(v<=poly(W)-4)
            assert np.array_equal(ok,(a<=A)&(b<=B))
            cover=np.zeros_like(S)
            for i,(x,y) in enumerate(COVERS[k-4]):
                if a<=x<=A:cover|=(((b<=y)&(y<=B)).astype(np.int64)<<i)
            assert np.array_equal(ok,cover>0),(k,w)
            # Compare to direct expansion at endpoints and near the crossover.
            for s in (0,79,80,81,492):assert v[s]==direct(w,s)
            lcount+=ok
            covered[w]=ok;links[w]=cover
    hard=HARD[k-4]
    def same(u,v):
        return covered[u[:k]+v[k:]]&covered[v[:k]+u[k:]]
    assert all(covered[w].all() for w in (*hard,MID))
    for i,w in enumerate(hard):
        assert np.all(same(w,MID)==(i==2))
    assert not any(same(u,v).any() for u,v in itertools.combinations(hard,2))
    assert not covered[W].any()
    if k==5:assert len(cols)==4
    return covered,lcount,len(rows),len(cols)
def check0():
    assert np.all(poly(W)-poly(P)==912)
    assert np.all(poly(P)>0) and np.all(poly(W)-4<=10**15)
    L,x,m,n=scan(4);R,y,r,t=scan(5)
    assert HARD[0][2][:4]+'x'+HARD[1][2][5:]==W
    for w in L.keys() & R.keys():assert np.array_equal(L[w],R[w])
    rows=[]
    f=poly(W);a=poly(P)
    for s in range(493):
        rows.append(dict(n=s+8,radius=s+4,fee=int(a[s]),cap=int(f[s]-4),wrong=int(f[s]),left=int(x[s]),right=int(y[s]),first=5,second=3,joint=9))
    print('I',m,n,'J',r,t,'s',len(rows),'row column tests',(m*n+r*t)*len(rows))
    print(rows[0],rows[-1])
    write(HERE/'evidence/m21-repair.csv',rows)
def compare():
    from cloud_m import fetch
    src=fetch('oracles/archive_frontier_audit.py').decode()
    for x,y in [('dict(zip(W,rows','dict(zip(W if edge else "abczxyef",rows'),
                ('else -1120)','else -912)'),('(2,14),(31,251),(4,32),(9,73)','(3,23),(38,314),(5,41),(11,91)')]:
        src=one(src,x,y)
    p=WORK/'m21/repaired.py';p.parent.mkdir(exist_ok=True);p.write_text(src,newline='\n',encoding='utf8')
    rows=[]
    for n in (8,9,87,88,89,500):
        t,o,e=invoke([sys.executable,'-I','-B',p,'--case','eight','--n',n],p)
        assert t['exit']==0 and not e and b"'joined': 9" in o,(n,e)
        rows.append(dict(n=n,source=sha(p),text=o.decode().replace('\r','').strip(),**t))
    write(HERE/'evidence/m21-repair-check.csv',rows)
    print('M isolated',len(rows))
if __name__=='__main__':
    check0()
    if '--compare' in sys.argv:compare()
