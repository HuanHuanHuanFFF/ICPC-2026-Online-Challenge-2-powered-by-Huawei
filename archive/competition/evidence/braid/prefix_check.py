"""Second calculation for knowledge/prefix-transport.md. No shared code."""
from collections import defaultdict
from itertools import permutations, product
from math import factorial

P = 10000


def references(n, A, K):
    if not A:
        return 0, 0
    def f(s):
        return s * (n-s)
    k = next(s for s in range(n+1) if f(s) >= A)
    tau = K-A
    assert 0 <= tau <= A-k
    j, q = k-1, (n+2)//3
    if A >= f(q):
        raw = P*(n*n//3) - (n//3)*((n+1)//3)
    else:
        raw = max(P*f(j)+(P-1)*j*(n-2*j),
                  P*A+(P-1)*max(A-k*k, j*(n-k-j)))
    Tk = max([A-k*k] + [s*(n-k-s) for s in range(k)])
    both = max([P*A+(P-1)*min(tau,Tk)] +
               [P*f(c)+(P-1)*min(a*(n-a-c), tau-(k-c)*(c-a))
                for c in range(k) for a in range(c+1)])
    return raw, both


def cost_by_coordinates(old, new, selected):
    # For fixed p, delay each output cost by writing O only in the old/new
    # coefficient of the selected task. Here O is scaled by its common bound.
    def coefficient(order):
        total, out = 0, [0]*len(old)
        for i in reversed(order):
            out[i] = total
            total += selected[i]
        return out
    a, b = coefficient(old), coefficient(new)
    return sum(max(0, y-x) for x,y in zip(a,b))


def main():
    for n in range(1, 8):
        old = tuple(range(n))
        cuts = defaultdict(int)
        prices = tuple(product((1,P),repeat=n))
        by_A, by_b, both = defaultdict(int), defaultdict(int), defaultdict(int)
        for new in permutations(old):
            K = sum(new[i] > new[j] for j in old for i in range(j))
            A = sum(len(set(old[:i])-set(new[:i])) for i in old)
            b = n-1-sum(x+1==y for x,y in zip(new,new[1:]))
            best = max(cost_by_coordinates(old,new,p) for p in prices)
            cuts[A,b] = max(cuts[A,b],best)
            by_A[A] = max(by_A[A],best)
            by_b[b] = max(by_b[b],best)
            both[A,K] = max(both[A,K],best)
        assert set(by_A) == set(range(n*n//4+1))
        for A in by_A:
            k = next(s for s in old if s*(n-s) >= A)
            assert sorted(K for H,K in both if H==A) == list(range(A,2*A-k+1))
            assert by_A[A] == max(cuts[A,b] for b in range(min(n,6)))
            for K in range(A,2*A-k+1):
                expected = references(n,A,K)
                assert (by_A[A],both[A,K]) == expected, (n,A,K,expected)
        for b in old:
            value = (0 if b==0 else P*(n*n//4) if b==1 else
                     P*(n*n//3)-(n//3)*((n+1)//3))
            assert by_b[b] == value
        print(n, "angles", factorial(n)*len(prices), "A,K classes",len(both),
              "A,b classes",len([k for k,v in cuts.items() if v])+1)
        if n==7:
            row = [cuts[9,b] for b in range(2,7)]
            assert row == [90000,119997,129996,139995,129996]
            print("A=9, b=2..6",row)


if __name__ == "__main__":
    main()
