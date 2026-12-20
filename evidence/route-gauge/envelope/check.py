"""Static edge-of-envelope inequalities and designated phase menu, exact arithmetic."""
from fractions import Fraction as F
from gzip import compress, decompress
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import json
import sys


HERE = Path(__file__).resolve().parent
SOURCE = HERE.parents[1]/"cut-law"/"transfer"
sys.path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


N, M = 500000, 50000000
LIMIT = F(50027,41689)


def show(z, places=16, up=False):
    t = 10**places
    num = -((-z*t)//1) if up else z*t//1
    return f"{num//t}.{num%t:0{places}}"


def log_ratio(a,b):
    # 2 atanh((a-b)/(a+b)); only used for the indicated near-end comparisons.
    if a < b:
        lo,hi = log_ratio(b,a)
        return -hi,-lo
    z = F(a-b,a+b)
    assert 0 <= z < F(1,100)
    p = 2*sum(z**k/k for k in range(1,16,2))
    return p, p+2*z**17/(17*(1-z**2))


def exp_neg(t):
    assert 0 <= t <= F(101,100)
    val = term = F(1)
    for j in range(1,37):
        term *= -t/j
        val += term
    return val-term*t/37,val


def geometry():
    L, W = 49700400, 500
    assert all(100000*(n-1) <= 99799*n for n in range(1,498))
    assert F(499000*M,99799*498) < 503000
    assert 2*W*(1+F(W,L-2*W)) < 1001
    assert F(503000*W,L*(L-W)) < F(11,10**8) < F(1,250000)
    assert F(500,100*(99799*498)) < F(11,10**8) < F(1,50000)
    assert F(N*(M-99799*498),M*99799*498)+F(11,10**8) < F(1,1000)
    assert F(W*W,L-W) + W*(1-F(L*L,(L+1000)**2)) < F(1,32)
    min_budget = F(27*L*L,4)/(W+F(1,32))**3
    assert min_budget > 133362000
    assert F(W*W,2*L*(L-W)) < F(95,100*M)
    assert F(250**2*M,190*(L-250)) < 331
    print("B/p >", min_budget//1, "loss of center <331 if eta>=.95")
    A, H = F(50052,1000),F(36864,1000)
    assert 100*F(N+10,998995) < A
    assert 100*exp_neg(F(498986,N))[1] < H
    table = []
    for a in range(1,10):
        for b in range(1,11-a):
            x = log_ratio(N-5+a,N-5)[1]-F(a,N)
            y = log_ratio(N-b,N)[1]+F(b,N)
            if x <= 0:
                continue
            assert y < 0
            eta = (b*x+a*y)/(x-y)
            safe = 0
            dx = x-F(1,10**10)/A
            dy = y-F(1,10**10)/H
            if dx > 0:
                safe = (b*dx+a*dy)/(dx-dy)
            point = A*H*((b-1)*x+(a+1)*y)/(A*(a+1)+H*(b-1))
            table.append((eta,a,b,safe,point))
            if (a,b) == (2,3):
                assert x*10**15 < 32001
                cap = x/(-y)
                assert cap < F(16,9)+F(1,9*14999)
                assert cap < F(16,9)+F(2,9*18000)
                assert min(t for t in range(15000,15009) if t%9==5)==15008
                assert 9*26681-16*15008==1
                assert F(3*26681-2*15008,26681+15008)==LIMIT
            else:
                assert eta < LIMIT
    assert max(t[3] for t in table) < F(958,1000)
    assert max(t[4] for t in table) < F(8242,10**14)
    assert max(t[0] for t in table) < F(1200004801,10**9)
    print("real relaxation",show(max(t[0] for t in table),13,True))
    print("integer eta cap",LIMIT)
    print("eta for a 1e-10 raw lead <",show(max(t[3] for t in table),13,True))
    print("raw lead cap for eta>=1",show(max(t[4] for t in table),20,True))


def phases():
    data = json.loads((SOURCE/"orbit.json").read_bytes())
    raw = decompress((SOURCE/"fan.in.gz").read_bytes())
    assert sha256(raw).hexdigest() == data["uncompressed_sha256"]
    assert data["uncompressed_sha256"] == "084b3f8f7b9334b082f98a43318d896f65e420deea8f7d01b5c84cc221a5f528"
    assert sorted(t for _,x,y in data["chords"] for t in (x,y)) == list(range(500))
    return data["chords"],raw.splitlines()[501:]


def outside():
    raw=decompress((SOURCE/"star.in.gz").read_bytes())
    orbit=json.loads((SOURCE/"star.json").read_bytes())
    assert sha256(raw).hexdigest()==orbit["uncompressed_sha256"]
    g=Graph.parse(raw)
    old=list(range(1,501))
    swapped=old[:]
    swapped[267],swapped[268]=swapped[268],swapped[267]
    a,b=g.judge(old),g.judge(swapped)
    assert a.legal and b.legal and a.G==a.R==b.G==b.R==0
    assert a.C-b.C==500000000
    assert not any({u,v}=={267,268} for _,u,v in orbit["chords"]) or (
        sum(i==next(j for j,x,y in orbit["chords"] if {x,y}=={267,268}) for i,_,_ in orbit["chords"])>1)
    print("star outside low",a.C,b.C,"gain=risk=0",sha256(raw).hexdigest())
    prices=[]
    for m in (0,(1<<17)-1,1,(1<<17)-2):
        w=old[:]
        for i,x,y in orbit["chords"]:
            if m>>i&1:
                w[x],w[y]=w[y],w[x]
        row=g.judge(w)
        assert row.legal and row.G==100*row.R
        prices.append(row)
    lo,hi,left,right=prices
    assert (lo.R,hi.R,left.R,right.R)==(0,499000,4,498996)
    slope=F(hi.C-lo.C,hi.R-lo.R)
    eta=min(F(z.C-lo.C,slope)-z.R for z in (left,right))
    print("star endpoint slope",slope,"eta",eta)


def charge(chords, x, y, k, extra):
    rows = [[0,1,1] for _ in range(500)]
    ticks = [1<<i for i in range(16)]+[34264]
    for h in range(19):
        slots = [(i,j) for bit,i,j in chords if bit==h and i>=112]
        want = k*ticks[h] if h<17 else x if h==17 else y
        if k == 25:
            a,b = slots[0]
            mult = ticks[h] if h<17 else 1
            rows[a][1] = want//mult - (b-a-1)
            rows[b][0] = mult
            if h == 17:
                rows[b][2] += extra
        else:
            if h == 16:
                slots = [(i,j) for i,j in slots if i>=402]
            if h == 15:
                slots = [(i,j) for i,j in slots if i>=350]
            for a,b in slots:
                if not want:
                    break
                part = min(500000000,want)
                mul = b-a
                assert mul in (1,3)
                out = (part+9999)//10000
                out += (part-out*10000)%mul
                rows[a][0] = (10000*out-part)//mul
                rows[a][1] = 10001-mul
                rows[b][0] = out
                want -= part
            assert want == 0 and extra == 0
    return rows


def coupon_bound(j,r,charge,B):
    ratio = F(100*(5*j+r),5*j+499000)
    return tuple(ratio*v for v in exp_neg(F(charge,B)+F(r,N)))


def decimal_unit(pair):
    scaled = [x*10**10 for x in pair]
    out = []
    for offset in (F(1,2),F(0)):
        t = [(x+offset)//1 for x in scaled]
        assert t[0]==t[1]
        out.append(t[0])
    return out


def certify(B,C,x,y):
    K = x+y
    alpha = F(K,5)
    eta = F(3*x-2*y,K)
    assert eta > 0 and x-2*alpha == 3*alpha-y == eta*alpha
    assert C + 99800*K < B//100
    L = 1/(F(1,N)+alpha/B)
    assert F(49999749,100) < L < F(49999751,100)
    # Uniform lower bound on the score for claimed champions.
    assert 100*F(499997,999000)*exp_neg(F(101,100))[0] > 16
    # Interior versus either neighbouring point, interior versus endpoints
    # away from the two nearest contests, and both endpoint-only tails.
    gap = min(log_ratio(499997,499992)[0]-5/L,
              log_ratio(499997,500002)[0]+5/L,
              log_ratio(499997,500005)[0]+8/L-eta*alpha/B,
              log_ratio(499997,499990)[0]-7/L-eta*alpha/B,
              3*(F(1,499995)-1/L),
              2*(1/L-F(1,500000)))
    assert gap > F(1,10**11) and 16*gap/(1+gap)>F(1,10**10)
    gaps, digits = [], []
    for j,r,nc,cost in ((200,498997,499000,C+99800*K),(99999,2,0,C)):
        fav = coupon_bound(j,r,C+x+K*((r-2)//5),B)
        alt = coupon_bound(j,nc,cost,B)
        assert fav[0] > alt[1]
        gaps.append(show(fav[0]-alt[1],22))
        digits.append(tuple(u-v for u,v in zip(decimal_unit(fav),decimal_unit(alt))))
    return gaps, digits


def readback(name, x, y, B, shifts):
    chords, suffix = phases()
    k = x+y
    outcomes = []
    for extra in shifts:
        rows = charge(chords,x,y,k,extra)
        raw = b"\n".join([f"500 1 {B}".encode()]+[f"58.082 {o} {p} {q}".encode() for o,p,q in rows]+suffix)+b"\n"
        C = sum(p for _,p,_ in rows) + sum(o*(q+sum(v[1] for v in rows[i+1:]))
                for i,(o,_,q) in enumerate(rows))
        gaps,digits = certify(B,C,x,y)
        print(name, "q_shift",extra,"C0",C,"gap_lower",gaps,"round_floor",digits)
        if all(min(d)>0 for d in digits):
            outcomes.append(extra)
        if extra != (1 if name=="unit" else 0):
            continue
        path = HERE/(name+".in.gz")
        if "--record" in sys.argv:
            with path.open("xb") as f:
                f.write(compress(raw,mtime=0))
        assert decompress(path.read_bytes())==raw
        assert native_bytes(raw,tuple(range(1,501)))==(raw,(0,0))
        g = Graph.parse(raw)
        probes = 0
        for size in (0,1,2,19):
            for subset in combinations(range(19),size):
                p = list(range(1,501))
                for h,a,b in chords:
                    if h in subset:
                        p[a],p[b] = p[b],p[a]
                score = g.judge(p)
                length, total = g.L,0
                for i in p:
                    total += length*g.p[i]+g.O[i]*g.q[i]
                    length += g.O[i]
                units = sum((1<<h) if h<16 else 34264 for h in subset if h<=16)
                risk = 5*units+2*int(17 in subset)+3*int(18 in subset)
                price = C+k*units+x*int(17 in subset)+y*int(18 in subset)
                assert score.legal and score.G==100*risk and score.R==risk and score.C==total==price
                probes += 1
        print(name,"readback",probes,"raw",sha256(raw).hexdigest())
    if name=="unit":
        assert 1 in outcomes


if __name__ == "__main__":
    assert __debug__
    geometry()
    outside()
    readback("unit",15,10,499997500000,range(6))
    readback("six",16,9,499996666664,[0])
    readback("exact",26681,15008,833774441700000,[0])
