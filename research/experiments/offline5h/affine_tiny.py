"""Wide-domain and negative tests of affine detection beyond the large generator."""
from affine import *
def cases():
    # Four vertices in two precedence chains. Incomparable pairs form C4.
    # On C4, parallel opposite differences suffice; the four points need not be collinear.
    yield 'parallel',[(1,2),(2,2),(1,3),(2,3)],[(0,1),(2,3)],[]
    yield 'skew',[(1,2),(2,2),(1,3),(2,4)],[(0,1),(2,3)],[]
    yield 'triangle',[(0,1),(1,1),(2,3)],[],[]
    # A field exists but the independent optimum of the slot assignment contradicts the DAG.
    yield 'blocked',[(9,1),(1,1),(4,1),(5,1)],[(0,1)],[]
    r=random.Random(952897)
    for n in range(3,9):
        for j in range(24 if n<8 else 7):
            kind=j%6
            x=[(r.randrange(12),3) for i in range(n)]
            pins=[]
            edges=[]
            if kind==0:x=[(2*r.randrange(8),7) for i in range(n)]
            if kind==1:
                x=[(11-2*v,v) for v in r.choices(range(1,6),k=n)]
                for i in r.sample(range(n),max(1,n//4)):
                    x[i]=(r.randrange(10),r.randrange(1,10));pins.append(i)
            if kind in (2,3):
                y=r.sample(range(n),n)
                for a,b in itertools.combinations(y,2):
                    if r.random()<.27 and (kind==3 or x[a][0]<=x[b][0]):edges.append((a,b))
            if kind==4:
                x=[(r.randrange(20),r.randrange(1,20)) for _ in x]
                edges=[(i,i+1) for i in range(n-2)]
            if kind==5:
                x=[(r.randrange(20),r.randrange(1,20)) for _ in x]
            yield 'general'+str(kind),x,edges,pins
def main():
    t=WORK/'verify-affine-wide.in'
    c=collections.Counter()
    for tag,x,edges,pins in cases():
        n=len(x)
        rows=[f'{n} 1 {10**12}']+[f'50 {o} {p} 1' for o,p in x]
        rows+=[' '.join(['0']*n)]*(2*n)+[str(len(edges))]
        rows+=[f'{a+1} {b+1}' for a,b in edges]
        rows+=[f'{i+1} {i+1}' if i in pins else f'1 {n}' for i in range(n)]
        raw=('\n'.join(rows)+'\n').encode()
        t.write_bytes(raw);z=bench.parse(t)
        a=call(raw)
        c['inputs']+=1
        if a is None:
            assert tag not in ['parallel','general0','general1','general2']
            c['refused']+=1
        else:
            assert tag not in ['skew','triangle','blocked']
            c['solved']+=1
            certify(z,a)
        if tag in ['parallel','skew','triangle','blocked']:print(tag,'ok' if a else 'refused')
        opt=10**30
        for seq in itertools.permutations(range(n)):
            c['perms']+=1
            if any(seq[i]!=i for i in pins):continue
            if any(seq.index(i)>seq.index(j) for i,j in edges):continue
            c['legal']+=1
            T=1;cost=0
            for i in seq:
                o,p=x[i];cost+=T*p+o;T+=o
            opt=min(cost,opt)
        if a is not None:assert opt==a['cost']
    print(dict(c))
if __name__=='__main__':main()
