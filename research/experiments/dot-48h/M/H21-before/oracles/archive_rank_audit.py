#!/usr/bin/env python3
"""M T283-285. UNRUN single synthetic test. Python >=3.10; keep asserts.
python3 -B archive_rank_audit.py --q 2
python3 -B archive_rank_audit.py --q 5
Evaluate every cut word directly. Build the observed incidence matrix
before finding a cover, a fooling set, and its F2 rank; no external input.
"""
from argparse import ArgumentParser


def make(q):
    h=1<<q
    def rev(i):
        y=0
        for _ in range(q):
            y=2*y+(i&1)
            i >>= 1
        return y
    prices=[rev(h-1-i)+1 for i in range(h)]
    tails=[set() for _ in range(h)]
    heads=[set() for _ in range(h)]
    size=1
    while size<=h:
        for i in range(0,h,size):
            tails[i].update(prices[i:i+size])
            heads[i+size-1].update(prices[i:i+size])
        size *= 2
    a,b=[],[]
    marks=[]
    for i in range(h):
        R=sorted(tails[i])
        D=sorted(heads[i])
        p=len(a)
        marks.append((p+R.index(prices[i]),
                      p+len(R)-1+D.index(prices[i])))
        a += R+[h+1]*(len(D)-1)
        b += [0]*(len(R)-1)+D
    assert len(a)==len(b)==h*(q+1)
    return a,b,marks


def rank2(mat):
    basis={}
    for row in mat:
        x=row
        while x:
            j=x.bit_length()-1
            if j in basis:
                x ^= basis[j]
            else:
                basis[j]=x
                break
    return len(basis)


def solve(q):
    h=1<<q
    F,V,marks=make(q)
    K=len(F)
    n=2*K
    assert F[0]==1 and V[-1]==h and n<=500
    left=tuple(range(K-1))
    right=tuple(range(K+1,2*K))
    x,y=K-1,K
    O=[h+1]*n
    for i in range(K-1):
        O[left[-1-i]] -= F[i+1]-F[i]
        O[right[i]] += V[-1-i]-V[-2-i]
    assert 1<=min(O)<=max(O)<=2*h+1<=50000
    base=left+(x,y)+right
    donor=left+(y,x)+right
    def fee(w):
        state,ans=1,0
        for task in w:
            ans += state+O[task]
            state += O[task]
        return ans
    B=fee(base)+h-1
    assert fee(donor)==fee(base)<=B<=10**15
    old={0}
    mask=0
    for item in donor:
        mask |= 1<<item
        old.add(mask)
    def ok(w):
        age=peak=S=0
        for k in w:
            S |= 1<<k
            age=0 if S in old else age+1
            peak=max(peak,age)
        return peak<=K and fee(w)<=B
    # Under this cut, both fixed chains are in order. The core positions
    # of x and y can be chosen independently; enumerate all such words.
    def insert(w,i,t):
        return w[:i]+(t,)+w[i:]
    A=[insert(left,i,x) for i in range(K-1,-1,-1)]
    D=[insert(right,i,y) for i in range(K-1,-1,-1)]
    seen=[sum(1<<b for b,d in enumerate(D) if ok(a+d)) for a in A]
    for a,row in enumerate(seen):
        expect=sum(1<<b for b in range(K) if a<=b and F[a]<=V[b])
        assert row==expect,(a,row,expect)
    # Recover the full rectangles around the actual leaf entries, using
    # only observed neighborhoods. No predicted subset is accepted blindly.
    acc=[0]*K
    for a,b in marks:
        assert seen[a]>>b&1
        for u,row in enumerate(seen):
            if row>>b&1:
                assert not (seen[a]&~row)
                acc[u] |= seen[a]
    assert acc==seen
    for i,(a,b) in enumerate(marks):
        for u,v in marks[:i]:
            assert not ((seen[a]>>v&1) and (seen[u]>>b&1))
    rank=rank2(seen)
    distinct=len(set(seen)-{0})
    assert distinct==rank==h+h*q//2
    # T285. Recompute the lower bound at each neighboring layer by its
    # actual submatrix, not by a power-of-two bucket formula.
    assert all(i==j for i,j in marks)
    total_n = n+1+h
    total_u = n+1+rank
    rowslots=[i for i,m in enumerate(seen) if m]
    colslots=[j for j in range(K) if any(m>>j&1 for m in seen)]
    for d in range(1,K):
        a = rank2(seen[d:])
        b = rank2([row&((1<<(K-d))-1) for row in seen])
        assert a==sum(i>=d for i in rowslots)
        assert b==sum(j<K-d for j in colslots)
        total_u += a+b
        total_n += sum(i>=d for i,j in marks)+sum(j<K-d for i,j in marks)
    S = sum(rowslots)
    assert 4*S==h*(h*(q*q+q+3)-q-3)
    assert S==sum(K-1-j for j in colslots)
    assert total_n==n+1+h*K
    assert 2*(total_u-n-1)==h*(h*(q*q+q+3)-1)
    print(dict(N=total_n,U=total_u,row_shift_sum=S))
    print(dict(q=q,n=n,r=K,B=B,C_donor=fee(donor),cut_words=K*K,
               accepted=sum(x.bit_count() for x in seen),nfa=h,
               GF2_rank=rank,unambiguous=rank,deterministic=distinct))


if __name__=='__main__':
    p=ArgumentParser()
    p.add_argument('--q',type=int,choices=range(1,6),default=2)
    solve(p.parse_args().q)
