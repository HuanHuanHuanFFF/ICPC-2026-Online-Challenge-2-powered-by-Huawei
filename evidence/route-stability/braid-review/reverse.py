"""Right-to-left verifier of the fixed inequality certificate. No route search."""
from functools import lru_cache
from itertools import combinations_with_replacement
from pathlib import Path
from random import Random
import json

HERE = Path(__file__).resolve().parent


def reverse(m,K,q,p,free,lam,t,R,sigma=0):
    L = (m-t)//lam+1

    @lru_cache(None)
    def min_d(E,z):
        # z already known from the suffix. Invert the integer bound for D.
        terms = min((E-1)//z+1,R+1)
        if L*terms<=free:
            return 0
        if terms>free:
            return m+1
        def passes(d):
            quota = free
            for r in range(terms):
                quota -= min(L,(E-r*z+d-1)//d)
                if quota<0:
                    return False
            return True
        if not passes(m):
            return m+1
        l,h = 0,m
        while h-l>1:
            mid = (l+h)//2
            if passes(mid):
                h = mid
            else:
                l = mid
        return h

    # b, Z, largest allowed P just before this suffix, cumulative suffix cost.
    layer = [(m,0,m,0)]
    visits = 0
    for i in range(m,0,-1):
        rows = [{} for _ in range(m+1)]
        length = i-1
        rhs = m*length+K+sigma+q*(m-i+1)
        for old,znext,cap,cost in layer:
            first = max(0,m-(K-cost)//i)
            for b in range(first,old+1):
                z = max(1,1+znext-lam*(old-b))
                top = min(b,lam*length)
                allowed = top if b<=cap else min(top,cap-lam)
                if allowed<0:
                    continue
                E = (m-p)*b-rhs
                if E>0:
                    allowed = min(allowed,b-min_d(E,z))
                    if allowed<0:
                        continue
                paid = cost+m-b
                if allowed<top:
                    # Any realizing prefix must drop below b at some index j.
                    # The extra cost is concave in j, so check the two endpoints.
                    j = length-allowed//lam
                    penalty = min(length*(b-allowed),j*(b-allowed%lam))
                    if paid+length*(m-b)+penalty>K:
                        continue
                key = (allowed,z)
                if rows[b].get(key,K+1)>paid:
                    rows[b][key] = paid
        layer = []
        for b,table in enumerate(rows):
            frontier = []
            for (allowed,z),paid in sorted(table.items(),reverse=True):
                if any(zn>=z and cn<=paid for zn,cn in frontier):
                    continue
                layer.append((b,z,allowed,paid))
                frontier.append((z,paid))
        visits += len(layer)
        if not layer:
            break
    return K-min([v[-1] for v in layer]+[K+1]),visits


def literal(m,K,q,p,free,lam,t,R,sigma=0):
    # Independent direct maxima in the original two-sided inequalities.
    best = -1
    for v in combinations_with_replacement(range(m+1),m):
        score = K-sum(m-x for x in v)
        if score<=best:
            continue
        b = (0,)+v
        for i in range(1,m+1):
            D = max(b[i]-b[h]-lam*(i-1-h) for h in range(i))
            Z = max(h-i+1-lam*(b[h]-b[i]) for h in range(i,m+1))
            E = m*(b[i]-i+1)-K-sigma-p*b[i]-q*(m-i+1)
            # Count required cells by levels, no ceiling division.
            required = sum(E>z*D+r*Z for z in range((m-t)//lam+1) for r in range(R+1))
            if required>free:
                break
        else:
            best = score
    return best


def small():
    seed = 124070982
    rng = Random(seed)
    comparisons = 0
    for m in range(2,7):
        for _ in range(200):
            t = rng.randrange(m)
            q = rng.randrange(t+1)
            args = (m,rng.randrange(m*m+1),q,rng.randrange(m//2+1),
                    rng.randrange(2*m+1),rng.randrange(1,m+1),t,rng.randrange(t-q+1))
            result,_ = reverse(*args)
            assert result == literal(*args),args
            comparisons += 1
    return dict(seed=seed,comparisons=comparisons)


def native():
    m,K = 125,4240
    M = m*m
    balance = M*K-(M-K)*(M-K+1)//2
    cap = max(a for a in range(K//2+1) if a*(K-a)<=balance)
    assert (balance,cap)==(1435195,370)
    assert all(f*(126-2*f)>cap for f in range(4,31))
    stages = []
    survivors = []

    def run(q,p,A,c,lam,t,R):
        trial = dict(q=q,p=p,cap=A,minimum=c,lam=lam,t=t,R=R,chain=[])
        while A>=c:
            value,visits = reverse(m,K,q,p,A-c,lam,t,R)
            trial["chain"].append(dict(A=A,bound=value,states=visits))
            if value>=A:
                break
            A = value
        stages.append(trial)
        print(q,p,lam,[v["bound"] for v in trial["chain"]],flush=True)
        return A

    for q in range(4):
        for p in range(cap//65+1):
            c = q*(126-2*q)+(65-q)*p
            if c<=cap:
                last = run(q,p,cap,c,2,64,27)
                if last>=c:
                    survivors.append([q,p,last])
    assert survivors==[[0,0,45]]
    last = run(0,0,45,0,7,54,10)
    assert last<0
    return dict(balance=balance,cap=cap,stages=stages,survivors=survivors,final=last)


if __name__ == "__main__":
    assert __debug__
    value = dict(small=small(),native=native())
    (HERE/"reverse.json").write_bytes((json.dumps(value,indent=2)+"\n").encode())
