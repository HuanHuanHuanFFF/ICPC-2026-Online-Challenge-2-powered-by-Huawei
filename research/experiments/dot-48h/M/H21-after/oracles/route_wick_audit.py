"""Self-contained, not run. python3 -B route_wick_audit.py --sizes 3 4 5 --seed 295
Synthetic small ports only; Python >=3.10, assertions required. No I/O other than console.
Compare (i) physical cycles, (ii) switch nullity, (iii) a T295 pullback principal minor
for each candidate, including minimum additive costs; (iv) T297/298 simultaneous
forced parity against direct enumeration. Also test T294 locally with even
lift quadratic equations on pairs, including deliberately distant matches. Does NOT
implement the external deterministic delta-matroid parity algorithm or interpolation.
"""
import argparse
import itertools as it
import random

def mate(pairs):
    out = {}
    for i,j in pairs:
        assert i != j and i not in out and j not in out
        out[i],out[j] = j,i
    return out

def circuits(a,b):
    un = set(a)
    assert un == set(b)
    while un:
        i = first = min(un)
        edges = []
        while True:
            j = a[i]
            un.remove(i)
            un.remove(j)
            edges.append((i,j))
            i = b[j]
            if i == first: break
        yield edges

def count(a,b):
    return sum(1 for _ in circuits(a,b))

def rank(rows):
    piv = {}
    for row in rows:
        while row:
            i = row.bit_length()-1
            if i not in piv:
                piv[i] = row
                break
            row ^= piv[i]
    return len(piv)

def mask(L):
    return sum(1<<i for i in set(L))

def bits(mask):
    while mask:
        lo = mask & -mask
        yield lo.bit_length()-1
        mask ^= lo

def subrank(A,x):
    return rank(A[i]&x for i in bits(x))

def quadratic(f,k):
    # h=k-1 bits, even lifts on k coordinates, values over GF(2).
    E = [0]*(1<<k)
    for s,w in enumerate(f):
        E[s|((s.bit_count()%2)<<(k-1))] = w
    odd = [x for x in range(1<<k) if x.bit_count()%2]
    for x,y in it.combinations(odd,2):
        if sum(E[x^(1<<j)]*E[y^(1<<j)] for j in bits(x^y))%2:
            return False
    return True

def random_matching(P,rng):
    L = list(P)
    rng.shuffle(L)
    return list(zip(L[::2],L[1::2]))

def changed(B,rng):
    L = list(B)
    if len(L)<2: return L
    i,j = rng.sample(range(len(L)),2)
    a,b = L[i]
    c,d = L[j]
    if rng.randrange(2): c,d = d,c
    L[i],L[j] = (a,d),(c,b)
    return L

def block(k,offset,index,rng):
    P = list(range(offset,offset+2*k))
    initial = random_matching(P,rng)
    m0 = mate(initial)
    menu = [m0]
    # Generate one- and two-switch alternatives, then test all pair distances.
    # Do not use the generating switches to determine the two-column factors.
    for _ in range(16):
        alt = changed(initial,rng)
        if rng.randrange(2): alt = changed(alt,rng)
        mm = mate(alt)
        if mm not in menu and all(k-count(mm,m)<=2 for m in menu):
            menu.append(mm)
        if len(menu)==4: break
    tree = [(i,rng.randrange(i)) for i in range(1,k)]
    rng.shuffle(tree)
    # tree step transposes physical wire positions; trace starting labels
    # through the action. The i-th exit receives left label order[i].
    def state(s):
        order = list(range(k))
        for i in bits(s):
            a,b = tree[i]
            order[a],order[b] = order[b],order[a]
        return mate((initial[order[j]][0],initial[j][1]) for j in range(k))
    basis = [state(x) for x in range(1<<(k-1))]
    def coords(M):
        return [int(count(M,L)==1) for L in reversed(basis)]
    assert coords(m0) == [1]+[0]*(len(basis)-1)
    if k>=2:
        far = mate((initial[i-1][0],initial[i][1]) for i in range(k))
        for mm in [far, mate(random_matching(P,rng))]:
            assert quadratic(coords(mm),k)
            for base in menu:
                diff=[a^b for a,b in zip(coords(base),coords(mm))]
                assert quadratic(diff,k)==(k-count(base,mm)<=2)
    # Derive each decomposable pair of columns; last coordinate is private parity.
    lines = [None]
    shift = [1]
    for M in menu[1:]:
        f = coords(M)
        assert quadratic(f,k)
        D = [0]*k
        for s,a in enumerate(f):
            if not a or not s: continue
            lifted = s|((s.bit_count()%2)<<(k-1))
            i,j = list(bits(lifted))
            D[i] |= 1<<j
            D[j] |= 1<<i
        assert rank(D)==2
        i = next(i for i,v in enumerate(D) if v)
        j = next(bits(D[i]))
        u,v = D[i],D[j]
        assert all(w == ((v if u>>a&1 else 0)^(u if v>>a&1 else 0))
                   for a,w in enumerate(D))
        assert all(rank([u,v,*uv])<4 for uv in lines[1:])
        lines.append((u,v))
        shift.append(f[0])
    position = {}
    for t,(l,r) in enumerate(initial):
        walk = [index+s for s,e in enumerate(tree) if t in e]
        position[l] = [(j,+1) for j in walk]
        position[r] = [(j,-1) for j in reversed(walk)]
    return dict(k=k,start=index,menu=menu,basis=basis,lines=lines,shift=shift,
                cost=[0]+[rng.randrange(7) for _ in menu[1:]],position=position)

