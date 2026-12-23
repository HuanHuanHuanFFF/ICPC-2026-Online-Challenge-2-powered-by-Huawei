"""Independent native-cost and integer Möbius checks for the chord-inertia window extension."""
from itertools import combinations
import json

START = [60,62,64,66,69,71,74,77,79,82,86,89,93,97,101,105,
         110,115,120,126,132,139,146,154,162,171,181,192,204,217,231,247,251]
D76 = [0,108,338,616,970,1423,1927,2536,3185,3931,4753,5651,6625,7675,
       8774,9978,9999,9997,9996,9996,9997,9998,9997,9998,9997,9999,9999]


def offset(m, ceiling):
    low, high = 0, 20000
    while high-low > 1:
        v = (low+high)//2
        if v**3*ceiling <= 2*m*10**12:
            low = v
        else:
            high = v
    assert low**3*ceiling <= 2*m*10**12 < high**3*ceiling
    return low


def bound(m, length, lo, hi):
    # H=A/B. Use integral numerator/denominator pairs throughout and no floating roots.
    a,b = lo+9999,lo
    if lo == m:
        xi, index = 12670, 2
        assert (2267**3 - 6*10**9)**2 < 32*10**18
    else:
        xi = offset(m,hi) if hi else 0
        index = 1
    p,q = (10000*(index-1)+xi)**3, 4*10**12
    midpoint = length//2
    m11,m12,m21 = 4*a*a*b-2*a*b*b, 4*a**3-a*a*b, -4*b**3
    while True:
        # Bound (q_i/w_i + 1/2) / w_{i+1}, taking both w at H.
        ratio_num = 2*p*b*b + q*a*b
        ratio_den = 2*q*a*a
        if index == midpoint or ratio_num >= ratio_den:
            break
        if 2*p*p*b**3 >= q*q*a**3:
            pp,qq = m11*p+m12*q, m21*p+m11*q
            assert qq > 0 and pp*q > p*qq
            p,q = pp,qq
        else:
            p,q = (10000*index+xi)**3, 4*10**12
        index += 1
    target = 2 if index == midpoint and length%2 == 0 else 1
    assert ratio_num >= target*ratio_den
    return [lo,hi,index,target,ratio_num*10**6//ratio_den]


def fixture(m,r):
    if m == 76:
        assert r == 53
        delta = D76 + D76[-2::-1]
    else:
        u,v = (1,4) if m in (85,96,246) else (3,10)
        delta = []
        for i in range(1,r+1):
            num = m*((min(i,r+1-i)*v+u)**2 - 2*v*v)
            den = 2*v*v
            y,z = divmod(num,den)
            y += z*2 > den or (z*2 == den and y%2)
            delta.append(min(9999, max(int(v != 4), y)))
    s = [0]*(r+1)
    s[1] = (4 if m == 76 else 3)*m
    for i in range(1,r//2):
        # Use the preceding slope; choose the strict integer decrement by ceiling.
        gap_num = (s[i-1]-s[i])*(m+delta[i])+m*s[i]
        s[i+1] = s[i] - (gap_num//(m+delta[i-1])+1)
    for i in range(r//2+1,r+1):
        s[i] = s[r-i]
    x = [(4*m,1)] + [(0,1)]*(m-1)
    y = [(x[i][0]+4*d+s[i]-s[i+1],1+d) for i,d in enumerate(delta)] + x[r:]
    assert min(s) >= 0 and len(x) == len(y) == m <= 250
    assert all(0 <= o <= 50000 and 1 <= p <= 10000 for o,p in x+y)
    return x,y,s


def table(side,r):
    # Prefix tables support every subsegment with a cut in [0,r] or at the end.
    out, price, fee = [0],[0],[0]
    for o,p in side:
        fee.append(fee[-1] + (out[-1]+1)*p+o)
        out.append(out[-1]+o)
        price.append(price[-1]+p)
    seg = {}
    for i in range(r+1):
        for j in list(range(i,r+1))+[len(side)]:
            delta = price[j]-price[i]
            seg[i,j] = out[j]-out[i],delta,fee[j]-fee[i]-out[i]*delta
    return seg


def check(m,r):
    x,y,s = fixture(m,r)
    a,b = table(x,r),table(y,r)
    def charge(i,j,k):
        z,total = 0,0
        for o,p,c in (b[0,i],a[i,j],b[j,k],a[k,m],a[0,i],b[i,j],a[j,k],b[k,m]):
            total += c+z*p
            z += o
        return total
    budget = charge(0,0,0)
    assert 1 <= budget <= 10**15 and budget == charge(r,r,r)
    assert [budget-charge(i,i,i) for i in range(r+1)] == [m*t for t in s]
    diff = [(o-a,p-b) for (a,b),(o,p) in zip(x[:r],y[:r])]
    assert max(u*y-v*x for (u,v),(x,y) in combinations(diff,2)) <= 0
    smallest = min(charge(i,j,k)-budget for i,j,k in combinations(range(r+1),3))
    gap = min(charge(i-1,i,i+1)-budget for i in range(1,r))
    assert smallest > 0 and gap > 0
    bins = [(m+i,m+i) for i in range(8)] + [(m+i,m+2*i-1) for i in (8,16,32,64)] + [(m+128,None)]
    upper = [bound(m,r+1,*pair) for pair in bins]
    return {"m":m, "r":r, "B":budget, "min_triple_gap":smallest, "min_adjacent":gap,
            "triple_tests":(r+1)*r*(r-1)//6,"upper_bins":upper}


def run():
    rows = [check(m,59-i) for i,(a,b) in enumerate(zip(START,START[1:])) for m in range(a,b)]
    return {"summary":{"sizes":len(rows), "ranges":len(START)-1,
                  "bins":sum(len(r["upper_bins"]) for r in rows),
                  "tested_intervals":sum(r["triple_tests"] for r in rows),
                  "minimum_scaled_margin":min(t[-1]-t[-2]*10**6 for r in rows for t in r["upper_bins"])},
            "rows":rows}


if __name__ == "__main__":
    print(json.dumps(run(),indent=2))
