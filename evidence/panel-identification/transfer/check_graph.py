"""Read the physical input without using the generator or its state-transition code."""
from itertools import permutations
from collections import Counter
from hashlib import sha256
from math import factorial, prod
from pathlib import Path
import gzip
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


def audit(equal=False):
    raw = gzip.decompress((HERE/("equal.in.gz" if equal else "rotations.in.gz")).read_bytes())
    assert native_bytes(raw,tuple(range(1,501))) == (raw,(0,0))
    g = Graph.parse(raw)
    assert g.n==500 and g.B==10**15 and g.L==1 and not g.edges
    assert set(g.quality[1:])=={58082} and g.Q==500*58082
    assert set(g.p[1:]+g.q[1:])=={1}
    active = {i for i in range(1,501) if g.O[i]}
    assert active == (set(range(2,19))-{3,4,5} if equal else set())
    assert all(g.O[i]==1 for i in active)
    assert g.windows[1]==(1,1) and g.windows[500]==(500,500)
    windows = sorted(set(g.windows[2:500]))
    assert len(windows)==24 and windows[0][0]==2 and windows[-1][-1]==499
    assert all(a==b+1 for (_,b),(a,_) in zip(windows,windows[1:]))
    assert all(g.windows[i]==(a,b) for a,b in windows for i in range(a,b+1))
    widths = [b-a+1 for a,b in windows]
    assert widths==[17]+[9]*18+[11,21,41,82,164]
    toll = lambda a,b: 100*g.R[a][b]-g.G[a][b]
    counts = Counter(toll(i,j) for i in range(1,501) for j in range(1,501) if i!=j)
    assert set(counts)==({0,100000} if equal else {0,1,100000})
    ok = lambda a,b: a!=b and toll(a,b)!=100000

    # Physical window words are recovered from the matrix. A start and the sense
    # determine the only simple traversal of the directed, bidirectional ring.
    paths = []
    local_exhaustive = 0
    for z,(lo,hi) in enumerate(windows):
        v = range(lo,hi+1)
        prev = range(windows[z-1][0],lo) if z else (1,)
        nxt = range(hi+1,windows[z+1][1]+1) if z<23 else (500,)
        start = {u for u in v if any(ok(x,u) for x in prev)}
        finish = {u for u in v if any(ok(u,x) for x in nxt)}
        assert start==finish=={lo+t for t in (0,1,3,4,6,7)}
        for i in v:
            for j in v:
                step = (j-i)%len(v)
                if step==1 or step==len(v)-1:
                    assert toll(i,j)==0 and g.R[i][j]==1000*(step!=1)
                else:
                    assert not ok(i,j)
        row = {}
        for s in sorted(start):
            sense, = [h for h in (1,-1) if lo+(s-lo-h)%len(v) in finish]
            w = tuple(lo+(s-lo+h*sense)%len(v) for h in range(len(v)))
            state = (s-lo)//3
            reverse = int(sense==-1)
            if equal and z==0 and reverse and state<2:
                state=1-state
            if state==0:
                key = ("low","high")[reverse]
            elif z<19:
                key = (reverse,state-1)
            else:
                key = (state-1,reverse)
            row[key]=w
        assert len(row)==6
        if z==1:
            brute = {w for w in permutations(v) if w[0] in start and w[-1] in finish
                     and all(ok(i,j) for i,j in zip(w,w[1:]))}
            assert brute==set(row.values())
            local_exhaustive = factorial(len(v))
        paths.append(row)

    # Infer which consecutive windows transmit a shared digit and which allow
    # both values. Read the total gain and risk of every transition directly.
    runs = []
    contributions = []
    for z,row in enumerate(paths):
        followers = paths[z+1] if z<23 else {"end":(500,)}
        deposits = {}
        degrees = set()
        for key,w in row.items():
            nextkeys = {k for k,y in followers.items() if ok(w[-1],y[0])}
            if z==23:
                assert nextkeys=={"end"}
            elif isinstance(key,str):
                assert nextkeys=={key}
            else:
                assert nextkeys in ({key},{(key[0],0),(key[0],1)})
                degrees.add(len(nextkeys))
            edges = [(w[-1],followers[k][0]) for k in nextkeys]
            assert edges and all(toll(i,j)==0 for i,j in edges)
            outside, = {g.R[i][j] for i,j in edges}
            deposits[key]=outside+sum(g.R[i][j] for i,j in zip(w,w[1:]))
        assert deposits["low"]==0 and deposits["high"]==1000*widths[z]
        assert deposits[0,0]==0 and deposits[1,1]==deposits["high"]
        assert deposits[0,1]+deposits[1,0]==deposits["high"]
        contributions.append(deposits)
        if z==23 or degrees=={2}:
            runs.append(len(contributions))
        else:
            assert degrees=={1}
    assert len(runs)==16
    weights = [sum(d[0,1] for d in contributions[a:b]) for a,b in zip([0]+runs,runs)]
    assert weights==[5 << i for i in range(16)]
    for key,w in paths[0].items():
        assert ok(1,w[0])
        expected = {"low":(0,0),"high":(1000,0)}.get(key)
        if expected is None:
            expected = ((5,998)[key[0]],int(not equal))
        assert (g.R[1][w[0]],toll(1,w[0]))==expected
    high_base = 998+sum(d[1,0] for d in contributions)
    assert high_base==171323

    def literal(key):
        seq = [1]
        for i,(a,b) in enumerate(zip([0]+runs,runs)):
            state = key if isinstance(key,str) else (key[0],(key[1]>>i)&1)
            for row in paths[a:b]:
                seq.extend(row[state])
        return tuple(seq+[500])

    reps = ["low","high"]+[(x,u) for x in (0,1) for u in (0,1,65535,65534,17,41917,65514)]
    for key in reps:
        result = g.judge(literal(key))
        assert result.legal and (result.C==500 if not equal else result.C>500)
        if isinstance(key,str):
            r = 499000*int(key=="high")
        else:
            r = (5,high_base)[key[0]]+5*key[1]
        assert result.R==r and result.G==100*r-int(not isinstance(key,str) and not equal)
    return dict(input_sha256=sha256(raw).hexdigest(),windows=windows,
                legal_count=str(prod(factorial(v) for v in widths)),toll_counts=dict(counts),
                run_ends=runs, weights=weights, retained=2+2*2**len(runs),
                checked_words=len(reps), small_exhaustive=local_exhaustive),g,literal