def merge(mat):
    ans={}
    for b in mat:
        assert not (set(b)&set(ans))
        ans.update(b)
    return ans

def all_forced(A,mandatory,blocks,direct,rng):
    # Tiny F2 audit: no extension fields or random polynomial identity testing.
    # Integer bit positions are identifiers; the scalar inner product is mod two.
    def inner(x,y):
        return (x&y).bit_count()%2
    def act(B,x):
        return mask(i for i,w in enumerate(B) if inner(x,w))
    def table(rows):
        return [mask(j for j,y in enumerate(rows) if inner(act(A,x),y))
                for x in rows]
    def order(a,j):
        b=blocks[a]
        k=b['k']
        # Last coordinate must be the private parity point, before the optional o.
        def mapped(x):
            return mask(b['start']+i if i<k-1 else b['pidx'] for i in bits(x))
        return tuple(map(mapped,b['lines'][j] or (0,0)))
    def inverse(B):
        n=len(B)
        t=[w|(1<<(n+i)) for i,w in enumerate(B)]
        for i in range(n):
            p=next(j for j in range(i,n) if t[j]>>i&1)
            t[p],t[i]=t[i],t[p]
            for j in range(n):
                if j!=i and t[j]>>i&1: t[j]^=t[i]
        return [w>>n for w in t]
    def basis_edge(z):
        return [2*z,z]
    def active(w,J,skip=-1):
        return all(w[a][j] for a,j in enumerate(J) if a!=skip)
    checks=[]
    for trial in range(3):
        w=[[1 if trial==0 else 0 if trial==1 else rng.randrange(2)
            for _ in b['menu']] for b in blocks]
        cols=[1<<i for i in bits(mandatory)]
        coeff=[]
        for a,b in enumerate(blocks):
            M=[0]*len(A)
            for j,on in enumerate(w[a]):
                if not on: continue
                x,y=order(a,j)
                for z in bits(x): M[z]^=y
                for z in bits(y): M[z]^=x
            assert rank(M) in (0,2)
            if any(M):
                i=next(i for i,t in enumerate(M) if t)
                j=next(bits(M[i]))
                cols.extend([M[i],M[j]])
            else: cols.extend([0,0])
            coeff.append(sum(s*u for s,u in zip(b['shift'],w[a]))%2)
        H=table(cols)
        n=len(H)
        for a,z in enumerate(coeff):
            i=mandatory.bit_count()+2*a
            for k,add in enumerate(basis_edge(z)): H[i+k]^=add<<i
        d=n-rank(H)
        direct_z=sum(y for J,y in direct.items() if active(w,J))%2
        assert int(d==0)==direct_z
        checks.append(d)
        if d<=4:
            # A small audit can find the principal minor by enumeration.
            R=next(r for r in it.combinations(range(n),d)
                   if subrank(H,((1<<n)-1)^mask(r))==n-d)
            G=H[:]
            for r in R:
                G[r]|=1<<len(G)
                G.append(1<<r)
            inv=inverse(G)
        for a,b in enumerate(blocks):
            for j in range(len(b['menu'])):
                expected=sum(z for J,z in direct.items()
                             if J[a]==j and active(w,J,a))%2
                if d>4:
                    assert not expected
                    continue
                i=mandatory.bit_count()+2*a
                R=[i,i+1]+list(range(n,n+d))
                c=order(a,j)
                L=[mask(t for t,y in enumerate(cols) if inner(act(A,x),y)) for x in c]
                E=[1<<t for t in R]+L
                small=[mask(t for t,y in enumerate(E) if inner(act(inv,x),y))
                       for x in E]
                for t,add in enumerate(basis_edge(b['shift'][j]^inner(act(A,c[0]),c[1]))):
                    small[len(R)+t]^=add<<len(R)
                assert int(rank(small)==len(small))==expected,(a,j,d)
    return checks

