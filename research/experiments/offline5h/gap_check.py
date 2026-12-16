"""Exact, human-checkable five-job obstruction and a predecessor-capacity separator."""
import itertools
from random import Random
from j10 import cost
def check():
    jobs='ABCDE';weights=dict(zip(jobs,[11,7,10,3,2]))
    op={x:(weights[x],1) for x in jobs}
    def valid(s):return max(s.index('A'),s.index('C'))<s.index('E')
    perms=[''.join(s) for s in itertools.permutations(jobs)]
    legal=[s for s in perms if valid(s)]
    forced=[(x,y) for x,y in itertools.permutations(jobs,2) if all(s.index(x)<s.index(y) for s in legal)]
    assert forced==[('A','E'),('C','E')]
    support={x:{s.index(x) for s in legal} for x in jobs}
    relaxed=[s for s in perms if all(s.index(x) in support[x] for x in jobs)]
    assert len(relaxed)==48 and len(legal)==40
    P='DAECB';Q='DCBAE';R='DBCAE'
    assert P in relaxed and Q in legal
    for x,y in forced:
        X=sorted([s.index(x) for s in [P,Q]])
        Y=sorted([s.index(y) for s in [P,Q]])
        assert all(i+1==j for i,j in zip(X,Y))
    assert (cost(P,op),cost(Q,op),cost(R,op))==(97,105,102)
    assert [(cost(s,op),s) for s in legal if cost(s,op)<=102]==[(102,R)]
    def pair(s,x,t):
        return int(s.index(x)+1>=t)-int(s.index('E')+1>t)
    def price(s):
        return sum(w*pair(s,x,t) for w,x,t in [(4,'A',3),(2,'A',4),(3,'C',3),(1,'C',4)])
    def hall(s):
        return sum(s.index(x)+1>=2 for x in 'AC')-min(2,max(0,s.index('E')+1-2))
    assert max(price(s) for s in legal)<=0 and max(hall(s) for s in legal)<=0
    assert min(cost(s,op)+price(s) for s in relaxed)==101
    assert min(cost(s,op)+7*hall(s) for s in relaxed)==102
    print('permutations',len(perms),'legal',len(legal),'projected',len(relaxed),'pair',101,'capacity',102,'cost',cost(R,op))
def separate():
    # For any predecessor set, the most violated cardinality-k cut uses the k largest tails.
    rand=Random(29897);runs=0
    for m in range(1,9):
        for _ in range(60):
            n=m+4
            center=[rand.randrange(1,n+1) for _ in range(9)]
            pred=[[rand.randrange(1,n+1) for i in range(9)] for _ in range(m)]
            for h in range(1,n+1):
                mass=sorted([sum(t>=h for t in col) for col in pred],reverse=True)
                brute=max(sum(mass[i] for i in range(m) if S>>i&1)-sum(min(S.bit_count(),max(0,t-h)) for t in center) for S in range(1<<m))
                opt=max(sum(mass[:k])-sum(min(k,max(0,t-h)) for t in center) for k in range(m+1))
                assert opt==brute;runs+=1
    print('capacity separations',runs)
if __name__=='__main__':check();separate()