def check(sizes,seed):
    rng=random.Random(seed)
    blocks=[]
    n=r=0
    for k in sizes:
        blocks.append(block(k,n,r,rng))
        n+=2*k
        r+=k-1
    base=merge(b['menu'][0] for b in blocks)
    pos=merge(b['position'] for b in blocks)
    edges=mate(random_matching(range(n),rng))
    pieces=[]
    for chain in circuits(base,edges):
        pieces.append([v for a,_ in chain for v in pos[a]])
    word=pieces[0]
    m=r
    for piece in pieces[1:]:
        word=word+[(m,1)]+piece+[(m,1)]
        m+=1
    occ=[[] for i in range(m)]
    for t,(i,sign) in enumerate(word): occ[i].append((t,sign))
    K=[0]*m
    for i,((a,b),(c,d)) in enumerate(occ):
        K[i] |= int(b!=d)<<i
        for j,((p,_),(q,_)) in enumerate(occ):
            if a<p<c<q or p<a<q<c: K[i] |= 1<<j
    mandatory=mask(range(r,m))
    for x in range(1<<r):
        physical=merge(b['basis'][(x>>b['start'])&((1<<(b['k']-1))-1)] for b in blocks)
        s=x|mandatory
        assert count(physical,edges)==1+s.bit_count()-subrank(K,s)
    d=mask(i for i in range(m) if K[i]>>i&1)
    parity=list(range(m,m+len(blocks)))
    if (m-r)%2:
        mandatory |= 1<<(m+len(blocks))
        parity.append(m+len(blocks))
    A=[w^((d|mask(parity)) if d>>i&1 else 0) for i,w in enumerate(K)]
    A += [(mask(parity)^(1<<j))|d for j in parity]
    cols=[1<<i for i in bits(mandatory)]
    init=len(cols)
    for a,b in enumerate(blocks):
        b['pidx']=m+a
        b['span']=[0]
        for pair in b['lines'][1:]:
            b['span'].append(3<<len(cols))
            for z in pair:
                cols.append(mask(b['start']+i if i<b['k']-1 else m+a for i in bits(z)))
    G=[]
    for col in cols:
        row=0
        for j in bits(col): row ^= A[j]
        G.append(mask(i for i,c in enumerate(cols) if (row&c).bit_count()%2))
    direct={}
    best=[None,None]
    def update(i,c):
        best[i]=min(c,best[i]) if best[i] is not None else c
    for chosen in it.product(*(range(len(b['menu'])) for b in blocks)):
        physical=merge(b['menu'][j] for b,j in zip(blocks,chosen))
        direct[chosen]=int(count(physical,edges)==1)
        cost=sum(b['cost'][j] for b,j in zip(blocks,chosen))
        if direct[chosen]: update(0,cost)
        opts=[(0,j) if j and b['shift'][j] else (j,) for b,j in zip(blocks,chosen)]
        expected=sum(direct[alt] for alt in it.product(*opts))%2
        sel=(1<<init)-1
        for b,j in zip(blocks,chosen): sel |= b['span'][j]
        actual=int(subrank(G,sel)==sel.bit_count())
        assert expected==actual,(sizes,seed,chosen,expected,actual)
        if actual: update(1,cost)
    assert best[0]==best[1]
    checks=all_forced(A,mandatory,blocks,direct,rng)
    print('sizes',sizes,'seed',seed,'menu sizes',[len(b['menu']) for b in blocks],
          'base circuits',len(pieces),'switches',r,'words',len(direct),
          'direct single circles',sum(direct.values()),'minimum',best[0],
          'parity nullities',checks)

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--sizes',type=int,nargs='+',default=[3,4,5])
    p.add_argument('--seed',type=int,default=295)
    a=p.parse_args()
    if not __debug__ or not (1<=len(a.sizes)<=5 and all(1<=x<=6 for x in a.sizes)
                            and sum(x-1 for x in a.sizes)<=14):
        p.error('keep assertions, 1 to 5 blocks, sizes 1..6 and <=14 switches')
    check(a.sizes,a.seed)
